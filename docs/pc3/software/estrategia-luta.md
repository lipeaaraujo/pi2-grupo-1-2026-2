# Estratégia e sequência de luta

Este documento descreve o que o firmware faz do momento em que o robô é energizado até cada decisão de movimento durante a luta. Está dividido em duas partes: a **sequência de luta** (`control_task`), que cuida da largada, do laço de controle e das proteções, e a **estratégia** (`strategy.c/.h`), que transforma as leituras dos sensores em comandos de motor. Os diagramas de estados e atividades estão em [diagramas/estados.md](diagramas/estados.md); a arquitetura de tarefas, em [arquitetura-firmware.md](arquitetura-firmware.md); o painel e os botões de motores, em [painel-telemetria-ota.md](painel-telemetria-ota.md).

## 1. Sequência de luta

**Código-fonte:** `embarcado/components/application/control_task.c`

### 1.1 Largada

Não há botão de largada: a partida é ligar a chave de energia. A tarefa `control_task` executa, em ordem:

1. Para os motores (`motor_stop`), acende o LED vermelho (`BOARD_LED_RED_GPIO`) e publica o status `EVENTS_PHASE_WAIT` / `ST_PARADO` para o painel. Os LEDs já nascem apagados em `board_init`.
2. Se os motores estiverem desligados (`app_motors_enabled()` falso), registra um aviso e espera, em laço de 100 ms, até serem ligados. O estado inicial vem de `MOTORES_LIGADOS_NO_BOOT` em `application.c`:
    - com o painel Wi-Fi compilado (`CONFIG_BUMBLEBEE_TELEMETRY_WIFI`), os motores **começam desligados**, para o robô não sair andando antes de alguém conectar; é preciso ligá-los pelo painel;
    - sem o painel, começam **ligados**;
    - se o painel falha ao iniciar (`telemetry_start` com erro), `application.c` liga os motores à força, pois não haveria como ligá-los depois.
3. Espera `START_DELAY_MS` = **5000 ms** (a contagem só começa depois que os motores estão ligados). Durante a espera os motores ficam parados e o LED vermelho aceso.
4. Apaga o LED vermelho, acende o verde (`BOARD_LED_GREEN_GPIO`) e registra "LUTA".
5. **Descida da rampa:** se os motores ainda estiverem ligados, aplica ré de `RAMPA_RE_SPEED` = **100%** durante `RAMPA_RE_MS` = **150 ms** (`vTaskDelay`, bloqueante). O tranco de ré joga a rampa para frente por inércia (RF21). O comentário no código marca os dois valores como "calibrar na arena".
6. Inicializa `strategy_t` (estado `ST_PARADO`) e entra no laço.

Se o painel desligar os motores durante os 5 s de espera, a espera não é interrompida; só a rampa é pulada (passo 5) e o laço trata o caso como descrito abaixo.

### 1.2 Laço de controle

Cada iteração espera uma **nova** leitura de borda (`events_wait_boundary`), ou seja, o laço roda no ritmo da tarefa de bordas, com watchdog de `CONTROL_WATCHDOG_MS` = **50 ms**:

| Condição | Ação |
|---|---|
| Sem leitura de borda em 50 ms | `motor_stop` imediato (falha segura) e volta a esperar. Nada é publicado ao painel neste caso. |
| Motores desligados pelo painel | `motor_stop` imediato, **reinicia a estratégia** (`strategy_init`) e publica status `PHASE_FIGHT` com comando (0, 0). Ao religar, a estratégia recomeça do zero (começa pela busca avançando). |
| Caso normal | Lê a última distância (`events_peek_distance`; ausência vira ponteiro `NULL`), chama `strategy_step` e envia o comando por `motor_set_speed`. |

Após cada passo normal, `publish_status` envia ao painel a fase, o estado da estratégia, o comando de cada motor, as leituras de borda e o total de falhas de motor. A fila de status sobrescreve valores antigos, então publicar a cada ciclo é barato. O log de depuração (nível debug) do estado sai no máximo 1 vez por segundo (`STATUS_LOG_PERIOD_MS`).

**Falhas de motor.** Se `motor_set_speed` não retorna `ESP_OK`, incrementa `motor_errors` (zerado a cada aviso) e `motor_errors_total` (enviado ao painel). O aviso no log sai no máximo 1 vez por segundo (`ERROR_LOG_PERIOD_MS` = 1000 ms). **Não há recuperação**: o laço apenas conta, avisa e tenta de novo no ciclo seguinte.

**Limite de tempo de luta.** Opção de Kconfig `CONFIG_BUMBLEBEE_FIGHT_TIME_LIMIT` (padrão **desligada**) com `CONFIG_BUMBLEBEE_FIGHT_TIME_LIMIT_S` (1 a 600 s, padrão **120 s**). Quando ligada, o tempo conta a partir do início do laço; ao estourar, dispara uma única vez `app_set_motors_enabled(false)`, e o laço cai no caso "motores desligados". O painel ainda pode religar os motores, e o limite não dispara de novo.

## 2. Estratégia

**Código-fonte:** `embarcado/components/application/strategy.c`, `embarcado/components/application/include/strategy.h`

### 2.1 Máquina por prioridade

`strategy_step` primeiro atualiza a memória do alvo (`atualiza_alvo`) e depois percorre a tabela `BEHAVIORS` em ordem fixa. O primeiro comportamento que retorna `true` define o comando e o estado do ciclo:

**FUGA → ATAQUE → REPOSICIONA → BUSCA**

Se nenhum assume, o estado é `ST_PARADO` e a saída é (0, 0). Na prática a BUSCA sempre assume; `ST_PARADO` ocorre só antes do primeiro passo. A prioridade garante que a borda do dojô seja tratada antes de qualquer avanço.

**Código-fonte:** `embarcado/components/application/include/strategy.h`

```c
typedef enum { ST_PARADO, ST_FUGA, ST_ATAQUE, ST_REPOSICIONA, ST_BUSCA } strategy_state_t;
```

O `strategy_t` guarda o estado entre ciclos em três blocos:

| Campo | Conteúdo |
|---|---|
| `fuga` | `until_ms` e `cmd` (manobra em curso), `empurrando` e `empurra_desde_ms` (inimigo colado com a borda na frente). |
| `busca` | `phase` (`SEARCH_SCAN` ou `SEARCH_FORWARD`) e `phase_started_ms`. |
| `alvo` | `visto`, `visto_ms` (última vez que algum sensor viu o inimigo) e `lado` (-1 esquerda, +1 direita; último lado visto por um sensor lateral). |

### 2.2 Entradas e filtro de leitura

A entrada (`strategy_input_t`) traz as quatro leituras de borda, as três de distância (ponteiro `NULL` se ainda não há leitura) e `now_ms`. Duas proteções:

- **Borda** (`boundary_hit`): leitura inválida conta como "sem borda".
- **Distância** (`distance_mm`): sem leitura, leitura inválida ou mais velha que `DISTANCE_MAX_AGE_MS` = **200 ms** vira `DISTANCE_SENSOR_NO_TARGET` (sem alvo).

Sensores de distância: frontal, esquerdo e direito (`DIST_FRONT`, `DIST_LEFT`, `DIST_RIGHT`). Sensores de borda nas **4 diagonais**, na mesma ordem de `BOARD_BORDA_*_GPIO` (ver [pinagem-hardware.md](pinagem-hardware.md)): `BORDA_FRENTE_DIR` = 0, `BORDA_TRAS_DIR` = 1, `BORDA_TRAS_ESQ` = 2, `BORDA_FRENTE_ESQ` = 3.

### 2.3 Memória do alvo

**Código-fonte:** `embarcado/components/application/strategy.c`

`atualiza_alvo` roda todo ciclo, antes dos comportamentos:

- se o sensor esquerdo ou o direito vê algo abaixo de `DISTANCE_DETECT_MM`, grava o lado (`left < right ? -1 : +1`);
- se qualquer um dos três vê algo abaixo de `DISTANCE_DETECT_MM`, marca `visto` e guarda `visto_ms`.

Quando o inimigo sai do cone do sensor lateral, quase sempre está desse lado; a BUSCA usa a memória por `ALVO_MEMORIA_MS` = **600 ms**.

### 2.4 FUGA

Prioridade máxima. Ao ver borda, executa uma manobra por tempo fixo, que continua mesmo depois que a linha some (não há encoder nem IMU: o ângulo do giro é função do tempo).

**Vetor de bordas.** Com `fe`, `fd`, `te`, `td` = 1 para cada sensor (frente-esquerda, frente-direita, trás-esquerda, trás-direita) que vê a linha:

- `x = te + td - fe - fd`: positivo = fugir para frente;
- `y = fd + td - fe - te`: positivo = fugir para a esquerda.

Usa todos os sensores juntos porque, sobre a faixa branca, frente e traseira podem ver a linha ao mesmo tempo, e dar ré só porque a frente vê levaria o robô para fora.

**Modalidades** (`inimigo_perto`: algum dos três sensores de distância abaixo de `FUGA_INIMIGO_PERTO_MM` = 150 mm; leitura ausente, inválida ou velha conta como longe):

- **Desesperada** (borda e inimigo perto): sempre (re)aplica, mesmo no meio de outra manobra, e dura `FUGA_DESESPERADA_MS` = 200 ms após a borda sumir. Usa até `FUGA_DESESPERADA_SPEED` = 60%.
    - `x < 0`: ré total (-60, -60);
    - senão, `y != 0`: curva para longe da lateral; roda de dentro a 30% se `x > 0` (montado na linha), ou 0 (pivô) se `x = 0`;
    - senão (`x >= 0`, `y = 0`): frente total (60, 60).
- **Leve** (borda e inimigo longe): só inicia se não há manobra ativa ou se a manobra ativa leva o robô para a borda vista (`indo_para_borda`). Borda vista durante um giro **não** reinicia o giro, senão ele passaria do ângulo calibrado.
    - `x > 0`: avança a `FUGA_AVANCO_SPEED` = 40% por `FUGA_AVANCO_MS` = 300 ms, curvando para longe do lado da borda (roda de dentro a metade, 20%; reto se `y = 0`);
    - `x <= 0`: gira no lugar a `FUGA_GIRO_SPEED` = 40%, para longe do lado da borda (sem lado, anti-horário), por `FUGA_GIRO_135_MS` = 300 ms se `x < 0` (frente na linha) ou `FUGA_GIRO_90_MS` = 200 ms se `x = 0`.
- **Empurrando na borda:** se a frente vê a borda, a traseira não e o sensor frontal marca menos de `PUSH_RANGE_MM`, o inimigo está sobre a linha. A FUGA se abstém (deixa o ATAQUE seguir empurrando) por `FUGA_EMPURRA_BORDA_MS` antes de recuar. Está em **0** (desligado, marcado "temporário; antes 250").

Comandos resultantes (esquerda, direita) por combinação de bordas, com os valores atuais:

| Bordas vistas | x, y | Leve (inimigo longe) | Desesperada (inimigo perto) |
|---|---|---|---|
| Frente-esquerda | -1, -1 | giro horário (40, -40), 300 ms | ré (-60, -60), 200 ms |
| Frente-direita | -1, +1 | giro anti-horário (-40, 40), 300 ms | ré (-60, -60), 200 ms |
| Trás-esquerda | +1, -1 | avanço curvando (40, 20), 300 ms | (60, 30), 200 ms |
| Trás-direita | +1, +1 | avanço curvando (20, 40), 300 ms | (30, 60), 200 ms |
| Frente (esq. e dir.) | -2, 0 | giro anti-horário (-40, 40), 300 ms | ré (-60, -60), 200 ms |
| Trás (esq. e dir.) | +2, 0 | avanço reto (40, 40), 300 ms | frente (60, 60), 200 ms |
| Lado esquerdo (FE e TE) | 0, -2 | giro horário (40, -40), 200 ms | pivô (60, 0), 200 ms |
| Lado direito (FD e TD) | 0, +2 | giro anti-horário (-40, 40), 200 ms | pivô (0, 60), 200 ms |
| Diagonal (FE e TD, ou FD e TE) | 0, 0 | giro anti-horário (-40, 40), 200 ms | frente (60, 60), 200 ms |

/// caption | <
**Tabela 1** — Comandos da FUGA por combinação de bordas (valores de `strategy.h`).
///
/// caption
Fonte: elaborado pelos autores.
///

Combinações com três ou quatro bordas seguem as mesmas fórmulas de `x` e `y`; as linhas acima são as combinações de uma e duas bordas.

### 2.5 ATAQUE

Assume quando o sensor frontal vê o inimigo abaixo de `DISTANCE_DETECT_MM` = 800 mm ("temporário; antes 600").

- Frontal abaixo de `PUSH_RANGE_MM` = 150 mm: empurrão a `ATTACK_PUSH_SPEED` = 100% em ambas as rodas.
- Mais longe: avança a `ATTACK_SPEED` = 40%. Se um sensor lateral também vê o inimigo (< `DISTANCE_DETECT_MM`), ele está deslocado para esse lado e o robô curva para centralizar: a roda de dentro roda a `ATTACK_CURVA` = 30% da roda de fora (12% quando `ATTACK_SPEED` = 40). Escolhe a esquerda se `left <= right`. A curva só ocorre antes do contato, para não perder força no empurrão.

### 2.6 REPOSICIONA

Inimigo colado em uma lateral (leitura esquerda ou direita ≤ `REPOSICIONA_EMPURRADO_MM` = 50 mm, inclusive) = robô sendo empurrado de lado. Gira no lugar a `REPOSICIONA_GIRO_SPEED` = 50% para o lado do inimigo, contra o empurrão. Quando o inimigo entra no sensor frontal, o ATAQUE (prioridade maior) assume. Se os dois lados estão colados, gira para o mais próximo; empate gira à direita (como a busca).

### 2.7 BUSCA

Comportamento padrão, sempre assume quando os anteriores não se aplicam. Sem `delay`s: os comportamentos prioritários podem tomar o controle a cada ciclo.

1. **Rastreamento com memória:** `lembra` = alvo visto há menos de `ALVO_MEMORIA_MS` (600 ms). Enquanto lembra, gira no lugar para o último lado visto a `TRACK_SPEED` = 30% até o sensor frontal pegar (ATAQUE). Sem essa memória o robô oscila: o alvo sai do cone lateral antes de entrar no frontal.
2. **Busca em polígono** (sem alvo recente): alterna duas fases.
    - `SEARCH_SCAN`: giro no lugar a `SEARCH_SPEED` = 20% para o último lado visto (direita se nunca viu), por `SEARCH_TIMEOUT_MS` = 3000 ms (≈ uma volta);
    - `SEARCH_FORWARD`: avanço reto a `POLY_SPEED` = 30% por `POLY_FORWARD_MS` = 1500 ms, para mudar de posição. A FUGA desvia o avanço nas bordas.
3. **Início da busca:** ao entrar na BUSCA (estado anterior diferente de `ST_BUSCA`) sem alvo recente, a fase é `SEARCH_FORWARD`: o robô **começa avançando**, para se aproximar do inimigo que começa à frente e se afastar da borda. Com alvo recente, começa em `SEARCH_SCAN`. Isso vale na largada e na saída da FUGA.

As durações usam subtração sem sinal de `uint32_t`, o que continua válido quando o contador de milissegundos dá a volta.

### 2.8 Parâmetros

Valores de `strategy.h` e `strategy.c`. Os comentários do código marcam como valores iniciais, a calibrar na arena.

**Nota sobre velocidades.** O topo de `strategy.h` registra que as velocidades de FUGA e BUSCA (tudo fora do ATAQUE e do REPOSICIONA) são o valor antigo dividido por 1,3: o robô real anda pelo menos 30% mais rápido que o previsto, então a velocidade real fica perto da prevista e os tempos de giros e avanços continuam valendo.

| Parâmetro | Valor | Uso |
|---|---|---|
| `DISTANCE_MAX_AGE_MS` | 200 ms | idade máxima de leitura de distância |
| `ALVO_MEMORIA_MS` | 600 ms | memória do alvo na BUSCA |
| `FUGA_INIMIGO_PERTO_MM` | 150 mm | limite entre fuga leve e desesperada |
| `FUGA_GIRO_SPEED` | 40% | giro da fuga leve |
| `FUGA_AVANCO_SPEED` | 40% | avanço da fuga leve |
| `FUGA_GIRO_135_MS` | 300 ms | giro ≈ 135° |
| `FUGA_GIRO_90_MS` | 200 ms | giro ≈ 90° |
| `FUGA_AVANCO_MS` | 300 ms | avanço da fuga leve |
| `FUGA_DESESPERADA_SPEED` | 60% | potência máxima da fuga desesperada |
| `FUGA_DESESPERADA_MS` | 200 ms | persistência após a borda sumir |
| `FUGA_EMPURRA_BORDA_MS` | 0 ms | espera empurrando na borda (0 = desligado). **Temporário** (antes 250) |
| `REPOSICIONA_EMPURRADO_MM` | 50 mm | lateral até este valor = empurrado |
| `REPOSICIONA_GIRO_SPEED` | 50% | giro do REPOSICIONA |
| `TRACK_SPEED` | 30% | giro para alvo lateral/memória |
| `SEARCH_SPEED` | 20% | giro sem alvo |
| `SEARCH_TIMEOUT_MS` | 3000 ms | duração do giro (≈ 1 volta) |
| `POLY_SPEED` | 30% | avanço da busca |
| `POLY_FORWARD_MS` | 1500 ms | duração do avanço |
| `DISTANCE_DETECT_MM` | 800 mm | leitura abaixo disso = inimigo. **Temporário** (antes 600) |
| `PUSH_RANGE_MM` | 150 mm | frontal abaixo disso: empurrão |
| `ATTACK_PUSH_SPEED` | 100% | empurrão |
| `ATTACK_SPEED` | 40% | avanço com inimigo longe |
| `ATTACK_CURVA` | 30% | roda de dentro / roda de fora |
| `START_DELAY_MS` | 5000 ms | espera antes da luta (`control_task.c`) |
| `CONTROL_WATCHDOG_MS` | 50 ms | watchdog de borda (`control_task.c`) |
| `RAMPA_RE_SPEED` | 100% | tranco de ré na descida da rampa (`control_task.c`) |
| `RAMPA_RE_MS` | 150 ms | duração do tranco (`control_task.c`) |
| `CONFIG_BUMBLEBEE_FIGHT_TIME_LIMIT_S` | 120 s | limite de luta (opção desligada por padrão) |

/// caption | <
**Tabela 2** — Parâmetros da estratégia e valores atuais.
///

/// caption
Fonte: elaborado pelos autores, a partir de `strategy.h`, `strategy.c` e `control_task.c`.
///

## 3. Mudanças em relação à PC2

Na PC2, a `dev` tinha só o esqueleto da máquina de estratégia e os comportamentos estavam em branches separadas. Agora estão integrados em um único `strategy.c`.

| Item | PC2 | PC3 |
|---|---|---|
| Largada | Espera de bit de evento de botão (botão pendente de integração) | Sem botão: chave de energia; com painel, motores começam desligados e são ligados pelo painel; espera de 5 s conta depois disso |
| LEDs | `TODO` | Vermelho na espera, verde na luta |
| Rampa | `TODO` | Tranco de ré de 150 ms a 100% após a espera |
| Controle | Watchdog de 50 ms e contagem de falhas de motor | Mantidos; acrescentados desligar/ligar motores pelo painel (reinicia a estratégia), limite de tempo de luta opcional e publicação de status ao painel |
| Integração | Callbacks de combate retornando `false` | Quatro comportamentos integrados na ordem fuga, ataque, reposiciona, busca |
| FUGA | Quatro sensores de borda por direção (frente, trás, esquerda, direita), velocidades de 60% | Sensores nas 4 diagonais, vetor `x`/`y` e tabela de comandos; velocidades revistas (40% leve, 60% desesperada); espera opcional empurrando na borda |
| ATAQUE | Alcance `ATTACK_RANGE_MM` 600 mm e avanço a 70%, menor de três leituras frontais | Só o sensor frontal; `DISTANCE_DETECT_MM` 800 mm, avanço a 40%, curva `ATTACK_CURVA` para centralizar, empurrão a 100% |
| REPOSICIONA | Giro para alvo lateral | Gatilho por lateral colada (≤ 50 mm), gira a 50% para o lado do inimigo |
| BUSCA | Rastreamento lateral e polígono em branches | Memória do alvo (600 ms), fases SCAN/FORWARD, começa avançando; velocidades reduzidas (÷1,3) |

Evolução do histórico git de `strategy.c`: esqueleto (10/10), ATAQUE (15/10), REPOSICIONA (16/10), BUSCA e polígono (17 a 18/10), FUGA (18/10), memória do alvo, curva do ataque e bordas nas diagonais com tabela (13/11), ajustes de constantes (27/11 a 28/11) e recalibração com remoção do servo (03/12).

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
|---|---|---|---|---|
| 1.0 | 04/12/2026 | Criação do documento | [Felipe Amorim](https://gitlab.com/lipeaaraujo) | |
