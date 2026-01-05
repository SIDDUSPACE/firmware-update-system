#ifndef MEMORY_MAP_H
#define MEMORY_MAP_H
#define BOOTLOADER_START     0x0000
#define BOOTLOADER_SIZE      (8 * 1024)

#define SLOT_A_START         0x2000
#define SLOT_A_SIZE          (24 * 1024)

#define SLOT_B_START         0x8000
#define SLOT_B_SIZE          (24 * 1024)

#define METADATA_START       0xE000
#define METADATA_SIZE        (8 * 1024)

#endif
