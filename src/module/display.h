#ifndef DISPLAY_MODULE_H
#define DISPLAY_MODULE_H

#include <zephyr/device.h>
#include <stdbool.h>

bool display_init(void);
void display_clear(void);
void display_draw_text(const char *text, int x, int y, int scale);
void display_render(void);

#endif // DISPLAY_MODULE_H
