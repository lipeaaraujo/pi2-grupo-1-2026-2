#include "distance_sensor.h"
#include "strategy.h"
#include "unity.h"

static events_boundary_data_t s_boundary;
static events_distance_data_t s_distance;

/* Entrada com todas as leituras válidas, sem borda e sem alvo. */
static strategy_input_t make_input(uint32_t now_ms)
{
    s_boundary = (events_boundary_data_t){ .timestamp_ms = now_ms };
    s_distance = (events_distance_data_t){ .timestamp_ms = now_ms };
    for (int i = 0; i < EVENTS_BOUNDARY_SENSOR_COUNT; i++) {
        s_boundary.valid[i] = true;
    }
    for (int i = 0; i < EVENTS_DISTANCE_SENSOR_COUNT; i++) {
        s_distance.valid[i] = true;
        s_distance.distance_mm[i] = DISTANCE_SENSOR_NO_TARGET;
    }
    return (strategy_input_t){ &s_boundary, &s_distance, now_ms };
}

static void test_skeleton_stays_stopped(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);

    strategy_cmd_t cmd = strategy_step(&s, &in);

    TEST_ASSERT_EQUAL_INT(0, cmd.left);
    TEST_ASSERT_EQUAL_INT(0, cmd.right);
    TEST_ASSERT_EQUAL_INT(ST_PARADO, s.state);
}

void run_strategy_tests(void)
{
    RUN_TEST(test_skeleton_stays_stopped);
}
