#include "application.h"

#include <stdarg.h>
#include <stdatomic.h>
#include <stdio.h>

#include "acs712.h"
#include "board.h"
#include "bts7960.h"
#include "sdkconfig.h"
#include "telemetry.h"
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
        .invert = true,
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

/* Ordem dos índices: ver events_current_idx_t em events.h. */
static acs712_t s_corrente[EVENTS_CURRENT_SENSOR_COUNT];
static const gpio_num_t s_corrente_gpio[EVENTS_CURRENT_SENSOR_COUNT] = {
    BOARD_ACS712_LEFT_GPIO,
    BOARD_ACS712_RIGHT_GPIO,
};

#define INIT_FAILURES_MAX 8
#define INIT_FAILURE_LEN 96
static char s_init_failures[INIT_FAILURES_MAX][INIT_FAILURE_LEN];
static size_t s_init_failure_count;

/* Com o painel, os motores começam desligados e a luta só começa quando alguém liga pelo painel: o robô não sai
 * andando antes de dar tempo de conectar. Sem o painel não há como ligar, então começam ligados. */
#if CONFIG_BUMBLEBEE_TELEMETRY_WIFI
#define MOTORES_LIGADOS_NO_BOOT false
#else
#define MOTORES_LIGADOS_NO_BOOT true
#endif

/* Escrito pelo servidor HTTP (core 0), lido pelo controle (core 1). */
static atomic_bool s_motors_enabled = MOTORES_LIGADOS_NO_BOOT;

void app_set_motors_enabled(bool enable)
{
    if (atomic_exchange(&s_motors_enabled, enable) != enable) {
        ESP_LOGW(TAG, "Motores %s pelo painel", enable ? "LIGADOS" : "DESLIGADOS");
    }
}

static uint16_t s_matriz[EVENTS_DISTANCE_SENSOR_COUNT][VL53L1X_MATRIZ_N][VL53L1X_MATRIZ_N];
static bool s_matriz_ok[EVENTS_DISTANCE_SENSOR_COUNT];

static void le_matrizes(void *arg)
{
    for (int i = 0; i < EVENTS_DISTANCE_SENSOR_COUNT; i++) {
        s_matriz_ok[i] = vl53l1x_dist_matriz(&s_dist[i], s_matriz[i]) == ESP_OK;
    }
}

size_t app_matriz_json(char *buf, size_t len)
{
    if (app_motors_enabled()) {
        return snprintf(buf, len, "{\"erro\":\"desligue os motores para ler a matriz\"}");
    }
    distance_task_run(le_matrizes, NULL);

    /* {"n":4,"mm":[[linha 0 ... linha n-1, null = nada] ou null se o sensor falhou, ...]}, na ordem de DIST_*. */
    size_t n = snprintf(buf, len, "{\"n\":%d,\"mm\":[", VL53L1X_MATRIZ_N);
    for (int i = 0; i < EVENTS_DISTANCE_SENSOR_COUNT && n < len; i++) {
        n += snprintf(buf + n, len - n, "%s%s", i ? "," : "", s_matriz_ok[i] ? "[" : "null");
        for (int z = 0; s_matriz_ok[i] && z < VL53L1X_MATRIZ_N * VL53L1X_MATRIZ_N && n < len; z++) {
            uint16_t v = s_matriz[i][z / VL53L1X_MATRIZ_N][z % VL53L1X_MATRIZ_N];
            n += v == DISTANCE_SENSOR_NO_TARGET ? snprintf(buf + n, len - n, "%snull", z ? "," : "")
                                                : snprintf(buf + n, len - n, "%s%u", z ? "," : "", v);
        }
        if (s_matriz_ok[i] && n < len) {
            n += snprintf(buf + n, len - n, "]");
        }
    }
    if (n < len) {
        n += snprintf(buf + n, len - n, "]}");
    }
    return n < len ? n : len - 1;
}

bool app_motors_enabled(void)
{
    return atomic_load(&s_motors_enabled);
}

uint32_t app_now_ms(void)
{
    return (uint32_t)(esp_timer_get_time() / 1000);
}

void app_init_failure(const char *fmt, ...)
{
    char msg[INIT_FAILURE_LEN];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(msg, sizeof(msg), fmt, ap);
    va_end(ap);

    ESP_LOGE(TAG, "%s", msg);
    /* Só a task principal escreve, antes das tasks lerem: sem lock. */
    if (s_init_failure_count < INIT_FAILURES_MAX) {
        snprintf(s_init_failures[s_init_failure_count], INIT_FAILURE_LEN, "%s", msg);
        s_init_failure_count++;
    }
}

size_t app_init_failure_count(void)
{
    return s_init_failure_count;
}

const char *app_init_failure_get(size_t i)
{
    return i < s_init_failure_count ? s_init_failures[i] : "";
}

/* Sensores do painel: falha aqui não impede a luta, então não reinicia o chip. */
static void health_init(void)
{
    const acs712_config_t acs_cfg = {
        .sensitivity_mv_per_a = BOARD_ACS712_MV_PER_A,
        .divider_num = BOARD_ACS712_DIVIDER_NUM,
        .divider_den = BOARD_ACS712_DIVIDER_DEN,
    };
    for (int i = 0; i < EVENTS_CURRENT_SENSOR_COUNT; i++) {
        acs712_config_t cfg = acs_cfg;
        cfg.gpio = s_corrente_gpio[i];
        esp_err_t err = acs712_init(&s_corrente[i], board_adc1_unit(), &cfg);
        s_deps.health.current_ok[i] = err == ESP_OK;
        if (err != ESP_OK) {
            app_init_failure("Sensor de corrente %d (GPIO %d): %s", i, (int)cfg.gpio, esp_err_to_name(err));
            continue;
        }
        s_deps.health.current[i] = acs712_create(&s_corrente[i]);
    }
}

esp_err_t application_init(void)
{
    esp_err_t err;

    err = logging_init();
    if (err != ESP_OK) {
        gpio_set_level(BOARD_LED_YELLOW_GPIO, 1);
        ESP_LOGE(TAG, "Falha ao inicializar o logging");
        return err;
    }

    err = events_init();
    if (err != ESP_OK) {
        gpio_set_level(BOARD_LED_YELLOW_GPIO, 1);
        ESP_LOGE(TAG, "Falha ao inicializar infra de eventos");
        return err;
    }

    err = board_init();
    if (err != ESP_OK) {
        gpio_set_level(BOARD_LED_YELLOW_GPIO, 1);
        ESP_LOGE(TAG, "Falha ao inicializar a placa");
        return err;
    }

    /* Logs de debug por módulo. */
    // esp_log_level_set("application", ESP_LOG_DEBUG);
    // esp_log_level_set("board", ESP_LOG_DEBUG);
    // esp_log_level_set("events", ESP_LOG_DEBUG);
    // esp_log_level_set("logging", ESP_LOG_DEBUG);
    // esp_log_level_set("control", ESP_LOG_DEBUG);
    // esp_log_level_set("boundary_task", ESP_LOG_DEBUG);
    // esp_log_level_set("distance_task", ESP_LOG_DEBUG);
    // esp_log_level_set("bts7960", ESP_LOG_DEBUG);
    // esp_log_level_set("sg90", ESP_LOG_DEBUG);
    // esp_log_level_set("tcrt5000", ESP_LOG_DEBUG);
    // esp_log_level_set("vl53l1x_dist", ESP_LOG_DEBUG);
    // esp_log_level_set("acs712", ESP_LOG_DEBUG);
    // esp_log_level_set("telemetry", ESP_LOG_DEBUG);
    // esp_log_level_set("telemetry_task", ESP_LOG_DEBUG);

    err = bts7960_init(&s_motor, &s_motor_cfg);
    if (err != ESP_OK) {
        gpio_set_level(BOARD_LED_YELLOW_GPIO, 1);
        ESP_LOGE(TAG, "Falha ao inicializar as pontes H");
        return err;
    }

    s_deps.motor = bts7960_motor_create(&s_motor);

    for (int i = 0; i < BOARD_RAMP_SERVO_COUNT; i++) {
        err = sg90_init(&s_ramp_servo[i], &s_ramp_servo_cfg[i]);

        if (err != ESP_OK) {
            gpio_set_level(BOARD_LED_YELLOW_GPIO, 1);
            ESP_LOGE(TAG,
                     "Falha ao inicializar o servo da rampa %d", i);
            return err;
        }

        s_deps.ramp_servo[i] = sg90_servo_create(&s_ramp_servo[i]);
    }

    for (int i = 0; i < EVENTS_DISTANCE_SENSOR_COUNT; i++) {
        err = vl53l1x_dist_init(&s_dist[i],
                               board_i2c_bus(),
                               s_dist_canal[i]);

        if (err != ESP_OK) {
            gpio_set_level(BOARD_LED_YELLOW_GPIO, 1);
            ESP_LOGE(TAG,
                     "Falha ao inicializar o sensor de distância %d (canal %u)",
                     i, s_dist_canal[i]);
            return err;
        }

        s_deps.distance[i] = vl53l1x_dist_create(&s_dist[i]);
    }

    for (int i = 0; i < EVENTS_BOUNDARY_SENSOR_COUNT; i++) {
        err = tcrt5000_init(&s_borda[i],
                           s_borda_gpio[i],
                           BOARD_BORDA_WHITE_LEVEL);

        if (err != ESP_OK) {
            gpio_set_level(BOARD_LED_YELLOW_GPIO, 1);
            ESP_LOGE(TAG,
                     "Falha ao inicializar o sensor de borda %d (GPIO %d)",
                     i, (int)s_borda_gpio[i]);
            return err;
        }

        s_deps.boundary[i] = tcrt5000_create(&s_borda[i]);
    }

    /* Depois das pontes H: o offset do ACS712 precisa dos motores parados. */
    health_init();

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

    /* Monitoramento: core 0 e prioridade baixa, longe do controle. Falha aqui não impede a luta. */
    if (xTaskCreatePinnedToCore(telemetry_task, "telemetry", 3072, &s_deps.health, 2, NULL, 0) != pdPASS) {
        app_init_failure("Falha ao iniciar a task de telemetria");
    }

#if CONFIG_BUMBLEBEE_TELEMETRY_WIFI
    const telemetry_config_t painel = {
        .ssid = CONFIG_BUMBLEBEE_TELEMETRY_SSID,
        .password = CONFIG_BUMBLEBEE_TELEMETRY_PASSWORD,
        .channel = CONFIG_BUMBLEBEE_TELEMETRY_CHANNEL,
        .status_json = app_status_json,
        .motors_enable = app_set_motors_enabled,
        .matriz_json = app_matriz_json,
    };
    esp_err_t err = telemetry_start(&painel);
    if (err != ESP_OK) {
        app_init_failure("Painel de log via Wi-Fi: %s", esp_err_to_name(err));
        app_set_motors_enabled(true); /* sem painel não há como ligar: segue para a luta como sem Wi-Fi */
    }
#else
    ESP_LOGI(TAG, "Painel de log via Wi-Fi desligado (CONFIG_BUMBLEBEE_TELEMETRY_WIFI)");
#endif

    ESP_LOGI(TAG, "Aplicação iniciada");
    return ESP_OK;
}
