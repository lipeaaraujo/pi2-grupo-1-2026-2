#include <string.h>

#include "distance_sensor.h"
#include "motor.h"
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

static void test_init_starts_stopped(void)
{
    strategy_t s = { .state = ST_BUSCA };
    strategy_init(&s);
    TEST_ASSERT_EQUAL_INT(ST_PARADO, s.state);
}

/* ---------- FUGA ---------- */

/* Sensores de borda nas diagonais, como bits (mesma convenção de strategy.c). */
#define FE (1u << BORDA_FRENTE_ESQ)
#define FD (1u << BORDA_FRENTE_DIR)
#define TD (1u << BORDA_TRAS_DIR)
#define TE (1u << BORDA_TRAS_ESQ)
#define SEM_BORDA 0u

#define T0      10000 /* longe de 0 para os testes de leitura velha */
#define PERTO   (FUGA_INIMIGO_PERTO_MM - 50)
#define LONGE   DISTANCE_SENSOR_NO_TARGET
#define VEL_MAX 100
#define GIRO    FUGA_GIRO_SPEED
#define AVANCO  FUGA_AVANCO_SPEED

/* Um passo com os sensores de mask na linha e o inimigo a dist_mm do sensor lateral esquerdo. Fica na lateral
 * porque, colado no frontal com a linha na frente, o ATAQUE continua empurrando (testado à parte). */
static strategy_cmd_t step(strategy_t *s, uint32_t now_ms, unsigned mask, uint16_t dist_mm)
{
    strategy_input_t in = make_input(now_ms);
    for (int i = 0; i < EVENTS_BOUNDARY_SENSOR_COUNT; i++) {
        s_boundary.on_boundary[i] = (mask & (1u << i)) != 0;
    }
    s_distance.distance_mm[DIST_LEFT] = dist_mm;
    return strategy_step(s, &in);
}

static void assert_fuga_msg(int left, int right, strategy_cmd_t cmd, const strategy_t *s, const char *msg)
{
    TEST_ASSERT_EQUAL_INT_MESSAGE(ST_FUGA, s->state, msg);
    TEST_ASSERT_EQUAL_INT_MESSAGE(left, cmd.left, msg);
    TEST_ASSERT_EQUAL_INT_MESSAGE(right, cmd.right, msg);
}

static void assert_fuga(int left, int right, strategy_cmd_t cmd, const strategy_t *s)
{
    assert_fuga_msg(left, right, cmd, s, NULL);
}

/* Nome dos sensores de mask, para a mensagem de falha dizer qual caso da tabela quebrou. */
static const char *mask_name(unsigned mask)
{
    static char buf[16];
    const char *names[] = { "FE ", "FD ", "TD ", "TE " };
    buf[0] = '\0';
    for (int i = 0; i < 4; i++) {
        if (mask & (1u << i)) {
            strcat(buf, names[i]);
        }
    }
    return buf;
}

/* Fuga leve de um passo: linha só no primeiro passo; manobra dura exatamente ms e depois solta. */
static void check_fuga_leve(unsigned mask, int left, int right, uint32_t ms)
{
    strategy_t s;
    strategy_init(&s);
    const char *msg = mask_name(mask);

    assert_fuga_msg(left, right, step(&s, T0, mask, LONGE), &s, msg);
    assert_fuga_msg(left, right, step(&s, T0 + ms - 1, SEM_BORDA, LONGE), &s, msg);
    step(&s, T0 + ms, SEM_BORDA, LONGE);
    TEST_ASSERT_NOT_EQUAL_MESSAGE(ST_FUGA, s.state, msg);
}

static void test_fuga_leve_tabela(void)
{
    const struct {
        unsigned mask;
        int left, right;
        uint32_t ms;
    } casos[] = {
        /* um sensor (quina) */
        { FE, GIRO, -GIRO, FUGA_GIRO_45_MS },
        { FD, -GIRO, GIRO, FUGA_GIRO_45_MS },
        { TE, AVANCO, AVANCO / 2, FUGA_AVANCO_MS },
        { TD, AVANCO / 2, AVANCO, FUGA_AVANCO_MS },
        /* dois sensores do mesmo lado */
        { TE | TD, AVANCO, AVANCO, FUGA_AVANCO_MS },
        { FE | TE, GIRO, -GIRO, FUGA_GIRO_90_MS },
        { FD | TD, -GIRO, GIRO, FUGA_GIRO_90_MS },
        /* três sensores (canto): sai pelo lado do livre */
        { FD | TD | TE, AVANCO / 2, AVANCO, FUGA_AVANCO_MS },
        { FE | TE | TD, AVANCO, AVANCO / 2, FUGA_AVANCO_MS },
        { FE | FD | TE, -AVANCO, -AVANCO / 2, FUGA_AVANCO_MS },
        { FE | FD | TD, -AVANCO / 2, -AVANCO, FUGA_AVANCO_MS },
        /* diagonais opostas: vale o sensor da frente */
        { FE | TD, GIRO, -GIRO, FUGA_GIRO_45_MS },
        { FD | TE, -GIRO, GIRO, FUGA_GIRO_45_MS },
    };
    for (unsigned i = 0; i < sizeof(casos) / sizeof(casos[0]); i++) {
        check_fuga_leve(casos[i].mask, casos[i].left, casos[i].right, casos[i].ms);
    }
}

/* Linha na frente (ou nos quatro sensores): ré curta, depois giro anti-horário de ~135°. */
static void test_fuga_leve_frente_re_e_gira(void)
{
    const unsigned masks[] = { FE | FD, FE | FD | TD | TE };
    for (unsigned i = 0; i < 2; i++) {
        strategy_t s;
        strategy_init(&s);
        const char *msg = mask_name(masks[i]);

        assert_fuga_msg(-AVANCO, -AVANCO, step(&s, T0, masks[i], LONGE), &s, msg);
        assert_fuga_msg(-AVANCO, -AVANCO, step(&s, T0 + FUGA_RE_MS - 1, SEM_BORDA, LONGE), &s, msg);
        assert_fuga_msg(-GIRO, GIRO, step(&s, T0 + FUGA_RE_MS, SEM_BORDA, LONGE), &s, msg);
        assert_fuga_msg(-GIRO, GIRO, step(&s, T0 + FUGA_RE_MS + FUGA_GIRO_135_MS - 1, SEM_BORDA, LONGE), &s, msg);
        step(&s, T0 + FUGA_RE_MS + FUGA_GIRO_135_MS, SEM_BORDA, LONGE);
        TEST_ASSERT_NOT_EQUAL_MESSAGE(ST_FUGA, s.state, msg);
    }
}

static void test_fuga_leve_mesmo_sensor_durante_giro_nao_reinicia(void)
{
    strategy_t s;
    strategy_init(&s);

    step(&s, T0, FE, LONGE);
    assert_fuga(GIRO, -GIRO, step(&s, T0 + 50, FE, LONGE), &s);
    assert_fuga(GIRO, -GIRO, step(&s, T0 + FUGA_GIRO_45_MS - 1, FE, LONGE), &s);
    step(&s, T0 + FUGA_GIRO_45_MS, SEM_BORDA, LONGE); /* terminou em t0 + ms, não depois */
    TEST_ASSERT_NOT_EQUAL(ST_FUGA, s.state);
}

static void test_fuga_leve_ainda_na_borda_inicia_nova_manobra(void)
{
    strategy_t s;
    strategy_init(&s);
    uint32_t t1 = T0 + FUGA_GIRO_45_MS;

    step(&s, T0, FE, LONGE);
    assert_fuga(GIRO, -GIRO, step(&s, t1, FE, LONGE), &s);
    assert_fuga(GIRO, -GIRO, step(&s, t1 + FUGA_GIRO_45_MS - 1, SEM_BORDA, LONGE), &s);
    step(&s, t1 + FUGA_GIRO_45_MS, SEM_BORDA, LONGE);
    TEST_ASSERT_NOT_EQUAL(ST_FUGA, s.state);
}

/* Sensor novo na linha durante a manobra (ex.: girando para longe de uma quina e achando a outra): reinicia com
 * todos os sensores vistos, mesmo que o primeiro já tenha saído da linha. */
static void test_fuga_leve_sensor_novo_reinicia_com_todos(void)
{
    strategy_t s;
    strategy_init(&s);

    assert_fuga(GIRO, -GIRO, step(&s, T0, FE, LONGE), &s);
    assert_fuga(-AVANCO, -AVANCO, step(&s, T0 + 50, FD, LONGE), &s); /* FE + FD = frente */
}

static void test_fuga_leve_canto_reinicia_saindo_pelo_sensor_livre(void)
{
    strategy_t s;
    strategy_init(&s);

    assert_fuga(-AVANCO, -AVANCO, step(&s, T0, FE | FD, LONGE), &s);
    assert_fuga(-AVANCO, -AVANCO / 2, step(&s, T0 + 50, TE, LONGE), &s); /* FE + FD + TE: livre é TD */
    assert_fuga(-AVANCO, -AVANCO / 2, step(&s, T0 + 50 + FUGA_AVANCO_MS - 1, SEM_BORDA, LONGE), &s);
    step(&s, T0 + 50 + FUGA_AVANCO_MS, SEM_BORDA, LONGE);
    TEST_ASSERT_NOT_EQUAL(ST_FUGA, s.state);
}

/* Fuga desesperada: linha só no primeiro passo; mantém FUGA_DESESPERADA_MS e solta, mesmo com o inimigo perto. */
static void check_fuga_desesperada(unsigned mask, int left, int right)
{
    strategy_t s;
    strategy_init(&s);
    const char *msg = mask_name(mask);

    assert_fuga_msg(left, right, step(&s, T0, mask, PERTO), &s, msg);
    assert_fuga_msg(left, right, step(&s, T0 + FUGA_DESESPERADA_MS - 1, SEM_BORDA, PERTO), &s, msg);
    step(&s, T0 + FUGA_DESESPERADA_MS, SEM_BORDA, PERTO);
    TEST_ASSERT_NOT_EQUAL_MESSAGE(ST_FUGA, s.state, msg);
}

static void test_fuga_desesperada_tabela(void)
{
    const struct {
        unsigned mask;
        int left, right;
    } casos[] = {
        { FE | FD, -VEL_MAX, -VEL_MAX }, /* frente: ré total */
        { FE | FD | TD | TE, -VEL_MAX, -VEL_MAX },
        { TE | TD, VEL_MAX, VEL_MAX },   /* trás: frente total */
        { FE | TE, VEL_MAX, VEL_MAX / 2 }, /* esquerda */
        { FD | TD, VEL_MAX / 2, VEL_MAX }, /* direita */
        { FE, -VEL_MAX, -VEL_MAX / 2 },
        { FD, -VEL_MAX / 2, -VEL_MAX },
        { TE, VEL_MAX, VEL_MAX / 2 },
        { TD, VEL_MAX / 2, VEL_MAX },
        { FD | TD | TE, VEL_MAX / 2, VEL_MAX },
        { FE | TE | TD, VEL_MAX, VEL_MAX / 2 },
        { FE | FD | TE, -VEL_MAX, -VEL_MAX / 2 },
        { FE | FD | TD, -VEL_MAX / 2, -VEL_MAX },
    };
    for (unsigned i = 0; i < sizeof(casos) / sizeof(casos[0]); i++) {
        check_fuga_desesperada(casos[i].mask, casos[i].left, casos[i].right);
    }
}

static void test_fuga_desesperada_interrompe_giro_da_leve(void)
{
    strategy_t s;
    strategy_init(&s);

    assert_fuga(GIRO, -GIRO, step(&s, T0, FE, LONGE), &s);
    assert_fuga(-VEL_MAX, -VEL_MAX, step(&s, T0 + 50, FE | FD, PERTO), &s);
    assert_fuga(-VEL_MAX, -VEL_MAX, step(&s, T0 + 50 + FUGA_DESESPERADA_MS - 1, SEM_BORDA, LONGE), &s);
    step(&s, T0 + 50 + FUGA_DESESPERADA_MS, SEM_BORDA, LONGE);
    TEST_ASSERT_NOT_EQUAL(ST_FUGA, s.state);
}

/* Linha na frente com o inimigo colado na frente: estamos empurrando ele para fora, o ATAQUE continua. */
static void test_fuga_linha_na_frente_com_inimigo_colado_continua_empurrando(void)
{
    const unsigned masks[] = { FE, FD, FE | FD };
    for (unsigned i = 0; i < 3; i++) {
        strategy_t s;
        strategy_init(&s);
        strategy_input_t in = make_input(T0);
        for (int b = 0; b < EVENTS_BOUNDARY_SENSOR_COUNT; b++) {
            s_boundary.on_boundary[b] = (masks[i] & (1u << b)) != 0;
        }
        s_distance.distance_mm[DIST_FRONT] = 100;

        strategy_cmd_t cmd = strategy_step(&s, &in);

        TEST_ASSERT_EQUAL_INT_MESSAGE(ST_ATAQUE, s.state, mask_name(masks[i]));
        TEST_ASSERT_EQUAL_INT(MOTOR_SPEED_MAX, cmd.left);
        TEST_ASSERT_EQUAL_INT(MOTOR_SPEED_MAX, cmd.right);
    }
}

static void test_fuga_inimigo_colado_na_frente_cancela_manobra(void)
{
    strategy_t s;
    strategy_init(&s);
    assert_fuga(GIRO, -GIRO, step(&s, T0, FE, LONGE), &s);

    strategy_input_t in = make_input(T0 + 20);
    s_boundary.on_boundary[BORDA_FRENTE_ESQ] = true;
    s_distance.distance_mm[DIST_FRONT] = 100;
    strategy_step(&s, &in);
    TEST_ASSERT_EQUAL_INT(ST_ATAQUE, s.state);

    /* inimigo some: a manobra antiga não volta */
    step(&s, T0 + 40, SEM_BORDA, LONGE);
    TEST_ASSERT_NOT_EQUAL(ST_FUGA, s.state);
}

/* Linha atrás com o inimigo colado na frente: sendo empurrado para fora, a desesperada empurra de volta. */
static void test_fuga_linha_atras_com_inimigo_na_frente_e_desesperada(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(T0);
    s_boundary.on_boundary[BORDA_TRAS_ESQ] = true;
    s_boundary.on_boundary[BORDA_TRAS_DIR] = true;
    s_distance.distance_mm[DIST_FRONT] = 100;

    assert_fuga(VEL_MAX, VEL_MAX, strategy_step(&s, &in), &s);
}

static void test_fuga_distancia_no_limiar_e_leve(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(T0);
    s_boundary.on_boundary[BORDA_FRENTE_ESQ] = true;
    s_boundary.on_boundary[BORDA_FRENTE_DIR] = true;
    s_distance.distance_mm[DIST_FRONT] = FUGA_INIMIGO_PERTO_MM; /* = PUSH_RANGE_MM: nem perto, nem colado */

    assert_fuga(-AVANCO, -AVANCO, strategy_step(&s, &in), &s);
}

static void test_fuga_distancia_invalida_e_leve(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(T0);
    s_boundary.on_boundary[BORDA_TRAS_ESQ] = true;
    s_boundary.on_boundary[BORDA_TRAS_DIR] = true;
    s_distance.distance_mm[DIST_LEFT] = PERTO;
    s_distance.valid[DIST_LEFT] = false;

    assert_fuga(AVANCO, AVANCO, strategy_step(&s, &in), &s);
}

static void test_fuga_distancia_velha_e_leve(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(T0);
    s_boundary.on_boundary[BORDA_TRAS_ESQ] = true;
    s_boundary.on_boundary[BORDA_TRAS_DIR] = true;
    s_distance.distance_mm[DIST_LEFT] = PERTO;
    s_distance.timestamp_ms = T0 - 1000; /* bem acima de DISTANCE_MAX_AGE_MS */

    assert_fuga(AVANCO, AVANCO, strategy_step(&s, &in), &s);
}

static void test_fuga_borda_invalida_ignorada(void)
{
    strategy_t s;
    strategy_init(&s);
    strategy_input_t in = make_input(T0);
    s_boundary.on_boundary[BORDA_FRENTE_ESQ] = true;
    s_boundary.valid[BORDA_FRENTE_ESQ] = false;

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

static void test_fuga_manobra_sobrevive_virada_do_relogio(void)
{
    strategy_t s;
    strategy_init(&s);
    uint32_t start = UINT32_MAX - 50;

    assert_fuga(GIRO, -GIRO, step(&s, start, FE, LONGE), &s);
    assert_fuga(GIRO, -GIRO, step(&s, start + FUGA_GIRO_45_MS - 1, SEM_BORDA, LONGE), &s);
    step(&s, start + FUGA_GIRO_45_MS, SEM_BORDA, LONGE);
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

// TODO: borda dianteira + oponente na frente → FUGA vence (quando a FUGA estiver implementada).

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
    s_boundary.on_boundary[BORDA_TRAS_DIR] = true;
    s_distance.distance_mm[DIST_LEFT] = 20;

    strategy_step(&s, &in);

    TEST_ASSERT_EQUAL_INT(ST_FUGA, s.state);
}

void run_strategy_tests(void)
{
    RUN_TEST(test_init_starts_stopped);

    RUN_TEST(test_fuga_leve_tabela);
    RUN_TEST(test_fuga_leve_frente_re_e_gira);
    RUN_TEST(test_fuga_leve_mesmo_sensor_durante_giro_nao_reinicia);
    RUN_TEST(test_fuga_leve_ainda_na_borda_inicia_nova_manobra);
    RUN_TEST(test_fuga_leve_sensor_novo_reinicia_com_todos);
    RUN_TEST(test_fuga_leve_canto_reinicia_saindo_pelo_sensor_livre);

    RUN_TEST(test_fuga_desesperada_tabela);
    RUN_TEST(test_fuga_desesperada_interrompe_giro_da_leve);

    RUN_TEST(test_fuga_linha_na_frente_com_inimigo_colado_continua_empurrando);
    RUN_TEST(test_fuga_inimigo_colado_na_frente_cancela_manobra);
    RUN_TEST(test_fuga_linha_atras_com_inimigo_na_frente_e_desesperada);

    RUN_TEST(test_fuga_distancia_no_limiar_e_leve);
    RUN_TEST(test_fuga_distancia_invalida_e_leve);
    RUN_TEST(test_fuga_distancia_velha_e_leve);
    RUN_TEST(test_fuga_borda_invalida_ignorada);
    RUN_TEST(test_fuga_sem_borda_nao_assume);
    RUN_TEST(test_fuga_manobra_sobrevive_virada_do_relogio);

    RUN_TEST(test_attack_pushes_when_opponent_is_close);
    RUN_TEST(test_attack_advances_when_opponent_is_in_range);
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
