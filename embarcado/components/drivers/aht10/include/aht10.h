/*
 * Driver do sensor de temperatura e umidade AHT10 (I2C).
 *
 * Implementa temperature_sensor_t. Fica direto no barramento I2C do board,
 * fora do TCA9548A: endereço 0x38 (ou 0x39 com o pino ADDR em nível alto),
 * que não conflita com o multiplexador (0x70) nem com os VL53L1X (0x29).
 * Como não troca o canal do mux, pode ser lido por outra task sem atrapalhar
 * a leitura dos sensores de distância.
 *
 * Cada sensor físico é uma instância própria de aht10_t, que precisa
 * permanecer viva e no mesmo endereço durante o uso.
 */
#pragma once

#include <stdint.h>

#include "driver/i2c_master.h"
#include "esp_err.h"
#include "temperature_sensor.h"

typedef struct {
    i2c_master_dev_handle_t dev;
    uint8_t addr;
    float humidity_pct; /* umidade da última leitura com sucesso */
} aht10_t;

/* Reinicia e calibra o sensor e dispara a primeira medição. Bloqueia ~50 ms. */
esp_err_t aht10_init(aht10_t *s, i2c_master_bus_handle_t bus, uint8_t addr);

/* Devolve o temperature_sensor_t ligado a s. Não aloca memória. */
temperature_sensor_t aht10_create(aht10_t *s);
