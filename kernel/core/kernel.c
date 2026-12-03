#include "luoos/console.h"

static void print_banner(void) {
    console_write("\r\n");
    console_write("========================================\r\n");
    console_write("              luoOS 1.0                \r\n");
    console_write("       Independent OS Kernel           \r\n");
    console_write("========================================\r\n");
#if defined(__x86_64__)
    console_write("Architecture : x86_64\r\n");
#elif defined(__aarch64__)
    console_write("Architecture : AArch64\r\n");
#endif
    console_write("Kernel state : entered kernel_main\r\n");
    console_write("Boot stage   : Stage 1 foundation\r\n");
    console_write("\r\n");
}

void kernel_main(void) {
    console_init();
    print_banner();
    for (;;) {
#if defined(__x86_64__)
        __asm__ volatile ("hlt");
#elif defined(__aarch64__)
        __asm__ volatile ("wfe");
#endif
    }
}
