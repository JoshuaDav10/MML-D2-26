#include "common.h"

INCLUDE_ASM("config/overlay/splat.us.ARM09R/../../../asm/ARM09R/ovl0__progbin_r3_shl09.bin/nonmatchings/Code800D8804", func_800D8804);

INCLUDE_ASM("config/overlay/splat.us.ARM09R/../../../asm/ARM09R/ovl0__progbin_r3_shl09.bin/nonmatchings/Code800D8804", func_800D8848);

typedef struct { s32 x, y, z, w; } Fix_800D8884;
typedef struct { s16 x, y, z, w; } Pos_800D8884;

/* Set up a shot: play its sound and give it its first state, position copies and timer. */
void func_800D8884(u8 *shot) {
    extern u8 W_800D96F8[];
    extern void func_800354E0();
    extern void func_800D9570();
    void func_8002F9C4();
    extern void func_800D8F50();
    extern void Sound_call2();

    *(u8 **)(shot + 0x78) = W_800D96F8;
    *(s32 *)(shot + 0xBC) = 0;
    *(s32 *)(shot + 0xC0) = 0;
    *(s32 *)(shot + 0xC4) = 0;
    *(s32 *)(shot + 0xC8) = 0;
    shot[0] |= 6;
    shot[6] |= 0x20;
    func_800354E0(*(s8 *)(shot + 0xD));
    func_800D9570(shot);
    *(Fix_800D8884 *)(shot + 0x34) = *(Fix_800D8884 *)(shot + 0x1C);
    *(Pos_800D8884 *)(shot + 0x2C) = *(Pos_800D8884 *)(shot + 0x14);
    *(s32 *)(shot + 0xB4) = 0x2808080;
    func_8002F9C4(shot, shot + 3);
    func_800D8F50(shot);
    Sound_call2(0x12E, shot + 0x14);
    shot[0xF] = 0xD;
    shot[0xE] = 0;
    shot[8] = 1;
}

#include "types.h"
typedef struct { s32 x, y, z, w; } Fixed4_800D896C;
typedef struct { s16 x, y, z, w; } Short4_800D896C;

/*
 * Counts the byte at 0xF down and ends the object at zero; at 9 it calls two
 * set-up routines, and for counts 8 to 10 it calls func_800D922C.
 */
void func_800D896C(u8 *shot) {
    void func_80031930();
    void func_800D942C();
    void func_800D9570();
    void func_800D8F50();
    void func_800D922C();
    extern s8 D_800B56EE;
    s8 timer;

    timer = --shot[0xF];
    if (timer == 0) {
        func_80031930(shot);
        return;
    }
    if (timer == 9) {
        if (D_800B56EE != 0) {
            func_800D942C(shot);
        }
        func_800D947C(shot);
    }
    *(Fixed4_800D896C *)(shot + 0x34) = *(Fixed4_800D896C *)(shot + 0x1C);
    *(Short4_800D896C *)(shot + 0x2C) = *(Short4_800D896C *)(shot + 0x14);
    func_800D9570(shot);
    func_800D8F50(shot);
    if ((u32)(shot[0xF] - 8) < 3) {
        func_800D922C(shot);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ARM09R/../../../asm/ARM09R/ovl0__progbin_r3_shl09.bin/nonmatchings/Code800D8804", func_800D8A5C);

#include "stage_a3_vec.h"
extern u8 Player_work[];
extern A3SVec D_800B5578;
s32 func_80039B80();
void RotMatrixYXZ();
void ScaleMatrix();
void func_8002F9C4();
s32 func_80037634(void *, s32);
void func_800D9398();
void func_800D9608();

/* Sets up a shot: its matrix from the player's heading, its start position from D_800B5578, and a counter from weapon stat 9. */
void func_800D8A98(u8 *shot)
{
    extern u8 W_800D96F8[];
    A3SVec rotation;
    A3Vec scale;
    s32 stat;

    *(u8 **)(shot + 0x78) = W_800D96F8;
    *(s32 *)(shot + 0xC4) = 0;
    *(s32 *)(shot + 0xC8) = 0;
    shot[0] |= 6;
    shot[6] |= 0x20;
    rotation.x = *(s16 *)(shot + 0x54) = func_80039B80();
    rotation.y = *(u16 *)(shot + 0x56) = *(u16 *)(Player_work + 0x56);
    rotation.z = *(s16 *)(shot + 0x58) = 0x680;
    RotMatrixYXZ(&rotation, shot + 0x8C);
    scale.x = scale.y = scale.z = 0x200;
    ScaleMatrix(shot + 0x8C, &scale);
    func_800D9608(shot + 0x44, 0x32);
    *(A3SVec *)(shot + 0x14) = D_800B5578;
    *(A3SVec *)(shot + 0xAC) = *(A3SVec *)(shot + 0x14);
    *(s32 *)(shot + 0x1C) = *(s16 *)(shot + 0x14) << 16;
    *(s32 *)(shot + 0x20) = *(s16 *)(shot + 0x16) << 16;
    *(s32 *)(shot + 0x24) = *(s16 *)(shot + 0x18) << 16;
    *(A3Vec *)(shot + 0x34) = *(A3Vec *)(shot + 0x1C);
    *(A3SVec *)(shot + 0x2C) = *(A3SVec *)(shot + 0x14);
    *(s32 *)(shot + 0xB4) = 0x2808080;
    func_8002F9C4(shot, shot + 3);
    func_800D9398(shot);
    shot[0xE] = 4;
    stat = func_80037634(Player_work, 9);
    shot[8] = 1;
    shot[0xF] = stat / 50;
}

typedef struct { s32 x, y, z, w; } Fix_800D8C64;
typedef struct { s16 x, y, z, w; } Pos_800D8C64;

/* One frame of a flying shot: count down its timer and move it by its speed;
   when the timer runs out or func_80037694 reports a stop, go to state 2. */
void func_800D8C64(u8 *shot) {
    extern s32 func_80037694();
    void func_800D9398();

    if (--*(s8 *)(shot + 0xF) == 0) {
        shot[8] = 2;
    } else if (func_80037694(shot, 0) != 0) {
        shot[8] = 2;
    } else {
        *(Fix_800D8C64 *)(shot + 0x34) = *(Fix_800D8C64 *)(shot + 0x1C);
        *(Pos_800D8C64 *)(shot + 0x2C) = *(Pos_800D8C64 *)(shot + 0x14);
        *(s32 *)(shot + 0x1C) += *(s16 *)(shot + 0x44) << 8;
        *(s32 *)(shot + 0x20) += *(s16 *)(shot + 0x46) << 8;
        *(s32 *)(shot + 0x24) += *(s16 *)(shot + 0x48) << 8;
        *(s16 *)(shot + 0xAC) = *(s16 *)(shot + 0x14) = *(s16 *)(shot + 0x1E);
        *(s16 *)(shot + 0xAE) = *(s16 *)(shot + 0x16) = *(s16 *)(shot + 0x22);
        *(s16 *)(shot + 0xB0) = *(s16 *)(shot + 0x18) = *(s16 *)(shot + 0x26);
        func_800D9398(shot);
    }
}

typedef struct { s16 x, y, z, w; } Short4_800D8D68;
typedef struct { s32 x, y, z, w; } Vector_800D8D68;

/*
 * Builds the matrix at 0x8C from the angles at 0x54, scales it and sets the
 * colour word at 0xB4 by the count at 0xE, then counts it down.
 */
void func_800D8D68(u8 *shot) {
    void func_80031930();
    u8 *matrix = shot + 0x8C;
    Short4_800D8D68 angle;
    Vector_800D8D68 scale;
    s32 level;
    s8 timer;

    level = *(s8 *)(shot + 0xE);
    *(u32 *)(shot + 0xB4) = 0x2000000 | ((level << 5) << 16) | ((level << 5) << 8) | (level << 5);
    angle.x = *(u16 *)(shot + 0x54);
    angle.y = *(u16 *)(shot + 0x56);
    angle.z = *(u16 *)(shot + 0x58);
    RotMatrixYXZ(&angle, matrix);
    scale.x = scale.y = 0x200;
    scale.z = (*(s8 *)(shot + 0xE) << 4) + 0x100;
    ScaleMatrix(matrix, &scale);
    timer = --shot[0xE];
    if (timer == 0) {
        func_80031930(shot);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ARM09R/../../../asm/ARM09R/ovl0__progbin_r3_shl09.bin/nonmatchings/Code800D8804", func_800D8E2C);

INCLUDE_ASM("config/overlay/splat.us.ARM09R/../../../asm/ARM09R/ovl0__progbin_r3_shl09.bin/nonmatchings/Code800D8804", func_800D8E68);

INCLUDE_ASM("config/overlay/splat.us.ARM09R/../../../asm/ARM09R/ovl0__progbin_r3_shl09.bin/nonmatchings/Code800D8804", func_800D8EDC);

INCLUDE_ASM("config/overlay/splat.us.ARM09R/../../../asm/ARM09R/ovl0__progbin_r3_shl09.bin/nonmatchings/Code800D8804", func_800D8F50);

INCLUDE_ASM("config/overlay/splat.us.ARM09R/../../../asm/ARM09R/ovl0__progbin_r3_shl09.bin/nonmatchings/Code800D8804", func_800D922C);

INCLUDE_ASM("config/overlay/splat.us.ARM09R/../../../asm/ARM09R/ovl0__progbin_r3_shl09.bin/nonmatchings/Code800D8804", func_800D9398);

/* Spawns an effect of this object's type, linked to its byte at 0x1. */
void func_800D942C(u8 *shot) {
    u8 *func_80031598();
    u8 *child = func_80031598();

    if (child != 0) {
        child[0] = 1;
        child[2] = shot[2];
        child[3] = 1;
        child[0xC] = shot[1];
    }
}

extern A3SVec D_800B5558;
u8 *func_80031598();

/* Spawns an object a short random step from the point D_800B5558, handing on the shot's two owner bytes. */
void func_800D947C(u8 *shot)
{
    A3SVec direction, base;
    A3Vec position;
    u8 *child;

    base = D_800B5558;
    func_800D9608(&direction, 0x64);
    position.x = (base.x << 16) + (direction.x << 8);
    position.y = (base.y << 16) + (direction.y << 8);
    position.z = (base.z << 16) + (direction.z << 8);
    child = func_80031598();
    if (child != 0) {
        child[0] = 1;
        child[2] = shot[2];
        child[3] = 2;
        child[0xC] = shot[1];
        *(s16 *)(child + 0x90) = position.x >> 16;
        *(s16 *)(child + 0x92) = position.y >> 16;
        *(s16 *)(child + 0x94) = position.z >> 16;
    }
}

typedef struct { s16 x, y, z, w; } Pos_800D9570;

/* Start a shot at the position D_800B5578: fixed-point position at 0x1C and the
   s16 copies at 0x14 and 0xAC. */
void func_800D9570(u8 *shot) {
    Pos_800D9570 start;

    start = *(Pos_800D9570 *)&D_800B5578;
    *(s32 *)(shot + 0x1C) = start.x << 16;
    *(s32 *)(shot + 0x20) = start.y << 16;
    *(s32 *)(shot + 0x24) = start.z << 16;
    *(s16 *)(shot + 0xAC) = *(s16 *)(shot + 0x14) = start.x;
    *(s16 *)(shot + 0xAE) = *(s16 *)(shot + 0x16) = start.y;
    *(s16 *)(shot + 0xB0) = *(s16 *)(shot + 0x18) = start.z;
}

typedef struct { s16 x, y, z, w; } Short4_800D9608;
typedef struct { s32 x, y, z, w; } Vector_800D9608;
typedef struct { s16 m[3][3]; s32 t[3]; } Matrix_800D9608;

/* Gives a velocity of the given speed in a random pitch along the yaw at D_800B5206. */
void func_800D9608(s16 *velocity, s32 speed) {
    void ApplyMatrix();
    extern u16 D_800B5206;
    Matrix_800D9608 matrix;
    Short4_800D9608 dir;
    Vector_800D9608 vec;

    dir.x = func_80039B80();
    dir.y = D_800B5206;
    dir.z = 0;
    RotMatrixYXZ(&dir, &matrix);
    vec.x = vec.y = vec.z = 0x1000;
    ScaleMatrix(&matrix, &vec);
    dir.x = 0;
    dir.y = 0;
    dir.z = -0x1000;
    ApplyMatrix(&matrix, &dir, &vec);
    velocity[0] = (vec.x * speed) >> 4;
    velocity[1] = (vec.y * speed) >> 4;
    velocity[2] = (vec.z * speed) >> 4;
}

