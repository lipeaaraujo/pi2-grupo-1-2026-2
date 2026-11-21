#include "speed_ramp.h"

/* Aproxima cur de target em no máximo max_step. */
static int toward(int cur, int target, int max_step)
{
    if (target > cur + max_step) {
        return cur + max_step;
    }
    if (target < cur - max_step) {
        return cur - max_step;
    }
    return target;
}

void speed_ramp_reset(speed_ramp_t *r, int left, int right, uint32_t now_ms)
{
    r->current = (strategy_cmd_t){ left, right };
    r->last_ms = now_ms;
}

strategy_cmd_t speed_ramp_step(speed_ramp_t *r, strategy_cmd_t target, uint32_t now_ms)
{
    /* Guarda o resto da divisão em last_ms para não perder passos com loop rápido. */
    int steps = (int)((now_ms - r->last_ms) / SPEED_RAMP_MS_PER_PCT);
    r->last_ms += (uint32_t)steps * SPEED_RAMP_MS_PER_PCT;
    r->current.left = toward(r->current.left, target.left, steps);
    r->current.right = toward(r->current.right, target.right, steps);
    return r->current;
}
