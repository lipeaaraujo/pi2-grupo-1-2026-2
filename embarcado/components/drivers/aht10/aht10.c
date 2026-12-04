/*
 * Driver do sensor de temperatura AHT10.
 *
 * Modo: cada leitura busca o resultado da medição disparada na chamada
 * anterior e já dispara a próxima. A conversão leva ~75 ms, então o
 * chamador deve ler com intervalo maior que isso; se ler antes, recebe
 * ESP_ERR_NOT_FINISHED e o valor fica inalterado.
 * Tempo de leitura: duas transações I2C curtas (< 1 ms a 400 kHz), sem espera.
 * Sem filtro: temperatura muda devagar.
 */
#include "aht10.h"

#include "board.h"
#include "esp_check.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "logging.h"

#define CMD_SOFT_RESET 0xBA
#define CMD_CALIBRATE 0xE1
#define CMD_TRIGGER 0xAC

#define STATUS_BUSY 0x80
#define STATUS_CALIBRATED 0x08

#define I2C_TIMEOUT_MS 20
#define RAW_FULL_SCALE 1048576.0f /* 2^20 */

static const char *TAG = "aht10";

static esp_err_t trigger(aht10_t *s)
{
    const uint8_t cmd[] = {CMD_TRIGGER, 0x33, 0x00};
    return i2c_master_transmit(s->dev, cmd, sizeof(cmd), I2C_TIMEOUT_MS);
}

static esp_err_t aht10_read_celsius(void *ctx, float *celsius)
{
    aht10_t *s = ctx;
    uint8_t d[6];

    /* Sem log aqui: quem chama loga quando a falha começa. */
    esp_err_t err = i2c_master_receive(s->dev, d, sizeof(d), I2C_TIMEOUT_MS);
    if (err != ESP_OK) {
        return err;
    }
    if (d[0] & STATUS_BUSY) {
        return ESP_ERR_NOT_FINISHED; /* medição anterior ainda em curso: não dispara outra */
    }

    uint32_t hum_raw = ((uint32_t)d[1] << 12) | ((uint32_t)d[2] << 4) | (d[3] >> 4);
    uint32_t temp_raw = ((uint32_t)(d[3] & 0x0F) << 16) | ((uint32_t)d[4] << 8) | d[5];

    err = trigger(s);
    if (err != ESP_OK) {
        return err;
    }

    s->humidity_pct = hum_raw * 100.0f / RAW_FULL_SCALE;
    *celsius = temp_raw * 200.0f / RAW_FULL_SCALE - 50.0f;
    ESP_LOGD(TAG, "0x%02X: %.1f C, %.0f %%UR", s->addr, *celsius, s->humidity_pct);
    return ESP_OK;
}

esp_err_t aht10_init(aht10_t *s, i2c_master_bus_handle_t bus, uint8_t addr)
{
    ESP_RETURN_ON_FALSE(bus != NULL, ESP_ERR_INVALID_ARG, TAG, "Barramento I2C nulo. Chame board_init() antes.");
    s->addr = addr;
    s->humidity_pct = 0;

    i2c_device_config_t cfg = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = addr,
        .scl_speed_hz = BOARD_I2C_SPEED_HZ,
    };
    ESP_RETURN_ON_ERROR(i2c_master_bus_add_device(bus, &cfg, &s->dev), TAG, "Falha ao adicionar o AHT10 0x%02X",
                        addr);

    const uint8_t reset = CMD_SOFT_RESET;
    ESP_RETURN_ON_ERROR(i2c_master_transmit(s->dev, &reset, 1, I2C_TIMEOUT_MS), TAG,
                        "AHT10 0x%02X não respondeu", addr);
    vTaskDelay(pdMS_TO_TICKS(20));

    const uint8_t calibra[] = {CMD_CALIBRATE, 0x08, 0x00};
    ESP_RETURN_ON_ERROR(i2c_master_transmit(s->dev, calibra, sizeof(calibra), I2C_TIMEOUT_MS), TAG,
                        "Falha ao calibrar o AHT10 0x%02X", addr);
    vTaskDelay(pdMS_TO_TICKS(20));

    uint8_t status = 0;
    ESP_RETURN_ON_ERROR(i2c_master_receive(s->dev, &status, 1, I2C_TIMEOUT_MS), TAG,
                        "Falha ao ler o status do AHT10 0x%02X", addr);
    ESP_RETURN_ON_FALSE(status & STATUS_CALIBRATED, ESP_ERR_INVALID_RESPONSE, TAG,
                        "AHT10 0x%02X sem calibração (status 0x%02X)", addr, status);

    ESP_RETURN_ON_ERROR(trigger(s), TAG, "Falha ao disparar a primeira medição do AHT10 0x%02X", addr);

    ESP_LOGI(TAG, "Sensor 0x%02X inicializado", addr);
    return ESP_OK;
}

temperature_sensor_t aht10_create(aht10_t *s)
{
    return (temperature_sensor_t){
        .read_celsius = aht10_read_celsius,
        .ctx = s,
    };
}
