#include "app.h"
#include "esp_err.h"

void app_main(void) {
  esp_err_t err = App_Init();
  ESP_ERROR_CHECK(err);
}
