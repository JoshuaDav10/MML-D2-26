#include "common.h"

s32 Map_ground_height_box_get(u8 *, s32, s32, u8);

/* Returns the floor height under an object, using its body box (0x78) and the Y it moved since its last
 * position (0x2E). */
s32 Obj_ground_height_get(u8 *object) {
    return Map_ground_height_box_get(object + 0x14, *(s32 *)(object + 0x78),
                         *(s16 *)(object + 0x16) - *(s16 *)(object + 0x2E), object[1]);
}
