#ifndef LIBS_KEYBOARD_H
#define LIBS_KEYBOARD_H

#include "bare.h"

static unsigned char keyboard_read_scancode(void);

static int keyboard_try_read_scancode(void);

static void keyboard_restart(void);

#endif // LIBS_KEYBOARD_H