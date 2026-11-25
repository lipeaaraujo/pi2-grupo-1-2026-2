/*
 * Teste de velocidade: espera DELAY_MS, liga os motores a VELOCIDADE_PCT % (sem rampa) por TEMPO_MS e freia.
 * Medir a distância percorrida (ou o ângulo, no giro) e dividir pelo tempo mostrado no log.
 *
 * Uso (de embarcado/teste_velocidade): idf.py flash monitor.
 * Para voltar a lutar, gravar de novo o firmware principal (embarcado/).
 */
#include <inttypes.h>

#include "board.h"
#include "bts7960.h"
#include "esp_err.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "motor.h"

#define VELOCIDADE_PCT 60   /* -100..100 (negativo = ré) */
#define GIRO           0    /* 1 = gira no lugar (anti-horário) em vez de andar reto */
#define TEMPO_MS       1000 /* tempo com os motores ligados */
#define DELAY_MS       5000 /* espera depois de ligar */

_Static_assert(VELOCIDADE_PCT >= -MOTOR_SPEED_MAX && VELOCIDADE_PCT <= MOTOR_SPEED_MAX, "VELOCIDADE_PCT fora da faixa");

static const char *TAG = "teste_velocidade";

/* Cópia de s_motor_cfg em components/application/application.c: manter igual (principalmente invert). */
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

void app_main(void)
{
    ESP_ERROR_CHECK(bts7960_init(&s_motor, &s_motor_cfg));
    motor_t motor = bts7960_motor_create(&s_motor);
    const int left = GIRO ? -VELOCIDADE_PCT : VELOCIDADE_PCT; /* anti-horário = (-v, +v) */
    const int right = VELOCIDADE_PCT;

    ESP_LOGW(TAG, "%s a %d%% por %d ms, começa em %d ms", GIRO ? "Giro no lugar" : "Reta", VELOCIDADE_PCT, TEMPO_MS,
             DELAY_MS);
    vTaskDelay(pdMS_TO_TICKS(DELAY_MS));

    int64_t inicio_us = esp_timer_get_time();
    esp_err_t err = motor_set_speed(&motor, left, right);
    if (err == ESP_OK) {
        vTaskDelay(pdMS_TO_TICKS(TEMPO_MS));
    }
    ESP_ERROR_CHECK(motor_stop(&motor));
    int64_t ligado_ms = (esp_timer_get_time() - inicio_us) / 1000;
    ESP_ERROR_CHECK(err);

    ESP_LOGW(TAG, "Fim: motores ligados por %" PRId64 " ms. Velocidade média = distância (ou ângulo) / esse tempo",
             ligado_ms);
}
