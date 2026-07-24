#ifndef __POWER_H_
#define __POWER_H_

#include "esp_err.h"
#include "driver/gpio.h"
#include "driver/i2c_master.h"
#include "esp_adc/adc_oneshot.h"
#include "esp_err.h"
#include "esp_log.h"
#include "esp_sleep.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/projdefs.h"
#include "freertos/semphr.h"
#include "freertos/task.h"
#include "host/ble_hs.h"
#include "nimble/nimble_port.h"
#include "state.h"

#define GPIO_POWER_BUTTON (1) // D1
#define POWER_DEBOUNCE_TIME_MS 300
#define INPUT_PIN_MASK (1ULL << GPIO_POWER_BUTTON)

#define BATTERY_ADC_CH ADC_CHANNEL_1
#define ADC_MAX_VAL 4095.0f // 12-bit max
#define VOLTAGE_DIVIDER_FACTOR 2.0f // Adjust based on your breadboard resistors
#define BAT_SAMPLE_COUNT 8

esp_err_t Power_Init(void);

#endif // __POWER_H_