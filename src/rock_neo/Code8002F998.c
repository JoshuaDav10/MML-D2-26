#include "common.h"
#include "auto_draft.h"

/* Moves an event work by the x and z of `shift`, on a change of area (see Obj_area_carry).
   Only the s16 position at 0x14 is changed. */
void Eve_work_shift(void *work, void *shift) {
    M2C_FIELD(work, u16 *, 0x14) = (u16) (M2C_FIELD(work, u16 *, 0x14) + M2C_FIELD(shift, u16 *, 0));
    M2C_FIELD(work, u16 *, 0x18) = (u16) (M2C_FIELD(work, u16 *, 0x18) + M2C_FIELD(shift, u16 *, 4));
}

