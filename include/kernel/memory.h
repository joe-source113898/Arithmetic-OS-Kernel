#pragma once

#include <multiboot.h>
#include <stddef.h>
#include <stdint.h>

#define PAGE_SIZE 4096U

void memory_init(multiboot_info_t *info);
void *pmm_alloc_page(void);
void pmm_free_page(void *addr);
uint64_t pmm_total_memory_bytes(void);
uint64_t pmm_free_memory_bytes(void);
