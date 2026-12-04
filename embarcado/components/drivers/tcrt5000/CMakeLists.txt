idf_component_register(SRCS "tcrt5000.c"
                       INCLUDE_DIRS "include"
                       REQUIRES interfaces esp_driver_gpio
                       PRIV_REQUIRES logging)
