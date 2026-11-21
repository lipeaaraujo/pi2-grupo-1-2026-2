/*
 * Contrato de sensor de temperatura (ex.: seção dos motores e da bateria).
 *
 * Um driver concreto deve preencher esta struct. Cada sensor físico é uma
 * instância própria, diferenciada pelo ctx.
 *
 * Não colocar aqui detalhes de barramento, endereço ou do modelo do sensor.
 *
 * Precondições: as mesmas de distance_sensor_t (ctx vivo e no mesmo
 * endereço, chamadas serializadas pelo chamador, fora de ISR). O driver deve
 * documentar seu tempo máximo de bloqueio.
 */
#pragma once

#include "esp_err.h"

typedef struct {
    /*
     * Lê a temperatura em graus Celsius.
     * Em qualquer erro (barramento, medição ainda não pronta, dado inválido),
     * retorna o código do driver e não altera o valor apontado por celsius.
     */
    esp_err_t (*read_celsius)(void *ctx, float *celsius);

    /* Estado do driver concreto, repassado a cada função. */
    void *ctx;
} temperature_sensor_t;

static inline esp_err_t temperature_sensor_read_celsius(const temperature_sensor_t *sensor, float *celsius)
{
    return sensor->read_celsius(sensor->ctx, celsius);
}
