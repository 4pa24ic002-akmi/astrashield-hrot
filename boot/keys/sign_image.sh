#!/bin/bash
# AstraShield HRoT - Image Signing Script
set -e
KEY_DIR="$(dirname "$0")/generated"
IMAGE="$1"
OUTPUT="$2"
if [ -z "$IMAGE" ] || [ -z "$OUTPUT" ]; then
    echo "Usage: $0 <input_image> <output_signed_image>"
    exit 1
fi
if [ ! -f "$KEY_DIR/dilithium_boot_private.pem" ]; then
    echo "Error: Signing key not found. Run generate_keys.sh first."
    exit 1
fi
echo "[AstraShield] Signing image: $IMAGE"
dilithium_sign "$KEY_DIR/dilithium_boot_private.pem" "$IMAGE" > "$OUTPUT.sig"
cp "$IMAGE" "$OUTPUT"
dd if="$OUTPUT.sig" of="$OUTPUT" bs=1 seek=$(stat -c%s "$IMAGE") conv=notrunc
echo "[AstraShield] Signed image created: $OUTPUT"
