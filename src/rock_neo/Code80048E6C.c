#include "common.h"
#include "rock_neo/obj_work.h"

s32 Map_ground_height_box_get(u8 *, s32, s32, u8);

/* Returns the floor height under an object, using its body box (0x78) and the Y it moved since its last
 * position (0x2E). */
s32 Obj_ground_height_get(OBJ_WORK *object) {
    return Map_ground_height_box_get(&object->x, (s32)object->body_box,
                         object->y - object->prev_y, object->id);
}
