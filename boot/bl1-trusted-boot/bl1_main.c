/* AstraShield HRoT - BL1 Trusted Boot Firmware */
#include "bl1_platform.h"
#define BL2_LOAD_ADDR       0x60000000
#define BL2_MAX_SIZE        0x00100000
#define BL2_SIG_OFFSET      0x000FF000
#define OTP_MAGIC_VALUE     0xASTRA2026
#define OTP_BL2_PUBKEY_HASH 0x000
#define OTP_BL2_VERSION     0x020

typedef struct {
    uint32_t magic;
    uint8_t  bl2_pubkey_hash[32];
    uint32_t bl2_min_version;
    uint8_t  device_id[16];
    uint8_t  reserved[12];
} __attribute__((packed)) otp_bl1_header_t;

__attribute__((noreturn)) void bl1_entry(void) {
    int ret;
    otp_bl1_header_t otp;
    platform_init_el3();
    uart_init();
    uart_puts("\r\n[AstraShield BL1] Indigenous HRoT Boot Stage 1\r\n");
    uart_puts("[AstraShield BL1] Post-Quantum Secure Boot - Dilithium-3\r\n");
    secure_zero_registers();
    ret = otp_read(OTP_BL2_PUBKEY_HASH, &otp, sizeof(otp));
    if (ret != 0) { uart_puts("[AstraShield BL1] ERROR: OTP read failure\r\n"); goto secure_panic; }
    if (otp.magic != OTP_MAGIC_VALUE) { uart_puts("[AstraShield BL1] ERROR: OTP magic mismatch\r\n"); goto secure_panic; }
    uart_puts("[AstraShield BL1] OTP verified OK\r\n");
    ret = platform_load_bl2((void *)BL2_LOAD_ADDR, BL2_MAX_SIZE);
    if (ret != 0) { uart_puts("[AstraShield BL1] ERROR: BL2 load failure\r\n"); goto secure_panic; }
    uart_puts("[AstraShield BL1] BL2 loaded\r\n");
    uint8_t *bl2_image = (uint8_t *)BL2_LOAD_ADDR;
    uint8_t embedded_pubkey[DILITHIUM_PUBLICKEYBYTES];
    uint8_t computed_hash[32];
    memcpy(embedded_pubkey, bl2_image + PUBKEY_OFFSET, DILITHIUM_PUBLICKEYBYTES);
    sha3_256(embedded_pubkey, DILITHIUM_PUBLICKEYBYTES, computed_hash);
    if (memcmp(computed_hash, otp.bl2_pubkey_hash, 32) != 0) {
        uart_puts("[AstraShield BL1] ERROR: BL2 public key hash mismatch!\r\n");
        goto secure_panic;
    }
    uart_puts("[AstraShield BL1] BL2 public key hash verified\r\n");
    uint8_t *signature = bl2_image + BL2_SIG_OFFSET;
    size_t image_len = BL2_SIG_OFFSET;
    ret = dilithium_verify(bl2_image, image_len, signature, embedded_pubkey);
    if (ret != 0) { uart_puts("[AstraShield BL1] ERROR: Dilithium signature verification failed!\r\n"); goto secure_panic; }
    uart_puts("[AstraShield BL1] Dilithium-3 signature verified OK\r\n");
    uint32_t bl2_version = *(uint32_t *)(bl2_image + VERSION_OFFSET);
    if (bl2_version < otp.bl2_min_version) { uart_puts("[AstraShield BL1] ERROR: Rollback detected!\r\n"); goto secure_panic; }
    uart_puts("[AstraShield BL1] Version check passed\r\n");
    secure_memzero(embedded_pubkey, sizeof(embedded_pubkey));
    secure_memzero(computed_hash, sizeof(computed_hash));
    uart_puts("[AstraShield BL1] Handing control to BL2 (OP-TEE)\r\n");
    uart_puts("[AstraShield BL1] Chain of Trust established\r\n\r\n");
    void (*bl2_entry)(void) = (void (*)(void))(BL2_LOAD_ADDR + ENTRY_OFFSET);
    bl2_entry();
secure_panic:
    uart_puts("[AstraShield BL1] SECURE PANIC - System halted\r\n");
    platform_secure_panic();
    __builtin_unreachable();
}

__attribute__((noreturn)) void platform_secure_panic(void) {
    __asm__ volatile("msr daifset, #0xF");
    while (1) { __asm__ volatile("wfi"); }
}
