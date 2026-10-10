idf_component_register(SRCS "application.c" "boundary_task.c" "distance_task.c" "control_task.c" "strategy.c"
                       INCLUDE_DIRS "include"
                       PRIV_REQUIRES board logging events interfaces mocks esp_timer)
