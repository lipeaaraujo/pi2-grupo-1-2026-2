#include "speed_ramp.h"
#include "unity.h"

#define MS(pct) ((uint32_t)(pct) * SPEED_RAMP_MS_PER_PCT)

static void assert_cmd(int left, int right, strategy_cmd_t cmd)
{
    TEST_ASSERT_EQUAL_INT(left, cmd.left);
    TEST_ASSERT_EQUAL_INT(right, cmd.right);
}

static void test_accelerates_limited_by_elapsed_time(void)
{
    speed_ramp_t r;
    speed_ramp_reset(&r, 0, 0, 1000);
    assert_cmd(10, -10, speed_ramp_step(&r, (strategy_cmd_t){ 100, -100 }, 1000 + MS(10)));
    assert_cmd(30, -30, speed_ramp_step(&r, (strategy_cmd_t){ 100, -100 }, 1000 + MS(30)));
}

static void test_reaches_target_without_overshoot(void)
{
    speed_ramp_t r;
    speed_ramp_reset(&r, 0, 0, 0);
    assert_cmd(50, 20, speed_ramp_step(&r, (strategy_cmd_t){ 50, 20 }, MS(100)));
    assert_cmd(50, 20, speed_ramp_step(&r, (strategy_cmd_t){ 50, 20 }, MS(200)));
}

static void test_reversal_goes_through_zero(void)
{
    speed_ramp_t r;
    speed_ramp_reset(&r, 100, 100, 0);
    assert_cmd(0, 0, speed_ramp_step(&r, (strategy_cmd_t){ -100, -100 }, MS(100)));
    assert_cmd(-100, -100, speed_ramp_step(&r, (strategy_cmd_t){ -100, -100 }, MS(200)));
}

static void test_no_time_elapsed_keeps_speed(void)
{
    speed_ramp_t r;
    speed_ramp_reset(&r, 40, 40, 500);
    assert_cmd(40, 40, speed_ramp_step(&r, (strategy_cmd_t){ 100, 0 }, 500));
}

/* Depois de uma parada (reset), a pausa não vira um salto de velocidade. */
static void test_reset_discards_paused_time(void)
{
    speed_ramp_t r;
    speed_ramp_reset(&r, 0, 0, 0);
    speed_ramp_reset(&r, 0, 0, 10000);
    assert_cmd(5, 5, speed_ramp_step(&r, (strategy_cmd_t){ 100, 100 }, 10000 + MS(5)));
}

void run_speed_ramp_tests(void)
{
    RUN_TEST(test_accelerates_limited_by_elapsed_time);
    RUN_TEST(test_reaches_target_without_overshoot);
    RUN_TEST(test_reversal_goes_through_zero);
    RUN_TEST(test_no_time_elapsed_keeps_speed);
    RUN_TEST(test_reset_discards_paused_time);
}
