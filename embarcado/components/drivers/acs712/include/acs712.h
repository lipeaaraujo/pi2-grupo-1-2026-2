/*
 * Driver do sensor de corrente ACS712 (efeito Hall, bidirecional).
 *
 * Implementa current_sensor_t. Lê a saída analógica pelo ADC1 do ESP32-S3
 * (o ADC2 não funciona com o Wi-Fi ligado). O unit do ADC1 é compartilhado
 * e criado pelo board (board_adc1_unit()).
 *
 * O módulo é alimentado com 5 V e a saída fica em VCC/2 (~2,5 V) sem
 * corrente, podendo passar de 3,3 V: precisa de divisor de tensão antes do
 * ESP32. divider_num/divider_den = fração da tensão do sensor que chega ao pino.
 *
 * Cada sensor físico é uma instância própria de acs712_t, que precisa
 * permanecer viva e no mesmo endereço durante o uso.
 */
#pragma once

#include <stdint.h>

#include "current_sensor.h"
#include "driver/gpio.h"
#include "esp_adc/adc_cali.h"
#include "esp_adc/adc_oneshot.h"
#include "esp_err.h"

typedef struct {
    gpio_num_t gpio;             /* precisa ser um pino do ADC1 */
    uint16_t sensitivity_mv_per_a; /* 185 (5 A), 100 (20 A) ou 66 (30 A) */
    uint16_t divider_num;        /* tensão no pino = tensão do sensor * num / den */
    uint16_t divider_den;
} acs712_config_t;

typedef struct {
    acs712_config_t cfg;
    adc_oneshot_unit_handle_t unit;
    adc_channel_t channel;
    adc_cali_handle_t cali;
    int offset_mv; /* tensão no pino com corrente zero, medida no init */
} acs712_t;

/*
 * Configura o canal e mede o offset (corrente zero). Chamar com os motores
 * parados: qualquer corrente nesse momento vira erro de leitura depois.
 * Bloqueia por alguns milissegundos.
 */
esp_err_t acs712_init(acs712_t *dev, adc_oneshot_unit_handle_t unit, const acs712_config_t *cfg);

/* Devolve o current_sensor_t ligado a dev. Não aloca memória. */
current_sensor_t acs712_create(acs712_t *dev);
