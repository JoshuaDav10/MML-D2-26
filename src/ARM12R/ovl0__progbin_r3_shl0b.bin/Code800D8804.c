#include "common.h"

/* Runs the handler selected by the byte at 0x8, then func_80051BAC. */
void func_800D8804(void *arg0) {
    extern s32 W_800D8F88[];
    void func_80051BAC();
    u8 *obj = arg0;

    ((void (*)())W_800D8F88[obj[8]])(obj);
    func_80051BAC(obj);
}

#include "types.h"
typedef struct { s32 x, y, z, w; } Fixed4_800D8854;
typedef struct { s16 x, y, z, w; } Short4_800D8854;
typedef struct { s32 x, y, z, w; } Vector_800D8854;

/*
 * Starts the shot: flags and timers, a velocity along the yaw at 0x64, a start
 * point one step back, its matrix and colour, then sounds 0x132.
 */
void func_800D8854(u8 *shot) {
    void Homing_slot_free();
    s32 Weapon_attack_get();
    void RotMatrixYXZ();
    void ScaleMatrix();
    void ApplyMatrix();
    void Obj_model_set();
    void Sound_call2();
    extern u8 Player_work[];
    extern u8 W_800D8F7C[];
    u8 *matrix = shot + 0x8C;
    Short4_800D8854 angle;
    Vector_800D8854 vec;
    s32 level;
    s32 x, y, z;

    Homing_slot_free(*(s8 *)(shot + 0xD));
    *(u8 **)(shot + 0x78) = W_800D8F7C;
    shot[0x74] = 1;
    *(s32 *)(shot + 0xCC) = 0xF0;
    shot[0] |= 6;
    shot[6] |= 0x20;
    *(s32 *)(shot + 0xBC) = 0;
    *(s32 *)(shot + 0xC0) = 0;
    *(s32 *)(shot + 0xC4) = 0;
    *(s32 *)(shot + 0xC8) = 0;
    level = *(s8 *)(Player_work + 0x54C);
    *(s32 *)(shot + 0xD0) = level;
    *(s32 *)(shot + 0xD4) = Weapon_attack_get(Player_work, 0xB);
    angle.x = 0;
    angle.y = *(u16 *)(shot + 0x64) & 0xFFF;
    angle.z = 0;
    RotMatrixYXZ(&angle, matrix);
    vec.x = vec.z = vec.y = 0x1000;
    ScaleMatrix(matrix, &vec);
    angle.x = 0;
    angle.y = 0;
    angle.z = -0x1000;
    ApplyMatrix(matrix, &angle, &vec);
    *(u16 *)(shot + 0x44) = (u32)(vec.x * 5) >> 1;
    *(u16 *)(shot + 0x46) = (u32)(vec.y * 5) >> 1;
    *(u16 *)(shot + 0x48) = (u32)(vec.z * 5) >> 1;
    *(s16 *)(shot + 0x4C) = 0;
    *(s16 *)(shot + 0x4E) = 0x200;
    *(s16 *)(shot + 0x50) = 0;
    *(u16 *)(shot + 0xAC) = *(u16 *)(shot + 0x14) = *(u16 *)(shot + 0x1E);
    *(u16 *)(shot + 0xAE) = *(u16 *)(shot + 0x16) = *(u16 *)(shot + 0x22);
    *(u16 *)(shot + 0xB0) = *(u16 *)(shot + 0x18) = *(u16 *)(shot + 0x26);
    *(Fixed4_800D8854 *)(shot + 0x34) = *(Fixed4_800D8854 *)(shot + 0x1C);
    *(s32 *)(shot + 0x34) -= *(s16 *)(shot + 0x44) << 8;
    *(s32 *)(shot + 0x38) -= *(s16 *)(shot + 0x46) << 8;
    *(s32 *)(shot + 0x3C) -= *(s16 *)(shot + 0x48) << 8;
    x = *(s16 *)(shot + 0x36);
    y = *(s16 *)(shot + 0x3A);
    z = *(s16 *)(shot + 0x3E);
    *(s16 *)(shot + 0x2C) = x;
    *(s16 *)(shot + 0x2E) = y;
    *(s16 *)(shot + 0x30) = z;
    *(s16 *)(shot + 0x7C) = 0;
    vec.x = vec.z = 0x200;
    vec.y = 0x300;
    ScaleMatrix(matrix, &vec);
    if (*(s32 *)(shot + 0xD0) != 0) {
        *(u32 *)(shot + 0xB4) = 0x8080C0;
    } else {
        *(u32 *)(shot + 0xB4) = 0x808080;
    }
    Obj_model_set(shot, 0);
    func_800D8E64(shot, 0x4000);
    Sound_call2(0x132, shot + 0x14);
    shot[8] = 1;
}

#include "stage_a3_vec.h"
s32 Shot_hit_check();
s32 func_80048C60();
s32 func_8004B414();
void func_8004AC8C();
void Pl_shot_free();
void func_800D8EF4();
void func_800D8E64();

/* One frame of a falling shot: ends it on a hit or out of bounds; else moves it, lands or stops it from the map test, and draws it. */
void func_800D8AAC(u8 *shot)
{
    s32 floor;

    if (Shot_hit_check(shot, 0) == 0x7FFF || *(s16 *)(shot + 0x7C) != 0 || func_80048C60(shot + 0x14) == 0) {
        func_800D8EF4(shot);
        Pl_shot_free(shot);
        return;
    }
    *(A3Vec *)(shot + 0x34) = *(A3Vec *)(shot + 0x1C);
    *(A3SVec *)(shot + 0x2C) = *(A3SVec *)(shot + 0x14);
    *(u16 *)(shot + 0x46) += *(u16 *)(shot + 0x4E);
    *(s32 *)(shot + 0x1C) += *(s16 *)(shot + 0x44) << 8;
    *(s32 *)(shot + 0x24) += *(s16 *)(shot + 0x48) << 8;
    *(s32 *)(shot + 0x20) += *(s16 *)(shot + 0x46) << 8;
    *(u16 *)(shot + 0xAC) = *(u16 *)(shot + 0x14) = *(u16 *)(shot + 0x1E);
    *(u16 *)(shot + 0xAE) = *(u16 *)(shot + 0x16) = *(u16 *)(shot + 0x22);
    *(u16 *)(shot + 0xB0) = *(u16 *)(shot + 0x18) = *(u16 *)(shot + 0x26);
    floor = func_8004B414(shot);
    if (floor >= 0) {
        if (floor & 0x1000) {
            shot[0x74] = 0;
            shot[8] = 2;
        }
        func_8004AC8C(shot + 0x44, floor);
    } else {
        shot[0x74] = 0;
        shot[8] = 2;
    }
    func_800D8E64(shot, 0x4000);
}

typedef struct { s32 x, y, z, w; } Fix_800D8C1C;
typedef struct { s16 x, y, z, w; } Pos_800D8C1C;

/* One frame of a shot that stays on the ground: move it, follow the height
   func_80048E6C gives, and go to state 3 when the timer at 0xCC runs out. */
void func_800D8C1C(u8 *shot) {
    extern s32 func_80048E6C();
    extern void func_80050C2C();

    if (Shot_hit_check(shot, 0) == 0x7FFF) {
        func_800D8EF4(shot);
        Pl_shot_free(shot);
        return;
    }
    *(Fix_800D8C1C *)(shot + 0x34) = *(Fix_800D8C1C *)(shot + 0x1C);
    *(Pos_800D8C1C *)(shot + 0x2C) = *(Pos_800D8C1C *)(shot + 0x14);
    func_80050C2C(shot);
    func_8004B414(shot);
    *(s16 *)(shot + 0x16) = func_80048E6C(shot);
    *(s32 *)(shot + 0x20) = *(s16 *)(shot + 0x16) << 16;
    *(s16 *)(shot + 0xAC) = *(s16 *)(shot + 0x14);
    *(s16 *)(shot + 0xAE) = *(s16 *)(shot + 0x16);
    *(s16 *)(shot + 0xB0) = *(s16 *)(shot + 0x18);
    if (--*(s32 *)(shot + 0xCC) == 0) {
        *(s32 *)(shot + 0xCC) = 0x3C;
        shot[8] = 3;
    }
    func_800D8E64(shot, 0x6000);
}

typedef struct { s32 x, y, z, w; } Fixed4_800D8D14;
typedef struct { s16 x, y, z, w; } Short4_800D8D14;
typedef struct {
    u8 pad00[0x14];
    Short4_800D8D14 pos;       /* 0x14: whole part of the position */
    Fixed4_800D8D14 fine;      /* 0x1C: position in 1/65536 */
    Short4_800D8D14 last;      /* 0x2C: pos of the frame before */
    Fixed4_800D8D14 lastFine;  /* 0x34 */
    u8 pad44[0xAC - 0x44];
    Short4_800D8D14 drawPos;   /* 0xAC */
    u32 colour;                /* 0xB4 */
    u8 padB8[0xCC - 0xB8];
    s32 timer;                 /* 0xCC */
    s32 xD0;                   /* 0xD0: picks between the two dim colours */
} Shot_800D8D14;

/*
 * Runs the shot each frame: follows the height func_80048E6C gives, picks its
 * colour, and ends when the count at 0xCC runs out or on a 0x7FFF hit result.
 */
void func_800D8D14(Shot_800D8D14 *shot) {
    void func_80050C2C();
    s32 func_80048E6C();
    void Sound_call2();
    s32 *timer;
    s32 height;
    u16 frame;
    s32 hit;

    hit = Shot_hit_check(shot, 0);
    timer = &shot->timer;
    if (hit == 0x7FFF) {
        goto end;
    }
    shot->lastFine = shot->fine;
    shot->last = shot->pos;
    func_80050C2C(shot);
    func_8004B414(shot);
    height = func_80048E6C(shot);
    shot->pos.y = height;
    shot->fine.y = height << 16;
    shot->drawPos.x = shot->pos.x;
    shot->drawPos.y = shot->pos.y;
    shot->drawPos.z = shot->pos.z;
    frame = *(u16 *)0x1F800002;
    if (frame & 2) {
        if (frame & 1) {
            Sound_call2(0x133, &shot->pos);
        }
        shot->colour = 0xE0E0E0;
    } else if (shot->xD0 != 0) {
        shot->colour = 0x8080C0;
    } else {
        shot->colour = 0x808080;
    }
    if (--*timer == 0) {
    end:
        func_800D8EF4(shot);
        Pl_shot_free(shot);
        return;
    }
    func_800D8E64(shot, 0x6000);
}

void Hit_sphere_add();

/* Draws the shot a little above its position at the width given, with the colour kept at 0xD4, then clears the four words at 0xBC. */
void func_800D8E64(u8 *shot, s32 width)
{
    s16 point[4];

    point[0] = *(u16 *)(shot + 0x14);
    point[1] = *(u16 *)(shot + 0x16) - 0x28;
    point[2] = *(u16 *)(shot + 0x18);
    Hit_sphere_add(point, 0x30, 0, width & 0xFFFF, shot[1], shot + 0xC4, *(s32 *)(shot + 0xD4) | 0x8000000, 0, 0x80);
    *(s32 *)(shot + 0xBC) = 0;
    *(s32 *)(shot + 0xC0) = 0;
    *(s32 *)(shot + 0xC4) = 0;
    *(s32 *)(shot + 0xC8) = 0;
}

typedef struct { s16 x, y, z, w; } Pos_800D8EF4;

/* Spawn an effect (type 0x80, variant 2) at the shot's position; its byte at 0xD
   comes from the table W_800D8F98, picked by the word at 0xD0. */
void func_800D8EF4(u8 *shot) {
    extern u8 *Effect_alloc();
    extern u8 W_800D8F98[];
    u8 *effect = Effect_alloc();

    if (effect != 0) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 2;
        effect[0xC] = 1;
        effect[0xD] = W_800D8F98[*(s32 *)(shot + 0xD0)];
        effect[0xE] = 1;
        *(Pos_800D8EF4 *)(effect + 0x38) = *(Pos_800D8EF4 *)(shot + 0x14);
    }
}

