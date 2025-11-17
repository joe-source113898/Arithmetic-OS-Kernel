#include <arch/x86/idt.h>
#include <arch/x86/gdt.h>
#include <stdint.h>
#include <string.h>

extern void idt_load(uint32_t idt_ptr_address);

extern void isr0(void);
extern void isr1(void);
extern void isr2(void);
extern void isr3(void);
extern void isr4(void);
extern void isr5(void);
extern void isr6(void);
extern void isr7(void);
extern void isr8(void);
extern void isr9(void);
extern void isr10(void);
extern void isr11(void);
extern void isr12(void);
extern void isr13(void);
extern void isr14(void);
extern void isr15(void);
extern void isr16(void);
extern void isr17(void);
extern void isr18(void);
extern void isr19(void);
extern void isr20(void);
extern void isr21(void);
extern void isr22(void);
extern void isr23(void);
extern void isr24(void);
extern void isr25(void);
extern void isr26(void);
extern void isr27(void);
extern void isr28(void);
extern void isr29(void);
extern void isr30(void);
extern void isr31(void);
extern void isr32(void);
extern void isr33(void);
extern void isr34(void);
extern void isr35(void);
extern void isr36(void);
extern void isr37(void);
extern void isr38(void);
extern void isr39(void);
extern void isr40(void);
extern void isr41(void);
extern void isr42(void);
extern void isr43(void);
extern void isr44(void);
extern void isr45(void);
extern void isr46(void);
extern void isr47(void);

static idt_entry_t idt_entries[256];
static idt_ptr_t idt_descriptor;

static void idt_set_gate(uint8_t num, uint32_t base, uint16_t selector, uint8_t flags)
{
    idt_entries[num].base_low = (uint16_t)(base & 0xFFFFU);
    idt_entries[num].base_high = (uint16_t)((base >> 16) & 0xFFFFU);
    idt_entries[num].selector = selector;
    idt_entries[num].zero = 0;
    idt_entries[num].type_attr = flags;
}

void idt_init(void)
{
    idt_descriptor.limit = sizeof(idt_entries) - 1;
    idt_descriptor.base = (uint32_t)&idt_entries;

    memset(idt_entries, 0, sizeof(idt_entries));

    idt_set_gate(0, (uint32_t)isr0, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(1, (uint32_t)isr1, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(2, (uint32_t)isr2, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(3, (uint32_t)isr3, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(4, (uint32_t)isr4, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(5, (uint32_t)isr5, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(6, (uint32_t)isr6, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(7, (uint32_t)isr7, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(8, (uint32_t)isr8, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(9, (uint32_t)isr9, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(10, (uint32_t)isr10, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(11, (uint32_t)isr11, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(12, (uint32_t)isr12, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(13, (uint32_t)isr13, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(14, (uint32_t)isr14, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(15, (uint32_t)isr15, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(16, (uint32_t)isr16, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(17, (uint32_t)isr17, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(18, (uint32_t)isr18, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(19, (uint32_t)isr19, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(20, (uint32_t)isr20, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(21, (uint32_t)isr21, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(22, (uint32_t)isr22, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(23, (uint32_t)isr23, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(24, (uint32_t)isr24, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(25, (uint32_t)isr25, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(26, (uint32_t)isr26, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(27, (uint32_t)isr27, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(28, (uint32_t)isr28, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(29, (uint32_t)isr29, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(30, (uint32_t)isr30, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(31, (uint32_t)isr31, GDT_KERNEL_CODE, 0x8EU);

    idt_set_gate(32, (uint32_t)isr32, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(33, (uint32_t)isr33, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(34, (uint32_t)isr34, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(35, (uint32_t)isr35, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(36, (uint32_t)isr36, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(37, (uint32_t)isr37, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(38, (uint32_t)isr38, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(39, (uint32_t)isr39, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(40, (uint32_t)isr40, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(41, (uint32_t)isr41, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(42, (uint32_t)isr42, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(43, (uint32_t)isr43, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(44, (uint32_t)isr44, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(45, (uint32_t)isr45, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(46, (uint32_t)isr46, GDT_KERNEL_CODE, 0x8EU);
    idt_set_gate(47, (uint32_t)isr47, GDT_KERNEL_CODE, 0x8EU);

    idt_load((uint32_t)&idt_descriptor);
}
