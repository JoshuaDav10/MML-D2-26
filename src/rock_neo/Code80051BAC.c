#include "common.h"

extern u8 *Obj_mover_list_end;

/* Queues an object to be tested this frame against the solid objects (Obj_solid_run) and clears the result
 * of the last test at 0x7C. */
void Obj_mover_add(u8 *object) {
    if (*object & 3) {
        u8 **p = (u8 **)Obj_mover_list_end;
        *p = object;
        Obj_mover_list_end = (u8 *)(p + 1);
    }
    *(s16 *)(object + 0x7C) = 0;
}
