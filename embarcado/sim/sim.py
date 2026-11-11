#!/usr/bin/env python3
"""Simulador top-down da estratégia (components/application/strategy.c, compilada para o PC).

Uso:
  python3 sim.py                 # janela, todos os cenários (n/p trocam)
  python3 sim.py persegue        # janela, só cenários cujo nome contém "persegue"
  python3 sim.py meu.json        # janela com um cenário JSON
  python3 sim.py --headless      # roda tudo sem janela e mostra PASSOU/FALHOU

Cenários JSON em sim/cenarios/ entram automaticamente na lista.

Teclas: espaço pausa · r reinicia · n/p próximo/anterior · +/- velocidade · e editor
Mouse: arrastar move o robô/oponente sob o cursor.

Editor (tecla e): clique seleciona e arrasta · roda do mouse gira 5° (shift: 45°) · [ ] força do selecionado
  · b comportamento do oponente · o liga/desliga oponente · s exporta JSON em sim/cenarios/
  · arrastar um .json para a janela importa.

Unidades: mm, ms, rad. Frame do robô: +x = frente, +y = esquerda. Ângulo anti-horário positivo.
"""
import ctypes
import json
import math
import pathlib
import subprocess
import sys

from scenarios import SCENARIOS

HERE = pathlib.Path(__file__).resolve().parent
SCENARIO_DIR = HERE / "cenarios"

# --- Arena: tablado quadrado de 154 cm de lado, linha branca de 5 cm na borda ---
ARENA_HALF = 770  # meio lado
LINE_W = 50

# --- Robô: calibrar com medidas de bancada ---
ROBOT_HALF = 100        # 20 x 20 cm
WHEELBASE = 170         # distância entre rodas
V_MAX = 1000            # mm/s a 100 %
MOTOR_TAU_MS = 80       # constante de tempo do motor (rampa de velocidade)

# Sensores de borda, ordem de board.h (BOARD_BORDA_0..3): frente, direita, trás, esquerda.
BORDA_POS = [(95, 0), (0, -95), (-95, 0), (0, 95)]
# Sensores de distância, ordem de events.h: frente, esquerda, direita. (x, y, ângulo)
# Laterais nos cantos da frente, virados 45° para fora.
DIST_POS = [(100, 0, 0.0), (90, 90, math.pi / 4), (90, -90, -math.pi / 4)]
DIST_RANGE = 1300       # alcance máximo considerado
DIST_FOV_RAYS = (-0.17, 0.0, 0.17)  # cone de ~20°, menor leitura vence
NO_TARGET = 0xFFFF

BOUNDARY_PERIOD_MS = 10  # boundary_task; a control_task roda a cada leitura de borda
DIST_PERIOD_MS = 40      # 3 leituras VL53L1X + mux; ajustar se medir diferente

STATE_NAMES = ["PARADO", "FUGA", "ATAQUE", "REPOSICIONA", "BUSCA"]


# ---------------------------------------------------------------- estratégia (C)
def load_strategy():
    subprocess.run(["make", "-s", "-C", str(HERE)], check=True)
    lib = ctypes.CDLL(str(HERE / "build" / "libstrategy.so"))
    lib.sim_strategy_size.restype = ctypes.c_size_t
    lib.sim_step.argtypes = [ctypes.c_void_p, ctypes.c_bool * 4, ctypes.c_uint16 * 3, ctypes.c_uint32,
                             ctypes.c_int, ctypes.c_uint32, ctypes.c_int * 2]
    lib.sim_step.restype = ctypes.c_int
    lib.strategy_init.argtypes = [ctypes.c_void_p]
    return lib


# ---------------------------------------------------------------- física
class Body:
    def __init__(self, x, y, th, strength=1.0):
        self.x, self.y, self.th = x, y, th
        self.strength = strength  # força relativa no empurrão (2 = empurra o dobro)
        self.vl = self.vr = 0.0   # velocidade real de cada roda (mm/s)
        self.cmd = (0, 0)         # comando em %

    def to_world(self, lx, ly):
        c, s = math.cos(self.th), math.sin(self.th)
        return self.x + lx * c - ly * s, self.y + lx * s + ly * c

    def step(self, dt_ms):
        a = dt_ms / MOTOR_TAU_MS
        self.vl += (self.cmd[0] / 100 * V_MAX - self.vl) * a
        self.vr += (self.cmd[1] / 100 * V_MAX - self.vr) * a
        v, w = (self.vl + self.vr) / 2, (self.vr - self.vl) / WHEELBASE
        dt = dt_ms / 1000
        self.x += v * math.cos(self.th) * dt
        self.y += v * math.sin(self.th) * dt
        self.th += w * dt

    def corners(self):
        h = ROBOT_HALF
        return [self.to_world(*p) for p in ((h, h), (-h, h), (-h, -h), (h, -h))]

    def out(self):
        return cheb(self.x, self.y) > ARENA_HALF


def cheb(x, y):
    """Distância ao centro na métrica do quadrado (max |x|, |y|)."""
    return max(abs(x), abs(y))


def collide(a, b):
    """Colisão quadrado x quadrado (SAT): separa pela face de menor penetração, sem deslizar pela quina."""
    pa, pb = a.corners(), b.corners()
    best = None
    for th in (a.th, a.th + math.pi / 2, b.th, b.th + math.pi / 2):
        ax, ay = math.cos(th), math.sin(th)
        prj_a = [x * ax + y * ay for x, y in pa]
        prj_b = [x * ax + y * ay for x, y in pb]
        overlap = min(max(prj_a), max(prj_b)) - max(min(prj_a), min(prj_b))
        if overlap <= 0:
            return  # eixo separador: não há contato
        if best is None or overlap < best[0]:
            best = (overlap, ax, ay)
    overlap, ax, ay = best
    if (b.x - a.x) * ax + (b.y - a.y) * ay < 0:
        ax, ay = -ax, -ay
    # cada um recua proporcional à força do outro: o mais forte cede menos
    ka = b.strength / (a.strength + b.strength)
    kb = 1 - ka
    a.x -= ax * overlap * ka; a.y -= ay * overlap * ka
    b.x += ax * overlap * kb; b.y += ay * overlap * kb


def ray_square(ox, oy, ang, body):
    """Distância do raio até a borda do quadrado do corpo, ou None."""
    dx, dy = math.cos(ang), math.sin(ang)
    best = None
    pts = body.corners()
    for i in range(4):
        (x1, y1), (x2, y2) = pts[i], pts[(i + 1) % 4]
        ex, ey = x2 - x1, y2 - y1
        den = dx * ey - dy * ex
        if abs(den) < 1e-9:
            continue
        t = ((x1 - ox) * ey - (y1 - oy) * ex) / den
        u = ((x1 - ox) * dy - (y1 - oy) * dx) / den
        if t >= 0 and 0 <= u <= 1 and (best is None or t < best):
            best = t
    return best


def read_boundary(robot):
    out = []
    for p in BORDA_POS:
        r = cheb(*robot.to_world(*p))
        out.append(ARENA_HALF - LINE_W <= r <= ARENA_HALF)  # fora do tablado = vazio = não reflete
    return out


def read_distance(robot, opp):
    out = []
    for lx, ly, la in DIST_POS:
        ox, oy = robot.to_world(lx, ly)
        best = NO_TARGET
        if opp is not None:
            for off in DIST_FOV_RAYS:
                t = ray_square(ox, oy, robot.th + la + off, opp)
                if t is not None and t <= DIST_RANGE:
                    best = min(best, int(t))
        out.append(best)
    return out


# ---------------------------------------------------------------- oponentes
def opp_parado(o, r, t):
    return 0, 0


def opp_avanca(o, r, t):
    return 60, 60


def opp_gira(o, r, t):
    return 30, -30


def opp_persegue(o, r, t):
    err = math.atan2(r.y - o.y, r.x - o.x) - o.th
    err = math.atan2(math.sin(err), math.cos(err))
    turn = max(-60, min(60, err * 120))
    fwd = 70 if abs(err) < 0.4 else 0
    return int(max(-100, min(100, fwd - turn))), int(max(-100, min(100, fwd + turn)))


OPPONENTS = {"parado": opp_parado, "avanca": opp_avanca, "gira": opp_gira, "persegue": opp_persegue}


# ---------------------------------------------------------------- simulação
class Brain:
    """Uma instância de strategy.c com seus próprios sensores (o mesmo código pode rodar nos dois robôs)."""

    def __init__(self, lib):
        self.lib = lib
        self.buf = ctypes.create_string_buffer(lib.sim_strategy_size())
        lib.strategy_init(self.buf)
        self.state = 0
        self.dist = [NO_TARGET] * 3
        self.dist_ts, self.has_dist = 0, 0
        self.boundary = [False] * 4

    def tick(self, me, other, t):
        if t % DIST_PERIOD_MS == 0:
            self.dist = read_distance(me, other)
            self.dist_ts, self.has_dist = t, 1
        if t % BOUNDARY_PERIOD_MS == 0:
            self.boundary = read_boundary(me)
            out = (ctypes.c_int * 2)()
            self.state = self.lib.sim_step(self.buf, (ctypes.c_bool * 4)(*self.boundary),
                                           (ctypes.c_uint16 * 3)(*self.dist), self.dist_ts, self.has_dist, t, out)
            me.cmd = (out[0], out[1])


class Sim:
    def __init__(self, lib, sc):
        self.sc = sc
        self.robot = Body(*sc["robot"], sc.get("robot_strength", 1.0))
        self.opp = Body(*sc["opp"], sc.get("opp_strength", 1.0)) if sc.get("opp") else None
        behavior = sc.get("opp_behavior", "parado")
        self.brain = Brain(lib)
        self.opp_brain = Brain(lib) if behavior == "espelho" else None
        self.opp_fn = None if self.opp_brain else OPPONENTS[behavior]
        self.t = 0
        self.result = None  # "vence" | "perde" | "sobrevive"

    def tick(self):
        """Avança 1 ms."""
        if self.result:
            return
        t = self.t
        self.brain.tick(self.robot, self.opp, t)
        if self.opp_brain:
            self.opp_brain.tick(self.opp, self.robot, t)
        elif self.opp and t % BOUNDARY_PERIOD_MS == 0:
            self.opp.cmd = self.opp_fn(self.opp, self.robot, t)
        self.robot.step(1)
        if self.opp:
            self.opp.step(1)
            collide(self.robot, self.opp)
        self.t += 1

        if self.robot.out():
            self.result = "perde"
        elif self.opp and self.opp.out():
            self.result = "vence"
        elif self.t >= self.sc.get("duration_ms", 20000):
            self.result = "sobrevive"

    def passed(self):
        return self.result == self.sc["expect"] or (self.sc["expect"] == "sobrevive" and self.result == "vence")


# ---------------------------------------------------------------- JSON
BEHAVIORS = [*OPPONENTS, "espelho"]


def to_json(sc):
    def pose(p, strength):
        return {"x": round(p[0]), "y": round(p[1]), "angulo_graus": round(math.degrees(p[2]) % 360, 1),
                "forca": strength}
    d = {"name": sc["name"], "expect": sc["expect"], "duration_ms": sc.get("duration_ms", 20000),
         "robot": pose(sc["robot"], sc.get("robot_strength", 1.0))}
    if sc.get("opp"):
        d["opp"] = {**pose(sc["opp"], sc.get("opp_strength", 1.0)),
                    "comportamento": sc.get("opp_behavior", "parado")}
    return d


def from_json(d):
    """Valida e converte o JSON (ângulos em graus) para o formato interno de cenário."""
    def pose(p):
        return (float(p["x"]), float(p["y"]), math.radians(float(p.get("angulo_graus", 0))))
    sc = {"name": str(d.get("name", "importado")), "expect": d.get("expect", "sobrevive"),
          "duration_ms": int(d.get("duration_ms", 20000)), "robot": pose(d["robot"]),
          "robot_strength": float(d["robot"].get("forca", 1.0))}
    if sc["expect"] not in ("vence", "sobrevive", "perde"):
        raise ValueError(f"expect inválido: {sc['expect']}")
    if d.get("opp"):
        sc["opp"] = pose(d["opp"])
        sc["opp_strength"] = float(d["opp"].get("forca", 1.0))
        sc["opp_behavior"] = d["opp"].get("comportamento", "parado")
        if sc["opp_behavior"] not in BEHAVIORS:
            raise ValueError(f"comportamento inválido: {sc['opp_behavior']} (use {', '.join(BEHAVIORS)})")
    return sc


def load_json(path):
    return from_json(json.loads(pathlib.Path(path).read_text()))


def save_json(sc):
    """Salva em sim/cenarios/<nome>.json. Cenário embutido ganha sufixo _editado para não duplicar o nome."""
    if any(s["name"] == sc["name"] for s in SCENARIOS):
        sc["name"] += "_editado"
    SCENARIO_DIR.mkdir(exist_ok=True)
    path = SCENARIO_DIR / f"{sc['name']}.json"
    path.write_text(json.dumps(to_json(sc), indent=2, ensure_ascii=False) + "\n")
    return path


# ---------------------------------------------------------------- headless
def run_headless(lib, scs):
    fails = 0
    for sc in scs:
        sim = Sim(lib, sc)
        while not sim.result:
            sim.tick()
        ok = sim.passed()
        fails += not ok
        print(f"{'PASSOU' if ok else 'FALHOU'}  {sc['name']:<28} esperado={sc['expect']:<10} "
              f"obtido={sim.result:<10} t={sim.t / 1000:.2f}s")
    print(f"\n{len(scs) - fails}/{len(scs)} cenários ok")
    return 1 if fails else 0


# ---------------------------------------------------------------- janela
def run_window(lib, scs):
    import pygame

    pygame.init()
    W = 820
    S = (W - 40) / (2 * ARENA_HALF + 2 * LINE_W)
    screen = pygame.display.set_mode((W, W + 140))
    pygame.display.set_caption("Simulador sumô")
    font = pygame.font.SysFont("monospace", 15)
    clock = pygame.time.Clock()

    def px(x, y):
        return int(W / 2 + x * S), int(W / 2 - y * S)

    def mm(p):
        return (p[0] - W / 2) / S, (W / 2 - p[1]) / S

    def hit(b, x, y):
        dx, dy = x - b.x, y - b.y
        c, s = math.cos(-b.th), math.sin(-b.th)
        return abs(dx * c - dy * s) <= ROBOT_HALF and abs(dx * s + dy * c) <= ROBOT_HALF

    idx, speed, paused, editing = 0, 1, False, False
    sim = Sim(lib, scs[idx])
    drag = None             # "robot" | "opp" sendo arrastado
    sel = "robot"           # selecionado no editor
    msg = ""                # aviso do editor (exportou, erro no import...)

    def body_of(key):
        return sim.robot if key == "robot" else sim.opp

    def commit_pose(key):
        """Grava a pose atual do corpo no cenário (para o reinício e o export)."""
        b = body_of(key)
        scs[idx][key] = (b.x, b.y, b.th)

    def reset():
        nonlocal sim
        sim = Sim(lib, scs[idx])

    while True:
        for ev in pygame.event.get():
            sc = scs[idx]
            if ev.type == pygame.QUIT:
                return 0
            if ev.type == pygame.DROPFILE:
                try:
                    scs.append(load_json(ev.file))
                    idx = len(scs) - 1
                    reset()
                    msg = f"importado: {ev.file}"
                except (OSError, ValueError, KeyError, TypeError) as e:
                    msg = f"erro ao importar: {e!r}"
            if ev.type == pygame.KEYDOWN:
                k = ev.unicode
                if ev.key == pygame.K_ESCAPE: return 0
                elif ev.key == pygame.K_SPACE: paused = not paused
                elif k == "e":
                    editing = not editing
                    paused = editing
                    msg = ""
                    reset()
                elif k == "r": reset()
                elif k and k in "np":
                    idx = (idx + (1 if k == "n" else -1)) % len(scs)
                    msg = ""
                    reset()
                elif k and k in "+=": speed = min(speed * 2, 16)
                elif k == "-": speed = max(speed / 2, 0.125)
                elif editing and k and k in "[]":
                    key = f"{sel}_strength"
                    sc[key] = max(0.25, sc.get(key, 1.0) + (0.25 if k == "]" else -0.25))
                    reset()
                elif editing and k == "b" and sc.get("opp"):
                    cur = sc.get("opp_behavior", "parado")
                    sc["opp_behavior"] = BEHAVIORS[(BEHAVIORS.index(cur) + 1) % len(BEHAVIORS)]
                    reset()
                elif editing and k == "o":
                    if sc.get("opp"):
                        sc.pop("opp")
                        sel = "robot"
                    else:
                        sc["opp"] = (300, 0, math.pi)
                    reset()
                elif editing and k == "s":
                    try:
                        msg = f"exportado: {save_json(sc)}"
                    except OSError as e:
                        msg = f"erro ao exportar: {e}"
            if ev.type == pygame.MOUSEBUTTONDOWN and ev.button in (1, 3):
                x, y = mm(ev.pos)
                drag = next((key for key in ("robot", "opp") if body_of(key) and hit(body_of(key), x, y)), None)
                if drag:
                    sel = drag
            if ev.type == pygame.MOUSEBUTTONUP:
                if drag and editing:
                    commit_pose(drag)
                drag = None
            if ev.type == pygame.MOUSEMOTION and drag:
                b = body_of(drag)
                b.x, b.y = mm(ev.pos)
                if editing:
                    commit_pose(drag)
                    reset()
            if ev.type == pygame.MOUSEWHEEL and editing and body_of(sel):
                step = 45 if pygame.key.get_mods() & pygame.KMOD_SHIFT else 5
                b = body_of(sel)
                b.th += math.radians(step * ev.y)
                commit_pose(sel)
                reset()

        if not paused:
            sim.acc = getattr(sim, "acc", 0.0) + 1000 / 60 * speed
            while sim.acc >= 1 and not sim.result:
                sim.tick()
                sim.acc -= 1

        screen.fill((60, 60, 70))
        for half, color in ((ARENA_HALF, (235, 235, 235)), (ARENA_HALF - LINE_W, (15, 15, 15))):
            tl = px(-half, half)
            pygame.draw.rect(screen, color, (*tl, int(2 * half * S), int(2 * half * S)))

        def draw_body(key, color):
            b = body_of(key)
            pts = [px(*c) for c in b.corners()]
            pygame.draw.polygon(screen, color, pts)
            if editing and key == sel:
                pygame.draw.polygon(screen, (255, 255, 255), pts, 3)
            pygame.draw.line(screen, (255, 255, 0), px(b.x, b.y), px(*b.to_world(ROBOT_HALF, 0)), 3)

        if sim.opp:
            draw_body("opp", (200, 60, 60))
        draw_body("robot", (50, 110, 220))
        for (lx, ly, la), d in zip(DIST_POS, sim.brain.dist):
            o = sim.robot.to_world(lx, ly)
            L = DIST_RANGE if d == NO_TARGET else d
            a = sim.robot.th + la
            end = (o[0] + L * math.cos(a), o[1] + L * math.sin(a))
            pygame.draw.line(screen, (0, 220, 120) if d != NO_TARGET else (90, 90, 110), px(*o), px(*end), 1)
        for p, on in zip(BORDA_POS, sim.brain.boundary):
            pygame.draw.circle(screen, (255, 40, 40) if on else (40, 255, 40), px(*sim.robot.to_world(*p)), 5)

        sc = sim.sc
        dist_txt = " ".join("--" if d == NO_TARGET else str(d) for d in sim.brain.dist)
        lines = [
            f"[{idx + 1}/{len(scs)}] {sc['name']}  t={sim.t / 1000:5.2f}s  x{speed:g}{'  PAUSA' if paused else ''}",
            f"estado={STATE_NAMES[sim.brain.state]:<11} motor=({sim.robot.cmd[0]:4d},{sim.robot.cmd[1]:4d})  "
            f"dist[F E D]={dist_txt}",
        ]
        if sim.opp_brain:
            lines.append(f"oponente: estado={STATE_NAMES[sim.opp_brain.state]:<11} "
                         f"motor=({sim.opp.cmd[0]:4d},{sim.opp.cmd[1]:4d})")
        if sim.result:
            lines[0] += f"  -> {sim.result.upper()} ({'ok' if sim.passed() else 'esperado ' + sc['expect']})"
        if editing:
            b = body_of(sel)
            opp_txt = (f"oponente força={sc.get('opp_strength', 1.0):g} {sc.get('opp_behavior', 'parado')}"
                       if sc.get("opp") else "sem oponente")
            lines += [
                f"EDITOR  {'robô' if sel == 'robot' else 'oponente'} em ({b.x:.0f}, {b.y:.0f}) "
                f"{math.degrees(b.th) % 360:.0f}°   robô força={sc.get('robot_strength', 1.0):g}   {opp_txt}",
                "arrastar move · roda gira (shift 45°) · [ ] força · b comportamento",
                "o liga/desliga oponente · s exporta · arraste .json p/ importar · e sai",
            ]
        if msg:
            lines.append(msg)
        for i, s in enumerate(lines):
            screen.blit(font.render(s, True, (240, 240, 240)), (10, W - 5 + i * 20))
        pygame.display.flip()
        clock.tick(60)


def all_scenarios():
    scs = [dict(s) for s in SCENARIOS]
    for f in sorted(SCENARIO_DIR.glob("*.json")):
        try:
            scs.append(load_json(f))
        except (OSError, ValueError, KeyError, TypeError) as e:
            print(f"ignorando {f.name}: {e!r}", file=sys.stderr)
    return scs


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    jsons = [a for a in args if a.endswith(".json")]
    if jsons:
        scs = [load_json(a) for a in jsons]
    else:
        scs = [s for s in all_scenarios() if not args or any(a in s["name"] for a in args)]
    if not scs:
        sys.exit(f"nenhum cenário com {args}")
    lib = load_strategy()
    sys.exit(run_headless(lib, scs) if "--headless" in sys.argv else run_window(lib, scs))


if __name__ == "__main__":
    main()
