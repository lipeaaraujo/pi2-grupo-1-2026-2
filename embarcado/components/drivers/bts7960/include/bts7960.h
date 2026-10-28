/*
 * Driver das duas pontes H BTS7960 (motor esquerdo e direito).
 *
 * Implementa motor_t. PWM via LEDC a 20 kHz, 10 bits.
 * stop() e velocidade 0 = frenagem (ver comentário no .c).
 *
 * bts7960_t precisa permanecer viva e no mesmo endereço durante o uso.
 */
#pragma once

#include <stdbool.h>

#include "driver/gpio.h"
#include "driver/ledc.h"
#include "esp_err.h"
#include "motor.h"

/* Uma ponte H = um motor. */
typedef struct {
    gpio_num_t rpwm_gpio;
    gpio_num_t lpwm_gpio;
    gpio_num_t r_en_gpio;
    gpio_num_t l_en_gpio;
    ledc_channel_t rpwm_channel;
    ledc_channel_t lpwm_channel;
    bool invert; /* true se o motor foi montado espelhado e "frente" sai ao contrário */
} bts7960_side_config_t;

typedef struct {
    bts7960_side_config_t left;
    bts7960_side_config_t right;
    ledc_timer_t timer; /* um timer LEDC para os 4 canais */
} bts7960_config_t;

typedef struct {
    bts7960_config_t cfg;
} bts7960_t;

/* Configura LEDC e GPIOs, habilita as pontes e deixa os motores parados. */
esp_err_t bts7960_init(bts7960_t *dev, const bts7960_config_t *cfg);

/* Devolve a interface motor_t ligada a dev. dev deve continuar vivo (static). Não aloca memória. */
motor_t bts7960_motor_create(bts7960_t *dev);
