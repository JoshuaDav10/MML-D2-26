#include "common.h"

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
void Weapon8_shot_init(u8 *shot) {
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

    *(u8 **)(shot + 0x78) = Weapon8_shot_box;
    *(s32 *)(shot + 0xC4) = 0;
    *(s32 *)(shot + 0xC8) = 0;
    shot[0] |= 6;
    shot[6] |= 0x20;
    pitch = Camera_aim_pitch();
    dir.vx = pitch + ((rand() & 7) - 4) * 2;
    matrix = shot + 0x8C;
    dir.vy = (*(u16 *)(shot + 0x64) & 0xFFF) + ((rand() & 7) - 4) * 2;
    dir.vz = 0;
    RotMatrixYXZ(&dir, matrix);
    dir.vx = 0;
    dir.vy = 0;
    dir.vz = -0x1000;
    ApplyMatrix(matrix, &dir, &vec);
    *(s16 *)(shot + 0x44) = vec.vx;
    *(s16 *)(shot + 0x46) = vec.vy;
    *(s16 *)(shot + 0x48) = vec.vz;
    vec.vy = 0x200;
    vec.vz = 0x200;
    vec.vx = 0x200;
    ScaleMatrix(matrix, &vec);
    *(s16 *)(shot + 0x4C) = 0;
    *(s16 *)(shot + 0x4E) = 0;
    *(s16 *)(shot + 0x50) = 0;
    *(s16 *)(shot + 0x7C) = 0;
    *(s16 *)(shot + 0xAC) = *(s16 *)(shot + 0x14) = *(s16 *)(shot + 0x1E);
    *(s16 *)(shot + 0xAE) = *(s16 *)(shot + 0x16) = *(s16 *)(shot + 0x22);
    *(s16 *)(shot + 0xB0) = *(s16 *)(shot + 0x18) = *(s16 *)(shot + 0x26);
    *(Fix_800D8854 *)(shot + 0x34) = *(Fix_800D8854 *)(shot + 0x1C);
    *(Sv_800D8854 *)(shot + 0x2C) = *(Sv_800D8854 *)(shot + 0x14);
    *(Sv_800D8854 *)(shot + 0xD4) = *(Sv_800D8854 *)(shot + 0x14);
    *(Sv_800D8854 *)(shot + 0xDC) = *(Sv_800D8854 *)(shot + 0xD4);
    *(Sv_800D8854 *)(shot + 0xE4) = *(Sv_800D8854 *)(shot + 0xDC);
    *(Sv_800D8854 *)(shot + 0xEC) = *(Sv_800D8854 *)(shot + 0xE4);
    *(s32 *)(shot + 0xB4) = 0x808080;
    Obj_model_set(shot, 0);
    if (shot[3] >= 0x80 && (*(s32 *)(shot + 0xBC) | *(s32 *)(shot + 0xC0)) == 0) {
        Homing_slot_free(*(s8 *)(shot + 0xD));
        shot[3] = 0;
    }
    shot[0xB] = Weapon_range_get(Player_work, 8);
    shot[8]++;
    Weapon8_shot_hit_add(shot);
    Sound_call2(0x12D, shot + 0x14);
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
void Weapon8_shot_fly(u8 *shot) {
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

    if (Shot_hit_check(shot, 0x20) || *(s16 *)(shot + 0x7C) != 0) {
        Pl_shot_free(shot);
        if (shot[3] >= 0x80) {
            Homing_slot_free(*(s8 *)(shot + 0xD));
        }
        Weapon8_blast_spawn(shot);
    }
    *(Fixed4_800D8AE0 *)(shot + 0x34) = *(Fixed4_800D8AE0 *)(shot + 0x1C);
    *(Short4_800D8AE0 *)(shot + 0x2C) = *(Short4_800D8AE0 *)(shot + 0x14);
    *(Short4_800D8AE0 *)(shot + 0xEC) = *(Short4_800D8AE0 *)(shot + 0xE4);
    *(Short4_800D8AE0 *)(shot + 0xE4) = *(Short4_800D8AE0 *)(shot + 0xDC);
    *(Short4_800D8AE0 *)(shot + 0xDC) = *(Short4_800D8AE0 *)(shot + 0xD4);
    *(Short4_800D8AE0 *)(shot + 0xD4) = *(Short4_800D8AE0 *)(shot + 0x14);
    left = shot[0xB];
    shot[0xB] = left + 0xFF;
    model_part = shot + 0x88;
    if (left != 0) {
        if (shot[3] >= 0x80) {
            if ((*(s32 *)(shot + 0xBC) | *(s32 *)(shot + 0xC0)) != 0) {
                diff.x = *(s16 *)(shot + 0xBC) - *(s16 *)(shot + 0x14);
                diff.y = *(s16 *)(shot + 0xBE) - *(s16 *)(shot + 0x16);
                diff.z = *(s16 *)(shot + 0xC0) - *(s16 *)(shot + 0x18);
                if (TOO_FAR_800D8AE0(diff.x) || TOO_FAR_800D8AE0(diff.y) || TOO_FAR_800D8AE0(diff.z)) {
                    diff.x >>= 2;
                    diff.y >>= 2;
                    diff.z >>= 2;
                }
                VectorNormalS(&diff, &toward);
                Vec_turn_toward(&turned, &toward, shot + 0x44, 0x424, 0xF746EA4);
                *(Short4_800D8AE0 *)(shot + 0x44) = turned;
            } else {
                Homing_slot_free(*(s8 *)(shot + 0xD));
                shot[3] = 0;
            }
        }
        speed = Weapon8_speed_tbl[D_800B56E6];
        *(s32 *)(shot + 0x1C) += (*(s16 *)(shot + 0x44) * speed) << 4;
        *(s32 *)(shot + 0x20) += (*(s16 *)(shot + 0x46) * speed) << 4;
        *(s32 *)(shot + 0x24) += (*(s16 *)(shot + 0x48) * speed) << 4;
        *(u16 *)(model_part + 0x24) = *(u16 *)(shot + 0x14) = *(u16 *)(shot + 0x1E);
        *(u16 *)(model_part + 0x26) = *(u16 *)(shot + 0x16) = *(u16 *)(shot + 0x22);
        *(u16 *)(model_part + 0x28) = *(u16 *)(shot + 0x18) = *(u16 *)(shot + 0x26);
    } else {
        Pl_shot_free(shot);
        if (shot[3] >= 0x80) {
            Homing_slot_free(*(s8 *)(shot + 0xD));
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
void Weapon8_shot_hit_add(u8 *shot)
{
    s16 last[4];
    s32 attack = Weapon_attack_get(Player_work, 8);

    last[0] = *(u16 *)(shot + 0x2C);
    last[1] = *(u16 *)(shot + 0x2E);
    last[2] = *(u16 *)(shot + 0x30);
    if (*(s8 *)(shot + 0xC) != 0) {
        Hit_capsule_add(shot + 0x14, 0x30, last, 0x30, 0x200, 0x6000, shot[1], shot + 0xC4, attack | 0x88000000, 0, 0x80);
    } else {
        Hit_capsule_add(shot + 0x14, 0x30, last, 0x30, 0x200, 0x4000, shot[1], shot + 0xC4, attack | 0x88000000, 0, 0x80);
    }
}

/* Makes a blast effect (kind 0x80, variant 2, set to attack) at the shot's position; the weapon's
   attack level picks the byte at 0xD, the row of the blast's size and attack in the main program. */
void Weapon8_blast_spawn(u8 *actor) {
    extern u8 *Effect_alloc();
    extern s8 D_800B56E4;
    extern u8 Weapon8_blast_row_tbl[];
    u8 *effect = Effect_alloc();

    if (effect != 0) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 2;
        effect[0xD] = Weapon8_blast_row_tbl[D_800B56E4];
        effect[0xE] = 1;
        *(s16 *)(effect + 0x38) = *(s16 *)(actor + 0x14);
        *(s16 *)(effect + 0x3A) = *(s16 *)(actor + 0x16);
        *(s16 *)(effect + 0x3C) = *(s16 *)(actor + 0x18);
    }
}

#include "types.h"
/*
 * Draws the shot's trail as four shaded, see-through 3D lines: from its position through the four
 * earlier ones kept from 0xD4, one colour at each end of a line.
 */
void Weapon8_trail_draw(u8 *shot) {
    u32 *Line_queue_alloc();
    extern u32 W_800D90F8[];
    extern u32 W_800D90FC[];
    extern u32 W_800D9100[];
    u32 *line;
    s32 i;

    line = Line_queue_alloc();
    if (line != 0) {
        line[0] = *(u32 *)(shot + 0x14);
        line[1] = W_800D90FC[0] | 0x52000000;
        line[2] = *(u32 *)(shot + 0xD4);
        line[3] = W_800D90F8[0];
        line[4] = (*(s16 *)(shot + 0x18) << 16) | *(u16 *)(shot + 0xD8);
        line[6] = 0xE1000020;
    }
    for (i = 0; i < 3; i++) {
        line = Line_queue_alloc();
        if (line != 0) {
            line[0] = *(u32 *)(shot + i * 8 + 0xD4);
            line[1] = W_800D9100[i] | 0x52000000;
            line[2] = *(u32 *)(shot + i * 8 + 0xDC);
            line[3] = W_800D9100[i - 1];
            line[4] = (*(s16 *)(shot + i * 8 + 0xD8) << 16) | *(u16 *)(shot + i * 8 + 0xE0);
            line[6] = 0xE1000020;
        }
    }
}

