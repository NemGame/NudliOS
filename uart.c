#include "uart.h"

static const unsigned int UART_BASE = 0x101f1000;

static void uart_putc(char c)
{
    volatile unsigned int *uart = (unsigned int *)UART_BASE;
    while (*(uart + 6) & 0x20) {
    }
    *uart = (unsigned int)c;
}

void put_uart(const char *str)
{
    while (*str) {
        uart_putc(*str++);
    }
}