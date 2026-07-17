idf_component_register(SRCS "main.c" "../lib/lcd_touch.c"
                    INCLUDE_DIRS "." "../lib"
                    REQUIRES esp_lcd nvs_flash bt)
