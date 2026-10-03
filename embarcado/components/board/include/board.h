/*
 * Configuração física específica do robô.
 *
 * Responsabilidades futuras:
 * - definir a pinagem (GPIOs de motores, sensores, botões, LEDs);
 * - configurar barramentos compartilhados (I2C, SPI, ADC);
 * - inicializar hardware usado por mais de um driver.
 *
 * Não colocar aqui lógica de controle, estratégia de combate nem
 * drivers de sensores/motores (esses implementam as interfaces).
 */
#pragma once

#include "esp_err.h"

// TODO: Definir as constantes de pinagem (ex.: BOARD_PIN_MOTOR_LEFT_PWM) quando o esquemático for fechado.

/* Inicializa o hardware compartilhado da placa. */
esp_err_t board_init(void);
