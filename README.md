# luoOS 1.0

**An independent operating-system kernel project** targeting x86_64 and AArch64.

## Stage 1 — kernel bring-up

This repository starts the real freestanding kernel foundation. It is not a Linux
distribution or a browser-based desktop mockup.

### Target boot paths

| Architecture | Firmware / VM boot path |
|---|---|
| x86_64 | SeaBIOS (legacy BIOS) and UEFI |
| AArch64 | UEFI |
 
Limine is the planned boot protocol/bootloader. SeaBIOS is an x86 PC firmware;
ARM64 systems use their platform's UEFI firmware rather than SeaBIOS.

## Current status

- [x] Repository and dual-architecture source layout
- [x] Freestanding C kernel entry and architecture assembly stubs
- [x] Architecture-specific linker scripts
- [x] Serial/UART diagnostic output
- [ ] Integrate pinned official Limine headers and request structures
- [ ] Validate x86_64 SeaBIOS and UEFI boots in QEMU
- [ ] Validate AArch64 UEFI boot in QEMU
- [ ] Produce and test architecture-specific ISO images

**No bootable ISO is claimed yet.** The kernel must be connected to the exact
Limine protocol revision and tested in QEMU before a release is called bootable.

## Build environment

Use a Linux build host (Ubuntu recommended) with Clang/LLD and QEMU. See
[docs/BUILD.md](docs/BUILD.md). The first milestone is a reproducible kernel ELF
for each target; ISO packaging follows after protocol integration.

## Safety

Do not write experimental images to a real disk. Test in QEMU first. USB and
hard-disk installation will be implemented later with explicit disk selection,
confirmation, and recovery safeguards.
