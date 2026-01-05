#include "firmware_image.h"
#include "memory_map.h"
#include "crc32.h"
#include "../flash/flash_sim.h"
#include <stdio.h>

int firmware_image_validate(uint32_t slot_start, uint32_t slot_size)
{
    firmware_image_header_t header;

    /* Read image header */
    if (flash_read(slot_start,
                   (uint8_t *)&header,
                   sizeof(header)) != 0) {
        return -1;
    }

    /* 1. Magic check */
    if (header.magic != FW_IMAGE_MAGIC) {
        return -1;
    }

    /* 2. Size sanity check */
    if (header.size == 0 ||
        header.size > (slot_size - sizeof(header))) {
        return -1;
    }

    /* 3. CRC check (payload only) */
    uint32_t crc = 0;
    uint8_t buffer[256];
    uint32_t remaining = header.size;
    uint32_t addr = slot_start + sizeof(header);

    while (remaining > 0) {
        uint32_t chunk =
            (remaining > sizeof(buffer)) ? sizeof(buffer) : remaining;

        if (flash_read(addr, buffer, chunk) != 0) {
            return -1;
        }

        crc = crc32_update(crc, buffer, chunk);
        addr += chunk;
        remaining -= chunk;
    }

    if (crc != header.crc) {
        return -1;
    }

    return 0;  // Image is valid
}
