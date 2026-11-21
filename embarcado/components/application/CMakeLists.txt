idf_component_register(SRCS "application.c" "boundary_task.c" "distance_task.c" "control_task.c" "telemetry_task.c" "strategy.c" "speed_ramp.c"
                       INCLUDE_DIRS "include"
                       REQUIRES interfaces events board
                       PRIV_REQUIRES logging esp_timer esp_system tcrt5000 bts7960 vl53l1x sg90 acs712 aht10 telemetry)

# Esqueleto da estratégia ainda tem constantes sem uso; não quebrar o build por isso.
target_compile_options(${COMPONENT_LIB} PRIVATE -Wno-error=unused-const-variable)
