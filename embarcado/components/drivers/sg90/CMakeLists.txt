idf_component_register(SRCS "sg90.c"
                       INCLUDE_DIRS "include"
                       REQUIRES interfaces esp_driver_gpio esp_driver_ledc
                       PRIV_REQUIRES logging)
