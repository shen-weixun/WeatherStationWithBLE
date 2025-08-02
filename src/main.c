// ==========================
// File: main.c
// Role: All-in-one Sensor + Display + BLE, with Threads and Message Queue
// ==========================

#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include "sensor.h"
#include "display.h"
#include "ble.h"

LOG_MODULE_REGISTER(main);

#define STACK_SIZE 1024
#define PRIORITY 5

K_MSGQ_DEFINE(data_msgq, sizeof(char[64]), 10, 4);

void sensor_thread(void)
{
        float temp, hum, lux;
        char msg[64];

        while (1)
        {
                if (read_bme280_data(&temp, &hum) && read_bh1750_data(&lux))
                {
                        snprintf(msg, sizeof(msg), "%.2f,%.2f,%.2f", temp, hum, lux);
                        LOG_INF("Sensor read: Temp=%.2f C, Hum=%.2f %%, Lux=%.2f lx", temp, hum, lux);
                        k_msgq_put(&data_msgq, &msg, K_NO_WAIT);
                }
                k_sleep(K_SECONDS(1));
        }
}

void display_ble_thread(void)
{
        char msg[64];
        float temp, hum, lux;

        while (1)
        {
                if (k_msgq_get(&data_msgq, &msg, K_FOREVER) == 0)
                {
                        sscanf(msg, "%f,%f,%f", &temp, &hum, &lux);

                        display_clear();
                        int y = 0;
                        int scale = 1;
                        int line_height = scale * 8 + 2;

                        char t_line[20], h_line[20], l_line[20];
                        snprintf(t_line, sizeof(t_line), "T:%.2fC", temp);
                        snprintf(h_line, sizeof(h_line), "H:%.2f%%", hum);
                        snprintf(l_line, sizeof(l_line), "L:%.2flx", lux);

                        display_draw_text(t_line, 0, y, scale);
                        y += line_height;
                        display_draw_text(h_line, 0, y, scale);
                        y += line_height;
                        display_draw_text(l_line, 0, y, scale);

                        display_render();

                        ble_notify_temperature(temp);
                        ble_notify_humidity(hum);
                        ble_notify_light(lux);
                }
        }
}

K_THREAD_DEFINE(sensor_tid, STACK_SIZE, sensor_thread, NULL, NULL, NULL, PRIORITY, 0, 0);
K_THREAD_DEFINE(disp_ble_tid, STACK_SIZE, display_ble_thread, NULL, NULL, NULL, PRIORITY, 0, 0);

void main(void)
{
        if (!sensors_init())
        {
                LOG_ERR("Sensor init failed");
                return;
        }

        if (!display_init())
        {
                LOG_ERR("Display init failed");
                return;
        }

        if (!ble_init())
        {
                LOG_ERR("BLE init failed");
                return;
        }

        LOG_INF("System started: sensor, display, and BLE ready");
}
