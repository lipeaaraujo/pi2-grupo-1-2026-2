#include "distance_sensor.h"
#include "motor.h"
#include "strategy.h"
#include "unity.h"

/* Parâmetros iniciais de strategy.c: atualizar ao recalibrar na arena. */
#define SEARCH_SPEED 40
#define POLY_SPEED 50
#define DISTANCE_DETECT_MM 1800

static events_boundary_data_t boundary;
static events_distance_data_t distance;

static strategy_input_t make_input(uint32_t now_ms)
{
    boundary = (events_boundary_data_t){ .timestamp_ms = now_ms };
    distance = (events_distance_data_t){ .timestamp_ms = now_ms };
    for (int i = 0; i < EVENTS_BOUNDARY_SENSOR_COUNT; i++) {
        boundary.valid[i] = true;
    }
    for (int i = 0; i < EVENTS_DISTANCE_SENSOR_COUNT; i++) {
        distance.valid[i] = true;
        distance.distance_mm[i] = DISTANCE_SENSOR_NO_TARGET;
    }
    return (strategy_input_t){ &boundary, &distance, now_ms };
}

static void assert_command(strategy_t *s, strategy_input_t *in, int left, int right)
{
    strategy_cmd_t cmd = strategy_step(s, in);
    TEST_ASSERT_EQUAL_INT(ST_BUSCA, s->state);
    TEST_ASSERT_EQUAL_INT(left, cmd.left);
    TEST_ASSERT_EQUAL_INT(right, cmd.right);
    TEST_ASSERT_TRUE(motor_speed_in_range(cmd.left));
    TEST_ASSERT_TRUE(motor_speed_in_range(cmd.right));
}

static void assert_no_target(strategy_t *s, uint32_t now_ms, int left, int right)
{
    strategy_input_t in = make_input(now_ms);
    assert_command(s, &in, left, right);
}

static void test_search_scans_without_target(void)
{
    strategy_t s;
    strategy_init(&s);
    assert_no_target(&s, 1000, SEARCH_SPEED, -SEARCH_SPEED);
}

static void test_search_turns_toward_left_target(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    distance.distance_mm[DIST_LEFT] = 300;
    assert_command(&s, &in, -SEARCH_SPEED, SEARCH_SPEED);
}

static void test_search_turns_toward_right_target(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    distance.distance_mm[DIST_RIGHT] = 300;
    assert_command(&s, &in, SEARCH_SPEED, -SEARCH_SPEED);
}

static void test_search_chooses_nearest_side(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    distance.distance_mm[DIST_LEFT] = 200;
    distance.distance_mm[DIST_RIGHT] = 400;
    assert_command(&s, &in, -SEARCH_SPEED, SEARCH_SPEED);
    distance.distance_mm[DIST_LEFT] = 500;
    assert_command(&s, &in, SEARCH_SPEED, -SEARCH_SPEED);
}

static void test_search_ties_turn_right(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    distance.distance_mm[DIST_LEFT] = distance.distance_mm[DIST_RIGHT] = 300;
    assert_command(&s, &in, SEARCH_SPEED, -SEARCH_SPEED);
}

static void test_search_ignores_invalid_side(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    distance.distance_mm[DIST_LEFT] = 100;
    distance.valid[DIST_LEFT] = false;
    distance.distance_mm[DIST_RIGHT] = 300;
    assert_command(&s, &in, SEARCH_SPEED, -SEARCH_SPEED);
    distance.valid[DIST_LEFT] = true;
    distance.valid[DIST_RIGHT] = false;
    assert_command(&s, &in, -SEARCH_SPEED, SEARCH_SPEED);
}

static void test_search_ignores_missing_distance(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    in.distance = NULL;
    assert_command(&s, &in, SEARCH_SPEED, -SEARCH_SPEED);
    in.now_ms = 3000;
    assert_command(&s, &in, POLY_SPEED, POLY_SPEED);
}

static void test_search_expires_readings_after_200_ms(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    distance.distance_mm[DIST_LEFT] = 300;
    in.now_ms = 1200;
    assert_command(&s, &in, -SEARCH_SPEED, SEARCH_SPEED);
    /* Expirada: a varredura segue para o lado do alvo, mas o tempo dela para de reiniciar (conta desde 1200). */
    in.now_ms = 1201;
    assert_command(&s, &in, -SEARCH_SPEED, SEARCH_SPEED);
    in.now_ms = 3200;
    assert_command(&s, &in, POLY_SPEED, POLY_SPEED);
}

static void test_search_lateral_range_boundary(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    distance.distance_mm[DIST_LEFT] = DISTANCE_DETECT_MM;
    assert_command(&s, &in, SEARCH_SPEED, -SEARCH_SPEED);
    distance.distance_mm[DIST_LEFT] = DISTANCE_DETECT_MM - 1;
    assert_command(&s, &in, -SEARCH_SPEED, SEARCH_SPEED);
}

/* Entre o cone do sensor lateral e o do frontal há uma faixa cega: ao perder o alvo, a varredura
 * continua para o lado dele em vez de voltar a girar à direita (o robô oscilava sem apontar para o alvo). */
static void test_search_keeps_turning_toward_lost_left_target(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    distance.distance_mm[DIST_LEFT] = 400;
    assert_command(&s, &in, -SEARCH_SPEED, SEARCH_SPEED);
    assert_no_target(&s, 1040, -SEARCH_SPEED, SEARCH_SPEED);
    assert_no_target(&s, 2999, -SEARCH_SPEED, SEARCH_SPEED);
}

static void test_search_keeps_turning_toward_lost_right_target(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    distance.distance_mm[DIST_LEFT] = 400;
    assert_command(&s, &in, -SEARCH_SPEED, SEARCH_SPEED);
    in = make_input(1040);
    distance.distance_mm[DIST_RIGHT] = 400;
    assert_command(&s, &in, SEARCH_SPEED, -SEARCH_SPEED);
    assert_no_target(&s, 1080, SEARCH_SPEED, -SEARCH_SPEED);
}

static void test_search_scan_direction_resets_after_other_behavior(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    distance.distance_mm[DIST_LEFT] = 400;
    assert_command(&s, &in, -SEARCH_SPEED, SEARCH_SPEED);
    s.state = ST_FUGA;
    assert_no_target(&s, 5000, SEARCH_SPEED, -SEARCH_SPEED);
}

static void test_search_polygon_phase_boundaries(void)
{
    strategy_t s;
    strategy_init(&s);
    assert_no_target(&s, 1000, SEARCH_SPEED, -SEARCH_SPEED);
    assert_no_target(&s, 2999, SEARCH_SPEED, -SEARCH_SPEED);
    assert_no_target(&s, 3000, POLY_SPEED, POLY_SPEED);
    assert_no_target(&s, 3799, POLY_SPEED, POLY_SPEED);
    assert_no_target(&s, 3800, POLY_SPEED, -POLY_SPEED);
    assert_no_target(&s, 4049, POLY_SPEED, -POLY_SPEED);
    assert_no_target(&s, 4050, POLY_SPEED, POLY_SPEED);
}

static void test_search_repeated_timestamp_keeps_phase(void)
{
    strategy_t s;
    strategy_init(&s);
    assert_no_target(&s, 1000, SEARCH_SPEED, -SEARCH_SPEED);
    assert_no_target(&s, 3000, POLY_SPEED, POLY_SPEED);
    assert_no_target(&s, 3000, POLY_SPEED, POLY_SPEED);
    assert_no_target(&s, 3800, POLY_SPEED, -POLY_SPEED);
    assert_no_target(&s, 3800, POLY_SPEED, -POLY_SPEED);
}

static void test_search_late_step_starts_full_phase(void)
{
    strategy_t s;
    strategy_init(&s);
    assert_no_target(&s, 1000, SEARCH_SPEED, -SEARCH_SPEED);
    assert_no_target(&s, 10000, POLY_SPEED, POLY_SPEED);
    assert_no_target(&s, 10799, POLY_SPEED, POLY_SPEED);
    assert_no_target(&s, 10800, POLY_SPEED, -POLY_SPEED);
    assert_no_target(&s, 20000, POLY_SPEED, POLY_SPEED);
    assert_no_target(&s, 20799, POLY_SPEED, POLY_SPEED);
}

static void test_search_side_target_interrupts_polygon(void)
{
    /* Detectar o alvo deve interromper tanto o avanço quanto o giro. */
    for (int turn_phase = 0; turn_phase < 2; turn_phase++) {
        strategy_t s;
        strategy_init(&s);
        assert_no_target(&s, 1000, SEARCH_SPEED, -SEARCH_SPEED);
        assert_no_target(&s, 3000, POLY_SPEED, POLY_SPEED);
        if (turn_phase) {
            assert_no_target(&s, 3800, POLY_SPEED, -POLY_SPEED);
        }
        uint32_t seen_ms = turn_phase ? 3900 : 3500;
        strategy_input_t in = make_input(seen_ms);
        distance.distance_mm[DIST_LEFT] = 300;
        assert_command(&s, &in, -SEARCH_SPEED, SEARCH_SPEED);
        assert_no_target(&s, seen_ms + 1999, -SEARCH_SPEED, SEARCH_SPEED);
        assert_no_target(&s, seen_ms + 2000, POLY_SPEED, POLY_SPEED);
    }
}

static void test_search_keeps_tracking_while_target_is_visible(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    distance.distance_mm[DIST_LEFT] = 300;
    assert_command(&s, &in, -SEARCH_SPEED, SEARCH_SPEED);
    in = make_input(10000);
    distance.distance_mm[DIST_LEFT] = 300;
    assert_command(&s, &in, -SEARCH_SPEED, SEARCH_SPEED);
    assert_no_target(&s, 11999, -SEARCH_SPEED, SEARCH_SPEED);
    assert_no_target(&s, 12000, POLY_SPEED, POLY_SPEED);
}

static void test_search_restarts_after_other_behavior(void)
{
    /* Simula a devolução do controle: os demais comportamentos são TODOs
     * nesta branch. A integração com eles exige seus respectivos códigos. */
    const strategy_state_t previous[] = { ST_FUGA, ST_ATAQUE, ST_REPOSICIONA, ST_PARADO };
    for (unsigned i = 0; i < sizeof(previous) / sizeof(previous[0]); i++) {
        strategy_t s;
        strategy_init(&s);
        assert_no_target(&s, 1000, SEARCH_SPEED, -SEARCH_SPEED);
        assert_no_target(&s, 3000, POLY_SPEED, POLY_SPEED);
        s.state = previous[i];
        assert_no_target(&s, 10000, SEARCH_SPEED, -SEARCH_SPEED);
        assert_no_target(&s, 11999, SEARCH_SPEED, -SEARCH_SPEED);
        assert_no_target(&s, 12000, POLY_SPEED, POLY_SPEED);
    }
}

static void test_search_scan_survives_clock_wrap(void)
{
    strategy_t s;
    strategy_init(&s);
    uint32_t start = UINT32_MAX - 1000;
    assert_no_target(&s, start, SEARCH_SPEED, -SEARCH_SPEED);
    assert_no_target(&s, start + 1999u, SEARCH_SPEED, -SEARCH_SPEED);
    assert_no_target(&s, start + 2000u, POLY_SPEED, POLY_SPEED);
    assert_no_target(&s, start + 2800u, POLY_SPEED, -POLY_SPEED);
}

static void test_search_polygon_survives_clock_wrap(void)
{
    for (int wrap_on_turn = 0; wrap_on_turn < 2; wrap_on_turn++) {
        strategy_t s;
        strategy_init(&s);
        uint32_t start = UINT32_MAX - (wrap_on_turn ? 2900u : 2100u);
        assert_no_target(&s, start, SEARCH_SPEED, -SEARCH_SPEED);
        assert_no_target(&s, start + 2000u, POLY_SPEED, POLY_SPEED);
        assert_no_target(&s, start + 2001u, POLY_SPEED, POLY_SPEED);
        assert_no_target(&s, start + 2799u, POLY_SPEED, POLY_SPEED);
        assert_no_target(&s, start + 2800u, POLY_SPEED, -POLY_SPEED);
        assert_no_target(&s, start + 2801u, POLY_SPEED, -POLY_SPEED);
        assert_no_target(&s, start + 3049u, POLY_SPEED, -POLY_SPEED);
        assert_no_target(&s, start + 3050u, POLY_SPEED, POLY_SPEED);
    }
}

void run_search_tests(void)
{
    RUN_TEST(test_search_scans_without_target);
    RUN_TEST(test_search_turns_toward_left_target);
    RUN_TEST(test_search_turns_toward_right_target);
    RUN_TEST(test_search_chooses_nearest_side);
    RUN_TEST(test_search_ties_turn_right);
    RUN_TEST(test_search_ignores_invalid_side);
    RUN_TEST(test_search_ignores_missing_distance);
    RUN_TEST(test_search_expires_readings_after_200_ms);
    RUN_TEST(test_search_lateral_range_boundary);
    RUN_TEST(test_search_keeps_turning_toward_lost_left_target);
    RUN_TEST(test_search_keeps_turning_toward_lost_right_target);
    RUN_TEST(test_search_scan_direction_resets_after_other_behavior);
    RUN_TEST(test_search_polygon_phase_boundaries);
    RUN_TEST(test_search_repeated_timestamp_keeps_phase);
    RUN_TEST(test_search_late_step_starts_full_phase);
    RUN_TEST(test_search_side_target_interrupts_polygon);
    RUN_TEST(test_search_keeps_tracking_while_target_is_visible);
    RUN_TEST(test_search_restarts_after_other_behavior);
    RUN_TEST(test_search_scan_survives_clock_wrap);
    RUN_TEST(test_search_polygon_survives_clock_wrap);
}
