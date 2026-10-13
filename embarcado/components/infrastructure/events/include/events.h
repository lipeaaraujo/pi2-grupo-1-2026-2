/*
 * Comunicação interna entre partes do sistema.
 *
 * Responsabilidades: encapsular os mecanismos do FreeRTOS usados
 * para troca de mensagens entre tasks:
 * - queues: leituras consolidadas de sensores para a task de controle;
 * - event groups: estados globais (largada, fim dos 5s, parada de emergência);
 * - mutex: sincronização de acesso a periféricos compartilhados (ex.: I2C / multiplexador).
 *
 */
#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "esp_err.h"

#define EVENTS_DISTANCE_SENSOR_COUNT 3
#define EVENTS_BOUNDARY_SENSOR_COUNT 5

/* Estados da Luta (EventGroup) */
#define EVENTS_FIGHT_BIT_START_TRIGGER    (1 << 0) /* Largada*/

/* Pacote de dados enviado da task de sensores para a task de controle */
typedef struct {
    bool     on_boundary[EVENTS_BOUNDARY_SENSOR_COUNT];
    bool valid[EVENTS_BOUNDARY_SENSOR_COUNT];
    uint32_t timestamp_ms;
} events_boundary_data_t;

typedef struct {
    uint16_t distance[EVENTS_DISTANCE_SENSOR_COUNT];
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
