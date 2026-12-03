# luoOS 1.0 roadmap

## Stage 1 — kernel foundation
- [x] Dual-architecture project layout
- [x] Freestanding C kernel entry
- [x] x86_64 and AArch64 assembly entry stubs
- [x] UART/serial diagnostic consoles
- [ ] Official Limine protocol integration
- [ ] Correct firmware-specific memory/entry setup
- [ ] QEMU boot validation for x86_64 SeaBIOS
- [ ] QEMU boot validation for x86_64 UEFI
- [ ] QEMU boot validation for AArch64 UEFI
- [ ] Reproducible architecture-specific ISOs

## Stage 2 — kernel services
- Physical/virtual memory manager, exceptions, interrupts, timer, heap, scheduler

## Stage 3 — devices and storage
- Framebuffer, PCI/virtio, block devices, partition parsing, FAT filesystem

## Stage 4 — userland
- Syscall ABI, ELF loader, processes, init/service manager, shell

## Stage 5 — desktop and installer
- Graphics compositor, desktop shell, input drivers, safe USB/disk installer
