#ifndef LIBS_BASIC_OUT_H
#define LIBS_BASIC_OUT_H

#include "../../uart.h"

#include "screen.h"

#if defined(__x86_64__)
static void put_screen__x86_64(const char *str);
#endif

static void put_screen_(const char *str, ScreenDevice *screen, volatile unsigned int *cursor);

static void put_screen(const char *str);

static void put_screen_int(int value);

static void put_screen_ptr(void *ptr);

static void clear_screen(void);

#endif