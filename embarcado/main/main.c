#include "application.h"
#include "esp_log.h"

static const char *TAG = "main";

void app_main(void) {
    ESP_LOGI(TAG, "Starting application");

    application_init();
    application_start();
}
