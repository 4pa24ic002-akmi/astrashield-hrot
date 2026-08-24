#ifndef BL1_PLATFORM_H
#define BL1_PLATFORM_H
#include <stdint.h>
#include <stddef.h>
#define DILITHIUM_PUBLICKEYBYTES 1952
#define DILITHIUM_SECRETKEYBYTES 4032
#define DILITHIUM_BYTES 3293
#define PUBKEY_OFFSET   0x40
#define VERSION_OFFSET  0x08
#define ENTRY_OFFSET    0x00
#define PCR_BOOTROM     0
#define PCR_BL1         1
#define PCR_BL2         2
void platform_init_el3(void);
int platform_load_bl2(void *dest, size_t max_size);
void platform_secure_panic(void) __attribute__((noreturn));
int otp_read(uint32_t offset, void *buf, size_t len);
int otp_write(uint32_t offset, const void *buf, size_t len);
void sha3_256(const void *data, size_t len, uint8_t out[32]);
int dilithium_verify(const uint8_t *msg, size_t msglen, const uint8_t *sig, const uint8_t *pubkey);
void secure_zero_registers(void);
void secure_memzero(void *ptr, size_t len);
void uart_init(void);
void uart_puts(const char *str);
void uart_puthex(uint64_t val);
#ifdef CONFIG_TPM2
void tpm2_pcr_extend(uint32_t pcr, const uint8_t hash[32]);
#endif
#endif
