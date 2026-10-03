/*
 * Composition root do firmware.
 *
 * Responsabilidade: apenas inicializar e iniciar a aplicação.
 *
 * Não colocar aqui lógica do robô nem acesso direto a GPIO, I2C, SPI ou PWM.
 * Qualquer nova inicialização deve ir para application_init().
 */
#include "esp_err.h"
#include "application.h"

void app_main(void)
{
    ESP_ERROR_CHECK(application_init());
    ESP_ERROR_CHECK(application_start());
}
