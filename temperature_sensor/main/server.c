#include "server.h"
#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/projdefs.h"
#include "freertos/semphr.h"
#include "freertos/task.h"
#include "host/ble_gatt.h"
#include "host/ble_hs.h"
#include "nimble/nimble_port.h"
#include "nimble/nimble_port_freertos.h"
#include "sensor.h"
#include "services/gap/ble_svc_gap.h"
#include "services/gatt/ble_svc_gatt.h"
#include "stdint.h"

static void ble_advertise(void);
static int ble_access_cb(uint16_t conn_handle, uint16_t attr_handle,
                         struct ble_gatt_access_ctxt *ctxt, void *arg);
static int ble_gap_event_cb(struct ble_gap_event *event, void *arg);
static void ble_stack_sync_cb(void);
static void ble_stack_reset_cb(int reason);

static uint8_t ble_connected_to_hub;
static uint16_t ble_conn_handle;
static uint16_t ble_val_handle;
static uint8_t ble_own_addr_type;

static const struct ble_gatt_svc_def gatt_svcs[] = {
    {.type = BLE_GATT_SVC_TYPE_PRIMARY,
     .uuid = BLE_UUID16_DECLARE(BLE_SVC_UUID),
     .characteristics =
         (struct ble_gatt_chr_def[]){
             {
                 .uuid = BLE_UUID16_DECLARE(BLE_CHAR_UUID),
                 .access_cb = ble_access_cb,
                 .flags = BLE_GATT_CHR_F_READ | BLE_GATT_CHR_F_WRITE |
                          BLE_GATT_CHR_F_NOTIFY,
                 .val_handle = &ble_val_handle,
             },
             {0}}},
    {0}};

void ble_host_task(void *arg) {
  nimble_port_run();
  nimble_port_freertos_deinit();
}

esp_err_t Server_Init(void) {
  esp_err_t err = nimble_port_init();
  if (err != ESP_OK) {
    return err;
  }

  ble_svc_gap_device_name_set(DEVICE_NAME);
  ble_svc_gap_init();
  ble_svc_gatt_init();

  err = ble_gatts_count_cfg(gatt_svcs);
  if (err != 0) {
    return err;
  }

  err = ble_gatts_add_svcs(gatt_svcs);
  if (err != 0) {
    return err;
  }
  if (err != 0) {
    return err;
  }

  ble_hs_cfg.reset_cb = ble_stack_reset_cb;
  ble_hs_cfg.sync_cb = ble_stack_sync_cb;
  ble_hs_cfg.store_status_cb = ble_store_util_status_rr;
  ble_hs_cfg.sm_bonding = 1;
  ble_hs_cfg.sm_our_key_dist = BLE_SM_PAIR_KEY_DIST_ENC;
  ble_hs_cfg.sm_their_key_dist = BLE_SM_PAIR_KEY_DIST_ENC;

  nimble_port_freertos_init(ble_host_task);

  return ESP_OK;
}

static void ble_advertise(void) {
  struct ble_hs_adv_fields adv_fields;

  memset(&adv_fields, 0, sizeof adv_fields);

  adv_fields.flags = BLE_HS_ADV_F_DISC_GEN | BLE_HS_ADV_F_BREDR_UNSUP;
  adv_fields.tx_pwr_lvl_is_present = 1;
  adv_fields.tx_pwr_lvl = BLE_HS_ADV_TX_PWR_LVL_AUTO;
  adv_fields.name = (uint8_t *)DEVICE_NAME;
  adv_fields.name_len = strlen(DEVICE_NAME);
  adv_fields.name_is_complete = 1;

  adv_fields.uuids16 = (ble_uuid16_t[]){BLE_UUID16_INIT(0x1811)};
  adv_fields.num_uuids16 = 1;
  adv_fields.uuids16_is_complete = 1;

  int err = ble_gap_adv_set_fields(&adv_fields);
  if (err != 0) {
    MODLOG_DFLT(ERROR, "error setting advertisement data; err=%d\n", err);
    return;
  }

  struct ble_gap_adv_params adv_params;

  memset(&adv_params, 0, sizeof adv_params);
  adv_params.conn_mode = BLE_GAP_CONN_MODE_UND;
  adv_params.disc_mode = BLE_GAP_DISC_MODE_GEN;

  err = ble_gap_adv_start(ble_own_addr_type, NULL, BLE_HS_FOREVER, &adv_params,
                          ble_gap_event_cb, NULL);
  if (err != 0) {
    MODLOG_DFLT(ERROR, "error enabling advertisement; err=%d\n", err);
    return;
  }
}

static int ble_access_cb(uint16_t conn_handle, uint16_t attr_handle,
                         struct ble_gatt_access_ctxt *ctxt, void *arg) {
  //   Server_t *server = (Server_t *)arg;

  char tx_buffer[32];

  switch (ctxt->op) {
  case BLE_GATT_ACCESS_OP_READ_CHR:

    // if (xSemaphoreTake(server->data_mutex, pdMS_TO_TICKS(50)) != pdTRUE) {
    //   return BLE_ATT_ERR_UNLIKELY;
    // }

    // snprintf(tx_buffer, sizeof(tx_buffer), "%.2f",
    // server->sensor->last_temp); xSemaphoreGive(server->data_mutex);
    // ESP_LOGI("", "temp: %s", tx_buffer);
    // os_mbuf_append(ctxt->om, tx_buffer, strlen(tx_buffer));

    return 0;

  case BLE_GATT_ACCESS_OP_WRITE_CHR:
    uint16_t len = OS_MBUF_PKTLEN(ctxt->om);
    if (len < sizeof(tx_buffer)) {
      ble_hs_mbuf_to_flat(ctxt->om, tx_buffer, len, NULL);
      tx_buffer[len] = '\0';
      return 0;
    }
    return BLE_ATT_ERR_INVALID_ATTR_VALUE_LEN;

  default:
    return BLE_ERR_UNSUPPORTED;
  }

  return BLE_ATT_ERR_UNLIKELY;
}

static int ble_gap_event_cb(struct ble_gap_event *event, void *arg) {
  switch (event->type) {
  case BLE_GAP_EVENT_CONNECT:
    if (event->connect.status == 0) {
      ble_connected_to_hub = 1;
      ble_conn_handle = event->connect.conn_handle;
    } else {
      ble_advertise();
    }
    return 0;

  case BLE_GAP_EVENT_DISCONNECT:
    ble_connected_to_hub = 0;
    ble_conn_handle = 0;
    ble_advertise();
    return 0;

  case BLE_GAP_EVENT_ADV_COMPLETE:
    ble_advertise();
    return 0;
  }
  return 0;
};

static void ble_stack_sync_cb(void) {
  ble_own_addr_type = BLE_OWN_ADDR_RANDOM;

  int err = ble_hs_id_infer_auto(0, &ble_own_addr_type);
  if (err != 0) {
    MODLOG_DFLT(ERROR, "error determining address type; err=%d\n", err);
    return;
  }

  uint8_t addr_val[6] = {0};
  err = ble_hs_id_copy_addr(ble_own_addr_type, addr_val, NULL);
  if (err != 0) {
    ESP_LOGI("", "Failed to copy address; err=%d", err);
    return;
  }

  ble_advertise();
}

static void ble_stack_reset_cb(int reason) {
  MODLOG_DFLT(ERROR, "Resetting state; reason=%d\n", reason);
}
