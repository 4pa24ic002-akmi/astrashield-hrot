/* AstraShield HRoT - OTP Interface */
#include "bl1_platform.h"
#define OTP_BASE_ADDR   0x4A000000
#define OTP_SIZE        0x00002000
int otp_read(uint32_t offset, void *buf, size_t len) {
    if (!buf || offset + len > OTP_SIZE) return -1;
    uint32_t *dst = (uint32_t *)buf;
    const uint32_t *src = (const uint32_t *)(OTP_BASE_ADDR + offset);
    size_t words = (len + 3) / 4;
    for (size_t i = 0; i < words; i++) dst[i] = src[i];
    return 0;
}
int otp_write(uint32_t offset, const void *buf, size_t len) {
    if (!buf || offset + len > OTP_SIZE) return -1;
    #ifdef CONFIG_MANUFACTURING_MODE
    uint32_t *dst = (uint32_t *)(OTP_BASE_ADDR + offset);
    const uint32_t *src = (const uint32_t *)buf;
    size_t words = (len + 3) / 4;
    for (size_t i = 0; i < words; i++) dst[i] |= src[i];
    return 0;
    #else
    return -2;
    #endif
}
