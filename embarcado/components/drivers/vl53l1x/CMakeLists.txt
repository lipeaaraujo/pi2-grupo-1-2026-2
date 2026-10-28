idf_component_register(SRCS "vl53l1x_dist.c"
                       INCLUDE_DIRS "include"
                       REQUIRES interfaces esp_driver_i2c
                       PRIV_REQUIRES logging board)
