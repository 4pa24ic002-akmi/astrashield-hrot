#!/bin/bash
# AstraShield HRoT - Development Environment Setup
set -e

echo "[AstraShield] Setting up development environment..."

# Install dependencies (Debian/Ubuntu)
if command -v apt-get &> /dev/null; then
    sudo apt-get update
    sudo apt-get install -y \
        build-essential \
        gcc-aarch64-linux-gnu \
        gcc-riscv64-linux-gnu \
        libssl-dev \
        libelf-dev \
        clang \
        llvm \
        libbpf-dev \
        bpftool \
        linux-headers-$(uname -r) \
        rustup \
        python3-pip \
        qemu-system-arm \
        qemu-system-riscv64
fi

# Install Rust toolchain
rustup default stable
rustup target add aarch64-unknown-linux-gnu
rustup target add riscv64gc-unknown-linux-gnu

# Install Python dependencies
pip3 install cryptography pysha3

echo "[AstraShield] Development environment ready!"
