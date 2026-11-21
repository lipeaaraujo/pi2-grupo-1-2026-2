#include "events.h"
#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "logging.h"

#include "freertos/queue.h"

static const char *TAG = "events";

#define SENSOR_QUEUE_CAPACITY 1

static QueueHandle_t s_boundary_queue = NULL;
static QueueHandle_t s_distance_queue = NULL;
static QueueHandle_t s_control_status_queue = NULL;
static QueueHandle_t s_health_queue = NULL;

/* Mailboxes do painel: publicar sobrescreve, ler copia sem consumir. */
static esp_err_t mailbox_publish(QueueHandle_t q, const void *data)
{
    if (data == NULL) {
        return ESP_ERR_INVALID_ARG;
    }
    if (q == NULL) {
        return ESP_ERR_INVALID_STATE;
    }
    xQueueOverwrite(q, data);
    return ESP_OK;
}

static esp_err_t mailbox_peek(QueueHandle_t q, void *data)
{
    if (data == NULL) {
        return ESP_ERR_INVALID_ARG;
    }
    if (q == NULL) {
        return ESP_ERR_INVALID_STATE;
    }
    return xQueuePeek(q, data, 0) == pdTRUE ? ESP_OK : ESP_ERR_NOT_FOUND;
}

esp_err_t events_init(void)
{
    s_boundary_queue = xQueueCreate(SENSOR_QUEUE_CAPACITY, sizeof(events_boundary_data_t));
    if (s_boundary_queue == NULL) {
        ESP_LOGE(TAG, "Falha ao alocar fila de dados dos sensores de borda");
        return ESP_ERR_NO_MEM;
    }

    s_distance_queue = xQueueCreate(SENSOR_QUEUE_CAPACITY, sizeof(events_distance_data_t));
    if (s_distance_queue == NULL) {
        ESP_LOGE(TAG, "Falha ao alocar fila de dados dos sensores de distância");
        return ESP_ERR_NO_MEM;
    }

    s_control_status_queue = xQueueCreate(SENSOR_QUEUE_CAPACITY, sizeof(events_control_status_t));
    if (s_control_status_queue == NULL) {
        ESP_LOGE(TAG, "Falha ao alocar fila de status do controle");
        return ESP_ERR_NO_MEM;
    }

    s_health_queue = xQueueCreate(SENSOR_QUEUE_CAPACITY, sizeof(events_health_data_t));
    if (s_health_queue == NULL) {
        ESP_LOGE(TAG, "Falha ao alocar fila de corrente/temperatura");
        return ESP_ERR_NO_MEM;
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

esp_err_t events_publish_control_status(const events_control_status_t *data)
{
    return mailbox_publish(s_control_status_queue, data);
}

esp_err_t events_peek_control_status(events_control_status_t *data)
{
    return mailbox_peek(s_control_status_queue, data);
}

esp_err_t events_publish_health(const events_health_data_t *data)
{
    return mailbox_publish(s_health_queue, data);
}

esp_err_t events_peek_health(events_health_data_t *data)
{
    return mailbox_peek(s_health_queue, data);
}
