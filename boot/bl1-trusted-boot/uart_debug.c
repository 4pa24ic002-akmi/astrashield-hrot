/* AstraShield HRoT - UART Debug */
#include "bl1_platform.h"
#define UART_BASE       0x09000000
#define UART_DR         (*(volatile uint32_t *)(UART_BASE + 0x00))
#define UART_FR         (*(volatile uint32_t *)(UART_BASE + 0x18))
#define UART_TXFF       (1 << 5)
void uart_init(void) { }
static void uart_putc(char c) { while (UART_FR & UART_TXFF); UART_DR = c; }
void uart_puts(const char *str) { while (*str) { if (*str == '\n') uart_putc('\r'); uart_putc(*str++); } }
void uart_puthex(uint64_t val) {
    const char hex[] = "0123456789ABCDEF";
    uart_puts("0x");
    for (int i = 60; i >= 0; i -= 4) uart_putc(hex[(val >> i) & 0xF]);
}
