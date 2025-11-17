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

#define MULTIBOOT_INFO_FLAG_MMAP (1U << 6)

typedef struct multiboot_mmap_entry {
    uint32_t size;
    uint64_t addr;
    uint64_t len;
    uint32_t type;
} __attribute__((packed)) multiboot_mmap_entry_t;

#define MULTIBOOT_MEMORY_AVAILABLE 1U
#define MULTIBOOT_MEMORY_RESERVED 2U
#define MULTIBOOT_MEMORY_ACPI_RECLAIMABLE 3U
#define MULTIBOOT_MEMORY_NVS 4U
#define MULTIBOOT_MEMORY_BADRAM 5U

#endif
