#ifndef LIBS_PCI_C
#define LIBS_PCI_C

#include <stddef.h>
#include <stdint.h>

#include "headers/bare.h"
#include "headers/basic_out.h"

#include "headers/screen.h"
#include "headers/PCI.h"

#include "headerless/PCI_ids.c"

static inline void put_screen(const char *str);
static inline void put_screen_int(int value);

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

static inline const char* get_pci_device_name(uint16_t vendor_id, uint16_t device_id) {
    const pci_device_entry_t* entry = pci_lookup_name(vendor_id, device_id);
    return entry != NULL ? entry->device_name : "Unknown PCI device";
}

static inline bool scan_pci_bus(int bus, void (*callback)(uint8_t bus, uint8_t slot, uint8_t func, uint16_t vendor_id, uint16_t device_id, PCI_Device* device), PCI_Device*** found_devices, uint32_t* found_count) {
    if (bus < 0 || bus >= MAX_PCI_BUSES || found_devices == NULL || *found_devices == NULL || found_count == NULL) {
        return false;
    }

    uint8_t pci_bus = (uint8_t)bus;
    for (uint8_t slot = 0; slot < 32; slot++) {
        uint32_t function0_reg0 = pci_config_read32(pci_bus, slot, 0, 0x00);
        if ((function0_reg0 & 0xFFFF) == 0xFFFF) {
            continue;
        }

        uint32_t header_type = (pci_config_read32(pci_bus, slot, 0, 0x0C) >> 16) & 0xFF;
        uint8_t function_count = (header_type & 0x80) != 0 ? 8 : 1;
        for (uint8_t func = 0; func < function_count; func++) {
            uint32_t reg0 = func == 0 ? function0_reg0 : pci_config_read32(pci_bus, slot, func, 0x00);
            uint16_t vendor_id = (uint16_t)(reg0 & 0xFFFF);
            if (vendor_id == 0xFFFF) {
                continue;
            }
            // uint16_t device_id = (uint16_t)(reg0 >> 16);
            // const char* device_name = get_pci_device_name(vendor_id, device_id);
            // put_screen("Found device at bus ");
            // put_screen_int(pci_bus);
            // put_screen(", slot ");
            // put_screen_int(slot);
            // put_screen(", func ");
            // put_screen_int(func);
            // put_screen(": ");
            // put_screen(device_name);
            // put_screen("\n");

            PCI_Device* device = new(PCI_Device, 1);
            if (device == NULL) {
                return false;
            }
            device->bus = pci_bus;
            device->slot = slot;
            device->func = func;

            for (uint8_t offset = 0; offset < sizeof(device->raw); offset += 4) {
                uint32_t value = pci_config_read32(pci_bus, slot, func, offset);
                for (uint8_t byte = 0; byte < 4; byte++) {
                    device->raw[offset + byte] = (uint8_t)(value >> (byte * 8));
                }
            }

            (*found_devices)[*found_count] = device;
            (*found_count)++;
            if (callback != NULL) {
                callback(pci_bus, slot, func, vendor_id, (uint16_t)(reg0 >> 16), device);
            }
        }
    }
    return true;
}

static inline PCI_Device** scan_all_pci_buses(uint32_t* device_count) {
    if (device_count == NULL) {
        return NULL;
    }
    *device_count = 0;

    PCI_Device** found_devices = new(PCI_Device*, MAX_PCI_BUSES * 32 * 8);
    if (found_devices == NULL) return NULL;
    uint32_t found_count = 0;

    for (uint16_t bus = 0; bus < MAX_PCI_BUSES; bus++) {
        if (!scan_pci_bus(bus, NULL, &found_devices, &found_count)) {
            for (uint32_t i = 0; i < found_count; i++) {
                kfree(found_devices[i]);
            }
            kfree(found_devices);
            return NULL;
        }
    }

    *device_count = found_count;
    return found_devices;
}

#endif