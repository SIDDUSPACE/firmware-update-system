CC = gcc
CFLAGS = -Wall -Wextra -std=c11

SRC = main.c \
      bootloader/bootloader.c \
      flash/flash_sim.c \
      metadata/metadata.c \
      common/crc32.c\
      common/firmware_image.c

OUT = firmware_sim

all:
	$(CC) $(CFLAGS) $(SRC) -o $(OUT)

clean:
	rm -f $(OUT)
