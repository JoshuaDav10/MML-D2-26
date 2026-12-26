#include "common.h"

/* Keep these routines in link order. */
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80035508", func_80035508);
/* Build the view matrix that looks from a player's position at a given pitch. */
void *func_800355F0(void *out, s32 index, s32 pitch) {
    typedef struct { s16 vx, vy, vz, pad; } SVec_800355F0;
    typedef struct { s32 vx, vy, vz, pad; } Vec_800355F0;
    typedef struct { s16 m[3][3]; s32 t[3]; } Matrix_800355F0;
    typedef struct { u8 pad0[0x14]; s16 x, y, z; u8 pad1a[0x3C]; u16 yaw; u8 pad58[0xBE]; u16 turn; u8 pad118[0x4DC]; } Pl_800355F0;
    extern Pl_800355F0 Player_work[];
    void RotMatrixYXZ();
    void TransposeMatrix();
    void ApplyMatrixLV();
    SVec_800355F0 rot;
    Vec_800355F0 offset;
    Matrix_800355F0 turn;
    Matrix_800355F0 view;

    rot.vx = -pitch & 0xFFF;
    rot.vy = (Player_work[index].yaw + Player_work[index].turn + 0x800) & 0xFFF;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &turn);
    TransposeMatrix(&turn, &view);
    offset.vx = -Player_work[index].x;
    offset.vy = 0x96 - Player_work[index].y;
    offset.vz = -Player_work[index].z;
    ApplyMatrixLV(&view, &offset, view.t);
    *(Matrix_800355F0 *)out = view;
    return out;
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80035508", func_80035724);
