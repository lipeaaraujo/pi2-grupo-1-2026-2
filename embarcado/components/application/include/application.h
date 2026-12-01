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

#include <stdbool.h>
#include <stddef.h>

#include "boundary_sensor.h"
#include "current_sensor.h"
#include "distance_sensor.h"
#include "esp_err.h"
#include "events.h"
#include "motor.h"
#include "servo.h"
#include "board.h"

/* Sensores só de monitoramento (painel de log). Não são essenciais para lutar:
 * os que falharam no init ficam com *_ok = false e não são lidos. */
typedef struct {
    current_sensor_t current[EVENTS_CURRENT_SENSOR_COUNT];
    bool current_ok[EVENTS_CURRENT_SENSOR_COUNT];
} app_health_deps_t;

/* Tudo que as tasks precisam para funcionar. Preenchido em application_init(). */
typedef struct {
    motor_t motor;
    servo_t ramp_servo[BOARD_RAMP_SERVO_COUNT]; /* trava da rampa, um por haste */
    distance_sensor_t distance[EVENTS_DISTANCE_SENSOR_COUNT];
    boundary_sensor_t boundary[EVENTS_BOUNDARY_SENSOR_COUNT];
    app_health_deps_t health;
} app_deps_t;

/* Tempo desde o boot, em ms. Dá a volta em ~49 dias: compare por subtração sem sinal. */
uint32_t app_now_ms(void);

void boundary_task(void *arg); /* arg = boundary_sensor_t[EVENTS_BOUNDARY_SENSOR_COUNT] */
void distance_task(void *arg); /* arg = distance_sensor_t[EVENTS_DISTANCE_SENSOR_COUNT] */
void control_task(void *arg);  /* arg = app_deps_t * */

/* Roda fn(arg) na task de distância, entre duas leituras, e espera terminar: acesso exclusivo aos sensores de
 * distância (I2C e mux). Uma chamada por vez; não chamar da própria task de distância. */
typedef void (*distance_task_fn)(void *arg);
void distance_task_run(distance_task_fn fn, void *arg);
void telemetry_task(void *arg); /* arg = app_health_deps_t * */

/*
 * Falhas na inicialização que NÃO impedem a luta (ex.: sensor de corrente).
 * Registra para o painel e loga com ESP_LOGE. Falhas essenciais continuam
 * subindo com ESP_RETURN_ON_ERROR (reinicia o chip).
 */
void app_init_failure(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
size_t app_init_failure_count(void);
const char *app_init_failure_get(size_t i);

/* Liga/desliga os motores (painel). Desligados, o controle os mantém parados. Começa ligado. */
void app_set_motors_enabled(bool enable);
bool app_motors_enabled(void);

/* Escreve em buf o status do robô em JSON, para o painel. Retorna o tamanho escrito. */
size_t app_status_json(char *buf, size_t len);

/* Varre a matriz de cada sensor de distância (vl53l1x_dist_matriz) e escreve em JSON. Bloqueia ~1 s por sensor.
 * Recusa com os motores ligados: durante a varredura o robô fica cego. */
size_t app_matriz_json(char *buf, size_t len);

/* Inicializa todos os módulos necessários. Deve ser chamada uma única vez. */
esp_err_t application_init(void);

/* Inicia a execução da aplicação (tasks). Chamar após application_init(). */
esp_err_t application_start(void);
