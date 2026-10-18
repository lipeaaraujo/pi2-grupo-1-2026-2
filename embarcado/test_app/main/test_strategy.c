#include "strategy.h"
#include "unity.h"

static void test_init_starts_stopped(void)
{
    strategy_t s = { .state = ST_BUSCA };
    strategy_init(&s);
    TEST_ASSERT_EQUAL_INT(ST_PARADO, s.state);
}

void run_strategy_tests(void)
{
    RUN_TEST(test_init_starts_stopped);
}
