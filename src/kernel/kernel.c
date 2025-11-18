#include <kernel/kernel.h>
#include <stdint.h>
#include <arch/x86/gdt.h>
#include <arch/x86/paging.h>
#include <arch/x86/interrupts.h>
#include <arch/x86/pit.h>
#include <arch/x86/keyboard.h>
#include <kernel/console.h>
#include <kernel/scheduler.h>
#include <kernel/arithmetic.h>
#include <kernel/panic.h>
#include <kernel/memory.h>
#include <kernel/heap.h>
#include <kernel/vmm.h>

void kernel_main(multiboot_info_t *multiboot_info)
{
    (void)multiboot_info;

    console_init();
    console_printf("Arithmetic OS kernel starting...\n");

    memory_init(multiboot_info);
    paging_init();
    heap_init();
    vmm_init();
    gdt_init();
    interrupts_init();
    scheduler_init();

    keyboard_init();
    arithmetic_shell_start();

    pit_init(100); /* 100 Hz */
    console_printf("Scheduler online\n");
    scheduler_start();

    for (;;) {
        __asm__ volatile ("hlt");
    }
}
