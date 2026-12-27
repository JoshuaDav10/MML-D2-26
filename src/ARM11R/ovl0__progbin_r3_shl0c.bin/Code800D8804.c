#include "common.h"

/* Run the state handler picked by the byte at 8 of the work area. */
void func_800D8804(u8 *work) {
    extern void (*W_800D90EC[])();

    W_800D90EC[work[8]](work);
}


typedef struct { s16 vx, vy, vz, pad; } Sv_800D8840;
typedef struct { s32 vx, vy, vz, pad; } Vec_800D8840;
typedef struct { s32 x, y, z, w; } Fix_800D8840;

/* Set up a shot: aim it by Camera_aim_pitch and Player_heading, take its size from the
   table W_800D908C, start it just ahead of D_800B5578 and play its sound. */
void func_800D8840(u8 *shot) {
    extern void Homing_slot_free();
    extern s16 Camera_aim_pitch();
    extern void RotMatrixYXZ();
    extern void ScaleMatrix();
    extern void ApplyMatrix();
    extern void Obj_model_set();
    extern void func_800D8D74();
    extern void Sound_call2();
    extern u8 D_800B5708;
    extern u16 Player_heading;
    extern Sv_800D8840 D_800B5578;
    extern u8 W_800D9080[];
    extern s32 W_800D908C[];
    Sv_800D8840 dir;
    Sv_800D8840 start;
    Vec_800D8840 aimed;
    u8 *matrix;

    *(u8 **)(shot + 0x78) = W_800D9080;
    *(s32 *)(shot + 0xBC) = 0;
    *(s32 *)(shot + 0xC0) = 0;
    *(s32 *)(shot + 0xC4) = 0;
    *(s32 *)(shot + 0xC8) = 0;
    shot[0] |= 6;
    shot[6] |= 0x20;
    Homing_slot_free(*(s8 *)(shot + 0xD));
    shot[0xF] = D_800B5708;
    dir.vx = Camera_aim_pitch();
    matrix = shot + 0x8C;
    dir.vy = Player_heading & 0xFFF;
    dir.vz = 0;
    RotMatrixYXZ(&dir, matrix);
    aimed.vx = aimed.vy = aimed.vz = W_800D908C[*(s8 *)(shot + 0xF)];
    ScaleMatrix(matrix, &aimed);
    dir.vx = 0;
    dir.vy = 0;
    dir.vz = -0x1000;
    ApplyMatrix(matrix, &dir, &aimed);
    *(s16 *)(shot + 0x44) = (u32)(aimed.vx * 5) >> 1;
    *(s16 *)(shot + 0x46) = (u32)(aimed.vy * 5) >> 1;
    *(s16 *)(shot + 0x48) = (u32)(aimed.vz * 5) >> 1;
    start = D_800B5578;
    *(s32 *)(shot + 0x1C) = (start.vx << 16) + (*(s16 *)(shot + 0x44) << 10);
    *(s32 *)(shot + 0x20) = (start.vy << 16) + (*(s16 *)(shot + 0x46) << 10);
    *(s32 *)(shot + 0x24) = (start.vz << 16) + (*(s16 *)(shot + 0x48) << 10);
    *(s16 *)(shot + 0xAC) = *(s16 *)(shot + 0x14) = *(s16 *)(shot + 0x1E);
    *(s16 *)(shot + 0xAE) = *(s16 *)(shot + 0x16) = *(s16 *)(shot + 0x22);
    *(s16 *)(shot + 0xB0) = *(s16 *)(shot + 0x18) = *(s16 *)(shot + 0x26);
    *(Fix_800D8840 *)(shot + 0x34) = *(Fix_800D8840 *)(shot + 0x1C);
    *(Sv_800D8840 *)(shot + 0x2C) = *(Sv_800D8840 *)(shot + 0x14);
    *(s32 *)(shot + 0xB4) = 0x2808080;
    Obj_model_set(shot, 0);
    func_800D8D74(shot);
    Sound_call2(0x134, shot + 0x14);
    shot[8]++;
}

#include "types.h"
typedef struct { s32 x, y, z, w; } Fixed4_800D8A88;
typedef struct { s16 x, y, z, w; } Short4_800D8A88;
typedef struct { s32 x, y, z, w; } Vector_800D8A88;

/*
 * Restarts the flame stream while the timer at D_800B570A lasts: a random
 * pitch along the yaw at Player_heading, a velocity from it and a start position
 * from D_800B5578; otherwise sounds 0x135 and ends.
 */
void func_800D8A88(u8 *shot) {
    u8 func_800D8D28();
    u8 func_800D8E8C();
    void Sound_call2();
    void Pl_shot_free();
    s32 Camera_aim_pitch();
    void RotMatrixYXZ();
    void ScaleMatrix();
    void ApplyMatrix();
    void func_800D8D74();
    extern u8 D_800B55FC[];
    extern s16 D_800B570A[];
    extern u16 Player_heading;
    extern Short4_800D8A88 D_800B5578;
    extern s32 W_800D908C[];
    Short4_800D8A88 angle;
    Short4_800D8A88 origin;
    Vector_800D8A88 vec;
    u8 *draw;
    u8 *matrix;
    s16 timer;

    draw = shot + 0x88;
    if (func_800D8D28(shot) == 0) {
        *(u32 *)(shot + 0xB4) = 0x2808080;
        if (*(u32 *)(shot + 0xC4) & 0x0C000000) {
            *(u32 *)(shot + 0xB4) = 0x2E0E0E0;
            D_800B55FC[0] |= 3;
        } else if (func_800D8E8C(shot) != 0) {
            D_800B55FC[0] |= 1;
        }
        timer = D_800B570A[0];
        if (timer != 0) {
            goto running;
        }
    }
    Sound_call2(0x135, shot + 0x14);
    Pl_shot_free(shot);
    return;
running:
    if (timer != 0x7FFF) {
        D_800B570A[0] = timer - 1;
    }
    matrix = shot + 0x8C;
    angle.x = Camera_aim_pitch();
    angle.y = Player_heading & 0xFFF;
    angle.z = 0;
    RotMatrixYXZ(&angle, matrix);
    vec.x = vec.y = vec.z = W_800D908C[*(s8 *)(shot + 0xF)];
    ScaleMatrix(matrix, &vec);
    angle.x = 0;
    angle.y = 0;
    angle.z = -0x1000;
    ApplyMatrix(matrix, &angle, &vec);
    *(u16 *)(shot + 0x44) = (u32)(vec.x * 5) >> 1;
    *(u16 *)(shot + 0x46) = (u32)(vec.y * 5) >> 1;
    *(u16 *)(shot + 0x48) = (u32)(vec.z * 5) >> 1;
    origin = D_800B5578;
    *(s32 *)(shot + 0x1C) = (origin.x << 16) + (*(s16 *)(shot + 0x44) << 10);
    *(s32 *)(shot + 0x20) = (origin.y << 16) + (*(s16 *)(shot + 0x46) << 10);
    *(s32 *)(shot + 0x24) = (origin.z << 16) + (*(s16 *)(shot + 0x48) << 10);
    *(u16 *)(draw + 0x24) = *(u16 *)(shot + 0x14) = *(u16 *)(shot + 0x1E);
    *(u16 *)(draw + 0x26) = *(u16 *)(shot + 0x16) = *(u16 *)(shot + 0x22);
    *(u16 *)(draw + 0x28) = *(u16 *)(shot + 0x18) = *(u16 *)(shot + 0x26);
    *(Fixed4_800D8A88 *)(shot + 0x34) = *(Fixed4_800D8A88 *)(shot + 0x1C);
    *(Short4_800D8A88 *)(shot + 0x2C) = *(Short4_800D8A88 *)(shot + 0x14);
    func_800D8D74(shot);
}

/*
 * Returns 0 when a bit of D_800B52CC and D_800B52EC is shared and
 * func_8004324C accepts the player, else 1.
 */
s32 func_800D8D28(void) {
    s32 func_8004324C();
    extern u8 Player_work[];
    extern u16 D_800B52CC;
    extern u16 D_800B52EC;

    if ((D_800B52CC & D_800B52EC) && func_8004324C(Player_work) != 0) {
        return 0;
    }
    return 1;
}

void Hit_sphere_add();

/* Draws the shot twice a little ahead of its position, at a width taken from a table by the byte at 0xF, then clears the four words at 0xBC. */
void func_800D8D74(u8 *shot)
{
    extern s32 W_800D90AC[];
    s16 point[4];

    point[0] = (*(s32 *)(shot + 0x1C) + (*(s16 *)(shot + 0x44) << 10)) >> 16;
    point[1] = (*(s32 *)(shot + 0x20) + (*(s16 *)(shot + 0x46) << 10)) >> 16;
    point[2] = (*(s32 *)(shot + 0x24) + (*(s16 *)(shot + 0x48) << 10)) >> 16;
    Hit_sphere_add(point, W_800D90AC[*(s8 *)(shot + 0xF)], 0, 0, shot[1], shot + 0xC4, 0x2000001, 0, 0x80);
    Hit_sphere_add(point, W_800D90AC[*(s8 *)(shot + 0xF)], 0, 0x4000, shot[1], shot + 0xBC, 0x28000001, 0, 0x80);
    *(s32 *)(shot + 0xBC) = 0;
    *(s32 *)(shot + 0xC0) = 0;
    *(s32 *)(shot + 0xC4) = 0;
    *(s32 *)(shot + 0xC8) = 0;
}

typedef struct { s16 vx, vy, vz, pad; } Sv_800D8E8C;
typedef struct { s32 vx, vy, vz, pad; } Vec_800D8E8C;
typedef struct { s8 active; u8 pad1[0x13]; Sv_800D8E8C pos; u8 pad1C[0xF0]; } Object_800D8E8C;

/* Look for one of the 32 objects at Shot_pool within reach of Player_pos and
   inside the arc around the heading at D_800B5204; 1 if there is one. */
s32 func_800D8E8C(u8 *shot) {
    extern Object_800D8E8C Shot_pool[];
    extern Sv_800D8E8C Player_pos;
    extern Sv_800D8E8C D_800B5204;
    extern s32 W_800D90CC[];
    extern s32 ratan2();
    Sv_800D8E8C center;
    Sv_800D8E8C facing;
    Sv_800D8E8C pos;
    Vec_800D8E8C delta;
    Object_800D8E8C *object;
    s32 width;
    u32 i;
    u32 angle;
    u32 high;
    u32 low;

    center = Player_pos;
    facing = D_800B5204;
    width = W_800D90CC[*(s8 *)(shot + 0xF)];
    for (i = 0; i < 0x20; i++) {
        object = &Shot_pool[i];
        if (object->active == 0) {
            continue;
        }
        pos = object->pos;
        delta.vx = center.vx - pos.vx;
        if ((u32)(delta.vx + 2000) > 4000) {
            continue;
        }
        delta.vy = center.vy - pos.vy;
        if ((u32)(delta.vy + 2000) > 4000) {
            continue;
        }
        delta.vz = center.vz - pos.vz;
        if ((u32)(delta.vz + 2000) > 4000) {
            continue;
        }
        if ((u32)(delta.vx * delta.vx + delta.vy * delta.vy + delta.vz * delta.vz) > 999999) {
            continue;
        }
        angle = ratan2(delta.vx, delta.vz) & 0xFFF;
        high = (facing.vy + width) & 0xFFF;
        if (high < facing.vy || facing.vy < (low = (facing.vy - width) & 0xFFF)) {
            if (angle < high || ((facing.vy - width) & 0xFFF) < angle) {
                return 1;
            }
        } else {
            if (angle < high && low < angle) {
                return 1;
            }
        }
    }
    return 0;
}

