#include "application.h"
#include "board.h"
#include "esp_check.h"
#include "events.h"
#include "logging.h"

static const char *TAG = "application";

esp_err_t application_init(void)
{
    // TODO: Inicializar o logging, a placa e os eventos, e retornar erro se algum deles falhar.

    // TODO: Inicializar os drivers concretos (motor, sensores) quando o hardware for definido,
    //       e guardar as instâncias como motor_t / distance_sensor_t / boundary_sensor_t.

    ESP_LOGI(TAG, "Aplicação inicializada");
    return ESP_OK;
}

esp_err_t application_start(void)
{
    // TODO: Criar a task principal de controle
    // TODO: Implementar a espera dos 5 s obrigatórios do início da luta antes de liberar os motores.

    ESP_LOGI(TAG, "Aplicação iniciada");
    return ESP_OK;
}
