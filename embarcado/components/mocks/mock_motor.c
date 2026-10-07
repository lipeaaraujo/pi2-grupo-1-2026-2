#include "mock_motor.h"
#include "logging.h"

static const char *TAG = "mock_motor";

static bool speed_in_range(int speed)
{
    return speed >= -MOTOR_SPEED_MAX && speed <= MOTOR_SPEED_MAX;
}

static esp_err_t mock_motor_set_speed(void *ctx, int left, int right)
{
    mock_motor_t *mock = ctx;

    mock->set_speed_calls++;
    if (!speed_in_range(left) || !speed_in_range(right)) {
        return ESP_ERR_INVALID_ARG;
    }
    if (mock->error != ESP_OK) {
        return mock->error;
    }

    mock->left = left;
    mock->right = right;
    mock->stopped = (left == 0 && right == 0);
    ESP_LOGD(TAG, "set_speed(esq=%d, dir=%d)", left, right);
    return ESP_OK;
}

static esp_err_t mock_motor_stop(void *ctx)
{
    mock_motor_t *mock = ctx;

    mock->stop_calls++;
    if (mock->error != ESP_OK) {
        return mock->error;
    }

    mock->left = 0;
    mock->right = 0;
    mock->stopped = true;
    ESP_LOGD(TAG, "stop()");
    return ESP_OK;
}

motor_t mock_motor_create(mock_motor_t *mock)
{
    *mock = (mock_motor_t){ .stopped = true, .error = ESP_OK };

    return (motor_t){
        .set_speed = mock_motor_set_speed,
        .stop = mock_motor_stop,
        .ctx = mock,
    };
}
