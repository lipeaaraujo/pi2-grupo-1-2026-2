/*
 * Driver do sensor de distância VL53L1X (ToF).
 *
 * Implementa distance_sensor_t. Os sensores ficam atrás do multiplexador
 * TCA9548A, todos no endereço 0x29; cada um é identificado pelo canal do mux.
 * Cada sensor físico é uma instância própria de vl53l1x_dist_t, que precisa
 * permanecer viva e no mesmo endereço durante o uso.
 *
 * Modo curto fixo (~1,3 m), medição contínua a cada ~20 ms.
 */
#pragma once

#include <stdint.h>

#include "distance_sensor.h"
#include "driver/i2c_master.h"
#include "esp_err.h"
#include "vl53l1x.h"

typedef struct {
    vl53l1x_t dev;
    uint8_t canal_mux;
} vl53l1x_dist_t;

/* Seleciona o canal, inicializa o sensor, configura o modo curto e inicia a medição contínua. */
esp_err_t vl53l1x_dist_init(vl53l1x_dist_t *s, i2c_master_bus_handle_t bus, uint8_t canal_mux);

/* Devolve o distance_sensor_t ligado a s. Não aloca memória. */
distance_sensor_t vl53l1x_dist_create(vl53l1x_dist_t *s);
