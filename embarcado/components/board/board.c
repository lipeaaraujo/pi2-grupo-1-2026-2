#include "board.h"

#include "esp_check.h"

static const char *TAG = "board";

static i2c_master_bus_handle_t s_bus = NULL;
static i2c_master_dev_handle_t s_mux = NULL;
static adc_oneshot_unit_handle_t s_adc1 = NULL;

esp_err_t board_init(void)
{
    i2c_master_bus_config_t bus_cfg = {
        .i2c_port = BOARD_I2C_PORT,
        .sda_io_num = BOARD_I2C_SDA_GPIO,
        .scl_io_num = BOARD_I2C_SCL_GPIO,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };
    ESP_RETURN_ON_ERROR(i2c_new_master_bus(&bus_cfg, &s_bus), TAG, "Falha ao criar o barramento I2C");

    i2c_device_config_t mux_cfg = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = BOARD_TCA9548A_ADDR,
        .scl_speed_hz = BOARD_I2C_SPEED_HZ,
    };
    ESP_RETURN_ON_ERROR(i2c_master_bus_add_device(s_bus, &mux_cfg, &s_mux), TAG,
                        "Falha ao adicionar o TCA9548A (0x%02X)", BOARD_TCA9548A_ADDR);

    /* Um único unit do ADC1 para todos os sensores analógicos (cada driver configura seu canal). */
    adc_oneshot_unit_init_cfg_t adc_cfg = {
        .unit_id = ADC_UNIT_1,
    };
    ESP_RETURN_ON_ERROR(adc_oneshot_new_unit(&adc_cfg, &s_adc1), TAG, "Falha ao criar o ADC1");

    gpio_config_t led_cfg = {
        .pin_bit_mask = (1ULL << BOARD_LED_RED_GPIO) | (1ULL << BOARD_LED_GREEN_GPIO) | (1ULL << BOARD_LED_YELLOW_GPIO),
        .mode = GPIO_MODE_OUTPUT,
    };
    ESP_RETURN_ON_ERROR(gpio_config(&led_cfg), TAG, "Falha ao configurar os LEDs");
    ESP_RETURN_ON_ERROR(gpio_set_level(BOARD_LED_RED_GPIO, 0), TAG, "Falha ao apagar LED vermelho");
    ESP_RETURN_ON_ERROR(gpio_set_level(BOARD_LED_GREEN_GPIO, 0), TAG, "Falha ao apagar LED verde");
    ESP_RETURN_ON_ERROR(gpio_set_level(BOARD_LED_YELLOW_GPIO, 0), TAG, "Falha ao apagar LED amarelo");

    ESP_LOGI(TAG, "Placa inicializada (I2C SDA=%d SCL=%d, TCA 0x%02X)", (int)BOARD_I2C_SDA_GPIO,
             (int)BOARD_I2C_SCL_GPIO, BOARD_TCA9548A_ADDR);
    return ESP_OK;
}

i2c_master_bus_handle_t board_i2c_bus(void)
{
    return s_bus;
}

adc_oneshot_unit_handle_t board_adc1_unit(void)
{
    return s_adc1;
}

esp_err_t board_mux_selecionar_canal(uint8_t canal)
{
    if (canal > 7) {
        return ESP_ERR_INVALID_ARG;
    }
    if (s_mux == NULL) {
        return ESP_ERR_INVALID_STATE;
    }

    uint8_t mascara = (uint8_t)(1U << canal);
    ESP_RETURN_ON_ERROR(i2c_master_transmit(s_mux, &mascara, sizeof(mascara), -1), TAG,
                        "Falha ao selecionar o canal %u do multiplexador", canal);
    return ESP_OK;
}
