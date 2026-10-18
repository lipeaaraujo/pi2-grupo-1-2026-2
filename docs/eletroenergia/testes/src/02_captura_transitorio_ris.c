// Autor: Marcos Castilhos
// Versão da ESP-IDF: 6.0.2
// Etapa 2: captura inicial do transiente de R_IS e resumo por blocos
// Teste de integração Esp32 -> BTS7960 -> Motor 12v 550VC
// Adiciona medição de corrente, com ajuste empirico com multimetro
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/ledc.h"
#include "driver/gpio.h"

#include "esp_adc/adc_oneshot.h"
#include "esp_adc/adc_cali.h"
#include "esp_adc/adc_cali_scheme.h"
#include "esp_err.h"
#include "esp_timer.h"

#define RPWM_GPIO 25
#define LPWM_GPIO 26
#define R_EN_GPIO 27
#define L_EN_GPIO 14

#define PWM_FREQ_HZ 20000
#define PWM_RESOLUTION LEDC_TIMER_10_BIT

#define PWM_R_CHANNEL LEDC_CHANNEL_0
#define PWM_L_CHANNEL LEDC_CHANNEL_1
#define PWM_TIMER LEDC_TIMER_0

//#define CAPTURE_SAMPLES 5000

#define TOTAL_SAMPLES       22800
#define BLOCK_SIZE          500
#define FAST_SAMPLES        500
#define NUM_BLOCKS ((TOTAL_SAMPLES + BLOCK_SIZE - 1) / BLOCK_SIZE)

static int samples[CAPTURE_SAMPLES];

void capture_30_to_100(void)
{
    printf("\nMotor com 30%%.\n");
    printf("Estabilizando por 5 segundos...\n");

    set_motor_duty_fast(307);   // ~30% de 1023
    vTaskDelay(pdMS_TO_TICKS(5000));

    // -----------------------------
    // INÍCIO DA PARTE CRÍTICA
    // Nenhum printf aqui.
    // -----------------------------

    int64_t start_us = esp_timer_get_time();

    set_motor_duty_fast(1023);  // 30% -> 100%

    for (int i = 0; i < CAPTURE_SAMPLES; i++) {
        adc_oneshot_read(
            adc_handle,
            ADC_CHANNEL_6,
            &samples[i]
        );
    }

    int64_t end_us = esp_timer_get_time();

    // -----------------------------
    // FIM DA PARTE CRÍTICA
    // -----------------------------

    double total_us = (double)(end_us - start_us);
    double sample_period_us = total_us / CAPTURE_SAMPLES;

    // Procura máximo absoluto
    int max_raw = samples[0];
    int max_index = 0;

    for (int i = 1; i < CAPTURE_SAMPLES; i++) {
        if (samples[i] > max_raw) {
            max_raw = samples[i];
            max_index = i;
        }
    }

    int max_mv = 0;

    if (adc_cali_handle != NULL) {
        ESP_ERROR_CHECK(
            adc_cali_raw_to_voltage(
                adc_cali_handle,
                max_raw,
                &max_mv
            )
        );
    }

    double max_time_us = max_index * sample_period_us;

    printf("\n===== RESULTADO PRINCIPAL =====\n");
    printf("Tempo total: %.2f ms\n", total_us / 1000.0);
    printf("Periodo medio: %.2f us/amostra\n", sample_period_us);

    printf("\nPICO ADC:\n");
    printf("indice = %d\n", max_index);
    printf("tempo  = %.1f us (%.3f ms)\n",
           max_time_us,
           max_time_us / 1000.0);
    printf("raw    = %d\n", max_raw);
    printf("Vadc   = %.3f V\n", max_mv / 1000.0);

    // ------------------------------------------------
    // Evolução temporal em blocos de 500 amostras
    // ------------------------------------------------

    printf("\n===== EVOLUCAO =====\n");
    printf("bloco,tempo_ms,media_raw,min_raw,max_raw,media_mV\n");

    int block_number = 0;

    for (int start = 0; start < CAPTURE_SAMPLES; start += BLOCK_SIZE) {

        int end = start + BLOCK_SIZE;

        if (end > CAPTURE_SAMPLES)
            end = CAPTURE_SAMPLES;

        long sum_raw = 0;
        int min_raw = samples[start];
        int block_max_raw = samples[start];

        for (int i = start; i < end; i++) {

            int raw = samples[i];

            sum_raw += raw;

            if (raw < min_raw)
                min_raw = raw;

            if (raw > block_max_raw)
                block_max_raw = raw;
        }

        int count = end - start;
        int mean_raw = sum_raw / count;

        int mean_mv = 0;

        if (mean_raw == 0) {
            mean_mv = 0;
        }
        else if (adc_cali_handle != NULL) {
            ESP_ERROR_CHECK(
                adc_cali_raw_to_voltage(
                    adc_cali_handle,
                    mean_raw,
                    &mean_mv
                )
            );
        }

        double center_time_ms =
            ((start + count / 2.0) * sample_period_us) / 1000.0;

        printf("%d,%.2f,%d,%d,%d,%d\n",
               block_number,
               center_time_ms,
               mean_raw,
               min_raw,
               block_max_raw,
               mean_mv);

        block_number++;

        // Evita watchdog durante impressão
        vTaskDelay(pdMS_TO_TICKS(1));
    }

    printf("=============================\n");

    // Volta para 30%
    set_motor_duty_fast(307);
}

typedef struct {
    int average_raw;
    int min_raw;
    int max_raw;
    int samples;
    int64_t time_us;
} adc_block_t;


void set_motor_duty_fast(uint32_t duty)
{
    if (duty > 1023) {
        duty = 1023;
    }

    ledc_set_duty(
        LEDC_LOW_SPEED_MODE,
        PWM_R_CHANNEL,
        duty
    );

    ledc_update_duty(
        LEDC_LOW_SPEED_MODE,
        PWM_R_CHANNEL
    );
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
    uint32_t duty = 0;
    float duty_percent = (duty / 1023.0f) * 100.0f;

    //ledc_set_duty(LEDC_LOW_SPEED_MODE, PWM_R_CHANNEL, duty);
    //set_motor_duty(duty);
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

    adc_oneshot_unit_handle_t adc1_handle;

    adc_oneshot_unit_init_cfg_t init_config = {
        .unit_id = ADC_UNIT_1,
    };

    ESP_ERROR_CHECK(adc_oneshot_new_unit(&init_config, &adc1_handle));

    adc_oneshot_chan_cfg_t channel_config = {
        .atten = ADC_ATTEN_DB_12,
        .bitwidth = ADC_BITWIDTH_DEFAULT,
    };

    ESP_ERROR_CHECK(
        adc_oneshot_config_channel(
            adc1_handle,
            ADC_CHANNEL_6,     // GPIO34
            &channel_config
        )
    );

    adc_cali_handle_t adc_cali_handle = NULL;

    adc_cali_line_fitting_config_t cali_config = {
        .unit_id = ADC_UNIT_1,
        .atten = ADC_ATTEN_DB_12,
        .bitwidth = ADC_BITWIDTH_DEFAULT,
    };

    esp_err_t cali_ret =
        adc_cali_create_scheme_line_fitting(
            &cali_config,
            &adc_cali_handle
        );

    if (cali_ret == ESP_OK) {
        printf("Calibracao ADC habilitada.\n");
    } else {
        printf("Falha ao habilitar calibracao ADC: %s\n",
            esp_err_to_name(cali_ret));
    }

   while (1) {

        static adc_block_t blocks[NUM_BLOCKS];

        // Guarda individualmente os primeiros ~22 ms
        static int fast_samples[FAST_SAMPLES];

        printf("\nMotor com 30%%.\n");

        // Mantém o motor estabilizado em 30%
        set_motor_duty_fast(307);   // ~30%

        printf("Estabilizando por 5 segundos...\n");
        vTaskDelay(pdMS_TO_TICKS(5000));

        /*
        * INÍCIO DO EXPERIMENTO
        *
        * Motor já está girando a 30%.
        * Agora fazemos o degrau 30% -> 100%.
        */

        int64_t start_us = esp_timer_get_time();

        set_motor_duty_fast(1023);

        int total_collected = 0;
        int block_count = 0;

        /*
        * Nenhum printf daqui até o fim da aquisição.
        */
        while (total_collected < TOTAL_SAMPLES) {

            uint32_t sum_raw = 0;
            int min_raw = 4095;
            int max_raw = 0;
            int samples_in_block = 0;

            while (
                samples_in_block < BLOCK_SIZE &&
                total_collected < TOTAL_SAMPLES
            ) {

                int raw = 0;

                ESP_ERROR_CHECK(
                    adc_oneshot_read(
                        adc1_handle,
                        ADC_CHANNEL_6,
                        &raw
                    )
                );

                /*
                * Guarda individualmente somente
                * as primeiras 500 amostras.
                */
                if (total_collected < FAST_SAMPLES) {
                    fast_samples[total_collected] = raw;
                }

                sum_raw += raw;

                if (raw < min_raw) {
                    min_raw = raw;
                }

                if (raw > max_raw) {
                    max_raw = raw;
                }

                samples_in_block++;
                total_collected++;
            }

            blocks[block_count].average_raw =
                sum_raw / samples_in_block;

            blocks[block_count].min_raw = min_raw;
            blocks[block_count].max_raw = max_raw;
            blocks[block_count].samples = samples_in_block;

            blocks[block_count].time_us =
                esp_timer_get_time() - start_us;

            block_count++;

            /*
            * Permite o scheduler rodar sem imprimir nada.
            */
            taskYIELD();
        }

        int64_t end_us = esp_timer_get_time();

        /*
        * Voltamos para 30%.
        * Não precisamos parar completamente o motor.
        */
        set_motor_duty_fast(307);

        double sample_period_us =
            (double)(end_us - start_us) /
            total_collected;

        printf("\n===== CAPTURA CONCLUIDA =====\n");

        printf(
            "Tempo total: %.2f ms\n",
            (end_us - start_us) / 1000.0
        );

        printf(
            "Amostras: %d\n",
            total_collected
        );

        printf(
            "Tempo medio/amostra: %.2f us\n",
            sample_period_us
        );


        /*
        * ========================================
        * PRIMEIRAS 500 AMOSTRAS INDIVIDUAIS
        * ========================================
        */

        printf("\n===== TRANSITORIO INICIAL =====\n");
        printf("indice,tempo_us,raw,mV\n");

        for (int i = 0; i < FAST_SAMPLES; i++) {

            int voltage_mv = 0;

            if (
                fast_samples[i] > 0 &&
                adc_cali_handle != NULL
            ) {

                ESP_ERROR_CHECK(
                    adc_cali_raw_to_voltage(
                        adc_cali_handle,
                        fast_samples[i],
                        &voltage_mv
                    )
                );
            }

            printf(
                "%d,%.1f,%d,%d\n",
                i,
                i * sample_period_us,
                fast_samples[i],
                voltage_mv
            );

            /*
            * Aqui podemos pausar tranquilamente.
            * A aquisição já terminou.
            */
            if ((i % 100) == 0) {
                vTaskDelay(pdMS_TO_TICKS(1));
            }
        }


        /*
        * ========================================
        * BLOCOS DE 500 AMOSTRAS
        * ========================================
        */

        printf("\n===== EVOLUCAO 1 SEGUNDO =====\n");

        printf(
            "bloco,tempo_ms,amostras,"
            "media_raw,min_raw,max_raw,media_mV\n"
        );

        for (int i = 0; i < block_count; i++) {

            int voltage_mv = 0;

            if (
                blocks[i].average_raw > 0 &&
                adc_cali_handle != NULL
            ) {

                ESP_ERROR_CHECK(
                    adc_cali_raw_to_voltage(
                        adc_cali_handle,
                        blocks[i].average_raw,
                        &voltage_mv
                    )
                );
            }

            printf(
                "%d,%.2f,%d,%d,%d,%d,%d\n",
                i,
                blocks[i].time_us / 1000.0,
                blocks[i].samples,
                blocks[i].average_raw,
                blocks[i].min_raw,
                blocks[i].max_raw,
                voltage_mv
            );

            vTaskDelay(pdMS_TO_TICKS(1));
        }

        printf("=============================\n");

        /*
        * Mantém 30% por alguns segundos antes
        * da próxima repetição.
        */
        printf("\nAguardando 5 segundos em 30%%...\n");

        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}
