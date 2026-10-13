#include "application.h"
#include "esp_err.h"
#include "esp_log.h"
#include "events.h"
#include "freertos/idf_additions.h"
#include "freertos/projdefs.h"
#include "motor.h"
#include <stdint.h>
#include "strategy.h"
#include "esp_timer.h"

#define START_DELAY_MS 5000
#define CONTROL_WATCHDOG_MS 50

static const char *TAG = "control";

static uint32_t now_ms(void) {
    return (uint32_t)(esp_timer_get_time() / 1000);
}

void control_task(void *arg)
{
    app_deps_t *deps = arg;

    motor_stop(&deps->motor);
    // TODO: apagar LEDs
    ESP_LOGI(TAG, "STANDBY: aguardando botão de largada");
    events_wait_fight_bits(EVENTS_FIGHT_BIT_START_TRIGGER, true, true, UINT32_MAX, NULL);

    ESP_LOGI(TAG, "ESPERA: 5s");
    // TODO: acender o LED vermelho
    vTaskDelay(pdMS_TO_TICKS(START_DELAY_MS));
    // TODO(DD3): checar saúde dos sensores

    ESP_LOGI(TAG, "LUTA");
    strategy_t strategy;
    strategy_init(&strategy);
    events_boundary_data_t boundary;
    events_distance_data_t distance;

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
            ESP_LOGI(TAG, "estado %d -> %d", before, strategy.state);
        }
        motor_set_speed(&deps->motor, cmd.left, cmd.right);
    }
}
