idf_component_register(SRCS "application.c" "boundary_task.c" "distance_task.c" "control_task.c" "strategy.c" "reposicionamento.c"
                       INCLUDE_DIRS "include"
                       REQUIRES interfaces events
                       PRIV_REQUIRES board logging esp_timer tcrt5000 bts7960 vl53l1x)

# Esqueleto da estratégia ainda tem constantes sem uso; não quebrar o build por isso.
target_compile_options(${COMPONENT_LIB} PRIVATE -Wno-error=unused-const-variable)
