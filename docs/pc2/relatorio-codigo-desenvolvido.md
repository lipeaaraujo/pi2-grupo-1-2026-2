# Relatório técnico de desenvolvimento do software — PI2 2026.2

**Projeto:** PI2 2026.2 — Grupo 01, robô de sumô *Bumblebee*  
**Escopo:** arquitetura de firmware, integração ESP-IDF, sensores, motores, comunicação, estratégias de luta, testes e documentação do software.  
**Abrangência:** implementação das funcionalidades no código-fonte e seus contratos, com distinção entre os componentes incorporados à `dev` e os comportamentos desenvolvidos em branches próprias. Os resultados de testes citados correspondem aos registros de teste do próprio projeto.

## 1. Resumo executivo

O firmware do *Bumblebee* foi estruturado em C com o framework ESP-IDF e FreeRTOS. Sua arquitetura reúne contratos de hardware, drivers especializados, configuração de placa, comunicação por filas e grupos de eventos, tarefas de aquisição de sensores, tarefa de controle, estratégias de luta e testes automatizados. A base de execução da `dev` dispõe de drivers concretos para BTS7960, TCRT5000 e VL53L1X, três tarefas principais e uma máquina de estratégias com prioridades definidas.

O desenvolvimento dos comportamentos de combate está distribuído em componentes de software especializados: **fuga**, para reagir à borda do dohyo; **ataque**, para avançar sobre alvos detectados à frente; **reposicionamento**, para girar em direção a alvos laterais; e **busca**, para explorar a arena quando as ações prioritárias não se aplicam. Essas implementações existem nas branches `feature/fuga`, `feat/ataque`, `feature/reposicionamento` e `feat/busca`, respectivamente. Na `dev`, a máquina de estratégias e a interface de comando já existem, mas os quatro callbacks ainda são estruturas reservadas para integração. Por isso, não se considera que as quatro estratégias operem simultaneamente na base principal.

O trabalho inclui mocks, testes Unity para comandos de motor, ataque, fuga e reposicionamento, documentação específica de ensaios e publicação de documentação com MkDocs. Permanecem pendentes a integração conjunta das estratégias, o acionamento do botão de largada, os LEDs, a descida da rampa, a recuperação de falhas de motor e determinadas verificações eletromecânicas de bancada.

## 2. Organização do firmware e responsabilidades

```text
embarcado/
├── main/                             # ponto de entrada app_main
├── components/
│   ├── application/                  # boot, tarefas, estratégia, controle
│   ├── board/                        # pinos, I2C e multiplexador
│   ├── interfaces/include/           # motor.h, distance_sensor.h, boundary_sensor.h
│   ├── mocks/                        # implementações simuladas dos contratos
│   ├── drivers/
│   │   ├── bts7960/                  # ponte H e PWM
│   │   ├── tcrt5000/                 # detecção de borda digital
│   │   └── vl53l1x/                  # sensores ToF e filtragem
│   └── infrastructure/
│       ├── events/                   # filas, bits de largada, mutex I2C
│       └── logging/                  # política central de logs
├── test_app/                         # testes Unity no projeto ESP-IDF separado
├── sdkconfig.defaults               # configurações versionadas
└── CMakeLists.txt                    # descoberta e construção de componentes
```

O desacoplamento aparece nas interfaces por **callbacks e contexto**: a lógica recebe estruturas genéricas, não acessa diretamente os periféricos. Os drivers convertem hardware real para esses contratos, e os mocks oferecem implementações com comportamento controlável. A camada `board` concentra os pinos, barramentos e o multiplexador; a camada `application` centraliza a injeção de dependências, a criação das tarefas e o ciclo de decisão. Essa divisão coincide com os comentários dos cabeçalhos e com o `embarcado/README.md` versionado.

### 2.1 Inicialização do programa

**Código-fonte:** `embarcado/main/main.c`.

```c
void app_main(void)
{
    ESP_ERROR_CHECK(application_init());
    ESP_ERROR_CHECK(application_start());
}
```

`app_main()` não manipula sensores, motores ou GPIOs diretamente: chama `application_init()` e depois `application_start()`. O uso de `ESP_ERROR_CHECK` faz a falha de inicialização interromper o fluxo em vez de iniciar uma aplicação parcialmente configurada. O restante da inicialização fica sob responsabilidade de `application.c`.

## 3. Interfaces de hardware e contratos

As interfaces descritas a seguir foram centralizadas em `embarcado/components/interfaces/include/`, e estão presentes na `dev`.

### 3.1 Interface de motores (`motor.h`)

**Código-fonte:** `embarcado/components/interfaces/include/motor.h`.

```c
#define MOTOR_SPEED_MAX 100

/* true se speed está em -MOTOR_SPEED_MAX..MOTOR_SPEED_MAX. */
static inline bool motor_speed_in_range(int speed)
{
    return speed >= -MOTOR_SPEED_MAX && speed <= MOTOR_SPEED_MAX;
}

typedef struct {
    /*
     * Define a velocidade de cada lado. Valores negativos = ré.
     * Retorna ESP_OK quando o comando é aceito. Ambos em zero comandam parada.
     * Valida ambos os valores antes de atuar: fora da faixa retorna
     * ESP_ERR_INVALID_ARG sem alterar o comando anterior. Essa validação
     * tem precedência sobre falhas operacionais.
     * Em falha operacional retorna o erro do driver; o estado físico dos
     * motores não é garantido pelo contrato.
     */
    esp_err_t (*set_speed)(void *ctx, int left, int right);

    /*
     * Comanda a parada dos dois motores, inclusive se já estiverem parados.
     * ESP_OK confirma que o comando foi aceito, não a imobilidade física.
     * Em falha retorna o erro do driver; não se deve assumir que pararam.
     * Frenagem ou roda livre dependem do driver e devem ser documentadas.
     */
    esp_err_t (*stop)(void *ctx);

    /* Estado do driver concreto, repassado a cada função. */
    void *ctx;
} motor_t;
```

`motor_t` encapsula `set_speed`, `stop` e `ctx`. O comando é expresso na faixa **−100 a +100**: negativo indica ré, positivo avanço e zero parada. A aplicação chama `motor_set_speed()` ou `motor_stop()` sem conhecer a BTS7960. O contrato exige validar **ambos** os lados antes de acionar a saída; uma velocidade fora da faixa devolve `ESP_ERR_INVALID_ARG` sem modificar o comando anterior. Erro operacional, por outro lado, não assegura o estado elétrico/físico dos motores.

### 3.2 Interface de distância (`distance_sensor.h`)

**Código-fonte:** `embarcado/components/interfaces/include/distance_sensor.h`.

```c
#define DISTANCE_SENSOR_NO_TARGET UINT16_MAX

typedef struct {
    /*
     * Lê a distância até o objeto mais próximo, em milímetros (0..65534).
     * A faixa física de medição deve ser documentada pelo driver.
     * Sem objeto no alcance: ESP_OK com DISTANCE_SENSOR_NO_TARGET.
     * Em qualquer erro (barramento, timeout, amostra inválida), o valor
     * apontado por distance_mm não é alterado. Ausência de alvo só deve
     * ser indicada quando identificada pelo driver, nunca por falha de leitura.
     */
    esp_err_t (*read_mm)(void *ctx, uint16_t *distance_mm);

    /* Estado do driver concreto, repassado a cada função. */
    void *ctx;
} distance_sensor_t;
```

`distance_sensor_t` define leitura em **milímetros** e mantém o estado concreto em `ctx`. O sentinela `DISTANCE_SENSOR_NO_TARGET` é `UINT16_MAX`: uma leitura válida sem adversário não é confundida com falha de comunicação. Quando o driver falha, deve devolver erro e preservar o valor anterior no ponteiro de saída. Isso permite que a estratégia descarte uma leitura inválida sem inventar a ausência do oponente.

### 3.3 Interface de borda (`boundary_sensor.h`)

**Código-fonte:** `embarcado/components/interfaces/include/boundary_sensor.h`.

```c
typedef struct {
    /*
     * Retorna ESP_OK e escreve true sobre a borda, false fora dela.
     * Em qualquer erro, retorna o código do driver e mantém inalterado
     * o valor apontado por on_boundary; falha não significa ausência de borda.
     */
    esp_err_t (*is_on_boundary)(void *ctx, bool *on_boundary);

    /* Estado do driver concreto, repassado a cada função. */
    void *ctx;
} boundary_sensor_t;
```

A interface `boundary_sensor_t` expõe `is_on_boundary`. O valor booleano indica presença sobre a faixa branca; erros de leitura devem manter a saída anterior, e não ser interpretados como “não há borda”. Todos os contratos estabelecem que o objeto apontado por `ctx` precisa continuar vivo e que o chamador deve serializar o acesso; o uso não é especificado para ISR.

## 4. Placa e comunicação I2C (`board`)

A camada `board` reúne a pinagem e configura o barramento I2C compartilhado com o multiplexador **TCA9548A**, que permite endereçar três VL53L1X no mesmo endereço I2C (`0x29`) usando canais diferentes.

**Código-fonte:** `embarcado/components/board/include/board.h`.

```c
/* Barramento I2C compartilhado entre ESP32 e TCA9548A. */
#define BOARD_I2C_PORT I2C_NUM_0
#define BOARD_I2C_SDA_GPIO GPIO_NUM_23
#define BOARD_I2C_SCL_GPIO GPIO_NUM_22
#define BOARD_I2C_SPEED_HZ 400000

/* Endereço do multiplexador (A0..A2 em GND) e dos sensores. */
#define BOARD_TCA9548A_ADDR 0x70
#define BOARD_VL53L1X_ADDR 0x29

/* Canais do TCA9548A onde cada VL53L1X está ligado. */
#define BOARD_MUX_CANAL_SENSOR_ESQUERDO 0
#define BOARD_MUX_CANAL_SENSOR_FRONTAL 1
#define BOARD_MUX_CANAL_SENSOR_DIREITO 2
```

Constam GPIO **23/22** (SDA/SCL), comunicação configurada em **400 kHz**, endereço **0x70** para o TCA9548A e canais **0, 1 e 2** para os sensores de distância esquerdo, frontal e direito. O mesmo cabeçalho define quatro sensores de borda em GPIO **19, 4, 2, 15** e as portas de PWM/enable das pontes H.

| Componente | Mapeamento em `board.h` |
|---|---|
| VL53L1X esquerdo/frontal/direito | Canais TCA9548A 0 / 1 / 2 |
| Borda frente/trás/esquerda/direita | GPIO 19 / 4 / 2 / 15 |
| BTS7960 esquerdo RPWM/LPWM/R_EN/L_EN | GPIO 25 / 26 / 27 / 14 |
| BTS7960 direito RPWM/LPWM/R_EN/L_EN | GPIO 32 / 33 / 16 / 17 |
| PWM LEDC esquerda | Canais 0 e 1 |
| PWM LEDC direita | Canais 2 e 3 |

Os comentários do próprio arquivo indicam quais pinos foram validados e quais ainda são provisórios; essa distinção não deve ser apagada na documentação.

**Código-fonte:** `embarcado/components/board/board.c`.

```c
esp_err_t board_mux_selecionar_canal(uint8_t canal)
{
    if (canal > 7) {
        return ESP_ERR_INVALID_ARG;
    }
    if (s_mux == NULL) {
        return ESP_ERR_INVALID_STATE;
    }

    uint8_t mascara = (uint8_t)(1U << canal);
    ESP_RETURN_ON_ERROR(i2c_master_transmit(s_mux, &mascara, sizeof(mascara), -1), TAG,
                        "Falha ao selecionar o canal %u do multiplexador", canal);
    return ESP_OK;
```

`board_mux_selecionar_canal()` rejeita canais fora de `0..7` e o uso anterior à inicialização. Quando válida, a máscara `1U << canal` habilita apenas o canal selecionado. `board_init()` cria o barramento com `i2c_new_master_bus`, registra o multiplexador com `i2c_master_bus_add_device` e preserva uma guarda de inicialização para evitar duplicações. Botão de início e LED estão assinalados como `TODO`.

## 5. Drivers concretos

### 5.1 Driver de borda TCRT5000 (`feature/driver_sensor_borda`, integrado)

O TCRT5000 é utilizado por saída **digital DO**. A calibração preto/branco é realizada pelo potenciômetro do módulo; o firmware compara o GPIO observado com um `white_level` configurado. O código não aplica filtro temporal, priorizando resposta rápida.

**Código-fonte:** `embarcado/components/drivers/tcrt5000/tcrt5000.c`.

```c
static esp_err_t tcrt5000_is_on_boundary(void *ctx, bool *on_boundary)
{
    tcrt5000_t *dev = ctx;

    *on_boundary = gpio_get_level(dev->gpio) == dev->white_level;
    return ESP_OK;
}
```

`tcrt5000_init()` configura o pino de entrada, desabilita pull-up/pull-down internos, valida `white_level` em `{0,1}` e armazena os parâmetros. `tcrt5000_create()` devolve um `boundary_sensor_t` com o callback acima e ponteiro para a instância. A configuração do projeto define `BOARD_BORDA_WHITE_LEVEL` como `0` e cria quatro instâncias. Não existe acesso direto ao GPIO a partir da estratégia.

### 5.2 Driver de motores BTS7960 (`feature/driver_ponte_h`, integrado)

O componente `bts7960` implementa `motor_t` para as duas pontes H; configura **LEDC a 20 kHz, resolução de 10 bits**, canais RPWM/LPWM e sinais de enable. A transformação de percentual de velocidade em ciclo de trabalho de PWM é feita por `abs(speed) * DUTY_MAX / MOTOR_SPEED_MAX`.

**Código-fonte:** `embarcado/components/drivers/bts7960/bts7960.c`.

```c
static esp_err_t set_side(const bts7960_side_config_t *side, int speed)
{
    if (side->invert) {
        speed = -speed;
    }
    uint32_t duty = (uint32_t)abs(speed) * DUTY_MAX / MOTOR_SPEED_MAX;

    /* Sempre zera primeiro o sentido que vai ficar desligado:
     * RPWM e LPWM nunca podem ficar ligados ao mesmo tempo. */
    ledc_channel_t on = speed >= 0 ? side->rpwm_channel : side->lpwm_channel;
    ledc_channel_t off = speed >= 0 ? side->lpwm_channel : side->rpwm_channel;
    esp_err_t err = set_duty(off, 0);
    if (err != ESP_OK) {
        return err;
    }
    return set_duty(on, duty);
}

static esp_err_t bts7960_set_speed(void *ctx, int left, int right)
{
    bts7960_t *dev = ctx;

    if (!motor_speed_in_range(left) || !motor_speed_in_range(right)) {
        return ESP_ERR_INVALID_ARG;
    }

    /* Tenta os dois lados mesmo se o primeiro falhar (ex.: stop() ainda para o
     * outro motor) e devolve o primeiro erro. */
    esp_err_t err_left = set_side(&dev->cfg.left, left);
    esp_err_t err_right = set_side(&dev->cfg.right, right);
    return err_left != ESP_OK ? err_left : err_right;
}
```

Em `set_side()`, `invert` permite inverter o sentido lógico de um lado, quando necessário. Antes de ligar o PWM do sentido escolhido, a função zera o PWM contrário para evitar ativação simultânea de RPWM e LPWM. `bts7960_set_speed()` valida os dois percentuais e tenta aplicar ambos, mesmo quando o primeiro lado falha, retornando o primeiro erro. A função `stop()` reutiliza `(0,0)`. Os comentários do driver caracterizam essa condição como **frenagem** (não roda livre), mas solicitam confirmação em bancada. `bts7960_init()` valida ponteiros, configura timer/canais, habilita pontes e inicia com duty zero; `bts7960_motor_create()` publica a implementação como interface genérica.

### 5.3 Sensores de distância VL53L1X (`feature/sensor-distancia-vl53l1x`, `enhancement` e `integration/distance-sensor`, integrados)

O software trata **três sensores ToF VL53L1X** por meio do TCA9548A. Cada instância armazena `configuracao`, `modo_de_distancia` e `canal_mux`. A ordem do vetor é **esquerda, frontal, direita**. O código usa a dependência externa declarada em `idf_component.yml` como `grrtzm/vl53l1x_library: ^0.3.1`; a lógica mostrada aqui pertence ao wrapper efetivamente versionado no repositório, não ao código interno da biblioteca externa.

**Código-fonte:** `embarcado/components/drivers/vl53l1x/include/sensor_distancia.h`.

```c
#define SENSOR_DISTANCIA_ESQUERDO 0
#define SENSOR_DISTANCIA_FRONTAL 1
#define SENSOR_DISTANCIA_DIREITO 2
```

**Código-fonte:** `embarcado/components/drivers/vl53l1x/sensor_distancia.c`.

```c
sensor_distancia_t* sensor_distancia_iniciar_sensores(void) {
    if (!sensor_distancia_iniciado)
    {
        sensor_distancia_t *sensores = (sensor_distancia_t*) malloc(sizeof(sensor_distancia_t) * SENSOR_DISTANCIA_QUANTIDADE);
        if (sensores == NULL) {
            ESP_LOGE(TAG, "Falha ao alocar vetor de sensores");
            abort();
        }
        sensores[SENSOR_DISTANCIA_ESQUERDO] = sensor_distancia_iniciar_sensor(BOARD_MUX_CANAL_SENSOR_ESQUERDO);
        sensores[SENSOR_DISTANCIA_FRONTAL] = sensor_distancia_iniciar_sensor(BOARD_MUX_CANAL_SENSOR_FRONTAL);
        sensores[SENSOR_DISTANCIA_DIREITO] = sensor_distancia_iniciar_sensor(BOARD_MUX_CANAL_SENSOR_DIREITO);

        sensor_distancia_iniciado = 1;
        return sensores;
    } else {
        ESP_LOGI(TAG, "Operação de inicialização não concluída. Sensores já estavam inicializados!");
        return NULL;
    }
}
```

`sensor_distancia_iniciar_sensor()` seleciona o canal no mux, obtém o barramento já inicializado, aloca a configuração de cada sensor, inicializa a biblioteca VL53L1X e consulta o identificador do dispositivo. `sensor_distancia_iniciar_sensores()` cria o vetor de três instâncias com os canais definidos em `board.h` e bloqueia uma segunda inicialização com uma flag global. Em determinadas falhas de inicialização utiliza `ESP_ERROR_CHECK`/`abort()`, coerente com a opção do projeto de não continuar após falhas no boot.

A seleção do modo de medição ajusta tempo de macro e intervalo entre medições: **curto** (16 e 20 ms), **médio** (130 e 33 ms) e **longo** (220 e 140 ms), conforme parâmetros passados às funções do driver externo. O cabeçalho descreve alcances nominais aproximados de 1,3 m, 2,9 m e 4 m; são valores nominais informados nos arquivos do projeto, distintos dos resultados de ensaio de bancada.

**Código-fonte:** `embarcado/components/drivers/vl53l1x/sensor_distancia.c`.

```c
esp_err_t sensor_distancia_ler_filtrado(sensor_distancia_t *sensor, int n_amostras, uint16_t* distancia_mm)  { // é importante manter os valores pre-definidos no modo de distancia
    if (sensor == NULL || sensor->configuracao == NULL || n_amostras <= 0) {
        return ESP_ERR_INVALID_ARG;
    }
    vl53l1x_result_t resultados[n_amostras];
    for (int amostra_i = 0; amostra_i < n_amostras; amostra_i++)
    {
        // Sem log de falha aqui: caminho de leitura rápido. Quem chama loga quando a falha começa.
        if (selecionar_sensor(sensor) != ESP_OK) {
            return ESP_FAIL;
        } else {
            vl53l1x_result_t r = {0};
            esp_err_t err = vl53l1x_read(sensor->configuracao, &r, 200);
            if (err == ESP_OK)
            {
                resultados[amostra_i] = r;
            }
            else
            {
                return ESP_FAIL;
            }
        }
        //vTaskDelay(pdMS_TO_TICKS(50)); // serve só pra leitura até onde sei.
    }
    int valido = 1;
    uint16_t soma = 0;
    for (int amostra_j = 0; amostra_j < n_amostras; amostra_j++) {
        vl53l1x_result_t resultado_j = resultados[amostra_j];
        ESP_LOGD(TAG, "canal=%u status=%u dist=%u mm sigma=%u mm signal=%u kcps ambient=%u kcps", sensor->canal_mux,
                 resultado_j.status, resultado_j.distance_mm, resultado_j.sigma_mm, resultado_j.signal_kcps, resultado_j.ambient_kcps);
        // status 0 = OK; status 4 = out of bounds;
        // status 4 sem status 2 próximo é confiável, mas menos milimetricamente preciso.
        if (resultado_j.status == 0 || resultado_j.status == 4) {
            soma += resultado_j.distance_mm;
        }
        else
        {
            valido = 0;
        }
    }
    if (!valido) {
        *distancia_mm = DISTANCE_SENSOR_NO_TARGET;
        return ESP_OK;
    }
    *distancia_mm = soma / n_amostras;
    return ESP_OK;
}
```

`sensor_distancia_ler_filtrado()` repete `vl53l1x_read()` pelo número de amostras escolhido e verifica o campo `status`. Os status `0` e `4` são aceitos; qualquer outro status faz a função devolver `ESP_OK` com `DISTANCE_SENSOR_NO_TARGET`, enquanto uma falha de seleção ou leitura retorna erro. Se todas forem aceitas, devolve a **média aritmética simples**, em milímetros. A documentação descreve “média móvel”; a implementação mostrada é uma média por lote (`n_amostras`), sem janela persistente entre chamadas. `sensor_distancia_ler()` utiliza **5, 3 ou 1** amostras conforme o modo, de forma a buscar aproximadamente 100 ms de tempo de aquisição. Também há funções de iniciar/parar leituras e liberar as alocações.

Pontos técnicos observáveis: a soma é armazenada em `uint16_t`, suscetível a transbordamento ao acumular várias distâncias; e a implementação não verifica ponteiro `distancia_mm == NULL` em todas as entradas. São características detectadas por inspeção, **não resultados de execução ou falhas reproduzidas**.

**Código-fonte:** `embarcado/components/drivers/vl53l1x/sensor_distancia.c`.

```c
distance_sensor_t sensor_distancia_como_interface(sensor_distancia_t *sensor)
{
    return (distance_sensor_t){
        .read_mm = (void *) sensor_distancia_ler,
        .ctx = sensor
    };
}
```

O adaptador publica o wrapper como `distance_sensor_t`, permitindo à task utilizar `distance_sensor_read_mm()` independentemente do sensor concreto. O `ctx` aponta para a estrutura do VL53L1X. A interface é obtida na inicialização da aplicação após inicializar e configurar as leituras.

## 6. Infraestrutura: eventos, sincronização e logs

### 6.1 Comunicação entre tasks (`events`)

A infraestrutura mantém **duas filas de capacidade 1** (borda e distância), um `EventGroup` para o sinal de largada e um mutex para sincronização I2C.

**Código-fonte:** `embarcado/components/infrastructure/events/include/events.h`.

```c
#define EVENTS_DISTANCE_SENSOR_COUNT 3
#define EVENTS_BOUNDARY_SENSOR_COUNT 4

/* Estados da Luta (EventGroup) */
```

**Código-fonte:** `embarcado/components/infrastructure/events/events.c`.

```c
esp_err_t events_publish_distance(const events_distance_data_t *data)
{
    if (data == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    if (s_distance_queue == NULL) {
        return ESP_ERR_INVALID_STATE;
    }

    xQueueOverwrite(s_distance_queue, data);
    return ESP_OK;
}

esp_err_t events_peek_distance(events_distance_data_t *data)
{
    if (data == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    if (s_distance_queue == NULL) {
        return ESP_ERR_INVALID_STATE;
    }

    return xQueuePeek(s_distance_queue, data, 0) == pdTRUE ? ESP_OK : ESP_ERR_NOT_FOUND;
}
```

As publicações usam `xQueueOverwrite()`: uma leitura substitui a anterior e não cria acúmulo. O controle **consome** uma amostra de borda com `events_wait_boundary()` e consulta sem consumir a última distância com `events_peek_distance()`. O resultado da leitura é acompanhado de `valid[]` por sensor e `timestamp_ms`, o que permite à lógica de decisão recusar dados inválidos/desatualizados. A infraestrutura também expõe funções para sinalizar, limpar, consultar e esperar bits da luta (`events_*_fight_bits`) e adquirir/devolver mutex (`events_i2c_mutex_take/give`). O mutex existe, mas a inspeção do wrapper VL53L1X não encontrou uso explícito dessas funções nas leituras do sensor; portanto, não se deve afirmar que todas as operações de I2C já estão protegidas pelo mutex.

### 6.2 Logging (`logging`)

**Código-fonte:** `embarcado/components/infrastructure/logging/logging.c`.

```c
esp_err_t logging_init(void)
{
    /* Nível padrão de todos os módulos. */
    esp_log_level_set("*", ESP_LOG_INFO);

    /* Para investigar um módulo específico, suba só o nível dele. Ex.:
     * esp_log_level_set("motor", ESP_LOG_DEBUG);
     */

    esp_reset_reason_t reason = esp_reset_reason();
    if (reason == ESP_RST_POWERON || reason == ESP_RST_SW) {
        ESP_LOGI(TAG, "Último reset: %s", reset_reason_str(reason));
    } else {
        ESP_LOGW(TAG, "Último reset: %s (%d)", reset_reason_str(reason), reason);
    }

    return ESP_OK;
}
```

`logging_init()` configura `ESP_LOG_INFO` por padrão e consulta a causa do último reset: inicialização por energia/software é informativa; watchdog, brownout e outras causas geram alerta. A convenção do projeto é usar `ESP_LOGE/W/I/D` com um `TAG` por módulo e evitar mensagens contínuas nos loops rápidos; `distance_task` limita logs repetidos ao momento em que a leitura passa de válida para inválida, e `control_task` agrega falhas de motor em intervalos de 1 segundo.

## 7. Camada de aplicação e FreeRTOS

### 7.1 Inicialização e injeção de dependências

**Código-fonte:** `embarcado/components/application/application.c`.

```c
esp_err_t application_init(void)
{
    ESP_RETURN_ON_ERROR(logging_init(), TAG, "Falha ao inicializar o logging");
    ESP_RETURN_ON_ERROR(events_init(), TAG, "Falha ao inicializar infra de eventos");
    ESP_RETURN_ON_ERROR(board_init(), TAG, "Falha ao inicializar a placa");

    ESP_RETURN_ON_ERROR(bts7960_init(&s_motor, &s_motor_cfg), TAG, "Falha ao inicializar as pontes H");
    s_deps.motor = bts7960_motor_create(&s_motor);

    sensor_distancia_t *sensores = sensor_distancia_iniciar_sensores();
    ESP_RETURN_ON_FALSE(sensores != NULL, ESP_ERR_INVALID_STATE, TAG, "Sensores de distância já inicializados");
    for (int i = 0; i < EVENTS_DISTANCE_SENSOR_COUNT; i++) {
        /* modo curto: ~1,3 m, 100 ms filtrado */
        ESP_RETURN_ON_FALSE(sensor_distancia_definir_modo_de_distancia(&sensores[i], 0), ESP_FAIL, TAG,
                            "Falha ao definir o modo do sensor de distância %d", i);
    }
    ESP_RETURN_ON_FALSE(sensor_distancia_iniciar_leitura(sensores, EVENTS_DISTANCE_SENSOR_COUNT), ESP_FAIL, TAG,
                        "Falha ao iniciar a leitura dos sensores de distância"); /* modo contínuo */
    for (int i = 0; i < EVENTS_DISTANCE_SENSOR_COUNT; i++) {
        s_deps.distance[i] = sensor_distancia_como_interface(&sensores[i]);
    }

    for (int i = 0; i < EVENTS_BOUNDARY_SENSOR_COUNT; i++) {
        ESP_RETURN_ON_ERROR(tcrt5000_init(&s_borda[i], s_borda_gpio[i], BOARD_BORDA_WHITE_LEVEL), TAG,
                            "Falha ao inicializar o sensor de borda %d (GPIO %d)", i, (int)s_borda_gpio[i]);
        s_deps.boundary[i] = tcrt5000_create(&s_borda[i]);
    }

    ESP_LOGI(TAG, "Aplicação inicializada");
    return ESP_OK;
}
```

`application_init()` executa na sequência: inicialização de logging, eventos e placa; criação do driver BTS7960 e da interface `motor_t`; inicialização dos três VL53L1X e configuração do modo curto; início de leituras e conversão de cada sensor para `distance_sensor_t`; inicialização dos quatro TCRT5000 com pinagem e nível da borda; associação às interfaces `boundary_sensor_t`. O estado agregado fica em `app_deps_t`, com um motor, três distâncias e quatro sensores de borda. Assim, as tasks não precisam conhecer o tipo do driver concreto.

**Código-fonte:** `embarcado/components/application/application.c`.

```c
esp_err_t application_start(void)
{
    if (xTaskCreatePinnedToCore(boundary_task, "boundary", 2048, s_deps.boundary, 6, NULL, 1) != pdPASS) {
        ESP_LOGE(TAG, "Falha ao iniciar a task de borda");
        return ESP_FAIL;
    }

    if (xTaskCreatePinnedToCore(control_task, "control", 4096, &s_deps, 5, NULL, 1) != pdPASS) {
        ESP_LOGE(TAG, "Falha ao iniciar a task de controle");
        return ESP_FAIL;
    }

    if (xTaskCreatePinnedToCore(distance_task, "distance", 4096, s_deps.distance, 3, NULL, 1) != pdPASS) {
        ESP_LOGE(TAG, "Falha ao iniciar a task de distância");
        return ESP_FAIL;
    }

    // TODO: instalar o botão de largada

    ESP_LOGI(TAG, "Aplicação iniciada");
    return ESP_OK;
}
```

`application_start()` cria três tarefas presas ao núcleo **1**: `boundary` (stack 2048, prioridade 6), `control` (4096, prioridade 5) e `distance` (4096, prioridade 3). A tarefa de borda recebe o vetor de interfaces de borda; a de distância recebe seu vetor; a de controle recebe `app_deps_t`. A prioridade numérica maior da borda reflete o caráter crítico da detecção de limite. O botão de largada ainda está pendente de integração.

### 7.2 Aquisição de borda (`boundary_task.c`)

**Código-fonte:** `embarcado/components/application/boundary_task.c`.

```c
#define BOUNDARY_PERIOD_MS 10

void boundary_task(void *arg)
{
    const boundary_sensor_t *sensors = arg;
    events_boundary_data_t data = {0};
    TickType_t last_wake = xTaskGetTickCount();

    for (;;) {
        for (int i = 0; i < EVENTS_BOUNDARY_SENSOR_COUNT; i++) {
            data.valid[i] = boundary_sensor_is_on_boundary(&sensors[i], &data.on_boundary[i]) == ESP_OK;
        }
        data.timestamp_ms = (uint32_t)(esp_timer_get_time() / 1000);
        events_publish_boundary(&data);
        vTaskDelayUntil(&last_wake, pdMS_TO_TICKS(BOUNDARY_PERIOD_MS));
    }
}
```

A task lê periodicamente os quatro TCRT5000, registra `on_boundary[i]`, marca `valid[i]` conforme o retorno da interface, carimba a leitura em milissegundos com `esp_timer_get_time()` e publica uma estrutura completa na fila. `vTaskDelayUntil()` busca uma periodicidade de **10 ms** para a amostragem de borda.

### 7.3 Aquisição de distância (`distance_task.c`)

**Código-fonte:** `embarcado/components/application/distance_task.c`.

```c
#define DISTANCE_MIN_PERIOD_MS 10

static const char *TAG = "distance_task";

void distance_task(void *arg)
{
    const distance_sensor_t *sensors = arg;
    events_distance_data_t data = {0};
    bool estava_valido[EVENTS_DISTANCE_SENSOR_COUNT];
    for (int i = 0; i < EVENTS_DISTANCE_SENSOR_COUNT; i++) {
        estava_valido[i] = true;
    }

    for (;;) {
        for (int i = 0; i < EVENTS_DISTANCE_SENSOR_COUNT; i++) {
            esp_err_t err = distance_sensor_read_mm(&sensors[i], &data.distance_mm[i]);
            data.valid[i] = err == ESP_OK;
            if (!data.valid[i] && estava_valido[i]) {
                ESP_LOGW(TAG, "Falha de leitura no sensor de distância %d: %s", i, esp_err_to_name(err));
            }
            estava_valido[i] = data.valid[i];
        }
        data.timestamp_ms = (uint32_t)(esp_timer_get_time() / 1000);
        events_publish_distance(&data);
        vTaskDelay(pdMS_TO_TICKS(DISTANCE_MIN_PERIOD_MS)); /* sem isso a task ocupa a CPU e o watchdog reinicia */
    }
}
```

A task lê cada uma das três interfaces, define `valid[i]`, registra `distance_mm[i]` e publica o conjunto com timestamp. O vetor `estava_valido[]` serve para registrar o primeiro erro de leitura após um período válido, sem repetir o aviso em todos os ciclos. A pausa mínima após cada lote é **10 ms** (`vTaskDelay`), mas **não corresponde à duração real total da varredura**, pois cada leitura filtrada do VL53L1X pode demandar múltiplas medições. Por isso não é correto inferir uma taxa garantida de 100 Hz para os três sensores.

### 7.4 Controle, largada e acionamento (`control_task.c`)

**Código-fonte:** `embarcado/components/application/control_task.c`.

```c
#define START_DELAY_MS 5000
#define CONTROL_WATCHDOG_MS 50
```

**Código-fonte:** `embarcado/components/application/control_task.c`.

```c
void control_task(void *arg)
{
    app_deps_t *deps = arg;

    motor_stop(&deps->motor);
    // TODO: apagar LEDs
    ESP_LOGI(TAG, "STANDBY: aguardando botão de largada");
    events_wait_fight_bits(EVENTS_FIGHT_BIT_START_TRIGGER, true, true, UINT32_MAX, NULL);

    ESP_LOGI(TAG, "ESPERA: 5s");
    // TODO: acender o LED vermelho
    vTaskDelay(pdMS_TO_TICKS(START_DELAY_MS));
    // TODO(DD3): checar saúde dos sensores

    ESP_LOGI(TAG, "LUTA");
    // TODO: apagar o LED vermelho e acender o verde
    // TODO: acionar descida da rampa (RF21). Ainda não se sabe se a rampa é acionada por software.

    strategy_t strategy;
    strategy_init(&strategy);
    events_boundary_data_t boundary;
    events_distance_data_t distance;
    uint32_t motor_errors = 0;
    uint32_t last_error_log_ms = 0;

    for (;;) {
        if (events_wait_boundary(&boundary, CONTROL_WATCHDOG_MS) != ESP_OK) {
            motor_stop(&deps->motor);
            continue;
        }
        bool has_distance = events_peek_distance(&distance) == ESP_OK;
        strategy_input_t in = { &boundary, has_distance ? &distance : NULL, now_ms() };
        strategy_state_t before = strategy.state;
        strategy_cmd_t cmd = strategy_step(&strategy, &in);
        if (strategy.state != before) {
            ESP_LOGD(TAG, "estado %d -> %d", before, strategy.state);
        }
        if (motor_set_speed(&deps->motor, cmd.left, cmd.right) != ESP_OK) {
            motor_errors++;
        }
        /* Log no máximo 1x/s; não há recuperação definida para falha do motor. */
        if (motor_errors > 0 && in.now_ms - last_error_log_ms >= ERROR_LOG_PERIOD_MS) {
            ESP_LOGW(TAG, "%" PRIu32 " falhas em motor_set_speed desde o último aviso", motor_errors);
            motor_errors = 0;
            last_error_log_ms = in.now_ms;
        }
    }
}
```

O controle começa enviando parada, espera o bit `EVENTS_FIGHT_BIT_START_TRIGGER`, aplica o atraso inicial de **5 s**, inicializa o estado da estratégia e entra no laço principal. Para cada iteração, espera uma **nova** leitura de borda, com watchdog de **50 ms**. Se não houver leitura a tempo, manda parar e recomeça. Quando a leitura chega, faz `peek` da última distância; a ausência de distância vira ponteiro `NULL` em `strategy_input_t`. `strategy_step()` devolve `left/right`, que são transmitidos por `motor_set_speed()`. Falhas de comando são contabilizadas e avisadas no log, porém o comentário reconhece que **não há rotina de recuperação definida**. O código ainda apresenta TODOs para LEDs, botão físico, verificação de saúde dos sensores e descida da rampa.

A configuração `Kconfig.projbuild` declara as opções abaixo:

| Configuração Kconfig | Valor padrão |
|---|---:|
| `BUMBLEBEE_START_DELAY_MS` | 5000 ms |
| `BUMBLEBEE_MAX_SPEED_PCT` | 100% |
| `BUMBLEBEE_SEARCH_SPEED_PCT` | 40% |
| `BUMBLEBEE_CONTROL_PERIOD_MS` | 10 ms |
| `BUMBLEBEE_OPPONENT_DETECT_MM` | 600 mm |
| `BUMBLEBEE_BOUNDARY_REVERSE_MS` | 300 ms |

**Na implementação examinada de `control_task.c` o atraso de 5 s e o watchdog de 50 ms são macros locais**; as opções do Kconfig não aparecem consumidas nesse fluxo. Portanto, elas não devem ser apresentadas como ajustes operacionais já conectados à lógica.

## 8. Máquina de estratégias e política de decisão

### 8.1 Estados, entradas e comandos

**Código-fonte:** `embarcado/components/application/include/strategy.h` (`dev`).

```c
typedef enum {
    ST_PARADO,
    ST_FUGA,
    ST_ATAQUE,
    ST_REPOSICIONA,
    ST_BUSCA
} strategy_state_t;

typedef struct {
    int left, right;
} strategy_cmd_t;

typedef struct {
    const events_boundary_data_t *boundary;
    const events_distance_data_t *distance;
    uint32_t now_ms;
} strategy_input_t;

typedef struct {
    strategy_state_t state;
} strategy_t;
```

A máquina representa o resultado da decisão por meio de `strategy_state_t` e produz um par de velocidades de motores em `strategy_cmd_t`, no intervalo de −100 a +100. A entrada de cada iteração reúne a leitura mais recente de borda, a leitura de distância (que pode ser `NULL`) e o instante corrente. O objeto `strategy_t` mantém informações entre iterações. Na versão-base, contém somente o estado vencedor; as branches de fuga e busca acrescentam campos de temporização próprios, sem que esses campos estejam unificados em uma única definição do tipo.

### 8.2 Filtro de leituras e ordem de prioridade

**Código-fonte:** `embarcado/components/application/strategy.c` (`dev`).

```c
static uint16_t distance_mm(const strategy_input_t *in, int idx)
{
    const events_distance_data_t *d = in->distance;
    if (d == NULL || !d->valid[idx] ||
        in->now_ms - d->timestamp_ms > DISTANCE_MAX_AGE_MS) {
        return DISTANCE_SENSOR_NO_TARGET;
    }
    return d->distance_mm[idx];
}
```

A função centraliza o tratamento de entradas indisponíveis, inválidas ou com mais de **200 ms**. Em qualquer uma dessas situações, retorna `DISTANCE_SENSOR_NO_TARGET`, impedindo que uma medida antiga seja interpretada como adversário. O uso de subtração com `uint32_t` também acomoda a passagem do contador de tempo pelo seu valor máximo, dentro das hipóteses usuais de medição de duração.

**Código-fonte:** `embarcado/components/application/strategy.c` (`dev`).

```c
static const struct {
    strategy_state_t state;
    behavior_fn fn;
} BEHAVIORS[] = {
    { ST_FUGA, fuga },
    { ST_ATAQUE, ataque },
    { ST_REPOSICIONA, reposiciona },
    { ST_BUSCA, busca },
};

void strategy_init(strategy_t *s)
{
    *s = (strategy_t){ .state = ST_PARADO };
}

strategy_cmd_t strategy_step(strategy_t *s, const strategy_input_t *in)
{
    strategy_cmd_t cmd = { 0, 0 };
    for (size_t i = 0; i < sizeof(BEHAVIORS) / sizeof(BEHAVIORS[0]); i++) {
        if (BEHAVIORS[i].fn(s, in, &cmd)) {
            s->state = BEHAVIORS[i].state;
            return cmd;
        }
    }
    s->state = ST_PARADO;
    return cmd;
}
```

A ordem de avaliação é **fuga → ataque → reposicionamento → busca**. O primeiro comportamento que retorna `true` determina o comando e o estado do ciclo. Quando nenhum assume, o estado passa a `ST_PARADO` e a saída permanece `(0, 0)`. A prioridade é essencial: uma fuga corretamente integrada deve ser examinada antes de qualquer avanço contra o oponente. A configuração de prioridades existe na `dev`, mas seus callbacks de combate ainda retornam `false`; as implementações a seguir são funcionalidades de desenvolvimento em branches próprias, ainda não reunidas em uma única versão de `strategy.c`.

## 9. Estratégia de fuga da borda

**Arquivos principais:** `embarcado/components/application/strategy.c` e `embarcado/components/application/include/strategy.h` (`feature/fuga`).

A fuga evita que o robô permaneça na região externa da arena ao detectar a faixa de borda. O comportamento possui duas modalidades: **fuga leve**, quando nenhuma leitura válida e recente indica adversário muito próximo; e **fuga desesperada**, quando algum sensor de distância detecta um objeto a menos de 150 mm enquanto há borda detectada. As manobras persistem por um intervalo determinado mesmo que a borda deixe de aparecer momentaneamente.

### 9.1 Parâmetros, posição dos sensores e memória da manobra

**Código-fonte:** `embarcado/components/application/include/strategy.h` (`feature/fuga`).

```c
#define FUGA_INIMIGO_PERTO_MM 150
#define FUGA_GIRO_SPEED       60
#define FUGA_AVANCO_SPEED     60
#define FUGA_GIRO_135_MS      300
#define FUGA_GIRO_90_MS       200
#define FUGA_AVANCO_MS        300
#define FUGA_DESESPERADA_MS   200
```

Os limites foram estabelecidos como valores iniciais para calibração em arena. O código associa 300 ms ao giro estimado em aproximadamente 135°, 200 ms ao giro aproximado de 90°, 300 ms ao avanço reto e 200 ms à persistência da fuga desesperada. **Esses ângulos são estimados pelo tempo, não medidos por encoder ou IMU**; a orientação real depende de velocidade, atrito e características mecânicas.

**Código-fonte:** `embarcado/components/application/include/strategy.h` (`feature/fuga`).

```c
struct {
    uint32_t until_ms;
    strategy_cmd_t cmd;
} fuga;
```

O campo `until_ms` representa o instante final da manobra e `cmd` conserva o comando ativo entre chamadas de `strategy_step()`. Esse estado é parte de `strategy_t` nessa implementação, evitando que o temporizador seja reiniciado toda vez que a task de controle recebe uma nova leitura da mesma borda.

**Código-fonte:** `embarcado/components/application/strategy.c` (`feature/fuga`).

```c
enum { BORDA_FRENTE = 0, BORDA_TRAS = 1, BORDA_ESQUERDA = 2, BORDA_DIREITA = 3 };

static bool boundary_hit(const strategy_input_t *in, int i)
{
    return in->boundary->valid[i] && in->boundary->on_boundary[i];
}
```

A ordem dos sensores é frente, trás, esquerda e direita. Uma detecção só é considerada quando `valid[i]` é verdadeira e `on_boundary[i]` indica borda. Quando duas posições estão ativas, a busca linear dos índices favorece a primeira, conferindo prioridade à borda frontal sobre as outras.

### 9.2 Detecção de adversário próximo

**Código-fonte:** `embarcado/components/application/strategy.c` (`feature/fuga`).

```c
static bool inimigo_perto(const strategy_input_t *in)
{
    for (int i = 0; i < EVENTS_DISTANCE_SENSOR_COUNT; i++) {
        if (distance_mm(in, i) < FUGA_INIMIGO_PERTO_MM) {
            return true;
        }
    }
    return false;
}
```

A decisão de proximidade considera os **três** sensores ToF. O limite usa comparação estrita (`< 150 mm`); uma distância exatamente igual a 150 mm não ativa a modalidade desesperada. Leitura inválida, antiga ou ausente equivale ao sentinela sem alvo e não conta como proximidade, razão pela qual a fuga leve ainda pode ser selecionada diante de uma borda mesmo com falha no sensor de distância.

### 9.3 Decisão da fuga e comandos por direção

**Código-fonte:** `embarcado/components/application/strategy.c` (`feature/fuga`).

```c
if (borda >= 0 && inimigo_perto(in)) {
    switch (borda) {
    case BORDA_FRENTE:   s->fuga.cmd = (strategy_cmd_t){ -max, -max };   break;
    case BORDA_TRAS:     s->fuga.cmd = (strategy_cmd_t){ max, max };     break;
    case BORDA_ESQUERDA: s->fuga.cmd = (strategy_cmd_t){ max, max / 2 }; break;
    case BORDA_DIREITA:  s->fuga.cmd = (strategy_cmd_t){ max / 2, max }; break;
    }
    s->fuga.until_ms = in->now_ms + FUGA_DESESPERADA_MS;
} else if (borda >= 0 && !ativa) {
    uint32_t ms = 0;
    switch (borda) {
    case BORDA_FRENTE:   s->fuga.cmd = (strategy_cmd_t){ -giro, giro };    ms = FUGA_GIRO_135_MS; break;
    case BORDA_TRAS:     s->fuga.cmd = (strategy_cmd_t){ avanco, avanco }; ms = FUGA_AVANCO_MS;   break;
    case BORDA_ESQUERDA: s->fuga.cmd = (strategy_cmd_t){ giro, -giro };    ms = FUGA_GIRO_90_MS;  break;
    case BORDA_DIREITA:  s->fuga.cmd = (strategy_cmd_t){ -giro, giro };    ms = FUGA_GIRO_90_MS;  break;
    }
    s->fuga.until_ms = in->now_ms + ms;
} else if (!ativa) {
    return false;
}
*out = s->fuga.cmd;
return true;
```

As variáveis `max`, `giro` e `avanco` recebem, respectivamente, `MOTOR_SPEED_MAX` (=100), `FUGA_GIRO_SPEED` (=60) e `FUGA_AVANCO_SPEED` (=60). Os comandos resultantes são:

| Sensor em borda | Fuga leve | Duração leve | Fuga desesperada | Persistência desesperada |
|---|---|---:|---|---:|
| Frente | `(-60, +60)` — giro anti-horário | 300 ms | `(-100, -100)` — ré total | 200 ms |
| Trás | `(+60, +60)` — avanço | 300 ms | `(+100, +100)` — avanço total | 200 ms |
| Esquerda | `(+60, -60)` — giro horário | 200 ms | `(+100, +50)` — curva | 200 ms |
| Direita | `(-60, +60)` — giro anti-horário | 200 ms | `(+50, +100)` — curva | 200 ms |

Uma nova leitura de borda **não reinicia** o tempo da fuga leve enquanto a manobra está ativa. A modalidade desesperada tem prioridade dentro do próprio comportamento: quando há borda e inimigo próximo, o comando é atualizado mesmo durante uma fuga leve. Se uma manobra permanece dentro de `until_ms`, o mesmo comando continua sendo emitido após a borda desaparecer; terminado o intervalo sem nova detecção, a estratégia deixa o controle para a próxima prioridade.

**Limites observáveis:** borda inválida é ignorada pelo helper, não tratada globalmente como obrigação de parar; a lógica não mede o ângulo efetivamente girado; e uma borda ainda detectada ao término de uma manobra leve pode iniciar outra manobra. A recuperação do robô na arena exige validação física dos tempos e sentidos.

## 10. Estratégia de ataque frontal

**Arquivos principais:** `embarcado/components/application/strategy.c`, `embarcado/test_app/main/test_strategy.c` (`feat/ataque`).

A estratégia de ataque utiliza a leitura frontal para ordenar avanço retilíneo quando existe um alvo dentro do alcance configurado. Seu comportamento inclui dois níveis de velocidade: aproximação e empurrão.

**Código-fonte:** `embarcado/components/application/strategy.c` (`feat/ataque`).

```c
#define ATTACK_RANGE_MM 600
#define PUSH_RANGE_MM   150
#define ATTACK_SPEED    70

static bool ataque(strategy_t *s, const strategy_input_t *in, strategy_cmd_t *out)
{
    uint16_t front = distance_mm(in, DIST_FRONT);
    if (front >= ATTACK_RANGE_MM) {
        return false;
    }

    int speed = front < PUSH_RANGE_MM ? MOTOR_SPEED_MAX : ATTACK_SPEED;
    *out = (strategy_cmd_t){ speed, speed };
    return true;
}
```

O sensor central ocupa o índice `DIST_FRONT = 1`. Quando sua leitura válida e recente está **abaixo de 600 mm**, o ataque assume o ciclo. Para distâncias de **150 a 599 mm**, os motores recebem `(70,70)`; para distâncias **inferiores a 150 mm**, recebem `(100,100)`. Medidas iguais a 600 mm, leituras inválidas e leituras antigas não iniciam o ataque, porque o helper `distance_mm()` retorna o sentinela ou o comparador exclui o limiar. O motor recebe o mesmo valor nos dois lados para avançar em linha reta. Não há correção proporcional de direção ou cálculo de velocidade relativa do adversário nessa rotina.

O teste de ataque utiliza entradas sintéticas e verifica os comandos e o estado escolhido. Também cobre o limiar de 600 mm, o sentinela sem alvo, pacote ausente, leitura antiga e flag de validade falsa. A função de ataque pressupõe a prioridade `ST_ATAQUE` após `ST_FUGA`; contudo, nessa branch a fuga ainda é um callback provisório. Os vetores auxiliares de borda nessa linha utilizam cinco entradas, enquanto o contrato atual da `dev` utiliza quatro, ponto que precisa ser conciliado antes da integração conjunta.

## 11. Estratégia de reposicionamento lateral

**Arquivos principais:** `embarcado/components/application/strategy.c`, `embarcado/test_app/main/test_strategy.c` (`feature/reposicionamento`).

A rotina de reposicionamento converte a proximidade lateral do adversário em uma rotação do robô em torno do próprio eixo. A implementação está contida no callback `reposiciona()` da máquina de estados, sem necessidade de um componente `.c` separado e sem campo adicional de estado persistente.

### 11.1 Limites e seleção do lado

**Código-fonte:** `embarcado/components/application/strategy.c` (`feature/reposicionamento`).

```c
#define DISTANCE_MAX_AGE_MS 200
#define SIDE_RANGE_MM 500
#define TURN_SPEED 50

static bool reposiciona(strategy_t *s, const strategy_input_t *in, strategy_cmd_t *out)
{
    (void)s;
    uint16_t left = distance_mm(in, DIST_LEFT);
    uint16_t right = distance_mm(in, DIST_RIGHT);

    if (left >= SIDE_RANGE_MM && right >= SIDE_RANGE_MM) {
        return false;
    }

    *out = left < right
        ? (strategy_cmd_t){ -TURN_SPEED, TURN_SPEED }
        : (strategy_cmd_t){ TURN_SPEED, -TURN_SPEED };
    return true;
}
```

A estratégia considera os índices **0** (esquerda) e **2** (direita) e escolhe o menor valor elegível. Caso ambos os sensores estejam a **500 mm ou mais**, o callback retorna `false`; se pelo menos um estiver abaixo de **500 mm**, o reposicionamento assume o controle. Um alvo mais próximo à esquerda produz `(-50,+50)`; à direita produz `(+50,-50)`. **O empate favorece o giro à direita**, pois a comparação é estrita (`left < right`). Os números são parâmetros iniciais, sujeitos à calibração.

O filtro de idade (200 ms) é compartilhado com a máquina de estratégias. Uma leitura lateral inválida, ausente ou vencida recebe `DISTANCE_SENSOR_NO_TARGET`: ela não aciona giro sozinha, mas a outra lateral, caso válida, ainda pode determinar a rotação. O sensor frontal não é consultado por essa função; em uma integração completa, o ataque, que tem prioridade superior, deve decidir se assume o ciclo primeiro.

A implementação **não introduz confirmação por duas amostras, cronômetro de giro ou bloqueio após timeout**. O comando é recalculado a cada chamada a partir das últimas distâncias. Se o alvo lateral desaparecer, o reposicionamento deixa de assumir e a estratégia seguinte pode atuar; isoladamente, com os outros comportamentos provisórios dessa branch, o sistema volta a `ST_PARADO`.

### 11.2 Testes e comportamento esperado

**Código-fonte:** `embarcado/test_app/main/test_strategy.c` (`feature/reposicionamento`).

```c
static void test_equal_side_distances_turn_right(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    s_distance.distance_mm[0] = 300;
    s_distance.distance_mm[2] = 300;

    strategy_cmd_t cmd = strategy_step(&s, &in);

    TEST_ASSERT_EQUAL_INT(50, cmd.left);
    TEST_ASSERT_EQUAL_INT(-50, cmd.right);
    TEST_ASSERT_EQUAL_INT(ST_REPOSICIONA, s.state);
}
```

O caso reproduz o desempate entre as laterais, verificando explicitamente o comando e o estado escolhido. O conjunto de **13 testes de estratégia** cobre giro para cada lado, escolha do alvo mais próximo, empate, distância imediatamente abaixo de 500 mm, limite exato, leituras inválidas ou antigas, validade com 200 ms, desaparecimento do adversário e ausência de pacote de distância.

A página `docs/testes/reposicionamento.md` registra execução em QEMU com ESP-IDF 6.0, totalizando **21 testes, 0 falhas e 0 ignorados** (13 de estratégia e 8 de motor), além de compilação do firmware principal. Esses são resultados **documentados pelo próprio projeto**; não equivalem a validação do movimento real no robô.

## 12. Estratégia de busca e movimentação em polígono

**Arquivos principais:** `embarcado/components/application/strategy.c` e `embarcado/components/application/include/strategy.h` (`feat/busca`).

A busca é o comportamento final da tabela de prioridades. A implementação executa uma fase inicial de varredura girando no lugar e, após um intervalo, alterna avanço e rotação para deslocar o robô pela arena em uma trajetória poligonal aproximada.

### 12.1 Parâmetros da varredura e da trajetória

**Código-fonte:** `embarcado/components/application/strategy.c` (`feat/busca`).

```c
#define SEARCH_SPEED       40
#define SEARCH_TIMEOUT_MS  2000
#define POLY_SPEED         50
#define POLY_FORWARD_MS    400
#define POLY_TURN_MS       250
```

A fase inicial usa velocidades `(40,-40)` por **2.000 ms**, formando um giro de varredura. Em seguida, os passos poligonais alternam **400 ms de avanço** com velocidades `(50,50)` e **250 ms de rotação** com `(50,-50)`. A forma geométrica resultante depende das condições físicas; o código não calcula vértices cartesianos, posição absoluta, odometria ou trajetória fechada.

**Código-fonte:** `embarcado/components/application/include/strategy.h` (`feat/busca`).

```c
struct {
    uint32_t started_ms;
    uint32_t phase_until_ms;
    bool poly_forward;
} busca;
```

Esse estado mantém o início da busca, o momento de conclusão do passo atual e um sinalizador que diferencia avanço (`true`) de giro (`false`). Essas variáveis são necessárias porque a task de controle chama a estratégia repetidamente; sem armazenamento entre ciclos, o algoritmo reiniciaria o temporizador a cada nova leitura.

### 12.2 Implementação da alternância de fases

**Código-fonte:** `embarcado/components/application/strategy.c` (`feat/busca`).

```c
static bool busca(strategy_t *s, const strategy_input_t *in, strategy_cmd_t *out)
{
    if (s->state != ST_BUSCA) {
        s->busca.started_ms = in->now_ms;
        s->busca.poly_forward = false;
        s->busca.phase_until_ms = 0;
    }

    if (in->now_ms - s->busca.started_ms < SEARCH_TIMEOUT_MS) {
        out->left  =  SEARCH_SPEED;
        out->right = -SEARCH_SPEED;
    } else {
        if (in->now_ms >= s->busca.phase_until_ms) {
            s->busca.poly_forward = !s->busca.poly_forward;
            s->busca.phase_until_ms = in->now_ms +
                (s->busca.poly_forward ? POLY_FORWARD_MS : POLY_TURN_MS);
        }

        if (s->busca.poly_forward) {
            out->left  = POLY_SPEED;
            out->right = POLY_SPEED;
        } else {
            out->left  =  POLY_SPEED;
            out->right = -POLY_SPEED;
        }
    }

    return true;
}
```

Ao entrar em `ST_BUSCA` pela primeira vez, o código reinicializa os marcadores temporais. Durante os 2 segundos iniciais, gira no lugar. Depois, alterna avanço e giro quando o relógio ultrapassa o limite da etapa corrente. O retorno é sempre `true`: dentro dessa branch, quando nenhuma ação prioritária assume, a busca passa a ser o comportamento padrão da luta, em vez de retornar ao estado parado. Quando o sistema entra em outra estratégia e mais tarde volta à busca, `s->state != ST_BUSCA` reinicia a sequência.

O código não testa explicitamente `valid[]` ou `on_boundary[]` dentro de `busca()` e não usa uma leitura de distância para calcular a direção do giro; ele depende de os comportamentos mais prioritários interceptarem as situações correspondentes. Como fuga, ataque e reposicionamento são callbacks provisórios nessa branch, esse controle de segurança ainda depende de integração.

**Observação temporal:** a fase de busca utiliza tanto a diferença sem sinal para o limite de 2 s quanto uma comparação absoluta (`now_ms >= phase_until_ms`) na transição dos passos poligonais; esta última precisa de revisão para um eventual transbordamento do relógio de 32 bits. A branch contém apenas o teste básico de estratégia, e não uma suíte dedicada de testes da trajetória de busca.

## 13. Mocks e testes automatizados

### 13.1 Interfaces simuladas

Os mocks reutilizam os contratos `motor_t`, `distance_sensor_t` e `boundary_sensor_t`, permitindo testar as decisões sem GPIO, I2C, PWM ou motores físicos. Cada mock armazena configurações de leitura e falhas injetáveis para reproduzir cenários controlados.

**Código-fonte:** `embarcado/components/mocks/mock_motor.c` (`dev`).

```c
static esp_err_t mock_motor_set_speed(void *ctx, int left, int right)
{
    mock_motor_t *mock = ctx;

    mock->set_speed_calls++;
    if (!motor_speed_in_range(left) || !motor_speed_in_range(right)) {
        return ESP_ERR_INVALID_ARG;
    }
    if (mock->error != ESP_OK) {
        return mock->error;
    }

    mock->left = left;
    mock->right = right;
    mock->stopped = (left == 0 && right == 0);
    ESP_LOGD(TAG, "set_speed(esq=%d, dir=%d)", left, right);
    return ESP_OK;
}
```

A implementação incrementa `set_speed_calls`, recusa velocidades fora da faixa e pode retornar um erro previamente configurado. Apenas chamadas bem-sucedidas alteram o estado guardado. O mock de distância armazena a leitura e o contador de chamadas; o de borda mantém o estado booleano de detecção, ambos também com possibilidade de erro controlado.

### 13.2 Organização da suíte Unity

**Código-fonte:** `embarcado/test_app/main/test_main.c` (`dev`).

```c
void app_main(void)
{
    UNITY_BEGIN();
    run_strategy_tests();
    run_motor_tests();
    UNITY_END();
}
```

`embarcado/test_app` é um projeto de testes ESP-IDF separado do firmware principal. A entrada chama os testes da máquina de estratégias e dos motores. O conjunto básico do motor contém **oito testes**, cobrindo comandos aceitos, parada, argumentos inválidos, precedência de erros, criação de interfaces e validações do driver BTS7960. A estrutura de estratégia da `dev` começa com um teste do estado parado; cada comportamento acrescentou testes próprios quando necessário.

| Módulo desenvolvido | Cobertura presente no código | Quantidade de testes de estratégia na branch |
|---|---|---:|
| Base da máquina de estratégias (`dev`) | Sem ação aplicável, saída neutra e estado parado | 1 |
| Ataque (`feat/ataque`) | Empurrão, aproximação, limiares e leituras inválidas/ausentes/antigas | 8 |
| Reposicionamento (`feature/reposicionamento`) | Seleção de lado, empate, limiares, validade e desaparecimento | 13 |
| Fuga (`feature/fuga`) | Fuga leve e desesperada, persistência, sensor lateral, prioridades e leituras inválidas | 19 |
| Busca (`feat/busca`) | Mantém somente o teste básico; não verifica temporização do polígono | 1 |

Essas quantidades representam **suítes alternativas**, não uma única bateria que executa todas as estratégias juntas. Na integração final, os testes deverão ser conciliados em `test_strategy.c` e executados novamente para verificar a interação entre os quatro callbacks.

### 13.3 Exemplos de testes de comportamento

**Código-fonte:** `embarcado/test_app/main/test_strategy.c` (`feature/fuga`).

```c
static void test_fuga_desesperada_frente_re_total(void)
{
    check_fuga_desesperada(BORDA_FRENTE, -VEL_MAX, -VEL_MAX);
}

static void test_fuga_distancia_no_limiar_e_leve(void)
{
    strategy_t s;
    strategy_init(&s);

    assert_fuga(-GIRO, GIRO, step(&s, T0, BORDA_FRENTE, FUGA_INIMIGO_PERTO_MM), &s);
}
```

O primeiro teste verifica que a fuga desesperada diante de borda frontal produz ré máxima e persiste pelo intervalo previsto. O segundo registra a regra estrita de proximidade: um objeto exatamente a 150 mm **não** exige fuga desesperada, e o giro de fuga leve deve prevalecer. Os demais testes verificam que um giro leve não é reiniciado ao detectar repetidamente a mesma borda e que a fuga desesperada pode interromper uma manobra leve já iniciada.

**Código-fonte:** `embarcado/test_app/main/test_strategy.c` (`feat/ataque`).

```c
static void test_attack_ignores_stale_reading(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    s_distance.distance_mm[DIST_FRONT] = 100;
    s_distance.timestamp_ms = 1000 - 201;

    strategy_step(&s, &in);

    TEST_ASSERT_NOT_EQUAL_INT(ST_ATAQUE, s.state);
}
```

Esse caso simula adversário próximo no sensor frontal com timestamp de 201 ms, acima do máximo permitido. A condição de ataque não pode ser ativada com esse pacote. Como um comportamento de menor prioridade pode futuramente assumir o ciclo, o teste verifica apenas que o estado não é `ST_ATAQUE`.

### 13.4 Ensaios e resultados registrados

A documentação `docs/software/testes/testes-comportamento-ataque.md` descreve execução com Unity no QEMU do ESP32, usando ESP-IDF 6.0.0, com **8 testes e 0 falhas** na sessão apresentada. A documentação `docs/testes/reposicionamento.md` descreve execução com **21 testes e 0 falhas**, incluindo 13 de estratégia e 8 de motor, e build do firmware principal. O arquivo de testes da fuga contém os cenários automatizados, mas não se deve atribuir a eles resultado de QEMU sem registro correspondente. O teste de busca ainda precisa de cenários para duração de fases, reinício após interrupção e resposta à detecção de borda.

## 14. Configuração de compilação e documentação

### 14.1 Construção do firmware por componentes

**Código-fonte:** `embarcado/CMakeLists.txt` (`dev`).

```cmake
set(EXTRA_COMPONENT_DIRS components/infrastructure components/drivers)

# "Trim" the build. Include the minimal set of components, main, and anything it depends on.
idf_build_set_property(MINIMAL_BUILD ON)
```

A estrutura ESP-IDF declara componentes separadamente por CMake, utilizando `MINIMAL_BUILD` para incluir somente o necessário. As dependências declaradas em `embarcado/components/application/CMakeLists.txt` relacionam a aplicação a `interfaces`, `events`, `board`, `logging`, `esp_timer` e drivers físicos. O wrapper de distância mantém a dependência da biblioteca `grrtzm/vl53l1x_library` declarada em `idf_component.yml`. Os parâmetros da placa e da aplicação são organizados entre `board.h`, `Kconfig.projbuild` e `sdkconfig.defaults`; nem toda configuração disponível no Kconfig já é consumida pela task de controle.

**Código-fonte:** `embarcado/components/application/CMakeLists.txt` (`dev`).

```cmake
idf_component_register(SRCS "application.c" "boundary_task.c" "distance_task.c" "control_task.c" "strategy.c"
                       INCLUDE_DIRS "include"
                       REQUIRES interfaces events
                       PRIV_REQUIRES board logging esp_timer tcrt5000 bts7960 vl53l1x)
```

As quatro estratégias são desenvolvidas como adaptações do módulo `strategy.c`, e não como tarefas FreeRTOS independentes. Sua integração requer conciliar os trechos de código dessa unidade e os campos de `strategy_t`, não apenas unir diretórios.

### 14.2 Documentação técnica, ensaios e publicação

O repositório inclui páginas MkDocs de arquitetura, diagramas de decisão e estados, sensoriamento, eletrônica, benchmark C × Rust, planejamento e relatórios. O arquivo `mkdocs.yml` organiza a navegação, enquanto `.gitlab-ci.yml` executa o build da documentação com `mkdocs build --strict --site-dir public` e disponibiliza o diretório `public/` na configuração de Pages. Esse pipeline documenta o sistema, mas **não** é equivalente ao build de produção do firmware.

O registro experimental de ponte H em `docs/eletroenergia/testes/` contém três programas independentes do driver da aplicação: `01_acionamento_basico_bts7960.c`, `02_captura_transitorio_ris.c` e `03_detector_pico_ris_otimizado.c`. Eles contemplam acionamento PWM e avaliação do transiente de corrente por `R_IS`. Não entram na compilação de `embarcado/components/drivers/bts7960/` e não devem ser confundidos com seu driver orientado a interfaces.

**Código-fonte experimental:** `docs/eletroenergia/testes/src/01_acionamento_basico_bts7960.c` (`docs/componentes`).

```c
#define RPWM_GPIO 25
#define LPWM_GPIO 26
#define R_EN_GPIO 27
#define L_EN_GPIO 14

#define PWM_FREQ_HZ 20000
#define PWM_RESOLUTION LEDC_TIMER_10_BIT
```

A configuração representa o acionamento do lado experimental com PWM a 20 kHz e resolução de 10 bits. A documentação de ensaios do sensor de distância, em `docs/eletroenergia/testes/testes-sensor-distancia.md`, registra avaliações presenciais nos modos curto, médio e longo: alcance observado próximo de **1,25 m** no modo curto, **1,8 m** no médio e **acima de 2,2 m** no longo, além de dificuldades abaixo de 4 cm. São observações registradas pela equipe nessa página, e não garantias de repetibilidade para outro conjunto de dispositivos.

Há ainda documentação de componentes e posicionamento físico em `docs/pc2/posicionamento-sensores.md`. Essa proposta de montagem descreve **cinco VL53L1X** (três frontais e dois laterais), necessidade de aberturas ópticas na tampa e limitações orçamentárias. **Isso não representa a configuração atual do firmware**, que instancia três sensores de distância. A diferença é uma questão de evolução de projeto entre planejamento mecânico e software e precisa ser harmonizada se a configuração de cinco sensores for adotada.

A página `docs/pc2/relatorio-codigo-desenvolvido.md` integra a seção de software da documentação da PC2. A documentação de ataque está em `docs/software/testes/testes-comportamento-ataque.md` na branch correspondente, e a do reposicionamento em `docs/testes/reposicionamento.md`. As mudanças documentais relativas à descida da rampa descrevem intenção de recuo, mas ainda não significam existência desse acionamento no `control_task.c`.

### 14.3 Coerência entre documentação e implementação

O `embarcado/README.md` da `dev` ainda se refere à distância simulada, embora `application.c` inicialize VL53L1X concretos. A documentação de posicionamento prevê cinco sensores, enquanto `EVENTS_DISTANCE_SENSOR_COUNT` define três. Essas divergências devem ser tratadas como diferenças entre os artefatos técnicos e não usadas para atribuir ao firmware recursos de hardware que ele ainda não instancia.

## 15. Encadeamento do funcionamento do software

```text
app_main()
  ├── application_init()
  │    ├── logging_init(), events_init(), board_init()
  │    ├── BTS7960 -> interface motor_t
  │    ├── VL53L1X esquerdo, frontal, direito -> distance_sensor_t[3]
  │    └── TCRT5000 frente, trás, esquerda, direita -> boundary_sensor_t[4]
  └── application_start()
       ├── boundary_task() -> leitura digital e fila de borda
       ├── distance_task() -> leitura ToF e fila de distância
       └── control_task()
            ├── motor_stop(); aguarda sinal de largada
            ├── espera inicial de 5 segundos
            ├── recebe uma nova leitura de borda (timeout de 50 ms)
            ├── consulta última leitura de distância
            ├── strategy_step() -> avalia comportamentos por prioridade
            │    ├── fuga da borda
            │    ├── ataque frontal
            │    ├── reposicionamento lateral
            │    └── busca por varredura/polígono
            └── motor_set_speed(left, right) -> BTS7960 -> PWM
```

O esquema mostra a arquitetura pretendida para a integração dos comportamentos. O encadeamento de inicialização, tarefas, interfaces e comandos está implementado na `dev`. As quatro estratégias estão presentes em branches de desenvolvimento distintas; **o diagrama de prioridades não comprova que todas elas já estejam ativas em uma mesma compilação**. Enquanto os callbacks da `dev` permanecerem provisórios, a saída normal da máquina de estratégias após a largada será `(0,0)`.

## 16. Limitações técnicas e atividades pendentes

| Área | Situação do código | Implicação para o sistema |
|---|---|---|
| Integração dos comportamentos | Fuga, ataque, reposicionamento e busca modificam `strategy.c` em branches distintas | É necessário unificar implementações, resolver conflitos e validar a prioridade conjunta. |
| Estado persistente de estratégias | `feature/fuga` usa `s->fuga`; `feat/busca` usa `s->busca` | `strategy_t` precisa conter simultaneamente os campos necessários após a integração. |
| Segurança de borda | `boundary_hit()` ignora leituras inválidas | Falta política sistêmica explícita para tratar falhas de leitura de borda, além das reações baseadas em detecção válida. |
| Busca | Retorna `true` mesmo sem avaliação própria de bordas ou distâncias | Depende de fuga, ataque e reposicionamento de maior prioridade para evitar comportamento inadequado. |
| Busca e temporização | Etapa poligonal usa comparação absoluta com `phase_until_ms` | Precisa de testes de borda temporal e tratamento do rollover. |
| Reposicionamento | Giro direto a 50%, recalculado por leitura | Precisa de validação dos sentidos de giro e de eventual limitação temporal no conjunto integrado. |
| Fuga | Ângulos aproximados por duração de PWM | Exige calibração física e teste de recuperação de borda em diferentes condições. |
| Ataque | Regras de limiar frontal de 600 mm e 150 mm | Exige calibração na arena e verificação de detecções falsas. |
| Modelo de sensores | Firmware com 3 ToF e documento mecânico propondo 5 | Revisar o contrato de eventos e a interface física caso a configuração planejada seja incorporada. |
| Configuração de borda | Ataque mantém hipótese antiga de 5 posições | Ajustar vetores auxiliares à contagem real de 4 antes do merge. |
| Largada | Espera bit `EVENTS_FIGHT_BIT_START_TRIGGER`, botão físico como `TODO` | Não há publicação de largada por botão implementada nesse fluxo. |
| LEDs e rampa | `TODO` em controle/aplicação | Recursos documentados ainda não estão automatizados pelo firmware principal. |
| Erros de motor | `motor_set_speed()` pode falhar; controle apenas conta e registra erros | Falta rotina de recuperação ou transição segura para erro operacional. |
| I2C e multiplexador | Mutex criado na infraestrutura, sem uso explícito observado no wrapper VL53L1X | Revisar exclusão mútua se houver mais de uma origem de acesso simultâneo. |
| Filtro de distância | Média de várias leituras somadas em `uint16_t` | Pode transbordar para determinados valores, requer revisão de tipo acumulador. |
| Taxa de aquisição | Várias leituras ToF serializadas e atraso mínimo ao final do lote | O período efetivo precisa ser medido; o atraso de 10 ms não significa 100 Hz. |
| Testes | Suítes de cada estratégia estão separadas | Executar conjunto integrado e validar comportamento real no robô, além das evidências registradas em QEMU. |

## 17. Síntese do desenvolvimento por subsistema

| Subsistema | Funcionalidades desenvolvidas | Localização principal |
|---|---|---|
| Base ESP-IDF | Inicialização, CMake modular, configuração e pontos de entrada | `embarcado/`, `embarcado/main/` |
| Contratos de hardware | API de motores, distância e borda com contexto e callbacks | `embarcado/components/interfaces/include/` |
| Board | GPIO, I2C, multiplexação TCA9548A, configuração de canais | `embarcado/components/board/` |
| Borda | Driver TCRT5000 e task de leitura periódica | `drivers/tcrt5000/`, `application/boundary_task.c` |
| Distância | Três VL53L1X, modos de medição, leitura em lote e publicação | `drivers/vl53l1x/`, `application/distance_task.c` |
| Motores | BTS7960, PWM LEDC, validação de limites, parada | `drivers/bts7960/` |
| Controle e comunicação | Filas, eventos de largada, mutex, logs e tasks FreeRTOS | `infrastructure/`, `application/` |
| Máquina de estados | Comandos `(left,right)`, estados e ordem de prioridade | `application/strategy.c`, `include/strategy.h` |
| Fuga | Fuga leve/desesperada, manobras por borda, temporizadores | `feature/fuga` |
| Ataque | Aproximação frontal a 70% e empurrão a 100% | `feat/ataque` |
| Reposicionamento | Seleção do sensor lateral mais próximo, giro a 50% | `feature/reposicionamento` |
| Busca | Varredura inicial e alternância de avanço/giro em polígono | `feat/busca` |
| Testabilidade | Mocks e testes Unity para motor e estratégias | `embarcado/components/mocks/`, `embarcado/test_app/` |
| Documentação | MkDocs/Pages, relatórios, esquemas, registros de ensaios e testes | `docs/`, `mkdocs.yml`, `.gitlab-ci.yml` |

As interfaces, tarefas e drivers fornecem a base do firmware embarcado. O desenvolvimento das estratégias amplia as capacidades de decisão do robô, mas a execução coordenada de fuga, ataque, reposicionamento e busca depende de sua consolidação na máquina de estados, da validação de segurança e da calibração em condições reais de arena.

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 1.1 | 18/10/2026 | Elaboração e ajustes iniciais | [Davi Pierre](https://gitlab.com/DaviPierre) | [Rodrigo Orlandi](https://gitlab.com/OrlandiRodrigo)  |
| 1.2 | 18/10/2026 | Atualização do documento com os estados e suas localizações dentro do projeto | [Davi Pierre](https://gitlab.com/DaviPierre) | [Rodrigo Orlandi](https://gitlab.com/OrlandiRodrigo)  |

