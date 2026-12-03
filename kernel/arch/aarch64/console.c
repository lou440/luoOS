#include <stdint.h>
#include "luoos/console.h"

/* QEMU virt machine PL011 UART0. Physical boards need platform-specific drivers. */
#define PL011_PHYS 0x09000000UL
static uintptr_t pl011_base;

extern uint64_t limine_hhdm_offset(void);
#define UART_REG(offset) (*(volatile uint32_t *)(pl011_base + (offset)))
#define UART_DR   UART_REG(0x00)
#define UART_FR   UART_REG(0x18)
#define UART_IBRD UART_REG(0x24)
#define UART_FBRD UART_REG(0x28)
#define UART_LCRH UART_REG(0x2c)
#define UART_CR   UART_REG(0x30)
#define UART_ICR  UART_REG(0x44)

void console_init(void) {\n    /* Limine enters AArch64 with MMU enabled; access MMIO through HHDM. */\n    pl011_base = (uintptr_t)(PL011_PHYS + limine_hhdm_offset());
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
