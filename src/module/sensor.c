#include "sensor.h"
#include <zephyr/drivers/sensor.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(sensor_module, LOG_LEVEL_INF);

static const struct device *bme280;
static const struct device *bh1750;

bool sensors_init(void)
{
    bme280 = DEVICE_DT_GET_ANY(bosch_bme280);
    bh1750 = DEVICE_DT_GET_ANY(rohm_bh1750);

    if (!device_is_ready(bme280))
    {
        LOG_ERR("BME280 not ready");
        return false;
    }

    if (!device_is_ready(bh1750))
    {
        LOG_ERR("BH1750 not ready");
        return false;
    }

    LOG_INF("Sensors initialized");
    return true;
}

bool read_bme280_data(float *temp, float *hum)
{
    struct sensor_value temp_val, hum_val;

    if (sensor_sample_fetch(bme280) < 0 ||
        sensor_channel_get(bme280, SENSOR_CHAN_AMBIENT_TEMP, &temp_val) < 0 ||
        sensor_channel_get(bme280, SENSOR_CHAN_HUMIDITY, &hum_val) < 0)
    {
        LOG_ERR("Failed to read BME280 sensor data");
        return false;
    }

    if (temp)
    {
        *temp = temp_val.val1 + temp_val.val2 / 1000000.0f;
    }
    if (hum)
    {
        *hum = hum_val.val1 + hum_val.val2 / 1000000.0f;
    }

    return true;
}

bool read_bh1750_data(float *lux)
{
    struct sensor_value lux_val;

    if (sensor_sample_fetch(bh1750) < 0 ||
        sensor_channel_get(bh1750, SENSOR_CHAN_LIGHT, &lux_val) < 0)
    {
        LOG_ERR("Failed to read BH1750 sensor data");
        return false;
    }

    if (lux)
    {
        *lux = lux_val.val1 + lux_val.val2 / 1000000.0f;
    }

    return true;
}
