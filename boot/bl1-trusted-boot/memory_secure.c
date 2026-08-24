/* AstraShield HRoT - Secure Memory Operations */
#include "bl1_platform.h"
void *secure_memcpy(void *dst, const void *src, size_t len) {
    volatile uint8_t *d = (volatile uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;
    while (len--) *d++ = *s++;
    return dst;
}
int secure_memcmp(const void *a, const void *b, size_t len) {
    const volatile uint8_t *pa = (const volatile uint8_t *)a;
    const volatile uint8_t *pb = (const volatile uint8_t *)b;
    uint8_t result = 0;
    while (len--) result |= *pa++ ^ *pb++;
    return result;
}
