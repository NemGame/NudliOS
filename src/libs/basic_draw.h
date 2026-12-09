#ifndef LIBS_BASIC_DRAW_H
#define LIBS_BASIC_DRAW_H


#include "screen.h"

static inline uint8_t color_to_vga(uint32_t color)
{
    uint8_t red = (uint8_t)(color >> 16);
    uint8_t green = (uint8_t)(color >> 8);
    uint8_t blue = (uint8_t)color;
    uint8_t vga_color = (red > 127 ? 4 : 0) |
                        (green > 127 ? 2 : 0) |
                        (blue > 127 ? 1 : 0);

    if (red > 191 || green > 191 || blue > 191) {
        vga_color |= 8;
    }

    return vga_color;
}

void draw_pixel(ScreenDevice* screen, int x, int y, uint32_t color) {
    if (screen == NULL || screen->framebuffer == NULL || x < 0 || y < 0 ||
        (uint32_t)x >= screen->width || (uint32_t)y >= screen->height) {
        return;
    }

    if (screen->framebuffer == (void *)(uintptr_t)VIDEO_MEMORY_BASE &&
        screen->bpp == 16 &&
        (uint64_t)screen->pitch >= (uint64_t)screen->width * sizeof(uint16_t)) {
        volatile uint16_t *cells = (volatile uint16_t *)screen->framebuffer;
        size_t row_stride = screen->pitch / sizeof(*cells);
        cells[(size_t)y * row_stride + (size_t)x] =
            (uint16_t)(((uint16_t)color_to_vga(color) << 8) | 0xdb);
    } else if (screen->bpp == 16 &&
               (uint64_t)screen->pitch >= (uint64_t)screen->width * sizeof(uint16_t)) {
        volatile uint16_t *pixel = (volatile uint16_t *)(
            (volatile uint8_t *)screen->framebuffer +
            (size_t)y * screen->pitch + (size_t)x * sizeof(*pixel));
        *pixel = (uint16_t)((((color >> 19) & 0x1f) << 11) |
                            (((color >> 10) & 0x3f) << 5) |
                            ((color >> 3) & 0x1f));
    } else if (screen->bpp == 32 &&
               (uint64_t)screen->pitch >= (uint64_t)screen->width * sizeof(uint32_t)) {
        volatile uint32_t *pixel = (volatile uint32_t *)(
            (volatile uint8_t *)screen->framebuffer +
            (size_t)y * screen->pitch + (size_t)x * sizeof(*pixel));
        *pixel = color;
    }
}

void draw_rectangle(ScreenDevice* screen, int x, int y, int width, int height, uint32_t color) {
    if (screen == NULL || width <= 0 || height <= 0) {
        return;
    }

    for (int j = 0; j < height; ++j) {
        for (int i = 0; i < width; ++i) {
            draw_pixel(screen, x + i, y + j, color);
        }
    }
}


#endif // LIBS_BASIC_DRAW_H