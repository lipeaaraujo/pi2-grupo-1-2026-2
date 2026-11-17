#include "strategy.h"

#include <stddef.h>

#include "distance_sensor.h"
#include "motor.h"

#define DISTANCE_MAX_AGE_MS 200 /* leitura mais velha que isso = sem alvo */

/* Constantes FUGA_*, REPOSICIONA_*, do ATAQUE e o alcance DISTANCE_DETECT_MM ficam em strategy.h. */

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

/* Sensores de borda como bits, para a tabela da FUGA. */
#define FE (1u << BORDA_FRENTE_ESQ)
#define FD (1u << BORDA_FRENTE_DIR)
#define TD (1u << BORDA_TRAS_DIR)
#define TE (1u << BORDA_TRAS_ESQ)

typedef struct {
    strategy_maneuver_step_t leve[2]; /* inimigo longe: até dois passos em sequência */
    strategy_cmd_t desesperada;       /* inimigo perto: um comando forte por FUGA_DESESPERADA_MS */
} fuga_manobra_t;

#define PASSO(l, r, ms) { { (l), (r) }, (ms) }
#define CMD(l, r)       { (l), (r) }

/* Tabela da FUGA: sensores na linha → manobra para longe dela. Sem encoder/IMU, ângulo do giro = tempo.
 * Giro horário = (+v, -v); anti-horário = (-v, +v). Curva = uma roda com metade da potência. */
static fuga_manobra_t fuga_tabela(unsigned mask)
{
    const int g = FUGA_GIRO_SPEED, a = FUGA_AVANCO_SPEED, m = MOTOR_SPEED_MAX;
    switch (mask) {
    /* Um sensor (quina): gira ou curva para longe dela. */
    case FE: return (fuga_manobra_t){ { PASSO(g, -g, FUGA_GIRO_45_MS) },     CMD(-m, -m / 2) };
    case FD: return (fuga_manobra_t){ { PASSO(-g, g, FUGA_GIRO_45_MS) },     CMD(-m / 2, -m) };
    case TE: return (fuga_manobra_t){ { PASSO(a, a / 2, FUGA_AVANCO_MS) },   CMD(m, m / 2) };
    case TD: return (fuga_manobra_t){ { PASSO(a / 2, a, FUGA_AVANCO_MS) },   CMD(m / 2, m) };
    /* Dois sensores do mesmo lado. */
    case TE | TD: return (fuga_manobra_t){ { PASSO(a, a, FUGA_AVANCO_MS) },   CMD(m, m) };         /* trás */
    case FE | TE: return (fuga_manobra_t){ { PASSO(g, -g, FUGA_GIRO_90_MS) }, CMD(m, m / 2) };     /* esquerda */
    case FD | TD: return (fuga_manobra_t){ { PASSO(-g, g, FUGA_GIRO_90_MS) }, CMD(m / 2, m) };     /* direita */
    /* Três sensores (canto): sai pelo lado do sensor livre. */
    case FD | TD | TE: return (fuga_manobra_t){ { PASSO(a / 2, a, FUGA_AVANCO_MS) },   CMD(m / 2, m) };   /* livre: FE */
    case FE | TE | TD: return (fuga_manobra_t){ { PASSO(a, a / 2, FUGA_AVANCO_MS) },   CMD(m, m / 2) };   /* livre: FD */
    case FE | FD | TE: return (fuga_manobra_t){ { PASSO(-a, -a / 2, FUGA_AVANCO_MS) }, CMD(-m, -m / 2) }; /* livre: TD */
    case FE | FD | TD: return (fuga_manobra_t){ { PASSO(-a / 2, -a, FUGA_AVANCO_MS) }, CMD(-m / 2, -m) }; /* livre: TE */
    /* Diagonais opostas: a linha cruza o robô; vale o sensor da frente. */
    case FE | TD: return fuga_tabela(FE);
    case FD | TE: return fuga_tabela(FD);
    /* Frente (FE | FD) e os quatro sensores: ré curta e giro de ~135°. */
    default:
        return (fuga_manobra_t){ { PASSO(-a, -a, FUGA_RE_MS), PASSO(-g, g, FUGA_GIRO_135_MS) }, CMD(-m, -m) };
    }
}

static void fuga_inicia(strategy_t *s, const strategy_input_t *in, unsigned mask,
                        strategy_maneuver_step_t p0, strategy_maneuver_step_t p1)
{
    s->fuga.ativa = true;
    s->fuga.started_ms = in->now_ms;
    s->fuga.mask = mask;
    s->fuga.passos[0] = p0;
    s->fuga.passos[1] = p1;
}

/* FUGA: borda vista → executa a manobra da tabela por um tempo, mesmo depois que a linha some.
 * - Linha na frente com o inimigo colado na frente: estamos empurrando ele para fora; não foge e o ATAQUE
 *   continua empurrando.
 * - Inimigo perto (desesperada): sempre (re)aplica, mesmo no meio de outra manobra.
 * - Inimigo longe (leve): inicia se não há manobra ativa. Durante a manobra, os mesmos sensores na linha não a
 *   reiniciam (senão o giro passaria do ângulo calibrado), mas um sensor novo na linha (ex.: canto) reinicia
 *   com todos os sensores vistos desde o início. */
static bool fuga(strategy_t *s, const strategy_input_t *in, strategy_cmd_t *out)
{
    unsigned mask = 0;
    for (int i = 0; i < EVENTS_BOUNDARY_SENSOR_COUNT; i++) {
        if (boundary_hit(in, i)) {
            mask |= 1u << i;
        }
    }
    /* Subtração sem sinal continua válida quando o contador de ms dá a volta. */
    uint32_t total_ms = s->fuga.passos[0].ms + s->fuga.passos[1].ms;
    bool ativa = s->fuga.ativa && in->now_ms - s->fuga.started_ms < total_ms;

    if ((mask & (FE | FD)) && distance_mm(in, DIST_FRONT) < PUSH_RANGE_MM) {
        s->fuga.ativa = false;
        return false;
    }

    if (mask && inimigo_perto(in)) {
        strategy_maneuver_step_t forte = { fuga_tabela(mask).desesperada, FUGA_DESESPERADA_MS };
        fuga_inicia(s, in, mask, forte, (strategy_maneuver_step_t){ 0 });
    } else if (mask && (!ativa || (mask & ~s->fuga.mask))) {
        unsigned todos = ativa ? (mask | s->fuga.mask) : mask;
        fuga_manobra_t m = fuga_tabela(todos);
        fuga_inicia(s, in, todos, m.leve[0], m.leve[1]);
    } else if (!ativa) {
        s->fuga.ativa = false;
        return false;
    }

    uint32_t elapsed = in->now_ms - s->fuga.started_ms;
    *out = elapsed < s->fuga.passos[0].ms ? s->fuga.passos[0].cmd : s->fuga.passos[1].cmd;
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
