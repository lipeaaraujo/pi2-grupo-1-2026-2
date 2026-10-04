/*
 * Motor falso: implementa motor_t sem hardware.
 *
 * Guarda o último comando recebido para que a lógica do robô possa ser
 * exercitada e verificada antes de existir o driver da ponte H.
 *
 * Os campos da struct são públicos de propósito: leia-os para conferir o
 * que a aplicação comandou e altere `error` para simular falhas.
 */
#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "esp_err.h"
#include "motor.h"

typedef struct {
    int left;                 
    int right;             
    bool stopped;             
    uint32_t set_speed_calls;
    uint32_t stop_calls;      
    esp_err_t error;        
} mock_motor_t;

/*
 * Zera o estado do mock e devolve o motor_t ligado a ele.
 * O mock precisa continuar existindo enquanto o motor_t for usado.
 */
motor_t mock_motor_create(mock_motor_t *mock);
