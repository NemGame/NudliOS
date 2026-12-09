#ifndef LIBS_BASIC_OUT_H
#define LIBS_BASIC_OUT_H

#include "../uart.h"

#include "screen.h"

#if defined(__x86_64__)
static void put_screen__x86_64(const char *str)
{
    ScreenDevice *screen = get_active_screen();
    if (screen == NULL) return;
    volatile unsigned short *video_memory = (volatile unsigned short *)screen->framebuffer;

    while (*str) {
        *video_memory++ = (unsigned short)(0x0f00 | (unsigned char)*str++);
    }
}
#endif

#if defined(__x86_64__)
static void put_screen(const char *str)
{
    static unsigned int cursor;
    ScreenDevice *screen = get_active_screen();
    if (screen == NULL) return;
    volatile unsigned short *video_memory = (volatile unsigned short *)screen->framebuffer;
    unsigned int cell_count = screen->width * screen->height;

    while (*str) {
        if (*str == '\n') {
            cursor = (cursor / screen->width + 1) * screen->width;
        } else {
            if (cursor >= cell_count) {
                cursor = 0;
            }
            video_memory[cursor++] = (unsigned short)(0x0f00 | (unsigned char)*str);
        }
        ++str;
    }
}
#elif defined(__aarch64__)
static void put_screen(const char *str) {
    put_uart(str);
}
#endif

static void put_screen_int(int value) {
    char buffer[12]; // Enough to hold -2147483648 and null terminator
    int is_negative = value < 0;
    unsigned int uvalue = is_negative ? -value : value;
    int i = 0;

    if (uvalue == 0) {
        buffer[i++] = '0';
    } else {
        while (uvalue > 0) {
            buffer[i++] = '0' + (uvalue % 10);
            uvalue /= 10;
        }
        if (is_negative) {
            buffer[i++] = '-';
        }
    }
    buffer[i] = '\0';

    // Reverse the string
    for (int j = 0; j < i / 2; ++j) {
        char temp = buffer[j];
        buffer[j] = buffer[i - j - 1];
        buffer[i - j - 1] = temp;
    }

    put_screen(buffer);
}

static void clear_screen(void)
{
    ScreenDevice *screen = get_active_screen();
    if (screen == NULL) return;
    volatile unsigned short *video_memory = (volatile unsigned short *)screen->framebuffer;
    for (unsigned int i = 0; i < screen->width * screen->height; ++i) {
        video_memory[i] = (unsigned short)(0x0f00 | ' ');
    }
}

#endif