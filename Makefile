CC = gcc

CFLAGS = -std=gnu11 -O2 -Wall -Wextra \
         -ffreestanding -fno-builtin \
         -fno-stack-protector \
         -fno-pic -fno-pie \
         -m64 -mno-red-zone -mcmodel=kernel \
         -Iinclude -Ikernel -Idrivers

LDFLAGS = -nostdlib -static -no-pie \
          -Wl,-T,kernel/linker.ld \
          -Wl,--build-id=none \
          -Wl,-z,max-page-size=0x1000

BUILD = build

OBJECTS = $(BUILD)/main.o \
          $(BUILD)/serial.o \
          $(BUILD)/panic.o

.PHONY: all clean

all: $(BUILD)/kernel.elf

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/main.o: kernel/main.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/serial.o: drivers/serial.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/panic.o: kernel/panic.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/kernel.elf: $(OBJECTS)
	$(CC) $(LDFLAGS) -o $@ $(OBJECTS)

clean:
	rm -rf $(BUILD)

