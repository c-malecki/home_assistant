#ifndef __APP_H_
#define __APP_H_

#include "esp_err.h"
#include "esp_sleep.h"
#include "freertos/FreeRTOS.h"
#include "freertos/projdefs.h"
#include "freertos/semphr.h"
#include "host/ble_hs.h"
#include "power.h"
#include "sensor.h"
#include "server.h"
#include "state.h"
#include <stdio.h>

esp_err_t App_Init(void);

#endif // __APP_H