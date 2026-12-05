/*
 * Painel de log via Wi-Fi.
 *
 * Responsabilidades: criar a rede Wi-Fi própria do robô (modo AP) e servir
 * uma página com o status e o log ao vivo:
 *   GET /             página do painel
 *   GET /api/status   JSON gerado pela aplicação (callback status_json)
 *   GET /api/log      últimas linhas do ESP_LOGx (?desde=<seq>)
 *   GET /api/matriz   o que cada zona do cone dos sensores de distância vê (callback matriz_json; lento, ~3 s)
 *   POST /api/motores liga/desliga os motores (?ligar=0|1, callback motors_enable)
 *   POST /api/ota     grava o firmware enviado no corpo e reinicia (desliga os motores antes; ver ota.sh)
 *
 * Não colocar aqui lógica do robô: o conteúdo do status vem da aplicação.
 *
 * Liga/desliga em CONFIG_BUMBLEBEE_TELEMETRY_WIFI (menuconfig).
 *
 * O Wi-Fi e o servidor rodam no core 0; as tasks de controle ficam no core 1.
 */
#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "esp_err.h"

/*
 * Escreve em buf (com '\0') um objeto JSON com o status atual.
 * Retorna o tamanho escrito, sem o '\0'. Chamado pela task do servidor HTTP,
 * uma requisição por vez.
 */
typedef size_t (*telemetry_status_fn)(char *buf, size_t len);

/* Liga (true) ou desliga (false) os motores. Chamado pela task do servidor HTTP. */
typedef void (*telemetry_motors_fn)(bool enable);

typedef struct {
    const char *ssid;
    const char *password; /* "" = rede aberta; senão, mínimo de 8 caracteres */
    uint8_t channel;
    telemetry_status_fn status_json;
    telemetry_motors_fn motors_enable;
    telemetry_status_fn matriz_json; /* mesmo formato de status_json */
} telemetry_config_t;

/* Liga o Wi-Fi em modo AP e o servidor HTTP. O painel fica em http://192.168.4.1 */
esp_err_t telemetry_start(const telemetry_config_t *cfg);
