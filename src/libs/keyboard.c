#ifndef LIBS_KEYBOARD_C
#define LIBS_KEYBOARD_C

#include "headers/bare.h"

static unsigned char keyboard_read_scancode(void)
{
    unsigned char status;

    do {
        status = _asm_inb(0x64);
        if ((status & 0x01) == 0) {
            _asm_pause();
        }
    } while ((status & 0x01) == 0 || (status & 0x20) != 0);

    return _asm_inb(0x60);
}

static int keyboard_try_read_scancode(void)
{
    unsigned char status = _asm_inb(0x64);
    if ((status & 0x01) == 0 || (status & 0x20) != 0) {
        return -1;
    }

    return _asm_inb(0x60);
}

static void keyboard_restart(void)
{
    while ((_asm_inb(0x64) & 0x02) != 0) {
        _asm_pause();
    }

    _asm_outb(0x64, 0xfe);
    for (;;) {
        _asm_halt();
    }
}

#endif // LIBS_KEYBOARD_C