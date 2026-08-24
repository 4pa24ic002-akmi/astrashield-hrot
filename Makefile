# AstraShield HRoT - Top-Level Build System
# Supports: RISC-V (Shakti, C906), ARM (Cortex-A53/A72), x86_64

.PHONY: all clean boot kernel userspace crypto tools tests install

ARCH ?= arm64
CROSS_COMPILE ?= aarch64-linux-gnu-
BOARD ?= generic

export ARCH CROSS_COMPILE BOARD

all: boot kernel userspace crypto tools

boot:
	@echo "[AstraShield] Building secure boot chain..."
	$(MAKE) -C boot/bl1-trusted-boot
	$(MAKE) -C boot/bl2-optee
	$(MAKE) -C boot/bl3-uboot

kernel:
	@echo "[AstraShield] Building kernel components..."
	$(MAKE) -C kernel/ebpf-rim
	$(MAKE) -C kernel/lsm-astrashield

userspace:
	@echo "[AstraShield] Building userspace services..."
	cd userspace/attestation-daemon && cargo build --release
	cd userspace/device-auth && cargo build --release
	cd userspace/update-engine && python3 setup.py build

crypto:
	@echo "[AstraShield] Building cryptographic modules..."
	$(MAKE) -C crypto/dilithium-boot
	$(MAKE) -C crypto/puf-derivation

tools:
	@echo "[AstraShield] Building development tools..."
	$(MAKE) -C tools/key-management
	$(MAKE) -C tools/attestation-verifier

tests: all
	@echo "[AstraShield] Running test suite..."
	$(MAKE) -C tests/unit-tests
	$(MAKE) -C tests/integration-tests

install: all
	@echo "[AstraShield] Installing to $(DESTDIR)..."
	install -d $(DESTDIR)/usr/lib/astrashield
	install -d $(DESTDIR)/usr/bin/astrashield
	install -d $(DESTDIR)/etc/astrashield
	install -m 755 userspace/attestation-daemon/target/release/astrashield-attestd $(DESTDIR)/usr/bin/
	install -m 755 userspace/device-auth/target/release/astrashield-authd $(DESTDIR)/usr/bin/
	install -m 644 configs/astrashield.conf $(DESTDIR)/etc/astrashield/
	install -m 644 configs/systemd/astrashield-attestd.service $(DESTDIR)/etc/systemd/system/
	install -m 644 configs/systemd/astrashield-authd.service $(DESTDIR)/etc/systemd/system/

clean:
	$(MAKE) -C boot/bl1-trusted-boot clean
	$(MAKE) -C boot/bl2-optee clean
	$(MAKE) -C boot/bl3-uboot clean
	$(MAKE) -C kernel/ebpf-rim clean
	$(MAKE) -C kernel/lsm-astrashield clean
	cd userspace/attestation-daemon && cargo clean
	cd userspace/device-auth && cargo clean
	$(MAKE) -C crypto/dilithium-boot clean
	$(MAKE) -C crypto/puf-derivation clean
	$(MAKE) -C tools/key-management clean
	$(MAKE) -C tools/attestation-verifier clean
	rm -rf build/
