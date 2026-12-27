#include "common.h"

/* Copies count 32-bit words from src to dst, lowest address first. count must be
 * at least 1: the loop tests after copying, so 0 would not stop. */
void Mem_copy_words(u32 *src, u32 *dst, s32 count) {
    do {
        *dst++ = *src++;
    } while (--count != 0);
}
