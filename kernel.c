#include "uart.h"

void kernel_main(void)
{
    put_uart("Hello world!\n");

    for (;;) {
    }
}