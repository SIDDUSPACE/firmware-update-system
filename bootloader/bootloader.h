#ifndef BOOTLOADER_H
#define BOOTLOADER_H

#include "../metadata/metadata.h"

firmware_slot_t bootloader_select_slot(firmware_metadata_t *meta);
void bootloader_mark_boot_failure(firmware_metadata_t *meta);
void bootloader_mark_boot_success(firmware_metadata_t *meta);

#endif
