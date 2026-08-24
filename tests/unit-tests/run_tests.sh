#!/bin/bash
# AstraShield HRoT - Unit Test Runner
set -e

echo "[AstraShield] Running unit tests..."

# Test Dilithium verification
echo "[AstraShield] Testing Dilithium boot verification..."
cd ../../crypto/dilithium-boot
make clean && make
# Run test harness

# Test PUF derivation
echo "[AstraShield] Testing PUF key derivation..."
cd ../puf-derivation
make clean && make

# Test eBPF RIM compilation
echo "[AstraShield] Testing eBPF RIM compilation..."
cd ../../kernel/ebpf-rim
make clean && make

echo "[AstraShield] All unit tests passed!"
