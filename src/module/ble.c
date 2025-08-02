#include "ble.h"
#include <zephyr/bluetooth/gatt.h>
#include <zephyr/logging/log.h>
#include <stdio.h>
#include <string.h>

LOG_MODULE_REGISTER(ble_module, LOG_LEVEL_INF);

static char temperature_value[8];
static char humidity_value[8];
static char light_value[8];

static void bt_ready(int err)
{
    if (err)
    {
        LOG_ERR("Bluetooth init failed (err %d)", err);
        return;
    }
    LOG_INF("Bluetooth initialized");
    bt_le_adv_start(BT_LE_ADV_CONN_NAME, NULL, 0, NULL, 0);
}

/* GATT Service Declaration */
BT_GATT_SERVICE_DEFINE(ess_svc,
                       BT_GATT_PRIMARY_SERVICE(BT_UUID_ESS),
                       BT_GATT_CHARACTERISTIC(BT_UUID_TEMPERATURE,
                                              BT_GATT_CHRC_READ | BT_GATT_CHRC_NOTIFY,
                                              BT_GATT_PERM_READ, NULL, NULL, temperature_value),
                       BT_GATT_CCC(NULL, BT_GATT_PERM_READ | BT_GATT_PERM_WRITE),

                       BT_GATT_CHARACTERISTIC(BT_UUID_HUMIDITY,
                                              BT_GATT_CHRC_READ | BT_GATT_CHRC_NOTIFY,
                                              BT_GATT_PERM_READ, NULL, NULL, humidity_value),
                       BT_GATT_CCC(NULL, BT_GATT_PERM_READ | BT_GATT_PERM_WRITE),

                       BT_GATT_CHARACTERISTIC(BT_UUID_DECLARE_16(0x2AFB),
                                              BT_GATT_CHRC_READ | BT_GATT_CHRC_NOTIFY,
                                              BT_GATT_PERM_READ, NULL, NULL, light_value),
                       BT_GATT_CCC(NULL, BT_GATT_PERM_READ | BT_GATT_PERM_WRITE), );

bool ble_init(void)
{
    int err = bt_enable(bt_ready);
    if (err)
    {
        LOG_ERR("Bluetooth enable failed (err %d)", err);
        return false;
    }
    return true;
}

void ble_notify_temperature(float temp)
{
    snprintf(temperature_value, sizeof(temperature_value), "%.2f", temp);
    bt_gatt_notify(NULL, &ess_svc.attrs[1], temperature_value, strlen(temperature_value));
}

void ble_notify_humidity(float hum)
{
    snprintf(humidity_value, sizeof(humidity_value), "%.2f", hum);
    bt_gatt_notify(NULL, &ess_svc.attrs[4], humidity_value, strlen(humidity_value));
}

void ble_notify_light(float lux)
{
    snprintf(light_value, sizeof(light_value), "%.2f", lux);
    bt_gatt_notify(NULL, &ess_svc.attrs[7], light_value, strlen(light_value));
}
