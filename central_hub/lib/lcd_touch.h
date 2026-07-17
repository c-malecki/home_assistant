#ifndef __TOUCH_LCD_H_
#define __TOUCH_LCD_H_

#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_panel_vendor.h"
#include "esp_err.h"

#define LCD_SPI_HOST SPI2_HOST
#define LCD_PIN_MISO 13 // FSPIQ
#define LCD_PIN_MOSI 11 // FSPID
#define LCD_PIN_CLK 12 // FSPICLK
#define LCD_PIN_CS 10 // FSPICS0
#define LCD_PIN_DC 4 // Data/Command
#define LCD_PIN_RST 5 // Reset
#define LCD_PIN_BK_LIGHT 6 // Backlight LED

typedef struct
{
    esp_lcd_panel_handle_t panel;
} LCD_Touch_t;

esp_err_t LCD_Touch_Init(LCD_Touch_t *lcd);
void LCD_Touch_Task(void *arg);

#endif // __TOUCH_LCD_H_