# AstraShield HRoT API Reference

## OP-TEE Trusted Application API

### Commands

#### CMD_VERIFY_KERNEL (0)
Verify Linux kernel image signature.

**Parameters:**
- `param[0]`: MEMREF_INPUT - Kernel image buffer
- `param[1]`: MEMREF_INPUT - Dilithium signature
- `param[2]`: VALUE_OUTPUT - Verification result (1=OK, 0=FAIL)

#### CMD_DERIVE_DEVICE_KEY (2)
Derive device-specific Ed25519 key from PUF.

**Parameters:**
- `param[0]`: VALUE_INPUT - Key derivation parameters
- `param[1]`: MEMREF_OUTPUT - Derived key buffer

## eBPF RIM Maps

### expected_syscall_hash
Type: BPF_MAP_TYPE_ARRAY
Key: __u32 (index 0)
Value: __u64 (expected hash)

### alert_ringbuf
Type: BPF_MAP_TYPE_RINGBUF
Size: 256KB

### module_allowlist
Type: BPF_MAP_TYPE_HASH
Key: __u8[32] (module hash)
Value: __u8 (allowed flag)

## Attestation Report Format

```json
{
  "device_id": "astrashield-device-001",
  "nonce": "a1b2c3d4...",
  "pcr_values": [
    {"pcr_index": 0, "hash": "deadbeef..."}
  ],
  "ebpf_measurements": [
    {
      "measurement_type": "syscall_table",
      "hash": "cafebabe...",
      "timestamp": 1692873600,
      "details": "System call table integrity hash"
    }
  ],
  "timestamp": 1692873600,
  "signature": "signature_hex..."
}
```
