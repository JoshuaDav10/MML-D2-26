#include "common.h"
#include "rock_neo/player_work.h"
#include "rock_neo/obj_work.h"
#include "rock_neo/shot_kinds.h"
#include "auto_draft.h"

/* Runs one frame of a weapon's player shot: calls the routine that the table
   holds for the shot's mode (byte 8). */
void Weapon_shot_run(u8 *shot) {
    extern void (*Weapon4_shot_mode_tbl[])();

    Weapon4_shot_mode_tbl[shot[8]](shot);
}

/* First frame of weapon 4 (the Drill Arm): gives back the homing slot named at
   0xD, clears the turn counter at 0xB, goes to mode 1, adds the first attack
   capsule and starts sound 0x123. */
void Weapon4_shot_init(WEAPON4_WORK *shot) {
    extern void Homing_slot_free();
    extern void Weapon4_shot_hit_add();
    extern void Sound_call2();
    s32 unused[6];

    Homing_slot_free(shot->homing_slot);
    shot->turn_count = 0;
    shot->mode++;
    Weapon4_shot_hit_add(shot);
    Sound_call2(0x123, &shot->x);
}

void Sound_call();
void Pl_shot_free();
u8 *Obj_work_get();
s32 Shot_hit_check();
void Weapon4_shot_hit_add();
void Weapon4_shot_hit_none();
void Weapon4_drill_place();
extern u8 Weapon4_arm_end_frame;

/* One frame of weapon 4's shot, the drill, which stays on the arm. Its
   position is put ahead of the player's muzzle, at four times the step from
   0x3C0 to 0x3C8; a hit there (block damage 0x80) starts sound 0x125. While the
   weapon stays fitted and has ammo (one unit a frame, 0x7FFF never runs down),
   the arm's frame has not passed the weapon's cool-down frame and the arm is
   still out, it turns the arm part another eighth and adds the attack again.
   Else it starts sound 0x124 (not after a weapon change) and frees the shot. */
void Weapon4_shot_hold(WEAPON4_WORK *shot) {
    u8 pad0[32];
    s16 turn[4];
    PLAYER_WORK *owner;
    s16 ammo;

    owner = Obj_work_get(shot->owner_id);
    /* drill tip (player + 0x3C8) extended four times from the joint (player + 0x3C0) */
    shot->x = owner->part_pos[4].x + (owner->part_pos[4].x - owner->part_pos[3].x) * 4;
    shot->y = owner->part_pos[4].y + (owner->part_pos[4].y - owner->part_pos[3].y) * 4;
    shot->z = owner->part_pos[4].z + (owner->part_pos[4].z - owner->part_pos[3].z) * 4;
    if (Shot_hit_check(shot, 0x80) != 0) {
        Weapon4_shot_hit_none(shot, 1);
        Sound_call(0x125, 0, 0);
    }
    if (owner->weapon_right_no == 4) {
        /* player + 0x51A: energy left in weapon 4 */
        ammo = owner->weapon_data[4].ammo;
        if (ammo != 0) {
            if (ammo != 0x7FFF) {
                owner->weapon_data[4].ammo = ammo - 1;
            }
            if (owner->anim2_start <= Weapon4_arm_end_frame && (s8)owner->arm_flags != 0) {
                goto launch;
            }
        }
        Sound_call(0x124, 0, 0);
    }
    Pl_shot_free(shot);
    return;
launch:
    turn[0] = 0;
    turn[1] = ((u8)shot->turn_count & 7) << 9;
    turn[2] = 0;
    Weapon4_drill_place(owner, turn);
    shot->turn_count--;
    Weapon4_shot_hit_add(shot);
}

extern u8 Player_work[];
s32 Weapon_attack_get(void *, s32);
void Hit_capsule_add();
u8 *Obj_work_get(s32);

/* Adds this frame's attack of weapon 4's shot: a capsule from the owner's muzzle
   (0x3C8), radius 0x14, to a point four steps further along the line from 0x3C0,
   radius 8. It then clears the shot's hit words (0xC4) for this frame's test. */
void Weapon4_shot_hit_add(WEAPON4_WORK *shot)
{
    s32 attack = Weapon_attack_get(Player_work, 4);
    u8 *owner = Obj_work_get(shot->owner_id);
    s16 end[4];

    /* from the drill tip (player + 0x3C8) four times as far from the joint (player + 0x3C0) */
    end[0] = ((PLAYER_WORK *)owner)->part_pos[4].x + (((PLAYER_WORK *)owner)->part_pos[4].x - ((PLAYER_WORK *)owner)->part_pos[3].x) * 4;
    end[1] = ((PLAYER_WORK *)owner)->part_pos[4].y + (((PLAYER_WORK *)owner)->part_pos[4].y - ((PLAYER_WORK *)owner)->part_pos[3].y) * 4;
    end[2] = ((PLAYER_WORK *)owner)->part_pos[4].z + (((PLAYER_WORK *)owner)->part_pos[4].z - ((PLAYER_WORK *)owner)->part_pos[3].z) * 4;
    Hit_capsule_add(owner + 0x3C8, 0x14, end, 8, 0x200, 0x4000, shot->id, &shot->hit_word, attack | 0x88000000, 0, 0x80);
    shot->hit_word = 0;
    shot->hit_word_second = 0;
}

/* Does nothing. */
void Weapon4_shot_hit_none(void) {
}

typedef struct { s16 vx, vy, vz, pad; } Sv_800D8AE4;
typedef struct { s32 vx, vy, vz, pad; } Vec_800D8AE4;
typedef struct { s16 m[3][3]; s32 t[3]; } Mat_800D8AE4;

/* Places the drill, the turning part of the arm: turns the matrix at 0x228 of
   the record by `angles`, puts it at the point the offset at 0x20 of Pl_joint_offsets
   reaches from 0x3C0, and stores it at 0x248; the position is also kept at
   0x3C8, which the shot uses as its muzzle. */
void Weapon4_drill_place(u8 *owner, void *angles) {
    extern u8 *Pl_joint_offsets;
    extern void ApplyMatrix();
    extern void RotMatrix();
    extern void MulMatrix();
    Vec_800D8AE4 reach;
    s32 unused[6];
    Sv_800D8AE4 tip;
    Mat_800D8AE4 turn;
    Mat_800D8AE4 matrix;

    tip.vx = ((PLAYER_SPOT *)Pl_joint_offsets)[4].x;
    tip.vy = ((PLAYER_SPOT *)Pl_joint_offsets)[4].y;
    tip.vz = ((PLAYER_SPOT *)Pl_joint_offsets)[4].z;
    /* player + 0x228: matrix of the drill arm; 0x3C0: its joint; 0x3C8: the drill tip */
    matrix = *(Mat_800D8AE4 *)&((PLAYER_WORK *)owner)->part_matrix[3];
    ApplyMatrix(&matrix, &tip, &reach);
    RotMatrix(angles, &turn);
    MulMatrix(&matrix, &turn);
    matrix.t[0] = reach.vx + ((PLAYER_WORK *)owner)->part_pos[3].x;
    matrix.t[1] = reach.vy + ((PLAYER_WORK *)owner)->part_pos[3].y;
    matrix.t[2] = reach.vz + ((PLAYER_WORK *)owner)->part_pos[3].z;
    ((PLAYER_WORK *)owner)->part_pos[4].x = matrix.t[0];
    ((PLAYER_WORK *)owner)->part_pos[4].y = matrix.t[1];
    ((PLAYER_WORK *)owner)->part_pos[4].z = matrix.t[2];
    *(Mat_800D8AE4 *)&((PLAYER_WORK *)owner)->part_matrix[4] = matrix;
}

