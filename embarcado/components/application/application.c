#include "application.h"
#include "esp_log.h"

static const char *TAG = "application";

esp_err_t application_init(void) {
    ESP_LOGI(TAG, "Application initialized");

    return ESP_OK;
}

esp_err_t application_start(void) {
    ESP_LOGI(TAG, "Application started");

    return ESP_OK;
}