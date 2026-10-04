/*
 * Sensor de borda falso: implementa boundary_sensor_t sem hardware.
 *
 * Devolve o valor que estiver em `on_boundary`, permitindo simular o robô
 * chegando à linha branca antes de existir o driver real.
 *
 * Os campos da struct são públicos de propósito: altere-os para montar o
 * cenário desejado.
 */
#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "boundary_sensor.h"
#include "esp_err.h"

typedef struct {
    bool on_boundary;    
    uint32_t read_calls; 
    esp_err_t error;     
} mock_boundary_sensor_t;

/*
 * Zera o estado do mock (começa fora da borda) e devolve o
 * boundary_sensor_t ligado a ele.
 * O mock precisa continuar existindo enquanto o sensor for usado.
 */
boundary_sensor_t mock_boundary_sensor_create(mock_boundary_sensor_t *mock);
