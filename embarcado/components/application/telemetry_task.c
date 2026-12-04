/*
 * Task de telemetria: lê corrente dos motores e temperatura da seção
 * inferior e publica para o painel de log. Também monta o JSON de status
 * servido pelo painel.
 *
 * Roda no core 0, com prioridade baixa: não interfere nas tasks de controle
 * (core 1). Só monitora; não toma nenhuma ação sobre os motores.
 */
#include <inttypes.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "application.h"
#include "esp_system.h"
#include "events.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "logging.h"
#include "strategy.h"

#define TELEMETRY_PERIOD_MS 20     /* corrente a 50 Hz: o pico de 1 s pega os trancos */
#define TEMPERATURE_PERIOD_MS 1000 /* AHT10 precisa de > 75 ms entre leituras */
#define PEAK_WINDOW_MS 1000

/* Limites para aviso no log — valores iniciais, calibrar com eletroenergia. */
#define CURRENT_ALERT_MA 20000
#define TEMPERATURE_ALERT_C 60.0f

/* Status do controle mais velho que isso, durante a luta, = task de controle parada. */
#define CONTROL_STALE_MS 200

static const char *TAG = "telemetry_task";

static const char *const s_motor_name[EVENTS_CURRENT_SENSOR_COUNT] = {"esquerdo", "direito"};

static void read_currents(const app_health_deps_t *deps, events_health_data_t *data, int32_t *window_peak,
                          bool *was_ok, bool *was_high)
{
    for (int i = 0; i < EVENTS_CURRENT_SENSOR_COUNT; i++) {
        if (!deps->current_ok[i]) {
            data->current_valid[i] = false;
            continue;
        }
        esp_err_t err = current_sensor_read_ma(&deps->current[i], &data->current_ma[i]);
        data->current_valid[i] = err == ESP_OK;
        if (!data->current_valid[i] && was_ok[i]) {
            ESP_LOGW(TAG, "Falha de leitura da corrente do motor %s: %s", s_motor_name[i], esp_err_to_name(err));
        }
        was_ok[i] = data->current_valid[i];
        if (!data->current_valid[i]) {
            continue;
        }

        int32_t abs_ma = abs(data->current_ma[i]);
        if (abs_ma > window_peak[i]) {
            window_peak[i] = abs_ma;
        }
        bool high = abs_ma >= CURRENT_ALERT_MA;
        if (high && !was_high[i]) {
            ESP_LOGW(TAG, "Corrente alta no motor %s: %.1f A", s_motor_name[i], abs_ma / 1000.0f);
        }
        was_high[i] = high;
    }
}

static void read_temperatures(const app_health_deps_t *deps, events_health_data_t *data, bool *was_ok,
                              bool *was_hot)
{
    for (int i = 0; i < EVENTS_TEMPERATURE_SENSOR_COUNT; i++) {
        if (!deps->temperature_ok[i]) {
            data->temperature_valid[i] = false;
            continue;
        }
        esp_err_t err = temperature_sensor_read_celsius(&deps->temperature[i], &data->temperature_c[i]);
        data->temperature_valid[i] = err == ESP_OK;
        if (!data->temperature_valid[i] && was_ok[i]) {
            ESP_LOGW(TAG, "Falha de leitura do sensor de temperatura %d: %s", i, esp_err_to_name(err));
        }
        was_ok[i] = data->temperature_valid[i];
        if (!data->temperature_valid[i]) {
            continue;
        }

        bool hot = data->temperature_c[i] >= TEMPERATURE_ALERT_C;
        if (hot && !was_hot[i]) {
            ESP_LOGW(TAG, "Temperatura alta na seção inferior: %.1f C", data->temperature_c[i]);
        }
        was_hot[i] = hot;
    }
}

void telemetry_task(void *arg)
{
    const app_health_deps_t *deps = arg;
    events_health_data_t data = {0};
    int32_t window_peak[EVENTS_CURRENT_SENSOR_COUNT] = {0};
    bool current_was_ok[EVENTS_CURRENT_SENSOR_COUNT];
    bool current_was_high[EVENTS_CURRENT_SENSOR_COUNT] = {0};
    bool temp_was_ok[EVENTS_TEMPERATURE_SENSOR_COUNT];
    bool temp_was_hot[EVENTS_TEMPERATURE_SENSOR_COUNT] = {0};
    for (int i = 0; i < EVENTS_CURRENT_SENSOR_COUNT; i++) {
        current_was_ok[i] = true;
    }
    for (int i = 0; i < EVENTS_TEMPERATURE_SENSOR_COUNT; i++) {
        temp_was_ok[i] = true;
    }

    uint32_t window_start_ms = app_now_ms();
    /* Primeira temperatura só depois do intervalo: o init já disparou a medição. */
    uint32_t last_temp_ms = window_start_ms;
    TickType_t last_wake = xTaskGetTickCount();

    for (;;) {
        uint32_t now = app_now_ms();
        read_currents(deps, &data, window_peak, current_was_ok, current_was_high);
        if (now - window_start_ms >= PEAK_WINDOW_MS) {
            memcpy(data.current_peak_ma, window_peak, sizeof(window_peak));
            memset(window_peak, 0, sizeof(window_peak));
            window_start_ms = now;
        }
        if (now - last_temp_ms >= TEMPERATURE_PERIOD_MS) {
            read_temperatures(deps, &data, temp_was_ok, temp_was_hot);
            last_temp_ms = now;
        }
        data.timestamp_ms = now;
        events_publish_health(&data);
        vTaskDelayUntil(&last_wake, pdMS_TO_TICKS(TELEMETRY_PERIOD_MS));
    }
}

/* ---- JSON do painel ---- */

typedef struct {
    char *buf;
    size_t len;
    size_t pos;
} json_t;

static void jprintf(json_t *j, const char *fmt, ...) __attribute__((format(printf, 2, 3)));
static void jprintf(json_t *j, const char *fmt, ...)
{
    if (j->pos + 1 >= j->len) {
        return;
    }
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(j->buf + j->pos, j->len - j->pos, fmt, ap);
    va_end(ap);
    if (n > 0) {
        j->pos += (size_t)n;
    }
    if (j->pos >= j->len) {
        j->pos = j->len - 1; /* cortado: o navegador acusa JSON inválido */
    }
}

/* String JSON com escape. */
static void jstr(json_t *j, const char *s)
{
    jprintf(j, "\"");
    for (; *s != '\0'; s++) {
        unsigned char c = (unsigned char)*s;
        if (c == '"' || c == '\\') {
            jprintf(j, "\\%c", c);
        } else if (c < 0x20) {
            jprintf(j, "\\u%04x", c);
        } else {
            jprintf(j, "%c", c);
        }
    }
    jprintf(j, "\"");
}

static void jbools(json_t *j, const bool *v, int n)
{
    jprintf(j, "[");
    for (int i = 0; i < n; i++) {
        jprintf(j, "%s%s", i ? "," : "", v[i] ? "true" : "false");
    }
    jprintf(j, "]");
}

static void json_control(json_t *j, uint32_t now)
{
    events_control_status_t c;
    if (events_peek_control_status(&c) != ESP_OK) {
        jprintf(j, "null");
        return;
    }
    bool na_borda = false;
    for (int i = 0; i < EVENTS_BOUNDARY_SENSOR_COUNT; i++) {
        na_borda |= c.boundary.valid[i] && c.boundary.on_boundary[i];
    }
    /* Na espera o controle não publica: só conta como travado durante a luta. */
    uint32_t idade = c.phase == EVENTS_PHASE_FIGHT ? now - c.timestamp_ms : 0;

    jprintf(j, "{\"fase\":\"%s\",\"estado\":\"%s\",\"cmd\":[%d,%d],\"motor\":[%d,%d],\"movendo\":%s,",
            c.phase == EVENTS_PHASE_FIGHT ? "LUTA" : "ESPERA", strategy_state_name(c.strategy_state), c.cmd_left,
            c.cmd_right, c.motor_left, c.motor_right, (c.motor_left != 0 || c.motor_right != 0) ? "true" : "false");
    jprintf(j, "\"borda\":");
    jbools(j, c.boundary.on_boundary, EVENTS_BOUNDARY_SENSOR_COUNT);
    jprintf(j, ",\"borda_valida\":");
    jbools(j, c.boundary.valid, EVENTS_BOUNDARY_SENSOR_COUNT);
    jprintf(j, ",\"na_borda\":%s,\"falhas_motor\":%" PRIu32 ",\"idade_ms\":%" PRIu32 "}", na_borda ? "true" : "false",
            c.motor_errors, idade > CONTROL_STALE_MS ? idade : 0);
}

static void json_distance(json_t *j)
{
    events_distance_data_t d;
    if (events_peek_distance(&d) != ESP_OK) {
        jprintf(j, "null");
        return;
    }
    bool oponente = false;
    jprintf(j, "{\"mm\":[");
    for (int i = 0; i < EVENTS_DISTANCE_SENSOR_COUNT; i++) {
        if (d.distance_mm[i] == DISTANCE_SENSOR_NO_TARGET) {
            jprintf(j, "%snull", i ? "," : "");
        } else {
            jprintf(j, "%s%u", i ? "," : "", d.distance_mm[i]);
        }
        oponente |= d.valid[i] && d.distance_mm[i] < DISTANCE_DETECT_MM;
    }
    jprintf(j, "],\"valido\":");
    jbools(j, d.valid, EVENTS_DISTANCE_SENSOR_COUNT);
    jprintf(j, ",\"oponente\":%s}", oponente ? "true" : "false");
}

static void json_health(json_t *j)
{
    events_health_data_t h;
    if (events_peek_health(&h) != ESP_OK) {
        jprintf(j, "\"corrente\":null,\"temperatura\":null");
        return;
    }
    jprintf(j, "\"corrente\":{\"ma\":[");
    for (int i = 0; i < EVENTS_CURRENT_SENSOR_COUNT; i++) {
        jprintf(j, "%s%" PRId32, i ? "," : "", h.current_ma[i]);
    }
    jprintf(j, "],\"pico_ma\":[");
    for (int i = 0; i < EVENTS_CURRENT_SENSOR_COUNT; i++) {
        jprintf(j, "%s%" PRId32, i ? "," : "", h.current_peak_ma[i]);
    }
    jprintf(j, "],\"valido\":");
    jbools(j, h.current_valid, EVENTS_CURRENT_SENSOR_COUNT);
    jprintf(j, "},\"temperatura\":{\"c\":[");
    for (int i = 0; i < EVENTS_TEMPERATURE_SENSOR_COUNT; i++) {
        jprintf(j, "%s%.1f", i ? "," : "", h.temperature_c[i]);
    }
    jprintf(j, "],\"valido\":");
    jbools(j, h.temperature_valid, EVENTS_TEMPERATURE_SENSOR_COUNT);
    jprintf(j, "}");
}

size_t app_status_json(char *buf, size_t len)
{
    json_t j = {.buf = buf, .len = len, .pos = 0};
    uint32_t now = app_now_ms();
    buf[0] = '\0';

    jprintf(&j, "{\"uptime_ms\":%" PRIu32 ",\"heap_livre\":%" PRIu32 ",\"motores_ligados\":%s,\"reset\":", now,
            esp_get_free_heap_size(), app_motors_enabled() ? "true" : "false");
    jstr(&j, logging_reset_reason());
    jprintf(&j, ",\"erro_antes_reset\":");
    jstr(&j, logging_error_before_reset());
    jprintf(&j, ",\"erros_desde_boot\":%" PRIu32 ",\"init_falhas\":[", logging_error_count());
    for (size_t i = 0; i < app_init_failure_count(); i++) {
        if (i > 0) {
            jprintf(&j, ",");
        }
        jstr(&j, app_init_failure_get(i));
    }
    jprintf(&j, "],\"controle\":");
    json_control(&j, now);
    jprintf(&j, ",\"distancia\":");
    json_distance(&j);
    jprintf(&j, ",");
    json_health(&j);
    jprintf(&j, "}");
    return j.pos;
}
