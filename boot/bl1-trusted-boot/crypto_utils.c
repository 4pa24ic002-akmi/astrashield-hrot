/* AstraShield HRoT - Crypto Utilities */
#include "bl1_platform.h"
void secure_zero_registers(void) {
    __asm__ volatile(
        "mov x0, #0\n\t" "mov x1, #0\n\t" "mov x2, #0\n\t" "mov x3, #0\n\t"
        "mov x4, #0\n\t" "mov x5, #0\n\t" "mov x6, #0\n\t" "mov x7, #0\n\t"
        "mov x8, #0\n\t" "mov x9, #0\n\t" "mov x10, #0\n\t" "mov x11, #0\n\t"
        "mov x12, #0\n\t" "mov x13, #0\n\t" "mov x14, #0\n\t" "mov x15, #0\n\t"
        "mov x16, #0\n\t" "mov x17, #0\n\t" "mov x18, #0\n\t" "mov x19, #0\n\t"
        "mov x20, #0\n\t" "mov x21, #0\n\t" "mov x22, #0\n\t" "mov x23, #0\n\t"
        "mov x24, #0\n\t" "mov x25, #0\n\t" "mov x26, #0\n\t" "mov x27, #0\n\t"
        "mov x28, #0\n\t" "mov x29, #0\n\t"
        ::: "memory"
    );
}
