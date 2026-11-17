#include "application.h"
#include "board.h"
#include "bts7960.h"
#include "esp_check.h"
#include "esp_err.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "events.h"
#include "freertos/idf_additions.h"
#include "freertos/projdefs.h"
#include "logging.h"
#include "vl53l1x_dist.h"
#include "sg90.h"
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

/* Começa liberado para não atrapalhar a descida da rampa. */
static sg90_t s_ramp_servo[BOARD_RAMP_SERVO_COUNT];
static const sg90_config_t s_ramp_servo_cfg[BOARD_RAMP_SERVO_COUNT] = {
    {
        .gpio = BOARD_RAMP_SERVO_LEFT_GPIO,
        .channel = BOARD_RAMP_SERVO_LEFT_CHANNEL,
        .timer = BOARD_RAMP_SERVO_LEDC_TIMER,
        .min_us = BOARD_RAMP_SERVO_MIN_US,
        .max_us = BOARD_RAMP_SERVO_MAX_US,
        .initial_deg = BOARD_RAMP_SERVO_RELEASED_DEG,
    },
    {
        .gpio = BOARD_RAMP_SERVO_RIGHT_GPIO,
        .channel = BOARD_RAMP_SERVO_RIGHT_CHANNEL,
        .timer = BOARD_RAMP_SERVO_LEDC_TIMER,
        .min_us = BOARD_RAMP_SERVO_MIN_US,
        .max_us = BOARD_RAMP_SERVO_MAX_US,
        .initial_deg = BOARD_RAMP_SERVO_RELEASED_DEG,
    },
};

/* Ordem dos índices: ver BOARD_BORDA_*_GPIO em board.h. */
static tcrt5000_t s_borda[EVENTS_BOUNDARY_SENSOR_COUNT];
static const gpio_num_t s_borda_gpio[EVENTS_BOUNDARY_SENSOR_COUNT] = {
    BOARD_BORDA_0_GPIO,
    BOARD_BORDA_1_GPIO,
    BOARD_BORDA_2_GPIO,
    BOARD_BORDA_3_GPIO,
};

/* Ordem dos índices: ver events_distance_idx_t em events.h. */
static vl53l1x_dist_t s_dist[EVENTS_DISTANCE_SENSOR_COUNT];
static const uint8_t s_dist_canal[EVENTS_DISTANCE_SENSOR_COUNT] = {
    BOARD_DIST_0_MUX_CANAL,
    BOARD_DIST_1_MUX_CANAL,
    BOARD_DIST_2_MUX_CANAL,
};

uint32_t app_now_ms(void)
{
    return (uint32_t)(esp_timer_get_time() / 1000);
}

esp_err_t application_init(void)
{
    ESP_RETURN_ON_ERROR(logging_init(), TAG, "Falha ao inicializar o logging");
    ESP_RETURN_ON_ERROR(events_init(), TAG, "Falha ao inicializar infra de eventos");
    ESP_RETURN_ON_ERROR(board_init(), TAG, "Falha ao inicializar a placa");

    /* Logs de debug por módulo: descomente para ativar (precisa de CONFIG_LOG_MAXIMUM_LEVEL >= Debug). */
    // esp_log_level_set("application", ESP_LOG_DEBUG);
    // esp_log_level_set("board", ESP_LOG_DEBUG);
    // esp_log_level_set("events", ESP_LOG_DEBUG);
    // esp_log_level_set("logging", ESP_LOG_DEBUG);
    // esp_log_level_set("control", ESP_LOG_DEBUG);       /* estado + motores a cada 1 s */
    // esp_log_level_set("boundary_task", ESP_LOG_DEBUG);    /* leituras dos sensores de borda */
    // esp_log_level_set("distance_task", ESP_LOG_DEBUG);    /* leituras dos sensores de distância */
    // esp_log_level_set("bts7960", ESP_LOG_DEBUG);       /* ponte H */
    // esp_log_level_set("sg90", ESP_LOG_DEBUG);
    // esp_log_level_set("tcrt5000", ESP_LOG_DEBUG);
    // esp_log_level_set("vl53l1x_dist", ESP_LOG_DEBUG);
    ESP_RETURN_ON_ERROR(bts7960_init(&s_motor, &s_motor_cfg), TAG, "Falha ao inicializar as pontes H");
    s_deps.motor = bts7960_motor_create(&s_motor);

    for (int i = 0; i < BOARD_RAMP_SERVO_COUNT; i++) {
        ESP_RETURN_ON_ERROR(sg90_init(&s_ramp_servo[i], &s_ramp_servo_cfg[i]), TAG,
                            "Falha ao inicializar o servo da rampa %d", i);
        s_deps.ramp_servo[i] = sg90_servo_create(&s_ramp_servo[i]);
    }

    for (int i = 0; i < EVENTS_DISTANCE_SENSOR_COUNT; i++) {
        ESP_RETURN_ON_ERROR(vl53l1x_dist_init(&s_dist[i], board_i2c_bus(), s_dist_canal[i]), TAG,
                            "Falha ao inicializar o sensor de distância %d (canal %u)", i, s_dist_canal[i]);
        s_deps.distance[i] = vl53l1x_dist_create(&s_dist[i]);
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

    ESP_LOGI(TAG, "Aplicação iniciada");
    return ESP_OK;
}
