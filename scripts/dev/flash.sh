#!/usr/bin/env bash
set -euo pipefail

REPO_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
BUILD_DIR="$REPO_ROOT/build/Debug"
ELF="$BUILD_DIR/testflight.elf"
BIN="$BUILD_DIR/testflight.bin"
FLASH_ADDR="0x08000000"

echo "==> Building..."
cmake --build "$BUILD_DIR"

echo "==> Converting ELF to BIN..."
arm-none-eabi-objcopy -O binary "$ELF" "$BIN"

echo "==> Flashing to STM32F411..."
st-flash --reset write "$BIN" "$FLASH_ADDR"

echo "==> Done."
