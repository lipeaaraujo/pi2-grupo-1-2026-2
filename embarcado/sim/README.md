# Simulador top-down

Roda a estratégia real (`components/application/strategy.c`, compilada com gcc para o PC) num tablado quadrado simulado:
tração diferencial, 4 sensores de borda e 3 de distância (raycast; laterais nos cantos da frente a 45°), oponente com comportamento simples.

Simula só a estratégia: `control_task`, eventos, espera de 5 s e tranco da rampa ficam de fora.

```sh
pip install --user pygame-ce
python3 sim/sim.py              # janela (n/p trocam cenário, espaço pausa, r reinicia, +/- velocidade,
                                # arrastar: botão esquerdo = oponente, direito = robô)
python3 sim/sim.py esquerda     # só cenários com "esquerda" no nome
python3 sim/sim.py --headless   # roda todos e mostra PASSOU/FALHOU (código de saída 1 se falhar)
```

A estratégia é recompilada automaticamente a cada execução.

## Editor de cenários

Na janela, `e` entra/sai do editor (pausa e volta o cenário para a posição inicial):

- arrastar: move o robô/oponente sob o cursor (clique seleciona)
- roda do mouse: gira o selecionado 5° (shift: 45°)
- `[` `]`: força do selecionado (−/+ 0,25)
- `b`: troca o comportamento do oponente; `o`: liga/desliga o oponente
- `s`: exporta para `sim/cenarios/<nome>.json` (cenário embutido ganha sufixo `_editado`)
- arrastar um `.json` para a janela importa; `python3 sim/sim.py arquivo.json` também abre

JSONs em `sim/cenarios/` entram automaticamente na lista (inclusive no `--headless`). Formato:

```json
{
  "name": "meu_cenario",
  "expect": "sobrevive",
  "duration_ms": 20000,
  "robot": {"x": -300, "y": 0, "angulo_graus": 0, "forca": 1.0},
  "opp": {"x": 300, "y": 0, "angulo_graus": 180, "forca": 2.0, "comportamento": "persegue"}
}
```

`expect`: `vence` | `sobrevive` | `perde`. `comportamento`: `parado` | `avanca` | `gira` | `persegue` | `espelho`.
`opp` pode ser omitido (robô sozinho).

- Cenários: `sim/scenarios.py`.
- Parâmetros físicos (`V_MAX`, `WHEELBASE`, `MOTOR_TAU_MS`, posições dos sensores, períodos): topo de `sim/sim.py`.
  São estimativas; calibrar com medidas de bancada, principalmente porque os giros da FUGA são por tempo.
