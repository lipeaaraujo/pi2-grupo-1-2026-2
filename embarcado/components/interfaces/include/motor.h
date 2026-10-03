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

typedef struct {
    /*
     * Define a velocidade de cada lado. Valores negativos = ré.
     * TODO: Definir a faixa e unidade de velocidade (ex.: -100..100 %) junto com o time de controle.
     */
    esp_err_t (*set_speed)(int left, int right);

    /* Para os dois motores imediatamente. */
    esp_err_t (*stop)(void);
} motor_t;
