#ifndef __SERVER_H_
#define __SERVER_H_

#include "esp_err.h"
#include "sensor.h"
#include "freertos/FreeRTOS.h"
#include "freertos/projdefs.h"
#include "freertos/semphr.h"

#define BLE_SVC_UUID (0x1100)
#define BLE_CHAR_UUID (0x1101)

#define DEVICE_NAME "TEMP_SENSOR_1"

esp_err_t Server_Init(void);

#endif // __SERVER_H_