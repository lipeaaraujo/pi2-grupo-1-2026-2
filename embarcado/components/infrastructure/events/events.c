#include "events.h"
#include "logging.h"

#include "freertos/FreeRTOS.h"
#include "freertos/event_groups.h"
#include "freertos/queue.h"
#include "freertos/semphr.h"

static const char *TAG = "events";

#define SENSOR_QUEUE_CAPACITY 2

static QueueHandle_t s_sensor_queue = NULL;
static EventGroupHandle_t s_fight_events = NULL;
static SemaphoreHandle_t s_i2c_mutex = NULL;

esp_err_t events_init(void)
{
    if (s_sensor_queue == NULL) {
        s_sensor_queue = xQueueCreate(SENSOR_QUEUE_CAPACITY, sizeof(events_sensor_data_t));
        if (s_sensor_queue == NULL) {
            ESP_LOGE(TAG, "Falha ao alocar fila de leituras de sensores");
            return ESP_ERR_NO_MEM;
        }
    }

    if (s_fight_events == NULL) {
        s_fight_events = xEventGroupCreate();
        if (s_fight_events == NULL) {
            ESP_LOGE(TAG, "Falha ao alocar event group de controle da luta");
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

esp_err_t events_send_sensor_data(const events_sensor_data_t *data, uint32_t timeout_ms)
{
    if (s_sensor_queue == NULL) {
        return ESP_ERR_INVALID_STATE;
    }
    if (data == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    TickType_t ticks = (timeout_ms == UINT32_MAX) ? portMAX_DELAY : pdMS_TO_TICKS(timeout_ms);
    BaseType_t res = xQueueSend(s_sensor_queue, data, ticks);

    return (res == pdTRUE) ? ESP_OK : ESP_ERR_TIMEOUT;
}

esp_err_t events_receive_sensor_data(events_sensor_data_t *data, uint32_t timeout_ms)
{
    if (s_sensor_queue == NULL) {
        return ESP_ERR_INVALID_STATE;
    }
    if (data == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    TickType_t ticks = (timeout_ms == UINT32_MAX) ? portMAX_DELAY : pdMS_TO_TICKS(timeout_ms);
    BaseType_t res = xQueueReceive(s_sensor_queue, data, ticks);

    return (res == pdTRUE) ? ESP_OK : ESP_ERR_TIMEOUT;
}

esp_err_t events_set_fight_bits(uint32_t bits)
{
    if (s_fight_events == NULL) {
        return ESP_ERR_INVALID_STATE;
    }

    xEventGroupSetBits(s_fight_events, (EventBits_t)bits);
    return ESP_OK;
}

esp_err_t events_clear_fight_bits(uint32_t bits)
{
    if (s_fight_events == NULL) {
        return ESP_ERR_INVALID_STATE;
    }

    xEventGroupClearBits(s_fight_events, (EventBits_t)bits);
    return ESP_OK;
}

uint32_t events_get_fight_bits(void)
{
    if (s_fight_events == NULL) {
        return 0;
    }

    return (uint32_t)xEventGroupGetBits(s_fight_events);
}

esp_err_t events_wait_fight_bits(uint32_t bits_to_wait_for,
                                bool clear_on_exit,
                                bool wait_for_all,
                                uint32_t timeout_ms,
                                uint32_t *bits_out)
{
    if (s_fight_events == NULL) {
        return ESP_ERR_INVALID_STATE;
    }

    TickType_t ticks = (timeout_ms == UINT32_MAX) ? portMAX_DELAY : pdMS_TO_TICKS(timeout_ms);
    EventBits_t res = xEventGroupWaitBits(s_fight_events,
                                          (EventBits_t)bits_to_wait_for,
                                          clear_on_exit ? pdTRUE : pdFALSE,
                                          wait_for_all ? pdTRUE : pdFALSE,
                                          ticks);

    if (bits_out != NULL) {
        *bits_out = (uint32_t)res;
    }

    if (wait_for_all) {
        return ((res & bits_to_wait_for) == bits_to_wait_for) ? ESP_OK : ESP_ERR_TIMEOUT;
    }

    return ((res & bits_to_wait_for) != 0) ? ESP_OK : ESP_ERR_TIMEOUT;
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

