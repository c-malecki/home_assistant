#include "app.h"
#include "esp_err.h"
#include "esp_sleep.h"
#include "freertos/FreeRTOS.h"
#include "freertos/projdefs.h"
#include "freertos/semphr.h"
#include "host/ble_hs.h"
#include "nvs_flash.h"
#include "power.h"
#include "sensor.h"
#include "server.h"
#include <stdio.h>

static SemaphoreHandle_t data_mutex;
static const char *TAG = "TEMP_TEST";

esp_err_t App_Init(void) {
  data_mutex = xSemaphoreCreateMutex();
  assert(data_mutex != NULL);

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

  // Clear application memory structure cleanly
  // memset(&app, 0, sizeof(App_t));

  esp_sleep_wakeup_cause_t wakeup_reason = esp_sleep_get_wakeup_causes();
  if (wakeup_reason == ESP_SLEEP_WAKEUP_GPIO) {
    printf("System woke up from Deep Sleep via Power Button!");
  } else {
    printf("Normal system Power-On Cold Boot.");
  }

  err = Power_Init();
  if (err != ESP_OK) {
    return err;
  }

  err = Server_Init();
  if (err != ESP_OK) {
    return err;
  }

  err = Sensor_Init();
  if (err != ESP_OK) {
    return err;
  }

  return ESP_OK;
}
