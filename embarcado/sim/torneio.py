#!/usr/bin/env python3
"""Torneio: roda a estratégia contra vários oponentes em posições aleatórias e mostra % de vitória/derrota.

Uso:
  python3 sim/torneio.py                     # 60 lutas por oponente, semente fixa (resultado reproduzível)
  python3 sim/torneio.py -n 200 -s 7         # 200 lutas por oponente, semente 7
  python3 sim/torneio.py -o parado,gira      # só esses oponentes
  python3 sim/torneio.py --base dev          # inclui oponente "base": strategy.c de outro commit/branch (git)
  python3 sim/torneio.py -p DIST_RANGE=800   # muda um parâmetro de sim.py (robustez a outra física/sensores)

Oponentes: parado, longe (parado fora do alcance dos sensores), avanca, gira, espelho (a mesma estratégia),
sozinho (só não sair) e, com --base, a estratégia de outro commit com força 1.0 (base) e 1.3 (base_forte).
Complementa os cenários fixos (sim.py --headless): mede a estratégia em muitas posições em vez de checar casos
escolhidos.
"""
import argparse
import math
import multiprocessing
import pathlib
import random
import subprocess
import tempfile

import sim

ARENA = 700         # sorteia centros em [-ARENA, ARENA] (parte preta vai até 900)
MIN_SEP = 350       # distância mínima entre centros
FAR_SEP = 1300      # oponente "longe": começa fora do alcance dos sensores de distância (sim.DIST_RANGE)
DURATION_MS = 30000

_libs = {}


def build_base(rev):
    """Compila strategy.c/strategy.h de rev (git) para um .so temporário."""
    tmp = pathlib.Path(tempfile.mkdtemp(prefix="sim_base_"))
    root = subprocess.run(["git", "rev-parse", "--show-prefix"], cwd=sim.HERE.parent, capture_output=True,
                          text=True, check=True).stdout.strip()
    for path in ("components/application/strategy.c", "components/application/include/strategy.h"):
        out = subprocess.run(["git", "show", f"{rev}:{root}{path}"], cwd=sim.HERE.parent, capture_output=True,
                             check=True).stdout
        (tmp / pathlib.Path(path).name).write_bytes(out)
    c = sim.HERE.parent / "components"
    subprocess.run([*"cc -std=c11 -O2 -shared -fPIC".split(), f"-I{tmp}", f"-I{sim.HERE / 'stub'}",
                    f"-I{c / 'interfaces/include'}", f"-I{c / 'infrastructure/events/include'}",
                    tmp / "strategy.c", sim.HERE / "sim_api.c", "-o", tmp / "libbase.so"], check=True)
    return str(tmp / "libbase.so")


def _init(base_path, params=()):
    import ctypes
    for kv in params:  # ex.: DIST_RANGE=800
        k, v = kv.split("=")
        setattr(sim, k, type(getattr(sim, k))(v))
    _libs["main"] = sim.load_strategy()
    if base_path:
        lib = ctypes.CDLL(base_path)
        lib.sim_strategy_size.restype = ctypes.c_size_t
        lib.sim_step.argtypes = _libs["main"].sim_step.argtypes
        lib.sim_step.restype = ctypes.c_int
        lib.strategy_init.argtypes = [ctypes.c_void_p]
        _libs["base"] = lib


def random_poses(rng, min_sep=MIN_SEP):
    while True:
        r = (rng.uniform(-ARENA, ARENA), rng.uniform(-ARENA, ARENA), rng.uniform(0, 2 * math.pi))
        o = (rng.uniform(-ARENA, ARENA), rng.uniform(-ARENA, ARENA), rng.uniform(0, 2 * math.pi))
        if math.dist(r[:2], o[:2]) >= min_sep:
            return r, o


def fight(job):
    name, behavior, strength, seed = job
    rng = random.Random(seed)
    r, o = random_poses(rng, FAR_SEP if name == "longe" else MIN_SEP)
    sc = {"name": name, "expect": "vence", "duration_ms": DURATION_MS, "robot": r}
    if behavior != "sozinho":
        sc |= {"opp": o, "opp_behavior": "espelho" if behavior == "base" else behavior, "opp_strength": strength}
    s = sim.Sim(_libs["main"], sc)
    if behavior == "base":
        s.opp_brain = sim.Brain(_libs["base"])
    while not s.result:
        s.tick()
    return name, s.result, s.t


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("-n", type=int, default=60, help="lutas por oponente")
    ap.add_argument("-s", "--seed", type=int, default=1)
    ap.add_argument("--base", help="commit/branch da estratégia usada como oponente 'base'")
    ap.add_argument("-o", "--oponentes", help="só estes oponentes, separados por vírgula (ex.: parado,gira)")
    ap.add_argument("-p", "--param", action="append", default=[],
                    help="muda um parâmetro numérico do topo de sim.py (ex.: -p DIST_RANGE=800); repetível")
    args = ap.parse_args()

    opponents = [("parado", "parado", 1.0), ("longe", "parado", 1.0), ("avanca", "avanca", 1.0), ("gira", "gira", 1.0),
                 ("espelho", "espelho", 1.0), ("sozinho", "sozinho", 1.0)]
    if args.base:
        opponents += [("base", "base", 1.0), ("base_forte", "base", 1.3)]
    if args.oponentes:
        opponents = [o for o in opponents if o[0] in args.oponentes.split(",")]
    jobs = [(name, beh, f, args.seed * 100003 + i) for name, beh, f in opponents for i in range(args.n)]

    sim.load_strategy()  # compila antes de abrir os processos
    with multiprocessing.Pool(initializer=_init, initargs=(build_base(args.base) if args.base else None, args.param)) as pool:
        results = pool.map(fight, jobs, chunksize=4)

    print(f"{'oponente':<12} {'vence':>6} {'empata':>7} {'perde':>6}  {'t médio vitória':>15}")
    for name, *_ in opponents:
        rs = [(res, t) for n, res, t in results if n == name]
        win = [t for res, t in rs if res == "vence"]
        pct = {k: 100 * sum(res == k for res, _ in rs) / len(rs) for k in ("vence", "sobrevive", "perde")}
        tw = f"{sum(win) / len(win) / 1000:.1f}s" if win else "-"
        print(f"{name:<12} {pct['vence']:>5.0f}% {pct['sobrevive']:>6.0f}% {pct['perde']:>5.0f}%  {tw:>15}")


if __name__ == "__main__":
    main()
