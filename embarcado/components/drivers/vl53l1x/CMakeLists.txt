idf_component_register(SRCS "sensor_distancia.c"
                       INCLUDE_DIRS "include"
                       REQUIRES interfaces
                       PRIV_REQUIRES esp_driver_i2c logging freertos board)
