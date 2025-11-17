#pragma once

#include <stdint.h>

typedef struct interrupt_frame {
    uint32_t gs;
    uint32_t fs;
    uint32_t es;
    uint32_t ds;
    uint32_t edi;
    uint32_t esi;
    uint32_t ebp;
    uint32_t esp;
    uint32_t ebx;
    uint32_t edx;
    uint32_t ecx;
    uint32_t eax;
    uint32_t int_no;
    uint32_t err_code;
    uint32_t eip;
    uint32_t cs;
    uint32_t eflags;
} interrupt_frame_t;

typedef interrupt_frame_t *(*interrupt_handler_t)(interrupt_frame_t *frame);

typedef interrupt_frame_t *(*irq_handler_t)(interrupt_frame_t *frame);

void interrupts_init(void);
void interrupts_register_handler(uint8_t vector, interrupt_handler_t handler);
void irq_register_handler(uint8_t irq_line, irq_handler_t handler);
void interrupts_enable(void);
void interrupts_disable(void);

interrupt_frame_t *isr_dispatch(interrupt_frame_t *frame);
