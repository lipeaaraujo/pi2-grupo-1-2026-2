idf_component_register(SRCS "bts7960.c"
                       INCLUDE_DIRS "include"
                       REQUIRES interfaces esp_driver_gpio esp_driver_ledc
                       PRIV_REQUIRES logging)
