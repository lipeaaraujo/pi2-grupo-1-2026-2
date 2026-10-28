/*
 * Comunicação interna entre partes do sistema.
 *
 * Responsabilidades: encapsular os mecanismos do FreeRTOS usados
 * para troca de mensagens entre tasks:
 * - mailboxes (filas de tamanho 1, sobrescritas a cada publicação): última leitura
 *   de borda e última leitura de distância, consumidas pela task de controle;
 * - event groups: estados globais (largada);
 * - mutex: sincronização de acesso a periféricos compartilhados (ex.: I2C / multiplexador).
 *
 */
#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "esp_err.h"

/* Índices dos sensores de distância. Canais do mux: ver BOARD_DIST_*_MUX_CANAL em board.h. */
typedef enum {
    DIST_FRONT,       /* S1, frente */
    DIST_FRONT_LEFT,  /* S2, frente-esquerda */
    DIST_FRONT_RIGHT, /* S3, frente-direita */
    DIST_LEFT,        /* S4, lateral esquerda (90°) */
    DIST_RIGHT,       /* S5, lateral direita (90°) */
    EVENTS_DISTANCE_SENSOR_COUNT
} events_distance_idx_t;

#define EVENTS_BOUNDARY_SENSOR_COUNT 4

/* Estados da Luta (EventGroup) */
#define EVENTS_FIGHT_BIT_START_TRIGGER    (1 << 0) /* Largada*/

/* Leitura dos sensores de borda, publicada pela task de borda. */
typedef struct {
    bool on_boundary[EVENTS_BOUNDARY_SENSOR_COUNT]; /* true = sensor sobre a linha branca */
    bool valid[EVENTS_BOUNDARY_SENSOR_COUNT];       /* false = a leitura desse sensor falhou */
    uint32_t timestamp_ms;                          /* momento da leitura */
} events_boundary_data_t;

/* Leitura dos sensores de distância, publicada pela task de distância. */
typedef struct {
    uint16_t distance_mm[EVENTS_DISTANCE_SENSOR_COUNT]; /* DISTANCE_SENSOR_NO_TARGET = nada à vista */
    bool valid[EVENTS_DISTANCE_SENSOR_COUNT];
    uint32_t timestamp_ms;
} events_distance_data_t;

/* Cria os canais de comunicação. Chamar antes de criar as tasks. */
esp_err_t events_init(void);

/* Publica a leitura de borda. Sobrescreve a anterior e nunca bloqueia. */
esp_err_t events_publish_boundary(const events_boundary_data_t *data);

/* Espera uma leitura de borda nova (consome). ESP_ERR_TIMEOUT se nada chegar no prazo. */
esp_err_t events_wait_boundary(events_boundary_data_t *data, uint32_t timeout_ms);

/* Publica a leitura de distância. Sobrescreve a anterior e nunca bloqueia. */
esp_err_t events_publish_distance(const events_distance_data_t *data);

/* Copia a última leitura de distância SEM consumir e SEM esperar.
 * ESP_ERR_NOT_FOUND se nada foi publicado ainda. */
esp_err_t events_peek_distance(events_distance_data_t *data);

/* Sinaliza bits de estado da luta no EventGroup. */
esp_err_t events_set_fight_bits(uint32_t bits);

/* Limpa bits de estado da luta no EventGroup. */
esp_err_t events_clear_fight_bits(uint32_t bits);

/* Lê o valor atual dos bits de estado da luta. */
uint32_t events_get_fight_bits(void);

/* Aguarda bits específicos do EventGroup. Retorna os bits ativos em bits_out. */
esp_err_t events_wait_fight_bits(uint32_t bits_to_wait_for,
                                bool clear_on_exit,
                                bool wait_for_all,
                                uint32_t timeout_ms,
                                uint32_t *bits_out);

/* Proteção de exclusão mútua para recursos compartilhados como o multiplexador I2C. */
esp_err_t events_i2c_mutex_take(uint32_t timeout_ms);
esp_err_t events_i2c_mutex_give(void);
