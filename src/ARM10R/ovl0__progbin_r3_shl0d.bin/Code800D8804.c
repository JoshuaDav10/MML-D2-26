#include "common.h"
#include "rock_neo/obj_work.h"
#include "auto_draft.h"

/* Runs one frame of a weapon's player shot: calls the routine that the table
   holds for the shot's mode (byte 8). */
void Weapon_shot_run(u8 *shot) {
    extern void (*Weapon13_beam_mode_tbl[])();

    Weapon13_beam_mode_tbl[shot[8]](shot);
}

extern u8 Player_work[];
void Homing_slot_free();
s32 Weapon_attack_get(void *, s32);
void Weapon13_beam_aim();
void Obj_model_set();
void Weapon13_beam_hit_add();
void Sound_call2();

/* First frame of weapon 13's beam (the Shining Laser): takes its speed, width, attack and thickness
   from the weapon's distance level and attack value, aims it, clears its eight pairs of hit words,
   adds its first attack and plays sound 0x136. */
void Weapon13_beam_init(SHOT_WORK *shot)
{
    extern u8 W_800D9260[];
    extern u8 W_800D9258[];
    extern s32 W_800D9268[];
    extern s32 W_800D9288[];
    extern u8 Weapon13_beam_box[];
    u8 level;
    u8 i;

    Homing_slot_free((s8)shot->xD);
    shot->mode = 1;
    shot->act = 0;
    shot->step = 0;
    shot->xB = 0;
    shot->xC = 0;
    shot->xD = 0;
    shot->xE = 0;
    shot->xF = 0;
    shot->flags |= 6;
    shot->enable |= 0x20;
    level = Player_work[0x55E];
    M2C_FIELD(shot, u8 *, 0xBD) = 8;
    M2C_FIELD(shot, u8 *, 0xBE) = W_800D9260[level];
    M2C_FIELD(shot, u8 *, 0xBF) = W_800D9258[level];
    M2C_FIELD(shot, s32 *, 0xC0) = W_800D9268[level];
    M2C_FIELD(shot, s32 *, 0xC4) = Weapon_attack_get(Player_work, 0xD);
    M2C_FIELD(shot, s32 *, 0xC8) = W_800D9288[level];
    Weapon13_beam_aim(shot);
    M2C_FIELD(shot, s32 *, 0xB4) = 0x2808080;
    Obj_model_set(shot, 0);
    for (i = 0; i < 16; i++) {
        *(s32 *)((u8 *)shot + i * 4 + 0xCC) = 0;
    }
    shot->body_box = Weapon13_beam_box;
    Weapon13_beam_hit_add(shot);
    Sound_call2(0x136, &shot->x);
}

/* One frame of the beam: it grows by 8 up to 0x40 and is cut short at a map hit. Each frame costs
   one unit of ammo (0x7FFF is unlimited). When the fire key is let go, the arm is no longer busy or
   the ammo is gone it plays sound 0x137 and ends. The colour set on a touch is the one the beam
   already has. */
void Weapon13_beam_step(SHOT_WORK *shot) {
    extern u8 Weapon_fire_stop_check();
    extern s32 Weapon13_beam_map_trace();
    void Weapon13_beam_hit_add();
    extern void Sound_call2();
    extern void Pl_shot_free();
    extern s16 D_800B5712[];
    u8 *beam;

    beam = (u8 *)shot + 0xBC;
    M2C_FIELD(shot, u8 *, 0xBD) = (M2C_FIELD(shot, u8 *, 0xBD) < 0x40) ? M2C_FIELD(shot, u8 *, 0xBD) + 8 : 0x40;
    if (Weapon_fire_stop_check(shot) != 0) {
        goto remove;
    } else {
        s32 blocked = Weapon13_beam_map_trace(shot);

        if (blocked != 0) {
            beam[1] = blocked;
        }
        if (Weapon13_beam_touch_check(shot) != 0) {
            M2C_FIELD(shot, s32 *, 0xB4) = 0x2808080;
        }
        if (D_800B5712[0] == 0) {
        remove:
            Sound_call2(0x137, &shot->x);
            Pl_shot_free(shot);
            return;
        }
        if (D_800B5712[0] != 0x7FFF) {
            D_800B5712[0]--;
        }
        Weapon13_beam_aim(shot);
        Weapon13_beam_hit_add(shot);
    }
}

/*
 * Whether a held weapon must stop: 0 while the key of the weapon at 0x170 is down and an arm of the
 * player is still busy firing, else 1.
 */
s32 Weapon_fire_stop_check(void) {
    s32 Pl_arm_busy_check();
    extern u8 Player_work[];
    extern u16 D_800B52CC;
    extern u16 D_800B52EC;

    if ((D_800B52CC & D_800B52EC) && Pl_arm_busy_check(Player_work) != 0) {
        return 0;
    }
    return 1;
}

#include "stage_a3_vec.h"
extern u16 Player_heading;
extern A3SVec D_800B5578;
s32 Camera_aim_pitch();
void RotMatrixYXZ();
void ScaleMatrix();
void ApplyMatrix();

/* Aims the beam from the muzzle along the camera's pitch and the player's heading, with a roll that
   steps each frame. Sets the start point, the step of one length unit at 0x44, and the matrix scaled
   to the beam's length. */
void Weapon13_beam_aim(SHOT_WORK *shot)
{
    A3Vec scale;
    A3SVec rotation, muzzle;

    rotation.x = Camera_aim_pitch();
    rotation.y = Player_heading & 0xFFF;
    rotation.z = (*(u16 *)0x1F800002 & 0xF) << 8;
    RotMatrixYXZ(&rotation, (u8 *)shot + 0x8C);
    scale.x = scale.y = scale.z = 0x1000;
    ScaleMatrix((u8 *)shot + 0x8C, &scale);
    rotation.x = 0;
    rotation.y = 0;
    rotation.z = -0x1000;
    ApplyMatrix((u8 *)shot + 0x8C, &rotation, &scale);
    shot->speed_x = (u32)(scale.x * 15) >> 3;
    shot->speed_y = (u32)(scale.y * 15) >> 3;
    shot->speed_z = (u32)(scale.z * 15) >> 3;
    muzzle = D_800B5578;
    shot->x_fixed = (muzzle.x << 16) + (shot->speed_x << 8);
    shot->y_fixed = (muzzle.y << 16) + (shot->speed_y << 8);
    shot->z_fixed = (muzzle.z << 16) + (shot->speed_z << 8);
    M2C_FIELD(shot, u16 *, 0xAC) = shot->x = M2C_FIELD(shot, u16 *, 0x1E);
    M2C_FIELD(shot, u16 *, 0xAE) = shot->y = M2C_FIELD(shot, u16 *, 0x22);
    M2C_FIELD(shot, u16 *, 0xB0) = shot->z = M2C_FIELD(shot, u16 *, 0x26);
    *(A3Vec *)&shot->prev_x_fixed = *(A3Vec *)&shot->x_fixed;
    *(A3SVec *)&shot->prev_x = *(A3SVec *)&shot->x;
    shot->speed_x = (scale.x * M2C_FIELD(shot, s8 *, 0xBF)) >> 4;
    shot->speed_y = (scale.y * M2C_FIELD(shot, s8 *, 0xBF)) >> 4;
    shot->speed_z = (scale.z * M2C_FIELD(shot, s8 *, 0xBF)) >> 4;
    scale.x = scale.y = M2C_FIELD(shot, s32 *, 0xC8);
    scale.z = M2C_FIELD(shot, s8 *, 0xBE) * M2C_FIELD(shot, u8 *, 0xBD);
    ScaleMatrix((u8 *)shot + 0x8C, &scale);
}

typedef struct { s16 x, y, z, pad; } Sv_800D8D08;
typedef struct { s32 x, y, z, pad; } Vec_800D8D08;
typedef struct { u8 pad0; u8 length; u8 pad2[2]; s32 width; s32 color; } Trail_800D8D08;

/* Adds the beam's hit capsules, one for each full 8 units of its length and a shorter one for the
   rest, and clears hit words for each. It draws nothing. The hit words handed over step by 4 bytes
   but the ones cleared step by 8: a slip of the original, for each capsule needs a pair. */
void Weapon13_beam_hit_add(SHOT_WORK *shot) {
    void Hit_capsule_add();
    Vec_800D8D08 step;
    Sv_800D8D08 far_end;
    Sv_800D8D08 near_end;
    Trail_800D8D08 *beam = (Trail_800D8D08 *)((u8 *)shot + 0xBC);
    u8 i;
    s32 rest;
    s32 at;

    step.x = shot->speed_x << 8;
    step.y = shot->speed_y << 8;
    step.z = shot->speed_z << 8;
    for (i = 0; i < (beam->length >> 3); i++) {
        at = i * 8 | 6;
        far_end.x = (shot->x_fixed + step.x * (u8)at) >> 16;
        far_end.y = (shot->y_fixed + step.y * (u8)at) >> 16;
        far_end.z = (shot->z_fixed + step.z * (u8)at) >> 16;
        at = i * 8 | 1;
        near_end.x = (shot->x_fixed + step.x * (u8)at) >> 16;
        near_end.y = (shot->y_fixed + step.y * (u8)at) >> 16;
        near_end.z = (shot->z_fixed + step.z * (u8)at) >> 16;
        Hit_capsule_add(&far_end, beam->width, &near_end, beam->width, 0x200, 0x4000, shot->id,
                      (u8 *)shot + 0xCC + i * 4, beam->color | 0x08000000, 0, 0x80);
        *(s32 *)((u8 *)shot + i * 8 + 0xCC) = 0;
        *(s32 *)((u8 *)shot + i * 8 + 0xD0) = 0;
    }
    rest = beam->length & 7;
    if (rest != 0 && i < 8) {
        far_end.x = (shot->x_fixed + step.x * (u8)(i * 8 | rest)) >> 16;
        far_end.y = (shot->y_fixed + step.y * (u8)(i * 8 | rest)) >> 16;
        far_end.z = (shot->z_fixed + step.z * (u8)(i * 8 | rest)) >> 16;
        near_end.x = (shot->x_fixed + step.x * ((i * 8) & 0xF8)) >> 16;
        near_end.y = (shot->y_fixed + step.y * ((i * 8) & 0xF8)) >> 16;
        near_end.z = (shot->z_fixed + step.z * ((i * 8) & 0xF8)) >> 16;
        Hit_capsule_add(&far_end, beam->width, &near_end, beam->width, 0x200, 0x4000, shot->id,
                      (u8 *)shot + 0xCC + i * 4, beam->color | 0x08000000, 0, 0x80);
        *(s32 *)((u8 *)shot + i * 8 + 0xCC) = 0;
        *(s32 *)((u8 *)shot + i * 8 + 0xD0) = 0;
    }
}


#include "types.h"
typedef struct { s32 x, y, z, w; } Vector_800D9010;
typedef struct { s16 x, y, z, w; } Short4_800D9010;

/*
 * Walks the beam's length units from the start and tests each against the map. At the first solid one
 * returns its number (from 1) and, on one frame in four, leaves an effect of kind 0x8A there.
 * Returns 0 when the whole length is clear.
 */
s32 Weapon13_beam_map_trace(SHOT_WORK *shot) {
    s32 Map_move_check();
    u8 *Effect_alloc();
    extern u8 Weapon13_beam_box[];
    Vector_800D9010 step;
    Short4_800D9010 next;
    Short4_800D9010 point;
    u8 *beam = (u8 *)shot + 0xBC;
    EFFECT_WORK *spark;
    u8 i;

    step.x = shot->speed_x << 8;
    step.y = shot->speed_y << 8;
    step.z = shot->speed_z << 8;
    for (i = 0; i < beam[1]; i++) {
        next.x = (shot->x_fixed + step.x * (u8)(i + 1)) >> 16;
        next.y = (shot->y_fixed + step.y * (u8)(i + 1)) >> 16;
        next.z = (shot->z_fixed + step.z * (u8)(i + 1)) >> 16;
        point.x = (shot->x_fixed + step.x * i) >> 16;
        point.y = (shot->y_fixed + step.y * i) >> 16;
        point.z = (shot->z_fixed + step.z * i) >> 16;
        if (Map_move_check(&next, &point, Weapon13_beam_box, 0xFFFF) != 0) {
            if ((*(u16 *)0x1F800002 & 3) == 0) {
                spark = Effect_alloc();
                if (spark != 0) {
                    spark->flags = 1;
                    spark->kind = 0x8A;
                    spark->variant = 1;
                    spark->x = point.x;
                    spark->y = point.y;
                    spark->z = point.z;
                }
            }
            return i + 1;
        }
    }
    return 0;
}

/* 1 if the top byte of any 8-byte slot from 0xCC, one for each 8 units of length, is set: the beam
   touched something. The capsules get their words 4 bytes apart, so a touch of every second capsule
   is missed. */
s32 Weapon13_beam_touch_check(u8 *shot)
{
    u8 i;

    for (i = 0; i < shot[0xBD] / 8; i++) {
        if (*(s32 *)(shot + i * 8 + 0xCC) & 0xFF000000) {
            return 1;
        }
    }
    return 0;
}

