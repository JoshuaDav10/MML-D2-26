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
/* Grows, slows and fades a ring effect by its kind, then turns its scaled matrix. */
void func_8004441C(u8 *arg) {
    typedef struct { s16 speed, accel; } Motion_8004441C;
    typedef struct { s16 limit, speed, far, pad; } Bounce_8004441C;
    typedef struct { s16 limit; u8 rate, pad[5]; } Fade_8004441C;
    typedef union { s32 word[8]; s16 half[16]; } Matrix_8004441C;
    typedef struct {
        u8 pad0[3], kind;
        u8 pad4[4], routine, pad9, faded, angle, padC;
        s8 slot;
        u8 padE[0xA];
        Matrix_8004441C matrix;
        u8 pad38[6];
        s16 size;
        s32 color;
        Motion_8004441C motion;
    } Ring_8004441C;
    extern Bounce_8004441C D_8008A1A8[], D_8008A1C8[];
    extern Fade_8004441C D_8008A1E8[];
    void RotMatrixY();
    Ring_8004441C *ring = (Ring_8004441C *)arg;
    Motion_8004441C *motion = &ring->motion;
    s32 light; /* also holds the size limit the brightness is measured from */

    switch (ring->kind & 0xF) {
    case 0:
    case 3:
    default:
        motion->speed += motion->accel;
        ring->size += motion->speed;
        if (motion->speed <= 0) {
            light = D_8008A1A8[ring->slot].limit;
            if (ring->size < light) {
                ring->size = 0;
                ring->routine++;
                return;
            }
            motion->accel = 0;
            motion->speed = D_8008A1A8[ring->slot].speed;
            if (ring->size <= D_8008A1A8[ring->slot].far) {
                light = ((ring->size - light) << 7) / ring->size;
            } else {
                light = 0x80;
            }
        } else {
            light = 0x80;
        }
        if (light < 0) {
            light = 0;
        }
        ring->color = (light << 8) | 0x2000000;
        ring->color = light | ring->color;
        ring->color |= light << 16;
        break;
    case 1:
        motion->speed += motion->accel;
        ring->size += motion->speed;
        if (ring->size <= 0) {
            ring->size = 0;
            ring->routine++;
            return;
        }
        light = D_8008A1C8[ring->slot].limit;
        if (motion->speed <= 0 && ring->size <= light) {
            light = 0x60 - ((light - ring->size) << 7) / light;
        } else {
            light = 0x80;
        }
        if (light > 0xFF) {
            light = 0xFF;
        }
        if (light < 0) {
            light = 0;
        }
        ring->color = (light << 8) | 0x2000000;
        ring->color = light | ring->color;
        ring->color |= light << 16;
        break;
    case 2:
        motion->speed += motion->accel;
        ring->size += motion->speed;
        if (motion->speed <= 0) {
            ring->size = 0;
            ring->routine++;
            return;
        }
        if (ring->size > D_8008A1E8[ring->slot].limit) {
            ring->faded += D_8008A1E8[ring->slot].rate;
            if (ring->faded <= 0x80) {
                light = 0x80 - ring->faded;
            } else {
                light = 0;
            }
        } else {
            light = 0x80;
        }
        ring->color = (light << 8) | 0x2000000;
        ring->color = light | ring->color;
        ring->color |= light << 16;
        break;
    case 4:
        motion->speed += motion->accel;
        ring->size += motion->speed;
        if (motion->speed <= 0) {
            if (ring->size < 0x64) {
                ring->size = 0;
                ring->routine++;
            }
            motion->accel = 0;
            motion->speed = -0x14;
            if (ring->size > 0x400) {
                light = 0x80;
            } else {
                light = ring->size >> 3;
            }
        } else {
            light = 0x80;
        }
        ring->color = (light << 8) | 0x2000000;
        ring->color = light | ring->color;
        ring->color |= light << 16;
        break;
    case 5:
        motion->speed += motion->accel;
        ring->size += motion->speed;
        if (motion->speed < 0x82) {
            ring->faded++;
        }
        if (ring->faded >= 8) {
            ring->routine++;
            ring->faded = 8;
        }
        light = (8 - ring->faded) * 16;
        ring->color = (light << 8) | 0x2000000;
        ring->color = light | ring->color;
        ring->color |= light << 16;
        break;
    case 6:
        motion->speed += motion->accel;
        ring->size += motion->speed;
        if (ring->size > 0x800) {
            ring->faded += 0xA;
            if (ring->faded <= 0x80) {
                light = 0x80 - ring->faded;
            } else {
                light = 0;
            }
        } else {
            light = 0x80;
        }
        ring->color = (light << 8) | 0x2000000;
        ring->color = light | ring->color;
        ring->color |= light << 16;
        if (light == 0) {
            ring->size = 0;
            ring->routine++;
        }
        break;
    }
    ring->matrix.word[0] = 0x1000;
    ring->matrix.word[1] = 0;
    ring->matrix.word[2] = 0x1000;
    ring->matrix.word[3] = 0;
    ring->matrix.word[4] = 0x1000;
    ring->matrix.word[5] = 0;
    ring->matrix.word[6] = 0;
    ring->matrix.word[7] = 0;
    ring->matrix.half[0] = ring->matrix.half[4] = ring->matrix.half[8] = ring->size;
    RotMatrixY(++ring->angle << 7, &ring->matrix);
}

