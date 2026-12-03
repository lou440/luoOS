ARCH ?= x86_64
BUILD := build/$(ARCH)
CC ?= clang
LD ?= ld.lld
COMMON := -std=c11 -O2 -Wall -Wextra -Werror -ffreestanding -fno-builtin -fno-stack-protector -fno-pic -fno-pie -Iinclude

ifeq ($(ARCH),x86_64)
TARGET := --target=x86_64-unknown-none-elf
ARCH_ASM := kernel/arch/x86_64/entry.S
ARCH_C := kernel/arch/x86_64/console.c
LINKER := linker/x86_64.ld
else ifeq ($(ARCH),aarch64)
TARGET := --target=aarch64-unknown-none-elf
ARCH_ASM := kernel/arch/aarch64/entry.S
ARCH_C := kernel/arch/aarch64/console.c
LINKER := linker/aarch64.ld
else
$(error ARCH must be x86_64 or aarch64)
endif

CFLAGS := $(COMMON) $(TARGET)
OBJECTS := $(BUILD)/kernel.o $(BUILD)/console.o $(BUILD)/entry.o

.PHONY: all clean
all: $(BUILD)/kernel.elf

$(BUILD):
	mkdir -p $@

$(BUILD)/kernel.o: kernel/core/kernel.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/console.o: $(ARCH_C) | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/entry.o: $(ARCH_ASM) | $(BUILD)
	$(CC) $(TARGET) -c $< -o $@

$(BUILD)/kernel.elf: $(OBJECTS) $(LINKER)
	$(LD) -nostdlib -static -z max-page-size=0x1000 -T $(LINKER) -o $@ $(OBJECTS)

clean:
	rm -rf build
