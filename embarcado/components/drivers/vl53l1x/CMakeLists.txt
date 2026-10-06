idf_component_register(SRCS "sensor_distancia.c"
                       INCLUDE_DIRS "include"
                       PRIV_REQUIRES esp_driver_i2c log freertos board)
