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

#include "boundary_sensor.h"
#include "distance_sensor.h"
#include "esp_err.h"
#include "events.h"
#include "motor.h"
#include "servo.h"
#include "board.h"

/* Tudo que as tasks precisam para funcionar. Preenchido em application_init(). */
typedef struct {
    motor_t motor;
    servo_t ramp_servo[BOARD_RAMP_SERVO_COUNT]; /* trava da rampa, um por haste */
    distance_sensor_t distance[EVENTS_DISTANCE_SENSOR_COUNT];
    boundary_sensor_t boundary[EVENTS_BOUNDARY_SENSOR_COUNT];
} app_deps_t;

/* Tempo desde o boot, em ms. Dá a volta em ~49 dias: compare por subtração sem sinal. */
uint32_t app_now_ms(void);

void boundary_task(void *arg); /* arg = boundary_sensor_t[EVENTS_BOUNDARY_SENSOR_COUNT] */
void distance_task(void *arg); /* arg = distance_sensor_t[EVENTS_DISTANCE_SENSOR_COUNT] */
void control_task(void *arg);  /* arg = app_deps_t * */

/* Inicializa todos os módulos necessários. Deve ser chamada uma única vez. */
esp_err_t application_init(void);

/* Inicia a execução da aplicação (tasks). Chamar após application_init(). */
esp_err_t application_start(void);
