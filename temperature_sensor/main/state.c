#include "state.h"
#include <stdint.h>

static State_t app_state;
static SemaphoreHandle_t mutex;

esp_err_t State_Init(void) {
  mutex = xSemaphoreCreateMutex();
  if (!mutex) {
    return ESP_FAIL;
  }

  esp_err_t err = nvs_flash_init();
  if (err == ESP_ERR_NVS_NO_FREE_PAGES ||
      err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
    err = nvs_flash_erase();
    if (err != ESP_OK) {
      return err;
    }

    err = nvs_flash_init();
    if (err != ESP_OK) {
      return err;
    }
  }

  i2c_master_bus_config_t i2c_bus_cfg = {
      .clk_source = I2C_CLK_SRC_DEFAULT,
      .i2c_port = I2C_NUM_0,
      .sda_io_num = SENSOR_I2C_SDA_PIN,
      .scl_io_num = SENSOR_I2C_SCL_PIN,
      .glitch_ignore_cnt = 7,
      .flags.enable_internal_pullup = false,
  };
  err = i2c_new_master_bus(&i2c_bus_cfg, &app_state.i2c_bus_handle);
  if (err != ESP_OK) {
    return err;
  }

  return ESP_OK;
}

//

void State_GetSnapshot(State_t *state) {
  xSemaphoreTake(mutex, portMAX_DELAY);
  *state = app_state;
  xSemaphoreGive(mutex);
}

//

bool State_SemCanTake(void) {
  return xSemaphoreTake(mutex, pdMS_TO_TICKS(50)) == pdTRUE;
};

void State_SemGive(void) { xSemaphoreGive(mutex); }

//

void State_GetServer(Server_t *server) {
  xSemaphoreTake(mutex, portMAX_DELAY);
  *server = app_state.server;
  xSemaphoreGive(mutex);
}

void State_SetServer(uint8_t connected, uint16_t conn_handle,
                     uint16_t val_handle) {
  xSemaphoreTake(mutex, portMAX_DELAY);
  app_state.server.ble_connected_to_hub = connected;
  app_state.server.ble_conn_handle = conn_handle;
  app_state.server.ble_val_handle = val_handle;
  xSemaphoreGive(mutex);
}

//

void State_GetI2CBus(i2c_master_bus_handle_t *handle) {
  xSemaphoreTake(mutex, portMAX_DELAY);
  *handle = app_state.i2c_bus_handle;
  xSemaphoreGive(mutex);
}

void State_SetI2CBus(i2c_master_bus_handle_t handle) {
  xSemaphoreTake(mutex, portMAX_DELAY);
  app_state.i2c_bus_handle = handle;
  xSemaphoreGive(mutex);
}

//

void State_GetSensor(Sensor_t *sensor) {
  xSemaphoreTake(mutex, portMAX_DELAY);
  *sensor = app_state.sensor;
  xSemaphoreGive(mutex);
}

void State_SetSensor(float last_temp_value, uint32_t last_temp_timestamp) {
  xSemaphoreTake(mutex, portMAX_DELAY);
  app_state.sensor.last_temp_value = last_temp_value;
  app_state.sensor.last_temp_timestamp = last_temp_timestamp;
  xSemaphoreGive(mutex);
}