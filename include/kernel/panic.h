#pragma once

#include <stdint.h>

void kernel_panic(const char *message, uint32_t error_code);
