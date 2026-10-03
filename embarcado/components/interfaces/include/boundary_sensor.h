/*
 * Contrato de sensor de borda (linha branca do dohyo).
 *
 * Um driver concreto (ex.: refletivo IR via ADC ou digital) deve preencher
 * esta struct.
 *
 * Não colocar aqui limiares de calibração nem detalhes de pinagem.
 * Se houver vários sensores do mesmo modelo, adicionar um parâmetro de
 * contexto às funções.
 */
#pragma once

#include <stdbool.h>

#include "esp_err.h"

typedef struct {
    /* Indica se o sensor está sobre a borda. */
    esp_err_t (*is_on_boundary)(bool *on_boundary);
} boundary_sensor_t;
