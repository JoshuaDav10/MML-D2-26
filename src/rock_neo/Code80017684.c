#include "common.h"

/* The caller supplies a positive count in 32-bit words. */
void func_80017684(u32 *src, u32 *dst, s32 count) {
    do {
        *dst++ = *src++;
    } while (--count != 0);
}
