#include "unity.h"

void run_strategy_tests(void);

void setUp(void) {}
void tearDown(void) {}

void app_main(void)
{
    UNITY_BEGIN();
    run_strategy_tests();
    UNITY_END();
}
