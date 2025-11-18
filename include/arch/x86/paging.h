#pragma once

#include <stddef.h>
#include <stdint.h>

#define PAGE_FLAG_PRESENT 0x001U
#define PAGE_FLAG_RW      0x002U
#define PAGE_FLAG_USER    0x004U

#define KERNEL_VIRT_BASE  0xC0000000U

void paging_init(void);
uint32_t *paging_kernel_directory(void);
uint32_t *paging_current_directory(void);
void paging_switch_directory(uint32_t *directory);
void paging_map_page(uint32_t *directory, uintptr_t virtual_addr, uintptr_t physical_addr, uint32_t flags);
void paging_map_range(uint32_t *directory, uintptr_t virtual_addr, uintptr_t physical_addr, size_t length_bytes, uint32_t flags);
void paging_unmap_page(uint32_t *directory, uintptr_t virtual_addr);
uintptr_t paging_resolve(uint32_t *directory, uintptr_t virtual_addr);
size_t paging_kernel_identity_size(void);
