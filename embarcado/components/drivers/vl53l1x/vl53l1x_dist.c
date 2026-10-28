/*
 * Driver do sensor de distância VL53L1X.
 * Autores originais: Raphael Mendes da Silva e Maria Eduarda Barbosa Santos
 *
 * Modo: medição contínua. O sensor só mede de novo depois que o resultado
 * anterior é lido (vl53l1x_read limpa a interrupção), então ler os sensores
 * em rodízio deixa cada um medindo enquanto os outros são lidos.
 * Tempo de leitura: espera a medição pronta, no máximo READ_TIMEOUT_MS.
 * Sem filtro além do status: a estratégia compara com limiar, jitter de
 * poucos cm não importa.
 */
#include "vl53l1x_dist.h"

#include "board.h"
#include "esp_check.h"
#include "logging.h"

/* Modo curto: alcance ~1,3 m. Valores apurados em bancada (datasheet não especifica). */
#define MACRO_TIMING 16
#define INTERMEASUREMENT_MS 20
#define READ_TIMEOUT_MS 50

/* Status do VL53L1X: 0 = OK; 4 = fora dos limites, confiável mas menos preciso. */
#define STATUS_OK 0
#define STATUS_OUT_OF_BOUNDS 4

static const char *TAG = "vl53l1x_dist";

static esp_err_t vl53l1x_dist_read_mm(void *ctx, uint16_t *distance_mm)
{
    vl53l1x_dist_t *s = ctx;
    vl53l1x_result_t r;

    /* Sem log aqui: caminho rápido. Quem chama loga quando a falha começa. */
    esp_err_t err = board_mux_selecionar_canal(s->canal_mux);
    if (err != ESP_OK) {
        return err;
    }
    err = vl53l1x_read(&s->dev, &r, READ_TIMEOUT_MS);
    if (err != ESP_OK) {
        return err;
    }

    ESP_LOGD(TAG, "canal=%u status=%u dist=%u mm sigma=%u mm signal=%u kcps ambient=%u kcps", s->canal_mux,
             r.status, r.distance_mm, r.sigma_mm, r.signal_kcps, r.ambient_kcps);
    *distance_mm = r.status == STATUS_OK || r.status == STATUS_OUT_OF_BOUNDS ? r.distance_mm
                                                                              : DISTANCE_SENSOR_NO_TARGET;
    return ESP_OK;
}

esp_err_t vl53l1x_dist_init(vl53l1x_dist_t *s, i2c_master_bus_handle_t bus, uint8_t canal_mux)
{
    ESP_RETURN_ON_FALSE(bus != NULL, ESP_ERR_INVALID_ARG, TAG, "Barramento I2C nulo. Chame board_init() antes.");
    s->canal_mux = canal_mux;

    ESP_RETURN_ON_ERROR(board_mux_selecionar_canal(canal_mux), TAG, "Falha ao selecionar o canal %u", canal_mux);
    ESP_RETURN_ON_ERROR(vl53l1x_init(&s->dev, bus, BOARD_VL53L1X_ADDR), TAG, "Falha ao iniciar o canal %u",
                        canal_mux);

    uint16_t id = 0;
    ESP_RETURN_ON_ERROR(vl53l1x_get_sensor_id(&s->dev, &id), TAG, "Falha ao ler o ID do canal %u", canal_mux);
    ESP_RETURN_ON_ERROR(vl53l1x_sensor_init(&s->dev), TAG, "Falha no SensorInit do canal %u", canal_mux);
    ESP_RETURN_ON_ERROR(vl53l1x_set_macro_timing(&s->dev, MACRO_TIMING), TAG, "Falha no macro timing");
    ESP_RETURN_ON_ERROR(vl53l1x_set_intermeasurement_ms(&s->dev, INTERMEASUREMENT_MS), TAG,
                        "Falha no intermeasurement");
    ESP_RETURN_ON_ERROR(vl53l1x_start(&s->dev), TAG, "Falha ao iniciar a medição do canal %u", canal_mux);

    ESP_LOGI(TAG, "Sensor do canal %u com ID 0x%04X inicializado", canal_mux, id);
    return ESP_OK;
}

distance_sensor_t vl53l1x_dist_create(vl53l1x_dist_t *s)
{
    return (distance_sensor_t){
        .read_mm = vl53l1x_dist_read_mm,
        .ctx = s,
    };
}
