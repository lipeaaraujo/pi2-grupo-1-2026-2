/* API mínima para o sim.py chamar strategy_step() via ctypes sem espelhar structs em Python. */
#include <stddef.h>

#include "distance_sensor.h"
#include "strategy.h"

size_t sim_strategy_size(void) { return sizeof(strategy_t); }

/* Retorna o estado (strategy_state_t) e escreve (left, right) em out. has_dist = 0 → ainda sem leitura. */
int sim_step(strategy_t *s, const bool on[EVENTS_BOUNDARY_SENSOR_COUNT],
             const uint16_t dist[EVENTS_DISTANCE_SENSOR_COUNT], uint32_t dist_ts, int has_dist, uint32_t now,
             int out[2])
{
    events_boundary_data_t b = { .timestamp_ms = now };
    for (int i = 0; i < EVENTS_BOUNDARY_SENSOR_COUNT; i++) {
        b.on_boundary[i] = on[i];
        b.valid[i] = true;
    }
    events_distance_data_t d = { .timestamp_ms = dist_ts };
    for (int i = 0; i < EVENTS_DISTANCE_SENSOR_COUNT; i++) {
        d.distance_mm[i] = dist[i];
        d.valid[i] = true;
    }
    strategy_input_t in = { &b, has_dist ? &d : NULL, now };
    strategy_cmd_t c = strategy_step(s, &in);
    out[0] = c.left;
    out[1] = c.right;
    return s->state;
}
