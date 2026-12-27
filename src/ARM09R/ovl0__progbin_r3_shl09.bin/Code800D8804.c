#include "common.h"

/* Per-frame update: clears the top bit of the byte at 3 and runs the routine it selects. */
void func_800D8804(u8 *shot)
{
    extern void (*W_800D9730[])();

    shot[3] &= 0x7F;
    W_800D9730[shot[3]](shot);
}

/* Run the state handler picked by the byte at 8 of the work area. */
void func_800D8848(u8 *work) {
    extern void (*W_800D973C[])();

    W_800D973C[work[8]](work);
}

typedef struct { s32 x, y, z, w; } Fix_800D8884;
typedef struct { s16 x, y, z, w; } Pos_800D8884;

/* Set up a shot: play its sound and give it its first state, position copies and timer. */
void func_800D8884(u8 *shot) {
    extern u8 W_800D96F8[];
    extern void Homing_slot_free();
    extern void func_800D9570();
    void Obj_model_set();
    extern void func_800D8F50();
    extern void Sound_call2();

    *(u8 **)(shot + 0x78) = W_800D96F8;
    *(s32 *)(shot + 0xBC) = 0;
    *(s32 *)(shot + 0xC0) = 0;
    *(s32 *)(shot + 0xC4) = 0;
    *(s32 *)(shot + 0xC8) = 0;
    shot[0] |= 6;
    shot[6] |= 0x20;
    Homing_slot_free(*(s8 *)(shot + 0xD));
    func_800D9570(shot);
    *(Fix_800D8884 *)(shot + 0x34) = *(Fix_800D8884 *)(shot + 0x1C);
    *(Pos_800D8884 *)(shot + 0x2C) = *(Pos_800D8884 *)(shot + 0x14);
    *(s32 *)(shot + 0xB4) = 0x2808080;
    Obj_model_set(shot, shot + 3);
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
    void Pl_shot_free();
    void func_800D942C();
    void func_800D9570();
    void func_800D8F50();
    void func_800D922C();
    extern s8 D_800B56EE;
    s8 timer;

    timer = --shot[0xF];
    if (timer == 0) {
        Pl_shot_free(shot);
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

/* Run the state handler picked by the byte at 8 of the work area. */
void func_800D8A5C(u8 *work) {
    extern void (*W_800D9744[])();

    W_800D9744[work[8]](work);
}

#include "stage_a3_vec.h"
extern u8 Player_work[];
extern A3SVec D_800B5578;
s32 Camera_aim_pitch();
void RotMatrixYXZ();
void ScaleMatrix();
void Obj_model_set();
s32 Weapon_range_get(void *, s32);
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
    rotation.x = *(s16 *)(shot + 0x54) = Camera_aim_pitch();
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
    Obj_model_set(shot, shot + 3);
    func_800D9398(shot);
    shot[0xE] = 4;
    stat = Weapon_range_get(Player_work, 9);
    shot[8] = 1;
    shot[0xF] = stat / 50;
}

typedef struct { s32 x, y, z, w; } Fix_800D8C64;
typedef struct { s16 x, y, z, w; } Pos_800D8C64;

/* One frame of a flying shot: count down its timer and move it by its speed;
   when the timer runs out or Shot_hit_check reports a stop, go to state 2. */
void func_800D8C64(u8 *shot) {
    extern s32 Shot_hit_check();
    void func_800D9398();

    if (--*(s8 *)(shot + 0xF) == 0) {
        shot[8] = 2;
    } else if (Shot_hit_check(shot, 0) != 0) {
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
    void Pl_shot_free();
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
        Pl_shot_free(shot);
    }
}

/* Run the state handler picked by the byte at 8 of the work area. */
void func_800D8E2C(u8 *work) {
    extern void (*W_800D9750[])();

    W_800D9750[work[8]](work);
}

/* Starts an object's second stage: flags, colour, two bytes from the pair table chosen by the byte at 0xD (cleared here), and two timers. */
void func_800D8E68(u8 *obj)
{
    extern struct { u8 first; u8 second; } W_800D9724[];

    obj[8] = 1;
    obj[0xD] = 0;
    *(s32 *)(obj + 0x88) = 0x3D48002C;
    *(s32 *)(obj + 0x8C) = 0x2E808080;
    obj[0] |= 0x22;
    obj[0x96] = W_800D9724[*(s8 *)(obj + 0xD)].first;
    obj[0x97] = W_800D9724[*(s8 *)(obj + 0xD)].second;
    *(s16 *)(obj + 0x98) = 0x60;
    *(s16 *)(obj + 0x9A) = 0xB;
}

typedef struct { u8 first, second; } Frame_800D8EDC;

/* Step the animation: take the next pair of frame bytes and remove the object
   after the sixth. */
void func_800D8EDC(u8 *shot) {
    extern Frame_800D8EDC W_800D9724[];
    extern void Pl_shot_free();

    shot[0xD]++;
    shot[0x96] = W_800D9724[*(s8 *)(shot + 0xD)].first;
    shot[0x97] = W_800D9724[*(s8 *)(shot + 0xD)].second;
    if (*(s8 *)(shot + 0xD) >= 6) {
        Pl_shot_free(shot);
    }
}

typedef struct { s16 m[3][3]; s32 t[3]; } Matrix_800D8F50;
typedef struct { s32 x, y, z, w; } Vector_800D8F50;

/*
 * Draws the shot's blast: scales and turns its matrix, moves a point out along
 * it by the size for the level at D_800B56EC, and draws from there to 0x14.
 */
void func_800D8F50(u8 *shot) {
    s32 Weapon_attack_get();
    void func_8007AC28();
    void ApplyMatrix();
    void Hit_capsule_add();
    extern u8 Player_work[];
    extern Matrix_800D8F50 D_800B53F8;
    extern s32 W_800D9758[];
    extern s32 W_800D9778[];
    extern s32 W_800D9798[][2];
    extern s32 W_800D979C[][2];
    s32 level;
    s32 color;
    u8 *matrix;
    Matrix_800D8F50 turn;
    A3SVec point;
    A3SVec origin;
    Vector_800D8F50 vec;

    level = *(s8 *)(Player_work + 0x53C);
    color = Weapon_attack_get(Player_work, 9);
    turn = D_800B53F8;
    origin = D_800B5578;
    matrix = shot + 0x8C;
    *(s32 *)(shot + 0x8C) = 0x1000;
    *(s32 *)(shot + 0x90) = 0;
    *(s32 *)(shot + 0x94) = 0x1000;
    *(s32 *)(shot + 0x98) = 0;
    *(s32 *)(shot + 0x9C) = 0x1000;
    *(s32 *)(shot + 0xA0) = 0;
    *(s32 *)(shot + 0xA4) = 0;
    *(s32 *)(shot + 0xA8) = 0;
    vec.x = vec.y = vec.z = 0x1000;
    ScaleMatrix(matrix, &vec);
    func_8007AC28(&turn, matrix);
    point.x = 0;
    point.y = 0x1000;
    point.z = 0;
    ApplyMatrix(matrix, &point, &vec);
    point.x = (vec.x * 0x50) >> 4;
    point.y = (vec.y * 0x50) >> 4;
    point.z = (vec.z * 0x50) >> 4;
    vec.x = (origin.x << 16) + (point.x << 8) * W_800D9758[level];
    vec.y = (origin.y << 16) + (point.y << 8) * W_800D9758[level];
    vec.z = (origin.z << 16) + (point.z << 8) * W_800D9758[level];
    point.x = vec.x >> 16;
    point.y = vec.y >> 16;
    point.z = vec.z >> 16;
    vec.x = W_800D979C[level][0] + 0x1000;
    vec.z = W_800D979C[level][0] + 0x1000;
    vec.y = W_800D9798[level][0] + 0x1000;
    ScaleMatrix(matrix, &vec);
    Hit_capsule_add(&point, W_800D9778[level], shot + 0x14, W_800D9778[level], 0x200, 0x4000, shot[1],
                  shot + 0xBC, color | 0x28000000, 0, 0x80);
    *(s32 *)(shot + 0xBC) = 0;
    *(s32 *)(shot + 0xC0) = 0;
}

extern s8 D_800B56EC;
s32 Weapon_attack_get(void *, s32);
void Hit_capsule_add();

/* Draws an effect between two points a short way from the player, raised, in a random direction. */
void func_800D922C(u8 *shot)
{
    extern s32 W_800D97D8[];
    A3SVec direction, end, start;
    A3Vec origin;
    s32 width;
    s32 color;

    origin = *(A3Vec *)(Player_work + 0x1C);
    origin.y -= 0x500000;
    width = W_800D97D8[D_800B56EC];
    color = Weapon_attack_get(Player_work, 9);
    func_800D9608(&direction, 0x3C);
    end.x = (origin.x + (direction.x << 9)) >> 16;
    end.y = (origin.y + (direction.y << 9)) >> 16;
    end.z = (origin.z + (direction.z << 9)) >> 16;
    start.x = (origin.x + (direction.x << 8)) >> 16;
    start.y = (origin.y + (direction.y << 8)) >> 16;
    start.z = (origin.z + (direction.z << 8)) >> 16;
    Hit_capsule_add(&end, width, &start, width, 0x200, 0x4000, shot[1], shot + 0xC4, color | 0x28000000, 0, 0x80);
    *(s32 *)(shot + 0xC4) = 0;
    *(s32 *)(shot + 0xC8) = 0;
}

/* Draw the shot's trail from 0x14 to 0x2C through Hit_capsule_add, in the colour
   W_800D9704 gives for D_800B56EC, then clear the two words at 0xC4. */
void func_800D9398(u8 *shot) {
    extern s32 W_800D9704[];
    void Hit_capsule_add();
    s8 level = *(u8 *)&D_800B56EC;

    Hit_capsule_add(shot + 0x14, 8, shot + 0x2C, 0x5C, 0x200, 0x4000, shot[1], shot + 0xC4,
                  W_800D9704[level] | 0x08000000, 0, 0x80);
    *(s32 *)(shot + 0xC4) = 0;
    *(s32 *)(shot + 0xC8) = 0;
}

/* Spawns an effect of this object's type, linked to its byte at 0x1. */
void func_800D942C(u8 *shot) {
    u8 *Pl_shot_alloc();
    u8 *child = Pl_shot_alloc();

    if (child != 0) {
        child[0] = 1;
        child[2] = shot[2];
        child[3] = 1;
        child[0xC] = shot[1];
    }
}

extern A3SVec D_800B5558;
u8 *Pl_shot_alloc();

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
    child = Pl_shot_alloc();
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

/* Gives a velocity of the given speed in a random pitch along the yaw at Player_heading. */
void func_800D9608(s16 *velocity, s32 speed) {
    void ApplyMatrix();
    extern u16 Player_heading;
    Matrix_800D9608 matrix;
    Short4_800D9608 dir;
    Vector_800D9608 vec;

    dir.x = Camera_aim_pitch();
    dir.y = Player_heading;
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

