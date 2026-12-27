#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* First frame of weapon 0's shot (kind 0x80): takes the arm side from the s16 at 0x1A, copies
   that muzzle point of the owner, gives it 11 frames, adds the hit and plays sound 0x96. */
void Weapon0_shot_init(u8 *actor) {
    typedef struct { s16 x, y, z, pad; } Vec_800433FC;
    extern u8 *Obj_work_get();
    void Homing_slot_free();
    void Weapon0_shot_hit_add();
    void Sound_call2();
    u8 *owner;
    s32 unused[6];

    *(s8 *)(actor + 0xE) = *(u16 *)(actor + 0x1A);
    owner = Obj_work_get(actor[0xC]);
    *(s32 *)(owner + 0x198) = 0;
    Homing_slot_free(*(s8 *)(actor + 0xD));
    actor[0xB] = 0xB;
    *(s32 *)(actor + 0xC4) = 0;
    *(s32 *)(actor + 0xC8) = 0;
    *(s32 *)(actor + 0x78) = 0;
    actor[8]++;
    if (*(s8 *)(actor + 0xE) != 0) {
        *(Vec_800433FC *)(actor + 0x2C) = *(Vec_800433FC *)(owner + 0x400);
    } else {
        *(Vec_800433FC *)(actor + 0x2C) = *(Vec_800433FC *)(owner + 0x418);
    }
    *(Vec_800433FC *)(actor + 0x14) = *(Vec_800433FC *)(actor + 0x2C);
    Weapon0_shot_hit_add(actor);
    Sound_call2(0x96, actor + 0x14);
}

/* One frame of weapon 0's shot: ends when its 11 frames run out; on a touch spawns effect 0x84,
   moves to the next mode and sets the owner's word at 0x198, which kicks the owner back; else adds
   the hit again. */
void Weapon0_shot_move(u8 *actor) {
    typedef struct { s16 x, y, z, pad; } Vec_800434F0;
    extern u8 *Obj_work_get();
    void Pl_shot_free();
    extern s32 Shot_hit_check();
    void Weapon0_hit_effect_spawn();
    void Weapon0_shot_hit_add();
    u8 *owner;

    owner = Obj_work_get(actor[0xC]);
    *(Vec_800434F0 *)(actor + 0x2C) = *(Vec_800434F0 *)(Obj_work_get(actor[0xC]) + 0x14);
    if (--actor[0xB] == 0) {
        Pl_shot_free(actor);
    } else if (Shot_hit_check(actor, 0) != 0) {
        Weapon0_hit_effect_spawn(actor);
        actor[8]++;
        *(s32 *)(owner + 0x198) = 1;
    } else {
        Weapon0_shot_hit_add(actor);
    }
}

M2C_UNK Pl_shot_free(void *);
void *Obj_work_get(u8);

/* Last mode of weapon 0's shot: clears the owner's word at 0x198 and frees the shot. */
void Weapon0_shot_end(void *shot) {
    M2C_FIELD(Obj_work_get(M2C_FIELD(shot, u8 *, 0xC)), s32 *, 0x198) = 0;
    Pl_shot_free(shot);
}

/* Puts the shot on the owner's muzzle of the side that fired and adds a hit capsule to it from the
   point at 0x2C: the muzzle itself on the first frame, the owner's position after that. The hit
   word is 0x6000 or 0x4000 by the owner id. */
void Weapon0_shot_hit_add(u8 *actor) {
    typedef struct { s16 x, y, z, pad; } Vec_800435F8;
    extern void *Obj_work_get(u8);
    void Hit_capsule_add();
    u8 *owner;
    s32 kind;

    kind = *(s8 *)(actor + 0xC);
    owner = Obj_work_get((u8)kind);
    if (*(s8 *)(actor + 0xE) != 0) {
        *(Vec_800435F8 *)(actor + 0x14) = *(Vec_800435F8 *)(owner + 0x400);
        if (kind != 0) {
            Hit_capsule_add(actor + 0x14, 0x20, actor + 0x2C, 0x20, 0x200, 0x6000, actor[1], actor + 0xC4, 0x28000008, 0, 0x80);
        } else {
            Hit_capsule_add(actor + 0x14, 0x20, actor + 0x2C, 0x20, 0x200, 0x4000, actor[1], actor + 0xC4, 0x28000008, 0, 0x80);
        }
    } else {
        *(Vec_800435F8 *)(actor + 0x14) = *(Vec_800435F8 *)(owner + 0x418);
        if (kind != 0) {
            Hit_capsule_add(actor + 0x14, 0x20, actor + 0x2C, 0x20, 0x200, 0x6000, actor[1], actor + 0xC4, 0x28000008, 0, 0x80);
        } else {
            Hit_capsule_add(actor + 0x14, 0x20, actor + 0x2C, 0x20, 0x200, 0x4000, actor[1], actor + 0xC4, 0x28000008, 0, 0x80);
        }
    }
    *(Vec_800435F8 *)(actor + 0x2C) = *(Vec_800435F8 *)(actor + 0x14);
}

/* Spawns effect 0x84 at the shot's position. */
void Weapon0_hit_effect_spawn(u8 *actor) {
    extern u8 *Effect_alloc();
    u8 *child = Effect_alloc();

    if (child != 0) {
        child[0] = 1;
        child[2] = 0x84;
        child[3] = 0;
        *(u16 *)(child + 0x1C) = *(u16 *)(actor + 0x14);
        *(u16 *)(child + 0x1E) = *(u16 *)(actor + 0x16);
        *(u16 *)(child + 0x20) = *(u16 *)(actor + 0x18);
    }
}

M2C_UNK Obj_mover_add(void *);
extern s32 (*Weapon1_shot_mode_tbl[])();

/* Each frame of weapon 1's shot (kind 0x81): runs the routine for its mode (byte 8), then
   queues it for the test against solid objects. */
void Weapon1_shot_run_queued(void *shot) {
    Weapon1_shot_mode_tbl[M2C_FIELD(shot, u8 *, 8)]();
    Obj_mover_add(shot);
}

/* First frame of weapon 1's shot: velocity from the heading and the aim pitch at the speed of
   the distance level, look and size from the attack level; restarts the weapon's ammo refill
   wait. */
void Weapon1_shot_init(u8 *actor) {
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

    actor[0] |= 0x2A;
    actor[6] |= 0x20;
    Weapon1_refill_wait_reset();
    *(s32 *)(actor + 0xC4) = 0;
    *(s32 *)(actor + 0xC8) = 0;
    *(u8 **)(actor + 0x78) = Weapon1_shot_body_box;
    rot.vx = Camera_aim_pitch();
    rot.vy = *(u16 *)(actor + 0x64) & 0xFFF;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &matrix);
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = -0x1000;
    ApplyMatrix(&matrix, &rot, &dir);
    rot.vx = dir.vx;
    rot.vy = dir.vy;
    rot.vz = dir.vz;
    speed = Weapon1_shot_speed_tbl[*(s8 *)(Player_work + 0x4FE)];
    *(s16 *)(actor + 0x44) = (rot.vx * speed) >> 4;
    *(s16 *)(actor + 0x46) = (rot.vy * speed) >> 4;
    *(s16 *)(actor + 0x48) = (rot.vz * speed) >> 4;
    *(SVec_800437F8 *)(actor + 0xA4) = rot;
    *(s16 *)(actor + 0x4C) = 0;
    *(s16 *)(actor + 0x4E) = 0;
    *(s16 *)(actor + 0x50) = 0;
    *(s32 *)(actor + 0x88) = 0x3D48002E;
    model = Weapon1_shot_sprite_page_tbl[*(s8 *)(Player_work + 0x4FC)];
    *(s32 *)(actor + 0x8C) = 0x2E808080;
    *(u16 *)(actor + 0x90) = *(u16 *)(actor + 0x14) = *(u16 *)(actor + 0x1E);
    *(u16 *)(actor + 0x92) = *(u16 *)(actor + 0x16) = *(u16 *)(actor + 0x22);
    *(u16 *)(actor + 0x94) = *(u16 *)(actor + 0x18) = *(u16 *)(actor + 0x26);
    *(s32 *)(actor + 0x88) = model;
    *(Vec_800437F8 *)(actor + 0x34) = *(Vec_800437F8 *)(actor + 0x1C);
    *(SVec_800437F8 *)(actor + 0x2C) = *(SVec_800437F8 *)(actor + 0x14);
    actor[0x96] = 0xC0;
    actor[0x97] = 0x60;
    *(s16 *)(actor + 0x98) = Weapon1_shot_sprite_size_tbl[*(s8 *)(Player_work + 0x4FC)];
    *(s16 *)(actor + 0x7C) = 0;
    actor[0xB] = 0;
    Weapon1_fire_stub(actor, &matrix);
    actor[9] = 0;
    actor[8]++;
    if (actor[0xA] != 0) {
        *(s16 *)(actor + 0x32) = *(s16 *)(actor + 0x1A) = 0x6208;
    } else {
        *(s16 *)(actor + 0x32) = *(s16 *)(actor + 0x1A) = 0x4208;
    }
    if (actor[3] >= 0x80 && (*(s32 *)(actor + 0xBC) | *(s32 *)(actor + 0xC0)) == 0) {
        Homing_slot_free(*(s8 *)(actor + 0xD));
        actor[3] = 0;
    }
    Weapon1_shot_hit_add(actor);
    Sound_call2(0x9A, actor + 0x14);
}

/* One frame of weapon 1's shot: ends on a hit or when its range runs out; a homing shot (byte
   3 0x80 or more) turns toward its aim point, less sharply as it ages, and gives up homing
   after 8 frames. */
void Weapon1_shot_move(u8 *actor) {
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
    if (hit != 0 || *(s16 *)(actor + 0x7C) != 0) {
        if (hit == 0x7FFF) {
            Weapon1_hit_effect_spawn(actor, 0);
        } else {
            Weapon1_hit_effect_spawn(actor, 1);
        }
        Pl_shot_free(actor);
        if (actor[3] >= 0x80) {
            Homing_slot_free(*(s8 *)(actor + 0xD));
        }
        return;
    }
    *(Vec_80043A8C *)(actor + 0x34) = *(Vec_80043A8C *)(actor + 0x1C);
    *(SVec_80043A8C *)(actor + 0x2C) = *(SVec_80043A8C *)(actor + 0x14);
    count = actor[0xB]++;
    if (count < Weapon_range_get(Player_work, 1)) {
        if (actor[3] >= 0x80) {
            if ((*(s32 *)(actor + 0xBC) | *(s32 *)(actor + 0xC0)) != 0) {
                delta.vx = *(s16 *)(actor + 0xBC) - *(s16 *)(actor + 0x14);
                delta.vy = *(s16 *)(actor + 0xBE) - *(s16 *)(actor + 0x16);
                delta.vz = *(s16 *)(actor + 0xC0) - *(s16 *)(actor + 0x18);
                if ((u32)(delta.vx + 0x687E) > 0xD0FC || (u32)(delta.vy + 0x687E) > 0xD0FC ||
                    (u32)(delta.vz + 0x687E) > 0xD0FC) {
                    delta.vx >>= 2;
                    delta.vy >>= 2;
                    delta.vz >>= 2;
                }
                VectorNormalS(&delta, &normal);
                if (actor[0xB] < 4) {
                    Vec_turn_toward(&turned, &normal, actor + 0xA4, 0x424, 0xF746EA4);
                } else if (actor[0xB] < 9) {
                    Vec_turn_toward(&turned, &normal, actor + 0xA4, 0x8F, 0xFFD813C);
                } else {
                    Vec_turn_toward(&turned, &normal, actor + 0xA4, 0x47, 0xFFF604C);
                    Homing_slot_free(*(s8 *)(actor + 0xD));
                    actor[3] = 0;
                }
                *(SVec_80043A8C *)(actor + 0xA4) = turned;
                speed = Weapon1_shot_speed_tbl[*(s8 *)(Player_work + 0x4FE)];
                *(s16 *)(actor + 0x44) = (turned.vx * speed) >> 4;
                *(s16 *)(actor + 0x46) = (turned.vy * speed) >> 4;
                *(s16 *)(actor + 0x48) = (turned.vz * speed) >> 4;
            } else {
                Homing_slot_free(*(s8 *)(actor + 0xD));
                actor[3] = 0;
            }
        }
        *(s32 *)(actor + 0x1C) += *(s16 *)(actor + 0x44) << 8;
        *(s32 *)(actor + 0x20) += *(s16 *)(actor + 0x46) << 8;
        *(s32 *)(actor + 0x24) += *(s16 *)(actor + 0x48) << 8;
        *(u16 *)(actor + 0x90) = *(u16 *)(actor + 0x14) = *(u16 *)(actor + 0x1E);
        *(u16 *)(actor + 0x92) = *(u16 *)(actor + 0x16) = *(u16 *)(actor + 0x22);
        *(u16 *)(actor + 0x94) = *(u16 *)(actor + 0x18) = *(u16 *)(actor + 0x26);
        *(u16 *)(actor + 0x9A) += 5;
    } else {
        Pl_shot_free(actor);
        if (actor[3] >= 0x80) {
            Homing_slot_free(*(s8 *)(actor + 0xD));
        }
        return;
    }
    Weapon1_shot_hit_add(actor);
}

