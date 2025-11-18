#pragma once

#include <stddef.h>
#include <stdint.h>

#define PAGE_FLAG_PRESENT 0x001U
#define PAGE_FLAG_RW      0x002U
#define PAGE_FLAG_USER    0x004U

void paging_init(void);
void paging_map_page(uintptr_t virtual_addr, uintptr_t physical_addr, uint32_t flags);
void paging_map_range(uintptr_t virtual_addr, uintptr_t physical_addr, size_t length_bytes, uint32_t flags);
