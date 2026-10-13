
#include "application.h"
#include "boundary_sensor.h"
#include "distance_sensor.h"
#include "esp_err.h"
#include "events.h"
#include "freertos/idf_additions.h"
#include "freertos/projdefs.h"
#include "portmacro.h"
#include <stdint.h>
#include "esp_timer.h"

#define DISTANCE_MIN_PERIOD_MS 10

void distance_task(void *arg)
{
    const distance_sensor_t *sensors = arg;
    events_distance_data_t data = {0};
    TickType_t last_wake = xTaskGetTickCount();

    for (;;) {
        for (int i = 0; i < EVENTS_DISTANCE_SENSOR_COUNT; i++) {
            data.valid[i] = distance_sensor_read_mm(&sensors[i], &data.distance_mm[i]) == ESP_OK;
        }
        data.timestamp_ms = (uint32_t)(esp_timer_get_time() / 1000);
        events_publish_distance(&data);
        vTaskDelayUntil(&last_wake, pdMS_TO_TICKS(DISTANCE_MIN_PERIOD_MS));
    }
}
