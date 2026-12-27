#include "common.h"

extern u8 *D_80098898;

/* Queues an object to be tested this frame against the solid objects (func_80051BE4) and clears the result
 * of the last test at 0x7C. */
void func_80051BAC(u8 *object) {
    if (*object & 3) {
        u8 **p = (u8 **)D_80098898;
        *p = object;
        D_80098898 = (u8 *)(p + 1);
    }
    *(s16 *)(object + 0x7C) = 0;
}
