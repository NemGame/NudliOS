#include "uart.h"

#define COM1 0x3f8

static inline void outb(unsigned short port, unsigned char value)
{
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}

static inline unsigned char inb(unsigned short port)
{
    unsigned char value;
    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

static void uart_init(void)
{
    outb(COM1 + 1, 0x00);
    outb(COM1 + 3, 0x80);
    outb(COM1 + 0, 0x01);
    outb(COM1 + 1, 0x00);
    outb(COM1 + 3, 0x03);
    outb(COM1 + 2, 0xc7);
    outb(COM1 + 4, 0x0b);
}

void put_uart(const char *str)
{
    static int initialized;

    if (!initialized) {
        uart_init();
        initialized = 1;
    }

    while (*str) {
        while ((inb(COM1 + 5) & 0x20) == 0) {
        }
        outb(COM1, (unsigned char)*str++);
    }
}
