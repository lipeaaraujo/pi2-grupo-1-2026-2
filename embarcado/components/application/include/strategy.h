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
#define FUGA_AVANCO_MS        300 /* tempo de avanço da fuga leve */
#define FUGA_DESESPERADA_MS   200 /* fuga desesperada continua isto depois que a borda some */
#define FUGA_EMPURRA_BORDA_MS 80  /* empurrando o inimigo, segue isto depois que a borda aparece na frente */

/* REPOSICIONA — valores iniciais, calibrar na arena. */
#define REPOSICIONA_EMPURRADO_MM 50 /* sensor lateral até isto (inclusive) = sendo empurrado de lado */
#define REPOSICIONA_GIRO_SPEED   100 /* % de potência do giro em direção ao inimigo */

/* Índices dos sensores de borda: mesma ordem de BOARD_BORDA_*_GPIO em board.h. A ordem também é a
 * prioridade quando mais de um sensor vê a linha no mesmo passo. */
enum { BORDA_FRENTE = 0, BORDA_DIREITA = 1, BORDA_TRAS = 2, BORDA_ESQUERDA = 3 };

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

typedef enum {
    SEARCH_SCAN,
    SEARCH_FORWARD
} strategy_search_phase_t;

typedef struct {
    strategy_state_t state; /* comportamento que venceu no último passo */
    /* O ticket 10 adiciona aqui o estado de cada comportamento (timers etc.). */
    struct {
        uint32_t until_ms;  /* manobra atual fica no controle até este instante */
        strategy_cmd_t cmd; /* comando da manobra atual */
        bool empurrando;           /* empurrando o inimigo com a borda na frente */
        uint32_t empurra_desde_ms; /* quando a borda apareceu durante o empurrão */
    } fuga;
    struct {
        uint32_t phase_started_ms;
        strategy_search_phase_t phase;
    } busca;
    struct {
        bool visto;        /* já viu o inimigo alguma vez */
        uint32_t visto_ms; /* última vez que algum sensor de distância viu o inimigo */
        uint16_t dist_mm;  /* menor distância nessa última vez */
        int lado;          /* último lado em que um sensor lateral o viu: -1 = esquerda, +1 = direita */
    } alvo;
} strategy_t;

void strategy_init(strategy_t *s);
strategy_cmd_t strategy_step(strategy_t *s, const strategy_input_t *in);
