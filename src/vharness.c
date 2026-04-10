#include <string.h>
#include <stdarg.h>

#include "vharness.h"

// placeholder, resolved during final linking
void weak vharness_platform_init(volatile char* input_buf, size_t max_len) {
    UNUSED(input_buf);
    UNUSED(max_len);
}

struct vharness vharness_init(volatile char* input_buf, const size_t max_len) {
  vharness_platform_init(input_buf, max_len);

  memset((void*) input_buf, 0, max_len);

  return (struct vharness) {
      .input = input_buf,
      .input_size = 0,
      .input_max_size = max_len,
      .pos = 0,
      .starving = false,
  };
}

void vharness_start(struct vharness* vh)
{
    vh->pos = 0;
    vh->starving = false;
    vh->input_size = vharness_api_start_phys(vh->input, vh->input_max_size);
}

void vharness_end(enum vharness_exitcode err)
{
    vharness_api_end(err);
}

size_t vharness_remaining_size(struct vharness *vh) {
  return vh->input_size - vh->pos;
}

bool vharness_get_buf(struct vharness *vh, void *buf,
                      size_t buf_len) {
  if (vharness_remaining_size(vh) < buf_len) {
    vh->starving = true;
    return false;
  }

  memcpy(buf, (const char *)vh->input + vh->pos, buf_len);
  vh->pos += buf_len;

  return true;
}

char* vharness_get_buf_inplace(struct vharness *vh, size_t buf_len) {
  if (vharness_remaining_size(vh) < buf_len) {
    vh->starving = true;
    return NULL;
  }

  return (char*) (vh->input + vh->pos);
}

VHARNESS_GET(bool, bool);

VHARNESS_GET(uint8_t, u8);
VHARNESS_GET(int8_t, i8);

VHARNESS_GET(uint16_t, u16);
VHARNESS_GET(int16_t, i16);

VHARNESS_GET(uint32_t, u32);
VHARNESS_GET(int32_t, i32);

VHARNESS_GET(int, int);
VHARNESS_GET(unsigned int, uint);

VHARNESS_GET(short, short);
VHARNESS_GET(unsigned short, ushort);

void fmtarg vharness_printf(const char *fmt, ...)
{
  va_list args;
  va_start(args, fmt);
  vharness_api_vprintf(fmt, args);
  va_end(args);
}
