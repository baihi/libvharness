#ifndef _FEMTOLIBC_STRING_H
#define _FEMTOLIBC_STRING_H

#include <stddef.h>

size_t strlen(const char *s);

void *memcpy(void *__restrict, const void *__restrict, size_t);

void *memmem(const void *__h0, size_t __k, const void *__n0, size_t __l);

void *memchr(const void *__src, int __c, size_t __n);

int memcmp(const void *__vl, const void *__vr, size_t __n);

#endif
