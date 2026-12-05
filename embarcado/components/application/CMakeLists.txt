idf_component_register(SRCS "application.c" "boundary_task.c" "distance_task.c" "control_task.c" "telemetry_task.c" "strategy.c"
                       INCLUDE_DIRS "include"
                       REQUIRES interfaces events board
                       PRIV_REQUIRES logging esp_timer esp_system tcrt5000 bts7960 vl53l1x acs712 telemetry)
