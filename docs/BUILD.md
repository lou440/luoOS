# Build notes

## Host packages (Ubuntu)

```sh
sudo apt update
sudo apt install clang lld llvm make qemu-system-x86 qemu-system-arm   xorriso mtools git
```

## Build kernel ELF files

```sh
make ARCH=x86_64
make ARCH=aarch64
```

The outputs are `build/x86_64/kernel.elf` and `build/aarch64/kernel.elf`.
This is only a compiler/linker milestone, not proof of a bootable image.

## Firmware test plan

- x86_64 SeaBIOS: QEMU PC machine with SeaBIOS firmware.
- x86_64 UEFI: QEMU with OVMF firmware.
- AArch64 UEFI: QEMU `virt` machine with AArch64 EDK2/AAVMF firmware.

Before these tests can pass, integrate the official, pinned Limine protocol
headers and request structures, and create architecture-specific ISO images.
The current entry stubs are bring-up scaffolding and must not be advertised as
a finished Limine-compatible boot path.

Never test an experimental installer on a disk containing personal data.
