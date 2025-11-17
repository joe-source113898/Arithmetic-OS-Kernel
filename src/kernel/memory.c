#include <kernel/memory.h>
#include <kernel/console.h>
#include <kernel/panic.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define MAX_MEMORY_REGIONS 32U

typedef struct {
    uintptr_t base;
    uintptr_t end;
} memory_region_t;

extern uint8_t kernel_end;

static memory_region_t regions[MAX_MEMORY_REGIONS];
static size_t region_count = 0;
static size_t current_region = 0;
static uintptr_t region_cursor = 0;
static uintptr_t free_list_head = 0;
static uint64_t usable_bytes = 0;
static uint64_t allocated_bytes = 0;

static uintptr_t align_up(uintptr_t value, uintptr_t alignment)
{
    return (value + alignment - 1U) & ~(alignment - 1U);
}

static uintptr_t align_down(uintptr_t value, uintptr_t alignment)
{
    return value & ~(alignment - 1U);
}

static void add_region(uintptr_t base, uintptr_t end)
{
    if (base >= end || region_count >= MAX_MEMORY_REGIONS) {
        return;
    }

    size_t index = region_count;
    while (index > 0 && regions[index - 1U].base > base) {
        regions[index] = regions[index - 1U];
        index--;
    }

    regions[index].base = base;
    regions[index].end = end;
    region_count++;
}

static void parse_memory_map(multiboot_info_t *info, uintptr_t kernel_end_addr)
{
    uintptr_t mmap_current = (uintptr_t)info->mmap_addr;
    uintptr_t mmap_end = mmap_current + info->mmap_length;

    while (mmap_current < mmap_end) {
        multiboot_mmap_entry_t *entry = (multiboot_mmap_entry_t *)mmap_current;
        if (entry->type == MULTIBOOT_MEMORY_AVAILABLE) {
            uint64_t entry_base = entry->addr;
            uint64_t entry_end = entry->addr + entry->len;

            if (entry_end <= (uint64_t)kernel_end_addr) {
                mmap_current += entry->size + sizeof(entry->size);
                continue;
            }

            if (entry_base < (uint64_t)kernel_end_addr) {
                entry_base = (uint64_t)kernel_end_addr;
            }

            if (entry_end > UINT32_MAX) {
                entry_end = UINT32_MAX;
            }

            if (entry_base >= entry_end) {
                mmap_current += entry->size + sizeof(entry->size);
                continue;
            }

            uintptr_t start = align_up((uintptr_t)entry_base, PAGE_SIZE);
            uintptr_t end = align_down((uintptr_t)entry_end, PAGE_SIZE);
            if (start < end) {
                usable_bytes += (uint64_t)(end - start);
            }
            add_region(start, end);
        }

        mmap_current += entry->size + sizeof(entry->size);
    }
}

static void fallback_region(uint32_t mem_upper_kb, uintptr_t kernel_end_addr)
{
    uint64_t top_of_memory = (uint64_t)(mem_upper_kb + 1024U) * 1024ULL;
    if (top_of_memory <= (uint64_t)kernel_end_addr) {
        kernel_panic("No usable RAM detected", 0);
    }

    uintptr_t start = align_up(kernel_end_addr, PAGE_SIZE);
    uintptr_t end = align_down((uintptr_t)top_of_memory, PAGE_SIZE);
    usable_bytes = end - start;
    add_region(start, end);
}

static bool advance_region(void)
{
    while (current_region < region_count &&
           region_cursor >= regions[current_region].end) {
        current_region++;
        if (current_region < region_count) {
            region_cursor = regions[current_region].base;
        }
    }

    return current_region < region_count;
}

void memory_init(multiboot_info_t *info)
{
    if (!info) {
        kernel_panic("Missing Multiboot info", 0);
    }

    usable_bytes = 0;
    allocated_bytes = 0;
    region_count = 0;
    current_region = 0;
    region_cursor = 0;
    free_list_head = 0;

    uintptr_t kernel_end_addr = align_up((uintptr_t)&kernel_end, PAGE_SIZE);

    if (info->flags & MULTIBOOT_INFO_FLAG_MMAP) {
        parse_memory_map(info, kernel_end_addr);
    } else {
        fallback_region(info->mem_upper, kernel_end_addr);
    }

    if (region_count == 0) {
        kernel_panic("No usable memory regions", 0);
    }

    region_cursor = regions[0].base;

    uint32_t usable_kb = (uint32_t)(usable_bytes / 1024ULL);
    console_printf("PMM: %u regions, %u KB usable\n",
                   (uint32_t)region_count, usable_kb);
}

void *pmm_alloc_page(void)
{
    if (free_list_head != 0) {
        uintptr_t page = free_list_head;
        free_list_head = *((uintptr_t *)page);
        allocated_bytes += PAGE_SIZE;
        return (void *)page;
    }

    if (!advance_region()) {
        return NULL;
    }

    uintptr_t page = region_cursor;
    region_cursor += PAGE_SIZE;
    allocated_bytes += PAGE_SIZE;
    return (void *)page;
}

void pmm_free_page(void *addr)
{
    if (!addr) {
        return;
    }

    uintptr_t page = (uintptr_t)addr;
    if ((page & (PAGE_SIZE - 1U)) != 0U) {
        kernel_panic("Attempt to free unaligned page", (uint32_t)page);
    }

    *((uintptr_t *)page) = free_list_head;
    free_list_head = page;
    if (allocated_bytes >= PAGE_SIZE) {
        allocated_bytes -= PAGE_SIZE;
    }
}

uint64_t pmm_total_memory_bytes(void)
{
    return usable_bytes;
}

uint64_t pmm_free_memory_bytes(void)
{
    if (usable_bytes < allocated_bytes) {
        return 0;
    }
    return usable_bytes - allocated_bytes;
}
