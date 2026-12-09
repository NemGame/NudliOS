CROSS_COMPILE ?= arm-none-eabi-
X86_64_CROSS_COMPILE ?= x86_64-elf-

SRC_DIR := .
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

CFLAGS ?= -ffreestanding -O2
ASFLAGS ?=
LDFLAGS ?=
X86_64_CFLAGS ?= -m64 -O2 -ffreestanding -fno-stack-protector -fno-pic -fno-pie -fno-asynchronous-unwind-tables -fno-unwind-tables -mno-red-zone
X86_64_ASFLAGS ?=
X86_64_LDFLAGS ?= -m elf_x86_64 --build-id=none

.PHONY: all x86_64 clean

all: kernel.img

x86_64: $(X86_64_BIN_DIR)/kernel.elf

kernel.o: kernel.c
	$(CC) $(CFLAGS) -c $< -o $@

uart.o: uart.c
	$(CC) $(CFLAGS) -c $< -o $@

boot.o: boot.s
	$(AS) $(ASFLAGS) -o $@ $<

kernel.elf: boot.o kernel.o uart.o linker.ld
	$(LD) $(LDFLAGS) -T linker.ld -o $@ boot.o kernel.o uart.o

kernel.img: kernel.elf
	$(OBJCOPY) -O binary $< $@

$(X86_64_OBJ_DIR) $(X86_64_BIN_DIR):
	mkdir -p $@

$(X86_64_OBJ_DIR)/kernel.o: kernel.c uart.h | $(X86_64_OBJ_DIR)
	$(X86_64_CC) $(X86_64_CFLAGS) -c $< -o $@

$(X86_64_OBJ_DIR)/uart.o: uart_x86_64.c uart.h | $(X86_64_OBJ_DIR)
	$(X86_64_CC) $(X86_64_CFLAGS) -c $< -o $@

$(X86_64_OBJ_DIR)/boot.o: boot_x86_64.s | $(X86_64_OBJ_DIR)
	$(X86_64_AS) $(X86_64_ASFLAGS) -o $@ $<

$(X86_64_BIN_DIR)/kernel.elf: $(X86_64_OBJ_DIR)/boot.o $(X86_64_OBJ_DIR)/kernel.o $(X86_64_OBJ_DIR)/uart.o linker-x86_64.ld | $(X86_64_BIN_DIR)
	$(X86_64_LD) $(X86_64_LDFLAGS) -T linker-x86_64.ld -o $@ $(filter %.o,$^)

clean:
	$(RM) boot.o kernel.o uart.o kernel.elf kernel.img boot-x86_64.o kernel-x86_64.o uart-x86_64.o kernel-x86_64.elf $(X86_64_OBJ_DIR)/boot.o $(X86_64_OBJ_DIR)/kernel.o $(X86_64_OBJ_DIR)/uart.o $(X86_64_BIN_DIR)/kernel.elf