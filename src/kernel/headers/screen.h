#ifndef LIBS_SCREEN_H
#define LIBS_SCREEN_H

#include <stdint.h>
#include <stdbool.h>
#include "../../MAGIC.h"
#include "PCI.h"

typedef struct {
    uint32_t id;
    uint32_t width;
    uint32_t height;
    uint32_t pitch;      // Bytes per scanline
    uint32_t bpp;        // Bits per pixel
    void* framebuffer;   // Physical or virtual memory address
    bool active;
} ScreenDevice;

static ScreenDevice screens[MAX_SCREENS];
static uint32_t screen_count = 0;

static inline void register_screen(uint32_t width, uint32_t height, uint32_t pitch, uint32_t bpp, void* fb_addr);

static inline ScreenDevice* get_active_screen(void);

static inline bool set_active_screen(uint32_t id);

void __discovered_screen(uint8_t bus, uint8_t slot, uint8_t func, uint16_t vendor_id, uint16_t device_id, PCI_Device* device);

static inline void discover_screens(void);

#endif // LIBS_SCREEN_H