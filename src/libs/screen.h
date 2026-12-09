#ifndef LIBS_SCREEN_H
#define LIBS_SCREEN_H

#include "../uart.h"

#if defined(__x86_64__)
static void put_screen__x86_64(const char *str)
{
    volatile unsigned short *video_memory = (volatile unsigned short *)0xb8000;

    while (*str) {
        *video_memory++ = (unsigned short)(0x0f00 | (unsigned char)*str++);
    }
}
#endif

#if defined(__x86_64__)
void put_screen(const char *str)
{
    static unsigned int cursor;
    volatile unsigned short *video_memory = (volatile unsigned short *)0xb8000;

    while (*str) {
        if (*str == '\n') {
            cursor = (cursor / 80 + 1) * 80;
        } else {
            if (cursor >= 80 * 25) {
                cursor = 0;
            }
            video_memory[cursor++] = (unsigned short)(0x0f00 | (unsigned char)*str);
        }
        ++str;
    }
}
#elif defined(__aarch64__)
void put_screen(const char *str) {
    put_uart(str);
}
#endif

#endif // LIBS_SCREEN_H