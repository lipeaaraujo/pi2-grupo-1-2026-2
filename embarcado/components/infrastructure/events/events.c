#include "events.h"
#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "logging.h"

#include "freertos/queue.h"
#include "freertos/semphr.h"

static const char *TAG = "events";

#define SENSOR_QUEUE_CAPACITY 1

static QueueHandle_t s_boundary_queue = NULL;
static QueueHandle_t s_distance_queue = NULL;
static SemaphoreHandle_t s_i2c_mutex = NULL;

esp_err_t events_init(void)
{
    if (s_boundary_queue == NULL) {
        s_boundary_queue = xQueueCreate(SENSOR_QUEUE_CAPACITY, sizeof(events_boundary_data_t));
        if (s_boundary_queue == NULL) {
            ESP_LOGE(TAG, "Falha ao alocar fila de dados dos sensores de borda");
            return ESP_ERR_NO_MEM;
        }
    }

    if (s_distance_queue == NULL) {
        s_distance_queue = xQueueCreate(SENSOR_QUEUE_CAPACITY, sizeof(events_distance_data_t));
        if (s_distance_queue == NULL) {
            ESP_LOGE(TAG, "Falha ao alocar fila de dados dos sensores de distância");
            return ESP_ERR_NO_MEM;
        }
    }

    if (s_i2c_mutex == NULL) {
        s_i2c_mutex = xSemaphoreCreateMutex();
        if (s_i2c_mutex == NULL) {
            ESP_LOGE(TAG, "Falha ao alocar mutex de sincronização I2C");
            return ESP_ERR_NO_MEM;
        }
    }

    ESP_LOGI(TAG, "Infraestrutura de eventos inicializada com sucesso");
    return ESP_OK;
}

esp_err_t events_publish_boundary(const events_boundary_data_t *data)
{
    if (data == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    if (s_boundary_queue == NULL) {
        return ESP_ERR_INVALID_STATE;
    }

    xQueueOverwrite(s_boundary_queue, data);
    return ESP_OK;
}

esp_err_t events_wait_boundary(events_boundary_data_t *data, uint32_t timeout_ms)
{
    if (data == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    if (s_boundary_queue == NULL) {
        return ESP_ERR_INVALID_STATE;
    }

    TickType_t ticks = (timeout_ms == UINT32_MAX) ? portMAX_DELAY : pdMS_TO_TICKS(timeout_ms);
    return xQueueReceive(s_boundary_queue, data, ticks) == pdTRUE ? ESP_OK : ESP_ERR_TIMEOUT;
}

esp_err_t events_publish_distance(const events_distance_data_t *data)
{
    if (data == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    if (s_distance_queue == NULL) {
        return ESP_ERR_INVALID_STATE;
    }

    xQueueOverwrite(s_distance_queue, data);
    return ESP_OK;
}

esp_err_t events_peek_distance(events_distance_data_t *data)
{
    if (data == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    if (s_distance_queue == NULL) {
        return ESP_ERR_INVALID_STATE;
    }

    return xQueuePeek(s_distance_queue, data, 0) == pdTRUE ? ESP_OK : ESP_ERR_NOT_FOUND;
}

esp_err_t events_i2c_mutex_take(uint32_t timeout_ms)
{
    if (s_i2c_mutex == NULL) {
        return ESP_ERR_INVALID_STATE;
    }

    TickType_t ticks = (timeout_ms == UINT32_MAX) ? portMAX_DELAY : pdMS_TO_TICKS(timeout_ms);
    BaseType_t res = xSemaphoreTake(s_i2c_mutex, ticks);

    return (res == pdTRUE) ? ESP_OK : ESP_ERR_TIMEOUT;
}

esp_err_t events_i2c_mutex_give(void)
{
    if (s_i2c_mutex == NULL) {
        return ESP_ERR_INVALID_STATE;
    }

    BaseType_t res = xSemaphoreGive(s_i2c_mutex);
    return (res == pdTRUE) ? ESP_OK : ESP_FAIL;
}
