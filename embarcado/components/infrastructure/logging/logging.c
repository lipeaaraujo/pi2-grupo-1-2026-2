#include "logging.h"

#include "esp_system.h"

static const char *TAG = "logging";

static const char *reset_reason_str(esp_reset_reason_t reason)
{
    switch (reason) {
    case ESP_RST_POWERON:  return "ligado na energia";
    case ESP_RST_SW:       return "reinício por software";
    case ESP_RST_PANIC:    return "erro fatal no código (panic)";
    case ESP_RST_INT_WDT:
    case ESP_RST_TASK_WDT:
    case ESP_RST_WDT:      return "watchdog (alguma task travou)";
    case ESP_RST_BROWNOUT: return "queda de tensão (brownout)";
    default:               return "outro";
    }
}

esp_err_t logging_init(void)
{
    /* Nível padrão de todos os módulos. */
    esp_log_level_set("*", ESP_LOG_INFO);

    /* Para investigar um módulo específico, suba só o nível dele. Ex.:
     * esp_log_level_set("motor", ESP_LOG_DEBUG);
     */

    esp_reset_reason_t reason = esp_reset_reason();
    if (reason == ESP_RST_POWERON || reason == ESP_RST_SW) {
        ESP_LOGI(TAG, "Último reset: %s", reset_reason_str(reason));
    } else {
        ESP_LOGW(TAG, "Último reset: %s (%d)", reset_reason_str(reason), reason);
    }

    return ESP_OK;
}