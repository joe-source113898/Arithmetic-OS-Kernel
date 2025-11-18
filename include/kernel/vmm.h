#pragma once

#include <stdint.h>
#include <stddef.h>

typedef struct address_space {
    uint32_t *page_directory;
} address_space_t;

void vmm_init(void);
address_space_t *vmm_kernel_address_space(void);
address_space_t *vmm_create_address_space(void);
void vmm_destroy_address_space(address_space_t *space);
void vmm_switch_to(address_space_t *space);
int vmm_map(address_space_t *space, uintptr_t virtual_addr, uintptr_t physical_addr, uint32_t flags);
void vmm_unmap(address_space_t *space, uintptr_t virtual_addr);
uintptr_t vmm_resolve(address_space_t *space, uintptr_t virtual_addr);
