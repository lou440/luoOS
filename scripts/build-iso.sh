#!/usr/bin/env bash
set -euo pipefail

ARCH="${1:-x86_64}"
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT"

case "$ARCH" in
  x86_64|aarch64) ;;
  *) echo "ARCH must be x86_64 or aarch64" >&2; exit 2 ;;
esac

# Pin the upstream bootloader to an immutable release tag.
LIMINE_VERSION="${LIMINE_VERSION:-v12.11.3}"
LIMINE_DIR="$ROOT/build/limine"
LIMINE_BIN="$LIMINE_DIR/bin"

if [[ ! -d "$LIMINE_DIR/.git" ]]; then
  mkdir -p "$ROOT/build"
  git clone --depth=1 --branch "$LIMINE_VERSION" https://github.com/Limine-Bootloader/Limine.git "$LIMINE_DIR"
fi

# Build official BIOS, x86_64 UEFI and AArch64 UEFI ports plus their CD images.
if [[ ! -x "$LIMINE_BIN/limine" || ! -f "$LIMINE_BIN/limine-uefi-cd.bin" ]]; then
  cd "$LIMINE_DIR"
  ./bootstrap
  # Ubuntu ships LLVM's cross-binutils under versioned names (for example
  # llvm-objcopy-21); resolve them explicitly for Limine's cross build.
  find_llvm_tool() {
    command -v "$1" 2>/dev/null || find /usr/bin -maxdepth 1 -name "$2" -print | sort -V | tail -n1
  }
  export OBJCOPY_FOR_TARGET="$(find_llvm_tool llvm-objcopy 'llvm-objcopy-*')"
  export OBJDUMP_FOR_TARGET="$(find_llvm_tool llvm-objdump 'llvm-objdump-*')"
  export READELF_FOR_TARGET="$(find_llvm_tool llvm-readelf 'llvm-readelf-*')"
  test -n "$OBJCOPY_FOR_TARGET" && test -n "$OBJDUMP_FOR_TARGET" && test -n "$READELF_FOR_TARGET"
  ./configure --enable-bios --enable-bios-cd --enable-uefi-x86-64 --enable-uefi-aarch64 --enable-uefi-cd
  make -j2
  cd "$ROOT"
fi

make ARCH="$ARCH" kernel

ISO_ROOT="$ROOT/build/iso-root-$ARCH"
ISO="$ROOT/build/luoos-$ARCH.iso"
rm -rf "$ISO_ROOT"
mkdir -p "$ISO_ROOT/boot/limine" "$ISO_ROOT/EFI/BOOT"
cp "build/$ARCH/kernel.elf" "$ISO_ROOT/boot/luoos.elf"
cp boot/limine/limine.conf "$ISO_ROOT/boot/limine/limine.conf"
cp "$LIMINE_BIN/limine-uefi-cd.bin" "$ISO_ROOT/boot/limine/"

if [[ "$ARCH" == "x86_64" ]]; then
  cp "$LIMINE_BIN/limine-bios.sys" "$LIMINE_BIN/limine-bios-cd.bin" "$ISO_ROOT/boot/limine/"
  cp "$LIMINE_BIN/BOOTX64.EFI" "$ISO_ROOT/EFI/BOOT/BOOTX64.EFI"
  xorriso -as mkisofs -R -r -J \
    -b boot/limine/limine-bios-cd.bin -no-emul-boot -boot-load-size 4 -boot-info-table \
    --efi-boot boot/limine/limine-uefi-cd.bin -efi-boot-part --efi-boot-image --protective-msdos-label \
    "$ISO_ROOT" -o "$ISO"
  "$LIMINE_BIN/limine" bios-install "$ISO"
else
  cp "$LIMINE_BIN/BOOTAA64.EFI" "$ISO_ROOT/EFI/BOOT/BOOTAA64.EFI"
  xorriso -as mkisofs -R -r -J \
    --efi-boot boot/limine/limine-uefi-cd.bin -efi-boot-part --efi-boot-image --protective-msdos-label \
    "$ISO_ROOT" -o "$ISO"
fi

echo "ISO created: $ISO"
