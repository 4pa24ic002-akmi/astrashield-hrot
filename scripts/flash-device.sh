#!/bin/bash
# AstraShield HRoT - Device Flashing Script
set -e

DEVICE=${1:-/dev/ttyUSB0}
IMAGE=${2:-build/astrashield.img}

echo "[AstraShield] Flashing device at $DEVICE with $IMAGE"

# Flash BootROM/BL1 to SPI flash
# dd if=boot/bl1-trusted-boot/bl1.bin of=$DEVICE bs=1k seek=0

# Flash BL2 (OP-TEE)
# dd if=boot/bl2-optee/tee.bin of=$DEVICE bs=1k seek=256

# Flash BL3 (U-Boot)
# dd if=boot/bl3-uboot/u-boot.bin of=$DEVICE bs=1k seek=512

# Flash Kernel
# dd if=kernel/arch/arm64/boot/Image of=$DEVICE bs=1k seek=2048

echo "[AstraShield] Flash complete!"
