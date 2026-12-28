#include "common.h"
#include "rock_neo/actor_kinds.h"
#include "rock_neo/big_actor_kinds.h"
#include "rock_neo/effect_kinds.h"
#include "rock_neo/obj_work.h"
#include "rock_neo/part_kinds.h"
#include "rock_neo/player_work.h"
#include "rock_neo/scene_work.h"
#include "rock_neo/shot_kinds.h"
#include "rock_neo/small_obj_kinds.h"
#include "stage_actor_update.h"
#include "stage_thrown_object.h"
#include "stage_projectile.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*Scene17_step_tbl[])(u8 *);
extern void (*Actor37_act_stand_attack_step_tbl[])(u8 *);
extern void (*Actor3D_mode_tbl[])(u8 *);
extern void (*Actor3D_attack_step_tbl[])(u8 *);
extern void (*Actor43_hurt_act_tbl[])(u8 *);
extern void (*Shot09_mode_tbl[])(u8 *);
extern void (*Shot13_mode_tbl[])(u8 *);
extern void (*Effect0F_mode_tbl[])(u8 *);
extern void (*Eve_work00_scroll_mode_tbl[])(u8 *);
extern void (*Eve_work02_mode_tbl[])(u8 *);
extern void (*Eve_work0E_mode_tbl[])(u8 *);
extern void (*Small_obj00_mode_tbl[])(u8 *);

extern u8 Stage_actor_tbl[];
extern u8 Stage_big_actor_tbl[];
extern u8 Stage_shot_tbl[];
extern u8 Stage_effect_tbl[];
extern u8 Stage_eve_work_tbl[];
extern u8 Stage_small_obj_tbl[];

/* Stores this stage's six kind tables (actor, big actor, shot, effect, event work, small object) in
   the scratchpad, where the object loops read them. */
void Stage_tables_set(void) {
    *(u8 **)0x1F800058 = Stage_actor_tbl;
    *(u8 **)0x1F80005C = Stage_big_actor_tbl;
    *(u8 **)0x1F800060 = Stage_shot_tbl;
    *(u8 **)0x1F800064 = Stage_effect_tbl;
    *(u8 **)0x1F800068 = Stage_eve_work_tbl;
    *(u8 **)0x1F80006C = Stage_small_obj_tbl;
}

#include "stage_area_page_80100398.h"
extern s8 Game_area_no;
extern s8 Game_story_phase;
extern u8 Player_work[];
s32 Sce_flag_test(s32);
void St09_area_step_reset(void);
extern AreaPage80100398 Map_area_grids[];
extern s8 Area_change_pos_from_list;
extern u8 St09_area0_exit_stage;
extern u8 St09_area1_exit_stage;
extern u8 St09_area2_exit_area;
extern s32 Stage_area_map_tbl[];
extern s32 Stage_obj_list_tbl[];
extern s32 Stage_exit_tbl[];
extern u8 St09_area_light_tbl[][40];
extern u8 St09_area_block_look_tbl[][8];
extern s32 St09_area_block_look_index_tbl[];
void Obj_list_create(s32, s32);
void Area_look_load(u8 *, u8 *);
void Area_map_set(s32);

/* Loads the picture, palette and tables for the current area. */
typedef struct { u8 u0, v0, u1, v1; s16 w, h; s32 data, clut; } Scratch80100398;
#define SP ((Scratch80100398 *)0x1F800040)
/* Sets up the area being entered: puts its map bounds in the scratchpad, patches where
 * the first exit leads (the stage for areas 0 and 1, by story phase; the area for area 2,
 * by two story flags), gives the main program the area's exit list, creates the placed
 * objects, loads the block looks, sets the picture for the on-screen map, then runs the
 * last part of the set-up. */
void Stage_area_enter(void) {
    PLAYER_WORK *player;
    AreaByte80100398 *area_no;
    u8 width, depth, min_x, min_z;

    SP->w = width = Map_area_grids[Game_area_no].w;
    SP->h = depth = Map_area_grids[Game_area_no].h;
    SP->u0 = min_x = Map_area_grids[Game_area_no].x;
    min_z = Map_area_grids[Game_area_no].y;
    SP->u1 = width + min_x;
    SP->v0 = min_z;
    SP->v1 = depth + min_z;
    SP->data = Map_area_grids[Game_area_no].data;
    SP->clut = 0x8015C000;
    player = Player_work;
    switch (Game_area_no) {
    case 0:
        if (Game_story_phase >= 7) {
            St09_area0_exit_stage = 0x1B;
        } else {
            St09_area0_exit_stage = 3;
        }
        break;
    case 1:
        if (Game_story_phase >= 7) {
            St09_area1_exit_stage = 0x1B;
        } else {
            St09_area1_exit_stage = 3;
        }
        break;
    case 2:
        if (Sce_flag_test(6) != 0 && Sce_flag_test(0x2C) == 0) {
            St09_area2_exit_area = 1;
        } else {
            St09_area2_exit_area = 0;
        }
        break;
    }
    area_no = (AreaByte80100398 *)&Game_area_no;
    player->weapon_mode = 1;
    *(s32 *)0x1F800050 = Stage_exit_tbl[area_no->number];
    Obj_list_create(Stage_obj_list_tbl[area_no->number], Area_change_pos_from_list);
    Area_look_load(St09_area_block_look_tbl[St09_area_block_look_index_tbl[area_no->number]], St09_area_light_tbl[area_no->number]);
    Area_map_set(Stage_area_map_tbl[area_no->number]);
    St09_area_step_reset();
}
#undef SP

void Sce_flag_on(s32);
extern s32 Sce_area_step;

/* Last part of the area set-up: sets story flag 0x16 (code of stage 3 tests it
 * and stage 4 clears it) and puts the area routine back at step 0. */
void St09_area_step_reset(void) {
    Sce_flag_on(0x16);
    Sce_area_step = 0;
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

extern s8 Scene_step;
void Scene17_actor_spawn();
void Sce_event_start(s32);

/* Area routine of area 0 in story phase 0; byte 4 of the area work is its step.
 * Unless story flag 0xC is set it spawns the actor for scene 0x17, then starts that
 * scene once flag 0x60C is set. Flag 0x7B0 starts scene 0 instead. */
void St09_area0_run(SCE_AREA_WORK *work) {
    if (Sce_flag_test(0x7B0) != 0) {
        Sce_event_start(0);
        return;
    }
    switch (work->step) {
    case 0:
        if (Sce_flag_test(0xC) != 0) {
            work->step = 0xFF;
        } else {
            Scene17_actor_spawn(0);
            work->step = 1;
        }
        break;
    case 1:
        if (Sce_flag_test(0x60C) != 0) {
            Sce_event_start(0x17);
            Scene_step = 0;
            work->step = 0xFF;
        }
        break;
    case 2:
        break;
    }
}

s32 Sce_flag_test(s32);
void Sce_event_start(s32);

/* Area routine of an area with nothing of its own: starts scene 0 while story flag
 * 0x7B0 is set, which the exit code does when a flagged exit is taken. */
void Sce_exit_scene_try(void) {
    if (Sce_flag_test(0x7B0) != 0) {
        Sce_event_start(0);
    }
}

/* Scene 0x17: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene17_main(SCENE_WORK *scene) {
    Scene17_step_tbl[scene->step](scene);
}

#include "stage_event_skip_80100788.h"

/* Step 0 of scene 0x17; byte 6 of the scene work counts its parts. Takes the camera,
 * places the player, sets the scene actor acting and turns the player to it; flag
 * 0xC ends the scene. While it plays the skip button can end it, which frees the
 * scene actors, sets that flag and puts the player where the scene leaves them. */
void Scene17_step0(void *work) {
    extern s8 Camera_mode;
    extern void *Sce_camera_script;
    extern EventStep_80100788 Scene17_cue_tbl[];
    extern u8 Scene17_camera_script[];
    extern u8 *Sce_actor_set_slot_tbl[];
    extern s32 Pl_control_take_try();
    extern s32 Sce_skip_check();
    extern s32 Vec_turn_step();
    extern void Sce_cue_reset();
    extern void Sce_camera_start();
    extern void Vec_fixed_to_short();
    extern void Pl_control_return();
    extern void Talk_reset();
    extern void Sce_actor_set_remove();
    extern void Sound_effect_off_all();
    extern void Cd_xa_control();
    extern void Obj_work_flag_change();
    extern void MojiTaskKill();
    EventTask_80100788 *scene = work;
    EventPlayer_80100788 *player = (EventPlayer_80100788 *)Player_work;
    EventActor_80100788 *npc = *(EventActor_80100788 **)&Sce_actor_set_slot_tbl;

    switch (scene->step) {
    case 0:
        if (Pl_control_take_try(player)) {
            Sce_cue_reset();
            Sce_camera_start(0, 0, 0);
            Sce_camera_script = Scene17_camera_script;
            scene->script = Scene17_cue_tbl;
            player->routine = 3;
            player->stage = 1;
            player->place[0] = 0x58620000;
            player->place[1] = 0xFDBF0000;
            player->place[2] = 0x1D8B0000;
            player->status |= 0x10;
            Vec_fixed_to_short(player->place, player->cell);
            player->rotY = 0xDD4;
            player->rotX = 0;
            player->rotZ = 0;
            player->motion = 0x30;
            scene->timer = 0x1E;
            scene->step++;
            Obj_work_flag_change(0x3FE, 5);
            npc->flags |= 3;
            npc->state |= 3;
        }
        break;
    case 1:
        if (--scene->timer == 0) {
            scene->timer = 0x24;
            scene->step++;
            npc->routine = 1;
            npc->phase = 0;
        }
        break;
    case 2:
        if (Sce_flag_test(0x60D)) {
            if (scene->timer == 0x24) {
                player->motion = 0xD;
            }
            if (scene->timer != 0 && --scene->timer != 0) {
                player->rotY = (player->rotY + Vec_turn_step(player->pos, npc->pos, player->rotY, 0x20)) & 0xFFF;
            } else {
                player->motion = 0x30;
                scene->step++;
            }
        }
    case 3:
        if (Sce_flag_test(0xC)) {
            Pl_control_return(player);
            scene->active = 0;
            Camera_mode = 1;
            Obj_work_flag_change(0x3FE, 0xA);
            npc->flags |= 3;
            npc->state |= 3;
        }
        break;
    }
    if (scene->step != 0 && scene->step < 3) {
        if (scene->script->kind != 0xFF) {
            scene->script->run(scene);
        }
    }
    if (scene->step != 0 && scene->step < 3) {
        if (Sce_skip_check()) {
            Sce_actor_set_remove();
            MojiTaskKill();
            Talk_reset();
            Cd_xa_control(0, 1, 0);
            Sound_effect_off_all();
            scene->step = 3;
            Sce_flag_on(0xC);
            player->place[0] = 0x58620000;
            player->place[1] = 0xFDBF0000;
            player->place[2] = 0x1D8B0000;
            Vec_fixed_to_short(player->place, player->cell);
            player->rotY = 0x961;
            player->rotX = 0;
            player->rotZ = 0;
            player->motion = 0x30;
        }
    }
}

void Sce_camera_move();
void Sce_cue_update();

/* A cue routine that only keeps the scene going: runs the scene's camera
   script for this frame, then advances the cue clocks. */
void Scene17_cue_0_0(void) {
    Sce_camera_move();
    Sce_cue_update();
}

extern u32 Sce_actor_set_live_bits;
extern u8 *Sce_actor_set_slot_tbl[];
extern u8 *Scene_actors[];
typedef struct { u8 id; u8 pad1[0x13]; } Entry_80100B20;
extern Entry_80100B20 Scene17_actor_entry[];
void Sce_actor_spawn(void *);
/* Set 0 only: spawns the actor of the one scene entry, keeps it as a scene actor
 * that an area change does not carry over, and marks its bit in the slot mask.
 * The old-style parameter form is there for the match. */
void Scene17_actor_spawn(set)
    s8 set;
{
    s16 i;
    s32 slot;
    u8 *actor;

    Sce_actor_set_live_bits = 0;
    if (set == 0) {
        for (i = 0; i < 1; i++) {
            slot = Scene17_actor_entry[i].id;
            Sce_actor_spawn(&Scene17_actor_entry[i]);
            actor = Sce_actor_set_slot_tbl[slot] = Scene_actors[slot];
            actor[6] &= 0xDF;
            Sce_actor_set_live_bits |= 0x80000000 >> slot;
        }
    }
}

extern u32 Sce_actor_set_live_bits;
extern u8 *Sce_actor_set_slot_tbl[];
s32 Obj_class_from_id(u8);
typedef void (*QueuedFn_80103BA0)(u8 *);

/* Removes every actor still marked in the mask: sets mode 2 and runs the object's own routine, for
 * the actor and shot pools. */
void Sce_actor_set_remove(void) {
    s32 i;
    u8 *obj;
    s32 pool_class;

    for (i = 0; Sce_actor_set_live_bits != 0; i++) {
        if (Sce_actor_set_live_bits & (0x80000000 >> i)) {
            obj = Sce_actor_set_slot_tbl[i];
            pool_class = Obj_class_from_id(obj[1]);
            switch (pool_class) {
            case 0x20:
                obj[8] = 2;
                (*(QueuedFn_80103BA0 ***)0x1F800058)[obj[2]][obj[4]](obj);
                break;
            case 0x60:
                obj[8] = 2;
                (*(QueuedFn_80103BA0 **)0x1F800060)[obj[2]](obj);
                break;
            }
            Sce_actor_set_live_bits &= ~(0x80000000 >> i);
        }
    }
}

/* If the actor spawned into this slot by an actor set is still marked, writes mode 2
 * to it, runs its routine once so it is removed, and unmarks the slot. An object of the
 * shot pool is looked up in the actor kind table too, which would be the wrong table. */
void Sce_actor_set_remove_one(s8 slot) {
    u8 *actor;
    s32 kind;

    if (Sce_actor_set_live_bits & (0x80000000U >> slot)) {
        actor = Sce_actor_set_slot_tbl[slot];
        kind = Obj_class_from_id(actor[1]);
        if (kind == 0x20 || kind == 0x60) {
            actor[8] = 2;
            (*(void (****)(u8 *))0x1F800058)[actor[2]][actor[4]](actor);
        }
        Sce_actor_set_live_bits &= ~(0x80000000U >> slot);
    }
}

void Obj_move_by_heading(void *, s32, s32, s32);
void Obj_model_build_yaw();
void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
s32 rand(void);
extern s32 Actor02_saved_pos[];
extern s32 Actor02_saved_fixed[];
s32 Obj_anim_set_pose();
s32 Obj_anim_step_pose();

typedef struct { s16 x, y, z, pad; } Vec16_80100DF4;
typedef struct { s32 x, y, z, pad; } Vec32_80100DF4;

typedef struct {
    u8 pad0[0x1C];
    u16 x, y, z;
} Part_80100DF4;

typedef struct {
    u16 flags;
    s16 random;
    u8 pad4[4];
    u16 color;
    u8 padA[2];
    Vec16_80100DF4 spot;
    s32 shade;
    u8 pad18[0x3C - 0x18];
    u16 turn;
    u8 pad3E[0x44 - 0x3E];
    Part_80100DF4 *parts[2];
    s32 index;
} Work_80100DF4;

typedef struct {
    u8 flags;
    u8 layer;
    u8 pad2[6];
    u8 routine;
    u8 pad9[0x14 - 9];
    Vec16_80100DF4 pos;
    Vec32_80100DF4 fixed;
    Vec16_80100DF4 prevPos;
    Vec32_80100DF4 prevFixed;
    u8 pad44[0x10];
    Vec16_80100DF4 rot;
    Vec16_80100DF4 prevRot;
    u16 savedAngle;
    u8 pad66[0xAC - 0x66];
    u8 action;
    u8 prevAction;
    u8 padAE[0x15E - 0xAE];
    s16 tint;
    u8 pad160[0x180 - 0x160];
    Vec16_80100DF4 center;
    u8 pad188[8];
    Vec16_80100DF4 joint;
    u8 pad198[0x328 - 0x198];
    Work_80100DF4 work;
} Actor_80100DF4;

#define actor ((Actor_80100DF4 *)arg)
/* Entry of this actor, once a frame: keeps the last position and angles, runs
   the mode routine, sets or steps the animation and builds the model with the
   extra turn of the work record. Places its two effects to either side of a
   joint and, while bit 2 of the work flags is set, adds a hit sphere whose
   result lands in the hit record. */
void Actor02_main(void *arg) {
    extern void (*Actor02_mode_tbl[])();
    extern s16 Actor02_part_side_tbl[];
    Work_80100DF4 *work;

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
        *(Vec16_80100DF4 *)&Actor02_saved_pos = actor->pos;
        *(Vec32_80100DF4 *)&Actor02_saved_fixed = actor->fixed;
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
        actor->pos = *(Vec16_80100DF4 *)&Actor02_saved_pos;
        actor->fixed = *(Vec32_80100DF4 *)&Actor02_saved_fixed;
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

u8 *Obj_work_get(s32);
void Sight_probe_init(u8 *, s32, s32);
void Obj_model_set(u8 *, s32);
extern u8 **Actor_param_tbl;
extern u8 Actor02_body_box[];

/* Init mode: model, the box for the map test, sight probe and life (from the kind's
   parameter row).
   Looks up the object named by byte 0xD (the owner) and takes that object's two
   parts (its bytes 0xD and 0xE). Starts in play mode with action 0. */
void Actor02_init(ACTOR02_WORK *actor) {
    u8 value;
    u8 index;
    u8 **table;

    actor->pitch = 0;
    actor->roll = 0;
    *(s32 *)&actor->scratch_half = 0;
    *(s32 *)&actor->speed_x = 0;
    *(s32 *)&actor->speed_z = 0;
    actor->flags |= 2;
    Obj_model_set(actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x200;
    index = actor->kind;
    *(s16 *)&actor->state.work_flags = 0x26;
    *(s32 *)&actor->state.action_timer = 0;
    *(s32 *)&actor->state.contact_attack = 0;
    table = Actor_param_tbl;
    actor->state.hit_word = 0;
    actor->state.unk_340 = 0;
    Sight_probe_init(&actor->state.sight_probe, table[index][0xF], -0x60);
    actor->state.unk_35C = 0;
    actor->state.unk_35E = 0;
    actor->state.unk_364 = 0;
    actor->state.death_fuse = 4;
    actor->state.owner = Obj_work_get(actor->owner_id);
    actor->state.part_first = Obj_work_get((s8)((ACTOR0E_WORK *)actor->state.owner)->turret_effect_first_id);
    actor->state.part_second = Obj_work_get((s8)((ACTOR0E_WORK *)actor->state.owner)->turret_effect_second_id);
    value = Actor_param_tbl[actor->kind][8];
    actor->body_box = Actor02_body_box;
    actor->examine_box = 0;
    actor->mode = 1;
    actor->act = 0;
    *(s16 *)&actor->step = 0;
    actor->life = value << 4;
    actor->life_max = value << 4;
    actor->life_before = value << 4;
    Obj_anim_set(actor, 0, 0);
    actor->color = 0x4210;
}

extern s32 Player_pos;
s32 Sound_call2();
TrailEffect * Effect_alloc();
void Actor_free();
void Effect_free(void *work);
s16 Vec_turn_step(void *, void *, s16, s32);
void Obj_drops_row_spawn(void *, void *, s32);
s32 Actor02_damage_take(ACTOR02_WORK *actor);
s32 Sight_probe_check_heading();

typedef struct {
    s16 x, y, z, w;
} Vec_801012B4;

typedef struct {
    u8 kind;
    u8 pad1;
    u8 size;
    u8 look;
    u8 pad4[0xB];
    u8 flags;
    u8 pad10[0x28];
    Vec_801012B4 pos;
} Object_801012B4;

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
    Object_801012B4 *base;
    void *partA;
    void *partB;
    u8 pad4C[4];
    Object_801012B4 *effect;
} Work_801012B4;

typedef struct {
    u8 pad0[9];
    u8 routine;
    s16 stage;
    u8 padC[8];
    Vec_801012B4 pos;
    u8 pad1C[0x56 - 0x1C];
    s16 angle;
    u8 pad58[0x64 - 0x58];
    s16 turnStep;
    u8 pad66[0x180 - 0x66];
    Vec_801012B4 centre;
    u8 pad188[0x328 - 0x188];
    Work_801012B4 work;
} Actor_801012B4;

/* Play mode: tests whether the player is seen, takes damage, turns the extra
   yaw toward the player (kept within 0x500 either side), runs the action and
   picks the next one when it reports done. When the death fuse of a killed actor
   runs out: explosion, drops, both parts freed, bit 1 of the owner's flags set. */
void Actor02_play(Actor_801012B4 *actor) {
    extern void (*Actor02_act_tbl[])();
    Work_801012B4 *work = &actor->work;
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

void Actor_free();

/* Free mode: frees the actor and its two effect parts. */
void Actor02_free(ACTOR02_WORK *actor) {
    Actor_free();
    Effect_free((void *)actor->state.part_first);
    Effect_free((void *)actor->state.part_second);
}

/* Waits 30 frames with animation 0, then reports done. */
void Actor02_act_wait(ACTOR02_WORK *actor) {
    u16 *state = (u16 *)(&actor->state.work_flags);

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 0;
        actor->state.action_timer = 0x1E;
        actor->state.contact_attack = 0;
    case 1:
        if (--*(s16 *)&state[2] < 0) {
            state[0] |= 1;
        }
        break;
    }
}

s32 Obj_ground_height_get(u8 *);
s32 Sound_call2();
void Vec_move_by_heading(void *, void *, s16, s32, s32, s32);
s8 *Shot_alloc();
s16 Vec_turn_step(void *, void *, s16, s32);
s32 Vec_facing_check_fixed(void *, s32, s32, void *, s32, s32);
s32 Obj_map_collide();
s32 Actor02_jump_turn_pick();

typedef struct { s16 x, y, z, pad; } Vec16_801017F0;
typedef struct { s32 x, y, z, pad; } Fine_801017F0;

typedef struct {
    u8 active;
    u8 pad1;
    u8 kind, variant;
    u8 pad4[5];
    u8 state;
    u8 padA[5];
    u8 events;
    u8 pad10[4];
    Vec16_801017F0 pos;
    Fine_801017F0 fine;
    u8 pad2C[0x2A];
    s16 angle;
    u8 pad58[0xC];
    s16 turn;
} Body_801017F0;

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
    Body_801017F0 *parts[3];
    u8 pad4C[8];
    Body_801017F0 *shot;
    Body_801017F0 *target;
    s32 touch;
} Work_801017F0;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[5];
    u8 stage, step, count;
    u8 padC[8];
    Vec16_801017F0 pos;
    Fine_801017F0 fine;
    Vec16_801017F0 oldPos;
    Fine_801017F0 oldFine;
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
    Work_801017F0 work;
} Actor_801017F0;

/* Walks toward the player. Goes to another action when the floor height jumps,
   when it touches a wall or when the player is close. Variant 0 also turns to the
   player when a long timer ends, and may start the side jump with a shot when
   the two face each other. Variant 1 fires a shot (kind 9) while walking. */
void Actor02_act_chase(void *arg) {
    Actor_801017F0 *actor = arg;
    Work_801017F0 *work = &actor->work;
    s32 y;

    work->target = (Body_801017F0 *)&Player_work;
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
            work->shot = ((Body_801017F0 *(*)(void))Shot_alloc)();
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
void Actor02_act_run(ACTOR02_WORK *actor) {
    ACTOR02_STATE *state = &actor->state;
    s16 height;

    actor->state.target = Player_work;
    if ((s32)actor->state.hit_word & 0x2000000) {
        actor->state.contact_attack = 0;
    }
    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 2;
        actor->state.contact_attack = Actor_param_tbl[actor->kind][0xA];
    case 1:
        if (actor->anim_mark == 2) {
            Sound_call2(0xB6, &actor->x);
        }
        if (!(state->work_flags & 0x100)) {
            state->work_flags |= 1;
            break;
        }
        Obj_move_by_heading(actor, 0x200, 0, 0);
        state->map_hit = Obj_map_collide((UpdateActor *)actor);
        height = Obj_ground_height_get(actor);
        actor->y = height;
        actor->y_fixed = height << 16;
        if (HEIGHT_GAP(actor->y - actor->prev_y) > 0x20) {
            actor->act = 0xA;
            *(s16 *)&actor->step = 0;
            actor->y = (u16)actor->prev_y;
            actor->y_fixed = actor->prev_y_fixed;
        } else if ((state->map_hit & 0xF00) || ((s32)state->hit_word & 0x2000000)) {
            *(EffectVecS *)&actor->x = *(EffectVecS *)&actor->prev_x;
            *(EffectVecL *)&actor->x_fixed = *(EffectVecL *)&actor->prev_x_fixed;
            actor->act = 0xB;
            *(s16 *)&actor->step = 0;
        } else if (actor->player_dist > 0x480000) {
            PLAYER_WORK *target = state->target;

            if (Vec_facing_away_check_fixed(&target->x_fixed, target->heading, 0x800, &actor->x_fixed,
                              actor->heading, 0x400)) {
                actor->act = 0xD;
                *(s16 *)&actor->step = 0;
                if (actor->anim_mark == 1) {
                    state->work_flags |= 8;
                } else {
                    state->work_flags &= 0xFFF7;
                }
            }
        }
        break;
    }
}

/* Holds animation 0 and never reports done; only damage (or a change from
   outside) ends it. */
void Actor02_act_hold(ACTOR02_WORK *actor) {
    if (actor->step == 0) {
        actor->step = 1U;
        actor->anim_no = 0;
        actor->state.contact_attack = 0;
    }
}

s16 Vec_turn_step(void *, void *, s16, s32);

/* Turns toward the player over a few frames with animation 5. Also sets bit 0 of
   the owner's flags and puts the owner's two parts back to action 0. */
void Actor02_act_turn(ACTOR02_WORK *actor) {
    ACTOR02_STATE *st = &actor->state;
    s32 speed;

    actor->state.target = Player_work;
    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 5;
        actor->turn_speed = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->x, actor->state.target + 0x14, actor->heading, 0x800) >> 2;
        actor->state.action_timer = 4;
        actor->state.contact_attack = 0;
        (actor->state.owner)[0xF] |= 1;
        (actor->state.part_first)[9] = 0;
        (actor->state.part_second)[9] = 0;
    case 1:
        if (--st->action_timer < 0) {
            st->work_flags |= 1;
        }
        speed = actor->turn_speed;
        actor->heading = ((u16)actor->heading + Vec_turn_step(&actor->x, (void *)(st->target + 0x14), actor->heading, speed < 0 ? -speed : speed)) & 0xFFF;
        break;
    }
}

/* Turns 0x80 a frame for 16 frames (half a turn), then reports done. */
void Actor02_act_turn_half(ACTOR02_WORK *actor) {
    u16 *state = (u16 *)(&actor->state.work_flags);

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 5;
        actor->state.action_timer = 0x10;
        actor->state.contact_attack = 0;
    case 1:
        actor->heading = ((u16)actor->heading + 0x80) & 0xFFF;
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
void Actor02_act_rise_back(ACTOR02_WORK *arg) {
    ACTOR02_WORK *actor = arg;
    ACTOR02_STATE *work = &actor->state;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 0x1C;
        work->action_timer = 7;
        work->contact_attack = 0;
    case 1:
        if (--work->action_timer < 0) {
            actor->step = 2;
            work->action_timer = 6;
        } else {
            break;
        }
    case 2:
        if (--work->action_timer < 0) {
            actor->step = 3;
            work->action_timer = 0xA;
        } else {
            break;
        }
    case 3:
        if (--work->action_timer < 0) {
            actor->step = 4;
            work->action_timer = 7;
        } else {
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0xF0, 0, 0);
            ((s32 (*)(void *))Obj_map_collide)(actor);
            actor->y_fixed = (actor->y = ((s32 (*)(void *))Obj_ground_height_get)(actor)) << 16;
            if (actor->y - actor->prev_y >= 0
                    ? actor->y - actor->prev_y > 0x20
                    : actor->prev_y - actor->y > 0x20) {
                actor->act = 0xA;
                *(s16 *)&actor->step = 0;
                actor->y = (u16)actor->prev_y;
                actor->y_fixed = actor->prev_y_fixed;
            }
            break;
        }
    case 4:
        if (--work->action_timer < 0) {
            work->work_flags |= 0x21;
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
void Actor02_act_back_off(ACTOR02_WORK *actor) {
    Work1029F0 *work = (Work1029F0 *)(&actor->state.work_flags);

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 0x13;
        actor->state.action_timer = 0xD;
        actor->state.contact_attack = 0;
    case 1:
        if ((s16)--work->timer < 0) {
            actor->step = 2;
            actor->anim_no = 0;
            work->timer = 6;
        } else {
            Obj_move_by_heading(actor, -0xF0, 0, 0);
            Obj_map_collide((UpdateActor *)actor);
            actor->y_fixed = (actor->y = Obj_ground_height_get(actor)) << 16;
            if (actor->y - actor->prev_y >= 0
                    ? actor->y - actor->prev_y > 0x20
                    : actor->prev_y - actor->y > 0x20) {
                actor->act = 0xA;
                *(s16 *)&actor->step = 0;
                actor->y = (u16)actor->prev_y;
                actor->y_fixed = actor->prev_y_fixed;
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
void Actor02_act_run_stop(ACTOR02_WORK *actor) {
    ACTOR02_STATE *state = &actor->state;
    s16 height;
    s32 turn;

    actor->state.target = Player_work;
    switch (actor->step) {
    case 0:
        actor->step = 1;
        if (actor->state.work_flags & 8) {
            actor->anim_no = 0x1B;
        } else {
            actor->anim_no = 0x17;
        }
        state->action_timer = 6;
        state->contact_attack = 0;
    case 1:
        if ((s16)--state->action_timer < 0) {
            actor->step = 2;
            state->action_timer = 4;
        } else {
            Obj_move_by_heading(actor, 0x180, 0, 0);
            state->map_hit = Obj_map_collide((UpdateActor *)actor);
            height = Obj_ground_height_get(actor);
            actor->y = height;
            actor->y_fixed = height << 16;
            if ((actor->y - actor->prev_y < 0
                     ? actor->prev_y - actor->y
                     : actor->y - actor->prev_y) > 0x20) {
                actor->act = 0xA;
                *(u16 *)&actor->step = 0;
                actor->y = (u16)actor->prev_y;
                actor->y_fixed = actor->prev_y_fixed;
            } else if (state->map_hit & 0xF00) {
                actor->act = 0xB;
                *(u16 *)&actor->step = 0;
            }
            break;
        }
    case 2:
        if ((s16)--state->action_timer >= 0) {
            break;
        }
        actor->step = 3;
        actor->turn_speed =
            ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->x, (void *)(state->target + 0x14), actor->heading, 0x800) / 3;
        state->action_timer = 3;
    case 3:
        if ((s16)--state->action_timer < 0) {
            state->work_flags |= 1;
        }
        actor->heading = ((u16)actor->heading + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->x, (void *)(state->target + 0x14), actor->heading, actor->turn_speed < 0 ? -actor->turn_speed : actor->turn_speed)) & 0xFFF;
        break;
    }
}

extern u8 Actor02_jump_turn_weight_tbl[];

/* Picks how the side jump goes: draws a number 0 to 15 from the frame's random
   value against a table of weights and returns the row reached. The caller's
   case 0 turns a quarter round after the jump, case 1 does not. */
s32 Actor02_jump_turn_pick(ACTOR02_WORK *actor) {
    ACTOR02_STATE *sub = &actor->state;
    u8 *times = Actor02_jump_turn_weight_tbl;

    actor->scratch_half = 0;
    actor->state.scratch_word = 0;
    for (; sub->scratch_word < 2; (sub->scratch_word)++) {
        actor->scratch_half += *(u8 *) (sub->scratch_word + (s32) times);
        if ((sub->random & 0xF) < (s16)actor->scratch_half) {
            break;
        }
    }
    return sub->scratch_word;
}

/* Takes the damage waiting in the hit record. Life gone starts the death fuse.
   While the actor can be staggered, damage adds up (one point wears off a frame
   in play mode); at the parameter row's limit, or on a strong hit, it goes to
   action 6 or 7 by the side the hit came from. The hit record gives that side as
   the point of contact (bit 0 of 0x34A set) or as a direction. Damage without a
   type bit in 0x38000000 only makes a sound. Always returns 1. */
s32 Actor02_damage_take(ACTOR02_WORK *actor) {
    extern u8 Actor02_hit_dir_origin[];
    s32 Vec_heading(void *, void *);
    s32 Sound_call2(s32, void *);
    ACTOR02_STATE *state = &actor->state;

    actor->state.scratch_word = actor->state.hit_word & 0xFFFFFF;
    if (actor->state.scratch_word != 0) {
        if (actor->state.hit_word & 0x38000000) {
            actor->life_before = (u16)actor->life;
            actor->life -= actor->state.scratch_word;
            if (actor->life <= 0) {
                actor->state.work_flags = (actor->state.work_flags & 0xFFFD) | 0x820;
                actor->state.scratch_word = Actor_param_tbl[actor->kind][9];
            }
            if (actor->state.work_flags & 0x20) {
                actor->state.damage_sum += actor->state.scratch_word;
                if ((actor->state.hit_word & 0x20000000) || actor->state.damage_sum >= Actor_param_tbl[actor->kind][9]) {
                    Sound_call2(0xA2, &actor->x);
                    if (actor->state.hit_flags & 1) {
                        actor->scratch_half = Vec_heading(&actor->x, &actor->state.hit_vector[0]);
                        if (((actor->heading - (s16)actor->scratch_half + 0x400) & 0xFFF) < 0x800) {
                            actor->act = 6;
                            actor->heading = actor->scratch_half;
                        } else {
                            actor->act = 7;
                            actor->heading = (actor->scratch_half + 0x800) & 0xFFF;
                        }
                    } else {
                        actor->scratch_half = Vec_heading(Actor02_hit_dir_origin, &actor->state.hit_vector[0]);
                        if ((((s16)actor->scratch_half - actor->heading + 0x400) & 0xFFF) < 0x800) {
                            actor->act = 7;
                            actor->heading = actor->scratch_half;
                        } else {
                            actor->act = 6;
                            actor->heading = (actor->scratch_half + 0x800) & 0xFFF;
                        }
                    }
                    *(u16 *)&actor->step = 0;
                    state->damage_sum = 0;
                } else {
                    Sound_call2(0xA0, &actor->x);
                }
            } else {
                if ((actor->state.hit_word & 0x20000000) || actor->state.damage_sum >= Actor_param_tbl[actor->kind][9]) {
                    Sound_call2(0xA2, &actor->x);
                } else {
                    Sound_call2(0xA0, &actor->x);
                }
            }
            actor->color = 0x7FFF;
        } else {
            Sound_call2(0xA3, &actor->x);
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
void Actor03_main(ACTOR03_WORK *actor) {
    ACTOR03_STATE *work;

    actor->prev_anim_no = actor->anim_no;
    *(ActorVector *)&actor->prev_x = *(ActorVector *)&actor->x;
    *(ActorFixed *)&actor->prev_x_fixed = *(ActorFixed *)&actor->x_fixed;
    *(ActorVector *)&actor->prev_pitch = *(ActorVector *)&actor->pitch;
    actor->color = 0x4210;
    actor->state.random = rand();
    Actor03_mode_tbl[actor->mode](actor);
    work = &actor->state.work_flags;
    if (actor->prev_anim_no != actor->anim_no) {
        Obj_anim_set(actor, actor->anim_no, 0);
    } else {
        Obj_anim_step(actor);
    }
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
    if ((actor->flags & 1) && (work->work_flags & 4)) {
        *(ActorVector *)&work->hit_point[0] = *(ActorVector *)&actor->joint0_x;
        Hit_sphere_add(&work->hit_point[0], 0x50, 0, 0x8000, actor->id, &work->hit_word, (u16)work->contact_attack | 0x04880000, 0x800000, 0);
    }
    work->hit_word = 0;
}

extern u8 **Actor_param_tbl;
extern u8 Actor03_body_box[];

/* Mode 0: model, body box, sight probe and life from the kind's parameter row
   (script bit 0x10 takes the second row). Variant 0x20 starts without sight,
   hit sphere or damage; variant 0x40 starts in action 8, the forward tumble,
   and any other starts standing in action 0. */
void Actor03_init(ACTOR03_WORK *actor) {
    ACTOR03_STATE *mine = &actor->state;
    s32 life;
    s32 y;

    actor->flags |= 2;
    actor->pitch = 0;
    actor->roll = 0;
    *(s32 *)&actor->turn_a = 0;
    *(s32 *)&actor->speed_x = 0;
    *(s32 *)&actor->speed_z = 0;
    Obj_model_set(actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x200;
    if (actor->variant & 0x20) {
        actor->state.work_flags = 0;
    } else {
        actor->state.work_flags = 0xE;
    }
    *(s32 *)&mine->action_timer = 0;
    if (actor->xC & 0x10) {
        mine->param_row = 1;
    }
    *(s32 *)&mine->contact_attack = 0;
    mine->hit_word = 0;
    mine->unk_340 = 0;
    Sight_probe_init(&mine->sight_probe, ((u8 (*)[16])Actor_param_tbl[actor->kind])[mine->param_row][0xF], -0x60);
    mine->shoot_rest = 0;
    mine->near_wait = 0;
    mine->death_fuse = 4;
    mine->wake_flag = actor->placed_wake_flag;
    mine->unk_368 = 0;
    mine->turn_step = 0;
    mine->unk_370 = 0;
    life = ((u8 (*)[16])Actor_param_tbl[actor->kind])[mine->param_row][8] * 16;
    actor->life_before = actor->life_max = actor->life = life * ((actor->xF & 0x7F) + 1);
    actor->body_box = Actor03_body_box;
    actor->examine_box = 0;
    if (actor->variant & 0x40) {
        actor->mode = 1;
        actor->act = 8;
        *(s16 *)&actor->step = 0;
        actor->y += 0x20;
        actor->y_fixed = (u16)actor->y << 16;
        Obj_anim_set(actor, 0xC, 0);
    } else {
        y = Obj_ground_height_get(actor);
        actor->y = y;
        actor->y_fixed = y << 16;
        actor->mode = 1;
        actor->act = 0;
        *(s16 *)&actor->step = 0;
        Obj_anim_set(actor, 0, 0);
    }
    actor->color = 0x4210;
}

s32 Sight_probe_check();
TrailEffect * Effect_alloc();
void Obj_drops_row_spawn(void *, void *, s32);
s32 Actor03_patrol_pick();
s32 Actor03_damage_take();

typedef struct { s16 x, y, z, pad; } Vec16_801037E4;

typedef struct {
    u8 kind, pad1, size, look;
    u8 pad4[0x34];
    Vec16_801037E4 pos;
} Effect_801037E4;

typedef struct {
    u16 flags;
    s16 count, timer, move, pause, total;
    u8 padC[0x18];
    u8 sight[0x10];
    s16 rest, wait, fuse;
    u8 pad3A[6];
    Effect_801037E4 *effect;
} Work_801037E4;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[5];
    u8 routine, stage, step;
    u8 padC[2];
    u8 blocked;
    u8 padF[5];
    Vec16_801037E4 pos;
    u8 pad1C[0x52];
    s16 life;
    u8 pad70[0x110];
    Vec16_801037E4 centre;
    u8 pad188[0x328 - 0x188];
    Work_801037E4 work;
} Actor_801037E4;

/* Mode 1: looks for the player (flag 0x10), takes a hit while flag 2 allows
   it, runs the action and, when the action says it is done (flag 1), picks the
   next one. A flinch at life 50 or less leads to the self-destruct action.
   Runs the countdowns; flag 0x40 is the death fuse, after which the actor
   blasts, drops its pickups and is removed. */
void Actor03_play(Actor_801037E4 *actor) {
    extern void (*Actor03_act_tbl[])();
    Work_801037E4 *work = &actor->work;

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
    u8      padA8[0x350 - 0xA8];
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

/* A 16.16 vector read as halves, as Vec_offset_by_heading writes it. */
typedef struct {
    s16 x_frac, x, y_frac, y, z_frac, z, w_frac, w;
} OFS;

/* Aggregate spelling is load-bearing: as a scalar, GCC 2.7 proves it cannot
 * alias a struct store and hoists the load above it. See LESSONS. */
extern s8 Talk_work[];

s32  Camera_in_move(void);
s32  Talk_start(void *, s32, s32, s32);
s16  Angle_turn_step(s16, s16, s16);
void Vec_offset_by_heading(OFS *, s16, s16, s32, s32);
s32  MojiTaskKill();

/* Mode 2: gives the actor's slot back. */
void Actor03_free(void) {
    Actor_free();
}

/* Action 0: wait. Stands for 30 frames and is done. With variant bit 0x80 it
   lies in wait instead, until the player comes near or it is hit (or, with
   variant bit 0x20, until a story flag is set), then starts action 3. */
void Actor03_act_wait(ACTOR03_WORK *actor) {
    u16 *state = (u16 *)(&actor->state.work_flags);
    s32 ready;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        if (actor->variant & 0x80) {
            actor->step = 2;
        }
        actor->anim_no = 0;
        actor->state.action_timer = 0x1E;
        actor->state.contact_attack = 0;
        actor->variant &= 0x7F;
    case 1:
        if ((s16)--state[2] < 0) {
            state[0] |= 1;
        }
        break;
    case 2:
        actor->state.work_flags |= 0x20;
        if (actor->variant & 0x20) {
            ready = Sce_flag_test(actor->state.wake_flag);
        } else {
            if (actor->player_dist <= 0x31FFFF) {
                goto advance;
            }
            ready = (s32)actor->state.hit_word & 0xFFFFFF;
        }
        if (ready) {
        advance:
            actor->act = 3;
            *(s16 *)&actor->step = 0;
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
void Actor03_act_walk(ACTOR03_WORK *actor) {
    GuardState *state = (GuardState *) (&actor->state.work_flags);
    s16 height;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 1;
        actor->state.contact_attack = 0;
    case 1:
        if (actor->anim_mark == 1) {
            Sound_call2(0xB0, &actor->x);
        }
        actor->heading = ((u16)actor->heading + (u16)actor->turn_speed) & 0xFFF;
        Obj_move_by_heading(actor, 0x34, 0, 0);
        state->hit = Obj_map_collide(actor);
        height = Obj_ground_height_get(actor);
        actor->y = height;
        actor->y_fixed = height << 0x10;
        if (ABS(actor->y - actor->prev_y) > 0x20) {
            *(EffectVecS *)&actor->x = *(EffectVecS *)&actor->prev_x;
            *(EffectVecL *)&actor->x_fixed = *(EffectVecL *)&actor->prev_x_fixed;
            actor->act = 1;
            *(s16 *)&actor->step = 0;
            if (state->flags & 0x10) {
                actor->next_action = 4;
            } else {
                actor->next_action = 2;
            }
        } else if (state->hit & 0xF00) {
            actor->act = 1;
            *(s16 *)&actor->step = 0;
            if (state->flags & 0x10) {
                actor->next_action = 4;
            } else {
                actor->next_action = 2;
            }
        } else if (state->flags & 0x10) {
            state->flags |= 1;
        }
        break;
    }
}

RODATA_FILE(01);
extern s32 Player_pos;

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
void Actor03_act_flinch(ACTOR03_WORK *actor) {
    ACTOR03_STATE *mine = &actor->state;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 6;
        actor->state.action_timer = 0xA;
        actor->state.contact_attack = 0;
        /* fallthrough */
    case 1:
        if (--mine->action_timer < 0) {
            actor->step = 2;
        } else {
            actor->speed_y = 0xA - mine->action_timer;
        }
        /* fallthrough */
    case 2:
        Obj_move_by_heading(actor, 0, actor->speed_y << 7, 0);
        if ((Obj_map_collide(actor) & 0x1000) && mine->action_timer < 0) {
            mine->work_flags |= 1;
        }
        break;
    }
}

extern s32 Player_pos;
extern u8 Actor03_hurt_back_tbl[];
extern u8 Actor03_hurt_back_time_tbl[];

typedef struct {
    u16 flags, pad2;
    s16 timer;
    u8 pad6[0x48 - 6];
    s32 hit;
} BounceState_80104838;

/* Knocked back by a heavy hit: thrown backward, bouncing with lower
   hops (timings from Actor03_hurt_back_tbl), turning its hit sphere off if life is gone. After the
   fifth landing it is done if dead; if not, it turns toward the player for a while first. */
void Actor03_act_hurt_back(ACTOR03_WORK *actor) {
    BounceState_80104838 *state = (BounceState_80104838 *)(&actor->state.work_flags);
    s16 turn;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 7;
        actor->speed_x = -0x10;
        state->timer = Actor03_hurt_back_tbl[0];
        actor->state.contact_attack = 0;
        state->flags &= 0xFFF7;
        if (actor->life <= 0) {
            state->flags &= 0xFFFB;
        }
    case 1:
        if (state->timer < 0) {
            actor->step = 2;
        }
    case 2:
        state->timer--;
        actor->speed_y = (Actor03_hurt_back_time_tbl[actor->bounce_index] - state->timer) << 3;
        Obj_move_by_heading(actor, actor->speed_x << 4, actor->speed_y << 4, 0);
        state->hit = Obj_map_collide((UpdateActor *)actor);
        if (state->hit) {
            if (state->hit & 0xF00) {
                actor->speed_x = 0;
            }
            if (state->hit & 0x1000) {
                Sound_call2(0xDE, &actor->x);
                actor->bounce_index += 2;
                if (actor->bounce_index < 0xA) {
                    actor->step = 1;
                    actor->speed_x = -0x10;
                    actor->anim_no++;
                    state->timer = Actor03_hurt_back_tbl[actor->bounce_index];
                    state->flags |= 8;
                } else if (actor->life <= 0) {
                    state->flags |= 1;
                } else {
                    actor->step = 3;
                    actor->anim_no = 0x11;
                    state->timer = 0x12;
                }
            }
        }
        break;
    case 3:
        if ((s16)--actor->state.action_timer < 0) {
            actor->state.work_flags |= 9;
        } else {
            turn = Vec_turn_step(&actor->x, &Player_pos, actor->heading, 0x80);
            actor->state.turn_step = turn;
            actor->heading = ((u16)actor->heading + turn) & 0xFFF;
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
s32 Vec_heading(void *, void *);

typedef struct { s16 x, y, z, pad; } Vec16_80103B58;
typedef struct { s32 x, y, z, pad; } Vec32_80103B58;

typedef struct {
    u16 flags;
    s16 count, timer, move, pause;
    u8 padA[0x2A];
    s16 rest, wait;
    u8 pad38[0xC];
    s16 turn, aim;
    s32 hit;
} Work_80103B58;

typedef struct {
    u8 pad0[9];
    u8 routine;
    u8 stage, step;
    u8 padC[2];
    u8 blocked;
    u8 padF[5];
    Vec16_80103B58 pos;
    Vec32_80103B58 fixed;
    Vec16_80103B58 prevPos;
    Vec32_80103B58 prevFixed;
    u8 pad44[0x12];
    s16 angle;
    u8 pad58[0x28];
    u32 range;
    u8 pad84[0x22];
    s8 frame;
    u8 padA7[5];
    u8 action;
    u8 padAD[0x328 - 0xAD];
    Work_80103B58 work;
} Actor_80103B58;

#define ABS_80103B58(x) ((x) < 0 ? -(x) : (x))

/* Action 9: chase. Walks toward the player. Starts the rush when far from a
   player it sees, the close attack when very near, and the shot when in range
   with each facing the other; a wall or a floor step leads to a turn and then
   the shot. Done when it has lost sight of the player. */
void Actor03_act_chase(Actor_80103B58 *actor) {
    Work_80103B58 *work = &actor->work;
    Vec16_80103B58 *pos;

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
        if (ABS_80103B58(actor->pos.y - actor->prevPos.y) > 0x20) {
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
        if (work->rest == 0 && actor->range < 0x120000 && ABS_80103B58(work->turn) < 0x10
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
#undef ABS_80103B58

#ifndef ABS
#define ABS(x) ((x) < 0 ? -(x) : (x))
#endif
s16 Vec_turn_step(void *, void *, s16, s32);
/* Close attack: walks at the player for 45 frames with animation 4 and a repeated sound,
   turning a little each frame. The hit sphere carries the attack from the parameter row
   meanwhile. A height change over 32 puts it back where it was. Entered when the player is
   very close; at the end it sets the wait before it can be entered again. */
void Actor03_act_attack_near(ACTOR03_WORK *actor) {
    GuardState *state = (GuardState *) (&actor->state.work_flags);
    s16 height;
    s16 turn;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 4;
        actor->state.action_timer = 0x2D;
        actor->state.contact_attack = ((u8 *) (actor->state.param_row * 0x10 + Actor_param_tbl[actor->kind]))[0xA];
    case 1:
        if (actor->anim_mark == 1) {
            Sound_call2(0xB5, &actor->x);
        }
        if ((s16) --state->timer <= 0) {
            state->reload = 0x2D;
            state->flags |= 1;
        }
        turn = ((s32 (*)(void *, void *, s32, s32)) Vec_turn_step)(&actor->x, &Player_pos, actor->heading, 0x20);
        state->turn = turn;
        actor->heading = ((u16)actor->heading + turn) & 0xFFF;
        Obj_move_by_heading(actor, 0x34, 0, 0);
        state->hit = Obj_map_collide(actor);
        height = Obj_ground_height_get(actor);
        actor->y = height;
        actor->y_fixed = height << 0x10;
        if (ABS(actor->y - actor->prev_y) > 0x20) {
            *(EffectVecS *)&actor->x = *(EffectVecS *)&actor->prev_x;
            *(EffectVecL *)&actor->x_fixed = *(EffectVecL *)&actor->prev_x_fixed;
        }
        break;
    }
}

extern u8 Actor03_patrol_weight_tbl[];

/* Picks what to do without a target, from the frame's random number and four
   weights: walk straight, walk curving one way or the other, or wait. */
s32 Actor03_patrol_pick(ACTOR03_WORK *actor) {
    s16 sum = 0;
    s16 i;
    s32 roll = actor->state.random & 0xF;

    for (i = 0; i < 4; i++) {
        sum += Actor03_patrol_weight_tbl[i];
        if (roll < sum) {
            break;
        }
    }
    actor->act = 2;
    *(s16 *)&actor->step = 0;
    switch (i) {
    case 0:
        actor->turn_speed = 0;
        break;
    case 1:
        actor->turn_speed = 0x10;
        break;
    case 2:
        actor->turn_speed = -0x10;
        break;
    default:
        actor->act = 0;
        break;
    }
    return 1;
}

void Vec_move_by_heading(void *, void *, s16, s32, s32, s32);
s8 *Shot_alloc();

/* Fires one shot from above the actor, along its facing: shot kind 6 with a
   sound, or kind 9 variant 3 with the second parameter row. The shot is kept
   at actor + 0x374 and moved ahead before its first frame. */
void Actor03_shot_spawn(ACTOR03_WORK *actor) {
    SHOT_WORK *shot;
    SHOT06_LAUNCH_WORK *placed;
    SHOT06_LAUNCH_WORK *moved;
    ACTOR03_STATE *work;

    shot = Shot_alloc();
    work = &actor->state.work_flags;
    actor->state.spawned_shot = shot;
    if (shot != NULL) {
        shot->flags = 1;
        if (actor->state.param_row == 0) {
            ((SHOT06_LAUNCH_WORK *)actor->state.spawned_shot)->kind = 6;
            ((SHOT06_LAUNCH_WORK *)actor->state.spawned_shot)->variant = 0;
            ((SHOT06_LAUNCH_WORK *)actor->state.spawned_shot)->y_fixed = (s32) (actor->y_fixed + 0xFFC40000);
            ((SHOT06_LAUNCH_WORK *)actor->state.spawned_shot)->launch_speed = 0x20;
            ((SHOT06_LAUNCH_WORK *)actor->state.spawned_shot)->launch_lift = 0x10;
            Sound_call2(0xB2, &actor->x);
        } else {
            ((SHOT06_LAUNCH_WORK *)actor->state.spawned_shot)->kind = 9;
            ((SHOT06_LAUNCH_WORK *)actor->state.spawned_shot)->variant = 3;
            ((SHOT06_LAUNCH_WORK *)actor->state.spawned_shot)->y_fixed = (s32) (actor->y_fixed + 0xFFB00000);
        }
        ((SHOT06_LAUNCH_WORK *)work->spawned_shot)->x_fixed = (s32) actor->x_fixed;
        ((SHOT06_LAUNCH_WORK *)work->spawned_shot)->z_fixed = (s32) actor->z_fixed;
        ((SHOT06_LAUNCH_WORK *)work->spawned_shot)->launch_heading = (u16) (u16)actor->heading;
        placed = (void *)work->spawned_shot;
        Vec_fixed_to_short(&placed->x_fixed, &placed->x);
        moved = (void *)work->spawned_shot;
        Vec_move_by_heading(&moved->x, &moved->x_fixed, (s16) moved->launch_heading, 0x6E0, 0, 0);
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

#include "stage_vec_105658.h"
extern void (*Actor04_mode_tbl[])(u8 *);

/* Entry, once a frame: keeps the last pose, runs the mode, steps the animation, scales
   three model matrices while flag 0x20 is set, queues the shadow at the height without the
   sinking offset, and adds its hit sphere while flag 4 is set. */
void Actor04_main(ACTOR04_WORK *actor) {
    ACTOR04_STATE *part;

    actor->prev_anim_no = actor->anim_no;
    *(SVec105658 *)&actor->prev_x = *(SVec105658 *)&actor->x;
    *(Vec105658 *)&actor->prev_x_fixed = *(Vec105658 *)&actor->x_fixed;
    *(SVec105658 *)&actor->prev_pitch = *(SVec105658 *)&actor->pitch;
    actor->color = 0x4210;
    actor->state.random = rand();
    Actor04_mode_tbl[actor->mode](actor);
    part = &actor->state.work_flags;
    if (actor->prev_anim_no != actor->anim_no) {
        Obj_anim_set(actor, actor->anim_no, 0);
    } else {
        Obj_anim_step((UpdateActor *)actor);
    }
    if (part->work_flags & 0x20) {
        ScaleMatrix((u8 *)actor + 0x208, (s32 *)(&part->model_scale_x));
        ScaleMatrix((u8 *)actor + 0x228, (s32 *)(&part->model_scale_x));
        ScaleMatrix((u8 *)actor + 0x248, (s32 *)(&part->model_scale_x));
    }
    if (actor->flags & 2) {
        actor->y += (u16)part->shadow_lift;
        actor->y_fixed = (u16)actor->y << 16;
        Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
        actor->y -= (u16)part->shadow_lift;
        actor->y_fixed = (u16)actor->y << 16;
    }
    if (actor->flags & 1) {
        if (part->work_flags & 4) {
            *(SVec105658 *)&part->hit_center[0] = *(SVec105658 *)&actor->joint0_x;
            Hit_sphere_add(&part->hit_center[0], 0x30, 0, 0x8000, actor->id, (s32 *)(&part->hit_word),
                          part->attack | 0x4880000, 0x800000, 0);
        }
    }
    part->hit_word = 0;
}

#include "stage_w5_row_80105870.h"
extern Saved_80105870 Actor04_alarm_tbl[];
extern u8 Actor04_body_box[];

/* Init: life and sight probe from the kind's parameter row. The actor starts 0x32 below
   the floor with its height scale near zero, in play mode, action 1 (waiting to rise).
   Clears the alarm of its group (byte 0xD). The value 0xEE in the field called sound is
   the starting set of work flags. */
void Actor04_init(ACTOR04_WORK *work) {
    Actor_80105870 *actor = (Actor_80105870 *)work;

    actor->rx = 0;
    actor->rz = 0;
    actor->speed = 0;
    actor->flags |= 2;
    Actor04_alarm_tbl[actor->slot].a = *(u8 *)0x1F800000;
    Actor04_alarm_tbl[actor->slot].b = 0;
    Obj_model_set(work, 0);
    actor->size = 0x02000200;
    actor->size2 = 0x200;
    actor->x37c = 0x1000;
    actor->x380 = 1;
    actor->x384 = 0x1000;
    actor->sound = 0xEE;
    *(s32 *)&work->state.timer = 0;
    *(s32 *)&work->state.attack = 0;
    actor->x35c = 0;
    actor->x360 = 0;
    Sight_probe_init((u8 *)work + 0x36C, Actor_param_tbl[actor->kind][0xF], -0x60);
    actor->wb2 = actor->wb0 = actor->w6e = Actor_param_tbl[actor->kind][8];
    actor->anim = Actor04_body_box;
    actor->script = 0;
    actor->y = Obj_ground_height_get(work) + 0x32;
    actor->drop = -0x32;
    actor->fy = actor->y << 16;
        actor->state = 1;
    actor->step = 1;
    actor->timer = 0;
    Obj_anim_set(work, 0xC, 0);
    work->color = 0x4210;
}

RODATA_FILE(02);
typedef struct {
    u16 flags;
    s16 pad02, pad04;
    u16 blink;
    s16 pad08;
    s16 cooldown;
} Work_801059D4;

typedef struct {
    u8 pad00[9];
    u8 routine;
    s16 step;
    u8 pad0C;
    s8 slot;
    u8 pad0E[0x72];
    u32 distance;
    u8 pad84[0x84];
    u8 shade;
    u8 pad109[0x55];
    s16 tint;
    u8 pad160[0x20];
    u8 parts[0x1C8];
    Work_801059D4 work;
    u8 pad354[0x18];
    u8 hitBox[4];
} Actor_801059D4;

/* Play: looks for the player, takes a hit, starts the attack when the player is near (or
   the chase when the alarm is on), runs the action and picks the next one when it is done.
   Actor04_alarm_tbl has one entry for each group of actors (byte 0xD, from the placement): b is
   the frames of alarm left, set to 150 by an attack, and a is the draw buffer number
   (0 or 1, it flips every frame) at the last count. The test of a makes the alarm count
   down once a frame however many actors share the entry. */
void Actor04_play(void *arg) {
    extern void (*Actor04_act_tbl[])();
    void Obj_drops_spawn(void *, void *);
    s32 Actor04_act_pick();
    s32 Actor04_damage_take();
    Actor_801059D4 *actor = arg;
    Work_801059D4 *work = &actor->work;
    u8 area;

    if ((work->flags & 0x100) && ((s32 (*)(void *, void *))Sight_probe_check)(actor->hitBox, actor) != 0) {
        work->flags |= 0x10;
    } else {
        work->flags &= 0xFFEF;
    }
    if (work->flags & 2) {
        Actor04_damage_take((void *)actor);
    }
    if ((work->flags & 0x40) && actor->routine >= 2 && actor->routine != 6 && actor->distance <= 0xAFC8) {
        actor->routine = 5;
        actor->step = 0;
        work->flags &= 0xFF3F;
        Actor04_alarm_tbl[actor->slot].b = 0x96;
    }
    if ((work->flags & 0x80) && Actor04_alarm_tbl[actor->slot].b != 0) {
        if (actor->routine >= 2) {
            actor->routine = 7;
            actor->step = 0;
        }
        work->flags &= 0xFF7F;
    }
    Actor04_act_tbl[actor->routine](actor);
    if (work->flags & 1) {
        switch (actor->routine) {
        case 0:
            actor->routine = 1;
            break;
        case 1:
            if (work->flags & 0x10) {
                actor->routine = 7;
            } else {
                actor->routine = 0;
            }
            break;
        case 4:
        case 5:
        case 8:
            Obj_drops_spawn(actor, actor->parts);
            Actor_free(actor);
            break;
        case 6:
        case 9:
            actor->routine = 7;
            break;
        default:
            if (Actor04_alarm_tbl[actor->slot].b != 0 || (work->flags & 0x10)) {
                actor->routine = 7;
            } else {
                Actor04_act_pick((void *)actor);
            }
            break;
        }
        actor->step = 0;
        work->flags &= 0xFFFE;
    }
    if (work->cooldown != 0) {
        work->cooldown--;
    }
    area = *(u8 *)0x1F800000;
    if (Actor04_alarm_tbl[actor->slot].a != area && Actor04_alarm_tbl[actor->slot].b != 0) {
        Actor04_alarm_tbl[actor->slot].a = area;
        Actor04_alarm_tbl[actor->slot].b--;
    }
    if (work->flags & 0x200) {
        if (work->blink++ & 3) {
            actor->shade = 5;
            actor->tint = 0x1F;
        } else {
            actor->shade = 6;
        }
    }
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor04_free alone has 144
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
void Actor04_free(void) {
    Actor_free();
}

/* Bounces the actor: squashes it, lifts it along a height table, drops it and lands it. */
typedef struct {
    u16 flags;
    s16 pad2;
    s16 timer;
    s16 pad6;
    s16 speed;
    u8 padA[0x2E];
    s32 scale;
    u8 pad3C[8];
    s16 lift;
} Work_80105D40;
/* Sinks into the ground: waits, bobs up and down, goes down while its height is scaled
   flat, then places itself 0x32 under the floor and is done. */
void Actor04_act_sink(ACTOR04_WORK *arg) {
    extern s16 Actor04_sink_scale_tbl[];
    extern s8 Actor04_sink_move_tbl[];
    ACTOR04_WORK *actor = arg;
    Work_80105D40 *work = (Work_80105D40 *)(&actor->state.work_flags);

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 0xB;
        work->speed = 0;
        work->timer = 0xB;
        work->flags &= 0xFFF7;
        Sound_call2(0xBC, &actor->x);
    case 1:
        if (--work->timer >= 0) {
            break;
        }
        actor->step = 2;
        work->timer = 4;
        work->flags |= 0x20;
        work->scale = 0x1000;
    case 2:
        if (--work->timer >= 0) {
            actor->y += Actor04_sink_move_tbl[work->timer];
            actor->y_fixed = actor->y << 16;
            work->lift -= Actor04_sink_move_tbl[work->timer];
            work->scale = Actor04_sink_scale_tbl[work->timer];
            break;
        }
        actor->step = 3;
        work->timer = 3;
        Sound_call2(0xBB, &actor->x);
    case 3:
        if (--work->timer >= 0) {
            actor->y += 0x11;
            actor->y_fixed = actor->y << 16;
            work->lift -= 0x11;
            work->scale -= 0x555;
            break;
        }
        actor->step = 4;
        actor->part4_mesh = 4;
        work->scale = 1;
        work->timer = 0;
    case 4:
        if (--work->timer < 0) {
            actor->y = Obj_ground_height_get(actor) + 0x32;
            actor->y_fixed = actor->y << 16;
            work->lift = -0x32;
            work->flags |= 1;
        }
        break;
    }
}

typedef struct {
    u16 flags;
    s16 pad02;
    s16 timer;
    s16 pad06;
    s16 speed;
    u8 pad0A[0x1A];
    u8 track[0x14];
    s32 scale;
    u8 pad3C[8];
    s16 lift;
} Work_80105F58;

/* Waits under the ground until the player is near or its alarm count is set, then rises,
   bobs, turns toward the player and waits until it sees the player or 60 frames pass. */
void Actor04_act_rise(ACTOR04_WORK *arg) {
    extern s16 Actor04_rise_scale_tbl[];
    extern s8 Actor04_rise_move_tbl[];
    extern u8 Actor04_alarm_count_tbl[][2];
    extern void Sight_probe_reset(u8 *);
    ACTOR04_WORK *actor = arg;
    Work_80105F58 *work = (Work_80105F58 *)(&actor->state.work_flags);

    switch (actor->step) {
    case 0:
        work->speed = 0;
        work->flags &= 0xFFF7;
        work->flags |= 0x400;
        if (Actor04_alarm_count_tbl[(s8)actor->xD][0] == 0 && actor->player_dist > 0x20000) {
            break;
        }
        actor->step = 1;
        actor->part4_mesh = 5;
        work->timer = 3;
        work->flags |= 0x100;
        Sight_probe_reset(work->track);
        Sound_call2(0xBB, &actor->x);
    case 1:
        if (--work->timer >= 0) {
            actor->y -= 0x11;
            actor->y_fixed = actor->y << 16;
            work->lift += 0x11;
            work->scale += 0x555;
            break;
        }
        actor->step = 2;
        actor->part4_mesh = 6;
        work->timer = 4;
        work->scale = 0x1000;
    case 2:
        if (--work->timer >= 0) {
            actor->y += Actor04_rise_move_tbl[work->timer];
            actor->y_fixed = actor->y << 16;
            work->lift -= Actor04_rise_move_tbl[work->timer];
            work->scale = Actor04_rise_scale_tbl[work->timer];
            break;
        }
        actor->step = 3;
        work->timer = 5;
    case 3:
        if (--work->timer >= 0) {
            break;
        }
        actor->step = 4;
        work->timer = 0xB;
        actor->anim_no = 0;
        Sound_call2(0xBC, &actor->x);
        work->flags |= 8;
        work->flags &= 0xFBDF;
    case 4:
        if (--work->timer >= 0) {
            actor->heading =
                (actor->heading +
                 ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->x, &Player_pos, actor->heading, 0x80)) &
                0xFFF;
            break;
        }
        actor->step = 5;
        actor->y = Obj_ground_height_get(actor);
        actor->y_fixed = actor->y << 16;
        work->lift = 0;
        work->timer = 0x3C;
    case 5:
        if (--work->timer < 0 || (work->flags & 0x10)) {
            work->flags |= 1;
            work->flags &= 0xFEFF;
        }
        break;
    }
}

/* Walks for 64 frames, turning by the rate at 0x66, on the floor. A wall or a height
   change over 32 puts it back and turns it around. */
void Actor04_act_walk(ACTOR04_WORK *actor) {
    ACTOR04_STATE *state = &actor->state;
    s32 flags;
    s32 y;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 1;
        actor->state.timer = 0x40;
        actor->state.attack = 0;
    case 1:
        if (--state->timer <= 0) {
            state->work_flags |= 1;
        }
        actor->heading = ((u16)actor->heading + (u16)actor->turn_rate) & 0xFFF;
        Obj_move_by_heading(actor, 0x48, 0, 0);
        flags = Obj_map_collide((UpdateActor *)actor);
        y = Obj_ground_height_get(actor);
        actor->y = y;
        actor->y_fixed = y << 16;
        state->shadow_lift = 0;
        if (!(actor->y - actor->prev_y >= 0
                  ? actor->y - actor->prev_y < 0x21
                  : actor->prev_y - actor->y < 0x21)
            || (flags & 0xF00)) {
            actor->heading = ((u16)actor->heading + 0x800) & 0xFFF;
            *(EffectVecS *)&actor->x = *(EffectVecS *)&actor->prev_x;
            *(EffectVecL *)&actor->x_fixed = *(EffectVecL *)&actor->prev_x_fixed;
        }
        break;
    }
}

#include "stage_w7_801063a4.h"

/* Reaction to a light hit: animation 2 for a few frames, then done and open to being
   knocked away again (flags 9). */
void Actor04_act_hurt(ACTOR04_WORK *actor)
{
    Timer801063A4 *timer = (Timer801063A4 *)(&actor->state.work_flags);

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 2;
        timer->time = 4;
        timer->step = 0;
        timer->flags &= 0xFFF7;
    case 1:
        if (--timer->time < 0) {
            timer->flags |= 9;
        }
        break;
    }
}

/* Swings the arm back, then drops a puff when the swing ends. */
#include "stage_vec_80106424.h"
TrailEffect *Effect_alloc(void);

/* Reaction to a heavy hit: flies forward along its heading in an arc without taking more
   hits. The heading was set by the routine that took the hit. At the first contact with the
   map it makes a blast (effect kind 0x80) and is done; the play routine then frees it. */
void Actor04_act_hurt_burst(ACTOR04_WORK *actor) {
    ACTOR04_STATE *work = &actor->state;
    s32 count;
    s32 angle;
    EFFECT80_WORK *puff;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 3;
        actor->speed_x = 0x100;
        actor->state.timer = 0xC;
        actor->state.attack = 0;
        actor->state.work_flags = (actor->state.work_flags & 0xFF3D) | 0x200;
        actor->heading &= 0xFFF;
    case 1:
        count = (u16)work->timer - 1;
        angle = 5 - count;
        work->timer = count;
        actor->speed_y = angle << 6;
        Obj_move_by_heading(actor, actor->speed_x, (s16)(angle << 6), 0);
        if (Obj_map_collide((UpdateActor *)actor) != 0) {
            puff = (u8 *)Effect_alloc();
            if (puff != NULL) {
                puff->flags = 5;
                puff->kind = 0x80;
                puff->variant = 2;
                *(StageVec80106424 *)&puff->pos_x = *(StageVec80106424 *)&actor->joint0_x;
            }
            work->work_flags |= 9;
        }
        break;
    }
}

#include "stage_charge_80106550.h"
extern s32 Sound_call2(s32, void *);
void Hud_alert_mark_once(void);

/* Attack: runs fast at the player for 60 frames or until bit 0x2000000 of the hit word is
   set (meaning not proven), pushes down for 10 frames, makes a blast (effect kind 0x80) and is
   done; the play routine then frees it. */
void Actor04_act_attack(ACTOR04_WORK *arg) {
    u8 *body = (&arg->state.work_flags);
    EFFECT80_WORK *debris;
    s32 hit;
    s32 floor;

    switch (arg->step) {
    case 0:
        arg->step = 1;
        arg->anim_no = 1;
        arg->state.timer = 0x3C;
        arg->state.attack = 0;
        arg->state.work_flags |= 0x200;
    case 1:
        Hud_alert_mark_once();
        if (arg->anim_mark == 1) {
            Sound_call2(0xBD, &arg->x);
        }
        arg->heading =
            ((u16)arg->heading +
             Vec_turn_step(&arg->x, &Player_pos, arg->heading, 0x20)) & 0xFFF;
        Obj_move_by_heading(arg, 0x80, 0, 0);
        hit = Obj_map_collide((UpdateActor *)arg);
        floor = Obj_ground_height_get(arg);
        arg->y = floor;
        arg->y_fixed = floor << 16;
        ((ACTOR04_STATE *)body)->shadow_lift = 0;
        if ((arg->y - arg->prev_y >= 0 ? arg->y - arg->prev_y > 0x20
                                                  : arg->prev_y - arg->y > 0x20) ||
            (hit & 0xF00)) {
            arg->heading = ((u16)arg->heading + 0x800) & 0xFFF;
            *(Short_80106550 *)&arg->x = *(Short_80106550 *)&arg->prev_x;
            *(Long_80106550 *)&arg->x_fixed = *(Long_80106550 *)&arg->prev_x_fixed;
        }
        if (--((ACTOR04_STATE *)body)->timer >= 0 && !(*(u32 *)&((ACTOR04_STATE *)body)->hit_word & 0x02000000)) {
            break;
        }
        arg->step = 2;
        arg->anim_no = 4;
        ((ACTOR04_STATE *)body)->timer = 0xA;
    case 2:
        if (--((ACTOR04_STATE *)body)->timer < 0) {
            debris = (u8 *)Effect_alloc();
            if (debris != NULL) {
                debris->flags = 5;
                debris->kind = 0x80;
                debris->variant = 2;
                *(Short_80106550 *)&debris->pos_x = *(Short_80106550 *)&arg->joint0_x;
            }
            ((ACTOR04_STATE *)body)->work_flags |= 9;
        } else {
            if (arg->anim_mark == 1) {
                Sound_call2(0xBE, &arg->x);
            }
            Obj_move_by_heading(arg, 0, 0x200, 0);
            Obj_map_collide((UpdateActor *)arg);
        }
        break;
    }
}
#undef actor

/* Jumps forward in an arc until it lands, pauses, then is done. The chase starts this
   when the floor drops more than 32. */
void Actor04_act_jump(ACTOR04_WORK *actor) {
    ACTOR04_STATE *state = &actor->state;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 6;
        actor->speed_x = 0x100;
        actor->state.timer = 0xC;
        actor->state.attack = 0;
        actor->state.work_flags &= 0xFFF7;
    case 1:
        actor->speed_y = (7 - --state->timer) << 6;
        Obj_move_by_heading(actor, actor->speed_x, actor->speed_y, 0);
        if (!(Obj_map_collide((UpdateActor *)actor) & 0x1000)) {
            break;
        }
        actor->step = 2;
        actor->anim_no = 7;
        state->timer = 5;
    case 2:
        if (--state->timer < 0) {
            state->work_flags |= 9;
        }
        break;
    }
}

#include "stage_w11_vec106.h"

/* Chases the player for 120 frames, turning a little each frame. A drop of more than 32
   starts action 6 (the jump); a wall or a rise puts it back and turns it around. */
void Actor04_act_chase(ACTOR04_WORK *actor) {
    ACTOR04_STATE *state = &actor->state;
    s32 hit;
    s32 floor;
    s32 drop;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 1;
        actor->state.timer = 0x78;
        actor->state.attack = 0;
    case 1:
        Hud_alert_mark_once();
        actor->heading = ((u16)actor->heading + Vec_turn_step(&actor->x, (void *)&Player_pos, actor->heading, 0x20)) & 0xFFF;
        Obj_move_by_heading(actor, 0x80, 0, 0);
        hit = Obj_map_collide((UpdateActor *)actor);
        floor = Obj_ground_height_get(actor);
        actor->y = floor;
        actor->y_fixed = floor << 16;
        state->shadow_lift = 0;
        drop = actor->y - actor->prev_y;
        if (drop > 0x20) {
            actor->act = 6;
            *(s16 *)&actor->step = 0;
            *(Vec16_80106904 *)&actor->x = *(Vec16_80106904 *)&actor->prev_x;
            *(Vec32_80106904 *)&actor->x_fixed = *(Vec32_80106904 *)&actor->prev_x_fixed;
            break;
        }
        if ((drop >= 0 && drop > 0x20) || (drop < 0 && actor->prev_y - actor->y > 0x20) || (hit & 0xF00)) {
            actor->heading = ((u16)actor->heading + 0x800) & 0xFFF;
            *(Vec16_80106904 *)&actor->x = *(Vec16_80106904 *)&actor->prev_x;
            *(Vec32_80106904 *)&actor->x_fixed = *(Vec32_80106904 *)&actor->prev_x_fixed;
        }
        if (--state->timer < 0) {
            state->work_flags |= 0x81;
        }
        break;
    }
}

#include "stage_vec_106afc.h"

/* Makes a blast (effect kind 0x80) at its centre and is done at once; the play routine
   then frees it. What starts this action was not found. */
void Actor04_act_burst(ACTOR04_WORK *actor) {
    EFFECT80_WORK *effect;

    actor->state.attack = 0;
    effect = (u8 *)Effect_alloc();
    if (effect != NULL) {
        effect->flags = 5;
        effect->kind = 0x80;
        effect->variant = 2;
        *(Vec106AFC *)&effect->pos_x = *(Vec106AFC *)&actor->joint0_x;
    }
    actor->state.work_flags |= 1;
}

/* Turns toward the player until the step left is under 0x20, then is done. What starts
   this action was not found. */
void Actor04_act_turn(ACTOR04_WORK *actor) {
    u16 *flags = (u16 *)(&actor->state.work_flags);
    s16 turn;
    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 1;
        actor->state.attack = 0;
    case 1:
        turn = Vec_turn_step(&actor->x, &Player_pos, actor->heading, 0x20);
        actor->heading = ((u16)actor->heading + turn) & 0xFFF;
        if (turn >= 0 ? turn < 0x20 : -turn < 0x20) {
            *flags |= 1;
        }
        break;
    }
}

extern u8 Actor04_act_weight_tbl[];

/* Picks the next action by the weights in Actor04_act_weight_tbl: action 0 (sink), or action 2 (walk)
   with a turn rate at 0x66. Case 1 has no break, so no choice walks straight. */
s32 Actor04_act_pick(ACTOR04_WORK *actor) {
    s16 sum = 0;
    s16 i;
    s32 roll = actor->state.random & 0xF;

    for (i = 0; i < 4; i++) {
        sum += Actor04_act_weight_tbl[i];
        if (roll < sum) {
            break;
        }
    }
    actor->act = 2;
    switch (i) {
    case 0:
        actor->act = 0;
        break;
    case 1:
        actor->turn_rate = 0;
    case 2:
        actor->turn_rate = 0x10;
        break;
    case 3:
        actor->turn_rate = -0x10;
        break;
    }
    return 1;
}

extern ActorVector Actor04_hit_dir_origin;
s32 Sound_call2(s32, void *);
/* Takes a hit: lowers life, then picks the light (action 3) or heavy (action 4) reaction.
   For the heavy one it turns onto the line of the hit, one way or the other, and action 4
   flies forward from there. With a contact point (bit 0 at work + 0x22) an actor that faces
   the point keeps facing it, so it flies toward the hit; one hit from behind flies away.
   With a movement in place of a point it is the other way round. A hit that cannot hurt
   only makes a sound. */
s32 Actor04_damage_take(ACTOR04_WORK *actor) {
    ActorVector spot = Actor04_hit_dir_origin;
    s32 hit = actor->state.hit_word;
    s32 damage = hit & 0xFFFFFF;
    ACTOR04_STATE *work = &actor->state;

    if (damage != 0) {
        if (!(actor->state.work_flags & 0x400) && (hit & 0x38000000)) {
            actor->life_before = (u16)actor->life;
            actor->life -= damage;
            if (actor->life <= 0) {
                actor->state.work_flags = (actor->state.work_flags & 0xFFFD) | 8;
                damage = Actor_param_tbl[actor->kind][9];
            }
            if (actor->state.work_flags & 8) {
                actor->state.damage_sum += damage;
                if (!(actor->state.work_flags & 0x200) && !(actor->state.hit_word & 0x20000000) &&
                    actor->state.damage_sum < Actor_param_tbl[actor->kind][9]) {
                    Sound_call2(0xA0, &actor->x);
                    if (actor->act != 3) {
                        actor->act = 3;
                        *(s16 *)&actor->step = 0;
                    }
                } else {
                    u8 *pos = &actor->x;
                    s16 angle;

                    Sound_call2(0xA2, pos);
                    if (work->hit_flags & 1) {
                        angle = Vec_heading(pos, &work->hit_source[0]);
                        if (((actor->heading - (s16)angle + 0x400) & 0xFFF) < 0x800) {
                            actor->heading = angle;
                        } else {
                            actor->heading = (angle + 0x800) & 0xFFF;
                        }
                    } else {
                        angle = Vec_heading(&spot, &work->hit_source[0]);
                        if ((((s16)angle - actor->heading + 0x400) & 0xFFF) < 0x800) {
                            actor->heading = (angle + 0x800) & 0xFFF;
                        } else {
                            actor->heading = angle;
                        }
                    }
                    actor->act = 4;
                    *(s16 *)&actor->step = 0;
                    work->damage_sum = 0;
                }
            } else {
                if (!(actor->state.work_flags & 0x200) && !(actor->state.hit_word & 0x20000000) &&
                    actor->state.damage_sum < Actor_param_tbl[actor->kind][9]) {
                    Sound_call2(0xA0, &actor->x);
                } else {
                    Sound_call2(0xA2, &actor->x);
                }
            }
            actor->color = 0x7FFF;
            actor->part4_mesh = 6;
        } else {
            Sound_call2(0xA3, &actor->x);
        }
    }
    return 1;
}

extern u8 Actor0E_saved_pos[];
extern u8 Actor0E_saved_fine[];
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
                *(Vec16_80106FCC *)&Actor0E_saved_pos = actor->pos;
                *(Fine_80106FCC *)&Actor0E_saved_fine = actor->fine;
                angle = actor->angle;
                actor->angle = (work->turn + angle) & 0xFFF;
                ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, Actor0E_part_offset_tbl[i], -0x8A0, 0);
                work->parts[i]->x = actor->pos.x;
                work->parts[i]->y = actor->pos.y;
                work->parts[i]->z = actor->pos.z;
                actor->pos = *(Vec16_80106FCC *)&Actor0E_saved_pos;
                actor->fine = *(Fine_80106FCC *)&Actor0E_saved_fine;
                actor->angle = angle;
            }
        }
    }
    work->hit = 0;
}

#include "stage_spawn_pose.h"
extern u8 Actor0E_place_tbl[];
extern u8 Actor0E_body_box[];
u8 *Actor_alloc(void);

/* Unless byte 0xF has bit 0x40: takes four effects (two for itself, two whose ids go in 0xD and 0xE
 * for the second actor) and an actor made from the placement record the script byte picks; frees
 * itself if any is missing. Then sets the model and life, drops to the floor and starts play (action 2
 * when it has no parts, else 0). The clean-up after a missing effect is wrong in the original: its
 * loop tests i == 0. When the first effect is missing it frees the pointer before the list (the second
 * actor's, not yet set); when a later one is missing it frees none of those already taken. */
void Actor0E_init(ACTOR0E_WORK *work) {
    ACTOR0E_STATE *part = &work->state;
    u8 *effect;
    u8 *record;
    s16 i;

    if (!(work->part_flags & 0x40)) {
        for (i = 0; i < 4; i++) {
            effect = (u8 *)Effect_alloc();
            (&part->effect_first)[i] = effect;
            if (effect != NULL) {
                ((&part->effect_first)[i])[0] = 9;
                ((&part->effect_first)[i])[2] = 0xF;
                ((&part->effect_first)[i])[3] = 1;
                ((&part->effect_first)[i])[0xC] = work->variant >> 4;
            } else {
                Actor_free(work);
                while (i == 0) {
                    i--;
                    Effect_free((&part->effect_first)[i]);
                }
                return;
            }
        }
        work->turret_effect_first_id = (part->turret_effect_first)[1];
        work->turret_effect_second_id = (part->turret_effect_second)[1];
        part->turret = Actor_alloc();
        if (part->turret != NULL) {
            record = &Actor0E_place_tbl[work->record_index * 20];
            ((OBJ_WORK *)part->turret)->flags = ((ACTOR0E_PLACE *)record)->spawn_flags;
            ((OBJ_WORK *)part->turret)->kind = ((ACTOR0E_PLACE *)record)->kind;
            ((OBJ_WORK *)part->turret)->variant = ((ACTOR0E_PLACE *)record)->variant;
            ((OBJ_WORK *)part->turret)->x4 = record[4];
            ((OBJ_WORK *)part->turret)->x5 = record[5];
            *(s32 *)&((OBJ_WORK *)part->turret)->xC = ((ACTOR0E_PLACE *)record)->spawn_bytes;
            {
                u8 *model = part->turret;

                *(SpawnSVec *)(model + 0x2C) = *(SpawnSVec *)((ACTOR0E_PLACE *)record)->position;
                *(SpawnSVec *)(model + 0x14) = *(SpawnSVec *)(model + 0x2C);
            }
            ((OBJ_WORK *)part->turret)->x_fixed = ((OBJ_WORK *)part->turret)->prev_x_fixed = ((OBJ_WORK *)part->turret)->x << 16;
            ((OBJ_WORK *)part->turret)->y_fixed = ((OBJ_WORK *)part->turret)->prev_y_fixed = ((OBJ_WORK *)part->turret)->y << 16;
            ((OBJ_WORK *)part->turret)->z_fixed = ((OBJ_WORK *)part->turret)->prev_z_fixed = ((OBJ_WORK *)part->turret)->z << 16;
            ((OBJ_WORK *)part->turret)->pitch = ((OBJ_WORK *)part->turret)->prev_pitch = 0;
            ((OBJ_WORK *)part->turret)->heading = ((OBJ_WORK *)part->turret)->prev_heading = ((ACTOR0E_PLACE *)record)->heading_sixteenths << 4;
            ((OBJ_WORK *)part->turret)->roll = ((OBJ_WORK *)part->turret)->prev_roll = 0;
            ((OBJ_WORK *)part->turret)->xD = work->id;
        } else {
            Actor_free(work);
            for (i = 0; i < 4; i++) {
                Effect_free((&part->effect_first)[i]);
            }
            return;
        }
    }
    work->pitch = 0;
    work->roll = 0;
    *(s32 *)&work->speed_x = 0;
    *(s32 *)&work->speed_z = 0;
    *(s32 *)&work->turn_a = 0;
    work->flags |= 2;
    Obj_model_set(work, 0);
    *(s32 *)&work->scale_x = 0x02000200;
    *(s32 *)&work->scale_z = 0x200;
    part->unk_35C = 0;
    part->unk_360 = 0;
    part->unk_364 = 0;
    part->unk_368 = 0;
    *(s32 *)&part->unk_36C = 0;
    part->unk_370 = 0;
    part->work_flags = 6;
    *(s32 *)&part->action_timer = 0;
    *(s32 *)&part->contact_attack = 0;
    part->hit_word = 0;
    part->unk_340 = 0;
    part->unk_350 = 0;
    work->life_before = work->life_max = work->life = Actor_param_tbl[work->kind][8] << 4;
    work->body_box = Actor0E_body_box;
    work->y_fixed = (work->y = Obj_ground_height_get(work)) << 16;
    work->mode = 1;
    if (work->part_flags & 0x40) {
        work->act = 2;
    } else {
        work->act = 0;
    }
    *(s16 *)&work->step = 0;
    work->color = 0x4210;
}

s32 Actor0E_damage_take();
extern s32 (*Actor0E_act_tbl[])();

/* Mode 1: takes a pending hit when flags allow, runs the action, counts down the timer at 0x332 and,
 * unless flag 8 is set, queues the actor for the test against solid objects. */
void Actor0E_play(ACTOR0E_WORK *actor) {
    s16 timer;

    if (actor->state.work_flags & 2) {
        Actor0E_damage_take();
    }
    Actor0E_act_tbl[actor->act](actor);
    timer = actor->state.countdown_timer;
    if (timer != 0) {
        actor->state.countdown_timer = (s16) (timer - 1);
    }
    if (!(actor->state.work_flags & 8)) {
        Obj_solid_add(actor, 3, -1, 0);
    }
}

void Effect_free(void *work);

/* Mode 2: frees the actor. Unless byte 0xF has bit 0x40, frees its two effects and, unless bit 2
 * says the second actor is gone, that actor and its two effects too. */
void Actor0E_free(ACTOR0E_WORK *actor) {
    Actor_free(actor);
    if (!(actor->part_flags & 0x40)) {
        Effect_free((void *)actor->state.effect_first);
        Effect_free((void *)actor->state.effect_second);
        if (!(actor->part_flags & 2)) {
            Actor_free((void *)actor->state.turret);
            Effect_free((void *)actor->state.turret_effect_first);
            Effect_free((void *)actor->state.turret_effect_second);
        }
    }
}

/* Action 0: only turns the spin angle and keeps the actor on the floor height under it. The contact
 * attack word at 0x330 is cleared. */
void Actor0E_act_wait(ACTOR0E_WORK *actor) {
    s16 floorY;

    actor->state.contact_attack = 0;
    actor->state.spin_angle = (u16) ((actor->state.spin_angle + 0x40) & 0xFFF);
    floorY = Obj_ground_height_get(actor);
    actor->y = floorY;
    actor->y_fixed = (s32) (floorY << 0x10);
}

/* Action 2, used without parts: spins until heading plus spin angle is a multiple of a quarter turn,
 * waits 15 frames, then fires two shots (kind 9, variant 1) in opposite directions from above, and
 * repeats. */
void Actor0E_act_shoot(ACTOR0E_WORK *actor) {
    ACTOR0E_STATE *work = &actor->state;
    SHOT09_WORK *shot;
    s16 i;

    actor->state.contact_attack = 0;
    switch (actor->step) {
    case 0:
        actor->state.spin_angle = (actor->state.spin_angle + 0x40) & 0xFFF;
        if ((actor->heading + actor->state.spin_angle) & 0x3FF) {
            break;
        }
        actor->step = 1;
        actor->state.action_timer = 0xF;
    case 1:
        if (--work->action_timer >= 0) {
            break;
        }
        i = 0;
        do {
            shot = (u8 *)Shot_alloc();
            if (shot != 0) {
                shot->flags = 1;
                shot->kind = 9;
                shot->variant = 1;
                *(ActorVector *)&shot->x = *(ActorVector *)&actor->x;
                *(ActorFixed *)&shot->x_fixed = *(ActorFixed *)&actor->x_fixed;
                if (i != 0) {
                    shot->aim_heading = ((u16)actor->heading + work->spin_angle + 0x800) & 0xFFF;
                } else {
                    shot->aim_heading = ((u16)actor->heading + work->spin_angle) & 0xFFF;
                }
                Vec_move_by_heading(&shot->x, &shot->x_fixed, shot->aim_heading, 0x600, -0x7C0, 0);
            }
        } while (++i < 2);
        actor->step = 0;
        break;
    }
    actor->y_fixed = (actor->y = Obj_ground_height_get(actor)) << 16;
}

#include "stage_w4_drop_vec.h"

/* Action 1, on life gone: a blast, then 10 frames of rising ever more slowly, a second blast, dropped
 * pickups and no more drawing; the second actor is put in mode 4. Made without parts, it then frees
 * itself. Otherwise it stays in step 2 until bit 2 of byte 0xF says the second actor is gone (that
 * actor sets it as it blows up), and then frees itself and its two effects. */
void Actor0E_act_die(ACTOR0E_WORK *work) {
    ACTOR0E_STATE *state = &work->state;
    EFFECT80_WORK *effect;

    switch (work->step) {
    case 0:
        work->step = 1;
        work->speed_y = -0x1E;
        work->accel_y = 3;
        effect = (u8 *)Effect_alloc();
        if (effect != 0) {
            effect->flags = 5;
            effect->kind = 0x80;
            effect->variant = 0x41;
            *(DropVec *)&effect->pos_x = *(DropVec *)&work->joint0_x;
        }
        work->part0_hidden = -1;
        work->state.contact_attack = 0;
        work->state.action_timer = 0xA;
        work->state.work_flags = (work->state.work_flags & 0xFFFB) | 8;
    case 1:
        if (--state->action_timer < 0) {
            work->step = 2;
            work->flags &= 0xFD;
            work->part_flags |= 4;
            effect = (u8 *)Effect_alloc();
            if (effect != 0) {
                effect->flags = 5;
                effect->kind = 0x80;
                effect->variant = 0x40;
                *(DropVec *)&effect->pos_x = *(DropVec *)&work->joint1_x;
            }
            Obj_drops_spawn(work, &work->joint0_x);
            if (!(work->part_flags & 0x42)) {
                (state->turret)[8] = 4;
            }
        } else {
            Obj_move_by_heading(work, 0, work->speed_y << 4, 0);
            work->speed_y += (u16)work->accel_y;
            Obj_map_collide((UpdateActor *)work);
            break;
        }
    case 2:
        if (!(work->part_flags & 0x40)) {
            if (work->part_flags & 2) {
                Actor_free(work);
                Effect_free((void *)state->effect_first);
                Effect_free((void *)state->effect_second);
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
s32 Actor0E_damage_take(ACTOR0E_WORK *actor) {
    s32 hit = (s32)actor->state.hit_word;
    s32 damage = hit & 0xFFFFFF;

    if (damage != 0) {
        if (hit & 0x38000000) {
            actor->life_before = (u16)actor->life;
            if ((s16)(actor->life -= damage) <= 0) {
                actor->act = 1;
                *(u16 *)&actor->step = 0;
                actor->state.work_flags &= 0xFFFD;
                Sound_call2(0xA2, &actor->x);
            } else {
                Sound_call2(0xA0, &actor->x);
            }
            actor->color = 0x7FFF;
        } else {
            Sound_call2(0xA3, &actor->x);
        }
    }
    return 1;
}

extern s32 (*Actor13_r1_mode_tbl[])();

/* Entry: runs the mode routine, then clears the hit word at 0x35C. */
void Actor13_r1_main(ACTOR13_R1_WORK *actor) {
    Actor13_r1_mode_tbl[actor->mode]();
    actor->state.hit_word = 0;
}

#include "stage_w5_rect_80107d28.h"
extern u8 Actor13_r1_body_box[];
extern u8 Actor13_r1_examine_box[];
void Actor13_r1_play(u8 *);

/* Mode 0: sets the model, the life (0x80), the point the last action walks to (body + 0x34) and
 * flag 2 (take hits), then starts play with animation 0x14 and runs its first frame. */
void Actor13_r1_init(ACTOR13_R1_WORK *actor) {
    ACTOR13_R1_STATE *body = &actor->state;
    Rect_80107D28 saved;

    actor->flags |= 2;
    if (actor->variant != 0) {
        Obj_model_set(actor, (s32)(&actor->variant));
    } else {
        Obj_model_set(actor, 0);
    }
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x200;
    actor->color = 0x4210;
    body->act_flags |= 2;
    *(s32 *)&body->wait_timer = 0;
    body->unk_350 = 0;
    body->hit_word = 0;
    body->unk_360 = 0;
    saved = *(Rect_80107D28 *)&actor->x_fixed;
    body->walk_target_x = 0x5905;
    body->walk_target_z = 0x26A2;
    body->walk_target_y = 0;
    actor->life = 0x80;
    actor->life_max = 0x80;
    actor->life_before = 0x80;
    actor->body_box = Actor13_r1_body_box;
    actor->examine_box = Actor13_r1_examine_box;
    actor->speed_x = 0;
    actor->speed_y = 0;
    actor->speed_z = 0;
    actor->mode = 1;
    actor->act = 0;
    *(s16 *)&actor->step = 0;
    Obj_anim_set(actor, 0x14, 0);
    Actor13_r1_play(actor);
}

extern void (*Actor13_r1_act_tbl[])();

typedef struct {
    /* 0x00 */ u16 flags;
    /* 0x02 */ s16 seed;
    /* 0x04 */ u8 pad04[8];
    /* 0x0C */ ActorVector shadow;
    /* 0x14 */ s32 shadowWork;
} Body_80107E54;

/* Mode 1: runs the action. When the action sets body flag 1: action 0 goes to 1, 1 goes to 2, and 2
 * frees the actor and sets story flag 0xC. Then animates, draws the shadow, queues the solid object
 * test and, with flag 2, adds a hit sphere. */
void Actor13_r1_play(u8 *arg0) {
    UpdateActor *actor = (UpdateActor *)arg0;
    Body_80107E54 *body;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->color = 0x4210;
    *(s16 *)((u8 *)actor + 0x34A) = rand();
    Actor13_r1_act_tbl[actor->step](actor);
    body = (Body_80107E54 *)((u8 *)actor + 0x348);
    if (body->flags & 1) {
        switch (actor->step) {
        case 2:
            Actor_free(actor);
            Sce_flag_on(0xC);
            break;
        case 0:
            actor->step = 1;
            break;
        case 1:
            actor->step = 2;
            break;
        }
        *(s16 *)((u8 *)actor + 0xA) = 0;
        body->flags &= 0xFFFE;
    }
    if (actor->prevAction != actor->action) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
    if (actor->flags & 1) {
        Obj_solid_add(actor, 3, -1, 0);
    }
    if ((actor->flags & 1) && (body->flags & 2)) {
        body->shadow = actor->pos;
        body->shadow.y -= 0x50;
        Hit_sphere_add(&body->shadow, 0x50, 0, 0x8000, actor->x1, &body->shadowWork, 0x4000000, 0x800000, 0x80);
    }
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor13_r1_free alone has 144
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
void Actor13_r1_free(void) {
    Actor_free();
}

extern s32 Actor_live_bits;
extern s32 Moji_flag;
s32 Sce_flag_off(s32);
void MojiTaskExec2(s32, s32);

typedef struct {
    u8 pad0[2];
    u8 kind;
    u8 pad3[0x14 - 3];
    s16 x, y, z;
    u8 pad1A[0x3C0 - 0x1A];
} Prop_801080B8;
typedef struct {
    s8 x, z;
    u8 width, depth;
} Zone_801080B8;
typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 wait;
    u8 pad6[0x14 - 6];
    s32 hit;
} Work_801080B8;
extern Prop_801080B8 Actor_pool[];
extern Zone_801080B8 Actor13_r1_zone;

/* Action 0, waiting: notes (body flag 8) whether no actor of another kind stands in the zone. Examined
 * with the zone empty it sets story flag 0x60C and turns to 0x5D4; otherwise it shows a message
 * (script + 4). Also a message when hit (+ 5), every 450 frames while the player is outside the zone
 * (+ 0), and once when the player is inside (+ 0, story flags 0x60A and 0x60B off). The outside
 * message is what lets the inside one show again. Never ends by its own code. */
void Actor13_r1_act_wait(ACTOR13_R1_WORK *actor) {
    PLAYER_WORK *player = Player_work;
    Work_801080B8 *work = (Work_801080B8 *)(&actor->state.act_flags);
    Prop_801080B8 *other;
    u8 step;
    s16 i;
    s32 dx, dz;

    step = actor->step;
    switch (step) {
    case 0:
        actor->step = step + 1;
        actor->anim_no = 0x14;
        work->wait = 0x3C;
    case 1:
        for (i = 0, other = Actor_pool; i < 0x10; i++, other++) {
            if ((Actor_live_bits & (0x80000000U >> i)) && other->kind != 0x13 &&
                (u8)((other->x >> 9) - Actor13_r1_zone.x) < Actor13_r1_zone.width &&
                (u8)((other->z >> 9) - Actor13_r1_zone.z) < Actor13_r1_zone.depth) {
                break;
            }
        }
        if (i == 0x10) {
            work->flags |= 8;
        } else {
            work->flags &= 0xFFF7;
        }
        if (work->wait) {
            work->wait--;
        }
        dx = (player->x >> 9) - Actor13_r1_zone.x;
        dz = (player->z >> 9) - Actor13_r1_zone.z;
        if (player->examine_obj == actor) {
            player->examine_obj = 0;
            if (work->flags & 8) {
                if (Moji_flag >= 0) {
                    Sce_flag_on(0x60C);
                    actor->heading = 0x5D4;
                }
            } else {
                if (Moji_flag >= 0) {
                    work->wait = 0x1C2;
                    MojiTaskExec2(4, actor->message_base + 4);
                }
            }
        } else if (work->hit & 0xFFFFFF) {
            if (Moji_flag >= 0) {
                work->wait = 0x1C2;
                MojiTaskExec2(4, actor->message_base + 5);
            }
        } else if ((u32)dx >= Actor13_r1_zone.width || (u32)dz >= Actor13_r1_zone.depth) {
            if (work->wait == 0) {
                work->wait = 0x1C2;
                work->flags &= 0xFFFB;
                MojiTaskExec2(4, actor->message_base);
            }
        } else {
            if (!(work->flags & 4)) {
                work->flags |= 4;
                Sce_flag_off(0x60A);
                Sce_flag_off(0x60B);
                MojiTaskExec2(4, actor->message_base);
            }
        }
        break;
    case 2:
        break;
    }
}

s32 Talk_start(void *, s32, s32, s32);
extern s32 Moji_flag;

/* Action 1: when the pose frame at 0xA4 is 0xF or 0x23, sets animation 0x15 and queues a talk (message
 * script + 6); once no message is showing, sets body flag 1 to end the action. */
void Actor13_r1_act_talk(ACTOR13_R1_WORK *actor) {
    s32 step;
    u8 frame;
    u8 stepByte;

    stepByte = actor->step;
    step = stepByte & 0xFF;
    switch (step) {                              /* irregular */
    case 0:
        frame = actor->anim_frame;
        if ((frame == 0xF) || (frame == 0x23)) {
            actor->step = (u8) (stepByte + 1);
            actor->anim_no = 0x15;
            Talk_start(&actor->x, 2, 0, actor->message_base + 6);
            return;
        }
        return;
    case 1:
        if (Moji_flag >= 0) {
            actor->state.act_flags = (u16) (actor->state.act_flags | 1);
        }
        break;
    }
}

#include "stage_w6_charge.h"
extern W6Kind108430 Actor13_r1_trail_offset_tbl[];
extern W6Spot108430 Actor13_r1_trail_pos;
extern W6Fix108430 Actor13_r1_trail_fixed;
extern s16 Actor13_r1_trail_pos_y;
extern s16 Actor13_r1_trail_pos_z;

/* Action 2: sets story flag 0x60D and moves off, turning toward the point at body + 0x34, with
 * gravity. From the 8th frame on it leaves an effect (kind 0x83) every frame, since the timer is not
 * set again, at one of four small offsets picked by the random seed. Ends the action within about 45
 * units of the point. */
void Actor13_r1_act_leave(ACTOR13_R1_WORK *actor) {
    ACTOR13_R1_STATE *body = &actor->state;
    EFFECT83_WORK *effect;
    s32 flags;
    s32 dx;
    s32 dz;

    switch (actor->step) {
    case 0:
        actor->step++;
        actor->anim_no = 2;
        actor->speed_x = 0x180;
        actor->speed_y = 0x180;
        actor->accel_y = 0xC0;
        body->wait_timer = 8;
        Sce_flag_on(0x60D);
    case 1:
        actor->heading = ((u16)actor->heading + Vec_turn_step(&actor->x, (void *)(&body->walk_target_x), actor->heading, 0x60)) & 0xFFF;
        Obj_move_by_heading(actor, actor->speed_x, actor->speed_y, 0);
        flags = Obj_map_collide((UpdateActor *)actor);
        if (actor->y != actor->prev_y) {
            actor->speed_y += (u16)actor->accel_y;
        }
        if (flags & 0x1000) {
            if (actor->speed_y != 0x180) {
                Sound_call(0x117, 0, 0);
            }
            actor->speed_y = 0x180;
        }
        dx = actor->x - body->walk_target_x;
        dz = actor->z - body->walk_target_z;
        if (body->wait_timer == 0 || --body->wait_timer == 0) {
            effect = (u8 *)Effect_alloc();
            if (effect != NULL) {
                s32 angle;
                s32 lift;

                effect->flags = 3;
                effect->kind = 0x83;
                effect->variant = 0;
                Actor13_r1_trail_pos = *(W6Spot108430 *)&actor->x;
                Actor13_r1_trail_fixed = *(W6Fix108430 *)&actor->x_fixed;
                lift = rand();
                angle = actor->heading;
                Vec_move_by_heading(&Actor13_r1_trail_pos, &Actor13_r1_trail_fixed, (angle + 0x800) & 0xFFF,
                              Actor13_r1_trail_offset_tbl[(u16)body->random & 3].a, -((lift & 0x1F) << 4),
                              Actor13_r1_trail_offset_tbl[(u16)body->random & 3].b);
                /* 0x1C and 0x1E of the effect are pos_x and pos_y. Read by offset: a struct member here changes the code. */
                M2C_FIELD(effect, s16 *, 0x1C) = Actor13_r1_trail_pos.x;
                M2C_FIELD(effect, s16 *, 0x1E) = Actor13_r1_trail_pos_y;
                effect->pos_z = Actor13_r1_trail_pos_z;
            }
        }
        if (dx * dx + dz * dz < 0x800) {
            body->act_flags |= 1;
        }
        break;
    }
    if (actor->anim_mark == 1) {
        Sound_call(0x116, 0, 0);
    }
}

extern s32 (*Actor19_mode_tbl[])();

/* Actor kind 0x19, once a frame: keeps the last pose, draws a random word, runs the mode routine, restarts
   or steps the animation, queues the shadow, and while bit 0 of byte 0 and flag 4 of the work flags are set adds its hit
   sphere with the attack power held in the work area. */
void Actor19_main(ACTOR19_WORK *actor) {
    ACTOR19_STATE *work;

    actor->last_anim = actor->anim_no;
    *(ActorVector *)&actor->prev_x = *(ActorVector *)&actor->x;
    *(ActorFixed *)&actor->prev_x_fixed = *(ActorFixed *)&actor->x_fixed;
    *(ActorVector *)&actor->prev_pitch = *(ActorVector *)&actor->pitch;
    actor->color = 0x4210;
    actor->state.random = rand();
    Actor19_mode_tbl[actor->mode](actor);
    work = &actor->state.work_flags;
    if (actor->last_anim != actor->anim_no) {
        Obj_anim_set(actor, actor->anim_no, 0);
    } else {
        Obj_anim_step(actor);
    }
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
    if ((actor->flags & 1) && (work->work_flags & 4)) {
        *(ActorVector *)&work->hit_sphere_x = *(ActorVector *)&actor->joint0_x;
        Hit_sphere_add(&work->hit_sphere_x, 0x30, 0, 0x8000, actor->id, &work->hit_word, work->attack_power | 0x04880000, 0x800000, 0);
    }
    work->hit_word = 0;
}

extern u8 Actor19_body_box[];

/* Sets up the actor: model, scale, colour, sight probe, body box and life from Actor_param_tbl. Keeps the
   flag number from 0x1A at 0x37C. Variant 0 starts in the wait action; variant 1 whose story flag is still off
   waits hidden, with no damage taken and no hit sphere; otherwise it starts walking. */
void Actor19_init(ACTOR19_WORK *work) {
    s32 floor_y;
    s32 life;
    u8 **table;

    work->pitch = 0;
    work->roll = 0;
    *(s32 *)&work->turn_a = 0;
    work->flags |= 2;
    Obj_model_set(work, 0);
    *(s32 *)&work->scale_x = 0x02000200;
    *(s32 *)&work->scale_z = 0x200;
    *(u16 *)&work->state.work_flags = 0xE;
    *(s32 *)&work->state.action_timer = 0;
    *(s32 *)&work->state.attack_power = 0;
    table = (u8 **)(work->kind * 4 + (s32)Actor_param_tbl);
    work->state.hit_word = 0;
    work->state.unk_360 = 0;
    Sight_probe_init(&work->state.sight_probe[0], (*table)[0xF], -0x60);
    work->state.story_flag = work->placed_story_flag;
    work->state.unk_37E = 4;
    work->placed_story_flag = 0;
    life = Actor_param_tbl[work->kind][8];
    work->body_box = Actor19_body_box;
    work->examine_box = 0;
    work->life_before = work->life_max = work->life = life;
    switch (work->variant) {
    case 0:
        floor_y = Obj_ground_height_get(work);
        work->y = floor_y;
        work->y_fixed = floor_y << 16;
        work->mode = 1;
        work->act = 0;
        *(s16 *)&work->step = 0;
        Obj_anim_set(work, 0, 0);
        break;
    case 1:
        if (!Sce_flag_test(work->state.story_flag)) {
            work->mode = 1;
            work->act = 4;
            work->step = 0xFF;
            work->xB = 0;
            work->flags &= 0xFD;
            Obj_anim_set(work, 0, 0);
            work->state.work_flags = (work->state.work_flags | 0x40) & 0xFFF9;
            break;
        }
    default:
        floor_y = Obj_ground_height_get(work);
        work->y = floor_y;
        work->y_fixed = floor_y << 16;
        work->mode = 1;
        work->act = 1;
        *(s16 *)&work->step = 0;
        Obj_anim_set(work, 0, 0);
        work->turn_rate = 0;
        break;
    }
    work->color = 0x4210;
}

void Obj_drops_spawn(void *, void *);
s32 Actor19_action_pick(ACTOR19_WORK *work);
s32 Actor19_damage_take(ACTOR19_WORK *actor);

typedef struct { s16 x, y, z, pad; } Vec_80104BE4;
typedef struct {
    u8 kind, pad1, size, look;
    u8 pad4[0x34];
    Vec_80104BE4 pos;
} Effect_80104BE4;
typedef struct {
    u16 flags;
    u8 pad2[8];
    s16 rest;
    u8 padC[0x18];
    u8 sight[0x12];
    s16 fuse;
} Work_80104BE4;
typedef struct {
    u8 pad0[9];
    u8 routine;
    s16 stage;
    u8 padC[8];
    Vec_80104BE4 pos;
    u8 pad1C[0x164];
    u8 centre[0x1C8];
    Work_80104BE4 work;
} Actor_80104BE4;

/* One frame: flies the sight probe while asked to, takes pending damage, runs the action, and when that
   reports done picks the next (thrown or leaping -> look around; looking -> chase if the player was seen).
   When dying, counts a short fuse down, then leaves a blast, throws out its pickups and is freed. */
void Actor19_play(void *arg) {
    extern void (*Actor19_act_tbl[])();
    Actor_80104BE4 *actor = arg;
    Work_80104BE4 *work = &actor->work;
    Effect_80104BE4 *blast;

    if (work->flags & 0x20) {
        if (((s32 (*)(void *, void *))Sight_probe_check)(work->sight, actor) != 0) {
            work->flags |= 0x10;
        } else {
            work->flags &= 0xFFEF;
        }
    }
    if (work->flags & 2) {
        ((void (*)(void *))Actor19_damage_take)(actor);
    }
    Actor19_act_tbl[actor->routine](actor);
    if (work->flags & 1) {
        switch (actor->routine) {
        case 4:
            actor->routine = 3;
            break;
        case 5:
            actor->routine = 3;
            break;
        case 3:
            if (work->flags & 0x10) {
                actor->routine = 2;
            } else {
                ((void (*)(void *))Actor19_action_pick)(actor);
            }
            break;
        default:
            ((void (*)(void *))Actor19_action_pick)(actor);
            break;
        }
        actor->stage = 0;
        work->flags &= 0xFFFE;
    }
    if (work->rest != 0) {
        work->rest--;
    }
    if ((work->flags & 0x80) && --work->fuse < 0) {
        blast = ((void *(*)(void))Effect_alloc)();
        if (blast != 0) {
            blast->kind = 5;
            blast->size = 0x80;
            blast->look = 0x41;
            blast->pos = actor->pos;
        }
        ((void (*)(void *))Actor_free)(actor);
        ((void (*)(void *, void *))Obj_drops_spawn)(actor, actor->centre);
        ((void (*)(s32, void *))Sound_call2)(0xA1, actor->centre);
    }
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor19_free alone has 144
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
void Actor19_free(void) {
    Actor_free();
}

#include "stage_w3_timer.h"

/* Action 0: waits 60 frames, then reports done. */
void Actor19_act_wait(ACTOR19_WORK *actor) {
    W3Timer *work = (W3Timer *)(&actor->state.work_flags);

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 0;
        work->time = 0x3C;
        work->step = 0;
        work->flags &= 0xFFDF;
    case 1:
        if (--work->time < 0) {
            work->flags |= 1;
        }
        break;
    }
}

#include "stage_w4_step_back.h"
#define W4S ((StepBackActor *)work)
/* Action 1: walks, turning by the rate at 0x66 each frame, the speed starting over every 25 frames. Turns
   round at a wall or a rise of more than 0x20; a drop of more than 0x20 sends it into the tumble action.
   Reports done after 50 frames. */
void Actor19_act_walk(ACTOR19_WORK *work) {
    ACTOR19_STATE *work_area = &work->state;
    s32 map_hit;
    s32 drop;

    switch (work->step) {
    case 0:
        work->step = 1;
        work->anim_no = 1;
        work->speed_x = 0x30;
        work->accel_x = 4;
        work->state.action_timer = 0x32;
        work->state.speed_timer = 0x19;
        work->state.attack_power = 0;
        work->state.work_flags &= 0xFFDF;
    case 1:
        if (--work_area->speed_timer < 0) {
            work_area->speed_timer = 0x19;
            work->speed_x = 0x30;
        }
        work->heading = ((u16)work->heading + (u16)work->turn_rate) & 0xFFF;
        Obj_move_by_heading(work, work->speed_x, 0, 0);
        work->speed_x += (u16)work->accel_x;
        map_hit = Obj_map_collide(work);
        W4S->pos.y = Obj_ground_height_get(work);
        W4S->fpos.y = W4S->pos.y << 16;
        if (map_hit & 0xF00) {
            work->heading = ((u16)work->heading + 0x800) & 0xFFF;
            W4S->pos = W4S->prevPos;
            W4S->fpos = W4S->prevFpos;
        }
        drop = W4S->pos.y - W4S->prevPos.y;
        if (drop > 0x20) {
            W4S->pos = W4S->prevPos;
            W4S->fpos = W4S->prevFpos;
            work->act = 4;
            *(s16 *)&work->step = 0;
            return;
        }
        if ((drop >= 0 && drop > 0x20) || (drop < 0 && W4S->prevPos.y - W4S->pos.y > 0x20)) {
            work->heading = ((u16)work->heading + 0x800) & 0xFFF;
            W4S->pos = W4S->prevPos;
            W4S->fpos = W4S->prevFpos;
        }
        if (--work_area->action_timer < 0) {
            work_area->work_flags |= 1;
        }
        break;
    }
}

#include "stage_w5_vec.h"

/* Action 2: chases the player, moving each frame by the distance in the animation frame's event byte. Turns
   round at walls and rises; a drop goes to the tumble action. Close to the player, with each roughly facing
   the other, it starts the leap. Reports done once the player is no longer seen. */
void Actor19_act_chase(ACTOR19_WORK *actor) {
    ACTOR19_STATE *work = &actor->state.work_flags;
    PLAYER_WORK *player = Player_work;
    s32 map_hit;
    s32 floor_y;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 2;
        actor->speed_x = 0x100;
        actor->accel_x = 0x10;
        actor->state.action_timer = 0xC;
        actor->state.attack_power = 0;
    case 1:
        if (--work->action_timer < 0) {
            actor->speed_x = 0x100;
            work->action_timer = 0xC;
        }
        actor->heading = ((u16)actor->heading + Vec_turn_step(&actor->x, &player->x, actor->heading, 0x30)) & 0xFFF;
        Obj_move_by_heading(actor, actor->anim_event, 0, 0);
        actor->speed_x += (u16)actor->accel_x;
        map_hit = Obj_map_collide(actor);
        floor_y = Obj_ground_height_get(actor);
        actor->y = floor_y;
        actor->y_fixed = floor_y << 16;
        if (map_hit & 0xF00) {
            actor->heading = ((u16)actor->heading + 0x800) & 0xFFF;
            *(W5Vec16 *)&actor->x = *(W5Vec16 *)&actor->prev_x;
            *(W5Vec32 *)&actor->x_fixed = *(W5Vec32 *)&actor->prev_x_fixed;
        }
        if (actor->y - actor->prev_y > 0x20) {
            *(W5Vec16 *)&actor->x = *(W5Vec16 *)&actor->prev_x;
            *(W5Vec32 *)&actor->x_fixed = *(W5Vec32 *)&actor->prev_x_fixed;
            actor->act = 4;
            *(u16 *)&actor->step = 0;
            actor->anim_no = actor->last_anim;
            break;
        }
        if ((actor->y - actor->prev_y >= 0 && actor->y - actor->prev_y > 0x20) || (actor->y - actor->prev_y < 0 && actor->prev_y - actor->y > 0x20)) {
            actor->heading = ((u16)actor->heading + 0x800) & 0xFFF;
            *(W5Vec16 *)&actor->x = *(W5Vec16 *)&actor->prev_x;
            *(W5Vec32 *)&actor->x_fixed = *(W5Vec32 *)&actor->prev_x_fixed;
        }
        if (actor->player_dist <= 0x1E847) {
            if (Vec_facing_check_fixed(&actor->x_fixed, actor->heading, 0x40, &player->x_fixed, player->heading, 0x400) != 0) {
                actor->act = 5;
                *(u16 *)&actor->step = 0;
                actor->anim_no = actor->last_anim;
                break;
            }
        }
        if (!(work->work_flags & 0x10)) {
            work->work_flags = (work->work_flags | 1) & 0xFFDF;
        }
        break;
    }
}

RODATA_WORDS(Actor04_hit_dir_origin, "0x00000000, 0x00000000");
extern void Sight_probe_reset(u8 *);
extern s32 Vec_facing_check_fixed(void *, s32, s32, void *, s32, s32);

typedef struct { s16 x, y, z, pad; } Vec16_801053B8;
typedef struct { s32 x, y, z, pad; } Vec32_801053B8;

typedef struct {
    u16 flags, random;
    s16 timer, count, step;
    u8 padA[0x1A];
    u8 effect[8];
} Work_801053B8;

typedef struct {
    u8 pad0[0xA];
    u8 stage;
    u8 padB[9];
    Vec16_801053B8 pos;
    Vec32_801053B8 fixed;
    Vec16_801053B8 prevPos;
    Vec32_801053B8 prevFixed;
    u8 pad44[0x12];
    s16 angle;
    u8 pad58[0x54];
    u8 action;
    u8 padAD[0x348 - 0xAD];
    Work_801053B8 work;
} Actor_801053B8;

#define ABS_801053B8(x) ((x) < 0 ? -(x) : (x))

/* Action 3: hops back, then looks one way and the other for a random number of turns (fewer when it already
   faces the player), with the sight probe on. Seeing the player cuts the looking short. Ends with a step
   forward and reports done. */
void Actor19_act_search(void *arg) {
    Actor_801053B8 *actor = arg;
    Work_801053B8 *work = &actor->work;
    Actor_801053B8 *player = (Actor_801053B8 *)&Player_work;

    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 7;
        work->timer = 0xC;
        work->step = 0;
        ((void (*)(void *))Sight_probe_reset)(work->effect);
    case 1:
        if (--work->timer < 0) {
            actor->stage = 2;
            actor->action = (work->random & 1) + 0xC;
            work->timer = 6;
            work->flags |= 0x20;
        } else {
            if (work->timer >= 3) {
                ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, -0x50, 0, 0);
                ((s32 (*)(void *))Obj_map_collide)(actor);
                actor->pos.y = ((s32 (*)(void *))Obj_ground_height_get)(actor);
                actor->fixed.y = actor->pos.y << 16;
                if (ABS_801053B8(actor->pos.y - actor->prevPos.y) > 0x20) {
                    actor->pos = actor->prevPos;
                    actor->fixed = actor->prevFixed;
                }
            }
            break;
        }
    case 2:
        if (--work->timer < 0) {
            actor->stage = 3;
            actor->action += 2;
            work->timer = (work->random & 7) + 8;
            if (((s32 (*)(void *, s32, s32, void *, s32, s32))Vec_facing_check_fixed)(&actor->fixed, actor->angle, 0x400, &player->fixed, player->angle, 0x800)) {
                work->count = (work->random & 3) + 1;
            } else {
                work->count = (work->random & 7) + 3;
            }
        } else {
            break;
        }
    case 3:
        if (--work->timer < 0) {
            if (--work->count < 0) {
                actor->stage = 4;
                actor->action += 2;
                work->timer = 0xD;
            } else {
                actor->action ^= 1;
                work->timer = (work->random & 7) + 7;
                break;
            }
        } else {
            if (work->flags & 0x10) {
                work->count = 0;
            }
            break;
        }
    case 4:
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x33, 0, 0);
        ((s32 (*)(void *))Obj_map_collide)(actor);
        actor->pos.y = ((s32 (*)(void *))Obj_ground_height_get)(actor);
        actor->fixed.y = actor->pos.y << 16;
        if (ABS_801053B8(actor->pos.y - actor->prevPos.y) > 0x20) {
            actor->pos = actor->prevPos;
            actor->fixed = actor->prevFixed;
        }
        if (--work->timer < 0) {
            work->flags |= 1;
        }
        break;
    }
}
#undef ABS_801053B8

#include "stage_hop_debris.h"

/* Action 4, tumble: thrown up and along, bounces once with a second hop, and reports done on the second
   landing. Step 0xFF first waits for the story flag kept at 0x37C (the hidden start), with a random throw. */
void Actor19_act_tumble(ACTOR19_WORK *actor) {
    HopDebris *tumble = (HopDebris *)(&actor->state.work_flags);
    s32 map_hit;

    switch (actor->step) {
    case 0xFF:
        if (Sce_flag_test(actor->state.story_flag) == 0) {
            break;
        }
        actor->flags |= 2;
        actor->state.work_flags |= 6;
    case 0:
        actor->step = 1;
        actor->anim_no = 4;
        if (tumble->flags & 0x40) {
            actor->speed_x = (tumble->random & 3) << 7;
            actor->speed_y = (-(tumble->random & 0x30) + 1) << 4;
            actor->accel_y = (((tumble->random >> 3) & 6) + 1) << 4;
            tumble->flags &= 0xFFBF;
        } else {
            actor->speed_x = 0x200;
            actor->speed_y = -0x100;
            actor->accel_y = 0x40;
            actor->heading &= 0xFFF;
        }
        tumble->timer = 0x10;
        tumble->bounces = 0;
        tumble->unk08 = 0;
        tumble->flags &= 0xFFD7;
    case 2:
        if ((s16)--tumble->timer < 0) {
            actor->step = 1;
            actor->speed_x = 0x88;
            actor->speed_y = -0xF0;
            actor->accel_y = 0x30;
        }
    case 1:
        Obj_move_by_heading(actor, actor->speed_x, actor->speed_y, 0);
        actor->speed_y += (u16)actor->accel_y;
        map_hit = Obj_map_collide(actor);
        if (map_hit & 0xF00) {
            actor->speed_x = 0;
        }
        if (map_hit & 0x1000) {
            if ((s16)++tumble->bounces == 1) {
                actor->step = 2;
                actor->anim_no = 5;
                actor->speed_x = 0xF0;
                actor->speed_y = 0;
                actor->accel_y = 0;
                tumble->timer = 2;
            } else {
                tumble->flags |= 9;
            }
        }
        break;
    }
}

typedef struct { s16 x, y, z, pad; } Vec16_80105974;
typedef struct { s32 x, y, z, pad; } Fine_80105974;

typedef struct {
    u8 pad0[0xA];
    u8 pause;
} Move_80105974;

typedef struct {
    u16 flags, seed;
    s16 timer, pad6, pause;
    u8 padA[0xA];
    s32 hit;
} Work_80105974;

typedef struct {
    u8 pad0[2];
    u8 moveSet;
    u8 pad3[6];
    u8 stage, step, count;
    u8 padC[8];
    Vec16_80105974 pos;
    Fine_80105974 fine;
    Vec16_80105974 oldPos;
    Fine_80105974 oldFine;
    s16 speed;
    u8 pad46[0x10];
    s16 angle;
    u8 pad58[0x54];
    u8 action;
    u8 padAD[0x348 - 0xAD];
    Work_80105974 work;
} Actor_80105974;

/* Action 5, leap: draws back, jumps, falls along a square-of-time curve until it lands, then slides and
   reports done. Its attack power is the byte at 0xA of its Actor_param_tbl row, dropped on landing or on
   touching the player; touching the player in the air turns it round into the tumble action. */
void Actor19_act_leap(void *arg) {
    Actor_80105974 *actor = arg;
    Work_80105974 *work = &actor->work;
    s32 map_hit;
    s32 floor_y;

    if (work->hit & 0x2000000) {
        work->pause = 0;
    }
    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->action = 7;
        work->timer = 9;
        work->pause = (*(Move_80105974 ***)&Actor_param_tbl)[actor->moveSet]->pause;
        work->flags &= ~0x20;
    case 1:
        if (--work->timer < 0) {
            actor->step = 2;
            actor->action = 8;
            work->timer = 0xB;
        } else {
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, -0x50, 0, 0);
            ((s32 (*)(void *))Obj_map_collide)(actor);
            floor_y = ((s32 (*)(void *))Obj_ground_height_get)(actor);
            actor->pos.y = floor_y;
            actor->fine.y = floor_y << 16;
            if (actor->pos.y - actor->oldPos.y >= 0 ? actor->pos.y - actor->oldPos.y > 0x20 : actor->oldPos.y - actor->pos.y > 0x20) {
                actor->pos = actor->oldPos;
                actor->fine = actor->oldFine;
            }
            break;
        }
    case 2:
        if (--work->timer < 0) {
            actor->step = 3;
            actor->action = 9;
            work->timer = -3;
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x640, -0x5A0, 0);
            ((s32 (*)(void *))Obj_map_collide)(actor);
            ((void (*)(s32, void *))Sound_call2)(0xBA, &actor->pos);
        }
        break;
    case 3:
        work->timer++;
        if (work->timer < 0) {
            actor->pos.y -= work->timer * work->timer * 4;
        } else {
            actor->pos.y += work->timer * work->timer * 4;
        }
        actor->fine.y = actor->pos.y << 16;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x370, 0, 0);
        map_hit = ((s32 (*)(void *))Obj_map_collide)(actor);
        if (map_hit & 0xF00) {
            actor->speed = 0;
        }
        if (map_hit & 0x1000) {
            actor->step = 4;
            actor->action = 0xA;
            work->timer = 0xA;
            work->pause = 0;
        }
        if (work->hit & 0x2000000) {
            actor->stage = 4;
            *(s16 *)&actor->step = 0;
            actor->angle = (actor->angle + 0x800) & 0xFFF;
            work->pause = 0;
        }
        break;
    case 4:
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0xA0, 0, 0);
        ((s32 (*)(void *))Obj_map_collide)(actor);
        floor_y = ((s32 (*)(void *))Obj_ground_height_get)(actor);
        actor->pos.y = floor_y;
        actor->fine.y = floor_y << 16;
        if (actor->pos.y - actor->oldPos.y >= 0 ? actor->pos.y - actor->oldPos.y > 0x20 : actor->oldPos.y - actor->pos.y > 0x20) {
            actor->pos = actor->oldPos;
            actor->fine = actor->oldFine;
        }
        if (--work->timer <= 0) {
            work->flags |= 1;
        }
        break;
    }
}

extern u8 Actor19_action_weight_tbl[];

/* Picks the next action from a weighted roll of 16: look around, or walk turning one way or the other.
   The case for a straight walk has no break, in the original's machine code too, so its turn rate of 0 is
   overwritten by the next case's 0x10 and a straight walk is never picked (a fault of the original game). */
s32 Actor19_action_pick(ACTOR19_WORK *work) {
    s16 total = 0;
    s16 i;
    s32 roll = work->state.random & 0xF;

    for (i = 0; i < 4; i++) {
        total += Actor19_action_weight_tbl[i];
        if (roll < total) {
            break;
        }
    }
    work->act = 1;
    switch (i) {
    case 0:
        work->act = 3;
        break;
    case 1:
        work->turn_rate = 0;
    case 2:
        work->turn_rate = 0x10;
        break;
    case 3:
        work->turn_rate = -0x10;
        break;
    }
    return 1;
}

#include "stage_effect_pos.h"
extern EffectPos Actor19_damage_zero_point;
s32 Sound_call2(s32, void *);
s32 Vec_heading(void *, void *);

/* Takes a pending hit: life goes down and the damage is piled up; a heavy hit or a full pile starts the tumble
   action. It is first turned in line with the hit: to the hit point when that is ahead, straight away from it
   when behind, or along the hit's direction when no point is given. The tumble goes the way it then faces. At
   zero life it stops taking damage and lights the dying fuse. The hit sound differs by case. Always returns 1. */
s32 Actor19_damage_take(ACTOR19_WORK *actor) {
    EffectPos origin = Actor19_damage_zero_point;
    ACTOR19_STATE *work = &actor->state;
    u32 hit = actor->state.hit_word;
    s32 damage;
    s16 angle;
    s16 new_heading;

    damage = hit & 0xFFFFFF;
    if (damage) {
        if (hit & 0x38000000) {
            actor->life_before = (u16)actor->life;
            actor->life -= damage;
            if (actor->life <= 0) {
                actor->state.work_flags = (actor->state.work_flags & 0xFFFD) | 0x88;
                damage = Actor_param_tbl[actor->kind][9];
            }
            if (actor->state.work_flags & 8) {
                actor->state.damage_pile += damage;
                if ((actor->state.hit_word & 0x20000000) || actor->state.damage_pile >= Actor_param_tbl[actor->kind][9]) {
                    Sound_call2(0xA2, &actor->x);
                    if (work->hit_point_is_pos & 1) {
                        angle = Vec_heading(&actor->x, &work->hit_point[0]);
                        new_heading = angle;
                        if (((actor->heading - angle + 0x400) & 0xFFF) < 0x800) {
                            /* The nested loops only weigh this use, which puts new_heading in a0. */
                            do { do { actor->heading = new_heading; } while (0); } while (0);
                        } else {
                            actor->heading = (angle + 0x800) & 0xFFF;
                        }
                    } else {
                        actor->heading = Vec_heading(&origin, &work->hit_point[0]);
                    }
                    actor->act = 4;
                    *(u16 *)&actor->step = 0;
                    work->damage_pile = 0;
                } else {
                    Sound_call2(0xA0, &actor->x);
                }
            } else {
                if ((actor->state.hit_word & 0x20000000) || actor->state.damage_pile >= Actor_param_tbl[actor->kind][9]) {
                    Sound_call2(0xA2, &actor->x);
                } else {
                    Sound_call2(0xA0, &actor->x);
                }
            }
            actor->color = 0x7FFF;
        } else {
            Sound_call2(0xA3, &actor->x);
        }
    }
    return 1;
}

extern void (*Actor35_main_variant_tbl[])(UpdateActor *);

/* Actor kind 0x35, once a frame: keeps the last pose, runs the routine picked by the variant (byte 3) and
   queues the shadow while drawn. */
void Actor35_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    Actor35_main_variant_tbl[actor->pad3[0]](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 12, 0x200, 0);
    }
}

void Obj_model_set(u8 *, s32);
void Sight_probe_init(u8 *, s32, s32);
typedef struct { u8 b[8]; } Bytes8_80106974;
Bytes8_80106974 *Actor35_offset_by_heading(Bytes8_80106974 *, s32, s32, s32, s32);
extern u8 Actor35_examine_box[];
extern u8 Actor35_body_box[];

/* Common set-up of both variants: model, scale, colour, floor height, solid shape and body box, the centre
   of the hit sphere (behind and above the position), its attack word, sight probe and life from
   Actor_param_tbl. */
void Actor35_init(ACTOR35_WORK *actor) {
    Bytes8_80106974 offset;
    s32 life;

    actor->pitch = 0;
    actor->roll = 0;
    actor->turn_a = 0x40;
    actor->flags |= 6;
    Obj_model_set(actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x200;
    actor->color = 0x4210;
    actor->y_fixed = (actor->y = Obj_ground_height_get(actor)) << 16;
    actor->body_box = Actor35_body_box;
    actor->examine_box = Actor35_examine_box;
    actor->speed_x = 0xA;
    actor->speed_y = 0;
    actor->speed_z = 0;
    actor->airborne = 0;
    actor->state_flags = 0;
    *(Bytes8_80106974 *)&actor->sphere_x = *(Bytes8_80106974 *)&actor->x;
    actor->sphere_offset_x = -0x30;
    actor->sphere_offset_y = -0x48;
    actor->sphere_radius = 0x48;
    actor->sphere_offset_z = 0;
    actor->attack = 0x08880000;
    actor->unk_30A = 0;
    Sight_probe_init(&actor->sight_probe[0], 0, -0x60);
    Actor35_offset_by_heading(&offset, actor->heading, actor->sphere_offset_x, actor->sphere_offset_y, actor->sphere_offset_z);
    *(Bytes8_80106974 *)&actor->sphere_x = offset;
    actor->sphere_x += (u16)actor->x;
    actor->sphere_y += (u16)actor->y;
    actor->sphere_z += (u16)actor->z;
    life = Actor_param_tbl[actor->kind][8];
    actor->act = 0;
    actor->life = life;
    actor->life_max = life;
    actor->life_before = life;
}

RODATA_FILE(03);
RODATA_WORDS(Actor19_damage_zero_point, "0x00000000, 0x00000000");
s32 Actor35_full_check(ACTOR35_WORK *arg0);
s32 Actor35_front_check(ACTOR35_WORK *actor);
s32 Pl_control_take_try(u8 *);
void Pl_control_return(u8 *);
void Text_found_start(s32, s32, s32, s32);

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
void Actor35_give_run(ACTOR35_WORK *actor) {
    TalkState_80106B10 *state = (TalkState_80106B10 *)(&actor->state_flags);
    PLAYER_WORK *player = Player_work;
    s8 kind;
    s8 item;
    s32 amount;

    switch (actor->mode) {
    case 0:
        Actor35_init(actor);
        actor->mode++;
    case 1:
        if (Actor35_full_check(actor) & 0xFF) {
            Obj_anim_set(actor, 0, 0);
        } else {
            Obj_anim_set(actor, 2, 0x10);
            state->flags |= 2;
        }
        actor->mode++;
    case 2:
        if (player->examine_obj == actor) {
            if (Actor35_front_check(actor) & 0xFF) {
                actor->mode++;
            } else {
                player->examine_obj = NULL;
            }
        }
        break;
    case 3:
        if (Pl_control_take_try(player) != 0) {
            player->mode = 3;
            player->act = 0;
            player->script_anim = 0x30;
            *(s32 *)&player->script_no = 0;
            Obj_work_flag_change(0x3FE, 1);
            actor->flags |= 1;
            actor->enable |= 1;
            actor->mode++;
        }
        break;
    case 4:
        actor->mode++;
        break;
    case 5:
        if (!(state->flags & 2)) {
            Obj_anim_set(actor, 1, 0);
            Sound_call2(0x103, &actor->x);
        } else {
            actor->mode++;
        }
        actor->mode++;
        break;
    case 7:
        if (Actor35_full_check(actor) & 0xFF) {
            kind = (u8)actor->contents;
            if (kind == 0) {
                Talk_start(&actor->x, 2, 0, (s8)((u8 *)actor)[0xE]);
            } else if (kind == 1) {
                Talk_start(&actor->x, 2, 0, 0);
            } else if (kind & 0x80) {
                /* Times ten, then a tenth: written as one expression the
                   compiler cancels the two, and the original does both. */
                amount = (((kind & 0x7F) << 8) | (u8)actor->amount) * 10;
                Text_found_start(2, 1, amount / 10, 0);
                Sce_flag_on((s8)((u8 *)actor)[0xC] + 0x400);
            } else {
                item = (u8)actor->amount;
                if (item == -1) {
                    Text_found_start(2, 2, 0, 0);
                } else {
                    if ((s8)((u8 *)actor)[0xC] == 0x40 || (s8)((u8 *)actor)[0xC] == 0x42) {
                        Talk_start(&actor->x, 2, 0, 0xC);
                    } else {
                        Text_found_start(2, 0, (u8)item, 0);
                    }
                    Sce_flag_on((s8)((u8 *)actor)[0xC] + 0x400);
                    player->script_anim = 0x35;
                }
            }
        } else {
            Text_found_start(2, 2, 0, 0);
        }
        actor->mode++;
        break;
    case 8:
        if (!(Moji_flag & 0x08000000)) {
            if (!(state->flags & 2)) {
                Obj_anim_set(actor, 2, 0);
                Sound_call2(0x104, &actor->x);
            } else {
                actor->mode++;
            }
            actor->mode++;
        }
        break;
    case 6:
    case 9:
        if ((s8)((u8 *)actor)[0xA7] < 0) {
            actor->mode++;
        }
        Obj_anim_step((void *)actor);
        break;
    case 10:
        Obj_work_flag_change(0x3FE, 2);
        Pl_control_return(player);
        player->examine_obj = NULL;
        player->flags |= 2;
        state->flags &= 0xFFFD;
        actor->mode = 1;
        break;
    }
    Obj_solid_add((void *)actor, 1, 0, 0);
    Hit_sphere_add(&actor->x, 0x28, 0, 0x8000, actor->id, &state->hit, 0x04000000, 0, 0x80);
    state->hit = 0;
}

s32 Sight_probe_check(void *, UpdateActor *);
extern s32 (*Actor35_trap_mode_tbl[])();

/* Variant 1, the same object as a trap: flies the sight probe (from mode 1 on), runs the mode routine, then
   queues the solid object test while unopened, or adds its hit sphere once opened. */
void Actor35_trap_run(ACTOR35_WORK *arg0) {
    ACTOR35_FROM_308 *work;
    u16 flags;

    arg0->prev_anim_no = arg0->anim_no;
    work = &arg0->state_flags;
    arg0->color = 0x4210;
    if (arg0->mode != 0) {
        if (Sight_probe_check(&arg0->sight_probe[0], arg0) != 0) {
            flags = work->state_flags | 1;
        } else {
            flags = work->state_flags & 0xFFFE;
        }
        arg0->state_flags = flags;
    }
    Actor35_trap_mode_tbl[arg0->mode](arg0);
    if (arg0->mode == 0) {
        Obj_solid_add(arg0, 1, -1, 0x01000000);
    } else {
        Hit_sphere_add(&work->sphere_x, work->sphere_radius, 0, 0x8000, arg0->id, &work->hit_word, work->attack, 0, 0);
    }
    if (arg0->prev_anim_no == arg0->anim_no) {
        Obj_anim_step(arg0);
    }
    work->hit_word = 0;
}

s32 MojiTaskExec();
extern s32 Actor35_trap_msg_script;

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
        ((void (*)(s32, s32, s32))MojiTaskExec)(4, *(s32 *)&Actor35_trap_msg_script, -1);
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

void Actor35_trap_damage_take();

/* Trap mode 1: counts the pause at 0xA down, then goes to the shooting mode. Takes damage. */
void Actor35_trap_pause(OBJ_WORK *arg0) {
    s32 step_word;
    u8 step;
    u8 pause;

    step = arg0->act;
    step_word = step & 0xFF;
    switch (step_word) {                              /* irregular */
    case 0:
        arg0->act = (u8) (step + 1);
        /* fallthrough */
    case 1:
        pause = arg0->step - 1;
        arg0->step = pause;
        if (!(pause & 0xFF)) {
            arg0->mode = 3;
            arg0->act = 0U;
        }
        break;
    }
    Actor35_trap_damage_take();
}

/* Trap mode 3: once the player is seen, fires three shots 4 frames apart (waiting for a free shot slot each
   time), then goes back to the pause for 30 frames. Takes damage. */
void Actor35_trap_shoot(ACTOR35_WORK *work) {
    u16 *flags = (u16 *)(&work->state_flags);

    switch (work->act) {
    case 0:
        if (*flags & 1) {
            work->act++;
        }
        break;
    case 1:
    case 3:
    case 5:
        if (Actor35_trap_shot_spawn(work) & 0xFF) {
            work->step = 4;
            work->act++;
        }
        break;
    case 2:
    case 4:
    case 6:
        work->step--;
        if (work->step == 0) {
            work->act++;
        }
        break;
    case 7:
        work->mode = 1;
        work->act = 0;
        work->step = 0x1E;
        break;
    }
    Actor35_trap_damage_take(work);
}

void Obj_drops_spawn(void *, void *);

/* Trap mode 4: leaves a blast at the hit sphere's centre, throws out the pickups and frees the actor. */
void Actor35_trap_die(ACTOR35_WORK *actor) {
    EFFECT80_WORK *blast = Effect_alloc();

    if (blast != NULL) {
        blast->flags = 5;
        blast->kind = 0x80;
        blast->variant = 0;
        *(ActorVector *)&blast->pos_x = *(ActorVector *)&actor->sphere_x;
        Obj_drops_spawn(actor, &actor->x);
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
s32 Actor35_full_check(ACTOR35_WORK *arg0) {
    if (Sce_flag_test(arg0->flag_no + 0x400) == 0) {
        if (arg0->amount != -1) {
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
s32 Actor35_front_check(ACTOR35_WORK *actor) {
    u8 local[16];
    s16 shifts[4];

    *(EffectVecS *)&actor->aim_x = *(EffectVecS *)&actor->joint_x;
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
void Actor35_trap_damage_take(ACTOR35_WORK *actor) {
    s32 hit = actor->hit_word;
    s32 damage = hit & 0xFFFFFF;

    if (damage != 0 && (hit & 0x38000000)) {
        actor->life_before = (u16)actor->life;
        actor->life -= damage;
        actor->unk_30A = 0xA;
        if (actor->life <= 0) {
            actor->mode = 4;
            actor->act = 0;
        }
        actor->color = 0x7FFF;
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
s32 Actor35_trap_shot_spawn(ACTOR35_WORK *work) {
    s32 Sound_call2(s32, void *);
    SHOT06_WORK *shot;

    shot = Shot_alloc();
    if (shot != NULL) {
        shot->flags = 3;
        shot->kind = 6;
        shot->variant = 0;
        Obj_move_by_heading(work, 0x6E, 0, 0);
        work->y -= 0x3C;
        *(HomeShortVec *)&shot->x = *(HomeShortVec *)&work->x;
        shot->x_fixed = shot->x << 16;
        shot->y_fixed = shot->y << 16;
        shot->z_fixed = shot->z << 16;
        shot->aim_heading = (u16)work->heading;
        shot->hit_word = 0x20;
        shot->launch_lift = 0x10;
        *(HomeShortVec *)&work->x = *(HomeShortVec *)&work->prev_x;
        *(HomeLongVec *)&work->x_fixed = *(HomeLongVec *)&work->prev_x_fixed;
        Sound_call2(0xB2, &work->x);
    }
    return shot != NULL;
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

extern u8 Actor37_body_box[];
void Obj_part_scale_init(void *);
void Actor37_play(void *);

/* Init: model, life and hit numbers from the parameter table, sight probe.
   Variant 0 goes to mode 1 and walks; other variants go to mode 3 and wait. Either way
   the play routine of mode 1 is run once at the end. */
void Actor37_init(ACTOR37_WORK *actor) {
    ACTOR37_STATE *state;

    Obj_part_scale_init(actor);
    actor->pitch = 0;
    actor->roll = 0;
    actor->flags |= 2;
    Obj_model_set(actor, 0);
    *(s32 *)&actor->scale_x = 0x01000100;
    *(s32 *)&actor->scale_z = 0x100;
    actor->body_box = Actor37_body_box;
    *(s32 *)&actor->tint_red = 0;
    *(s32 *)actor->x70 = 0; /* the word also clears the attack byte at 0x73 */
    *(s32 *)&actor->airborne = 0;
    actor->state.attack_cooldown = 0;
    actor->attack = Actor_param_tbl[actor->kind][0xA];
    actor->limb_attack = Actor_param_tbl[actor->kind][0xB];
    actor->light_hits = 0;
    actor->damage_recent = 0;
    actor->hurt_cooldown = 0x1E;
    actor->unk_67 = 0;
    actor->body_flags = 0;
    Sight_probe_init(&actor->state.sight_probe[0], 5, -0x60);
    state = &actor->state.sphere_x;
    actor->life_before = actor->life_max = actor->life = Actor_param_tbl[actor->kind][8] << 4;
    actor->mode = 1;
    if (actor->variant == 0) {
        actor->speed_x = 0x50;
        actor->act = 0;
        actor->step = 0;
        actor->xF = 0;
        actor->anim_no = 1;
        actor->state.step_timer = 0x78;
        actor->state.turn_count = 0;
    } else {
        actor->mode = 3;
        actor->speed_x = 0x1E0;
        actor->anim_no = 0;
        actor->state.step_timer = 0x78;
        actor->state.turn_count = 0;
    }
    actor->color = 0x4210;
    actor->accel_y = 0x30;
    Obj_anim_set(actor, actor->anim_no, 0);
    state->hit_word = 0;
    Actor37_play(actor);
}

extern s16 Player_heading;
s32 Vec_facing_check_fixed(void *, s32, s32, void *, s32, s32);
s32 Hit_side_calc(void *, void *, s32, s32);
void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
void Actor37_ground_step(ACTOR37_WORK *arg0);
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
    /* 0x15E */ s16 color;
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
            actor->color = 0x7FFF;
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
        if ((actor->color & 0x8000) && turn->x2 == 0) {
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

/* Mode check: reset to the held state when the timer is low or the mode is 0x21D, else run the common update; a type-2 actor clears its flag. */
extern u16 Game_stage_no;

/* Mode 3: waits until the player is near (or the stage number is 0x21D), then
   goes to mode 1 with the jump action. Variant 2 stays faded out meanwhile. */
void Actor37_wait(ACTOR37_WORK *arg0) {
    u8 *s1;

    s1 = &arg0->tint_red;
    if (arg0->player_dist <= 0x80000 || Game_stage_no == 0x21D) {
        arg0->mode = 1;
        arg0->act = 5;
        arg0->step = 0;
        arg0->anim_no = 6;
        Obj_anim_set(arg0, 6, 0);
        arg0->body_flags = arg0->body_flags | 0x40;
    } else {
        Obj_anim_step(arg0);
    }
    if (arg0->variant == 2) {
        arg0->color = -0x8000;
        s1[2] = 0;
        s1[1] = 0;
        s1[0] = 0;
    }
}

extern void (*Actor37_act_walk_step_tbl[])(u8 *);
/* Action 0: walking about, with quarter turns to one side, and following the player in step 6. Runs the
   step routine, then for variant 2 fades the colour away. */
void Actor37_act_walk(ACTOR37_WORK *actor) {
    u16 r;
    u16 g;
    u16 b;

    Actor37_act_walk_step_tbl[actor->step](actor);
    if (actor->variant == 2) {
        r = (u8)actor->tint_red & 0x1F;
        g = (u8)actor->tint_green & 0x1F;
        b = (u8)actor->tint_blue & 0x1F;
        actor->color = r | (g << 5) | (b << 0xA);
        actor->tint_red -= 4;
        actor->tint_green -= 4;
        if ((s8) (u8)actor->tint_red < 0) {
            actor->tint_red = 0;
            actor->tint_green = 0;
            actor->color |= 0x8000;
        }
        if (actor->color & 0x8000) {
            if ((s8) --actor->tint_blue < 0) {
                actor->tint_blue = 0;
            }
        }
    }
}

s32 Actor37_act_walk_turn(ACTOR37_WORK *);

/* Walk step: turns around at a wall. After the walk timer, at an animation
   mark, it may stop for a quarter turn, which starts from the heading stored here. */
void Actor37_act_walk_move(ACTOR37_WORK *actor) {
    s32 unused[1];

    if (actor->map_contact & 0xF00) {
        actor->state.goal_heading = ((u16)actor->heading + 0x800) & 0xFFF;
        actor->step = 5;
        if (actor->heading > actor->state.goal_heading) {
            actor->anim_no = 0xE;
        } else {
            actor->anim_no = 0xD;
        }
        Obj_anim_set(actor, actor->anim_no, 0);
        Actor37_act_walk_turn(actor);
        return;
    }
    Obj_move_by_heading((void *)actor, actor->speed_x, 0, 0);
    if (actor->state.step_timer == 0) {
        if (actor->anim_mark == 1) {
            if (!(actor->random & 1)) {
                if ((s8)actor->xF == 0) {
                    actor->state.turn_count++;
                }
                if (actor->state.turn_count != 1) {
                    actor->state.step_timer = 0x78;
                    actor->xF = 0;
                    return;
                }
            }
            actor->step = 3;
            *(s8 *)&actor->xD = -0x80;
            actor->turn_side = 0;
            actor->xF = 3;
            *(ActorVector *)&actor->state.turn_start_pos[0] = *(ActorVector *)&actor->x;
            actor->state.goal_heading = (u16)actor->heading;
            actor->state.step_timer = 0xA;
            actor->state.turn_count = 0;
        }
    } else {
        actor->state.step_timer--;
    }
}

/* Turns by 0x40 a frame until it is a quarter turn from the stored heading, to
   one side or the other (byte 0xE), then sets step 2 and a timer of 5. Actions 0
   and 8 both use it. The end is an exact match, so it is only sure to come when
   the turn began at the stored heading. */
void Actor37_quarter_turn(ACTOR37_WORK *actor) {
    s16 heading;
    s16 heading2;
    s16 turned;

    if (actor->turn_side == 0) {
        heading = actor->heading;
        if (heading != ((actor->state.goal_heading - 0x400) & 0xFFF)) {
            turned = heading - 0x40;
            goto block_6;
        }
        goto block_4;
    }
    heading2 = actor->heading;
    if (heading2 == ((actor->state.goal_heading + 0x400) & 0xFFF)) {
block_4:
        actor->step = 2;
        actor->state.step_timer = 5;
    } else {
        turned = heading2 + 0x40;
block_6:
        actor->heading = turned;
    }
    actor->heading = (s16) ((u16) actor->heading & 0xFFF);
}

/* When the wait after the quarter turn ends, walks on in the new heading. */
void Actor37_act_walk_quarter_end(ACTOR37_WORK *actor) {
    u8 timer;

    timer = (u8)actor->state.step_timer - 1;
    actor->state.step_timer = timer;
    if ((timer << 0x18) == 0) {
        actor->speed_x = 0x50;
        actor->state.step_timer = 0x78U;
        actor->step = 0;
        actor->anim_no = 1;
        actor->body_flags = (u8) (actor->body_flags & 0xFE);
        Obj_anim_set(actor, 1, 0);
    }
}

/* Starts the quarter turn; a random bit of the frame picks the side. */
void Actor37_act_walk_quarter_start(ACTOR37_WORK *actor) {
    actor->step = 1;
    actor->state.step_timer = 0xA;
    if (actor->random & 1) {
        actor->turn_side = 0;
        actor->anim_no = 0xD;
    } else {
        actor->turn_side = 1;
        actor->anim_no = 0xE;
    }
    Obj_anim_set(actor, actor->anim_no, 0);
}

/* Waits for the timer, then goes to step 1 (the quarter turn). Nothing was found
   that sets this step. */
void Actor37_act_walk_wait(ACTOR37_WORK *actor) {
    s8 timer;

    timer = actor->state.step_timer;
    if (timer == 0) {
        actor->step = 1;
        return;
    }
    actor->state.step_timer = (s8) (timer - 1);
}

/* Turns toward the stored heading by 0x80 a frame. On arrival it walks again. */
s32 Actor37_act_walk_turn(ACTOR37_WORK *arg) {
    ACTOR37_WORK *actor = arg;
    s16 heading = actor->heading;
    s16 target = actor->state.goal_heading;

    if (heading == target) {
        actor->speed_x = 0x50;
        actor->step = 0;
        actor->xF = 0;
        actor->state.turn_count = 0;
        actor->anim_no = 1;
        actor->body_flags &= 0xFE;
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 1, 0);
    } else if (target < heading) {
        actor->heading = heading - 0x80;
    } else {
        actor->heading = heading + 0x80;
    }
    actor->heading &= 0xFFF;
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
void Actor37_follow(ACTOR37_WORK *arg) {
    Actor_8010BED8 *actor = arg;
    Work_8010BED8 *work = (Work_8010BED8 *)(&arg->state.sphere_x);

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
    extern void (*Actor37_act_chase_step_tbl[])();
#define actor ((Actor_8010BFE4 *)arg)
    s8 delay;

    Actor37_act_chase_step_tbl[actor->step]();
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
void Actor37_act_chase_start(ACTOR37_WORK *actor) {
    actor->anim_no = 0;
    Obj_anim_set(actor, 0, 0);
    actor->state.step_timer = 0xA;
    actor->chase_timer = 0x5A;
    actor->step = 1;
    actor->state.fade_delay = 1;
}

/* Turns toward the player until the wait ends, then starts running. */
void Actor37_act_chase_turn(ACTOR37_WORK *actor) {
    s8 two;

    actor->state.fade_delay = 1;
    if (actor->state.step_timer != 0) {
        actor->state.step_timer--;
        actor->heading = ((u16)actor->heading + Vec_turn_step(&actor->x, &Player_pos, actor->heading, 0x80)) & 0xFFF;
    } else {
        two = 2;
        actor->anim_no = two;
        Obj_anim_set(actor, 2, 0);
        if (actor->variant == 2) {
            actor->state.fade_delay = 7;
            actor->tint_red = 0;
            actor->tint_green = 0;
            actor->tint_blue = 0;
        }
        actor->speed_x = 0x1E0;
        actor->step = two;
        actor->state.turn_rate = 0x10;
    }
}

s32 Vec_facing_check_fixed(void *, s32, s32, void *, s32, s32);
void Actor37_follow(ACTOR37_WORK *);
void Actor37_act_chase_pass(ACTOR37_WORK *);
void Actor37_act_run_attack(void *);
extern u8 Player_pos_fixed[];
extern s16 Player_heading;
/* Runs at the player. Close enough, it starts the attack of action 2. When the two
   no longer face each other or time runs out it runs straight on (step 3); variant 2
   out of time jumps (action 5) instead. */
void Actor37_act_chase_run(ACTOR37_WORK *actor) {
    if ((Vec_facing_check_fixed(&actor->x_fixed, actor->heading, 0x400, Player_pos_fixed, Player_heading, 0x400) == 0 ||
         actor->chase_timer == 0)) {
        if (actor->variant == 2 && actor->chase_timer == 0) {
            actor->act = 5;
            actor->step = 0;
            actor->anim_no = 6;
            Obj_anim_set(actor, 6, 0);
            actor->body_flags |= 0x40;
        } else {
            actor->step = 3;
            actor->state.step_timer = 0x14;
            actor->follow_timer = 0;
            actor->body_flags |= 0x80;
            Actor37_act_chase_pass(actor);
        }
    } else {
        actor->chase_timer--;
        if (actor->player_dist <= 0x1387F) {
            actor->anim_no = 4;
            actor->act = 2;
            actor->body_flags |= 2;
            Obj_anim_set(actor, actor->anim_no, 0);
            Sound_call2(0x15B, &actor->x);
            actor->limb_attack = Actor_param_tbl[actor->kind][0xC];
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
void Actor37_act_chase_pass(ACTOR37_WORK *actor) {
    if (actor->map_contact & 0xF00) {
        actor->speed_x = 0x50;
        actor->step = 5;
        actor->act = 0;
        actor->state.goal_heading = ((u16)actor->heading + 0x800) & 0xFFF;
        if (actor->state.goal_heading < actor->heading) {
            actor->anim_no = 0xE;
        } else {
            actor->anim_no = 0xD;
        }
        Obj_anim_set(actor, actor->anim_no, 0);
        Actor37_act_walk_turn(actor);
    } else if (actor->state.step_timer != 0) {
        Obj_move_by_heading(actor, actor->speed_x, 0, 0);
        actor->state.step_timer--;
    } else if (actor->anim_mark != 1) {
        Obj_move_by_heading(actor, actor->speed_x, 0, 0);
    } else {
        actor->act = 0;
        actor->speed_x = 0x50;
    }
}

/* Waits for the timer, then returns to action 0 without changing the step (4).
   Nothing was found that sets this step. */
void Actor37_act_chase_wait(ACTOR37_WORK *actor) {
    s8 timer;

    timer = actor->state.step_timer;
    if (timer != 0) {
        actor->state.step_timer = (s8) (timer - 1);
        return;
    }
    actor->act = 0;
    actor->speed_x = 0x50;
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
void Actor37_act_stand_attack(OBJ_WORK *work) {
    Actor37_act_stand_attack_step_tbl[work->step](work);
}

/* Action 3 step: turns toward the player; once facing, starts the attack
   animation and switches the two moving hit spheres on. */
void Actor37_act_stand_attack_turn(ACTOR37_WORK *actor)
{
    s16 delta;

    delta = Vec_turn_step(&actor->x, &Player_pos, actor->heading, actor->state.turn_rate);
    actor->heading = ((u16)actor->heading + delta) & 0xFFF;
    if (delta == 0) {
        actor->anim_no = 3;
        actor->body_flags |= 2;
        Obj_anim_set(actor, actor->anim_no, 0);
        actor->limb_attack = Actor_param_tbl[actor->kind][0xB];
        actor->step = 1;
    }
}

/* Action 3 step: waits for animation mark 2. */
void Actor37_act_stand_attack_wait(ACTOR37_WORK *actor) {
    if (actor->anim_mark == 2) {
        actor->step = 2;
    }
}

/* Action 3 step: raises the byte at 0x395 by 8 a frame until animation mark 1.
   Nothing was found that reads that byte for anything else. */
void Actor37_act_stand_attack_raise(ACTOR37_WORK *actor) {
    actor->state.stand_attack_level += 8;
    if (actor->anim_mark == 1) {
        actor->step = 3;
    }
}

/* Action 3 step: lowers the byte at 0x395 again; at 0x20 or less the two moving
   hit spheres go off. */
void Actor37_act_stand_attack_lower(ACTOR37_WORK *actor) {
    u8 level;

    level = actor->state.stand_attack_level - 8;
    actor->state.stand_attack_level = level;
    if ((u32) (level & 0xFF) < 0x21U) {
        actor->step = 4;
        actor->body_flags = (u8) (actor->body_flags & 0xFD);
    }
}

/* Action 3 step: at the end of the animation, back to action 0 at step 6, which
   follows the player; variant 2 goes to action 8 instead. */
void Actor37_act_stand_attack_end(ACTOR37_WORK *actor) {
    ACTOR37_STATE *state = &actor->state;
    u8 *motion = &actor->map_contact;

    if (actor->anim_end == -1) {
        actor->state.attack_cooldown = 0x3C;
        if (actor->variant != 2) {
            actor->act = 0;
            actor->step = 6;
        } else {
            actor->act = 8;
            actor->step = 0;
        }
        if (motion[6] & 0x80) {
            motion[7] = 0;
            motion[6] |= 0x80;
        }
        state->turn_rate = 0x10;
        actor->anim_no = 1;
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
void Actor37_act_turn(ACTOR37_WORK *actor) {
    u16 r;
    u16 g;
    u16 b;

    actor->heading = ((u16)actor->heading + Vec_turn_step(&actor->x, &Player_pos, actor->heading, actor->state.turn_rate)) & 0xFFF;
    if (actor->anim_end == -1) {
        actor->act = 1;
        actor->step = 0;
    }
    if (actor->variant == 2) {
        r = (u8)actor->tint_red & 0x1F;
        g = (u8)actor->tint_green & 0x1F;
        b = (u8)actor->tint_blue & 0x1F;
        actor->color = r | (g << 5) | (b << 0xA);
        actor->tint_red -= 4;
        actor->tint_green -= 4;
        if ((s8)((u8 *)actor)[0x64] < 0) {
            actor->tint_red = 0;
            actor->tint_green = 0;
            actor->color |= 0x8000;
        }
        if (actor->color & 0x8000) {
            if ((s8)--actor->tint_blue < 0) {
                actor->tint_blue = 0;
            }
        }
    }
}

extern void (*Actor37_act_jump_step_tbl[])();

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

    ((void (**)(void *))Actor37_act_jump_step_tbl)[actor->step](actor);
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

s32 Sound_call2(s32, void *);

/* Jump start: at animation mark 1, takes off upward with a sound. */
void Actor37_act_jump_start(ACTOR37_WORK *actor) {
    if (actor->anim_mark == 1) {
        actor->speed_y = -0x200;
        actor->step = 1;
        actor->airborne = 1;
        Sound_call2(0x15F, &actor->x);
    }
}

/* In the air: moves and adds gravity. Once falling it stops ignoring the floor,
   and turns toward the player if it jumped because of two light hits. */
void Actor37_act_jump_air(ACTOR37_WORK *actor) {
    Obj_move_by_heading(actor, actor->speed_x, actor->speed_y, 0);
    actor->speed_y += (u16)actor->accel_y;
    if (actor->speed_y >= 0) {
        if (actor->light_hits == 2) {
            actor->heading = ((u16)actor->heading + Vec_turn_step(&actor->x, (void *)&Player_pos, actor->heading, 0x10)) & 0xFFF;
        }
        actor->body_flags &= 0xBF;
    }
}

/* Landing: when the animation ends, returns to walking. */
void Actor37_act_jump_land(ACTOR37_WORK *actor) {
    if (actor->anim_end == -1) {
        actor->anim_no = 1;
        Obj_anim_set(actor, 1, 0);
        actor->speed_x = 0x50;
        actor->act = 0;
        actor->step = 0;
        actor->xF = 0;
        actor->state.step_timer = 0x78;
        actor->state.turn_count = 0;
        actor->body_flags = (u8) (actor->body_flags & 0xFC);
    }
}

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
void Actor37_act_die(ACTOR37_WORK *actor) {
    EFFECT80_WORK *effect = (u8 *)Effect_alloc();

    if (effect != NULL) {
        effect->flags = 5;
        effect->kind = 0x80;
        effect->variant = 0x40;
        *(Vec10D0C0 *)&effect->pos_x = *(Vec10D0C0 *)&actor->joint_x;
        Obj_drops_spawn(actor, &actor->joint_x);
    }
    actor->mode = 2;
    actor->flags &= 0xFD;
}

extern s32 (*Actor37_act_fade_step_tbl[])();

/* Action 8 (variant 2): runs the step routine; after a delay it fades the
   colour away. */
void Actor37_act_fade_run(ACTOR37_WORK *work) {
    s8 delay;

    Actor37_act_fade_step_tbl[work->step]();
    delay = work->state.fade_delay;
    if (delay == 0) {
        work->color = (work->tint_red & 0x1F) | ((work->tint_green & 0x1F) << 5) | ((work->tint_blue & 0x1F) << 10);
        work->tint_red -= 4;
        work->tint_green -= 4;
        if (work->tint_red < 0) {
            work->tint_red = 0;
            work->tint_green = 0;
            work->color |= 0x8000;
        }
        if (work->color & 0x8000) {
            if (--work->tint_blue < 0) {
                work->tint_blue = 0;
            }
        }
    } else {
        work->state.fade_delay = delay - 1;
        work->color = 0x4210;
    }
}

/* Action 8 start: a random bit picks a side for a quarter turn. */
void Actor37_act_fade_run_start(ACTOR37_WORK *actor) {
    ACTOR37_STATE *state = &actor->state;
    u8 *tint = &actor->tint_red;

    if (actor->random & 1) {
        actor->anim_no = 0xD;
        Obj_anim_set(actor, 0xD, 0);
        actor->turn_side = 0;
        actor->state.goal_heading = (u16)actor->heading;
    } else {
        actor->anim_no = 0xE;
        Obj_anim_set(actor, 0xE, 0);
        actor->turn_side = 1;
        actor->state.goal_heading = (u16)actor->heading;
    }
    actor->step = 1;
    state->fade_delay = 1;
    tint[0] = 0x10;
    tint[1] = 0x10;
    tint[2] = 0x10;
}

/* The quarter turn (the same routine as in action 0), holding the fade back. */
void Actor37_act_fade_run_quarter(ACTOR37_WORK *actor) {
    Actor37_quarter_turn(actor);
    actor->state.fade_delay = 1;
    actor->tint_red = 0x10;
    actor->tint_green = 0x10;
    actor->tint_blue = 0x10;
}

/* Starts running off and sets the delay before the fade. */
void Actor37_act_fade_run_go(ACTOR37_WORK *actor) {
    actor->anim_no = 2;
    Obj_anim_set(actor, 2, 0);
    actor->step = 3;
    actor->speed_x = 0x1E0;
    actor->state.turn_rate = 0x10;
    actor->state.fade_delay = 0xF;
    actor->tint_red = 0x10;
    actor->tint_green = 0x10;
    actor->tint_blue = 0x10;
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
void Actor37_act_fade_run_move(ACTOR37_WORK *arg) {
    Actor_8010D3A4 *actor = arg;
    Work_8010D3A4 *work = (Work_8010D3A4 *)(&arg->state.sphere_x);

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
void Actor37_act_fade_run_turn(ACTOR37_WORK *actor) {
    s16 heading = actor->heading;
    s16 target = actor->state.goal_heading;

    if (heading == target) {
        actor->speed_x = 0x50;
        actor->act = 0;
        actor->step = 0;
        actor->xF = 0;
        actor->state.turn_count = 0;
        actor->anim_no = 1;
        actor->body_flags &= 0xFE;
        Obj_anim_set(actor, 1, 0);
    } else if (target < heading) {
        actor->heading = heading - 0x80;
    } else {
        actor->heading = heading + 0x80;
    }
    actor->heading &= 0xFFF;
}

s32 Obj_map_collide(UpdateActor *);

/* The frame's movement outside actions 5 to 7: steps the animation and tests
   the map. A floor 0x10 or more lower starts action 5 from its first step, so it
   takes off upward before it falls; else it stays on the floor. */
void Actor37_ground_step(ACTOR37_WORK *actor) {
    s32 floorY;

    Obj_anim_step(actor);
    actor->map_contact = Obj_map_collide(actor);
    floorY = Obj_ground_height_get((&actor->flags));
    if ((floorY - actor->prev_y) >= 0x10) {
        actor->act = 5;
        actor->step = 0;
        actor->anim_no = 6;
        Obj_anim_set(actor, 6, 0);
        return;
    }
    actor->y = (s16) floorY;
    actor->y_fixed = floorY << 0x10;
}

/* Entry: runs the mode routine. */
void Actor3D_main(OBJ_WORK *obj) {
    Actor3D_mode_tbl[obj->mode](obj);
}

extern u8 Actor3D_body_box[];

/* Sets up the actor: scale and colour, speeds cleared, model, sight probe, hit box, life (16 times
   the value in the kind's table) and the attack its hit sphere carries. Starts in action 0 with a 0x100-frame
   wait timer. */
void Actor3D_init(OBJ_WORK *actor) {
    s32 health;
    s32 attack;
    u8 *params;

    ((s16 *)actor)[0x158 / 2] = 0x200;
    ((s16 *)actor)[0x15A / 2] = 0x200;
    ((s16 *)actor)[0x15C / 2] = 0x200;
    ((s16 *)actor)[0x15E / 2] = 0x4210;
    ((s16 *)actor)[0x54 / 2] = 0;
    ((s16 *)actor)[0x58 / 2] = 0;
    ((s16 *)actor)[0x48 / 2] = 0;
    ((s16 *)actor)[0x46 / 2] = 0;
    ((s16 *)actor)[0x44 / 2] = 0;
    ((s16 *)actor)[0x50 / 2] = 0;
    ((s16 *)actor)[0x4E / 2] = 0;
    ((s16 *)actor)[0x4C / 2] = 0;
    actor->flags |= 2;
    Obj_model_set(actor, 0);
    Sight_probe_init((u8 *)actor + 0x348, 4, -0x60);
    ((u8 * *)actor)[0x78 / 4] = Actor3D_body_box;
    ((s16 *)actor)[0x6E / 2] = ((s16 *)actor)[0xB0 / 2] = Actor_param_tbl[actor->kind][8] * 16;
    actor->airborne = 0;
    ((s16 *)actor)[0xB2 / 2] = 0;
    ((s32 *)actor)[0x358 / 4] = 0;
    ((s32 *)actor)[0x35C / 4] = 0;
    ((s32 *)actor)[0x368 / 4] = 0;
    ((s32 *)actor)[0x36C / 4] = 0;
    params = Actor_param_tbl[actor->kind];
    attack = params[0xB];
    ((s16 *)actor)[0x37C / 2] = 0x100;
    ((s16 *)actor)[0x37E / 2] = 0x40;
    ((s32 *)actor)[0x378 / 4] = attack | 0x1000000;
    Obj_anim_set(actor, 0, 0);
    actor->mode = 1;
    actor->act = 0;
    actor->step = 0;
    actor->xB = 0;
}

extern void (*Actor3D_act_tbl[])(UpdateActor *);
void Actor3D_hit_sphere_add(ACTOR3D_WORK *actor);
/* Each frame: saves the pose, takes the damage received, and unless that removed the actor runs the
   sight probe and the action, steps the animation, collides with the map, adds the hit sphere and queues the
   shadow. Both arms of the test on `state` are the same and are there for the match. */
void Actor3D_play(void *arg0) {
#define actor ((UpdateActor *)arg0)
    UpdateState *state;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    actor->color = 0x4210;
    actor->pad75[0] = actor->airborne;
    Actor3D_damage_take(actor);
    if (actor->routine != 2) {
        state = &actor->state;
        *(s32 *)((u8 *)actor + 0x358) = Sight_probe_check(state, actor);
        Actor3D_act_tbl[actor->step](actor);
        if (actor->action != actor->prevAction) {
            Obj_anim_set(actor, actor->action, 0);
        } else {
            Obj_anim_step(actor);
        }
        Actor3D_map_step(actor);
        if (state != NULL) {
            Actor3D_hit_sphere_add(actor);
        } else {
            Actor3D_hit_sphere_add(actor);
        }
        if (actor->flags & 2) {
            Shadow_queue_obj(actor, 0x78, 0x200, 0);
        }
    }
#undef actor
}

typedef struct { u8 pad0[0xB2]; s16 timer; u8 padB4[0x386 - 0xB4]; s16 total; } Hit10D838;
extern void Actor3D_hurt_set(ACTOR3D_WORK *);

/* Takes the damage in the hit word. It is ignored in actions 6 and 8 (thrown back). In action 7 it
   comes off life, and at 0 the actor leaves a blast and its drops and is removed. In other actions it only
   adds to a total that falls by 1 a frame; at the limit, or on a heavy hit (0x20000000), the actor is thrown
   back (action 6). In action 7 a second total, or a heavy hit, throws it again (action 8). */
void Actor3D_damage_take(ACTOR3D_WORK *actor) {
    TrailEffect *blast;
    s32 damage;
    s32 ignored;
    u8 limit;

    if (actor->life_before != 0) {
        actor->life_before--;
    }
    damage = actor->state.hit_word & 0xFFFFFF;
    if (damage != 0) {
        ignored = actor->act == 6;
        if (actor->act == 8) {
            ignored = 1;
        }
        if (!ignored) {
            limit = Actor_param_tbl[actor->kind][9];
            if (actor->act == 7) {
                actor->life -= damage;
                Sound_call2(0xA0, &actor->x);
                actor->color = 0x7FFF;
                if (actor->life <= 0) {
                    blast = Effect_alloc();
                    if (blast != NULL) {
                        blast->flags = 5;
                        blast->type = 0x80;
                        blast->kind = 0;
                        *(EffectVecS *)((u8 *)blast + 0x38) = *(EffectVecS *)&actor->x;
                    }
                    Obj_drops_spawn(actor, &actor->x);
                    actor->mode = 2;
                    actor->act = 0;
                    actor->step = 0;
                } else {
                    actor->state.thrown_damage += damage;
                    if ((actor->state.hit_word & 0x20000000) || actor->state.thrown_damage >= limit * 16) {
                        actor->anim_no = 5;
                        Actor3D_hurt_set(actor);
                        actor->act = 8;
                        actor->step = 0;
                    }
                }
            } else {
                actor->life_before += damage;
                if ((actor->state.hit_word & 0x20000000) || actor->life_before >= limit * 16) {
                    actor->anim_no = 3;
                    ((Hit10D838 *)actor)->timer = 0;
                    ((Hit10D838 *)actor)->total = 0;
                    actor->state.attack_word = Actor_param_tbl[actor->kind][0xB] | 0x1000000;
                    Actor3D_hurt_set(actor);
                    actor->act = 6;
                    actor->step = 0;
                } else {
                    Sound_call2(0xA3, &actor->x);
                }
            }
        } else {
            Sound_call2(0xA3, &actor->x);
        }
    }
}

void Actor3D_fall_step(OBJ_WORK *actor);

/* Starts the throw after a hit: sound, heading set straight away from where the hit came from (front
   or back alike), forward speed 0x80, upward speed 0x280 and gravity 0x40, and the first frame of the flight.
   The caller sets the action. */
void Actor3D_hurt_set(ACTOR3D_WORK *actor) {
    s32 code;

    Sound_call2(0x197, &actor->x);
    code = Hit_side_calc(&actor->x, &actor->state.hit_source[0], actor->heading, 0);
    if (code & 0xFFFF0000) {
        actor->heading = (code + 0x800) & 0xFFF;
    } else {
        actor->heading = code;
    }
    actor->speed_x = 0x80;
    actor->speed_y = -0x280;
    actor->accel_y = 0x40;
    Actor3D_fall_step(actor);
}

/* Clears the hit words and adds this frame's hit sphere (radius 0x50, at 0x50 above the position)
   with the attack held at 0x378. What it hits or is hit by is read from 0x368 on the next frame. */
void Actor3D_hit_sphere_add(ACTOR3D_WORK *actor) {
    typedef struct { s16 x, y, z, pad; } SVec8010DAFC;
    ACTOR3D_WORK *work = (u8 *)actor;

    work->state.hit_word = 0;
    *(SVec8010DAFC *)&work->state.hit_x = *(SVec8010DAFC *)&work->x;
    work->state.hit_y -= 0x50;
    Hit_sphere_add(&work->state.hit_x, 0x50, 0, 0x8000, work->id, (s32 *)(&work->state.hit_word),
                  work->state.attack_word | 0x4080000, 0x800000, 0);
}

/* Collides with the map and notes a wall (bit 1 of the flags at 0x35C). On the ground (0x74 clear) a
   change of floor height takes the move back and sets bit 4, unless the actor was in the air last frame;
   bit 2 is then set whenever it is on the ground. */
void Actor3D_map_step(UpdateActor *actor) {
    ACTOR3D_STATE *probe = &actor->state;
    s32 floorY;

    ((ACTOR3D_WORK *)actor)->state.map_flags = 0;
    if (Obj_map_collide(actor) & 0xF00) {
        ((ACTOR3D_WORK *)actor)->state.map_flags |= 1;
    }
    if ((s8)actor->airborne == 0) {
        floorY = Obj_ground_height_get((u8 *)actor);
        if (floorY != actor->prevPos.y) {
            if ((s8)actor->pad75[0] == 0) {
                actor->pos = actor->prevPos;
                actor->fixed = actor->prevFixed;
                ((ACTOR3D_WORK *)actor)->state.map_flags |= 4;
            }
        } else {
            actor->pos.y = floorY;
            actor->fixed.y = floorY << 16;
        }
        probe->map_flags |= 2;
    }
}

/* If the sight probe saw the player, starts the chase (action 3, animation 1, speed 0x20). */
void Actor3D_chase_try(actor)
    u8 *actor;
{

    if (((ACTOR3D_WORK *)actor)->state.sight_seen != 0) {
        actor[0xAC] = 1;
        ((ACTOR3D_WORK *)actor)->speed_x = 0x20;
        ((ACTOR3D_WORK *)actor)->speed_y = 0;
        ((ACTOR3D_WORK *)actor)->accel_y = 0;
        actor[9] = 3;
        actor[0xA] = 0;
    }
}

void Actor3D_chase_try();
void Actor3D_walk_set();

/* Action 0, wait: counts down the timer at 0x37C and then starts walking. While it waits, seeing the
   player starts the chase. */
void Actor3D_act_wait(ACTOR3D_WORK *actor) {
    u16 timer;

    timer = actor->state.wait_timer - 1;
    actor->state.wait_timer = timer;
    if (!(timer & 0xFFFF)) {
        Actor3D_walk_set();
        return;
    }
    Actor3D_chase_try();
}

void Actor3D_chase_try(void *);
void Actor3D_wait_set(ACTOR3D_WORK *);
s32 Actor3D_turn_back_set();

/* Action 1, walk: moves ahead until the timer at 0x37E runs out (back to the wait). A wall or a change
   of floor height, up or down (values 1 and 4 at 0x35C), turns it around. Seeing the player starts the chase. */
void Actor3D_act_walk(ACTOR3D_WORK *actor) {
    u16 timer;

    if (actor->state.map_flags & 5) {
        Actor3D_turn_back_set();
        return;
    }
    timer = actor->state.walk_timer - 1;
    actor->state.walk_timer = timer;
    if (!(timer & 0xFFFF)) {
        Actor3D_wait_set(actor);
        return;
    }
    Obj_move_by_heading(actor, (s32) actor->speed_x, (s32) actor->speed_y, (s32) actor->speed_z);
    Actor3D_chase_try(actor);
}

/* Action 2, turn: turns 0x10 a frame toward the heading at 0x384, then walks. Seeing the player
   starts the chase. */
void Actor3D_act_turn(ACTOR3D_WORK *actor) {
    s16 angle = actor->heading;
    s16 target = actor->state.target_heading;
    s16 current;

    if (angle == target) {
        Actor3D_walk_set(actor);
    } else {
        current = angle;
        if (target < angle) {
            actor->heading = current - 0x10;
        } else {
            actor->heading = current + 0x10;
        }
        actor->heading &= 0xFFF;
        Actor3D_chase_try(actor);
    }
}

/* Action 3, chase: turns toward the player and moves; a wall or a change of floor height turns it around.
   When the player is within a quarter turn either side of its heading and the squared distance at 0x80 is at
   most 1000000, starts action 4 (animation 2, 16 frames). The second window, 0x800 either side of the
   player's heading, is the full circle: where the player faces does not matter. */
void Actor3D_act_chase(ACTOR3D_WORK *actor) {
    u8 *player = Player_work;
    if (actor->state.map_flags & 5) {
        Actor3D_turn_back_set(actor);
    } else {
        actor->heading = ((u16)actor->heading + Vec_turn_step(&actor->x, (void *)(player + 0x14), actor->heading, 0x40)) & 0xFFF;
        Obj_move_by_heading(actor, actor->speed_x, actor->speed_y, actor->speed_z);
        if (Vec_facing_check_fixed(&actor->x_fixed, actor->heading, 0x400, player + 0x1C, Player_heading, 0x800) != 0
            && actor->player_dist <= 0xF4240) {
            actor->state.attack_timer = 0x10;
            actor->anim_no = 2;
            actor->act = 4;
            actor->step = 0;
        }
    }
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Actor3D_act_attack(OBJ_WORK *work) {
    Actor3D_attack_step_tbl[work->step](work);
}

/* First step of action 4: turns toward the player, with sound 0x196 when the low byte of 0xA4 is 0
   or 4. When the timer at 0x380 ends it takes the kind's second attack value and speed 0x200 for a dash of at
   most 0x3C frames. */
void Actor3D_act_attack_turn(ACTOR3D_WORK *actor) {
    u8 *pos = &actor->x;
    s16 turn = Vec_turn_step(pos, &Player_pos, actor->heading, 0x40);
    s32 footfall;

    actor->heading = ((u16)actor->heading + turn) & 0xFFF;
    footfall = actor->anim_frame == 0;
    if (actor->anim_frame == 4) {
        footfall = 1;
    }
    if (footfall) {
        Sound_call2(0x196, pos);
    }
    if (--actor->state.attack_timer == 0) {
        actor->state.attack_timer = 0x3C;
        actor->speed_x = 0x200;
        ((s16 *)actor)[0x46 / 2] = 0;
        ((s16 *)actor)[0x4E / 2] = 0;
        actor->state.attack_word = Actor_param_tbl[actor->kind][0xA] | 0x1000000;
        actor->step++;
    }
}

void Swing_Camera2(s32 mode, s32 a, s32 b, void *pos);

/* Second step of action 4, the dash: runs ahead until a wall, a change of floor height or the timer ends it. At a wall,
   if bit 0x80 of byte 6 is set, the camera is jolted. Then puts the normal attack back and waits 0x30 frames. */
void Actor3D_act_attack_dash(ACTOR3D_WORK *actor) {
    ACTOR3D_STATE *probe = &actor->state;
    s32 done = 0;
    s32 footfall;

    if (actor->state.map_flags & 1) {
        done = 1;
        if (actor->enable & 0x80) {
            Swing_Camera2(0x1E, 0x3E8, 0x1388, &actor->x);
        }
    }
    footfall = actor->anim_frame == 0;
    if (actor->anim_frame == 4) {
        footfall = 1;
    }
    if (footfall) {
        Sound_call2(0x196, &actor->x);
    }
    if (probe->map_flags & 4) {
        done = 1;
    }
    if (--probe->attack_timer == 0) {
        done = 1;
    }
    if (done) {
        actor->anim_no = 0;
        probe->attack_word = Actor_param_tbl[actor->kind][0xB] | 0x1000000;
        probe->attack_timer = 0x30;
        actor->step++;
    } else {
        Obj_move_by_heading(actor, actor->speed_x, actor->speed_y, actor->speed_z);
    }
}

void Actor3D_back_away_set();

/* Last step of action 4: counts down the timer at 0x380, then backs away (action 5). */
void Actor3D_act_attack_wait(ACTOR3D_WORK *actor) {
    u16 timer;

    timer = actor->state.attack_timer - 1;
    actor->state.attack_timer = timer;
    if (!(timer & 0xFFFF)) {
        Actor3D_back_away_set();
    }
}

/* Action 5: backs away while turning toward the player, stopping the move at a wall or a change of floor height. When
   the timer at 0x382 runs out it walks again. */
void Actor3D_act_back_away(ACTOR3D_WORK *actor) {
    u8 *player = Player_work;

    if (actor->state.map_flags & 5) {
        actor->speed_x = 0;
    }
    if (--actor->state.back_timer == 0) {
        Actor3D_walk_set(actor);
    } else {
        actor->heading = ((u16)actor->heading +
            Vec_turn_step(&actor->x, (void *)(player + 0x14), actor->heading, 0x80)) & 0xFFF;
        Obj_move_by_heading(actor, actor->speed_x, actor->speed_y, actor->speed_z);
    }
}

void Actor3D_act_hurt_fall(u8 *work);
void Actor3D_act_hurt_bounce(OBJ_WORK *work);

/* Runs one routine while the object's step (byte 0xA) is 0 and another one after it. */
void Actor3D_act_hurt(OBJ_WORK *work) {
    if (work->step == 0) {
        Actor3D_act_hurt_fall(work);
    } else {
        Actor3D_act_hurt_bounce(work);
    }
}

#include "stage_w4_launch.h"
#define W4A ((LaunchActor *)work)
/* First step of the thrown-back actions: moves through the air and, once on the ground again, starts
   a smaller bounce (higher in action 6 than in the other) and goes to the next step. A wall stops the
   forward speed. */
void Actor3D_act_hurt_fall(u8 *work) {
    Actor3D_wall_stop(work);
    if (W4A->busy == 0) {
        if (W4A->sub == 6) {
            W4A->velX = 0x40;
            W4A->velY = -0xE0;
        } else {
            W4A->velX = 0x40;
            W4A->velY = -0xA0;
        }
        do {
            W4A->accel = 0x20;
        } while (0);
        W4A->step++;
    }
    Actor3D_fall_step(work);
}

s32 Actor3D_wall_stop();
void Actor3D_fall_step(OBJ_WORK *actor);
s32 Actor3D_turn_back_set(ACTOR3D_WORK *);

/* Second step of the thrown-back actions: flies until it is on the ground. Then action 6 goes on to
   action 7 (animation 4) and the other turns around and walks. */
void Actor3D_act_hurt_bounce(OBJ_WORK *work) {
    Actor3D_wall_stop();
    if (work->airborne == 0) {
        if (work->act == 6) {
            work->anim_no = 4;
            work->act = 7U;
            work->step = 0;
            return;
        }
        Actor3D_turn_back_set(work);
        return;
    }
    Actor3D_fall_step(work);
}

/* If the map check noted a wall, clears the forward and side speeds. Returns that bit. */
s32 Actor3D_wall_stop(ACTOR3D_WORK *actor) {
    s32 wall;

    wall = actor->state.map_flags & 1;
    if (wall != 0) {
        actor->speed_x = 0;
        actor->speed_z = 0;
    }
    return wall;
}

/* One frame in the air: marks the actor off the ground, moves by its speeds and adds gravity (0x4E)
   to the vertical speed. */
void Actor3D_fall_step(OBJ_WORK *actor) {
    actor->airborne = 1;
    Obj_move_by_heading(actor, actor->speed_x, actor->speed_y, actor->speed_z);
    actor->speed_y += (u16)actor->accel_y;
}

/* Does nothing. */
void Actor3D_act_weak(void) {
}

/* Starts the wait: action 0, animation 0, timer 0x100. */
void Actor3D_wait_set(ACTOR3D_WORK *arg) {
    ACTOR3D_WORK *actor = arg;

    actor->state.wait_timer = 0x100;
    actor->anim_no = 0;
    actor->act = 0;
    actor->step = 0;
}

/* Starts the walk: action 1, animation 1, speed 0x18 for 0x40 frames. */
void Actor3D_walk_set(ACTOR3D_WORK *actor) {
    actor->anim_no = 1;
    actor->speed_x = 0x18;
    actor->speed_y = 0;
    actor->accel_y = 0;
    actor->state.walk_timer = 0x40;
    actor->act = 1;
    actor->step = 0;
}

/* Starts turning around: action 2, animation 1, target heading half a turn from the present one
   (also returned). */
s32 Actor3D_turn_back_set(ACTOR3D_WORK *actor) {
    s16 away;

    if (actor->anim_no != 1) {
        actor->anim_no = 1U;
    }
    actor->act = 2;
    actor->step = 0;
    away = ((u16)actor->heading + 0x800) & 0xFFF;
    actor->state.target_heading = away;
    return (s32) away;
}

/* Starts backing away: action 5, animation 2, speed -0x80 for 12 frames. */
void Actor3D_back_away_set(ACTOR3D_WORK *actor)
{
    actor->anim_no = 2;
    actor->speed_x = -0x80;
    actor->state.back_timer = 0xC;
    actor->speed_y = 0;
    actor->accel_y = 0;
    actor->act = 5;
    actor->step = 0;
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor3D_free alone has 144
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
void Actor3D_free(void) {
    Actor_free();
}

typedef struct { s16 x, y, z, pad; } Vec16_8010E480;
typedef struct { s32 x, y, z, pad; } Vec32_8010E480;

typedef struct {
    u16 flags;
    s16 seed;
    u8 pad4[0xC];
    u16 bodyHit;
    u8 pad12[2];
    s16 reachHit;
    u8 pad16[2];
    Vec16_8010E480 hitPos;
    s32 bodyWork[4];
    s32 reachWork[4];
    u8 sight[4];
} Work_8010E480;

typedef struct {
    u8 pad0;
    u8 slot, pad2, kind;
    u8 pad4[4];
    u8 routine;
    u8 pad9[0xB];
    Vec16_8010E480 pos;
    Vec32_8010E480 fixed;
    Vec16_8010E480 prevPos;
    Vec32_8010E480 prevFixed;
    u8 pad44[0x10];
    Vec16_8010E480 rot, prevRot;
    u8 pad64[0x10];
    s8 airborne, prevAirborne;
    u8 pad76[0xAC - 0x76];
    u8 action, prevAction;
    u8 padAE[0x15E - 0xAE];
    u16 color;
    u8 pad160[0x20];
    Vec16_8010E480 bodyPos;
    u8 pad188[0x348 - 0x188];
    Work_8010E480 work;
} Actor_8010E480;

#define actor ((Actor_8010E480 *)arg)
#define ABS_8010E480(v) ((v) < 0 ? -(v) : (v))
#define HIT_8010E480 ((void (*)(void *, s32, s32, s32, s32, void *, s32, s32, s32))Hit_sphere_add)

/* One frame: saves the last pose, draws a random number for the delays, runs the mode, notes whether
   the player is in sight, animates, moves against the map and settles on the floor (a floor step over 0x100
   clears the variant). Places a hit sphere on the body while flag 1 is set, and a second one 100 units
   ahead if flag 2 is set as well. */
void Actor43_main(void *arg) {
    extern void (*Actor43_mode_tbl[])();
    Work_8010E480 *work = &actor->work;
    s32 ground;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAirborne = actor->airborne;
    actor->color = 0x4210;
    work->seed = ((s32 (*)(void))rand)();
    Actor43_mode_tbl[actor->routine](actor);
    actor->fixed.x = actor->pos.x << 16;
    actor->fixed.y = actor->pos.y << 16;
    actor->fixed.z = actor->pos.z << 16;
    if (((s32 (*)(void *, void *))Sight_probe_check)(work->sight, actor)) {
        work->flags |= 0x20;
    } else {
        work->flags &= ~0x20;
    }
    if (actor->prevAction != actor->action) {
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, actor->action, 0);
    } else {
        ((void (*)(void *))Obj_anim_step)(actor);
    }
    ((s32 (*)(void *))Obj_map_collide)(actor);
    ground = ((s32 (*)(void *))Obj_ground_height_get)(actor);
    if (actor->airborne == 0) {
        if (ABS_8010E480(actor->pos.y - (s16)ground) > 0x100) {
            actor->kind = 0;
        }
        if (actor->pos.y < (s16)ground) {
            actor->pos.y += 0x28;
            if (actor->pos.y > (s16)ground) {
                actor->pos.y = ground;
            }
        } else {
            actor->pos.y = ground;
        }
    }
    ((void (*)(void *, s32, s32, s32))Shadow_queue_obj)(actor, 0x80, 0x200, 0);
    if (work->flags & 1) {
        work->hitPos = actor->bodyPos;
        HIT_8010E480(&work->hitPos, 0x6E, 0, 0x8000, actor->slot, work->bodyWork, work->bodyHit | 0x04880000, 0x800000, 0);
        if (work->flags & 2) {
            work->hitPos.x += (((s32 (*)(s32))rsin)(actor->rot.y + 0x800) * 100) >> 12;
            work->hitPos.z += (((s32 (*)(s32))rcos)(actor->rot.y + 0x800) * 100) >> 12;
            HIT_8010E480(&work->hitPos, 0x50, 0, 0x8000, actor->slot, work->reachWork, work->reachHit | 0x04880000, 0x800000, 0);
        }
    }
    work->bodyWork[0] = 0;
    work->reachWork[0] = 0;
}
#undef actor
#undef ABS_8010E480
#undef HIT_8010E480

#include "stage_w5_hit.h"

extern u8 Actor43_body_box[];

/* Sets up model, scale, sight probe, life, hit box and hit attacks, puts the actor on the floor and
   remembers that spot as its home. Starts in mode 1 with the body hit sphere on. */
void Actor43_init(ACTOR43_WORK *actor) {
    s16 height;

    actor->flags |= 2;
    actor->pitch = 0;
    actor->heading = (actor->xC << 9) & 0xE00;
    actor->roll = 0;
    actor->turn_a = 0;
    actor->turn_b = 0;
    actor->airborne = 0;
    actor->unk_75 = 0;
    Obj_model_set(actor, 0);
    actor->scale_x = 0x200;
    actor->scale_y = 0x200;
    actor->scale_z = 0x200;
    Sight_probe_init((u8 *)actor + 0x388, 3, -0xC8);
    actor->life_before = actor->life_max = actor->life = Actor_param_tbl[actor->kind][8] << 4;
    actor->body_box = Actor43_body_box;
    height = Obj_ground_height_get(actor);
    actor->y = height;
    actor->y_fixed = height << 16;
    actor->mode = 1;
    actor->act = 0;
    actor->step = 0;
    actor->xB = 0;
    actor->color = 0x4210;
    Obj_anim_set(actor, 5, 0);
    ((W5Hit *)(&actor->state.work_flags))->timer = 0xB4;
    ((W5Hit *)(&actor->state.work_flags))->x34E = 0;
    ((W5Hit *)(&actor->state.work_flags))->flags |= 1;
    ((W5Hit *)(&actor->state.work_flags))->x358 = Actor_param_tbl[actor->kind][0xB];
    ((W5Hit *)(&actor->state.work_flags))->x35C = Actor_param_tbl[actor->kind][0xC];
    ((W5Hit *)(&actor->state.work_flags))->x35A = 0;
    ((W5Hit *)(&actor->state.work_flags))->x35E = 0;
    actor->state.hit_word = 0;
    actor->state.unk_36C = 0;
    actor->state.front_hit_word = 0;
    actor->state.unk_37C = 0;
    ((W5Hit *)(&actor->state.work_flags))->x350 = 0;
    *(W5Vec16 *)&actor->state.home_x = *(W5Vec16 *)&actor->x;
}

s32 Vec_distance(void *, void *);

/* Mode 1, idle. A nonzero variant more than 10 units from home walks back. A body hit goes to the
   hurt or death reaction (mode 5) or to shooting (mode 2). With the player in sight it turns toward the
   player and, when the animation ends, takes the next mode (shooting). */
void Actor43_play(ACTOR43_WORK *actor) {
    ACTOR43_STATE *work = &actor->state;
    s8 hit;

    if (actor->variant != 0 && Vec_distance(&actor->x, &actor->state.home_x) >= 0xB) {
        actor->mode = 6;
        actor->act = 0;
    } else {
        hit = Actor43_damage_take(actor);
        if (hit != 0) {
            if (hit < 0) {
                actor->mode = 5;
                actor->act = 0;
            } else {
                actor->mode = 2;
                actor->act = 0;
                actor->anim_no = 0;
            }
        } else if (work->work_flags & 0x20) {
            actor->heading = ((u16)actor->heading + Vec_turn_step(&actor->x, &Player_pos, actor->heading, 0x34)) & 0xFFF;
            if (actor->anim_end < 0) {
                actor->anim_no = 0;
                actor->mode++;
            }
        }
    }
}

extern void (*Actor43_shoot_act_tbl[])(u8 *);

/* Mode 2, shooting: a body hit that returns -1 goes to mode 5; otherwise runs the shooting step
   and counts down the shooting time and the delay between shots. */
void Actor43_shoot(ACTOR43_WORK *actor) {
    if ((s8)Actor43_damage_take(actor) < 0) {
        actor->mode = 5;
        actor->act = 0;
        return;
    }
    Actor43_shoot_act_tbl[actor->act](actor);
    if (actor->state.action_timer) {
        actor->state.action_timer -= 1;
    }
    if (actor->state.shot_delay) {
        actor->state.shot_delay -= 1;
    }
}

/* Shooting step 0: when the animation ends, starts animation 1 and sets the shooting time to a
   random 30 to 61 frames. */
void Actor43_act_shoot_ready(ACTOR43_WORK *actor) {
    if (actor->anim_end < 0) {
        actor->anim_no = 1;
        actor->state.shot_delay = 0;
        actor->state.action_timer = (actor->state.random & 0x1F) + 0x1E;
        actor->act++;
    }
}

s16 Vec_turn_step(void *, void *, s16, s32);
extern s32 Player_pos;

/* Shooting step 1: when the animation ends, moves on; asks for animation 0x10 first if the player
   is more than 0x68 angle units off the heading. */
void Actor43_act_shoot_turn_start(OBJ_WORK *actor) {
    s16 turn;

    if (actor->anim_end < 0) {
        turn = Vec_turn_step(&actor->x, &Player_pos, actor->heading, 0x400);
        if (turn >= 0) {
            if (turn < 0x69) {

            } else {
                goto block_5;
            }
        } else if (-turn >= 0x69) {
block_5:
            actor->anim_no = 0x10;
        }
        actor->act++;
    }
}

/* Shooting step 2: turns toward the player, with sound 0x1B6 at pose frames 5 and 0x14, and moves on
   once less than 0x34 angle units off. */
void Actor43_act_shoot_turn(ACTOR43_WORK *actor) {
    s16 turn;

    turn = Vec_turn_step(&actor->x, &Player_pos, actor->heading, 0x34);
    actor->heading = ((u16)actor->heading + turn) & 0xFFF;
    if (actor->anim_frame == 5 || actor->anim_frame == 0x14) {
        Sound_call2(0x1B6, &actor->x);
    }
    if (turn >= 0 ? turn < 0x34 : -turn < 0x34) {
        actor->anim_no = 3;
        actor->act++;
    }
}

/* Shooting step 3: when the animation has ended and the delay is over, spawns a shot (kind 9,
   variant 3) ahead of the joint at 0x188 and sets a 15 frame delay. */
void Actor43_act_shoot_spawn(ACTOR43_WORK *actor) {
    SHOT09_WORK *shot;

    if (actor->anim_end < 0 && actor->state.shot_delay == 0) {
        shot = (u8 *)Shot_alloc();
        if (shot != NULL) {
            shot->flags = 1;
            shot->kind = 9;
            shot->variant = 3;
            *(ActorVector *)&shot->x = *(ActorVector *)&actor->muzzle_x;
            shot->x_fixed = shot->x << 16;
            shot->y_fixed = shot->y << 16;
            shot->z_fixed = shot->z << 16;
            Vec_move_by_heading(&shot->x, &shot->x_fixed, (u16)actor->heading & 0xFFF, 0x800, 0x140, 0);
            shot->aim_heading = (u16)actor->heading;
        }
        actor->state.shot_delay = 0xF;
        actor->anim_no = 4;
        actor->act++;
    }
}

/* Shooting step 4: when the animation ends, asks for animation 2 and moves on. */
void Actor43_act_shoot_recover(OBJ_WORK *actor) {
    if (actor->anim_end < 0) {
        actor->anim_no = 2;
        actor->act++;
    }
}

/* Shooting step 5: when the animation ends, goes back to step 1. If the shooting time is used up
   it changes mode instead: variant 0 walks (mode 6), others raise the guard (mode 3). */
void Actor43_act_shoot_end(ACTOR43_WORK *actor) {
    if (actor->anim_end < 0) {
        actor->anim_no = 1;
        actor->act = 1;
        if (actor->state.action_timer == 0) {
            if (actor->variant == 0) {
                actor->mode = 6;
            } else {
                actor->mode = 3;
            }
            actor->act = 0;
        }
    }
}

extern void (*Actor43_guard_act_tbl[])(u8 *);
/* Mode 3, guard. Hits on the front hit sphere cost no life, and in that frame the body hit is not
   looked at. Too much added damage there, or a hit with bit 0x20000000, breaks the guard (mode 4).
   A body hit that returns -1 goes to mode 5. Otherwise runs the guard step. */
void Actor43_guard(ACTOR43_WORK *actor) {
    s8 hit = Actor43_guard_hit_take(actor);

    if (hit != 0) {
        if (hit < 0) {
            actor->mode = 4;
            actor->act = 0;
            actor->anim_no = 9;
            actor->state.action_timer = 0;
            actor->state.work_flags &= 0xFFFD;
            return;
        }
    } else if ((s8)Actor43_damage_take(actor) < 0) {
        actor->mode = 5;
        actor->act = 0;
        return;
    }
    Actor43_guard_act_tbl[actor->act](actor);
}

/* Guard step 0: asks for animation 5, turns the front hit sphere on and sets a random delay of
   30 to 61 frames. */
void Actor43_act_guard_start(ACTOR43_WORK *actor) {
    actor->anim_no = 5;
    actor->state.work_flags |= 2;
    actor->state.action_timer = (actor->state.random & 0x1F) + 0x1E;
    actor->act++;
}

/* Guard step 1: once the animation has ended, counts the delay down; then asks for animation 0. */
void Actor43_act_guard_wait(ACTOR43_WORK *actor) {
    u16 timer;

    if (actor->anim_end < 0) {
        timer = (u16)actor->state.action_timer - 1;
        actor->state.action_timer = timer;
        if ((timer << 0x10) == 0) {
            actor->anim_no = 0;
            actor->act++;
        }
    }
}

/* Guard step 2: when the animation ends, goes back to mode 1 and turns the front hit sphere off. */
void Actor43_act_guard_end(ACTOR43_WORK *actor) {
    if (actor->anim_end < 0) {
        actor->mode = 1;
        actor->act = 0;
        actor->state.work_flags = (u16) (actor->state.work_flags & 0xFFFD);
    }
}

/* Mode 4, guard broken: pushed back along the hit heading with a speed that changes by frame.
   When the animation ends, variant 0 goes to shooting (mode 2) and others walk (mode 6).
   A body hit that returns -1 goes to mode 5. */
void Actor43_guard_break(ACTOR43_WORK *actor) {
    s16 speed;
    s16 frames;

    if ((s8)Actor43_damage_take(actor) < 0) {
        actor->mode = 5;
        actor->act = 0;
    } else {
        frames = ++actor->state.action_timer;
        speed = frames < 0x1B ? 3 : 0;
        if (frames < 0x15) {
            speed = 6;
        }
        if (frames < 0xF) {
            speed = 9;
        }
        if (frames < 9) {
            speed = 7;
        }
        if (frames < 4) {
            speed = 0;
        }
        actor->x += rsin(actor->state.hit_heading + 0x800) * speed >> 12;
        actor->z += rcos(actor->state.hit_heading + 0x800) * speed >> 12;
        if (actor->anim_end < 0) {
            if (actor->variant != 0) {
                actor->mode = 6;
                actor->act = 0;
            } else {
                actor->mode = 2;
                actor->act = 0;
            }
        }
    }
}

/* Runs the routine for the action byte. */
void Actor43_hurt(OBJ_WORK *obj) {
    Actor43_hurt_act_tbl[obj->act](obj);
}

/* Hurt step 0 (mode 5): asks for animation 0xD if flag 8 is set (knocked down from the front), else
   0xA (from behind), marks the actor airborne and clears the two frame counters. No routine of this
   actor clears flag 8, so after one knock-down from the front every later one looks the same. */
void Actor43_act_hurt_start(ACTOR43_WORK *actor) {
    u16 *work = (u16 *)(&actor->state.work_flags);

    if (work[0] & 8) {
        actor->anim_no = 0xD;
    } else {
        actor->anim_no = 0xA;
    }
    actor->airborne = 1;
    work[2] = 0;
    work[3] = 0;
    actor->act++;
}

extern s32 rcos(s32);
extern s32 rsin(s32);

/* Hurt step 1: thrown away from where the hit came from, up for 5 frames and down for 4. When the
   animation ends it lands and picks the next animation by flag 8 (hit from the front). */
void Actor43_act_hurt_fly(ACTOR43_WORK *actor) {
    s32 rise = 0;
    s16 push_time;
    s16 rise_time;
    s16 speed;

    push_time = actor->state.action_timer;
    speed = push_time < 9 ? 0x18 : 0;
    if (push_time < 5) {
        speed = 0x38;
    }
    rise_time = actor->state.rise_timer;
    if (rise_time < 9) {
        rise = 0x15;
    }
    if (rise_time < 5) {
        rise = -0x15;
    }
    actor->state.action_timer = push_time + 1;
    ((u16 *)actor)[0x34E / 2]++;
    actor->x += rsin(actor->state.hit_heading + 0x800) * speed >> 12;
    actor->z += rcos(actor->state.hit_heading + 0x800) * speed >> 12;
    actor->y += rise;
    if (actor->anim_end < 0) {
        if (actor->state.work_flags & 8) {
            actor->anim_no = 0xE;
        } else {
            actor->anim_no = 0xB;
        }
        actor->airborne = 0;
        actor->act++;
    }
}

extern s32 rsin(s32);
extern s32 rcos(s32);
typedef struct { s16 x[4]; } Pos8010F1B8;

/* Hurt step 2: slides back along the hit heading. When the animation ends, with no life left it
   spawns a blast (effect 0x80, variant 0x41) and goes to mode 7; otherwise it starts getting up. */
void Actor43_act_hurt_slide(ACTOR43_WORK *actor)
{
    ACTOR43_STATE *work;
    EFFECT80_WORK *effect;

    work = &actor->state.work_flags;
    actor->x += (rsin(actor->state.hit_heading + 0x800) * 5) >> 12;
    actor->z += (rcos(actor->state.hit_heading + 0x800) * 5) >> 12;
    if (actor->anim_end < 0) {
        if (actor->life == 0) {
            effect = (u8 *)Effect_alloc();
            if (effect) {
                effect->flags = 5;
                effect->kind = 0x80;
                effect->variant = 0x41;
                *(Pos8010F1B8 *)&effect->pos_x = *(Pos8010F1B8 *)&actor->x;
            }
            actor->mode = 7;
            actor->act = 0;
        } else {
            if (work->work_flags & 8) {
                actor->anim_no = 0xF;
            } else {
                actor->anim_no = 0xC;
            }
            work->action_timer = 0;
            actor->act++;
        }
    }
}

/* Sways the actor, less as the timer runs, then picks the next state. */
/* Hurt step 3: moves back toward where the hit came from (the earlier steps move away from it) at a
   speed set by frame: frames 5 to 10 fast, 11 to 13 slower, else still. When the animation ends,
   variant 0 shoots (mode 2) and others walk (mode 6). */
void Actor43_act_hurt_end(ACTOR43_WORK *work) {
    s16 speed;
    s16 time = work->state.action_timer;

    speed = time < 0xE ? 0xA : 0;
    if (time < 0xB) {
        speed = 0x15;
    }
    if (time < 5) {
        speed = 0;
    }
    work->state.action_timer = time + 1;
    work->x += (rsin(work->state.hit_heading) * speed) >> 12;
    work->z += (rcos(work->state.hit_heading) * speed) >> 12;
    if (work->anim_end < 0) {
        if (work->variant != 0) {
            work->mode = 6;
        } else {
            work->mode = 2;
        }
        work->act = 0;
    }
}

/* Mode 6, walking. A nonzero variant only sounds 0xA3 when either sphere is struck and takes no
   damage here. Variant 0 takes guard damage (break: mode 4) and body damage (-1: mode 5).
   Then runs the walking step. */
void Actor43_walk(ACTOR43_WORK *actor) {
    extern void (*Actor43_walk_act_tbl[])(u8 *);
    s8 Actor43_damage_take(ACTOR43_WORK *actor);
    s8 hit;

    if (actor->variant != 0) {
        if (actor->state.hit_word & 0x38000000) {
            Sound_call2(0xA3, &actor->x);
        }
        if (actor->state.front_hit_word & 0x38000000) {
            Sound_call2(0xA3, &actor->x);
        }
    } else {
        hit = Actor43_guard_hit_take(actor);
        if (hit != 0) {
            if (hit < 0) {
                actor->mode = 4;
                actor->act = 0;
                actor->anim_no = 9;
                actor->state.action_timer = 0;
                actor->state.work_flags &= 0xFFFD;
                return;
            }
        } else if (Actor43_damage_take(actor) < 0) {
            actor->mode = 5;
            actor->act = 0;
            return;
        }
    }
    Actor43_walk_act_tbl[actor->act](actor);
}

/* Walk step 0: a nonzero variant turns toward its home; turns the front hit sphere on and asks for
   animation 6. */
void Actor43_act_walk_start(ACTOR43_WORK *actor) {
    if (actor->variant != 0) {
        actor->heading =
            ((u16)actor->heading +
             Vec_turn_step(&actor->x, (void *)(&actor->state.home_x), actor->heading, 0x100)) & 0xFFF;
    }
    actor->state.work_flags |= 2;
    actor->anim_no = 6;
    actor->act++;
}

typedef struct { s16 x, y, z, pad; } Vec16_8010F51C;

typedef struct {
    u16 flags;
    u16 delay;
    s16 timer;
    u8 pad6[0x4A];
    Vec16_8010F51C target;
} Work_8010F51C;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[5];
    u8 stage;
    u8 padA[0xA];
    Vec16_8010F51C pos;
    u8 pad1C[0x3A];
    s16 angle;
    u8 pad58[0xA7 - 0x58];
    s8 done;
    u8 padA8[4];
    u8 action;
    u8 padAD[0x348 - 0xAD];
    Work_8010F51C work;
} Actor_8010F51C;

#define actor ((Actor_8010F51C *)arg)
#define ABS_8010F51C(v) ((v) < 0 ? -(v) : (v))

/* Walk step 1: a nonzero variant turns toward its home. When the animation ends, sets the walk
   time (frames to home along the longer axis, or a random 30 to 61 for variant 0) and asks for
   animation 8. */
void Actor43_act_walk_ready(void *arg) {
    Work_8010F51C *work = &actor->work;

    if (actor->kind != 0) {
        actor->angle = (actor->angle + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, &actor->work.target, actor->angle, 0x100)) & 0xFFF;
    }
    if (actor->done < 0) {
        if (actor->kind != 0) {
            s16 framesZ = 0;
            s16 framesX = 0;
            s16 step;

            step = ABS_8010F51C((((s32 (*)(s32))rsin)(actor->angle + 0x800) * 6) >> 12);
            if (step != 0) {
                framesX = ABS_8010F51C(actor->pos.x - work->target.x) / step;
            }
            step = ABS_8010F51C((((s32 (*)(s32))rcos)(actor->angle + 0x800) * 6) >> 12);
            if (step != 0) {
                framesZ = ABS_8010F51C(actor->pos.z - work->target.z) / step;
            }
            if (framesX < framesZ) {
                work->timer = framesZ;
            } else {
                work->timer = framesX;
            }
        } else {
            actor->work.timer = (actor->work.delay & 0x1F) + 0x1E;
        }
        actor->action = 8;
        actor->stage++;
    }
}
#undef actor
#undef ABS_8010F51C

#include "stage_delay_8010f780.h"

/* Walk step 2: walks forward at 6 units a frame (a nonzero variant only while time is left), with
   sound 0x1B6 at pose frames 5 and 0x14. Moves on when the time is up and the animation ends. */
void Actor43_act_walk_move(ACTOR43_WORK *actor) {
    Delay_8010F780 *work = (Delay_8010F780 *)(&actor->state.work_flags);

    if (actor->variant == 0) {
        actor->x += (rsin(actor->heading + 0x800) * 6) >> 12;
        actor->z += (rcos(actor->heading + 0x800) * 6) >> 12;
    } else if (work->delay != 0) {
        actor->x += (rsin(actor->heading + 0x800) * 6) >> 12;
        actor->z += (rcos(actor->heading + 0x800) * 6) >> 12;
    }
    if (work->delay != 0) {
        work->delay--;
    }
    if (actor->anim_frame == 5 || actor->anim_frame == 0x14) {
        Sound_call2(0x1B6, &actor->x);
    }
    if (actor->anim_end < 0 && work->delay == 0) {
        actor->anim_no = 7;
        actor->act++;
    }
}

/* Walk step 3: when the animation ends, goes to shooting (mode 2) and turns the front hit sphere off. */
void Actor43_act_walk_end(ACTOR43_WORK *actor) {
    if (actor->anim_end < 0) {
        actor->mode = 2;
        actor->act = 0;
        actor->state.work_flags = (u16) (actor->state.work_flags & 0xFFFD);
    }
}

/* Mode 7, death: leaves the drops of its kind at the first joint and frees the actor. */
void Actor43_die(u8 *actor) {
    Obj_drops_spawn(actor, actor + 0x180);
    Actor_free(actor);
}

/* Takes the damage struck on the body off the life and keeps the heading away from where it came
   from. Returns 1 for a hit it stands, -1 when the damage added up passes the kind's limit or life
   reaches 0, else 0. With -1 it sets flag 8 for a hit from the front or 0x10 for one from behind. */
s32 Actor43_damage_take(ACTOR43_WORK *actor) {
    s8 hit = 0;
    s32 limit = Actor_param_tbl[actor->kind][9];
    ACTOR43_STATE *work = &actor->state;
    s32 damage = actor->state.hit_word & 0xFFFFFF;

    if (damage) {
        if (actor->state.hit_word & 0x38000000) {
            actor->state.damage_sum += damage;
            actor->life_before = (u16)actor->life;
            actor->life -= damage;
            if (actor->life < 0) {
                actor->life = 0;
            }
            actor->state.hit_heading = Hit_side_calc(&actor->x, &actor->state.hit_from_x, actor->heading, 0);
            actor->color = 0x7FFF;
            if (actor->state.damage_sum > limit || actor->life == 0) {
                hit = -1;
                actor->state.damage_sum = 0;
                Sound_call2(0xA2, &actor->x);
                if (actor->state.hit_heading & 0xFFFF0000) {
                    actor->state.work_flags |= 0x10;
                } else {
                    actor->state.work_flags |= 8;
                }
            } else {
                hit = 1;
                Sound_call2(0xA0, &actor->x);
            }
            if (work->hit_heading & 0xFFFF0000) {
                work->hit_heading += 0x800;
            }
            work->hit_heading = *(u16 *)&work->hit_heading;
        }
    }
    return hit;
}

s32 rcos(s32);
s32 rsin(s32);

/* Takes hits on the front hit sphere; life is not reduced. Returns -1 when the added damage passes
   the kind's guard limit or the hit has bit 0x20000000; else pushes the actor back and returns 1.
   Returns 0 with no hit. */
s8 Actor43_guard_hit_take(ACTOR43_WORK *actor) {
    u8 limit = Actor_param_tbl[actor->kind][0xA];
    s8 hit = 0;
    s32 damage = actor->state.front_hit_word & 0xFFFFFF;

    if (damage != 0 && (actor->state.front_hit_word & 0x38000000)) {
        actor->state.guard_damage_sum += damage;
        actor->state.hit_heading = Hit_side_calc(&actor->x, &actor->state.front_hit_from_x, actor->heading, 0);
        if (actor->state.hit_heading & 0xFFFF0000) {
            actor->state.hit_heading += 0x800;
        }
        actor->state.hit_heading = *(u16 *)&actor->state.hit_heading;
        if (actor->state.guard_damage_sum > limit || (actor->state.front_hit_word & 0x20000000)) {
            hit = -1;
            actor->state.guard_damage_sum = 0;
        } else {
            hit = 1;
            actor->x += (rsin(actor->state.hit_heading + 0x800) * 25) >> 12;
            actor->z += (rcos(actor->state.hit_heading + 0x800) * 25) >> 12;
        }
        Sound_call2(0xA3, &actor->x);
    }
    return hit;
}

extern void (*Big_actor02_mode_tbl[])(UpdateActor *);
void Obj_model_build_yaw(UpdateActor *actor);
void Obj_pose_unpack(UpdateActor *actor);
/* Each frame: keeps the last animation, position and heading, draws a random number, runs the mode,
 * then animates (or only unpacks the pose and builds the model, when own flag 0x10 is clear), draws the
 * shadow and, with own flag 8, adds a hit sphere at joint 0. The hit word is cleared last. */
void Big_actor02_main(BIG_ACTOR02_WORK *actor) {
    BIG_ACTOR02_STATE *own;

    actor->playing_anim = actor->anim_no;
    *(ActorVector *)&actor->prev_x = *(ActorVector *)&actor->x;
    *(ActorFixed *)&actor->prev_x_fixed = *(ActorFixed *)&actor->x_fixed;
    *(ActorVector *)&actor->prev_pitch = *(ActorVector *)&actor->pitch;
    actor->color = 0x4210;
    actor->state.random_value = rand();
    Big_actor02_mode_tbl[actor->mode](actor);
    own = &actor->state.own_flags;
    if (own->own_flags & 0x10) {
        if (actor->playing_anim != actor->anim_no) {
            Obj_anim_set(actor, actor->anim_no, 0);
        } else {
            Obj_anim_step(actor);
        }
    } else {
        Obj_pose_unpack(actor);
        Obj_model_build_yaw(actor);
    }
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x100, 0x200, 0);
    }
    if ((actor->flags & 1) && (own->own_flags & 8)) {
        *(ActorVector *)&own->hit_x = *(ActorVector *)&actor->joint0_x;
        Hit_sphere_add(&own->hit_x, 0xD0, 0, 0x8000, actor->id, &own->hit_word, (u16)own->attack_power | 0x04880008, 0x800000, 0);
    }
    own->hit_word = 0;
}

#include "stage_work_1078b8.h"
extern u8 **Big_actor_param_tbl;
extern u8 Big_actor02_body_box[];
extern void Hud_bar_color_alloc(u8 *, s32, s32, s32, s32);

/* Takes two shots of kind 0x0A as its arms, at joints 2 and 4, and sets the model, the sight probe and
 * the life (32 times a byte of its parameter row). With a non-zero variant: play mode, action 0, a HUD panel
 * and the second arm marked as gone; with variant 0: mode 4, action 14. If the first arm gets no slot it
 * frees itself and still carries on. */
void Big_actor02_init(BIG_ACTOR02_WORK *actor) {
    Work1078B8 *work;
    SHOT0A_WORK *arm;
    u8 life;

    arm = Shot_alloc();
    work = (Work1078B8 *)(&actor->state.own_flags);
    actor->state.first_arm = arm;
    if (arm != NULL) {
        arm->flags = 0x25;
        ((s8 *)actor->state.first_arm)[2] = 0xA;
        ((s8 *)actor->state.first_arm)[3] = 0;
        ((s8 *)actor->state.first_arm)[0xC] = actor->id;
        ((s8 *)actor->state.first_arm)[0xD] = 2;
        ((s8 *)actor->state.first_arm)[0xE] = 0x40;
        ((s8 *)actor->state.first_arm)[0xF] = 1;
    } else {
        Big_actor_free(actor);
    }
    arm = Shot_alloc();
    work->second = arm;
    if (arm != NULL) {
        arm->flags = 0x25;
        work->second[2] = 0xA;
        work->second[3] = 1;
        work->second[0xC] = actor->id;
        work->second[0xD] = 4;
        if (actor->variant != 0) {
            work->second[0xE] = 1;
        } else {
            work->second[0xE] = 0;
        }
    } else {
        Big_actor_free(actor);
        Shot_free((s32)work->first);
    }
    actor->pitch = 0;
    actor->roll = 0;
    *(s32 *)&actor->turn_a = 0;
    actor->flags |= 2;
    Obj_model_set(actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x200;
    work->timer = 0x1E;
    work->x4 = 0;
    work->x8 = 0;
    work->x14 = 0;
    work->x18 = 0;
    Sight_probe_init(work->buf, Big_actor_param_tbl[actor->kind][actor->variant * 16 + 0xF], -0x60);
    life = Big_actor_param_tbl[actor->kind][actor->variant * 16 + 8];
    actor->body_box = Big_actor02_body_box;
    actor->examine_box = 0;
    actor->life_before = actor->life_max = actor->life = life << 5;
    actor->y_fixed = (actor->y = Obj_ground_height_get(actor)) << 16;
    if (actor->variant != 0) {
        actor->part3_hidden = -1;
        actor->mode = 1;
        actor->act = 0;
        *(s16 *)&actor->step = 0;
        Obj_anim_set(actor, 0, 0);
        Hud_bar_color_alloc(actor, 0, 0, 0x51, 0x203050);
    } else {
        actor->mode = 4;
        actor->act = 0xE;
        *(s16 *)&actor->step = 0;
        Obj_anim_set(actor, 1, 0);
    }
    actor->color = 0x4210;
}

void Hud_bar_free();
s32 Big_actor02_damage_take(BIG_ACTOR02_WORK *work);

typedef struct {
    u16 flags;
    u8 pad2[8];
    s16 rest;
    u8 padC[0x18];
    u8 sight[4];
} Work_80110018;
typedef struct {
    u8 pad0[9];
    u8 routine;
    s16 stage;
    u8 padC;
    u8 next;
    u8 padE[0x60];
    s16 life;
    u8 pad70[0x470];
    Work_80110018 work;
} Actor_80110018;

/* Play mode: notes whether it sees the player, takes damage, runs the action and picks
 * the next one when it is done. With life gone it goes to action 0; in stage 0 it also
 * sets flag 0x606 once and releases its HUD panel. Counts the damage sum down by one. */
void Big_actor02_play(void *record) {
    extern void (*Big_actor02_act_tbl[])();
    Actor_80110018 *actor = record;
    Work_80110018 *work = &actor->work;

    if (((s32 (*)(void *, void *))Sight_probe_check)(work->sight, actor) != 0) {
        work->flags |= 0x20;
    } else {
        work->flags &= 0xFFDF;
    }
    if (work->flags & 2) {
        ((void (*)(void *))Big_actor02_damage_take)(actor);
    }
    Big_actor02_act_tbl[actor->routine](actor);
    if (work->flags & 1) {
        if (actor->life <= 0) {
            actor->routine = 0;
            if (*(s8 *)&Game_stage_no == 0 && !(work->flags & 0x40)) {
                work->flags |= 0x40;
                ((void (*)(s32))Sce_flag_on)(0x606);
                ((void (*)(void *))Hud_bar_free)(actor);
            }
        } else {
            switch (actor->routine) {
            case 2:
                actor->routine = 1;
                break;
            case 3:
                actor->routine = actor->next;
                break;
            case 0:
            case 4:
                actor->routine = 3;
                actor->next = 1;
                break;
            default:
                if (work->flags & 0x20) {
                    actor->routine = 1;
                } else {
                    actor->routine = 0;
                }
                break;
            }
        }
        actor->stage = 0;
        work->flags &= 0xFFFE;
    }
    if (work->rest != 0) {
        work->rest--;
    }
}

typedef struct { s16 x, y, z, pad; } Vec16_80107D04;

typedef struct {
    u16 flags;
    u8 pad2[6];
    u16 color;
    s16 wait;
    Vec16_80107D04 glow;
    s32 turn;
    u8 pad18[0xC];
    u8 sight[0x18];
    s16 rest;
} Work_80107D04;

typedef struct {
    u8 kind, group;
    u8 pad2[7];
    u8 routine, stage, step;
    u8 padC;
    u8 next;
    u8 padE[0x6E - 0xE];
    s16 life;
    u8 pad70[0x180 - 0x70];
    Vec16_80107D04 centre;
    u8 pad188[0x4E0 - 0x188];
    Work_80107D04 work;
} Actor_80107D04;

/* Mode 4, the one variant 0 is given: sight, damage and the current action, then the next action when it
 * is done (mostly action 8; after the hurt reaction with no life, action 5, which removes it). Counts its
 * two timers down, and draws the shadow and adds the hit sphere itself, although the entry does too. */
void Big_actor02_play_patrol(Actor_80107D04 *actor) {
    extern void (*Big_actor02_act_tbl[])();
    Work_80107D04 *work = &actor->work;

    if (((s32 (*)(void *, void *))Sight_probe_check)(work->sight, actor) != 0) {
        work->flags |= 0x20;
    } else {
        work->flags &= ~0x20;
    }
    if (work->flags & 2) {
        ((s32 (*)(void *))Big_actor02_damage_take)(actor);
    }
    Big_actor02_act_tbl[actor->routine](actor);
    if (work->flags & 1) {
        switch (actor->routine) {
        case 3:
        case 10:
            actor->routine = actor->next;
            break;
        case 4:
            if (actor->life > 0) {
                actor->routine = 8;
            } else {
                actor->routine = 5;
            }
            break;
        default:
            actor->routine = 8;
            break;
        }
        *(s16 *)&actor->stage = 0;
        work->flags &= ~1;
    }
    if (work->wait != 0) {
        work->wait--;
    }
    if (work->rest != 0) {
        work->rest--;
    }
    if (actor->kind & 2) {
        ((void (*)(void *, s32, s32, s32))Shadow_queue_obj)(actor, 0x100, 0x200, 0);
    }
    if ((actor->kind & 1) && (work->flags & 8)) {
        work->glow = actor->centre;
        ((void (*)(void *, s32, s32, s32, s32, void *, s32, s32, s32))Hit_sphere_add)(
            &work->glow, 0xD0, 0, 0x8000, actor->group, &work->turn,
            work->color | 0x4880000, 0x800000, 0);
    }
    work->turn = 0;
}

void Big_actor_free();

/* Remove mode: frees the big actor and the two shots its init routine attached. */
void Big_actor02_free(BIG_ACTOR02_WORK *actor) {
    Big_actor_free();
    Shot_free((void *)actor->state.first_arm);
    Shot_free((void *)actor->state.second_arm);
}

#include "stage_bits_state.h"

/* Action 0: waits with animation 0 until it sees the player or damage is in the hit word, then is done. */
void Big_actor02_act_wait(BIG_ACTOR02_WORK *actor) {
    BitsState *state = (BitsState *)(&actor->state.own_flags);

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 0;
        actor->state.attack_power = 0;
    case 1:
        if ((state->flags & 0x20) || (state->unk14 & 0xFFFFFF)) {
            state->flags |= 1;
        }
        break;
    }
}

extern s32 Vec_facing_check_fixed(void *, s32, s32, void *, s32, s32);
extern s32 Sound_call2(s32, void *);
#define ABS80107FAC(x) ((x) < 0 ? -(x) : (x))

/* Action 1: walks toward the player with animation 1, turning at most 0x20 a frame. Within about 900
 * units it goes to action 6, and after 0x50 frames to action 2 (by way of the turn, action 3, if the
 * player is not straight ahead). A wall or a floor step over 32 also sends it to the turn. */
void Big_actor02_act_chase(BIG_ACTOR02_WORK *actor) {
    BIG_ACTOR02_STATE *own = &actor->state;
    PLAYER_WORK *player = Player_work;
    s32 wall;
    s16 floor;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 1;
        actor->state.action_timer = 0x50;
        actor->state.attack_power = 0;
    case 1:
        if (actor->player_dist <= 0xC7FFF) {
            actor->anim_no = actor->playing_anim;
            if (Vec_facing_check_fixed(&actor->x_fixed, actor->heading, 0x80, &player->x_fixed, player->heading, 0x800)) {
                actor->act = 6;
            } else {
                actor->act = 3;
                actor->next_act = 6;
            }
            *(s16 *)&actor->step = 0;
            break;
        }
        if ((s16) --own->action_timer < 0) {
            if (Vec_facing_check_fixed(&actor->x_fixed, actor->heading, 0x80, &player->x_fixed, player->heading, 0x800)) {
                actor->act = 2;
            } else {
                actor->act = 3;
                actor->next_act = 2;
            }
            *(s16 *)&actor->step = 0;
            own->run_time = 0x3C;
        }
        actor->heading = ((u16)actor->heading + Vec_turn_step(&actor->x, &player->x, actor->heading, 0x20)) & 0xFFF;
        Obj_move_by_heading(actor, 0x100, 0, 0);
        wall = Obj_map_collide(actor);
        if ((actor->anim_frame & 3) == 0) {
            Sound_call2(0xC8, &actor->x);
        }
        floor = Obj_ground_height_get(actor);
        actor->y = floor;
        actor->y_fixed = floor << 0x10;
        if (ABS80107FAC(actor->y - actor->prev_y) > 0x20) {
            actor->act = 3;
            actor->next_act = 1;
            *(s16 *)&actor->step = 0;
            actor->anim_no = actor->playing_anim;
            *(EffectVecS *)&actor->x = *(EffectVecS *)&actor->prev_x;
            *(EffectVecL *)&actor->x_fixed = *(EffectVecL *)&actor->prev_x_fixed;
        } else if (wall & 0xF00) {
            actor->act = 3;
            actor->next_act = 1;
            *(s16 *)&actor->step = 0;
            actor->anim_no = actor->playing_anim;
        }
        break;
    }
}

/* Action 8: walks straight ahead with animation 1 and chooses what comes next: the player in the first box,
 * action 10; the player outside the second box, action 0; the player near, action 13; far with the rest
 * timer at 0, action 12. Leaving its own third box puts it back where it was and starts action 11. */
void Big_actor02_act_patrol(u8 *work) {
    extern u16 Player_pos_z;
    extern u8 Player_work[];
    extern s16 Big_actor02_act10_box_x, Big_actor02_act10_box_z, Big_actor02_act10_box_w, Big_actor02_act10_box_d;
    extern s16 Big_actor02_walk_box_x, Big_actor02_walk_box_z, Big_actor02_walk_box_w, Big_actor02_walk_box_d;
    extern s16 Big_actor02_player_box_x, Big_actor02_player_box_z, Big_actor02_player_box_w, Big_actor02_player_box_d;
    s32 Sound_call2(s32, void *);
    s32 Vec_facing_check_fixed(void *, s32, s32, void *, s32, s32);
    u8 *own = work + 0x4E0;
    u8 *player = Player_work;
    s32 dx;
    s32 dz;
    s32 floor;

    switch (((BIG_ACTOR02_WORK *)work)->step) {
    case 0:
        ((BIG_ACTOR02_WORK *)work)->step = 1;
        ((BIG_ACTOR02_WORK *)work)->anim_no = 1;
        ((BIG_ACTOR02_STATE *)own)->attack_power = 0;
    case 1:
        dx = ((PLAYER_WORK *)player)->x - Big_actor02_act10_box_x;
        dz = ((PLAYER_WORK *)player)->z - Big_actor02_act10_box_z;
        if ((u32)dx < (u32)Big_actor02_act10_box_w && (u32)dz < (u32)Big_actor02_act10_box_d) {
            ((BIG_ACTOR02_WORK *)work)->act = 0xA;
            ((BIG_ACTOR02_WORK *)work)->next_act = 9;
            *(s16 *)&((BIG_ACTOR02_WORK *)work)->step = 0;
            break;
        }
        dx = *(s16 *)&Player_pos - Big_actor02_player_box_x;
        dz = *(s16 *)&Player_pos_z - Big_actor02_player_box_z;
        if ((u32)Big_actor02_player_box_w < (u32)dx || (u32)Big_actor02_player_box_d < (u32)dz) {
            ((BIG_ACTOR02_WORK *)work)->act = 0;
            *(s16 *)&((BIG_ACTOR02_WORK *)work)->step = 0;
            ((BIG_ACTOR02_WORK *)work)->anim_no = ((BIG_ACTOR02_WORK *)work)->playing_anim;
            break;
        }
        if (((BIG_ACTOR02_WORK *)work)->player_dist <= 0xC7FFF) {
            ((BIG_ACTOR02_WORK *)work)->anim_no = ((BIG_ACTOR02_WORK *)work)->playing_anim;
            if (Vec_facing_check_fixed(&((BIG_ACTOR02_WORK *)work)->x_fixed, ((BIG_ACTOR02_WORK *)work)->heading, 0x80, player + 0x1C, ((PLAYER_WORK *)player)->heading, 0x800) == 0) {
                ((BIG_ACTOR02_WORK *)work)->act = 3;
                ((BIG_ACTOR02_WORK *)work)->next_act = 0xD;
                *(s16 *)&((BIG_ACTOR02_WORK *)work)->step = 0;
            } else {
                ((BIG_ACTOR02_WORK *)work)->act = 0xD;
                *(s16 *)&((BIG_ACTOR02_WORK *)work)->step = 0;
            }
            break;
        }
        if (((BIG_ACTOR02_STATE *)own)->rest_timer == 0 && ((BIG_ACTOR02_WORK *)work)->player_dist > 0x200000) {
            if (Vec_facing_check_fixed(&((BIG_ACTOR02_WORK *)work)->x_fixed, ((BIG_ACTOR02_WORK *)work)->heading, 0x400, player + 0x1C, ((PLAYER_WORK *)player)->heading, 0x800) == 0) {
                ((BIG_ACTOR02_WORK *)work)->act = 3;
                ((BIG_ACTOR02_WORK *)work)->next_act = 0xC;
                *(s16 *)&((BIG_ACTOR02_WORK *)work)->step = 0;
            } else {
                ((BIG_ACTOR02_WORK *)work)->act = 0xC;
                *(s16 *)&((BIG_ACTOR02_WORK *)work)->step = 0;
            }
            break;
        }
        Obj_move_by_heading(work, 0x100, 0, 0);
        Obj_map_collide(work);
        if (!(((BIG_ACTOR02_WORK *)work)->anim_frame & 3)) {
            Sound_call2(0xC8, &((BIG_ACTOR02_WORK *)work)->x);
        }
        floor = Obj_ground_height_get(work);
        *(u16 *)&((BIG_ACTOR02_WORK *)work)->y = floor;
        *(u32 *)&((BIG_ACTOR02_WORK *)work)->y_fixed = floor << 16;
        dx = ((BIG_ACTOR02_WORK *)work)->x - Big_actor02_walk_box_x;
        dz = ((BIG_ACTOR02_WORK *)work)->z - Big_actor02_walk_box_z;
        if ((u32)Big_actor02_walk_box_w < (u32)dx || (u32)Big_actor02_walk_box_d < (u32)dz) {
            *(HomeShortVec *)&((BIG_ACTOR02_WORK *)work)->x = *(HomeShortVec *)&((BIG_ACTOR02_WORK *)work)->prev_x;
            *(HomeLongVec *)&((BIG_ACTOR02_WORK *)work)->x_fixed = *(HomeLongVec *)&((BIG_ACTOR02_WORK *)work)->prev_x_fixed;
            ((BIG_ACTOR02_WORK *)work)->act = 0xB;
            *(s16 *)&((BIG_ACTOR02_WORK *)work)->step = 0;
        }
        break;
    }
}

#include "stage_burst_vec.h"
extern s16 Big_actor02_run_blast_dist_tbl[];
void Swing_Camera2(s32, s32, s32, void *);
s32 Vec_facing_away_check_fixed(void *, s32, s32, void *, s32, s32);

/* Action 2: runs straight ahead with animation 2. It is done when the time runs out, on hit bit
 * 0x2000000 or near the player. A floor step over 32, a wall or the player ending up behind it starts
 * the turn (action 3). Animation event 1, a footfall, makes three blast effects, jolts the camera and
 * sounds. */
void Big_actor02_act_run(BIG_ACTOR02_WORK *work) {
    BIG_ACTOR02_STATE *own = &work->state;
    PLAYER_WORK *player = Player_work;
    EFFECT80_WORK *effect;
    s32 wall;
    s32 height;
    s32 i;

    switch (work->step) {
    case 0:
        work->step = 1;
        work->anim_no = 2;
        work->state.attack_power = 0;
        work->state.action_timer = work->state.run_time;
    case 1:
        if (--own->action_timer < 0 || (own->hit_word & 0x2000000) || work->player_dist <= 0x47FFF) {
            own->own_flags |= 1;
            break;
        }
        Obj_move_by_heading(work, 0x200, 0, 0);
        wall = Obj_map_collide(work);
        work->y = height = Obj_ground_height_get(work);
        work->y_fixed = height << 16;
        height = work->y - work->prev_y;
        if (height >= 0 ? height > 0x20 : work->prev_y - work->y > 0x20) {
            work->act = 3;
            work->next_act = 2;
            *(s16 *)&work->step = 0;
            work->anim_no = work->playing_anim;
            *(BurstSVec *)&work->x = *(BurstSVec *)&work->prev_x;
            *(BurstVec *)&work->x_fixed = *(BurstVec *)&work->prev_x_fixed;
            own->run_time = (u16)own->action_timer;
        } else if (wall & 0xF00) {
            work->act = 3;
            work->next_act = 2;
            *(s16 *)&work->step = 0;
            work->anim_no = work->playing_anim;
            own->run_time = (u16)own->action_timer;
        } else if (Vec_facing_away_check_fixed(&player->x_fixed, player->heading, 0x800, &work->x_fixed, work->heading, 0x400)) {
            work->act = 3;
            work->next_act = 1;
            *(s16 *)&work->step = 0;
            work->anim_no = work->playing_anim;
            own->run_time = (u16)own->action_timer;
        } else if (work->anim_event == 1) {
            for (i = 0; i < 3; i++) {
                effect = Effect_alloc();
                if (effect != NULL) {
                    effect->flags = 5;
                    effect->kind = 0x80;
                    effect->variant = 0x42;
                    Obj_move_by_heading(work, Big_actor02_run_blast_dist_tbl[i], 0, 0);
                    *(BurstSVec *)&effect->pos_x = *(BurstSVec *)&work->x;
                    effect->pos_y = Obj_ground_height_get(work);
                    *(BurstSVec *)&work->x = *(BurstSVec *)&work->prev_x;
                    *(BurstVec *)&work->x_fixed = *(BurstVec *)&work->prev_x_fixed;
                }
            }
            Swing_Camera2(0x1E, 0x7D0, 0x1388, &work->x);
            Sound_call2(0xC2, &work->x);
        }
        break;
    }
}

typedef struct { s16 x, y, z, pad; } Vec16_801087D0;
typedef struct { s32 x, y, z, pad; } Vec32_801087D0;

/* One leg of the walk: how fast to turn while inside the box, and the box. */
typedef struct { s16 turn, pad, x, z, width, depth; } Leg_801087D0;

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer;
    u8 pad6[2];
    s16 pause;
    u8 padA[0x34];
    s16 leg;
    Leg_801087D0 *legs;
} Work_801087D0;

typedef struct {
    u8 pad0[0xA];
    u8 stage;
    u8 padB[9];
    Vec16_801087D0 pos;
    Vec32_801087D0 fixed;
    Vec16_801087D0 prevPos;
    Vec32_801087D0 prevFixed;
    u8 pad44[0x12];
    s16 angle;
    u8 pad58[0xA6 - 0x58];
    u8 events;
    u8 padA7[5];
    u8 action;
    u8 padAD[0x4E0 - 0xAD];
    Work_801087D0 work;
} Actor_801087D0;

typedef struct {
    u8 active, x1, kind, variant;
    u8 pad4[9];
    u8 group;
    u8 padE[0x2A];
    Vec16_801087D0 pos;
} Dust_801087D0;

#define actor ((Actor_801087D0 *)arg)
#define MOVE_801087D0 ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)
#define HIT_801087D0 ((s32 (*)(void *))Obj_map_collide)
#define GROUND_801087D0 ((s32 (*)(void *))Obj_ground_height_get)
#define DUST_801087D0 ((Dust_801087D0 *(*)(void))Effect_alloc)
#define SHAKE_801087D0 ((void (*)(s32, s32, s32, void *))Swing_Camera2)
#define SOUND_801087D0 ((void (*)(s32, void *))Sound_call2)

/* Action 9: runs a route of four boxes, picked by its heading; inside each it turns for 32 frames, then
 * runs on to the next. After the fourth it runs straight for 32 more frames and reports done, open to
 * the stagger. Animation event 1 makes three blast effects, a camera jolt and a sound. */
void Big_actor02_act_run_route(void *arg) {
    extern Leg_801087D0 Big_actor02_route0_tbl[], Big_actor02_route1_tbl[];
    extern s16 Big_actor02_route_blast_dist_tbl[];
    Work_801087D0 *work = &actor->work;
    Dust_801087D0 *effect;
    u32 x, z;
    s32 i;

    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 2;
        work->timer = 0x20;
        work->pause = 0;
        work->leg = 0;
        work->flags &= ~4;
        if (actor->angle > 0x800) {
            work->legs = Big_actor02_route0_tbl;
        } else {
            work->legs = Big_actor02_route1_tbl;
        }
    case 1:
        x = actor->pos.x - work->legs[work->leg].x;
        z = actor->pos.z - work->legs[work->leg].z;
        if (x < work->legs[work->leg].width && z < work->legs[work->leg].depth) {
            if (--work->timer < 0) {
                work->timer = 0x20;
                if (++work->leg >= 4) {
                    actor->stage = 2;
                    actor->action = 2;
                    work->timer = 0x20;
                    goto leave;
                }
            } else {
                actor->action = 3;
                actor->angle = (actor->angle + work->legs[work->leg].turn) & 0xFFF;
                break;
            }
        } else {
            actor->action = 2;
            MOVE_801087D0(actor, 0x200, 0, 0);
            HIT_801087D0(actor);
            actor->fixed.y = (actor->pos.y = GROUND_801087D0(actor)) << 16;
        }
        if (actor->events & 1) {
            for (i = 0; i < 3; i++) {
                effect = DUST_801087D0();
                if (effect != NULL) {
                    effect->active = 5;
                    effect->kind = 0x80;
                    effect->variant = 0x42;
                    effect->group = 2;
                    MOVE_801087D0(actor, Big_actor02_route_blast_dist_tbl[i], 0, 0);
                    effect->pos = actor->pos;
                    effect->pos.y = GROUND_801087D0(actor);
                    actor->pos = actor->prevPos;
                    actor->fixed = actor->prevFixed;
                }
            }
            SHAKE_801087D0(0x1E, 0x7D0, 0x1388, &actor->pos);
            SOUND_801087D0(0xC2, &actor->pos);
        }
        break;
    case 2:
    leave:
        MOVE_801087D0(actor, 0x200, 0, 0);
        HIT_801087D0(actor);
        actor->fixed.y = (actor->pos.y = GROUND_801087D0(actor)) << 16;
        if (actor->events & 1) {
            for (i = 0; i < 3; i++) {
                effect = DUST_801087D0();
                if (effect != NULL) {
                    effect->active = 5;
                    effect->kind = 0x80;
                    effect->variant = 0x42;
                    effect->group = 2;
                    MOVE_801087D0(actor, Big_actor02_route_blast_dist_tbl[i], 0, 0);
                    effect->pos = actor->pos;
                    actor->pos = actor->prevPos;
                    actor->fixed = actor->prevFixed;
                }
            }
            SHAKE_801087D0(0x1E, 0x7D0, 0x1388, &actor->pos);
            SOUND_801087D0(0xC2, &actor->pos);
        }
        if (--work->timer < 0) {
            work->flags |= 5;
        }
        break;
    }
}
#undef actor
#undef MOVE_801087D0
#undef HIT_801087D0
#undef GROUND_801087D0
#undef DUST_801087D0
#undef SHAKE_801087D0
#undef SOUND_801087D0

/* Turns toward the player with animation 3. After 12 frames it reports the action
 * done. The turn rate is a twelfth of the gap at the start of the action. */
void Big_actor02_act_turn(BIG_ACTOR02_WORK *actor) {
    W3Timer *timer = (W3Timer *)(&actor->state.own_flags);
    PLAYER_WORK *player = Player_work;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 3;
        {
            s16 turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->x, &player->x, actor->heading, 0x800) / 12;

            timer->time = 0xC;
            timer->step = 0;
            actor->turn_rate = __builtin_abs(turn);
        }
    case 1:
        if (--timer->time <= 0) {
            timer->flags |= 1;
        }
        actor->heading = ((u16)actor->heading +
            ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->x, &player->x, actor->heading, actor->turn_rate)) & 0xFFF;
        if (actor->anim_frame & 1) {
            Sound_call2(0xC8, &actor->x);
        }
        break;
    }
}

#include "stage_w4_turn_rect.h"
extern TurnRect Big_actor02_turn_rect0;
extern TurnRect Big_actor02_turn_rect1;

/* Picks one of two fixed spots by its heading and whether the player is in front of it
 * (within a quarter turn either side; the player's own heading makes no difference,
 * because that window is a full turn). Turns toward the spot for 12 frames, then snaps
 * to heading 0x400 or 0xC00 and reports the action done. It only turns; it does not move. */
void Big_actor02_act_turn_to_spot(BIG_ACTOR02_WORK *work) {
    BIG_ACTOR02_STATE *own = &work->state;
    PLAYER_WORK *player = Player_work;
    TurnPos spot;

    switch (work->step) {
    case 0:
        work->step = 1;
        work->anim_no = 3;
        if (work->heading > 0x800) {
            if (Vec_facing_check_fixed(&work->x_fixed, work->heading, 0x400, &player->x_fixed, Player_heading, 0x800) == 0) {
                spot.y = 0;
                spot.x = Big_actor02_turn_rect1.x + (Big_actor02_turn_rect1.w >> 1);
                spot.z = Big_actor02_turn_rect1.z + (Big_actor02_turn_rect1.d >> 1);
            } else {
                spot.y = 0;
                spot.x = Big_actor02_turn_rect0.x + (Big_actor02_turn_rect0.w >> 1);
                spot.z = Big_actor02_turn_rect0.z + (Big_actor02_turn_rect0.d >> 1);
            }
        } else {
            if (Vec_facing_check_fixed(&work->x_fixed, work->heading, 0x400, &player->x_fixed, Player_heading, 0x800) != 0) {
                spot.y = 0;
                spot.x = Big_actor02_turn_rect1.x + (Big_actor02_turn_rect1.w >> 1);
                spot.z = Big_actor02_turn_rect1.z + (Big_actor02_turn_rect1.d >> 1);
            } else {
                spot.y = 0;
                spot.x = Big_actor02_turn_rect0.x + (Big_actor02_turn_rect0.w >> 1);
                spot.z = Big_actor02_turn_rect0.z + (Big_actor02_turn_rect0.d >> 1);
            }
        }
        work->turn_rate = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&work->x, &spot, work->heading, 0x800) / 12;
        own->action_timer = 0xC;
        own->attack_power = 0;
    case 1:
        work->heading = ((u16)work->heading + (u16)work->turn_rate) & 0xFFF;
        if (work->anim_frame & 1) {
            Sound_call2(0xC8, &work->x);
        }
        if (--own->action_timer <= 0) {
            if (work->heading > 0x800) {
                work->heading = 0xC00;
            } else {
                work->heading = 0x400;
            }
            own->own_flags |= 1;
        }
        break;
    }
}

/* Action 11: turns 0x80 a frame for 16 frames with animation 3, which is half a turn, then is done. */
void Big_actor02_act_turn_around(BIG_ACTOR02_WORK *actor) {
    BIG_ACTOR02_STATE *own = &actor->state;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 3;
        actor->state.action_timer = 0x10;
        actor->state.attack_power = 0;
    case 1:
        actor->heading = ((u16)actor->heading + 0x80) & 0xFFF;
        if (actor->anim_frame & 1) {
            Sound_call2(0xC8, &actor->x);
        }
        if (--own->action_timer <= 0) {
            own->own_flags |= 1;
        }
        break;
    }
}

/* Action 4, the hurt reaction: animation 4 for 28 frames, then done and open to the stagger again. It
 * sets its forward speed to 0 first, so it moves only if something else sets it; a floor step over 32
 * puts it back. */
void Big_actor02_act_hurt(BIG_ACTOR02_WORK *actor) {
    u16 *own = (u16 *)(&actor->state.own_flags);
    s32 floor;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 4;
        actor->speed_x = 0;
        own[2] = 0x1C;
        own[4] = 0;
        own[0] &= ~4;
        /* fall through */
    case 1:
        if ((s16)--own[2] <= 0) {
            own[0] |= 5;
        }
        Obj_move_by_heading(actor, actor->speed_x << 3, 0, 0);
        Obj_map_collide(actor);
        floor = Obj_ground_height_get(actor);
        actor->y = floor;
        actor->y_fixed = floor << 16;
        if (((actor->y - actor->prev_y < 0)
                 ? actor->prev_y - actor->y
                 : actor->y - actor->prev_y) > 0x20) {
            *(ActorVector *)&actor->x = *(ActorVector *)&actor->prev_x;
            *(ActorFixed *)&actor->x_fixed = *(ActorFixed *)&actor->prev_x_fixed;
        }
        break;
    }
}

RODATA_FILE(04);
void Shot_free(void *);
void Hud_bar_free();

typedef struct { s16 x, y, z, pad; } Vec16_80111650;
typedef struct { s32 x, y, z, pad; } Vec32_80111650;
typedef struct { u8 b0, b1, b2; s8 shown; } Slot_80111650;

typedef struct {
    u8 pad0[9];
    u8 routine;
    s16 stage;
    u8 padC[2];
    u8 state;
} Part_80111650;

typedef struct {
    u8 kind;
    u8 pad1;
    u8 life;
    u8 size;
    u8 pad4[0x34];
    Vec16_80111650 pos;
} Effect_80111650;

typedef struct {
    u8 pad0[4];
    s16 timer;
    u8 pad6[0x34 - 6];
    Part_80111650 *left;
    Part_80111650 *right;
} Work_80111650;

typedef struct {
    u8 flags;
    u8 pad1[2];
    u8 slot;
    u8 pad4[6];
    u8 stage;
    u8 count;
    u8 padC[8];
    Vec16_80111650 pos;
    Vec32_80111650 fixed;
    u8 pad2C[0x44 - 0x2C];
    Vec16_80111650 speed;
    Vec16_80111650 accel;
    Vec16_80111650 rot;
    u8 pad5C[0xAC - 0x5C];
    u8 action;
    u8 prevAction;
    u8 padAE[0xF8 - 0xAE];
    Slot_80111650 slots[12];
    u8 pad128[0x180 - 0x128];
    Vec16_80111650 joints[12];
    u8 pad1E0[0x4E0 - 0x1E0];
    Work_80111650 work;
} Actor_80111650;

#define actor ((Actor_80111650 *)arg)
/* Action 5, death: blast effects go off at joints for 18 frames, parts 6 to 11 are hidden and it falls to
 * the floor. There it sends each arm still present to the arm's action 1 or 2, sets off six more blasts
 * and hides parts 0 to 5. Once both arms are gone it releases the HUD panel, frees itself and the arms
 * and throws out its pickups. */
void Big_actor02_act_die(void *arg) {
    extern u16 Big_actor02_die_blast_angle_tbl[];
    Work_80111650 *work = &actor->work;
    Actor_80111650 *player = (Actor_80111650 *)&Player_work;
    Effect_80111650 *effect;
    Vec16_80111650 pos;
    Vec32_80111650 fixed;
    s16 i;

    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->count = 0;
        work->timer = 0x12;
    case 1:
        if (--work->timer < 0) {
            actor->stage = 2;
            actor->action = 4;
            actor->prevAction = 0xFF;
            work->timer = 4;
        } else {
            if (!(work->timer & 3)) {
                effect = ((void *(*)(void))Effect_alloc)();
                if (effect != NULL) {
                    effect->kind = 5;
                    effect->life = 0x80;
                    effect->size = 0x40;
                    pos = actor->pos;
                    fixed = actor->fixed;
                    actor->rot.y = (actor->rot.y + Big_actor02_die_blast_angle_tbl[actor->count]) & 0xFFF;
                    actor->pos = actor->joints[actor->count];
                    ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0xB40, 0, 0);
                    effect->pos = actor->pos;
                    actor->pos = pos;
                    actor->fixed = fixed;
                    actor->rot.y = (actor->rot.y - Big_actor02_die_blast_angle_tbl[actor->count]) & 0xFFF;
                }
                actor->count++;
            }
            break;
        }
    case 2:
        if (--work->timer >= 0) {
            break;
        }
        actor->stage = 3;
        actor->speed.y = 0;
        actor->accel.y = 4;
        for (i = 6; i < 12; i++) {
            actor->slots[i].shown = -1;
        }
    case 3:
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0, actor->speed.y * 16, 0);
        actor->speed.y += actor->accel.y;
        actor->pos.y -= 0x46;
        actor->fixed.y = actor->pos.y << 16;
        if (((s32 (*)(void *))Obj_map_collide)(actor) & 0x1000) {
            actor->flags &= 0xFD;
            i = ((s32 (*)(void *, s32, s32, void *, s32, s32))Vec_facing_away_check_fixed)(
                &player->fixed, player->rot.y, 0x800, &actor->fixed, actor->rot.y, 0x400);
            {
                Part_80111650 *part = work->left;

                if (!(part->state & 1)) {
                    if (!(part->state & 0x10) && i == 0) {
                        part->routine = 1;
                    } else {
                        part->routine = 2;
                    }
                }
            }
            {
                Part_80111650 *part = work->right;

                if (!(part->state & 1)) {
                    if (!(part->state & 0x10) && i == 0) {
                        part->routine = 1;
                    } else {
                        part->routine = 2;
                    }
                }
            }
            work->left->stage = 0;
            work->right->stage = 0;
            for (i = 0; i < 6; i++) {
                effect = ((void *(*)(void))Effect_alloc)();
                if (effect == NULL) {
                    break;
                }
                effect->kind = 5;
                effect->life = 0x80;
                effect->size = 0x40;
                effect->pos = actor->joints[i];
                actor->slots[i].shown = -1;
            }
            actor->stage = 4;
        }
        actor->pos.y += 0x46;
        actor->fixed.y = actor->pos.y << 16;
        break;
    case 4:
        if ((work->left->state & 1) && (work->right->state & 1)) {
            ((void (*)(void *))Hud_bar_free)(actor);
            ((void (*)(void *))Big_actor_free)(actor);
            ((void (*)(void *))Shot_free)(work->left);
            ((void (*)(void *))Shot_free)(work->right);
            ((void (*)(void *, void *, s32))Obj_drops_row_spawn)(actor, actor->joints, actor->slot);
        }
        break;
    }
}
#undef actor

typedef struct { s16 x, y, z, pad; } Vec_80109638;
typedef struct { s32 x, y, z, pad; } Fixed_80109638;
typedef struct {
    u8 pad00[9];
    u8 routine;
    u8 step;
    u8 pad0B[9];
    Vec_80109638 pos;
    Fixed_80109638 fixed;
    Vec_80109638 prevPos;
    Fixed_80109638 prevFixed;
    u8 pad44[0x68];
    u8 action;
} Actor_80109638;
typedef struct {
    u8 state;
    u8 pad01;
    u8 kind;
    u8 type;
    u8 pad04[0x34];
    Vec_80109638 pos;
} Effect_80109638;
typedef struct {
    u16 flags;
    u8 pad02[2];
    s16 timer;
    u8 pad06[2];
    s16 count;
    u8 pad0A[0x2A];
    u8 *left;
    u8 *right;
} Work_80109638;

/* Action 6, the slam: winds up (animation 0xB), puts both arms into their action 3, strikes (0xC), and
 * near the end of the strike makes three blast effects ahead with a camera jolt and a sound, then
 * recovers (0xD) and is done. */
void Big_actor02_act_slam(BIG_ACTOR02_WORK *arg) {
    extern s16 Big_actor02_slam_blast_dist_tbl[];
    Actor_80109638 *actor = arg;
    Work_80109638 *work = (Work_80109638 *)(&arg->state.own_flags);
    Effect_80109638 *effect;
    s32 i;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->action = 0xB;
        work->timer = 0xD;
        work->count = 0;
        ((void (*)(s32, void *))Sound_call2)(0xBF, &actor->pos);
    case 1:
        if (--work->timer >= 0) {
            break;
        }
        actor->step = 2;
        work->timer = 0xA;
        work->left[9] = 3;
        work->right[9] = 3;
        (*(s16 *)&((SHOT0A_WORK *)work->left)->step) = 0;
        (*(s16 *)&((SHOT0A_WORK *)work->right)->step) = 0;
    case 2:
        if (--work->timer >= 0) {
            break;
        }
        actor->step = 3;
        actor->action++;
        work->timer = 0x14;
        ((void (*)(s32, void *))Sound_call2)(0xC0, &actor->pos);
    case 3:
        if (--work->timer < 0) {
            actor->step = 4;
            work->timer = 0xA;
        } else {
            if (work->timer == 3) {
                for (i = 0; i < 3; i++) {
                    effect = ((void *(*)())Effect_alloc)();
                    if (effect != NULL) {
                        effect->state = 5;
                        effect->kind = 0x80;
                        effect->type = 0x42;
                        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, Big_actor02_slam_blast_dist_tbl[i], 0, 0);
                        effect->pos = actor->pos;
                        actor->pos = actor->prevPos;
                        actor->fixed = actor->prevFixed;
                    }
                }
                ((void (*)(s32, s32, s32, void *))Swing_Camera2)(0x1E, 0x7D0, 0x1388, &actor->pos);
                ((void (*)(s32, void *))Sound_call2)(0xC1, &actor->pos);
            }
            break;
        }
    case 4:
        if (--work->timer >= 0) {
            break;
        }
        actor->step = 5;
        actor->action++;
        work->timer = 0xF;
    case 5:
        if (--work->timer < 0) {
            work->flags |= 1;
        }
        break;
    }
}

typedef struct {
    s16 x, y, z, w;
} Vec_801098F0;

typedef struct {
    s32 v[4];
} Quad_801098F0;

typedef struct {
    u8 kind;
    u8 pad1;
    u8 size;
    u8 look;
    u8 pad4[5];
    u8 routine;
    s16 stage;
    u8 padC;
    u8 variant;
    u8 padE[0x38 - 0xE];
    Vec_801098F0 pos;
} Object_801098F0;

typedef struct {
    u8 pad0[4];
    s16 timer;
    u8 pad6[2];
    s16 count;
    u8 padA[0x34 - 0xA];
    Object_801098F0 *left;
    Object_801098F0 *right;
} Work_801098F0;

typedef struct {
    u8 pad0[9];
    u8 routine;
    u8 step;
    u8 stage;
    u8 padC;
    u8 variant;
    u8 padE[6];
    Vec_801098F0 pos;
    Quad_801098F0 turn;
    Vec_801098F0 homePos;
    Quad_801098F0 homeTurn;
    u8 pad44[0x80 - 0x44];
    u32 distance;
    u8 pad84[0xAC - 0x84];
    u8 action;
    u8 nextAction;
    u8 padAE[0x4E0 - 0xAE];
    Work_801098F0 work;
} Actor_801098F0;

/* Action 13: the slam of action 6 as used by mode 4, with effect byte 0xD set to 2 on the blasts. It
 * picks the next action itself: with the player within about 900 units it turns and slams again, else it
 * goes to action 10 and then action 8. */
void Big_actor02_act_slam_patrol(Actor_801098F0 *actor) {
    extern s16 Big_actor02_slam_patrol_blast_dist_tbl[];
    Work_801098F0 *work = &actor->work;
    Object_801098F0 *effect;
    s32 i;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->action = 0xB;
        work->timer = 0xD;
        work->count = 0;
        ((void (*)(s32, void *))Sound_call2)(0xBF, &actor->pos);
    case 1:
        if (--work->timer >= 0) {
            break;
        }
        actor->step = 2;
        work->timer = 0xA;
        work->left->routine = 3;
        work->right->routine = 3;
        work->left->stage = 0;
        work->right->stage = 0;
    case 2:
        if (--work->timer >= 0) {
            break;
        }
        actor->step = 3;
        actor->action++;
        work->timer = 0x14;
        ((void (*)(s32, void *))Sound_call2)(0xC0, &actor->pos);
    case 3:
        if (--work->timer < 0) {
            actor->step = 4;
            work->timer = 0xA;
        } else {
            if (work->timer == 3) {
                for (i = 0; i < 3; i++) {
                    effect = ((void *(*)(void))Effect_alloc)();
                    if (effect != 0) {
                        effect->kind = 5;
                        effect->size = 0x80;
                        effect->look = 0x42;
                        effect->variant = 2;
                        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, Big_actor02_slam_patrol_blast_dist_tbl[i], 0, 0);
                        effect->pos = actor->pos;
                        actor->pos = actor->homePos;
                        actor->turn = actor->homeTurn;
                    }
                }
                ((void (*)(s32, s32, s32, void *))Swing_Camera2)(0x1E, 0x7D0, 0x1388, &actor->pos);
                ((void (*)(s32, void *))Sound_call2)(0xC1, &actor->pos);
            }
            break;
        }
    case 4:
        if (--work->timer >= 0) {
            break;
        }
        actor->step = 5;
        actor->action++;
        work->timer = 0xF;
    case 5:
        if (--work->timer < 0) {
            if (actor->distance < 0xC8000) {
                actor->routine = 3;
                actor->variant = 0xD;
                *(s16 *)&actor->step = 0;
                actor->action = actor->nextAction;
            } else {
                actor->routine = 0xA;
                actor->variant = 8;
                *(s16 *)&actor->step = 0;
                actor->action = actor->nextAction;
            }
        }
        break;
    }
}

typedef struct {
    u8 pad0[9];
    u8 state;
    s16 step;
    u8 padC[2];
    s8 flags;
} Leg_80109BD8;

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer;
    s16 rest;
    s16 count;
    u8 padA[0x34 - 0xA];
    Leg_80109BD8 *left;
    Leg_80109BD8 *right;
} Work_80109BD8;

typedef struct {
    u8 pad0[9];
    u8 routine;
    u8 stage;
    u8 step;
    u8 padC;
    u8 kind;
    u8 padE[6];
    s16 pos[4];
    s32 fixed[4];
    u8 pad2C[0x56 - 0x2C];
    s16 angle;
    u8 pad58[0xAC - 0x58];
    u8 action;
    u8 padAD[0x4E0 - 0xAD];
    Work_80109BD8 work;
} Actor_80109BD8;

/* Action 7: aims (animation 6) and, if the player stays in front, sends both arms still present into
 * their action 4, which fires them off. It waits for each arm to stop and then to come home (telling
 * them to return), and picks run or turn by whether the player is still in front. */
void Big_actor02_act_shoot(void *arg) {
    Actor_80109BD8 *actor = arg;
    Work_80109BD8 *work = &actor->work;
    Actor_80109BD8 *player = (Actor_80109BD8 *)&Player_work;

    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 6;
        work->timer = 0x32;
        work->count = 0;
        work->flags &= ~4;
        ((void (*)(s32, void *))Sound_call2)(0xC3, actor->pos);
    case 1:
        if (--work->timer < 0) {
            actor->stage = 2;
            actor->action++;
            work->timer = 0x14;
        } else {
            if (((s32 (*)(void *, s32, s32, void *, s32, s32))Vec_facing_check_fixed)(actor->fixed, actor->angle, 0x100, player->fixed, player->angle, 0x800) == 0) {
                actor->stage = 4;
                actor->action = 9;
                work->timer = 0xB;
            } else if (work->timer == 8) {
                if ((work->left->flags & 1) == 0) {
                    work->left->state = 4;
                }
                if ((work->right->flags & 1) == 0) {
                    work->right->state = 4;
                }
                work->left->step = 0;
                work->right->step = 0;
                ((void (*)(s32, void *))Sound_call2)(0xC4, actor->pos);
            }
            break;
        }
    case 2:
        if (work->timer == 0 && (work->left->flags & 5) && (work->right->flags & 5)) {
            actor->stage = 3;
            actor->action++;
            work->timer = 0xA;
            work->left->flags &= ~4;
            work->right->flags &= ~4;
        } else {
            if (work->timer != 0) {
                work->timer--;
            }
            break;
        }
    case 3:
        if (work->timer == 0 && (work->left->flags & 3) && (work->right->flags & 3)) {
            actor->stage = 4;
            actor->action++;
            work->timer = 0xB;
            work->left->flags &= ~2;
            work->right->flags &= ~2;
        } else {
            if (work->timer != 0) {
                work->timer--;
            } else {
                work->left->flags |= 8;
                work->right->flags |= 8;
            }
            break;
        }
    case 4:
        if (--work->timer < 0) {
            if (((s32 (*)(void *, s32, s32, void *, s32, s32))Vec_facing_check_fixed)(actor->fixed, actor->angle, 0x80, player->fixed, player->angle, 0x800) != 0) {
                actor->routine = 2;
            } else {
                actor->routine = 3;
                actor->kind = 2;
            }
            *(s16 *)&actor->stage = 0;
            work->rest = 0x3C;
            work->flags |= 4;
        }
        break;
    }
}

typedef struct { s16 x, y, z, pad; } Vec16_80109F6C;
typedef struct { s32 x, y, z, pad; } Vec32_80109F6C;

typedef struct {
    u8 pad0[9];
    u8 routine;
    s16 stage;
    u8 padC[2];
    s8 flags;
} Arm_80109F6C;

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer, rest, step;
    u8 padA[0x2A];
    Arm_80109F6C *left, *right;
    s16 delay;
} Work_80109F6C;

typedef struct {
    u8 pad0[9];
    u8 routine, stage, step;
    u8 padC;
    u8 next;
    u8 padE[6];
    Vec16_80109F6C pos;
    Vec32_80109F6C fixed;
    u8 pad2C[0x2A];
    s16 angle;
    u8 pad58[0x54];
    u8 action;
    u8 padAD[0x4E0 - 0xAD];
    Work_80109F6C work;
} Actor_80109F6C;

/* Action 12: the arm shot of action 7 as used by mode 4. It waits for both arms in the same way, then
 * goes to action 10 with action 8 to follow, and starts the rest timer that holds off the next shot. */
void Big_actor02_act_shoot_patrol(void *arg) {
    Actor_80109F6C *actor = arg;
    Work_80109F6C *work = &actor->work;
    Actor_80109F6C *player = (Actor_80109F6C *)&Player_work;

    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 6;
        work->timer = 0x32;
        work->step = 0;
        work->flags &= ~4;
        ((void (*)(s32, void *))Sound_call2)(0xC3, &actor->pos);
    case 1:
        if (--work->timer < 0) {
            actor->stage = 2;
            actor->action++;
            work->timer = 0x14;
        } else {
            if (((s32 (*)(void *, s32, s32, void *, s32, s32))Vec_facing_check_fixed)(&actor->fixed, actor->angle, 0x100, &player->fixed, player->angle, 0x800) == 0) {
                actor->stage = 4;
                actor->action = 9;
                work->timer = 0xB;
            } else if (work->timer == 8) {
                if (!(work->left->flags & 1)) {
                    work->left->routine = 4;
                }
                if (!(work->right->flags & 1)) {
                    work->right->routine = 4;
                }
                work->left->stage = 0;
                work->right->stage = 0;
                ((void (*)(s32, void *))Sound_call2)(0xC4, &actor->pos);
            }
            break;
        }
    case 2:
        if (work->timer == 0 && (work->left->flags & 5) && (work->right->flags & 5)) {
            actor->stage = 3;
            actor->action++;
            work->timer = 0xA;
            work->left->flags &= ~4;
            work->right->flags &= ~4;
        } else {
            if (work->timer != 0) {
                work->timer--;
            }
            break;
        }
    case 3:
        if (work->timer == 0 && (work->left->flags & 3) && (work->right->flags & 3)) {
            actor->stage = 4;
            actor->action++;
            work->timer = 0xB;
            work->left->flags &= ~2;
            work->right->flags &= ~2;
        } else {
            if (work->timer != 0) {
                work->timer--;
            } else {
                work->left->flags |= 8;
                work->right->flags |= 8;
            }
            break;
        }
    case 4:
        if (--work->timer < 0) {
            actor->routine = 0xA;
            *(s16 *)&actor->stage = 0;
            actor->next = 8;
            work->rest = 0x3C;
            work->delay = 0x78;
            work->flags |= 4;
        }
        break;
    }
}

#include "stage_trigger_box.h"

extern TriggerBox Big_actor02_wait_box0;
extern TriggerBox Big_actor02_wait_box1;

/* Action 14: stands until the player enters one of two boxes, then joins action 9 at its step 1, part way
 * along the route: leg 3 of the first route facing 0, or (moved 0x200 in z) leg 1 of the second facing
 * 0x800. */
void Big_actor02_act_wait_box(BIG_ACTOR02_WORK *actor) {
    BIG_ACTOR02_STATE *own = &actor->state;
    PLAYER_WORK *player = Player_work;
    u32 dx;
    u32 dz;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 0;
        actor->state.attack_power = 0;
    case 1:
        dx = player->x - Big_actor02_wait_box0.x;
        dz = player->z - Big_actor02_wait_box0.z;
        if (dx < Big_actor02_wait_box0.width && dz < Big_actor02_wait_box0.depth) {
            actor->act = 9;
            actor->step = 1;
            actor->anim_no = 2;
            own->action_timer = 0x20;
            own->own_flags &= 0xFFFB;
            actor->heading = 0;
            own->route_leg = 3;
            own->route = (u8 *)&Big_actor02_wait_box0 - 0x70;
        } else {
            dx = player->x - Big_actor02_wait_box1.x;
            dz = player->z - Big_actor02_wait_box1.z;
            if (dx < Big_actor02_wait_box1.width && dz < Big_actor02_wait_box1.depth) {
                actor->act = 9;
                actor->step = 1;
                actor->anim_no = 2;
                actor->z += 0x200;
                actor->z_fixed = actor->z << 16;
                own->action_timer = 0x20;
                own->own_flags &= 0xFFFB;
                actor->heading = 0x800;
                own->route_leg = 1;
                own->route = (u8 *)&Big_actor02_wait_box1 - 0x4C;
            }
        }
        break;
    }
}

s32 Pl_invincible_on();

/* Takes the hit left in the hit word: only hits with bit 0x08000000 or 0x10000000 cost
 * life and flash it, others only sound. At no life outside stage 0 it stops taking
 * damage and goes to action 4. In stage 0 it stops taking damage only if the player is
 * alive, and is otherwise left with 1 life. While its own flag 4 is set, one big hit or
 * enough summed damage sends it to action 4 too. Always returns 1. */
s32 Big_actor02_damage_take(BIG_ACTOR02_WORK *actor) {
    BIG_ACTOR02_STATE *own = &actor->state;
    s32 damage = actor->state.hit_word & 0xFFFFFF;
    s32 stagger_limit;

    if (damage != 0) {
        if (actor->state.hit_word & 0x18000000) {
            actor->life_before = (u16)actor->life;
            actor->life -= damage;
            if (actor->life <= 0) {
                ;
                if (*(s8 *)&Game_stage_no != 0) {
                    actor->life = 0;
                    actor->state.own_flags = (actor->state.own_flags & 0xFFFD) | 4;
                    damage = Big_actor_param_tbl[actor->kind][actor->variant * 16 + 9];
                    actor->act = 4;
                    *(s16 *)&actor->step = 0;
                } else if (Pl_invincible_on()) {
                    actor->life = 0;
                    actor->state.own_flags &= 0xFFFD;
                } else {
                    actor->life = 1;
                }
            }
            if (own->own_flags & 4) {
                own->damage_sum = own->damage_sum + (damage < 10 ? 10 : damage);
                stagger_limit = Big_actor_param_tbl[actor->kind][actor->variant * 16 + 9] * 4;
                if (damage >= stagger_limit || own->damage_sum >= stagger_limit) {
                    Sound_call2(0xA2, &actor->x);
                    actor->act = 4;
                    *(s16 *)&actor->step = 0;
                    own->damage_sum = 0;
                } else {
                    Sound_call2(0xA0, &actor->x);
                }
            } else {
                stagger_limit = Big_actor_param_tbl[actor->kind][actor->variant * 16 + 9] * 4;
                if (damage >= stagger_limit || own->damage_sum >= stagger_limit) {
                    Sound_call2(0xA2, &actor->x);
                } else {
                    Sound_call2(0xA0, &actor->x);
                }
            }
            actor->color = 0x7FFF;
            (own->first_arm)[0xE] |= 0x20;
            (own->second_arm)[0xE] |= 0x20;
        } else {
            Sound_call2(0xA3, &actor->x);
        }
    }
    return 1;
}

void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
extern void (*Shot06_mode_tbl[])(UpdateActor *);
/* Entry of shot kind 0x06: runs the mode (byte 8). With bit 0 of the variant clear it also steps a
 * six-frame count, adds a hit sphere (another target mask once byte 0xA is set) and queues the test
 * against solid objects. Always queues a shadow. */
void Shot06_main(UpdateActor *shot) {
    u16 spherePos[4];

    Shot06_mode_tbl[shot->routine](shot);
    if (!(shot->pad3[0] & 1)) {
        shot->padE[1]++;
    }
    if ((s8) shot->padE[1] == 6) {
        shot->padE[1] = 0;
    }
    spherePos[0] = *(u16 *)&((SHOT06_WORK *)shot)->sprite_x;
    spherePos[1] = *(u16 *)&((SHOT06_WORK *)shot)->sprite_y;
    spherePos[2] = *(u16 *)&((SHOT06_WORK *)shot)->sprite_z;
    if (!(shot->pad3[0] & 1)) {
        if (shot->padA[0] != 0) {
            Hit_sphere_add(spherePos, 0x20, 0, 0x4000, shot->x1, (s32 *) ((u8 *) shot + 0x9C), 0x08000000, 0, 0x80);
        } else {
            Hit_sphere_add(spherePos, 0x20, 0, 0x8000, shot->x1, (s32 *) ((u8 *) shot + 0x9C), 0x08000000, 0, 0x80);
        }
        Obj_mover_add(shot);
    }
    Shadow_queue_obj(shot, 0x3C, 0x200, 0);
}

extern TextureOffset Shot06_uv_tbl[], Shot06_alt_uv_tbl[];
s32 rsin(s32);
s32 rcos(s32);
void Vec_fixed_to_short(void *, void *);
s16 Shot06_map_step(ThrownObject *);

/* Mode 0: turns the launch speed (0x9C) along the heading at 0x64, and the lift (0xA0), into
   a velocity with gravity 0x200, sets up the picture and tests the map once. The two words are
   reused afterwards (0x9C takes the hit result). If it is already at rest it writes mode 3,
   which the increment at the end turns into 4. */
void Shot06_init(ThrownObject *object) {
    s32 unused[4]; /* Never used, but the original stack frame has room for it. */

    object->xB = 0;
    object->step = 0;
    object->flight_time = 0;
    object->xE = 0;
    object->frame = 0;
    object->solid_touch = 0;
    object->speedX = (u32)(-rsin(object->angle) * object->launchSpeed) >> 4;
    object->speedY = -object->launchLift << 8;
    object->speedZ = (u32)(-rcos(object->angle) * object->launchSpeed) >> 4;
    object->accelX = 0;
    object->accelY = 0x200;
    object->accelZ = 0;
    object->launchSpeed = 0;
    object->texture = 0x3D48000E;
    object->color = 0x2C808080;
    Vec_fixed_to_short(&object->fixed, &object->pos);
    object->prevFixed.x = object->fixed.x - (object->speedX << 10);
    object->prevFixed.y = object->fixed.y;
    object->prevFixed.z = object->fixed.z - (object->speedZ << 10);
    Vec_fixed_to_short(&object->prevFixed, &object->prevPos);
    object->body_box = 0;
    if (object->kind & 0x80) {
        object->u = Shot06_alt_uv_tbl[object->frame].u;
        object->v = Shot06_alt_uv_tbl[object->frame].v;
    } else {
        object->u = Shot06_uv_tbl[object->frame].u;
        object->v = Shot06_uv_tbl[object->frame].v;
    }
    object->radius = 0x20;
    object->airborne = 1;
    object->flags |= 2;
    if (Shot06_map_step(object)) {
        object->routine = 3;
        object->rest_time = 0;
    }
    object->drawX = object->pos.x;
    object->drawY = object->pos.y - 0x10;
    object->drawZ = object->pos.z;
    object->xE &= ~4;
    object->routine++;
}

s32 Obj_move_accel_limited(ThrownObject *);
void Effect_blast_fill(ThrownObject *object, void *request);

/* Mode 1, flying. Hit bit 0x20000000 sends it off along the player's heading (guess: a
   kick). Certain other hit bits, or (byte 3 even) touching a solid object, burst it: a blast
   and the slot is freed. Otherwise it moves and bounces; once at rest, or after 0x96 frames,
   it goes to mode 3. */
void Shot06_play(ThrownObject *obj) {
    s32 unused[6];
    s16 *facing;
    void *effect;

    if (obj->launchSpeed & 0x20000000) {
        facing = &Player_heading;
        obj->speedX = (-rsin(*facing) * 32) >> 4;
        obj->speedY = -0x1000;
        obj->speedZ = (-rcos(*facing) * 32) >> 4;
        obj->step = 1;
        obj->launchSpeed = 0;
    } else if (obj->step != 0) {
        if (!(obj->launchSpeed & 0x1C000000)) {
            goto alive;
        }
        goto burst;
    } else if (obj->launchSpeed & 0x1A000000) {
        goto burst;
    }
alive:
    obj->launchSpeed = 0;
    if (!(obj->kind & 1)) {
        if (obj->solid_touch == 0) {
            goto move;
        }
burst:
        obj->launchSpeed = 0;
        effect = Effect_alloc();
        if (effect != NULL) {
            Effect_blast_fill(obj, effect);
        }
        obj->flags = 0;
        Shot_free((s32)obj);
        return;
    }
    obj->solid_touch = 0;
move:
    obj->prevFixed = obj->fixed;
    obj->prevPos = obj->pos;
    obj->color = 0x2C808080;
    if (obj->kind & 0x80) {
        obj->u = Shot06_alt_uv_tbl[obj->frame].u;
        obj->v = Shot06_alt_uv_tbl[obj->frame].v;
    } else {
        obj->u = Shot06_uv_tbl[obj->frame].u;
        obj->v = Shot06_uv_tbl[obj->frame].v;
    }
    Obj_move_accel_limited(obj);
    Vec_fixed_to_short(&obj->prevFixed, &obj->prevPos);
    Vec_fixed_to_short(&obj->fixed, &obj->pos);
    if (Shot06_map_step(obj)) {
        obj->routine = 3;
        obj->rest_time = 0;
    }
    if (obj->flight_time >= 0x96) {
        obj->routine = 3;
        obj->rest_time = 0;
    } else {
        obj->flight_time++;
    }
    obj->drawX = obj->pos.x;
    obj->drawY = obj->pos.y - 0x10;
    obj->drawZ = obj->pos.z;
    obj->pad75[1] = 0;
}

/* Mode 2: places the sprite where the object is, spawns its blast and frees the shot. */
void Shot06_free(ThrownObject *obj) {
    s32 pad[4];
    void *work;

    obj->texture = 0x3D48000E;
    obj->color = 0x2C808080;
    obj->drawX = obj->pos.x = obj->fixed.x >> 16;
    obj->drawY = obj->pos.y = obj->fixed.y >> 16;
    obj->drawZ = obj->pos.z = obj->fixed.z >> 16;
    if (obj->kind & 0x80) {
        obj->u = Shot06_alt_uv_tbl[obj->frame].u;
        obj->v = Shot06_alt_uv_tbl[obj->frame].v;
    } else {
        obj->u = Shot06_uv_tbl[obj->frame].u;
        obj->v = Shot06_uv_tbl[obj->frame].v;
    }
    obj->radius = 0x20;
    work = Effect_alloc();
    if (work != NULL) {
        Effect_blast_fill(obj, work);
    }
    obj->flags = 0;
    Shot_free((s32)obj);
}

/* Bursts a thrown object: hands its sprite to a free effect and removes it.
   Written out at each place it happens, as the original was: the compiler
   merges the copies, and the way it merges them is what gives the original
   layout. One shared `goto` target merges the other way round and does not match. */
#define BURST_THROWN_OBJECT(obj, effect) \
    effect = Effect_alloc(); \
    if (effect != NULL) { \
        Effect_blast_fill(obj, effect); \
    } \
    obj->flags = 0; \
    Shot_free((s32)obj)

/* Mode 3, lying after the flight. A hit with bit 0x20000000 sends it flying again along the
   player's heading (mode 1); certain other hit bits burst it. It flashes for 30 frames (every
   other frame for the first 15, then every frame) and then bursts. */
void Shot06_lie(ThrownObject *obj) {
    s32 unused[4]; /* Never used, but the original stack frame has room for it. */
    s16 *facing;
    void *effect;
    s8 timer;
    s16 every;

    if (obj->launchSpeed & 0x20000000) {
        facing = &Player_heading;
        obj->speedX = (-rsin(*facing) * 32) >> 4;
        obj->speedY = -0x1000;
        obj->speedZ = (-rcos(*facing) * 32) >> 4;
        obj->step = 1;
        obj->routine = 1;
        obj->accelX = 0;
        obj->accelY = 0x200;
        obj->accelZ = 0;
        obj->launchSpeed = 0;
    } else if (obj->step != 0) {
        if (obj->launchSpeed & 0x1C000000) {
            obj->launchSpeed = 0;
            BURST_THROWN_OBJECT(obj, effect);
            return;
        }
    } else if (obj->launchSpeed & 0x1A000000) {
        obj->launchSpeed = 0;
        BURST_THROWN_OBJECT(obj, effect);
        return;
    }
    obj->launchSpeed = 0;
    if (*(s32 *)&obj->speedX != 0 || obj->speedZ != 0) {
        if (obj->kind & 0x80) {
            obj->u = Shot06_alt_uv_tbl[obj->frame].u;
            obj->v = Shot06_alt_uv_tbl[obj->frame].v;
        } else {
            obj->u = Shot06_uv_tbl[obj->frame].u;
            obj->v = Shot06_uv_tbl[obj->frame].v;
        }
    }
    obj->prevFixed = obj->fixed;
    obj->prevPos = obj->pos;
    Obj_move_accel_limited(obj);
    Vec_fixed_to_short(&obj->prevFixed, &obj->prevPos);
    Vec_fixed_to_short(&obj->fixed, &obj->pos);
    Shot06_map_step(obj);
    obj->drawX = obj->pos.x;
    obj->drawY = obj->pos.y - 0x10;
    obj->drawZ = obj->pos.z;
    timer = obj->rest_time;
    if (timer < 0x1E) {
        every = timer < 0xF ? 1 : -1;
        if (timer & every) {
            if (*(u8 *)&obj->color == 0xFF) {
                obj->color = 0x2C808080;
            } else {
                obj->color = 0x2CFFFFFF;
            }
        }
        obj->rest_time++;
        return;
    }
    BURST_THROWN_OBJECT(obj, effect);
}
#undef BURST_THROWN_OBJECT

/* Mode 4: copies the current position over the previous ones and rebuilds the picture, and
   marks it visible. It does not move or change mode here. Shot06_init ends in this mode when
   the object is at rest at once; whether anything else sets it is unknown. */
void Shot06_mode4(SHOT06_WORK *actor) {
    EffectVecL unused;
    EffectVecS *pos;
    EffectVecS *old;

    actor->sprite_texture = 0x3D48000E;
    actor->sprite_color = 0x2C808080;
    actor->solid_touch = 0;
    actor->unk_76 = 0;
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
    pos = (EffectVecS *) (&actor->x);
    old = (EffectVecS *) (&actor->sprite_x);
    old->x = pos->x;
    old->y = pos->y - 0x10;
    old->z = pos->z;
    *(EffectVecL *)&actor->prev_x_fixed = *(EffectVecL *)&actor->x_fixed;
    *(EffectVecS *)&actor->prev_x = *(EffectVecS *)&actor->x;
    if (actor->variant & 0x80) {
        actor->sprite_u = Shot06_alt_uv_tbl[actor->picture_no].u;
        actor->sprite_v = Shot06_alt_uv_tbl[actor->picture_no].v;
    } else {
        actor->sprite_u = Shot06_uv_tbl[actor->picture_no].u;
        actor->sprite_v = Shot06_uv_tbl[actor->picture_no].v;
    }
    actor->sprite_size = 0x20;
    actor->flags |= 2;
}

#include "stage_landing_effect.h"

void Pl_shot_free(void *);
void Vec_map_reflect(void *, s32);
void Effect19_fill(EFFECT19_WORK *, void *);

/* Checks a thrown shot against the map and handles what it touched. On the floor
   it bounces at five eighths of its vertical speed and half its ground speed; a
   slow one stops, and only then is 1 returned. Each touch makes a sound and a
   small effect, and the speed is turned back from the sides that were hit. In
   stage 0x0B, touching the floor at height -1 removes it with effect kind 0x19. */
s16 Shot06_map_step(ThrownObject *object) {
    s16 landed = 0;
    s32 touched = Obj_map_collide((void *)object);
    LandingEffect *effect;

    if (touched != 0) {
        if (touched & 0x1000) {
            if (ABS_BY_SIGN(object->speedY) <= 0xA00) {
                landed = 1;
                object->speedX = 0;
                object->speedY = 0;
                object->speedZ = 0;
                object->accelX = 0;
                object->accelY = 0;
                object->accelZ = 0;
            } else {
                object->speedY = ABS_BY_SIGN(object->speedY * 0xA0) >> 8;
                object->speedX >>= 1;
                object->speedZ >>= 1;
            }
            if (*(s8 *)&Game_stage_no == 0xB && object->pos.y == -1) {
                Pl_shot_free(object);
                Sound_call2(0x102, &object->pos);
                effect = (LandingEffect *)Effect_alloc();
                if (effect != 0) {
                    effect->sprite = *(SpriteWords *)&object->texture;
                }
                Effect19_fill(object, effect);
            } else {
                Sound_call2(0xB3, &object->pos);
                effect = (LandingEffect *)Effect_alloc();
                if (effect != 0) {
                    effect->active = 1;
                    effect->kind = 0x83;
                    effect->x3 = 0;
                    effect->sprite = *(SpriteWords *)&object->texture;
                }
            }
        } else {
            if (*(s8 *)&Game_stage_no != 0xB || object->pos.y != -1) {
                Sound_call2(0xB3, &object->pos);
            }
            effect = (LandingEffect *)Effect_alloc();
            if (effect != 0) {
                effect->active = 1;
                effect->kind = 0x83;
                effect->x3 = 0;
                effect->sprite = *(SpriteWords *)&object->texture;
            }
        }
        Vec_map_reflect(&object->speedX, touched);
    }
    return landed;
}

#undef W4A
#define W4A(n) (*(u16 *)((u8 *)object + (n)))
#undef W4S
#define W4S(n) (*(s16 *)((u8 *)object + (n)))
#define W4L(n) (*(s32 *)((u8 *)object + (n)))
/* Adds the acceleration (0x4C) to the velocity (0x44), limits each axis to
   0x6000 either way and moves the 16.16 position. The s16 position is not
   updated: the last three lines copy it onto itself, as the original does.
   Declared s32 but returns nothing. */
s32 Obj_move_accel_limited(ThrownObject *object) {
    W4A(0x44) += W4A(0x4C);
    W4A(0x46) += W4A(0x4E);
    W4A(0x48) += W4A(0x50);
    if (W4S(0x44) < -0x6000) {
        W4S(0x44) = -0x6000;
    } else if (W4S(0x44) > 0x6000) {
        W4S(0x44) = 0x6000;
    }
    if (W4S(0x46) < -0x6000) {
        W4S(0x46) = -0x6000;
    } else if (W4S(0x46) > 0x6000) {
        W4S(0x46) = 0x6000;
    }
    if (W4S(0x48) < -0x6000) {
        W4S(0x48) = -0x6000;
    } else if (W4S(0x48) > 0x6000) {
        W4S(0x48) = 0x6000;
    }
    W4L(0x1C) += W4S(0x44) << 8;
    W4L(0x20) += W4S(0x46) << 8;
    W4L(0x24) += W4S(0x48) << 8;
    W4A(0x14) = W4A(0x14);
    W4A(0x16) = W4A(0x16);
    W4A(0x18) = W4A(0x18);
}

#include "stage_w5_request.h"

/* Fills a new effect slot as a blast (effect kind 0x80) at the object's position: variant
   0x42 while the object's byte 0xA is 0, else 2. */
void Effect_blast_fill(ThrownObject *object, void *request) {
#define work ((W5Source *)object)
#define req ((W5Request *)request)
    req->kind = 5;
    req->size = 0x80;
    if (work->state == 0) {
        req->type = 0x42;
    } else {
        req->type = 2;
    }
    req->pos = work->pos;
#undef work
#undef req
}

#include "stage_drop_pos.h"

/* Fills a new effect slot as effect kind 0x19, variant 0, at the object's position. */
void Effect19_fill(EFFECT19_WORK *object, void *request) {
    EFFECT19_WORK *req = (u8 *)request;

    req->flags = 1;
    req->kind = 0x19;
    req->variant = 0;
    *(DropPos *)&req->spawn_pos[0] = *(DropPos *)&object->sprite_texture;
}

/* Entry: runs the mode routine. */
void Shot09_main(SHOT_WORK *obj) {
    Shot09_mode_tbl[obj->mode](obj);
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
void Shot09_init(SHOT09_WORK *shot) {
    u8 *player = Player_work;

    shot->sprite_texture = 0x3D08000E;
    shot->sprite_color = 0x2C808080;
    shot->examine_box = 0;
    shot->body_box = 0;
    shot->flags |= 0x22;
    shot->sprite_x = shot->x = shot->x_fixed >> 16;
    shot->sprite_y = shot->y = shot->y_fixed >> 16;
    shot->sprite_z = shot->z = shot->z_fixed >> 16;
    *(Words4_80113A3C *)&shot->prev_x_fixed = *(Words4_80113A3C *)&shot->x_fixed;
    *(Bytes8_80113A3C *)&shot->prev_x = *(Bytes8_80113A3C *)&shot->x;
    shot->sprite_u = 0xE0;
    shot->sprite_v = 0x20;
    shot->sprite_size = 0x20;
    shot->attack_value = 0x14;
    *(s16 *)&shot->spin = 0;
    switch (shot->variant) {
    case 3:
        shot->sprite_size = 0x30;
        shot->sprite_color = 0x2C8080FF;
        shot->attack_value = 0x28;
    case 0:
        shot->mode = 1;
        shot->act = 0;
        shot->step = 0;
        shot->life_timer = 0x78;
        shot->xE = 0;
        shot->speed_x = (u32)(-rsin(shot->aim_heading) * 9) >> 10;
        shot->speed_y = (((PLAYER_WORK *)player)->part_pos[8].y /* y of the player's hit point */ - shot->y) / ((Obj_distance(shot, player) + 0x24) / 36);
        shot->speed_z = (u32)(-rcos(shot->aim_heading) * 9) >> 10;
        shot->accel_x = 0;
        shot->accel_y = 0;
        shot->accel_z = 0;
        break;
    case 1:
        shot->mode = 2;
        shot->life_timer = 0x3C;
        shot->act = 0;
        shot->step = 0;
        shot->xE = 0;
        shot->speed_x = 0x200;
        shot->speed_y = 0;
        shot->speed_z = 0;
        shot->accel_x = 0;
        shot->accel_y = 0;
        shot->accel_z = 0;
        shot->pitch = 0;
        shot->roll = 0;
        shot->heading = (u16)shot->aim_heading;
        break;
    case 2:
        shot->mode = 3;
        shot->life_timer = 0x3C;
        shot->act = 0;
        shot->step = 0;
        shot->xE = 0;
        shot->speed_y = 0;
        shot->speed_z = 0;
        shot->accel_x = 0;
        shot->accel_y = 0;
        shot->accel_z = 0;
        shot->pitch = 0;
        shot->roll = 0;
        shot->speed_x = shot->script_speed << 4;
        shot->heading = (u16)shot->aim_heading;
        break;
    }
    if (Obj_map_hit_check(shot)) {
        Shot_free(shot);
    }
    shot->hit_word = 0;
    Sound_call2(0x1AF, &shot->x);
}

extern u8 Shot09_frame_uv_tbl[];
s32 Obj_map_hit_check(void *);

typedef struct { s16 x, y, z; } Point_80113D08;
typedef struct { s16 x, y, z, pad; } Vec16_80113D08;
typedef struct { s32 x, y, z, pad; } Vec32_80113D08;

typedef struct {
    u8 state, x1, kind, sub;
    u8 pad4[8];
    u8 xC;
    u8 padD[0xF];
    s16 x, y, z;
} Trail_80113D08;

typedef struct {
    u8 flags, slot;
    u8 pad2[6];
    u8 state, x9, stage, life;
    u8 padC;
    s8 team, trailWait;
    u8 padF[5];
    Vec16_80113D08 pos;
    Vec32_80113D08 fixed;
    Vec16_80113D08 prevPos;
    Vec32_80113D08 prevFixed;
    s16 speedX, speedY, speedZ;
    u8 pad4A[2];
    s16 pushX;
    u8 pad4E[2];
    s16 pushZ;
    u8 pad52[0x90 - 0x52];
    Point_80113D08 last;
    u8 frameU, frameV;
    u16 size;
    u16 spin;
    s32 hit;
} Shot_80113D08;

/* Mode 1: a shot flying at a fixed velocity, with a second x and z term added.
   Each frame it steps its four-frame picture and moves, and every second frame
   leaves a trail effect where it was a frame before. It is freed when its life
   runs out. On entering the map or touching the player it goes to mode 4;
   otherwise it adds its attack as a hit sphere. */
void Shot09_play(Shot_80113D08 *shot) {
    Trail_80113D08 *trail;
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
        shot->frameU = ((u8 *)&Shot09_frame_uv_tbl)[shot->stage];
        shot->frameV = ((u8 *)&Shot09_frame_uv_tbl)[shot->stage + 1];
        shot->spin = (shot->spin + 8) & 0x3F;
        shot->fixed.x += (shot->speedX + shot->pushX) << 16;
        shot->fixed.y += shot->speedY << 16;
        shot->fixed.z += (shot->speedZ + shot->pushZ) << 16;
        ((void (*)(void *, void *))Vec_fixed_to_short)(&shot->fixed, &shot->pos);
        if (shot->trailWait == 0 || --shot->trailWait == 0) {
            trail = ((Trail_80113D08 *(*)(void))Effect_alloc)();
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

extern u8 Shot09_frame_uv_tbl[];
void Shot_free(void *);
void Obj_move_by_heading(void *, s32, s32, s32);
TrailEffect *Effect_alloc(void);
s32 Obj_map_hit_check(void *);
void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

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
        shot->u = Shot09_frame_uv_tbl[shot->frame];
        shot->v = Shot09_frame_uv_tbl[shot->frame + 1];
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

extern u8 Shot09_frame_uv_tbl[];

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
        shot->u = Shot09_frame_uv_tbl[shot->frame];
        shot->v = Shot09_frame_uv_tbl[shot->frame + 1];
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

extern s32 (*Shot0A_mode_tbl[])();

/* Runs the shot's mode routine, then clears the hit word at 0xD0 so a hit is seen once. */
void Shot0A_main(SHOT0A_WORK *actor) {
    Shot0A_mode_tbl[actor->mode]();
    actor->state.hit_word = 0;
}

extern u8 Shot0A_body_box[];
extern u8 *Obj_work_get(s32);
extern void Sight_probe_reset(u8 *);
extern void Shot0A_play(u8 *);

/* Set-up of a part that rides on the object whose id is at 0xC (the byte at 0xD picks which
   part): 0x400 life, body box, unless bit 0 of byte 0xE is set it is drawn, and it goes to
   mode 1 and runs its first frame. */
void Shot0A_init(SHOT0A_WORK *actor) {
    actor->state.parent = Obj_work_get(actor->parent_id);
    if (!(actor->part_state & 1)) {
        actor->flags |= 2;
    }
    *(s32 *)&actor->pitch = 0;
    *(s32 *)&actor->roll = 0;
    *(s32 *)&actor->turn_a = 0;
    actor->unk_70 = 0;
    *(s32 *)&actor->airborne = 0;
    actor->model = (s32)((OBJ_WORK *)actor->state.parent)->model;
    actor->model_part = actor->part_no;
    actor->state.part_flags = 0x10;
    *(s32 *)&actor->state.step_timer = 0;
    *(s32 *)&actor->state.attack_value = 0;
    actor->state.hit_word = 0;
    Sight_probe_reset((u8 *)actor + 0xE0);
    actor->state.stretch_x = 0x1000;
    actor->state.stretch_y = 0x1000;
    actor->state.stretch_z = 0x1000;
    actor->life = 0x400;
    actor->body_box = Shot0A_body_box;
    actor->mode = 1;
    actor->act = 0;
    *(s16 *)&actor->step = 0;
    actor->model_color = 0x808080;
    Shot0A_play(actor);
}

void RotMatrix();
s32 Shot0A_damage_take(SHOT0A_WORK *);
void Hit_capsule_add();

typedef struct { s16 x, y, z, pad; } Vec16_801144E8;
typedef struct { s32 x, y, z, pad; } Vec32_801144E8;
typedef struct { s32 word[8]; } Matrix_801144E8;

typedef struct {
    u8 pad0[0x180];
    Vec16_801144E8 spots[0x18];
    Matrix_801144E8 matrices[1];
} Parent_801144E8;

typedef struct {
    u16 flags;
    s16 random;
    u8 pad4[4];
    u8 tint;
    u8 pad9;
    s16 wait;
    Vec16_801144E8 ahead;
    u8 trail[0x20];
    Parent_801144E8 *parent;
} Work_801144E8;

typedef struct {
    u8 flags;
    u8 size;
    u8 pad2[7];
    u8 routine;
    u8 stage;
    u8 step;
    u8 padC;
    s8 part;
    u8 status;
    u8 padF[5];
    Vec16_801144E8 pos;
    Vec32_801144E8 fixed;
    Vec16_801144E8 prevPos;
    Vec32_801144E8 prevFixed;
    u8 pad44[0x10];
    Vec16_801144E8 rot;
    Vec16_801144E8 prevRot;
    u8 pad64[0x8C - 0x64];
    Matrix_801144E8 matrix;
    Vec16_801144E8 place;
    s32 colour;
    u8 padB8[4];
    Work_801144E8 work;
} Actor_801144E8;

/* Mode 1 of a part that belongs to a larger object. Keeps last frame's place and
   angles (drawn white for a frame if bit 0x20 of byte 0xE is set) and, while
   attached, takes its place and matrix from its joint on the parent. Then it runs
   the action. Its work flags choose whether it checks damage, casts a floor
   shadow and adds an attack capsule reaching ahead of it. */
extern void Shot0A_play(u8 *arg) {
    extern void (*Shot0A_act_tbl[])(void *);
    extern Vec16_801144E8 Shot0A_play_temp_svec;
    void ScaleMatrix(void *, void *);
    extern Vec32_801144E8 Shot0A_play_temp_lvec;
    Actor_801144E8 *actor = arg;
    Work_801144E8 *work = &actor->work;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    if (actor->status & 0x20) {
        actor->status &= ~0x20;
        actor->colour = 0xFFFFFF;
    } else {
        actor->colour = 0x808080;
    }
    work->random = ((s32 (*)(void))rand)();
    if ((actor->flags & 2) && (work->flags & 0x10)) {
        actor->pos = work->parent->spots[actor->part];
        actor->fixed.x = actor->pos.x << 16;
        actor->fixed.y = actor->pos.y << 16;
        actor->fixed.z = actor->pos.z << 16;
        actor->place = actor->pos;
        actor->matrix = work->parent->matrices[actor->part];
        actor->place.pad = actor->part;
    }
    if (work->flags & 2) {
        ((void (*)(void *))Shot0A_damage_take)(actor);
    }
    Shot0A_act_tbl[actor->routine](actor);
    if (work->flags & 1) {
        actor->routine = 0;
        *(s16 *)&actor->stage = 0;
        work->flags &= ~1;
    }
    if (work->wait != 0) {
        work->wait--;
    }
    if (!(work->flags & 0x10)) {
        actor->place = actor->pos;
        actor->place.pad = actor->part;
        Shot0A_play_temp_svec.x = actor->rot.z;
        Shot0A_play_temp_svec.y = actor->rot.x;
        Shot0A_play_temp_svec.z = actor->rot.y;
        ((void (*)(void *, void *))RotMatrix)(&Shot0A_play_temp_svec, &actor->matrix);
        Shot0A_play_temp_lvec.x = 0x200;
        Shot0A_play_temp_lvec.y = 0x200;
        Shot0A_play_temp_lvec.z = 0x200;
        ((void (*)(void *, void *))ScaleMatrix)(&actor->matrix, &Shot0A_play_temp_lvec);
    }
    if (work->flags & 0x40) {
        Shot0A_play_temp_svec = actor->pos;
        Shot0A_play_temp_lvec = actor->fixed;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x1800, 0, 0);
        ((void (*)(void *, s32, s32, s32))Shadow_queue_obj)(actor, 0x30, 0x200, 0);
        actor->pos = Shot0A_play_temp_svec;
        actor->fixed = Shot0A_play_temp_lvec;
    }
    if ((actor->flags & 1) && (work->flags & 8)) {
        Shot0A_play_temp_svec = actor->pos;
        Shot0A_play_temp_lvec = actor->fixed;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x1800, 0, 0);
        work->ahead = actor->pos;
        actor->pos = Shot0A_play_temp_svec;
        actor->fixed = Shot0A_play_temp_lvec;
        ((void (*)(void *, s32, void *, s32, s32, s32, s32, void *, s32, s32, s32))Hit_capsule_add)(&work->ahead, 0x50, &actor->pos, 0x40, 0x200, 0xA000, actor->size, work->trail, work->tint | 0x9880000, 0x800000, 0);
    }
}

/* Gives the shot slot back. */
void Shot0A_free(void) {
    ((void (*)())Shot_free)();
}

/* Does nothing. */
void Shot0A_act0(void) {
}

#include "stage_grab_vec.h"

extern GrabVec8011085C Shot0A_lob_player_pos;
extern GrabBlock8011085C Shot0A_saved_player_fixed;

/* Started when the part's life is gone, or by the parent as it dies: the part comes
   off the parent and is lobbed toward a spot beside the player (the side is picked by bit 0x40 of byte 0xE). The player
   record is changed only to work out that spot, then put back. When it meets the
   map or touches the player it makes a blast, hides and returns to action 0. */
void Shot0A_act_lob(SHOT0A_WORK *actor) {
    SHOT0A_STATE *state = &actor->state.part_flags;
    GrabPlayer8011085C *player = (GrabPlayer8011085C *)Player_work;
    u8 *actorPos;
    EFFECT80_WORK *effect;
    s16 heading;
    s32 timer;
    GrabVec8011085C *playerPos;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        Shot0A_lob_player_pos = player->pos;
        Shot0A_saved_player_fixed = *(GrabBlock8011085C *)Player_pos_fixed;
        do {
            playerPos = &player->pos;
            actorPos = &actor->x;
            heading = Player_heading;
            actor->pitch = 0;
            actor->roll = 0xC00;
            Player_heading = Vec_heading(playerPos, actorPos);
        } while (0);
        if (actor->part_state & 0x40) {
            Obj_move_by_heading(player, 0, 0, 0x800);
        } else {
            Obj_move_by_heading(player, 0, 0, -0x800);
        }
        actor->heading = Vec_heading(actorPos, playerPos);
        actor->speed_x = (player->pos.x - actor->x) / 32;
        actor->speed_z = (player->pos.z - actor->z) / 32;
        player->pos = Shot0A_lob_player_pos;
        player->block = Shot0A_saved_player_fixed;
        player->heading = heading;
        state->step_timer = 0x15;
        state->attack_value = 0;
        state->part_flags = (state->part_flags & 0xFFEF) | 0x40;
    case 1:
        timer = (u16)state->step_timer - 1;
        state->step_timer = timer;
        actor->speed_y = (0x10 - timer) * 2;
        actor->x += (u16)actor->speed_x;
        actor->y += (u16)actor->speed_y;
        actor->z += (u16)actor->speed_z;
        actor->x_fixed = actor->x << 16;
        actor->y_fixed = actor->y << 16;
        actor->z_fixed = actor->z << 16;
        if (!(Obj_map_collide((UpdateActor *)actor) & 0x3F00) && !(state->hit_word & 0x2000000)) {
            break;
        }
        actor->step = 2;
    case 2:
        effect = (u8 *)Effect_alloc();
        if (effect != 0) {
            effect->flags = 7;
            effect->kind = 0x80;
            effect->variant = 0;
            Obj_move_by_heading(actor, 0x1000, 0, 0);
            *(GrabVec8011085C *)&effect->pos_x = *(GrabVec8011085C *)&actor->x;
        }
        actor->flags &= 0xFD;
        actor->part_state |= 1;
        state->part_flags = (state->part_flags | 1) & 0xFFA1;
        break;
    }
}

typedef struct { s16 x[4]; } Pos80110BA0;

/* Breaks off and drops, faster each frame (positive y is down), and blasts when it meets
   the map, when its attack lands, or after 0x20 frames. */
void Shot0A_act_drop(SHOT0A_WORK *actor) {
    SHOT0A_STATE *state = &actor->state.part_flags;
    EFFECT80_WORK *effect;
    OBJ_WORK *owner;

    switch (actor->step) {
    case 0:
        owner = actor->state.parent;
        actor->step = 1;
        actor->speed_z = 0;
        actor->pitch = 0;
        actor->heading = (u16)owner->heading;
        actor->roll = 0xC00;
        actor->state.step_timer = 0x20;
        actor->state.attack_value = 0;
        actor->state.part_flags = (actor->state.part_flags & 0xFFEF) | 0x40;
    case 1:
        if ((s16) --state->step_timer >= 0) {
            actor->speed_y = (0x20 - (u16)state->step_timer) << 1;
            actor->y += (u16)actor->speed_y;
            actor->y_fixed = actor->y << 0x10;
            if (!(Obj_map_collide(actor) & 0x3F00) && !(state->hit_word & 0x2000000)) {
                break;
            }
        }
        actor->step = 2;
    case 2:
        effect = Effect_alloc();
        if (effect) {
            effect->flags = 7;
            effect->kind = 0x80;
            effect->variant = 0;
            *(Pos80110BA0 *)&effect->pos_x = *(Pos80110BA0 *)&actor->x;
        }
        actor->flags &= 0xFD;
        actor->part_state |= 1;
        state->part_flags = (state->part_flags | 1) & 0xFFA1;
        break;
    }
}

/* Stretches the part to twice its height over 10 frames, holds it 30, lets it shrink back
   over 15, then ends the action. */
void Shot0A_act_stretch(SHOT0A_WORK *actor) {
    void ScaleMatrix(void *, void *);
    SHOT0A_STATE *state = &actor->state;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        state->step_timer = 0xA;
        state->attack_value = 0;
        state->stretch_x = 0x1000;
        state->stretch_y = 0x1000;
        state->stretch_z = 0x1000;
    case 1:
        if (--state->step_timer >= 0) {
            state->stretch_y += 0x199;
            break;
        }
        actor->step = 2;
        state->step_timer = 0x1E;
        state->stretch_y = 0x2000;
    case 2:
        if (--state->step_timer >= 0) {
            break;
        }
        actor->step = 3;
        state->step_timer = 0xF;
    case 3:
        if (--state->step_timer < 0) {
            state->stretch_y = 0x1000;
            state->part_flags |= 1;
        } else {
            state->stretch_y -= 0x111;
        }
        break;
    }
    ScaleMatrix((u8 *)actor + 0x8C, &state->stretch_x);
}

RODATA_FILE(05);
void Camera_swing_set(s32);

typedef struct { s16 x, y, z, pad; } Vec16_80110E58;
typedef struct { s32 x, y, z, pad; } Vec32_80110E58;

typedef struct {
    u8 kind;
    u8 pad1;
    u8 life;
    u8 size;
    u8 pad4[0x18];
    s16 x, y, z;
} Puff_80110E58;

typedef struct Actor_80110E58 Actor_80110E58;

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer;
    u16 frame;
    u8 power;
    u8 pad9[0xB];
    s32 hit;
    u8 pad18[0x34 - 0x18];
    Actor_80110E58 *owner;
} Work_80110E58;

struct Actor_80110E58 {
    u8 pad0[0xA];
    u8 stage;
    u8 padB[2];
    s8 slot;
    u8 state;
    u8 padF[5];
    Vec16_80110E58 pos;
    Vec32_80110E58 fixed;
    u8 pad2C[0x44 - 0x2C];
    Vec16_80110E58 speed;
    Vec16_80110E58 accel;
    Vec16_80110E58 rot;
    u8 pad5C[0xBC - 0x5C];
    Work_80110E58 work;
    u8 padF4[0x180 - 0xF4];
    Vec16_80110E58 joints[8];
};

#define actor ((Actor_80110E58 *)arg)
/* Fired off from its owner: shakes (steps 0, 1), eases back (2), flies out until it meets
   the map, lands its attack or has passed the player (3, 4), waits for bit 8 of 0xE and turns
   (5), flies home in two legs (6, 7) and settles back (8). Leaves effect 9 every other frame
   on the way out; the impact swings the camera. */
void Shot0A_act_launch(void *arg) {
    Work_80110E58 *work = &actor->work;
    Actor_80110E58 *player = (Actor_80110E58 *)&Player_work;
    Puff_80110E58 *puff;
    Vec16_80110E58 pos;
    Vec16_80110E58 rot;
    Vec32_80110E58 fixed;
    s32 turn;

    if (work->hit & 0x2000000) {
        work->power = 0;
    }
    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->rot.x = 0;
        actor->rot.y = work->owner->rot.y;
        actor->rot.z = 0xC00;
        actor->state |= 0x10;
        work->timer = 0xA;
        work->frame = 0;
        work->flags = (work->flags & 0xFFEF) | 0x48;
        ((void (*)(s32, void *))Sound_call2)(0xC5, &actor->pos);
    case 1:
        if (--work->timer < 0) {
            actor->stage = 2;
            actor->speed.x = 0x100;
            work->power = 0x20;
            work->timer = 0x14;
        } else {
            if (work->timer & 1) {
                ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x40, 0, 0);
            } else {
                ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, -0x40, 0, 0);
            }
            break;
        }
    case 2:
        if (--work->timer >= 0) {
            actor->speed.x >>= 1;
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, (actor->speed.x + 8) << 4, 0xA0, 0);
            break;
        }
        actor->stage = 3;
        actor->speed.y = 0xC;
        actor->accel.y = 4;
        actor->speed.x = 0x30;
        actor->accel.x = 0x10;
        work->timer = 8;
    case 3:
        if (work->timer != 0) {
            actor->speed.x += actor->accel.x;
            work->timer--;
        }
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed.x << 4, 0, 0);
        if ((((s32 (*)(void *))Obj_map_collide)(actor) & 0x3F00) || (work->hit & 0x2000000)) {
            if (work->timer == 0) {
                actor->stage = 5;
                actor->state |= 4;
                ((void (*)(s32))Camera_swing_set)(0xA);
                ((void (*)(s32, void *))Sound_call2)(0xC6, &actor->pos);
            }
        }
        if (((s32 (*)(void *, s32, s32, void *, s32, s32))Vec_facing_away_check_fixed)(
                &player->fixed, player->rot.y, 0x800, &actor->fixed, actor->rot.y, 0x400) != 0) {
            actor->stage = 4;
        }
        break;
    case 4:
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, (actor->speed.x + 8) << 4, 0, 0);
        turn = ((s32 (*)(void *))Obj_map_collide)(actor);
        actor->speed.x >>= 1;
        if (turn & 0x3F00) {
            actor->stage = 5;
            actor->state |= 4;
            ((void (*)(s32))Camera_swing_set)(0xA);
            ((void (*)(s32, void *))Sound_call2)(0xC6, &actor->pos);
        }
        if (actor->speed.x == 0) {
            actor->stage = 5;
            actor->state |= 4;
        }
        break;
    case 5:
        if (!(actor->state & 8)) {
            break;
        }
        turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(
            &work->owner->joints[actor->slot], &actor->pos, actor->rot.y, 0x20);
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
        if ((s16)turn != 0) {
            break;
        }
        actor->stage = 6;
        pos = actor->pos;
        fixed = actor->fixed;
        rot = actor->rot;
        actor->rot = work->owner->rot;
        actor->pos = work->owner->joints[actor->slot];
        actor->fixed.x = actor->pos.x << 16;
        actor->fixed.y = actor->pos.y << 16;
        actor->fixed.z = actor->pos.z << 16;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x400, 0, 0);
        actor->speed.x = (actor->pos.x - pos.x) / 32;
        actor->speed.y = (actor->pos.y - pos.y) / 32;
        actor->speed.z = (actor->pos.z - pos.z) / 32;
        actor->pos = pos;
        actor->fixed = fixed;
        actor->rot = rot;
        work->timer = 0x20;
    case 6:
        if (--work->timer >= 0) {
            actor->pos.x += actor->speed.x;
            actor->pos.y += actor->speed.y;
            actor->pos.z += actor->speed.z;
            actor->fixed.x = actor->pos.x << 16;
            actor->fixed.y = actor->pos.y << 16;
            actor->fixed.z = actor->pos.z << 16;
            break;
        }
        actor->stage = 7;
        actor->speed.x = (work->owner->joints[actor->slot].x - actor->pos.x) / 16;
        actor->speed.y = (work->owner->joints[actor->slot].y - actor->pos.y) / 16;
        actor->speed.z = (work->owner->joints[actor->slot].z - actor->pos.z) / 16;
        work->timer = 0x10;
    case 7:
        if (--work->timer >= 0) {
            actor->pos.x += actor->speed.x;
            actor->pos.y += actor->speed.y;
            actor->pos.z += actor->speed.z;
            actor->fixed.x = actor->pos.x << 16;
            actor->fixed.y = actor->pos.y << 16;
            actor->fixed.z = actor->pos.z << 16;
            break;
        }
        actor->stage = 8;
        work->timer = 4;
        ((void (*)(s32, void *))Sound_call2)(0xC7, &actor->pos);
    case 8:
        if (--work->timer < 0) {
            work->flags = (work->flags | 0x11) & 0xFFB7;
            actor->state = (actor->state | 2) & 0xE7;
        } else if (work->timer & 1) {
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x40, 0, 0);
        } else {
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, -0x40, 0, 0);
        }
        break;
    }
    if (actor->stage < 5 && !(work->frame++ & 1)) {
        puff = ((void *(*)(void))Effect_alloc)();
        if (puff != NULL) {
            pos = actor->pos;
            fixed = actor->fixed;
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, -0x300, 0, 0);
            puff->kind = 9;
            puff->life = 0xF;
            puff->size = 0;
            puff->x = actor->pos.x;
            puff->y = actor->pos.y;
            puff->z = actor->pos.z;
            actor->pos = pos;
            actor->fixed = fixed;
        }
    }
}
#undef actor

/* Takes this frame's hit: hits with a bit of 0x38000000 cost life, others only sound. At no
   life left it switches to action 1 (breaks off and is lobbed). Returns 1. */
s32 Shot0A_damage_take(SHOT0A_WORK *actor) {
    s32 damage = actor->state.hit_word & 0xFFFFFF;

    if (damage) {
        if (actor->state.hit_word & 0x38000000) {
            if ((s16)(actor->life -= damage) <= 0) {
                actor->act = 1;
                *(s16 *)&actor->step = 0;
                Sound_call2(0xA2, &actor->x);
            } else {
                Sound_call2(0xA0, &actor->x);
            }
            actor->model_color = 0xFFFFFF;
        } else {
            Sound_call2(0xA3, &actor->x);
        }
    }
    return 1;
}

extern s32 (*Shot0B_mode_tbl[])();

/* Entry of the shot: runs the routine of its mode, then clears the hits it took
   this frame. */
void Shot0B_main(SHOT0B_WORK *shot) {
    Shot0B_mode_tbl[shot->mode]();
    shot->hit_word = 0;
}

#include "stage_w5_pair_801158e4.h"
void RotMatrix(void *, void *);
void ScaleMatrix(void *, s32 *);
void Shot0B_play(SHOT0B_WORK *actor);

/* First frame: loads the model and sets its matrix at one eighth scale. Bytes 0xC
   to 0xF become the start delay, travel frames, rest frames and speed used by
   action 0. Runs the play routine once. */
void Shot0B_init(SHOT0B_WORK *shot) {
    s32 scale[4];
    u8 param = 0;
    u8 *matrix;

    shot->flags |= 6;
    *(Pair_801158E4 *)&shot->draw_pos[0] = *(Pair_801158E4 *)&shot->x;
    shot->pitch = 0;
    shot->roll = 0;
    *(s32 *)&shot->turn_a = 0;
    shot->unk_70 = 0;
    *(s32 *)&shot->airborne = 0;
    Obj_model_set(shot, (s32)&param);
    matrix = &shot->draw_matrix[0];
    shot->life = 0x400;
    shot->model_color = 0x808080;
    shot->mode = 1;
    shot->spin_angle = 0;
    shot->unk_D8 = 0;
    shot->body_box = 0;
    shot->act = 0;
    *(s16 *)&shot->step = 0;
    shot->hit_word = 0;
    shot->start_delay = (s8)((u8 *)shot)[0xC];
    shot->travel_timer = (s8)((u8 *)shot)[0xD];
    shot->rest_timer = (s8)((u8 *)shot)[0xE];
    shot->travel_speed = (s8)((u8 *)shot)[0xF];
    shot->travel_heading = (u16)shot->heading;
    RotMatrix(&shot->pitch, matrix);
    scale[2] = scale[1] = scale[0] = 0x200;
    ScaleMatrix(matrix, scale);
    Shot0B_play(shot);
}

extern void (*Shot0B_act_tbl[])(u8 *);
extern s32 Shot0B_scale[];
extern s32 Shot0B_scale_y;
extern s32 Shot0B_scale_z;

/* Mode 1: makes a sound when something hit it (it loses no life here), runs the
   action, rebuilds the matrix at one eighth scale, then casts a shadow and adds
   its attack as a hit sphere. The attack value grows with the variant. */
void Shot0B_play(SHOT0B_WORK *shot) {
    s16 *pos;
    u8 *matrix;

    *(EffectVecS *)&shot->prev_x = *(EffectVecS *)&shot->x;
    *(EffectVecL *)&shot->prev_x_fixed = *(EffectVecL *)&shot->x_fixed;
    *(EffectVecS *)&shot->prev_pitch = *(EffectVecS *)&shot->pitch;
    shot->model_color = 0x808080;
    shot->random = rand();
    pos = (s16 *)(&shot->x);
    matrix = &shot->pitch;
    if (shot->hit_word & 0x39000000) {
        Sound_call2(0xA3, pos);
    }
    Shot0B_act_tbl[shot->act](shot);
    *(EffectVecS *)&shot->draw_pos[0] = *(EffectVecS *)&shot->x;
    RotMatrix(matrix, &shot->draw_matrix[0]);
    matrix = &shot->draw_matrix[0];
    Shot0B_scale[0] = 0x200;
    Shot0B_scale_y = 0x200;
    Shot0B_scale_z = 0x200;
    ScaleMatrix(matrix, Shot0B_scale);
    if (shot->flags & 2) {
        Shadow_queue_obj((UpdateActor *)shot, 0x50, 0x200, 0);
    }
    if (shot->flags & 1) {
        Hit_sphere_add(pos, 0x50, 0, 0xE000, shot->id, (s32 *)(&shot->hit_word),
                      0x29000000 | ((shot->variant & 0x7F) << 1), 0, 0x80);
    }
}

/* Gives the shot slot back. */
void Shot0B_free(void) {
    ((void (*)())Shot_free)();
}

#include "stage_w7_80115bf0.h"

/* Waits for the start delay, then travels back and forth along its heading with a
   rest at each end, while its model spins at a rate set by the variant. Hit bit
   0x04000000 turns it back early, over the distance it has already covered. */
void Shot0B_act_move(SHOT0B_WORK *shot)
{
    Swing80115BF0 *swing = (Swing80115BF0 *)(&shot->spin_angle);

    shot->heading = swing->heading;
    switch (shot->step) {
    case 0:
        if (--swing->delay >= 0) {
            break;
        }
        shot->step = 1;
    case 1:
        if (shot->hit_word & 0x04000000) {
            swing->speed = -swing->speed;
            swing->moving = (s8)shot->xD - swing->moving >= 0
                                ? (s8)shot->xD - swing->moving
                                : swing->moving - (s8)shot->xD;
        }
        if (--swing->moving >= 0) {
            Obj_move_by_heading(shot, swing->speed << 4, 0, 0);
            break;
        }
        shot->step = 2;
    case 2:
        if (--swing->rest < 0) {
            shot->step = 1;
            swing->moving = (s8)((u8 *)shot)[0xD];
            swing->rest = (s8)((u8 *)shot)[0xE];
            swing->speed = -swing->speed;
        }
        break;
    }
    shot->heading = swing->spin;
    swing->spin = (swing->spin + ((shot->variant & 0x7F) << 4)) & 0xFFF;
}

/* Entry: runs the mode routine. */
void Shot13_main(SHOT_WORK *obj) {
    Shot13_mode_tbl[obj->mode](obj);
}

void Shot13_act_pick(SHOT13_WORK *);
extern u8 Shot13_body_box[];

/* Mode 0: clears pitch, roll, velocity, gravity and hit words, sets the model, sight probe and map
   collision box, enters mode 1 and picks the first action (which also runs one frame). */
void Shot13_init(SHOT13_WORK *actor) {
    actor->pitch = 0;
    actor->roll = 0;
    actor->speed_z = 0;
    actor->speed_y = 0;
    actor->speed_x = 0;
    actor->accel_z = 0;
    actor->accel_y = 0;
    actor->accel_x = 0;
    actor->flags |= 6;
    Obj_model_set(actor, 0);
    Sight_probe_init((u8 *)actor + 0xD8, 9, -0x60);
    actor->body_box = Shot13_body_box;
    actor->airborne = 0;
    actor->state.bob_index = 0;
    actor->state.sight_hit = 0;
    actor->state.map_flags = 0;
    actor->state.hit_word = 0;
    actor->state.hit_state = 0;
    actor->state.attack_power = 0;
    actor->mode = 1;
    actor->act = 0;
    actor->step = 0;
    actor->xB = 0;
    Shot13_act_pick(actor);
}

extern void (*Shot13_act_tbl[])(u8 *);
extern u16 Shot13_bob_tbl[];
void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, s32 *);
void Shot13_die_try();
void Shot13_map_step();
void Shot13_hit_add();

/* Mode 1: checks for a hit taken, looks for the player, runs the action, then unless removed builds
   the drawn matrix (at 1/8 scale, with a bobbing height), settles against the map and adds its hit sphere
   (not while dying). */
void Shot13_play(SHOT13_WORK *actor) {
    s32 scale[3];

    *(W5Vec16 *)&actor->prev_x = *(W5Vec16 *)&actor->x;
    *(W5Vec32 *)&actor->prev_x_fixed = *(W5Vec32 *)&actor->x_fixed;
    *(W5Vec16 *)&actor->prev_pitch = *(W5Vec16 *)&actor->pitch;
    actor->draw_color = 0x808080;
    actor->was_airborne = (u8)actor->airborne;
    Shot13_die_try(actor);
    actor->state.sight_hit = Sight_probe_check((u8 *)actor + 0xD8, (UpdateActor *)actor);
    Shot13_act_tbl[actor->act](actor);
    if (actor->mode != 2) {
        *(W5Vec16 *)&actor->draw_x = *(W5Vec16 *)&actor->x;
        actor->draw_y += Shot13_bob_tbl[actor->state.bob_index++];
        actor->state.bob_index &= 0x1F;
        RotMatrixYXZ(&actor->pitch, &actor->draw_matrix[0]);
        scale[0] = 0x200;
        scale[1] = 0x200;
        scale[2] = 0x200;
        ScaleMatrix(&actor->draw_matrix[0], scale);
        Shot13_map_step(actor);
        if (actor->act != 6) {
            Shot13_hit_add(actor);
        }
        if (actor->flags & 2) {
            Shadow_queue_obj((UpdateActor *)actor, 0x28, 0x200, 0);
        }
    }
}

extern u16 Shot13_time_tbl[];

/* Picks the next idle action at random and runs a frame: 14 in 16 it walks, turning one way or
   the other, else it waits (action 2). The frame count comes from a table of eight. When an action
   calls this, play runs inside play, so the bob, map and hit sphere steps are done twice that frame. */
void Shot13_act_pick(SHOT13_WORK *actor) {
    if ((rand() & 0xF) < 0xE) {
        actor->state.turn_dir = rand() & 1;
        actor->speed_x = 0x64;
        actor->speed_y = 0;
        actor->accel_y = 0;
        actor->state.walk_timer = Shot13_time_tbl[rand() & 7];
        actor->act = 0;
    } else {
        actor->state.wait_timer = Shot13_time_tbl[rand() & 7];
        actor->act = 2;
    }
    actor->step = 0;
    Shot13_play(actor);
}

/* If the sight probe found the player, starts the chase (action 4): faster speed, pitch rocking
   and a limit of 90 frames. */
void Shot13_chase_try(SHOT13_WORK *actor) {
    if (actor->state.sight_hit != 0) {
        actor->pitch = 0x40;
        actor->speed_x = 0xC8;
        actor->state.pitch_step = 0x20;
        actor->state.chase_timer = 0x5A;
        actor->speed_y = 0;
        actor->accel_y = 0;
        actor->act = 4;
        actor->step = 0;
    }
}

/* Unless already dying: on a hit (bits 0x38000000 of the hit word) knocks the actor up and away
   from the source, turns its attack off and starts action 6, the death, with 8 frames to run. */
void Shot13_die_try(SHOT13_WORK *actor) {
    SHOT13_STATE *state = &actor->state;
    s32 side;

    if (actor->act != 6 && (actor->state.hit_word & 0x38000000)) {
        actor->state.attack_power = 0;
        side = Hit_side_calc(&actor->x, (u8 *)actor + 0x100, actor->heading, 0);
        if (side & 0xFFFF0000) {
            actor->heading = (side + 0x800) & 0xFFF;
        } else {
            actor->heading = side;
        }
        actor->speed_x = 0x80;
        actor->speed_y = -0x300;
        actor->accel_y = 0x80;
        state->die_timer = 8;
        actor->airborne = 1;
        Obj_move_by_heading(actor, actor->speed_x, actor->speed_y, actor->speed_z);
        actor->act = 6;
        actor->step = 0;
        actor->speed_y += (u16)actor->accel_y;
    }
}

/* Collides with the map with the pitch zeroed. Result bits at 0xEC: 1 a wall was hit; 4 the floor
   height changed while on the ground, so the step is undone; 2 the floor was looked up (not airborne). */
void Shot13_map_step(UpdateActor *actor) {
    SHOT13_STATE *state = (SHOT13_STATE *)((u8 *)actor + 0xCC);
    u16 pitch = *(u16 *)&((SHOT13_WORK *)actor)->pitch;
    s32 floorY;

    ((SHOT13_WORK *)actor)->pitch = 0;
    ((SHOT13_WORK *)actor)->state.map_flags = 0;
    if (Obj_map_collide(actor) & 0xF00) {
        ((SHOT13_WORK *)actor)->state.map_flags |= 1;
    }
    if ((s8)actor->airborne == 0) {
        floorY = Obj_ground_height_get((u8 *)actor);
        if (floorY != actor->prevPos.y) {
            if ((s8)actor->pad75[0] == 0) {
                actor->pos = actor->prevPos;
                actor->fixed = actor->prevFixed;
                ((SHOT13_WORK *)actor)->state.map_flags |= 4;
            }
        } else {
            actor->pos.y = floorY;
            ((SHOT13_WORK *)actor)->prev_y_fixed = floorY << 16;
        }
        state->map_flags |= 2;
    }
    *(u16 *)&((SHOT13_WORK *)actor)->pitch = pitch;
}

#include "stage_vec_801162ec.h"

/* Adds this frame's hit sphere 0x28 above the actor, carrying the attack held at 0x108; hits
   taken are written to the word at 0xF8. */
void Shot13_hit_add(SHOT13_WORK *actor) {
    actor->state.hit_word = 0;
    *(StageVec801162EC *)&actor->state.hit_sphere_x = *(StageVec801162EC *)&actor->x;
    actor->state.hit_sphere_y -= 0x28;
    Hit_sphere_add(&actor->state.hit_sphere_x, 0x28, 0, 0x8000, actor->id, (s32 *)(&actor->state.hit_word),
                  actor->state.attack_power | 0x4080000, 0x800000, 0);
}

void Shot13_act_walk_tilt(SHOT_WORK *work);
void Shot13_act_walk_go(SHOT13_WORK *work);

/* Runs one routine while the object's step (byte 0xA) is 0 and another one after it. */
void Shot13_act_walk(SHOT_WORK *work) {
    if (work->step == 0) {
        Shot13_act_walk_tilt(work);
    } else {
        Shot13_act_walk_go(work);
    }
}

/* Walk step 0: raises the pitch by 0x20 a frame until it is 0xC0, then goes to the next step. */
void Shot13_act_walk_tilt(SHOT_WORK *actor) {
    s16 pitch;

    pitch = actor->pitch;
    if (pitch == 0xC0) {
        actor->step++;
        return;
    }
    actor->pitch = (s16) (pitch + 0x20);
}

/* Walk step 1: unless a wall or ledge takes over, moves forward, turning by 0x40 on some frames,
   and starts the chase if the player is seen. Picks a new action when the frame count runs out. */
void Shot13_act_walk_go(SHOT13_WORK *actor) {
    if (Shot13_obstacle_try(actor) == 0) {
        if (--actor->state.walk_timer == 0) {
            Shot13_act_pick(actor);
            return;
        }
        if ((rand() & 0xF) >= 10) {
            if (actor->state.turn_dir != 0) {
                actor->heading += 0x40;
            } else {
                actor->heading -= 0x40;
            }
            actor->heading &= 0xFFF;
        }
        Obj_move_by_heading(actor, actor->speed_x, actor->speed_y, actor->speed_z);
        Shot13_chase_try(actor);
    }
}

extern void Shot13_turn_back_set(u8 *);
extern void Shot13_attack_jump_set(SHOT13_WORK *);

/* Acts on the map result: a wall turns the actor back (returns 1), a change of floor height makes
   it leap (returns -1); otherwise returns 0. */
s32 Shot13_obstacle_try(SHOT13_WORK *actor) {
    if (actor->state.map_flags & 1) {
        Shot13_turn_back_set(actor);
        return 1;
    }
    if (actor->state.map_flags & 4) {
        Shot13_attack_jump_set(actor);
        return -1;
    }
    return 0;
}

#include "stage_back_8011650c.h"

/* Starts action 1, turning to the opposite heading. Also copies back the position from the start of
   the frame, which changes nothing here: the actor has not moved yet when an action calls this. */
void Shot13_turn_back_set(u8 *arg) {
    Actor_8011650C *actor = (Actor_8011650C *)arg;

    actor->pos = actor->prevPos;
    actor->fixed = actor->prevFixed;
    actor->step = 1;
    actor->state = 0;
    actor->heading = (actor->angle + 0x800) & 0xFFF;
}

extern u8 **Shot_param_tbl;

/* Starts the leap attack (action 5): plays sound 0x15C, throws the actor forward and up and
   takes its attack from byte 0xA of the shot kind's parameter row. */
void Shot13_attack_jump_set(SHOT13_WORK *actor) {
    u8 attack;

    actor->speed_x = 0x180;
    actor->speed_y = -0x200;
    actor->accel_y = 0x50;
    actor->pitch = 0xE80;
    Sound_call2(0x15C, &actor->x);
    actor->airborne = 1;
    Obj_move_by_heading(actor, actor->speed_x, actor->speed_y, actor->speed_z);
    actor->speed_y += (u16)actor->accel_y;
    attack = Shot_param_tbl[actor->kind][0xA];
    actor->act = 5;
    actor->step = 0;
    actor->state.attack_power = attack;
}

/* Action 1, turn: brings the pitch back to 0 and turns 0x40 a frame to the heading wanted at 0xD6,
   then picks a new action. */
void Shot13_act_turn(SHOT13_WORK *actor) {
    s16 *state = (s16 *)(&actor->state.bob_index);

    if (actor->heading == actor->state.target_heading) {
        Shot13_act_pick(actor);
    } else {
        if (actor->pitch != 0) {
            if (actor->pitch < 0x800) {
                actor->pitch -= 0x20;
            } else {
                actor->pitch += 0x20;
            }
            actor->pitch &= 0xFFF;
        }
        if (state[5] < actor->heading) {
            actor->heading -= 0x40;
        } else {
            actor->heading += 0x40;
        }
        actor->heading &= 0xFFF;
    }
}

/* Actions 2 and 3, wait: levels the pitch and counts down, then picks a new action. Only action 2
   starts a chase when the player is seen. */
void Shot13_act_wait(SHOT13_WORK *actor)
{
    SHOT13_STATE *state = &actor->state;

    if (actor->pitch != 0) {
        if (actor->pitch < 0x800) {
            actor->pitch -= 0x20;
        } else {
            actor->pitch += 0x20;
        }
        actor->pitch &= 0xFFF;
    }
    if (state->wait_timer == 0) {
        Shot13_act_pick(actor);
    } else {
        (state->wait_timer)--;
        if (actor->act == 2) {
            Shot13_chase_try(actor);
        }
    }
}

void Shot13_act_chase_turn(SHOT_WORK *work);
void Shot13_act_chase_walk(SHOT13_WORK *work);

/* Runs one routine while the object's step (byte 0xA) is 0 and another one after it. */
void Shot13_act_chase(SHOT_WORK *work) {
    if (work->step == 0) {
        Shot13_act_chase_turn(work);
    } else {
        Shot13_act_chase_walk(work);
    }
}

extern s32 Player_pos;

/* Chase step 0: turns toward the player by 0x80 a frame (the last turn can be nearly twice that);
   goes to the next step once no turn is left. */
void Shot13_act_chase_turn(SHOT_WORK *actor) {
    s16 turn;

    turn = Vec_turn_step(&actor->x, &Player_pos, actor->heading, 0x80);
    if ((turn << 0x10) != 0) {
        actor->heading = (s16) (((u16) actor->heading + turn) & 0xFFF);
        return;
    }
    actor->step++;
}

/* Chase step 1: runs straight on, rocking its pitch; leaps if the player is within 200 and within a
   quarter turn of its heading (the range given for the player's own heading is a full circle, so that
   never matters). Waits 30 frames (action 3) when the time is up, or when the player is outside that
   quarter turn and 500 or more away. */
void Shot13_act_chase_walk(SHOT13_WORK *actor) {
    u8 *player = Player_work;
    s32 Shot13_obstacle_try(SHOT13_WORK *actor);
    void Shot13_attack_jump_set(SHOT13_WORK *actor);

    if (Shot13_obstacle_try(actor) != 0) {
        return;
    }
    actor->pitch += (u16)actor->state.pitch_step;
    if (actor->pitch == 0x40) {
        actor->state.pitch_step = 0x20;
    }
    if (actor->pitch == 0x180) {
        actor->state.pitch_step = -0x20;
    }
    if (actor->state.chase_timer != 0) {
        (actor->state.chase_timer)--;
        Obj_move_by_heading(actor, actor->speed_x, actor->speed_y, actor->speed_z);
        if (Vec_facing_check_fixed(&actor->x_fixed, actor->heading, 0x400, player + 0x1C, Player_heading, 0x800) != 0) {
            if (actor->player_dist <= 0x9C40) {
                Shot13_attack_jump_set(actor);
            }
            return;
        }
        if (actor->player_dist <= 0x3D08F) {
            return;
        }
    }
    actor->state.wait_timer = 0x1E;
    actor->act = 3;
    actor->step = 0;
}

void Shot13_act_attack_jump_fly(SHOT13_WORK *work);
void Shot13_act_attack_jump_back(SHOT13_WORK *work);

/* Runs one routine while the object's step (byte 0xA) is 0 and another one after it. */
void Shot13_act_attack_jump(SHOT_WORK *work) {
    if (work->step == 0) {
        Shot13_act_attack_jump_fly(work);
    } else {
        Shot13_act_attack_jump_back(work);
    }
}

/* Leap step 0: flies under gravity (stopping forward at a wall). On touching the player (hit bit
   0x2000000, carried by the hit spheres of the player and of the player's shield weapon) it
   reverses heading and turns the attack off; on landing it waits 30 frames (action 3). */
void Shot13_act_attack_jump_fly(SHOT13_WORK *actor) {
    if (actor->state.map_flags & 1) {
        actor->speed_x = 0;
    }
    if (actor->airborne == 0) {
        actor->state.wait_timer = 0x1E;
        actor->state.attack_power = 0;
        actor->act = 3;
        actor->step = 0;
    } else if (actor->state.hit_word & 0x2000000) {
        actor->heading = ((u16)actor->heading + 0x800) & 0xFFF;
        actor->step++;
        actor->state.attack_power = 0;
    } else {
        Obj_move_by_heading(actor, actor->speed_x, actor->speed_y, actor->speed_z);
        actor->speed_y += (u16)actor->accel_y;
    }
}

/* Leap step 1: flies on in the reversed heading (stopping forward at a wall) until it lands, then
   waits 30 frames (action 3). */
void Shot13_act_attack_jump_back(SHOT13_WORK *actor) {
    if (actor->state.map_flags & 1) {
        actor->speed_x = 0;
    }
    if (actor->airborne == 0) {
        actor->state.wait_timer = 0x1E;
        actor->act = 3;
        actor->step = 0;
        return;
    }
    Obj_move_by_heading(actor, (s32) actor->speed_x, (s32) actor->speed_y, (s32) actor->speed_z);
    actor->speed_y = (s16) ((u16) actor->speed_y + (u16)actor->accel_y);
}

#include "stage_w3_pos8.h"

/* Action 6, death: tumbles until 8 frames pass, it hits a wall or it lands; then spawns a blast
   (effect kind 0x80), drops its pickups and goes to mode 2. */
void Shot13_act_die(SHOT13_WORK *actor) {
    u16 timer;
    s32 over;
    EFFECT80_WORK *effect;

    timer = actor->state.die_timer - 1;
    over = timer == 0;
    actor->pitch = ((u16)actor->pitch + 0x200) & 0xFFF;
    actor->state.die_timer = timer;
    if (actor->state.map_flags & 1) {
        over = 1;
    }
    if (actor->airborne == 0) {
        over = 1;
    }
    if (over) {
        effect = (u8 *)Effect_alloc();
        if (effect != 0) {
            effect->flags = 5;
            effect->kind = 0x80;
            effect->variant = 0;
            *(W3Pos8 *)&effect->pos_x = *(W3Pos8 *)&actor->x;
        }
        Obj_drops_spawn(actor, &actor->x);
        actor->mode = 2;
        actor->act = 0;
        actor->step = 0;
    } else {
        Obj_move_by_heading(actor, actor->speed_x, actor->speed_y, actor->speed_z);
        actor->speed_y += (u16)actor->accel_y;
    }
}

/* Gives the shot slot back. */
void Shot13_free(void) {
    ((void (*)())Shot_free)();
}

/* Entry: runs the mode routine. */
void Effect0F_main(EFFECT_WORK *obj) {
    Effect0F_mode_tbl[obj->mode](obj);
}

RODATA_FILE(06);
#include "stage_effect_init.h"
/* Mode 0: sets the sprite up by variant, which also picks the mode that runs it. */
void Effect0F_init(StageEffect *effect) {
    initStageEffect(effect);
}

void Effect_free(void *work);

/* Mode 1: each frame dims the colour by 0x20 a channel and grows by 8; freed when the count runs out. */
void Effect0F_play(StageEffect *effect) {
    if (--effect->phase.bytes.life_timer == 0) {
        Effect_free(effect);
    } else {
        effect->sprite_color += 0xFFDFDFE0;
        effect->size += 8;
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
    s16 size = effect->size;

    if (size <= 0) {
        Effect_free(effect);
    } else {
        effect->size = size - 8;
        effect->sprite_color -= effect->color_step;
    }
}

/* Mode 4: dims by 10 a channel and grows by byte 0xC each frame; freed when byte 9 has counted down. */
void Effect0F_resize_fade(StageEffect *effect) {
    if (effect->act == 0) {
        Effect_free(effect);
    } else {
        effect->sprite_color += 0xFFF5F5F6;
        effect->size += effect->xC;
        effect->act--;
    }
}

/* Entry: runs the mode routine. */
void Eve_work00_scroll_run(EVE_OBJ_WORK *obj) {
    Eve_work00_scroll_mode_tbl[obj->mode](obj);
}

#include "stage_event_tables.h"

/* Mode 0 of event work 0x00: finds model 0x50000 (closes itself if it is not loaded), keeps
 * the word at 0x24 of its two records at 0x18 and 0x1C for the play routine, and goes to
 * mode 1. */
void Eve_work00_scroll_init(EventTableWork *work) {
    extern s32 Eve_work00_first_record;
    extern s32 Eve_work00_second_record;
    s32 Model_find(s32);
    void Close_EVE_WORK(void *work);
    EventResource *res;

    res = (EventResource *)Model_find(0x50000);
    if (res == NULL) {
        Close_EVE_WORK(work);
        return;
    }
    res = (EventResource *)((u32)res & 0xFFFFFF);
    work->step++;
    Eve_work00_first_record = (s32)res->first;
    Eve_work00_second_record = (s32)res->second;
    work->firstData = res->first->data;
    work->secondData = res->second->data;
}

/* Mode 1: slides the texture coordinates in the two kept blocks one texel along u each
 * frame, starting again 64 texels back, and writes the same pair to four places in each
 * (probably the four faces of a scrolling surface). */
void Eve_work00_scroll_play(u8 *work)
{
    s32 i;
    u32 *prim;
    u32 first;
    u32 second;

    for (i = 0; i < 2; i++) {
        prim = ((u32 **)(work + 0x1C))[i];
        first = prim[0];
        second = prim[1];
        first += 0x10001;
        second += 0x10001;
        if (first > 0xC0C0FEBF) {
            first = 0xC080FE80;
            second = 0xC0BFFEBF;
        }
        prim[0] = first;
        prim[1] = second;
        prim[2] = first;
        prim[3] = second;
        prim[4] = first;
        prim[5] = second;
        prim[6] = first;
        prim[7] = second;
    }
}

/* Does nothing. */
void Eve_work00_scroll_mode2(void) {
}

/* Does nothing. */
void Eve_work00_scroll_mode3(void) {
}

/* Entry: runs the mode routine. */
void Eve_work02_main(EVE_OBJ_WORK *obj) {
    Eve_work02_mode_tbl[obj->mode](obj);
}

extern u8 Eve_work02_block_pos_tbl[][8];
extern s16 Stage_map_block_y_tbl[][6];

/* Looks up the map blocks at three fixed points, puts each at height -0x180 and gives them start
   delays of 0, 64 and 128 frames. It clears byte 8, the byte the entry picks the mode by, and counts up byte 4
   instead: as written the mode stays 0 unless something else changes byte 8, so this set-up runs again every
   frame and the blocks do not move. Probably a fault of the original. */
void Eve_work02_mode0(EVE_OBJ_WORK *work) {
    u32 i;

    for (i = 0; i < 3; i++) {
        ((u16 *)(&work->xC))[i] = Map_cell_get((void *)Eve_work02_block_pos_tbl[i]);
        ((s16 *)((u8 *)work + 0x14))[i] = 0x80;
        *((u8 *)work + i + 5) = i << 6;
        Stage_map_block_y_tbl[((u16 *)(&work->xC))[i]][0] = -0x180;
    }
    *(s32 *)&work->mode = 0;
    work->x4++;
}

s32 Map_cell_get(void *);

/* Waits for the player to stand in the cell of the first of the three blocks, then counts up byte 4. */
void Eve_work02_mode1(EVE_OBJ_WORK *work) {
    if (Map_cell_get(&Player_pos) == *(u16 *)&work->xC) {
        work->x4++;
    }
}

/* After its delay each of the three map blocks moves 3 units a frame between heights -0x180 and
   -0x300 (negative is up), then back. */
void Eve_work02_mode2(EVE_OBJ_WORK *work) {
    u32 i;

    for (i = 0; i < 3; i++) {
        if (*((u8 *)work + i + 5) != 0) {
            (*((u8 *)work + i + 5))--;
        } else {
            switch (*(s8 *)((u8 *)work + i + 8)) {
            case 0:
                Stage_map_block_y_tbl[((u16 *)(&work->xC))[i]][0] -= 3;
                if (Stage_map_block_y_tbl[((u16 *)(&work->xC))[i]][0] < -0x2FF) {
                    ((u8 *)work)[8 + i] = 1;
                }
                break;
            case 1:
                Stage_map_block_y_tbl[((u16 *)(&work->xC))[i]][0] += 3;
                if (Stage_map_block_y_tbl[((u16 *)(&work->xC))[i]][0] >= -0x180) {
                    ((u8 *)work)[8 + i] = 0;
                }
                break;
            }
        }
    }
}

/* Entry: runs the mode routine. */
void Eve_work0E_main(EVE_OBJ_WORK *obj) {
    Eve_work0E_mode_tbl[obj->mode](obj);
}

/* Clears the action, step and side bytes and goes to mode 1. Byte 0xA is the scroll offset and
   byte 0xB the direction. */
void Eve_work0E_init(EVE_OBJ_WORK *work) {
    work->act = 0;
    work->step = 0;
    work->xB = 0;
    work->mode++;
}

#include "stage_texture_scroll.h"
extern ScrollEntry Eve_work0E_scroll_tbl[];
extern u8 *Draw_buf_now;
s32 func_8007C8A8(void *, ScrollRect *, s32, s32);

/* While the variant's story flag is set, redraws a scrolling texture: copies the 64-row strip at the
   table's place to the 64 rows above it, wrapped by the offset, and the same at half size. Byte 0xC: 1 skips
   the half size copy, 2 skips the full one. The offset then moves by the table's speed; byte 0xB picks the way. */
void Eve_work0E_play(EVE_OBJ_WORK *work) {
    ScrollRect rect;
    s32 variant = work->variant;
    s32 scroll = work->step;
    ScrollMovePrim *prim;

    if (Sce_flag_test(Eve_work0E_scroll_tbl[variant].flag) == 0) {
        return;
    }
    if ((s8)work->xC != 2) {
        prim = (*(ScrollMovePrim **)0x1F800070)++;
        
        rect.x = Eve_work0E_scroll_tbl[variant].bigX;
        rect.y = Eve_work0E_scroll_tbl[variant].bigY + scroll;
        rect.w = 0x10;
        rect.h = 0x40 - scroll;
        func_8007C8A8(prim, &rect, Eve_work0E_scroll_tbl[variant].bigX, Eve_work0E_scroll_tbl[variant].bigY - 0x40);
        SCROLL_ADD_PRIM(Draw_buf_now + 0x88, prim);
        if (scroll != 0) {
            prim = (*(ScrollMovePrim **)0x1F800070)++;
            
            rect.y = Eve_work0E_scroll_tbl[variant].bigY;
            rect.h = scroll;
            func_8007C8A8(prim, &rect, Eve_work0E_scroll_tbl[variant].bigX, Eve_work0E_scroll_tbl[variant].bigY - scroll);
            SCROLL_ADD_PRIM(Draw_buf_now + 0x88, prim);
        }
    }
    scroll >>= 1;
    if ((s8)work->xC != 1) {
        prim = (*(ScrollMovePrim **)0x1F800070)++;
        
        rect.x = Eve_work0E_scroll_tbl[variant].smallX;
        rect.y = Eve_work0E_scroll_tbl[variant].smallY + scroll;
        rect.w = 8;
        rect.h = 0x20 - scroll;
        func_8007C8A8(prim, &rect, Eve_work0E_scroll_tbl[variant].smallX, Eve_work0E_scroll_tbl[variant].smallY - 0x20);
        SCROLL_ADD_PRIM(Draw_buf_now + 0x88, prim);
        if (scroll != 0) {
            prim = (*(ScrollMovePrim **)0x1F800070)++;
            
            rect.y = Eve_work0E_scroll_tbl[variant].smallY;
            rect.h = scroll;
            func_8007C8A8(prim, &rect, Eve_work0E_scroll_tbl[variant].smallX, Eve_work0E_scroll_tbl[variant].smallY - scroll);
            SCROLL_ADD_PRIM(Draw_buf_now + 0x88, prim);
        }
    }
    if (work->xB != 0) {
        work->step = (work->step + Eve_work0E_scroll_tbl[variant].speed) & 0x3F;
    } else {
        work->step = (work->step - Eve_work0E_scroll_tbl[variant].speed) & 0x3F;
    }
}

/* Entry: runs the mode routine. */
void Small_obj00_main(SMALL_OBJ_WORK *obj) {
    Small_obj00_mode_tbl[obj->mode](obj);
}

RODATA_FILE(07);
extern s32 *Small_obj00_zone_tbl[];
extern s8 Small_obj00_watch_list;
extern u8 Small_obj00_watch_object;
s32 Sce_flag_off(s32);

/* This file declares the area number as a 16-bit value. Here it is read as a signed byte
   through its address, which is how the original holds that address in a register. */
typedef struct {
    s8 number;
} AreaByte78B4;

/* Set-up of the object that follows the player across the map's zones: takes the zone list of this stage
   and area, sets "no zone yet", empties the watch list, clears one story flag picked by the stage number
   (its use is unknown), then runs the play routine at once. */
void Small_obj00_init(SMALL_OBJ00_WORK *watcher) {
    watcher->flags = 1;
    ((SMALL_OBJ00_WATCHER_WORK *)watcher)->unk_1D = -1;
    *(s8 *)&watcher->rotation[1] = -1;
    *(s32 *)&watcher->zone_list = Small_obj00_zone_tbl[((AreaByte78B4 *)&Game_stage_no)->number][Game_area_no];
    watcher->rotation[0] = 0;
    Small_obj00_watch_list = -1;
    Small_obj00_watch_object = 0xFF;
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
    watcher->mode = 1;
    Small_obj00_play(watcher);
}

extern s32 Shot_live_bits, Actor_live_bits, Small_obj_live_bits, Big_actor_live_bits;
extern u16 Player_pos_z;
extern s32 Small_obj00_old_big_actor_bits, Small_obj00_old_actor_bits, Small_obj00_old_shot_bits, Small_obj00_old_small_obj_bits;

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
void Small_obj00_play(SMALL_OBJ00_WATCHER_WORK *watcher) {
    SMALL_OBJ00_WATCHER_FROM_14 *work = &watcher->zone_list;
    MapArea_801179AC *area;
    WatchedObject_801179AC *watch;
    s32 n; /* the player's column first, a bit number later: one variable in the original */
    u32 m;
    u8 *found;
    s32 row;
    u8 *obj;

    for (area = (MapArea_801179AC *)watcher->zone_list; area->start != -1; area++) {
        if (area->id != (s8)((u8 *)work)[8]) {
            n = ((s16)*(u16 *)&Player_pos >> 9) - area->left;
            row = ((s16)*(u16 *)&Player_pos_z >> 9) - area->top;
            if ((u32)n < area->width && (u32)row < area->height) {
                if ((s8)((u8 *)work)[8] != -1) {
                    for (watch = WATCHED_801179AC; watch->object != 0xFF; watch++) {
                        switch (Obj_class_from_id(watch->object)) {
                        case 0x20:
                            LOOK_UP_801179AC(Actor_live_bits, Small_obj00_old_actor_bits);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_801179AC();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_801179AC ***)0x1F800058)[obj[2]][obj[4]](obj);
                            }
                            break;
                        case 0x40:
                            LOOK_UP_801179AC(Big_actor_live_bits, Small_obj00_old_big_actor_bits);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_801179AC();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_801179AC ***)0x1F80005C)[obj[2]][obj[4]](obj);
                            }
                            break;
                        case 0x60:
                            LOOK_UP_801179AC(Shot_live_bits, Small_obj00_old_shot_bits);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_801179AC();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_801179AC **)0x1F800060)[obj[2]](obj);
                            }
                            break;
                        case 0xE0:
                            LOOK_UP_801179AC(Small_obj_live_bits, Small_obj00_old_small_obj_bits);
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
                work->current_zone = area;
                watcher->mode = 2;
            }
        } else {
            for (watch = WATCHED_801179AC; watch->object != 0xFF; watch++) {
                switch (Obj_class_from_id(watch->object)) {
                case 0x20:
                    GONE_801179AC(Actor_live_bits, Small_obj00_old_actor_bits);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_801179AC();
                    }
                    break;
                case 0x40:
                    GONE_801179AC(Big_actor_live_bits, Small_obj00_old_big_actor_bits);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_801179AC();
                    }
                    break;
                case 0x60:
                    GONE_801179AC(Shot_live_bits, Small_obj00_old_shot_bits);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_801179AC();
                    }
                    break;
                case 0xE0:
                    GONE_801179AC(Small_obj_live_bits, Small_obj00_old_small_obj_bits);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_801179AC();
                    }
                    break;
                }
            }
        }
    }
    Small_obj00_old_actor_bits = Actor_live_bits;
    Small_obj00_old_big_actor_bits = Big_actor_live_bits;
    Small_obj00_old_shot_bits = Shot_live_bits;
    Small_obj00_old_small_obj_bits = Small_obj_live_bits;
}

u8 *Actor_alloc();
u8 *Big_actor_alloc();
u8 *Small_obj_alloc();

/* One thing an area creates when the player walks in. The list ends at id == -1. */
typedef struct {
    u8 obj_flags; /* flags byte of the new object; 0xFF ends the list */
    u8 kind;      /* which pool it comes from */
    u8 obj_kind, obj_variant, obj_x4, obj_x5, x6;
    u8 turn;
    s32 obj_word; /* bytes 0xC to 0xF of the new object */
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
void Small_obj00_zone_spawn(SMALL_OBJ00_WORK *self) {
    u8 *self_bytes = &self->zone_list;
    s32 i = 0;
    MapArea_80111CD0 *area = (MapArea_80111CD0 *)self->rotation[0];
    WatchedObject_80111CD0 *watch = (WatchedObject_80111CD0 *)&Small_obj00_watch_list;
    AreaSpawn_80111CD0 *spawn;
    UpdateActor *obj;

    for (spawn = area->spawns; (s8)spawn->obj_flags != -1; spawn++, i++) {
        if (Sce_flag_test(spawn->flag) == 0) {
            switch (spawn->kind) {
            case 0x20:
                obj = (UpdateActor *)Actor_alloc();
                if (obj != NULL) {
                    ((OBJ_WORK *)obj)->flags = spawn->obj_flags;
                    ((OBJ_WORK *)obj)->kind = spawn->obj_kind;
                    ((OBJ_WORK *)obj)->variant = spawn->obj_variant;
                    ((OBJ_WORK *)obj)->x4 = spawn->obj_x4;
                    ((OBJ_WORK *)obj)->x5 = spawn->obj_x5;
                    *(s32 *)&((OBJ_WORK *)obj)->xC = spawn->obj_word;
                    PLACE_80111CD0();
                    LIST_80111CD0();
                }
                break;
            case 0x40:
                obj = (UpdateActor *)Big_actor_alloc();
                if (obj != NULL) {
                    ((OBJ_WORK *)obj)->flags = spawn->obj_flags;
                    ((OBJ_WORK *)obj)->kind = spawn->obj_kind;
                    ((OBJ_WORK *)obj)->variant = spawn->obj_variant;
                    ((OBJ_WORK *)obj)->x4 = spawn->obj_x4;
                    ((OBJ_WORK *)obj)->x5 = spawn->obj_x5;
                    *(s32 *)&((OBJ_WORK *)obj)->xC = spawn->obj_word;
                    PLACE_80111CD0();
                    LIST_80111CD0();
                }
                break;
            case 0x60:
                obj = (UpdateActor *)Shot_alloc();
                if (obj != NULL) {
                    ((OBJ_WORK *)obj)->flags = spawn->obj_flags;
                    ((OBJ_WORK *)obj)->kind = spawn->obj_kind;
                    ((OBJ_WORK *)obj)->variant = spawn->obj_variant;
                    *(s32 *)&((OBJ_WORK *)obj)->xC = spawn->obj_word;
                    PLACE_80111CD0();
                    LIST_80111CD0();
                }
                break;
            case 0xE0:
                obj = (UpdateActor *)Small_obj_alloc();
                if (obj != NULL) {
                    ((OBJ_WORK *)obj)->flags = spawn->obj_flags;
                    ((OBJ_WORK *)obj)->kind = spawn->obj_kind;
                    ((OBJ_WORK *)obj)->variant = spawn->obj_variant;
                    *(s32 *)&((OBJ_WORK *)obj)->xC = spawn->obj_word;
                    *(ActorVector *)&((SMALL_OBJ_WORK *)obj)->x = spawn->pos;
                    /* 0x1C to 0x20 get the placed position; what they are depends on the kind of small object made. */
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
    self->mode = 1;
}

#include "stage_event_slot.h"
#include "stage_gte_macros.h"

typedef struct { s16 x, y, z, pad; } SVec_80118308;
typedef struct { s32 x, y, z, pad; } Vec_80118308;
typedef struct { s32 rotation[5]; s32 position[3]; } Matrix_80118308;
typedef struct {
    u8 flags;
    u8 pad1[2];
    u8 side;
    u8 pad4[4];
    u8 routine;
    u8 pad9[3];
    s8 facing;
    s8 step;
    u8 padE[0x22];
    s32 value;
    u8 pad34[4];
    SVec_80118308 pos;
    s32 color;
    s32 slot;
} Door_80118308;

/* Door: runs the mode routine, then unless story flag 0x7B0 is set draws the door dim and
   see-through while the player is seen behind it on screen. Doors numbered 0xA and, with flag
   0x606, 0x17 are not drawn. The byte at 0xD is the door's number. */
void Small_obj01_main(void *obj) {
    extern u8 Small_obj01_glow_tbl[];
    extern EventSlot Map_block_models[];
    s32 Sce_flag_test();
    s32 RotMatrixY();
    void ApplyMatrix();
    Door_80118308 *actor = obj;
    SVec_80118308 playerScreen;
    SVec_80118308 besideScreen;
    SVec_80118308 doorScreen;
    SVec_80118308 beside;
    Vec_80118308 offset;
    Vec_80118308 playerView;
    Vec_80118308 besideView;
    Vec_80118308 doorView;
    Matrix_80118308 turn;

    /* The routine table follows the sixteen glow levels at Small_obj01_glow_tbl. */
    (*(void (**)())&Small_obj01_glow_tbl[0x10 + actor->routine * 4])();
    if (actor->step == 0xA) {
        actor->flags &= 0xFD;
        Map_block_models[actor->slot].value = actor->value;
    }
    if (Sce_flag_test(0x606) != 0 && actor->step == 0x17) {
        actor->flags &= 0xFD;
    }
    if (Sce_flag_test(0x7B0) == 0) {
        beside.x = 0x100;
        beside.y = 0;
        beside.z = 0;
        turn.rotation[0] = 0x1000;
        turn.rotation[1] = 0;
        turn.rotation[2] = 0x1000;
        turn.rotation[3] = 0;
        turn.rotation[4] = 0x1000;
        ((void (*)(s32, void *))RotMatrixY)(((actor->facing << 10) + 0x800) + (actor->side << 11), &turn);
        ((void (*)(void *, void *, void *))ApplyMatrix)(&turn, &beside, &offset);
        beside.x = offset.x += actor->pos.x;
        beside.y = offset.y += actor->pos.y;
        beside.z = offset.z += actor->pos.z;
        gte_SetRotMatrix((Matrix_80118308 *)0x1F800008);
        gte_SetTransMatrix((Matrix_80118308 *)0x1F800008);
        gte_ldv0(&Player_pos);
        gte_rt();
        gte_stlvnl(&playerView);
        gte_rtps();
        gte_stsxy(&playerScreen);
        gte_ldv0(&beside);
        gte_rt();
        gte_stlvnl(&besideView);
        gte_rtps();
        gte_stsxy(&besideScreen);
        gte_ldv0(&actor->pos);
        gte_rt();
        gte_stlvnl(&doorView);
        gte_rtps();
        gte_stsxy(&doorScreen);
        if (doorView.x != besideView.x &&
            (doorView.z - besideView.z) * (playerView.x - besideView.x) /
                        (doorView.x - besideView.x) + besideView.z < playerView.z &&
            ((playerScreen.x < besideScreen.x && doorScreen.x < playerScreen.x) ||
             (besideScreen.x < playerScreen.x && playerScreen.x < doorScreen.x))) {
            actor->color = 0x2404040;
            return;
        }
    }
    actor->color = 0x808080;
}

#include "stage_event_slot.h"
extern EventSlot Map_block_models[];
s32 Model_find(s32);

/* Set-up of a door: model, facing in quarter turns from 0xC, the map block it stands on, and
   that block's model and the model with bit 0x1000 of its id cleared, kept to swap later. */
void Small_obj01_init(SMALL_OBJ01_WORK *obj) {
    s32 RotMatrixY();

    obj->flags |= 6;
    Obj_model_set(obj, (s32)(&obj->variant));
    obj->rotation[0] = 0x1000;
    obj->rotation[1] = 0;
    obj->rotation[2] = 0x1000;
    obj->rotation[3] = 0;
    obj->rotation[4] = 0x1000;
    ((void (*)(s32, void *))RotMatrixY)(obj->quarter_turns << 10, obj->rotation);
    obj->map_cell = Map_cell_get((u16 *)(&obj->x));
    obj->mode++;
    obj->shut_model = Map_block_models[obj->map_cell].value;
    obj->open_model = Model_find(*(s32 *)(obj->shut_model & 0xFFFFFF) & ~0x1000);
}

#include "stage_glow_pos.h"
extern s32 Prim_queue_count;
extern void *Prim_queue[];
extern u8 Small_obj01_glow_tbl[];

/* Shut door: with story flag 0x7B1, the player on its map block and its own flag (0x7E0 +
   number) clear, it starts to open. Door 4 of a variant above 0 also draws a pulsing quad
   while flag 0x7E1 is set. */
void Small_obj01_play(SMALL_OBJ01_WORK *obj) {
    GlowPos pos[7];
    s32 *prim;
    s32 word;

    if (Sce_flag_test(0x7B1) != 0 && obj->map_cell == Map_cell_get(&Player_pos) &&
        Sce_flag_test(obj->door_no + 0x7E0) == 0) {
        obj->mode = 2;
        obj->door_timer = 0x10;
        Sce_flag_on(0x7B2);
        Sound_call2(0x105, &obj->x);
    }
    if (obj->door_no == 4 && obj->variant != 0 && Sce_flag_test(0x7E1) != 0) {
        prim = *(s32 **)0x1F800070;
        Prim_queue[Prim_queue_count] = prim;
        *(s32 **)0x1F800070 = prim + 10;
        Prim_queue_count += 1;
        word = Small_obj01_glow_tbl[obj->act];
        obj->act = (obj->act + 1) & 0xF;
        word |= 0x2E000000;
        prim[1] = word;
        pos[0].x = 0x4F80;
        pos[0].y = -0x216;
        word = ((s32 *)pos)[0];
        pos[0].z = 0x2BF0;
        prim[2] = word;
        word = ((s32 *)pos)[1];
        prim[3] = 0x3EC0E0E0;
        prim[5] = 0x25E0FF;
        prim[7] = 0xFFE0;
        prim[9] = 0xFFFF;
        prim[6] = 0x20;
        prim[8] = 0;
        prim[4] = word;
    }
}

void Sound_call(s32, s32, s32);

/* Opening: narrows the door over 0x10 frames, then hides it, gives the map block the other
   model, plays sound 0x185 and clears flag 0x7B2. */
void Small_obj01_open(SMALL_OBJ01_WORK *obj) {
    obj->rotation[0] = 0x1000;
    obj->rotation[1] = 0;
    obj->rotation[2] = 0x1000;
    obj->rotation[3] = 0;
    obj->rotation[4] = 0x1000;
    *(s16 *)&obj->rotation[0] = obj->door_timer << 8;
    RotMatrixY(obj->quarter_turns << 10, obj->rotation);
    if (--obj->door_timer == 0) {
        obj->mode++;
        obj->flags &= 0xFD;
        Sound_call(0x185, 0, 0);
        Sce_flag_off(0x7B2);
        Map_block_models[obj->map_cell].value = obj->open_model;
    }
}

/* Mode 3, door open: starts closing when story flag 0x7B0 is set and 0x7B1 is clear, or, with 0x7B0 clear, when
   the player has left this door's map block (then also clears 0x7B1). Shows the half again at zero width with a
   16-frame count, sets flag 0x7B2 ("door moving"), plays sound 0x106 and goes to mode 4. */
void Small_obj01_open_wait(SMALL_OBJ01_WORK *work) {
    if (Sce_flag_test(0x7B0) != 0) {
        if (Sce_flag_test(0x7B1) == 0) {
        work->door_timer = 0x10;
        work->rotation[0] = 0x1000;
        work->rotation[1] = 0;
        work->rotation[2] = 0x1000;
        work->rotation[3] = 0;
        work->rotation[4] = 0x1000;
        *(s16 *)&work->rotation[0] = 0;
        work->mode++;
        RotMatrixY(work->quarter_turns << 0xA, work->rotation);
        work->flags |= 2;
        Sce_flag_on(0x7B2);
        Sound_call2(0x106, &work->x);
        }
    } else if (work->map_cell != Map_cell_get(&Player_pos)) {
        work->door_timer = 0x10;
        work->rotation[0] = 0x1000;
        work->rotation[1] = 0;
        work->rotation[2] = 0x1000;
        work->rotation[3] = 0;
        work->rotation[4] = 0x1000;
        *(s16 *)&work->rotation[0] = 0;
        work->mode++;
        RotMatrixY(work->quarter_turns << 0xA, work->rotation);
        work->flags |= 2;
        Sce_flag_on(0x7B2);
        Sound_call2(0x106, &work->x);
        Sce_flag_off(0x7B1);
    }
}

s32 RotMatrixY();
/* Door closing, one frame: the width (byte 0xB counts down from 16) grows from nothing back to nearly full,
   turned by the quarter turns at 0xC. After the last frame goes to the next mode, plays sound 0x186 and
   clears story flag 0x7B2, the "door moving" flag. */
void Small_obj01_close(SMALL_OBJ01_WORK *door) {
    door->rotation[0] = 0x1000;
    door->rotation[2] = 0x1000;
    door->rotation[4] = 0x1000;
    door->rotation[1] = 0;
    door->rotation[3] = 0;
    *(s16 *)&door->rotation[0] = (0x10 - door->door_timer) << 8;
    RotMatrixY(door->quarter_turns << 10, door->rotation);
    if (--door->door_timer == 0) {
        door->mode++;
        Sound_call(0x186, 0, 0);
        Sce_flag_off(0x7B2);
    }
}

#include "stage_event_slot.h"
extern EventSlot Map_block_models[];

/* Shut again: gives the map block its first model back and returns to mode 0. */
void Small_obj01_shut(SMALL_OBJ01_WORK *obj) {
    Map_block_models[obj->map_cell].value = obj->shut_model;
    obj->mode = 0;
}

extern s32 (*Small_obj05_mode_tbl[])();

/* Entry of small object kind 0x05, a container that can be broken open: runs the routine for
   its mode, then clears the hit word at 0x30. */
void Small_obj05_main(SMALL_OBJ05_WORK *obj) {
    Small_obj05_mode_tbl[obj->mode]();
    obj->hit_word = 0;
}

void Small_obj05_play(void *arg);

/* Sets up a breakable container: model 0, life 0x22 when the high bits of the variant are set
   and 0xA0 when not, flags 0xE at 0x2C. The halfword at 0x3E is kept at 0x46 as the story flag that
   breaking it may set. Runs the play routine at once. */
void Small_obj05_init(SMALL_OBJ05_WORK *obj) {
    SMALL_OBJ05_FROM_2C *state = &obj->work_flags;

    obj->rotation[0] = 0x1000;
    obj->rotation[1] = 0;
    obj->rotation[2] = 0x1000;
    obj->rotation[3] = 0;
    obj->rotation[4] = 0x1000;
    *(s32 *)&obj->work_flags = 0;
    obj->hit_word = 0;
    obj->matrix_z = 0;
    obj->flags |= 6;
    Obj_model_set(obj, 0);
    obj->color = 0x808080;
    obj->work_flags = 0xE;
    obj->mode = 1;
    obj->act = 0;
    *(s16 *)&obj->step = 0;
    if (obj->variant & 0xF0) {
        obj->box_life = 0x22;
    } else {
        obj->box_life = 0xA0;
    }
    obj->story_flag = (u16)obj->param;
    state->hit_word = 0;
    state->matrix_z = 0;
    Small_obj05_play(obj);
}

s32 Small_obj05_damage_take(SMALL_OBJ05_WORK *work);

typedef struct { u16 x, y, z, pad; } Vec16_80113FEC;

typedef struct {
    u8 kind, group, pad2, look;
    u8 pad4[5];
    u8 routine;
    u8 padA[0x2C - 0xA];
    u16 flags;
    s16 random;
    u8 matrix[8];
    Vec16_80113FEC pos;
    s32 color;
} Actor_80113FEC;

#define actor ((Actor_80113FEC *)arg)

/* One frame of a container: takes a hit, runs its action and, while it is live and unbroken,
   queues it as something solid for others to touch and gives it a hit sphere a little above its
   position. The high bits of the variant pick the sphere's words. */
void Small_obj05_play(void *arg) {
    extern void (*Small_obj05_act_tbl[])();
    extern s32 Small_obj05_sphere_attack_tbl[];
    extern s32 Small_obj05_sphere_group_tbl[];

    if (actor->flags & 8) {
        actor->color = 0x808080;
    }
    actor->random = ((s32 (*)(void))rand)();
    if (actor->flags & 2) {
        ((s32 (*)(void *))Small_obj05_damage_take)(actor);
    }
    Small_obj05_act_tbl[actor->routine](actor);
    if (actor->kind & 1) {
        if (actor->routine != 1) {
            ((void (*)(void *, s32, s32, s32))Obj_solid_add)(actor, 5, -1, 0);
        }
        if ((actor->kind & 1) && (actor->flags & 4)) {
            actor->pos.y -= 0x80;
            ((void (*)(void *, s32, s32, s32, s32, void *, s32, s32, s32))Hit_sphere_add)(
                &actor->pos, 0xA0, 0, Small_obj05_sphere_group_tbl[actor->look >> 4], actor->group,
                actor->matrix, Small_obj05_sphere_attack_tbl[actor->look >> 4], 0, 0x80);
            actor->pos.y += 0x80;
        }
    }
}
#undef actor

void Small_obj_free();

/* Mode 9: gives the small object slot back. */
void Small_obj05_free(void) {
    Small_obj_free();
}

/* Does nothing. */
void Small_obj05_act0(void) {
}

#include "stage_pop_item.h"

void Obj_drops_row_spawn(void *, void *, s32);
void Obj_riders_release(void *);
extern PopScale Small_obj05_swell_scale;

/* Breaking: flashes, makes an effect of kind 0x80, then swells for a few frames, frees itself and
   throws out its pickups. Variants with low digit 1 or 2 also set the story flag held at 0x46
   (low digit 1 takes pickup row 2). The scale it swells by is one shared value that is not set
   back afterwards. */
void Small_obj05_act_break(SMALL_OBJ05_WORK *obj) {
    SMALL_OBJ05_FROM_2C *state = &obj->work_flags;
    EFFECT80_WORK *effect;
    s32 contents;

    switch (obj->step) {
    case 0:
        obj->step = 1;
        obj->swell_timer = 1;
        obj->color = 0x808080;
        obj->work_flags &= 0xFFF7;
        Obj_riders_release(obj);
        effect = Effect_alloc();
        if (effect != 0) {
            effect->flags = 5;
            effect->kind = 0x80;
            effect->variant = 0x42;
            *(PopVec *)&effect->pos_x = *(PopVec *)&obj->x;
            effect->pos_y -= 0x80;
        }
    case 1:
        if (--obj->swell_timer != 0) {
            break;
        }
        obj->step = 2;
        obj->swell_timer = 1;
        obj->color = 0x2E808080;
    case 2:
        if (++obj->swell_timer == 5) {
            Small_obj_free(obj);
            contents = obj->variant & 0xF;
            if (contents == 1) {
                Obj_drops_row_spawn(obj, &obj->x, 2);
                Sce_flag_on(obj->story_flag);
            } else {
                if (contents == 2) {
                    Sce_flag_on(obj->story_flag);
                }
                Obj_drops_row_spawn(obj, &obj->x, state->random_bits & 1);
            }
        } else {
            obj->color += 0xFFDFDFE0;
            Small_obj05_swell_scale.x += obj->swell_timer * 0x14;
            Small_obj05_swell_scale.y = Small_obj05_swell_scale.z = Small_obj05_swell_scale.x;
            ScaleMatrix(obj->rotation, &Small_obj05_swell_scale);
        }
        break;
    }
}

/* Reads the hit word at 0x30. A hit with a bit of 0x1C000000 takes its amount off the life at
   0x44 and at 0 starts action 1; any other hit only plays a sound. Always returns 1. */
s32 Small_obj05_damage_take(SMALL_OBJ05_WORK *obj) {
    s32 damage = obj->hit_word & 0xFFFFFF;

    if (damage != 0) {
        if (obj->hit_word & 0x1C000000) {
            obj->box_life -= damage;
            if (obj->box_life <= 0) {
                obj->act = 1;
                *(s16 *)&obj->step = 0;
                obj->work_flags &= 0xFFFD;
                Sound_call2(0xA2, &obj->x);
            } else {
                Sound_call2(0xA0, &obj->x);
            }
            obj->color = 0xFFFFFF;
        } else {
            Sound_call2(0xA3, &obj->x);
        }
    }
    return 1;
}

typedef struct { s16 x, y, z, pad; } SVec_80119074;
typedef struct { s32 x, y, z, pad; } Vec_80119074;
typedef struct { s32 rotation[5]; s32 position[3]; } Matrix_80119074;
typedef struct {
    u8 flags;
    u8 pad1[2];
    u8 side;
    u8 pad4[4];
    u8 routine;
    u8 pad9[3];
    s8 facing;
    s8 step;
    u8 padE[0x22];
    s32 value;
    u8 pad34[4];
    SVec_80119074 pos;
    s32 color;
    s32 slot;
} Door_80119074;

/* Entry of one half of a two-part door. Variant 0xFF is not a half: it creates the halves for all
   the doors of the area and frees itself. A half runs the routine for its mode. Then, unless story flag 0x7B0 is set,
   it is drawn dim and see-through while the player is behind it as the camera sees it: farther away than
   the line from the door to a point 0x100 units to one side, and between the two on screen. */
void Small_obj21_main(void *work) {
    /* The routine table follows the props' offsets. */
    extern struct { s16 corners[8][2]; void (*routines[6])(); } Small_obj21_offset_tbl;
    s32 Sce_flag_test();
    s32 RotMatrixY();
    void ApplyMatrix();
    void Small_obj21_doors_spawn();
    Door_80119074 *door = work;
    SVec_80119074 playerScreen;
    SVec_80119074 besideScreen;
    SVec_80119074 doorScreen;
    SVec_80119074 beside;
    Vec_80119074 offset;
    Vec_80119074 playerView;
    Vec_80119074 besideView;
    Vec_80119074 doorView;
    Matrix_80119074 turn;

    if (door->side == 0xFF) {
        ((void (*)(void))Small_obj21_doors_spawn)();
        ((void (*)(void *))Small_obj_free)(door);
        return;
    }
    Small_obj21_offset_tbl.routines[door->routine](door);
    if (Sce_flag_test(0x7B0) == 0) {
        beside.x = 0x100;
        beside.y = 0;
        beside.z = 0;
        turn.rotation[0] = 0x1000;
        turn.rotation[1] = 0;
        turn.rotation[2] = 0x1000;
        turn.rotation[3] = 0;
        turn.rotation[4] = 0x1000;
        ((void (*)(s32, void *))RotMatrixY)(((door->facing << 10) + 0x800) + (door->side << 11), &turn);
        ((void (*)(void *, void *, void *))ApplyMatrix)(&turn, &beside, &offset);
        beside.x = offset.x += door->pos.x;
        beside.y = offset.y += door->pos.y;
        beside.z = offset.z += door->pos.z;
        gte_SetRotMatrix((Matrix_80119074 *)0x1F800008);
        gte_SetTransMatrix((Matrix_80119074 *)0x1F800008);
        gte_ldv0(&Player_pos);
        gte_rt();
        gte_stlvnl(&playerView);
        gte_rtps();
        gte_stsxy(&playerScreen);
        gte_ldv0(&beside);
        gte_rt();
        gte_stlvnl(&besideView);
        gte_rtps();
        gte_stsxy(&besideScreen);
        gte_ldv0(&door->pos);
        gte_rt();
        gte_stlvnl(&doorView);
        gte_rtps();
        gte_stsxy(&doorScreen);
        if (doorView.x != besideView.x &&
            (doorView.z - besideView.z) * (playerView.x - besideView.x) /
                        (doorView.x - besideView.x) + besideView.z < playerView.z &&
            ((playerScreen.x < besideScreen.x && doorScreen.x < playerScreen.x) ||
             (besideScreen.x < playerScreen.x && playerScreen.x < doorScreen.x))) {
            door->color = 0x2404040;
            return;
        }
    }
    door->color = 0x808080;
}

/* Mode 0: sets the value 2 in the flag byte, which makes the main program draw the object (the mode that
   ends the opening clears it), and goes on to mode 1. */
void Small_obj21_init(SMALL_OBJ_WORK *obj) {
    u8 state = obj->mode + 1;

    obj->flags |= 2;
    obj->mode = state;
}

/* Mode 1, door shut: when story flag 0x7B1 asks for a door to open and the player is on this door's map
   block (number at 0x44), starts mode 2 with a 16-frame count in byte 0xB, sets flag 0x7B2 ("door moving")
   and plays sound 0x105. The unused array is there for the match. */
void Small_obj21_play(SMALL_OBJ21_WORK *door) {
    s32 unused[14];

    if (Sce_flag_test(0x7B1) != 0 && door->map_cell == Map_cell_get((void *)&Player_pos)) {
        door->mode = 2;
        door->door_timer = 0x10;
        Sce_flag_on(0x7B2);
        Sound_call2(0x105, &door->x);
    }
}

/* Opening: narrows the door over 0x10 frames, then hides it, gives the map block the other
   model, plays sound 0x185 and clears flag 0x7B2. */
void Small_obj21_mode2(SMALL_OBJ21_WORK *obj) {
    obj->rotation[0] = 0x1000;
    obj->rotation[1] = 0;
    obj->rotation[2] = 0x1000;
    obj->rotation[3] = 0;
    obj->rotation[4] = 0x1000;
    *(s16 *)&obj->rotation[0] = obj->door_timer << 8;
    RotMatrixY(obj->quarter_turns << 10, obj->rotation);
    if (--obj->door_timer == 0) {
        obj->mode++;
        obj->flags &= 0xFD;
        Sound_call(0x185, 0, 0);
        Sce_flag_off(0x7B2);
        Map_block_models[obj->map_cell].value = obj->open_model;
    }
}

/* Mode 3, door open: starts closing when story flag 0x7B0 is set and 0x7B1 is clear, or, with 0x7B0 clear, when
   the player has left this door's map block (then also clears 0x7B1). Shows the half again at zero width with a
   16-frame count, sets flag 0x7B2 ("door moving"), plays sound 0x106 and goes to mode 4. */
void Small_obj21_mode3(SMALL_OBJ21_WORK *work) {
    if (Sce_flag_test(0x7B0) != 0) {
        if (Sce_flag_test(0x7B1) == 0) {
        work->door_timer = 0x10;
        work->rotation[0] = 0x1000;
        work->rotation[1] = 0;
        work->rotation[2] = 0x1000;
        work->rotation[3] = 0;
        work->rotation[4] = 0x1000;
        *(s16 *)&work->rotation[0] = 0;
        work->mode++;
        RotMatrixY(work->quarter_turns << 0xA, work->rotation);
        work->flags |= 2;
        Sce_flag_on(0x7B2);
        Sound_call2(0x106, &work->x);
        }
    } else if (work->map_cell != Map_cell_get(&Player_pos)) {
        work->door_timer = 0x10;
        work->rotation[0] = 0x1000;
        work->rotation[1] = 0;
        work->rotation[2] = 0x1000;
        work->rotation[3] = 0;
        work->rotation[4] = 0x1000;
        *(s16 *)&work->rotation[0] = 0;
        work->mode++;
        RotMatrixY(work->quarter_turns << 0xA, work->rotation);
        work->flags |= 2;
        Sce_flag_on(0x7B2);
        Sound_call2(0x106, &work->x);
        Sce_flag_off(0x7B1);
    }
}

/* Door closing, one frame: byte 0xB counts down from 16 and the width grows from 1/16 to full, turned by
   the quarter turns at 0xC. On the last frame goes to the next mode, plays sound 0x186 and clears story
   flag 0x7B2, the "door moving" flag. */
void Small_obj21_close(SMALL_OBJ21_WORK *door) {
    if (--door->door_timer == 0) {
        door->mode++;
        Sound_call(0x186, 0, 0);
        Sce_flag_off(0x7B2);
    }
    door->rotation[0] = 0x1000;
    door->rotation[2] = 0x1000;
    door->rotation[4] = 0x1000;
    door->rotation[1] = 0;
    door->rotation[3] = 0;
    *(s16 *)&door->rotation[0] = (0x10 - door->door_timer) << 8;
    RotMatrixY(door->quarter_turns << 10, door->rotation);
}

/* Shut again: gives the map block its first model back and returns to mode 0. */
void Small_obj21_mode5(SMALL_OBJ21_WORK *obj) {
    Map_block_models[obj->map_cell].value = obj->shut_model;
    obj->mode = 0;
}

#include "stage_prop_pair_801196c0.h"

#define SCRATCH_801196C0 ((AreaScratch_801196C0 *)0x1F800040)

/* Finds the door list of the loaded stage and area, then looks at every map block of the area: where the
   block's model is on the list, creates two small objects there, the halves of a door, and gives the pair
   the next number from a running count.
   Each half keeps the block's own model and a second one for the mode routines to swap in. */
void Small_obj21_doors_spawn(void) {
    extern PropList_801196C0 Small_obj21_door_tbl[];
    extern Offset_801196C0 Small_obj21_offset_tbl[][2];
    extern u8 Game_door_count;
    extern s16 Stage_map_block_z_tbl[][6];
    Vec16_801196C0 pos;
    s32 i, n, x, cell;
    s32 left, right, top, bottom;
    s32 y, pairNo, model;
    Prop_801196C0 *props = (Prop_801196C0 *)1;
    s32 found = 0;
    Object_801196C0 *half;

    for (i = 0; Small_obj21_door_tbl[i].area != 0xFF; i++) {
        if (((s8 *)&Game_stage_no)[0] == Small_obj21_door_tbl[i].area && ((s8 *)&Game_stage_no)[1] == Small_obj21_door_tbl[i].room) {
            props = Small_obj21_door_tbl[i].props;
            found = 1;
            break;
        }
    }
    if (found) {
        pairNo = *(u8 *)&Game_door_count;
        left = SCRATCH_801196C0->u0;
        right = SCRATCH_801196C0->u1;
        top = SCRATCH_801196C0->v0;
        bottom = SCRATCH_801196C0->v1;
        for (y = top; y < bottom; y++) {
            for (x = left; x < right; x++) {
                cell = (SCRATCH_801196C0->cells + (x - left))[(y - top) * SCRATCH_801196C0->width];
                if (cell > 0) {
                    model = *((s32 *)Map_block_models[cell].value);
                    n = 0;
                    do {
                        if (props[n].model == model) {
                            for (i = 0; i < 2; i++) {
                                half = ((Object_801196C0 *(*)(void))Small_obj_alloc)();
                                if (half != NULL) {
                                    half->kind = 5;
                                    half->routine = 0x21;
                                    half->stage = i;
                                    ((void (*)(void *, void *))Obj_model_set)(half, &half->stage);
                                    half->side = props[n].parts[i];
                                    half->group = pairNo;
                                    pos = *(Vec16_801196C0 *)(0x8015C000 + cell * 12);
                                    half->x = (((Vec16_801196C0 *)(0x8015C000 + cell * 12))->x + props[n].x) + Small_obj21_offset_tbl[half->side][half->stage].x;
                                    half->z = Small_obj21_offset_tbl[half->side][half->stage].z + (Stage_map_block_z_tbl[cell][0] + props[n].z);
                                    half->y = Stage_map_block_y_tbl[cell][0] + props[n].y;
                                    half->matrix[0] = 0x1000;
                                    half->matrix[1] = 0;
                                    half->matrix[2] = 0x1000;
                                    half->matrix[3] = 0;
                                    half->matrix[4] = 0x1000;
                                    ((void (*)(s32, void *))RotMatrixY)(half->side << 10, half->matrix);
                                    half->cell = cell;
                                    half->model = ((s32 *)Map_block_models[cell].value);
                                    half->image = ((s32 (*)(s32))Model_find)(props[n].image);
                                }
                            }
                            pairNo++;
                            ((Count_801196C0 *)&Game_door_count)->value++;
                        }
                        n++;
                    } while (props[n].image != 0);
                }
            }
        }
    }
}

#undef SCRATCH_801196C0

typedef struct { s16 x, y, z, pad; } SVec_80119A5C;
typedef struct { s32 x, y, z, pad; } Vec_80119A5C;
typedef struct { s32 rotation[5]; s32 position[3]; } Matrix_80119A5C;
typedef struct {
    u8 flags;
    u8 pad1[2];
    u8 side;
    u8 pad4[4];
    u8 routine;
    u8 pad9[3];
    s8 facing;
    s8 step;
    u8 padE[0x22];
    s32 value;
    u8 pad34[4];
    SVec_80119A5C pos;
    s32 color;
    s32 slot;
} Door_80119A5C;

/* Entry of one half of a two-part door. Variant 0xFF is not a half: it creates the halves for all
   the doors of the area and frees itself. A half runs the routine for its mode. Then, unless story flag 0x7B0 is set,
   it is drawn dim and see-through while the player is behind it as the camera sees it: farther away than
   the line from the door to a point 0x200 units to one side, and between the two on screen. */
void Small_obj2F_main(void *work) {
    /* The routine table follows the props' offsets. */
    extern struct { s16 offsets[2][4]; void (*routines[6])(); } Small_obj2F_offset_tbl;
    s32 Sce_flag_test();
    s32 RotMatrixY();
    void ApplyMatrix();
    void Small_obj2F_doors_spawn();
    Door_80119A5C *door = work;
    SVec_80119A5C playerScreen;
    SVec_80119A5C besideScreen;
    SVec_80119A5C doorScreen;
    SVec_80119A5C beside;
    Vec_80119A5C offset;
    Vec_80119A5C playerView;
    Vec_80119A5C besideView;
    Vec_80119A5C doorView;
    Matrix_80119A5C turn;

    if (door->side == 0xFF) {
        ((void (*)(void))Small_obj2F_doors_spawn)();
        ((void (*)(void *))Small_obj_free)(door);
        return;
    }
    Small_obj2F_offset_tbl.routines[door->routine](door);
    if (Sce_flag_test(0x7B0) == 0) {
        beside.x = -0x200;
        beside.y = 0;
        beside.z = 0;
        turn.rotation[0] = 0x1000;
        turn.rotation[1] = 0;
        turn.rotation[2] = 0x1000;
        turn.rotation[3] = 0;
        turn.rotation[4] = 0x1000;
        ((void (*)(s32, void *))RotMatrixY)((door->facing << 10) + 0x800, &turn);
        ((void (*)(void *, void *, void *))ApplyMatrix)(&turn, &beside, &offset);
        beside.x = offset.x += door->pos.x;
        beside.y = offset.y += door->pos.y;
        beside.z = offset.z += door->pos.z;
        gte_SetRotMatrix((Matrix_80119A5C *)0x1F800008);
        gte_SetTransMatrix((Matrix_80119A5C *)0x1F800008);
        gte_ldv0(&Player_pos);
        gte_rt();
        gte_stlvnl(&playerView);
        gte_rtps();
        gte_stsxy(&playerScreen);
        gte_ldv0(&beside);
        gte_rt();
        gte_stlvnl(&besideView);
        gte_rtps();
        gte_stsxy(&besideScreen);
        gte_ldv0(&door->pos);
        gte_rt();
        gte_stlvnl(&doorView);
        gte_rtps();
        gte_stsxy(&doorScreen);
        if (doorView.x != besideView.x &&
            (doorView.z - besideView.z) * (playerView.x - besideView.x) /
                        (doorView.x - besideView.x) + besideView.z < playerView.z &&
            ((playerScreen.x < besideScreen.x && doorScreen.x < playerScreen.x) ||
             (besideScreen.x < playerScreen.x && playerScreen.x < doorScreen.x))) {
            door->color = 0x2404040;
            return;
        }
    }
    door->color = 0x808080;
}

/* Mode 0: sets the value 2 in the flag byte, which makes the main program draw the object (the mode that
   ends the opening clears it), and goes on to mode 1. */
void Small_obj2F_init(SMALL_OBJ_WORK *obj) {
    u8 state = obj->mode + 1;

    obj->flags |= 2;
    obj->mode = state;
}

/* Mode 1, door shut: when story flag 0x7B1 asks for a door to open and the player is on this door's map
   block (number at 0x44), starts mode 2 with a 16-frame count in byte 0xB, sets flag 0x7B2 ("door moving")
   and plays sound 0x105. The unused array is there for the match. */
void Small_obj2F_play(SMALL_OBJ2F_WORK *door) {
    s32 unused[14];

    if (Sce_flag_test(0x7B1) != 0 && door->map_block == Map_cell_get((void *)&Player_pos)) {
        door->mode = 2;
        door->door_count = 0x10;
        Sce_flag_on(0x7B2);
        Sound_call2(0x105, &door->x);
    }
}

/* Opening: narrows the door over 0x10 frames, then hides it, gives the map block the other
   model, plays sound 0x185 and clears flag 0x7B2. */
void Small_obj2F_open(SMALL_OBJ2F_WORK *obj) {
    obj->rotation[0] = 0x1000;
    obj->rotation[1] = 0;
    obj->rotation[2] = 0x1000;
    obj->rotation[3] = 0;
    obj->rotation[4] = 0x1000;
    *(s16 *)&obj->rotation[0] = obj->door_count << 8;
    RotMatrixY(obj->quarter_turns << 10, obj->rotation);
    if (--obj->door_count == 0) {
        obj->mode++;
        obj->flags &= 0xFD;
        Sound_call(0x185, 0, 0);
        Sce_flag_off(0x7B2);
        Map_block_models[obj->map_block].value = obj->open_model;
    }
}

/* Mode 3, door open: starts closing when story flag 0x7B0 is set and 0x7B1 is clear, or, with 0x7B0 clear, when
   the player has left this door's map block (then also clears 0x7B1). Shows the half again at zero width with a
   16-frame count, sets flag 0x7B2 ("door moving"), plays sound 0x106 and goes to mode 4. */
void Small_obj2F_mode3(SMALL_OBJ2F_WORK *work) {
    if (Sce_flag_test(0x7B0) != 0) {
        if (Sce_flag_test(0x7B1) == 0) {
        work->door_count = 0x10;
        work->rotation[0] = 0x1000;
        work->rotation[1] = 0;
        work->rotation[2] = 0x1000;
        work->rotation[3] = 0;
        work->rotation[4] = 0x1000;
        *(s16 *)&work->rotation[0] = 0;
        work->mode++;
        RotMatrixY(work->quarter_turns << 0xA, work->rotation);
        work->flags |= 2;
        Sce_flag_on(0x7B2);
        Sound_call2(0x106, &work->x);
        }
    } else if (work->map_block != Map_cell_get(&Player_pos)) {
        work->door_count = 0x10;
        work->rotation[0] = 0x1000;
        work->rotation[1] = 0;
        work->rotation[2] = 0x1000;
        work->rotation[3] = 0;
        work->rotation[4] = 0x1000;
        *(s16 *)&work->rotation[0] = 0;
        work->mode++;
        RotMatrixY(work->quarter_turns << 0xA, work->rotation);
        work->flags |= 2;
        Sce_flag_on(0x7B2);
        Sound_call2(0x106, &work->x);
        Sce_flag_off(0x7B1);
    }
}

/* Door closing, one frame: byte 0xB counts down from 16 and the width grows from 1/16 to full, turned by
   the quarter turns at 0xC. On the last frame goes to the next mode, plays sound 0x186 and clears story
   flag 0x7B2, the "door moving" flag. */
void Small_obj2F_close(SMALL_OBJ2F_WORK *door) {
    if (--door->door_count == 0) {
        door->mode++;
        Sound_call(0x186, 0, 0);
        Sce_flag_off(0x7B2);
    }
    door->rotation[0] = 0x1000;
    door->rotation[2] = 0x1000;
    door->rotation[4] = 0x1000;
    door->rotation[1] = 0;
    door->rotation[3] = 0;
    *(s16 *)&door->rotation[0] = (0x10 - door->door_count) << 8;
    RotMatrixY(door->quarter_turns << 10, door->rotation);
}

/* Shut again: gives the map block its first model back and returns to mode 0. */
void Small_obj2F_block_restore(SMALL_OBJ2F_WORK *obj) {
    Map_block_models[obj->map_block].value = obj->shut_model;
    obj->mode = 0;
}

extern u8 Game_door_count;
extern s16 Stage_map_block_z_tbl[][6];

typedef struct { s16 x, y, z, pad; } Vec16_8011A09C;

typedef struct {
    s32 image;
    s32 model;
    s16 x, y, z;
    u8 parts[2];
} Prop_8011A09C;

typedef struct { u8 area, room; Prop_8011A09C *props; } PropList_8011A09C;

typedef struct {
    u8 u0, v0, u1, v1;
    u16 width, height;
    s16 *cells;
} AreaScratch_8011A09C;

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
} Object_8011A09C;

typedef struct { u8 value; } Count_8011A09C;

typedef struct { s16 x, z; } Offset_8011A09C;

#define SCRATCH_8011A09C ((AreaScratch_8011A09C *)0x1F800040)

/* Finds the door list of the loaded stage and area, then looks at every map block of the area: where the
   block's model is on the list, creates two small objects there, the halves of a door, and gives the pair
   the next number from a running count.
   A list entry gives each half a variant (high 4 bits) and a quarter turn (low 4 bits).
   Each half keeps the block's own model and a second one for the mode routines to swap in. */
void Small_obj2F_doors_spawn(void) {
    extern PropList_8011A09C Small_obj2F_door_tbl[];
    extern Offset_8011A09C Small_obj2F_offset_tbl[];
    Vec16_8011A09C pos;
    s32 i, n, x, cell;
    s32 left, right, top, bottom;
    s32 y, pairNo, model;
    Prop_8011A09C *props = (Prop_8011A09C *)1;
    s32 found = 0;
    Object_8011A09C *half;

    for (i = 0; Small_obj2F_door_tbl[i].area != 0xFF; i++) {
        if (((s8 *)&Game_stage_no)[0] == Small_obj2F_door_tbl[i].area && ((s8 *)&Game_stage_no)[1] == Small_obj2F_door_tbl[i].room) {
            props = Small_obj2F_door_tbl[i].props;
            found = 1;
            break;
        }
    }
    if (found) {
        pairNo = *(u8 *)&Game_door_count;
        left = SCRATCH_8011A09C->u0;
        right = SCRATCH_8011A09C->u1;
        top = SCRATCH_8011A09C->v0;
        bottom = SCRATCH_8011A09C->v1;
        for (y = top; y < bottom; y++) {
            for (x = left; x < right; x++) {
                cell = (SCRATCH_8011A09C->cells + (x - left))[(y - top) * SCRATCH_8011A09C->width];
                if (cell > 0) {
                    model = *((s32 *)Map_block_models[cell].value);
                    n = 0;
                    do {
                        if (props[n].model == model) {
                            for (i = 0; i < 2; i++) {
                                half = ((Object_8011A09C *(*)(void))Small_obj_alloc)();
                                if (half != NULL) {
                                    half->kind = 5;
                                    half->routine = 0x2F;
                                    half->stage = props[n].parts[i] >> 4;
                                    ((void (*)(void *, void *))Obj_model_set)(half, &half->stage);
                                    half->side = props[n].parts[i] & 0xF;
                                    half->group = pairNo;
                                    pos = *(Vec16_8011A09C *)(0x8015C000 + cell * 12);
                                    half->x = (((Vec16_8011A09C *)(0x8015C000 + cell * 12))->x + props[n].x) + Small_obj2F_offset_tbl[half->side].x;
                                    half->z = Small_obj2F_offset_tbl[half->side].z + (Stage_map_block_z_tbl[cell][0] + props[n].z);
                                    half->y = Stage_map_block_y_tbl[cell][0] + props[n].y;
                                    half->matrix[0] = 0x1000;
                                    half->matrix[1] = 0;
                                    half->matrix[2] = 0x1000;
                                    half->matrix[3] = 0;
                                    half->matrix[4] = 0x1000;
                                    ((void (*)(s32, void *))RotMatrixY)(half->side << 10, half->matrix);
                                    half->cell = cell;
                                    half->model = ((s32 *)Map_block_models[cell].value);
                                    half->image = ((s32 (*)(s32))Model_find)(props[n].image);
                                }
                            }
                            pairNo++;
                            ((Count_8011A09C *)&Game_door_count)->value++;
                        }
                        n++;
                    } while (props[n].image != 0);
                }
            }
        }
    }
}
#undef SCRATCH_8011A09C

void *Small_obj_alloc_at(s32);
/* Spawns a small object of kind 0 in the highest free slot, then closes itself. */
void Eve_work21_main(EVE_OBJ_WORK *work) {
    s32 i;
    SMALL_OBJ_WORK *slot;

    for (i = 0x1F; i >= 0; i--) {
        slot = Small_obj_alloc_at(i);
        if (slot != NULL) {
            slot->flags = 1;
            slot->kind = 0;
            break;
        }
    }
    Close_EVE_WORK(work);
}

