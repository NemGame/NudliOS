#ifndef LIBS_PCI_C
#define LIBS_PCI_C

#include <stddef.h>
#include <stdint.h>

#include "headers/bare.h"
#include "headers/basic_out.h"

#include "headers/screen.h"
#include "headers/PCI.h"

static inline void put_screen(const char *str);
static inline void put_screen_int(int value);

PCI_Device pci_devices[MAX_PCI_BUSES * 32 * 8]; // Max 256 buses, 32 slots, 8 functions
uint32_t pci_device_count = 0;

static inline uint32_t pci_config_read32(uint8_t bus, uint8_t slot, uint8_t func, uint8_t offset) {
    uint32_t address = (uint32_t)(
        ((uint32_t)1 << 31)          | // Enable bit
        ((uint32_t)bus << 16)        | // Bus number (0)
        ((uint32_t)(slot & 0x1F) << 11) | // Device/Slot number (0-31)
        ((uint32_t)(func & 0x07) << 8)  | // Function number (0-7)
        (offset & 0xFC)                // Register offset (must be 4-byte aligned)
    );


    _asm_outl(0xCF8, address);
    return _asm_inl(0xCFC);
}

static inline void scan_pci_bus(int bus, void (*callback)(uint8_t bus, uint8_t slot, uint8_t func, uint16_t vendor_id, uint16_t device_id, PCI_Device* device), PCI_Device*** found_devices, uint32_t* found_count) {
    for (uint8_t slot = 0; slot < 32; slot++) {
        // Check function 0 first
        uint32_t reg0 = pci_config_read32(bus, slot, 0, 0x00);
        uint16_t vendor_id = reg0 & 0xFFFF;
        if (vendor_id == 0xFFFF) continue; // No device in this slot

        put_screen("Found device at bus ");
        put_screen_int(bus);
        put_screen(", slot ");
        put_screen_int(slot);
        put_screen(", func ");
        put_screen_int(0);
        put_screen("\n");

        PCI_Device* device = new(PCI_Device, 1);
        if (device == NULL) return;
        device->bus = bus;
        device->slot = slot;
        device->func = 0;

        // Load the configuration into the device (pointer to the PCI_Device struct)
        for (uint8_t offset = 0; offset < 64; offset += 4) {
            uint32_t value = pci_config_read32(bus, slot, 0, offset);
            *(uint32_t*)((uint8_t*)device + offset) = value;
        }
        (*found_devices)[*found_count] = device;
        (*found_count)++;
        callback(bus, slot, 0, vendor_id, 0, device);
    }
}

static inline PCI_Device** scan_all_pci_buses(uint32_t* device_count) {
    PCI_Device** found_devices = new(PCI_Device*, MAX_PCI_BUSES * 32 * 8);
    if (found_devices == NULL) return NULL;
    uint32_t found_count = 0;

    for (uint8_t bus = 0; bus < MAX_PCI_BUSES; bus++) {
        scan_pci_bus(bus, NULL, &found_devices, &found_count);
    }

    *device_count = found_count;
    return found_devices;
}

#endif