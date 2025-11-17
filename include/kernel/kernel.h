#pragma once

#include <multiboot.h>
#include <stdint.h>

void kernel_entry(uint32_t multiboot_magic, multiboot_info_t *multiboot_info);
void kernel_main(multiboot_info_t *multiboot_info);
