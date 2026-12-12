#include "uart.h"

#include "kernel/headers/bare.h"
#include "kernel/bare.c"

#define COM1 0x3f8

static void uart_init(void)
{
    _asm_outb(COM1 + 1, 0x00);
    _asm_outb(COM1 + 3, 0x80);
    _asm_outb(COM1 + 0, 0x01);
    _asm_outb(COM1 + 1, 0x00);
    _asm_outb(COM1 + 3, 0x03);
    _asm_outb(COM1 + 2, 0xc7);
    _asm_outb(COM1 + 4, 0x0b);
}

void put_uart(const char *str)
{
    static int initialized;

    if (!initialized) {
        uart_init();
        initialized = 1;
    }

    while (*str) {
        while ((_asm_inb(COM1 + 5) & 0x20) == 0) {
        }
        _asm_outb(COM1, (unsigned char)*str++);
    }
}
