#include "luoos/console.h"
#include <limine.h>

void limine_print_boot_info(void);
int limine_protocol_ready(void);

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
    console_write("Boot stage   : Limine protocol bring-up\r\n");
    console_write("\r\n");
}

void kernel_main(void) {
    console_init();
    print_banner();
    limine_print_boot_info();

    if (!limine_protocol_ready()) {
        console_write("HALT: incompatible Limine base revision\r\n");
    } else {
        console_write("luoOS boot handoff: SUCCESS\r\n");
    }

    for (;;) {
#if defined(__x86_64__)
        __asm__ volatile ("hlt");
#elif defined(__aarch64__)
        __asm__ volatile ("wfe");
#endif
    }
}
