#ifndef __STATE_H_
#define __STATE_H_

#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "driver/i2c_master.h"
#include "host/ble_gatt.h"
#include "nvs_flash.h"
#include "esp_err.h"

#define SENSOR_I2C_SDA_PIN (22)
#define SENSOR_I2C_SCL_PIN (23)

// typedef struct {
// i2c_master_bus_handle_t i2c_bus_handle;
// } System_t;

typedef struct
{
    float last_temp_value;
    uint32_t last_temp_timestamp;
} Sensor_t;

typedef struct
{
    uint8_t ble_connected_to_hub;
    uint16_t ble_conn_handle;
    uint16_t ble_val_handle;
} Server_t;

typedef struct
{
    Sensor_t sensor;
    Server_t server;
    i2c_master_bus_handle_t i2c_bus_handle;
} State_t;

esp_err_t State_Init(void);

void State_GetSnapshot(State_t *state);

bool State_SemCanTake(void);
void State_SemGive(void);

void State_GetServer(Server_t *server);
void State_SetServer(uint8_t connected, uint16_t conn_handle, uint16_t val_handle);

void State_GetI2CBus(i2c_master_bus_handle_t *handle);
void State_SetI2CBus(i2c_master_bus_handle_t handle);

void State_GetSensor(Sensor_t *sensor);
void State_SetSensor(float last_temp_value, uint32_t last_temp_timestamp);

#endif // __STATE_H