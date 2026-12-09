#include "uart.h"

const unsigned int UART_BASE = 0x9000000;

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