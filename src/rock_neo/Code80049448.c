#include "common.h"

void Map_ceiling_get(u8 *, s32, u8);

/* Returns the ceiling height above an object, using its body box (0x78). */
void Obj_ceiling_get(u8 *object) {
    Map_ceiling_get(object + 0x14, *(s32 *)(object + 0x78), object[1]);
}
