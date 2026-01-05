#ifndef FLASH_SIM_H
#define FLASH_SIM_H

#include <stdint.h>
#include <stddef.h>

#define FLASH_FILE          "flash.bin"
#define FLASH_SIZE_BYTES    (64 * 1024)   
#define FLASH_PAGE_SIZE     256            

int flash_init(void);
int flash_read(uint32_t addr, uint8_t *buf, size_t len);
int flash_write(uint32_t addr, const uint8_t *buf, size_t len);
int flash_erase_page(uint32_t page_addr);

#endif
