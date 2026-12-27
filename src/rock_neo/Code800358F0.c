#include "common.h"

/* Keep these routines in link order. */
/* Runs the sight probes, then returns the work record of the nearest target the player has seen (within
   2000 units), or 0; unseen ones are queued for a probe. A new choice is kept for 0x18 frames. */
s32 func_800358F0(u8 *player) {
    typedef struct { s16 vx, vy, vz, pad; } SVec_800358F0;
    typedef struct { SVec_800358F0 pos; u32 attr; } Rec_800358F0;
    typedef struct { u8 b[0x14]; } Slot_800358F0;
    extern Slot_800358F0 D_8009A300[];
    extern Rec_800358F0 D_800A2F48[];
    extern u32 D_800988E0;
    extern u8 D_80097D02, D_80097D03;
    extern s32 D_80098564, D_80098568;
    void func_80036D40();
    void func_80036C50(s32 id, s32 value);
    void *func_80036294(s32 id);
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
        func_80036D40(&D_8009A300[i]);
    }
    nearestDist = 0x3D0900;
    nearest = -1;
    side = player[1];
    count = D_800988E0;
    if (side != 0) {
        groups = D_80097D03;
    } else {
        groups = D_80097D02;
    }
    here = *(SVec_800358F0 *)(player + 0x14);
    for (i = 0; i < count; i++) {
        if ((groups << (*(u16 *)&D_800A2F48[i].pos.pad >> 13)) & 0x80) {
            bits = *(s32 *)((D_800A2F48[i].attr & 0x7FFFFF) + 4);
            if (!(bits & 0x80) && (id = D_800A2F48[i].attr >> 24) < 0x80) {
                if (D_800A2F48[i].pos.pad & 0x600) {
                    there.vx = (D_800A2F48[i].pos.vx + D_800A2F48[i + 1].pos.vx) >> 1;
                    there.vy = (D_800A2F48[i].pos.vy + D_800A2F48[i + 1].pos.vy) >> 1;
                    there.vz = (D_800A2F48[i].pos.vz + D_800A2F48[i + 1].pos.vz) >> 1;
                    i++;
                } else {
                    there = D_800A2F48[i].pos;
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
                                    func_80036C50(D_800A2F48[i].attr >> 24, D_800A2F48[i].attr & 0x7FFFFF);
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
    if (D_80098568 != 0) {
        D_80098568--;
    }
    if (nearest >= 0) {
        id = D_800A2F48[nearest].attr >> 24;
        if (id < 0x80) {
            if (D_80098568 == 0) {
                if (id != D_80098564) {
                    D_80098568 = 0x18;
                    D_80098564 = id;
                }
                return (s32)func_80036294(id);
            }
            if (id == D_80098564) {
                return (s32)func_80036294(id);
            }
        }
    }
    return 0;
}

/* Among actors within `range`, returns the one best in line with the object's aim (heading plus the
   turn at 0x116): dot product at least `limit`. A big actor that beats it wins. Or 0. */
void *func_80035C90(u8 *self, s32 turn, u32 range, s32 limit) {
    typedef struct { s16 vx, vy, vz, pad; } SVec_80035C90;
    typedef struct { s32 vx, vy, vz, pad; } Vec_80035C90;
    typedef struct { u8 flags; u8 pad1[0x13]; SVec_80035C90 pos; u8 pad1c[0x64]; u32 reach; u8 pad84[0x33C]; } Enemy_80035C90;
    typedef struct { u8 flags; u8 pad1[0x13]; SVec_80035C90 pos; u8 pad1c[0x64]; u32 reach; u8 pad84[0x520]; } Big_80035C90;
    extern Enemy_80035C90 D_8009F108[];
    extern Big_80035C90 D_800C3580[];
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
        enemy = &D_8009F108[i];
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
        target = D_8009F108[found].pos;
        target.pad = 1;
        result = &D_8009F108[found];
    }
    found = -1;
    for (i = 0; i < 4; i++) {
        big = &D_800C3580[i];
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
        target = D_800C3580[found].pos;
        target.pad = 1;
        result = &D_800C3580[found];
    }
    return result;
}

/* Each frame, stores in every actor, big actor and object of the shot pool at D_8009CF88
   (enemy shots and other small things) its squared distance along the ground, height ignored, to each of the two
   player records, or -1 when too far. */
void func_8003606C(void) {
    typedef struct { s16 vx, vy, vz, pad; } SVec_8003606C;
    typedef struct { u8 flags; u8 pad1[0x13]; SVec_8003606C pos; u8 pad1c[0x5D8]; } Player_8003606C;
    typedef struct { u8 flags; u8 pad1[0x13]; SVec_8003606C pos; u8 pad1c[0x64]; u32 dist[2]; } Body_8003606C;
    extern Player_8003606C Player_work[];
    extern struct { u8 b[0x3C0]; } D_8009F108[];
    extern struct { u8 b[0x5A4]; } D_800C3580[];
    extern struct { u8 b[0x10C]; } D_8009CF88[];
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
            body = (Body_8003606C *)&D_8009F108[i];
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
            body = (Body_8003606C *)&D_800C3580[i];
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
            body = (Body_8003606C *)&D_8009CF88[i];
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
void *func_80036294(s32 id) {
    typedef struct { u8 b[0x5F4]; } Pl_80036294;
    typedef struct { u8 b[0x10C]; } R10C_80036294;
    typedef struct { u8 b[0x3C0]; } R3C0_80036294;
    typedef struct { u8 b[0x5A4]; } R5A4_80036294;
    typedef struct { u8 b[0x48]; } R48_80036294;
    typedef struct { u8 b[0x24]; } R24_80036294;
    typedef struct { u8 b[0x50]; } R50_80036294;
    extern Pl_80036294 Player_work[];
    extern R10C_80036294 D_800BFB20[], D_8009CF88[];
    extern R3C0_80036294 D_8009F108[];
    extern R5A4_80036294 D_800C3580[];
    extern R48_80036294 D_800A3B40[];
    extern R24_80036294 D_800A2D08[];
    extern R50_80036294 D_800BF118[];
    s32 func_8002FE74();

    switch (func_8002FE74(id & 0xFF)) {
    case 0:
        return &Player_work[id & 0xF];
    case 0x10:
        return &D_800BFB20[id & 0xF];
    case 0x20:
        return &D_8009F108[id & 0x1F];
    case 0x40:
        return &D_800C3580[id & 0x1F];
    case 0x60:
        return &D_8009CF88[id & 0x1F];
    case 0x80:
        return &D_800A3B40[id & 0x3F];
    case 0xC0:
        return &D_800A2D08[id & 0x1F];
    case 0xE0:
        return &D_800BF118[id & 0x1F];
    default:
        return 0;
    }
}

