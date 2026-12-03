ARCH ?= x86_64
BUILD := build/$(ARCH)
CC := clang
LD := ld.lld
COMMON := -std=c11 -O2 -Wall -Wextra -Werror -ffreestanding -fno-builtin -fno-stack-protector -fno-pic -fno-pie -fno-asynchronous-unwind-tables -fno-unwind-tables -fno-common -Iinclude

ifeq ($(ARCH),x86_64)
TARGET := --target=x86_64-unknown-none-elf
ARCH_ASM := kernel/arch/x86_64/entry.S
ARCH_C := kernel/arch/x86_64/console.c
LINKER := linker/x86_64.ld
ARCH_FLAGS := -mcmodel=kernel -mno-red-zone -mno-mmx -mno-sse
else ifeq ($(ARCH),aarch64)
TARGET := --target=aarch64-unknown-none-elf
ARCH_ASM := kernel/arch/aarch64/entry.S
ARCH_C := kernel/arch/aarch64/console.c
LINKER := linker/aarch64.ld
ARCH_FLAGS := -march=armv8-a+nofp+nosimd -mcmodel=small
else
$(error ARCH must be x86_64 or aarch64)
endif

CFLAGS := $(COMMON) $(TARGET) $(ARCH_FLAGS)
OBJECTS := $(BUILD)/kernel.o $(BUILD)/limine.o $(BUILD)/console.o $(BUILD)/entry.o

.PHONY: all kernel iso clean
all: iso

kernel: $(BUILD)/kernel.elf

$(BUILD):
	mkdir -p $@

$(BUILD)/kernel.o: kernel/core/kernel.c include/limine.h include/luoos/console.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/limine.o: kernel/core/limine.c include/limine.h include/luoos/console.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/console.o: $(ARCH_C) include/luoos/console.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/entry.o: $(ARCH_ASM) | $(BUILD)
	$(CC) $(TARGET) $(ARCH_FLAGS) -c $< -o $@

$(BUILD)/kernel.elf: $(OBJECTS) $(LINKER)
	$(LD) -nostdlib -static -z max-page-size=0x1000 -z noexecstack -T $(LINKER) -o $@ $(OBJECTS)

iso:
	bash ./scripts/build-iso.sh $(ARCH)

clean:
	rm -rf build
