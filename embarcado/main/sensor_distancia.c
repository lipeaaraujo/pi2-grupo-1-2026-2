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
#include "driver/i2c_master.h"
#include "vl53l1x.h"

static const char *TAG = "sensor_distancia";

int sensor_distancia_iniciado = 0;

#define I2C_PORT_NUM 0
#define I2C_SPEED_HZ 400000


#define SENSOR_1_I2C_SCL_GPIO 18
#define SENSOR_1_I2C_SDA_GPIO 17
#define SENSOR_1_VL53L1X_ADDR_7BIT 0x29

#define SENSOR_2_I2C_SCL_GPIO 16
#define SENSOR_2_I2C_SDA_GPIO 15
#define SENSOR_2_VL53L1X_ADDR_7BIT 0x2A

#define SENSOR_3_I2C_SCL_GPIO 14
#define SENSOR_3_I2C_SDA_GPIO 13
#define SENSOR_3_VL53L1X_ADDR_7BIT 0x2B


typedef struct
{
    vl53l1x_t *configuracao;
    int modo_de_distancia;
} sensor_distancia_t;

/**
* Inicia um sensor.
* sensor_distancia_t sensor1 = sensor_distancia_iniciar();
* sensor_distancia_t sensor2 = sensor_distancia_iniciar();
*/



/** Inicia um sensor de distância VL53L1X manualmente. Não recomendada para quem não ter noção de programação embarcada.
*
*/
sensor_distancia_t sensor_distancia_iniciar_sensor(int sda_gpio, int scl_gpio, int endereco_i2c_sensor) {
    i2c_master_bus_config_t bus_cfg = {
        .i2c_port = I2C_PORT_NUM,
        .sda_io_num = sda_gpio,
        .scl_io_num = scl_gpio,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };

    i2c_master_bus_handle_t bus = NULL;
    ESP_ERROR_CHECK(i2c_new_master_bus(&bus_cfg, &bus));

    vl53l1x_t *sensor_config = (vl53l1x_t*) calloc(1, sizeof(vl53l1x_t));
    ESP_ERROR_CHECK(vl53l1x_init(sensor_config, bus, endereco_i2c_sensor));

    uint16_t id = 0;
    ESP_ERROR_CHECK(vl53l1x_get_sensor_id(sensor_config, &id));
    ESP_LOGI(TAG, "Sensor 0x%04X inicializado!", id);

    ESP_ERROR_CHECK(vl53l1x_sensor_init(sensor_config));
    return (sensor_distancia_t){sensor_config, 0};
}

/**
* Inicia os 3 sensores de distância VL53L1X já com os argumentos definidos
* Retorna os sensores inicalizados ou NULL se já tiver sido inicializado.
 */
sensor_distancia_t* sensor_distancia_iniciar_sensores(void) {
    if (!sensor_distancia_iniciado)
    {
        sensor_distancia_t *sensores = (sensor_distancia_t*) malloc(sizeof(sensor_distancia_t)*3);
        sensores[0] = sensor_distancia_iniciar_sensor(SENSOR_1_I2C_SDA_GPIO, SENSOR_1_I2C_SCL_GPIO, SENSOR_1_VL53L1X_ADDR_7BIT);
        sensores[1] = sensor_distancia_iniciar_sensor(SENSOR_2_I2C_SDA_GPIO, SENSOR_2_I2C_SCL_GPIO, SENSOR_2_VL53L1X_ADDR_7BIT);
        sensores[2] = sensor_distancia_iniciar_sensor(SENSOR_3_I2C_SDA_GPIO, SENSOR_3_I2C_SCL_GPIO, SENSOR_3_VL53L1X_ADDR_7BIT);
        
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
        ESP_ERROR_CHECK(vl53l1x_start((sensores+si)->configuracao));
    }
    return 1;
}

/**
* Lê n amostras de distãncia do sensor e os filtra através de uma média móvel simples. Lê de acordo com as configurações dos modos de distância, mas permite personalizar a quantidade de amostras lidas.
* 
* n_amostras: define quantidade de amostras a serem lidas. Isso afetará diretamente a precisão e o tempo de leitura. Quanto maior o número, mais tempo demora e mais preciso é.
* 
* Retorna: a média simples da distância, em milimetros. Retorna o valor máximo do unsigned int caso todas as leituras falhem.
*
*/
unsigned int sensor_distancia_ler_filtrado(sensor_distancia_t *sensor, int n_amostras)  { // é importante manter os valores pre-definidos no modo de distancia
    unsigned int resultado = 0;
    for (size_t amostra_i = 0; amostra_i < n_amostras ; amostra_i++)
    {
        vl53l1x_result_t r = {0};
        esp_err_t err = vl53l1x_read(sensor->configuracao, &r, 200);
        if (err == ESP_OK)
        {
            if (r.status == 0)
            {
                ESP_LOGI(TAG, "dist=%u mm sigma=%u mm signal=%u kcps ambient=%u kcps",
                         r.distance_mm, r.sigma_mm, r.signal_kcps, r.ambient_kcps);
                         
                resultado =+ r.distance_mm;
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
        vTaskDelay(pdMS_TO_TICKS(50));
    }
    if (resultado == 0) {
        resultado = -1;
    } else {
        resultado = resultado / n_amostras;
    }
    return resultado;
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
        ESP_ERROR_CHECK(vl53l1x_stop((sensores+pli)->configuracao));
    }
    return 1;
}

/**
*Limpa os n sensores.
*/
void sensor_distancia_liberar(sensor_distancia_t *sensores, unsigned int n) {
    for (unsigned int li = 0; li < n; li++)
    {
        free((sensores+li)->configuracao);
    }
    free(sensores);
}