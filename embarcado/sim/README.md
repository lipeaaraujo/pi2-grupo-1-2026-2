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

- Cenários: `sim/scenarios.py`.
- Parâmetros físicos (`V_MAX`, `WHEELBASE`, `MOTOR_TAU_MS`, posições dos sensores, períodos): topo de `sim/sim.py`.
  São estimativas; calibrar com medidas de bancada, principalmente porque os giros da FUGA são por tempo.
