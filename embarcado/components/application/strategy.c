#include "strategy.h"

#include <stddef.h>

#include "distance_sensor.h"

enum {
   DIST_LEFT = 0,
   DIST_FRONT = 1,
   DIST_RIGHT = 2
};
#define DISTANCE_MAX_AGE_MS 200 /* leitura mais velha que isso = sem alvo */
/* REPOSICIONA: valores iniciais, a calibrar na arena com o robô montado. */
#define SIDE_RANGE_MM 500
#define TURN_SPEED 50

/* Borda: ordem dos índices = BOARD_BORDA_*_GPIO em board.h (frente, trás, esquerda, direita).
 * TODO confirmar com o time se os sensores laterais contam como frente ou trás. Valores provisórios. */
static const bool BOUNDARY_IS_FRONT[EVENTS_BOUNDARY_SENSOR_COUNT] = { true, false, false, false };

/* -1 = lado esquerdo, 0 = centro, +1 = lado direito */
static const int BOUNDARY_SIDE[EVENTS_BOUNDARY_SENSOR_COUNT] = { 0, 0, -1, +1 };

static bool boundary_hit(const strategy_input_t *in, int i)
{
    return in->boundary->valid[i] && in->boundary->on_boundary[i]; /* falha ≠ "sem borda": ignora */
}

static bool boundary_front_hit(const strategy_input_t *in)
{
    for (int i = 0; i < EVENTS_BOUNDARY_SENSOR_COUNT; i++) {
        if (BOUNDARY_IS_FRONT[i] && boundary_hit(in, i)) {
            return true;
        }
    }
    return false;
}

static bool boundary_rear_hit(const strategy_input_t *in)
{
    for (int i = 0; i < EVENTS_BOUNDARY_SENSOR_COUNT; i++) {
        if (!BOUNDARY_IS_FRONT[i] && boundary_hit(in, i)) {
            return true;
        }
    }
    return false;
}

/* Distância do sensor idx, ou DISTANCE_SENSOR_NO_TARGET se: sem leitura, inválida ou velha. */
static uint16_t distance_mm(const strategy_input_t *in, int idx)
{
    const events_distance_data_t *d = in->distance;
    if (d == NULL || !d->valid[idx] || in->now_ms - d->timestamp_ms > DISTANCE_MAX_AGE_MS) {
        return DISTANCE_SENSOR_NO_TARGET;
    }
    return d->distance_mm[idx];
}

typedef bool (*behavior_fn)(strategy_t *s, const strategy_input_t *in, strategy_cmd_t *out);

static bool fuga(strategy_t *s, const strategy_input_t *in, strategy_cmd_t *out)        { return false; } // TODO ticket 07
static bool ataque(strategy_t *s, const strategy_input_t *in, strategy_cmd_t *out)      { return false; } // TODO ticket 09
static bool reposiciona(strategy_t *s, const strategy_input_t *in, strategy_cmd_t *out)
{
    (void)s;
    uint16_t left = distance_mm(in, DIST_LEFT);
    uint16_t right = distance_mm(in, DIST_RIGHT);

    if (left >= SIDE_RANGE_MM && right >= SIDE_RANGE_MM) {
        return false;
    }

    *out = left < right
        ? (strategy_cmd_t){ -TURN_SPEED, TURN_SPEED }
        : (strategy_cmd_t){ TURN_SPEED, -TURN_SPEED };
    return true;
}
static bool busca(strategy_t *s, const strategy_input_t *in, strategy_cmd_t *out)       { return false; } // TODO ticket 08

static const struct {
    strategy_state_t state;
    behavior_fn fn;
} BEHAVIORS[] = {
    { ST_FUGA, fuga },
    { ST_ATAQUE, ataque },
    { ST_REPOSICIONA, reposiciona },
    { ST_BUSCA, busca },
};

void strategy_init(strategy_t *s)
{
    *s = (strategy_t){ .state = ST_PARADO };
}

strategy_cmd_t strategy_step(strategy_t *s, const strategy_input_t *in)
{
    strategy_cmd_t cmd = { 0, 0 };
    for (size_t i = 0; i < sizeof(BEHAVIORS) / sizeof(BEHAVIORS[0]); i++) {
        if (BEHAVIORS[i].fn(s, in, &cmd)) {
            s->state = BEHAVIORS[i].state;
            return cmd;
        }
    }
    s->state = ST_PARADO;
    return cmd;
}
