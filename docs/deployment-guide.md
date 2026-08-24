# AstraShield HRoT Deployment Guide

## Supported Platforms

| Platform | Architecture | Boot Method | TEE |
|----------|-------------|-------------|-----|
| Shakti C-Class | RISC-V 64 | U-Boot | OP-TEE |
| ARM Cortex-A53 | ARM64 | U-Boot/UEFI | OP-TEE/TrustZone |
| ARM Cortex-A72 | ARM64 | UEFI | OP-TEE |
| x86_64 | x86_64 | UEFI | TPM 2.0 |

## Build Instructions

### Prerequisites
```bash
sudo apt-get install build-essential gcc-aarch64-linux-gnu     libssl-dev libelf-dev clang llvm libbpf-dev bpftool
```

### Building for ARM64
```bash
make ARCH=arm64 CROSS_COMPILE=aarch64-linux-gnu-
```

### Building for RISC-V
```bash
make ARCH=riscv CROSS_COMPILE=riscv64-linux-gnu-
```

## Installation

### 1. Generate Keys
```bash
cd boot/keys
./generate_keys.sh
```

### 2. Flash Boot Components
```bash
sudo ./scripts/flash-device.sh /dev/ttyUSB0
```

### 3. Install Userspace Services
```bash
sudo make install DESTDIR=/
sudo systemctl enable astrashield-attestd
sudo systemctl enable astrashield-authd
```

### 4. Configure Device
Edit `/etc/astrashield/astrashield.conf` with device-specific settings.

## Verification

### Check Boot Integrity
```bash
dmesg | grep "AstraShield"
```

### Check eBPF RIM Status
```bash
sudo bpftool prog show | grep astrashield
```

### Generate Attestation Report
```bash
sudo astrashield-attestd
```

## Troubleshooting

### Boot Failure
- Check OTP magic value
- Verify Dilithium signature with `sign_image.sh`
- Check rollback counter

### eBPF Load Failure
- Ensure kernel has BTF: `ls /sys/kernel/btf/vmlinux`
- Check kernel version >= 5.10
- Verify CAP_BPF capability

### Attestation Failure
- Check device certificate validity
- Verify mTLS certificate chain
- Check network connectivity to verifier
