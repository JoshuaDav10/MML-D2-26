#include "common.h"

/* Runs the handler selected by the byte at 0x8, then func_80051BAC. */
void func_800D8804(void *arg0) {
    extern s32 W_800D90CC[];
    void func_80051BAC();
    u8 *obj = arg0;

    ((void (*)())W_800D90CC[obj[8]])(obj);
    func_80051BAC(obj);
}

#include "types.h"
typedef struct { s16 x, y, z, w; } Short4_800D8854;
typedef struct { s32 x, y, z, w; } Vector_800D8854;
typedef struct { s16 m[3][3]; s32 t[3]; } Matrix_800D8854;

/*
 * Fires the shot at a random pitch, plus a pair of side shots for each level
 * of the byte at D_800B56D8 (up to two pairs), then sounds 0x12A.
 */
void func_800D8854(u8 *shot) {
    void func_800354E0();
    s32 func_80039B80();
    u8 *func_80031598();
    s32 rand();
    void func_800D8E44();
    void Sound_call2();
    extern s8 D_800B56D8;
    s8 *level;
    Short4_800D8854 dir;
    Short4_800D8854 angle;
    Vector_800D8854 out;
    Matrix_800D8854 matrix;
    u8 *child;

    func_800354E0(*(s8 *)(shot + 0xD));
    angle.x = func_80039B80();
    func_800D8E44(shot, angle.x, *(s16 *)(shot + 0x64));
    child = func_80031598();
    if (child != 0) {
        func_800D8DD8(shot, child);
        func_800D8E44(child, angle.x, *(s16 *)(shot + 0x64) + 0x80 + (rand() & 0x1F));
    }
    child = func_80031598();
    if (child != 0) {
        func_800D8DD8(shot, child);
        func_800D8E44(child, angle.x, *(s16 *)(shot + 0x64) - 0x80 + (rand() & 0x1F));
    }
    level = &D_800B56D8;
    if (*level > 0) {
        child = func_80031598();
        if (child != 0) {
            func_800D8DD8(shot, child);
            func_800D8E44(child, angle.x, *(s16 *)(shot + 0x64) + 0x100 + (rand() & 0x1F));
        }
        child = func_80031598();
        if (child != 0) {
            func_800D8DD8(shot, child);
            func_800D8E44(child, angle.x, *(s16 *)(shot + 0x64) - 0x100 + (rand() & 0x1F));
        }
        if (*level >= 2) {
            child = func_80031598();
            if (child != 0) {
                func_800D8DD8(shot, child);
                func_800D8E44(child, angle.x, *(s16 *)(shot + 0x64) + 0x180 + (rand() & 0x1F));
            }
            child = func_80031598();
            if (child != 0) {
                func_800D8DD8(shot, child);
                func_800D8E44(child, angle.x, *(s16 *)(shot + 0x64) - 0x180 + (rand() & 0x1F));
            }
        }
    }
    Sound_call2(0x12A, shot + 0x14);
}

#include "stage_a3_vec.h"
s32 func_80037694();
void func_80031930();
void func_800D8C2C();
void func_800D8D28();

/* One frame of a shot: runs the hit routine on a hit; else moves it, cycles its two bytes at 0x96/0x97 from a six-entry table and removes it after 90 frames. */
void func_800D8A6C(u8 *shot)
{
    extern struct { s32 first; s32 second; } W_800D909C[];
    s32 unused[8]; /* the original frame has 32 bytes that nothing uses */
    u8 life;

    if (func_80037694(shot, 0x20) || *(s16 *)(shot + 0x7C) != 0) {
        func_800D8C2C(shot);
        func_80031930(shot);
        return;
    }
    *(A3Vec *)(shot + 0x34) = *(A3Vec *)(shot + 0x1C);
    *(A3SVec *)(shot + 0x2C) = *(A3SVec *)(shot + 0x14);
    *(s16 *)(shot + 0x7C) = 0;
    *(u16 *)(shot + 0x44) += *(u16 *)(shot + 0x4C);
    *(u16 *)(shot + 0x46) += *(u16 *)(shot + 0x4E);
    *(u16 *)(shot + 0x48) += *(u16 *)(shot + 0x50);
    life = shot[0xB];
    shot[0xB] = life + 1;
    if (life < 0x5A) {
        *(s32 *)(shot + 0x1C) += *(s16 *)(shot + 0x44) << 8;
        *(s32 *)(shot + 0x20) += *(s16 *)(shot + 0x46) << 8;
        *(s32 *)(shot + 0x24) += *(s16 *)(shot + 0x48) << 8;
        *(s32 *)(shot + 0x8C) = 0x2C808080;
        *(u16 *)(shot + 0x90) = *(u16 *)(shot + 0x14) = *(u16 *)(shot + 0x1E);
        *(u16 *)(shot + 0x92) = *(u16 *)(shot + 0x16) = *(u16 *)(shot + 0x22);
        *(u16 *)(shot + 0x94) = *(u16 *)(shot + 0x18) = *(u16 *)(shot + 0x26);
    } else {
        func_80031930(shot);
        return;
    }
    func_800D8D28(shot);
    if (++shot[9] >= 6) {
        shot[9] = 0;
    }
    shot[0x96] = W_800D909C[shot[9]].first;
    shot[0x97] = W_800D909C[shot[9]].second;
}

typedef struct { s16 x, y, z, w; } Pos_800D8C2C;

/* Spawn an effect (type 0x80, variant 2) at the actor's position, with
   D_800B56D4 held at 2 or less as its byte at 0xD. */
void func_800D8C2C(u8 *actor) {
    extern u8 *func_80031618();
    extern s8 D_800B56D4;
    u8 *effect = func_80031618();
    s32 level;

    if (effect != 0) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 2;
        level = D_800B56D4;
        if (level >= 3) {
            level = 2;
        }
        effect[0xD] = level;
        effect[0xE] = 1;
        *(Pos_800D8C2C *)(effect + 0x38) = *(Pos_800D8C2C *)(actor + 0x14);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ARM06R/../../../asm/ARM06R/ovl0__progbin_r3_shl06.bin/nonmatchings/Code800D8804", func_800D8CB8);

/* Spawns an effect of type 0x83 at this object's position. */
void func_800D8CC0(u8 *obj) {
    u8 *func_80031618();
    u8 *child = func_80031618();

    if (child != 0) {
        child[0] = 1;
        child[2] = 0x83;
        child[3] = 1;
        *(u16 *)(child + 0x1C) = *(u16 *)(obj + 0x14);
        *(u16 *)(child + 0x1E) = *(u16 *)(obj + 0x16);
        *(u16 *)(child + 0x20) = *(u16 *)(obj + 0x18);
    }
}

/*
 * Draws the shot's trail from 0x14 to 0x2C through func_8003430C, in the
 * colour func_800375D4 gives; a set byte at 0xC changes one size value.
 */
void func_800D8D28(u8 *shot) {
    s32 func_800375D4();
    void func_8003430C();
    extern u8 Player_work[];
    s32 color = func_800375D4(Player_work, 6);

    if (*(s8 *)(shot + 0xC) != 0) {
        func_8003430C(shot + 0x14, 0x20, shot + 0x2C, 0x20, 0x200, 0x6000, shot[1], shot + 0xC4,
                      color | 0x88000000, 0, 0x80);
    } else {
        func_8003430C(shot + 0x14, 0x20, shot + 0x2C, 0x20, 0x200, 0x4000, shot[1], shot + 0xC4,
                      color | 0x88000000, 0, 0x80);
    }
}

#include "stage_a3_vec.h"

/* Hands a shot's owner, position and reach over to another object and switches it on. */
void func_800D8DD8(u8 *shot, u8 *child)
{
    child[0] = 1;
    child[2] = shot[2];
    child[0xC] = shot[0xC];
    *(A3SVec *)(child + 0x14) = *(A3SVec *)(shot + 0x14);
    *(A3Vec *)(child + 0x1C) = *(A3Vec *)(shot + 0x1C);
    *(u16 *)(child + 0x64) = *(u16 *)(shot + 0x64);
}

typedef struct { s16 vx, vy, vz, pad; } Sv_800D8E44;
typedef struct { s32 vx, vy, vz, pad; } Vec_800D8E44;
typedef struct { s16 m[3][3]; s32 t[3]; } Mat_800D8E44;
typedef struct { s32 first, second; } Frame_800D8E44;

/* Set up a shot fired at the two angles given: a little random drop and random
   speed, its trail started at its own position, and its first animation frame. */
void func_800D8E44(u8 *shot, s32 pitch, s32 yaw) {
    extern s32 rand();
    extern void RotMatrixYXZ();
    extern void ApplyMatrix();
    extern s32 func_80037634();
    extern void func_800D8CB8();
    extern u8 W_800D9090[];
    extern Frame_800D8E44 W_800D909C[];
    extern u8 Player_work[];
    Sv_800D8E44 dir;
    Sv_800D8E44 angles;
    Vec_800D8E44 aimed;
    Mat_800D8E44 matrix;
    u32 speed;
    s32 drop;

    *(u8 **)(shot + 0x78) = W_800D9090;
    *(s32 *)(shot + 0xC4) = 0;
    *(s32 *)(shot + 0xC8) = 0;
    shot[0] |= 2;
    shot[6] |= 0x20;
    drop = (rand() & 0xF) + 0x10;
    angles.vx = pitch - drop;
    angles.vy = yaw & 0xFFF;
    angles.vz = 0;
    RotMatrixYXZ(&angles, &matrix);
    dir.vx = 0;
    dir.vy = 0;
    dir.vz = -0x1000;
    ApplyMatrix(&matrix, &dir, &aimed);
    dir.vx = aimed.vx;
    dir.vy = aimed.vy;
    dir.vz = aimed.vz;
    speed = func_80037634(Player_work, 6);
    speed += rand() & 0x1F;
    *(s16 *)(shot + 0x44) = (dir.vx * speed) >> 4;
    *(s16 *)(shot + 0x46) = (dir.vy * speed) >> 4;
    *(s16 *)(shot + 0x48) = (dir.vz * speed) >> 4;
    *(Sv_800D8E44 *)(shot + 0xA4) = dir;
    *(s16 *)(shot + 0x4C) = 0;
    *(s16 *)(shot + 0x4E) = 0x200;
    *(s16 *)(shot + 0x50) = 0;
    *(s32 *)(shot + 0x88) = 0x3D48000E;
    *(s32 *)(shot + 0x8C) = 0x2C808080;
    *(s16 *)(shot + 0x90) = *(s16 *)(shot + 0x14) = *(s16 *)(shot + 0x1E);
    *(s16 *)(shot + 0x92) = *(s16 *)(shot + 0x16) = *(s16 *)(shot + 0x22);
    *(s16 *)(shot + 0x94) = *(s16 *)(shot + 0x18) = *(s16 *)(shot + 0x26);
    *(Vec_800D8E44 *)(shot + 0x34) = *(Vec_800D8E44 *)(shot + 0x1C);
    *(Sv_800D8E44 *)(shot + 0x2C) = *(Sv_800D8E44 *)(shot + 0x14);
    shot[0x96] = W_800D909C[0].first;
    shot[0x97] = W_800D909C[0].second;
    *(s16 *)(shot + 0x98) = 0x18;
    shot[0xB] = 0;
    func_800D8CB8(shot, &matrix);
    shot[9] = 0;
    shot[8]++;
    if (shot[0xA] != 0) {
        *(s16 *)(shot + 0x32) = *(s16 *)(shot + 0x1A) = 0x6208;
    } else {
        *(s16 *)(shot + 0x32) = *(s16 *)(shot + 0x1A) = 0x4208;
    }
    func_800D8D28(shot);
}

