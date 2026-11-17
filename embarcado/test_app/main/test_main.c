#include "unity.h"

void run_strategy_tests(void);
void run_search_tests(void);
void run_speed_ramp_tests(void);
void run_motor_tests(void);

void setUp(void) {}
void tearDown(void) {}

void app_main(void)
{
    UNITY_BEGIN();
    run_strategy_tests();
    run_search_tests();
    run_speed_ramp_tests();
    run_motor_tests();
    UNITY_END();
}
