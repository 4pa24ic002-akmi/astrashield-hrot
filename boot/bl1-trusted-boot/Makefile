# BL1 Trusted Boot Firmware - AstraShield HRoT
CC = $(CROSS_COMPILE)gcc
LD = $(CROSS_COMPILE)ld
OBJCOPY = $(CROSS_COMPILE)objcopy

CFLAGS = -march=armv8-a -mcpu=cortex-a53 -O2 -Wall -Wextra -nostdlib -nostartfiles
CFLAGS += -ffreestanding -fno-builtin -fPIC -I./include
CFLAGS += -DASTRASHIELD_BL1 -DCONFIG_DILITHIUM_PQC

LDFLAGS = -T bl1.ld -nostdlib

SRCS = bl1_main.c dilithium_verify.c otp_interface.c crypto_utils.c \
       memory_secure.c platform_init.c uart_debug.c
OBJS = $(SRCS:.c=.o)

TARGET = bl1.elf
TARGET_BIN = bl1.bin

all: $(TARGET_BIN)

$(TARGET): $(OBJS)
	$(LD) $(LDFLAGS) -o $@ $^

$(TARGET_BIN): $(TARGET)
	$(OBJCOPY) -O binary $< $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET) $(TARGET_BIN)

install: $(TARGET_BIN)
	cp $(TARGET_BIN) $(DESTDIR)/boot/
