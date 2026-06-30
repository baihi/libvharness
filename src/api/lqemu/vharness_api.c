#include "vharness_api.h"
#include "common.h"
#include "lqemu.h"

vword vharness_api_start_phys(volatile char* input_buf, vword max_len)
{
    return libafl_qemu_start_phys(input_buf, max_len);
}

vword vharness_api_start_virt(volatile char* input_buf, vword max_len)
{
    return libafl_qemu_start_virt(input_buf, max_len);
}

void vharness_api_end(enum vharness_exitcode err)
{
    enum LibaflQemuEndStatus status;

    switch (err) {
        case VHARNESS_OK:
            status = LIBAFL_QEMU_END_OK;
            break;
        case VHARNESS_CRASH:
            status = LIBAFL_QEMU_END_CRASH;
            break;
        default:
            status = LIBAFL_QEMU_END_UNKNOWN;
            break;
    }

    libafl_qemu_end(status);
}

void vharness_api_vprintf(const char *fmt, va_list ap)
{
    vlqprintf(fmt, ap);
}

void vharness_api_trace_vaddr(void* addr, size_t len)
{
    libafl_qemu_trace_vaddr_size((vword) addr, len);
}
