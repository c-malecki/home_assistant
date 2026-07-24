#include "sensor.h"
#include "state.h"
#include <stdint.h>

static i2c_master_dev_handle_t i2c_dev_handle;
TickType_t temp_poll_interval;

void sensor_read(void) {
  printf("sensor_read\n");
  uint8_t cmd[2] = {SENSOR_CMD_MEASURE_MSB, SENSOR_CMD_MEASURE_LSB};
  ESP_ERROR_CHECK(i2c_master_transmit(i2c_dev_handle, cmd, sizeof(cmd), 100));
}

void sensor_update(void) {
  printf("sensor_update\n");
  float temp_c = 0.0f;
  uint8_t data[6];

  ESP_ERROR_CHECK(i2c_master_receive(i2c_dev_handle, data, sizeof(data), 100));

  uint16_t raw = ((data[0] << 8) | data[1]);

  temp_c = -45.0f + (175.0f * (float)raw / 65535.0f);
  State_SetSensor(temp_c * 1.8f + 32.0f, 0);
}

static void sensor_task(void *arg) {
  printf("sensor_task\n");
  char tx_buffer[32];

  while (1) {
    sensor_read();
    vTaskDelay(pdMS_TO_TICKS(20));

    sensor_update();

    if (State_SemCanTake()) {
      Sensor_t sensor;
      State_GetSensor(&sensor);

      float last_temp_value = sensor.last_temp_value;
      // uint32_t last_temp_timestamp = sensor.last_temp_timestamp;
      snprintf(tx_buffer, sizeof(tx_buffer), "%.2f", last_temp_value);
      printf("temp: %sF\n", tx_buffer);

      Server_t server;
      State_GetServer(&server);

      uint8_t connected = server.ble_connected_to_hub;
      uint16_t conn = server.ble_conn_handle;
      uint16_t handle = server.ble_val_handle;
      State_SemGive();

      if (connected) {
        struct os_mbuf *om =
            ble_hs_mbuf_from_flat(tx_buffer, strlen(tx_buffer));

        if (om != NULL) {
          int rc = ble_gatts_notify_custom(conn, handle, om);

          if (rc == 0) {
            printf("Notification pushed successfully: %s\n", tx_buffer);
          } else {
            printf("Failed to send notification; rc=%d\n", rc);
          }
        }
      } else {
        printf("Sensor updated, but no BLE client connected to notify.\n");
      }

    } else {
      printf("Failed to acquire mutex lock! Data skipped.\n");
    }

    vTaskDelay(pdMS_TO_TICKS(5000));
  }
}

// double check I2C works with this
esp_err_t Sensor_Init(void) {
  i2c_master_bus_handle_t i2c_bus_handle;
  State_GetI2CBus(&i2c_bus_handle);

  i2c_device_config_t sensor_i2c_cfg = {
      .dev_addr_length = I2C_ADDR_BIT_LEN_7,
      .device_address = SENSOR_I2C_ADDR,
      .scl_speed_hz = SENSOR_SCL_SPEED,
  };
  i2c_master_bus_add_device(i2c_bus_handle, &sensor_i2c_cfg, &i2c_dev_handle);

  xTaskCreate(sensor_task, "sensor_task", 3072, NULL, 3, NULL);

  return ESP_OK;
}