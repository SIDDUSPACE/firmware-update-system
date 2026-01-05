#include "bootloader.h"
#include "../metadata/metadata.h"
#include <stdio.h>

firmware_slot_t bootloader_select_slot(firmware_metadata_t *meta)
{
    if (!meta || meta->magic != METADATA_MAGIC) {
        return SLOT_A; // Safe fallback
    }
    
    if (meta->boot_fail_count >= MAX_BOOT_FAILS) {
        printf("ROLLBACK TRIGGERED → Switching to last_good slot %s\n",
               meta->last_good == SLOT_A ? "A" : "B");
        return meta->last_good;
    }

    /* Pending update attempt */
    if (meta->update_pending) {
        return meta->pending;
    }

    /* Normal boot */
    return meta->active;
}


void bootloader_mark_boot_failure(firmware_metadata_t *meta)
{
    if (!meta) return;

    meta->boot_fail_count++;
}

void bootloader_mark_boot_success(firmware_metadata_t *meta)
{
    if (!meta) return;

    meta->boot_fail_count = 0;
    meta->update_pending = 0;
}
