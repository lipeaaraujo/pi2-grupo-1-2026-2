#include "application.h"
#include "board.h"
#include "bts7960.h"
#include "esp_check.h"
#include "esp_err.h"
#include "esp_log.h"
#include "events.h"
#include "freertos/idf_additions.h"
#include "freertos/projdefs.h"
#include "logging.h"
#include "sensor_distancia.h"
#include "tcrt5000.h"

static const char *TAG = "application";

static app_deps_t s_deps;

/* invert: ajustar em bancada se uma roda girar ao contrário com set_speed(30, 30). */
static bts7960_t s_motor;
static const bts7960_config_t s_motor_cfg = {
    .left = {
        .rpwm_gpio = BOARD_MOTOR_LEFT_RPWM_GPIO,
        .lpwm_gpio = BOARD_MOTOR_LEFT_LPWM_GPIO,
        .r_en_gpio = BOARD_MOTOR_LEFT_R_EN_GPIO,
        .l_en_gpio = BOARD_MOTOR_LEFT_L_EN_GPIO,
        .rpwm_channel = BOARD_MOTOR_LEFT_RPWM_CHANNEL,
        .lpwm_channel = BOARD_MOTOR_LEFT_LPWM_CHANNEL,
        .invert = false,
    },
    .right = {
        .rpwm_gpio = BOARD_MOTOR_RIGHT_RPWM_GPIO,
        .lpwm_gpio = BOARD_MOTOR_RIGHT_LPWM_GPIO,
        .r_en_gpio = BOARD_MOTOR_RIGHT_R_EN_GPIO,
        .l_en_gpio = BOARD_MOTOR_RIGHT_L_EN_GPIO,
        .rpwm_channel = BOARD_MOTOR_RIGHT_RPWM_CHANNEL,
        .lpwm_channel = BOARD_MOTOR_RIGHT_LPWM_CHANNEL,
        .invert = false,
    },
    .timer = BOARD_MOTOR_LEDC_TIMER,
};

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

    ESP_RETURN_ON_ERROR(bts7960_init(&s_motor, &s_motor_cfg), TAG, "Falha ao inicializar as pontes H");
    s_deps.motor = bts7960_motor_create(&s_motor);

    sensor_distancia_t *sensores = sensor_distancia_iniciar_sensores();
    ESP_RETURN_ON_FALSE(sensores != NULL, ESP_ERR_INVALID_STATE, TAG, "Sensores de distância já inicializados");
    for (int i = 0; i < EVENTS_DISTANCE_SENSOR_COUNT; i++) {
        /* modo curto: ~1,3 m, 100 ms filtrado */
        ESP_RETURN_ON_FALSE(sensor_distancia_definir_modo_de_distancia(&sensores[i], 0), ESP_FAIL, TAG,
                            "Falha ao definir o modo do sensor de distância %d", i);
    }
    ESP_RETURN_ON_FALSE(sensor_distancia_iniciar_leitura(sensores, EVENTS_DISTANCE_SENSOR_COUNT), ESP_FAIL, TAG,
                        "Falha ao iniciar a leitura dos sensores de distância"); /* modo contínuo */
    for (int i = 0; i < EVENTS_DISTANCE_SENSOR_COUNT; i++) {
        s_deps.distance[i] = sensor_distancia_como_interface(&sensores[i]);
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
