#include "common.h"

extern s16 D_80089C6C[][4];
extern s8 D_800B56CC;
void Hit_sphere_add();
void Shadow_queue_obj();
void func_80051BAC();

/* Per-frame update of a shot: runs its routine, then draws it at the position kept at 0x90; the byte at 0xC picks the size. */
void func_800D8804(u8 *shot)
{
    extern void (*W_800D95EC[])();
    u16 pos[4];

    W_800D95EC[shot[8]](shot);
    pos[0] = *(u16 *)(shot + 0x90);
    pos[1] = *(u16 *)(shot + 0x92);
    pos[2] = *(u16 *)(shot + 0x94);
    if (*(s8 *)(shot + 0xC) != 0) {
        Hit_sphere_add(pos, 8, 0, 0x6000, shot[1], shot + 0xC4, D_80089C6C[D_800B56CC][0] | 0x8000000, 0, 0x80);
    } else {
        Hit_sphere_add(pos, 8, 0, 0x4000, shot[1], shot + 0xC4, D_80089C6C[D_800B56CC][0] | 0x8000000, 0, 0x80);
    }
    Shadow_queue_obj(shot, 0x18, 0x200, 0);
    func_80051BAC(shot);
}

typedef struct { s16 vx, vy, vz, pad; } Sv_800D8928;
typedef struct { s32 vx, vy, vz, pad; } Vec_800D8928;
typedef struct { s16 m[3][3]; s32 t[3]; } Mat_800D8928;
typedef struct { s16 scale; s16 pad[3]; } Row_800D8928;
typedef struct { s32 first, second; } Frame_800D8928;

/* Set up a shot: aim it from the angle at 0x64, give it a speed from the table
   row picked by D_800B56CE, reset its two trail points and start its sound. */
void func_800D8928(u8 *shot) {
    extern void Homing_slot_free();
    extern s16 Camera_aim_pitch();
    extern void RotMatrixYXZ();
    extern void ApplyMatrix();
    extern void Vec_fixed_to_short();
    extern void func_800D94C0();
    extern s16 func_800D90B0();
    extern void Sound_call2();
    extern s8 D_800B56CE[];
    extern Row_800D8928 D_80089C70[];
    extern u8 W_800D95B0[];
    extern Frame_800D8928 W_800D95BC[];
    Sv_800D8928 dir;
    Sv_800D8928 angles;
    Vec_800D8928 aimed;
    Mat_800D8928 matrix;

    Homing_slot_free(*(s8 *)(shot + 0xC));
    shot[9] = 0;
    shot[0xB] = 0;
    shot[0xA] = 0;
    shot[0xE] = 0;
    *(s32 *)(shot + 0xC4) = 0;
    *(s32 *)(shot + 0xC8) = 0;
    shot[0] = shot[0];
    shot[6] |= 0x20;
    angles.vx = Camera_aim_pitch();
    angles.vy = *(u16 *)(shot + 0x64) & 0xFFF;
    angles.vz = 0;
    RotMatrixYXZ(&angles, &matrix);
    dir.vx = 0;
    dir.vy = 0;
    dir.vz = -0x1000;
    ApplyMatrix(&matrix, &dir, &aimed);
    dir.vx = aimed.vx;
    dir.vy = aimed.vy;
    dir.vz = aimed.vz;
    *(s16 *)(shot + 0x44) = (dir.vx * D_80089C70[D_800B56CE[0]].scale) >> 4;
    *(s16 *)(shot + 0x46) = (dir.vy * D_80089C70[D_800B56CE[0]].scale) >> 4;
    *(s16 *)(shot + 0x48) = (dir.vz * D_80089C70[D_800B56CE[0]].scale) >> 4;
    *(s16 *)(shot + 0x4C) = 0;
    *(s16 *)(shot + 0x50) = 0;
    *(s16 *)(shot + 0x7C) = 0;
    *(s32 *)(shot + 0x88) = 0x3D48000E;
    *(s32 *)(shot + 0x8C) = 0x2C808080;
    *(s16 *)(shot + 0x4E) = 0x200;
    Vec_fixed_to_short(shot + 0x1C, shot + 0x14);
    *(s32 *)(shot + 0x34) = *(s32 *)(shot + 0x1C) - (*(s16 *)(shot + 0x44) << 10);
    *(s32 *)(shot + 0x38) = *(s32 *)(shot + 0x20);
    *(s32 *)(shot + 0x3C) = *(s32 *)(shot + 0x24) - (*(s16 *)(shot + 0x48) << 10);
    Vec_fixed_to_short(shot + 0x34, shot + 0x2C);
    *(u8 **)(shot + 0x78) = W_800D95B0;
    shot[0x96] = W_800D95BC[0].first;
    shot[0x97] = W_800D95BC[0].second;
    *(s16 *)(shot + 0x98) = 0x18;
    shot[0] |= 2;
    shot[0x74] = 1;
    func_800D94C0(shot);
    *(s16 *)(shot + 0x90) = *(s16 *)(shot + 0x14);
    *(s16 *)(shot + 0x92) = *(u16 *)(shot + 0x16) - 8;
    *(s16 *)(shot + 0x94) = *(s16 *)(shot + 0x18);
    shot[0xE] &= 0xFB;
    shot[8]++;
    Sound_call2(0x127, shot + 0x14);
    if (func_800D90B0(shot)) {
        shot[8] = 3;
        shot[0xD] = 0;
    }
}

#include "types.h"
typedef struct { s32 x, y, z, w; } Fixed4_800D8B90;
typedef struct { s16 x, y, z, w; } Short4_800D8B90;

/*
 * Moves a shot: ends it on a hit (starting a child effect), or in areas 0x10
 * and 0x11 once below height -1; else counts its age at 0xA and animates.
 */
void func_800D8B90(u8 *shot) {
    void func_800D94C0();
    s32 Shot_hit_check();
    u8 *Effect_alloc();
    void Pl_shot_free();
    void func_800D9450();
    void func_800D935C();
    void Vec_fixed_to_short();
    s16 func_800D90B0();
    extern u8 Game_stage_no;
    extern s32 W_800D95BC[][2];
    extern s32 W_800D95C0[][2];
    u8 *child;
    u8 age;
    s32 unused[2];

    func_800D94C0(shot);
    if (Shot_hit_check(shot, 0) || *(s16 *)(shot + 0x7C) != 0) {
        *(s32 *)(shot + 0x9C) = 0;
        child = Effect_alloc();
        if (child != 0) {
            func_800D9450(shot, child);
        }
        shot[0] = 0;
        Pl_shot_free(shot);
        return;
    }
    *(Fixed4_800D8B90 *)(shot + 0x34) = *(Fixed4_800D8B90 *)(shot + 0x1C);
    *(Short4_800D8B90 *)(shot + 0x2C) = *(Short4_800D8B90 *)(shot + 0x14);
    *(u32 *)(shot + 0x8C) = 0x2C808080;
    func_800D935C(shot);
    Vec_fixed_to_short(shot + 0x34, shot + 0x2C);
    Vec_fixed_to_short(shot + 0x1C, shot + 0x14);
    if ((u32)(Game_stage_no - 0x10) < 2 && *(s16 *)(shot + 0x16) >= -1) {
        shot[0] = 0;
        Pl_shot_free(shot);
        return;
    }

    if (func_800D90B0(shot) != 0) {
        shot[8] = 3;
        shot[0xD] = 0;
    }
    age = shot[0xA];
    if (age >= 0x96) {
        shot[8] = 3;
        shot[0xD] = 0;
    } else {
        shot[0xA] = age + 1;
        if (++shot[9] >= 6) {
            shot[9] = 0;
        }
    }
    *(u16 *)(shot + 0x90) = *(u16 *)(shot + 0x14);
    *(u16 *)(shot + 0x92) = *(u16 *)(shot + 0x16) - 8;
    *(u16 *)(shot + 0x94) = *(u16 *)(shot + 0x18);
    shot[0x96] = W_800D95BC[shot[9]][0];
    shot[0x97] = W_800D95C0[shot[9]][0];
}

u8 *Effect_alloc();
void Pl_shot_free();
void func_800D9450();

/* Sets the colour and end point of a finishing shot, spawns a follow-up object if a slot is free, and removes the shot. */
void func_800D8D60(u8 *shot)
{
    u8 *child;

    *(s32 *)(shot + 0x88) = 0x3D48000E;
    *(s32 *)(shot + 0x8C) = 0x2C808080;
    shot[0x96] = 0xD8;
    shot[0x97] = 0xD8;
    *(s16 *)(shot + 0x98) = 0x20;
    *(u16 *)(shot + 0x90) = *(u16 *)(shot + 0x14) = *(u16 *)(shot + 0x1E);
    *(u16 *)(shot + 0x92) = *(u16 *)(shot + 0x16) = *(u16 *)(shot + 0x22);
    *(u16 *)(shot + 0x94) = *(u16 *)(shot + 0x18) = *(u16 *)(shot + 0x26);
    child = Effect_alloc();
    if (child != 0) {
        func_800D9450(shot, child);
    }
    shot[0] = 0;
    Pl_shot_free(shot);
}

typedef struct { s32 x, y, z, w; } Fix_800D8DF4;
typedef struct { s16 x, y, z, w; } Pos_800D8DF4;
typedef struct { s32 first, second; } Frame_800D8DF4;

/* One frame of a flying shot: move it, pick the next animation frame and blink it
   for 30 frames; then, or when it is stopped, spawn the follow-up and remove it. */
void func_800D8DF4(u8 *shot) {
    extern s32 Shot_hit_check();
    extern void func_800D935C();
    extern void Vec_fixed_to_short();
    extern s16 func_800D90B0();
    extern void func_800D94C0();
    extern u8 *Effect_alloc();
    extern void func_800D9450();
    extern void Pl_shot_free();
    extern u8 Game_stage_no;
    extern Frame_800D8DF4 W_800D95BC[];
    u8 *burst;
    s16 mask;

    if (Shot_hit_check(shot, 0) != 0 || *(s16 *)(shot + 0x7C) != 0) {
        *(s32 *)(shot + 0x9C) = 0;
    } else {
        *(Fix_800D8DF4 *)(shot + 0x34) = *(Fix_800D8DF4 *)(shot + 0x1C);
        *(Pos_800D8DF4 *)(shot + 0x2C) = *(Pos_800D8DF4 *)(shot + 0x14);
        func_800D935C(shot);
        Vec_fixed_to_short(shot + 0x34, shot + 0x2C);
        Vec_fixed_to_short(shot + 0x1C, shot + 0x14);
        if ((Game_stage_no == 0x10 || Game_stage_no == 0x11) && *(s16 *)(shot + 0x16) >= -1) {
            goto remove;
        }
        func_800D90B0(shot);
        *(s16 *)(shot + 0x90) = *(s16 *)(shot + 0x14);
        *(s16 *)(shot + 0x92) = *(u16 *)(shot + 0x16) - 8;
        *(s16 *)(shot + 0x94) = *(s16 *)(shot + 0x18);
        shot[0x96] = W_800D95BC[shot[9]].first;
        shot[0x97] = W_800D95BC[shot[9]].second;
        if (*(s16 *)(shot + 0x44) != 0) {
            if (++shot[9] >= 6) {
                shot[9] = 0;
            }
        }
        func_800D94C0(shot);
        if (*(s8 *)(shot + 0xD) < 0x1E) {
            mask = -1;
            if (*(s8 *)(shot + 0xD) < 0xF) {
                mask = 1;
            }
            if (*(s8 *)(shot + 0xD) & mask) {
                if (shot[0x8C] == 0xFF) {
                    *(s32 *)(shot + 0x8C) = 0x2C808080;
                } else {
                    *(s32 *)(shot + 0x8C) = 0x2CFFFFFF;
                }
            }
            shot[0xD]++;
            return;
        }
    }
    burst = Effect_alloc();
    if (burst != 0) {
        func_800D9450(shot, burst);
    }
remove:
    shot[0] = 0;
    Pl_shot_free(shot);
}

#include "types.h"
typedef struct { s32 x, y, z, w; } Fixed4_800D8FEC;
typedef struct { s16 x, y, z, w; } Short4_800D8FEC;

/* Sets up a shot's colour words and copies its position into the drawing fields. */
void func_800D8FEC(u8 *shot) {
    void Vec_fixed_to_short();

    *(u32 *)(shot + 0x88) = 0x3D48000E;
    *(u32 *)(shot + 0x8C) = 0x2C808080;
    Vec_fixed_to_short(shot + 0x1C, shot + 0x14);
    *(u16 *)(shot + 0x90) = *(u16 *)(shot + 0x14);
    *(u16 *)(shot + 0x92) = *(u16 *)(shot + 0x16) - 0x10;
    *(u16 *)(shot + 0x94) = *(u16 *)(shot + 0x18);
    *(Fixed4_800D8FEC *)(shot + 0x34) = *(Fixed4_800D8FEC *)(shot + 0x1C);
    *(Short4_800D8FEC *)(shot + 0x2C) = *(Short4_800D8FEC *)(shot + 0x14);
    shot[0x96] = 0xD8;
    shot[0x97] = 0xD8;
    *(u16 *)(shot + 0x98) = 0x20;
    shot[0] |= 2;
}

#ifndef STAGE_LANDING_EFFECT_H
#include "stage_landing_effect.h"
#endif
#ifndef STAGE_THROWN_OBJECT_H
#include "stage_thrown_object.h"
#endif
s32 Sound_call2(s32, void *);
void func_8004AC8C(void *, s32);
s32 func_8004B414(void *);
void func_800D94C0();
void func_800D9574(void *, void *);
extern s8 Game_stage_no;

/* Calls func_800D94C0 and tests what the thrown shot touched. On flag 0x1000
   a slow shot stops for good, and a fast one bounces with 5/8 of its vertical
   speed and half of its other speeds. Each touch makes a sound and a landing
   effect; at height -1 in area 0xB the sound and the effect are other ones.
   Returns 1 once the shot has stopped. */
s32 func_800D90B0(ThrownObject *shot) {
    s32 landed = 0;
    s32 touched;
    LandingEffect *effect;

    shot->x74 = 1;
    func_800D94C0();
    touched = func_8004B414(shot);
    if (touched != 0) {
        if (touched & 0x1000) {
            if (ABS_BY_SIGN(shot->speedY) <= 0x1000) {
                landed = 1;
                shot->speedX = 0;
                shot->speedY = 0;
                shot->speedZ = 0;
                shot->accelX = 0;
                shot->accelY = 0;
                shot->accelZ = 0;
            } else {
                shot->speedY = ABS_BY_SIGN(shot->speedY * 0xA0) >> 8;
                shot->speedX >>= 1;
                shot->speedZ >>= 1;
            }
            if (Game_stage_no == 0xB && shot->pos.y == -1) {
                Pl_shot_free(shot);
                Sound_call2(0x102, &shot->pos);
                effect = (LandingEffect *)Effect_alloc();
                if (effect != 0) {
                    effect->sprite = *(SpriteWords *)&shot->texture;
                }
                func_800D9574(shot, effect);
            } else {
                Sound_call2(0x129, &shot->pos);
                effect = (LandingEffect *)Effect_alloc();
                if (effect != 0) {
                    effect->active = 1;
                    effect->kind = 0x83;
                    effect->x3 = 0;
                    effect->sprite = *(SpriteWords *)&shot->texture;
                }
            }
        } else {
            if (Game_stage_no != 0xB || shot->pos.y != -1) {
                Sound_call2(0x129, &shot->pos);
            }
            effect = (LandingEffect *)Effect_alloc();
            if (effect != 0) {
                effect->active = 1;
                effect->kind = 0x83;
                effect->x3 = 0;
                effect->sprite = *(SpriteWords *)&shot->texture;
            }
        }
        func_8004AC8C(&shot->speedX, touched);
    }
    return landed;
}

#define W4A(n) (*(u16 *)((u8 *)object + (n)))
#undef W4S
#define W4S(n) (*(s16 *)((u8 *)object + (n)))
#define W4L(n) (*(s32 *)((u8 *)object + (n)))
/* Accelerates, clamps the speed and moves the object. */
s32 func_800D935C(ThrownObject *object) {
    W4A(0x44) += W4A(0x4C);
    W4A(0x46) += W4A(0x4E);
    W4A(0x48) += W4A(0x50);
    if (W4S(0x44) < -0x6000) {
        W4S(0x44) = -0x6000;
    } else if (W4S(0x44) > 0x6000) {
        W4S(0x44) = 0x6000;
    }
    if (W4S(0x46) < -0x6000) {
        W4S(0x46) = -0x6000;
    } else if (W4S(0x46) > 0x6000) {
        W4S(0x46) = 0x6000;
    }
    if (W4S(0x48) < -0x6000) {
        W4S(0x48) = -0x6000;
    } else if (W4S(0x48) > 0x6000) {
        W4S(0x48) = 0x6000;
    }
    W4L(0x1C) += W4S(0x44) << 8;
    W4L(0x20) += W4S(0x46) << 8;
    W4L(0x24) += W4S(0x48) << 8;
    W4A(0x14) = W4A(0x14);
    W4A(0x16) = W4A(0x16);
    W4A(0x18) = W4A(0x18);
}

#include "stage_a3_vec.h"
extern s8 D_800B56CC;

/* Fills in a follow-up object at the shot's position; its byte at 0xD depends on the flag D_800B56CC. */
void func_800D9450(u8 *shot, u8 *child)
{
    child[0] = 5;
    child[2] = 0x80;
    child[3] = 2;
    child[0xE] = 1;
    if (D_800B56CC == 0) {
        child[0xD] = 1;
    } else {
        child[0xD] = 2;
    }
    *(A3SVec *)(child + 0x38) = *(A3SVec *)(shot + 0x14);
}

/* Set W_800D9600 from func_800D9508 of the shot's position against Player_pos:
   its result over 64, held at 0x80 from 0x1C00 up. */
void func_800D94C0(u8 *shot) {
    extern u32 func_800D9508();
    extern u8 Player_pos[];
    extern u32 W_800D9600;
    u32 distance = func_800D9508(Player_pos, shot + 0x14);

    W_800D9600 = (distance < 0x1C00) ? (distance >> 6) : 0x80;
}

s32 SquareRoot0(s32);

/* Distance between two short vectors. */
s32 func_800D9508(void *a, void *b) {
    s16 *p = a;
    s16 *q = b;

    return SquareRoot0((p[0] - q[0]) * (p[0] - q[0]) + (p[1] - q[1]) * (p[1] - q[1]) + (p[2] - q[2]) * (p[2] - q[2]));
}

#include "stage_drop_pos.h"

/* Fills an effect request at the object's position. */
void func_800D9574(void *object, void *request) {
    u8 *req = (u8 *)request;

    req[0] = 1;
    req[2] = 0x19;
    req[3] = 0;
    *(DropPos *)(req + 0x38) = *(DropPos *)((u8 *)object + 0x14);
}

