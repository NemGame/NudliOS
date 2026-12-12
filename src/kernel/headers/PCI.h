#ifndef LIBS_PCI_H
#define LIBS_PCI_H

#include <stdbool.h>
#include <stdint.h>
#include "../../MAGIC.h"

typedef struct {
    uint8_t bus;
    uint8_t slot;
    uint8_t func;
    uint8_t raw[64];
} PCI_Device;

static inline uint32_t pci_config_read32(uint8_t bus, uint8_t slot, uint8_t func, uint8_t offset);

static inline bool scan_pci_bus(int bus, void (*callback)(uint8_t bus, uint8_t slot, uint8_t func, uint16_t vendor_id, uint16_t device_id, PCI_Device* device), PCI_Device*** found_devices, uint32_t* found_count);

static inline PCI_Device** scan_all_pci_buses(uint32_t* device_count);

#endif