#include "application.h"
#include "esp_err.h"
#include "events.h"
#include "logging.h"
#include "freertos/idf_additions.h"
#include "freertos/projdefs.h"
#include "motor.h"
#include <inttypes.h>
#include <stdint.h>
#include "strategy.h"
#include "speed_ramp.h"
#include "esp_timer.h"
#include "board.h"

#define START_DELAY_MS 5000
#define CONTROL_WATCHDOG_MS 50
#define ERROR_LOG_PERIOD_MS 1000
#define STATUS_LOG_PERIOD_MS 1000
/* Ré curta logo após a espera para jogar a rampa para frente por inércia — calibrar na arena. */
#define RAMPA_RE_SPEED 100
#define RAMPA_RE_MS    150

static const char *TAG = "control";

static uint32_t now_ms(void) {
    return (uint32_t)(esp_timer_get_time() / 1000);
}

static const char *state_name(strategy_state_t st)
{
    static const char *const names[] = {"PARADO", "FUGA", "ATAQUE", "REPOSICIONA", "BUSCA"};
    return (unsigned)st < sizeof(names) / sizeof(names[0]) ? names[st] : "?";
}

void control_task(void *arg)
{
    app_deps_t *deps = arg;

    motor_stop(&deps->motor);
    // LEDs já começam apagados (board_init)

    // acende o LED vermelho
    gpio_set_level(BOARD_LED_RED_GPIO, 1);
    ESP_LOGI(TAG, "ESPERA: 5s");

    vTaskDelay(pdMS_TO_TICKS(START_DELAY_MS));
    // TODO(DD3): checar saúde dos sensores

    ESP_LOGI(TAG, "LUTA");
    // apagar o LED vermelho e acender o verde
    gpio_set_level(BOARD_LED_RED_GPIO, 0);

    gpio_set_level(BOARD_LED_GREEN_GPIO, 1);

    // Descida da rampa (RF21): tranco de ré joga a rampa para frente. Bloqueante, mas é curto e o robô está longe da borda.
    motor_set_speed(&deps->motor, -RAMPA_RE_SPEED, -RAMPA_RE_SPEED);
    vTaskDelay(pdMS_TO_TICKS(RAMPA_RE_MS));

    // Teste de transição motor
//     for (int i=0; i<10; i++) {
//         motor_set_speed(&deps->motor, 100, 100);
//         vTaskDelay(pdMS_TO_TICKS(2000));
//
//         motor_set_speed(&deps->motor, -100, -100);
//         vTaskDelay(pdMS_TO_TICKS(2000));
//     }

    // Trava a rampa embaixo para ela não subir durante a luta.
    for (int i = 0; i < BOARD_RAMP_SERVO_COUNT; i++) {
        if (servo_set_angle(&deps->ramp_servo[i], BOARD_RAMP_SERVO_LOCKED_DEG) != ESP_OK) {
            ESP_LOGW(TAG, "Falha ao travar a rampa (servo %d)", i);
        }
    }

    strategy_t strategy;
    strategy_init(&strategy);
    events_boundary_data_t boundary;
    events_distance_data_t distance;
    uint32_t motor_errors = 0;
    uint32_t last_error_log_ms = 0;
    uint32_t last_status_log_ms = 0;
    /* Parte do tranco de ré. */
    speed_ramp_t ramp;
    speed_ramp_reset(&ramp, -RAMPA_RE_SPEED, -RAMPA_RE_SPEED, now_ms());

    for (;;) {
        if (events_wait_boundary(&boundary, CONTROL_WATCHDOG_MS) != ESP_OK) {
            /* Parada imediata, sem rampa: é a falha segura. */
            motor_stop(&deps->motor);
            speed_ramp_reset(&ramp, 0, 0, now_ms());
            continue;
        }
        bool has_distance = events_peek_distance(&distance) == ESP_OK;
        strategy_input_t in = { &boundary, has_distance ? &distance : NULL, now_ms() };
        strategy_state_t before = strategy.state;
        strategy_cmd_t cmd = strategy_step(&strategy, &in);
        if (strategy.state != before) {
            ESP_LOGD(TAG, "estado %d -> %d", before, strategy.state);
        }
        strategy_cmd_t out = speed_ramp_step(&ramp, cmd, in.now_ms);
        if (in.now_ms - last_status_log_ms >= STATUS_LOG_PERIOD_MS) {
            ESP_LOGD(TAG, "estado=%s cmd=(%d,%d) motor=(%d,%d)", state_name(strategy.state), cmd.left, cmd.right,
                     out.left, out.right);
            last_status_log_ms = in.now_ms;
        }
        if (motor_set_speed(&deps->motor, out.left, out.right) != ESP_OK) {
            motor_errors++;
        }
        /* Log no máximo 1x/s; não há recuperação definida para falha do motor. */
        if (motor_errors > 0 && in.now_ms - last_error_log_ms >= ERROR_LOG_PERIOD_MS) {
            ESP_LOGW(TAG, "%" PRIu32 " falhas em motor_set_speed desde o último aviso", motor_errors);
            motor_errors = 0;
            last_error_log_ms = in.now_ms;
        }
    }
}
