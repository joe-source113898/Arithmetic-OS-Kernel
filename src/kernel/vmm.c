#include <kernel/vmm.h>
#include <arch/x86/paging.h>
#include <kernel/memory.h>
#include <kernel/heap.h>
#include <kernel/panic.h>
#include <string.h>

#define PDE_COUNT 1024U

static address_space_t kernel_space;

static size_t bytes_to_pde_count(size_t bytes)
{
    size_t per_table = PAGE_SIZE * 1024U;
    size_t count = bytes / per_table;
    if ((bytes % per_table) != 0U) {
        count++;
    }
    return count;
}

static void copy_kernel_regions(uint32_t *dest)
{
    uint32_t *kernel_dir = paging_kernel_directory();
    size_t identity_tables = bytes_to_pde_count(paging_kernel_identity_size());
    if (identity_tables > PDE_COUNT) {
        identity_tables = PDE_COUNT;
    }

    for (size_t i = 0; i < identity_tables; ++i) {
        dest[i] = kernel_dir[i];
    }

    size_t kernel_index = KERNEL_VIRT_BASE >> 22;
    for (size_t i = kernel_index; i < PDE_COUNT; ++i) {
        dest[i] = kernel_dir[i];
    }
}

void vmm_init(void)
{
    kernel_space.page_directory = paging_kernel_directory();
}

address_space_t *vmm_kernel_address_space(void)
{
    return &kernel_space;
}

address_space_t *vmm_create_address_space(void)
{
    address_space_t *space = (address_space_t *)kmalloc(sizeof(address_space_t));
    if (!space) {
        return NULL;
    }
    memset(space, 0, sizeof(*space));

    uint32_t *directory = (uint32_t *)pmm_alloc_page();
    if (!directory) {
        kfree(space);
        return NULL;
    }
    memset(directory, 0, PAGE_SIZE);
    copy_kernel_regions(directory);

    space->page_directory = directory;
    return space;
}

void vmm_destroy_address_space(address_space_t *space)
{
    if (!space || space == &kernel_space) {
        return;
    }

    if (space->page_directory) {
        pmm_free_page(space->page_directory);
    }
    kfree(space);
}

void vmm_switch_to(address_space_t *space)
{
    if (!space || !space->page_directory) {
        paging_switch_directory(paging_kernel_directory());
        return;
    }
    paging_switch_directory(space->page_directory);
}

int vmm_map(address_space_t *space, uintptr_t virtual_addr,
            uintptr_t physical_addr, uint32_t flags)
{
    if (!space || !space->page_directory) {
        return -1;
    }

    paging_map_page(space->page_directory, virtual_addr, physical_addr, flags);
    return 0;
}

void vmm_unmap(address_space_t *space, uintptr_t virtual_addr)
{
    if (!space || !space->page_directory) {
        return;
    }
    paging_unmap_page(space->page_directory, virtual_addr);
}

uintptr_t vmm_resolve(address_space_t *space, uintptr_t virtual_addr)
{
    if (!space || !space->page_directory) {
        return 0;
    }
    return paging_resolve(space->page_directory, virtual_addr);
}
