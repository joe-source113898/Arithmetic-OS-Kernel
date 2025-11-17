#include <kernel/console.h>
#include <string.h>

#define VGA_WIDTH 80
#define VGA_HEIGHT 25
#define VGA_ADDRESS 0xB8000

static uint16_t *const vga_buffer = (uint16_t *)VGA_ADDRESS;
static size_t cursor_row = 0;
static size_t cursor_column = 0;
static uint8_t console_color = 0x0F; /* White on black */

static uint16_t vga_entry(char c)
{
    return (uint16_t)console_color << 8 | (uint8_t)c;
}

static void console_scroll(void)
{
    if (cursor_row < VGA_HEIGHT) {
        return;
    }

    for (size_t row = 1; row < VGA_HEIGHT; ++row) {
        for (size_t col = 0; col < VGA_WIDTH; ++col) {
            vga_buffer[(row - 1) * VGA_WIDTH + col] = vga_buffer[row * VGA_WIDTH + col];
        }
    }

    size_t last_row = VGA_HEIGHT - 1;
    for (size_t col = 0; col < VGA_WIDTH; ++col) {
        vga_buffer[last_row * VGA_WIDTH + col] = vga_entry(' ');
    }

    cursor_row = VGA_HEIGHT - 1;
}

static void console_putc(char c)
{
    if (c == '\n') {
        cursor_column = 0;
        cursor_row++;
        console_scroll();
        return;
    }

    if (c == '\r') {
        cursor_column = 0;
        return;
    }

    if (c == '\b') {
        if (cursor_column > 0) {
            cursor_column--;
        } else if (cursor_row > 0) {
            cursor_row--;
            cursor_column = VGA_WIDTH - 1U;
        }
        vga_buffer[cursor_row * VGA_WIDTH + cursor_column] = vga_entry(' ');
        return;
    }

    vga_buffer[cursor_row * VGA_WIDTH + cursor_column] = vga_entry(c);
    cursor_column++;

    if (cursor_column >= VGA_WIDTH) {
        cursor_column = 0;
        cursor_row++;
    }

    console_scroll();
}

void console_init(void)
{
    console_clear();
}

void console_clear(void)
{
    for (size_t row = 0; row < VGA_HEIGHT; ++row) {
        for (size_t col = 0; col < VGA_WIDTH; ++col) {
            vga_buffer[row * VGA_WIDTH + col] = vga_entry(' ');
        }
    }
    cursor_row = 0;
    cursor_column = 0;
}

void console_write(const char *message)
{
    while (*message) {
        console_putc(*message++);
    }
}

static void console_write_unsigned(uint32_t value, uint32_t base)
{
    char buffer[32];
    size_t index = 0;

    if (value == 0) {
        console_putc('0');
        return;
    }

    while (value > 0 && index < sizeof(buffer)) {
        uint32_t digit = value % base;
        buffer[index++] = (char)((digit < 10) ? ('0' + digit) : ('A' + (digit - 10)));
        value /= base;
    }

    while (index > 0) {
        console_putc(buffer[--index]);
    }
}

static void console_write_signed(int32_t value)
{
    if (value < 0) {
        console_putc('-');
        console_write_unsigned((uint32_t)(-value), 10);
    } else {
        console_write_unsigned((uint32_t)value, 10);
    }
}

static void console_vprintf(const char *fmt, va_list args)
{
    while (*fmt) {
        if (*fmt != '%') {
            console_putc(*fmt++);
            continue;
        }

        ++fmt;
        switch (*fmt) {
        case 'c':
            console_putc((char)va_arg(args, int));
            break;
        case 's':
            console_write(va_arg(args, const char *));
            break;
        case 'd':
        case 'i':
            console_write_signed(va_arg(args, int32_t));
            break;
        case 'u':
            console_write_unsigned(va_arg(args, uint32_t), 10);
            break;
        case 'x':
        case 'X':
            console_write_unsigned(va_arg(args, uint32_t), 16);
            break;
        case '%':
            console_putc('%');
            break;
        default:
            console_putc('%');
            console_putc(*fmt);
            break;
        }
        ++fmt;
    }
}

void console_printf(const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    console_vprintf(fmt, args);
    va_end(args);
}
