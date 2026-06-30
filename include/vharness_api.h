/*
 * libvharness unified API
 *
 * the underlying functions are API-specific, and must be implemented for
 * every libvharness-compatible API.
 */

#ifndef VHARNESS_API_H
#define VHARNESS_API_H

#include <stddef.h>
#include <stdarg.h>

#include "platform.h"
#include "compiler_common.h"

enum vharness_exitcode {
    VHARNESS_OK = 1,
    VHARNESS_CRASH,
};

void vharness_api_vprintf(const char *fmt, va_list ap);
vword vharness_api_start_phys(volatile char* input_buf, vword max_len);
vword vharness_api_start_virt(volatile char* input_buf, vword max_len);
void vharness_api_end(enum vharness_exitcode err);

void vharness_api_trace_vaddr(void* addr, size_t len);

#endif
