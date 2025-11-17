#pragma once

#define MULTIBOOT_HEADER_MAGIC 0x1BADB002U
#define MULTIBOOT_HEADER_FLAGS 0x00000002U

#define MULTIBOOT_BOOTLOADER_MAGIC 0x2BADB002U

#ifndef __ASSEMBLER__
#include <stdint.h>

typedef struct multiboot_info {
    uint32_t flags;
    uint32_t mem_lower;
    uint32_t mem_upper;
    uint32_t boot_device;
    uint32_t cmdline;
    uint32_t mods_count;
    uint32_t mods_addr;
    uint32_t syms[4];
    uint32_t mmap_length;
    uint32_t mmap_addr;
} multiboot_info_t;

#endif
