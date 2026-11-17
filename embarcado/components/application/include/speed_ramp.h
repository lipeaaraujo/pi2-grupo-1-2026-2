#pragma once

#include <stdint.h>

#include "strategy.h"

/* Rampa de aceleração: varia no máximo 1% a cada SPEED_RAMP_MS_PER_PCT ms (0 -> 100% em 100 * SPEED_RAMP_MS_PER_PCT
 * ms). Por tempo, não por iteração, para não depender da cadência do loop. Calibrar na arena. */
#define SPEED_RAMP_MS_PER_PCT 1

typedef struct {
    strategy_cmd_t current; /* velocidade aplicada de fato */
    uint32_t last_ms;
} speed_ramp_t;

/* Define a velocidade atual sem rampa (ex.: após um tranco ou uma parada imediata). */
void speed_ramp_reset(speed_ramp_t *r, int left, int right, uint32_t now_ms);

/* Aproxima a velocidade atual de target e a devolve, para ser aplicada ao motor. */
strategy_cmd_t speed_ramp_step(speed_ramp_t *r, strategy_cmd_t target, uint32_t now_ms);
