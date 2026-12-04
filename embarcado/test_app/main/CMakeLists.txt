idf_component_register(SRCS "test_main.c" "test_strategy.c" "test_search.c" "test_motor.c" "test_speed_ramp.c"
                       PRIV_REQUIRES unity application mocks bts7960)
