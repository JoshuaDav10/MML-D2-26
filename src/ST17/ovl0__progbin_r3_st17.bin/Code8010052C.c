#include "common.h"
#include "stage_face_track.h"
#include "stage_face_anim.h"
#include "stage_channel_pair.h"
#include "stage_wide_face_anim.h"
#include "stage_hazard.h"
#include "stage_actor_update.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*Actor00_r9_act_tbl[])(u8 *);
extern void (*Actor27_r5_act_tbl[])(u8 *);
extern void (*D_8011B0AC[])(u8 *);
extern void (*Big_actor0F_mode_tbl[])(u8 *);
extern void (*Big_actor0F_act_pass_step_tbl[])(u8 *);
extern void (*Big_actor0F_act_dive_step_tbl[])(u8 *);
extern void (*Shot00_mode_tbl[])(u8 *);
extern void (*Shot02_mode_tbl[])(u8 *);
extern void (*Effect14_variant_tbl[])(u8 *);
extern void (*D_8011C288[])(u8 *);
extern void (*D_8011C290[])(u8 *);
extern void (*D_8011C2B0[])(u8 *);
extern void (*Eve_work04_mode_tbl[])(u8 *);
extern void (*Eve_work0A_mode_tbl[])(u8 *);
extern void (*D_8011C63C[])(u8 *);
extern void (*D_8011C648[])(u8 *);
extern void (*D_80121230[])(u8 *);
extern void (*Scene35_step_tbl[])(u8 *);
extern void (*Scene36_step_tbl[])(u8 *);
extern void (*Scene37_step_tbl[])(u8 *);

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
void func_80100704(void);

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
    extern s32 D_8011ABB8[];
    extern void *D_8011AD1C[];
    extern void *D_8011AD44[];
    extern Panel_8010037C D_8011AD54[];
    extern Part_8010037C D_8011ADF4[];
    extern s32 D_8011AE74[];
    extern TexRect_8010037C Map_area_grids[];
    s8 *area = (s8 *)&Game_area_no;
    s32 i;
    void *placements;
    void *mapData;

    ((void (*)(s32))Bg_init)(D_8011ABB8[*area]);
    i = *area;
    SLOT_8010037C->w = Map_area_grids[i].w;
    SLOT_8010037C->h = Map_area_grids[i].h;
    SLOT_8010037C->x = Map_area_grids[i].x;
    SLOT_8010037C->y = Map_area_grids[i].y;
    SLOT_8010037C->right = SLOT_8010037C->w + SLOT_8010037C->x;
    SLOT_8010037C->bottom = SLOT_8010037C->h + SLOT_8010037C->y;
    mapData = Map_area_grids[i].data;
    ((Flag_8010037C *)&Player_weapon_mode)->on = 1;
    placements = D_8011AD1C[i];
    SLOT_8010037C->buffer = 0x8015C000;
    SLOT_8010037C->data = mapData;
    SLOT_8010037C->table = D_8011AD44[i];
    ((void (*)(void *, s32))Obj_list_create)(placements, *(s8 *)&Area_change_pos_from_list);
    ((void (*)(void *, void *))Area_look_load)(&D_8011ADF4[D_8011AE74[*area]], &D_8011AD54[*area]);
    ((void (*)(s32))Area_map_set)(0);
    func_80100704();
}
#undef SLOT_8010037C

/* Does nothing. */
void func_80100704(void) {
}

extern s8 Game_story_phase;
extern s8 Game_area_no;
extern u8 Sce_area_work[];
extern void (**D_8011AEA4[])(void *);
/* Runs the area's own routine, picked by story phase and then area, on the area
   routine's work record. */
void Stage_event_check(void) {
    D_8011AEA4[Game_story_phase][Game_area_no](&Sce_area_work);
}

/* Does nothing. */
void St17_area0_run(void) {
}

/* Does nothing. */
void St17_area1_run(void) {
}

/* Does nothing. */
void St17_area2_run(void) {
}

s32 Sce_flag_test(s32);
void Sce_event_start(s32);

/* Area routine: starts scene 0x34, then scenes 0x35, 0x36 and 0x37, each of
   the last three as soon as its story flag (0x605, 0x606, 0x607) is set.
   The step is byte 4 of the area work. */
void St17_area3_run(u8 *work) {
    switch (work[4]) {
    case 0:
        Sce_event_start(0x34);
        work[4]++;
        break;
    case 1:
        if (Sce_flag_test(0x605)) {
            Sce_event_start(0x35);
            work[4]++;
        }
        break;
    case 2:
        if (Sce_flag_test(0x606)) {
            Sce_event_start(0x36);
            work[4]++;
        }
        break;
    case 3:
        if (Sce_flag_test(0x607)) {
            Sce_event_start(0x37);
            work[4]++;
        }
        break;
    case 4:
        break;
    }
}

void Obj_model_set();

typedef struct { s16 x, y, z, pad; } Vec16_80100828;
typedef struct { s32 x, y, z, pad; } Vec32_80100828;

/* Keeps the last position and angles. On the first frame loads model 0 and
   clears the body box; after that starts the animation in byte 0xAC when it
   has changed and otherwise advances it. It does not move the actor itself. */
void Actor00_r7_main(u8 *actor) {
    *(Vec16_80100828 *)(actor + 0x2C) = *(Vec16_80100828 *)(actor + 0x14);
    *(Vec32_80100828 *)(actor + 0x34) = *(Vec32_80100828 *)(actor + 0x1C);
    *(Vec16_80100828 *)(actor + 0x5C) = *(Vec16_80100828 *)(actor + 0x54);
    actor[0xAD] = actor[0xAC];
    if (actor[8] == 0) {
        actor[0] |= 2;
        Obj_model_set((s32)actor, 0);
        *(s32 *)(actor + 0x158) = 0x02000200;
        *(s32 *)(actor + 0x15C) = 0x200;
        *(s16 *)(actor + 0x15E) = 0x4210;
        *(s32 *)(actor + 0x78) = 0;
        actor[0xAC] = 0;
        actor[0xAD] = 0xFF;
        actor[8]++;
    }
    if (actor[0xAC] != actor[0xAD]) {
        Obj_anim_set(actor, actor[0xAC], 0);
    } else {
        Obj_anim_step((UpdateActor *)actor);
    }
}

/* Runs the routine for the action byte. */
void Actor00_r9_main(u8 *obj) {
    Actor00_r9_act_tbl[obj[0x9]](obj);
}

/* Action 0: on the first step loads the model and starts the animation whose
   number is the variant. Then each frame, by the placement's script byte: 1
   adds 1 to x, 2 takes 6 from z, 3 adds 2 to z. Keeps the previous position
   and angles after the move and advances the animation. */
void Actor00_r9_act0(UpdateActor *actor) {
    if (((u8 *)actor)[0xA] == 0) {
        *(s32 *)((u8 *)actor + 0x158) = 0x02000200;
        *(s32 *)((u8 *)actor + 0x15C) = 0x42100200;
        actor->flags |= 2;
        Obj_model_set(actor, 0);
        Obj_anim_set(actor, ((u8 *)actor)[3], 0);
        ((u8 *)actor)[0xA]++;
    }
    switch (((s8 *)actor)[0xC]) {
    case 1:
        actor->pos.x++;
        break;
    case 2:
        actor->pos.z -= 6;
        break;
    case 3:
        actor->pos.z += 2;
        break;
    }
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    Obj_anim_step(actor);
}

extern int rand(void);
extern void (*Actor0A_r1_mode_tbl[])(UpdateActor *, void *);

/* Keeps the last position, puts a random number in the work block at 0x328,
   runs the mode routine, changes or advances the animation and queues the
   actor as a solid object. */
void Actor0A_r1_main(UpdateActor *actor) {
    s16 *chain;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    chain = (s16 *)((u8 *)actor + 0x328);
    chain[3] = rand();
    Actor0A_r1_mode_tbl[actor->routine](actor, chain);
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, ((s8 *)actor)[0xC]);
    } else {
        Obj_anim_step(actor);
    }
    Obj_solid_add(actor, 1, -1, 0);
    actor->prevAction = actor->action;
}

void Obj_model_set_extra();
u8 *Actor12_spawn(u8 *owner, u8 style, s32 data);

typedef struct { s16 x, y, z, pad; } Vec_80100BD0;
typedef struct { s32 speed, turn; } Motion_80100BD0;
typedef struct {
    u8 pad0[4];
    s16 active;
    u8 pad6[0xC - 6];
    Vec_80100BD0 pos[3];
    Vec_80100BD0 target[3];
    Motion_80100BD0 motion[3];
} Chain_80100BD0;

/* Mode 0: loads the model and places three points at the actor (z 0x200; x
   spread by 0x100) and three more at x 0, 0xC8 above it and spread in z; the
   last pair of words for each is cleared. Spawns a trail on the first three
   points and goes to mode 1. */
void Actor0A_r1_init(UpdateActor *actor, Chain_80100BD0 *chain) {
    s8 i;

    actor->flags |= 0x42;
    Obj_model_set_extra(actor, 0);
    *(s32 *)((u8 *)actor + 0x158) = 0x02000200;
    *(s32 *)((u8 *)actor + 0x15C) = 0x42100200;
    *(s32 *)((u8 *)actor + 0x78) = 0;
    chain->active = 1;
    for (i = 0; i < 3; i++) {
        chain->pos[i].x = actor->pos.x;
        chain->pos[i].y = actor->pos.y;
        chain->pos[i].z = 0x200;
        chain->target[i].x = 0;
        chain->target[i].y = actor->pos.y - 0xC8;
        chain->target[i].z = (i - 1) * 0x190 - 0xC8;
        chain->motion[i].turn = 0;
        chain->motion[i].speed = 0;
    }
    chain->pos[0].x -= 0x100;
    chain->pos[1].x += 0x100;
    Actor12_spawn((u8 *)actor, 0, (s32)&chain->pos[0]);
    actor->routine++;
}

M2C_UNK Actor0A_r1_damage_take();
M2C_UNK Actor0A_r1_hit_add(s32, M2C_UNK);

/* Mode 1: takes damage from the hits on the three hit spheres, then adds the
   spheres again for this frame. */
void Actor0A_r1_play(s32 actor, M2C_UNK chain) {
    Actor0A_r1_damage_take();
    Actor0A_r1_hit_add(actor, chain);
}

#include "stage_hit_80100d2c.h"
/* Reads the hit words of the work block's three spheres. For a hit of kind
   0x1C000000, while bit 0 of the block's flags is set and the first stage
   note is 0: shakes the camera, takes the damage from the boss life at
   Game_stage_life, clears that bit when the life is gone and plays sound 0xA0.
   With the bit clear it only plays sound 0xA3. */
M2C_UNK Actor0A_r1_damage_take(u8 *actor, u8 *chain) {
    extern s16 Game_stage_life;
    extern u16 Game_stage_vars;
    M2C_UNK Sound_call2(M2C_UNK, void *);
    void Swing_Camera2();
    s8 i = 0;
    s16 damage = 0;

    do {
        s32 hit = ((Hit_80100D2C *)chain)->slot[i].mask;

        if ((hit & 0xFFFFFF) && (hit & 0x1C000000)) {
            damage = hit;
        }
        i++;
    } while (i < 3);
    if (damage != 0) {
        if (*(u16 *)(chain + 4) & 1) {
            if (Game_stage_vars == 0) {
                Swing_Camera2(0x1E, 0x400, 0x2800, actor + 0x14);
                Game_stage_life -= damage;
                if (Game_stage_life <= 0) {
                    Game_stage_life = 0;
                    *(u16 *)(chain + 4) &= 0xFFFE;
                }
                Sound_call2(0xA0, actor + 0x14);
            }
        } else {
            Sound_call2(0xA3, actor + 0x14);
        }
    }
}

/* Adds a hit sphere of radius 0x140 at each of three points of the work block
   (offset 0x24), with the hit words at 0x3C, and clears those words. */
M2C_UNK Actor0A_r1_hit_add(s32 actor, M2C_UNK work) {
    typedef struct { s32 a, b; } Pair;
    typedef struct { u8 pad0[0x24]; Pair pos[3]; Pair hit[3]; } Points;
    void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
    Points *points = (Points *)work;
    s8 i;

    for (i = 0; i < 3; i++) {
        Hit_sphere_add(&points->pos[i], 0x140, 0, 0, ((u8 *)actor)[1], &points->hit[i].a,
                      0x02000000, 0, 0x80);
        points->hit[i].a = 0;
    }
}

RODATA_FILE(01);
/* Byte 8 picks the mode. 0 loads the model (speeds -0x10E) and goes to 1. 1
   and 3 do nothing here; 2 moves it 0xC a frame along x. 4 rolls it for 64
   frames and for 60 frames adds -9 to its forward and side speeds, moving by
   them. Then animates and queues it as a solid object. The cue routines of
   scene 0x35 set modes 2 to 4. */
void Actor0A_r3_main(void *arg) {
#define SPEED_Z(a) (*(s16 *)&(a)->pad48[0])
#define BANK_TIME(a) (*(s8 *)&(a)->padA[2])
#define SLOW_TIME(a) (*(s8 *)&(a)->options)
    M2C_UNK Obj_move_by_heading(void *, s16, s16, s16);
    M2C_UNK Obj_anim_step_pose();
    void Obj_model_build_rot(void *);
    UpdateActor *actor = arg;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    switch (actor->routine) {
    case 0:
        actor->flags |= 2;
        Obj_model_set_extra(actor, 0);
        *(s32 *)((u8 *)actor + 0x158) = 0x02000200;
        *(s32 *)((u8 *)actor + 0x15C) = 0x200;
        actor->x15E = 0x4210;
        actor->forward = -0x10E;
        SPEED_Z(actor) = -0x10E;
        actor->action = 1;
        *(s32 *)((u8 *)actor + 0x78) = 0;
        BANK_TIME(actor) = 0;
        SLOW_TIME(actor) = 0;
        actor->prevAction = 0xFF;
        actor->routine++;
        break;
    case 1:
        break;
    case 2:
        actor->pos.x += 0xC;
        actor->fixed.x = actor->pos.x << 16;
        break;
    case 3:
        break;
    case 4:
        if (BANK_TIME(actor) < 0x40) {
            actor->rot.z -= 3;
            BANK_TIME(actor)++;
        }
        if (SLOW_TIME(actor) < 0x3C) {
            actor->forward -= 9;
            SPEED_Z(actor) -= 9;
            SLOW_TIME(actor)++;
        }
        Obj_move_by_heading(actor, actor->forward, 0, SPEED_Z(actor));
        break;
    }
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, 1, 0x2E);
        actor->prevAction = actor->action;
    } else if (actor->routine == 4) {
        Obj_anim_step_pose(actor);
        Obj_model_build_rot(actor);
    } else {
        Obj_anim_step(actor);
    }
    Obj_solid_add(actor, 1, -1, 0);
#undef SPEED_Z
#undef BANK_TIME
#undef SLOW_TIME
}

RODATA_FILE(02);
/* Byte 8 picks the mode. 0 loads the model and goes to 1, which only
   animates; 2 also moves it with side speed 0xC0. 3 rolls it for 64 frames
   and for 60 frames changes the speeds (forward -8, side +0x10) while moving;
   4 only animates. Then queues it as a solid object. The cue routines of
   scene 0x36 step it through modes 2 to 4. */
void Actor0A_r5_main(UpdateActor *actor) {
    M2C_UNK Obj_move_by_heading();
    M2C_UNK Obj_anim_step_pose();
    void Obj_model_build_rot();
#define speedZ (*(s16 *)((u8 *)actor + 0x48))
#define turnCount (*(s8 *)((u8 *)actor + 0xC))
#define speedCount (*(s8 *)((u8 *)actor + 0xD))

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    switch (actor->routine) {
    case 0:
        actor->flags |= 2;
        Obj_model_set_extra(actor, 0);
        *(s32 *)((u8 *)actor + 0x158) = 0x02000200;
        *(s32 *)((u8 *)actor + 0x15C) = 0x200;
        actor->x15E = 0x4210;
        *(s32 *)((u8 *)actor + 0x78) = 0;
        actor->forward = 0;
        speedZ = 0xC0;
        Obj_anim_set(actor, 1, 0x2E);
        actor->routine++;
        break;
    case 2:
        Obj_move_by_heading(actor, actor->forward, 0, speedZ);
        /* fallthrough */
    case 1:
        Obj_anim_step(actor);
        break;
    case 3:
        if (turnCount < 0x40) {
            actor->rot.z += 3;
            turnCount++;
        }
        if (speedCount < 0x3C) {
            actor->forward -= 8;
            speedZ += 0x10;
            speedCount++;
        }
        Obj_move_by_heading(actor, actor->forward, 0, speedZ);
        /* fallthrough */
    case 4:
        Obj_anim_step_pose(actor);
        Obj_model_build_rot(actor);
        break;
    }
    Obj_solid_add(actor, 1, -1, 0);
}
#undef speedZ
#undef turnCount
#undef speedCount

/* Mode 0 loads the model and clears the speeds. Mode 1 moves it 5 along -x
   each frame, carries the actor in the scene's slot 2 (at D_800C4C74) along
   with it and animates. Mode 2 only animates. */
void Actor0A_r6_main(UpdateActor *actor) {
    extern s32 D_800C4C74;
    void Obj_model_set_extra();
    void Obj_carry();

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    switch (actor->routine) {
    case 0:
        actor->flags |= 2;
        Obj_model_set_extra(actor, 0);
        *(s32 *)((u8 *)actor + 0x158) = 0x02000200;
        *(s32 *)((u8 *)actor + 0x15C) = 0x200;
        actor->x15E = 0x4210;
        *(s32 *)((u8 *)actor + 0x78) = 0;
        *(s16 *)((u8 *)actor + 0x44) = 0;
        *(s16 *)((u8 *)actor + 0x46) = 0;
        *(s16 *)((u8 *)actor + 0x48) = 0;
        *((u8 *)actor + 0xC) = 0;
        *((u8 *)actor + 0xD) = 0;
        Obj_anim_set(actor, 0, 0);
        actor->routine++;
        break;
    case 1:
        actor->pos.x -= 5;
        actor->fixed.x = actor->pos.x << 16;
        actor->fixed.y = actor->pos.y << 16;
        actor->fixed.z = actor->pos.z << 16;
        do {
            Obj_carry(D_800C4C74, actor);
        } while (0);
    case 2:
        Obj_anim_step(actor);
        break;
    }
}

extern void (*Actor0A_r7_act_tbl[])(void *);
void Obj_model_build_rot(void *);

/* Runs the action of byte 9, then keeps the position and angles (after the
   move, so the previous ones equal the current), advances the pose and builds
   the model. */
void Actor0A_r7_main(UpdateActor *actor) {
    Actor0A_r7_act_tbl[actor->step](actor);
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    Obj_anim_step_pose(actor);
    Obj_model_build_rot(actor);
}

extern u8 Scene_shot;
void Actor0A_r7_effect_spawn(u8 *actor);

/* Action 0: picks action 1 to 4 from the scene's shot number (5 gives 2 and 7
   gives 3, both also spawning 24 effects; 10 gives 4; anything else 1). Shots
   0 and 10 set the roll to 0x20 and 0x40. Places the actor at (0, -0x1F40, 0)
   and loads its model from the second model list. */
void Actor0A_r7_act_init(u8 *actor) {
    s32 choice;
    s32 roll;

    actor[0] |= 2;
    choice = 0;
    switch (*(u8 *)&Scene_shot) {
    case 5:
        choice = 1;
        ((void (*)(void *))Actor0A_r7_effect_spawn)(actor);
        break;
    case 7:
        choice = 2;
        ((void (*)(void *))Actor0A_r7_effect_spawn)(actor);
        break;
    case 10:
        roll = 0x40;
        choice = 3;
        goto store;
    case 0:
        roll = 0x20;
    store:
        *(s16 *)(actor + 0x58) = roll;
        break;
    }
    *(s16 *)(actor + 0x16) = -0x1F40;
    *(s16 *)(actor + 0x14) = 0;
    *(s16 *)(actor + 0x18) = 0;
    actor[9] = choice + 1;
    ((void (*)(void *, void *))Obj_model_set_extra)(actor, actor + 3);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 0, 0);
}

extern s16 Sin64_tbl[];
extern s32 Scene_cue_time;

/* Action 1: bobs up and down with the frame counter; when byte 0xC is set the
   roll also swings with the scene's cue time. */
void Actor0A_r7_act1(u8 *actor) {
    *(u16 *)(actor + 0x16) += Sin64_tbl[*(u16 *)0x1F800002 & 0x3F] >> 10;
    if (*(s8 *)(actor + 0xC) != 0) {
        *(u16 *)(actor + 0x58) -= Sin64_tbl[Scene_cue_time & 0x3F] >> 10;
    }
}

extern s16 Actor0A_r7_shake_tbl[];

/* Action 2: bobs, and shakes its roll between cue frames 10-25, 40-60 and
   70-90 (byte 0xC is set in those spans). */
void Actor0A_r7_act2(u8 *actor) {
    u16 frame;

    switch (Scene_cue_time) {
    case 0xA:
    case 0x28:
    case 0x46:
        actor[0xC]++;
        break;
    case 0x19:
    case 0x3C:
    case 0x5A:
        actor[0xC] = 0;
        break;
    }
    frame = *(u16 *)0x1F800002;
    *(s16 *)(actor + 0x16) += Sin64_tbl[frame & 0x3F] >> 10;
    if (*(s8 *)(actor + 0xC) != 0) {
        *(s16 *)(actor + 0x58) += Actor0A_r7_shake_tbl[frame & 3];
    }
}

extern s32 Scene_cue_time;

/* Action 3, by cue time: before frame 0x18 rolls by -4 a frame; before 0x38
   rolls by +6 and moves 0xA along x; after that moves 0x14 along x. */
void Actor0A_r7_act3(void *actor) {
    if (Scene_cue_time < 0x18) {
        M2C_FIELD(actor, u16 *, 0x58) = (u16) (M2C_FIELD(actor, u16 *, 0x58) - 4);
        return;
    }
    if (Scene_cue_time < 0x38) {
        M2C_FIELD(actor, u16 *, 0x58) = (u16) (M2C_FIELD(actor, u16 *, 0x58) + 6);
        M2C_FIELD(actor, u16 *, 0x14) = (u16) (M2C_FIELD(actor, u16 *, 0x14) + 0xA);
        return;
    }
    M2C_FIELD(actor, u16 *, 0x14) = (u16) (M2C_FIELD(actor, u16 *, 0x14) + 0x14);
}

/* Action 4, by cue time: before frame 0x64 moves 0x10 a frame along x; before
   0x7C rolls by -4 and moves 8 along x; after that moves -0x30 along z. */
void Actor0A_r7_act4(void *actor) {
    if (Scene_cue_time < 0x64) {
        M2C_FIELD(actor, u16 *, 0x14) = (u16) (M2C_FIELD(actor, u16 *, 0x14) + 0x10);
        return;
    }
    if (Scene_cue_time < 0x7C) {
        M2C_FIELD(actor, u16 *, 0x58) = (u16) (M2C_FIELD(actor, u16 *, 0x58) - 4);
        M2C_FIELD(actor, u16 *, 0x14) = (u16) (M2C_FIELD(actor, u16 *, 0x14) + 8);
        return;
    }
    M2C_FIELD(actor, u16 *, 0x18) = (u16) (M2C_FIELD(actor, u16 *, 0x18) - 0x30);
}

/* Action 5: first puts the actor at (0, -0x7D0, -0x4B0) with no rotation,
   then moves it 0x20 along -z each frame. */
void Actor0A_r7_act5(u8 *actor) {
    if (actor[0xA] == 0) {
        *(s16 *)(actor + 0x16) = -0x7D0;
        *(s16 *)(actor + 0x14) = 0;
        *(s16 *)(actor + 0x18) = -0x4B0;
        *(s16 *)(actor + 0x54) = 0;
        *(s16 *)(actor + 0x56) = 0;
        *(s16 *)(actor + 0x58) = 0;
        actor[0xA]++;
    }
    *(s16 *)(actor + 0x18) -= 0x20;
}

/* Action 6: first puts the actor at (0, -0x1F40, -0x1B58). Then by cue time:
   bobs before frame 0x6E, rolls by +3 before 0x86, rolls by -6 and moves -0xA
   along x before 0xA6, and after that moves -0x19 along x. */
void Actor0A_r7_act6(u8 *actor) {
    if (actor[0xA] == 0) {
        *(s16 *)(actor + 0x16) = -0x1F40;
        *(s16 *)(actor + 0x14) = 0;
        *(s16 *)(actor + 0x18) = -0x1B58;
        actor[0xA]++;
    }
    if (Scene_cue_time < 0x6E) {
        *(s16 *)(actor + 0x16) += Sin64_tbl[*(u16 *)0x1F800002 & 0x3F] >> 10;
    } else if (Scene_cue_time < 0x86) {
        *(s16 *)(actor + 0x58) += 3;
    } else if (Scene_cue_time < 0xA6) {
        *(s16 *)(actor + 0x58) -= 6;
        *(s16 *)(actor + 0x14) -= 0xA;
    } else {
        *(s16 *)(actor + 0x14) -= 0x19;
    }
}

u8 *Effect_alloc(void);

/* Spawns 24 effects of kind 0x1A, variant 1, each given the actor's id and a
   number from 0 to 23. */
void Actor0A_r7_effect_spawn(u8 *actor) {
    u32 i;
    u8 *effect;

    for (i = 0; i < 0x18; i++) {
        effect = Effect_alloc();
        if (effect != NULL) {
            effect[0] = 1;
            effect[2] = 0x1A;
            effect[3] = 1;
            effect[0xC] = actor[1];
            effect[0xD] = i;
        }
    }
}

u8 *Actor_alloc(void);
M2C_UNK Actor_free(s32);

#include "stage_trail_work.h"

/* Takes an actor slot and makes it a particle emitter (kind 0x12, variant 2) with 1 to 6 sources, one
 * for each 8-byte point starting at `data`. Which sources run is a bit mask in its byte 0xC, set to 0
 * here. Returns the actor or NULL. */
void *Actor12_masked_spawn(arg, count, data)
    void *arg;
    u8 count;
    s32 data;
{
    u8 *owner = arg;
    u8 *emitter;
    TrailWork *work;
    u8 i;
    u8 j;

    emitter = (u8 *)((void *(*)(void))Actor_alloc)();
    if (emitter == NULL) {
        return NULL;
    }
    if (count == 0 || count > 6) {
        ((void (*)(void *))Actor_free)(emitter);
        return NULL;
    }
    work = (TrailWork *)(emitter + 0x88);
    emitter[0] = 1;
    emitter[2] = 0x12;
    emitter[3] = 2;
    emitter[4] = 0;
    *(s32 *)(emitter + 0xC) = 0;
    *(s32 *)(emitter + 0x10) = 0;
    emitter[0x88] = 3;
    emitter[6] |= 0x20;
    emitter[0x89] = 0x3F;
    work->owner = owner[1];
    emitter[0x8B] = count;
    emitter[0x93] = 0;
    *(s32 *)(emitter + 0x98) = 0x2E808080;
    *(s32 *)(emitter + 0x94) = 0;
    for (i = 0; i < count; i++) {
        work->length[i] = 7;
        for (j = 0; j < 8; j++) {
            TrailPoint *point = &work->row[i].point[j];

            point->data = data;
            point->a = 0;
            point->b = 0;
            point->c = 0;
        }
        data += 8;
    }
    return emitter;
}

#include "stage_trail_work.h"
u8 *Actor_alloc(void);
/* Takes an actor slot and sets it up as a particle emitter (actor kind 0x12): variant 0 has 3 sources,
   variants 1 and 3 have 6, each with 8 particles. data is the address of the first source point; the next
   sources use the 8-byte points after it. Returns NULL when no slot is free or for any other variant. */
u8 *Actor12_spawn(u8 *owner, u8 style, s32 data) {
    u8 *effect;
    TrailWork *trail;
    u8 i;
    u8 j;

    effect = Actor_alloc();
    if (effect == NULL) {
        return NULL;
    }
    trail = (TrailWork *) (effect + 0x88);
    effect[0] = 1;
    effect[2] = 0x12;
    effect[4] = 0;
    effect[3] = style;
    *(s32 *) (effect + 0xC) = 0;
    switch ((s8) style) {
    case 0:
        effect[0x88] = 0;
        effect[0x8B] = 3;
        effect[0x93] = 1;
        *(s32 *) (effect + 0x98) = 0x2E808080;
        break;
    case 1:
        effect[0x88] = 1;
        effect[0x8B] = 6;
        effect[0x93] = 1;
        *(s32 *) (effect + 0x98) = 0x2E404040;
        break;
    case 3:
        effect[0x88] = 4;
        effect[0x8B] = 6;
        effect[0x93] = 2;
        *(s32 *) (effect + 0x98) = 0x2E404040;
        break;
    default:
        Actor_free(effect);
        return NULL;
    }
    trail->alpha = 0x3F;
    trail->owner = owner[1];
    trail->timer = 0;
    for (i = 0; i < trail->count; i++) {
        trail->length[i] = 7;
        for (j = 0; j < 8; j++) {
            TrailPoint *point = &trail->row[i].point[j];

            point->data = data;
            point->a = 0;
            point->b = 0;
            point->c = 0;
        }
        data += 8;
    }
    return effect;
}

/* Writes the low six bits of the value to byte 0x89 of a particle emitter: one bit for each source, set
   while its particles are drawn (0x3F when it is made). No caller is known. */
void Actor12_draw_mask_set(void *trail, s32 alpha) {
    M2C_FIELD(trail, s8 *, 0x89) = (s8) (alpha & 0x3F);
}

extern s32 (*D_8011AF14[])();

/* Runs the routine of the variant in byte 3, with the work block at 0x88. */
void Actor12_main(u8 *actor) {
    D_8011AF14[actor[3]](actor, actor + 0x88);
}

extern s16 Game_stage_life;
extern s16 Game_stage_life_max;
void Actor12_particle_run(u8 *arg0, s32 arg1, s32 arg2);

/* Variant 0: the lower the boss life gauge, the more sources run (none above 3/4, then 1, 2 and 3 at
 * 3/4, half and a quarter). Each running source gets one particle for every 8 of its level, which grows
 * to 0x40. */
void Actor12_boss_life_run(void *unused, u8 *emitter) {
    s16 max = Game_stage_life_max;
    u8 sources;
    u8 count;
    u8 i;
    u8 j;
    u8 *source;
    u8 *level;

    if (max / 4 >= Game_stage_life) {
        sources = 3;
    } else if (max / 2 >= Game_stage_life) {
        sources = 2;
    } else {
        sources = max / 4 * 3 >= Game_stage_life;
    }
    for (i = 0; i < sources; i++) {
        source = emitter + i;
        count = source[4] >> 3;
        for (j = 0; j < count; j++) {
            Actor12_particle_run(emitter, i, j);
        }
        level = emitter + i;
        if (level[4] < 0x40) {
            level[4]++;
        }
    }
}

RODATA_FILE(03);
void Actor12_particle_run();

typedef struct {
    u8 pad0[4];
    u8 frame, step;
    s16 timer;
    u8 pad8[8];
} Spark_80108794;

typedef struct {
    u8 delay;
    u8 pad1[3];
    u8 heat[6];
    u8 padA[10];
    Spark_80108794 sparks[6][8];
} Jets_80108794;

typedef struct {
    u8 pad0[0xC];
    u8 left, right;
} Switches_80108794;

/* Variant 1: six sources, switched by bits 0 to 2 of the actor's bytes 0xC and 0xD. It writes 1 or 2 to
 * byte 0 of the block before each source, which picks that side's particle motion (the struct calls the
 * byte `delay`). A source that is on grows to level 0x40 with one particle for every 8; one switched off
 * drops to 7 and its particles are cleared. */
void Actor12_sides_run(void *arg, void *arg1) {
    Switches_80108794 *switches = arg;
    Jets_80108794 *jets = arg1;
    u8 on = 0;
    u8 i;
    u8 j;
    u8 count;
    Spark_80108794 *spark;

    for (i = 0; i < 6; i++) {
        jets->delay = i < 3 ? 1 : 2;
        switch (i) {
        case 0:
            on = switches->left & 1;
            break;
        case 1:
            on = (switches->left >> 1) & 1;
            break;
        case 2:
            on = (switches->left >> 2) & 1;
            break;
        case 3:
            on = switches->right & 1;
            break;
        case 4:
            on = (switches->right >> 1) & 1;
            break;
        case 5:
            on = (switches->right >> 2) & 1;
            break;
        }
        if (on) {
            count = jets->heat[i] >> 3;
            for (j = 0; j < count; j++) {
                ((void (*)(void *, s32, s32))Actor12_particle_run)(jets, i, j);
            }
            if (jets->heat[i] < 0x40) {
                jets->heat[i]++;
            }
        } else if (jets->heat[i] >= 8) {
            jets->heat[i] = 7;
            for (j = 0; j < 8; j++) {
                spark = &jets->sparks[i][j];
                spark->frame = 0;
                spark->step = 0;
                spark->timer = 0;
            }
        }
    }
}

typedef struct { u8 pad0[4]; u8 a, b; s16 c; u8 pad8[8]; } Slot_80108958;
typedef struct {
    u8 pad0[3];
    u8 count;
    u8 level[0x10];
} Work_80108958;
typedef struct { u8 pad0[0xC]; u8 buttons; } Input_80108958;
#define WORK_80108958 ((Work_80108958 *)arg1)

/* Variant 2: each source runs while its bit in the actor's byte 0xC is set, growing to level 0x40 with one
 * particle for every 8. A source switched off drops to level 7 and its particles are cleared. */
void Actor12_masked_run(void *arg, u8 *arg1) {
    u8 on = 0;
    u8 i;
    u8 j;
    u8 n;
    Slot_80108958 *slot;

    for (i = 0; i < WORK_80108958->count; i++) {
        switch (i) {
        case 0: on = ((Input_80108958 *)arg)->buttons & 1; break;
        case 1: on = (((Input_80108958 *)arg)->buttons >> 1) & 1; break;
        case 2: on = (((Input_80108958 *)arg)->buttons >> 2) & 1; break;
        case 3: on = (((Input_80108958 *)arg)->buttons >> 3) & 1; break;
        case 4: on = (((Input_80108958 *)arg)->buttons >> 4) & 1; break;
        case 5: on = (((Input_80108958 *)arg)->buttons >> 5) & 1; break;
        }
        if (on) {
            n = WORK_80108958->level[i] >> 3;
            for (j = 0; j < n; j++) {
                ((void (*)(void *, s32, s32))Actor12_particle_run)(arg1, i, j);
            }
            if (WORK_80108958->level[i] < 0x40) {
                WORK_80108958->level[i]++;
            }
        } else if (WORK_80108958->level[i] >= 8) {
            WORK_80108958->level[i] = 7;
            for (j = 0; j < 8; j++) {
                slot = (Slot_80108958 *)(arg1 + ((i << 7) + 0x14) + (j << 4));
                slot->a = 0;
                slot->b = 0;
                slot->c = 0;
            }
        }
    }
}
#undef WORK_80108958

typedef struct { u8 pad0[4]; u8 length[8]; s32 ticks; } Trails_80108B14;

/* Variant 3: all six sources always run, each growing to level 0x40 with one particle for every 8, and
 * the block's frame count at 0xC goes up by one. */
void Actor12_all_run(s32 unused, u8 *emitter) {
    u8 i;
    u8 j;
    u32 count;

    for (i = 0; i < 6; i++) {
        j = 0;
        if (((Trails_80108B14 *)emitter)->length[i] >> 3) {
            count = ((Trails_80108B14 *)emitter)->length[i] >> 3;
            do {
                Actor12_particle_run(emitter, i, j);
                j++;
            } while (j < count);
        }
        if (((Trails_80108B14 *)emitter)->length[i] < 0x40) {
            ((Trails_80108B14 *)emitter)->length[i]++;
        }
    }
    *(s32 *)(emitter + 0xC) += 1;
}

/* Two-stage draw: the first handler gets the actor and the slot pointer; the second runs when bit slot of byte 1 is set. */
extern s32 (*Actor12_particle_move_tbl[])();
extern s32 (*Actor12_particle_draw_tbl[])();

/* Updates particle `arg2` of source `arg1`: moves it by the routine that block byte 0 picks, and draws it
 * with the routine of byte 0xB if the source's bit in byte 1 is set. */
void Actor12_particle_run(u8 *arg0, s32 arg1, s32 arg2) {
    u8 *s2;
    s32 s0;

    s0 = arg1 & 0xFF;
    s2 = arg0 + ((s0 << 7) + 0x14) + ((arg2 & 0xFF) << 4);
    Actor12_particle_move_tbl[(s8)arg0[0]](arg0, s2);
    if (((s32)arg0[1] >> s0) & 1) {
        Actor12_particle_draw_tbl[(s8)arg0[0xB]](s2, *(s32 *)(arg0 + 0x10));
    }
}

typedef struct { u16 x, y, z; } Point_80108C88;
typedef struct {
    Point_80108C88 *origin;
    u8 state, frame;
    s16 life;
    u16 size, x, y, z;
} Spark_80108C88;

/* Particle motion: starts near its source point, then rises and drifts toward +Z, growing, until its
 * life of about 0x40 frames ends and it starts again. */
void Actor12_particle_move_rise_z(s32 unused, Spark_80108C88 *spark) {
    s16 r = ((s32 (*)(void))rand)();

    if (spark->state == 0) {
        spark->state++;
        spark->life = 0x40 - (r & 7);
        spark->size = 0x40 - ((r >> 2) & 7);
        spark->frame = 0;
        spark->x = spark->origin->x - ((r >> 4) & 0x1F);
        spark->y = spark->origin->y;
        spark->z = spark->origin->z - ((r >> 6) & 0x1F);
    } else {
        spark->frame += 2;
        spark->life--;
        spark->size += 2;
        spark->y -= 8;
        spark->y -= r & 7;
        spark->z += 0x10;
        spark->z += (r >> 2) & 7;
        if (spark->life == 0) {
            spark->state = 0;
        }
    }
}

typedef struct {
    s16 x, y, z;
} Origin_80108D90;

typedef struct {
    Origin_80108D90 *origin;
    u8 state;
    u8 frame;
    s16 life;
    s16 size;
    s16 x, y, z;
} Spark_80108D90;

/* Particle motion: starts near its source point, then rises and drifts toward -X and +Z, growing, and
 * starts again when its life ends. */
void Actor12_particle_move_rise_minus_x(s32 unused, void *arg) {
#define spark ((Spark_80108D90 *)arg)
    s16 r = ((s32 (*)(void))rand)();
    u16 life;

    if (spark->state == 0) {
        spark->state++;
        spark->life = 0x40 - (r & 7);
        spark->size = 0xC4 - ((r >> 1) & 7);
        spark->frame = 0;
        spark->x = spark->origin->x - ((r >> 2) & 0x3F);
        spark->y = spark->origin->y;
        spark->z = spark->origin->z - ((r >> 4) & 0x3F);
    } else {
        life = spark->life - 1;
        spark->frame++;
        spark->life = life;
        spark->size += 3;
        spark->x -= 0xC;
        spark->x -= r & 7;
        spark->y -= 0xC;
        spark->y -= (r >> 2) & 7;
        spark->z += 0x10;
        spark->z += (r >> 4) & 7;
        if (spark->life == 0) {
            spark->state = 0;
        }
    }
}
#undef spark

extern int rand(void);
typedef struct { u16 x, y, z; } Point_80108EB8;
typedef struct {
    Point_80108EB8 *origin;
    u8 state, frame;
    s16 life;
    u16 size, x, y, z;
} Spark_80108EB8;

/* Particle motion: the mirror of the -X one; starts near its source point, rises and drifts toward +X and
 * +Z, growing, and starts again when its life ends. */
void Actor12_particle_move_rise_plus_x(s32 unused, Spark_80108EB8 *spark) {
    s16 r = rand();
    u16 life;

    if (spark->state == 0) {
        spark->state++;
        spark->life = 0x40 - (r & 7);
        spark->size = 0xC4 - ((r >> 2) & 7);
        spark->frame = 0;
        spark->x = spark->origin->x + ((r >> 4) & 0x3F);
        spark->y = spark->origin->y;
        spark->z = spark->origin->z - ((r >> 6) & 0x3F);
    } else {
        life = spark->life - 1;
        spark->frame++;
        spark->life = life;
        spark->size += 3;
        spark->x += 0xC;
        spark->x += r & 7;
        spark->y -= 0xC;
        spark->y -= (r >> 2) & 7;
        spark->z += 0x10;
        spark->z += (r >> 4) & 7;
        if (spark->life == 0) {
            spark->state = 0;
        }
    }
}

/* Particle motion: starts near its source point, then rises straight up, growing, and starts again when
 * its life ends. */
void Actor12_particle_move_rise(s32 unused, Spark_80108EB8 *spark) {
    s16 r = rand();

    if (spark->state == 0) {
        spark->state++;
        spark->life = 0x40 - (r & 7);
        spark->size = 0x40 - ((r >> 2) & 7);
        spark->frame = 0;
        spark->x = spark->origin->x - ((r >> 4) & 0x1F);
        spark->y = spark->origin->y;
        spark->z = spark->origin->z - ((r >> 6) & 0x1F);
    } else {
        spark->frame += 2;
        spark->life--;
        spark->size += 2;
        spark->y -= 8;
        spark->y -= r & 7;
        if (spark->life == 0) {
            spark->state = 0;
        }
    }
}

/* Particle motion: small and slow, rising one unit a frame. When its life ends it starts again, or stops
 * for good (state 2) once the block's frame count at 0xC is past 300. */
void Actor12_particle_move_rise_slow(void *emitter, void *particle) {
    s32 random;
    s32 bits;
    s32 state;
    u8 oldState;

    random = rand();
    oldState = M2C_FIELD(particle, u8 *, 4);
    state = oldState & 0xFF;
    if (state == 0) {
        M2C_FIELD(particle, u8 *, 4) = (u8) (oldState + 1);
        bits = random << 0x10;
        M2C_FIELD(particle, s16 *, 6) = (u16) (0x40 - (random & 3));
        M2C_FIELD(particle, s16 *, 8) = (s16) (7 - ((bits >> 0x12) & 1));
        M2C_FIELD(particle, u8 *, 5) = 0U;
        M2C_FIELD(particle, s16 *, 0xA) = (s16) (M2C_FIELD(M2C_FIELD(particle, void **, 0), u16 *, 0) - ((bits >> 0x14) & 3));
        M2C_FIELD(particle, u16 *, 0xC) = (u16) (M2C_FIELD(M2C_FIELD(particle, void **, 0), u16 *, 2) - ((bits >> 0x16) & 3));
        M2C_FIELD(particle, s16 *, 0xE) = (s16) (M2C_FIELD(M2C_FIELD(particle, void **, 0), u16 *, 4) - ((bits >> 0x18) & 3));
        return;
    } else if (state == 1) {
        M2C_FIELD(particle, u8 *, 5) = (u8) (M2C_FIELD(particle, u8 *, 5) + 1);
        M2C_FIELD(particle, s16 *, 6) = (u16) (M2C_FIELD(particle, s16 *, 6) - 1);
        M2C_FIELD(particle, u16 *, 0xC) = (u16) (M2C_FIELD(particle, u16 *, 0xC) - 1);
        if ((s16) M2C_FIELD(particle, s16 *, 6) == 0) {
            if (M2C_FIELD(emitter, s32 *, 0xC) >= 0x12D) {
                M2C_FIELD(particle, u8 *, 4) = 2U;
                return;
            }
            M2C_FIELD(particle, u8 *, 4) = 0U;
        } else {
            return;
        }
    }
}

s32 *Sprite_queue_alloc();

/* Particle drawing: queues a sprite with one fixed 32-pixel picture at the particle's position and size,
 * darker the older it is. */
void Actor12_particle_draw_fixed(u8 *particle, s32 color) {
    s32 *sprite = Sprite_queue_alloc();

    sprite[1] = color - particle[5] * 0x10101;
    sprite[2] = *(u16 *)(particle + 0xA) | (*(s16 *)(particle + 0xC) << 16);
    sprite[4] = *(s16 *)(particle + 0xE);
    sprite[7] = 0x1F40;
    sprite[3] = 0x3D480040;
    sprite[5] = 0x4E005F;
    sprite[9] = 0x1F5F;
    sprite[6] = *(u16 *)(particle + 8);
    sprite[8] = 8;
}

extern u8 Actor12_frame_u_tbl[];
s32 *Sprite_queue_alloc();
    s32 y;

/* Particle drawing: queues a sprite whose 32-pixel picture is picked by the life left, darker the older
 * it is. */
void Actor12_particle_draw_frames(u8 *particle, s32 color) {
    s32 u = Actor12_frame_u_tbl[(s16)M2C_FIELD(particle, u16 *, 6) >> 2];
    s32 *sprite = Sprite_queue_alloc();
    s32 y;

    sprite[1] = color - particle[5] * 0x10101;
    y = M2C_FIELD(particle, s16 *, 0xC) << 16;
    sprite[2] = M2C_FIELD(particle, u16 *, 0xA) | y;
    sprite[4] = M2C_FIELD(particle, s16 *, 0xE);
    sprite[3] = u | 0x3D480000;
    sprite[5] = (u + 0x1F) | 0x4E0000;
    sprite[7] = u | 0x1F00;
    sprite[9] = (u + 0x1F) | 0x1F00;
    sprite[6] = M2C_FIELD(particle, u16 *, 8);
    sprite[8] = 8;
}

/* Particle drawing: like the picture-by-life sprite but with another palette, and nothing is drawn for a
 * stopped particle (state 2 or more). */
void Actor12_particle_draw_frames_live(u8 *particle, s32 color) {
    s32 *sprite;
    s32 uv;

    if (particle[4] < 2) {
        uv = Actor12_frame_u_tbl[*(s16 *)(particle + 6) >> 2];
        sprite = Sprite_queue_alloc();
        sprite[1] = color - particle[5] * 0x10101;
        sprite[2] = *(u16 *)(particle + 0xA) | (*(s16 *)(particle + 0xC) << 16);
        sprite[4] = *(s16 *)(particle + 0xE);
        sprite[3] = uv | 0x3D480000;
        sprite[5] = (uv + 0x1F) | 0x2E0000;
        sprite[7] = uv | 0x1F00;
        sprite[9] = (uv + 0x1F) | 0x1F00;
        sprite[6] = *(u16 *)(particle + 8);
        sprite[8] = 8;
    }
}

typedef struct { s16 x, y, z, pad; } Vec_80102B28;
typedef struct { s32 x, y, z, pad; } Fixed_80102B28;
typedef struct {
    u8 flags, pad1[2], shown, pad4[4], routine, pad9[0xB];
    Vec_80102B28 pos;
    Fixed_80102B28 fixed;
    Vec_80102B28 prevPos;
    Fixed_80102B28 prevFixed;
    u8 pad44[0x10];
    Vec_80102B28 rot;
    Vec_80102B28 prevRot;
    u8 pad64[0x14];
    s32 x78;
    u8 pad7C[0x30];
    u8 action, prevAction;
} Actor_80102B28;
/* Driven by byte 7 of the scene work, which another actor of the scene sets to
   1, 2, 3 and 4. Mode 0 loads variant 1 and sets its roll; mode 1 waits for 1;
   modes 2 to 4 each change the roll every frame (add 0x3F, hold 0x1F4, take
   0xAB) until the byte is 2, 3 and 4. Mode 5 swaps to the variant 0 model and
   mode 6 goes on taking 0xAB from the roll. Then poses and builds the model. */
void Actor27_r1_main(void *arg) {
    extern u8 Scene_work[];
    extern M2C_UNK Obj_anim_step_pose();
    extern s32 Obj_anim_set_pose();
    Actor_80102B28 *actor = arg;
    u8 *scene = Scene_work;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    switch (actor->routine) {
    case 0:
        actor->shown = 1;
        actor->flags |= 2;
        Obj_model_set(actor, &actor->shown);
        *(s32 *)((u8 *)actor + 0x158) = 0x2000200;
        *(s32 *)((u8 *)actor + 0x15C) = 0x200;
        *(s16 *)((u8 *)actor + 0x15E) = 0x4210;
        actor->x78 = 0;
        actor->action = 0;
        actor->prevAction = 0xFF;
        actor->rot.z = -0x13F;
        actor->routine++;
        break;
    case 1:
        if (scene[7] == 1) {
            actor->routine++;
        }
        break;
    case 2:
        actor->rot.z += 0x3F;
        if (scene[7] == 2) {
            actor->routine++;
        }
        break;
    case 3:
        actor->rot.z = 0x1F4;
        if (scene[7] == 3) {
            actor->routine++;
        }
        break;
    case 4:
        actor->rot.z -= 0xAB;
        if (scene[7] == 4) {
            actor->routine++;
        }
        break;
    case 5:
        actor->shown = 0;
        Obj_model_set(actor, &actor->shown);
        *(s32 *)((u8 *)actor + 0x158) = 0x2000200;
        *(s32 *)((u8 *)actor + 0x15C) = 0x200;
        *(s16 *)((u8 *)actor + 0x15E) = 0x4210;
        actor->x78 = 0;
        actor->action = 0;
        actor->prevAction = 0xFF;
        actor->routine++;
    case 6:
        actor->rot.z -= 0xAB;
        break;
    }
    if (actor->action != actor->prevAction) {
        Obj_anim_set_pose(actor, actor->action, 0);
    } else {
        Obj_anim_step_pose(actor, actor->action);
    }
    Obj_model_build_rot(actor);
}

RODATA_FILE(04);
/* Mode 0 loads variant 1. Mode 1 swings the roll through the table, whose loop
   is 0x44 entries: from entry 0x38 to the end of the loop, one full loop, and
   then up to entry 0x66. Mode 2 asks for animation 8; mode 3 waits for byte
   0xA4 to be 8, then swaps to the variant 0 model; mode 4 does nothing more.
   Byte 0xD chooses between posing with a model rebuild and plain animation. */
void Actor27_r2_main(u8 *actor) {
    typedef struct { s16 x, y, z, w; } Pos;
    typedef struct { s32 x, y, z, w; } Fixed;
    extern u16 Actor27_r2_roll_tbl[];
    void Obj_anim_set_pose();
    M2C_UNK Obj_anim_step_pose();

    *(Pos *)(actor + 0x2C) = *(Pos *)(actor + 0x14);
    *(Fixed *)(actor + 0x34) = *(Fixed *)(actor + 0x1C);
    *(Pos *)(actor + 0x5C) = *(Pos *)(actor + 0x54);
    actor[0xAD] = actor[0xAC];
    switch (actor[8]) {
    case 0:
        actor[3] = 1;
        actor[0] |= 2;
        ((void (*)())Obj_model_set)(actor, actor + 3);
        *(s32 *)(actor + 0x158) = 0x2000200;
        *(s32 *)(actor + 0x15C) = 0x200;
        *(s16 *)(actor + 0x15E) = 0x4210;
        *(s32 *)(actor + 0x78) = 0;
        actor[0xAC] = 0;
        actor[0xAD] = 0xFF;
        actor[0xC] = 0;
        actor[0xD] = 1;
        actor[0xE] = 0x38;
        actor[0xF] = 0;
        actor[8]++;
    case 1:
        *(s16 *)(actor + 0x58) = Actor27_r2_roll_tbl[*(s8 *)(actor + 0xE)] - 0x222;
        (*(s8 *)(actor + 0xE))++;
        if (*(s8 *)(actor + 0xF) < 2) {
            if (*(s8 *)(actor + 0xE) == 0x44) {
                actor[0xE] = 0;
                actor[0xF]++;
            }
        } else {
            if (*(s8 *)(actor + 0xE) == 0x67) {
                actor[8]++;
            }
        }
        break;
    case 2:
        actor[0xAC] = 8;
        actor[0xC] = 0;
        actor[0xD] = 0;
        actor[8]++;
        break;
    case 3:
        if (actor[0xA4] == 8) {
            actor[3] = 0;
            ((void (*)())Obj_model_set)(actor, actor + 3);
            *(s32 *)(actor + 0x158) = 0x2000200;
            *(s32 *)(actor + 0x15C) = 0x200;
            *(s16 *)(actor + 0x15E) = 0x4210;
            *(s32 *)(actor + 0x78) = 0;
            actor[0xAC] = 8;
            actor[0xAD] = 0xFF;
            actor[0xC] = 8;
            actor[8]++;
        }
        break;
    case 4:
        break;
    }
    if (actor[0xAC] != actor[0xAD]) {
        if (*(s8 *)(actor + 0xD) == 0) {
            Obj_anim_set(actor, actor[0xAC], *(s8 *)(actor + 0xC));
        } else {
            Obj_anim_set_pose(actor, actor[0xAC], *(s8 *)(actor + 0xC));
            Obj_model_build_rot(actor);
        }
    } else {
        if (*(s8 *)(actor + 0xD) == 0) {
            Obj_anim_step((UpdateActor *)actor);
        } else {
            Obj_anim_step_pose(actor);
            Obj_model_build_rot(actor);
        }
    }
}

/* Runs the routine for the action byte. */
void Actor27_r5_main(u8 *obj) {
    Actor27_r5_act_tbl[obj[0x9]](obj);
}

/* Action 0: sets the scale and colour, loads the model, starts animation 1 and
   goes to action 1. */
void Actor27_r5_act_init(u8 *actor) {
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x42100200;
    actor[0] |= 2;
    Obj_model_set(actor, 0);
    Obj_anim_set(actor, 1, 0);
    actor[9]++;
}

/* Action 1: starts animation 2 at cue frames 0x14 and 0x50 and animation 3 at
   frame 0x64, and advances the animation every call. */
void Actor27_r5_act1(UpdateActor *actor) {
    switch (Scene_cue_time) {
    case 0x14:
    case 0x50:
        Obj_anim_set(actor, 2, 0);
        break;
    case 0x64:
        Obj_anim_set(actor, 3, 0);
        break;
    }
    Obj_anim_step(actor);
}

typedef struct {
    u8 pad00[4];
    u16 flags;      /* 0x04 */
    u16 random;     /* 0x06 */
    u16 color;      /* 0x08 */
    u8 pad0A[2];
    s16 frame;      /* 0x0C, step in the sway table, or -1 when not swaying */
    u8 pad0E[0x1A];
    s32 hit;        /* 0x28 */
} FlyWork_80103108;

/* Keeps the last pose, puts a random number in the work block and runs the
   mode routine. With animation 0 it leans the roll to the side it moves in x,
   or when the forward word is 0 levels off and then follows the roll table;
   it poses and rebuilds the model. Other animations play normally. Adds its
   hit sphere (radius 0xDC) and clears the hit word. */
void Actor32_r3_main(UpdateActor *actor) {
    extern void (*Actor32_r3_mode_tbl[])();
    extern u16 Actor32_r3_idle_roll_tbl[];
    M2C_UNK Obj_anim_set_pose();
    M2C_UNK Obj_anim_step_pose();
    FlyWork_80103108 *work;
    s32 side;

    saveActorPose(actor);
    work = (FlyWork_80103108 *)((u8 *)actor + 0x308);
    work->random = rand();
    Actor32_r3_mode_tbl[actor->routine](actor, work);
    if (actor->action == 0) {
        if (actor->forward == 0) {
            if (work->frame == -1) {
                if (actor->rot.z != 0) {
                    if (actor->rot.z > 0) {
                        actor->rot.z -= 8;
                    } else {
                        actor->rot.z += 8;
                    }
                }
                if (actor->rot.z == 0) {
                    if (!(actor->options & 1)) {
                        work->frame = (work->random >> 4) & 3;
                    } else {
                        work->frame = ((work->random >> 6) & 3) + 0x12;
                    }
                }
            } else {
                actor->rot.z = Actor32_r3_idle_roll_tbl[work->frame % 36];
                work->frame = (work->frame + 1) & 0x7FFF;
            }
        } else {
            if (actor->forward < 0) {
                if (actor->rot.z >= -0x5F) {
                    actor->rot.z -= 8;
                }
            } else {
                if (actor->rot.z < 0x60) {
                    actor->rot.z += 8;
                }
            }
            work->frame = -1;
        }
        if (actor->prevAction != actor->action) {
            ((void (*)(void *, s32, s32))Obj_anim_set_pose)(actor, actor->action, 0);
        } else {
            ((void (*)(void *))Obj_anim_step_pose)(actor);
        }
        Obj_model_build_rot(actor);
    } else {
        if (actor->prevAction != actor->action) {
            Obj_anim_set(actor, actor->action, 0);
        } else {
            Obj_anim_step(actor);
        }
    }
    side = (work->flags * 8) & 0x80;
    Hit_sphere_add((u8 *)actor + 0x180, 0xDC, 0, 0x8000, actor->x1, &work->hit, work->color | 0x5880000, 0x800000,
                  side);
    work->hit = 0;
}

#include "stage_rot_801033e4.h"
/* Mode 0: clears the work block, sets up its sight probe, takes the attack and
   the life (times 16) from the actor kind's parameter row, loads the model,
   sets the body box and goes to mode 1. */
void Actor32_r3_init(u8 *actor, u8 *work) {
    extern u8 **Actor_param_tbl;
    extern u8 Actor32_r3_body_box[];
    void Sight_probe_init();
    void Obj_model_set();
    s32 life;

    *(s16 *)(work + 0x4) = 0;
    *(s16 *)(work + 0xE) = 0;
    *(s16 *)(work + 0x10) = 0;
    *(s16 *)(work + 0xA) = 0;
    *(s16 *)(work + 0xC) = -1;
    *(s16 *)(work + 0x8) = Actor_param_tbl[actor[2]][0xA];
    *(s16 *)(work + 0x18) = 0;
    *(s16 *)(work + 0x16) = 0;
    *(s16 *)(work + 0x14) = 0;
    *(s16 *)(work + 0x12) = 0;
    *(s16 *)(work + 0x1A) = 0;
    *(s16 *)(work + 0x1C) = 0;
    *(s16 *)(work + 0x1E) = 0;
    *(s16 *)(work + 0x24) = 0;
    *(s16 *)(work + 0x22) = 0;
    *(s16 *)(work + 0x20) = 0;
    *(s32 *)(work + 0x28) = 0;
    *(s32 *)(work + 0x2C) = 0;
    Sight_probe_init(work + 0x30, 0, 0);
    actor[0] |= 2;
    ((void (*)(u8 *, s32))Obj_model_set)(actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x42100200;
    actor[0xAD] = 0xFF;
    *(s32 *)(actor + 0x64) = 0;
    actor[0xAC] = 0;
    ((Rot_801033E4 *)(actor + 0x44))->z = 0;
    ((Rot_801033E4 *)(actor + 0x44))->y = 0;
    ((Rot_801033E4 *)(actor + 0x44))->x = 0;
    life = Actor_param_tbl[actor[2]][0xC];
    *(u8 **)(actor + 0x78) = Actor32_r3_body_box;
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
    *(s16 *)(actor + 0x6E) = life << 4;
    *(s16 *)(actor + 0xB0) = life << 4;
    *(s16 *)(actor + 0xB2) = life << 4;
}

void Actor32_r3_damage_take(u8 *actor, u8 *body);
extern s32 (*Actor32_r3_act_tbl[])();

/* Mode 1: takes damage once work flag 2 is on; picks the animation (byte 0xAC,
   0 to 3) from flags 4, 0x10 and 0x20; runs the action. When the action sets
   flag 1: action 0 goes on to action 1 and action 1 to mode 2. */
void Actor32_r3_play(u8 *actor, u8 *work) {
    if (*(u16 *)(work + 4) & 2) {
        Actor32_r3_damage_take(actor, work);
    }
    switch (actor[0xAC]) {
    case 0:
        if (*(u16 *)(work + 4) & 0x20) {
            actor[0xAC] = 2;
        } else if (*(u16 *)(work + 4) & 4) {
            actor[0xAC] = 1;
        }
        break;
    case 1:
        if (*(u16 *)(work + 4) & 0x10) {
            *(u16 *)(work + 4) &= 0xFFFB;
            actor[0xAC] = 0;
        } else if (*(u16 *)(work + 4) & 0x20) {
            actor[0xAC] = 2;
        } else if (*(s8 *)(actor + 0xA7) == -1) {
            if (*(u16 *)(work + 4) & 4) {
                actor[0xAC] = 1;
                actor[0xAD] = 0xFF;
            } else {
                actor[0xAC] = 0;
            }
        }
        break;
    case 2:
        if (*(s8 *)(actor + 0xA7) == -1) {
            actor[0xAC] = 3;
        }
        break;
    }
    Actor32_r3_act_tbl[actor[9]](actor, work);
    if (*(u16 *)(work + 4) & 1) {
        switch (actor[9]) {
        case 0:
            actor[9] = 1;
            *(s16 *)(actor + 0xA) = 0;
            break;
        case 1:
            actor[8] = 2;
            actor[9] = 0;
            *(s16 *)(actor + 0xA) = 0;
            break;
        default:
            *(s16 *)(actor + 0xA) = 0;
            break;
        }
        *(u16 *)(work + 4) &= 0xFFFE;
    }
}

/* Mode 2: sets its own bit (byte 0xC) in byte 0xC of the leader named by the
   first word of the work block, then frees the actor. */
void Actor32_r3_free(u8 *actor, u8 **work) {
    u8 *leader = *work;

    leader[0xC] |= 1 << *(s8 *)(actor + 0xC);
    ((void (*)(void *))Actor_free)(actor);
}

M2C_UNK Sight_probe_check(s32, void *);
M2C_UNK Actor32_r3_shot_pair_spawn(void *, void *);
extern s32 (*Actor32_r3_fly_step_tbl[])();

/* Action 0: runs the sight probe and the flight step of byte 0xA. Animation 1
   clears flag 8; while flag 8 is on it fires a pair of shots every fourth
   frame. */
void Actor32_r3_act_fly(void *actor, void *work) {
    Sight_probe_check(work + 0x30, actor);
    Actor32_r3_fly_step_tbl[M2C_FIELD(actor, u8 *, 0xA)](actor, work);
    if (M2C_FIELD(actor, u8 *, 0xAC) == 1) {
        M2C_FIELD(work, u16 *, 4) = (u16) (M2C_FIELD(work, u16 *, 4) & 0xFFF7);
    }
    if (M2C_FIELD(work, u16 *, 4) & 8) {
        if (!(M2C_FIELD(work, u16 *, 0xA) & 3)) {
            Actor32_r3_shot_pair_spawn(actor, work);
        }
        M2C_FIELD(work, u16 *, 0xA) = (u16) (M2C_FIELD(work, u16 *, 0xA) + 1);
        return;
    }
    M2C_FIELD(work, u16 *, 0xA) = 0U;
}

M2C_UNK Obj_move_by_heading(void *, s16, s16, s16);

typedef struct {
    u8 pad00[0xA];
    u8 step;
    u8 pad0B[0x14 - 0xB];
    ActorVector pos;
    u8 pad1C[0x44 - 0x1C];
    s16 speedX, speedY, speedZ;
} Flyer_801037B4;

typedef struct {
    u8 pad00[4];
    u16 flags;
    u8 pad06[0xE - 6];
    s16 timer;
} FlyerWork_801037B4;

typedef struct {
    u8 kind, x1, life, type;
    u8 pad04[0x38 - 4];
    ActorVector pos;
} Puff_801037B4;

/* Action 1, the death: spawns a blast (variant 0x41). With z below 0x400 it
   first slides aside until it is past x 0x600 or z 0x400 and blasts again.
   Then it drops while moving backward, faster after 60 frames, and sets flag 1
   once y reaches -0x7F. */
void Actor32_r3_act_die(Flyer_801037B4 *actor, FlyerWork_801037B4 *work) {
    Puff_801037B4 *blast;

    switch (actor->step) {
    case 0:
        blast = (Puff_801037B4 *)Effect_alloc();
        if (blast != NULL) {
            blast->kind = 5;
            blast->life = 0x80;
            blast->type = 0x41;
            blast->pos = actor->pos;
        }
        work->timer = 0;
        if (actor->pos.z < 0x400) {
            actor->speedY = 0;
            if (actor->pos.x < 0) {
                actor->speedX = -0x100;
            } else {
                actor->speedX = 0x100;
            }
            actor->speedZ = -0x80;
            actor->speedY = 0;
            actor->step = 1;
        } else {
            work->flags |= 0x20;
            actor->speedY = 0x80;
            actor->speedZ = -0x200;
            actor->speedX = 0;
            actor->step = 2;
        }
        break;
    case 1:
        Obj_move_by_heading(actor, actor->speedZ, 0, actor->speedX);
        if (__builtin_abs(actor->pos.x) > 0x600 || actor->pos.z >= 0x400) {
            blast = (Puff_801037B4 *)Effect_alloc();
            if (blast != NULL) {
                blast->kind = 5;
                blast->life = 0x80;
                blast->type = 0x41;
                blast->pos = actor->pos;
            }
            work->flags |= 0x20;
            actor->speedY = 0x80;
            actor->speedZ = -0x200;
            actor->speedX = 0;
            actor->step = 2;
        }
        break;
    case 2:
        actor->speedY += 4;
        if (work->timer == 0x3C) {
            actor->speedZ = -0x400;
        }
        work->timer++;
        Obj_move_by_heading(actor, actor->speedZ, actor->speedY, 0);
        if (actor->pos.y >= -0x7F) {
            work->flags |= 1;
        }
        break;
    }
}

RODATA_FILE(05);
#include "stage_escort_801039e0.h"

/* Flight step 0, the entrance, run by the sub-step in byte 0xB. Waits for the
   leader, moves along -z for 0x60 frames, is put at the z of its place (byte
   0xC) in the formation, climbs to y -0x800, waits for the leader again,
   drifts apart, becomes hittable (flag 2), waits its turn, plays sound 0x1A0
   and goes to the next flight step. If the leader's byte 0xE is above 0 in
   sub-steps 1 to 5, it waits for that byte to be 2 and is put at the raised
   position at once. */
void Actor32_r3_fly_enter(void *arg0, void *arg1) {
#define actor ((EscortActor_801039E0 *)arg0)
#define work ((EscortWork_801039E0 *)arg1)
    M2C_UNK Sound_call2(M2C_UNK, void *);

    if (actor->step != 0 && actor->step < 6) {
        if (work->leader->cue > 0) {
            actor->step = 6;
        }
    }
    switch (actor->step) {
    case 0:
        actor->speedX = 0;
        work->timer = 0;
        work->wait = 0;
        actor->step++;
    case 1:
        if (work->leader->routine == 2) {
            actor->step++;
        }
        break;
    case 2:
        actor->z -= 0x80;
        if (++work->timer == 0x60) {
            actor->y = 0;
            switch (actor->place) {
            case 1:
                actor->z = 0xA00;
                break;
            case 0:
                actor->z = 0x800;
                break;
            case 2:
                actor->z = 0xA00;
                break;
            case 3:
            case 4:
                actor->z = 0xC00;
                break;
            }
            if (actor->place == 0) {
                work->timer = 0;
                work->wait = 0x10;
            } else if (actor->place == 1 || actor->place == 2) {
                work->timer = 8;
                work->wait = 8;
            } else {
                work->timer = 0x10;
                work->wait = 0;
            }
            actor->step++;
        }
        break;
    case 3:
        if (work->timer == 0) {
            actor->step++;
        } else {
            work->timer--;
        }
        break;
    case 4:
        actor->y -= 0x10;
        if (actor->y <= -0x800) {
            actor->y = -0x800;
            actor->step++;
        } else if (actor->speedY >= 3) {
            actor->speedY--;
        }
        break;
    case 5:
        if (work->wait == 0) {
            actor->step = 8;
        } else {
            work->wait--;
        }
        break;
    case 6:
        if (work->leader->cue == 2) {
            actor->step++;
        }
        break;
    case 7:
        actor->y = 0;
        switch (actor->place) {
        case 1:
            actor->z = 0xA00;
            break;
        case 0:
            actor->z = 0x800;
            break;
        case 2:
            actor->z = 0xA00;
            break;
        case 3:
        case 4:
            actor->z = 0xC00;
            break;
        }
        actor->y = -0x800;
        actor->step++;
        break;
    case 8:
        if (work->leader->routine == 3) {
            work->timer = 0x80;
            actor->speedY = 4;
            switch (actor->place) {
            case 0:
                actor->speedX = 0;
                actor->speedZ = 0;
                break;
            case 1:
                actor->speedX = 4;
                actor->speedZ = 0;
                break;
            case 2:
                actor->speedX = -4;
                actor->speedZ = 4;
                break;
            case 3:
                actor->speedX = 8;
                actor->speedZ = 4;
                break;
            case 4:
                actor->speedX = -8;
                actor->speedZ = 8;
                break;
            }
            actor->step++;
        }
        break;
    case 9:
        if (work->timer == 0) {
            actor->speedX = 0;
            actor->speedZ = 0;
            actor->speedY = 0;
            actor->step++;
        } else {
            actor->x += actor->speedX;
            actor->y += actor->speedY;
            actor->z += actor->speedZ;
            work->timer--;
        }
        break;
    case 10:
        work->flags |= 2;
        actor->speedX = actor->speedY = actor->speedZ = 0;
        work->timer = work->x12 = work->x14 = work->x16 = 0;
        work->wait = actor->place * 0x40;
        actor->step++;
        break;
    case 11:
        if (work->wait == 0) {
            Sound_call2(0x1A0, &actor->x);
            actor->speedZ = 0;
            work->x1C = work->x6 & 0xF00;
            actor->phase++;
            actor->step = 0;
        } else {
            actor->speedZ = -8;
            work->wait--;
        }
        actor->z += actor->speedZ;
        break;
    }
    actor->fixedX = actor->x << 16;
    actor->fixedY = actor->y << 16;
    actor->fixedZ = actor->z << 16;
#undef actor
#undef work
}

#include "stage_circle_80103e6c.h"

/* Flight step 1: flies a circle whose radius and speed along z follow a timed
   script of 0x140 frames, firing (flag 8) at times. Then it either goes on to
   the next flight step or starts over. Plays sound 0x150 when the player comes
   near. */
void Actor32_r3_fly_circle(CircleActor_80103E6C *actor, CircleBody_80103E6C *work) {
    extern M2C_UNK Sound_call2(M2C_UNK, void *);
    extern s32 rcos(s16);
    extern s32 rsin(s16);

    switch (actor->step) {
    case 0:
        work->frame = 0;
        work->unk10 = 0;
        work->radius = 0;
        work->accel = 0;
        work->widen = 0;
        if (work->kind & 1) {
            work->turn = (work->kind >> 2) & 7;
        } else {
            work->turn = -((work->kind >> 4) & 7);
        }
        actor->step++;
    case 1:
        if (work->frame < 0x140) {
            switch (work->frame) {
            case 0:
                work->accel = -1;
                work->widen = 0x14;
                break;
            case 0x20:
                work->accel = 0;
                break;
            case 0x40:
                work->widen = 0;
                break;
            case 0x60:
                work->widen = -0x14;
                break;
            case 0x80:
                work->accel = 1;
                break;
            case 0xA0:
                work->flags |= 0x40;
                break;
            case 0xC0:
                work->accel = 0;
                break;
            case 0xE0:
                work->widen = 0;
                break;
            case 0x100:
                work->widen = 0x14;
                break;
            case 0x120:
                work->accel = -1;
                break;
            }
            work->angle += work->turn;
            work->frame++;
        } else {
            work->accel = 0;
            work->widen = 0;
            work->flags |= 0x40;
            if (actor->phase < 3 && actor->ready != 0) {
                actor->routine++;
            }
            actor->step = 0;
        }
        break;
    }
    actor->speedZ += work->accel;
    actor->z += actor->speedZ;
    work->radius += work->widen;
    actor->x = (work->radius * rsin(work->angle)) >> 12;
    actor->y = ((work->radius * rcos(work->angle)) >> 12) - 0x600;
    actor->side = actor->x > actor->beforeX ? 1 : -1;
    if (work->flags & 0x40) {
        if (work->frame == 0xA1) {
            actor->x = 0;
            actor->y = -0x600;
            actor->z = -0x800;
        } else {
            actor->x = 0;
            actor->y = -0x600;
            actor->z = 0x800;
        }
        work->flags &= 0xFFBF;
    }
    actor->fixedX = actor->x << 16;
    actor->fixedY = actor->y << 16;
    actor->fixedZ = actor->z << 16;
    if (actor->z < 0x300) {
        work->flags &= 0xFFF7;
    } else if ((work->kind & 1) && actor->y < -0x600) {
        work->flags |= 8;
    }
    if (actor->distance <= 0x8FFFF && !(work->flags & 0x80)) {
        work->flags |= 0x80;
        Sound_call2(0x150, &actor->x);
    }
    if (actor->distance > 0x240000) {
        work->flags &= 0xFF7F;
    }
}

typedef struct {
    u8 pad00[0xA];
    u8 phase;
    u8 step;
    u8 pad0C;
    s8 mirrored;
    u8 pad0E[6];
    s16 x;
    s16 y;
    s16 z;
    u8 pad1A[2];
    s32 fixedX;
    s32 fixedY;
    s32 fixedZ;
    u8 pad28[0x1C];
    s16 speedX;
    s16 speedY;
    s16 speedZ;
} Actor_8010421C;

typedef struct {
    u8 pad00[0xF];
    s8 waiting;
} Parent_8010421C;

typedef struct {
    Parent_8010421C *parent;
    u16 flags;
    u8 pad06[8];
    s16 timer;
    s16 count;
    s16 pushX;
    s16 pushY;
    s16 pushZ;
} Work_8010421C;

/* Flight step 2: pushes the actor along a fixed curve (x mirrored by byte 0xD)
   for 0x40 frames, counts down the leader's byte 0xF and waits until it
   reaches 0, then shifts down (up when byte 0xD is set) for 0x28 frames and
   goes to the next flight step. */
void Actor32_r3_fly_curve(void *arg0, void *arg1) {
    Actor_8010421C *actor = arg0;
    Work_8010421C *work = arg1;

    switch (actor->step) {
    case 0:
        work->flags &= 0xFFF7;
        work->timer = work->count = 0;
        actor->speedX = actor->speedY = actor->speedZ = 0;
        actor->step++;
    case 1:
        if (work->timer < 0x40) {
            switch (work->timer) {
            case 0:
                work->pushX = actor->mirrored == 0 ? -1 : 1;
                work->pushY = -1;
                work->pushZ = 2;
                break;
            case 0xC:
                work->pushZ = 0;
                break;
            case 0x10:
                work->pushX = 0;
                work->pushY = 0;
                break;
            case 0x20:
                work->pushY = 1;
                break;
            case 0x30:
                work->pushX = actor->mirrored == 0 ? 1 : -1;
                work->pushY = 0;
                break;
            case 0x34:
                work->pushZ = -2;
                break;
            }
            work->timer++;
        } else {
            work->pushX = 0;
            work->pushY = 0;
            work->pushZ = 0;
            work->parent->waiting--;
            actor->step++;
        }
        break;
    case 2:
        if (work->parent->waiting <= 0) {
            work->timer = 0;
            actor->step++;
        }
        break;
    case 3:
        if (work->timer < 0x28) {
            switch (work->timer) {
            case 0:
                work->pushY = actor->mirrored == 0 ? 1 : -1;
                break;
            case 8:
                work->pushY = 0;
                break;
            case 0x20:
                work->pushY = actor->mirrored == 0 ? -1 : 1;
                break;
            }
            work->timer++;
        } else {
            work->pushY = 0;
            actor->step++;
        }
        break;
    case 4:
        actor->phase++;
        actor->step = 0;
        break;
    }
    actor->speedX += work->pushX;
    actor->speedY += work->pushY;
    actor->speedZ += work->pushZ;
    actor->x += actor->speedX;
    actor->y += actor->speedY;
    actor->z += actor->speedZ;
    actor->fixedX = actor->x << 16;
    actor->fixedY = actor->y << 16;
    actor->fixedZ = actor->z << 16;
}

#include "stage_sway_80104498.h"

/* Flight step 3, repeated: runs one of two acceleration scripts (by bit 0 of
   the work block's word 6), then a 0x50 frame script that crosses to the other
   side in x with fire (flag 8) on. Each script starts by noting a point at x
   0x300 on the other side, 0x200 higher from the left and lower from the
   right, and the actor is put there when the script ends. Plays sound 0x150
   when the player comes near. */
void Actor32_r3_fly_sway(SwayActor_80104498 *actor, SwayBody_80104498 *work) {
    extern M2C_UNK Sound_call2(M2C_UNK, void *);
    extern void Actor32_r3_fly_sway_script1();
    extern void Actor32_r3_fly_sway_script2();

    switch (actor->step) {
    case 0:
        work->frame = 0;
        work->accelX = 0;
        work->accelY = 0;
        work->accelZ = 0;
        if (actor->x < 0) {
            work->homeX = 0x300;
            work->homeY = actor->y - 0x200;
        } else {
            work->homeX = -0x300;
            work->homeY = actor->y + 0x200;
        }
        work->homeZ = actor->z;
        work->mirrored = work->kind & 1;
        actor->step++;
    case 1:
        if (work->mirrored == 0) {
            Actor32_r3_fly_sway_script1(actor, work);
        } else {
            Actor32_r3_fly_sway_script2(actor, work);
        }
        break;
    case 2:
        if (work->frame < 0x50) {
            switch (work->frame) {
            case 0:
                if (actor->x < 0) {
                    work->accelX = 1;
                    work->accelY = 0;
                    work->homeX = 0x300;
                    work->homeY = actor->y - 0x200;
                } else {
                    work->accelX = -1;
                    work->accelY = 0;
                    work->homeX = -0x300;
                    work->homeY = actor->y + 0x200;
                }
                work->homeZ = actor->z;
                break;
            case 8:
                work->flags |= 8;
                break;
            case 0x20:
                work->accelX = 0;
                if (actor->x < 0) {
                    work->accelY = -1;
                } else {
                    work->accelY = 1;
                }
                break;
            case 0x30:
                if (actor->x < 0) {
                    work->accelX = 1;
                    work->accelY = 0;
                } else {
                    work->accelX = -1;
                    work->accelY = 0;
                }
                break;
            case 0x40:
                if (actor->x < 0) {
                    work->accelY = -1;
                } else {
                    work->accelY = 1;
                }
                break;
            case 0x48:
                work->flags &= 0xFFF7;
                break;
            }
            work->frame++;
        } else {
            work->accelX = 0;
            work->accelY = 0;
            work->accelZ = 0;
            work->frame = 0;
            work->flags |= 0x40;
            actor->step = 0;
        }
        break;
    }
    actor->speedX += work->accelX;
    actor->speedY += work->accelY;
    actor->speedZ += work->accelZ;
    actor->x += actor->speedX;
    actor->y += actor->speedY;
    actor->z += actor->speedZ;
    if (work->flags & 0x40) {
        actor->x = work->homeX;
        actor->y = work->homeY;
        actor->z = work->homeZ;
        work->flags &= 0xFFBF;
    }
    actor->fixedX = actor->x << 16;
    actor->fixedY = actor->y << 16;
    actor->fixedZ = actor->z << 16;
    if (actor->distance <= 0x8FFFF && !(work->flags & 0x80)) {
        work->flags |= 0x80;
        Sound_call2(0x150, &actor->x);
    }
    if (actor->distance > 0x240000) {
        work->flags &= 0xFF7F;
    }
}

/* Takes a hit from the work block's hit word. An attack of kind 0x18000000
   takes life, flashes the colour and plays sound 0xA0; at 0 life sets the dead
   flags. Any other plays sound 0xA3. Flag 4 says whether there was a hit this
   frame. */
void Actor32_r3_damage_take(u8 *actor, u8 *work) {
    s32 damage = *(s32 *)(work + 0x28) & 0xFFFFFF;

    if (damage != 0) {
        if (*(s32 *)(work + 0x28) & 0x18000000) {
            *(u16 *)(actor + 0xB2) = *(u16 *)(actor + 0x6E);
            *(u16 *)(actor + 0x6E) -= damage;
            if (*(s16 *)(actor + 0x6E) <= 0) {
                *(u16 *)(work + 4) = (*(u16 *)(work + 4) & 0xFFF5) | 0x11;
            }
            Sound_call2(0xA0, actor + 0x14);
            *(s16 *)(actor + 0x15E) = 0x7FFF;
        } else {
            Sound_call2(0xA3, actor + 0x14);
        }
        *(u16 *)(work + 4) |= 4;
    } else {
        *(u16 *)(work + 4) &= 0xFFFB;
    }
}

void Vec_fixed_to_short();
void Actor32_r3_flash_draw();

typedef struct { s32 x, y, z, pad; } Fixed_80104900;

#define actor ((u8 *)arg)
/* Spawns a shot of kind 1 on each side of the actor, moving along its heading,
   draws a flash sprite at each and plays one sound (0xD0) at the second shot.
   If only the first shot was made, the sound gets a position read from a null
   record. */
M2C_UNK Actor32_r3_shot_pair_spawn(void *arg, void *unused) {
    s32 fired;
    s32 dir[4];
    s16 dir_short[4];
    s32 offset[4];
    u8 *shot;

    fired = 0;
    Vec_offset_by_heading(dir, *(s16 *)(actor + 0x56), 0x600, 0, 0);
    Vec_fixed_to_short(dir, dir_short);
    shot = (u8 *)Shot_alloc();
    if (shot != NULL) {
        shot[0] = 3;
        shot[2] = 1;
        shot[4] = 0;
        shot[0xF] = 0x34;
        Vec_offset_by_heading(offset, *(s16 *)(actor + 0x56), 0xC80, 0xD00, 0x440);
        *(Fixed_80104900 *)(shot + 0x1C) = *(Fixed_80104900 *)offset;
        *(s32 *)(shot + 0x1C) += *(s32 *)(actor + 0x1C);
        *(s32 *)(shot + 0x20) += *(s32 *)(actor + 0x20);
        *(s32 *)(shot + 0x24) += *(s32 *)(actor + 0x24);
        Vec_fixed_to_short(shot + 0x1C, shot + 0x14);
        *(s16 *)(shot + 0x44) = *(u16 *)&dir_short[0] << 8;
        *(s16 *)(shot + 0x46) = 0;
        *(s16 *)(shot + 0x48) = *(u16 *)&dir_short[2] << 8;
        *(s16 *)(shot + 0x4A) = 0;
        *(s16 *)(shot + 0x50) = 0;
        *(s16 *)(shot + 0x4E) = 0;
        *(s16 *)(shot + 0x4C) = 0;
        fired = 1;
        Actor32_r3_flash_draw(shot + 0x14);
    }
    shot = (u8 *)Shot_alloc();
    if (shot != NULL) {
        shot[0] = 3;
        shot[2] = 1;
        shot[4] = 0;
        shot[0xF] = 0x34;
        Vec_offset_by_heading(offset, *(s16 *)(actor + 0x56), 0xC80, 0xD00, -0x440);
        *(Fixed_80104900 *)(shot + 0x1C) = *(Fixed_80104900 *)offset;
        *(s32 *)(shot + 0x1C) += *(s32 *)(actor + 0x1C);
        *(s32 *)(shot + 0x20) += *(s32 *)(actor + 0x20);
        *(s32 *)(shot + 0x24) += *(s32 *)(actor + 0x24);
        Vec_fixed_to_short(shot + 0x1C, shot + 0x14);
        *(s16 *)(shot + 0x44) = *(u16 *)&dir_short[0] << 8;
        *(s16 *)(shot + 0x46) = 0;
        *(s16 *)(shot + 0x48) = *(u16 *)&dir_short[2] << 8;
        *(s16 *)(shot + 0x4A) = 0;
        *(s16 *)(shot + 0x50) = 0;
        *(s16 *)(shot + 0x4E) = 0;
        *(s16 *)(shot + 0x4C) = 0;
        fired = 1;
        Actor32_r3_flash_draw(shot + 0x14);
    }
    if (fired) {
        Sound_call2(0xD0, shot + 0x14);
    }
}
#undef actor

/* Queues one camera-facing sprite at the given position (the flash of a fired
   shot). */
void Actor32_r3_flash_draw(u8 *pos) {
    s32 *sprite = Sprite_queue_alloc();

    sprite[1] = 0x2C808080;
    sprite[2] = *(u16 *)pos | (*(s16 *)(pos + 2) << 16);
    sprite[4] = *(s16 *)(pos + 4);
    sprite[7] = 0x5FC0;
    sprite[3] = 0x3D0840C0;
    sprite[5] = 0xE40DF;
    sprite[9] = 0x5FDF;
    sprite[6] = 0x40;
    sprite[8] = 8;
}

/* First acceleration script of flight step 3 (0x8A frames): sets the x, y and
   z acceleration in the work block at fixed frames and turns fire (flag 8) on
   and off. At the end asks for the home point (flag 0x40) and moves to the
   next sub-step. */
void Actor32_r3_fly_sway_script1(u8 *actor, u8 *work) {
    if (*(s16 *)(work + 0xE) < 0x8A) {
        switch (*(s16 *)(work + 0xE)) {
        case 0:
            *(s16 *)(work + 0x12) = 0;
            *(s16 *)(work + 0x14) = 0;
            *(s16 *)(work + 0x16) = -4;
            break;
        case 0x15:
            *(s16 *)(work + 0x16) = 0;
            break;
        case 0x30:
            *(s16 *)(work + 0x16) = 4;
            *(u16 *)(work + 4) |= 8;
            break;
        case 0x5A:
            *(s16 *)(work + 0x16) = 0;
            *(u16 *)(work + 4) &= 0xFFF7;
            *(s16 *)(work + 0x14) = *(s16 *)(actor + 0x14) < 0 ? 1 : -1;
            break;
        case 0x75:
            *(s16 *)(work + 0x16) = -4;
            break;
        case 0x31:
            *(s16 *)(work + 0x12) = *(s16 *)(actor + 0x14) < 0 ? 4 : -4;
            break;
        case 0x49:
            *(s16 *)(work + 0x12) = *(s16 *)(actor + 0x14) > 0 ? -4 : 4;
            break;
        case 0x41:
        case 0x59:
            *(s16 *)(work + 0x12) = 0;
            break;
        case 0x6A:
            *(s16 *)(work + 0x14) = 0;
            break;
        case 0x7A:
            *(s16 *)(work + 0x14) = *(s16 *)(actor + 0x14) < 0 ? -1 : 1;
            break;
        }
        (*(s16 *)(work + 0xE))++;
    } else {
        *(s16 *)(work + 0x12) = 0;
        *(s16 *)(work + 0x14) = 0;
        *(s16 *)(work + 0x16) = 0;
        *(s16 *)(work + 0xE) = 0;
        *(u16 *)(work + 4) |= 0x40;
        actor[0xB]++;
    }
}

typedef struct {
    u8 pad0[4];
    u16 flags;
    u8 pad6[0xE - 6];
    s16 frame;
    u8 pad10[2];
    s16 x, y, z;
} Motion_80104D78;

/* Second acceleration script of flight step 3: the same frame count as the
   first with other times and a smaller z push. */
void Actor32_r3_fly_sway_script2(u8 *actor, Motion_80104D78 *work) {
    if (work->frame < 0x8A) {
        switch (work->frame) {
        case 0:
            work->x = 0;
            work->y = 0;
            work->z = -3;
            break;
        case 0x20:
            work->z = 0;
            break;
        case 0x25:
            work->z = 3;
            work->flags |= 8;
            break;
        case 0x65:
            work->z = 0;
            work->flags &= 0xFFF7;
            break;
        case 0x6A:
            work->y = 0;
            work->z = -3;
            break;
        case 0x31:
            work->x = *(s16 *)(actor + 0x14) < 0 ? 4 : -4;
            break;
        case 0x49:
            work->x = *(s16 *)(actor + 0x14) > 0 ? -4 : 4;
            break;
        case 0x41:
        case 0x59:
            work->x = 0;
            break;
        case 0x5A:
            work->y = *(s16 *)(actor + 0x14) < 0 ? 1 : -1;
            break;
        case 0x7A:
            work->y = *(s16 *)(actor + 0x14) < 0 ? -1 : 1;
            break;
        }
        work->frame++;
    } else {
        work->x = 0;
        work->y = 0;
        work->z = 0;
        work->frame = 0;
        work->flags |= 0x40;
        actor[0xB]++;
    }
}

extern void (*Actor4F_act_tbl[])(UpdateActor *);

/* Runs the action of byte 9; advances the animation only while byte 0xC is not
   0. */
void Actor4F_main(UpdateActor *actor) {
    Actor4F_act_tbl[actor->step](actor);
    if (((s8 *)actor)[0xC] != 0) {
        Obj_anim_step(actor);
    }
}

/* Action 0: on the first step loads the model and spawns six effects of kind
   0x1A, variant 0, in three pairs numbered 1 to 3. At cue frame 0xF adds 1 to
   byte 0xC, which lets the animation run. */
void Actor4F_act0(u8 *actor) {
    u8 group, i;
    u8 *effect;

    if (actor[0xA] == 0) {
        actor[0] |= 2;
        actor[0xC] = 0;
        *(s32 *)(actor + 0x158) = 0x02000200;
        *(s32 *)(actor + 0x15C) = 0x42100200;
        Obj_model_set(actor, 0);
        Obj_anim_set(actor, 0, 0);
        actor[0xA]++;
        for (group = 0; group < 3; group++) {
            for (i = 0; i < 2; i++) {
                effect = Effect_alloc();
                if (effect != NULL) {
                    effect[0] = 1;
                    effect[2] = 0x1A;
                    effect[3] = 0;
                    effect[0xC] = actor[1];
                    effect[0xD] = group + 1;
                }
            }
        }
    }
    if (Scene_cue_time == 0xF) {
        actor[0xC]++;
    }
}

/* The first five script numbers each have a resting z. Beyond it the actor
   moves toward -z (faster for low numbers); at or past it the speed eases to
   0. Model scale is 0xC00. */
void Actor66_main(UpdateActor *actor) {
    s32 slot;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    if (actor->routine == 0) {
        actor->flags |= 0x42;
        Obj_model_set(actor, 0);
        *(s32 *)((u8 *)actor + 0x158) = 0x0C000C00;
        *(s32 *)((u8 *)actor + 0x15C) = 0xC00;
        actor->x15E = 0x4210;
        *(s32 *)((u8 *)actor + 0x78) = 0;
        actor->action = 0;
        actor->prevAction = 0xFF;
        *(s16 *)((u8 *)actor + 0x48) = 0;
        actor->step = 0;
        actor->routine++;
    }
    slot = *(s8 *)((u8 *)actor + 0xC);
    if (slot < 5) {
        if (actor->pos.z > slot * 0x3B0 + 0x1E00) {
            *(s16 *)((u8 *)actor + 0x48) = -((5 - slot) * 4);
        } else if (*(s16 *)((u8 *)actor + 0x48) < 0) {
            *(s16 *)((u8 *)actor + 0x48) += 8;
            if (*(s16 *)((u8 *)actor + 0x48) > 0) {
                *(s16 *)((u8 *)actor + 0x48) = 0;
            }
        }
    }
    actor->pos.z += *(s16 *)((u8 *)actor + 0x48);
    actor->fixed.z = actor->pos.z << 16;
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
}

/* Mode 1 of an emitter's piece: counts its grey level (byte 0xD) down and writes it to the
   colour word, adds byte 0xF to the s16 at 0x24 and the emitter's value at 0x28 to y. Goes to
   the next mode when the level reaches 0 or the emitter is in mode 2. */
void Effect00_piece_play(u8 *actor) {
    u8 *parent = *(u8 **)(actor + 0x2C);
    s8 step;
    s32 level;

    if (--*(s8 *)(actor + 0xD) == 0 || parent[8] == 2) {
        actor[0xD] = 0;
        actor[8]++;
    }
    step = *(s8 *)(actor + 0xF);
    level = *(s8 *)(actor + 0xD);
    *(s32 *)(actor + 0x18) = level + (level << 8) + (level << 16) + 0x2E000000;
    *(u16 *)(actor + 0x24) += step;
    *(u16 *)(actor + 0x1E) += *(s32 *)(actor + 0x28);
}

/* Mode 0 of an emitter's piece: makes it visible, moves to mode 1 and runs mode 1 once. */
void Effect00_piece_init(void *record) {
    u8 *piece = record;

    piece[0] |= 2;
    piece[8]++;
    ((void (*)(void *))Effect00_piece_play)(piece);
}

/* Frees the effect record. The argument is passed through to Effect_free untouched. */
void func_8010532C(void) {
    Effect_free();
}

/* Entry: runs the mode routine. */
void func_8010534C(u8 *obj) {
    D_8011B0AC[obj[0x8]](obj);
}

/* One frame of an emitter. When the count at byte 0xB reaches 8 it spawns a piece (effect
   kind 0, variant 1) up to 15 further along x and z, runs the piece as many times as the s16
   at 0x26 says (then zeroes it) and restarts the count at 0 to 3: a piece every 5 to 8 frames. */
void Effect00_emitter_run(u8 *work) {
    s32 unused[1];
    s32 i;
    u8 *part;

    if (++work[0xB] == 8) {
        part = Effect_alloc();
        if (part != NULL) {
            part[0] = 1;
            part[3] = 1;
            part[6] = work[6];
            part[0xC] = 0;
            part[0xD] = (rand() & 7) * 2 + 0x40;
            M2C_FIELD(part, u16 *, 0x1C) = M2C_FIELD(work, u16 *, 0x1C) + (rand() & 0xF);
            M2C_FIELD(part, u16 *, 0x1E) = M2C_FIELD(work, u16 *, 0x1E);
            M2C_FIELD(part, u16 *, 0x20) = M2C_FIELD(work, u16 *, 0x20) + (rand() & 0xF);
            M2C_FIELD(part, s32 *, 0x14) = 0x3D48004E;
            part[0x22] = ((rand() & 3) << 5) + 0x20;
            part[0x23] = 0;
            M2C_FIELD(part, s16 *, 0x24) = (s8)work[0xE];
            part[0xF] = work[0xF];
            M2C_FIELD(part, s32 *, 0x28) = M2C_FIELD(work, s32 *, 0x28);
            M2C_FIELD(part, u8 **, 0x2C) = work;
            for (i = 0; i < M2C_FIELD(work, u16 *, 0x26); i++) {
                func_8010534C(part);
            }
            M2C_FIELD(work, u16 *, 0x26) = 0;
            work[0xB] = rand() & 3;
        }
    }
}

void Effect_free(void *work);
void Effect00_emitter_run(u8 *work);

/* Entry. Variant 1 runs its own mode table. Other variants run one routine every frame until mode 2, which
 * frees the effect. */
void Effect00_main(u8 *effect) {
    if (effect[0x3] == 1) {
        func_8010534C(effect);
    } else if (effect[0x8] != 2) {
        Effect00_emitter_run(effect);
    } else {
        Effect_free(effect);
    }
}

/* Starts an emitter (effect kind 0) at `position` and runs it `frames` times in advance. `type` and `variant`
   go to bytes 0xE and 0xF, `param` to 0x28 and `flag` to bit 0x20 of byte 6; its pieces copy these. Returns
   the effect or 0. */
M2C_UNK Effect00_emitter_spawn(M2C_UNK *position, M2C_UNK type, M2C_UNK variant, M2C_UNK frames, s32 param, s32 flag) {
    s16 count = frames;
    u8 enable = flag;
    s32 pad[1];
    s32 i;
    u8 *work = Effect_alloc();

    if (work != NULL) {
        work[0] = 1;
        work[2] = 0;
        work[3] = 0;
        work[0xC] = 0;
        work[0xE] = type;
        work[0xF] = variant;
        *(u16 *)(work + 0x1C) = ((u16 *)position)[0];
        *(u16 *)(work + 0x1E) = ((u16 *)position)[1];
        *(u16 *)(work + 0x20) = ((u16 *)position)[2];
        *(s16 *)(work + 0x26) = count;
        if (enable != 0) {
            work[6] |= 0x20;
        } else {
            work[6] &= 0xDF;
        }
        *(s32 *)(work + 0x28) = param;
        for (i = 0; i < count; i++) {
            Effect00_emitter_run(work);
        }
    }
    return (M2C_UNK)work;
}

/* Draws thirty-two sprites at the places of a fixed table. Those with a speed there drift. All darken, and
   each stops being drawn when it is dark. Nothing here frees the effect. */
void Effect12_main(void *arg0) {
    typedef struct { s16 pos[4]; s16 vel[4]; u16 shade; s16 shadeVel; u8 tile; u8 pad15[3]; } Flake_80105638;
    extern Flake_80105638 D_8011B0B8[];
    u8 *actor = arg0;
    u16 xy[4];
    s32 *prim;
    s32 i;
    u32 shade;
    u8 u0;
    s32 u1;
    Flake_80105638 *flake;

    switch (actor[8]) {
    case 0:
        *(s32 *)(actor + 0x28) = 0;
        actor[8]++;
    case 1:
        ++*(s32 *)(actor + 0x28);
        for (i = 0; i < 0x20; i++) {
            flake = &D_8011B0B8[i];
            xy[0] = (u32)(flake->pos[0] + flake->vel[0] * *(s32 *)(actor + 0x28)) >> 4;
            xy[1] = ((u32)(flake->pos[1] + flake->vel[1] * *(s32 *)(actor + 0x28)) >> 4) - 0x1B1C;
            xy[2] = (u32)(flake->pos[2] + flake->vel[2] * *(s32 *)(actor + 0x28)) >> 4;
            xy[3] = (u32)(flake->pos[3] + flake->vel[3] * *(s32 *)(actor + 0x28)) >> 4;
            shade = (u32)(flake->shade + flake->shadeVel * *(s32 *)(actor + 0x28)) >> 4;
            if (shade < 0x80) {
                prim = Sprite_queue_alloc();
                prim[1] = 0x2E808080 - shade * 0x10101;
                prim[2] = xy[0] | ((s16)xy[1] << 16);
                prim[4] = (s16)xy[2];
                u0 = (flake->tile << 5) + 0x20;
                prim[8] = 0;
                u1 = u0 + 0x1F;
                prim[3] = u0 | 0x3D480000;
                prim[5] = u1 | 0x4E0000;
                prim[7] = u0 | 0x1F00;
                prim[9] = u1 | 0x1F00;
                prim[6] = (s16)xy[3];
            }
        }
        break;
    }
}

#include "stage_debris_80105830.h"
/* A flying piece of debris: byte 0xC picks its path (start, speed, angles, spin, scale and model).
 * Each frame place, angle and scale come straight from the path and the frame count.
 * This routine never frees it; the scale stops at 0. */
void Effect16_main(u8 *effect) {
    extern DebrisPath_80105830 D_8011B3B8[];
    DebrisPath_80105830 *path = &D_8011B3B8[*(s8 *)(effect + 0xC)];
    s16 angle[4];
    s32 scale[4];
    s32 frames;
    s16 size;
    void Obj_model_set();

    switch (effect[8]) {
    case 0:
        effect[0] |= 6;
        effect[3] = path->model;
        ((void (*)(u8 *, u8 *))Obj_model_set)(effect, effect + 3);
        *(s32 *)(effect + 0x40) = 0x808080;
        *(u16 *)(effect + 0xE) = 0;
        effect[0xD] = 0;
        effect[8]++;
    case 1:
        frames = ++*(u16 *)(effect + 0xE);
        *(s16 *)(effect + 0x38) = (path->pos[0] + path->speed[0] * frames) >> 4;
        *(s16 *)(effect + 0x3A) = ((path->pos[1] + path->speed[1] * frames) >> 4) - 0x1B1C;
        *(s16 *)(effect + 0x3C) = (path->pos[2] + path->speed[2] * frames) >> 4;
        angle[0] = path->angle[0] + ((path->spin[0] * frames) << 7);
        angle[1] = path->angle[1] + ((path->spin[1] * frames) << 7);
        angle[2] = path->angle[2] + ((path->spin[2] * frames) << 7);
        RotMatrixYXZ(angle, effect + 0x18);
        size = (path->pos[3] + path->speed[3] * frames) >> 4;
        if (size < 0) {
            size = 0;
        }
        scale[0] = size;
        scale[1] = size;
        scale[2] = size;
        ScaleMatrix(effect + 0x18, scale);
        break;
    }
}

RODATA_FILE(06);
typedef struct {
    u8 *point;
    u8 unk4;
    u8 unk5;
    s16 unk6;
    u8 pad08[8];
} Slot_80105A0C;

typedef struct {
    u8 shape;
    u8 owner;
    u8 count;
    u8 life[9];
    s16 unkC;
    u8 kind;
    u8 pad0F[3];
    s16 unk12;
    s32 color;
    Slot_80105A0C slots[1][8];
} Trail_80105A0C;

/* Takes a big actor of kind 3 with variant `kind` (0 to 3) that has nine streams of eight sparks and
   points the sparks' origins at `points` (8 bytes each). Returns the object, or 0 when none is free or the
   variant is out of range. */
s32 Big_actor03_spawn(owner, kind, points)
    u8 *owner;
    s8 kind;
    u8 *points;
{
    extern u8 *Big_actor_alloc();
    extern M2C_UNK Big_actor_free(s32);
    u8 *object = Big_actor_alloc();
    Trail_80105A0C *trail;
    Slot_80105A0C *slot;
    u8 i;
    u8 j;

    if (object == NULL) {
        return 0;
    }
    object[0] = 1;
    object[2] = 3;
    object[4] = 0;
    object[3] = kind;
    *(s32 *)(object + 0xC) = 0;
    *(s32 *)(object + 0x10) = 0;
    object[6] |= 0x20;
    trail = (Trail_80105A0C *)(object + 0x88);
    switch (kind) {
    case 0:
        trail->shape = 0;
        trail->kind = 1;
        trail->color = 0x2E404040;
        trail->count = 9;
        break;
    case 1:
        trail->shape = 3;
        trail->kind = 1;
        trail->color = 0x2E404040;
        trail->count = 9;
        break;
    case 2:
        trail->shape = 4;
        trail->kind = 2;
        trail->color = 0x2E808080;
        trail->count = 9;
        break;
    case 3:
        trail->shape = 5;
        trail->kind = 3;
        trail->color = 0x2E808080;
        trail->count = 9;
        break;
    default:
        Big_actor_free((s32)object);
        return 0;
    }
    trail->unkC = 0x3FF;
    trail->owner = owner[1];
    trail->unk12 = 0;
    if (kind == 0) {
        for (i = 0; i < trail->count; i++) {
            trail->life[i] = 7;
            for (j = 0; j < 8; j++) {
                slot = (Slot_80105A0C *)((u8 *)trail + ((i << 7) + 0x18) + (j << 4));
                switch (i) {
                case 0:
                    slot->point = points + 0x10;
                    break;
                case 3:
                    slot->point = points + 0x70;
                    break;
                case 6:
                    slot->point = points + 0x78;
                    break;
                case 1:
                    slot->point = points;
                    break;
                case 4:
                    slot->point = points + 0x50;
                    break;
                case 7:
                    slot->point = points + 0x60;
                    break;
                case 2:
                    slot->point = points + 8;
                    break;
                case 5:
                    slot->point = points + 0x58;
                    break;
                case 8:
                    slot->point = points + 0x68;
                    break;
                }
                slot->unk4 = 0;
                slot->unk5 = 0;
                slot->unk6 = 0;
            }
        }
    } else {
        for (i = 0; i < trail->count; i++) {
            trail->life[i] = 7;
            for (j = 0; j < 8; j++) {
                slot = (Slot_80105A0C *)((u8 *)trail + ((i << 7) + 0x18) + (j << 4));
                slot->point = points;
                slot->unk4 = 0;
                slot->unk5 = 0;
                slot->unk6 = 0;
            }
            points += 8;
        }
    }
    return (s32)object;
}

/* Writes the low 10 bits of the value into the halfword at 0x94 of a record. No caller found. The ribbon
 * object built just above keeps a halfword there that starts at 0x3FF, so this is probably its setter. */
void func_80105CF8(void *object, s32 value) {
    M2C_FIELD(object, s16 *, 0x94) = (s16) (value & 0x3FF);
}

extern s32 (*Big_actor03_variant_tbl[])();

/* Runs the routine of the variant in byte 3, with the block at 0x88. */
void Big_actor03_main(u8 *actor) {
    Big_actor03_variant_tbl[actor[3]](actor, actor + 0x88);
}

void Big_actor03_spark_run(u8 *, s32, s32);

/* Variant 0 of the spark streams: bits 0 to 2 of byte 0xC switch on every third of
 * the nine streams, each third with its own spark movement. A stream that is on gets one more
 * spark every 8 frames, up to 8. Advances the frame count at 0x12 of the stream block. */
void Big_actor03_v0_run(u8 *actor, u8 *trail) {
    typedef struct { u8 kind, pad1[2]; u8 heat[9]; } Trail_80105D40;
    u8 on = 0;
    u8 i;
    u8 j;
    u8 count;

    for (i = 0; i < 9; i++) {
        switch ((u8)(i % 3)) {
        case 0:
            on = actor[0xC] & 1;
            trail[0] = 0;
            break;
        case 1:
            on = (actor[0xC] >> 1) & 1;
            trail[0] = 1;
            break;
        case 2:
            on = (actor[0xC] >> 2) & 1;
            trail[0] = 2;
            break;
        }
        if (on) {
            count = ((Trail_80105D40 *)trail)->heat[i] >> 3;
            for (j = 0; j < count; j++) {
                ((void (*)(void *, s32, s32))Big_actor03_spark_run)(trail, i, j);
            }
            if (((Trail_80105D40 *)trail)->heat[i] < 0x40) {
                ((Trail_80105D40 *)trail)->heat[i]++;
            }
        }
    }
    (*(u16 *)(trail + 0x12))++;
}

void Big_actor03_spark_run(u8 *, s32, s32);
typedef struct { u8 pad[3]; u8 length[9]; } W4Trails;

/* Variant 1 of the spark streams: runs all nine. Each gets one more spark every 8 frames,
 * up to 8. Advances the frame count. */
void Big_actor03_v1_run(s32 unused, u8 *trail) {
    u8 i;
    u8 j;
    u32 count;

    for (i = 0; i < 9; i++) {
        j = 0;
        if (((W4Trails *)trail)->length[i] >> 3) {
            count = ((W4Trails *)trail)->length[i] >> 3;
            do {
                Big_actor03_spark_run(trail, i, j);
                j++;
            } while (j < count);
        }
        if (((W4Trails *)trail)->length[i] < 0x40) {
            ((W4Trails *)trail)->length[i]++;
        }
    }
    (*(u16 *)(trail + 0x12))++;
}

typedef struct { u8 pad[3]; u8 length[9]; } W4TrailsB;

/* Variant 2 of the spark streams: runs all nine. Each gets one more spark every 8 frames,
 * up to 8. Advances the frame count. */
void Big_actor03_v2_run(s32 unused, u8 *trail) {
    u8 i;
    u8 j;
    u32 count;

    for (i = 0; i < 9; i++) {
        j = 0;
        if (((W4TrailsB *)trail)->length[i] >> 3) {
            count = ((W4TrailsB *)trail)->length[i] >> 3;
            do {
                Big_actor03_spark_run(trail, i, j);
                j++;
            } while (j < count);
        }
        if (((W4TrailsB *)trail)->length[i] < 0x40) {
            ((W4TrailsB *)trail)->length[i]++;
        }
    }
    (*(u16 *)(trail + 0x12))++;
}

typedef struct { u8 pad[3]; u8 length[9]; } W4TrailsC;

/* Variant 3 of the spark streams: as variants 1 and 2 but runs only seven streams. */
void Big_actor03_v3_run(s32 unused, u8 *trail) {
    u8 i;
    u8 j;
    u32 count;

    for (i = 0; i < 7; i++) {
        j = 0;
        if (((W4TrailsC *)trail)->length[i] >> 3) {
            count = ((W4TrailsC *)trail)->length[i] >> 3;
            do {
                Big_actor03_spark_run(trail, i, j);
                j++;
            } while (j < count);
        }
        if (((W4TrailsC *)trail)->length[i] < 0x40) {
            ((W4TrailsC *)trail)->length[i]++;
        }
    }
    (*(u16 *)(trail + 0x12))++;
}

extern s32 (*Big_actor03_spark_move_tbl[])();
extern s32 (*Big_actor03_spark_draw_tbl[])();

/* Runs one spark of one stream: moves it by the routine that byte 0 of the stream block
 * picks, then draws it by the routine of byte 0xE if the stream's bit is set in the mask at 0xC. */
void Big_actor03_spark_run(u8 *trail, s32 row, s32 column) {
    u8 *piece;
    s32 bit;

    bit = row & 0xFF;
    piece = trail + ((bit << 7) + 0x18) + ((column & 0xFF) << 4);
    Big_actor03_spark_move_tbl[*(s8 *)trail](trail, piece);
    if ((*(u16 *)(trail + 0xC) >> bit) & 1) {
        Big_actor03_spark_draw_tbl[*(s8 *)(trail + 0xE)](piece, *(s32 *)(trail + 0x14));
    }
}

typedef struct { s16 x, y, z; } Origin_801061CC;
typedef struct {
    Origin_801061CC *origin;
    u8 state;
    u8 frame;
    s16 life;
    u16 size;
    s16 x, y, z;
} Spark_801061CC;

/* Spark movement 0: starts at its source point, then drifts along +z, also +y for the
 * first frames of its life; starts again when the life runs out. */
void Big_actor03_spark_move0(s32 unused, Spark_801061CC *spark) {
    s16 random = rand();

    if (spark->state == 0) {
        spark->state++;
        spark->life = 0x40 - (random & 7);
        spark->frame = 0;
        spark->size = 0x100 - ((random >> 2) & 7);
        spark->x = spark->origin->x;
        spark->y = spark->origin->y;
        spark->z = spark->origin->z;
    } else {
        spark->frame++;
        spark->life--;
        spark->size += 3;
        if (spark->life >= 0x35) {
            spark->y += 8 + ((random >> 4) & 3);
        }
        spark->z += 0x10 + ((random >> 6) & 7);
        if (spark->life == 0) {
            spark->state = 0;
        }
    }
}

typedef struct { s16 x, y, z; } Origin_801062CC;
typedef struct {
    Origin_801062CC *origin;
    u8 state, frame;
    s16 life, size;
    s16 x, y, z;
} Spark_801062CC;

/* Spark movement 1: starts at its source point, then drifts along -x, -y and +z;
 * starts again when the life runs out. */
void Big_actor03_spark_move1(s32 unused, Spark_801062CC *spark) {
    s16 random = rand();
    u16 life;

    if (spark->state == 0) {
        spark->state++;
        spark->life = 0x40 - (random & 7);
        spark->frame = 0;
        spark->size = 0x100 - ((random >> 2) & 7);
        spark->x = spark->origin->x;
        spark->y = spark->origin->y;
        spark->z = spark->origin->z;
    } else {
        life = spark->life - 1;
        spark->frame++;
        spark->life = life;
        spark->size += 3;
        spark->x -= 0xC;
        spark->x -= random & 7;
        spark->y -= 0xC;
        spark->y -= (random >> 2) & 7;
        spark->z += 0x10;
        spark->z += (random >> 4) & 7;
        if (spark->life == 0) {
            spark->state = 0;
        }
    }
}

typedef struct {
    ActorVector *origin;
    u8 state, frame;
    s16 life, size;
    s16 x, y, z;
} Spark_801063D8;

/* Spark movement 2: starts at its source point, then drifts along +x, -y and +z;
 * starts again when the life runs out. */
void Big_actor03_spark_move2(s32 unused, Spark_801063D8 *spark) {
    s16 random = rand();
    u16 life;

    if (spark->state == 0) {
        spark->state++;
        spark->life = 0x40 - (random & 7);
        spark->frame = 0;
        spark->size = 0x100 - ((random >> 2) & 7);
        spark->x = spark->origin->x;
        spark->y = spark->origin->y;
        spark->z = spark->origin->z;
    } else {
        life = spark->life - 1;
        spark->frame++;
        spark->life = life;
        spark->size += 3;
        spark->x += 0xC;
        spark->x += random & 7;
        spark->y -= 0xC;
        spark->y -= (random >> 2) & 7;
        spark->z += 0x10;
        spark->z += (random >> 4) & 7;
        if (spark->life == 0) {
            spark->state = 0;
        }
    }
}

typedef struct {
    s16 *origin;
    u8 state, frame;
    s16 life, size, x, y, z;
} Spark_801064E4;

/* Spark movement 3: starts at a random offset from its source point, then drifts along
 * +x, -y and, faster, +z; starts again when the life runs out. */
void Big_actor03_spark_move3(s32 unused, Spark_801064E4 *spark) {
    s16 random = rand();
    u16 life;

    if (spark->state == 0) {
        spark->state++;
        spark->life = 0x40 - (random & 7);
        spark->size = 0x12C - ((random >> 2) & 0x1F);
        spark->frame = 0;
        spark->x = spark->origin[0] + ((random >> 4) & 0xF);
        spark->y = spark->origin[1] - ((random >> 6) & 0x1F);
        spark->z = spark->origin[2] + ((random >> 8) & 0x1F);
    } else {
        life = spark->life - 1;
        spark->frame++;
        spark->life = life;
        spark->size += 3;
        spark->x += 0xA;
        spark->x += (random >> 2) & 7;
        spark->y -= 0xA;
        spark->y -= (random >> 4) & 7;
        spark->z += 0x2A;
        spark->z += (random >> 6) & 0xF;
        if (spark->life == 0) {
            spark->state = 0;
        }
    }
}

#include "stage_puff_80106618.h"
/* Spark movement 4: starts near its source point and drifts along -y and +z. The first
 * argument is the stream block: once its frame count has passed 180 a spent spark stops
 * (state 2) and is not started again. */
void Big_actor03_spark_move4(u8 *actor, Puff_80106618 *puff) {
    s32 random = rand();
    u8 state = puff->state;

    if (state == 0) {
        puff->state = state + 1;
        puff->life = 0x40 - (random & 7);
        puff->frame = 0;
        puff->size = 0xC8 - (((s16)random >> 2) & 0x1F);
        puff->x = puff->origin[0];
        puff->y = puff->origin[1] - (((s16)random >> 6) & 0x1F);
        puff->z = puff->origin[2] - (((s16)random >> 8) & 0x1F);
    } else if (state == 1) {
        puff->frame += 2;
        puff->life--;
        puff->size += 2;
        puff->y -= 2;
        puff->y -= ((s16)random >> 4) & 7;
        puff->z += 0x18;
        puff->z += ((s16)random >> 6) & 0xF;
        if ((s16)puff->life == 0) {
            if (*(s16 *)(actor + 0x12) >= 0xB5) {
                puff->state = 2;
            } else {
                puff->state = 0;
            }
        }
    }
}

/* Spark movement 5: starts small at its source point and drifts along -y and +z;
 * starts again when the life runs out. */
void Big_actor03_spark_move5(s32 unused, void *arg1) {
    typedef struct { u16 x, y, z; } Point_80106760;
    typedef struct {
        Point_80106760 *origin;
        u8 state, frame;
        s16 life, size, x, y, z;
    } Spark_80106760;
#define spark ((Spark_80106760 *)arg1)
    u32 r = rand();

    if (spark->state == 0) {
        spark->state++;
        spark->life = 0x40 - (r & 7);
        spark->frame = 0;
        spark->size = 0x50 - ((r >> 2) & 0x1F);
        spark->x = spark->origin->x;
        spark->y = spark->origin->y;
        spark->z = spark->origin->z;
    } else {
        spark->frame += 2;
        spark->life--;
        spark->size += 4;
        spark->y = spark->y - 2 - ((r >> 4) & 7);
        spark->z += 0x18;
        if (spark->life == 0) {
            spark->state = 0;
        }
    }
}
#undef spark

/* Particle drawing: queues a sprite with one fixed 32-pixel picture at the particle's position and size,
 * darker the older it is. */
void Big_actor03_spark_draw0(u8 *particle, s32 color) {
    s32 *sprite = Sprite_queue_alloc();

    sprite[1] = color - particle[5] * 0x10101;
    sprite[2] = *(u16 *)(particle + 0xA) | (*(s16 *)(particle + 0xC) << 16);
    sprite[4] = *(s16 *)(particle + 0xE);
    sprite[7] = 0x1F40;
    sprite[3] = 0x3D480040;
    sprite[5] = 0x4E005F;
    sprite[9] = 0x1F5F;
    sprite[6] = *(u16 *)(particle + 8);
    sprite[8] = 8;
}

extern u8 Big_actor03_spark_u_tbl[];
    s32 y;

/* Particle drawing: queues a sprite whose 32-pixel picture is picked by the life left, darker the older
 * it is. */
void Big_actor03_spark_draw1(u8 *particle, s32 color) {
    s32 u = Big_actor03_spark_u_tbl[(s16)M2C_FIELD(particle, u16 *, 6) >> 2];
    s32 *sprite = Sprite_queue_alloc();
    s32 y;

    sprite[1] = color - particle[5] * 0x10101;
    y = M2C_FIELD(particle, s16 *, 0xC) << 16;
    sprite[2] = M2C_FIELD(particle, u16 *, 0xA) | y;
    sprite[4] = M2C_FIELD(particle, s16 *, 0xE);
    sprite[3] = u | 0x3D480000;
    sprite[5] = (u + 0x1F) | 0x4E0000;
    sprite[7] = u | 0x1F00;
    sprite[9] = (u + 0x1F) | 0x1F00;
    sprite[6] = M2C_FIELD(particle, u16 *, 8);
    sprite[8] = 8;
}

/* Spark drawing 2: queues one square sprite for a spark that has not stopped. The
 * picture is chosen by the life left and the colour drops with the age.
 * The queue's result is not tested for 0. */
void Big_actor03_spark_draw2(u8 *spark, s32 color) {
    s32 *prim;
    s32 u;

    if (spark[4] < 2) {
        u = Big_actor03_spark_u_tbl[*(s16 *)(spark + 6) >> 2];
        prim = Sprite_queue_alloc();
        prim[1] = color - spark[5] * 0x10101;
        prim[2] = *(u16 *)(spark + 0xA) | (*(s16 *)(spark + 0xC) << 16);
        prim[4] = *(s16 *)(spark + 0xE);
        prim[3] = u | 0x3D480000;
        prim[5] = (u + 0x1F) | 0x4e0000;
        prim[7] = u | 0x1F00;
        prim[9] = (u + 0x1F) | 0x1F00;
        prim[6] = *(u16 *)(spark + 8);
        prim[8] = 8;
    }
}

    s32 y;

/* Particle drawing: queues a sprite whose 32-pixel picture is picked by the life left, darker the older
 * it is. */
void Big_actor03_spark_draw3(u8 *particle, s32 color) {
    s32 u = Big_actor03_spark_u_tbl[(s16)M2C_FIELD(particle, u16 *, 6) >> 2];
    s32 *sprite = Sprite_queue_alloc();
    s32 y;

    sprite[1] = color - particle[5] * 0x10101;
    y = M2C_FIELD(particle, s16 *, 0xC) << 16;
    sprite[2] = M2C_FIELD(particle, u16 *, 0xA) | y;
    sprite[4] = M2C_FIELD(particle, s16 *, 0xE);
    sprite[3] = u | 0x3D480000;
    sprite[5] = (u + 0x1F) | 0x4E0000;
    sprite[7] = u | 0x1F00;
    sprite[9] = (u + 0x1F) | 0x1F00;
    sprite[6] = M2C_FIELD(particle, u16 *, 8);
    sprite[8] = 8;
}

RODATA_FILE(07);
/* Scene actor (byte 8 is its step): changes face lists and starts animation 5 at set
 * parts and frames of the scene's cue. Restarts the animation every frame while it waits, which
 * holds the first pose. At four pose frames of the last step it writes 1 to 4 to scene byte 7,
 * which other code of the scene waits on. */
void Big_actor06_r1_main(UpdateActor *actor) {
    extern u8 Scene_work[];
    extern void Big_actor06_r1_face_a_set();
    extern void Big_actor06_r1_face_b_set();
    extern void Big_actor06_r1_face_step();
    FaceAnim *face;
    u8 *scene;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    scene = Scene_work;
    face = (FaceAnim *)((u8 *)actor + 0x4E0);
    switch (actor->routine) {
    case 0:
        actor->flags |= 2;
        Obj_model_set(actor, 0);
        *(s32 *)((u8 *)actor + 0x158) = 0x2000200;
        *(s32 *)((u8 *)actor + 0x15C) = 0x200;
        actor->x15E = 0x4210;
        actor->action = 4;
        *(s32 *)((u8 *)actor + 0x78) = 0;
        actor->prevAction = 0xFF;
        *(s16 *)&face->pad0[2] = 0;
        ((void (*)(void *, void *, s32))Big_actor06_r1_face_a_set)(actor, face, 0);
        ((void (*)(void *, void *, s32))Big_actor06_r1_face_b_set)(actor, face, 0);
        actor->routine++;
        break;
    case 1:
        actor->prevAction = 0xFF;
        if (scene[9] == 3 && *(s32 *)&scene[0x10] == 0xA) {
            ((void (*)(void *, void *, s32))Big_actor06_r1_face_b_set)(actor, face, 2);
            actor->routine++;
        }
        break;
    case 2:
        if (scene[9] == 3 && *(s32 *)&scene[0x10] == 0x2D) {
            ((void (*)(void *, void *, s32))Big_actor06_r1_face_a_set)(actor, face, 2);
            ((void (*)(void *, void *, s32))Big_actor06_r1_face_b_set)(actor, face, 0);
        } else if (scene[9] == 4 && *(s32 *)&scene[0x10] == 1) {
            ((void (*)(void *, void *, s32))Big_actor06_r1_face_a_set)(actor, face, 1);
            ((void (*)(void *, void *, s32))Big_actor06_r1_face_b_set)(actor, face, 1);
            actor->action = 5;
            actor->routine++;
        }
        break;
    case 3:
        actor->prevAction = 0xFF;
        if (scene[9] == 4 && *(s32 *)&scene[0x10] == 0xA) {
            actor->routine++;
        }
        break;
    case 4:
        if (scene[9] == 5) {
            if (*(s32 *)&scene[0x10] == 1) {
                ((void (*)(void *, void *, s32))Big_actor06_r1_face_b_set)(actor, face, 3);
            } else if (*(s32 *)&scene[0x10] == 0x1E) {
                ((void (*)(void *, void *, s32))Big_actor06_r1_face_a_set)(actor, face, 3);
            }
        }
        switch (((u8 *)actor)[0xA4]) {
        case 3:
            scene[7] = 1;
            break;
        case 0x11:
            scene[7] = 2;
            break;
        case 0x19:
            scene[7] = 3;
            break;
        case 0x20:
            scene[7] = 4;
            break;
        }
        break;
    }
    ((void (*)(void *, void *))Big_actor06_r1_face_step)(actor, face);
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, *(s16 *)&face->pad0[2]);
    } else {
        Obj_anim_step(actor);
    }
}

extern s32 Big_actor06_r1_face_a_tbl[];

/* Starts script N on the first face track: rewinds it and points it at the list. */
void Big_actor06_r1_face_a_set(s32 unused, s8 *face, s32 index) {
    face[0xE] = 0;
    face[0xC] = 0;
    face[0xD] = -1;
    *(s32 *)(face + 4) = Big_actor06_r1_face_a_tbl[index];
}

extern s32 Big_actor06_r1_face_b_tbl[];

/* Starts script N on the second face track: rewinds it and points it at the list. */
void Big_actor06_r1_face_b_set(s32 unused, s8 *face, s32 index) {
    face[0x11] = 0;
    face[0xF] = 0;
    face[0x10] = -1;
    *(s32 *)(face + 8) = Big_actor06_r1_face_b_tbl[index];
}

s32 Uv_cell_offset(s32, s32, s32, s32);
void Model_part_uv_copy(void *, s32, s32);

/* Steps the two face scripts (tracks on model parts 0x11 and 0x13 copied to 0x10 and
   0x12): 0x7E holds the last picture and 0x7F starts over. A changed picture is put
   on the model. */
void Big_actor06_r1_face_step(u8 *actor, FaceAnim *face) {
    s8 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].frame = face->frames[0][face->track[0].index];
    if (face->track[0].frame != face->track[0].prevFrame) {
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x110010,
                      Uv_cell_offset(face->track[0].frame, 0x33, 0x37, 5));
    }
    face->track[0].prevFrame = face->track[0].frame;

    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].frame = face->frames[1][face->track[1].index];
    if (face->track[1].frame != face->track[1].prevFrame) {
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x130012,
                      Uv_cell_offset(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

RODATA_FILE(08);
/* Scene actor: plays animation 6 until its own frame count reaches 0x92, then 7 until
 * that ends, then 8. Face lists change at set frames of the scene's cue. */
void Big_actor06_r2_main(u8 *actor) {
    typedef struct { s16 x, y, z, w; } Pos_8010702C;
    typedef struct { s32 x, y, z, w; } Fixed_8010702C;
    void Big_actor06_r2_face_a_set();
    void Big_actor06_r2_face_b_set();
    void Big_actor06_r2_face_step();
    u8 *state = actor + 0x4E0;

    *(Pos_8010702C *)(actor + 0x2C) = *(Pos_8010702C *)(actor + 0x14);
    *(Fixed_8010702C *)(actor + 0x34) = *(Fixed_8010702C *)(actor + 0x1C);
    *(Pos_8010702C *)(actor + 0x5C) = *(Pos_8010702C *)(actor + 0x54);
    actor[0xAD] = actor[0xAC];
    switch (actor[8]) {
    case 0:
        actor[0] |= 2;
        ((void (*)())Obj_model_set)(actor, 0);
        *(s32 *)(actor + 0x158) = 0x2000200;
        *(s32 *)(actor + 0x15C) = 0x200;
        *(s16 *)(actor + 0x15E) = 0x4210;
        *(s32 *)(actor + 0x78) = 0;
        actor[0xAC] = 6;
        actor[0xAD] = 0xFF;
        *(s16 *)(state + 2) = 0x37;
        *(s16 *)state = 0;
        Big_actor06_r2_face_a_set(actor, state, 0);
        Big_actor06_r2_face_b_set(actor, state, 0);
        actor[8]++;
    case 1:
        if (*(s16 *)state == 0x92) {
            actor[8]++;
        }
        break;
    case 2:
        actor[0xAC] = 7;
        *(s16 *)(state + 2) = 0;
        actor[8]++;
        break;
    case 3:
        if (*(s8 *)(actor + 0xA7) == -1) {
            actor[8]++;
        }
        break;
    case 4:
        actor[0xAC] = 8;
        actor[8]++;
        break;
    case 5:
        break;
    }
    (*(s16 *)state)++;
    switch (Scene_cue_time) {
    case 0x1E:
        Big_actor06_r2_face_b_set(actor, state, 1);
        break;
    case 0x37:
        Big_actor06_r2_face_b_set(actor, state, 1);
        break;
    case 0x87:
        Big_actor06_r2_face_a_set(actor, state, 1);
        Big_actor06_r2_face_b_set(actor, state, 0);
        break;
    case 0x91:
        Big_actor06_r2_face_b_set(actor, state, 1);
        break;
    case 0x2D:
    case 0xAF:
        Big_actor06_r2_face_b_set(actor, state, 0);
        break;
    }
    Big_actor06_r2_face_step(actor, state);
    if (actor[0xAC] != actor[0xAD]) {
        Obj_anim_set(actor, actor[0xAC], *(s16 *)(state + 2));
    } else {
        Obj_anim_step((UpdateActor *)actor);
    }
}

extern s32 Big_actor06_r2_face_a_tbl[];

/* Starts script N on the first face track: rewinds it and points it at the list. */
void Big_actor06_r2_face_a_set(s32 unused, s8 *face, s32 index) {
    face[0xE] = 0;
    face[0xC] = 0;
    face[0xD] = -1;
    *(s32 *)(face + 4) = Big_actor06_r2_face_a_tbl[index];
}

extern s32 Big_actor06_r2_face_b_tbl[];

/* Starts script N on the second face track: rewinds it and points it at the list. */
void Big_actor06_r2_face_b_set(s32 unused, s8 *face, s32 index) {
    face[0x11] = 0;
    face[0xF] = 0;
    face[0x10] = -1;
    *(s32 *)(face + 8) = Big_actor06_r2_face_b_tbl[index];
}

/* Steps the two face scripts (tracks on model parts 0x11 and 0x13 copied to 0x10 and
   0x12): 0x7E holds the last picture and 0x7F starts over. A changed picture is put
   on the model. */
void Big_actor06_r2_face_step(u8 *actor, FaceAnim *face) {
    s8 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].frame = face->frames[0][face->track[0].index];
    if (face->track[0].frame != face->track[0].prevFrame) {
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x110010,
                      Uv_cell_offset(face->track[0].frame, 0x33, 0x37, 5));
    }
    face->track[0].prevFrame = face->track[0].frame;

    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].frame = face->frames[1][face->track[1].index];
    if (face->track[1].frame != face->track[1].prevFrame) {
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x130012,
                      Uv_cell_offset(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

extern s32 Big_actor06_r3_face_a_tbl[];

/* Starts the numbered list of timed frames on the first face track. */
void Big_actor06_r3_face_a_set(u8 *anim, s32 index) {
    anim[4] = 0;
    *(s32 *)(anim + 8) = Big_actor06_r3_face_a_tbl[index];
    anim[5] = 0;
}

extern s32 Big_actor06_r3_face_b_tbl[];

/* Starts the numbered list of timed frames on the second face track. */
void Big_actor06_r3_face_b_set(u8 *anim, s32 index) {
    anim[6] = 0;
    *(s32 *)(anim + 12) = Big_actor06_r3_face_b_tbl[index];
    anim[7] = 0;
}

/* Steps the two face tracks. Each list holds pairs of picture and frames to wait;
 * 0x7E holds and 0x7F starts over. A new picture is copied onto its model part. */
void Big_actor06_r3_face_step(u8 *actor, u8 *face) {
    s8 wait0;
    s8 wait1;

    wait0 = M2C_FIELD(face, s8 *, 0x5);
    if (wait0 == 0) {
        if (M2C_FIELD(face, s8 * *, 0x8)[M2C_FIELD(face, s8 *, 0x4)] != 0x7E) {
            if (M2C_FIELD(face, s8 * *, 0x8)[M2C_FIELD(face, s8 *, 0x4)] == 0x7F) {
                M2C_FIELD(face, s8 *, 0x4) = 0;
            }
            Model_part_uv_copy(M2C_FIELD(actor, void * *, 0x88), 0x110010, Uv_cell_offset(M2C_FIELD(face, s8 * *, 0x8)[M2C_FIELD(face, s8 *, 0x4)], 0x33, 0x37, 5));
            M2C_FIELD(face, s8 *, 0x5) = M2C_FIELD(face, u8 * *, 0x8)[M2C_FIELD(face, s8 *, 0x4) + 1];
            M2C_FIELD(face, s8 *, 0x4) += 2;
        }
    } else {
        M2C_FIELD(face, s8 *, 0x5) = wait0 - 1;
    }
    wait1 = M2C_FIELD(face, s8 *, 0x7);
    if (wait1 == 0) {
        if (M2C_FIELD(face, s8 * *, 0xC)[M2C_FIELD(face, s8 *, 0x6)] != 0x7E) {
            if (M2C_FIELD(face, s8 * *, 0xC)[M2C_FIELD(face, s8 *, 0x6)] == 0x7F) {
                M2C_FIELD(face, s8 *, 0x6) = 0;
            }
            Model_part_uv_copy(M2C_FIELD(actor, void * *, 0x88), 0x130012, Uv_cell_offset(M2C_FIELD(face, s8 * *, 0xC)[M2C_FIELD(face, s8 *, 0x6)], 0x33, 0x37, 5));
            M2C_FIELD(face, s8 *, 0x7) = M2C_FIELD(face, u8 * *, 0xC)[M2C_FIELD(face, s8 *, 0x6) + 1];
            M2C_FIELD(face, s8 *, 0x6) += 2;
        }
    } else {
        M2C_FIELD(face, s8 *, 0x7) = wait1 - 1;
    }
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Vec_8010761C;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} Fixed_8010761C;

typedef struct {
    u8 flags;
    u8 pad01[7];
    u8 step;
    u8 pad09[3];
    u8 count;
    u8 options;
    u8 pad0E[6];
    Vec_8010761C pos;
    Fixed_8010761C fixed;
    Vec_8010761C lastPos;
    Fixed_8010761C lastFixed;
    s16 speedX;
    s16 speedY;
    s16 speed;
    u8 pad4A[0xA];
    Vec_8010761C turn;
    Vec_8010761C lastTurn;
    u8 pad64[0x14];
    s32 blend;
    u8 pad7C[0xDC];
    s32 light;
    s32 shade;
    u8 pad160[0x380];
    u8 face[1];
} Actor_8010761C;

typedef struct {
    u8 pad00[9];
    u8 step;
    u8 pad0A[6];
    s32 time;
} Scene_8010761C;

/* Scene actor (byte 8 is its step): sets up, holds a pose in steps 1 and 4 and walks
 * forward in steps 2 and 3. Something else must move it on from steps 1 and 3. In part 6 of
 * the scene it changes its face at set frames of the cue and steps the face. */
void Big_actor06_r3_main(void *arg) {
    extern u8 Scene_work[];
    void Obj_model_set();
    void Obj_anim_set(void *, s32, s32);
    void Obj_model_build_yaw();
    void Obj_pose_unpack();
    Actor_8010761C *actor = arg;
    Scene_8010761C *scene = (Scene_8010761C *)Scene_work;
    u8 *face;

    actor->lastPos = actor->pos;
    actor->lastFixed = actor->fixed;
    actor->lastTurn = actor->turn;
    face = actor->face;
    switch (actor->step) {
    case 0:
        actor->flags |= 2;
        ((void (*)(void *, s32))Obj_model_set)(actor, 0);
        actor->light = 0x2000200;
        actor->shade = 0x200;
        ((u16 *)&actor->shade)[1] = 0x4210;
        actor->blend = 0;
        actor->speedX = 0;
        actor->speedY = 0;
        actor->speed = 0;
        actor->count = 0;
        actor->options = 0;
        Big_actor06_r3_face_a_set(face, 0);
        Big_actor06_r3_face_b_set(face, 0);
        Obj_anim_set(actor, 1, 0);
        actor->step++;
        break;
    case 2:
        actor->speed = 0x20;
        actor->step++;
    case 3:
        Obj_move_by_heading(actor, actor->speed, 0, 0);
        ((void (*)(void *))Obj_anim_step)(actor);
        break;
    case 1:
    case 4:
        Obj_pose_unpack(actor);
        Obj_model_build_yaw(actor);
        break;
    }
    if (scene->step == 6) {
        if (scene->time == 0x2D) {
            Big_actor06_r3_face_a_set(face, 1);
        } else if (scene->time == 0x35) {
            Big_actor06_r3_face_a_set(face, 0);
        } else if (scene->time == 0x41) {
            Big_actor06_r3_face_b_set(face, 2);
        } else if (scene->time == 0x96) {
            Big_actor06_r3_face_b_set(face, 0);
        } else if (scene->time == 0xA0) {
            Big_actor06_r3_face_a_set(face, 1);
        } else if (scene->time == 0xA8) {
            Big_actor06_r3_face_a_set(face, 0);
        } else if (scene->time == 0xC8) {
            Big_actor06_r3_face_a_set(face, 1);
        } else if (scene->time == 0xD0) {
            Big_actor06_r3_face_a_set(face, 0);
        } else if (scene->time == 0xDA) {
            Big_actor06_r3_face_b_set(face, 1);
        } else if (scene->time == 0xE6) {
            Big_actor06_r3_face_b_set(face, 0);
        }
        ((void (*)(void *, void *))Big_actor06_r3_face_step)(actor, face);
    }
}

extern void (*Big_actor06_r5_act_tbl[])(u8 *);

/* Runs the action (byte 9), steps the animation unless byte 0xD is set, then steps the two face
 * tracks kept at 0x4E0. */
void Big_actor06_r5_main(u8 *actor) {
    WideFaceAnim *face = (WideFaceAnim *)(actor + 0x4E0);

    Big_actor06_r5_act_tbl[actor[9]](actor);
    if (*(s8 *)(actor + 0xD) == 0) {
        Obj_anim_step((UpdateActor *)actor);
    }
    Big_actor06_r5_face_step(actor, face);
}

/* Action 0: sets up the model, starts animation 1 and face list 6, then goes to
 * action 1. */
void Big_actor06_r5_act_init(u8 *actor) {
    void Big_actor06_r5_face_set();
    void Obj_model_set();

    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x42100200;
    actor[0] |= 2;
    ((void (*)(u8 *, s32))Obj_model_set)(actor, 0);
    Obj_anim_set(actor, 1, 0);
    ((void (*)(u8 *, u8 *, s32))Big_actor06_r5_face_set)(actor, actor + 0x4E0, 6);
    actor[0xD] = 0;
    actor[9]++;
}

void Big_actor06_r5_face_set();

/* Action 1: changes the face list and the animation at set frames of the scene's
 * cue. */
void Big_actor06_r5_act1(u8 *actor) {
    u8 *face = actor + 0x4E0;

    switch (*(s32 *)&Scene_cue_time) {
    case 0x1E:
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 2, 0);
        ((void (*)(void *, void *, s32))Big_actor06_r5_face_set)(actor, face, 0);
        break;
    case 0x2D:
        ((void (*)(void *, void *, s32))Big_actor06_r5_face_set)(actor, face, 1);
        break;
    case 0x5F:
        ((void (*)(void *, void *, s32))Big_actor06_r5_face_set)(actor, face, 2);
        break;
    case 0x64:
        ((void (*)(void *, void *, s32))Big_actor06_r5_face_set)(actor, face, 3);
        break;
    case 0x78:
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 3, 0);
        break;
    case 0x8C:
        ((void (*)(void *, void *, s32))Big_actor06_r5_face_set)(actor, face, 4);
        break;
    case 0xBE:
        ((void (*)(void *, void *, s32))Big_actor06_r5_face_set)(actor, face, 5);
        break;
    }
}

extern s32 Big_actor06_r5_face_a_tbl[];
extern s32 Big_actor06_r5_face_b_tbl[];

/* Starts face script pair N: rewinds both tracks and points them at entry N of the two script
 * tables. The first argument is not used. */
void Big_actor06_r5_face_set(s32 unused, ChannelPair *face, s32 script_no) {
    face->first.timer = 0;
    face->first.step = 0;
    face->second.timer = 0;
    face->second.step = 0;
    face->second.current = -1;
    face->first.current = -1;
    face->firstScript = Big_actor06_r5_face_a_tbl[script_no];
    face->secondScript = Big_actor06_r5_face_b_tbl[script_no];
}

/* Steps the two face tracks, lists of 16-bit picture numbers: 0x3FFF holds the last
 * one and 0x7FFF starts over. A changed picture is copied onto its model part. */
void Big_actor06_r5_face_step(u8 *actor, WideFaceAnim *face) {
    s16 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x3FFF) {
        if (next == 0x7FFF) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].frame = face->frames[0][face->track[0].index];
    if (face->track[0].frame != face->track[0].prevFrame) {
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x110010,
                      Uv_cell_offset(face->track[0].frame, 0x33, 0x37, 5));
    }
    face->track[0].prevFrame = face->track[0].frame;

    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x3FFF) {
        if (next == 0x7FFF) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].frame = face->frames[1][face->track[1].index];
    if (face->track[1].frame != face->track[1].prevFrame) {
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x130012,
                      Uv_cell_offset(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

extern u8 Scene_part;
void Big_actor09_r1_face_a_set(s32 unused, s8 *entry, s32 index);
void Big_actor09_r1_face_b_set(s32 unused, s8 *entry, s32 index);
void Big_actor09_r1_face_step(u8 *actor, FaceAnim *face);

/* Scene actor (byte 8 is its step): holds the first pose of animation 1 until frame 10
 * of part 3, then plays it and changes its face at set frames of the cue. */
void Big_actor09_r1_main(UpdateActor *actor) {
    s8 *face;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    face = (s8 *)actor + 0x4E0;
    switch (actor->routine) {
    case 0:
        actor->flags |= 2;
        Obj_model_set(actor, 0);
        M2C_FIELD(actor, s32 *, 0x158) = 0x02000200;
        M2C_FIELD(actor, s32 *, 0x15C) = 0x200;
        actor->x15E = 0x4210;
        actor->action = 1;
        M2C_FIELD(actor, s32 *, 0x78) = 0;
        actor->prevAction = 0xFF;
        *(s16 *)(face + 2) = 0;
        Big_actor09_r1_face_a_set((s32)actor, face, 0);
        Big_actor09_r1_face_b_set((s32)actor, face, 0);
        actor->routine++;
        break;
    case 1:
        actor->prevAction = 0xFF;
        if (Scene_part == 3 && Scene_cue_time == 0xA) {
            Big_actor09_r1_face_a_set((s32)actor, face, 2);
            actor->routine++;
        }
        break;
    case 2:
        switch (Scene_cue_time) {
        case 0x1E:
            Big_actor09_r1_face_b_set((s32)actor, face, 2);
            break;
        case 0x32:
            Big_actor09_r1_face_a_set((s32)actor, face, 2);
            break;
        case 0x46:
            Big_actor09_r1_face_b_set((s32)actor, face, 2);
            break;
        case 0x8C:
            Big_actor09_r1_face_a_set((s32)actor, face, 2);
        case 0x3C:
            Big_actor09_r1_face_b_set((s32)actor, face, 1);
            break;
        }
        break;
    }
    Big_actor09_r1_face_step((u8 *)actor, (FaceAnim *)face);
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, *(s16 *)(face + 2));
    } else {
        Obj_anim_step(actor);
    }
}

extern s32 Big_actor09_r1_face_a_tbl[];

/* Starts script N on the first face track: rewinds it and points it at the list. */
void Big_actor09_r1_face_a_set(s32 unused, s8 *face, s32 index) {
    face[0xE] = 0;
    face[0xC] = 0;
    face[0xD] = -1;
    *(s32 *)(face + 4) = Big_actor09_r1_face_a_tbl[index];
}

extern s32 Big_actor09_r1_face_b_tbl[];

/* Starts script N on the second face track: rewinds it and points it at the list. */
void Big_actor09_r1_face_b_set(s32 unused, s8 *face, s32 index) {
    face[0x11] = 0;
    face[0xF] = 0;
    face[0x10] = -1;
    *(s32 *)(face + 8) = Big_actor09_r1_face_b_tbl[index];
}

/* Advances the two face tracks by one entry a frame: 0x7E holds the last picture and
 * 0x7F starts over. A changed picture is copied onto its model part. */
void Big_actor09_r1_face_step(u8 *actor, FaceAnim *face) {
    s8 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].frame = face->frames[0][face->track[0].index];
    if (face->track[0].frame != face->track[0].prevFrame) {
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x10000F,
                      Uv_cell_offset(face->track[0].frame, 0x33, 0x37, 5));
    }
    face->track[0].prevFrame = face->track[0].frame;

    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].frame = face->frames[1][face->track[1].index];
    if (face->track[1].frame != face->track[1].prevFrame) {
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x120011,
                      Uv_cell_offset(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

/* Scene actor (byte 8 is its step): changes its face lists at set parts and frames of
 * the scene's cue and goes from animation 1 to 2 when part 4 starts. */
void Big_actor09_r2_main(UpdateActor *actor) {
    extern u8 Scene_work[];
    extern u8 Scene_part;
    extern s32 Scene_cue_time;
    extern void Big_actor09_r2_face_a_set();
    extern void Big_actor09_r2_face_b_set();
    extern void Big_actor09_r2_face_step();
    FaceAnim *face;
    u8 *scene;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    scene = Scene_work;
    face = (FaceAnim *)((u8 *)actor + 0x4E0);
    switch (actor->routine) {
    case 0:
        actor->flags |= 2;
        Obj_model_set(actor, 0);
        *(s32 *)((u8 *)actor + 0x158) = 0x2000200;
        *(s32 *)((u8 *)actor + 0x15C) = 0x200;
        actor->x15E = 0x4210;
        actor->action = 1;
        *(s32 *)((u8 *)actor + 0x78) = 0;
        actor->prevAction = 0xFF;
        *(s16 *)&face->pad0[2] = 0;
        ((void (*)(void *, void *, s32))Big_actor09_r2_face_a_set)(actor, face, 1);
        ((void (*)(void *, void *, s32))Big_actor09_r2_face_b_set)(actor, face, 0);
        actor->routine++;
        break;
    case 1:
        actor->prevAction = 0xFF;
        if (Scene_part == 3) {
            switch (Scene_cue_time) {
            case 0x37:
                ((void (*)(void *, void *, s32))Big_actor09_r2_face_a_set)(actor, face, 3);
                break;
            case 0x41:
                ((void (*)(void *, void *, s32))Big_actor09_r2_face_b_set)(actor, face, 2);
                actor->routine++;
                break;
            }
        }
        break;
    case 2:
        if (Scene_part == 3 && Scene_cue_time == 0x73) {
            ((void (*)(void *, void *, s32))Big_actor09_r2_face_b_set)(actor, face, 0);
        } else if (scene[9] == 4 && *(s32 *)&scene[0x10] == 1) {
            actor->action = 2;
            ((void (*)(void *, void *, s32))Big_actor09_r2_face_a_set)(actor, face, 1);
            ((void (*)(void *, void *, s32))Big_actor09_r2_face_b_set)(actor, face, 1);
            actor->routine++;
        }
        break;
    case 3:
        switch (Scene_cue_time) {
        case 0xA:
        case 0x28:
            ((void (*)(void *, void *, s32))Big_actor09_r2_face_b_set)(actor, face, 3);
            break;
        case 0x1E:
        case 0x4B:
            ((void (*)(void *, void *, s32))Big_actor09_r2_face_b_set)(actor, face, 1);
            break;
        case 0x5A:
            ((void (*)(void *, void *, s32))Big_actor09_r2_face_a_set)(actor, face, 3);
            break;
        }
        break;
    }
    ((void (*)(void *, void *))Big_actor09_r2_face_step)(actor, face);
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, *(s16 *)&face->pad0[2]);
    } else {
        Obj_anim_step(actor);
    }
}

extern s32 Big_actor09_r2_face_a_tbl[];

/* Starts script N on the first face track: rewinds it and points it at the list. */
void Big_actor09_r2_face_a_set(s32 unused, s8 *face, s32 index) {
    face[0xE] = 0;
    face[0xC] = 0;
    face[0xD] = -1;
    *(s32 *)(face + 4) = Big_actor09_r2_face_a_tbl[index];
}

extern s32 Big_actor09_r2_face_b_tbl[];

/* Starts script N on the second face track: rewinds it and points it at the list. */
void Big_actor09_r2_face_b_set(s32 unused, s8 *face, s32 index) {
    face[0x11] = 0;
    face[0xF] = 0;
    face[0x10] = -1;
    *(s32 *)(face + 8) = Big_actor09_r2_face_b_tbl[index];
}

/* Advances the two face tracks by one entry a frame: 0x7E holds the last picture and
 * 0x7F starts over. A changed picture is copied onto its model part. */
void Big_actor09_r2_face_step(u8 *actor, FaceAnim *face) {
    s8 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].frame = face->frames[0][face->track[0].index];
    if (face->track[0].frame != face->track[0].prevFrame) {
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x10000F,
                      Uv_cell_offset(face->track[0].frame, 0x33, 0x37, 5));
    }
    face->track[0].prevFrame = face->track[0].frame;

    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].frame = face->frames[1][face->track[1].index];
    if (face->track[1].frame != face->track[1].prevFrame) {
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x120011,
                      Uv_cell_offset(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

extern s32 Big_actor09_r3_face_a_tbl[];

/* Starts the numbered list of timed frames on the first face track. */
void Big_actor09_r3_face_a_set(u8 *anim, s32 index) {
    anim[4] = 0;
    *(s32 *)(anim + 8) = Big_actor09_r3_face_a_tbl[index];
    anim[5] = 0;
}

extern s32 Big_actor09_r3_face_b_tbl[];

/* Starts the numbered list of timed frames on the second face track. */
void Big_actor09_r3_face_b_set(u8 *anim, s32 index) {
    anim[6] = 0;
    *(s32 *)(anim + 12) = Big_actor09_r3_face_b_tbl[index];
    anim[7] = 0;
}

/* Steps the two face tracks. Each list holds pairs of picture and frames to wait;
 * 0x7E holds and 0x7F starts over. A new picture is copied onto its model part. */
void Big_actor09_r3_face_step(u8 *actor, u8 *face) {
    s8 wait0;
    s8 wait1;

    wait0 = M2C_FIELD(face, s8 *, 0x5);
    if (wait0 == 0) {
        if (M2C_FIELD(face, s8 * *, 0x8)[M2C_FIELD(face, s8 *, 0x4)] != 0x7E) {
            if (M2C_FIELD(face, s8 * *, 0x8)[M2C_FIELD(face, s8 *, 0x4)] == 0x7F) {
                M2C_FIELD(face, s8 *, 0x4) = 0;
            }
            Model_part_uv_copy(M2C_FIELD(actor, void * *, 0x88), 0x10000f, Uv_cell_offset(M2C_FIELD(face, s8 * *, 0x8)[M2C_FIELD(face, s8 *, 0x4)], 0x33, 0x37, 5));
            M2C_FIELD(face, s8 *, 0x5) = M2C_FIELD(face, u8 * *, 0x8)[M2C_FIELD(face, s8 *, 0x4) + 1];
            M2C_FIELD(face, s8 *, 0x4) += 2;
        }
    } else {
        M2C_FIELD(face, s8 *, 0x5) = wait0 - 1;
    }
    wait1 = M2C_FIELD(face, s8 *, 0x7);
    if (wait1 == 0) {
        if (M2C_FIELD(face, s8 * *, 0xC)[M2C_FIELD(face, s8 *, 0x6)] != 0x7E) {
            if (M2C_FIELD(face, s8 * *, 0xC)[M2C_FIELD(face, s8 *, 0x6)] == 0x7F) {
                M2C_FIELD(face, s8 *, 0x6) = 0;
            }
            Model_part_uv_copy(M2C_FIELD(actor, void * *, 0x88), 0x120011, Uv_cell_offset(M2C_FIELD(face, s8 * *, 0xC)[M2C_FIELD(face, s8 *, 0x6)], 0x33, 0x37, 5));
            M2C_FIELD(face, s8 *, 0x7) = M2C_FIELD(face, u8 * *, 0xC)[M2C_FIELD(face, s8 *, 0x6) + 1];
            M2C_FIELD(face, s8 *, 0x6) += 2;
        }
    } else {
        M2C_FIELD(face, s8 *, 0x7) = wait1 - 1;
    }
}

extern u8 Scene_work[];

typedef struct { s16 x, y, z, pad; } Vec16_80108668;
typedef struct { s32 x, y, z, pad; } Vec32_80108668;

/* Scene actor (byte 8 is its step): sets up with animation 3 and animates in steps 1
 * and 3. Changes its face at set frames of the scene's cue. */
void Big_actor09_r3_main(u8 *actor) {
    u8 *scene;
    u8 *face;

    *(Vec16_80108668 *)(actor + 0x2C) = *(Vec16_80108668 *)(actor + 0x14);
    *(Vec32_80108668 *)(actor + 0x34) = *(Vec32_80108668 *)(actor + 0x1C);
    *(Vec16_80108668 *)(actor + 0x5C) = *(Vec16_80108668 *)(actor + 0x54);
    scene = Scene_work;
    face = actor + 0x4E0;
    switch (actor[8]) {
    case 0:
        actor[0] |= 2;
        Obj_model_set((s32)actor, 0);
        *(s32 *)(actor + 0x158) = 0x02000200;
        *(s32 *)(actor + 0x15C) = 0x200;
        *(s16 *)(actor + 0x15E) = 0x4210;
        *(s32 *)(actor + 0x78) = 0;
        *(s16 *)(actor + 0x44) = 0;
        *(s16 *)(actor + 0x46) = 0;
        *(s16 *)(actor + 0x48) = 0;
        actor[0xC] = 0;
        actor[0xD] = 0;
        Big_actor09_r3_face_a_set(face, 0);
        Big_actor09_r3_face_b_set(face, 0);
        Obj_anim_set(actor, 3, 0);
        actor[8]++;
        break;
    case 1:
    case 3:
        Obj_anim_step((UpdateActor *)actor);
        break;
    case 2:
        break;
    }
    if (*(s32 *)(scene + 0x10) == 0xA) {
        Big_actor09_r3_face_b_set(face, 1);
    } else if (*(s32 *)(scene + 0x10) == 0x55) {
        Big_actor09_r3_face_b_set(face, 0);
        Big_actor09_r3_face_a_set(face, 1);
    } else if (*(s32 *)(scene + 0x10) == 0x69) {
        Big_actor09_r3_face_b_set(face, 1);
    } else if (*(s32 *)(scene + 0x10) == 0x96) {
        Big_actor09_r3_face_b_set(face, 0);
    } else if (*(s32 *)(scene + 0x10) == 0xA0 || *(s32 *)(scene + 0x10) == 0xAA) {
        Big_actor09_r3_face_a_set(face, 1);
    }
    Big_actor09_r3_face_step(actor, face);
}

/* Scene actor (byte 8 is its step): sets up on animation 1, stands still in step 1 and
 * animates in step 2. Something else must move it to step 2. */
void Big_actor0A_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    switch (actor->routine) {
    case 0:
        actor->flags |= 2;
        Obj_model_set(actor, 0);
        *(s32 *)((u8 *)actor + 0x158) = 0x02000200;
        *(s32 *)((u8 *)actor + 0x15C) = 0x200;
        actor->x15E = 0x4210;
        *(s32 *)((u8 *)actor + 0x78) = 0;
        actor->forward = 0;
        actor->rise = 0;
        *(s16 *)((u8 *)actor + 0x48) = 0;
        ((u8 *)actor)[0xC] = 0;
        actor->options = 0;
        Obj_anim_set(actor, 1, 0);
        actor->routine++;
        break;
    case 1:
        break;
    case 2:
        Obj_anim_step(actor);
        break;
    }
}

/* Sets the actor up with animation 0, then advances that animation every frame. */
void Big_actor0A_r1_main(UpdateActor *actor) {
    if (actor->routine == 0) {
        actor->flags |= 2;
        Obj_model_set(actor, 0);
        *(s32 *)((u8 *)actor + 0x158) = 0x2000200;
        *(s32 *)((u8 *)actor + 0x15C) = 0x42100200;
        *(s32 *)((u8 *)actor + 0x78) = 0;
        Obj_anim_set(actor, 0, 0);
        actor->routine++;
    } else {
        Obj_anim_step(actor);
    }
}

extern u8 Scene_work[];
extern void (*Big_actor0B_r1_mode_tbl[])(UpdateActor *, u8 *, u8 *);
/* Big actor 0x0B routine 1: saves last frame's place, runs the mode routine and the two face
 * tracks, then the animation. */
void Big_actor0B_r1_main(UpdateActor *actor) {
    u8 *face;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    face = (u8 *)actor + 0x4E0;
    Big_actor0B_r1_mode_tbl[actor->routine](actor, Scene_work, face);
    Big_actor0B_r1_face_step((u8 *)actor, (FaceAnim *)face);
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, *(s16 *)((u8 *)actor + 0x4E2));
    } else {
        Obj_anim_step(actor);
    }
}

void Big_actor0B_r1_face_a_set();
void Big_actor0B_r1_face_b_set();

/* Init: sets up the model and light values, asks for animation 9, starts a list on
 * each face track and goes to mode 1 at action 0. */
void Big_actor0B_r1_init(u8 *actor, s32 unused, s8 *face) {
    actor[0] |= 2;
    Obj_model_set(actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    actor[0xAC] = 9;
    *(s32 *)(actor + 0x78) = 0;
    actor[0xAD] = 0xFF;
    *(s16 *)(face + 0) = 0;
    *(s16 *)(face + 2) = 0;
    Big_actor0B_r1_face_a_set(actor, face, 6);
    Big_actor0B_r1_face_b_set(actor, face, 9);
    actor[9] = 0;
    actor[8]++;
}

RODATA_FILE(09);
typedef struct {
    u8 flags;
    u8 pad1[9 - 1];
    u8 step;
    u8 padA[0xA4 - 0xA];
    u8 frame;
    u8 padA5[0xA7 - 0xA5];
    s8 seqCode;
    u8 padA8[0xAC - 0xA8];
    u8 anim, prevAnim;
} Actor_80108BD4;

typedef struct {
    u8 pad0[9];
    u8 cut;
    u8 padA[0x10 - 0xA];
    s32 clock;
} Scene_80108BD4;

typedef struct {
    s16 wait, held;
} Face_80108BD4;

/* Mode 1: this actor's part of the scene, one step of byte 9 after another. Waits on
 * parts and frames of the scene's cue, on pose frames and on its own frame counts, changing its
 * animation and face lists. Setting the previous animation to 0xFF restarts it, which holds a
 * pose. */
void Big_actor0B_r1_play(void *arg, void *arg1, void *arg2) {
    Actor_80108BD4 *actor = arg;
    Scene_80108BD4 *scene = arg1;
    Face_80108BD4 *face = arg2;

    switch (actor->step) {
    case 0:
        if (actor->frame == 0xE) {
            actor->prevAnim = 0xFF;
            face->held = 0xE;
            actor->step++;
        }
        break;
    case 1:
        actor->prevAnim = 0xFF;
        if (scene->cut == 0) {
            switch (scene->clock) {
            case 0x14:
                Big_actor0B_r1_face_b_set((s32)actor, (s8 *)face, 1);
                break;
            case 0x28:
                Big_actor0B_r1_face_b_set((s32)actor, (s8 *)face, 11);
                break;
            case 0x5F:
                Big_actor0B_r1_face_b_set((s32)actor, (s8 *)face, 0);
                break;
            case 0x78:
                Big_actor0B_r1_face_a_set((s32)actor, (s8 *)face, 1);
                Big_actor0B_r1_face_b_set((s32)actor, (s8 *)face, 10);
                break;
            case 0x8C:
                Big_actor0B_r1_face_b_set((s32)actor, (s8 *)face, 1);
                break;
            case 0x96:
                Big_actor0B_r1_face_b_set((s32)actor, (s8 *)face, 10);
                break;
            case 0xC8:
                Big_actor0B_r1_face_b_set((s32)actor, (s8 *)face, 1);
                break;
            case 0xDC:
                Big_actor0B_r1_face_a_set((s32)actor, (s8 *)face, 3);
                Big_actor0B_r1_face_b_set((s32)actor, (s8 *)face, 2);
                actor->step++;
                break;
            }
        }
        break;
    case 2:
        if (scene->cut == 1 && scene->clock == 1) {
            actor->anim = 0xA;
            face->held = 0;
            Big_actor0B_r1_face_a_set((s32)actor, (s8 *)face, 2);
            Big_actor0B_r1_face_b_set((s32)actor, (s8 *)face, 6);
            actor->step++;
        }
        break;
    case 3:
        if (actor->seqCode == -1) {
            if (face->wait < 30) {
                face->wait++;
            } else {
                face->wait = 0;
                actor->step++;
            }
        }
        break;
    case 4:
        actor->anim = 0xB;
        face->held = 0;
        Big_actor0B_r1_face_a_set((s32)actor, (s8 *)face, 0);
        Big_actor0B_r1_face_b_set((s32)actor, (s8 *)face, 11);
        actor->step++;
        break;
    case 5:
        if (scene->cut == 2) {
            switch (scene->clock) {
            case 0xA:
                Big_actor0B_r1_face_a_set((s32)actor, (s8 *)face, 8);
                Big_actor0B_r1_face_b_set((s32)actor, (s8 *)face, 4);
                break;
            case 0x19:
                Big_actor0B_r1_face_b_set((s32)actor, (s8 *)face, 11);
                break;
            case 0x30:
                Big_actor0B_r1_face_b_set((s32)actor, (s8 *)face, 4);
                break;
            }
        } else if (scene->cut == 4 && scene->clock == 1) {
            actor->anim = 0xC;
            face->held = 0;
            Big_actor0B_r1_face_a_set((s32)actor, (s8 *)face, 2);
            Big_actor0B_r1_face_b_set((s32)actor, (s8 *)face, 12);
            actor->step++;
        }
        break;
    case 6:
        actor->prevAnim = 0xFF;
        if (face->wait < 10) {
            face->wait++;
        } else {
            Big_actor0B_r1_face_a_set((s32)actor, (s8 *)face, 4);
            face->wait = 0;
            actor->step++;
        }
        break;
    case 7:
        if (scene->cut == 4) {
            switch (scene->clock) {
            case 0x19:
                Big_actor0B_r1_face_b_set((s32)actor, (s8 *)face, 1);
                break;
            case 0x37:
                Big_actor0B_r1_face_b_set((s32)actor, (s8 *)face, 12);
                break;
            case 0x55:
                Big_actor0B_r1_face_a_set((s32)actor, (s8 *)face, 2);
                Big_actor0B_r1_face_b_set((s32)actor, (s8 *)face, 5);
                break;
            case 0x7D:
                Big_actor0B_r1_face_b_set((s32)actor, (s8 *)face, 12);
                break;
            case 0xC3:
                Big_actor0B_r1_face_b_set((s32)actor, (s8 *)face, 1);
                break;
            }
        } else if (scene->cut == 5 && scene->clock == 1) {
            actor->anim = 0xD;
            face->held = 0;
            Big_actor0B_r1_face_a_set((s32)actor, (s8 *)face, 5);
            Big_actor0B_r1_face_b_set((s32)actor, (s8 *)face, 7);
            actor->step++;
        }
        break;
    case 8:
        if (actor->frame == 0xE) {
            actor->prevAnim = 0xFF;
            face->held = 0xE;
            Big_actor0B_r1_face_a_set((s32)actor, (s8 *)face, 7);
            Big_actor0B_r1_face_b_set((s32)actor, (s8 *)face, 13);
            actor->step++;
        }
        break;
    case 9:
        actor->prevAnim = 0xFF;
        switch (scene->clock) {
        case 0x32:
            Big_actor0B_r1_face_a_set((s32)actor, (s8 *)face, 5);
            Big_actor0B_r1_face_b_set((s32)actor, (s8 *)face, 7);
            break;
        case 0x3C:
            Big_actor0B_r1_face_b_set((s32)actor, (s8 *)face, 13);
            break;
        case 0x64:
            Big_actor0B_r1_face_b_set((s32)actor, (s8 *)face, 7);
            break;
        case 0x78:
            Big_actor0B_r1_face_a_set((s32)actor, (s8 *)face, 7);
            Big_actor0B_r1_face_b_set((s32)actor, (s8 *)face, 13);
            actor->step++;
            break;
        }
        break;
    case 10:
        if (actor->frame == 0x20) {
            actor->prevAnim = 0xFF;
            face->held = 0x20;
            actor->step++;
        }
        break;
    case 11:
        actor->prevAnim = 0xFF;
        if (scene->clock == 0xAA) {
            Big_actor0B_r1_face_a_set((s32)actor, (s8 *)face, 5);
            Big_actor0B_r1_face_b_set((s32)actor, (s8 *)face, 7);
        } else if (scene->clock == 0xC8) {
            Big_actor0B_r1_face_a_set((s32)actor, (s8 *)face, 7);
            Big_actor0B_r1_face_b_set((s32)actor, (s8 *)face, 13);
            actor->step++;
        }
        break;
    case 12:
        if (scene->clock == 0xF3) {
            Big_actor0B_r1_face_a_set((s32)actor, (s8 *)face, 5);
            Big_actor0B_r1_face_b_set((s32)actor, (s8 *)face, 8);
        }
        break;
    }
}

extern s32 Big_actor0B_r1_face_a_tbl[];

/* Starts script N on the first face track: rewinds it and points it at the list. */
void Big_actor0B_r1_face_a_set(s32 unused, s8 *face, s32 index) {
    face[0xE] = 0;
    face[0xC] = 0;
    face[0xD] = -1;
    *(s32 *)(face + 4) = Big_actor0B_r1_face_a_tbl[index];
}

extern s32 Big_actor0B_r1_face_b_tbl[];

/* Starts script N on the second face track: rewinds it and points it at the list. */
void Big_actor0B_r1_face_b_set(s32 unused, s8 *face, s32 index) {
    face[0x11] = 0;
    face[0xF] = 0;
    face[0x10] = -1;
    *(s32 *)(face + 8) = Big_actor0B_r1_face_b_tbl[index];
}

/* Steps the two looping frame lists of a face (0x7E holds, 0x7F restarts) and copies the picture of a
   track whose frame changed onto its model part. */
void Big_actor0B_r1_face_step(u8 *actor, FaceAnim *face) {
    s8 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].frame = face->frames[0][face->track[0].index];
    if (face->track[0].frame != face->track[0].prevFrame) {
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x110010,
                      Uv_cell_offset(face->track[0].frame, 0x2A, 0x40, 6));
    }
    face->track[0].prevFrame = face->track[0].frame;

    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].frame = face->frames[1][face->track[1].index];
    if (face->track[1].frame != face->track[1].prevFrame) {
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x130012,
                      Uv_cell_offset(face->track[1].frame, 0x2A, 0x40, 6));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

RODATA_FILE(10);
/* Scene actor (byte 8 is its step): changes its animation and face lists at set parts
 * and frames of the scene's cue. */
void Big_actor0B_r2_main(void *arg) {
#define actor ((UpdateActor *)arg)
#define PART (scene[9])
#define CUE_TIME (*(s32 *)(scene + 0x10))
#define FACE_A(index) ((void (*)(void *, void *, s32))Big_actor0B_r2_face_a_set)(actor, face, index)
#define FACE_B(index) ((void (*)(void *, void *, s32))Big_actor0B_r2_face_b_set)(actor, face, index)
    extern u8 Scene_work[];
    void Big_actor0B_r2_face_a_set(s32 unused, s8 *entry, s32 index);
    void Big_actor0B_r2_face_b_set(s32 unused, s8 *entry, s32 index);
    void Big_actor0B_r2_face_step(u8 *actor_, FaceAnim *face);
    u8 *scene;
    s16 *face;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    scene = Scene_work;
    actor->prevAction = actor->action;
    face = (s16 *)((u8 *)arg + 0x4E0);
    switch (actor->routine) {
    case 0:
        actor->flags |= 2;
        ((void (*)(void *, s32))Obj_model_set)(actor, 0);
        *(s32 *)((u8 *)arg + 0x158) = 0x2000200;
        *(s32 *)((u8 *)arg + 0x15C) = 0x200;
        actor->x15E = 0x4210;
        actor->action = 1;
        *(s32 *)((u8 *)arg + 0x78) = 0;
        actor->prevAction = 0xFF;
        face[1] = 0;
        FACE_A(5);
        FACE_B(5);
        actor->routine++;
        break;
    case 1:
        if (((u8 *)arg)[0xA4] == 0x1D) {
            FACE_A(6);
            actor->prevAction = 0xFF;
            face[1] = 0x1D;
            actor->routine++;
        }
        break;
    case 2:
        actor->prevAction = 0xFF;
        if (CUE_TIME == 50) {
            FACE_B(10);
        } else if (CUE_TIME == 90) {
            FACE_A(0);
            FACE_B(6);
            actor->routine++;
        } else if (CUE_TIME == 160) {
            actor->routine++;
        }
        break;
    case 3:
        switch (PART) {
        case 1:
            break;
        case 2:
            if (CUE_TIME == 1) {
                actor->action = 2;
                face[1] = 0;
                FACE_B(0);
                actor->routine++;
            }
            break;
        }
        break;
    case 4:
        switch (CUE_TIME) {
        case 10:
            FACE_A(7);
            FACE_B(7);
            break;
        case 60:
            FACE_A(8);
            FACE_B(8);
            break;
        case 130:
            FACE_A(2);
            FACE_B(2);
            actor->action = 3;
            face[1] = 0;
            actor->routine++;
            break;
        }
        break;
    case 5:
        if (PART == 2) {
            if (CUE_TIME == 150) {
                FACE_A(8);
                FACE_B(8);
            } else if (CUE_TIME == 200) {
                FACE_A(2);
                FACE_B(2);
            }
        } else if (PART == 3) {
            if (CUE_TIME == 1) {
                actor->action = 4;
                face[1] = 0;
                actor->routine++;
            }
        }
        break;
    case 6:
        if (CUE_TIME == 1) {
            FACE_A(9);
            FACE_B(9);
        } else if (CUE_TIME == 60) {
            FACE_A(4);
            FACE_B(4);
        }
        break;
    }
    Big_actor0B_r2_face_step((u8 *)actor, (FaceAnim *)face);
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, face[1]);
    } else {
        Obj_anim_step(actor);
    }
#undef actor
#undef PART
#undef CUE_TIME
#undef FACE_A
#undef FACE_B
}

extern s32 Big_actor0B_r2_face_a_tbl[];

/* Starts script N on the first face track: rewinds it and points it at the list. */
void Big_actor0B_r2_face_a_set(s32 unused, s8 *face, s32 index) {
    face[0xE] = 0;
    face[0xC] = 0;
    face[0xD] = -1;
    *(s32 *)(face + 4) = Big_actor0B_r2_face_a_tbl[index];
}

extern s32 Big_actor0B_r2_face_b_tbl[];

/* Starts script N on the second face track: rewinds it and points it at the list. */
void Big_actor0B_r2_face_b_set(s32 unused, s8 *face, s32 index) {
    face[0x11] = 0;
    face[0xF] = 0;
    face[0x10] = -1;
    *(s32 *)(face + 8) = Big_actor0B_r2_face_b_tbl[index];
}

/* Steps the two looping frame lists of a face (0x7E holds, 0x7F restarts) and copies the picture of a
   track whose frame changed onto its model part. */
void Big_actor0B_r2_face_step(u8 *actor, FaceAnim *face) {
    s8 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].frame = face->frames[0][face->track[0].index];
    if (face->track[0].frame != face->track[0].prevFrame) {
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x110010,
                      Uv_cell_offset(face->track[0].frame, 0x2A, 0x40, 6));
    }
    face->track[0].prevFrame = face->track[0].frame;

    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].frame = face->frames[1][face->track[1].index];
    if (face->track[1].frame != face->track[1].prevFrame) {
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x130012,
                      Uv_cell_offset(face->track[1].frame, 0x2A, 0x40, 6));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

extern s32 Big_actor0B_r3_face_a_tbl[];

/* Starts the numbered list of timed frames on the first face track. */
void Big_actor0B_r3_face_a_set(u8 *anim, s32 index) {
    anim[4] = 0;
    *(s32 *)(anim + 8) = Big_actor0B_r3_face_a_tbl[index];
    anim[5] = 0;
}

extern s32 Big_actor0B_r3_face_b_tbl[];

/* Starts the numbered list of timed frames on the second face track. */
void Big_actor0B_r3_face_b_set(u8 *anim, s32 index) {
    anim[6] = 0;
    *(s32 *)(anim + 12) = Big_actor0B_r3_face_b_tbl[index];
    anim[7] = 0;
}

/* Steps the two face tracks. Each list holds pairs of picture and frames to wait;
 * 0x7E holds and 0x7F starts over. A new picture is copied onto its model part. */
void Big_actor0B_r3_face_step(u8 *actor, u8 *face) {
    s8 wait0;
    s8 wait1;

    wait0 = M2C_FIELD(face, s8 *, 0x5);
    if (wait0 == 0) {
        if (M2C_FIELD(face, s8 * *, 0x8)[M2C_FIELD(face, s8 *, 0x4)] != 0x7E) {
            if (M2C_FIELD(face, s8 * *, 0x8)[M2C_FIELD(face, s8 *, 0x4)] == 0x7F) {
                M2C_FIELD(face, s8 *, 0x4) = 0;
            }
            Model_part_uv_copy(M2C_FIELD(actor, void * *, 0x88), 0x110010, Uv_cell_offset(M2C_FIELD(face, s8 * *, 0x8)[M2C_FIELD(face, s8 *, 0x4)], 0x2A, 0x40, 6));
            M2C_FIELD(face, s8 *, 0x5) = M2C_FIELD(face, u8 * *, 0x8)[M2C_FIELD(face, s8 *, 0x4) + 1];
            M2C_FIELD(face, s8 *, 0x4) += 2;
        }
    } else {
        M2C_FIELD(face, s8 *, 0x5) = wait0 - 1;
    }
    wait1 = M2C_FIELD(face, s8 *, 0x7);
    if (wait1 == 0) {
        if (M2C_FIELD(face, s8 * *, 0xC)[M2C_FIELD(face, s8 *, 0x6)] != 0x7E) {
            if (M2C_FIELD(face, s8 * *, 0xC)[M2C_FIELD(face, s8 *, 0x6)] == 0x7F) {
                M2C_FIELD(face, s8 *, 0x6) = 0;
            }
            Model_part_uv_copy(M2C_FIELD(actor, void * *, 0x88), 0x130012, Uv_cell_offset(M2C_FIELD(face, s8 * *, 0xC)[M2C_FIELD(face, s8 *, 0x6)], 0x2A, 0x40, 6));
            M2C_FIELD(face, s8 *, 0x7) = M2C_FIELD(face, u8 * *, 0xC)[M2C_FIELD(face, s8 *, 0x6) + 1];
            M2C_FIELD(face, s8 *, 0x6) += 2;
        }
    } else {
        M2C_FIELD(face, s8 *, 0x7) = wait1 - 1;
    }
}

/* Scene actor that acts only in part 2 of a shot: sets up on frame 1 of the cue,
 * animates in frames 0x16 to 0x3D and from 0x1AF on, and changes its face at set frames. */
void Big_actor0B_r3_main(UpdateActor *actor) {
    extern u8 Scene_part;
    extern s32 Scene_cue_time;
    u8 *face = (u8 *)actor + 0x4E0;
    u8 *scene = Scene_work;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    if (Scene_part == 2) {
        if (Scene_cue_time == 1) {
            actor->flags |= 2;
            Obj_model_set(actor, 0);
            *(s32 *)((u8 *)actor + 0x158) = 0x02000200;
            *(s32 *)((u8 *)actor + 0x15C) = 0x200;
            actor->x15E = 0x4210;
            *(s32 *)((u8 *)actor + 0x78) = 0;
            actor->forward = 0;
            actor->rise = 0;
            *(s16 *)((u8 *)actor + 0x48) = 0;
            *((u8 *)actor + 0xC) = 0;
            actor->options = 0;
            Big_actor0B_r3_face_a_set(face, 0);
            Big_actor0B_r3_face_b_set(face, 0);
            Obj_anim_set(actor, 5, 0);
        } else if ((Scene_cue_time >= 0x16 && Scene_cue_time < 0x3E) || Scene_cue_time >= 0x1AF) {
            Obj_anim_step(actor);
        }
        switch (*(s32 *)(scene + 0x10)) {
        case 0x14:
        case 0x69:
        case 0xB4:
        case 0x12C:
        case 0x1AE:
            Big_actor0B_r3_face_b_set(face, 1);
            break;
        case 0x4B:
        case 0x10E:
        case 0x1F4:
            Big_actor0B_r3_face_a_set(face, 1);
        case 0xA5:
        case 0x17C:
            Big_actor0B_r3_face_b_set(face, 0);
            break;
        case 0x19A:
            Big_actor0B_r3_face_a_set(face, 1);
            break;
        }
        Big_actor0B_r3_face_step((u8 *)actor, face);
    }
}

extern void (*Big_actor0B_r4_act_tbl[])(u8 *);

/* Runs the action (byte 9), steps the animation unless byte 0xD is set, then steps the two face
 * tracks kept at 0x4E0. */
void Big_actor0B_r4_main(u8 *actor) {
    WideFaceAnim *face = (WideFaceAnim *)(actor + 0x4E0);

    Big_actor0B_r4_act_tbl[actor[9]](actor);
    if (*(s8 *)(actor + 0xD) == 0) {
        Obj_anim_step((UpdateActor *)actor);
    }
    Big_actor0B_r4_face_step(actor, face);
}

/* Action 0: sets up the model, then takes the action and animation for the scene's
 * shot (2, 4, 8 or 11; otherwise it stays in action 0). A non-zero byte 0xD keeps the animation
 * from advancing. */
void Big_actor0B_r4_act_init(u8 *actor) {
    extern u8 Scene_shot;
    void Big_actor0B_r4_face_set();
    u8 *face;

    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x42100200;
    actor[0] |= 2;
    Obj_model_set(actor, 0);
    face = actor + 0x4E0;
    switch (Scene_shot) {
    case 2:
        Obj_anim_set(actor, 1, 0);
        actor[9] = 1;
        break;
    case 4:
        *(s16 *)(actor + 0x18) = 0xFA;
        Obj_anim_set(actor, 3, 0);
        actor[9] = 3;
        break;
    case 8:
        *(s16 *)(actor + 0x18) = 0xF0;
        Obj_anim_set(actor, 4, 0);
        actor[9] = 4;
        break;
    case 11:
        Obj_anim_set(actor, 7, 0);
        actor[9] = 5;
        actor[0xD]++;
        break;
    }
    Big_actor0B_r4_face_set(actor, face, 0);
    actor[0xA] = 0;
    actor[0xD]++;
}

/* Action 1: face list 0 and a running animation at first; the animation is frozen at
 * frame 0x14 of the cue, and the face list changes at frames 0x23 and 0x122. */
void Big_actor0B_r4_act1(void *arg0) {
    void Big_actor0B_r4_face_set(s32 unused, ChannelPair *face, s32 index);
    u8 *actor = arg0;
    ChannelPair *face = (ChannelPair *)(actor + 0x4E0);

    if (actor[0xA] == 0) {
        actor[0xD] = 0;
        actor[0xA]++;
        Big_actor0B_r4_face_set((s32)actor, face, 0);
    }
    switch (Scene_cue_time) {
    case 0x14:
        actor[0xD]++;
        break;
    case 0x23:
        Big_actor0B_r4_face_set((s32)actor, face, 1);
        break;
    case 0x122:
        Big_actor0B_r4_face_set((s32)actor, face, 2);
        break;
    }
}

/* Action 2: starts animation 2 and face list 3, then changes the face list at frames
 * 0x19 and 0x55 of the scene's cue. No code read here selects this action. */
void Big_actor0B_r4_act2(u8 *actor) {
    u8 *face = actor + 0x4E0;

    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 2, 0);
        Big_actor0B_r4_face_set((s32)actor, (void *)face, 3);
        actor[0xD] = 0;
        actor[0xA]++;
    }
    switch (Scene_cue_time) {
    case 0x19:
        Big_actor0B_r4_face_set((s32)actor, (void *)face, 4);
        break;
    case 0x55:
        Big_actor0B_r4_face_set((s32)actor, (void *)face, 5);
        break;
    }
}

/* Action 3: starts face list 6 and lets the animation run; face list 7 at frame 0x37
 * of the scene's cue. */
void Big_actor0B_r4_act3(u8 *actor) {
    void Big_actor0B_r4_face_set();
    u8 *face = actor + 0x4E0;

    if (actor[0xA] == 0) {
        ((void (*)(u8 *, u8 *, s32))Big_actor0B_r4_face_set)(actor, face, 6);
        actor[0xD] = 0;
        actor[0xA]++;
    }
    if (Scene_cue_time == 0x37) {
        ((void (*)(u8 *, u8 *, s32))Big_actor0B_r4_face_set)(actor, face, 7);
    }
}

void Big_actor0B_r4_face_set();

/* Action 4: changes the face list, the animation and whether it is frozen at set
 * frames of the scene's cue. */
void Big_actor0B_r4_act4(u8 *actor) {
    u8 *face = actor + 0x4E0;

    switch (*(s32 *)&Scene_cue_time) {
    case 1:
    case 0x2D:
        ((void (*)(void *, void *, s32))Big_actor0B_r4_face_set)(actor, face, 8);
        break;
    case 5:
        ((void (*)(void *, void *, s32))Big_actor0B_r4_face_set)(actor, face, 9);
        actor[0xD] = 0;
        break;
    case 0x50:
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 5, 0);
        actor[0xD] = 0;
        break;
    case 0x78:
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 6, 0);
        ((void (*)(void *, void *, s32))Big_actor0B_r4_face_set)(actor, face, 8);
        actor[0xD] = 0;
        break;
    case 0xB4:
        ((void (*)(void *, void *, s32))Big_actor0B_r4_face_set)(actor, face, 9);
        actor[0xD]++;
        break;
    }
}

void Big_actor0B_r4_face_set(s32 unused, ChannelPair *channels, s32 index);

/* Action 5: starts face list 10 once. The animation is left as it is. */
void Big_actor0B_r4_act5(u8 *actor) {
    ChannelPair *face = (ChannelPair *)(actor + 0x4E0);

    if (actor[0xA] == 0) {
        Big_actor0B_r4_face_set((s32)actor, face, 0xA);
        actor[0xA]++;
    }
}

/* Action 6: changes the face list and animation at set frames of the scene's cue. A
 * cue routine of scene 0x34 selects this action. */
void Big_actor0B_r4_act6(u8 *actor) {
    ChannelPair *face = (ChannelPair *)(actor + 0x4E0);

    switch (Scene_cue_time) {
    case 0x32:
    case 0xA5:
    case 0x1E0:
        Big_actor0B_r4_face_set((s32)actor, face, 0xC);
        break;
    case 0x5A:
        Big_actor0B_r4_face_set((s32)actor, face, 0xD);
        break;
    case 0xB9:
        Obj_anim_set(actor, 7, 0);
        actor[0xD] = 0;
        break;
    case 0xC8:
        Big_actor0B_r4_face_set((s32)actor, face, 0xE);
        break;
    case 0x104:
        Big_actor0B_r4_face_set((s32)actor, face, 0xE);
        break;
    case 0xEB:
    case 0x136:
        Big_actor0B_r4_face_set((s32)actor, face, 0xF);
        break;
    case 0x140:
        Obj_anim_set(actor, 8, 0);
        Big_actor0B_r4_face_set((s32)actor, face, 0xA);
        actor[0xD] = 0;
        break;
    case 0x168:
        Big_actor0B_r4_face_set((s32)actor, face, 0xD);
        break;
    case 1:
    case 0x1AE:
        Big_actor0B_r4_face_set((s32)actor, face, 0xB);
        break;
    }
}

extern s32 Big_actor0B_r4_face_tbl[];

/* Starts one numbered list of face pictures on both face tracks. */
void Big_actor0B_r4_face_set(s32 unused, ChannelPair *face, s32 index) {
    face->second.current = -1;
    face->first.current = -1;
    face->first.timer = 0;
    face->first.step = 0;
    face->second.timer = 0;
    face->second.step = 0;
    face->firstScript = (void *)Big_actor0B_r4_face_tbl[index];
    face->secondScript = (void *)Big_actor0B_r4_face_tbl[index];
}

/* Steps both face tracks one entry a call (0x3FFF holds; 0x7FFF goes back to the start) and, when a
 * track's picture changes, copies that cell (42 x 64; 6 a row) onto its model part. */
void Big_actor0B_r4_face_step(u8 *actor, WideFaceAnim *face) {
    s16 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x3FFF) {
        if (next == 0x7FFF) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].frame = face->frames[0][face->track[0].index];
    if (face->track[0].frame != face->track[0].prevFrame) {
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x110010,
                      Uv_cell_offset(face->track[0].frame, 0x2A, 0x40, 6));
    }
    face->track[0].prevFrame = face->track[0].frame;

    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x3FFF) {
        if (next == 0x7FFF) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].frame = face->frames[1][face->track[1].index];
    if (face->track[1].frame != face->track[1].prevFrame) {
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x130012,
                      Uv_cell_offset(face->track[1].frame, 0x2A, 0x40, 6));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

/* Entry: runs the mode routine. */
void Big_actor0F_main(u8 *obj) {
    Big_actor0F_mode_tbl[obj[0x8]](obj);
}

void Hud_alert_mark_hold();
extern u8 **Big_actor_param_tbl;
typedef struct { s32 object, state; } Slot_8010A530;
typedef struct { s16 x, y, z, pad; } Vec16_8010A530;

/* Mode 0. Model, scale and colour; life is 16 times byte 8 of the kind's row in
   Big_actor_param_tbl. Starts it on its circle round the origin (pause 0x80, shot delay 0x3C),
   clears the eight hit words; sets the life gauge's mark blinking. Then mode 1, action 0. */
void Big_actor0F_init(u8 *actor) {
    extern Slot_8010A530 Big_actor0F_hit_word_tbl[];
    u8 *own;
    u32 i;
    s16 life;
    u8 lifeUnit;
    u8 kind;
    u8 **table;

    *(s16 *)(actor + 0x158) = 0x200;
    *(s16 *)(actor + 0x15A) = 0x200;
    *(s16 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x56) = 0x400;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x48) = 0;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x44) = 0;
    *(s16 *)(actor + 0x50) = 0;
    *(s16 *)(actor + 0x4E) = 0;
    *(s16 *)(actor + 0x4C) = 0;
    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    own = actor + 0x4E0;
    Hud_alert_mark_hold();
    kind = actor[2];
    actor[0xC] = 0;
    table = Big_actor_param_tbl;
    *(s32 *)(actor + 0x78) = 0;
    lifeUnit = table[kind][8];
    *(s16 *)(actor + 0xB2) = 0;
    actor[0x74] = 1;
    *(s16 *)(own + 8) = 0;
    *(s16 *)(own + 0xA) = 0;
    *(s16 *)(own + 0xC) = 0;
    life = lifeUnit * 16;
    *(s16 *)(actor + 0xB0) = life;
    *(s16 *)(actor + 0x6E) = life;
    *(Vec16_8010A530 *)(own + 0x10) = *(Vec16_8010A530 *)(own + 8);
    *(s16 *)own = *(s16 *)(actor + 0x56) + 0x400;
    *(s16 *)(actor + 0x14) = *(s16 *)(own + 8);
    *(s16 *)(actor + 0x18) = *(s16 *)(own + 0xC) - 0xE00;
    *(s16 *)(actor + 0x16) = *(s16 *)(own + 0xA) - 0x800;
    *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0x14) << 16;
    *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
    *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
    for (i = 0; i < 8; i++) {
        Big_actor0F_hit_word_tbl[i].object = 0;
        Big_actor0F_hit_word_tbl[i].state = 0;
    }
    *(s16 *)(own + 2) = 0x80;
    *(s16 *)(own + 4) = 0x3C;
    *(s16 *)(own + 6) = 0;
    Obj_anim_set(actor, 0, 0);
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
}

extern void (*Big_actor0F_act_tbl[])(UpdateActor *);
void Big_actor0F_damage_take(UpdateActor *);
void Big_actor0F_hit_add(u8 *actor);

/* Mode 1. Saves the pose, takes this frame's damage, runs the action, then changes or steps the
   animation. Adds its hit spheres again unless it is in mode 2 or action 3 (dying). */
void Big_actor0F_play(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    actor->x15E = 0x4210;
    Big_actor0F_damage_take(actor);
    Big_actor0F_act_tbl[actor->step](actor);
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
    if (actor->routine != 2 && actor->step != 3) {
        Big_actor0F_hit_add(actor);
    }
}

typedef struct {
    s32 damage, x4;
} Hit_8010A7E4;
M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
void Big_actor0F_die_start(void *arg0);

/* Unless already dying (action 3), takes the damage of the first of the eight hit words that has
   any off life, with sound 0xA0 and a flash. At 0 or less it starts the death. */
void Big_actor0F_damage_take(UpdateActor *target) {
    extern Hit_8010A7E4 Big_actor0F_hit_word_tbl[];
    u8 *actor = (u8 *)target;
    s32 i;
    s32 damage;

    if (actor[9] == 3) {
        return;
    }
    i = 0;
    while (1) {
        damage = Big_actor0F_hit_word_tbl[i].damage & 0xFFFFFF;
        if (damage != 0) {
            goto hit;
        }
        i++;
        if (i >= 8) {
            return;
        }
    }
hit:
    *(s16 *)(actor + 0x6E) -= damage;
    Sound_call(0xA0, 0, 0);
    *(s16 *)(actor + 0x15E) = 0x7FFF;
    if (*(s16 *)(actor + 0x6E) <= 0) {
        Big_actor0F_die_start(actor);
    }
}

typedef struct { s16 x, y, z, pad; } Vec_8010A884;
typedef struct { s32 state, pad; } Trail_8010A884;
extern s8 Big_actor0F_hit_joint_tbl[];
extern s16 Big_actor0F_hit_radius_tbl[];
extern Vec_8010A884 Big_actor0F_hit_pos_tbl[];
extern Trail_8010A884 Big_actor0F_hit_word_tbl[];
void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

/* Clears the eight hit words, then adds a hit sphere on each of eight joints (joint and radius
   from two tables). All but the first set state bit 0x80, so homing shots can aim at them. */
void Big_actor0F_hit_add(u8 *actor) {
    u32 i;

    for (i = 0; i < 8; i++) {
        Big_actor0F_hit_word_tbl[i].state = 0;
        Big_actor0F_hit_pos_tbl[i] = *(Vec_8010A884 *)(actor + Big_actor0F_hit_joint_tbl[i] * 8 + 0x180);
        if (i == 0) {
            Hit_sphere_add(&Big_actor0F_hit_pos_tbl[0], Big_actor0F_hit_radius_tbl[0], 0, 0x8000, actor[1],
                          &Big_actor0F_hit_word_tbl[0].state, 0x04080000, 0, 0);
        } else {
            Hit_sphere_add(&Big_actor0F_hit_pos_tbl[i], Big_actor0F_hit_radius_tbl[i], 0, 0x8000, actor[1],
                          &Big_actor0F_hit_word_tbl[i].state, 0x04080000, 0, 0x80);
        }
    }
}

#include "stage_orbit_8010a9cc.h"
/* Action 0. Flies a circle of radius 0xE00 round the origin, 0x800 above the centre height,
   firing homing shots in bursts of three. After its pause, 1 chance in 64 each frame to start
   action 1 (the pass) or action 2 (the climb and dive). */
void Big_actor0F_act_circle(u8 *actor) {
    void Big_actor0F_pass_start();
    void Big_actor0F_dive_start();
    void Big_actor0F_homing_shot_spawn();
    s32 rcos(s16);
    s32 rsin(s16);
    Orbit_8010A9CC *own = (Orbit_8010A9CC *)(actor + 0x4E0);

    *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) - 0xC) & 0xFFF;
    own->heading = (*(u16 *)(actor + 0x56) - 0x400) & 0xFFF;
    *(s16 *)(actor + 0x14) = (u32)(rsin(own->heading) * 7) >> 3;
    *(s16 *)(actor + 0x16) = own->height - 0x800;
    *(s16 *)(actor + 0x18) = (u32)(rcos(own->heading) * 7) >> 3;
    *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0x14) << 16;
    *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
    *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
    if (own->delay == 0) {
        if (own->shots == 2) {
            own->delay = 0xC8;
            own->shots = 0;
        } else {
            own->delay = 0xF;
            own->shots++;
        }
        Big_actor0F_homing_shot_spawn(actor);
        Sound_call(0x1A3, 0, 0);
    } else {
        own->delay--;
    }
    if (own->wait == 0) {
        if ((rand() & 0x3F) == 0) {
            if (rand() & 1) {
                Big_actor0F_dive_start(actor);
            } else {
                Big_actor0F_pass_start(actor);
            }
        }
    } else {
        own->wait--;
    }
}

/* Action 1, the pass: flies out, turns back over the middle of the circle dropping shots, and turns again to
   the place it left. Runs the step routine (byte 0xA). */
void Big_actor0F_act_pass(u8 *work) {
    Big_actor0F_act_pass_step_tbl[work[0xa]](work);
}

/* Action 1 step 0: flies straight for 0x40 frames. Then sets the centre of a turn 0x700 units to
   one side (animation 1) and goes to the next step. */
void Big_actor0F_act_pass_out(void *arg0) {
    typedef struct { s16 x, y, z, pad; } Vec_8010AB78;
    typedef struct { u8 pad0[2]; s16 timer; s16 count; u8 pad6[0x1A - 6]; Vec_8010AB78 pos; s16 angle; } Work_8010AB78;
    M2C_UNK Obj_move_by_heading(void *, s16, s16, s16);
    void Vec_move_by_heading();
    u8 *actor = arg0;
    Work_8010AB78 *own = (Work_8010AB78 *)(actor + 0x4E0);
    s32 fixed[4];

    Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
    if (own->timer == 0) {
        actor[0xAC] = 1;
        own->pos = *(Vec_8010AB78 *)(actor + 0x14);
        own->angle = (*(u16 *)(actor + 0x56) - 0x400) & 0xFFF;
        fixed[0] = own->pos.x << 16;
        fixed[1] = own->pos.y << 16;
        fixed[2] = own->pos.z << 16;
        Vec_move_by_heading(&own->pos, fixed, own->angle, 0x7000, 0, 0);
        own->timer = 0x40;
        own->count = 0;
        own->angle = (own->angle + 0x800) & 0xFFF;
        actor[0xA]++;
    } else {
        own->timer--;
    }
}

#include "stage_vectors_8010ac6c.h"
/* Action 1 step 1: half a turn of radius 0x700 round the saved centre (0x20 a frame for 0x40
   frames), changing animation on the way. Then 0x58 frames for the next step. */
void Big_actor0F_act_pass_turn(u8 *actor) {
    extern M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
    void Vec_move_by_heading();
    u8 *own = actor + 0x4E0;
    Pos_8010AC6C pos;
    Fixed_8010AC6C fixed;

    if (actor[0xAC] == 1 && *(s8 *)(actor + 0xA7) != 0) {
        actor[0xAC] = 3;
    }
    if (*(s16 *)(own + 2) == 0x14) {
        actor[0xAC] = 2;
    }
    if (actor[0xAC] == 2 && *(s8 *)(actor + 0xA7) != 0) {
        actor[0xAC] = 0;
    }
    if (*(s16 *)(own + 2) == 0) {
        actor[0xAC] = 0;
        Sound_call(0x1A4, 0, 0);
        *(s16 *)(own + 2) = 0x58;
        *(s16 *)(own + 4) = 0;
        actor[0xA]++;
    } else {
        pos = *(Pos_8010AC6C *)(own + 0x1A);
        fixed.x = pos.x << 16;
        fixed.y = pos.y << 16;
        fixed.z = pos.z << 16;
        Vec_move_by_heading(&pos, &fixed, *(s16 *)(own + 0x22), 0x7000, 0, 0);
        *(u16 *)(own + 0x22) = (*(u16 *)(own + 0x22) - 0x20) & 0xFFF;
        *(Pos_8010AC6C *)(actor + 0x14) = pos;
        *(Fixed_8010AC6C *)(actor + 0x1C) = fixed;
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) - 0x20) & 0xFFF;
        (*(u16 *)(own + 2))--;
    }
}

s32 Vec_move_by_heading();
void Big_actor0F_side_shot_try();

/* Action 1 step 2: flies straight, dropping pairs of shots while the player is near. At the end
   of the time sets the second turn's centre and goes to the next step. */
void Big_actor0F_act_pass_drop(u8 *actor) {
    typedef struct { s16 x, y, z, pad; } SVec_8010AE0C;
    typedef struct { s32 x, y, z, pad; } LVec_8010AE0C;
    LVec_8010AE0C fixed;

    ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
    if (*(s16 *)(actor + 0x4E2) == 0) {
        actor[0xAC] = 1;
        *(SVec_8010AE0C *)(actor + 0x4FA) = *(SVec_8010AE0C *)(actor + 0x14);
        *(s16 *)(actor + 0x502) = (*(u16 *)(actor + 0x56) - 0x400) & 0xFFF;
        fixed.x = *(s16 *)(actor + 0x4FA) << 16;
        fixed.y = *(s16 *)(actor + 0x4FC) << 16;
        fixed.z = *(s16 *)(actor + 0x4FE) << 16;
        ((void (*)(void *, void *, s32, s32, s32, s32))Vec_move_by_heading)(actor + 0x4FA, &fixed, *(s16 *)(actor + 0x502), 0x7000, 0, 0);
        *(s16 *)(actor + 0x4E2) = 0x40;
        *(s16 *)(actor + 0x502) = (*(u16 *)(actor + 0x502) + 0x800) & 0xFFF;
        actor[0xA]++;
    } else {
        ((void (*)(void *))Big_actor0F_side_shot_try)(actor);
        (*(u16 *)(actor + 0x4E2))--;
    }
}

typedef struct {
    s16 x0;
    s16 timer;
    u8 pad04[0x1A - 4];
    s16 center[4];
    s16 angle;
} Circle_8010AF08;

/* Action 1 step 3: the second half turn, like step 1, then 0x18 frames for the last step. */
void Big_actor0F_act_pass_turn_back(UpdateActor *actor) {
    ActorVector pos;
    ActorFixed fixed;
    Circle_8010AF08 *own = (Circle_8010AF08 *)((u8 *)actor + 0x4E0);

    if (actor->action == 1 && actor->seqCode != 0) {
        actor->action = 3;
    }
    if (own->timer == 0x14) {
        actor->action = 2;
    }
    if (actor->action == 2 && actor->seqCode != 0) {
        actor->action = 0;
    }
    if (own->timer == 0) {
        actor->action = 0;
        own->timer = 0x18;
        actor->padA[0]++;
        return;
    }
    pos = *(ActorVector *)own->center;
    fixed.x = pos.x << 16;
    fixed.y = pos.y << 16;
    fixed.z = pos.z << 16;
    Vec_move_by_heading(&pos, &fixed, own->angle, 0x7000, 0, 0);
    own->angle = (own->angle - 0x20) & 0xFFF;
    actor->pos = pos;
    actor->fixed = fixed;
    actor->rot.y = (actor->rot.y - 0x20) & 0xFFF;
    own->timer--;
}

M2C_UNK Big_actor0F_circle_resume();

/* Action 1 step 4: flies straight until the time runs out, then is put back on the circle. */
void Big_actor0F_act_pass_end(u8 *actor) {
    Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
    if (*(s16 *)(actor + 0x4E2) == 0) {
        Big_actor0F_circle_resume(actor);
    } else {
        *(s16 *)(actor + 0x4E2) -= 1;
    }
}

/* Action 2, the dive: climbs, dives toward the middle, stays there spraying shots and flies on to the far
   side of the circle. Runs the step routine (byte 0xA). */
void Big_actor0F_act_dive(u8 *work) {
    Big_actor0F_act_dive_step_tbl[work[0xa]](work);
}

/* Action 2 step 0: climbs until the animation gives its cue, then animation 4 and a 0x22 frame
   turn. */
void Big_actor0F_act_dive_climb(u8 *actor) {
    Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
    if (((s8 *)actor)[0xA7] != 0) {
        actor[0xAC] = 4;
        *(s16 *)(actor + 0x4E2) = 0x22;
        actor[0xA]++;
    }
}

M2C_UNK Obj_move_by_heading(void *, s16, s16, s16);

/* Action 2 step 1: moves for 0x22 frames, turning 0x20 a frame except in the last two, then
   animation 7. */
void Big_actor0F_act_dive_turn(void *actor) {
    if (M2C_FIELD(actor, s16 *, 0x4E2) == 0) {
        M2C_FIELD(actor, s8 *, 0xAC) = 7;
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
        return;
    }
    Obj_move_by_heading(actor, M2C_FIELD(actor, s16 *, 0x44), M2C_FIELD(actor, s16 *, 0x46), M2C_FIELD(actor, s16 *, 0x48));
    if (M2C_FIELD(actor, s16 *, 0x4E2) >= 3) {
        M2C_FIELD(actor, u16 *, 0x56) = (u16) ((M2C_FIELD(actor, u16 *, 0x56) - 0x20) & 0xFFF);
    }
    M2C_FIELD(actor, s16 *, 0x4E2) = (s16) ((u16) M2C_FIELD(actor, s16 *, 0x4E2) - 1);
}

M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);

/* Action 2 step 2: waits for the animation's cue, then sets the dive (forward 0x400, down 0x900)
   for 0x20 frames with sound 0x1A7. */
void Big_actor0F_act_dive_wait(void *actor) {
    if (M2C_FIELD(actor, s8 *, 0xA7) != 0) {
        M2C_FIELD(actor, s16 *, 0x44) = 0x400;
        M2C_FIELD(actor, s16 *, 0x46) = 0x900;
        M2C_FIELD(actor, s16 *, 0x48) = 0;
        M2C_FIELD(actor, s16 *, 0x4E2) = 0x20;
        Sound_call(0x1A7, 0, 0);
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
}

M2C_UNK Obj_move_by_heading(void *, s16, s16, s16);

/* Action 2 step 3: dives until the time runs out, then 0x5A frames for the next step. */
void Big_actor0F_act_dive_fall(void *actor) {
    if (M2C_FIELD(actor, s16 *, 0x4E2) == 0) {
        M2C_FIELD(actor, s16 *, 0x4E2) = 0x5A;
        M2C_FIELD(actor, s16 *, 0x4E4) = 0;
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
        return;
    }
    Obj_move_by_heading(actor, M2C_FIELD(actor, s16 *, 0x44), M2C_FIELD(actor, s16 *, 0x46), M2C_FIELD(actor, s16 *, 0x48));
    M2C_FIELD(actor, s16 *, 0x4E2) = (s16) ((u16) M2C_FIELD(actor, s16 *, 0x4E2) - 1);
}

extern u8 Big_actor0F_bob_tbl[];

/* Action 2 step 4: for 0x5A frames stays in place, bobbing by the wave table and spraying shots.
   Then forward 0x500, down 0x180 for 0x40 frames with sound 0x1A8. */
void Big_actor0F_act_dive_shoot(u8 *actor) {
    s16 timer = *(s16 *)(actor + 0x4E2);

    if (timer == 0) {
        *(s16 *)(actor + 0x44) = 0x500;
        *(s16 *)(actor + 0x46) = 0x180;
        *(s16 *)(actor + 0x4E2) = 0x40;
        Sound_call(0x1A8, 0, 0);
        actor[0xA]++;
    } else {
        *(s32 *)(actor + 0x20) = (*(s16 *)(actor + 0x16) += (s8)Big_actor0F_bob_tbl[timer & 0xF]) << 16;
        Big_actor0F_spray_shot_try(actor);
        (*(s16 *)(actor + 0x4E2))--;
    }
}

M2C_UNK Obj_move_by_heading(void *, s16, s16, s16);

/* Action 2 step 5: flies on for 0x40 frames, still going down a little, across to the far side of the
   circle. Then animation 8. */
void Big_actor0F_act_dive_cross(void *actor) {
    if (M2C_FIELD(actor, s16 *, 0x4E2) == 0) {
        M2C_FIELD(actor, s8 *, 0xAC) = 8;
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
        return;
    }
    Obj_move_by_heading(actor, M2C_FIELD(actor, s16 *, 0x44), M2C_FIELD(actor, s16 *, 0x46), M2C_FIELD(actor, s16 *, 0x48));
    M2C_FIELD(actor, s16 *, 0x4E2) = (s16) ((u16) M2C_FIELD(actor, s16 *, 0x4E2) - 1);
}

M2C_UNK Big_actor0F_circle_resume();

/* Action 2 step 6: turns 0x20 a frame until the animation's cue, then is put back on the circle. */
void Big_actor0F_act_dive_return(void *actor) {
    M2C_FIELD(actor, u16 *, 0x56) = (u16) ((M2C_FIELD(actor, u16 *, 0x56) - 0x20) & 0xFFF);
    if (M2C_FIELD(actor, s8 *, 0xA7) != 0) {
        Big_actor0F_circle_resume();
    }
}

M2C_UNK Sound_fade_request(M2C_UNK);
M2C_UNK Hud_alert_mark_off();
M2C_UNK Big_actor0F_die_move();
extern u8 Sound_fade_bits;

/* Action 3, dying: moves with blasts. Once no sound fade is pending, requests fade bits 0x10 and
   turns the life gauge's mark off. After 0x96 frames and the fade, byte 0xC = 1 and mode 2. */
void Big_actor0F_act_die(void *actor) {
    s16 timer;
    void *own;

    Big_actor0F_die_move();
    own = actor + 0x4E0;
    if ((M2C_FIELD(actor, u8 *, 0xA) == 0) && (Sound_fade_bits == 0)) {
        Sound_fade_request(0x10);
        Hud_alert_mark_off();
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
    timer = M2C_FIELD(own, s16 *, 2);
    if (timer == 0) {
        if ((M2C_FIELD(actor, u8 *, 0xA) != 0) && (Sound_fade_bits == 0)) {
            M2C_FIELD(actor, s8 *, 0xC) = 1;
            M2C_FIELD(actor, s8 *, 8) = 2;
            M2C_FIELD(actor, s8 *, 9) = 0;
            M2C_FIELD(actor, u8 *, 0xA) = 0U;
        }
    } else {
        M2C_FIELD(own, s16 *, 2) = (s16) (timer - 1);
    }
}

/* Puts the actor back at the saved place and heading on its circle: action 0, a pause of 0x80 and
   a shot delay of 0x1E. */
M2C_UNK Big_actor0F_circle_resume(UpdateActor *actor) {
    actor->pos = *(ActorVector *)((u8 *)actor + 0x4F0);
    actor->rot.y = *(s16 *)((u8 *)actor + 0x4F8);
    actor->fixed.x = actor->pos.x << 16;
    actor->fixed.y = actor->pos.y << 16;
    actor->fixed.z = actor->pos.z << 16;
    *(s16 *)((u8 *)actor + 0x4E2) = 0x80;
    *(s16 *)((u8 *)actor + 0x4E4) = 0x1E;
    *(s16 *)((u8 *)actor + 0x4E6) = 0;
    actor->step = 0;
    actor->padA[0] = 0;
}

#include "stage_home_8010b58c.h"
/* Starts action 1, the pass: saves place and heading to come back to, then flies forward at speed
   0x600 for 0x40 frames. */
void Big_actor0F_pass_start(u8 *actor) {
    *(Vec_8010B58C *)(actor + 0x4F0) = *(Vec_8010B58C *)(actor + 0x14);
    *(s16 *)(actor + 0x4E2) = 0x40;
    *(s16 *)(actor + 0x44) = 0x600;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x48) = 0;
    actor[9] = 1;
    actor[0xA] = 0;
    *(u16 *)(actor + 0x4F8) = *(u16 *)(actor + 0x56);
}

M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
s32 rcos(s16);
s32 rsin(s16);

/* Starts action 2, the climb and dive: the place to come back to is set on the circle half a turn
   round from the current heading. Then animation 5, climbing at 0x600, sound 0x1A6. */
void Big_actor0F_dive_start(void *actor) {
    s16 circleAngle;
    s16 backHeading;

    backHeading = (M2C_FIELD(actor, u16 *, 0x56) + 0x800) & 0xFFF;
    circleAngle = (backHeading - 0x400) & 0xFFF;
    M2C_FIELD(actor, s16 *, 0x4F8) = backHeading;
    M2C_FIELD(actor, s16 *, 0x4E0) = circleAngle;
    M2C_FIELD(actor, s16 *, 0x4F0) = (s16) ((u32) (rsin(circleAngle) * 7) >> 3);
    M2C_FIELD(actor, s16 *, 0x4F2) = (s16) (M2C_FIELD(actor, u16 *, 0x4EA) - 0x800);
    M2C_FIELD(actor, s16 *, 0x4F4) = (s16) ((u32) (rcos(M2C_FIELD(actor, s16 *, 0x4E0)) * 7) >> 3);
    M2C_FIELD(actor, s8 *, 0xAC) = 5;
    Sound_call(0x1A6, 0, 0);
    M2C_FIELD(actor, s16 *, 0x46) = -0x600;
    M2C_FIELD(actor, s16 *, 0x44) = 0;
    M2C_FIELD(actor, s16 *, 0x48) = 0;
    M2C_FIELD(actor, s8 *, 9) = 2;
    M2C_FIELD(actor, s8 *, 0xA) = 0;
}

/* Starts dying (action 3): animation 9, 0x96 frames, slow forward drift, voices 0x11 and 0x13
   off, and four emitters of effect kind 0 at points on the body. The call passes five of the six
   arguments, so the emitters' last one is whatever is on the stack. */
void Big_actor0F_die_start(void *arg0) {
    typedef struct { s16 x, y, z, pad; } Vec_8010B68C;
    typedef struct { u8 joint, drop; } Piece_8010B68C;
    typedef struct { s16 pad0, timer, count; u8 pad6[0x24 - 6]; s32 handle[4]; } Work_8010B68C;
    extern Piece_8010B68C Big_actor0F_body_point_tbl[];
    u8 *actor = arg0;
    M2C_UNK Sound_voice_off(M2C_UNK);
    Work_8010B68C *own = (Work_8010B68C *)(actor + 0x4E0);
    Vec_8010B68C pos;
    u32 i;

    Obj_anim_set(actor, 9, 0);
    own->timer = 0x96;
    *(s16 *)(actor + 0x44) = 0x280;
    own->count = 0;
    *(s16 *)(actor + 0x46) = 1;
    Sound_voice_off(0x11);
    Sound_voice_off(0x13);
    for (i = 0; i < 4; i++) {
        pos = *(Vec_8010B68C *)(actor + Big_actor0F_body_point_tbl[i].joint * 8 + 0x180);
        pos.y -= Big_actor0F_body_point_tbl[i].drop;
        own->handle[i] = ((s32 (*)(void *, s32, s32, s32, s32))Effect00_emitter_spawn)(&pos, 0x80, 1, 0x10, -8);
    }
    actor[9] = 3;
    actor[0xA] = 0;
}

#include "stage_emitter_8010b7a4.h"
/* One frame of the dying actor: moves it, sets off three blasts at random joints every few
   frames, and keeps the four emitters on their body points. */
M2C_UNK Big_actor0F_die_move(actor)
    u8 *actor;
{
    extern Anchor_8010B7A4 Big_actor0F_body_point_tbl[];
    extern u8 Big_actor0F_blast_wait_tbl[];
    extern u8 Big_actor0F_blast_joint_tbl[];
    u8 *own = actor + 0x4E0;
    Pos_8010B7A4 pos;
    u32 i;
    u8 joint;
    u8 *blast;
    u8 *Effect_alloc();

    Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
    if (*(s16 *)(actor + 0x4E4) == 0) {
        *(s16 *)(actor + 0x4E4) = (s8)Big_actor0F_blast_wait_tbl[rand() & 7];
        for (i = 0; i < 3; i++) {
            joint = Big_actor0F_blast_joint_tbl[rand() & 0xF];
            blast = Effect_alloc();
            if (blast != 0) {
                blast[0] = 5;
                blast[2] = 0x80;
                blast[3] = 2;
                *(Pos_8010B7A4 *)(blast + 0x38) = *(Pos_8010B7A4 *)(actor + joint * 8 + 0x180);
                blast[0xD] = 2;
            }
        }
    } else {
        (*(s16 *)(actor + 0x4E4))--;
    }
    for (i = 0; i < 4; i++) {
        pos = *(Pos_8010B7A4 *)(actor + Big_actor0F_body_point_tbl[i].joint * 8 + 0x180);
        pos.y -= Big_actor0F_body_point_tbl[i].drop;
        *(s16 *)(*(u8 **)(own + i * 4 + 0x24) + 0x1C) = pos.x;
        *(s16 *)(*(u8 **)(own + i * 4 + 0x24) + 0x1E) = pos.y;
        *(s16 *)(*(u8 **)(own + i * 4 + 0x24) + 0x20) = pos.z;
    }
}

void Big_actor0F_side_shot_spawn();

/* While the player is within 4000, spawns a shot from each side every third frame. The spread is
   wider when nearer (level 0, 2 or 3; level 1 is always overwritten by 2). */
void Big_actor0F_side_shot_try(u8 *actor) {
    s32 spread;

    if (*(u32 *)(actor + 0x80) <= 0xF42400) {
        if (*(s16 *)(actor + 0x4E4) == 0) {
            *(s16 *)(actor + 0x4E4) = 2;
            spread = *(u32 *)(actor + 0x80) <= 0x53EC60;
            if (*(u32 *)(actor + 0x80) <= 0x557300) {
                spread = 2;
            }
            if (*(u32 *)(actor + 0x80) <= 0x225510) {
                spread = 3;
            }
            ((void (*)(void *, s32, s32))Big_actor0F_side_shot_spawn)(actor, 0, spread);
            ((void (*)(void *, s32, s32))Big_actor0F_side_shot_spawn)(actor, 1, spread);
            ((void (*)(s32, s32, s32))Sound_call)(0x1A5, 0, 0);
        } else {
            (*(s16 *)(actor + 0x4E4))--;
        }
    }
}

typedef struct {
    s16 side, forward;
} MuzzleOffset_8010BA40;

typedef struct {
    u8 kind, x1, x2, x3, x4;
    u8 pad05[0xF - 5];
    u8 xF;
    u8 pad10[4];
    ActorVector pos;
    ActorFixed fixed;
    u8 pad2C[0x44 - 0x2C];
    s16 speedX, speedY, speedZ, pad4A;
    s16 pushX, pushY, pushZ;
} Shot_8010BA40;

typedef struct {
    u8 pad00[0x56];
    s16 angle;
    u8 pad58[0x180 - 0x58];
    ActorVector joints[16];
} Thrower_8010BA40;

extern u8 Big_actor0F_side_shot_joint_tbl[];
extern s16 Big_actor0F_side_shot_spread_tbl[];
extern MuzzleOffset_8010BA40 Big_actor0F_side_shot_offset_tbl[];

/* Spawns a shot of kind 1 at the joint of the given side, moved out to that side, sent forward at
   a spread angle from the heading and downward. */
void Big_actor0F_side_shot_spawn(Thrower_8010BA40 *actor, s32 side, s32 spread) {
    s32 move[4];
    ActorVector step;
    Shot_8010BA40 *shot;

    if (side == 0) {
        Vec_offset_by_heading(move, (actor->angle - Big_actor0F_side_shot_spread_tbl[spread]) & 0xFFF, 0x400, 0, 0);
    } else {
        Vec_offset_by_heading(move, (actor->angle + Big_actor0F_side_shot_spread_tbl[spread]) & 0xFFF, 0x400, 0, 0);
    }
    Vec_fixed_to_short(move, &step);
    shot = Shot_alloc();
    if (shot != NULL) {
        shot->kind = 3;
        shot->x2 = 1;
        shot->x4 = 0;
        shot->xF = 4;
        shot->pos.x = actor->joints[Big_actor0F_side_shot_joint_tbl[side]].x;
        shot->pos.y = actor->joints[Big_actor0F_side_shot_joint_tbl[side]].y - 8;
        shot->pos.z = actor->joints[Big_actor0F_side_shot_joint_tbl[side]].z;
        shot->fixed.x = shot->pos.x << 16;
        shot->fixed.y = shot->pos.y << 16;
        shot->fixed.z = shot->pos.z << 16;
        Vec_move_by_heading(&shot->pos, &shot->fixed, actor->angle, Big_actor0F_side_shot_offset_tbl[side].side, 0,
                      Big_actor0F_side_shot_offset_tbl[side].forward);
        shot->speedX = step.x << 8;
        shot->speedY = 0x3000;
        shot->speedZ = step.z << 8;
        shot->pushX = 0;
        shot->pushY = 0;
        shot->pushZ = 0;
    }
}

void Big_actor0F_spray_shot_spawn();

/* Every third frame spawns two shots (barrels n and n + 4; only n & 3 picks the height), moves n
   on and plays sound 0x1A9. */
void Big_actor0F_spray_shot_try(u8 *actor) {
    if (*(s16 *)(actor + 0x4E4) == 0) {
        *(s16 *)(actor + 0x4E4) = 2;
        Big_actor0F_spray_shot_spawn(actor, *(s16 *)(actor + 0x4E6));
        Big_actor0F_spray_shot_spawn(actor, *(s16 *)(actor + 0x4E6) + 4);
        *(s16 *)(actor + 0x4E6) = (*(s16 *)(actor + 0x4E6) + 1) & 3;
        Sound_call(0x1A9, 0, 0);
    } else {
        *(s16 *)(actor + 0x4E4) -= 1;
    }
}

s32 Vec_offset_by_heading();
s32 Shot_alloc();

typedef struct { s16 x, y, z, pad; } Vec_8010BC84;
typedef struct { s32 x, y, z, pad; } Fixed_8010BC84;
typedef struct { s16 forward, up; } Offset_8010BC84;
typedef struct {
    u8 active, x1, kind, x3, x4;
    u8 pad5[0xF - 5];
    u8 xF;
    u8 pad10[0x14 - 0x10];
    Vec_8010BC84 pos;
    Fixed_8010BC84 fixed;
    u8 pad2C[0x44 - 0x2C];
    s16 speedX, speedY, speedZ, pad4A;
    s16 accelX, accelY, accelZ;
} Shot_8010BC84;

/* Spawns a shot of kind 1 below joint 5 at one of eight offsets, sent downward in a slightly
   random direction. */
void Big_actor0F_spray_shot_spawn(u8 *actor, s32 index) {
    extern Offset_8010BC84 Big_actor0F_spray_shot_offset_tbl[];
    extern s16 Big_actor0F_spray_shot_height_tbl[];
    extern s16 Big_actor0F_spray_shot_turn_tbl[];
    extern s16 Big_actor0F_spray_shot_fall_tbl[];
    Fixed_8010BC84 fixed;
    Vec_8010BC84 dir;
    Shot_8010BC84 *shot;

    ((void (*)(void *, s32, s32, s32, s32))Vec_offset_by_heading)(&fixed, (*(s16 *)(actor + 0x56) + Big_actor0F_spray_shot_turn_tbl[rand() & 7]) & 0xFFF, 0x400, 0, 0);
    Vec_fixed_to_short(&fixed, &dir);
    shot = ((Shot_8010BC84 *(*)(void))Shot_alloc)();
    if (shot != NULL) {
        shot->active = 3;
        shot->kind = 1;
        shot->x4 = 0;
        shot->xF = 4;
        shot->pos.x = *(u16 *)(actor + 0x1A8);
        shot->pos.y = *(u16 *)(actor + 0x1AA) - Big_actor0F_spray_shot_height_tbl[index & 3];
        shot->pos.z = *(u16 *)(actor + 0x1AC);
        shot->fixed.x = shot->pos.x << 16;
        shot->fixed.y = shot->pos.y << 16;
        shot->fixed.z = shot->pos.z << 16;
        ((void (*)(void *, void *, s32, s32, s32, s32))Vec_move_by_heading)(&shot->pos, &shot->fixed, *(s16 *)(actor + 0x56), Big_actor0F_spray_shot_offset_tbl[index].forward, 0, Big_actor0F_spray_shot_offset_tbl[index].up);
        shot->speedX = dir.x << 8;
        shot->speedY = Big_actor0F_spray_shot_fall_tbl[rand() & 7];
        shot->speedZ = dir.z << 8;
        shot->accelX = 0;
        shot->accelY = 0;
        shot->accelZ = 0;
    }
}

void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, s32 *);
extern s32 D_800B5558;

/* Spawns a shot of kind 0, variant 6, above joint 10 with a random upward aim; its target is the
   point at D_800B5558. */
void Big_actor0F_homing_shot_spawn(u8 *actor) {
    s32 scale[4];
    s16 rot[4];
    u8 *shot = Shot_alloc();

    if (shot != NULL) {
        shot[0] = 1;
        shot[3] = 6;
        shot[2] = 0;
        *(s32 **)(shot + 0xB8) = &D_800B5558;
        *(s16 *)(shot + 0x14) = *(s16 *)(actor + 0x1D0);
        *(s16 *)(shot + 0x16) = *(s16 *)(actor + 0x1D2) - 0x100;
        *(s16 *)(shot + 0x18) = *(s16 *)(actor + 0x1D4);
        *(s32 *)(shot + 0x1C) = *(s16 *)(shot + 0x14) << 16;
        *(s32 *)(shot + 0x20) = *(s16 *)(shot + 0x16) << 16;
        *(s32 *)(shot + 0x24) = *(s16 *)(shot + 0x18) << 16;
        rot[2] = 0;
        rot[0] = -(rand() & 0x3FF);
        rot[1] = rand() & 0xFFF;
        RotMatrixYXZ(rot, shot + 0x8C);
        scale[0] = scale[1] = scale[2] = 0x200;
        ScaleMatrix(shot + 0x8C, scale);
    }
}

M2C_UNK Big_actor0F_die_move();

/* Mode 2, after the death: goes on moving with blasts and animating; it is not freed here. */
void Big_actor0F_dead(void *actor) {
    Big_actor0F_die_move();
    Obj_anim_step(actor);
}

extern void (*Big_actor0F_r1_mode_tbl[])();
void Big_actor0F_r1_trail_points_set();

/* The scripted-scene form (routine 1): saves the pose, runs the mode with Scene_work, animates
   (starting at the step in byte 0xD), then copies joint points for its ribbon. */
void Big_actor0F_r1_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    Big_actor0F_r1_mode_tbl[actor->routine](actor, Scene_work, (u8 *)actor + 0x440);
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, *(s8 *)&actor->options);
    } else {
        Obj_anim_step(actor);
    }
    Big_actor0F_r1_trail_points_set(actor, (u8 *)actor + 0x440);
}

/* Mode 0: model, scale and colour, forward speed 0x300, and a ribbon object of kind 2 whose
   points follow at channels + 1. Then mode 1. */
void Big_actor0F_r1_init(u8 *actor, s32 unused, s32 *channels) {
    s32 Big_actor03_spawn();

    actor[0] |= 2;
    Obj_model_set(actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(u16 *)(actor + 0x15E) = 0x4210;
    actor[0xAD] = 0xFF;
    *(s32 *)(actor + 0x78) = 0;
    actor[0xAC] = 0;
    *(s16 *)(actor + 0x44) = 0x300;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x48) = 0;
    actor[0xC] = 0;
    actor[0xD] = 0;
    channels[0] = Big_actor03_spawn(actor, 2, channels + 1);
    actor[9] = 0;
    actor[8]++;
}

#define actor ((u8 *)arg0)
#define other ((u8 *)arg1)
/* Mode 1, driven by the scene's bytes: moves forward from time 0x3C of shot 0; the frame after time 1 of
   shot 1 it frees the ribbon; goes to mode 2 when byte 9 of the scene (the part) is 5. */
void Big_actor0F_r1_play(void *arg0, void *arg1, void *arg2) {
    M2C_UNK Big_actor_free(s32);

    switch (actor[9]) {
    case 0:
        if (other[9] == 0 && *(s32 *)(other + 0x10) >= 0x3C) {
            Obj_move_by_heading(actor, 0x100, 0, 0);
            break;
        }
        if (other[9] == 1 && *(s32 *)(other + 0x10) == 1) {
            goto next;
        }
        break;
    case 1:
        Big_actor_free(*(s32 *)arg2);
    next:
        actor[9]++;
        break;
    case 2:
        if (other[9] == 5) {
            actor[9] = 0;
            actor[8]++;
        }
        break;
    }
}
#undef actor
#undef other

#include "stage_swinger_8010c1c4.h"
/* Mode 2, leaving: flies straight on for 0x20 frames, slows to a stop while climbing faster (animation 5),
   holds still with animation 4, then climbs again once the scene's time reaches 0x97. */
void Big_actor0F_r1_leave(Swinger_8010C1C4 *actor, u8 *work) {
    switch (actor->step) {
    case 0:
        if (actor->timer < 0x20) {
            actor->timer++;
        } else {
            actor->timer = 0;
            actor->step++;
        }
        break;
    case 1:
        if (actor->timer >= 0x11) {
            actor->action = 5;
        }
        if (actor->timer < 0x40) {
            actor->pitch -= 0xC;
            actor->yaw -= 0xC;
            actor->timer++;
        } else {
            actor->step++;
        }
        break;
    case 2:
        actor->action = 4;
        actor->timer = 0;
        actor->flag = 0;
        actor->step++;
        return;
    case 3:
        if (*(s32 *)(work + 0x10) < 0x97) {
            actor->yaw = 0;
        } else {
            *(s16 *)&actor->yaw = -0x400;
        }
        break;
    default:
        return;
    }
    Obj_move_by_heading(actor, actor->pitch, actor->yaw, 0);
}

/* Copies the positions of joints 1 to 9 into the ribbon's points. */
void Big_actor0F_r1_trail_points_set(u8 *actor, u8 *points) {
    typedef struct { s16 x, y, z, pad; } SVec_8010C30C;
    typedef struct { u8 pad[0x188]; SVec_8010C30C point[9]; } From_8010C30C;
    typedef struct { u8 pad[4]; SVec_8010C30C point[9]; } To_8010C30C;
    s8 i;

    for (i = 0; i < 9; i++) {
        ((To_8010C30C *)points)->point[i] = *(SVec_8010C30C *)((i << 3) + actor + 0x188);
    }
}

RODATA_FILE(11);
/* The scene's other form (routine 2), by byte 8: set up with a ribbon of seven points, idle, rock
   from side to side, then drift down tumbling once the scene's time is 0x5A. Each frame the seven
   points are turned with the actor. */
void Big_actor0F_r2_main(UpdateActor *actor) {
    typedef struct { s16 x, y, z, pad; } Vec;
    extern u8 Scene_work[];
    extern Vec Big_actor0F_r2_trail_offset_tbl[];
    extern Vec Big_actor0F_r2_trail_points[];
    extern void ApplyMatrixSV();
    s32 Big_actor03_spawn();
    M2C_UNK Obj_anim_step_pose();
    s32 matrix[8];
    Vec offset;
    s32 i;
    u8 *scene;
    u8 *ribbon;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    scene = Scene_work;
    switch (actor->routine) {
    case 0:
        actor->flags |= 2;
        Obj_model_set(actor, 0);
        *(s32 *)((u8 *)actor + 0x158) = 0x2000200;
        *(s32 *)((u8 *)actor + 0x15C) = 0x200;
        actor->x15E = 0x4210;
        *(s32 *)((u8 *)actor + 0x78) = 0;
        actor->forward = 0;
        actor->rise = 0;
        *(s16 *)((u8 *)actor + 0x48) = 0;
        ((u8 *)actor)[0xC] = 0;
        ((u8 *)actor)[0xD] = 0;
        Obj_anim_set(actor, 9, 0);
        actor->routine++;
        ribbon = ((void *(*)(void *, s32, void *))Big_actor03_spawn)(actor, 3, Big_actor0F_r2_trail_points);
        *(void **)&scene[0xA0] = ribbon;
        ribbon[6] |= 0x20;
        break;
    case 1:
        Obj_anim_step(actor);
        break;
    case 2:
        break;
    case 3:
        actor->rot.z = 0x28;
        ((void (*)(void *))Obj_anim_step_pose)(actor);
        Obj_model_build_rot(actor);
        actor->routine++;
        break;
    case 4:
        if (*(s32 *)&scene[0x10] & 8) {
            actor->rot.z += 0xA;
        } else {
            actor->rot.z -= 0xA;
        }
        if (*(s32 *)&scene[0x10] == 0x5A) {
            actor->forward = -0x14;
            actor->rise = 0x40;
            *(s16 *)((u8 *)actor + 0x4E) = 4;
            *(s16 *)((u8 *)actor + 0x48) = -0x140;
            *(s16 *)((u8 *)actor + 0x50) = -4;
            actor->routine++;
        }
        ((void (*)(void *))Obj_anim_step_pose)(actor);
        Obj_model_build_rot(actor);
        break;
    case 5:
        *(s16 *)((u8 *)actor + 0x48) += *(s16 *)((u8 *)actor + 0x50);
        actor->rot.z += *(s16 *)((u8 *)actor + 0x48) >> 4;
        actor->pos.x += actor->forward;
        actor->rise += *(s16 *)((u8 *)actor + 0x4E);
        actor->pos.y += actor->rise >> 4;
        actor->pos.z += 0xF;
        actor->fixed.x = actor->pos.x << 16;
        actor->fixed.y = actor->pos.y << 16;
        actor->fixed.z = actor->pos.z << 16;
        ((void (*)(void *))Obj_anim_step_pose)(actor);
        Obj_model_build_rot(actor);
        break;
    }
    for (i = 0; i < 7; i++) {
        RotMatrixYXZ((u8 *)actor + 0x54, matrix);
        ((void (*)(void *, void *, void *))ApplyMatrixSV)(matrix, &Big_actor0F_r2_trail_offset_tbl[i], &offset);
        Big_actor0F_r2_trail_points[i].x = actor->pos.x + offset.x;
        Big_actor0F_r2_trail_points[i].y = actor->pos.y + offset.y;
        Big_actor0F_r2_trail_points[i].z = actor->pos.z + offset.z;
    }
}

extern s32 (*Big_actor12_variant_tbl[])();

/* Runs the routine of the variant in byte 3, with the work block at 0x3C0: variant 0 only moves into
   place, variant 1 is the one that fights. */
void Big_actor12_main(u8 *actor) {
    Big_actor12_variant_tbl[actor[3]](actor, actor + 0x3c0);
}

/* Variant 0: sets the model up once, then moves toward -z until it is at the depth given by its script
   byte 0 to 4 (0x1E00 plus 0x540 for each), and slows to a stop there. With 5 or more it stays where it
   is. */
void Big_actor12_advance_run(UpdateActor *actor) {
    s8 row;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    if (actor->routine == 0) {
        actor->flags |= 0x42;
        Obj_model_set_extra(actor, 0);
        M2C_FIELD(actor, s32 *, 0x158) = 0x0C000C00;
        M2C_FIELD(actor, s32 *, 0x15C) = 0xC00;
        actor->x15E = 0x4210;
        M2C_FIELD(actor, s32 *, 0x78) = 0;
        actor->action = 0;
        actor->prevAction = 0xFF;
        M2C_FIELD(actor, s16 *, 0x48) = 0;
        actor->step = 0;
        actor->routine++;
    }
    row = actor->padA[2];
    if (row < 5) {
        if (actor->pos.z > row * 0x540 + 0x1E00) {
            M2C_FIELD(actor, s16 *, 0x48) = -((5 - row) * 4);
        } else if (M2C_FIELD(actor, s16 *, 0x48) < 0) {
            M2C_FIELD(actor, s16 *, 0x48) += 8;
            if (M2C_FIELD(actor, s16 *, 0x48) > 0) {
                M2C_FIELD(actor, s16 *, 0x48) = 0;
            }
        }
    }
    actor->pos.z += M2C_FIELD(actor, s16 *, 0x48);
    actor->fixed.z = actor->pos.z << 16;
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
}

void Big_actor12_color_set();
extern void (*Big_actor12_mode_tbl[])();

typedef struct { s16 x, y, z, pad; } Vec16_8010C880;
typedef struct { s32 x, y, z, pad; } Vec32_8010C880;

/* Variant 1: keeps the last pose, rolls a random number into the work, puts the part colours back to
   normal, runs the mode routine (byte 8), then the animation, and counts the frame. */
void Big_actor12_fight_run(u8 *actor, u8 *work) {
    *(Vec16_8010C880 *)(actor + 0x2C) = *(Vec16_8010C880 *)(actor + 0x14);
    *(Vec32_8010C880 *)(actor + 0x34) = *(Vec32_8010C880 *)(actor + 0x1C);
    *(Vec16_8010C880 *)(actor + 0x5C) = *(Vec16_8010C880 *)(actor + 0x54);
    actor[0xAD] = actor[0xAC];
    *(s16 *)(work + 0x16) = rand();
    Big_actor12_color_set(actor, work, 0xC, 0x4210);
    Big_actor12_mode_tbl[actor[8]](actor, work);
    if (actor[0xAC] != actor[0xAD]) {
        Obj_anim_set(actor, actor[0xAC], 0);
    } else {
        Obj_anim_step((UpdateActor *)actor);
    }
    *(s16 *)(work + 0x142) += 1;
}

typedef struct {
    s16 x, y, z, pad;
} Vec_8010C994;

typedef struct {
    u8 pad00[8];
    u8 first;
    u8 pose;
    u8 kind0;
    u8 kind1;
    u8 kind2;
    u8 kind3;
} Setup_8010C994;

typedef struct {
    s32 a;
    s32 b;
} Pair_8010C994;

typedef struct {
    u8 pad00[4];
    s32 unk4;
    s32 unk8;
    void *model;
    void *effect;
    s16 unk14;
    s16 pad16;
    s16 unk18;
    s16 unk1A;
    u8 pad1C[2];
    u8 pose;
    u8 unk1F;
    Vec_8010C994 points[16];
    u16 life[12];
    u16 shown[12];
    Pair_8010C994 hits[12];
    u8 colors[12];
    u8 unk13C;
    u8 unk13D;
    u8 unk13E;
    u8 unk13F;
    u8 unk140;
    u8 unk141;
    s16 unk142;
    s32 unk144;
    u8 track[4];
} Work_8010C994;

/* Mode 0 of the fighting variant: gives the twelve parts their life from the parameter table (the total is
   parts 0, 1, 2 and 9), places sixteen points, spawns the two objects that draw streams of sparks at them,
   clears the work and turns hit handling on (flag 2). */
void Big_actor12_init(void *arg0, void *arg1) {
    extern Vec_8010C994 Big_actor12_point_tbl[];
    void Sight_probe_init();
    s32 Big_actor03_spawn();
    u8 *actor = arg0;
    Work_8010C994 *work = arg1;
    Setup_8010C994 *setup;
    s16 i;
    Vec_8010C994 *point;

    actor[0] |= 0x42;
    ((void (*)(void *, s32))Obj_model_set_extra)(actor, 0);
    *(s32 *)(actor + 0x158) = 0xC000C00;
    *(s32 *)(actor + 0x15C) = 0xC00;
    setup = ((Setup_8010C994 **)Big_actor_param_tbl)[actor[2]];
    for (i = 0; i < 12; i++) {
        switch (i) {
        case 9:
            work->life[i] = setup->first * 16;
            break;
        case 0:
        case 10:
            work->life[i] = setup->kind0 * 16;
            break;
        case 1:
        case 11:
            work->life[i] = setup->kind1 * 16;
            break;
        case 2:
            work->life[i] = setup->kind2 * 16;
            break;
        default:
            work->life[i] = setup->kind3 * 16;
            break;
        }
        work->shown[i] = work->life[i];
        work->hits[i].b = 0;
        work->hits[i].a = 0;
        work->colors[i] = 0xFF;
    }
    *(s16 *)(actor + 0x6E) = *(s16 *)(actor + 0xB2) = *(s16 *)(actor + 0xB0) =
        work->shown[9] + work->shown[0] + work->shown[1] + work->shown[2];
    ((void (*)(void *, void *, s32, s32))Big_actor12_color_set)(actor, work, 12, 0x4210);
    for (i = 0; i < 16; i++) {
        point = &work->points[i];
        point->x = Big_actor12_point_tbl[i].x + *(u16 *)(actor + 0x14);
        point->y = Big_actor12_point_tbl[i].y + *(u16 *)(actor + 0x16);
        point->z = Big_actor12_point_tbl[i].z + *(u16 *)(actor + 0x18);
    }
    work->pose = setup->pose;
    work->model = (void *)Big_actor03_spawn(actor, 0, work->points);
    work->effect = ((void *(*)(void *, s32, void *))Actor12_spawn)(actor, 1, &work->points[3]);
    work->unk14 = 2;
    work->unk18 = 0;
    work->unk1A = 0;
    work->unk4 = 0;
    work->unk8 = 0;
    work->unk1F = 0;
    work->unk13C = 0;
    work->unk13D = 0;
    work->unk13E = 0;
    work->unk13F = 0;
    work->unk141 = 0;
    work->unk140 = 0;
    work->unk142 = 0;
    work->unk144 = 0;
    Sight_probe_init(work->track, 0, 0);
    actor[0xAD] = 0xFF;
    actor[0xC] = 0;
    *(s16 *)(actor + 0x48) = 0;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x44) = 0;
    *(s16 *)(actor + 0x50) = 0;
    *(s16 *)(actor + 0x4E) = 0;
    *(s16 *)(actor + 0x4C) = 0;
    *(s32 *)(actor + 0x78) = 0;
    actor[0xAC] = 0;
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
}

#include "stage_cloud_work_8010cc54.h"

/* Mode 1 of the fighting variant: takes hits, runs the action (byte 9) and picks the next one when flag 1
   says it has ended; after action 10 goes to mode 2. Hits count while flag 2 is on, from the init routine
   onward. */
void Big_actor12_play(u8 *actor, CloudWork_8010CC54 *work) {
    extern void (*Big_actor12_act_tbl[])();
    void Big_actor12_damage_take();
    void Big_actor12_parts_update();
    void Big_actor12_hit_add();
    void Big_actor12_message_update(void *, void *);

    if (work->flags & 2) {
        Big_actor12_damage_take(actor, work);
    }
    Big_actor12_parts_update(actor, work);
    Big_actor12_act_tbl[actor[9]](actor, work);
    if (work->flags & 1) {
        switch (actor[9]) {
        case 0:
            actor[9] = 9;
            break;
        case 3:
        case 5:
            actor[9] = (work->flags & 0x40) ? 2 : 7;
            break;
        case 1:
        case 6:
            actor[9] = (work->flags & 0x40) ? 4 : 8;
            break;
        case 2:
        case 4:
            actor[9] = (work->flags & 0x40) ? 0xA : 9;
            break;
        case 7:
            if (work->flags & 0x40) {
                actor[9] = 2;
            } else if (work->flags & 0x10) {
                actor[9] = 1;
            } else if (work->flags & 0x20) {
                actor[9] = 2;
            }
            break;
        case 8:
            if (work->flags & 0x40) {
                actor[9] = 4;
            } else if (work->flags & 8) {
                actor[9] = 3;
            } else if (work->flags & 0x20) {
                actor[9] = 4;
            }
            break;
        case 9:
            if (work->flags & 0x40) {
                actor[9] = 0xA;
            } else if (work->flags & 8) {
                actor[9] = 5;
            } else if (work->flags & 0x10) {
                actor[9] = 6;
            }
            break;
        case 10:
            actor[8] = 2;
            actor[9] = 0;
            break;
        }
        actor[0xA] = 0;
        work->flags &= 0xFFC6;
    }
    if (work->flags & 2) {
        Big_actor12_hit_add(actor, work);
    }
    Big_actor12_message_update(actor, work);
    work->phase = (work->phase + 2) & 0x1F;
}

typedef struct {
    u8 pad0[9];
    u8 step;
    u8 padA[0xC - 0xA];
    u8 started;
    u8 padD[0x14 - 0xD];
    s16 x, y, z, pad1A;
    s32 fixedX, fixedY, fixedZ;
    u8 pad28[0x44 - 0x28];
    s16 speedX, speedY, speedZ, pad4A;
    s16 accelX, accelY, accelZ;
} Flyer_8010CE88;
typedef struct {
    u8 pad0[0x14];
    u16 flags;
    s16 pad16;
    s16 timer;
} Work_8010CE88;

/* Mode 2, entered when the last action ends: flies away along timed accelerations, at the end faster and
   faster toward -z, and drifts on after them. Adds no hit spheres and never frees the actor. Byte 0xC
   becomes 1 at frame 0x10. */
void Big_actor12_leave(Flyer_8010CE88 *actor, Work_8010CE88 *work) {
    switch (actor->step) {
    case 0:
        work->timer = 0;
        actor->accelX = 0;
        actor->accelY = 0;
        actor->accelZ = 0;
        actor->step++;
    case 1:
        if (work->timer < 0x1FC) {
            switch (work->timer) {
            case 0:
                actor->accelX = -1;
                actor->accelY = -1;
                break;
            case 0x10:
                actor->accelX = 0;
                actor->accelY = 0;
                actor->started = 1;
                break;
            case 0x30:
                actor->accelY = 1;
                break;
            case 0x40:
                actor->accelY = 0;
                break;
            case 0x88:
                actor->accelZ = -1;
                break;
            }
            work->timer++;
        } else {
            work->timer = 0;
            actor->accelX = 0;
            actor->accelY = 0;
            actor->accelZ = 0;
            actor->step++;
        }
        break;
    }
    actor->speedX += actor->accelX;
    actor->speedY += actor->accelY;
    actor->speedZ += actor->accelZ;
    actor->x += actor->speedX;
    actor->y += actor->speedY;
    actor->z += actor->speedZ;
    if (work->flags & 4) {
        actor->x = -0x1000;
        actor->y = -0x400;
        actor->z = 0x400;
        work->flags &= 0xFFFB;
    }
    actor->fixedX = actor->x << 16;
    actor->fixedY = actor->y << 16;
    actor->fixedZ = actor->z << 16;
}

typedef struct {
    u8 pad0[0xA];
    u8 phase;
    u8 padB[0x14 - 0xB];
    s16 x, y, z, pad1A;
    s32 fixedX, fixedY, fixedZ;
    u8 pad28[0x44 - 0x28];
    s16 speedX, speedY, speedZ, pad4A;
    s16 accelX, accelY, accelZ;
} Flyer_8010D04C;
typedef struct {
    u8 pad0[0x14];
    u16 flags;
    u8 pad16[2];
    s16 timer;
    u8 pad1A[0x140 - 0x1A];
    u8 done;
} FlightWork_8010D04C;

/* Action 0, the first flight: passes along z, jumps to a second start point, flies a second pass and
   ends at the middle station, asking for the first message. */
void Big_actor12_act_enter(Flyer_8010D04C *actor, FlightWork_8010D04C *work) {
    switch (actor->phase) {
    case 0:
        work->timer = 0;
        actor->accelX = 0;
        actor->accelY = 0;
        actor->accelZ = 0;
        actor->phase++;
        break;
    case 1:
        if (work->timer < 0xD0) {
            switch (work->timer) {
            case 0:
                actor->accelZ = -1;
                break;
            case 0x10:
                actor->accelZ = 0;
                break;
            case 0xC0:
                actor->accelZ = 1;
                break;
            }
            work->timer++;
        } else {
            work->timer = 0;
            work->flags |= 4;
            actor->accelX = 0;
            actor->accelY = 0;
            actor->accelZ = 0;
        }
        break;
    case 2:
        if (work->timer < 0x1F0) {
            switch (work->timer) {
            case 0:
                actor->accelZ = 1;
                break;
            case 0x10:
                actor->accelZ = 0;
                break;
            case 0x100:
                actor->accelY = 1;
                break;
            case 0x110:
                actor->accelY = 0;
                break;
            case 0x1E0:
                actor->accelY = -1;
                actor->accelZ = -1;
                break;
            }
            work->timer++;
        } else {
            work->timer = 0;
            work->flags |= 5;
            actor->accelX = 0;
            actor->accelY = 0;
            actor->accelZ = 0;
            work->done |= 1;
        }
        break;
    }
    actor->speedX += actor->accelX;
    actor->speedY += actor->accelY;
    actor->speedZ += actor->accelZ;
    actor->x += actor->speedX;
    actor->y += actor->speedY;
    actor->z += actor->speedZ;
    if (work->flags & 4) {
        if (actor->phase == 1) {
            actor->x = 0;
            actor->y = -0x1A00;
            actor->z = -0x600;
            actor->phase++;
        } else {
            actor->x = 0;
            actor->y = -0xC00;
            actor->z = 0x1800;
        }
        work->flags &= 0xFFFB;
    }
    actor->fixedX = actor->x << 16;
    actor->fixedY = actor->y << 16;
    actor->fixedZ = actor->z << 16;
}

typedef struct {
    /* 0x00 */ u8 pad00[9];
    /* 0x09 */ u8 side;
    /* 0x0A */ u8 stage;
    /* 0x0B */ u8 pad0B[9];
    /* 0x14 */ s16 x;
    /* 0x16 */ s16 y;
    /* 0x18 */ s16 z;
    /* 0x1A */ u8 pad1A[2];
    /* 0x1C */ s32 fixedX;
    /* 0x20 */ s32 fixedY;
    /* 0x24 */ s32 fixedZ;
    /* 0x28 */ u8 pad28[0x1C];
    /* 0x44 */ s16 speedX;
    /* 0x46 */ s16 speedY;
    /* 0x48 */ s16 speedZ;
    /* 0x4A */ u8 pad4A[2];
    /* 0x4C */ s16 pushX;
    /* 0x4E */ s16 pushY;
    /* 0x50 */ s16 pushZ;
} Actor_8010D2CC;

typedef struct {
    /* 0x00 */ u8 pad00[0x14];
    /* 0x14 */ u16 flags;
    /* 0x16 */ u8 pad16[2];
    /* 0x18 */ s16 frame;
} Work_8010D2CC;

/* Actions 1 and 3: climbs away from one side station, jumps to a point above and comes down at the
   other one. Action 1 ends at +x and action 3, its mirror, at -x. */
void Big_actor12_act_cross(Actor_8010D2CC *actor, Work_8010D2CC *work) {
    if (actor->stage == 0) {
        work->frame = 0;
        actor->pushX = 0;
        actor->pushY = 0;
        actor->pushZ = 0;
        actor->stage++;
    }
    if (work->frame < 0x2F8) {
        switch (work->frame) {
        case 0:
            actor->pushX = 0;
            actor->pushY = -1;
            break;
        case 0x74:
            actor->pushX = actor->side == 1 ? 1 : -1;
            break;
        case 0x16C:
            actor->pushY = 1;
            break;
        case 0x17C:
            work->flags |= 4;
            break;
        case 0x10:
        case 0x18C:
            actor->pushY = 0;
            break;
        case 0x274:
            actor->pushX = actor->side == 1 ? -1 : 1;
            break;
        case 0x84:
        case 0x284:
            actor->pushX = 0;
            break;
        case 0x2E8:
            actor->pushY = -1;
            break;
        }
        work->frame++;
    } else {
        work->frame = 0;
        work->flags |= 5;
        actor->pushX = 0;
        actor->pushY = 0;
    }
    actor->speedX += actor->pushX;
    actor->speedY += actor->pushY;
    actor->speedZ += actor->pushZ;
    actor->x += actor->speedX;
    actor->y += actor->speedY;
    actor->z += actor->speedZ;
    if (work->flags & 4) {
        if (actor->stage == 1) {
            actor->x = 0;
            actor->y = -0x1A00;
            actor->stage++;
        } else {
            actor->x = actor->side == 1 ? 0x1000 : -0x1000;
            actor->y = -0x340;
        }
        work->flags &= 0xFFFB;
    }
    actor->fixedX = actor->x << 16;
    actor->fixedY = actor->y << 16;
    actor->fixedZ = actor->z << 16;
}

void Big_actor12_to_middle_accel_set(void *arg0, void *arg1);

typedef struct {
    u8 pad0[9];
    u8 routine, step;
    u8 padB[0x14 - 0xB];
    s16 x, y, z, pad1A;
    s32 fixedX, fixedY, fixedZ, pad28;
    u8 pad2C[0x44 - 0x2C];
    s16 speedX, speedY, speedZ, pad4A;
    s16 accelX, accelY, accelZ;
} Flyer_8010D534;

typedef struct {
    u8 pad0[0x14];
    u16 flags;
    u8 pad16[2];
    s16 timer;
} FlyerWork_8010D534;

/* Actions 2 and 4 (side station to the middle) and 5 and 6 (middle to a side): moves by speed and
   acceleration, and at the end of the path puts the actor exactly on its station. */
void Big_actor12_act_shift(Flyer_8010D534 *actor, FlyerWork_8010D534 *work) {
    if (actor->step == 0) {
        work->timer = 0;
        actor->accelX = 0;
        actor->accelY = 0;
        actor->accelZ = 0;
        actor->step++;
    }
    if (actor->routine == 2 || actor->routine == 4) {
        Big_actor12_to_middle_accel_set(actor, work);
    } else {
        Big_actor12_to_side_accel_set(actor, work);
    }
    actor->speedX += actor->accelX;
    actor->speedY += actor->accelY;
    actor->speedZ += actor->accelZ;
    actor->x += actor->speedX;
    actor->y += actor->speedY;
    actor->z += actor->speedZ;
    if (work->flags & 4) {
        switch (actor->routine) {
        case 5:
            actor->x = -0x1000;
            actor->y = -0x340;
            actor->z = 0x600;
            break;
        case 6:
            actor->x = 0x1000;
            actor->y = -0x340;
            actor->z = 0x600;
            break;
        case 2:
        case 4:
            actor->x = 0;
            actor->y = -0xC00;
            actor->z = 0x1800;
            break;
        }
        work->flags &= ~4;
    }
    actor->fixedX = actor->x << 16;
    actor->fixedY = actor->y << 16;
    actor->fixedZ = actor->z << 16;
}

typedef struct {
    u8 pad0[0x14];
    u16 flags;
    u8 pad16[2];
    s16 timer;
    u8 pad1A[2];
    s16 baseY;
    u8 pad1E[0x11E];
    u8 countA;
    u8 countB;
    u8 pad13E[2];
    u8 state;
    u8 pad141[3];
    s32 hits;
} Work_8010D6EC;
void Big_actor12_attack_pick();
void Big_actor12_side_shot_spawn();

/* Actions 7 and 8, at a side station: bobs and, at fixed frames, fires from three parts in turn, twice
   round; a broken part does not fire. Asks for a message when any shot was fired. Ends after 0xC0 frames,
   or sooner once flag 0x40 is set. */
void Big_actor12_act_side_attack(u8 *actor, Work_8010D6EC *work) {
    extern s16 Sin64_tbl[];
    s32 muzzle = -1;

    if (actor[0xA] == 0) {
        work->hits = 0;
        if (actor[9] == 7) {
            work->countA++;
        } else {
            work->countB++;
        }
        work->baseY = *(s16 *)(actor + 0x16);
        work->timer = 0;
        if (work->flags & 0x40) {
            work->flags |= 1;
            return;
        }
        actor[0xA]++;
    }
    if (work->timer < 0xC0) {
        switch (work->timer) {
        case 0x14:
        case 0x74:
            muzzle = 0;
            break;
        case 0x28:
        case 0x88:
            muzzle = 1;
            break;
        case 0x3C:
        case 0x9C:
            muzzle = 2;
            break;
        }
        work->timer++;
    } else {
        work->timer = 0;
        Big_actor12_attack_pick(actor, work);
    }
    if (muzzle != -1) {
        Big_actor12_side_shot_spawn(actor, work, muzzle);
    }
    if (work->timer == 0xC0 && !(work->state & 4) && work->hits != 0) {
        work->state |= 4;
    }
    if ((work->flags & 0x40) && !(work->timer & 0x3F)) {
        work->timer = 0;
        work->flags |= 1;
    }
    *(s16 *)(actor + 0x16) = work->baseY + ((Sin64_tbl[work->timer & 0x3F] * 0x40) >> 12);
    *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
}

void Big_actor12_middle_shot_spawn();

typedef struct {
    u8 pad0[0x14];
    u16 flags;
    u8 pad16[2];
    s16 timer;
    u8 pad1A[2];
    s16 homeY;
    u8 pad1E[0x13E - 0x1E];
    u8 rounds;
} HoverWork_8010D908;

/* Action 9, at the middle station: bobs and fires eight shots, one every 24 frames, then picks the
   next action; ends sooner once flag 0x40 is set. */
void Big_actor12_act_middle_attack(UpdateActor *actor, HoverWork_8010D908 *work) {
    s32 shot = -1;

    if (actor->padA[0] == 0) {
        work->homeY = actor->pos.y;
        work->timer = 0;
        work->rounds++;
        if (work->flags & 0x40) {
            work->flags |= 1;
            return;
        }
        actor->padA[0]++;
    }
    if (work->timer < 0x100) {
        if (work->timer < 0xC0 && work->timer % 24 == 0) {
            shot = (s16)(work->timer / 24);
        }
        work->timer++;
    } else {
        work->timer = 0;
        Big_actor12_attack_pick(actor, work);
    }
    if (shot != -1) {
        Big_actor12_middle_shot_spawn(actor, work, shot);
    }
    if ((work->flags & 0x40) && !(work->timer & 0x3F)) {
        work->timer = 0;
        work->flags |= 1;
    }
    actor->pos.y = work->homeY + ((Sin64_tbl[work->timer & 0x3F] * 0x40) >> 12);
    actor->fixed.y = actor->pos.y << 16;
}

typedef struct {
    u8 pad00[0xA];
    u8 step;
    u8 pad0B;
    s8 flags;
    u8 pad0D[9];
    s16 y;
    u8 pad18[8];
    s32 fixedY;
    u8 pad24[0x2A];
    s16 swayX;
    s16 swayY;
} Actor_8010DA94;

typedef struct {
    u8 pad00[4];
    Actor_8010DA94 *left;
    Actor_8010DA94 *right;
    u8 pad0C[8];
    u16 flags;
    u8 pad16[2];
    s16 timer;
    u16 bob;
    u16 height;
    u8 pad1E[0x122];
    u8 options;
} Work_8010DA94;

/* Action 10, the last: moves to its place, then bobs, spawning a shot at each side, releasing the
   pair when one is ready and spawning again 0x5A frames later, until flag 0x100 ends it. */
void Big_actor12_act_final(void *arg0, void *arg1) {
    extern s16 Sin64_tbl[];
    extern u16 Big_actor12_final_shot_offset_y;
    void Shot_free(void *);
    void Big_actor12_act_final_enter(u8 *, u8 *);
    void Big_actor12_final_shot_spawn();
    Actor_8010DA94 *actor = arg0;
    Work_8010DA94 *work = arg1;

    switch (actor->step) {
    case 0:
        work->timer = 0;
        work->bob = 0;
        actor->swayX = 0;
        actor->swayY = 0;
        actor->step++;
    case 1:
        Big_actor12_act_final_enter((u8 *)actor, (u8 *)work);
        break;
    case 2:
        work->options |= 0x40;
        ((void (*)(void *, void *))Big_actor12_final_shot_spawn)(actor, work);
        actor->step++;
        break;
    case 3:
        if ((work->left != NULL && work->left->flags) || (work->right != NULL && work->right->flags)) {
            work->timer = 0;
            actor->step++;
        }
        break;
    case 4:
        if (work->timer < 0x5A) {
            if (work->timer == 0) {
                if (work->left != NULL) {
                    *(u8 *)&work->left->flags |= 0x80;
                    work->left = NULL;
                }
                if (work->right != NULL) {
                    *(u8 *)&work->right->flags |= 0x80;
                    work->right = NULL;
                }
            }
            work->timer++;
        } else {
            actor->step = 2;
        }
        break;
    }
    if (actor->step >= 2) {
        actor->y = work->height + ((Sin64_tbl[work->bob & 0x3F] * 0x40) >> 12);
        actor->fixedY = actor->y << 16;
        if (work->left != NULL) {
            work->left->y = actor->y + Big_actor12_final_shot_offset_y;
        }
        if (work->right != NULL) {
            work->right->y = actor->y + Big_actor12_final_shot_offset_y;
        }
        work->bob++;
        if ((work->flags & 0x100) && !(work->bob & 0x3F)) {
            if (work->left != NULL) {
                Shot_free(work->left);
            }
            if (work->right != NULL) {
                Shot_free(work->right);
            }
            work->flags |= 1;
        }
    }
}

typedef struct {
    s16 x, y, z, pad;
} Pos_8010DD10;

typedef struct {
    u32 power;
    u32 from;
} Hit_8010DD10;

typedef struct {
    u8 pad0[0xC];
    u8 brokenC, brokenD;
} Gear_8010DD10;

typedef struct {
    u8 pad0[0x6E];
    s16 life;
    u8 pad70[0xB2 - 0x70];
    s16 oldLife;
} Boss_8010DD10;

typedef struct {
    u8 pad0[0xC];
    Gear_8010DD10 *left;
    Gear_8010DD10 *right;
    u16 flags;
    u8 pad16[0x20 - 0x16];
    Pos_8010DD10 pos[16];
    s16 armor[24];
    Hit_8010DD10 hits[12];
    u8 whole[16];
    u8 x140, x141;
} Work_8010DD10;

/* Applies this frame's hits to the twelve parts and adds up the life again. Parts 0 and 10 share one life,
   1 and 11 another. Part 9 can be hurt only while flag 0x80 is set, and its loss sets flag 0x100. Sets
   flag 0x40 when parts 0, 1 and 2 are all broken. */
void Big_actor12_damage_take(Boss_8010DD10 *actor, Work_8010DD10 *work) {
    M2C_UNK Sound_call2(M2C_UNK, void *);
    Pos_8010DD10 *pos = work->pos;
    s16 i = 0;
    s32 coreHit = 0;
    s32 leftHit = 0;
    s32 rightHit = 0;
    s32 damage;

    do {
        damage = work->hits[i].power & 0xFFFFFF;
        if (damage != 0) {
            pos = &work->pos[i];
            if (work->whole[i] == 0xFF) {
                if (work->hits[i].power & 0x18000000) {
                    switch (i) {
                    case 9:
                        coreHit = damage;
                        break;
                    case 0:
                    case 10:
                        leftHit = damage;
                        break;
                    case 1:
                    case 11:
                        rightHit = damage;
                        break;
                    default:
                        work->armor[i] -= damage;
                        if (work->armor[i] <= 0) {
                            work->armor[i] = 0;
                            work->whole[i] = 0;
                            switch (i) {
                            case 2:
                                work->left->brokenC |= 1;
                                break;
                            case 3:
                                work->right->brokenC |= 1;
                                break;
                            case 4:
                                work->right->brokenC |= 2;
                                break;
                            case 5:
                                work->right->brokenC |= 4;
                                break;
                            case 6:
                                work->right->brokenD |= 1;
                                break;
                            case 7:
                                work->right->brokenD |= 2;
                                break;
                            case 8:
                                work->right->brokenD |= 4;
                                break;
                            }
                        }
                        Sound_call2(0xA0, pos);
                        Big_actor12_color_set(actor, work, i, 0x7FFF);
                        break;
                    }
                } else {
                    Sound_call2(0x9B, pos);
                }
            } else {
                Sound_call2(0x9B, pos);
            }
        }
        i++;
    } while (i < 12);
    if (leftHit != 0) {
        work->armor[0] -= leftHit;
        if (work->armor[0] <= 0) {
            work->armor[0] = 0;
            work->whole[10] = 0;
            work->whole[0] = 0;
            work->left->brokenC |= 2;
        }
        work->armor[10] = work->armor[0];
        Sound_call2(0xA0, &work->pos[10]);
        Big_actor12_color_set(actor, work, 0, 0x7FFF);
    }
    if (rightHit != 0) {
        work->armor[1] -= rightHit;
        if (work->armor[1] <= 0) {
            work->armor[1] = 0;
            work->whole[11] = 0;
            work->whole[1] = 0;
            work->left->brokenC |= 4;
        }
        work->armor[11] = work->armor[1];
        Sound_call2(0xA0, &work->pos[11]);
        Big_actor12_color_set(actor, work, 1, 0x7FFF);
    }
    if (coreHit != 0) {
        if (work->flags & 0x80) {
            work->armor[9] -= coreHit;
            if (work->armor[9] <= 0) {
                work->armor[9] = 0;
                work->whole[9] = 0;
                work->x141 |= 0x70;
                work->flags |= 0x100;
            }
            Big_actor12_color_set(actor, work, 9, 0x7FFF);
            Sound_call2(0xA0, &work->pos[9]);
        } else {
            Sound_call2(0x9B, pos);
        }
    }
    actor->oldLife = actor->life;
    actor->life = work->armor[9] + work->armor[0] + work->armor[1] + work->armor[2];
    if ((work->x141 & 1) && !(work->x141 & 2) && actor->oldLife != actor->life) {
        work->x140 |= 2;
        work->x141 |= 4;
    }
    if (!(work->flags & 0x40) && work->whole[0] == 1 && work->whole[1] == 1 && work->whole[2] == 1) {
        work->x141 |= 0xF;
        work->flags |= 0x40;
    }
}

typedef struct {
    s16 x, y, z, pad;
} Vec_8010E164;

typedef struct {
    u8 pad0[0xC];
    s8 leftParts, rightParts;
} Mask_8010E164;

typedef struct {
    u8 pad0[0x10];
    Mask_8010E164 *mask;
    u8 pad14[0x20 - 0x14];
    Vec_8010E164 points[10];
    u8 pad70[0xA0 - 0x70];
    u16 shown[12];
    u16 saved[12];
    u8 padD0[0x130 - 0xD0];
    u8 state[16];
    u8 flags, done;
    u16 mode;
} Work_8010E164;

typedef struct {
    u8 pad0[3];
    s8 hidden;
} Part_8010E164;

typedef struct {
    u8 pad0[0xF8];
    Part_8010E164 parts[11];
} Actor_8010E164;

typedef struct {
    u8 type, x1, kind, step;
    u8 x4;
    u8 pad5[0xD - 5];
    u8 xD, xE;
    u8 padF[0x38 - 0xF];
    Vec_8010E164 pos;
    u8 pad40[0x44 - 0x40];
    Vec_8010E164 *follow;
} Effect_8010E164;

/* For parts 0 to 9 newly broken: parts 0, 1, 2 and 9 get an effect that keeps blasting at their point, the
   others one blast and are hidden. Asks for a message when one, and when all, of parts 0 to 2 are broken.
   Parts 3 to 8 come back with full life after 254 counts of every other frame. */
void Big_actor12_parts_update(void *arg, void *data) {
    M2C_UNK Sound_call2();
    Actor_8010E164 *actor = arg;
    Work_8010E164 *work = data;
    Effect_8010E164 *effect;
    s16 broken = 0;
    s16 i;

    for (i = 0; i < 10; i++) {
        if (work->state[i] == 0) {
            effect = (Effect_8010E164 *)Effect_alloc();
            if (effect != 0) {
                effect->type = 1;
                effect->x4 = 0;
                switch (i) {
                case 2:
                    effect->kind = 0x14;
                    effect->step = 1;
                    effect->xE = 0;
                    effect->follow = &work->points[2];
                    break;
                case 0:
                    effect->kind = 0x14;
                    effect->step = 2;
                    effect->xE = 0;
                    effect->follow = &work->points[0];
                    break;
                case 1:
                    effect->kind = 0x14;
                    effect->step = 3;
                    effect->xE = 0;
                    effect->follow = &work->points[1];
                    break;
                case 9:
                    effect->kind = 0x14;
                    effect->step = 4;
                    effect->xE = 0;
                    effect->follow = &work->points[9];
                    break;
                default:
                    effect->type = 5;
                    effect->kind = 0x80;
                    effect->step = 0x41;
                    effect->pos = work->points[i];
                    effect->xD = 1;
                    actor->parts[i + 1].hidden = -1;
                    Sound_call2(0xA1, &work->points[i]);
                    break;
                }
            }
            work->state[i] = 1;
        } else if (work->state[i] == 1) {
            if (i == 2 || i == 0 || i == 1) {
                broken++;
            }
        }
    }
    if (broken == 3 && !(work->done & 0x10)) {
        work->flags |= 0x10;
    } else if (broken == 1 && !(work->done & 8)) {
        work->flags |= 8;
    }
    if (work->mode & 1) {
        i = 3;
        do {
            if (work->state[i] != 0xFF) {
                work->state[i]++;
                if (work->state[i] == 0xFF) {
                    actor->parts[i + 1].hidden = 0;
                    work->shown[i] = work->saved[i];
                    switch (i) {
                    case 3:
                        work->mask->leftParts &= ~1;
                        break;
                    case 4:
                        work->mask->leftParts &= ~2;
                        break;
                    case 5:
                        work->mask->leftParts &= ~4;
                        break;
                    case 6:
                        work->mask->rightParts &= ~1;
                        break;
                    case 7:
                        work->mask->rightParts &= ~2;
                        break;
                    case 8:
                        work->mask->rightParts &= ~4;
                        break;
                    }
                }
            }
            i++;
        } while (i < 9);
    }
}

#include "stage_cloud_8010e514.h"
/* Places the sixteen points around the actor, adds a hit sphere for each of the first twelve parts
   (the word each one receives is what the hit routine reads) and queues the actor for the solid test. */
void Big_actor12_hit_add(u8 *actor, Cloud_8010E514 *cloud) {
    extern Offset_8010E514 Big_actor12_point_tbl[];
    s16 i;

    for (i = 0; i < 16; i++) {
        Point_8010E514 *point = &cloud->points[i];

        point->x = Big_actor12_point_tbl[i].x + *(u16 *)(actor + 0x14);
        point->y = Big_actor12_point_tbl[i].y + *(u16 *)(actor + 0x16);
        point->z = Big_actor12_point_tbl[i].z + *(u16 *)(actor + 0x18);
        if (i < 12) {
            cloud->trails[i].value = 0;
        }
    }
    for (i = 0; i < 12; i++) {
        Hit_sphere_add(&cloud->points[i], Big_actor12_point_tbl[i].size, 0, 0x8000, actor[1],
                      (s32 *)&cloud->trails[i], 0x04880000, 0, 0x80);
    }
    Obj_solid_add((UpdateActor *)actor, 1, -1, 0);
}

#define actor ((u8 *)arg0)
#define talk ((u8 *)arg1)
/* Shows the lowest requested message that has not been shown, one at a time, out of seven. A line
   marked as shown while it still waits for the message window stops the message there. */
void Big_actor12_message_update(void *arg0, void *arg1) {
    M2C_UNK MojiTaskExec2(M2C_UNK, M2C_UNK);
    extern s32 Moji_flag;
    M2C_UNK Cd_xa_control(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK Moji_task_kill(M2C_UNK);
    extern s8 Big_actor12_message_tbl[];

    switch (actor[0xB]) {
    case 0:
        if (talk[0x141] == 0x7F) {
            actor[0xB] = 3;
        } else {
            s32 wanted = talk[0x140];

            for (talk[0x13F] = 0; talk[0x13F] < 7; talk[0x13F]++) {
                if (((wanted >> talk[0x13F]) & 1) && !((talk[0x141] >> talk[0x13F]) & 1)) {
                    actor[0xB] = 1;
                    break;
                }
            }
        }
        break;
    case 1:
        if (!(Moji_flag & 0x800000)) {
            MojiTaskExec2(4, Big_actor12_message_tbl[talk[0x13F]]);
            talk[0x141] |= 1 << talk[0x13F];
            actor[0xB] = 2;
        } else if ((talk[0x141] >> talk[0x13F]) & 1) {
            Moji_task_kill(4);
            Cd_xa_control(0, 1, 0);
            actor[0xB] = 0;
        }
        break;
    case 2:
        if (!(Moji_flag & 0x800000)) {
            actor[0xB] = 0;
        }
        break;
    }
}
#undef actor
#undef talk

/* The accelerations of actions 2 and 4 by frame, from a side station to the middle (action 2 is the
   mirror); after 0x1BC frames sets flags 1 and 4. */
void Big_actor12_to_middle_accel_set(void *actor, void *work) {
    s16 time;
    s16 push;
    s16 push_back;

    time = M2C_FIELD(work, s16 *, 0x18);
    if (time < 0x1BC) {
        switch (time) {                          /* irregular */
        case 0x0:
            M2C_FIELD(actor, s16 *, 0x50) = 1;
            break;
        case 0xAC:
            push = -1;
            if (M2C_FIELD(actor, u8 *, 9) == 2) {
                push = 1;
            }
            M2C_FIELD(actor, s16 *, 0x4C) = push;
            break;
        case 0xBC:
            M2C_FIELD(actor, s16 *, 0x4C) = 0;
            break;
        case 0x120:
            M2C_FIELD(actor, s16 *, 0x4E) = -1;
            M2C_FIELD(actor, s16 *, 0x50) = -1;
            break;
        case 0x130:
            M2C_FIELD(actor, s16 *, 0x4E) = 0;
            /* fallthrough */
        case 0x10:
            M2C_FIELD(actor, s16 *, 0x50) = 0;
            break;
        case 0x1AC:
            push_back = 1;
            if (M2C_FIELD(actor, u8 *, 9) == 2) {
                push_back = -1;
            }
            M2C_FIELD(actor, s16 *, 0x4C) = push_back;
            M2C_FIELD(actor, s16 *, 0x4E) = 1;
            break;
        }
        M2C_FIELD(work, s16 *, 0x18) = (s16) ((u16) M2C_FIELD(work, s16 *, 0x18) + 1);
        return;
    }
    M2C_FIELD(work, s16 *, 0x18) = 0;
    M2C_FIELD(work, u16 *, 0x14) = (u16) (M2C_FIELD(work, u16 *, 0x14) | 5);
    M2C_FIELD(actor, s16 *, 0x4C) = 0;
    M2C_FIELD(actor, s16 *, 0x4E) = 0;
    M2C_FIELD(actor, s16 *, 0x50) = 0;
}

/* The accelerations of actions 5 and 6 by frame, from the middle to a side station (action 6 is the
   mirror); after 0x1BC frames sets flags 1 and 4. */
void Big_actor12_to_side_accel_set(u8 *actor, u8 *work) {
    s16 push;

    if (*(s16 *)(work + 0x18) < 0x1BC) {
        switch (*(s16 *)(work + 0x18)) {
        case 0:
            push = -1;
            if (actor[9] == 6) {
                push = 1;
            }
            *(s16 *)(actor + 0x4C) = push;
            *(s16 *)(actor + 0x4E) = 1;
            break;
        case 0x10:
            *(s16 *)(actor + 0x4C) = 0;
            *(s16 *)(actor + 0x4E) = 0;
            break;
        case 0x8C:
            *(s16 *)(actor + 0x4E) = -1;
            *(s16 *)(actor + 0x50) = -1;
            break;
        case 0x9C:
            *(s16 *)(actor + 0x4E) = 0;
            *(s16 *)(actor + 0x50) = 0;
            break;
        case 0x100:
            push = 1;
            if (actor[9] == 6) {
                push = -1;
            }
            *(s16 *)(actor + 0x4C) = push;
            break;
        case 0x110:
            *(s16 *)(actor + 0x4C) = 0;
            break;
        case 0x1AC:
            *(s16 *)(actor + 0x50) = 1;
            break;
        }
        (*(u16 *)(work + 0x18))++;
    } else {
        *(u16 *)(work + 0x18) = 0;
        *(u16 *)(work + 0x14) |= 5;
        *(s16 *)(actor + 0x4C) = 0;
        *(s16 *)(actor + 0x4E) = 0;
        *(s16 *)(actor + 0x50) = 0;
    }
}

/* First step of action 10: asks for a message, moves by timed accelerations in y and z, then puts the
   actor at its place, opens part 9 to hits (flag 0x80) and goes to the next step. */
void Big_actor12_act_final_enter(u8 *actor, u8 *work) {
    if (*(s16 *)(work + 0x18) < 0xB0) {
        switch (*(s16 *)(work + 0x18)) {
        case 0:
            work[0x140] |= 0x20;
            *(s16 *)(actor + 0x4E) = 1;
            *(s16 *)(actor + 0x50) = 1;
            break;
        case 0x10:
            *(s16 *)(actor + 0x4E) = 0;
        case 0x30:
            *(s16 *)(actor + 0x50) = 0;
            break;
        case 0x20:
            *(s16 *)(actor + 0x50) = -1;
            break;
        case 0xA0:
            *(s16 *)(actor + 0x4E) = -1;
            break;
        }
        (*(u16 *)(work + 0x18))++;
    } else {
        *(u16 *)(work + 0x18) = 0;
        *(u16 *)(work + 0x14) |= 0x84;
        *(s16 *)(actor + 0x4E) = 0;
        *(s16 *)(actor + 0x50) = 0;
        actor[0xA]++;
    }
    *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
    *(u16 *)(actor + 0x48) += *(u16 *)(actor + 0x50);
    *(u16 *)(actor + 0x16) += *(u16 *)(actor + 0x46);
    *(u16 *)(actor + 0x18) += *(u16 *)(actor + 0x48);
    if (*(u16 *)(work + 0x14) & 4) {
        *(s16 *)(actor + 0x14) = 0;
        *(s16 *)(actor + 0x16) = *(s16 *)(work + 0x1C) = -0x200;
        *(s16 *)(actor + 0x18) = 0x1A00;
        *(u16 *)(work + 0x14) &= 0xFFFB;
    }
    *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
    *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
}

typedef struct {
    s16 x0, x2, x4, color;
} Part_8010EBC0;

typedef struct {
    u8 pad00[0x6E];
    s16 life;
    u8 pad70[0x180 - 0x70];
    Part_8010EBC0 parts[12];
} Boss_8010EBC0;

typedef struct {
    u8 pad00[0x1F];
    u8 glow;
    u8 pad20[0x9E - 0x20];
    struct { s16 life; } armor[4];
} BossWork_8010EBC0;

/* Sets the colour of one part, of all twelve (12), or of all when the part is 9. Setting all while
   alive, broken parts 0, 1 and 2 pulse instead of taking the colour. */
void Big_actor12_color_set(actor, work, part, color)
    Boss_8010EBC0 *actor;
    BossWork_8010EBC0 *work;
    s16 part;
    s16 color;
{
    s16 i;

    if (part == 12) {
        for (i = 0; i < 12; i++) {
            if (actor->life > 0) {
                switch (i) {
                case 1:
                case 2:
                case 3:
                    if (work->armor[i].life <= 0) {
                        if (work->glow < 0x10) {
                            actor->parts[i].color = work->glow + 0x4210;
                        } else {
                            actor->parts[i].color = 0x422F - work->glow;
                        }
                    } else {
                        actor->parts[i].color = color;
                    }
                    break;
                default:
                    actor->parts[i].color = color;
                    break;
                }
            } else {
                actor->parts[i].color = color;
            }
        }
    } else if (part == 9) {
        for (i = 0; i < 12; i++) {
            actor->parts[i].color = color;
        }
    } else {
        actor->parts[part + 1].color = color;
    }
}

/* Ends a firing action and picks which comes next, of the other two: in one of eight random values
   the one that has run more often, otherwise the one that has run less. */
void Big_actor12_attack_pick(u8 *actor, u8 *work) {
    s32 step = (*(u16 *)(work + 0x16) >> 5) & 7;

    switch (actor[9]) {
    case 7:
        if (work[0x13D] <= work[0x13E]) {
            if (step == 0) {
                *(u16 *)(work + 0x14) |= 0x21;
            } else {
                *(u16 *)(work + 0x14) |= 0x11;
            }
        } else {
            if (step != 0) {
                *(u16 *)(work + 0x14) |= 0x21;
            } else {
                *(u16 *)(work + 0x14) |= 0x11;
            }
        }
        break;
    case 8:
        if (work[0x13C] <= work[0x13E]) {
            if (step == 0) {
                *(u16 *)(work + 0x14) |= 0x21;
            } else {
                *(u16 *)(work + 0x14) |= 9;
            }
        } else {
            if (step == 0) {
                *(u16 *)(work + 0x14) |= 9;
            } else {
                *(u16 *)(work + 0x14) |= 0x21;
            }
        }
        break;
    case 9:
        if (work[0x13C] <= work[0x13D]) {
            if (step != 0) {
                *(u16 *)(work + 0x14) |= 9;
            } else {
                *(u16 *)(work + 0x14) |= 0x11;
            }
        } else {
            if (step == 0) {
                *(u16 *)(work + 0x14) |= 9;
            } else {
                *(u16 *)(work + 0x14) |= 0x11;
            }
        }
        break;
    }
}

M2C_UNK Sound_call2(M2C_UNK, void *);

typedef struct { s16 x, y, z, pad; } Vec_8010EE0C;
typedef struct {
    u8 active, x1, kind, side, x4;
    u8 pad5[0xC - 5];
    u8 row, frame, xE, owner;
    u8 pad10[0x14 - 0x10];
    Vec_8010EE0C pos;
    s32 fixedX, fixedY, fixedZ;
} Shot_8010EE0C;
typedef struct {
    u8 active, x1, kind, x3, x4;
    u8 pad5[0x1C - 5];
    s16 x, y, z;
} Flash_8010EE0C;
typedef struct {
    u8 pad0[0x16];
    s16 timer;
    u8 pad18[0x1E - 0x18];
    u8 owner;
    u8 pad1F;
    Vec_8010EE0C muzzles[(0x130 - 0x20) / 8];
    u8 busy[0x144 - 0x130];
    s32 shots;
} Work_8010EE0C;

/* Fires one shot (kind 7, variant 0 or 1 at random) from a part that is still whole, with a muzzle flash
   (effect 0x14) and a sound. Action 8 uses parts 3 to 5 and other actions parts 6 to 8. */
void Big_actor12_side_shot_spawn(u8 *actor, Work_8010EE0C *work, s32 muzzle) {
    Shot_8010EE0C *shot;
    Flash_8010EE0C *flash;
    Vec_8010EE0C *pos;
    s32 index;

    if (actor[9] == 8) {
        index = muzzle + 3;
    } else {
        index = muzzle + 6;
    }
    if (work->busy[index] == 0xFF) {
        shot = ((Shot_8010EE0C *(*)(void))Shot_alloc)();
        if (shot != NULL) {
            shot->active = 1;
            shot->kind = 7;
            shot->x4 = 0;
            shot->side = work->timer & 1;
            if (actor[9] == 8) {
                shot->row = 0;
            } else {
                shot->row = 1;
            }
            shot->frame = (s16)(work->timer >> 4) % 3;
            shot->xE = 1;
            shot->owner = work->owner;
            shot->pos = work->muzzles[index];
            shot->fixedX = shot->pos.x << 16;
            shot->fixedY = shot->pos.y << 16;
            shot->fixedZ = shot->pos.z << 16;
            flash = (Flash_8010EE0C *)Effect_alloc();
            pos = &shot->pos;
            if (flash != NULL) {
                flash->active = 1;
                flash->kind = 0x14;
                flash->x4 = 0;
                flash->x3 = 0;
                flash->x = pos->x;
                flash->y = pos->y;
                flash->z = pos->z;
            }
            Sound_call2(0x1A2, pos);
            work->shots++;
        }
    }
}

extern u16 Big_actor12_middle_shot_x;
extern u16 Big_actor12_middle_shot_y;
extern u16 Big_actor12_middle_shot_z;

/* Fires shot kind 7 variant 2 from a fixed offset; the index picks one of four places 0xC8 apart. */
void Big_actor12_middle_shot_spawn(u8 *actor, u8 *work, s32 index) {
    u8 *shot = Shot_alloc();

    if (shot != NULL) {
        shot[0] = 1;
        shot[2] = 7;
        shot[3] = 2;
        shot[0xC] = index;
        shot[0xD] = (*(u16 *)(work + 0x16) >> 2) & 1;
        shot[0xE] = 1;
        shot[0xF] = work[0x1E];
        *(s32 **)(shot + 0xCC) = &D_800B5558;
        *(s16 *)(shot + 0x14) = *(u16 *)(actor + 0x14) + Big_actor12_middle_shot_x + (s16)(index % 4) * 0xC8;
        *(s16 *)(shot + 0x16) = *(u16 *)(actor + 0x16) + Big_actor12_middle_shot_y;
        *(s16 *)(shot + 0x18) = *(u16 *)(actor + 0x18) + Big_actor12_middle_shot_z;
        Sound_call2(0x1A1, shot + 0x14);
    }
}

extern ActorVector Big_actor12_final_shot_offset;

/* Spawns a shot of kind 2 on each side of the actor and keeps the two pointers in the work. */
void Big_actor12_final_shot_spawn(UpdateActor *actor, UpdateActor **shots) {
    UpdateActor *shot;

    shots[1] = NULL;
    shots[2] = NULL;
    shot = Shot_alloc();
    if (shot != NULL) {
        shots[1] = shot;
        shot->flags = 1;
        shot->kind = 2;
        shot->pad3[1] = 0;
        shot->pad3[0] = 0;
        shot->options = 0;
        shot->pos.x = actor->pos.x - Big_actor12_final_shot_offset.x;
        shot->pos.y = actor->pos.y + Big_actor12_final_shot_offset.y;
        shot->pos.z = actor->pos.z + Big_actor12_final_shot_offset.z;
        shot->fixed.x = shot->pos.x << 16;
        shot->fixed.y = shot->pos.y << 16;
        shot->fixed.z = shot->pos.z << 16;
    }
    shot = Shot_alloc();
    if (shot != NULL) {
        shots[2] = shot;
        shot->flags = 1;
        shot->kind = 2;
        shot->pad3[1] = 0;
        shot->pad3[0] = 0;
        shot->options = 0;
        shot->pos.x = actor->pos.x + Big_actor12_final_shot_offset.x;
        shot->pos.y = actor->pos.y + Big_actor12_final_shot_offset.y;
        shot->pos.z = actor->pos.z + Big_actor12_final_shot_offset.z;
        shot->fixed.x = shot->pos.x << 16;
        shot->fixed.y = shot->pos.y << 16;
        shot->fixed.z = shot->pos.z << 16;
    }
}

/* Routine 1: keeps the last pose and sets the model up once; after that it animates, moving toward -z
   while byte 9 is 1. The fixed-point value written then is x, not z. */
void Big_actor12_r1_main(UpdateActor *actor) {
    u8 *self = (u8 *)actor;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    if (actor->routine == 0) {
        actor->flags |= 2;
        Obj_model_set_extra(actor, 0);
        *(s32 *)(self + 0x158) = 0x0C000C00;
        *(s32 *)(self + 0x15C) = 0xC00;
        actor->x15E = 0x4210;
        *(s32 *)(self + 0x78) = 0;
        Obj_anim_set(actor, 0, 0);
        actor->routine++;
    } else {
        if (actor->step == 1) {
            actor->pos.z -= 0x18;
            actor->fixed.x = actor->pos.x << 16;
        }
        Obj_anim_step(actor);
    }
}

extern void (*Big_actor12_r2_mode_tbl[])(UpdateActor *, u8 *);
void Big_actor12_r2_points_set(UpdateActor *actor, u8 *work);
/* Routine 2: keeps the last pose, runs the mode routine (byte 8) with the work block at 0x400, then
   places the eighteen points around the actor. */
void Big_actor12_r2_main(UpdateActor *actor) {
    u8 *work;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    work = (u8 *)actor + 0x400;
    Big_actor12_r2_mode_tbl[actor->routine](actor, work);
    Big_actor12_r2_points_set(actor, work);
}

/* Sets up the model and spawns two objects that draw streams of sparks, each on its own nine of the work's
   points. */
void Big_actor12_r2_init(void *arg0, void *arg1) {
    M2C_UNK Big_actor03_spawn();
    u8 *actor = arg0;
    u8 *work = arg1;

    actor[0] |= 2;
    Obj_model_set_extra(actor, 0);
    *(s32 *)(actor + 0x158) = 0x0C000C00;
    *(s32 *)(actor + 0x15C) = 0xC00;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x78) = 0;
    actor[0xC] = 0;
    *(s16 *)(actor + 0x44) = 0;
    *(s16 *)(actor + 0x48) = 0;
    *(s32 *)(work + 0) = Big_actor03_spawn(actor, 1, work + 8);
    *(s32 *)(work + 4) = Big_actor03_spawn(actor, 1, work + 0x50);
    Obj_anim_set(actor, 0, 0);
    actor[8]++;
}

extern u8 Scene_part;

/* Animates until the scene's cue reaches part 1. */
void Big_actor12_r2_play(UpdateActor *actor) {
    Obj_anim_step(actor);
    if (Scene_part == 1) {
        actor->routine += 1;
    }
}

/* In cue parts 1 and 3 adds 8 to y each frame (downward) and turns about x for the first 0x78 frames;
   at part 4 goes on to the next mode. */
void Big_actor12_r2_mode2(u8 *actor) {
    void Obj_anim_step_pose();

    if (Scene_part == 1 || Scene_part == 3) {
        if (*(s8 *)(actor + 0xC) < 0x78) {
            (*(u16 *)(actor + 0x54))++;
            actor[0xC]++;
        }
        *(u16 *)(actor + 0x16) += 8;
        *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
    } else if (Scene_part == 4) {
        actor[0xC] = 0;
        actor[8]++;
    }
    Obj_anim_step_pose(actor);
    Obj_model_build_rot(actor);
}

M2C_UNK Obj_anim_step_pose();

/* Only animates the pose and rebuilds the model's rotation. */
void Big_actor12_r2_mode3(void *actor) {
    Obj_anim_step_pose();
    Obj_model_build_rot(actor);
}

/* Turns and scales eighteen table offsets by the actor's rotation and adds its position, giving the
   points in the work block. */
void Big_actor12_r2_points_set(UpdateActor *actor, u8 *work) {
    typedef struct { s16 x, y, z, pad; } SVec_8010F600;
    typedef struct { s32 x, y, z, pad; } LVec_8010F600;
    extern LVec_8010F600 D_801003B0;
    extern SVec_8010F600 Big_actor12_r2_point_tbl[];
    void ApplyMatrixSV();
    void RotMatrixYXZ();
    void ScaleMatrix();
    s32 matrix[8];
    LVec_8010F600 scale;
    s8 i;

    scale = D_801003B0;
    matrix[0] = 0x1000;
    matrix[1] = 0;
    matrix[2] = 0x1000;
    matrix[3] = 0;
    matrix[4] = 0x1000;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    ((void (*)(void *, void *))RotMatrixYXZ)((u8 *)actor + 0x54, matrix);
    ((void (*)(void *, void *))ScaleMatrix)(matrix, &scale);
    for (i = 0; i < 0x12; i++) {
        ApplyMatrixSV(matrix, &Big_actor12_r2_point_tbl[i], (SVec_8010F600 *)(work + 8) + i);
        *(u16 *)&(*(SVec_8010F600 *)(work + (i << 3) + 8)).x += *(u16 *)((u8 *)actor + 0x14);
        *(u16 *)&(*(SVec_8010F600 *)(work + (i << 3) + 8)).y += *(u16 *)((u8 *)actor + 0x16);
        *(u16 *)&(*(SVec_8010F600 *)(work + (i << 3) + 8)).z += *(u16 *)((u8 *)actor + 0x18);
    }
}

extern void (*Big_actor12_r3_act_tbl[])(void *);

/* Runs the action of byte 9, then keeps the position and angles (after the
   move, so the previous ones equal the current), advances the pose and builds
   the model. */
void Big_actor12_r3_main(UpdateActor *actor) {
    Big_actor12_r3_act_tbl[actor->step](actor);
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    Obj_anim_step_pose(actor);
    Obj_model_build_rot(actor);
}

void Obj_model_set_extra(void *, void *);
typedef struct {
    ActorVector place[3];
} Places_8010F7DC;
extern Places_8010F7DC D_801003C0;

/* Action 0: picks one of three start places by the scene's cue shot (9, 10 or any other), sets the
   model up and goes to action 1, 2 or 3 to match. */
void Big_actor12_r3_act_start(u8 *actor) {
    Places_8010F7DC places = D_801003C0;
    s32 index;
    ActorVector *place;

    actor[0] |= 2;
    index = 0;
    switch (Scene_shot) {
    case 0:
        *(s16 *)(actor + 0x56) = -0x30;
        *(s16 *)(actor + 0x58) = 0x40;
        actor[0xC] = 0;
        break;
    case 9:
        index = 1;
        break;
    case 10:
        index = 2;
        *(s16 *)(actor + 0x58) = 0x30;
        break;
    }
    place = &places.place[index];
    *(s16 *)(actor + 0x14) = place->x;
    *(s16 *)(actor + 0x16) = place->y;
    *(s16 *)(actor + 0x18) = place->z;
    actor[9] = index + 1;
    Obj_model_set_extra(actor, actor + 3);
    *(s32 *)(actor + 0x158) = 0x0C000C00;
    *(s32 *)(actor + 0x15C) = 0xC00;
    *(s16 *)(actor + 0x15E) = 0x4210;
    Obj_anim_set(actor, 0, 0);
}

/* Action 1, chosen by byte 0xC: 1 moves along x in steps that shrink with cue time; 2 moves on
   slowly while turning; any other value stays. */
void Big_actor12_r3_act1(u8 *part) {
    if (*(s8 *)(part + 0xC) == 1) {
        *(s16 *)(part + 0x14) += 0x6E - ((Scene_cue_time - 0x186) / 20) * 0xF;
    } else if (*(s8 *)(part + 0xC) == 2) {
        *(s16 *)(part + 0x14) += 8;
        *(s16 *)(part + 0x58) -= 1;
    }
}

/* Action 2: moves along x and turns for the first 0x30 frames of the cue, then only moves, faster. */
void Big_actor12_r3_act2(void *actor) {
    if (Scene_cue_time < 0x30) {
        M2C_FIELD(actor, u16 *, 0x58) = (u16) (M2C_FIELD(actor, u16 *, 0x58) + 2);
        M2C_FIELD(actor, u16 *, 0x14) = (u16) (M2C_FIELD(actor, u16 *, 0x14) + 5);
        return;
    }
    M2C_FIELD(actor, u16 *, 0x14) = (u16) (M2C_FIELD(actor, u16 *, 0x14) + 0x18);
}

/* Action 3, by cue time: moves along x, then moves slower while turning, then bobs up and down. */
void Big_actor12_r3_act3(u8 *actor) {
    if (Scene_cue_time < 0x64) {
        *(s16 *)(actor + 0x14) += 0x28;
    } else if (Scene_cue_time < 0x8C) {
        *(s16 *)(actor + 0x58) -= 2;
        *(s16 *)(actor + 0x14) += 0xC;
    } else {
        *(s16 *)(actor + 0x16) += Sin64_tbl[*(u16 *)0x1F800002 & 0x3F] >> 11;
    }
}

/* Action 4: starts at x 0, y -0xBB8, z 0 and moves toward -z by 0x30 each frame. */
void Big_actor12_r3_act4(void *actor) {
    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        M2C_FIELD(actor, s16 *, 0x58) = 0;
        M2C_FIELD(actor, s16 *, 0x14) = 0;
        M2C_FIELD(actor, s16 *, 0x16) = -0xBB8;
        M2C_FIELD(actor, u16 *, 0x18) = 0U;
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
    M2C_FIELD(actor, u16 *, 0x18) = (u16) (M2C_FIELD(actor, u16 *, 0x18) - 0x30);
}

/* Entry: runs the mode routine. */
void Shot00_main(u8 *obj) {
    Shot00_mode_tbl[obj[0x8]](obj);
}

extern u8 Shot00_start_tbl[];
void ApplyMatrix();
s32 VectorNormal();
void Obj_model_set();
void Shot00_hit_add();

typedef struct { s16 x, y, z; } Point_80109AA8;
typedef struct { s16 vx, vy, vz, pad; } SVec_80109AA8;
typedef struct { s32 vx, vy, vz, pad; } LVec_80109AA8;

/* One record per kind of shot, 44 bytes. */
typedef struct {
    u8 sound, soundData;
    s16 speed;
    s16 push;
    u8 pad6[0xA];
    u8 hitBox[0xC];
    u8 routine;
    u8 pad1D[3];
    u8 life;
    u8 pad21[0xB];
} Kind_80109AA8;

typedef struct {
    u8 flags, x1, sound, kind;
    u8 pad4[4];
    u8 state;
    u8 pad9[2];
    u8 life;
    u8 padC[8];
    SVec_80109AA8 pos;
    LVec_80109AA8 fixed;
    SVec_80109AA8 prevPos;
    LVec_80109AA8 prevFixed;
    s16 speedX, speedY, speedZ;
    u8 pad4A[2];
    s16 pushX, pushY, pushZ;
    u8 pad52[0x6E - 0x52];
    s16 speed;
    u8 pad70[8];
    u8 *hitBox;
    u8 pad7C[0x10];
    u8 matrix[0x20];
    Point_80109AA8 last;
    u8 padB2[2];
    s32 colour;
    u8 padB8[4];
    s32 hit[4];
    SVec_80109AA8 heading;
    SVec_80109AA8 trail[4];
} Shot_80109AA8;

extern Kind_80109AA8 D_8011BF8C[];
#define KINDS_80109AA8 D_8011BF8C

/* Sets a homing shot up when it is fired. Its heading is the forward axis of its
   own matrix, made unit length. The record for its variant gives the speed, the
   acceleration along the heading, the model it borrows, the body box, the life and
   the number that picks its start, per-frame and hit routines. Every remembered
   position starts where it is.
   One variable holds first the speed and then the acceleration: the original keeps
   both in the same register, and two variables get two other registers. */
void Shot00_init(Shot_80109AA8 *shot) {
    SVec_80109AA8 v;
    LVec_80109AA8 unit;
    LVec_80109AA8 dir;
    s32 unused[8];
    s32 scale;

    shot->flags |= 6;
    shot->hit[0] = 0;
    shot->hit[1] = 0;
    shot->hit[2] = 0;
    shot->hit[3] = 0;
    shot->hitBox = KINDS_80109AA8[shot->kind].hitBox;
    v.vx = 0;
    v.vy = 0;
    v.vz = -0x1000;
    ((void (*)(void *, void *, void *))ApplyMatrix)(shot->matrix, &v, &dir);
    ((void (*)(void *, void *))VectorNormal)(&dir, &unit);
    v.vx = unit.vx;
    v.vy = unit.vy;
    v.vz = unit.vz;
    shot->heading = v;
    shot->speed = KINDS_80109AA8[shot->kind].speed;
    scale = shot->speed;
    shot->speedX = (v.vx * scale) >> 4;
    shot->speedY = (v.vy * scale) >> 4;
    shot->speedZ = (v.vz * scale) >> 4;
    scale = KINDS_80109AA8[shot->kind].push;
    shot->pushX = (v.vx * scale) >> 4;
    shot->pushY = (v.vy * scale) >> 4;
    shot->pushZ = (v.vz * scale) >> 4;
    shot->sound = KINDS_80109AA8[shot->kind].sound;
    ((void (*)(void *, void *))Obj_model_set)(shot, &KINDS_80109AA8[shot->kind].soundData);
    shot->sound = 0;
    shot->last.x = shot->pos.vx;
    shot->last.y = shot->pos.vy;
    shot->last.z = shot->pos.vz;
    shot->fixed.vx = shot->pos.vx << 16;
    shot->fixed.vy = shot->pos.vy << 16;
    shot->fixed.vz = shot->pos.vz << 16;
    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    shot->trail[0] = shot->pos;
    shot->trail[1] = shot->trail[0];
    shot->trail[2] = shot->trail[1];
    shot->trail[3] = shot->trail[2];
    shot->colour = 0x808080;
    shot->state++;
    shot->life = KINDS_80109AA8[shot->kind].life;
    ((void (*)(void *))Shot00_hit_add)(shot);
    ((void (**)(void *))&Shot00_start_tbl)[KINDS_80109AA8[shot->kind].routine](shot);
}
#undef KINDS_80109AA8

void Shot00_hit_add(u8 *actor);
void Shot00_trail_queue(u8 *work);
void VectorNormalS(void *, void *);
void Vec_turn_toward(void *, void *, void *, s32, s32);
s32 Shot_hit_check(void *, s32);
void Shot00_matrix_set(void *);

typedef struct { s16 x, y, z, pad; } Vec16_8011B998;
typedef struct { s32 x, y, z, pad; } Vec32_8011B998;
typedef struct { u16 lo; s16 hi; } Halves_8011B998;

/* What each kind of homing shot is like. One record per kind, 44 bytes. */
typedef struct {
    s16 accel;
    u16 topSpeed;
    s32 turn, turnStep;
    u8 padC[0x18 - 0xC];
    u8 handler;
    u8 pad19[0x1E - 0x19];
    u8 hitKind;
    u8 pad1F;
    s32 hitMask;
    u8 pad24[0x2C - 0x24];
} ShotKind_8011B998;

extern ShotKind_8011B998 D_8011BF90[];
extern void (*Shot00_frame_tbl[])(void *);
extern void (*Shot00_hit_tbl[])(void *);

typedef struct {
    u8 flags, x1, kind, opts;
    u8 pad4[7];
    u8 life;
    u8 padC[8];
    Vec16_8011B998 pos;
    Vec32_8011B998 fixed;
    Vec16_8011B998 prevPos;
    Vec32_8011B998 prevFixed;
    s16 speedX, speedY, speedZ;
    u8 pad4A[0x6E - 0x4A];
    s16 speed;
    u8 pad70[0xAC - 0x70];
    s16 drawX, drawY, drawZ;
    u8 padB2[0xB8 - 0xB2];
    Vec16_8011B998 *target;
    u8 padBC[0xC4 - 0xBC];
    s32 hitBits;
    u8 padC8[4];
    Vec16_8011B998 aim;
    Vec16_8011B998 trail[4];
} Shot_8011B998;

#define KIND_8011B998 D_8011BF90[shot->opts]
#define TOO_FAR_8011B998(d) ((d) < -0x687E || (d) > 0x687E)

/* One frame of a homing shot.
   If an object was touched it runs its hit routine and is freed only when one of
   the variant's bits is set in the hit word; that path has no return in the
   original, so a freed shot goes on through the frame. A map hit runs the routine
   and frees the shot. Otherwise, until its life runs out, it turns its aim a step
   towards the target, takes its velocity along the aim, speeds up to the variant's
   top speed and moves; its last four positions are kept for the trail. Then it
   adds its hit sphere, queues the trail and runs its per-frame routine.
   The speed is read into a local once for the three products: the compiler
   forgets what it loaded through a pointer at every store through a pointer,
   so reading the field in each product gives three loads where the original
   has one. For the same reason the field is read again for the sum.
   The hit routine and free are written out at each of their three places, as the
   original has it; the compiler folds the two that end in return into one. */
void Shot00_play(Shot_8011B998 *shot) {
    Vec16_8011B998 dir;
    Vec16_8011B998 unit;
    Vec32_8011B998 diff;
    s32 hit;
    s32 speed;

    hit = Shot_hit_check(shot, KIND_8011B998.hitKind);
    if (hit != 0) {
        if (hit == 0x7FFF) {
            if (shot->hitBits & KIND_8011B998.hitMask) {
                Shot00_hit_tbl[KIND_8011B998.handler](shot);
                Shot_free((s32)shot);
            }
        } else {
            Shot00_hit_tbl[KIND_8011B998.handler](shot);
            Shot_free((s32)shot);
            return;
        }
    }
    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    shot->trail[3] = shot->trail[2];
    shot->trail[2] = shot->trail[1];
    shot->trail[1] = shot->trail[0];
    shot->trail[0] = shot->pos;
    if (shot->life-- != 0) {
        diff.x = shot->target->x - shot->pos.x;
        diff.y = shot->target->y - shot->pos.y;
        diff.z = shot->target->z - shot->pos.z;
        if (TOO_FAR_8011B998(diff.x) || TOO_FAR_8011B998(diff.y) || TOO_FAR_8011B998(diff.z)) {
            diff.x >>= 2;
            diff.y >>= 2;
            diff.z >>= 2;
        }
        VectorNormalS(&diff, &unit);
        Vec_turn_toward(&dir, &unit, &shot->aim, KIND_8011B998.turn, KIND_8011B998.turnStep);
        shot->aim = dir;
        speed = shot->speed;
        shot->speedX = (dir.x * speed) >> 4;
        shot->speedY = (dir.y * speed) >> 4;
        shot->speedZ = (dir.z * speed) >> 4;
        speed = shot->speed + KIND_8011B998.accel;
        if (speed >= KIND_8011B998.topSpeed) {
            shot->speed = KIND_8011B998.topSpeed;
        } else {
            shot->speed = speed;
        }
        Shot00_matrix_set(shot);
        shot->fixed.x += shot->speedX << 8;
        shot->fixed.y += shot->speedY << 8;
        shot->fixed.z += shot->speedZ << 8;
        shot->drawX = shot->pos.x = ((Halves_8011B998 *)&shot->fixed.x)->hi;
        shot->drawY = shot->pos.y = ((Halves_8011B998 *)&shot->fixed.y)->hi;
        shot->drawZ = shot->pos.z = ((Halves_8011B998 *)&shot->fixed.z)->hi;
    } else {
        Shot00_hit_tbl[KIND_8011B998.handler](shot);
        Shot_free((s32)shot);
        return;
    }
    Shot00_hit_add((u8 *)shot);
    Shot00_trail_queue((u8 *)shot);
    Shot00_frame_tbl[KIND_8011B998.handler](shot);
}
#undef KIND_8011B998
#undef TOO_FAR_8011B998

/* Does nothing. */
void Shot00_mode2(void) {
}

/* Start routine 0 of a homing shot: plays sound 0x144 at the shot. */
void Shot00_start0(s32 shot) {
    Sound_call2(0x144, shot + 0x14);
}

M2C_UNK Sound_call2(M2C_UNK, void *);

/* Start routine 1 of a homing shot: sets the count at byte 0xC to 10 for the
   per-frame routine and plays sound 0x141 at the shot. */
void Shot00_start1(void *shot) {
    M2C_FIELD(shot, s8 *, 0xC) = 0xA;
    Sound_call2(0x141, shot + 0x14);
}

/* Does nothing. */
void func_80110398(void) {
}

M2C_UNK Sound_call2(M2C_UNK, void *);

/* Per-frame routine 1 of a homing shot: counts byte 0xC down to 0 and plays sound
   0x142 on the frame it goes from 1 to 0. */
void Shot00_frame1(void *shot) {
    s8 count;

    count = M2C_FIELD(shot, s8 *, 0xC);
    if (count != 0) {
        if (count == 1) {
            Sound_call2(0x142, shot + 0x14);
        }
        M2C_FIELD(shot, s8 *, 0xC) = (s8) ((u8) M2C_FIELD(shot, s8 *, 0xC) - 1);
    }
}

void Shot00_blast_spawn();

/* Has no code of its own: only calls Shot00_blast_spawn. */
void func_801103F4(void) {
    Shot00_blast_spawn();
}

void Shot00_blast_spawn();

/* Has no code of its own: only calls Shot00_blast_spawn. */
void func_80110414(void) {
    Shot00_blast_spawn();
}

void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
extern u8 D_8011BFAB[];
extern u8 D_8011BFAD[];
/* Adds the shot's hit sphere for this frame, with the radius and attack of its
   variant's record, then clears the shot's hit word. */
void Shot00_hit_add(u8 *shot) {
    ((void (*)(void *, s32, s32, s32, s32, void *, s32, s32, s32)) Hit_sphere_add)(
        shot + 0x14, D_8011BFAB[shot[3] * 0x2C], 0, 0x8000, shot[1], shot + 0xC4,
        D_8011BFAD[shot[3] * 0x2C] | 0x040A0000, 0, 0x80);
    *(s32 *) (shot + 0xC4) = 0;
}

s32 ratan2(s32, s32);
/* Points the shot's matrix along its velocity (pitch and heading) at scale 0x200. */
void Shot00_matrix_set(void *arg) {
    u8 *shot = arg;
    s16 rot[4];
    s32 scale[4];
    s32 dx;
    s32 dz;

    dx = *(s16 *)(shot + 0x44);
    dz = *(s16 *)(shot + 0x48);
    rot[0] = ratan2(*(s16 *)(shot + 0x46), SquareRoot0(dx * dx + dz * dz));
    rot[1] = ratan2(dx, dz) + 0x800;
    rot[2] = 0;
    scale[0] = scale[1] = scale[2] = 0x200;
    RotMatrixYXZ(rot, shot + 0x8C);
    ScaleMatrix(shot + 0x8C, scale);
}

/* Spawns a blast (effect 0x80, variant 0x42) where the shot is. */
void Shot00_blast_spawn(shot)
    u8 *shot;
{
    u8 *blast = Effect_alloc();

    if (blast != 0) {
        blast[0] = 5;
        blast[2] = 0x80;
        blast[3] = 0x42;
        *(u16 *)(blast + 0x38) = *(u16 *)(shot + 0x14);
        *(u16 *)(blast + 0x3A) = *(u16 *)(shot + 0x16);
        *(u16 *)(blast + 0x3C) = *(u16 *)(shot + 0x18);
    }
}

extern u8 Shot00_trail_uv_tbl[][2];

/* Queues the shot's trail: a camera-facing semi-transparent sprite of size 0x14 at
   each of its four remembered positions, each with its own 32-pixel tile. */
void Shot00_trail_queue(u8 *shot) {
    s32 i;
    s32 u, v, row, uv0, uv1;
    s32 *prim;

    for (i = 0; i < 4; i++) {
        u = Shot00_trail_uv_tbl[i][0];
        v = Shot00_trail_uv_tbl[i][1];
        prim = Sprite_queue_alloc();
        prim[1] = 0x2E808080;
        prim[2] = M2C_FIELD(shot + i * 8, s32 *, 0xD4);
        prim[4] = M2C_FIELD(shot + i * 8, s32 *, 0xD8);
        row = v << 8;
        uv0 = u | 0x3D480000;
        prim[3] = row | uv0;
        uv1 = (u + 0x1F) | 0x2E0000;
        prim[5] = row | uv1;
        prim[7] = ((v + 0x1F) << 8) | u;
        prim[9] = ((v + 0x1F) << 8) | (u + 0x1F);
        prim[6] = 0x14;
    }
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
extern u8 D_8011C0ED[], D_8011C0F9[];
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
            M2C_FIELD(actor, u8 *, 0x97) = D_8011C0ED[frame * 2];
        } else {
            M2C_FIELD(actor, u8 *, 0x96) = Shot01_uv2_tbl[frame * 2];
            M2C_FIELD(actor, u8 *, 0x97) = D_8011C0F9[frame * 2];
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

u8 *Effect_alloc(void);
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
    u8      padA8[0x328 - 0xA8];
    s16     x328;                /* 0x328 stepped/clamped angle output */
    u8      pad32A[0x350 - 0x32A];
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
void Shot02_main(u8 *obj) {
    Shot02_mode_tbl[obj[0x8]](obj);
}

#include "stage_pos_110298.h"

/* Mode 0 of shot kind 0x02, a homing shot that first charges where its holder keeps it: sets
   the sprite, clears the frame clock, counts 24 sparks still to gather and plays sound 0xF0. */
void Shot02_init(u8 *shot) {
    shot[8] = 1;
    shot[0xB] = 0x18;
    shot[0x96] = 0x60;
    shot[0x97] = 0x20;
    *(s16 *)(shot + 0x98) = 8;
    shot[0] |= 2;
    *(s32 *)(shot + 0x88) = 0x3D48002E;
    *(s32 *)(shot + 0x8C) = 0x2E40E040;
    shot[9] = 0;
    shot[0xA] = 0;
    shot[0xC] = 0;
    shot[0xE] = 0;
    shot[0xF] = 0;
    *(s32 *)(shot + 0xCC) = 0;
    *(s16 *)(shot + 0x90) = *(s16 *)(shot + 0x14) = *(u16 *)(shot + 0x1E);
    *(s16 *)(shot + 0x92) = *(s16 *)(shot + 0x16) = *(u16 *)(shot + 0x22);
    *(s16 *)(shot + 0x94) = *(s16 *)(shot + 0x18) = *(u16 *)(shot + 0x26);
    *(Long110298 *)(shot + 0x34) = *(Long110298 *)(shot + 0x1C);
    *(Pos110298 *)(shot + 0x2C) = *(Pos110298 *)(shot + 0x14);
    *(s32 *)(shot + 0x9C) = 0;
    Sound_call2(0xF0, shot + 0x14);
}

ActorVector Shot02_player_dir_get(u8 *actor);
void Shot02_charge_draw(u8 *actor);

/* Mode 1: the charge. Draws the gathering sparks until all 24 are in (byte 0xB is 0), then marks
   itself charged (byte 0xC = 1), aims at the player and goes on to the flight. */
void Shot02_charge(u8 *shot) {
    *(s32 *)(shot + 0xCC) += 1;
    *(u16 *)(shot + 0x90) = *(u16 *)(shot + 0x14);
    *(u16 *)(shot + 0x92) = *(u16 *)(shot + 0x16);
    *(u16 *)(shot + 0x94) = *(u16 *)(shot + 0x18);
    if (shot[0xB] == 0) {
        shot[0xC] = 1;
        shot[0x8]++;
        *(ActorVector *)(shot + 0xA4) = Shot02_player_dir_get(shot);
        Sound_call2(0xF1, shot + 0x14);
    } else {
        Shot02_charge_draw(shot);
    }
}

void Vec_fixed_to_short();
void Shot02_trail_draw();

typedef struct { s16 x, y, z, pad; } Vec16_80110E58;
typedef struct { s32 x, y, z, pad; } Vec32_80110E58;

typedef struct {
    u8 flags, layer;
    u8 pad2[6];
    u8 step;
    u8 pad9[2];
    u8 timer;
    s8 delay, kind;
    u8 padE[6];
    Vec16_80110E58 pos;
    Vec32_80110E58 fixed;
    Vec16_80110E58 prevPos;
    Vec32_80110E58 prevFixed;
    s16 speedX, speedY, speedZ;
    u8 pad4A[0x46];
    s16 hitX, hitY, hitZ;
    u8 pad96[6];
    s32 hitFlags;
    u8 padA0[4];
    Vec16_80110E58 heading;
    u8 padAC[0x20];
    s32 unkCC;
    u8 padD0[4];
    Vec16_80110E58 trail[6];
} Actor_80110E58;

/* Mode 2: the flight. A map hit (which can break a block) or a hit on a target starts the burst.
   While byte 0xC is not negative the holder still has it and the trail stays on one point;
   once released it turns toward the player, moves, shifts its trail and lasts 256 frames. */
void Shot02_fly(void *arg) {
    extern s32 Shot02_break_tbl[], Shot02_attack_tbl[];
    Actor_80110E58 *shot = arg;
    Vec32_80110E58 *fixed;
    Vec16_80110E58 *pos;
    Vec16_80110E58 heading;
    Vec16_80110E58 wanted;
    s32 hit;

    hit = ((s32 (*)(void *))Obj_map_hit_check)(shot);
    if (hit != 0) {
        ((void (*)(s32, s32))Map_break_hit)(hit, Shot02_break_tbl[shot->kind]);
        shot->timer = 0x18;
        shot->unkCC = 0;
        shot->step++;
        ((void (*)(s32, void *))Sound_call2)(0xF2, &shot->pos);
        return;
    }
    if (shot->hitFlags & 0x2000000) {
        shot->timer = 0x18;
        shot->unkCC = 0;
        shot->step++;
        ((void (*)(s32, void *))Sound_call2)(0xF2, &shot->pos);
        return;
    }
    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    fixed = &shot->fixed;
    pos = &shot->pos;
    if (shot->delay >= 0) {
        shot->hitX = shot->pos.x;
        shot->hitY = shot->pos.y;
        shot->hitZ = shot->pos.z;
        shot->trail[0] = shot->pos;
        shot->trail[1] = shot->trail[0];
        shot->trail[2] = shot->trail[1];
        shot->trail[3] = shot->trail[2];
        shot->trail[4] = shot->trail[3];
        shot->trail[5] = shot->trail[4];
        return;
    }
    if (--shot->timer == 0) {
        ((void (*)(void *))Shot_free)(shot);
    } else {
        wanted = ((Vec16_80110E58 (*)(void *))Shot02_player_dir_get)(shot);
        heading = ((Vec16_80110E58 (*)(void *, void *, s32, s32))Vec_turn_toward)(&wanted, &shot->heading, 0x32, 0xFFFB10B);
        shot->heading = heading;
        shot->speedX = (heading.x * 25) >> 2;
        shot->speedY = (heading.y * 25) >> 2;
        shot->speedZ = (heading.z * 25) >> 2;
        shot->fixed.x += shot->speedX << 8;
        shot->fixed.y += shot->speedY << 8;
        shot->fixed.z += shot->speedZ << 8;
        ((void (*)(void *, void *))Vec_fixed_to_short)(fixed, pos);
        ((void (*)(void *))Shot02_trail_draw)(shot);
        shot->trail[5] = shot->trail[4];
        shot->trail[4] = shot->trail[3];
        shot->trail[3] = shot->trail[2];
        shot->trail[2] = shot->trail[1];
        shot->trail[1] = shot->trail[0];
        shot->trail[0] = shot->pos;
        shot->hitX = shot->pos.x;
        shot->hitY = shot->pos.y;
        shot->hitZ = shot->pos.z;
    }
    if (shot->flags & 1) {
        ((void (*)(void *, s32, s32, s32, s32, void *, s32, s32, s32))Hit_sphere_add)(&shot->pos, 0xC0, 0, 0xA000, shot->layer, &shot->hitFlags,
            Shot02_attack_tbl[shot->kind] | 0x49000000, 0, 0x80);
    }
    shot->hitFlags = 0;
}

void Shot02_burst_draw(u8 *actor);

/* Mode 3: the burst. The sprite colour fades for four frames and the shot stops being drawn;
   the sparks fly out and the shot is freed when the last of the 24 has ended. */
void Shot02_burst(u8 *shot) {
    u8 red;
    u8 green;
    u8 blue;

    if (*(u32 *)(shot + 0xCC) < 4) {
        red = 0x40 - *(u32 *)(shot + 0xCC) * 0x10;
        green = 0xE0 - *(u32 *)(shot + 0xCC) * 0x38;
        blue = red;
        *(s32 *)(shot + 0x8C) = 0x2E000000 | (blue << 16) | (green << 8) | red;
    } else {
        *(s32 *)(shot + 0x8C) = 0x2E000000;
        shot[0] &= ~2;
    }
    (*(s32 *)(shot + 0xCC))++;
    if (shot[0xB] == 0) {
        Shot_free(shot);
    } else {
        Shot02_burst_draw(shot);
    }
}

extern M2C_UNK Player_pos;
extern s16 Player_pos_y;
extern s16 Player_pos_z;

/* Returns the unit vector from the shot to the player's position. */
ActorVector Shot02_player_dir_get(u8 *shot) {
    ActorVector dir;
    s32 delta[4];

    delta[0] = *(s16 *)&Player_pos - *(s16 *)(shot + 0x14);
    delta[1] = Player_pos_y - *(s16 *)(shot + 0x16);
    delta[2] = Player_pos_z - *(s16 *)(shot + 0x18);
    if (delta[0] < -0x687E || delta[0] > 0x687E || delta[1] < -0x687E || delta[1] > 0x687E || delta[2] < -0x687E || delta[2] > 0x687E) {
        delta[0] >>= 2;
        delta[1] >>= 2;
        delta[2] >>= 2;
    }
    VectorNormalS(delta, &dir);
    return dir;
}

/* Queues the shot's trail: six sprites at the kept positions, each smaller than the one before. */
void Shot02_trail_draw(u8 *shot) {
    u8 i;

    for (i = 0; i < 6; i++) {
        s32 *sprite = Sprite_queue_alloc();

        sprite[1] = 0x2E80C080;
        sprite[2] = *(s32 *)(shot + 0xD4 + i * 8);
        sprite[4] = *(s32 *)(shot + 0xD8 + i * 8);
        sprite[3] = 0x3D482080;
        sprite[5] = 0x2E209F;
        sprite[7] = 0x3F80;
        sprite[9] = 0x3F9F;
        sprite[6] = 0xC0 - i * 24;
        sprite[8] = 0;
    }
}

typedef struct {
    s16 start;  /* frame on which this spark appears */
    s16 radius; /* distance from the body at that frame */
    u16 angle;
    s16 height;
} LeapSpark;

extern LeapSpark Shot02_spark_tbl[24];

/* Draws the 24 charging sparks. Each lives 16 frames from its own start frame, spiralling in on
   the shot and brightening; as one ends, byte 0xB counts down and the word at 0x98 grows by 8. */
void Shot02_charge_draw(u8 *shot) {
    ActorVector pos;
    s32 *sprite;
    s16 angle;
    s16 frame;
    s16 rise;
    s16 radius;
    u8 red;
    u8 green;
    u8 blue;
    u8 i;

    for (i = 0; i < 24; i++) {
        frame = *(s32 *)(shot + 0xCC);
        if (Shot02_spark_tbl[i].start < frame && frame < Shot02_spark_tbl[i].start + 0x10) {
            sprite = Sprite_queue_alloc();
            frame = *(s32 *)(shot + 0xCC) - Shot02_spark_tbl[i].start;
            angle = (Shot02_spark_tbl[i].angle + frame * 0x18) & 0xFFF;
            rise = Shot02_spark_tbl[i].height - frame * (Shot02_spark_tbl[i].height / 16);
            radius = Shot02_spark_tbl[i].radius - frame * (Shot02_spark_tbl[i].radius / 16);
            if (frame < 8) {
                red = (frame + 1) * 12;
                green = (frame + 1) * 28;
                blue = red;
            } else {
                red = 0x60;
                green = 0xE0;
                blue = 0x60;
            }
            pos.x = *(s16 *)(shot + 0x14) + ((rsin(angle) * radius) >> 12);
            pos.z = *(s16 *)(shot + 0x18) + ((rcos(angle) * radius) >> 12);
            pos.y = *(s16 *)(shot + 0x16) + rise;
            sprite[1] = 0x2E000000 | (blue << 16) | (green << 8) | red;
            sprite[2] = (pos.y << 16) + pos.x;
            sprite[4] = pos.z;
            sprite[3] = 0x3D482040;
            sprite[5] = 0x2E205F;
            sprite[7] = 0x3F40;
            sprite[9] = 0x3F5F;
            sprite[6] = 0x40;
            sprite[8] = 0;
        }
        if (frame == Shot02_spark_tbl[i].start + 0x10) {
            shot[0xB]--;
            *(u16 *)(shot + 0x98) += 8;
        }
    }
}

/* Draws the 24 sparks of the burst. Until its start frame a spark moves out from the shot; for
   16 frames after that it moves at half the pace and fades, then byte 0xB counts it off. */
void Shot02_burst_draw(u8 *shot) {
    ActorVector pos;
    s32 *sprite;
    s16 angle;
    s16 elapsed;
    s16 rise;
    s16 radius;
    u8 red;
    u8 green;
    u8 blue;
    u8 i;

    for (i = 0; i < 24; i++) {
        if (*(u32 *)(shot + 0xCC) < Shot02_spark_tbl[i].start + 0x10) {
            sprite = Sprite_queue_alloc();
            if (*(u32 *)(shot + 0xCC) < Shot02_spark_tbl[i].start) {
                red = 0x60;
                green = 0xE0;
                blue = 0x60;
                angle = Shot02_spark_tbl[i].angle;
                rise = (Shot02_spark_tbl[i].height / 16) * *(u32 *)(shot + 0xCC);
                radius = (Shot02_spark_tbl[i].radius / 16) * *(u32 *)(shot + 0xCC);
            } else {
                elapsed = *(u32 *)(shot + 0xCC) - Shot02_spark_tbl[i].start;
                red = 0x60 - elapsed * 6;
                green = 0xE0 - elapsed * 14;
                blue = red;
                angle = Shot02_spark_tbl[i].angle;
                rise = Shot02_spark_tbl[i].start * (Shot02_spark_tbl[i].height / 16);
                radius = Shot02_spark_tbl[i].start * (Shot02_spark_tbl[i].radius / 16);
                rise += elapsed * (Shot02_spark_tbl[i].height / 32);
                radius += elapsed * (Shot02_spark_tbl[i].radius / 32);
            }
            pos.x = *(s16 *)(shot + 0x14) + ((rsin(angle) * radius) >> 12);
            pos.z = *(s16 *)(shot + 0x18) + ((rcos(angle) * radius) >> 12);
            pos.y = *(s16 *)(shot + 0x16) + rise;
            sprite[1] = 0x2E000000 | (blue << 16) | (green << 8) | red;
            sprite[2] = (pos.y << 16) + pos.x;
            sprite[4] = pos.z;
            sprite[3] = 0x3D482040;
            sprite[5] = 0x2E205F;
            sprite[7] = 0x3F40;
            sprite[9] = 0x3F5F;
            sprite[6] = 0x30;
            sprite[8] = 0;
        }
        if (*(u32 *)(shot + 0xCC) == Shot02_spark_tbl[i].start + 0x10) {
            shot[0xB]--;
        }
    }
}

extern s32 (*Shot07_mode_tbl[])();

/* Shot kind 0x07: runs the routine for the shot's mode, with its work area at 0xD0. */
void Shot07_main(u8 *actor) {
    Shot07_mode_tbl[actor[8]](actor, actor + 0xd0);
}

RODATA_WORDS(D_801003B0, "0x00001000, 0x00001000, 0x00001000, 0x00000000");
RODATA_WORDS(D_801003C0, "0xDCD8C950, 0x00000FA0, 0xE0C00000, 0x00000000, 0xE0C0F060, 0x00000000");
/* Mode 0: sets up a small flying sprite by variant. Variants 0 and 1 fly along x with a point to reach;
   variant 2 bursts out by its number (byte 0xC). Sets the attack it carries (bytes 0xF and 0xD) and goes to
   mode 1. */
void Shot07_init(u8 *actor, u8 *work) {
    typedef struct { s16 x, y, z, w; } Pos_80111AB8;
    typedef struct { s32 x, y, z, w; } Fixed_80111AB8;
    extern u8 Shot07_v0_uv_tbl;
    extern u8 D_8011C211;
    extern u8 Shot07_v2_uv_tbl;
    extern u8 D_8011C21D;
    s16 roll;
    s16 reach;

    actor[0] |= 2;
    *(Pos_80111AB8 *)(actor + 0x2C) = *(Pos_80111AB8 *)(actor + 0x14);
    *(Fixed_80111AB8 *)(actor + 0x34) = *(Fixed_80111AB8 *)(actor + 0x1C);
    work[0] = 0;
    work[1] = 0;
    *(s16 *)(work + 4) = 0;
    *(s16 *)(work + 6) = 0;
    roll = rand();
    switch (actor[3]) {
    case 0:
    case 1:
        if (*(s8 *)(actor + 0xC) == 0) {
            reach = (roll & 0xF) + 0x1900;
            *(s16 *)(work + 0xA) = *(s16 *)(actor + 0x14) - reach;
            *(s16 *)(actor + 0x44) = -0x50 - ((roll >> 2) & 3);
        } else {
            reach = (roll & 0xF) + 0x1900;
            *(s16 *)(work + 0xA) = *(s16 *)(actor + 0x14) + reach;
            *(s16 *)(actor + 0x44) = ((roll >> 2) & 3) + 0x50;
        }
        *(s16 *)(actor + 0x46) = 0;
        *(s16 *)(actor + 0x48) = 0;
        *(s32 *)(actor + 0x88) = 0x3D08000E;
        *(s32 *)(actor + 0x8C) = 0x2C808080;
        actor[0x96] = Shot07_v0_uv_tbl;
        actor[0x97] = D_8011C211;
        break;
    case 2:
        switch (*(s8 *)(actor + 0xC)) {
        case 0:
        case 7:
            *(s16 *)(actor + 0x4C) = -0x20 - (roll & 0xF);
            break;
        case 1:
        case 6:
            *(s16 *)(actor + 0x4C) = -0x10 - (roll & 7);
            break;
        case 2:
        case 5:
            *(s16 *)(actor + 0x4C) = (roll & 7) + 0x10;
            break;
        case 3:
        case 4:
            *(s16 *)(actor + 0x4C) = (roll & 0xF) + 0x20;
            break;
        }
        if (!(actor[0xC] & 1)) {
            *(s16 *)(actor + 0x4E) = -0x20 - ((roll >> 3) & 0xF);
            *(s16 *)(actor + 0x50) = -0x10;
        } else {
            *(s16 *)(actor + 0x4E) = ((roll >> 3) & 0xF) + 0x20;
            *(s16 *)(actor + 0x50) = -0x10;
        }
        work[0xE] = (roll >> 6) & 0xF;
        *(s32 *)(actor + 0x88) = 0x3C48000E;
        *(s32 *)(actor + 0x8C) = 0x2C808080;
        actor[0x96] = Shot07_v2_uv_tbl;
        actor[0x97] = D_8011C21D;
        break;
    }
    *(s16 *)(work + 0xC) = (s8)actor[0xF] + *(s8 *)(actor + 0xD) * 2;
    *(s16 *)(actor + 0x98) = 0x40;
    *(s32 *)(actor + 0xC8) = 0;
    *(s32 *)(actor + 0xC4) = 0;
    *(s32 *)(actor + 0xC0) = 0;
    *(s32 *)(actor + 0xBC) = 0;
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
    *(s16 *)(actor + 0x90) = *(s16 *)(actor + 0x14);
    *(s16 *)(actor + 0x92) = *(s16 *)(actor + 0x16);
    *(s16 *)(actor + 0x94) = *(s16 *)(actor + 0x18);
}

extern void (*Shot07_variant_tbl[])(UpdateActor *, void *);

/* Mode 1: keeps the last position, draws a new random number, runs the variant's motion, then the hit test.
   Goes to mode 2 when bit 0 of the work's first byte is set. */
void Shot07_play(UpdateActor *actor, u8 *work) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    *(s16 *)(work + 2) = rand();
    Shot07_variant_tbl[((u8 *)actor)[3]](actor, work);
    actor->fixed.x = actor->pos.x << 16;
    actor->fixed.y = actor->pos.y << 16;
    actor->fixed.z = actor->pos.z << 16;
    *(s16 *)((u8 *)actor + 0x90) = actor->pos.x;
    *(s16 *)((u8 *)actor + 0x92) = actor->pos.y;
    *(s16 *)((u8 *)actor + 0x94) = actor->pos.z;
    Shot07_hit_add(actor, work);
    if (work[0] & 1) {
        work[0] &= 0xFE;
        actor->routine = 2;
        actor->step = 0;
    }
}

/* Mode 2: leaves a blast (effect 0x80, variant 0x41) where the shot is, then frees the shot. */
void Shot07_burst(UpdateActor *actor) {
    u8 *part;

    switch (actor->step) {
    case 0:
        part = Effect_alloc();
        if (part != NULL) {
            part[0] = 5;
            part[2] = 0x80;
            part[3] = 0x41;
            *(ActorVector *)(part + 0x38) = actor->pos;
            part[0xD] = 0;
        }
        actor->step++;
        break;
    case 1:
        Shot_free(actor);
        break;
    }
}

#include "stage_pair_80111f2c.h"
/* Variant 0: flies straight at its speed and cycles through six pictures, two frames each. */
void Shot07_v0_fly(u8 *actor, u8 *state) {
    extern Pair_80111F2C Shot07_v0_uv_tbl[];

    u8 n;

    *(u16 *)(actor + 0x14) += *(u16 *)(actor + 0x44);
    *(u16 *)(actor + 0x16) += *(u16 *)(actor + 0x46);
    *(u16 *)(actor + 0x18) += *(u16 *)(actor + 0x48);
    n = (state[1] >> 1) % 6;
    actor[0x96] = Shot07_v0_uv_tbl[n].first;
    actor[0x97] = Shot07_v0_uv_tbl[n].second;
    state[1]++;
}

/* Variant 1: flies sideways until its x passes a random point, then for 16 frames slows its x speed and gains
   speed downward. Cycles through six pictures. */
void Shot07_v1_veer(void *arg0, void *arg1) {
    typedef struct { u8 r, g; } Pair_80111FCC;
    typedef struct { u8 pad0, frame; u8 pad2[2]; s16 count, pad6, limit; } Work_80111FCC;
    extern Pair_80111FCC Shot07_v0_uv_tbl[];
    u8 *actor = arg0;
    Work_80111FCC *work = arg1;
    u8 state = actor[9];
    u8 i;

    switch (state) {
    case 0:
        work->limit = (rand() & 7) * 0x84 + 0x3A0;
        if (*(s8 *)(actor + 0xC) == 1) {
            work->limit = -work->limit;
        }
        actor[9]++;
        break;
    case 1:
        if (*(s8 *)(actor + 0xC) == 0) {
            if (*(s16 *)(actor + 0x14) < work->limit) {
                actor[9] = state + 1;
            }
        } else {
            if (*(s16 *)(actor + 0x14) > work->limit) {
                actor[9] = state + 1;
            }
        }
        break;
    case 2:
        if (work->count < 0x10) {
            if (*(s8 *)(actor + 0xC) == 0) {
                *(u16 *)(actor + 0x44) += 1;
            } else {
                *(u16 *)(actor + 0x44) -= 1;
            }
            *(u16 *)(actor + 0x46) += 1;
            work->count++;
        } else {
            actor[9] = state + 1;
        }
        break;
    }
    *(u16 *)(actor + 0x14) += *(u16 *)(actor + 0x44);
    *(u16 *)(actor + 0x16) += *(u16 *)(actor + 0x46);
    *(u16 *)(actor + 0x18) += *(u16 *)(actor + 0x48);
    i = (work->frame >> 1) % 6;
    actor[0x96] = Shot07_v0_uv_tbl[i].r;
    actor[0x97] = Shot07_v0_uv_tbl[i].g;
    work->frame++;
}

typedef struct { s16 x, y, z; } Vec_801121CC;
typedef struct {
    u8 pad0[9];
    u8 state;
    u8 padA[0xA];
    s16 x, y, z;
    u8 pad1A[0x2A];
    s16 speedX, speedY, speedZ, pad4A;
    s16 growX, growY, growZ;
    u8 pad52[0x44];
    u8 u, v;
    u8 pad98[0x34];
    Vec_801121CC *target;
} Actor_801121CC;
typedef struct {
    u8 done, frame;
    u16 random;
    s16 timer;
    u8 pad6[8];
    u8 slow;
    u8 padF;
    s16 gapX, gapY, gapZ;
} Work_801121CC;
/* Variant 2: flies out and slows over 16 frames, bobs for 64, then heads for its target point, faster in the
   last stage. Ends near the target or after 256 frames of that stage. A small random drift is added each
   frame. */
void Shot07_v2_home(void *arg0, void *arg1) {
#define actor ((Actor_801121CC *)arg0)
#define work ((Work_801121CC *)arg1)
#define ABS_801121CC(x) ((x) < 0 ? -(x) : (x))
    extern u8 Shot07_v2_uv_tbl[], D_8011C21D[];
    s32 near;

    work->gapX = actor->target->x - actor->x;
    work->gapY = actor->target->y - actor->y;
    work->gapZ = actor->target->z - actor->z;
    switch (actor->state) {
    case 0:
        if (work->timer < 0x10) {
            actor->speedX = actor->growX / 16 * (0x10 - work->timer);
            actor->speedY = actor->growY / 16 * (0x10 - work->timer);
            actor->speedZ = actor->growZ / 16 * (0x10 - work->timer);
            work->timer++;
        } else {
            work->timer = 0;
            actor->speedX = 0;
            actor->speedY = 0;
            actor->speedZ = 0;
            actor->growX = 0;
            actor->growY = 0;
            actor->growZ = 0;
            actor->state++;
        }
        break;
    case 1:
        if (work->timer < 0x40) {
            switch (work->timer >> 2) {
            case 6:
                actor->growY = -1;
                break;
            case 2:
            case 10:
                actor->growY = 0;
                break;
            case 0:
            case 14:
                actor->growY = 1;
                break;
            }
            work->timer++;
            actor->speedY += actor->growY;
        } else {
            work->timer = 0;
            actor->speedX = 0;
            actor->speedY = 0;
            actor->speedZ = 0;
            actor->growX = 0;
            actor->growY = 0;
            actor->growZ = 0;
            actor->state++;
        }
        break;
    case 2:
        near = work->gapX >> 6;
        if (work->gapX > 0) {
            actor->speedX = near + 4;
        } else {
            actor->speedX = near - 4;
        }
        near = work->gapY >> 6;
        if (work->gapY > 0) {
            actor->speedY = near + 4;
        } else {
            actor->speedY = near - 4;
        }
        near = work->gapZ >> 6;
        if (work->gapZ > 0) {
            actor->speedZ = near + 4;
        } else {
            actor->speedZ = near - 4;
        }
        if (ABS_801121CC(work->gapX) < 0x400 || ABS_801121CC(work->gapY) < 0x400 || ABS_801121CC(work->gapZ) < 0x400) {
            work->timer = 0;
            actor->state++;
        }
        break;
    case 3:
        if (work->slow == 0) {
            near = work->gapX >> 4;
        if (work->gapX > 0) {
            actor->speedX = near + 0xC;
        } else {
            actor->speedX = near - 0xC;
        }
            near = work->gapY >> 4;
        if (work->gapY > 0) {
            actor->speedY = near + 0xC;
        } else {
            actor->speedY = near - 0xC;
        }
            near = work->gapZ >> 4;
        if (work->gapZ > 0) {
            actor->speedZ = near + 0xC;
        } else {
            actor->speedZ = near - 0xC;
        }
        } else {
            near = work->gapX >> 5;
        if (work->gapX > 0) {
            actor->speedX = near + 8;
        } else {
            actor->speedX = near - 8;
        }
            near = work->gapY >> 5;
        if (work->gapY > 0) {
            actor->speedY = near + 8;
        } else {
            actor->speedY = near - 8;
        }
            near = work->gapZ >> 5;
        if (work->gapZ > 0) {
            actor->speedZ = near + 8;
        } else {
            actor->speedZ = near - 8;
        }
        }
        if (work->timer < 0x100) {
            work->timer++;
        } else {
            work->timer = 0;
            work->done |= 1;
        }
        if (ABS_801121CC(work->gapX) < 0x28 && ABS_801121CC(work->gapY) < 0x28 && ABS_801121CC(work->gapZ) < 0x28) {
            work->timer = 0;
            work->done |= 1;
        }
        break;
    }
    actor->x += actor->speedX + ((work->random >> 2) & 3);
    actor->y += actor->speedY + ((work->random >> 4) & 3);
    actor->z += actor->speedZ;
    if (actor->state == 0) {
        actor->u = Shot07_v2_uv_tbl[0];
        actor->v = D_8011C21D[0];
    } else {
        s32 picture = work->frame & 0x1E;

        actor->u = Shot07_v2_uv_tbl[picture];
        actor->v = D_8011C21D[picture];
        work->frame++;
    }
#undef ABS_801121CC
#undef actor
#undef work
}

/* Ends the shot when its hit words show a hit, when variants 0 and 1 pass their end x, or when it meets the
   map. Unless the hit words show a hit, it adds a hit sphere with the shot's attack. */
void Shot07_hit_add(u8 *actor, u8 *work) {
    s32 size;
    s32 kind;

    if (*(s32 *)(actor + 0xBC) & 0xA000000) {
        work[0] |= 1;
    } else {
        size = (*(s8 *)(actor + 0xE) != 0) << 7;
        kind = actor[3];
        if (kind >= 0) {
        if (kind < 2) {
            if ((*(s8 *)(actor + 0xC) == 0 && *(s16 *)(actor + 0x14) < *(s16 *)(work + 0xA)) ||
                (*(s8 *)(actor + 0xC) == 1 && *(s16 *)(actor + 0x14) > *(s16 *)(work + 0xA))) {
                work[0] |= 1;
            }
        }
        }
        Hit_sphere_add(actor + 0x14, 0x40, 0, 0x8000, actor[1], (s32 *)(actor + 0xBC),
                      *(s16 *)(work + 0xC) | 0x4000000, 0, size);
    }
    *(s32 *)(actor + 0xBC) = 0;
    if (Obj_map_hit_check(actor)) {
        work[0] |= 1;
    }
}

M2C_UNK Obj_mover_add(void *);
extern s32 (*Shot2E_mode_tbl[])();

/* Entry of shot kind 0x2E, the stage's copy of the weapon 2 shot: runs the mode, then queues the test
 * against solid objects. */
void Shot2E_main(void *shot) {
    Shot2E_mode_tbl[M2C_FIELD(shot, u8 *, 8)]();
    Obj_mover_add(shot);
}

extern M2C_UNK Player_work;
s32 Shot2E_hit_add(void *arg);
void Shot2E_effect_spawn(void *arg, s32 variant);
void ApplyMatrix(void *, void *, void *);
void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, s32 *);
void Obj_model_set(s32, s32);
extern s8 D_800B56B7, D_800B56B8;
extern u8 Shot2E_body_box[];
void Homing_slot_free(s32);
s32 Weapon_range_get(void *, s32);
s32 Camera_aim_pitch(void);

typedef struct { s16 x, y, z, pad; } Vec16_801128C4;
typedef struct { s32 x, y, z, pad; } Vec32_801128C4;
typedef struct { u16 lo; s16 hi; } Halves_801128C4;

typedef struct {
    u8 flags, x1, kind, opts;
    u8 pad4[2];
    u8 x6;
    u8 pad7;
    u8 routine;
    u8 pad9[2];
    u8 xB;
    u8 padC;
    s8 aim;
    u8 padE[6];
    Vec16_801128C4 pos;
    Vec32_801128C4 fixed;
    Vec16_801128C4 prevPos;
    Vec32_801128C4 prevFixed;
    s16 speedX, speedY, speedZ;
    u8 pad4A[2];
    s16 accelX, accelY, accelZ;
    u8 pad52[0x64 - 0x52];
    u16 yaw, pitch;
    u8 pad68[0x78 - 0x68];
    u8 *x78;
    s16 x7C;
    u8 pad7E[0x8C - 0x7E];
    u8 matrix[0x20];
    s16 drawX, drawY, drawZ;
    u8 padB2[2];
    u32 color;
    u8 padB8[0xC4 - 0xB8];
    s32 xC4, xC8;
} Shot_801128C4;

/* Turns the aim a little off, by a random even number on each of two axes. */
#define SPREAD_801128C4(mask, half) \
    rot.x += ((rand() & (mask)) - (half)) * 2; \
    rot.y += ((rand() & (mask)) - (half)) * 2

/* Mode 0. With bit 0x40 of the variant clear the shot is the player's (aiming pitch; faster from
 * weapon 2's repeat level 3; spread by its special level), else it keeps its own pitch, has a set
 * spread and starts 1.75 frames ahead. Sets the box and the life from the distance level, then the
 * first effect and attack and sound 0x120.
 * The `case 2` beside `default` and the order of the first five statements and of the three stores
 * into `dir` are there for the match. */
void Shot2E_init(Shot_801128C4 *shot) {
    Vec16_801128C4 rot;
    Vec32_801128C4 dir;
    u8 *matrix;

    shot->flags |= 6;
    shot->xC4 = 0;
    shot->xC8 = 0;
    shot->x78 = Shot2E_body_box;
    shot->x6 |= 0x20;
    if (shot->opts & 0x40) {
        rot.x = shot->pitch;
    } else {
        Homing_slot_free(shot->aim);
        rot.x = Camera_aim_pitch();
    }
    rot.y = shot->yaw & 0xFFF;
    rot.z = 0;
    if (shot->opts & 0x40) {
        SPREAD_801128C4(7, 4);
    } else {
        switch (D_800B56B8) {
        case 0:
            SPREAD_801128C4(3, 2);
            break;
        case 1:
            SPREAD_801128C4(7, 4);
            break;
        case 2:
        default:
            SPREAD_801128C4(0xF, 8);
            break;
        }
    }
    matrix = shot->matrix;
    RotMatrixYXZ(&rot, matrix);
    dir.y = 0x1000;
    dir.z = 0x1000;
    dir.x = 0x1000;
    ScaleMatrix(matrix, (s32 *)&dir);
    rot.x = 0;
    rot.y = 0;
    rot.z = -0x1000;
    ApplyMatrix(matrix, &rot, &dir);
    if (!(shot->opts & 0x40) && D_800B56B7 >= 3) {
        shot->speedX = (u32)(dir.x * 15) >> 1;
        shot->speedY = (u32)(dir.y * 15) >> 1;
        shot->speedZ = (u32)(dir.z * 15) >> 1;
    } else {
        shot->speedX = (u32)(dir.x * 25) >> 2;
        shot->speedY = (u32)(dir.y * 25) >> 2;
        shot->speedZ = (u32)(dir.z * 25) >> 2;
    }
    shot->accelX = 0;
    shot->accelY = 0;
    shot->accelZ = 0;
    shot->x7C = 0;
    if (shot->opts & 0x40) {
        shot->fixed.x += shot->speedX * 0x1C0;
        shot->fixed.y += shot->speedY * 0x1C0;
        shot->fixed.z += shot->speedZ * 0x1C0;
    }
    shot->drawX = shot->pos.x = ((Halves_801128C4 *)&shot->fixed.x)->hi;
    shot->drawY = shot->pos.y = ((Halves_801128C4 *)&shot->fixed.y)->hi;
    shot->drawZ = shot->pos.z = ((Halves_801128C4 *)&shot->fixed.z)->hi;
    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    shot->color = 0x02808080;
    shot->kind = 0x82;
    Obj_model_set((s32)shot, 0);
    shot->kind = 0x2E;
    shot->xB = Weapon_range_get(&Player_work, 2);
    shot->routine++;
    Shot2E_effect_spawn(shot, 0);
    Shot2E_hit_add(shot);
    Sound_call2(0x120, (s16 *)&shot->pos);
}
#undef SPREAD_801128C4

s32 Shot_hit_check(void *, s32);
s32 Shot2E_hit_add(void *);
void Shot2E_effect_spawn(void *arg, s32 variant);

/* Mode 1: frees the shot with an effect on a hit or a touch with a solid object. Else counts down the
 * life at 0xB (freed without effect at 0), moves and adds its attack. Variant bit 0x40 means it is
 * from the shot pool and not the player's. */
void Shot2E_play(u8 *shot) {
    u8 life;

    if (Shot_hit_check(shot, 0) || M2C_FIELD(shot, s16 *, 0x7C) != 0) {
        if (shot[3] & 0x40) {
            Shot_free((void *)shot);
        } else {
            Pl_shot_free((void *)shot);
        }
        Shot2E_effect_spawn(shot, 1);
        return;
    }
    M2C_FIELD(shot, ActorFixed *, 0x34) = M2C_FIELD(shot, ActorFixed *, 0x1C);
    M2C_FIELD(shot, ActorVector *, 0x2C) = M2C_FIELD(shot, ActorVector *, 0x14);
    life = shot[0xB];
    shot[0xB] = life + 0xFF;
    if (life != 0) {
        M2C_FIELD(shot, s32 *, 0x1C) += M2C_FIELD(shot, s16 *, 0x44) << 8;
        M2C_FIELD(shot, s32 *, 0x20) += M2C_FIELD(shot, s16 *, 0x46) << 8;
        M2C_FIELD(shot, s32 *, 0x24) += M2C_FIELD(shot, s16 *, 0x48) << 8;
        M2C_FIELD(shot, u16 *, 0xAC) = M2C_FIELD(shot, u16 *, 0x14) = M2C_FIELD(shot, u16 *, 0x1E);
        M2C_FIELD(shot, u16 *, 0xAE) = M2C_FIELD(shot, u16 *, 0x16) = M2C_FIELD(shot, u16 *, 0x22);
        M2C_FIELD(shot, u16 *, 0xB0) = M2C_FIELD(shot, u16 *, 0x18) = M2C_FIELD(shot, u16 *, 0x26);
    } else {
        if (shot[3] & 0x40) {
            Shot_free((void *)shot);
        } else {
            Pl_shot_free((void *)shot);
        }
        return;
    }
    Shot2E_hit_add(shot);
}

extern M2C_UNK Player_work;
extern s8 D_800B5321;
s32 Weapon_attack_get(void *, s32);
void Hit_capsule_add(void *, s32, void *, s32, s32, s32, s32, void *, s32, s32, s32);
typedef struct { s16 x, y, z, pad; } Vec_80126F10;

/* Adds the shot's attack for this frame: a capsule of radius 0x20 from the place to the point as far
 * ahead as the last place is behind, with weapon 2's attack
 * (0x1000 while player byte 0x171 is 0). Variant bit 0x40 uses its own value and
 * mask. */
s32 Shot2E_hit_add(void *arg) {
    Vec_80126F10 ahead;
    s32 attack = Weapon_attack_get(&Player_work, 2);

    ahead.x = *(s16 *)(((u8 *)arg) + 0x14) * 2 - *(u16 *)(((u8 *)arg) + 0x2C);
    ahead.y = *(s16 *)(((u8 *)arg) + 0x16) * 2 - *(u16 *)(((u8 *)arg) + 0x2E);
    ahead.z = *(s16 *)(((u8 *)arg) + 0x18) * 2 - *(u16 *)(((u8 *)arg) + 0x30);
    if (D_800B5321 == 0) {
        attack = 0x1000;
    }
    if (((u8 *)arg)[3] & 0x40) {
        attack = 0x8000005;
        Hit_capsule_add(&ahead, 0x20, ((u8 *)arg) + 0x14, 0x20, 0x200, 0xA000, ((u8 *)arg)[1], ((u8 *)arg) + 0xC4, attack, 0, 0x80);
    } else if (*(s8 *)(((u8 *)arg) + 0xC) != 0) {
        Hit_capsule_add(&ahead, 0x20, ((u8 *)arg) + 0x14, 0x20, 0x200, 0x6000, ((u8 *)arg)[1], ((u8 *)arg) + 0xC4, attack | 0x8000000, 0, 0x80);
    } else {
        Hit_capsule_add(&ahead, 0x20, ((u8 *)arg) + 0x14, 0x20, 0x200, 0x4000, ((u8 *)arg)[1], ((u8 *)arg) + 0xC4, attack | 0x8000000, 0, 0x80);
    }
}

typedef struct {
    u8 state, pad1, kind, variant;
    u8 pad4[0x10];
    s16 x, y, z, pad1A;
    s16 startX, startY, startZ, pad22;
    u8 pad24[0xC];
    s16 childX, childY, childZ, pad36;
    u8 pad38[8];
    s32 angle;
    s16 speedX, speedY, speedZ, pad4A;
    u8 pad4C[0x18];
    s16 heading;
} Actor_80127054;

/* Makes effect 0x85 at the shot with its speed and a side angle (heading plus or minus a quarter turn,
 * or none) chosen by the variant. `variant` passed in is 0 at firing and 1 at a hit. */
void Shot2E_effect_spawn(void *arg, s32 variant) {
#define actor ((Actor_80127054 *)arg)
    Actor_80127054 *child = ((void *(*)(void))Effect_alloc)();

    if (child != NULL) {
        child->state = 1;
        child->kind = 0x85;
        child->startX = actor->x;
        child->startY = actor->y;
        child->startZ = actor->z;
        child->childX = actor->speedX;
        child->childY = actor->speedY;
        child->childZ = actor->speedZ;
        if (actor->variant == 0x40) {
            child->angle = (actor->heading + 0x400) & 0xFFF;
            child->variant = variant + 0x10;
        } else if (actor->variant == 0x41) {
            child->angle = (actor->heading - 0x400) & 0xFFF;
            child->variant = variant + 0x10;
        } else if (actor->variant == 0x42) {
            child->angle = 0xFFFF;
            child->variant = variant + 0x10;
        } else {
            child->angle = (actor->heading + 0x400) & 0xFFF;
            child->variant = variant;
        }
    }
}
#undef actor

/* Runs the routine for the variant byte. */
void Effect14_main(u8 *obj) {
    Effect14_variant_tbl[obj[0x3]](obj);
}

/* Variant 0, the muzzle flash: a sprite that steps through six pictures, drifts, grows and darkens,
   freed after twelve frames. */
void Effect14_flash_run(u8 *actor) {
    extern u8 Effect14_flash_uv_tbl[][2];

    if (actor[8] == 0) {
        *(s32 *)(actor + 0x14) = 0x3D48000E;
        *(s32 *)(actor + 0x18) = 0x2E808080;
        actor[0] |= 2;
        actor[0x22] = Effect14_flash_uv_tbl[0][0];
        actor[0x23] = Effect14_flash_uv_tbl[0][1];
        *(s16 *)(actor + 0x24) = 0x60;
        actor[0xC] = 0;
        actor[0xD] = 0;
        actor[8]++;
    }
    if (*(s8 *)(actor + 0xC) < 0xC) {
        *(s8 *)(actor + 0xD) = (s8)(*(s8 *)(actor + 0xC) >> 1) % 6;
        actor[0x22] = Effect14_flash_uv_tbl[*(s8 *)(actor + 0xD)][0];
        actor[0x23] = Effect14_flash_uv_tbl[*(s8 *)(actor + 0xD)][1];
        *(u16 *)(actor + 0x1E) = (u16)(*(u16 *)(actor + 0x1E) - 6) - (rand() & 7);
        *(u16 *)(actor + 0x20) = (u16)(*(u16 *)(actor + 0x20) + 0xC) + (rand() & 7);
        actor[0xC]++;
        *(u16 *)(actor + 0x24) += 2;
        *(s32 *)(actor + 0x18) += 0xFFF7F7F8;
    } else {
        ((void (*)(void *))Effect_free)(actor);
    }
}

typedef struct {
    u8 kind, x1, life, type;
    u8 pad04[0xD - 4];
    u8 xD;
    u8 pad0E[0x38 - 0xE];
    ActorVector pos;
} Smoke_80113234;

typedef struct {
    u8 pad00[0xE];
    s8 timer;
    u8 pad0F[0x44 - 0xF];
    ActorVector *center;
} Source_80113234;

/* Variant 1: every fifth frame for 41 frames, a blast (effect 0x80) at a random place 0x301 to 0x400 below
   the point it follows and up to 0x1FF to each side. */
void Effect14_blast_below_run(Source_80113234 *source) {
    Smoke_80113234 *blast;
    s16 noise;
    s32 x, z;
    s32 amount;
    s16 y;
    s8 phase;

    phase = source->timer % 5;
    if (phase == 0) {
        blast = (Smoke_80113234 *)Effect_alloc();
        if (blast != NULL) {
            blast->kind = 5;
            blast->life = 0x80;
            blast->type = 0x41;
            blast->xD = 2;
            blast->pos = *source->center;
            noise = rand();
            amount = (noise >> 2) & 0x1FF;
            x = (noise & 1) ? amount : -amount;
            amount = (noise >> 6) & 0x1FF;
            z = ((noise >> 4) & 1) ? amount : -amount;
            blast->pos.x += x;
            amount = z;
            y = blast->pos.y + 0x400;
            blast->pos.y = y - ((noise >> 8) & 0xFF);
            blast->pos.z += amount;
        }
    }
    if (++source->timer == 0x29) {
        Effect_free(source);
    }
}

typedef struct { s16 x, y, z, pad; } Vec_8011338C;

/* Variant 2: every fifth frame for 41 frames, a blast (effect 0x80) at a random place to the -x side
   of the point it follows. */
void Effect14_blast_neg_x_run(u8 *work) {
    s8 phase;
    u8 *blast;
    s16 *pos;
    s16 r;
    s16 dx, dy, dz;

    phase = (s8)work[0xE] % 5;
    if (phase == 0) {
        blast = Effect_alloc();
        if (blast != NULL) {
            blast[0] = 5;
            blast[2] = 0x80;
            blast[3] = 0x41;
            blast[0xD] = 2;
            pos = (s16 *)(blast + 0x38);
            *(Vec_8011338C *)(blast + 0x38) = **(Vec_8011338C **)(work + 0x44);
            r = rand();
            if (r & 1) {
                dx = ((r >> 2) & 0xFF) - 0x300;
            } else {
                dx = -0x300 - ((r >> 2) & 0x1FF);
            }
            if ((r >> 4) & 1) {
                dy = 0x180 - ((r >> 6) & 0xFF);
            } else {
                dy = ((r >> 6) & 0xFF) - 0x180;
            }
            if ((r >> 8) & 1) {
                dz = 0x100 - ((r >> 10) & 0xFF);
            } else {
                dz = ((r >> 10) & 0xFF) - 0x100;
            }
            pos[0] += dx;
            pos[1] += dy;
            pos[2] += dz;
        }
    }
    work[0xE]++;
    if ((s8)work[0xE] == 0x29) {
        Effect_free(work);
    }
}

typedef struct { s16 x, y, z, pad; } Vec_80113528;
typedef struct {
    u8 pad0[0xE];
    s8 timer;
    u8 padF[0x44 - 0xF];
    Vec_80113528 *source;
} Emitter_80113528;
typedef struct {
    u8 active, x1, kind, x3;
    u8 pad4[0xD - 4];
    u8 xD;
    u8 padE[0x38 - 0xE];
    Vec_80113528 pos;
} Piece_80113528;

/* Variant 3: every fifth frame for 41 frames, a blast (effect 0x80) at a random place to the +x side
   of the point it follows. */
void Effect14_blast_pos_x_run(Emitter_80113528 *emitter) {
    Piece_80113528 *blast;
    Vec_80113528 *pos;
    s16 dx, dy, dz;
    s16 r;

    if ((s8)(emitter->timer % 5) == 0) {
        blast = (Piece_80113528 *)Effect_alloc();
        if (blast != NULL) {
            blast->active = 5;
            blast->kind = 0x80;
            blast->x3 = 0x41;
            blast->xD = 2;
            blast->pos = *emitter->source;
            pos = &blast->pos;
            r = rand();
            if (r & 1) {
                dx = 0x300 - ((r >> 2) & 0xFF);
            } else {
                dx = ((r >> 2) & 0x1FF) + 0x300;
            }
            if ((r >> 4) & 1) {
                dy = 0x180 - ((r >> 6) & 0xFF);
            } else {
                dy = ((r >> 6) & 0xFF) - 0x180;
            }
            if ((r >> 8) & 1) {
                dz = 0x100 - ((r >> 10) & 0xFF);
            } else {
                dz = ((r >> 10) & 0xFF) - 0x100;
            }
            pos->x += dx;
            pos->y += dy;
            pos->z += dz;
        }
    }
    if (++emitter->timer == 0x29) {
        Effect_free(emitter);
    }
}

/* Variant 4: every fifth frame for 51 frames, a blast (effect 0x80) at a random place around the
   point it follows, offset toward -z. */
void Effect14_blast_neg_z_run(u8 *actor) {
    u8 *blast;
    s16 r;
    s16 dx, dy;
    s32 offset;

    if ((s8)actor[0xE] % 5 == 0) {
        blast = Effect_alloc();
        if (blast != NULL) {
            blast[0] = 5;
            blast[2] = 0x80;
            blast[3] = 0x41;
            blast[0xD] = 2;
            *(ActorVector *)(blast + 0x38) = **(ActorVector **)(actor + 0x44);
            r = rand();
            offset = (r >> 2) & 0x1FF;
            dx = offset;
            if (!(r & 1)) {
                dx = -offset;
            }
            offset = (r >> 6) & 0x1FF;
            dy = offset;
            if (!((r >> 4) & 1)) {
                dy = -offset;
            }
            *(s16 *)(blast + 0x38) += dx;
            *(s16 *)(blast + 0x3A) += dy;
            *(s16 *)(blast + 0x3C) += ((r >> 8) & 0xFF) - 0x280;
        }
    }
    if ((s8)++actor[0xE] == 0x33) {
        Effect_free(actor);
    }
}

/* Runs the routine for the variant byte. */
void Effect1A_main(u8 *obj) {
    D_8011C288[obj[0x3]](obj);
}

/* Entry: runs the mode routine. */
void func_80113858(u8 *obj) {
    D_8011C290[obj[0x8]](obj);
}

typedef struct { s16 x, y, z, pad; } Vec_80113894;
typedef struct { s32 x, y, z, pad; } Pos_80113894;
typedef struct { s16 m[3][3]; s32 t[3]; } Matrix_80113894;
typedef struct { u8 u, v; } Texture_80113894;
typedef struct { s16 x, z; } Offset_80113894;
typedef struct {
    u8 pad0[6];
    u8 flags, pad7;
    s8 routine, step, x0A, x0B;
    s8 owner, part, x0E, frame;
    u8 pad10[4];
    s32 texture, color;
    s16 x, y, z;
    u8 u, v;
    s16 size, pad26;
    s32 depth;
} Glow_80113894;
typedef struct {
    u8 pad0[0x180];
    Vec_80113894 pos[13];
    Matrix_80113894 matrix[13];
} Owner_80113894;
extern Offset_80113894 D_8011C2A4[];
Owner_80113894 *Obj_work_get(s32);

/* Mode 0 of effect 0x1A variant 0: not yet drawn; takes its place on part 1, 2 or 3 of its owner.
 * The word at 0x28 (0xAA, 0xB4 or 0xBE by part) is also the number of frames mode 1 then waits. */
void Effect1A_v0_init(Glow_80113894 *glow) {
    extern Texture_80113894 D_8011C270[];
    Vec_80113894 offset;
    Vec_80113894 base;
    Pos_80113894 world;
    Matrix_80113894 matrix;
    Owner_80113894 *owner;

    glow->routine = 1;
    glow->step = 0;
    glow->x0A = 0;
    glow->x0B = 0;
    glow->x0E = 2;
    glow->frame = 0;
    glow->flags |= 0x20;
    glow->color = 0x2E404040;
    glow->texture = 0x3D080029;
    glow->u = D_8011C270[glow->frame].u;
    glow->v = D_8011C270[glow->frame].v;
    glow->size = 0x30;
    owner = Obj_work_get(glow->owner);
    matrix = owner->matrix[glow->part];
    offset.x = D_8011C2A4[glow->part - 1].x;
    offset.y = 0;
    offset.z = D_8011C2A4[glow->part - 1].z;
    ApplyMatrix(&matrix, &offset, &world);
    base = owner->pos[glow->part];
    world.x += base.x;
    world.y += base.y;
    world.z += base.z;
    glow->x = world.x;
    glow->y = world.y;
    glow->z = world.z;
    glow->depth = glow->part * 10 + 0xA0;
}

/* Mode 1 of variant 0: counts down the word at 0x28, then goes to mode 2 with a count of 4. */
void Effect1A_v0_wait(void *effect) {
    s32 timer;

    timer = M2C_FIELD(effect, s32 *, 0x28) - 1;
    M2C_FIELD(effect, s32 *, 0x28) = timer;
    if (timer == 0) {
        M2C_FIELD(effect, s8 *, 8) = 2;
        M2C_FIELD(effect, s32 *, 0x28) = 4;
    }
}

/* Mode 2 of variant 0: flashes the screen, weaker each of 4 frames, then shows the effect in mode 3. */
void Effect1A_v0_flash(u8 *effect) {
    void Effect1A_flash_draw();

    Effect1A_flash_draw(effect[0x28]);
    if (--*(s32 *)(effect + 0x28) == 0) {
        effect[8] = 3;
        effect[0] |= 2;
    }
}

/* Mode 3 of variant 0: every other frame takes the next picture of the sprite sheet (the colour becomes
 * 0x80 grey at picture 2). At picture 0xB it goes to mode 4. */
void Effect1A_v0_anim(void *arg0) {
    typedef struct { u8 u, v; } Uv_80113AF4;
    extern Uv_80113AF4 D_8011C270[];
    u8 *effect = arg0;

    if (--*(s8 *)(effect + 0xE) == 0) {
        effect[0xE] = 2;
        effect[0xF]++;
        effect[0x22] = D_8011C270[*(s8 *)(effect + 0xF)].u;
        effect[0x23] = D_8011C270[*(s8 *)(effect + 0xF)].v;
        if (*(s8 *)(effect + 0xF) == 2) {
            *(s32 *)(effect + 0x18) = 0x2E808080;
        }
        *(s32 *)(effect + 0x14) = 0x3D480009;
    }
    ++*(u16 *)(effect + 0x24);
    if (*(s8 *)(effect + 0xF) == 0xB) {
        effect[8] = 4;
    }
}

/* Mode 4 of variant 0: frees the effect when the count in byte 0xE runs out. */
void Effect1A_v0_free(void *effect) {
    u8 timer;

    timer = M2C_FIELD(effect, u8 *, 0xE) - 1;
    M2C_FIELD(effect, u8 *, 0xE) = timer;
    if ((timer << 0x18) == 0) {
        Effect_free(effect);
    }
}

/* Entry: runs the mode routine. */
void func_80113BE0(u8 *obj) {
    D_8011C2B0[obj[0x8]](obj);
}

/* Mode 0 of effect 0x1A variant 1: the number it was spawned with (byte 0xD) moves to byte 0xB, and byte
 * 0xD becomes a wait of 6 frames a number plus 8. */
void Effect1A_v1_init(u8 *effect) {
    s32 number;
    s32 word;

    number = 0x2EC0C0C0;
    *(s32 *)(effect + 0x18) = number;
    number = effect[0xD];
    word = 0x3D08002E;
    *(s32 *)(effect + 0x14) = word;
    word = *(s8 *)(effect + 0xD);
    effect[8] = 1;
    effect[0xE] = 0x10;
    effect[0x22] = 0xE0;
    effect[9] = 0;
    effect[0xA] = 0;
    effect[0xF] = 0;
    effect[0x23] = 0x60;
    effect[0xB] = number;
    effect[0xD] = word * 6 + 8;
}

/* Mode 1 of variant 1: when the wait is over, places itself at a random point around its owner (farther in
 * shot 7 of the scene) and picks the two angles of each of its 12 sprites. Every odd-numbered one plays
 * sound 0xA4 or 0xA5; an even one plays 0xA4 one time in 16. */
void Effect1A_v1_wait(u8 *effect) {
    typedef struct { u8 turn, length; } Streak_80113C84;
    Streak_80113C84 *ray = (Streak_80113C84 *)(effect + 0x28);
    s32 around;
    s32 elevation;
    s16 radius;
    s16 lift;
    u8 *owner;
    u32 i;
    extern u8 Scene_shot;

    effect[0xD]--;
    if (*(s8 *)(effect + 0xD) == 0) {
        effect[8] = 2;
        effect[0] |= 2;
        switch (Scene_shot) {
        case 5:
        default:
            around = ((rand() & 0xF) + 0x10) << 6;
            elevation = ((rand() & 7) + 0xD) << 7;
            lift = (rsin(elevation) * 75) >> 8;
            radius = (rcos(elevation) * 75) >> 8;
            *(s16 *)(effect + 0x24) = 0x32;
            break;
        case 7:
            around = (rand() & 0x1F) << 6;
            elevation = ((rand() & 7) + 0xC) << 7;
            lift = (rsin(elevation) * 25) >> 6;
            radius = (rcos(elevation) * 25) >> 6;
            *(s16 *)(effect + 0x24) = 0x64;
            break;
        }
        owner = (u8 *)((s32 (*)(s32))Obj_work_get)(*(s8 *)(effect + 0xC));
        *(s16 *)(effect + 0x1C) = *(u16 *)(owner + 0x14) + ((rcos(around) * radius) >> 12);
        *(s16 *)(effect + 0x20) = *(u16 *)(owner + 0x18) + ((rsin(around) * radius) >> 12);
        *(s16 *)(effect + 0x1E) = *(u16 *)(owner + 0x16) + lift;
        for (i = 0; i < 12; i++) {
            ray[i].turn = rand() & 0x1F;
            ray[i].length = (rand() & 7) + 0xC;
        }
        if (effect[0xB] & 1) {
            if (rand() & 1) {
                ((void (*)(s32, s32, s32))Sound_call)(0xA4, 0, 0);
            } else {
                ((void (*)(s32, s32, s32))Sound_call)(0xA5, 0, 0);
            }
        } else if (!(rand() & 0xF)) {
            ((void (*)(s32, s32, s32))Sound_call)(0xA4, 0, 0);
        }
    }
}

void Effect1A_v1_sphere_draw(void *);

/* Mode 2 of variant 1: drifts 10 a frame along x while its own sprite fades out over 16 frames and the
 * 12 sprites around it grow and brighten. Then hides its own sprite and goes to mode 3. */
void Effect1A_v1_grow(u8 *effect) {
    s32 grey;

    *(u16 *)(effect + 0x1C) += rcos(0) * 10 >> 12;
    *(u16 *)(effect + 0x20) += rsin(0) * 10 >> 12;
    (*(s8 *)(effect + 0xE))--;
    grey = *(s8 *)(effect + 0xE) * 12;
    *(s32 *)(effect + 0x18) = 0x2E000000 + (grey << 16) + (grey << 8) + grey;
    *(u16 *)(effect + 0x24) += 8;
    effect[0xD]++;
    effect[0xF]++;
    Effect1A_v1_sphere_draw(effect);
    if (*(s8 *)(effect + 0xE) == 0) {
        effect[8] = 3;
        effect[0] &= 0xFD;
    }
}

void Effect1A_v1_sphere_draw();

/* Mode 3 of variant 1: keeps drifting and growing the 12 sprites while they fade out, then frees itself. */
void Effect1A_v1_fade(u8 *effect) {
    *(s16 *)(effect + 0x1C) += (rcos(0) * 10) >> 12;
    *(s16 *)(effect + 0x20) += (rsin(0) * 10) >> 12;
    effect[0xD]++;
    effect[0xF]--;
    Effect1A_v1_sphere_draw(effect);
    if (*(s8 *)(effect + 0xF) == 0) {
        Effect_free(effect);
    }
}

typedef struct { s16 x, y, z, pad; } Vec_80114060;
typedef struct { u8 angle, tilt; } Ray_80114060;
typedef struct {
    u8 pad0[0xD];
    s8 size;
    u8 padE;
    s8 bright;
    u8 pad10[0x1C - 0x10];
    Vec_80114060 pos;
    u8 pad24[0x28 - 0x24];
    Ray_80114060 rays[12];
} Burst_80114060;

typedef struct { u8 mode; } Mode_80114060;

/* Draws 12 glowing 32-pixel sprites on a sphere around the effect, one at each of its pairs of angles.
 * Byte 0xD sets the radius and the sprite size (bigger sprites in shot 7) and byte 0xF the grey level. */
void Effect1A_v1_sphere_draw(void *arg) {
    Burst_80114060 *burst = arg;
    Vec_80114060 pos;
    Ray_80114060 *rays = burst->rays;
    Ray_80114060 *ray;
    u8 i = 0;
    u8 color = burst->bright * 6;
    u8 u = 0x40;
    u8 v = 0;
    s32 radius = burst->size * 2 + 0x64;
    s16 tilt, angle, flat, rise;
    s32 *prim;
    s32 high, low, row;

    do {
        ray = (Ray_80114060 *)(i * 2 + (s32)rays);
        tilt = ray->tilt << 7;
        rise = rsin(tilt) * radius >> 12;
        flat = rcos(tilt) * radius >> 12;
        angle = ray->angle << 7;
        pos.x = burst->pos.x + (rcos(angle) * flat >> 12);
        pos.z = burst->pos.z + (rsin(angle) * flat >> 12);
        pos.y = burst->pos.y + rise;
        prim = Sprite_queue_alloc();
        row = v << 8;
        high = color << 16;
        low = (color << 8) | 0x2E000000;
        prim[1] = high | low | color;
        prim[2] = *(s32 *)&pos.x;
        prim[4] = *(s32 *)&pos.z;
        /* Corners of a 32-pixel square of the texture, with its palette and page. */
        prim[3] = row | 0x3D480000 | u;
        prim[5] = row | 0x4E0000 | (u + 0x1F);
        prim[7] = ((v + 0x1F) << 8) | u;
        prim[9] = ((v + 0x1F) << 8) | (u + 0x1F);
        switch (((Mode_80114060 *)&Scene_shot)->mode) {
        case 5:
        default:
            prim[6] = burst->size + 0x50;
            break;
        case 7:
            prim[6] = burst->size + 0x82;
            break;
        }
        prim[8] = 0;
        i++;
    } while (i < 12);
}

#include "stage_flash_prim.h"
extern u8 *Draw_buf_now;

/* Lightens the whole screen with a see-through grey tile, `shade` times 32 bright. */
void Effect1A_flash_draw(s32 shade) {
    FlashTile *tile;
    u8 *packet;
    u8 *mode;

    tile = *(FlashTile **)0x1F800070;
    ((u8 *)tile)[3] = 3;
    tile->code = 0x60;
    tile->w = 0x140;
    tile->y0 = 0;
    tile->x0 = 0;
    tile->h = 0xF0;
    shade &= 0xFF;
    shade <<= 5;
    tile->r0 = shade;
    tile->g0 = shade;
    tile->b0 = shade;
    tile->code |= 2;
    packet = *(u8 **)0x1F800070;
    mode = packet + 0x28;
    *(u8 **)0x1F800070 = mode;
    SetDrawMode(mode, 0, 0, 0x2F, 0);
    *(u8 **)0x1F800070 += 0x28;
    ((PrimLink *)tile)->addr = ((PrimLink *)(Draw_buf_now + 0x74))->addr;
    ((PrimLink *)(Draw_buf_now + 0x74))->addr = (u32)tile;
    ((PrimLink *)(packet + 0x28))->addr = ((PrimLink *)(Draw_buf_now + 0x74))->addr;
    ((PrimLink *)(Draw_buf_now + 0x74))->addr = (u32)mode;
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

extern s8 Game_stage_no;
extern s32 Eve_work06_model_id_tbl[];
void *Eve_work_alloc(void);
s32 Model_find(s32 id);

/* Starts five overlay pieces and then closes this event. Each piece gets
 * its picture from a table of five; a second set of five is used on every
 * stage variant except number 2. Pieces inherit this event's hidden flag. */
/* Spawns five event works of kind 6, variants 0 to 4, each with a model looked up from a list of ten ids
   (the second five when the stage number is not 2) and with this work's 0x20 flag, then closes itself.
   Old-style definition: the caller in this file passes its own argument straight through and is recorded
   as calling this with none. */
M2C_UNK Eve_work06_pieces_spawn(work)
    u8 *work;
{
    u8 *piece;
    s32 i;
    s32 first;

    first = (Game_stage_no != 2) ? 5 : 0;
    for (i = 0; i < 5; i++) {
        piece = Eve_work_alloc();
        if (piece != NULL) {
            piece[0] = 1;
            piece[2] = 6;
            piece[3] = i;
            piece[0xD] = 0;
            piece[0xC] = 0;
            piece[0xF] = 1;
            *(s32 *)(piece + 0x1C) = Model_find(Eve_work06_model_id_tbl[i + first]);
            if (work[6] & 0x20) {
                piece[6] |= 0x20;
            }
        }
    }
    Close_EVE_WORK(work);
}

void Model_quads_get(s32 *out, s32 id, s32 arg2, s32 count);
void Quad_uv_get(u8 *out, s32 table, s32 index);
void Quad_uv_set(s32 table, s32 index, s32 *src);

/* Variant 0: moves the texture u of quad list entry 4 through four 64-wide columns, 8 frames each. */
void Eve_work06_uv0_play(u8 *work) {
    u8 corner[8];
    s32 model[4];
    s32 offset;

    Model_quads_get(model, *(s32 *)(work + 0x1C), 0, 4);
    Quad_uv_get(corner, model[2], 0);
    offset = (++work[0xC] & 0x18) << 3;
    corner[0] = offset + 6;
    corner[2] = offset + 1;
    corner[4] = offset + 0x3D;
    corner[6] = offset + 0x3F;
    Quad_uv_set(model[2], 0, (s32 *)corner);
}

typedef struct {
    u8 frame; /* which 48-wide cell of the texture strip to show */
    u8 hold;  /* frames to stay on it */
} StripStep;

extern StripStep D_8011C5B8[];

void Model_quads_get(s32 *out, s32 id, s32 arg2, s32 count);
void Quad_uv_get(u8 *out, s32 table, s32 index);
void Quad_uv_set(s32 table, s32 index, s32 *src);

/* Variant 1: runs a 14-step strip of {cell, hold} and sets the left and right u of the first quad of list
   entry 4 to the 48-wide cell. */
void Eve_work06_uv1_play(s8 *work) {
    u8 uv[8];
    s32 info[4];
    s32 left;

    Model_quads_get(info, *(s32 *)(work + 0x1C), 0, 4);
    Quad_uv_get(uv, info[2], 0);
    work[0xC]++;
    if (work[0xC] == D_8011C5B8[work[0xD]].hold) {
        work[0xD]++;
        work[0xC] = 0;
        if (work[0xD] == 0xE) {
            work[0xD] = 0;
        }
    }
    left = D_8011C5B8[work[0xD]].frame * 0x30;
    uv[0] = left + 1;
    uv[2] = left + 0x2E;
    uv[4] = left + 1;
    uv[6] = left + 0x2E;
    Quad_uv_set(info[2], 0, (s32 *)uv);
}

/* Hold times of the 5-step strip: the second byte of each two-byte step,
 * stored straight after the 14 steps of the first strip. */
extern u8 D_8011C5D5[];

/* Variant 2: a 5-step strip on list entry 5, drawn mirrored. It takes the hold from its own table but the
   cell from the 14-step table of variant 1, which looks like a slip in the original game. */
void Eve_work06_uv2_play(s8 *work) {
    u8 uv[8];
    s32 info[4];
    s32 left;

    Model_quads_get(info, *(s32 *)(work + 0x1C), 0, 5);
    Quad_uv_get(uv, info[2], 0);
    work[0xC]++;
    if (work[0xC] == D_8011C5D5[work[0xD] * 2]) {
        work[0xD]++;
        work[0xC] = 0;
        if (work[0xD] == 5) {
            work[0xD] = 0;
        }
    }
    left = D_8011C5B8[work[0xD]].frame * 0x30;
    uv[0] = left + 0x2E;
    uv[2] = left + 0x2E;
    uv[4] = left + 1;
    uv[6] = left + 1;
    Quad_uv_set(info[2], 0, (s32 *)uv);
}

/* Variant 3: a 9-step strip on list entry 6. Like variant 2 it takes the hold from its own table but the
   cell from the 14-step table of variant 1. */
void Eve_work06_uv3_play(s8 *work) {
    extern u8 D_8011C5E1[];
    u8 uv[8];
    s32 info[4];
    s16 left;
    s16 right;

    Model_quads_get(info, *(s32 *)(work + 0x1C), 0, 6);
    Quad_uv_get(uv, info[2], 0);
    work[0xC]++;
    if (work[0xC] == D_8011C5E1[work[0xD] * 2]) {
        work[0xD]++;
        work[0xC] = 0;
        if (work[0xD] == 9) {
            work[0xD] = 0;
        }
    }
    uv[0] = left = D_8011C5B8[work[0xD]].frame * 0x30;
 uv[2] = right = left + 0x2F;
 uv[4] = left;
 uv[6] = right;
    Quad_uv_set(info[2], 0, (s32 *)uv);
}

extern u8 D_8011C5F4[];
extern u8 D_8011C5F5[];

/* Variant 4: a 12-step animation. The cell picks a 40x40 square in a sheet 6 wide; rewrites the texture
   corners of the first two quads of list entry 7. */
void Eve_work06_uv4_play(u8 *work) {
    s32 out[4];
    u8 uv[8];
    u8 cell;
    u8 col;
    u8 row;
    s32 x;
    s32 y;

    if ((s8)++work[0xC] == D_8011C5F5[*(s8 *)&work[0xD] * 2]) {
        work[0xD] = *(s8 *)&work[0xD] + 1;
        work[0xC] = 0;
        if (*(s8 *)&work[0xD] == 0xC) {
            work[0xD] = 0;
        }
    }
    cell = D_8011C5F4[*(s8 *)&work[0xD] * 2];
    col = cell % 6;
    row = cell / 6;
    x = col * 40;
    y = row * 40;
    Model_quads_get(out, *(s32 *)(work + 0x1C), 0, 7);
    Quad_uv_get(uv, out[2], 0);
    uv[0] = x + 0x23;
    uv[2] = x + 0x26;
    uv[4] = x + 4;
    uv[6] = x + 1;
    uv[1] = y + 0x54;
    uv[3] = y + 0x67;
    uv[5] = y + 0x54;
    uv[7] = y + 0x67;
    Quad_uv_set(out[2], 0, (s32 *)uv);
    Quad_uv_get(uv, out[2], 1);
    uv[0] = x + 0x20;
    uv[2] = x + 0x23;
    uv[4] = x + 7;
    uv[6] = x + 4;
    uv[1] = y + 0x41;
    uv[3] = y + 0x54;
    uv[5] = y + 0x41;
    uv[7] = y + 0x54;
    Quad_uv_set(out[2], 1, (s32 *)uv);
}

/* Does nothing. */
void func_80114D30(void) {
}

M2C_UNK Eve_work06_pieces_spawn();
extern s32 (*Eve_work06_variant_tbl[])();

/* Entry of event work kind 0x06: while byte 0xF is 0 it spawns five copies of itself and closes; a copy
   (0xF is 1) animates a texture by its variant (byte 3). */
void Eve_work06_main(void *work) {
    if (M2C_FIELD(work, s8 *, 0xF) == 0) {
        Eve_work06_pieces_spawn();
        return;
    }
    Eve_work06_variant_tbl[M2C_FIELD(work, u8 *, 3)]();
}

/* Entry: runs the mode routine. */
void Eve_work0A_main(u8 *obj) {
    Eve_work0A_mode_tbl[obj[0x8]](obj);
}

extern u16 Game_stage_vars;
extern u8 Sce_area_step;
extern void (*D_8011C630[])();

/* Start of the event work that runs one of the three parts of a fight, picked by the area's step (1 to 3;
 * it closes otherwise). Waits for the scene to end, then runs that part's start-up each frame. */
void Eve_work0A_init(u8 *work) {
    if (work[9] == 0) {
        if (Scene_work[0] != 0) {
            return;
        }
        Game_stage_vars = 0;
        work[6] |= 0x20;
        switch (Sce_area_step) {
        case 1:
            work[3] = 0;
            break;
        case 2:
            work[3] = 1;
            break;
        case 3:
            work[3] = 2;
            break;
        default:
            work[8] = 3;
            return;
        }
        *(s32 *)(work + 0x1C) = 0;
        work[0xA] = 0;
        work[0xB] = 0;
        work[9]++;
    }
    D_8011C630[work[3]](work);
}

/* Runs the routine for the variant byte. */
void Eve_work0A_mode1(u8 *obj) {
    D_8011C63C[obj[0x3]](obj);
}

M2C_UNK MojiTaskExec2(M2C_UNK, M2C_UNK);
M2C_UNK Pl00_shot_enable_off(M2C_UNK *);
M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Sound_voice_off(M2C_UNK);
M2C_UNK Cd_xa_control(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Sound_fade_request(M2C_UNK);
M2C_UNK Moji_task_kill(M2C_UNK);
extern s8 D_800B5325;
extern s8 D_800B55F9;
extern s8 D_800C1B11;
extern s8 Game_work;
extern s32 Moji_flag;
extern M2C_UNK Player_work;

/* The fight is lost (the stage's life counter ran out): stops the player's fire and the sound, shows
 * message 0x10 and, when it is over, sets game routine 0xA (game over). */
void Eve_work0A_game_over(void *work) {
    u8 step;

    step = M2C_FIELD(work, u8 *, 9);
    switch (step) {                              /* irregular */
    case 0:
        Pl00_shot_enable_off(&Player_work);
        D_800B55F9 = 1;
        D_800B5325 = 0;
        Sound_fade_request(0x10);
        if (Moji_flag & 0x08000000) {
            Moji_task_kill(0);
            Cd_xa_control(0, 1, 0);
        }
        MojiTaskExec2(0, 0x10);
        M2C_FIELD(work, u8 *, 9) = (u8) (M2C_FIELD(work, u8 *, 9) + 1);
        return;
    case 1:
        if (!(Moji_flag & 0x08000000)) {
            Sound_call(0x182, 0, 0);
            Sound_voice_off(0x10);
            Game_work = 0xA;
            D_800C1B11 = 0;
            M2C_FIELD(work, s8 *, 8) = 3;
            M2C_FIELD(work, u8 *, 9) = 0U;
            M2C_FIELD(work, s8 *, 0xA) = 0;
            M2C_FIELD(work, s8 *, 0xB) = 0;
        }
        return;
    }
}

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - event step */
} EVE_WORK;
/* Closes the event work. */
void Eve_work0A_mode3(EVE_WORK *work) {
    Close_EVE_WORK(work);
}

#include "stage_setup_80115034.h"
/* Start-up of variant 0: makes the fight's objects, puts the player on the first of them, waits until control
 * can be taken, then gives it back under a scripted pad and sets mode 1. */
void Eve_work0A_v0_init(u8 *work) {
    extern s8 Player_mode, Player_action, D_800B5224, D_800B5226;
    extern u8 Player_status_flag;
    extern s32 D_800B5270;
    extern s32 Player_pos_fixed;
    extern s32 D_800B51D0;
    extern s32 D_800B51D4;
    extern Vec16_80115034 D_800B51DC;
    extern Vec32_80115034 D_800B51E4;
    extern s16 D_800B5204;
    extern s16 Player_heading;
    extern s16 D_800B5208;
    extern Vec16_80115034 D_800B520C;
    extern s16 Pad_script_held;
    extern s32 D_80122B48;
    s32 Pl_control_take_try(void *);
    void Eve_work0A_setup();
    u8 *player = (u8 *)&Player_work;
    s32 ship;

    switch (work[0xA]) {
    case 0:
        Eve_work0A_setup(work);
        Player_pos_y = -0x5C1;
        Player_pos_z = -0x100;
        D_800B51D0 = 0xFA3F0000;
        D_800B51D4 = 0xFF000000;
        ((Vec16_80115034 *)&Player_pos)->x = 0;
        Player_pos_fixed = 0;
        D_800B5208 = 0;
        D_800B5204 = 0;
        Player_heading = 0x800;
        player[0] |= 3;
        Player_status_flag |= 0x40;
        do {
            D_800B51DC = *(Vec16_80115034 *)(&Player_pos_y - 1);
            D_800B51E4 = *(Vec32_80115034 *)&Player_pos_fixed;
            D_800B520C = *(Vec16_80115034 *)&D_800B5204;
        } while (0);
        ship = D_80122B48;
        D_800B5226 = 1;
        D_800B5224 = 0;
        D_800B5270 = ship;
        work[0xA]++;
        break;
    case 1:
        if (Pl_control_take_try(player) != 0) {
            Player_mode = 3;
            Player_action = 0;
            work[0xA]++;
        }
        break;
    case 2:
        Player_action++;
        work[0xA]++;
        break;
    case 3:
        Pad_script_held = 0;
        Player_status_flag = (Player_status_flag & 0xBF) | 0x20;
        work[8] = 1;
        work[9] = 0;
        work[0xA] = 0;
        work[0xB] = 0;
        break;
    }
}

/* Start-up of variants 1 and 2: makes the fight's objects, puts the player on the first of them (the object
 * the player stands on) and goes straight to mode 1. */
void Eve_work0A_v1_init(void *arg0) {
    typedef struct { s16 x, y, z, pad; } Short_80115274;
    typedef struct { s32 x, y, z, pad; } Long_80115274;
    typedef struct {
        u8 flags, pad1[0x14 - 1];
        Short_80115274 pos;
        Long_80115274 posFixed;
        Short_80115274 savedPos;
        Long_80115274 savedPosFixed;
        u8 pad30[0x10];
        Short_80115274 rot;
        Short_80115274 savedRot;
        u8 pad50[0x10];
        u8 airborne, pad61, ridden;
        u8 pad63[0xAC - 0x63];
        s32 carrier;
    } Place_80115274;
    void Eve_work0A_setup();
    extern s32 D_80122B48;
    u8 *work = arg0;

    Eve_work0A_setup(work);
#define pl ((Place_80115274 *)&Player_work)
    pl->pos.x = 0;
    pl->pos.y = -0x5C1;
    pl->pos.z = -0x100;
    pl->posFixed.x = 0;
    pl->posFixed.y = 0xFA3F0000;
    pl->posFixed.z = 0xFF000000;
    pl->rot.z = 0;
    pl->rot.x = 0;
    pl->rot.y = 0x800;
    pl->flags |= 3;
    pl->savedPos = pl->pos;
    pl->savedPosFixed = pl->posFixed;
    pl->savedRot = pl->rot;
    pl->ridden = 1;
    pl->airborne = 0;
    pl->carrier = D_80122B48;
#undef pl
    work[8] = 1;
    work[9] = 0;
    work[0xA] = 0;
    work[0xB] = 0;
}

/* Start-up of variant 2, the same code as variant 1's: makes the fight's objects, puts the player on the
 * first of them (the object the player stands on) and goes straight to mode 1. The names camera, eye and target
 * below are wrong: the record is the player's. */
void Eve_work0A_v2_init(void *arg0) {
    typedef struct { s16 x, y, z, pad; } Short_80115274;
    typedef struct { s32 x, y, z, pad; } Long_80115274;
    typedef struct {
        u8 flags, pad1[0x14 - 1];
        Short_80115274 eye;
        Long_80115274 target;
        Short_80115274 savedEye;
        Long_80115274 savedTarget;
        u8 pad30[0x10];
        Short_80115274 turn;
        Short_80115274 savedTurn;
        u8 pad50[0x10];
        u8 mode, pad61, active;
        u8 pad63[0xAC - 0x63];
        s32 source;
    } Camera_80115274;
    void Eve_work0A_setup();
    extern s32 D_80122B48;
    u8 *actor = arg0;

    Eve_work0A_setup(actor);
#define camera ((Camera_80115274 *)&Player_work)
    camera->eye.x = 0;
    camera->eye.y = -0x5C1;
    camera->eye.z = -0x100;
    camera->target.x = 0;
    camera->target.y = 0xFA3F0000;
    camera->target.z = 0xFF000000;
    camera->turn.z = 0;
    camera->turn.x = 0;
    camera->turn.y = 0x800;
    camera->flags |= 3;
    camera->savedEye = camera->eye;
    camera->savedTarget = camera->target;
    camera->savedTurn = camera->turn;
    camera->active = 1;
    camera->mode = 0;
    camera->source = D_80122B48;
#undef camera
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
}

RODATA_FILE(12);
typedef struct {
    u8 pad00[8];
    u8 state;
    u8 step;
    u8 phase;
    u8 count;
    s8 choice;
    s8 lastChoice;
    u8 page;
    u8 delay;
    u8 pad10[0xC];
    s32 timer;
} Menu_8011552C;

typedef struct {
    u8 flags;
    u8 pad01[7];
    u8 state;
    u8 step;
    u8 pad0A[0x6C];
    u8 locked;
    u8 pad77[0x46];
    u8 modes;
} Player_8011552C;

/* Mode 1 of variant 0, the fight with five actors: intro, then each frame watches the life counter and, when
 * another of the five goes down (bits of byte 0xC), regroups the rest. With all down and life left, waits
 * 120 frames, fades out, ends the fight and sets story flag 0x605. */
void Eve_work0A_v0_play(void *arg) {
    extern s16 Screen_fade_state;
    void Sce_flag_on();
    M2C_UNK Screen_fade_start(M2C_UNK);
    s32 Pl_control_take_try(void *);
    void Eve_work0A_squad_spawn(void *);
    void Eve_work0A_life_watch(u8 *);
    s32 Stage_damage_stop_try(void);
    void Hud_stage_gauge_off();
    void Eve_work0A_opening_run();
    s32 Eve_work0A_squad_regroup();
    Menu_8011552C *work = arg;
    Player_8011552C *player = (Player_8011552C *)&Player_work;

    switch (work->step) {
    case 0:
        Screen_fade_start(1);
        Sound_call(0x181, 0, 0);
        Eve_work0A_squad_spawn(work);
        work->lastChoice = 0;
        work->choice = 0;
        work->step++;
        break;
    case 1:
        if (Screen_fade_state == 0) {
            work->page = 0;
            work->delay = 5;
            work->timer = 0;
            work->phase = 0;
            work->count = 0;
            work->step++;
        }
        break;
    case 2:
        Eve_work0A_opening_run(work);
        break;
    case 3:
        Eve_work0A_life_watch((u8 *)work);
        if (work->choice != work->lastChoice && Eve_work0A_squad_regroup(work)) {
            if (Stage_damage_stop_try()) {
                work->step++;
            } else {
                work->state = 2;
                work->step = 0;
                work->phase = 0;
            }
        }
        work->lastChoice = work->choice;
        break;
    case 4:
        if (++work->timer == 0x78) {
            player->modes |= 0x40;
            work->step++;
        }
        break;
    case 5:
        Sound_fade_request(0x10);
        Screen_fade_start(9);
        Sound_call(0x182, 0, 0);
        Sound_call(0x184, 0, 0);
        work->step++;
        break;
    case 6:
        if (Screen_fade_state == 0 && Sound_fade_bits == 0 && Pl_control_take_try(player)) {
            player->state = 3;
            player->step = 0;
            work->step++;
        }
        break;
    case 7:
        if (*(s32 *)&Moji_flag & 0x800000) {
            Moji_task_kill(4);
            Cd_xa_control(0, 1, 0);
        }
        Hud_stage_gauge_off();
        player->locked = 0;
        player->flags &= 0xFE;
        ((void (*)(s32))Sce_flag_on)(0x605);
        work->state = 3;
        work->step = 0;
        work->phase = 0;
        work->count = 0;
        break;
    }
}

/* Mode 1 of variant 1, the fight with a big actor: intro fade and message 5, then watches the life counter until
 * byte 0xC of the big actor reads 1. If life is left, message 3, fade out, end the fight and set flag 0x606. */
void Eve_work0A_v1_play(u8 *work) {
    extern s16 Screen_fade_state;
    extern u8 *D_80122B50;
    void Sce_flag_on();
    void Eve_work0A_life_watch();
    s32 Stage_damage_stop_try();
    s32 Pl_control_take_try();
    M2C_UNK Screen_fade_start();
    void Game_logo_kill();
    void Hud_bar_free();
    void Hud_stage_gauge_off();
    u8 *player = (u8 *)&Player_work;

    switch (work[9]) {
    case 0:
        Sound_call(0x13, 0, 0);
        Sound_call(0x181, 0, 0);
        Sound_call(0x183, 0, 0);
        ((void (*)())Screen_fade_start)(1);
        *(s32 *)(work + 0x1C) = 0;
        work[9]++;
        break;
    case 1:
        if (Screen_fade_state == 0) {
            player[0xBD] &= 0xBF;
            MojiTaskExec2(4, 5);
            work[0xB] = 0;
            work[9]++;
        }
        break;
    case 2:
        Eve_work0A_life_watch(work);
        if (*(s8 *)(D_80122B50 + 0xC) == 1) {
            if (Stage_damage_stop_try() == 0) {
                work[8] = 2;
                work[9] = 0;
                work[0xA] = 0;
            } else {
                work[9]++;
            }
        }
        break;
    case 3:
        if (*(s32 *)(work + 0x1C) == 0) {
            MojiTaskExec2(0, 3);
            Sound_fade_request(0x10);
        } else if (*(s32 *)(work + 0x1C) == 0x78) {
            player[0xBD] |= 0x40;
            work[9]++;
        }
        (*(s32 *)(work + 0x1C))++;
        break;
    case 4:
        ((void (*)())Screen_fade_start)(9);
        Sound_call(0x182, 0, 0);
        Sound_call(0x184, 0, 0);
        work[9]++;
        break;
    case 5:
        if (Screen_fade_state == 0 && Sound_fade_bits == 0 && Pl_control_take_try(player)) {
            if (Moji_flag & 0x8000000) {
                Moji_task_kill(0);
                Game_logo_kill(-1);
            }
            player[8] = 3;
            player[9] = 0;
            work[9]++;
        }
        break;
    case 6:
        if (Moji_flag & 0x800000) {
            Moji_task_kill(4);
            Cd_xa_control(0, 1, 0);
        }
        Hud_stage_gauge_off();
        Hud_bar_free(D_80122B50);
        player[0] &= 0xFE;
        player[0x76] = 0;
        Sce_flag_on(0x606);
        work[8] = 3;
        work[9] = 0;
        work[0xA] = 0;
        work[0xB] = 0;
        break;
    }
}

/* Mode 1 of variant 2, the last fight: as variant 1, with message 0xC at the start, no closing message and
 * story flag 0x607 at the end. */
void Eve_work0A_v2_play(u8 *work) {
    u8 *player = (u8 *)&Player_work;
    extern u8 *D_80122B50;
    extern s16 Screen_fade_state;
    void Sce_flag_on();
    M2C_UNK Screen_fade_start();
    s32 Pl_control_take_try();
    void Eve_work0A_life_watch();
    s32 Stage_damage_stop_try();
    M2C_UNK Hud_stage_gauge_off();
    M2C_UNK Hud_bar_free();

    switch (work[9]) {
    case 0:
        Sound_call(0x14, 0, 0);
        Sound_call(0x181, 0, 0);
        Screen_fade_start(1);
        work[9]++;
        break;
    case 1:
        if (Screen_fade_state == 0) {
            player[0xBD] &= 0xBF;
            MojiTaskExec2(4, 0xC);
            work[0xB] = 0;
            work[9]++;
        }
        break;
    case 2:
        Eve_work0A_life_watch(work);
        if (*(s8 *)(D_80122B50 + 0xC) == 1) {
            if (Stage_damage_stop_try() != 0) {
                player[0xBD] |= 0x40;
                work[9]++;
            } else {
                work[8] = 2;
                work[9] = 0;
                work[0xA] = 0;
            }
        }
        break;
    case 3:
        Screen_fade_start(9);
        Sound_call(0x182, 0, 0);
        work[9]++;
        break;
    case 4:
        if (Screen_fade_state == 0 && Sound_fade_bits == 0 && Pl_control_take_try(player) != 0) {
            player[8] = 3;
            player[9] = 0;
            work[9]++;
        }
        break;
    case 5:
        if (Moji_flag & 0x800000) {
            Moji_task_kill(4);
            Cd_xa_control(0, 1, 0);
        }
        Hud_stage_gauge_off();
        Hud_bar_free(D_80122B50);
        player[0] &= 0xFE;
        player[0x76] = 0;
        Sce_flag_on(0x607);
        work[8] = 3;
        work[9] = 0;
        work[0xA] = 0;
        work[0xB] = 0;
        break;
    }
}

typedef struct { s16 x, y, z, pad; } Vec_80115C24;
typedef struct { s32 x, y, z, pad; } Fixed_80115C24;

typedef struct {
    u8 active;
    u8 unk1;
    u8 kind;
    u8 variant;
    u8 unk4;
    u8 pad05[7];
    u8 step;
    u8 pad0D[7];
    Vec_80115C24 pos;
    Fixed_80115C24 fixed;
    Vec_80115C24 lastPos;
    Fixed_80115C24 lastFixed;
    s16 speedX, speedY, speedZ;
    u8 pad4A[0x54 - 0x4A];
    Vec_80115C24 rot;
    Vec_80115C24 lastRot;
    u8 pad64[0x6E - 0x64];
    s16 unk6E;
    u8 pad70[0xAC - 0x70];
    u8 anim;
    u8 lastAnim;
    u8 padAE[2];
    s16 unkB0;
    u8 padB2[0x328 - 0xB2];
    void *owner;
    u8 pad32C[0x3C0 - 0x32C];
    void *leader;
} Actor_80115C24;

typedef struct {
    u8 pad00[8];
    u8 maxLife;
    u8 unk9;
    u8 music;
    u8 refill;
} Stage_80115C24;

typedef struct {
    u8 pad00[0x28];
    Stage_80115C24 *stage;
} Game_80115C24;

/* Makes the objects of a fight (work byte 3 picks the part): sets the life counter (full in part 0; a set
 * amount added back, up to full, in later parts), turns on its gauge, and spawns actor 0xA with either actor 0x66 (part 0) or a
 * big actor with a life bar of its own. */
void Eve_work0A_setup(u8 *work) {
    extern Game_80115C24 *Actor_param_tbl;
    extern Actor_80115C24 *D_80122B48;
    extern Actor_80115C24 *D_80122B4C;
    extern Actor_80115C24 *D_80122B50;
    extern u8 *Big_actor_alloc();
    extern void Hud_bar_color_alloc();
    extern void Hud_stage_gauge_on();
    Actor_80115C24 *actor;
    Actor_80115C24 *foe;

    Game_stage_life_max = Actor_param_tbl->stage->maxLife << 5;
    actor = (Actor_80115C24 *)Actor_alloc();
    if (actor != NULL) {
        actor->active = 1;
        actor->kind = 0xA;
        actor->unk4 = 1;
        actor->variant = work[3];
        actor->pos.x = 0;
        if (work[3] == 0) {
        actor->pos.y = -0x400;
        } else {
        actor->pos.y = -0x400;
        }
        actor->pos.z = 0;
        actor->rot.x = actor->rot.y = actor->rot.z = 0;
        actor->speedX = actor->speedY = actor->speedZ = 0;
        actor->fixed.x = actor->pos.x << 16;
        actor->fixed.y = actor->pos.y << 16;
        actor->fixed.z = actor->pos.z << 16;
        actor->lastPos = actor->pos;
        actor->lastFixed = actor->fixed;
        actor->lastRot = actor->rot;
        actor->owner = work;
        if (actor->variant == 0) {
            Game_stage_life = Game_stage_life_max;
            actor->anim = 0;
            actor->lastAnim = 0xFF;
            actor->step = 0;
        } else {
            s16 *life = &Game_stage_life;

            *life += Actor_param_tbl->stage->refill << 5;
            if (*life > Game_stage_life_max) {
                *life = Game_stage_life_max;
            }
            actor->anim = 1;
            actor->lastAnim = 0xFF;
            actor->step = 0x2E;
        }
        D_80122B48 = actor;
    }
    Hud_stage_gauge_on(0, 0, Actor_param_tbl->stage->music);
    if (work[3] == 0) {
        actor = (Actor_80115C24 *)Actor_alloc();
        if (actor != NULL) {
            actor->active = 1;
            actor->kind = 0x66;
            actor->variant = 0;
            actor->pos.x = 0;
            actor->pos.y = -0xC00;
            actor->pos.z = 0x3070;
            actor->rot.x = actor->rot.y = actor->rot.z = 0;
            actor->speedX = actor->speedY = actor->speedZ = 0;
            actor->fixed.x = actor->pos.x << 16;
            actor->fixed.y = actor->pos.y << 16;
            actor->fixed.z = actor->pos.z << 16;
            actor->lastPos = actor->pos;
            actor->lastFixed = actor->fixed;
            actor->lastRot = actor->rot;
            actor->step = 5;
            D_80122B4C = actor;
        }
    } else {
        foe = (Actor_80115C24 *)Big_actor_alloc();
        if (foe != NULL) {
            foe->active = 1;
            if (work[3] == 1) {
                foe->kind = 0x12;
                foe->variant = 1;
                foe->pos.x = 0;
                foe->pos.y = -0x1A00;
                foe->pos.z = 0x600;
                foe->rot.y = 0;
                foe->unkB0 = 0;
                foe->unk6E = 0;
                Hud_bar_color_alloc(foe, 0, 0, 0x60, 0x2C004000);
            } else {
                foe->kind = 0xF;
                foe->variant = 0;
                foe->pos.x = 0;
                foe->pos.y = -0x800;
                foe->pos.z = 0x800;
                foe->rot.y = 0x400;
                foe->unkB0 = 0;
                foe->unk6E = 0;
                Hud_bar_color_alloc(foe, 0, 0, 0x50, 0x2C004080);
            }
            foe->unk4 = 0;
            foe->rot.x = foe->rot.z = 0;
            foe->speedX = foe->speedY = foe->speedZ = 0;
            foe->fixed.x = foe->pos.x << 16;
            foe->fixed.y = foe->pos.y << 16;
            foe->fixed.z = foe->pos.z << 16;
            foe->lastPos = foe->pos;
            foe->lastFixed = foe->fixed;
            foe->lastRot = foe->rot;
            if (foe->kind == 0x12) {
                foe->leader = work;
            }
            D_80122B50 = foe;
        }
    }
}

typedef struct {
    /* 0x000 */ u8 active;
    /* 0x001 */ u8 pad01;
    /* 0x002 */ u8 kind;
    /* 0x003 */ u8 variant;
    /* 0x004 */ u8 group;
    /* 0x005 */ u8 pad05[7];
    /* 0x00C */ u8 number;
    /* 0x00D */ u8 slot;
    /* 0x00E */ u8 count;
    /* 0x00F */ u8 flags;
    /* 0x010 */ u8 pad10[4];
    /* 0x014 */ s16 x;
    /* 0x016 */ s16 y;
    /* 0x018 */ s16 z;
    /* 0x01A */ u8 pad1A[2];
    /* 0x01C */ s32 fixedX;
    /* 0x020 */ s32 fixedY;
    /* 0x024 */ s32 fixedZ;
    /* 0x028 */ u8 pad28[0x2C];
    /* 0x054 */ s16 rotX;
    /* 0x056 */ s16 rotY;
    /* 0x058 */ s16 rotZ;
    /* 0x05A */ u8 pad5A[0x2AE];
    /* 0x308 */ void *parent;
} Actor_8011606C;

extern Actor_8011606C *D_80122B54[];

/* Spawns the five actors of kind 0x32 in a V shape, numbered 0 to 4, and keeps them in a list. */
void Eve_work0A_squad_spawn(void *work) {
    s8 i;
    Actor_8011606C *actor;

    i = 0;
    do {
        actor = (Actor_8011606C *)Actor_alloc();
        if (actor != NULL) {
            actor->active = 1;
            actor->kind = 0x32;
            actor->variant = 0;
            actor->group = 3;
            actor->number = i;
            actor->slot = i;
            actor->count = 5;
            actor->flags = 0;
            switch (i) {
            case 3:
                actor->x = -0x400;
                actor->z = 0x2600;
                break;
            case 1:
                actor->x = -0x200;
                actor->z = 0x2300;
                break;
            case 0:
                actor->x = 0;
                actor->z = 0x2000;
                break;
            case 2:
                actor->x = 0x200;
                actor->z = 0x2300;
                break;
            case 4:
                actor->x = 0x400;
                actor->z = 0x2600;
                break;
            }
            actor->y = -0x880;
            actor->rotZ = 0;
            actor->rotY = 0;
            actor->rotX = 0;
            actor->parent = work;
            actor->fixedX = actor->x << 16;
            actor->fixedY = actor->y << 16;
            actor->fixedZ = actor->z << 16;
            D_80122B54[i] = actor;
        }
        i++;
    } while (i < 5);
}

typedef struct {
    u8 pad00[9];
    u8 routine, step;
    u8 pad0B[3];
    u8 skipped;
    u8 pad0F[0xD];
    s32 frame;
} Scene_801161C8;

typedef struct {
    u8 pad00[0xC];
    u8 delay;
    u8 pad0D[0x9F];
    u8 anim, prevAnim;
} Actor_801161C8;

typedef struct {
    u16 held;
} Pad_801161C8;

/* Intro of the first fight: sound cues while the pad script first idles and then holds the player's buttons
 * for a while; it can be skipped. Ends by giving control back and moving the event work to its next step. */
void Eve_work0A_opening_run(void *work) {
    extern u16 Pad_script_held;
    extern Actor_801161C8 *D_80122B48;
    extern s16 Screen_fade_state;
    M2C_UNK Screen_fade_start(M2C_UNK);
    s32 Sce_skip_check();
    M2C_UNK Pl_control_return(void *);
    Scene_801161C8 *intro = work;
    u8 *player = (u8 *)&Player_work;

    if (intro->step < 3 && Sce_skip_check() != 0) {
        if (Moji_flag & 0x8000000) {
            Moji_task_kill(0);
            Cd_xa_control(0, 1, 0);
        }
        Sound_voice_off(0x11);
        D_80122B48->anim = 1;
        D_80122B48->prevAnim = 0xFF;
        D_80122B48->delay = 0x2E;
        Screen_fade_start(9);
        intro->skipped = 1;
        intro->step = 3;
    }
    switch (intro->step) {
    case 0:
        ((Pad_801161C8 *)&Pad_script_held)->held = 0;
        intro->frame++;
        if (intro->frame == 6) {
            MojiTaskExec2(0, 1);
        } else if (intro->frame == 0xA) {
            Sound_call(0x19E, 0, 0);
        } else if (intro->frame == 0x28) {
            intro->step++;
        }
        break;
    case 1:
        ((Pad_801161C8 *)&Pad_script_held)->held = *(u16 *)(player + 0x126) | *(u16 *)(player + 0x13E) | *(u16 *)(player + 0x140);
        if (++intro->frame == 0x6C) {
            intro->step++;
        }
        break;
    case 2:
        ((Pad_801161C8 *)&Pad_script_held)->held = 0;
        intro->frame++;
        if (intro->frame == 0xA0) {
            Sound_call(0x19F, 0, 0);
        } else if (intro->frame == 0xB4) {
            D_80122B48->anim = 1;
            D_80122B48->prevAnim = 0xFF;
            D_80122B48->delay = 0;
        } else if (intro->frame == 0x140) {
            intro->step = 6;
        }
        break;
    case 3:
        if (Screen_fade_state == 0) {
            ((Pad_801161C8 *)&Pad_script_held)->held = 0;
            intro->frame = 0;
            intro->skipped = 2;
            intro->step++;
        }
        break;
    case 4:
        if (++intro->frame == 0xF) {
            Screen_fade_start(1);
            intro->frame = 0;
            intro->step++;
        }
        break;
    case 5:
        if (Screen_fade_state == 0) {
            intro->step++;
        }
        break;
    case 6:
        if (Moji_flag & 0x8000000) {
            Moji_task_kill(0);
            Cd_xa_control(0, 1, 0);
        }
        MojiTaskExec2(0, 0);
        Sound_call(0x182, 0, 0);
        intro->step++;
        break;
    case 7:
        if (!(Moji_flag & 0x8000000)) {
            intro->step++;
        }
        break;
    case 8:
        Pl_control_return(player);
        Sound_call(0x12, 0, 0);
        Sound_call(0x19F, 0, 0);
        Sound_call(0x181, 0, 0);
        intro->frame = 0;
        intro->step = 0;
        intro->routine++;
        break;
    }
}

/* Watches the stage's life counter: shows message 0xD, 0xE or 0xF when it falls to 3/4, 1/2 or 1/4 of full
 * (byte 0xB keeps which is next), and sets mode 2 (the fight is lost) at 0. */
void Eve_work0A_life_watch(u8 *work) {
    u16 life = Game_stage_life;
    u16 full = Game_stage_life_max;

    switch (work[0xB]) {
    case 0:
        if ((s16)life > (s16)full / 4 * 3) {
            work[0xB] = 1;
        } else if ((s16)life > (s16)full / 2) {
            work[0xB] = 2;
        } else if ((s16)life > (s16)full / 4) {
            work[0xB] = 3;
        } else {
            work[0xB] = 5;
        }
        break;
    case 1:
        if ((s16)life <= (s16)full / 4 * 3) {
            MojiTaskExec2(4, 0xD);
            work[0xB] = 4;
        }
        break;
    case 2:
        if ((s16)life <= (s16)full / 2) {
            MojiTaskExec2(4, 0xE);
            work[0xB] = 4;
        }
        break;
    case 3:
        if ((s16)life <= (s16)full / 4) {
            MojiTaskExec2(4, 0xF);
            work[0xB] = 4;
        }
        break;
    case 4:
        if (!(Moji_flag & 0x800000)) {
            work[0xB] = 0;
        }
        break;
    case 5:
        break;
    }
    if (life == 0) {
        work[8] = 2;
        work[9] = 0;
        work[0xA] = 0;
    }
}

/* One of the five parts of the formation. */
typedef struct {
    /* 0x00 */ u8 pad00[0xD];
    /* 0x0D */ s8 order;
    /* 0x0E */ s8 formation;
    /* 0x0F */ s8 locked;
} Part_801166C8;

/* Counts the actors of the five whose bit in byte 0xC is still clear and gives those a new place number (byte
 * 0xD) and group size (byte 0xE); with 1 or 2 left only those not yet marked at byte 0xF, which it then marks.
 * With none left it plays sound 0x183 and returns 1. */
s32 Eve_work0A_squad_regroup(u8 *work) {
    extern u8 *D_80122B4C;
    s8 i;
    s8 left;
    s8 order;

    for (i = 0, left = 0; i < 5; i++) {
        if (!((*(s8 *)(work + 0xC) >> i) & 1)) {
            left++;
        }
    }
    switch (left) {
    case 0:
        Sound_call(0x183, 0, 0);
        D_80122B4C[0xC] = 0;
        return 1;
    case 1:
        for (i = 0; i < 5; i++) {
            if (!((*(s8 *)(work + 0xC) >> i) & 1) && ((Part_801166C8 **)D_80122B54)[i]->locked == 0) {
                ((Part_801166C8 **)D_80122B54)[i]->order = 0;
                ((Part_801166C8 **)D_80122B54)[i]->formation = 1;
                ((Part_801166C8 **)D_80122B54)[i]->locked = 1;
            }
        }
        work[0xF] = 0;
        break;
    case 2:
        for (i = 0, order = 0; i < 5; i++) {
            if (!((*(s8 *)(work + 0xC) >> i) & 1) && ((Part_801166C8 **)D_80122B54)[i]->locked == 0) {
                ((Part_801166C8 **)D_80122B54)[i]->order = order;
                ((Part_801166C8 **)D_80122B54)[i]->formation = 2;
                ((Part_801166C8 **)D_80122B54)[i]->locked = 1;
                order++;
            }
        }
        work[0xF] = 2;
        break;
    default:
        for (i = 0, order = 0; i < 5; i++) {
            if (!((*(s8 *)(work + 0xC) >> i) & 1)) {
                ((Part_801166C8 **)D_80122B54)[i]->order = order;
                ((Part_801166C8 **)D_80122B54)[i]->formation = left;
                order++;
            }
        }
        break;
    }
    D_80122B4C[0xC] = left;
    return 0;
}

extern u16 Game_stage_vars;

/* When the stage's life counter is above 0, sets the first word of the stage variables to 0xFFFF and returns 1.
 * Otherwise returns 0. */
s32 Stage_damage_stop_try(void) {
    if (Game_stage_life > 0) {
        Game_stage_vars = 0xFFFF;
        return 1;
    }
    return 0;
}

/* Runs the routine for the variant byte. */
void Eve_work1B_main(u8 *obj) {
    D_8011C648[obj[0x3]](obj);
}

/* Event work 0x1B variant 0: scrolls every map block from the second on along z, 0x40 a frame, moving all of
 * them back by 0x400 each time the offset reaches 0x200, so the scenery seems to pass endlessly.
 * Both arms of the test of actor are the same: it is there for the match. */
void Eve_work1B_scroll(u8 *actor) {
    extern s16 D_800C1C86;
    u16 *z;
    s16 *shift;
    s16 *start;
    s32 limit = 0x200;

    if (actor[8] == 0) {
        start = &D_800C1C86;
        if (*start == 0) {
            *start = -0x200;
            z = (u16 *)0x8015C010;
        down:
            if (*(s32 *)(z + 2) != 0) {
                *z -= 0x200;
                z += 6;
                goto down;
            }
        }
        actor[8]++;
    } else {
        s16 *offset;

        if (actor != NULL) {
            z = NULL;
            offset = &D_800C1C86;
        } else {
            z = NULL;
            offset = &D_800C1C86;
        }
        shift = offset;
        *shift += 0x40;
        z = (u16 *)0x8015C010;
    up:
        if (*(s32 *)(z + 2) != 0) {
            if (*shift == limit) {
                *z -= 0x3C0;
            } else {
                *z += 0x40;
            }
            z += 6;
            goto up;
        }
        shift = &D_800C1C86;
        if (*shift == 0x200) {
            *shift = -0x200;
        }
    }
}

/* Variant 1: takes the scroll offset back off every map block's z, clears it and closes the event work. */
void Eve_work1B_scroll_undo(u8 *work) {
    typedef struct { u16 z, life; s32 model; s32 pad8; } Record_80116A64;
    extern u16 D_800C1C86;
    void Close_EVE_WORK();
    u16 *shift = &D_800C1C86;
    Record_80116A64 *block = (Record_80116A64 *)0x8015C010;

next:
    if (block->model != 0) {
        block->z -= *shift;
        block++;
        goto next;
    }
    D_800C1C86 = 0;
    Close_EVE_WORK(work);
}

/* Scene 0x34: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene34_main(u8 *scene) {
    D_80121230[scene[0x4]](scene);
}

extern u8 Player_place_anim;
extern M2C_UNK *Sce_camera_script;
extern s16 Screen_fade_state;
extern s8 Player_mode, Player_action, D_800B5224, D_800B5226;
extern u8 Player_status_flag;
extern s32 Player_place_x_fixed, Player_place_y_fixed, Player_place_z_fixed;
extern s16 Player_place_x, Player_place_y, Player_place_z, Player_place_rot_x, Player_place_heading, Player_place_rot_z;
M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);
s32 Sce_skip_check();
M2C_UNK Sce_actor_spawn(M2C_UNK *);
M2C_UNK Sce_camera_move();
M2C_UNK Sce_cue_update();
M2C_UNK Cd_xa_play(M2C_UNK);
M2C_UNK Sce_camera_start(M2C_UNK, M2C_UNK, M2C_UNK);
s32 Pl_control_take_try(void *);
extern s8 Bg_layers;
extern s8 D_800BBAC8;
extern s16 D_800BBAB0, Bg_layer1_speed_x;
extern M2C_UNK D_8012123C;
extern M2C_UNK D_80121318, D_80121368, D_801218D0, Scene34_cue_tbl;
s32 Cd_reading_check();
M2C_UNK Sce_cue_reset();
M2C_UNK Scene34_bg_set(M2C_UNK, M2C_UNK);

/* First step of scene 0x34: spawns two scene actors and the background, takes control and places the player,
 * plays the sound clip once the fade is over, then sets the camera script and cue list and goes on. */
void Scene34_cue_start(u8 *scene) {
    u8 *player = (u8 *)&Player_work;

    switch (scene[5]) {
    case 0:
        Obj_work_flag_change(0x5E, 0x80);
        Sce_camera_start(0, 0, 0);
        scene[0xA] = 0x80;
        *(s32 *)(scene + 0xC) = 0;
        Sce_camera_script = &D_80121318;
        *(M2C_UNK **)(scene + 0xA4) = &D_801218D0;
        Sce_actor_spawn(&D_8012123C);
        Sce_actor_spawn(&D_8012123C + 5);
        Scene34_bg_set(0, 0);
        D_800BBAB0 = 0;
        Bg_layers = 3;
        Scene34_bg_set(1, 1);
        Bg_layer1_speed_x = 0;
        D_800BBAC8 = 3;
        scene[5]++;
        break;
    case 1:
        if (Pl_control_take_try(player) != 0) {
            Player_mode = 3;
            Player_action = 1;
            D_800B5226 = 0;
            D_800B5224 = 0;
            Player_place_x = 0;
            Player_place_y = 0;
            Player_place_z = 0;
            Player_place_x_fixed = 0;
            Player_place_y_fixed = 0;
            Player_place_z_fixed = 0;
            Player_place_rot_x = 0;
            Player_place_heading = 0;
            Player_place_rot_z = 0;
            Player_place_anim = 0x30;
            Player_status_flag |= 0x10;
            *player &= 0xFD;
            scene[5]++;
        }
        break;
    case 2:
        if (Screen_fade_state == 0) {
            Cd_xa_play(0x20010002);
            scene[5]++;
        }
        break;
    case 3:
        if (Cd_reading_check() != 0) {
            Sce_cue_reset();
            Sce_camera_script = &D_80121368;
            *(M2C_UNK **)(scene + 0xA4) = &Scene34_cue_tbl;
            D_800BBAB0 = 0x8C;
            Bg_layer1_speed_x = -0x3C;
            scene[0xA] &= 1;
            scene[5] = 0;
            scene[6] = 0;
            scene[7] = 0;
            scene[4]++;
        }
        break;
    }
    if (Sce_skip_check() != 0) {
        scene[0xA] |= 1;
    }
    Sce_camera_move();
    Sce_cue_update();
}

/* Step 1 of scene 0x34: runs the routine of the current cue. At the end of the cue list (shot 0xFF), on a
 * skip or on an earlier skip request (byte 0xA is 1) it starts a fade and goes to the next step. */
void Scene34_cue_run(u8 *actor) {
    if (actor[8] == 0xFF) {
        Screen_fade_start(0x14);
        actor[5] = 0;
        actor[4]++;
    } else {
        (*(void (**)(u8 *))(*(u8 **)(actor + 0xA4) + 4))(actor);
        if (Sce_skip_check() != 0 || actor[0xA] == 1) {
            Screen_fade_start(8);
            actor[5] = 0;
            actor[4]++;
        }
    }
    Sce_camera_move();
    Sce_cue_update();
}

extern s8 Camera_mode;
extern s8 Player_mode;
extern s8 Player_action;
extern s8 D_800B5226;
extern s8 D_800B5318;
extern s8 D_800B5319;
extern s32 Player_place_x_fixed;
extern s32 Player_place_y_fixed;
extern s32 Player_place_z_fixed;
extern s16 Player_place_x;
extern s16 Player_place_y;
extern s16 Player_place_z;
extern s16 Player_place_rot_x;
extern s16 Player_place_heading;
extern s16 Player_place_rot_z;
extern s16 Area_change_pos;
extern s16 Area_change_pos_y;
extern s16 Area_change_pos_z;
extern s16 Area_change_heading;
extern s8 Area_change_state;
extern u8 Area_change_stage_no;
extern u8 Area_change_area_no;
extern u8 Area_change_fade_in;
extern u8 Area_change_fade_out;

/* Last step of scene 0x34: after the fade, stands the player at the start place, gives control back and asks
 * for area 3 of stage 0x17, ending the scene. */
void Scene34_end(u8 *scene) {
    u8 *player = (u8 *)&Player_work;

    switch (scene[5]) {
    case 0:
        if (Screen_fade_state == 0) {
            Bg_layers = 0;
            D_800BBAC8 = 0;
            Obj_work_flag_change(0x5E, 0x80);
            Player_mode = 3;
            Player_action = 1;
            Player_place_y = -0x5C1;
            Player_place_x = 0;
            Player_place_z = 0;
            Player_place_y_fixed = 0xFA3F0000;
            Player_place_x_fixed = 0;
            Player_place_z_fixed = 0;
            Player_place_rot_z = 0;
            Player_place_rot_x = 0;
            Player_place_heading = 0x800;
            Player_place_anim = 0;
            D_800B5318 = 0;
            D_800B5319 = 0;
            Player_status_flag |= 0x10;
            Cd_xa_control(0, 1, 0);
            Draw_scale_1();
            Camera_mode = 1;
            Camera_reset();
            scene[5]++;
        }
        break;
    case 1:
        Pl_control_return(player);
        D_800B5226 = 0;
        Player_status_flag |= 0x40;
        *player &= ~3;
        scene[5]++;
        break;
    case 2:
        Area_change_state = -1;
        Area_change_stage_no = 0x17;
        Area_change_area_no = 3;
        Area_change_pos_y = -0x5C1;
        Area_change_pos = 0;
        Area_change_pos_z = 0;
        Area_change_heading = 0x800;
        Area_change_pos_from_list = 0;
        Area_change_fade_out = 0xFF;
        Area_change_fade_in = 0xFF;
        scene[0] = 0;
        break;
    }
    if (scene[0xA] != 0) {
        Sce_camera_move();
        Sce_cue_update();
    }
}

extern s8 D_800BBABF;

/* Cue (shot 0 part 0): sets the script byte (0xC) of scene actors 1 and 0 at three times, and at
 * the first moves the first background layer to ordering slot 2. */
void Scene34_cue_0_0(u8 *scene) {
    switch (*(s32 *)(scene + 0x10)) {
    case 0x186:
        (*(u8 **)(scene + 0x28))[0xC] = 1;
        D_800BBABF = 2;
        break;
    case 0x1E0:
        (*(u8 **)(scene + 0x24))[0xC] = 1;
        break;
    case 0x212:
        (*(u8 **)(scene + 0x28))[0xC] = 2;
        break;
    }
}

M2C_UNK Big_actor_free(s32);
M2C_UNK Scene34_area_change(M2C_UNK, M2C_UNK);
void Pl_face_script_set(s32 index);
void Pl_face_script_step(u8 *actor);

/* Cue (shot 1 part 0): changes to area 1, sets the background, frees both scene actors, stands the player in
 * view and changes the face animation at set frames. */
void Scene34_cue_1_0(u8 *scene) {
    u8 *player = (u8 *)&Player_work;

    switch (*(s32 *)(scene + 0x10)) {
    case 0:
        Scene34_area_change(0, 1);
        break;
    case 1:
        D_800BBAC8 = 0;
        Scene34_bg_set(5, 0);
        Bg_layers = 3;
        D_800BBABF = 6;
        Actor_free(*(s32 *)(scene + 0x24));
        Big_actor_free(*(s32 *)(scene + 0x28));
        Player_place_anim = 0x80;
        Player_place_x = -0x1A4;
        Player_place_y = 0x14;
        Player_place_z = -0x12C;
        Player_place_x_fixed = -0x1A4 << 16;
        Player_place_y_fixed = 0x14 << 16;
        Player_place_z_fixed = -0x12C << 16;
        Player_place_rot_x = 0;
        Player_place_heading = 0x400;
        Player_place_rot_z = 0;
        player[0] |= 2;
        Pl_face_script_set(0);
        break;
    case 0xF:
        Pl_face_script_set(1);
        break;
    case 0x1E:
        Pl_face_script_set(1);
        break;
    case 0x32:
        Pl_face_script_set(2);
        break;
    case 0x46:
        Pl_face_script_set(0);
        break;
    }
    Pl_face_script_step(player);
}

extern M2C_UNK D_80121278;

/* Cue (shot 2 part 0): hides the player and the background, spawns a scene actor and changes to area 2. */
void Scene34_cue_2_0(u8 *scene) {
    u8 *player;

    if (*(s32 *)(scene + 0x10) == 0) {
        player = (u8 *)&Player_work;
        Bg_layers = 0;
        player[0] &= 0xFD;
        Sce_actor_spawn(&D_80121278);
        Scene34_area_change(0, 2);
    }
}

/* Cue (shot 2 part 1): starts action 2 of scene actor 1 and raises its byte 0xD. Shot 1 freed that actor and
 * shot 2 part 0 filled slot 0 only, so slot 1 still holds the old pointer, probably the same record used again. */
void Scene34_cue_2_1(void *scene) {
    void *actor;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        actor = M2C_FIELD(scene, void **, 0x28);
        M2C_FIELD(actor, s8 *, 9) = 2;
        M2C_FIELD(actor, s8 *, 0xA) = 0;
        M2C_FIELD(actor, u8 *, 0xD) = (u8) (M2C_FIELD(actor, u8 *, 0xD) + 1);
    }
}

M2C_UNK Sce_actor_spawn(M2C_UNK *);
M2C_UNK Big_actor_free(s32);
M2C_UNK Scene34_area_change(M2C_UNK, M2C_UNK);
M2C_UNK Scene34_bg_set(M2C_UNK, M2C_UNK);
extern s8 D_800BBAC8;
extern s8 D_800BBAF7;
extern M2C_UNK D_801212DC;

/* Cue (shot 3 part 0): frees scene actor 0, spawns another, shows the second background layer
 * and changes to area 3. */
void Scene34_cue_3_0(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        Scene34_bg_set(1, 1);
        D_800BBAC8 = 3;
        D_800BBAF7 = 6;
        Big_actor_free(M2C_FIELD(scene, s32 *, 0x24));
        Sce_actor_spawn(&D_801212DC);
        Scene34_area_change(0, 3);
    }
}

M2C_UNK Sce_actor_spawn(M2C_UNK *);
M2C_UNK Scene34_area_change(M2C_UNK, M2C_UNK);
extern M2C_UNK D_80121278;

/* Cue (shot 4 part 0): hides scene actor 1, spawns a scene actor and changes to area 2. */
void Scene34_cue_4_0(void *scene) {
    u8 *actor;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        actor = M2C_FIELD(scene, u8 **, 0x28);
        *actor &= 0xFD;
        Sce_actor_spawn(&D_80121278);
        Scene34_area_change(0, 2);
    }
}

M2C_UNK Big_actor_free(s32);
M2C_UNK Scene34_area_change(M2C_UNK, M2C_UNK);

/* Cue (shot 5 part 0): frees scene actor 0, shows scene actor 1 and changes to area 3. */
void Scene34_cue_5_0(void *scene) {
    u8 *actor;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        Big_actor_free(M2C_FIELD(scene, s32 *, 0x24));
        actor = M2C_FIELD(scene, u8 **, 0x28);
        *actor |= 2;
        Scene34_area_change(0, 3);
    }
}

M2C_UNK Sce_actor_spawn(M2C_UNK *);
M2C_UNK Actor_free(s32);
M2C_UNK Scene34_bg_set(M2C_UNK, M2C_UNK);
extern s8 Bg_layers;
extern M2C_UNK D_8012123C;

/* Cue (shot 5 part 1): swaps the background to the second layer, frees scene actor 1 and spawns
 * an actor. */
void Scene34_cue_5_1(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        Bg_layers = 0;
        Scene34_bg_set(2, 1);
        D_800BBAC8 = 3;
        Actor_free(M2C_FIELD(scene, s32 *, 0x28));
        Sce_actor_spawn(&D_8012123C);
    }
}

/* Cue (shot 6 part 0): frees scene actor 0, spawns two and changes to area 1. From frame 0x1E to 0x50 it shakes
 * the scene camera's origin up and down. */
void Scene34_cue_6_0(u8 *scene) {
    extern s8 Bg_layers;
    extern s8 D_800BBABF;
    extern s8 D_800BBAC8;
    M2C_UNK Sce_actor_spawn(M2C_UNK *);
    M2C_UNK Actor_free(s32);
    M2C_UNK Scene34_area_change(M2C_UNK, M2C_UNK);
    M2C_UNK Scene34_bg_set(M2C_UNK, M2C_UNK);
    extern s32 D_800BC7D4;
    extern u8 D_801212F0[];
    extern s16 D_80121978[];

    switch (*(s32 *)(scene + 0x10)) {
    case 0:
        D_800BBAC8 = 0;
        Scene34_bg_set(3, 0);
        Bg_layers = 3;
        D_800BBABF = 6;
        Actor_free(*(s32 *)(scene + 0x24));
        ((void (*)(void *))Sce_actor_spawn)(D_801212F0);
        ((void (*)(void *))Sce_actor_spawn)(D_801212F0 + 0x14);
        Scene34_area_change(0, 1);
        break;
    case 0x1E:
        scene[6]++;
        break;
    case 0x50:
        scene[6] = 0;
        D_800BC7D4 = 0;
        break;
    }
    if (scene[6] != 0) {
        D_800BC7D4 = D_80121978[*(u16 *)0x1F800002 & 3] << 16;
    }
}

M2C_UNK Sce_actor_spawn(M2C_UNK *);
M2C_UNK Actor_free(s32);
M2C_UNK Big_actor_free(s32);
M2C_UNK Scene34_area_change(M2C_UNK, M2C_UNK);
M2C_UNK Scene34_bg_set(M2C_UNK, M2C_UNK);

/* Cue (shot 7 part 0): new background, both scene actors replaced by one, change to area 3. */
void Scene34_cue_7_0(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        Scene34_bg_set(0xC, 0);
        Scene34_bg_set(6, 1);
        D_800BBAC8 = 3;
        D_800BBAF7 = 2;
        Big_actor_free(M2C_FIELD(scene, s32 *, 0x24));
        Actor_free(M2C_FIELD(scene, s32 *, 0x28));
        Sce_actor_spawn(&D_8012123C);
        Scene34_area_change(0, 3);
    }
}

M2C_UNK Sce_actor_spawn(M2C_UNK *);
M2C_UNK Actor_free(s32);
M2C_UNK Scene34_area_change(M2C_UNK, M2C_UNK);

/* Cue (shot 8 part 0): background off, scene actor 0 replaced, change to area 2. */
void Scene34_cue_8_0(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        Bg_layers = 0;
        D_800BBAC8 = 0;
        Actor_free(M2C_FIELD(scene, s32 *, 0x24));
        Sce_actor_spawn(&D_80121278);
        Scene34_area_change(0, 2);
    }
}

M2C_UNK Sce_actor_spawn(M2C_UNK *);
M2C_UNK Big_actor_free(s32);
M2C_UNK Scene34_area_change(M2C_UNK, M2C_UNK);
M2C_UNK Scene34_bg_set(M2C_UNK, M2C_UNK);
extern M2C_UNK D_80121250;

/* Cue (shot 9 part 0): new background, scene actor 0 freed and another spawned, change to area 3. */
void Scene34_cue_9_0(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        Scene34_bg_set(0xD, 0);
        Bg_layers = 3;
        Scene34_bg_set(7, 1);
        D_800BBAC8 = 3;
        D_800BBAF7 = 2;
        Big_actor_free(M2C_FIELD(scene, s32 *, 0x24));
        Sce_actor_spawn(&D_80121250);
        Scene34_area_change(0, 3);
    }
}

M2C_UNK Sce_actor_spawn(M2C_UNK *);
M2C_UNK Big_actor_free(s32);
M2C_UNK Scene34_bg_set(M2C_UNK, M2C_UNK);
extern s8 D_800BBABF;

/* Cue (shot 10 part 0): new background, scene actor 1 freed and another spawned. At frame 0x7C the first
 * layer moves to ordering slot 6. */
void Scene34_cue_10_0(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        Scene34_bg_set(8, 0);
        Bg_layers = 3;
        D_800BBABF = 2;
        Scene34_bg_set(9, 1);
        D_800BBAC8 = 3;
        D_800BBAF7 = 6;
        Big_actor_free(M2C_FIELD(scene, s32 *, 0x28));
        Sce_actor_spawn(&D_8012123C);
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x7C) {
        D_800BBABF = 6;
    }
}

/* Cue (shot 10 part 1): background off and action 5 for scene actor 0. */
void Scene34_cue_10_1(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        Bg_layers = 0;
        D_800BBAC8 = 0;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 9) = 5;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 0xA) = 0;
    }
}

M2C_UNK Sce_actor_spawn(M2C_UNK *);
M2C_UNK Scene34_bg_set(M2C_UNK, M2C_UNK);

/* Cue (shot 10 part 2): new background, spawns a scene actor and starts action 6 of scene actor 0. At frame
 * 0x7A the first layer moves to ordering slot 6. */
void Scene34_cue_10_2(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        Scene34_bg_set(0xB, 0);
        Bg_layers = 3;
        D_800BBABF = 2;
        Scene34_bg_set(0xA, 1);
        D_800BBAC8 = 3;
        D_800BBAF7 = 6;
        Sce_actor_spawn(&D_80121250);
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 9) = 6;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x7A) {
        D_800BBABF = 6;
    }
}

M2C_UNK Actor_free(s32);

/* Cue (shot 10 part 3): background off, action 4 for scene actor 1 and scene actor 0 freed. */
void Scene34_cue_10_3(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        Bg_layers = 0;
        D_800BBAC8 = 0;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x28), s8 *, 9) = 4;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x28), s8 *, 0xA) = 0;
        Actor_free(M2C_FIELD(scene, s32 *, 0x24));
    }
}

/* Cue (shot 11 part 0): frees scene actor 1, spawns five scene actors and changes to area 2. */
void Scene34_cue_11_0(void *work) {
    u8 *scene = work;

    if (*(s32 *)(scene + 0x10) == 0) {
        Big_actor_free(*(s32 *)(scene + 0x28));
        Sce_actor_spawn((M2C_UNK *)&D_80121278);
        Sce_actor_spawn((M2C_UNK *)((u8 *)&D_80121278 + 0x14));
        Sce_actor_spawn((M2C_UNK *)((u8 *)&D_80121278 + 0x28));
        Sce_actor_spawn((M2C_UNK *)((u8 *)&D_80121278 + 0x3C));
        Sce_actor_spawn((M2C_UNK *)((u8 *)&D_80121278 + 0x50));
        Scene34_area_change(0, 2);
    }
}

M2C_UNK Actor_free(s32);

/* Cue (shot 11 part 1): frees scene actors 1 to 4, starts action 6 of scene actor 0 and raises its byte 0xD. */
void Scene34_cue_11_1(void *scene) {
    void *actor;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        Actor_free(M2C_FIELD(scene, s32 *, 0x28));
        Actor_free(M2C_FIELD(scene, s32 *, 0x2C));
        Actor_free(M2C_FIELD(scene, s32 *, 0x30));
        Actor_free(M2C_FIELD(scene, s32 *, 0x34));
        actor = M2C_FIELD(scene, void **, 0x24);
        M2C_FIELD(actor, s8 *, 9) = 6;
        M2C_FIELD(actor, u8 *, 0xD) = (u8) (M2C_FIELD(actor, u8 *, 0xD) + 1);
    }
}

/* Asks for a change to an area of stage 0x17 in the middle of the scene, with position and heading 0 and
 * both fade bytes 0xFF. The first argument is not used. */
M2C_UNK Scene34_area_change(M2C_UNK unused, M2C_UNK area) {
    extern s8 Area_change_state;
    extern u8 Area_change_stage_no;
    extern u8 Area_change_area_no;
    extern u8 Area_change_fade_in;
    extern u8 Area_change_fade_out;
    extern s16 Area_change_pos;
    extern s16 Area_change_pos_y;
    extern s16 Area_change_pos_z;
    extern s16 Area_change_heading;

    Area_change_state = -1;
    Area_change_stage_no = 0x17;
    Area_change_area_no = area;
    Area_change_pos_from_list = 0;
    Area_change_fade_out = 0xFF;
    Area_change_fade_in = 0xFF;
    Area_change_pos = 0;
    Area_change_pos_y = 0;
    Area_change_pos_z = 0;
    Area_change_heading = 0;
}

#include "stage_script_cursors.h"

extern s32 D_801219B0[];
extern s32 D_801219BC[];
extern ScriptCursors D_80122B68;

/* Picks pair number `index` of animation scripts for the two face pictures and restarts both. */
void Pl_face_script_set(s32 index) {
    D_80122B68.b68 = D_80122B68.b69 = D_80122B68.b6A = 0;
    D_80122B68.first = D_801219B0[index];
    D_80122B68.b6B = D_80122B68.b6C = D_80122B68.b6D = 0;
    D_80122B68.second = D_801219BC[index];
}

#include "stage_face_script_st17.h"

/* One frame of the two face scripts: each goes to its next entry (0x7F starts again; 0x7E holds the last
 * one), and the two picture numbers are written to the object at 0x168 and 0x169. */
void Pl_face_script_step(u8 *actor) {
    FaceScript *face = (FaceScript *)&D_80122B68;
    s8 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].prev = face->track[0].frame = face->frames[0][face->track[0].index];
    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].prev = face->track[1].frame = face->frames[1][face->track[1].index];
    actor[0x168] = face->track[0].frame;
    actor[0x169] = face->track[1].frame;
}

/* Sets background layer `slot` from row `preset` of a table: x scroll and the x and y scroll speeds.
 * The new values are copied into the old-scroll fields too. */
M2C_UNK Scene34_bg_set(s32 presetArg, s32 slotArg) {
    typedef struct { u16 x, y; } Pair_80117BEC;
    typedef struct { s32 x, y; } Long_80117BEC;
    extern s16 D_800BBAB0, Bg_layer1_speed_x;
    extern u8 D_800BBA94[], Bg_layer0_pixel_x[], D_800BBAA8[], D_800BBAB2[];
    extern u16 Scene34_bg_preset_tbl[][4];
    s8 slot = slotArg;
    s8 preset = presetArg;
    s32 at = slot * 56;

    *(s32 *)(D_800BBA94 + at) = (*(u16 *)(Bg_layer0_pixel_x + at) = Scene34_bg_preset_tbl[preset][0]) << 16;
    *(Pair_80117BEC *)(D_800BBAA8 + at) = *(Pair_80117BEC *)(D_800BBAA8 - 0xC + at);
    *(Long_80117BEC *)(D_800BBAA8 - 8 + at) = *(Long_80117BEC *)(D_800BBAA8 - 0x14 + at);
    *(u16 *)((u8 *)&D_800BBAB0 + at) = Scene34_bg_preset_tbl[preset][1];
    *(u16 *)(D_800BBAB2 + at) = Scene34_bg_preset_tbl[preset][2];
}

/* Scene 0x35: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene35_main(u8 *scene) {
    Scene35_step_tbl[scene[0x4]](scene);
}

extern s32 D_800B5270;
extern M2C_UNK D_80121A44, D_80121ABC, D_80121B08;

/* Step 0 of the scene (byte 4): frees the live actors, big actors, shots and effects below kind 0x80, sets
   up the lead-in camera and two scene actors with skipping held off, takes the player's control and places
   the player on the slot 1 actor. Then, when no screen fade is running, starts a streamed sound and goes
   to the next step. */
void Scene35_cue_start(u8 *scene) {
    u8 *player = (u8 *)&Player_work;

    switch (scene[5]) {
    case 0:
        Obj_work_flag_change(0x5E, 0x80);
        Sce_camera_start(0, 0, 0);
        Sce_camera_script = &D_80121ABC;
        *(M2C_UNK **)(scene + 0xA4) = &D_80121B08;
        *(s32 *)(scene + 0xC) = 0;
        Sce_actor_spawn(&D_80121A44);
        Sce_actor_spawn(&D_80121A44 + 5);
        scene[0xA] = 0x80;
        scene[5]++;
        break;
    case 1:
        if (Pl_control_take_try(player) != 0) {
            Player_mode = 3;
            Player_action = 1;
            D_800B5226 = 1;
            D_800B5224 = 0;
            Player_status_flag |= 0x10;
            *player |= 3;
            D_800B5270 = *(s32 *)(scene + 0x28);
            Player_place_x = 0;
            Player_place_y = -0x5C1;
            Player_place_z = -0x100;
            Player_place_x_fixed = 0;
            Player_place_y_fixed = -0x5C10000;
            Player_place_z_fixed = -0x1000000;
            Player_place_rot_x = 0;
            Player_place_heading = 0x400;
            Player_place_rot_z = 0;
            Player_place_anim = 0x30;
            scene[5]++;
        }
        break;
    case 2:
        if (Screen_fade_state == 0) {
            Cd_xa_play(0x20010003);
            scene[5] = 0;
            scene[6] = 0;
            scene[7] = 0;
            scene[4]++;
        }
        break;
    }
    if (Sce_skip_check() != 0) {
        scene[0xA] |= 1;
    }
    Sce_camera_move();
    Sce_cue_update();
}

M2C_UNK Screen_fade_start(M2C_UNK);
extern M2C_UNK Scene35_camera_script[];
extern u8 Scene35_cue_tbl[];

/* Step 1 of the scene: once the drive reports reading, loads the camera script and cue list, then runs the
   current cue's routine each frame. In substep 2 a skip sets bit 1 of byte 0xA and goes to the next step.
   Substep 3 runs the cue with no skip. In substep 4 a skip or the end of the cue list goes to the next
   step without that bit. */
void Scene35_cue_run(u8 *scene) {
    u8 flags;

    switch (scene[5]) {
    case 0:
        Sce_camera_move();
        if (Cd_reading_check() != 0) {
            Sce_cue_reset();
            Sce_camera_script = Scene35_camera_script;
            *(u8 **)(scene + 0xA4) = Scene35_cue_tbl;
            Screen_fade_start(1);
            scene[5] = 1;
        }
        break;
    case 1:
        if (Screen_fade_state == 0) {
            scene[0xA] &= 0x7F;
            scene[5]++;
        }
    case 2:
        (*(void (**)(u8 *))(*(u8 **)(scene + 0xA4) + 4))(scene);
        flags = scene[0xA];
        if (!(flags & 0x80) && (flags & 1)) {
            scene[0xA] = flags | 2;
            Screen_fade_start(8);
            scene[5] = 0;
            scene[4]++;
        }
        Sce_camera_move();
        break;
    case 3:
        (*(void (**)(u8 *))(*(u8 **)(scene + 0xA4) + 4))(scene);
        Sce_camera_move();
        break;
    case 4:
        if (scene[8] != 0xFF) {
            (*(void (**)(u8 *))(*(u8 **)(scene + 0xA4) + 4))(scene);
            flags = scene[0xA];
            if (!(flags & 0x80) && (flags & 1)) {
                Screen_fade_start(8);
                scene[5] = 0;
                scene[4]++;
            }
        } else {
            scene[5] = 0;
            scene[4]++;
        }
        Sce_camera_move();
        break;
    }
    if (Sce_skip_check() != 0) {
        scene[0xA] |= 1;
    }
    Sce_cue_update();
}

M2C_UNK Cd_read_comb();
s32 Cd_read_sync2();

/* Last step of the scene: after the fade, places the player, puts the camera back to normal, stops the
   stream and frees the scene's objects. After a skip it also reads file 0xB0, which a cue would have read.
   Then asks for area 3 of stage 0x17 and ends the scene. */
void Scene35_end(u8 *scene) {
    u8 *player = (u8 *)&Player_work;

    switch (scene[5]) {
    case 0:
        if (Screen_fade_state == 0) {
            Player_mode = 3;
            Player_action = 1;
            Player_place_y = -0x5C1;
            Player_place_x = 0;
            Player_place_z = 0;
            Player_place_y_fixed = 0xFA3F0000;
            Player_place_x_fixed = 0;
            Player_place_z_fixed = 0;
            Player_place_rot_z = 0;
            Player_place_rot_x = 0;
            Player_place_heading = 0x800;
            Player_place_anim = 0;
            D_800B5318 = 0;
            D_800B5319 = 0;
            Player_status_flag |= 0x10;
            Draw_scale_1();
            Camera_mode = 1;
            Camera_reset();
            Cd_xa_control(0, 1, 0);
            if (scene[0xA] & 2) {
                Cd_read_comb(0xB0);
            }
            scene[5]++;
        }
        break;
    case 1:
        Pl_control_return(player);
        D_800B5226 = 0;
        *player &= ~3;
        Obj_work_flag_change(0x5E, 0x80);
        if (scene[0xA] & 2) {
            scene[5] = 2;
        } else {
            scene[5] = 3;
        }
        break;
    case 2:
        if (Cd_read_sync2() == 0) {
            scene[5]++;
        }
        break;
    case 3:
        Area_change_state = -1;
        Area_change_stage_no = 0x17;
        Area_change_area_no = 3;
        Area_change_pos_y = -0x5C1;
        Area_change_pos = 0;
        Area_change_pos_z = 0;
        Area_change_heading = 0x800;
        Area_change_pos_from_list = 0;
        Area_change_fade_out = 0xFF;
        Area_change_fade_in = 0xFF;
        Player_status_flag |= 0x40;
        scene[0] = 0;
        break;
    }
}

/* Cue routine: one frame into the cue, sets action 1 on the scene's slot 0 actor and mode 2 on its slot 1
   actor. */
void Scene35_cue_0_0(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 1) {
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 9) = 1;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x28), s8 *, 8) = 2;
    }
}

void Scene35_face_a_set(s32 index);
void Scene35_face_b_set(s32 index);
s32 Scene35_face_step();

/* Cue routine: on its first frame places the slot 1 actor (mode 3), the player and the slot 0 actor and
   starts both face tracks; 30 frames in, changes the face scripts. Each frame draws the darkening tile and
   steps the player's face. */
void Scene35_cue_0_1(u8 *scene) {
    if (*(s32 *)(scene + 0x10) == 0) {
        u8 *actor1 = *(u8 **)(scene + 0x28);
        u8 *actor0;

        *(s16 *)(actor1 + 0x14) = 0;
        *(s16 *)(actor1 + 0x16) = -0x400;
        *(s16 *)(actor1 + 0x18) = 0;
        *(s32 *)(actor1 + 0x1C) = 0;
        *(s32 *)(actor1 + 0x20) = -0x4000000;
        *(s32 *)(actor1 + 0x24) = 0;
        *(s16 *)(actor1 + 0x54) = 0;
        *(s16 *)(actor1 + 0x56) = 0;
        *(s16 *)(actor1 + 0x58) = 0;
        actor1[8] = 3;
        Player_mode = 3;
        Player_action = 1;
        Player_place_x = 0;
        Player_place_y = -0x5C1;
        Player_place_z = -0x100;
        Player_place_x_fixed = 0;
        Player_place_y_fixed = -0x5C10000;
        Player_place_z_fixed = -0x1000000;
        Player_place_rot_x = Player_place_rot_z = 0;
        Player_place_heading = 0x400;
        Player_place_anim = 0x81;
        Player_status_flag |= 0x10;
        Scene35_face_a_set(0);
        Scene35_face_b_set(0);
        actor0 = *(u8 **)(scene + 0x24);
        *(s16 *)(actor0 + 0x14) = -0x1000;
        *(s16 *)(actor0 + 0x16) = -0x1400;
        *(s16 *)(actor0 + 0x18) = 0x1000;
        *(s32 *)(actor0 + 0x1C) = -0x10000000;
        *(s32 *)(actor0 + 0x20) = -0x14000000;
        *(s32 *)(actor0 + 0x24) = 0x10000000;
        *(s16 *)(actor0 + 0x54) = 0;
        *(s16 *)(actor0 + 0x56) = 0;
        *(s16 *)(actor0 + 0x58) = 0;
        actor0[9] = 0;
        scene[0xB] = 0;
        scene[6] = 0;
    } else if (*(s32 *)(scene + 0x10) == 0x1E) {
        Scene35_face_a_set(2);
        Scene35_face_b_set(2);
    }
    Scene35_darken_draw(scene);
    Scene35_face_step(&Player_work);
}

M2C_UNK Scene35_face_step(void *);

/* Cue routine: changes the player's animation at frame 25 and the face scripts at frames 25, 35, 45 and 65
   of the cue. Each frame draws the darkening tile and steps the player's face. */
void Scene35_cue_0_2(u8 *scene) {
    switch (*(s32 *)(scene + 0x10)) {
    case 0x19:
        Player_place_anim = 0x82;
        Scene35_face_b_set(3);
        break;
    case 0x23:
        Scene35_face_a_set(2);
        Scene35_face_b_set(1);
        break;
    case 0x2D:
        Scene35_face_b_set(3);
        break;
    case 0x41:
        Scene35_face_b_set(1);
        break;
    }
    Scene35_darken_draw(scene);
    Scene35_face_step(&Player_work);
}

extern u8 Player_place_anim;
extern u8 D_80121A6C[];
extern M2C_UNK Area_change_work;
void Scene35_area_change(M2C_UNK *, s32);

/* Cue routine: on its first frame hides the player and the slot 0 and 1 actors, spawns two more and asks for
   area 1 of the stage at the player's position. On the second frame starts event work kind 6 (its job was
   not read). */
void Scene35_cue_0_3(u8 *scene) {
    u8 *event;

    if (*(s32 *)(scene + 0x10) == 0) {
        Player_place_anim = 0;
        *(s8 *)&Player_work &= ~2;
        **(s8 **)(scene + 0x28) &= ~2;
        **(s8 **)(scene + 0x24) &= ~2;
        Sce_actor_spawn((M2C_UNK *)D_80121A6C);
        Sce_actor_spawn((M2C_UNK *)(D_80121A6C + 0x14));
        Scene35_area_change(&Area_change_work, 1);
    } else if (*(s32 *)(scene + 0x10) == 1) {
        event = Eve_work_alloc();
        if (event != NULL) {
            event[0] = 1;
            event[2] = 6;
            event[0xF] = 0;
        }
    }
}

/* Does nothing. */
void Scene35_cue_0_4(void) {
}

/* Does nothing. */
void Scene35_cue_0_5(void) {
}

typedef struct {
    u8 flags;
    u8 pad1[8 - 1];
    u8 routine;
} SceneActor_8011865C;

typedef struct {
    u8 pad0[5];
    u8 phase, step;
    u8 pad7[0xA - 7];
    u8 flags;
    u8 padB[0x10 - 0xB];
    s32 timer;
    u8 pad14[0x24 - 0x14];
    SceneActor_8011865C *first, *second;
    s32 third, fourth;
} Scene_8011865C;

/* Cue routine of a cue with no end: shows the player and the slot 0 and 1 actors, puts the slot 1 actor in
   mode 4, frees slots 2 and 3, asks for area 3, reads file 0xB0 and starts a streamed sound. When the
   drive reports reading, plays two sounds and moves to the next cue. Skipping is held off from its first
   frame. */
void Scene35_cue_0_6(Scene_8011865C *scene) {
    if (scene->timer == 0) {
        scene->step = 0;
    }
    switch (scene->step) {
    case 0:
        ((SceneActor_8011865C *)&Player_work)->flags |= 2;
        scene->second->flags |= 2;
        scene->second->routine = 4;
        scene->first->flags |= 2;
        Big_actor_free(scene->third);
        Actor_free(scene->fourth);
        scene->third = 0;
        scene->fourth = 0;
        Scene35_area_change(&Area_change_work, 3);
        scene->flags |= 0x80;
        Sound_call(0x181, 0, 0);
        Sound_call(0x183, 0, 0);
        scene->step++;
        break;
    case 1:
        if (scene->timer == 0x14) {
            Cd_read_comb(0xB0);
            scene->phase = 3;
            scene->step++;
        }
        break;
    case 2:
        if (scene->timer == 0x5A) {
            scene->step++;
        }
        break;
    case 3:
        if (Cd_read_sync2() == 0) {
            Cd_xa_play(0x20010004);
            scene->step++;
        }
        break;
    case 4:
        if (Cd_reading_check() != 0) {
            Sound_call(0x182, 0, 0);
            Sound_call(0x184, 0, 0);
            scene->step = 0;
            Sce_cue_next();
        }
        break;
    }
}

extern M2C_UNK D_80121A94;

/* Cue routine, one frame in: lets the scene be skipped again (substep 4), hides the player and the slot 1
   actor, frees the slot 0 big actor, spawns a new actor and asks for area 2 of the stage. */
void Scene35_cue_1_0(u8 *scene) {
    if (*(s32 *)(scene + 0x10) == 1) {
        scene[5] = 4;
        scene[0xA] &= 0x7F;
        *(s8 *)&Player_work &= ~2;
        **(s8 **)(scene + 0x28) &= ~2;
        Big_actor_free(*(s32 *)(scene + 0x24));
        Sce_actor_spawn(&D_80121A94);
        Scene35_area_change(&Area_change_work, 2);
    }
}

/* Does nothing. */
void Scene35_cue_1_1(void) {
}

/* Does nothing. */
void Scene35_cue_1_2(void) {
}

M2C_UNK Sce_actor_spawn(M2C_UNK *);
extern M2C_UNK D_80121AA8;

/* Cue routine: spawns one scene actor on the first frame of the cue. */
void Scene35_cue_1_3(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        Sce_actor_spawn(&D_80121AA8);
    }
}

M2C_UNK Big_actor_free(s32);

/* Cue routine: frees the big actor in scene slot 5 on the first frame of the cue. */
void Scene35_cue_1_4(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        Big_actor_free(M2C_FIELD(scene, s32 *, 0x38));
    }
}

M2C_UNK Screen_fade_start(M2C_UNK);

/* Cue routine: 340 frames into the cue, holds off skipping and starts the screen fade to black (0xA). */
void Scene35_cue_1_5(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x154) {
        M2C_FIELD(scene, u8 *, 0xA) = (u8) (M2C_FIELD(scene, u8 *, 0xA) | 0x80);
        Screen_fade_start(0xA);
    }
}

/* Asks for area `room` of stage 0x17 with the player kept at the same position and heading, and no screen
   fades. The first argument is not used. */
void Scene35_area_change(M2C_UNK *unused, s32 room) {
    extern s16 Player_place_x, Player_place_y, Player_place_z, Player_place_heading;
    extern s16 Area_change_pos;
    extern s16 Area_change_pos_y;
    extern s16 Area_change_pos_z;
    extern s16 Area_change_heading;
    extern s8 Area_change_state;
    extern u8 Area_change_pos_from_list;
    extern u8 Area_change_stage_no;
    extern u8 Area_change_area_no;
    extern u8 Area_change_fade_in;
    extern u8 Area_change_fade_out;

    Area_change_area_no = room;
    Area_change_state = -1;
    Area_change_stage_no = 0x17;
    Area_change_pos_from_list = 0;
    Area_change_fade_out = 0xFF;
    Area_change_fade_in = 0xFF;
    Area_change_pos = (u16)Player_place_x;
    Area_change_pos_y = (u16)Player_place_y;
    Area_change_pos_z = (u16)Player_place_z;
    Area_change_heading = (u16)Player_place_heading;
}

/* Draws a full-screen tile that is subtracted from the picture, so the screen darkens. Its level is byte
   0xB of the record passed in, which climbs by 1 a call up to 30. */
void Scene35_darken_draw(void *scene) {
    typedef struct { u32 addr; u8 r0, g0, b0, code; s16 x0, y0, w, h; } Tile_801189F0;
    extern u8 *Draw_buf_now;
    void SetDrawMode();
    u8 *work = scene;
    Tile_801189F0 *tile = *(Tile_801189F0 **)0x1F800070;
    u8 *packet;
    u8 *mode;

    ((u8 *)tile)[3] = 3;
    tile->code = 0x60;
    tile->w = 0x140;
    tile->y0 = 0;
    tile->x0 = 0;
    tile->h = 0xF0;
    tile->code |= 2;
    if (work[0xB] < 0x1E) {
        tile->r0 = tile->g0 = tile->b0 = work[0xB];
        work[0xB]++;
    } else {
        tile->r0 = tile->g0 = tile->b0 = 0x1E;
    }
    packet = *(u8 **)0x1F800070;
    mode = packet + 0x28;
    *(u8 **)0x1F800070 = mode;
    SetDrawMode(mode, 0, 0, 0x4F, 0);
    *(u8 **)0x1F800070 += 0x28;
    {
        typedef struct { u32 addr : 24, len : 8; } Link_801189F0;

        ((Link_801189F0 *)tile)->addr = ((Link_801189F0 *)(Draw_buf_now + 0x74))->addr;
        ((Link_801189F0 *)(Draw_buf_now + 0x74))->addr = (u32)tile;
        ((Link_801189F0 *)(packet + 0x28))->addr = ((Link_801189F0 *)(Draw_buf_now + 0x74))->addr;
        ((Link_801189F0 *)(Draw_buf_now + 0x74))->addr = (u32)mode;
    }
}

extern s32 Scene35_face_a_tbl[];
extern struct { s32 script; s32 pad; s8 a, b, c; } D_80122B78;

/* Starts face script `index` on one face track: picks the script and sets the track's picture and position
   to 0. */
void Scene35_face_a_set(s32 index) {
    D_80122B78.c = 0;
    D_80122B78.b = 0;
    D_80122B78.a = 0;
    D_80122B78.script = Scene35_face_a_tbl[index];
}

extern s32 Scene35_face_b_tbl[];
extern struct { s32 script; u8 pad[3]; s8 a, b, c; } D_80122B7C;

/* Selects a script table and resets its three counters. */
void Scene35_face_b_set(s32 index) {
    D_80122B7C.c = 0;
    D_80122B7C.b = 0;
    D_80122B7C.a = 0;
    D_80122B7C.script = Scene35_face_b_tbl[index];
}

#include "stage_face_80118bb4.h"
/* Steps the two face tracks one entry along their scripts (0x7E holds, 0x7F starts over) and writes their
   picture numbers to bytes 0x168 and 0x169 of the object passed in, which callers give as the player. */
M2C_UNK Scene35_face_step(void *object) {
    u8 *player = object;
    Face_80118BB4 *face = (Face_80118BB4 *)&D_80122B78;
    s8 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].prev = face->track[0].frame = face->frames[0][face->track[0].index];
    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].prev = face->track[1].frame = face->frames[1][face->track[1].index];
    player[0x168] = face->track[0].frame;
    player[0x169] = face->track[1].frame;
}

/* Scene 0x36: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene36_main(u8 *scene) {
    Scene36_step_tbl[scene[0x4]](scene);
}

/* Step 0 of the scene (byte 4): frees the live actors, big actors, shots and effects below kind 0x80, sets
   up the lead-in camera and two scene actors with skipping held off, takes the player's control, places
   the player on the slot 0 actor and fades in from black. When the fade is over, starts a streamed sound
   and goes to the next step. */
void Scene36_cue_start(u8 *scene) {
    extern u8 D_80121FE8[], D_80121FFC[], D_80122088[], D_801220D4[];
    extern s16 Screen_fade_state;
    extern M2C_UNK *Sce_camera_script;
    M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);
    M2C_UNK Sce_camera_start(M2C_UNK, M2C_UNK, M2C_UNK);
    s32 Pl_control_take_try(void *);
    M2C_UNK Screen_fade_start(M2C_UNK);
    M2C_UNK Cd_xa_play(M2C_UNK);
    s32 Sce_skip_check();
    M2C_UNK Sce_actor_spawn(M2C_UNK *);
    M2C_UNK Sce_camera_move();
    M2C_UNK Sce_cue_update();
    u8 *player = (u8 *)&Player_work;

    switch (scene[5]) {
    case 0:
        ((void (*)(s32, s32))Obj_work_flag_change)(0x5E, 0x80);
        ((void (*)(s32, s32, s32))Sce_camera_start)(0, 0, 0);
        Sce_camera_script = (M2C_UNK *)D_80122088;
        *(u8 **)(scene + 0xA4) = D_801220D4;
        *(s32 *)(scene + 0xC) = 0;
        ((void (*)(void *))Sce_actor_spawn)(D_80121FE8);
        scene[0xA] = 0x80;
        scene[5]++;
        break;
    case 1:
        ((void (*)(void *))Sce_actor_spawn)(D_80121FFC);
        scene[5]++;
    case 2:
        if (((s32 (*)(void *))Pl_control_take_try)(player) != 0) {
            player[8] = 3;
            player[9] = 1;
            player[0x76] = 1;
            player[0x74] = 0;
            player[0xBD] |= 0x10;
            player[0] |= 3;
            *(s32 *)(player + 0xC0) = *(s32 *)(scene + 0x24);
            *(s16 *)(player + 0x43A) = -0x29C1;
            *(s16 *)(player + 0x43C) = -0x100;
            *(s32 *)(player + 0x42C) = 0xD63F0000;
            *(s32 *)(player + 0x430) = 0xFF000000;
            *(s16 *)(player + 0x442) = 0x400;
            *(s16 *)(player + 0x438) = 0;
            *(s32 *)(player + 0x428) = 0;
            *(s16 *)(player + 0x440) = 0;
            *(s16 *)(player + 0x444) = 0;
            player[0x448] = 0x30;
            ((void (*)(s32))Screen_fade_start)(1);
            scene[5]++;
        }
        break;
    case 3:
        if (*(s16 *)&Screen_fade_state == 0) {
            ((void (*)(s32))Cd_xa_play)(0x20010006);
            scene[5] = 0;
            scene[6] = 0;
            scene[7] = 0;
            scene[4]++;
        }
        break;
    }
    if (((s32 (*)(void))Sce_skip_check)() != 0) {
        scene[0xA] |= 1;
    }
    ((void (*)(void))Sce_camera_move)();
    ((void (*)(void))Sce_cue_update)();
}

extern u8 Scene36_camera_script[];
extern u8 Scene36_cue_tbl[];

/* Step 1 of the scene: once the drive reports reading, loads the camera script and cue list, then runs the
   current cue's routine each frame. In substep 1 a skip sets bit 1 of byte 0xA and goes to the next step.
   Substep 2 runs the cue with no skip. In substep 3 a skip or the end of the cue list goes to the next
   step without that bit. */
void Scene36_cue_run(u8 *scene) {
    extern M2C_UNK *Sce_camera_script;

    switch (scene[5]) {
    case 0:
        Sce_camera_move();
        if (Cd_reading_check()) {
            Sce_cue_reset();
            Sce_camera_script = (M2C_UNK *)Scene36_camera_script;
            *(u8 **)(scene + 0xA4) = Scene36_cue_tbl;
            scene[5] = 1;
            scene[0xA] &= 0x7F;
        }
        break;
    case 1:
        (*(void (**)(u8 *))(*(u8 **)(scene + 0xA4) + 4))(scene);
        if (!(scene[0xA] & 0x80) && (scene[0xA] & 1)) {
            scene[0xA] |= 2;
            Screen_fade_start(8);
            scene[5] = 0;
            scene[4]++;
        }
        Sce_camera_move();
        break;
    case 2:
        (*(void (**)(u8 *))(*(u8 **)(scene + 0xA4) + 4))(scene);
        Sce_camera_move();
        break;
    case 3:
        if (scene[8] != 0xFF) {
            (*(void (**)(u8 *))(*(u8 **)(scene + 0xA4) + 4))(scene);
            if (!(scene[0xA] & 0x80) && (scene[0xA] & 1)) {
                Screen_fade_start(8);
                scene[5] = 0;
                scene[4]++;
            }
        } else {
            scene[5] = 0;
            scene[4]++;
        }
        Sce_camera_move();
        break;
    }
    if (Sce_skip_check()) {
        scene[0xA] |= 1;
    }
    Sce_cue_update();
}

extern s8 Player_mode, Player_action, D_800B5226;
M2C_UNK Cd_read_comb(M2C_UNK);
M2C_UNK Draw_scale_1();
M2C_UNK Camera_reset();
M2C_UNK Pl_control_return(void *);

/* Last step of the scene: after the fade, places the player, puts the camera back to normal, stops the
   stream and frees the scene's objects. After a skip it also reads file 0xB1, which a cue would have read.
   Then asks for area 3 of stage 0x17 and ends the scene. */
void Scene36_end(u8 *scene) {
    u8 *player = (u8 *)&Player_work;

    switch (scene[5]) {
    case 0:
        if (Screen_fade_state == 0) {
            Player_mode = 3;
            Player_action = 1;
            Player_place_y = -0x5C1;
            Player_place_y_fixed = -0x5C10000;
            Player_place_x = 0;
            Player_place_z = 0;
            Player_place_x_fixed = 0;
            Player_place_z_fixed = 0;
            Player_place_rot_z = 0;
            Player_place_rot_x = 0;
            Player_place_heading = 0x800;
            Player_place_anim = 0;
            Player_status_flag |= 0x10;
            Draw_scale_1();
            Camera_mode = 1;
            Camera_reset();
            Cd_xa_control(0, 1, 0);
            if (scene[0xA] & 2) {
                Cd_read_comb(0xB1);
            }
            scene[5]++;
        }
        break;
    case 1:
        Pl_control_return(player);
        *player &= 0xFC;
        D_800B5226 = 0;
        Obj_work_flag_change(0x5E, 0x80);
        if (scene[0xA] & 2) {
            scene[5] = 2;
        } else {
            scene[5] = 3;
        }
        break;
    case 2:
        if (Cd_read_sync2() == 0) {
            scene[5]++;
        }
        break;
    case 3:
        Area_change_state = -1;
        Area_change_stage_no = 0x17;
        Area_change_area_no = 3;
        Area_change_pos_y = -0x5C1;
        Area_change_pos = 0;
        Area_change_pos_z = 0;
        Area_change_heading = 0x800;
        Area_change_pos_from_list = 0;
        Area_change_fade_out = 0xFF;
        Area_change_fade_in = 0xFF;
        Player_status_flag |= 0x40;
        scene[0] = 0;
        break;
    }
}

/* Does nothing. */
void Scene36_cue_0_0(void) {
}

/* Does nothing. */
void Scene36_cue_0_1(void) {
}

extern u8 D_80122010[];

/* Cue routine: on its first frame hides the player and the slot 0 and 1 actors, spawns two more and asks for
   area 1 of the stage at the player's position. On the second frame starts event work kind 6 (its job was
   not read). */
void Scene36_cue_0_2(u8 *scene) {
    u8 *event;

    if (*(s32 *)(scene + 0x10) == 0) {
        Player_place_anim = 0;
        *(s8 *)&Player_work &= ~2;
        **(s8 **)(scene + 0x24) &= ~2;
        **(s8 **)(scene + 0x28) &= ~2;
        Sce_actor_spawn((M2C_UNK *)D_80122010);
        Sce_actor_spawn((M2C_UNK *)(D_80122010 + 0x14));
        Scene36_area_change(&Area_change_work, 1);
    } else if (*(s32 *)(scene + 0x10) == 1) {
        event = Eve_work_alloc();
        if (event != NULL) {
            event[0] = 1;
            event[2] = 6;
            event[0xF] = 0;
        }
    }
}

void Scene36_area_change(M2C_UNK *unused, s32 room);

/* Cue routine, first frame: shows the player and the slot 0 and 1 actors, moves the slot 0 actor to its next
   mode, frees slots 2 and 3 and asks for area 3 of the stage. */
void Scene36_cue_0_3(u8 *scene) {
    u8 *actor0 = *(u8 **)(scene + 0x24);
    u8 *actor1;

    if (*(s32 *)(scene + 0x10) == 0) {
        *(u8 *)&Player_work |= 2;
        actor0[0] |= 2;
        actor0[8]++;
        actor1 = *(u8 **)(scene + 0x28);
        actor1[0] |= 2;
        Big_actor_free(*(s32 *)(scene + 0x2C));
        Actor_free(*(s32 *)(scene + 0x30));
        *(s32 *)(scene + 0x2C) = 0;
        *(s32 *)(scene + 0x30) = 0;
        Scene36_area_change(&Area_change_work, 3);
    }
}

/* Cue routine: on its first frame moves the slot 0 actor to its next mode. */
void Scene36_cue_0_4(void *scene) {
    void *actor0;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        actor0 = M2C_FIELD(scene, void **, 0x24);
        M2C_FIELD(actor0, u8 *, 0x8) = (u8) (M2C_FIELD(actor0, u8 *, 0x8) + 1);
    }
}

RODATA_FILE(13);

typedef struct {
    s8 flags;
    u8 pad1[8 - 1];
    u8 routine;
    u8 pad9[0x14 - 9];
    s16 x, y, z, pad1A;
    s32 fixedX, fixedY, fixedZ;
} SceneActor_80119474;

typedef struct {
    u8 pad0[5];
    u8 phase, step;
    u8 pad7[0xA - 7];
    u8 flags;
    u8 padB[0x10 - 0xB];
    s32 timer;
    u8 pad14[0x24 - 0x14];
    SceneActor_80119474 *first, *second;
} Scene_80119474;

/* Cue routine of a cue with no end: hides the player and the slot 0 actor and places the slot 1 actor;
   fades to white after 80 frames, then frees the big actors, and from frame 180 reads file 0xB1 and starts
   a streamed sound. When the drive reports reading, fades in from white and moves to the next cue. */
void Scene36_cue_0_5(Scene_80119474 *scene) {
    SceneActor_80119474 *second;

    switch (scene->step) {
    case 0:
        ((SceneActor_80119474 *)&Player_work)->flags &= ~2;
        scene->first->flags &= ~2;
        scene->first->routine++;
        second = scene->second;
        second->x = -0x1000;
        second->y = -0x2800;
        second->z = 0x400;
        second->fixedX = -0x1000 << 16;
        second->fixedY = -0x2800 << 16;
        second->fixedZ = 0x400 << 16;
        scene->step++;
        break;
    case 1:
        if (scene->timer == 0x50) {
            scene->flags |= 0x80;
            Screen_fade_start(0xE);
            scene->phase = 2;
            scene->step++;
        }
        break;
    case 2:
        if (Screen_fade_state == 0) {
            Obj_work_flag_change(4, 0x80);
            scene->second = 0;
            scene->step++;
        }
        break;
    case 3:
        if (scene->timer >= 0xB4) {
            scene->step++;
        }
        break;
    case 4:
        Cd_read_comb(0xB1);
        scene->step++;
        break;
    case 5:
        if (Cd_read_sync2() == 0) {
            Cd_xa_play(0x20010007);
            scene->step++;
        }
        break;
    case 6:
        if (Cd_reading_check() != 0) {
            scene->step = 0;
            Screen_fade_start(7);
            Sce_cue_next();
        }
        break;
    }
}

extern M2C_UNK D_80122038;

/* Cue routine: spawns a scene actor, then when no screen fade is running sets substep 3 and lets the scene be
   skipped again. Byte 6 is its step. */
void Scene36_cue_1_0(u8 *scene) {
    switch (scene[6]) {
    case 0:
        Sce_actor_spawn(&D_80122038);
        scene[6]++;
        break;
    case 1:
        if (Screen_fade_state == 0) {
            scene[5] = 3;
            scene[0xA] &= 0x7F;
        }
        break;
    case 2:
        break;
    }
}

M2C_UNK Sce_actor_spawn(M2C_UNK *);
void Scene36_area_change(M2C_UNK *unused, s32 room);
extern M2C_UNK Area_change_work;
extern M2C_UNK D_8012204C;

/* Cue routine, first frame: hides the slot 1 actor, spawns another scene actor and asks for area 0 of the
   stage. */
void Scene36_cue_1_1(void *scene) {
    u8 *actor1Flags;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        actor1Flags = M2C_FIELD(scene, u8 **, 0x28);
        *actor1Flags &= 0xFD;
        Sce_actor_spawn(&D_8012204C);
        Scene36_area_change(&Area_change_work, 0);
    }
}

M2C_UNK Sce_actor_spawn(M2C_UNK *);
extern M2C_UNK D_80122074;

/* Cue routine: spawns one scene actor on the first frame of the cue. */
void Scene36_cue_1_2(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        Sce_actor_spawn(&D_80122074);
    }
}

M2C_UNK Sce_actor_spawn(M2C_UNK *);
extern M2C_UNK D_80122060;

/* Cue routine: spawns one scene actor on the first frame of the cue. */
void Scene36_cue_1_3(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        Sce_actor_spawn(&D_80122060);
    }
}

/* Does nothing. */
void Scene36_cue_1_4(void) {
}

M2C_UNK Screen_fade_start(M2C_UNK);
M2C_UNK Big_actor_free(s32);
void Scene36_area_change(M2C_UNK *unused, s32 room);

/* Cue routine: on its first frame frees the big actors in slots 2 to 4, places and shows the slot 1 actor
   and asks for area 3 of the stage. 200 frames in, holds off skipping and starts the screen fade to black
   (0xA). */
void Scene36_cue_1_5(void *scene) {
    void *actor1;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        Big_actor_free(M2C_FIELD(scene, s32 *, 0x2C));
        M2C_FIELD(scene, s32 *, 0x2C) = 0;
        Big_actor_free(M2C_FIELD(scene, s32 *, 0x30));
        M2C_FIELD(scene, s32 *, 0x30) = 0;
        Big_actor_free(M2C_FIELD(scene, s32 *, 0x34));
        actor1 = M2C_FIELD(scene, void **, 0x28);
        M2C_FIELD(scene, s32 *, 0x34) = 0;
        M2C_FIELD(actor1, s16 *, 0x16) = -0x100;
        M2C_FIELD(actor1, s16 *, 0x14) = 0;
        M2C_FIELD(actor1, s16 *, 0x18) = 0;
        M2C_FIELD(actor1, s32 *, 0x1C) = 0;
        M2C_FIELD(actor1, s32 *, 0x20) = 0xFF000000;
        M2C_FIELD(actor1, s32 *, 0x24) = 0;
        M2C_FIELD(actor1, u8 *, 0) = (u8) (M2C_FIELD(actor1, u8 *, 0) | 2);
        Scene36_area_change(&Area_change_work, 3);
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0xC8) {
        M2C_FIELD(scene, u8 *, 0xA) = (u8) (M2C_FIELD(scene, u8 *, 0xA) | 0x80);
        Screen_fade_start(0xA);
    }
}

/* Asks for area `room` of stage 0x17 with the player kept at the same position and heading, and no screen
   fades. The first argument is not used. */
void Scene36_area_change(M2C_UNK *unused, s32 room) {
    extern s16 Player_place_x, Player_place_y, Player_place_z, Player_place_heading;
    extern s16 Area_change_pos;
    extern s16 Area_change_pos_y;
    extern s16 Area_change_pos_z;
    extern s16 Area_change_heading;
    extern s8 Area_change_state;
    extern u8 Area_change_pos_from_list;
    extern u8 Area_change_stage_no;
    extern u8 Area_change_area_no;
    extern u8 Area_change_fade_in;
    extern u8 Area_change_fade_out;

    Area_change_area_no = room;
    Area_change_state = -1;
    Area_change_stage_no = 0x17;
    Area_change_pos_from_list = 0;
    Area_change_fade_out = 0xFF;
    Area_change_fade_in = 0xFF;
    Area_change_pos = (u16)Player_place_x;
    Area_change_pos_y = (u16)Player_place_y;
    Area_change_pos_z = (u16)Player_place_z;
    Area_change_heading = (u16)Player_place_heading;
}

extern s32 Scene37_face_a_tbl[];
extern s32 D_80122B90;
extern s8 D_80122B88[];

/* Starts face script `index` on one face track: picks the script and sets the track's picture and position
   to 0. */
void Scene37_face_a_set(s32 index) {
    D_80122B88[2] = 0;
    D_80122B88[1] = 0;
    D_80122B88[0] = 0;
    D_80122B90 = Scene37_face_a_tbl[index];
}

extern s32 Scene37_face_b_tbl[];
extern s32 D_80122B94;
extern s8 D_80122B8B[];

/* Starts face script `index` on one face track: picks the script and sets the track's picture and position
   to 0. */
void Scene37_face_b_set(s32 index) {
    D_80122B8B[2] = 0;
    D_80122B8B[1] = 0;
    D_80122B8B[0] = 0;
    D_80122B94 = Scene37_face_b_tbl[index];
}

#include "stage_face_pair_b.h"
/* Steps the two face tracks one entry along their scripts (0x7E holds, 0x7F starts over) and writes their
   picture numbers to the player's bytes 0x168 and 0x169. */
void Scene37_face_step(void) {
    u8 *player = (u8 *) &Player_work;
    FacePairB *face = (FacePairB *) &D_80122B88;
    s8 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].prev = face->track[0].frame = face->frames[0][face->track[0].index];
    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].prev = face->track[1].frame = face->frames[1][face->track[1].index];
    player[0x168] = face->track[0].frame;
    player[0x169] = face->track[1].frame;
}

extern s16 Area_change_pos;
extern s16 Area_change_pos_y;
extern s16 Area_change_pos_z;
extern s16 Area_change_heading;
extern s8 Area_change_state;
extern u8 Area_change_pos_from_list;
extern u8 Area_change_stage_no;
extern u8 Area_change_area_no;
extern u8 Area_change_fade_in;
extern u8 Area_change_fade_out;

/* Asks for area `index` of stage 0x17 with position and heading 0 and no screen fades. */
void Scene37_area_change(u8 index) {
    Area_change_state = -1;
    Area_change_stage_no = 23;
    Area_change_area_no = index;
    Area_change_pos = 0;
    Area_change_pos_y = 0;
    Area_change_pos_z = 0;
    Area_change_heading = 0;
    Area_change_pos_from_list = 0;
    Area_change_fade_out = 0xFF;
    Area_change_fade_in = 0xFF;
}

M2C_UNK SetDrawMode(void *, s32, s32, s32, s32);

/* Draws a full-screen tile that is subtracted from the picture and flickers. On most frames it takes
   nothing from red, so the screen turns dark red; every 4th frame (every 8th while bit 4 of the frame
   counter is set) it darkens all three colours alike. */
M2C_UNK Scene37_flicker_draw() {
    FlashTile *tile;
    u8 *packet;
    u8 *mode;
    u16 frame;

    tile = *(FlashTile **)0x1F800070;
    ((u8 *)tile)[3] = 3;
    tile->code = 0x60;
    tile->w = 0x140;
    tile->y0 = 0;
    tile->x0 = 0;
    tile->h = 0xF0;
    frame = *(u16 *)0x1F800002;
    if (frame & 0x10) {
        if (frame & 7) {
            tile->r0 = 0;
        } else {
            tile->r0 = 0x64;
        }
    } else {
        if (frame & 3) {
            tile->r0 = 0;
        } else {
            tile->r0 = 0x64;
        }
    }
    tile->g0 = 0x64;
    tile->b0 = 0x64;
    tile->code |= 2;
    packet = *(u8 **)0x1F800070;
    mode = packet + 0x28;
    *(u8 **)0x1F800070 = mode;
    SetDrawMode(mode, 0, 0, 0x4F, 0);
    *(u8 **)0x1F800070 += 0x28;
    ((PrimLink *)tile)->addr = ((PrimLink *)(Draw_buf_now + 0x74))->addr;
    ((PrimLink *)(Draw_buf_now + 0x74))->addr = (u32)tile;
    ((PrimLink *)(packet + 0x28))->addr = ((PrimLink *)(Draw_buf_now + 0x74))->addr;
    ((PrimLink *)(Draw_buf_now + 0x74))->addr = (u32)mode;
}

/* Does nothing. */
void Scene37_cue_0_0(void) {
}

typedef struct { s16 x, y, z, pad; } Vec_80119BDC;
extern M2C_UNK D_801226F0;
extern Vec_80119BDC D_80122A04[];
M2C_UNK Scene37_flicker_draw();

/* Cue routine: at first asks for area 0, hides the slot 0 actor and moves it to its next mode, and spawns
   another; next frame starts three effect emitters; at frames 21 and 31 moves the slot 1 actor to its next
   mode. Draws the flicker each frame. */
void Scene37_cue_0_1(u8 *scene) {
    switch (*(s32 *)(scene + 0x10)) {
    case 0:
        Scene37_area_change(0);
        **(u8 **)(scene + 0x24) &= 0xFD;
        (*(u8 **)(scene + 0x24))[8]++;
        Sce_actor_spawn(&D_801226F0);
        Obj_work_flag_change(0x60, 0x80);
        break;
    case 1:
        Effect00_emitter_spawn((M2C_UNK *)&D_80122A04[0], 4, 1, 0x14, -3, 0);
        Effect00_emitter_spawn((M2C_UNK *)&D_80122A04[1], 5, 2, 0x14, -4, 0);
        Effect00_emitter_spawn((M2C_UNK *)&D_80122A04[2], 0xA, 3, 0x14, -6, 0);
        break;
    case 0x15:
    case 0x1F:
        (*(u8 **)(scene + 0x28))[8]++;
        break;
    }
    Scene37_flicker_draw();
}

/* Cue routine: frees the slot 1 big actor and spawns the next scene actor, then on the second frame starts
   two effect emitters. Draws the flicker each frame. */
void Scene37_cue_0_2(u8 *scene) {
    extern u8 D_80122704[];
    extern u8 D_80122A1C[];

    switch (*(s32 *)(scene + 0x10)) {
    case 0:
        Big_actor_free(*(s32 *)(scene + 0x28));
        ((void (*)(void *))Sce_actor_spawn)(D_80122704);
        Obj_work_flag_change(0x60, 0x80);
        break;
    case 1:
        ((void (*)(void *, s32, s32, s32, s32, s32))Effect00_emitter_spawn)(D_80122A1C, 0xA, 3, 0x14, -5, 0);
        ((void (*)(void *, s32, s32, s32, s32, s32))Effect00_emitter_spawn)(D_80122A1C + 8, 5, 1, 0x14, -6, 0);
        break;
    case 2:
        break;
    }
    Scene37_flicker_draw();
}

M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);
M2C_UNK Sce_actor_spawn(M2C_UNK *);
M2C_UNK Big_actor_free(s32);
M2C_UNK Effect00_emitter_spawn(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32);
M2C_UNK Scene37_flicker_draw();
extern M2C_UNK D_80122718;
extern M2C_UNK D_80122A2C;

/* Cue routine: frees the slot 2 big actor and spawns the next scene actor, starts an effect emitter on the
   second frame and moves the slot 3 actor on at frame 20. Draws the flicker each frame. */
void Scene37_cue_0_3(void *scene) {
    s32 time;
    void *actor3;

    time = M2C_FIELD(scene, s32 *, 0x10);
    switch (time) {                              /* irregular */
    case 0:
        Big_actor_free(M2C_FIELD(scene, s32 *, 0x2C));
        Sce_actor_spawn(&D_80122718);
        Obj_work_flag_change(0x60, 0x80);
        break;
    case 1:
        Effect00_emitter_spawn(&D_80122A2C, 0xA, 3, 0x14, -5, 0);
        break;
    case 20:
        actor3 = M2C_FIELD(scene, void **, 0x30);
        M2C_FIELD(actor3, u8 *, 8) = (u8) (M2C_FIELD(actor3, u8 *, 8) + 1);
        break;
    }
    Scene37_flicker_draw();
}

/* Cue routine of a cue with no end, stepped by byte 6: frees the slot 3 big actor, shows the slot 0 actor
   and asks for area 3; 170 frames in, holds off skipping and fades to white; after the fade frees the slot
   0 actor, waits 30 frames (counted in byte 0xA), spawns two actors, fades in from white and moves to the
   next cue. */
void Scene37_cue_0_4(void *work) {
    extern s32 Scene37_flags;
    extern s16 Screen_fade_state;
    extern u8 D_80122740[];
    void Sce_cue_next();
    u8 *scene = work;

    switch (scene[6]) {
    case 0:
        Big_actor_free(*(s32 *)(scene + 0x30));
        Scene37_area_change(3);
        **(u8 **)(scene + 0x24) |= 2;
        (*(u8 **)(scene + 0x24))[8]++;
        Obj_work_flag_change(0x60, 0x80);
        scene[6]++;
        break;
    case 1:
        if (*(s32 *)(scene + 0x10) == 0xAA) {
            Scene37_flags |= 0x80;
            Screen_fade_start(0xF);
            scene[6]++;
        }
        break;
    case 2:
        if (Screen_fade_state == 0) {
            Big_actor_free(*(s32 *)(scene + 0x24));
            scene[0xA] = 0x1E;
            scene[6]++;
        }
        break;
    case 3:
        if (scene[0xA] != 0) {
            scene[0xA]--;
        } else {
            Sce_actor_spawn((M2C_UNK *)D_80122740);
            Sce_actor_spawn((M2C_UNK *)(D_80122740 + 0x14));
            Screen_fade_start(7);
            scene[6] = 0;
            Sce_cue_next();
        }
        break;
    }
}

/* Cue routine: places the player with the right-hand weapon number set to 0, starts both face tracks, one
   effect of kind 0x12 and nine of kind 0x16. After the fade lets the scene be skipped again. Steps the
   player's face each frame. */
void Scene37_cue_0_5(u8 *scene) {
    extern s32 Scene37_flags;
    extern s16 Screen_fade_state;
    extern s8 Player_mode, Player_action, D_800B5224, D_800B5226;
    extern u8 Player_status_flag;
    extern s32 D_800B5270;
    extern u8 Player_weapon_right_no;
    extern s32 Player_place_x_fixed, Player_place_y_fixed, Player_place_z_fixed;
    extern s16 Player_place_x, Player_place_y, Player_place_z, Player_place_rot_x, Player_place_heading, Player_place_rot_z;
    extern u8 Player_place_anim;
    extern M2C_UNK Player_work;
    u8 *Effect_alloc(void);
    void Scene37_face_a_set(s32);
    void Scene37_face_b_set(s32);
    void Scene37_face_step(void);
    u8 *effect;
    s32 i;

    switch (scene[6]) {
    case 0:
        Player_mode = 3;
        Player_action = i = 1;
        Player_place_x = 0xA40;
        Player_place_y = -0x186B;
        Player_place_z = -0xB3C;
        Player_place_x_fixed = 0xA400000;
        Player_place_y_fixed = 0xE7950000;
        Player_place_z_fixed = 0xF4C40000;
        Player_place_heading = 0x800;
        Player_place_rot_x = 0;
        Player_place_rot_z = 0;
        Player_place_anim = 0x84;
        D_800B5226 = i;
        D_800B5224 = 0;
        *(u8 *)&Player_work |= 3;
        Player_status_flag |= 0x10;
        D_800B5270 = *(s32 *)(scene + 0x28);
        Player_weapon_right_no = 0;
        Scene37_face_a_set(0);
        Scene37_face_b_set(0);
        effect = Effect_alloc();
        if (effect != 0) {
            effect[0] = i;
            effect[2] = 0x12;
        }
        for (i = 0; i < 9; i++) {
            effect = Effect_alloc();
            if (effect != 0) {
                effect[0] = 1;
                effect[2] = 0x16;
                effect[0xC] = i;
            }
        }
        scene[6]++;
        break;
    case 1:
        if (Screen_fade_state == 0) {
            Scene37_flags &= ~0x80;
            scene[6]++;
        }
        break;
    case 2:
        break;
    }
    Scene37_face_step();
}

/* Cue routine: moves the slot 1 actor to its next mode on the first frame and the slot 2 actor on the
   first and at frame 30. Changes the player's face scripts at frames 10, 160 and 210 and the animation at
   160. Steps the player's face each frame. */
void Scene37_cue_0_6(u8 *scene) {
    switch (*(s32 *)(scene + 0x10)) {
    case 0:
        (*(u8 **)(scene + 0x28))[8]++;
        (*(u8 **)(scene + 0x2C))[8]++;
        break;
    case 0xA:
        ((void (*)(s32))Scene37_face_a_set)(3);
        break;
    case 0x1E:
        (*(u8 **)(scene + 0x2C))[8]++;
        break;
    case 0xA0:
        *(u8 *)&Player_place_anim = 0x83;
        ((void (*)(s32))Scene37_face_a_set)(1);
        ((void (*)(s32))Scene37_face_b_set)(1);
        break;
    case 0xD2:
        ((void (*)(s32))Scene37_face_a_set)(2);
        ((void (*)(s32))Scene37_face_b_set)(2);
        break;
    }
    ((void (*)(void))Scene37_face_step)();
}

/* Does nothing. */
void Scene37_cue_0_7(void) {
}

extern s32 Scene37_flags;
extern u8 Scene37_weapon_right_saved;
extern M2C_UNK D_801226DC, D_80122768, D_801227C4;

/* Step 0 of the scene (byte 4): hides the player, saves the right-hand weapon number and sets it to 0,
   frees the live actors, big actors, shots and effects, sets up the lead-in camera and one scene actor.
   Takes the player's control, fades in from black, then starts a streamed sound and goes to the next step.
   */
void Scene37_cue_start(u8 *scene) {
    u8 *player = (u8 *)&Player_work;

    switch (scene[5]) {
    case 0:
        *player &= 0xFD;
        Scene37_weapon_right_saved = Player_weapon_right_no;
        Player_weapon_right_no = 0;
        Obj_work_flag_change(0x7E, 0x80);
        Sce_camera_start(0, 0, 0);
        Sce_camera_script = &D_80122768;
        *(M2C_UNK **)(scene + 0xA4) = &D_801227C4;
        *(s32 *)(scene + 0xC) = 0;
        Sce_actor_spawn(&D_801226DC);
        scene[5]++;
        break;
    case 1:
        if (Pl_control_take_try(player) != 0) {
            Screen_fade_start(1);
            scene[5]++;
        }
        break;
    case 2:
        if (Screen_fade_state == 0) {
            Scene37_flags = 0;
            Cd_xa_play(0x20010005);
            scene[5] = 0;
            scene[6] = 0;
            scene[7] = 0;
            scene[4]++;
        }
        break;
    }
    Sce_camera_move();
    Sce_cue_update();
}

s32 Cd_reading_check();
s32 Sce_skip_check();
M2C_UNK Sce_camera_move();
M2C_UNK Sce_cue_update();
M2C_UNK Sce_cue_reset();
extern M2C_UNK *Sce_camera_script;
extern M2C_UNK Scene37_camera_script;
extern M2C_UNK Scene37_cue_tbl;
extern s32 Scene37_flags;

/* Step 1 of the scene: once the drive reports reading, loads the camera script and cue list, then runs the
   current cue's routine each frame. A skip (unless held off) or the end of the cue list goes to the next
   step. */
void Scene37_cue_run(void *scene) {
    u8 substep;

    substep = M2C_FIELD(scene, u8 *, 5);
    switch (substep) {                              /* irregular */
    case 0:
        Sce_camera_move();
        if (Cd_reading_check() != 0) {
            Sce_cue_reset();
            Sce_camera_script = &Scene37_camera_script;
            M2C_FIELD(scene, M2C_UNK **, 0xA4) = &Scene37_cue_tbl;
            M2C_FIELD(scene, u8 *, 5) = (u8) (M2C_FIELD(scene, u8 *, 5) + 1);
        }
        break;
    case 1:
        if (M2C_FIELD(scene, u8 *, 8) != 0xFF) {
            if ((Sce_skip_check() != 0) && !(Scene37_flags & 0x80)) {
                Scene37_flags = (s32) substep;
                M2C_FIELD(scene, u8 *, 5) = 0U;
                M2C_FIELD(scene, u8 *, 4) = (u8) (M2C_FIELD(scene, u8 *, 4) + 1);
            }
            M2C_FIELD(M2C_FIELD(scene, M2C_UNK **, 0xA4), M2C_UNK (**)(void *), 4)(scene);
        } else {
            M2C_FIELD(scene, u8 *, 5) = 0U;
            M2C_FIELD(scene, u8 *, 4) = (u8) (M2C_FIELD(scene, u8 *, 4) + 1);
        }
        Sce_camera_move();
        break;
    }
    Sce_cue_update();
}

void Sce_flag_on();
void Sce_phase_advance();

typedef struct { s8 mode; } Request_8011A574;

/* Last step of the scene: stops the stream and asks for area 8 of stage 0x1B; once the request reaches state
   2, gives the player back control and the saved weapon, advances the story phase, sets story flag 0x2A and
   ends the scene. */
void Scene37_end(u8 *scene) {
    switch (scene[5]) {
    case 0:
        Cd_xa_control(0, 1, 0);
        scene[5]++;
        break;
    case 1:
        Area_change_state = 1;
        Area_change_stage_no = 0x1B;
        Area_change_area_no = 8;
        Area_change_pos = 0x70;
        Area_change_pos_y = -1;
        Area_change_pos_z = 0xD8;
        Area_change_heading = 0xC00;
        Area_change_pos_from_list = 0;
        Area_change_fade_out = 0xA;
        Area_change_fade_in = 2;
        scene[5]++;
        break;
    case 2:
        if (((Request_8011A574 *)&Area_change_state)->mode == 2) {
            Draw_scale_1();
            Pl_control_return(&Player_work);
            D_800B5318 = 0;
            D_800B5319 = 0;
            Camera_mode = 1;
            *(u8 *)&Player_work |= 3;
            Player_weapon_right_no = Scene37_weapon_right_saved;
            Camera_reset();
            ((Request_8011A574 *)&Area_change_state)->mode++;
            Sce_phase_advance();
            Sce_flag_on(0x2A);
            scene[0] = 0;
        }
        break;
    }
}

/* Scene 0x37: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene37_main(u8 *scene) {
    Scene37_step_tbl[scene[0x4]](scene);
}
