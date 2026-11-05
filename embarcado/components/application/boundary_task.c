#include "application.h"
#include "boundary_sensor.h"
#include "esp_err.h"
#include "events.h"
#include "freertos/idf_additions.h"
#include "freertos/projdefs.h"
#include "portmacro.h"
#include <stdint.h>
#include "esp_timer.h"
#include "logging.h"
#include <string.h>

#define BOUNDARY_PERIOD_MS 10

static const char *TAG = "boundary_task";

void boundary_task(void *arg)
{
    const boundary_sensor_t *sensors = arg;
    events_boundary_data_t data = {0};
    events_boundary_data_t anterior = {0};
    bool primeira = true;
    TickType_t last_wake = xTaskGetTickCount();

    for (;;) {
        for (int i = 0; i < EVENTS_BOUNDARY_SENSOR_COUNT; i++) {
            data.valid[i] = boundary_sensor_is_on_boundary(&sensors[i], &data.on_boundary[i]) == ESP_OK;
        }
        data.timestamp_ms = (uint32_t)(esp_timer_get_time() / 1000);
        /* Só loga quando algo muda (a task roda a 100 Hz). */
        if (primeira || memcmp(data.on_boundary, anterior.on_boundary, sizeof(data.on_boundary)) != 0 ||
            memcmp(data.valid, anterior.valid, sizeof(data.valid)) != 0) {
            ESP_LOGD(TAG, "borda=[%d %d %d %d] valid=[%d %d %d %d]", data.on_boundary[0], data.on_boundary[1],
                     data.on_boundary[2], data.on_boundary[3], data.valid[0], data.valid[1], data.valid[2],
                     data.valid[3]);
        }
        anterior = data;
        primeira = false;
        events_publish_boundary(&data);
        vTaskDelayUntil(&last_wake, pdMS_TO_TICKS(BOUNDARY_PERIOD_MS));
    }
}
