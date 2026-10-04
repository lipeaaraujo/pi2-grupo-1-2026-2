/*
 * Contrato de sensor de borda (linha branca do dohyo).
 *
 * Um driver concreto (ex.: refletivo IR via ADC ou digital) deve preencher
 * esta struct. Cada sensor físico é uma instância própria, diferenciada
 * pelo ctx.
 *
 * Não colocar aqui limiares de calibração nem detalhes de pinagem.
 */
#pragma once

#include <stdbool.h>

#include "esp_err.h"

typedef struct {
    /* Indica se o sensor está sobre a borda. */
    esp_err_t (*is_on_boundary)(void *ctx, bool *on_boundary);

    /* Estado do driver concreto, repassado a cada função. */
    void *ctx;
} boundary_sensor_t;

static inline esp_err_t boundary_sensor_is_on_boundary(const boundary_sensor_t *sensor, bool *on_boundary)
{
    return sensor->is_on_boundary(sensor->ctx, on_boundary);
}
