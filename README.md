# luoOS 1.0

**An independent freestanding operating-system kernel project** targeting x86_64 and AArch64.

## Boot targets

| Architecture | Firmware | Bootloader |
|---|---|---|
| x86_64 | SeaBIOS (Legacy BIOS) | Limine |
| x86_64 | UEFI | Limine |
| AArch64 | UEFI | Limine |

SeaBIOS is an x86 PC firmware. ARM64 uses UEFI rather than SeaBIOS.

## Current implementation

- [x] Freestanding C kernel and architecture entry stubs
- [x] Official Limine protocol header vendored from Limine-Bootloader/limine-protocol
- [x] Limine base revision 6 and request delimiters
- [x] Firmware type, HHDM, memory map, framebuffer, and bootloader-info requests
- [x] Higher-half ELF layout and explicit segment permissions based on the official Limine C template
- [x] ISO build script using the official Limine v12.11.3 source release
- [x] GitHub Actions QEMU boot-test workflow for all three firmware paths
- [ ] Confirm successful build and boot in CI before declaring the images bootable

## Build

See [docs/BUILD.md](docs/BUILD.md).

```sh
make ARCH=x86_64 iso
make ARCH=aarch64 iso
```

Generated images are placed in `build/`.

**Status note:** source integration and automated test infrastructure are committed independently from test results. Do not treat an ISO as bootable until the QEMU workflow passes and its serial logs show the luoOS kernel handoff.

## Safety

Experimental images must be tested in QEMU first. USB and hard-disk installation will be implemented later with explicit disk selection, confirmation, and recovery safeguards.
