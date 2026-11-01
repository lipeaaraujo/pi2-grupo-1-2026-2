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
#include "esp_timer.h"
#include "board.h"

#define START_DELAY_MS 5000
#define CONTROL_WATCHDOG_MS 50
#define ERROR_LOG_PERIOD_MS 1000

static const char *TAG = "control";

static uint32_t now_ms(void) {
    return (uint32_t)(esp_timer_get_time() / 1000);
}

void init_leds(void) {
    gpio_pad_select_gpio(BOARD_LED_RED_GPIO);
    gpio_set_direction(BOARD_LED_RED_GPIO, GPIO_MODE_OUTPUT);

    gpio_pad_select_gpio(BOARD_LED_GREEN_GPIO);
    gpio_set_direction(BOARD_LED_GREEN_GPIO, GPIO_MODE_OUTPUT);
}

void control_task(void *arg)
{
    app_deps_t *deps = arg;

    motor_stop(&deps->motor);

    // realiza a configuracao dos pinos para os leds
    init_leds();

    // apagar LEDs
    gpio_set_level(BOARD_LED_GREEN_GPIO, 0);
    gpio_set_level(BOARD_LED_RED_GPIO, 0);

    ESP_LOGI(TAG, "STANDBY: aguardando botão de largada");
    events_wait_fight_bits(EVENTS_FIGHT_BIT_START_TRIGGER, true, true, UINT32_MAX, NULL);
    
    // acende o LED vermelho
    gpio_set_level(BOARD_LED_RED_GPIO, 1);
    ESP_LOGI(TAG, "ESPERA: 5s");

    vTaskDelay(pdMS_TO_TICKS(START_DELAY_MS));
    // TODO(DD3): checar saúde dos sensores

    ESP_LOGI(TAG, "LUTA");
    // apagar o LED vermelho e acender o verde
    gpio_set_level(BOARD_LED_RED_GPIO, 0);

    gpio_set_level(BOARD_LED_GREEN_GPIO, 1);

    // TODO: acionar descida da rampa (RF21). Ainda não se sabe se a rampa é acionada por software.

    strategy_t strategy;
    strategy_init(&strategy);
    events_boundary_data_t boundary;
    events_distance_data_t distance;
    uint32_t motor_errors = 0;
    uint32_t last_error_log_ms = 0;

    for (;;) {
        if (events_wait_boundary(&boundary, CONTROL_WATCHDOG_MS) != ESP_OK) {
            motor_stop(&deps->motor);
            continue;
        }
        bool has_distance = events_peek_distance(&distance) == ESP_OK;
        strategy_input_t in = { &boundary, has_distance ? &distance : NULL, now_ms() };
        strategy_state_t before = strategy.state;
        strategy_cmd_t cmd = strategy_step(&strategy, &in);
        if (strategy.state != before) {
            ESP_LOGD(TAG, "estado %d -> %d", before, strategy.state);
        }
        if (motor_set_speed(&deps->motor, cmd.left, cmd.right) != ESP_OK) {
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
