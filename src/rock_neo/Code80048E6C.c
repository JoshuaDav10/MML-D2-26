#include "common.h"

s32 func_80048EA4(u8 *, s32, s32, u8);

/* Returns the floor height under an object, using its body box (0x78) and the Y it moved since its last
 * position (0x2E). */
s32 func_80048E6C(u8 *object) {
    return func_80048EA4(object + 0x14, *(s32 *)(object + 0x78),
                         *(s16 *)(object + 0x16) - *(s16 *)(object + 0x2E), object[1]);
}
