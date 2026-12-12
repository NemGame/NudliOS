#ifndef LIBS_BASIC_DRAW_H
#define LIBS_BASIC_DRAW_H


#include "screen.h"

static inline uint8_t color_to_vga(uint32_t color);

void draw_pixel(ScreenDevice* screen, int x, int y, uint32_t color);

void draw_rectangle(ScreenDevice* screen, int x, int y, int width, int height, uint32_t color);

void draw_circle(ScreenDevice* screen, int centerX, int centerY, int radius, uint32_t color);

void draw_circle_fast(ScreenDevice* screen, int centerX, int centerY, int radius, uint32_t color);

void basic_draw_screen_test(ScreenDevice* screen);

#endif // LIBS_BASIC_DRAW_H