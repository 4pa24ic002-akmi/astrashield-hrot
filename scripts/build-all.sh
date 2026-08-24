#!/bin/bash
# AstraShield HRoT - Complete Build Script
set -e

ARCH=${ARCH:-arm64}
CROSS_COMPILE=${CROSS_COMPILE:-aarch64-linux-gnu-}

echo "[AstraShield] Building for ARCH=$ARCH, CROSS_COMPILE=$CROSS_COMPILE"

# Clean previous build
make clean

# Build all components
make ARCH=$ARCH CROSS_COMPILE=$CROSS_COMPILE

# Run tests
make tests

echo "[AstraShield] Build complete!"
echo "[AstraShield] Install with: make install DESTDIR=/path/to/rootfs"
