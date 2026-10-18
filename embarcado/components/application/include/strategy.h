#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "events.h"

typedef enum {
    ST_PARADO,
    ST_FUGA,
    ST_ATAQUE,
    ST_REPOSICIONA,
    ST_BUSCA
} strategy_state_t;

/* Velocidade de cada motor, -100..100 (ver motor.h). */
typedef struct {
    int left, right;
} strategy_cmd_t;

typedef struct {
    const events_boundary_data_t *boundary;
    const events_distance_data_t *distance; /* NULL = ainda não há leitura */
    uint32_t now_ms;
} strategy_input_t;

typedef struct {
    strategy_state_t state; /* comportamento que venceu no último passo */
    /* Os tickets 07–10 adicionam aqui o estado de cada comportamento (timers etc.). */
    struct {
        uint32_t started_ms;     /* quando a busca começou */
        uint32_t phase_until_ms; /* fim do passo atual do polígono */
        bool poly_forward;       /* true = avançando?, false = continua girando */
    } busca;
} strategy_t;

void strategy_init(strategy_t *s);
strategy_cmd_t strategy_step(strategy_t *s, const strategy_input_t *in);
