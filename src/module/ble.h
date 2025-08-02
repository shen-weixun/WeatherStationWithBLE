#ifndef BLE_MODULE_H
#define BLE_MODULE_H

#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/bluetooth/conn.h>
#include <stdbool.h>

bool ble_init(void);
void ble_notify_temperature(float temp);
void ble_notify_humidity(float hum);
void ble_notify_light(float lux);

#endif // BLE_MODULE_H
