#include "logging.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "esp_attr.h"
#include "esp_system.h"
#include "freertos/FreeRTOS.h"

static const char *TAG = "logging";

/* Histórico em memória: ~11 KB. Linhas mais antigas são sobrescritas. */
#define HISTORY_LINES 64

/* Marca de que s_rtc_last_error foi escrito por este firmware (RTC tem lixo após ligar na energia). */
#define RTC_MAGIC 0xB0B0CAFEu

static logging_line_t s_history[HISTORY_LINES];
static uint32_t s_last_seq; /* 0 = nenhuma linha ainda; a primeira é 1 */
static char s_pending[LOGGING_LINE_MAX];
static size_t s_pending_len;
static uint32_t s_error_count;
static portMUX_TYPE s_lock = portMUX_INITIALIZER_UNLOCKED;
static vprintf_like_t s_original_vprintf;

static const char *s_reset_reason = "";
static char s_error_before_reset[LOGGING_LINE_MAX];

/* Sobrevive a resets por software, panic e watchdog (não a desligar da energia). */
static RTC_NOINIT_ATTR uint32_t s_rtc_magic;
static RTC_NOINIT_ATTR char s_rtc_last_error[LOGGING_LINE_MAX];

static const char *reset_reason_str(esp_reset_reason_t reason)
{
    switch (reason) {
    case ESP_RST_POWERON:  return "ligado na energia";
    case ESP_RST_SW:       return "reinício por software";
    case ESP_RST_PANIC:    return "erro fatal no código (panic)";
    case ESP_RST_INT_WDT:
    case ESP_RST_TASK_WDT:
    case ESP_RST_WDT:      return "watchdog (alguma task travou)";
    case ESP_RST_BROWNOUT: return "queda de tensão (brownout)";
    default:               return "outro";
    }
}

/* Nível pelo prefixo padrão do ESP_LOGx: "E (123) tag: ...". */
static char line_level(const char *text)
{
    if (strchr("EWIDV", text[0]) != NULL && text[0] != '\0' && text[1] == ' ' && text[2] == '(') {
        return text[0];
    }
    return '-';
}

/* Chamar com s_lock. */
static void commit_pending(void)
{
    if (s_pending_len == 0) {
        return;
    }
    s_pending[s_pending_len] = '\0';
    s_last_seq++;
    logging_line_t *line = &s_history[s_last_seq % HISTORY_LINES];
    line->seq = s_last_seq;
    line->level = line_level(s_pending);
    memcpy(line->text, s_pending, s_pending_len + 1);
    if (line->level == 'E') {
        s_error_count++;
        memcpy(s_rtc_last_error, s_pending, s_pending_len + 1);
        s_rtc_magic = RTC_MAGIC;
    }
    s_pending_len = 0;
}

/* Chamar com s_lock. Remove as cores ANSI e quebra em linhas. */
static void append_text(const char *text, bool truncated)
{
    for (const char *p = text; *p != '\0'; p++) {
        if (*p == '\033') {
            while (*p != '\0' && *p != 'm') {
                p++;
            }
            if (*p == '\0') {
                break;
            }
            continue;
        }
        if (*p == '\n' || *p == '\r') {
            commit_pending();
        } else if (s_pending_len < LOGGING_LINE_MAX - 1) {
            s_pending[s_pending_len++] = *p;
        }
    }
    /* Linha maior que o buffer perdeu o '\n': fecha assim mesmo. */
    if (truncated) {
        commit_pending();
    }
}

/*
 * Substitui o vprintf do ESP_LOGx: escreve no serial exatamente como antes e
 * guarda uma cópia no histórico. Só roda quando algum log é emitido, então
 * não pesa nos loops rápidos (que já não logam a cada ciclo).
 */
static int capture_vprintf(const char *fmt, va_list args)
{
    va_list copy;
    va_copy(copy, args);
    int ret = s_original_vprintf(fmt, args);

    char buf[LOGGING_LINE_MAX];
    int n = vsnprintf(buf, sizeof(buf), fmt, copy);
    va_end(copy);

    if (n > 0) {
        taskENTER_CRITICAL(&s_lock);
        append_text(buf, n >= (int)sizeof(buf));
        taskEXIT_CRITICAL(&s_lock);
    }
    return ret;
}

esp_err_t logging_init(void)
{
    /* Nível padrão de todos os módulos. */
    esp_log_level_set("*", ESP_LOG_INFO);

    /* Para investigar um módulo específico, suba só o nível dele. Ex.:
     * esp_log_level_set("motor", ESP_LOG_DEBUG);
     */

    esp_reset_reason_t reason = esp_reset_reason();
    s_reset_reason = reset_reason_str(reason);

    /* Antes de instalar o hook: o próximo erro sobrescreve o registro do RTC. */
    if (reason != ESP_RST_POWERON && s_rtc_magic == RTC_MAGIC) {
        s_rtc_last_error[LOGGING_LINE_MAX - 1] = '\0';
        strcpy(s_error_before_reset, s_rtc_last_error);
    }
    s_rtc_magic = 0;

    s_original_vprintf = esp_log_set_vprintf(capture_vprintf);

    if (reason == ESP_RST_POWERON || reason == ESP_RST_SW) {
        ESP_LOGI(TAG, "Último reset: %s", s_reset_reason);
    } else {
        ESP_LOGW(TAG, "Último reset: %s (%d)", s_reset_reason, reason);
    }
    if (s_error_before_reset[0] != '\0') {
        ESP_LOGW(TAG, "Último erro antes do reset: %s", s_error_before_reset);
    }

    return ESP_OK;
}

bool logging_history_next(uint32_t after_seq, logging_line_t *out)
{
    bool found = false;
    taskENTER_CRITICAL(&s_lock);
    uint32_t oldest = s_last_seq >= HISTORY_LINES ? s_last_seq - HISTORY_LINES + 1 : 1;
    uint32_t want = after_seq + 1 < oldest ? oldest : after_seq + 1;
    if (s_last_seq != 0 && want <= s_last_seq) {
        *out = s_history[want % HISTORY_LINES];
        found = true;
    }
    taskEXIT_CRITICAL(&s_lock);
    return found;
}

uint32_t logging_history_last_seq(void)
{
    taskENTER_CRITICAL(&s_lock);
    uint32_t seq = s_last_seq;
    taskEXIT_CRITICAL(&s_lock);
    return seq;
}

uint32_t logging_error_count(void)
{
    taskENTER_CRITICAL(&s_lock);
    uint32_t n = s_error_count;
    taskEXIT_CRITICAL(&s_lock);
    return n;
}

const char *logging_reset_reason(void)
{
    return s_reset_reason;
}

const char *logging_error_before_reset(void)
{
    return s_error_before_reset;
}
