#include <stdio.h>

#include "flash/flash_sim.h"
#include "metadata/metadata.h"
#include "bootloader/bootloader.h"

int main(void)
{
    flash_init();

    firmware_metadata_t meta;
    if (metadata_load(&meta) != 0) {
        printf("Failed to load metadata\n");
        return -1;
    }

    firmware_slot_t slot = bootloader_select_slot(&meta);

    printf("BOOTLOADER: Selected slot %s\n",
           slot == SLOT_A ? "A" : "B");

    printf("Firmware in slot %s FAILED to boot\n",
           slot == SLOT_A ? "A" : "B");

    bootloader_mark_boot_failure(&meta);

    if (meta.boot_fail_count >= MAX_BOOT_FAILS) {
        meta.update_pending = 0;   // lock rollback
    }

    metadata_save(&meta);

    printf("Boot failure count = %u\n", meta.boot_fail_count);
    printf("Rebooting...\n");

    return 0;
}
