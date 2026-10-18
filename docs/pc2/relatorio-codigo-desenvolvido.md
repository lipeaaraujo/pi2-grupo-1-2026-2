# Relatório técnico de desenvolvimento do software — `dev` e branches relacionadas

**Projeto:** PI2 2026.2 — Grupo 01, firmware do robô de sumô *Bumblebee*  
**Escopo:** firmware em `embarcado/`, interfaces e drivers, integração de componentes, estratégias, testes e documentação/integração que acompanha as branches.  
**Natureza do documento:** análise do conteúdo versionado, **não** é um laudo de testes de hardware nem comprovação de que o código foi executado no ESP32.

## 1. Resumo executivo

O desenvolvimento do software evoluiu de um projeto ESP-IDF inicial para uma arquitetura modular em C, orientada a interfaces e organizada em **aplicação**, **configuração da placa**, **drivers**, **infraestrutura FreeRTOS**, **mocks** e **testes**. Na `origin/dev` analisada já existem três tarefas de aquisição/controle, contratos de motores e sensores, drivers concretos para **BTS7960**, **TCRT5000** e **VL53L1X**, comunicação por filas/event groups/mutex, inicialização centralizada e o escalonador de estratégias. A estratégia geral, entretanto, ainda apresenta `TODO` para **fuga, ataque, reposicionamento e busca** na própria `origin/dev`.

Fora dessa linha consolidada há duas implementações relevantes: `feat/ataque` implementa o avanço contra o alvo frontal e testes de ataque; `feature/reposicionamento` implementa o giro orientado por detecção lateral com estado persistente, validações e limite de tempo. **Nenhuma dessas duas funcionalidades aparece implementada na `origin/dev`.**

O firmware permanece com etapas em aberto, notadamente botão de largada, LEDs, descida da rampa, estratégias de fuga/busca, tratamento efetivo de falhas operacionais dos motores e validação de pinagem/detalhes físicos assinalados no código.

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

A proposta de desacoplamento aparece nas interfaces por **callbacks e contexto**: a lógica recebe estruturas genéricas, não acessa diretamente os periféricos. Os drivers convertem hardware real para esses contratos, e os mocks oferecem implementações com comportamento controlável. A camada `board` concentra os pinos, barramentos e o multiplexador; a camada `application` centraliza a injeção de dependências, a criação das tarefas e o ciclo de decisão. Essa divisão coincide com os comentários dos cabeçalhos e com o `embarcado/README.md` versionado.

### 2.1 Inicialização do programa

**Trecho real:** `embarcado/main/main.c` — revisão `c1ccfa67`.

```c
void app_main(void)
{
    ESP_ERROR_CHECK(application_init());
    ESP_ERROR_CHECK(application_start());
}
```

`app_main()` não manipula sensores, motores ou GPIOs diretamente: chama `application_init()` e depois `application_start()`. O uso de `ESP_ERROR_CHECK` faz a falha de inicialização interromper o fluxo em vez de iniciar uma aplicação parcialmente configurada. O restante da inicialização fica sob responsabilidade de `application.c`.

## 3. Interfaces de hardware e contratos

As interfaces descritas a seguir foram centralizadas em `embarcado/components/interfaces/include/`, e estão presentes na `origin/dev`.

### 3.1 Interface de motores (`motor.h`)

**Trecho real:** `embarcado/components/interfaces/include/motor.h` — revisão `c1ccfa67`.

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

**Trecho real:** `embarcado/components/interfaces/include/distance_sensor.h` — revisão `c1ccfa67`.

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

**Trecho real:** `embarcado/components/interfaces/include/boundary_sensor.h` — revisão `c1ccfa67`.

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

**Trecho real:** `embarcado/components/board/include/board.h` — revisão `c1ccfa67`.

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

Os comentários indicam quais pinos foram validados e quais ainda são provisórios; essa distinção não deve ser apagada na documentação.

**Trecho real:** `embarcado/components/board/board.c` — revisão `c1ccfa67`.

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

**Trecho real:** `embarcado/components/drivers/tcrt5000/tcrt5000.c` — revisão `c1ccfa67`.

```c
static esp_err_t tcrt5000_is_on_boundary(void *ctx, bool *on_boundary)
{
    tcrt5000_t *dev = ctx;

    *on_boundary = gpio_get_level(dev->gpio) == dev->white_level;
    return ESP_OK;
}
```

`tcrt5000_init()` configura o pino de entrada, desabilita pull-up/pull-down internos, valida `white_level` em `{0,1}` e armazena os parâmetros. `tcrt5000_create()` devolve um `boundary_sensor_t` com o callback acima e ponteiro para a instância. O projeto configura `BOARD_BORDA_WHITE_LEVEL` como `0` e cria quatro instâncias. Não existe acesso direto ao GPIO a partir da estratégia.

### 5.2 Driver de motores BTS7960 (`feature/driver_ponte_h`, integrado)

O componente `bts7960` implementa `motor_t` para as duas pontes H; configura **LEDC a 20 kHz, resolução de 10 bits**, canais RPWM/LPWM e sinais de enable. A transformação de percentual de velocidade em ciclo de trabalho de PWM é feita por `abs(speed) * DUTY_MAX / MOTOR_SPEED_MAX`.

**Trecho real:** `embarcado/components/drivers/bts7960/bts7960.c` — revisão `c1ccfa67`.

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

**Trecho real:** `embarcado/components/drivers/vl53l1x/include/sensor_distancia.h` — revisão `c1ccfa67`.

```c
#define SENSOR_DISTANCIA_ESQUERDO 0
#define SENSOR_DISTANCIA_FRONTAL 1
#define SENSOR_DISTANCIA_DIREITO 2
```

**Trecho real:** `embarcado/components/drivers/vl53l1x/sensor_distancia.c` — revisão `c1ccfa67`.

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

A seleção do modo de medição ajusta tempo de macro e intervalo entre medições: **curto** (16 e 20 ms), **médio** (130 e 33 ms) e **longo** (220 e 140 ms), conforme parâmetros passados às funções do driver externo. O cabeçalho descreve alcances nominais aproximados de 1,3 m, 2,9 m e 4 m; são declarações do código/documentação, não medições reproduzidas nesta análise.

**Trecho real:** `embarcado/components/drivers/vl53l1x/sensor_distancia.c` — revisão `c1ccfa67`.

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

**Trecho real:** `embarcado/components/drivers/vl53l1x/sensor_distancia.c` — revisão `c1ccfa67`.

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

**Trecho real:** `embarcado/components/infrastructure/events/include/events.h` — revisão `c1ccfa67`.

```c
#define EVENTS_DISTANCE_SENSOR_COUNT 3
#define EVENTS_BOUNDARY_SENSOR_COUNT 4

/* Estados da Luta (EventGroup) */
```

**Trecho real:** `embarcado/components/infrastructure/events/events.c` — revisão `c1ccfa67`.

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

**Trecho real:** `embarcado/components/infrastructure/logging/logging.c` — revisão `c1ccfa67`.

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

**Trecho real:** `embarcado/components/application/application.c` — revisão `c1ccfa67`.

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

**Trecho real:** `embarcado/components/application/application.c` — revisão `c1ccfa67`.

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

**Trecho real:** `embarcado/components/application/boundary_task.c` — revisão `c1ccfa67`.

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

**Trecho real:** `embarcado/components/application/distance_task.c` — revisão `c1ccfa67`.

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

**Trecho real:** `embarcado/components/application/control_task.c` — revisão `c1ccfa67`.

```c
#define START_DELAY_MS 5000
#define CONTROL_WATCHDOG_MS 50
```

**Trecho real:** `embarcado/components/application/control_task.c` — revisão `c1ccfa67`.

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

## 8. Máquina de estratégias na `origin/dev`

### 8.1 Tipos de estado, entrada e saída

**Trecho real:** `embarcado/components/application/include/strategy.h` — revisão `c1ccfa67`.

```c
typedef enum {
    ST_PARADO,
    ST_FUGA,
    ST_ATAQUE,
    ST_REPOSICIONA,
    ST_BUSCA
} strategy_state_t;

/* Velocidade de cada motor, -100..100 (ver motor.h). */
typedef struct {
    int left, right;
} strategy_cmd_t;

typedef struct {
    const events_boundary_data_t *boundary;
    const events_distance_data_t *distance; /* NULL = ainda não há leitura */
    uint32_t now_ms;
} strategy_input_t;

typedef struct {
    strategy_state_t state; /* comportamento que venceu no último passo */
    /* Os tickets 07–10 adicionam aqui o estado de cada comportamento (timers etc.). */
} strategy_t;

void strategy_init(strategy_t *s);
strategy_cmd_t strategy_step(strategy_t *s, const strategy_input_t *in);
```

Os estados possíveis são `ST_PARADO`, `ST_FUGA`, `ST_ATAQUE`, `ST_REPOSICIONA`, `ST_BUSCA`. A entrada reúne ponteiros para os dois snapshots de sensores e o tempo atual; a saída é o par de velocidades inteiras. A estrutura `strategy_t` conserva o estado vencedor do último ciclo. **Na `origin/dev` analisada, ela não possui ainda o estado persistente de reposicionamento**: esse campo é adicionado apenas na branch correspondente.

### 8.2 Regras de prioridade e validação de distância

**Trecho real:** `embarcado/components/application/strategy.c` — revisão `c1ccfa67`.

```c
/* Distância do sensor idx, ou DISTANCE_SENSOR_NO_TARGET se: sem leitura, inválida ou velha. */
static uint16_t distance_mm(const strategy_input_t *in, int idx)
{
    const events_distance_data_t *d = in->distance;
    if (d == NULL || !d->valid[idx] || in->now_ms - d->timestamp_ms > DISTANCE_MAX_AGE_MS) {
        return DISTANCE_SENSOR_NO_TARGET;
    }
    return d->distance_mm[idx];
}
```

**Trecho real:** `embarcado/components/application/strategy.c` — revisão `c1ccfa67`.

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

`distance_mm()` converte leitura inexistente (`NULL`), inválida ou com mais de **200 ms** em `DISTANCE_SENSOR_NO_TARGET`. A tabela `BEHAVIORS` avalia comportamentos em ordem: **fuga → ataque → reposicionamento → busca**. O primeiro callback que retorna `true` escolhe o estado e os comandos do ciclo; se nenhum se aplica, a saída inicial `(0,0)` prevalece e o estado vira `ST_PARADO`.

**Situação na `origin/dev`:** os quatro callbacks `fuga()`, `ataque()`, `reposiciona()` e `busca()` ainda retornam `false` e são indicados como tickets 07–10. Existem funções auxiliares de borda e índices de sensores, mas isso não significa que a fuga e a busca já estejam implementadas. Do jeito que essa revisão está, a estratégia não produz movimento de combate.

## 9. Branch `feat/ataque`: comportamento de ataque **não integrado**

A branch `origin/feat/ataque` (`6eb32a1`, 15/10/2026) altera `strategy.c` e acrescenta cenários em `test_strategy.c`. Sua lógica usa **apenas o sensor frontal**; leituras ausentes/antigas/inválidas são filtradas pelo helper `distance_mm()`.

**Trecho real:** `embarcado/components/application/strategy.c` — revisão `6eb32a10`.

```c
/* ATAQUE — valores iniciais, calibrar na arena */
#define ATTACK_RANGE_MM 600 /* abaixo disso, o que está na frente é tratado como oponente */
#define PUSH_RANGE_MM   150 /* abaixo disso, empurra com tudo */
#define ATTACK_SPEED    70
```

**Trecho real:** `embarcado/components/application/strategy.c` — revisão `6eb32a10`.

```c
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

Se o objeto frontal estiver a **600 mm ou mais**, o comportamento retorna `false`; abaixo de **600 mm**, seleciona `ST_ATAQUE`. O operador usado no código é `front < PUSH_RANGE_MM`: a potência máxima ocorre apenas para distâncias **estritamente menores que 150 mm**. De **150 a 599 mm**, ambos os motores recebem `70`; abaixo de 150 mm, recebem `MOTOR_SPEED_MAX` (`100`). Ambos avançam na mesma direção. Os valores são descritos no código como parâmetros iniciais sujeitos a calibração.

Essa branch pressupõe vetores de borda com **cinco** entradas (`BOUNDARY_IS_FRONT` e `BOUNDARY_SIDE` têm cinco inicializadores), diferentemente dos **quatro** sensores declarados em `origin/dev`. A estratégia de ataque em si não consulta esses vetores, mas essa divergência revela uma hipótese de configuração antiga que exige revisão durante um merge futuro.

**Trecho real:** `embarcado/test_app/main/test_strategy.c` — revisão `6eb32a10`.

```c
static void test_attack_pushes_when_opponent_is_close(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    s_distance.distance_mm[DIST_FRONT] = 100;

    strategy_cmd_t cmd = strategy_step(&s, &in);

    TEST_ASSERT_EQUAL_INT(MOTOR_SPEED_MAX, cmd.left);
    TEST_ASSERT_EQUAL_INT(MOTOR_SPEED_MAX, cmd.right);
    TEST_ASSERT_EQUAL_INT(ST_ATAQUE, s.state);
}

static void test_attack_advances_when_opponent_is_in_range(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    s_distance.distance_mm[DIST_FRONT] = 400;

    strategy_cmd_t cmd = strategy_step(&s, &in);

    TEST_ASSERT_EQUAL_INT(ATTACK_SPEED, cmd.left);
    TEST_ASSERT_EQUAL_INT(ATTACK_SPEED, cmd.right);
    TEST_ASSERT_EQUAL_INT(ST_ATAQUE, s.state);
}
```

Os dois casos adicionais verificam o ataque a **100 mm** (ambos os motores a 100 e estado `ST_ATAQUE`) e a **400 mm** (ambos a 70). A rotina `run_strategy_tests()` também mantém o caso básico do robô parado. Os testes estão **escritos na branch**, mas a inspeção dos arquivos não comprova que tenham sido executados com sucesso no hardware ou no QEMU.

## 10. Branch `feature/reposicionamento`: manobra lateral **não integrada**

A ponta local `a4076e3` (18/10/2026) incorpora a implementação de reposicionamento aos cinco arquivos da aplicação: cria `reposicionamento.c` e seu header, ajusta o contrato `strategy_t`, conecta a chamada pelo adaptador e registra a unidade de compilação em CMake. O branch inclui merges com `main` e `dev`, mas **não altera a ponta `origin/dev`** do bundle.

### 10.1 Constantes e memória entre iterações

**Trecho real:** `embarcado/components/application/include/reposicionamento.h` — revisão `a4076e34`.

```c
#define REPOSICIONAMENTO_PERTO_MM 300
/* Distância além da qual o reposicionamento pode ser liberado, em mm. */
#define REPOSICIONAMENTO_LIBERAR_MM 400
/* Tempo máximo permitido para girar continuamente, em ms. */
#define REPOSICIONAMENTO_MAXIMO_MS 600
/* Idade máxima aceita para leituras de sensores, em ms. */
#define REPOSICIONAMENTO_IDADE_MS 200
/* Potência do giro: 35 corresponde a 35% do intervalo do driver (-100..100). */
#define REPOSICIONAMENTO_POTENCIA 35
```

**Trecho real:** `embarcado/components/application/include/reposicionamento.h` — revisão `a4076e34`.

```c
typedef struct {
    int lado; /* -1: girar para a esquerda; +1: para a direita; 0: sem giro. */
    int candidato; /* Lado detectado aguardando a segunda amostra de confirmação. */
    unsigned confirmacoes; /* Quantas amostras diferentes confirmam o candidato. */
    bool possui_amostra; /* Indica se já existe um horário de amostra registrado. */
    bool bloqueado; /* Impede repetir um giro até a condição de liberação ocorrer. */
    uint32_t ultima_amostra_ms; /* Horário da última leitura de distância processada. */
    uint32_t inicio_ms; /* Horário de início do giro atual, usado pelo limite de tempo. */
} reposicionamento_t;
```

A detecção lateral considera proximidade em até **300 mm**, enquanto a condição de liberação exige lados acima de **400 mm**. O giro dura no máximo **600 ms**, aceita snapshots de até **200 ms** e comanda potência de **35%**. A diferença entre 300 e 400 mm evita que a lógica de liberação seja idêntica ao gatilho de proximidade. `reposicionamento_t` guarda lado atual, candidato, quantidade de confirmações, timestamp da última amostra, instante de início do giro e bloqueio após timeout.

### 10.2 Validação antes do movimento

**Trecho real:** `embarcado/components/application/reposicionamento.c` — revisão `a4076e34`.

```c
    bool seguro = borda && distancia;
    if (seguro) {
        // Descarta leituras antigas usando subtração sem sinal, segura no rollover. 
        seguro = agora_ms - borda->timestamp_ms <= REPOSICIONAMENTO_IDADE_MS
            && agora_ms - distancia->timestamp_ms <= REPOSICIONAMENTO_IDADE_MS;

        // Uma borda inválida ou detectada torna a movimentação insegura. 
        for (int indice = 0; indice < EVENTS_BOUNDARY_SENSOR_COUNT; ++indice)
            seguro = seguro && borda->valid[indice] && !borda->on_boundary[indice];

        // O reposicionamento só usa posição se todos os ToF estiverem válidos.
        for (int indice = 0; indice < EVENTS_DISTANCE_SENSOR_COUNT; ++indice)
            seguro = seguro && distancia->valid[indice];
    }
    if (!seguro) {
        // Apaga confirmações e timers para não retomar usando histórico inválido.
        *estado = (reposicionamento_t){0};
        // true com os comandos zerados: assume o controle e mantém o robô parado. 
        return true;
    }
```

O algoritmo começa zerando comandos e verifica a presença de ambos os snapshots. Recusa leituras com idade superior a 200 ms, qualquer sensor de borda que esteja inválido ou sobre a linha e qualquer VL53L1X inválido. Se houver condição insegura, reinicializa o estado, mantém os motores zerados e retorna `true`, ou seja, **assume a decisão do ciclo para impedir que outro comportamento prevaleça dentro desse callback**. Para ponteiros de saída parcialmente nulos, o código zera a saída remanescente e evita movimentação.

### 10.3 Escolha do lado, confirmação e timeout

**Trecho real:** `embarcado/components/application/reposicionamento.c` — revisão `a4076e34`.

```c
    if (frente <= REPOSICIONAMENTO_PERTO_MM ||
        (esquerda > REPOSICIONAMENTO_LIBERAR_MM &&
         direita > REPOSICIONAMENTO_LIBERAR_MM)) {
        // Zera lado, timer e filtro para começar limpo na próxima ocorrência.
        *estado = (reposicionamento_t){0};
        // false libera o próximo comportamento da máquina de estratégias.
        return false;
    }

    // Depois de um timeout, não começar outro giro sem antes liberar o bloqueio.
    if (estado->bloqueado) return true;

    // Evita um giro contínuo caso o sensor continue apontando o mesmo lado. 
    if (estado->lado && agora_ms - estado->inicio_ms >= REPOSICIONAMENTO_MAXIMO_MS) {
        // Interrompe o comando de giro. As saídas já estão zeradas. 
        estado->lado = 0;
        estado->bloqueado = true;
        // Continua sendo responsável pelo passo, mas não envia rotação. 
        return true;
    }
```

**Trecho real:** `embarcado/components/application/reposicionamento.c` — revisão `a4076e34`.

```c
        if (esquerda <= REPOSICIONAMENTO_PERTO_MM && esquerda <= direita)
            candidato = -1;
        else if (direita <= REPOSICIONAMENTO_PERTO_MM)
            candidato = 1;

        /*
         * A fila de distância pode devolver a mesma leitura em vários ciclos.
         * Só contar a amostra se o sensor publicou um timestamp diferente.
         */
        if (!estado->possui_amostra ||
            distancia->timestamp_ms != estado->ultima_amostra_ms) {
            // Guarda a amostra atual para não contá-la novamente.
            estado->possui_amostra = true;
            estado->ultima_amostra_ms = distancia->timestamp_ms;

            // Incrementa amostras iguais consecutivas; lado diferente reinicia.
            estado->confirmacoes = candidato && candidato == estado->candidato
                ? estado->confirmacoes + 1 : (candidato ? 1U : 0U);

            // Salva o lado desta leitura para comparar com a próxima.
            estado->candidato = candidato;
        }

        // Uma leitura isolada não inicia giro: aguarda uma segunda amostra.
        if (estado->confirmacoes < 2) {
            /* Se há candidato, assume o passo parado enquanto confirma; senão,
             * permite que outro comportamento cuide do alvo.
             */
            return candidato != 0;
        }
```

**Trecho real:** `embarcado/components/application/reposicionamento.c` — revisão `a4076e34`.

```c
        // Duas amostras confirmaram: ativa o giro e inicia o cronômetro.
        estado->lado = candidato;
        estado->inicio_ms = agora_ms;
    }

    /*
     * Aplica velocidades opostas para girar no lugar: lado -1 aponta à esquerda;
     * lado +1 aponta à direita. A potência vem do parâmetro do cabeçalho.
     */
    *motor_esquerdo = estado->lado * REPOSICIONAMENTO_POTENCIA;
    *motor_direito = -*motor_esquerdo;

    // true indica que o reposicionamento forneceu o comando deste ciclo.
    return true;
}
```

A rotina libera o comportamento (`false`) e zera seu estado se detectar alvo **frontal a até 300 mm** ou se **ambos** os sensores laterais estiverem além de 400 mm. Caso contrário, escolhe o lado a girar: `-1` para esquerda quando a leitura esquerda for próxima e não maior que a direita (empate favorece esquerda); `+1` para direita quando ela for próxima e a esquerda não for a candidata escolhida. O giro só começa após **duas amostras diferentes** (comparadas pelo timestamp) confirmarem o mesmo candidato. Isso impede que vários ciclos consumindo um único `peek` contem como novas confirmações.

Iniciado o giro, a saída é `left = lado * 35`, `right = -left`: esquerda resulta em `(-35, +35)` e direita em `(+35, -35)`. Após 600 ms, bloqueia novas rotações e mantém `(0,0)` até que ocorra condição de liberação; o estado de bloqueio persiste entre chamadas. O código usa diferenças entre contadores `uint32_t` para lidar com transbordamento do contador de milissegundos. **Não mede velocidade de aproximação do alvo**: trabalha somente com distâncias instantâneas, flags e timestamps.

### 10.4 Integração com `strategy_step()`

**Trecho real:** `embarcado/components/application/strategy.c` — revisão `a4076e34`.

```c
// Adapter do ticket 10: mantém o contrato da máquina de estratégias.
static bool reposiciona(strategy_t *s, const strategy_input_t *in, strategy_cmd_t *out)
{
    int left = 0;
    int right = 0;
    bool handled = reposicionamento_atualizar(&s->reposicionamento,
                                              in->boundary, in->distance, in->now_ms,
                                              &left, &right);
    if (handled) {
        *out = (strategy_cmd_t){ .left = left, .right = right };
    }
    return handled;
}
```

O adaptador preserva o contrato `behavior_fn(strategy_t*, strategy_input_t*, strategy_cmd_t*)`: passa o estado persistente para `reposicionamento_atualizar()` e copia as velocidades calculadas quando a rotina assume a decisão (`true`). O campo `reposicionamento` é acrescentado a `strategy_t`; `application/CMakeLists.txt` inclui `reposicionamento.c`. A ordenação de prioridade **não muda**; apenas a implementação do terceiro comportamento deixa de ser um stub. Na ponta examinada, `fuga`, `ataque` e `busca` ainda são `TODO`. Não há novos testes de reposicionamento versionados nesta branch do bundle: `test_strategy.c` mantém apenas o cenário básico que já existia na `dev`.

**Observação de integração entre branches:** quando um ataque real for incorporado na posição prioritária anterior ao reposicionamento, ele poderá assumir o ciclo sempre que o alvo frontal estiver dentro de seu limiar. Isso decorre da ordem de `BEHAVIORS`, mas **não é comportamento conjunto já integrado e validado no snapshot**.

## 11. Mocks e testes automatizados

### 11.1 Objetivo e funcionamento dos mocks

**Trecho real:** `embarcado/components/mocks/mock_motor.c` — revisão `c1ccfa67`.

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

static esp_err_t mock_motor_stop(void *ctx)
{
    mock_motor_t *mock = ctx;

    mock->stop_calls++;
    if (mock->error != ESP_OK) {
        return mock->error;
    }

    mock->left = 0;
    mock->right = 0;
    mock->stopped = true;
    ESP_LOGD(TAG, "stop()");
    return ESP_OK;
}
```

O mock do motor mantém velocidades solicitadas, flag `stopped`, contadores `set_speed_calls/stop_calls` e erro injetável. Ele valida intervalos antes de aplicar comandos e conserva o estado anterior diante de erro. Existem equivalentes para distância (`mock_distance_sensor.c`: leitura configurada, erro injetável, contador de leituras, sentinela sem alvo por padrão) e para borda (`mock_boundary_sensor.c`: booleano configurável, contador e erro injetável). Os três publicam as mesmas interfaces que os drivers reais, permitindo escrever testes independentes do GPIO/I2C/PWM.

### 11.2 Projeto de testes ESP-IDF/Unity

**Trecho real:** `embarcado/test_app/main/test_main.c` — revisão `c1ccfa67`.

```c
void app_main(void)
{
    UNITY_BEGIN();
    run_strategy_tests();
    run_motor_tests();
    UNITY_END();
}
```

**Trecho real:** `embarcado/test_app/main/test_motor.c` — revisão `c1ccfa67`.

```c
static void test_mock_motor_invalid_arguments_rejected(void)
{
    mock_motor_t mock = { 0 };
    motor_t motor = mock_motor_create(&mock);

    TEST_ASSERT_EQUAL(ESP_OK, motor_set_speed(&motor, 30, 30));

    /* Fora da faixa [-100, 100] deve devolver ESP_ERR_INVALID_ARG e preservar estado anterior */
    TEST_ASSERT_EQUAL(ESP_ERR_INVALID_ARG, motor_set_speed(&motor, 101, 30));
    TEST_ASSERT_EQUAL_INT(30, mock.left);
    TEST_ASSERT_EQUAL_INT(30, mock.right);

    TEST_ASSERT_EQUAL(ESP_ERR_INVALID_ARG, motor_set_speed(&motor, -101, 30));
    TEST_ASSERT_EQUAL_INT(30, mock.left);

    TEST_ASSERT_EQUAL(ESP_ERR_INVALID_ARG, motor_set_speed(&motor, 30, 101));
    TEST_ASSERT_EQUAL_INT(30, mock.right);

    TEST_ASSERT_EQUAL(ESP_ERR_INVALID_ARG, motor_set_speed(&motor, 30, -101));
    TEST_ASSERT_EQUAL_INT(30, mock.right);
}
```

O diretório `embarcado/test_app/` define um projeto ESP-IDF separado para Unity; `test_main.c` chama `run_strategy_tests()` e `run_motor_tests()`. `test_motor.c` contém **oito** funções de teste: inicialização do mock, comandos válidos, parada de um lado, rejeição de percentuais fora da faixa, precedência de argumento inválido sobre erro operacional, rejeição de ponteiros nulos na inicialização BTS7960, criação correta da tabela de callbacks e validação dos limites antes de acessar periféricos. `test_strategy.c` na `origin/dev` contém apenas o teste `test_skeleton_stays_stopped()`. A branch de ataque acrescenta dois testes, descritos no capítulo 10. A branch de reposicionamento presente no bundle **não acrescenta** casos de teste automatizados.

O `embarcado/README.md` orienta o uso de `idf.py build qemu` em `test_app`, porém aqui foi feita **análise estática do repositório**, não execução do QEMU. Não se deve relatar os testes como aprovados sem uma execução independente.

## 12. Configuração de build e documentação

### 12.1 Build por componentes

**Trecho real:** `embarcado/CMakeLists.txt` — revisão `c1ccfa67`.

```cmake
set(EXTRA_COMPONENT_DIRS components/infrastructure components/drivers)

# "Trim" the build. Include the minimal set of components, main, and anything it depends on.
idf_build_set_property(MINIMAL_BUILD ON)
```

**Trecho real:** `embarcado/components/application/CMakeLists.txt` — revisão `a4076e34`.

```cmake
idf_component_register(SRCS "application.c" "boundary_task.c" "distance_task.c" "control_task.c" "strategy.c" "reposicionamento.c"
                       INCLUDE_DIRS "include"
                       REQUIRES interfaces events
                       PRIV_REQUIRES board logging esp_timer tcrt5000 bts7960 vl53l1x)

# Esqueleto da estratégia ainda tem constantes sem uso; não quebrar o build por isso.
target_compile_options(${COMPONENT_LIB} PRIVATE -Wno-error=unused-const-variable)
```

O projeto habilita `MINIMAL_BUILD`: cada componente declara explicitamente diretórios de includes, fontes e dependências públicas/privadas. `components/application/CMakeLists.txt` associa aplicação a `interfaces`, `events`, `board`, `logging`, `esp_timer`, `tcrt5000`, `bts7960` e `vl53l1x`, e só na branch de reposicionamento inclui `reposicionamento.c`. `idf_component.yml` do VL53L1X declara a dependência da biblioteca `grrtzm/vl53l1x_library`. `sdkconfig.defaults` habilita o nível máximo de debug para logs, mas não contém dados secretos. A configuração de plataforma em `main/Kconfig.projbuild` fornece parâmetros nomeados para futura calibração; nem todos são ligados ao código de controle atual.

### 12.2 Documentação do projeto (`main` e branches documentais)

Além do firmware, o repositório versiona um site MkDocs (`mkdocs.yml`) com artefatos de elicitação, diagramas, gerenciamento, benchmark C × Rust, documentação de energia/estrutura, descrições de componentes e relatórios. A CI em `.gitlab-ci.yml` instala dependências Python, executa `mkdocs build --strict --site-dir public` e publica `public/` como artefato **apenas na branch padrão**. Isso automatiza a entrega da documentação, não a compilação do firmware.

- `feature/doc/sensor-distancia-vl53l1x` acrescenta documentação do VL53L1X, imagem, descrição e registro de ensaio presencial em `docs/eletroenergia/componentes/sensor_distancia_laser.md`, incluindo navegação no MkDocs.
- `docs/componentes` reúne documentação dos sensores, multiplexador e ponte H e adiciona `docs/eletroenergia/testes/docs-testes-ponte-h.md`, além de três programas C experimentais `01_acionamento_basico_bts7960.c`, `02_captura_transitorio_ris.c` e `03_detector_pico_ris_otimizado.c`. Esses programas constam na pasta **de documentação/ensaios**, não no build principal de `embarcado/`; não devem ser confundidos com o driver versionado em `components/drivers/bts7960/`. Seu conteúdo é distinto: o primeiro configura LEDC/GPIO e aciona o motor por duty; o segundo procura capturar o transiente do sinal `R_IS` após um degrau de PWM de 30% para 100%, usando ADC; o terceiro reorganiza a coleta em blocos para identificar picos de medição. São códigos de experimento, e não evidência de que cada etapa esteja compilada e validada: por exemplo, o arquivo `02_captura_transitorio_ris.c` referencia `CAPTURE_SAMPLES` embora a definição correspondente apareça comentada no trecho versionado.

**Exemplo do código experimental, fora do firmware principal:** `docs/eletroenergia/testes/src/01_acionamento_basico_bts7960.c` na revisão `c22d403`:

```c
#define RPWM_GPIO 25
#define LPWM_GPIO 26
#define R_EN_GPIO 27
#define L_EN_GPIO 14

#define PWM_FREQ_HZ 20000
#define PWM_RESOLUTION LEDC_TIMER_10_BIT
```

Esse trecho define os pinos de um dos acionamentos ensaiados e a configuração de PWM para verificação básica da ponte H. Sua presença demonstra o registro de código de bancada, mas não substitui a implementação orientada a interfaces usada na `origin/dev`.
- `fix/diagramas` altera a narrativa do diagrama de decisão para explicitar a descida da rampa **andando para trás** e atualiza o histórico da página de estados. É uma alteração **documental**, não implementação de movimentação da rampa no `control_task.c`.
- `main`, `docs/atas` e as branches históricas de patches mantêm artefatos institucionais, referências, atas e evolução da navegação; seus arquivos não constituem por si só implementação funcional embarcada.

**Atenção à sincronização documentação × código:** o `embarcado/README.md` da `origin/dev` ainda diz que o sensor de distância “usa fake”; isso está desatualizado em relação a `application.c`, que já inicializa VL53L1X concretos. O relatório privilegia a implementação compilável registrada nos fontes e sinaliza a divergência.

## 13. Funcionamento ponta a ponta — o que o código realmente faz

```text
app_main()
  ├─ application_init()
  │    ├─ logging_init() + events_init() + board_init()
  │    ├─ BTS7960 -> motor_t
  │    ├─ VL53L1X [esq., frente, dir.] -> distance_sensor_t[3]
  │    └─ TCRT5000 [frente, trás, esq., dir.] -> boundary_sensor_t[4]
  └─ application_start() -> cria 3 tasks no núcleo 1
       ├─ boundary_task() -> fila de borda (sobrescreve)
       ├─ distance_task() -> fila de distância (sobrescreve)
       └─ control_task()
            ├─ stop + aguarda bit de largada + espera 5 s
            ├─ recebe nova borda (timeout 50 ms)
            ├─ espia última distância
            ├─ strategy_step() -> cmd[left,right]
            └─ motor_set_speed() -> BTS7960 -> PWM
```

No código consolidado da **`origin/dev`**, o encadeamento técnico existe, mas os comportamentos de combate retornam `false`; portanto, os motores recebem `(0,0)` depois que a luta começa, salvo outras intervenções não mostradas nesse código. Se o conjunto fosse montado manualmente com as **branches separadas**, o ataque adicionaria avanço frontal e o reposicionamento adicionaria giro lateral; isso exigiria reconciliação das alterações em `strategy.c` e novos testes de interação e prioridade. 

## 14. Pendências, riscos e limites verificáveis

| Tema | Evidência no repositório | Consequência técnica |
|---|---|---|
| Fuga e busca | Stubs `return false` em `strategy.c` | Sem manobras automáticas de fuga ou busca na `origin/dev` e também na ponta de reposicionamento. |
| Ataque e reposicionamento | Implementados em branches distintas | Necessário merge/revisão antes de coexistirem na `dev`. |
| Borda inválida no esqueleto | `boundary_hit()` ignora `valid[i] == false` | A validação rigorosa só está explícita dentro da rotina separada de reposicionamento; falta política global de fail-safe. |
| Largada | Espera por bit de início, mas criação do botão está `TODO` | A ligação entre botão físico e publicação do bit não está implementada na aplicação analisada. |
| Rampa e LEDs | `TODO` em `application.c` e `control_task.c` | Diagramas documentam intenção, não movimentação automática de rampa já codificada. |
| Erros de motor | `control_task` conta/loga falhas | Sem rotina definida de recuperação após `motor_set_speed()` falhar. |
| Configuração elétrica | Comentários `TODO` em `board.h`/driver BTS7960 | Pinos e frenagem indicados como provisórios pedem confirmação na bancada. |
| Concorrência I2C | Infra de mutex disponível, mas não observada no wrapper de VL53L1X | É necessário revisar sincronização antes de acessos concorrentes ao mux, se houver. |
| Sensores de distância | Wrapper com soma `uint16_t` de várias amostras | Risco de overflow da média para certos valores de leitura. |
| Leitura de distância | Médias em lote e vários sensores serializados | Taxa efetiva não se deduz apenas da pausa de 10 ms. |
| Kconfig | Parâmetros expostos, macros fixas na task | Configuração declarada não implica que o runtime já a utilize. |
| Divergência de branches | Ataque supõe cinco sensores; `events.h` define quatro | Reconciliar definições antes de integração. |
| Documentação | README diz “distância fake”, fontes instanciam VL53L1X | Atualizar descrição para refletir a versão consolidada. |
| Evidência de execução | Testes e instruções são arquivos versionados | Não há, neste exame de bundle, comprovação de build/ensaio de hardware ou resultado de QEMU. |

## 15. Síntese das entregas por área

| Área | Entrega implementada no código | Situação no bundle |
|---|---|---|
| Infraestrutura de firmware | Projeto ESP-IDF, organização em componentes, CMake, configurações | Presente em `origin/dev` |
| Portabilidade/testabilidade | Contratos de sensores e motor, mocks e testes Unity | Presente em `origin/dev` |
| Board | Pinagem, I2C e TCA9548A | Presente em `origin/dev` |
| Sensores de borda | Driver TCRT5000 e task de leitura | Presente em `origin/dev` |
| Sensores de distância | Wrapper VL53L1X, modos, leitura filtrada e task | Presente em `origin/dev` |
| Motores | Driver BTS7960, PWM, controle por interface | Presente em `origin/dev` |
| Execução | Três tasks FreeRTOS, eventos, sincronização e logging | Presente em `origin/dev` |
| Estratégia básica | Interface, estados e prioridade de comportamentos | Presente em `origin/dev`; comportamento ainda incompleto |
| Ataque | Avanço com velocidade 70% ou 100% conforme leitura frontal | Somente `feat/ataque` |
| Reposicionamento | Giro lateral com duas confirmações, timeout e bloqueio | Somente `feature/reposicionamento` |
| Fuga e busca | Assinaturas/esqueleto | Não implementadas nas revisões analisadas |
| Documentação | MkDocs, CI Pages, diagramas, componentes, experimentos | Presente em `main` e branches documentais |

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
| ------ | ---- | --------- | --------- | ----------- |
| 0.1 | 18/10/2026 | Elaboração e ajustes iniciais | [Davi Pierre](https://gitlab.com/DaviPierre) | [Rodrigo Orlandi](https://gitlab.com/OrlandiRodrigo)  |