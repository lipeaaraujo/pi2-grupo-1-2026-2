// Autor: Marcos Castilhos
// Versão da ESP-IDF: 6.0.2
// Etapa 1: validação do pinout e acionamento básico da ponte
// Teste de integração Esp32 -> BTS7960 -> Motor 12v 550VC
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/ledc.h"
#include "driver/gpio.h"

#define RPWM_GPIO 25
#define LPWM_GPIO 26
#define R_EN_GPIO 27
#define L_EN_GPIO 14

#define PWM_FREQ_HZ 20000
#define PWM_RESOLUTION LEDC_TIMER_10_BIT

#define PWM_R_CHANNEL LEDC_CHANNEL_0
#define PWM_L_CHANNEL LEDC_CHANNEL_1
#define PWM_TIMER LEDC_TIMER_0

void set_motor_duty(uint32_t duty)
    {
        if (duty > 1023) {
            duty = 1023;
        }

        ledc_set_duty(LEDC_LOW_SPEED_MODE, PWM_R_CHANNEL, duty);
        ledc_update_duty(LEDC_LOW_SPEED_MODE, PWM_R_CHANNEL);

        float percent = (duty / 1023.0f) * 100.0f;

        printf("Motor -> duty: %lu / 1023 | %.1f%%\n",
            (unsigned long)duty,
            percent);
    }

void app_main(void)
{
    // Configuração do timer PWM
    ledc_timer_config_t timer_config = {
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .timer_num = PWM_TIMER,
        .duty_resolution = PWM_RESOLUTION,
        .freq_hz = PWM_FREQ_HZ,
        .clk_cfg = LEDC_AUTO_CLK,
    };

    ledc_timer_config(&timer_config);

    // Canal RPWM
    ledc_channel_config_t r_pwm_config = {
        .gpio_num = RPWM_GPIO,
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .channel = PWM_R_CHANNEL,
        .intr_type = LEDC_INTR_DISABLE,
        .timer_sel = PWM_TIMER,
        .duty = 0,
        .hpoint = 0,
    };

    ledc_channel_config(&r_pwm_config);

    // Canal LPWM
    ledc_channel_config_t l_pwm_config = {
        .gpio_num = LPWM_GPIO,
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .channel = PWM_L_CHANNEL,
        .intr_type = LEDC_INTR_DISABLE,
        .timer_sel = PWM_TIMER,
        .duty = 0,
        .hpoint = 0,
    };

    ledc_channel_config(&l_pwm_config);

    // Pinos de habilitação
    gpio_config_t enable_config = {
        .pin_bit_mask = (1ULL << R_EN_GPIO) | (1ULL << L_EN_GPIO),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };

    gpio_config(&enable_config);

    // enable ponte H
    gpio_set_level(R_EN_GPIO, 1);
    gpio_set_level(L_EN_GPIO, 1);

    // Controle PWM
    uint32_t duty = 1023;
    float duty_percent = (duty / 1023.0f) * 100.0f;

    //ledc_set_duty(LEDC_LOW_SPEED_MODE, PWM_R_CHANNEL, duty);
    set_motor_duty(duty);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, PWM_R_CHANNEL);

    ledc_set_duty(LEDC_LOW_SPEED_MODE, PWM_L_CHANNEL, 0);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, PWM_L_CHANNEL);

    printf("\n");
    printf("====================================\n");
    printf("  TESTE BTS7960 - ESP-IDF 6.0.2\n");
    printf("====================================\n");
    printf("RPWM: GPIO%d\n", RPWM_GPIO);
    printf("LPWM: GPIO%d\n", LPWM_GPIO);
    printf("R_EN: GPIO%d\n", R_EN_GPIO);
    printf("L_EN: GPIO%d\n", L_EN_GPIO);
    printf("PWM:  %d Hz\n", PWM_FREQ_HZ);
    printf("Duty: %lu / 1023 (%.1f%%)\n", (unsigned long)duty, duty_percent);
    printf("Ponte HABILITADA\n");

    while (1) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
