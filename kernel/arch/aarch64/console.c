#include <stdint.h>
#include "luoos/console.h"

/* QEMU virt machine PL011 UART0. Physical boards need platform-specific drivers. */
#define PL011_BASE 0x09000000UL
#define UART_DR (*(volatile uint32_t *)(PL011_BASE + 0x00))
#define UART_FR (*(volatile uint32_t *)(PL011_BASE + 0x18))
void console_init(void) { }
void console_write(const char *text) {
    while (*text) {
        while (UART_FR & (1u << 5)) { }
        UART_DR = (uint32_t)(uint8_t)*text++;
    }
}
