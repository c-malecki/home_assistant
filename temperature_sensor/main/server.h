#ifndef __SERVER_H_
#define __SERVER_H_

#include "esp_err.h"
#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/projdefs.h"
#include "freertos/semphr.h"
#include "freertos/task.h"
#include "host/ble_gatt.h"
#include "host/ble_hs.h"
#include "nimble/nimble_port.h"
#include "nimble/nimble_port_freertos.h"
#include "services/gap/ble_svc_gap.h"
#include "services/gatt/ble_svc_gatt.h"
#include "stdint.h"
#include "state.h"

#define BLE_SVC_UUID (0x1100)
#define BLE_CHAR_UUID (0x1101)

#define DEVICE_NAME "TEMP_SENSOR_1"

esp_err_t Server_Init(void);

#endif // __SERVER_H_