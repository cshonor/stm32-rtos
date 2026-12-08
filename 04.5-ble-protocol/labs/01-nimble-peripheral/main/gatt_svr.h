#ifndef GATT_SVR_H
#define GATT_SVR_H

#include <stdint.h>

struct ble_gatt_register_ctxt;
void gatt_svr_register_cb(struct ble_gatt_register_ctxt *ctxt, void *arg);
int gatt_svr_init(void);
uint16_t gatt_svr_telemetry_handle(void);

#endif
