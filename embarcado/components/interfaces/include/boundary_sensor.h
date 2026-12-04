/*
 * Contrato de sensor de borda (linha branca do dohyo).
 *
 * Um driver concreto (ex.: refletivo IR via ADC ou digital) deve preencher
 * esta struct. Cada sensor físico é uma instância própria, diferenciada
 * pelo ctx.
 *
 * Não colocar aqui limiares de calibração nem detalhes de pinagem.
 *
 * Precondições: sensor, ctx, callback e ponteiro de saída devem ser válidos.
 * O chamador mantém o ctx vivo e no mesmo endereço durante o uso; copiar
 * boundary_sensor_t não copia esse estado nem transfere sua propriedade.
 * Chamadas devem ser serializadas pelo chamador, em contexto de task
 * (não em ISR). O driver deve documentar seu tempo máximo de bloqueio.
 */
#pragma once

#include <stdbool.h>

#include "esp_err.h"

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

static inline esp_err_t boundary_sensor_is_on_boundary(const boundary_sensor_t *sensor, bool *on_boundary)
{
    return sensor->is_on_boundary(sensor->ctx, on_boundary);
}
