#ifndef LIBS_TIME_H
#define LIBS_TIME_H

#include <stdint.h>

static inline void delay(unsigned int cycles);

static uint16_t pit_read_counter(void);

static int sleepc(unsigned int deciseconds, int (*condition)(void));

static void sleep(unsigned int deciseconds);

#endif // LIBS_TIME_H