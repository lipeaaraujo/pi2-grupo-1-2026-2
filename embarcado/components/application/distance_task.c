#include <stdatomic.h>
#include <string.h>

#include "application.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/task.h"
#include "logging.h"

#define DISTANCE_MIN_PERIOD_MS 10

static const char *TAG = "distance_task";

/* Pedido de distance_task_run: só uma chamada por vez (task do servidor HTTP). */
static _Atomic(distance_task_fn) s_pedido;
static void *s_pedido_arg;
static SemaphoreHandle_t s_pedido_feito;

void distance_task_run(distance_task_fn fn, void *arg)
{
    if (s_pedido_feito == NULL) {
        s_pedido_feito = xSemaphoreCreateBinary();
    }
    s_pedido_arg = arg;
    atomic_store(&s_pedido, fn);
    xSemaphoreTake(s_pedido_feito, portMAX_DELAY);
}

void distance_task(void *arg)
{
    const distance_sensor_t *sensors = arg;
    events_distance_data_t data = {0};
    events_distance_data_t anterior = {0};
    bool primeira = true;
    for (int i = 0; i < EVENTS_DISTANCE_SENSOR_COUNT; i++) {
        anterior.valid[i] = true; /* loga a falha já na primeira leitura */
    }

    for (;;) {
        for (int i = 0; i < EVENTS_DISTANCE_SENSOR_COUNT; i++) {
            esp_err_t err = distance_sensor_read_mm(&sensors[i], &data.distance_mm[i]);
            data.valid[i] = err == ESP_OK;
            if (!data.valid[i] && anterior.valid[i]) {
                ESP_LOGW(TAG, "Falha de leitura no sensor de distância %d: %s", i, esp_err_to_name(err));
            }
        }
        data.timestamp_ms = app_now_ms();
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

        distance_task_fn fn = atomic_load(&s_pedido);
        if (fn != NULL) {
            fn(s_pedido_arg);
            atomic_store(&s_pedido, NULL);
            xSemaphoreGive(s_pedido_feito);
        }
        vTaskDelay(pdMS_TO_TICKS(DISTANCE_MIN_PERIOD_MS)); /* sem isso a task ocupa a CPU e o watchdog reinicia */
    }
}
