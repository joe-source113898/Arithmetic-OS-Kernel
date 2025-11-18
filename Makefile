CROSS_PREFIX ?= i686-elf-
CC           := $(CROSS_PREFIX)gcc
LD           := $(CROSS_PREFIX)ld
OBJCOPY      := $(CROSS_PREFIX)objcopy
QEMU         ?= qemu-system-i386
GRUB_MKRESCUE ?= grub-mkrescue

BUILD        := build
CFLAGS       := -std=gnu11 -ffreestanding -fno-builtin -fno-exceptions -fno-pic -fno-stack-protector \
                -Wall -Wextra -Wconversion -Wno-unused-parameter -O2 -m32 \
                -Iinclude
ASFLAGS      := $(CFLAGS)
LDFLAGS      := -nostdlib -z max-page-size=0x1000 -m elf_i386 -T linker.ld

SRC_C := $(shell find src -name '*.c')
SRC_S := $(shell find src -name '*.S')
OBJ   := $(patsubst src/%.c,$(BUILD)/%.o,$(SRC_C)) \
          $(patsubst src/%.S,$(BUILD)/%.o,$(SRC_S))

.PHONY: all iso run debug clean distclean

all: $(BUILD)/kernel.bin

$(BUILD)/kernel.elf: linker.ld $(OBJ) | $(BUILD)
	$(LD) $(LDFLAGS) -o $@ $(OBJ)

$(BUILD)/kernel.bin: $(BUILD)/kernel.elf | $(BUILD)
	$(OBJCOPY) -O binary $< $@

$(BUILD)/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/%.o: src/%.S
	@mkdir -p $(dir $@)
	$(CC) $(ASFLAGS) -c $< -o $@

iso: $(BUILD)/kernel.bin
	@mkdir -p $(BUILD)/iso/boot/grub
	cp $(BUILD)/kernel.elf $(BUILD)/iso/boot/kernel.elf
	cp grub.cfg $(BUILD)/iso/boot/grub/grub.cfg
	$(GRUB_MKRESCUE) -o $(BUILD)/kernel.iso $(BUILD)/iso

run: $(BUILD)/kernel.elf
	$(QEMU) -kernel $<

debug: $(BUILD)/kernel.elf
	$(QEMU) -s -S -kernel $<

clean:
	rm -rf $(BUILD)/kernel.bin $(BUILD)/kernel.elf $(OBJ) $(BUILD)/iso $(BUILD)/kernel.iso

distclean: clean
	rm -rf $(BUILD)

$(BUILD):
	@mkdir -p $(BUILD)
