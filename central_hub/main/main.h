#ifndef __MAIN_H_
#define __MAIN_H_

#include "freertos/FreeRTOS.h"
#include "freertos/projdefs.h"
#include "freertos/semphr.h"
#include "lcd_touch.h"

#define DEVICE_NAME "CENTRAL_HUB"

typedef struct
{
    SemaphoreHandle_t data_mutex;
    LCD_Touch_t lcd;
} App_t;

#endif