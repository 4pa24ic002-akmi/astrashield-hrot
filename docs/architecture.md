# AstraShield HRoT Architecture

## Overview

AstraShield HRoT implements a **Hierarchical Multi-Root Trust Model** that divides security responsibilities across three isolated domains:

### Trust Domains

| Domain | Responsibility | Key Storage | Isolation |
|--------|---------------|-------------|-----------|
| **Platform Root** | Boot-time verification | OTP Fuses | Hardware immutable |
| **Update Root** | OTA signature validation | OP-TEE Secure Storage | TrustZone/TEE |
| **Runtime Root** | Continuous attestation | PUF-derived keys | eBPF kernel space |

## Boot Flow

```
Power On
    |
    v
BootROM (Immutable) --OTP Hash--> Verifies BL1
    |
    v
BL1 (Trusted Boot FW) --Dilithium-3--> Verifies BL2 (OP-TEE)
    |
    v
BL2 (Secure World) --Dilithium-3--> Verifies BL3 (U-Boot)
    |
    v
BL3 (U-Boot) --Dilithium-3--> Verifies Linux Kernel
    |
    v
Linux Kernel --dm-verity--> Verifies Root Filesystem
    |
    v
Initramfs --TPM PCRs--> Unseals LUKS keys
    |
    v
Userspace --eBPF RIM--> Continuous monitoring
```

## Security Boundaries

### Hardware Layer
- **OTP Fuses**: Store Dilithium public key hashes (irreversible)
- **TRNG/PUF**: Hardware entropy source for key generation
- **RISC-V PMP / ARM TrustZone**: Memory isolation between secure/normal worlds

### Boot Chain
- Each stage verifies the next using post-quantum signatures
- Rollback counters prevent downgrade attacks
- TPM PCRs record measurement chain

### Runtime
- eBPF programs monitor kernel integrity without kernel modules
- Landlock LSM provides unprivileged sandboxing
- seccomp-bpf filters system calls per application

## Data Flow

### Attestation Report
1. eBPF RIM collects measurements
2. Attestation daemon signs report with Ed25519 device key
3. mTLS connection to remote verifier
4. Verifier validates certificate chain and measurements

### OTA Update
1. Update server signs package with Dilithium-3 + Ed25519
2. Device verifies dual signatures
3. A/B partition manager writes to inactive slot
4. Hardware rollback counter incremented
5. Reboot into new slot
6. On success: commit update, on failure: rollback
