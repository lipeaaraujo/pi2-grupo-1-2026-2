/*
 * Contrato de controle dos motores de tração.
 *
 * Um driver concreto (ex.: para a ponte H escolhida) deve preencher esta
 * struct. A aplicação usa apenas este contrato, nunca o driver diretamente.
 *
 * Não colocar aqui detalhes de PWM, pinagem ou da ponte H.
 *
 * Precondições: motor, ctx e callbacks devem ser válidos. O chamador mantém
 * o ctx vivo e no mesmo endereço durante o uso; copiar motor_t não copia
 * esse estado nem transfere sua propriedade.
 * Chamadas devem ser serializadas pelo chamador, em contexto de task
 * (não em ISR). O driver deve documentar seu tempo máximo de bloqueio.
 */
#pragma once

#include <stdbool.h>

#include "esp_err.h"

/*
 * Velocidade em porcentagem da potência máxima permitida pelo driver:
 * de -MOTOR_SPEED_MAX (ré total) a +MOTOR_SPEED_MAX (frente total); 0 = parado.
 * Limites elétricos (ex.: teto de PWM) ficam dentro do driver, não aqui.
 */
#define MOTOR_SPEED_MAX 100

/* true se speed está em -MOTOR_SPEED_MAX..MOTOR_SPEED_MAX. */
static inline bool motor_speed_in_range(int speed)
{
    return speed >= -MOTOR_SPEED_MAX && speed <= MOTOR_SPEED_MAX;
}

typedef struct {
    /*
     * Define a velocidade de cada lado. Valores negativos = ré.
     * Retorna ESP_OK quando o comando é aceito. Ambos em zero comandam parada.
     * Valida ambos os valores antes de atuar: fora da faixa retorna
     * ESP_ERR_INVALID_ARG sem alterar o comando anterior. Essa validação
     * tem precedência sobre falhas operacionais.
     * Em falha operacional retorna o erro do driver; o estado físico dos
     * motores não é garantido pelo contrato.
     */
    esp_err_t (*set_speed)(void *ctx, int left, int right);

    /*
     * Comanda a parada dos dois motores, inclusive se já estiverem parados.
     * ESP_OK confirma que o comando foi aceito, não a imobilidade física.
     * Em falha retorna o erro do driver; não se deve assumir que pararam.
     * Frenagem ou roda livre dependem do driver e devem ser documentadas.
     */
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
