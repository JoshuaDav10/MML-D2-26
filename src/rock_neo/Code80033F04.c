#include "common.h"
#include "memory_map.h"
#include "rock_neo/part_kinds.h"

/* Keep these routines in link order. */
/* Turns the direction `vel` toward `wanted` by at most one step, given as its sine (4096 is 1) and its
   cosine (scaled by 2^28). Writes `wanted` itself to `out` when it is already within the step. */
void *Vec_turn_toward(void *out, void *wanted, void *vel, s32 turnSin, s32 turnCos) {
    typedef struct { s16 vx, vy, vz, pad; } SVec_80033F04;
    typedef struct { s32 vx, vy, vz, pad; } Vec_80033F04;
    typedef struct { s16 m[3][3]; s32 t[3]; } Matrix_80033F04;
    void OuterProduct12();
    void ApplyMatrix();
    void VectorNormalS();
    typedef struct { s16 v; } H_80033F04;
    typedef struct { s32 v; } TURN_COORD;
    extern H_80033F04 Vec_turn_matrix_00, Vec_turn_matrix_01, Vec_turn_matrix_02, Vec_turn_matrix_10, Vec_turn_matrix_11, Vec_turn_matrix_12, Vec_turn_matrix_20, Vec_turn_matrix_21, Vec_turn_matrix_22, Vec_turn_left_x, Vec_turn_left_y;
    extern H_80033F04 Vec_turn_left_z, Vec_turn_right_x, Vec_turn_right_y, Vec_turn_right_z;
    extern TURN_COORD Vec_turn_from_x, Vec_turn_from_y, Vec_turn_from_z, Vec_turn_to_x, Vec_turn_to_y, Vec_turn_to_z, Vec_turn_normal_x, Vec_turn_normal_y, Vec_turn_normal_z, Vec_turn_side_x, Vec_turn_side_y, Vec_turn_side_z;
    SVec_80033F04 *v = wanted;
    SVec_80033F04 *n = vel;
    s32 dot;

    if ((v->vx * n->vx + v->vy * n->vy + v->vz * n->vz) * 16 >= turnCos) {
        *(SVec_80033F04 *)out = *v;
    } else {
        Vec_turn_matrix_02.v = n->vx;
        Vec_turn_matrix_12.v = n->vy;
        Vec_turn_matrix_22.v = n->vz;
        Vec_turn_from_x.v = v->vx;
        Vec_turn_from_y.v = v->vy;
        Vec_turn_from_z.v = v->vz;
        /* Kept on one line: a line record between a load and its store hides the pause between them
           from the assembler step (tools/gprel.py). */
        Vec_turn_to_x.v = n->vx; Vec_turn_to_y.v = n->vy; Vec_turn_to_z.v = n->vz; OuterProduct12((Vec_80033F04 *)&Vec_turn_from_x, (Vec_80033F04 *)&Vec_turn_to_x, (Vec_80033F04 *)&Vec_turn_normal_x);
        OuterProduct12((Vec_80033F04 *)&Vec_turn_to_x, (Vec_80033F04 *)&Vec_turn_normal_x, (Vec_80033F04 *)&Vec_turn_side_x);
        Vec_turn_left_x.v = turnSin;
        Vec_turn_right_x.v = -turnSin;
        Vec_turn_left_y.v = Vec_turn_right_y.v = 0;
        Vec_turn_left_z.v = Vec_turn_right_z.v = (u32)turnCos >> 16;
        Vec_turn_matrix_01.v = Vec_turn_normal_x.v;
        Vec_turn_matrix_11.v = Vec_turn_normal_y.v;
        Vec_turn_matrix_21.v = Vec_turn_normal_z.v;
        Vec_turn_matrix_00.v = Vec_turn_side_x.v;
        Vec_turn_matrix_10.v = Vec_turn_side_y.v;
        Vec_turn_matrix_20.v = Vec_turn_side_z.v;
        ApplyMatrix(&Vec_turn_matrix_00, &Vec_turn_left_x, (Vec_80033F04 *)&Vec_turn_from_x);
        dot = v->vx * Vec_turn_from_x.v + v->vy * Vec_turn_from_y.v + v->vz * Vec_turn_from_z.v;
        ApplyMatrix(&Vec_turn_matrix_00, &Vec_turn_right_x, (Vec_80033F04 *)&Vec_turn_to_x);
        if (v->vx * Vec_turn_to_x.v + v->vy * Vec_turn_to_y.v + v->vz * Vec_turn_to_z.v >= dot) {
            VectorNormalS(&Vec_turn_to_x, &Vec_turn_left_x);
        } else {
            VectorNormalS(&Vec_turn_from_x, &Vec_turn_left_x);
        }
        *(SVec_80033F04 *)out = *(SVec_80033F04 *)&Vec_turn_left_x;
    }
    return out;
}

/* Adds this frame's hit sphere. `owner` is the adder's two hit words (hits received, then state bits),
   `attack` is what it does to whatever it touches. Returns 0 when the 64-entry list is full.
   Homing shots listed in the owner's bits get `pos` as their aim point. */
s32 Hit_sphere_add(void *pos, u32 radius, s32 sweep, s32 group, s32 id, void *owner, s32 attack, s32 flags, s32 state) {
    typedef struct { s16 vx, vy, vz, pad; } SVec_800341BC;
    typedef struct { SVec_800341BC pos; s32 attr; } Rec_800341BC;
    extern u32 Hit_count;
    extern s32 Homing_slots_used;
    extern Rec_800341BC Hit_list[];
    extern s32 Hit_attack[];
    extern u8 *Homing_shot_tbl[];
    u32 mask;
    u32 count;
    u32 i;
    Rec_800341BC *rec;

    count = Hit_count;
    if (count >= 0x40) {
        return 0;
    }
    rec = &Hit_list[count];
    rec->pos = *(SVec_800341BC *)pos;
    rec->pos.pad = (radius >> 2) | sweep | group;
    rec->attr = (id << 24) | ((s32)owner & 0x7FFFFF) | flags;
    Hit_attack[count] = attack;
    i = *(u32 *)((u8 *)owner + 4);
    mask = i & Homing_slots_used;
    Hit_count++;
    if (mask & 0x80) {
        mask &= ~0xFF;
    }
    *(s32 *)((u8 *)owner + 4) = mask | state;
    if (mask != 0) {
        for (i = 0; i < 0x18; i++) {
            if (mask > 0x7FFFFFFF) {
                *(SVec_800341BC *)&((HOMING_SHOT *)Homing_shot_tbl[i])->target_point[0] = *(SVec_800341BC *)pos;
            }
            mask <<= 1;
        }
    }
    return 1;
}

/* Adds a hit capsule: two spheres, one at each end, in consecutive entries of the hit list (`sweep`
   tells the hit pass to join them). Homing shots on the owner aim at the midpoint. */
s32 Hit_capsule_add(void *pos, u32 radius, void *pos2, u32 radius2, s32 sweep, s32 group, s32 id, void *owner, s32 attack, s32 flags, s32 state) {
    typedef struct { s16 vx, vy, vz, pad; } SVec_8003430C;
    typedef struct { SVec_8003430C pos; s32 attr; } Rec_8003430C;
    extern u32 Hit_count;
    extern s32 Homing_slots_used;
    extern Rec_8003430C Hit_list[];
    extern s32 Hit_attack[];
    extern u8 *Homing_shot_tbl[];
    SVec_8003430C mid;
    u32 count;
    u32 mask;
    u32 i;
    Rec_8003430C *rec;

    count = Hit_count;
    if (count >= 0x3F) {
        return 0;
    }
    rec = &Hit_list[count];
    rec->pos = *(SVec_8003430C *)pos;
    rec->pos.pad = (radius >> 2) | sweep | group;
    rec->attr = (id << 24) | ((s32)owner & 0x7FFFFF) | flags;
    Hit_attack[count] = attack;
    count++;
    rec = &Hit_list[count];
    rec->pos = *(SVec_8003430C *)pos2;
    rec->pos.pad = (radius2 >> 2) | sweep | group;
    rec->attr = (id << 24) | ((s32)owner & 0x7FFFFF) | flags;
    Hit_attack[count] = attack;
    i = *(u32 *)((u8 *)owner + 4);
    mask = i & Homing_slots_used;
    Hit_count += 2;
    *(s32 *)((u8 *)owner + 4) = mask | state;
    if (mask != 0) {
        for (i = 0; i < 0x18; i++) {
            if (mask > 0x7FFFFFFF) {
                mid.vx = (((SVec_8003430C *)pos)->vx + ((SVec_8003430C *)pos2)->vx) >> 1;
                mid.vy = (((SVec_8003430C *)pos)->vy + ((SVec_8003430C *)pos2)->vy) >> 1;
                mid.vz = (((SVec_8003430C *)pos)->vz + ((SVec_8003430C *)pos2)->vz) >> 1;
                *(SVec_8003430C *)&((HOMING_SHOT *)Homing_shot_tbl[i])->target_point[0] = mid;
            }
            mask <<= 1;
        }
    }
    return 1;
}

/* The frame's hit pass: first fires requested shots and picks the player's nearest target, then tests every
   pair of hit spheres whose groups and object ids allow it, and empties the list. */
void Hit_run(void) {
    typedef struct { s16 vx, vy, vz; u16 pad; } SVec_8003450C;
    typedef struct { SVec_8003450C pos; s32 attr; } Rec_8003450C;
    extern u32 Hit_count;
    extern s32 Target_current;
    extern u8 Hit_group_pair_tbl[];
    extern Rec_8003450C Hit_list[];
    extern u8 Hit_list_group[];
    extern u8 Player_work[];
    s32 VSync();
    void Shot_fire_update();
    s32 Target_nearest();
    void Hit_pair_check();
    u32 i;
    u32 j;
    u32 n;
    u32 group;

    *(s32 *)(MEM_DRAW_TIMES + 0x18) = VSync(1);
    Shot_fire_update();
    Target_current = Target_nearest(Player_work);
    group = 0xFF000000;
    n = Hit_count;
    Hit_count = 0;
    if (n >= 2) {
        *(s32 *)(MEM_DRAW_TIMES + 0x28) = (u16)(VSync(1) - *(s32 *)(MEM_DRAW_TIMES + 0x18));
        for (i = 0; i < n - 1; i++) {
            for (j = i + 1; j < n; j++) {
                if ((Hit_group_pair_tbl[*(u16 *)(Hit_list_group + i * 12) >> 13] << (*(u16 *)(Hit_list_group + j * 12) >> 13)) & 0x80) {
                    if ((Hit_list[i].attr ^ Hit_list[j].attr) & group) {
                        Hit_pair_check(&i, &j);
                    }
                }
            }
        }
        *(s32 *)(MEM_DRAW_TIMES + 0x2C) = (u16)(VSync(1) - *(s32 *)(MEM_DRAW_TIMES + 0x18));
    }
}

/* Tests two hit entries, stepping along capsules in eighths. When they touch, each owner gets the
   other's attack flags and damage, and the contact point if it asked for one (flag 0x800000). */
void Hit_pair_check(s32 *first, s32 *second) {
    typedef struct { s16 vx, vy, vz, pad; } SVec_800346AC;
    typedef struct { SVec_800346AC pos; s32 attr; } Rec_800346AC;
    typedef struct { s32 hits; s32 bits; s16 x, y, z, moving; } Owner_800346AC;
    extern Rec_800346AC Hit_list[];
    extern s32 Hit_attack[];
    SVec_800346AC a;
    SVec_800346AC aEnd;
    SVec_800346AC b;
    SVec_800346AC bEnd;
    s32 aStep;
    s32 bStep;
    u32 aPaired;
    u32 bPaired;
    s32 aRadius;
    s32 bRadius;
    s32 i;
    s32 j;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 radius;
    s32 attr;
    s32 extra;
    s32 firstGroups;
    s32 secondGroups;
    s32 hits;
    Owner_800346AC *owner;

    a = Hit_list[*first].pos;
    b = Hit_list[*second].pos;
    aRadius = a.pad & 0x1FF;
    bRadius = b.pad & 0x1FF;
    /* i and hits first hold the reach of the two spheres and twice that reach. */
    i = (bRadius + aRadius) * 4;
    hits = (u16)i * 2;
    aRadius <<= 2;
    bRadius <<= 2;
    aPaired = (u32)(a.pad & 0x600) >> 9;
    a.pad = aRadius;
    bPaired = (u32)(b.pad & 0x600) >> 9;
    b.pad = bRadius;
    if ((u32)(a.vx - b.vx + i) > (u32)hits || (u32)(a.vy - b.vy + i) > (u32)hits
        || (u32)(a.vz - b.vz + i) > (u32)hits) {
        do { /* no effect at run time: raises the use counts that pick the registers */
            if (aPaired != 0) {
                (*first)++;
            }
        } while (0);
        if (bPaired != 0) {
            (*second)++;
        }
        return;
    }
    bStep = 9;
    aStep = 9;
    if (aPaired != 0) {
        aEnd.vx = Hit_list[*first + 1].pos.vx;
        aEnd.vy = Hit_list[*first + 1].pos.vy;
        aEnd.vz = Hit_list[*first + 1].pos.vz;
        aEnd.pad = (Hit_list[*first + 1].pos.pad & 0x1FF) * 4;
        aStep = 8 >> aPaired;
        (*first)++;
    }
    if (bPaired != 0) {
        bEnd.vx = Hit_list[*second + 1].pos.vx;
        bEnd.vy = Hit_list[*second + 1].pos.vy;
        bEnd.vz = Hit_list[*second + 1].pos.vz;
        bEnd.pad = (Hit_list[*second + 1].pos.pad & 0x1FF) * 4;
        bStep = 8 >> bPaired;
        (*second)++;
    }
    for (i = 0; i < 9; i += aStep) {
        for (j = 0; j < 9; j += bStep) {
            dx = ((a.vx * (8 - i) + aEnd.vx * i) - (b.vx * (8 - j) + bEnd.vx * j)) / 8;
            dy = ((a.vy * (8 - i) + aEnd.vy * i) - (b.vy * (8 - j) + bEnd.vy * j)) / 8;
            dz = ((a.vz * (8 - i) + aEnd.vz * i) - (b.vz * (8 - j) + bEnd.vz * j)) / 8;
            radius = (a.pad * (8 - i) + aEnd.pad * i + b.pad * (8 - j) + bEnd.pad * j) / 8;
            if (dx * dx + dy * dy + dz * dz <= radius * radius) {
                attr = Hit_list[*first].attr;
                extra = Hit_attack[*second];
                firstGroups = Hit_attack[*first];
                owner = (Owner_800346AC *)(attr & 0x7FFFFF);
                hits = owner->hits;
                hits |= extra & 0xFF000000;
                if ((s32)((firstGroups & 0xFF0000) << ((*(u16 *)&Hit_list[*second].pos.pad >> 13) + 8)) >= 0) {
                    hits += extra & 0xFFFF;
                }
                owner->hits = hits;
                if (attr & 0x800000) {
                    dx = b.vx - bEnd.vx;
                    dy = b.vy - bEnd.vy;
                    dz = b.vz - bEnd.vz;
                    do { /* no effect at run time, as above */
                    if (bPaired == 0) {
                        owner->x = (b.vx * (8 - j) + bEnd.vx * j) / 8;
                        owner->y = (b.vy * (8 - j) + bEnd.vy * j) / 8;
                        owner->z = (b.vz * (8 - j) + bEnd.vz * j) / 8;
                        owner->moving = 1;
                    } else {
                        owner->x = dx;
                        owner->y = dy;
                        owner->z = dz;
                        owner->moving = 0;
                    }
                    } while (0);
                }
                attr = Hit_list[*second].attr;
                extra = Hit_attack[*first];
                secondGroups = Hit_attack[*second];
                owner = (Owner_800346AC *)(attr & 0x7FFFFF);
                hits = owner->hits;
                hits |= extra & 0xFF000000;
                if ((s32)((secondGroups & 0xFF0000) << ((*(u16 *)&Hit_list[*first].pos.pad >> 13) + 8)) >= 0) {
                    hits += extra & 0xFFFF;
                }
                owner->hits = hits;
                if (attr & 0x800000) {
                    dx = a.vx - aEnd.vx;
                    dy = a.vy - aEnd.vy;
                    dz = a.vz - aEnd.vz;
                    if (aPaired == 0) {
                        owner->x = (a.vx * (8 - j) + aEnd.vx * j) / 8;
                        owner->y = (a.vy * (8 - j) + aEnd.vy * j) / 8;
                        owner->z = (a.vz * (8 - j) + aEnd.vz * j) / 8;
                        owner->moving = 1;
                    } else {
                        owner->x = dx;
                        owner->y = dy;
                        owner->z = dz;
                        owner->moving = 0;
                    }
                }
                return;
            }
        }
    }
}

/* The PS1 geometry unit, written as the SDK's inline macros do. */
#ifndef gte_SetRotMatrix
#define gte_SetRotMatrix(m)                                                    \
    __asm__ volatile("lw $12, 0(%0)\n"                                         \
                     "lw $13, 4(%0)\n"                                         \
                     "ctc2 $12, $0\n"                                          \
                     "ctc2 $13, $1\n"                                          \
                     "lw $12, 8(%0)\n"                                         \
                     "lw $13, 12(%0)\n"                                        \
                     "lw $14, 16(%0)\n"                                        \
                     "ctc2 $12, $2\n"                                          \
                     "ctc2 $13, $3\n"                                          \
                     "ctc2 $14, $4"                                            \
                     : : "r"(m) : "$12", "$13", "$14")
#endif
#ifndef gte_SetTransMatrix
#define gte_SetTransMatrix(m)                                                  \
    __asm__ volatile("lw $12, 20(%0)\n"                                        \
                     "lw $13, 24(%0)\n"                                        \
                     "ctc2 $12, $5\n"                                          \
                     "lw $14, 28(%0)\n"                                        \
                     "ctc2 $13, $6\n"                                          \
                     "ctc2 $14, $7"                                            \
                     : : "r"(m) : "$12", "$13", "$14")
#endif
#ifndef gte_ldv0
#define gte_ldv0(v) __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)" : : "r"(v))
#endif
#ifndef gte_rtps
#define gte_rtps() __asm__ volatile("nop\nnop\n.word 0x4A180001")
#endif
#ifndef gte_stsxy
#define gte_stsxy(p) __asm__ volatile("swc2 $14, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_stszotz
#define gte_stszotz(p)                                                         \
    __asm__ volatile("mfc2 $12, $19\nnop\nsra $12, $12, 2\nsw $12, 0(%0)"      \
                     : : "r"(p) : "$12", "memory")
#endif

#define ABS_80034EB8(x) ((x) < 0 ? -(x) : (x))
/* For each weapon the player has asked to fire, picks the queued hit sphere in that weapon's screen
   window that is nearest the middle column, and spawns the shot locked onto it (or unlocked). */
void Shot_fire_update(void) {
    typedef struct { s16 x, y, z, flags; } SVec_80034EB8;
    typedef struct { SVec_80034EB8 pos; u32 attr; } Rec_80034EB8;
    typedef struct { s16 far, left, right, top, bottom, pad; } Window_80034EB8;
    typedef struct { u8 pad0[0x7C]; Window_80034EB8 windows[1]; } Tables_80034EB8;
    typedef struct {
        u8 active; u8 pad1[0x13];
        SVec_80034EB8 pos; u8 pad1C[0x154];
        s8 weapon; u8 pad171[3];
        u8 buttons; u8 pad175[0x3C3];
        s8 level; u8 pad539[0xBB];
    } Player_80034EB8;
    extern Player_80034EB8 Player_work[];
    extern Rec_80034EB8 Hit_list[];
    extern Tables_80034EB8 Obj_draw_tbl; /* the window table has no name of its own */
    extern u32 Hit_count;
    extern u8 Target_group_mask, Target_group_mask_1;
    void Homing_points_clear();
    void Pl_shot_fire();
    s32 unused[8];
    SVec_80034EB8 screen;
    SVec_80034EB8 nearTarget; /* stored but never read */
    SVec_80034EB8 target; /* stored but never read */
    SVec_80034EB8 point;
    s32 reach;
    s32 depth;
    u32 count;
    s32 level;
    u32 i;
    u32 n;
    s32 nearX;
    s32 bestX;
    s32 near;
    s32 best;
    u8 groups;

    Homing_points_clear();
    count = Hit_count;
    if (Player_work[0].weapon == 8) {
        level = Player_work[0].level;
    } else {
        level = 0;
    }
    for (i = 0; i < 1; i++) {
        if (!(Player_work[i].active & 1)) {
            continue;
        }
        bestX = 0x7FFFFFFF;
        nearX = 0x7FFFFFFF;
        best = -1;
        near = -1;
        gte_SetRotMatrix(0x1F800008);
        gte_SetTransMatrix(0x1F800008);
        if (i != 0) {
            groups = Target_group_mask_1;
        } else {
            groups = Target_group_mask;
        }
        gte_ldv0(&Player_work[i].pos);
        gte_rtps();
        gte_stszotz(&reach);
        reach += 0x32;
        for (n = 0; n < count; n++) {
            if (!((groups << (*(u16 *)&Hit_list[n].pos.flags >> 13)) & 0x80)) {
                continue;
            }
            if (Hit_list[n].pos.flags & 0x600) {
                point.x = (Hit_list[n].pos.x + Hit_list[n + 1].pos.x) >> 1;
                point.y = (Hit_list[n].pos.y + Hit_list[n + 1].pos.y) >> 1;
                point.z = (Hit_list[n].pos.z + Hit_list[n + 1].pos.z) >> 1;
                n++;
            } else {
                point = Hit_list[n].pos;
            }
            if (*(s32 *)((Hit_list[n].attr & 0x7FFFFF) + 4) & 0x80) {
                continue;
            }
            gte_ldv0(&point);
            gte_rtps();
            gte_stszotz(&depth);
            gte_stsxy(&screen);
            if (depth <= reach) {
                continue;
            }
            if (depth < 0x500 && screen.x > 0x82 && screen.x < 0xBE && screen.y > 0 && screen.y < 0xF0
                && ABS_80034EB8(0xA0 - nearX) > ABS_80034EB8(0xA0 - screen.x)) {
                near = n;
                nearX = screen.x;
                nearTarget = point;
            }
            if (depth > reach && depth < Obj_draw_tbl.windows[level].far
                && screen.x > Obj_draw_tbl.windows[level].left && screen.x < Obj_draw_tbl.windows[level].right
                && screen.y > Obj_draw_tbl.windows[level].top && screen.y < Obj_draw_tbl.windows[level].bottom
                && ABS_80034EB8(0xA0 - bestX) > ABS_80034EB8(0xA0 - screen.x)) {
                best = n;
                bestX = screen.x;
                target = point;
            }
        }
        if (near >= 0) {
            if (Player_work[i].buttons & 0x20) {
                Pl_shot_fire(&point, 1, &Player_work[i], near, 0);
            }
        } else {
            if (Player_work[i].buttons & 0x20) {
                Pl_shot_fire(&point, 0, &Player_work[i], -1, 0);
            }
        }
        if (best >= 0) {
            if (Player_work[i].buttons & 0x10) {
                Pl_shot_fire(&point, 1, &Player_work[i], best, 1);
            }
        } else {
            if (Player_work[i].buttons & 0x10) {
                Pl_shot_fire(&point, 0, &Player_work[i], -1, 1);
            }
        }
    }
}
#undef ABS_80034EB8

typedef struct {
    s32 unk0;
    u32 slots;
} SlotOwner_8003545C;

/* Claims one of 24 homing slots for a shot and sets the slot's bit in the target's state word, so the
   target keeps sending the shot its position. Returns the slot, or -1 when all are taken. */
s32 Homing_slot_alloc(void *shot, SlotOwner_8003545C *target) {
    extern u32 Homing_slots_used;
    extern void *Homing_shot_tbl[];
    u32 bit;
    s32 i;
    s32 slot;

    if (Homing_slots_used >= 0xFFFFFF00) {
        return -1;
    }
    for (i = 0, bit = 0x80000000; i < 0x18; i++, bit >>= 1) {
        if (!(Homing_slots_used & bit)) {
            slot = i;
            Homing_slots_used |= bit;
            target->slots |= bit;
            Homing_shot_tbl[slot] = shot;
            return slot;
        }
    }
    slot = -1;
    return slot;
}

