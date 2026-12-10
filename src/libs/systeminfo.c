#ifndef LIBS_SYSTEMINFO_C
#define LIBS_SYSTEMINFO_C

#include <stdint.h>
#include <stddef.h>

#include "headers/string.h"

void get_cpu_vendor(char vendor_out[13]) {
    uint32_t eax, ebx, ecx, edx;
    
    // Execute CPUID with EAX = 0
    __asm__ volatile (
        "cpuid"
        : "=a"(eax), "=b"(ebx), "=c"(ecx), "=d"(edx)
        : "a"(0)
    );

    // Copy the raw ASCII bytes directly from EBX, EDX, ECX
    uint32_t values[] = { ebx, edx, ecx };
    for (uint32_t i = 0; i < 3; ++i) {
        for (uint32_t byte = 0; byte < 4; ++byte) {
            vendor_out[i * 4 + byte] = (char)(values[i] >> (byte * 8));
        }
    }
    vendor_out[12] = '\0'; // Null-terminate the string
}

void get_cpu_family(uint32_t* family, uint32_t* model, uint32_t* stepping) {
    uint32_t eax, ebx, ecx, edx;

    // Execute CPUID with EAX = 1
    __asm__ volatile (
        "cpuid"
        : "=a"(eax), "=b"(ebx), "=c"(ecx), "=d"(edx)
        : "a"(1)
    );

    // Extract family, model, and stepping from EAX
    *stepping = eax & 0xF; // Bits 0-3
    *model = (eax >> 4) & 0xF; // Bits 4-7
    *family = (eax >> 8) & 0xF; // Bits 8-11

    // Extended family and model
    if (*family == 0xF) {
        *family += (eax >> 20) & 0xFF; // Bits 20-27
    }
    if (*family == 0x6 || *family == 0xF) {
        *model += ((eax >> 16) & 0xF) << 4; // Bits 16-19
    }
}

void get_cpu_brand(char brand_out[49]) {
    uint32_t eax, ebx, ecx, edx;

    // Execute CPUID with EAX = 0x80000002, 0x80000003, 0x80000004
    for (uint32_t i = 0; i < 3; ++i) {
        __asm__ volatile (
            "cpuid"
            : "=a"(eax), "=b"(ebx), "=c"(ecx), "=d"(edx)
            : "a"(0x80000002 + i)
        );

        // Copy the raw ASCII bytes directly from EAX, EBX, ECX, EDX
        uint32_t values[] = { eax, ebx, ecx, edx };
        for (uint32_t value = 0; value < 4; ++value) {
            for (uint32_t byte = 0; byte < 4; ++byte) {
                brand_out[i * 16 + value * 4 + byte] =
                    (char)(values[value] >> (byte * 8));
            }
        }
    }
    brand_out[48] = '\0'; // Null-terminate the string
}

char* get_cpu_info() {
    char vendor[13];
    char brand[49];
    char family_text[12];
    char model_text[12];
    char stepping_text[12];
    uint32_t family, model, stepping;

    get_cpu_vendor(vendor);
    get_cpu_family(&family, &model, &stepping);
    get_cpu_brand(brand);

    char* cpu_info_ptr = (char*)kmalloc(256);
    if (cpu_info_ptr == NULL) {
        return "Error: Unable to allocate memory for CPU info.";
    }
    toString(family, family_text);
    toString(model, model_text);
    toString(stepping, stepping_text);
    const char* cpu_info_parts[] = {
        "Vendor: ", vendor, ", Brand: ", brand, ", Family: ", family_text,
        ", Model: ", model_text, ", Stepping: ", stepping_text
    };
    char cpu_info[256];
    int cpu_info_length = 0;
    for (uint32_t part = 0; part < sizeof(cpu_info_parts) / sizeof(cpu_info_parts[0]); ++part) {
        for (int i = 0; cpu_info_parts[part][i] != '\0'; ++i) {
            cpu_info[cpu_info_length++] = cpu_info_parts[part][i];
        }
    }
    cpu_info[cpu_info_length] = '\0';
    int offset = 0;
    for (int i = 0; cpu_info[i] != '\0'; ++i) {
        cpu_info_ptr[offset++] = cpu_info[i];
    }
    cpu_info_ptr[offset] = '\0';

    return cpu_info_ptr;
}

// TODO: test
int get_cpu_cores() {
    uint32_t eax, ebx, ecx, edx;

    // Execute CPUID with EAX = 1
    __asm__ volatile (
        "cpuid"
        : "=a"(eax), "=b"(ebx), "=c"(ecx), "=d"(edx)
        : "a"(1)
    );

    // Extract the number of logical processors from EBX (bits 16-23)
    int logical_processors = (ebx >> 16) & 0xFF;

    return logical_processors;
}

int get_ram_bytes() {
    // GRUB provides the memory map in the multiboot information structure.
    
}

#endif // LIBS_SYSTEMINFO_C