#include "common.h"

/* Keep these routines in link order. */
/* Sets up a splash effect object: picks its size, clears its matrix and spawns sound and children. */
void func_80043F70(u8 *actor) {
    typedef struct { u16 w, h; } Size_80043F70;
    typedef struct { s16 m[3][3]; s32 t[3]; } Mat_80043F70;
    typedef struct { s16 x, y, z, pad; } Vec_80043F70;
    extern Size_80043F70 D_8008A138[][4];
    extern u8 D_80097DE0[];
    void Sound_call2();
    void func_8002F9C4();
    extern u8 *func_80031618();
    void func_800398E0();
    extern s32 func_8004920C();
    s32 kind;
    u8 flags;
    u8 *child;

    if (actor[3] == 0xFE) {
        actor[0xC] = 0;
        actor[3] = 0xC2;
    } else {
        actor[0xC] = 1;
    }
    if (*(s8 *)(actor + 0xE) != 0) {
        actor[0] |= 0x82;
    } else {
        actor[0] |= 2;
    }
    kind = actor[3] & 0xF;
    *(u16 *)(actor + 0x44) = D_8008A138[kind][*(s8 *)(actor + 0xD)].w;
    *(u16 *)(actor + 0x46) = D_8008A138[kind][*(s8 *)(actor + 0xD)].h;
    *(s32 *)(actor + 0x40) = 0x2808080;
    actor[0xA] = 0;
    *(s16 *)(actor + 0x3E) = 0;
    *(s32 *)(actor + 0x18) = 0x1000;
    *(s32 *)(actor + 0x1C) = 0;
    *(s32 *)(actor + 0x20) = 0x1000;
    *(s32 *)(actor + 0x24) = 0;
    *(s32 *)(actor + 0x28) = 0x1000;
    *(s32 *)(actor + 0x2C) = 0;
    *(s32 *)(actor + 0x30) = 0;
    *(s32 *)(actor + 0x34) = 0;
    ((Mat_80043F70 *)(actor + 0x18))->m[0][0] = ((Mat_80043F70 *)(actor + 0x18))->m[1][1] = ((Mat_80043F70 *)(actor + 0x18))->m[2][2] = 0;
    flags = actor[3];
    if (!(flags & 0x80)) {
        if (flags & 0x20) {
            Sound_call2(0xA4, actor + 0x38);
            actor[0xC] = 0;
            kind = 2;
            func_800398E0(0x1E);
            child = func_80031618();
            if (child != 0) {
                child[0] = 5;
                child[2] = 0x80;
                child[3] = 5;
                *(Vec_80043F70 *)(child + 0x38) = *(Vec_80043F70 *)(actor + 0x38);
            }
            child = func_80031618();
            if (child != 0) {
                child[0] = 0x45;
                child[2] = 0x80;
                child[3] = 6;
                *(Vec_80043F70 *)(child + 0x38) = *(Vec_80043F70 *)(actor + 0x38);
            }
        } else {
            kind = flags & 0xF;
            if ((u32)kind > 6) goto ground;
            if ((u32)kind <= 3) {
            ground:
                if (func_8004920C(actor + 0x38) - *(s16 *)(actor + 0x3A) < 0x1E) {
                none:
                    kind = 0;
                } else {
                    kind = 1;
                }
            }
        }
    } else {
        goto none;
    }
    actor[2] = D_80097DE0[*(s8 *)(actor + 0xE)];
    func_8002F9C4(actor, &kind);
    actor[2] = 0x80;
    actor[0xB] = 0;
    actor[8]++;
    if (*(s8 *)(actor + 0xC) != 0) {
        Sound_call2(0xA1, actor + 0x38);
    }
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80043F70", func_800441CC);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80043F70", func_8004441C);
