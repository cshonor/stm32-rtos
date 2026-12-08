/* SPDX-License-Identifier: Apache-2.0
 * API sequence follows the ESP-IDF v6.1.1 NimBLE bleprph example.
 * Source: https://github.com/espressif/esp-idf/tree/v6.1.1/examples/bluetooth/nimble/bleprph
 */
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "esp_err.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "host/ble_hs.h"
#include "host/ble_uuid.h"
#include "nimble/nimble_port.h"
#include "nimble/nimble_port_freertos.h"
#include "nvs_flash.h"
#include "services/gap/ble_svc_gap.h"
#include "os/os_mbuf.h"

#include "gatt_svr.h"

/* ESP-IDF's NimBLE examples forward-declare this store initializer because
 * upstream NimBLE does not expose it in a public header. */
void ble_store_config_init(void);

extern volatile uint32_t g_telemetry;
extern volatile uint8_t g_led_state;

static const char *TAG = "ble_demo";
static uint8_t own_addr_type;
static uint16_t conn_handle = BLE_HS_CONN_HANDLE_NONE;
static volatile bool notify_enabled;

static void advertise(void);
static int gap_event(struct ble_gap_event *event, void *arg);

static void on_reset(int reason)
{
    ESP_LOGW(TAG, "NimBLE reset, reason=%d", reason);
}

static void print_addr(const uint8_t addr[6])
{
    ESP_LOGI(TAG, "%02x:%02x:%02x:%02x:%02x:%02x",
             addr[5], addr[4], addr[3], addr[2], addr[1], addr[0]);
}

static void advertise(void)
{
    struct ble_gap_adv_params params;
    struct ble_hs_adv_fields fields;
    static const ble_uuid128_t adv_uuids128[] = {
        BLE_UUID128_INIT(
            0xf0, 0xde, 0xbc, 0x9a, 0x78, 0x56, 0x34, 0x12,
            0x78, 0x56, 0x34, 0x12, 0x78, 0x56, 0x34, 0x12)
    };
    const char *name = "wzp-ble-sensor";
    int rc;

    memset(&fields, 0, sizeof(fields));
    fields.flags = BLE_HS_ADV_F_DISC_GEN | BLE_HS_ADV_F_BREDR_UNSUP;
    fields.name = (uint8_t *)name;
    fields.name_len = strlen(name);
    fields.name_is_complete = 1;
    fields.uuids128 = adv_uuids128;
    fields.num_uuids128 = 1;
    fields.uuids128_is_complete = 1;

    rc = ble_gap_adv_set_fields(&fields);
    if (rc != 0) {
        ESP_LOGE(TAG, "set adv fields failed: %d", rc);
        return;
    }

    memset(&params, 0, sizeof(params));
    params.conn_mode = BLE_GAP_CONN_MODE_UND;
    params.disc_mode = BLE_GAP_DISC_MODE_GEN;
    /* 160 * 0.625 ms = 100 ms. */
    params.itvl_min = 160;
    params.itvl_max = 160;

    rc = ble_gap_adv_start(own_addr_type, NULL, BLE_HS_FOREVER,
                           &params, gap_event, NULL);
    if (rc != 0) {
        ESP_LOGE(TAG, "adv start failed: %d", rc);
    } else {
        ESP_LOGI(TAG, "advertising as %s", name);
    }
}

static void on_sync(void)
{
    uint8_t addr[6] = {0};
    int rc = ble_hs_util_ensure_addr(0);
    if (rc != 0) {
        ESP_LOGE(TAG, "ensure address failed: %d", rc);
        return;
    }

    rc = ble_hs_id_infer_auto(0, &own_addr_type);
    if (rc != 0) {
        ESP_LOGE(TAG, "infer address type failed: %d", rc);
        return;
    }

    rc = ble_hs_id_copy_addr(own_addr_type, addr, NULL);
    if (rc == 0) {
        ESP_LOGI(TAG, "device address:");
        print_addr(addr);
    }
    advertise();
}

static int gap_event(struct ble_gap_event *event, void *arg)
{
    (void)arg;

    switch (event->type) {
    case BLE_GAP_EVENT_CONNECT:
        if (event->connect.status == 0) {
            conn_handle = event->connect.conn_handle;
            notify_enabled = false;
            ESP_LOGI(TAG, "connected, handle=%d", conn_handle);
        } else {
            ESP_LOGW(TAG, "connection failed, status=%d",
                     event->connect.status);
            advertise();
        }
        return 0;

    case BLE_GAP_EVENT_DISCONNECT:
        ESP_LOGW(TAG, "disconnected, reason=%d", event->disconnect.reason);
        conn_handle = BLE_HS_CONN_HANDLE_NONE;
        notify_enabled = false;
        advertise();
        return 0;

    case BLE_GAP_EVENT_SUBSCRIBE:
        if (event->subscribe.attr_handle == gatt_svr_telemetry_handle()) {
            notify_enabled = event->subscribe.cur_notify ||
                             event->subscribe.cur_indicate;
            ESP_LOGI(TAG,
                     "telemetry subscription: notify=%d indicate=%d enabled=%d",
                     event->subscribe.cur_notify,
                     event->subscribe.cur_indicate, notify_enabled);
        }
        return 0;

    case BLE_GAP_EVENT_MTU:
        ESP_LOGI(TAG, "MTU updated: channel=%d value=%d",
                 event->mtu.channel_id, event->mtu.value);
        return 0;

    case BLE_GAP_EVENT_ENC_CHANGE:
        ESP_LOGI(TAG, "encryption changed: status=%d",
                 event->enc_change.status);
        return 0;

    case BLE_GAP_EVENT_NOTIFY_TX:
        if (event->notify_tx.status != 0) {
            ESP_LOGW(TAG, "notify tx status=%d",
                     event->notify_tx.status);
        }
        return 0;

    default:
        return 0;
    }
}

static void host_task(void *param)
{
    (void)param;
    ESP_LOGI(TAG, "NimBLE host task started");
    nimble_port_run();
    nimble_port_freertos_deinit();
    vTaskDelete(NULL);
}

static void telemetry_task(void *param)
{
    TickType_t last_wake = xTaskGetTickCount();
    (void)param;

    for (;;) {
        vTaskDelayUntil(&last_wake, pdMS_TO_TICKS(1000));
        g_telemetry++;

        if (conn_handle == BLE_HS_CONN_HANDLE_NONE || !notify_enabled) {
            continue;
        }

        uint32_t value = g_telemetry;
        uint8_t payload[4] = {
            (uint8_t)(value & 0xffu),
            (uint8_t)((value >> 8) & 0xffu),
            (uint8_t)((value >> 16) & 0xffu),
            (uint8_t)((value >> 24) & 0xffu),
        };
        struct os_mbuf *om = os_msys_get_pkthdr(sizeof(payload), 0);
        if (om == NULL) {
            ESP_LOGW(TAG, "no mbuf for telemetry");
            continue;
        }
        if (os_mbuf_append(om, payload, sizeof(payload)) != 0) {
            os_mbuf_free_chain(om);
            continue;
        }

        int rc = ble_gatts_notify_custom(conn_handle,
                                         gatt_svr_telemetry_handle(), om);
        if (rc != 0) {
            ESP_LOGW(TAG, "notify failed: %d", rc);
        }
        /* ble_gatts_notify_custom() consumes om regardless of the result. */
    }
}

void app_main(void)
{
    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES ||
        err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        err = nvs_flash_init();
    }
    ESP_ERROR_CHECK(err);

    int rc = nimble_port_init();
    if (rc != ESP_OK) {
        ESP_LOGE(TAG, "nimble_port_init failed: %d", rc);
        return;
    }

    ble_hs_cfg.reset_cb = on_reset;
    ble_hs_cfg.sync_cb = on_sync;
    ble_hs_cfg.gatts_register_cb = gatt_svr_register_cb;
    ble_hs_cfg.store_status_cb = ble_store_util_status_rr;

    /* Bonding with Just Works (no MITM). This demo does not require pairing
     * for normal GATT access; it only stores keys if the peer pairs. */
    ble_hs_cfg.sm_bonding = 1;
    ble_hs_cfg.sm_mitm = 0;
    ble_hs_cfg.sm_sc = 1;
    ble_hs_cfg.sm_our_key_dist = BLE_SM_PAIR_KEY_DIST_ENC;
    ble_hs_cfg.sm_their_key_dist = BLE_SM_PAIR_KEY_DIST_ENC;

    rc = gatt_svr_init();
    if (rc != 0) {
        ESP_LOGE(TAG, "gatt_svr_init failed: %d", rc);
        return;
    }

    rc = ble_svc_gap_device_name_set("wzp-ble-sensor");
    if (rc != 0) {
        ESP_LOGE(TAG, "set device name failed: %d", rc);
        return;
    }

    ble_store_config_init();
    nimble_port_freertos_init(host_task);

    if (xTaskCreate(telemetry_task, "ble_telemetry", 3072, NULL, 5, NULL) != pdPASS) {
        ESP_LOGE(TAG, "failed to create telemetry task");
    }
}
