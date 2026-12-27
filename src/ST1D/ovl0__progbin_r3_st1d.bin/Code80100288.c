#include "common.h"
#include "stage_hazard.h"
#include "stage_actor_update.h"
#include "stage_projectile.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*Big_actor14_rush_step_tbl[])(u8 *);
extern void (*D_80114D14[])(u8 *);
extern void (*D_80114D68[])(u8 *);
extern void (*D_80114EA8[])(u8 *);
extern void (*Shot09_mode_tbl[])(u8 *);
extern void (*Small_obj00_mode_tbl[])(u8 *);
extern void (*Effect0F_mode_tbl[])(u8 *);
extern void (*Eve_work04_mode_tbl[])(u8 *);
extern void (*Eve_work1A_mode_tbl[])(u8 *);
extern void (*D_8011558C[])(u8 *);

extern u8 Stage_actor_tbl[];
extern u8 Stage_big_actor_tbl[];
extern u8 Stage_shot_tbl[];
extern u8 Stage_effect_tbl[];
extern u8 Stage_eve_work_tbl[];
extern u8 Stage_small_obj_tbl[];
extern u8 Player_weapon_right_no;

/* Points the six kind tables in the scratchpad at this stage's own and takes the weapon off the
 * right arm. */
void Stage_tables_set(void) {
    *(u8 **)0x1F800058 = Stage_actor_tbl;
    *(u8 **)0x1F80005C = Stage_big_actor_tbl;
    *(u8 **)0x1F800060 = Stage_shot_tbl;
    *(u8 **)0x1F800064 = Stage_effect_tbl;
    *(u8 **)0x1F800068 = Stage_eve_work_tbl;
    *(u8 **)0x1F80006C = Stage_small_obj_tbl;
    Player_weapon_right_no = 0;
}

extern s8 Game_area_no;
extern u8 Player_weapon_mode[];
extern u8 Area_change_pos_from_list;
s32 Bg_init();
s32 Obj_list_create();
s32 Area_look_load();
s32 Area_map_set();
void Stage_area_step_reset(void);

typedef struct { u8 x, y, w, h; u32 *data; } TexRect_8010037C;
typedef struct {
    u8 x, y, right, bottom;
    s16 w, h;
    void *data;
    u32 buffer;
    void *table;
} TexSlot_8010037C;
typedef struct { u8 b[0x28]; } Panel_8010037C;
typedef struct { u8 b[8]; } Part_8010037C;
typedef struct { u8 on; } Flag_8010037C;
#define SLOT_8010037C ((TexSlot_8010037C *)0x1F800040)

/* Sets up the area numbered Game_area_no: background layers, the area's rectangle from
   Map_area_grids with its map data, the weapons put on, the placement list, the block looks,
   no on-screen area map, then the stage's own scene set-up. */
void Stage_area_enter(void) {
    extern s32 D_80114474[];
    extern void *D_80114798[];
    extern void *D_80114858[];
    extern Panel_8010037C D_80114870[];
    extern Part_8010037C D_80114960[];
    extern s32 D_801149E0[];
    extern TexRect_8010037C Map_area_grids[];
    s8 *area = (s8 *)&Game_area_no;
    s32 i;
    void *placements;
    void *mapData;

    ((void (*)(s32))Bg_init)(D_80114474[*area]);
    i = *area;
    SLOT_8010037C->w = Map_area_grids[i].w;
    SLOT_8010037C->h = Map_area_grids[i].h;
    SLOT_8010037C->x = Map_area_grids[i].x;
    SLOT_8010037C->y = Map_area_grids[i].y;
    SLOT_8010037C->right = SLOT_8010037C->w + SLOT_8010037C->x;
    SLOT_8010037C->bottom = SLOT_8010037C->h + SLOT_8010037C->y;
    mapData = Map_area_grids[i].data;
    ((Flag_8010037C *)&Player_weapon_mode)->on = 1;
    placements = D_80114798[i];
    SLOT_8010037C->buffer = 0x8015C000;
    SLOT_8010037C->data = mapData;
    SLOT_8010037C->table = D_80114858[i];
    ((void (*)(void *, s32))Obj_list_create)(placements, *(s8 *)&Area_change_pos_from_list);
    ((void (*)(void *, void *))Area_look_load)(&D_80114960[D_801149E0[*area]], &D_80114870[*area]);
    ((void (*)(s32))Area_map_set)(0);
    Stage_area_step_reset();
}
#undef SLOT_8010037C

extern s32 Sce_area_step;

/* Puts the area routine back at step 0. */
void Stage_area_step_reset(void) {
    Sce_area_step = 0;
}

extern s8 Game_story_phase;
extern s8 Game_area_no;
extern u8 Sce_area_work[];
extern void (**D_80114A28[])(void *);
/* Runs the area's own routine, picked by story phase and then area, on the area
   routine's work record. */
void Stage_event_check(void) {
    D_80114A28[Game_story_phase][Game_area_no](&Sce_area_work);
}

extern s32 Sce_flag_test(M2C_UNK);
extern void Sce_exit_lock_set(s32, s32, s32);
/* Area routine, run each frame; byte 4 of the record is its step. If story flag 0x66 is
   off when it first runs, locks every exit (exit 0) and unlocks them once flag 0x616 is
   set. Otherwise it does nothing. */
void St1D_area0_phase0_run(u8 *actor) {
    switch (actor[4]) {
    case 0:
        if (Sce_flag_test(0x66) == 0) {
            Sce_exit_lock_set(0, 1, 0);
            actor[4]++;
        } else {
            actor[4] = 0xFF;
        }
        break;
    case 1:
        if (Sce_flag_test(0x616) != 0) {
            Sce_exit_lock_set(0, 0, 0);
            actor[4] = 0xFF;
        }
        break;
    }
}

/* Area routine, run each frame; byte 4 of the record is its step. If story flag 0x67 is
   off when it first runs, locks every exit (exit 0) and unlocks them once flag 0x617 is
   set. Otherwise it does nothing. */
void St1D_area1_phase0_run(u8 *actor) {
    switch (actor[4]) {
    case 0:
        if (Sce_flag_test(0x67) == 0) {
            Sce_exit_lock_set(0, 1, 0);
            actor[4]++;
        } else {
            actor[4] = 0xFF;
        }
        break;
    case 1:
        if (Sce_flag_test(0x617) != 0) {
            Sce_exit_lock_set(0, 0, 0);
            actor[4] = 0xFF;
        }
        break;
    }
}

/* Area routine, run each frame; byte 4 of the record is its step. If story flag 0x68 is
   off when it first runs, locks every exit (exit 0) and unlocks them once flag 0x618 is
   set. Otherwise it does nothing. */
void St1D_area2_phase0_run(u8 *actor) {
    switch (actor[4]) {
    case 0:
        if (Sce_flag_test(0x68) == 0) {
            Sce_exit_lock_set(0, 1, 0);
            actor[4]++;
        } else {
            actor[4] = 0xFF;
        }
        break;
    case 1:
        if (Sce_flag_test(0x618) != 0) {
            Sce_exit_lock_set(0, 0, 0);
            actor[4] = 0xFF;
        }
        break;
    }
}

/* Does nothing. */
void St1D_area3_phase0_run(void) {
}

/* Does nothing. */
void St1D_area4_phase0_run(void) {
}

/* Does nothing. */
void St1D_area5_phase0_run(void) {
}

extern void (*Big_actor14_mode_tbl[])(UpdateActor *);
s32 rand(void);

/* One frame of the boss, big actor 0x14: keeps the last position, resets the colour, draws
   a random number and runs the mode. */
void Big_actor14_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->x15E = 0x4210;
    *(s16 *)((u8 *)actor + 0x432) = rand();
    Big_actor14_mode_tbl[actor->routine](actor);
}

#include "stage_st1d_boss.h"
extern u8 **Actor_param_tbl;
extern u8 **Big_actor_param_tbl;
void Obj_model_set(u8 *, s32);
u8 *Actor_alloc(void);
void Hud_bar_color_alloc(u8 *, s32, s32, s32, s32);

/* Init: model and life (the boss's own row plus twice the life of one actor 0x48, its two
   rear segments). Bit 0x02 of byte 0xC is set, so hits take no life; the segment ids in
   0xD and 0xE start at -1. Makes actor 0x59, which carries the segments, takes a life bar
   in the status display and starts in mode 1 with the first summon due. */
void Big_actor14_init(u8 *actor) {
    u8 *carrier;
    s16 base;
    u8 **entry;
    BossActor *b = (BossActor *)actor;

    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    actor[0] |= 2;
    Obj_model_set(actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    actor[8] = 1;
    actor[0xAC] = 0;
    Obj_anim_set(actor, 0, 0);
    *(s16 *)(actor + 0x15E) = 0x4210;
    entry = (u8 **)(b->kind * 4 + (u32)Big_actor_param_tbl);
    b->x78 = 0;
    base = ((*entry)[8] << 6) + (Actor_param_tbl[0x48][8] << 7);
    b->x6E = base;
    b->xB0 = base;
    b->xB2 = base;
    b->x73 = Big_actor_param_tbl[b->kind][0xA];
    b->xC |= 2;
    b->xD = -1;
    b->xE = -1;
    b->x42E = 0x3C;
    b->x43A = 0xFF;
    b->x43C = 7;
    b->x44 = 0xC;
    b->x42C = 0;
    b->x43B = 0;
    b->x422 = 0;
    b->x438 = 0;
    b->x42A = 0xA00;
    b->x438 = 0;
    b->x64 = 0;
    carrier = Actor_alloc();
    if (carrier != 0) {
        actor[0x439] = carrier[1];
        carrier[0] = 1;
        carrier[2] = 0x59;
        carrier[3] = 0;
        carrier[4] = 0;
        carrier[5] = 0;
        *(u16 *)(carrier + 0x56) = *(u16 *)(actor + 0x56);
        carrier[0xC] = actor[1];
        carrier[0xD] = 0;
        carrier[0xE] = 0;
        carrier[0xF] = 0;
        ((UpdateActor *)carrier)->pos = ((UpdateActor *)actor)->pos;
        ((UpdateActor *)carrier)->fixed.x = ((UpdateActor *)carrier)->pos.x << 16;
        ((UpdateActor *)carrier)->fixed.y = ((UpdateActor *)carrier)->pos.y << 16;
        ((UpdateActor *)carrier)->fixed.z = ((UpdateActor *)carrier)->pos.z << 16;
    }
    Hud_bar_color_alloc(actor, 0, 0, 0x51, 0x2C580048);
    *(s32 *)(actor + 0x3F8) = 0;
    *(s32 *)(actor + 0x400) = 0;
    *(s32 *)(actor + 0x408) = 0;
    *(s32 *)(actor + 0x410) = 0;
}

typedef struct { s16 x, y, z, pad; } Vec16_80100920;
typedef struct { s32 x, y, z, pad; } Vec32_80100920;
typedef struct { s32 value, pad; } Hit_80100920;
typedef struct {
    u8 flags, layer, kind, pad3[7];
    u8 stateA, stateB, bits, padD[2];
    s8 stagger;
    u8 pad10[4];
    Vec16_80100920 pos;
    u8 pad1C[0x54 - 0x1C];
    Vec16_80100920 rot;
    u8 pad5C[0x6E - 0x5C];
    s16 life;
    u8 pad70[3];
    s8 shade;
    u8 pad74[0xA6 - 0x74];
    u8 cue;
    u8 padA7[0xB2 - 0xA7];
    s16 lifeBefore;
    u8 padB4[0x15E - 0xB4];
    s16 tint;
    u8 pad160[0x180 - 0x160];
    Vec16_80100920 joints[20];
} Actor_80100920;
typedef struct {
    Vec32_80100920 fixed;
    Vec16_80100920 spot;
    Hit_80100920 hits[4];
    u8 pad38[0x4C - 0x38];
    s16 timer;
    u8 pad4E[0x54 - 0x4E];
    u16 damage;
    u8 pad56[3];
    u8 child, pad5A, mode;
} Work_80100920;

#define actor ((Actor_80100920 *)arg0)
#define SOUND_80100920(n) ((s32 (*)(s32, void *))Sound_call2)(n, &actor->pos)
/* Place the hit test at a joint, push it forwards and to the side, then test it. */
#define TEST_80100920(JOINT, RISE, FRONT, SIDE, RADIUS, SLOT, TAIL) \
    work->spot.x = actor->joints[JOINT].x; \
    work->spot.y = actor->joints[JOINT].y + RISE; \
    work->spot.z = actor->joints[JOINT].z; \
    work->fixed.x = work->spot.x << 16; \
    work->fixed.y = work->spot.y << 16; \
    work->fixed.z = work->spot.z << 16; \
    ((void (*)(void *, void *, s32, s32, s32, s32))Vec_move_by_heading)(&work->spot, &work->fixed, (u16)actor->rot.y & 0xFFF, FRONT, 0, SIDE); \
    ((void (*)(void *, s32, s32, s32, s32, s32 *, s32, s32, s32))Hit_sphere_add)( \
        &work->spot, RADIUS, 0, 0x8000, actor->layer, &work->hits[SLOT].value, actor->shade | 0x4080000, 0, TAIL);

/* Mode 1. A hit on the middle sphere of joint 12 takes life (with bit 0x02 of byte 0xC set
   it takes none, and the colour flashes while byte 0xF counts down). At life below 0 goes
   to routine 2 of byte 0x43B (death); enough damage in a short time sets bit 0x40 of byte
   0xC and picks routine 1. Runs the routine, puts actor 0x59 at its own position and
   heading, and adds four hit spheres: one at joint 0 and three at joint 12. */
void Big_actor14_play(void *arg0) {
    extern void (*D_80114A74[])();
    extern s32 Sound_call2();
    extern void *Obj_work_get(u8);
    M2C_UNK Vec_move_by_heading(void *, void *, s16, M2C_UNK, s32, s32);
    void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
    Work_80100920 *work = (Work_80100920 *)((u8 *)actor + 0x3E0);
    Actor_80100920 *carrier;
    s32 hit;

    if (!(actor->bits & 2)) {
        hit = work->hits[1].value;
        if ((s16)hit != 0) {
            actor->lifeBefore = actor->life;
            actor->life -= hit;
            if (actor->life < 0) {
                work->mode = 2;
                actor->stateA = 0;
                work->timer = 0x3C;
            } else {
                work->damage += hit;
                if (work->damage >= Big_actor_param_tbl[actor->kind][9]) {
                    work->damage = 0;
                    actor->bits |= 0x40;
                    SOUND_80100920(0xA2);
                } else {
                    SOUND_80100920(0xA0);
                }
            }
            actor->tint = 0x7FFF;
        } else {
            if (work->hits[0].value & 0xFFFFFF) {
                SOUND_80100920(0xA3);
            }
            if (work->hits[2].value & 0xFFFFFF) {
                SOUND_80100920(0xA3);
            }
            if (work->hits[3].value & 0xFFFFFF) {
                SOUND_80100920(0xA3);
            }
        }
    } else if (actor->stagger != 0) {
        actor->tint = 0x7FFF;
        actor->stagger--;
    } else {
        if (work->hits[1].value & 0xFFFFFF) {
            SOUND_80100920(0xA3);
        }
        if (work->hits[0].value & 0xFFFFFF) {
            SOUND_80100920(0xA3);
        }
        if (work->hits[2].value & 0xFFFFFF) {
            SOUND_80100920(0xA3);
        }
        if (work->hits[3].value & 0xFFFFFF) {
            SOUND_80100920(0xA3);
        }
    }
    if (work->mode != 2 && (actor->bits & 0x40)) {
        work->mode = 1;
    }
    D_80114A74[work->mode](actor);
    if (work->mode != 2) {
        carrier = ((void *(*)(u8))Obj_work_get)(work->child);
        carrier->rot = actor->rot;
        carrier->pos = actor->pos;
        TEST_80100920(0, 0x28, -0x320, 0, 0xC8, 0, 0x80)
        TEST_80100920(12, 0x78, -0xB40, 0x820, 0x46, 2, 0x80)
        TEST_80100920(12, 0x78, -0xB40, -0x820, 0x46, 3, 0x80)
        TEST_80100920(12, 0x78, -0xB40, 0, 0x46, 1, 0)
        if (!(actor->bits & 1) && (actor->cue & 2)) {
            SOUND_80100920(0x1C3);
        }
    }
    ((void (*)(void *))Obj_anim_step)(actor);
    work->hits[0].value = 0;
    work->hits[1].value = 0;
    work->hits[2].value = 0;
    work->hits[3].value = 0;
}
#undef TEST_80100920
#undef SOUND_80100920
#undef actor

M2C_UNK Big_actor_free();

/* Mode 2: gives the slot back with Big_actor_free. That is right for a big actor only: for a record of the
   smaller actor pool it clears the in-use byte but marks no slot, so the slot stays taken until the whole pool
   is freed or cleared. */
void Big_actor14_free(void) {
    Big_actor_free();
}

typedef struct {
    s8 active;
    u8 pad1;
    u8 kind;
    u8 pad3[0x3BD];
} Slot_80100E58;
extern Slot_80100E58 Actor_pool[];
extern s32 (*D_80114A94[])();
extern s32 (*D_80114AA8[])();

/* Routine 0 of byte 0x43B. Counts the live actors of kinds 0x37 and 3. With the counter at
   0x42E at 0x3C it stops moving and runs the summon step (byte 0xA), which makes one more;
   else it runs the movement action (byte 9) and counts up while there are fewer of those
   actors than the limit at 0x43C. The limit goes from 7 to 8 when the segment in byte 0xE
   is lost and to 9 when the one in byte 0xD is. */
void Big_actor14_normal(u8 *actor) {
    u8 *work = actor + 0x3E0;
    s8 count37 = 0;
    s8 count03 = 0;
    s8 i;

    for (i = 0; i < 0x10; i++) {
        if (Actor_pool[i].active) {
            if (Actor_pool[i].kind == 0x37) {
                count37++;
            }
            if (Actor_pool[i].kind == 3) {
                count03++;
            }
        }
    }
    if (*(s16 *)(work + 0x4E) == 0x3C) {
        actor[0xC] |= 1;
        D_80114A94[actor[0xA]](actor);
    } else {
        D_80114AA8[actor[9]](actor);
        if (*(s8 *)(actor + 0xD) < 0) {
            work[0x5C] = 9;
        } else if (*(s8 *)(actor + 0xE) < 0) {
            work[0x5C] = 8;
        }
        if (count37 + count03 < work[0x5C]) {
            (*(s16 *)(work + 0x4E))++;
        }
    }
}

/* Routine 1 of byte 0x43B, the rush, taken after much damage: runs the rush step by byte
   0xB. */
void Big_actor14_rush(u8 *work) {
    Big_actor14_rush_step_tbl[work[0xb]](work);
}

typedef struct {
    s16 x, z, dx, dz;
    u8 kind, pad9;
} Point_8010101C;
typedef struct {
    u8 pad0[9];
    u8 routine, stateA, stateB, flags;
    u8 padD[7];
    s16 x, y, z;
    u8 pad1A[0x44 - 0x1A];
    s16 speed;
    u8 pad46[0x64 - 0x46];
    s16 backwards;
    u8 pad66[0xAC - 0x66];
    u8 action;
} Actor_8010101C;
typedef struct {
    u8 pad0[0x46];
    s16 turn, orbit, radius, frame;
    u8 pad4E[4];
    u16 random;
    u8 pad54[4];
    u8 point, rider;
} Work_8010101C;

#define HERE_8010101C Big_actor14_point_tbl[work->point]
/* Reached the table point: snap to it, choose the next one and start the next routine with the rider's matching animation. */
#define TURN_8010101C(STEP, EXTRA, ORBIT, ACTION) \
    ((void (*)(void *))Big_actor14_point_set)(actor); \
    work->point STEP; \
    EXTRA \
    actor->routine++; \
    work->orbit = ORBIT; \
    rider->action = ACTION; \
    ((void (*)(void *, s32, s32))Obj_anim_set)(rider, ACTION, 0);

/* Movement action 0: unless bit 0x01 of byte 0xC is set, moves straight ahead until it
   passes the current table point, snaps to it, picks the next one and goes to action 1,
   the curve. At some points a random bit takes another route, and at some of those it also
   flips the direction of travel (0x64). The carrier's animation is set to match. */
void Big_actor14_act_straight(void *arg0) {
    extern Point_8010101C Big_actor14_point_tbl[];
    void *Obj_work_get(u8);
    void Obj_move_by_heading();
    void Big_actor14_point_set();
    Actor_8010101C *actor = arg0;
    Work_8010101C *work = (Work_8010101C *)((u8 *)actor + 0x3E0);
    Actor_8010101C *rider;

    if (actor->flags & 1) {
        return;
    }
    rider = ((void *(*)(u8))Obj_work_get)(work->rider);
    ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed << 4, 0, 0);
    if (work->frame == 0x140) {
        work->frame = 0;
        rider->action = 0;
        ((void (*)(void *, s32, s32))Obj_anim_set)(rider, 0, 0);
    } else if (work->frame >= 0x100 && work->frame < 0x140) {
        work->frame++;
    }
    if (actor->backwards == 0) {
        if (HERE_8010101C.kind == 2) {
            if (actor->z >= HERE_8010101C.z) {
                if (work->random & 1) {
                    work->point = 8;
                    TURN_8010101C(++, actor->backwards = 1;, 0x400, 4)
                } else {
                    TURN_8010101C(++, /* none */, 0xC00, 1)
                }
            }
        } else if (HERE_8010101C.kind == 0) {
            if (actor->x >= HERE_8010101C.x) {
                TURN_8010101C(++, /* none */, 0, 1)
            }
        } else if (HERE_8010101C.kind == 3) {
            if (actor->z <= HERE_8010101C.z) {
                TURN_8010101C(++, /* none */, 0x400, 1)
            }
        } else if (HERE_8010101C.kind == 1 && actor->x <= HERE_8010101C.x) {
            if (work->random & 1) {
                work->point = 0xD;
            } else {
                TURN_8010101C(++, /* none */, 0x800, 1)
            }
        } else if (HERE_8010101C.kind == 7) {
            if (actor->x <= HERE_8010101C.x) {
                TURN_8010101C(--, /* none */, 0x800, 1)
            }
        } else if (HERE_8010101C.kind == 4) {
            if (actor->z >= HERE_8010101C.z) {
                TURN_8010101C(--, /* none */, 0xC00, 1)
            }
        } else if (HERE_8010101C.kind == 6) {
            if (actor->x >= HERE_8010101C.x) {
                if (work->random & 1) {
                    TURN_8010101C(--, /* none */, 0, 1)
                } else {
                    work->point = 2;
                }
            }
        } else if (HERE_8010101C.kind == 5) {
            if (actor->z <= HERE_8010101C.z) {
                if (work->random & 1) {
                    work->point = 7;
                    TURN_8010101C(--, actor->backwards = 1;, 0xC00, 4)
                } else {
                    TURN_8010101C(--, /* none */, 0x400, 1)
                }
            }
        }
    } else {
        work->turn = -0xF;
        if (HERE_8010101C.kind == 1) {
            if (actor->z <= HERE_8010101C.z) {
                if (work->random & 1) {
                    work->point = 0xF;
                    TURN_8010101C(--, actor->backwards = 0;, 0x400, 1)
                } else {
                    TURN_8010101C(--, /* none */, 0xC00, 4)
                }
            }
        } else if (HERE_8010101C.kind == 3) {
            if (actor->x >= HERE_8010101C.x) {
                TURN_8010101C(--, /* none */, 0x800, 4)
            }
        } else if (HERE_8010101C.kind == 0) {
            if (actor->z >= HERE_8010101C.z) {
                TURN_8010101C(--, /* none */, 0x400, 4)
            }
        } else if (HERE_8010101C.kind == 2) {
            if (actor->x <= HERE_8010101C.x) {
                if (work->random & 1) {
                    TURN_8010101C(--, /* none */, 0, 4)
                } else {
                    work->point = 0xA;
                }
            }
        } else if (HERE_8010101C.kind == 4) {
            if (actor->x <= HERE_8010101C.x) {
                TURN_8010101C(++, /* none */, 0, 4)
            }
        } else if (HERE_8010101C.kind == 7) {
            if (actor->z <= HERE_8010101C.z) {
                TURN_8010101C(++, /* none */, 0xC00, 4)
            }
        } else if (HERE_8010101C.kind == 5) {
            if (actor->x >= HERE_8010101C.x) {
                if (work->random & 1) {
                    TURN_8010101C(++, /* none */, 0x800, 4)
                } else {
                    work->point = 5;
                }
            }
        } else if (HERE_8010101C.kind == 6) {
            if (actor->z >= HERE_8010101C.z) {
                if (work->random & 1) {
                    work->point = 0;
                    TURN_8010101C(++, actor->backwards = 0;, 0xC00, 1)
                } else {
                    TURN_8010101C(++, /* none */, 0x400, 4)
                }
            }
        }
    }
}
#undef TURN_8010101C
#undef HERE_8010101C

typedef struct {
    u8 kind;
    u8 pad1[9];
} Step_80101904;

typedef struct {
    u8 pad0[9];
    u8 stepsLeft, routine, padB, flags;
    u8 padD[0x56 - 0xD];
    s16 heading;
    u8 pad58[0x64 - 0x58];
    s16 backwards;
    u8 pad66[0xAC - 0x66];
    u8 action;
    u8 padAD[0x3E0 - 0xAD];
} Actor_80101904;

typedef struct {
    u8 pad0[0x46];
    s16 turn, orbit, radius, frame;
    u8 pad4E[0x58 - 0x4E];
    u8 point, rider;
} Work_80101904;

/* Reached the end of this arc: snap to the point, choose the next one and the new heading. */
#define ARRIVE_80101904(NEXT, HEADING) \
    ((void (*)(void *))Big_actor14_point_snap)(actor); \
    work->point NEXT; \
    actor->heading = HEADING; \
    actor->stepsLeft--;
#define WALK_80101904() ((void (*)(void *))Big_actor14_curve_move)(actor);

/* Movement action 1: goes round a quarter circle about the orbit centre, 4 angle units a
   frame either way, and sets the carrier's animation at frames 0x40 and 0x100. At the end
   angle of the point's kind it snaps to the point, picks the next one and the new heading
   and returns to action 0. */
void Big_actor14_act_curve(void *arg0) {
    extern Step_80101904 D_80114AB8[];
    void *Obj_work_get(u8);
    void Big_actor14_point_snap();
    void Big_actor14_curve_move();
    Actor_80101904 *actor = arg0;
    Work_80101904 *work = (Work_80101904 *)((u8 *)actor + 0x3E0);
    Actor_80101904 *rider;
    u8 kind;

    if (actor->flags & 1) {
        return;
    }
    rider = ((void *(*)(u8))Obj_work_get)(work->rider);
    if (actor->backwards == 0) {
        work->turn = 4;
    } else {
        work->turn = -4;
    }
    work->orbit = (work->orbit + work->turn) & 0xFFF;
    work->frame++;
    if (work->frame == 0x40) {
        if (actor->backwards == 0) {
            rider->action = 2;
        } else {
            rider->action = 5;
        }
        ((void (*)(void *, u8, s32))Obj_anim_set)(rider, rider->action, 0);
    } else if (work->frame == 0x100) {
        if (actor->backwards == 0) {
            rider->action = 3;
        } else {
            rider->action = 6;
        }
        ((void (*)(void *, u8, s32))Obj_anim_set)(rider, rider->action, 0);
    }
    if (actor->backwards == 0) {
        kind = D_80114AB8[work->point].kind;
        if (kind == 2) {
            if (work->orbit >= 0xC00) {
                WALK_80101904()
            } else {
                ARRIVE_80101904(++, 0xC00)
            }
        } else if (kind == 0) {
            if (work->orbit < 0x400) {
                WALK_80101904()
            } else {
                ARRIVE_80101904(++, 0)
            }
        } else if (kind == 3) {
            if (work->orbit < 0x800) {
                WALK_80101904()
            } else {
                ARRIVE_80101904(++, 0x400)
            }
        } else if (kind == 1) {
            if (work->orbit < 0xC01) {
                WALK_80101904()
            } else {
                ARRIVE_80101904( = 0, 0x800)
            }
        } else if (kind == 7) {
            if (work->orbit < 0xC01) {
                WALK_80101904()
            } else {
                ARRIVE_80101904(--, 0x800)
            }
        } else if (kind == 4) {
            if (work->orbit >= 0xC00) {
                WALK_80101904()
            } else {
                ARRIVE_80101904(--, 0xC00)
            }
        } else if (kind == 6) {
            if (work->orbit < 0x401) {
                WALK_80101904()
            } else {
                ARRIVE_80101904( = 0xF, 0)
            }
        } else if (kind == 5) {
            if (work->orbit < 0x801) {
                WALK_80101904()
            } else {
                ARRIVE_80101904(--, 0x400)
            }
        }
    } else {
        kind = D_80114AB8[work->point].kind;
        if (kind == 1) {
            if (work->orbit >= 0x800) {
                WALK_80101904()
            } else {
                ARRIVE_80101904(--, 0xC00)
            }
        } else if (kind == 3) {
            if (work->orbit >= 0x400) {
                WALK_80101904()
            } else {
                ARRIVE_80101904(--, 0x800)
            }
        } else if (kind == 0) {
            if (work->orbit < 0x401) {
                WALK_80101904()
            } else {
                ARRIVE_80101904(--, 0x400)
            }
        } else if (kind == 2) {
            if (work->orbit >= 0xC00) {
                WALK_80101904()
            } else {
                ARRIVE_80101904( = 7, 0)
            }
        } else if (kind == 4) {
            if (work->orbit >= 0xC00) {
                WALK_80101904()
            } else {
                ARRIVE_80101904(++, 0)
            }
        } else if (kind == 7) {
            if (work->orbit >= 0x800) {
                WALK_80101904()
            } else {
                ARRIVE_80101904(++, 0xC00)
            }
        } else if (kind == 5) {
            if (work->orbit >= 0x400) {
                WALK_80101904()
            } else {
                ARRIVE_80101904( = 8, 0x800)
            }
        } else if (kind == 6) {
            if (work->orbit < 0x401) {
                WALK_80101904()
            } else {
                ARRIVE_80101904(++, 0x400)
            }
        }
    }
}
#undef ARRIVE_80101904
#undef WALK_80101904

void *Obj_work_get(u8);

/* Summon step 0: picks the segment that will open (its id into byte 0x43A): the one in
   byte 0xE while it lives, then the one in byte 0xD, then none (0xFF) and the boss opens
   itself. Sets the order bits in the segments' byte 0xE and the boss's animation. */
void Big_actor14_summon_start(u8 *actor) {
    u8 *work = actor + 0x3E0;
    u8 *hand;

    if (*(s8 *)(actor + 0xD) < 0 && *(s8 *)(actor + 0xE) < 0) {
        actor[0xAC] = 5;
        actor[0x43A] = 0xFF;
        Obj_anim_set(actor, actor[0xAC], 0);
    } else {
        actor[0xAC] = 0;
        Obj_anim_set(actor, 0, 0);
        if (*(s8 *)(actor + 0xE) > 0) {
            work[0x5A] = *(s8 *)(actor + 0xE);
            hand = ((void *(*)(s8))Obj_work_get)(*(s8 *)(actor + 0xE));
            hand[0xE] |= 8;
            hand = ((void *(*)(s8))Obj_work_get)(*(s8 *)(actor + 0xD));
            hand[0xE] |= 4;
        } else {
            work[0x5A] = actor[0xD];
            hand = ((void *(*)(s8))Obj_work_get)(*(s8 *)(actor + 0xD));
            hand[0xE] |= 8;
        }
    }
    actor[0xA]++;
}

M2C_UNK Sound_call2(M2C_UNK, void *);
void *Obj_work_get(u8);

/* Summon step 1: waits for the opening animation, of the boss when no segment is left and
   else of the chosen segment, with a sound on its mark. Animation mark 1 lets hits take
   life (clears bit 0x02 of the boss's byte 0xC or the segment's byte 0xE). A segment that
   is gone is skipped. */
void Big_actor14_summon_open(void *actor) {
    u8 hand_id;
    void *hand;

    hand_id = M2C_FIELD(actor, u8 *, 0x43A);
    if (hand_id == 0xFF) {
        if (M2C_FIELD(actor, u8 *, 0xA6) & 4) {
            Sound_call2(0x1C4, actor + 0x14);
        }
        if (M2C_FIELD(actor, u8 *, 0xA6) & 1) {
            M2C_FIELD(actor, u8 *, 0xC) = (u8) (M2C_FIELD(actor, u8 *, 0xC) & 0xFD);
        }
        if (M2C_FIELD(actor, s8 *, 0xA7) == -1) {
            M2C_FIELD(actor, s8 *, 0xAC) = 6;
            M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
            Obj_anim_set(actor, 6, 0);
        }
    } else if ((M2C_FIELD(actor, s8 *, 0xE) == hand_id) || (M2C_FIELD(actor, s8 *, 0xD) == hand_id)) {
        hand = Obj_work_get(hand_id);
        if (M2C_FIELD(hand, u8 *, 0xA6) & 4) {
            Sound_call2(0x1C4, hand + 0x14);
        }
        if (M2C_FIELD(hand, u8 *, 0xA6) & 1) {
            M2C_FIELD(hand, u8 *, 0xE) = (u8) (M2C_FIELD(hand, u8 *, 0xE) & 0xFD);
        }
        if (M2C_FIELD(hand, s8 *, 0xA7) == -1) {
            M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
            M2C_FIELD(hand, u8 *, 0xE) = (u8) ((M2C_FIELD(hand, u8 *, 0xE) & 0xF7) | 0x10);
        }
    } else {
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
}

typedef struct { s16 x, y, z, pad; } Vec16_80102070;
typedef struct {
    u8 flags, pad1, kind, routine, step, phase, pad6[3], state9, stateA, padB;
    u8 paramC, paramD, paramE, paramF;
    s32 pad10;
    Vec16_80102070 pos;
    s32 fixedX, fixedY, fixedZ, fixedPad;
    u8 pad2C[0x54 - 0x2C];
    Vec16_80102070 rot;
    u8 pad5C[0xA7 - 0x5C];
    s8 ended;
    u8 padA8[0x180 - 0xA8];
    Vec16_80102070 joints[20];
} Actor_80102070;
typedef struct {
    u8 pad0[0x50];
    s16 timer;
    u16 random;
    u8 pad54[6];
    u8 thrower;
    u8 pad5B;
    u8 limit;
} Work_80102070;

/* Give a new helper its kind and place it in front of the arm that throws it. */
#define SPAWN_80102070(KIND, ROUTINE, C, RISE) \
    child = ((void *(*)(void))Actor_alloc)(); \
    if (child != NULL) { \
        child->flags = 1; \
        child->kind = KIND; \
        child->routine = ROUTINE; \
        child->step = 0; \
        child->phase = 0; \
        child->paramC = C; \
        child->paramD = 0; \
        child->paramE = 0; \
        child->paramF = 0; \
        if (work->thrower != 0xFF) { \
            part = ((void *(*)(u8))Obj_work_get)(work->thrower); \
            child->rot.y = ((u16)part->rot.y + 0x800) & 0xFFF; \
            child->pos.x = part->joints[7].x; \
            child->pos.y = part->joints[7].y + RISE; \
            child->pos.z = part->joints[7].z; \
        } else { \
            child->rot.y = ((u16)actor->rot.y + 0x800) & 0xFFF; \
            child->pos.x = actor->joints[12].x; \
            child->pos.y = actor->joints[12].y + RISE; \
            child->pos.z = actor->joints[12].z; \
        } \
        child->fixedX = child->pos.x << 16; \
        child->fixedY = child->pos.y << 16; \
        child->fixedZ = child->pos.z << 16; \
    }

/* Summon step 2: waits for the next animation to end. If the chosen segment is gone it
   only sets the timer to 0x3C and goes on. At step 3 it counts the live actors of kinds
   0x37 and 3 and, under the limit, makes one more of the scarcer kind (random when equal)
   at joint 7 of the segment, or at joint 12 of the boss when none is chosen, facing the
   other way. */
void Big_actor14_summon_spawn(void *arg0) {
    Actor_80102070 *actor = arg0;
    Work_80102070 *work = (Work_80102070 *)((u8 *)actor + 0x3E0);
    s8 count37 = 0;
    s8 count03 = 0;
    s8 i;
    u8 index;
    Actor_80102070 *child;
    Actor_80102070 *part;

    index = ((u8 *)actor)[0x43A];
    if (index == 0xFF) {
        if (actor->ended == -1) {
            actor->stateA++;
        }
    } else if (*(s8 *)&actor->paramE == index || *(s8 *)&actor->paramD == index) {
        part = ((void *(*)(u8))Obj_work_get)(index);
        if (part->ended == -1) {
            actor->stateA++;
        }
    } else {
        work->timer = 0x3C;
        actor->stateA++;
        return;
    }
    if (actor->stateA == 3) {
        for (i = 0; i < 0x10; i++) {
            if (Actor_pool[i].active) {
                if (Actor_pool[i].kind == 0x37) {
                    count37++;
                }
                if (Actor_pool[i].kind == 3) {
                    count03++;
                }
            }
        }
        if (count03 + count37 < work->limit) {
            if (work->thrower != 0xFF) {
                part = ((void *(*)(u8))Obj_work_get)(work->thrower);
            }
            if (count03 == count37) {
                if (work->random & 1) {
                    SPAWN_80102070(0x37, 1, 0, 0xC0)
                } else {
                    SPAWN_80102070(3, 0x41, 0x10, 0x100)
                }
            } else if (count37 < count03) {
                SPAWN_80102070(0x37, 1, 0, 0xC0)
            } else {
                SPAWN_80102070(3, 0x41, 0x10, 0x100)
            }
        }
    }
    work->timer = 0;
}
#undef SPAWN_80102070

/* Summon step 3: after 0x3C frames starts to close: the boss starts animation 7 and hits
   take no life again (bit 0x02 of byte 0xC), or the chosen segment is ordered to do so
   through its byte 0xE. */
void Big_actor14_summon_wait(u8 *actor) {
    u8 *work = actor + 0x3E0;
    s16 timer;
    u8 index;
    u8 *hand;

    timer = *(s16 *)(work + 0x50);
    if (timer >= 0x3C) {
        index = actor[0x43A];
        if (index == 0xFF) {
            actor[0xAC] = 7;
            Obj_anim_set(actor, 7, 0);
            actor[0xC] |= 2;
        } else if (*(s8 *)(actor + 0xE) == index || *(s8 *)(actor + 0xD) == index) {
            hand = Obj_work_get(index);
            hand[0xE] = (hand[0xE] & 0xEF) | 0x22;
        }
        *(s16 *)(work + 0x50) = 0;
        actor[0xA]++;
    } else {
        *(s16 *)(work + 0x50) = timer + 1;
    }
}

/* Summon step 4: when the closing animation ends (the boss's or the segment's), back to
   step 0, with the counter at 0x42E cleared and movement on again. If the chosen segment
   is gone it does so at once and sets bit 0x40 of byte 0xC, which starts the rush routine. */
void Big_actor14_summon_end(u8 *actor) {
    u8 *hand;
    u8 index = actor[0x43A];

    if (index == 0xFF) {
        if (actor[0xA6] & 8) {
            Sound_call2(0x1C5, actor + 0x14);
        }
        if (*(s8 *)(actor + 0xA7) == -1) {
            actor[0xA] = 0;
            *(s16 *)(actor + 0x42E) = 0;
            actor[0xAC] = 1;
            actor[0xC] &= 0xFE;
            Obj_anim_set(actor, 1, 0);
        }
    } else if (*(s8 *)(actor + 0xE) == index || *(s8 *)(actor + 0xD) == index) {
        hand = Obj_work_get(index);
        if (hand[0xA6] & 8) {
            Sound_call2(0x1C5, hand + 0x14);
        }
        if (*(s8 *)(hand + 0xA7) == -1) {
            hand[0xE] &= 0xDF;
            actor[0xA] = 0;
            *(s16 *)(actor + 0x42E) = 0;
            actor[0xAC] = 1;
            actor[0xC] &= 0xFE;
            Obj_anim_set(actor, 1, 0);
            if (*(s8 *)(actor + 0xE) == actor[0x43A]) {
                hand = ((void *(*)(s8))Obj_work_get)(*(s8 *)(actor + 0xD));
                hand[0xE] &= 0xFB;
            }
        }
    } else {
        if (*(s8 *)(actor + 0xD) > 0) {
            hand = ((void *(*)(s8))Obj_work_get)(*(s8 *)(actor + 0xD));
            hand[0xE] &= 0xFB;
        }
        actor[0xA] = 0;
        *(s16 *)(actor + 0x42E) = 0;
        actor[0xC] = (actor[0xC] & 0xFE) | 0x40;
    }
}

void *Obj_work_get(u8);

/* Rush step 0: when the boss itself was open (no segment chosen), starts its closing
   animation 7, stops hits taking life and goes to step 4; else starts animation 2, orders
   the chosen segment to close (byte 0xE = 0x42) and goes to step 1. */
void Big_actor14_rush_start(void *actor) {
    u8 hand_id;

    if (M2C_FIELD(actor, u8 *, 0x43A) == 0xFF) {
        M2C_FIELD(actor, s8 *, 0xAC) = 7;
        M2C_FIELD(actor, u8 *, 0xC) = (u8) (M2C_FIELD(actor, u8 *, 0xC) | 2);
        Obj_anim_set(actor, 7, 0);
        M2C_FIELD(actor, u8 *, 0xB) = 3U;
    } else {
        M2C_FIELD(actor, s8 *, 0xAC) = 2;
        Obj_anim_set(actor, 2, 0);
        hand_id = M2C_FIELD(actor, u8 *, 0x43A);
        if ((M2C_FIELD(actor, s8 *, 0xE) == hand_id) || (M2C_FIELD(actor, s8 *, 0xD) == hand_id)) {
            M2C_FIELD(Obj_work_get(hand_id), s8 *, 0xE) = 0x42;
        }
    }
    M2C_FIELD(actor, u8 *, 0xB) = (u8) (M2C_FIELD(actor, u8 *, 0xB) + 1);
}

#include "stage_st1d_speed.h"

/* Rush step 1: when the animation ends (and the chosen segment's, if it lives), moves
   again with the speed at 0x44 doubled, sets bit 0x80 of byte 0xC and goes to step 2. The
   curve step at 0x426 is doubled too, but the curve action sets it anew every frame, so
   only the straight runs get faster. */
void Big_actor14_rush_speed_up(u8 *actor) {
    u8 *hand;

    if (actor[0xA6] & 8) {
        Sound_call2(0x1C5, actor + 0x14);
    }
    if (*(s8 *)(actor + 0xA7) == -1) {
        actor[0xC] &= 0xFE;
        if (*(s8 *)(actor + 0xE) == actor[0x43A] || *(s8 *)(actor + 0xD) == actor[0x43A]) {
            hand = Obj_work_get(actor[0x43A]);
            if (hand[0xA6] & 8) {
                Sound_call2(0x1C5, hand + 0x14);
            }
            if (*(s8 *)(hand + 0xA7) == -1) {
                actor[0xAC] = 3;
                Obj_anim_set(actor, 3, 0);
                *(s16 *)(actor + 0x430) = 0;
                *(u16 *)(actor + 0x44) *= 2;
                *(u16 *)(actor + 0x426) *= 2;
                hand[0xE] &= 0xBF;
                actor[0xB]++;
                actor[0xC] |= 0x80;
                if (*(s8 *)(actor + 0xE) == actor[0x43A]) {
                    hand = ((void *(*)(s8))Obj_work_get)(*(s8 *)(actor + 0xD));
                    hand[0xE] &= 0xFB;
                }
            }
        } else {
            SpeedFields *fields = (SpeedFields *)actor;

            actor[0xAC] = 3;
            Obj_anim_set(actor, 3, 0);
            fields->x430 = 0;
            fields->x44 *= 2;
            fields->x426 *= 2;
            fields->xB++;
            fields->xC |= 0x80;
        }
    }
}

extern s32 (*D_80114AA8[])();

/* Rush step 2: runs the movement action for 0x5A frames, then starts animation 4. */
void Big_actor14_rush_run(void *actor) {
    if (M2C_FIELD(actor, s16 *, 0x430) >= 0x5A) {
        M2C_FIELD(actor, s8 *, 0xAC) = 4;
        Obj_anim_set(actor, 4, 0);
        M2C_FIELD(actor, u8 *, 0xB) = (u8) (M2C_FIELD(actor, u8 *, 0xB) + 1);
        return;
    }
    D_80114AA8[M2C_FIELD(actor, u8 *, 9)](actor);
    M2C_FIELD(actor, s16 *, 0x430) = (s16) ((u16) M2C_FIELD(actor, s16 *, 0x430) + 1);
}

/* Rush step 3: when the animation ends, puts the speed back to 0xC, halves the curve step
   and goes back to routine 0. */
void Big_actor14_rush_end(u8 *actor) {
    if (*(s8 *)(actor + 0xA7) == -1) {
        actor[0xAC] = 1;
        Obj_anim_set(actor, 1, 0);
        *(s16 *)(actor + 0x44) = 0xC;
        actor[0xA] = 0;
        actor[0xB] = 0;
        actor[0x43B] = 0;
        *(s16 *)(actor + 0x42E) = 0;
        actor[0xC] &= 0x3F;
        *(s16 *)(actor + 0x426) /= 2;
    }
}

/* Rush step 4, entered when the boss itself was open: when its closing animation ends,
   starts animation 2 and goes to step 1. */
void Big_actor14_rush_close(void *actor) {
    if (M2C_FIELD(actor, s8 *, 0xA7) == -1) {
        M2C_FIELD(actor, s8 *, 0xAC) = 2;
        Obj_anim_set(actor, 2, 0);
        M2C_FIELD(actor, s8 *, 0xB) = 1;
    }
}

typedef struct { s16 x, y, z, pad; } Vec_80102B54;
typedef struct { u8 joint; u8 pad1; Vec_80102B54 offset; } Debris_80102B54;
typedef struct { u8 pad0[0x38]; Vec_80102B54 offset; u8 pad40[0xC]; s16 timer; u8 pad4E[4]; s8 count; } Work_80102B54;
/* Routine 2 of byte 0x43B, death. Puts a blast at one of the table's joints every fourth
   frame until the timer at 0x42C runs out, removes the life bar, fades the screen out,
   hides the boss, fades back and goes to mode 2. */
void Big_actor14_die(void *arg) {
    extern Debris_80102B54 Big_actor14_blast_tbl[];
    extern s16 Screen_fade_state;
    extern s32 Screen_fade_start();
    extern s32 Hud_bar_free();
    extern void *Effect_alloc(void);
    u8 *actor = arg;
    Work_80102B54 *work = (Work_80102B54 *)(actor + 0x3E0);
    u8 *blast;
    u8 *base;
    s32 joint;

    switch (actor[0xA]) {
    case 0:
        if (work->timer != 0) {
            if ((work->timer & 3) == 0) {
                joint = Big_actor14_blast_tbl[work->count & 7].joint;
                work->offset = Big_actor14_blast_tbl[(u8)(work->count & 7)].offset;
                blast = Effect_alloc();
                if (blast != NULL) {
                    blast[0] = 5;
                    blast[2] = 0x80;
                    blast[3] = 0x40;
                    blast[0xD] = work->count & 3;
                    base = actor + joint * 8;
                    *(s16 *)(blast + 0x38) = *(u16 *)(base + 0x180) + (u16)work->offset.x;
                    *(s16 *)(blast + 0x3A) = *(u16 *)(base + 0x182) + (u16)work->offset.y;
                    *(s16 *)(blast + 0x3C) = *(u16 *)(base + 0x184) + (u16)work->offset.z;
                }
            }
        } else {
            actor[0xA]++;
        }
        work->timer--;
        break;
    case 1:
        Hud_bar_free(actor);
        Screen_fade_start(0xE);
        actor[0xA]++;
        break;
    case 2:
        if (Screen_fade_state == 0) {
            actor[0] &= 0xFD;
            actor[0xA]++;
        }
        break;
    case 3:
        Screen_fade_start(6);
        actor[0xA]++;
        break;
    case 4:
        if (Screen_fade_state == 0) {
            actor[8] = 2;
        }
        break;
    }
}

#include "stage_st1d_orbit.h"

extern OrbitPoint Big_actor14_point_tbl[];

/* Puts the boss on its current table point (x and z) and sets the centre of the circle for
   the curve that starts there. */
void Big_actor14_point_set(OrbitActor *actor) {
    actor->x = Big_actor14_point_tbl[actor->point].x;
    actor->z = Big_actor14_point_tbl[actor->point].z;
    actor->fixedY = actor->y << 16;
    actor->fixedX = actor->x << 16;
    actor->centerX = actor->x + Big_actor14_point_tbl[actor->point].dx;
    actor->centerZ = actor->z + Big_actor14_point_tbl[actor->point].dz;
}

extern s32 rcos(s32);
extern s32 rsin(s32);

/* One frame of the curve: turns the heading by the step at 0x426 and places the boss on
   the circle at the orbit angle and radius. */
void Big_actor14_curve_move(OrbitActor *actor) {
    actor->angle = (actor->angle + actor->turn) & 0xFFF;
    actor->x = actor->centerX + (actor->radius * rsin(actor->orbit) >> 12);
    actor->z = actor->centerZ + (actor->radius * rcos(actor->orbit) >> 12);
    actor->fixedX = actor->x << 16;
    actor->fixedY = actor->y << 16;
    actor->fixedZ = actor->z << 16;
}

/* Puts the boss on its current table point (x and z). */
void Big_actor14_point_snap(OrbitActor *actor) {
    actor->x = Big_actor14_point_tbl[actor->point].x;
    actor->z = Big_actor14_point_tbl[actor->point].z;
    actor->fixedX = actor->x << 16;
    actor->fixedZ = actor->z << 16;
}

void Obj_move_by_heading(void *, s32, s32, s32);
void Obj_model_build_yaw();
void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
extern s32 D_8011A698[];
extern s32 D_8011A6A0[];
void Obj_anim_set_pose(u8 *, s32, s32);
s32 Obj_anim_step_pose();

typedef struct { s16 x, y, z, pad; } Vec16_80102F24;
typedef struct { s32 x, y, z, pad; } Vec32_80102F24;

typedef struct {
    u8 pad0[0x1C];
    u16 x, y, z;
} Part_80102F24;

typedef struct {
    u16 flags;
    s16 random;
    u8 pad4[4];
    u16 color;
    u8 padA[2];
    Vec16_80102F24 spot;
    s32 shade;
    u8 pad18[0x3C - 0x18];
    u16 turn;
    u8 pad3E[0x44 - 0x3E];
    Part_80102F24 *parts[2];
    s32 index;
} Work_80102F24;

typedef struct {
    u8 flags;
    u8 layer;
    u8 pad2[6];
    u8 routine;
    u8 pad9[0x14 - 9];
    Vec16_80102F24 pos;
    Vec32_80102F24 fixed;
    Vec16_80102F24 prevPos;
    Vec32_80102F24 prevFixed;
    u8 pad44[0x10];
    Vec16_80102F24 rot;
    Vec16_80102F24 prevRot;
    u16 savedAngle;
    u8 pad66[0xAC - 0x66];
    u8 action;
    u8 prevAction;
    u8 padAE[0x15E - 0xAE];
    s16 tint;
    u8 pad160[0x180 - 0x160];
    Vec16_80102F24 center;
    u8 pad188[8];
    Vec16_80102F24 joint;
    u8 pad198[0x328 - 0x198];
    Work_80102F24 work;
} Actor_80102F24;

#define actor ((Actor_80102F24 *)arg)
/* Entry of this actor, once a frame: keeps the last position and angles, runs
   the mode routine, sets or steps the animation and builds the model with the
   extra turn of the work record. Places its two effects to either side of a
   joint and, while bit 2 of the work flags is set, adds a hit sphere whose
   result lands in the hit record. */
void Actor02_main(void *arg) {
    extern void (*Actor02_mode_tbl[])();
    extern s16 Actor02_part_side_tbl[];
    Work_80102F24 *work;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->tint = 0x4210;
    actor->work.random = ((s32 (*)(void))rand)();
    Actor02_mode_tbl[actor->routine](actor);
    work = &actor->work;
    if (actor->prevAction != actor->action) {
        ((s32 (*)(void *, s32, s32))Obj_anim_set_pose)(actor, actor->action, 0);
    } else {
        ((s32 (*)(void *))Obj_anim_step_pose)(actor);
    }
    *(u16 *)0x1F80013A = work->turn;
    ((void (*)(void *))Obj_model_build_yaw)(actor);
    if (actor->flags & 2) {
        ((void (*)(void *, s32, s32, s32))Shadow_queue_obj)(actor, 0x30, 0x200, 0);
    }
    work->index = 0;
    do {
        *(Vec16_80102F24 *)&D_8011A698 = actor->pos;
        *(Vec32_80102F24 *)&D_8011A6A0 = actor->fixed;
        actor->savedAngle = actor->rot.y;
        actor->pos = actor->joint;
        actor->fixed.x = actor->pos.x << 16;
        actor->fixed.y = actor->pos.y << 16;
        actor->fixed.z = actor->pos.z << 16;
        actor->rot.y = (work->turn + actor->rot.y) & 0xFFF;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0, -0x200, Actor02_part_side_tbl[work->index]);
        work->parts[work->index]->x = actor->pos.x;
        work->parts[work->index]->y = actor->pos.y;
        work->parts[work->index]->z = actor->pos.z;
        actor->pos = *(Vec16_80102F24 *)&D_8011A698;
        actor->fixed = *(Vec32_80102F24 *)&D_8011A6A0;
        actor->rot.y = actor->savedAngle;
    } while (++work->index < 2);
    if ((actor->flags & 2) && (work->flags & 4)) {
        work->spot = actor->center;
        work->spot.y += 0x1E;
        ((void (*)(void *, s32, s32, s32, s32, s32 *, s32, s32, s32))Hit_sphere_add)(
            &work->spot, 0x50, 0, 0x8000, actor->layer, &work->shade, work->color | 0x4880000, 0x800000, 0);
    }
    work->shade = 0;
}
#undef actor

void Sight_probe_init(u8 *, s32, s32);
extern u8 D_80114BEC[];

/* Init mode: model, the box for the map test, sight probe and life (from the kind's
   parameter row). Looks up the object named by byte 0xD (the owner) and takes that
   object's two parts (its bytes 0xD and 0xE). Starts in play mode with action 0. */
void Actor02_init(u8 *actor) {
    u8 value;
    u8 index;
    u8 **table;

    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    actor[0] |= 2;
    Obj_model_set(actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    index = actor[2];
    *(s16 *)(actor + 0x328) = 0x26;
    *(s32 *)(actor + 0x32C) = 0;
    *(s32 *)(actor + 0x330) = 0;
    table = Actor_param_tbl;
    *(s32 *)(actor + 0x33C) = 0;
    *(s32 *)(actor + 0x340) = 0;
    Sight_probe_init(actor + 0x34C, table[index][0xF], -0x60);
    *(s16 *)(actor + 0x35C) = 0;
    *(s16 *)(actor + 0x35E) = 0;
    *(s16 *)(actor + 0x364) = 0;
    *(s16 *)(actor + 0x360) = 4;
    *(u8 **)(actor + 0x368) = ((void *(*)(s8))Obj_work_get)(*(s8 *)(actor + 0xD));
    *(u8 **)(actor + 0x36C) = ((void *(*)(s8))Obj_work_get)(*(s8 *)(*(u8 **)(actor + 0x368) + 0xD));
    *(u8 **)(actor + 0x370) = ((void *(*)(s8))Obj_work_get)(*(s8 *)(*(u8 **)(actor + 0x368) + 0xE));
    value = Actor_param_tbl[actor[2]][8];
    *(u8 **)(actor + 0x78) = D_80114BEC;
    *(s32 *)(actor + 0x10) = 0;
    actor[8] = 1;
    actor[9] = 0;
    *(s16 *)(actor + 0xA) = 0;
    *(s16 *)(actor + 0x6E) = value << 4;
    *(s16 *)(actor + 0xB0) = value << 4;
    *(s16 *)(actor + 0xB2) = value << 4;
    Obj_anim_set(actor, 0, 0);
    *(s16 *)(actor + 0x15E) = 0x4210;
}

RODATA_FILE(01);
extern M2C_UNK Player_pos;
void *Effect_alloc(void);
M2C_UNK Actor_free();
void Effect_free(void *work);
s16 Vec_turn_step(void *, M2C_UNK *, s16, M2C_UNK);
void Obj_drops_row_spawn();
s32 Actor02_damage_take(u8 *actor);
s32 Sight_probe_check_heading();

typedef struct {
    s16 x, y, z, w;
} Vec_801033E4;

typedef struct {
    u8 kind;
    u8 pad1;
    u8 size;
    u8 look;
    u8 pad4[0xB];
    u8 flags;
    u8 pad10[0x28];
    Vec_801033E4 pos;
} Object_801033E4;

typedef struct {
    u16 flags;
    u8 pad2[8];
    s16 rest;
    u8 padC[0x24 - 0xC];
    u8 sight[0x10];
    s16 wait;
    s16 total;
    s16 fuse;
    u8 pad3A[2];
    u16 turn;
    u8 pad3E[2];
    Object_801033E4 *base;
    void *partA;
    void *partB;
    u8 pad4C[4];
    Object_801033E4 *effect;
} Work_801033E4;

typedef struct {
    u8 pad0[9];
    u8 routine;
    s16 stage;
    u8 padC[8];
    Vec_801033E4 pos;
    u8 pad1C[0x56 - 0x1C];
    s16 angle;
    u8 pad58[0x64 - 0x58];
    s16 turnStep;
    u8 pad66[0x180 - 0x66];
    Vec_801033E4 centre;
    u8 pad188[0x328 - 0x188];
    Work_801033E4 work;
} Actor_801033E4;

/* Play mode: tests whether the player is seen, takes damage, turns the extra
   yaw toward the player (kept within 0x500 either side), runs the action and
   picks the next one when it reports done. When the death fuse of a killed actor
   runs out: explosion, drops, both parts freed, bit 1 of the owner's flags set. */
void Actor02_play(Actor_801033E4 *actor) {
    extern void (*Actor02_act_tbl[])();
    Work_801033E4 *work = &actor->work;
    s16 turn;

    if (((s32 (*)(void *, void *, s32))Sight_probe_check_heading)(work->sight, actor, (actor->angle + work->turn) & 0xFFF) != 0) {
        work->flags |= 0x100;
    } else {
        work->flags &= ~0x100;
    }
    if (work->flags & 2) {
        ((s32 (*)(void *))Actor02_damage_take)(actor);
    }
    turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, (void *)&Player_pos, (actor->angle + work->turn) & 0xFFF, 0x40);
    actor->turnStep = turn;
    if (((work->turn + turn + 0x500) & 0xFFF) < 0xA00) {
        work->turn += turn;
    }
    Actor02_act_tbl[actor->routine](actor);
    if (work->flags & 1) {
        switch (actor->routine) {
        case 6:
            actor->routine = 8;
            break;
        case 7:
            actor->routine = 9;
            break;
        case 4:
            actor->routine = 1;
            break;
        case 12:
            actor->routine = 3;
            break;
        case 0:
        case 3:
        case 11:
        case 13:
            if (work->flags & 0x100) {
                actor->routine = 4;
            } else {
                actor->routine = 0;
            }
            break;
        case 8:
        case 9:
            actor->routine = 4;
            break;
        default:
            actor->routine = 0;
            break;
        }
        actor->stage = 0;
        work->flags &= ~1;
    }
    if (work->wait != 0) {
        work->wait--;
    }
    if (work->rest != 0) {
        work->rest--;
    }
    if (work->total != 0) {
        work->total--;
    }
    if ((work->flags & 0x800) && --work->fuse < 0) {
        work->effect = ((void *(*)(void))Effect_alloc)();
        if (work->effect != 0) {
            work->effect->kind = 5;
            work->effect->size = 0x80;
            work->effect->look = 0x41;
            work->effect->pos = actor->pos;
        }
        ((void (*)(void *))Actor_free)(actor);
        ((void (*)(void *))Effect_free)(work->partA);
        ((void (*)(void *))Effect_free)(work->partB);
        work->base->flags |= 2;
        ((void (*)(void *, void *, s32))Obj_drops_row_spawn)(actor, &actor->centre, 0);
        ((void (*)(s32, void *))Sound_call2)(0xA1, &actor->centre);
    }
}

typedef struct { s16 x, y, z, pad; } Vec16_80101580;

typedef struct {
    u8 kind, pad1, size, look;
    u8 pad4[0x34];
    Vec16_80101580 pos;
} Effect_80101580;

typedef struct {
    u8 pad0[0xF];
    u8 flags;
} Target_80101580;

typedef struct {
    u16 flags;
    u8 spin, pad3;
    u8 pad4[6];
    s16 wait;
    u8 padC[0x2A];
    s16 fuse;
    u8 pad38[4];
    u16 turn;
    u8 pad3E[2];
    Target_80101580 *target;
    void *parts[2];
    u8 pad4C[4];
    Effect_80101580 *effect;
} Work_80101580;

typedef struct {
    u8 pad0[9];
    u8 routine, stage, step;
    u8 padC[8];
    Vec16_80101580 pos;
    u8 pad1C[0x180 - 0x1C];
    Vec16_80101580 centre;
    u8 pad188[0x328 - 0x188];
    Work_80101580 work;
} Actor_80101580;

/* Mode 4: the extra yaw spins on by 0x80 plus a random step every frame while
   the actions go on without looking for the player; a finished action leads to
   action 2 (or 8 and 9 after a hit). Dies on the fuse like play mode.
   What puts the actor in this mode is outside this function. */
void Actor02_spin(Actor_80101580 *actor) {
    extern void (*Actor02_act_tbl[])();
    Work_80101580 *work = &actor->work;

    if (work->flags & 2) {
        ((s32 (*)())Actor02_damage_take)();
    }
    work->turn = (work->turn - 0x80 - work->spin) & 0xFFF;
    Actor02_act_tbl[actor->routine](actor);
    if (work->flags & 1) {
        switch (actor->routine) {
        case 6:
            actor->routine = 8;
            break;
        case 7:
            actor->routine = 9;
            break;
        default:
            actor->routine = 2;
            break;
        }
        *(s16 *)&actor->stage = 0;
        work->flags &= ~1;
    }
    if (work->wait != 0) {
        work->wait--;
    }
    if ((work->flags & 0x800) && --work->fuse < 0) {
        work->effect = ((void *(*)(void))Effect_alloc)();
        if (work->effect != 0) {
            work->effect->kind = 5;
            work->effect->size = 0x80;
            work->effect->look = 0x41;
            work->effect->pos = actor->pos;
        }
        ((void (*)(void *))Actor_free)(actor);
        ((void (*)(void *))Effect_free)(work->parts[0]);
        ((void (*)(void *))Effect_free)(work->parts[1]);
        work->target->flags |= 2;
        ((void (*)(void *, void *, s32))Obj_drops_row_spawn)(actor, &actor->centre, 1);
        ((void (*)(s32, void *))Sound_call2)(0xA1, &actor->centre);
    }
}

M2C_UNK Actor_free();

/* Free mode: frees the actor and its two effect parts. */
void Actor02_free(void *actor) {
    Actor_free();
    Effect_free(M2C_FIELD(actor, void **, 0x36C));
    Effect_free(M2C_FIELD(actor, void **, 0x370));
}

/* Waits 30 frames with animation 0, then reports done. */
void Actor02_act_wait(u8 *actor) {
    u16 *state = (u16 *)(actor + 0x328);

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0;
        *(s16 *)(actor + 0x32c) = 0x1E;
        *(s16 *)(actor + 0x330) = 0;
    case 1:
        if (--*(s16 *)&state[2] < 0) {
            state[0] |= 1;
        }
        break;
    }
}

extern u8 Player_work[];
s32 Obj_ground_height_get(u8 *);
M2C_UNK Vec_move_by_heading(void *, void *, s16, M2C_UNK, s32, s32);
s8 *Shot_alloc();
s16 Vec_turn_step(void *, M2C_UNK *, s16, M2C_UNK);
s32 Vec_facing_check_fixed(void *, s32, s32, void *, s32, s32);
s32 Obj_map_collide();
s32 Actor02_jump_turn_pick();

typedef struct { s16 x, y, z, pad; } Vec16_80103920;
typedef struct { s32 x, y, z, pad; } Fine_80103920;

typedef struct {
    u8 active;
    u8 pad1;
    u8 kind, variant;
    u8 pad4[5];
    u8 state;
    u8 padA[5];
    u8 events;
    u8 pad10[4];
    Vec16_80103920 pos;
    Fine_80103920 fine;
    u8 pad2C[0x2A];
    s16 angle;
    u8 pad58[0xC];
    s16 turn;
} Body_80103920;

typedef struct {
    u16 flags, seed;
    u8 pad4[4];
    s16 pause;
    u8 padA[0xA];
    s32 hit;
    u8 pad18[0x1C];
    s16 shotWait, rushWait;
    u8 pad38[4];
    u16 aim;
    u8 pad3E[2];
    Body_80103920 *parts[3];
    u8 pad4C[8];
    Body_80103920 *shot;
    Body_80103920 *target;
    s32 touch;
} Work_80103920;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[5];
    u8 stage, step, count;
    u8 padC[8];
    Vec16_80103920 pos;
    Fine_80103920 fine;
    Vec16_80103920 oldPos;
    Fine_80103920 oldFine;
    u8 pad44[0x12];
    s16 angle;
    u8 pad58[0xC];
    s16 turn;
    u8 pad66[0x1A];
    u32 distance;
    u8 pad84[0x20];
    u8 height;
    u8 padA5;
    s8 frame;
    u8 padA7[5];
    u8 action;
    u8 padAD[0x328 - 0xAD];
    Work_80103920 work;
} Actor_80103920;

/* Walks toward the player. Goes to another action when the floor height jumps,
   when it touches a wall or when the player is close. Variant 0 also turns to the
   player when a long timer ends, and may start the side jump with a shot when
   the two face each other. Variant 1 fires a shot (kind 9) while walking. */
void Actor02_act_chase(void *arg) {
    Actor_80103920 *actor = arg;
    Work_80103920 *work = &actor->work;
    s32 y;

    work->target = (Body_80103920 *)&Player_work;
    if (work->hit & 0x2000000) {
        work->pause = 0;
    }
    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->action = 1;
        work->pause = 0;
        work->rushWait = (work->seed & 0x1F) + 0x10;
        if (actor->kind == 0) {
            work->shotWait = 0x12C;
        }
    case 1:
        if (actor->frame == 2) {
            ((void (*)(s32, void *))Sound_call2)(0xB6, &actor->pos);
        }
        actor->turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, &work->target->pos, actor->angle, 0x10);
        actor->angle = (actor->angle + actor->turn) & 0xFFF;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x100, 0, 0);
        work->touch = ((s32 (*)(void *))Obj_map_collide)(actor);
        y = ((s32 (*)(void *))Obj_ground_height_get)(actor);
        actor->pos.y = y;
        actor->fine.y = y << 16;
        if (actor->pos.y - actor->oldPos.y >= 0 ? actor->pos.y - actor->oldPos.y > 0x20 : actor->oldPos.y - actor->pos.y > 0x20) {
            actor->stage = 0xA;
            *(s16 *)&actor->step = 0;
            actor->pos.y = actor->oldPos.y;
            actor->fine.y = actor->oldFine.y;
            break;
        }
        if (work->touch & 0xF00) {
            actor->pos = actor->oldPos;
            actor->fine = actor->oldFine;
            actor->stage = 0xB;
            *(s16 *)&actor->step = 0;
            break;
        }
        if (actor->kind == 0 && work->shotWait == 0) {
            actor->stage = 4;
            *(s16 *)&actor->step = 0;
            break;
        }
        if (actor->distance <= 0x1FFFF) {
            actor->stage = 0xC;
            *(s16 *)&actor->step = 0;
            if (actor->height < 0xF) {
                work->flags |= 8;
            } else {
                work->flags &= ~8;
            }
            break;
        }
        if (actor->kind == 0 && work->rushWait == 0
            && ((s32 (*)(void *, s32, s32, void *, s32, s32))Vec_facing_check_fixed)(&actor->fine, actor->angle, 0x100, &work->target->fine, work->target->angle, 0x100)) {
            switch (((s32 (*)(void *))Actor02_jump_turn_pick)(actor)) {
            case 0:
                work->flags |= 0x40;
            case 1:
                actor->stage = 0xC;
                *(s16 *)&actor->step = 0;
                work->flags |= 0x200;
                if (actor->height < 0xF) {
                    work->flags |= 8;
                } else {
                    work->flags &= ~8;
                }
                break;
            }
        }
        if (actor->kind == 1 && work->shotWait == 0
            && ((s32 (*)(void *, s32, s32, void *, s32, s32))Vec_facing_check_fixed)(&actor->fine, (actor->angle + work->aim) & 0xFFF, 0x18, &work->target->fine, work->target->angle, 0x300)) {
            work->shot = ((Body_80103920 *(*)(void))Shot_alloc)();
            if (work->shot != NULL) {
                work->shot->active = 1;
                work->shot->kind = 9;
                work->shot->variant = 0;
                work->shot->pos = actor->pos;
                work->shot->fine = actor->fine;
                ((void (*)(void *, void *, s32, s32, s32, s32))Vec_move_by_heading)(&work->shot->pos, &work->shot->fine, (actor->angle + work->aim) & 0xFFF, 0x6E0, -0xD00, 0);
                work->shot->turn = actor->angle;
                work->shotWait = 0x3C;
                work->parts[0]->events |= 1;
                work->parts[1]->state = 0;
                work->parts[2]->state = 0;
            }
        }
        break;
    }
}

#include "stage_effect_vec.h"
extern u8 Player_work[];
#define HEIGHT_GAP(x) ((x) < 0 ? -(x) : (x))
/* Runs straight ahead, twice the walking speed, while the player is seen; done
   when sight is lost. While it runs, its body carries the contact attack of the
   parameter row. A step in floor height, a wall or touching the player (hit bit
   0x2000000) ends it early. So does running on past the player: far away and
   heading away from the player, it goes to action 13. */
void Actor02_act_run(u8 *actor) {
    u8 *state = actor + 0x328;
    s16 height;

    *(u8 **)(actor + 0x380) = Player_work;
    if (*(s32 *)(actor + 0x33C) & 0x2000000) {
        *(s16 *)(actor + 0x330) = 0;
    }
    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 2;
        *(s16 *)(actor + 0x330) = Actor_param_tbl[actor[2]][0xA];
    case 1:
        if (*(s8 *)(actor + 0xA6) == 2) {
            Sound_call2(0xB6, actor + 0x14);
        }
        if (!(*(u16 *)state & 0x100)) {
            *(u16 *)state |= 1;
            break;
        }
        Obj_move_by_heading(actor, 0x200, 0, 0);
        *(s32 *)(state + 0x5C) = Obj_map_collide((UpdateActor *)actor);
        height = Obj_ground_height_get(actor);
        *(s16 *)(actor + 0x16) = height;
        *(s32 *)(actor + 0x20) = height << 16;
        if (HEIGHT_GAP(*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E)) > 0x20) {
            actor[9] = 0xA;
            *(s16 *)(actor + 0xA) = 0;
            *(u16 *)(actor + 0x16) = *(u16 *)(actor + 0x2E);
            *(s32 *)(actor + 0x20) = *(s32 *)(actor + 0x38);
        } else if ((*(s32 *)(state + 0x5C) & 0xF00) || (*(s32 *)(state + 0x14) & 0x2000000)) {
            *(EffectVecS *)(actor + 0x14) = *(EffectVecS *)(actor + 0x2C);
            *(EffectVecL *)(actor + 0x1C) = *(EffectVecL *)(actor + 0x34);
            actor[9] = 0xB;
            *(s16 *)(actor + 0xA) = 0;
        } else if (*(u32 *)(actor + 0x80) > 0x480000) {
            u8 *target = *(u8 **)(state + 0x58);

            if (Vec_facing_away_check_fixed(target + 0x1C, *(s16 *)(target + 0x56), 0x800, actor + 0x1C,
                              *(s16 *)(actor + 0x56), 0x400)) {
                actor[9] = 0xD;
                *(s16 *)(actor + 0xA) = 0;
                if (*(s8 *)(actor + 0xA6) == 1) {
                    *(u16 *)state |= 8;
                } else {
                    *(u16 *)state &= 0xFFF7;
                }
            }
        }
        break;
    }
}

/* Holds animation 0 and never reports done; only damage (or a change from
   outside) ends it. */
void Actor02_act_hold(void *actor) {
    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        M2C_FIELD(actor, u8 *, 0xA) = 1U;
        M2C_FIELD(actor, s8 *, 0xAC) = 0;
        M2C_FIELD(actor, s16 *, 0x330) = 0;
    }
}

s16 Vec_turn_step(void *, M2C_UNK *, s16, M2C_UNK);

/* Turns toward the player over a few frames with animation 5. Also sets bit 0 of
   the owner's flags and puts the owner's two parts back to action 0. */
void Actor02_act_turn(u8 *actor) {
    u8 *st = actor + 0x328;
    s32 speed;

    *(u8 **)(actor + 0x380) = Player_work;
    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 5;
        *(s16 *)(actor + 0x66) = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor + 0x14, *(u8 **)(actor + 0x380) + 0x14, *(s16 *)(actor + 0x56), 0x800) >> 2;
        *(s16 *)(actor + 0x32C) = 4;
        *(s16 *)(actor + 0x330) = 0;
        (*(u8 **)(actor + 0x368))[0xF] |= 1;
        (*(u8 **)(actor + 0x36C))[9] = 0;
        (*(u8 **)(actor + 0x370))[9] = 0;
    case 1:
        if (--*(s16 *)(st + 4) < 0) {
            *(u16 *)st |= 1;
        }
        speed = *(s16 *)(actor + 0x66);
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, (M2C_UNK *)(*(u8 **)(st + 0x58) + 0x14), *(s16 *)(actor + 0x56), speed < 0 ? -speed : speed)) & 0xFFF;
        break;
    }
}

/* Turns 0x80 a frame for 16 frames (half a turn), then reports done. */
void Actor02_act_turn_half(u8 *actor) {
    u16 *state = (u16 *)(actor + 0x328);

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 5;
        *(s16 *)(actor + 0x32C) = 0x10;
        *(s16 *)(actor + 0x330) = 0;
    case 1:
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + 0x80) & 0xFFF;
        if ((s16)--state[2] <= 0) {
            state[0] |= 1;
        }
        break;
    }
}

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer;
    u8 pad6[2];
    s16 count;
    u8 padA[0x52];
    s32 hit;
} Work_80102050;
typedef struct {
    u8 pad0[0xA];
    u8 stage;
    u8 padB[0x39];
    s16 speedX, speedY;
    u8 pad48[0xE];
    s16 angle;
    u8 pad58[0x16];
    s16 life;
    u8 pad70[0x3C];
    u8 anim;
    u8 padAD[0x328 - 0xAD];
    Work_80102050 work;
} Actor_80102050;

/* Hurt, knocked backward: flies, lands, slides and lies for a moment. A move
   result of 0xF00 is a wall, 0x1000 the ground. Clears the bit that lets hits
   stagger it, and with no life left also the bit for the hit sphere. */
void Actor02_act_hurt_back(void *arg) {
    Actor_80102050 *actor = arg;
    Work_80102050 *work = &actor->work;

    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->anim = 0x20;
        work->count = 0;
        work->flags &= ~0x20;
        actor->angle &= 0xFFF;
        if (actor->life <= 0) {
            work->flags &= ~4;
        }
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, -0x460, 0, 0);
        ((s32 (*)(void *))Obj_map_collide)(actor);
        break;
    case 1:
        actor->stage = 2;
        actor->speedX = -0x190;
        actor->speedY = 0;
        work->timer = 3;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speedX, -0x960, 0);
        ((s32 (*)(void *))Obj_map_collide)(actor);
        break;
    case 2:
        if (--work->timer < 0) {
            actor->stage = 3;
            actor->speedY = 0x158;
        }
    case 3:
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speedX, actor->speedY, 0);
        work->hit = ((s32 (*)(void *))Obj_map_collide)(actor);
        if (work->hit) {
            if (work->hit & 0xF00) {
                actor->speedX = 0;
            }
            if (work->hit & 0x1000) {
                actor->anim = 0x21;
                actor->stage = 4;
                actor->speedX = -0xA0;
                actor->speedY = 0;
                work->timer = 6;
            }
        }
        break;
    case 4:
        if (work->timer != 0) {
            work->timer--;
        }
        actor->speedY = (3 - work->timer) << 4;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speedX, actor->speedY * 0x10, 0);
        work->hit = ((s32 (*)(void *))Obj_map_collide)(actor);
        if (work->hit) {
            if (work->hit & 0xF00) {
                actor->speedX = 0;
            }
            if (work->hit & 0x1000) {
                actor->stage = 5;
                work->timer = 0xA;
            }
        }
        break;
    case 5:
        if (--work->timer < 0) {
            work->flags |= 1;
        }
        break;
    }
}

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer;
    u8 pad6[2];
    s16 count;
    u8 padA[0x52];
    s32 hit;
} Work_80102288;
typedef struct {
    u8 pad0[0xA];
    u8 stage;
    u8 padB[0x39];
    s16 speedX, speedY;
    u8 pad48[0xE];
    s16 angle;
    u8 pad58[0x16];
    s16 life;
    u8 pad70[0x3C];
    u8 anim;
    u8 padAD[0x328 - 0xAD];
    Work_80102288 work;
} Actor_80102288;

/* Hurt, knocked forward: the mirror of action 6 (flies, lands, slides and lies
   for a moment). */
void Actor02_act_hurt_forward(void *arg) {
    Actor_80102288 *actor = arg;
    Work_80102288 *work = &actor->work;

    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->anim = 0x1E;
        work->count = 0;
        work->flags &= ~0x20;
        actor->angle &= 0xFFF;
        if (actor->life <= 0) {
            work->flags &= ~4;
        }
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x460, 0, 0);
        ((s32 (*)(void *))Obj_map_collide)(actor);
        break;
    case 1:
        actor->stage = 2;
        actor->speedX = 0x190;
        actor->speedY = 0;
        work->timer = 3;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speedX, -0x960, 0);
        ((s32 (*)(void *))Obj_map_collide)(actor);
        break;
    case 2:
        if (--work->timer < 0) {
            actor->stage = 3;
            actor->speedY = 0x158;
        }
    case 3:
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speedX, actor->speedY, 0);
        work->hit = ((s32 (*)(void *))Obj_map_collide)(actor);
        if (work->hit) {
            if (work->hit & 0xF00) {
                actor->speedX = 0;
            }
            if (work->hit & 0x1000) {
                actor->anim = 0x1F;
                actor->stage = 4;
                actor->speedX = 0xA0;
                actor->speedY = 0;
                work->timer = 6;
            }
        }
        break;
    case 4:
        if (work->timer != 0) {
            work->timer--;
        }
        actor->speedY = (3 - work->timer) << 4;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speedX, actor->speedY * 0x10, 0);
        work->hit = ((s32 (*)(void *))Obj_map_collide)(actor);
        if (work->hit) {
            if (work->hit & 0xF00) {
                actor->speedX = 0;
            }
            if (work->hit & 0x1000) {
                actor->stage = 5;
                work->timer = 0xA;
            }
        }
        break;
    case 5:
        if (--work->timer < 0) {
            work->flags |= 1;
        }
        break;
    }
}

/* Gets up after the backward knock: two waits, ten frames moving forward, one more
   wait, then done. Sets the bit that lets hits stagger it again. */
void Actor02_act_rise_back(void *arg) {
    u8 *actor = arg;
    u8 *work = actor + 0x328;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0x1C;
        *(s16 *)(work + 4) = 7;
        *(s16 *)(work + 8) = 0;
    case 1:
        if (--*(s16 *)(work + 4) < 0) {
            actor[0xA] = 2;
            *(s16 *)(work + 4) = 6;
        } else {
            break;
        }
    case 2:
        if (--*(s16 *)(work + 4) < 0) {
            actor[0xA] = 3;
            *(s16 *)(work + 4) = 0xA;
        } else {
            break;
        }
    case 3:
        if (--*(s16 *)(work + 4) < 0) {
            actor[0xA] = 4;
            *(s16 *)(work + 4) = 7;
        } else {
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0xF0, 0, 0);
            ((s32 (*)(void *))Obj_map_collide)(actor);
            *(s32 *)(actor + 0x20) = (*(s16 *)(actor + 0x16) = ((s32 (*)(void *))Obj_ground_height_get)(actor)) << 16;
            if (*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E) >= 0
                    ? *(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E) > 0x20
                    : *(s16 *)(actor + 0x2E) - *(s16 *)(actor + 0x16) > 0x20) {
                actor[9] = 0xA;
                *(s16 *)(actor + 0xA) = 0;
                *(u16 *)(actor + 0x16) = *(u16 *)(actor + 0x2E);
                *(s32 *)(actor + 0x20) = *(s32 *)(actor + 0x38);
            }
            break;
        }
    case 4:
        if (--*(s16 *)(work + 4) < 0) {
            *(u16 *)work |= 0x21;
        }
        break;
    }
}

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer, move, pause;
} Work_8010265C;

typedef struct {
    u8 pad0[9];
    u8 routine, stage, step;
    u8 padC[8];
    s16 x;
    s16 y;
    s16 z, pad1A;
    s32 fixedX, fixedY, fixedZ, pad28;
    s16 prevX, prevY, prevZ, pad32;
    s32 prevFixedX, prevFixedY, prevFixedZ, pad40;
    u8 pad44[0xAC - 0x44];
    u8 action;
    u8 padAD[0x328 - 0xAD];
    Work_8010265C work;
} Actor_8010265C;

#define ABS_8010265C(x) ((x) < 0 ? -(x) : (x))

/* Moves the actor along the way it faces and puts it on the ground. If the
   ground changed height by more than 32 it goes back up and starts to fall. */
#define SLIDE_8010265C(actor, speed) \
    ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, speed, 0, 0); \
    ((s32 (*)(void *))Obj_map_collide)(actor); \
    actor->y = ((s32 (*)(void *))Obj_ground_height_get)(actor); \
    actor->fixedY = actor->y << 16; \
    if (ABS_8010265C(actor->y - actor->prevY) > 0x20) { \
        actor->routine = 0xA; \
        *(s16 *)&actor->stage = 0; \
        actor->y = actor->prevY; \
        actor->fixedY = actor->prevFixedY; \
    }

/* Gets up after the forward knock: backs up slowly, waits, backs up faster,
   then done. Sets the bit that lets hits stagger it again. */
void Actor02_act_rise_forward(Actor_8010265C *actor) {
    Work_8010265C *work = &actor->work;

    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 0x1D;
        work->timer = 0xD;
        work->pause = 0;
    case 1:
        if (--work->timer < 0) {
            actor->stage = 2;
            work->timer = 3;
        } else {
            SLIDE_8010265C(actor, -0x50);
            break;
        }
    case 2:
        if (--work->timer >= 0) {
            break;
        }
        actor->stage = 3;
        work->timer = 8;
    case 3:
        if (--work->timer >= 0) {
            break;
        }
        actor->stage = 4;
        work->timer = 4;
        break;
    case 4:
        if (--work->timer < 0) {
            work->flags |= 0x21;
        }
        SLIDE_8010265C(actor, -0x80);
        break;
    }
}
#undef ABS_8010265C
#undef SLIDE_8010265C

typedef struct { s16 x, y, z, pad; } Vec16_80102844;

typedef struct {
    u8 pad0[0x14];
    Vec16_80102844 pos;
} Target_80102844;

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer, move, pause;
    u8 padA[0x58 - 0xA];
    Target_80102844 *target;
} Work_80102844;

typedef struct {
    u8 pad0[0xA];
    u8 stage, step;
    u8 padC[8];
    Vec16_80102844 pos;
    u8 pad1C[0x46 - 0x1C];
    s16 rise;
    u8 pad48[0x56 - 0x48];
    s16 angle;
    u8 pad58[0x66 - 0x58];
    s16 turn;
    u8 pad68[0xAC - 0x68];
    u8 action;
    u8 padAD[0x328 - 0xAD];
    Work_80102844 work;
} Actor_80102844;

/* Falls: gathers downward speed for ten frames until it touches the ground,
   then turns toward the player in three steps. Entered from moves that find the
   floor height changed by more than 32. */
void Actor02_act_fall(Actor_80102844 *actor) {
    Work_80102844 *work = &actor->work;

    work->target = (Target_80102844 *)&Player_work;
    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 0x11;
        work->timer = 0xA;
        work->pause = 0;
    case 1:
        if (--work->timer < 0) {
            actor->stage = 2;
        } else {
            actor->rise = 0xA - work->timer;
        }
    case 2:
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0, actor->rise << 7, 0);
        if (!(((s32 (*)(void *))Obj_map_collide)(actor) & 0x1000)) {
            break;
        }
        actor->stage = 3;
        actor->action = 0x12;
        work->timer = 3;
    case 3:
        if (--work->timer >= 0) {
            break;
        }
        actor->stage = 4;
        actor->turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(
            &actor->pos, &work->target->pos, actor->angle, 0x800) / 3;
        work->timer = 3;
    case 4:
        if (--work->timer < 0) {
            work->flags |= 1;
        }
        actor->angle = (actor->angle + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(
            &actor->pos, &work->target->pos, actor->angle,
            actor->turn < 0 ? -actor->turn : actor->turn)) & 0xFFF;
        break;
    }
}

#include "stage_work_1029f0.h"

/* Backs off for 13 frames, stands for 6 and reports done. The walk and the run
   come here when they touch a wall, the run also when it touches the player. */
void Actor02_act_back_off(u8 *actor) {
    Work1029F0 *work = (Work1029F0 *)(actor + 0x328);

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0x13;
        *(s16 *)(actor + 0x32C) = 0xD;
        *(s16 *)(actor + 0x330) = 0;
    case 1:
        if ((s16)--work->timer < 0) {
            actor[0xA] = 2;
            actor[0xAC] = 0;
            work->timer = 6;
        } else {
            Obj_move_by_heading(actor, -0xF0, 0, 0);
            Obj_map_collide((UpdateActor *)actor);
            *(s32 *)(actor + 0x20) = (*(s16 *)(actor + 0x16) = Obj_ground_height_get(actor)) << 16;
            if (*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E) >= 0
                    ? *(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E) > 0x20
                    : *(s16 *)(actor + 0x2E) - *(s16 *)(actor + 0x16) > 0x20) {
                actor[9] = 0xA;
                *(s16 *)(actor + 0xA) = 0;
                *(u16 *)(actor + 0x16) = *(u16 *)(actor + 0x2E);
                *(s32 *)(actor + 0x20) = *(s32 *)(actor + 0x38);
            }
            break;
        }
    case 2:
        if ((s16)--work->timer < 0) {
            work->flags |= 1;
        }
        break;
    }
}

typedef struct { s16 x, y, z, w; } Vec16_80102B4C;
typedef struct { s32 x, y, z, w; } Vec32_80102B4C;
typedef struct {
    u8 active;
    u8 pad1;
    u8 kind, mode;
    u8 pad4[5];
    u8 routine;
    u8 padA[5];
    u8 flags;
    u8 pad10[4];
    Vec16_80102B4C pos;
    Vec32_80102B4C pos32;
    u8 pad2C[0x2A];
    s16 angle;
    u8 pad58[0xC];
    s16 heading;
} Part_80102B4C;
typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer;
    u8 pad6[2];
    s16 count;
    u8 padA[0x32];
    u16 turn;
    u8 pad3E[2];
    Part_80102B4C *arm, *left, *right;
    u8 pad4C[8];
    Part_80102B4C *shot;
    Part_80102B4C *player;
} Work_80102B4C;
typedef struct {
    u8 pad0[9];
    u8 routine, stage, step;
    u8 padC[8];
    Vec16_80102B4C pos;
    Vec32_80102B4C pos32;
    Vec16_80102B4C oldPos;
    Vec32_80102B4C oldPos32;
    s16 speedX, speedY, speedZ;
    u8 pad4A[0xC];
    s16 angle;
    u8 pad58[0x54];
    u8 anim;
    u8 padAD[0x328 - 0xAD];
    Work_80102B4C work;
} Actor_80102B4C;

/* Side jump, to the side chosen by bit 3 of the work flags: a short run, the
   leap, and a shot (kind 9) on landing if one is pending and the player is in
   line. With bit 6 it ends by turning a quarter round. */
void Actor02_act_jump_side(void *arg) {
    Actor_80102B4C *actor = arg;
    Work_80102B4C *work = &actor->work;
    Part_80102B4C *shot;

    work->player = (Part_80102B4C *)&Player_work;
    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        if (work->flags & 8) {
            actor->anim = 0x18;
            actor->speedZ = -0x1C;
        } else {
            actor->anim = 0x14;
            actor->speedZ = 0x1C;
        }
        work->timer = 5;
        work->count = 0;
    case 1:
        if (--work->timer < 0) {
            actor->stage = 2;
            actor->anim++;
            work->timer = 0xA;
            ((void (*)(s32, void *))Sound_call2)(0xB7, &actor->pos);
        } else {
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x200, 0, 0);
            ((s32 (*)(void *))Obj_map_collide)(actor);
            actor->pos.y = ((s32 (*)(void *))Obj_ground_height_get)(actor);
            actor->pos32.y = actor->pos.y << 16;
            if (actor->pos.y - actor->oldPos.y >= 0 ? actor->pos.y - actor->oldPos.y > 0x20
                                                    : actor->oldPos.y - actor->pos.y > 0x20) {
                actor->routine = 0xA;
                *(s16 *)&actor->stage = 0;
                actor->pos.y = actor->oldPos.y;
                actor->pos32.y = actor->oldPos32.y;
            }
        }
        break;
    case 2:
        work->timer--;
        actor->speedY = (5 - work->timer) << 2;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0, actor->speedY * 0x10, actor->speedZ * 0x10);
        if (((s32 (*)(void *))Obj_map_collide)(actor) & 0x1000) {
            ((void (*)(s32, void *))Sound_call2)(0xB8, &actor->pos);
            if (work->flags & 0x200) {
                if (((s32 (*)(void *, s32, s32, void *, s32, s32))Vec_facing_check_fixed)(&actor->pos32, (actor->angle + work->turn) & 0xFFF, 0x18,
                        &work->player->pos32, work->player->angle, 0x300)) {
                    work->flags &= ~0x200;
                    shot = ((Part_80102B4C *(*)(void))Shot_alloc)();
                    work->shot = shot;
                    if (shot != NULL) {
                        work->shot->active = 1;
                        work->shot->kind = 9;
                        work->shot->mode = 0;
                        work->shot->pos = actor->pos;
                        work->shot->pos32 = actor->pos32;
                        ((void (*)(void *, void *, s32, s32, s32, s32))Vec_move_by_heading)(&work->shot->pos, &work->shot->pos32,
                            (actor->angle + work->turn) & 0xFFF, 0x6E0, -0xD00, 0);
                        work->shot->heading = actor->angle;
                        work->arm->flags |= 1;
                        work->left->routine = 0;
                        work->right->routine = 0;
                    }
                }
            }
            actor->stage = 3;
            actor->anim++;
            work->timer = 4;
        }
        break;
    case 3:
        if (--work->timer < 0 && (work->flags & 0x40)) {
            actor->stage = 4;
            work->timer = 0xF;
        }
    case 4:
        if (--work->timer < 0) {
            work->flags |= 1;
            if (work->flags & 0x40) {
                if (work->flags & 8) {
                    actor->angle += 0x400;
                } else {
                    actor->angle -= 0x400;
                }
                actor->angle &= 0xFFF;
            }
            work->flags &= ~0x40;
        }
        break;
    }
}

s32 Obj_ground_height_get(u8 *);
void Obj_move_by_heading(void *, s32, s32, s32);
s32 Obj_map_collide(UpdateActor *);

/* Ends a run: goes on a few frames, waits, then turns toward the player in
   a few frames. A step in floor height or a wall ends it early. */
void Actor02_act_run_stop(u8 *actor) {
    u8 *state = actor + 0x328;
    s16 height;
    s32 turn;

    *(u8 **)(actor + 0x380) = Player_work;
    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        if (*(u16 *)(actor + 0x328) & 8) {
            actor[0xAC] = 0x1B;
        } else {
            actor[0xAC] = 0x17;
        }
        *(s16 *)(state + 4) = 6;
        *(s16 *)(state + 8) = 0;
    case 1:
        if ((s16)--*(u16 *)(state + 4) < 0) {
            actor[0xA] = 2;
            *(s16 *)(state + 4) = 4;
        } else {
            Obj_move_by_heading(actor, 0x180, 0, 0);
            *(s32 *)(state + 0x5C) = Obj_map_collide((UpdateActor *)actor);
            height = Obj_ground_height_get(actor);
            *(s16 *)(actor + 0x16) = height;
            *(s32 *)(actor + 0x20) = height << 16;
            if ((*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E) < 0
                     ? *(s16 *)(actor + 0x2E) - *(s16 *)(actor + 0x16)
                     : *(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E)) > 0x20) {
                actor[9] = 0xA;
                *(u16 *)(actor + 0xA) = 0;
                *(u16 *)(actor + 0x16) = *(u16 *)(actor + 0x2E);
                *(s32 *)(actor + 0x20) = *(s32 *)(actor + 0x38);
            } else if (*(s32 *)(state + 0x5C) & 0xF00) {
                actor[9] = 0xB;
                *(u16 *)(actor + 0xA) = 0;
            }
            break;
        }
    case 2:
        if ((s16)--*(u16 *)(state + 4) >= 0) {
            break;
        }
        actor[0xA] = 3;
        *(s16 *)(actor + 0x66) =
            ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor + 0x14, (M2C_UNK *)(*(u8 **)(state + 0x58) + 0x14), *(s16 *)(actor + 0x56), 0x800) / 3;
        *(s16 *)(state + 4) = 3;
    case 3:
        if ((s16)--*(u16 *)(state + 4) < 0) {
            *(u16 *)state |= 1;
        }
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor + 0x14, (M2C_UNK *)(*(u8 **)(state + 0x58) + 0x14), *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x66) < 0 ? -*(s16 *)(actor + 0x66) : *(s16 *)(actor + 0x66))) & 0xFFF;
        break;
    }
}

extern u8 Actor02_jump_turn_weight_tbl[];

/* Picks how the side jump goes: draws a number 0 to 15 from the frame's random
   value against a table of weights and returns the row reached. The caller's
   case 0 turns a quarter round after the jump, case 1 does not. */
s32 Actor02_jump_turn_pick(u8 *actor) {
    u8 *sub = actor + 0x328;
    u8 *times = Actor02_jump_turn_weight_tbl;

    *(u16 *) (actor + 0x64) = 0;
    *(s32 *) (actor + 0x374) = 0;
    for (; *(s32 *) (sub + 0x4C) < 2; (*(s32 *) (sub + 0x4C))++) {
        *(u16 *) (actor + 0x64) += *(u8 *) (*(s32 *) (sub + 0x4C) + (s32) times);
        if ((*(u16 *) (sub + 2) & 0xF) < *(s16 *) (actor + 0x64)) {
            break;
        }
    }
    return *(s32 *) (sub + 0x4C);
}

/* Takes the damage waiting in the hit record. Life gone starts the death fuse.
   While the actor can be staggered, damage adds up (one point wears off a frame
   in play mode); at the parameter row's limit, or on a strong hit, it goes to
   action 6 or 7 by the side the hit came from. The hit record gives that side as
   the point of contact (bit 0 of 0x34A set) or as a direction. Damage without a
   type bit in 0x38000000 only makes a sound. Always returns 1. */
s32 Actor02_damage_take(u8 *actor) {
    extern u8 D_80114C00[];
    s32 Vec_heading(void *, void *);
    M2C_UNK Sound_call2(M2C_UNK, void *);
    u8 *state = actor + 0x328;

    *(s32 *)(actor + 0x374) = *(u32 *)(actor + 0x33C) & 0xFFFFFF;
    if (*(s32 *)(actor + 0x374) != 0) {
        if (*(u32 *)(actor + 0x33C) & 0x38000000) {
            *(u16 *)(actor + 0xB2) = *(u16 *)(actor + 0x6E);
            *(u16 *)(actor + 0x6E) -= *(s32 *)(actor + 0x374);
            if (*(s16 *)(actor + 0x6E) <= 0) {
                *(u16 *)(actor + 0x328) = (*(u16 *)(actor + 0x328) & 0xFFFD) | 0x820;
                *(s32 *)(actor + 0x374) = Actor_param_tbl[actor[2]][9];
            }
            if (*(u16 *)(actor + 0x328) & 0x20) {
                *(u16 *)(actor + 0x332) += *(s32 *)(actor + 0x374);
                if ((*(u32 *)(actor + 0x33C) & 0x20000000) || *(s16 *)(actor + 0x332) >= Actor_param_tbl[actor[2]][9]) {
                    Sound_call2(0xA2, actor + 0x14);
                    if (*(u16 *)(actor + 0x34A) & 1) {
                        *(s16 *)(actor + 0x64) = Vec_heading(actor + 0x14, actor + 0x344);
                        if (((*(s16 *)(actor + 0x56) - *(s16 *)(actor + 0x64) + 0x400) & 0xFFF) < 0x800) {
                            actor[9] = 6;
                            *(u16 *)(actor + 0x56) = *(u16 *)(actor + 0x64);
                        } else {
                            actor[9] = 7;
                            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x64) + 0x800) & 0xFFF;
                        }
                    } else {
                        *(s16 *)(actor + 0x64) = Vec_heading(D_80114C00, actor + 0x344);
                        if (((*(s16 *)(actor + 0x64) - *(s16 *)(actor + 0x56) + 0x400) & 0xFFF) < 0x800) {
                            actor[9] = 7;
                            *(u16 *)(actor + 0x56) = *(u16 *)(actor + 0x64);
                        } else {
                            actor[9] = 6;
                            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x64) + 0x800) & 0xFFF;
                        }
                    }
                    *(u16 *)(actor + 0xA) = 0;
                    *(u16 *)(state + 0xA) = 0;
                } else {
                    Sound_call2(0xA0, actor + 0x14);
                }
            } else {
                if ((*(u32 *)(actor + 0x33C) & 0x20000000) || *(s16 *)(actor + 0x332) >= Actor_param_tbl[actor[2]][9]) {
                    Sound_call2(0xA2, actor + 0x14);
                } else {
                    Sound_call2(0xA0, actor + 0x14);
                }
            }
            *(u16 *)(actor + 0x15E) = 0x7FFF;
        } else {
            Sound_call2(0xA3, actor + 0x14);
        }
    }
    return 1;
}

s32 rand(void);
extern s32 (*Actor03_mode_tbl[])();

/* One frame of this actor: keeps last frame's position and angles, rolls a new
   random number for its picks, runs the mode, plays animation byte 0xAC, draws
   the shadow and adds its hit sphere, which both takes hits and carries the
   contact attack of the current action. */
void Actor03_main(UpdateActor *actor) {
    u8 *work;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->x15E = 0x4210;
    M2C_FIELD(actor, s16 *, 0x32A) = rand();
    Actor03_mode_tbl[actor->routine](actor);
    work = (u8 *)actor + 0x328;
    if (actor->prevAction != actor->action) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
    if ((actor->flags & 1) && (M2C_FIELD(work, u16 *, 0) & 4)) {
        M2C_FIELD(work, ActorVector *, 0xC) = M2C_FIELD(actor, ActorVector *, 0x180);
        Hit_sphere_add(work + 0xC, 0x50, 0, 0x8000, actor->x1, work + 0x14, M2C_FIELD(work, u16 *, 8) | 0x04880000, 0x800000, 0);
    }
    M2C_FIELD(work, s32 *, 0x14) = 0;
}

extern u8 **Actor_param_tbl;
extern u8 Actor03_body_box[];

/* Mode 0: model, body box, sight probe and life from the kind's parameter row
   (script bit 0x10 takes the second row). Variant 0x20 starts without sight,
   hit sphere or damage; variant 0x40 starts in action 8, the forward tumble,
   and any other starts standing in action 0. */
void Actor03_init(u8 *actor) {
    u8 *mine = actor + 0x328;
    s32 life;
    s32 y;

    actor[0] |= 2;
    M2C_FIELD(actor, s16 *, 0x54) = 0;
    M2C_FIELD(actor, s16 *, 0x58) = 0;
    M2C_FIELD(actor, s32 *, 0x64) = 0;
    M2C_FIELD(actor, s32 *, 0x44) = 0;
    M2C_FIELD(actor, s32 *, 0x48) = 0;
    Obj_model_set(actor, 0);
    M2C_FIELD(actor, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(actor, s32 *, 0x15C) = 0x200;
    if (actor[3] & 0x20) {
        M2C_FIELD(actor, s16 *, 0x328) = 0;
    } else {
        M2C_FIELD(actor, s16 *, 0x328) = 0xE;
    }
    M2C_FIELD(mine, s32 *, 4) = 0;
    if (actor[0xC] & 0x10) {
        M2C_FIELD(mine, s16 *, 6) = 1;
    }
    M2C_FIELD(mine, s32 *, 8) = 0;
    M2C_FIELD(mine, s32 *, 0x14) = 0;
    M2C_FIELD(mine, s32 *, 0x18) = 0;
    Sight_probe_init(mine + 0x24, ((u8 (*)[16])Actor_param_tbl[actor[2]])[M2C_FIELD(mine, s16 *, 6)][0xF], -0x60);
    M2C_FIELD(mine, s16 *, 0x34) = 0;
    M2C_FIELD(mine, s16 *, 0x36) = 0;
    M2C_FIELD(mine, s16 *, 0x38) = 4;
    M2C_FIELD(mine, u16 *, 0x3A) = M2C_FIELD(actor, u16 *, 0x1A);
    M2C_FIELD(mine, s32 *, 0x40) = 0;
    M2C_FIELD(mine, s16 *, 0x44) = 0;
    M2C_FIELD(mine, s32 *, 0x48) = 0;
    life = ((u8 (*)[16])Actor_param_tbl[actor[2]])[M2C_FIELD(mine, s16 *, 6)][8] * 16;
    M2C_FIELD(actor, s16 *, 0xB2) = M2C_FIELD(actor, s16 *, 0xB0) = M2C_FIELD(actor, s16 *, 0x6E) = life * ((actor[0xF] & 0x7F) + 1);
    M2C_FIELD(actor, u8 **, 0x78) = Actor03_body_box;
    M2C_FIELD(actor, s32 *, 0x10) = 0;
    if (actor[3] & 0x40) {
        actor[8] = 1;
        actor[9] = 8;
        M2C_FIELD(actor, s16 *, 0xA) = 0;
        M2C_FIELD(actor, u16 *, 0x16) += 0x20;
        M2C_FIELD(actor, s32 *, 0x20) = M2C_FIELD(actor, u16 *, 0x16) << 16;
        Obj_anim_set(actor, 0xC, 0);
    } else {
        y = Obj_ground_height_get(actor);
        M2C_FIELD(actor, s16 *, 0x16) = y;
        M2C_FIELD(actor, s32 *, 0x20) = y << 16;
        actor[8] = 1;
        actor[9] = 0;
        M2C_FIELD(actor, s16 *, 0xA) = 0;
        Obj_anim_set(actor, 0, 0);
    }
    M2C_FIELD(actor, s16 *, 0x15E) = 0x4210;
}

s32 Sight_probe_check();
void *Effect_alloc(void);
void Obj_drops_row_spawn();
s32 Actor03_patrol_pick();
s32 Actor03_damage_take();

typedef struct { s16 x, y, z, pad; } Vec16_80105914;

typedef struct {
    u8 kind, pad1, size, look;
    u8 pad4[0x34];
    Vec16_80105914 pos;
} Effect_80105914;

typedef struct {
    u16 flags;
    s16 count, timer, move, pause, total;
    u8 padC[0x18];
    u8 sight[0x10];
    s16 rest, wait, fuse;
    u8 pad3A[6];
    Effect_80105914 *effect;
} Work_80105914;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[5];
    u8 routine, stage, step;
    u8 padC[2];
    u8 blocked;
    u8 padF[5];
    Vec16_80105914 pos;
    u8 pad1C[0x52];
    s16 life;
    u8 pad70[0x110];
    Vec16_80105914 centre;
    u8 pad188[0x328 - 0x188];
    Work_80105914 work;
} Actor_80105914;

/* Mode 1: looks for the player (flag 0x10), takes a hit while flag 2 allows
   it, runs the action and, when the action says it is done (flag 1), picks the
   next one. A flinch at life 50 or less leads to the self-destruct action.
   Runs the countdowns; flag 0x40 is the death fuse, after which the actor
   blasts, drops its pickups and is removed. */
void Actor03_play(Actor_80105914 *actor) {
    extern void (*Actor03_act_tbl[])();
    Work_80105914 *work = &actor->work;

    if (!(actor->kind & 0x20) && ((s32 (*)(void *, void *))Sight_probe_check)(work->sight, actor) != 0) {
        work->flags |= 0x10;
    } else {
        work->flags &= ~0x10;
    }
    if (work->flags & 2) {
        ((s32 (*)(void *))Actor03_damage_take)(actor);
    }
    Actor03_act_tbl[actor->routine](actor);
    if (work->flags & 1) {
        switch (actor->routine) {
        case 1:
            actor->routine = actor->blocked;
            break;
        case 6:
            if (actor->life < 0x33) {
                actor->routine = 5;
            } else if (work->flags & 0x10) {
                actor->routine = 9;
            } else {
                ((s32 (*)(void *))Actor03_patrol_pick)(actor);
            }
            break;
        default:
            if (work->flags & 0x10) {
                actor->routine = 9;
            } else {
                ((s32 (*)(void *))Actor03_patrol_pick)(actor);
            }
            break;
        }
        *(s16 *)&actor->stage = 0;
        actor->kind &= ~0x40;
        work->flags &= ~1;
    }
    if (work->rest != 0) {
        work->rest--;
    }
    if (work->wait != 0) {
        work->wait--;
    }
    if (work->total != 0) {
        work->total--;
    }
    if ((work->flags & 0x40) && --work->fuse < 0) {
        work->effect = ((void *(*)(void))Effect_alloc)();
        if (work->effect != 0) {
            work->effect->kind = 5;
            work->effect->size = 0x80;
            work->effect->look = 0x41;
            work->effect->pos = actor->pos;
        }
        ((void (*)(void *))Actor_free)(actor);
        ((void (*)(void *, void *, s32))Obj_drops_row_spawn)(actor, &actor->centre, work->move);
        ((void (*)(s32, void *))Sound_call2)(0xA1, &actor->centre);
    }
}

extern void (*D_80116F44[])(void);
extern void (*D_80117054[])(void);
extern void (*D_80116EA8[])(void);
extern void (*D_8011700C[])(void);
extern void (*D_80116E58[])(void);
extern void (*D_80117028[])(void);
extern void (*D_80116FA0[])(void);
extern void (*D_80117040[])(void);
extern void (*D_8011701C[])(void);

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor03_free alone has 144
 * copies in 33 level files -- so the C here is written to be copy-pasted.
 *
 * Notes that cost iterations, keep them:
 *  - PosXYZ being 2-aligned is load-bearing: it is what makes `w->pos =
 *    w->homePos` compile to the lwl/lwr + swl/swr pair instead of lw/sw.
 *  - lh vs lhu here is NOT a signedness signal on the field. Every 16-bit field
 *    below is s16; cc1-27 emits lhu when the value is only consumed by
 *    truncating arithmetic and lh when the full value matters. `angle` appears
 *    as both.
 *  - A 16-bit field tested after arithmetic emits `sll 16` when s16 and
 *    `andi 0xffff` when u16 (func_801083DC).
 *
 * Mirror of this file lives at src/ST03B/... (identical code chunk). Keep in sync.
 */
typedef struct PosXYZ {
    s16 x;
    s16 y;
    s16 z;
    s16 unk6;
} PosXYZ;

typedef struct WORK {
    u8      pad0[0xA];
    u8      xA;                  /* 0x00A routine/step byte */
    u8      padB[0xE - 0xB];
    u8      xE;                  /* 0x00E swing amplitude (units of 8) */
    u8      padF[0x14 - 0xF];
    PosXYZ  pos;                 /* 0x014 */
    s32     posFxX;              /* 0x01C 16.16 fixed-point position */
    s32     posFxY;              /* 0x020 */
    s32     posFxZ;              /* 0x024 */
    u8      pad28[0x46 - 0x28];
    s16     x46;                 /* 0x046 */
    s16     x48;                 /* 0x048 */
    u8      pad4A[0x56 - 0x4A];
    s16     angle;               /* 0x056 */
    u8      pad58[0x64 - 0x58];
    s16     targetAngle;         /* 0x064 */
    u8      pad66[0xA7 - 0x66];
    s8      xA7;                 /* 0x0A7 signed state flag */
    u8      padA8[0x350 - 0xA8];
    s16     x350;                /* 0x350 countdown timer / turn rate */
    s16     homeAngle;           /* 0x352 */
    PosXYZ  homePos;             /* 0x354 */
    s16     x35C;                /* 0x35C direction flag */
    s16     x35E;                /* 0x35E swing counter */
    s16     x360;                /* 0x360 */
    s16     x362;                /* 0x362 second direction flag */
    s16     x364;                /* 0x364 */
    s16     x366;                /* 0x366 swing limit / target step */
} WORK;

s16  Angle_turn_step(s16 target, s16 current, s16 step);

/* A second object genus in this cluster: actor/NPC handlers that talk to the
 * player. Kept as its own typedef because its 0x14 block is three u16 world
 * coords (not WORK's PosXYZ) and its 0x56 angle is u16 (not s16) -- and
 * signedness here is load-bearing, so merging the two would break both. */
typedef struct ACTOR_WORK {
    u8      pad0[0x9];
    u8      x9;                  /* 0x009 routine */
    u8      padA[0xC - 0xA];
    u8      xC;                  /* 0x00C */
    u8      xD;                  /* 0x00D next-routine; bit 7 = force */
    u8      padE[0x14 - 0xE];
    u16     x14;                 /* 0x014 world X */
    u16     x16;                 /* 0x016 */
    u16     x18;                 /* 0x018 world Z */
    u8      pad1A[0x56 - 0x1A];
    u16     x56;                 /* 0x056 facing angle (12-bit) */
    u8      pad58[0xAC - 0x58];
    u8      xAC;                 /* 0x0AC requested action id */
    u8      padAD[0x348 - 0xAD];
    u16     x348;                /* 0x348 flag bits */
    u8      x34A;                /* 0x34A action id to run on arrival */
    u8      x34B;                /* 0x34B subtask refcount */
    s16     x34C;                /* 0x34C target angle */
    s16     x34E;                /* 0x34E turn rate */
} ACTOR_WORK;

typedef struct PL_WORK2 {
    u8      x0;                  /* 0x000 status flag bits */
    u8      pad1[0x9 - 0x1];
    u8      x9;                  /* 0x009 routine */
    u8      xA;                  /* 0x00A sub-routine */
    u8      padB[0x14 - 0xB];
    u16     x14;                 /* 0x014 world X */
    u16     x16;
    u16     x18;                 /* 0x018 world Z */
} PL_WORK2;

typedef struct GAME_WORK2 {
    s8      routine_0;
} GAME_WORK2;
extern GAME_WORK2 Game_work;

typedef struct OFS {
    s16 x0;
    s16 x2;                      /* X offset */
    s16 x4;
    s16 x6;
    s16 x8;
    s16 xA;                      /* Z offset */
    s16 xC;
    s16 xE;
} OFS;

/* Aggregate spelling is load-bearing: as a scalar, GCC 2.7 proves it cannot
 * alias a struct store and hoists the load above it. See LESSONS. */
extern s8 Talk_work[];

s32  Camera_in_move(void);
s16  Angle_turn_step(s16, s16, s16);
void Vec_offset_by_heading(OFS *, s16, s16, s32, s32);
s32  MojiTaskKill();
s32  MojiTaskExec2(s32, s32);

/* Mode 2: gives the actor's slot back. */
void Actor03_free(void) {
    Actor_free();
}

/* Action 0: wait. Stands for 30 frames and is done. With variant bit 0x80 it
   lies in wait instead, until the player comes near or it is hit (or, with
   variant bit 0x20, until a story flag is set), then starts action 3. */
void Actor03_act_wait(u8 *actor) {
    u16 *state = (u16 *)(actor + 0x328);
    s32 ready;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        if (actor[3] & 0x80) {
            actor[0xA] = 2;
        }
        actor[0xAC] = 0;
        *(s16 *)(actor + 0x32C) = 0x1E;
        *(s16 *)(actor + 0x330) = 0;
        actor[3] &= 0x7F;
    case 1:
        if ((s16)--state[2] < 0) {
            state[0] |= 1;
        }
        break;
    case 2:
        *(u16 *)(actor + 0x328) |= 0x20;
        if (actor[3] & 0x20) {
            ready = Sce_flag_test(*(u16 *)(actor + 0x362));
        } else {
            if (*(u32 *)(actor + 0x80) <= 0x31FFFF) {
                goto advance;
            }
            ready = *(s32 *)(actor + 0x33C) & 0xFFFFFF;
        }
        if (ready) {
        advance:
            actor[9] = 3;
            *(s16 *)(actor + 0xA) = 0;
        }
        break;
    }
}

/* Action 1: turn. Takes an eighth of the angle to the player as the rate, then
   turns toward the player for 8 frames and is done. */
void Actor03_act_turn(void *arg) {
    typedef struct {
        u16 flags;
        u8 pad2[2];
        s16 timer;
        u8 pad6[2];
        s16 count;
        u8 padA[0x3A];
        s16 turn;
    } Work_80103B98;
    typedef struct {
        u8 pad0[0xA];
        u8 step;
        u8 padB[9];
        s16 pos[4];
        u8 pad1C[0x3A];
        s16 angle;
        u8 pad58[0xE];
        s16 speed;
        u8 pad68[0x44];
        u8 action;
        u8 padAD[0x27B];
        Work_80103B98 work;
    } Actor_80103B98;
    Actor_80103B98 *actor = arg;
    Work_80103B98 *work = &actor->work;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->action = 1;
        actor->speed = (u32)(((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor->pos, (void *)&Player_pos, actor->angle, 0x800) < 0
            ? -((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor->pos, (void *)&Player_pos, actor->angle, 0x800)
            : ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor->pos, (void *)&Player_pos, actor->angle, 0x800)) >> 3;
        work->timer = 8;
        work->count = 0;
    case 1:
        if (--work->timer < 0) {
            work->flags |= 1;
        }
        work->turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor->pos, (void *)&Player_pos, actor->angle, actor->speed);
        actor->angle = (actor->angle + work->turn) & 0xFFF;
        break;
    }
}

#include "stage_effect_vec.h"
#include "stage_guard_state.h"
#ifndef ABS
#define ABS(x) ((x) < 0 ? -(x) : (x))
#endif
/* Action 2: walk. Moves forward, turning by the rate the pick chose. A wall or
   a floor step over 32 sends it to the turn action, followed by shooting if it
   has seen the player and more walking if not. Done once it sees the player. */
void Actor03_act_walk(u8 *actor) {
    GuardState *state = (GuardState *) (actor + 0x328);
    s16 height;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 1;
        *(s16 *) (actor + 0x330) = 0;
    case 1:
        if (*(s8 *) (actor + 0xA6) == 1) {
            Sound_call2(0xB0, actor + 0x14);
        }
        *(u16 *) (actor + 0x56) = (*(u16 *) (actor + 0x56) + *(u16 *) (actor + 0x66)) & 0xFFF;
        Obj_move_by_heading(actor, 0x34, 0, 0);
        state->hit = Obj_map_collide(actor);
        height = Obj_ground_height_get(actor);
        *(s16 *) (actor + 0x16) = height;
        *(s32 *) (actor + 0x20) = height << 0x10;
        if (ABS(*(s16 *) (actor + 0x16) - *(s16 *) (actor + 0x2E)) > 0x20) {
            *(EffectVecS *) (actor + 0x14) = *(EffectVecS *) (actor + 0x2C);
            *(EffectVecL *) (actor + 0x1C) = *(EffectVecL *) (actor + 0x34);
            actor[9] = 1;
            *(s16 *) (actor + 0xA) = 0;
            if (state->flags & 0x10) {
                actor[0xE] = 4;
            } else {
                actor[0xE] = 2;
            }
        } else if (state->hit & 0xF00) {
            actor[9] = 1;
            *(s16 *) (actor + 0xA) = 0;
            if (state->flags & 0x10) {
                actor[0xE] = 4;
            } else {
                actor[0xE] = 2;
            }
        } else if (state->flags & 0x10) {
            state->flags |= 1;
        }
        break;
    }
}

RODATA_FILE(02);
extern M2C_UNK Player_pos;
M2C_UNK Sound_call2();

typedef struct { s16 x, y, z, pad; } Vec16_80103E80;
typedef struct { s32 x, y, z, pad; } Vec32_80103E80;

typedef struct {
    u8 pad0[0xA];
    u8 pause;
    u8 padB[5];
} Move_80103E80;

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer, move, pause;
    u8 padA[0xA];
    s32 hit;
    u8 pad18[0x1C];
    s16 rest;
    u8 pad36[0xE];
    s16 turn;
    u8 pad46[2];
    s32 ground;
} Work_80103E80;

typedef struct {
    u8 pad0[2];
    u8 moveSet, bits;
    u8 pad4[5];
    u8 routine, stage, sub;
    u8 padC;
    u8 wait;
    u8 padE[6];
    Vec16_80103E80 pos;
    Vec32_80103E80 fixed;
    Vec16_80103E80 prevPos;
    Vec32_80103E80 prevFixed;
    u8 pad44[0x12];
    s16 angle;
    u8 pad58[0xC];
    s16 turnRate;
    u8 pad66[0xAC - 0x66];
    u8 action;
    u8 padAD[0x328 - 0xAD];
    Work_80103E80 work;
} Actor_80103E80;

#define ABS_80103E80(x) ((x) < 0 ? -(x) : (x))

/* Action 3: rush attack. A short wind-up, then it runs along the floor,
   turning toward the player only in the last 4 frames. The contact attack goes
   off once it connects, which leads to action 6. A floor step over 32 puts it
   back and drops it into action 8; variant bit 0x20 removes it at the end. */
void Actor03_act_attack_rush(Actor_80103E80 *actor) {
    Work_80103E80 *work = &actor->work;

    if (actor->work.hit & 0x2000000) {
        actor->work.pause = 0;
    }
    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 2;
        actor->turnRate = 0;
        work->timer = 5;
        work->pause = ((Move_80103E80 *)(*(u8 ***)&Actor_param_tbl)[actor->moveSet])[work->move].pause;
    case 1:
        if (--work->timer >= 0) {
            break;
        }
        actor->stage = 2;
        work->timer = 5;
    case 2:
        if (--work->timer > 0) {
            break;
        }
        actor->stage = 3;
        ((void (*)(s32, void *))Sound_call2)(0xB4, &actor->pos);
        if (work->flags & 0x20) {
            work->timer = (s8)actor->wait;
            work->flags &= ~0x20;
        } else {
            work->timer = 0x2D;
        }
        break;
    case 3:
        if (work->timer < 4) {
            actor->stage = 4;
            actor->turnRate = 0x100;
        }
    case 4:
        if (--work->timer < 0) {
            actor->stage = 5;
            actor->action++;
            work->timer = 0xA;
            work->pause = 0;
        } else {
            if (work->hit & 0x2000000) {
                actor->routine = 6;
                *(s16 *)&actor->stage = 0;
                break;
            }
            work->turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, &Player_pos, actor->angle, actor->turnRate);
            actor->angle = (actor->angle + work->turn) & 0xFFF;
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x300, 0, 0);
            work->ground = ((s32 (*)(void *))Obj_map_collide)(actor);
            actor->pos.y = ((s32 (*)(void *))Obj_ground_height_get)(actor);
            actor->fixed.y = actor->pos.y << 16;
            if (ABS_80103E80(actor->pos.y - actor->prevPos.y) > 0x20) {
                actor->routine = 8;
                *(s16 *)&actor->stage = 0;
                actor->bits |= 0x40;
                actor->pos = actor->prevPos;
                actor->fixed = actor->prevFixed;
                work->timer = -1;
            }
            if (work->ground & 0xF00) {
                work->timer = -1;
            }
            break;
        }
    case 5:
        if (actor->bits & 0x20) {
            ((void (*)(void *))Actor_free)(actor);
        }
        if (--work->timer < 0) {
            work->rest = 0x1E;
            work->flags |= 1;
        }
        break;
    }
}
#undef ABS_80103E80

void Actor03_shot_spawn();

typedef struct { s16 x, y, z, pad; } Vec16_80102FC0;
typedef struct { s32 x, y, z, pad; } Vec32_80102FC0;

typedef struct {
    u8 pad0[0xC];
    u8 rest;
    u8 padD[3];
} Move_80102FC0;

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer, move, pause;
    u8 padA[0x2A];
    s16 rest;
} Work_80102FC0;

typedef struct {
    u8 pad0[2];
    u8 moveSet;
    u8 pad3[7];
    u8 stage;
    u8 padB[9];
    Vec16_80102FC0 pos;
    Vec32_80102FC0 fixed;
    Vec16_80102FC0 prevPos;
    Vec32_80102FC0 prevFixed;
    u8 pad44[0xAC - 0x44];
    u8 action;
    u8 padAD[0x328 - 0xAD];
    Work_80102FC0 work;
} Actor_80102FC0;

#define ABS_80102FC0(x) ((x) < 0 ? -(x) : (x))

/* Moves the actor along the way it faces, puts it on the ground, and puts
   it back where it was if the ground changed height by more than 32. It is
   written out at each of its three uses, as the original's layout shows. */
#define SLIDE_80102FC0(actor, speed) \
    ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, speed, 0, 0); \
    ((s32 (*)(void *))Obj_map_collide)(actor); \
    actor->pos.y = ((s32 (*)(void *))Obj_ground_height_get)(actor); \
    actor->fixed.y = actor->pos.y << 16; \
    if (ABS_80102FC0(actor->pos.y - actor->prevPos.y) > 0x20) { \
        actor->pos = actor->prevPos; \
        actor->fixed = actor->prevFixed; \
    }

/* Action 4: shoot. Steps back for 13 frames, waits (not with the second
   parameter row), fires one shot, recoils, steps forward again and sets the
   rest time before it may shoot again. A move over a floor step is undone. */
void Actor03_act_shoot(Actor_80102FC0 *actor) {
    Work_80102FC0 *work = &actor->work;

    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 0x15;
        work->timer = 0xD;
        work->pause = 0;
        ((void (*)(s32, void *))Sound_call2)(0xB1, &actor->pos);
    case 1:
        if (--work->timer < 0) {
            actor->stage = 2;
            if (work->move != 0) {
                work->timer = 0;
            } else {
                work->timer = 0x10;
            }
        } else {
            SLIDE_80102FC0(actor, -0x70);
            break;
        }
    case 2:
        if (--work->timer > 0) {
            break;
        }
        actor->stage = 3;
        actor->action++;
        work->timer = 0xB;
        ((void (*)(void *))Actor03_shot_spawn)(actor);
        break;
    case 3:
        if (--work->timer < 0) {
            actor->stage = 4;
            work->timer = 6;
        } else {
            SLIDE_80102FC0(actor, -work->timer << 5);
            break;
        }
    case 4:
        if (--work->timer < 0) {
            work->rest = ((Move_80102FC0 *)(*(u8 ***)&Actor_param_tbl)[actor->moveSet])[work->move].rest;
            work->flags |= 1;
            break;
        }
        SLIDE_80102FC0(actor, 0xE0);
        break;
    }
}
#undef SLIDE_80102FC0
#undef ABS_80102FC0

void Vec_fixed_to_short(void *, void *);
s32 rsin(s32);
s32 rcos(s32);

typedef struct { s16 x, y, z, pad; } Vec16_8010324C;
typedef struct { s32 x, y, z, pad; } Vec32_8010324C;

typedef struct {
    u8 pad0[0xA];
    u8 pause;
    u8 padB[5];
} Move_8010324C;

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer, move, pause;
    u8 padA[0xA];
    s32 hit;
    u8 pad18[0x20];
    s16 x38;
    u8 pad3A[0xE];
    s32 ground;
} Work_8010324C;

typedef struct {
    u8 pad0[2];
    u8 moveSet;
    u8 pad3[7];
    u8 stage;
    u8 padB[9];
    Vec16_8010324C pos;
    Vec32_8010324C fixed;
    u8 pad2C[0x18];
    s16 speedX, speedY, speedZ;
    u8 pad4A[4];
    s16 gravity;
    u8 pad50[6];
    s16 angle;
    u8 pad58[0x16];
    s16 power;
    u8 pad70[0x36];
    s8 frame;
    u8 padA7[5];
    u8 action;
    u8 padAD[0x328 - 0xAD];
    Work_8010324C work;
} Actor_8010324C;

/* Action 5: self-destruct. With its contact attack on it pauses for 15 frames,
   then slides forward the way it faced at the start, bouncing off walls, until
   it connects or 115 frames in all pass; then its life is set to 0 and the death
   fuse starts. The starting speeds are shifted
   as unsigned values: the original uses a logical shift there. */
void Actor03_act_self_destruct(Actor_8010324C *actor) {
    Work_8010324C *work = &actor->work;

    if (actor->work.hit & 0x2000000) {
        actor->work.pause = 0;
    }
    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 4;
        actor->speedX = (u32)-((s32 (*)(s32))rsin)(actor->angle) >> 7;
        actor->speedY = 0x20;
        actor->gravity = 0x10;
        actor->speedZ = (u32)-((s32 (*)(s32))rcos)(actor->angle) >> 7;
        actor->work.timer = 0x73;
        actor->work.pause = ((Move_8010324C *)(*(u8 ***)&Actor_param_tbl)[actor->moveSet])[actor->work.move].pause;
        actor->work.flags &= ~8;
    case 1:
        if (actor->frame == 1) {
            ((void (*)(s32, void *))Sound_call2)(0xB5, &actor->pos);
        }
        if (--work->timer < 0 || (work->hit & 0x2000000)) {
            work->pause = 0;
            actor->stage = 2;
            work->timer = 2;
        } else {
            if (actor->power <= 0) {
                work->flags |= 1;
                break;
            }
            if (work->timer < 100) {
                actor->fixed.x += actor->speedX << 16;
                if (actor->pos.y != ((s32 (*)(void *))Obj_ground_height_get)(actor)) {
                    actor->fixed.y += actor->speedY << 16;
                    actor->speedY += actor->gravity;
                } else {
                    actor->speedY = 0x20;
                }
                actor->fixed.z += actor->speedZ << 16;
                ((void (*)(void *, void *))Vec_fixed_to_short)(&actor->fixed, &actor->pos);
            }
            if ((work->ground = ((s32 (*)(void *))Obj_map_collide)(actor)) != 0) {
                if (work->ground & 0xF00) {
                    ((void (*)(s32, void *))Sound_call2)(0xDE, &actor->pos);
                }
                if (work->ground & 0x100) {
                    actor->speedX = -__builtin_abs(actor->speedX);
                } else if (work->ground & 0x200) {
                    actor->speedX = __builtin_abs(actor->speedX);
                }
                if (work->ground & 0x400) {
                    actor->speedZ = -__builtin_abs(actor->speedZ);
                } else if (work->ground & 0x800) {
                    actor->speedZ = __builtin_abs(actor->speedZ);
                }
            }
            break;
        }
    case 2:
        if (--work->timer < 0) {
            actor->power = 0;
            work->x38 = 0;
            work->flags |= 0x41;
        }
        break;
    }
}

/* Action 6: flinch. For 10 frames it sinks faster and faster, and it is done
   once that time is over and it is on the floor. Light hits lead here, and so
   does a rush attack that connects. */
void Actor03_act_flinch(u8 *actor) {
    u8 *mine = actor + 0x328;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 6;
        M2C_FIELD(actor, s16 *, 0x32C) = 0xA;
        M2C_FIELD(actor, s16 *, 0x330) = 0;
        /* fallthrough */
    case 1:
        if (--M2C_FIELD(mine, s16 *, 4) < 0) {
            actor[0xA] = 2;
        } else {
            M2C_FIELD(actor, s16 *, 0x46) = 0xA - M2C_FIELD(mine, s16 *, 4);
        }
        /* fallthrough */
    case 2:
        Obj_move_by_heading(actor, 0, M2C_FIELD(actor, s16 *, 0x46) << 7, 0);
        if ((Obj_map_collide(actor) & 0x1000) && M2C_FIELD(mine, s16 *, 4) < 0) {
            M2C_FIELD(mine, u16 *, 0) |= 1;
        }
        break;
    }
}

extern M2C_UNK Player_pos;
extern u8 Actor03_hurt_back_tbl[];
extern u8 D_80114C4D[];

typedef struct {
    u16 flags, pad2;
    s16 timer;
    u8 pad6[0x48 - 6];
    s32 hit;
} BounceState_80104838;

/* Knocked back by a heavy hit: thrown backward, bouncing with lower
   hops (timings from Actor03_hurt_back_tbl), turning its hit sphere off if life is gone. After the
   fifth landing it is done if dead; if not, it turns toward the player for a while first. */
void Actor03_act_hurt_back(u8 *actor) {
    BounceState_80104838 *state = (BounceState_80104838 *)(actor + 0x328);
    s16 turn;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 7;
        *(s16 *)(actor + 0x44) = -0x10;
        state->timer = Actor03_hurt_back_tbl[0];
        *(s16 *)(actor + 0x330) = 0;
        state->flags &= 0xFFF7;
        if (*(s16 *)(actor + 0x6E) <= 0) {
            state->flags &= 0xFFFB;
        }
    case 1:
        if (state->timer < 0) {
            actor[0xA] = 2;
        }
    case 2:
        state->timer--;
        *(s16 *)(actor + 0x46) = (D_80114C4D[actor[0xB]] - state->timer) << 3;
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44) << 4, *(s16 *)(actor + 0x46) << 4, 0);
        state->hit = Obj_map_collide((UpdateActor *)actor);
        if (state->hit) {
            if (state->hit & 0xF00) {
                *(s16 *)(actor + 0x44) = 0;
            }
            if (state->hit & 0x1000) {
                Sound_call2(0xDE, actor + 0x14);
                actor[0xB] += 2;
                if (actor[0xB] < 0xA) {
                    actor[0xA] = 1;
                    *(s16 *)(actor + 0x44) = -0x10;
                    actor[0xAC]++;
                    state->timer = Actor03_hurt_back_tbl[actor[0xB]];
                    state->flags |= 8;
                } else if (*(s16 *)(actor + 0x6E) <= 0) {
                    state->flags |= 1;
                } else {
                    actor[0xA] = 3;
                    actor[0xAC] = 0x11;
                    state->timer = 0x12;
                }
            }
        }
        break;
    case 3:
        if ((s16)--*(u16 *)(actor + 0x32C) < 0) {
            *(u16 *)(actor + 0x328) |= 9;
        } else {
            turn = Vec_turn_step(actor + 0x14, &Player_pos, *(s16 *)(actor + 0x56), 0x80);
            *(s16 *)(actor + 0x36C) = turn;
            *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn) & 0xFFF;
        }
        break;
    }
}

extern u8 Actor03_hurt_forward_tbl[];
extern u8 Actor03_hurt_forward_slow_tbl[];

typedef struct { s16 x, y, z, pad; } Vec16_8010388C;

typedef struct {
    u8 pad0[0xB];
    u8 pause;
    u8 padC[4];
} Move_8010388C;

typedef struct {
    u16 flags;
    s16 count, timer, move, pause;
    u8 padA[0x32];
    u8 *steps;
    u8 pad40[4];
    s16 turn;
    u8 pad46[2];
    s32 hit;
} Work_8010388C;

typedef struct {
    u8 pad0[2];
    u8 moveSet, kind;
    u8 pad4[6];
    u8 stage, step;
    u8 padC[8];
    Vec16_8010388C pos;
    u8 pad1C[0x28];
    s16 speed, climb;
    u8 pad48[0xE];
    s16 angle;
    u8 pad58[0x16];
    s16 life;
    u8 pad70[0xAC - 0x70];
    u8 action;
    u8 padAD[0x328 - 0xAD];
    Work_8010388C work;
} Actor_8010388C;

/* Action 8: thrown forward. Bounces like the backward knockdown, then turns
   toward the player unless its life is gone. With variant bit 0x40 (set at the
   start, or by a rush off a floor step) it goes slower, from its own table,
   with its contact attack on. */
void Actor03_act_hurt_forward(Actor_8010388C *actor) {
    Work_8010388C *work = &actor->work;

    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 0xC;
        work->pause = 0;
        work->flags &= ~8;
        if (actor->kind & 0x40) {
            actor->speed = 8;
            work->steps = (u8 *)&Actor03_hurt_forward_slow_tbl;
            work->timer = work->steps[0];
            work->count = 7;
            work->pause = ((Move_8010388C *)(*(u8 ***)&Actor_param_tbl)[actor->moveSet])[work->move].pause;
        } else {
            actor->speed = 0x10;
            work->steps = (u8 *)&Actor03_hurt_forward_tbl;
            work->timer = work->steps[0];
        }
        if (actor->life <= 0) {
            work->flags &= ~4;
        }
    case 1:
        if (work->timer < 0) {
            actor->stage = 2;
        }
    case 2:
        work->timer--;
        actor->climb = (work->steps[actor->step + 1] - work->timer) << 3;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed << 4, actor->climb << 4, 0);
        work->hit = ((s32 (*)(void *))Obj_map_collide)(actor);
        if (work->hit == 0) {
            break;
        }
        if (work->hit & 0xF00) {
            actor->speed = 0;
        }
        if (work->hit & 0x1000) {
            ((void (*)(s32, void *))Sound_call2)(0xDE, &actor->pos);
            actor->step += 2;
            if (actor->step < 10) {
                actor->stage = 1;
                actor->action++;
                if (actor->kind & 0x40) {
                    actor->speed = 8;
                } else {
                    actor->speed = 0x10;
                }
                work->timer = work->steps[actor->step];
                work->flags |= 8;
            } else if (actor->life <= 0) {
                work->flags |= 1;
            } else {
                actor->stage = 3;
                actor->action = 0x11;
                work->timer = 0x12;
            }
        }
        break;
    case 3:
        if (--work->timer < 0) {
            work->flags |= 9;
        } else {
            work->turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, (void *)&Player_pos, actor->angle, 0x80);
            actor->angle = (actor->angle + work->turn) & 0xFFF;
        }
        break;
    }
}

extern s16 Player_heading;
s32 Vec_heading(u8 *, u8 *);

typedef struct { s16 x, y, z, pad; } Vec16_80106E6C;
typedef struct { s32 x, y, z, pad; } Vec32_80106E6C;

typedef struct {
    u16 flags;
    s16 count, timer, move, pause;
    u8 padA[0x2A];
    s16 rest, wait;
    u8 pad38[0xC];
    s16 turn, aim;
    s32 hit;
} Work_80106E6C;

typedef struct {
    u8 pad0[9];
    u8 routine;
    u8 stage, step;
    u8 padC[2];
    u8 blocked;
    u8 padF[5];
    Vec16_80106E6C pos;
    Vec32_80106E6C fixed;
    Vec16_80106E6C prevPos;
    Vec32_80106E6C prevFixed;
    u8 pad44[0x12];
    s16 angle;
    u8 pad58[0x28];
    u32 range;
    u8 pad84[0x22];
    s8 frame;
    u8 padA7[5];
    u8 action;
    u8 padAD[0x328 - 0xAD];
    Work_80106E6C work;
} Actor_80106E6C;

#define ABS_80106E6C(x) ((x) < 0 ? -(x) : (x))

/* Action 9: chase. Walks toward the player. Starts the rush when far from a
   player it sees, the close attack when very near, and the shot when in range
   with each facing the other; a wall or a floor step leads to a turn and then
   the shot. Done when it has lost sight of the player. */
void Actor03_act_chase(Actor_80106E6C *actor) {
    Work_80106E6C *work = &actor->work;
    Vec16_80106E6C *pos;

    work->aim = ((s32 (*)(void *, void *))Vec_heading)((void *)&Player_pos, &actor->pos) - *(u16 *)&Player_heading;
    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 1;
        work->timer = 0x5A;
        work->pause = 0;
    case 1:
        pos = &actor->pos;
        if (actor->range > 0x480000 && (work->flags & 0x10)) {
            actor->routine = 3;
            *(s16 *)&actor->stage = 0;
            break;
        }
        work->turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(pos, (void *)&Player_pos, actor->angle, 0x20);
        actor->angle = (actor->angle + work->turn) & 0xFFF;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x34, 0, 0);
        work->hit = ((s32 (*)(void *))Obj_map_collide)(actor);
        if (actor->frame == 1) {
            ((void (*)(s32, void *))Sound_call2)(0xB0, pos);
        }
        actor->pos.y = ((s32 (*)(void *))Obj_ground_height_get)(actor);
        actor->fixed.y = actor->pos.y << 16;
        if (ABS_80106E6C(actor->pos.y - actor->prevPos.y) > 0x20) {
            actor->pos = actor->prevPos;
            actor->fixed = actor->prevFixed;
            actor->routine = 1;
            *(s16 *)&actor->stage = 0;
            actor->blocked = 4;
            break;
        }
        if (work->hit & 0xF00) {
            actor->routine = 1;
            *(s16 *)&actor->stage = 0;
            actor->blocked = 4;
            break;
        }
        if (work->wait == 0 && actor->range < 0x12000) {
            actor->routine = 0xA;
            *(s16 *)&actor->stage = 0;
            work->flags &= ~1;
            break;
        }
        if (work->rest == 0 && actor->range < 0x120000 && ABS_80106E6C(work->turn) < 0x10
            && ((work->aim + 0x400) & 0xFFF) < 0x800) {
            actor->routine = 4;
            *(s16 *)&actor->stage = 0;
            break;
        }
        if (!(work->flags & 0x10)) {
            work->flags |= 1;
        }
        break;
    }
}
#undef ABS_80106E6C

#ifndef ABS
#define ABS(x) ((x) < 0 ? -(x) : (x))
#endif
s16 Vec_turn_step(void *, M2C_UNK *, s16, M2C_UNK);
/* Close attack: walks at the player for 45 frames with animation 4 and a repeated sound,
   turning a little each frame. The hit sphere carries the attack from the parameter row
   meanwhile. A height change over 32 puts it back where it was. Entered when the player is
   very close; at the end it sets the wait before it can be entered again. */
void Actor03_act_attack_near(u8 *actor) {
    GuardState *state = (GuardState *) (actor + 0x328);
    s16 height;
    s16 turn;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 4;
        *(s16 *) (actor + 0x32C) = 0x2D;
        *(s16 *) (actor + 0x330) = ((u8 *) (*(s16 *) (actor + 0x32E) * 0x10 + Actor_param_tbl[actor[2]]))[0xA];
    case 1:
        if (*(s8 *) (actor + 0xA6) == 1) {
            Sound_call2(0xB5, actor + 0x14);
        }
        if ((s16) --state->timer <= 0) {
            state->reload = 0x2D;
            state->flags |= 1;
        }
        turn = ((s32 (*)(void *, void *, s32, s32)) Vec_turn_step)(actor + 0x14, &Player_pos, *(s16 *) (actor + 0x56), 0x20);
        state->turn = turn;
        *(u16 *) (actor + 0x56) = (*(u16 *) (actor + 0x56) + turn) & 0xFFF;
        Obj_move_by_heading(actor, 0x34, 0, 0);
        state->hit = Obj_map_collide(actor);
        height = Obj_ground_height_get(actor);
        *(s16 *) (actor + 0x16) = height;
        *(s32 *) (actor + 0x20) = height << 0x10;
        if (ABS(*(s16 *) (actor + 0x16) - *(s16 *) (actor + 0x2E)) > 0x20) {
            *(EffectVecS *) (actor + 0x14) = *(EffectVecS *) (actor + 0x2C);
            *(EffectVecL *) (actor + 0x1C) = *(EffectVecL *) (actor + 0x34);
        }
        break;
    }
}

extern u8 Actor03_patrol_weight_tbl[];

/* Picks what to do without a target, from the frame's random number and four
   weights: walk straight, walk curving one way or the other, or wait. */
s32 Actor03_patrol_pick(u8 *actor) {
    s16 sum = 0;
    s16 i;
    s32 roll = M2C_FIELD(actor, u16 *, 0x32A) & 0xF;

    for (i = 0; i < 4; i++) {
        sum += Actor03_patrol_weight_tbl[i];
        if (roll < sum) {
            break;
        }
    }
    actor[9] = 2;
    M2C_FIELD(actor, s16 *, 0xA) = 0;
    switch (i) {
    case 0:
        M2C_FIELD(actor, s16 *, 0x66) = 0;
        break;
    case 1:
        M2C_FIELD(actor, s16 *, 0x66) = 0x10;
        break;
    case 2:
        M2C_FIELD(actor, s16 *, 0x66) = -0x10;
        break;
    default:
        actor[9] = 0;
        break;
    }
    return 1;
}

M2C_UNK Vec_move_by_heading(void *, void *, s16, M2C_UNK, s32, s32);
s8 *Shot_alloc();

/* Fires one shot from above the actor, along its facing: shot kind 6 with a
   sound, or kind 9 variant 3 with the second parameter row. The shot is kept
   at actor + 0x374 and moved ahead before its first frame. */
void Actor03_shot_spawn(void *actor) {
    s8 *shot;
    void *placed;
    void *moved;
    void *work;

    shot = Shot_alloc();
    work = actor + 0x328;
    M2C_FIELD(actor, s8 **, 0x374) = shot;
    if (shot != NULL) {
        *shot = 1;
        if (M2C_FIELD(actor, s16 *, 0x32E) == 0) {
            M2C_FIELD(M2C_FIELD(actor, s8 **, 0x374), s8 *, 2) = 6;
            M2C_FIELD(M2C_FIELD(actor, s8 **, 0x374), s8 *, 3) = 0;
            M2C_FIELD(M2C_FIELD(actor, s8 **, 0x374), s32 *, 0x20) = (s32) (M2C_FIELD(actor, s32 *, 0x20) + 0xFFC40000);
            M2C_FIELD(M2C_FIELD(actor, s8 **, 0x374), s32 *, 0x9C) = 0x20;
            M2C_FIELD(M2C_FIELD(actor, s8 **, 0x374), s32 *, 0xA0) = 0x10;
            Sound_call2(0xB2, actor + 0x14);
        } else {
            M2C_FIELD(M2C_FIELD(actor, s8 **, 0x374), s8 *, 2) = 9;
            M2C_FIELD(M2C_FIELD(actor, s8 **, 0x374), s8 *, 3) = 3;
            M2C_FIELD(M2C_FIELD(actor, s8 **, 0x374), s32 *, 0x20) = (s32) (M2C_FIELD(actor, s32 *, 0x20) + 0xFFB00000);
        }
        M2C_FIELD(M2C_FIELD(work, void **, 0x4C), s32 *, 0x1C) = (s32) M2C_FIELD(actor, s32 *, 0x1C);
        M2C_FIELD(M2C_FIELD(work, void **, 0x4C), s32 *, 0x24) = (s32) M2C_FIELD(actor, s32 *, 0x24);
        M2C_FIELD(M2C_FIELD(work, void **, 0x4C), u16 *, 0x64) = (u16) M2C_FIELD(actor, u16 *, 0x56);
        placed = M2C_FIELD(work, void **, 0x4C);
        Vec_fixed_to_short(placed + 0x1C, placed + 0x14);
        moved = M2C_FIELD(work, void **, 0x4C);
        Vec_move_by_heading(moved + 0x14, moved + 0x1C, (s16) M2C_FIELD(moved, u16 *, 0x64), 0x6E0, 0, 0);
    }
}

extern u8 Actor03_zero_vec[];

typedef struct { s16 x, y, z, flag; } Vec16_801041B0;

typedef struct {
    u8 pad0[9];
    u8 limit;
    u8 padA[6];
} Move_801041B0;

typedef struct {
    u16 flags;
    s16 count, timer, move, pause, total;
    u8 padC[8];
    s32 hit;
    u8 pad18[4];
    Vec16_801041B0 from;
    u8 pad24[0x20];
    s16 turn;
} Work_801041B0;

typedef struct {
    u8 pad0[2];
    u8 moveSet, kind;
    u8 pad4[5];
    u8 routine, stage, step;
    u8 padC[8];
    Vec16_801041B0 pos;
    u8 pad1C[0x3A];
    s16 angle;
    u8 pad58[0x16];
    s16 life;
    u8 pad70[0x42];
    s16 lifeBefore;
    u8 padB4[0xAA];
    s16 flash;
    u8 pad160[0x328 - 0x160];
    Work_801041B0 work;
} Actor_801041B0;

#define LIMIT_801041B0 (((Move_801041B0 *)(*(u8 ***)&Actor_param_tbl)[actor->moveSet])[work->move].limit)

/* Takes this frame's hit: low 24 bits are damage, and a hit without the bits
   0x38000000 only makes a sound. At life 0 the death fuse starts. While flag 8
   is set, a heavy hit or enough added damage throws the actor back or forward
   by the side it came from, and less makes it flinch (first parameter row
   only). */
s32 Actor03_damage_take(Actor_801041B0 *actor) {
    Work_801041B0 *work = &actor->work;
    Vec16_801041B0 *pos;
    s32 damage;

    damage = work->hit & 0xFFFFFF;
    if (damage != 0) {
        if (work->hit & 0x38000000) {
            actor->lifeBefore = actor->life;
            actor->life -= damage;
            if (actor->life <= 0) {
                work->flags = (work->flags & ~2) | 0x48;
                damage = LIMIT_801041B0;
            }
            if (work->flags & 8) {
                work->total += damage;
                if (!(work->hit & 0x20000000) && work->total < LIMIT_801041B0) {
                    if (work->move == 0) {
                        if (actor->routine != 6) {
                            *(s16 *)&actor->stage = 0;
                        }
                        actor->routine = 6;
                    }
                    ((void (*)(s32, void *))Sound_call2)(0xA0, &actor->pos);
                } else if (actor->routine == 5) {
                    ((void (*)(s32, void *))Sound_call2)(0xA0, &actor->pos);
                } else {
                    pos = &actor->pos;
                    ((void (*)(s32, void *))Sound_call2)(0xA2, pos);
                    if (work->from.flag & 1) {
                        work->turn = ((s32 (*)(void *, void *))Vec_heading)(pos, &work->from);
                        if (((actor->angle - work->turn + 0x400) & 0xFFF) < 0x800) {
                            actor->routine = 7;
                            actor->angle = work->turn;
                        } else {
                            actor->routine = 8;
                            actor->angle = (work->turn + 0x800) & 0xFFF;
                        }
                    } else {
                        work->turn = ((s32 (*)(void *, void *))Vec_heading)((void *)&Actor03_zero_vec, &work->from);
                        if (((work->turn - actor->angle + 0x400) & 0xFFF) < 0x800) {
                            actor->routine = 8;
                            actor->angle = work->turn;
                        } else {
                            actor->routine = 7;
                            actor->angle = (work->turn + 0x800) & 0xFFF;
                        }
                    }
                    *(s16 *)&actor->stage = 0;
                    work->total = 0;
                }
            } else if (!(work->hit & 0x20000000) && work->total < LIMIT_801041B0) {
                ((void (*)(s32, void *))Sound_call2)(0xA0, &actor->pos);
            } else if (actor->routine != 5) {
                ((void (*)(s32, void *))Sound_call2)(0xA2, &actor->pos);
            } else {
                ((void (*)(s32, void *))Sound_call2)(0xA0, &actor->pos);
            }
            actor->flash = 0x7FFF;
            actor->kind &= ~0x40;
        } else {
            ((void (*)(s32, void *))Sound_call2)(0xA3, &actor->pos);
        }
    }
    return 1;
}
#undef LIMIT_801041B0

extern u8 D_8011A6B0[];
extern u8 D_8011A6B8[];
void Mem_copy_words();
void Actor02_main();

typedef struct { s16 x, y, z, pad; } Vec16_80106FCC;
typedef struct { s32 v[4]; } Fine_80106FCC;

typedef struct {
    u8 pad0[9];
    u8 state;
    u8 padA[0x12];
    s16 x, y, z;
} Part_80106FCC;

typedef struct {
    u16 flags, seed;
    u8 pad4[4];
    u16 color;
    u8 padA[2];
    Vec16_80106FCC mark;
    s32 hit;
    u8 pad18[0x1C];
    u8 path[0x12];
    u16 turn;
    u8 pad48[4];
    void *beam;
    Part_80106FCC *parts[2];
} Work_80106FCC;

typedef struct {
    u8 flags, layer;
    u8 pad2[6];
    u8 state;
    u8 pad9[6];
    u8 events;
    u8 pad10[4];
    Vec16_80106FCC pos;
    Fine_80106FCC fine;
    Vec16_80106FCC oldPos;
    Fine_80106FCC oldFine;
    u8 pad44[0x10];
    s16 rotX;
    u16 angle;
    s16 rotZ, rotPad;
    Vec16_80106FCC oldRot;
    u8 pad64[0x48];
    u8 action, oldAction;
    u8 padAE[0xB0];
    s16 color;
    u8 pad160[0x28];
    Vec16_80106FCC target;
    u8 pad190[0x198];
    Work_80106FCC work;
} Actor_80106FCC;

/* Per-frame entry: remembers last frame's position and angles, runs the mode and draws. Adds a hit
 * sphere, runs the second actor made by init (unless flagged off) and places its own two effects on
 * opposite sides above, turning with the spin angle. Flags in byte 0xF: 0x40 made without the second
 * actor and the effects, 2 the second actor is gone, 1 set byte 9 of the two effects back to 0 once,
 * 4 leave that byte alone. */
void Actor0E_main(void *arg) {
    Actor_80106FCC *actor = arg;
    Work_80106FCC *work;
    s16 i;
    u16 angle;
    extern void (*Actor0E_mode_tbl[])(void *);
    extern s16 Actor0E_part_offset_tbl[];

    actor->oldAction = actor->action;
    actor->oldPos = actor->pos;
    actor->oldFine = actor->fine;
    actor->oldRot = *(Vec16_80106FCC *)&actor->rotX;
    actor->color = 0x4210;
    work = &actor->work;
    work->seed = ((s32 (*)(void))rand)();
    Actor0E_mode_tbl[actor->state](actor);
    ((void (*)(void *, s32, s32))Mem_copy_words)(work->path, 0x1F800120, 6);
    ((void (*)(void *))Obj_model_build_yaw)(actor);
    if (actor->flags & 2) {
        ((void (*)(void *, s32, s32, s32))Shadow_queue_obj)(actor, 0x30, 0x200, 0);
    }
    if (actor->flags & 1) {
        if (work->flags & 4) {
            work->mark = actor->target;
            ((void (*)(void *, s32, s32, s32, s32, void *, s32, s32, s32))Hit_sphere_add)(
                &work->mark, 0x50, 0, 0x8000, actor->layer, &work->hit, work->color | 0x4880000, 0x800000, 0);
        }
        if ((actor->flags & 1) && !(actor->events & 0x40)) {
            if (!(actor->events & 2)) {
                ((void (*)(void *))Actor02_main)(work->beam);
            }
            if (actor->events & 1) {
                if (!(actor->events & 4)) {
                    work->parts[0]->state = 0;
                    work->parts[1]->state = 0;
                }
                actor->events &= ~1;
            }
            for (i = 0; i < 2; i++) {
                *(Vec16_80106FCC *)&D_8011A6B0 = actor->pos;
                *(Fine_80106FCC *)&D_8011A6B8 = actor->fine;
                angle = actor->angle;
                actor->angle = (work->turn + angle) & 0xFFF;
                ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, Actor0E_part_offset_tbl[i], -0x8A0, 0);
                work->parts[i]->x = actor->pos.x;
                work->parts[i]->y = actor->pos.y;
                work->parts[i]->z = actor->pos.z;
                actor->pos = *(Vec16_80106FCC *)&D_8011A6B0;
                actor->fine = *(Fine_80106FCC *)&D_8011A6B8;
                actor->angle = angle;
            }
        }
    }
    work->hit = 0;
}

#include "stage_spawn_pose.h"
extern u8 D_80113FC0[];
extern u8 Actor0E_body_box[];

/* Unless byte 0xF has bit 0x40: takes four effects (two for itself, two whose ids go in 0xD and 0xE
 * for the second actor) and an actor made from the placement record the script byte picks; frees
 * itself if any is missing. Then sets the model and life, drops to the floor and starts play (action 2
 * when it has no parts, else 0). The clean-up after a missing effect is wrong in the original: its
 * loop tests i == 0. When the first effect is missing it frees the pointer before the list (the second
 * actor's, not yet set); when a later one is missing it frees none of those already taken. */
void Actor0E_init(u8 *work) {
    u8 *part = work + 0x328;
    u8 *effect;
    u8 *record;
    s16 i;

    if (!(work[0xF] & 0x40)) {
        for (i = 0; i < 4; i++) {
            effect = (u8 *)Effect_alloc();
            *(u8 **)(part + 0x50 + i * 4) = effect;
            if (effect != NULL) {
                (*(u8 **)(part + 0x50 + i * 4))[0] = 9;
                (*(u8 **)(part + 0x50 + i * 4))[2] = 0xF;
                (*(u8 **)(part + 0x50 + i * 4))[3] = 1;
                (*(u8 **)(part + 0x50 + i * 4))[0xC] = work[3] >> 4;
            } else {
                Actor_free(work);
                while (i == 0) {
                    i--;
                    Effect_free(*(u8 **)(part + 0x50 + i * 4));
                }
                return;
            }
        }
        work[0xD] = (*(u8 **)(part + 0x58))[1];
        work[0xE] = (*(u8 **)(part + 0x5C))[1];
        *(u8 **)(part + 0x4C) = Actor_alloc();
        if (*(u8 **)(part + 0x4C) != NULL) {
            record = &D_80113FC0[*(s8 *)(work + 0xC) * 20];
            (*(u8 **)(part + 0x4C))[0] = record[0];
            (*(u8 **)(part + 0x4C))[2] = record[2];
            (*(u8 **)(part + 0x4C))[3] = record[3];
            (*(u8 **)(part + 0x4C))[4] = record[4];
            (*(u8 **)(part + 0x4C))[5] = record[5];
            *(s32 *)(*(u8 **)(part + 0x4C) + 0xC) = *(s32 *)(record + 8);
            {
                u8 *model = *(u8 **)(part + 0x4C);

                *(SpawnSVec *)(model + 0x2C) = *(SpawnSVec *)(record + 0xC);
                *(SpawnSVec *)(model + 0x14) = *(SpawnSVec *)(model + 0x2C);
            }
            *(s32 *)(*(u8 **)(part + 0x4C) + 0x1C) = *(s32 *)(*(u8 **)(part + 0x4C) + 0x34) = *(s16 *)(*(u8 **)(part + 0x4C) + 0x14) << 16;
            *(s32 *)(*(u8 **)(part + 0x4C) + 0x20) = *(s32 *)(*(u8 **)(part + 0x4C) + 0x38) = *(s16 *)(*(u8 **)(part + 0x4C) + 0x16) << 16;
            *(s32 *)(*(u8 **)(part + 0x4C) + 0x24) = *(s32 *)(*(u8 **)(part + 0x4C) + 0x3C) = *(s16 *)(*(u8 **)(part + 0x4C) + 0x18) << 16;
            *(s16 *)(*(u8 **)(part + 0x4C) + 0x54) = *(s16 *)(*(u8 **)(part + 0x4C) + 0x5C) = 0;
            *(s16 *)(*(u8 **)(part + 0x4C) + 0x56) = *(s16 *)(*(u8 **)(part + 0x4C) + 0x5E) = record[7] << 4;
            *(s16 *)(*(u8 **)(part + 0x4C) + 0x58) = *(s16 *)(*(u8 **)(part + 0x4C) + 0x60) = 0;
            (*(u8 **)(part + 0x4C))[0xD] = work[1];
        } else {
            Actor_free(work);
            for (i = 0; i < 4; i++) {
                Effect_free(*(u8 **)(part + 0x50 + i * 4));
            }
            return;
        }
    }
    *(s16 *)(work + 0x54) = 0;
    *(s16 *)(work + 0x58) = 0;
    *(s32 *)(work + 0x44) = 0;
    *(s32 *)(work + 0x48) = 0;
    *(s32 *)(work + 0x64) = 0;
    work[0] |= 2;
    Obj_model_set(work, 0);
    *(s32 *)(work + 0x158) = 0x02000200;
    *(s32 *)(work + 0x15C) = 0x200;
    *(s32 *)(part + 0x34) = 0;
    *(s32 *)(part + 0x38) = 0;
    *(s32 *)(part + 0x3C) = 0;
    *(s32 *)(part + 0x40) = 0;
    *(s32 *)(part + 0x44) = 0;
    *(s32 *)(part + 0x48) = 0;
    *(u16 *)part = 6;
    *(s32 *)(part + 4) = 0;
    *(s32 *)(part + 8) = 0;
    *(s32 *)(part + 0x14) = 0;
    *(s32 *)(part + 0x18) = 0;
    *(s32 *)(part + 0x28) = 0;
    *(s16 *)(work + 0xB2) = *(s16 *)(work + 0xB0) = *(s16 *)(work + 0x6E) = Actor_param_tbl[work[2]][8] << 4;
    *(u8 **)(work + 0x78) = Actor0E_body_box;
    *(s32 *)(work + 0x20) = (*(s16 *)(work + 0x16) = Obj_ground_height_get(work)) << 16;
    work[8] = 1;
    if (work[0xF] & 0x40) {
        work[9] = 2;
    } else {
        work[9] = 0;
    }
    *(s16 *)(work + 0xA) = 0;
    *(s16 *)(work + 0x15E) = 0x4210;
}

M2C_UNK Actor0E_damage_take();
extern s32 (*Actor0E_act_tbl[])();

/* Mode 1: takes a pending hit when flags allow, runs the action, counts down the timer at 0x332 and,
 * unless flag 8 is set, queues the actor for the test against solid objects. */
void Actor0E_play(UpdateActor *actor) {
    s16 timer;

    if (M2C_FIELD(actor, u16 *, 0x328) & 2) {
        Actor0E_damage_take();
    }
    Actor0E_act_tbl[actor->step](actor);
    timer = M2C_FIELD(actor, s16 *, 0x332);
    if (timer != 0) {
        M2C_FIELD(actor, s16 *, 0x332) = (s16) (timer - 1);
    }
    if (!(M2C_FIELD(actor, u16 *, 0x328) & 8)) {
        Obj_solid_add(actor, 3, -1, 0);
    }
}

void Effect_free(void *work);

/* Mode 2: frees the actor. Unless byte 0xF has bit 0x40, frees its two effects and, unless bit 2
 * says the second actor is gone, that actor and its two effects too. */
void Actor0E_free(u8 *actor) {
    Actor_free(actor);
    if (!(actor[0xF] & 0x40)) {
        Effect_free(*(void **)(actor + 0x378));
        Effect_free(*(void **)(actor + 0x37C));
        if (!(actor[0xF] & 2)) {
            Actor_free(*(void **)(actor + 0x374));
            Effect_free(*(void **)(actor + 0x380));
            Effect_free(*(void **)(actor + 0x384));
        }
    }
}

/* Action 0: only turns the spin angle and keeps the actor on the floor height under it. The contact
 * attack word at 0x330 is cleared. */
void Actor0E_act_wait(u8 *actor) {
    s16 floorY;

    M2C_FIELD(actor, s16 *, 0x330) = 0;
    M2C_FIELD(actor, u16 *, 0x36E) = (u16) ((M2C_FIELD(actor, u16 *, 0x36E) + 0x40) & 0xFFF);
    floorY = Obj_ground_height_get(actor);
    M2C_FIELD(actor, s16 *, 0x16) = floorY;
    M2C_FIELD(actor, s32 *, 0x20) = (s32) (floorY << 0x10);
}

/* Action 2, used without parts: spins until heading plus spin angle is a multiple of a quarter turn,
 * waits 15 frames, then fires two shots (kind 9, variant 1) in opposite directions from above, and
 * repeats. */
void Actor0E_act_shoot(u8 *actor) {
    u8 *work = actor + 0x328;
    u8 *shot;
    s16 i;

    *(s16 *)(actor + 0x330) = 0;
    switch (actor[0xA]) {
    case 0:
        *(u16 *)(actor + 0x36E) = (*(u16 *)(actor + 0x36E) + 0x40) & 0xFFF;
        if ((*(s16 *)(actor + 0x56) + *(u16 *)(actor + 0x36E)) & 0x3FF) {
            break;
        }
        actor[0xA] = 1;
        *(s16 *)(actor + 0x32C) = 0xF;
    case 1:
        if (--*(s16 *)(work + 4) >= 0) {
            break;
        }
        i = 0;
        do {
            shot = (u8 *)Shot_alloc();
            if (shot != 0) {
                shot[0] = 1;
                shot[2] = 9;
                shot[3] = 1;
                *(ActorVector *)(shot + 0x14) = *(ActorVector *)(actor + 0x14);
                *(ActorFixed *)(shot + 0x1C) = *(ActorFixed *)(actor + 0x1C);
                if (i != 0) {
                    *(u16 *)(shot + 0x64) = (*(u16 *)(actor + 0x56) + *(u16 *)(work + 0x46) + 0x800) & 0xFFF;
                } else {
                    *(u16 *)(shot + 0x64) = (*(u16 *)(actor + 0x56) + *(u16 *)(work + 0x46)) & 0xFFF;
                }
                Vec_move_by_heading(shot + 0x14, shot + 0x1C, *(s16 *)(shot + 0x64), 0x600, -0x7C0, 0);
            }
        } while (++i < 2);
        actor[0xA] = 0;
        break;
    }
    *(s32 *)(actor + 0x20) = (*(s16 *)(actor + 0x16) = Obj_ground_height_get(actor)) << 16;
}

#include "stage_w4_drop_vec.h"

/* Action 1, on life gone: a blast, then 10 frames of rising ever more slowly, a second blast, dropped
 * pickups and no more drawing; the second actor is put in mode 4. Made without parts, it then frees
 * itself. Otherwise it stays in step 2 until bit 2 of byte 0xF says the second actor is gone (that
 * actor sets it as it blows up), and then frees itself and its two effects. */
void Actor0E_act_die(u8 *work) {
    u8 *state = work + 0x328;
    u8 *effect;

    switch (work[0xA]) {
    case 0:
        work[0xA] = 1;
        *(s16 *)(work + 0x46) = -0x1E;
        *(s16 *)(work + 0x4E) = 3;
        effect = (u8 *)Effect_alloc();
        if (effect != 0) {
            effect[0] = 5;
            effect[2] = 0x80;
            effect[3] = 0x41;
            *(DropVec *)(effect + 0x38) = *(DropVec *)(work + 0x180);
        }
        *(s8 *)(work + 0xFB) = -1;
        *(s16 *)(work + 0x330) = 0;
        *(s16 *)(work + 0x32C) = 0xA;
        *(u16 *)(work + 0x328) = (*(u16 *)(work + 0x328) & 0xFFFB) | 8;
    case 1:
        if (--*(s16 *)(state + 4) < 0) {
            work[0xA] = 2;
            work[0] &= 0xFD;
            work[0xF] |= 4;
            effect = (u8 *)Effect_alloc();
            if (effect != 0) {
                effect[0] = 5;
                effect[2] = 0x80;
                effect[3] = 0x40;
                *(DropVec *)(effect + 0x38) = *(DropVec *)(work + 0x188);
            }
            Obj_drops_spawn(work, work + 0x180);
            if (!(work[0xF] & 0x42)) {
                (*(u8 **)(state + 0x4C))[8] = 4;
            }
        } else {
            Obj_move_by_heading(work, 0, *(s16 *)(work + 0x46) << 4, 0);
            *(s16 *)(work + 0x46) += *(u16 *)(work + 0x4E);
            Obj_map_collide((UpdateActor *)work);
            break;
        }
    case 2:
        if (!(work[0xF] & 0x40)) {
            if (work[0xF] & 2) {
                Actor_free(work);
                Effect_free(*(void **)(state + 0x50));
                Effect_free(*(void **)(state + 0x54));
            }
        } else {
            Actor_free(work);
        }
        break;
    }
}

/* Takes the hit word at 0x33C. Damage with a type in 0x38000000 comes off the life and flashes the
 * actor; at 0 or less it starts action 1 and clears flag 2 (no more hits). Other damage only makes a
 * sound. Always returns 1. */
M2C_UNK Actor0E_damage_take(u8 *actor) {
    s32 hit = *(s32 *)(actor + 0x33C);
    s32 damage = hit & 0xFFFFFF;

    if (damage != 0) {
        if (hit & 0x38000000) {
            *(u16 *)(actor + 0xB2) = *(u16 *)(actor + 0x6E);
            if ((s16)(*(u16 *)(actor + 0x6E) -= damage) <= 0) {
                actor[9] = 1;
                *(u16 *)(actor + 0xA) = 0;
                *(u16 *)(actor + 0x328) &= 0xFFFD;
                Sound_call2(0xA2, actor + 0x14);
            } else {
                Sound_call2(0xA0, actor + 0x14);
            }
            *(s16 *)(actor + 0x15E) = 0x7FFF;
        } else {
            Sound_call2(0xA3, actor + 0x14);
        }
    }
    return 1;
}

extern void (*Actor37_mode_tbl[])();

typedef struct { s16 x, y, z, pad; } Vec16_8010AD14;
typedef struct { s32 x, y, z, pad; } Vec32_8010AD14;

typedef struct {
    s8 red, green, blue, sounding;
} Glow_8010AD14;

typedef struct {
    u8 pad0[8];
    u32 hit;
} Work_8010AD14;

typedef struct {
    u8 flags;
    u8 pad1[2];
    u8 kind;
    u8 pad4[4];
    u8 state;
    u8 pad9[0xB];
    Vec16_8010AD14 pos;
    Vec32_8010AD14 fixed;
    Vec16_8010AD14 prevPos;
    Vec32_8010AD14 prevFixed;
    u8 pad44[0x10];
    Vec16_8010AD14 angle, prevAngle;
    Glow_8010AD14 glow;
    u8 pad68[0x15E - 0x68];
    s16 color;
    u8 pad160[0x1DA - 0x160];
    s16 noise;
    u8 pad1DC[0x348 - 0x1DC];
    Work_8010AD14 work;
} Actor_8010AD14;

/* One frame: remember the old position and angles, draw a random number for
   the frame and run the current mode. Variant 2 also plays a sound when its red
   colour level leaves or returns to 0, is hidden once it has faded out, and
   flashes when hit. */
void Actor37_main(Actor_8010AD14 *actor) {
    Work_8010AD14 *work = &actor->work;
    Glow_8010AD14 *glow = &actor->glow;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevAngle = actor->angle;
    actor->color = 0x4210;
    actor->noise = ((s32 (*)(void))rand)();
    if (actor->kind == 2 && actor->state != 0) {
        actor->flags |= 2;
    }
    ((void (**)(void *))Actor37_mode_tbl)[actor->state](actor);
    if (actor->kind == 2 && actor->state != 0) {
        if (glow->sounding != 0 && glow->red == 0) {
            ((s32 (*)(s32, void *))Sound_call2)(0x190, &actor->pos);
            glow->sounding = 0;
        }
        if (glow->sounding == 0 && glow->red > 0) {
            ((s32 (*)(s32, void *))Sound_call2)(0x191, &actor->pos);
            glow->sounding = 1;
        }
        if ((actor->color & 0x8000) && glow->blue == 0) {
            actor->flags &= ~2;
        }
    }
    if (actor->kind == 2 && (work->hit & 0xFFFFFF)) {
        actor->color = 0x7FFF;
    }
    work->hit = 0;
}

extern u8 D_80114CA4[];
void Obj_part_scale_init(void *);
void Actor37_play(void *);

/* Init: model, life and hit numbers from the parameter table, sight probe.
   Variant 0 goes to mode 1 and walks; other variants go to mode 3 and wait. Either way
   the play routine of mode 1 is run once at the end. */
void Actor37_init(u8 *actor) {
    u8 *state;

    Obj_part_scale_init(actor);
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    actor[0] |= 2;
    Obj_model_set(actor, 0);
    *(s32 *)(actor + 0x158) = 0x01000100;
    *(s32 *)(actor + 0x15C) = 0x100;
    *(void **)(actor + 0x78) = D_80114CA4;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    actor[0x386] = 0;
    actor[0x73] = Actor_param_tbl[actor[2]][0xA];
    *(s16 *)(actor + 0xC8) = Actor_param_tbl[actor[2]][0xB];
    actor[0x1DC] = 0;
    *(s16 *)(actor + 0x1D8) = 0;
    actor[0x1DD] = 0x1E;
    actor[0x67] = 0;
    actor[0xCA] = 0;
    Sight_probe_init(actor + 0x368, 5, -0x60);
    state = actor + 0x348;
    *(s16 *)(actor + 0xB2) = *(s16 *)(actor + 0xB0) = *(s16 *)(actor + 0x6E) = Actor_param_tbl[actor[2]][8] << 4;
    actor[8] = 1;
    if (actor[3] == 0) {
        *(s16 *)(actor + 0x44) = 0x50;
        actor[9] = 0;
        actor[0xA] = 0;
        actor[0xF] = 0;
        actor[0xAC] = 1;
        actor[0x385] = 0x78;
        actor[0x384] = 0;
    } else {
        actor[8] = 3;
        *(s16 *)(actor + 0x44) = 0x1E0;
        actor[0xAC] = 0;
        actor[0x385] = 0x78;
        actor[0x384] = 0;
    }
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s16 *)(actor + 0x4E) = 0x30;
    Obj_anim_set(actor, actor[0xAC], 0);
    *(s32 *)(state + 8) = 0;
    Actor37_play(actor);
}

extern s16 Player_heading;
s32 Vec_facing_check_fixed(void *, s32, s32, void *, s32, s32);
s32 Hit_side_calc(void *, void *, s32, s32);
void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
void Actor37_ground_step(UpdateActor *arg0);
void ApplyMatrix(void *, void *, void *);
extern void (*Actor37_act_tbl[])(void *);

typedef struct { s16 x, y, z, pad; } Vec16_8010B084;
typedef struct { s32 x, y, z, pad; } Vec32_8010B084;

/* Three bytes at actor + 0x64. What they hold is not known yet. */
typedef struct {
    u8 x0, x1;
    s8 x2;
} Turn_8010B084;

/* At actor + 0xC4. Bits of `flags` used here: 0x02 the two extra hit boxes are
   on, 0x08 the player is touching it this frame, 0x10 it is being knocked back. */
typedef struct {
    u8 pad0[4];
    u16 x4;
    u8 flags;
    u8 x7;
} Body_8010B084;

/* At actor + 0x1D8: how the latest hits add up. `taken` runs down by one a
   frame, `cooldown` is the time left before a light hit counts again. */
typedef struct {
    u16 taken;
    u8 pad2[2];
    u8 hits;
    u8 cooldown;
} Hurt_8010B084;

/* At actor + 0x348: the hit box given to the engine and what came back from
   it. The low 24 bits of `hit` are the damage taken this frame. */
typedef struct {
    Vec16_8010B084 pos;
    s32 hit;
    u8 padC[4];
    u8 x10[8];
    s32 x18;
    u8 pad1C[4];
    u8 x20[0x1A];
    s16 x3A;
    u8 x3C, x3D;
    s8 x3E;
} Touch_8010B084;

typedef struct {
    u8 flags, x1, kind, variant;
    u8 pad4[4];
    u8 routine, step, stage, xB;
    u8 padC[3];
    u8 xF;
    u8 pad10[4];
    Vec16_8010B084 pos;
    Vec32_8010B084 fixed;
    u8 pad2C[0x44 - 0x2C];
    s16 speed, rise;
    u8 pad48[0x56 - 0x48];
    s16 angle;
    u8 pad58[0x64 - 0x58];
    Turn_8010B084 turn;
    u8 pad67[0x6E - 0x67];
    s16 hp;
    u8 pad70[3];
    s8 x73;
    u8 pad74[0x80 - 0x74];
    u32 distance;
    u8 pad84[0xA6 - 0x84];
    u8 xA6;
    u8 padA7[0xAC - 0xA7];
    u8 action;
    u8 padAD[0xB2 - 0xAD];
    s16 prevHp;
    u8 padB4[0xC4 - 0xB4];
    Body_8010B084 body;
    u8 padCC[0x15E - 0xCC];
    s16 x15E;
    u8 pad160[0x180 - 0x160];
    Vec16_8010B084 x180;
    u8 pad188[8];
    Vec16_8010B084 part1;
    u8 pad198[8];
    Vec16_8010B084 part2;
    u8 pad1A8[0x1D8 - 0x1A8];
    Hurt_8010B084 hurt;
    u8 pad1DE[0x228 - 0x1DE];
    u8 m228[0x40];
    u8 m268[0x40];
    u8 pad2A8[0x348 - 0x2A8];
    Touch_8010B084 touch;
} Actor_8010B084;

/* Mode 1. First what happened to it: a hit takes life, and then it dies
   (action 7), is knocked back (a heavy hit, or too much damage in a short time),
   jumps after a second light hit during a chase, or flinches when it and the
   player are not facing each other. Without a hit it picks the next action from whether the sight probe
   reaches the player, the facing and the distance. Then the action runs, and last
   the hit spheres for the next frame are added: the body, and two more that
   follow two moving parts while an attack has them on.
   Where a field is reached through `actor` and where through one of the four
   pointers into it is as the original has it; each choice shows in the base
   register of the instruction. */
void Actor37_play(void *arg) {
    Actor_8010B084 *actor = arg;
    Touch_8010B084 *touch = &actor->touch;
    Body_8010B084 *body = &actor->body;
    Hurt_8010B084 *hurt = &actor->hurt;
    Turn_8010B084 *turn = &actor->turn;
    u8 *player = Player_work;
    s32 damage;
    s32 angle;
    Vec16_8010B084 in;
    Vec32_8010B084 out;

    actor->body.flags &= 0xF7;
    if (Sight_probe_check(actor->touch.x20, (void *)actor) != 0) {
        actor->body.flags |= 8;
    }
    if (actor->hurt.cooldown != 0) {
        actor->hurt.cooldown--;
    }
    if (actor->hurt.taken != 0) {
        actor->hurt.taken--;
    }
    damage = actor->touch.hit & 0xFFFFFF;
    if (damage != 0) {
        if (actor->step == 1) {
            actor->hurt.hits++;
        }
        actor->prevHp = actor->hp;
        actor->hp -= damage;
        actor->hurt.taken += damage;
        if (actor->hp <= 0) {
            actor->step = 7;
            actor->body.flags &= 0xFD;
        } else {
            actor->x15E = 0x7FFF;
            if ((!(actor->body.flags & 0x10) && actor->hurt.taken >= Actor_param_tbl[actor->kind][9]) ||
                (actor->touch.hit & 0x20000000)) {
                if (actor->step != 5) {
                    Sound_call2(0xA2, &actor->pos);
                    body->flags = (body->flags | 0x10) & 0xDF;
                    hurt->taken = 0;
                    hurt->hits = 0;
                    hurt->cooldown = 0x1E;
                    actor->step = 6;
                    angle = Hit_side_calc(&actor->pos, touch->x10, actor->angle, 0);
                    actor->speed = 0xC0;
                    actor->rise = -0xC0;
                    body->flags &= 0xFD;
                    actor->angle = (angle + 0x800) & 0xFFF;
                    if (!(angle & 0xFFFF0000)) {
                        actor->stage = 0;
                        actor->action = 8;
                        Obj_anim_set(actor, 8, 0);
                    } else {
                        actor->stage = 1;
                        actor->action = 0xA;
                        Obj_anim_set(actor, 0xA, 0);
                    }
                }
            } else {
                Sound_call2(0xA0, &actor->pos);
                if (actor->hurt.cooldown != 0) {
                    if (actor->hurt.hits == 2 && actor->step != 5) {
                        actor->step = 5;
                        actor->stage = 0;
                        actor->action = 6;
                        Obj_anim_set(actor, 6, 0);
                        actor->body.flags |= 0x40;
                    }
                } else {
                    actor->hurt.cooldown = 0x1E;
                    actor->hurt.hits = 0;
                    if (Vec_facing_check_fixed(&actor->fixed, actor->angle, 0x400, player + 0x1C, Player_heading, 0x400) == 0 &&
                        actor->step != 8) {
                        actor->step = 6;
                        actor->stage = 4;
                        Vec_turn_step(&actor->pos, (void *)(player + 0x14), actor->angle, actor->touch.x3A);
                        actor->action = 0xD;
                        Obj_anim_set(actor, 0xD, 0);
                    }
                }
            }
        }
    } else if (actor->step != 2 && actor->step != 3 && actor->step != 4 && actor->step != 5 &&
               !(actor->body.flags & 0x10) && actor->step != 8) {
        if (actor->touch.x3E != 0) {
            actor->touch.x3E--;
        }
        if (actor->body.flags & 8) {
            if (actor->step != 1) {
                if (Vec_facing_check_fixed(&actor->fixed, actor->angle, 0x400, player + 0x1C, Player_heading, 0x400) != 0) {
                    if (actor->distance > 0x80000) {
                        actor->step = 1;
                        actor->stage = 0;
                    } else if (actor->distance <= 0x1E847 && actor->touch.x3E == 0) {
                        if (actor->variant != 2) {
                            actor->step = 3;
                            actor->stage = 0;
                        } else {
                            actor->step = 3;
                            actor->stage = 5;
                            actor->turn.x2 = 0;
                            actor->turn.x1 = 0;
                            actor->turn.x0 = 0;
                        }
                        touch->x3A = 0x80;
                    } else {
                        actor->step = 0;
                        actor->stage = 6;
                        if (!(body->flags & 0x80)) {
                            body->x7 = 0;
                            body->flags |= 0x80;
                        }
                        touch->x3A = 0x10;
                        if (actor->variant != 2 && !(body->flags & 1)) {
                            actor->step = 4;
                            actor->action = 5;
                            body->flags = (body->flags | 3) & 0x7F;
                            Obj_anim_set(actor, actor->action, 0);
                        }
                    }
                } else {
                    actor->step = 0;
                    actor->stage = 6;
                    if (!(actor->body.flags & 0x80)) {
                        actor->body.x7 = 0;
                        actor->body.flags |= 0x80;
                    }
                    actor->touch.x3A = 0x10;
                    if (actor->distance <= 0x1E847 && actor->touch.x3E == 0) {
                        if (actor->variant != 2) {
                            actor->step = 3;
                            actor->stage = 0;
                        } else {
                            actor->step = 3;
                            actor->stage = 5;
                            actor->turn.x2 = 0;
                            actor->turn.x1 = 0;
                            actor->turn.x0 = 0;
                        }
                        body->flags &= 0x7F;
                        touch->x3A = 0x80;
                    }
                }
            }
            if (actor->step == 0 && actor->stage == 6 && actor->action != 1) {
                actor->action = 1;
                Obj_anim_set(actor, 1, 0);
            }
        } else if (actor->step == 0) {
            if (actor->stage == 6) {
                actor->speed = 0x50;
                actor->stage = 0;
                actor->xF = 0;
                actor->touch.x3D = 0x78;
                actor->touch.x3C = 0;
                actor->body.flags &= 0x7E;
            }
        }
    }
    Actor37_act_tbl[actor->step](actor);
    if (actor->xA6 & 4) {
        Sound_call2(0x159, &actor->pos);
    } else if (actor->xA6 & 8) {
        Sound_call2(0x15A, &actor->pos);
    }
    if (actor->step != 5 && actor->step != 6 && actor->step != 7) {
        Actor37_ground_step((void *)actor);
    }
    if (actor->variant == 2) {
        if ((actor->x15E & 0x8000) && turn->x2 == 0) {
            actor->flags &= 0xFD;
        }
        if (!(actor->flags & 2)) {
            touch->pos = actor->x180;
            Hit_sphere_add(touch, 0x50, 0, 0x8000, actor->x1, &touch->hit, actor->x73 | 0x04080000, 0x800000, 0x80);
        } else {
            touch->pos = actor->x180;
            Hit_sphere_add(touch, 0x50, 0, 0x8000, actor->x1, &touch->hit, actor->x73 | 0x04080000, 0x800000, 0);
        }
    } else {
        touch->pos = actor->x180;
        Hit_sphere_add(touch, 0x50, 0, 0x8000, actor->x1, &touch->hit, actor->x73 | 0x04080000, 0x800000, 0);
    }
    if (body->flags & 2) {
        in.x = 0;
        in.y = 0x4D0;
        in.z = -0x20;
        ApplyMatrix(actor->m228, &in, &out);
        touch->pos.x = actor->part1.x + out.x;
        touch->pos.y = actor->part1.y + out.y;
        touch->pos.z = actor->part1.z + out.z;
        Hit_sphere_add(touch, 0x28, 0, 0x8000, actor->x1, &touch->x18, body->x4 | 0x05080000, 0, 0x80);
        ApplyMatrix(actor->m268, &in, &out);
        touch->pos.x = actor->part2.x + out.x;
        touch->pos.y = actor->part2.y + out.y;
        touch->pos.z = actor->part2.z + out.z;
        Hit_sphere_add(touch, 0x28, 0, 0x8000, actor->x1, &touch->x18, body->x4 | 0x05080000, 0, 0x80);
    }
    if (actor->variant != 2 && (actor->flags & 2)) {
        Shadow_queue_obj((void *)actor, 0xA0, 0x200, 0);
    }
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor37_free alone has 144
 * copies in 33 level files -- so the C here is written to be copy-pasted.
 *
 * Notes that cost iterations, keep them:
 *  - PosXYZ being 2-aligned is load-bearing: it is what makes `w->pos =
 *    w->homePos` compile to the lwl/lwr + swl/swr pair instead of lw/sw.
 *  - lh vs lhu here is NOT a signedness signal on the field. Every 16-bit field
 *    below is s16; cc1-27 emits lhu when the value is only consumed by
 *    truncating arithmetic and lh when the full value matters. `angle` appears
 *    as both.
 *  - A 16-bit field tested after arithmetic emits `sll 16` when s16 and
 *    `andi 0xffff` when u16 (func_801083DC).
 *
 * Mirror of this file lives at src/ST03B/... (identical code chunk). Keep in sync.
 */

/* A second object genus in this cluster: actor/NPC handlers that talk to the
 * player. Kept as its own typedef because its 0x14 block is three u16 world
 * coords (not WORK's PosXYZ) and its 0x56 angle is u16 (not s16) -- and
 * signedness here is load-bearing, so merging the two would break both. */

/* Aggregate spelling is load-bearing: as a scalar, GCC 2.7 proves it cannot
 * alias a struct store and hoists the load above it. See LESSONS. */

/* Mode 2: gives the actor's slot back. */
void Actor37_free(void) {
    Actor_free();
}

extern u16 Game_stage_no;

/* Mode 3: waits until the player is near (or the stage number is 0x21D), then
   goes to mode 1 with the jump action. Variant 2 stays faded out meanwhile. */
void Actor37_wait(UpdateActor *arg0) {
    u8 *s1;

    s1 = (u8 *)arg0 + 0x64;
    if (*(u32 *)((u8 *)arg0 + 0x80) <= 0x80000 || Game_stage_no == 0x21D) {
        *((u8 *)arg0 + 0x8) = 1;
        *((u8 *)arg0 + 0x9) = 5;
        *((u8 *)arg0 + 0xA) = 0;
        *((u8 *)arg0 + 0xAC) = 6;
        Obj_anim_set(arg0, 6, 0);
        *((u8 *)arg0 + 0xCA) = *((u8 *)arg0 + 0xCA) | 0x40;
    } else {
        Obj_anim_step(arg0);
    }
    if (*((u8 *)arg0 + 0x3) == 2) {
        *(s16 *)((u8 *)arg0 + 0x15E) = -0x8000;
        s1[2] = 0;
        s1[1] = 0;
        s1[0] = 0;
    }
}

extern void (*D_80114CE4[])(u8 *);
/* Action 0: walking about, with quarter turns to one side, and following the player in step 6. Runs the
   step routine, then for variant 2 fades the colour away. */
void Actor37_act_walk(u8 *actor) {
    u16 r;
    u16 g;
    u16 b;

    D_80114CE4[actor[0xA]](actor);
    if (actor[3] == 2) {
        r = actor[0x64] & 0x1F;
        g = actor[0x65] & 0x1F;
        b = actor[0x66] & 0x1F;
        M2C_FIELD(actor, u16 *, 0x15E) = r | (g << 5) | (b << 0xA);
        actor[0x64] -= 4;
        actor[0x65] -= 4;
        if ((s8) actor[0x64] < 0) {
            actor[0x64] = 0;
            actor[0x65] = 0;
            M2C_FIELD(actor, u16 *, 0x15E) |= 0x8000;
        }
        if (M2C_FIELD(actor, s16 *, 0x15E) & 0x8000) {
            if ((s8) --actor[0x66] < 0) {
                actor[0x66] = 0;
            }
        }
    }
}

s32 Actor37_act_walk_turn(void *);

/* Walk step: turns around at a wall. After the walk timer, at an animation
   mark, it may stop for a quarter turn, which starts from the heading stored here. */
void Actor37_act_walk_move(u8 *actor) {
    s32 unused[1];

    if (M2C_FIELD(actor, s32 *, 0xC4) & 0xF00) {
        M2C_FIELD(actor, s16 *, 0x380) = (M2C_FIELD(actor, u16 *, 0x56) + 0x800) & 0xFFF;
        actor[0xA] = 5;
        if (M2C_FIELD(actor, s16 *, 0x56) > M2C_FIELD(actor, s16 *, 0x380)) {
            actor[0xAC] = 0xE;
        } else {
            actor[0xAC] = 0xD;
        }
        Obj_anim_set(actor, actor[0xAC], 0);
        Actor37_act_walk_turn(actor);
        return;
    }
    Obj_move_by_heading((void *)actor, M2C_FIELD(actor, s16 *, 0x44), 0, 0);
    if (M2C_FIELD(actor, s8 *, 0x385) == 0) {
        if (M2C_FIELD(actor, s8 *, 0xA6) == 1) {
            if (!(M2C_FIELD(actor, u16 *, 0x1DA) & 1)) {
                if (M2C_FIELD(actor, s8 *, 0xF) == 0) {
                    actor[0x384]++;
                }
                if (actor[0x384] != 1) {
                    actor[0x385] = 0x78;
                    actor[0xF] = 0;
                    return;
                }
            }
            actor[0xA] = 3;
            M2C_FIELD(actor, s8 *, 0xD) = -0x80;
            actor[0xE] = 0;
            actor[0xF] = 3;
            M2C_FIELD(actor, ActorVector *, 0x378) = M2C_FIELD(actor, ActorVector *, 0x14);
            M2C_FIELD(actor, u16 *, 0x380) = M2C_FIELD(actor, u16 *, 0x56);
            actor[0x385] = 0xA;
            actor[0x384] = 0;
        }
    } else {
        M2C_FIELD(actor, s8 *, 0x385)--;
    }
}

/* Turns by 0x40 a frame until it is a quarter turn from the stored heading, to
   one side or the other (byte 0xE), then sets step 2 and a timer of 5. Actions 0
   and 8 both use it. The end is an exact match, so it is only sure to come when
   the turn began at the stored heading. */
void Actor37_quarter_turn(void *actor) {
    s16 heading;
    s16 heading2;
    s16 turned;

    if (M2C_FIELD(actor, s8 *, 0xE) == 0) {
        heading = M2C_FIELD(actor, s16 *, 0x56);
        if (heading != ((M2C_FIELD(actor, s16 *, 0x380) - 0x400) & 0xFFF)) {
            turned = heading - 0x40;
            goto block_6;
        }
        goto block_4;
    }
    heading2 = M2C_FIELD(actor, s16 *, 0x56);
    if (heading2 == ((M2C_FIELD(actor, s16 *, 0x380) + 0x400) & 0xFFF)) {
block_4:
        M2C_FIELD(actor, s8 *, 0xA) = 2;
        M2C_FIELD(actor, s8 *, 0x385) = 5;
    } else {
        turned = heading2 + 0x40;
block_6:
        M2C_FIELD(actor, s16 *, 0x56) = turned;
    }
    M2C_FIELD(actor, s16 *, 0x56) = (s16) ((u16) M2C_FIELD(actor, s16 *, 0x56) & 0xFFF);
}

/* When the wait after the quarter turn ends, walks on in the new heading. */
void Actor37_act_walk_quarter_end(void *actor) {
    u8 timer;

    timer = M2C_FIELD(actor, u8 *, 0x385) - 1;
    M2C_FIELD(actor, u8 *, 0x385) = timer;
    if ((timer << 0x18) == 0) {
        M2C_FIELD(actor, s16 *, 0x44) = 0x50;
        M2C_FIELD(actor, u8 *, 0x385) = 0x78U;
        M2C_FIELD(actor, s8 *, 0xA) = 0;
        M2C_FIELD(actor, s8 *, 0xAC) = 1;
        M2C_FIELD(actor, u8 *, 0xCA) = (u8) (M2C_FIELD(actor, u8 *, 0xCA) & 0xFE);
        Obj_anim_set(actor, 1, 0);
    }
}

/* Starts the quarter turn; a random bit of the frame picks the side. */
void Actor37_act_walk_quarter_start(u8 *actor) {
    actor[0xA] = 1;
    actor[0x385] = 0xA;
    if (*(u16 *)(actor + 0x1DA) & 1) {
        actor[0xE] = 0;
        actor[0xAC] = 0xD;
    } else {
        actor[0xE] = 1;
        actor[0xAC] = 0xE;
    }
    Obj_anim_set(actor, actor[0xAC], 0);
}

/* Waits for the timer, then goes to step 1 (the quarter turn). Nothing was found
   that sets this step. */
void Actor37_act_walk_wait(void *actor) {
    s8 timer;

    timer = M2C_FIELD(actor, s8 *, 0x385);
    if (timer == 0) {
        M2C_FIELD(actor, s8 *, 0xA) = 1;
        return;
    }
    M2C_FIELD(actor, s8 *, 0x385) = (s8) (timer - 1);
}

/* Turns toward the stored heading by 0x80 a frame. On arrival it walks again. */
s32 Actor37_act_walk_turn(void *arg) {
    u8 *actor = arg;
    s16 heading = *(s16 *)(actor + 0x56);
    s16 target = *(s16 *)(actor + 0x380);

    if (heading == target) {
        *(s16 *)(actor + 0x44) = 0x50;
        actor[0xA] = 0;
        actor[0xF] = 0;
        actor[0x384] = 0;
        actor[0xAC] = 1;
        actor[0xCA] &= 0xFE;
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 1, 0);
    } else if (target < heading) {
        *(s16 *)(actor + 0x56) = heading - 0x80;
    } else {
        *(s16 *)(actor + 0x56) = heading + 0x80;
    }
    *(u16 *)(actor + 0x56) &= 0xFFF;
}

typedef struct {
    u8 pad00[3];
    u8 kind;
    u8 pad04[4];
    s32 id;
    u8 pad0C[8];
    s16 pos[4];
    u8 pad1C[0x28];
    s16 speed;
    u8 pad46[0x10];
    u16 angle;
    u8 pad58[0x72];
    u8 flags;
    u8 count;
} Actor_8010BED8;
typedef struct {
    u8 pad00[0x3A];
    s16 turn;
} Work_8010BED8;

/* Turns toward the player and moves ahead at its own speed: a walk in action 0, a run
   in actions 1 and 2. Variant 2 in action 0, step 6 does so for 180 frames and then
   starts action 1. */
void Actor37_follow(void *arg) {
    Actor_8010BED8 *actor = arg;
    Work_8010BED8 *work = (Work_8010BED8 *)((u8 *)arg + 0x348);

    if (actor->kind == 2 && (actor->id & 0xFFFF00) == 0x60000) {
        if (actor->count < 0xB4) {
            actor->angle = (actor->angle + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor->pos, (void *)&Player_pos, *(s16 *)&actor->angle, work->turn)) & 0xFFF;
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, 0, 0);
            actor->count++;
        } else {
            actor->count = 0;
            ((u8 *)actor)[9] = 1;
            ((u8 *)actor)[0xA] = 0;
            actor->flags &= 0x7F;
        }
    } else {
        actor->angle = (actor->angle + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor->pos, (void *)&Player_pos, *(s16 *)&actor->angle, work->turn)) & 0xFFF;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, 0, 0);
    }
}

typedef struct {
    u8 pad0[3];
    u8 variant;
    u8 pad4[6];
    u8 step;
    u8 padB[0x64 - 0xB];
    s8 red, green, blue;
    u8 pad67[0x15E - 0x67];
    s16 color;
    u8 pad160[0x387 - 0x160];
    s8 delay;
} Actor_8010BFE4;

/* Action 1: chasing the player. Runs the step routine; variant 2 then waits out
   its delay and fades its colour in. */
void Actor37_act_chase(void *arg) {
    extern void (*D_80114D00[])();
#define actor ((Actor_8010BFE4 *)arg)
    s8 delay;

    D_80114D00[actor->step]();
    if (actor->variant == 2) {
        delay = actor->delay;
        if (delay == 0) {
            actor->color = (actor->red & 0x1F) | ((actor->green & 0x1F) << 5) | ((actor->blue & 0x1F) << 10);
            actor->blue++;
            actor->color |= 0x8000;
            if (actor->blue >= 0x10) {
                s8 red;

                actor->color &= 0x7FFF;
                actor->blue = 0x10;
                red = actor->red;
                if (red != 0x10) {
                    actor->red = red + 4;
                    actor->green += 4;
                }
            }
        } else {
            actor->delay = delay - 1;
            actor->color = -0x8000;
            actor->blue = 0;
            actor->green = 0;
            actor->red = 0;
        }
    }
}
#undef actor

/* Chase start: standing animation, a short wait, and the time limit of the chase. */
void Actor37_act_chase_start(void *actor) {
    M2C_FIELD(actor, s8 *, 0xAC) = 0;
    Obj_anim_set(actor, 0, 0);
    M2C_FIELD(actor, s8 *, 0x385) = 0xA;
    M2C_FIELD(actor, s8 *, 0x1DE) = 0x5A;
    M2C_FIELD(actor, s8 *, 0xA) = 1;
    M2C_FIELD(actor, s8 *, 0x387) = 1;
}

/* Turns toward the player until the wait ends, then starts running. */
void Actor37_act_chase_turn(u8 *actor) {
    s8 two;

    M2C_FIELD(actor, s8 *, 0x387) = 1;
    if (M2C_FIELD(actor, s8 *, 0x385) != 0) {
        M2C_FIELD(actor, s8 *, 0x385)--;
        M2C_FIELD(actor, u16 *, 0x56) = (M2C_FIELD(actor, u16 *, 0x56) + Vec_turn_step(actor + 0x14, &Player_pos, M2C_FIELD(actor, s16 *, 0x56), 0x80)) & 0xFFF;
    } else {
        two = 2;
        actor[0xAC] = two;
        Obj_anim_set(actor, 2, 0);
        if (actor[3] == 2) {
            actor[0x387] = 7;
            actor[0x64] = 0;
            actor[0x65] = 0;
            actor[0x66] = 0;
        }
        M2C_FIELD(actor, s16 *, 0x44) = 0x1E0;
        actor[0xA] = two;
        M2C_FIELD(actor, s16 *, 0x382) = 0x10;
    }
}

s32 Vec_facing_check_fixed(void *, s32, s32, void *, s32, s32);
void Actor37_follow(void *);
void Actor37_act_chase_pass(u8 *);
void Actor37_act_run_attack(void *);
extern u8 Player_pos_fixed[];
extern s16 Player_heading;
/* Runs at the player. Close enough, it starts the attack of action 2. When the two
   no longer face each other or time runs out it runs straight on (step 3); variant 2
   out of time jumps (action 5) instead. */
void Actor37_act_chase_run(u8 *actor) {
    if ((Vec_facing_check_fixed(actor + 0x1C, *(s16 *) (actor + 0x56), 0x400, Player_pos_fixed, Player_heading, 0x400) == 0 ||
         actor[0x1DE] == 0)) {
        if (actor[3] == 2 && actor[0x1DE] == 0) {
            actor[9] = 5;
            actor[0xA] = 0;
            actor[0xAC] = 6;
            Obj_anim_set(actor, 6, 0);
            actor[0xCA] |= 0x40;
        } else {
            actor[0xA] = 3;
            actor[0x385] = 0x14;
            actor[0xCB] = 0;
            actor[0xCA] |= 0x80;
            Actor37_act_chase_pass(actor);
        }
    } else {
        actor[0x1DE]--;
        if (*(u32 *) (actor + 0x80) <= 0x1387F) {
            actor[0xAC] = 4;
            actor[9] = 2;
            actor[0xCA] |= 2;
            Obj_anim_set(actor, actor[0xAC], 0);
            Sound_call2(0x15B, actor + 0x14);
            *(u16 *) (actor + 0xC8) = Actor_param_tbl[actor[2]][0xC];
            Actor37_act_run_attack(actor);
        } else {
            Actor37_follow(actor);
        }
    }
}

/* Running straight on: turns around at a wall, else keeps going for the timer and
   then to the next animation mark, and returns to action 0. The step stays 3, which
   in action 0 starts a quarter turn; the heading that turn is measured from is not
   stored here. */
void Actor37_act_chase_pass(u8 *actor) {
    if (*(s32 *)(actor + 0xC4) & 0xF00) {
        *(s16 *)(actor + 0x44) = 0x50;
        actor[0xA] = 5;
        actor[9] = 0;
        *(s16 *)(actor + 0x380) = (*(u16 *)(actor + 0x56) + 0x800) & 0xFFF;
        if (*(s16 *)(actor + 0x380) < *(s16 *)(actor + 0x56)) {
            actor[0xAC] = 0xE;
        } else {
            actor[0xAC] = 0xD;
        }
        Obj_anim_set(actor, actor[0xAC], 0);
        Actor37_act_walk_turn(actor);
    } else if (*(s8 *)(actor + 0x385) != 0) {
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), 0, 0);
        actor[0x385]--;
    } else if (*(s8 *)(actor + 0xA6) != 1) {
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), 0, 0);
    } else {
        actor[9] = 0;
        *(s16 *)(actor + 0x44) = 0x50;
    }
}

/* Waits for the timer, then returns to action 0 without changing the step (4).
   Nothing was found that sets this step. */
void Actor37_act_chase_wait(void *actor) {
    s8 timer;

    timer = M2C_FIELD(actor, s8 *, 0x385);
    if (timer != 0) {
        M2C_FIELD(actor, s8 *, 0x385) = (s8) (timer - 1);
        return;
    }
    M2C_FIELD(actor, s8 *, 9) = 0;
    M2C_FIELD(actor, s16 *, 0x44) = 0x50;
}

typedef struct {
    u8 pad0[0x3A];
    s16 delay;
    u8 pad3C[2];
    u8 count;
} Work_8010C4A4;

typedef struct {
    u8 pad0[6];
    u8 flags, hit;
} Body_8010C4A4;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[5];
    u8 routine, stage;
    u8 padB[0x39];
    s16 speedY;
    u8 pad46[0x1E];
    s8 red, green, blue;
    u8 pad67[0x3F];
    s8 frame, ended;
    u8 padA8[0x1C];
    Body_8010C4A4 body;
    u8 padCC[0x15E - 0xCC];
    s16 color;
    u8 pad160[0x348 - 0x160];
    Work_8010C4A4 work;
} Actor_8010C4A4;

/* Action 2: the attack out of a chase, with the two moving hit spheres on. It
   turns and moves while the animation mark is still 0. At the end of the
   animation it goes to action 0 and leaves the step as it was (2, the wait after a
   quarter turn); variant 2 goes to action 8. Variant 2 fades its colour in meanwhile. */
void Actor37_act_run_attack(void *arg) {
    Actor_8010C4A4 *actor = arg;
    Work_8010C4A4 *work = &actor->work;
    Body_8010C4A4 *body = &actor->body;

    if (actor->frame == 0) {
        work->delay = 0x20;
        ((void (*)(void *))Actor37_follow)(actor);
    }
    if (actor->kind == 2) {
        actor->color = (actor->red & 0x1F) | ((actor->green & 0x1F) << 5) | ((actor->blue & 0x1F) << 10);
        actor->blue++;
        actor->color |= 0x8000;
        if (actor->blue >= 0x10) {
            actor->color &= 0x7FFF;
            actor->blue = 0x10;
            if (actor->red != 0x10) {
                actor->red += 4;
                actor->green += 4;
            }
        }
    }
    if (actor->ended == -1) {
        if (actor->kind != 2) {
            body->flags &= ~2;
            actor->speedY = 0x50;
            actor->routine = 0;
            work->delay = 0x10;
            work->count = 0x3C;
            body->hit = 0;
            body->flags |= 0x80;
        } else {
            actor->routine = 8;
            actor->stage = 0;
        }
    }
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Actor37_act_stand_attack(u8 *work) {
    D_80114D14[work[0xa]](work);
}

/* Action 3 step: turns toward the player; once facing, starts the attack
   animation and switches the two moving hit spheres on. */
void Actor37_act_stand_attack_turn(u8 *actor)
{
    s16 delta;

    delta = Vec_turn_step(actor + 0x14, &Player_pos, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x382));
    *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + delta) & 0xFFF;
    if (delta == 0) {
        actor[0xAC] = 3;
        actor[0xCA] |= 2;
        Obj_anim_set(actor, actor[0xAC], 0);
        *(u16 *)(actor + 0xC8) = Actor_param_tbl[actor[2]][0xB];
        actor[0xA] = 1;
    }
}

/* Action 3 step: waits for animation mark 2. */
void Actor37_act_stand_attack_wait(void *actor) {
    if (M2C_FIELD(actor, s8 *, 0xA6) == 2) {
        M2C_FIELD(actor, s8 *, 0xA) = 2;
    }
}

/* Action 3 step: raises the byte at 0x395 by 8 a frame until animation mark 1.
   Nothing was found that reads that byte for anything else. */
void Actor37_act_stand_attack_raise(void *actor) {
    M2C_FIELD(actor, u8 *, 0x395) = (u8) (M2C_FIELD(actor, u8 *, 0x395) + 8);
    if (M2C_FIELD(actor, s8 *, 0xA6) == 1) {
        M2C_FIELD(actor, s8 *, 0xA) = 3;
    }
}

/* Action 3 step: lowers the byte at 0x395 again; at 0x20 or less the two moving
   hit spheres go off. */
void Actor37_act_stand_attack_lower(void *actor) {
    u8 level;

    level = M2C_FIELD(actor, u8 *, 0x395) - 8;
    M2C_FIELD(actor, u8 *, 0x395) = level;
    if ((u32) (level & 0xFF) < 0x21U) {
        M2C_FIELD(actor, s8 *, 0xA) = 4;
        M2C_FIELD(actor, u8 *, 0xCA) = (u8) (M2C_FIELD(actor, u8 *, 0xCA) & 0xFD);
    }
}

/* Action 3 step: at the end of the animation, back to action 0 at step 6, which
   follows the player; variant 2 goes to action 8 instead. */
void Actor37_act_stand_attack_end(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *motion = actor + 0xC4;

    if (*(s8 *) (actor + 0xA7) == -1) {
        actor[0x386] = 0x3C;
        if (actor[3] != 2) {
            actor[9] = 0;
            actor[0xA] = 6;
        } else {
            actor[9] = 8;
            actor[0xA] = 0;
        }
        if (motion[6] & 0x80) {
            motion[7] = 0;
            motion[6] |= 0x80;
        }
        *(s16 *) (state + 0x3A) = 0x10;
        actor[0xAC] = 1;
        Obj_anim_set(actor, 1, 0);
    }
}

typedef struct {
    u8 pad0[0xA];
    u8 stage;
    u8 padB[0x64 - 0xB];
    s8 red, green, blue;
    u8 pad67[0xAC - 0x67];
    u8 action;
    u8 padAD[0x15E - 0xAD];
    s16 colour;
} Actor_8010C7F4;

/* Action 3 step, where variant 2 enters: starts animation 5, goes on to step 6 and
   begins to fade the colour in. */
void Actor37_act_stand_attack_appear(Actor_8010C7F4 *actor) {
    s8 red;

    actor->action = 5;
    Obj_anim_set(actor, 5, 0);
    actor->stage = 6;
    actor->colour = (actor->red & 0x1F) | ((actor->green & 0x1F) << 5) | ((actor->blue & 0x1F) << 10);
    actor->blue++;
    actor->colour |= 0x8000;
    if (actor->blue >= 0x10) {
        actor->colour &= 0x7FFF;
        actor->blue = 0x10;
        red = actor->red;
        if (red != 0x10) {
            actor->red = red + 4;
            actor->green += 4;
        }
    }
}

typedef struct {
    u8 pad0[0xA];
    u8 step;
    u8 padB[9];
    s16 pos[4];
    u8 pad1C[0x56 - 0x1C];
    s16 angle;
    u8 pad58[0xC];
    s8 red, green, blue;
    u8 pad67[0xA7 - 0x67];
    s8 frame;
    u8 padA8[0x15E - 0xA8];
    s16 color;
    u8 pad160[0x382 - 0x160];
    s16 turnSpeed;
} Actor_8010C8BC;

/* Action 3 step: turns toward the player until the animation ends, fading the
   colour in. */
void Actor37_act_stand_attack_appear_turn(Actor_8010C8BC *actor) {
    actor->angle = (actor->angle
        + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor->pos, (void *)&Player_pos, actor->angle, actor->turnSpeed)) & 0xFFF;
    if (actor->frame == -1) {
        actor->step = 0;
    }
    actor->color = (actor->red & 0x1F) | ((actor->green & 0x1F) << 5) | ((actor->blue & 0x1F) << 10);
    actor->blue++;
    actor->color |= 0x8000;
    if (actor->blue >= 0x10) {
        actor->color &= 0x7FFF;
        actor->blue = 0x10;
        if (actor->red != 0x10) {
            actor->red += 4;
            actor->green += 4;
        }
    }
}

/* Action 4: turns toward the player until the animation ends, then chases.
   Variant 2 fades its colour away meanwhile. */
void Actor37_act_turn(u8 *actor) {
    u16 r;
    u16 g;
    u16 b;

    *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, &Player_pos, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x382))) & 0xFFF;
    if (*(s8 *)(actor + 0xA7) == -1) {
        actor[9] = 1;
        actor[0xA] = 0;
    }
    if (actor[3] == 2) {
        r = actor[0x64] & 0x1F;
        g = actor[0x65] & 0x1F;
        b = actor[0x66] & 0x1F;
        *(u16 *)(actor + 0x15E) = r | (g << 5) | (b << 0xA);
        actor[0x64] -= 4;
        actor[0x65] -= 4;
        if ((s8)actor[0x64] < 0) {
            actor[0x64] = 0;
            actor[0x65] = 0;
            *(u16 *)(actor + 0x15E) |= 0x8000;
        }
        if (*(s16 *)(actor + 0x15E) & 0x8000) {
            if ((s8)--actor[0x66] < 0) {
                actor[0x66] = 0;
            }
        }
    }
}

extern void (*D_80114D30[])();

typedef struct { s16 x, y, z, pad; } Vec16_8010CAB4;
typedef struct { s32 x, y, z, pad; } Vec32_8010CAB4;

typedef struct {
    s32 hit;
    u8 pad4[2];
    u8 flags;
} Ground_8010CAB4;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[5];
    u8 routine, step;
    u8 padB[9];
    Vec16_8010CAB4 pos;
    Vec32_8010CAB4 fixed;
    Vec16_8010CAB4 prevPos;
    u8 pad34[0x64 - 0x34];
    s8 red, green, blue;
    u8 pad67[0x74 - 0x67];
    u8 unk74;
    u8 pad75[0xAC - 0x75];
    u8 action;
    u8 padAD[0xC4 - 0xAD];
    Ground_8010CAB4 ground;
    u8 padCC[0x15E - 0xCC];
    s16 color;
} Actor_8010CAB4;

/* Action 5: a jump. Runs the step routine, fades variant 2 away, then moves it
   against the map. Unless bit 0x40 of byte 0xCA is set it also tests the floor: a
   floor 0x10 or more below starts this action if the step routine has just left it,
   and reaching the floor while in it starts the landing step. */
void Actor37_act_jump(Actor_8010CAB4 *actor) {
    Ground_8010CAB4 *ground = &actor->ground;
    s32 y;

    ((void (**)(void *))D_80114D30)[actor->step](actor);
    if (actor->kind == 2) {
        s8 blue = actor->blue;

        if (blue == 0) {
            actor->color = 0x8000;
            actor->blue = 0;
            actor->green = 0;
            actor->red = 0;
        } else {
            actor->color = (actor->red & 0x1F) | ((actor->green & 0x1F) << 5) | ((blue & 0x1F) << 10);
            actor->red -= 4;
            actor->green -= 4;
            if (actor->red < 0) {
                actor->red = 0;
                actor->green = 0;
                *(u16 *)&actor->color |= 0x8000;
            }
            if (actor->color & 0x8000) {
                actor->blue--;
                if (actor->blue < 0) {
                    actor->blue = 0;
                }
            }
        }
    }
    ((void (*)(void *))Obj_anim_step)(actor);
    ground->hit = ((s32 (*)(void *))Obj_map_collide)(actor);
    y = ((s32 (*)(void *))Obj_ground_height_get)(actor);
    if (!(ground->flags & 0x40)) {
        if (y - actor->prevPos.y >= 0x10) {
            if (actor->routine != 5) {
                actor->routine = 5;
                actor->step = 0;
                actor->action = 6;
                ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 6, 0);
            }
        } else {
            if (actor->routine == 5 && actor->step != 2) {
                actor->step = 2;
                actor->action = 7;
                ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 7, 0);
                actor->unk74 = 0;
            }
            actor->pos.y = y;
            actor->fixed.y = y << 16;
        }
    }
}

M2C_UNK Sound_call2(M2C_UNK, void *);

/* Jump start: at animation mark 1, takes off upward with a sound. */
void Actor37_act_jump_start(void *actor) {
    if (M2C_FIELD(actor, s8 *, 0xA6) == 1) {
        M2C_FIELD(actor, s16 *, 0x46) = -0x200;
        M2C_FIELD(actor, s8 *, 0xA) = 1;
        M2C_FIELD(actor, s8 *, 0x74) = 1;
        Sound_call2(0x15F, actor + 0x14);
    }
}

/* In the air: moves and adds gravity. Once falling it stops ignoring the floor,
   and turns toward the player if it jumped because of two light hits. */
void Actor37_act_jump_air(u8 *actor) {
    Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), 0);
    *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
    if (*(s16 *)(actor + 0x46) >= 0) {
        if (actor[0x1DC] == 2) {
            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, (M2C_UNK *)&Player_pos, *(s16 *)(actor + 0x56), 0x10)) & 0xFFF;
        }
        actor[0xCA] &= 0xBF;
    }
}

/* Landing: when the animation ends, returns to walking. */
void Actor37_act_jump_land(void *actor) {
    if (M2C_FIELD(actor, s8 *, 0xA7) == -1) {
        M2C_FIELD(actor, s8 *, 0xAC) = 1;
        Obj_anim_set(actor, 1, 0);
        M2C_FIELD(actor, s16 *, 0x44) = 0x50;
        M2C_FIELD(actor, s8 *, 9) = 0;
        M2C_FIELD(actor, s8 *, 0xA) = 0;
        M2C_FIELD(actor, s8 *, 0xF) = 0;
        M2C_FIELD(actor, s8 *, 0x385) = 0x78;
        M2C_FIELD(actor, s8 *, 0x384) = 0;
        M2C_FIELD(actor, u8 *, 0xCA) = (u8) (M2C_FIELD(actor, u8 *, 0xCA) & 0xFC);
    }
}

RODATA_FILE(03);
typedef struct { s16 x, y, z, pad; } Vec16_8010CDEC;
typedef struct { s32 x, y, z, pad; } Vec32_8010CDEC;

typedef struct {
    s32 ground;
    union {
        s32 word;
        struct { u8 b0, b1, flags, b3; } b;
    } touch;
} Body_8010CDEC;

typedef struct {
    u8 pad0[0x3C];
    u8 x3C, x3D;
    u8 pad3E[0x4D - 0x3E];
    u8 x4D;
} State_8010CDEC;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[5];
    u8 routine, stage;
    u8 padB[4];
    u8 xF;
    u8 pad10[4];
    Vec16_8010CDEC pos;
    Vec32_8010CDEC fixed;
    u8 pad2C[0x44 - 0x2C];
    s16 speed, rise;
    u8 pad48[6];
    s16 fall;
    u8 pad50[6];
    s16 angle;
    u8 pad58[0x64 - 0x58];
    s8 red, green, blue;
    u8 pad67[0xA7 - 0x67];
    s8 animEnd;
    u8 padA8[4];
    u8 action;
    u8 padAD[0xC4 - 0xAD];
    Body_8010CDEC body;
    u8 padCC[0x15E - 0xCC];
    s16 colour;
    u8 pad160[0x348 - 0x160];
    State_8010CDEC state;
} Actor_8010CDEC;

/* Action 6: knocked back or flinching. Variant 2 fades its colour in while it runs. Stage 0
   slides it backwards and stage 1 forwards, both falling; on landing it plays the
   landing animation (stage 2), then gets up (stage 3), and when that ends it goes
   back to action 0, or to action 8 if it is variant 2 and bit 0x10 of byte 0xCA
   is set. Stage 4 is the flinch: it turns toward the player until the end.
   The stage reset is written in both arms because the original keeps it
   ahead of the stores that follow the join; one copy after the join is
   scheduled in among them. The angle sum is its own statement because the
   original loads the angle signed there and unsigned in the next case. */
void Actor37_act_hurt(Actor_8010CDEC *actor) {
    State_8010CDEC *state = &actor->state;
    Body_8010CDEC *body = &actor->body;
    s32 ground;
    s8 red;
    s32 angle;

    if (actor->kind == 2) {
        actor->colour = (actor->red & 0x1F) | ((actor->green & 0x1F) << 5) | ((actor->blue & 0x1F) << 10);
        actor->blue++;
        actor->colour |= 0x8000;
        if (actor->blue >= 0x10) {
            actor->colour &= 0x7FFF;
            actor->blue = 0x10;
            red = actor->red;
            if (red != 0x10) {
                actor->red = red + 4;
                actor->green += 4;
            }
        }
    }
    switch (actor->stage) {
    case 0:
        angle = actor->angle + 0x800;
        Vec_move_by_heading(&actor->pos, &actor->fixed, angle & 0xFFF, actor->speed, actor->rise, 0);
        actor->rise += actor->fall;
        break;
    case 1:
        Vec_move_by_heading(&actor->pos, &actor->fixed, actor->angle & 0xFFF, actor->speed, actor->rise, 0);
        actor->rise += actor->fall;
        break;
    case 2:
        if (actor->animEnd == -1) {
            actor->action = 0xC;
            Obj_anim_set(actor, 0xC, 0);
            actor->stage = 3;
        }
        break;
    case 3:
    case 4:
        if (actor->animEnd == -1) {
            if (actor->kind == 2 && (body->touch.b.flags & 0x10)) {
                actor->routine = 8;
                actor->stage = 0;
            } else {
                actor->action = 1;
                Obj_anim_set(actor, 1, 0);
                actor->routine = 0;
                actor->stage = 0;
            }
            actor->speed = 0x50;
            actor->xF = 0;
            state->x3D = 0x78;
            state->x3C = 0;
            body->touch.b.flags = 0;
            actor->state.x4D = 0x20;
        }
        if (actor->stage == 4) {
            actor->angle = (actor->angle + Vec_turn_step(&actor->pos, &Player_pos, actor->angle, 0x80)) & 0xFFF;
        }
        break;
    }
    Obj_anim_step((UpdateActor *)actor);
    body->ground = Obj_map_collide((UpdateActor *)actor);
    ground = Obj_ground_height_get((u8 *)actor);
    if ((body->touch.word & 0x300000) == 0x100000 && ground == actor->pos.y) {
        if (actor->stage == 0) {
            actor->action = 9;
            Obj_anim_set(actor, 9, 0);
        } else {
            actor->action = 0xB;
            Obj_anim_set(actor, 0xB, 0);
        }
        actor->stage = 2;
        body->touch.b.flags |= 0x20;
    }
}

#include "stage_vec_10d0c0.h"

/* Action 7: death. A blast effect and thrown pickup pieces at the body, then
   mode 2 (free). With no free effect slot the pickup pieces are left out too. */
void Actor37_act_die(u8 *actor) {
    u8 *effect = (u8 *)Effect_alloc();

    if (effect != NULL) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 0x40;
        *(Vec10D0C0 *)(effect + 0x38) = *(Vec10D0C0 *)(actor + 0x180);
        Obj_drops_spawn(actor, actor + 0x180);
    }
    actor[8] = 2;
    actor[0] &= 0xFD;
}

extern s32 (*D_80114D3C[])();

/* Action 8 (variant 2): runs the step routine; after a delay it fades the
   colour away. */
void Actor37_act_fade_run(u8 *work) {
    s8 delay;

    D_80114D3C[work[0xA]]();
    delay = M2C_FIELD(work, s8 *, 0x387);
    if (delay == 0) {
        M2C_FIELD(work, s16 *, 0x15E) = (M2C_FIELD(work, s8 *, 0x64) & 0x1F) | ((M2C_FIELD(work, s8 *, 0x65) & 0x1F) << 5) | ((M2C_FIELD(work, s8 *, 0x66) & 0x1F) << 10);
        M2C_FIELD(work, s8 *, 0x64) -= 4;
        M2C_FIELD(work, s8 *, 0x65) -= 4;
        if (M2C_FIELD(work, s8 *, 0x64) < 0) {
            M2C_FIELD(work, s8 *, 0x64) = 0;
            M2C_FIELD(work, s8 *, 0x65) = 0;
            M2C_FIELD(work, s16 *, 0x15E) |= 0x8000;
        }
        if (M2C_FIELD(work, s16 *, 0x15E) & 0x8000) {
            if (--M2C_FIELD(work, s8 *, 0x66) < 0) {
                M2C_FIELD(work, s8 *, 0x66) = 0;
            }
        }
    } else {
        M2C_FIELD(work, s8 *, 0x387) = delay - 1;
        M2C_FIELD(work, s16 *, 0x15E) = 0x4210;
    }
}

/* Action 8 start: a random bit picks a side for a quarter turn. */
void Actor37_act_fade_run_start(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *tint = actor + 0x64;

    if (*(u16 *)(actor + 0x1DA) & 1) {
        actor[0xAC] = 0xD;
        Obj_anim_set(actor, 0xD, 0);
        actor[0xE] = 0;
        *(u16 *)(actor + 0x380) = *(u16 *)(actor + 0x56);
    } else {
        actor[0xAC] = 0xE;
        Obj_anim_set(actor, 0xE, 0);
        actor[0xE] = 1;
        *(u16 *)(actor + 0x380) = *(u16 *)(actor + 0x56);
    }
    actor[0xA] = 1;
    state[0x3F] = 1;
    tint[0] = 0x10;
    tint[1] = 0x10;
    tint[2] = 0x10;
}

/* The quarter turn (the same routine as in action 0), holding the fade back. */
void Actor37_act_fade_run_quarter(void *actor) {
    Actor37_quarter_turn(actor);
    M2C_FIELD(actor, s8 *, 0x387) = 1;
    M2C_FIELD(actor, s8 *, 0x64) = 0x10;
    M2C_FIELD(actor, s8 *, 0x65) = 0x10;
    M2C_FIELD(actor, s8 *, 0x66) = 0x10;
}

/* Starts running off and sets the delay before the fade. */
void Actor37_act_fade_run_go(void *actor) {
    M2C_FIELD(actor, s8 *, 0xAC) = 2;
    Obj_anim_set(actor, 2, 0);
    M2C_FIELD(actor, s8 *, 0xA) = 3;
    M2C_FIELD(actor, s16 *, 0x44) = 0x1E0;
    M2C_FIELD(actor, s16 *, 0x382) = 0x10;
    M2C_FIELD(actor, s8 *, 0x387) = 0xF;
    M2C_FIELD(actor, s8 *, 0x64) = 0x10;
    M2C_FIELD(actor, s8 *, 0x65) = 0x10;
    M2C_FIELD(actor, s8 *, 0x66) = 0x10;
}

typedef struct {
    u8 pad00[0xA];
    u8 step;
    u8 pad0B[0x39];
    s16 speed;
    u8 pad46[0x10];
    s16 angle;
    u8 pad58[0x28];
    u32 distance;
    u8 pad84[0x28];
    u8 action;
    u8 padAD[0x17];
    s32 contact;
} Actor_8010D3A4;
typedef struct {
    u8 pad00[0x38];
    s16 goal;
} Work_8010D3A4;

/* Runs on. At a wall or far from the player it starts a turn to the opposite
   heading. */
void Actor37_act_fade_run_move(void *arg) {
    Actor_8010D3A4 *actor = arg;
    Work_8010D3A4 *work = (Work_8010D3A4 *)((u8 *)arg + 0x348);

    if ((actor->contact & 0xF00) || actor->distance > 0x200000) {
        work->goal = (actor->angle + 0x800) & 0xFFF;
        if (work->goal < actor->angle) {
            actor->action = 0xE;
        } else {
            actor->action = 0xD;
        }
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, actor->action, 0);
        actor->step = 4;
        work->goal = (actor->angle + 0x800) & 0xFFF;
    } else {
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, 0, 0);
    }
}

/* Turns toward the stored heading; on arrival returns to action 0, walking. */
void Actor37_act_fade_run_turn(u8 *actor) {
    s16 heading = *(s16 *) (actor + 0x56);
    s16 target = *(s16 *) (actor + 0x380);

    if (heading == target) {
        *(s16 *) (actor + 0x44) = 0x50;
        actor[9] = 0;
        actor[0xA] = 0;
        actor[0xF] = 0;
        actor[0x384] = 0;
        actor[0xAC] = 1;
        actor[0xCA] &= 0xFE;
        Obj_anim_set(actor, 1, 0);
    } else if (target < heading) {
        *(s16 *) (actor + 0x56) = heading - 0x80;
    } else {
        *(s16 *) (actor + 0x56) = heading + 0x80;
    }
    *(u16 *) (actor + 0x56) &= 0xFFF;
}

s32 Obj_map_collide(UpdateActor *);

/* The frame's movement outside actions 5 to 7: steps the animation and tests
   the map. A floor 0x10 or more lower starts action 5 from its first step, so it
   takes off upward before it falls; else it stays on the floor. */
void Actor37_ground_step(UpdateActor *actor) {
    s32 floorY;

    Obj_anim_step(actor);
    M2C_FIELD(actor, s32 *, 0xC4) = Obj_map_collide(actor);
    floorY = Obj_ground_height_get(&actor->flags);
    if ((floorY - actor->prevPos.y) >= 0x10) {
        actor->step = 5;
        actor->padA[0] = 0;
        actor->action = 6;
        Obj_anim_set(actor, 6, 0);
        return;
    }
    actor->pos.y = (s16) floorY;
    actor->fixed.y = floorY << 0x10;
}

extern void (*Actor48_mode_tbl[])(u8 *);
s32 Vec_heading(u8 *, u8 *);

/* One frame of actor 0x48, one of the two rear segments of the boss (byte 0xC is the id of
   the boss). Keeps the last position, draws a random number, sets the heading from the
   line between the boss and itself, runs the mode and clears its four hit words. */
void Actor48_main(u8 *actor) {
    UpdateActor *update = (UpdateActor *)actor;

    update->prevPos = update->pos;
    update->prevFixed = update->fixed;
    update->x15E = 0x4210;
    *(s16 *)(actor + 0x34E) = rand();
    *(s16 *)(actor + 0x56) =
        (Vec_heading((u8 *)((void *(*)(s8))Obj_work_get)(*(s8 *)(actor + 0xC)) + 0x14, actor + 0x14) + 0x800) & 0xFFF;
    Actor48_mode_tbl[actor[8]](actor);
    *(s32 *)(actor + 0x320) = 0;
    *(s32 *)(actor + 0x328) = 0;
    *(s32 *)(actor + 0x330) = 0;
    *(s32 *)(actor + 0x338) = 0;
}

void Obj_anim_set_pose(u8 *, s32, s32);
void Obj_model_build(u8 *, u8 *);

/* Init: model, then takes the matrix at 0x208 plus 0x20 times the variant of the object
   named by byte 0xD, the body it hangs from. Life and the number at 0x73 come from the
   parameter table (life is byte 8 times 64); bit 0x02 of byte 0xE is set, so hits take no
   life for now. */
void Actor48_init(u8 *actor) {
    BossActor *b = (BossActor *)actor;
    u8 *body;
    u8 *mount;
    u8 **entry;
    s16 base;

    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    actor[0] |= 2;
    Obj_model_set(actor, 0);
    *(s32 *)(actor + 0x158) = 0x10001000;
    *(s32 *)(actor + 0x15C) = 0x1000;
    actor[8] = 1;
    actor[0xAD] = 0;
    actor[0xAC] = 0;
    Obj_anim_set_pose(actor, 0, 0);
    body = ((void *(*)(s8))Obj_work_get)(*(s8 *)(actor + 0xD));
    mount = body + (actor[3] << 5);
    *(EffectVecL *)(actor + 0x160) = *(EffectVecL *)(mount + 0x208);
    *(EffectVecL *)(actor + 0x170) = *(EffectVecL *)(mount + 0x218);
    Obj_model_build(actor, body + ((actor[3] << 5) + 0x208));
    *(s16 *)(actor + 0x15E) = 0x4210;
    entry = (u8 **)(b->kind * 4 + (u32)Actor_param_tbl);
    b->x78 = 0;
    base = (*entry)[8] << 6;
    b->x6E = base;
    b->xB0 = base;
    b->xB2 = base;
    b->x73 = Actor_param_tbl[b->kind][0xA];
    b->xE |= 2;
}

typedef struct { s16 x, y, z, pad; } Vec16_8010AF10;
typedef struct { s32 x, y, z, pad; } Vec32_8010AF10;
typedef struct { s32 value, pad; } Hit_8010AF10;
typedef struct { s32 word[8]; } Matrix_8010AF10;
typedef struct {
    Vec32_8010AF10 fixed;
    Vec16_8010AF10 spot;
    Hit_8010AF10 hits[4];
    u8 pad38[0x42 - 0x38];
    u16 damage;
    u8 pad44[4];
    u8 timer;
} Work_8010AF10;
typedef struct {
    u8 flags, layer, kind, side, pad4[5], routine, padA[2];
    s8 owner, armA;
    s8 armB;
    s8 stagger;
    u8 pad10[4];
    Vec16_8010AF10 pos;
    u8 pad1C[0x56 - 0x1C];
    u16 heading;
    u8 pad58[0x6E - 0x58];
    s16 life;
    u8 pad70[3];
    s8 shade;
    u8 pad74[0xB2 - 0x74];
    s16 lifeBefore;
    u8 padB4[0x15E - 0xB4];
    s16 tint;
    Matrix_8010AF10 matrix;
    Vec16_8010AF10 joints[17];
    Matrix_8010AF10 hands[2];
    u8 pad248[0x308 - 0x248];
    Work_8010AF10 work;
} Actor_8010AF10;

#define actor ((Actor_8010AF10 *)arg0)
#define SOUND_8010AF10(n) ((s32 (*)(s32, void *))Sound_call2)(n, &actor->pos)
#define FIND_8010AF10(n) ((void *(*)(s8))Obj_work_get)(n)
#define HAND_8010AF10() (((Actor_8010AF10 *)((u8 *)body + (actor->side << 5)))->hands[0])
/* Animate the hand on the matrix of the body it hangs from. */
#define HANG_8010AF10() \
    ((void (*)(void *))Obj_anim_step_pose)(actor); \
    actor->matrix = HAND_8010AF10(); \
    ((void (*)(void *, void *))Obj_model_build)(actor, &body->hands[actor->side]);
/* Place the hit test at a joint, push it forwards and to the side, then test it. */
#define TEST_8010AF10(JOINT, RISE, FRONT, SIDE, RADIUS, SLOT, TAIL) \
    work->spot.x = actor->joints[JOINT].x; \
    work->spot.y = actor->joints[JOINT].y + RISE; \
    work->spot.z = actor->joints[JOINT].z; \
    work->fixed.x = work->spot.x << 16; \
    work->fixed.y = work->spot.y << 16; \
    work->fixed.z = work->spot.z << 16; \
    ((void (*)(void *, void *, s32, s32, s32, s32))Vec_move_by_heading)(&work->spot, &work->fixed, actor->heading & 0xFFF, FRONT, 0, SIDE); \
    ((void (*)(void *, s32, s32, s32, s32, s32 *, s32, s32, s32))Hit_sphere_add)( \
        &work->spot, RADIUS, 0, 0x8000, actor->layer, &work->hits[SLOT].value, actor->shade | 0x4080000, 0, TAIL);

/* Mode 1. First the hit words of the last frame: a hit takes life from the segment and
   from the boss. Below 0 the segment goes to action 2 (death) and the boss and the carrier
   forget its id; enough damage in a short time sets bit 0x40 of the boss's byte 0xC. With
   bit 0x02 of byte 0xE set hits take no life. Bit 0x40 of byte 0xE picks action 1, else
   action 0. After the action it takes its matrix from the carrier (the animation is
   stepped twice while the boss's byte 0xC has bit 0x80) and adds four hit spheres: one at
   joint 0 and three at joint 7, of which only the middle one of joint 7 takes damage. */
void Actor48_play(u8 *arg0) {
    extern void (*Actor48_act_tbl[])();
    Work_8010AF10 *work = &actor->work;
    Actor_8010AF10 *owner;
    Actor_8010AF10 *body;
    s16 hit;

    owner = FIND_8010AF10(actor->owner);
    body = FIND_8010AF10(actor->armA);
    if (actor->routine != 2) {
        if (work->damage != 0) {
            work->damage--;
        }
        if (!(*(u8 *)&actor->armB & 2)) {
            hit = work->hits[1].value;
            if (hit != 0) {
                actor->lifeBefore = actor->life;
                actor->life -= hit;
                owner->lifeBefore = owner->life;
                owner->life -= hit;
                if (actor->side == 0) {
                    owner->stagger = 1;
                } else {
                    owner->stagger = 2;
                }
                if (actor->life < 0) {
                    owner = FIND_8010AF10(actor->owner);
                    actor->routine = 2;
                    work->timer = 0x3C;
                    actor->matrix = HAND_8010AF10();
                    if (actor->side == 0) {
                        owner->armA = -1;
                        body->armA = -1;
                    } else {
                        owner->armB = -1;
                        body->armB = -1;
                    }
                } else {
                    work->damage += hit;
                    if (work->damage >= Actor_param_tbl[actor->kind][9]) {
                        work->damage = 0;
                        *(u8 *)&owner->owner |= 0x40;
                        SOUND_8010AF10(0xA2);
                    } else {
                        SOUND_8010AF10(0xA0);
                    }
                }
                actor->tint = 0x7FFF;
            } else {
                if (work->hits[0].value & 0xFFFFFF) {
                    SOUND_8010AF10(0xA3);
                }
                if (work->hits[2].value & 0xFFFFFF) {
                    SOUND_8010AF10(0xA3);
                }
                if (work->hits[3].value & 0xFFFFFF) {
                    SOUND_8010AF10(0xA3);
                }
            }
        } else if (owner->stagger != 0) {
            actor->tint = 0x7FFF;
            owner->stagger--;
        } else {
            if (work->hits[1].value & 0xFFFFFF) {
                SOUND_8010AF10(0xA3);
            }
            if (work->hits[0].value & 0xFFFFFF) {
                SOUND_8010AF10(0xA3);
            }
            if (work->hits[2].value & 0xFFFFFF) {
                SOUND_8010AF10(0xA3);
            }
            if (work->hits[3].value & 0xFFFFFF) {
                SOUND_8010AF10(0xA3);
            }
        }
        if (actor->routine != 2) {
            if (!(*(u8 *)&actor->armB & 0x40)) {
                actor->routine = 0;
            } else {
                actor->routine = 1;
            }
        }
    }
    Actor48_act_tbl[actor->routine](actor);
    if (actor->routine != 2) {
        HANG_8010AF10()
        if (owner->owner & 0x80) {
            HANG_8010AF10()
        }
        TEST_8010AF10(0, 0x28, -0x320, 0, 0xC8, 0, 0x80)
        TEST_8010AF10(7, 0x78, -0xF00, 0x820, 0x46, 2, 0x80)
        TEST_8010AF10(7, 0x78, -0xF00, -0x820, 0x46, 3, 0x80)
        TEST_8010AF10(7, 0x78, -0xF00, 0, 0x46, 1, 0)
    } else {
        ((void (*)(void *))Obj_anim_step_pose)(actor);
        ((void (*)(void *, void *))Obj_model_build)(actor, &actor->matrix);
    }
}
#undef TEST_8010AF10
#undef HANG_8010AF10
#undef HAND_8010AF10
#undef FIND_8010AF10
#undef SOUND_8010AF10
#undef actor

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor48_free alone has 144
 * copies in 33 level files -- so the C here is written to be copy-pasted.
 *
 * Notes that cost iterations, keep them:
 *  - PosXYZ being 2-aligned is load-bearing: it is what makes `w->pos =
 *    w->homePos` compile to the lwl/lwr + swl/swr pair instead of lw/sw.
 *  - lh vs lhu here is NOT a signedness signal on the field. Every 16-bit field
 *    below is s16; cc1-27 emits lhu when the value is only consumed by
 *    truncating arithmetic and lh when the full value matters. `angle` appears
 *    as both.
 *  - A 16-bit field tested after arithmetic emits `sll 16` when s16 and
 *    `andi 0xffff` when u16 (func_801083DC).
 *
 * Mirror of this file lives at src/ST03B/... (identical code chunk). Keep in sync.
 */

/* A second object genus in this cluster: actor/NPC handlers that talk to the
 * player. Kept as its own typedef because its 0x14 block is three u16 world
 * coords (not WORK's PosXYZ) and its 0x56 angle is u16 (not s16) -- and
 * signedness here is load-bearing, so merging the two would break both. */

/* Aggregate spelling is load-bearing: as a scalar, GCC 2.7 proves it cannot
 * alias a struct store and hoists the load above it. See LESSONS. */

/* Mode 2: gives the actor's slot back. */
void Actor48_free(void) {
    Actor_free();
}

/* Sets the animation number and restarts the pose only when the number is new. */
static inline void setPartAnim(u8 *actor, u8 anim) {
    actor[0xAC] = anim;
    if (actor[0xAD] != anim) {
        actor[0xAD] = anim;
        Obj_anim_set_pose(actor, actor[0xAC], 0);
    }
}

/* Action 0: picks the animation from the owner's byte 0xC and the order bits in byte 0xE.
   Owner bit 0x01 clear gives animation 1; else bit 0x04 gives 0, bit 0x08 gives 3, 0x10
   gives 4 and 0x20 gives 5. The animation is restarted only when it changes. */
void Actor48_act0(u8 *actor) {
    u8 *owner = ((void *(*)(s8))Obj_work_get)(*(s8 *)(actor + 0xC));

    if (!(owner[0xC] & 1)) {
        setPartAnim(actor, 1);
    } else if (actor[0xE] & 4) {
        setPartAnim(actor, 0);
    } else if (actor[0xE] & 8) {
        setPartAnim(actor, 3);
    } else if (actor[0xE] & 0x10) {
        setPartAnim(actor, 4);
    } else if (actor[0xE] & 0x20) {
        setPartAnim(actor, 5);
    }
}

/* Action 1: closes up again after much damage. The boss orders it with bit 0x40 of byte
   0xE when its rush starts. Runs the step routine. */
void Actor48_act_close(u8 *work) {
    D_80114D68[work[0xa]](work);
}

/* Action 1, first step: starts animation 5, the closing one that order bit 0x20 also
   gives, and goes on. With bit 0x04 of byte 0xE set it goes back to action 0 instead. */
void Actor48_act_close_start(u8 *actor) {
    if (!(actor[0xE] & 4)) {
        actor[0xAC] = 5;
        actor[0xAD] = 5;
        Obj_anim_set_pose(actor, actor[0xAC], 0);
        actor[0xA]++;
    } else {
        actor[9] = 0;
    }
}

/* Action 1, second step: when the animation ends, back to action 0. */
void Actor48_act_close_end(void *actor) {
    if (M2C_FIELD(actor, s8 *, 0xA7) == -1) {
        M2C_FIELD(actor, s8 *, 0xA) = 0;
        M2C_FIELD(actor, s8 *, 9) = 0;
    }
}

#include "stage_st1d_debris.h"

extern DebrisSpawn Actor48_blast_tbl[];
void *Effect_alloc(void);

/* Action 2: death of the segment. While the countdown at 0x350 runs, every fourth frame
   puts a blast at one of the table's joints and offsets; when it has run out, goes to mode
   2 (free). The byte is counted down after the test. */
void Actor48_act_die(u8 *actor) {
    u8 *work = actor + 0x308;
    u8 *blast;
    u8 joint;
    s32 index;
    u8 row;

    if (*(s8 *)(actor + 0x350) != 0) {
        if (!(*(s8 *)(actor + 0x350) & 3)) {
            row = actor[0x34E] & 7;
            joint = Actor48_blast_tbl[row].joint;
            *(EffectVecS *)(actor + 0x340) = Actor48_blast_tbl[actor[0x34E] & 7].offset;
            blast = Effect_alloc();
            if (blast != 0) {
                blast[0] = 5;
                blast[2] = 0x80;
                blast[3] = 0x40;
                blast[0xD] = actor[0x34E] & 3;
                *(s16 *)(blast + 0x38) = ((EffectVecS *)((joint << 3) + actor + 0x180))[0].x + *(u16 *)(actor + 0x340);
                *(s16 *)(blast + 0x3A) = ((EffectVecS *)((joint << 3) + actor + 0x180))[0].y + *(u16 *)(actor + 0x342);
                *(s16 *)(blast + 0x3C) = ((EffectVecS *)((joint << 3) + actor + 0x180))[0].z + *(u16 *)(actor + 0x344);
            }
        }
    } else {
        actor[8] = 2;
    }
    work[0x48]--;
}

extern void (*Actor57_mode_tbl[])(UpdateActor *);
/* Saves the pose, draws a new random number for this frame, runs the mode and
   clears the hit word. */
void Actor57_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->x15E = 0x4210;
    *(s16 *) ((u8 *) actor + 0x3B2) = rand();
    Actor57_mode_tbl[actor->routine](actor);
    *(s32 *) ((u8 *) actor + 0x350) = 0;
}

extern u8 Actor57_body_box[];
/* Mode 0: loads the model of the low variant bits; with no high variant bits
   the actor wanders, else it stands until it sees the player. Sets life (32
   times parameter byte 8), contact attack, sight probe, body box and the
   heading it turns back to, then goes to mode 1. */
void Actor57_init(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *timer = actor + 0x1D8;
    u8 weight;
    s16 range;

    *(s16 *) (actor + 0x54) = 0;
    *(s16 *) (actor + 0x58) = 0;
    actor[0] |= 2;
    actor[0xF] = actor[3] & 0xF;
    Obj_model_set((s32) actor, (s32) (actor + 0xF));
    *(s32 *) (actor + 0x158) = 0x02000200;
    *(s32 *) (actor + 0x15C) = 0x200;
    *(s32 *) (actor + 0x350) = 0;
    *(s32 *) (actor + 0x354) = 0;
    if (!(actor[3] & 0xF0)) {
        actor[0x3B4] = 0x28;
    } else {
        actor[0x3B4] = 8;
    }
    *(s16 *) (state + 0x66) = 0;
    *(s16 *) timer = 0;
    actor[0x73] = Actor_param_tbl[actor[2]][0xA];
    Sight_probe_init(state + 0x18, 7, -0x60);
    weight = Actor_param_tbl[actor[2]][8];
    actor[0xAC] = 0;
    actor[8] = 1;
    *(s16 *) (actor + 0x15E) = 0x4210;
    *(u8 **) (actor + 0x78) = Actor57_body_box;
    actor[9] = 0;
    actor[0x74] = 0;
    *(s16 *) (actor + 0x44) = 0x140;
    actor[0xAD] = 0;
    range = weight << 5;
    *(s16 *) (actor + 0x6E) = range;
    *(s16 *) (actor + 0xB0) = range;
    *(s16 *) (actor + 0xB2) = range;
    Obj_anim_set(actor, actor[0xAC], 0);
    *(s32 *) (state + 0x60) = Obj_map_collide(actor);
    *(u16 *) (state + 0x64) = (*(u16 *) (actor + 0x56) + 0x800) & 0xFFF;
}

typedef struct { s16 x, y, z, pad; } Vec16_801101F4;
typedef struct { s32 x, y, z, pad; } Vec32_801101F4;

typedef struct {
    Vec16_801101F4 spot;
    s32 damage;
    u8 padC[0xC];
    u8 reach[0x48];
    s32 hit;
    s16 turn;
    u16 stun;
    u8 pad68[4];
    u8 state;
} Work_801101F4;

typedef struct {
    s16 count;
    u8 pad2[3];
    u8 step;
} Anim_801101F4;

typedef struct {
    u8 flags;
    u8 layer;
    u8 kind;
    u8 pad3[6];
    u8 routine;
    u8 stage;
    u8 padB;
    u8 side;
    u8 padD[7];
    Vec16_801101F4 pos;
    Vec32_801101F4 fixed;
    u8 pad2C[0x54 - 0x2C];
    Vec16_801101F4 rot;
    Vec16_801101F4 prevRot;
    u8 pad64[0x6E - 0x64];
    s16 life;
    u8 pad70[3];
    s8 color;
    u8 pad74[0xA6 - 0x74];
    u8 frameFlags;
    u8 padA7[5];
    u8 action;
    u8 prevAction;
    u8 padAE[4];
    s16 prevLife;
    u8 padB4[0x15E - 0xB4];
    s16 tint;
    u8 pad160[0x180 - 0x160];
    Vec16_801101F4 center;
    u8 pad188[0x1D8 - 0x188];
    Anim_801101F4 anim;
    u8 pad1DE[0x348 - 0x1DE];
    Work_801101F4 work;
} Actor_801101F4;

#define actor ((Actor_801101F4 *)arg)
/* Play mode: looks for the player, takes damage (death; a heavy hit once the
   damage built up reaches 16 times parameter byte 9; else a turn to the
   player unless attacking or in the heavy hit), runs the action, moves over
   the ground and, unless attacking, turns back at walls. The wall test can
   replace the heavy hit's action in the frame it starts; flag 4 then stays
   set and the actor cannot be staggered again. While flag 8 is set adds its
   hit sphere, which attacks and collects hits. */
void Actor57_play(void *arg) {
    extern void (*Actor57_act_tbl[])();
    Work_801101F4 *work = &actor->work;
    Anim_801101F4 *anim = &actor->anim;
    s32 damage;

    if (((s32 (*)(void *, void *))Sight_probe_check)(work->reach, actor) == 0) {
        work->state &= 0xEF;
    } else {
        work->state |= 0x10;
    }
    if (work->stun != 0) {
        work->stun--;
    }
    damage = work->damage & 0xFFFFFF;
    if (damage != 0) {
        actor->prevLife = actor->life;
        actor->life -= damage;
        if (actor->life <= 0) {
            work->state &= 0xF7;
            actor->routine = 5;
            actor->prevAction = actor->action = 9;
            ((void (*)(void *, s32, s32))Obj_anim_set)(actor, actor->action, 0);
            anim->count = 0;
            anim->step = 0;
        } else {
            work->stun += damage;
            if (!(work->state & 4) && work->stun >= ((u8 **)Actor_param_tbl)[actor->kind][9] * 16) {
                work->state |= 4;
                work->stun = 0;
                actor->routine = 4;
                actor->stage = 0;
                actor->prevAction = actor->action = 9;
                ((void (*)(void *, s32, s32))Obj_anim_set)(actor, actor->action, 0);
                ((void (*)(s32, void *))Sound_call2)(0xA2, &actor->pos);
                actor->tint = 0x7FFF;
            } else {
                ((void (*)(s32, void *))Sound_call2)(0xA0, &actor->pos);
                if (actor->routine != 2 && actor->routine != 4) {
                    actor->routine = 3;
                    if (actor->action == 0) {
                        actor->prevAction = actor->action = 1;
                        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, actor->action, 0);
                    }
                }
                actor->tint = 0x7FFF;
            }
        }
    }
    if ((work->state & 8) && actor->routine != 2 && ((work->hit & 0xF00) || actor->routine == 1)) {
        actor->routine = 1;
    }
    Actor57_act_tbl[actor->routine](actor);
    ((void (*)(void *))Obj_anim_step)(actor);
    if (actor->frameFlags & 0x40) {
        ((void (*)(s32, void *))Sound_call2)(0x1BD, &actor->pos);
    }
    work->hit = ((s32 (*)(void *))Obj_map_collide)(actor);
    actor->pos.y = ((s32 (*)(void *))Obj_ground_height_get)(actor);
    actor->fixed.y = actor->pos.y << 16;
    if ((work->state & 8) && actor->routine != 1 && (work->hit & 0xF00)) {
        work->turn = (actor->rot.y + 0x800) & 0xFFF;
        if (actor->rot.y - actor->prevRot.y > 0) {
            actor->side = 0;
        } else {
            actor->side = 1;
        }
    }
    if (actor->flags & 2) {
        ((void (*)(void *, s32, s32, s32))Shadow_queue_obj)(actor, 0xA0, 0x200, 0);
    }
    if (work->state & 8) {
        work->spot.x = actor->center.x;
        work->spot.y = actor->center.y - 0x2E;
        work->spot.z = actor->center.z;
        ((void (*)(void *, s32, s32, s32, s32, s32 *, s32, s32, s32))Hit_sphere_add)(
            &work->spot, 0xE0, 0, 0x8000, actor->layer, &work->damage, actor->color | 0x4080000, 0, 0);
    }
}
#undef actor

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor57_free alone has 144
 * copies in 33 level files -- so the C here is written to be copy-pasted.
 *
 * Notes that cost iterations, keep them:
 *  - PosXYZ being 2-aligned is load-bearing: it is what makes `w->pos =
 *    w->homePos` compile to the lwl/lwr + swl/swr pair instead of lw/sw.
 *  - lh vs lhu here is NOT a signedness signal on the field. Every 16-bit field
 *    below is s16; cc1-27 emits lhu when the value is only consumed by
 *    truncating arithmetic and lh when the full value matters. `angle` appears
 *    as both.
 *  - A 16-bit field tested after arithmetic emits `sll 16` when s16 and
 *    `andi 0xffff` when u16 (func_801083DC).
 *
 * Mirror of this file lives at src/ST03B/... (identical code chunk). Keep in sync.
 */

/* A second object genus in this cluster: actor/NPC handlers that talk to the
 * player. Kept as its own typedef because its 0x14 block is three u16 world
 * coords (not WORK's PosXYZ) and its 0x56 angle is u16 (not s16) -- and
 * signedness here is load-bearing, so merging the two would break both. */

/* Aggregate spelling is load-bearing: as a scalar, GCC 2.7 proves it cannot
 * alias a struct store and hoists the load above it. See LESSONS. */

/* Mode 2: gives the actor's slot back. */
void Actor57_free(void) {
    Actor_free();
}

/* Wander (if flag 0x20 is set): every 0x78 frames picks by chance to walk
   turning one way, the other, straight ahead, or to stand. On sight of the
   player goes to the attack (action 2). */
void Actor57_act_wander(u8 *actor) {
    u8 *state = actor + 0x348;
    s16 *timer = (s16 *) (actor + 0x1D8);
    u32 roll;
    u8 flags;

    if (actor[0x3B4] & 0x20) {
        if (*timer == 0) {
            roll = *(u16 *) (actor + 0x3B2) & 0xF;
            if (roll < 4) {
                actor[0xA] = 1;
            } else if (roll < 7) {
                actor[0xA] = 2;
            } else if (roll < 0xA) {
                actor[0xA] = 3;
            } else {
                actor[0xA] = 0;
                actor[0xAC] = 0;
                Obj_anim_set(actor, 0, 0);
            }
            *timer = 0x78;
        } else {
            (*timer)--;
        }
        if (actor[0xA] != 0) {
            if (actor[0xAC] != 1) {
                actor[0xAC] = 1;
                Obj_anim_set(actor, 1, 0);
                actor[0xAD] = actor[0xAC];
            }
            if (actor[0xA] == 1) {
                *(u16 *) (actor + 0x56) = (*(u16 *) (actor + 0x56) + 0x20) & 0xFFF;
            } else if (actor[0xA] == 2) {
                *(u16 *) (actor + 0x56) = (*(u16 *) (actor + 0x56) - 0x20) & 0xFFF;
            }
            Obj_move_by_heading(actor, *(s16 *) (actor + 0x44), 0, 0);
        }
    }
    flags = state[0x6C];
    if (flags & 0x10) {
        state[0x6C] = flags | 0x20;
        actor[9] = 2;
        actor[0xB] = 0;
        *timer = 0;
    }
}

/* Turns 0x20 a frame to the heading stored for the turn back from a wall,
   then returns to action 0. */
void Actor57_act_turn_back(u8 *actor) {
    s32 unused;

    if (*(s16 *) (actor + 0x56) == *(s16 *) (actor + 0x3AC)) {
        actor[9] = 0;
        *(s16 *) (actor + 0x1D8) = 0;
    } else {
        *(s16 *) (actor + 0x56) = (*(s8 *) (actor + 0xC) ? *(s16 *) (actor + 0x56) - 0x20 : *(s16 *) (actor + 0x56) + 0x20) & 0xFFF;
    }
}

void Actor57_shot_spawn(u8 *, s32);

typedef struct { s16 x, y, z, pad; } Vec16_80110778;

typedef struct {
    s16 rest;
    s16 shots;
    s8 delay;
    u8 pad5;
    u8 count;
} Work_80110778;

typedef struct {
    u8 pad0[3];
    u8 level;
    u8 pad4[5];
    u8 routine;
    u8 stage;
    u8 attack;
    u8 padC[2];
    s8 phase;
    u8 padF[5];
    Vec16_80110778 pos;
    u8 pad1C[0x44 - 0x1C];
    s16 speed;
    u8 pad46[0x56 - 0x46];
    s16 angle;
    u8 pad58[0xA6 - 0x58];
    s8 cue;
    s8 frame;
    u8 padA8[4];
    u8 action;
    u8 shown;
    u8 padAE[0x1D8 - 0xAE];
    Work_80110778 work;
    u8 pad1E0[0x3B4 - 0x1E0];
    u8 status;
} Actor_80110778;

/* Attack. Faces and walks at the player during the rest; when it is over the
   variant's pick routine chooses one of three attacks: 1 fires between two
   marks of its animation; 2 fires for 24 frames, one shot every 4; 3 throws
   volleys of four lobbed shots, four volleys and one more for each variant
   number. Each ends with 0x2D frames of rest. Returns to action 0 when the
   player is no longer seen and no attack is running. */
void Actor57_act_attack(void *arg) {
    extern void (*Actor57_attack_pick_tbl[])(void *);
    Actor_80110778 *actor = arg;
    Work_80110778 *work = &actor->work;

    if ((actor->status & 0x10) || actor->attack != 0) {
        if (actor->attack < 2) {
            actor->angle = (actor->angle + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, &Player_pos, actor->angle & 0xFFF, 0x20)) & 0xFFF;
        }
        if (actor->attack == 0) {
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, 0, 0);
        }
        if (work->rest == 0) {
            Actor57_attack_pick_tbl[actor->level & 0xF](actor);
            if (actor->attack == 1) {
                if (actor->cue & 1) {
                    actor->phase = 1;
                }
                if (actor->phase == 1) {
                    if (actor->cue != 4) {
                        if (work->delay == 0) {
                            ((void (*)(void *, s32))Actor57_shot_spawn)(actor, 0);
                            work->delay = 4 - (actor->level & 0xF);
                        } else {
                            work->delay--;
                        }
                    } else {
                        actor->phase = 2;
                    }
                } else if (actor->frame == -1) {
                    actor->shown = actor->action = 1;
                    ((void (*)(void *, s32, s32))Obj_anim_set)(actor, actor->action, 0);
                    work->rest = 0x2D;
                    actor->attack = 0;
                }
            }
            if (actor->attack == 2) {
                if (actor->phase == 0) {
                    if (actor->frame == -1) {
                        actor->shown = actor->action = 4;
                        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, actor->action, 0);
                        actor->phase = 1;
                        work->shots = 0x18;
                    }
                } else if (actor->phase == 1) {
                    if (work->shots != 0) {
                        if (work->delay == 0) {
                            ((void (*)(void *, s32))Actor57_shot_spawn)(actor, 1);
                            work->delay = 3;
                        } else {
                            work->delay--;
                        }
                        work->shots--;
                    } else {
                        actor->shown = actor->action = 5;
                        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, actor->action, 0);
                        actor->phase = 2;
                    }
                } else if (actor->frame == -1) {
                    actor->shown = actor->action = 1;
                    ((void (*)(void *, s32, s32))Obj_anim_set)(actor, actor->action, 0);
                    work->rest = 0x2D;
                    actor->attack = 0;
                }
            }
            if (actor->attack == 3) {
                if (actor->cue & 8) {
                    ((void (*)(s32, void *))Sound_call2)(0x1BF, &actor->pos);
                } else if (actor->cue & 0x10) {
                    ((void (*)(s32, void *))Sound_call2)(0x1C0, &actor->pos);
                } else if (actor->cue & 0x20) {
                    ((void (*)(s32, void *))Sound_call2)(0x1C1, &actor->pos);
                }
                if (actor->phase == 0) {
                    if (actor->frame == -1) {
                        actor->shown = actor->action = 7;
                        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, actor->action, 0);
                        actor->phase = 1;
                        work->shots = ((actor->level & 0xF) + 4) * 4 + 1;
                        work->count = 0;
                    }
                } else if (actor->phase == 1) {
                    if (work->shots != 0) {
                        if (work->shots != 1) {
                            if (work->delay == 0) {
                                ((void (*)(s32, void *))Sound_call2)(0x1C2, &actor->pos);
                                ((void (*)(void *, s32))Actor57_shot_spawn)(actor, 2);
                                work->shots--;
                                work->count++;
                                ((void (*)(void *, s32))Actor57_shot_spawn)(actor, 2);
                                work->shots--;
                                work->count++;
                                ((void (*)(void *, s32))Actor57_shot_spawn)(actor, 2);
                                work->shots--;
                                work->count++;
                                ((void (*)(void *, s32))Actor57_shot_spawn)(actor, 2);
                                work->delay = 0x1E;
                                work->count++;
                                work->shots--;
                                if (work->count >= 0x10) {
                                    work->count = 0;
                                }
                            } else {
                                work->delay--;
                            }
                        } else {
                            if (work->delay == 0) {
                                work->shots--;
                            } else {
                                work->delay--;
                            }
                        }
                    } else {
                        actor->shown = actor->action = 8;
                        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, actor->action, 0);
                        actor->phase = 2;
                    }
                } else if (actor->frame == -1) {
                    actor->shown = actor->action = 1;
                    ((void (*)(void *, s32, s32))Obj_anim_set)(actor, actor->action, 0);
                    work->rest = 0x2D;
                    actor->attack = 0;
                }
            }
        } else {
            work->rest--;
        }
    } else {
        actor->routine = 0;
        actor->stage = 0;
        work->rest = 0;
    }
}

/* Attack pick of variant 0, when none is running: attack 1, 2 or 3 with odds
   1, 4 and 3 in 8. */
void Actor57_v0_attack_pick(u8 *actor) {
    u32 roll;

    if (actor[0xB] == 0) {
        actor[0x1DC] = 0;
        actor[0xE] = 0;
        roll = *(u16 *) (actor + 0x3B2) & 7;
        if (roll == 0) {
            actor[0xAC] = 2;
            actor[0xB] = 1;
            actor[0xAD] = 2;
            Obj_anim_set(actor, actor[0xAC], 0);
        } else if (roll < 5) {
            actor[0xAC] = 3;
            actor[0xB] = 2;
            actor[0xAD] = 3;
            Obj_anim_set(actor, actor[0xAC], 0);
        } else {
            actor[0xAC] = 6;
            actor[0xB] = 3;
            actor[0xAD] = 6;
            Obj_anim_set(actor, actor[0xAC], 0);
        }
    }
}

/* Attack pick of variant 1: attack 1 for 5 rolls in 16, else attack 2. The
   second test ((roll & 7) < 0xA) is always true, so attack 3 is never picked;
   probably a fault of the original. */
void Actor57_v1_attack_pick(u8 *actor) {
    u32 roll;

    if (actor[0xB] == 0) {
        actor[0x1DC] = 0;
        actor[0xE] = 0;
        roll = *(u16 *) (actor + 0x3B2);
        if ((roll & 0xF) < 5) {
            actor[0xAC] = 2;
            actor[0xB] = 1;
            actor[0xAD] = 2;
            Obj_anim_set(actor, actor[0xAC], 0);
        } else if ((roll & 7) < 0xA) {
            actor[0xAC] = 3;
            actor[0xB] = 2;
            actor[0xAD] = 3;
            Obj_anim_set(actor, actor[0xAC], 0);
        } else {
            actor[0xAC] = 6;
            actor[0xB] = 3;
            actor[0xAD] = 6;
            Obj_anim_set(actor, actor[0xAC], 0);
        }
    }
}

/* Attack pick of variant 2: attack 1, 2 or 3 with odds 4, 2 and 2 in 8. */
void Actor57_v2_attack_pick(u8 *actor) {
    u32 roll;

    if (actor[0xB] == 0) {
        actor[0x1DC] = 0;
        actor[0xE] = 0;
        roll = *(u16 *) (actor + 0x3B2) & 7;
        if (roll < 4) {
            actor[0xAC] = 2;
            actor[0xB] = 1;
            actor[0xAD] = 2;
            Obj_anim_set(actor, actor[0xAC], 0);
        } else if (roll < 6) {
            actor[0xAC] = 3;
            actor[0xB] = 2;
            actor[0xAD] = 3;
            Obj_anim_set(actor, actor[0xAC], 0);
        } else {
            actor[0xAC] = 6;
            actor[0xB] = 3;
            actor[0xAD] = 6;
            Obj_anim_set(actor, actor[0xAC], 0);
        }
    }
}

extern M2C_UNK Player_pos;

/* Turns toward the player. Once it sees the player goes to the attack; if it
   already faces the player without seeing them, back to action 0. */
void Actor57_act_turn_to_player(void *actor) {
    s16 turn;

    turn = Vec_turn_step(actor + 0x14, &Player_pos, M2C_FIELD(actor, u16 *, 0x56) & 0xFFF, 0x20);
    M2C_FIELD(actor, u16 *, 0x56) = (u16) ((M2C_FIELD(actor, u16 *, 0x56) + turn) & 0xFFF);
    if (M2C_FIELD(actor, u8 *, 0x3B4) & 0x10) {
        M2C_FIELD(actor, s8 *, 9) = 2;
        M2C_FIELD(actor, s8 *, 0xB) = 0;
        M2C_FIELD(actor, s16 *, 0x1D8) = 0;
        M2C_FIELD(actor, u8 *, 0x3B4) = (u8) (M2C_FIELD(actor, u8 *, 0x3B4) | 0x20);
        return;
    }
    if ((turn << 0x10) == 0) {
        M2C_FIELD(actor, s8 *, 9) = 0;
        M2C_FIELD(actor, s8 *, 0xA) = 0;
        M2C_FIELD(actor, s16 *, 0x1D8) = 0;
    }
}

/* Heavy hit: waits for the animation to end, clears flag 4 so that the actor
   can be staggered again, and goes to the attack. */
void Actor57_act_hurt(void *actor) {
    if ((M2C_FIELD(actor, s8 *, 0xA7) == -1) || (M2C_FIELD(actor, u8 *, 0xA) == 1)) {
        M2C_FIELD(actor, u8 *, 0xA) = 1U;
        M2C_FIELD(actor, u8 *, 0x3B4) = (u8) (M2C_FIELD(actor, u8 *, 0x3B4) & 0xFB);
        if (M2C_FIELD(actor, u8 *, 0xAD) != 1) {
            M2C_FIELD(actor, u8 *, 0xAC) = 1U;
            M2C_FIELD(actor, u8 *, 0xAD) = 1U;
            Obj_anim_set(actor, (s32) M2C_FIELD(actor, u8 *, 0xAC), 0);
        }
        M2C_FIELD(actor, s8 *, 9) = 2;
        M2C_FIELD(actor, s8 *, 0xB) = 0;
        M2C_FIELD(actor, s16 *, 0x1D8) = 0;
        M2C_FIELD(actor, u8 *, 0x3B4) = (u8) (M2C_FIELD(actor, u8 *, 0x3B4) | 0x20);
    }
}

extern u8 Actor57_die_blast_tbl[][2];
extern void Obj_drops_spawn(u8 *, u8 *);
/* Death: every 5 frames a blast at a body part taken from a table; after
   eight, a last one at part position 0, the pickups are thrown out and the
   actor goes to mode 2. */
void Actor57_act_die(u8 *actor) {
    s16 *timer = (s16 *) (actor + 0x1D8);
    u8 *effect;
    u8 part;
    u8 *spot;

    if (*timer == 0) {
        if (actor[0x1DD] == 8) {
            effect = Effect_alloc();
            if (effect != NULL) {
                effect[0] = 5;
                effect[2] = 0x80;
                effect[3] = 0x40;
                effect[0xD] = 3;
                *(u16 *) (effect + 0x38) = *(u16 *) (actor + 0x180);
                *(u16 *) (effect + 0x3A) = *(u16 *) (actor + 0x182);
                *(u16 *) (effect + 0x3C) = *(u16 *) (actor + 0x184);
            }
            Obj_drops_spawn(actor, actor + 0x180);
            actor[8] = 2;
        } else {
            part = Actor57_die_blast_tbl[actor[0x1DD]][0];
            effect = Effect_alloc();
            if (effect != NULL) {
                effect[0] = 5;
                effect[2] = 0x80;
                effect[3] = 0x40;
                effect[0xD] = Actor57_die_blast_tbl[actor[0x1DD]][1];
                spot = (u8 *) ((s32) actor + (part << 3));
                *(u16 *) (effect + 0x38) = *(u16 *) (spot + 0x180);
                *(u16 *) (effect + 0x3A) = *(u16 *) (spot + 0x182);
                *(u16 *) (effect + 0x3C) = *(u16 *) (spot + 0x184);
            }
        }
        *timer = 4;
        ((u8 *) timer)[5]++;
    } else {
        (*timer)--;
    }
}

extern s32 SquareRoot0(s32);
extern void Obj_throw_at_gravity(s8 *, u8 *, s32, s32, s32);
extern void Obj_aim_velocity(s8 *, u8 *, s32);
extern u16 Actor57_lob_heading_tbl[];
extern u8 Player_work[];
/* Fires one shot. Modes 0 and 1 shoot straight from part position 0 toward a
   point at the player's distance (mode 0 with a random spread set by the
   variant); mode 2 lobs from part position 1 in the next direction of a
   table. The target point is handed over in the player's aim point, which
   other code fills again before each use. */
void Actor57_shot_spawn(u8 *actor, s32 mode) {
    s8 *shot;
    u8 *state;
    u8 *work;
    u8 *player;
    s32 radius;
    s32 dirZ;
    s32 dirX;
    s16 spread = 0;
    s32 angle;
    s32 jitter;
    u8 kind;

    radius = SquareRoot0(*(s32 *) (actor + 0x80));
    kind = mode;
    state = actor + 0x348;
    player = Player_work;
    shot = Shot_alloc();
    work = actor + 0x1D8;
    if (shot != NULL) {
        shot[0] = 3;
        shot[2] = 1;
        shot[4] = 0;
        if (!(mode & 2)) {
            Sound_call2(0x1BE, actor + 0x14);
            shot[0xF] = 0x10;
        } else {
            shot[0xF] = 9;
        }
        if (kind == 0) {
            switch (actor[3] & 0xF) {
            case 0:
                spread = (*(u16 *) (state + 0x6A) & 0x3F) - 0x20;
                break;
            case 1:
                spread = (*(u16 *) (state + 0x6A) & 0x7F) - 0x40;
                break;
            case 2:
                spread = (*(u16 *) (state + 0x6A) & 0x3FF) - 0x200;
                break;
            }
            angle = spread + 0x800;
            dirZ = rcos(*(s16 *) (actor + 0x56) + angle);
            dirX = rsin(*(s16 *) (actor + 0x56) + angle);
        } else if (kind == 1) {
            dirZ = rcos(*(s16 *) (actor + 0x56) + 0x800);
            dirX = rsin(*(s16 *) (actor + 0x56) + 0x800);
        } else {
            dirZ = rcos(*(s16 *) (actor + 0x56) + Actor57_lob_heading_tbl[work[6]]);
            dirX = rsin(*(s16 *) (actor + 0x56) + Actor57_lob_heading_tbl[work[6]]);
        }
        if (shot[0xF] == 0x10) {
            *(u16 *) (shot + 0x14) = *(u16 *) (actor + 0x180);
            *(u16 *) (shot + 0x16) = *(u16 *) (actor + 0x182);
            *(u16 *) (shot + 0x18) = *(u16 *) (actor + 0x184);
            *(s32 *) (shot + 0x1C) = *(s16 *) (shot + 0x14) << 16;
            *(s32 *) (shot + 0x20) = *(s16 *) (shot + 0x16) << 16;
            *(s32 *) (shot + 0x24) = *(s16 *) (shot + 0x18) << 16;
            Vec_move_by_heading(shot + 0x14, shot + 0x1C, *(u16 *) (actor + 0x56) & 0xFFF, 0x550, 0, 0);
            *(s16 *) (player + 0xC4) = *(u16 *) (shot + 0x14) + ((dirX * radius) >> 12);
            if (kind == 0) {
                jitter = (*(u16 *) (state + 0x6A) & 0x3F) + 0xFFE0;
                *(u16 *) (player + 0xC6) = *(u16 *) (player + 0x3AA) + jitter;
            } else {
                *(u16 *) (player + 0xC6) = *(u16 *) (player + 0x3EA) + 0x30;
            }
            *(s16 *) (player + 0xC8) = *(u16 *) (shot + 0x18) + ((dirZ * radius) >> 12);
            Obj_aim_velocity(shot, player + 0xC4, 0x30);
        } else {
            *(u16 *) (shot + 0x14) = *(u16 *) (actor + 0x188);
            *(u16 *) (shot + 0x16) = *(u16 *) (actor + 0x18A);
            *(u16 *) (shot + 0x18) = *(u16 *) (actor + 0x18C);
            *(s32 *) (shot + 0x1C) = *(s16 *) (shot + 0x14) << 16;
            *(s32 *) (shot + 0x20) = *(s16 *) (shot + 0x16) << 16;
            *(s32 *) (shot + 0x24) = *(s16 *) (shot + 0x18) << 16;
            Vec_move_by_heading(shot + 0x14, shot + 0x1C, *(u16 *) (actor + 0x56) & 0xFFF, 0x550, 0, 0);
            *(s16 *) (player + 0xC4) = *(u16 *) (shot + 0x14) + ((dirX * ((*(u16 *) (state + 0x6A) & 0x3FF) + 0x80)) >> 12);
            *(u16 *) (player + 0xC6) = *(u16 *) (shot + 0x16);
            *(s16 *) (player + 0xC8) = *(u16 *) (shot + 0x18) + ((dirZ * ((*(u16 *) (state + 0x6A) & 0x3FF) + 0x80)) >> 12);
            Obj_throw_at_gravity(shot, player, 0x14, 0, 0xFF);
        }
    }
}

extern void (*Actor59_mode_tbl[])(UpdateActor *);

/* One frame of actor 0x59, the carrier behind the boss that its two rear segments sit on:
   keeps the last position, resets the colour and runs the mode. */
void Actor59_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->x15E = 0x4210;
    Actor59_mode_tbl[actor->routine](actor);
}

/* Init: model, then makes the boss's two rear segments (actor 0x48, variants 0 and 1) at
   joints 1 and 2, which lie one behind the other. Keeps their ids in bytes 0xD and 0xE and
   copies them to the same bytes of the object named by its byte 0xC, the boss. */
void Actor59_init(u8 *actor) {
    s8 i;
    u8 *hand;
    u8 *boss;

    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    actor[0] |= 2;
    Obj_model_set(actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x78) = 0;
    actor[0xAC] = 0;
    Obj_anim_set(actor, 0, 0);
    for (i = 0; i < 2; i++) {
        hand = Actor_alloc();
        if (hand != 0) {
            if (i == 0) {
                actor[0xD] = hand[1];
            } else {
                actor[0xE] = hand[1];
            }
            hand[0] = 1;
            hand[2] = 0x48;
            hand[3] = i;
            hand[4] = 0;
            hand[5] = 0;
            *(u16 *)(hand + 0x56) = *(u16 *)(actor + 0x56);
            hand[0xC] = actor[0xC];
            hand[0xD] = actor[1];
            hand[0xE] = 0;
            hand[0xF] = 0;
            ((UpdateActor *)hand)->pos = *(ActorVector *)((i << 3) + actor + 0x188);
            ((UpdateActor *)hand)->fixed.x = ((UpdateActor *)hand)->pos.x << 16;
            ((UpdateActor *)hand)->fixed.y = ((UpdateActor *)hand)->pos.y << 16;
            ((UpdateActor *)hand)->fixed.z = ((UpdateActor *)hand)->pos.z << 16;
        }
    }
    boss = ((void *(*)(s8))Obj_work_get)(*(s8 *)(actor + 0xC));
    boss[0xD] = actor[0xD];
    boss[0xE] = actor[0xE];
    actor[8] = 1;
}

/* Mode 1: while the boss (byte 0xC) has life, steps its animation (unless bit 0x01 of the
   boss's byte 0xC is set) and keeps each living segment on joint 1 or 2. When the boss's
   life is below 0, goes to mode 2. */
void Actor59_play(u8 *actor) {
    u8 *boss = ((void *(*)(s8))Obj_work_get)(*(s8 *)(actor + 0xC));
    u8 *hand[2];

    if (*(s16 *)(boss + 0x6E) >= 0) {
        if (!(boss[0xC] & 1)) {
            Obj_anim_step((UpdateActor *)actor);
        }
        if (*(s8 *)(actor + 0xD) > 0) {
            hand[0] = ((void *(*)(s8))Obj_work_get)(*(s8 *)(actor + 0xD));
            if (*(s16 *)(hand[0] + 0x6E) >= 0) {
                ((UpdateActor *)hand[0])->pos = *(ActorVector *)(actor + 0x188);
            }
        }
        if (*(s8 *)(actor + 0xE) > 0) {
            hand[1] = ((void *(*)(s8))Obj_work_get)(*(s8 *)(actor + 0xE));
            if (*(s16 *)(hand[1] + 0x6E) >= 0) {
                ((UpdateActor *)hand[1])->pos = *(ActorVector *)(actor + 0x190);
            }
        }
    } else {
        actor[8] = 2;
    }
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor59_free alone has 144
 * copies in 33 level files -- so the C here is written to be copy-pasted.
 *
 * Notes that cost iterations, keep them:
 *  - PosXYZ being 2-aligned is load-bearing: it is what makes `w->pos =
 *    w->homePos` compile to the lwl/lwr + swl/swr pair instead of lw/sw.
 *  - lh vs lhu here is NOT a signedness signal on the field. Every 16-bit field
 *    below is s16; cc1-27 emits lhu when the value is only consumed by
 *    truncating arithmetic and lh when the full value matters. `angle` appears
 *    as both.
 *  - A 16-bit field tested after arithmetic emits `sll 16` when s16 and
 *    `andi 0xffff` when u16 (func_801083DC).
 *
 * Mirror of this file lives at src/ST03B/... (identical code chunk). Keep in sync.
 */

/* A second object genus in this cluster: actor/NPC handlers that talk to the
 * player. Kept as its own typedef because its 0x14 block is three u16 world
 * coords (not WORK's PosXYZ) and its 0x56 angle is u16 (not s16) -- and
 * signedness here is load-bearing, so merging the two would break both. */

/* Aggregate spelling is load-bearing: as a scalar, GCC 2.7 proves it cannot
 * alias a struct store and hoists the load above it. See LESSONS. */

/* Mode 2: gives the actor's slot back. */
void Actor59_free(void) {
    Actor_free();
}

extern void (*Actor67_mode_tbl[])();

/* One frame: remember the old position and angles, draw a random number for
   the frame and run the current mode. Variant 2 also plays a sound when its red
   colour level leaves or returns to 0, is hidden once it has faded out, and
   flashes when hit. */
void Actor67_main(Actor_8010AD14 *actor) {
    Work_8010AD14 *work = &actor->work;
    Glow_8010AD14 *glow = &actor->glow;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevAngle = actor->angle;
    actor->color = 0x4210;
    actor->noise = ((s32 (*)(void))rand)();
    if (actor->kind == 2 && actor->state != 0) {
        actor->flags |= 2;
    }
    ((void (**)(void *))Actor67_mode_tbl)[actor->state](actor);
    if (actor->kind == 2 && actor->state != 0) {
        if (glow->sounding != 0 && glow->red == 0) {
            ((s32 (*)(s32, void *))Sound_call2)(0x190, &actor->pos);
            glow->sounding = 0;
        }
        if (glow->sounding == 0 && glow->red > 0) {
            ((s32 (*)(s32, void *))Sound_call2)(0x191, &actor->pos);
            glow->sounding = 1;
        }
        if ((actor->color & 0x8000) && glow->blue == 0) {
            actor->flags &= ~2;
        }
    }
    if (actor->kind == 2 && (work->hit & 0xFFFFFF)) {
        actor->color = 0x7FFF;
    }
    work->hit = 0;
}

extern u8 D_80114E38[];
void Sight_probe_init(u8 *, s32, s32);
void Actor67_play(u8 *);

/* Init: model (that of actor 0x37, by setting the kind to 0x37 for the call), life and hit
   numbers from the parameter table, sight probe. Variant 0 goes to mode 1 and walks; other
   variants go to mode 3 and wait. Either way the play routine of mode 1 is run once at the
   end. */
void Actor67_init(u8 *actor) {
    u8 *state;

    Obj_part_scale_init(actor);
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    actor[2] = 0x37;
    actor[0] |= 2;
    Obj_model_set(actor, 0);
    actor[2] = 0x67;
    *(s32 *)(actor + 0x158) = 0x01800180;
    *(s32 *)(actor + 0x15C) = 0x180;
    *(void **)(actor + 0x78) = D_80114E38;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    actor[0x386] = 0;
    actor[0x73] = Actor_param_tbl[actor[2]][0xA];
    *(s16 *)(actor + 0xC8) = Actor_param_tbl[actor[2]][0xB];
    actor[0x1DC] = 0;
    *(s16 *)(actor + 0x1D8) = 0;
    actor[0x1DD] = 0x1E;
    actor[0x67] = 0;
    actor[0xCA] = 0;
    Sight_probe_init(actor + 0x368, 5, -0x60);
    state = actor + 0x348;
    *(s16 *)(actor + 0xB2) = *(s16 *)(actor + 0xB0) = *(s16 *)(actor + 0x6E) = Actor_param_tbl[actor[2]][8] << 4;
    actor[8] = 1;
    if (actor[3] == 0) {
        *(s16 *)(actor + 0x44) = 0x80;
        actor[9] = 0;
        actor[0xA] = 0;
        actor[0xF] = 0;
        actor[0xAC] = 1;
        actor[0x385] = 0x78;
        actor[0x384] = 0;
    } else {
        actor[8] = 3;
        *(s16 *)(actor + 0x44) = 0x2D0;
        actor[0xAC] = 0;
        actor[0x385] = 0x78;
        actor[0x384] = 0;
    }
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s16 *)(actor + 0x4E) = 0x60;
    Obj_anim_set(actor, actor[0xAC], 0);
    *(s32 *)(state + 8) = 0;
    Actor67_play(actor);
}

s32 Sight_probe_check(void *, UpdateActor *);
void Actor67_ground_step(UpdateActor *arg0);
extern void (*Actor67_act_tbl[])(void *);

typedef struct { s16 x, y, z, pad; } Vec16_8010D424;
typedef struct { s32 x, y, z, pad; } Vec32_8010D424;

/* Three bytes at actor + 0x64. What they hold is not known yet. */
typedef struct {
    u8 x0, x1;
    s8 x2;
} Turn_8010D424;

/* At actor + 0xC4. Bits of `flags` used here: 0x02 the two extra hit boxes are
   on, 0x08 the player is touching it this frame, 0x10 it is being knocked back. */
typedef struct {
    u8 pad0[4];
    u16 x4;
    u8 flags;
    u8 x7;
} Body_8010D424;

/* At actor + 0x1D8: how the latest hits add up. `taken` runs down by one a
   frame, `cooldown` is the time left before a light hit counts again. */
typedef struct {
    u16 taken;
    u8 pad2[2];
    u8 hits;
    u8 cooldown;
} Hurt_8010D424;

/* At actor + 0x348: the hit box given to the engine and what came back from
   it. The low 24 bits of `hit` are the damage taken this frame. */
typedef struct {
    Vec16_8010D424 pos;
    s32 hit;
    u8 padC[4];
    u8 x10[8];
    s32 x18;
    u8 pad1C[4];
    u8 x20[0x1A];
    s16 x3A;
    u8 x3C, x3D;
    s8 x3E;
} Touch_8010D424;

typedef struct {
    u8 flags, x1, kind, variant;
    u8 pad4[4];
    u8 routine, step, stage, xB;
    u8 padC[3];
    u8 xF;
    u8 pad10[4];
    Vec16_8010D424 pos;
    Vec32_8010D424 fixed;
    u8 pad2C[0x44 - 0x2C];
    s16 speed, rise;
    u8 pad48[0x56 - 0x48];
    s16 angle;
    u8 pad58[0x64 - 0x58];
    Turn_8010D424 turn;
    u8 pad67[0x6E - 0x67];
    s16 hp;
    u8 pad70[3];
    s8 x73;
    u8 pad74[0x80 - 0x74];
    u32 distance;
    u8 pad84[0xA6 - 0x84];
    u8 xA6;
    u8 padA7[0xAC - 0xA7];
    u8 action;
    u8 padAD[0xB2 - 0xAD];
    s16 prevHp;
    u8 padB4[0xC4 - 0xB4];
    Body_8010D424 body;
    u8 padCC[0x15E - 0xCC];
    s16 x15E;
    u8 pad160[0x180 - 0x160];
    Vec16_8010D424 x180;
    u8 pad188[8];
    Vec16_8010D424 part1;
    u8 pad198[8];
    Vec16_8010D424 part2;
    u8 pad1A8[0x1D8 - 0x1A8];
    Hurt_8010D424 hurt;
    u8 pad1DE[0x228 - 0x1DE];
    u8 m228[0x40];
    u8 m268[0x40];
    u8 pad2A8[0x348 - 0x2A8];
    Touch_8010D424 touch;
} Actor_8010D424;

/* Mode 1. First what happened to it: a hit takes life, and then it dies (action 7), is
   knocked back (a heavy hit, or too much damage in a short time), jumps after a second
   light hit during a chase, or flinches when it and the player are not facing each other.
   Without a hit it picks the next action from whether the sight probe reaches the player,
   the facing and the distance. Then the action runs, and last the hit spheres for the next
   frame are added: the body, and two more that follow two moving parts while an attack has
   them on. Where a field is reached through `actor` and where through one of the four
   pointers into it is as the original has it; each choice shows in the base register of
   the instruction. */
void Actor67_play(u8 *arg) {
    Actor_8010D424 *actor = (Actor_8010D424 *)arg;
    Touch_8010D424 *touch = &actor->touch;
    Body_8010D424 *body = &actor->body;
    Hurt_8010D424 *hurt = &actor->hurt;
    Turn_8010D424 *turn = &actor->turn;
    u8 *player = (u8 *)&Player_work;
    s32 damage;
    s32 angle;
    Vec16_8010D424 in;
    Vec32_8010D424 out;

    actor->body.flags &= 0xF7;
    if (((s32 (*)(void *, void *))Sight_probe_check)(actor->touch.x20, actor) != 0) {
        actor->body.flags |= 8;
    }
    if (actor->hurt.cooldown != 0) {
        actor->hurt.cooldown--;
    }
    if (actor->hurt.taken != 0) {
        actor->hurt.taken--;
    }
    damage = actor->touch.hit & 0xFFFFFF;
    if (damage != 0) {
        if (actor->step == 1) {
            actor->hurt.hits++;
        }
        actor->prevHp = actor->hp;
        actor->hp -= damage;
        actor->hurt.taken += damage;
        if (actor->hp <= 0) {
            actor->step = 7;
            actor->body.flags &= 0xFD;
        } else {
            actor->x15E = 0x7FFF;
            if ((!(actor->body.flags & 0x10) && actor->hurt.taken >= Actor_param_tbl[actor->kind][9]) ||
                (actor->touch.hit & 0x20000000)) {
                if (actor->step != 5) {
                    Sound_call2(0xA2, &actor->pos);
                    body->flags = (body->flags | 0x10) & 0xDF;
                    hurt->taken = 0;
                    hurt->hits = 0;
                    hurt->cooldown = 0x1E;
                    actor->step = 6;
                    angle = Hit_side_calc(&actor->pos, touch->x10, actor->angle, 0);
                    actor->speed = 0x120;
                    actor->rise = -0x120;
                    body->flags &= 0xFD;
                    actor->angle = (angle + 0x800) & 0xFFF;
                    if (!(angle & 0xFFFF0000)) {
                        actor->stage = 0;
                        actor->action = 8;
                        Obj_anim_set(actor, 8, 0);
                    } else {
                        actor->stage = 1;
                        actor->action = 0xA;
                        Obj_anim_set(actor, 0xA, 0);
                    }
                }
            } else {
                Sound_call2(0xA0, &actor->pos);
                if (actor->hurt.cooldown != 0) {
                    if (actor->hurt.hits == 2 && actor->step != 5) {
                        actor->step = 5;
                        actor->stage = 0;
                        actor->action = 6;
                        Obj_anim_set(actor, 6, 0);
                        actor->body.flags |= 0x40;
                    }
                } else {
                    actor->hurt.cooldown = 0x1E;
                    actor->hurt.hits = 0;
                    if (Vec_facing_check_fixed(&actor->fixed, actor->angle, 0x400, player + 0x1C, Player_heading, 0x400) == 0 &&
                        actor->step != 8) {
                        actor->step = 6;
                        actor->stage = 4;
                        ((s32 (*)(void *, void *, s16, s32))Vec_turn_step)(&actor->pos, player + 0x14, actor->angle, actor->touch.x3A);
                        actor->action = 0xD;
                        Obj_anim_set(actor, 0xD, 0);
                    }
                }
            }
        }
    } else if (actor->step != 2 && actor->step != 3 && actor->step != 4 && actor->step != 5 &&
               !(actor->body.flags & 0x10) && actor->step != 8) {
        if (actor->touch.x3E != 0) {
            actor->touch.x3E--;
        }
        if (actor->body.flags & 8) {
            if (actor->step != 1) {
                if (Vec_facing_check_fixed(&actor->fixed, actor->angle, 0x400, player + 0x1C, Player_heading, 0x400) != 0) {
                    if (actor->distance > 0x120000) {
                        actor->step = 1;
                        actor->stage = 0;
                    } else if (actor->distance <= 0x44AA1 && actor->touch.x3E == 0) {
                        if (actor->variant != 2) {
                            actor->step = 3;
                            actor->stage = 0;
                        } else {
                            actor->step = 3;
                            actor->stage = 5;
                            actor->turn.x2 = 0;
                            actor->turn.x1 = 0;
                            actor->turn.x0 = 0;
                        }
                        touch->x3A = 0x80;
                    } else {
                        actor->step = 0;
                        actor->stage = 6;
                        if (!(body->flags & 0x80)) {
                            body->x7 = 0;
                            body->flags |= 0x80;
                        }
                        touch->x3A = 0x10;
                        if (actor->variant != 2 && !(body->flags & 1)) {
                            actor->step = 4;
                            actor->action = 5;
                            body->flags = (body->flags | 3) & 0x7F;
                            Obj_anim_set(actor, actor->action, 0);
                        }
                    }
                } else {
                    actor->step = 0;
                    actor->stage = 6;
                    if (!(actor->body.flags & 0x80)) {
                        actor->body.x7 = 0;
                        actor->body.flags |= 0x80;
                    }
                    actor->touch.x3A = 0x10;
                    if (actor->distance <= 0x44AA1 && actor->touch.x3E == 0) {
                        if (actor->variant != 2) {
                            actor->step = 3;
                            actor->stage = 0;
                        } else {
                            actor->step = 3;
                            actor->stage = 5;
                            actor->turn.x2 = 0;
                            actor->turn.x1 = 0;
                            actor->turn.x0 = 0;
                        }
                        body->flags &= 0x7F;
                        touch->x3A = 0x80;
                    }
                }
            }
            if (actor->step == 0 && actor->stage == 6 && actor->action != 1) {
                actor->action = 1;
                Obj_anim_set(actor, 1, 0);
            }
        } else if (actor->step == 0) {
            if (actor->stage == 6) {
                actor->speed = 0x80;
                actor->stage = 0;
                actor->xF = 0;
                actor->touch.x3D = 0x78;
                actor->touch.x3C = 0;
                actor->body.flags &= 0x7E;
            }
        }
    }
    Actor67_act_tbl[actor->step](actor);
    if (actor->xA6 & 4) {
        Sound_call2(0x159, &actor->pos);
    } else if (actor->xA6 & 8) {
        Sound_call2(0x15A, &actor->pos);
    }
    if (actor->step != 5 && actor->step != 6 && actor->step != 7) {
        Actor67_ground_step((void *)actor);
    }
    if (actor->variant == 2) {
        if ((actor->x15E & 0x8000) && turn->x2 == 0) {
            actor->flags &= 0xFD;
        }
        if (!(actor->flags & 2)) {
            touch->pos = actor->x180;
            Hit_sphere_add(touch, 0x78, 0, 0x8000, actor->x1, &touch->hit, actor->x73 | 0x04080000, 0x800000, 0x80);
        } else {
            touch->pos = actor->x180;
            Hit_sphere_add(touch, 0x78, 0, 0x8000, actor->x1, &touch->hit, actor->x73 | 0x04080000, 0x800000, 0);
        }
    } else {
        touch->pos = actor->x180;
        Hit_sphere_add(touch, 0x78, 0, 0x8000, actor->x1, &touch->hit, actor->x73 | 0x04080000, 0x800000, 0);
    }
    if (body->flags & 2) {
        in.x = 0;
        in.y = 0x738;
        in.z = -0x30;
        ApplyMatrix(actor->m228, &in, &out);
        touch->pos.x = actor->part1.x + out.x;
        touch->pos.y = actor->part1.y + out.y;
        touch->pos.z = actor->part1.z + out.z;
        Hit_sphere_add(touch, 0x3C, 0, 0x8000, actor->x1, &touch->x18, body->x4 | 0x05080000, 0, 0x80);
        ApplyMatrix(actor->m268, &in, &out);
        touch->pos.x = actor->part2.x + out.x;
        touch->pos.y = actor->part2.y + out.y;
        touch->pos.z = actor->part2.z + out.z;
        Hit_sphere_add(touch, 0x3C, 0, 0x8000, actor->x1, &touch->x18, body->x4 | 0x05080000, 0, 0x80);
    }
    if (actor->variant != 2 && (actor->flags & 2)) {
        Shadow_queue_obj((void *)actor, 0xA0, 0x200, 0);
    }
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor67_free alone has 144
 * copies in 33 level files -- so the C here is written to be copy-pasted.
 *
 * Notes that cost iterations, keep them:
 *  - PosXYZ being 2-aligned is load-bearing: it is what makes `w->pos =
 *    w->homePos` compile to the lwl/lwr + swl/swr pair instead of lw/sw.
 *  - lh vs lhu here is NOT a signedness signal on the field. Every 16-bit field
 *    below is s16; cc1-27 emits lhu when the value is only consumed by
 *    truncating arithmetic and lh when the full value matters. `angle` appears
 *    as both.
 *  - A 16-bit field tested after arithmetic emits `sll 16` when s16 and
 *    `andi 0xffff` when u16 (func_801083DC).
 *
 * Mirror of this file lives at src/ST03B/... (identical code chunk). Keep in sync.
 */

/* A second object genus in this cluster: actor/NPC handlers that talk to the
 * player. Kept as its own typedef because its 0x14 block is three u16 world
 * coords (not WORK's PosXYZ) and its 0x56 angle is u16 (not s16) -- and
 * signedness here is load-bearing, so merging the two would break both. */

/* Aggregate spelling is load-bearing: as a scalar, GCC 2.7 proves it cannot
 * alias a struct store and hoists the load above it. See LESSONS. */

/* Mode 2: gives the actor's slot back. */
void Actor67_free(void) {
    Actor_free();
}


/* Mode 3: waits until the player is near (in area 2 of stage 0x1D it does not wait), then
   goes to mode 1 with the jump action. Variant 2 stays faded out meanwhile. */
void Actor67_wait(UpdateActor *arg0) {
    u8 *fade;

    fade = (u8 *)arg0 + 0x64;
    if (*(u32 *)((u8 *)arg0 + 0x80) <= 0x120000 || Game_stage_no == 0x21D) {
        *((u8 *)arg0 + 0x8) = 1;
        *((u8 *)arg0 + 0x9) = 5;
        *((u8 *)arg0 + 0xA) = 0;
        *((u8 *)arg0 + 0xAC) = 6;
        Obj_anim_set(arg0, 6, 0);
        *((u8 *)arg0 + 0xCA) = *((u8 *)arg0 + 0xCA) | 0x40;
    } else {
        Obj_anim_step(arg0);
    }
    if (*((u8 *)arg0 + 0x3) == 2) {
        *(s16 *)((u8 *)arg0 + 0x15E) = -0x8000;
        fade[2] = 0;
        fade[1] = 0;
        fade[0] = 0;
    }
}

extern void (*D_80114E78[])(u8 *);
/* Action 0: walking about, with quarter turns to one side, and following the player in step 6. Runs the
   step routine, then for variant 2 fades the colour away. */
void Actor67_act_walk(u8 *actor) {
    u16 r;
    u16 g;
    u16 b;

    D_80114E78[actor[0xA]](actor);
    if (actor[3] == 2) {
        r = actor[0x64] & 0x1F;
        g = actor[0x65] & 0x1F;
        b = actor[0x66] & 0x1F;
        M2C_FIELD(actor, u16 *, 0x15E) = r | (g << 5) | (b << 0xA);
        actor[0x64] -= 4;
        actor[0x65] -= 4;
        if ((s8) actor[0x64] < 0) {
            actor[0x64] = 0;
            actor[0x65] = 0;
            M2C_FIELD(actor, u16 *, 0x15E) |= 0x8000;
        }
        if (M2C_FIELD(actor, s16 *, 0x15E) & 0x8000) {
            if ((s8) --actor[0x66] < 0) {
                actor[0x66] = 0;
            }
        }
    }
}

s32 Actor67_act_walk_turn(void *);

/* Walk step: turns around at a wall. After the walk timer, at an animation
   mark, it may stop for a quarter turn, which starts from the heading stored here. */
void Actor67_act_walk_move(u8 *actor) {
    s32 unused[1];

    if (M2C_FIELD(actor, s32 *, 0xC4) & 0xF00) {
        M2C_FIELD(actor, s16 *, 0x380) = (M2C_FIELD(actor, u16 *, 0x56) + 0x800) & 0xFFF;
        actor[0xA] = 5;
        if (M2C_FIELD(actor, s16 *, 0x56) > M2C_FIELD(actor, s16 *, 0x380)) {
            actor[0xAC] = 0xE;
        } else {
            actor[0xAC] = 0xD;
        }
        Obj_anim_set(actor, actor[0xAC], 0);
        Actor67_act_walk_turn(actor);
        return;
    }
    Obj_move_by_heading((void *)actor, M2C_FIELD(actor, s16 *, 0x44), 0, 0);
    if (M2C_FIELD(actor, s8 *, 0x385) == 0) {
        if (M2C_FIELD(actor, s8 *, 0xA6) == 1) {
            if (!(M2C_FIELD(actor, u16 *, 0x1DA) & 1)) {
                if (M2C_FIELD(actor, s8 *, 0xF) == 0) {
                    actor[0x384]++;
                }
                if (actor[0x384] != 1) {
                    actor[0x385] = 0x78;
                    actor[0xF] = 0;
                    return;
                }
            }
            actor[0xA] = 3;
            M2C_FIELD(actor, s8 *, 0xD) = -0x80;
            actor[0xE] = 0;
            actor[0xF] = 3;
            M2C_FIELD(actor, ActorVector *, 0x378) = M2C_FIELD(actor, ActorVector *, 0x14);
            M2C_FIELD(actor, u16 *, 0x380) = M2C_FIELD(actor, u16 *, 0x56);
            actor[0x385] = 0xA;
            actor[0x384] = 0;
        }
    } else {
        M2C_FIELD(actor, s8 *, 0x385)--;
    }
}

/* Turns by 0x40 a frame until it is a quarter turn from the stored heading, to
   one side or the other (byte 0xE), then sets step 2 and a timer of 5. Actions 0
   and 8 both use it. The end is an exact match, so it is only sure to come when
   the turn began at the stored heading. */
void Actor67_quarter_turn(void *actor) {
    s16 heading;
    s16 heading2;
    s16 turned;

    if (M2C_FIELD(actor, s8 *, 0xE) == 0) {
        heading = M2C_FIELD(actor, s16 *, 0x56);
        if (heading != ((M2C_FIELD(actor, s16 *, 0x380) - 0x400) & 0xFFF)) {
            turned = heading - 0x40;
            goto block_6;
        }
        goto block_4;
    }
    heading2 = M2C_FIELD(actor, s16 *, 0x56);
    if (heading2 == ((M2C_FIELD(actor, s16 *, 0x380) + 0x400) & 0xFFF)) {
block_4:
        M2C_FIELD(actor, s8 *, 0xA) = 2;
        M2C_FIELD(actor, s8 *, 0x385) = 5;
    } else {
        turned = heading2 + 0x40;
block_6:
        M2C_FIELD(actor, s16 *, 0x56) = turned;
    }
    M2C_FIELD(actor, s16 *, 0x56) = (s16) ((u16) M2C_FIELD(actor, s16 *, 0x56) & 0xFFF);
}

/* When the wait after the quarter turn ends, walks on in the new heading. */
void Actor67_act_walk_quarter_end(void *actor) {
    u8 timer;

    timer = M2C_FIELD(actor, u8 *, 0x385) - 1;
    M2C_FIELD(actor, u8 *, 0x385) = timer;
    if ((timer << 0x18) == 0) {
        M2C_FIELD(actor, s16 *, 0x44) = 0x80;
        M2C_FIELD(actor, u8 *, 0x385) = 0x78U;
        M2C_FIELD(actor, s8 *, 0xA) = 0;
        M2C_FIELD(actor, s8 *, 0xAC) = 1;
        M2C_FIELD(actor, u8 *, 0xCA) = (u8) (M2C_FIELD(actor, u8 *, 0xCA) & 0xFE);
        Obj_anim_set(actor, 1, 0);
    }
}

/* Starts the quarter turn; a random bit of the frame picks the side. */
void Actor67_act_walk_quarter_start(u8 *actor) {
    actor[0xA] = 1;
    actor[0x385] = 0xA;
    if (*(u16 *)(actor + 0x1DA) & 1) {
        actor[0xE] = 0;
        actor[0xAC] = 0xD;
    } else {
        actor[0xE] = 1;
        actor[0xAC] = 0xE;
    }
    Obj_anim_set(actor, actor[0xAC], 0);
}

/* Waits for the timer, then goes to step 1 (the quarter turn). Nothing was found
   that sets this step. */
void Actor67_act_walk_wait(void *actor) {
    s8 timer;

    timer = M2C_FIELD(actor, s8 *, 0x385);
    if (timer == 0) {
        M2C_FIELD(actor, s8 *, 0xA) = 1;
        return;
    }
    M2C_FIELD(actor, s8 *, 0x385) = (s8) (timer - 1);
}

/* Turns toward the stored heading by 0x80 a frame. On arrival it walks again. */
s32 Actor67_act_walk_turn(void *arg) {
    u8 *actor = arg;
    s16 heading = *(s16 *)(actor + 0x56);
    s16 target = *(s16 *)(actor + 0x380);

    if (heading == target) {
        *(s16 *)(actor + 0x44) = 0x80;
        actor[0xA] = 0;
        actor[0xF] = 0;
        actor[0x384] = 0;
        actor[0xAC] = 1;
        actor[0xCA] &= 0xFE;
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 1, 0);
    } else if (target < heading) {
        *(s16 *)(actor + 0x56) = heading - 0x80;
    } else {
        *(s16 *)(actor + 0x56) = heading + 0x80;
    }
    *(u16 *)(actor + 0x56) &= 0xFFF;
}

/* Turns toward the player and moves ahead at its own speed: a walk in action 0, a run
   in actions 1 and 2. Variant 2 in action 0, step 6 does so for 180 frames and then
   starts action 1. */
void Actor67_follow(void *arg) {
    Actor_8010BED8 *actor = arg;
    Work_8010BED8 *work = (Work_8010BED8 *)((u8 *)arg + 0x348);

    if (actor->kind == 2 && (actor->id & 0xFFFF00) == 0x60000) {
        if (actor->count < 0xB4) {
            actor->angle = (actor->angle + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor->pos, (void *)&Player_pos, *(s16 *)&actor->angle, work->turn)) & 0xFFF;
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, 0, 0);
            actor->count++;
        } else {
            actor->count = 0;
            ((u8 *)actor)[9] = 1;
            ((u8 *)actor)[0xA] = 0;
            actor->flags &= 0x7F;
        }
    } else {
        actor->angle = (actor->angle + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor->pos, (void *)&Player_pos, *(s16 *)&actor->angle, work->turn)) & 0xFFF;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, 0, 0);
    }
}

/* Action 1: chasing the player. Runs the step routine; variant 2 then waits out
   its delay and fades its colour in. */
void Actor67_act_chase(void *arg) {
    extern void (*D_80114E94[])();
#define actor ((Actor_8010BFE4 *)arg)
    s8 delay;

    D_80114E94[actor->step]();
    if (actor->variant == 2) {
        delay = actor->delay;
        if (delay == 0) {
            actor->color = (actor->red & 0x1F) | ((actor->green & 0x1F) << 5) | ((actor->blue & 0x1F) << 10);
            actor->blue++;
            actor->color |= 0x8000;
            if (actor->blue >= 0x10) {
                s8 red;

                actor->color &= 0x7FFF;
                actor->blue = 0x10;
                red = actor->red;
                if (red != 0x10) {
                    actor->red = red + 4;
                    actor->green += 4;
                }
            }
        } else {
            actor->delay = delay - 1;
            actor->color = -0x8000;
            actor->blue = 0;
            actor->green = 0;
            actor->red = 0;
        }
    }
}
#undef actor

/* Chase start: standing animation, a short wait, and the time limit of the chase. */
void Actor67_act_chase_start(void *actor) {
    M2C_FIELD(actor, s8 *, 0xAC) = 0;
    Obj_anim_set(actor, 0, 0);
    M2C_FIELD(actor, s8 *, 0x385) = 0xA;
    M2C_FIELD(actor, s8 *, 0x1DE) = 0x5A;
    M2C_FIELD(actor, s8 *, 0xA) = 1;
    M2C_FIELD(actor, s8 *, 0x387) = 1;
}

/* Turns toward the player until the wait ends, then starts running. */
void Actor67_act_chase_turn(u8 *actor) {
    s8 two;

    M2C_FIELD(actor, s8 *, 0x387) = 1;
    if (M2C_FIELD(actor, s8 *, 0x385) != 0) {
        M2C_FIELD(actor, s8 *, 0x385)--;
        M2C_FIELD(actor, u16 *, 0x56) = (M2C_FIELD(actor, u16 *, 0x56) + Vec_turn_step(actor + 0x14, &Player_pos, M2C_FIELD(actor, s16 *, 0x56), 0x80)) & 0xFFF;
    } else {
        two = 2;
        actor[0xAC] = two;
        Obj_anim_set(actor, 2, 0);
        if (actor[3] == 2) {
            actor[0x387] = 7;
            actor[0x64] = 0;
            actor[0x65] = 0;
            actor[0x66] = 0;
        }
        M2C_FIELD(actor, s16 *, 0x44) = 0x2d0;
        actor[0xA] = two;
        M2C_FIELD(actor, s16 *, 0x382) = 0x10;
    }
}

void Actor67_follow(void *arg);
void Actor67_act_chase_pass(u8 *);
void Actor67_act_run_attack(void *arg);

/* Runs at the player. Close enough, it starts the attack of action 2. When the two no
   longer face each other or time runs out it runs straight on (step 3); variant 2 out of
   time jumps (action 5) instead. */
void Actor67_act_chase_run(u8 *actor) {
    if (Vec_facing_check_fixed(actor + 0x1C, *(s16 *)(actor + 0x56), 0x400, Player_pos_fixed, Player_heading, 0x400) == 0 ||
        actor[0x1DE] == 0) {
        if (actor[3] == 2 && actor[0x1DE] == 0) {
            actor[9] = 5;
            actor[0xA] = 0;
            actor[0xAC] = 6;
            Obj_anim_set(actor, 6, 0);
            actor[0xCA] |= 0x40;
        } else {
            actor[0xA] = 3;
            actor[0x385] = 0x14;
            actor[0xCB] = 0;
            actor[0xCA] |= 0x80;
            Actor67_act_chase_pass(actor);
        }
    } else {
        actor[0x1DE]--;
        if (*(u32 *)(actor + 0x80) <= 0x2BF1F) {
            actor[0xAC] = 4;
            actor[9] = 2;
            actor[0xCA] |= 2;
            Obj_anim_set(actor, actor[0xAC], 0);
            *(u16 *)(actor + 0xC8) = Actor_param_tbl[actor[2]][0xC];
            Actor67_act_run_attack(actor);
        } else {
            Actor67_follow(actor);
        }
    }
}

/* Running straight on: turns around at a wall, else keeps going for the timer and then to
   the next animation mark, and returns to action 0. The step stays 3, which in action 0
   starts a quarter turn; the heading that turn is measured from is not stored here. */
void Actor67_act_chase_pass(u8 *actor) {
    if (*(s32 *)(actor + 0xC4) & 0xF00) {
        *(s16 *)(actor + 0x44) = 0x80;
        actor[0xA] = 5;
        actor[9] = 0;
        *(s16 *)(actor + 0x380) = (*(u16 *)(actor + 0x56) + 0x800) & 0xFFF;
        if (*(s16 *)(actor + 0x380) < *(s16 *)(actor + 0x56)) {
            actor[0xAC] = 0xE;
        } else {
            actor[0xAC] = 0xD;
        }
        Obj_anim_set(actor, actor[0xAC], 0);
        Actor67_act_walk_turn(actor);
    } else if (*(s8 *)(actor + 0x385) != 0) {
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), 0, 0);
        actor[0x385]--;
    } else if (*(s8 *)(actor + 0xA6) != 1) {
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), 0, 0);
    } else {
        actor[9] = 0;
        *(s16 *)(actor + 0x44) = 0x80;
    }
}

/* Waits for the timer, then returns to action 0 without changing the step (4). Nothing was
   found that sets this step. */
void Actor67_act_chase_wait(void *actor) {
    s8 timer;

    timer = M2C_FIELD(actor, s8 *, 0x385);
    if (timer != 0) {
        M2C_FIELD(actor, s8 *, 0x385) = (s8) (timer - 1);
        return;
    }
    M2C_FIELD(actor, s8 *, 9) = 0;
    M2C_FIELD(actor, s16 *, 0x44) = 0x80;
}

/* Action 2: the attack out of a chase, with the two moving hit spheres on. It turns and
   moves while the animation mark is still 0. At the end of the animation it goes to action
   0 and leaves the step as it was (2, the wait after a quarter turn); variant 2 goes to
   action 8. Variant 2 fades its colour in meanwhile. */
void Actor67_act_run_attack(void *arg) {
    Actor_8010C4A4 *actor = arg;
    Work_8010C4A4 *work = &actor->work;
    Body_8010C4A4 *body = &actor->body;

    if (actor->frame == 0) {
        work->delay = 0x20;
        ((void (*)(void *))Actor67_follow)(actor);
    }
    if (actor->kind == 2) {
        actor->color = (actor->red & 0x1F) | ((actor->green & 0x1F) << 5) | ((actor->blue & 0x1F) << 10);
        actor->blue++;
        actor->color |= 0x8000;
        if (actor->blue >= 0x10) {
            actor->color &= 0x7FFF;
            actor->blue = 0x10;
            if (actor->red != 0x10) {
                actor->red += 4;
                actor->green += 4;
            }
        }
    }
    if (actor->ended == -1) {
        if (actor->kind != 2) {
            body->flags &= ~2;
            actor->speedY = 0x80;
            actor->routine = 0;
            work->delay = 0x10;
            work->count = 0x3C;
            body->hit = 0;
            body->flags |= 0x80;
        } else {
            actor->routine = 8;
            actor->stage = 0;
        }
    }
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Actor67_act_stand_attack(u8 *work) {
    D_80114EA8[work[0xa]](work);
}

/* Action 3 step: turns toward the player; once facing, starts the attack
   animation and switches the two moving hit spheres on. */
void Actor67_act_stand_attack_turn(u8 *actor)
{
    s16 delta;

    delta = Vec_turn_step(actor + 0x14, &Player_pos, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x382));
    *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + delta) & 0xFFF;
    if (delta == 0) {
        actor[0xAC] = 3;
        actor[0xCA] |= 2;
        Obj_anim_set(actor, actor[0xAC], 0);
        *(u16 *)(actor + 0xC8) = Actor_param_tbl[actor[2]][0xB];
        actor[0xA] = 1;
    }
}

/* Action 3 step: waits for animation mark 2. */
void Actor67_act_stand_attack_wait(void *actor) {
    if (M2C_FIELD(actor, s8 *, 0xA6) == 2) {
        M2C_FIELD(actor, s8 *, 0xA) = 2;
    }
}

/* Action 3 step: raises the byte at 0x395 by 8 a frame until animation mark 1.
   Nothing was found that reads that byte for anything else. */
void Actor67_act_stand_attack_raise(void *actor) {
    M2C_FIELD(actor, u8 *, 0x395) = (u8) (M2C_FIELD(actor, u8 *, 0x395) + 8);
    if (M2C_FIELD(actor, s8 *, 0xA6) == 1) {
        M2C_FIELD(actor, s8 *, 0xA) = 3;
    }
}

/* Action 3 step: lowers the byte at 0x395 again; at 0x20 or less the two moving
   hit spheres go off. */
void Actor67_act_stand_attack_lower(void *actor) {
    u8 level;

    level = M2C_FIELD(actor, u8 *, 0x395) - 8;
    M2C_FIELD(actor, u8 *, 0x395) = level;
    if ((u32) (level & 0xFF) < 0x21U) {
        M2C_FIELD(actor, s8 *, 0xA) = 4;
        M2C_FIELD(actor, u8 *, 0xCA) = (u8) (M2C_FIELD(actor, u8 *, 0xCA) & 0xFD);
    }
}

/* Action 3 step: at the end of the animation, back to action 0 at step 6, which
   follows the player; variant 2 goes to action 8 instead. */
void Actor67_act_stand_attack_end(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *motion = actor + 0xC4;

    if (*(s8 *) (actor + 0xA7) == -1) {
        actor[0x386] = 0x3C;
        if (actor[3] != 2) {
            actor[9] = 0;
            actor[0xA] = 6;
        } else {
            actor[9] = 8;
            actor[0xA] = 0;
        }
        if (motion[6] & 0x80) {
            motion[7] = 0;
            motion[6] |= 0x80;
        }
        *(s16 *) (state + 0x3A) = 0x10;
        actor[0xAC] = 1;
        Obj_anim_set(actor, 1, 0);
    }
}

/* Action 3 step, where variant 2 enters: starts animation 5, goes on to step 6 and
   begins to fade the colour in. */
void Actor67_act_stand_attack_appear(Actor_8010C7F4 *actor) {
    s8 red;

    actor->action = 5;
    Obj_anim_set(actor, 5, 0);
    actor->stage = 6;
    actor->colour = (actor->red & 0x1F) | ((actor->green & 0x1F) << 5) | ((actor->blue & 0x1F) << 10);
    actor->blue++;
    actor->colour |= 0x8000;
    if (actor->blue >= 0x10) {
        actor->colour &= 0x7FFF;
        actor->blue = 0x10;
        red = actor->red;
        if (red != 0x10) {
            actor->red = red + 4;
            actor->green += 4;
        }
    }
}

/* Action 3 step: turns toward the player until the animation ends, fading the
   colour in. */
void Actor67_act_stand_attack_appear_turn(Actor_8010C8BC *actor) {
    actor->angle = (actor->angle
        + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor->pos, (void *)&Player_pos, actor->angle, actor->turnSpeed)) & 0xFFF;
    if (actor->frame == -1) {
        actor->step = 0;
    }
    actor->color = (actor->red & 0x1F) | ((actor->green & 0x1F) << 5) | ((actor->blue & 0x1F) << 10);
    actor->blue++;
    actor->color |= 0x8000;
    if (actor->blue >= 0x10) {
        actor->color &= 0x7FFF;
        actor->blue = 0x10;
        if (actor->red != 0x10) {
            actor->red += 4;
            actor->green += 4;
        }
    }
}

/* Action 4: turns toward the player until the animation ends, then chases.
   Variant 2 fades its colour away meanwhile. */
void Actor67_act_turn(u8 *actor) {
    u16 r;
    u16 g;
    u16 b;

    *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, &Player_pos, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x382))) & 0xFFF;
    if (*(s8 *)(actor + 0xA7) == -1) {
        actor[9] = 1;
        actor[0xA] = 0;
    }
    if (actor[3] == 2) {
        r = actor[0x64] & 0x1F;
        g = actor[0x65] & 0x1F;
        b = actor[0x66] & 0x1F;
        *(u16 *)(actor + 0x15E) = r | (g << 5) | (b << 0xA);
        actor[0x64] -= 4;
        actor[0x65] -= 4;
        if ((s8)actor[0x64] < 0) {
            actor[0x64] = 0;
            actor[0x65] = 0;
            *(u16 *)(actor + 0x15E) |= 0x8000;
        }
        if (*(s16 *)(actor + 0x15E) & 0x8000) {
            if ((s8)--actor[0x66] < 0) {
                actor[0x66] = 0;
            }
        }
    }
}

extern void (*D_80114EC4[])();

/* Action 5: a jump. Runs the step routine, fades variant 2 away, then moves it
   against the map. Unless bit 0x40 of byte 0xCA is set it also tests the floor: a
   floor 0x10 or more below starts this action if the step routine has just left it,
   and reaching the floor while in it starts the landing step. */
void Actor67_act_jump(Actor_8010CAB4 *actor) {
    Ground_8010CAB4 *ground = &actor->ground;
    s32 y;

    ((void (**)(void *))D_80114EC4)[actor->step](actor);
    if (actor->kind == 2) {
        s8 blue = actor->blue;

        if (blue == 0) {
            actor->color = 0x8000;
            actor->blue = 0;
            actor->green = 0;
            actor->red = 0;
        } else {
            actor->color = (actor->red & 0x1F) | ((actor->green & 0x1F) << 5) | ((blue & 0x1F) << 10);
            actor->red -= 4;
            actor->green -= 4;
            if (actor->red < 0) {
                actor->red = 0;
                actor->green = 0;
                *(u16 *)&actor->color |= 0x8000;
            }
            if (actor->color & 0x8000) {
                actor->blue--;
                if (actor->blue < 0) {
                    actor->blue = 0;
                }
            }
        }
    }
    ((void (*)(void *))Obj_anim_step)(actor);
    ground->hit = ((s32 (*)(void *))Obj_map_collide)(actor);
    y = ((s32 (*)(void *))Obj_ground_height_get)(actor);
    if (!(ground->flags & 0x40)) {
        if (y - actor->prevPos.y >= 0x10) {
            if (actor->routine != 5) {
                actor->routine = 5;
                actor->step = 0;
                actor->action = 6;
                ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 6, 0);
            }
        } else {
            if (actor->routine == 5 && actor->step != 2) {
                actor->step = 2;
                actor->action = 7;
                ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 7, 0);
                actor->unk74 = 0;
            }
            actor->pos.y = y;
            actor->fixed.y = y << 16;
        }
    }
}

M2C_UNK Sound_call2(M2C_UNK, void *);

/* Jump start: at animation mark 1, takes off upward with a sound. */
void Actor67_act_jump_start(void *actor) {
    if (M2C_FIELD(actor, s8 *, 0xA6) == 1) {
        M2C_FIELD(actor, s16 *, 0x46) = -0x300;
        M2C_FIELD(actor, s8 *, 0xA) = 1;
        M2C_FIELD(actor, s8 *, 0x74) = 1;
        Sound_call2(0x15F, actor + 0x14);
    }
}

/* In the air: moves and adds gravity. Once falling it stops ignoring the floor,
   and turns toward the player if it jumped because of two light hits. */
void Actor67_act_jump_air(u8 *actor) {
    Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), 0);
    *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
    if (*(s16 *)(actor + 0x46) >= 0) {
        if (actor[0x1DC] == 2) {
            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, (M2C_UNK *)&Player_pos, *(s16 *)(actor + 0x56), 0x10)) & 0xFFF;
        }
        actor[0xCA] &= 0xBF;
    }
}

/* Landing: when the animation ends, returns to walking. */
void Actor67_act_jump_land(void *actor) {
    if (M2C_FIELD(actor, s8 *, 0xA7) == -1) {
        M2C_FIELD(actor, s8 *, 0xAC) = 1;
        Obj_anim_set(actor, 1, 0);
        M2C_FIELD(actor, s16 *, 0x44) = 0x80;
        M2C_FIELD(actor, s8 *, 9) = 0;
        M2C_FIELD(actor, s8 *, 0xA) = 0;
        M2C_FIELD(actor, s8 *, 0xF) = 0;
        M2C_FIELD(actor, s8 *, 0x385) = 0x78;
        M2C_FIELD(actor, s8 *, 0x384) = 0;
        M2C_FIELD(actor, u8 *, 0xCA) = (u8) (M2C_FIELD(actor, u8 *, 0xCA) & 0xFC);
    }
}

RODATA_FILE(04);
/* Action 6: knocked back or flinching. Variant 2 fades its colour in while it runs. Stage
   0 slides it backwards and stage 1 forwards, both falling; on landing it plays the
   landing animation (stage 2), then gets up (stage 3), and when that ends it goes back to
   action 0, or to action 8 if it is variant 2 and bit 0x10 of byte 0xCA is set. Stage 4 is
   the flinch: it turns toward the player until the end. The stage reset is written in both
   arms because the original keeps it ahead of the stores that follow the join; one copy
   after the join is scheduled in among them. The angle sum is its own statement because
   the original loads the angle signed there and unsigned in the next case. */
void Actor67_act_hurt(Actor_8010CDEC *actor) {
    State_8010CDEC *state = &actor->state;
    Body_8010CDEC *body = &actor->body;
    s32 ground;
    s8 red;
    s32 angle;

    if (actor->kind == 2) {
        actor->colour = (actor->red & 0x1F) | ((actor->green & 0x1F) << 5) | ((actor->blue & 0x1F) << 10);
        actor->blue++;
        actor->colour |= 0x8000;
        if (actor->blue >= 0x10) {
            actor->colour &= 0x7FFF;
            actor->blue = 0x10;
            red = actor->red;
            if (red != 0x10) {
                actor->red = red + 4;
                actor->green += 4;
            }
        }
    }
    switch (actor->stage) {
    case 0:
        angle = actor->angle + 0x800;
        Vec_move_by_heading(&actor->pos, &actor->fixed, angle & 0xFFF, actor->speed, actor->rise, 0);
        actor->rise += actor->fall;
        break;
    case 1:
        Vec_move_by_heading(&actor->pos, &actor->fixed, actor->angle & 0xFFF, actor->speed, actor->rise, 0);
        actor->rise += actor->fall;
        break;
    case 2:
        if (actor->animEnd == -1) {
            actor->action = 0xC;
            Obj_anim_set(actor, 0xC, 0);
            actor->stage = 3;
        }
        break;
    case 3:
    case 4:
        if (actor->animEnd == -1) {
            if (actor->kind == 2 && (body->touch.b.flags & 0x10)) {
                actor->routine = 8;
                actor->stage = 0;
            } else {
                actor->action = 1;
                Obj_anim_set(actor, 1, 0);
                actor->routine = 0;
                actor->stage = 0;
            }
            actor->speed = 0x80;
            actor->xF = 0;
            state->x3D = 0x78;
            state->x3C = 0;
            body->touch.b.flags = 0;
            actor->state.x4D = 0x20;
        }
        if (actor->stage == 4) {
            actor->angle = (actor->angle + Vec_turn_step(&actor->pos, &Player_pos, actor->angle, 0x80)) & 0xFFF;
        }
        break;
    }
    Obj_anim_step((UpdateActor *)actor);
    body->ground = Obj_map_collide((UpdateActor *)actor);
    ground = Obj_ground_height_get((u8 *)actor);
    if ((body->touch.word & 0x300000) == 0x100000 && ground == actor->pos.y) {
        if (actor->stage == 0) {
            actor->action = 9;
            Obj_anim_set(actor, 9, 0);
        } else {
            actor->action = 0xB;
            Obj_anim_set(actor, 0xB, 0);
        }
        actor->stage = 2;
        body->touch.b.flags |= 0x20;
    }
}

/* Action 7: death. A blast effect and thrown pickup pieces at the body, then
   mode 2 (free). With no free effect slot the pickup pieces are left out too. */
void Actor67_act_die(u8 *actor) {
    u8 *effect = (u8 *)Effect_alloc();

    if (effect != NULL) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 0x40;
        *(Vec10D0C0 *)(effect + 0x38) = *(Vec10D0C0 *)(actor + 0x180);
        Obj_drops_spawn(actor, actor + 0x180);
    }
    actor[8] = 2;
    actor[0] &= 0xFD;
}

extern s32 (*D_80114ED0[])();

/* Action 8 (variant 2): runs the step routine; after a delay it fades the
   colour away. */
void Actor67_act_fade_run(u8 *work) {
    s8 delay;

    D_80114ED0[work[0xA]]();
    delay = M2C_FIELD(work, s8 *, 0x387);
    if (delay == 0) {
        M2C_FIELD(work, s16 *, 0x15E) = (M2C_FIELD(work, s8 *, 0x64) & 0x1F) | ((M2C_FIELD(work, s8 *, 0x65) & 0x1F) << 5) | ((M2C_FIELD(work, s8 *, 0x66) & 0x1F) << 10);
        M2C_FIELD(work, s8 *, 0x64) -= 4;
        M2C_FIELD(work, s8 *, 0x65) -= 4;
        if (M2C_FIELD(work, s8 *, 0x64) < 0) {
            M2C_FIELD(work, s8 *, 0x64) = 0;
            M2C_FIELD(work, s8 *, 0x65) = 0;
            M2C_FIELD(work, s16 *, 0x15E) |= 0x8000;
        }
        if (M2C_FIELD(work, s16 *, 0x15E) & 0x8000) {
            if (--M2C_FIELD(work, s8 *, 0x66) < 0) {
                M2C_FIELD(work, s8 *, 0x66) = 0;
            }
        }
    } else {
        M2C_FIELD(work, s8 *, 0x387) = delay - 1;
        M2C_FIELD(work, s16 *, 0x15E) = 0x4210;
    }
}

/* Action 8 start: a random bit picks a side for a quarter turn. */
void Actor67_act_fade_run_start(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *tint = actor + 0x64;

    if (*(u16 *)(actor + 0x1DA) & 1) {
        actor[0xAC] = 0xD;
        Obj_anim_set(actor, 0xD, 0);
        actor[0xE] = 0;
        *(u16 *)(actor + 0x380) = *(u16 *)(actor + 0x56);
    } else {
        actor[0xAC] = 0xE;
        Obj_anim_set(actor, 0xE, 0);
        actor[0xE] = 1;
        *(u16 *)(actor + 0x380) = *(u16 *)(actor + 0x56);
    }
    actor[0xA] = 1;
    state[0x3F] = 1;
    tint[0] = 0x10;
    tint[1] = 0x10;
    tint[2] = 0x10;
}

/* The quarter turn (the same routine as in action 0), holding the fade back. */
void Actor67_act_fade_run_quarter(void *actor) {
    Actor67_quarter_turn(actor);
    M2C_FIELD(actor, s8 *, 0x387) = 1;
    M2C_FIELD(actor, s8 *, 0x64) = 0x10;
    M2C_FIELD(actor, s8 *, 0x65) = 0x10;
    M2C_FIELD(actor, s8 *, 0x66) = 0x10;
}

/* Starts running off and sets the delay before the fade. */
void Actor67_act_fade_run_go(void *actor) {
    M2C_FIELD(actor, s8 *, 0xAC) = 2;
    Obj_anim_set(actor, 2, 0);
    M2C_FIELD(actor, s8 *, 0xA) = 3;
    M2C_FIELD(actor, s16 *, 0x44) = 0x2d0;
    M2C_FIELD(actor, s16 *, 0x382) = 0x10;
    M2C_FIELD(actor, s8 *, 0x387) = 0xF;
    M2C_FIELD(actor, s8 *, 0x64) = 0x10;
    M2C_FIELD(actor, s8 *, 0x65) = 0x10;
    M2C_FIELD(actor, s8 *, 0x66) = 0x10;
}

/* Runs on. At a wall or far from the player it starts a turn to the opposite heading. */
void Actor67_act_fade_run_move(void *arg) {
    Actor_8010D3A4 *actor = arg;
    Work_8010D3A4 *work = (Work_8010D3A4 *)((u8 *)arg + 0x348);

    if ((actor->contact & 0xF00) || actor->distance > 0x480000) {
        work->goal = (actor->angle + 0x800) & 0xFFF;
        if (work->goal < actor->angle) {
            actor->action = 0xE;
        } else {
            actor->action = 0xD;
        }
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, actor->action, 0);
        actor->step = 4;
        work->goal = (actor->angle + 0x800) & 0xFFF;
    } else {
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, 0, 0);
    }
}

/* Turns toward the stored heading; on arrival returns to action 0, walking. */
void Actor67_act_fade_run_turn(u8 *actor) {
    s16 heading = *(s16 *) (actor + 0x56);
    s16 target = *(s16 *) (actor + 0x380);

    if (heading == target) {
        *(s16 *) (actor + 0x44) = 0x80;
        actor[9] = 0;
        actor[0xA] = 0;
        actor[0xF] = 0;
        actor[0x384] = 0;
        actor[0xAC] = 1;
        actor[0xCA] &= 0xFE;
        Obj_anim_set(actor, 1, 0);
    } else if (target < heading) {
        *(s16 *) (actor + 0x56) = heading - 0x80;
    } else {
        *(s16 *) (actor + 0x56) = heading + 0x80;
    }
    *(u16 *) (actor + 0x56) &= 0xFFF;
}

s32 Obj_map_collide(UpdateActor *);

/* The frame's movement outside actions 5 to 7: steps the animation and tests
   the map. A floor 0x10 or more lower starts action 5 from its first step, so it
   takes off upward before it falls; else it stays on the floor. */
void Actor67_ground_step(UpdateActor *actor) {
    s32 floorY;

    Obj_anim_step(actor);
    M2C_FIELD(actor, s32 *, 0xC4) = Obj_map_collide(actor);
    floorY = Obj_ground_height_get(&actor->flags);
    if ((floorY - actor->prevPos.y) >= 0x10) {
        actor->step = 5;
        actor->padA[0] = 0;
        actor->action = 6;
        Obj_anim_set(actor, 6, 0);
        return;
    }
    actor->pos.y = (s16) floorY;
    actor->fixed.y = floorY << 0x10;
}

/* Save the pose (position, fixed point, rotation), then run the routine at offset 8. */
typedef struct { s16 x, y, z, pad; } ActorVec16;
typedef struct { s32 x, y, z, pad; } ActorVec32;
extern void (*Shot01_mode_tbl[])();

/* Saves the last pose and runs the routine for mode byte 8 (the take-off, then the climb away).
 * No caller or table entry of this function was found. */
void Shot01_main(u8 *actor) {
    *(ActorVec16 *)(actor + 0x2C) = *(ActorVec16 *)(actor + 0x14);
    *(ActorVec32 *)(actor + 0x34) = *(ActorVec32 *)(actor + 0x1C);
    *(ActorVec16 *)(actor + 0x5C) = *(ActorVec16 *)(actor + 0x54);
    Shot01_mode_tbl[actor[8]](actor);
}

extern u8 Shot01_uv_tbl[], Shot01_uv2_tbl[];
s32 Obj_map_hit_check(void *);
void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

/* Picks sprite, radius, attack and lifetime from the option bits in byte 0xF, adds the first hit sphere,
   and goes straight to removal if the start is already in the map. */
void Shot01_init(Hazard *hazard) {
    hazard->flags |= 0x22;
    hazard->spin = 0;
    if (!(hazard->options & 1)) {
        hazard->u = 0x40;
        hazard->v = 0x80;
        if (!(hazard->options & 0x10)) {
            hazard->color = 0x2C808080;
        } else {
            hazard->color = 0x2C6060C0;
        }
        hazard->texture = 0x3D08000E;
    } else {
        if (!(hazard->options & 8)) {
            hazard->u = Shot01_uv_tbl[0];
            hazard->v = Shot01_uv_tbl[1];
        } else {
            hazard->u = Shot01_uv2_tbl[0];
            hazard->v = Shot01_uv2_tbl[1];
        }
        hazard->color = 0x2C808080;
        hazard->texture = 0x3D48000E;
    }
    hazard->drawX = hazard->pos.x;
    hazard->drawY = hazard->pos.y;
    hazard->drawZ = hazard->pos.z;
    if (!(hazard->options & 2)) {
        hazard->radius = 0x20;
        if (!(hazard->options & 0x10)) {
            hazard->power = 4;
        } else {
            hazard->power = 0x20;
        }
    } else {
        hazard->radius = 0x10;
        hazard->power = 8;
    }
    if (hazard->options & 0x20) {
        hazard->lifetime = 75;
    } else {
        hazard->lifetime = 240;
    }
    hazard->x10 = 0;
    hazard->x78 = 0;
    hazard->hit = 0;
    Hit_sphere_add(&hazard->pos, hazard->radius, 0, 0xA000, hazard->x1, &hazard->hit,
                  hazard->power | 0x8000000, 0, 0x80);
    if (Obj_map_hit_check(hazard)) {
        hazard->routine = 2;
    } else {
        hazard->routine++;
    }
}

void Shadow_queue_pos(void *, s32, s32, s32);
void Map_break_hit(s32, s32);
extern u8 D_80114EE5[], D_80114EF1[];
/* Moves the thrown shot by its speed and acceleration, turning it or cycling six frames. Frees it when its time ends
   or it reaches height 0; a hit or the map sends it to removal, and unless byte 0xF has 0x4 the block is damaged.
   After the free it still goes on to the hit tests. */
void Shot01_play(u8 *actor) {
    s32 frame;
    s32 hit;

    M2C_FIELD(actor, u8 *, 0xB)--;
    if (!(M2C_FIELD(actor, u8 *, 0xF) & 1)) {
        M2C_FIELD(actor, u16 *, 0x9A) = (M2C_FIELD(actor, u16 *, 0x9A) + 8) & 0x3F;
    } else {
        frame = (0xF0 - M2C_FIELD(actor, u8 *, 0xB)) % 6;
        if (!(M2C_FIELD(actor, u8 *, 0xF) & 8)) {
            M2C_FIELD(actor, u8 *, 0x96) = Shot01_uv_tbl[frame * 2];
            M2C_FIELD(actor, u8 *, 0x97) = D_80114EE5[frame * 2];
        } else {
            M2C_FIELD(actor, u8 *, 0x96) = Shot01_uv2_tbl[frame * 2];
            M2C_FIELD(actor, u8 *, 0x97) = D_80114EF1[frame * 2];
        }
        M2C_FIELD(actor, s32 *, 0x8C) = 0x2C808080;
        Shadow_queue_pos(actor + 0x14, 0x30, 0x200, 0);
    }
    if ((M2C_FIELD(actor, u8 *, 0xB) != 0) && (M2C_FIELD(actor, s16 *, 0x16) < 0)) {
        M2C_FIELD(actor, u16 *, 0x44) += M2C_FIELD(actor, u16 *, 0x4C);
        M2C_FIELD(actor, u16 *, 0x46) += M2C_FIELD(actor, u16 *, 0x4E);
        M2C_FIELD(actor, u16 *, 0x48) += M2C_FIELD(actor, u16 *, 0x50);
        M2C_FIELD(actor, s32 *, 0x1C) += M2C_FIELD(actor, s16 *, 0x44) << 8;
        M2C_FIELD(actor, s32 *, 0x20) += M2C_FIELD(actor, s16 *, 0x46) << 8;
        M2C_FIELD(actor, s32 *, 0x24) += M2C_FIELD(actor, s16 *, 0x48) << 8;
        Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
        M2C_FIELD(actor, u16 *, 0x90) = M2C_FIELD(actor, u16 *, 0x14);
        M2C_FIELD(actor, u16 *, 0x92) = M2C_FIELD(actor, u16 *, 0x16);
        M2C_FIELD(actor, u16 *, 0x94) = M2C_FIELD(actor, u16 *, 0x18);
    } else {
        M2C_FIELD(actor, u8 *, 0) = 0;
        Shot_free(actor);
    }
    if (M2C_FIELD(actor, s32 *, 0xBC) & 0x02000000) {
        M2C_FIELD(actor, s32 *, 0xBC) = 0;
        M2C_FIELD(actor, u8 *, 8)++;
    } else {
        Hit_sphere_add(actor + 0x14, M2C_FIELD(actor, u16 *, 0x98), 0, 0xA000, M2C_FIELD(actor, u8 *, 1),
                      (s32 *) (actor + 0xBC), M2C_FIELD(actor, s8 *, 0xE) | 0x08000000, 0, 0x80);
        M2C_FIELD(actor, s32 *, 0xBC) = 0;
        hit = Obj_map_hit_check(actor);
        if (hit != 0) {
            M2C_FIELD(actor, u8 *, 8)++;
        }
        if (!(M2C_FIELD(actor, u8 *, 0xF) & 4)) {
            Map_break_hit(hit, 0x28);
        }
    }
}

void *Effect_alloc(void);
void Shot_free(void *work);
void Shot01_blast_set(u8 *work, u8 *spawned);
void Shot01_puff_set(u8 *work, u8 *spawned);

/* Leaves an effect where the shot ends, a blast if byte 0xF has 0x1 and else a puff, and frees the shot. */
void Shot01_free(u8 *work) {
    u8 *effect = Effect_alloc();

    if (effect != 0) {
        if (work[0xF] & 1) {
            Shot01_blast_set(work, effect);
        } else {
            Shot01_puff_set(work, effect);
        }
    }
    work[0] = 0;
    Shot_free(work);
}

typedef struct EFFECT_REQ {
    u8      x0;                  /* 0x000 effect kind */
    u8      pad1;
    u8      x2;                  /* 0x002 sub-kind / flags */
    u8      x3;                  /* 0x003 parameter */
    u8      pad4[0x1C - 0x4];
    s16     x1C;                 /* 0x01C X */
    s16     x1E;                 /* 0x01E Y (-1 = use default) */
    s16     x20;                 /* 0x020 Z */
    u8      pad22[0x38 - 0x22];
    PosXYZ  pos;                 /* 0x038 */
} EFFECT_REQ;
/* Fills an allocated effect as a blast (kind 0x80, variant 0x42) at the shot. */
void Shot01_blast_set(u8 * arg0_, u8 * arg1_) {
    WORK * shot = (WORK *)arg0_;
    EFFECT_REQ * effect = (EFFECT_REQ *)arg1_;
    effect->x0 = 7;
    effect->x2 = 0x80;
    effect->x3 = 0x42;
    effect->pos = shot->pos;
}

/* Fills an allocated effect as a puff (kind 0x83) at height -1 under the shot. */
void Shot01_puff_set(u8 * arg0_, u8 * arg1_) {
    WORK * shot = (WORK *)arg0_;
    EFFECT_REQ * effect = (EFFECT_REQ *)arg1_;
    effect->x0 = 3;
    effect->x2 = 0x83;
    effect->x3 = 0;
    /* Field order (x1C then x1E) is load-bearing even though the target STORES
     * x1E first -- the scheduler does that swap; source order decides which
     * register the lhu gets. See LESSONS. */
    effect->x1C = shot->pos.x;
    effect->x1E = -1;
    effect->x20 = shot->pos.z;
}

/* Entry: runs the mode routine. */
void Shot09_main(u8 *obj) {
    Shot09_mode_tbl[obj[0x8]](obj);
}

extern u8 Player_work[];
s32 Obj_distance(void *, void *);
typedef struct { u8 b[8]; } Bytes8_80113A3C;
typedef struct { s32 w[4]; } Words4_80113A3C;

/* First frame of the shot: sets up its picture and takes its motion from the
   variant. 0 and 3 fly along the given heading (mode 1) with the height speed
   aimed at a point of the player; 3 is larger, red and has a higher attack value.
   1 flies forward at a fixed speed (mode 2); 2 takes its speed from the script
   byte (mode 3). Freed at once if it starts inside the map. Plays a sound. */
void Shot09_init(u8 *shot) {
    u8 *player = Player_work;

    *(s32 *)(shot + 0x88) = 0x3D08000E;
    *(s32 *)(shot + 0x8C) = 0x2C808080;
    *(s32 *)(shot + 0x10) = 0;
    *(s32 *)(shot + 0x78) = 0;
    shot[0] |= 0x22;
    *(s16 *)(shot + 0x90) = *(s16 *)(shot + 0x14) = *(s32 *)(shot + 0x1C) >> 16;
    *(s16 *)(shot + 0x92) = *(s16 *)(shot + 0x16) = *(s32 *)(shot + 0x20) >> 16;
    *(s16 *)(shot + 0x94) = *(s16 *)(shot + 0x18) = *(s32 *)(shot + 0x24) >> 16;
    *(Words4_80113A3C *)(shot + 0x34) = *(Words4_80113A3C *)(shot + 0x1C);
    *(Bytes8_80113A3C *)(shot + 0x2C) = *(Bytes8_80113A3C *)(shot + 0x14);
    shot[0x96] = 0xE0;
    shot[0x97] = 0x20;
    *(s16 *)(shot + 0x98) = 0x20;
    shot[0xD] = 0x14;
    *(s16 *)(shot + 0x9A) = 0;
    switch (shot[3]) {
    case 3:
        *(s16 *)(shot + 0x98) = 0x30;
        *(s32 *)(shot + 0x8C) = 0x2C8080FF;
        shot[0xD] = 0x28;
    case 0:
        shot[8] = 1;
        shot[9] = 0;
        shot[0xA] = 0;
        shot[0xB] = 0x78;
        shot[0xE] = 0;
        *(s16 *)(shot + 0x44) = (u32)(-rsin(*(s16 *)(shot + 0x64)) * 9) >> 10;
        *(s16 *)(shot + 0x46) = (*(s16 *)(player + 0x3EA) - *(s16 *)(shot + 0x16)) / ((Obj_distance(shot, player) + 0x24) / 36);
        *(s16 *)(shot + 0x48) = (u32)(-rcos(*(s16 *)(shot + 0x64)) * 9) >> 10;
        *(s16 *)(shot + 0x4C) = 0;
        *(s16 *)(shot + 0x4E) = 0;
        *(s16 *)(shot + 0x50) = 0;
        break;
    case 1:
        shot[8] = 2;
        shot[0xB] = 0x3C;
        shot[9] = 0;
        shot[0xA] = 0;
        shot[0xE] = 0;
        *(s16 *)(shot + 0x44) = 0x200;
        *(s16 *)(shot + 0x46) = 0;
        *(s16 *)(shot + 0x48) = 0;
        *(s16 *)(shot + 0x4C) = 0;
        *(s16 *)(shot + 0x4E) = 0;
        *(s16 *)(shot + 0x50) = 0;
        *(s16 *)(shot + 0x54) = 0;
        *(s16 *)(shot + 0x58) = 0;
        *(s16 *)(shot + 0x56) = *(u16 *)(shot + 0x64);
        break;
    case 2:
        shot[8] = 3;
        shot[0xB] = 0x3C;
        shot[9] = 0;
        shot[0xA] = 0;
        shot[0xE] = 0;
        *(s16 *)(shot + 0x46) = 0;
        *(s16 *)(shot + 0x48) = 0;
        *(s16 *)(shot + 0x4C) = 0;
        *(s16 *)(shot + 0x4E) = 0;
        *(s16 *)(shot + 0x50) = 0;
        *(s16 *)(shot + 0x54) = 0;
        *(s16 *)(shot + 0x58) = 0;
        *(s16 *)(shot + 0x44) = *(s8 *)(shot + 0xC) << 4;
        *(s16 *)(shot + 0x56) = *(u16 *)(shot + 0x64);
        break;
    }
    if (Obj_map_hit_check(shot)) {
        Shot_free(shot);
    }
    *(s32 *)(shot + 0x9C) = 0;
    Sound_call2(0x1AF, shot + 0x14);
}

extern u8 D_80114F1C[];
void Vec_fixed_to_short();

typedef struct { s16 x, y, z; } Point_8011FFAC;
typedef struct { s16 x, y, z, pad; } Vec16_8011FFAC;
typedef struct { s32 x, y, z, pad; } Vec32_8011FFAC;

typedef struct {
    u8 state, x1, kind, sub;
    u8 pad4[8];
    u8 xC;
    u8 padD[0xF];
    s16 x, y, z;
} Trail_8011FFAC;

typedef struct {
    u8 flags, slot;
    u8 pad2[6];
    u8 state, x9, stage, life;
    u8 padC;
    s8 team, trailWait;
    u8 padF[5];
    Vec16_8011FFAC pos;
    Vec32_8011FFAC fixed;
    Vec16_8011FFAC prevPos;
    Vec32_8011FFAC prevFixed;
    s16 speedX, speedY, speedZ;
    u8 pad4A[2];
    s16 pushX;
    u8 pad4E[2];
    s16 pushZ;
    u8 pad52[0x90 - 0x52];
    Point_8011FFAC last;
    u8 frameU, frameV;
    u16 size;
    u16 spin;
    s32 hit;
} Shot_8011FFAC;

/* Mode 1: a shot flying at a fixed velocity, with a second x and z term added.
   Each frame it steps its four-frame picture and moves, and every second frame
   leaves a trail effect where it was a frame before. It is freed when its life
   runs out. On entering the map or touching the player it goes to mode 4;
   otherwise it adds its attack as a hit sphere. */
void Shot09_play(Shot_8011FFAC *shot) {
    Trail_8011FFAC *trail;
    s32 stage, next;

    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    if (--shot->life == 0) {
        ((void (*)(void *))Shot_free)(shot);
    } else {
        stage = shot->stage;
        if (stage == 6) {
            next = 0;
        } else {
            next = stage + 2;
        }
        shot->stage = next;
        shot->frameU = ((u8 *)&D_80114F1C)[shot->stage];
        shot->frameV = ((u8 *)&D_80114F1C)[shot->stage + 1];
        shot->spin = (shot->spin + 8) & 0x3F;
        shot->fixed.x += (shot->speedX + shot->pushX) << 16;
        shot->fixed.y += shot->speedY << 16;
        shot->fixed.z += (shot->speedZ + shot->pushZ) << 16;
        ((void (*)(void *, void *))Vec_fixed_to_short)(&shot->fixed, &shot->pos);
        if (shot->trailWait == 0 || --shot->trailWait == 0) {
            trail = ((Trail_8011FFAC *(*)(void))Effect_alloc)();
            if (trail != 0) {
                trail->state = 1;
                trail->kind = 0xF;
                trail->sub = 4;
                trail->xC = 0;
                trail->x = shot->last.x;
                trail->y = shot->last.y;
                trail->z = shot->last.z;
                shot->trailWait = 2;
            }
        }
        shot->last.x = shot->pos.x;
        shot->last.y = shot->pos.y;
        shot->last.z = shot->pos.z;
    }
    if (((s32 (*)(void *))Obj_map_hit_check)(shot) != 0 || (shot->hit & 0x2000000)) {
        shot->state = 4;
        shot->frameU = 0;
        shot->frameV = 0x40;
    } else if (shot->flags & 1) {
        ((void (*)(void *, s32, s32, s32, s32, s32 *, s32, s32, s32))Hit_sphere_add)(
            &shot->pos, shot->size + 0x10, 0, 0xA000, shot->slot, &shot->hit, shot->team | 0x08000000, 0, 0x80);
    }
    shot->hit = 0;
}

extern u8 D_80114F1C[];
void Obj_move_by_heading(void *, s32, s32, s32);

/* A flying shot whose three speeds are taken relative to its heading. Each frame
   it steps its four-frame picture and moves, and every second frame leaves a
   trail effect where it was a frame before. It is freed when its life runs out.
   On entering the map or touching the player it goes to mode 4; otherwise it adds
   its attack as a hit sphere. */
void Shot09_mode2(Projectile *shot) {
    TrailEffect *trail;
    s32 frame;
    u8 next;

    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    if (--shot->lifetime == 0) {
        Shot_free(shot);
    } else {
        frame = shot->frame;
        next = frame == 6 ? 0 : frame + 2;
        shot->frame = next;
        shot->u = D_80114F1C[shot->frame];
        shot->v = D_80114F1C[shot->frame + 1];
        shot->spin = (shot->spin + 8) & 0x3F;
        Obj_move_by_heading(shot, shot->speedX, shot->speedY, shot->speedZ);
        if (shot->trailTimer == 0 || --shot->trailTimer == 0) {
            trail = Effect_alloc();
            if (trail) {
                trail->flags = 1;
                trail->type = 15;
                trail->kind = 4;
                trail->variant = 0;
                trail->x = shot->trailX;
                trail->y = shot->trailY;
                trail->z = shot->trailZ;
                shot->trailTimer = 2;
            }
        }
        shot->trailX = shot->pos.x;
        shot->trailY = shot->pos.y;
        shot->trailZ = shot->pos.z;
    }
    if (Obj_map_hit_check(shot) || (shot->hit & 0x2000000)) {
        shot->routine = 4;
        shot->u = 0;
        shot->v = 0x40;
    } else if (shot->flags & 1) {
        Hit_sphere_add(&shot->pos, shot->radius + 0x10, 0, 0xA000, shot->x1, &shot->hit,
                      shot->power | 0x8000000, 0, 0x80);
    }
    shot->hit = 0;
}

extern u8 D_80114F1C[];

/* A flying shot whose three speeds are taken relative to its heading. Each frame
   it steps its four-frame picture and moves, and every second frame leaves a
   trail effect where it was a frame before. It is freed when its life runs out.
   On entering the map or touching the player it goes to mode 4; otherwise it adds
   its attack as a hit sphere. */
void Shot09_mode3(Projectile *shot) {
    TrailEffect *trail;
    s32 frame;
    u8 next;

    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    if (--shot->lifetime == 0) {
        Shot_free(shot);
    } else {
        frame = shot->frame;
        next = frame == 6 ? 0 : frame + 2;
        shot->frame = next;
        shot->u = D_80114F1C[shot->frame];
        shot->v = D_80114F1C[shot->frame + 1];
        shot->spin = (shot->spin + 8) & 0x3F;
        Obj_move_by_heading(shot, shot->speedX, shot->speedY, shot->speedZ);
        if (shot->trailTimer == 0 || --shot->trailTimer == 0) {
            trail = Effect_alloc();
            if (trail) {
                trail->flags = 1;
                trail->type = 15;
                trail->kind = 4;
                trail->variant = 0;
                trail->x = shot->trailX;
                trail->y = shot->trailY;
                trail->z = shot->trailZ;
                shot->trailTimer = 2;
            }
        }
        shot->trailX = shot->pos.x;
        shot->trailY = shot->pos.y;
        shot->trailZ = shot->pos.z;
    }
    if (Obj_map_hit_check(shot) || (shot->hit & 0x2000000)) {
        shot->routine = 4;
        shot->u = 0;
        shot->v = 0x40;
    } else if (shot->flags & 1) {
        Hit_sphere_add(&shot->pos, shot->radius + 0x10, 0, 0xA000, shot->x1, &shot->hit,
                      shot->power | 0x8000000, 0, 0x80);
    }
    shot->hit = 0;
}

/* Gives the shot slot back. */
void Shot09_mode4(void) {
    ((void (*)())Shot_free)();
}

/* Entry: runs the mode routine. */
void Small_obj00_main(u8 *obj) {
    Small_obj00_mode_tbl[obj[0x8]](obj);
}

RODATA_FILE(05);
extern s32 *Small_obj00_zone_tbl[];
extern s8 Small_obj00_watch_list;
extern u8 D_8011A6D9;
s32 Sce_flag_off(s32);

/* This file declares the area number as a 16-bit value. Here it is read as a signed byte
   through its address, which is how the original holds that address in a register. */
typedef struct {
    s8 number;
} AreaByte78B4;

/* Set-up of the object that follows the player across the map's zones: takes the zone list of this stage
   and area, sets "no zone yet", empties the watch list, clears one story flag picked by the stage number
   (its use is unknown), then runs the play routine at once. */
void Small_obj00_init(u8 *watcher) {
    watcher[0] = 1;
    M2C_FIELD(watcher, s8 *, 0x1D) = -1;
    M2C_FIELD(watcher, s8 *, 0x1C) = -1;
    M2C_FIELD(watcher, s32 *, 0x14) = Small_obj00_zone_tbl[((AreaByte78B4 *)&Game_stage_no)->number][Game_area_no];
    M2C_FIELD(watcher, s32 *, 0x18) = 0;
    Small_obj00_watch_list = -1;
    D_8011A6D9 = 0xFF;
    switch (((AreaByte78B4 *)&Game_stage_no)->number) {
    case 0:
        Sce_flag_off(0x630);
        break;
    case 9:
        Sce_flag_off(0x610);
        break;
    case 14:
        Sce_flag_off(0x610);
        break;
    case 19:
        Sce_flag_off(0x620);
        break;
    case 20:
        Sce_flag_off(0x609);
        break;
    case 26:
        Sce_flag_off(0x605);
        break;
    case 29:
        Sce_flag_off(0x604);
        break;
    }
    watcher[8] = 1;
    Small_obj00_play(watcher);
}

extern s32 Shot_live_bits, Actor_live_bits, Small_obj_live_bits, Big_actor_live_bits;
extern u16 Player_pos_z;
extern s32 D_8011A6C8, D_8011A6CC, D_8011A6D0, D_8011A6D4;

/* What an area switches on when a watched object is gone: one record per object. */
typedef struct {
    u8 pad0[0x14];
    s32 flag;
} AreaEvent_801179AC;

/* One rectangle of the map, in grid squares. The list ends at start == -1. */
typedef struct {
    s16 start;
    s16 id;
    s8 left, top;
    u8 width, height;
    AreaEvent_801179AC *events;
} MapArea_801179AC;

/* A watched object and the event record that belongs to it. The list ends at object == 0xFF. */
typedef struct {
    s8 event;
    u8 object;
} WatchedObject_801179AC;

typedef void (*AreaHandler_801179AC)(u8 *);

#define WATCHED_801179AC ((WatchedObject_801179AC *)&Small_obj00_watch_list)

/* Looks the watched object up and works out whether it has gone since the last
   look: `m` keeps the bits that were set then and are clear now, `n` is the
   object's bit number.
   The original worked on a few reused variables, one step per statement, and
   used one variable first for the earlier bits and then for the object. Each
   of those shows in the registers: written as one expression, or with a
   variable of its own for each value, the object pointer is copied out of v0
   too early and `m` and `n` land in other registers. */
#define LOOK_UP_801179AC(now, before) \
    found = ((u8 *(*)(u8))Obj_work_get)(watch->object); \
    m = (now); \
    obj = (u8 *)(before); \
    m ^= (u32)obj; \
    m &= (u32)obj; \
    n = watch->object; \
    n &= 0x1F; \
    obj = found

/* The same test where the object itself is not needed. */
#define GONE_801179AC(now, before) \
    m = ((now) ^ (before)) & (before); \
    n = watch->object & 0x1F

#define SWITCH_ON_801179AC() Sce_flag_on(area->events[watch->event].flag)

/* Follows the player across the zones (rectangles of 512-unit grid squares) of the area's zone list.
   When the player is inside a zone other than the current one: each watched object that has gone since the
   last frame gets its event's story flag set, every other watched object is put in mode 2 and run (which
   removes it; this includes one that went earlier, as the list is not shortened), the zone is noted and this
   object goes to mode 2, which creates the new zone's objects. For the current zone only the flags of the
   gone objects are set. Ends by remembering which pool slots are in use, for the next comparison. */
void Small_obj00_play(u8 *watcher) {
    u8 *work = watcher + 0x14;
    MapArea_801179AC *area;
    WatchedObject_801179AC *watch;
    s32 n; /* the player's column first, a bit number later: one variable in the original */
    u32 m;
    u8 *found;
    s32 row;
    u8 *obj;

    for (area = *(MapArea_801179AC **)(watcher + 0x14); area->start != -1; area++) {
        if (area->id != (s8)work[8]) {
            n = ((s16)*(u16 *)&Player_pos >> 9) - area->left;
            row = ((s16)*(u16 *)&Player_pos_z >> 9) - area->top;
            if ((u32)n < area->width && (u32)row < area->height) {
                if ((s8)work[8] != -1) {
                    for (watch = WATCHED_801179AC; watch->object != 0xFF; watch++) {
                        switch (Obj_class_from_id(watch->object)) {
                        case 0x20:
                            LOOK_UP_801179AC(Actor_live_bits, D_8011A6CC);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_801179AC();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_801179AC ***)0x1F800058)[obj[2]][obj[4]](obj);
                            }
                            break;
                        case 0x40:
                            LOOK_UP_801179AC(Big_actor_live_bits, D_8011A6C8);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_801179AC();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_801179AC ***)0x1F80005C)[obj[2]][obj[4]](obj);
                            }
                            break;
                        case 0x60:
                            LOOK_UP_801179AC(Shot_live_bits, D_8011A6D0);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_801179AC();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_801179AC **)0x1F800060)[obj[2]](obj);
                            }
                            break;
                        case 0xE0:
                            LOOK_UP_801179AC(Small_obj_live_bits, D_8011A6D4);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_801179AC();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_801179AC **)0x1F80006C)[obj[2]](obj);
                            }
                            break;
                        }
                    }
                }
                *(MapArea_801179AC **)(work + 4) = area;
                watcher[8] = 2;
            }
        } else {
            for (watch = WATCHED_801179AC; watch->object != 0xFF; watch++) {
                switch (Obj_class_from_id(watch->object)) {
                case 0x20:
                    GONE_801179AC(Actor_live_bits, D_8011A6CC);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_801179AC();
                    }
                    break;
                case 0x40:
                    GONE_801179AC(Big_actor_live_bits, D_8011A6C8);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_801179AC();
                    }
                    break;
                case 0x60:
                    GONE_801179AC(Shot_live_bits, D_8011A6D0);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_801179AC();
                    }
                    break;
                case 0xE0:
                    GONE_801179AC(Small_obj_live_bits, D_8011A6D4);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_801179AC();
                    }
                    break;
                }
            }
        }
    }
    D_8011A6CC = Actor_live_bits;
    D_8011A6C8 = Big_actor_live_bits;
    D_8011A6D0 = Shot_live_bits;
    D_8011A6D4 = Small_obj_live_bits;
}

u8 *Actor_alloc();
u8 *Big_actor_alloc();
u8 *Small_obj_alloc();

/* One thing an area creates when the player walks in. The list ends at id == -1. */
typedef struct {
    u8 id;
    u8 kind;
    u8 x2, x3, x4, x5, x6;
    u8 turn;
    s32 x8;
    ActorVector pos;
    s32 flag; /* the thing is not created once this scenario flag is set */
} AreaSpawn_80111CD0;

typedef struct {
    s16 start;
    s16 id;
    s8 left, top;
    u8 width, height;
    AreaSpawn_80111CD0 *spawns;
} MapArea_80111CD0;

typedef struct {
    s8 event;
    u8 object;
} WatchedObject_80111CD0;

#define BYTES_80111CD0 ((u8 *)obj)

/* Puts the new object where its record says, standing still and facing its turn. */
#define PLACE_80111CD0() \
    obj->fixed.x = obj->prevFixed.x = spawn->pos.x << 16; \
    obj->fixed.y = obj->prevFixed.y = spawn->pos.y << 16; \
    obj->fixed.z = obj->prevFixed.z = spawn->pos.z << 16; \
    obj->pos = obj->prevPos = spawn->pos; \
    obj->rot.x = obj->prevRot.x = 0; \
    obj->rot.y = obj->prevRot.y = spawn->turn << 4; \
    obj->rot.z = obj->prevRot.z = 0

/* Adds the new object to the watched list, with the number of its record. */
#define LIST_80111CD0() \
    watch->object = BYTES_80111CD0[1]; \
    watch->event = i; \
    watch++

/* Creates the things on the entered zone's list whose story flag is not set (actors, big
   actors, shots, small objects), notes each on the watched list, and goes back to mode 1. */
void Small_obj00_zone_spawn(u8 *self) {
    u8 *self_bytes = self + 0x14;
    s32 i = 0;
    MapArea_80111CD0 *area = *(MapArea_80111CD0 **)(self + 0x18);
    WatchedObject_80111CD0 *watch = (WatchedObject_80111CD0 *)&Small_obj00_watch_list;
    AreaSpawn_80111CD0 *spawn;
    UpdateActor *obj;

    for (spawn = area->spawns; (s8)spawn->id != -1; spawn++, i++) {
        if (Sce_flag_test(spawn->flag) == 0) {
            switch (spawn->kind) {
            case 0x20:
                obj = (UpdateActor *)Actor_alloc();
                if (obj != NULL) {
                    BYTES_80111CD0[0] = spawn->id;
                    BYTES_80111CD0[2] = spawn->x2;
                    BYTES_80111CD0[3] = spawn->x3;
                    BYTES_80111CD0[4] = spawn->x4;
                    BYTES_80111CD0[5] = spawn->x5;
                    *(s32 *)(BYTES_80111CD0 + 0xC) = spawn->x8;
                    PLACE_80111CD0();
                    LIST_80111CD0();
                }
                break;
            case 0x40:
                obj = (UpdateActor *)Big_actor_alloc();
                if (obj != NULL) {
                    BYTES_80111CD0[0] = spawn->id;
                    BYTES_80111CD0[2] = spawn->x2;
                    BYTES_80111CD0[3] = spawn->x3;
                    BYTES_80111CD0[4] = spawn->x4;
                    BYTES_80111CD0[5] = spawn->x5;
                    *(s32 *)(BYTES_80111CD0 + 0xC) = spawn->x8;
                    PLACE_80111CD0();
                    LIST_80111CD0();
                }
                break;
            case 0x60:
                obj = (UpdateActor *)Shot_alloc();
                if (obj != NULL) {
                    BYTES_80111CD0[0] = spawn->id;
                    BYTES_80111CD0[2] = spawn->x2;
                    BYTES_80111CD0[3] = spawn->x3;
                    *(s32 *)(BYTES_80111CD0 + 0xC) = spawn->x8;
                    PLACE_80111CD0();
                    LIST_80111CD0();
                }
                break;
            case 0xE0:
                obj = (UpdateActor *)Small_obj_alloc();
                if (obj != NULL) {
                    BYTES_80111CD0[0] = spawn->id;
                    BYTES_80111CD0[2] = spawn->x2;
                    BYTES_80111CD0[3] = spawn->x3;
                    *(s32 *)(BYTES_80111CD0 + 0xC) = spawn->x8;
                    *(ActorVector *)(BYTES_80111CD0 + 0x38) = spawn->pos;
                    *(s16 *)(BYTES_80111CD0 + 0x1C) = spawn->pos.x;
                    *(s16 *)(BYTES_80111CD0 + 0x1E) = spawn->pos.y;
                    *(s16 *)(BYTES_80111CD0 + 0x20) = spawn->pos.z;
                    LIST_80111CD0();
                }
                break;
            }
        }
    }
    watch->event = -1;
    watch->object = 0xFF;
    self_bytes[8] = area->id;
    self_bytes[9] = area->start;
    self[8] = 1;
}

M2C_UNK Small_obj_free();
void Small_obj34_doors_spawn(u8 *);

/* Small object 0x34. Variant 0xFF makes the door halves of the area and frees itself. Any
   other variant is a door half: shown from its first frame, with one of two colour words
   picked by the player's heading. */
void Small_obj34_main(u8 *actor) {
    if (actor[3] == 0xFF) {
        Small_obj34_doors_spawn(actor);
        Small_obj_free(actor);
    } else {
        if (actor[8] == 0) {
            actor[0] |= 2;
            actor[8]++;
        }
        if ((u32)(*(u16 *)&Player_heading - 0x3AC) >= 0x8A9) {
            *(s32 *)(actor + 0x40) = 0x02404040;
        } else {
            *(s32 *)(actor + 0x40) = 0x808080;
        }
    }
}

#include "stage_prop_pair_801113a4.h"

#define SCRATCH_801113A4 ((AreaScratch_801113A4 *)0x1F800040)

/* Looks up the current stage and area in the door list. At every map block of the area
   whose model is on it, makes two small objects of kind 0x34 (the door halves) beside the
   block, numbering each pair from Game_door_count. */
void Small_obj34_doors_spawn(u8 *unused) {
    extern PropList_801113A4 Small_obj34_door_list_tbl[];
    extern Offset_801113A4 D_80114FF0[];
    extern u8 Game_door_count;
    extern s16 D_8015C002[][6];
    extern s16 D_8015C004[][6];
    extern s32 Model_find(s32);
    extern void RotMatrixY(s32, void *);
    extern SlotEntry_801113A4 Map_block_models[];
    Vec16_801113A4 pos;
    s32 i, n, x, cell;
    s32 left, right, top, bottom;
    s32 y, group, model;
    s32 found = 0;
    Prop_801113A4 *props = Small_obj34_door_list_tbl[0].props;
    Object_801113A4 *object;

    for (i = 0; Small_obj34_door_list_tbl[i].area != 0xFF; i++) {
        if (((s8 *)&Game_stage_no)[0] == Small_obj34_door_list_tbl[i].area && ((s8 *)&Game_stage_no)[1] == Small_obj34_door_list_tbl[i].room) {
            props = Small_obj34_door_list_tbl[i].props;
            found = 1;
            break;
        }
    }
    if (found) {
        group = *(u8 *)&Game_door_count;
        left = SCRATCH_801113A4->u0;
        right = SCRATCH_801113A4->u1;
        top = SCRATCH_801113A4->v0;
        bottom = SCRATCH_801113A4->v1;
        for (y = top; y < bottom; y++) {
            for (x = left; x < right; x++) {
                cell = (SCRATCH_801113A4->cells + (x - left))[(y - top) * SCRATCH_801113A4->width];
                if (cell > 0) {
                    model = *((s32 *)Map_block_models[cell].value);
                    n = 0;
                    do {
                        if (props[n].model == model) {
                            for (i = 0; i < 2; i++) {
                                object = ((Object_801113A4 *(*)(void))Small_obj_alloc)();
                                if (object != NULL) {
                                    object->kind = 5;
                                    object->routine = 0x34;
                                    object->stage = props[n].parts[i] >> 4;
                                    ((void (*)(void *, void *))Obj_model_set)(object, &object->stage);
                                    object->side = props[n].parts[i] & 0xF;
                                    object->group = group;
                                    pos = *(Vec16_801113A4 *)(0x8015C000 + cell * 12);
                                    object->x = (((Vec16_801113A4 *)(0x8015C000 + cell * 12))->x + props[n].x) + D_80114FF0[object->side].x;
                                    object->z = D_80114FF0[object->side].z + (D_8015C004[cell][0] + props[n].z);
                                    object->y = D_8015C002[cell][0] + props[n].y;
                                    object->matrix[0] = 0x1000;
                                    object->matrix[1] = 0;
                                    object->matrix[2] = 0x1000;
                                    object->matrix[3] = 0;
                                    object->matrix[4] = 0x1000;
                                    ((void (*)(s32, void *))RotMatrixY)(object->side << 10, object->matrix);
                                    object->cell = cell;
                                    object->model = ((s32 *)Map_block_models[cell].value);
                                    object->image = ((s32 (*)(s32))Model_find)(props[n].image);
                                }
                            }
                            group++;
                            ((Count_801113A4 *)&Game_door_count)->value++;
                        }
                        n++;
                    } while (props[n].image != 0);
                }
            }
        }
    }
}

#undef SCRATCH_801113A4

extern void (*Small_obj35_mode_tbl[])(u8 *);
void Small_obj35_doors_spawn(u8 *);

/* Small object 0x35, a leaf of a door. Variant 1 makes the leaves of the area and frees
   itself; the others run the mode, then take one of two colour words from the player's
   heading against the side the leaf faces (byte 0xC). */
void Small_obj35_main(u8 *actor) {
    s32 delta;

    if (actor[3] == 1) {
        Small_obj35_doors_spawn(actor);
        Small_obj_free(actor);
    } else {
        Small_obj35_mode_tbl[actor[8]](actor);
        if (*(s8 *)(actor + 0xC) == 0) {
            if ((u32)(*(u16 *)&Player_heading - 0x3AC) < 0x8A9) {
                *(s32 *)(actor + 0x40) = 0x808080;
            } else {
                *(s32 *)(actor + 0x40) = 0x02404040;
            }
        } else {
            delta = (*(u16 *)&Player_heading & 0xFFF) - (*(s8 *)(actor + 0xC) << 10);
            if (__builtin_abs(delta) < 0x3AC) {
                *(s32 *)(actor + 0x40) = 0x02404040;
            } else {
                *(s32 *)(actor + 0x40) = 0x808080;
            }
        }
    }
}

extern s32 D_80115294;

/* Init: goes to mode 7, which leads to mode 1. Variant 0 waits 10 frames before it can
   open (byte 0xE), or none if the area's flag (0x66 to 0x68) is already set. */
void Small_obj35_init(u8 *work) {
    s32 flag = 0;

    work[8] = 7;
    M2C_FIELD(work, s32 **, 0x10) = &D_80115294;
    work[0] |= 2;
    if (work[3] == 0) {
        switch (Game_area_no) {
        case 0:
        case 3:
            flag = 0x66;
            break;
        case 1:
        case 4:
            flag = 0x67;
            break;
        case 2:
        case 5:
            flag = 0x68;
            break;
        }
        if (Sce_flag_test(flag)) {
            work[0xE] = 0;
        } else {
            work[0xE] = 10;
        }
    }
}

/* Mode 1. Once the wait in byte 0xE is over and no actor or big actor is alive, sets the
   area's flag 0x616 to 0x618. Variant 0 then, or when flag 0x66 to 0x68 is set already,
   starts to open (mode 3) with sound 0x105 and sets that flag; until then examining it
   shows message 2 the first time (flag 0x65). Other variants, examined, take the pad away,
   fade, set flag 0x5F and ask for the area change (mode 6). */
void Small_obj35_play(void *arg) {
    extern s32 Screen_fade_start();
    extern M2C_UNK MojiTaskExec2(M2C_UNK, M2C_UNK);
    extern M2C_UNK Sce_flag_on(M2C_UNK);
    u8 *actor = arg;
    u8 *player = Player_work;
    s32 flag = 0;

    if (*(s8 *)(actor + 0xE) == 0 && Actor_live_bits == 0 && Big_actor_live_bits == 0) {
        switch (Game_area_no) {
        case 0:
            Sce_flag_on(0x616);
            break;
        case 1:
            Sce_flag_on(0x617);
            break;
        case 2:
            Sce_flag_on(0x618);
            break;
        }
    }
    if (actor[3] == 0) {
        switch (Game_area_no) {
        case 0:
        case 3:
            flag = 0x66;
            break;
        case 1:
        case 4:
            flag = 0x67;
            break;
        case 2:
        case 5:
            flag = 0x68;
            break;
        }
        if (*(s8 *)(actor + 0xE) == 0) {
            if ((Actor_live_bits == 0 && Big_actor_live_bits == 0) || Sce_flag_test(flag) != 0) {
                actor[8] = 3;
                actor[0xB] = 0x10;
                Sound_call2(0x105, actor + 0x38);
                Sce_flag_on(flag);
            } else if (*(u8 **)(player + 0x184) == actor) {
                *(u8 **)(player + 0x184) = 0;
                if (Sce_flag_test(0x65) == 0) {
                    MojiTaskExec2(0, 2);
                    Sce_flag_on(0x65);
                }
            }
        } else {
            (*(s8 *)(actor + 0xE))--;
        }
    } else if (*(u8 **)(player + 0x184) == actor) {
        *(u8 **)(player + 0x184) = 0;
        if (!(player[0xBD] & 0x40)) {
            player[0xBD] |= 0x40;
            Screen_fade_start(0xA);
            Sce_flag_on(0x5F);
            actor[8] = 6;
            actor[9] = 0;
        }
    }
}

#include "stage_st1d_slot.h"

extern SlotEntry Map_block_models[];
void RotMatrixY(s32, void *);
void Sound_voice_off(s32);

/* Mode 3, opening: over 16 frames scales the leaf away along one axis, then hides it, puts
   the open model (0x30) in the map block and goes to mode 4. */
void Small_obj35_open(u8 *actor) {
    *(s32 *)(actor + 0x18) = 0x1000;
    *(s32 *)(actor + 0x1C) = 0;
    *(s32 *)(actor + 0x20) = 0x1000;
    *(s32 *)(actor + 0x24) = 0;
    *(s32 *)(actor + 0x28) = 0x1000;
    *(s16 *)(actor + 0x18) = actor[0xB] << 8;
    RotMatrixY(*(s8 *)(actor + 0xC) << 10, actor + 0x18);
    if (--actor[0xB] == 0) {
        Sound_voice_off(0x10);
        actor[8]++;
        actor[0] &= 0xFD;
        Map_block_models[*(s32 *)(actor + 0x44)].value = *(s32 *)(actor + 0x30);
    }
}

s32 Sce_flag_test(M2C_UNK);

/* Mode 4: waits for flag 0x5F, set when the player uses the door. */
void Small_obj35_exit_wait(void *actor) {
    if (Sce_flag_test(0x5F) != 0) {
        M2C_FIELD(actor, u8 *, 8) = (u8) (M2C_FIELD(actor, u8 *, 8) + 1);
    }
}

/* Mode 5: puts the model that goes with the shut door (0x2C) back in the map block and
   goes to mode 2. */
void Small_obj35_block_restore(u8 *actor) {
    Map_block_models[*(s32 *)(actor + 0x44)].value = *(s32 *)(actor + 0x2C);
    actor[8] = 2;
}

#include "stage_st1d_warp.h"

extern WarpTarget Small_obj35_arrive_tbl[];
extern WarpRequest Area_change_pos;
extern s8 Area_change_state;
void Pl_control_return(u8 *);

/* Mode 6: asks for a change to stage 0x1D with the arrival place and area from the table
   row of the current area. When the area change reaches state 2 it takes the last step and
   goes to mode 2. */
void Small_obj35_area_change(u8 *actor) {
    u8 mode;
    s32 entry;

    if (actor[9] == 0) {
        entry = Game_area_no;
        Area_change_pos.state = 1;
        Area_change_pos.map = 0x1D;
        Area_change_pos.x = Small_obj35_arrive_tbl[entry].x;
        Area_change_pos.y = Small_obj35_arrive_tbl[entry].y;
        Area_change_pos.z = Small_obj35_arrive_tbl[entry].z;
        Area_change_pos.angle = Small_obj35_arrive_tbl[entry].angle;
        mode = Small_obj35_arrive_tbl[entry].mode;
        Area_change_pos.x11 = 0xFF;
        Area_change_pos.x0D = 0;
        Area_change_pos.x10 = 2;
        Area_change_pos.mode = mode;
        actor[9]++;
    } else if (Area_change_state == 2) {
        Area_change_state++;
        Pl_control_return(Player_work);
        actor[8] = 2;
    }
}

M2C_UNK Small_obj_free();

/* Mode 9: gives the small object slot back. */
void Small_obj35_free(void) {
    Small_obj_free();
}

/* Init of event work 0x14: goes straight to mode 1. */
void Small_obj35_mode7(void *work) {
    *(s8 *)((u8 *)work + 8) = 1;
}

typedef struct {
    s32 image;
    s32 replacement;
    s16 x, y, z;
    u8 side, group;
} Door_80111D78;

typedef struct { u8 area, room; Door_80111D78 *doors; } DoorList_80111D78;

typedef struct {
    u8 left, top, right, bottom;
    u16 width, height;
    s16 *cells;
} AreaScratch_80111D78;

typedef struct {
    u8 kind, x1, routine, stage;
    u8 pad4[8];
    s8 side;
    u8 group;
    u8 padE[0xA];
    s32 matrix[5];
    s32 *model;
    s32 image;
    u8 pad34[4];
    s16 x, y, z, pad3E;
    u8 pad40[4];
    s32 cell;
} Object_80111D78;

#define SCRATCH_80111D78 ((AreaScratch_80111D78 *)0x1F800040)

/* Swap the cell's model when it already shows the open one, then create one door leaf beside it. */
#define LEAF_80111D78(FIRST, MADE) \
    if (swap) { \
        D_8011A758 = doors[n].image; \
        Map_block_models[cell].value = ((s32 (*)(s32))Model_find)(doors[n].replacement); \
    } \
    object = ((Object_80111D78 *(*)(void))Small_obj_alloc)(); \
    if (object != NULL) { \
        MADE = 1; \
        object->kind = 5; \
        object->routine = 0x35; \
        if (n == FIRST) { \
            object->stage = 0; \
        } else { \
            object->stage = 2; \
        } \
        object->group = doors[n].group; \
        ((void (*)(void *, void *))Obj_model_set)(object, &object->group); \
        object->side = doors[n].side; \
        object->matrix[0] = 0x1000; \
        object->matrix[1] = 0; \
        object->matrix[2] = 0x1000; \
        object->matrix[3] = 0; \
        object->matrix[4] = 0x1000; \
        object->x = STAGE_IDX_LOAD_ADDRESS[cell][0] + doors[n].x; \
        object->z = D_8015C004[cell][0] + doors[n].z; \
        object->y = D_8015C002[cell][0]; \
        ((void (*)(s32, void *))RotMatrixY)(object->side << 10, object->matrix); \
        object->cell = cell; \
        object->model = (s32 *)Map_block_models[cell].value; \
        object->image = ((s32 (*)(s32))Model_find)(doors[n].image); \
    }

/* Looks up the current stage and area in the door list (a doorway of two halves, each with
   two leaves one behind the other) and clears flag 0x5F. For each half, takes the first
   map block of the area that shows either of its two models, makes the two leaves (small
   objects of kind 0x35, variant 0 in front and variant 2 behind) and leaves the block
   showing the list's second model, the one used while the leaves are there. */
void Small_obj35_doors_spawn(u8 *actor) {
    extern DoorList_80111D78 Small_obj35_door_list_tbl[];
    extern s32 D_8011A758;
    extern s16 STAGE_IDX_LOAD_ADDRESS[][6];
    extern s16 D_8015C002[][6];
    extern s16 D_8015C004[][6];
    extern s32 Model_find();
    s32 left, right, top, bottom, y;
    s8 madeFirst;
    s8 madeSecond;
    Door_80111D78 *doors = NULL;
    s32 found = 0;
    s32 i, x, n, cell;
    u8 swap;
    Object_80111D78 *object;

    madeFirst = 0;
    madeSecond = 0;
    for (i = 0; Small_obj35_door_list_tbl[i].area != 0xFF; i++) {
        if (((s8 *)&Game_stage_no)[0] == Small_obj35_door_list_tbl[i].area && ((s8 *)&Game_stage_no)[1] == Small_obj35_door_list_tbl[i].room) {
            doors = Small_obj35_door_list_tbl[i].doors;
            found = 1;
            break;
        }
    }
    if (found) {
        left = SCRATCH_80111D78->left;
        right = SCRATCH_80111D78->right;
        top = SCRATCH_80111D78->top;
        bottom = SCRATCH_80111D78->bottom;
        Sce_flag_off(0x5F);
        for (y = top; y < bottom; y++) {
            for (x = left; x < right; x++) {
                cell = (SCRATCH_80111D78->cells + (x - left))[(y - top) * SCRATCH_80111D78->width];
                if (cell > 0) {
                    D_8011A758 = *(s32 *)Map_block_models[cell].value;
                    if (!madeFirst) {
                        n = 0;
                        if (doors[0].image == D_8011A758 || doors[0].replacement == D_8011A758) {
                            swap = doors[0].image == D_8011A758;
                            do {
                                LEAF_80111D78(0, madeFirst)
                                n += 2;
                            } while (n < 4);
                        }
                    }
                    if (!madeSecond) {
                        n = 1;
                        if (doors[1].image == D_8011A758 || doors[1].replacement == D_8011A758) {
                            swap = doors[1].image == D_8011A758;
                            do {
                                LEAF_80111D78(1, madeSecond)
                                n += 2;
                            } while (n < 4);
                        }
                    }
                }
            }
        }
    }
}
#undef LEAF_80111D78
#undef SCRATCH_80111D78

/* Entry: runs the mode routine. */
void Effect0F_main(u8 *obj) {
    Effect0F_mode_tbl[obj[0x8]](obj);
}

#include "stage_effect_init.h"
/* Mode 0: sets the sprite up by variant, which also picks the mode that runs it. */
void Effect0F_init(StageEffect *effect) {
    initStageEffect(effect);
}

void Effect_free(void *work);

/* Mode 1: each frame dims the colour by 0x20 a channel and grows by 8; freed when the count runs out. */
void Effect0F_play(StageEffect *effect) {
    if (--effect->xA.bytes.high == 0) {
        Effect_free(effect);
    } else {
        effect->color += 0xFFDFDFE0;
        effect->x24 += 8;
    }
}

#include "stage_color_fade.h"

/* Mode 2: picks red, green or yellow by byte 0xC, then brightens while the size grows by 6 up to 0x20 or more;
 * then sets the size to 0 and stays. */
void Effect0F_grow_brighten(ColorFade *fade) {
    switch (fade->state) {
    case 0:
        fade->state = 1;
        switch (fade->kind) {
        case 0:
            fade->color = 0x2E000080;
            fade->step = 8;
            break;
        case 1:
            fade->color = 0x2E008000;
            fade->step = 0x800;
            break;
        case 2:
            fade->color = 0x2E008080;
            fade->step = 0x808;
            break;
        }
    case 1:
        if (fade->level >= 0x20) {
            fade->state = 2;
            fade->level = 0;
        } else {
            fade->level += 6;
            fade->color += fade->step;
        }
        break;
    case 2:
        break;
    }
}

/* Mode 3: each frame shrinks by 8 and takes the value at +0x26 off the colour; freed when the size is 0 or less. */
void Effect0F_shrink(StageEffect *effect) {
    s16 size = effect->x24;

    if (size <= 0) {
        Effect_free(effect);
    } else {
        effect->x24 = size - 8;
        effect->color -= effect->x26;
    }
}

/* Mode 4: dims by 10 a channel and grows by byte 0xC each frame; freed when byte 9 has counted down. */
void Effect0F_resize_fade(StageEffect *effect) {
    if (effect->x9 == 0) {
        Effect_free(effect);
    } else {
        effect->color += 0xFFF5F5F6;
        effect->x24 += effect->variant;
        effect->x9--;
    }
}

/* Entry: runs the mode routine. */
void Eve_work04_main(u8 *obj) {
    Eve_work04_mode_tbl[obj[0x8]](obj);
}

extern u16 Palette_buf[];
extern PaletteStep *Eve_work04_palette_tbl[];

/* Starts the palette animation chosen by byte 3, the variant. */
void Eve_work04_init(PaletteAnim *anim) {
    PaletteStep *step;

    anim->steps = anim->step = Eve_work04_palette_tbl[anim->kind];
    anim->duration = anim->step->duration;
    step = anim->steps;
    anim->timer = 0;
    anim->to = &Palette_buf[step->paletteLow + (step->paletteHigh << 8)];
    if (Palette_anim_next(anim) != 0) {
        Close_EVE_WORK(anim);
    }
    anim->pad4[4] = 1;
}

s32 Palette_anim_next(PaletteAnim *anim);
void Eve_work04_palette_write(PaletteAnim *anim);
void Close_EVE_WORK(void *work);

/* Takes the next palette step when the current one is over and writes the colours. The last step repeats; the
 * Close_EVE_WORK on a -1 is not reached. */
void Eve_work04_play(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && Palette_anim_next(work)) {
        Close_EVE_WORK(work);
    }
    Eve_work04_palette_write((PaletteAnim *)work);
}

extern PaletteTarget Eve_work04_range_tbl[];

/* Writes the animation's colours to the range that the variant's table row gives (first, count, blend). */
void Eve_work04_palette_write(PaletteAnim *anim) {
    s32 first = Eve_work04_range_tbl[anim->kind].first;
    u16 blend = Eve_work04_range_tbl[anim->kind].blend;
    s32 count = Eve_work04_range_tbl[anim->kind].count;

    writePalette(anim, first, blend, count);
}

extern u16 Palette_buf[];

/* Takes the next step of a palette animation: the following one, or a jump if next is negative. On the last step
 * (next = -1) it returns -1 if the frame count equals the step's length, else it starts that step again. The play
 * routines call it when the count is already past the length, so they never get the -1: the last colours stay. */
s32 Palette_anim_next(PaletteAnim *anim) {
    PaletteStep *step = anim->step;
    s8 next;

    anim->from = anim->to;
    next = step->next;
    if (next < 0) {
        if (next == -1) {
            if (anim->duration == anim->timer) {
                return -1;
            }
        } else {
            anim->step = &anim->steps[next & 0x7F];
        }
    } else {
        anim->step++;
    }
    step = anim->step;
    anim->duration = step->duration;
    anim->timer = 0;
    anim->to = &Palette_buf[step->paletteLow + (step->paletteHigh << 8)];
    return 0;
}

/* Entry: runs the mode routine. */
void Eve_work1A_main(u8 *obj) {
    Eve_work1A_mode_tbl[obj[0x8]](obj);
}

/* Runs the routine for the variant byte. */
void Eve_work1A_mode0(u8 *obj) {
    D_8011558C[obj[0x3]](obj);
}

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - event step */
} EVE_WORK;
/* Closes the event work. */
void Eve_work1A_mode1(EVE_WORK *work) {
    Close_EVE_WORK(work);
}

RODATA_FILE(06);
typedef struct {
    /* 0x00 */ u8 pad00[8];
    /* 0x08 */ u8 routine;
    /* 0x09 */ u8 step;
} Event_80112BB0;

extern s16 D_80115598[];
extern s32 D_801155A0[];
extern s32 Moji_flag;
M2C_UNK MojiTaskExec2(M2C_UNK, M2C_UNK);
M2C_UNK Sce_flag_on(M2C_UNK);

/* Event work 0x1A, variant 0. Shows message 1 in text window 4 once (flag 0x64) when the
   player's z gets below the area's line, and message 3 after the area's flag is set, which
   is when its door opens. Then closes. */
void Eve_work1A_area_message(Event_80112BB0 *event) {
    switch (event->step) {
    case 0:
        if (Sce_flag_test(0x64) == 0) {
            event->step = 1;
        } else if (Sce_flag_test(D_801155A0[Game_area_no]) == 0) {
            event->step = 3;
        } else {
            event->routine = 1;
        }
        break;
    case 1:
        if (*(s16 *)&Player_pos_z < D_80115598[Game_area_no]) {
            MojiTaskExec2(4, 1);
            Sce_flag_on(0x64);
            event->step++;
        }
        break;
    case 2:
        if (!(Moji_flag & 0x800000)) {
            event->step++;
        }
        break;
    case 3:
        if (Sce_flag_test(D_801155A0[Game_area_no]) != 0) {
            event->step++;
        }
        break;
    case 4:
        if (!(Moji_flag & 0x800000)) {
            MojiTaskExec2(4, 3);
            event->step++;
        }
        break;
    case 5:
        if (!(Moji_flag & 0x800000)) {
            event->routine = 1;
        }
        break;
    }
}

extern s32 D_801155AC[];
void Sce_phase_advance();

/* Event work 0x1A, variant 1: the message for a key. When the area's flag gets set during
   its life, waits for text window 0 to close and shows, in window 4, message 3 plus the
   number of flags 0x537 to 0x539 (the three keys) that are set; with all three, sets flag
   0x2B and advances the story phase. Closes at once if the area's flag was already set. */
void Eve_work1A_key_message(u8 *event) {
    s8 i;
    s32 count;

    switch (event[9]) {
    case 0:
        if (!Sce_flag_test(D_801155A0[Game_area_no])) {
            event[9]++;
        } else {
            event[8] = 1;
        }
        break;
    case 1:
        if (Sce_flag_test(D_801155A0[Game_area_no])) {
            event[9]++;
        }
        break;
    case 2:
        if (!(Moji_flag & 0x8000000)) {
            event[9]++;
        }
        break;
    case 3:
        for (i = 0, count = 0; i < 3; i++) {
            if (Sce_flag_test(D_801155AC[i])) {
                count++;
            }
        }
        MojiTaskExec2(4, count + 3);
        if (count == 3) {
            Sce_flag_on(0x2B);
            Sce_phase_advance();
        }
        event[9]++;
        break;
    case 4:
        if (!(Moji_flag & 0x800000)) {
            event[8] = 1;
        }
        break;
    }
}

extern u8 Sound_fade_bits;
extern M2C_UNK D_801155B8[];
void Sound_fade_request(s32);

/* Event work 0x1A, variant 2: waits for the area's flag (0x616 to 0x618), posts sound fade
   request 0x10 and closes when no fade is pending. */
void Eve_work1A_sound_fade(u8 *work) {
    if (work[9] == 0) {
        if (Sce_flag_test(D_801155B8[Game_area_no]) != 0) {
            Sound_fade_request(0x10);
            work[9]++;
        }
    } else if (Sound_fade_bits == 0) {
        work[8] = 1;
    }
}

void *Small_obj_alloc_at(s32);
/* Spawns a small object of kind 0 in the highest free slot, then closes itself. */
void Eve_work21_main(void *work) {
    s32 i;
    u8 *slot;

    for (i = 0x1F; i >= 0; i--) {
        slot = Small_obj_alloc_at(i);
        if (slot != NULL) {
            slot[0] = 1;
            slot[2] = 0;
            break;
        }
    }
    Close_EVE_WORK(work);
}

extern void (*D_801155C4[])(UpdateActor *);

/* Actor kind 0x35, once a frame: keeps the last pose, runs the routine picked by the variant (byte 3) and
   queues the shadow while drawn. */
void Actor35_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_801155C4[actor->pad3[0]](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 12, 0x200, 0);
    }
}

void Obj_model_set(u8 *, s32);
void Sight_probe_init(u8 *, s32, s32);
typedef struct { u8 b[8]; } Bytes8_80106974;
Bytes8_80106974 *Actor35_offset_by_heading(Bytes8_80106974 *, s32, s32, s32, s32);
extern u8 Actor35_solid_shape[];
extern u8 Actor35_body_box[];

/* Common set-up of both variants: model, scale, colour, floor height, solid shape and body box, the centre
   of the hit sphere (behind and above the position), its attack word, sight probe and life from
   Actor_param_tbl. */
void Actor35_init(u8 *actor) {
    Bytes8_80106974 offset;
    s32 life;

    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x64) = 0x40;
    actor[0] |= 6;
    Obj_model_set(actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x20) = (*(s16 *)(actor + 0x16) = Obj_ground_height_get(actor)) << 16;
    *(void **)(actor + 0x78) = Actor35_body_box;
    *(void **)(actor + 0x10) = Actor35_solid_shape;
    *(s16 *)(actor + 0x44) = 0xA;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x48) = 0;
    actor[0x74] = 0;
    *(s16 *)(actor + 0x308) = 0;
    *(Bytes8_80106974 *)(actor + 0x310) = *(Bytes8_80106974 *)(actor + 0x14);
    *(s16 *)(actor + 0x318) = -0x30;
    *(s16 *)(actor + 0x31A) = -0x48;
    *(s16 *)(actor + 0x31E) = 0x48;
    *(s16 *)(actor + 0x31C) = 0;
    *(s32 *)(actor + 0x30C) = 0x08880000;
    *(s16 *)(actor + 0x30A) = 0;
    Sight_probe_init(actor + 0x328, 0, -0x60);
    Actor35_offset_by_heading(&offset, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x318), *(s16 *)(actor + 0x31A), *(s16 *)(actor + 0x31C));
    *(Bytes8_80106974 *)(actor + 0x310) = offset;
    *(u16 *)(actor + 0x310) += *(u16 *)(actor + 0x14);
    *(u16 *)(actor + 0x312) += *(u16 *)(actor + 0x16);
    *(u16 *)(actor + 0x314) += *(u16 *)(actor + 0x18);
    life = Actor_param_tbl[actor[2]][8];
    actor[9] = 0;
    *(s16 *)(actor + 0x6E) = life;
    *(s16 *)(actor + 0xB0) = life;
    *(s16 *)(actor + 0xB2) = life;
}

RODATA_FILE(07);
extern s32 Moji_flag;
M2C_UNK Sce_flag_on(M2C_UNK);
s32 Actor35_full_check(void *arg0);
s32 Actor35_front_check(u8 *actor);
s32 Pl_control_take_try(u8 *);
void Text_found_start(s32, s32, s32, s32);
void Talk_start(void *, s32, s32, s32);

/* At actor + 0x308. Bit 0x02 of `flags`: the player can not take what is on
   offer, so the giving steps are skipped. `hit` is what the engine reports for
   the actor's hit box. */
typedef struct {
    u16 flags;
    u8 pad2[0x18 - 2];
    s32 hit;
} TalkState_80106B10;

/* Variant 0: something the player examines that hands over one thing. Modes: set up (already emptied if its
   story flag is on), wait to be examined from the front, hold the player, open, show the message for money or
   an item and set the flag, close, release. Byte 0xD says what is given, 0xE which one, 0xC which flag. */
void Actor35_give_run(u8 *actor) {
    TalkState_80106B10 *state = (TalkState_80106B10 *)(actor + 0x308);
    u8 *player = Player_work;
    s8 kind;
    s8 item;
    s32 amount;

    switch (actor[8]) {
    case 0:
        Actor35_init(actor);
        actor[8]++;
    case 1:
        if (Actor35_full_check(actor) & 0xFF) {
            Obj_anim_set(actor, 0, 0);
        } else {
            Obj_anim_set(actor, 2, 0x10);
            state->flags |= 2;
        }
        actor[8]++;
    case 2:
        if (*(u8 **)(player + 0x184) == actor) {
            if (Actor35_front_check(actor) & 0xFF) {
                actor[8]++;
            } else {
                *(u8 **)(player + 0x184) = NULL;
            }
        }
        break;
    case 3:
        if (Pl_control_take_try(player) != 0) {
            player[8] = 3;
            player[9] = 0;
            player[0x448] = 0x30;
            *(s32 *)(player + 0xC) = 0;
            Obj_work_flag_change(0x3FE, 1);
            actor[0] |= 1;
            actor[6] |= 1;
            actor[8]++;
        }
        break;
    case 4:
        actor[8]++;
        break;
    case 5:
        if (!(state->flags & 2)) {
            Obj_anim_set(actor, 1, 0);
            Sound_call2(0x103, actor + 0x14);
        } else {
            actor[8]++;
        }
        actor[8]++;
        break;
    case 7:
        if (Actor35_full_check(actor) & 0xFF) {
            kind = actor[0xD];
            if (kind == 0) {
                Talk_start(actor + 0x14, 2, 0, (s8)actor[0xE]);
            } else if (kind == 1) {
                Talk_start(actor + 0x14, 2, 0, 0);
            } else if (kind & 0x80) {
                /* Times ten, then a tenth: written as one expression the
                   compiler cancels the two, and the original does both. */
                amount = (((kind & 0x7F) << 8) | actor[0xE]) * 10;
                Text_found_start(2, 1, amount / 10, 0);
                Sce_flag_on((s8)actor[0xC] + 0x400);
            } else {
                item = actor[0xE];
                if (item == -1) {
                    Text_found_start(2, 2, 0, 0);
                } else {
                    if ((s8)actor[0xC] == 0x40 || (s8)actor[0xC] == 0x42) {
                        Talk_start(actor + 0x14, 2, 0, 0xC);
                    } else {
                        Text_found_start(2, 0, (u8)item, 0);
                    }
                    Sce_flag_on((s8)actor[0xC] + 0x400);
                    player[0x448] = 0x35;
                }
            }
        } else {
            Text_found_start(2, 2, 0, 0);
        }
        actor[8]++;
        break;
    case 8:
        if (!(Moji_flag & 0x08000000)) {
            if (!(state->flags & 2)) {
                Obj_anim_set(actor, 2, 0);
                Sound_call2(0x104, actor + 0x14);
            } else {
                actor[8]++;
            }
            actor[8]++;
        }
        break;
    case 6:
    case 9:
        if ((s8)actor[0xA7] < 0) {
            actor[8]++;
        }
        Obj_anim_step((void *)actor);
        break;
    case 10:
        Obj_work_flag_change(0x3FE, 2);
        Pl_control_return(player);
        *(u8 **)(player + 0x184) = NULL;
        player[0] |= 2;
        state->flags &= 0xFFFD;
        actor[8] = 1;
        break;
    }
    Obj_solid_add((void *)actor, 1, 0, 0);
    Hit_sphere_add(actor + 0x14, 0x28, 0, 0x8000, actor[1], &state->hit, 0x04000000, 0, 0x80);
    state->hit = 0;
}

s32 Sight_probe_check(void *, UpdateActor *);
extern s32 (*Actor35_trap_mode_tbl[])();

/* Variant 1, the same object as a trap: flies the sight probe (from mode 1 on), runs the mode routine, then
   queues the solid object test while unopened, or adds its hit sphere once opened. */
void Actor35_trap_run(UpdateActor *arg0) {
    u8 *work;
    u16 flags;

    arg0->prevAction = arg0->action;
    work = (u8 *)arg0 + 0x308;
    arg0->x15E = 0x4210;
    if (arg0->routine != 0) {
        if (Sight_probe_check((u8 *)arg0 + 0x328, arg0) != 0) {
            flags = *(u16 *)work | 1;
        } else {
            flags = *(u16 *)work & 0xFFFE;
        }
        *(u16 *)((u8 *)arg0 + 0x308) = flags;
    }
    Actor35_trap_mode_tbl[arg0->routine](arg0);
    if (arg0->routine == 0) {
        Obj_solid_add(arg0, 1, -1, 0x01000000);
    } else {
        Hit_sphere_add(work + 8, *(s16 *)(work + 0x16), 0, 0x8000, arg0->x1, work + 0x18, *(s32 *)(work + 4), 0, 0);
    }
    if (arg0->prevAction == arg0->action) {
        Obj_anim_step(arg0);
    }
    *(s32 *)(work + 0x18) = 0;
}

s32 MojiTaskExec();
extern s32 D_8008CE74;

typedef struct {
    s32 unk0;
    s32 item;
} Work_80107060;

typedef struct {
    u8 pad0[8];
    u8 state, step;
    u8 timer;
    u8 padB[0x14 - 0xB];
    s16 pos[4];
    u8 pad1C[0x308 - 0x1C];
    Work_80107060 work;
} Actor_80107060;

typedef struct {
    u8 pad0[0x184];
    void *target;
} Player_80107060;

/* Trap mode 0: sets up, waits to be examined from the front, shows message 4 and opens. Then goes to mode 1
   with a 45 frame pause and arms the hit sphere with a new attack word. */
void Actor35_trap_wait(Actor_80107060 *actor) {
    Player_80107060 *player = (Player_80107060 *)&Player_work;
    Work_80107060 *work = &actor->work;

    switch (actor->step) {
    case 0:
        ((void (*)(void *))Actor35_init)(actor);
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 0, 0);
        actor->step++;
        break;
    case 1:
        if (player->target == actor) {
            if (((u8 (*)(void *))Actor35_front_check)(actor) != 0) {
                actor->step++;
            } else {
                player->target = NULL;
            }
        }
        break;
    case 2:
        actor->step++;
        break;
    case 3:
        ((void (*)(s32, s32, s32))MojiTaskExec)(4, *(s32 *)&D_8008CE74, -1);
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 1, 0);
        ((s32 (*)(s32, void *))Sound_call2)(0x103, actor->pos);
        actor->step++;
    case 4:
        player->target = NULL;
        actor->timer = 1;
        actor->step++;
        break;
    case 5:
        actor->timer--;
        if (actor->timer == 0) {
            actor->state = 1;
            actor->step = 0;
            actor->timer = 0x2D;
            work->item = 0x48C0002;
        }
        break;
    }
}

M2C_UNK Actor35_trap_damage_take();

/* Trap mode 1: counts the pause at 0xA down, then goes to the shooting mode. Takes damage. */
void Actor35_trap_pause(void *arg0) {
    s32 step_word;
    u8 step;
    u8 pause;

    step = M2C_FIELD(arg0, u8 *, 9);
    step_word = step & 0xFF;
    switch (step_word) {                              /* irregular */
    case 0:
        M2C_FIELD(arg0, u8 *, 9) = (u8) (step + 1);
        /* fallthrough */
    case 1:
        pause = M2C_FIELD(arg0, u8 *, 0xA) - 1;
        M2C_FIELD(arg0, u8 *, 0xA) = pause;
        if (!(pause & 0xFF)) {
            M2C_FIELD(arg0, s8 *, 8) = 3;
            M2C_FIELD(arg0, u8 *, 9) = 0U;
        }
        break;
    }
    Actor35_trap_damage_take();
}

/* Trap mode 3: once the player is seen, fires three shots 4 frames apart (waiting for a free shot slot each
   time), then goes back to the pause for 30 frames. Takes damage. */
void Actor35_trap_shoot(u8 *work) {
    u16 *flags = (u16 *)(work + 0x308);

    switch (work[9]) {
    case 0:
        if (*flags & 1) {
            work[9]++;
        }
        break;
    case 1:
    case 3:
    case 5:
        if (Actor35_trap_shot_spawn(work) & 0xFF) {
            work[0xA] = 4;
            work[9]++;
        }
        break;
    case 2:
    case 4:
    case 6:
        work[0xA]--;
        if (work[0xA] == 0) {
            work[9]++;
        }
        break;
    case 7:
        work[8] = 1;
        work[9] = 0;
        work[0xA] = 0x1E;
        break;
    }
    Actor35_trap_damage_take(work);
}

/* Trap mode 4: leaves a blast at the hit sphere's centre, throws out the pickups and frees the actor. */
void Actor35_trap_die(u8 *actor) {
    u8 *blast = Effect_alloc();

    if (blast != NULL) {
        blast[0] = 5;
        blast[2] = 0x80;
        blast[3] = 0;
        *(ActorVector *)(blast + 0x38) = *(ActorVector *)(actor + 0x310);
        Obj_drops_spawn(actor, actor + 0x14);
        Actor_free(actor);
    }
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor35_trap_free alone has 144
 * copies in 33 level files -- so the C here is written to be copy-pasted.
 *
 * Notes that cost iterations, keep them:
 *  - PosXYZ being 2-aligned is load-bearing: it is what makes `w->pos =
 *    w->homePos` compile to the lwl/lwr + swl/swr pair instead of lw/sw.
 *  - lh vs lhu here is NOT a signedness signal on the field. Every 16-bit field
 *    below is s16; cc1-27 emits lhu when the value is only consumed by
 *    truncating arithmetic and lh when the full value matters. `angle` appears
 *    as both.
 *  - A 16-bit field tested after arithmetic emits `sll 16` when s16 and
 *    `andi 0xffff` when u16 (func_801083DC).
 *
 * Mirror of this file lives at src/ST03B/... (identical code chunk). Keep in sync.
 */

/* A second object genus in this cluster: actor/NPC handlers that talk to the
 * player. Kept as its own typedef because its 0x14 block is three u16 world
 * coords (not WORK's PosXYZ) and its 0x56 angle is u16 (not s16) -- and
 * signedness here is load-bearing, so merging the two would break both. */

/* Aggregate spelling is load-bearing: as a scalar, GCC 2.7 proves it cannot
 * alias a struct store and hoists the load above it. See LESSONS. */

/* Mode 2: gives the actor's slot back. */
void Actor35_trap_free(void) {
    Actor_free();
}

/* True while there is still something to hand over: the story flag (0x400 + byte 0xC) is off and byte 0xE
   is not -1. */
s32 Actor35_full_check(void *arg0) {
    if (Sce_flag_test(*(s8 *)((u8 *)arg0 + 0xC) + 0x400) == 0) {
        if (*(s8 *)((u8 *)arg0 + 0xE) != -1) {
            goto used;
        }
    }
    return 0;
used:
    return 1;
}

extern u8 Player_aim_point[];
extern s32 Obj_aim_bearing_flags(u8 *, u8 *, s16 *, u8 *);

/* Returns 0 when the player is behind the actor's facing, else 1. Also refreshes the two aim points the
   test reads. */
s32 Actor35_front_check(u8 *actor) {
    u8 local[16];
    s16 shifts[4];

    *(EffectVecS *)(actor + 0xC4) = *(EffectVecS *)(actor + 0x180);
    *(EffectVecS *)Player_aim_point = *(EffectVecS *)&Player_pos;
    shifts[0] = 2;
    shifts[1] = 9;
    shifts[2] = 4;
    if (Obj_aim_bearing_flags(actor, Player_work, shifts, local) & 0x10) {
        return 0;
    }
    return 1;
}

/* Takes a pending damaging hit: lowers life and flashes the model; at zero life goes to mode 4. */
M2C_UNK Actor35_trap_damage_take(u8 *actor) {
    s32 hit = *(s32 *)(actor + 0x320);
    s32 damage = hit & 0xFFFFFF;

    if (damage != 0 && (hit & 0x38000000)) {
        *(u16 *)(actor + 0xB2) = *(u16 *)(actor + 0x6E);
        *(u16 *)(actor + 0x6E) -= damage;
        *(s16 *)(actor + 0x30A) = 0xA;
        if (*(s16 *)(actor + 0x6E) <= 0) {
            actor[8] = 4;
            actor[9] = 0;
        }
        *(s16 *)(actor + 0x15E) = 0x7FFF;
    }
}

typedef struct { s32 m[8]; } Mat801074F0;
extern void ApplyMatrixSV(void *matrix, EffectVecS *in, EffectVecS *out);

/* Turns a forward, up and side offset by a heading into three s16 and returns out. A negative forward is
   first mirrored (both signs flipped, half a turn added), which gives the same point. */
Bytes8_80106974 *Actor35_offset_by_heading(Bytes8_80106974 *out, s32 heading, s32 forward, s32 up, s32 side) {
    EffectVecS in;
    EffectVecS rotated;
    Mat801074F0 matrix;
    s16 x = forward;
    s16 z = side;
    s16 y = up;

    if (x < 0) {
        x = -x;
        z = -z;
        heading += 0x800;
    }
    matrix.m[0] = 0x1000;
    matrix.m[1] = 0;
    matrix.m[2] = 0x1000;
    matrix.m[3] = 0;
    matrix.m[4] = 0x1000;
    matrix.m[5] = 0;
    matrix.m[6] = 0;
    matrix.m[7] = 0;
    RotMatrixY(heading, &matrix);
    ((s16 *) &in)[0] = z;
    ((s16 *) &in)[1] = y;
    ((s16 *) &in)[2] = -x;
    ApplyMatrixSV(&matrix, &in, &rotated);
    *out = *(Bytes8_80106974 *) &rotated;
    return out;
}

#include "stage_home_vec.h"

/* Fires one shot (kind 6, variant 0) along the heading from in front of and above the actor, with a sound.
   The actor is moved there to place it and then put back to last frame's position. Returns whether a shot
   slot was free. */
s32 Actor35_trap_shot_spawn(u8 *work) {
    M2C_UNK Sound_call2(M2C_UNK, void *);
    s8 *shot;

    shot = Shot_alloc();
    if (shot != NULL) {
        shot[0] = 3;
        shot[2] = 6;
        shot[3] = 0;
        Obj_move_by_heading(work, 0x6E, 0, 0);
        *(u16 *)(work + 0x16) -= 0x3C;
        *(HomeShortVec *)(shot + 0x14) = *(HomeShortVec *)(work + 0x14);
        *(s32 *)(shot + 0x1C) = *(s16 *)(shot + 0x14) << 16;
        *(s32 *)(shot + 0x20) = *(s16 *)(shot + 0x16) << 16;
        *(s32 *)(shot + 0x24) = *(s16 *)(shot + 0x18) << 16;
        *(u16 *)(shot + 0x64) = *(u16 *)(work + 0x56);
        *(s32 *)(shot + 0x9C) = 0x20;
        *(s32 *)(shot + 0xA0) = 0x10;
        *(HomeShortVec *)(work + 0x14) = *(HomeShortVec *)(work + 0x2C);
        *(HomeLongVec *)(work + 0x1C) = *(HomeLongVec *)(work + 0x34);
        Sound_call2(0xB2, work + 0x14);
    }
    return shot != NULL;
}

