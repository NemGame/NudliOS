#define STRINGIFY_IMPL(value) #value
#define STRINGIFY(value) STRINGIFY_IMPL(value)
#include <stddef.h>
#include "libs/heap.h"
#define new(T, N) ((T*)kmalloc(sizeof(T) * (N)))

void memcpy(void* dest, const void* src, size_t n) {
    unsigned char* d = (unsigned char*)dest;
    const unsigned char* s = (const unsigned char*)src;
    for (size_t i = 0; i < n; ++i) {
        d[i] = s[i];
    }
}

#include "MAGIC.h"

#include <stdbool.h>

typedef struct {
    bool isInLowPowerMode;
    unsigned int cursor;
} _Kernel;

volatile static _Kernel Kernel = {
    .isInLowPowerMode = false
};

#include "libs/bare.h"
#include "libs/acpi.h"
#include "libs/string.h"
#include "libs/basic_out.h"
#include "libs/screen.h"
#include "libs/keyboard.h"
#include "libs/basic_draw.h"
#include "libs/heap.h"

#include "libs/time.h"

#include "libs/pre_initialization.h"

void initialize_system() {
    ScreenDevice *screen = get_active_screen();
    if (screen != NULL) {
        put_screen_("Screen initialized with ", screen, &Kernel.cursor);
        put_screen_int(screen->width);
        put_screen("x");
        put_screen_int(screen->height);
        put_screen(" resolution.\n");
    }
    open_pre_initialization_screen();

    if (!Kernel.isInLowPowerMode) {
        clear_screen();
        if (screen != NULL) {
            // draw_rectangle(screen,
            //                (int)(screen->width / 5),
            //                (int)(screen->height / 5),
            //                (int)(screen->width * 3 / 5),
            //                (int)(screen->height * 3 / 5),
            //                0xFF0000);
            basic_draw_screen_test(screen);
        }
    } else {
        put_screen("System is in low power mode. Skipping screen test.\n");
    }

    Kernel.cursor = (screen->height - 1) * screen->width;
    put_screen("NudliOS v" STRINGIFY(DEBUG_VERSION) " Build " STRINGIFY(DEBUG_BUILD_NUMBER) "\n\n");

    Kernel.cursor = screen->width * 2;
    put_screen("Initializing heap...\n");
    heap_initialize();

    put_screen("Initialization complete.\n");
}

void kernel_main(void)
{
    register_screen(80, 25, 80 * 2, 16, (void *)VIDEO_MEMORY_BASE);
    initialize_system();

    int extended = 0;
    int pause_bytes = 0;

    for (;;) {
        unsigned char scancode = keyboard_read_scancode();

        if (pause_bytes != 0)                     {               --pause_bytes;   continue; }
        if (scancode == 0xe1)                     { extended = 0; pause_bytes = 5; continue; }
        if (scancode == 0xe0)                     { extended = 1;                  continue; }
        if (scancode == 0xfa || scancode == 0xfe) { extended = 0;                  continue; }
        if ((scancode & 0x80) != 0)               { extended = 0;                  continue; }

        unsigned int keycode = (extended ? 0xe000 : 0) | scancode;
        extended = 0;

        char buffer[11];
        put_screen(toHexString((int)keycode, buffer));
        put_screen("\n");

        if (keycode == 0xe049) {  // PageUp
            put_screen("Powering off...\n");
            if (acpi_power_off()) {
                for (;;) {
                    _asm_halt();
                }
            }
            put_screen("ACPI shutdown unavailable\n");
        } else if (keycode == 0xe051) {  // PageDown
            put_screen("Restarting...\n");
            keyboard_restart();
        } else if (keycode == 0x58) {  // F12
            clear_screen();
        } else if (keycode == 0x02) {  // 1
            if (!set_active_screen(0)) {
                put_screen("Failed to activate screen 0\n");
            }
        } else if (keycode == 0x03) {  // 2
            if (!set_active_screen(1)) {
                put_screen("Failed to activate screen 1\n");
            }
        } else if (keycode == 0x04) {  // 3
            if (!set_active_screen(2)) {
                put_screen("Failed to activate screen 2\n");
            }
        } else if (keycode == 0x05) {  // 4
            if (!set_active_screen(3)) {
                put_screen("Failed to activate screen 3\n");
            }
        }
    }
}