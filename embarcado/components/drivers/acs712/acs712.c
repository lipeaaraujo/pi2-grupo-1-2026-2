/*
 * Driver do sensor de corrente ACS712.
 *
 * Modo: ADC oneshot com calibração de fábrica (curve fitting) e atenuação de
 * 12 dB (até ~3,1 V no pino).
 * Filtro: média de READ_SAMPLES leituras seguidas. O PWM das pontes H é de
 * 20 kHz, então a média cobre vários períodos e suaviza o ripple.
 * Tempo de leitura: READ_SAMPLES conversões, poucas centenas de microssegundos.
 * O offset é medido no init; não é recalibrado depois.
 */
#include "acs712.h"

#include <stdlib.h>

#include "esp_adc/adc_cali_scheme.h"
#include "esp_check.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "logging.h"

#define ADC_ATTEN ADC_ATTEN_DB_12
#define READ_SAMPLES 16
#define OFFSET_SAMPLES 64

static const char *TAG = "acs712";

/* Média de n leituras, já convertida para mV no pino. */
static esp_err_t read_pin_mv(acs712_t *dev, int n, int *mv)
{
    int32_t soma = 0;
    for (int i = 0; i < n; i++) {
        int raw = 0;
        esp_err_t err = adc_oneshot_read(dev->unit, dev->channel, &raw);
        if (err != ESP_OK) {
            return err;
        }
        soma += raw;
    }
    return adc_cali_raw_to_voltage(dev->cali, (int)(soma / n), mv);
}

static esp_err_t acs712_read_ma(void *ctx, int32_t *current_ma)
{
    acs712_t *dev = ctx;
    int mv = 0;

    /* Sem log aqui: quem chama loga quando a falha começa. */
    esp_err_t err = read_pin_mv(dev, READ_SAMPLES, &mv);
    if (err != ESP_OK) {
        return err;
    }

    /* Desfaz o divisor e converte: mA = mV_sensor * 1000 / (mV/A). */
    int32_t delta_sensor_mv = (int32_t)(mv - dev->offset_mv) * dev->cfg.divider_den / dev->cfg.divider_num;
    *current_ma = delta_sensor_mv * 1000 / dev->cfg.sensitivity_mv_per_a;
    return ESP_OK;
}

esp_err_t acs712_init(acs712_t *dev, adc_oneshot_unit_handle_t unit, const acs712_config_t *cfg)
{
    ESP_RETURN_ON_FALSE(unit != NULL, ESP_ERR_INVALID_ARG, TAG, "ADC nulo. Chame board_init() antes.");
    ESP_RETURN_ON_FALSE(cfg->sensitivity_mv_per_a > 0 && cfg->divider_num > 0 && cfg->divider_den > 0,
                        ESP_ERR_INVALID_ARG, TAG, "Sensibilidade ou divisor inválido");

    adc_unit_t unit_id;
    ESP_RETURN_ON_ERROR(adc_oneshot_io_to_channel(cfg->gpio, &unit_id, &dev->channel), TAG,
                        "GPIO%d não é um pino de ADC", (int)cfg->gpio);
    ESP_RETURN_ON_FALSE(unit_id == ADC_UNIT_1, ESP_ERR_INVALID_ARG, TAG,
                        "GPIO%d é do ADC2, que não funciona com o Wi-Fi ligado", (int)cfg->gpio);

    adc_oneshot_chan_cfg_t chan_cfg = {
        .atten = ADC_ATTEN,
        .bitwidth = ADC_BITWIDTH_DEFAULT,
    };
    ESP_RETURN_ON_ERROR(adc_oneshot_config_channel(unit, dev->channel, &chan_cfg), TAG,
                        "Falha ao configurar o canal do GPIO%d", (int)cfg->gpio);

    adc_cali_curve_fitting_config_t cali_cfg = {
        .unit_id = ADC_UNIT_1,
        .chan = dev->channel,
        .atten = ADC_ATTEN,
        .bitwidth = ADC_BITWIDTH_DEFAULT,
    };
    ESP_RETURN_ON_ERROR(adc_cali_create_scheme_curve_fitting(&cali_cfg, &dev->cali), TAG,
                        "Falha ao criar a calibração do ADC (GPIO%d)", (int)cfg->gpio);

    dev->cfg = *cfg;
    dev->unit = unit;

    /* Espera a saída do sensor assentar antes de medir o zero. */
    vTaskDelay(pdMS_TO_TICKS(10));
    ESP_RETURN_ON_ERROR(read_pin_mv(dev, OFFSET_SAMPLES, &dev->offset_mv), TAG,
                        "Falha ao medir o offset (GPIO%d)", (int)cfg->gpio);

    /* Sem corrente o sensor fica em ~2,5 V; muito longe disso = divisor errado ou sensor desligado. */
    int esperado_mv = 2500 * cfg->divider_num / cfg->divider_den;
    if (abs(dev->offset_mv - esperado_mv) > esperado_mv / 5) {
        ESP_LOGW(TAG, "GPIO%d: offset de %d mV, esperado ~%d mV. Conferir alimentação e divisor.", (int)cfg->gpio,
                 dev->offset_mv, esperado_mv);
    }

    ESP_LOGI(TAG, "Sensor no GPIO%d inicializado (offset %d mV, %u mV/A)", (int)cfg->gpio, dev->offset_mv,
             cfg->sensitivity_mv_per_a);
    return ESP_OK;
}

current_sensor_t acs712_create(acs712_t *dev)
{
    return (current_sensor_t){
        .read_ma = acs712_read_ma,
        .ctx = dev,
    };
}
