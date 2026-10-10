#pragma once
#include <stdbool.h>
#include "events.h"
#include <stdint.h>
typedef enum {
    ST_PARADO,
    ST_FUGA,
    ST_ATAQUE,
    ST_REPOSICIONA,
    ST_BUSCA
} strategy_state_t;

typedef struct {
    int left, right;
} strategy_cmd_t;

typedef struct {
    const events_boundary_data_t *boundary;
    const events_distance_data_t *distance;
    uint32_t now_ms;
} strategy_input_t;

typedef struct {
    strategy_state_t state;
} strategy_t;

void strategy_init(strategy_t *s);
strategy_cmd_t strategy_step(strategy_t *s, const strategy_input_t *in);
