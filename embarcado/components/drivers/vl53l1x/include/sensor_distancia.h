/*
 * Driver do sensor de distância VL53L1X (ToF).
 */
#pragma once

#include "vl53l1x.h"

typedef struct
{
    vl53l1x_t *configuracao;
    int modo_de_distancia;
} sensor_distancia_t;

sensor_distancia_t sensor_distancia_iniciar_sensor(int sda_gpio, int scl_gpio, int endereco_i2c_sensor);
sensor_distancia_t* sensor_distancia_iniciar_sensores(void);
int sensor_distancia_definir_modo_de_distancia(sensor_distancia_t *sensor, int modo);
int sensor_distancia_iniciar_leitura(sensor_distancia_t *sensores, unsigned int n);
unsigned int sensor_distancia_ler_filtrado(sensor_distancia_t *sensor, int n_amostras);
unsigned int sensor_distancia_ler(sensor_distancia_t *sensor);
int sensor_distancia_parar_leitura(sensor_distancia_t *sensores, unsigned int n);
void sensor_distancia_liberar(sensor_distancia_t *sensores, unsigned int n);
