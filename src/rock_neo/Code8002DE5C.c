#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8002DE5C", func_8002DE5C);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8002DE5C", func_8002DEEC);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8002DE5C", func_8002E3D0);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8002DE5C", func_8002E7A8);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8002DE5C", func_8002EA50);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8002DE5C", Obj_work_flag_change);
/* Toggles or sets the two flip bits of an object from a command mask. */
void func_8002F3A8(u8 *object, s32 mask) {
    if (mask & 1) {
        object[6] ^= 1;
    }
    if (mask & 4) {
        object[6] ^= 2;
    }
    if (mask & 2) {
        object[6] |= 1;
    }
    if (mask & 8) {
        object[6] |= 2;
    }
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8002DE5C", func_8002F420);
/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8002F884(void *arg0, void *arg1) {
    M2C_FIELD(arg0, u16 *, 0x14) = (u16) (M2C_FIELD(arg0, u16 *, 0x14) + M2C_FIELD(arg1, u16 *, 0));
    M2C_FIELD(arg0, u16 *, 0x18) = (u16) (M2C_FIELD(arg0, u16 *, 0x18) + M2C_FIELD(arg1, u16 *, 4));
    M2C_FIELD(arg0, s32 *, 0x1C) = (s32) (M2C_FIELD(arg0, s32 *, 0x1C) + ((s16) M2C_FIELD(arg1, u16 *, 0) << 0x10));
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + ((s16) M2C_FIELD(arg1, u16 *, 4) << 0x10));
    M2C_FIELD(arg0, u16 *, 0x2C) = (u16) (M2C_FIELD(arg0, u16 *, 0x2C) + M2C_FIELD(arg1, u16 *, 0));
    M2C_FIELD(arg0, u16 *, 0x30) = (u16) (M2C_FIELD(arg0, u16 *, 0x30) + M2C_FIELD(arg1, u16 *, 4));
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + ((s16) M2C_FIELD(arg1, u16 *, 0) << 0x10));
    M2C_FIELD(arg0, s32 *, 0x3C) = (s32) (M2C_FIELD(arg0, s32 *, 0x3C) + ((s16) M2C_FIELD(arg1, u16 *, 4) << 0x10));
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8002F928(void *arg0, void *arg1) {
    if (M2C_FIELD(arg0, u8 *, 0) & 4) {
        M2C_FIELD(arg0, u16 *, 0x38) = (u16) (M2C_FIELD(arg0, u16 *, 0x38) + M2C_FIELD(arg1, u16 *, 0));
        M2C_FIELD(arg0, u16 *, 0x3C) = (u16) (M2C_FIELD(arg0, u16 *, 0x3C) + M2C_FIELD(arg1, u16 *, 4));
        return;
    }
    M2C_FIELD(arg0, u16 *, 0x1C) = (u16) (M2C_FIELD(arg0, u16 *, 0x1C) + M2C_FIELD(arg1, u16 *, 0));
    M2C_FIELD(arg0, u16 *, 0x20) = (u16) (M2C_FIELD(arg0, u16 *, 0x20) + M2C_FIELD(arg1, u16 *, 4));
}

