/*
 * Base de logging do projeto.
 *
 * Convenção: cada arquivo .c define
 *     static const char *TAG = "<nome_do_modulo>";
 * e usa as macros do ESP-IDF:
 *     ESP_LOGE  erro que impede a operação
 *     ESP_LOGW  situação inesperada, mas recuperável
 *     ESP_LOGI  eventos importantes (inicialização, mudança de estado)
 *     ESP_LOGD  detalhes para depuração (desligado por padrão)
 *
 * Inclua este header em vez de esp_log.h diretamente, para que mudanças
 * futuras de logging fiquem centralizadas aqui.
 *
 * Não criar aqui um framework de logging próprio nem logar dentro de
 * loops de controle rápidos (afeta o tempo real).
 */
#pragma once

#include "esp_err.h"
#include "esp_log.h"

/* Aplica a configuração de logging do projeto. */
esp_err_t logging_init(void);
