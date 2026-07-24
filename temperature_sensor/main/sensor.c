#include "sensor.h"
#include "driver/i2c_master.h"
#include "esp_err.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include <stdint.h>

static i2c_master_bus_handle_t i2c_bus_handle;
static i2c_master_dev_handle_t i2c_dev_handle;
static float last_temp;
static uint32_t last_timestamp;

TickType_t temp_poll_interval;

static void sensor_task(void *arg) {
  char tx_buffer[32];

  while (1) {
    // read_temp();
    uint32_t temp_last_read;
    vTaskDelay(pdMS_TO_TICKS(20));

    // update_temp();

    //     if (xSemaphoreTake(app.data_mutex, pdMS_TO_TICKS(50)) == pdTRUE) {
    //       snprintf(tx_buffer, sizeof(tx_buffer), "%.2f",
    //       app.sensor.last_temp); printf("temp: %sF\n", tx_buffer); uint8_t
    //       connected = app.server.ble_connected_to_hub; uint16_t conn =
    //       app.server.ble_conn_handle; uint16_t handle =
    //       app.server.ble_val_handle; xSemaphoreGive(app.server.data_mutex);

    //       if (connected) {
    //         struct os_mbuf *om =
    //             ble_hs_mbuf_from_flat(tx_buffer, strlen(tx_buffer));

    //         if (om != NULL) {
    //           int rc = ble_gatts_notify_custom(conn, handle, om);

    //           if (rc == 0) {
    //             printf("Notification pushed successfully: %s", tx_buffer);
    //           } else {
    //             printf("Failed to send notification; rc=%d", rc);
    //           }
    //         }
    //       } else {
    //         printf("Sensor updated, but no BLE client connected to
    //         notify.\n");
    //       }

    //     } else {
    //       printf("Failed to acquire mutex lock! Data skipped.\n");
    //     }

    //     vTaskDelay(pdMS_TO_TICKS(5000));
  }
}

esp_err_t Sensor_Init(void) {
  i2c_master_bus_config_t i2c_bus_cfg = {
      .clk_source = I2C_CLK_SRC_DEFAULT,
      .i2c_port = I2C_NUM_0,
      .sda_io_num = SENSOR_I2C_SDA_PIN,
      .scl_io_num = SENSOR_I2C_SCL_PIN,
      .glitch_ignore_cnt = 7,
      .flags.enable_internal_pullup = false,
  };
  esp_err_t err = i2c_new_master_bus(&i2c_bus_cfg, &i2c_bus_handle);
  if (err != ESP_OK) {
    return err;
  }

  i2c_device_config_t sensor_i2c_cfg = {
      .dev_addr_length = I2C_ADDR_BIT_LEN_7,
      .device_address = SENSOR_I2C_ADDR,
      .scl_speed_hz = SENSOR_SCL_SPEED,
  };
  i2c_master_bus_add_device(i2c_bus_handle, &sensor_i2c_cfg, &i2c_dev_handle);

  xTaskCreate(sensor_task, "sensor_task", 3072, NULL, 3, NULL);

  return ESP_OK;
}

void Sensor_Read(void) {
  uint8_t cmd[2] = {SENSOR_CMD_MEASURE_MSB, SENSOR_CMD_MEASURE_LSB};
  ESP_ERROR_CHECK(i2c_master_transmit(i2c_dev_handle, cmd, sizeof(cmd), 100));
}

void Sensor_Update(void) {
  float temp_c = 0.0f;
  uint8_t data[6];

  ESP_ERROR_CHECK(i2c_master_receive(i2c_dev_handle, data, sizeof(data), 100));

  uint16_t raw = ((data[0] << 8) | data[1]);

  temp_c = -45.0f + (175.0f * (float)raw / 65535.0f);
  last_temp = temp_c * 1.8f + 32.0f;
}