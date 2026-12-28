#include "common.h"
#include "rock_neo/obj_work.h"
#include "rock_neo/part_kinds.h"
#include "auto_draft.h"

extern u8 *Obj_mover_list_end;

/* Queues an object to be tested this frame against the solid objects (Obj_solid_run) and clears the result
 * of the last test. */
void Obj_mover_add(SOLID_MOVER *object) {
    if (((OBJ_WORK *)object)->flags & 3) {
        u8 **p = (u8 **)Obj_mover_list_end;
        *p = object;
        Obj_mover_list_end = (u8 *)(p + 1);
    }
    object->solid_result = 0;
}
