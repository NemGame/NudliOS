#ifndef LIBS_BASIC_OUT_C
#define LIBS_BASIC_OUT_C

#include "../uart.h"

#include <stddef.h>

#include "../kernel.h"
#include "headers/screen.h"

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

static void put_screen_(const char *str, ScreenDevice *screen, volatile unsigned int *cursor) {
    if (screen == NULL) return;
    volatile unsigned short *video_memory = (volatile unsigned short *)screen->framebuffer;
    unsigned int cell_count = screen->width * screen->height;

    while (*str) {
        if (*str == '\n') {
            *cursor = (*cursor / screen->width + 1) * screen->width;
        } else {
            if (*cursor >= cell_count) {
                *cursor = 0;
            }
            video_memory[(*cursor)++] = (unsigned short)(0x0f00 | (unsigned char)*str);
        }
        ++str;
    }
}
static void put_screen(const char *str)
{
    put_screen_(str, get_active_screen(), &Kernel.cursor);
}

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

static void put_screen_ptr(void *ptr) {
    uintptr_t value = (uintptr_t)ptr;
    char buffer[19]; // Enough to hold "0x" + 16 hex digits + null terminator
    buffer[0] = '0';
    buffer[1] = 'x';
    for (int i = 0; i < 16; ++i) {
        int digit = (value >> (60 - i * 4)) & 0xF;
        buffer[2 + i] = (digit < 10) ? ('0' + digit) : ('a' + digit - 10);
    }
    buffer[18] = '\0';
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
    Kernel.cursor = 0;
}

#endif