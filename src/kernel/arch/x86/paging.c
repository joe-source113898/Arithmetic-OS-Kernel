#include <arch/x86/paging.h>
#include <kernel/memory.h>
#include <kernel/panic.h>
#include <kernel/console.h>
#include <stddef.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

#define IDENTITY_MAP_LIMIT (64U * 1024U * 1024U)
#define PAGE_DIRECTORY_ENTRIES 1024U
#define PAGE_TABLE_ENTRIES 1024U
#define PAGE_ADDRESS_MASK 0xFFFFF000U

extern uint8_t kernel_end;

static uint32_t *page_directory = NULL;

static uintptr_t align_up(uintptr_t value, uintptr_t alignment)
{
    return (value + alignment - 1U) & ~(alignment - 1U);
}

static void load_page_directory(uintptr_t phys_addr)
{
    __asm__ volatile("mov %0, %%cr3" :: "r"(phys_addr) : "memory");
}

static void enable_paging(void)
{
    uint32_t cr0;
    __asm__ volatile("mov %%cr0, %0" : "=r"(cr0));
    cr0 |= 0x80000000U;
    __asm__ volatile("mov %0, %%cr0" :: "r"(cr0) : "memory");
}

static void identity_map_region(uintptr_t limit)
{
    paging_map_range(0, 0, limit,
                    PAGE_FLAG_PRESENT | PAGE_FLAG_RW);
}

static inline void invalidate_page(uintptr_t addr)
{
    __asm__ volatile("invlpg (%0)" :: "r"(addr) : "memory");
}

static uint32_t *ensure_table(size_t directory_index, bool create)
{
    if (directory_index >= PAGE_DIRECTORY_ENTRIES) {
        return NULL;
    }

    uint32_t entry = page_directory[directory_index];
    if ((entry & PAGE_FLAG_PRESENT) != 0U) {
        return (uint32_t *)(uintptr_t)(entry & PAGE_ADDRESS_MASK);
    }

    if (!create) {
        return NULL;
    }

    uint32_t *table = (uint32_t *)pmm_alloc_page();
    if (!table) {
        kernel_panic("Failed to allocate page table", (uint32_t)directory_index);
    }
    memset(table, 0, PAGE_SIZE);
    page_directory[directory_index] =
        (uint32_t)(uintptr_t)table | PAGE_FLAG_PRESENT | PAGE_FLAG_RW;
    return table;
}

void paging_map_page(uintptr_t virtual_addr, uintptr_t physical_addr, uint32_t flags)
{
    size_t directory_index = (virtual_addr >> 22) & 0x3FFU;
    size_t table_index = (virtual_addr >> 12) & 0x3FFU;

    uint32_t *table = ensure_table(directory_index, true);
    if (!table) {
        kernel_panic("Unable to create page table", (uint32_t)directory_index);
    }

    table[table_index] = (uint32_t)(physical_addr & PAGE_ADDRESS_MASK) |
                         (flags | PAGE_FLAG_PRESENT);
    invalidate_page(virtual_addr);
}

void paging_map_range(uintptr_t virtual_addr, uintptr_t physical_addr,
                      size_t length_bytes, uint32_t flags)
{
    if (length_bytes == 0U) {
        return;
    }

    size_t pages = (length_bytes + PAGE_SIZE - 1U) / PAGE_SIZE;
    uintptr_t virt = virtual_addr;
    uintptr_t phys = physical_addr;

    for (size_t i = 0; i < pages; ++i) {
        paging_map_page(virt, phys, flags);
        virt += PAGE_SIZE;
        phys += PAGE_SIZE;
    }
}

void paging_init(void)
{
    uint64_t total_memory = pmm_total_memory_bytes();
    uintptr_t kernel_end_addr = align_up((uintptr_t)&kernel_end, PAGE_SIZE);
    uint64_t identity_limit = IDENTITY_MAP_LIMIT;

    if (total_memory != 0 && total_memory < identity_limit) {
        identity_limit = total_memory;
    }

    if (identity_limit < (uint64_t)kernel_end_addr) {
        identity_limit = kernel_end_addr;
    }

    page_directory = (uint32_t *)pmm_alloc_page();
    if (!page_directory) {
        kernel_panic("Failed to allocate page directory", 0);
    }
    memset(page_directory, 0, PAGE_SIZE);

    identity_map_region((uintptr_t)identity_limit);
    load_page_directory((uintptr_t)page_directory);
    enable_paging();

    console_printf("Paging: identity mapped %u MB\n",
                   (uint32_t)(identity_limit / (1024U * 1024U)));
}
