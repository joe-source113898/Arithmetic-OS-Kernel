#include <arch/x86/keyboard.h>
#include <arch/x86/io.h>
#include <arch/x86/interrupts.h>
#include <arch/x86/pic.h>
#include <stddef.h>

#define KEYBOARD_DATA_PORT 0x60
#define KEYBOARD_STATUS_PORT 0x64

#define RING_BUFFER_SIZE 128

static volatile uint8_t buffer[RING_BUFFER_SIZE];
static volatile size_t buffer_head = 0;
static volatile size_t buffer_tail = 0;

static int shift_active = 0;
static int extended_code = 0;

static const uint8_t scancode_to_char[128] = {
    0,  27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
    '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n', 0,
    'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`', 0, '\\',
    'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0, '*', 0, ' ',
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

static const uint8_t scancode_to_char_shift[128] = {
    0,  27, '!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '_', '+', '\b',
    '\t', 'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '{', '}', '\n', 0,
    'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':', '"', '~', 0, '|',
    'Z', 'X', 'C', 'V', 'B', 'N', 'M', '<', '>', '?', 0, '*', 0, ' ',
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

static void buffer_push(uint8_t value)
{
    size_t next_head = (buffer_head + 1U) % RING_BUFFER_SIZE;
    if (next_head == buffer_tail) {
        return;
    }
    buffer[buffer_head] = value;
    buffer_head = next_head;
}

static int buffer_pop(void)
{
    if (buffer_head == buffer_tail) {
        return -1;
    }
    uint8_t value = buffer[buffer_tail];
    buffer_tail = (buffer_tail + 1U) % RING_BUFFER_SIZE;
    return (int)value;
}

static interrupt_frame_t *keyboard_isr(interrupt_frame_t *frame)
{
    uint8_t status = inb(KEYBOARD_STATUS_PORT);
    if ((status & 0x01U) == 0) {
        return frame;
    }

    uint8_t scancode = inb(KEYBOARD_DATA_PORT);

    if (scancode == 0xE0U || scancode == 0xE1U) {
        extended_code = 1;
        return frame;
    }

    int key_released = (scancode & 0x80U) != 0;
    uint8_t code = (uint8_t)(scancode & 0x7FU);

    if (code == 0x2AU || code == 0x36U) {
        if (key_released) {
            shift_active = 0;
        } else {
            shift_active = 1;
        }
        extended_code = 0;
        return frame;
    }

    if (key_released) {
        extended_code = 0;
        return frame;
    }

    uint8_t ch = shift_active ? scancode_to_char_shift[code] : scancode_to_char[code];

    if (ch != 0) {
        buffer_push(ch);
    }

    extended_code = 0;
    return frame;
}

void keyboard_init(void)
{
    buffer_head = 0;
    buffer_tail = 0;
    shift_active = 0;
    extended_code = 0;

    irq_register_handler(1, keyboard_isr);
    pic_clear_mask(1);
}

int keyboard_has_char(void)
{
    return buffer_head != buffer_tail;
}

int keyboard_read_char(void)
{
    interrupts_disable();
    int value = buffer_pop();
    interrupts_enable();
    return value;
}

int keyboard_read_char_blocking(void)
{
    for (;;) {
        int ch = keyboard_read_char();
        if (ch >= 0) {
            return ch;
        }
        __asm__ volatile("hlt");
    }
}
