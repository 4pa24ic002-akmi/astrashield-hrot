# Contributing to AstraShield HRoT

Thank you for your interest in contributing to India's indigenous Hardware Root of Trust!

## Development Setup

### Prerequisites
- GCC 11+ or Clang 14+ with cross-compilation support
- Rust 1.70+ with `cargo` and `rustfmt`
- Python 3.10+ with `pip`
- Linux kernel headers for target version (5.15+)
- libbpf-dev, bpftool
- OpenSSL 3.x development libraries
- liboqs (Open Quantum Safe) library

### Building
```bash
# For ARM64 target
make ARCH=arm64 CROSS_COMPILE=aarch64-linux-gnu-

# For RISC-V target
make ARCH=riscv CROSS_COMPILE=riscv64-linux-gnu-

# For native x86_64 (development/testing)
make ARCH=x86_64
```

### Testing
```bash
# Run all tests
make tests

# Run specific test suite
cd tests/unit-tests && ./run_tests.sh
cd tests/integration-tests && ./run_integration.sh
```

### Code Style
- C/C++: Follow Linux kernel coding style (`scripts/checkpatch.pl`)
- Rust: `cargo fmt` and `cargo clippy`
- Python: PEP 8 with `black` formatter

### Security
If you discover a security vulnerability, please email security@astrashield.dev
instead of opening a public issue.
