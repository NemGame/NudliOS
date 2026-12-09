#ifndef LIBS_SCREEN_H
#define LIBS_SCREEN_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../MAGIC.h"

typedef struct {
    uint32_t id;
    uint32_t width;
    uint32_t height;
    uint32_t pitch;      // Bytes per scanline
    uint32_t bpp;        // Bits per pixel
    void* framebuffer;   // Physical or virtual memory address
    bool active;
} ScreenDevice;

#include "PCI.h"


static ScreenDevice screens[MAX_SCREENS];
static uint32_t screen_count = 0;

static inline void register_screen(uint32_t width, uint32_t height, uint32_t pitch, uint32_t bpp, void* fb_addr) {
    if (screen_count >= MAX_SCREENS) return;
    screens[screen_count] = (ScreenDevice){
        .id = screen_count,
        .width = width,
        .height = height,
        .pitch = pitch,
        .bpp = bpp,
        .framebuffer = fb_addr,
        .active = true
    };
    screen_count++;
}

static inline ScreenDevice* get_active_screen(void) {
    for (uint32_t i = 0; i < screen_count; ++i) {
        if (screens[i].active) {
            return &screens[i];
        }
    }
    return NULL;
}

static inline bool set_active_screen(uint32_t id) {
    if (id >= screen_count) return false;
    bool screen_found = false;
    for (uint32_t i = 0; i < screen_count; ++i) {
        if (screens[i].id == id) {
            screen_found = true;
            screens[i].active = true;
        } else {
            screens[i].active = false;
        }
    }
    if (!screen_found && screen_count > 0) screens[0].active = true; // Default to first screen if id not found
    return screen_found;
}

// TODO: IMPLEMENT
void __discovered_screen(uint8_t bus, uint8_t slot, uint8_t func, uint16_t vendor_id, uint16_t device_id, PCI_Device* device) {

    // Check if the device is a graphics card based on vendor_id and device_id
    if (vendor_id == 0x1234 && device_id == 0x5678) {
        // Ask screen size and framebuffer address from the device's PCI configuration space
        device;
    }


    return;
    // Example: Check for a specific vendor/device ID for a graphics card
    if (vendor_id == 0x1234 && device_id == 0x5678) {
        // Assume this device provides framebuffer information
        void* fb_addr = (void*)0xA0000; // Example framebuffer address
        register_screen(640, 480, 640 * 2, 16, fb_addr);
    }
}

static inline void discover_screens(void) {  // TODO: IMPLEMENT
    return;
    /*
    PCI_Device* found_devices[MAX_PCI_BUSES * 32] = new(PCI_Device*, 1); // Allocate space for potential devices
    if (found_devices == NULL) return;
    uint32_t found_count = 0;
    scan_pci_bus(0, __discovered_screen, &found_devices, &found_count);
    */
}

#endif // LIBS_SCREEN_H