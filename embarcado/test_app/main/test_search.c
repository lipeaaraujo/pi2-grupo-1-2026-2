#include "distance_sensor.h"
#include "motor.h"
#include "strategy.h"
#include "unity.h"

/* Parâmetros iniciais de strategy.c: atualizar ao recalibrar na arena. */
#define DISTANCE_DETECT_MM 1800
#define ALVO_MEMORIA_MS    600
#define TRACK_SPEED        70
#define TRACK_FAR_SPEED    50
#define TRACK_NEAR_MM      500
#define SEARCH_SPEED       40
#define SEARCH_TIMEOUT_MS  1000
#define POLY_SPEED         60
#define POLY_FORWARD_MS    600

#define PERTO 300 /* lateral < TRACK_NEAR_MM */
#define LONGE 800 /* lateral >= TRACK_NEAR_MM */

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

/* Um passo com o alvo a mm do sensor lateral idx. */
static void assert_side(strategy_t *s, uint32_t now_ms, int idx, uint16_t mm, int left, int right)
{
    strategy_input_t in = make_input(now_ms);
    distance.distance_mm[idx] = mm;
    assert_command(s, &in, left, right);
}

static void test_search_scans_right_without_target(void)
{
    strategy_t s;
    strategy_init(&s);
    assert_no_target(&s, 1000, SEARCH_SPEED, -SEARCH_SPEED);
}

static void test_search_spins_toward_near_side_target(void)
{
    strategy_t s;
    strategy_init(&s);
    assert_side(&s, 1000, DIST_LEFT, PERTO, -TRACK_SPEED, TRACK_SPEED);
    assert_side(&s, 1010, DIST_RIGHT, PERTO, TRACK_SPEED, -TRACK_SPEED);
}

/* Alvo longe: curva só com a roda de fora, aproximando enquanto gira. */
static void test_search_arcs_toward_far_side_target(void)
{
    strategy_t s;
    strategy_init(&s);
    assert_side(&s, 1000, DIST_LEFT, LONGE, 0, TRACK_FAR_SPEED);
    assert_side(&s, 1010, DIST_RIGHT, LONGE, TRACK_FAR_SPEED, 0);
}

static void test_search_chooses_nearest_side(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    distance.distance_mm[DIST_LEFT] = 200;
    distance.distance_mm[DIST_RIGHT] = 400;
    assert_command(&s, &in, -TRACK_SPEED, TRACK_SPEED);
    distance.distance_mm[DIST_LEFT] = 450;
    assert_command(&s, &in, TRACK_SPEED, -TRACK_SPEED);
}

static void test_search_ties_turn_right(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    distance.distance_mm[DIST_LEFT] = distance.distance_mm[DIST_RIGHT] = PERTO;
    assert_command(&s, &in, TRACK_SPEED, -TRACK_SPEED);
}

static void test_search_ignores_invalid_side(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    distance.distance_mm[DIST_LEFT] = 100;
    distance.valid[DIST_LEFT] = false;
    distance.distance_mm[DIST_RIGHT] = PERTO;
    assert_command(&s, &in, TRACK_SPEED, -TRACK_SPEED);
    distance.valid[DIST_LEFT] = true;
    distance.valid[DIST_RIGHT] = false;
    distance.distance_mm[DIST_LEFT] = PERTO;
    assert_command(&s, &in, -TRACK_SPEED, TRACK_SPEED);
}

static void test_search_ignores_missing_distance(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    in.distance = NULL;
    assert_command(&s, &in, SEARCH_SPEED, -SEARCH_SPEED);
    in.now_ms = 1000 + SEARCH_TIMEOUT_MS;
    assert_command(&s, &in, POLY_SPEED, POLY_SPEED);
}

/* Leitura velha não conta como vista, mas a memória do último lado continua até ALVO_MEMORIA_MS. */
static void test_search_expires_readings_after_200_ms(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    distance.distance_mm[DIST_LEFT] = PERTO;
    in.now_ms = 1200;
    assert_command(&s, &in, -TRACK_SPEED, TRACK_SPEED);
    in.now_ms = 1201; /* velha: lembra do lado (vista por último em 1200) */
    assert_command(&s, &in, -TRACK_SPEED, TRACK_SPEED);
    in.now_ms = 1200 + ALVO_MEMORIA_MS; /* esqueceu: varre para o último lado visto */
    assert_command(&s, &in, -SEARCH_SPEED, SEARCH_SPEED);
}

static void test_search_lateral_range_boundary(void)
{
    strategy_t s;
    strategy_init(&s);
    assert_side(&s, 1000, DIST_LEFT, DISTANCE_DETECT_MM, SEARCH_SPEED, -SEARCH_SPEED);
    assert_side(&s, 1010, DIST_LEFT, DISTANCE_DETECT_MM - 1, 0, TRACK_FAR_SPEED);
}

static void test_search_track_near_boundary(void)
{
    strategy_t s;
    strategy_init(&s);
    assert_side(&s, 1000, DIST_RIGHT, TRACK_NEAR_MM, TRACK_FAR_SPEED, 0);
    assert_side(&s, 1010, DIST_RIGHT, TRACK_NEAR_MM - 1, TRACK_SPEED, -TRACK_SPEED);
}

/* Perdeu o alvo: continua girando para o lado dele por ALVO_MEMORIA_MS, depois varre para esse lado. */
static void test_search_remembers_last_side(void)
{
    strategy_t s;
    strategy_init(&s);
    assert_side(&s, 1000, DIST_LEFT, PERTO, -TRACK_SPEED, TRACK_SPEED);
    assert_no_target(&s, 1100, -TRACK_SPEED, TRACK_SPEED);
    assert_no_target(&s, 1000 + ALVO_MEMORIA_MS - 1, -TRACK_SPEED, TRACK_SPEED);
    assert_no_target(&s, 1000 + ALVO_MEMORIA_MS, -SEARCH_SPEED, SEARCH_SPEED);
}

/* Visto só pelo sensor da frente (sem lateral): o lado lembrado continua o último lateral. */
static void test_search_front_only_keeps_last_side(void)
{
    strategy_t s;
    strategy_init(&s);
    assert_side(&s, 1000, DIST_LEFT, PERTO, -TRACK_SPEED, TRACK_SPEED);
    strategy_input_t in = make_input(1100);
    distance.distance_mm[DIST_FRONT] = PERTO;
    strategy_step(&s, &in);
    TEST_ASSERT_EQUAL_INT(ST_ATAQUE, s.state);
    assert_no_target(&s, 1200, -TRACK_SPEED, TRACK_SPEED);
}

static void test_search_polygon_phase_boundaries(void)
{
    strategy_t s;
    strategy_init(&s);
    assert_no_target(&s, 1000, SEARCH_SPEED, -SEARCH_SPEED);
    assert_no_target(&s, 1999, SEARCH_SPEED, -SEARCH_SPEED);
    assert_no_target(&s, 2000, POLY_SPEED, POLY_SPEED);
    assert_no_target(&s, 2599, POLY_SPEED, POLY_SPEED);
    assert_no_target(&s, 2600, SEARCH_SPEED, -SEARCH_SPEED);
    assert_no_target(&s, 3599, SEARCH_SPEED, -SEARCH_SPEED);
    assert_no_target(&s, 3600, POLY_SPEED, POLY_SPEED);
}

static void test_search_repeated_timestamp_keeps_phase(void)
{
    strategy_t s;
    strategy_init(&s);
    assert_no_target(&s, 1000, SEARCH_SPEED, -SEARCH_SPEED);
    assert_no_target(&s, 2000, POLY_SPEED, POLY_SPEED);
    assert_no_target(&s, 2000, POLY_SPEED, POLY_SPEED);
    assert_no_target(&s, 2600, SEARCH_SPEED, -SEARCH_SPEED);
    assert_no_target(&s, 2600, SEARCH_SPEED, -SEARCH_SPEED);
}

static void test_search_late_step_starts_full_phase(void)
{
    strategy_t s;
    strategy_init(&s);
    assert_no_target(&s, 1000, SEARCH_SPEED, -SEARCH_SPEED);
    assert_no_target(&s, 10000, POLY_SPEED, POLY_SPEED);
    assert_no_target(&s, 10599, POLY_SPEED, POLY_SPEED);
    assert_no_target(&s, 10600, SEARCH_SPEED, -SEARCH_SPEED);
    assert_no_target(&s, 20000, POLY_SPEED, POLY_SPEED);
    assert_no_target(&s, 20599, POLY_SPEED, POLY_SPEED);
}

static void test_search_side_target_interrupts_forward(void)
{
    strategy_t s;
    strategy_init(&s);
    assert_no_target(&s, 1000, SEARCH_SPEED, -SEARCH_SPEED);
    assert_no_target(&s, 2000, POLY_SPEED, POLY_SPEED);
    assert_side(&s, 2100, DIST_LEFT, PERTO, -TRACK_SPEED, TRACK_SPEED);
    /* varredura completa a partir do último passo lembrando o alvo */
    uint32_t last = 2100 + ALVO_MEMORIA_MS - 1;
    assert_no_target(&s, last, -TRACK_SPEED, TRACK_SPEED);
    assert_no_target(&s, last + 1, -SEARCH_SPEED, SEARCH_SPEED);
    assert_no_target(&s, last + SEARCH_TIMEOUT_MS - 1, -SEARCH_SPEED, SEARCH_SPEED);
    assert_no_target(&s, last + SEARCH_TIMEOUT_MS, POLY_SPEED, POLY_SPEED);
}

static void test_search_restarts_after_other_behavior(void)
{
    const strategy_state_t previous[] = { ST_FUGA, ST_ATAQUE, ST_REPOSICIONA, ST_PARADO };
    for (unsigned i = 0; i < sizeof(previous) / sizeof(previous[0]); i++) {
        strategy_t s;
        strategy_init(&s);
        assert_no_target(&s, 1000, SEARCH_SPEED, -SEARCH_SPEED);
        assert_no_target(&s, 2000, POLY_SPEED, POLY_SPEED);
        s.state = previous[i];
        assert_no_target(&s, 10000, SEARCH_SPEED, -SEARCH_SPEED);
        assert_no_target(&s, 10999, SEARCH_SPEED, -SEARCH_SPEED);
        assert_no_target(&s, 11000, POLY_SPEED, POLY_SPEED);
    }
}

static void test_search_polygon_survives_clock_wrap(void)
{
    for (int wrap_on_forward = 0; wrap_on_forward < 2; wrap_on_forward++) {
        strategy_t s;
        strategy_init(&s);
        uint32_t start = UINT32_MAX - (wrap_on_forward ? 1300u : 500u);
        assert_no_target(&s, start, SEARCH_SPEED, -SEARCH_SPEED);
        assert_no_target(&s, start + 999u, SEARCH_SPEED, -SEARCH_SPEED);
        assert_no_target(&s, start + 1000u, POLY_SPEED, POLY_SPEED);
        assert_no_target(&s, start + 1599u, POLY_SPEED, POLY_SPEED);
        assert_no_target(&s, start + 1600u, SEARCH_SPEED, -SEARCH_SPEED);
    }
}

static void test_search_memory_survives_clock_wrap(void)
{
    strategy_t s;
    strategy_init(&s);
    uint32_t seen = UINT32_MAX - 100u;
    assert_side(&s, seen, DIST_LEFT, PERTO, -TRACK_SPEED, TRACK_SPEED);
    assert_no_target(&s, seen + ALVO_MEMORIA_MS - 1, -TRACK_SPEED, TRACK_SPEED);
    assert_no_target(&s, seen + ALVO_MEMORIA_MS, -SEARCH_SPEED, SEARCH_SPEED);
}

void run_search_tests(void)
{
    RUN_TEST(test_search_scans_right_without_target);
    RUN_TEST(test_search_spins_toward_near_side_target);
    RUN_TEST(test_search_arcs_toward_far_side_target);
    RUN_TEST(test_search_chooses_nearest_side);
    RUN_TEST(test_search_ties_turn_right);
    RUN_TEST(test_search_ignores_invalid_side);
    RUN_TEST(test_search_ignores_missing_distance);
    RUN_TEST(test_search_expires_readings_after_200_ms);
    RUN_TEST(test_search_lateral_range_boundary);
    RUN_TEST(test_search_track_near_boundary);
    RUN_TEST(test_search_remembers_last_side);
    RUN_TEST(test_search_front_only_keeps_last_side);
    RUN_TEST(test_search_polygon_phase_boundaries);
    RUN_TEST(test_search_repeated_timestamp_keeps_phase);
    RUN_TEST(test_search_late_step_starts_full_phase);
    RUN_TEST(test_search_side_target_interrupts_forward);
    RUN_TEST(test_search_restarts_after_other_behavior);
    RUN_TEST(test_search_polygon_survives_clock_wrap);
    RUN_TEST(test_search_memory_survives_clock_wrap);
}
