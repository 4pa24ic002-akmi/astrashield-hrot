#!/bin/bash
# AstraShield HRoT - Key Generation Script
set -e
KEY_DIR="$(dirname "$0")/generated"
mkdir -p "$KEY_DIR"
echo "[AstraShield] Generating post-quantum cryptographic keys..."
if command -v oqsopenssl &> /dev/null; then
    oqsopenssl genpkey -algorithm dilithium3 -out "$KEY_DIR/dilithium_boot_private.pem"
    oqsopenssl pkey -in "$KEY_DIR/dilithium_boot_private.pem" -pubout -out "$KEY_DIR/dilithium_boot_public.pem"
else
    echo "[AstraShield] Warning: oqsopenssl not found. Using placeholder keys."
    openssl genrsa -out "$KEY_DIR/dilithium_boot_private.pem" 2048
    openssl rsa -in "$KEY_DIR/dilithium_boot_private.pem" -pubout -out "$KEY_DIR/dilithium_boot_public.pem"
fi
openssl genpkey -algorithm Ed25519 -out "$KEY_DIR/ed25519_device_private.pem"
openssl pkey -in "$KEY_DIR/ed25519_device_private.pem" -pubout -out "$KEY_DIR/ed25519_device_public.pem"
openssl genrsa -out "$KEY_DIR/manufacturing_ca_private.pem" 4096
openssl req -new -x509 -key "$KEY_DIR/manufacturing_ca_private.pem" -out "$KEY_DIR/manufacturing_ca_cert.pem" -days 3650 -subj "/CN=AstraShield Manufacturing CA/O=CDAC/C=IN"
openssl dgst -sha3-256 "$KEY_DIR/dilithium_boot_public.pem" > "$KEY_DIR/dilithium_pubkey_hash.txt"
echo "[AstraShield] Key generation complete."
echo "[AstraShield] WARNING: Private keys must be stored in HSM!"
