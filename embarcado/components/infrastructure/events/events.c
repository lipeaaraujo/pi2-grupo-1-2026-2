#include "events.h"
#include "logging.h"

static const char *TAG = "events";

esp_err_t events_init(void)
{
    // TODO: Criar a queue de leituras de sensores
    // TODO: Criar o event group de estado da luta (aguardando, lutando, parado) se ele for necessário.

    ESP_LOGI(TAG, "Eventos inicializados");
    return ESP_OK;
}
