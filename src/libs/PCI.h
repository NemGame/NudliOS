#ifndef LIBS_PCI_H
#define LIBS_PCI_H

#include "bare.h"
#include "basic_out.h"

#include "screen.h"

static inline void put_screen(const char *str);
static inline void put_screen_int(int value);

typedef union PCI_Device {
    struct {
        uint8_t bus;
        uint8_t slot;
        uint8_t func;

        uint16_t* vendor_id;
        uint16_t* device_id;

        uint16_t* command;
        uint16_t* status;

        uint8_t* revision_id;
        uint8_t* class_code[3]; // 3 bytes: base class, sub-class, ?programming interface

        uint8_t* cache_line_size;
        uint8_t* latency_timer;
        uint8_t* header_type;
        uint8_t* BIST;

        uint8_t* base_address_registers[6]; // 6 BARs

        uint32_t* cardbus_cis_pointer;

        uint16_t* subsystem_vendor_id;
        uint16_t* subsystem_id;

        uint32_t* expansion_rom_base_address;

        uint8_t* capabilities_pointer;
        uint8_t* reserved_[3];

        uint8_t* interrupt_line;
        uint8_t* interrupt_pin;
        uint8_t* min_grant;
        uint8_t* max_latency;
    };
    struct {
        uint8_t header[3];
        uint8_t raw[64]; // Size of standard PCI configuration space
    };
} PCI_Device;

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



#endif