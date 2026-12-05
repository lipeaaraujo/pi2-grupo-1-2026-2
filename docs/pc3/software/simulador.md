# Simulador da estratégia

O simulador (`embarcado/sim/`) executa a estratégia **real** do robô (`embarcado/components/application/strategy.c`) em um tablado simulado, vista de cima, sem hardware. O mesmo código C que roda no ESP32 é compilado para o PC e chamado pelo Python. Assim, mudanças de estratégia e de parâmetros podem ser avaliadas em segundos, antes de ir para a arena.

Fica de fora da simulação tudo o que não é `strategy_step()`: `control_task`, eventos, a espera de 5 s e o tranco da rampa. Detalhes da estratégia em [Estratégia de luta](estrategia-luta.md); da organização do firmware em [Arquitetura do firmware](arquitetura-firmware.md).

## Motivação

- Testar a estratégia sem robô, bateria nem arena.
- Reproduzir situações difíceis (borda, empurrão, oponente na quina) quantas vezes for preciso.
- Comparar versões da estratégia (torneio) antes de mudar parâmetros.
- Complementar os testes unitários em [Testes automatizados](testes-automatizados.md), que verificam uma chamada de `strategy_step()` por vez; o simulador verifica o comportamento ao longo do tempo.

## Como o C é ligado ao Python

| Arquivo | Papel |
| --- | --- |
| `sim/Makefile` | Compila `strategy.c` + `sim_api.c` como biblioteca compartilhada `build/libstrategy.so` (`cc -std=c11 -O2 -shared -fPIC`). |
| `sim/stub/esp_err.h` | Substitui o cabeçalho do ESP-IDF para a estratégia compilar no PC. |
| `sim/sim_api.c` | API mínima: `sim_strategy_size()` e `sim_step()`. |
| `sim/sim.py` | Carrega a biblioteca com `ctypes.CDLL` e chama `sim_step()`. |

`load_strategy()` roda `make` a cada execução, então a estratégia é sempre recompilada. O Python aloca um buffer com `sim_strategy_size()` bytes e passa o ponteiro para `strategy_init()`; assim não é preciso espelhar a `struct` em Python. Cada robô tem seu próprio buffer (classe `Brain`).

**Código-fonte:** `embarcado/sim/sim_api.c`

```c
size_t sim_strategy_size(void) { return sizeof(strategy_t); }

int sim_step(strategy_t *s, const bool on[EVENTS_BOUNDARY_SENSOR_COUNT],
             const uint16_t dist[EVENTS_DISTANCE_SENSOR_COUNT], uint32_t dist_ts, int has_dist, uint32_t now,
             int out[2])
{
    /* monta events_boundary_data_t / events_distance_data_t com as leituras simuladas */
    strategy_input_t in = { &b, has_dist ? &d : NULL, now };
    strategy_cmd_t c = strategy_step(s, &in);
    out[0] = c.left;
    out[1] = c.right;
    return s->state;
}
```

A função devolve o estado (`PARADO`, `FUGA`, `ATAQUE`, `REPOSICIONA`, `BUSCA`) e escreve a potência (%) das rodas esquerda e direita.

## Modelo físico

Unidades: mm, ms, rad. Frame do robô: +x frente, +y esquerda; ângulo anti-horário positivo. Passo de simulação de 1 ms. Valores no topo de `sim/sim.py`.

| Parâmetro | Valor | Observação |
| --- | --- | --- |
| Tablado | 2,20 x 2,20 m | `ARENA_HALF = 1100` |
| Parte preta | 1,80 x 1,80 m | faixa branca de 20 cm (`LINE_W = 200`) |
| Robô | 20 x 20 cm | `ROBOT_HALF = 100` |
| Distância entre rodas | 170 mm | `WHEELBASE` |
| Velocidade máxima | 1500 mm/s por roda a 100 % | `V_MAX`; configurável por robô no cenário |
| Constante de tempo do motor | 80 ms | `MOTOR_TAU_MS`; atraso de primeira ordem |
| Resistência passiva | 0,3 | fração da força de quem está parado/recuando |
| Período dos sensores de borda | 10 ms | a estratégia roda a cada leitura de borda |
| Período dos sensores de distância | 40 ms | |
| Alcance de distância | 1300 mm | `DIST_RANGE` |

/// caption | <
**Tabela 1** — Parâmetros do modelo.
///

/// caption
Fonte: elaborado pelos autores, a partir de `embarcado/sim/sim.py`.
///

### Movimento

Tração diferencial. Cada roda segue o comando (%) multiplicado por `vmax` com atraso de primeira ordem (`MOTOR_TAU_MS`); `v = (vl + vr)/2` e `w = (vr - vl)/WHEELBASE`.

### Fora da arena

O robô só é considerado fora quando o corpo inteiro está fora da parte preta (todo sobre a borda branca ou além), testado por SAT contra o quadrado de 1,80 m. Cenário termina em `perde` (robô fora), `vence` (oponente fora) ou `sobrevive` (fim de `duration_ms`).

### Colisão e empurrão

- Colisão quadrado x quadrado por SAT (separating axis theorem); separa pela face de menor penetração, sem deslizar pela quina.
- O empurrão é decidido por força: a força de cada robô na normal do contato é `forca x max(fração da velocidade máxima na direção do outro, 0,3)`. A dupla anda junta na velocidade de quem tem mais força, reduzida pela parte anulada pelo outro. A velocidade máxima não muda quem vence, só a rapidez do empurrão.
- Sobra de penetração (ex.: arrastar no editor) é dividida meio a meio.

### Sensores simulados

| Sensor | Posição (x, y) | Ângulo | Modelo |
| --- | --- | --- | --- |
| Borda 0 (frente-dir) | (85, -85) | — | 1 se a distância ao centro (métrica do quadrado) está na faixa branca; fora do tablado = vazio = 0 |
| Borda 1 (trás-dir) | (-85, -85) | — | idem |
| Borda 2 (trás-esq) | (-85, 85) | — | idem |
| Borda 3 (frente-esq) | (85, 85) | — | idem |
| Distância 0 (frente) | (100, 0) | 0° | raycast |
| Distância 1 (esquerda) | (90, 90) | +24° | raycast |
| Distância 2 (direita) | (90, -90) | -24° | raycast |

/// caption | <
**Tabela 2** — Sensores simulados (coordenadas no frame do robô, mm).
///

/// caption
Fonte: elaborado pelos autores, a partir de `BORDA_POS` e `DIST_POS` em `embarcado/sim/sim.py`.
///

Cada sensor de distância lança 3 raios (-0,17, 0 e +0,17 rad, cone de cerca de 20°) contra o quadrado do oponente; vale a menor leitura, até 1300 mm. Sem alvo, devolve `0xFFFF` (`NO_TARGET`). A ordem dos sensores segue `board.h` (borda) e `events.h` (distância). Ver [Pinagem e hardware](pinagem-hardware.md).

### Oponentes

| Comportamento | Descrição |
| --- | --- |
| `parado` | comando (0, 0) |
| `avanca` | (60, 60) |
| `gira` | (30, -30) |
| `espelho` | roda o mesmo `strategy.c` com sensores e `Brain` próprios, como se fosse outro robô nosso |

O oponente `espelho` testa a estratégia contra si mesma (ex.: dois robôs frente a frente), e só é criado se o cenário tiver oponente.

## Editor de cenários

`python3 sim/sim.py` abre um menu (pygame_gui, implementado em `sim/ui.py`) com os cenários de `sim/cenarios/`, do mais recente para o mais antigo.

- Menu: **Abrir** (duplo clique/Enter), **Novo**, **Duplicar**, **Excluir** (Delete, com confirmação) e **Rodar todos** (sem janela, mostra PASSOU/FALHOU na lista).
- Editor: tablado + painel à direita com nome, esperado, duração, e posição/ângulo/força/velocidade do robô e do oponente, oponente ativo e comportamento. No tablado, arrastar move o robô/oponente e a roda do mouse gira o selecionado (shift: 45°).
- Qualquer edição reinicia e pausa a simulação; `*` no rodapé indica alterações não salvas. Ctrl+S salva, Esc volta ao menu, espaço roda/pausa, `r` reinicia.

## Formato do cenário (JSON)

Um arquivo por cenário em `embarcado/sim/cenarios/<nome>.json`. Coordenadas em mm, centro do tablado em (0, 0), ângulo 0 olhando para +x.

**Código-fonte:** `embarcado/sim/cenarios/espelho_desalinhado.json`

```json
{
  "name": "espelho_desalinhado",
  "criado_em": "2026-11-12T15:56:06-03:00",
  "editado_em": "2026-11-12T15:56:06-03:00",
  "expect": "sobrevive",
  "duration_ms": 20000,
  "robot": {"x": -300, "y": -100, "angulo_graus": 17.2, "forca": 1.0, "velocidade_mm_s": 1500.0},
  "opp":   {"x": 300, "y": 150, "angulo_graus": 180.0, "forca": 1.0, "velocidade_mm_s": 1500.0,
            "comportamento": "espelho"}
}
```

- `expect`: `vence` (oponente sai), `sobrevive` (robô não sai até `duration_ms`; vencer também conta) ou `perde`.
- `comportamento`: `parado`, `avanca`, `gira` ou `espelho`.
- `opp` pode ser omitido (robô sozinho).
- `velocidade_mm_s` escala reta, curva e giro juntos (padrão 1500).

## Modo torneio

`sim/torneio.py` complementa os cenários fixos: sorteia posições e ângulos (centros em [-700, 700] mm, separação mínima de 350 mm) e roda a estratégia contra cada oponente, em paralelo (`multiprocessing`), por até 30 s cada luta. Mostra a porcentagem de vitória, empate e derrota e o tempo médio de vitória. A semente é fixa (resultado reprodutível).

Oponentes: `parado`, `longe` (parado a pelo menos 1300 mm, fora do alcance dos sensores), `avanca`, `gira`, `espelho`, `sozinho` e, com `--base <commit>`, `base` (força 1,0) e `base_forte` (força 1,3), que compilam o `strategy.c` de outro commit/branch via `git show` para comparar versões. A opção `-p NOME=VALOR` altera um parâmetro físico de `sim.py` para testar robustez (ex.: `DIST_RANGE=800`).

## Cenários existentes

26 cenários em `embarcado/sim/cenarios/`. Posições e durações vêm dos JSON.

| Grupo | Arquivo | O que testa | Esperado |
| --- | --- | --- | --- |
| Sozinho/borda | `sozinho_nao_sai` | começa no centro, sem oponente, não sai em 30 s | sobrevive |
| | `sozinho_de_frente_pra_borda` | a 550 mm do centro apontando para a borda | sobrevive |
| | `sozinho_de_costas_pra_borda` | idem, de costas | sobrevive |
| | `sozinho_paralelo_a_borda` | a 780 mm, paralelo à borda | sobrevive |
| | `sozinho_chegando_inclinado_na_borda` | chegando a 30° da borda | sobrevive |
| | `sozinho_de_frente_pro_canto` | em direção ao canto (45°) | sobrevive |
| | `sozinho_no_canto_de_frente` | já no canto (-780, -780) | sobrevive |
| | `sozinho_perto_do_canto` | perto do canto, ângulo oblíquo | sobrevive |
| Oponente (parado/girando) | `ataque_frontal_parado` | oponente parado à frente | vence |
| | `oponente_na_esquerda` / `oponente_na_direita` | oponente lateral (BUSCA gira até o alvo) | vence |
| | `oponente_atras` | oponente às costas | vence |
| | `oponente_girando` | oponente girando no lugar | vence |
| | `oponente_no_canto` | oponente no canto (700, 700) | vence |
| | `oponente_distante` | oponentes em cantos opostos | vence |
| | `oponente_meia_distancia` | distância intermediária | sobrevive |
| | `busca_alvo_no_limite_do_alcance` | alvo no limite do alcance dos sensores | vence |
| | `busca_sem_oscilar_entre_sensores` | alvo visto por sensores diferentes; busca não oscila | vence |
| | `empurra_ate_sair_pela_borda` | empurra o oponente até ele sair | vence |
| | `empurra_inimigo_de_quina_na_borda` | oponente de quina junto à borda | vence |
| | `empurra_lento_em_diagonal_ate_sair` | oponente a 800 mm/s, empurrão em diagonal | vence |
| Empurrado | `empurrado_por_tras` | oponente `avanca` bate por trás | sobrevive |
| | `empurrado_pela_lateral_perto_da_borda` | empurrado de lado a 500 mm do centro | sobrevive |
| | `empurrado_de_lado_no_fundo_da_faixa` | empurrado de lado já na faixa branca (y = -960) | sobrevive |
| Espelho | `espelho_frente_a_frente` | duas instâncias da estratégia de frente | sobrevive |
| | `espelho_desalinhado` | idem, desalinhadas | sobrevive |

/// caption | <
**Tabela 3** — Cenários.
///

/// caption
Fonte: elaborado pelos autores, a partir de `embarcado/sim/cenarios/*.json`.
///

## Como executar

Dependências: `gcc`/`make`, Python 3 e, para a interface, `pygame-ce` e `pygame_gui`. O modo `--headless` e o torneio não abrem janela.

```sh
pip install --user pygame-ce pygame_gui
python3 sim/sim.py                      # menu de cenários
python3 sim/sim.py --headless           # roda todos; código de saída 1 se algum falhar
python3 sim/sim.py --headless borda     # só cenários com "borda" no nome
python3 sim/torneio.py                  # 60 lutas por oponente
python3 sim/torneio.py -n 200 -o parado,gira
python3 sim/torneio.py --base dev       # inclui a estratégia de outro commit como oponente
python3 sim/torneio.py -p DIST_RANGE=800
```

Os comandos são executados a partir de `embarcado/`.

## Uso na calibração da estratégia

O simulador foi criado em 10/11/2026 (`629b459`) e evoluiu até 13/11/2026 (sensores laterais a 24° e torneio em `448f597`). Em 13/11 ele guiou mudanças na estratégia, que entraram junto com novos cenários:

- `53585cd` (`feat(estrategia)`): memória do alvo, ataque com curva, fuga por todas as bordas e empurrão até a borda; cenários de busca, empurrão e canto.
- `09f36dc` (`feat(estrategia)`): sensores de borda nas diagonais e empurrão na borda por 250 ms; cenário `empurra_lento_em_diagonal_ate_sair`.
- `6f175b7` (`fix(busca)`): mantém o giro para o alvo lateral e alonga os avanços.

O documento [Testes do comportamento ataque](../../software/testes/testes-comportamento-ataque.md) registra que, na terceira sessão (13/11/2026), o simulador levou a ampliar o alcance do ATAQUE de 600 mm para `DISTANCE_DETECT_MM` (1800 mm na época; hoje 800 mm), o que quebrou um teste unitário que guardava o valor antigo.

## Limitações

- Parâmetros físicos (`WHEELBASE`, `MOTOR_TAU_MS`, posições dos sensores, períodos) são estimativas; o README do simulador recomenda calibrar com medidas de bancada, principalmente porque os giros da FUGA são por tempo.
- O motor é um atraso de primeira ordem com velocidade máxima fixa; não há modelo elétrico, queda de tensão da bateria, zona morta nem deslizamento de rodas. Não há atrito de rolamento além da resistência passiva (0,3) no empurrão.
- Colisão sem rotação induzida pelo contato: o empurrão só translada os corpos.
- Sensores de distância ideais (raycast sem ruído, sem reflexo do tablado); o sensor de borda é binário, sem ruído.
- Oponentes simples (parado, avança, gira) além do espelho; não há oponente com estratégia diferente, exceto `--base` no torneio.
- Fora de escopo: `control_task`, eventos, espera de 5 s, tranco da rampa, OTA e telemetria.
- Estado atual: em 04/12/2026, `python3 sim/sim.py --headless` passa 18 dos 26 cenários com a estratégia atual. Falham `empurra_lento_em_diagonal_ate_sair`, `busca_alvo_no_limite_do_alcance`, `empurra_inimigo_de_quina_na_borda`, `empurrado_de_lado_no_fundo_da_faixa`, `oponente_no_canto`, `empurrado_por_tras`, `oponente_na_direita` e `oponente_na_esquerda`. Os cenários foram criados até 13/11 e não foram revisados após as mudanças posteriores de parâmetros e estratégia; a causa de cada falha ainda não foi investigada.

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 1.0 | 04/12/2026 | Criação do documento | [Felipe Amorim](https://gitlab.com/lipeaaraujo) | |
