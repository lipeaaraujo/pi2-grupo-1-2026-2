idf_component_register(SRCS "telemetry.c"
                       INCLUDE_DIRS "include"
                       EMBED_TXTFILES "painel.html"
                       PRIV_REQUIRES logging esp_wifi esp_netif esp_event esp_http_server nvs_flash app_update esp_system)
