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
 * Histórico: depois de logging_init(), cada linha emitida pelo ESP_LOGx
 * continua indo para o serial e também fica guardada em memória (últimas
 * linhas), para o painel de log ler. A última linha de erro também é
 * guardada na memória RTC, para ser mostrada depois de um reset.
 *
 * Não criar aqui um framework de logging próprio nem logar dentro de
 * loops de controle rápidos (afeta o tempo real).
 */
#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "esp_err.h"
#include "esp_log.h"

/* Tamanho máximo de uma linha guardada no histórico (o serial não é cortado). */
#define LOGGING_LINE_MAX 160

typedef struct {
    uint32_t seq; /* número crescente da linha desde o boot, a partir de 1 */
    char level;   /* 'E', 'W', 'I', 'D', 'V' ou '-' se não reconhecido */
    char text[LOGGING_LINE_MAX];
} logging_line_t;

/* Aplica a configuração de logging do projeto e começa a guardar o histórico. */
esp_err_t logging_init(void);

/*
 * Copia em out a linha mais antiga ainda guardada com seq > after_seq.
 * Retorna false se não há linha nova. Para ler tudo, comece com after_seq = 0
 * e repita com o seq da última linha lida.
 */
bool logging_history_next(uint32_t after_seq, logging_line_t *out);

/* seq da linha mais recente (0 se nenhuma). */
uint32_t logging_history_last_seq(void);

/* Quantidade de linhas de erro (ESP_LOGE) desde o boot. */
uint32_t logging_error_count(void);

/* Motivo do último reset, em texto. */
const char *logging_reset_reason(void);

/* Última linha de erro registrada antes do reset atual ("" se nenhuma). */
const char *logging_error_before_reset(void);
