#include "mock_boundary_sensor.h"

static esp_err_t mock_boundary_sensor_is_on_boundary(void *ctx, bool *on_boundary)
{
    mock_boundary_sensor_t *mock = ctx;

    mock->read_calls++;
    if (mock->error != ESP_OK) {
        return mock->error;
    }

    *on_boundary = mock->on_boundary;
    return ESP_OK;
}

boundary_sensor_t mock_boundary_sensor_create(mock_boundary_sensor_t *mock)
{
    *mock = (mock_boundary_sensor_t){ .on_boundary = false, .error = ESP_OK };

    return (boundary_sensor_t){
        .is_on_boundary = mock_boundary_sensor_is_on_boundary,
        .ctx = mock,
    };
}
