idf_component_register(SRCS "mock_motor.c"
                            "mock_distance_sensor.c"
                            "mock_boundary_sensor.c"
                       INCLUDE_DIRS "include"
                       REQUIRES interfaces
                       PRIV_REQUIRES logging)
