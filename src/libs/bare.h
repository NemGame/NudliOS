#ifndef LIBS_BARE_H
#define LIBS_BARE_H

#if defined(_MSC_VER)
#include <intrin.h>
#endif

#include <stdint.h>

static inline void _asm_outb(unsigned short port, unsigned char value)
{
#if defined(_MSC_VER)
    __outbyte(port, value);
#else
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
#endif
}

static inline unsigned char _asm_inb(unsigned short port)
{
#if defined(_MSC_VER)
    return __inbyte(port);
#else
    unsigned char value;
    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
#endif
}

static inline void _asm_outw(unsigned short port, unsigned short value)
{
#if defined(_MSC_VER)
    __outword(port, value);
#else
    __asm__ volatile ("outw %0, %1" : : "a"(value), "Nd"(port));
#endif
}

static inline unsigned short _asm_inw(unsigned short port)
{
#if defined(_MSC_VER)
    return __inword(port);
#else
    unsigned short value;
    __asm__ volatile ("inw %1, %0" : "=a"(value) : "Nd"(port));
    return value;
#endif
}

static inline void _asm_halt(void) {
    #if defined(_MSC_VER)
        __halt();
    #else
    __asm__ volatile ("hlt");
    #endif
}

static inline void _asm_pause(void) {
    #if defined(_MSC_VER)
        __pause();
    #else
    __asm__ volatile ("pause");
    #endif
}

static inline void _asm_outl(unsigned short port, unsigned int value) {
    #if defined(_MSC_VER)
        __outdword(port, value);
    #else
    __asm__ volatile ("outl %0, %1" : : "a"(value), "Nd"(port));
    #endif
}

static inline unsigned int _asm_inl(unsigned short port) {
    #if defined(_MSC_VER)
        return __indword(port);
    #else
    unsigned int value;
    __asm__ volatile ("inl %1, %0" : "=a"(value) : "Nd"(port));
    return value;
    #endif
}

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

static inline void scan_pci_bus(int bus, void (*callback)(uint8_t bus, uint8_t slot, uint8_t func, uint16_t vendor_id, uint16_t device_id)) {
    for (uint8_t slot = 0; slot < 32; slot++) {
        // Check function 0 first
        uint32_t reg0 = pci_config_read32(bus, slot, 0, 0x00);
        uint16_t vendor_id = reg0 & 0xFFFF;
        if (vendor_id == 0xFFFF) continue; // No device in this slot

        uint16_t device_id = (reg0 >> 16) & 0xFFFF;
        callback(bus, slot, 0, vendor_id, device_id);
        // Found device at 0:slot.0

        // Check Header Type (offset 0x0C, bits 23:16) to see if multi-function
        uint32_t reg3 = pci_config_read32(bus, slot, 0, 0x0C);
        uint8_t header_type = (reg3 >> 16) & 0xFF;

        if (header_type & 0x80) { // Bit 7 set = multi-function device
            for (uint8_t func = 1; func < 8; func++) {
                uint32_t f_reg0 = pci_config_read32(bus, slot, func, 0x00);
                if ((f_reg0 & 0xFFFF) != 0xFFFF) {
                    uint16_t f_vendor_id = f_reg0 & 0xFFFF;
                    uint16_t f_device_id = (f_reg0 >> 16) & 0xFFFF;
                    callback(bus, slot, func, f_vendor_id, f_device_id);
                }
            }
        }
    }
}

#endif // LIBS_BARE_H