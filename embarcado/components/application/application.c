#include "application.h"
#include "board.h"
#include "boundary_sensor.h"
#include "distance_sensor.h"
#include "esp_check.h"
#include "events.h"
#include "logging.h"
#include "mock_distance_sensor.h"
#include "mock_motor.h"
#include "motor.h"
#include "tcrt5000.h"

#define DISTANCE_SENSOR_COUNT EVENTS_DISTANCE_SENSOR_COUNT
#define BOUNDARY_SENSOR_COUNT EVENTS_BOUNDARY_SENSOR_COUNT

static const char *TAG = "application";

static motor_t s_motor;
static distance_sensor_t s_distance_sensors[DISTANCE_SENSOR_COUNT];
static boundary_sensor_t s_boundary_sensors[BOUNDARY_SENSOR_COUNT];

static mock_motor_t s_mock_motor;
static mock_distance_sensor_t s_mock_distance_sensors[DISTANCE_SENSOR_COUNT];

/* Ordem dos índices: ver BOARD_BORDA_*_GPIO em board.h. */
static tcrt5000_t s_borda[BOUNDARY_SENSOR_COUNT];
static const gpio_num_t s_borda_gpio[BOUNDARY_SENSOR_COUNT] = {
    BOARD_BORDA_0_GPIO,
    BOARD_BORDA_1_GPIO,
    BOARD_BORDA_2_GPIO,
    BOARD_BORDA_3_GPIO,
};

static esp_err_t run_simulation_check(void)
{
    uint16_t distance_mm = 0;
    bool on_boundary = false;

    s_mock_distance_sensors[0].distance_mm = 250;
    s_mock_distance_sensors[1].distance_mm = 1200;

    for (int i = 0; i < DISTANCE_SENSOR_COUNT; i++) {
        ESP_RETURN_ON_ERROR(distance_sensor_read_mm(&s_distance_sensors[i], &distance_mm), TAG,
                            "Falha ao ler o sensor de distância %d", i);
        if (distance_mm == DISTANCE_SENSOR_NO_TARGET) {
            ESP_LOGI(TAG, "Sensor de distância %d: nada detectado", i);
        } else {
            ESP_LOGI(TAG, "Sensor de distância %d: %u mm", i, distance_mm);
        }
    }

    for (int i = 0; i < BOUNDARY_SENSOR_COUNT; i++) {
        ESP_RETURN_ON_ERROR(boundary_sensor_is_on_boundary(&s_boundary_sensors[i], &on_boundary), TAG,
                            "Falha ao ler o sensor de borda %d", i);
        ESP_LOGI(TAG, "Sensor de borda %d: %s", i, on_boundary ? "sobre a borda" : "dentro do dohyo");
    }

    ESP_RETURN_ON_ERROR(motor_set_speed(&s_motor, 60, -60), TAG, "Falha ao comandar os motores");
    ESP_LOGI(TAG, "Motores: esq=%d dir=%d", s_mock_motor.left, s_mock_motor.right);

    ESP_RETURN_ON_FALSE(motor_set_speed(&s_motor, MOTOR_SPEED_MAX + 1, 0) == ESP_ERR_INVALID_ARG,
                        ESP_FAIL, TAG, "Velocidade fora da faixa deveria ser rejeitada");

    ESP_RETURN_ON_ERROR(motor_stop(&s_motor), TAG, "Falha ao parar os motores");
    ESP_LOGI(TAG, "Motores: %s", s_mock_motor.stopped ? "parados" : "em movimento");

    return ESP_OK;
}

esp_err_t application_init(void)
{
    ESP_RETURN_ON_ERROR(logging_init(), TAG, "Falha ao inicializar o logging");
    ESP_RETURN_ON_ERROR(events_init(), TAG, "Falha ao inicializar infra de eventos");
    ESP_RETURN_ON_ERROR(board_init(), TAG, "Falha ao inicializar a placa");

    // TODO: Trocar os mocks pelos drivers concretos (motor, sensores de distância) quando o hardware for definido.
    s_motor = mock_motor_create(&s_mock_motor);
    for (int i = 0; i < DISTANCE_SENSOR_COUNT; i++) {
        s_distance_sensors[i] = mock_distance_sensor_create(&s_mock_distance_sensors[i]);
    }
    for (int i = 0; i < BOUNDARY_SENSOR_COUNT; i++) {
        ESP_RETURN_ON_ERROR(tcrt5000_init(&s_borda[i], s_borda_gpio[i], BOARD_BORDA_WHITE_LEVEL), TAG,
                            "Falha ao inicializar o sensor de borda %d (GPIO %d)", i, (int)s_borda_gpio[i]);
        s_boundary_sensors[i] = tcrt5000_create(&s_borda[i]);
    }

    ESP_LOGI(TAG, "Aplicação inicializada");
    return ESP_OK;
}

esp_err_t application_start(void)
{
    // TODO: Criar a task principal de controle
    // TODO: Implementar a espera dos 5 s obrigatórios do início da luta antes de liberar os motores.

    ESP_RETURN_ON_ERROR(run_simulation_check(), TAG, "Falha na verificação simulada");

    ESP_LOGI(TAG, "Aplicação iniciada");
    return ESP_OK;
}
