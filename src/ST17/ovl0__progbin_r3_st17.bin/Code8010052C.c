#include "common.h"
#include "rock_neo/actor_kinds.h"
#include "rock_neo/big_actor_kinds.h"
#include "rock_neo/effect_kinds.h"
#include "rock_neo/eve_work_kinds.h"
#include "rock_neo/obj_work.h"
#include "rock_neo/part_kinds.h"
#include "rock_neo/player_work.h"
#include "rock_neo/scene_work.h"
#include "rock_neo/shot_kinds.h"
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
extern void (*Effect00_emitter_mode_tbl[])(u8 *);
extern void (*Big_actor0F_mode_tbl[])(u8 *);
extern void (*Big_actor0F_act_pass_step_tbl[])(u8 *);
extern void (*Big_actor0F_act_dive_step_tbl[])(u8 *);
extern void (*Shot00_mode_tbl[])(u8 *);
extern void (*Shot02_mode_tbl[])(u8 *);
extern void (*Effect14_variant_tbl[])(u8 *);
extern void (*Effect1A_variant_tbl[])(u8 *);
extern void (*Effect1A_v0_mode_tbl[])(u8 *);
extern void (*Effect1A_v1_mode_tbl[])(u8 *);
extern void (*Eve_work04_mode_tbl[])(u8 *);
extern void (*Eve_work0A_mode_tbl[])(u8 *);
extern void (*Eve_work0A_mode1_variant_tbl[])(u8 *);
extern void (*Eve_work1B_variant_tbl[])(u8 *);
extern void (*Scene34_step_tbl[])(u8 *);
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
void Stage_area_enter_last_none(void);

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
    extern s32 Stage_area_bg_tbl[];
    extern void *St07_area_obj_list_tbl[];
    extern void *Stage_area_exit_tbl[];
    extern Panel_8010037C Stage_area_light_tbl[];
    extern Part_8010037C Stage_block_look_tbl[];
    extern s32 Stage_area_block_look_index_tbl[];
    extern TexRect_8010037C Map_area_grids[];
    s8 *area = (s8 *)&Game_area_no;
    s32 i;
    void *placements;
    void *mapData;

    ((void (*)(s32))Bg_init)(Stage_area_bg_tbl[*area]);
    i = *area;
    SLOT_8010037C->w = Map_area_grids[i].w;
    SLOT_8010037C->h = Map_area_grids[i].h;
    SLOT_8010037C->x = Map_area_grids[i].x;
    SLOT_8010037C->y = Map_area_grids[i].y;
    SLOT_8010037C->right = SLOT_8010037C->w + SLOT_8010037C->x;
    SLOT_8010037C->bottom = SLOT_8010037C->h + SLOT_8010037C->y;
    mapData = Map_area_grids[i].data;
    ((Flag_8010037C *)&Player_weapon_mode)->on = 1;
    placements = St07_area_obj_list_tbl[i];
    SLOT_8010037C->buffer = 0x8015C000;
    SLOT_8010037C->data = mapData;
    SLOT_8010037C->table = Stage_area_exit_tbl[i];
    ((void (*)(void *, s32))Obj_list_create)(placements, *(s8 *)&Area_change_pos_from_list);
    ((void (*)(void *, void *))Area_look_load)(&Stage_block_look_tbl[Stage_area_block_look_index_tbl[*area]], &Stage_area_light_tbl[*area]);
    ((void (*)(s32))Area_map_set)(0);
    Stage_area_enter_last_none();
}
#undef SLOT_8010037C

/* Does nothing. */
void Stage_area_enter_last_none(void) {
}

extern s8 Game_story_phase;
extern s8 Game_area_no;
extern u8 Sce_area_work[];
extern void (**St07_area_run_tbl[])(void *);
/* Runs the area's own routine, picked by story phase and then area, on the area
   routine's work record. */
void Stage_event_check(void) {
    St07_area_run_tbl[Game_story_phase][Game_area_no](&Sce_area_work);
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
void St17_area3_run(SCE_AREA_WORK *work) {
    switch (work->step) {
    case 0:
        Sce_event_start(0x34);
        work->step++;
        break;
    case 1:
        if (Sce_flag_test(0x605)) {
            Sce_event_start(0x35);
            work->step++;
        }
        break;
    case 2:
        if (Sce_flag_test(0x606)) {
            Sce_event_start(0x36);
            work->step++;
        }
        break;
    case 3:
        if (Sce_flag_test(0x607)) {
            Sce_event_start(0x37);
            work->step++;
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
void Actor00_r7_main(ACTOR00_R7_WORK *actor) {
    *(Vec16_80100828 *)&actor->prev_x = *(Vec16_80100828 *)&actor->x;
    *(Vec32_80100828 *)&actor->prev_x_fixed = *(Vec32_80100828 *)&actor->x_fixed;
    *(Vec16_80100828 *)&actor->prev_pitch = *(Vec16_80100828 *)&actor->pitch;
    actor->prev_anim = actor->anim_no;
    if (actor->mode == 0) {
        actor->flags |= 2;
        Obj_model_set((s32)actor, 0);
        *(s32 *)&actor->scale_x = 0x02000200;
        *(s32 *)&actor->scale_z = 0x200;
        actor->color = 0x4210;
        actor->body_box = 0;
        actor->anim_no = 0;
        actor->prev_anim = 0xFF;
        actor->mode++;
    }
    if (actor->anim_no != actor->prev_anim) {
        Obj_anim_set(actor, actor->anim_no, 0);
    } else {
        Obj_anim_step((UpdateActor *)actor);
    }
}

/* Runs the routine for the action byte. */
void Actor00_r9_main(OBJ_WORK *obj) {
    Actor00_r9_act_tbl[obj->act](obj);
}

/* Action 0: on the first step loads the model and starts the animation whose
   number is the variant. Then each frame, by the placement's script byte: 1
   adds 1 to x, 2 takes 6 from z, 3 adds 2 to z. Keeps the previous position
   and angles after the move and advances the animation. */
void Actor00_r9_act0(UpdateActor *actor) {
    if (((u8 *)actor)[0xA] == 0) {
        *(s32 *)&((OBJ_WORK *)actor)->scale_x = 0x02000200;
        *(s32 *)&((OBJ_WORK *)actor)->scale_z = 0x42100200;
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
u8 *Actor12_spawn(ACTOR12_WORK *owner, u8 style, s32 data);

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
    *(s32 *)&((ACTOR0A_R1_WORK *)actor)->scale_x = 0x02000200;
    *(s32 *)&((ACTOR0A_R1_WORK *)actor)->scale_z = 0x42100200;
    *(s32 *)&((ACTOR0A_R1_WORK *)actor)->body_box = 0;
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

void Actor0A_r1_damage_take();
void Actor0A_r1_hit_add(s32, s32);

/* Mode 1: takes damage from the hits on the three hit spheres, then adds the
   spheres again for this frame. */
void Actor0A_r1_play(s32 actor, s32 chain) {
    Actor0A_r1_damage_take();
    Actor0A_r1_hit_add(actor, chain);
}

#include "stage_hit_80100d2c.h"
/* Reads the hit words of the work block's three spheres. For a hit of kind
   0x1C000000, while bit 0 of the block's flags is set and the first stage
   note is 0: shakes the camera, takes the damage from the boss life at
   Game_stage_life, clears that bit when the life is gone and plays sound 0xA0.
   With the bit clear it only plays sound 0xA3. */
void Actor0A_r1_damage_take(ACTOR0A_R1_WORK *actor, ACTOR0A_R1_STATE *chain) {
    extern s16 Game_stage_life;
    extern u16 Game_stage_vars;
    void Sound_call2(s32, void *);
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
        if (chain->state_flags & 1) {
            if (Game_stage_vars == 0) {
                Swing_Camera2(0x1E, 0x400, 0x2800, &actor->x);
                Game_stage_life -= damage;
                if (Game_stage_life <= 0) {
                    Game_stage_life = 0;
                    /* 0x4 of the chain is state_flags. Read by offset: a struct member here changes the code. */
                    M2C_FIELD(chain, u16 *, 4) &= 0xFFFE;
                }
                Sound_call2(0xA0, &actor->x);
            }
        } else {
            Sound_call2(0xA3, &actor->x);
        }
    }
}

/* Adds a hit sphere of radius 0x140 at each of three points of the work block
   (offset 0x24), with the hit words at 0x3C, and clears those words. */
void Actor0A_r1_hit_add(s32 actor, s32 work) {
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
    void Obj_move_by_heading(void *, s16, s16, s16);
    void Obj_anim_step_pose();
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
        actor->color = 0x4210;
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
    void Obj_move_by_heading();
    void Obj_anim_step_pose();
    void Obj_model_build_rot();
#define speedZ (((OBJ_WORK *)actor)->speed_z)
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
        *(s32 *)&((OBJ_WORK *)actor)->scale_x = 0x02000200;
        *(s32 *)&((OBJ_WORK *)actor)->scale_z = 0x200;
        actor->color = 0x4210;
        *(s32 *)&((OBJ_WORK *)actor)->body_box = 0;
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
   each frame, carries the actor in the scene's slot 2 (at Scene_actor_slot2) along
   with it and animates. Mode 2 only animates. */
void Actor0A_r6_main(UpdateActor *actor) {
    extern s32 Scene_actor_slot2;
    void Obj_model_set_extra();
    void Obj_carry();

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    switch (actor->routine) {
    case 0:
        actor->flags |= 2;
        Obj_model_set_extra(actor, 0);
        *(s32 *)&((OBJ_WORK *)actor)->scale_x = 0x02000200;
        *(s32 *)&((OBJ_WORK *)actor)->scale_z = 0x200;
        actor->color = 0x4210;
        *(s32 *)&((OBJ_WORK *)actor)->body_box = 0;
        ((OBJ_WORK *)actor)->speed_x = 0;
        ((OBJ_WORK *)actor)->speed_y = 0;
        ((OBJ_WORK *)actor)->speed_z = 0;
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
            Obj_carry(Scene_actor_slot2, actor);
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
void Actor0A_r7_effect_spawn(OBJ_WORK *actor);

/* Action 0: picks action 1 to 4 from the scene's shot number (5 gives 2 and 7
   gives 3, both also spawning 24 effects; 10 gives 4; anything else 1). Shots
   0 and 10 set the roll to 0x20 and 0x40. Places the actor at (0, -0x1F40, 0)
   and loads its model from the second model list. */
void Actor0A_r7_act_init(OBJ_WORK *actor) {
    s32 choice;
    s32 roll;

    actor->flags |= 2;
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
        actor->roll = roll;
        break;
    }
    actor->y = -0x1F40;
    actor->x = 0;
    actor->z = 0;
    actor->act = choice + 1;
    ((void (*)(void *, void *))Obj_model_set_extra)(actor, &actor->variant);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x200;
    actor->color = 0x4210;
    ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 0, 0);
}

extern s16 Sin64_tbl[];
extern s32 Scene_cue_time;

/* Action 1: bobs up and down with the frame counter; when byte 0xC is set the
   roll also swings with the scene's cue time. */
void Actor0A_r7_act1(OBJ_WORK *actor) {
    actor->y += Sin64_tbl[*(u16 *)0x1F800002 & 0x3F] >> 10;
    if ((s8)actor->xC != 0) {
        actor->roll -= Sin64_tbl[Scene_cue_time & 0x3F] >> 10;
    }
}

extern s16 Actor0A_r7_shake_tbl[];

/* Action 2: bobs, and shakes its roll between cue frames 10-25, 40-60 and
   70-90 (byte 0xC is set in those spans). */
void Actor0A_r7_act2(OBJ_WORK *actor) {
    u16 frame;

    switch (Scene_cue_time) {
    case 0xA:
    case 0x28:
    case 0x46:
        actor->xC++;
        break;
    case 0x19:
    case 0x3C:
    case 0x5A:
        actor->xC = 0;
        break;
    }
    frame = *(u16 *)0x1F800002;
    actor->y += Sin64_tbl[frame & 0x3F] >> 10;
    if ((s8)actor->xC != 0) {
        actor->roll += Actor0A_r7_shake_tbl[frame & 3];
    }
}

extern s32 Scene_cue_time;

/* Action 3, by cue time: before frame 0x18 rolls by -4 a frame; before 0x38
   rolls by +6 and moves 0xA along x; after that moves 0x14 along x. */
void Actor0A_r7_act3(OBJ_WORK *actor) {
    if (Scene_cue_time < 0x18) {
        actor->roll -= 4;
        return;
    }
    if (Scene_cue_time < 0x38) {
        actor->roll += 6;
        actor->x += 0xA;
        return;
    }
    actor->x += 0x14;
}

/* Action 4, by cue time: before frame 0x64 moves 0x10 a frame along x; before
   0x7C rolls by -4 and moves 8 along x; after that moves -0x30 along z. */
void Actor0A_r7_act4(OBJ_WORK *actor) {
    if (Scene_cue_time < 0x64) {
        actor->x += 0x10;
        return;
    }
    if (Scene_cue_time < 0x7C) {
        actor->roll -= 4;
        actor->x += 8;
        return;
    }
    actor->z -= 0x30;
}

/* Action 5: first puts the actor at (0, -0x7D0, -0x4B0) with no rotation,
   then moves it 0x20 along -z each frame. */
void Actor0A_r7_act5(OBJ_WORK *actor) {
    if (actor->step == 0) {
        actor->y = -0x7D0;
        actor->x = 0;
        actor->z = -0x4B0;
        actor->pitch = 0;
        actor->heading = 0;
        actor->roll = 0;
        actor->step++;
    }
    actor->z -= 0x20;
}

/* Action 6: first puts the actor at (0, -0x1F40, -0x1B58). Then by cue time:
   bobs before frame 0x6E, rolls by +3 before 0x86, rolls by -6 and moves -0xA
   along x before 0xA6, and after that moves -0x19 along x. */
void Actor0A_r7_act6(OBJ_WORK *actor) {
    if (actor->step == 0) {
        actor->y = -0x1F40;
        actor->x = 0;
        actor->z = -0x1B58;
        actor->step++;
    }
    if (Scene_cue_time < 0x6E) {
        actor->y += Sin64_tbl[*(u16 *)0x1F800002 & 0x3F] >> 10;
    } else if (Scene_cue_time < 0x86) {
        actor->roll += 3;
    } else if (Scene_cue_time < 0xA6) {
        actor->roll -= 6;
        actor->x -= 0xA;
    } else {
        actor->x -= 0x19;
    }
}

u8 *Effect_alloc(void);

/* Spawns 24 effects of kind 0x1A, variant 1, each given the actor's id and a
   number from 0 to 23. */
void Actor0A_r7_effect_spawn(OBJ_WORK *actor) {
    u32 i;
    EFFECT_WORK *effect;

    for (i = 0; i < 0x18; i++) {
        effect = Effect_alloc();
        if (effect != NULL) {
            effect->flags = 1;
            effect->kind = 0x1A;
            effect->variant = 1;
            effect->xC = actor->id;
            effect->xD = i;
        }
    }
}

u8 *Actor_alloc(void);
void Actor_free(s32);

#include "stage_trail_work.h"

/* Takes an actor slot and makes it a particle emitter (kind 0x12, variant 2) with 1 to 6 sources, one
 * for each 8-byte point starting at `data`. Which sources run is a bit mask in its byte 0xC, set to 0
 * here. Returns the actor or NULL. */
void *Actor12_masked_spawn(ACTOR12_WORK *arg, u8 count, s32 data) {
    ACTOR12_WORK *owner = arg;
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
    ((ACTOR12_WORK *)emitter)->frame_count = 0;
    *(s32 *)&((ACTOR12_WORK *)emitter)->examine_box = 0;
    emitter[0x88] = 3;
    emitter[6] |= 0x20;
    emitter[0x89] = 0x3F;
    work->owner = owner->id;
    emitter[0x8B] = count;
    emitter[0x93] = 0;
    *(s32 *)&((ACTOR12_WORK *)emitter)->anim_step = 0x2E808080;
    *(s32 *)&((ACTOR12_WORK *)emitter)->anim_steps = 0;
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
u8 *Actor12_spawn(ACTOR12_WORK *owner, u8 style, s32 data) {
    OBJ_WORK *effect;
    TrailWork *trail;
    u8 i;
    u8 j;

    effect = Actor_alloc();
    if (effect == NULL) {
        return NULL;
    }
    trail = (TrailWork *) (&effect->model);
    effect->flags = 1;
    effect->kind = 0x12;
    effect->x4 = 0;
    effect->variant = style;
    *(s32 *)&effect->xC = 0;
    switch ((s8) style) {
    case 0:
        *(u8 *)&effect->model = 0;
        ((ACTOR12_EMITTER_WORK *)effect)->source_count = 3;
        ((ACTOR12_EMITTER_WORK *)effect)->draw_style = 1;
        effect->anim_step = 0x2E808080;
        break;
    case 1:
        *(u8 *)&effect->model = 1;
        ((ACTOR12_EMITTER_WORK *)effect)->source_count = 6;
        ((ACTOR12_EMITTER_WORK *)effect)->draw_style = 1;
        effect->anim_step = 0x2E404040;
        break;
    case 3:
        *(u8 *)&effect->model = 4;
        ((ACTOR12_EMITTER_WORK *)effect)->source_count = 6;
        ((ACTOR12_EMITTER_WORK *)effect)->draw_style = 2;
        effect->anim_step = 0x2E404040;
        break;
    default:
        Actor_free(effect);
        return NULL;
    }
    trail->alpha = 0x3F;
    trail->owner = owner->id;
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
void Actor12_draw_mask_set(ACTOR12_EMITTER_WORK *trail, s32 alpha) {
    trail->draw_mask = (s8) (alpha & 0x3F);
}

extern s32 (*Actor12_variant_tbl[])();

/* Runs the routine of the variant in byte 3, with the work block at 0x88. */
void Actor12_main(OBJ_WORK *actor) {
    Actor12_variant_tbl[actor->variant](actor, &actor->model);
}

extern s16 Game_stage_life;
extern s16 Game_stage_life_max;
void Actor12_particle_run(OBJ_WORK *arg0, s32 arg1, s32 arg2);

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
void Actor12_all_run(s32 unused, PARTICLE_EMITTER *emitter) {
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
    emitter->frame_count += 1;
}

/* Two-stage draw: the first handler gets the actor and the slot pointer; the second runs when bit slot of byte 1 is set. */
extern s32 (*Actor12_particle_move_tbl[])();
extern s32 (*Actor12_particle_draw_tbl[])();

/* Updates particle `arg2` of source `arg1`: moves it by the routine that block byte 0 picks, and draws it
 * with the routine of byte 0xB if the source's bit in byte 1 is set. */
void Actor12_particle_run(OBJ_WORK *arg0, s32 arg1, s32 arg2) {
    u8 *s2;
    s32 s0;

    s0 = arg1 & 0xFF;
    s2 = (u8 *)arg0 + ((s0 << 7) + 0x14) + ((arg2 & 0xFF) << 4);
    Actor12_particle_move_tbl[(s8)((u8 *)arg0)[0]](arg0, s2);
    if (((s32)((u8 *)arg0)[1] >> s0) & 1) {
        Actor12_particle_draw_tbl[(s8)((u8 *)arg0)[0xB]](s2, (s32)arg0->examine_box);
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
void Actor12_particle_move_rise_slow(PARTICLE_EMITTER *emitter, PARTICLE_SPARK *particle) {
    s32 random;
    s32 bits;
    s32 state;
    u8 oldState;

    random = rand();
    oldState = particle->state;
    state = oldState & 0xFF;
    if (state == 0) {
        particle->state = (u8) (oldState + 1);
        bits = random << 0x10;
        particle->life_left = (u16) (0x40 - (random & 3));
        particle->size = (s16) (7 - ((bits >> 0x12) & 1));
        particle->age = 0U;
        particle->pos_x = (s16) (((PARTICLE_ORIGIN *)particle->source_point)->pos_x - ((bits >> 0x14) & 3));
        particle->pos_y = (u16) (((PARTICLE_ORIGIN *)particle->source_point)->pos_y - ((bits >> 0x16) & 3));
        particle->pos_z = (s16) (((PARTICLE_ORIGIN *)particle->source_point)->pos_z - ((bits >> 0x18) & 3));
        return;
    } else if (state == 1) {
        particle->age = (u8) (particle->age + 1);
        particle->life_left = (u16) (particle->life_left - 1);
        particle->pos_y = (u16) (particle->pos_y - 1);
        if ((s16) particle->life_left == 0) {
            if (emitter->frame_count >= 0x12D) {
                particle->state = 2U;
                return;
            }
            particle->state = 0U;
        } else {
            return;
        }
    }
}

s32 *Sprite_queue_alloc();

/* Particle drawing: queues a sprite with one fixed 32-pixel picture at the particle's position and size,
 * darker the older it is. */
void Actor12_particle_draw_fixed(PARTICLE_SPARK *particle, s32 color) {
    s32 *sprite = Sprite_queue_alloc();

    sprite[1] = color - particle->age * 0x10101;
    sprite[2] = particle->pos_x | ((s16)particle->pos_y << 16);
    sprite[4] = (s16)particle->pos_z;
    sprite[7] = 0x1F40;
    sprite[3] = 0x3D480040;
    sprite[5] = 0x4E005F;
    sprite[9] = 0x1F5F;
    sprite[6] = particle->size;
    sprite[8] = 8;
}

extern u8 Actor12_frame_u_tbl[];
s32 *Sprite_queue_alloc();
    s32 y;

/* Particle drawing: queues a sprite whose 32-pixel picture is picked by the life left, darker the older
 * it is. */
void Actor12_particle_draw_frames(PARTICLE_SPARK *particle, s32 color) {
    s32 u = Actor12_frame_u_tbl[(s16)(u16)particle->life_left >> 2];
    s32 *sprite = Sprite_queue_alloc();
    s32 y;

    sprite[1] = color - particle->age * 0x10101;
    y = (s16)particle->pos_y << 16;
    sprite[2] = particle->pos_x | y;
    sprite[4] = (s16)particle->pos_z;
    sprite[3] = u | 0x3D480000;
    sprite[5] = (u + 0x1F) | 0x4E0000;
    sprite[7] = u | 0x1F00;
    sprite[9] = (u + 0x1F) | 0x1F00;
    sprite[6] = particle->size;
    sprite[8] = 8;
}

/* Particle drawing: like the picture-by-life sprite but with another palette, and nothing is drawn for a
 * stopped particle (state 2 or more). */
void Actor12_particle_draw_frames_live(PARTICLE_SPARK *particle, s32 color) {
    s32 *sprite;
    s32 uv;

    if (particle->state < 2) {
        uv = Actor12_frame_u_tbl[particle->life_left >> 2];
        sprite = Sprite_queue_alloc();
        sprite[1] = color - particle->age * 0x10101;
        sprite[2] = particle->pos_x | ((s16)particle->pos_y << 16);
        sprite[4] = (s16)particle->pos_z;
        sprite[3] = uv | 0x3D480000;
        sprite[5] = (uv + 0x1F) | 0x2E0000;
        sprite[7] = uv | 0x1F00;
        sprite[9] = (uv + 0x1F) | 0x1F00;
        sprite[6] = particle->size;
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
    extern void Obj_anim_step_pose();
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
void Actor27_r2_main(ACTOR27_R2_WORK *actor) {
    typedef struct { s16 x, y, z, w; } Pos;
    typedef struct { s32 x, y, z, w; } Fixed;
    extern u16 Actor27_r2_roll_tbl[];
    void Obj_anim_set_pose();
    void Obj_anim_step_pose();

    *(Pos *)&actor->prev_x = *(Pos *)&actor->x;
    *(Fixed *)&actor->prev_x_fixed = *(Fixed *)&actor->x_fixed;
    *(Pos *)&actor->prev_pitch = *(Pos *)&actor->pitch;
    actor->prev_anim_no = actor->anim_no;
    switch (actor->mode) {
    case 0:
        actor->variant = 1;
        actor->flags |= 2;
        ((void (*)())Obj_model_set)(actor, &actor->variant);
        *(s32 *)&actor->scale_x = 0x2000200;
        *(s32 *)&actor->scale_z = 0x200;
        actor->color = 0x4210;
        actor->body_box = 0;
        actor->anim_no = 0;
        actor->prev_anim_no = 0xFF;
        actor->anim_start = 0;
        actor->xD = 1;
        actor->xE = 0x38;
        actor->xF = 0;
        actor->mode++;
    case 1:
        actor->roll = Actor27_r2_roll_tbl[(s8)actor->xE] - 0x222;
        ((s8)actor->xE)++;
        if ((s8)actor->xF < 2) {
            if ((s8)actor->xE == 0x44) {
                actor->xE = 0;
                actor->xF++;
            }
        } else {
            if ((s8)actor->xE == 0x67) {
                actor->mode++;
            }
        }
        break;
    case 2:
        actor->anim_no = 8;
        actor->anim_start = 0;
        actor->xD = 0;
        actor->mode++;
        break;
    case 3:
        if (actor->anim_frame == 8) {
            actor->variant = 0;
            ((void (*)())Obj_model_set)(actor, &actor->variant);
            *(s32 *)&actor->scale_x = 0x2000200;
            *(s32 *)&actor->scale_z = 0x200;
            actor->color = 0x4210;
            actor->body_box = 0;
            actor->anim_no = 8;
            actor->prev_anim_no = 0xFF;
            actor->anim_start = 8;
            actor->mode++;
        }
        break;
    case 4:
        break;
    }
    if (actor->anim_no != actor->prev_anim_no) {
        if ((s8)actor->xD == 0) {
            Obj_anim_set(actor, actor->anim_no, (s8)actor->anim_start);
        } else {
            Obj_anim_set_pose(actor, actor->anim_no, (s8)actor->anim_start);
            Obj_model_build_rot(actor);
        }
    } else {
        if ((s8)actor->xD == 0) {
            Obj_anim_step((UpdateActor *)actor);
        } else {
            Obj_anim_step_pose(actor);
            Obj_model_build_rot(actor);
        }
    }
}

/* Runs the routine for the action byte. */
void Actor27_r5_main(OBJ_WORK *obj) {
    Actor27_r5_act_tbl[obj->act](obj);
}

/* Action 0: sets the scale and colour, loads the model, starts animation 1 and
   goes to action 1. */
void Actor27_r5_act_init(OBJ_WORK *actor) {
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x42100200;
    actor->flags |= 2;
    Obj_model_set(actor, 0);
    Obj_anim_set(actor, 1, 0);
    actor->act++;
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
    void Obj_anim_set_pose();
    void Obj_anim_step_pose();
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
void Actor32_r3_init(ACTOR32_R3_WORK *actor, OBJ_WORK *work) {
    extern u8 **Actor_param_tbl;
    extern u8 Actor32_r3_body_box[];
    void Sight_probe_init();
    void Obj_model_set();
    s32 life;

    *(s16 *)&work->x4 = 0;
    *(s16 *)&work->xE = 0;
    *(s16 *)&work->examine_box = 0;
    *(s16 *)&work->step = 0;
    *(s16 *)&work->xC = -1;
    *(s16 *)&work->mode = Actor_param_tbl[actor->kind][0xA];
    work->z = 0;
    work->y = 0;
    work->x = 0;
    ((ACTOR32_R3_FROM_308 *)work)->sway_accel_x = 0;
    ((ACTOR32_R3_FROM_308 *)work)->sway_script_no = 0;
    *(s16 *)&work->x_fixed = 0;
    ((s16 *)&work->x_fixed)[1] = 0;
    *(s16 *)&work->z_fixed = 0;
    ((s16 *)&work->y_fixed)[1] = 0;
    *(s16 *)&work->y_fixed = 0;
    ((ACTOR32_R3_FROM_308 *)work)->hit_word = 0;
    *(s32 *)&work->prev_x = 0;
    Sight_probe_init(&work->prev_z, 0, 0);
    actor->flags |= 2;
    ((void (*)(u8 *, s32))Obj_model_set)(actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x42100200;
    actor->prev_anim_no = 0xFF;
    *(s32 *)&actor->turn_a = 0;
    actor->anim_no = 0;
    ((Rot_801033E4 *)(&actor->speed_x))->z = 0;
    ((Rot_801033E4 *)(&actor->speed_x))->y = 0;
    ((Rot_801033E4 *)(&actor->speed_x))->x = 0;
    life = Actor_param_tbl[actor->kind][0xC];
    actor->body_box = Actor32_r3_body_box;
    actor->mode = 1;
    actor->act = 0;
    actor->step = 0;
    actor->sub_step = 0;
    actor->life = life << 4;
    actor->life_max = life << 4;
    actor->life_before = life << 4;
}

void Actor32_r3_damage_take(ACTOR32_R3_WORK *actor, ACTOR32_R3_FROM_308 *body);
extern s32 (*Actor32_r3_act_tbl[])();

/* Mode 1: takes damage once work flag 2 is on; picks the animation (byte 0xAC,
   0 to 3) from flags 4, 0x10 and 0x20; runs the action. When the action sets
   flag 1: action 0 goes on to action 1 and action 1 to mode 2. */
void Actor32_r3_play(ACTOR32_R3_WORK *actor, OBJ_WORK *work) {
    if (*(u16 *)&work->x4 & 2) {
        Actor32_r3_damage_take(actor, work);
    }
    switch (actor->anim_no) {
    case 0:
        if (*(u16 *)&work->x4 & 0x20) {
            actor->anim_no = 2;
        } else if (*(u16 *)&work->x4 & 4) {
            actor->anim_no = 1;
        }
        break;
    case 1:
        if (*(u16 *)&work->x4 & 0x10) {
            *(u16 *)&work->x4 &= 0xFFFB;
            actor->anim_no = 0;
        } else if (*(u16 *)&work->x4 & 0x20) {
            actor->anim_no = 2;
        } else if (actor->anim_end == -1) {
            if (*(u16 *)&work->x4 & 4) {
                actor->anim_no = 1;
                actor->prev_anim_no = 0xFF;
            } else {
                actor->anim_no = 0;
            }
        }
        break;
    case 2:
        if (actor->anim_end == -1) {
            actor->anim_no = 3;
        }
        break;
    }
    Actor32_r3_act_tbl[actor->act](actor, work);
    if (*(u16 *)&work->x4 & 1) {
        switch (actor->act) {
        case 0:
            actor->act = 1;
            *(s16 *)&actor->step = 0;
            break;
        case 1:
            actor->mode = 2;
            actor->act = 0;
            *(s16 *)&actor->step = 0;
            break;
        default:
            *(s16 *)&actor->step = 0;
            break;
        }
        *(u16 *)&work->x4 &= 0xFFFE;
    }
}

/* Mode 2: sets its own bit (byte 0xC) in byte 0xC of the leader named by the
   first word of the work block, then frees the actor. */
void Actor32_r3_free(ACTOR32_R3_WORK *actor, u8 **work) {
    u8 *leader = *work;

    leader[0xC] |= 1 << actor->formation_place;
    ((void (*)(void *))Actor_free)(actor);
}

void Sight_probe_check(s32, void *);
void Actor32_r3_shot_pair_spawn(void *, void *);
extern s32 (*Actor32_r3_fly_step_tbl[])();

/* Action 0: runs the sight probe and the flight step of byte 0xA. Animation 1
   clears flag 8; while flag 8 is on it fires a pair of shots every fourth
   frame. */
void Actor32_r3_act_fly(OBJ_WORK *actor, OBJ_WORK *work) {
    Sight_probe_check(&work->prev_z, actor);
    Actor32_r3_fly_step_tbl[actor->step](actor, work);
    if (actor->anim_no == 1) {
        *(u16 *)&work->x4 = (u16) (*(u16 *)&work->x4 & 0xFFF7);
    }
    if (*(u16 *)&work->x4 & 8) {
        if (!(*(u16 *)&work->step & 3)) {
            Actor32_r3_shot_pair_spawn(actor, work);
        }
        *(u16 *)&work->step = (u16) (*(u16 *)&work->step + 1);
        return;
    }
    *(u16 *)&work->step = 0U;
}

void Obj_move_by_heading(void *, s16, s16, s16);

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
    void Sound_call2(s32, void *);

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
    extern void Sound_call2(s32, void *);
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
    extern void Sound_call2(s32, void *);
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
void Actor32_r3_damage_take(ACTOR32_R3_WORK *actor, ACTOR32_R3_FROM_308 *work) {
    s32 damage = work->hit_word & 0xFFFFFF;

    if (damage != 0) {
        if (work->hit_word & 0x18000000) {
            actor->life_before = (u16)actor->life;
            actor->life -= damage;
            if (actor->life <= 0) {
                work->act_flags = (work->act_flags & 0xFFF5) | 0x11;
            }
            Sound_call2(0xA0, &actor->x);
            actor->color = 0x7FFF;
        } else {
            Sound_call2(0xA3, &actor->x);
        }
        work->act_flags |= 4;
    } else {
        work->act_flags &= 0xFFFB;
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
void Actor32_r3_shot_pair_spawn(void *arg, void *unused) {
    s32 fired;
    s32 dir[4];
    s16 dir_short[4];
    s32 offset[4];
    u8 *shot;

    fired = 0;
    Vec_offset_by_heading(dir, ((ACTOR32_R3_WORK *)actor)->heading, 0x600, 0, 0);
    Vec_fixed_to_short(dir, dir_short);
    shot = (u8 *)Shot_alloc();
    if (shot != NULL) {
        shot[0] = 3;
        shot[2] = 1;
        shot[4] = 0;
        shot[0xF] = 0x34;
        Vec_offset_by_heading(offset, ((ACTOR32_R3_WORK *)actor)->heading, 0xC80, 0xD00, 0x440);
        *(Fixed_80104900 *)&((SHOT01_WORK *)shot)->x_fixed = *(Fixed_80104900 *)offset;
        ((SHOT01_WORK *)shot)->x_fixed += ((ACTOR32_R3_WORK *)actor)->x_fixed;
        ((SHOT01_WORK *)shot)->y_fixed += ((ACTOR32_R3_WORK *)actor)->y_fixed;
        ((SHOT01_WORK *)shot)->z_fixed += ((ACTOR32_R3_WORK *)actor)->z_fixed;
        Vec_fixed_to_short(shot + 0x1C, shot + 0x14);
        /* the shot: 0x44 speed_x, 0x46 speed_y, 0x4A the pad after speed_z, 0x4C to 0x50 accel. Read by offset: a struct member here changes the code. */
        *(s16 *)(shot + 0x44) = *(u16 *)&dir_short[0] << 8;
        *(s16 *)(shot + 0x46) = 0;
        ((SHOT01_WORK *)shot)->speed_z = *(u16 *)&dir_short[2] << 8;
        ((SHOT_WORK *)shot)->frames_left = 0;
        ((SHOT_WORK *)shot)->accel_z = 0;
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
        Vec_offset_by_heading(offset, ((ACTOR32_R3_WORK *)actor)->heading, 0xC80, 0xD00, -0x440);
        *(Fixed_80104900 *)&((SHOT01_WORK *)shot)->x_fixed = *(Fixed_80104900 *)offset;
        ((SHOT01_WORK *)shot)->x_fixed += ((ACTOR32_R3_WORK *)actor)->x_fixed;
        ((SHOT01_WORK *)shot)->y_fixed += ((ACTOR32_R3_WORK *)actor)->y_fixed;
        ((SHOT01_WORK *)shot)->z_fixed += ((ACTOR32_R3_WORK *)actor)->z_fixed;
        Vec_fixed_to_short(shot + 0x1C, shot + 0x14);
        *(s16 *)(shot + 0x44) = *(u16 *)&dir_short[0] << 8;
        *(s16 *)(shot + 0x46) = 0;
        ((SHOT01_WORK *)shot)->speed_z = *(u16 *)&dir_short[2] << 8;
        ((SHOT_WORK *)shot)->frames_left = 0;
        ((SHOT_WORK *)shot)->accel_z = 0;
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
    sprite[2] = *(u16 *)pos | (((s16 *)pos)[1] << 16);
    sprite[4] = ((s16 *)pos)[2];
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
void Actor32_r3_fly_sway_script1(ACTOR32_R3_WORK *actor, OBJ_WORK *work) {
    if (*(s16 *)&work->xE < 0x8A) {
        switch (*(s16 *)&work->xE) {
        case 0:
            ((ACTOR32_R3_FROM_308 *)work)->sway_accel_x = 0;
            work->x = 0;
            work->y = -4;
            break;
        case 0x15:
            work->y = 0;
            break;
        case 0x30:
            work->y = 4;
            *(u16 *)&work->x4 |= 8;
            break;
        case 0x5A:
            work->y = 0;
            *(u16 *)&work->x4 &= 0xFFF7;
            work->x = actor->x < 0 ? 1 : -1;
            break;
        case 0x75:
            work->y = -4;
            break;
        case 0x31:
            ((ACTOR32_R3_FROM_308 *)work)->sway_accel_x = actor->x < 0 ? 4 : -4;
            break;
        case 0x49:
            ((ACTOR32_R3_FROM_308 *)work)->sway_accel_x = actor->x > 0 ? -4 : 4;
            break;
        case 0x41:
        case 0x59:
            ((ACTOR32_R3_FROM_308 *)work)->sway_accel_x = 0;
            break;
        case 0x6A:
            work->x = 0;
            break;
        case 0x7A:
            work->x = actor->x < 0 ? -1 : 1;
            break;
        }
        (*(s16 *)&work->xE)++;
    } else {
        ((ACTOR32_R3_FROM_308 *)work)->sway_accel_x = 0;
        work->x = 0;
        work->y = 0;
        *(s16 *)&work->xE = 0;
        *(u16 *)&work->x4 |= 0x40;
        actor->sub_step++;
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
void Actor32_r3_fly_sway_script2(ACTOR32_R3_WORK *actor, Motion_80104D78 *work) {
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
            work->x = actor->x < 0 ? 4 : -4;
            break;
        case 0x49:
            work->x = actor->x > 0 ? -4 : 4;
            break;
        case 0x41:
        case 0x59:
            work->x = 0;
            break;
        case 0x5A:
            work->y = actor->x < 0 ? 1 : -1;
            break;
        case 0x7A:
            work->y = actor->x < 0 ? -1 : 1;
            break;
        }
        work->frame++;
    } else {
        work->x = 0;
        work->y = 0;
        work->z = 0;
        work->frame = 0;
        work->flags |= 0x40;
        actor->sub_step++;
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
void Actor4F_act0(OBJ_WORK *actor) {
    u8 group, i;
    EFFECT_WORK *effect;

    if (actor->step == 0) {
        actor->flags |= 2;
        actor->xC = 0;
        *(s32 *)&actor->scale_x = 0x02000200;
        *(s32 *)&actor->scale_z = 0x42100200;
        Obj_model_set(actor, 0);
        Obj_anim_set(actor, 0, 0);
        actor->step++;
        for (group = 0; group < 3; group++) {
            for (i = 0; i < 2; i++) {
                effect = Effect_alloc();
                if (effect != NULL) {
                    effect->flags = 1;
                    effect->kind = 0x1A;
                    effect->variant = 0;
                    effect->xC = actor->id;
                    effect->xD = group + 1;
                }
            }
        }
    }
    if (Scene_cue_time == 0xF) {
        actor->xC++;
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
        *(s32 *)&((OBJ_WORK *)actor)->scale_x = 0x0C000C00;
        *(s32 *)&((OBJ_WORK *)actor)->scale_z = 0xC00;
        actor->color = 0x4210;
        *(s32 *)&((OBJ_WORK *)actor)->body_box = 0;
        actor->action = 0;
        actor->prevAction = 0xFF;
        ((OBJ_WORK *)actor)->speed_z = 0;
        actor->step = 0;
        actor->routine++;
    }
    slot = *(s8 *)((u8 *)actor + 0xC);
    if (slot < 5) {
        if (actor->pos.z > slot * 0x3B0 + 0x1E00) {
            ((OBJ_WORK *)actor)->speed_z = -((5 - slot) * 4);
        } else if (((OBJ_WORK *)actor)->speed_z < 0) {
            ((OBJ_WORK *)actor)->speed_z += 8;
            if (((OBJ_WORK *)actor)->speed_z > 0) {
                ((OBJ_WORK *)actor)->speed_z = 0;
            }
        }
    }
    actor->pos.z += ((OBJ_WORK *)actor)->speed_z;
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
void Effect00_piece_play(EFFECT00_WORK *actor) {
    u8 *parent = actor->emitter;
    s8 step;
    s32 level;

    if (--actor->brightness == 0 || parent[8] == 2) {
        actor->brightness = 0;
        actor->mode++;
    }
    step = actor->size_growth;
    level = actor->brightness;
    actor->sprite_color = level + (level << 8) + (level << 16) + 0x2E000000;
    actor->sprite_size += step;
    actor->y += actor->rise_speed;
}

/* Mode 0 of an emitter's piece: makes it visible, moves to mode 1 and runs mode 1 once. */
void Effect00_piece_init(void *record) {
    EFFECT_WORK *piece = record;

    piece->flags |= 2;
    piece->mode++;
    ((void (*)(void *))Effect00_piece_play)(piece);
}

/* Frees the effect record. The argument is passed through to Effect_free untouched. */
void Effect00_emitter_mode2(void) {
    Effect_free();
}

/* Entry: runs the mode routine. */
void Effect00_emitter_mode_run(EFFECT_WORK *obj) {
    Effect00_emitter_mode_tbl[obj->mode](obj);
}

/* One frame of an emitter. When the count at byte 0xB reaches 8 it spawns a piece (effect
   kind 0, variant 1) up to 15 further along x and z, runs the piece as many times as the s16
   at 0x26 says (then zeroes it) and restarts the count at 0 to 3: a piece every 5 to 8 frames. */
void Effect00_emitter_run(EFFECT00_WORK *work) {
    s32 unused[1];
    s32 i;
    EFFECT00_WORK *part;

    if (++work->spawn_count == 8) {
        part = Effect_alloc();
        if (part != NULL) {
            part->flags = 1;
            part->variant = 1;
            part->enable = work->enable;
            part->xC = 0;
            part->brightness = (rand() & 7) * 2 + 0x40;
            part->x = (u16)work->x + (rand() & 0xF);
            part->y = (u16)work->y;
            part->z = (u16)work->z + (rand() & 0xF);
            part->sprite_texture = 0x3D48004E;
            part->sprite_u = ((rand() & 3) << 5) + 0x20;
            part->sprite_v = 0;
            part->sprite_size = (s8)((u8 *)work)[0xE];
            part->size_growth = (u8)work->size_growth;
            part->rise_speed = work->rise_speed;
            part->emitter = work;
            for (i = 0; i < work->pending_runs; i++) {
                Effect00_emitter_mode_run(part);
            }
            work->pending_runs = 0;
            work->spawn_count = rand() & 3;
        }
    }
}

void Effect_free(void *work);
void Effect00_emitter_run(EFFECT00_WORK *work);

/* Entry. Variant 1 runs its own mode table. Other variants run one routine every frame until mode 2, which
 * frees the effect. */
void Effect00_main(EFFECT_WORK *effect) {
    if (effect->variant == 1) {
        Effect00_emitter_mode_run(effect);
    } else if (effect->mode != 2) {
        Effect00_emitter_run(effect);
    } else {
        Effect_free(effect);
    }
}

/* Starts an emitter (effect kind 0) at `position` and runs it `frames` times in advance. `type` and `variant`
   go to bytes 0xE and 0xF, `param` to 0x28 and `flag` to bit 0x20 of byte 6; its pieces copy these. Returns
   the effect or 0. */
s32 Effect00_emitter_spawn(s32 *position, s32 type, s32 variant, s32 frames, s32 param, s32 flag) {
    s16 count = frames;
    u8 enable = flag;
    s32 pad[1];
    s32 i;
    EFFECT00_WORK *work = Effect_alloc();

    if (work != NULL) {
        work->flags = 1;
        work->kind = 0;
        work->variant = 0;
        work->xC = 0;
        work->piece_size = type;
        work->size_growth = variant;
        work->x = ((u16 *)position)[0];
        work->y = ((u16 *)position)[1];
        work->z = ((u16 *)position)[2];
        work->pending_runs = count;
        if (enable != 0) {
            work->enable |= 0x20;
        } else {
            work->enable &= 0xDF;
        }
        work->rise_speed = param;
        for (i = 0; i < count; i++) {
            Effect00_emitter_run(work);
        }
    }
    return (s32)work;
}

/* Draws thirty-two sprites at the places of a fixed table. Those with a speed there drift. All darken, and
   each stops being drawn when it is dark. Nothing here frees the effect. */
void Effect12_main(EFFECT12_WORK *arg0) {
    typedef struct { s16 pos[4]; s16 vel[4]; u16 shade; s16 shadeVel; u8 tile; u8 pad15[3]; } Flake_80105638;
    extern Flake_80105638 Effect12_flake_tbl[];
    EFFECT12_WORK *actor = arg0;
    u16 xy[4];
    s32 *prim;
    s32 i;
    u32 shade;
    u8 u0;
    s32 u1;
    Flake_80105638 *flake;

    switch (actor->mode) {
    case 0:
        actor->frame_count = 0;
        actor->mode++;
    case 1:
        ++actor->frame_count;
        for (i = 0; i < 0x20; i++) {
            flake = &Effect12_flake_tbl[i];
            xy[0] = (u32)(flake->pos[0] + flake->vel[0] * actor->frame_count) >> 4;
            xy[1] = ((u32)(flake->pos[1] + flake->vel[1] * actor->frame_count) >> 4) - 0x1B1C;
            xy[2] = (u32)(flake->pos[2] + flake->vel[2] * actor->frame_count) >> 4;
            xy[3] = (u32)(flake->pos[3] + flake->vel[3] * actor->frame_count) >> 4;
            shade = (u32)(flake->shade + flake->shadeVel * actor->frame_count) >> 4;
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
void Effect16_main(EFFECT16_WORK *effect) {
    extern DebrisPath_80105830 Effect16_path_tbl[];
    DebrisPath_80105830 *path = &Effect16_path_tbl[(s8)effect->xC];
    s16 angle[4];
    s32 scale[4];
    s32 frames;
    s16 size;
    void Obj_model_set();

    switch (effect->mode) {
    case 0:
        effect->flags |= 6;
        effect->variant = path->model;
        ((void (*)(u8 *, u8 *))Obj_model_set)(effect, &effect->variant);
        effect->model_color = 0x808080;
        effect->frame_count = 0;
        effect->xD = 0;
        effect->mode++;
    case 1:
        frames = ++effect->frame_count;
        effect->model_x = (path->pos[0] + path->speed[0] * frames) >> 4;
        effect->model_y = ((path->pos[1] + path->speed[1] * frames) >> 4) - 0x1B1C;
        effect->model_z = (path->pos[2] + path->speed[2] * frames) >> 4;
        angle[0] = path->angle[0] + ((path->spin[0] * frames) << 7);
        angle[1] = path->angle[1] + ((path->spin[1] * frames) << 7);
        angle[2] = path->angle[2] + ((path->spin[2] * frames) << 7);
        RotMatrixYXZ(angle, (u8 *)effect + 0x18);
        size = (path->pos[3] + path->speed[3] * frames) >> 4;
        if (size < 0) {
            size = 0;
        }
        scale[0] = size;
        scale[1] = size;
        scale[2] = size;
        ScaleMatrix((u8 *)effect + 0x18, scale);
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
s32 Big_actor03_spawn(u8 *owner, s8 kind, u8 *points) {
    extern u8 *Big_actor_alloc();
    extern s32 Big_actor_free(s32);
    OBJ_WORK *object = Big_actor_alloc();
    Trail_80105A0C *trail;
    Slot_80105A0C *slot;
    u8 i;
    u8 j;

    if (object == NULL) {
        return 0;
    }
    object->flags = 1;
    object->kind = 3;
    object->x4 = 0;
    object->variant = kind;
    *(s32 *)&object->xC = 0;
    object->examine_box = 0;
    object->enable |= 0x20;
    trail = (Trail_80105A0C *)(&object->model);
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
void Ribbon_fade_set(void *object, s32 value) {
    M2C_FIELD(object, s16 *, 0x94) = (s16) (value & 0x3FF);
}

extern s32 (*Big_actor03_variant_tbl[])();

/* Runs the routine of the variant in byte 3, with the block at 0x88. */
void Big_actor03_main(OBJ_WORK *actor) {
    Big_actor03_variant_tbl[actor->variant](actor, &actor->model);
}

void Big_actor03_spark_run(SPARK_STREAMS *, s32, s32);

/* Variant 0 of the spark streams: bits 0 to 2 of byte 0xC switch on every third of
 * the nine streams, each third with its own spark movement. A stream that is on gets one more
 * spark every 8 frames, up to 8. Advances the frame count at 0x12 of the stream block. */
void Big_actor03_v0_run(BIG_ACTOR03_WORK *actor, SPARK_STREAMS *trail) {
    typedef struct { u8 kind, pad1[2]; u8 heat[9]; } Trail_80105D40;
    u8 on = 0;
    u8 i;
    u8 j;
    u8 count;

    for (i = 0; i < 9; i++) {
        switch ((u8)(i % 3)) {
        case 0:
            on = actor->stream_mask & 1;
            trail->move_no = 0;
            break;
        case 1:
            on = (actor->stream_mask >> 1) & 1;
            trail->move_no = 1;
            break;
        case 2:
            on = (actor->stream_mask >> 2) & 1;
            trail->move_no = 2;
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
    (trail->frame_count)++;
}

void Big_actor03_spark_run(SPARK_STREAMS *, s32, s32);
typedef struct { u8 pad[3]; u8 length[9]; } W4Trails;

/* Variant 1 of the spark streams: runs all nine. Each gets one more spark every 8 frames,
 * up to 8. Advances the frame count. */
void Big_actor03_v1_run(s32 unused, SPARK_STREAMS *trail) {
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
    (trail->frame_count)++;
}

typedef struct { u8 pad[3]; u8 length[9]; } W4TrailsB;

/* Variant 2 of the spark streams: runs all nine. Each gets one more spark every 8 frames,
 * up to 8. Advances the frame count. */
void Big_actor03_v2_run(s32 unused, SPARK_STREAMS *trail) {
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
    (trail->frame_count)++;
}

typedef struct { u8 pad[3]; u8 length[9]; } W4TrailsC;

/* Variant 3 of the spark streams: as variants 1 and 2 but runs only seven streams. */
void Big_actor03_v3_run(s32 unused, SPARK_STREAMS *trail) {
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
    (trail->frame_count)++;
}

extern s32 (*Big_actor03_spark_move_tbl[])();
extern s32 (*Big_actor03_spark_draw_tbl[])();

/* Runs one spark of one stream: moves it by the routine that byte 0 of the stream block
 * picks, then draws it by the routine of byte 0xE if the stream's bit is set in the mask at 0xC. */
void Big_actor03_spark_run(SPARK_STREAMS *trail, s32 row, s32 column) {
    u8 *piece;
    s32 bit;

    bit = row & 0xFF;
    piece = (u8 *)trail + ((bit << 7) + 0x18) + ((column & 0xFF) << 4);
    Big_actor03_spark_move_tbl[trail->move_no](trail, piece);
    if ((trail->shown_mask >> bit) & 1) {
        Big_actor03_spark_draw_tbl[trail->draw_no](piece, trail->color);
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
void Big_actor03_spark_move4(SPARK_STREAMS *actor, Puff_80106618 *puff) {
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
            if ((s16)actor->frame_count >= 0xB5) {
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
void Big_actor03_spark_draw0(SPARK_PARTICLE *particle, s32 color) {
    s32 *sprite = Sprite_queue_alloc();

    sprite[1] = color - particle->age * 0x10101;
    sprite[2] = particle->pos_x | (particle->pos_y << 16);
    sprite[4] = particle->pos_z;
    sprite[7] = 0x1F40;
    sprite[3] = 0x3D480040;
    sprite[5] = 0x4E005F;
    sprite[9] = 0x1F5F;
    sprite[6] = particle->size;
    sprite[8] = 8;
}

extern u8 Big_actor03_spark_u_tbl[];
    s32 y;

/* Particle drawing: queues a sprite whose 32-pixel picture is picked by the life left, darker the older
 * it is. */
void Big_actor03_spark_draw1(SPARK_PARTICLE *particle, s32 color) {
    s32 u = Big_actor03_spark_u_tbl[(s16)particle->life >> 2];
    s32 *sprite = Sprite_queue_alloc();
    s32 y;

    sprite[1] = color - particle->age * 0x10101;
    y = particle->pos_y << 16;
    sprite[2] = particle->pos_x | y;
    sprite[4] = particle->pos_z;
    sprite[3] = u | 0x3D480000;
    sprite[5] = (u + 0x1F) | 0x4E0000;
    sprite[7] = u | 0x1F00;
    sprite[9] = (u + 0x1F) | 0x1F00;
    sprite[6] = particle->size;
    sprite[8] = 8;
}

/* Spark drawing 2: queues one square sprite for a spark that has not stopped. The
 * picture is chosen by the life left and the colour drops with the age.
 * The queue's result is not tested for 0. */
void Big_actor03_spark_draw2(SPARK_PARTICLE *spark, s32 color) {
    s32 *prim;
    s32 u;

    if (spark->state < 2) {
        u = Big_actor03_spark_u_tbl[(s16)spark->life >> 2];
        prim = Sprite_queue_alloc();
        prim[1] = color - spark->age * 0x10101;
        prim[2] = spark->pos_x | (spark->pos_y << 16);
        prim[4] = spark->pos_z;
        prim[3] = u | 0x3D480000;
        prim[5] = (u + 0x1F) | 0x4e0000;
        prim[7] = u | 0x1F00;
        prim[9] = (u + 0x1F) | 0x1F00;
        prim[6] = spark->size;
        prim[8] = 8;
    }
}

    s32 y;

/* Particle drawing: queues a sprite whose 32-pixel picture is picked by the life left, darker the older
 * it is. */
void Big_actor03_spark_draw3(SPARK_PARTICLE *particle, s32 color) {
    s32 u = Big_actor03_spark_u_tbl[(s16)particle->life >> 2];
    s32 *sprite = Sprite_queue_alloc();
    s32 y;

    sprite[1] = color - particle->age * 0x10101;
    y = particle->pos_y << 16;
    sprite[2] = particle->pos_x | y;
    sprite[4] = particle->pos_z;
    sprite[3] = u | 0x3D480000;
    sprite[5] = (u + 0x1F) | 0x4E0000;
    sprite[7] = u | 0x1F00;
    sprite[9] = (u + 0x1F) | 0x1F00;
    sprite[6] = particle->size;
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
        *(s32 *)&((BIG_ACTOR06_R1_WORK *)actor)->scale_x = 0x2000200;
        *(s32 *)&((BIG_ACTOR06_R1_WORK *)actor)->scale_z = 0x200;
        actor->color = 0x4210;
        actor->action = 4;
        *(s32 *)&((BIG_ACTOR06_R1_WORK *)actor)->body_box = 0;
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
void Big_actor06_r1_face_a_set(s32 unused, FACE_LISTS *face, s32 index) {
    face->face_a_index = 0;
    face->face_a_frame = 0;
    face->face_a_shown = -1;
    face->face_a_list = Big_actor06_r1_face_a_tbl[index];
}

extern s32 Big_actor06_r1_face_b_tbl[];

/* Starts script N on the second face track: rewinds it and points it at the list. */
void Big_actor06_r1_face_b_set(s32 unused, FACE_LISTS *face, s32 index) {
    face->face_b_index = 0;
    face->face_b_frame = 0;
    face->face_b_shown = -1;
    face->face_b_list = Big_actor06_r1_face_b_tbl[index];
}

s32 Uv_cell_offset(s32, s32, s32, s32);
void Model_part_uv_copy(void *, s32, s32);

/* Steps the two face scripts (tracks on model parts 0x11 and 0x13 copied to 0x10 and
   0x12): 0x7E holds the last picture and 0x7F starts over. A changed picture is put
   on the model. */
void Big_actor06_r1_face_step(OBJ_WORK *actor, FaceAnim *face) {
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
        Model_part_uv_copy(actor->model, 0x110010,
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
        Model_part_uv_copy(actor->model, 0x130012,
                      Uv_cell_offset(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

RODATA_FILE(08);
/* Scene actor: plays animation 6 until its own frame count reaches 0x92, then 7 until
 * that ends, then 8. Face lists change at set frames of the scene's cue. */
void Big_actor06_r2_main(BIG_ACTOR06_R2_WORK *actor) {
    typedef struct { s16 x, y, z, w; } Pos_8010702C;
    typedef struct { s32 x, y, z, w; } Fixed_8010702C;
    void Big_actor06_r2_face_a_set();
    void Big_actor06_r2_face_b_set();
    void Big_actor06_r2_face_step();
    FACE_LISTS *state = (u8 *)actor + 0x4E0;

    *(Pos_8010702C *)&actor->prev_x = *(Pos_8010702C *)&actor->x;
    *(Fixed_8010702C *)&actor->prev_x_fixed = *(Fixed_8010702C *)&actor->x_fixed;
    *(Pos_8010702C *)&actor->prev_pitch = *(Pos_8010702C *)&actor->pitch;
    actor->prev_anim_no = actor->anim_no;
    switch (actor->mode) {
    case 0:
        actor->flags |= 2;
        ((void (*)())Obj_model_set)(actor, 0);
        *(s32 *)&actor->scale_x = 0x2000200;
        *(s32 *)&actor->scale_z = 0x200;
        actor->color = 0x4210;
        actor->body_box = 0;
        actor->anim_no = 6;
        actor->prev_anim_no = 0xFF;
        state->anim_start_frame = 0x37;
        state->frame_count = 0;
        Big_actor06_r2_face_a_set(actor, state, 0);
        Big_actor06_r2_face_b_set(actor, state, 0);
        actor->mode++;
    case 1:
        if (state->frame_count == 0x92) {
            actor->mode++;
        }
        break;
    case 2:
        actor->anim_no = 7;
        state->anim_start_frame = 0;
        actor->mode++;
        break;
    case 3:
        if (actor->anim_end == -1) {
            actor->mode++;
        }
        break;
    case 4:
        actor->anim_no = 8;
        actor->mode++;
        break;
    case 5:
        break;
    }
    (*(s16 *)&state->frame_count)++;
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
    if (actor->anim_no != actor->prev_anim_no) {
        Obj_anim_set(actor, actor->anim_no, state->anim_start_frame);
    } else {
        Obj_anim_step((UpdateActor *)actor);
    }
}

extern s32 Big_actor06_r2_face_a_tbl[];

/* Starts script N on the first face track: rewinds it and points it at the list. */
void Big_actor06_r2_face_a_set(s32 unused, FACE_LISTS *face, s32 index) {
    face->face_a_index = 0;
    face->face_a_frame = 0;
    face->face_a_shown = -1;
    face->face_a_list = Big_actor06_r2_face_a_tbl[index];
}

extern s32 Big_actor06_r2_face_b_tbl[];

/* Starts script N on the second face track: rewinds it and points it at the list. */
void Big_actor06_r2_face_b_set(s32 unused, FACE_LISTS *face, s32 index) {
    face->face_b_index = 0;
    face->face_b_frame = 0;
    face->face_b_shown = -1;
    face->face_b_list = Big_actor06_r2_face_b_tbl[index];
}

/* Steps the two face scripts (tracks on model parts 0x11 and 0x13 copied to 0x10 and
   0x12): 0x7E holds the last picture and 0x7F starts over. A changed picture is put
   on the model. */
void Big_actor06_r2_face_step(OBJ_WORK *actor, FaceAnim *face) {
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
        Model_part_uv_copy(actor->model, 0x110010,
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
        Model_part_uv_copy(actor->model, 0x130012,
                      Uv_cell_offset(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

extern s32 Big_actor06_r3_face_a_tbl[];

/* Starts the numbered list of timed frames on the first face track. */
void Big_actor06_r3_face_a_set(BIG_ACTOR06_R3_STATE *anim, s32 index) {
    anim->face_a_index = 0;
    anim->face_a_list = Big_actor06_r3_face_a_tbl[index];
    anim->face_a_wait = 0;
}

extern s32 Big_actor06_r3_face_b_tbl[];

/* Starts the numbered list of timed frames on the second face track. */
void Big_actor06_r3_face_b_set(BIG_ACTOR06_R3_STATE *anim, s32 index) {
    anim->face_b_index = 0;
    anim->face_b_list = Big_actor06_r3_face_b_tbl[index];
    anim->face_b_wait = 0;
}

/* Steps the two face tracks. Each list holds pairs of picture and frames to wait;
 * 0x7E holds and 0x7F starts over. A new picture is copied onto its model part. */
void Big_actor06_r3_face_step(BIG_ACTOR06_R3_WORK *actor, BIG_ACTOR06_R3_STATE *face) {
    s8 wait0;
    s8 wait1;

    wait0 = face->face_a_wait;
    if (wait0 == 0) {
        if (((s8 *)face->face_a_list)[face->face_a_index] != 0x7E) {
            if (((s8 *)face->face_a_list)[face->face_a_index] == 0x7F) {
                face->face_a_index = 0;
            }
            Model_part_uv_copy(actor->model, 0x110010, Uv_cell_offset(((s8 *)face->face_a_list)[face->face_a_index], 0x33, 0x37, 5));
            face->face_a_wait = face->face_a_list[face->face_a_index + 1];
            face->face_a_index += 2;
        }
    } else {
        face->face_a_wait = wait0 - 1;
    }
    wait1 = face->face_b_wait;
    if (wait1 == 0) {
        if (((s8 *)face->face_b_list)[face->face_b_index] != 0x7E) {
            if (((s8 *)face->face_b_list)[face->face_b_index] == 0x7F) {
                face->face_b_index = 0;
            }
            Model_part_uv_copy(actor->model, 0x130012, Uv_cell_offset(((s8 *)face->face_b_list)[face->face_b_index], 0x33, 0x37, 5));
            face->face_b_wait = face->face_b_list[face->face_b_index + 1];
            face->face_b_index += 2;
        }
    } else {
        face->face_b_wait = wait1 - 1;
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
void Big_actor06_r5_main(OBJ_WORK *actor) {
    WideFaceAnim *face = (WideFaceAnim *)((u8 *)actor + 0x4E0);

    Big_actor06_r5_act_tbl[actor->act](actor);
    if ((s8)actor->xD == 0) {
        Obj_anim_step((UpdateActor *)actor);
    }
    Big_actor06_r5_face_step(actor, face);
}

/* Action 0: sets up the model, starts animation 1 and face list 6, then goes to
 * action 1. */
void Big_actor06_r5_act_init(OBJ_WORK *actor) {
    void Big_actor06_r5_face_set();
    void Obj_model_set();

    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x42100200;
    actor->flags |= 2;
    ((void (*)(u8 *, s32))Obj_model_set)(actor, 0);
    Obj_anim_set(actor, 1, 0);
    ((void (*)(u8 *, u8 *, s32))Big_actor06_r5_face_set)(actor, (u8 *)actor + 0x4E0, 6);
    actor->xD = 0;
    actor->act++;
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
void Big_actor06_r5_face_step(OBJ_WORK *actor, WideFaceAnim *face) {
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
        Model_part_uv_copy(actor->model, 0x110010,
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
        Model_part_uv_copy(actor->model, 0x130012,
                      Uv_cell_offset(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

extern u8 Scene_part;
void Big_actor09_r1_face_a_set(s32 unused, FACE_LISTS *entry, s32 index);
void Big_actor09_r1_face_b_set(s32 unused, FACE_LISTS *entry, s32 index);
void Big_actor09_r1_face_step(OBJ_WORK *actor, FaceAnim *face);

/* Scene actor (byte 8 is its step): holds the first pose of animation 1 until frame 10
 * of part 3, then plays it and changes its face at set frames of the cue. */
void Big_actor09_r1_main(UpdateActor *actor) {
    FACE_LISTS *face;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    face = (s8 *)actor + 0x4E0;
    switch (actor->routine) {
    case 0:
        actor->flags |= 2;
        Obj_model_set(actor, 0);
        *(s32 *)&((OBJ_WORK *)actor)->scale_x = 0x02000200;
        *(s32 *)&((OBJ_WORK *)actor)->scale_z = 0x200;
        actor->color = 0x4210;
        actor->action = 1;
        *(s32 *)&((OBJ_WORK *)actor)->body_box = 0;
        actor->prevAction = 0xFF;
        face->anim_start_frame = 0;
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
        Obj_anim_set(actor, actor->action, face->anim_start_frame);
    } else {
        Obj_anim_step(actor);
    }
}

extern s32 Big_actor09_r1_face_a_tbl[];

/* Starts script N on the first face track: rewinds it and points it at the list. */
void Big_actor09_r1_face_a_set(s32 unused, FACE_LISTS *face, s32 index) {
    face->face_a_index = 0;
    face->face_a_frame = 0;
    face->face_a_shown = -1;
    face->face_a_list = Big_actor09_r1_face_a_tbl[index];
}

extern s32 Big_actor09_r1_face_b_tbl[];

/* Starts script N on the second face track: rewinds it and points it at the list. */
void Big_actor09_r1_face_b_set(s32 unused, FACE_LISTS *face, s32 index) {
    face->face_b_index = 0;
    face->face_b_frame = 0;
    face->face_b_shown = -1;
    face->face_b_list = Big_actor09_r1_face_b_tbl[index];
}

/* Advances the two face tracks by one entry a frame: 0x7E holds the last picture and
 * 0x7F starts over. A changed picture is copied onto its model part. */
void Big_actor09_r1_face_step(OBJ_WORK *actor, FaceAnim *face) {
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
        Model_part_uv_copy(actor->model, 0x10000F,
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
        Model_part_uv_copy(actor->model, 0x120011,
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
        *(s32 *)&((OBJ_WORK *)actor)->scale_x = 0x2000200;
        *(s32 *)&((OBJ_WORK *)actor)->scale_z = 0x200;
        actor->color = 0x4210;
        actor->action = 1;
        *(s32 *)&((OBJ_WORK *)actor)->body_box = 0;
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
void Big_actor09_r2_face_a_set(s32 unused, FACE_LISTS *face, s32 index) {
    face->face_a_index = 0;
    face->face_a_frame = 0;
    face->face_a_shown = -1;
    face->face_a_list = Big_actor09_r2_face_a_tbl[index];
}

extern s32 Big_actor09_r2_face_b_tbl[];

/* Starts script N on the second face track: rewinds it and points it at the list. */
void Big_actor09_r2_face_b_set(s32 unused, FACE_LISTS *face, s32 index) {
    face->face_b_index = 0;
    face->face_b_frame = 0;
    face->face_b_shown = -1;
    face->face_b_list = Big_actor09_r2_face_b_tbl[index];
}

/* Advances the two face tracks by one entry a frame: 0x7E holds the last picture and
 * 0x7F starts over. A changed picture is copied onto its model part. */
void Big_actor09_r2_face_step(OBJ_WORK *actor, FaceAnim *face) {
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
        Model_part_uv_copy(actor->model, 0x10000F,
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
        Model_part_uv_copy(actor->model, 0x120011,
                      Uv_cell_offset(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

extern s32 Big_actor09_r3_face_a_tbl[];

/* Starts the numbered list of timed frames on the first face track. */
void Big_actor09_r3_face_a_set(BIG_ACTOR09_R3_FROM_4E0 *anim, s32 index) {
    anim->face_a_index = 0;
    anim->face_a_list = Big_actor09_r3_face_a_tbl[index];
    anim->face_a_wait = 0;
}

extern s32 Big_actor09_r3_face_b_tbl[];

/* Starts the numbered list of timed frames on the second face track. */
void Big_actor09_r3_face_b_set(BIG_ACTOR09_R3_FROM_4E0 *anim, s32 index) {
    anim->face_b_index = 0;
    anim->face_b_list = Big_actor09_r3_face_b_tbl[index];
    anim->face_b_wait = 0;
}

/* Steps the two face tracks. Each list holds pairs of picture and frames to wait;
 * 0x7E holds and 0x7F starts over. A new picture is copied onto its model part. */
void Big_actor09_r3_face_step(BIG_ACTOR09_R3_WORK *actor, BIG_ACTOR09_R3_FROM_4E0 *face) {
    s8 wait0;
    s8 wait1;

    wait0 = face->face_a_wait;
    if (wait0 == 0) {
        if (((s8 *)face->face_a_list)[face->face_a_index] != 0x7E) {
            if (((s8 *)face->face_a_list)[face->face_a_index] == 0x7F) {
                face->face_a_index = 0;
            }
            Model_part_uv_copy(actor->model, 0x10000f, Uv_cell_offset(((s8 *)face->face_a_list)[face->face_a_index], 0x33, 0x37, 5));
            face->face_a_wait = face->face_a_list[face->face_a_index + 1];
            face->face_a_index += 2;
        }
    } else {
        face->face_a_wait = wait0 - 1;
    }
    wait1 = face->face_b_wait;
    if (wait1 == 0) {
        if (((s8 *)face->face_b_list)[face->face_b_index] != 0x7E) {
            if (((s8 *)face->face_b_list)[face->face_b_index] == 0x7F) {
                face->face_b_index = 0;
            }
            Model_part_uv_copy(actor->model, 0x120011, Uv_cell_offset(((s8 *)face->face_b_list)[face->face_b_index], 0x33, 0x37, 5));
            face->face_b_wait = face->face_b_list[face->face_b_index + 1];
            face->face_b_index += 2;
        }
    } else {
        face->face_b_wait = wait1 - 1;
    }
}

extern u8 Scene_work[];

typedef struct { s16 x, y, z, pad; } Vec16_80108668;
typedef struct { s32 x, y, z, pad; } Vec32_80108668;

/* Scene actor (byte 8 is its step): sets up with animation 3 and animates in steps 1
 * and 3. Changes its face at set frames of the scene's cue. */
void Big_actor09_r3_main(BIG_ACTOR09_R3_WORK *actor) {
    SCENE_WORK *scene;
    u8 *face;

    *(Vec16_80108668 *)&actor->prev_x = *(Vec16_80108668 *)&actor->x;
    *(Vec32_80108668 *)&actor->prev_x_fixed = *(Vec32_80108668 *)&actor->x_fixed;
    *(Vec16_80108668 *)&actor->prev_pitch = *(Vec16_80108668 *)&actor->pitch;
    scene = Scene_work;
    face = (u8 *)actor + 0x4E0;
    switch (actor->mode) {
    case 0:
        actor->flags |= 2;
        Obj_model_set((s32)actor, 0);
        *(s32 *)&actor->scale_x = 0x02000200;
        *(s32 *)&actor->scale_z = 0x200;
        actor->color = 0x4210;
        actor->body_box = 0;
        actor->speed_x = 0;
        actor->speed_y = 0;
        actor->speed_z = 0;
        actor->xC = 0;
        actor->xD = 0;
        Big_actor09_r3_face_a_set(face, 0);
        Big_actor09_r3_face_b_set(face, 0);
        Obj_anim_set(actor, 3, 0);
        actor->mode++;
        break;
    case 1:
    case 3:
        Obj_anim_step((UpdateActor *)actor);
        break;
    case 2:
        break;
    }
    if (scene->cue_time == 0xA) {
        Big_actor09_r3_face_b_set(face, 1);
    } else if (scene->cue_time == 0x55) {
        Big_actor09_r3_face_b_set(face, 0);
        Big_actor09_r3_face_a_set(face, 1);
    } else if (scene->cue_time == 0x69) {
        Big_actor09_r3_face_b_set(face, 1);
    } else if (scene->cue_time == 0x96) {
        Big_actor09_r3_face_b_set(face, 0);
    } else if (scene->cue_time == 0xA0 || scene->cue_time == 0xAA) {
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
        *(s32 *)&((OBJ_WORK *)actor)->scale_x = 0x02000200;
        *(s32 *)&((OBJ_WORK *)actor)->scale_z = 0x200;
        actor->color = 0x4210;
        *(s32 *)&((OBJ_WORK *)actor)->body_box = 0;
        actor->forward = 0;
        actor->rise = 0;
        ((OBJ_WORK *)actor)->speed_z = 0;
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
        *(s32 *)&((OBJ_WORK *)actor)->scale_x = 0x2000200;
        *(s32 *)&((OBJ_WORK *)actor)->scale_z = 0x42100200;
        *(s32 *)&((OBJ_WORK *)actor)->body_box = 0;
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
void Big_actor0B_r1_init(BIG_ACTOR0B_R1_WORK *actor, s32 unused, FACE_LISTS *face) {
    actor->flags |= 2;
    Obj_model_set(actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x200;
    actor->color = 0x4210;
    actor->anim_no = 9;
    actor->body_box = 0;
    actor->prev_anim_no = 0xFF;
    face->frame_count = 0;
    face->anim_start_frame = 0;
    Big_actor0B_r1_face_a_set(actor, face, 6);
    Big_actor0B_r1_face_b_set(actor, face, 9);
    actor->act = 0;
    actor->mode++;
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
void Big_actor0B_r1_face_a_set(s32 unused, FACE_LISTS *face, s32 index) {
    face->face_a_index = 0;
    face->face_a_frame = 0;
    face->face_a_shown = -1;
    face->face_a_list = Big_actor0B_r1_face_a_tbl[index];
}

extern s32 Big_actor0B_r1_face_b_tbl[];

/* Starts script N on the second face track: rewinds it and points it at the list. */
void Big_actor0B_r1_face_b_set(s32 unused, FACE_LISTS *face, s32 index) {
    face->face_b_index = 0;
    face->face_b_frame = 0;
    face->face_b_shown = -1;
    face->face_b_list = Big_actor0B_r1_face_b_tbl[index];
}

/* Steps the two looping frame lists of a face (0x7E holds, 0x7F restarts) and copies the picture of a
   track whose frame changed onto its model part. */
void Big_actor0B_r1_face_step(OBJ_WORK *actor, FaceAnim *face) {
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
        Model_part_uv_copy(actor->model, 0x110010,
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
        Model_part_uv_copy(actor->model, 0x130012,
                      Uv_cell_offset(face->track[1].frame, 0x2A, 0x40, 6));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

RODATA_FILE(10);
/* Scene actor (byte 8 is its step): changes its animation and face lists at set parts
 * and frames of the scene's cue. */
void Big_actor0B_r2_main(void *arg) {
#define actor ((UpdateActor *)arg)
#define PART (((SCENE_WORK *)scene)->part)
#define CUE_TIME (((SCENE_WORK *)scene)->cue_time)
#define FACE_A(index) ((void (*)(void *, void *, s32))Big_actor0B_r2_face_a_set)(actor, face, index)
#define FACE_B(index) ((void (*)(void *, void *, s32))Big_actor0B_r2_face_b_set)(actor, face, index)
    extern u8 Scene_work[];
    void Big_actor0B_r2_face_a_set(s32 unused, FACE_LISTS *entry, s32 index);
    void Big_actor0B_r2_face_b_set(s32 unused, FACE_LISTS *entry, s32 index);
    void Big_actor0B_r2_face_step(OBJ_WORK *actor_, FaceAnim *face);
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
        *(s32 *)&((OBJ_WORK *)arg)->scale_x = 0x2000200;
        *(s32 *)&((OBJ_WORK *)arg)->scale_z = 0x200;
        actor->color = 0x4210;
        actor->action = 1;
        *(s32 *)&((OBJ_WORK *)arg)->body_box = 0;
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
void Big_actor0B_r2_face_a_set(s32 unused, FACE_LISTS *face, s32 index) {
    face->face_a_index = 0;
    face->face_a_frame = 0;
    face->face_a_shown = -1;
    face->face_a_list = Big_actor0B_r2_face_a_tbl[index];
}

extern s32 Big_actor0B_r2_face_b_tbl[];

/* Starts script N on the second face track: rewinds it and points it at the list. */
void Big_actor0B_r2_face_b_set(s32 unused, FACE_LISTS *face, s32 index) {
    face->face_b_index = 0;
    face->face_b_frame = 0;
    face->face_b_shown = -1;
    face->face_b_list = Big_actor0B_r2_face_b_tbl[index];
}

/* Steps the two looping frame lists of a face (0x7E holds, 0x7F restarts) and copies the picture of a
   track whose frame changed onto its model part. */
void Big_actor0B_r2_face_step(OBJ_WORK *actor, FaceAnim *face) {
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
        Model_part_uv_copy(actor->model, 0x110010,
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
        Model_part_uv_copy(actor->model, 0x130012,
                      Uv_cell_offset(face->track[1].frame, 0x2A, 0x40, 6));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

extern s32 Big_actor0B_r3_face_a_tbl[];

/* Starts the numbered list of timed frames on the first face track. */
void Big_actor0B_r3_face_a_set(BIG_ACTOR0B_R3_STATE *anim, s32 index) {
    anim->face_a_index = 0;
    anim->face_a_list = Big_actor0B_r3_face_a_tbl[index];
    anim->face_a_wait = 0;
}

extern s32 Big_actor0B_r3_face_b_tbl[];

/* Starts the numbered list of timed frames on the second face track. */
void Big_actor0B_r3_face_b_set(BIG_ACTOR0B_R3_STATE *anim, s32 index) {
    anim->face_b_index = 0;
    anim->face_b_list = Big_actor0B_r3_face_b_tbl[index];
    anim->face_b_wait = 0;
}

/* Steps the two face tracks. Each list holds pairs of picture and frames to wait;
 * 0x7E holds and 0x7F starts over. A new picture is copied onto its model part. */
void Big_actor0B_r3_face_step(BIG_ACTOR0B_R3_WORK *actor, BIG_ACTOR0B_R3_STATE *face) {
    s8 wait0;
    s8 wait1;

    wait0 = face->face_a_wait;
    if (wait0 == 0) {
        if (((s8 *)face->face_a_list)[face->face_a_index] != 0x7E) {
            if (((s8 *)face->face_a_list)[face->face_a_index] == 0x7F) {
                face->face_a_index = 0;
            }
            Model_part_uv_copy(actor->model, 0x110010, Uv_cell_offset(((s8 *)face->face_a_list)[face->face_a_index], 0x2A, 0x40, 6));
            face->face_a_wait = face->face_a_list[face->face_a_index + 1];
            face->face_a_index += 2;
        }
    } else {
        face->face_a_wait = wait0 - 1;
    }
    wait1 = face->face_b_wait;
    if (wait1 == 0) {
        if (((s8 *)face->face_b_list)[face->face_b_index] != 0x7E) {
            if (((s8 *)face->face_b_list)[face->face_b_index] == 0x7F) {
                face->face_b_index = 0;
            }
            Model_part_uv_copy(actor->model, 0x130012, Uv_cell_offset(((s8 *)face->face_b_list)[face->face_b_index], 0x2A, 0x40, 6));
            face->face_b_wait = face->face_b_list[face->face_b_index + 1];
            face->face_b_index += 2;
        }
    } else {
        face->face_b_wait = wait1 - 1;
    }
}

/* Scene actor that acts only in part 2 of a shot: sets up on frame 1 of the cue,
 * animates in frames 0x16 to 0x3D and from 0x1AF on, and changes its face at set frames. */
void Big_actor0B_r3_main(BIG_ACTOR0B_R3_WORK *actor) {
    extern u8 Scene_part;
    extern s32 Scene_cue_time;
    u8 *face = (u8 *)actor + 0x4E0;
    SCENE_WORK *scene = Scene_work;

    *(ActorVector *)&actor->prev_x = *(ActorVector *)&actor->x;
    *(ActorFixed *)&actor->prev_x_fixed = *(ActorFixed *)&actor->x_fixed;
    *(ActorVector *)&actor->prev_pitch = *(ActorVector *)&actor->pitch;
    if (Scene_part == 2) {
        if (Scene_cue_time == 1) {
            actor->flags |= 2;
            Obj_model_set(actor, 0);
            *(s32 *)&actor->scale_x = 0x02000200;
            *(s32 *)&actor->scale_z = 0x200;
            actor->color = 0x4210;
            actor->body_box = 0;
            actor->speed_x = 0;
            actor->speed_y = 0;
            actor->speed_z = 0;
            actor->xC = 0;
            actor->xD = 0;
            Big_actor0B_r3_face_a_set(face, 0);
            Big_actor0B_r3_face_b_set(face, 0);
            Obj_anim_set(actor, 5, 0);
        } else if ((Scene_cue_time >= 0x16 && Scene_cue_time < 0x3E) || Scene_cue_time >= 0x1AF) {
            Obj_anim_step(actor);
        }
        switch (scene->cue_time) {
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
void Big_actor0B_r4_main(OBJ_WORK *actor) {
    WideFaceAnim *face = (WideFaceAnim *)((u8 *)actor + 0x4E0);

    Big_actor0B_r4_act_tbl[actor->act](actor);
    if ((s8)actor->xD == 0) {
        Obj_anim_step((UpdateActor *)actor);
    }
    Big_actor0B_r4_face_step(actor, face);
}

/* Action 0: sets up the model, then takes the action and animation for the scene's
 * shot (2, 4, 8 or 11; otherwise it stays in action 0). A non-zero byte 0xD keeps the animation
 * from advancing. */
void Big_actor0B_r4_act_init(OBJ_WORK *actor) {
    extern u8 Scene_shot;
    void Big_actor0B_r4_face_set();
    u8 *face;

    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x42100200;
    actor->flags |= 2;
    Obj_model_set(actor, 0);
    face = (u8 *)actor + 0x4E0;
    switch (Scene_shot) {
    case 2:
        Obj_anim_set(actor, 1, 0);
        actor->act = 1;
        break;
    case 4:
        actor->z = 0xFA;
        Obj_anim_set(actor, 3, 0);
        actor->act = 3;
        break;
    case 8:
        actor->z = 0xF0;
        Obj_anim_set(actor, 4, 0);
        actor->act = 4;
        break;
    case 11:
        Obj_anim_set(actor, 7, 0);
        actor->act = 5;
        actor->xD++;
        break;
    }
    Big_actor0B_r4_face_set(actor, face, 0);
    actor->step = 0;
    actor->xD++;
}

/* Action 1: face list 0 and a running animation at first; the animation is frozen at
 * frame 0x14 of the cue, and the face list changes at frames 0x23 and 0x122. */
void Big_actor0B_r4_act1(OBJ_WORK *arg0) {
    void Big_actor0B_r4_face_set(s32 unused, ChannelPair *face, s32 index);
    OBJ_WORK *actor = arg0;
    ChannelPair *face = (ChannelPair *)((u8 *)actor + 0x4E0);

    if (actor->step == 0) {
        actor->xD = 0;
        actor->step++;
        Big_actor0B_r4_face_set((s32)actor, face, 0);
    }
    switch (Scene_cue_time) {
    case 0x14:
        actor->xD++;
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
void Big_actor0B_r4_act2(OBJ_WORK *actor) {
    u8 *face = (u8 *)actor + 0x4E0;

    if (actor->step == 0) {
        Obj_anim_set(actor, 2, 0);
        Big_actor0B_r4_face_set((s32)actor, (void *)face, 3);
        actor->xD = 0;
        actor->step++;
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
void Big_actor0B_r4_act3(OBJ_WORK *actor) {
    void Big_actor0B_r4_face_set();
    u8 *face = (u8 *)actor + 0x4E0;

    if (actor->step == 0) {
        ((void (*)(u8 *, u8 *, s32))Big_actor0B_r4_face_set)(actor, face, 6);
        actor->xD = 0;
        actor->step++;
    }
    if (Scene_cue_time == 0x37) {
        ((void (*)(u8 *, u8 *, s32))Big_actor0B_r4_face_set)(actor, face, 7);
    }
}

void Big_actor0B_r4_face_set();

/* Action 4: changes the face list, the animation and whether it is frozen at set
 * frames of the scene's cue. */
void Big_actor0B_r4_act4(OBJ_WORK *actor) {
    u8 *face = (u8 *)actor + 0x4E0;

    switch (*(s32 *)&Scene_cue_time) {
    case 1:
    case 0x2D:
        ((void (*)(void *, void *, s32))Big_actor0B_r4_face_set)(actor, face, 8);
        break;
    case 5:
        ((void (*)(void *, void *, s32))Big_actor0B_r4_face_set)(actor, face, 9);
        actor->xD = 0;
        break;
    case 0x50:
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 5, 0);
        actor->xD = 0;
        break;
    case 0x78:
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 6, 0);
        ((void (*)(void *, void *, s32))Big_actor0B_r4_face_set)(actor, face, 8);
        actor->xD = 0;
        break;
    case 0xB4:
        ((void (*)(void *, void *, s32))Big_actor0B_r4_face_set)(actor, face, 9);
        actor->xD++;
        break;
    }
}

void Big_actor0B_r4_face_set(s32 unused, ChannelPair *channels, s32 index);

/* Action 5: starts face list 10 once. The animation is left as it is. */
void Big_actor0B_r4_act5(OBJ_WORK *actor) {
    ChannelPair *face = (ChannelPair *)((u8 *)actor + 0x4E0);

    if (actor->step == 0) {
        Big_actor0B_r4_face_set((s32)actor, face, 0xA);
        actor->step++;
    }
}

/* Action 6: changes the face list and animation at set frames of the scene's cue. A
 * cue routine of scene 0x34 selects this action. */
void Big_actor0B_r4_act6(OBJ_WORK *actor) {
    ChannelPair *face = (ChannelPair *)((u8 *)actor + 0x4E0);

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
        actor->xD = 0;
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
        actor->xD = 0;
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
void Big_actor0B_r4_face_step(OBJ_WORK *actor, WideFaceAnim *face) {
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
        Model_part_uv_copy(actor->model, 0x110010,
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
        Model_part_uv_copy(actor->model, 0x130012,
                      Uv_cell_offset(face->track[1].frame, 0x2A, 0x40, 6));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

/* Entry: runs the mode routine. */
void Big_actor0F_main(OBJ_WORK *obj) {
    Big_actor0F_mode_tbl[obj->mode](obj);
}

void Hud_alert_mark_hold();
extern u8 **Big_actor_param_tbl;
typedef struct { s32 object, state; } Slot_8010A530;
typedef struct { s16 x, y, z, pad; } Vec16_8010A530;

/* Mode 0. Model, scale and colour; life is 16 times byte 8 of the kind's row in
   Big_actor_param_tbl. Starts it on its circle round the origin (pause 0x80, shot delay 0x3C),
   clears the eight hit words; sets the life gauge's mark blinking. Then mode 1, action 0. */
void Big_actor0F_init(BIG_ACTOR0F_WORK *actor) {
    extern Slot_8010A530 Big_actor0F_hit_word_tbl[];
    BIG_ACTOR0F_STATE *own;
    u32 i;
    s16 life;
    u8 lifeUnit;
    u8 kind;
    u8 **table;

    actor->scale_x = 0x200;
    actor->scale_y = 0x200;
    actor->scale_z = 0x200;
    actor->color = 0x4210;
    actor->pitch = 0;
    actor->heading = 0x400;
    actor->roll = 0;
    actor->speed_z = 0;
    actor->speed_y = 0;
    actor->speed_x = 0;
    actor->accel_z = 0;
    actor->accel_y = 0;
    actor->accel_x = 0;
    actor->flags |= 2;
    Obj_model_set((s32)actor, 0);
    own = &actor->state.circle_heading;
    Hud_alert_mark_hold();
    kind = actor->kind;
    actor->death_done = 0;
    table = Big_actor_param_tbl;
    actor->body_box = 0;
    lifeUnit = table[kind][8];
    actor->life_before = 0;
    actor->airborne = 1;
    own->center_x = 0;
    own->center_y = 0;
    own->center_z = 0;
    life = lifeUnit * 16;
    actor->life_max = life;
    actor->life = life;
    *(Vec16_8010A530 *)&own->return_x = *(Vec16_8010A530 *)&own->center_x;
    own->circle_heading = actor->heading + 0x400;
    actor->x = own->center_x;
    actor->z = own->center_z - 0xE00;
    actor->y = own->center_y - 0x800;
    actor->x_fixed = actor->x << 16;
    actor->z_fixed = actor->z << 16;
    actor->y_fixed = actor->y << 16;
    for (i = 0; i < 8; i++) {
        Big_actor0F_hit_word_tbl[i].object = 0;
        Big_actor0F_hit_word_tbl[i].state = 0;
    }
    own->action_timer = 0x80;
    own->shot_timer = 0x3C;
    own->shot_count = 0;
    Obj_anim_set(actor, 0, 0);
    actor->mode = 1;
    actor->act = 0;
    actor->step = 0;
    actor->xB = 0;
}

extern void (*Big_actor0F_act_tbl[])(UpdateActor *);
void Big_actor0F_damage_take(UpdateActor *);
void Big_actor0F_hit_add(OBJ_WORK *actor);

/* Mode 1. Saves the pose, takes this frame's damage, runs the action, then changes or steps the
   animation. Adds its hit spheres again unless it is in mode 2 or action 3 (dying). */
void Big_actor0F_play(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    actor->color = 0x4210;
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
void Sound_call(s32, s32, s32);
void Big_actor0F_die_start(BIG_ACTOR0F_WORK *arg0);

/* Unless already dying (action 3), takes the damage of the first of the eight hit words that has
   any off life, with sound 0xA0 and a flash. At 0 or less it starts the death. */
void Big_actor0F_damage_take(UpdateActor *target) {
    extern Hit_8010A7E4 Big_actor0F_hit_word_tbl[];
    OBJ_WORK *actor = (u8 *)target;
    s32 i;
    s32 damage;

    if (actor->act == 3) {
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
    actor->life -= damage;
    Sound_call(0xA0, 0, 0);
    actor->color = 0x7FFF;
    if (actor->life <= 0) {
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
void Big_actor0F_hit_add(OBJ_WORK *actor) {
    u32 i;

    for (i = 0; i < 8; i++) {
        Big_actor0F_hit_word_tbl[i].state = 0;
        Big_actor0F_hit_pos_tbl[i] = *(Vec_8010A884 *)((u8 *)actor + Big_actor0F_hit_joint_tbl[i] * 8 + 0x180);
        if (i == 0) {
            Hit_sphere_add(&Big_actor0F_hit_pos_tbl[0], Big_actor0F_hit_radius_tbl[0], 0, 0x8000, actor->id,
                          &Big_actor0F_hit_word_tbl[0].state, 0x04080000, 0, 0);
        } else {
            Hit_sphere_add(&Big_actor0F_hit_pos_tbl[i], Big_actor0F_hit_radius_tbl[i], 0, 0x8000, actor->id,
                          &Big_actor0F_hit_word_tbl[i].state, 0x04080000, 0, 0x80);
        }
    }
}

#include "stage_orbit_8010a9cc.h"
/* Action 0. Flies a circle of radius 0xE00 round the origin, 0x800 above the centre height,
   firing homing shots in bursts of three. After its pause, 1 chance in 64 each frame to start
   action 1 (the pass) or action 2 (the climb and dive). */
void Big_actor0F_act_circle(BIG_ACTOR0F_WORK *actor) {
    void Big_actor0F_pass_start();
    void Big_actor0F_dive_start();
    void Big_actor0F_homing_shot_spawn();
    s32 rcos(s16);
    s32 rsin(s16);
    Orbit_8010A9CC *own = (Orbit_8010A9CC *)(&actor->state.circle_heading);

    actor->heading = ((u16)actor->heading - 0xC) & 0xFFF;
    own->heading = ((u16)actor->heading - 0x400) & 0xFFF;
    actor->x = (u32)(rsin(own->heading) * 7) >> 3;
    actor->y = own->height - 0x800;
    actor->z = (u32)(rcos(own->heading) * 7) >> 3;
    actor->x_fixed = actor->x << 16;
    actor->y_fixed = actor->y << 16;
    actor->z_fixed = actor->z << 16;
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
void Big_actor0F_act_pass(OBJ_WORK *work) {
    Big_actor0F_act_pass_step_tbl[work->step](work);
}

/* Action 1 step 0: flies straight for 0x40 frames. Then sets the centre of a turn 0x700 units to
   one side (animation 1) and goes to the next step. */
void Big_actor0F_act_pass_out(BIG_ACTOR0F_WORK *arg0) {
    typedef struct { s16 x, y, z, pad; } Vec_8010AB78;
    typedef struct { u8 pad0[2]; s16 timer; s16 count; u8 pad6[0x1A - 6]; Vec_8010AB78 pos; s16 angle; } Work_8010AB78;
    void Obj_move_by_heading(void *, s16, s16, s16);
    void Vec_move_by_heading();
    BIG_ACTOR0F_WORK *actor = arg0;
    Work_8010AB78 *own = (Work_8010AB78 *)(&actor->state.circle_heading);
    s32 fixed[4];

    Obj_move_by_heading(actor, actor->speed_x, actor->speed_y, actor->speed_z);
    if (own->timer == 0) {
        actor->anim_no = 1;
        own->pos = *(Vec_8010AB78 *)&actor->x;
        own->angle = ((u16)actor->heading - 0x400) & 0xFFF;
        fixed[0] = own->pos.x << 16;
        fixed[1] = own->pos.y << 16;
        fixed[2] = own->pos.z << 16;
        Vec_move_by_heading(&own->pos, fixed, own->angle, 0x7000, 0, 0);
        own->timer = 0x40;
        own->count = 0;
        own->angle = (own->angle + 0x800) & 0xFFF;
        actor->step++;
    } else {
        own->timer--;
    }
}

#include "stage_vectors_8010ac6c.h"
/* Action 1 step 1: half a turn of radius 0x700 round the saved centre (0x20 a frame for 0x40
   frames), changing animation on the way. Then 0x58 frames for the next step. */
void Big_actor0F_act_pass_turn(BIG_ACTOR0F_WORK *actor) {
    extern void Sound_call(s32, s32, s32);
    void Vec_move_by_heading();
    BIG_ACTOR0F_STATE *own = &actor->state;
    Pos_8010AC6C pos;
    Fixed_8010AC6C fixed;

    if (actor->anim_no == 1 && actor->anim_end != 0) {
        actor->anim_no = 3;
    }
    if (own->action_timer == 0x14) {
        actor->anim_no = 2;
    }
    if (actor->anim_no == 2 && actor->anim_end != 0) {
        actor->anim_no = 0;
    }
    if (own->action_timer == 0) {
        actor->anim_no = 0;
        Sound_call(0x1A4, 0, 0);
        own->action_timer = 0x58;
        own->shot_timer = 0;
        actor->step++;
    } else {
        pos = *(Pos_8010AC6C *)&own->turn_center_x;
        fixed.x = pos.x << 16;
        fixed.y = pos.y << 16;
        fixed.z = pos.z << 16;
        Vec_move_by_heading(&pos, &fixed, own->turn_angle, 0x7000, 0, 0);
        own->turn_angle = ((u16)own->turn_angle - 0x20) & 0xFFF;
        *(Pos_8010AC6C *)&actor->x = pos;
        *(Fixed_8010AC6C *)&actor->x_fixed = fixed;
        actor->heading = ((u16)actor->heading - 0x20) & 0xFFF;
        ((u16)own->action_timer)--;
    }
}

s32 Vec_move_by_heading();
void Big_actor0F_side_shot_try();

/* Action 1 step 2: flies straight, dropping pairs of shots while the player is near. At the end
   of the time sets the second turn's centre and goes to the next step. */
void Big_actor0F_act_pass_drop(BIG_ACTOR0F_WORK *actor) {
    typedef struct { s16 x, y, z, pad; } SVec_8010AE0C;
    typedef struct { s32 x, y, z, pad; } LVec_8010AE0C;
    LVec_8010AE0C fixed;

    ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed_x, actor->speed_y, actor->speed_z);
    if (actor->state.action_timer == 0) {
        actor->anim_no = 1;
        *(SVec_8010AE0C *)&actor->state.turn_center_x = *(SVec_8010AE0C *)&actor->x;
        actor->state.turn_angle = ((u16)actor->heading - 0x400) & 0xFFF;
        fixed.x = actor->state.turn_center_x << 16;
        fixed.y = actor->state.turn_center_y << 16;
        fixed.z = actor->state.turn_center_z << 16;
        ((void (*)(void *, void *, s32, s32, s32, s32))Vec_move_by_heading)(&actor->state.turn_center_x, &fixed, actor->state.turn_angle, 0x7000, 0, 0);
        actor->state.action_timer = 0x40;
        actor->state.turn_angle = ((u16)actor->state.turn_angle + 0x800) & 0xFFF;
        actor->step++;
    } else {
        ((void (*)(void *))Big_actor0F_side_shot_try)(actor);
        ((u16)actor->state.action_timer)--;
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

void Big_actor0F_circle_resume();

/* Action 1 step 4: flies straight until the time runs out, then is put back on the circle. */
void Big_actor0F_act_pass_end(BIG_ACTOR0F_WORK *actor) {
    Obj_move_by_heading(actor, actor->speed_x, actor->speed_y, actor->speed_z);
    if (actor->state.action_timer == 0) {
        Big_actor0F_circle_resume(actor);
    } else {
        actor->state.action_timer -= 1;
    }
}

/* Action 2, the dive: climbs, dives toward the middle, stays there spraying shots and flies on to the far
   side of the circle. Runs the step routine (byte 0xA). */
void Big_actor0F_act_dive(OBJ_WORK *work) {
    Big_actor0F_act_dive_step_tbl[work->step](work);
}

/* Action 2 step 0: climbs until the animation gives its cue, then animation 4 and a 0x22 frame
   turn. */
void Big_actor0F_act_dive_climb(BIG_ACTOR0F_WORK *actor) {
    Obj_move_by_heading(actor, actor->speed_x, actor->speed_y, actor->speed_z);
    if (((s8 *)actor)[0xA7] != 0) {
        actor->anim_no = 4;
        actor->state.action_timer = 0x22;
        actor->step++;
    }
}

void Obj_move_by_heading(void *, s16, s16, s16);

/* Action 2 step 1: moves for 0x22 frames, turning 0x20 a frame except in the last two, then
   animation 7. */
void Big_actor0F_act_dive_turn(BIG_ACTOR0F_WORK *actor) {
    if (actor->state.action_timer == 0) {
        actor->anim_no = 7;
        actor->step++;
        return;
    }
    Obj_move_by_heading(actor, actor->speed_x, actor->speed_y, actor->speed_z);
    if (actor->state.action_timer >= 3) {
        actor->heading = (u16) (((u16)actor->heading - 0x20) & 0xFFF);
    }
    actor->state.action_timer = (s16) ((u16) actor->state.action_timer - 1);
}

void Sound_call(s32, s32, s32);

/* Action 2 step 2: waits for the animation's cue, then sets the dive (forward 0x400, down 0x900)
   for 0x20 frames with sound 0x1A7. */
void Big_actor0F_act_dive_wait(BIG_ACTOR0F_WORK *actor) {
    if (actor->anim_end != 0) {
        actor->speed_x = 0x400;
        actor->speed_y = 0x900;
        actor->speed_z = 0;
        actor->state.action_timer = 0x20;
        Sound_call(0x1A7, 0, 0);
        actor->step++;
    }
}

void Obj_move_by_heading(void *, s16, s16, s16);

/* Action 2 step 3: dives until the time runs out, then 0x5A frames for the next step. */
void Big_actor0F_act_dive_fall(BIG_ACTOR0F_WORK *actor) {
    if (actor->state.action_timer == 0) {
        actor->state.action_timer = 0x5A;
        actor->state.shot_timer = 0;
        actor->step++;
        return;
    }
    Obj_move_by_heading(actor, actor->speed_x, actor->speed_y, actor->speed_z);
    actor->state.action_timer = (s16) ((u16) actor->state.action_timer - 1);
}

extern u8 Big_actor0F_bob_tbl[];

/* Action 2 step 4: for 0x5A frames stays in place, bobbing by the wave table and spraying shots.
   Then forward 0x500, down 0x180 for 0x40 frames with sound 0x1A8. */
void Big_actor0F_act_dive_shoot(BIG_ACTOR0F_WORK *actor) {
    s16 timer = actor->state.action_timer;

    if (timer == 0) {
        actor->speed_x = 0x500;
        actor->speed_y = 0x180;
        actor->state.action_timer = 0x40;
        Sound_call(0x1A8, 0, 0);
        actor->step++;
    } else {
        actor->y_fixed = (actor->y += (s8)Big_actor0F_bob_tbl[timer & 0xF]) << 16;
        Big_actor0F_spray_shot_try(actor);
        (actor->state.action_timer)--;
    }
}

void Obj_move_by_heading(void *, s16, s16, s16);

/* Action 2 step 5: flies on for 0x40 frames, still going down a little, across to the far side of the
   circle. Then animation 8. */
void Big_actor0F_act_dive_cross(BIG_ACTOR0F_WORK *actor) {
    if (actor->state.action_timer == 0) {
        actor->anim_no = 8;
        actor->step++;
        return;
    }
    Obj_move_by_heading(actor, actor->speed_x, actor->speed_y, actor->speed_z);
    actor->state.action_timer = (s16) ((u16) actor->state.action_timer - 1);
}

void Big_actor0F_circle_resume();

/* Action 2 step 6: turns 0x20 a frame until the animation's cue, then is put back on the circle. */
void Big_actor0F_act_dive_return(OBJ_WORK *actor) {
    actor->heading = (u16) (((u16)actor->heading - 0x20) & 0xFFF);
    if (actor->anim_end != 0) {
        Big_actor0F_circle_resume();
    }
}

void Sound_fade_request(s32);
void Hud_alert_mark_off();
void Big_actor0F_die_move();
extern u8 Sound_fade_bits;

/* Action 3, dying: moves with blasts. Once no sound fade is pending, requests fade bits 0x10 and
   turns the life gauge's mark off. After 0x96 frames and the fade, byte 0xC = 1 and mode 2. */
void Big_actor0F_act_die(BIG_ACTOR0F_WORK *actor) {
    s16 timer;
    BIG_ACTOR0F_STATE *own;

    Big_actor0F_die_move();
    own = &actor->state.circle_heading;
    if ((actor->step == 0) && (Sound_fade_bits == 0)) {
        Sound_fade_request(0x10);
        Hud_alert_mark_off();
        actor->step++;
    }
    timer = own->action_timer;
    if (timer == 0) {
        if ((actor->step != 0) && (Sound_fade_bits == 0)) {
            actor->death_done = 1;
            actor->mode = 2;
            actor->act = 0;
            actor->step = 0U;
        }
    } else {
        own->action_timer = (s16) (timer - 1);
    }
}

/* Puts the actor back at the saved place and heading on its circle: action 0, a pause of 0x80 and
   a shot delay of 0x1E. */
void Big_actor0F_circle_resume(UpdateActor *actor) {
    actor->pos = *(ActorVector *)&((BIG_ACTOR0F_WORK *)actor)->state.return_x;
    actor->rot.y = ((BIG_ACTOR0F_WORK *)actor)->state.return_heading;
    actor->fixed.x = actor->pos.x << 16;
    actor->fixed.y = actor->pos.y << 16;
    actor->fixed.z = actor->pos.z << 16;
    ((BIG_ACTOR0F_WORK *)actor)->state.action_timer = 0x80;
    ((BIG_ACTOR0F_WORK *)actor)->state.shot_timer = 0x1E;
    ((BIG_ACTOR0F_WORK *)actor)->state.shot_count = 0;
    actor->step = 0;
    actor->padA[0] = 0;
}

#include "stage_home_8010b58c.h"
/* Starts action 1, the pass: saves place and heading to come back to, then flies forward at speed
   0x600 for 0x40 frames. */
void Big_actor0F_pass_start(BIG_ACTOR0F_WORK *actor) {
    *(Vec_8010B58C *)&actor->state.return_x = *(Vec_8010B58C *)&actor->x;
    actor->state.action_timer = 0x40;
    actor->speed_x = 0x600;
    actor->speed_y = 0;
    actor->speed_z = 0;
    actor->act = 1;
    actor->step = 0;
    actor->state.return_heading = (u16)actor->heading;
}

void Sound_call(s32, s32, s32);
s32 rcos(s16);
s32 rsin(s16);

/* Starts action 2, the climb and dive: the place to come back to is set on the circle half a turn
   round from the current heading. Then animation 5, climbing at 0x600, sound 0x1A6. */
void Big_actor0F_dive_start(BIG_ACTOR0F_WORK *actor) {
    s16 circleAngle;
    s16 backHeading;

    backHeading = ((u16)actor->heading + 0x800) & 0xFFF;
    circleAngle = (backHeading - 0x400) & 0xFFF;
    actor->state.return_heading = backHeading;
    actor->state.circle_heading = circleAngle;
    actor->state.return_x = (s16) ((u32) (rsin(circleAngle) * 7) >> 3);
    actor->state.return_y = (s16) ((u16)actor->state.center_y - 0x800);
    actor->state.return_z = (s16) ((u32) (rcos(actor->state.circle_heading) * 7) >> 3);
    actor->anim_no = 5;
    Sound_call(0x1A6, 0, 0);
    actor->speed_y = -0x600;
    actor->speed_x = 0;
    actor->speed_z = 0;
    actor->act = 2;
    actor->step = 0;
}

/* Starts dying (action 3): animation 9, 0x96 frames, slow forward drift, voices 0x11 and 0x13
   off, and four emitters of effect kind 0 at points on the body. The call passes five of the six
   arguments, so the emitters' last one is whatever is on the stack. */
void Big_actor0F_die_start(BIG_ACTOR0F_WORK *arg0) {
    typedef struct { s16 x, y, z, pad; } Vec_8010B68C;
    typedef struct { u8 joint, drop; } Piece_8010B68C;
    typedef struct { s16 pad0, timer, count; u8 pad6[0x24 - 6]; s32 handle[4]; } Work_8010B68C;
    extern Piece_8010B68C Big_actor0F_body_point_tbl[];
    BIG_ACTOR0F_WORK *actor = arg0;
    void Sound_voice_off(s32);
    Work_8010B68C *own = (Work_8010B68C *)(&actor->state.circle_heading);
    Vec_8010B68C pos;
    u32 i;

    Obj_anim_set(actor, 9, 0);
    own->timer = 0x96;
    actor->speed_x = 0x280;
    own->count = 0;
    actor->speed_y = 1;
    Sound_voice_off(0x11);
    Sound_voice_off(0x13);
    for (i = 0; i < 4; i++) {
        pos = *(Vec_8010B68C *)((u8 *)actor + Big_actor0F_body_point_tbl[i].joint * 8 + 0x180);
        pos.y -= Big_actor0F_body_point_tbl[i].drop;
        own->handle[i] = ((s32 (*)(void *, s32, s32, s32, s32))Effect00_emitter_spawn)(&pos, 0x80, 1, 0x10, -8);
    }
    actor->act = 3;
    actor->step = 0;
}

#include "stage_emitter_8010b7a4.h"
/* One frame of the dying actor: moves it, sets off three blasts at random joints every few
   frames, and keeps the four emitters on their body points. */
void Big_actor0F_die_move(actor)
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

    Obj_move_by_heading(actor, ((OBJ_WORK *)actor)->speed_x, ((OBJ_WORK *)actor)->speed_y, ((OBJ_WORK *)actor)->speed_z);
    if (((BIG_ACTOR0F_STATE *)own)->shot_timer == 0) {
        ((BIG_ACTOR0F_STATE *)own)->shot_timer = (s8)Big_actor0F_blast_wait_tbl[rand() & 7];
        for (i = 0; i < 3; i++) {
            joint = Big_actor0F_blast_joint_tbl[rand() & 0xF];
            blast = Effect_alloc();
            if (blast != 0) {
                ((EFFECT80_WORK *)blast)->flags = 5;
                ((EFFECT80_WORK *)blast)->kind = 0x80;
                ((EFFECT80_WORK *)blast)->variant = 2;
                *(Pos_8010B7A4 *)&((EFFECT80_WORK *)blast)->pos_x = ((Pos_8010B7A4 *)(actor + 0x180))[joint]; /* model joint */
                ((EFFECT80_WORK *)blast)->blast_row = 2;
            }
        }
    } else {
        (((BIG_ACTOR0F_STATE *)own)->shot_timer)--;
    }
    for (i = 0; i < 4; i++) {
        pos = ((Pos_8010B7A4 *)(actor + 0x180))[Big_actor0F_body_point_tbl[i].joint];
        pos.y -= Big_actor0F_body_point_tbl[i].drop;
        ((EFFECT_WORK *)((BIG_ACTOR0F_STATE *)own)->emitters[i])->x = pos.x;
        ((EFFECT_WORK *)((BIG_ACTOR0F_STATE *)own)->emitters[i])->y = pos.y;
        ((EFFECT_WORK *)((BIG_ACTOR0F_STATE *)own)->emitters[i])->z = pos.z;
    }
}

void Big_actor0F_side_shot_spawn();

/* While the player is within 4000, spawns a shot from each side every third frame. The spread is
   wider when nearer (level 0, 2 or 3; level 1 is always overwritten by 2). */
void Big_actor0F_side_shot_try(BIG_ACTOR0F_WORK *actor) {
    s32 spread;

    if (actor->player_dist <= 0xF42400) {
        if (actor->state.shot_timer == 0) {
            actor->state.shot_timer = 2;
            spread = actor->player_dist <= 0x53EC60;
            if (actor->player_dist <= 0x557300) {
                spread = 2;
            }
            if (actor->player_dist <= 0x225510) {
                spread = 3;
            }
            ((void (*)(void *, s32, s32))Big_actor0F_side_shot_spawn)(actor, 0, spread);
            ((void (*)(void *, s32, s32))Big_actor0F_side_shot_spawn)(actor, 1, spread);
            ((void (*)(s32, s32, s32))Sound_call)(0x1A5, 0, 0);
        } else {
            (actor->state.shot_timer)--;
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
void Big_actor0F_spray_shot_try(BIG_ACTOR0F_WORK *actor) {
    if (actor->state.shot_timer == 0) {
        actor->state.shot_timer = 2;
        Big_actor0F_spray_shot_spawn(actor, actor->state.shot_count);
        Big_actor0F_spray_shot_spawn(actor, actor->state.shot_count + 4);
        actor->state.shot_count = (actor->state.shot_count + 1) & 3;
        Sound_call(0x1A9, 0, 0);
    } else {
        actor->state.shot_timer -= 1;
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
void Big_actor0F_spray_shot_spawn(BIG_ACTOR0F_WORK *actor, s32 index) {
    extern Offset_8010BC84 Big_actor0F_spray_shot_offset_tbl[];
    extern s16 Big_actor0F_spray_shot_height_tbl[];
    extern s16 Big_actor0F_spray_shot_turn_tbl[];
    extern s16 Big_actor0F_spray_shot_fall_tbl[];
    Fixed_8010BC84 fixed;
    Vec_8010BC84 dir;
    Shot_8010BC84 *shot;

    ((void (*)(void *, s32, s32, s32, s32))Vec_offset_by_heading)(&fixed, (actor->heading + Big_actor0F_spray_shot_turn_tbl[rand() & 7]) & 0xFFF, 0x400, 0, 0);
    Vec_fixed_to_short(&fixed, &dir);
    shot = ((Shot_8010BC84 *(*)(void))Shot_alloc)();
    if (shot != NULL) {
        shot->active = 3;
        shot->kind = 1;
        shot->x4 = 0;
        shot->xF = 4;
        shot->pos.x = (u16)actor->joint5_x;
        shot->pos.y = (u16)actor->joint5_y - Big_actor0F_spray_shot_height_tbl[index & 3];
        shot->pos.z = (u16)actor->joint5_z;
        shot->fixed.x = shot->pos.x << 16;
        shot->fixed.y = shot->pos.y << 16;
        shot->fixed.z = shot->pos.z << 16;
        ((void (*)(void *, void *, s32, s32, s32, s32))Vec_move_by_heading)(&shot->pos, &shot->fixed, actor->heading, Big_actor0F_spray_shot_offset_tbl[index].forward, 0, Big_actor0F_spray_shot_offset_tbl[index].up);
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
extern s32 Player_body_pos;

/* Spawns a shot of kind 0, variant 6, above joint 10 with a random upward aim; its target is the
   point at Player_body_pos. */
void Big_actor0F_homing_shot_spawn(BIG_ACTOR0F_WORK *actor) {
    s32 scale[4];
    s16 rot[4];
    SHOT00_WORK *shot = Shot_alloc();

    if (shot != NULL) {
        shot->flags = 1;
        shot->variant = 6;
        shot->kind = 0;
        shot->target_pos = &Player_body_pos;
        shot->x = actor->joint10_x;
        shot->y = actor->joint10_y - 0x100;
        shot->z = actor->joint10_z;
        shot->x_fixed = shot->x << 16;
        shot->y_fixed = shot->y << 16;
        shot->z_fixed = shot->z << 16;
        rot[2] = 0;
        rot[0] = -(rand() & 0x3FF);
        rot[1] = rand() & 0xFFF;
        RotMatrixYXZ(rot, &shot->matrix[0]);
        scale[0] = scale[1] = scale[2] = 0x200;
        ScaleMatrix(&shot->matrix[0], scale);
    }
}

void Big_actor0F_die_move();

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
void Big_actor0F_r1_init(BIG_ACTOR0F_R1_WORK *actor, s32 unused, s32 *channels) {
    s32 Big_actor03_spawn();

    actor->flags |= 2;
    Obj_model_set(actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x200;
    actor->color = 0x4210;
    actor->prev_anim_no = 0xFF;
    actor->body_box = 0;
    actor->anim_no = 0;
    actor->speed_x = 0x300;
    actor->speed_y = 0;
    actor->speed_z = 0;
    actor->xC = 0;
    actor->xD = 0;
    channels[0] = Big_actor03_spawn(actor, 2, channels + 1);
    actor->act = 0;
    actor->mode++;
}

#define actor ((u8 *)arg0)
#define other ((u8 *)arg1)
/* Mode 1, driven by the scene's bytes: moves forward from time 0x3C of shot 0; the frame after time 1 of
   shot 1 it frees the ribbon; goes to mode 2 when byte 9 of the scene (the part) is 5. */
void Big_actor0F_r1_play(BIG_ACTOR0F_R1_WORK *arg0, SCENE_WORK *arg1, void *arg2) {
    s32 Big_actor_free(s32);

    switch (actor[9]) {
    case 0:
        if (other[9] == 0 && ((SCENE_WORK *)other)->cue_time >= 0x3C) {
            Obj_move_by_heading(actor, 0x100, 0, 0);
            break;
        }
        if (other[9] == 1 && ((SCENE_WORK *)other)->cue_time == 1) {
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
void Big_actor0F_r1_leave(Swinger_8010C1C4 *actor, OBJ_WORK *work) {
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
        if ((s32)work->examine_box < 0x97) {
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
    void Obj_anim_step_pose();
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
        *(s32 *)&((OBJ_WORK *)actor)->scale_x = 0x2000200;
        *(s32 *)&((OBJ_WORK *)actor)->scale_z = 0x200;
        actor->color = 0x4210;
        *(s32 *)&((OBJ_WORK *)actor)->body_box = 0;
        actor->forward = 0;
        actor->rise = 0;
        ((OBJ_WORK *)actor)->speed_z = 0;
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
            ((OBJ_WORK *)actor)->accel_y = 4;
            ((OBJ_WORK *)actor)->speed_z = -0x140;
            ((OBJ_WORK *)actor)->accel_z = -4;
            actor->routine++;
        }
        ((void (*)(void *))Obj_anim_step_pose)(actor);
        Obj_model_build_rot(actor);
        break;
    case 5:
        ((OBJ_WORK *)actor)->speed_z += ((OBJ_WORK *)actor)->accel_z;
        actor->rot.z += ((OBJ_WORK *)actor)->speed_z >> 4;
        actor->pos.x += actor->forward;
        actor->rise += ((OBJ_WORK *)actor)->accel_y;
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
void Big_actor12_main(OBJ_WORK *actor) {
    Big_actor12_variant_tbl[actor->variant](actor, (u8 *)actor + 0x3C0);
}

/* Variant 0: sets the model up once, then moves toward -z until it is at the depth given by its script
   byte 0 to 4 (0x1E00 plus 0x540 for each), and slows to a stop there. With 5 or more it stays where it
   is. */
void Big_actor12_advance_run(BIG_ACTOR12_WORK *actor) {
    s8 row;

    *(ActorVector *)&actor->prev_x = *(ActorVector *)&actor->x;
    *(ActorFixed *)&actor->prev_x_fixed = *(ActorFixed *)&actor->x_fixed;
    *(ActorVector *)&actor->prev_pitch = *(ActorVector *)&actor->pitch;
    actor->prev_anim_no = actor->anim_no;
    if (actor->mode == 0) {
        actor->flags |= 0x42;
        Obj_model_set_extra(actor, 0);
        *(s32 *)&actor->scale_x = 0x0C000C00;
        *(s32 *)&actor->scale_z = 0xC00;
        actor->color = 0x4210;
        actor->body_box = 0;
        actor->anim_no = 0;
        actor->prev_anim_no = 0xFF;
        actor->speed_z = 0;
        actor->act = 0;
        actor->mode++;
    }
    row = actor->xC;
    if (row < 5) {
        if (actor->z > row * 0x540 + 0x1E00) {
            actor->speed_z = -((5 - row) * 4);
        } else if (actor->speed_z < 0) {
            actor->speed_z += 8;
            if (actor->speed_z > 0) {
                actor->speed_z = 0;
            }
        }
    }
    actor->z += actor->speed_z;
    actor->z_fixed = actor->z << 16;
    if (actor->anim_no != actor->prev_anim_no) {
        Obj_anim_set(actor, actor->anim_no, 0);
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
void Big_actor12_fight_run(OBJ_WORK *actor, OBJ_WORK *work) {
    *(Vec16_8010C880 *)&actor->prev_x = *(Vec16_8010C880 *)&actor->x;
    *(Vec32_8010C880 *)&actor->prev_x_fixed = *(Vec32_8010C880 *)&actor->x_fixed;
    *(Vec16_8010C880 *)&actor->prev_pitch = *(Vec16_8010C880 *)&actor->pitch;
    actor->prev_anim_no = actor->anim_no;
    ((BIG_ACTOR12_FROM_3C0 *)work)->random_value = rand();
    Big_actor12_color_set(actor, work, 0xC, 0x4210);
    Big_actor12_mode_tbl[actor->mode](actor, work);
    if (actor->anim_no != actor->prev_anim_no) {
        Obj_anim_set(actor, actor->anim_no, 0);
    } else {
        Obj_anim_step((UpdateActor *)actor);
    }
    ((BIG_ACTOR12_FROM_3C0 *)work)->frame_count += 1;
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
void Big_actor12_init(BIG_ACTOR12_WORK *arg0, BIG_ACTOR12_FROM_3C0 *arg1) {
    extern Vec_8010C994 Big_actor12_point_tbl[];
    void Sight_probe_init();
    s32 Big_actor03_spawn();
    BIG_ACTOR12_WORK *actor = arg0;
    Work_8010C994 *work = arg1;
    Setup_8010C994 *setup;
    s16 i;
    Vec_8010C994 *point;

    actor->flags |= 0x42;
    ((void (*)(void *, s32))Obj_model_set_extra)(actor, 0);
    *(s32 *)&actor->scale_x = 0xC000C00;
    *(s32 *)&actor->scale_z = 0xC00;
    setup = ((Setup_8010C994 **)Big_actor_param_tbl)[actor->kind];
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
    actor->life = actor->life_before = actor->life_max =
        work->shown[9] + work->shown[0] + work->shown[1] + work->shown[2];
    ((void (*)(void *, void *, s32, s32))Big_actor12_color_set)(actor, work, 12, 0x4210);
    for (i = 0; i < 16; i++) {
        point = &work->points[i];
        point->x = Big_actor12_point_tbl[i].x + (u16)actor->x;
        point->y = Big_actor12_point_tbl[i].y + (u16)actor->y;
        point->z = Big_actor12_point_tbl[i].z + (u16)actor->z;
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
    actor->prev_anim_no = 0xFF;
    actor->xC = 0;
    actor->speed_z = 0;
    actor->speed_y = 0;
    actor->speed_x = 0;
    actor->accel_z = 0;
    actor->accel_y = 0;
    actor->accel_x = 0;
    actor->body_box = 0;
    actor->anim_no = 0;
    actor->mode = 1;
    actor->act = 0;
    actor->step = 0;
    actor->xB = 0;
}

#include "stage_cloud_work_8010cc54.h"

/* Mode 1 of the fighting variant: takes hits, runs the action (byte 9) and picks the next one when flag 1
   says it has ended; after action 10 goes to mode 2. Hits count while flag 2 is on, from the init routine
   onward. */
void Big_actor12_play(OBJ_WORK *actor, CloudWork_8010CC54 *work) {
    extern void (*Big_actor12_act_tbl[])();
    void Big_actor12_damage_take();
    void Big_actor12_parts_update();
    void Big_actor12_hit_add();
    void Big_actor12_message_update(void *, void *);

    if (work->flags & 2) {
        Big_actor12_damage_take(actor, work);
    }
    Big_actor12_parts_update(actor, work);
    Big_actor12_act_tbl[actor->act](actor, work);
    if (work->flags & 1) {
        switch (actor->act) {
        case 0:
            actor->act = 9;
            break;
        case 3:
        case 5:
            actor->act = (work->flags & 0x40) ? 2 : 7;
            break;
        case 1:
        case 6:
            actor->act = (work->flags & 0x40) ? 4 : 8;
            break;
        case 2:
        case 4:
            actor->act = (work->flags & 0x40) ? 0xA : 9;
            break;
        case 7:
            if (work->flags & 0x40) {
                actor->act = 2;
            } else if (work->flags & 0x10) {
                actor->act = 1;
            } else if (work->flags & 0x20) {
                actor->act = 2;
            }
            break;
        case 8:
            if (work->flags & 0x40) {
                actor->act = 4;
            } else if (work->flags & 8) {
                actor->act = 3;
            } else if (work->flags & 0x20) {
                actor->act = 4;
            }
            break;
        case 9:
            if (work->flags & 0x40) {
                actor->act = 0xA;
            } else if (work->flags & 8) {
                actor->act = 5;
            } else if (work->flags & 0x10) {
                actor->act = 6;
            }
            break;
        case 10:
            actor->mode = 2;
            actor->act = 0;
            break;
        }
        actor->step = 0;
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

void Big_actor12_to_middle_accel_set(OBJ_WORK *arg0, OBJ_WORK *arg1);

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
void Big_actor12_act_side_attack(OBJ_WORK *actor, Work_8010D6EC *work) {
    extern s16 Sin64_tbl[];
    s32 muzzle = -1;

    if (actor->step == 0) {
        work->hits = 0;
        if (actor->act == 7) {
            work->countA++;
        } else {
            work->countB++;
        }
        work->baseY = actor->y;
        work->timer = 0;
        if (work->flags & 0x40) {
            work->flags |= 1;
            return;
        }
        actor->step++;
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
    actor->y = work->baseY + ((Sin64_tbl[work->timer & 0x3F] * 0x40) >> 12);
    actor->y_fixed = actor->y << 16;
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
    void Big_actor12_act_final_enter(OBJ_WORK *, OBJ_WORK *);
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
    void Sound_call2(s32, void *);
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
    void Sound_call2();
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
void Big_actor12_hit_add(OBJ_WORK *actor, Cloud_8010E514 *cloud) {
    extern Offset_8010E514 Big_actor12_point_tbl[];
    s16 i;

    for (i = 0; i < 16; i++) {
        Point_8010E514 *point = &cloud->points[i];

        point->x = Big_actor12_point_tbl[i].x + (u16)actor->x;
        point->y = Big_actor12_point_tbl[i].y + (u16)actor->y;
        point->z = Big_actor12_point_tbl[i].z + (u16)actor->z;
        if (i < 12) {
            cloud->trails[i].value = 0;
        }
    }
    for (i = 0; i < 12; i++) {
        Hit_sphere_add(&cloud->points[i], Big_actor12_point_tbl[i].size, 0, 0x8000, actor->id,
                      (s32 *)&cloud->trails[i], 0x04880000, 0, 0x80);
    }
    Obj_solid_add((UpdateActor *)actor, 1, -1, 0);
}

#define actor ((u8 *)arg0)
#define talk ((u8 *)arg1)
/* Shows the lowest requested message that has not been shown, one at a time, out of seven. A line
   marked as shown while it still waits for the message window stops the message there. */
void Big_actor12_message_update(void *arg0, void *arg1) {
    void MojiTaskExec2(s32, s32);
    extern s32 Moji_flag;
    void Cd_xa_control(s32, s32, s32);
    void Moji_task_kill(s32);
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
void Big_actor12_to_middle_accel_set(OBJ_WORK *actor, OBJ_WORK *work) {
    s16 time;
    s16 push;
    s16 push_back;

    time = work->z;
    if (time < 0x1BC) {
        switch (time) {                          /* irregular */
        case 0x0:
            actor->accel_z = 1;
            break;
        case 0xAC:
            push = -1;
            if (actor->act == 2) {
                push = 1;
            }
            actor->accel_x = push;
            break;
        case 0xBC:
            actor->accel_x = 0;
            break;
        case 0x120:
            actor->accel_y = -1;
            actor->accel_z = -1;
            break;
        case 0x130:
            actor->accel_y = 0;
            /* fallthrough */
        case 0x10:
            actor->accel_z = 0;
            break;
        case 0x1AC:
            push_back = 1;
            if (actor->act == 2) {
                push_back = -1;
            }
            actor->accel_x = push_back;
            actor->accel_y = 1;
            break;
        }
        work->z = (s16) ((u16) work->z + 1);
        return;
    }
    work->z = 0;
    work->x = (u16) ((u16)work->x | 5);
    actor->accel_x = 0;
    actor->accel_y = 0;
    actor->accel_z = 0;
}

/* The accelerations of actions 5 and 6 by frame, from the middle to a side station (action 6 is the
   mirror); after 0x1BC frames sets flags 1 and 4. */
void Big_actor12_to_side_accel_set(OBJ_WORK *actor, OBJ_WORK *work) {
    s16 push;

    if (work->z < 0x1BC) {
        switch (work->z) {
        case 0:
            push = -1;
            if (actor->act == 6) {
                push = 1;
            }
            actor->accel_x = push;
            actor->accel_y = 1;
            break;
        case 0x10:
            actor->accel_x = 0;
            actor->accel_y = 0;
            break;
        case 0x8C:
            actor->accel_y = -1;
            actor->accel_z = -1;
            break;
        case 0x9C:
            actor->accel_y = 0;
            actor->accel_z = 0;
            break;
        case 0x100:
            push = 1;
            if (actor->act == 6) {
                push = -1;
            }
            actor->accel_x = push;
            break;
        case 0x110:
            actor->accel_x = 0;
            break;
        case 0x1AC:
            actor->accel_z = 1;
            break;
        }
        ((u16)work->z)++;
    } else {
        work->z = 0;
        work->x |= 5;
        actor->accel_x = 0;
        actor->accel_y = 0;
        actor->accel_z = 0;
    }
}

/* First step of action 10: asks for a message, moves by timed accelerations in y and z, then puts the
   actor at its place, opens part 9 to hits (flag 0x80) and goes to the next step. */
void Big_actor12_act_final_enter(OBJ_WORK *actor, OBJ_WORK *work) {
    if (((BIG_ACTOR12_FROM_3C0 *)work)->step_timer < 0xB0) {
        switch (((BIG_ACTOR12_FROM_3C0 *)work)->step_timer) {
        case 0:
            ((BIG_ACTOR12_FROM_3C0 *)work)->message_wanted |= 0x20;
            actor->accel_y = 1;
            actor->accel_z = 1;
            break;
        case 0x10:
            actor->accel_y = 0;
        case 0x30:
            actor->accel_z = 0;
            break;
        case 0x20:
            actor->accel_z = -1;
            break;
        case 0xA0:
            actor->accel_y = -1;
            break;
        }
        ((u16)((BIG_ACTOR12_FROM_3C0 *)work)->step_timer)++;
    } else {
        ((BIG_ACTOR12_FROM_3C0 *)work)->step_timer = 0;
        ((BIG_ACTOR12_FROM_3C0 *)work)->work_flags |= 0x84;
        actor->accel_y = 0;
        actor->accel_z = 0;
        actor->step++;
    }
    actor->speed_y += (u16)actor->accel_y;
    actor->speed_z += (u16)actor->accel_z;
    actor->y += (u16)actor->speed_y;
    actor->z += (u16)actor->speed_z;
    if (((BIG_ACTOR12_FROM_3C0 *)work)->work_flags & 4) {
        actor->x = 0;
        actor->y = ((BIG_ACTOR12_FROM_3C0 *)work)->placed_y = -0x200;
        actor->z = 0x1A00;
        ((BIG_ACTOR12_FROM_3C0 *)work)->work_flags &= 0xFFFB;
    }
    actor->y_fixed = actor->y << 16;
    actor->z_fixed = actor->z << 16;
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
void Big_actor12_attack_pick(OBJ_WORK *actor, OBJ_WORK *work) {
    s32 step = (((BIG_ACTOR12_FROM_3C0 *)work)->random_value >> 5) & 7;

    switch (actor->act) {
    case 7:
        if (((BIG_ACTOR12_FROM_3C0 *)work)->act8_count <= ((BIG_ACTOR12_FROM_3C0 *)work)->act9_count) {
            if (step == 0) {
                ((BIG_ACTOR12_FROM_3C0 *)work)->work_flags |= 0x21;
            } else {
                ((BIG_ACTOR12_FROM_3C0 *)work)->work_flags |= 0x11;
            }
        } else {
            if (step != 0) {
                ((BIG_ACTOR12_FROM_3C0 *)work)->work_flags |= 0x21;
            } else {
                ((BIG_ACTOR12_FROM_3C0 *)work)->work_flags |= 0x11;
            }
        }
        break;
    case 8:
        if (((BIG_ACTOR12_FROM_3C0 *)work)->act7_count <= ((BIG_ACTOR12_FROM_3C0 *)work)->act9_count) {
            if (step == 0) {
                ((BIG_ACTOR12_FROM_3C0 *)work)->work_flags |= 0x21;
            } else {
                ((BIG_ACTOR12_FROM_3C0 *)work)->work_flags |= 9;
            }
        } else {
            if (step == 0) {
                ((BIG_ACTOR12_FROM_3C0 *)work)->work_flags |= 9;
            } else {
                ((BIG_ACTOR12_FROM_3C0 *)work)->work_flags |= 0x21;
            }
        }
        break;
    case 9:
        if (((BIG_ACTOR12_FROM_3C0 *)work)->act7_count <= ((BIG_ACTOR12_FROM_3C0 *)work)->act8_count) {
            if (step != 0) {
                ((BIG_ACTOR12_FROM_3C0 *)work)->work_flags |= 9;
            } else {
                ((BIG_ACTOR12_FROM_3C0 *)work)->work_flags |= 0x11;
            }
        } else {
            if (step == 0) {
                ((BIG_ACTOR12_FROM_3C0 *)work)->work_flags |= 9;
            } else {
                ((BIG_ACTOR12_FROM_3C0 *)work)->work_flags |= 0x11;
            }
        }
        break;
    }
}

void Sound_call2(s32, void *);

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
void Big_actor12_side_shot_spawn(OBJ_WORK *actor, Work_8010EE0C *work, s32 muzzle) {
    Shot_8010EE0C *shot;
    Flash_8010EE0C *flash;
    Vec_8010EE0C *pos;
    s32 index;

    if (actor->act == 8) {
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
            if (actor->act == 8) {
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
void Big_actor12_middle_shot_spawn(OBJ_WORK *actor, OBJ_WORK *work, s32 index) {
    SHOT_WORK *shot = Shot_alloc();

    if (shot != NULL) {
        shot->flags = 1;
        shot->kind = 7;
        shot->variant = 2;
        shot->xC = index;
        shot->xD = (((BIG_ACTOR12_FROM_3C0 *)work)->random_value >> 2) & 1;
        shot->xE = 1;
        shot->xF = ((BIG_ACTOR12_FROM_3C0 *)work)->shot_attack;
        ((SHOT07_WORK *)shot)->target = &Player_body_pos;
        shot->x = (u16)actor->x + Big_actor12_middle_shot_x + (s16)(index % 4) * 0xC8;
        shot->y = (u16)actor->y + Big_actor12_middle_shot_y;
        shot->z = (u16)actor->z + Big_actor12_middle_shot_z;
        Sound_call2(0x1A1, &shot->x);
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
    OBJ_WORK *self = (u8 *)actor;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    if (actor->routine == 0) {
        actor->flags |= 2;
        Obj_model_set_extra(actor, 0);
        *(s32 *)&self->scale_x = 0x0C000C00;
        *(s32 *)&self->scale_z = 0xC00;
        actor->color = 0x4210;
        self->body_box = 0;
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
void Big_actor12_r2_points_set(OBJ_WORK *actor, OBJ_WORK *work);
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
void Big_actor12_r2_init(OBJ_WORK *arg0, void *arg1) {
    s32 Big_actor03_spawn();
    OBJ_WORK *actor = arg0;
    OBJ_WORK *work = arg1;

    actor->flags |= 2;
    Obj_model_set_extra(actor, 0);
    *(s32 *)&actor->scale_x = 0x0C000C00;
    *(s32 *)&actor->scale_z = 0xC00;
    actor->color = 0x4210;
    actor->body_box = 0;
    actor->xC = 0;
    actor->speed_x = 0;
    actor->speed_z = 0;
    *(s32 *)&work->flags = Big_actor03_spawn(actor, 1, &work->mode);
    *(s32 *)&work->x4 = Big_actor03_spawn(actor, 1, &work->accel_z);
    Obj_anim_set(actor, 0, 0);
    actor->mode++;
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
void Big_actor12_r2_mode2(OBJ_WORK *actor) {
    void Obj_anim_step_pose();

    if (Scene_part == 1 || Scene_part == 3) {
        if ((s8)actor->xC < 0x78) {
            ((u16)actor->pitch)++;
            actor->xC++;
        }
        actor->y += 8;
        actor->y_fixed = actor->y << 16;
    } else if (Scene_part == 4) {
        actor->xC = 0;
        actor->mode++;
    }
    Obj_anim_step_pose(actor);
    Obj_model_build_rot(actor);
}

void Obj_anim_step_pose();

/* Only animates the pose and rebuilds the model's rotation. */
void Big_actor12_r2_mode3(void *actor) {
    Obj_anim_step_pose();
    Obj_model_build_rot(actor);
}

/* Turns and scales eighteen table offsets by the actor's rotation and adds its position, giving the
   points in the work block. */
void Big_actor12_r2_points_set(OBJ_WORK *actor, OBJ_WORK *work) {
    typedef struct { s16 x, y, z, pad; } SVec_8010F600;
    typedef struct { s32 x, y, z, pad; } LVec_8010F600;
    extern LVec_8010F600 Big_actor12_r2_points_scale;
    extern SVec_8010F600 Big_actor12_r2_point_tbl[];
    void ApplyMatrixSV();
    void RotMatrixYXZ();
    void ScaleMatrix();
    s32 matrix[8];
    LVec_8010F600 scale;
    s8 i;

    scale = Big_actor12_r2_points_scale;
    matrix[0] = 0x1000;
    matrix[1] = 0;
    matrix[2] = 0x1000;
    matrix[3] = 0;
    matrix[4] = 0x1000;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    ((void (*)(void *, void *))RotMatrixYXZ)(&actor->pitch, matrix);
    ((void (*)(void *, void *))ScaleMatrix)(matrix, &scale);
    for (i = 0; i < 0x12; i++) {
        ApplyMatrixSV(matrix, &Big_actor12_r2_point_tbl[i], (SVec_8010F600 *)(&work->mode) + i);
        *(u16 *)&(*(SVec_8010F600 *)((u8 *)work + (i << 3) + 8)).x += (u16)actor->x;
        *(u16 *)&(*(SVec_8010F600 *)((u8 *)work + (i << 3) + 8)).y += (u16)actor->y;
        *(u16 *)&(*(SVec_8010F600 *)((u8 *)work + (i << 3) + 8)).z += (u16)actor->z;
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
extern Places_8010F7DC Big_actor12_r3_start_places;

/* Action 0: picks one of three start places by the scene's cue shot (9, 10 or any other), sets the
   model up and goes to action 1, 2 or 3 to match. */
void Big_actor12_r3_act_start(BIG_ACTOR12_R3_WORK *actor) {
    Places_8010F7DC places = Big_actor12_r3_start_places;
    s32 index;
    ActorVector *place;

    actor->flags |= 2;
    index = 0;
    switch (Scene_shot) {
    case 0:
        actor->heading = -0x30;
        actor->roll = 0x40;
        actor->move_style = 0;
        break;
    case 9:
        index = 1;
        break;
    case 10:
        index = 2;
        actor->roll = 0x30;
        break;
    }
    place = &places.place[index];
    actor->x = place->x;
    actor->y = place->y;
    actor->z = place->z;
    actor->act = index + 1;
    Obj_model_set_extra(actor, &actor->variant);
    *(s32 *)&actor->scale_x = 0x0C000C00;
    *(s32 *)&actor->scale_z = 0xC00;
    actor->color = 0x4210;
    Obj_anim_set(actor, 0, 0);
}

/* Action 1, chosen by byte 0xC: 1 moves along x in steps that shrink with cue time; 2 moves on
   slowly while turning; any other value stays. */
void Big_actor12_r3_act1(BIG_ACTOR12_R3_WORK *part) {
    if (part->move_style == 1) {
        part->x += 0x6E - ((Scene_cue_time - 0x186) / 20) * 0xF;
    } else if (part->move_style == 2) {
        part->x += 8;
        part->roll -= 1;
    }
}

/* Action 2: moves along x and turns for the first 0x30 frames of the cue, then only moves, faster. */
void Big_actor12_r3_act2(OBJ_WORK *actor) {
    if (Scene_cue_time < 0x30) {
        actor->roll += 2;
        actor->x += 5;
        return;
    }
    actor->x += 0x18;
}

/* Action 3, by cue time: moves along x, then moves slower while turning, then bobs up and down. */
void Big_actor12_r3_act3(OBJ_WORK *actor) {
    if (Scene_cue_time < 0x64) {
        actor->x += 0x28;
    } else if (Scene_cue_time < 0x8C) {
        actor->roll -= 2;
        actor->x += 0xC;
    } else {
        actor->y += Sin64_tbl[*(u16 *)0x1F800002 & 0x3F] >> 11;
    }
}

/* Action 4: starts at x 0, y -0xBB8, z 0 and moves toward -z by 0x30 each frame. */
void Big_actor12_r3_act4(OBJ_WORK *actor) {
    if (actor->step == 0) {
        actor->roll = 0;
        actor->x = 0;
        actor->y = -0xBB8;
        actor->z = 0U;
        actor->step++;
    }
    actor->z -= 0x30;
}

/* Entry: runs the mode routine. */
void Shot00_main(SHOT_WORK *obj) {
    Shot00_mode_tbl[obj->mode](obj);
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

extern Kind_80109AA8 Shot00_kind_tbl[];
#define KINDS_80109AA8 Shot00_kind_tbl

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

void Shot00_hit_add(SHOT00_WORK *actor);
void Shot00_trail_queue(u8 *work);
void VectorNormalS(void *, void *);
void Vec_turn_toward(void *, void *, void *, s32, s32);
s32 Shot_hit_check(void *, s32);
void Shot00_matrix_set(SHOT00_WORK *);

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

extern ShotKind_8011B998 Shot00_kind_speed_tbl[];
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

#define KIND_8011B998 Shot00_kind_speed_tbl[shot->opts]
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

void Sound_call2(s32, void *);

/* Start routine 1 of a homing shot: sets the count at byte 0xC to 10 for the
   per-frame routine and plays sound 0x141 at the shot. */
void Shot00_start1(SHOT00_WORK *shot) {
    shot->sound_delay = 0xA;
    Sound_call2(0x141, &shot->x);
}

/* Does nothing. */
void Shot00_frame0_none(void) {
}

void Sound_call2(s32, void *);

/* Per-frame routine 1 of a homing shot: counts byte 0xC down to 0 and plays sound
   0x142 on the frame it goes from 1 to 0. */
void Shot00_frame1(SHOT00_WORK *shot) {
    s8 count;

    count = shot->sound_delay;
    if (count != 0) {
        if (count == 1) {
            Sound_call2(0x142, &shot->x);
        }
        shot->sound_delay = (s8) ((u8) shot->sound_delay - 1);
    }
}

void Shot00_blast_spawn();

/* Has no code of its own: only calls Shot00_blast_spawn. */
void Shot00_hit0_blast(void) {
    Shot00_blast_spawn();
}

void Shot00_blast_spawn();

/* Has no code of its own: only calls Shot00_blast_spawn. */
void Shot00_hit1_blast(void) {
    Shot00_blast_spawn();
}

void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
extern u8 Shot00_hit_radius_tbl[];
extern u8 Shot00_hit_attack_tbl[];
/* Adds the shot's hit sphere for this frame, with the radius and attack of its
   variant's record, then clears the shot's hit word. */
void Shot00_hit_add(SHOT00_WORK *shot) {
    ((void (*)(void *, s32, s32, s32, s32, void *, s32, s32, s32)) Hit_sphere_add)(
        &shot->x, Shot00_hit_radius_tbl[shot->variant * 0x2C], 0, 0x8000, shot->id, &shot->hit_word,
        Shot00_hit_attack_tbl[shot->variant * 0x2C] | 0x040A0000, 0, 0x80);
    shot->hit_word = 0;
}

s32 ratan2(s32, s32);
/* Points the shot's matrix along its velocity (pitch and heading) at scale 0x200. */
void Shot00_matrix_set(SHOT00_WORK *arg) {
    SHOT00_WORK *shot = arg;
    s16 rot[4];
    s32 scale[4];
    s32 dx;
    s32 dz;

    dx = shot->speed_x;
    dz = shot->speed_z;
    rot[0] = ratan2(shot->speed_y, SquareRoot0(dx * dx + dz * dz));
    rot[1] = ratan2(dx, dz) + 0x800;
    rot[2] = 0;
    scale[0] = scale[1] = scale[2] = 0x200;
    RotMatrixYXZ(rot, &shot->matrix[0]);
    ScaleMatrix(&shot->matrix[0], scale);
}

/* Spawns a blast (effect 0x80, variant 0x42) where the shot is. */
void Shot00_blast_spawn(SHOT00_WORK *shot) {
    EFFECT_WORK *blast = Effect_alloc();

    if (blast != 0) {
        blast->flags = 5;
        blast->kind = 0x80;
        blast->variant = 0x42;
        *(u16 *)&((EFFECT80_WORK *)blast)->pos_x = (u16)shot->x;
        *(u16 *)&((EFFECT80_WORK *)blast)->pos_y = (u16)shot->y;
        *(u16 *)&((EFFECT80_WORK *)blast)->pos_z = (u16)shot->z;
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
        prim[2] = *(s32 *)&((SHOT00_WORK *)shot)->trail_positions[i * 4];
        prim[4] = *(s32 *)&((SHOT00_WORK *)shot)->trail_positions[i * 4 + 2];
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
void Shot01_main(SHOT_WORK *actor) {
    *(ActorVec16 *)&actor->prev_x = *(ActorVec16 *)&actor->x;
    *(ActorVec32 *)&actor->prev_x_fixed = *(ActorVec32 *)&actor->x_fixed;
    *(ActorVec16 *)&actor->prev_pitch = *(ActorVec16 *)&actor->pitch;
    Shot01_mode_tbl[actor->mode](actor);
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
extern u8 Shot01_v_tbl[], Shot01_v2_tbl[];
/* Moves the thrown shot by its speed and acceleration, turning it or cycling six frames. Frees it when its time ends
   or it reaches height 0; a hit or the map sends it to removal, and unless byte 0xF has 0x4 the block is damaged.
   After the free it still goes on to the hit tests. */
void Shot01_play(SHOT01_WORK *actor) {
    s32 frame;
    s32 hit;

    actor->life_timer--;
    if (!(actor->options & 1)) {
        actor->spin = (actor->spin + 8) & 0x3F;
    } else {
        frame = (0xF0 - actor->life_timer) % 6;
        if (!(actor->options & 8)) {
            actor->sprite_u = Shot01_uv_tbl[frame * 2];
            actor->sprite_v = Shot01_v_tbl[frame * 2];
        } else {
            actor->sprite_u = Shot01_uv2_tbl[frame * 2];
            actor->sprite_v = Shot01_v2_tbl[frame * 2];
        }
        actor->sprite_color = 0x2C808080;
        Shadow_queue_pos(&actor->x, 0x30, 0x200, 0);
    }
    if ((actor->life_timer != 0) && (actor->y < 0)) {
        actor->speed_x += (u16)actor->accel_x;
        actor->speed_y += (u16)actor->accel_y;
        actor->speed_z += (u16)actor->accel_z;
        actor->x_fixed += actor->speed_x << 8;
        actor->y_fixed += actor->speed_y << 8;
        actor->z_fixed += actor->speed_z << 8;
        Vec_fixed_to_short(&actor->x_fixed, &actor->x);
        actor->sprite_x = (u16)actor->x;
        actor->sprite_y = (u16)actor->y;
        actor->sprite_z = (u16)actor->z;
    } else {
        actor->flags = 0;
        Shot_free(actor);
    }
    if (actor->hit_word & 0x02000000) {
        actor->hit_word = 0;
        actor->mode++;
    } else {
        Hit_sphere_add(&actor->x, (u16)actor->sprite_size, 0, 0xA000, actor->id,
                      (s32 *) (&actor->hit_word), actor->attack | 0x08000000, 0, 0x80);
        actor->hit_word = 0;
        hit = Obj_map_hit_check(actor);
        if (hit != 0) {
            actor->mode++;
        }
        if (!(actor->options & 4)) {
            Map_break_hit(hit, 0x28);
        }
    }
}

u8 *Effect_alloc(void);
void Shot_free(void *work);
void Shot01_blast_set(u8 *work, u8 *spawned);
void Shot01_puff_set(u8 *work, u8 *spawned);

/* Leaves an effect where the shot ends, a blast if byte 0xF has 0x1 and else a puff, and frees the shot. */
void Shot01_free(SHOT01_WORK *work) {
    u8 *effect = Effect_alloc();

    if (effect != 0) {
        if (work->options & 1) {
            Shot01_blast_set(work, effect);
        } else {
            Shot01_puff_set(work, effect);
        }
    }
    work->flags = 0;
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
    u8      step;                  /* 0x00A */
    u8      padB[0xE - 0xB];
    u8      xE;                  /* 0x00E placement number that sizes the path, in units of 8 */
    u8      padF[0x14 - 0xF];
    PosXYZ  pos;                 /* 0x014 */
    s32     posFxX;              /* 0x01C 16.16 fixed-point position */
    s32     posFxY;              /* 0x020 */
    s32     posFxZ;              /* 0x024 */
    u8      pad28[0x46 - 0x28];
    s16     speed_y;                 /* 0x046 */
    s16     speed_z;                 /* 0x048 */
    u8      pad4A[0x56 - 0x4A];
    s16     angle;               /* 0x056 */
    u8      pad58[0x64 - 0x58];
    s16     targetAngle;         /* 0x064 */
    u8      pad66[0xA7 - 0x66];
    s8      xA7;                 /* 0x0A7 signed state flag */
    u8      padA8[0x328 - 0xA8];
    s16     x328;                /* 0x328 stepped/clamped angle output */
    u8      pad32A[0x350 - 0x32A];
    s16     turn_rate;                /* 0x350 timer of NPC_WORK; the circuit turns by it */
    s16     homeAngle;           /* 0x352 */
    PosXYZ  homePos;             /* 0x354 */
    s16     back;                /* 0x35C on the way back */
    s16     left;                /* 0x35E frames of the line left */
    s16     side_left;                /* 0x360 */
    s16     reversed;                /* 0x362 */
    s16     turn_target;                /* 0x364 */
    s16     length;                /* 0x366 frames of one side after a turn */
} WORK;
typedef struct EFFECT_REQ {
    u8      flags;                  /* 0x000 effect kind */
    u8      pad1;
    u8      kind;                  /* 0x002 sub-kind / flags */
    u8      variant;                  /* 0x003 parameter */
    u8      pad4[0x1C - 0x4];
    s16     x;                 /* 0x01C X */
    s16     y;                 /* 0x01E Y (-1 = use default) */
    s16     z;                 /* 0x020 Z */
    u8      pad22[0x38 - 0x22];
    PosXYZ  pos;                 /* 0x038 */
} EFFECT_REQ;
/* Fills an allocated effect as a blast (kind 0x80, variant 0x42) at the shot. */
void Shot01_blast_set(u8 * arg0_, u8 * arg1_) {
    WORK * shot = (WORK *)arg0_;
    EFFECT_REQ * effect = (EFFECT_REQ *)arg1_;
    effect->flags = 7;
    effect->kind = 0x80;
    effect->variant = 0x42;
    effect->pos = shot->pos;
}

/* Fills an allocated effect as a puff (kind 0x83) at height -1 under the shot. */
void Shot01_puff_set(u8 * arg0_, u8 * arg1_) {
    WORK * shot = (WORK *)arg0_;
    EFFECT_REQ * effect = (EFFECT_REQ *)arg1_;
    effect->flags = 3;
    effect->kind = 0x83;
    effect->variant = 0;
    /* Field order (x1C then x1E) is load-bearing even though the target STORES
     * x1E first -- the scheduler does that swap; source order decides which
     * register the lhu gets. See LESSONS. */
    effect->x = shot->pos.x;
    effect->y = -1;
    effect->z = shot->pos.z;
}

/* Entry: runs the mode routine. */
void Shot02_main(SHOT_WORK *obj) {
    Shot02_mode_tbl[obj->mode](obj);
}

#include "stage_pos_110298.h"

/* Mode 0 of shot kind 0x02, a homing shot that first charges where its holder keeps it: sets
   the sprite, clears the frame clock, counts 24 sparks still to gather and plays sound 0xF0. */
void Shot02_init(SHOT02_WORK *shot) {
    shot->mode = 1;
    shot->sparks_left = 0x18;
    shot->sprite_u = 0x60;
    shot->sprite_v = 0x20;
    shot->sprite_size = 8;
    shot->flags |= 2;
    shot->sprite_texture = 0x3D48002E;
    shot->sprite_color = 0x2E40E040;
    shot->act = 0;
    shot->step = 0;
    shot->charged = 0;
    shot->xE = 0;
    shot->xF = 0;
    shot->frame_count = 0;
    shot->sprite_x = shot->x = ((u16 *)&shot->x_fixed)[1];
    shot->sprite_y = shot->y = ((u16 *)&shot->y_fixed)[1];
    shot->sprite_z = shot->z = ((u16 *)&shot->z_fixed)[1];
    *(Long110298 *)&shot->prev_x_fixed = *(Long110298 *)&shot->x_fixed;
    *(Pos110298 *)&shot->prev_x = *(Pos110298 *)&shot->x;
    shot->hit_word = 0;
    Sound_call2(0xF0, &shot->x);
}

ActorVector Shot02_player_dir_get(SHOT_WORK *actor);
void Shot02_charge_draw(SHOT02_WORK *actor);

/* Mode 1: the charge. Draws the gathering sparks until all 24 are in (byte 0xB is 0), then marks
   itself charged (byte 0xC = 1), aims at the player and goes on to the flight. */
void Shot02_charge(SHOT02_WORK *shot) {
    shot->frame_count += 1;
    shot->sprite_x = (u16)shot->x;
    shot->sprite_y = (u16)shot->y;
    shot->sprite_z = (u16)shot->z;
    if (shot->sparks_left == 0) {
        shot->charged = 1;
        shot->mode++;
        *(ActorVector *)&shot->aim_direction[0] = Shot02_player_dir_get(shot);
        Sound_call2(0xF1, &shot->x);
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

void Shot02_burst_draw(SHOT02_WORK *actor);

/* Mode 3: the burst. The sprite colour fades for four frames and the shot stops being drawn;
   the sparks fly out and the shot is freed when the last of the 24 has ended. */
void Shot02_burst(SHOT02_WORK *shot) {
    u8 red;
    u8 green;
    u8 blue;

    if ((u32)shot->frame_count < 4) {
        red = 0x40 - (u32)shot->frame_count * 0x10;
        green = 0xE0 - (u32)shot->frame_count * 0x38;
        blue = red;
        shot->sprite_color = 0x2E000000 | (blue << 16) | (green << 8) | red;
    } else {
        shot->sprite_color = 0x2E000000;
        shot->flags &= ~2;
    }
    (shot->frame_count)++;
    if (shot->sparks_left == 0) {
        Shot_free(shot);
    } else {
        Shot02_burst_draw(shot);
    }
}

extern s32 Player_pos;
extern s16 Player_pos_y;
extern s16 Player_pos_z;

/* Returns the unit vector from the shot to the player's position. */
ActorVector Shot02_player_dir_get(SHOT_WORK *shot) {
    ActorVector dir;
    s32 delta[4];

    delta[0] = *(s16 *)&Player_pos - shot->x;
    delta[1] = Player_pos_y - shot->y;
    delta[2] = Player_pos_z - shot->z;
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
void Shot02_charge_draw(SHOT02_WORK *shot) {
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
        frame = shot->frame_count;
        if (Shot02_spark_tbl[i].start < frame && frame < Shot02_spark_tbl[i].start + 0x10) {
            sprite = Sprite_queue_alloc();
            frame = shot->frame_count - Shot02_spark_tbl[i].start;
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
            pos.x = shot->x + ((rsin(angle) * radius) >> 12);
            pos.z = shot->z + ((rcos(angle) * radius) >> 12);
            pos.y = shot->y + rise;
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
            shot->sparks_left--;
            shot->sprite_size += 8;
        }
    }
}

/* Draws the 24 sparks of the burst. Until its start frame a spark moves out from the shot; for
   16 frames after that it moves at half the pace and fades, then byte 0xB counts it off. */
void Shot02_burst_draw(SHOT02_WORK *shot) {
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
        if ((u32)shot->frame_count < Shot02_spark_tbl[i].start + 0x10) {
            sprite = Sprite_queue_alloc();
            if ((u32)shot->frame_count < Shot02_spark_tbl[i].start) {
                red = 0x60;
                green = 0xE0;
                blue = 0x60;
                angle = Shot02_spark_tbl[i].angle;
                rise = (Shot02_spark_tbl[i].height / 16) * (u32)shot->frame_count;
                radius = (Shot02_spark_tbl[i].radius / 16) * (u32)shot->frame_count;
            } else {
                elapsed = (u32)shot->frame_count - Shot02_spark_tbl[i].start;
                red = 0x60 - elapsed * 6;
                green = 0xE0 - elapsed * 14;
                blue = red;
                angle = Shot02_spark_tbl[i].angle;
                rise = Shot02_spark_tbl[i].start * (Shot02_spark_tbl[i].height / 16);
                radius = Shot02_spark_tbl[i].start * (Shot02_spark_tbl[i].radius / 16);
                rise += elapsed * (Shot02_spark_tbl[i].height / 32);
                radius += elapsed * (Shot02_spark_tbl[i].radius / 32);
            }
            pos.x = shot->x + ((rsin(angle) * radius) >> 12);
            pos.z = shot->z + ((rcos(angle) * radius) >> 12);
            pos.y = shot->y + rise;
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
        if ((u32)shot->frame_count == Shot02_spark_tbl[i].start + 0x10) {
            shot->sparks_left--;
        }
    }
}

extern s32 (*Shot07_mode_tbl[])();

/* Shot kind 0x07: runs the routine for the shot's mode, with its work area at 0xD0. */
void Shot07_main(SHOT07_WORK *actor) {
    Shot07_mode_tbl[actor->mode](actor, &actor->done_flags);
}

RODATA_WORDS(Big_actor12_r2_points_scale, "0x00001000, 0x00001000, 0x00001000, 0x00000000");
RODATA_WORDS(Big_actor12_r3_start_places, "0xDCD8C950, 0x00000FA0, 0xE0C00000, 0x00000000, 0xE0C0F060, 0x00000000");
/* Mode 0: sets up a small flying sprite by variant. Variants 0 and 1 fly along x with a point to reach;
   variant 2 bursts out by its number (byte 0xC). Sets the attack it carries (bytes 0xF and 0xD) and goes to
   mode 1. */
void Shot07_init(u8 *actor, u8 *work) {
    typedef struct { s16 x, y, z, w; } Pos_80111AB8;
    typedef struct { s32 x, y, z, w; } Fixed_80111AB8;
    extern u8 Shot07_v0_uv_tbl;
    extern u8 Shot07_v0_v_tbl;
    extern u8 Shot07_v2_uv_tbl;
    extern u8 Shot07_v2_v_tbl;
    s16 roll;
    s16 reach;

    actor[0] |= 2;
    *(Pos_80111AB8 *)&((SHOT07_WORK *)actor)->prev_x = *(Pos_80111AB8 *)&((SHOT07_WORK *)actor)->x;
    *(Fixed_80111AB8 *)&((SHOT07_WORK *)actor)->prev_x_fixed = *(Fixed_80111AB8 *)&((SHOT07_WORK *)actor)->x_fixed;
    ((SHOT07_FROM_D0 *)work)->done_flags = 0;
    ((SHOT07_FROM_D0 *)work)->anim_frame = 0;
    ((SHOT07_FROM_D0 *)work)->step_timer = 0;
    ((SHOT07_FROM_D0 *)work)->unk_D6 = 0;
    roll = rand();
    switch (actor[3]) {
    case 0:
    case 1:
        if (((SHOT07_WORK *)actor)->shot_no == 0) {
            reach = (roll & 0xF) + 0x1900;
            ((SHOT07_FROM_D0 *)work)->end_x = ((SHOT07_WORK *)actor)->x - reach;
            ((SHOT07_WORK *)actor)->speed_x = -0x50 - ((roll >> 2) & 3);
        } else {
            reach = (roll & 0xF) + 0x1900;
            ((SHOT07_FROM_D0 *)work)->end_x = ((SHOT07_WORK *)actor)->x + reach;
            ((SHOT07_WORK *)actor)->speed_x = ((roll >> 2) & 3) + 0x50;
        }
        *(u16 *)&((SHOT07_WORK *)actor)->speed_y = 0;
        *(u16 *)&((SHOT07_WORK *)actor)->speed_z = 0;
        *(u32 *)&((SHOT07_WORK *)actor)->sprite_texture = 0x3D08000E;
        *(u32 *)&((SHOT07_WORK *)actor)->sprite_color = 0x2C808080;
        actor[0x96] = Shot07_v0_uv_tbl;
        actor[0x97] = Shot07_v0_v_tbl;
        break;
    case 2:
        switch (((SHOT07_WORK *)actor)->shot_no) {
        case 0:
        case 7:
            ((SHOT07_WORK *)actor)->accel_x = -0x20 - (roll & 0xF);
            break;
        case 1:
        case 6:
            ((SHOT07_WORK *)actor)->accel_x = -0x10 - (roll & 7);
            break;
        case 2:
        case 5:
            ((SHOT07_WORK *)actor)->accel_x = (roll & 7) + 0x10;
            break;
        case 3:
        case 4:
            ((SHOT07_WORK *)actor)->accel_x = (roll & 0xF) + 0x20;
            break;
        }
        if (!(actor[0xC] & 1)) {
            ((SHOT07_WORK *)actor)->accel_y = -0x20 - ((roll >> 3) & 0xF);
            ((SHOT07_WORK *)actor)->accel_z = -0x10;
        } else {
            ((SHOT07_WORK *)actor)->accel_y = ((roll >> 3) & 0xF) + 0x20;
            ((SHOT07_WORK *)actor)->accel_z = -0x10;
        }
        ((SHOT07_FROM_D0 *)work)->slow_homing = (roll >> 6) & 0xF;
        *(u32 *)&((SHOT07_WORK *)actor)->sprite_texture = 0x3C48000E;
        *(u32 *)&((SHOT07_WORK *)actor)->sprite_color = 0x2C808080;
        actor[0x96] = Shot07_v2_uv_tbl;
        actor[0x97] = Shot07_v2_v_tbl;
        break;
    }
    ((SHOT07_FROM_D0 *)work)->attack_value = (s8)actor[0xF] + ((SHOT07_WORK *)actor)->attack_bonus * 2;
    ((SHOT07_WORK *)actor)->sprite_size = 0x40;
    ((SHOT07_WORK *)actor)->hit_word_fourth = 0;
    ((SHOT07_WORK *)actor)->hit_word_third = 0;
    ((SHOT07_WORK *)actor)->hit_word_second = 0;
    ((SHOT07_WORK *)actor)->hit_word = 0;
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
    ((SHOT07_WORK *)actor)->sprite_x = ((SHOT07_WORK *)actor)->x;
    ((SHOT07_WORK *)actor)->sprite_y = ((SHOT07_WORK *)actor)->y;
    ((SHOT07_WORK *)actor)->sprite_z = ((SHOT07_WORK *)actor)->z;
}

extern void (*Shot07_variant_tbl[])(UpdateActor *, void *);

/* Mode 1: keeps the last position, draws a new random number, runs the variant's motion, then the hit test.
   Goes to mode 2 when bit 0 of the work's first byte is set. */
void Shot07_play(UpdateActor *actor, SHOT_WORK *work) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    *(s16 *)&work->kind = rand();
    Shot07_variant_tbl[((u8 *)actor)[3]](actor, work);
    actor->fixed.x = actor->pos.x << 16;
    actor->fixed.y = actor->pos.y << 16;
    actor->fixed.z = actor->pos.z << 16;
    ((SHOT07_WORK *)actor)->sprite_x = actor->pos.x;
    ((SHOT07_WORK *)actor)->sprite_y = actor->pos.y;
    ((SHOT07_WORK *)actor)->sprite_z = actor->pos.z;
    Shot07_hit_add(actor, work);
    if (work->flags & 1) {
        work->flags &= 0xFE;
        actor->routine = 2;
        actor->step = 0;
    }
}

/* Mode 2: leaves a blast (effect 0x80, variant 0x41) where the shot is, then frees the shot. */
void Shot07_burst(SHOT07_WORK *actor) {
    EFFECT80_WORK *part;

    switch (actor->act) {
    case 0:
        part = Effect_alloc();
        if (part != NULL) {
            part->flags = 5;
            part->kind = 0x80;
            part->variant = 0x41;
            *(ActorVector *)&part->pos_x = *(ActorVector *)&actor->x;
            part->blast_row = 0;
        }
        actor->act++;
        break;
    case 1:
        Shot_free(actor);
        break;
    }
}

#include "stage_pair_80111f2c.h"
/* Variant 0: flies straight at its speed and cycles through six pictures, two frames each. */
void Shot07_v0_fly(SHOT_WORK *actor, u8 *state) {
    extern Pair_80111F2C Shot07_v0_uv_tbl[];

    u8 n;

    actor->x += (u16)actor->speed_x;
    actor->y += (u16)actor->speed_y;
    actor->z += (u16)actor->speed_z;
    n = (state[1] >> 1) % 6;
    actor->sprite_u = Shot07_v0_uv_tbl[n].first;
    actor->sprite_v = Shot07_v0_uv_tbl[n].second;
    state[1]++;
}

/* Variant 1: flies sideways until its x passes a random point, then for 16 frames slows its x speed and gains
   speed downward. Cycles through six pictures. */
void Shot07_v1_veer(SHOT07_WORK *arg0, void *arg1) {
    typedef struct { u8 r, g; } Pair_80111FCC;
    typedef struct { u8 pad0, frame; u8 pad2[2]; s16 count, pad6, limit; } Work_80111FCC;
    extern Pair_80111FCC Shot07_v0_uv_tbl[];
    SHOT07_WORK *actor = arg0;
    Work_80111FCC *work = arg1;
    u8 state = actor->act;
    u8 i;

    switch (state) {
    case 0:
        work->limit = (rand() & 7) * 0x84 + 0x3A0;
        if (actor->shot_no == 1) {
            work->limit = -work->limit;
        }
        actor->act++;
        break;
    case 1:
        if (actor->shot_no == 0) {
            if (actor->x < work->limit) {
                actor->act = state + 1;
            }
        } else {
            if (actor->x > work->limit) {
                actor->act = state + 1;
            }
        }
        break;
    case 2:
        if (work->count < 0x10) {
            if (actor->shot_no == 0) {
                actor->speed_x += 1;
            } else {
                actor->speed_x -= 1;
            }
            actor->speed_y += 1;
            work->count++;
        } else {
            actor->act = state + 1;
        }
        break;
    }
    actor->x += (u16)actor->speed_x;
    actor->y += (u16)actor->speed_y;
    actor->z += (u16)actor->speed_z;
    i = (work->frame >> 1) % 6;
    actor->sprite_u = Shot07_v0_uv_tbl[i].r;
    actor->sprite_v = Shot07_v0_uv_tbl[i].g;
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
    extern u8 Shot07_v2_uv_tbl[], Shot07_v2_v_tbl[];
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
        actor->v = Shot07_v2_v_tbl[0];
    } else {
        s32 picture = work->frame & 0x1E;

        actor->u = Shot07_v2_uv_tbl[picture];
        actor->v = Shot07_v2_v_tbl[picture];
        work->frame++;
    }
#undef ABS_801121CC
#undef actor
#undef work
}

/* Ends the shot when its hit words show a hit, when variants 0 and 1 pass their end x, or when it meets the
   map. Unless the hit words show a hit, it adds a hit sphere with the shot's attack. */
void Shot07_hit_add(SHOT07_WORK *actor, SHOT_WORK *work) {
    s32 size;
    s32 kind;

    if (actor->hit_word & 0xA000000) {
        work->flags |= 1;
    } else {
        size = ((s8)actor->xE != 0) << 7;
        kind = actor->variant;
        if (kind >= 0) {
        if (kind < 2) {
            if ((actor->shot_no == 0 && actor->x < *(s16 *)&work->step) ||
                (actor->shot_no == 1 && actor->x > *(s16 *)&work->step)) {
                work->flags |= 1;
            }
        }
        }
        Hit_sphere_add(&actor->x, 0x40, 0, 0x8000, actor->id, (s32 *)(&actor->hit_word),
                      *(s16 *)&work->xC | 0x4000000, 0, size);
    }
    actor->hit_word = 0;
    if (Obj_map_hit_check(actor)) {
        work->flags |= 1;
    }
}

void Obj_mover_add(void *);
extern s32 (*Shot2E_mode_tbl[])();

/* Entry of shot kind 0x2E, the stage's copy of the weapon 2 shot: runs the mode, then queues the test
 * against solid objects. */
void Shot2E_main(SHOT_WORK *shot) {
    Shot2E_mode_tbl[shot->mode]();
    Obj_mover_add(shot);
}

extern s32 Player_work;
s32 Shot2E_hit_add(void *arg);
void Shot2E_effect_spawn(void *arg, s32 variant);
void ApplyMatrix(void *, void *, void *);
void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, s32 *);
void Obj_model_set(s32, s32);
extern s8 Player_weapon2_repeat_level, Player_weapon2_special_level;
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
    u8 enable;
    u8 pad7;
    u8 routine;
    u8 pad9[2];
    u8 range_timer;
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
    u8 *body_box;
    s16 solid_hit;
    u8 pad7E[0x8C - 0x7E];
    u8 matrix[0x20];
    s16 drawX, drawY, drawZ;
    u8 padB2[2];
    u32 color;
    u8 padB8[0xC4 - 0xB8];
    s32 hit_word, hit_state;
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
    shot->hit_word = 0;
    shot->hit_state = 0;
    shot->body_box = Shot2E_body_box;
    shot->enable |= 0x20;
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
        switch (Player_weapon2_special_level) {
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
    if (!(shot->opts & 0x40) && Player_weapon2_repeat_level >= 3) {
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
    shot->solid_hit = 0;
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
    shot->range_timer = Weapon_range_get(&Player_work, 2);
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
void Shot2E_play(SHOT2E_WORK *shot) {
    u8 life;

    if (Shot_hit_check(shot, 0) || shot->solid_hit != 0) {
        if (shot->variant & 0x40) {
            Shot_free((void *)shot);
        } else {
            Pl_shot_free((void *)shot);
        }
        Shot2E_effect_spawn(shot, 1);
        return;
    }
    *(ActorFixed *)&shot->prev_x_fixed = *(ActorFixed *)&shot->x_fixed;
    *(ActorVector *)&shot->prev_x = *(ActorVector *)&shot->x;
    life = shot->range_timer;
    shot->range_timer = life + 0xFF;
    if (life != 0) {
        shot->x_fixed += shot->speed_x << 8;
        shot->y_fixed += shot->speed_y << 8;
        shot->z_fixed += shot->speed_z << 8;
        shot->draw_x = shot->x = ((u16 *)&shot->x_fixed)[1];
        shot->draw_y = shot->y = ((u16 *)&shot->y_fixed)[1];
        shot->draw_z = shot->z = ((u16 *)&shot->z_fixed)[1];
    } else {
        if (shot->variant & 0x40) {
            Shot_free((void *)shot);
        } else {
            Pl_shot_free((void *)shot);
        }
        return;
    }
    Shot2E_hit_add(shot);
}

extern s32 Player_work;
extern s8 Player_weapon_left_no;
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
    if (Player_weapon_left_no == 0) {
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
void Effect14_main(EFFECT_WORK *obj) {
    Effect14_variant_tbl[obj->variant](obj);
}

/* Variant 0, the muzzle flash: a sprite that steps through six pictures, drifts, grows and darkens,
   freed after twelve frames. */
void Effect14_flash_run(EFFECT_WORK *actor) {
    extern u8 Effect14_flash_uv_tbl[][2];

    if (actor->mode == 0) {
        actor->sprite_texture = 0x3D48000E;
        actor->sprite_color = 0x2E808080;
        actor->flags |= 2;
        actor->sprite_u = Effect14_flash_uv_tbl[0][0];
        actor->sprite_v = Effect14_flash_uv_tbl[0][1];
        actor->sprite_size = 0x60;
        actor->xC = 0;
        actor->xD = 0;
        actor->mode++;
    }
    if ((s8)actor->xC < 0xC) {
        actor->xD = (s8)((s8)actor->xC >> 1) % 6;
        actor->sprite_u = Effect14_flash_uv_tbl[(s8)actor->xD][0];
        actor->sprite_v = Effect14_flash_uv_tbl[(s8)actor->xD][1];
        *(u16 *)&actor->y = (u16)((u16)actor->y - 6) - (rand() & 7);
        *(u16 *)&actor->z = (u16)((u16)actor->z + 0xC) + (rand() & 7);
        actor->xC++;
        actor->sprite_size += 2;
        actor->sprite_color += 0xFFF7F7F8;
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
void Effect14_blast_neg_x_run(EFFECT14_WORK *work) {
    s8 phase;
    EFFECT80_WORK *blast;
    s16 *pos;
    s16 r;
    s16 dx, dy, dz;

    phase = (s8)((u8 *)work)[0xE] % 5;
    if (phase == 0) {
        blast = Effect_alloc();
        if (blast != NULL) {
            blast->flags = 5;
            blast->kind = 0x80;
            blast->variant = 0x41;
            blast->blast_row = 2;
            pos = (s16 *)(&blast->pos_x);
            *(Vec_8011338C *)&blast->pos_x = *(Vec_8011338C *)work->followed_point;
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
    work->xE++;
    if ((s8)((u8 *)work)[0xE] == 0x29) {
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
void Effect14_blast_neg_z_run(EFFECT14_WORK *actor) {
    EFFECT80_WORK *blast;
    s16 r;
    s16 dx, dy;
    s32 offset;

    if ((s8)((u8 *)actor)[0xE] % 5 == 0) {
        blast = Effect_alloc();
        if (blast != NULL) {
            blast->flags = 5;
            blast->kind = 0x80;
            blast->variant = 0x41;
            blast->blast_row = 2;
            *(ActorVector *)&blast->pos_x = *(ActorVector *)actor->followed_point;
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
            blast->pos_x += dx;
            blast->pos_y += dy;
            blast->pos_z += ((r >> 8) & 0xFF) - 0x280;
        }
    }
    if ((s8)++actor->xE == 0x33) {
        Effect_free(actor);
    }
}

/* Runs the routine for the variant byte. */
void Effect1A_main(EFFECT_WORK *obj) {
    Effect1A_variant_tbl[obj->variant](obj);
}

/* Entry: runs the mode routine. */
void Effect1A_v0_run(EFFECT1A_WORK *obj) {
    Effect1A_v0_mode_tbl[obj->mode](obj);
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
extern Offset_80113894 Effect1A_v0_offset_tbl[];
Owner_80113894 *Obj_work_get(s32);

/* Mode 0 of effect 0x1A variant 0: not yet drawn; takes its place on part 1, 2 or 3 of its owner.
 * The word at 0x28 (0xAA, 0xB4 or 0xBE by part) is also the number of frames mode 1 then waits. */
void Effect1A_v0_init(Glow_80113894 *glow) {
    extern Texture_80113894 Effect1A_v0_uv_tbl[];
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
    glow->u = Effect1A_v0_uv_tbl[glow->frame].u;
    glow->v = Effect1A_v0_uv_tbl[glow->frame].v;
    glow->size = 0x30;
    owner = Obj_work_get(glow->owner);
    matrix = owner->matrix[glow->part];
    offset.x = Effect1A_v0_offset_tbl[glow->part - 1].x;
    offset.y = 0;
    offset.z = Effect1A_v0_offset_tbl[glow->part - 1].z;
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
void Effect1A_v0_wait(EFFECT1A_WORK *effect) {
    s32 timer;

    timer = effect->countdown - 1;
    effect->countdown = timer;
    if (timer == 0) {
        effect->mode = 2;
        effect->countdown = 4;
    }
}

/* Mode 2 of variant 0: flashes the screen, weaker each of 4 frames, then shows the effect in mode 3. */
void Effect1A_v0_flash(EFFECT1A_WORK *effect) {
    void Effect1A_flash_draw();

    Effect1A_flash_draw(*(u8 *)&effect->countdown);
    if (--effect->countdown == 0) {
        effect->mode = 3;
        effect->flags |= 2;
    }
}

/* Mode 3 of variant 0: every other frame takes the next picture of the sprite sheet (the colour becomes
 * 0x80 grey at picture 2). At picture 0xB it goes to mode 4. */
void Effect1A_v0_anim(EFFECT1A_WORK *arg0) {
    typedef struct { u8 u, v; } Uv_80113AF4;
    extern Uv_80113AF4 Effect1A_v0_uv_tbl[];
    EFFECT1A_WORK *effect = arg0;

    if (--effect->timer == 0) {
        effect->timer = 2;
        effect->xF++;
        effect->tex_u = Effect1A_v0_uv_tbl[(s8)effect->xF].u;
        effect->tex_v = Effect1A_v0_uv_tbl[(s8)effect->xF].v;
        if ((s8)effect->xF == 2) {
            effect->sprite_color = 0x2E808080;
        }
        effect->sprite_word = 0x3D480009;
    }
    ++effect->size;
    if ((s8)effect->xF == 0xB) {
        effect->mode = 4;
    }
}

/* Mode 4 of variant 0: frees the effect when the count in byte 0xE runs out. */
void Effect1A_v0_free(EFFECT1A_WORK *effect) {
    u8 timer;

    timer = (u8)effect->timer - 1;
    effect->timer = timer;
    if ((timer << 0x18) == 0) {
        Effect_free(effect);
    }
}

/* Entry: runs the mode routine. */
void Effect1A_v1_run(EFFECT1A_WORK *obj) {
    Effect1A_v1_mode_tbl[obj->mode](obj);
}

/* Mode 0 of effect 0x1A variant 1: the number it was spawned with (byte 0xD) moves to byte 0xB, and byte
 * 0xD becomes a wait of 6 frames a number plus 8. */
void Effect1A_v1_init(EFFECT1A_WORK *effect) {
    s32 number;
    s32 word;

    number = 0x2EC0C0C0;
    effect->sprite_color = number;
    number = effect->xD;
    word = 0x3D08002E;
    effect->sprite_word = word;
    word = (s8)effect->xD;
    effect->mode = 1;
    effect->timer = 0x10;
    effect->tex_u = 0xE0;
    effect->act = 0;
    effect->step = 0;
    effect->xF = 0;
    effect->tex_v = 0x60;
    effect->spawn_no = number;
    effect->xD = word * 6 + 8;
}

/* Mode 1 of variant 1: when the wait is over, places itself at a random point around its owner (farther in
 * shot 7 of the scene) and picks the two angles of each of its 12 sprites. Every odd-numbered one plays
 * sound 0xA4 or 0xA5; an even one plays 0xA4 one time in 16. */
void Effect1A_v1_wait(EFFECT1A_WORK *effect) {
    typedef struct { u8 turn, length; } Streak_80113C84;
    Streak_80113C84 *ray = (Streak_80113C84 *)(&effect->countdown);
    s32 around;
    s32 elevation;
    s16 radius;
    s16 lift;
    OBJ_WORK *owner;
    u32 i;
    extern u8 Scene_shot;

    effect->xD--;
    if ((s8)effect->xD == 0) {
        effect->mode = 2;
        effect->flags |= 2;
        switch (Scene_shot) {
        case 5:
        default:
            around = ((rand() & 0xF) + 0x10) << 6;
            elevation = ((rand() & 7) + 0xD) << 7;
            lift = (rsin(elevation) * 75) >> 8;
            radius = (rcos(elevation) * 75) >> 8;
            effect->size = 0x32;
            break;
        case 7:
            around = (rand() & 0x1F) << 6;
            elevation = ((rand() & 7) + 0xC) << 7;
            lift = (rsin(elevation) * 25) >> 6;
            radius = (rcos(elevation) * 25) >> 6;
            effect->size = 0x64;
            break;
        }
        owner = (u8 *)((s32 (*)(s32))Obj_work_get)(effect->owner_id);
        effect->x = (u16)owner->x + ((rcos(around) * radius) >> 12);
        effect->z = (u16)owner->z + ((rsin(around) * radius) >> 12);
        effect->y = (u16)owner->y + lift;
        for (i = 0; i < 12; i++) {
            ray[i].turn = rand() & 0x1F;
            ray[i].length = (rand() & 7) + 0xC;
        }
        if (effect->spawn_no & 1) {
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
void Effect1A_v1_grow(EFFECT1A_WORK *effect) {
    s32 grey;

    effect->x += rcos(0) * 10 >> 12;
    effect->z += rsin(0) * 10 >> 12;
    (effect->timer)--;
    grey = effect->timer * 12;
    effect->sprite_color = 0x2E000000 + (grey << 16) + (grey << 8) + grey;
    effect->size += 8;
    effect->xD++;
    effect->xF++;
    Effect1A_v1_sphere_draw(effect);
    if (effect->timer == 0) {
        effect->mode = 3;
        effect->flags &= 0xFD;
    }
}

void Effect1A_v1_sphere_draw();

/* Mode 3 of variant 1: keeps drifting and growing the 12 sprites while they fade out, then frees itself. */
void Effect1A_v1_fade(EFFECT_WORK *effect) {
    effect->x += (rcos(0) * 10) >> 12;
    effect->z += (rsin(0) * 10) >> 12;
    effect->xD++;
    effect->xF--;
    Effect1A_v1_sphere_draw(effect);
    if ((s8)effect->xF == 0) {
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
void Eve_work04_main(EVE_OBJ_WORK *obj) {
    Eve_work04_mode_tbl[obj->mode](obj);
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
void Eve_work06_pieces_spawn(work)
    u8 *work;
{
    u8 *piece;
    s32 i;
    s32 first;

    first = (Game_stage_no != 2) ? 5 : 0;
    for (i = 0; i < 5; i++) {
        piece = Eve_work_alloc();
        if (piece != NULL) {
            ((EVE_WORK06_OBJ_WORK *)piece)->flags = 1;
            ((EVE_WORK06_OBJ_WORK *)piece)->kind = 6;
            ((EVE_WORK06_OBJ_WORK *)piece)->variant = i;
            ((EVE_WORK06_OBJ_WORK *)piece)->strip_step = 0;
            ((EVE_WORK06_OBJ_WORK *)piece)->frame_count = 0;
            ((EVE_WORK06_OBJ_WORK *)piece)->is_copy = 1;
            ((EVE_WORK06_OBJ_WORK *)piece)->model = Model_find(Eve_work06_model_id_tbl[i + first]);
            if (((EVE_WORK06_OBJ_WORK *)work)->enable & 0x20) {
                ((EVE_WORK06_OBJ_WORK *)piece)->enable |= 0x20;
            }
        }
    }
    Close_EVE_WORK(work);
}

void Model_quads_get(s32 *out, s32 id, s32 arg2, s32 count);
void Quad_uv_get(u8 *out, s32 table, s32 index);
void Quad_uv_set(s32 table, s32 index, s32 *src);

/* Variant 0: moves the texture u of quad list entry 4 through four 64-wide columns, 8 frames each. */
void Eve_work06_uv0_play(EVE_WORK06_OBJ_WORK *work) {
    u8 corner[8];
    s32 model[4];
    s32 offset;

    Model_quads_get(model, work->model, 0, 4);
    Quad_uv_get(corner, model[2], 0);
    offset = (++work->frame_count & 0x18) << 3;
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

extern StripStep Eve_work06_uv1_strip_tbl[];

void Model_quads_get(s32 *out, s32 id, s32 arg2, s32 count);
void Quad_uv_get(u8 *out, s32 table, s32 index);
void Quad_uv_set(s32 table, s32 index, s32 *src);

/* Variant 1: runs a 14-step strip of {cell, hold} and sets the left and right u of the first quad of list
   entry 4 to the 48-wide cell. */
void Eve_work06_uv1_play(EVE_WORK06_OBJ_WORK *work) {
    u8 uv[8];
    s32 info[4];
    s32 left;

    Model_quads_get(info, work->model, 0, 4);
    Quad_uv_get(uv, info[2], 0);
    work->frame_count++;
    if (work->frame_count == Eve_work06_uv1_strip_tbl[work->strip_step].hold) {
        work->strip_step++;
        work->frame_count = 0;
        if (work->strip_step == 0xE) {
            work->strip_step = 0;
        }
    }
    left = Eve_work06_uv1_strip_tbl[work->strip_step].frame * 0x30;
    uv[0] = left + 1;
    uv[2] = left + 0x2E;
    uv[4] = left + 1;
    uv[6] = left + 0x2E;
    Quad_uv_set(info[2], 0, (s32 *)uv);
}

/* Hold times of the 5-step strip: the second byte of each two-byte step,
 * stored straight after the 14 steps of the first strip. */
extern u8 Eve_work06_uv2_hold_tbl[];

/* Variant 2: a 5-step strip on list entry 5, drawn mirrored. It takes the hold from its own table but the
   cell from the 14-step table of variant 1, which looks like a slip in the original game. */
void Eve_work06_uv2_play(EVE_WORK06_OBJ_WORK *work) {
    u8 uv[8];
    s32 info[4];
    s32 left;

    Model_quads_get(info, work->model, 0, 5);
    Quad_uv_get(uv, info[2], 0);
    work->frame_count++;
    if (work->frame_count == Eve_work06_uv2_hold_tbl[work->strip_step * 2]) {
        work->strip_step++;
        work->frame_count = 0;
        if (work->strip_step == 5) {
            work->strip_step = 0;
        }
    }
    left = Eve_work06_uv1_strip_tbl[work->strip_step].frame * 0x30;
    uv[0] = left + 0x2E;
    uv[2] = left + 0x2E;
    uv[4] = left + 1;
    uv[6] = left + 1;
    Quad_uv_set(info[2], 0, (s32 *)uv);
}

/* Variant 3: a 9-step strip on list entry 6. Like variant 2 it takes the hold from its own table but the
   cell from the 14-step table of variant 1. */
void Eve_work06_uv3_play(EVE_WORK06_OBJ_WORK *work) {
    extern u8 Eve_work06_uv3_hold_tbl[];
    u8 uv[8];
    s32 info[4];
    s16 left;
    s16 right;

    Model_quads_get(info, work->model, 0, 6);
    Quad_uv_get(uv, info[2], 0);
    work->frame_count++;
    if (work->frame_count == Eve_work06_uv3_hold_tbl[work->strip_step * 2]) {
        work->strip_step++;
        work->frame_count = 0;
        if (work->strip_step == 9) {
            work->strip_step = 0;
        }
    }
    uv[0] = left = Eve_work06_uv1_strip_tbl[work->strip_step].frame * 0x30;
 uv[2] = right = left + 0x2F;
 uv[4] = left;
 uv[6] = right;
    Quad_uv_set(info[2], 0, (s32 *)uv);
}

extern u8 Eve_work06_uv4_cell_tbl[];
extern u8 Eve_work06_uv4_hold_tbl[];

/* Variant 4: a 12-step animation. The cell picks a 40x40 square in a sheet 6 wide; rewrites the texture
   corners of the first two quads of list entry 7. */
void Eve_work06_uv4_play(EVE_WORK06_OBJ_WORK *work) {
    s32 out[4];
    u8 uv[8];
    u8 cell;
    u8 col;
    u8 row;
    s32 x;
    s32 y;

    if ((s8)++work->frame_count == Eve_work06_uv4_hold_tbl[work->strip_step * 2]) {
        work->strip_step++;
        work->frame_count = 0;
        if (work->strip_step == 0xC) {
            work->strip_step = 0;
        }
    }
    cell = Eve_work06_uv4_cell_tbl[work->strip_step * 2];
    col = cell % 6;
    row = cell / 6;
    x = col * 40;
    y = row * 40;
    Model_quads_get(out, work->model, 0, 7);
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
void Eve_work06_empty(void) {
}

void Eve_work06_pieces_spawn();
extern s32 (*Eve_work06_variant_tbl[])();

/* Entry of event work kind 0x06: while byte 0xF is 0 it spawns five copies of itself and closes; a copy
   (0xF is 1) animates a texture by its variant (byte 3). */
void Eve_work06_main(EVE_WORK06_OBJ_WORK *work) {
    if (work->is_copy == 0) {
        Eve_work06_pieces_spawn();
        return;
    }
    Eve_work06_variant_tbl[work->variant]();
}

/* Entry: runs the mode routine. */
void Eve_work0A_main(EVE_OBJ_WORK *obj) {
    Eve_work0A_mode_tbl[obj->mode](obj);
}

extern u16 Game_stage_vars;
extern u8 Sce_area_step;
extern void (*Eve_work0A_init_variant_tbl[])();

/* Start of the event work that runs one of the three parts of a fight, picked by the area's step (1 to 3;
 * it closes otherwise). Waits for the scene to end, then runs that part's start-up each frame. */
void Eve_work0A_init(EVE_WORK0A_OBJ_WORK *work) {
    if (work->act == 0) {
        if (Scene_work[0] != 0) {
            return;
        }
        Game_stage_vars = 0;
        work->enable |= 0x20;
        switch (Sce_area_step) {
        case 1:
            work->variant = 0;
            break;
        case 2:
            work->variant = 1;
            break;
        case 3:
            work->variant = 2;
            break;
        default:
            work->mode = 3;
            return;
        }
        work->wait_timer = 0;
        work->step = 0;
        work->life_message_step = 0;
        work->act++;
    }
    Eve_work0A_init_variant_tbl[work->variant](work);
}

/* Runs the routine for the variant byte. */
void Eve_work0A_mode1(EVE_OBJ_WORK *obj) {
    Eve_work0A_mode1_variant_tbl[obj->variant](obj);
}

void MojiTaskExec2(s32, s32);
void Pl00_shot_enable_off(void *);
void Sound_call(s32, s32, s32);
void Sound_voice_off(s32);
void Cd_xa_control(s32, s32, s32);
void Sound_fade_request(s32);
void Moji_task_kill(s32);
extern s8 Player_fire_enable;
extern s8 Player_invincible;
extern s8 Game_routine_step;
extern s8 Game_work;
extern s32 Moji_flag;
extern s32 Player_work;

/* The fight is lost (the stage's life counter ran out): stops the player's fire and the sound, shows
 * message 0x10 and, when it is over, sets game routine 0xA (game over). */
void Eve_work0A_game_over(EVE_WORK0A_OBJ_WORK *work) {
    u8 step;

    step = work->act;
    switch (step) {                              /* irregular */
    case 0:
        Pl00_shot_enable_off(&Player_work);
        Player_invincible = 1;
        Player_fire_enable = 0;
        Sound_fade_request(0x10);
        if (Moji_flag & 0x08000000) {
            Moji_task_kill(0);
            Cd_xa_control(0, 1, 0);
        }
        MojiTaskExec2(0, 0x10);
        work->act++;
        return;
    case 1:
        if (!(Moji_flag & 0x08000000)) {
            Sound_call(0x182, 0, 0);
            Sound_voice_off(0x10);
            Game_work = 0xA;
            Game_routine_step = 0;
            work->mode = 3;
            work->act = 0U;
            work->step = 0;
            work->life_message_step = 0;
        }
        return;
    }
}

/* The work of an area routine, as the routines here see it. */
typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  step;     /* 0x04 */
} EVE_WORK;
/* Closes the event work. */
void Eve_work0A_mode3(EVE_WORK *work) {
    Close_EVE_WORK(work);
}

#include "stage_setup_80115034.h"
/* Start-up of variant 0: makes the fight's objects, puts the player on the first of them, waits until control
 * can be taken, then gives it back under a scripted pad and sets mode 1. */
void Eve_work0A_v0_init(EVE_WORK0A_OBJ_WORK *work) {
    extern s8 Player_mode, Player_action, Player_airborne, Player_on_carrier;
    extern u8 Player_status_flag;
    extern s32 Player_carrier;
    extern s32 Player_pos_fixed;
    extern s32 Player_pos_fixed_y;
    extern s32 Player_pos_fixed_z;
    extern Vec16_80115034 Player_prev_pos;
    extern Vec32_80115034 Player_prev_pos_fixed;
    extern s16 Player_pitch;
    extern s16 Player_heading;
    extern s16 Player_roll;
    extern Vec16_80115034 Player_prev_pitch;
    extern s16 Pad_script_held;
    extern s32 Eve_work0A_ship_actor;
    s32 Pl_control_take_try(void *);
    void Eve_work0A_setup();
    u8 *player = (u8 *)&Player_work;
    s32 ship;

    switch (work->step) {
    case 0:
        Eve_work0A_setup(work);
        Player_pos_y = -0x5C1;
        Player_pos_z = -0x100;
        Player_pos_fixed_y = 0xFA3F0000;
        Player_pos_fixed_z = 0xFF000000;
        ((Vec16_80115034 *)&Player_pos)->x = 0;
        Player_pos_fixed = 0;
        Player_roll = 0;
        Player_pitch = 0;
        Player_heading = 0x800;
        player[0] |= 3;
        Player_status_flag |= 0x40;
        do {
            Player_prev_pos = *(Vec16_80115034 *)(&Player_pos_y - 1);
            Player_prev_pos_fixed = *(Vec32_80115034 *)&Player_pos_fixed;
            Player_prev_pitch = *(Vec16_80115034 *)&Player_pitch;
        } while (0);
        ship = Eve_work0A_ship_actor;
        Player_on_carrier = 1;
        Player_airborne = 0;
        Player_carrier = ship;
        work->step++;
        break;
    case 1:
        if (Pl_control_take_try(player) != 0) {
            Player_mode = 3;
            Player_action = 0;
            work->step++;
        }
        break;
    case 2:
        Player_action++;
        work->step++;
        break;
    case 3:
        Pad_script_held = 0;
        Player_status_flag = (Player_status_flag & 0xBF) | 0x20;
        work->mode = 1;
        work->act = 0;
        work->step = 0;
        work->life_message_step = 0;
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
    extern s32 Eve_work0A_ship_actor;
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
    pl->carrier = Eve_work0A_ship_actor;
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
    extern s32 Eve_work0A_ship_actor;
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
    camera->source = Eve_work0A_ship_actor;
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
    void Screen_fade_start(s32);
    s32 Pl_control_take_try(void *);
    void Eve_work0A_squad_spawn(void *);
    void Eve_work0A_life_watch(EVE_WORK0A_OBJ_WORK *);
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
void Eve_work0A_v1_play(EVE_WORK0A_OBJ_WORK *work) {
    extern s16 Screen_fade_state;
    extern u8 *Eve_work0A_big_actor_ptr;
    void Sce_flag_on();
    void Eve_work0A_life_watch();
    s32 Stage_damage_stop_try();
    s32 Pl_control_take_try();
    void Screen_fade_start();
    void Game_logo_kill();
    void Hud_bar_free();
    void Hud_stage_gauge_off();
    PLAYER_WORK *player = (u8 *)&Player_work;

    switch (work->act) {
    case 0:
        Sound_call(0x13, 0, 0);
        Sound_call(0x181, 0, 0);
        Sound_call(0x183, 0, 0);
        ((void (*)())Screen_fade_start)(1);
        work->wait_timer = 0;
        work->act++;
        break;
    case 1:
        if (Screen_fade_state == 0) {
            player->control &= 0xBF;
            MojiTaskExec2(4, 5);
            work->life_message_step = 0;
            work->act++;
        }
        break;
    case 2:
        Eve_work0A_life_watch(work);
        if (*(s8 *)&((OBJ_WORK *)Eve_work0A_big_actor_ptr)->xC == 1) {
            if (Stage_damage_stop_try() == 0) {
                work->mode = 2;
                work->act = 0;
                work->step = 0;
            } else {
                work->act++;
            }
        }
        break;
    case 3:
        if (work->wait_timer == 0) {
            MojiTaskExec2(0, 3);
            Sound_fade_request(0x10);
        } else if (work->wait_timer == 0x78) {
            player->control |= 0x40;
            work->act++;
        }
        (work->wait_timer)++;
        break;
    case 4:
        ((void (*)())Screen_fade_start)(9);
        Sound_call(0x182, 0, 0);
        Sound_call(0x184, 0, 0);
        work->act++;
        break;
    case 5:
        if (Screen_fade_state == 0 && Sound_fade_bits == 0 && Pl_control_take_try(player)) {
            if (Moji_flag & 0x8000000) {
                Moji_task_kill(0);
                Game_logo_kill(-1);
            }
            player->mode = 3;
            player->act = 0;
            work->act++;
        }
        break;
    case 6:
        if (Moji_flag & 0x800000) {
            Moji_task_kill(4);
            Cd_xa_control(0, 1, 0);
        }
        Hud_stage_gauge_off();
        Hud_bar_free(Eve_work0A_big_actor_ptr);
        player->flags &= 0xFE;
        player->ridden = 0;
        Sce_flag_on(0x606);
        work->mode = 3;
        work->act = 0;
        work->step = 0;
        work->life_message_step = 0;
        break;
    }
}

/* Mode 1 of variant 2, the last fight: as variant 1, with message 0xC at the start, no closing message and
 * story flag 0x607 at the end. */
void Eve_work0A_v2_play(EVE_WORK0A_OBJ_WORK *work) {
    PLAYER_WORK *player = (u8 *)&Player_work;
    extern u8 *Eve_work0A_big_actor_ptr;
    extern s16 Screen_fade_state;
    void Sce_flag_on();
    void Screen_fade_start();
    s32 Pl_control_take_try();
    void Eve_work0A_life_watch();
    s32 Stage_damage_stop_try();
    void Hud_stage_gauge_off();
    void Hud_bar_free();

    switch (work->act) {
    case 0:
        Sound_call(0x14, 0, 0);
        Sound_call(0x181, 0, 0);
        Screen_fade_start(1);
        work->act++;
        break;
    case 1:
        if (Screen_fade_state == 0) {
            player->control &= 0xBF;
            MojiTaskExec2(4, 0xC);
            work->life_message_step = 0;
            work->act++;
        }
        break;
    case 2:
        Eve_work0A_life_watch(work);
        if (*(s8 *)&((OBJ_WORK *)Eve_work0A_big_actor_ptr)->xC == 1) {
            if (Stage_damage_stop_try() != 0) {
                player->control |= 0x40;
                work->act++;
            } else {
                work->mode = 2;
                work->act = 0;
                work->step = 0;
            }
        }
        break;
    case 3:
        Screen_fade_start(9);
        Sound_call(0x182, 0, 0);
        work->act++;
        break;
    case 4:
        if (Screen_fade_state == 0 && Sound_fade_bits == 0 && Pl_control_take_try(player) != 0) {
            player->mode = 3;
            player->act = 0;
            work->act++;
        }
        break;
    case 5:
        if (Moji_flag & 0x800000) {
            Moji_task_kill(4);
            Cd_xa_control(0, 1, 0);
        }
        Hud_stage_gauge_off();
        Hud_bar_free(Eve_work0A_big_actor_ptr);
        player->flags &= 0xFE;
        player->ridden = 0;
        Sce_flag_on(0x607);
        work->mode = 3;
        work->act = 0;
        work->step = 0;
        work->life_message_step = 0;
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
void Eve_work0A_setup(EVE_OBJ_WORK *work) {
    extern Game_80115C24 *Actor_param_tbl;
    extern Actor_80115C24 *Eve_work0A_ship_actor;
    extern Actor_80115C24 *Eve_work0A_actor66_ptr;
    extern Actor_80115C24 *Eve_work0A_big_actor_ptr;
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
        actor->variant = work->variant;
        actor->pos.x = 0;
        if (work->variant == 0) {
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
        Eve_work0A_ship_actor = actor;
    }
    Hud_stage_gauge_on(0, 0, Actor_param_tbl->stage->music);
    if (work->variant == 0) {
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
            Eve_work0A_actor66_ptr = actor;
        }
    } else {
        foe = (Actor_80115C24 *)Big_actor_alloc();
        if (foe != NULL) {
            foe->active = 1;
            if (work->variant == 1) {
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
            Eve_work0A_big_actor_ptr = foe;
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

extern Actor_8011606C *Eve_work0A_squad_ptr_tbl[];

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
            Eve_work0A_squad_ptr_tbl[i] = actor;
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
void Eve_work0A_opening_run(EVE_WORK0A_OBJ_WORK *work) {
    extern u16 Pad_script_held;
    extern Actor_801161C8 *Eve_work0A_ship_actor;
    extern s16 Screen_fade_state;
    void Screen_fade_start(s32);
    s32 Sce_skip_check();
    void Pl_control_return(void *);
    EVE_WORK0A_OBJ_WORK *intro = work;
    PLAYER_WORK *player = (u8 *)&Player_work;

    if (intro->step < 3 && Sce_skip_check() != 0) {
        if (Moji_flag & 0x8000000) {
            Moji_task_kill(0);
            Cd_xa_control(0, 1, 0);
        }
        Sound_voice_off(0x11);
        Eve_work0A_ship_actor->anim = 1;
        Eve_work0A_ship_actor->prevAnim = 0xFF;
        Eve_work0A_ship_actor->delay = 0x2E;
        Screen_fade_start(9);
        intro->xE = 1;
        intro->step = 3;
    }
    switch (intro->step) {
    case 0:
        ((Pad_801161C8 *)&Pad_script_held)->held = 0;
        intro->wait_timer++;
        if (intro->wait_timer == 6) {
            MojiTaskExec2(0, 1);
        } else if (intro->wait_timer == 0xA) {
            Sound_call(0x19E, 0, 0);
        } else if (intro->wait_timer == 0x28) {
            intro->step++;
        }
        break;
    case 1:
        ((Pad_801161C8 *)&Pad_script_held)->held = player->key_back | player->key_manual_aim | player->key_aim;
        if (++intro->wait_timer == 0x6C) {
            intro->step++;
        }
        break;
    case 2:
        ((Pad_801161C8 *)&Pad_script_held)->held = 0;
        intro->wait_timer++;
        if (intro->wait_timer == 0xA0) {
            Sound_call(0x19F, 0, 0);
        } else if (intro->wait_timer == 0xB4) {
            Eve_work0A_ship_actor->anim = 1;
            Eve_work0A_ship_actor->prevAnim = 0xFF;
            Eve_work0A_ship_actor->delay = 0;
        } else if (intro->wait_timer == 0x140) {
            intro->step = 6;
        }
        break;
    case 3:
        if (Screen_fade_state == 0) {
            ((Pad_801161C8 *)&Pad_script_held)->held = 0;
            intro->wait_timer = 0;
            intro->xE = 2;
            intro->step++;
        }
        break;
    case 4:
        if (++intro->wait_timer == 0xF) {
            Screen_fade_start(1);
            intro->wait_timer = 0;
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
        intro->wait_timer = 0;
        intro->step = 0;
        intro->act++;
        break;
    }
}

/* Watches the stage's life counter: shows message 0xD, 0xE or 0xF when it falls to 3/4, 1/2 or 1/4 of full
 * (byte 0xB keeps which is next), and sets mode 2 (the fight is lost) at 0. */
void Eve_work0A_life_watch(EVE_WORK0A_OBJ_WORK *work) {
    u16 life = Game_stage_life;
    u16 full = Game_stage_life_max;

    switch (work->life_message_step) {
    case 0:
        if ((s16)life > (s16)full / 4 * 3) {
            work->life_message_step = 1;
        } else if ((s16)life > (s16)full / 2) {
            work->life_message_step = 2;
        } else if ((s16)life > (s16)full / 4) {
            work->life_message_step = 3;
        } else {
            work->life_message_step = 5;
        }
        break;
    case 1:
        if ((s16)life <= (s16)full / 4 * 3) {
            MojiTaskExec2(4, 0xD);
            work->life_message_step = 4;
        }
        break;
    case 2:
        if ((s16)life <= (s16)full / 2) {
            MojiTaskExec2(4, 0xE);
            work->life_message_step = 4;
        }
        break;
    case 3:
        if ((s16)life <= (s16)full / 4) {
            MojiTaskExec2(4, 0xF);
            work->life_message_step = 4;
        }
        break;
    case 4:
        if (!(Moji_flag & 0x800000)) {
            work->life_message_step = 0;
        }
        break;
    case 5:
        break;
    }
    if (life == 0) {
        work->mode = 2;
        work->act = 0;
        work->step = 0;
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
s32 Eve_work0A_squad_regroup(EVE_WORK0A_OBJ_WORK *work) {
    extern u8 *Eve_work0A_actor66_ptr;
    s8 i;
    s8 left;
    s8 order;

    for (i = 0, left = 0; i < 5; i++) {
        if (!(((s8)work->gone_mask >> i) & 1)) {
            left++;
        }
    }
    switch (left) {
    case 0:
        Sound_call(0x183, 0, 0);
        Eve_work0A_actor66_ptr[0xC] = 0;
        return 1;
    case 1:
        for (i = 0; i < 5; i++) {
            if (!(((s8)work->gone_mask >> i) & 1) && ((Part_801166C8 **)Eve_work0A_squad_ptr_tbl)[i]->locked == 0) {
                ((Part_801166C8 **)Eve_work0A_squad_ptr_tbl)[i]->order = 0;
                ((Part_801166C8 **)Eve_work0A_squad_ptr_tbl)[i]->formation = 1;
                ((Part_801166C8 **)Eve_work0A_squad_ptr_tbl)[i]->locked = 1;
            }
        }
        work->xF = 0;
        break;
    case 2:
        for (i = 0, order = 0; i < 5; i++) {
            if (!(((s8)work->gone_mask >> i) & 1) && ((Part_801166C8 **)Eve_work0A_squad_ptr_tbl)[i]->locked == 0) {
                ((Part_801166C8 **)Eve_work0A_squad_ptr_tbl)[i]->order = order;
                ((Part_801166C8 **)Eve_work0A_squad_ptr_tbl)[i]->formation = 2;
                ((Part_801166C8 **)Eve_work0A_squad_ptr_tbl)[i]->locked = 1;
                order++;
            }
        }
        work->xF = 2;
        break;
    default:
        for (i = 0, order = 0; i < 5; i++) {
            if (!(((s8)work->gone_mask >> i) & 1)) {
                ((Part_801166C8 **)Eve_work0A_squad_ptr_tbl)[i]->order = order;
                ((Part_801166C8 **)Eve_work0A_squad_ptr_tbl)[i]->formation = left;
                order++;
            }
        }
        break;
    }
    Eve_work0A_actor66_ptr[0xC] = left;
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
void Eve_work1B_main(EVE_OBJ_WORK *obj) {
    Eve_work1B_variant_tbl[obj->variant](obj);
}

/* Event work 0x1B variant 0: scrolls every map block from the second on along z, 0x40 a frame, moving all of
 * them back by 0x400 each time the offset reaches 0x200, so the scenery seems to pass endlessly.
 * Both arms of the test of actor are the same: it is there for the match. */
void Eve_work1B_scroll(EVE_OBJ_WORK *actor) {
    extern s16 Eve_work1B_scroll_offset;
    u16 *z;
    s16 *shift;
    s16 *start;
    s32 limit = 0x200;

    if (actor->mode == 0) {
        start = &Eve_work1B_scroll_offset;
        if (*start == 0) {
            *start = -0x200;
            z = (u16 *)0x8015C010;
        down:
            if (((s32 *)z)[1] != 0) {
                *z -= 0x200;
                z += 6;
                goto down;
            }
        }
        actor->mode++;
    } else {
        s16 *offset;

        if (actor != NULL) {
            z = NULL;
            offset = &Eve_work1B_scroll_offset;
        } else {
            z = NULL;
            offset = &Eve_work1B_scroll_offset;
        }
        shift = offset;
        *shift += 0x40;
        z = (u16 *)0x8015C010;
    up:
        if (((s32 *)z)[1] != 0) {
            if (*shift == limit) {
                *z -= 0x3C0;
            } else {
                *z += 0x40;
            }
            z += 6;
            goto up;
        }
        shift = &Eve_work1B_scroll_offset;
        if (*shift == 0x200) {
            *shift = -0x200;
        }
    }
}

/* Variant 1: takes the scroll offset back off every map block's z, clears it and closes the event work. */
void Eve_work1B_scroll_undo(u8 *work) {
    typedef struct { u16 z, life; s32 model; s32 pad8; } Record_80116A64;
    extern u16 Eve_work1B_scroll_offset;
    void Close_EVE_WORK();
    u16 *shift = &Eve_work1B_scroll_offset;
    Record_80116A64 *block = (Record_80116A64 *)0x8015C010;

next:
    if (block->model != 0) {
        block->z -= *shift;
        block++;
        goto next;
    }
    Eve_work1B_scroll_offset = 0;
    Close_EVE_WORK(work);
}

/* Scene 0x34: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene34_main(SCENE_WORK *scene) {
    Scene34_step_tbl[scene->step](scene);
}

extern u8 Player_place_anim;
extern void *Sce_camera_script;
extern s16 Screen_fade_state;
extern s8 Player_mode, Player_action, Player_airborne, Player_on_carrier;
extern u8 Player_status_flag;
extern s32 Player_place_x_fixed, Player_place_y_fixed, Player_place_z_fixed;
extern s16 Player_place_x, Player_place_y, Player_place_z, Player_place_rot_x, Player_place_heading, Player_place_rot_z;
void Obj_work_flag_change(s32, s32);
s32 Sce_skip_check();
s32 Sce_actor_spawn(void *);
void Sce_camera_move();
void Sce_cue_update();
void Cd_xa_play(s32);
void Sce_camera_start(s32, s32, s32);
s32 Pl_control_take_try(void *);
extern s8 Bg_layers;
extern s8 Bg_layer1_flags;
extern s16 Bg_layer0_speed_x, Bg_layer1_speed_x;
extern s32 Scene34_actor_a;
extern s32 Scene34_intro_camera_script, Scene34_camera_script, Scene34_intro_cue_tbl, Scene34_cue_tbl;
s32 Cd_reading_check();
void Sce_cue_reset();
void Scene34_bg_set(s32, s32);

/* First step of scene 0x34: spawns two scene actors and the background, takes control and places the player,
 * plays the sound clip once the fade is over, then sets the camera script and cue list and goes on. */
void Scene34_cue_start(SCENE_WORK *scene) {
    u8 *player = (u8 *)&Player_work;

    switch (scene->substep) {
    case 0:
        Obj_work_flag_change(0x5E, 0x80);
        Sce_camera_start(0, 0, 0);
        scene->xA = 0x80;
        *(s32 *)((u8 *)&scene->timer) = 0;
        Sce_camera_script = &Scene34_intro_camera_script;
        scene->cue = &Scene34_intro_cue_tbl;
        Sce_actor_spawn(&Scene34_actor_a);
        Sce_actor_spawn(&Scene34_actor_a + 5);
        Scene34_bg_set(0, 0);
        Bg_layer0_speed_x = 0;
        Bg_layers = 3;
        Scene34_bg_set(1, 1);
        Bg_layer1_speed_x = 0;
        Bg_layer1_flags = 3;
        scene->substep++;
        break;
    case 1:
        if (Pl_control_take_try(player) != 0) {
            Player_mode = 3;
            Player_action = 1;
            Player_on_carrier = 0;
            Player_airborne = 0;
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
            ((PLAYER_WORK *)player)->flags &= 0xFD;
            scene->substep++;
        }
        break;
    case 2:
        if (Screen_fade_state == 0) {
            Cd_xa_play(0x20010002);
            scene->substep++;
        }
        break;
    case 3:
        if (Cd_reading_check() != 0) {
            Sce_cue_reset();
            Sce_camera_script = &Scene34_camera_script;
            scene->cue = &Scene34_cue_tbl;
            Bg_layer0_speed_x = 0x8C;
            Bg_layer1_speed_x = -0x3C;
            scene->xA &= 1;
            scene->substep = 0;
            scene->cue_step = 0;
            scene->x7 = 0;
            scene->step++;
        }
        break;
    }
    if (Sce_skip_check() != 0) {
        scene->xA |= 1;
    }
    Sce_camera_move();
    Sce_cue_update();
}

/* Step 1 of scene 0x34: runs the routine of the current cue. At the end of the cue list (shot 0xFF), on a
 * skip or on an earlier skip request (byte 0xA is 1) it starts a fade and goes to the next step. */
void Scene34_cue_run(SCENE_WORK *actor) {
    if (actor->shot == 0xFF) {
        Screen_fade_start(0x14);
        actor->substep = 0;
        actor->step++;
    } else {
        (*(void (**)(u8 *))(actor->cue + 4))(actor);
        if (Sce_skip_check() != 0 || actor->xA == 1) {
            Screen_fade_start(8);
            actor->substep = 0;
            actor->step++;
        }
    }
    Sce_camera_move();
    Sce_cue_update();
}

extern s8 Camera_mode;
extern s8 Player_mode;
extern s8 Player_action;
extern s8 Player_on_carrier;
extern s8 Player_face_a;
extern s8 Player_face_b;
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
void Scene34_end(SCENE_WORK *scene) {
    u8 *player = (u8 *)&Player_work;

    switch (scene->substep) {
    case 0:
        if (Screen_fade_state == 0) {
            Bg_layers = 0;
            Bg_layer1_flags = 0;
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
            Player_face_a = 0;
            Player_face_b = 0;
            Player_status_flag |= 0x10;
            Cd_xa_control(0, 1, 0);
            Draw_scale_1();
            Camera_mode = 1;
            Camera_reset();
            scene->substep++;
        }
        break;
    case 1:
        Pl_control_return(player);
        Player_on_carrier = 0;
        Player_status_flag |= 0x40;
        ((PLAYER_WORK *)player)->flags &= ~3;
        scene->substep++;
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
        scene->active = 0;
        break;
    }
    if (scene->xA != 0) {
        Sce_camera_move();
        Sce_cue_update();
    }
}

extern s8 Bg_layer0_draw_slot;

/* Cue (shot 0 part 0): sets the script byte (0xC) of scene actors 1 and 0 at three times, and at
 * the first moves the first background layer to ordering slot 2. */
void Scene34_cue_0_0(SCENE_WORK *scene) {
    switch (scene->cue_time) {
    case 0x186:
        scene->actors[1][0xC] = 1;
        Bg_layer0_draw_slot = 2;
        break;
    case 0x1E0:
        scene->actors[0][0xC] = 1;
        break;
    case 0x212:
        scene->actors[1][0xC] = 2;
        break;
    }
}

s32 Big_actor_free(s32);
void Scene34_area_change(s32, s32);
void Pl_face_script_set(s32 index);
void Pl_face_script_step(u8 *actor);

/* Cue (shot 1 part 0): changes to area 1, sets the background, frees both scene actors, stands the player in
 * view and changes the face animation at set frames. */
void Scene34_cue_1_0(SCENE_WORK *scene) {
    u8 *player = (u8 *)&Player_work;

    switch (scene->cue_time) {
    case 0:
        Scene34_area_change(0, 1);
        break;
    case 1:
        Bg_layer1_flags = 0;
        Scene34_bg_set(5, 0);
        Bg_layers = 3;
        Bg_layer0_draw_slot = 6;
        Actor_free(*(s32 *)&scene->actors[0]);
        Big_actor_free((s32)scene->actors[1]);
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
        ((PLAYER_WORK *)player)->flags |= 2;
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

extern s32 Scene34_actor_c;

/* Cue (shot 2 part 0): hides the player and the background, spawns a scene actor and changes to area 2. */
void Scene34_cue_2_0(SCENE_WORK *scene) {
    PLAYER_WORK *player;

    if (scene->cue_time == 0) {
        player = (u8 *)&Player_work;
        Bg_layers = 0;
        player->flags &= 0xFD;
        Sce_actor_spawn(&Scene34_actor_c);
        Scene34_area_change(0, 2);
    }
}

/* Cue (shot 2 part 1): starts action 2 of scene actor 1 and raises its byte 0xD. Shot 1 freed that actor and
 * shot 2 part 0 filled slot 0 only, so slot 1 still holds the old pointer, probably the same record used again. */
void Scene34_cue_2_1(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        actor = (void *)scene->actors[1];
        actor->act = 2;
        actor->step = 0;
        actor->xD++;
    }
}

s32 Sce_actor_spawn(void *);
s32 Big_actor_free(s32);
void Scene34_area_change(s32, s32);
void Scene34_bg_set(s32, s32);
extern s8 Bg_layer1_flags;
extern s8 Bg_layer1_draw_slot;
extern s32 Scene34_cue_3_0_spawn;

/* Cue (shot 3 part 0): frees scene actor 0, spawns another, shows the second background layer
 * and changes to area 3. */
void Scene34_cue_3_0(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        Scene34_bg_set(1, 1);
        Bg_layer1_flags = 3;
        Bg_layer1_draw_slot = 6;
        Big_actor_free(*(s32 *)&scene->actors[0]);
        Sce_actor_spawn(&Scene34_cue_3_0_spawn);
        Scene34_area_change(0, 3);
    }
}

s32 Sce_actor_spawn(void *);
void Scene34_area_change(s32, s32);
extern s32 Scene34_actor_c;

/* Cue (shot 4 part 0): hides scene actor 1, spawns a scene actor and changes to area 2. */
void Scene34_cue_4_0(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        actor = scene->actors[1];
        actor->flags &= 0xFD;
        Sce_actor_spawn(&Scene34_actor_c);
        Scene34_area_change(0, 2);
    }
}

s32 Big_actor_free(s32);
void Scene34_area_change(s32, s32);

/* Cue (shot 5 part 0): frees scene actor 0, shows scene actor 1 and changes to area 3. */
void Scene34_cue_5_0(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        Big_actor_free((s32)scene->actors[0]);
        actor = scene->actors[1];
        actor->flags |= 2;
        Scene34_area_change(0, 3);
    }
}

s32 Sce_actor_spawn(void *);
void Actor_free(s32);
void Scene34_bg_set(s32, s32);
extern s8 Bg_layers;
extern s32 Scene34_actor_a;

/* Cue (shot 5 part 1): swaps the background to the second layer, frees scene actor 1 and spawns
 * an actor. */
void Scene34_cue_5_1(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        Bg_layers = 0;
        Scene34_bg_set(2, 1);
        Bg_layer1_flags = 3;
        Actor_free(*(s32 *)&scene->actors[1]);
        Sce_actor_spawn(&Scene34_actor_a);
    }
}

/* Cue (shot 6 part 0): frees scene actor 0, spawns two and changes to area 1. From frame 0x1E to 0x50 it shakes
 * the scene camera's origin up and down. */
void Scene34_cue_6_0(SCENE_WORK *scene) {
    extern s8 Bg_layers;
    extern s8 Bg_layer0_draw_slot;
    extern s8 Bg_layer1_flags;
    s32 Sce_actor_spawn(void *);
    void Actor_free(s32);
    void Scene34_area_change(s32, s32);
    void Scene34_bg_set(s32, s32);
    extern s32 Sce_camera_origin_y;
    extern u8 Scene34_cue6_actor_tbl[];
    extern s16 Scene34_shake_y_tbl[];

    switch (scene->cue_time) {
    case 0:
        Bg_layer1_flags = 0;
        Scene34_bg_set(3, 0);
        Bg_layers = 3;
        Bg_layer0_draw_slot = 6;
        Actor_free(*(s32 *)&scene->actors[0]);
        ((void (*)(void *))Sce_actor_spawn)(Scene34_cue6_actor_tbl);
        ((void (*)(void *))Sce_actor_spawn)(Scene34_cue6_actor_tbl + 0x14);
        Scene34_area_change(0, 1);
        break;
    case 0x1E:
        scene->cue_step++;
        break;
    case 0x50:
        scene->cue_step = 0;
        Sce_camera_origin_y = 0;
        break;
    }
    if (scene->cue_step != 0) {
        Sce_camera_origin_y = Scene34_shake_y_tbl[*(u16 *)0x1F800002 & 3] << 16;
    }
}

s32 Sce_actor_spawn(void *);
void Actor_free(s32);
s32 Big_actor_free(s32);
void Scene34_area_change(s32, s32);
void Scene34_bg_set(s32, s32);

/* Cue (shot 7 part 0): new background, both scene actors replaced by one, change to area 3. */
void Scene34_cue_7_0(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        Scene34_bg_set(0xC, 0);
        Scene34_bg_set(6, 1);
        Bg_layer1_flags = 3;
        Bg_layer1_draw_slot = 2;
        Big_actor_free(*(s32 *)&scene->actors[0]);
        Actor_free((s32)scene->actors[1]);
        Sce_actor_spawn(&Scene34_actor_a);
        Scene34_area_change(0, 3);
    }
}

s32 Sce_actor_spawn(void *);
void Actor_free(s32);
void Scene34_area_change(s32, s32);

/* Cue (shot 8 part 0): background off, scene actor 0 replaced, change to area 2. */
void Scene34_cue_8_0(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        Bg_layers = 0;
        Bg_layer1_flags = 0;
        Actor_free(*(s32 *)&scene->actors[0]);
        Sce_actor_spawn(&Scene34_actor_c);
        Scene34_area_change(0, 2);
    }
}

s32 Sce_actor_spawn(void *);
s32 Big_actor_free(s32);
void Scene34_area_change(s32, s32);
void Scene34_bg_set(s32, s32);
extern s32 Scene34_actor_b;

/* Cue (shot 9 part 0): new background, scene actor 0 freed and another spawned, change to area 3. */
void Scene34_cue_9_0(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        Scene34_bg_set(0xD, 0);
        Bg_layers = 3;
        Scene34_bg_set(7, 1);
        Bg_layer1_flags = 3;
        Bg_layer1_draw_slot = 2;
        Big_actor_free(*(s32 *)&scene->actors[0]);
        Sce_actor_spawn(&Scene34_actor_b);
        Scene34_area_change(0, 3);
    }
}

s32 Sce_actor_spawn(void *);
s32 Big_actor_free(s32);
void Scene34_bg_set(s32, s32);
extern s8 Bg_layer0_draw_slot;

/* Cue (shot 10 part 0): new background, scene actor 1 freed and another spawned. At frame 0x7C the first
 * layer moves to ordering slot 6. */
void Scene34_cue_10_0(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        Scene34_bg_set(8, 0);
        Bg_layers = 3;
        Bg_layer0_draw_slot = 2;
        Scene34_bg_set(9, 1);
        Bg_layer1_flags = 3;
        Bg_layer1_draw_slot = 6;
        Big_actor_free(*(s32 *)&scene->actors[1]);
        Sce_actor_spawn(&Scene34_actor_a);
    }
    if (scene->cue_time == 0x7C) {
        Bg_layer0_draw_slot = 6;
    }
}

/* Cue (shot 10 part 1): background off and action 5 for scene actor 0. */
void Scene34_cue_10_1(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        Bg_layers = 0;
        Bg_layer1_flags = 0;
        ((OBJ_WORK *)*(void **)&scene->actors[0])->act = 5;
        ((OBJ_WORK *)scene->actors[0])->step = 0;
    }
}

s32 Sce_actor_spawn(void *);
void Scene34_bg_set(s32, s32);

/* Cue (shot 10 part 2): new background, spawns a scene actor and starts action 6 of scene actor 0. At frame
 * 0x7A the first layer moves to ordering slot 6. */
void Scene34_cue_10_2(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        Scene34_bg_set(0xB, 0);
        Bg_layers = 3;
        Bg_layer0_draw_slot = 2;
        Scene34_bg_set(0xA, 1);
        Bg_layer1_flags = 3;
        Bg_layer1_draw_slot = 6;
        Sce_actor_spawn(&Scene34_actor_b);
        ((OBJ_WORK *)scene->actors[0])->act = 6;
        ((OBJ_WORK *)scene->actors[0])->step = 0;
    }
    if (scene->cue_time == 0x7A) {
        Bg_layer0_draw_slot = 6;
    }
}

void Actor_free(s32);

/* Cue (shot 10 part 3): background off, action 4 for scene actor 1 and scene actor 0 freed. */
void Scene34_cue_10_3(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        Bg_layers = 0;
        Bg_layer1_flags = 0;
        ((OBJ_WORK *)*(void **)&scene->actors[1])->act = 4;
        ((OBJ_WORK *)scene->actors[1])->step = 0;
        Actor_free((s32)scene->actors[0]);
    }
}

/* Cue (shot 11 part 0): frees scene actor 1, spawns five scene actors and changes to area 2. */
void Scene34_cue_11_0(void *work) {
    SCENE_WORK *scene = work;

    if (scene->cue_time == 0) {
        Big_actor_free((s32)scene->actors[1]);
        Sce_actor_spawn((void *)&Scene34_actor_c);
        Sce_actor_spawn((void *)((u8 *)&Scene34_actor_c + 0x14));
        Sce_actor_spawn((void *)((u8 *)&Scene34_actor_c + 0x28));
        Sce_actor_spawn((void *)((u8 *)&Scene34_actor_c + 0x3C));
        Sce_actor_spawn((void *)((u8 *)&Scene34_actor_c + 0x50));
        Scene34_area_change(0, 2);
    }
}

void Actor_free(s32);

/* Cue (shot 11 part 1): frees scene actors 1 to 4, starts action 6 of scene actor 0 and raises its byte 0xD. */
void Scene34_cue_11_1(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        Actor_free((s32)scene->actors[1]);
        Actor_free((s32)scene->actors[2]);
        Actor_free((s32)scene->actors[3]);
        Actor_free((s32)scene->actors[4]);
        actor = (void *)scene->actors[0];
        actor->act = 6;
        actor->xD++;
    }
}

/* Asks for a change to an area of stage 0x17 in the middle of the scene, with position and heading 0 and
 * both fade bytes 0xFF. The first argument is not used. */
void Scene34_area_change(s32 unused, s32 area) {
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

extern s32 Pl_face_script_a_tbl[];
extern s32 Pl_face_script_b_tbl[];
extern ScriptCursors Pl_face_script_state;

/* Picks pair number `index` of animation scripts for the two face pictures and restarts both. */
void Pl_face_script_set(s32 index) {
    Pl_face_script_state.b68 = Pl_face_script_state.b69 = Pl_face_script_state.b6A = 0;
    Pl_face_script_state.first = Pl_face_script_a_tbl[index];
    Pl_face_script_state.b6B = Pl_face_script_state.b6C = Pl_face_script_state.b6D = 0;
    Pl_face_script_state.second = Pl_face_script_b_tbl[index];
}

#include "stage_face_script_st17.h"

/* One frame of the two face scripts: each goes to its next entry (0x7F starts again; 0x7E holds the last
 * one), and the two picture numbers are written to the object at 0x168 and 0x169. */
void Pl_face_script_step(u8 *actor) {
    FaceScript *face = (FaceScript *)&Pl_face_script_state;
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
void Scene34_bg_set(s32 presetArg, s32 slotArg) {
    typedef struct { u16 x, y; } Pair_80117BEC;
    typedef struct { s32 x, y; } Long_80117BEC;
    extern s16 Bg_layer0_speed_x, Bg_layer1_speed_x;
    extern u8 Bg_layer0_scroll_x[], Bg_layer0_pixel_x[], Bg_layer0_old_pixel_x[], Bg_layer0_speed_y[];
    extern u16 Scene34_bg_preset_tbl[][4];
    s8 slot = slotArg;
    s8 preset = presetArg;
    s32 at = slot * 56;

    *(s32 *)(Bg_layer0_scroll_x + at) = (*(u16 *)(Bg_layer0_pixel_x + at) = Scene34_bg_preset_tbl[preset][0]) << 16;
    *(Pair_80117BEC *)(Bg_layer0_old_pixel_x + at) = *(Pair_80117BEC *)(Bg_layer0_old_pixel_x - 0xC + at);
    *(Long_80117BEC *)(Bg_layer0_old_pixel_x - 8 + at) = *(Long_80117BEC *)(Bg_layer0_old_pixel_x - 0x14 + at);
    *(u16 *)((u8 *)&Bg_layer0_speed_x + at) = Scene34_bg_preset_tbl[preset][1];
    *(u16 *)(Bg_layer0_speed_y + at) = Scene34_bg_preset_tbl[preset][2];
}

/* Scene 0x35: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene35_main(SCENE_WORK *scene) {
    Scene35_step_tbl[scene->step](scene);
}

extern s32 Player_carrier;
extern s32 Scene35_start_actor_tbl, Scene35_intro_camera_script, Scene35_intro_cue_tbl;

/* Step 0 of the scene (byte 4): frees the live actors, big actors, shots and effects below kind 0x80, sets
   up the lead-in camera and two scene actors with skipping held off, takes the player's control and places
   the player on the slot 1 actor. Then, when no screen fade is running, starts a streamed sound and goes
   to the next step. */
void Scene35_cue_start(SCENE_WORK *scene) {
    u8 *player = (u8 *)&Player_work;

    switch (scene->substep) {
    case 0:
        Obj_work_flag_change(0x5E, 0x80);
        Sce_camera_start(0, 0, 0);
        Sce_camera_script = &Scene35_intro_camera_script;
        scene->cue = &Scene35_intro_cue_tbl;
        scene->timer = 0;
        Sce_actor_spawn(&Scene35_start_actor_tbl);
        Sce_actor_spawn(&Scene35_start_actor_tbl + 5);
        scene->xA = 0x80;
        scene->substep++;
        break;
    case 1:
        if (Pl_control_take_try(player) != 0) {
            Player_mode = 3;
            Player_action = 1;
            Player_on_carrier = 1;
            Player_airborne = 0;
            Player_status_flag |= 0x10;
            ((PLAYER_WORK *)player)->flags |= 3;
            Player_carrier = *(s32 *)&scene->actors[1];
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
            scene->substep++;
        }
        break;
    case 2:
        if (Screen_fade_state == 0) {
            Cd_xa_play(0x20010003);
            scene->substep = 0;
            scene->cue_step = 0;
            scene->x7 = 0;
            scene->step++;
        }
        break;
    }
    if (Sce_skip_check() != 0) {
        scene->xA |= 1;
    }
    Sce_camera_move();
    Sce_cue_update();
}

void Screen_fade_start(s32);
extern s32 Scene35_camera_script[];
extern u8 Scene35_cue_tbl[];

/* Step 1 of the scene: once the drive reports reading, loads the camera script and cue list, then runs the
   current cue's routine each frame. In substep 2 a skip sets bit 1 of byte 0xA and goes to the next step.
   Substep 3 runs the cue with no skip. In substep 4 a skip or the end of the cue list goes to the next
   step without that bit. */
void Scene35_cue_run(SCENE_WORK *scene) {
    u8 flags;

    switch (scene->substep) {
    case 0:
        Sce_camera_move();
        if (Cd_reading_check() != 0) {
            Sce_cue_reset();
            Sce_camera_script = Scene35_camera_script;
            scene->cue = Scene35_cue_tbl;
            Screen_fade_start(1);
            scene->substep = 1;
        }
        break;
    case 1:
        if (Screen_fade_state == 0) {
            scene->xA &= 0x7F;
            scene->substep++;
        }
    case 2:
        (*(void (**)(u8 *))(scene->cue + 4))(scene);
        flags = scene->xA;
        if (!(flags & 0x80) && (flags & 1)) {
            scene->xA = flags | 2;
            Screen_fade_start(8);
            scene->substep = 0;
            scene->step++;
        }
        Sce_camera_move();
        break;
    case 3:
        (*(void (**)(u8 *))(scene->cue + 4))(scene);
        Sce_camera_move();
        break;
    case 4:
        if (scene->shot != 0xFF) {
            (*(void (**)(u8 *))(scene->cue + 4))(scene);
            flags = scene->xA;
            if (!(flags & 0x80) && (flags & 1)) {
                Screen_fade_start(8);
                scene->substep = 0;
                scene->step++;
            }
        } else {
            scene->substep = 0;
            scene->step++;
        }
        Sce_camera_move();
        break;
    }
    if (Sce_skip_check() != 0) {
        scene->xA |= 1;
    }
    Sce_cue_update();
}

void Cd_read_comb();
s32 Cd_read_sync2();

/* Last step of the scene: after the fade, places the player, puts the camera back to normal, stops the
   stream and frees the scene's objects. After a skip it also reads file 0xB0, which a cue would have read.
   Then asks for area 3 of stage 0x17 and ends the scene. */
void Scene35_end(SCENE_WORK *scene) {
    u8 *player = (u8 *)&Player_work;

    switch (scene->substep) {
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
            Player_face_a = 0;
            Player_face_b = 0;
            Player_status_flag |= 0x10;
            Draw_scale_1();
            Camera_mode = 1;
            Camera_reset();
            Cd_xa_control(0, 1, 0);
            if (scene->xA & 2) {
                Cd_read_comb(0xB0);
            }
            scene->substep++;
        }
        break;
    case 1:
        Pl_control_return(player);
        Player_on_carrier = 0;
        ((PLAYER_WORK *)player)->flags &= ~3;
        Obj_work_flag_change(0x5E, 0x80);
        if (scene->xA & 2) {
            scene->substep = 2;
        } else {
            scene->substep = 3;
        }
        break;
    case 2:
        if (Cd_read_sync2() == 0) {
            scene->substep++;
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
        scene->active = 0;
        break;
    }
}

/* Cue routine: one frame into the cue, sets action 1 on the scene's slot 0 actor and mode 2 on its slot 1
   actor. */
void Scene35_cue_0_0(SCENE_WORK *scene) {
    if (scene->cue_time == 1) {
        ((OBJ_WORK *)scene->actors[0])->act = 1;
        ((OBJ_WORK *)scene->actors[1])->mode = 2;
    }
}

void Scene35_face_a_set(s32 index);
void Scene35_face_b_set(s32 index);
s32 Scene35_face_step();

/* Cue routine: on its first frame places the slot 1 actor (mode 3), the player and the slot 0 actor and
   starts both face tracks; 30 frames in, changes the face scripts. Each frame draws the darkening tile and
   steps the player's face. */
void Scene35_cue_0_1(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        OBJ_WORK *actor1 = scene->actors[1];
        OBJ_WORK *actor0;

        actor1->x = 0;
        actor1->y = -0x400;
        actor1->z = 0;
        actor1->x_fixed = 0;
        actor1->y_fixed = -0x4000000;
        actor1->z_fixed = 0;
        actor1->pitch = 0;
        actor1->heading = 0;
        actor1->roll = 0;
        actor1->mode = 3;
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
        actor0 = scene->actors[0];
        actor0->x = -0x1000;
        actor0->y = -0x1400;
        actor0->z = 0x1000;
        actor0->x_fixed = -0x10000000;
        actor0->y_fixed = -0x14000000;
        actor0->z_fixed = 0x10000000;
        actor0->pitch = 0;
        actor0->heading = 0;
        actor0->roll = 0;
        actor0->act = 0;
        scene->xB = 0;
        scene->cue_step = 0;
    } else if (scene->cue_time == 0x1E) {
        Scene35_face_a_set(2);
        Scene35_face_b_set(2);
    }
    Scene35_darken_draw(scene);
    Scene35_face_step(&Player_work);
}

s32 Scene35_face_step(void *);

/* Cue routine: changes the player's animation at frame 25 and the face scripts at frames 25, 35, 45 and 65
   of the cue. Each frame draws the darkening tile and steps the player's face. */
void Scene35_cue_0_2(SCENE_WORK *scene) {
    switch (scene->cue_time) {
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
extern u8 Scene35_cue0_actor_tbl[];
extern s32 Area_change_work;
void Scene35_area_change(void *, s32);

/* Cue routine: on its first frame hides the player and the slot 0 and 1 actors, spawns two more and asks for
   area 1 of the stage at the player's position. On the second frame starts event work kind 6 (its job was
   not read). */
void Scene35_cue_0_3(u8 *scene) {
    u8 *event;

    if (((SCENE_WORK *)scene)->cue_time == 0) {
        Player_place_anim = 0;
        *(s8 *)&Player_work &= ~2;
        **(s8 **)&((SCENE_WORK *)scene)->actors[1] &= ~2;
        **(s8 **)&((SCENE_WORK *)scene)->actors[0] &= ~2;
        Sce_actor_spawn((void *)Scene35_cue0_actor_tbl);
        Sce_actor_spawn((void *)(Scene35_cue0_actor_tbl + 0x14));
        Scene35_area_change(&Area_change_work, 1);
    } else if (((SCENE_WORK *)scene)->cue_time == 1) {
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

extern s32 Scene35_cue_1_0_spawn;

/* Cue routine, one frame in: lets the scene be skipped again (substep 4), hides the player and the slot 1
   actor, frees the slot 0 big actor, spawns a new actor and asks for area 2 of the stage. */
void Scene35_cue_1_0(SCENE_WORK *scene) {
    if (scene->cue_time == 1) {
        scene->substep = 4;
        scene->xA &= 0x7F;
        *(s8 *)&Player_work &= ~2;
        **(s8 **)&scene->actors[1] &= ~2;
        Big_actor_free((s32)scene->actors[0]);
        Sce_actor_spawn(&Scene35_cue_1_0_spawn);
        Scene35_area_change(&Area_change_work, 2);
    }
}

/* Does nothing. */
void Scene35_cue_1_1(void) {
}

/* Does nothing. */
void Scene35_cue_1_2(void) {
}

s32 Sce_actor_spawn(void *);
extern s32 Scene35_cue_1_3_spawn;

/* Cue routine: spawns one scene actor on the first frame of the cue. */
void Scene35_cue_1_3(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        Sce_actor_spawn(&Scene35_cue_1_3_spawn);
    }
}

s32 Big_actor_free(s32);

/* Cue routine: frees the big actor in scene slot 5 on the first frame of the cue. */
void Scene35_cue_1_4(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        Big_actor_free((s32)scene->actors[5]);
    }
}

void Screen_fade_start(s32);

/* Cue routine: 340 frames into the cue, holds off skipping and starts the screen fade to black (0xA). */
void Scene35_cue_1_5(SCENE_WORK *scene) {
    if (scene->cue_time == 0x154) {
        scene->xA = (u8) (scene->xA | 0x80);
        Screen_fade_start(0xA);
    }
}

/* Asks for area `room` of stage 0x17 with the player kept at the same position and heading, and no screen
   fades. The first argument is not used. */
void Scene35_area_change(void *unused, s32 room) {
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
void Scene35_darken_draw(SCENE_WORK *scene) {
    typedef struct { u32 addr; u8 r0, g0, b0, code; s16 x0, y0, w, h; } Tile_801189F0;
    extern u8 *Draw_buf_now;
    void SetDrawMode();
    SCENE_WORK *work = scene;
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
    if (work->xB < 0x1E) {
        tile->r0 = tile->g0 = tile->b0 = work->xB;
        work->xB++;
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
extern struct { s32 script; s32 pad; s8 a, b, c; } Scene35_face_a_track;

/* Starts face script `index` on one face track: picks the script and sets the track's picture and position
   to 0. */
void Scene35_face_a_set(s32 index) {
    Scene35_face_a_track.c = 0;
    Scene35_face_a_track.b = 0;
    Scene35_face_a_track.a = 0;
    Scene35_face_a_track.script = Scene35_face_a_tbl[index];
}

extern s32 Scene35_face_b_tbl[];
extern struct { s32 script; u8 pad[3]; s8 a, b, c; } Scene35_face_b_track;

/* Selects a script table and resets its three counters. */
void Scene35_face_b_set(s32 index) {
    Scene35_face_b_track.c = 0;
    Scene35_face_b_track.b = 0;
    Scene35_face_b_track.a = 0;
    Scene35_face_b_track.script = Scene35_face_b_tbl[index];
}

#include "stage_face_80118bb4.h"
/* Steps the two face tracks one entry along their scripts (0x7E holds, 0x7F starts over) and writes their
   picture numbers to bytes 0x168 and 0x169 of the object passed in, which callers give as the player. */
s32 Scene35_face_step(void *object) {
    PLAYER_WORK *player = object;
    Face_80118BB4 *face = (Face_80118BB4 *)&Scene35_face_a_track;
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
    player->face_a = face->track[0].frame;
    player->face_b = face->track[1].frame;
}

/* Scene 0x36: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene36_main(SCENE_WORK *scene) {
    Scene36_step_tbl[scene->step](scene);
}

/* Step 0 of the scene (byte 4): frees the live actors, big actors, shots and effects below kind 0x80, sets
   up the lead-in camera and two scene actors with skipping held off, takes the player's control, places
   the player on the slot 0 actor and fades in from black. When the fade is over, starts a streamed sound
   and goes to the next step. */
void Scene36_cue_start(SCENE_WORK *scene) {
    extern u8 Scene36_start_actor[], Scene36_step1_actor[], Scene36_intro_camera_script[], Scene36_intro_cue_tbl[];
    extern s16 Screen_fade_state;
    extern void *Sce_camera_script;
    void Obj_work_flag_change(s32, s32);
    void Sce_camera_start(s32, s32, s32);
    s32 Pl_control_take_try(void *);
    void Screen_fade_start(s32);
    void Cd_xa_play(s32);
    s32 Sce_skip_check();
    s32 Sce_actor_spawn(void *);
    void Sce_camera_move();
    void Sce_cue_update();
    PLAYER_WORK *player = (u8 *)&Player_work;

    switch (scene->substep) {
    case 0:
        ((void (*)(s32, s32))Obj_work_flag_change)(0x5E, 0x80);
        ((void (*)(s32, s32, s32))Sce_camera_start)(0, 0, 0);
        Sce_camera_script = (void *)Scene36_intro_camera_script;
        scene->cue = Scene36_intro_cue_tbl;
        scene->timer = 0;
        ((void (*)(void *))Sce_actor_spawn)(Scene36_start_actor);
        scene->xA = 0x80;
        scene->substep++;
        break;
    case 1:
        ((void (*)(void *))Sce_actor_spawn)(Scene36_step1_actor);
        scene->substep++;
    case 2:
        if (((s32 (*)(void *))Pl_control_take_try)(player) != 0) {
            player->mode = 3;
            player->act = 1;
            player->ridden = 1;
            player->airborne = 0;
            player->control |= 0x10;
            player->flags |= 3;
            player->carrier = (s32)scene->actors[0];
            player->saved_y = -0x29C1;
            player->saved_z = -0x100;
            player->saved_y_fixed = 0xD63F0000;
            player->saved_z_fixed = 0xFF000000;
            player->saved_heading = 0x400;
            player->saved_x = 0;
            player->saved_x_fixed = 0;
            player->saved_pitch = 0;
            player->saved_roll = 0;
            player->script_anim = 0x30;
            ((void (*)(s32))Screen_fade_start)(1);
            scene->substep++;
        }
        break;
    case 3:
        if (*(s16 *)&Screen_fade_state == 0) {
            ((void (*)(s32))Cd_xa_play)(0x20010006);
            scene->substep = 0;
            scene->cue_step = 0;
            scene->x7 = 0;
            scene->step++;
        }
        break;
    }
    if (((s32 (*)(void))Sce_skip_check)() != 0) {
        scene->xA |= 1;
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
void Scene36_cue_run(SCENE_WORK *scene) {
    extern void *Sce_camera_script;

    switch (scene->substep) {
    case 0:
        Sce_camera_move();
        if (Cd_reading_check()) {
            Sce_cue_reset();
            Sce_camera_script = (void *)Scene36_camera_script;
            scene->cue = Scene36_cue_tbl;
            scene->substep = 1;
            scene->xA &= 0x7F;
        }
        break;
    case 1:
        (*(void (**)(u8 *))(scene->cue + 4))(scene);
        if (!(scene->xA & 0x80) && (scene->xA & 1)) {
            scene->xA |= 2;
            Screen_fade_start(8);
            scene->substep = 0;
            scene->step++;
        }
        Sce_camera_move();
        break;
    case 2:
        (*(void (**)(u8 *))(scene->cue + 4))(scene);
        Sce_camera_move();
        break;
    case 3:
        if (scene->shot != 0xFF) {
            (*(void (**)(u8 *))(scene->cue + 4))(scene);
            if (!(scene->xA & 0x80) && (scene->xA & 1)) {
                Screen_fade_start(8);
                scene->substep = 0;
                scene->step++;
            }
        } else {
            scene->substep = 0;
            scene->step++;
        }
        Sce_camera_move();
        break;
    }
    if (Sce_skip_check()) {
        scene->xA |= 1;
    }
    Sce_cue_update();
}

extern s8 Player_mode, Player_action, Player_on_carrier;
void Cd_read_comb(s32);
void Draw_scale_1();
void Camera_reset();
void Pl_control_return(void *);

/* Last step of the scene: after the fade, places the player, puts the camera back to normal, stops the
   stream and frees the scene's objects. After a skip it also reads file 0xB1, which a cue would have read.
   Then asks for area 3 of stage 0x17 and ends the scene. */
void Scene36_end(SCENE_WORK *scene) {
    u8 *player = (u8 *)&Player_work;

    switch (scene->substep) {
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
            if (scene->xA & 2) {
                Cd_read_comb(0xB1);
            }
            scene->substep++;
        }
        break;
    case 1:
        Pl_control_return(player);
        ((PLAYER_WORK *)player)->flags &= 0xFC;
        Player_on_carrier = 0;
        Obj_work_flag_change(0x5E, 0x80);
        if (scene->xA & 2) {
            scene->substep = 2;
        } else {
            scene->substep = 3;
        }
        break;
    case 2:
        if (Cd_read_sync2() == 0) {
            scene->substep++;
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
        scene->active = 0;
        break;
    }
}

/* Does nothing. */
void Scene36_cue_0_0(void) {
}

/* Does nothing. */
void Scene36_cue_0_1(void) {
}

extern u8 Scene36_cue0_actor_tbl[];

/* Cue routine: on its first frame hides the player and the slot 0 and 1 actors, spawns two more and asks for
   area 1 of the stage at the player's position. On the second frame starts event work kind 6 (its job was
   not read). */
void Scene36_cue_0_2(u8 *scene) {
    u8 *event;

    if (((SCENE_WORK *)scene)->cue_time == 0) {
        Player_place_anim = 0;
        *(s8 *)&Player_work &= ~2;
        **(s8 **)&((SCENE_WORK *)scene)->actors[0] &= ~2;
        **(s8 **)&((SCENE_WORK *)scene)->actors[1] &= ~2;
        Sce_actor_spawn((void *)Scene36_cue0_actor_tbl);
        Sce_actor_spawn((void *)(Scene36_cue0_actor_tbl + 0x14));
        Scene36_area_change(&Area_change_work, 1);
    } else if (((SCENE_WORK *)scene)->cue_time == 1) {
        event = Eve_work_alloc();
        if (event != NULL) {
            event[0] = 1;
            event[2] = 6;
            event[0xF] = 0;
        }
    }
}

void Scene36_area_change(void *unused, s32 room);

/* Cue routine, first frame: shows the player and the slot 0 and 1 actors, moves the slot 0 actor to its next
   mode, frees slots 2 and 3 and asks for area 3 of the stage. */
void Scene36_cue_0_3(SCENE_WORK *scene) {
    u8 *actor0 = scene->actors[0];
    OBJ_WORK *actor1;

    if (scene->cue_time == 0) {
        *(u8 *)&Player_work |= 2;
        actor0[0] |= 2;
        actor0[8]++;
        actor1 = scene->actors[1];
        actor1->flags |= 2;
        Big_actor_free((s32)scene->actors[2]);
        Actor_free((s32)scene->actors[3]);
        scene->actors[2] = 0;
        scene->actors[3] = 0;
        Scene36_area_change(&Area_change_work, 3);
    }
}

/* Cue routine: on its first frame moves the slot 0 actor to its next mode. */
void Scene36_cue_0_4(SCENE_WORK *scene) {
    OBJ_WORK *actor0;

    if (scene->cue_time == 0) {
        actor0 = (void *)scene->actors[0];
        actor0->mode++;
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

extern s32 Scene36_cue_1_0_spawn;

/* Cue routine: spawns a scene actor, then when no screen fade is running sets substep 3 and lets the scene be
   skipped again. Byte 6 is its step. */
void Scene36_cue_1_0(SCENE_WORK *scene) {
    switch (scene->cue_step) {
    case 0:
        Sce_actor_spawn(&Scene36_cue_1_0_spawn);
        scene->cue_step++;
        break;
    case 1:
        if (Screen_fade_state == 0) {
            scene->substep = 3;
            scene->xA &= 0x7F;
        }
        break;
    case 2:
        break;
    }
}

s32 Sce_actor_spawn(void *);
void Scene36_area_change(void *unused, s32 room);
extern s32 Area_change_work;
extern s32 Scene36_cue_1_1_spawn;

/* Cue routine, first frame: hides the slot 1 actor, spawns another scene actor and asks for area 0 of the
   stage. */
void Scene36_cue_1_1(SCENE_WORK *scene) {
    OBJ_WORK *actor1Flags;

    if (scene->cue_time == 0) {
        actor1Flags = scene->actors[1];
        actor1Flags->flags &= 0xFD;
        Sce_actor_spawn(&Scene36_cue_1_1_spawn);
        Scene36_area_change(&Area_change_work, 0);
    }
}

s32 Sce_actor_spawn(void *);
extern s32 Scene36_cue_1_2_spawn;

/* Cue routine: spawns one scene actor on the first frame of the cue. */
void Scene36_cue_1_2(SCENE_WORK *arg0) {
    if (arg0->cue_time == 0) {
        Sce_actor_spawn(&Scene36_cue_1_2_spawn);
    }
}

s32 Sce_actor_spawn(void *);
extern s32 Scene36_cue_1_3_spawn;

/* Cue routine: spawns one scene actor on the first frame of the cue. */
void Scene36_cue_1_3(SCENE_WORK *arg0) {
    if (arg0->cue_time == 0) {
        Sce_actor_spawn(&Scene36_cue_1_3_spawn);
    }
}

/* Does nothing. */
void Scene36_cue_1_4(void) {
}

void Screen_fade_start(s32);
s32 Big_actor_free(s32);
void Scene36_area_change(void *unused, s32 room);

/* Cue routine: on its first frame frees the big actors in slots 2 to 4, places and shows the slot 1 actor
   and asks for area 3 of the stage. 200 frames in, holds off skipping and starts the screen fade to black
   (0xA). */
void Scene36_cue_1_5(SCENE_WORK *scene) {
    OBJ_WORK *actor1;

    if (scene->cue_time == 0) {
        Big_actor_free((s32)scene->actors[2]);
        scene->actors[2] = 0;
        Big_actor_free((s32)scene->actors[3]);
        scene->actors[3] = 0;
        Big_actor_free((s32)scene->actors[4]);
        actor1 = (void *)scene->actors[1];
        scene->actors[4] = 0;
        actor1->y = -0x100;
        actor1->x = 0;
        actor1->z = 0;
        actor1->x_fixed = 0;
        actor1->y_fixed = 0xFF000000;
        actor1->z_fixed = 0;
        actor1->flags = (u8) (actor1->flags | 2);
        Scene36_area_change(&Area_change_work, 3);
    }
    if (scene->cue_time == 0xC8) {
        scene->xA = (u8) (scene->xA | 0x80);
        Screen_fade_start(0xA);
    }
}

/* Asks for area `room` of stage 0x17 with the player kept at the same position and heading, and no screen
   fades. The first argument is not used. */
void Scene36_area_change(void *unused, s32 room) {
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
extern s32 Scene37_face_a_script;
extern s8 Scene37_face_a_pos[];

/* Starts face script `index` on one face track: picks the script and sets the track's picture and position
   to 0. */
void Scene37_face_a_set(s32 index) {
    Scene37_face_a_pos[2] = 0;
    Scene37_face_a_pos[1] = 0;
    Scene37_face_a_pos[0] = 0;
    Scene37_face_a_script = Scene37_face_a_tbl[index];
}

extern s32 Scene37_face_b_tbl[];
extern s32 Scene37_face_b_script;
extern s8 Scene37_face_b_pos[];

/* Starts face script `index` on one face track: picks the script and sets the track's picture and position
   to 0. */
void Scene37_face_b_set(s32 index) {
    Scene37_face_b_pos[2] = 0;
    Scene37_face_b_pos[1] = 0;
    Scene37_face_b_pos[0] = 0;
    Scene37_face_b_script = Scene37_face_b_tbl[index];
}

#include "stage_face_pair_b.h"
/* Steps the two face tracks one entry along their scripts (0x7E holds, 0x7F starts over) and writes their
   picture numbers to the player's bytes 0x168 and 0x169. */
void Scene37_face_step(void) {
    u8 *player = (u8 *) &Player_work;
    FacePairB *face = (FacePairB *) &Scene37_face_a_pos;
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

void SetDrawMode(void *, s32, s32, s32, s32);

/* Draws a full-screen tile that is subtracted from the picture and flickers. On most frames it takes
   nothing from red, so the screen turns dark red; every 4th frame (every 8th while bit 4 of the frame
   counter is set) it darkens all three colours alike. */
s32 Scene37_flicker_draw() {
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
extern s32 Scene37_cue_0_1_spawn;
extern Vec_80119BDC Scene37_cue_0_1_emit_tbl[];
s32 Scene37_flicker_draw();

/* Cue routine: at first asks for area 0, hides the slot 0 actor and moves it to its next mode, and spawns
   another; next frame starts three effect emitters; at frames 21 and 31 moves the slot 1 actor to its next
   mode. Draws the flicker each frame. */
void Scene37_cue_0_1(SCENE_WORK *scene) {
    switch (scene->cue_time) {
    case 0:
        Scene37_area_change(0);
        *scene->actors[0] &= 0xFD;
        ((OBJ_WORK *)scene->actors[0])->mode++;
        Sce_actor_spawn(&Scene37_cue_0_1_spawn);
        Obj_work_flag_change(0x60, 0x80);
        break;
    case 1:
        Effect00_emitter_spawn((void *)&Scene37_cue_0_1_emit_tbl[0], 4, 1, 0x14, -3, 0);
        Effect00_emitter_spawn((void *)&Scene37_cue_0_1_emit_tbl[1], 5, 2, 0x14, -4, 0);
        Effect00_emitter_spawn((void *)&Scene37_cue_0_1_emit_tbl[2], 0xA, 3, 0x14, -6, 0);
        break;
    case 0x15:
    case 0x1F:
        ((OBJ_WORK *)scene->actors[1])->mode++;
        break;
    }
    Scene37_flicker_draw();
}

/* Cue routine: frees the slot 1 big actor and spawns the next scene actor, then on the second frame starts
   two effect emitters. Draws the flicker each frame. */
void Scene37_cue_0_2(SCENE_WORK *scene) {
    extern u8 Scene37_cue_0_2_actor[];
    extern u8 Scene37_cue_0_2_emit_tbl[];

    switch (scene->cue_time) {
    case 0:
        Big_actor_free((s32)scene->actors[1]);
        ((void (*)(void *))Sce_actor_spawn)(Scene37_cue_0_2_actor);
        Obj_work_flag_change(0x60, 0x80);
        break;
    case 1:
        ((void (*)(void *, s32, s32, s32, s32, s32))Effect00_emitter_spawn)(Scene37_cue_0_2_emit_tbl, 0xA, 3, 0x14, -5, 0);
        ((void (*)(void *, s32, s32, s32, s32, s32))Effect00_emitter_spawn)(Scene37_cue_0_2_emit_tbl + 8, 5, 1, 0x14, -6, 0);
        break;
    case 2:
        break;
    }
    Scene37_flicker_draw();
}

void Obj_work_flag_change(s32, s32);
s32 Sce_actor_spawn(void *);
s32 Big_actor_free(s32);
s32 Effect00_emitter_spawn(s32 *, s32, s32, s32, s32, s32);
s32 Scene37_flicker_draw();
extern s32 Scene37_cue_0_3_spawn;
extern s32 Scene37_cue_0_3_emit_pos;

/* Cue routine: frees the slot 2 big actor and spawns the next scene actor, starts an effect emitter on the
   second frame and moves the slot 3 actor on at frame 20. Draws the flicker each frame. */
void Scene37_cue_0_3(SCENE_WORK *scene) {
    s32 time;
    OBJ_WORK *actor3;

    time = scene->cue_time;
    switch (time) {                              /* irregular */
    case 0:
        Big_actor_free((s32)scene->actors[2]);
        Sce_actor_spawn(&Scene37_cue_0_3_spawn);
        Obj_work_flag_change(0x60, 0x80);
        break;
    case 1:
        Effect00_emitter_spawn(&Scene37_cue_0_3_emit_pos, 0xA, 3, 0x14, -5, 0);
        break;
    case 20:
        actor3 = (void *)scene->actors[3];
        actor3->mode++;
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
    extern u8 Scene37_cue_0_4_actor_tbl[];
    void Sce_cue_next();
    SCENE_WORK *scene = work;

    switch (scene->cue_step) {
    case 0:
        Big_actor_free((s32)scene->actors[3]);
        Scene37_area_change(3);
        *scene->actors[0] |= 2;
        ((OBJ_WORK *)scene->actors[0])->mode++;
        Obj_work_flag_change(0x60, 0x80);
        scene->cue_step++;
        break;
    case 1:
        if (scene->cue_time == 0xAA) {
            Scene37_flags |= 0x80;
            Screen_fade_start(0xF);
            scene->cue_step++;
        }
        break;
    case 2:
        if (Screen_fade_state == 0) {
            Big_actor_free((s32)scene->actors[0]);
            scene->xA = 0x1E;
            scene->cue_step++;
        }
        break;
    case 3:
        if (scene->xA != 0) {
            scene->xA--;
        } else {
            Sce_actor_spawn((void *)Scene37_cue_0_4_actor_tbl);
            Sce_actor_spawn((void *)(Scene37_cue_0_4_actor_tbl + 0x14));
            Screen_fade_start(7);
            scene->cue_step = 0;
            Sce_cue_next();
        }
        break;
    }
}

/* Cue routine: places the player with the right-hand weapon number set to 0, starts both face tracks, one
   effect of kind 0x12 and nine of kind 0x16. After the fade lets the scene be skipped again. Steps the
   player's face each frame. */
void Scene37_cue_0_5(SCENE_WORK *scene) {
    extern s32 Scene37_flags;
    extern s16 Screen_fade_state;
    extern s8 Player_mode, Player_action, Player_airborne, Player_on_carrier;
    extern u8 Player_status_flag;
    extern s32 Player_carrier;
    extern u8 Player_weapon_right_no;
    extern s32 Player_place_x_fixed, Player_place_y_fixed, Player_place_z_fixed;
    extern s16 Player_place_x, Player_place_y, Player_place_z, Player_place_rot_x, Player_place_heading, Player_place_rot_z;
    extern u8 Player_place_anim;
    extern s32 Player_work;
    u8 *Effect_alloc(void);
    void Scene37_face_a_set(s32);
    void Scene37_face_b_set(s32);
    void Scene37_face_step(void);
    EFFECT_WORK *effect;
    s32 i;

    switch (scene->cue_step) {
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
        Player_on_carrier = i;
        Player_airborne = 0;
        *(u8 *)&Player_work |= 3;
        Player_status_flag |= 0x10;
        Player_carrier = *(s32 *)&scene->actors[1];
        Player_weapon_right_no = 0;
        Scene37_face_a_set(0);
        Scene37_face_b_set(0);
        effect = Effect_alloc();
        if (effect != 0) {
            effect->flags = i;
            effect->kind = 0x12;
        }
        for (i = 0; i < 9; i++) {
            effect = Effect_alloc();
            if (effect != 0) {
                effect->flags = 1;
                effect->kind = 0x16;
                effect->xC = i;
            }
        }
        scene->cue_step++;
        break;
    case 1:
        if (Screen_fade_state == 0) {
            Scene37_flags &= ~0x80;
            scene->cue_step++;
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
void Scene37_cue_0_6(SCENE_WORK *scene) {
    switch (scene->cue_time) {
    case 0:
        ((OBJ_WORK *)scene->actors[1])->mode++;
        ((OBJ_WORK *)scene->actors[2])->mode++;
        break;
    case 0xA:
        ((void (*)(s32))Scene37_face_a_set)(3);
        break;
    case 0x1E:
        ((OBJ_WORK *)scene->actors[2])->mode++;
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
extern s32 Scene37_cue_start_spawn, Scene37_intro_camera_script, Scene37_intro_cue_tbl;

/* Step 0 of the scene (byte 4): hides the player, saves the right-hand weapon number and sets it to 0,
   frees the live actors, big actors, shots and effects, sets up the lead-in camera and one scene actor.
   Takes the player's control, fades in from black, then starts a streamed sound and goes to the next step.
   */
void Scene37_cue_start(SCENE_WORK *scene) {
    u8 *player = (u8 *)&Player_work;

    switch (scene->substep) {
    case 0:
        ((PLAYER_WORK *)player)->flags &= 0xFD;
        Scene37_weapon_right_saved = Player_weapon_right_no;
        Player_weapon_right_no = 0;
        Obj_work_flag_change(0x7E, 0x80);
        Sce_camera_start(0, 0, 0);
        Sce_camera_script = &Scene37_intro_camera_script;
        scene->cue = &Scene37_intro_cue_tbl;
        scene->timer = 0;
        Sce_actor_spawn(&Scene37_cue_start_spawn);
        scene->substep++;
        break;
    case 1:
        if (Pl_control_take_try(player) != 0) {
            Screen_fade_start(1);
            scene->substep++;
        }
        break;
    case 2:
        if (Screen_fade_state == 0) {
            Scene37_flags = 0;
            Cd_xa_play(0x20010005);
            scene->substep = 0;
            scene->cue_step = 0;
            scene->x7 = 0;
            scene->step++;
        }
        break;
    }
    Sce_camera_move();
    Sce_cue_update();
}

s32 Cd_reading_check();
s32 Sce_skip_check();
void Sce_camera_move();
void Sce_cue_update();
void Sce_cue_reset();
extern void *Sce_camera_script;
extern s32 Scene37_camera_script;
extern s32 Scene37_cue_tbl;
extern s32 Scene37_flags;

/* Step 1 of the scene: once the drive reports reading, loads the camera script and cue list, then runs the
   current cue's routine each frame. A skip (unless held off) or the end of the cue list goes to the next
   step. */
void Scene37_cue_run(SCENE_WORK *scene) {
    u8 substep;

    substep = scene->substep;
    switch (substep) {                              /* irregular */
    case 0:
        Sce_camera_move();
        if (Cd_reading_check() != 0) {
            Sce_cue_reset();
            Sce_camera_script = &Scene37_camera_script;
            scene->cue = &Scene37_cue_tbl;
            scene->substep++;
        }
        break;
    case 1:
        if (scene->shot != 0xFF) {
            if ((Sce_skip_check() != 0) && !(Scene37_flags & 0x80)) {
                Scene37_flags = (s32) substep;
                scene->substep = 0U;
                scene->step++;
            }
            ((SCENE_CUE *)scene->cue)->run(scene);
        } else {
            scene->substep = 0U;
            scene->step++;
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
void Scene37_end(SCENE_WORK *scene) {
    switch (scene->substep) {
    case 0:
        Cd_xa_control(0, 1, 0);
        scene->substep++;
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
        scene->substep++;
        break;
    case 2:
        if (((Request_8011A574 *)&Area_change_state)->mode == 2) {
            Draw_scale_1();
            Pl_control_return(&Player_work);
            Player_face_a = 0;
            Player_face_b = 0;
            Camera_mode = 1;
            *(u8 *)&Player_work |= 3;
            Player_weapon_right_no = Scene37_weapon_right_saved;
            Camera_reset();
            ((Request_8011A574 *)&Area_change_state)->mode++;
            Sce_phase_advance();
            Sce_flag_on(0x2A);
            scene->active = 0;
        }
        break;
    }
}

/* Scene 0x37: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene37_main(SCENE_WORK *scene) {
    Scene37_step_tbl[scene->step](scene);
}
