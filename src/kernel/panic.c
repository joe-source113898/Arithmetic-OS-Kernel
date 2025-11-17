#include <kernel/panic.h>
#include <arch/x86/interrupts.h>
#include <kernel/console.h>

void kernel_panic(const char *message, uint32_t error_code)
{
    interrupts_disable();
    console_printf("\n*** KERNEL PANIC ***\n");
    console_printf("Message: %s\n", message ? message : "<no message>");
    console_printf("Error code: 0x%x\n", error_code);

    for (;;) {
        __asm__ volatile ("cli; hlt");
    }
}
