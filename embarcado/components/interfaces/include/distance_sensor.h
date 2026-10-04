/*
 * Contrato de sensor de distância (detecção do oponente).
 *
 * Um driver concreto (ultrassônico, ToF, IR...) deve preencher esta struct.
 * Cada sensor físico é uma instância própria, diferenciada pelo ctx.
 *
 * Não colocar aqui detalhes de barramento, pinagem ou do modelo do sensor.
 */
#pragma once

#include <stdint.h>

#include "esp_err.h"

/*
 * Valor devolvido quando o sensor funcionou mas não há nada no alcance.
 * Não é erro: a leitura retorna ESP_OK. Por ser o maior valor possível,
 * comparações do tipo "distância < limiar" continuam corretas.
 */
#define DISTANCE_SENSOR_NO_TARGET UINT16_MAX

typedef struct {
    /*
     * Lê a distância até o objeto mais próximo, em milímetros.
     * Sem objeto no alcance: ESP_OK com DISTANCE_SENSOR_NO_TARGET.
     * Falha de leitura (barramento, timeout): código de erro, e
     * distance_mm não é alterado.
     */
    esp_err_t (*read_mm)(void *ctx, uint16_t *distance_mm);

    /* Estado do driver concreto, repassado a cada função. */
    void *ctx;
} distance_sensor_t;

static inline esp_err_t distance_sensor_read_mm(const distance_sensor_t *sensor, uint16_t *distance_mm)
{
    return sensor->read_mm(sensor->ctx, distance_mm);
}
