/** Simplifica o uso do driver do sensor vl53l1x para devs sem conhecimento de embarcados.
* Autores: Raphael Mendes da Silva e Maria Eduarda Barbosa Santos
*
*/

#include <stdio.h>
#include <stdlib.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_check.h"
#include "sensor_distancia.h"
#include "board.h"

static const char *TAG = "sensor_distancia";

static int sensor_distancia_iniciado = 0;

static esp_err_t selecionar_sensor(const sensor_distancia_t *sensor)
{
    if (sensor == NULL) {
        return ESP_ERR_INVALID_ARG;
    }
    return board_mux_selecionar_canal(sensor->canal_mux);
}

/**
* Inicia um sensor.
* sensor_distancia_t sensor1 = sensor_distancia_iniciar_sensor(BOARD_MUX_CANAL_SENSOR_ESQUERDO);
*/



/** Inicia um sensor de distância VL53L1X pelo canal do multiplexador.
* Seleciona o canal no TCA9548A e inicializa o VL53L1X (sempre 0x29).
*/
sensor_distancia_t sensor_distancia_iniciar_sensor(uint8_t canal_mux) {
    sensor_distancia_t sensor = {0};
    sensor.canal_mux = canal_mux;

    ESP_ERROR_CHECK(board_mux_selecionar_canal(canal_mux));

    i2c_master_bus_handle_t bus = board_i2c_bus();
    if (bus == NULL) {
        ESP_LOGE(TAG, "Barramento I2C não inicializado. Chame board_init() antes.");
        abort();
    }

    vl53l1x_t *sensor_config = (vl53l1x_t*) calloc(1, sizeof(vl53l1x_t));
    if (sensor_config == NULL) {
        ESP_LOGE(TAG, "Falha ao alocar configuração do sensor (canal %u)", canal_mux);
        abort();
    }
    ESP_ERROR_CHECK(vl53l1x_init(sensor_config, bus, BOARD_VL53L1X_ADDR));

    uint16_t id = 0;
    ESP_ERROR_CHECK(vl53l1x_get_sensor_id(sensor_config, &id));
    ESP_LOGI(TAG, "Sensor do canal %u com ID 0x%04X inicializado!", canal_mux, id);

    ESP_ERROR_CHECK(vl53l1x_sensor_init(sensor_config));

    sensor.configuracao = sensor_config;
    sensor.modo_de_distancia = 0;
    return sensor;
}

/**
* Inicia os 3 sensores de distância VL53L1X já com os argumentos definidos
* Ordem do vetor: [ESQUERDO, FRONTAL, DIREITO].
* Retorna os sensores inicalizados ou NULL se já tiver sido inicializado.
 */
sensor_distancia_t* sensor_distancia_iniciar_sensores(void) {
    if (!sensor_distancia_iniciado)
    {
        sensor_distancia_t *sensores = (sensor_distancia_t*) malloc(sizeof(sensor_distancia_t) * SENSOR_DISTANCIA_QUANTIDADE);
        if (sensores == NULL) {
            ESP_LOGE(TAG, "Falha ao alocar vetor de sensores");
            abort();
        }
        sensores[SENSOR_DISTANCIA_ESQUERDO] = sensor_distancia_iniciar_sensor(BOARD_MUX_CANAL_SENSOR_ESQUERDO);
        sensores[SENSOR_DISTANCIA_FRONTAL] = sensor_distancia_iniciar_sensor(BOARD_MUX_CANAL_SENSOR_FRONTAL);
        sensores[SENSOR_DISTANCIA_DIREITO] = sensor_distancia_iniciar_sensor(BOARD_MUX_CANAL_SENSOR_DIREITO);

        sensor_distancia_iniciado = 1;
        return sensores;
    } else {
        ESP_LOGI(TAG, "Operação de inicialização não concluída. Sensores já estavam inicializados!\n");
        return NULL;
    }
}


/**Configura modos de distância e inicializa a
* Há 3 modos:
* CURTO (modo 0): lê até ~1.3m.
* MÉDIO (modo 1): lê até ~2.9m em ambientes escuros.
* LONGO (modo 2): lê até ~4m em ambientes escuros.
*
* Não há um modo por padrão, a função é necessária ser chamada.
*
* Retorna 1 em sucesso, 0 caso o modo seja inválido.
*/
int sensor_distancia_definir_modo_de_distancia(sensor_distancia_t *sensor, int modo) {
    if (sensor == NULL || sensor->configuracao == NULL) {
        return 0;
    }
    if (selecionar_sensor(sensor) != ESP_OK) {
        ESP_LOGW(TAG, "Falha ao selecionar o canal %u do sensor", sensor->canal_mux);
        return 0;
    }
    // TODO: ver valores de
    switch (modo) {
        case 0:
            //TODO
            ESP_ERROR_CHECK(vl53l1x_set_macro_timing(sensor->configuracao, 16)); // tempo em que o sensor captura fotons de uma amostra.
            ESP_ERROR_CHECK(vl53l1x_set_intermeasurement_ms(sensor->configuracao, 20)); // Periodo de mediçao de uma amostra. min: 20, max: 60000ms. Padrão: 100ms.
            sensor->modo_de_distancia = 0;
            break;
        case 1:
            //TODO
            ESP_ERROR_CHECK(vl53l1x_set_macro_timing(sensor->configuracao, 130));
            ESP_ERROR_CHECK(vl53l1x_set_intermeasurement_ms(sensor->configuracao, 33)); // min: 20, max: 60000ms. Padrão: 100ms
            sensor->modo_de_distancia = 1;
            break;
        case 2:
            //TODO
            ESP_ERROR_CHECK(vl53l1x_set_macro_timing(sensor->configuracao, 220));
            ESP_ERROR_CHECK(vl53l1x_set_intermeasurement_ms(sensor->configuracao, 140)); // min: 20, max: 60000ms. Padrão: 100ms
            sensor->modo_de_distancia = 2;
            break;
        default:
            return 0;
            break;
    }
    return 1;
}

/**
* Começa a leitura de n sensores. Retorna 1 em sucesso, 0 em falha.
*/
int sensor_distancia_iniciar_leitura(sensor_distancia_t *sensores, unsigned int n) {
    if (sensores == NULL)
    {
        ESP_LOGI(TAG, "Leitura não iniciada. Ponteiro é NULL!\n");
        return 0;
    }
    for (unsigned int si = 0; si < n; si++)
    {
        if (selecionar_sensor(&sensores[si]) != ESP_OK) {
            ESP_LOGW(TAG, "Falha ao selecionar o canal %u do sensor %u", sensores[si].canal_mux, si);
            return 0;
        }
        ESP_ERROR_CHECK(vl53l1x_start((sensores+si)->configuracao));
    }
    return 1;
}

/**
* Lê n amostras de distãncia do sensor e os filtra através de uma média móvel simples. Lê de acordo com as configurações dos modos de distância, mas permite personalizar a quantidade de amostras lidas.
*
* n_amostras: define quantidade de amostras a serem lidas. Isso afetará diretamente a precisão e o tempo de leitura. Quanto maior o número, mais tempo demora e mais preciso é.
*
* Retorna: a média simples da distância, em milimetros. Retorna SENSOR_DISTANCIA_SEM_LEITURA caso todas as leituras falhem.
*
*/
unsigned int sensor_distancia_ler_filtrado(sensor_distancia_t *sensor, int n_amostras)  { // é importante manter os valores pre-definidos no modo de distancia
    if (sensor == NULL || sensor->configuracao == NULL || n_amostras <= 0) {
        return SENSOR_DISTANCIA_SEM_LEITURA;
    }
    unsigned int soma = 0;
    unsigned int validas = 0;
    for (int amostra_i = 0; amostra_i < n_amostras; amostra_i++)
    {
        if (selecionar_sensor(sensor) != ESP_OK) {
            ESP_LOGW(TAG, "Falha ao selecionar o canal %u do sensor", sensor->canal_mux);
        } else {
            vl53l1x_result_t r = {0};
            esp_err_t err = vl53l1x_read(sensor->configuracao, &r, 200);
            if (err == ESP_OK)
            {
                if (r.status == 0)
                {
                    ESP_LOGI(TAG, "dist=%u mm sigma=%u mm signal=%u kcps ambient=%u kcps",
                             r.distance_mm, r.sigma_mm, r.signal_kcps, r.ambient_kcps);

                    soma += r.distance_mm;
                    validas++;
                }
                else
                {
                    ESP_LOGW(TAG, "invalid status=%u dist=%u mm", r.status, r.distance_mm);
                }
            }
            else
            {
                ESP_LOGW(TAG, "read failed: %s", esp_err_to_name(err));
            }
        }
        vTaskDelay(pdMS_TO_TICKS(50));
    }
    if (validas == 0) {
        return SENSOR_DISTANCIA_SEM_LEITURA;
    }
    return soma / validas;
}

/**
* Lê as amostras que o sensor capturou. Conforme o modo de distância escolhido, filtra n amostras para alcançar sempre cerca de 100ms.
* Retorna o valor de distância tratado.
*/
unsigned int sensor_distancia_ler(sensor_distancia_t *sensor)
{
    unsigned int resultado = 0;

    switch (sensor->modo_de_distancia)
    {
    case 0:
        resultado = sensor_distancia_ler_filtrado(sensor, 5); // 100ms / 20ms
        break;
    case 1:
        resultado = sensor_distancia_ler_filtrado(sensor, 3); // 100ms / 33ms
        break;
    case 2:
        resultado = sensor_distancia_ler_filtrado(sensor, 1); // 100ms / 133ms
        break;
    default:
        return 0;
        break;
    }
    return resultado;

}

/**
*Para a leitura de n sensores. Retorna 1 em sucesso, 0 em falha.
*/
int sensor_distancia_parar_leitura(sensor_distancia_t *sensores, unsigned int n) {
    if (sensores == NULL)
    {
        ESP_LOGI(TAG, "Leitura não iniciada. Ponteiro é NULL!\n");
        return 0;
    }
    for (unsigned int pli = 0; pli < n; pli++)
    {
        if (selecionar_sensor(&sensores[pli]) != ESP_OK) {
            ESP_LOGW(TAG, "Falha ao selecionar o canal %u do sensor %u", sensores[pli].canal_mux, pli);
            return 0;
        }
        ESP_ERROR_CHECK(vl53l1x_stop((sensores+pli)->configuracao));
    }
    return 1;
}

/**
*Limpa os n sensores.
*/
void sensor_distancia_liberar(sensor_distancia_t *sensores, unsigned int n) {
    if (sensores == NULL) {
        return;
    }
    for (unsigned int li = 0; li < n; li++)
    {
        free((sensores+li)->configuracao);
        (sensores+li)->configuracao = NULL;
    }
    free(sensores);
}
