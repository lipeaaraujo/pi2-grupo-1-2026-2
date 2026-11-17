#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "events.h"

/* FUGA — valores iniciais, calibrar na arena. Ficam aqui (e não em strategy.c) para os testes usarem os mesmos
 * valores. */
#define FUGA_INIMIGO_PERTO_MM 150 /* algum sensor de distância abaixo disso = sendo empurrado */
#define FUGA_GIRO_SPEED       60  /* % de potência nos giros da fuga leve */
#define FUGA_AVANCO_SPEED     60  /* % de potência no avanço da fuga leve */
#define FUGA_GIRO_135_MS      300 /* tempo de giro ≈ 135° */
#define FUGA_GIRO_90_MS       200 /* tempo de giro ≈ 90° */
#define FUGA_GIRO_45_MS       100 /* tempo de giro ≈ 45° */
#define FUGA_RE_MS            150 /* ré curta antes do giro, quando a linha está na frente */
#define FUGA_AVANCO_MS        300 /* tempo de avanço da fuga leve */
#define FUGA_DESESPERADA_MS   200 /* fuga desesperada continua isto depois que a borda some */

/* REPOSICIONA — valores iniciais, calibrar na arena. */
#define REPOSICIONA_EMPURRADO_MM 50 /* sensor lateral até isto (inclusive) = sendo empurrado de lado */
#define REPOSICIONA_GIRO_SPEED   60 /* % de potência do giro em direção ao inimigo */

/* ATAQUE e alcance dos sensores de distância — valores iniciais, calibrar na arena. */
#define DISTANCE_DETECT_MM 1800 /* alvo abaixo disso: no frontal o ATAQUE assume; nas laterais a BUSCA gira para ele */
#define PUSH_RANGE_MM      150  /* frontal abaixo disso: empurra com tudo */
#define ATTACK_SPEED       70   /* % de potência ao avançar no oponente ainda longe */

/* Índices dos sensores de borda, um em cada diagonal: mesma ordem de BOARD_BORDA_*_GPIO em board.h. */
enum { BORDA_FRENTE_ESQ = 0, BORDA_FRENTE_DIR = 1, BORDA_TRAS_DIR = 2, BORDA_TRAS_ESQ = 3 };

typedef enum {
    ST_PARADO,
    ST_FUGA,
    ST_ATAQUE,
    ST_REPOSICIONA,
    ST_BUSCA
} strategy_state_t;

/* Velocidade de cada motor, -100..100 (ver motor.h). */
typedef struct {
    int left, right;
} strategy_cmd_t;

typedef struct {
    const events_boundary_data_t *boundary;
    const events_distance_data_t *distance; /* NULL = ainda não há leitura */
    uint32_t now_ms;
} strategy_input_t;

/* Um passo de manobra: comando mantido por ms (ms = 0: passo não usado). */
typedef struct {
    strategy_cmd_t cmd;
    uint32_t ms;
} strategy_maneuver_step_t;

typedef enum {
    SEARCH_SCAN,
    SEARCH_FORWARD,
    SEARCH_TURN
} strategy_search_phase_t;

typedef struct {
    strategy_state_t state; /* comportamento que venceu no último passo */
    /* O ticket 10 adiciona aqui o estado de cada comportamento (timers etc.). */
    struct {
        bool ativa;
        uint32_t started_ms;                 /* início da manobra atual */
        unsigned mask;                       /* sensores de borda (bits 1 << BORDA_*) que definiram a manobra */
        strategy_maneuver_step_t passos[2];  /* executados em sequência */
    } fuga;
    struct {
        uint32_t phase_started_ms;
        strategy_search_phase_t phase;
        int scan_dir; /* sentido da varredura: +1 horário (direita), -1 anti-horário (esquerda) */
    } busca;
} strategy_t;

void strategy_init(strategy_t *s);
strategy_cmd_t strategy_step(strategy_t *s, const strategy_input_t *in);
