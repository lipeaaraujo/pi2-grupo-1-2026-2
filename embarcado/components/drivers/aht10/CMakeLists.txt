idf_component_register(SRCS "aht10.c"
                       INCLUDE_DIRS "include"
                       REQUIRES interfaces esp_driver_i2c
                       PRIV_REQUIRES logging board freertos)
