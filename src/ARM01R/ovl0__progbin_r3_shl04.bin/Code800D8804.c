#include "common.h"

/* Run the state handler picked by the byte at 8 of the work area. */
void func_800D8804(u8 *work) {
    extern void (*W_800D8C44[])();

    W_800D8C44[work[8]](work);
}

/* One state's setup: call Homing_slot_free with the byte at 0xD, clear the byte at 0xB,
   advance the state at 8, run func_800D89F8 and play sound 0x123 at the position. */
void func_800D8840(u8 *work) {
    extern void Homing_slot_free();
    extern void func_800D89F8();
    extern void Sound_call2();
    s32 unused[6];

    Homing_slot_free(*(s8 *)(work + 0xD));
    work[0xB] = 0;
    work[8]++;
    func_800D89F8(work);
    Sound_call2(0x123, work + 0x14);
}

void Sound_call();
void Pl_shot_free();
u8 *Obj_work_get();
s32 Shot_hit_check();
void func_800D89F8();
void func_800D8ADC();
void func_800D8AE4();
extern u8 D_80089AB6;

/*
 * Places the object ahead of the linked actor (one point extrapolated from a
 * second, per axis), then either steps the actor's counter at 0x51A and
 * launches again, or plays sound 0x124 and calls Pl_shot_free.
 */
void func_800D8894(u8 *obj) {
    u8 pad0[32];
    s16 rot[4];
    u8 *owner;
    s16 timer;

    owner = Obj_work_get(*(s8 *)(obj + 0xC));
    *(s16 *)(obj + 0x14) = *(s16 *)(owner + 0x3C8) + (*(s16 *)(owner + 0x3C8) - *(s16 *)(owner + 0x3C0)) * 4;
    *(s16 *)(obj + 0x16) = *(s16 *)(owner + 0x3CA) + (*(s16 *)(owner + 0x3CA) - *(s16 *)(owner + 0x3C2)) * 4;
    *(s16 *)(obj + 0x18) = *(s16 *)(owner + 0x3CC) + (*(s16 *)(owner + 0x3CC) - *(s16 *)(owner + 0x3C4)) * 4;
    if (Shot_hit_check(obj, 0x80) != 0) {
        func_800D8ADC(obj, 1);
        Sound_call(0x125, 0, 0);
    }
    if (*(s8 *)(owner + 0x170) == 4) {
        timer = *(s16 *)(owner + 0x51A);
        if (timer != 0) {
            if (timer != 0x7FFF) {
                *(s16 *)(owner + 0x51A) = timer - 1;
            }
            if (owner[0x100] <= D_80089AB6 && *(s8 *)(owner + 0x174) != 0) {
                goto launch;
            }
        }
        Sound_call(0x124, 0, 0);
    }
    Pl_shot_free(obj);
    return;
launch:
    rot[0] = 0;
    rot[1] = (obj[0xB] & 7) << 9;
    rot[2] = 0;
    func_800D8AE4(owner, rot);
    obj[0xB]--;
    func_800D89F8(obj);
}

extern u8 Player_work[];
s32 Weapon_attack_get(void *, s32);
void Hit_capsule_add();
u8 *Obj_work_get(s32);

/* Draws an effect from the points at 0x3C8 of the object named by the byte at 0xC, towards a point extrapolated past them, then clears 0xC4 and 0xC8. */
void func_800D89F8(u8 *shot)
{
    s32 color = Weapon_attack_get(Player_work, 4);
    u8 *target = Obj_work_get(*(s8 *)(shot + 0xC));
    s16 end[4];

    end[0] = *(s16 *)(target + 0x3C8) + (*(s16 *)(target + 0x3C8) - *(s16 *)(target + 0x3C0)) * 4;
    end[1] = *(s16 *)(target + 0x3CA) + (*(s16 *)(target + 0x3CA) - *(s16 *)(target + 0x3C2)) * 4;
    end[2] = *(s16 *)(target + 0x3CC) + (*(s16 *)(target + 0x3CC) - *(s16 *)(target + 0x3C4)) * 4;
    Hit_capsule_add(target + 0x3C8, 0x14, end, 8, 0x200, 0x4000, *(u8 *)(shot + 1), shot + 0xC4, color | 0x88000000, 0, 0x80);
    *(s32 *)(shot + 0xC4) = 0;
    *(s32 *)(shot + 0xC8) = 0;
}

/* Empty. This 2-instruction body is the single most duplicated function in
 * the game: 342 instances across the level files. */
void func_800D8ADC(void) {
}

typedef struct { s16 vx, vy, vz, pad; } Sv_800D8AE4;
typedef struct { s32 vx, vy, vz, pad; } Vec_800D8AE4;
typedef struct { s16 m[3][3]; s32 t[3]; } Mat_800D8AE4;

/* Place a part: take the offset at 0x20 of D_800DD600 through the matrix at 0x228,
   turn that matrix by `angles`, move it by the s16 position at 0x3C0 and store the
   result as the matrix at 0x248 (its position also as s16 at 0x3C8). */
void func_800D8AE4(u8 *work, void *angles) {
    extern u8 *D_800DD600;
    extern void ApplyMatrix();
    extern void RotMatrix();
    extern void MulMatrix();
    Vec_800D8AE4 moved;
    s32 unused[6];
    Sv_800D8AE4 offset;
    Mat_800D8AE4 rot;
    Mat_800D8AE4 matrix;

    offset.vx = *(s16 *)(D_800DD600 + 0x20);
    offset.vy = *(s16 *)(D_800DD600 + 0x22);
    offset.vz = *(s16 *)(D_800DD600 + 0x24);
    matrix = *(Mat_800D8AE4 *)(work + 0x228);
    ApplyMatrix(&matrix, &offset, &moved);
    RotMatrix(angles, &rot);
    MulMatrix(&matrix, &rot);
    matrix.t[0] = moved.vx + *(s16 *)(work + 0x3C0);
    matrix.t[1] = moved.vy + *(s16 *)(work + 0x3C2);
    matrix.t[2] = moved.vz + *(s16 *)(work + 0x3C4);
    *(s16 *)(work + 0x3C8) = matrix.t[0];
    *(s16 *)(work + 0x3CA) = matrix.t[1];
    *(s16 *)(work + 0x3CC) = matrix.t[2];
    *(Mat_800D8AE4 *)(work + 0x248) = matrix;
}

