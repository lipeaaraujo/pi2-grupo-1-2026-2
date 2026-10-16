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


int sensor_distancia_definir_modo_de_distancia(sensor_distancia_t *sensor, int modo) {
    if (sensor == NULL || sensor->configuracao == NULL) {
        return 0;
    }
    if (selecionar_sensor(sensor) != ESP_OK) {
        ESP_LOGW(TAG, "Falha ao selecionar o canal %u do sensor", sensor->canal_mux);
        return 0;
    }
    // macro time: tempo em que o sensor captura fotons de uma amostra.
    //      Maiores valores aumentam alcance, mas aumentam consumo de energia.
    //      Min: 1, max: 255.
    // intermeasurement: tempo entre 2 medições.
    //      Min: 20ms, max: 60.000ms.
    // Datasheet não especifica os valores de cada um, então foram colocados valores arbitrários e apurou-se os resultados.
    switch (modo) {
        case 0:
            ESP_ERROR_CHECK(vl53l1x_set_macro_timing(sensor->configuracao, 16));
            ESP_ERROR_CHECK(vl53l1x_set_intermeasurement_ms(sensor->configuracao, 20));
            sensor->modo_de_distancia = 0;
            break;
        case 1:
            ESP_ERROR_CHECK(vl53l1x_set_macro_timing(sensor->configuracao, 130));
            ESP_ERROR_CHECK(vl53l1x_set_intermeasurement_ms(sensor->configuracao, 33));
            sensor->modo_de_distancia = 1;
            break;
        case 2:
            ESP_ERROR_CHECK(vl53l1x_set_macro_timing(sensor->configuracao, 220));
            ESP_ERROR_CHECK(vl53l1x_set_intermeasurement_ms(sensor->configuracao, 140));
            sensor->modo_de_distancia = 2;
            break;
        default:
            return 0;
            break;
    }
    return 1;
}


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

esp_err_t sensor_distancia_ler_filtrado(sensor_distancia_t *sensor, int n_amostras, uint16_t* distancia_mm)  { // é importante manter os valores pre-definidos no modo de distancia
    if (sensor == NULL || sensor->configuracao == NULL || n_amostras <= 0) {
        ESP_LOGW(TAG, "Falha nos argumentos - (sensor == NULL) = %d; (sensor->configuracao == NULL) = %d; n_amostras: %d\n", sensor == NULL, sensor->configuracao == NULL, n_amostras);        
        return ESP_ERR_INVALID_ARG;
    }
    vl53l1x_result_t resultados[n_amostras];
    for (int amostra_i = 0; amostra_i < n_amostras; amostra_i++)
    {
        if (selecionar_sensor(sensor) != ESP_OK) {
            ESP_LOGW(TAG, "Falha ao selecionar o canal %u do sensor", sensor->canal_mux);
            return ESP_FAIL;
        } else {
            vl53l1x_result_t r = {0};
            esp_err_t err = vl53l1x_read(sensor->configuracao, &r, 200);
            if (err == ESP_OK)
            {
                resultados[amostra_i] = r;
            }
            else
            {
                ESP_LOGW(TAG, "Falha de leitura: %s", esp_err_to_name(err));
                return ESP_FAIL;
            }
        }
        //vTaskDelay(pdMS_TO_TICKS(50)); // serve só pra leitura até onde sei.
    }
    int valido = 1;
    uint16_t soma = 0;
    for (int amostra_j = 0; amostra_j < n_amostras; amostra_j++) {
        vl53l1x_result_t resultado_j = resultados[amostra_j];
        // status 0 = OK; status 4 = out of bounds;
        // status 4 sem status 2 próximo é confiável, mas menos milimetricamente preciso.
        if (resultado_j.status == 0 || resultado_j.status == 4) {
            soma += resultado_j.distance_mm;
            //ESP_LOGI(TAG, "status=%u dist=%u mm sigma=%u mm signal=%u kcps ambient=%u kcps",
            //    resultado_j.status, resultado_j.distance_mm, resultado_j.sigma_mm, resultado_j.signal_kcps, resultado_j.ambient_kcps);
        }
        else
        {
            valido = 0;
            //ESP_LOGW(TAG, "status=%u dist=%u mm sigma=%u mm signal=%u kcps ambient=%u kcps", 
            //            resultado_j.status, resultado_j.distance_mm, resultado_j.sigma_mm, resultado_j.signal_kcps, resultado_j.ambient_kcps);
        }
    }
    if (!valido) {
        *distance_mm = DISTANCE_SENSOR_NO_TARGET;
        return ESP_OK;
    }
    *distancia_mm = soma / n_amostras;
    return ESP_OK;
}


esp_err_t sensor_distancia_ler(sensor_distancia_t *sensor, uint16_t* distancia_mm)
{
    if (sensor == NULL) {
        return ESP_ERR_INVALID_ARG;
    }
    uint16_t distancia = 0;
    esp_err_t resultado;

    switch (sensor->modo_de_distancia)
    {
    case 0:
        resultado = sensor_distancia_ler_filtrado(sensor, 5, distancia_mm); // 100ms / 20ms
        break;
    case 1:
        resultado = sensor_distancia_ler_filtrado(sensor, 3, distancia_mm); // 100ms / 33ms
        break;
    case 2:
        resultado = sensor_distancia_ler_filtrado(sensor, 1, distancia_mm); // 100ms / 133ms
        break;
    default:
        return ESP_ERR_INVALID_ARG;
        break;
    }
    return resultado;

}


int sensor_distancia_parar_leitura(sensor_distancia_t *sensores, unsigned int n) {
    if (sensores == NULL)
    {
        ESP_LOGW(TAG, "Leitura não iniciada. Ponteiro é NULL!\n");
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


void sensor_distancia_liberar(sensor_distancia_t *sensores, unsigned int n) {
    if (sensores == NULL) {
        ESP_LOGW(TAG, "Liberação não iniciada. Ponteiro é NULL!\n");
        return;
    }
    for (unsigned int li = 0; li < n; li++)
    {
        free((sensores+li)->configuracao);
        (sensores+li)->configuracao = NULL;
    }
    free(sensores);
}

distance_sensor_t sensor_distancia_como_interface(sensor_distancia_t *sensor)
{
    return (distance_sensor_t){
        .read_mm = sensor_distancia_ler,
        .ctx = sensor
    };
}
