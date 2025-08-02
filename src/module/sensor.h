#ifndef SENSOR_MODULE_H
#define SENSOR_MODULE_H

#include <zephyr/device.h>
#include <stdbool.h>

bool sensors_init(void);
bool read_bme280_data(float *temp, float *hum);
bool read_bh1750_data(float *lux);

#endif // SENSOR_MODULE_H
