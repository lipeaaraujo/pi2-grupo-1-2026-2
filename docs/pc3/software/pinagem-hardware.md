# Pinagem e hardware (ESP32-S3)

## Introdução

Este documento descreve o hardware do robô visto pelo firmware: a placa, a pinagem definida em `embarcado/components/board/include/board.h`, a inicialização compartilhada (`board.c`) e os drivers concretos de motores e sensores. A organização em camadas e as interfaces (`motor_t`, `distance_sensor_t`, `boundary_sensor_t`, `current_sensor_t`) estão em [Arquitetura do firmware](arquitetura-firmware.md).

## Placa

O firmware roda em um **ESP32-S3 N16R8** (`CONFIG_IDF_TARGET="esp32s3"` no `sdkconfig`), com flash de 16 MB. A tabela de partições (`embarcado/partitions.csv`) reserva duas partições de aplicação de 4 MB (`ota_0` em `0x20000` e `ota_1` em `0x420000`), além de `nvs`, `otadata` e `phy_init`, para permitir atualização por Wi-Fi (OTA). Ver [Painel de telemetria e OTA](painel-telemetria-ota.md).

## Pinagem

**Código-fonte:** `embarcado/components/board/include/board.h`.

| Função | Macro(s) em `board.h` | Valor | Observação |
|---|---|---|---|
| LED vermelho | `BOARD_LED_RED_GPIO` | GPIO 39 | Aceso na espera |
| LED verde | `BOARD_LED_GREEN_GPIO` | GPIO 38 | Aceso na luta |
| LED amarelo | `BOARD_LED_YELLOW_GPIO` | GPIO 40 | Erro de inicialização (`led_erro_init()`) |
| I2C SDA | `BOARD_I2C_SDA_GPIO` | GPIO 8 | `I2C_NUM_0`, pull-up interno habilitado |
| I2C SCL | `BOARD_I2C_SCL_GPIO` | GPIO 9 | 400 kHz (`BOARD_I2C_SPEED_HZ`) |
| TCA9548A | `BOARD_TCA9548A_ADDR` | 0x70 | A0..A2 em GND |
| VL53L1X | `BOARD_VL53L1X_ADDR` | 0x29 | Mesmo endereço nos três; separados pelo mux |
| Distância 0 (`DIST_FRONT`) | `BOARD_DIST_0_MUX_CANAL` | canal 5 | Frente |
| Distância 1 (`DIST_LEFT`) | `BOARD_DIST_1_MUX_CANAL` | canal 7 | Lateral esquerda |
| Distância 2 (`DIST_RIGHT`) | `BOARD_DIST_2_MUX_CANAL` | canal 3 | Lateral direita |
| Borda 0 | `BOARD_BORDA_0_GPIO` | GPIO 6 | Frente-direita (`BORDA_FRENTE_DIR`) |
| Borda 1 | `BOARD_BORDA_1_GPIO` | GPIO 4 | Trás-direita (`BORDA_TRAS_DIR`) |
| Borda 2 | `BOARD_BORDA_2_GPIO` | GPIO 7 | Trás-esquerda (`BORDA_TRAS_ESQ`) |
| Borda 3 | `BOARD_BORDA_3_GPIO` | GPIO 5 | Frente-esquerda (`BORDA_FRENTE_ESQ`) |
| Nível sobre o branco | `BOARD_BORDA_WHITE_LEVEL` | 0 | Confirmado em bancada |
| Motor esquerdo RPWM / LPWM | `BOARD_MOTOR_LEFT_RPWM_GPIO` / `_LPWM_GPIO` | GPIO 13 / 14 | LEDC canais 0 / 1 |
| Motor esquerdo R_EN / L_EN | `BOARD_MOTOR_LEFT_R_EN_GPIO` / `_L_EN_GPIO` | GPIO 12 / 12 | Os dois enables no mesmo pino |
| Motor direito RPWM / LPWM | `BOARD_MOTOR_RIGHT_RPWM_GPIO` / `_LPWM_GPIO` | GPIO 10 / 11 | LEDC canais 2 / 3 |
| Motor direito R_EN / L_EN | `BOARD_MOTOR_RIGHT_R_EN_GPIO` / `_L_EN_GPIO` | GPIO 15 / 15 | Os dois enables no mesmo pino |
| Timer LEDC | `BOARD_MOTOR_LEDC_TIMER` | `LEDC_TIMER_0` | Compartilhado pelos 4 canais |
| ACS712 esquerdo | `BOARD_ACS712_LEFT_GPIO` | GPIO 1 | ADC1, `CURRENT_MOTOR_LEFT` |
| ACS712 direito | `BOARD_ACS712_RIGHT_GPIO` | GPIO 2 | ADC1, `CURRENT_MOTOR_RIGHT` |
| Sensibilidade ACS712 | `BOARD_ACS712_MV_PER_A` | 66 mV/A | Versão de 30 A |
| Divisor ACS712 | `BOARD_ACS712_DIVIDER_NUM` / `_DEN` | 2 / 3 | 10 kΩ em série e 20 kΩ para o GND |
/// caption | <
**Tabela 1** — Pinagem do robô.
///
/// caption
Fonte: elaborado pelos autores.
///

Pontos de atenção registrados nos comentários do código:

- A ordem dos canais do mux segue `events_distance_idx_t` (`DIST_FRONT`, `DIST_LEFT`, `DIST_RIGHT`) em `components/infrastructure/events/include/events.h`; a ordem das bordas é a mesma usada pelos índices `BORDA_*` de `strategy.h`; a dos ACS712 segue `events_current_idx_t`.
- Os ACS712 precisam estar em pinos do **ADC1** (GPIO 1 a 10), porque o ADC2 não funciona com o Wi-Fi ligado.
- O ACS712 é alimentado com 5 V e sua saída pode passar de 3,3 V. O divisor limita a tensão no pino a cerca de 3,1 V (tensão no pino = saída × 2/3).
- Os pinos das pontes H estão marcados como "validados na bancada".

## Inicialização da placa (`board.c`)

**Código-fonte:** `embarcado/components/board/board.c`.

`board_init()` prepara o hardware usado por mais de um driver, nesta ordem:

1. cria o barramento I2C mestre (`i2c_new_master_bus`) em `I2C_NUM_0`, SDA 8 e SCL 9, com pull-up interno e filtro de glitch de 7 ciclos;
2. registra o TCA9548A (0x70, 400 kHz) no barramento;
3. cria **um único** unit do ADC1 em modo oneshot, compartilhado pelos ACS712 (cada driver configura o próprio canal);
4. configura como saída e apaga os LEDs vermelho, verde e amarelo.

Os acessores `board_i2c_bus()` e `board_adc1_unit()` devolvem os handles criados. A seleção do canal do mux é feita por `board_mux_selecionar_canal()`:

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
}
```

A função rejeita canais fora de 0..7 e uso antes de `board_init()`. A máscara `1 << canal` escreve no registrador de controle do TCA9548A e habilita **apenas** aquele canal, desligando os demais.

## Drivers concretos

### BTS7960 (pontes H)

**Código-fonte:** `embarcado/components/drivers/bts7960/bts7960.c`.

Implementa `motor_t` para as duas pontes. O PWM usa o LEDC em modo de baixa velocidade, **20 kHz e 10 bits** (duty máximo 1023), com um timer para os quatro canais. A velocidade (`-MOTOR_SPEED_MAX..MOTOR_SPEED_MAX`) é convertida em duty por `abs(speed) * DUTY_MAX / MOTOR_SPEED_MAX`.

- **Sentido:** velocidade positiva usa RPWM; negativa usa LPWM. `set_side()` sempre zera primeiro o sentido que ficará desligado, para que RPWM e LPWM nunca estejam ativos juntos.
- **Inversão de lado:** o campo `invert` de `bts7960_side_config_t` troca o sinal da velocidade, para motores montados espelhados. Em `application.c`, o lado esquerdo usa `invert = false` e o direito `invert = true`.
- **Frenagem:** com R_EN e L_EN em nível alto e PWM em 0, a ponte liga os dois transistores de baixo e o motor freia em curto. `stop()` e velocidade 0 só zeram o PWM (não é roda livre).
- **Inicialização:** os canais PWM são configurados com duty 0 antes de os enables irem a nível alto, então o motor não gira no boot.
- **Bloqueio:** apenas escreve registradores do LEDC, sem espera.

```c
static esp_err_t set_side(const bts7960_side_config_t *side, int speed)
{
    if (side->invert) {
        speed = -speed;
    }
    uint32_t duty = (uint32_t)abs(speed) * DUTY_MAX / MOTOR_SPEED_MAX;

    ledc_channel_t on = speed >= 0 ? side->rpwm_channel : side->lpwm_channel;
    ledc_channel_t off = speed >= 0 ? side->lpwm_channel : side->rpwm_channel;
    esp_err_t err = set_duty(off, 0);
    if (err != ESP_OK) {
        return err;
    }
    return set_duty(on, duty);
}
```

(Trecho simplificado: logs de depuração omitidos.)

### TCRT5000 (sensores de borda)

**Código-fonte:** `embarcado/components/drivers/tcrt5000/tcrt5000.c`.

Usa a saída digital (DO) do módulo. O limiar preto/branco é ajustado no potenciômetro do módulo; o firmware só compara o nível do pino com `white_level`. O pino é entrada sem pull interno (o módulo já tem pull-up) e sem interrupção. A leitura é uma chamada a `gpio_get_level()`, sem filtro, para não atrasar a detecção. Quatro instâncias são criadas, uma por diagonal, com `BOARD_BORDA_WHITE_LEVEL`.

```c
static esp_err_t tcrt5000_is_on_boundary(void *ctx, bool *on_boundary)
{
    tcrt5000_t *dev = ctx;

    *on_boundary = gpio_get_level(dev->gpio) == dev->white_level;
    return ESP_OK;
}
```

### VL53L1X (sensores de distância)

**Código-fonte:** `embarcado/components/drivers/vl53l1x/vl53l1x_dist.c` e `include/vl53l1x_dist.h`.

Implementa `distance_sensor_t`. Cada sensor é uma instância `vl53l1x_dist_t` (handle da biblioteca `grrtzm/vl53l1x_library ^0.3.1` + canal do mux). Este driver substituiu o antigo wrapper `sensor_distancia` da PC2, que usava média por lote e alocação dinâmica; o novo não aloca memória nem filtra.

- **Inicialização** (`vl53l1x_dist_init`): seleciona o canal, lê o ID, executa `SensorInit`, aplica o modo curto, configura a ROI e inicia a medição contínua.
- **Modo curto fixo** (alcance de cerca de 1,3 m): `MACRO_TIMING = 16` e `INTERMEASUREMENT_MS = 20`, valores apurados em bancada.
- **Medição contínua:** o sensor só mede de novo depois que o resultado é lido, então a leitura em rodízio mantém cada sensor medindo enquanto os outros são lidos. `read_mm` seleciona o canal no mux e espera a medição por no máximo `READ_TIMEOUT_MS = 50`.
- **Validação:** status 0 (OK) e 4 (fora dos limites) devolvem a distância; qualquer outro status vira `DISTANCE_SENSOR_NO_TARGET`.
- **ROI de luta:** `ROI_LARGURA = 16`, `ROI_ALTURA = 6`, `ROI_SOBE = 4`. É uma faixa baixa deslocada para cima, para que o cone não pegue o chão nem a borda branca.
- **Diagnóstico `vl53l1x_dist_matriz`:** divide a matriz 16x16 de SPADs em 4x4 zonas (`VL53L1X_MATRIZ_N = 4`, zona de 4x4 SPADs), mede cada uma em disparo único (timeout de 100 ms) e preenche `mm[linha][coluna]`. Leva cerca de 1 s e pausa a medição contínua, então **não deve ser usada na luta**; ao final restaura a ROI de luta e a medição contínua. É usada pela matriz visual do painel (ver [Painel de telemetria e OTA](painel-telemetria-ota.md)).

```c
#define MACRO_TIMING 16
#define INTERMEASUREMENT_MS 20
#define READ_TIMEOUT_MS 50

static uint16_t mm_valido(const vl53l1x_result_t *r)
{
    return r->status == STATUS_OK || r->status == STATUS_OUT_OF_BOUNDS ? r->distance_mm : DISTANCE_SENSOR_NO_TARGET;
}
```

### ACS712 (corrente dos motores)

**Código-fonte:** `embarcado/components/drivers/acs712/acs712.c`.

Implementa `current_sensor_t` sobre o ADC1 compartilhado, em modo oneshot com calibração por curve fitting e atenuação de 12 dB. O `init` rejeita pinos do ADC2.

- **Offset:** medido no `init`, com os motores parados, como média de 64 amostras (`OFFSET_SAMPLES`) após 10 ms de espera. Não é recalibrado depois. Se o offset divergir mais de 20 % do esperado (2500 mV × divisor, ou seja, cerca de 1667 mV), registra aviso sugerindo conferir alimentação e divisor.
- **Leitura:** média de 16 amostras (`READ_SAMPLES`), cobrindo vários períodos do PWM de 20 kHz.
- **Conversão:** desfaz o divisor sobre a variação em relação ao offset e divide pela sensibilidade; o sinal indica o sentido (negativo = ré).

```c
int32_t delta_sensor_mv = (int32_t)(mv - dev->offset_mv) * dev->cfg.divider_den / dev->cfg.divider_num;
*current_ma = delta_sensor_mv * 1000 / dev->cfg.sensitivity_mv_per_a;
```

Falhas do ACS712 não impedem a luta: `health_init()` registra a falha e marca `current_ok[i] = false`.

## Observações e pendências

- R_EN e L_EN de cada ponte compartilham o mesmo GPIO (12 no esquerdo, 15 no direito); o driver configura o mesmo pino duas vezes na máscara, sem efeito prático.

## Mudanças em relação à PC2

| Item | PC2 | Agora (PC3) |
|---|---|---|
| Microcontrolador | ESP32 (pinos 23/22 no I2C) | ESP32-S3 N16R8 |
| Pinagem | Pinos do ESP32 (I2C 23/22, bordas 19/4/2/15, pontes H 25/26/27/14 e 32/33/16/17) | Nova pinagem para o S3 (Tabela 1) |
| Canais do mux | 0, 1 e 2 (esquerdo, frontal, direito) | 5 (frente), 7 (esquerda), 3 (direita) |
| Sensores de borda | Frente, trás, esquerda e direita | Quatro diagonais, com índices 0..3 |
| Driver de distância | Wrapper `sensor_distancia` (média por lote, alocação dinâmica) | `vl53l1x_dist`: modo curto fixo, medição contínua, ROI de luta e diagnóstico em matriz |
| Sensores de corrente | Ausentes | ACS712-30A nos dois motores (ADC1) |
| LEDs de status | Pendentes (`TODO`) | Vermelho, verde e amarelo |
/// caption | <
**Tabela 2** — Hardware: PC2 e PC3.
///
/// caption
Fonte: elaborado pelos autores.
///

## Histórico de Versões

| Versão | Data | Descrição | Autor(es) | Revisor(es) |
|---|---|---|---|---|
| 1.0 | 04/12/2026 | Criação do documento | [Felipe Amorim](https://gitlab.com/lipeaaraujo) | |
