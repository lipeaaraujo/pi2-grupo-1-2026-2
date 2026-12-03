#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "events.h"

/* Velocidades fora do ATAQUE e do REPOSICIONA = valor antigo ÷ 1,3: o robô real anda ≥ 30% mais rápido que o
 * previsto, então a velocidade real fica perto da prevista e os tempos (giros, avanços) continuam valendo. */

/* FUGA — valores iniciais, calibrar na arena. Ficam aqui (e não em strategy.c) para os testes usarem os mesmos
 * valores. */
#define FUGA_INIMIGO_PERTO_MM 150 /* algum sensor de distância abaixo disso = sendo empurrado */
#define FUGA_GIRO_SPEED       40  /* % de potência nos giros da fuga leve */
#define FUGA_AVANCO_SPEED     40  /* % de potência no avanço da fuga leve */
#define FUGA_GIRO_135_MS      300 /* tempo de giro ≈ 135° */
#define FUGA_GIRO_90_MS       200 /* tempo de giro ≈ 90° */
#define FUGA_AVANCO_MS        300 /* tempo de avanço da fuga leve */
#define FUGA_DESESPERADA_SPEED 60 /* % de potência máxima da fuga desesperada */
#define FUGA_DESESPERADA_MS   200 /* fuga desesperada continua isto depois que a borda some */
#define FUGA_EMPURRA_BORDA_MS 0    /* empurrando, segue isto após a borda aparecer na frente; 0 = desligado (temporário; antes 250) */

/* REPOSICIONA — valores iniciais, calibrar na arena. */
#define REPOSICIONA_EMPURRADO_MM 50 /* sensor lateral até isto (inclusive) = sendo empurrado de lado */
#define REPOSICIONA_GIRO_SPEED   50  /* % de potência do giro em direção ao inimigo */

/* BUSCA — valores iniciais, calibrar na arena */
#define TRACK_SPEED       30   /* giro no lugar em direção ao alvo visto num lateral */
#define SEARCH_SPEED      20   /* giro no lugar sem alvo */
#define SEARCH_TIMEOUT_MS 3000 /* ≈ 1 volta a SEARCH_SPEED */
#define POLY_SPEED        30
#define POLY_FORWARD_MS   1500

/* ATAQUE e alcance dos sensores de distância — valores iniciais, calibrar na arena. */
#define DISTANCE_DETECT_MM 800  /* leitura abaixo disso = inimigo (temporário; antes 600) */
#define PUSH_RANGE_MM      150  /* frontal abaixo disso: empurra a ATTACK_PUSH_SPEED */
#define ATTACK_PUSH_SPEED  100   /* % de potência no empurrão: máximo do ataque */
#define ATTACK_SPEED       40   /* % de potência ao avançar no oponente ainda longe */
#define ATTACK_CURVA       30   /* roda de dentro a esta % da de fora ao centralizar o alvo */

/* Índices dos sensores de borda, nas 4 diagonais do robô: mesma ordem de BOARD_BORDA_*_GPIO em board.h. */
enum { BORDA_FRENTE_DIR = 0, BORDA_TRAS_DIR = 1, BORDA_TRAS_ESQ = 2, BORDA_FRENTE_ESQ = 3 };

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
        int lado;          /* último lado em que um sensor lateral o viu: -1 = esquerda, +1 = direita */
    } alvo;
} strategy_t;

void strategy_init(strategy_t *s);
strategy_cmd_t strategy_step(strategy_t *s, const strategy_input_t *in);

/* Nome do estado para logs e para o painel ("?" se inválido). */
const char *strategy_state_name(strategy_state_t st);
