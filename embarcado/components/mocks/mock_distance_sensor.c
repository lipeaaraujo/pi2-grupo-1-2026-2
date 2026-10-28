#include "mock_distance_sensor.h"

static esp_err_t mock_distance_sensor_read_mm(void *ctx, uint16_t *distance_mm)
{
    mock_distance_sensor_t *mock = ctx;

    mock->read_calls++;
    if (mock->error != ESP_OK) {
        return mock->error;
    }

    *distance_mm = mock->distance_mm;
    return ESP_OK;
}

distance_sensor_t mock_distance_sensor_create(mock_distance_sensor_t *mock)
{
    *mock = (mock_distance_sensor_t){
        .distance_mm = DISTANCE_SENSOR_NO_TARGET,
        .error = ESP_OK,
    };

    return (distance_sensor_t){
        .read_mm = mock_distance_sensor_read_mm,
        .ctx = mock,
    };
}
