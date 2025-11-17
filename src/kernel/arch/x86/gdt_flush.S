#include <arch/x86/gdt.h>

    .text
    .global gdt_flush

gdt_flush:
    mov 4(%esp), %eax
    lgdt (%eax)

    mov $GDT_KERNEL_DATA, %ax
    mov %ax, %ds
    mov %ax, %es
    mov %ax, %fs
    mov %ax, %gs
    mov %ax, %ss

    ljmp $GDT_KERNEL_CODE, $gdt_flush_label

gdt_flush_label:
    ret
