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

#include "VL53L1X_ULP_platform.h"

#include "board.h"
#include "esp_check.h"
#include "logging.h"

/* Modo curto: alcance ~1,3 m. Valores apurados em bancada (datasheet não especifica). */
#define MACRO_TIMING 16
#define INTERMEASUREMENT_MS 20
#define READ_TIMEOUT_MS 50

/* ROI: região da matriz 16x16 de SPADs que o sensor usa (cone total ~27°, ~1,7° por linha/coluna). Faixa baixa
 * e deslocada para cima: o cone não pega o chão nem a borda branca. Calibrar com a mão no chão, na frente do
 * sensor: se ROI_SOBE piorar (vê mais o chão), inverter o sinal; depende de como o sensor está montado (se ele
 * estiver de lado, trocar ROI_LARGURA e ROI_ALTURA). Ver AN5191 da ST. */
#define ROI_LARGURA 16 /* colunas: abertura horizontal (4..16) */
#define ROI_ALTURA  6  /* linhas: abertura vertical (4..16) */
#define ROI_SOBE    4  /* linhas acima do centro da matriz */
#define ROI_CENTRO_Y (8 + ROI_SOBE)
_Static_assert(ROI_LARGURA >= 4 && ROI_LARGURA <= 16 && ROI_ALTURA >= 4 && ROI_ALTURA <= 16, "ROI de 4 a 16");
_Static_assert(ROI_CENTRO_Y - ROI_ALTURA / 2 >= 0 && ROI_CENTRO_Y + (ROI_ALTURA + 1) / 2 <= 16, "ROI sai da matriz");

/* Registradores do VL53L1X (os mesmos de VL53L1X_SetROI/SetROICenter da ULD completa da ST). */
#define REG_ROI_CENTRO 0x007F
#define REG_ROI_TAMANHO 0x0080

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

/* Número do SPAD na posição (x = coluna, y = linha) da matriz 16x16; centro padrão (8, 8) = 199. */
static uint8_t spad(int x, int y)
{
    return y > 7 ? 128 + (x << 3) + (15 - y) : ((15 - x) << 3) + y;
}

static esp_err_t roi_config(void)
{
    uint16_t addr8 = BOARD_VL53L1X_ADDR << 1; /* a API da ST usa o endereço de 8 bits */
    uint8_t st = VL53L1X_ULP_WrByte(addr8, REG_ROI_TAMANHO, ((ROI_ALTURA - 1) << 4) | (ROI_LARGURA - 1));
    st |= VL53L1X_ULP_WrByte(addr8, REG_ROI_CENTRO, spad(8, ROI_CENTRO_Y));
    return st == 0 ? ESP_OK : ESP_FAIL;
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
    ESP_RETURN_ON_ERROR(roi_config(), TAG, "Falha ao configurar a ROI do canal %u", canal_mux);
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
