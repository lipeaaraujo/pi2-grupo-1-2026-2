#include "strategy.h"

#include <stddef.h>

#include "distance_sensor.h"
#include "motor.h"

#define DISTANCE_MAX_AGE_MS 200  /* leitura mais velha que isso = sem alvo */
#define DISTANCE_DETECT_MM  1800 /* leitura abaixo disso = inimigo — calibrar na arena */
#define ALVO_MEMORIA_MS     600  /* perdeu o alvo: continua girando para o último lado visto por isto */

/* ATAQUE — valores iniciais, calibrar na arena */
#define PUSH_RANGE_MM   150 /* abaixo disso, empurra com tudo */
#define ATTACK_SPEED    100
#define ATTACK_CURVA    50  /* roda de dentro a esta % da de fora ao centralizar o alvo */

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

/* A manobra em andamento leva o robô para a borda vista (avançando com a frente na linha ou em ré com a traseira)? */
static bool indo_para_borda(strategy_cmd_t cmd, bool frente, bool tras)
{
    return (frente && cmd.left > 0 && cmd.right > 0) || (tras && cmd.left < 0 && cmd.right < 0);
}

/* FUGA: borda vista → executa uma manobra por um tempo, mesmo depois que a linha some. Sensores de borda nas 4
 * diagonais; a manobra sai do "vetor" das bordas vistas: x = sensores de trás − sensores da frente na linha (> 0 =
 * fugir para frente), y = direita − esquerda (> 0 = fugir para a esquerda). Olha todos juntos: no fundo da faixa
 * branca a frente e a traseira podem ver a linha ao mesmo tempo, e dar ré só porque a frente vê levaria o robô
 * para fora.
 * - Inimigo perto (desesperada): sempre (re)aplica, mesmo no meio de outra manobra. Anda a toda para longe das
 *   bordas vistas; montado na linha (frente e traseira nela, mais de um lado), pivota para dentro.
 * - Inimigo longe (leve): só inicia se não há manobra ativa ou se a manobra leva para a borda vista; a borda vista
 *   durante o giro não reinicia, senão o giro passaria do ângulo calibrado.
 * - Empurrando (inimigo colado no sensor da frente), frente na borda e traseira não: o inimigo já está sobre a
 *   linha. Deixa o ATAQUE seguir empurrando por FUGA_EMPURRA_BORDA_MS antes de recuar.
 * Sem encoder/IMU: ângulo do giro = tempo (FUGA_GIRO_*_MS). Anti-horário = (-giro, +giro). */
static bool fuga(strategy_t *s, const strategy_input_t *in, strategy_cmd_t *out)
{
    int fe = boundary_hit(in, BORDA_FRENTE_ESQ), fd = boundary_hit(in, BORDA_FRENTE_DIR);
    int te = boundary_hit(in, BORDA_TRAS_ESQ), td = boundary_hit(in, BORDA_TRAS_DIR);
    bool frente = fe || fd, tras = te || td, borda = frente || tras;
    int x = te + td - fe - fd; /* > 0 = fugir para frente */
    int y = fd + td - fe - te; /* > 0 = fugir para a esquerda */
    bool ativa = in->now_ms < s->fuga.until_ms;
    const int max = MOTOR_SPEED_MAX, giro = FUGA_GIRO_SPEED, avanco = FUGA_AVANCO_SPEED;

    if (frente && !tras && distance_mm(in, DIST_FRONT) < PUSH_RANGE_MM) {
        if (!s->fuga.empurrando) {
            s->fuga.empurrando = true;
            s->fuga.empurra_desde_ms = in->now_ms;
        }
        if (in->now_ms - s->fuga.empurra_desde_ms < FUGA_EMPURRA_BORDA_MS) {
            return false;
        }
    } else {
        s->fuga.empurrando = false;
    }

    if (borda && inimigo_perto(in)) {
        if (x < 0) {
            s->fuga.cmd = (strategy_cmd_t){ -max, -max }; /* ré total */
        } else if (y != 0) { /* curva para longe da lateral; montado na linha: pivô */
            int dentro = x > 0 ? max / 2 : 0;
            s->fuga.cmd = y > 0 ? (strategy_cmd_t){ dentro, max } : (strategy_cmd_t){ max, dentro };
        } else {
            s->fuga.cmd = (strategy_cmd_t){ max, max }; /* traseira, ou frente e traseira juntas: frente total */
        }
        s->fuga.until_ms = in->now_ms + FUGA_DESESPERADA_MS;
    } else if (borda && (!ativa || indo_para_borda(s->fuga.cmd, frente, tras))) {
        uint32_t ms;
        if (x > 0) { /* avança, curvando para longe do lado da borda */
            int curva = y == 0 ? avanco : avanco / 2;
            s->fuga.cmd = y < 0 ? (strategy_cmd_t){ avanco, curva } : (strategy_cmd_t){ curva, avanco };
            ms = FUGA_AVANCO_MS;
        } else { /* gira no lugar, para longe do lado da borda; sem lado: anti-horário */
            int sentido = y < 0 ? -1 : +1; /* +1 = anti-horário */
            ms = x < 0 ? FUGA_GIRO_135_MS : FUGA_GIRO_90_MS;
            s->fuga.cmd = (strategy_cmd_t){ -sentido * giro, sentido * giro };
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

/* Memória do alvo, atualizada a cada passo antes dos comportamentos. Guarda o último lado em que um sensor
 * lateral viu o inimigo: quando ele some (sai do cone do sensor), quase sempre está desse lado. */
static void atualiza_alvo(strategy_t *s, const strategy_input_t *in)
{
    uint16_t front = distance_mm(in, DIST_FRONT);
    uint16_t left = distance_mm(in, DIST_LEFT);
    uint16_t right = distance_mm(in, DIST_RIGHT);
    if (left < DISTANCE_DETECT_MM || right < DISTANCE_DETECT_MM) {
        s->alvo.lado = left < right ? -1 : +1;
    }
    uint16_t mais_perto = front < left ? front : left;
    mais_perto = right < mais_perto ? right : mais_perto;
    if (mais_perto < DISTANCE_DETECT_MM) {
        s->alvo.dist_mm = mais_perto;
        s->alvo.visto = true;
        s->alvo.visto_ms = in->now_ms;
    }
}

/* BUSCA — valores iniciais, calibrar na arena */
#define TRACK_SPEED       70   /* giro em direção ao alvo perto (< TRACK_NEAR_MM) */
#define TRACK_FAR_SPEED   50   /* alvo longe: curva só com a roda de fora, aproximando enquanto gira; giro lento
                                * para não passar pelo cone do sensor entre duas leituras */
#define TRACK_NEAR_MM     500
#define SEARCH_SPEED      40   /* giro no lugar sem alvo */
#define SEARCH_TIMEOUT_MS 1000 /* ≈ 1 volta a SEARCH_SPEED */
#define POLY_SPEED        60
#define POLY_FORWARD_MS   600

/* Busca (ticket 08): comportamento padrão da luta.
 * 0. Alvo num sensor lateral, ou perdido há pouco (ALVO_MEMORIA_MS): gira para o lado dele até o sensor da
 *    frente pegar (ATAQUE). Sem a memória o robô oscila: o alvo sai do cone lateral antes de entrar no da frente.
 * 1. Sem alvo, busca em polígono: alterna uma volta no lugar (varrendo a arena com os sensores de distância,
 *    para o último lado visto) e um avanço para outra posição. A FUGA desvia o avanço nas bordas.
 * Sem delays: os comportamentos prioritários podem assumir a cada passo. */
static bool busca(strategy_t *s, const strategy_input_t *in, strategy_cmd_t *out)
{
    int lado = s->alvo.lado ? s->alvo.lado : +1; /* nunca viu: gira à direita */
    bool lembra = s->alvo.visto && in->now_ms - s->alvo.visto_ms < ALVO_MEMORIA_MS;
    if (s->state != ST_BUSCA || lembra) {
        s->busca.phase = SEARCH_SCAN;
        s->busca.phase_started_ms = in->now_ms;
    }
    if (lembra) {
        if (s->alvo.dist_mm < TRACK_NEAR_MM) {
            *out = (strategy_cmd_t){ lado * TRACK_SPEED, -lado * TRACK_SPEED };
        } else {
            *out = lado > 0 ? (strategy_cmd_t){ TRACK_FAR_SPEED, 0 } : (strategy_cmd_t){ 0, TRACK_FAR_SPEED };
        }
        return true;
    }

    /* Subtração sem sinal continua válida quando o contador de ms dá a volta.
     * Cada fase começa ao emitir seu comando, mesmo se um ciclo atrasar. */
    uint32_t elapsed = in->now_ms - s->busca.phase_started_ms;
    uint32_t duration = s->busca.phase == SEARCH_SCAN ? SEARCH_TIMEOUT_MS : POLY_FORWARD_MS;
    if (elapsed >= duration) {
        s->busca.phase = s->busca.phase == SEARCH_SCAN ? SEARCH_FORWARD : SEARCH_SCAN;
        s->busca.phase_started_ms = in->now_ms;
    }

    if (s->busca.phase == SEARCH_FORWARD) {
        *out = (strategy_cmd_t){ POLY_SPEED, POLY_SPEED };
    } else {
        *out = (strategy_cmd_t){ lado * SEARCH_SPEED, -lado * SEARCH_SPEED };
    }
    return true;
}

/* ATAQUE: inimigo no sensor da frente. Se ele também aparece num lateral, está deslocado para esse lado:
 * curva para centralizar (só antes do contato, para não perder força no empurrão). */
static bool ataque(strategy_t *s, const strategy_input_t *in, strategy_cmd_t *out)
{
    uint16_t front = distance_mm(in, DIST_FRONT);
    if (front >= DISTANCE_DETECT_MM) {
        return false;
    }
    if (front < PUSH_RANGE_MM) {
        *out = (strategy_cmd_t){ MOTOR_SPEED_MAX, MOTOR_SPEED_MAX };
        return true;
    }
    uint16_t left = distance_mm(in, DIST_LEFT);
    uint16_t right = distance_mm(in, DIST_RIGHT);
    int inner = ATTACK_SPEED * ATTACK_CURVA / 100;
    if (left < DISTANCE_DETECT_MM && left <= right) {
        *out = (strategy_cmd_t){ inner, ATTACK_SPEED };
    } else if (right < DISTANCE_DETECT_MM) {
        *out = (strategy_cmd_t){ ATTACK_SPEED, inner };
    } else {
        *out = (strategy_cmd_t){ ATTACK_SPEED, ATTACK_SPEED };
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
    atualiza_alvo(s, in);
    for (size_t i = 0; i < sizeof(BEHAVIORS) / sizeof(BEHAVIORS[0]); i++) {
        if (BEHAVIORS[i].fn(s, in, &cmd)) {
            s->state = BEHAVIORS[i].state;
            return cmd;
        }
    }
    s->state = ST_PARADO;
    return cmd;
}
