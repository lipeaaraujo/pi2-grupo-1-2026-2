/*
 * Sensor de distância falso: implementa distance_sensor_t sem hardware.
 *
 * Devolve o valor que estiver em `distance_mm`, permitindo simular o
 * oponente em qualquer posição antes de existir o driver real.
 *
 * Os campos da struct são públicos de propósito: altere-os para montar o
 * cenário desejado.
 */
#pragma once

#include <stdint.h>

#include "distance_sensor.h"
#include "esp_err.h"

typedef struct {
    uint16_t distance_mm; 
    uint32_t read_calls; 
    esp_err_t error;      
} mock_distance_sensor_t;

/*
 * Zera o estado do mock (começa sem nada detectado) e devolve o
 * distance_sensor_t ligado a ele.
 * O mock precisa continuar existindo enquanto o sensor for usado.
 */
distance_sensor_t mock_distance_sensor_create(mock_distance_sensor_t *mock);
