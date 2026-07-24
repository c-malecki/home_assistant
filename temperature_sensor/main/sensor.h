#ifndef __SENSOR_H_
#define __SENSOR_H_

#include "driver/i2c_master.h"
#include "esp_err.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include <stdint.h>

#define SENSOR_I2C_ADDR (0x44)
#define SENSOR_SCL_SPEED (100000)
#define SENSOR_I2C_SDA_PIN (22)
#define SENSOR_I2C_SCL_PIN (23)

#define SENSOR_CMD_MEASURE_MSB (0x24)
#define SENSOR_CMD_MEASURE_LSB (0x00)
#define SENSOR_CMD_SOFT_RESET_MSB (0x30)
#define SENSOR_CMD_SOFT_RESET_LSB (0xA2)

esp_err_t Sensor_Init(void);
void Sensor_Read(void);
void Sensor_Update(void);

#endif // __SENSOR_H_