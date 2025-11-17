#include <multiboot.h>

    .section .multiboot
    .align 4
    .long MULTIBOOT_HEADER_MAGIC
    .long MULTIBOOT_HEADER_FLAGS
    .long -(MULTIBOOT_HEADER_MAGIC + MULTIBOOT_HEADER_FLAGS)

    .section .text
    .global _start
    .extern kernel_entry

_start:
    cli
    mov $kernel_stack_top, %esp
    mov $kernel_stack_top, %ebp

    push %ebx                # multiboot information pointer
    push %eax                # multiboot magic value
    call kernel_entry

.hang:
    cli
    hlt
    jmp .hang

    .section .bss
    .align 16
    .global kernel_stack_bottom
kernel_stack_bottom:
    .space 4096 * 4
    .global kernel_stack_top
kernel_stack_top:
