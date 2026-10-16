#pragma once

/* Traz as estruturas que contêm as leituras dos sensores da arena. */
#include <stdbool.h>
#include <stdint.h>

#include "events.h"

/*
 * A ordem das distâncias usada nesta rotina vem de strategy.c:
 * 0 = esquerda, 1 = frente, 2 = direita.
 */
#if EVENTS_DISTANCE_SENSOR_COUNT != 3
#error "Reposicionamento requer 3 sensores: esquerda, frente e direita"
#endif

/*
 * Parâmetros iniciais da manobra. Ajuste depois de medir o robô e a arena.
 * Teste qualquer mudança com as rodas suspensas antes de colocar no chão.
 */
/* Distância lateral máxima para considerar o adversário próximo, em mm. */
#define REPOSICIONAMENTO_PERTO_MM 300
/* Distância além da qual o reposicionamento pode ser liberado, em mm. */
#define REPOSICIONAMENTO_LIBERAR_MM 400
/* Tempo máximo permitido para girar continuamente, em ms. */
#define REPOSICIONAMENTO_MAXIMO_MS 600
/* Idade máxima aceita para leituras de sensores, em ms. */
#define REPOSICIONAMENTO_IDADE_MS 200
/* Potência do giro: 35 corresponde a 35% do intervalo do driver (-100..100). */
#define REPOSICIONAMENTO_POTENCIA 35

/* Estado persistente do reposicionamento entre ciclos da estratégia. */
typedef struct {
    int lado; /* -1: girar para a esquerda; +1: para a direita; 0: sem giro. */
    int candidato; /* Lado detectado aguardando a segunda amostra de confirmação. */
    unsigned confirmacoes; /* Quantas amostras diferentes confirmam o candidato. */
    bool possui_amostra; /* Indica se já existe um horário de amostra registrado. */
    bool bloqueado; /* Impede repetir um giro até a condição de liberação ocorrer. */
    uint32_t ultima_amostra_ms; /* Horário da última leitura de distância processada. */
    uint32_t inicio_ms; /* Horário de início do giro atual, usado pelo limite de tempo. */
} reposicionamento_t;

/*
 * Analisa sensores e calcula os comandos para os dois lados do robô.
 * Deve ser chamada a cada ciclo do controle; não espera nem insere pausas.
 *
 * Retorna true quando essa rotina assume a decisão de movimento. Isso inclui
 * os casos em que precisa mandar parar. Retorna false para liberar outro
 * comportamento (por exemplo, ataque) quando o alvo está à frente ou longe.
 *
 * Os ponteiros dos motores recebem valores de -100 a +100, conforme motor.h.
 * Chamador: conferir o retorno e nunca usar saídas de uma leitura que falhou.
 */
bool reposicionamento_atualizar(reposicionamento_t *estado,
    const events_boundary_data_t *borda, /* Leituras e validade dos sensores de borda. */
    const events_distance_data_t *distancia, /* Leituras esquerda, frente e direita. */
    uint32_t agora_ms, /* Horário atual em milissegundos, mesma base das leituras. */
    int *motor_esquerdo, /* Saída: comando para o motor esquerdo. */
    int *motor_direito); /* Saída: comando para o motor direito. */
