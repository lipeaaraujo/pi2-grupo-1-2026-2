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

/* Busca (ticket 08): comportamento padrão da luta. Só chega aqui quando
 * fuga, ataque e reposiciona não reivindicaram o controle. Gira sobre o
 * próprio eixo e usa os sensores laterais pra girar na direção do
 * oponente quando ele aparece de lado. */
static bool busca(strategy_t *s, const strategy_input_t *in, strategy_cmd_t *out)
{
    (void)s; /* v1 sem memória: sentido padrão fixo */

    uint16_t d_esq = distance_mm(in, DIST_LEFT);
    uint16_t d_dir = distance_mm(in, DIST_RIGHT);

    /* Sentido do giro: oponente à esquerda -> gira pra esquerda;
     * à direita -> pra direita; sem leitura válida -> sentido padrão. */
    int sentido = +1;
    if (d_esq != DISTANCE_SENSOR_NO_TARGET &&
        (d_dir == DISTANCE_SENSOR_NO_TARGET || d_esq < d_dir)) {
        sentido = -1;
    }

    /* Giro sobre o eixo: um motor pra frente, outro pra trás.
     * TODO confirmar no strategy.h o nome dos campos do cmd e no Kconfig
     * a opção de velocidade de busca antes do commit. */
    out->motor_esquerdo =  sentido * CONFIG_ROBOT_VELOCIDADE_BUSCA;
    out->motor_direito  = -sentido * CONFIG_ROBOT_VELOCIDADE_BUSCA;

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