#include "telemetry.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "esp_check.h"
#include "esp_event.h"
#include "esp_http_server.h"
#include "esp_ota_ops.h"
#include "esp_system.h"
#include "esp_netif.h"
#include "esp_wifi.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "logging.h"
#include "nvs_flash.h"

static const char *TAG = "telemetry";

#define MAX_CLIENTS 4
#define STATUS_BUF_SIZE 2048
#define LOG_LINES_PER_REQUEST 40
#define WIFI_PASSWORD_MIN 8
#define OTA_CHUNK 1024

/* Página do painel, embutida no binário (EMBED_TXTFILES em CMakeLists.txt). */
extern const char painel_html_start[] asm("_binary_painel_html_start");
extern const char painel_html_end[] asm("_binary_painel_html_end");

static telemetry_status_fn s_status_json;
static telemetry_motors_fn s_motors_enable;
static telemetry_status_fn s_matriz_json;
static httpd_handle_t s_server;

/* O servidor atende uma requisição por vez, então um buffer estático basta. */
static char s_status_buf[STATUS_BUF_SIZE];

static esp_err_t painel_get(httpd_req_t *req)
{
    httpd_resp_set_type(req, "text/html; charset=utf-8");
    /* EMBED_TXTFILES acrescenta um '\0' no fim: não enviar. */
    return httpd_resp_send(req, painel_html_start, painel_html_end - painel_html_start - 1);
}

static esp_err_t json_get(httpd_req_t *req, telemetry_status_fn fn)
{
    size_t n = fn(s_status_buf, sizeof(s_status_buf));
    httpd_resp_set_type(req, "application/json");
    httpd_resp_set_hdr(req, "Cache-Control", "no-store");
    return httpd_resp_send(req, s_status_buf, n);
}

static esp_err_t status_get(httpd_req_t *req)
{
    return json_get(req, s_status_json);
}

static esp_err_t matriz_get(httpd_req_t *req)
{
    return json_get(req, s_matriz_json);
}

/* Escreve text em out como string JSON (com aspas). Retorna o tamanho escrito. */
static size_t json_string(char *out, size_t len, const char *text)
{
    size_t o = 0;
    if (len < 3) {
        return 0;
    }
    out[o++] = '"';
    for (const char *p = text; *p != '\0' && o + 7 < len; p++) {
        unsigned char c = (unsigned char)*p;
        if (c == '"' || c == '\\') {
            out[o++] = '\\';
            out[o++] = (char)c;
        } else if (c < 0x20) {
            o += snprintf(out + o, len - o, "\\u%04x", c);
        } else {
            out[o++] = (char)c;
        }
    }
    out[o++] = '"';
    out[o] = '\0';
    return o;
}

static esp_err_t log_get(httpd_req_t *req)
{
    uint32_t desde = 0;
    char query[32];
    char valor[12];
    if (httpd_req_get_url_query_str(req, query, sizeof(query)) == ESP_OK &&
        httpd_query_key_value(query, "desde", valor, sizeof(valor)) == ESP_OK) {
        desde = strtoul(valor, NULL, 10);
    }

    httpd_resp_set_type(req, "application/json");
    httpd_resp_set_hdr(req, "Cache-Control", "no-store");

    /* "ultimo" permite ao navegador perceber que o robô reiniciou (ultimo < desde). */
    char buf[2 * LOGGING_LINE_MAX + 48];
    int n = snprintf(buf, sizeof(buf), "{\"ultimo\":%lu,\"linhas\":[", (unsigned long)logging_history_last_seq());
    ESP_RETURN_ON_ERROR(httpd_resp_send_chunk(req, buf, n), TAG, "Falha ao enviar o log");

    logging_line_t linha;
    for (int i = 0; i < LOG_LINES_PER_REQUEST && logging_history_next(desde, &linha); i++) {
        n = snprintf(buf, sizeof(buf), "%s{\"n\":%lu,\"nivel\":\"%c\",\"texto\":", i == 0 ? "" : ",",
                     (unsigned long)linha.seq, linha.level);
        n += json_string(buf + n, sizeof(buf) - n - 1, linha.text);
        buf[n++] = '}';
        ESP_RETURN_ON_ERROR(httpd_resp_send_chunk(req, buf, n), TAG, "Falha ao enviar o log");
        desde = linha.seq;
    }

    ESP_RETURN_ON_ERROR(httpd_resp_send_chunk(req, "]}", 2), TAG, "Falha ao enviar o log");
    return httpd_resp_send_chunk(req, NULL, 0);
}

static esp_err_t motores_post(httpd_req_t *req)
{
    char query[16];
    char valor[2];
    if (httpd_req_get_url_query_str(req, query, sizeof(query)) != ESP_OK ||
        httpd_query_key_value(query, "ligar", valor, sizeof(valor)) != ESP_OK ||
        (valor[0] != '0' && valor[0] != '1')) {
        return httpd_resp_send_err(req, HTTPD_400_BAD_REQUEST, "use ?ligar=0 ou ?ligar=1");
    }
    s_motors_enable(valor[0] == '1');
    return httpd_resp_sendstr(req, "ok");
}

/* Recebe o .bin no corpo e grava no app que não está rodando; se tudo der certo, reinicia nele.
 * Desliga os motores antes: a gravação leva segundos e o robô não pode ficar andando sem controle. */
static esp_err_t ota_post(httpd_req_t *req)
{
    static char buf[OTA_CHUNK]; /* uma requisição por vez */
    const esp_partition_t *destino = esp_ota_get_next_update_partition(NULL);
    esp_ota_handle_t ota;
    if (destino == NULL || esp_ota_begin(destino, req->content_len, &ota) != ESP_OK) {
        return httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "falha ao iniciar a OTA");
    }
    s_motors_enable(false);
    ESP_LOGW(TAG, "OTA: recebendo %d bytes para %s", (int)req->content_len, destino->label);

    for (size_t falta = req->content_len; falta > 0;) {
        int n = httpd_req_recv(req, buf, falta < sizeof(buf) ? falta : sizeof(buf));
        if (n == HTTPD_SOCK_ERR_TIMEOUT) {
            continue;
        }
        if (n <= 0 || esp_ota_write(ota, buf, n) != ESP_OK) {
            esp_ota_abort(ota);
            return httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "falha ao receber/gravar");
        }
        falta -= n;
    }
    if (esp_ota_end(ota) != ESP_OK || esp_ota_set_boot_partition(destino) != ESP_OK) {
        return httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "imagem inválida");
    }
    ESP_LOGW(TAG, "OTA ok, reiniciando em %s", destino->label);
    httpd_resp_sendstr(req, "ok, reiniciando");
    vTaskDelay(pdMS_TO_TICKS(500)); /* deixa a resposta sair */
    esp_restart();
    return ESP_OK;
}

static esp_err_t wifi_ap_start(const telemetry_config_t *cfg)
{
    /* O Wi-Fi guarda a calibração do rádio na NVS. */
    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_RETURN_ON_ERROR(nvs_flash_erase(), TAG, "Falha ao apagar a NVS");
        err = nvs_flash_init();
    }
    ESP_RETURN_ON_ERROR(err, TAG, "Falha ao inicializar a NVS");

    ESP_RETURN_ON_ERROR(esp_netif_init(), TAG, "Falha ao inicializar a pilha de rede");
    err = esp_event_loop_create_default();
    ESP_RETURN_ON_FALSE(err == ESP_OK || err == ESP_ERR_INVALID_STATE, err, TAG, "Falha ao criar o event loop");
    ESP_RETURN_ON_FALSE(esp_netif_create_default_wifi_ap() != NULL, ESP_FAIL, TAG, "Falha ao criar a interface AP");

    wifi_init_config_t init_cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_RETURN_ON_ERROR(esp_wifi_init(&init_cfg), TAG, "Falha ao inicializar o Wi-Fi");
    ESP_RETURN_ON_ERROR(esp_wifi_set_storage(WIFI_STORAGE_RAM), TAG, "Falha ao configurar o Wi-Fi");

    size_t senha_len = strlen(cfg->password);
    ESP_RETURN_ON_FALSE(senha_len == 0 || senha_len >= WIFI_PASSWORD_MIN, ESP_ERR_INVALID_ARG, TAG,
                        "Senha do Wi-Fi precisa ter %d caracteres ou mais (ou ficar vazia)", WIFI_PASSWORD_MIN);

    wifi_config_t ap = {
        .ap = {
            .channel = cfg->channel,
            .max_connection = MAX_CLIENTS,
            .authmode = senha_len == 0 ? WIFI_AUTH_OPEN : WIFI_AUTH_WPA2_PSK,
        },
    };
    strlcpy((char *)ap.ap.ssid, cfg->ssid, sizeof(ap.ap.ssid));
    ap.ap.ssid_len = (uint8_t)strlen((char *)ap.ap.ssid);
    strlcpy((char *)ap.ap.password, cfg->password, sizeof(ap.ap.password));

    ESP_RETURN_ON_ERROR(esp_wifi_set_mode(WIFI_MODE_AP), TAG, "Falha ao colocar o Wi-Fi em modo AP");
    ESP_RETURN_ON_ERROR(esp_wifi_set_config(WIFI_IF_AP, &ap), TAG, "Falha ao configurar a rede");
    ESP_RETURN_ON_ERROR(esp_wifi_start(), TAG, "Falha ao ligar o Wi-Fi");
    return ESP_OK;
}

static esp_err_t http_start(void)
{
    httpd_config_t cfg = HTTPD_DEFAULT_CONFIG();
    cfg.core_id = 0;           /* longe das tasks de controle (core 1) */
    cfg.lru_purge_enable = true; /* navegador que sumiu não prende conexão */

    ESP_RETURN_ON_ERROR(httpd_start(&s_server, &cfg), TAG, "Falha ao iniciar o servidor HTTP");

    const httpd_uri_t rotas[] = {
        {.uri = "/", .method = HTTP_GET, .handler = painel_get},
        {.uri = "/api/status", .method = HTTP_GET, .handler = status_get},
        {.uri = "/api/log", .method = HTTP_GET, .handler = log_get},
        {.uri = "/api/matriz", .method = HTTP_GET, .handler = matriz_get},
        {.uri = "/api/motores", .method = HTTP_POST, .handler = motores_post},
        {.uri = "/api/ota", .method = HTTP_POST, .handler = ota_post},
    };
    for (size_t i = 0; i < sizeof(rotas) / sizeof(rotas[0]); i++) {
        ESP_RETURN_ON_ERROR(httpd_register_uri_handler(s_server, &rotas[i]), TAG, "Falha ao registrar %s",
                            rotas[i].uri);
    }
    return ESP_OK;
}

esp_err_t telemetry_start(const telemetry_config_t *cfg)
{
    ESP_RETURN_ON_FALSE(cfg != NULL && cfg->ssid != NULL && cfg->password != NULL && cfg->status_json != NULL &&
                            cfg->motors_enable != NULL && cfg->matriz_json != NULL,
                        ESP_ERR_INVALID_ARG, TAG, "Configuração do painel incompleta");
    s_status_json = cfg->status_json;
    s_motors_enable = cfg->motors_enable;
    s_matriz_json = cfg->matriz_json;

    ESP_RETURN_ON_ERROR(wifi_ap_start(cfg), TAG, "Falha ao criar a rede do painel");
    ESP_RETURN_ON_ERROR(http_start(), TAG, "Falha ao iniciar o painel");

    /* Firmware novo chegou até aqui com o Wi-Fi no ar (dá para regravar): cancela o rollback. */
    esp_ota_img_states_t estado;
    if (esp_ota_get_state_partition(esp_ota_get_running_partition(), &estado) == ESP_OK &&
        estado == ESP_OTA_IMG_PENDING_VERIFY) {
        esp_ota_mark_app_valid_cancel_rollback();
    }

    ESP_LOGI(TAG, "Painel de log no ar: rede \"%s\", http://192.168.4.1", cfg->ssid);
    return ESP_OK;
}
