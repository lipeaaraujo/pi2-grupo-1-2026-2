/*
 * Motor falso: implementa motor_t sem hardware.
 *
 * Guarda o último comando recebido para que a lógica do robô possa ser
 * exercitada e verificada antes de existir o driver da ponte H.
 *
 * Os campos da struct são públicos de propósito: leia-os para conferir o
 * que a aplicação comandou e altere `error` para simular falhas.
 * A injeção de erro persiste até error voltar a ESP_OK. Falhas preservam
 * left, right e stopped; os contadores registram todas as tentativas.
 * Não há espera deliberada; o logging segue a configuração do projeto.
 * Acesso e alteração dos campos devem ser serializados pelo chamador.
 */
#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "esp_err.h"
#include "motor.h"

typedef struct {
    int left;                /* Última velocidade aceita à esquerda. */
    int right;               /* Última velocidade aceita à direita. */
    bool stopped;            /* true quando ambas as velocidades são zero. */
    uint32_t set_speed_calls; /* Tentativas, inclusive inválidas e com erro. */
    uint32_t stop_calls;      /* Tentativas, inclusive com erro. */
    esp_err_t error;          /* Erro persistente; argumentos inválidos têm prioridade. */
} mock_motor_t;

/*
 * Inicializa velocidades e contadores em zero, stopped em true e error em
 * ESP_OK, e devolve o motor_t ligado a ele. Não aloca memória.
 * mock deve ser não nulo e permanecer vivo no mesmo endereço durante o uso.
 * Chamar create novamente reinicia o estado, inclusive para cópias do motor_t
 * que apontem para esse mesmo mock; não reinicializar durante uma chamada.
 */
motor_t mock_motor_create(mock_motor_t *mock);
