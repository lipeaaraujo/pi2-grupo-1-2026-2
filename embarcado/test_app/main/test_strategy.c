#include "distance_sensor.h"
#include "motor.h"
#include "strategy.h"
#include "unity.h"

/* Cópias dos valores privados de strategy.c; atualizar junto se forem recalibrados. */
#define DISTANCE_DETECT_MM 1800
#define PUSH_RANGE_MM      150
#define ATTACK_SPEED       100
#define ATTACK_CURVA       50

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
enum { SEM_BORDA = -1 }; /* BORDA_* vêm de strategy.h */

#define T0      10000 /* longe de 0 para os testes de leitura velha */
#define PERTO   (FUGA_INIMIGO_PERTO_MM - 50)
#define LONGE   DISTANCE_SENSOR_NO_TARGET
#define VEL_MAX     100
#define GIRO    FUGA_GIRO_SPEED
#define AVANCO  FUGA_AVANCO_SPEED

/* Um passo com (no máximo) um sensor de borda vendo a linha e o inimigo a dist_mm do sensor lateral esquerdo.
 * Lateral, e não frontal: inimigo colado na frente com a borda na frente = empurrando (ver testes de empurrão). */
static strategy_cmd_t step(strategy_t *s, uint32_t now_ms, int borda, uint16_t dist_mm)
{
    strategy_input_t in = make_input(now_ms);
    if (borda != SEM_BORDA) {
        s_boundary.on_boundary[borda] = true;
    }
    s_distance.distance_mm[DIST_LEFT] = dist_mm;
    return strategy_step(s, &in);
}

/* Um passo com os sensores de borda em bordas[] (SEM_BORDA termina) e o inimigo a dist_mm do sensor sensor. */
static strategy_cmd_t step_bordas(strategy_t *s, uint32_t now_ms, const int *bordas, int sensor, uint16_t dist_mm)
{
    strategy_input_t in = make_input(now_ms);
    for (; *bordas != SEM_BORDA; bordas++) {
        s_boundary.on_boundary[*bordas] = true;
    }
    s_distance.distance_mm[sensor] = dist_mm;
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

/* ---------- FUGA: várias bordas ao mesmo tempo ---------- */

static void test_fuga_desesperada_frente_e_tras_avanca(void)
{
    strategy_t s;
    strategy_init(&s);
    const int bordas[] = { BORDA_FRENTE, BORDA_TRAS, SEM_BORDA };
    assert_fuga(VEL_MAX, VEL_MAX, step_bordas(&s, T0, bordas, DIST_LEFT, PERTO), &s);
}

/* Montado na linha (frente, traseira e esquerda nela): pivô para a direita, para dentro. */
static void test_fuga_desesperada_montado_na_linha_pivota(void)
{
    strategy_t s;
    strategy_init(&s);
    const int bordas[] = { BORDA_FRENTE, BORDA_TRAS, BORDA_ESQUERDA, SEM_BORDA };
    assert_fuga(VEL_MAX, 0, step_bordas(&s, T0, bordas, DIST_LEFT, PERTO), &s);
}

static void test_fuga_desesperada_tras_e_esquerda_curva_para_direita(void)
{
    strategy_t s;
    strategy_init(&s);
    const int bordas[] = { BORDA_TRAS, BORDA_ESQUERDA, SEM_BORDA };
    assert_fuga(VEL_MAX, VEL_MAX / 2, step_bordas(&s, T0, bordas, DIST_LEFT, PERTO), &s);
}

static void test_fuga_leve_frente_e_esquerda_gira_horario(void)
{
    strategy_t s;
    strategy_init(&s);
    const int bordas[] = { BORDA_FRENTE, BORDA_ESQUERDA, SEM_BORDA };
    assert_fuga(GIRO, -GIRO, step_bordas(&s, T0, bordas, DIST_LEFT, LONGE), &s);
    assert_fuga(GIRO, -GIRO, step(&s, T0 + FUGA_GIRO_135_MS - 1, SEM_BORDA, LONGE), &s);
}

static void test_fuga_leve_tras_e_esquerda_avanca_curvando_para_direita(void)
{
    strategy_t s;
    strategy_init(&s);
    const int bordas[] = { BORDA_TRAS, BORDA_ESQUERDA, SEM_BORDA };
    assert_fuga(AVANCO, AVANCO / 2, step_bordas(&s, T0, bordas, DIST_LEFT, LONGE), &s);
}

static void test_fuga_leve_montado_na_linha_gira_para_longe_da_lateral(void)
{
    strategy_t s;
    strategy_init(&s);
    const int bordas[] = { BORDA_FRENTE, BORDA_TRAS, BORDA_DIREITA, SEM_BORDA };
    assert_fuga(-GIRO, GIRO, step_bordas(&s, T0, bordas, DIST_LEFT, LONGE), &s);
    assert_fuga(-GIRO, GIRO, step(&s, T0 + FUGA_GIRO_90_MS - 1, SEM_BORDA, LONGE), &s);
    step(&s, T0 + FUGA_GIRO_90_MS, SEM_BORDA, LONGE);
    TEST_ASSERT_NOT_EQUAL(ST_FUGA, s.state);
}

/* Avançando para longe da borda de trás e a frente vê outra (canto): nova manobra na hora. */
static void test_fuga_leve_avanco_interrompido_por_borda_na_frente(void)
{
    strategy_t s;
    strategy_init(&s);

    assert_fuga(AVANCO, AVANCO, step(&s, T0, BORDA_TRAS, LONGE), &s);
    assert_fuga(-GIRO, GIRO, step(&s, T0 + 100, BORDA_FRENTE, LONGE), &s);
    assert_fuga(-GIRO, GIRO, step(&s, T0 + 100 + FUGA_GIRO_135_MS - 1, SEM_BORDA, LONGE), &s);
}

/* ---------- FUGA: empurrando o inimigo na borda ---------- */

/* Inimigo colado na frente e a borda aparece na frente: segue empurrando por FUGA_EMPURRA_BORDA_MS, depois ré. */
static void test_fuga_empurrando_segue_ate_o_limite_e_recua(void)
{
    strategy_t s;
    strategy_init(&s);
    const int bordas[] = { BORDA_FRENTE, SEM_BORDA };

    strategy_cmd_t cmd = step_bordas(&s, T0, bordas, DIST_FRONT, PUSH_RANGE_MM - 1);
    TEST_ASSERT_EQUAL_INT(ST_ATAQUE, s.state);
    TEST_ASSERT_EQUAL_INT(VEL_MAX, cmd.left);
    TEST_ASSERT_EQUAL_INT(VEL_MAX, cmd.right);
    step_bordas(&s, T0 + FUGA_EMPURRA_BORDA_MS - 1, bordas, DIST_FRONT, PUSH_RANGE_MM - 1);
    TEST_ASSERT_EQUAL_INT(ST_ATAQUE, s.state);
    assert_fuga(-VEL_MAX, -VEL_MAX, step_bordas(&s, T0 + FUGA_EMPURRA_BORDA_MS, bordas, DIST_FRONT, 100), &s);
}

/* A traseira também na linha: o robô está fundo na faixa, não arrisca seguir empurrando. */
static void test_fuga_empurrando_com_traseira_na_borda_foge(void)
{
    strategy_t s;
    strategy_init(&s);
    const int bordas[] = { BORDA_FRENTE, BORDA_TRAS, SEM_BORDA };

    step_bordas(&s, T0, bordas, DIST_FRONT, 100);
    TEST_ASSERT_EQUAL_INT(ST_FUGA, s.state);
}

/* Inimigo na frente mas não colado: não é empurrão, foge normalmente. */
static void test_fuga_inimigo_na_frente_longe_nao_empurra(void)
{
    strategy_t s;
    strategy_init(&s);
    const int bordas[] = { BORDA_FRENTE, SEM_BORDA };

    assert_fuga(-GIRO, GIRO, step_bordas(&s, T0, bordas, DIST_FRONT, PUSH_RANGE_MM), &s);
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

/* Inimigo também num lateral = deslocado para esse lado: curva para centralizar. */
static void test_attack_curves_toward_side_that_also_sees(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    s_distance.distance_mm[DIST_FRONT] = 400;
    s_distance.distance_mm[DIST_LEFT] = 500;

    strategy_cmd_t cmd = strategy_step(&s, &in);
    TEST_ASSERT_EQUAL_INT(ATTACK_SPEED * ATTACK_CURVA / 100, cmd.left);
    TEST_ASSERT_EQUAL_INT(ATTACK_SPEED, cmd.right);

    s_distance.distance_mm[DIST_LEFT] = DISTANCE_SENSOR_NO_TARGET;
    s_distance.distance_mm[DIST_RIGHT] = 500;
    cmd = strategy_step(&s, &in);
    TEST_ASSERT_EQUAL_INT(ATTACK_SPEED, cmd.left);
    TEST_ASSERT_EQUAL_INT(ATTACK_SPEED * ATTACK_CURVA / 100, cmd.right);
}

/* Em contato não curva: curvar tira força do empurrão. */
static void test_attack_pushes_straight_in_contact(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    s_distance.distance_mm[DIST_FRONT] = PUSH_RANGE_MM - 1;
    s_distance.distance_mm[DIST_LEFT] = 30;

    strategy_cmd_t cmd = strategy_step(&s, &in);
    TEST_ASSERT_EQUAL_INT(ST_ATAQUE, s.state);
    TEST_ASSERT_EQUAL_INT(MOTOR_SPEED_MAX, cmd.left);
    TEST_ASSERT_EQUAL_INT(MOTOR_SPEED_MAX, cmd.right);
}

/* Nos casos abaixo só se verifica que o ATAQUE não assumiu: outro comportamento
 * (ex.: BUSCA) pode assumir quando for implementado. */

static void test_attack_ignores_opponent_at_exact_range(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    s_distance.distance_mm[DIST_FRONT] = DISTANCE_DETECT_MM;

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

/* ---------- REPOSICIONA ---------- */

#define EMPURRADO REPOSICIONA_EMPURRADO_MM
#define REPOS     REPOSICIONA_GIRO_SPEED

/* Um passo sem borda, com o inimigo a left_mm/right_mm dos sensores laterais. */
static strategy_cmd_t step_lateral(strategy_t *s, uint16_t left_mm, uint16_t right_mm)
{
    strategy_input_t in = make_input(1000);
    s_distance.distance_mm[DIST_LEFT] = left_mm;
    s_distance.distance_mm[DIST_RIGHT] = right_mm;
    return strategy_step(s, &in);
}

static void assert_reposiciona(int left, int right, strategy_cmd_t cmd, const strategy_t *s)
{
    TEST_ASSERT_EQUAL_INT(ST_REPOSICIONA, s->state);
    TEST_ASSERT_EQUAL_INT(left, cmd.left);
    TEST_ASSERT_EQUAL_INT(right, cmd.right);
}

static void test_reposiciona_empurrado_esquerda_gira_para_esquerda(void)
{
    strategy_t s;
    strategy_init(&s);
    assert_reposiciona(-REPOS, REPOS, step_lateral(&s, 20, LONGE), &s);
}

static void test_reposiciona_empurrado_direita_gira_para_direita(void)
{
    strategy_t s;
    strategy_init(&s);
    assert_reposiciona(REPOS, -REPOS, step_lateral(&s, LONGE, 20), &s);
}

static void test_reposiciona_no_limiar_assume(void)
{
    strategy_t s;
    strategy_init(&s);
    assert_reposiciona(-REPOS, REPOS, step_lateral(&s, EMPURRADO, LONGE), &s);
}

/* Acima do limiar não é empurrão: a BUSCA continua orientando pelo sensor lateral. */
static void test_reposiciona_acima_do_limiar_nao_assume(void)
{
    strategy_t s;
    strategy_init(&s);
    step_lateral(&s, EMPURRADO + 1, EMPURRADO + 1);
    TEST_ASSERT_EQUAL_INT(ST_BUSCA, s.state);
}

static void test_reposiciona_dois_lados_gira_para_o_mais_proximo(void)
{
    strategy_t s;
    strategy_init(&s);
    assert_reposiciona(-REPOS, REPOS, step_lateral(&s, 20, 40), &s);
    assert_reposiciona(REPOS, -REPOS, step_lateral(&s, 40, 20), &s);
}

static void test_reposiciona_empate_gira_para_direita(void)
{
    strategy_t s;
    strategy_init(&s);
    assert_reposiciona(REPOS, -REPOS, step_lateral(&s, 30, 30), &s);
}

static void test_reposiciona_solta_quando_inimigo_se_afasta(void)
{
    strategy_t s;
    strategy_init(&s);
    assert_reposiciona(-REPOS, REPOS, step_lateral(&s, 20, LONGE), &s);
    step_lateral(&s, LONGE, LONGE);
    TEST_ASSERT_NOT_EQUAL_INT(ST_REPOSICIONA, s.state);
}

static void test_reposiciona_ignora_leitura_invalida(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    s_distance.distance_mm[DIST_LEFT] = 20;
    s_distance.valid[DIST_LEFT] = false;

    strategy_step(&s, &in);

    TEST_ASSERT_NOT_EQUAL_INT(ST_REPOSICIONA, s.state);
}

static void test_reposiciona_lado_valido_vence_com_outro_invalido(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    s_distance.distance_mm[DIST_LEFT] = 20;
    s_distance.valid[DIST_LEFT] = false;
    s_distance.distance_mm[DIST_RIGHT] = 40;

    assert_reposiciona(REPOS, -REPOS, strategy_step(&s, &in), &s);
}

static void test_reposiciona_ignora_leitura_velha(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    s_distance.distance_mm[DIST_LEFT] = 20;
    s_distance.timestamp_ms = 1000 - 201; /* 201 ms de idade: passa do limite de 200 ms */

    strategy_step(&s, &in);

    TEST_ASSERT_NOT_EQUAL_INT(ST_REPOSICIONA, s.state);
}

static void test_reposiciona_sem_dados_de_distancia_nao_assume(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    in.distance = NULL;

    strategy_step(&s, &in);

    TEST_ASSERT_NOT_EQUAL_INT(ST_REPOSICIONA, s.state);
}

/* Inimigo também na frente: o ATAQUE tem prioridade e empurra. */
static void test_reposiciona_ataque_vence_com_inimigo_na_frente(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    s_distance.distance_mm[DIST_LEFT] = 20;
    s_distance.distance_mm[DIST_FRONT] = 100;

    strategy_step(&s, &in);

    TEST_ASSERT_EQUAL_INT(ST_ATAQUE, s.state);
}

/* Empurrado de lado até a borda: a FUGA tem prioridade. */
static void test_reposiciona_fuga_vence_na_borda(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(1000);
    s_boundary.on_boundary[BORDA_DIREITA] = true;
    s_distance.distance_mm[DIST_LEFT] = 20;

    strategy_step(&s, &in);

    TEST_ASSERT_EQUAL_INT(ST_FUGA, s.state);
}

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
    RUN_TEST(test_fuga_desesperada_frente_e_tras_avanca);
    RUN_TEST(test_fuga_desesperada_montado_na_linha_pivota);
    RUN_TEST(test_fuga_desesperada_tras_e_esquerda_curva_para_direita);
    RUN_TEST(test_fuga_leve_frente_e_esquerda_gira_horario);
    RUN_TEST(test_fuga_leve_tras_e_esquerda_avanca_curvando_para_direita);
    RUN_TEST(test_fuga_leve_montado_na_linha_gira_para_longe_da_lateral);
    RUN_TEST(test_fuga_leve_avanco_interrompido_por_borda_na_frente);
    RUN_TEST(test_fuga_empurrando_segue_ate_o_limite_e_recua);
    RUN_TEST(test_fuga_empurrando_com_traseira_na_borda_foge);
    RUN_TEST(test_fuga_inimigo_na_frente_longe_nao_empurra);
    RUN_TEST(test_fuga_sem_borda_nao_assume);

    RUN_TEST(test_attack_pushes_when_opponent_is_close);
    RUN_TEST(test_attack_advances_when_opponent_is_in_range);
    RUN_TEST(test_attack_curves_toward_side_that_also_sees);
    RUN_TEST(test_attack_pushes_straight_in_contact);
    RUN_TEST(test_attack_ignores_opponent_at_exact_range);
    RUN_TEST(test_attack_ignores_no_target);
    RUN_TEST(test_attack_ignores_invalid_reading);
    RUN_TEST(test_attack_ignores_stale_reading);
    RUN_TEST(test_attack_ignores_missing_distance_data);

    RUN_TEST(test_reposiciona_empurrado_esquerda_gira_para_esquerda);
    RUN_TEST(test_reposiciona_empurrado_direita_gira_para_direita);
    RUN_TEST(test_reposiciona_no_limiar_assume);
    RUN_TEST(test_reposiciona_acima_do_limiar_nao_assume);
    RUN_TEST(test_reposiciona_dois_lados_gira_para_o_mais_proximo);
    RUN_TEST(test_reposiciona_empate_gira_para_direita);
    RUN_TEST(test_reposiciona_solta_quando_inimigo_se_afasta);
    RUN_TEST(test_reposiciona_ignora_leitura_invalida);
    RUN_TEST(test_reposiciona_lado_valido_vence_com_outro_invalido);
    RUN_TEST(test_reposiciona_ignora_leitura_velha);
    RUN_TEST(test_reposiciona_sem_dados_de_distancia_nao_assume);
    RUN_TEST(test_reposiciona_ataque_vence_com_inimigo_na_frente);
    RUN_TEST(test_reposiciona_fuga_vence_na_borda);
}
