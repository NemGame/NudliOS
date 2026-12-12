#ifndef LIBS_PRE_INITIALIZATION_C
#define LIBS_PRE_INITIALIZATION_C

#include "headers/bare.h"
#include "headers/basic_out.h"
#include "headers/basic_draw.h"
#include "headers/keyboard.h"

int wait_for_boot_f7_check() {
    int scancode = keyboard_try_read_scancode();
    switch (scancode) {
        case 0x41: return 1;  // F7
        case 0x1c: return 2;  // Enter
    }
    return 0;
}

void open_pre_initialization_screen() {
    clear_screen();
    ScreenDevice *screen = get_active_screen();
    Kernel.cursor = 0;
    put_screen("Press F7 within 3 seconds to enter low power mode.\n");
    put_screen("Press Enter to continue booting normally.\n");
    put_screen("\n");
    if (is_power_connected()) {
        put_screen("Power is connected.\n");
    } else {
        put_screen("Power is not connected.\n");
    }
    Kernel.cursor = (screen->height - 1) * screen->width;
    put_screen("NudliOS v" STRINGIFY(DEBUG_VERSION) " Build " STRINGIFY(DEBUG_BUILD_NUMBER) "\n\n");
    const int seconds = 3;
    int result = 0;
    for (int i = seconds; i > 0; --i) {
        Kernel.cursor = 16;
        put_screen_int(i);
        result = sleepc(100, wait_for_boot_f7_check);
        if (result) break;
    }
    Kernel.isInLowPowerMode = (result == 1);
    clear_screen();
}

#endif // LIBS_PRE_INITIALIZATION_C