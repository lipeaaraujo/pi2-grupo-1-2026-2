#include "application.h"
#include "board.h"
#include "esp_check.h"
#include "esp_err.h"
#include "esp_log.h"
#include "events.h"
#include "freertos/idf_additions.h"
#include "freertos/projdefs.h"
#include "logging.h"
#include "mock_distance_sensor.h"
#include "mock_motor.h"
#include "tcrt5000.h"

static const char *TAG = "application";

static app_deps_t s_deps;

static mock_motor_t s_mock_motor;
static mock_distance_sensor_t s_mock_distance_sensors[EVENTS_DISTANCE_SENSOR_COUNT];

/* Ordem dos índices: ver BOARD_BORDA_*_GPIO em board.h. */
static tcrt5000_t s_borda[EVENTS_BOUNDARY_SENSOR_COUNT];
static const gpio_num_t s_borda_gpio[EVENTS_BOUNDARY_SENSOR_COUNT] = {
    BOARD_BORDA_0_GPIO,
    BOARD_BORDA_1_GPIO,
    BOARD_BORDA_2_GPIO,
    BOARD_BORDA_3_GPIO,
};

esp_err_t application_init(void)
{
    ESP_RETURN_ON_ERROR(logging_init(), TAG, "Falha ao inicializar o logging");
    ESP_RETURN_ON_ERROR(events_init(), TAG, "Falha ao inicializar infra de eventos");
    ESP_RETURN_ON_ERROR(board_init(), TAG, "Falha ao inicializar a placa");

    // TODO: Trocar os mocks pelos drivers concretos (motor, sensores de distância) quando o hardware for definido.
    s_deps.motor = mock_motor_create(&s_mock_motor);
    for (int i = 0; i < EVENTS_DISTANCE_SENSOR_COUNT; i++) {
        s_deps.distance[i] = mock_distance_sensor_create(&s_mock_distance_sensors[i]);
    }
    for (int i = 0; i < EVENTS_BOUNDARY_SENSOR_COUNT; i++) {
        ESP_RETURN_ON_ERROR(tcrt5000_init(&s_borda[i], s_borda_gpio[i], BOARD_BORDA_WHITE_LEVEL), TAG,
                            "Falha ao inicializar o sensor de borda %d (GPIO %d)", i, (int)s_borda_gpio[i]);
        s_deps.boundary[i] = tcrt5000_create(&s_borda[i]);
    }

    ESP_LOGI(TAG, "Aplicação inicializada");
    return ESP_OK;
}

esp_err_t application_start(void)
{
    if (xTaskCreatePinnedToCore(boundary_task, "boundary", 2048, s_deps.boundary, 6, NULL, 1) != pdPASS) {
        ESP_LOGE(TAG, "Falha ao iniciar a task de borda");
        return ESP_FAIL;
    }

    if (xTaskCreatePinnedToCore(control_task, "control", 4096, &s_deps, 5, NULL, 1) != pdPASS) {
        ESP_LOGE(TAG, "Falha ao iniciar a task de controle");
        return ESP_FAIL;
    }

    if (xTaskCreatePinnedToCore(distance_task, "distance", 4096, s_deps.distance, 3, NULL, 1) != pdPASS) {
        ESP_LOGE(TAG, "Falha ao iniciar a task de distância");
        return ESP_FAIL;
    }

    // TODO: instalar o botão de largada

    ESP_LOGI(TAG, "Aplicação iniciada");
    return ESP_OK;
}
