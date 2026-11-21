# Simulador top-down

Roda a estratégia real (`components/application/strategy.c`, compilada com gcc para o PC) num tablado quadrado simulado
(2,20 x 2,20 m, parte preta interna 1,80 x 1,80 m, robôs 20 x 20 cm):
tração diferencial, 4 sensores de borda (nas diagonais) e 3 de distância (raycast; laterais nos cantos da frente a 24°), oponente com comportamento simples.

Simula só a estratégia: `control_task`, eventos, espera de 5 s e tranco da rampa ficam de fora.

```sh
pip install --user pygame-ce pygame_gui
python3 sim/sim.py                    # menu de cenários
python3 sim/sim.py --headless         # roda todos e mostra PASSOU/FALHOU (código de saída 1 se falhar)
python3 sim/sim.py --headless borda   # só cenários com "borda" no nome
```

A estratégia é recompilada automaticamente a cada execução.

## Torneio

Complementa os cenários fixos: roda a estratégia em centenas de posições aleatórias contra cada oponente e mostra a
% de vitória, empate e derrota. Usar para comparar versões da estratégia antes de mudar parâmetros.

```sh
python3 sim/torneio.py                     # 60 lutas por oponente (semente fixa: resultado reproduzível)
python3 sim/torneio.py -n 200 -o parado,gira
python3 sim/torneio.py --base dev          # inclui como oponente a estratégia de outro commit/branch
python3 sim/torneio.py -p DIST_RANGE=800   # robustez: muda um parâmetro físico de sim.py
```

Oponentes: `parado`, `longe` (parado fora do alcance dos sensores), `avanca`, `gira`, `espelho`, `sozinho` e, com
`--base`, `base` (força 1.0) e `base_forte` (força 1.3).

## Menu de cenários (tela inicial)

Lista os cenários de `sim/cenarios/`, do editado mais recentemente para o mais antigo, com as datas de criação e
última edição.

- **Abrir** (ou duplo clique / Enter): abre o cenário no editor
- **Novo**: cenário novo (frente a frente, oponente espelho); só vira arquivo ao salvar
- **Duplicar**: cria `<nome>_copia` já salvo
- **Excluir** (ou Delete): apaga o JSON, com confirmação
- **Rodar todos**: roda todos sem janela e mostra PASSOU/FALHOU na lista

## Editor

Tablado + painel à direita: nome, esperado, duração, posição/ângulo/força/velocidade do robô e do oponente, oponente
ativo e comportamento. No tablado, arrastar move o robô/oponente e a roda do mouse gira o selecionado (shift: 45°).

Qualquer edição volta a simulação ao início e pausa; `*` no rodapé = alterações não salvas.
**Salvar** (ou Ctrl+S) grava o JSON. **< Menu** (ou Esc) volta; com alterações não salvas, pede confirmação.
Atalhos: espaço roda/pausa, `r` reinicia.

## Formato do JSON

Um arquivo por cenário: `sim/cenarios/<nome>.json` (nome sem acentos/espaços). Renomear no editor renomeia o arquivo.

```json
{
  "name": "meu_cenario",
  "criado_em": "2026-11-12T15:56:06-03:00",
  "editado_em": "2026-11-12T16:10:00-03:00",
  "expect": "sobrevive",
  "duration_ms": 20000,
  "robot": {"x": -300, "y": 0, "angulo_graus": 0, "forca": 1.0, "velocidade_mm_s": 1500},
  "opp": {"x": 300, "y": 0, "angulo_graus": 180, "forca": 2.0, "velocidade_mm_s": 1500, "comportamento": "espelho"}
}
```

- `expect`: `vence` (oponente sai) | `sobrevive` (robô não sai até `duration_ms`; vencer também conta) | `perde`
- `comportamento`: `parado` | `avanca` | `gira` | `espelho` (roda o nosso `strategy.c`)
- `velocidade_mm_s`: velocidade de cada roda com o motor a 100 % (padrão 1500). Escala reta, curva e giro juntos;
  medir em bancada (distância percorrida em 1 s a 100 %) para calibrar
- `opp` pode ser omitido (robô sozinho)
- Coordenadas em mm, centro do tablado = (0, 0), ângulo 0 = olhando para +x, anti-horário positivo
- Datas são preenchidas ao salvar; JSON sem datas usa a data do arquivo

Parâmetros físicos (`WHEELBASE`, `MOTOR_TAU_MS`, posições dos sensores, períodos): topo de `sim/sim.py`.
São estimativas; calibrar com medidas de bancada, principalmente porque os giros da FUGA são por tempo.
