/*
 * Driver do sensor de borda TCRT5000.
 *
 * Modo: saída digital (DO). O comparador do módulo decide preto/branco pelo
 * limiar do potenciômetro; o ESP32 só lê o nível do pino.
 * Tempo de leitura: uma chamada a gpio_get_level(), na casa de microssegundos
 * (sem espera nem bloqueio).
 * Sem filtro: cada chamada devolve a leitura instantânea do pino, para não
 * atrasar a detecção da borda.
 */
#include "tcrt5000.h"
#include "esp_check.h"
#include "logging.h"

static const char *TAG = "tcrt5000";

static esp_err_t tcrt5000_is_on_boundary(void *ctx, bool *on_boundary)
{
    tcrt5000_t *dev = ctx;

    *on_boundary = gpio_get_level(dev->gpio) == dev->white_level;
    return ESP_OK;
}

esp_err_t tcrt5000_init(tcrt5000_t *dev, gpio_num_t gpio, int white_level)
{
    ESP_RETURN_ON_FALSE(white_level == 0 || white_level == 1, ESP_ERR_INVALID_ARG, TAG,
                        "white_level inválido: %d", white_level);

    /* O módulo já tem saída própria (pull-up na placa); não usar pull interno. */
    gpio_config_t cfg = {
        .pin_bit_mask = 1ULL << gpio,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    ESP_RETURN_ON_ERROR(gpio_config(&cfg), TAG, "falha ao configurar GPIO%d", gpio);

    dev->gpio = gpio;
    dev->white_level = white_level;
    return ESP_OK;
}

boundary_sensor_t tcrt5000_create(tcrt5000_t *dev)
{
    return (boundary_sensor_t){
        .is_on_boundary = tcrt5000_is_on_boundary,
        .ctx = dev,
    };
}
