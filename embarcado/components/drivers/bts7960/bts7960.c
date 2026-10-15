/*
 * Driver das duas pontes H BTS7960.
 *
 * Frenagem vs. roda livre: com R_EN e L_EN em nível alto e RPWM e LPWM em 0,
 * o BTS7960 liga os dois transistores de baixo e o motor fica em curto, o que
 * freia (para mais rápido). Se os enables fossem para nível baixo, seria roda
 * livre. Usamos frenagem: stop() e velocidade 0 só zeram o PWM.
 * TODO: confirmar em bancada (o motor deve parar mais rápido com stop() do que
 * desligando a bateria) e anotar o resultado aqui.
 *
 * RPWM e LPWM nunca ficam ligados ao mesmo tempo: set_side() sempre zera
 * primeiro o sentido que vai ficar desligado.
 *
 * Tempo de bloqueio: set_speed() e stop() só escrevem registradores do LEDC,
 * sem espera. O novo duty vale a partir do próximo período do PWM (50 us).
 */
#include "bts7960.h"

#include <stdlib.h>

#include "esp_check.h"
#include "logging.h"

#define PWM_SPEED_MODE LEDC_LOW_SPEED_MODE
#define PWM_RESOLUTION LEDC_TIMER_10_BIT
#define PWM_FREQ_HZ 20000
#define DUTY_MAX 1023

static const char *TAG = "bts7960";

static bool speed_in_range(int speed)
{
    return speed >= -MOTOR_SPEED_MAX && speed <= MOTOR_SPEED_MAX;
}

/*
 * Sem log: chamada pelo loop de controle. Os erros são devolvidos e
 * a control_task já limita a frequência dos avisos.
 */
static esp_err_t set_duty(ledc_channel_t channel, uint32_t duty)
{
    esp_err_t err = ledc_set_duty(PWM_SPEED_MODE, channel, duty);
    if (err != ESP_OK) {
        return err;
    }
    return ledc_update_duty(PWM_SPEED_MODE, channel);
}

/* speed já validado em -MOTOR_SPEED_MAX..MOTOR_SPEED_MAX */
static esp_err_t set_side(const bts7960_side_config_t *side, int speed)
{
    if (side->invert) {
        speed = -speed;
    }
    uint32_t duty = (uint32_t)abs(speed) * DUTY_MAX / MOTOR_SPEED_MAX;

    /* Sempre zera primeiro o sentido que vai ficar desligado:
     * RPWM e LPWM nunca podem ficar ligados ao mesmo tempo. */
    ledc_channel_t on = speed >= 0 ? side->rpwm_channel : side->lpwm_channel;
    ledc_channel_t off = speed >= 0 ? side->lpwm_channel : side->rpwm_channel;
    esp_err_t err = set_duty(off, 0);
    if (err != ESP_OK) {
        return err;
    }
    return set_duty(on, duty);
}

static esp_err_t bts7960_set_speed(void *ctx, int left, int right)
{
    bts7960_t *dev = ctx;

    if (!speed_in_range(left) || !speed_in_range(right)) {
        return ESP_ERR_INVALID_ARG;
    }

    /* Tenta os dois lados mesmo se o primeiro falhar (ex.: stop() ainda para o
     * outro motor) e devolve o primeiro erro. */
    esp_err_t err_left = set_side(&dev->cfg.left, left);
    esp_err_t err_right = set_side(&dev->cfg.right, right);
    return err_left != ESP_OK ? err_left : err_right;
}

static esp_err_t bts7960_stop(void *ctx)
{
    return bts7960_set_speed(ctx, 0, 0);
}

static esp_err_t init_channel(ledc_channel_t channel, gpio_num_t gpio, ledc_timer_t timer)
{
    ledc_channel_config_t cfg = {
        .gpio_num = gpio,
        .speed_mode = PWM_SPEED_MODE,
        .channel = channel,
        .timer_sel = timer,
        .duty = 0,
        .hpoint = 0,
    };
    return ledc_channel_config(&cfg);
}

static esp_err_t init_side(const bts7960_side_config_t *side, ledc_timer_t timer)
{
    /* PWM em 0 antes de habilitar a ponte: o motor nunca gira na inicialização. */
    ESP_RETURN_ON_ERROR(init_channel(side->rpwm_channel, side->rpwm_gpio, timer), TAG,
                        "Falha ao configurar o RPWM (GPIO %d)", (int)side->rpwm_gpio);
    ESP_RETURN_ON_ERROR(init_channel(side->lpwm_channel, side->lpwm_gpio, timer), TAG,
                        "Falha ao configurar o LPWM (GPIO %d)", (int)side->lpwm_gpio);

    gpio_config_t en_cfg = {
        .pin_bit_mask = (1ULL << side->r_en_gpio) | (1ULL << side->l_en_gpio),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    ESP_RETURN_ON_ERROR(gpio_config(&en_cfg), TAG, "Falha ao configurar os enables (GPIO %d e %d)",
                        (int)side->r_en_gpio, (int)side->l_en_gpio);
    ESP_RETURN_ON_ERROR(gpio_set_level(side->r_en_gpio, 1), TAG, "Falha ao habilitar o R_EN (GPIO %d)",
                        (int)side->r_en_gpio);
    ESP_RETURN_ON_ERROR(gpio_set_level(side->l_en_gpio, 1), TAG, "Falha ao habilitar o L_EN (GPIO %d)",
                        (int)side->l_en_gpio);
    return ESP_OK;
}

esp_err_t bts7960_init(bts7960_t *dev, const bts7960_config_t *cfg)
{
    if (dev == NULL || cfg == NULL) {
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

    ESP_RETURN_ON_ERROR(init_side(&cfg->left, cfg->timer), TAG, "Falha ao inicializar a ponte H esquerda");
    ESP_RETURN_ON_ERROR(init_side(&cfg->right, cfg->timer), TAG, "Falha ao inicializar a ponte H direita");

    ESP_LOGI(TAG, "Pontes H inicializadas (PWM %d Hz, 10 bits, motores parados)", PWM_FREQ_HZ);
    return ESP_OK;
}

motor_t bts7960_motor_create(bts7960_t *dev)
{
    return (motor_t){
        .set_speed = bts7960_set_speed,
        .stop = bts7960_stop,
        .ctx = dev,
    };
}
