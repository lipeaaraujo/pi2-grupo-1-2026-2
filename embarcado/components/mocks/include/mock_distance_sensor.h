/*
 * Sensor de distância falso: implementa distance_sensor_t sem hardware.
 *
 * Devolve o valor que estiver em `distance_mm`, permitindo simular o
 * oponente em qualquer posição antes de existir o driver real.
 *
 * Os campos da struct são públicos de propósito: altere-os para montar o
 * cenário desejado.
 * As leituras são síncronas, sem espera, e não consomem o valor configurado.
 * A injeção de erro persiste até error voltar a ESP_OK e preserva a saída.
 * Acesso e alteração dos campos devem ser serializados pelo chamador.
 */
#pragma once

#include <stdint.h>

#include "distance_sensor.h"
#include "esp_err.h"

typedef struct {
    uint16_t distance_mm; /* Milímetros ou DISTANCE_SENSOR_NO_TARGET. */
    uint32_t read_calls;  /* Tentativas, inclusive com erro. */
    esp_err_t error;      /* ESP_OK ou erro persistente devolvido pela leitura. */
} mock_distance_sensor_t;

/*
 * Inicializa sem alvo, com contador zero e error em ESP_OK, e devolve o
 * distance_sensor_t ligado a ele. Não aloca memória.
 * mock deve ser não nulo e permanecer vivo no mesmo endereço durante o uso.
 * Chamar create novamente reinicia o estado, inclusive para cópias da
 * interface que apontem para esse mesmo mock; não reinicializar durante uma chamada.
 */
distance_sensor_t mock_distance_sensor_create(mock_distance_sensor_t *mock);
