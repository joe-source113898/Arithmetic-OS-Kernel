#include <arch/x86/paging.h>
#include <kernel/memory.h>
#include <kernel/panic.h>
#include <kernel/console.h>
#include <stddef.h>
#include <string.h>
#include <stdint.h>

#define PAGE_FLAG_PRESENT 0x001U
#define PAGE_FLAG_RW      0x002U
#define IDENTITY_MAP_LIMIT (64U * 1024U * 1024U)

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
    size_t total_pages = (limit + PAGE_SIZE - 1U) / PAGE_SIZE;
    size_t tables_needed = (total_pages + 1023U) / 1024U;
    uintptr_t phys = 0;

    for (size_t table_index = 0; table_index < tables_needed; ++table_index) {
        if (total_pages == 0) {
            break;
        }
        uint32_t *page_table = (uint32_t *)pmm_alloc_page();
        if (!page_table) {
            kernel_panic("Out of memory when building page table", 0);
        }

        memset(page_table, 0, PAGE_SIZE);
        page_directory[table_index] =
            (uint32_t)(uintptr_t)page_table | PAGE_FLAG_PRESENT | PAGE_FLAG_RW;

        for (size_t entry = 0; entry < 1024U && total_pages > 0; ++entry) {
            page_table[entry] = (uint32_t)phys | PAGE_FLAG_PRESENT | PAGE_FLAG_RW;
            phys += PAGE_SIZE;
            total_pages--;
        }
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
