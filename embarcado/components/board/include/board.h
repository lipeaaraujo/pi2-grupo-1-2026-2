/*
 * Configuração física específica do robô.
 *
 * Responsabilidades:
 * - definir a pinagem (GPIOs de motores, sensores, botões, LEDs);
 * - configurar barramentos compartilhados (I2C, SPI, ADC);
 * - inicializar hardware usado por mais de um driver.
 *
 * Não colocar aqui lógica de controle, estratégia de combate nem
 * drivers de sensores/motores (esses implementam as interfaces).
 */
#pragma once

#include <stdint.h>

#include "driver/gpio.h"
#include "driver/i2c_master.h"
#include "driver/ledc.h"
#include "esp_adc/adc_oneshot.h"
#include "esp_err.h"

/* LEDs de status. TODO: confirmar pinos na montagem. */
#define BOARD_LED_RED_GPIO GPIO_NUM_39
#define BOARD_LED_GREEN_GPIO GPIO_NUM_38
#define BOARD_LED_YELLOW_GPIO GPIO_NUM_40

/* Barramento I2C compartilhado entre ESP32 e TCA9548A. */
#define BOARD_I2C_PORT I2C_NUM_0
#define BOARD_I2C_SDA_GPIO GPIO_NUM_8
#define BOARD_I2C_SCL_GPIO GPIO_NUM_9
#define BOARD_I2C_SPEED_HZ 400000

/* Endereço do multiplexador (A0..A2 em GND) e dos sensores. */
#define BOARD_TCA9548A_ADDR 0x70
#define BOARD_VL53L1X_ADDR 0x29

/*
 * Canais do TCA9548A onde cada VL53L1X está ligado. A ordem segue
 * events_distance_idx_t (events.h).
 */
#define BOARD_DIST_0_MUX_CANAL 5 /* frente */
#define BOARD_DIST_1_MUX_CANAL 7 /* esquerda */
#define BOARD_DIST_2_MUX_CANAL 3 /* direita */

/*
 * Sensores de borda (TCRT5000, saída digital DO), um em cada diagonal do robô.
 * A ordem define o índice 0..3 usado pela aplicação (BORDA_* em strategy.h).
 * Atenção: GPIO2 e GPIO15 são pinos de strapping. GPIO2 precisa estar em
 * nível baixo (ou flutuando) no reset para entrar em modo de gravação.
 */
#define BOARD_BORDA_0_GPIO GPIO_NUM_6 /* posição: frente-direita */
#define BOARD_BORDA_1_GPIO GPIO_NUM_4  /* posição: trás-direita */
#define BOARD_BORDA_2_GPIO GPIO_NUM_7  /* posição: trás-esquerda */
#define BOARD_BORDA_3_GPIO GPIO_NUM_5 /* posição: frente-esquerda */

/* Nível (0 ou 1) que o DO dos módulos entrega sobre o branco (confirmado em bancada). */
#define BOARD_BORDA_WHITE_LEVEL 0

/* Ponte H do motor esquerdo (BTS7960). Pinos validados na bancada. */
#define BOARD_MOTOR_LEFT_RPWM_GPIO GPIO_NUM_13
#define BOARD_MOTOR_LEFT_LPWM_GPIO GPIO_NUM_14
#define BOARD_MOTOR_LEFT_R_EN_GPIO GPIO_NUM_12
#define BOARD_MOTOR_LEFT_L_EN_GPIO GPIO_NUM_12
#define BOARD_MOTOR_LEFT_RPWM_CHANNEL LEDC_CHANNEL_0
#define BOARD_MOTOR_LEFT_LPWM_CHANNEL LEDC_CHANNEL_1

/* Ponte H do motor direito (BTS7960). TODO validar com eletroenergia. Valores provisórios. */
#define BOARD_MOTOR_RIGHT_RPWM_GPIO GPIO_NUM_10
#define BOARD_MOTOR_RIGHT_LPWM_GPIO GPIO_NUM_11
#define BOARD_MOTOR_RIGHT_R_EN_GPIO GPIO_NUM_15
#define BOARD_MOTOR_RIGHT_L_EN_GPIO GPIO_NUM_15
#define BOARD_MOTOR_RIGHT_RPWM_CHANNEL LEDC_CHANNEL_2
#define BOARD_MOTOR_RIGHT_LPWM_CHANNEL LEDC_CHANNEL_3

/* Timer LEDC compartilhado pelos 4 canais PWM das pontes H. */
#define BOARD_MOTOR_LEDC_TIMER LEDC_TIMER_0

/*
 * Servos SG-90 da trava da rampa, um em cada haste. TODO: pinos provisórios
 * (livres e sem strapping); validar com eletroenergia. Alimentar com 5 V
 * separado, GND comum. Timer próprio (compartilhado pelos dois): 50 Hz não é
 * compatível com o timer das pontes H.
 */
#define BOARD_RAMP_SERVO_COUNT 2
#define BOARD_RAMP_SERVO_LEFT_GPIO GPIO_NUM_16
#define BOARD_RAMP_SERVO_LEFT_CHANNEL LEDC_CHANNEL_4
#define BOARD_RAMP_SERVO_RIGHT_GPIO GPIO_NUM_17
#define BOARD_RAMP_SERVO_RIGHT_CHANNEL LEDC_CHANNEL_5
#define BOARD_RAMP_SERVO_LEDC_TIMER LEDC_TIMER_1

/* Calibração do servo e posições da trava. TODO: calibrar em bancada. */
#define BOARD_RAMP_SERVO_MIN_US 500
#define BOARD_RAMP_SERVO_MAX_US 2400
#define BOARD_RAMP_SERVO_RELEASED_DEG 0 /* fora do caminho: rampa livre para descer */
#define BOARD_RAMP_SERVO_LOCKED_DEG 90  /* segura a rampa embaixo */

/*
 * Sensores de corrente ACS712-30A, um em série com cada motor. A ordem segue
 * events_current_idx_t (events.h).
 * Precisam ser pinos do ADC1 (GPIO1..10): o ADC2 não funciona com o Wi-Fi.
 * TODO: pinos provisórios (únicos do ADC1 ainda livres); validar com eletroenergia.
 */
#define BOARD_ACS712_LEFT_GPIO GPIO_NUM_1
#define BOARD_ACS712_RIGHT_GPIO GPIO_NUM_2
#define BOARD_ACS712_MV_PER_A 66 /* versão de 30 A */
/*
 * Divisor entre a saída do ACS712 (5 V) e o pino (máx. ~3,1 V): tensão no
 * pino = saída * NUM / DEN. Ex.: 10 kΩ em série e 20 kΩ para o GND = 2/3.
 * TODO: confirmar os resistores usados pela eletroenergia.
 */
#define BOARD_ACS712_DIVIDER_NUM 2
#define BOARD_ACS712_DIVIDER_DEN 3

/*
 * Sensores de temperatura AHT10 da seção inferior (motores e bateria), direto
 * no barramento I2C (fora do TCA9548A). A ordem e a quantidade seguem
 * EVENTS_TEMPERATURE_SENSOR_COUNT (events.h). Um segundo sensor precisa do
 * pino ADDR em nível alto (0x39).
 * TODO: confirmar quantidade e posição com eletroenergia.
 */
#define BOARD_AHT10_0_ADDR 0x38 /* seção inferior */

/* Inicializa o hardware compartilhado da placa (I2C + TCA9548A + ADC1 + LEDs apagados). */
esp_err_t board_init(void);

/* Retorna o barramento I2C compartilhado, já criado por board_init(). */
i2c_master_bus_handle_t board_i2c_bus(void);

/* Retorna o ADC1 compartilhado (modo oneshot), já criado por board_init(). */
adc_oneshot_unit_handle_t board_adc1_unit(void);

/* Seleciona um canal (0..7) do TCA9548A. Desliga os demais canais. */
esp_err_t board_mux_selecionar_canal(uint8_t canal);
