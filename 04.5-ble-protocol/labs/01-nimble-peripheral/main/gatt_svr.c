/* SPDX-License-Identifier: Apache-2.0
 * API sequence follows the ESP-IDF v6.1.1 NimBLE bleprph example.
 * Source: https://github.com/espressif/esp-idf/tree/v6.1.1/examples/bluetooth/nimble/bleprph
 */
#include <string.h>

#include "esp_log.h"
#include "host/ble_hs.h"
#include "host/ble_uuid.h"
#include "services/gap/ble_svc_gap.h"
#include "services/gatt/ble_svc_gatt.h"

#include "gatt_svr.h"

/* Custom service: 12345678-1234-5678-1234-56789abcdef0
 * Characteristics use the same base with final bytes f1/f2/f3.
 * BLE_UUID128_INIT expects the UUID in little-endian byte order.
 */
static const ble_uuid128_t svc_uuid = BLE_UUID128_INIT(
    0xf0, 0xde, 0xbc, 0x9a, 0x78, 0x56, 0x34, 0x12,
    0x78, 0x56, 0x34, 0x12, 0x78, 0x56, 0x34, 0x12);

static const ble_uuid128_t cmd_uuid = BLE_UUID128_INIT(
    0xf1, 0xde, 0xbc, 0x9a, 0x78, 0x56, 0x34, 0x12,
    0x78, 0x56, 0x34, 0x12, 0x78, 0x56, 0x34, 0x12);

static const ble_uuid128_t telemetry_uuid = BLE_UUID128_INIT(
    0xf2, 0xde, 0xbc, 0x9a, 0x78, 0x56, 0x34, 0x12,
    0x78, 0x56, 0x34, 0x12, 0x78, 0x56, 0x34, 0x12);

static const ble_uuid128_t state_uuid = BLE_UUID128_INIT(
    0xf3, 0xde, 0xbc, 0x9a, 0x78, 0x56, 0x34, 0x12,
    0x78, 0x56, 0x34, 0x12, 0x78, 0x56, 0x34, 0x12);

static uint16_t cmd_handle;
static uint16_t telemetry_handle;
static uint16_t state_handle;

volatile uint32_t g_telemetry;
volatile uint8_t g_led_state;

static int gatt_access(uint16_t conn_handle, uint16_t attr_handle,
                       struct ble_gatt_access_ctxt *ctxt, void *arg);

static const struct ble_gatt_svc_def services[] = {
    {
        .type = BLE_GATT_SVC_TYPE_PRIMARY,
        .uuid = &svc_uuid.u,
        .characteristics = (struct ble_gatt_chr_def[]) {
            {
                .uuid = &cmd_uuid.u,
                .access_cb = gatt_access,
                .flags = BLE_GATT_CHR_F_WRITE | BLE_GATT_CHR_F_WRITE_NO_RSP,
                .val_handle = &cmd_handle,
            },
            {
                .uuid = &telemetry_uuid.u,
                .access_cb = gatt_access,
                .flags = BLE_GATT_CHR_F_READ | BLE_GATT_CHR_F_NOTIFY,
                .val_handle = &telemetry_handle,
            },
            {
                .uuid = &state_uuid.u,
                .access_cb = gatt_access,
                .flags = BLE_GATT_CHR_F_READ,
                .val_handle = &state_handle,
            },
            { 0 },
        },
    },
    { 0 },
};

static int append_telemetry(struct os_mbuf *om)
{
    uint32_t value = g_telemetry;
    uint8_t payload[4] = {
        (uint8_t)(value & 0xffu),
        (uint8_t)((value >> 8) & 0xffu),
        (uint8_t)((value >> 16) & 0xffu),
        (uint8_t)((value >> 24) & 0xffu),
    };
    int rc = os_mbuf_append(om, payload, sizeof(payload));
    return rc == 0 ? 0 : BLE_ATT_ERR_INSUFFICIENT_RES;
}

static int gatt_access(uint16_t conn_handle, uint16_t attr_handle,
                       struct ble_gatt_access_ctxt *ctxt, void *arg)
{
    (void)conn_handle;
    (void)arg;

    switch (ctxt->op) {
    case BLE_GATT_ACCESS_OP_READ_CHR:
        if (attr_handle == telemetry_handle) {
            return append_telemetry(ctxt->om);
        }
        if (attr_handle == state_handle) {
            int rc = os_mbuf_append(ctxt->om, (const void *)&g_led_state,
                                    sizeof(g_led_state));
            return rc == 0 ? 0 : BLE_ATT_ERR_INSUFFICIENT_RES;
        }
        break;

    case BLE_GATT_ACCESS_OP_WRITE_CHR:
        if (attr_handle == cmd_handle) {
            uint8_t value;
            uint16_t len = 0;
            int rc = ble_hs_mbuf_to_flat(ctxt->om, &value, sizeof(value), &len);
            if (rc != 0) {
                return BLE_ATT_ERR_UNLIKELY;
            }
            if (len != sizeof(value)) {
                return BLE_ATT_ERR_INVALID_ATTR_VALUE_LEN;
            }
            g_led_state = value & 0x01u;
            return 0;
        }
        break;

    default:
        break;
    }

    return BLE_ATT_ERR_UNLIKELY;
}

void gatt_svr_register_cb(struct ble_gatt_register_ctxt *ctxt, void *arg)
{
    (void)ctxt;
    (void)arg;
    /* Logging every registration is useful when learning handle allocation. */
    ESP_LOGI("gatt", "GATT registration event");
}

int gatt_svr_init(void)
{
    int rc;

    rc = ble_svc_gap_init();
    if (rc != 0) {
        return rc;
    }
    rc = ble_svc_gatt_init();
    if (rc != 0) {
        return rc;
    }

    rc = ble_gatts_count_cfg(services);
    if (rc != 0) {
        return rc;
    }
    return ble_gatts_add_svcs(services);
}

uint16_t gatt_svr_telemetry_handle(void)
{
    return telemetry_handle;
}
