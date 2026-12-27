#include "common.h"
#include "rock_neo/part_kinds.h"
#include "auto_draft.h"

/* Moves an event work by the x and z of `shift`, on a change of area (see Obj_area_carry).
   Only the s16 position at 0x14 is changed. */
void Eve_work_shift(EVE_POS *work, POINT *shift) {
    work->pos_x = (u16) (work->pos_x + (u16)shift->pos_x);
    work->pos_z = (u16) (work->pos_z + (u16)shift->pos_z);
}

