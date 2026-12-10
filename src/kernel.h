#ifndef KERNEL_H
#define KERNEL_H

#define STRINGIFY_IMPL(value) #value
#define STRINGIFY(value) STRINGIFY_IMPL(value)
#include "libs/headers/heap.h"
#define new(T, N) ((T*)kmalloc(sizeof(T) * (N)))

void memcpy(void* dest, const void* src, size_t n);

#include "MAGIC.h"
#include "libs/headers/PCI.h"

typedef enum {
    MULTIBOOT1 = MULTIBOOT1_ID,
    MULTIBOOT2 = MULTIBOOT2_ID,
    UNKNOWN_BOOTLOADER
} BootloaderType;

typedef struct {
    bool isInLowPowerMode;
    unsigned int cursor;
    unsigned int cursorMax;
    uintptr_t multiboot_information_struct_address;
    BootloaderType bootloader_type;
    uint32_t bootloader_magic;
    PCI_Device pci_devices[MAX_PCI_BUSES * 32 * 8]; // 256 buses, 32 devices per bus, 8 functions per device
    uint32_t pci_device_count;
} _Kernel;

volatile static _Kernel Kernel = {
    .isInLowPowerMode = false,
    .bootloader_type = UNKNOWN_BOOTLOADER,
};

void initialize_system();

void kernel_pre(uint32_t bootloader_magic, uint32_t multiboot_info_address);

void kernel_main(void);

#endif  // KERNEL_H