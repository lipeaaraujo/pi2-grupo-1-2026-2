/*
 * Contrato de um servo de posição (ex.: trava da rampa).
 *
 * Não colocar aqui detalhes de PWM ou pinagem.
 * Precondições: as mesmas de motor_t (ctx vivo, chamadas serializadas, fora de ISR).
 */
#pragma once

#include <stdint.h>

#include "esp_err.h"

#define SERVO_ANGLE_MAX 180

typedef struct {
    /*
     * Comanda o ângulo absoluto (0..SERVO_ANGLE_MAX graus).
     * Fora da faixa: ESP_ERR_INVALID_ARG sem alterar o comando anterior.
     * ESP_OK confirma que o comando foi aceito, não que o servo chegou à posição.
     */
    esp_err_t (*set_angle)(void *ctx, uint8_t deg);
    void *ctx;
} servo_t;

static inline esp_err_t servo_set_angle(const servo_t *servo, uint8_t deg)
{
    return servo->set_angle(servo->ctx, deg);
}
