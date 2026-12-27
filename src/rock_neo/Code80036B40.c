#include "common.h"

/* Keep these routines in link order. */
/* Puts the loaded area's fog back: far colour, fog distance and the depth shading block.
   No caller found in the C. */
void Fog_restore(void) {
    typedef struct { u8 b[0x28]; } Light_80036B40;
    extern u8 D_800BC818[];
    extern u8 D_800BC819, D_800BC81A;
    extern u16 D_800BC81C;
    extern u8 D_8009A350[];
    void SetFarColor();
    void SetFogNear();

    SetFarColor(D_800BC818[0], D_800BC819, D_800BC81A);
    SetFogNear(D_800BC81C, 0x180);
    *(Light_80036B40 *)D_8009A350 = *(Light_80036B40 *)(D_800BC818 - 0x20);
}

/* Asks for a line of sight check from the player to a target object, unless one for that id is already
   flying. Four checks can run at once. `value` is the target's hit words. */
void Target_sight_queue(s32 id, s32 hitWords) {
    typedef struct { u8 id; u8 pad1[8]; s8 toggle; u8 pad10[10]; } Slot_80036C50;
    typedef struct { s32 v; u8 pad[0x10]; } Value_80036C50;
    extern Slot_80036C50 D_8009A306[];
    extern Value_80036C50 D_8009A310[];
    extern u32 D_80098560;
    u32 i;

    if (D_8009A306[0].id == (id & 0xFF)) {
        return;
    }
    if (D_8009A306[1].id == (id & 0xFF)) {
        return;
    }
    if (D_8009A306[2].id == (id & 0xFF)) {
        return;
    }
    if (D_8009A306[3].id == (id & 0xFF)) {
        return;
    }
    if (D_80098560 < 4) {
        for (i = 0; i < 4; i++) {
            if (D_8009A306[i].id == 0) {
                D_8009A306[i].id = id;
                D_8009A310[i].v = hitWords;
                if (D_8009A306[i].toggle != 0) {
                    D_8009A306[i].toggle = 0;
                } else {
                    D_8009A306[i].toggle = 1;
                }
                D_80098560++;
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
    extern s32 D_800A39F0, D_800A39F4, D_800A39F8;
    extern s32 D_80097D18;
    extern u32 D_80098560;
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
        prev.vx = D_800A39F0;
        prev.vy = D_800A39F4;
        prev.vz = D_800A39F8;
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
        if (Map_move_check(probe, probe, &D_80097D18, 0xFFFF)) {
            goto reset;
        }
        prev.vx += dir.vx >> 1;
        prev.vy += dir.vy >> 1;
        prev.vz += dir.vz >> 1;
        if (Map_move_check(&prev, &prev, &D_80097D18, 0xFFFF)) {
            goto reset;
        }
        if (--probe->timer == 0) {
        reset:
            probe->state = 0;
        release:
            probe->id = 0;
            D_80098560--;
            return 0;
        }
        if ((u16)(probe->pos.vx - there.vx + 100) < 200 && (u16)(probe->pos.vy - there.vy + 100) < 200
            && (u16)(probe->pos.vz - there.vz + 100) < 200) {
            probe->state = 0;
            probe->id = 0;
            D_80098560--;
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
    extern u8 D_800BADB0[];
    extern Light_800371A0 D_800BC7F8, D_8009A350, D_800C0DC0;
    void func_800176DC();
    void SetFarColor();
    void SetFogNear();
#define light ((Light_800371A0 *)settings)

    func_800176DC(blockLooks, D_800BADB0, 8);
    D_800BC7F8 = *light;
    D_8009A350 = D_800BC7F8;
    SetFarColor(light->r, light->g, light->b);
    SetFogNear(light->fogNear, 0x180);
    D_800C0DC0 = *light;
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
    extern s32 D_8009856C, D_80098570, D_80098574, D_80098578;
    extern u8 D_800899E0[][16];
    s32 weapon;
    s32 level;
    s32 i;
    s32 n;

    weapon = *(s8 *)(Player_work + 0x170);
    D_8009856C = 0;
    D_80098570 = 0;
    D_80098574 = 0;
    D_80098578 = 0;
    for (i = 0; i < 0x10; i++) {
        if (Pl_shot_pool[i].flags & 1) {
            n = Pl_shot_pool[i].kind - 0x80;
            if (n < 0x10) {
                ((u8 *)&D_8009856C)[n]++;
            }
        }
    }
    if (weapon == 6) {
        level = *(s8 *)(Player_work + 0x528);
    } else {
        level = *(s8 *)(Player_work + weapon * 8 + 0x4F7);
    }
    if (level >= 4) {
        level = 3;
    }
    return D_800899E0[level][weapon] > ((u8 *)&D_8009856C)[weapon];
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
    u8 *slot;

    weapon = ((Pl_80037594 *)Player_work)->weapon;
    slot = Player_work + weapon * 8;
    *(u16 *)(slot + 0x4FA) = *(u16 *)(Weapon_level_tbl[weapon] + *(s8 *)(slot + 0x4F5) * 8 + 2);
}

