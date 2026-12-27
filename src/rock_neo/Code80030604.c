#include "common.h"

extern void Obj_bearing_flags_heading(void *, s32, s32, s32, s32);

/* Obj_bearing_flags_heading with the viewer's own heading (+0x56). The callee's flags are left
   in the return register, where a caller tests bit 0. */
void Obj_bearing_flags(void *viewer, s32 target, s32 shifts, s32 local) {
    Obj_bearing_flags_heading(viewer, target, shifts, local, *(s16 *)((u8 *)viewer + 0x56));
}
