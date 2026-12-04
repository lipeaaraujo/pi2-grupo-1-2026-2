/*
 * Comunicação interna entre partes do sistema.
 *
 * Responsabilidades: encapsular os mecanismos do FreeRTOS usados
 * para troca de mensagens entre tasks:
 * mailboxes (filas de tamanho 1, sobrescritas a cada publicação) com a última
 * leitura de borda e a última leitura de distância, consumidas pela task de controle;
 * e, para o painel de log, o último status do controle e a última leitura de
 * corrente/temperatura (só copiadas, nunca consumidas).
 *
 */
#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "esp_err.h"

/* Índices dos sensores de distância. Canais do mux: ver BOARD_DIST_*_MUX_CANAL em board.h. */
typedef enum {
    DIST_FRONT, /* frente */
    DIST_LEFT,  /* lateral esquerda */
    DIST_RIGHT, /* lateral direita */
    EVENTS_DISTANCE_SENSOR_COUNT
} events_distance_idx_t;

#define EVENTS_BOUNDARY_SENSOR_COUNT 4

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

/* Fase da task de controle. */
typedef enum {
    EVENTS_PHASE_WAIT,  /* espera obrigatória antes de se mover */
    EVENTS_PHASE_FIGHT, /* luta: a estratégia está no controle */
} events_control_phase_t;

/* Status da task de controle, publicado a cada ciclo para o painel de log. */
typedef struct {
    events_control_phase_t phase;
    uint8_t strategy_state;    /* strategy_state_t (strategy.h); nome em strategy_state_name() */
    int8_t cmd_left, cmd_right;     /* comando da estratégia (-100..100) */
    int8_t motor_left, motor_right; /* comando enviado aos motores, após a rampa */
    events_boundary_data_t boundary; /* leitura de borda usada nesta decisão */
    uint32_t motor_errors;     /* falhas em motor_set_speed desde o boot */
    uint32_t timestamp_ms;
} events_control_status_t;

/* Índices dos sensores de corrente. Pinos: ver BOARD_ACS712_*_GPIO em board.h. */
typedef enum {
    CURRENT_MOTOR_LEFT,
    CURRENT_MOTOR_RIGHT,
    EVENTS_CURRENT_SENSOR_COUNT
} events_current_idx_t;

/* Quantidade de sensores de temperatura. Endereços: ver BOARD_AHT10_*_ADDR em board.h. */
#define EVENTS_TEMPERATURE_SENSOR_COUNT 1

/* Leitura de corrente e temperatura, publicada pela task de telemetria. */
typedef struct {
    int32_t current_ma[EVENTS_CURRENT_SENSOR_COUNT];      /* última leitura (negativo = ré) */
    int32_t current_peak_ma[EVENTS_CURRENT_SENSOR_COUNT]; /* maior |corrente| na última janela */
    bool current_valid[EVENTS_CURRENT_SENSOR_COUNT];
    float temperature_c[EVENTS_TEMPERATURE_SENSOR_COUNT];
    bool temperature_valid[EVENTS_TEMPERATURE_SENSOR_COUNT];
    uint32_t timestamp_ms;
} events_health_data_t;

/* Publica o status do controle. Sobrescreve o anterior e nunca bloqueia. */
esp_err_t events_publish_control_status(const events_control_status_t *data);

/* Copia o último status do controle SEM consumir e SEM esperar.
 * ESP_ERR_NOT_FOUND se nada foi publicado ainda. */
esp_err_t events_peek_control_status(events_control_status_t *data);

/* Publica a leitura de corrente/temperatura. Sobrescreve a anterior e nunca bloqueia. */
esp_err_t events_publish_health(const events_health_data_t *data);

/* Copia a última leitura de corrente/temperatura SEM consumir e SEM esperar.
 * ESP_ERR_NOT_FOUND se nada foi publicado ainda. */
esp_err_t events_peek_health(events_health_data_t *data);
