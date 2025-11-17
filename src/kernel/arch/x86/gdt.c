#include <arch/x86/gdt.h>

typedef struct __attribute__((packed)) {
    uint16_t limit_low;
    uint16_t base_low;
    uint8_t base_middle;
    uint8_t access;
    uint8_t granularity;
    uint8_t base_high;
} gdt_entry_t;

typedef struct __attribute__((packed)) {
    uint16_t limit;
    uint32_t base;
} gdt_ptr_t;

extern void gdt_flush(uint32_t gdtr_address);

static gdt_entry_t gdt_table[3];
static gdt_ptr_t gdt_ptr;

static void gdt_set_entry(int index, uint32_t base, uint32_t limit, uint8_t access, uint8_t granularity)
{
    gdt_table[index].base_low = (uint16_t)(base & 0xFFFFU);
    gdt_table[index].base_middle = (uint8_t)((base >> 16) & 0xFFU);
    gdt_table[index].base_high = (uint8_t)((base >> 24) & 0xFFU);

    gdt_table[index].limit_low = (uint16_t)(limit & 0xFFFFU);
    gdt_table[index].granularity = (uint8_t)((limit >> 16) & 0x0FU);

    gdt_table[index].granularity |= granularity & 0xF0U;
    gdt_table[index].access = access;
}

void gdt_init(void)
{
    gdt_ptr.limit = sizeof(gdt_table) - 1;
    gdt_ptr.base = (uint32_t)&gdt_table;

    gdt_set_entry(0, 0, 0, 0, 0);                    /* Null segment */
    gdt_set_entry(1, 0, 0xFFFFF, 0x9AU, 0xC0U);      /* Code segment */
    gdt_set_entry(2, 0, 0xFFFFF, 0x92U, 0xC0U);      /* Data segment */

    gdt_flush((uint32_t)&gdt_ptr);
}
