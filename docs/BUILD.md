# luoOS build and boot tests

## Host dependencies (Ubuntu)

```sh
sudo apt update
sudo apt install clang lld make git xorriso qemu-system-x86 qemu-system-arm ovmf qemu-efi-aarch64
```

The build fetches the official Limine binary branch `v12.x-binary` into `build/limine`.
Set `LIMINE_REF` to a reviewed Limine binary tag/branch if you want to pin a different release.

## Build kernels

```sh
make ARCH=x86_64 kernel
make ARCH=aarch64 kernel
```

Outputs:
- `build/x86_64/kernel.elf`
- `build/aarch64/kernel.elf`

The kernel embeds the official Limine protocol header from
`Limine-Bootloader/limine-protocol/include/limine.h`. The vendored header is
0BSD-licensed; its upstream Git blob at import was
`7fc9df9f358cf98f5f5a97e7c6daa5a9054df015`.

## Build ISO images

```sh
make ARCH=x86_64 iso
make ARCH=aarch64 iso
```

Outputs:
- `build/luoos-x86_64.iso` — hybrid SeaBIOS + x86_64 UEFI image
- `build/luoos-aarch64.iso` — AArch64 UEFI image

## Run QEMU manually

SeaBIOS:
```sh
qemu-system-x86_64 -machine q35 -m 512M -cdrom build/luoos-x86_64.iso -boot d -serial stdio
```

x86_64 UEFI (use the OVMF firmware installed by your distribution):
```sh
qemu-system-x86_64 -machine q35 -m 512M -drive if=pflash,format=raw,readonly=on,file=/path/to/OVMF_CODE.fd -cdrom build/luoos-x86_64.iso -serial stdio
```

AArch64 UEFI:
```sh
qemu-system-aarch64 -machine virt -cpu cortex-a72 -m 1G -bios /path/to/AAVMF_CODE.fd -cdrom build/luoos-aarch64.iso -serial stdio
```

## Automated validation

GitHub Actions workflow `.github/workflows/boot-tests.yml` builds the two ISO images
and checks the serial output from all three firmware paths. A successful ISO build
alone is not a successful boot test; inspect the workflow results and uploaded logs.

Never write experimental images to a physical disk containing personal data.
