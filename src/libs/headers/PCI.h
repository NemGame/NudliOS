#ifndef LIBS_PCI_H
#define LIBS_PCI_H

#include <stdint.h>
#include "../../MAGIC.h"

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

extern PCI_Device pci_devices[MAX_PCI_BUSES * 32 * 8]; // Max 256 buses, 32 slots, 8 functions
extern uint32_t pci_device_count;

static inline uint32_t pci_config_read32(uint8_t bus, uint8_t slot, uint8_t func, uint8_t offset);

static inline void scan_pci_bus(int bus, void (*callback)(uint8_t bus, uint8_t slot, uint8_t func, uint16_t vendor_id, uint16_t device_id, PCI_Device* device), PCI_Device*** found_devices, uint32_t* found_count);

static inline PCI_Device** scan_all_pci_buses(uint32_t* device_count);

#endif