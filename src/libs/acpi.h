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

static unsigned int acpi_read_u32(const volatile unsigned char *data)
{
    return (unsigned int)data[0]
        | ((unsigned int)data[1] << 8)
        | ((unsigned int)data[2] << 16)
        | ((unsigned int)data[3] << 24);
}

static unsigned long long acpi_read_u64(const volatile unsigned char *data)
{
    unsigned long long value = 0;
    unsigned int i;

    for (i = 0; i < 8; ++i) {
        value |= (unsigned long long)data[i] << (i * 8);
    }
    return value;
}

static unsigned char acpi_checksum(const volatile unsigned char *data, unsigned int length)
{
    unsigned char sum = 0;
    unsigned int i;

    for (i = 0; i < length; ++i) {
        sum = (unsigned char)(sum + data[i]);
    }
    return sum;
}

static const volatile struct acpi_rsdp *acpi_find_rsdp_in_range(unsigned long start, unsigned long end)
{
    unsigned long address = (start + 15) & ~15UL;

    while (address + 20 <= end) {
        const volatile struct acpi_rsdp *rsdp =
            (const volatile struct acpi_rsdp *)address;

        if (rsdp->signature[0] == 'R'
            && rsdp->signature[1] == 'S'
            && rsdp->signature[2] == 'D'
            && rsdp->signature[3] == ' '
            && rsdp->signature[4] == 'P'
            && rsdp->signature[5] == 'T'
            && rsdp->signature[6] == 'R'
            && rsdp->signature[7] == ' '
            && acpi_checksum((const volatile unsigned char *)rsdp, 20) == 0) {
            if (rsdp->revision < 2) {
                return rsdp;
            }

            if (address + 36 <= end
                && rsdp->length >= 36
                && rsdp->length <= 4096
                && acpi_checksum((const volatile unsigned char *)rsdp, rsdp->length) == 0) {
                return rsdp;
            }
        }
        address += 16;
    }
    return 0;
}

static const volatile struct acpi_rsdp *acpi_find_rsdp(void)
{
    unsigned short ebda_segment = *(volatile unsigned short *)0x40e;
    unsigned long ebda_address = (unsigned long)ebda_segment << 4;
    const volatile struct acpi_rsdp *rsdp = 0;

    if (ebda_address >= 0x80000 && ebda_address < 0xa0000) {
        rsdp = acpi_find_rsdp_in_range(ebda_address, ebda_address + 1024);
    }
    if (rsdp == 0) {
        rsdp = acpi_find_rsdp_in_range(0xe0000, 0x100000);
    }
    return rsdp;
}

static const volatile struct acpi_sdt_header *acpi_get_sdt(unsigned long long address)
{
    const volatile struct acpi_sdt_header *table;

    if (address == 0 || address >= ACPI_PHYS_LIMIT) {
        return 0;
    }

    table = (const volatile struct acpi_sdt_header *)(unsigned long)address;
    if (table->length < sizeof(*table)
        || table->length > ACPI_MAX_TABLE_SIZE
        || address + table->length > ACPI_PHYS_LIMIT
        || acpi_checksum((const volatile unsigned char *)table, table->length) != 0) {
        return 0;
    }
    return table;
}

static const volatile struct acpi_sdt_header *acpi_find_table(const unsigned char signature[4])
{
    const volatile struct acpi_rsdp *rsdp = acpi_find_rsdp();
    const volatile struct acpi_sdt_header *root;
    unsigned long long root_address;
    unsigned int entry_size;
    unsigned int offset;
    int use_xsdt = 0;

    if (rsdp == 0) {
        return 0;
    }

    if (rsdp->revision >= 2 && rsdp->length >= 36 && rsdp->xsdt_address != 0) {
        root_address = rsdp->xsdt_address;
        entry_size = 8;
        use_xsdt = 1;
    } else {
        root_address = rsdp->rsdt_address;
        entry_size = 4;
    }

    root = acpi_get_sdt(root_address);
    if (root == 0
        || root->length < sizeof(*root)
        || (use_xsdt && !(root->signature[0] == 'X' && root->signature[1] == 'S'
            && root->signature[2] == 'D' && root->signature[3] == 'T'))
        || (!use_xsdt && !(root->signature[0] == 'R' && root->signature[1] == 'S'
            && root->signature[2] == 'D' && root->signature[3] == 'T'))) {
        return 0;
    }

    for (offset = sizeof(*root); offset + entry_size <= root->length; offset += entry_size) {
        unsigned long long address = use_xsdt
            ? acpi_read_u64((const volatile unsigned char *)root + offset)
            : acpi_read_u32((const volatile unsigned char *)root + offset);
        const volatile struct acpi_sdt_header *table = acpi_get_sdt(address);

        if (table != 0
            && table->signature[0] == signature[0]
            && table->signature[1] == signature[1]
            && table->signature[2] == signature[2]
            && table->signature[3] == signature[3]) {
            return table;
        }
    }
    return 0;
}

static int acpi_read_integer(const volatile unsigned char *aml, unsigned int length,
    unsigned int *offset, unsigned long long *value)
{
    unsigned int size;
    unsigned int i;

    if (*offset >= length) {
        return 0;
    }

    switch (aml[(*offset)++]) {
    case 0x00:
        *value = 0;
        return 1;
    case 0x01:
        *value = 1;
        return 1;
    case 0xff:
        *value = ~0ULL;
        return 1;
    case 0x0a:
        size = 1;
        break;
    case 0x0b:
        size = 2;
        break;
    case 0x0c:
        size = 4;
        break;
    case 0x0e:
        size = 8;
        break;
    default:
        return 0;
    }

    if (*offset + size > length) {
        return 0;
    }

    *value = 0;
    for (i = 0; i < size; ++i) {
        *value |= (unsigned long long)aml[(*offset)++] << (i * 8);
    }
    return 1;
}

static int acpi_find_s5_types(const volatile struct acpi_sdt_header *dsdt,
    unsigned char *sleep_type_a, unsigned char *sleep_type_b)
{
    const volatile unsigned char *aml = (const volatile unsigned char *)dsdt;
    unsigned int i;

    for (i = sizeof(*dsdt); i + 8 < dsdt->length; ++i) {
        unsigned int name_offset;
        unsigned int package_offset;
        unsigned int follow_bytes;
        unsigned int package_length;
        unsigned int element_offset;
        unsigned int element_count;
        unsigned long long value_a;
        unsigned long long value_b;

        if (aml[i] != 0x08) {
            continue;
        }

        name_offset = i + 1;
        if (aml[name_offset] == 0x5c) {
            ++name_offset;
        }
        if (name_offset + 4 >= dsdt->length
            || aml[name_offset] != '_'
            || aml[name_offset + 1] != 'S'
            || aml[name_offset + 2] != '5'
            || aml[name_offset + 3] != '_') {
            continue;
        }

        package_offset = name_offset + 4;
        if (aml[package_offset] != 0x12) {
            continue;
        }
        ++package_offset;

        follow_bytes = aml[package_offset] >> 6;
        if (follow_bytes > 3 || package_offset + follow_bytes >= dsdt->length) {
            continue;
        }

        package_length = aml[package_offset] & (follow_bytes == 0 ? 0x3f : 0x0f);
        for (i = 0; i < follow_bytes; ++i) {
            package_length |= (unsigned int)aml[package_offset + 1 + i] << (4 + 8 * i);
        }

        element_offset = package_offset + 1 + follow_bytes;
        if (element_offset >= dsdt->length) {
            return 0;
        }
        element_count = aml[element_offset++];
        if (element_count < 2
            || element_offset + package_length > dsdt->length
            || !acpi_read_integer(aml, dsdt->length, &element_offset, &value_a)
            || !acpi_read_integer(aml, dsdt->length, &element_offset, &value_b)) {
            return 0;
        }

        *sleep_type_a = (unsigned char)(value_a & 0x07);
        *sleep_type_b = (unsigned char)(value_b & 0x07);
        return 1;
    }
    return 0;
}

static unsigned short acpi_io_port(const volatile unsigned char *gas)
{
    unsigned long long address;

    if (gas[0] != 1) {
        return 0;
    }
    address = acpi_read_u64(gas + 4);
    return address != 0 && address <= 0xffff
        ? (unsigned short)address
        : 0;
}

static int acpi_power_off(void)
{
    const unsigned char fadt_signature[4] = { 'F', 'A', 'C', 'P' };
    const unsigned char dsdt_signature[4] = { 'D', 'S', 'D', 'T' };
    const volatile struct acpi_sdt_header *fadt = acpi_find_table(fadt_signature);
    const volatile struct acpi_sdt_header *dsdt;
    const volatile unsigned char *fadt_bytes;
    unsigned int fadt_length;
    unsigned long long dsdt_address;
    unsigned short pm1a_port;
    unsigned short pm1b_port;
    unsigned char sleep_type_a;
    unsigned char sleep_type_b;
    unsigned short control;

    if (fadt == 0) {
        return 0;
    }

    fadt_bytes = (const volatile unsigned char *)fadt;
    fadt_length = fadt->length;
    if (fadt_length < 90) {
        return 0;
    }

    pm1a_port = (unsigned short)acpi_read_u32(fadt_bytes + 64);
    pm1b_port = (unsigned short)acpi_read_u32(fadt_bytes + 68);
    if (pm1a_port == 0 && fadt_length >= 184) {
        pm1a_port = acpi_io_port(fadt_bytes + 172);
    }
    if (pm1b_port == 0 && fadt_length >= 196) {
        pm1b_port = acpi_io_port(fadt_bytes + 184);
    }
    if (pm1a_port == 0 || fadt_bytes[89] < 2) {
        return 0;
    }

    dsdt_address = acpi_read_u32(fadt_bytes + 40);
    if (fadt_length >= 148) {
        unsigned long long extended_dsdt = acpi_read_u64(fadt_bytes + 140);
        if (extended_dsdt != 0) {
            dsdt_address = extended_dsdt;
        }
    }

    dsdt = acpi_get_sdt(dsdt_address);
    if (dsdt == 0
        || dsdt->signature[0] != dsdt_signature[0]
        || dsdt->signature[1] != dsdt_signature[1]
        || dsdt->signature[2] != dsdt_signature[2]
        || dsdt->signature[3] != dsdt_signature[3]
        || !acpi_find_s5_types(dsdt, &sleep_type_a, &sleep_type_b)) {
        return 0;
    }

    if (pm1b_port != 0) {
        control = _asm_inw(pm1b_port);
        control = (unsigned short)((control & ~0x3c00) | ((sleep_type_b & 7) << 10) | 0x2000);
        _asm_outw(pm1b_port, control);
    }

    control = _asm_inw(pm1a_port);
    control = (unsigned short)((control & ~0x3c00) | ((sleep_type_a & 7) << 10) | 0x2000);
    _asm_outw(pm1a_port, control);
    return 1;
}

static bool is_power_connected(void) {
    // ACPI0003 is the ACPI device ID for the power source (AC adapter) on many systems.
    const unsigned char acpi_power_source_signature[4] = { 'A', 'C', 'P', 'I' };
    const volatile struct acpi_sdt_header *acpi_power_source_table = acpi_find_table(acpi_power_source_signature);
    if (acpi_power_source_table == 0) {
        return false;
    }
    return true;
}

#endif
