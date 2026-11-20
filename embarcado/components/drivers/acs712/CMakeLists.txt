idf_component_register(SRCS "acs712.c"
                       INCLUDE_DIRS "include"
                       REQUIRES interfaces esp_adc esp_driver_gpio
                       PRIV_REQUIRES logging freertos)
