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
#include "distance_sensor.h"


/* Índices do vetor retornado por sensor_distancia_iniciar_sensores(). */
#define SENSOR_DISTANCIA_ESQUERDO 0
#define SENSOR_DISTANCIA_FRONTAL 1
#define SENSOR_DISTANCIA_DIREITO 2
#define SENSOR_DISTANCIA_QUANTIDADE 3


typedef struct
{
    vl53l1x_t *configuracao;
    int modo_de_distancia;
    uint8_t canal_mux;
} sensor_distancia_t;

/** Inicia um sensor de distância VL53L1X pelo canal do multiplexador.
* Seleciona o canal no TCA9548A e inicializa o VL53L1X (sempre 0x29).
*/
sensor_distancia_t sensor_distancia_iniciar_sensor(uint8_t canal_mux);

/**
* Inicia os 3 sensores de distância VL53L1X já com os argumentos definidos
* Ordem do vetor: [ESQUERDO, FRONTAL, DIREITO].
* Retorna os sensores inicalizados ou NULL se já tiver sido inicializado.
*/
sensor_distancia_t* sensor_distancia_iniciar_sensores(void);

/**Configura modos de distância e inicializa a
* Há 3 modos:
* CURTO (modo 0): lê até ~1.3m.
* MÉDIO (modo 1): lê até ~2.9m em ambientes escuros.
* LONGO (modo 2): lê até ~4m em ambientes escuros.
*
* Não há um modo por padrão, a função é necessária ser chamada.
*
* Retorna 1 em sucesso, 0 caso o modo seja inválido.
*/
int sensor_distancia_definir_modo_de_distancia(sensor_distancia_t *sensor, int modo);

/**
* Começa a leitura de n sensores. Retorna 1 em sucesso, 0 em falha.
*/
int sensor_distancia_iniciar_leitura(sensor_distancia_t *sensores, unsigned int n);

/**
* Lê n amostras de distãncia do sensor e os filtra através de uma média móvel simples. Lê de acordo com as configurações dos modos de distância, mas permite personalizar a quantidade de amostras lidas.
*
* n_amostras: define quantidade de amostras a serem lidas. Isso afetará diretamente a precisão e o tempo de leitura. Quanto maior o número, mais tempo demora e mais preciso é.
*
* No argumento distancia_mm, retorna: a média simples da distância, em milimetros, ou DISTANCE_SENSOR_NO_TARGET se alguma amostra tiver status inválido.
* Em falha de seleção do canal ou de leitura, devolve erro e não altera distancia_mm.
*
*/
esp_err_t sensor_distancia_ler_filtrado(sensor_distancia_t *sensor, int n_amostras, uint16_t* distancia_mm); // é importante manter os valores pre-definidos no modo de distancia

/**
* Lê as amostras que o sensor capturou. Conforme o modo de distância escolhido, filtra n amostras para alcançar sempre cerca de 100ms.
* No argumento distancia_mm, retorna o valor de distância tratado.
*/
esp_err_t sensor_distancia_ler(sensor_distancia_t *sensor, uint16_t* distancia_mm);

/**
*Para a leitura de n sensores. Retorna 1 em sucesso, 0 em falha.
*/
int sensor_distancia_parar_leitura(sensor_distancia_t *sensores, unsigned int n);

/**
*Limpa os n sensores, liberando a memória alocada para eles.
*/
void sensor_distancia_liberar(sensor_distancia_t *sensores, unsigned int n);

/* Devolve a interface distance_sensor_t ligada a sensor. sensor deve continuar vivo. */
distance_sensor_t sensor_distancia_como_interface(sensor_distancia_t *sensor);