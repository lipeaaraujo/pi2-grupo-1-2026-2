#!/usr/bin/env python3
"""Simulador top-down da estratégia (components/application/strategy.c, compilada para o PC).

Uso:
  python3 sim.py                 # janela, todos os cenários
  python3 sim.py persegue        # janela, só cenários cujo nome contém "persegue"
  python3 sim.py meu.json        # janela com um cenário JSON
  python3 sim.py --headless      # roda tudo sem janela e mostra PASSOU/FALHOU

Cenários JSON em sim/cenarios/ entram automaticamente na lista.

Janela: painel à direita edita o cenário (posições, ângulos, forças, comportamento, importar/exportar JSON).
No tablado: arrastar move o robô/oponente, roda do mouse gira o selecionado (shift: 45°).
Atalhos: espaço roda/pausa · r reinicia · n/p próximo/anterior cenário.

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

# --- Arena (medidas fixas): tablado 2,20 x 2,20 m, parte preta interna 1,80 x 1,80 m ---
ARENA_HALF = 1100                  # meio lado do tablado completo
LINE_W = ARENA_HALF - 900          # faixa branca de 20 cm (até a parte preta de meio lado 900)

# --- Robô: calibrar com medidas de bancada ---
ROBOT_HALF = 100        # 20 x 20 cm (fixo)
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
        """Fora da arena = corpo inteiro fora da parte preta (todo sobre a borda branca ou além)."""
        h = ARENA_HALF - LINE_W
        black = [(h, h), (-h, h), (-h, -h), (h, -h)]
        return sat_overlap(self.corners(), black, (self.th, self.th + math.pi / 2, 0.0, math.pi / 2)) is None


def cheb(x, y):
    """Distância ao centro na métrica do quadrado (max |x|, |y|)."""
    return max(abs(x), abs(y))


def sat_overlap(pa, pb, angles):
    """SAT entre dois polígonos convexos: (penetração mínima, ax, ay) ou None se separados."""
    best = None
    for th in angles:
        ax, ay = math.cos(th), math.sin(th)
        prj_a = [x * ax + y * ay for x, y in pa]
        prj_b = [x * ax + y * ay for x, y in pb]
        overlap = min(max(prj_a), max(prj_b)) - max(min(prj_a), min(prj_b))
        if overlap <= 0:
            return None  # eixo separador
        if best is None or overlap < best[0]:
            best = (overlap, ax, ay)
    return best


def collide(a, b):
    """Colisão quadrado x quadrado (SAT): separa pela face de menor penetração, sem deslizar pela quina."""
    best = sat_overlap(a.corners(), b.corners(), (a.th, a.th + math.pi / 2, b.th, b.th + math.pi / 2))
    if best is None:
        return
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


def default_export_path(sc):
    """sim/cenarios/<nome>.json; cenário embutido ganha sufixo _editado para não duplicar o nome."""
    name = sc["name"] + ("_editado" if any(s["name"] == sc["name"] for s in SCENARIOS) else "")
    return SCENARIO_DIR / f"{name}.json"


def save_json(sc, path):
    """Salva o cenário; o nome passa a ser o do arquivo."""
    path = pathlib.Path(path).with_suffix(".json")
    sc["name"] = path.stem
    path.parent.mkdir(parents=True, exist_ok=True)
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
SPEEDS = ["0.25x", "0.5x", "1x", "2x", "4x", "8x", "16x"]
EXPECTS = ["sobrevive", "vence", "perde"]


def get_field(sc, who, attr):
    if attr in ("x", "y", "ang"):
        p = sc.get(who)
        if not p:
            return ""
        return f"{(p[0], p[1], math.degrees(p[2]) % 360)[('x', 'y', 'ang').index(attr)]:.0f}"
    if attr == "forca":
        return f"{sc.get(who + '_strength', 1.0):g}"
    if attr == "name":
        return sc["name"]
    return str(sc.get("duration_ms", 20000))  # duration


def set_field(sc, who, attr, text):
    """Aplica o texto digitado no cenário. ValueError = valor inválido (ignorado até ficar válido)."""
    if attr in ("x", "y", "ang"):
        x, y, th = sc[who]
        v = float(text)
        if attr == "x": x = v
        elif attr == "y": y = v
        else: th = math.radians(v)
        sc[who] = (x, y, th)
    elif attr == "forca":
        v = float(text)
        if v <= 0:
            raise ValueError("força deve ser > 0")
        sc[who + "_strength"] = v
    elif attr == "name":
        if not text.strip():
            raise ValueError("nome vazio")
        sc["name"] = text.strip()
    else:
        v = int(text)
        if v <= 0:
            raise ValueError("duração deve ser > 0")
        sc["duration_ms"] = v


def run_window(lib, scs):
    import pygame
    import pygame_gui
    from pygame_gui.elements import (UIButton, UICheckBox, UIDropDownMenu, UILabel, UIPanel,
                                     UITextEntryLine)
    from pygame_gui.windows import UIFileDialog

    pygame.init()
    W, PANEL_W, HUD_H = 820, 360, 110
    S = (W - 40) / (2 * ARENA_HALF)
    screen = pygame.display.set_mode((W + PANEL_W, W + HUD_H))
    pygame.display.set_caption("Simulador sumô")
    ui = pygame_gui.UIManager(screen.get_size())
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

    st = {"idx": 0, "speed": 1.0, "paused": True, "sel": "robot", "drag": None, "msg": "", "dialog": None}
    sim = Sim(lib, scs[0])
    w = {}  # widgets do painel
    fields = {}  # entry -> (who, attr)

    def sc():
        return scs[st["idx"]]

    def body_of(key):
        return sim.robot if key == "robot" else sim.opp

    def restart(pause=True):
        nonlocal sim
        sim = Sim(lib, sc())
        if pause:
            set_paused(True)

    def set_paused(v):
        st["paused"] = v
        if "play" in w:
            w["play"].set_text("Rodar" if v else "Pausar")

    def refresh_fields():
        for entry, (who, attr) in fields.items():
            if not entry.is_focused:
                entry.set_text(get_field(sc(), who, attr))

    def build_panel():
        """(Re)cria o painel a partir do cenário atual."""
        if "panel" in w:
            w["panel"].kill()
        w.clear(); fields.clear()
        cur = sc()
        panel = UIPanel(pygame.Rect(W, 0, PANEL_W, W + HUD_H), manager=ui)
        w["panel"] = panel
        y = 10
        LW, EW, X0 = 125, PANEL_W - 150, 10

        def label(text, yy, width=LW, bold=False):
            UILabel(pygame.Rect(X0, yy, width, 30), text.upper() if bold else text, manager=ui, container=panel,
                    object_id=None)

        def row(text, who, attr, numeric=True):
            nonlocal y
            label(text, y)
            e = UITextEntryLine(pygame.Rect(X0 + LW, y, EW, 30), manager=ui, container=panel)
            if numeric:
                e.set_allowed_characters(list("0123456789-."))
            e.set_text(get_field(cur, who, attr))
            if who == "opp" and not cur.get("opp"):
                e.disable()
            fields[e] = (who, attr)
            y += 34

        def dropdown(key, text, options, selected, enabled=True):
            nonlocal y
            label(text, y)
            d = UIDropDownMenu(options, selected, pygame.Rect(X0 + LW, y, EW, 30), manager=ui, container=panel)
            if not enabled:
                d.disable()
            w[key] = d
            y += 34

        names = [s["name"] for s in scs]
        # nomes repetidos quebram o dropdown: mostra índice + nome
        opts = [f"{i + 1}. {n}" for i, n in enumerate(names)]
        dropdown("scenario", "Cenário", opts, opts[st["idx"]])
        w["play"] = UIButton(pygame.Rect(X0, y, 110, 30), "Rodar" if st["paused"] else "Pausar", manager=ui,
                             container=panel)
        w["restart"] = UIButton(pygame.Rect(X0 + 115, y, 110, 30), "Reiniciar", manager=ui, container=panel)
        y += 34
        dropdown("speed", "Velocidade", SPEEDS, f"{st['speed']:g}x")
        y += 8

        label("Cenário", y, PANEL_W, True); y += 30
        row("Nome", "sc", "name", numeric=False)
        dropdown("expect", "Esperado", EXPECTS, cur["expect"])
        row("Duração (ms)", "sc", "duration")
        y += 8

        label("Robô (azul)", y, PANEL_W, True); y += 30
        row("X (mm)", "robot", "x"); row("Y (mm)", "robot", "y")
        row("Ângulo (°)", "robot", "ang"); row("Força", "robot", "forca")
        y += 8

        label("Oponente (vermelho)", y, 200, True)
        w["opp_on"] = UICheckBox(pygame.Rect(X0 + 220, y + 7, 16, 16), "Ativo", manager=ui, container=panel,
                                 initial_state=bool(cur.get("opp")))
        y += 30
        row("X (mm)", "opp", "x"); row("Y (mm)", "opp", "y")
        row("Ângulo (°)", "opp", "ang"); row("Força", "opp", "forca")
        dropdown("behavior", "Comportamento", BEHAVIORS, cur.get("opp_behavior", "parado"), bool(cur.get("opp")))
        y += 8

        w["import"] = UIButton(pygame.Rect(X0, y, 160, 32), "Importar JSON", manager=ui, container=panel)
        w["export"] = UIButton(pygame.Rect(X0 + 170, y, 160, 32), "Exportar JSON", manager=ui, container=panel)

    def select_scenario(i):
        st["idx"] = i % len(scs)
        st["msg"] = ""
        restart()
        build_panel()

    def import_file(path):
        try:
            scs.append(load_json(path))
            st["msg"] = f"importado: {path}"
            select_scenario(len(scs) - 1)
        except (OSError, ValueError, KeyError, TypeError) as e:
            st["msg"] = f"erro ao importar: {e}"

    def open_dialog(kind):
        if st["dialog"]:
            st["dialog"][1].kill()
        rect = pygame.Rect(60, 60, 700, 500)
        SCENARIO_DIR.mkdir(exist_ok=True)
        if kind == "import":
            d = UIFileDialog(rect, ui, "Importar cenário (JSON)", allowed_suffixes={".json"},
                             initial_file_path=str(SCENARIO_DIR),
                             allow_existing_files_only=True)
        else:
            d = UIFileDialog(rect, ui, "Exportar cenário (JSON)", initial_file_path=str(default_export_path(sc())))
        st["dialog"] = (kind, d)

    def typing():
        return any(e.is_focused for e in fields)

    build_panel()
    while True:
        dt = clock.tick(60) / 1000
        for ev in pygame.event.get():
            if ev.type == pygame.QUIT:
                return 0
            consumed = ui.process_events(ev)

            if ev.type == pygame.DROPFILE:
                import_file(ev.file)
            elif ev.type == pygame_gui.UI_BUTTON_PRESSED:
                if ev.ui_element is w.get("play"): set_paused(not st["paused"])
                elif ev.ui_element is w.get("restart"): restart(pause=False)
                elif ev.ui_element is w.get("import"): open_dialog("import")
                elif ev.ui_element is w.get("export"): open_dialog("export")
            elif ev.type == pygame_gui.UI_DROP_DOWN_MENU_CHANGED:
                el = ev.ui_element
                if el is w.get("scenario"):
                    select_scenario(int(ev.text.split(".", 1)[0]) - 1)
                elif el is w.get("speed"):
                    st["speed"] = float(ev.text.rstrip("x"))
                elif el is w.get("expect"):
                    sc()["expect"] = ev.text
                    restart()
                elif el is w.get("behavior"):
                    sc()["opp_behavior"] = ev.text
                    restart()
            elif ev.type in (pygame_gui.UI_CHECK_BOX_CHECKED, pygame_gui.UI_CHECK_BOX_UNCHECKED) \
                    and ev.ui_element is w.get("opp_on"):
                if ev.type == pygame_gui.UI_CHECK_BOX_CHECKED:
                    sc().setdefault("opp", (300, 0, math.pi))
                else:
                    sc().pop("opp", None)
                    st["sel"] = "robot"
                restart()
                build_panel()
            elif ev.type == pygame_gui.UI_TEXT_ENTRY_CHANGED and ev.ui_element in fields:
                who, attr = fields[ev.ui_element]
                try:
                    set_field(sc(), who, attr, ev.text)
                    restart()
                except (ValueError, KeyError, TypeError):
                    pass  # valor incompleto/inválido: mantém o anterior
            elif ev.type == pygame_gui.UI_TEXT_ENTRY_FINISHED and fields.get(ev.ui_element) == ("sc", "name"):
                build_panel()  # atualiza o nome na lista de cenários
            elif ev.type == pygame_gui.UI_FILE_DIALOG_PATH_PICKED and st["dialog"]:
                kind, _ = st["dialog"]
                st["dialog"] = None
                if kind == "import":
                    import_file(ev.text)
                else:
                    try:
                        st["msg"] = f"exportado: {save_json(sc(), ev.text)}"
                    except OSError as e:
                        st["msg"] = f"erro ao exportar: {e}"
                    build_panel()
            elif ev.type == pygame_gui.UI_WINDOW_CLOSE and st["dialog"] and ev.ui_element is st["dialog"][1]:
                st["dialog"] = None

            if consumed:
                continue
            if ev.type == pygame.KEYDOWN and not typing() and not st["dialog"]:
                k = ev.unicode
                if ev.key == pygame.K_ESCAPE: return 0
                elif ev.key == pygame.K_SPACE: set_paused(not st["paused"])
                elif k == "r": restart(pause=False)
                elif k and k in "np": select_scenario(st["idx"] + (1 if k == "n" else -1))
            elif ev.type == pygame.MOUSEBUTTONDOWN and ev.button in (1, 3) and ev.pos[0] < W:
                x, y = mm(ev.pos)
                st["drag"] = next((k for k in ("robot", "opp") if body_of(k) and hit(body_of(k), x, y)), None)
                if st["drag"]:
                    st["sel"] = st["drag"]
            elif ev.type == pygame.MOUSEBUTTONUP:
                st["drag"] = None
            elif ev.type == pygame.MOUSEMOTION and st["drag"]:
                key = st["drag"]
                x, y = mm(ev.pos)
                sc()[key] = (x, y, sc()[key][2])
                restart()
                refresh_fields()
            elif ev.type == pygame.MOUSEWHEEL and pygame.mouse.get_pos()[0] < W and body_of(st["sel"]):
                step = 45 if pygame.key.get_mods() & pygame.KMOD_SHIFT else 5
                x, y, th = sc()[st["sel"]]
                sc()[st["sel"]] = (x, y, th + math.radians(step * ev.y))
                restart()
                refresh_fields()

        if not st["paused"] and not sim.result:
            sim.acc = getattr(sim, "acc", 0.0) + dt * 1000 * st["speed"]
            while sim.acc >= 1 and not sim.result:
                sim.tick()
                sim.acc -= 1
        ui.update(dt)

        screen.fill((60, 60, 70))
        screen.set_clip(pygame.Rect(0, 0, W, W))  # desenho do tablado não invade painel/rodapé
        for half, color in ((ARENA_HALF, (235, 235, 235)), (ARENA_HALF - LINE_W, (15, 15, 15))):
            tl = px(-half, half)
            pygame.draw.rect(screen, color, (*tl, int(2 * half * S), int(2 * half * S)))

        def draw_body(key, color):
            b = body_of(key)
            pts = [px(*c) for c in b.corners()]
            pygame.draw.polygon(screen, color, pts)
            if key == st["sel"]:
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

        screen.set_clip(None)
        cur = sim.sc
        dist_txt = " ".join("--" if d == NO_TARGET else str(d) for d in sim.brain.dist)
        lines = [
            f"{cur['name']}  t={sim.t / 1000:5.2f}s  x{st['speed']:g}{'  PAUSA' if st['paused'] else ''}",
            f"robô: {STATE_NAMES[sim.brain.state]:<11} motor=({sim.robot.cmd[0]:4d},{sim.robot.cmd[1]:4d})  "
            f"dist[F E D]={dist_txt}",
        ]
        if sim.opp_brain:
            lines.append(f"oponente: {STATE_NAMES[sim.opp_brain.state]:<11} "
                         f"motor=({sim.opp.cmd[0]:4d},{sim.opp.cmd[1]:4d})")
        if sim.result:
            lines[0] += f"  -> {sim.result.upper()} ({'ok' if sim.passed() else 'esperado ' + cur['expect']})"
        lines.append(st["msg"] or "tablado: arrastar move · roda do mouse gira (shift 45°)")
        # rodapé à esquerda; corta o que passar da largura do tablado
        for i, s in enumerate(lines):
            screen.blit(font.render(s, True, (240, 240, 240)), (10, W - 5 + i * 20), area=pygame.Rect(0, 0, W - 20, 20))
        ui.draw_ui(screen)
        pygame.display.flip()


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
