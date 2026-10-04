/*
 * Contrato de controle dos motores de tração.
 *
 * Um driver concreto (ex.: para a ponte H escolhida) deve preencher esta
 * struct. A aplicação usa apenas este contrato, nunca o driver diretamente.
 *
 * Não colocar aqui detalhes de PWM, pinagem ou da ponte H.
 */
#pragma once

#include "esp_err.h"

/*
 * Velocidade em porcentagem da potência máxima permitida pelo driver:
 * de -MOTOR_SPEED_MAX (ré total) a +MOTOR_SPEED_MAX (frente total); 0 = parado.
 * Limites elétricos (ex.: teto de PWM) ficam dentro do driver, não aqui.
 */
#define MOTOR_SPEED_MAX 100

typedef struct {
    /*
     * Define a velocidade de cada lado. Valores negativos = ré.
     * Retorna ESP_ERR_INVALID_ARG se algum valor estiver fora da faixa.
     */
    esp_err_t (*set_speed)(void *ctx, int left, int right);

    /* Para os dois motores imediatamente. */
    esp_err_t (*stop)(void *ctx);

    /* Estado do driver concreto, repassado a cada função. */
    void *ctx;
} motor_t;

static inline esp_err_t motor_set_speed(const motor_t *motor, int left, int right)
{
    return motor->set_speed(motor->ctx, left, right);
}

static inline esp_err_t motor_stop(const motor_t *motor)
{
    return motor->stop(motor->ctx);
}
