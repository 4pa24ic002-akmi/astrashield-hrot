# AstraShield HRoT Threat Model

## Threat Actors

### T1: Remote Attacker
- **Capabilities**: Network access, exploit delivery
- **Defenses**: eBPF RIM, seccomp, Landlock, mTLS

### T2: Local Attacker (User)
- **Capabilities**: Local shell access
- **Defenses**: LSM, namespaces, capability dropping

### T3: Supply Chain Attacker
- **Capabilities**: Compromised build system, malicious firmware
- **Defenses**: Dilithium signatures, OTP hash verification, reproducible builds

### T4: Physical Attacker
- **Capabilities**: Hardware access, side-channel analysis
- **Defenses**: PUF-based keys, secure boot, tamper detection

## Attack Scenarios

### Bootkit Injection
**Attack**: Malicious code in bootloader
**Defense**: Cryptographic verification at every stage
**Residual Risk**: Zero-day in Dilithium implementation

### Runtime Kernel Compromise
**Attack**: Loadable kernel module injection
**Defense**: eBPF RIM detects module loads, module signing enforced
**Residual Risk**: Exploit in eBPF verifier

### Firmware Rollback
**Attack**: Flash older vulnerable firmware
**Defense**: Hardware monotonic rollback counters
**Residual Risk**: Hardware counter bypass

### Device Cloning
**Attack**: Copy device identity to counterfeit
**Defense**: PUF-derived unique keys per device
**Residual Risk**: PUF stability issues

### Quantum Decryption
**Attack**: Future quantum computer breaks RSA/ECC
**Defense**: Dilithium post-quantum signatures
**Residual Risk**: Unknown quantum algorithm advances
