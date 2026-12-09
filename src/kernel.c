#include "MAGIC.h"

#include "libs/bare.h"
#include "libs/acpi.h"
#include "libs/string.h"
#include "libs/basic_out.h"
#include "libs/screen.h"
#include "libs/keyboard.h"

void kernel_main(void)
{
    register_screen(80, 25, 80 * 2, 16, (void *)VIDEO_MEMORY_BASE);

    put_screen("Hello, World!\n");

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