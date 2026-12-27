#include "common.h"
#include "rock_neo/part_kinds.h"
#include "rock_neo/player_work.h"

/* Keep these routines in link order. */
/* Puts the loaded area's fog back: far colour, fog distance and the depth shading block.
   No caller found in the C. */
void Fog_restore(void) {
    typedef struct { u8 b[0x28]; } Light_80036B40;
    extern u8 Area_far_color_r[];
    extern u8 Area_far_color_g, Area_far_color_b;
    extern u16 Area_fog_near;
    extern u8 Area_depth_shade[];
    void SetFarColor();
    void SetFogNear();

    SetFarColor(Area_far_color_r[0], Area_far_color_g, Area_far_color_b);
    SetFogNear(Area_fog_near, 0x180);
    *(Light_80036B40 *)Area_depth_shade = *(Light_80036B40 *)(Area_far_color_r - 0x20);
}

/* Asks for a line of sight check from the player to a target object, unless one for that id is already
   flying. Four checks can run at once. `value` is the target's hit words. */
void Target_sight_queue(s32 id, s32 hitWords) {
    typedef struct { u8 id; u8 pad1[8]; s8 toggle; u8 pad10[10]; } Slot_80036C50;
    typedef struct { s32 v; u8 pad[0x10]; } Value_80036C50;
    extern Slot_80036C50 Target_sight_id[];
    extern Value_80036C50 Target_sight_hit_words[];
    extern u32 Target_probe_count;
    u32 i;

    if (Target_sight_id[0].id == (id & 0xFF)) {
        return;
    }
    if (Target_sight_id[1].id == (id & 0xFF)) {
        return;
    }
    if (Target_sight_id[2].id == (id & 0xFF)) {
        return;
    }
    if (Target_sight_id[3].id == (id & 0xFF)) {
        return;
    }
    if (Target_probe_count < 4) {
        for (i = 0; i < 4; i++) {
            if (Target_sight_id[i].id == 0) {
                Target_sight_id[i].id = id;
                Target_sight_hit_words[i].v = hitWords;
                if (Target_sight_id[i].toggle != 0) {
                    Target_sight_id[i].toggle = 0;
                } else {
                    Target_sight_id[i].toggle = 1;
                }
                Target_probe_count++;
                break;
            }
        }
    }
}

/* Runs one of the four player sight probes for a frame. When it reaches its target without hitting
   the map it sets bit 0 of the target's state word (the target can now be picked) and returns 1. */
s32 Target_sight_step(void *slot) {
    typedef struct { s16 vx, vy, vz; } Pos_80036D40;
    typedef struct { s16 vx, vy, vz, pad; } SVec_80036D40;
    typedef struct { s32 vx, vy, vz, pad; } Vec_80036D40;
    typedef struct { u8 pad0[4]; s32 bits; } Owner_80036D40;
    typedef struct { Pos_80036D40 pos; u8 id; u8 state; Pos_80036D40 vel; u8 timer; s8 toggle; Owner_80036D40 *owner; } Probe_80036D40;
    typedef struct { s8 flags; u8 kind; u8 pad2[4]; u8 option; u8 pad7[0xD]; SVec_80036D40 pos; u8 pad1c[0x3A]; s16 heading; u8 pad58[0x28]; u32 dist; } Actor_80036D40;
    extern Actor_80036D40 Player_work;
    extern s32 Camera_eye_x, Camera_eye_y, Camera_eye_z;
    extern s32 Target_sight_map_hit;
    extern u32 Target_probe_count;
    void *Obj_work_get(s32 id);
    s32 Vec_bearing_flags();
    void VectorNormalS();
    void *Vec_turn_toward();
    s32 Map_move_check();
    SVec_80036D40 dir;
    SVec_80036D40 prev;
    SVec_80036D40 there;
    Vec_80036D40 delta;
    Actor_80036D40 *target;
    Actor_80036D40 *player;
#define probe ((Probe_80036D40 *)slot)

    if (probe->id == 0) {
        return 0;
    }
    target = Obj_work_get(probe->id);
    if (target->flags == 0) {
        goto release;
    }
    player = &Player_work;
    if (target->dist > 0x2EFFFFF) {
        goto reset;
    }
    switch (probe->state) {
    case 0:
    default:
        dir.vx = dir.vy = dir.vz = 9;
        prev.vx = Camera_eye_x;
        prev.vy = Camera_eye_y;
        prev.vz = Camera_eye_z;
        if (!(Vec_bearing_flags(&prev, &target->pos, &dir, Player_work.heading) & 2)) {
            return 0;
        }
        if (!(target->option & 0x80) && target->kind < 0x60) {
            return 0;
        }
        probe->state = 1;
        probe->pos.vx = player->pos.vx;
        probe->pos.vy = player->pos.vy - 100;
        probe->pos.vz = player->pos.vz;
        if (probe->toggle != 0) {
            probe->vel.vx = target->pos.vx - probe->pos.vx;
            probe->vel.vy = target->pos.vy - probe->pos.vy;
            probe->vel.vz = target->pos.vz - probe->pos.vz;
            probe->timer = 50;
        } else {
            probe->vel.vx = 0;
            probe->vel.vy = -0x1000;
            probe->vel.vz = 0;
            probe->timer = 15;
        }
        break;
    case 1:
        there = target->pos;
        delta.vx = there.vx - probe->pos.vx;
        if ((u32)(delta.vx + 0x687E) > 0xD0FC) {
            goto reset;
        }
        delta.vy = there.vy - probe->pos.vy;
        if ((u32)(delta.vy + 0x687E) > 0xD0FC) {
            goto reset;
        }
        delta.vz = there.vz - probe->pos.vz;
        if ((u32)(delta.vz + 0x687E) > 0xD0FC) {
            goto reset;
        }
        VectorNormalS(&delta, &prev);
        Vec_turn_toward(&dir, &prev, &probe->vel, 0x424, 0xF746EA4);
        probe->vel.vx = dir.vx;
        probe->vel.vy = dir.vy;
        probe->vel.vz = dir.vz;
        prev.vx = probe->pos.vx;
        prev.vy = probe->pos.vy;
        prev.vz = probe->pos.vz;
        dir.vx = dir.vx * 25 >> 10;
        dir.vy = dir.vy * 25 >> 10;
        dir.vz = dir.vz * 25 >> 10;
        probe->pos.vx = prev.vx + dir.vx;
        probe->pos.vy = prev.vy + dir.vy;
        probe->pos.vz = prev.vz + dir.vz;
        if (Map_move_check(probe, probe, &Target_sight_map_hit, 0xFFFF)) {
            goto reset;
        }
        prev.vx += dir.vx >> 1;
        prev.vy += dir.vy >> 1;
        prev.vz += dir.vz >> 1;
        if (Map_move_check(&prev, &prev, &Target_sight_map_hit, 0xFFFF)) {
            goto reset;
        }
        if (--probe->timer == 0) {
        reset:
            probe->state = 0;
        release:
            probe->id = 0;
            Target_probe_count--;
            return 0;
        }
        if ((u16)(probe->pos.vx - there.vx + 100) < 200 && (u16)(probe->pos.vy - there.vy + 100) < 200
            && (u16)(probe->pos.vz - there.vz + 100) < 200) {
            probe->state = 0;
            probe->id = 0;
            Target_probe_count--;
            probe->owner->bits |= 1;
            return 1;
        }
        break;
    }
    return 0;
#undef probe
}

/* Loads an area's look: 32 block looks (8 bytes each), then 0x28 bytes of depth shading (a palette
   choice per depth slice, far colour, mode byte and fog distance). */
void Area_look_load(u8 *blockLooks, u8 *settings) {
    typedef struct { s16 m[16]; u8 r, g, b, mode; u16 fogNear; u16 pad26; } Light_800371A0;
    extern u8 Map_block_look_tbl[];
    extern Light_800371A0 Area_depth_shading, Area_depth_shade, Draw_depth_shade_tbl;
    void func_800176DC();
    void SetFarColor();
    void SetFogNear();
#define light ((Light_800371A0 *)settings)

    func_800176DC(blockLooks, Map_block_look_tbl, 8);
    Area_depth_shading = *light;
    Area_depth_shade = Area_depth_shading;
    SetFarColor(light->r, light->g, light->b);
    SetFogNear(light->fogNear, 0x180);
    Draw_depth_shade_tbl = *light;
    *(u8 *)0x1F800078 = light->mode;
#undef light
}

/* Counts the live shots of each weapon and returns whether the weapon at 0x170 is still under its
   limit, which depends on one of its upgrade levels. */
s32 Shot_weapon_ready(void) {
    typedef struct { s32 w[4]; } Counts_80037440;
    typedef struct { u8 flags; u8 pad1; u8 kind; u8 pad3[0x109]; } Shot_80037440;
    extern u8 Player_work[];
    extern Shot_80037440 Pl_shot_pool[];
    extern s32 Shot_live_count_tbl, Shot_live_count_4_tbl, Shot_live_count_8_tbl, Shot_live_count_12_tbl;
    extern u8 Weapon_shot_limit_tbl[][16];
    s32 weapon;
    s32 level;
    s32 i;
    s32 n;

    weapon = ((PLAYER_WORK *)Player_work)->weapon_right_no;
    Shot_live_count_tbl = 0;
    Shot_live_count_4_tbl = 0;
    Shot_live_count_8_tbl = 0;
    Shot_live_count_12_tbl = 0;
    for (i = 0; i < 0x10; i++) {
        if (Pl_shot_pool[i].flags & 1) {
            n = Pl_shot_pool[i].kind - 0x80;
            if (n < 0x10) {
                ((u8 *)&Shot_live_count_tbl)[n]++;
            }
        }
    }
    if (weapon == 6) {
        level = ((PLAYER_ARMS *)Player_work)->weapon6_special_level;
    } else {
        level = *(s8 *)(Player_work + weapon * 8 + 0x4F7);
    }
    if (level >= 4) {
        level = 3;
    }
    return Weapon_shot_limit_tbl[level][weapon] > ((u8 *)&Shot_live_count_tbl)[weapon];
}

/* Sets the five part levels of all sixteen weapon slots to 0 (attack, bullet, distance, repeat and
   special, bytes 0 to 4) and fills each one's ammo from the first row of its level table. Which weapons
   are owned is not here: story flags 0x4C0 on hold that. */
void Weapon_slots_reset(u8 *actor) {
    typedef struct { u8 attack_level; s8 bullet_level; u8 dist_repeat_special[3]; u8 pad5; u16 ammo; } Slot_80037534;
    typedef struct { u16 unk0; u16 ammo; u16 unk4[2]; } Level_80037534;
    extern u8 *Weapon_level_tbl[];
    Slot_80037534 *slot = (Slot_80037534 *)(actor + 0x4F4);
    s32 i;

    for (i = 0; i < 0x10; i++, slot++) {
        slot->attack_level = 0;
        slot->bullet_level = 0;
        slot->dist_repeat_special[0] = 0;
        slot->dist_repeat_special[1] = 0;
        slot->dist_repeat_special[2] = 0;
        slot->ammo = ((Level_80037534 *)Weapon_level_tbl[i])[slot->bullet_level].ammo;
    }
}

/* Refills the ammo of the weapon whose number is at player 0x172, from its bullet level's row. The
   support programs call it on a weapon change and after a part level is bought, and the player setup after loading a save. */
void Weapon_ammo_refill(void) {
    typedef struct { u8 pad[0x172]; s8 weapon; } Pl_80037594;
    extern u8 Player_work[];
    extern u8 *Weapon_level_tbl[];
    s32 weapon;
    PLAYER_WEAPON_ROW *slot;

    weapon = ((Pl_80037594 *)Player_work)->weapon;
    slot = Player_work + weapon * 8;
    slot->ammo = *(u16 *)(Weapon_level_tbl[weapon] + slot->bullet_level * 8 + 2);
}

