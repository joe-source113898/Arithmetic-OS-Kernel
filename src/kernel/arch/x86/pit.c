#include <arch/x86/pit.h>
#include <arch/x86/io.h>
#include <arch/x86/interrupts.h>
#include <kernel/scheduler.h>

#define PIT_CHANNEL0 0x40
#define PIT_COMMAND  0x43
#define PIT_BASE_FREQUENCY 1193182U

static interrupt_frame_t *pit_irq_handler(interrupt_frame_t *frame)
{
    return scheduler_tick(frame);
}

void pit_init(uint32_t frequency)
{
    if (frequency == 0) {
        frequency = 1000;
    }

    uint32_t divisor = PIT_BASE_FREQUENCY / frequency;
    if (divisor == 0) {
        divisor = 1;
    }

    irq_register_handler(0, pit_irq_handler);

    outb(PIT_COMMAND, 0x36);
    outb(PIT_CHANNEL0, (uint8_t)(divisor & 0xFFU));
    outb(PIT_CHANNEL0, (uint8_t)((divisor >> 8) & 0xFFU));
}
