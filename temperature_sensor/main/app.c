#include "app.h"

esp_err_t App_Init(void) {
  esp_err_t err = State_Init();
  if (err != ESP_OK) {
    return err;
  }
  printf("Post State Init\n");

  // esp_sleep_wakeup_cause_t wakeup_reason = esp_sleep_get_wakeup_causes();
  // if (wakeup_reason == ESP_SLEEP_WAKEUP_GPIO) {
  //   printf("System woke up from Deep Sleep via Power Button!\n");
  // } else {
  //   printf("Normal system Power-On Cold Boot.\n");
  // }

  err = Power_Init();
  if (err != ESP_OK) {
    return err;
  }
  printf("Post Power Init\n");

  err = Server_Init();
  if (err != ESP_OK) {
    return err;
  }
  printf("Post Server Init\n");

  err = Sensor_Init();
  if (err != ESP_OK) {
    return err;
  }
  printf("Post Sensor Init\n");

  return ESP_OK;
}
