#include "common.h"
#include "rock_neo/big_actor_kinds.h"

void Map_ceiling_get(u8 *, s32, u8);

/* Returns the ceiling height above an object, using its body box (0x78). */
void Obj_ceiling_get(BIG_ACTOR04_WORK *object) {
    Map_ceiling_get(&object->x, (s32)object->body_box, object->id);
}
