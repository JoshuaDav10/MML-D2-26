#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* Enemy sight check, called each frame: flies an unseen homing probe from the enemy's eye to the
   player, stopped by the map. Returns 1 when it arrives, and keeps returning 1 while the player stays
   in front of `heading` (with a short grace time). */
s32 Sight_probe_check_heading(void *probeMem, void *actorMem, s16 heading) {
    typedef struct { s16 vx, vy, vz; } Pos_800364B0;
    typedef struct { s16 vx, vy, vz, pad; } SVec_800364B0;
    typedef struct { s32 vx, vy, vz, pad; } Vec_800364B0;
    typedef struct { Pos_800364B0 pos; u8 kind; u8 state; Pos_800364B0 vel; u8 timer; s8 height; } Probe_800364B0;
    typedef struct { u8 pad0[0x14]; SVec_800364B0 pos; u8 pad1c[0x64]; u32 dist; } Actor_800364B0;
    typedef struct { u8 life, hold, range, pad; } Kind_800364B0;
    extern Kind_800364B0 Sight_probe_table[];
    extern s32 Sight_probe_map_hit;
    extern Actor_800364B0 Player_work;
    u32 Obj_bearing_flags_heading();
    void VectorNormalS();
    void *Vec_turn_toward();
    s32 Map_move_check();
    void Hud_alert_mark_once();
    s32 Pl_camouflage_time_get();
    void Sound_call();
    SVec_800364B0 dir;
    SVec_800364B0 prev;
    SVec_800364B0 there;
    Vec_800364B0 delta;
#define probe ((Probe_800364B0 *)probeMem)
#define actor ((Actor_800364B0 *)actorMem)

    if (actor->dist >= Sight_probe_table[probe->kind].range << 20) {
    reset:
        probe->state = 0;
        return 0;
    }
    switch (probe->state) {
    case 0:
    default:
        dir.vx = dir.vy = dir.vz = 0;
        if (Obj_bearing_flags_heading(actor, &Player_work, &dir, &delta, heading) & 0x10) {
            return 0;
        }
        probe->state = 1;
        probe->pos.vx = actor->pos.vx;
        probe->pos.vy = actor->pos.vy + (probe->height << 4);
        probe->pos.vz = actor->pos.vz;
        probe->vel.vx = Player_work.pos.vx - probe->pos.vx;
        probe->vel.vy = Player_work.pos.vy - probe->pos.vy;
        probe->vel.vz = Player_work.pos.vz - probe->pos.vz;
        probe->timer = Sight_probe_table[probe->kind].life;
        break;
    case 1:
        there = Player_work.pos;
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
        Vec_turn_toward(&dir, &prev, &probe->vel, 0x165, 0xFF069DA);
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
        if (Map_move_check(probe, probe, &Sight_probe_map_hit, 0xFFFF)) {
            goto reset;
        }
        prev.vx += dir.vx >> 1;
        prev.vy += dir.vy >> 1;
        prev.vz += dir.vz >> 1;
        if (Map_move_check(&prev, &prev, &Sight_probe_map_hit, 0xFFFF)) {
            goto reset;
        }
        if (--probe->timer == 0) {
            goto reset;
        }
        if ((u16)(probe->pos.vx - there.vx + 100) < 200 && (u16)(probe->pos.vy - there.vy + 100) < 200
            && (u16)(probe->pos.vz - there.vz + 100) < 200) {
            if (*(u8 *)0x1F800075 == 2) {
                Sound_call(0x9C, 0, 0);
            }
            probe->state = 2;
            probe->timer = Sight_probe_table[probe->kind].hold;
            return Pl_camouflage_time_get() <= 0;
        }
        break;
    case 2:
        if (Pl_camouflage_time_get() > 0) {
            probe->timer = 0;
            probe->state = 0;
            return 0;
        }
        Hud_alert_mark_once();
        dir.vx = dir.vy = dir.vz = 9;
        if (Obj_bearing_flags_heading(actor, &Player_work, &dir, &delta, heading) & 0x10) {
            if (--probe->timer == 0) {
            goto reset;
        }
            return 1;
        }
        probe->timer = Sight_probe_table[probe->kind].hold;
        return 1;
    }
    return 0;
#undef probe
#undef actor
}

M2C_UNK SetFogNear(u16, M2C_UNK);
extern u16 Area_fog_near;

/* World scale 1: coordinates are drawn unshifted, with draw limits of 0xE00 and the area's own fog
   distance. */
void Draw_scale_1(void) {
    *(s8 *)0x1F800074 = 0;
    *(s16 *)0x1F800006 = 0xE00;
    *(s16 *)0x1F800076 = 0xE00;
    SetFogNear(Area_fog_near, 0x180);
}

/* World scale 2: the renderer doubles coordinates (0x1F800074 is the shift), with draw limits of
   0x680 and the fog distance doubled, unless that would reach 0x3333. */
void Draw_scale_2(void) {
    s32 near;

    *(u8 *)0x1F800074 = 1;
    *(u16 *)0x1F800006 = 0x680;
    *(u16 *)0x1F800076 = 0x680;
    near = Area_fog_near * 2;
    if ((u32)near >= 0x3333) {
        near = Area_fog_near;
    }
    ((void (*)(s32, s32))SetFogNear)(near, 0x180);
}

/* World scale 4: as scale 2, with draw limits of 0x300 and the fog distance times 4. */
void Draw_scale_4(void) {
    s32 near;

    *(u8 *)0x1F800074 = 2;
    *(u16 *)0x1F800006 = 0x300;
    *(u16 *)0x1F800076 = 0x300;
    near = Area_fog_near * 4;
    if ((u32)near >= 0x3333) {
        near = Area_fog_near;
    }
    ((void (*)(s32, s32))SetFogNear)(near, 0x180);
}

