/*
 * Contrato de sensor de distância (detecção do oponente).
 *
 * Um driver concreto (ultrassônico, ToF, IR...) deve preencher esta struct.
 *
 * Não colocar aqui detalhes de barramento, pinagem ou do modelo do sensor.
 * Se houver vários sensores do mesmo modelo, adicionar um parâmetro de
 * contexto às funções.
 */
#pragma once

#include <stdint.h>

#include "esp_err.h"

typedef struct {
    /*
     * Lê a distância até o objeto mais próximo, em milímetros.
     * TODO: Definir como representar "nada detectado" e sensores apenas digitais quando o modelo for escolhido.
     */
    esp_err_t (*read_mm)(uint16_t *distance_mm);
} distance_sensor_t;
