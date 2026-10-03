/*
 * Comunicação interna entre partes do sistema.
 *
 * Responsabilidades futuras: encapsular os mecanismos do FreeRTOS usados
 * para troca de mensagens entre tasks, por exemplo:
 * - queues (ex.: leituras de sensores para a task de controle);
 * - task notifications (ex.: sinalizar a borda detectada com baixa latência);
 * - event groups (ex.: estados globais como "luta iniciada").
 *
 * Criar apenas os canais concretos que forem necessários, com nomes e
 * tipos específicos. Não implementar aqui um event bus genérico, nem
 * lógica de controle ou acesso a hardware.
 */
#pragma once

#include "esp_err.h"

/* Cria os canais de comunicação. Chamar antes de criar as tasks. */
esp_err_t events_init(void);
