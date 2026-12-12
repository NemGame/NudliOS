#include "kernel.h"

#include "MAGIC.h"

#include <stdbool.h>

#include "kernel/headers/_.h"

#include "kernel/bare.c"
#include "kernel/systeminfo.c"

#include "kernel/acpi.c"
#include "kernel/string.c"
#include "kernel/basic_out.c"
#include "kernel/screen.c"
#include "kernel/keyboard.c"
#include "kernel/basic_draw.c"
#include "kernel/heap.c"

#include "kernel/time.c"

#include "kernel/pre_initialization.c"

#include "kernel/test/heap.h"

#include "kernel/PCI.c"

void load_pci_devices() {
    uint32_t device_count = 0;
    PCI_Device** devices = scan_all_pci_buses(&device_count);
    if (devices == NULL) {
        put_screen("PCI scan failed: unable to allocate memory.\n");
        return;
    }

    PCI_Device* device_data = device_count == 0 ? NULL : new(PCI_Device, device_count);
    if (device_count != 0 && device_data == NULL) {
        for (uint32_t i = 0; i < device_count; i++) {
            kfree(devices[i]);
        }
        kfree(devices);
        put_screen("PCI scan failed: unable to allocate memory.\n");
        return;
    }

    for (uint32_t i = 0; i < device_count; i++) {
        device_data[i] = *devices[i];
        kfree(devices[i]);
    }
    kfree(devices);

    Kernel.pci_devices.data = device_data;
    Kernel.pci_devices.size = device_count;
    Kernel.pci_devices.capacity = device_count;
}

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
            basic_draw_screen_test(screen);
        }
    } else {
        put_screen("System is in low power mode. Skipping screen test.\n");
    }

    Kernel.cursor = (screen->height - 1) * screen->width;
    put_screen("NudliOS v" STRINGIFY(DEBUG_VERSION) " Build " STRINGIFY(DEBUG_BUILD_NUMBER) "\n\n");

    Kernel.cursor = screen->width * (Kernel.isInLowPowerMode ? 2 : 0);
    put_screen("Bootloader type: ");
    switch (Kernel.bootloader_type) {
        case MULTIBOOT1:
            put_screen("Multiboot 1 (");
            break;
        case MULTIBOOT2:
            put_screen("Multiboot 2 (");
            break;
        default:
            put_screen("Unknown (");
            break;
    }
    put_screen_ptr((void *)(uintptr_t)Kernel.bootloader_magic);
    put_screen(")\n");
    put_screen("Multiboot information structure address: ");
    put_screen_ptr((void*)Kernel.multiboot_information_struct_address);
    put_screen("\n");

    put_screen("CPU: ");
    put_screen(get_cpu_info());
    put_screen("\n");

    put_screen("Initializing heap...\n");
    heap_initialize();
    test_heap();

    put_screen("Scanning PCI devices...\n");
    load_pci_devices();

    put_screen("Initialization complete.\n");
}

void kernel_pre(uint32_t bootloader_magic, uint32_t multiboot_info_address) {
    Kernel.bootloader_type = (BootloaderType)bootloader_magic;
    Kernel.bootloader_magic = bootloader_magic;
    Kernel.multiboot_information_struct_address = multiboot_info_address;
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
        // put_screen(toHexString((int)keycode, buffer));
        // put_screen("\n");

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