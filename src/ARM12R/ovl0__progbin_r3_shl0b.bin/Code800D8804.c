#include "common.h"
#include "rock_neo/obj_work.h"
#include "auto_draft.h"

/* A weapon program's entry, called each frame for its shot: runs the routine for
   the shot's mode (byte 8), then hands the shot to Obj_mover_add, which queues it
   to be tested against the solid objects of the frame. A touch comes back in the
   shot's word at 0x7C. */
void Weapon_shot_run_queued(void *record) {
    extern s32 Weapon11_mine_mode_tbl[];
    void Obj_mover_add();
    u8 *shot = record;

    ((void (*)())Weapon11_mine_mode_tbl[shot[8]])(shot);
    Obj_mover_add(shot);
}

#include "types.h"
typedef struct { s32 x, y, z, w; } Fixed4_800D8854;
typedef struct { s16 x, y, z, w; } Short4_800D8854;
typedef struct { s32 x, y, z, w; } Vector_800D8854;

/*
 * First frame of a weapon 11 mine (the Splash Mine): throws it along its yaw at 0x64 with gravity
 * 0x200, gives it 240 frames to lie on the floor, keeps the weapon's attack level and attack value,
 * loads its model, adds its first attack and plays sound 0x132.
 */
void Weapon11_mine_init(SHOT_WORK *shot) {
    void Homing_slot_free();
    s32 Weapon_attack_get();
    void RotMatrixYXZ();
    void ScaleMatrix();
    void ApplyMatrix();
    void Obj_model_set();
    void Sound_call2();
    extern u8 Player_work[];
    extern u8 Weapon11_mine_box[];
    u8 *matrix = (u8 *)shot + 0x8C;
    Short4_800D8854 angle;
    Vector_800D8854 vec;
    s32 level;
    s32 x, y, z;

    Homing_slot_free((s8)shot->xD);
    shot->body_box = Weapon11_mine_box;
    shot->airborne = 1;
    M2C_FIELD(shot, s32 *, 0xCC) = 0xF0;
    shot->flags |= 6;
    shot->enable |= 0x20;
    M2C_FIELD(shot, s32 *, 0xBC) = 0;
    M2C_FIELD(shot, s32 *, 0xC0) = 0;
    M2C_FIELD(shot, s32 *, 0xC4) = 0;
    M2C_FIELD(shot, s32 *, 0xC8) = 0;
    level = *(s8 *)(Player_work + 0x54C);
    M2C_FIELD(shot, s32 *, 0xD0) = level;
    M2C_FIELD(shot, s32 *, 0xD4) = Weapon_attack_get(Player_work, 0xB);
    angle.x = 0;
    angle.y = M2C_FIELD(shot, u16 *, 0x64) & 0xFFF;
    angle.z = 0;
    RotMatrixYXZ(&angle, matrix);
    vec.x = vec.z = vec.y = 0x1000;
    ScaleMatrix(matrix, &vec);
    angle.x = 0;
    angle.y = 0;
    angle.z = -0x1000;
    ApplyMatrix(matrix, &angle, &vec);
    shot->speed_x = (u32)(vec.x * 5) >> 1;
    shot->speed_y = (u32)(vec.y * 5) >> 1;
    shot->speed_z = (u32)(vec.z * 5) >> 1;
    shot->accel_x = 0;
    shot->accel_y = 0x200;
    shot->accel_z = 0;
    M2C_FIELD(shot, u16 *, 0xAC) = shot->x = M2C_FIELD(shot, u16 *, 0x1E);
    M2C_FIELD(shot, u16 *, 0xAE) = shot->y = M2C_FIELD(shot, u16 *, 0x22);
    M2C_FIELD(shot, u16 *, 0xB0) = shot->z = M2C_FIELD(shot, u16 *, 0x26);
    *(Fixed4_800D8854 *)&shot->prev_x_fixed = *(Fixed4_800D8854 *)&shot->x_fixed;
    shot->prev_x_fixed -= shot->speed_x << 8;
    shot->prev_y_fixed -= shot->speed_y << 8;
    shot->prev_z_fixed -= shot->speed_z << 8;
    x = M2C_FIELD(shot, s16 *, 0x36);
    y = M2C_FIELD(shot, s16 *, 0x3A);
    z = M2C_FIELD(shot, s16 *, 0x3E);
    shot->prev_x = x;
    shot->prev_y = y;
    shot->prev_z = z;
    M2C_FIELD(shot, s16 *, 0x7C) = 0;
    vec.x = vec.z = 0x200;
    vec.y = 0x300;
    ScaleMatrix(matrix, &vec);
    if (M2C_FIELD(shot, s32 *, 0xD0) != 0) {
        M2C_FIELD(shot, u32 *, 0xB4) = 0x8080C0;
    } else {
        M2C_FIELD(shot, u32 *, 0xB4) = 0x808080;
    }
    Obj_model_set(shot, 0);
    Weapon11_mine_hit_add(shot, 0x4000);
    Sound_call2(0x132, &shot->x);
    shot->mode = 1;
}

#include "stage_a3_vec.h"
s32 Shot_hit_check();
s32 Map_cell_get();
s32 Obj_map_collide();
void Vec_map_reflect();
void Pl_shot_free();
void Weapon11_blast_spawn();
void Weapon11_mine_hit_add();

/* Mode 1, the throw: falls and bounces off walls. It blows up when it touches an object or leaves the
   map. Mode 2 follows once it lands (map bit 0x1000) or cannot get free of the map. */
void Weapon11_mine_fall(SHOT_WORK *shot)
{
    s32 map_hit;

    if (Shot_hit_check(shot, 0) == 0x7FFF || M2C_FIELD(shot, s16 *, 0x7C) != 0 || Map_cell_get(&shot->x) == 0) {
        Weapon11_blast_spawn(shot);
        Pl_shot_free(shot);
        return;
    }
    *(A3Vec *)&shot->prev_x_fixed = *(A3Vec *)&shot->x_fixed;
    *(A3SVec *)&shot->prev_x = *(A3SVec *)&shot->x;
    shot->speed_y += (u16)shot->accel_y;
    shot->x_fixed += shot->speed_x << 8;
    shot->z_fixed += shot->speed_z << 8;
    shot->y_fixed += shot->speed_y << 8;
    M2C_FIELD(shot, u16 *, 0xAC) = shot->x = M2C_FIELD(shot, u16 *, 0x1E);
    M2C_FIELD(shot, u16 *, 0xAE) = shot->y = M2C_FIELD(shot, u16 *, 0x22);
    M2C_FIELD(shot, u16 *, 0xB0) = shot->z = M2C_FIELD(shot, u16 *, 0x26);
    map_hit = Obj_map_collide(shot);
    if (map_hit >= 0) {
        if (map_hit & 0x1000) {
            shot->airborne = 0;
            shot->mode = 2;
        }
        Vec_map_reflect(&shot->speed_x, map_hit);
    } else {
        shot->airborne = 0;
        shot->mode = 2;
    }
    Weapon11_mine_hit_add(shot, 0x4000);
}

typedef struct { s32 x, y, z, w; } Fix_800D8C1C;
typedef struct { s16 x, y, z, w; } Pos_800D8C1C;

/* Mode 2, lying on the floor: keeps the height of the floor under it and takes the map's trigger
   there. It blows up when an object touches it; after the count at 0xCC it goes to mode 3 for 60
   frames. */
void Weapon11_mine_wait(SHOT_WORK *shot) {
    extern s32 Obj_ground_height_get();
    extern void Map_trigger_run();

    if (Shot_hit_check(shot, 0) == 0x7FFF) {
        Weapon11_blast_spawn(shot);
        Pl_shot_free(shot);
        return;
    }
    *(Fix_800D8C1C *)&shot->prev_x_fixed = *(Fix_800D8C1C *)&shot->x_fixed;
    *(Pos_800D8C1C *)&shot->prev_x = *(Pos_800D8C1C *)&shot->x;
    Map_trigger_run(shot);
    Obj_map_collide(shot);
    shot->y = Obj_ground_height_get(shot);
    shot->y_fixed = shot->y << 16;
    M2C_FIELD(shot, s16 *, 0xAC) = shot->x;
    M2C_FIELD(shot, s16 *, 0xAE) = shot->y;
    M2C_FIELD(shot, s16 *, 0xB0) = shot->z;
    if (--M2C_FIELD(shot, s32 *, 0xCC) == 0) {
        M2C_FIELD(shot, s32 *, 0xCC) = 0x3C;
        shot->mode = 3;
    }
    Weapon11_mine_hit_add(shot, 0x6000);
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
 * Mode 3, about to go off: flashes and sounds 0x133 on some frames, and blows up when its count at
 * 0xCC runs out or an object touches it.
 */
void Weapon11_mine_blink(Shot_800D8D14 *shot) {
    void Map_trigger_run();
    s32 Obj_ground_height_get();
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
    Map_trigger_run(shot);
    Obj_map_collide(shot);
    height = Obj_ground_height_get(shot);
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
        Weapon11_blast_spawn(shot);
        Pl_shot_free(shot);
        return;
    }
    Weapon11_mine_hit_add(shot, 0x6000);
}

void Hit_sphere_add();

/* Adds this frame's hit sphere 40 units above the shot, in the given hit group and with the attack
   value kept at 0xD4; then clears the hit words. It draws nothing. */
void Weapon11_mine_hit_add(SHOT_WORK *shot, s32 group)
{
    s16 point[4];

    point[0] = (u16)shot->x;
    point[1] = (u16)shot->y - 0x28;
    point[2] = (u16)shot->z;
    Hit_sphere_add(point, 0x30, 0, group & 0xFFFF, shot->id, (u8 *)shot + 0xC4, M2C_FIELD(shot, s32 *, 0xD4) | 0x8000000, 0, 0x80);
    M2C_FIELD(shot, s32 *, 0xBC) = 0;
    M2C_FIELD(shot, s32 *, 0xC0) = 0;
    M2C_FIELD(shot, s32 *, 0xC4) = 0;
    M2C_FIELD(shot, s32 *, 0xC8) = 0;
}

typedef struct { s16 x, y, z, w; } Pos_800D8EF4;

/* Makes a blast effect (kind 0x80, variant 2, set to attack) at the shot's position; the attack level
   kept at 0xD0 picks the byte at 0xD, the row of the blast's size and attack in the main program. */
void Weapon11_blast_spawn(SHOT_WORK *shot) {
    extern u8 *Effect_alloc();
    extern u8 Weapon11_blast_row_tbl[];
    EFFECT_WORK *effect = Effect_alloc();

    if (effect != 0) {
        effect->flags = 5;
        effect->kind = 0x80;
        effect->variant = 2;
        effect->xC = 1;
        effect->xD = Weapon11_blast_row_tbl[M2C_FIELD(shot, s32 *, 0xD0)];
        effect->xE = 1;
        M2C_FIELD(effect, Pos_800D8EF4 *, 0x38) = *(Pos_800D8EF4 *)&shot->x;
    }
}

