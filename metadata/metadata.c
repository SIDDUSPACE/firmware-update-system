#include "metadata.h"
#include "../flash/flash_sim.h"
#include "../common/memory_map.h"
#include <string.h>

int metadata_load(firmware_metadata_t *meta)
{
    if (!meta) {
        return -1;
    }

    if (flash_read(METADATA_START,
                   (uint8_t *)meta,
                   sizeof(firmware_metadata_t)) != 0) {
        return -1;
    }

    if (meta->magic != METADATA_MAGIC) {
        return -1;  
    }

    return 0;
}
int metadata_init(void)
{
    firmware_metadata_t meta;

    /* Try loading existing metadata */
    if (metadata_load(&meta) == 0) {
        return 0;  // Already valid
    }

    /* Initialize defaults */
    memset(&meta, 0, sizeof(meta));
    meta.magic = METADATA_MAGIC;
    meta.active = SLOT_A;
    meta.pending = SLOT_A;
    meta.last_good = SLOT_A;
    meta.version_a = 1;
    meta.version_b = 0;
    meta.update_pending = 0;
    meta.boot_fail_count = 0;

    /* Erase metadata region (first page is enough for struct) */
    if (flash_erase_page(METADATA_START) != 0) {
        return -1;
    }

    /* Write metadata */
    if (flash_write(METADATA_START,
                    (uint8_t *)&meta,
                    sizeof(meta)) != 0) {
        return -1;
    }

    return 0;
}
int metadata_save(const firmware_metadata_t *meta)
{
    if (!meta || meta->magic != METADATA_MAGIC) {
        return -1;
    }

    /* Erase before write (flash rule) */
    if (flash_erase_page(METADATA_START) != 0) {
        return -1;
    }

    if (flash_write(METADATA_START,
                    (const uint8_t *)meta,
                    sizeof(*meta)) != 0) {
        return -1;
    }

    return 0;
}
