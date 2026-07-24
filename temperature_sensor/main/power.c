#include "power.h"
#include "driver/gpio.h"
#include "esp_adc/adc_oneshot.h"
#include "esp_err.h"
#include "esp_log.h"
#include "esp_sleep.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/projdefs.h"
#include "freertos/semphr.h"
#include "freertos/task.h"

static QueueHandle_t power_evt_queue = NULL;
void deep_sleep(void);

static void IRAM_ATTR power_isr_handler(void *arg) {
  uint32_t gpio_num = (uint32_t)arg;
  xQueueSendFromISR(power_evt_queue, &gpio_num, NULL);
}

static adc_oneshot_unit_handle_t adc_handle;
static float current_voltage;

static void battery_monitor_task(void *arg) {
  while (1) {
    if (adc_handle != NULL) {
      int raw_adc_value = 0;
      long long adc_accumulator = 0;

      for (int i = 0; i < 8; i++) {
        adc_oneshot_read(adc_handle, BATTERY_ADC_CH, &raw_adc_value);
        adc_accumulator += raw_adc_value;
      }

      float avg_raw = (float)adc_accumulator / 8.0f;
      float pin_v = (avg_raw / 4095.0f) * 3.3f;

      current_voltage = pin_v * 2.0f;
    }
    printf("bat: %.02f", current_voltage);
    vTaskDelay(pdMS_TO_TICKS(5000));
  }
}

static void sleep_button_task(void *arg) {
  uint32_t io_num;
  int64_t last_power_press = 0;

  while (1) {
    if (xQueueReceive(power_evt_queue, &io_num, portMAX_DELAY)) {
      int64_t current_time = esp_timer_get_time() / 1000;

      if (io_num == GPIO_POWER_BUTTON) {
        // Software debounce filter
        if ((current_time - last_power_press) > POWER_DEBOUNCE_TIME_MS) {
          // Double check if the button is physically held down (LOW)
          if (gpio_get_level(io_num) == 0) {
            last_power_press = current_time;
            deep_sleep();
          }
        }
      }
    }
  }
}

esp_err_t Power_Init(void) {
  // battery monitor
  adc_oneshot_unit_init_cfg_t init_config = {
      .unit_id = ADC_UNIT_1,
      .ulp_mode = ADC_ULP_MODE_DISABLE,
  };
  esp_err_t err = adc_oneshot_new_unit(&init_config, &adc_handle);
  if (err != ESP_OK) {
    return err;
  }

  adc_oneshot_chan_cfg_t chan_config = {
      .bitwidth = ADC_BITWIDTH_12,
      .atten = ADC_ATTEN_DB_12,
  };
  err = adc_oneshot_config_channel(adc_handle, BATTERY_ADC_CH, &chan_config);
  if (err != ESP_OK) {
    return err;
  }

  xTaskCreate(battery_monitor_task, "battery_monitor_task", 2048, NULL, 2,
              NULL);

  // deep sleep button
  gpio_config_t io_conf = {.pin_bit_mask = INPUT_PIN_MASK,
                           .mode = GPIO_MODE_INPUT,
                           .pull_up_en = GPIO_PULLUP_ENABLE,
                           .pull_down_en = GPIO_PULLDOWN_DISABLE,
                           .intr_type = GPIO_INTR_NEGEDGE};
  err = gpio_config(&io_conf);
  if (err != ESP_OK) {
    return err;
  }

  power_evt_queue = xQueueCreate(5, sizeof(uint32_t));
  xTaskCreate(sleep_button_task, "sleep_button_task", 3072, NULL, 12, NULL);

  err = gpio_install_isr_service(0);
  if (err != ESP_OK) {
    return err;
  }

  err = gpio_isr_handler_add(GPIO_POWER_BUTTON, power_isr_handler,
                             (void *)GPIO_POWER_BUTTON);
  return err;
}

void deep_sleep(void) {
  // 1. Stop BLE advertising and shut down the NimBLE host stack cleanly
  //   if (ble_gap_adv_active()) {
  //     ble_gap_adv_stop();
  //   }
  //   nimble_port_stop();
  //   nimble_port_deinit();

  // 2. Delete the I2C master bus to release the SDA/SCL pins into a neutral
  // state
  //   if (app.i2c_bus_handle != NULL) {
  //     i2c_del_master_bus(app.i2c_bus_handle);
  //   }

  //   vTaskDelay(pdMS_TO_TICKS(100)); // Allow logging prints to flush over
  //   UART

  // 3. Configure the low-power RTC system to look for a LOW signal on GPIO 1
  // (D1)
  //   esp_sleep_enable_gpio_wakeup();

  // 4. Drop current consumption down to microamps and power off the main core
  //   esp_deep_sleep_start();
}