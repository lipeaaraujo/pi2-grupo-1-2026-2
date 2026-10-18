#include "strategy.h"

#include <stddef.h>

#include "distance_sensor.h"

enum {
    DIST_LEFT = 0,
    DIST_FRONT = 1,
    DIST_RIGHT = 2
};
#define DISTANCE_MAX_AGE_MS 200 /* leitura mais velha que isso = sem alvo */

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
static bool reposiciona(strategy_t *s, const strategy_input_t *in, strategy_cmd_t *out) { return false; } // TODO ticket 10

/* BUSCA — valores iniciais, calibrar na arena */
#define SEARCH_SPEED       40   /* giro no lugar */
#define SEARCH_TIMEOUT_MS  2000 /* tempo girando antes de ir para o polígono */
#define POLY_SPEED         50
#define POLY_FORWARD_MS    400
#define POLY_TURN_MS       250

/* Busca (ticket 08): comportamento padrão da luta.
 * 1. Giro no lugar varrendo a arena com os sensores de distância.
 * 2. Busca em polígono: alterna avanço e giro, mudando de posição na arena. */
static bool busca(strategy_t *s, const strategy_input_t *in, strategy_cmd_t *out)
{
    /*A busca está começando */
    if (s->state != ST_BUSCA) {
        s->busca.started_ms = in->now_ms;
        s->busca.poly_forward = false;
        s->busca.phase_until_ms = 0; /* 1ª troca do polígono vira "avançar" */
    }

    if (in->now_ms - s->busca.started_ms < SEARCH_TIMEOUT_MS) {
        /* Fase 1: giro no lugar */
        out->left  =  SEARCH_SPEED;
        out->right = -SEARCH_SPEED;
    } else {
        /* Fase 2: busca em polígono */
        if (in->now_ms >= s->busca.phase_until_ms) { /* troca de passo */
            s->busca.poly_forward = !s->busca.poly_forward;
            s->busca.phase_until_ms = in->now_ms +
                (s->busca.poly_forward ? POLY_FORWARD_MS : POLY_TURN_MS);
        }

        if (s->busca.poly_forward) {
            out->left  = POLY_SPEED;
            out->right = POLY_SPEED;
        } else {
            out->left  =  POLY_SPEED;
            out->right = -POLY_SPEED;
        }
    }

    return true;
}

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