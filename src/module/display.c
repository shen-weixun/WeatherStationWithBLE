#include "display.h"
#include <zephyr/drivers/display.h>
#include <zephyr/logging/log.h>
#include <string.h>

LOG_MODULE_REGISTER(display_module, LOG_LEVEL_INF);

#define DISPLAY_WIDTH 128
#define DISPLAY_HEIGHT 64
#define FRAMEBUFFER_SIZE (DISPLAY_WIDTH * DISPLAY_HEIGHT / 8)

static const struct device *display;
static uint8_t framebuffer[FRAMEBUFFER_SIZE];

static struct display_buffer_descriptor buf_desc = {
    .buf_size = sizeof(framebuffer),
    .width = DISPLAY_WIDTH,
    .height = DISPLAY_HEIGHT,
    .pitch = DISPLAY_WIDTH,
};

// 5x7 字型（支援常見字元）
static const uint8_t font_5x7[][5] = {
    [0] = {0x3E, 0x51, 0x49, 0x45, 0x3E},   // 0
    [1] = {0x00, 0x42, 0x7F, 0x40, 0x00},   // 1
    [2] = {0x62, 0x51, 0x49, 0x49, 0x46},   // 2
    [3] = {0x22, 0x49, 0x49, 0x49, 0x36},   // 3
    [4] = {0x18, 0x14, 0x12, 0x7F, 0x10},   // 4
    [5] = {0x2F, 0x49, 0x49, 0x49, 0x31},   // 5
    [6] = {0x3E, 0x49, 0x49, 0x49, 0x32},   // 6
    [7] = {0x01, 0x71, 0x09, 0x05, 0x03},   // 7
    [8] = {0x36, 0x49, 0x49, 0x49, 0x36},   // 8
    [9] = {0x26, 0x49, 0x49, 0x49, 0x3E},   // 9
    ['.'] = {0x00, 0x60, 0x60, 0x00, 0x00}, // .
    ['C'] = {0x3C, 0x42, 0x42, 0x42, 0x24}, // C
    ['%'] = {0x62, 0x64, 0x08, 0x13, 0x23}, // %
    ['T'] = {0x01, 0x01, 0x7F, 0x01, 0x01}, // T
    ['H'] = {0x7F, 0x08, 0x08, 0x08, 0x7F}, // H
    ['L'] = {0x7F, 0x40, 0x40, 0x40, 0x40}, // L
    ['x'] = {0x41, 0x36, 0x08, 0x36, 0x41}, // x
    [':'] = {0x00, 0x36, 0x36, 0x00, 0x00}, // :
};

static void set_pixel(int x, int y)
{
    if (x < 0 || x >= DISPLAY_WIDTH || y < 0 || y >= DISPLAY_HEIGHT)
        return;
    framebuffer[(y / 8) * DISPLAY_WIDTH + x] |= (1 << (y % 8));
}

static void draw_char(char c, int x, int y, int scale)
{
    const uint8_t *glyph = NULL;

    if (c >= '0' && c <= '9')
    {
        glyph = font_5x7[c - '0'];
    }
    else if ((int)c >= 0 && (int)c < sizeof(font_5x7) / sizeof(font_5x7[0]))
    {
        glyph = font_5x7[(int)c];
    }

    if (!glyph)
        return;

    for (int col = 0; col < 5; col++)
    {
        for (int row = 0; row < 7; row++)
        {
            if (glyph[col] & (1 << row))
            {
                for (int dx = 0; dx < scale; dx++)
                {
                    for (int dy = 0; dy < scale; dy++)
                    {
                        set_pixel(x + col * scale + dx, y + row * scale + dy);
                    }
                }
            }
        }
    }
}

bool display_init(void)
{
    display = DEVICE_DT_GET_ANY(solomon_ssd1306fb);

    if (!device_is_ready(display))
    {
        LOG_ERR("Display not ready");
        return false;
    }

    display_blanking_off(display);
    display_set_contrast(display, 0xFF);

    LOG_INF("Display initialized");
    return true;
}

void display_clear(void)
{
    memset(framebuffer, 0, sizeof(framebuffer));
}

void display_draw_text(const char *text, int x, int y, int scale)
{
    while (*text && x < DISPLAY_WIDTH - 5 * scale)
    {
        draw_char(*text++, x, y, scale);
        x += 6 * scale;
    }
}

void display_render(void)
{
    display_write(display, 0, 0, &buf_desc, framebuffer);
}
