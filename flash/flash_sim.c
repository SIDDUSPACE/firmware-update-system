#include "flash_sim.h"
#include <stdio.h>
#include <string.h>

int flash_init(void)
{
    FILE *fp = fopen(FLASH_FILE, "rb");
    if (fp) {
        fclose(fp);
        return 0; 
    }

    fp = fopen(FLASH_FILE, "wb");
    if (!fp) {
        return -1;
    }

    uint8_t erased = 0xFF;
    for (size_t i = 0; i < FLASH_SIZE_BYTES; i++) {
        fwrite(&erased, 1, 1, fp);
    }

    fclose(fp);
    return 0;
}

/* STEP 3.1: Flash Read */
int flash_read(uint32_t addr, uint8_t *buf, size_t len)
{
    if (buf == NULL || addr + len > FLASH_SIZE_BYTES) {
        return -1;
    }

    FILE *fp = fopen(FLASH_FILE, "rb");
    if (!fp) {
        return -1;
    }

    fseek(fp, addr, SEEK_SET);
    fread(buf, 1, len, fp);

    fclose(fp);
    return 0;
}
/* STEP 3.2: Flash Page Erase */
int flash_erase_page(uint32_t page_addr)
{
    if (page_addr % FLASH_PAGE_SIZE != 0 ||
        page_addr >= FLASH_SIZE_BYTES) {
        return -1;
    }

    FILE *fp = fopen(FLASH_FILE, "r+b");
    if (!fp) {
        return -1;
    }

    uint8_t erased = 0xFF;
    fseek(fp, page_addr, SEEK_SET);

    for (size_t i = 0; i < FLASH_PAGE_SIZE; i++) {
        fwrite(&erased, 1, 1, fp);
    }

    fclose(fp);
    return 0;
}
/* STEP 3.3: Flash Write (1 -> 0 only) */
int flash_write(uint32_t addr, const uint8_t *buf, size_t len)
{
    if (buf == NULL || addr + len > FLASH_SIZE_BYTES) {
        return -1;
    }

    FILE *fp = fopen(FLASH_FILE, "r+b");
    if (!fp) {
        return -1;
    }

    for (size_t i = 0; i < len; i++) {
        uint8_t current;

        /* Read current flash byte */
        fseek(fp, addr + i, SEEK_SET);
        fread(&current, 1, 1, fp);

        /*
         * Flash rule:
         * Only 1 -> 0 transitions allowed
         * If (current & new) != new, then 0 -> 1 attempted
         */
        if ((current & buf[i]) != buf[i]) {
            fclose(fp);
            return -1;   // Illegal write
        }

        uint8_t programmed = current & buf[i];

        /* Write back programmed value */
        fseek(fp, addr + i, SEEK_SET);
        fwrite(&programmed, 1, 1, fp);
    }

    fclose(fp);
    return 0;
}
