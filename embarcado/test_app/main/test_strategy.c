#include "distance_sensor.h"
#include "motor.h"
#include "strategy.h"
#include "unity.h"

/* Cópias dos valores privados de strategy.c; atualizar junto se forem recalibrados. */
#define ATTACK_RANGE_MM 600
#define ATTACK_SPEED    70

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

static void test_init_starts_stopped(void)
{
    strategy_t s = { .state = ST_BUSCA };
    strategy_init(&s);
    TEST_ASSERT_EQUAL_INT(ST_PARADO, s.state);
}

/* ---------- FUGA ---------- */

/* Índices na ordem de board.h (mesma ordem do enum em strategy.c). */
enum { BORDA_FRENTE = 0, BORDA_TRAS = 1, BORDA_ESQUERDA = 2, BORDA_DIREITA = 3, SEM_BORDA = -1 };

#define T0      10000 /* longe de 0 para os testes de leitura velha */
#define PERTO   (FUGA_INIMIGO_PERTO_MM - 50)
#define LONGE   DISTANCE_SENSOR_NO_TARGET
#define VEL_MAX     100
#define GIRO    FUGA_GIRO_SPEED
#define AVANCO  FUGA_AVANCO_SPEED

/* Um passo com (no máximo) um sensor de borda vendo a linha e o inimigo a dist_mm do sensor frontal. */
static strategy_cmd_t step(strategy_t *s, uint32_t now_ms, int borda, uint16_t dist_mm)
{
    strategy_input_t in = make_input(now_ms);
    if (borda != SEM_BORDA) {
        s_boundary.on_boundary[borda] = true;
    }
    s_distance.distance_mm[DIST_FRONT] = dist_mm;
    return strategy_step(s, &in);
}

static void assert_fuga(int left, int right, strategy_cmd_t cmd, const strategy_t *s)
{
    TEST_ASSERT_EQUAL_INT(ST_FUGA, s->state);
    TEST_ASSERT_EQUAL_INT(left, cmd.left);
    TEST_ASSERT_EQUAL_INT(right, cmd.right);
}

/* Fuga leve: borda só no primeiro passo; manobra dura exatamente ms e depois solta. */
static void check_fuga_leve(int borda, int left, int right, uint32_t ms)
{
    strategy_t s;
    strategy_init(&s);

    assert_fuga(left, right, step(&s, T0, borda, LONGE), &s);
    assert_fuga(left, right, step(&s, T0 + ms - 1, SEM_BORDA, LONGE), &s);
    step(&s, T0 + ms, SEM_BORDA, LONGE);
    TEST_ASSERT_NOT_EQUAL(ST_FUGA, s.state);
}

static void test_fuga_leve_frente_gira_anti_horario(void)
{
    check_fuga_leve(BORDA_FRENTE, -GIRO, GIRO, FUGA_GIRO_135_MS);
}

static void test_fuga_leve_tras_avanca_reto(void)
{
    check_fuga_leve(BORDA_TRAS, AVANCO, AVANCO, FUGA_AVANCO_MS);
}

static void test_fuga_leve_esquerda_gira_horario(void)
{
    check_fuga_leve(BORDA_ESQUERDA, GIRO, -GIRO, FUGA_GIRO_90_MS);
}

static void test_fuga_leve_direita_gira_anti_horario(void)
{
    check_fuga_leve(BORDA_DIREITA, -GIRO, GIRO, FUGA_GIRO_90_MS);
}

static void test_fuga_leve_borda_durante_giro_nao_reinicia(void)
{
    strategy_t s;
    strategy_init(&s);

    step(&s, T0, BORDA_FRENTE, LONGE);
    assert_fuga(-GIRO, GIRO, step(&s, T0 + 100, BORDA_FRENTE, LONGE), &s);
    assert_fuga(-GIRO, GIRO, step(&s, T0 + FUGA_GIRO_135_MS - 1, BORDA_FRENTE, LONGE), &s);
    step(&s, T0 + FUGA_GIRO_135_MS, SEM_BORDA, LONGE); /* terminou em t0 + ms, não depois */
    TEST_ASSERT_NOT_EQUAL(ST_FUGA, s.state);
}

static void test_fuga_leve_ainda_na_borda_inicia_nova_manobra(void)
{
    strategy_t s;
    strategy_init(&s);
    uint32_t t1 = T0 + FUGA_GIRO_135_MS;

    step(&s, T0, BORDA_FRENTE, LONGE);
    assert_fuga(-GIRO, GIRO, step(&s, t1, BORDA_FRENTE, LONGE), &s);
    assert_fuga(-GIRO, GIRO, step(&s, t1 + FUGA_GIRO_135_MS - 1, SEM_BORDA, LONGE), &s);
    step(&s, t1 + FUGA_GIRO_135_MS, SEM_BORDA, LONGE);
    TEST_ASSERT_NOT_EQUAL(ST_FUGA, s.state);
}

/* Fuga desesperada: borda só no primeiro passo; mantém FUGA_DESESPERADA_MS e solta, mesmo com o inimigo perto. */
static void check_fuga_desesperada(int borda, int left, int right)
{
    strategy_t s;
    strategy_init(&s);

    assert_fuga(left, right, step(&s, T0, borda, PERTO), &s);
    assert_fuga(left, right, step(&s, T0 + FUGA_DESESPERADA_MS - 1, SEM_BORDA, PERTO), &s);
    step(&s, T0 + FUGA_DESESPERADA_MS, SEM_BORDA, PERTO);
    TEST_ASSERT_NOT_EQUAL(ST_FUGA, s.state);
}

static void test_fuga_desesperada_frente_re_total(void)
{
    check_fuga_desesperada(BORDA_FRENTE, -VEL_MAX, -VEL_MAX);
}

static void test_fuga_desesperada_tras_frente_total(void)
{
    check_fuga_desesperada(BORDA_TRAS, VEL_MAX, VEL_MAX);
}

static void test_fuga_desesperada_esquerda(void)
{
    check_fuga_desesperada(BORDA_ESQUERDA, VEL_MAX, VEL_MAX / 2);
}

static void test_fuga_desesperada_direita(void)
{
    check_fuga_desesperada(BORDA_DIREITA, VEL_MAX / 2, VEL_MAX);
}

static void test_fuga_desesperada_inimigo_no_sensor_lateral(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(T0);
    s_boundary.on_boundary[BORDA_FRENTE] = true;
    s_distance.distance_mm[DIST_LEFT] = PERTO;

    assert_fuga(-VEL_MAX, -VEL_MAX, strategy_step(&s, &in), &s);
}

static void test_fuga_desesperada_interrompe_giro_da_leve(void)
{
    strategy_t s;
    strategy_init(&s);

    assert_fuga(-GIRO, GIRO, step(&s, T0, BORDA_FRENTE, LONGE), &s);
    assert_fuga(-VEL_MAX, -VEL_MAX, step(&s, T0 + 50, BORDA_FRENTE, PERTO), &s);
    assert_fuga(-VEL_MAX, -VEL_MAX, step(&s, T0 + 50 + FUGA_DESESPERADA_MS - 1, SEM_BORDA, LONGE), &s);
    step(&s, T0 + 50 + FUGA_DESESPERADA_MS, SEM_BORDA, LONGE);
    TEST_ASSERT_NOT_EQUAL(ST_FUGA, s.state);
}

static void test_fuga_distancia_no_limiar_e_leve(void)
{
    strategy_t s;
    strategy_init(&s);

    assert_fuga(-GIRO, GIRO, step(&s, T0, BORDA_FRENTE, FUGA_INIMIGO_PERTO_MM), &s);
}

static void test_fuga_distancia_invalida_e_leve(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(T0);
    s_boundary.on_boundary[BORDA_FRENTE] = true;
    s_distance.distance_mm[DIST_FRONT] = PERTO;
    s_distance.valid[DIST_FRONT] = false;

    assert_fuga(-GIRO, GIRO, strategy_step(&s, &in), &s);
}

static void test_fuga_distancia_velha_e_leve(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(T0);
    s_boundary.on_boundary[BORDA_FRENTE] = true;
    s_distance.distance_mm[DIST_FRONT] = PERTO;
    s_distance.timestamp_ms = T0 - 1000; /* bem acima de DISTANCE_MAX_AGE_MS */

    assert_fuga(-GIRO, GIRO, strategy_step(&s, &in), &s);
}

static void test_fuga_borda_invalida_ignorada(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(T0);
    s_boundary.on_boundary[BORDA_FRENTE] = true;
    s_boundary.valid[BORDA_FRENTE] = false;

    strategy_step(&s, &in);
    TEST_ASSERT_NOT_EQUAL(ST_FUGA, s.state);
}

static void test_fuga_duas_bordas_vence_frente(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(T0);
    s_boundary.on_boundary[BORDA_FRENTE] = true;
    s_boundary.on_boundary[BORDA_ESQUERDA] = true;

    assert_fuga(-GIRO, GIRO, strategy_step(&s, &in), &s);
    assert_fuga(-GIRO, GIRO, step(&s, T0 + FUGA_GIRO_135_MS - 1, SEM_BORDA, LONGE), &s);
}

static void test_fuga_sem_borda_nao_assume(void)
{
    strategy_t s;
    strategy_init(&s);

    step(&s, T0, SEM_BORDA, PERTO);
    TEST_ASSERT_NOT_EQUAL(ST_FUGA, s.state);
}

/* ---------- ATAQUE ---------- */

static void test_attack_pushes_when_opponent_is_close(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    s_distance.distance_mm[DIST_FRONT] = 100;

    strategy_cmd_t cmd = strategy_step(&s, &in);

    TEST_ASSERT_EQUAL_INT(MOTOR_SPEED_MAX, cmd.left);
    TEST_ASSERT_EQUAL_INT(MOTOR_SPEED_MAX, cmd.right);
    TEST_ASSERT_EQUAL_INT(ST_ATAQUE, s.state);
}

static void test_attack_advances_when_opponent_is_in_range(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    s_distance.distance_mm[DIST_FRONT] = 400;

    strategy_cmd_t cmd = strategy_step(&s, &in);

    TEST_ASSERT_EQUAL_INT(ATTACK_SPEED, cmd.left);
    TEST_ASSERT_EQUAL_INT(ATTACK_SPEED, cmd.right);
    TEST_ASSERT_EQUAL_INT(ST_ATAQUE, s.state);
}

static void test_attack_uses_front_left_sensor(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    s_distance.distance_mm[DIST_FRONT_LEFT] = 400;

    strategy_cmd_t cmd = strategy_step(&s, &in);

    TEST_ASSERT_EQUAL_INT(ATTACK_SPEED, cmd.left);
    TEST_ASSERT_EQUAL_INT(ATTACK_SPEED, cmd.right);
    TEST_ASSERT_EQUAL_INT(ST_ATAQUE, s.state);
}

static void test_attack_uses_front_right_sensor(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    s_distance.distance_mm[DIST_FRONT_RIGHT] = 400;

    strategy_cmd_t cmd = strategy_step(&s, &in);

    TEST_ASSERT_EQUAL_INT(ATTACK_SPEED, cmd.left);
    TEST_ASSERT_EQUAL_INT(ATTACK_SPEED, cmd.right);
    TEST_ASSERT_EQUAL_INT(ST_ATAQUE, s.state);
}

static void test_attack_nearest_front_sensor_wins(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    s_distance.distance_mm[DIST_FRONT] = 400;
    s_distance.distance_mm[DIST_FRONT_RIGHT] = 100; /* abaixo de PUSH_RANGE_MM */

    strategy_cmd_t cmd = strategy_step(&s, &in);

    TEST_ASSERT_EQUAL_INT(MOTOR_SPEED_MAX, cmd.left);
    TEST_ASSERT_EQUAL_INT(MOTOR_SPEED_MAX, cmd.right);
    TEST_ASSERT_EQUAL_INT(ST_ATAQUE, s.state);
}

/* Nos casos abaixo só se verifica que o ATAQUE não assumiu: outro comportamento
 * (ex.: BUSCA) pode assumir quando for implementado. */

static void test_attack_ignores_opponent_at_exact_range(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    s_distance.distance_mm[DIST_FRONT] = ATTACK_RANGE_MM;

    strategy_step(&s, &in);

    TEST_ASSERT_NOT_EQUAL_INT(ST_ATAQUE, s.state);
}

static void test_attack_ignores_no_target(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    s_distance.distance_mm[DIST_FRONT] = DISTANCE_SENSOR_NO_TARGET;

    strategy_step(&s, &in);

    TEST_ASSERT_NOT_EQUAL_INT(ST_ATAQUE, s.state);
}

static void test_attack_ignores_invalid_reading(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    s_distance.distance_mm[DIST_FRONT] = 100;
    s_distance.valid[DIST_FRONT] = false;

    strategy_step(&s, &in);

    TEST_ASSERT_NOT_EQUAL_INT(ST_ATAQUE, s.state);
}

static void test_attack_ignores_stale_reading(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    s_distance.distance_mm[DIST_FRONT] = 100;
    s_distance.timestamp_ms = 1000 - 201; /* 201 ms de idade: passa do limite de 200 ms */

    strategy_step(&s, &in);

    TEST_ASSERT_NOT_EQUAL_INT(ST_ATAQUE, s.state);
}

static void test_attack_ignores_missing_distance_data(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    in.distance = NULL;

    strategy_step(&s, &in);

    TEST_ASSERT_NOT_EQUAL_INT(ST_ATAQUE, s.state);
}

// TODO: borda dianteira + oponente na frente → FUGA vence (quando a FUGA estiver implementada).

/* ---------- REPOSICIONA ---------- */

/* Desativados junto com reposiciona() em strategy.c. */
#if 0
static void test_left_target_turns_left(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    s_distance.distance_mm[DIST_LEFT] = 300;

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
    s_distance.distance_mm[DIST_RIGHT] = 300;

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
    s_distance.distance_mm[DIST_LEFT] = 200;
    s_distance.distance_mm[DIST_RIGHT] = 400;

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
    s_distance.distance_mm[DIST_LEFT] = 400;
    s_distance.distance_mm[DIST_RIGHT] = 200;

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
    s_distance.distance_mm[DIST_LEFT] = 300;
    s_distance.distance_mm[DIST_RIGHT] = 300;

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
    s_distance.distance_mm[DIST_LEFT] = 499;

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
    s_distance.distance_mm[DIST_LEFT] = 500;
    s_distance.distance_mm[DIST_RIGHT] = 600;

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
    s_distance.distance_mm[DIST_LEFT] = 300;
    s_distance.valid[DIST_LEFT] = false;

    strategy_cmd_t cmd = strategy_step(&s, &in);
    TEST_ASSERT_EQUAL_INT(0, cmd.left);
    TEST_ASSERT_EQUAL_INT(0, cmd.right);
    TEST_ASSERT_EQUAL_INT(ST_PARADO, s.state);

    s_distance.valid[DIST_LEFT] = true;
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
    s_distance.distance_mm[DIST_LEFT] = 200;
    s_distance.valid[DIST_LEFT] = false;
    s_distance.distance_mm[DIST_RIGHT] = 300;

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
    s_distance.distance_mm[DIST_RIGHT] = 300;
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
    s_distance.distance_mm[DIST_LEFT] = 300;

    strategy_cmd_t cmd = strategy_step(&s, &in);
    TEST_ASSERT_EQUAL_INT(ST_REPOSICIONA, s.state);
    TEST_ASSERT_EQUAL_INT(-50, cmd.left);

    s_distance.distance_mm[DIST_LEFT] = DISTANCE_SENSOR_NO_TARGET;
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
#endif

void run_strategy_tests(void)
{
    RUN_TEST(test_init_starts_stopped);

    RUN_TEST(test_fuga_leve_frente_gira_anti_horario);
    RUN_TEST(test_fuga_leve_tras_avanca_reto);
    RUN_TEST(test_fuga_leve_esquerda_gira_horario);
    RUN_TEST(test_fuga_leve_direita_gira_anti_horario);
    RUN_TEST(test_fuga_leve_borda_durante_giro_nao_reinicia);
    RUN_TEST(test_fuga_leve_ainda_na_borda_inicia_nova_manobra);

    RUN_TEST(test_fuga_desesperada_frente_re_total);
    RUN_TEST(test_fuga_desesperada_tras_frente_total);
    RUN_TEST(test_fuga_desesperada_esquerda);
    RUN_TEST(test_fuga_desesperada_direita);
    RUN_TEST(test_fuga_desesperada_inimigo_no_sensor_lateral);
    RUN_TEST(test_fuga_desesperada_interrompe_giro_da_leve);

    RUN_TEST(test_fuga_distancia_no_limiar_e_leve);
    RUN_TEST(test_fuga_distancia_invalida_e_leve);
    RUN_TEST(test_fuga_distancia_velha_e_leve);
    RUN_TEST(test_fuga_borda_invalida_ignorada);
    RUN_TEST(test_fuga_duas_bordas_vence_frente);
    RUN_TEST(test_fuga_sem_borda_nao_assume);

    RUN_TEST(test_attack_pushes_when_opponent_is_close);
    RUN_TEST(test_attack_advances_when_opponent_is_in_range);
    RUN_TEST(test_attack_uses_front_left_sensor);
    RUN_TEST(test_attack_uses_front_right_sensor);
    RUN_TEST(test_attack_nearest_front_sensor_wins);
    RUN_TEST(test_attack_ignores_opponent_at_exact_range);
    RUN_TEST(test_attack_ignores_no_target);
    RUN_TEST(test_attack_ignores_invalid_reading);
    RUN_TEST(test_attack_ignores_stale_reading);
    RUN_TEST(test_attack_ignores_missing_distance_data);

#if 0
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
#endif
}
