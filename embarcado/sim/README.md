# Simulador top-down

Roda a estratégia real (`components/application/strategy.c`, compilada com gcc para o PC) num tablado quadrado simulado
(2,20 x 2,20 m, parte preta interna 1,80 x 1,80 m, robôs 20 x 20 cm):
tração diferencial, 4 sensores de borda e 3 de distância (raycast; laterais nos cantos da frente a 45°), oponente com comportamento simples.

Simula só a estratégia: `control_task`, eventos, espera de 5 s e tranco da rampa ficam de fora.

```sh
pip install --user pygame-ce pygame_gui
python3 sim/sim.py              # janela com painel de edição
python3 sim/sim.py --headless   # roda todos e mostra PASSOU/FALHOU (código de saída 1 se falhar)
```

A estratégia é recompilada automaticamente a cada execução.

## Editor de cenários

Painel à direita da janela:

- **Cenário**: escolhe o cenário, Rodar/Pausar, Reiniciar, velocidade
- **Nome, Esperado, Duração**
- **Robô / Oponente**: X, Y (mm), ângulo (°), força; checkbox liga/desliga o oponente; comportamento
- **Importar / Exportar JSON**: abre seletor de arquivo (padrão `sim/cenarios/`); arrastar um `.json` para a janela
  também importa, e `python3 sim/sim.py arquivo.json` abre direto

No tablado: arrastar move o robô/oponente, roda do mouse gira o selecionado (shift: 45°).
Qualquer edição volta o cenário ao início e pausa. Atalhos: espaço roda/pausa, `r` reinicia, `n`/`p` troca cenário.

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
