#include "main.h"
//
#include <stdint.h>
//
#include "esp_err.h"
#include "esp_log.h"
#include "nvs_flash.h"
//
#include "host/ble_gatt.h"
#include "host/ble_hs.h"
#include "nimble/nimble_port.h"
#include "nimble/nimble_port_freertos.h"
#include "services/gap/ble_svc_gap.h"
#include "services/gatt/ble_svc_gatt.h"
//
#include "ble.h"
#include "lcd_touch.h"
#include "lvgl.h"

static App_t app;

void app_main(void) {
  app.data_mutex = xSemaphoreCreateMutex();
  assert(app.data_mutex != NULL);

  esp_err_t err = nvs_flash_init();
  if (err == ESP_ERR_NVS_NO_FREE_PAGES ||
      err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
    ESP_ERROR_CHECK(nvs_flash_erase());
    err = nvs_flash_init();
  }
  ESP_ERROR_CHECK(err);

  BLE_Init();

  nimble_port_freertos_init(BLE_Host_Task);

  // 1. Run the encapsulated initialization
  LCD_Touch_Init(&app.lcd);

  // 2. Start the LVGL task on Core 1 (optional, keeps UI snappy)
  xTaskCreatePinnedToCore(LCD_Touch_Task, "LVGL Task", 4096, NULL, 5, NULL, 1);

  // 3. Create your UI components here
  lv_obj_t *label = lv_label_create(lv_scr_act());
  lv_label_set_text(label, "Hub Encapsulated!");
  lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);

  // Main loop can handle other logic (sensors, wifi, etc.)
  while (1) {
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}
