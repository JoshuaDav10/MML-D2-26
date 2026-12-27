#include "common.h"

/* Runs the handler selected by the byte at 0x8, then func_80051BAC. */
void func_800D8804(void *arg0) {
    extern s32 W_800D8E34[];
    void func_80051BAC();
    u8 *obj = arg0;

    ((void (*)())W_800D8E34[obj[8]])(obj);
    func_80051BAC(obj);
}

#include "types.h"
typedef struct { s32 x, y, z, w; } Fixed4_800D8854;
typedef struct { s16 x, y, z, w; } Short4_800D8854;
typedef struct { s32 x, y, z, w; } Vector_800D8854;
typedef struct { s16 m[3][3]; s32 t[3]; } Matrix_800D8854;

/*
 * Fires a shot: takes a direction from a random pitch and the yaw at 0x64,
 * keeps half of it at 0x4C, copies the start position, then sounds 0x122.
 */
void func_800D8854(u8 *shot) {
    void Homing_slot_free();
    s32 Camera_aim_pitch();
    void RotMatrixYXZ();
    void ApplyMatrix();
    void Sound_call2();
    extern u8 W_800D8E18[];
    extern u8 W_800D8E24[];
    extern s8 D_800B56BC;
    Short4_800D8854 dir;
    Short4_800D8854 angle;
    Vector_800D8854 out;
    Matrix_800D8854 matrix;

    shot[0] |= 2;
    shot[6] |= 0x20;
    Homing_slot_free(*(s8 *)(shot + 0xD));
    *(s32 *)(shot + 0xC4) = 0;
    *(s32 *)(shot + 0xC8) = 0;
    *(u8 **)(shot + 0x78) = W_800D8E18;
    angle.x = Camera_aim_pitch();
    angle.y = *(u16 *)(shot + 0x64) & 0xFFF;
    angle.z = 0;
    RotMatrixYXZ(&angle, &matrix);
    dir.x = 0;
    dir.y = 0;
    dir.z = -0x1000;
    ApplyMatrix(&matrix, &dir, &out);
    dir.x = out.x;
    dir.y = out.y;
    dir.z = out.z;
    *(s16 *)(shot + 0x44) = 0;
    *(s16 *)(shot + 0x46) = 0;
    *(s16 *)(shot + 0x48) = 0;
    *(Short4_800D8854 *)(shot + 0xA4) = dir;
    *(s16 *)(shot + 0x4C) = dir.x / 2;
    *(s16 *)(shot + 0x4E) = dir.y / 2;
    *(s16 *)(shot + 0x50) = dir.z / 2;
    *(u32 *)(shot + 0x88) = 0x3D08000E;
    *(u32 *)(shot + 0x8C) = 0x2C808080;
    *(u16 *)(shot + 0x90) = *(u16 *)(shot + 0x14) = *(u16 *)(shot + 0x1E);
    *(u16 *)(shot + 0x92) = *(u16 *)(shot + 0x16) = *(u16 *)(shot + 0x22);
    *(u16 *)(shot + 0x94) = *(u16 *)(shot + 0x18) = *(u16 *)(shot + 0x26);
    *(Fixed4_800D8854 *)(shot + 0x34) = *(Fixed4_800D8854 *)(shot + 0x1C);
    *(Short4_800D8854 *)(shot + 0x2C) = *(Short4_800D8854 *)(shot + 0x14);
    shot[0x96] = 0x80;
    shot[0x97] = 0x80;
    *(u16 *)(shot + 0x98) = W_800D8E24[D_800B56BC];
    *(s16 *)(shot + 0x7C) = 0;
    shot[0xB] = 0;
    shot[9] = 0;
    shot[8]++;
    if (shot[0xA] != 0) {
        *(u16 *)(shot + 0x32) = *(u16 *)(shot + 0x1A) = 0x6208;
    } else {
        *(u16 *)(shot + 0x32) = *(u16 *)(shot + 0x1A) = 0x4208;
    }
    func_800D8D5C(shot);
    Sound_call2(0x122, shot + 0x14);
}

#include "stage_a3_vec.h"
extern u8 Player_work[];
s32 Shot_hit_check();
s32 Weapon_range_get(void *, s32);
void Pl_shot_free();
void Swing_Camera2();
void func_800D8C6C();
void func_800D8CF4();

/* One frame of a shot: blasts and removes it on a hit; else moves it (slowing sideways speed for its first 15 frames) until the range stat runs out. */
void func_800D8A7C(u8 *shot)
{
    s32 unused[8]; /* the original frame has 32 bytes that nothing uses */
    u8 life;

    if (Shot_hit_check(shot, 0x20) || *(s16 *)(shot + 0x7C) != 0) {
        func_800D8C6C(shot);
        Swing_Camera2(0x14, 0x64, 0xFA0, shot + 0x14);
        Pl_shot_free(shot);
        return;
    }
    *(A3Vec *)(shot + 0x34) = *(A3Vec *)(shot + 0x1C);
    *(A3SVec *)(shot + 0x2C) = *(A3SVec *)(shot + 0x14);
    if (shot[0xB] < 0xF) {
        *(u16 *)(shot + 0x44) += *(u16 *)(shot + 0x4C);
        *(u16 *)(shot + 0x46) += *(u16 *)(shot + 0x4E);
        *(u16 *)(shot + 0x48) += *(u16 *)(shot + 0x50);
    }
    life = shot[0xB];
    shot[0xB] = life + 1;
    if (life < Weapon_range_get(Player_work, 3)) {
        if (shot[0xB] & 1) {
            shot[0x96] = 0xA0;
            shot[0x97] = 0x60;
        } else {
            shot[0x96] = 0x80;
            shot[0x97] = 0x80;
        }
        *(s32 *)(shot + 0x1C) += *(s16 *)(shot + 0x44) << 8;
        *(s32 *)(shot + 0x20) += *(s16 *)(shot + 0x46) << 8;
        *(s32 *)(shot + 0x24) += *(s16 *)(shot + 0x48) << 8;
        *(s32 *)(shot + 0x8C) = 0x2C808080;
        *(u16 *)(shot + 0x90) = *(u16 *)(shot + 0x14) = *(u16 *)(shot + 0x1E);
        *(u16 *)(shot + 0x92) = *(u16 *)(shot + 0x16) = *(u16 *)(shot + 0x22);
        *(u16 *)(shot + 0x94) = *(u16 *)(shot + 0x18) = *(u16 *)(shot + 0x26);
    } else {
        Pl_shot_free(shot);
        return;
    }
    func_800D8D5C(shot);
    if (shot[0xB] & 1) {
        func_800D8CF4(shot);
    }
}

typedef struct { s16 x, y, z, w; } Pos_800D8C6C;

/* Spawn an effect (type 0x80, variant 2) at the actor's position; its byte at 0xD
   comes from the table W_800D8E2C, picked by D_800B56BC. */
void func_800D8C6C(u8 *actor) {
    extern u8 *Effect_alloc();
    extern s8 D_800B56BC;
    extern u8 W_800D8E2C[];
    u8 *effect = Effect_alloc();

    if (effect != 0) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 2;
        effect[0xD] = W_800D8E2C[D_800B56BC];
        effect[0xE] = 1;
        *(Pos_800D8C6C *)(effect + 0x38) = *(Pos_800D8C6C *)(actor + 0x14);
    }
}

/* Spawns an effect of type 0x83 at this object's position. */
void func_800D8CF4(u8 *obj) {
    u8 *Effect_alloc();
    u8 *child = Effect_alloc();

    if (child != 0) {
        child[0] = 1;
        child[2] = 0x83;
        child[3] = 1;
        *(u16 *)(child + 0x1C) = *(u16 *)(obj + 0x14);
        *(u16 *)(child + 0x1E) = *(u16 *)(obj + 0x16);
        *(u16 *)(child + 0x20) = *(u16 *)(obj + 0x18);
    }
}

s32 Weapon_attack_get(void *, s32);
void Hit_capsule_add();

/* Draws the effect between the points at 0x14 and 0x2C; a set byte at 0xC picks the larger of two sizes. */
void func_800D8D5C(u8 *shot)
{
    s32 type = *(u16 *)(shot + 0x98);
    s32 color = Weapon_attack_get(Player_work, 3);

    if (*(s8 *)(shot + 0xC) != 0) {
        Hit_capsule_add(shot + 0x14, type, shot + 0x2C, type, 0x200, 0x6000, *(u8 *)(shot + 1), shot + 0xC4, color | 0x88000000, 0, 0x80);
    } else {
        Hit_capsule_add(shot + 0x14, type, shot + 0x2C, type, 0x200, 0x4000, *(u8 *)(shot + 1), shot + 0xC4, color | 0x88000000, 0, 0x80);
    }
}

