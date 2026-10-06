/*
 * Driver do sensor de distância VL53L1X (ToF).
 *
 * Os três sensores ficam atrás do multiplexador TCA9548A, todos no
 * endereço 0x29. Cada sensor é identificado pelo canal do multiplexador.
 */
#pragma once

#include <limits.h>
#include <stdint.h>

#include "vl53l1x.h"

/* Índices do vetor retornado por sensor_distancia_iniciar_sensores(). */
#define SENSOR_DISTANCIA_ESQUERDO 0
#define SENSOR_DISTANCIA_FRONTAL 1
#define SENSOR_DISTANCIA_DIREITO 2
#define SENSOR_DISTANCIA_QUANTIDADE 3

/* Retorno de leitura quando nenhuma amostra foi válida. */
#define SENSOR_DISTANCIA_SEM_LEITURA UINT_MAX

typedef struct
{
    vl53l1x_t *configuracao;
    int modo_de_distancia;
    uint8_t canal_mux;
} sensor_distancia_t;

sensor_distancia_t sensor_distancia_iniciar_sensor(uint8_t canal_mux);
sensor_distancia_t* sensor_distancia_iniciar_sensores(void);
int sensor_distancia_definir_modo_de_distancia(sensor_distancia_t *sensor, int modo);
int sensor_distancia_iniciar_leitura(sensor_distancia_t *sensores, unsigned int n);
unsigned int sensor_distancia_ler_filtrado(sensor_distancia_t *sensor, int n_amostras);
unsigned int sensor_distancia_ler(sensor_distancia_t *sensor);
int sensor_distancia_parar_leitura(sensor_distancia_t *sensores, unsigned int n);
void sensor_distancia_liberar(sensor_distancia_t *sensores, unsigned int n);
