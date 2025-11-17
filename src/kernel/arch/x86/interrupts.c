#include <arch/x86/interrupts.h>
#include <arch/x86/idt.h>
#include <arch/x86/pic.h>
#include <kernel/console.h>
#include <kernel/panic.h>
#include <string.h>

static interrupt_handler_t exception_handlers[32];
static irq_handler_t irq_handlers[16];

void interrupts_register_handler(uint8_t vector, interrupt_handler_t handler)
{
    if (vector < 32) {
        exception_handlers[vector] = handler;
    }
}

void irq_register_handler(uint8_t irq_line, irq_handler_t handler)
{
    if (irq_line < 16) {
        irq_handlers[irq_line] = handler;
    }
}

interrupt_frame_t *isr_dispatch(interrupt_frame_t *frame)
{
    if (frame->int_no < 32U) {
        interrupt_handler_t handler = exception_handlers[frame->int_no];
        if (handler) {
            return handler(frame);
        }
        console_printf("Unhandled exception %u (err=%u)\n", frame->int_no, frame->err_code);
        kernel_panic("CPU exception", frame->int_no);
        return frame;
    }

    if (frame->int_no >= 32U && frame->int_no < 48U) {
        uint8_t irq = (uint8_t)(frame->int_no - 32U);
        irq_handler_t handler = irq_handlers[irq];
        if (handler) {
            frame = handler(frame);
        }
        pic_send_eoi(irq);
        return frame;
    }

    console_printf("Spurious interrupt vector=%u\n", frame->int_no);
    return frame;
}

void interrupts_init(void)
{
    memset(exception_handlers, 0, sizeof(exception_handlers));
    memset(irq_handlers, 0, sizeof(irq_handlers));

    pic_remap(0x20, 0x28);
    idt_init();
}

void interrupts_enable(void)
{
    __asm__ volatile ("sti");
}

void interrupts_disable(void)
{
    __asm__ volatile ("cli");
}
