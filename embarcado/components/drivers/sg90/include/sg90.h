/*
 * Driver do servo Tower Pro SG-90.
 *
 * Implementa servo_t. PWM via LEDC a 50 Hz, 14 bits (~1,22 us por passo).
 * Ângulo 0..180 mapeado linearmente em min_us..max_us (calibrar em bancada:
 * datasheet diz 1000..2000 us, clones costumam ir de ~500 a ~2400 us).
 *
 * O timer precisa ser exclusivo: 50 Hz não é compatível com outros PWMs.
 * sg90_t precisa permanecer viva e no mesmo endereço durante o uso.
 */
#pragma once

#include <stdint.h>

#include "driver/gpio.h"
#include "driver/ledc.h"
#include "esp_err.h"
#include "servo.h"

typedef struct {
    gpio_num_t gpio;
    ledc_channel_t channel;
    ledc_timer_t timer;
    uint16_t min_us;    /* pulso em 0° */
    uint16_t max_us;    /* pulso em 180° */
    uint8_t initial_deg; /* posição comandada já na inicialização */
} sg90_config_t;

typedef struct {
    sg90_config_t cfg;
} sg90_t;

/* Configura LEDC e já gera o pulso de initial_deg (o servo pula para lá ao ligar). */
esp_err_t sg90_init(sg90_t *dev, const sg90_config_t *cfg);

/* Devolve a interface servo_t ligada a dev. dev deve continuar vivo (static). */
servo_t sg90_servo_create(sg90_t *dev);
