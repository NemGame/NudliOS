CROSS_COMPILE ?= arm-none-eabi-
X86_64_CROSS_COMPILE ?= x86_64-elf-

SRC_DIR := ./src
OBJ_DIR := ./build/obj
BIN_DIR := ./build/bin
X86_64_OBJ_DIR := $(OBJ_DIR)/x86_64
X86_64_BIN_DIR := $(BIN_DIR)/x86_64

CC = $(CROSS_COMPILE)gcc
AS = $(CROSS_COMPILE)as
LD = $(CROSS_COMPILE)ld
OBJCOPY = $(CROSS_COMPILE)objcopy

X86_64_CC = $(X86_64_CROSS_COMPILE)gcc
X86_64_AS = $(X86_64_CROSS_COMPILE)as
X86_64_LD = $(X86_64_CROSS_COMPILE)ld

VERSION := $(shell tr -d '\r\n' < VERSION)
BUILD_NUMBER ?= $(shell tr -d '\r\n' < BUILD_NUMBER)

CFLAGS ?= -ffreestanding -O2
ASFLAGS ?=
LDFLAGS ?=
X86_64_CFLAGS ?= -m64 -O2 -ffreestanding -fno-stack-protector -fno-pic -fno-pie -fno-asynchronous-unwind-tables -fno-unwind-tables -mno-red-zone -DDEBUG_BUILD_NUMBER=$(BUILD_NUMBER) -DDEBUG_VERSION=$(VERSION)
X86_64_ASFLAGS ?=
X86_64_LDFLAGS ?= -m elf_x86_64 --build-id=none

.PHONY: all x86_64 clean

all: kernel.img

X86_64_KERNEL := $(X86_64_BIN_DIR)/kernel_v$(VERSION).elf

x86_64: $(X86_64_KERNEL)

HEADERS := $(SRC_DIR)/uart.h \
		   $(SRC_DIR)/libs/bare.h \
		   $(SRC_DIR)/libs/acpi.h \
		   $(SRC_DIR)/libs/keyboard.h \
		   $(SRC_DIR)/libs/basic_out.h \
		   $(SRC_DIR)/libs/basic_draw.h \
		   $(SRC_DIR)/libs/heap.h \
		   $(SRC_DIR)/libs/PCI.h \
		   $(SRC_DIR)/libs/screen.h \
		   $(SRC_DIR)/libs/string.h

kernel.o: $(SRC_DIR)/kernel.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

uart.o: $(SRC_DIR)/uart.c $(SRC_DIR)/uart.h
	$(CC) $(CFLAGS) -c $< -o $@

boot.o: $(SRC_DIR)/boot.s
	$(AS) $(ASFLAGS) -o $@ $<

kernel.elf: boot.o kernel.o uart.o $(SRC_DIR)/linker.ld
	$(LD) $(LDFLAGS) -T $(SRC_DIR)/linker.ld -o $@ boot.o kernel.o uart.o

kernel.img: kernel.elf
	$(OBJCOPY) -O binary $< $@

$(X86_64_OBJ_DIR) $(X86_64_BIN_DIR):
	mkdir -p $@

$(X86_64_OBJ_DIR)/kernel.o: $(SRC_DIR)/kernel.c $(HEADERS) | $(X86_64_OBJ_DIR)
	$(X86_64_CC) $(X86_64_CFLAGS) -c $< -o $@

$(X86_64_OBJ_DIR)/uart.o: $(SRC_DIR)/uart_x86_64.c $(SRC_DIR)/uart.h $(SRC_DIR)/libs/bare.h | $(X86_64_OBJ_DIR)
	$(X86_64_CC) $(X86_64_CFLAGS) -c $< -o $@

$(X86_64_OBJ_DIR)/boot.o: $(SRC_DIR)/boot_x86_64.s | $(X86_64_OBJ_DIR)
	$(X86_64_AS) $(X86_64_ASFLAGS) -o $@ $<

$(X86_64_KERNEL): $(X86_64_OBJ_DIR)/boot.o $(X86_64_OBJ_DIR)/kernel.o $(X86_64_OBJ_DIR)/uart.o $(SRC_DIR)/linker-x86_64.ld VERSION | $(X86_64_BIN_DIR)
	$(X86_64_LD) $(X86_64_LDFLAGS) -T $(SRC_DIR)/linker-x86_64.ld -o $@ $(filter %.o,$^)

clean:
	$(RM) boot.o kernel.o uart.o kernel.elf kernel.img boot-x86_64.o kernel-x86_64.o uart-x86_64.o kernel-x86_64.elf $(X86_64_OBJ_DIR)/boot.o $(X86_64_OBJ_DIR)/kernel.o $(X86_64_OBJ_DIR)/uart.o $(X86_64_BIN_DIR)/kernel.elf $(X86_64_KERNEL)