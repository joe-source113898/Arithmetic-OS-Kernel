#include <kernel/heap.h>
#include <kernel/memory.h>
#include <arch/x86/paging.h>
#include <kernel/panic.h>
#include <kernel/console.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>

#define HEAP_BASE_ADDRESS 0xC0000000U
#define HEAP_SIZE_BYTES   (16U * 1024U * 1024U)
#define HEAP_ALIGNMENT    16U
#define MIN_BLOCK_SIZE    32U
#define HEAP_MAGIC        0xC0DEF00DU

#define MIN_ORDER 0U
#define MAX_ORDER 19U /* (MIN_BLOCK_SIZE << 19) = 16 MB */

typedef struct free_block {
    struct free_block *next;
} free_block_t;

typedef struct alloc_header {
    uint32_t magic;
    uint32_t order;
    uint32_t requested;
} alloc_header_t;

#define HEADER_SIZE ((sizeof(alloc_header_t) + HEAP_ALIGNMENT - 1U) & ~(HEAP_ALIGNMENT - 1U))

static free_block_t *free_lists[MAX_ORDER + 1];
static uintptr_t heap_base = HEAP_BASE_ADDRESS;
static uintptr_t heap_limit = HEAP_BASE_ADDRESS + HEAP_SIZE_BYTES;

static size_t block_size_for_order(size_t order)
{
    return MIN_BLOCK_SIZE << order;
}

static size_t order_for_size(size_t size)
{
    size_t total = size + HEADER_SIZE;
    if (total < MIN_BLOCK_SIZE) {
        total = MIN_BLOCK_SIZE;
    }

    size_t order = MIN_ORDER;
    size_t block = MIN_BLOCK_SIZE;
    while (order < MAX_ORDER && block < total) {
        order++;
        block <<= 1U;
    }

    if (block < total) {
        return MAX_ORDER + 1U;
    }
    return order;
}

static void free_list_push(size_t order, uintptr_t addr)
{
    free_block_t *block = (free_block_t *)addr;
    block->next = free_lists[order];
    free_lists[order] = block;
}

static uintptr_t free_list_pop(size_t order)
{
    free_block_t *block = free_lists[order];
    if (!block) {
        return 0;
    }
    free_lists[order] = block->next;
    return (uintptr_t)block;
}

static bool free_list_remove(size_t order, uintptr_t addr)
{
    free_block_t *prev = NULL;
    free_block_t *current = free_lists[order];
    while (current) {
        if ((uintptr_t)current == addr) {
            if (prev) {
                prev->next = current->next;
            } else {
                free_lists[order] = current->next;
            }
            return true;
        }
        prev = current;
        current = current->next;
    }
    return false;
}

static uintptr_t buddy_address(uintptr_t addr, size_t order)
{
    uintptr_t offset = addr - heap_base;
    uintptr_t buddy_offset = offset ^ block_size_for_order(order);
    return heap_base + buddy_offset;
}

static uintptr_t allocate_block(size_t order)
{
    size_t current = order;
    uintptr_t block = 0;

    while (current <= MAX_ORDER) {
        block = free_list_pop(current);
        if (block != 0U) {
            break;
        }
        current++;
    }

    if (block == 0U) {
        return 0;
    }

    while (current > order) {
        current--;
        uintptr_t buddy = block + block_size_for_order(current);
        free_list_push(current, buddy);
    }
    return block;
}

static void coalesce_and_insert(uintptr_t addr, size_t order)
{
    while (order < MAX_ORDER) {
        uintptr_t buddy = buddy_address(addr, order);
        if (buddy < heap_base || buddy >= heap_limit) {
            break;
        }
        if (!free_list_remove(order, buddy)) {
            break;
        }
        if (buddy < addr) {
            addr = buddy;
        }
        order++;
    }
    free_list_push(order, addr);
}

static void map_heap_pages(void)
{
    uint32_t *kernel_dir = paging_kernel_directory();
    size_t pages = HEAP_SIZE_BYTES / PAGE_SIZE;
    uintptr_t virt = heap_base;

    for (size_t i = 0; i < pages; ++i) {
        void *page = pmm_alloc_page();
        if (!page) {
            kernel_panic("Kernel heap out of physical memory", 0);
        }
        paging_map_page(kernel_dir, virt, (uintptr_t)page,
                        PAGE_FLAG_PRESENT | PAGE_FLAG_RW);
        memset((void *)virt, 0, PAGE_SIZE);
        virt += PAGE_SIZE;
    }
}

void heap_init(void)
{
    memset(free_lists, 0, sizeof(free_lists));
    map_heap_pages();
    free_list_push(MAX_ORDER, heap_base);
    console_printf("Heap: base=0x%x limit=0x%x (buddy allocator)\n",
                   (uint32_t)heap_base, (uint32_t)heap_limit);
}

void *kmalloc(size_t size)
{
    if (size == 0U) {
        size = HEAP_ALIGNMENT;
    }

    size = (size + HEAP_ALIGNMENT - 1U) & ~(HEAP_ALIGNMENT - 1U);
    size_t order = order_for_size(size);
    if (order > MAX_ORDER) {
        return NULL;
    }

    uintptr_t block = allocate_block(order);
    if (block == 0U) {
        return NULL;
    }

    alloc_header_t *header = (alloc_header_t *)block;
    header->magic = HEAP_MAGIC;
    header->order = (uint32_t)order;
    header->requested = (uint32_t)size;

    return (void *)(block + HEADER_SIZE);
}

void kfree(void *ptr)
{
    if (!ptr) {
        return;
    }

    uintptr_t addr = (uintptr_t)ptr;
    if (addr < heap_base + HEADER_SIZE || addr >= heap_limit) {
        kernel_panic("kfree outside heap", (uint32_t)addr);
    }

    alloc_header_t *header = (alloc_header_t *)(addr - HEADER_SIZE);
    if (header->magic != HEAP_MAGIC) {
        kernel_panic("kfree detected corrupted header", header->magic);
    }

    size_t order = header->order;
    header->magic = 0;
    uintptr_t block_addr = (uintptr_t)header;
    coalesce_and_insert(block_addr, order);
}

void *kcalloc(size_t count, size_t size)
{
    if (count == 0U || size == 0U) {
        count = size = 1U;
    }

    size_t total = count * size;
    if (size != 0U && total / size != count) {
        return NULL;
    }

    void *ptr = kmalloc(total);
    if (ptr) {
        memset(ptr, 0, total);
    }
    return ptr;
}
