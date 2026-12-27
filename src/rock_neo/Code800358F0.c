#include "common.h"
#include "rock_neo/player_work.h"

/* Keep these routines in link order. */
/* Runs the sight probes, then returns the work record of the nearest target the player has seen (within
   2000 units), or 0; unseen ones are queued for a probe. A new choice is kept for 0x18 frames. */
s32 Target_nearest(PLAYER_WORK *player) {
    typedef struct { s16 vx, vy, vz, pad; } SVec_800358F0;
    typedef struct { SVec_800358F0 pos; u32 attr; } Rec_800358F0;
    typedef struct { u8 b[0x14]; } Slot_800358F0;
    extern Slot_800358F0 Target_sight_probes[];
    extern Rec_800358F0 Hit_list[];
    extern u32 Hit_count;
    extern u8 Target_group_mask, Target_group_mask_1;
    extern s32 Target_chosen_id, Target_hold_timer;
    void Target_sight_step();
    void Target_sight_queue(s32 id, s32 value);
    void *Obj_work_get(s32 id);
    SVec_800358F0 there;
    SVec_800358F0 here;
    u32 i;
    u32 count;
    s32 nearest;
    u32 nearestDist;
    u32 dist;
    u32 side;
    u32 id;
    s32 bits;
    s32 dx;
    s32 dy;
    s32 dz;
    u8 groups;

    for (i = 0; i < 4; i++) {
        Target_sight_step(&Target_sight_probes[i]);
    }
    nearestDist = 0x3D0900;
    nearest = -1;
    side = player->id;
    count = Hit_count;
    if (side != 0) {
        groups = Target_group_mask_1;
    } else {
        groups = Target_group_mask;
    }
    here = *(SVec_800358F0 *)&player->x;
    for (i = 0; i < count; i++) {
        if ((groups << (*(u16 *)&Hit_list[i].pos.pad >> 13)) & 0x80) {
            bits = *(s32 *)((Hit_list[i].attr & 0x7FFFFF) + 4);
            if (!(bits & 0x80) && (id = Hit_list[i].attr >> 24) < 0x80) {
                if (Hit_list[i].pos.pad & 0x600) {
                    there.vx = (Hit_list[i].pos.vx + Hit_list[i + 1].pos.vx) >> 1;
                    there.vy = (Hit_list[i].pos.vy + Hit_list[i + 1].pos.vy) >> 1;
                    there.vz = (Hit_list[i].pos.vz + Hit_list[i + 1].pos.vz) >> 1;
                    i++;
                } else {
                    there = Hit_list[i].pos;
                }
                dx = here.vx - there.vx;
                if ((u32)(dx + 2000) <= 4000) {
                    dy = here.vy - there.vy;
                    if ((u32)(dy + 2000) <= 4000) {
                        dz = here.vz - there.vz;
                        if ((u32)(dz + 2000) <= 4000) {
                            dist = dx * dx + dy * dy + dz * dz;
                            if (dist <= 0x3D0900) {
                                if (!(bits & (side + 1))) {
                                    Target_sight_queue(Hit_list[i].attr >> 24, Hit_list[i].attr & 0x7FFFFF);
                                } else if (dist < nearestDist) {
                                    nearest = i;
                                    nearestDist = dist;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (Target_hold_timer != 0) {
        Target_hold_timer--;
    }
    if (nearest >= 0) {
        id = Hit_list[nearest].attr >> 24;
        if (id < 0x80) {
            if (Target_hold_timer == 0) {
                if (id != Target_chosen_id) {
                    Target_hold_timer = 0x18;
                    Target_chosen_id = id;
                }
                return (s32)Obj_work_get(id);
            }
            if (id == Target_chosen_id) {
                return (s32)Obj_work_get(id);
            }
        }
    }
    return 0;
}

/* Among actors within `range`, returns the one best in line with the object's aim (heading plus the
   turn at 0x116): dot product at least `limit`. A big actor that beats it wins. Or 0. */
void *Target_find_ahead(u8 *self, s32 turn, u32 range, s32 limit) {
    typedef struct { s16 vx, vy, vz, pad; } SVec_80035C90;
    typedef struct { s32 vx, vy, vz, pad; } Vec_80035C90;
    typedef struct { u8 flags; u8 pad1[0x13]; SVec_80035C90 pos; u8 pad1c[0x64]; u32 reach; u8 pad84[0x33C]; } Enemy_80035C90;
    typedef struct { u8 flags; u8 pad1[0x13]; SVec_80035C90 pos; u8 pad1c[0x64]; u32 reach; u8 pad84[0x520]; } Big_80035C90;
    extern Enemy_80035C90 Actor_pool[];
    extern Big_80035C90 Big_actor_pool[];
    s32 rsin();
    s32 rcos();
    void VectorNormalS();
    s32 unused[10];
    SVec_80035C90 here;
    SVec_80035C90 face;
    SVec_80035C90 spare;
    SVec_80035C90 aim;
    SVec_80035C90 toward;
    SVec_80035C90 there;
    SVec_80035C90 target;
    Vec_80035C90 delta;
    void *result;
    s32 best;
    s32 found;
    u32 i;
    s32 dot;
    Enemy_80035C90 *enemy;
    Big_80035C90 *big;

    result = 0;
    best = 0;
    face.vx = -rsin(*(s16 *)(self + 0x56) + *(s16 *)(self + 0x116));
    face.vy = 0;
    found = -1;
    face.vz = -rcos(*(s16 *)(self + 0x56) + *(s16 *)(self + 0x116));
    aim.vx = -rsin(*(s16 *)(self + 0x56) + *(s16 *)(self + 0x116) + turn);
    aim.vy = 0;
    aim.vz = -rcos(*(s16 *)(self + 0x56) + *(s16 *)(self + 0x116) + turn);
    here = *(SVec_80035C90 *)(self + 0x14);
    for (i = 0; i < 0x10; i++) {
        enemy = &Actor_pool[i];
        if (enemy->flags & 3) {
            if (range >= enemy->reach) {
                there = enemy->pos;
                delta.vy = 0;
                delta.vx = there.vx - here.vx;
                delta.vz = there.vz - here.vz;
                VectorNormalS(&delta, &toward);
                if (aim.vx * toward.vx + aim.vz * toward.vz >= 0) {
                    dot = face.vx * toward.vx + face.vz * toward.vz;
                    if (dot >= limit && best < dot) {
                        best = dot;
                        found = i;
                    }
                }
            }
        }
    }
    if (found >= 0) {
        target = Actor_pool[found].pos;
        target.pad = 1;
        result = &Actor_pool[found];
    }
    found = -1;
    for (i = 0; i < 4; i++) {
        big = &Big_actor_pool[i];
        if (big->flags & 3) {
            if (range >= big->reach) {
                there = big->pos;
                delta.vy = 0;
                delta.vx = there.vx - here.vx;
                delta.vz = there.vz - here.vz;
                VectorNormalS(&delta, &toward);
                if (aim.vx * toward.vx + aim.vz * toward.vz >= 0) {
                    dot = face.vx * toward.vx + face.vz * toward.vz;
                    if (dot >= limit && best < dot) {
                        best = dot;
                        found = i;
                    }
                }
            }
        }
    }
    if (found >= 0) {
        target = Big_actor_pool[found].pos;
        target.pad = 1;
        result = &Big_actor_pool[found];
    }
    return result;
}

/* Each frame, stores in every actor, big actor and object of the shot pool at Shot_pool
   (enemy shots and other small things) its squared distance along the ground, height ignored, to each of the two
   player records, or -1 when too far. */
void Obj_player_dist_update(void) {
    typedef struct { s16 vx, vy, vz, pad; } SVec_8003606C;
    typedef struct { u8 flags; u8 pad1[0x13]; SVec_8003606C pos; u8 pad1c[0x5D8]; } Player_8003606C;
    typedef struct { u8 flags; u8 pad1[0x13]; SVec_8003606C pos; u8 pad1c[0x64]; u32 dist[2]; } Body_8003606C;
    extern Player_8003606C Player_work[];
    extern struct { u8 b[0x3C0]; } Actor_pool[];
    extern struct { u8 b[0x5A4]; } Big_actor_pool[];
    extern struct { u8 b[0x10C]; } Shot_pool[];
    SVec_8003606C here;
    SVec_8003606C unused;
    s32 who;
    s32 i;
    s32 dx;
    s32 dz;
    u32 dist;
    Body_8003606C *body;

    for (who = 0; who < 2; who++) {
        here = Player_work[who].pos;
        i = 0;
        do {
            body = (Body_8003606C *)&Actor_pool[i];
            i++;
            if ((body->flags | 1) != 0) {
                dx = (body->pos.vx - here.vx) >> 1;
                dz = (body->pos.vz - here.vz) >> 1;
                dist = dx * dx + dz * dz;
                if (dist > 0x10000000) {
                    body->dist[who] = -1;
                } else {
                    body->dist[who] = dist * 4;
                }
            }
        } while (i < 0x10);
        i = 0;
        do {
            body = (Body_8003606C *)&Big_actor_pool[i];
            i++;
            if ((body->flags | 1) != 0) {
                dx = (body->pos.vx - here.vx) >> 1;
                dz = (body->pos.vz - here.vz) >> 1;
                dist = dx * dx + dz * dz;
                if (dist > 0x10000000) {
                    body->dist[who] = -1;
                } else {
                    body->dist[who] = dist * 4;
                }
            }
        } while (i < 4);
        i = 0;
        do {
            body = (Body_8003606C *)&Shot_pool[i];
            i++;
            if ((body->flags | 1) != 0) {
                dx = (body->pos.vx - here.vx) >> 1;
                dz = (body->pos.vz - here.vz) >> 1;
                dist = dx * dx + dz * dz;
                if (dist > 0x10000000) {
                    body->dist[who] = -1;
                } else {
                    body->dist[who] = dist * 4;
                }
            }
        } while (i < 0x20);
    }
}

/* Returns the work record of an object id (the byte at offset 1 of a record), or 0. The id's high bits
   give the pool: players, player shots, actors, big actors, shots, effects, event works and small
   objects (docs/readability/GLOSSARY.md). */
void *Obj_work_get(s32 id) {
    typedef struct { u8 b[0x5F4]; } Pl_80036294;
    typedef struct { u8 b[0x10C]; } R10C_80036294;
    typedef struct { u8 b[0x3C0]; } R3C0_80036294;
    typedef struct { u8 b[0x5A4]; } R5A4_80036294;
    typedef struct { u8 b[0x48]; } R48_80036294;
    typedef struct { u8 b[0x24]; } R24_80036294;
    typedef struct { u8 b[0x50]; } R50_80036294;
    extern Pl_80036294 Player_work[];
    extern R10C_80036294 Pl_shot_pool[], Shot_pool[];
    extern R3C0_80036294 Actor_pool[];
    extern R5A4_80036294 Big_actor_pool[];
    extern R48_80036294 Effect_pool[];
    extern R24_80036294 Eve_work_pool[];
    extern R50_80036294 Small_obj_pool[];
    s32 Obj_class_from_id();

    switch (Obj_class_from_id(id & 0xFF)) {
    case 0:
        return &Player_work[id & 0xF];
    case 0x10:
        return &Pl_shot_pool[id & 0xF];
    case 0x20:
        return &Actor_pool[id & 0x1F];
    case 0x40:
        return &Big_actor_pool[id & 0x1F];
    case 0x60:
        return &Shot_pool[id & 0x1F];
    case 0x80:
        return &Effect_pool[id & 0x3F];
    case 0xC0:
        return &Eve_work_pool[id & 0x1F];
    case 0xE0:
        return &Small_obj_pool[id & 0x1F];
    default:
        return 0;
    }
}

