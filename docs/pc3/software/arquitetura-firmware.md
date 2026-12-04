# Arquitetura do firmware

## Visão geral

O firmware do robô (projeto `embarcado-bumblebee`) é escrito em C com ESP-IDF v6.0.3 para o ESP32-S3 (N16R8, 16 MB de flash). A arquitetura separa **contratos** (`interfaces`) de **implementações** (`drivers/*` e `mocks`) e injeta as implementações na `application`, que é a única camada que conhece as tasks e a estratégia. Assim, a estratégia roda sem hardware (testes e simulador) e um driver pode ser trocado sem alterar a lógica.

```text
main ──► application ──► board
                     ├─► interfaces   (contratos: motor, sensores)
                     ├─► drivers/*    (implementações reais dos contratos)
                     ├─► mocks        (implementações falsas, usadas só nos testes)
                     └─► infrastructure/{logging, events, telemetry}
```

Os detalhes de pinagem estão em [Pinagem e hardware](pinagem-hardware.md), a lógica de decisão em [Estratégia de luta](estrategia-luta.md) e o painel Wi-Fi/OTA em [Painel de telemetria e OTA](painel-telemetria-ota.md).

## Árvore de componentes

```text
embarcado/
├── CMakeLists.txt            # projeto: MINIMAL_BUILD, EXTRA_COMPONENT_DIRS
├── sdkconfig.defaults        # configurações versionadas
├── partitions.csv            # 2 apps OTA + nvs/otadata/phy_init
├── ota.sh                    # compila e envia o firmware por Wi-Fi
├── main/                     # app_main + Kconfig.projbuild
├── components/
│   ├── application/          # init, tasks, estratégia, JSON de status
│   ├── board/                # pinagem, I2C/mux, ADC1, LEDs
│   ├── interfaces/           # contratos (só headers)
│   ├── mocks/                # fakes dos contratos
│   ├── drivers/
│   │   ├── bts7960/          # ponte H dos motores
│   │   ├── tcrt5000/         # sensor de borda (IR)
│   │   ├── vl53l1x/          # sensor de distância ToF (via mux I2C)
│   │   └── acs712/           # sensor de corrente (ADC1)
│   └── infrastructure/
│       ├── events/           # mailboxes entre tasks
│       ├── logging/          # logging + histórico + motivo do reset
│       └── telemetry/        # Wi-Fi AP + servidor HTTP do painel
├── test_app/                 # projeto Unity separado (QEMU e host)
└── sim/                      # simulador top-down da estratégia (PC)
```

| Parte | Responsabilidade | Não deve conter |
| --- | --- | --- |
| `main` | Composition root: chama `application_init()` e `application_start()`. | Lógica do robô, acesso a hardware. |
| `application` | Inicialização, criação das tasks, estratégia, coordenação entre sensores e atuadores, JSON de status. | Acesso direto a GPIO/I2C/PWM. |
| `board` | Pinagem, barramento I2C/multiplexador, unidade ADC1 compartilhada, LEDs. | Lógica de controle. |
| `interfaces` | Contratos `motor_t`, `distance_sensor_t`, `boundary_sensor_t`, `current_sensor_t`. | Implementações. |
| `mocks` | Motor e sensores falsos com estado configurável e contadores de chamadas. | Lógica de controle. |
| `drivers/*` | Um componente por periférico, cada um implementando um contrato. | Estratégia. |
| `infrastructure/events` | Mailboxes de tamanho 1 entre as tasks. | Event bus genérico. |
| `infrastructure/logging` | Convenção sobre `ESP_LOGx`, histórico para o painel, motivo do reset. | Framework próprio. |
| `infrastructure/telemetry` | Wi-Fi em modo AP, servidor HTTP e OTA. | Lógica do robô. |
| `test_app` | Testes Unity da estratégia, da busca e do contrato do motor (ver [Testes automatizados](testes-automatizados.md)). | Código de produção. |
| `sim` | Simulador que compila a `strategy.c` real para o PC (ver [Simulador](simulador.md)). | Simulação de tasks e eventos. |
| `ota.sh` | Compila e envia o binário para o robô por Wi-Fi. | — |

/// caption | <
**Tabela 1** — Responsabilidade de cada parte.
///

/// caption
Fonte: elaborado pelos autores.
///

## Contratos (`components/interfaces/include/`)

Cada contrato é uma struct de ponteiros de função mais um `void *ctx` (estado do driver), com um wrapper `static inline` público. Todos retornam `esp_err_t`; em erro, a saída não é alterada. Chamadas são síncronas, em contexto de task, e o chamador as serializa (não há locks nos wrappers).

| Contrato | Operação | Resultado |
| --- | --- | --- |
| `motor_t` | `set_speed(ctx, left, right)`, `stop(ctx)` | Lados em `-100..100` (`MOTOR_SPEED_MAX`); negativo é ré. Fora da faixa: `ESP_ERR_INVALID_ARG` sem atuar. |
| `distance_sensor_t` | `read_mm(ctx, &mm)` | Milímetros `0..65534`; `DISTANCE_SENSOR_NO_TARGET` (`UINT16_MAX`) = nada no alcance, com `ESP_OK`. |
| `boundary_sensor_t` | `is_on_boundary(ctx, &bool)` | `true` sobre a linha branca. Falha não equivale a `false`. |
| `current_sensor_t` | `read_ma(ctx, &mA)` | Corrente em mA; negativa quando inverte. |

/// caption | <
**Tabela 2** — Resumo dos contratos.
///

/// caption
Fonte: elaborado pelos autores, a partir de `components/interfaces/include/` e `components/interfaces/README.md`.
///

O comportamento detalhado e a matriz de cenários para os fakes estão em `components/interfaces/README.md`.

## Inicialização

**Código-fonte:** `main/main.c`

```c
void app_main(void)
{
    ESP_ERROR_CHECK(application_init());
    ESP_ERROR_CHECK(application_start());
}
```

Qualquer erro essencial retornado por `application_init()` ou `application_start()` aborta em `ESP_ERROR_CHECK` e reinicia o chip: é o comportamento desejado antes da luta, pois a falha deve ser investigada em bancada.

### `application_init()`

**Código-fonte:** `components/application/application.c`

Ordem de inicialização:

1. `logging_init()`
2. `events_init()`
3. `board_init()`
4. `bts7960_init()` e `bts7960_motor_create()` (motores)
5. `vl53l1x_dist_init()` para cada um dos 3 sensores de distância (canais do mux em `board.h`)
6. `tcrt5000_init()` para cada um dos 4 sensores de borda
7. `health_init()`: sensores de corrente ACS712, depois das pontes H porque o offset do ACS712 é medido no boot com os motores parados.

Cada falha nos passos 1 a 6 acende o LED amarelo (`BOARD_LED_YELLOW_GPIO`) por `led_erro_init()`, que configura o pino como saída antes (a falha pode vir antes de `board_init()`), loga com `ESP_LOGE` e retorna o erro (reinício via `app_main`). Os ponteiros dos drivers são guardados em `app_deps_t`:

**Código-fonte:** `components/application/include/application.h`

```c
typedef struct {
    current_sensor_t current[EVENTS_CURRENT_SENSOR_COUNT];
    bool current_ok[EVENTS_CURRENT_SENSOR_COUNT];
} app_health_deps_t;

typedef struct {
    motor_t motor;
    distance_sensor_t distance[EVENTS_DISTANCE_SENSOR_COUNT];
    boundary_sensor_t boundary[EVENTS_BOUNDARY_SENSOR_COUNT];
    app_health_deps_t health;
} app_deps_t;
```

`app_health_deps_t` agrupa só o que é monitoramento. Sensores de corrente que falham no init ficam com `current_ok[i] = false` e não são lidos; a falha é registrada por `app_init_failure()` (até 8 mensagens de 96 caracteres, escritas só pela task principal antes de as tasks existirem, sem lock) e não reinicia o chip. O painel mostra essas falhas.

### `application_start()`

Cria as tasks (próxima seção). Falhas em `boundary`, `control` e `distance` retornam `ESP_FAIL`. A falha da task de telemetria e do Wi-Fi (`telemetry_start`) usa `app_init_failure()`: no segundo caso `app_set_motors_enabled(true)` é chamado, pois sem painel não haveria como ligar os motores.

### Motores ligados e desligados

`app_set_motors_enabled()` / `app_motors_enabled()` controlam um `atomic_bool` (escrito pelo servidor HTTP no core 0, lido pelo controle no core 1). O valor inicial depende de `CONFIG_BUMBLEBEE_TELEMETRY_WIFI`:

- Wi-Fi ligado: motores **desligados** no boot; a `control_task` espera (`vTaskDelay` de 100 ms em laço) até o painel ligá-los, e só então conta os 5 s de espera.
- Wi-Fi desligado: motores ligados, pois não há como ligá-los.

Desligados, o controle mantém `motor_stop()` e reinicia a estratégia a cada ciclo. O mesmo mecanismo bloqueia a leitura da matriz dos sensores (`app_matriz_json`) com os motores ligados.

## Tasks

**Código-fonte:** `components/application/application.c` (`application_start`), `boundary_task.c`, `control_task.c`, `distance_task.c`, `telemetry_task.c`

| Task | Stack (bytes) | Prioridade | Core | Período | Função |
| --- | --- | --- | --- | --- | --- |
| `boundary` | 2048 | 6 | 1 | 10 ms (`vTaskDelayUntil`) | Lê os 4 sensores de borda e publica em `events`. |
| `control` | 4096 | 5 | 1 | Dirigida por evento: espera nova leitura de borda, com timeout de 50 ms | Estratégia, ré inicial (descida da rampa) e comando dos motores. |
| `distance` | 4096 | 3 | 1 | `vTaskDelay` de 10 ms após cada varredura (o tempo de leitura soma ao período) | Lê os 3 sensores de distância e atende `distance_task_run`. |
| `telemetry` | 3072 | 2 | 0 | 20 ms (`vTaskDelayUntil`) | Lê corrente dos motores, calcula pico de 1 s, publica saúde. |

/// caption | <
**Tabela 3** — Tasks do firmware.
///

/// caption
Fonte: elaborado pelos autores.
///

Pontos relevantes:

- **Prioridade da borda acima do controle:** a leitura de borda é a mais crítica e o controle é cadenciado por ela (10 ms por ciclo efetivo).
- **Watchdog do controle:** se nenhuma leitura de borda chegar em `CONTROL_WATCHDOG_MS` (50 ms), o controle chama `motor_stop()` (falha segura).
- **Sequência da `control_task`:** LED vermelho aceso, espera pelos motores ligados, espera de `START_DELAY_MS` (5000 ms, constante local), LED verde, ré de `RAMPA_RE_MS` (150 ms) a `RAMPA_RE_SPEED` (100%) para jogar a rampa da arena para frente (só se os motores seguem ligados), e laço de luta. A lógica de cada estado está em [Estratégia de luta](estrategia-luta.md).
- **Acesso exclusivo ao I2C:** os 3 VL53L1X compartilham o multiplexador I2C, e selecionar o canal e ler precisam ser uma operação atômica. Qualquer outro código que precise do barramento (hoje, a varredura de matriz do painel) usa `distance_task_run(fn, arg)`: grava o pedido num ponteiro atômico, a `distance_task` executa `fn` entre duas leituras e libera um semáforo binário. Só uma chamada por vez, e não pode ser chamada pela própria `distance_task`. Durante a varredura (cerca de 1 s por sensor) o robô fica cego, por isso só é permitida com os motores desligados.
- **Core 0:** Wi-Fi, TCP/IP (`CONFIG_LWIP_TCPIP_TASK_AFFINITY_CPU0`), servidor HTTP e `telemetry` ficam no core 0, para não preemptar as tasks de controle no core 1.

## `infrastructure/events`

**Código-fonte:** `components/infrastructure/events/include/events.h`, `events.c`

Todos os canais são filas FreeRTOS de capacidade 1 usadas como *mailbox*: a publicação usa `xQueueOverwrite` (nunca bloqueia, mantém só a última amostra). Cada struct carrega `timestamp_ms`.

| Canal | Dado | Publica | Consome / lê | Leitura |
| --- | --- | --- | --- | --- |
| Borda | `events_boundary_data_t` (`on_boundary[4]`, `valid[4]`) | `boundary_task` | `control_task` via `events_wait_boundary` | Consome, com timeout. Cadencia o controle. |
| Distância | `events_distance_data_t` (`distance_mm[3]`, `valid[3]`) | `distance_task` | `control_task` e painel via `events_peek_distance` | Peek, sem consumir nem esperar. `ESP_ERR_NOT_FOUND` se nada foi publicado. |
| Status do controle | `events_control_status_t` (fase, estado, comandos, borda, falhas do motor) | `control_task` a cada ciclo | Painel (`app_status_json`) via `events_peek_control_status` | Peek. |
| Saúde / corrente | `events_health_data_t` (`current_ma[2]`, `current_peak_ma[2]`) | `telemetry_task` | Painel via `events_peek_health` | Peek. |

/// caption | <
**Tabela 4** — Canais de comunicação.
///

/// caption
Fonte: elaborado pelos autores.
///

Índices: distância `DIST_FRONT`, `DIST_LEFT`, `DIST_RIGHT`; corrente `CURRENT_MOTOR_LEFT`, `CURRENT_MOTOR_RIGHT`; bordas de 0 a 3 (ordem em `board.h`). As leituras com `valid[i] = false` indicam falha do sensor e são ignoradas pela estratégia, em linha com a política de erros abaixo.

## `infrastructure/logging`

**Código-fonte:** `components/infrastructure/logging/logging.c`

- Todo `.c` inclui `logging.h` (em vez de `esp_log.h`) e define `TAG` com o nome do módulo.
- `logging_init()` fixa o nível padrão em `ESP_LOG_INFO` para todos os módulos (`esp_log_level_set("*", ESP_LOG_INFO)`). O `sdkconfig.defaults` habilita `CONFIG_LOG_MAXIMUM_LEVEL_DEBUG`, então o nível por módulo pode ser elevado a debug (as linhas de `esp_log_level_set` em `application_init` estão comentadas).
- Instala um `vprintf` que escreve no serial como antes e copia cada linha (sem cores ANSI) para um histórico circular de 64 linhas (`HISTORY_LINES`) de até 160 caracteres (`LOGGING_LINE_MAX`), consultado pelo painel por número de sequência (`logging_history_next`). Conta também os erros (`logging_error_count`).
- Motivo do último reset (`logging_reset_reason`): energia, software, panic, watchdog, brownout ou outro. Se não foi religamento por energia, recupera a última linha de erro gravada em memória RTC (`logging_error_before_reset`), que sobrevive a reset por software, panic e watchdog.
- Regra de uso: logar marcos e mudanças, nunca a cada ciclo dos loops rápidos. As tasks de borda e distância só logam (em debug) quando o valor muda, e falhas de sensor só quando começam.

## Política de tratamento de erros

**Antes da luta:** falhas de inicialização essenciais sobem até `app_main` e reiniciam o chip (com LED amarelo aceso), pois o problema deve ser corrigido em bancada.

**Durante a luta:** `ESP_ERROR_CHECK` é proibido, pois reiniciar deixaria o robô parado e vulnerável. O erro é tratado com uma ação segura e a luta segue, logando só no início do erro.

| Peça | Se falhar durante a luta |
| --- | --- |
| Motor | Sem rotina de recuperação (`stop()` não é chamado). A `control_task` conta as falhas de `motor_set_speed` (`motor_errors`), avisa no máximo 1 vez por segundo e as exibe no painel. |
| Sensor de distância | Ignorar a leitura (`valid = false`; tratar como "nada detectado"). |
| Sensor de borda | Ignorar a leitura (`valid = false`): falha não é tratada como "sem borda" nem como borda. |
| Sensores de corrente | Nada: só monitoram. Falha no init não reinicia o chip e aparece no painel. |
| Sem leitura de borda por 50 ms | `motor_stop()` imediato (watchdog do controle). |

/// caption | <
**Tabela 5** — Ação segura por peça.
///

/// caption
Fonte: elaborado pelos autores, a partir da seção "Tratamento de erros" de `embarcado/README.md` e de `control_task.c`.
///

## Opções do Kconfig

**Código-fonte:** `main/Kconfig.projbuild` (menu "Bumblebee").

| Opção | Padrão | Uso |
| --- | --- | --- |
| `BUMBLEBEE_TELEMETRY_WIFI` | `y` | `application.c`: estado inicial dos motores e `telemetry_start`. |
| `BUMBLEBEE_TELEMETRY_SSID` | `bumblebee-painel` | `application.c` |
| `BUMBLEBEE_TELEMETRY_PASSWORD` | `bumblebee01` | `application.c` |
| `BUMBLEBEE_TELEMETRY_CHANNEL` | 1 | `application.c` |
| `BUMBLEBEE_FIGHT_TIME_LIMIT` | `n` | `control_task.c`: desliga os motores após o tempo de luta. |
| `BUMBLEBEE_FIGHT_TIME_LIMIT_S` | 120 | `control_task.c` (se a anterior estiver ligada) |

/// caption | <
**Tabela 6** — Opções do Kconfig.
///

/// caption
Fonte: elaborado pelos autores.
///

Os parâmetros de luta estão em `components/application/include/strategy.h` (ver [Estratégia de luta](estrategia-luta.md)).

## Build

**Código-fonte:** `CMakeLists.txt`, `sdkconfig.defaults`, `partitions.csv`

- **CMake por componentes:** cada componente tem seu `CMakeLists.txt` com `REQUIRES`/`PRIV_REQUIRES` explícitos (`application` requer `interfaces events board` e, privado, `logging tcrt5000 bts7960 vl53l1x acs712 telemetry`, entre outros). `infrastructure/` e `drivers/` ficam um nível abaixo de `components/` e entram por `EXTRA_COMPONENT_DIRS`.
- **`MINIMAL_BUILD`:** `idf_build_set_property(MINIMAL_BUILD ON)` compila só `main` e suas dependências; toda dependência precisa ser declarada.
- **Alvo:** `esp32s3` (`idf.py set-target esp32s3`). O `sdkconfig` gerado e `build/` não são versionados.
- **`sdkconfig.defaults`:** log máximo em debug; TCP/IP no core 0; flash de 16 MB; tabela de partições customizada; rollback de app habilitado.
- **Partições (`partitions.csv`):** `nvs` (0x6000), `otadata` (0x2000), `phy_init` (0x1000), `ota_0` e `ota_1` (4 MB cada). A OTA grava no app que não está rodando; com o rollback, um firmware que trava antes de subir o Wi-Fi volta ao anterior. A primeira gravação, ou após mudar `partitions.csv`, é por USB (`idf.py flash`). O fluxo OTA está em [Painel de telemetria e OTA](painel-telemetria-ota.md).
- **Comandos:** `idf.py build`, `flash`, `monitor`, `qemu`; OTA com `./ota.sh`.

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| --- | --- | --- | --- | --- |
| 1.0 | 04/12/2026 | Criação do documento | [Felipe Amorim](https://gitlab.com/lipeaaraujo) | |
