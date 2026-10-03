#include "board.h"
#include "logging.h"

static const char *TAG = "board";

esp_err_t board_init(void)
{
    // TODO: Configurar o barramento I2C/SPI se algum sensor escolhido precisar dele.
    // TODO: Configurar o botão de início e o LED de status

    ESP_LOGI(TAG, "Placa inicializada");
    return ESP_OK;
}
