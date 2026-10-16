#include "unity.h"
#include "motor.h"
#include "mock_motor.h"
#include "bts7960.h"

/* Testes da matriz de interfaces M01..M06 para motor_t */

static void test_mock_motor_init_state(void)
{
    mock_motor_t mock = { 0 };
    motor_t motor = mock_motor_create(&mock);

    TEST_ASSERT_NOT_NULL(motor.set_speed);
    TEST_ASSERT_NOT_NULL(motor.stop);
    TEST_ASSERT_EQUAL_INT(0, mock.left);
    TEST_ASSERT_EQUAL_INT(0, mock.right);
    TEST_ASSERT_TRUE(mock.stopped);
    TEST_ASSERT_EQUAL_UINT32(0, mock.set_speed_calls);
    TEST_ASSERT_EQUAL_UINT32(0, mock.stop_calls);
}

static void test_mock_motor_valid_commands(void)
{
    mock_motor_t mock = { 0 };
    motor_t motor = mock_motor_create(&mock);

    TEST_ASSERT_EQUAL(ESP_OK, motor_set_speed(&motor, -100, 100));
    TEST_ASSERT_EQUAL_INT(-100, mock.left);
    TEST_ASSERT_EQUAL_INT(100, mock.right);
    TEST_ASSERT_FALSE(mock.stopped);
    TEST_ASSERT_EQUAL_UINT32(1, mock.set_speed_calls);

    TEST_ASSERT_EQUAL(ESP_OK, motor_set_speed(&motor, 100, -100));
    TEST_ASSERT_EQUAL_INT(100, mock.left);
    TEST_ASSERT_EQUAL_INT(-100, mock.right);
    TEST_ASSERT_FALSE(mock.stopped);
    TEST_ASSERT_EQUAL_UINT32(2, mock.set_speed_calls);
}

static void test_mock_motor_single_side_stop(void)
{
    mock_motor_t mock = { 0 };
    motor_t motor = mock_motor_create(&mock);

    TEST_ASSERT_EQUAL(ESP_OK, motor_set_speed(&motor, 0, 60));
    TEST_ASSERT_FALSE(mock.stopped);

    TEST_ASSERT_EQUAL(ESP_OK, motor_set_speed(&motor, -60, 0));
    TEST_ASSERT_FALSE(mock.stopped);

    /* Ambos em zero comanda parada */
    TEST_ASSERT_EQUAL(ESP_OK, motor_set_speed(&motor, 0, 0));
    TEST_ASSERT_TRUE(mock.stopped);
    TEST_ASSERT_EQUAL_INT(0, mock.left);
    TEST_ASSERT_EQUAL_INT(0, mock.right);
}

static void test_mock_motor_invalid_arguments_rejected(void)
{
    mock_motor_t mock = { 0 };
    motor_t motor = mock_motor_create(&mock);

    TEST_ASSERT_EQUAL(ESP_OK, motor_set_speed(&motor, 30, 30));

    /* Fora da faixa [-100, 100] deve devolver ESP_ERR_INVALID_ARG e preservar estado anterior */
    TEST_ASSERT_EQUAL(ESP_ERR_INVALID_ARG, motor_set_speed(&motor, 101, 30));
    TEST_ASSERT_EQUAL_INT(30, mock.left);
    TEST_ASSERT_EQUAL_INT(30, mock.right);

    TEST_ASSERT_EQUAL(ESP_ERR_INVALID_ARG, motor_set_speed(&motor, -101, 30));
    TEST_ASSERT_EQUAL_INT(30, mock.left);

    TEST_ASSERT_EQUAL(ESP_ERR_INVALID_ARG, motor_set_speed(&motor, 30, 101));
    TEST_ASSERT_EQUAL_INT(30, mock.right);

    TEST_ASSERT_EQUAL(ESP_ERR_INVALID_ARG, motor_set_speed(&motor, 30, -101));
    TEST_ASSERT_EQUAL_INT(30, mock.right);
}

static void test_mock_motor_invalid_arg_precedence_over_operational_error(void)
{
    mock_motor_t mock = { 0 };
    motor_t motor = mock_motor_create(&mock);

    TEST_ASSERT_EQUAL(ESP_OK, motor_set_speed(&motor, 40, 40));

    /* Injeta erro persistente */
    mock.error = ESP_FAIL;

    /* Argumento inválido deve ter precedência sobre falha do driver */
    TEST_ASSERT_EQUAL(ESP_ERR_INVALID_ARG, motor_set_speed(&motor, 105, 40));
    TEST_ASSERT_EQUAL_INT(40, mock.left);
    TEST_ASSERT_EQUAL_INT(40, mock.right);
}

/* Testes específicos do driver BTS7960 */

static void test_bts7960_init_null_checks(void)
{
    bts7960_t dev = { 0 };
    bts7960_config_t cfg = { 0 };

    TEST_ASSERT_EQUAL(ESP_ERR_INVALID_ARG, bts7960_init(NULL, &cfg));
    TEST_ASSERT_EQUAL(ESP_ERR_INVALID_ARG, bts7960_init(&dev, NULL));
}

static void test_bts7960_motor_create_vtable(void)
{
    bts7960_t dev = { 0 };
    motor_t motor = bts7960_motor_create(&dev);

    TEST_ASSERT_NOT_NULL(motor.set_speed);
    TEST_ASSERT_NOT_NULL(motor.stop);
    TEST_ASSERT_EQUAL_PTR(&dev, motor.ctx);
}

static void test_bts7960_speed_limits_validation(void)
{
    bts7960_t dev = { 0 };
    motor_t motor = bts7960_motor_create(&dev);

    /* Validações antes de tocar nos periféricos */
    TEST_ASSERT_EQUAL(ESP_ERR_INVALID_ARG, motor_set_speed(&motor, 101, 0));
    TEST_ASSERT_EQUAL(ESP_ERR_INVALID_ARG, motor_set_speed(&motor, -101, 0));
    TEST_ASSERT_EQUAL(ESP_ERR_INVALID_ARG, motor_set_speed(&motor, 0, 101));
    TEST_ASSERT_EQUAL(ESP_ERR_INVALID_ARG, motor_set_speed(&motor, 0, -101));
    TEST_ASSERT_EQUAL(ESP_ERR_INVALID_ARG, motor_set_speed(&motor, 200, 200));
    TEST_ASSERT_EQUAL(ESP_ERR_INVALID_ARG, motor_set_speed(&motor, -200, -200));
}

void run_motor_tests(void)
{
    RUN_TEST(test_mock_motor_init_state);
    RUN_TEST(test_mock_motor_valid_commands);
    RUN_TEST(test_mock_motor_single_side_stop);
    RUN_TEST(test_mock_motor_invalid_arguments_rejected);
    RUN_TEST(test_mock_motor_invalid_arg_precedence_over_operational_error);
    RUN_TEST(test_bts7960_init_null_checks);
    RUN_TEST(test_bts7960_motor_create_vtable);
    RUN_TEST(test_bts7960_speed_limits_validation);
}
