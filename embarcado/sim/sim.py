#!/usr/bin/env python3
"""Simulador top-down da estratégia (components/application/strategy.c, compilada para o PC).

Uso:
  python3 sim.py                 # menu de cenários (criar, editar, duplicar, excluir, rodar todos)
  python3 sim.py --headless      # roda todos sem janela e mostra PASSOU/FALHOU
  python3 sim.py --headless borda  # só cenários cujo nome contém "borda"

Cenários: um JSON por cenário em sim/cenarios/ (ver README). Interface: ui.py.

Unidades: mm, ms, rad. Frame do robô: +x = frente, +y = esquerda. Ângulo anti-horário positivo.
"""
import ctypes
import datetime
import json
import math
import pathlib
import re
import subprocess
import sys
import unicodedata

HERE = pathlib.Path(__file__).resolve().parent
SCENARIO_DIR = HERE / "cenarios"

# --- Arena (medidas fixas): tablado 2,20 x 2,20 m, parte preta interna 1,80 x 1,80 m ---
ARENA_HALF = 1100                  # meio lado do tablado completo
LINE_W = ARENA_HALF - 900          # faixa branca de 20 cm (até a parte preta de meio lado 900)

# --- Robô: calibrar com medidas de bancada ---
ROBOT_HALF = 100        # 20 x 20 cm (fixo)
WHEELBASE = 170         # distância entre rodas
V_MAX = 1000            # mm/s a 100 % (padrão; configurável por robô no cenário)
MOTOR_TAU_MS = 80       # constante de tempo do motor (rampa de velocidade)
PASSIVE_RESIST = 0.3    # parado/recuando, o robô ainda resiste a ser empurrado com esta fração da força (atrito)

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
    def __init__(self, x, y, th, strength=1.0, vmax=V_MAX):
        self.x, self.y, self.th = x, y, th
        self.strength = strength  # força relativa no empurrão (2 = empurra o dobro)
        self.vmax = vmax          # mm/s de cada roda com o motor a 100 % (reta, curva e giro escalam juntos)
        self.vl = self.vr = 0.0   # velocidade real de cada roda (mm/s)
        self.cmd = (0, 0)         # comando em %

    def to_world(self, lx, ly):
        c, s = math.cos(self.th), math.sin(self.th)
        return self.x + lx * c - ly * s, self.y + lx * s + ly * c

    def speed(self):
        return (self.vl + self.vr) / 2

    def step(self, dt_ms):
        a = dt_ms / MOTOR_TAU_MS
        self.vl += (self.cmd[0] / 100 * self.vmax - self.vl) * a
        self.vr += (self.cmd[1] / 100 * self.vmax - self.vr) * a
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


def collide(a, b, dt_ms):
    """Colisão quadrado x quadrado (SAT): separa pela face de menor penetração, sem deslizar pela quina."""
    best = sat_overlap(a.corners(), b.corners(), (a.th, a.th + math.pi / 2, b.th, b.th + math.pi / 2))
    if best is None:
        return
    overlap, ax, ay = best
    if (b.x - a.x) * ax + (b.y - a.y) * ay < 0:
        ax, ay = -ax, -ay
    # Balanço de forças na normal do contato (a -> b). Força de empurrão = força x acelerador na direção do outro
    # (fração da velocidade máxima), então a velocidade máxima não muda quem vence, só a rapidez do empurrão.
    u_a = a.speed() * (math.cos(a.th) * ax + math.sin(a.th) * ay)     # a indo em direção a b (mm/s)
    u_b = -b.speed() * (math.cos(b.th) * ax + math.sin(b.th) * ay)    # b indo em direção a a (mm/s)
    if u_a + u_b > 0:
        f_a = a.strength * max(u_a / a.vmax, PASSIVE_RESIST)
        f_b = b.strength * max(u_b / b.vmax, PASSIVE_RESIST)
        net = f_a - f_b
        # dupla anda junto na velocidade do vencedor, reduzida pela parte da força anulada pelo outro
        v = max(u_a, 0) * net / f_a if net >= 0 else -max(u_b, 0) * -net / f_b
        da, db = (v - u_a) * dt_ms / 1000, (v + u_b) * dt_ms / 1000
        a.x += ax * da; a.y += ay * da
        b.x += ax * db; b.y += ay * db
        overlap -= db - da
    if overlap > 0:  # sobra de penetração (ex.: arrastado no editor): separa meio a meio
        a.x -= ax * overlap / 2; a.y -= ay * overlap / 2
        b.x += ax * overlap / 2; b.y += ay * overlap / 2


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
        self.robot = Body(*sc["robot"], sc.get("robot_strength", 1.0), sc.get("robot_vmax", V_MAX))
        self.opp = Body(*sc["opp"], sc.get("opp_strength", 1.0), sc.get("opp_vmax", V_MAX)) if sc.get("opp") else None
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
            collide(self.robot, self.opp, 1)
        self.t += 1

        if self.robot.out():
            self.result = "perde"
        elif self.opp and self.opp.out():
            self.result = "vence"
        elif self.t >= self.sc.get("duration_ms", 20000):
            self.result = "sobrevive"

    def passed(self):
        return self.result == self.sc["expect"] or (self.sc["expect"] == "sobrevive" and self.result == "vence")


# ---------------------------------------------------------------- cenários (JSON em sim/cenarios/)
BEHAVIORS = [*OPPONENTS, "espelho"]
EXPECTS = ["sobrevive", "vence", "perde"]


def now_iso():
    return datetime.datetime.now().astimezone().isoformat(timespec="seconds")


def to_json(sc):
    def pose(p, who):
        return {"x": round(p[0]), "y": round(p[1]), "angulo_graus": round(math.degrees(p[2]) % 360, 1),
                "forca": sc.get(f"{who}_strength", 1.0), "velocidade_mm_s": sc.get(f"{who}_vmax", V_MAX)}
    d = {"name": sc["name"], "criado_em": sc.get("created"), "editado_em": sc.get("edited"),
         "expect": sc["expect"], "duration_ms": sc.get("duration_ms", 20000),
         "robot": pose(sc["robot"], "robot")}
    if sc.get("opp"):
        d["opp"] = {**pose(sc["opp"], "opp"),
                    "comportamento": sc.get("opp_behavior", "parado")}
    return d


def from_json(d):
    """Valida e converte o JSON (ângulos em graus) para o formato interno de cenário."""
    def pose(p):
        return (float(p["x"]), float(p["y"]), math.radians(float(p.get("angulo_graus", 0))))
    sc = {"name": str(d["name"]), "created": d.get("criado_em"), "edited": d.get("editado_em"),
          "expect": d.get("expect", "sobrevive"), "duration_ms": int(d.get("duration_ms", 20000)),
          "robot": pose(d["robot"]), "robot_strength": float(d["robot"].get("forca", 1.0)),
          "robot_vmax": float(d["robot"].get("velocidade_mm_s", V_MAX))}
    if sc["expect"] not in EXPECTS:
        raise ValueError(f"expect inválido: {sc['expect']}")
    if d.get("opp"):
        sc["opp"] = pose(d["opp"])
        sc["opp_strength"] = float(d["opp"].get("forca", 1.0))
        sc["opp_vmax"] = float(d["opp"].get("velocidade_mm_s", V_MAX))
        sc["opp_behavior"] = d["opp"].get("comportamento", "parado")
        if sc["opp_behavior"] not in BEHAVIORS:
            raise ValueError(f"comportamento inválido: {sc['opp_behavior']} (use {', '.join(BEHAVIORS)})")
    return sc


def scenario_path(name):
    ascii_name = unicodedata.normalize("NFKD", name).encode("ascii", "ignore").decode()  # "atrás" -> "atras"
    slug = re.sub(r"[^A-Za-z0-9_-]+", "_", ascii_name.strip()).strip("_") or "cenario"
    return SCENARIO_DIR / f"{slug}.json"


def load_json(path):
    path = pathlib.Path(path)
    sc = from_json(json.loads(path.read_text()))
    # JSON antigo sem datas: usa a data do arquivo até o próximo salvamento
    mtime = datetime.datetime.fromtimestamp(path.stat().st_mtime).astimezone().isoformat(timespec="seconds")
    sc["created"] = sc["created"] or mtime
    sc["edited"] = sc["edited"] or mtime
    sc["_path"] = path
    return sc


def load_all():
    """(cenários ordenados pela última edição, erros de leitura)."""
    scs, errors = [], []
    for f in sorted(SCENARIO_DIR.glob("*.json")):
        try:
            scs.append(load_json(f))
        except (OSError, ValueError, KeyError, TypeError) as e:
            errors.append(f"{f.name}: {e!r}")
    scs.sort(key=lambda s: s["edited"], reverse=True)
    return scs, errors


def unique_name(base):
    name, n = base, 2
    while scenario_path(name).exists():
        name, n = f"{base}_{n}", n + 1
    return name


def save_scenario(sc):
    """Grava em sim/cenarios/<nome>.json, atualiza as datas e remove o arquivo antigo se o nome mudou.
    ValueError se já existe outro cenário com o mesmo nome."""
    path, old = scenario_path(sc["name"]), sc.get("_path")
    if path.exists() and (old is None or path.resolve() != pathlib.Path(old).resolve()):
        raise ValueError(f"já existe um cenário chamado '{path.stem}'")
    now = now_iso()
    sc["created"] = sc.get("created") or now
    sc["edited"] = now
    SCENARIO_DIR.mkdir(exist_ok=True)
    path.write_text(json.dumps(to_json(sc), indent=2, ensure_ascii=False) + "\n")
    if old and pathlib.Path(old).resolve() != path.resolve():
        pathlib.Path(old).unlink(missing_ok=True)
    sc["_path"] = path
    return path


def delete_scenario(sc):
    if sc.get("_path"):
        pathlib.Path(sc["_path"]).unlink(missing_ok=True)


def duplicate_scenario(sc):
    c = {k: v for k, v in sc.items() if k not in ("_path", "created", "edited")}
    c["name"] = unique_name(f"{sc['name']}_copia")
    save_scenario(c)
    return c


def new_scenario():
    """Cenário novo (ainda não salvo): frente a frente, oponente perseguindo."""
    return {"name": unique_name("novo_cenario"), "expect": "sobrevive", "duration_ms": 20000,
            "robot": (-300.0, 0.0, 0.0), "opp": (300.0, 0.0, math.pi), "opp_behavior": "persegue"}


def run_scenario(lib, sc):
    sim = Sim(lib, sc)
    while not sim.result:
        sim.tick()
    return sim


# ---------------------------------------------------------------- headless
def run_headless(lib, scs):
    fails = 0
    for sc in scs:
        sim = run_scenario(lib, sc)
        ok = sim.passed()
        fails += not ok
        print(f"{'PASSOU' if ok else 'FALHOU'}  {sc['name']:<28} esperado={sc['expect']:<10} "
              f"obtido={sim.result:<10} t={sim.t / 1000:.2f}s")
    print(f"\n{len(scs) - fails}/{len(scs)} cenários ok")
    return 1 if fails else 0


def main():
    lib = load_strategy()
    if "--headless" not in sys.argv:
        import ui
        sys.exit(ui.run_app(lib))
    scs, errors = load_all()
    for e in errors:
        print(f"ignorando {e}", file=sys.stderr)
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    scs = [s for s in scs if not args or any(a in s["name"] for a in args)]
    if not scs:
        sys.exit(f"nenhum cenário com {args}" if args else "nenhum cenário em sim/cenarios/")
    sys.exit(run_headless(lib, scs))


if __name__ == "__main__":
    main()
