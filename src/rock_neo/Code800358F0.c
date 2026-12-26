#include "common.h"

/* Keep these routines in link order. */
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code800358F0", func_800358F0);
/* Pick the target in front of an object that best lines up with its aim. */
void *func_80035C90(u8 *self, s32 turn, u32 range, s32 limit) {
    typedef struct { s16 vx, vy, vz, pad; } SVec_80035C90;
    typedef struct { s32 vx, vy, vz, pad; } Vec_80035C90;
    typedef struct { u8 flags; u8 pad1[0x13]; SVec_80035C90 pos; u8 pad1c[0x64]; u32 reach; u8 pad84[0x33C]; } Enemy_80035C90;
    typedef struct { u8 flags; u8 pad1[0x13]; SVec_80035C90 pos; u8 pad1c[0x64]; u32 reach; u8 pad84[0x520]; } Big_80035C90;
    extern Enemy_80035C90 D_8009F108[];
    extern Big_80035C90 D_800C3580[];
    s32 rsin();
    s32 rcos();
    void VectorNormalS();
    s32 unused[10];
    SVec_80035C90 here;
    SVec_80035C90 face;
    SVec_80035C90 spare;
    SVec_80035C90 aim;
    SVec_80035C90 toward;
    SVec_80035C90 there;
    SVec_80035C90 target;
    Vec_80035C90 delta;
    void *result;
    s32 best;
    s32 found;
    u32 i;
    s32 dot;
    Enemy_80035C90 *enemy;
    Big_80035C90 *big;

    result = 0;
    best = 0;
    face.vx = -rsin(*(s16 *)(self + 0x56) + *(s16 *)(self + 0x116));
    face.vy = 0;
    found = -1;
    face.vz = -rcos(*(s16 *)(self + 0x56) + *(s16 *)(self + 0x116));
    aim.vx = -rsin(*(s16 *)(self + 0x56) + *(s16 *)(self + 0x116) + turn);
    aim.vy = 0;
    aim.vz = -rcos(*(s16 *)(self + 0x56) + *(s16 *)(self + 0x116) + turn);
    here = *(SVec_80035C90 *)(self + 0x14);
    for (i = 0; i < 0x10; i++) {
        enemy = &D_8009F108[i];
        if (enemy->flags & 3) {
            if (range >= enemy->reach) {
                there = enemy->pos;
                delta.vy = 0;
                delta.vx = there.vx - here.vx;
                delta.vz = there.vz - here.vz;
                VectorNormalS(&delta, &toward);
                if (aim.vx * toward.vx + aim.vz * toward.vz >= 0) {
                    dot = face.vx * toward.vx + face.vz * toward.vz;
                    if (dot >= limit && best < dot) {
                        best = dot;
                        found = i;
                    }
                }
            }
        }
    }
    if (found >= 0) {
        target = D_8009F108[found].pos;
        target.pad = 1;
        result = &D_8009F108[found];
    }
    found = -1;
    for (i = 0; i < 4; i++) {
        big = &D_800C3580[i];
        if (big->flags & 3) {
            if (range >= big->reach) {
                there = big->pos;
                delta.vy = 0;
                delta.vx = there.vx - here.vx;
                delta.vz = there.vz - here.vz;
                VectorNormalS(&delta, &toward);
                if (aim.vx * toward.vx + aim.vz * toward.vz >= 0) {
                    dot = face.vx * toward.vx + face.vz * toward.vz;
                    if (dot >= limit && best < dot) {
                        best = dot;
                        found = i;
                    }
                }
            }
        }
    }
    if (found >= 0) {
        target = D_800C3580[found].pos;
        target.pad = 1;
        result = &D_800C3580[found];
    }
    return result;
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code800358F0", func_8003606C);
/* Return the work record that an object id refers to. */
void *func_80036294(s32 id) {
    typedef struct { u8 b[0x5F4]; } Pl_80036294;
    typedef struct { u8 b[0x10C]; } R10C_80036294;
    typedef struct { u8 b[0x3C0]; } R3C0_80036294;
    typedef struct { u8 b[0x5A4]; } R5A4_80036294;
    typedef struct { u8 b[0x48]; } R48_80036294;
    typedef struct { u8 b[0x24]; } R24_80036294;
    typedef struct { u8 b[0x50]; } R50_80036294;
    extern Pl_80036294 Player_work[];
    extern R10C_80036294 D_800BFB20[], D_8009CF88[];
    extern R3C0_80036294 D_8009F108[];
    extern R5A4_80036294 D_800C3580[];
    extern R48_80036294 D_800A3B40[];
    extern R24_80036294 D_800A2D08[];
    extern R50_80036294 D_800BF118[];
    s32 func_8002FE74();

    switch (func_8002FE74(id & 0xFF)) {
    case 0:
        return &Player_work[id & 0xF];
    case 0x10:
        return &D_800BFB20[id & 0xF];
    case 0x20:
        return &D_8009F108[id & 0x1F];
    case 0x40:
        return &D_800C3580[id & 0x1F];
    case 0x60:
        return &D_8009CF88[id & 0x1F];
    case 0x80:
        return &D_800A3B40[id & 0x3F];
    case 0xC0:
        return &D_800A2D08[id & 0x1F];
    case 0xE0:
        return &D_800BF118[id & 0x1F];
    default:
        return 0;
    }
}

