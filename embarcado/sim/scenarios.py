"""Cenários do simulador.

robot / opp: (x_mm, y_mm, ângulo_rad). Centro do tablado = (0, 0); ângulo 0 = olhando para +x.
opp ausente = robô sozinho.
opp_behavior: parado | avanca | gira | persegue (ver OPPONENTS em sim.py) | espelho (roda o nosso strategy.c).
opp_strength: força do oponente relativa à nossa (padrão 1; 2 = empurra o dobro).
expect: vence (oponente sai) | sobrevive (robô não sai até duration_ms; vencer também conta).
"""
from math import pi

SCENARIOS = [
    # Padrão (primeiro = abre na janela): frente a frente, oponente perseguindo.
    {"name": "oponente_persegue", "robot": (-300, 0, 0), "opp": (300, 0, pi), "opp_behavior": "persegue",
     "expect": "sobrevive", "duration_ms": 20000},
    {"name": "oponente_mais_forte", "robot": (-300, 0, 0), "opp": (300, 0, pi), "opp_behavior": "persegue",
     "opp_strength": 2.0, "expect": "sobrevive", "duration_ms": 20000},
    {"name": "espelho_frente_a_frente", "robot": (-300, 0, 0), "opp": (300, 0, pi), "opp_behavior": "espelho",
     "expect": "sobrevive", "duration_ms": 20000},
    {"name": "espelho_desalinhado", "robot": (-300, -100, 0.3), "opp": (300, 150, pi), "opp_behavior": "espelho",
     "expect": "sobrevive", "duration_ms": 20000},
    # Borda a 270 mm do nosso lado direito; oponente bate na nossa esquerda empurrando para ela.
    {"name": "empurrado_pela_lateral_perto_da_borda", "robot": (0, -500, 0), "opp": (0, -200, -pi / 2),
     "opp_behavior": "persegue", "expect": "sobrevive", "duration_ms": 10000},
    {"name": "sozinho_nao_sai", "robot": (0, 0, 0), "duration_ms": 30000, "expect": "sobrevive"},
    {"name": "sozinho_de_frente_pra_borda", "robot": (550, 0, 0), "duration_ms": 30000, "expect": "sobrevive"},
    {"name": "sozinho_de_costas_pra_borda", "robot": (-550, 0, 0), "duration_ms": 30000, "expect": "sobrevive"},
    {"name": "ataque_frontal_parado", "robot": (-300, 0, 0), "opp": (300, 0, pi), "expect": "vence",
     "duration_ms": 15000},
    {"name": "oponente_na_esquerda", "robot": (0, -300, 0), "opp": (0, 300, 0), "expect": "vence",
     "duration_ms": 15000},
    {"name": "oponente_na_direita", "robot": (0, 300, 0), "opp": (0, -300, 0), "expect": "vence",
     "duration_ms": 15000},
    {"name": "oponente_atras", "robot": (300, 0, 0), "opp": (-300, 0, 0), "expect": "vence", "duration_ms": 15000},
    {"name": "oponente_girando", "robot": (-300, 0, 0), "opp": (300, 200, 0), "opp_behavior": "gira",
     "expect": "vence", "duration_ms": 15000},
    {"name": "empurrado_por_tras", "robot": (300, 0, 0), "opp": (0, 0, 0), "opp_behavior": "avanca",
     "expect": "sobrevive", "duration_ms": 10000},
]
