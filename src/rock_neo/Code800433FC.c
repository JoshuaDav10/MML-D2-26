#include "common.h"
#include "rock_neo/player_work.h"
#include "rock_neo/shot_kinds.h"
#include "rock_neo/obj_work.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* First frame of weapon 0's shot (kind 0x80): takes the side from spawn_arm_side, copies
   the place of the foot on that side, gives it 11 frames, adds the hit and plays sound 0x96. */
void Weapon0_shot_init(WEAPON0_WORK *actor) {
    typedef struct { s16 x, y, z, pad; } Vec_800433FC;
    extern u8 *Obj_work_get();
    void Homing_slot_free();
    void Weapon0_shot_hit_add();
    void Sound_call2();
    u8 *owner;
    s32 unused[6];

    actor->arm_side = actor->spawn_arm_side;
    owner = Obj_work_get((u8)actor->owner_id);
    ((PLAYER_WORK *)owner)->weapon0_touch = 0;
    Homing_slot_free(actor->homing_slot);
    actor->life_timer = 0xB;
    actor->hit_word = 0;
    actor->hit_word_second = 0;
    actor->body_box = 0;
    actor->mode++;
    if (actor->arm_side != 0) {
        *(Vec_800433FC *)&actor->prev_x = *(Vec_800433FC *)&((PLAYER_WORK *)owner)->part_pos[11];
    } else {
        *(Vec_800433FC *)&actor->prev_x = *(Vec_800433FC *)&((PLAYER_WORK *)owner)->part_pos[14];
    }
    *(Vec_800433FC *)&actor->x = *(Vec_800433FC *)&actor->prev_x;
    Weapon0_shot_hit_add(actor);
    Sound_call2(0x96, &actor->x);
}

/* One frame of weapon 0's shot: ends when its 11 frames run out; on a touch spawns effect 0x84,
   moves to the next mode and sets the owner's weapon0_touch, which kicks the owner back; else adds
   the hit again. */
void Weapon0_shot_move(WEAPON0_WORK *actor) {
    typedef struct { s16 x, y, z, pad; } Vec_800434F0;
    extern u8 *Obj_work_get();
    void Pl_shot_free();
    extern s32 Shot_hit_check();
    void Weapon0_hit_effect_spawn();
    void Weapon0_shot_hit_add();
    u8 *owner;

    owner = Obj_work_get((u8)actor->owner_id);
    *(Vec_800434F0 *)&actor->prev_x = *(Vec_800434F0 *)&((PLAYER_WORK *)Obj_work_get((u8)actor->owner_id))->x;
    if (--actor->life_timer == 0) {
        Pl_shot_free(actor);
    } else if (Shot_hit_check(actor, 0) != 0) {
        Weapon0_hit_effect_spawn(actor);
        actor->mode++;
        ((PLAYER_WORK *)owner)->weapon0_touch = 1;
    } else {
        Weapon0_shot_hit_add(actor);
    }
}

void Pl_shot_free(void *);
void *Obj_work_get(u8);

/* Last mode of weapon 0's shot: clears the owner's weapon0_touch and frees the shot. */
void Weapon0_shot_end(WEAPON0_WORK *shot) {
    ((PLAYER_WORK *)Obj_work_get((u8)shot->owner_id))->weapon0_touch = 0;
    Pl_shot_free(shot);
}

/* Puts the shot on the owner's foot of the side that fired and adds a hit capsule to it from the
   point at prev_x: the foot itself on the first frame, the owner's position after that. The hit
   word is 0x6000 or 0x4000 by the owner id. */
void Weapon0_shot_hit_add(WEAPON0_WORK *actor) {
    typedef struct { s16 x, y, z, pad; } Vec_800435F8;
    extern void *Obj_work_get(u8);
    void Hit_capsule_add();
    u8 *owner;
    s32 kind;

    kind = actor->owner_id;
    owner = Obj_work_get((u8)kind);
    if (actor->arm_side != 0) {
        *(Vec_800435F8 *)&actor->x = *(Vec_800435F8 *)&((PLAYER_WORK *)owner)->part_pos[11];
        if (kind != 0) {
            Hit_capsule_add(&actor->x, 0x20, &actor->prev_x, 0x20, 0x200, 0x6000, actor->id, &actor->hit_word, 0x28000008, 0, 0x80);
        } else {
            Hit_capsule_add(&actor->x, 0x20, &actor->prev_x, 0x20, 0x200, 0x4000, actor->id, &actor->hit_word, 0x28000008, 0, 0x80);
        }
    } else {
        *(Vec_800435F8 *)&actor->x = *(Vec_800435F8 *)&((PLAYER_WORK *)owner)->part_pos[14];
        if (kind != 0) {
            Hit_capsule_add(&actor->x, 0x20, &actor->prev_x, 0x20, 0x200, 0x6000, actor->id, &actor->hit_word, 0x28000008, 0, 0x80);
        } else {
            Hit_capsule_add(&actor->x, 0x20, &actor->prev_x, 0x20, 0x200, 0x4000, actor->id, &actor->hit_word, 0x28000008, 0, 0x80);
        }
    }
    *(Vec_800435F8 *)&actor->prev_x = *(Vec_800435F8 *)&actor->x;
}

/* Spawns effect 0x84 at the shot's position. */
void Weapon0_hit_effect_spawn(WEAPON0_WORK *actor) {
    extern u8 *Effect_alloc();
    EFFECT_WORK *child = Effect_alloc();

    if (child != 0) {
        child->flags = 1;
        child->kind = 0x84;
        child->variant = 0;
        child->x = (u16)actor->x;
        child->y = (u16)actor->y;
        child->z = (u16)actor->z;
    }
}

void Obj_mover_add(void *);
extern s32 (*Weapon1_shot_mode_tbl[])();

/* Each frame of weapon 1's shot (kind 0x81): runs the routine for its mode (byte 8), then
   queues it for the test against solid objects. */
void Weapon1_shot_run_queued(SHOT_WORK *shot) {
    Weapon1_shot_mode_tbl[shot->mode]();
    Obj_mover_add(shot);
}

/* First frame of weapon 1's shot: velocity from the heading and the aim pitch at the speed of
   the distance level, look and size from the attack level; restarts the weapon's ammo refill
   wait. */
void Weapon1_shot_init(WEAPON1_WORK *actor) {
    typedef struct { s16 vx, vy, vz, pad; } SVec_800437F8;
    typedef struct { s32 vx, vy, vz, pad; } Vec_800437F8;
    typedef struct { s16 m[3][3]; s32 t[3]; } Mat_800437F8;
    extern u8 Weapon1_shot_body_box[];
    extern s32 Weapon1_shot_sprite_page_tbl[];
    extern u8 Weapon1_shot_sprite_size_tbl[];
    extern u8 Weapon1_shot_speed_tbl[];
    extern u8 Player_work[];
    void ApplyMatrix();
    void RotMatrixYXZ();
    void Sound_call2();
    void Homing_slot_free();
    extern s16 Camera_aim_pitch();
    void Weapon1_fire_stub();
    void Weapon1_shot_hit_add();
    void Weapon1_refill_wait_reset();
    SVec_800437F8 rot;
    Vec_800437F8 dir;
    Mat_800437F8 matrix;
    u8 speed;
    s32 model;

    actor->flags |= 0x2A;
    actor->enable |= 0x20;
    Weapon1_refill_wait_reset();
    actor->hit_word = 0;
    actor->hit_word_second = 0;
    actor->body_box = Weapon1_shot_body_box;
    rot.vx = Camera_aim_pitch();
    rot.vy = actor->aim_yaw & 0xFFF;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &matrix);
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = -0x1000;
    ApplyMatrix(&matrix, &rot, &dir);
    rot.vx = dir.vx;
    rot.vy = dir.vy;
    rot.vz = dir.vz;
    speed = Weapon1_shot_speed_tbl[((PLAYER_WORK *)Player_work)->weapon_data[1].dist_level];
    actor->speed_x = (rot.vx * speed) >> 4;
    actor->speed_y = (rot.vy * speed) >> 4;
    actor->speed_z = (rot.vz * speed) >> 4;
    *(SVec_800437F8 *)&actor->flight_dir[0] = rot;
    actor->accel_x = 0;
    actor->accel_y = 0;
    actor->accel_z = 0;
    actor->sprite_texture = 0x3D48002E;
    model = Weapon1_shot_sprite_page_tbl[((PLAYER_WORK *)Player_work)->weapon_data[1].attack_level];
    actor->sprite_color = 0x2E808080;
    actor->draw_x = actor->x = ((u16 *)&actor->x_fixed)[1];
    actor->draw_y = actor->y = ((u16 *)&actor->y_fixed)[1];
    actor->draw_z = actor->z = ((u16 *)&actor->z_fixed)[1];
    actor->sprite_texture = model;
    *(Vec_800437F8 *)&actor->prev_x_fixed = *(Vec_800437F8 *)&actor->x_fixed;
    *(SVec_800437F8 *)&actor->prev_x = *(SVec_800437F8 *)&actor->x;
    actor->sprite_u = 0xC0;
    actor->sprite_v = 0x60;
    actor->sprite_size = Weapon1_shot_sprite_size_tbl[((PLAYER_WORK *)Player_work)->weapon_data[1].attack_level];
    actor->solid_hit = 0;
    actor->age = 0;
    Weapon1_fire_stub(actor, &matrix);
    actor->act = 0;
    actor->mode++;
    if (actor->step != 0) {
        M2C_FIELD(actor, s16 *, 0x32) = M2C_FIELD(actor, s16 *, 0x1A) = /* guess: hit list word, as Hit_sphere_add builds it: group, sweep, radius / 4 */ 0x6208;
    } else {
        M2C_FIELD(actor, s16 *, 0x32) = M2C_FIELD(actor, s16 *, 0x1A) = /* guess: hit list word, as Hit_sphere_add builds it: group, sweep, radius / 4 */ 0x4208;
    }
    if (actor->variant >= 0x80 && (*(s32 *)&actor->target_x | *(s32 *)&actor->target_z) == 0) {
        Homing_slot_free(actor->homing_slot);
        actor->variant = 0;
    }
    Weapon1_shot_hit_add(actor);
    Sound_call2(0x9A, &actor->x);
}

/* One frame of weapon 1's shot: ends on a hit or when its range runs out; a homing shot (byte
   3 0x80 or more) turns toward its aim point, less sharply as it ages, and gives up homing
   after 8 frames. */
void Weapon1_shot_move(WEAPON1_WORK *actor) {
    typedef struct { s16 vx, vy, vz, pad; } SVec_80043A8C;
    typedef struct { s32 vx, vy, vz, pad; } Vec_80043A8C;
    extern u8 Weapon1_shot_speed_tbl[];
    extern u8 Player_work[];
    void VectorNormalS();
    void Vec_turn_toward();
    void Homing_slot_free();
    extern s32 Weapon_range_get();
    extern s32 Shot_hit_check();
    void Weapon1_hit_effect_spawn();
    void Weapon1_shot_hit_add();
    SVec_80043A8C turned;
    SVec_80043A8C normal;
    Vec_80043A8C delta;
    s32 hit;
    u8 count;
    s32 speed;

    hit = Shot_hit_check(actor, 0);
    if (hit != 0 || actor->solid_hit != 0) {
        if (hit == 0x7FFF) {
            Weapon1_hit_effect_spawn(actor, 0);
        } else {
            Weapon1_hit_effect_spawn(actor, 1);
        }
        Pl_shot_free(actor);
        if (actor->variant >= 0x80) {
            Homing_slot_free(actor->homing_slot);
        }
        return;
    }
    *(Vec_80043A8C *)&actor->prev_x_fixed = *(Vec_80043A8C *)&actor->x_fixed;
    *(SVec_80043A8C *)&actor->prev_x = *(SVec_80043A8C *)&actor->x;
    count = actor->age++;
    if (count < Weapon_range_get(Player_work, 1)) {
        if (actor->variant >= 0x80) {
            if ((*(s32 *)&actor->target_x | *(s32 *)&actor->target_z) != 0) {
                delta.vx = actor->target_x - actor->x;
                delta.vy = actor->target_y - actor->y;
                delta.vz = actor->target_z - actor->z;
                if ((u32)(delta.vx + 0x687E) > 0xD0FC || (u32)(delta.vy + 0x687E) > 0xD0FC ||
                    (u32)(delta.vz + 0x687E) > 0xD0FC) {
                    delta.vx >>= 2;
                    delta.vy >>= 2;
                    delta.vz >>= 2;
                }
                VectorNormalS(&delta, &normal);
                if (actor->age < 4) {
                    Vec_turn_toward(&turned, &normal, &actor->flight_dir[0], 0x424, 0xF746EA4);
                } else if (actor->age < 9) {
                    Vec_turn_toward(&turned, &normal, &actor->flight_dir[0], 0x8F, 0xFFD813C);
                } else {
                    Vec_turn_toward(&turned, &normal, &actor->flight_dir[0], 0x47, 0xFFF604C);
                    Homing_slot_free(actor->homing_slot);
                    actor->variant = 0;
                }
                *(SVec_80043A8C *)&actor->flight_dir[0] = turned;
                speed = Weapon1_shot_speed_tbl[((PLAYER_WORK *)Player_work)->weapon_data[1].dist_level];
                actor->speed_x = (turned.vx * speed) >> 4;
                actor->speed_y = (turned.vy * speed) >> 4;
                actor->speed_z = (turned.vz * speed) >> 4;
            } else {
                Homing_slot_free(actor->homing_slot);
                actor->variant = 0;
            }
        }
        actor->x_fixed += actor->speed_x << 8;
        actor->y_fixed += actor->speed_y << 8;
        actor->z_fixed += actor->speed_z << 8;
        actor->draw_x = actor->x = ((u16 *)&actor->x_fixed)[1];
        actor->draw_y = actor->y = ((u16 *)&actor->y_fixed)[1];
        actor->draw_z = actor->z = ((u16 *)&actor->z_fixed)[1];
        actor->sprite_angle += 5;
    } else {
        Pl_shot_free(actor);
        if (actor->variant >= 0x80) {
            Homing_slot_free(actor->homing_slot);
        }
        return;
    }
    Weapon1_shot_hit_add(actor);
}

