#include "uart.h"

#include "libs/bare.h"

#if defined(__x86_64__)
static void put_screen(const char *str)
{
    volatile unsigned short *video_memory = (volatile unsigned short *)0xb8000;

    while (*str) {
        *video_memory++ = (unsigned short)(0x0f00 | (unsigned char)*str++);
    }
}
#endif

void kernel_main(void)
{
#if defined(__x86_64__)
    put_screen("Hello world!");
#endif
    put_uart("Hello world!\n");

    for (;;) {
        // If page-down is pressed, restart the pc
        if (inb(0x60) == 0xe0) {
            outb(0x64, 0xfe);
        }
        // page up -> stop pc
        if (inb(0x60) == 0xe1) {
            outb(0x64, 0xf4);
        }
        // Wait for F12 to be pressed
        if (inb(0x60) == 0x58) {
            break;
        }
    }
}