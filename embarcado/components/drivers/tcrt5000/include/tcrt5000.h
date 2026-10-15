/*
 * Driver do sensor de borda TCRT5000 (saída digital DO).
 *
 * Implementa boundary_sensor_t. Cada sensor físico é uma instância própria
 * de tcrt5000_t, que precisa permanecer viva e no mesmo endereço durante o uso.
 *
 * O limiar preto/branco é ajustado no potenciômetro do módulo; o software só
 * compara o nível do pino com white_level.
 */
#pragma once

#include "boundary_sensor.h"
#include "driver/gpio.h"
#include "esp_err.h"

typedef struct {
    gpio_num_t gpio;
    int white_level; /* Nível (0 ou 1) que o módulo entrega sobre o branco. */
} tcrt5000_t;

/*
 * Configura o pino como entrada, sem pull interno e sem interrupção.
 * Retorna ESP_ERR_INVALID_ARG se white_level não for 0 ou 1.
 */
esp_err_t tcrt5000_init(tcrt5000_t *dev, gpio_num_t gpio, int white_level);

/* Devolve o boundary_sensor_t ligado a dev. Não aloca memória. */
boundary_sensor_t tcrt5000_create(tcrt5000_t *dev);
