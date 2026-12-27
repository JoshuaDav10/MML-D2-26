#include "common.h"
#include "rock_neo/obj_work.h"
#include "auto_draft.h"

/* A weapon program's entry, called each frame for its shot: runs the routine for
   the shot's mode (byte 8), then hands the shot to Obj_mover_add, which queues it
   to be tested against the solid objects of the frame. A touch comes back in the
   shot's word at 0x7C. */
void Weapon_shot_run_queued(void *record) {
    extern s32 Weapon8_shot_mode_tbl[];
    void Obj_mover_add();
    u8 *shot = record;

    ((void (*)())Weapon8_shot_mode_tbl[shot[8]])(shot);
    Obj_mover_add(shot);
}

typedef struct { s16 vx, vy, vz, pad; } Sv_800D8854;
typedef struct { s32 vx, vy, vz, pad; } Vec_800D8854;
typedef struct { s32 x, y, z, w; } Fix_800D8854;

/* First frame of a weapon 8 shot (the Active Buster): aims it by the camera's pitch and its yaw at
   0x64, each with a small random spread, starts the five-point trail at its position, takes its
   life in frames from the weapon's range, adds its first attack and plays sound 0x12D. A homing
   shot (0x80 or more in byte 3) with no aim point yet gives up its homing slot and flies
   straight. */
void Weapon8_shot_init(SHOT_WORK *shot) {
    extern s32 Camera_aim_pitch();
    extern s32 rand();
    extern void RotMatrixYXZ();
    extern void ApplyMatrix();
    extern void ScaleMatrix();
    extern void Obj_model_set();
    extern void Homing_slot_free();
    extern s32 Weapon_range_get();
    extern void Sound_call2();
    extern u8 Weapon8_shot_box[];
    extern u8 Player_work[];
    Sv_800D8854 dir;
    Vec_800D8854 vec;
    u8 *matrix;
    s32 pitch;

    shot->body_box = Weapon8_shot_box;
    M2C_FIELD(shot, s32 *, 0xC4) = 0;
    M2C_FIELD(shot, s32 *, 0xC8) = 0;
    shot->flags |= 6;
    shot->enable |= 0x20;
    pitch = Camera_aim_pitch();
    dir.vx = pitch + ((rand() & 7) - 4) * 2;
    matrix = (u8 *)shot + 0x8C;
    dir.vy = (M2C_FIELD(shot, u16 *, 0x64) & 0xFFF) + ((rand() & 7) - 4) * 2;
    dir.vz = 0;
    RotMatrixYXZ(&dir, matrix);
    dir.vx = 0;
    dir.vy = 0;
    dir.vz = -0x1000;
    ApplyMatrix(matrix, &dir, &vec);
    shot->speed_x = vec.vx;
    shot->speed_y = vec.vy;
    shot->speed_z = vec.vz;
    vec.vy = 0x200;
    vec.vz = 0x200;
    vec.vx = 0x200;
    ScaleMatrix(matrix, &vec);
    shot->accel_x = 0;
    shot->accel_y = 0;
    shot->accel_z = 0;
    M2C_FIELD(shot, s16 *, 0x7C) = 0;
    M2C_FIELD(shot, s16 *, 0xAC) = shot->x = M2C_FIELD(shot, s16 *, 0x1E);
    M2C_FIELD(shot, s16 *, 0xAE) = shot->y = M2C_FIELD(shot, s16 *, 0x22);
    M2C_FIELD(shot, s16 *, 0xB0) = shot->z = M2C_FIELD(shot, s16 *, 0x26);
    *(Fix_800D8854 *)&shot->prev_x_fixed = *(Fix_800D8854 *)&shot->x_fixed;
    *(Sv_800D8854 *)&shot->prev_x = *(Sv_800D8854 *)&shot->x;
    M2C_FIELD(shot, Sv_800D8854 *, 0xD4) = *(Sv_800D8854 *)&shot->x;
    M2C_FIELD(shot, Sv_800D8854 *, 0xDC) = M2C_FIELD(shot, Sv_800D8854 *, 0xD4);
    M2C_FIELD(shot, Sv_800D8854 *, 0xE4) = M2C_FIELD(shot, Sv_800D8854 *, 0xDC);
    M2C_FIELD(shot, Sv_800D8854 *, 0xEC) = M2C_FIELD(shot, Sv_800D8854 *, 0xE4);
    M2C_FIELD(shot, s32 *, 0xB4) = 0x808080;
    Obj_model_set(shot, 0);
    if (shot->variant >= 0x80 && (M2C_FIELD(shot, s32 *, 0xBC) | M2C_FIELD(shot, s32 *, 0xC0)) == 0) {
        Homing_slot_free((s8)shot->xD);
        shot->variant = 0;
    }
    shot->xB = Weapon_range_get(Player_work, 8);
    shot->mode++;
    Weapon8_shot_hit_add(shot);
    Sound_call2(0x12D, &shot->x);
}

#include "types.h"
typedef struct { s32 x, y, z, w; } Fixed4_800D8AE0;
typedef struct { s16 x, y, z, w; } Short4_800D8AE0;

#define TOO_FAR_800D8AE0(v) ((u32)((v) + 0x687E) > 0xD0FC)

/*
 * One frame of the shot's flight. On a hit (block damage 0x20) it frees the shot and makes a blast,
 * but still runs the rest of the frame, so a shot that hits on its last frame is freed twice; the
 * second free changes nothing. The other flying shots stop there: a slip of the original. A homing
 * shot turns toward its aim point by up to 15 degrees. Speed comes from the weapon's distance
 * level; the shot is freed when its life at 0xB runs out. The four earlier positions at 0xD4 are
 * its trail.
 */
void Weapon8_shot_fly(SHOT_WORK *shot) {
    s32 Shot_hit_check();
    void Pl_shot_free();
    void Homing_slot_free();
    void Weapon8_blast_spawn();
    void Weapon8_trail_draw();
    void VectorNormalS();
    void Vec_turn_toward();
    extern s8 D_800B56E6;
    extern u16 Weapon8_speed_tbl[];
    Fixed4_800D8AE0 diff;
    Short4_800D8AE0 toward;
    Short4_800D8AE0 turned;
    u8 *model_part;
    u8 left;
    s32 speed;

    if (Shot_hit_check(shot, 0x20) || M2C_FIELD(shot, s16 *, 0x7C) != 0) {
        Pl_shot_free(shot);
        if (shot->variant >= 0x80) {
            Homing_slot_free((s8)shot->xD);
        }
        Weapon8_blast_spawn(shot);
    }
    *(Fixed4_800D8AE0 *)&shot->prev_x_fixed = *(Fixed4_800D8AE0 *)&shot->x_fixed;
    *(Short4_800D8AE0 *)&shot->prev_x = *(Short4_800D8AE0 *)&shot->x;
    M2C_FIELD(shot, Short4_800D8AE0 *, 0xEC) = M2C_FIELD(shot, Short4_800D8AE0 *, 0xE4);
    M2C_FIELD(shot, Short4_800D8AE0 *, 0xE4) = M2C_FIELD(shot, Short4_800D8AE0 *, 0xDC);
    M2C_FIELD(shot, Short4_800D8AE0 *, 0xDC) = M2C_FIELD(shot, Short4_800D8AE0 *, 0xD4);
    M2C_FIELD(shot, Short4_800D8AE0 *, 0xD4) = *(Short4_800D8AE0 *)&shot->x;
    left = shot->xB;
    shot->xB = left + 0xFF;
    model_part = (u8 *)shot + 0x88;
    if (left != 0) {
        if (shot->variant >= 0x80) {
            if ((M2C_FIELD(shot, s32 *, 0xBC) | M2C_FIELD(shot, s32 *, 0xC0)) != 0) {
                diff.x = M2C_FIELD(shot, s16 *, 0xBC) - shot->x;
                diff.y = M2C_FIELD(shot, s16 *, 0xBE) - shot->y;
                diff.z = M2C_FIELD(shot, s16 *, 0xC0) - shot->z;
                if (TOO_FAR_800D8AE0(diff.x) || TOO_FAR_800D8AE0(diff.y) || TOO_FAR_800D8AE0(diff.z)) {
                    diff.x >>= 2;
                    diff.y >>= 2;
                    diff.z >>= 2;
                }
                VectorNormalS(&diff, &toward);
                Vec_turn_toward(&turned, &toward, &shot->speed_x, 0x424, 0xF746EA4);
                *(Short4_800D8AE0 *)&shot->speed_x = turned;
            } else {
                Homing_slot_free((s8)shot->xD);
                shot->variant = 0;
            }
        }
        speed = Weapon8_speed_tbl[D_800B56E6];
        shot->x_fixed += (shot->speed_x * speed) << 4;
        shot->y_fixed += (shot->speed_y * speed) << 4;
        shot->z_fixed += (shot->speed_z * speed) << 4;
        *(u16 *)(model_part + 0x24) = shot->x = M2C_FIELD(shot, u16 *, 0x1E);
        *(u16 *)(model_part + 0x26) = shot->y = M2C_FIELD(shot, u16 *, 0x22);
        *(u16 *)(model_part + 0x28) = shot->z = M2C_FIELD(shot, u16 *, 0x26);
    } else {
        Pl_shot_free(shot);
        if (shot->variant >= 0x80) {
            Homing_slot_free((s8)shot->xD);
        }
        return;
    }
    Weapon8_shot_hit_add(shot);
    Weapon8_trail_draw(shot);
}

extern u8 Player_work[];
s32 Weapon_attack_get(void *, s32);
void Hit_capsule_add();

/* Adds this frame's hit capsule from the shot's position back to last frame's, carrying the weapon's
   attack; a set byte at 0xC changes the hit group from 0x4000 to 0x6000. It draws nothing. */
void Weapon8_shot_hit_add(SHOT_WORK *shot)
{
    s16 last[4];
    s32 attack = Weapon_attack_get(Player_work, 8);

    last[0] = (u16)shot->prev_x;
    last[1] = (u16)shot->prev_y;
    last[2] = (u16)shot->prev_z;
    if ((s8)shot->xC != 0) {
        Hit_capsule_add(&shot->x, 0x30, last, 0x30, 0x200, 0x6000, shot->id, (u8 *)shot + 0xC4, attack | 0x88000000, 0, 0x80);
    } else {
        Hit_capsule_add(&shot->x, 0x30, last, 0x30, 0x200, 0x4000, shot->id, (u8 *)shot + 0xC4, attack | 0x88000000, 0, 0x80);
    }
}

/* Makes a blast effect (kind 0x80, variant 2, set to attack) at the shot's position; the weapon's
   attack level picks the byte at 0xD, the row of the blast's size and attack in the main program. */
void Weapon8_blast_spawn(u8 *actor) {
    extern u8 *Effect_alloc();
    extern s8 D_800B56E4;
    extern u8 Weapon8_blast_row_tbl[];
    EFFECT_WORK *effect = Effect_alloc();

    if (effect != 0) {
        effect->flags = 5;
        effect->kind = 0x80;
        effect->variant = 2;
        effect->xD = Weapon8_blast_row_tbl[D_800B56E4];
        effect->xE = 1;
        M2C_FIELD(effect, s16 *, 0x38) = *(s16 *)(actor + 0x14);
        M2C_FIELD(effect, s16 *, 0x3A) = *(s16 *)(actor + 0x16);
        M2C_FIELD(effect, s16 *, 0x3C) = *(s16 *)(actor + 0x18);
    }
}

#include "types.h"
/*
 * Draws the shot's trail as four shaded, see-through 3D lines: from its position through the four
 * earlier ones kept from 0xD4, one colour at each end of a line.
 */
void Weapon8_trail_draw(SHOT_WORK *shot) {
    u32 *Line_queue_alloc();
    extern u32 W_800D90F8[];
    extern u32 W_800D90FC[];
    extern u32 W_800D9100[];
    u32 *line;
    s32 i;

    line = Line_queue_alloc();
    if (line != 0) {
        line[0] = *(u32 *)&shot->x;
        line[1] = W_800D90FC[0] | 0x52000000;
        line[2] = M2C_FIELD(shot, u32 *, 0xD4);
        line[3] = W_800D90F8[0];
        line[4] = (shot->z << 16) | M2C_FIELD(shot, u16 *, 0xD8);
        line[6] = 0xE1000020;
    }
    for (i = 0; i < 3; i++) {
        line = Line_queue_alloc();
        if (line != 0) {
            line[0] = *(u32 *)((u8 *)shot + i * 8 + 0xD4);
            line[1] = W_800D9100[i] | 0x52000000;
            line[2] = *(u32 *)((u8 *)shot + i * 8 + 0xDC);
            line[3] = W_800D9100[i - 1];
            line[4] = (*(s16 *)((u8 *)shot + i * 8 + 0xD8) << 16) | *(u16 *)((u8 *)shot + i * 8 + 0xE0);
            line[6] = 0xE1000020;
        }
    }
}

