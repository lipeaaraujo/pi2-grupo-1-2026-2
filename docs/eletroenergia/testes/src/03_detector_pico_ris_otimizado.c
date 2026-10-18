// Autor: Marcos Castilhos
// Versão da ESP-IDF: 6.0.2
// Etapa 3: detector otimizado do pico de R_IS no degrau 30% -> 100%
// Teste de integração ESP32 -> BTS7960 -> Motor 12V 550VC
// Medição do sinal R_IS durante transientes de corrente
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


#define TOTAL_SAMPLES       22800
#define BLOCK_SIZE          500
#define NUM_BLOCKS ((TOTAL_SAMPLES + BLOCK_SIZE - 1) / BLOCK_SIZE)

typedef struct {
    uint32_t sum_raw;
    int min_raw;
    int max_raw;
    int samples;
    int end_sample;
} adc_block_t;

// =====================================================
// VARIÁVEIS GLOBAIS
// =====================================================

static adc_oneshot_unit_handle_t adc1_handle;
static adc_cali_handle_t adc_cali_handle = NULL;

// =====================================================
// PROTÓTIPOS
// =====================================================

static void set_motor_duty_fast(uint32_t duty);
static void capture_30_to_100(void);


static void capture_30_to_100(void)
{
    static adc_block_t blocks[NUM_BLOCKS];

    printf("\n====================================\n");
    printf("NOVO TESTE 30%% -> 100%%\n");
    printf("====================================\n");

    // Garante condição inicial conhecida
    set_motor_duty_fast(307);   // ~30%

    printf("Motor em 30%%. Estabilizando por 5 segundos...\n");
    vTaskDelay(pdMS_TO_TICKS(5000));

    /*
     * Variáveis do pico global
     */
    int global_max_raw = 0;
    int global_max_index = 0;

    int total_collected = 0;
    int block_count = 0;

    /*
     * =================================================
     * INÍCIO DA AQUISIÇÃO
     *
     * A partir daqui:
     * - sem printf
     * - sem conversão ADC -> mV
     * - sem delays
     * =================================================
     */

    int64_t start_us = esp_timer_get_time();

    // Degrau 30% -> 100%
    set_motor_duty_fast(1023);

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
             * Estatísticas do bloco
             */
            sum_raw += raw;

            if (raw < min_raw) {
                min_raw = raw;
            }

            if (raw > max_raw) {
                max_raw = raw;
            }

            /*
             * Pico absoluto de toda a aquisição
             */
            if (raw > global_max_raw) {
                global_max_raw = raw;
                global_max_index = total_collected;
            }

            samples_in_block++;
            total_collected++;
        }

        /*
         * Guarda apenas estatísticas.
         * As amostras individuais são descartadas.
         */
        blocks[block_count].sum_raw = sum_raw;
        blocks[block_count].min_raw = min_raw;
        blocks[block_count].max_raw = max_raw;
        blocks[block_count].samples = samples_in_block;
        blocks[block_count].end_sample = total_collected;

        block_count++;

        /*
         * Mantemos como no experimento anterior
         * para não monopolizar a CPU.
         */
        taskYIELD();
    }

    int64_t end_us = esp_timer_get_time();

    /*
     * Aquisição terminou.
     * Podemos voltar para 30%.
     */
    set_motor_duty_fast(307);


    /*
     * =================================================
     * ANÁLISE
     * =================================================
     */

    double total_time_us =
        (double)(end_us - start_us);

    double sample_period_us =
        total_time_us / total_collected;

    double peak_time_us =
        global_max_index * sample_period_us;


    /*
     * Converte pico para mV somente AGORA.
     */
    int global_max_mv = 0;

    if (
        global_max_raw > 0 &&
        adc_cali_handle != NULL
    ) {
        ESP_ERROR_CHECK(
            adc_cali_raw_to_voltage(
                adc_cali_handle,
                global_max_raw,
                &global_max_mv
            )
        );
    }


    /*
     * =================================================
     * RESULTADO PRINCIPAL
     * =================================================
     */

    printf("\n===== RESULTADO PRINCIPAL =====\n");

    printf(
        "Tempo total: %.2f ms\n",
        total_time_us / 1000.0
    );

    printf(
        "Amostras: %d\n",
        total_collected
    );

    printf(
        "Periodo medio: %.2f us/amostra\n",
        sample_period_us
    );


    printf("\n----- PICO ADC -----\n");

    printf(
        "Indice: %d\n",
        global_max_index
    );

    printf(
        "Tempo: %.1f us (%.3f ms)\n",
        peak_time_us,
        peak_time_us / 1000.0
    );

    printf(
        "RAW: %d\n",
        global_max_raw
    );

    if (adc_cali_handle != NULL) {
        printf(
            "Vadc: %.3f V\n",
            global_max_mv / 1000.0
        );
    }


    /*
     * =================================================
     * EVOLUÇÃO TEMPORAL
     * =================================================
     */

    printf("\n===== EVOLUCAO POR BLOCOS =====\n");

    printf(
        "bloco,tempo_ms,amostras,"
        "media_raw,min_raw,max_raw,media_mV,max_mV\n"
    );

    for (int i = 0; i < block_count; i++) {

        int count = blocks[i].samples;

        int mean_raw =
            blocks[i].sum_raw / count;

        int mean_mv = 0;
        int block_max_mv = 0;

        if (adc_cali_handle != NULL) {

            if (mean_raw > 0) {
                ESP_ERROR_CHECK(
                    adc_cali_raw_to_voltage(
                        adc_cali_handle,
                        mean_raw,
                        &mean_mv
                    )
                );
            }

            if (blocks[i].max_raw > 0) {
                ESP_ERROR_CHECK(
                    adc_cali_raw_to_voltage(
                        adc_cali_handle,
                        blocks[i].max_raw,
                        &block_max_mv
                    )
                );
            }
        }

        /*
         * Instante aproximado do centro do bloco.
         */
        double block_start_sample =
            blocks[i].end_sample - count;

        double block_center_sample =
            block_start_sample + (count / 2.0);

        double block_time_ms =
            (block_center_sample * sample_period_us)
            / 1000.0;


        printf(
            "%d,%.2f,%d,%d,%d,%d,%d,%d\n",
            i,
            block_time_ms,
            count,
            mean_raw,
            blocks[i].min_raw,
            blocks[i].max_raw,
            mean_mv,
            block_max_mv
        );

        /*
         * Impressão ocorre depois da aquisição,
         * então podemos alimentar o scheduler.
         */
        vTaskDelay(pdMS_TO_TICKS(1));
    }

    printf("===============================\n");
}


static void set_motor_duty_fast(uint32_t duty)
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

        capture_30_to_100();

        printf("\nProximo teste em 5 segundos...\n");

        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}
