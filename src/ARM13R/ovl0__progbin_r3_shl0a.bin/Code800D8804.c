#include "common.h"

/* Runs the handler selected by the byte at 0x8, then func_80051BAC. */
void func_800D8804(void *arg0) {
    extern s32 W_800D8F50[];
    void func_80051BAC();
    u8 *obj = arg0;

    ((void (*)())W_800D8F50[obj[8]])(obj);
    func_80051BAC(obj);
}

#include "types.h"
typedef struct { s32 x, y, z, w; } Fixed4_800D8854;
typedef struct { s16 x, y, z, w; } Short4_800D8854;
typedef struct { s32 x, y, z, w; } Vector_800D8854;
typedef struct { s16 m[3][3]; s32 t[3]; } Matrix_800D8854;

/*
 * Fires a shot: a direction from a random pitch and the yaw at 0x64, scaled by
 * Weapon_range_get into the velocity, with colour and size taken by the level at
 * D_800B56F4; then sounds 0x12F.
 */
void func_800D8854(u8 *shot) {
    void Homing_slot_free();
    s32 Camera_aim_pitch();
    s32 Weapon_range_get();
    void RotMatrixYXZ();
    void ApplyMatrix();
    void Sound_call2();
    extern u8 Player_work[];
    extern u8 W_800D8F04[];
    extern u16 W_800D8F10[];
    extern s32 W_800D8F20[];
    extern s8 D_800B56F4;
    Short4_800D8854 dir;
    Vector_800D8854 out;
    Matrix_800D8854 matrix;
    s32 speed;
    s32 color;

    shot[0] |= 0xA;
    shot[6] |= 0x20;
    Homing_slot_free(*(s8 *)(shot + 0xD));
    *(s32 *)(shot + 0xC4) = 0;
    *(s32 *)(shot + 0xC8) = 0;
    *(u8 **)(shot + 0x78) = W_800D8F04;
    dir.x = Camera_aim_pitch() - 0x80;
    dir.y = *(u16 *)(shot + 0x64) & 0xFFF;
    dir.z = 0;
    RotMatrixYXZ(&dir, &matrix);
    dir.x = 0;
    dir.y = 0;
    dir.z = -0x1000;
    ApplyMatrix(&matrix, &dir, &out);
    dir.x = out.x;
    dir.y = out.y;
    dir.z = out.z;
    speed = Weapon_range_get(Player_work, 0xA);
    *(u16 *)(shot + 0x44) = (dir.x * speed) >> 4;
    *(u16 *)(shot + 0x46) = (dir.y * speed) >> 4;
    *(u16 *)(shot + 0x48) = (dir.z * speed) >> 4;
    *(Short4_800D8854 *)(shot + 0xA4) = dir;
    *(s16 *)(shot + 0x4C) = 0;
    *(s16 *)(shot + 0x4E) = 0x200;
    *(s16 *)(shot + 0x50) = 0;
    color = W_800D8F20[D_800B56F4];
    *(u32 *)(shot + 0x8C) = 0x2C808080;
    *(u16 *)(shot + 0x90) = *(u16 *)(shot + 0x14) = *(u16 *)(shot + 0x1E);
    *(u16 *)(shot + 0x92) = *(u16 *)(shot + 0x16) = *(u16 *)(shot + 0x22);
    *(u16 *)(shot + 0x94) = *(u16 *)(shot + 0x18) = *(u16 *)(shot + 0x26);
    *(u32 *)(shot + 0x88) = color;
    *(Fixed4_800D8854 *)(shot + 0x34) = *(Fixed4_800D8854 *)(shot + 0x1C);
    *(Short4_800D8854 *)(shot + 0x2C) = *(Short4_800D8854 *)(shot + 0x14);
    shot[0x96] = 0;
    shot[0x97] = 0;
    *(u16 *)(shot + 0x98) = W_800D8F10[D_800B56F4];
    *(s16 *)(shot + 0x7C) = 0;
    shot[0xB] = 0;
    shot[9] = 0;
    shot[8]++;
    func_800D8E48(shot);
    Sound_call2(0x12F, shot + 0x14);
}

#include "stage_a3_vec.h"
s32 Shot_hit_check();
void func_800D8BE8();
void Sound_call2();
void Pl_shot_free();
void func_800D8E48();

/* One frame of a shot: bursts with a sound on a hit; else moves it, changes its two bytes at 0x96/0x97 from an eight-entry table and draws it. */
void func_800D8A88(u8 *shot)
{
    extern struct { u8 first; u8 second; } W_800D8F40[];
    s32 unused[8]; /* the original frame has 32 bytes that nothing uses */
    s32 hit;
    s32 step;

    hit = Shot_hit_check(shot, 0x40);
    if (hit != 0 || *(s16 *)(shot + 0x7C) != 0) {
        /* Both arms are the same call. The original keeps the hit result in a
           register of its own, which this second test of it gives. */
        if (hit == 0x7FFF) {
            func_800D8BE8(shot);
        } else {
            func_800D8BE8(shot);
        }
        Sound_call2(0x130, shot + 0x14);
        Pl_shot_free(shot);
        return;
    }
    *(A3Vec *)(shot + 0x34) = *(A3Vec *)(shot + 0x1C);
    *(A3SVec *)(shot + 0x2C) = *(A3SVec *)(shot + 0x14);
    *(u16 *)(shot + 0x46) += *(u16 *)(shot + 0x4E);
    *(s32 *)(shot + 0x1C) += *(s16 *)(shot + 0x44) << 8;
    *(s32 *)(shot + 0x24) += *(s16 *)(shot + 0x48) << 8;
    *(s32 *)(shot + 0x20) += *(s16 *)(shot + 0x46) << 8;
    *(u16 *)(shot + 0x90) = *(u16 *)(shot + 0x14) = *(u16 *)(shot + 0x1E);
    *(u16 *)(shot + 0x92) = *(u16 *)(shot + 0x16) = *(u16 *)(shot + 0x22);
    *(u16 *)(shot + 0x94) = *(u16 *)(shot + 0x18) = *(u16 *)(shot + 0x26);
    step = ++shot[0xB] & 7;
    hit = W_800D8F40[step].first;
    shot[0x96] = hit;
    shot[0x97] = W_800D8F40[step].second;
    func_800D8E48(shot);
}

typedef struct { s16 x, y, z, w; } Pos_800D8BE8;

/* Spawn a burst of effects at the shot's position: one in the middle and a ring
   of 4, or of 8 and wider when D_800B56F4 is not zero. */
void func_800D8BE8(u8 *shot) {
    extern u8 *Effect_alloc();
    extern s32 rcos();
    extern s32 rsin();
    extern s8 D_800B56F4;
    u8 *effect;
    s32 i;

    if (D_800B56F4 == 0) {
        effect = Effect_alloc();
        if (effect != 0) {
            effect[0] = 5;
            effect[2] = 0x80;
            effect[3] = 2;
            effect[0xD] = 1;
            effect[0xE] = 1;
            *(Pos_800D8BE8 *)(effect + 0x38) = *(Pos_800D8BE8 *)(shot + 0x14);
        }
        for (i = 0; i < 4; i++) {
            effect = Effect_alloc();
            if (effect != 0) {
                effect[0] = 5;
                effect[2] = 0x80;
                effect[3] = 2;
                effect[0xD] = 0;
                effect[0xE] = 1;
                *(s16 *)(effect + 0x38) = *(u16 *)(shot + 0x14) + (rcos(i << 10) * 150 >> 12);
                *(s16 *)(effect + 0x3C) = *(u16 *)(shot + 0x18) + (rsin(i << 10) * 150 >> 12);
                *(s16 *)(effect + 0x3A) = *(s16 *)(shot + 0x16);
            }
        }
    } else {
        effect = Effect_alloc();
        if (effect != 0) {
            effect[0] = 5;
            effect[2] = 0x80;
            effect[3] = 2;
            effect[0xD] = 2;
            effect[0xE] = 1;
            *(Pos_800D8BE8 *)(effect + 0x38) = *(Pos_800D8BE8 *)(shot + 0x14);
        }
        for (i = 0; i < 8; i++) {
            effect = Effect_alloc();
            if (effect != 0) {
                effect[0] = 5;
                effect[2] = 0x80;
                effect[3] = 2;
                effect[0xD] = 1;
                effect[0xE] = 1;
                *(s16 *)(effect + 0x38) = *(u16 *)(shot + 0x14) + (rcos(i << 9) * 250 >> 12);
                *(s16 *)(effect + 0x3C) = *(u16 *)(shot + 0x18) + (rsin(i << 9) * 250 >> 12);
                *(s16 *)(effect + 0x3A) = *(s16 *)(shot + 0x16);
            }
        }
    }
}

extern u8 Player_work[];
s32 Weapon_attack_get(void *, s32);
void Hit_capsule_add();

/* Draws the effect between the points at 0x14 and 0x2C; a set byte at 0xC picks the larger of two sizes. */
void func_800D8E48(u8 *shot)
{
    s32 type = *(u16 *)(shot + 0x98);
    s32 color = Weapon_attack_get(Player_work, 1);

    if (*(s8 *)(shot + 0xC) != 0) {
        Hit_capsule_add(shot + 0x14, type, shot + 0x2C, type, 0x200, 0x6000, *(u8 *)(shot + 1), shot + 0xC4, color | 0x88000000, 0, 0x80);
    } else {
        Hit_capsule_add(shot + 0x14, type, shot + 0x2C, type, 0x200, 0x4000, *(u8 *)(shot + 1), shot + 0xC4, color | 0x88000000, 0, 0x80);
    }
}

