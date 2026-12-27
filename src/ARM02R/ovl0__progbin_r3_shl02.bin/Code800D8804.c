#include "common.h"

/* Runs the handler selected by the byte at 0x8, then func_80051BAC. */
void func_800D8804(void *arg0) {
    extern s32 W_800D9014[];
    void func_80051BAC();
    u8 *obj = arg0;

    ((void (*)())W_800D9014[obj[8]])(obj);
    func_80051BAC(obj);
}

#include "types.h"
extern u8 Player_work[];
void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, void *);
void Obj_model_set(void *, s32);
void Sound_call2(s32, void *);
s32 rand(void);
void func_800D8F08(u8 *actor, s32 variant);
void ApplyMatrix(void *, void *, void *);
extern s8 D_800B56B7, D_800B56B8;
extern u8 W_800D9008[];
void Homing_slot_free(s32);
s32 Weapon_range_get(void *, s32);
s32 Camera_aim_pitch(void);

typedef struct { s16 x, y, z, pad; } Vec16_800D8854;
typedef struct { s32 x, y, z, pad; } Vec32_800D8854;
typedef struct { u16 lo; s16 hi; } Halves_800D8854;

typedef struct {
    u8 flags, x1, kind, opts;
    u8 pad4[2];
    u8 x6;
    u8 pad7;
    u8 routine;
    u8 pad9[2];
    u8 xB;
    u8 padC;
    s8 aim;
    u8 padE[6];
    Vec16_800D8854 pos;
    Vec32_800D8854 fixed;
    Vec16_800D8854 prevPos;
    Vec32_800D8854 prevFixed;
    s16 speedX, speedY, speedZ;
    u8 pad4A[2];
    s16 accelX, accelY, accelZ;
    u8 pad52[0x64 - 0x52];
    u16 yaw, pitch;
    u8 pad68[0x78 - 0x68];
    u8 *x78;
    s16 x7C;
    u8 pad7E[0x8C - 0x7E];
    u8 matrix[0x20];
    s16 drawX, drawY, drawZ;
    u8 padB2[2];
    u32 color;
    u8 padB8[0xC4 - 0xB8];
    s32 xC4, xC8;
} Shot_800D8854;

/* Turns the aim a little off, by a random even number on each of two axes. */
#define SPREAD_800D8854(mask, half) \
    rot.x += ((rand() & (mask)) - (half)) * 2; \
    rot.y += ((rand() & (mask)) - (half)) * 2

/* Starts a shot. It aims along the shooter's heading, or at the player when
   bit 0x40 of `opts` is clear; the aim is then spread at random, more widely
   on a harder setting (D_800B56B8). The speed comes from turning a unit vector
   by that aim, and is higher from the third level of D_800B56B7 on. Last, the
   position words are filled in and the shot is handed to the engine.
   The switch has a `case 2` beside `default`: with only two case values the
   compiler tests them one after the other, and the original has the three-way
   tree (the middle value first).
   The order of the first five statements and of the three stores into `dir`
   is the original's: both show in the order of the instructions. */
void func_800D8854(Shot_800D8854 *shot) {
    Vec16_800D8854 rot;
    Vec32_800D8854 dir;
    u8 *matrix;

    shot->flags |= 6;
    shot->xC4 = 0;
    shot->xC8 = 0;
    shot->x78 = W_800D9008;
    shot->x6 |= 0x20;
    if (shot->opts & 0x40) {
        rot.x = shot->pitch;
    } else {
        Homing_slot_free(shot->aim);
        rot.x = Camera_aim_pitch();
    }
    rot.y = shot->yaw & 0xFFF;
    rot.z = 0;
    if (shot->opts & 0x40) {
        SPREAD_800D8854(7, 4);
    } else {
        switch (D_800B56B8) {
        case 0:
            SPREAD_800D8854(3, 2);
            break;
        case 1:
            SPREAD_800D8854(7, 4);
            break;
        case 2:
        default:
            SPREAD_800D8854(0xF, 8);
            break;
        }
    }
    matrix = shot->matrix;
    RotMatrixYXZ(&rot, matrix);
    dir.y = 0x1000;
    dir.z = 0x1000;
    dir.x = 0x1000;
    ScaleMatrix(matrix, &dir);
    rot.x = 0;
    rot.y = 0;
    rot.z = -0x1000;
    ApplyMatrix(matrix, &rot, &dir);
    if (!(shot->opts & 0x40) && D_800B56B7 >= 3) {
        shot->speedX = (u32)(dir.x * 15) >> 1;
        shot->speedY = (u32)(dir.y * 15) >> 1;
        shot->speedZ = (u32)(dir.z * 15) >> 1;
    } else {
        shot->speedX = (u32)(dir.x * 25) >> 2;
        shot->speedY = (u32)(dir.y * 25) >> 2;
        shot->speedZ = (u32)(dir.z * 25) >> 2;
    }
    shot->accelX = 0;
    shot->accelY = 0;
    shot->accelZ = 0;
    shot->x7C = 0;
    if (shot->opts & 0x40) {
        shot->fixed.x += shot->speedX * 0x1C0;
        shot->fixed.y += shot->speedY * 0x1C0;
        shot->fixed.z += shot->speedZ * 0x1C0;
    }
    shot->drawX = shot->pos.x = ((Halves_800D8854 *)&shot->fixed.x)->hi;
    shot->drawY = shot->pos.y = ((Halves_800D8854 *)&shot->fixed.y)->hi;
    shot->drawZ = shot->pos.z = ((Halves_800D8854 *)&shot->fixed.z)->hi;
    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    shot->color = 0x02808080;
    Obj_model_set(shot, 0);
    shot->xB = Weapon_range_get(Player_work, 2);
    shot->routine++;
    func_800D8F08(shot, 0);
    func_800D8DC4(shot);
    Sound_call2(0x120, &shot->pos);
}

typedef struct { s32 x, y, z, w; } Fixed4_800D8C4C;
typedef struct { s16 x, y, z, w; } Short4_800D8C4C;

/*
 * Moves a shot: ends it (variant 1) on a hit or a nonzero halfword at 0x7C,
 * ends it when the life byte at 0xB runs out, else adds the velocity at
 * 0x44 to the fixed-point position and copies the whole part out.
 */
void func_800D8C4C(u8 *shot) {
    s32 Shot_hit_check();
    void Shot_free();
    void Pl_shot_free();
    u8 life;

    if (Shot_hit_check(shot, 0) || *(s16 *)(shot + 0x7C) != 0) {
        if (shot[3] & 0x40) {
            Shot_free(shot);
        } else {
            Pl_shot_free(shot);
        }
        func_800D8F08(shot, 1);
        return;
    }
    *(Fixed4_800D8C4C *)(shot + 0x34) = *(Fixed4_800D8C4C *)(shot + 0x1C);
    *(Short4_800D8C4C *)(shot + 0x2C) = *(Short4_800D8C4C *)(shot + 0x14);
    life = shot[0xB];
    shot[0xB] = life + 0xFF;
    if (life != 0) {
        *(s32 *)(shot + 0x1C) += *(s16 *)(shot + 0x44) << 8;
        *(s32 *)(shot + 0x20) += *(s16 *)(shot + 0x46) << 8;
        *(s32 *)(shot + 0x24) += *(s16 *)(shot + 0x48) << 8;
        *(u16 *)(shot + 0xAC) = *(u16 *)(shot + 0x14) = *(u16 *)(shot + 0x1E);
        *(u16 *)(shot + 0xAE) = *(u16 *)(shot + 0x16) = *(u16 *)(shot + 0x22);
        *(u16 *)(shot + 0xB0) = *(u16 *)(shot + 0x18) = *(u16 *)(shot + 0x26);
    } else {
        if (shot[3] & 0x40) {
            Shot_free(shot);
        } else {
            Pl_shot_free(shot);
        }
        return;
    }
    func_800D8DC4(shot);
}

extern s8 D_800B5321;
s32 Weapon_attack_get(void *, s32);
void Hit_capsule_add();

/* Draws the effect from the point at 0x14 to its mirror image through the point at 0x2C; flags at 3 and the byte at 0xC pick the size and colour. */
void func_800D8DC4(u8 *shot)
{
    s16 mirrored[4];
    s32 color = Weapon_attack_get(Player_work, 2);

    mirrored[0] = *(s16 *)(shot + 0x14) * 2 - *(u16 *)(shot + 0x2C);
    mirrored[1] = *(s16 *)(shot + 0x16) * 2 - *(u16 *)(shot + 0x2E);
    mirrored[2] = *(s16 *)(shot + 0x18) * 2 - *(u16 *)(shot + 0x30);
    if (D_800B5321 == 0) {
        color = 0x1000;
    }
    if (shot[3] & 0x40) {
        color = 0x8000005;
        Hit_capsule_add(mirrored, 0x20, shot + 0x14, 0x20, 0x200, 0xA000, shot[1], shot + 0xC4, color, 0, 0x80);
    } else if (*(s8 *)(shot + 0xC) != 0) {
        Hit_capsule_add(mirrored, 0x20, shot + 0x14, 0x20, 0x200, 0x6000, shot[1], shot + 0xC4, color | 0x8000000, 0, 0x80);
    } else {
        Hit_capsule_add(mirrored, 0x20, shot + 0x14, 0x20, 0x200, 0x4000, shot[1], shot + 0xC4, color | 0x8000000, 0, 0x80);
    }
}

/* Spawn a shot (object type 0x85) at the actor's position with its speed; the
   actor's kind at 3 decides the shot's variant and which side it is angled to. */
void func_800D8F08(u8 *actor, s32 variant) {
    extern u8 *Effect_alloc();
    u8 *shot = Effect_alloc();

    if (shot != 0) {
        shot[0] = 1;
        shot[2] = 0x85;
        *(s16 *)(shot + 0x1C) = *(s16 *)(actor + 0x14);
        *(s16 *)(shot + 0x1E) = *(s16 *)(actor + 0x16);
        *(s16 *)(shot + 0x20) = *(s16 *)(actor + 0x18);
        *(s16 *)(shot + 0x30) = *(s16 *)(actor + 0x44);
        *(s16 *)(shot + 0x32) = *(s16 *)(actor + 0x46);
        *(s16 *)(shot + 0x34) = *(s16 *)(actor + 0x48);
        if (actor[3] == 0x40) {
            *(s32 *)(shot + 0x40) = (*(s16 *)(actor + 0x64) + 0x400) & 0xFFF;
            shot[3] = variant + 0x10;
        } else if (actor[3] == 0x41) {
            *(s32 *)(shot + 0x40) = (*(s16 *)(actor + 0x64) - 0x400) & 0xFFF;
            shot[3] = variant + 0x10;
        } else if (actor[3] == 0x42) {
            *(s32 *)(shot + 0x40) = 0xFFFF;
            shot[3] = variant + 0x10;
        } else {
            *(s32 *)(shot + 0x40) = (*(s16 *)(actor + 0x64) + 0x400) & 0xFFF;
            shot[3] = variant;
        }
    }
}

