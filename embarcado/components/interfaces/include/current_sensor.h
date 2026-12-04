/*
 * Contrato de sensor de corrente (ex.: corrente de um motor).
 *
 * Um driver concreto (Hall, shunt...) deve preencher esta struct. Cada
 * sensor físico é uma instância própria, diferenciada pelo ctx.
 *
 * Não colocar aqui detalhes de ADC, pinagem ou do modelo do sensor.
 *
 * Precondições: as mesmas de distance_sensor_t (ctx vivo e no mesmo
 * endereço, chamadas serializadas pelo chamador, fora de ISR). O driver deve
 * documentar seu tempo máximo de bloqueio.
 */
#pragma once

#include <stdint.h>

#include "esp_err.h"

typedef struct {
    /*
     * Lê a corrente em miliampères. Sensores bidirecionais devolvem valor
     * negativo quando a corrente inverte (ex.: motor em ré).
     * Em qualquer erro, retorna o código do driver e não altera o valor
     * apontado por current_ma.
     */
    esp_err_t (*read_ma)(void *ctx, int32_t *current_ma);

    /* Estado do driver concreto, repassado a cada função. */
    void *ctx;
} current_sensor_t;

static inline esp_err_t current_sensor_read_ma(const current_sensor_t *sensor, int32_t *current_ma)
{
    return sensor->read_ma(sensor->ctx, current_ma);
}
