#ifndef __BLE_H_
#define __BLE_H_

#include <stdint.h>

#define DEVICE_NAME "CENTRAL_HUB"
#define BLE_SVC_UUID 0x1100
#define BLE_CHAR_UUID 0x1101

uint8_t BLE_Init(void);
void BLE_Host_Task(void *arg);

#endif // __BLE_H_