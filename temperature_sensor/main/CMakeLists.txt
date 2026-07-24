idf_component_register(SRCS "main.c" "app.c" "power.c" "sensor.c" "server.c" "state.c"
                    INCLUDE_DIRS "."
                    REQUIRES driver esp_driver_gpio esp_adc esp_driver_ledc esp_hw_support bt nvs_flash esp_driver_i2c esp_timer)
