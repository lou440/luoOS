#include <limine.h>
#include "luoos/console.h"

/*
 * Limine Boot Protocol requests.
 * Header source: Limine-Bootloader/limine-protocol/include/limine.h
 * Upstream blob pinned in this repository's history: 7fc9df9f358cf98f5f5a97e7c6daa5a9054df015
 */

__attribute__((used, section(".limine_requests_start")))
static volatile uint64_t limine_requests_start[] = LIMINE_REQUESTS_START_MARKER;

__attribute__((used, section(".limine_requests")))
volatile uint64_t limine_base_revision[3] = LIMINE_BASE_REVISION(6);

__attribute__((used, section(".limine_requests")))
volatile struct limine_firmware_type_request firmware_type_request = {
    .id = LIMINE_FIRMWARE_TYPE_REQUEST_ID,
    .revision = 0,
    .response = 0
};

__attribute__((used, section(".limine_requests")))
volatile struct limine_hhdm_request hhdm_request = {
    .id = LIMINE_HHDM_REQUEST_ID,
    .revision = 0,
    .response = 0
};

volatile struct limine_memmap_request memmap_request = {
    .id = LIMINE_MEMMAP_REQUEST_ID,
    .revision = 0,
    .response = 0
};

__attribute__((used, section(".limine_requests")))
volatile struct limine_framebuffer_request framebuffer_request = {
    .id = LIMINE_FRAMEBUFFER_REQUEST_ID,
    .revision = 0,
    .response = 0
};

__attribute__((used, section(".limine_requests")))
volatile struct limine_bootloader_info_request bootloader_info_request = {
    .id = LIMINE_BOOTLOADER_INFO_REQUEST_ID,
    .revision = 0,
    .response = 0
};

__attribute__((used, section(".limine_requests_end")))
static volatile uint64_t limine_requests_end[] = LIMINE_REQUESTS_END_MARKER;

int limine_protocol_ready(void) {
    return LIMINE_BASE_REVISION_SUPPORTED(limine_base_revision);
}

void limine_print_boot_info(void) {
    console_write("Boot protocol : Limine (base revision 6)\r\n");

    if (!limine_protocol_ready()) {
        console_write("ERROR: Limine base revision was not accepted\r\n");
        return;
    }

    if (firmware_type_request.response != 0) {
        switch (firmware_type_request.response->firmware_type) {
            case LIMINE_FIRMWARE_TYPE_X86BIOS:
                console_write("Firmware      : SeaBIOS / legacy BIOS\r\n");
                break;
            case LIMINE_FIRMWARE_TYPE_EFI64:
                console_write("Firmware      : UEFI 64-bit\r\n");
                break;
            default:
                console_write("Firmware      : other / platform UEFI\r\n");
                break;
        }
    } else {
        console_write("Firmware      : response unavailable\r\n");
    }

    if (bootloader_info_request.response != 0 &&
        bootloader_info_request.response->name != 0) {
        console_write("Bootloader    : ");
        console_write(bootloader_info_request.response->name);
        if (bootloader_info_request.response->version != 0) {
            console_write(" ");
            console_write(bootloader_info_request.response->version);
        }
        console_write("\r\n");
    }

    if (memmap_request.response != 0) {
        console_write("Memory map    : received from Limine\r\n");
    } else {
        console_write("Memory map    : response unavailable\r\n");
    }

    if (framebuffer_request.response != 0 &&
        framebuffer_request.response->framebuffer_count > 0) {
        console_write("Framebuffer   : available\r\n");
    } else {
        console_write("Framebuffer   : not requested/provided\r\n");
    }
}


uint64_t limine_hhdm_offset(void) {
    if (hhdm_request.response == 0) {
        return 0;
    }
    return hhdm_request.response->offset;
}
