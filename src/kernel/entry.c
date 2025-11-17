#include <kernel/kernel.h>
#include <kernel/panic.h>

#define UNUSED(x) (void)(x)

static void halt_forever(void)
{
    for (;;) {
        __asm__ volatile("cli; hlt");
    }
}

void kernel_entry(uint32_t multiboot_magic, multiboot_info_t *multiboot_info)
{
    if (multiboot_magic != MULTIBOOT_BOOTLOADER_MAGIC) {
        kernel_panic("Invalid multiboot magic", multiboot_magic);
    }

    kernel_main(multiboot_info);
    halt_forever();
}
