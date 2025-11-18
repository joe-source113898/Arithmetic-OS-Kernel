#include <kernel/heap.h>
#include <kernel/memory.h>
#include <arch/x86/paging.h>
#include <kernel/panic.h>
#include <kernel/console.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define KERNEL_HEAP_BASE  0xC0000000U
#define KERNEL_HEAP_LIMIT 0xC1000000U
#define HEAP_ALIGNMENT    16U
#define HEAP_INITIAL_PAGES 16U
#define HEAP_EXPAND_PAGES   8U

typedef struct heap_block {
    size_t size;
    bool free;
    struct heap_block *next;
    struct heap_block *prev;
} heap_block_t;

#define BLOCK_HEADER_SIZE ((sizeof(heap_block_t) + HEAP_ALIGNMENT - 1U) & ~(HEAP_ALIGNMENT - 1U))
#define BLOCK_MIN_SIZE    (HEAP_ALIGNMENT * 2U)

static heap_block_t *heap_head = NULL;
static uintptr_t heap_region_end = KERNEL_HEAP_BASE;

static size_t align_size(size_t size)
{
    if (size == 0U) {
        return HEAP_ALIGNMENT;
    }
    return (size + HEAP_ALIGNMENT - 1U) & ~(HEAP_ALIGNMENT - 1U);
}

static heap_block_t *payload_to_block(void *ptr)
{
    return (heap_block_t *)((uintptr_t)ptr - BLOCK_HEADER_SIZE);
}

static void *block_to_payload(heap_block_t *block)
{
    return (void *)((uintptr_t)block + BLOCK_HEADER_SIZE);
}

static heap_block_t *get_tail(void)
{
    heap_block_t *current = heap_head;
    heap_block_t *previous = NULL;
    while (current) {
        previous = current;
        current = current->next;
    }
    return previous;
}

static void map_new_pages(uintptr_t start, size_t pages)
{
    for (size_t i = 0; i < pages; ++i) {
        void *page = pmm_alloc_page();
        if (!page) {
            kernel_panic("Kernel heap out of physical memory", 0);
        }
        paging_map_page(start + i * PAGE_SIZE, (uintptr_t)page,
                        PAGE_FLAG_PRESENT | PAGE_FLAG_RW);
    }
}

static heap_block_t *append_region(size_t bytes)
{
    size_t aligned_bytes = (bytes + PAGE_SIZE - 1U) & ~(PAGE_SIZE - 1U);
    size_t pages = aligned_bytes / PAGE_SIZE;
    if (pages == 0U) {
        pages = 1U;
        aligned_bytes = PAGE_SIZE;
    }

    uintptr_t region_start = heap_region_end;
    uintptr_t region_end = heap_region_end + aligned_bytes;

    if (region_end > KERNEL_HEAP_LIMIT) {
        kernel_panic("Kernel heap exceeded limit", 0);
    }

    map_new_pages(region_start, pages);
    heap_region_end = region_end;

    heap_block_t *block = (heap_block_t *)region_start;
    block->size = aligned_bytes - BLOCK_HEADER_SIZE;
    block->free = true;
    block->next = NULL;
    block->prev = NULL;

    heap_block_t *tail = get_tail();
    if (!tail) {
        heap_head = block;
    } else {
        block->prev = tail;
        tail->next = block;
    }
    return block;
}

static void split_block(heap_block_t *block, size_t size)
{
    if (block->size <= size + BLOCK_HEADER_SIZE + BLOCK_MIN_SIZE) {
        return;
    }

    uintptr_t new_block_addr = (uintptr_t)block_to_payload(block) + size;
    heap_block_t *new_block = (heap_block_t *)new_block_addr;
    new_block->size = block->size - size - BLOCK_HEADER_SIZE;
    new_block->free = true;
    new_block->next = block->next;
    new_block->prev = block;

    if (new_block->next) {
        new_block->next->prev = new_block;
    }

    block->size = size;
    block->next = new_block;
}

static void coalesce(heap_block_t *block)
{
    if (block->next && block->next->free) {
        heap_block_t *next = block->next;
        block->size += BLOCK_HEADER_SIZE + next->size;
        block->next = next->next;
        if (block->next) {
            block->next->prev = block;
        }
    }

    if (block->prev && block->prev->free) {
        heap_block_t *prev = block->prev;
        prev->size += BLOCK_HEADER_SIZE + block->size;
        prev->next = block->next;
        if (block->next) {
            block->next->prev = prev;
        }
        block = prev;
    }
}

static heap_block_t *find_block(size_t size)
{
    heap_block_t *current = heap_head;
    while (current) {
        if (current->free && current->size >= size) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

static heap_block_t *ensure_block(size_t size)
{
    heap_block_t *block = find_block(size);
    if (block) {
        return block;
    }

    size_t grow_bytes = size + BLOCK_HEADER_SIZE;
    size_t min_bytes = HEAP_EXPAND_PAGES * PAGE_SIZE;
    if (grow_bytes < min_bytes) {
        grow_bytes = min_bytes;
    }

    block = append_region(grow_bytes);
    if (!block) {
        kernel_panic("Unable to expand kernel heap", 0);
    }
    return block;
}

void heap_init(void)
{
    heap_head = NULL;
    heap_region_end = KERNEL_HEAP_BASE;
    append_region(HEAP_INITIAL_PAGES * PAGE_SIZE);
    console_printf("Heap: base=0x%x limit=0x%x\n",
                   KERNEL_HEAP_BASE, KERNEL_HEAP_LIMIT);
}

void *kmalloc(size_t size)
{
    size_t aligned = align_size(size);
    heap_block_t *block = ensure_block(aligned);
    split_block(block, aligned);
    block->free = false;
    return block_to_payload(block);
}

void kfree(void *ptr)
{
    if (!ptr) {
        return;
    }

    heap_block_t *block = payload_to_block(ptr);
    block->free = true;
    coalesce(block);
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
