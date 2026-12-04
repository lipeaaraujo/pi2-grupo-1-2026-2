/*
 * Driver do servo SG-90.
 *
 * Tempo de bloqueio: set_angle() só escreve registradores do LEDC, sem espera.
 * O novo pulso vale a partir do próximo período (20 ms); o movimento leva
 * ~0,1 s / 60° a 4,8 V.
 */
#include "sg90.h"

#include "esp_check.h"
#include "logging.h"

#define PWM_SPEED_MODE LEDC_LOW_SPEED_MODE
#define PWM_RESOLUTION LEDC_TIMER_14_BIT
#define PWM_FREQ_HZ 50
#define PERIOD_US (1000000 / PWM_FREQ_HZ)

static const char *TAG = "sg90";

static uint32_t angle_to_duty(const sg90_config_t *cfg, uint8_t deg)
{
    uint32_t pulse_us = cfg->min_us + (uint32_t)(cfg->max_us - cfg->min_us) * deg / SERVO_ANGLE_MAX;
    return pulse_us * (1U << PWM_RESOLUTION) / PERIOD_US;
}

/* Sem log: pode ser chamada pelo loop de controle. */
static esp_err_t sg90_set_angle(void *ctx, uint8_t deg)
{
    sg90_t *dev = ctx;

    if (deg > SERVO_ANGLE_MAX) {
        return ESP_ERR_INVALID_ARG;
    }
    esp_err_t err = ledc_set_duty(PWM_SPEED_MODE, dev->cfg.channel, angle_to_duty(&dev->cfg, deg));
    if (err != ESP_OK) {
        return err;
    }
    return ledc_update_duty(PWM_SPEED_MODE, dev->cfg.channel);
}

esp_err_t sg90_init(sg90_t *dev, const sg90_config_t *cfg)
{
    if (dev == NULL || cfg == NULL || cfg->min_us >= cfg->max_us || cfg->max_us >= PERIOD_US ||
        cfg->initial_deg > SERVO_ANGLE_MAX) {
        return ESP_ERR_INVALID_ARG;
    }

    dev->cfg = *cfg;

    ledc_timer_config_t timer_cfg = {
        .speed_mode = PWM_SPEED_MODE,
        .duty_resolution = PWM_RESOLUTION,
        .timer_num = cfg->timer,
        .freq_hz = PWM_FREQ_HZ,
        .clk_cfg = LEDC_AUTO_CLK,
    };
    ESP_RETURN_ON_ERROR(ledc_timer_config(&timer_cfg), TAG, "Falha ao configurar o timer LEDC %d", (int)cfg->timer);

    /* Duty inicial já na posição pedida: o servo não passa por outra posição ao ligar. */
    ledc_channel_config_t ch_cfg = {
        .gpio_num = cfg->gpio,
        .speed_mode = PWM_SPEED_MODE,
        .channel = cfg->channel,
        .timer_sel = cfg->timer,
        .duty = angle_to_duty(cfg, cfg->initial_deg),
        .hpoint = 0,
    };
    ESP_RETURN_ON_ERROR(ledc_channel_config(&ch_cfg), TAG, "Falha ao configurar o canal (GPIO %d)", (int)cfg->gpio);

    ESP_LOGI(TAG, "Servo inicializado (GPIO %d, %u..%u us, em %u°)", (int)cfg->gpio, cfg->min_us, cfg->max_us,
             cfg->initial_deg);
    return ESP_OK;
}

servo_t sg90_servo_create(sg90_t *dev)
{
    return (servo_t){
        .set_angle = sg90_set_angle,
        .ctx = dev,
    };
}
