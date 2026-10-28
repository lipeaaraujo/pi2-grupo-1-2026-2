#include "application.h"
#include "boundary_sensor.h"
#include "esp_err.h"
#include "events.h"
#include "freertos/idf_additions.h"
#include "freertos/projdefs.h"
#include "portmacro.h"
#include <stdint.h>
#include "esp_timer.h"

#define BOUNDARY_PERIOD_MS 10

void boundary_task(void *arg)
{
    const boundary_sensor_t *sensors = arg;
    events_boundary_data_t data = {0};
    TickType_t last_wake = xTaskGetTickCount();

    for (;;) {
        for (int i = 0; i < EVENTS_BOUNDARY_SENSOR_COUNT; i++) {
            data.valid[i] = boundary_sensor_is_on_boundary(&sensors[i], &data.on_boundary[i]) == ESP_OK;
        }
        data.timestamp_ms = (uint32_t)(esp_timer_get_time() / 1000);
        events_publish_boundary(&data);
        vTaskDelayUntil(&last_wake, pdMS_TO_TICKS(BOUNDARY_PERIOD_MS));
    }
}
