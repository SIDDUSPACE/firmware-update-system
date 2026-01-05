#ifndef FIRMWARE_IMAGE_H
#define FIRMWARE_IMAGE_H

#include <stdint.h>

#define FW_IMAGE_MAGIC  0xF1A5F1A5

typedef struct {
    uint32_t magic;        // Identifies valid firmware image
    uint32_t version;      // Firmware version number
    uint32_t size;         // Size of firmware payload (bytes)
    uint32_t crc;          // CRC32 of payload only
} firmware_image_header_t;
int firmware_image_validate(uint32_t slot_start, uint32_t slot_size);

#endif
