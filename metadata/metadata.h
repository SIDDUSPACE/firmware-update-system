#ifndef METADATA_H
#define METADATA_H

#include <stdint.h>

#define METADATA_MAGIC  0xABCD1234
#define MAX_BOOT_FAILS  3

typedef enum {
    SLOT_A = 0,
    SLOT_B = 1
} firmware_slot_t;

/* Firmware metadata structure */
typedef struct {
    uint32_t magic;
    firmware_slot_t active;
    firmware_slot_t pending;
    firmware_slot_t last_good;
    uint32_t version_a;
    uint32_t version_b;
    uint8_t  update_pending;
    uint8_t  boot_fail_count;
    uint16_t reserved;
} 
firmware_metadata_t;

/* Metadata API */
int metadata_load(firmware_metadata_t *meta);
int metadata_save(const firmware_metadata_t *meta);
int metadata_init(void);

#endif
