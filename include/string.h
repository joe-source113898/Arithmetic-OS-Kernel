#pragma once

#include <stddef.h>
#include <stdint.h>

size_t strlen(const char *str);
void *memset(void *dest, int value, size_t len);
void *memcpy(void *dest, const void *src, size_t len);
int memcmp(const void *lhs, const void *rhs, size_t len);
char *strcpy(char *dest, const char *src);
