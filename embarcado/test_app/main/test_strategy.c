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

static void test_left_target_turns_left(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    s_distance.distance_mm[0] = 300;

    strategy_cmd_t cmd = strategy_step(&s, &in);

    TEST_ASSERT_EQUAL_INT(-50, cmd.left);
    TEST_ASSERT_EQUAL_INT(50, cmd.right);
    TEST_ASSERT_EQUAL_INT(ST_REPOSICIONA, s.state);
}

static void test_right_target_turns_right(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    s_distance.distance_mm[2] = 300;

    strategy_cmd_t cmd = strategy_step(&s, &in);

    TEST_ASSERT_EQUAL_INT(50, cmd.left);
    TEST_ASSERT_EQUAL_INT(-50, cmd.right);
    TEST_ASSERT_EQUAL_INT(ST_REPOSICIONA, s.state);
}

static void test_two_targets_turns_to_nearest(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    s_distance.distance_mm[0] = 200;
    s_distance.distance_mm[2] = 400;

    strategy_cmd_t cmd = strategy_step(&s, &in);

    TEST_ASSERT_EQUAL_INT(-50, cmd.left);
    TEST_ASSERT_EQUAL_INT(50, cmd.right);
    TEST_ASSERT_EQUAL_INT(ST_REPOSICIONA, s.state);
}

static void test_two_targets_turns_right_when_right_is_nearer(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    s_distance.distance_mm[0] = 400;
    s_distance.distance_mm[2] = 200;

    strategy_cmd_t cmd = strategy_step(&s, &in);

    TEST_ASSERT_EQUAL_INT(50, cmd.left);
    TEST_ASSERT_EQUAL_INT(-50, cmd.right);
    TEST_ASSERT_EQUAL_INT(ST_REPOSICIONA, s.state);
}

static void test_equal_side_distances_turn_right(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    s_distance.distance_mm[0] = 300;
    s_distance.distance_mm[2] = 300;

    strategy_cmd_t cmd = strategy_step(&s, &in);

    TEST_ASSERT_EQUAL_INT(50, cmd.left);
    TEST_ASSERT_EQUAL_INT(-50, cmd.right);
    TEST_ASSERT_EQUAL_INT(ST_REPOSICIONA, s.state);
}

static void test_target_just_inside_range_triggers(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    s_distance.distance_mm[0] = 499;

    strategy_cmd_t cmd = strategy_step(&s, &in);

    TEST_ASSERT_EQUAL_INT(-50, cmd.left);
    TEST_ASSERT_EQUAL_INT(50, cmd.right);
    TEST_ASSERT_EQUAL_INT(ST_REPOSICIONA, s.state);
}

static void test_targets_at_or_beyond_range_do_not_trigger(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    s_distance.distance_mm[0] = 500;
    s_distance.distance_mm[2] = 600;

    strategy_cmd_t cmd = strategy_step(&s, &in);

    TEST_ASSERT_EQUAL_INT(0, cmd.left);
    TEST_ASSERT_EQUAL_INT(0, cmd.right);
    TEST_ASSERT_EQUAL_INT(ST_PARADO, s.state);
}

static void test_invalid_or_old_side_reading_is_ignored(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    s_distance.distance_mm[0] = 300;
    s_distance.valid[0] = false;

    strategy_cmd_t cmd = strategy_step(&s, &in);
    TEST_ASSERT_EQUAL_INT(0, cmd.left);
    TEST_ASSERT_EQUAL_INT(0, cmd.right);
    TEST_ASSERT_EQUAL_INT(ST_PARADO, s.state);

    s_distance.valid[0] = true;
    in.now_ms = 1201; /* limite de idade: 200 ms */
    cmd = strategy_step(&s, &in);
    TEST_ASSERT_EQUAL_INT(0, cmd.left);
    TEST_ASSERT_EQUAL_INT(0, cmd.right);
    TEST_ASSERT_EQUAL_INT(ST_PARADO, s.state);
}

static void test_valid_side_wins_when_other_side_is_invalid(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    s_distance.distance_mm[0] = 200;
    s_distance.valid[0] = false;
    s_distance.distance_mm[2] = 300;

    strategy_cmd_t cmd = strategy_step(&s, &in);

    TEST_ASSERT_EQUAL_INT(50, cmd.left);
    TEST_ASSERT_EQUAL_INT(-50, cmd.right);
    TEST_ASSERT_EQUAL_INT(ST_REPOSICIONA, s.state);
}

static void test_reading_at_max_age_is_accepted(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    s_distance.distance_mm[2] = 300;
    in.now_ms = 1200;

    strategy_cmd_t cmd = strategy_step(&s, &in);

    TEST_ASSERT_EQUAL_INT(50, cmd.left);
    TEST_ASSERT_EQUAL_INT(-50, cmd.right);
    TEST_ASSERT_EQUAL_INT(ST_REPOSICIONA, s.state);
}

static void test_repositioning_stops_when_target_disappears(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    s_distance.distance_mm[0] = 300;

    strategy_cmd_t cmd = strategy_step(&s, &in);
    TEST_ASSERT_EQUAL_INT(ST_REPOSICIONA, s.state);
    TEST_ASSERT_EQUAL_INT(-50, cmd.left);

    s_distance.distance_mm[0] = DISTANCE_SENSOR_NO_TARGET;
    cmd = strategy_step(&s, &in);

    TEST_ASSERT_EQUAL_INT(0, cmd.left);
    TEST_ASSERT_EQUAL_INT(0, cmd.right);
    TEST_ASSERT_EQUAL_INT(ST_PARADO, s.state);
}

static void test_absent_distance_data_does_not_reposition(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    in.distance = NULL;

    strategy_cmd_t cmd = strategy_step(&s, &in);

    TEST_ASSERT_EQUAL_INT(0, cmd.left);
    TEST_ASSERT_EQUAL_INT(0, cmd.right);
    TEST_ASSERT_EQUAL_INT(ST_PARADO, s.state);
}

void run_strategy_tests(void)
{
    RUN_TEST(test_skeleton_stays_stopped);
    RUN_TEST(test_left_target_turns_left);
    RUN_TEST(test_right_target_turns_right);
    RUN_TEST(test_two_targets_turns_to_nearest);
    RUN_TEST(test_two_targets_turns_right_when_right_is_nearer);
    RUN_TEST(test_equal_side_distances_turn_right);
    RUN_TEST(test_target_just_inside_range_triggers);
    RUN_TEST(test_targets_at_or_beyond_range_do_not_trigger);
    RUN_TEST(test_invalid_or_old_side_reading_is_ignored);
    RUN_TEST(test_valid_side_wins_when_other_side_is_invalid);
    RUN_TEST(test_reading_at_max_age_is_accepted);
    RUN_TEST(test_repositioning_stops_when_target_disappears);
    RUN_TEST(test_absent_distance_data_does_not_reposition);
}
