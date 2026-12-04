/*
 * Contrato de sensor de distância (detecção do oponente).
 *
 * Um driver concreto (ultrassônico, ToF, IR...) deve preencher esta struct.
 * Cada sensor físico é uma instância própria, diferenciada pelo ctx.
 *
 * Não colocar aqui detalhes de barramento, pinagem ou do modelo do sensor.
 *
 * Precondições: sensor, ctx, callback e ponteiro de saída devem ser válidos.
 * O chamador mantém o ctx vivo e no mesmo endereço durante o uso; copiar
 * distance_sensor_t não copia esse estado nem transfere sua propriedade.
 * Chamadas devem ser serializadas pelo chamador, em contexto de task
 * (não em ISR). O driver deve documentar seu tempo máximo de bloqueio.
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
     * Lê a distância até o objeto mais próximo, em milímetros (0..65534).
     * A faixa física de medição deve ser documentada pelo driver.
     * Sem objeto no alcance: ESP_OK com DISTANCE_SENSOR_NO_TARGET.
     * Em qualquer erro (barramento, timeout, amostra inválida), o valor
     * apontado por distance_mm não é alterado. Ausência de alvo só deve
     * ser indicada quando identificada pelo driver, nunca por falha de leitura.
     */
    esp_err_t (*read_mm)(void *ctx, uint16_t *distance_mm);

    /* Estado do driver concreto, repassado a cada função. */
    void *ctx;
} distance_sensor_t;

static inline esp_err_t distance_sensor_read_mm(const distance_sensor_t *sensor, uint16_t *distance_mm)
{
    return sensor->read_mm(sensor->ctx, distance_mm);
}
