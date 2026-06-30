#ifndef VHARNESS_H
#define VHARNESS_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "vharness_api.h"

// Two functions:
//
//      get the value as arg, returns true if enough input remains and
//      false if starving (not enough input to fill val).
// bool vharness_get_<name>_inplace(struct vharness* vh, ty *val);
//
//      will exit the fuzzer with OK feedback if not enough input remains.
// ty vharness_get_<name>(struct vharness* vh);
#define VHARNESS_DECL_GET(ty, name) \
    bool vharness_get_ ## name ## _inplace(struct vharness* vh, ty *val); \
    ty vharness_get_ ## name(struct vharness* vh);

#define VHARNESS_GET(ty, name)                                  \
    bool vharness_get_ ## name ## _inplace(struct vharness* vh, ty *val) {  \
        return vharness_get_buf(vh, val, sizeof(ty));           \
    }                                                           \
                                                                \
    ty vharness_get_ ## name(struct vharness* vh) {             \
        ty val;                                                 \
        if (!vharness_get_buf(vh, &val, sizeof(ty))) {          \
            vharness_end(VHARNESS_OK);                          \
        }                                                       \
        return val;                                             \
    }

struct vharness {
  volatile char *input;
  size_t input_max_size;
  size_t input_size;
  size_t pos;
  bool starving;
};

/*
 * vharness driver functions
 *
 * call chain:
 *  1. vharness_init: initialize the vharness_struct
 *  2. vharness_start: fill the vharness struct with the input
 *  3. vharness_* (input handling) to get some (structured) input from the main buffer
 *  3. vharness_end: return to fuzzer with errcode.
 */

struct vharness vharness_init(volatile char* input_buf, const size_t max_len);
void vharness_start(struct vharness* vh);
void vharness_end(enum vharness_exitcode err);

/*
 * input handling
 *
 * all input handling function returns a bool:
 * - non-0 if enough space remains in the main buffer and the operation succeeded
 * - 0 (false) if not enough input remains in the main buffer
 */

// remaining bytes in the input before reaching the end
size_t vharness_remaining_size(struct vharness *vh);

// copy bytes from the input in the buffer in parameter
bool vharness_get_buf(struct vharness *vh, void *buf, size_t buf_len);

// returns a pointer directly in the input buffer with the specified len
// returns NULL if not enough space remains in the input
char* vharness_get_buf_inplace(struct vharness *vh, size_t buf_len);

VHARNESS_DECL_GET(bool, bool);

VHARNESS_DECL_GET(uint8_t, u8);
VHARNESS_DECL_GET(int8_t, i8);

VHARNESS_DECL_GET(uint16_t, u16);
VHARNESS_DECL_GET(int16_t, i16);

VHARNESS_DECL_GET(uint32_t, u32);
VHARNESS_DECL_GET(int32_t, i32);

VHARNESS_DECL_GET(int, int);
VHARNESS_DECL_GET(unsigned int, uint);

VHARNESS_DECL_GET(short, short);
VHARNESS_DECL_GET(unsigned short, ushort);

void fmtarg vharness_printf(const char *fmt, ...);

#endif
