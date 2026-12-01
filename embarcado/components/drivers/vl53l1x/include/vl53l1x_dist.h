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

/*
 * Diagnóstico: divide a matriz 16x16 de SPADs em N x N zonas e mede cada uma (ROI 4x4), para ver em que parte do
 * cone está o que o sensor enxerga (chão, lados). Leva ~N*N medições (~1 s) e pausa a medição contínua: não usar
 * na luta. mm[linha][coluna], linha 0 = y alto da matriz; DISTANCE_SENSOR_NO_TARGET = nada. Mesmo contexto de
 * chamada que read_mm (não pode rodar junto com ele).
 */
#define VL53L1X_MATRIZ_N 4
esp_err_t vl53l1x_dist_matriz(vl53l1x_dist_t *s, uint16_t mm[VL53L1X_MATRIZ_N][VL53L1X_MATRIZ_N]);

/* Devolve o distance_sensor_t ligado a s. Não aloca memória. */
distance_sensor_t vl53l1x_dist_create(vl53l1x_dist_t *s);
