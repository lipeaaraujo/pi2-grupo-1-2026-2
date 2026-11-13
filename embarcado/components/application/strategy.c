#include "strategy.h"

#include <stddef.h>

#include "distance_sensor.h"
#include "motor.h"

#define DISTANCE_MAX_AGE_MS 200 /* leitura mais velha que isso = sem alvo */

/* ATAQUE — valores iniciais, calibrar na arena */
#define PUSH_RANGE_MM   150 /* abaixo disso, empurra com tudo */
#define ATTACK_SPEED    70

/* Constantes FUGA_* (velocidades, tempos, limiar de inimigo perto) ficam em strategy.h. */

static bool boundary_hit(const strategy_input_t *in, int i)
{
    return in->boundary->valid[i] && in->boundary->on_boundary[i]; /* falha ≠ "sem borda": ignora */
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

/* Algum sensor de distância vê o inimigo muito perto (sendo empurrado)?
 * Sensor sem leitura, inválido ou velho → distance_mm devolve NO_TARGET → conta como "longe" (fuga leve). */
static bool inimigo_perto(const strategy_input_t *in)
{
    for (int i = 0; i < EVENTS_DISTANCE_SENSOR_COUNT; i++) {
        if (distance_mm(in, i) < FUGA_INIMIGO_PERTO_MM) {
            return true;
        }
    }
    return false;
}

/* FUGA: borda vista → executa uma manobra por um tempo, mesmo depois que a linha some.
 * - Inimigo perto (desesperada): sempre (re)aplica, mesmo no meio de outra manobra.
 * - Inimigo longe (leve): só inicia se não há manobra ativa; a borda vista durante o giro não reinicia,
 *   senão o giro passaria do ângulo calibrado.
 * Sem encoder/IMU: ângulo do giro = tempo (FUGA_GIRO_*_MS). Anti-horário = (-giro, +giro). */
static bool fuga(strategy_t *s, const strategy_input_t *in, strategy_cmd_t *out)
{
    int borda = -1;
    for (int i = 0; i < EVENTS_BOUNDARY_SENSOR_COUNT && borda < 0; i++) {
        if (boundary_hit(in, i)) {
            borda = i;
        }
    }
    bool ativa = in->now_ms < s->fuga.until_ms;
    const int max = MOTOR_SPEED_MAX, giro = FUGA_GIRO_SPEED, avanco = FUGA_AVANCO_SPEED;

    if (borda >= 0 && inimigo_perto(in)) {
        switch (borda) {
        case BORDA_FRENTE:   s->fuga.cmd = (strategy_cmd_t){ -max, -max };   break; /* ré total */
        case BORDA_TRAS:     s->fuga.cmd = (strategy_cmd_t){ max, max };     break; /* frente total */
        case BORDA_ESQUERDA: s->fuga.cmd = (strategy_cmd_t){ max, max / 2 }; break;
        case BORDA_DIREITA:  s->fuga.cmd = (strategy_cmd_t){ max / 2, max }; break;
        }
        s->fuga.until_ms = in->now_ms + FUGA_DESESPERADA_MS;
    } else if (borda >= 0 && !ativa) {
        uint32_t ms = 0;
        switch (borda) {
        case BORDA_FRENTE:   s->fuga.cmd = (strategy_cmd_t){ -giro, giro };    ms = FUGA_GIRO_135_MS; break; /* anti-horário */
        case BORDA_TRAS:     s->fuga.cmd = (strategy_cmd_t){ avanco, avanco }; ms = FUGA_AVANCO_MS;   break; /* reto */
        case BORDA_ESQUERDA: s->fuga.cmd = (strategy_cmd_t){ giro, -giro };    ms = FUGA_GIRO_90_MS;  break; /* horário: para longe da borda */
        case BORDA_DIREITA:  s->fuga.cmd = (strategy_cmd_t){ -giro, giro };    ms = FUGA_GIRO_90_MS;  break; /* anti-horário */
        }
        s->fuga.until_ms = in->now_ms + ms;
    } else if (!ativa) {
        return false;
    }
    *out = s->fuga.cmd;
    return true;
}

/* REPOSICIONA: inimigo colado em uma lateral (≤ REPOSICIONA_EMPURRADO_MM) = robô sendo empurrado de lado.
 * Gira no lugar para o lado do inimigo, contra o empurrão; quando ele entra no sensor da frente, o ATAQUE
 * (prioridade maior) assume e empurra. Os dois lados colados: gira para o mais próximo; empate gira à direita,
 * como a busca. Constantes REPOSICIONA_* em strategy.h. */
static bool reposiciona(strategy_t *s, const strategy_input_t *in, strategy_cmd_t *out)
{
    (void)s;
    uint16_t left = distance_mm(in, DIST_LEFT);
    uint16_t right = distance_mm(in, DIST_RIGHT);
    if (left > REPOSICIONA_EMPURRADO_MM && right > REPOSICIONA_EMPURRADO_MM) {
        return false;
    }

    int direction = left < right ? -1 : +1; /* -1 = anti-horário (esquerda) */
    *out = (strategy_cmd_t){ direction * REPOSICIONA_GIRO_SPEED, -direction * REPOSICIONA_GIRO_SPEED };
    return true;
}

/* BUSCA — valores iniciais, calibrar na arena */
#define SEARCH_SPEED       40   /* giro no lugar */
#define DISTANCE_DETECT_MM   1800 /* alcance para orientar pelo sensor lateral */
#define SEARCH_TIMEOUT_MS  2000 /* tempo girando antes de ir para o polígono */
#define POLY_SPEED         50
#define POLY_FORWARD_MS    800  /* ≈ 540 mm por avanço no simulador; curto demais e o robô não sai do lugar */
#define POLY_TURN_MS       250

/* Busca (ticket 08): comportamento padrão da luta.
 * 1. Giro no lugar varrendo a arena com os sensores de distância.
 * 2. Busca em polígono: alterna avanço e giro, mudando de posição na arena.
 * Alvo lateral interrompe qualquer fase e reinicia a varredura na direção dele. A varredura mantém esse
 * sentido depois que o alvo some: entre o cone do sensor lateral e o do frontal há uma faixa cega, e voltar
 * a girar para o outro lado ali desfaria o giro (o robô ficava oscilando sem nunca apontar para o alvo).
 * Sem delays: os comportamentos prioritários podem assumir a cada passo. */
static bool busca(strategy_t *s, const strategy_input_t *in, strategy_cmd_t *out)
{
    if (s->state != ST_BUSCA) {
        s->busca.phase = SEARCH_SCAN;
        s->busca.phase_started_ms = in->now_ms;
        s->busca.scan_dir = +1;
    }

    uint16_t left = distance_mm(in, DIST_LEFT);
    uint16_t right = distance_mm(in, DIST_RIGHT);
    if (left < DISTANCE_DETECT_MM || right < DISTANCE_DETECT_MM) {
        /* Se ambos detectam, escolhe o mais próximo; empate gira à direita. */
        s->busca.scan_dir = left < right ? -1 : +1;
        s->busca.phase = SEARCH_SCAN;
        s->busca.phase_started_ms = in->now_ms;
    }

    /* Subtração sem sinal continua válida quando o contador de ms dá a volta.
     * Cada fase começa ao emitir seu comando, mesmo se um ciclo atrasar. */
    uint32_t elapsed = in->now_ms - s->busca.phase_started_ms;
    uint32_t duration = s->busca.phase == SEARCH_SCAN ? SEARCH_TIMEOUT_MS :
                        s->busca.phase == SEARCH_FORWARD ? POLY_FORWARD_MS : POLY_TURN_MS;
    if (elapsed >= duration) {
        s->busca.phase = s->busca.phase == SEARCH_FORWARD ? SEARCH_TURN : SEARCH_FORWARD;
        s->busca.phase_started_ms = in->now_ms;
    }

    if (s->busca.phase == SEARCH_FORWARD) {
        *out = (strategy_cmd_t){ POLY_SPEED, POLY_SPEED };
    } else if (s->busca.phase == SEARCH_SCAN) {
        *out = (strategy_cmd_t){ s->busca.scan_dir * SEARCH_SPEED, -s->busca.scan_dir * SEARCH_SPEED };
    } else {
        *out = (strategy_cmd_t){ POLY_SPEED, -POLY_SPEED };
    }
    return true;
}

/* ATAQUE: sensor frontal. */
static bool ataque(strategy_t *s, const strategy_input_t *in, strategy_cmd_t *out)
{
    uint16_t front = distance_mm(in, DIST_FRONT);
    if (front >= DISTANCE_DETECT_MM) {
        return false;
    }
    int speed = front < PUSH_RANGE_MM ? MOTOR_SPEED_MAX : ATTACK_SPEED;
    *out = (strategy_cmd_t){ speed, speed };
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
