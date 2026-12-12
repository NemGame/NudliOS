#ifndef LIBS_SYSTEMINFO_H
#define LIBS_SYSTEMINFO_H

#include <stdint.h>

#include "string.h"

void get_cpu_vendor(char vendor_out[13]);

void get_cpu_family(uint32_t* family, uint32_t* model, uint32_t* stepping);

void get_cpu_brand(char brand_out[49]);

char* get_cpu_info();

int get_cpu_cores();

int get_ram_bytes();

#endif // LIBS_SYSTEMINFO_H