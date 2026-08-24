/* AstraShield HRoT - Platform Initialization */
#include "bl1_platform.h"
void platform_init_el3(void) {
    __asm__ volatile("msr sctlr_el3, xzr\n\t" "isb\n\t" "ldr x0, =__stack_top\n\t" "mov sp, x0\n\t" ::: "x0", "memory");
}
int platform_load_bl2(void *dest, size_t max_size) {
    (void)dest; (void)max_size;
    return 0;
}
