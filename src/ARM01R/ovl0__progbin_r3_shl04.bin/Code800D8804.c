#include "common.h"

/* Runs one frame of a weapon's player shot: calls the routine that the table
   holds for the shot's mode (byte 8). */
void Weapon_shot_run(u8 *shot) {
    extern void (*Weapon4_shot_mode_tbl[])();

    Weapon4_shot_mode_tbl[shot[8]](shot);
}

/* First frame of weapon 4 (the Drill Arm): gives back the homing slot named at
   0xD, clears the turn counter at 0xB, goes to mode 1, adds the first attack
   capsule and starts sound 0x123. */
void Weapon4_shot_init(u8 *shot) {
    extern void Homing_slot_free();
    extern void Weapon4_shot_hit_add();
    extern void Sound_call2();
    s32 unused[6];

    Homing_slot_free(*(s8 *)(shot + 0xD));
    shot[0xB] = 0;
    shot[8]++;
    Weapon4_shot_hit_add(shot);
    Sound_call2(0x123, shot + 0x14);
}

void Sound_call();
void Pl_shot_free();
u8 *Obj_work_get();
s32 Shot_hit_check();
void Weapon4_shot_hit_add();
void func_800D8ADC();
void Weapon4_drill_place();
extern u8 D_80089AB6;

/* One frame of weapon 4's shot, the drill, which stays on the arm. Its
   position is put ahead of the player's muzzle, at four times the step from
   0x3C0 to 0x3C8; a hit there (block damage 0x80) starts sound 0x125. While the
   weapon stays fitted and has ammo (one unit a frame, 0x7FFF never runs down),
   the arm's frame has not passed the weapon's cool-down frame and the arm is
   still out, it turns the arm part another eighth and adds the attack again.
   Else it starts sound 0x124 (not after a weapon change) and frees the shot. */
void Weapon4_shot_hold(u8 *shot) {
    u8 pad0[32];
    s16 turn[4];
    u8 *owner;
    s16 ammo;

    owner = Obj_work_get(*(s8 *)(shot + 0xC));
    *(s16 *)(shot + 0x14) = *(s16 *)(owner + 0x3C8) + (*(s16 *)(owner + 0x3C8) - *(s16 *)(owner + 0x3C0)) * 4;
    *(s16 *)(shot + 0x16) = *(s16 *)(owner + 0x3CA) + (*(s16 *)(owner + 0x3CA) - *(s16 *)(owner + 0x3C2)) * 4;
    *(s16 *)(shot + 0x18) = *(s16 *)(owner + 0x3CC) + (*(s16 *)(owner + 0x3CC) - *(s16 *)(owner + 0x3C4)) * 4;
    if (Shot_hit_check(shot, 0x80) != 0) {
        func_800D8ADC(shot, 1);
        Sound_call(0x125, 0, 0);
    }
    if (*(s8 *)(owner + 0x170) == 4) {
        ammo = *(s16 *)(owner + 0x51A);
        if (ammo != 0) {
            if (ammo != 0x7FFF) {
                *(s16 *)(owner + 0x51A) = ammo - 1;
            }
            if (owner[0x100] <= D_80089AB6 && *(s8 *)(owner + 0x174) != 0) {
                goto launch;
            }
        }
        Sound_call(0x124, 0, 0);
    }
    Pl_shot_free(shot);
    return;
launch:
    turn[0] = 0;
    turn[1] = (shot[0xB] & 7) << 9;
    turn[2] = 0;
    Weapon4_drill_place(owner, turn);
    shot[0xB]--;
    Weapon4_shot_hit_add(shot);
}

extern u8 Player_work[];
s32 Weapon_attack_get(void *, s32);
void Hit_capsule_add();
u8 *Obj_work_get(s32);

/* Adds this frame's attack of weapon 4's shot: a capsule from the owner's muzzle
   (0x3C8), radius 0x14, to a point four steps further along the line from 0x3C0,
   radius 8. It then clears the shot's hit words (0xC4) for this frame's test. */
void Weapon4_shot_hit_add(u8 *shot)
{
    s32 attack = Weapon_attack_get(Player_work, 4);
    u8 *owner = Obj_work_get(*(s8 *)(shot + 0xC));
    s16 end[4];

    end[0] = *(s16 *)(owner + 0x3C8) + (*(s16 *)(owner + 0x3C8) - *(s16 *)(owner + 0x3C0)) * 4;
    end[1] = *(s16 *)(owner + 0x3CA) + (*(s16 *)(owner + 0x3CA) - *(s16 *)(owner + 0x3C2)) * 4;
    end[2] = *(s16 *)(owner + 0x3CC) + (*(s16 *)(owner + 0x3CC) - *(s16 *)(owner + 0x3C4)) * 4;
    Hit_capsule_add(owner + 0x3C8, 0x14, end, 8, 0x200, 0x4000, *(u8 *)(shot + 1), shot + 0xC4, attack | 0x88000000, 0, 0x80);
    *(s32 *)(shot + 0xC4) = 0;
    *(s32 *)(shot + 0xC8) = 0;
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_800D8ADC(void) {
}

typedef struct { s16 vx, vy, vz, pad; } Sv_800D8AE4;
typedef struct { s32 vx, vy, vz, pad; } Vec_800D8AE4;
typedef struct { s16 m[3][3]; s32 t[3]; } Mat_800D8AE4;

/* Places the drill, the turning part of the arm: turns the matrix at 0x228 of
   the record by `angles`, puts it at the point the offset at 0x20 of D_800DD600
   reaches from 0x3C0, and stores it at 0x248; the position is also kept at
   0x3C8, which the shot uses as its muzzle. */
void Weapon4_drill_place(u8 *owner, void *angles) {
    extern u8 *D_800DD600;
    extern void ApplyMatrix();
    extern void RotMatrix();
    extern void MulMatrix();
    Vec_800D8AE4 reach;
    s32 unused[6];
    Sv_800D8AE4 tip;
    Mat_800D8AE4 turn;
    Mat_800D8AE4 matrix;

    tip.vx = *(s16 *)(D_800DD600 + 0x20);
    tip.vy = *(s16 *)(D_800DD600 + 0x22);
    tip.vz = *(s16 *)(D_800DD600 + 0x24);
    matrix = *(Mat_800D8AE4 *)(owner + 0x228);
    ApplyMatrix(&matrix, &tip, &reach);
    RotMatrix(angles, &turn);
    MulMatrix(&matrix, &turn);
    matrix.t[0] = reach.vx + *(s16 *)(owner + 0x3C0);
    matrix.t[1] = reach.vy + *(s16 *)(owner + 0x3C2);
    matrix.t[2] = reach.vz + *(s16 *)(owner + 0x3C4);
    *(s16 *)(owner + 0x3C8) = matrix.t[0];
    *(s16 *)(owner + 0x3CA) = matrix.t[1];
    *(s16 *)(owner + 0x3CC) = matrix.t[2];
    *(Mat_800D8AE4 *)(owner + 0x248) = matrix;
}

