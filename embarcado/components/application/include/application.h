/*
 * Camada de orquestração da aplicação.
 *
 * Responsabilidades futuras:
 * - inicializar serviços (board, logging, events, drivers);
 * - criar as tasks principais de controle;
 * - coordenar sensores e atuadores através das interfaces (components/interfaces).
 *
 * Não acessar GPIO, I2C, SPI ou PWM diretamente aqui: isso pertence a
 * board/ ou aos drivers concretos.
 */
#pragma once

#include "esp_err.h"

/* Inicializa todos os módulos necessários. Deve ser chamada uma única vez. */
esp_err_t application_init(void);

/* Inicia a execução da aplicação (tasks). Chamar após application_init(). */
esp_err_t application_start(void);
