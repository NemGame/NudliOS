#ifndef LIBS_TIME_C
#define LIBS_TIME_C

#include <stdint.h>
#include <stddef.h>

static inline void delay(unsigned int cycles) {
    volatile unsigned int start = 0;
    while (start < cycles) {
        start++;
    }
}

static uint16_t pit_read_counter(void)
{
    _asm_outb(0x43, 0x00);
    uint8_t low = _asm_inb(0x40);
    uint8_t high = _asm_inb(0x40);
    return (uint16_t)low | ((uint16_t)high << 8);
}

static int sleepc(unsigned int deciseconds, int (*condition)(void))
{
    // 300 tick is approximately 3 seconds
    // so 1 tick is approximately 10 milliseconds
    const uint16_t pit_divisor = 11932;
    _asm_outb(0x43, 0x34);
    _asm_outb(0x40, (uint8_t)pit_divisor);
    _asm_outb(0x40, (uint8_t)(pit_divisor >> 8));

    uint16_t previous_count = pit_read_counter();
    unsigned int elapsed_ticks = 0;
    while (elapsed_ticks < deciseconds) {
        int result = condition != NULL ? condition() : 0;
        if (result) return result;
        uint16_t current_count = pit_read_counter();
        if (current_count > previous_count) {
            ++elapsed_ticks;
        }
        previous_count = current_count;
    }
    return 0;
}
static void sleep(unsigned int deciseconds) {
    sleepc(deciseconds, NULL);
}

#endif // LIBS_TIME_C