#pragma once

#include <stdarg.h>
#include <stdint.h>
#include <stddef.h>

void console_init(void);
void console_clear(void);
void console_write(const char *message);
void console_printf(const char *fmt, ...);
