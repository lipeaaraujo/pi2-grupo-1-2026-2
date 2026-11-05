
#include "application.h"
#include "boundary_sensor.h"
#include "distance_sensor.h"
#include "esp_err.h"
#include "events.h"
#include "freertos/idf_additions.h"
#include "freertos/projdefs.h"
#include "portmacro.h"
#include <stdint.h>
#include <string.h>
#include "esp_timer.h"
#include "logging.h"

#define DISTANCE_MIN_PERIOD_MS 10

static const char *TAG = "distance_task";

void distance_task(void *arg)
{
    const distance_sensor_t *sensors = arg;
    events_distance_data_t data = {0};
    events_distance_data_t anterior = {0};
    bool primeira = true;
    bool estava_valido[EVENTS_DISTANCE_SENSOR_COUNT];
    for (int i = 0; i < EVENTS_DISTANCE_SENSOR_COUNT; i++) {
        estava_valido[i] = true;
    }

    for (;;) {
        for (int i = 0; i < EVENTS_DISTANCE_SENSOR_COUNT; i++) {
            esp_err_t err = distance_sensor_read_mm(&sensors[i], &data.distance_mm[i]);
            data.valid[i] = err == ESP_OK;
            if (!data.valid[i] && estava_valido[i]) {
                ESP_LOGW(TAG, "Falha de leitura no sensor de distância %d: %s", i, esp_err_to_name(err));
            }
            estava_valido[i] = data.valid[i];
        }
        data.timestamp_ms = (uint32_t)(esp_timer_get_time() / 1000);
        /* Só loga quando algo muda (a task roda a 100 Hz). */
        if (primeira || memcmp(data.distance_mm, anterior.distance_mm, sizeof(data.distance_mm)) != 0 ||
            memcmp(data.valid, anterior.valid, sizeof(data.valid)) != 0) {
            ESP_LOGD(TAG, "mm=[%u %u %u] valid=[%d %d %d] (frente, esq, dir)", data.distance_mm[DIST_FRONT],
                     data.distance_mm[DIST_LEFT], data.distance_mm[DIST_RIGHT], data.valid[DIST_FRONT],
                     data.valid[DIST_LEFT], data.valid[DIST_RIGHT]);
        }
        anterior = data;
        primeira = false;
        events_publish_distance(&data);
        vTaskDelay(pdMS_TO_TICKS(DISTANCE_MIN_PERIOD_MS)); /* sem isso a task ocupa a CPU e o watchdog reinicia */
    }
}
