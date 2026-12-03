#include <stdint.h>
#include "luoos/console.h"

/* QEMU virt machine PL011 UART0. Physical boards need platform-specific drivers. */
#define PL011_BASE 0x09000000UL
#define UART_REG(offset) (*(volatile uint32_t *)(PL011_BASE + (offset)))
#define UART_DR   UART_REG(0x00)
#define UART_FR   UART_REG(0x18)
#define UART_IBRD UART_REG(0x24)
#define UART_FBRD UART_REG(0x28)
#define UART_LCRH UART_REG(0x2c)
#define UART_CR   UART_REG(0x30)
#define UART_ICR  UART_REG(0x44)

void console_init(void) {
    /* 24 MHz PL011 clock, 115200 baud, 8 data bits, FIFO enabled. */
    UART_CR = 0;
    UART_ICR = 0x7ff;
    UART_IBRD = 13;
    UART_FBRD = 1;
    UART_LCRH = (3u << 5) | (1u << 4);
    UART_CR = (1u << 9) | (1u << 8) | 1u;
}

void console_write(const char *text) {
    while (*text) {
        while (UART_FR & (1u << 5)) { }
        UART_DR = (uint32_t)(uint8_t)*text++;
    }
}
