#ifndef LIBS_ACPI_H
#define LIBS_ACPI_H

#include "bare.h"

#define ACPI_PHYS_LIMIT 0x40000000UL
#define ACPI_MAX_TABLE_SIZE 0x100000UL

struct acpi_rsdp {
    unsigned char signature[8];
    unsigned char checksum;
    unsigned char oem_id[6];
    unsigned char revision;
    unsigned int rsdt_address;
    unsigned int length;
    unsigned long long xsdt_address;
    unsigned char extended_checksum;
    unsigned char reserved[3];
} __attribute__((packed));

struct acpi_sdt_header {
    unsigned char signature[4];
    unsigned int length;
    unsigned char revision;
    unsigned char checksum;
    unsigned char oem_id[6];
    unsigned char oem_table_id[8];
    unsigned int oem_revision;
    unsigned int creator_id;
    unsigned int creator_revision;
} __attribute__((packed));

static unsigned int acpi_read_u32(const volatile unsigned char *data);
static unsigned long long acpi_read_u64(const volatile unsigned char *data);

static unsigned char acpi_checksum(const volatile unsigned char *data, unsigned int length);

static const volatile struct acpi_rsdp *acpi_find_rsdp_in_range(unsigned long start, unsigned long end);
static const volatile struct acpi_rsdp *acpi_find_rsdp(void);

static const volatile struct acpi_sdt_header *acpi_get_sdt(unsigned long long address);

static const volatile struct acpi_sdt_header *acpi_find_table(const unsigned char signature[4]);

static int acpi_read_integer(const volatile unsigned char *aml, unsigned int length,
    unsigned int *offset, unsigned long long *value);

static int acpi_find_s5_types(const volatile struct acpi_sdt_header *dsdt,
    unsigned char *sleep_type_a, unsigned char *sleep_type_b);

static unsigned short acpi_io_port(const volatile unsigned char *gas);

static int acpi_power_off(void);
static bool is_power_connected(void);

#endif
