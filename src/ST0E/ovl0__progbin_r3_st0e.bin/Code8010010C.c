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
#include "rock_neo/small_obj_kinds.h"
#include "stage_channel_pair.h"
#include "stage_wide_face_anim.h"
#include "stage_actor_update.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*Scene19_step_tbl[])(u8 *);
extern void (*Actor37_act_stand_attack_step_tbl[])(u8 *);
extern void (*Actor3E_mode_tbl[])(u8 *);
extern void (*Shot13_mode_tbl[])(u8 *);
extern void (*Shot1C_topple_mode_tbl[])(u8 *);
extern void (*Shot1E_mode_tbl[])(u8 *);
extern void (*Small_obj00_mode_tbl[])(u8 *);
extern void (*Small_obj16_mode_tbl[])(u8 *);
extern void (*Small_obj17_variant_tbl[])(u8 *);
extern void (*Small_obj17_lift_mode_tbl[])(u8 *);
extern void (*Small_obj17_floor_mode_tbl[])(u8 *);
extern void (*Small_obj17_floor_act_tbl[])(u8 *);
extern void (*Small_obj17_swing_act_tbl[])(u8 *);
extern void (*Small_obj08_variant_tbl[])(u8 *);
extern void (*Small_obj08_signal_mode_tbl[])(u8 *);
extern void (*Small_obj08_panel_mode_tbl[])(u8 *);
extern void (*Effect18_mode_tbl[])(u8 *);
extern void (*Eve_work0E_mode_tbl[])(u8 *);
extern void (*Eve_work13_mode_tbl[])(u8 *);
extern void (*Eve_work13_act_tbl[])(u8 *);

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

#include "types.h"
#include "stage_area_tex.h"
s32 Sce_flag_test(s32);
void Obj_list_create();
void Area_look_load();
void Area_map_set();
extern u8 Player_weapon_mode[];
extern s8 Game_area_no;
extern s8 Game_exit_item_on;
extern u8 Game_exit_stage_no;
extern u8 Game_exit_area_no;
extern s8 Area_change_pos_from_list;
extern s32 Stage_area_map_tbl[];
extern s32 Stage_obj_list_tbl[];
extern s32 Stage_area_exit_tbl[];
typedef struct { u8 pad[0x28]; } AreaRow;
extern AreaRow Stage_area_light_tbl[];
typedef struct { u8 pad[8]; } AreaRect;
extern AreaRect Stage_block_look_tbl[];
extern s32 Stage_area_block_look_index_tbl[];
extern AreaTex Map_area_grids[];

/* Sets up an area of the stage: the map grid and block table in scratch memory, the exit table, the object list,
   the block looks, the on-screen map and the area routine's step. Sets Player_weapon_mode. When byte 0x78 of
   Game_work is set and story flag 0x1E is clear, sets the exit stage and area to 0xC and 0. */
void Stage_area_enter(void) {
    PictureScratch *scratch = (PictureScratch *)0x1F800040;
    u8 width, height, u, v;
    s32 image;
    s32 address = 0x8015C000;
    s8 *area;

    width = Map_area_grids[Game_area_no].w;
    scratch->width = width;
    height = Map_area_grids[Game_area_no].h;
    scratch->height = height;
    u = Map_area_grids[Game_area_no].u;
    scratch->u0 = u;
    v = Map_area_grids[Game_area_no].v;
    scratch->u1 = width + u;
    scratch->v0 = v;
    scratch->v1 = height + v;
    image = Map_area_grids[Game_area_no].clut;
    scratch->address = address;
    Player_weapon_mode[0] = 1;
    scratch->image = image;
    if (Game_exit_item_on != 0 && !Sce_flag_test(0x1E)) {
        Game_exit_stage_no = 0xC;
        Game_exit_area_no = 0;
    }
    area = &Game_area_no;
    *(s32 *)0x1F800050 = Stage_area_exit_tbl[*area];
    Obj_list_create(Stage_obj_list_tbl[*area], Area_change_pos_from_list);
    Area_look_load(&Stage_block_look_tbl[Stage_area_block_look_index_tbl[*area]], &Stage_area_light_tbl[*area]);
    Area_map_set(Stage_area_map_tbl[*area]);
    Stage_area_step_reset();
}

extern s32 Sce_area_step;

/* Puts the area routine back at step 0. */
void Stage_area_step_reset(void) {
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

void Sce_event_start(s32);
void Sce_exit_lock_set();
extern s16 Lift_arrived;

/* Routine of area 0 (story phase 3). Exit 3 is locked until story flag 0x43 is set; then flag 0x1E starts
   scene 0x19. The first step also clears the word that says a lift has arrived. Story flag
   0x7B0 starts scene 0 instead. */
void St0E_area0_phase3_run(SCE_AREA_WORK *area) {
    if (Sce_flag_test(0x7B0)) {
        Sce_event_start(0);
        return;
    }
    switch (area->step) {
    case 0:
        Lift_arrived = 0;
        area->step = 1;
        break;
    case 1:
        if (Sce_flag_test(0x43)) {
            area->step = 3;
        } else {
            Sce_exit_lock_set(3, 1, 0);
            area->step = 2;
        }
        break;
    case 2:
        if (Sce_flag_test(0x43)) {
            Sce_exit_lock_set(3, 0, 0);
            area->step = 3;
        }
        break;
    case 0xFF:
        break;
    case 3:
        if (Sce_flag_test(0x1E)) {
            Sce_event_start(0x19);
            area->step = 0xFF;
        }
        break;
    }
}

s32 Sce_flag_test(s32);
void Sce_event_start(s32);

/* Area routine of an area with nothing of its own: starts scene 0 while story flag
 * 0x7B0 is set, which the exit code does when a flagged exit is taken. */
void St0E_area1_phase3_run(void) {
    if (Sce_flag_test(0x7B0) != 0) {
        Sce_event_start(0);
    }
}

s32 Sce_flag_test(s32);
void Sce_event_start(s32);

/* Area routine of an area with nothing of its own: starts scene 0 while story flag
 * 0x7B0 is set, which the exit code does when a flagged exit is taken. */
void St0E_area2_phase3_run(void) {
    if (Sce_flag_test(0x7B0) != 0) {
        Sce_event_start(0);
    }
}

s32 Sce_flag_test(s32);
void Sce_event_start(s32);

/* Area routine of an area with nothing of its own: starts scene 0 while story flag
 * 0x7B0 is set, which the exit code does when a flagged exit is taken. */
void St0E_area0_phase4_run(void) {
    if (Sce_flag_test(0x7B0) != 0) {
        Sce_event_start(0);
    }
}

s32 Sce_flag_test(s32);
void Sce_event_start(s32);

/* Area routine of an area with nothing of its own: starts scene 0 while story flag
 * 0x7B0 is set, which the exit code does when a flagged exit is taken. */
void St0E_area1_phase4_run(void) {
    if (Sce_flag_test(0x7B0) != 0) {
        Sce_event_start(0);
    }
}

s32 Sce_flag_test(s32);
void Sce_event_start(s32);

/* Area routine of an area with nothing of its own: starts scene 0 while story flag
 * 0x7B0 is set, which the exit code does when a flagged exit is taken. */
void St0E_area2_phase4_run(void) {
    if (Sce_flag_test(0x7B0) != 0) {
        Sce_event_start(0);
    }
}

/* Scene 0x19: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene19_main(SCENE_WORK *scene) {
    Scene19_step_tbl[scene->step](scene);
}

extern u8 Sound_fade_bits;
extern s16 Screen_fade_state;
extern void *Sce_camera_script;
extern u8 Scene19_start_actor_tbl[][0x14];
extern u8 Scene19_start_camera[];
extern u8 Scene19_run_camera[];
extern u8 Scene19_cue_tbl[];
extern u8 Scene19_run_cue_list[];
extern s32 Player_work;
void Obj_work_flag_change();
void Screen_fade_start();
void Sound_fade_request();
s32 Sce_skip_check();
void Sce_camera_move();
void Sce_cue_update();
s32 Pl_control_take_try(u8 *);
void Cd_xa_play();
s32 Cd_reading_check();
void Sce_camera_start();
void Sce_actor_spawn();
void Sce_cue_reset();

/* Scene 0x19, step 0: waits until the player can be taken over, fades the sound, starts the scripted
   camera, spawns a big actor (slot 0) and a small object (slot 1), plays the XA sound and
   then sets the main cue list going. */
void Scene19_cue_start(void *arg) {
    SCENE_WORK *scene = arg;

    switch (scene->substep) {
    case 0:
        if (((s32 (*)(void *))Pl_control_take_try)((void *)&Player_work) != 0) {
            ((void (*)(s32))Sound_fade_request)(0x10);
            scene->substep++;
        }
        break;
    case 1:
        if (*(u8 *)&Sound_fade_bits == 0) {
            *(u8 *)&Player_work &= 0xFC;
            ((void (*)(s32, s32))Obj_work_flag_change)(0x56, 5);
            ((void (*)(s32, s32))Obj_work_flag_change)(0x28, 0x80);
            ((void (*)(s32, s32, s32))Sce_camera_start)(0, 0, 0);
            scene->xA = 2;
            *(s32 *)((u8 *)&scene->timer) = 0;
            *(void **)&Sce_camera_script = Scene19_start_camera;
            scene->cue = Scene19_cue_tbl;
            ((void (*)(void *))Sce_actor_spawn)(&Scene19_start_actor_tbl[0]);
            ((void (*)(void *))Sce_actor_spawn)(&Scene19_start_actor_tbl[1]);
            ((void (*)(void))Sce_camera_move)();
            ((void (*)(void))Sce_cue_update)();
            scene->substep++;
        }
        break;
    case 2:
        if (*(s16 *)&Screen_fade_state == 0) {
            scene->substep++;
        }
        ((void (*)(void))Sce_camera_move)();
        ((void (*)(void))Sce_cue_update)();
        break;
    case 3:
        ((void (*)(s32))Cd_xa_play)(0x20000016);
        ((void (*)(s32))Screen_fade_start)(1);
        ((void (*)(void))Sce_camera_move)();
        ((void (*)(void))Sce_cue_update)();
        scene->substep++;
        break;
    case 4:
        if (((s32 (*)(void))Cd_reading_check)() != 0 && *(s16 *)&Screen_fade_state == 0) {
            ((void (*)(void))Sce_cue_reset)();
            *(void **)&Sce_camera_script = Scene19_run_camera;
            scene->cue = Scene19_run_cue_list;
            scene->substep = 0;
            scene->xA &= 3;
            scene->step++;
        }
        ((void (*)(void))Sce_camera_move)();
        ((void (*)(void))Sce_cue_update)();
        break;
    }
    if (((s32 (*)(void))Sce_skip_check)() != 0) {
        scene->xA |= 1;
    }
}

void Screen_fade_start();
s32 Sce_skip_check();
void Sce_camera_move();
void Sce_cue_update();

/* Scene 0x19, step 1: runs the routine of the current cue until the shot number is 0xFF or a skip
   is asked for, now or already during step 0; then fades and goes to the next step. A skip also puts the
   slot 1 object in mode 2 if it is still there. */
void Scene19_cue_run(SCENE_WORK *scene) {
    if (scene->shot == 0xFF) {
        Screen_fade_start(0x14);
        scene->substep = 0;
        scene->step++;
    } else {
        (*(void (**)(u8 *))(scene->cue + 4))(scene);
        if (scene->xA == 3) {
            ((OBJ_WORK *)scene->actors[1])->mode = 2;
            Screen_fade_start(8);
            scene->substep = 0;
            scene->step++;
        } else if (Sce_skip_check()) {
            if (scene->xA & 2) {
                ((OBJ_WORK *)scene->actors[1])->mode = 2;
            }
            Screen_fade_start(8);
            scene->substep = 0;
            scene->step++;
        }
    }
    Sce_camera_move();
    Sce_cue_update();
}

void Cd_xa_control();
void Sound_fade_request();
void Sce_phase_advance();
void Sce_karma_add();
void Big_actor_free();
void Draw_scale_1();
void Camera_reset();
void Obj_work_flag_change();
void Sce_flag_on();
void Pl_control_return(void *);
extern s32 Player_work;
extern s16 Screen_fade_state;
extern u8 Camera_mode;

/* Scene 0x19, step 2: once the fade is done, frees the big actor, gives camera and player back, then
   sets flag 0x528, adds deed 0xD, advances the story phase and ends the scene. */
void Scene19_end(SCENE_WORK *scene) {
    if (Screen_fade_state == 0) {
        switch (scene->substep) {
        case 0:
            Big_actor_free(scene->actors[0]);
            scene->substep++;
            break;
        case 1:
            Cd_xa_control(0, 1, 0);
            Draw_scale_1();
            Camera_mode = 1;
            Camera_reset();
            Pl_control_return(&Player_work);
            *(u8 *)&Player_work |= 3;
            scene->substep++;
            break;
        case 2:
            Obj_work_flag_change(0x56, 0xA);
            Sce_flag_on(0x528);
            Sce_karma_add(0xD);
            Sce_phase_advance();
            Sound_fade_request(0x20);
            scene->active = 0;
            Screen_fade_start(2);
            break;
        }
    }
    if (scene->xA != 0) {
        Sce_camera_move();
        Sce_cue_update();
    }
}

void Sound_call2(s32, void *);

/* Cue routine: by frame of the cue, starts actions 1 to 3 of the slot 0 actor, puts the slot 1 object
   in mode 2 at 0xCD, and plays sound 0x90 at the slot 0 actor on six frames. */
void Scene19_cue_0_0(SCENE_WORK *scene) {
    OBJ_WORK *big;

    switch (scene->cue_time) {
    case 0x5:
        big = scene->actors[0];
        big->act = 1;
        big->step = 0;
        break;
    case 0x43:
        big = scene->actors[0];
        big->act = 2;
        big->step = 0;
        break;
    case 0x8D:
        big = scene->actors[0];
        big->act = 3;
        big->step = 0;
        break;
    case 0xCD:
        scene->xA &= 1;
        ((OBJ_WORK *)scene->actors[1])->mode = 2;
        break;
    case 0x9:
    case 0x19:
    case 0x29:
    case 0x39:
    case 0x48:
    case 0x55:
        big = scene->actors[0];
        Sound_call2(0x90, &big->x);
        break;
    }
}

/* Does nothing. */
void Scene19_cue_0_1(void) {
}

/* Cue routine: at frame 0x1E of the cue starts action 4 of the slot 0 actor. */
void Scene19_cue_0_2(SCENE_WORK *scene) {
    OBJ_WORK *big;

    if (scene->cue_time == 0x1E) {
        big = (void *)scene->actors[0];
        big->act = 4;
        big->step = 0;
    }
}

/* Cue routine: at frame 0 starts action 5 of the slot 0 actor with its animation held (byte 0xD);
   at frame 0x32 lets it run. */
void Scene19_cue_0_3(SCENE_WORK *scene) {
    OBJ_WORK *big;

    if (scene->cue_time == 0) {
        big = scene->actors[0];
        big->act = 5;
        big->step = 0;
        big->xD++;
    }
    if (scene->cue_time == 0x32) {
        big = scene->actors[0];
        big->xD = 0;
    }
}

extern void (*Big_actor05_r6_act_tbl[])(u8 *);

/* Runs the action (byte 9), steps the animation unless byte 0xD holds it, then steps the two
   texture animations. */
void Big_actor05_r6_main(BIG_ACTOR05_R6_WORK *actor) {
    WideFaceAnim *face = (WideFaceAnim *)((u8 *)actor + 0x500);

    Big_actor05_r6_act_tbl[actor->act](actor);
    if (actor->anim_hold == 0) {
        Obj_anim_step((UpdateActor *)actor);
    }
    Big_actor05_r6_uv_step(actor, face);
}

void Obj_anim_set(void *, s32, s32);
void Obj_model_set(u8 *, s32);

/* Action 0: set-up. Heading by variant, size, model, first animation and texture script; holds the
   animation (byte 0xD). */
void Big_actor05_r6_act_init(BIG_ACTOR05_R6_WORK *actor) {
    u32 i;
    u8 *channels = (ChannelPair *)((u8 *)actor + 0x500);

    actor->flags |= 2;
    actor->pitch = 0;
    if (actor->variant == 0) {
        actor->heading = 0xC00;
    } else {
        actor->heading = 0x800;
    }
    *(s32 *)&actor->scale_x = 0x02000200;
    actor->roll = 0;
    *(s32 *)&actor->scale_z = 0x200;
    actor->color = 0;
    for (i = 0; i < 0x18; i++) {
        *(s16 *)((u8 *)actor + i * 8 + 0x186) = 0x4210;
    }
    actor->part21_color |= 0x8000;
    Obj_model_set(actor, 0);
    Obj_anim_set(actor, 0, 0);
    Big_actor05_r6_face_start((s32)actor, channels, 0);
    actor->part4_hidden = 0;
    actor->part7_hidden = 0;
    ((s8 *)actor)[0x143] = -1;
    ((s8 *)actor)[0x147] = -1;
    ((s8 *)actor)[0x14B] = -1;
    ((s8 *)actor)[0x14F] = -1;
    actor->step = 0;
    actor->anim_hold++;
}

#include "stage_placement.h"

/* Action 1: with animation 2, moves 3 a frame along X (variant 0) or Z. */
void Big_actor05_r6_act_walk(BIG_ACTOR05_R6_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 2, 0);
        actor->anim_hold = 0;
        actor->step++;
    }
    if (actor->variant == 0) {
        ((PlaceVec *)(&actor->x))->x += 3;
    } else {
        ((PlaceVec *)(&actor->x))->z += 3;
    }
    *(PlaceVec *)&actor->prev_x = *(PlaceVec *)&actor->x;
    *(PlaceBlock *)&actor->prev_x_fixed = *(PlaceBlock *)&actor->x_fixed;
    *(PlaceVec *)&actor->prev_pitch = *(PlaceVec *)&actor->pitch;
}

extern s32 Scene_cue_time;

/* Action 2: animation 0x10; picks texture script 1 when the cue's frame count is 0x4B. */
void Big_actor05_r6_act2(OBJ_WORK *actor) {
    ChannelPair *channels = (ChannelPair *)((u8 *)actor + 0x500);

    if (actor->step == 0) {
        Obj_anim_set(actor, 0x10, 0);
        actor->step++;
    }
    if (Scene_cue_time == 0x4B) {
        Big_actor05_r6_face_start((s32)actor, channels, 1);
    }
}

extern s32 Scene_cue_time;

/* Action 3: animation 0x11; picks texture scripts 2, 3 and 4 at cue frames 0xBF, 0xC9 and 0xCD. */
void Big_actor05_r6_act3(BIG_ACTOR05_R6_WORK *actor) {
    u8 *channels;

    channels = (u8 *)actor + 0x500;
    if (actor->step == 0) {
        Obj_anim_set(actor, 0x11, 0);
        actor->part4_hidden = -1;
        actor->part7_hidden = -1;
        actor->part_pulse_18 = 0;
        actor->part_pulse_19 = 0;
        actor->step++;
    }
    switch (Scene_cue_time) {                           /* irregular */
    case 0xBF:
        Big_actor05_r6_face_start((s32) actor, channels, 2);
        return;
    case 0xC9:
        Big_actor05_r6_face_start((s32) actor, channels, 3);
        return;
    case 0xCD:
        Big_actor05_r6_face_start((s32) actor, channels, 4);
        actor->part_pulse_20 = 0;
        actor->part_pulse_21 = 0;
        return;
    }
}

/* Action 4: animation 0x12 with texture script 5. */
void Big_actor05_r6_act4(OBJ_WORK *actor) {
    ChannelPair *channels = (ChannelPair *)((u8 *)actor + 0x500);

    if (actor->step == 0) {
        Obj_anim_set(actor, 0x12, 0);
        Big_actor05_r6_face_start((s32)actor, channels, 5);
        actor->step++;
    }
}

extern s32 Scene_work[];

/* Action 5: animation 0x14, turned by variant; switches among texture scripts 6, 7 and 8 at set
   frames of the cue. */
void Big_actor05_r6_act5(BIG_ACTOR05_R6_WORK *actor) {
    s32 *scene = Scene_work;
    u8 *channels = (ChannelPair *)((u8 *)actor + 0x500);

    if (actor->step == 0) {
        if (actor->variant == 0) {
            actor->heading = 0x100;
        } else {
            actor->heading = 0x400;
        }
        Obj_anim_set(actor, 0x14, 0);
        actor->part7_hidden = 0;
        actor->part4_hidden = 0;
        ((s8 *)actor)[0x14B] = -1;
        ((s8 *)actor)[0x147] = -1;
        ((s8 *)actor)[0x143] = -1;
        ((s8 *)actor)[0x14F] = -1;
        Big_actor05_r6_face_start((s32)actor, channels, 8);
        actor->step++;
    }
    switch (scene[4]) {
    case 0x1E:
    case 0xA0:
        Big_actor05_r6_face_start((s32)actor, channels, 6);
        break;
    case 0x46:
    case 0x7C:
        Big_actor05_r6_face_start((s32)actor, channels, 7);
        break;
    case 0x5A:
    case 0x8C:
        Big_actor05_r6_face_start((s32)actor, channels, 8);
        break;
    }
}

extern s32 Big_actor05_r6_first_face_tbl[];
extern s32 Big_actor05_r6_second_face_tbl[];

/* Starts face script pair N: rewinds both tracks and points them at entry N of the two script
 * tables. The first argument is not used. */
void Big_actor05_r6_face_start(s32 unused, ChannelPair *face, s32 script_no) {
    face->first.timer = 0;
    face->first.step = 0;
    face->second.timer = 0;
    face->second.step = 0;
    face->second.current = -1;
    face->first.current = -1;
    face->firstScript = Big_actor05_r6_first_face_tbl[script_no];
    face->secondScript = Big_actor05_r6_second_face_tbl[script_no];
}

s32 Uv_cell_offset(s32, s32, s32, s32);
void Model_part_uv_copy(void *, s32, s32);

/* Steps the two frame lists (0x3FFF holds, 0x7FFF loops) and copies the new UVs to the model part
   whose frame changed. */
void Big_actor05_r6_uv_step(OBJ_WORK *actor, WideFaceAnim *face) {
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
                      Uv_cell_offset(face->track[0].frame, 0x2A, 0x33, 6));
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
                      Uv_cell_offset(face->track[1].frame, 0x2A, 0x33, 6));
    }
    face->track[1].prevFrame = face->track[1].frame;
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
extern u8 **Actor_param_tbl;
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

RODATA_FILE(01);
extern s32 Moji_flag;
void Hit_sphere_add(void *, s32, s32, s32, s32, void *, s32, s32, s32);
s32 Actor35_full_check(ACTOR35_WORK *arg0);
s32 Actor35_front_check(ACTOR35_WORK *actor);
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
} TalkState_8010148C;

/* Variant 0: an object the player examines that hands something over. actor[8] is the step: set up,
   wait to be examined, hold the player, open (skipped once emptied), give, close, let the player go.
   Byte 0xD says what: 0 only shows message byte 0xE; 1 message 0; bit 0x80 money (low 7 bits and byte 0xE);
   else thing number 0xE (-1 is nothing). Byte 0xC + 0x400 is the story flag set when money or a thing is given.
   `kind` and `item` are one-byte variables also tested as whole numbers, which keeps the stack frame. */
void Actor35_give_run(ACTOR35_WORK *actor) {
    TalkState_8010148C *state = (TalkState_8010148C *)(&actor->state_flags);
    PLAYER_WORK *player = (u8 *)&Player_work;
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
        if (((s32 (*)(void *))Pl_control_take_try)(player) != 0) {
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
        if (!(*(s32 *)&Moji_flag & 0x08000000)) {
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
        ((void (*)(void *))Pl_control_return)(player);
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
s16  Angle_turn_step(s16, s16, s16);
void Vec_offset_by_heading(OFS *, s16, s16, s32, s32);
s32  MojiTaskExec2(s32, s32);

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

#include "stage_effect_vec.h"
extern u8 Player_aim_point[];
extern s32 Player_pos;
extern s32 Obj_aim_bearing_flags(u8 *, u8 *, s16 *, u8 *);

/* Returns 0 when the player is behind the actor, else 1. First stores the actor's and the player's
   points that the view test compares. */
s32 Actor35_front_check(ACTOR35_WORK *actor) {
    u8 out[16];
    s16 shifts[4];

    *(EffectVecS *)&actor->aim_x = *(EffectVecS *)&actor->joint_x;
    *(EffectVecS *)Player_aim_point = *(EffectVecS *)&Player_pos;
    shifts[0] = 2;
    shifts[1] = 9;
    shifts[2] = 4;
    if (Obj_aim_bearing_flags(actor, (u8 *)&Player_work, shifts, out) & 0x10) {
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
    void Sound_call2(s32, void *);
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

extern void (*Actor35_r1_mode_tbl[])(u8 *);

/* Keeps the position and angles of the last frame, then runs the routine of the mode. */
void Actor35_r1_main(OBJ_WORK *actor) {
    *(PlaceVec *)&actor->prev_x = *(PlaceVec *)&actor->x;
    *(PlaceBlock *)&actor->prev_x_fixed = *(PlaceBlock *)&actor->x_fixed;
    *(PlaceVec *)&actor->prev_pitch = *(PlaceVec *)&actor->pitch;
    actor->color = 0x4200;
    Actor35_r1_mode_tbl[actor->mode](actor);
}

void Actor35_r1_play();
extern u8 Actor35_r1_body_box[];

/* Sets model, size, body box and life (from the kind's parameter row), goes to mode 1 and runs it once. */
void Actor35_r1_init(OBJ_WORK *actor) {
    s32 life;

    actor->pitch = 0;
    actor->roll = 0;
    actor->flags |= 2;
    Obj_model_set(actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x200;
    life = Actor_param_tbl[actor->kind][8];
    actor->mode = 1;
    actor->color = 0x4210;
    actor->airborne = 1;
    actor->body_box = Actor35_r1_body_box;
    actor->examine_box = Actor35_r1_body_box;
    actor->anim_no = 0;
    actor->life = life;
    actor->life_max = life;
    actor->life_before = life;
    Obj_anim_set(actor, 0, 0);
    actor->speed_y = 0;
    actor->speed_x = 0;
    actor->speed_z = 0;
    actor->accel_y = 0x30;
    Actor35_r1_play(actor);
}

typedef struct {
    u8 active;      /* 0x00 */
    u8 pad01;
    u8 kind;        /* 0x02 */
    u8 variant;     /* 0x03 */
    u8 pad04[8];
    u8 count;       /* 0x0C */
    u8 pad0D[7];
    ActorVector pos;    /* 0x14 */
    u8 pad1C[0x1C];
    ActorVector start;  /* 0x38 */
} Effect_801021D4;

typedef struct {
    u8 pad00[8];
    u8 routine, step;   /* 0x08 */
    u8 pad0A[0x17A];
    void *target;       /* 0x184 */
} Player_801021D4;

/* An examinable object. Once its X position is above 0 it bursts (blast, pieces, shot kind 0x2A) and
   goes to mode 2. While story flag 0x60C is set it moves and falls until it lands (byte 9). Byte 0xA
   runs the examine: when examined it shows message 0x1A. Nothing seen here sets step 1. */
void Actor35_r1_play(UpdateActor *actor) {
    extern u8 Actor35_trigger_box[];
    s32 Map_trigger_run();
    s32 MojiTaskExec2(s32, s32);
    s32 Obj_move_by_heading(void *, s16, s16, s16);
    u8 *Shot_alloc();
    u8 *Effect_alloc();
    s32 Obj_map_collide();
    void Obj_riders_release(u8 *);
    void Effect11_ring_spawn();
    Player_801021D4 *player = (Player_801021D4 *)&Player_work;
    Effect_801021D4 *effect;
    s32 ground;

    if (actor->pos.x > 0) {
        effect = (Effect_801021D4 *)Effect_alloc();
        if (effect != NULL) {
            effect->active = 5;
            effect->kind = 0x80;
            effect->variant = 0x40;
            effect->start = *(ActorVector *)((u8 *)actor + 0x188);
        }
        ((void (*)(s32, s32, s32, void *))Effect11_ring_spawn)(0, 1, 2, (u8 *)actor + 0x188);
        ((void (*)(s32, s32, s32, void *))Effect11_ring_spawn)(0, 2, 2, (u8 *)actor + 0x188);
        ((void (*)(s32, s32, s32, void *))Effect11_ring_spawn)(0, 3, 4, (u8 *)actor + 0x188);
        effect = (Effect_801021D4 *)Shot_alloc();
        if (effect != NULL) {
            effect->active = 1;
            effect->kind = 0x2A;
            effect->variant = 1;
            effect->pos = actor->pos;
            effect->count = 3;
        }
        Obj_riders_release((u8 *)actor);
        actor->routine = 2;
        return;
    }
    if (Sce_flag_test(0x60C)) {
        if (actor->step == 0) {
            Obj_move_by_heading(actor, actor->forward, actor->rise, 0);
            actor->rise += *(u16 *)&((OBJ_WORK *)actor)->accel_y;
            Obj_map_collide(actor);
            ground = Obj_ground_height_get((u8 *)actor);
            if (ground - actor->prevPos.y < 0x10) {
                actor->pos.y = ground;
                actor->fixed.y = ground << 16;
                actor->airborne = 0;
                actor->step = 1;
                Sound_call2(0x187, &actor->pos);
            }
        } else {
            Obj_move_by_heading(actor, actor->forward, actor->rise, 0);
            Obj_map_collide(actor);
        }
    }
    Obj_anim_step(actor);
    ((OBJ_WORK *)actor)->body_box = Actor35_trigger_box;
    Map_trigger_run(actor);
    ((OBJ_WORK *)actor)->body_box = Actor35_r1_body_box;
    Obj_solid_add(actor, 1, 0, 0);
    if (actor->step != 0) {
        if (Obj_ground_height_get((u8 *)actor) != actor->prevPos.y) {
            actor->rise += 0xC;
        } else if (actor->rise != 0) {
            Sound_call2(0x187, &actor->pos);
            actor->rise = 0;
        }
    }
    switch (actor->padA[0]) {
    case 0:
        if (player->target == actor) {
            player->target = NULL;
            actor->padA[0] = 2;
        }
        break;
    case 1:
        if (Pl_control_take_try((u8 *)player)) {
            player->routine = 3;
            player->step = 0;
            actor->padA[0]++;
        }
        break;
    case 2:
        if (!(Moji_flag & 0x8000000)) {
            MojiTaskExec2(0, 0x1A);
            actor->padA[0] = 3;
        }
        break;
    case 3:
        if (!(Moji_flag & 0x8000000)) {
            player->target = NULL;
            actor->padA[0] = 0;
        }
        break;
    }
}

void Actor_free();
extern s32 Player_examine_obj;

/* Mode 2: drops the player's examine pointer if it is this actor, then frees the actor. */
void Actor35_r1_free(s32 actor) {
    if (Player_examine_obj == actor) {
        Player_examine_obj = 0;
    }
    Actor_free();
}

extern void (*Actor37_mode_tbl[])();
s32 rand();

typedef struct { s16 x, y, z, pad; } Vec16_8010254C;
typedef struct { s32 x, y, z, pad; } Vec32_8010254C;

typedef struct {
    s8 red, green, blue, sounding;
} Glow_8010254C;

typedef struct {
    u8 pad0[8];
    u32 hit;
} Work_8010254C;

typedef struct {
    u8 flags;
    u8 pad1[2];
    u8 kind;
    u8 pad4[4];
    u8 state;
    u8 pad9[0xB];
    Vec16_8010254C pos;
    Vec32_8010254C fixed;
    Vec16_8010254C prevPos;
    Vec32_8010254C prevFixed;
    u8 pad44[0x10];
    Vec16_8010254C angle, prevAngle;
    Glow_8010254C glow;
    u8 pad68[0x15E - 0x68];
    s16 color;
    u8 pad160[0x1DA - 0x160];
    s16 noise;
    u8 pad1DC[0x348 - 0x1DC];
    Work_8010254C work;
} Actor_8010254C;

/* One frame: remember the old position and angles, draw a random number for
   the frame and run the current mode. Variant 2 also plays a sound when its red
   colour level leaves or returns to 0, is hidden once it has faded out, and
   flashes when hit. */
void Actor37_main(Actor_8010254C *actor) {
    Work_8010254C *work = &actor->work;
    Glow_8010254C *glow = &actor->glow;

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
s32 Vec_turn_step(s32, void *, s16, s32);
s32 Vec_facing_check_fixed(void *, s32, s32, void *, s32, s32);
s32 Sight_probe_check(s32, s32);
void Actor37_ground_step(ACTOR37_WORK *arg0);
s32 Hit_side_calc(void *, void *, s32, s32);
void ApplyMatrix(void *, void *, void *);
extern void (*Actor37_act_tbl[])(void *);

typedef struct { s16 x, y, z, pad; } Vec16_801028BC;
typedef struct { s32 x, y, z, pad; } Vec32_801028BC;

/* Three bytes at actor + 0x64. What they hold is not known yet. */
typedef struct {
    u8 x0, x1;
    s8 x2;
} Turn_801028BC;

/* At actor + 0xC4. Bits of `flags` used here: 0x02 the two extra hit boxes are
   on, 0x08 the player is touching it this frame, 0x10 it is being knocked back. */
typedef struct {
    u8 pad0[4];
    u16 x4;
    u8 flags;
    u8 x7;
} Body_801028BC;

/* At actor + 0x1D8: how the latest hits add up. `taken` runs down by one a
   frame, `cooldown` is the time left before a light hit counts again. */
typedef struct {
    u16 taken;
    u8 pad2[2];
    u8 hits;
    u8 cooldown;
} Hurt_801028BC;

/* At actor + 0x348: the hit box given to the engine and what came back from
   it. The low 24 bits of `hit` are the damage taken this frame. */
typedef struct {
    Vec16_801028BC pos;
    s32 hit;
    u8 padC[4];
    u8 x10[8];
    s32 x18;
    u8 pad1C[4];
    u8 x20[0x1A];
    s16 x3A;
    u8 x3C, x3D;
    s8 x3E;
} Touch_801028BC;

typedef struct {
    u8 flags, x1, kind, variant;
    u8 pad4[4];
    u8 routine, step, stage, xB;
    u8 padC[3];
    u8 xF;
    u8 pad10[4];
    Vec16_801028BC pos;
    Vec32_801028BC fixed;
    u8 pad2C[0x44 - 0x2C];
    s16 speed, rise;
    u8 pad48[0x56 - 0x48];
    s16 angle;
    u8 pad58[0x64 - 0x58];
    Turn_801028BC turn;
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
    Body_801028BC body;
    u8 padCC[0x15E - 0xCC];
    /* 0x15E */ s16 color;
    u8 pad160[0x180 - 0x160];
    Vec16_801028BC x180;
    u8 pad188[8];
    Vec16_801028BC part1;
    u8 pad198[8];
    Vec16_801028BC part2;
    u8 pad1A8[0x1D8 - 0x1A8];
    Hurt_801028BC hurt;
    u8 pad1DE[0x228 - 0x1DE];
    u8 m228[0x40];
    u8 m268[0x40];
    u8 pad2A8[0x348 - 0x2A8];
    Touch_801028BC touch;
} Actor_801028BC;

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
    Actor_801028BC *actor = arg;
    Touch_801028BC *touch = &actor->touch;
    Body_801028BC *body = &actor->body;
    Hurt_801028BC *hurt = &actor->hurt;
    Turn_801028BC *turn = &actor->turn;
    u8 *player = (u8 *)&Player_work;
    s32 damage;
    s32 angle;
    Vec16_801028BC in;
    Vec32_801028BC out;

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

s32 Obj_move_by_heading(void *, s16, s16, s16);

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
} Actor_80103710;
typedef struct {
    u8 pad00[0x3A];
    s16 turn;
} Work_80103710;

/* Turns toward the player and moves ahead at its own speed: a walk in action 0, a run
   in actions 1 and 2. Variant 2 in action 0, step 6 does so for 180 frames and then
   starts action 1. */
void Actor37_follow(ACTOR37_WORK *arg) {
    Actor_80103710 *actor = arg;
    Work_80103710 *work = (Work_80103710 *)(&arg->state.sphere_x);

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

extern s32 Player_pos;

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
s32 Obj_map_collide();

typedef struct { s16 x, y, z, pad; } Vec16_801042EC;
typedef struct { s32 x, y, z, pad; } Vec32_801042EC;

typedef struct {
    s32 hit;
    u8 pad4[2];
    u8 flags;
} Ground_801042EC;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[5];
    u8 routine, step;
    u8 padB[9];
    Vec16_801042EC pos;
    Vec32_801042EC fixed;
    Vec16_801042EC prevPos;
    u8 pad34[0x64 - 0x34];
    s8 red, green, blue;
    u8 pad67[0x74 - 0x67];
    u8 unk74;
    u8 pad75[0xAC - 0x75];
    u8 action;
    u8 padAD[0xC4 - 0xAD];
    Ground_801042EC ground;
    u8 padCC[0x15E - 0xCC];
    s16 color;
} Actor_801042EC;

/* Action 5: a jump. Runs the step routine, fades variant 2 away, then moves it
   against the map. Unless bit 0x40 of byte 0xCA is set it also tests the floor: a
   floor 0x10 or more below starts this action if the step routine has just left it,
   and reaching the floor while in it starts the landing step. */
void Actor37_act_jump(Actor_801042EC *actor) {
    Ground_801042EC *ground = &actor->ground;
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

void Sound_call2(s32, void *);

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
void Actor3E_main(OBJ_WORK *obj) {
    Actor3E_mode_tbl[obj->mode](obj);
}

void Actor3E_act_rise_set();
s32 rand();
extern u8 Actor3E_body_box[];

/* Gives a random heading, the body box, sight probe and life, puts the actor at height -0x200 and
   starts action 0. */
void Actor3E_init(ACTOR3E_WORK *actor) {
    s32 life;

    actor->scale_x = 0x200;
    actor->scale_y = 0x200;
    actor->scale_z = 0x200;
    actor->color = 0x4210;
    actor->pitch = 0;
    actor->flags |= 2;
    actor->heading = (rand() & 0x1F) << 7;
    actor->roll = 0;
    actor->speed_z = 0;
    actor->speed_y = 0;
    actor->speed_x = 0;
    actor->accel_z = 0;
    actor->accel_y = 0;
    actor->accel_x = 0;
    Obj_model_set(actor, 0);
    Sight_probe_init(&actor->sight_probe[0], 9, -0x60);
    actor->body_box = Actor3E_body_box;
    life = Actor_param_tbl[actor->kind][8];
    actor->y = -0x200;
    actor->airborne = 1;
    actor->player_seen = 0;
    actor->map_bits = 0;
    actor->hit_word = 0;
    actor->unk_36C = 0;
    actor->attack_word = 0;
    actor->y_fixed = 0xFE000000;
    life <<= 4;
    actor->life_max = life;
    actor->life = life;
    Obj_anim_set(actor, 3, 0);
    actor->mode = 1;
    Actor3E_act_rise_set(actor);
}

void Actor3E_damage_take(ACTOR3E_WORK *actor);
void Actor3E_map_step(ACTOR3E_WORK *arg0);
void Actor3E_hit_add(ACTOR3E_WORK *actor);
extern void (*Actor3E_act_tbl[])();

/* Mode 1: frees the actor when far away (unless byte 6 bit 0x80), else takes damage, looks for the
   player, runs the action, steps the animation and the map test, and adds the hit sphere while alive. */
void Actor3E_play(UpdateActor *actor) {
    UpdateState *state = &actor->state;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    actor->color = 0x4210;
    if (((ACTOR3E_WORK *)actor)->player_dist > 0x5F5E0F && !(((u8 *)actor)[6] & 0x80)) {
        actor->routine = 2;
        actor->step = 0;
        return;
    }
    Actor3E_damage_take((u8 *)actor);
    *(s32 *)((u8 *)state + 0x10) = Sight_probe_check((s32)state, (s32)actor);
    Actor3E_act_tbl[actor->step](actor);
    if (actor->routine != 2) {
        if (actor->action != actor->prevAction) {
            Obj_anim_set(actor, actor->action, 0);
        } else {
            Obj_anim_step(actor);
        }
        Actor3E_map_step(actor);
        if (((ACTOR3E_WORK *)actor)->life != 0) {
            Actor3E_hit_add((u8 *)actor);
        }
        if (actor->flags & 2) {
            Shadow_queue_obj(actor, 0x40, 0x200, 0);
        }
    }
}

/* Takes the damage of a hit from life. At 0 or less it starts action 4: thrown upward under gravity. */
void Actor3E_damage_take(ACTOR3E_WORK *actor) {
    s16 health;
    s32 hit;
    s32 damage;

    if (actor->life != 0) {
        health = actor->life;
        hit = actor->hit_word;
        if (hit & 0x38000000) {
            damage = hit & 0xFFFFFF;
            if (damage != 0) {
                actor->life = health - damage;
                Sound_call2(0xA0, &actor->x);
                actor->color = 0x7FFF;
                if (actor->life <= 0) {
                    s32 phase = 4;

                    actor->anim_no = phase;
                    actor->speed_y = -0x280;
                    actor->accel_y = 0x40;
                    actor->life = 0;
                    actor->speed_x = 0;
                    actor->airborne = 1;
                    actor->act = phase;
                    actor->step = 0;
                }
            }
        }
    }
}

/* Runs the map test and notes the result at 0x35C: bit 1 a wall (flags 0xF00), bit 2 on the floor. */
void Actor3E_map_step(ACTOR3E_WORK *actor) {
    actor->map_bits = 0;
    if (Obj_map_collide(actor) & 0xF00) {
        actor->map_bits = (s32) (actor->map_bits | 1);
    }
    if ((s8) actor->airborne == 0) {
        actor->map_bits = (s32) (actor->map_bits | 2);
    }
}

void Hit_sphere_add(void *, s32, s32, s32, s32, void *, s32, s32, s32);

/* Adds this frame's hit sphere at the actor. Its attack is the word at 0x370, 0 while not attacking. */
void Actor3E_hit_add(ACTOR3E_WORK *actor) {
    actor->hit_word = 0;
    *(PlaceVec *)&actor->sphere_pos[0] = *(PlaceVec *)&actor->x;
    Hit_sphere_add(&actor->sphere_pos[0], 0x40, 0, 0x8000, actor->id, &actor->hit_word,
                  actor->attack_word | 0x04000000, 0, 0);
}

/* When the sight probe found the player, starts action 3 (chase) for 0x3C frames. From action 1 it
   begins with the take-off step; otherwise the attack is put on at once and that step is skipped. */
void Actor3E_chase_try(actor)
u8 *actor;
{
    s32 attack;
    s32 kind;
    u8 **table;
    u8 *probe = actor + 0x348;

    if (((ACTOR3E_WORK *)actor)->player_seen != 0) {
        if (actor[9] == 1) {
            actor[0xAC] = 1;
            /* 0x44 is speed_x. Read by offset: a struct member here changes the code. */
            ((OBJ_WORK *)actor)->speed_x = 0x180;
            ((ACTOR3E_WORK *)actor)->speed_y = -0xF0;
            ((ACTOR3E_WORK *)actor)->accel_y = 0;
            Sound_call2(0x158, actor + 0x14);
            actor[0xA] = 0;
        } else {
            ((OBJ_WORK *)actor)->speed_x = 0x180;
            kind = actor[2];
            table = Actor_param_tbl;
            ((ACTOR3E_WORK *)actor)->speed_y = 0;
            ((ACTOR3E_WORK *)actor)->accel_y = 0;
            attack = table[kind][0xA];
            ((ACTOR3E_WORK *)actor)->attack_word = attack;
            actor[0xA] = 1;
        }
        /* probe + 0x30 is fly_timer. Read by offset: a struct member here changes the code. */
        *(s16 *)(probe + 0x30) = 0x3C;
        actor[9] = 3;
    }
}

s32 Obj_move_by_heading(void *, s16, s16, s16);
void Actor3E_act_wait_set();
void Actor3E_ceiling_clamp();

/* Action 0: moves by its speeds (up and ahead as set) until the animation gives its mark, then waits. */
void Actor3E_act_rise(OBJ_WORK *actor) {
    Obj_move_by_heading(actor, actor->speed_x, actor->speed_y, actor->speed_z);
    Actor3E_ceiling_clamp(actor);
    if (((s8 *)actor)[0xA7] != 0) {
        Actor3E_act_wait_set(actor);
    }
}

void Actor3E_chase_try();
void Actor3E_act_fly_set();

/* Action 1: turns 0x20 a frame on the spot; in the last 0x40 frames it also looks for the player.
   When the count ends it flies on (action 2). */
void Actor3E_act_wait(ACTOR3E_WORK *actor) {
    u16 timer;

    timer = actor->wait_timer - 1;
    actor->wait_timer = timer;
    if (!(timer & 0xFFFF)) {
        Actor3E_act_fly_set();
        return;
    }
    actor->heading = (u16) (((u16)actor->heading + 0x20) & 0xFFF);
    if ((u16) actor->wait_timer < 0x41U) {
        Actor3E_chase_try();
    }
}

void Actor3E_fly_start(ACTOR3E_WORK *actor);
void Actor3E_hover_clamp(OBJ_WORK *);
void Actor3E_act_fly_cruise();

/* Action 2: moves ahead; step 0 is the take-off, then it cruises. */
void Actor3E_act_fly(OBJ_WORK *actor) {
    Obj_move_by_heading(actor, actor->speed_x, actor->speed_y, actor->speed_z);
    Actor3E_hover_clamp(actor);
    if (actor->step == 0) {
        Actor3E_fly_start(actor);
    } else {
        Actor3E_act_fly_cruise(actor);
    }
}

/* Step 0 of actions 2 and 3: the vertical speed turns downward at animation pose 9; at the mark it
   levels off with animation 2, goes to step 1 and, in action 3, puts the attack on. */
void Actor3E_fly_start(ACTOR3E_WORK *actor) {
    if (((s8 *)actor)[0xA7] != 0) {
        actor->anim_no = 2;
        if (actor->act == 3) {
            actor->attack_word = Actor_param_tbl[actor->kind][0xA];
        }
        actor->speed_y = 0;
        actor->step++;
    } else if (actor->anim_frame == 9) {
        actor->speed_y = 0xF0;
    }
}

void Actor3E_chase_try();
void Actor3E_act_rise_set();

/* Step 1 of action 2: a wall or the end of the count goes back to action 0, else it looks for the player. */
void Actor3E_act_fly_cruise(ACTOR3E_WORK *actor) {
    u16 timer;

    if ((actor->map_bits & 1) || (timer = actor->fly_timer - 1, actor->fly_timer = timer, ((timer & 0xFFFF) == 0))) {
        Actor3E_act_rise_set();
        return;
    }
    Actor3E_chase_try();
}

s32 Obj_move_by_heading(void *, s16, s16, s16);
s32 Vec_turn_step(s32, void *, s16, s32);
void Actor3E_fly_start(ACTOR3E_WORK *actor);
void Actor3E_act_chase_cruise(ACTOR3E_WORK *);
void Actor3E_hover_clamp(OBJ_WORK *);
extern s32 Player_pos;

/* Action 3, chase: turns toward the player by up to 0x60 a frame and moves; step 0 is the take-off. */
void Actor3E_act_chase(OBJ_WORK *actor) {
    actor->heading = (s16) (((u16) actor->heading + Vec_turn_step(&actor->x, &Player_pos, actor->heading, 0x60)) & 0xFFF);
    Obj_move_by_heading(actor, actor->speed_x, actor->speed_y, actor->speed_z);
    Actor3E_hover_clamp(actor);
    if (actor->step == 0) {
        Actor3E_fly_start(actor);
        return;
    }
    Actor3E_act_chase_cruise(actor);
}

/* Step 1 of the chase: a wall, hit bits 0x2000000 or 0x4000000 or the end of the count takes the
   attack off and goes back to action 0. */
void Actor3E_act_chase_cruise(ACTOR3E_WORK *actor) {
    s32 stop = actor->map_bits & 1;
    s32 hit = actor->hit_word;

    if (hit & 0x02000000) {
        stop = 1;
    }
    if (hit & 0x04000000) {
        stop = 1;
    }
    if (--actor->fly_timer == 0) {
        stop = 1;
    }
    if (stop) {
        actor->attack_word = 0;
        Actor3E_act_rise_set(actor);
    }
}

u8 *Effect_alloc();
void Obj_drops_spawn();

/* Action 4, dying: moves under gravity; on a wall or floor it makes a blast, throws out its pickups and
   goes to mode 2. */
void Actor3E_act_die(ACTOR3E_WORK *actor) {
    EFFECT80_WORK *effect;

    if (actor->map_bits != 0) {
        effect = Effect_alloc();
        if (effect != 0) {
            effect->flags = 5;
            effect->kind = 0x80;
            effect->variant = 0;
            *(PlaceVec *)&effect->pos_x = *(PlaceVec *)&actor->x;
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

extern u16 Actor3E_fly_speed_tbl[];

/* Starts action 0 with animation 3, moving ahead and up, and picks at random how fast the next flight
   (action 2) goes. */
void Actor3E_act_rise_set(actor)
u8 *actor;
{
    actor[0xAC] = 3;
    ((ACTOR3E_WORK *)actor)->speed_x = 0x100;
    ((ACTOR3E_WORK *)actor)->speed_y = -0xF0;
    ((ACTOR3E_WORK *)actor)->accel_y = 0;
    ((ACTOR3E_WORK *)actor)->fly_speed = Actor3E_fly_speed_tbl[rand() & 3];
    actor[9] = 0;
    actor[0xA] = 0;
}

/* Starts action 1: a 0x80 frame wait with animation 0. */
void Actor3E_act_wait_set(ACTOR3E_WORK *actor) {
    actor->wait_timer = 0x80;
    actor->anim_no = 0;
    actor->act = 1;
    actor->step = 0;
}

/* Starts action 2: flies for 0x3C frames at the speed picked earlier. */
void Actor3E_act_fly_set(actor)
u8 *actor;
{
    s32 speed = ((ACTOR3E_WORK *)actor)->fly_speed;

    actor[0xAC] = 1;
    ((ACTOR3E_WORK *)actor)->speed_y = -0xF0;
    ((ACTOR3E_WORK *)actor)->fly_timer = 0x3C;
    ((ACTOR3E_WORK *)actor)->accel_y = 0;
    actor[9] = 2;
    actor[0xA] = 0;
    ((ACTOR3E_WORK *)actor)->speed_x = speed;
}

/* Keeps the actor from going higher than -0x32C (up is negative). */
void Actor3E_ceiling_clamp(OBJ_WORK *actor) {
    if (actor->y < -0x32C) {
        actor->y = -0x32C;
        actor->y_fixed = 0xFCD40000;
        actor->speed_y = 0;
    }
}

/* Keeps the actor from going lower than -0x200 (up is negative). */
void Actor3E_hover_clamp(OBJ_WORK *obj) {
    OBJ_WORK *actor = obj;

    if (actor->y >= -0x1FF) {
        actor->y = -0x200;
        actor->y_fixed = 0xFE000000;
        actor->speed_y = 0;
    }
}

void Actor_free();
extern u16 Actor3E_live_count;

/* Mode 2: takes one from the count of these actors and frees this one. */
void Actor3E_free(void) {
    Actor3E_live_count -= 1;
    Actor_free();
}

extern void (*Shot0D_mode_tbl[])(UpdateActor *);

/* Entry of shot kind 0x0D: keeps the last place and angles, draws a random word into 0xBE, runs the
 * mode and builds the matrix at 1/8 size. While it is visible (0x2 of byte 0) it has a shadow; 0x1 of
 * byte 0 with 0x2 of 0xBC gives a hit sphere 0x20 above the place. */
void Shot0D_main(UpdateActor *shot) {
    s32 scale[4];
    s16 rollAngle;
    u8 *matrix;

    shot->prevPos = shot->pos;
    shot->prevFixed = shot->fixed;
    shot->prevRot = shot->rot;
    ((SHOT0D_WORK *)shot)->state.random = rand();
    matrix = (u8 *)shot + 0x8C;
    Shot0D_mode_tbl[shot->routine](shot);
    RotMatrixYXZ(&shot->rot, matrix);
    scale[2] = scale[1] = scale[0] = 0x200;
    ScaleMatrix(matrix, scale);
    if (shot->flags & 2) {
        rollAngle = shot->rot.z;
        Shadow_queue_obj(shot, 0x32 - (rollAngle >> 6), 0x2C0 - (rollAngle >> 4) * 3, 0);
    }
    if ((shot->flags & 1) && (((SHOT0D_WORK *)shot)->state.work_flags & 2)) {
        shot->pos.y -= 0x20;
        shot->fixed.y = shot->pos.y << 16;
        Hit_sphere_add(&shot->pos, 0x20, 0, 0x8000, shot->x1, (s32 *)((u8 *)shot + 0xC4), 0x04880000, 0, 0x80);
        shot->pos.y += 0x20;
        shot->fixed.y = shot->pos.y << 16;
    }
}

typedef struct { s16 x, y, z, pad; } Vec80122A9C;
void RotMatrixYXZ(void *, void *);
extern u8 Shot0D_body_box[];

/* Mode 0: clears speeds and angles, sets the pitch to 0x400 and the heading from byte 0xC (eighth
 * turns), sets the model and the box, and starts mode 1 in action 1. */
void Shot0D_init(SHOT0D_WORK *shot) {
    s32 scale[4];

    *(Vec80122A9C *)&shot->draw_pos[0] = *(Vec80122A9C *)&shot->x;
    *(s32 *)&shot->pitch = 0;
    *(s32 *)&shot->roll = 0;
    *(s32 *)&shot->speed_x = 0;
    *(s32 *)&shot->speed_z = 0;
    *(s32 *)&shot->turn_a = 0;
    shot->unk_70 = 0;
    *(s32 *)&shot->airborne = 0;
    shot->pitch = 0x400;
    shot->roll = 0;
    shot->flags |= 6;
    shot->heading = (shot->xC << 9) & 0xE00;
    Obj_model_set((s32)shot, 0);
    shot->state.work_flags = 0;
    *(s32 *)&shot->state.step_timer = 0;
    RotMatrixYXZ(&shot->pitch, (u8 *)shot + 0x8C);
    scale[2] = scale[1] = scale[0] = 0x200;
    ScaleMatrix((u8 *)shot + 0x8C, scale);
    shot->life = 0x400;
    shot->body_box = Shot0D_body_box;
    shot->examine_box = 0;
    shot->mode = 1;
    shot->act = 1;
    *(u16 *)&shot->step = 0;
    shot->model_color = 0x808080;
}

#include "stage_st03_pose.h"
extern void (*Shot0D_act_tbl[])(u8 *);

/* Runs the action and copies the position for drawing; bit 0 of 0xBC, set by an action that is
   done, sends it back to action 0. */
void Shot0D_play(SHOT0D_WORK *actor) {
    Shot0D_act_tbl[actor->act](actor);
    *(St03Vec *)&actor->draw_pos[0] = *(St03Vec *)&actor->x;
    if (actor->state.work_flags & 1) {
        actor->act = 0;
        *(u16 *)&actor->step = 0;
        actor->state.work_flags &= 0xFFFE;
    }
}

/* Mode 2: gives the shot's slot back. */
void Shot0D_free(void) {
    Shot_free();
}

extern s16 Sin64_tbl[];

/* Action 0: after 60 frames of rising it hovers, bobbing on a sine and spinning while the pitch goes to 0
 * and the roll to a quarter turn. When the player is within 0x20 across and 0x80 in height it sounds 5 and
 * goes to action 4. */
void Shot0D_act_hover(SHOT0D_WORK *shot) {
    SHOT0D_STATE *work = &shot->state;
    PLAYER_WORK *player = (u8 *) &Player_work;
    s32 dx;
    s32 dz;
    s32 dy;

    switch (shot->step) {
    case 0:
        shot->state.step_timer = 0x3C;
        shot->flags |= 2;
        shot->step++;
    case 1:
        if ((s16) --work->step_timer < 0) {
            shot->speed_y = 0x10;
            shot->step++;
            shot->accel_y = (u16)shot->y;
            work->step_timer = 0;
            goto hover;
        } else {
            shot->y -= 2;
            shot->y_fixed = shot->speed_y << 12;
            break;
        }
    case 2:
        do { } while (0);
    hover:
        if (work->step_timer == 0x40) {
            work->step_timer = 0;
        }
        if (shot->pitch != 0) {
            shot->pitch = (shot->pitch - 0x10) & 0xFFF;
        }
        shot->heading = ((u16)shot->heading + 0x20) & 0xFFF;
        if (shot->roll != 0x400) {
            shot->roll = (shot->roll + 0x10) & 0xFFF;
        }
        shot->y = (u16)shot->accel_y + ((shot->speed_y * Sin64_tbl[work->step_timer]) >> 12);
        shot->y_fixed = shot->speed_y << 12;
        work->step_timer = ((u16)work->step_timer + 1) & 0x3F;
        break;
    }
    dx = shot->x - player->x;
    dy = shot->y - player->y;
    dz = shot->z - player->z;
    if (__builtin_abs(dy) < 0x80 && dx * dx + dz * dz < 0x400) {
        Sound_call(5, 0, 0);
        shot->act = 4;
        *(s16 *)&shot->step = 0;
    }
}

/* Action: stops being drawn (clears flag bit 2 of byte 0) and does nothing else. */
void Shot0D_act_hide(u8 *actor) {
    *actor &= 0xFD;
}

/* Action 5: makes the shot visible (sets 0x2 of byte 0), which also gives it its shadow. */
void Shot0D_act_show(u8 *shot) {
    *shot |= 2;
}

#include "stage_bounce_122e88.h"

/* Action 2: moves under its speed and acceleration. On the floor it halves the level speeds, turns by
 * a spin that falls by 0x20 each time, and arms the hit sphere; a spin of 0 reports done, which sends
 * the shot back to action 0. */
void Shot0D_act_bounce(u8 *arg) {
    Bouncer122E88 *actor = (Bouncer122E88 *)arg;

    switch (actor->state) {
    case 0:
        actor->state = 1;
        actor->spin = 0x400;
        actor->flags |= 2;
    case 1:
        actor->velX += actor->accX;
        actor->velY += actor->accY;
        actor->velZ += actor->accZ;
        actor->posX += actor->velX << 8;
        actor->posY += actor->velY << 8;
        actor->posZ += actor->velZ << 8;
        Vec_fixed_to_short(&actor->posX, actor->out);
        if (Obj_map_collide(actor) & 0x1000) {
            if (actor->spin == 0) {
                actor->bits |= 1;
            }
            actor->velX >>= 1;
            actor->accX = 0;
            actor->velZ >>= 1;
            actor->angle = (actor->angle + actor->spin) & 0xFFF;
            actor->accZ = 0;
            actor->spin -= 0x20;
            actor->bits |= 2;
        }
        break;
    case 2:
        break;
    }
}

/* Action 3: tosses the shot straight up (speed -0x32, gravity 4) and reports done when it meets the
 * floor, which sends it back to action 0. */
void Shot0D_act_toss(SHOT0D_WORK *shot) {
    switch (shot->step) {
    case 0:
        shot->step = 1;
        shot->speed_y = -0x32;
        shot->accel_y = 4;
        shot->flags |= 2;
    case 1:
        shot->y += (u16)shot->speed_y;
        shot->y_fixed = shot->y << 16;
        shot->speed_y += (u16)shot->accel_y;
        if (Obj_map_collide(shot) & 0x1000) {
            shot->step = 2;
            shot->state.work_flags |= 1;
        }
        break;
    case 2:
        break;
    }
}

/* Action 4, taken by the player: frees the shot and sets story flag 0x611, once. */
void Shot0D_act_taken(SHOT_WORK *shot) {
    if (shot->step == 0) {
        Shot_free(shot);
        Sce_flag_on(0x611);
        shot->step++;
    }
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

#include "stage_w5_vec.h"
extern void (*Shot13_act_tbl[])(u8 *);
extern u16 Shot13_bob_tbl[];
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

/* Draws the glow slightly above the actor. */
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

/* Chase step 1: swings the pitch between 0x40 and 0x180 and runs straight on; leaps when the player is
   within 200 and it is heading near them. Stops for 30 frames (action 3) when the time is up, or when
   it is not heading near the player and is more than 500 away. */
void Shot13_act_chase_walk(SHOT13_WORK *actor) {
    u8 *player = (u8 *)&Player_work;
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

/* Mode 2: gives the shot's slot back. */
void Shot13_free(void) {
    Shot_free();
}

s32 Sight_probe_check(s32, s32);

/* True when the sight probe (at 0xCC) reports the player as seen along this object's heading. */
s32 Shot1A_sight_check(s32 shot) {
    return Sight_probe_check(shot + 0xCC, shot) != 0;
}

s32 Sight_probe_check(s32, s32);

/* True when the sight probe (at 0xCC) no longer reports the player as seen. */
s32 Shot1A_lost_check(s32 shot) {
    return Sight_probe_check(shot + 0xCC, shot) == 0;
}

extern u8 Shot1A_body_box[];
/* Mode 0 of shot kind 0x1A: sets the model and box, a random heading and bob phase and a sight probe,
 * and keeps the floor height and the height above it, raising the shot to at least 0x82 over the
 * floor. */
void Shot1A_init(SHOT1A_WORK *shot) {
    u8 *work = &shot->state.sight_probe[0];
    s32 floorY;

    shot->flags |= 6;
    Obj_model_set((s32) shot, 0);
    shot->body_box = Shot1A_body_box;
    shot->airborne = 1;
    shot->knocked_back = 0;
    shot->speed_x = 0;
    shot->heading = rand() & 0xFFF;
    shot->model_color = 0x808080;
    shot->state.size = 0x02000000;
    ((void (*)(void *, s32, s32)) Sight_probe_init)(work, 1, -0x60);
    shot->state.hit_state = 0;
    shot->state.hit_word = 0;
    shot->state.bob_phase = rand() & 0xFFF;
    floorY = Obj_ground_height_get(shot);
    shot->state.floor_y = floorY;
    if ((s16) floorY - 0x82 < shot->y) {
        shot->y = floorY - 0x82;
        shot->state.floor_offset = 0x82;
    } else {
        shot->state.floor_offset = shot->y - floorY;
    }
    ((SHOT1A_STATE *)work)->unk_E2 = -0x82;
    shot->mode++;
}

void Vec_fixed_to_short(void *, void *);
s32 rsin(s32);

/* Waiting: bobs on a sine wave and turns on the spot while it slows to a stop, following the floor
   height in steps of 10. Goes to action 1 when it sees the player. */
void Shot1A_act_wait(SHOT1A_WORK *work) {
    SHOT1A_STATE *fly = &work->state;
    s16 floor;
    s16 diff;

    if (Shot1A_sight_check((s32)work) != 0) {
        work->act = 1;
        work->speed_y = 0;
        work->fly_heading = (u16)work->heading;
    }
    work->state.bob_phase += 0x22;
    work->y_fixed = ((work->state.floor_y + work->state.floor_offset) << 16) + rsin(work->state.bob_phase) * 0x190;
    work->heading = ((u16)work->heading + 0x14) & 0xFFF;
    work->speed_x -= 5;
    if (work->speed_x < 0) {
        work->speed_x = 0;
    }
    Vec_move_by_heading(&work->x, &work->x_fixed, work->fly_heading, work->speed_x, 0, 0);
    if (Obj_map_collide((void *)work) == 0) {
        floor = Obj_ground_height_get(work);
        diff = floor - (u16)work->state.floor_y;
        if (diff >= 0 ? diff > 10 : -diff > 10) {
            if (diff >= 0) {
                fly->floor_y += 10;
            } else {
                fly->floor_y -= 10;
            }
        } else {
            fly->floor_y = floor;
        }
        work->y_fixed = ((fly->floor_y + fly->floor_offset) << 16) + rsin(fly->bob_phase) * 0x190;
        Vec_fixed_to_short(&work->x_fixed, &work->x);
    }
}

s32 Vec_move_by_heading(void *, void *, s32, s16, s32, s32);
void Angle_wall_reflect();

typedef struct { s16 x, y, z, pad; } Vec16_8010714C;
typedef struct { s32 x, y, z, pad; } Vec32_8010714C;

typedef struct {
    u8 pad0[0x14];
    Vec16_8010714C pos;
    Vec32_8010714C fixed;
} Player_8010714C;

typedef struct {
    u8 pad0[0x10];
    s16 phase, base, rise, top;
} Work_8010714C;

typedef struct {
    u8 pad0[9];
    u8 routine;
    u8 padA[0xA];
    Vec16_8010714C pos;
    Vec32_8010714C fixed;
    u8 pad2C[0x18];
    s16 speed, climb;
    u8 pad48[0xE];
    s16 angle;
    u8 pad58[0xE];
    s16 heading;
    u8 pad68[0xCC - 0x68];
    Work_8010714C work;
} Actor_8010714C;

#define ABS_8010714C(x) ((x) < 0 ? -(x) : (x))

/* Chasing: bobs, climbs or sinks toward the player's height, turns toward the player by 0x20 a
   frame and speeds up to 160. It follows the floor in steps of 10 and turns away from walls; back to
   action 0 when it loses sight. `here` is never read, and the step variable and the order of the
   limit test are there for the match. */
void Shot1A_act_chase(Actor_8010714C *actor) {
    Vec16_8010714C here;
    s32 unused[4];
    Work_8010714C *work = &actor->work;
    Player_8010714C *player = (Player_8010714C *)&Player_work;
    Vec16_8010714C *pos;
    s32 hit;
    s32 step;
    s16 ground, d;

    if (((s32 (*)(void *))Shot1A_lost_check)(actor) != 0) {
        actor->routine = 0;
    }
    actor->work.phase += 0x22;
    actor->fixed.y = (actor->work.base + actor->work.rise) << 16;
    if (((Player_8010714C *)&Player_work)->fixed.y - actor->fixed.y < 0) {
        step = -5;
    } else {
        step = 5;
    }
    actor->climb += step;
    if (ABS_8010714C(actor->climb) > 0xA0) {
        if (actor->climb > 0) {
            actor->climb = 0xA0;
        } else {
            actor->climb = -0xA0;
        }
    }
    work->rise += actor->climb >> 4;
    if (work->rise > work->top) {
        work->rise = work->top;
        actor->climb = 0;
    }
    actor->fixed.y = (work->base + work->rise) << 16;
    pos = &actor->pos;
    actor->fixed.y += ((s32 (*)(s32))rsin)(work->phase) * 400;
    actor->angle = (actor->angle + 0x14) & 0xFFF;
    here.x = actor->fixed.x >> 16;
    here.y = actor->fixed.y >> 16;
    here.z = actor->fixed.z >> 16;
    actor->heading = (actor->heading + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(pos, &player->pos, actor->heading, 0x20)) & 0xFFF;
    actor->speed += 5;
    if (actor->speed > 0xA0) {
        actor->speed = 0xA0;
    }
    ((void (*)(void *, void *, s32, s32, s32, s32))Vec_move_by_heading)(pos, &actor->fixed, actor->heading, actor->speed, 0, 0);
    hit = ((s32 (*)(void *))Obj_map_collide)(actor);
    if (hit == 0) {
        ground = ((s32 (*)(void *))Obj_ground_height_get)(actor);
        if (ground != work->base) {
            d = ground - work->base;
            if (ABS_8010714C(d) > 0xA) {
                if (d >= 0) {
                    work->base += 0xA;
                } else {
                    work->base -= 0xA;
                }
            } else {
                work->base = ground;
            }
            actor->fixed.y = (work->base + work->rise) << 16;
            actor->fixed.y += ((s32 (*)(s32))rsin)(work->phase) * 400;
            ((void (*)(void *, void *))Vec_fixed_to_short)(&actor->fixed, &actor->pos);
        }
    } else {
        ((void (*)(void *, s32))Angle_wall_reflect)(&actor->heading, hit);
    }
}
#undef ABS_8010714C

#include "stage_st03_vec.h"

s32 Vec_move_by_heading(void *, void *, s32, s16, s32, s32);
/* Dying: spins and flies off if byte 0xC is 1, while its size grows from 0x200; after six frames it
   makes a blast, throws out its pickups and goes to mode 2. */
void Shot1A_act_die(SHOT1A_WORK *actor) {
    EFFECT80_WORK *blast;

    if (actor->knocked_back == 1) {
        actor->heading += 0x190;
        actor->pitch += 0x190;
        Vec_move_by_heading(&actor->x, &actor->x_fixed, actor->fly_heading, 0x200, 0, 0);
    }
    if ((actor->state.size += 0x330000) > 0x2FFFFFF) {
        blast = (u8 *)Effect_alloc();
        if (blast != 0) {
            blast->flags = 5;
            blast->kind = 0x80;
            blast->variant = 0x42;
            *(VecSt03 *)&blast->pos_x = *(VecSt03 *)&actor->x;
        }
        actor->mode = 2;
        Obj_drops_spawn(actor, &actor->x);
    }
    Obj_map_collide((void *)actor);
}

s16 Vec_heading_coords(s32, s32, s16, s16);
void Hit_sphere_add(void *, s32, s32, s32, s32, void *, s32, s32, s32);
extern s32 (*Shot1A_act_tbl[])();

/* Mode 1: reads the hits received and goes to action 2 (with a knock-back heading for hit bit
   0x20000000), runs the action, then adds its hit sphere and clears the received word. */
void Shot1A_play(SHOT1A_WORK *shot) {
    s32 hits;
    s32 hits2;
    SHOT1A_STATE *work;

    hits = shot->state.hit_word;
    work = &shot->state.sight_probe[0];
    if (hits != 0) {
        if (hits & 0x20000000) {
            shot->knocked_back = 1;
            shot->act = 2U;
            shot->fly_heading = Vec_heading_coords(0, 0, shot->state.hit_from_x, shot->state.hit_from_z);
        }
        if (shot->state.hit_word & 0x02000000) {
            shot->act = 2U;
        }
        hits2 = shot->state.hit_word;
        if ((hits2 & 0x08000000) && (hits2 & 0xFFFFFF)) {
            shot->act = 2U;
        }
    }
    Shot1A_act_tbl[shot->act](shot);
    Hit_sphere_add(&shot->x, 0x20, 0, 0x8000, (s32) shot->id, &work->hit_word, 0x04080000, 0x800000, 0);
    work->hit_word = 0;
}

/* Mode 2: gives the shot's slot back. */
void Shot1A_free(void) {
    Shot_free();
}

void RotMatrix(void *, void *);
void ScaleMatrix(s32, void *);
void MulMatrix();
s32 Shadow_queue_pos();

typedef struct { s16 x, y, z, w; } Vec16_8010766C;
typedef struct { s32 x, y, z, w; } Vec32_8010766C;
typedef struct { s32 m00, m02, m11, m20, m22, t[3]; } Matrix_8010766C;
typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 mode;
    u8 pad9[0xB];
    Vec16_8010766C pos;
    Vec32_8010766C pos32;
    Vec16_8010766C oldPos;
    Vec32_8010766C oldPos32;
    u8 pad44[0x10];
    Vec16_8010766C rot;
    Vec16_8010766C oldRot;
    u8 pad64[0x28];
    Matrix_8010766C matrix;
    Vec16_8010766C drawPos;
    u8 padB4[0x32];
    s16 size;
    u8 padE8[0x10];
    s32 scale[3];
} Actor_8010766C;

/* Entry of shot kind 0x1A: saves the last pose, runs the mode, rebuilds the matrix (scaled by the
   size at 0xE6, then turned) and queues a shadow under it. */
void Shot1A_main(void *arg) {
    extern void (*Shot1A_mode_tbl[])();
    Actor_8010766C *actor = arg;
    Matrix_8010766C turn;

    actor->oldPos = actor->pos;
    actor->oldPos32 = actor->pos32;
    actor->oldRot = actor->rot;
    Shot1A_mode_tbl[actor->mode](actor);
    actor->drawPos = actor->pos;
    actor->matrix.m00 = 0x1000;
    actor->matrix.m02 = 0;
    actor->matrix.m11 = 0x1000;
    actor->matrix.m20 = 0;
    actor->matrix.m22 = 0x1000;
    actor->matrix.t[0] = 0;
    actor->matrix.t[1] = 0;
    actor->matrix.t[2] = 0;
    actor->scale[0] = actor->scale[1] = actor->scale[2] = actor->size;
    ((void (*)(void *, void *))ScaleMatrix)(&actor->matrix, actor->scale);
    turn.m00 = 0x1000;
    turn.m02 = 0;
    turn.m11 = 0x1000;
    turn.m20 = 0;
    turn.m22 = 0x1000;
    turn.t[0] = 0;
    turn.t[1] = 0;
    turn.t[2] = 0;
    ((void (*)(void *, void *))RotMatrix)(&actor->rot, &turn);
    ((void (*)(void *, void *))MulMatrix)(&actor->matrix, &turn);
    if (actor->flags & 2) {
        ((void (*)(void *, s32, s32, s32))Shadow_queue_pos)(&actor->drawPos, 0x30, 0x200, actor->rot.y);
    }
}

extern void (*Shot1B_mode_tbl[])(u8 *);

/* Keeps the last position and angles, then runs the mode. The angle compare here follows the copy and
   so never finds a difference. */
void Shot1B_main(SHOT_WORK *actor) {
    *(PlaceVec *)&actor->prev_x = *(PlaceVec *)&actor->x;
    *(PlaceBlock *)&actor->prev_x_fixed = *(PlaceBlock *)&actor->x_fixed;
    *(PlaceVec *)&actor->prev_pitch = *(PlaceVec *)&actor->pitch;
    actor->xD = actor->xC;
    if (actor->pitch != actor->prev_pitch) {
        actor->xC = 1;
    }
    Shot1B_mode_tbl[actor->mode](actor);
}

void RotMatrixYXZ(void *, void *);
void ScaleMatrix(s32, void *);
extern u8 **Shot_param_tbl;

/* Sets up a model at full size, with attack and life from the shot parameter row, and goes to mode 1. */
void Shot1B_init(SHOT1B_WORK *actor) {
    s32 scale[4];
    u8 *matrix;
    u8 **table;
    s32 kind;

    *(PlaceVec *)&actor->draw_pos[0] = *(PlaceVec *)&actor->x;
    actor->pitch = 0;
    actor->roll = 0;
    *(s32 *)&actor->speed_x = 0;
    *(s32 *)&actor->speed_z = 0;
    *(s32 *)&actor->turn_a = 0;
    *(s32 *)actor->x70 = 0; /* the whole word, attack_value included */
    *(s32 *)&actor->airborne = 0;
    actor->flags |= 6;
    Obj_model_set(actor, 0);
    matrix = &actor->draw_matrix[0];
    RotMatrixYXZ(&actor->pitch, matrix);
    scale[0] = 0x1000;
    scale[1] = 0x1000;
    scale[2] = 0x1000;
    ScaleMatrix((s32)matrix, (void *)scale);
    actor->mode = 1;
    actor->model_color = 0x808080;
    kind = actor->kind;
    table = Shot_param_tbl;
    actor->body_box = 0;
    actor->attack_value = table[kind][0xA];
    actor->life = Shot_param_tbl[actor->kind][8];
    actor->hit_word = 0;
}

/* While story flag 0x60F is set it turns in pitch. Adds three attack spheres in a row along Z. */
void Shot1B_play(SHOT1B_WORK *actor) {
    s32 scale[4];
    u8 *matrix;
    PlaceVec *point = (PlaceVec *)((u8 *)actor + 0xCC);

    if (Sce_flag_test(0x60F)) {
        actor->pitch = ((u16)actor->pitch + 0x1E) & 0xFFF;
    }
    matrix = &actor->draw_matrix[0];
    RotMatrixYXZ(&actor->pitch, matrix);
    scale[0] = 0x1000;
    scale[1] = 0x1000;
    scale[2] = 0x1000;
    ScaleMatrix((s32)matrix, (void *)scale);
    *(PlaceVec *)&actor->draw_pos[0] = *(PlaceVec *)&actor->x;
    *point = *(PlaceVec *)&actor->x;
    Hit_sphere_add(point, 0x78, 0, 0x8000, actor->id, &actor->hit_word,
                  ((s8 *)actor)[0x73] | 0x05000000, 0, 0x80);
    *point = *(PlaceVec *)&actor->x;
    point->z += 0xB4;
    Hit_sphere_add(point, 0x78, 0, 0x8000, actor->id, &actor->hit_word,
                  ((s8 *)actor)[0x73] | 0x05000000, 0, 0x80);
    *point = *(PlaceVec *)&actor->x;
    point->z -= 0xB4;
    Hit_sphere_add(point, 0x78, 0, 0x8000, actor->id, &actor->hit_word,
                  ((s8 *)actor)[0x73] | 0x05000000, 0, 0x80);
    actor->hit_word = 0;
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Shot1B_mode2 alone has 144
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
void Shot1B_mode2(void) {
    Actor_free();
}

extern void (*Shot1C_variant_tbl[])(u8 *);

/* Entry of shot kind 0x1C: keeps last frame's position, runs the routine for the variant
   (byte 3; several variants have an empty one) and clears the hit word at 0xD4. */
void Shot1C_main(SHOT1C_WORK *actor) {
    *(PlaceVec *)&actor->prev_x = *(PlaceVec *)&actor->x;
    *(PlaceBlock *)&actor->prev_x_fixed = *(PlaceBlock *)&actor->x_fixed;
    Shot1C_variant_tbl[actor->variant](actor);
    actor->state.hit_word = 0;
}

/* Does nothing. */
void Shot1C_variant0_run(void) {
}

/* Does nothing. */
void Shot1C_variant1_run(void) {
}

/* Does nothing. */
void Shot1C_variant2_run(void) {
}

/* Entry: runs the mode routine. */
void Shot1C_topple_main(SHOT_WORK *obj) {
    Shot1C_topple_mode_tbl[obj->mode](obj);
}

s32 Map_area_cell_get();
void Map_block_model_set();

/* First frame of a shot that can be knocked over: sets it up with 1 life and hit spheres on,
   and gives the map block at one of two fixed spots (by heading 0 or not) a model. */
void Shot1C_topple_init(SHOT1C_WORK *actor) {
    s32 scale[4];
    s16 spot[4];
    u8 *matrix;
    SHOT1C_STATE *work;
    s32 heading;

    *(PlaceVec *)&actor->draw_pos[0] = *(PlaceVec *)&actor->x;
    actor->pitch = 0;
    actor->roll = 0;
    *(s32 *)&actor->speed_x = 0;
    *(s32 *)&actor->speed_z = 0;
    *(s32 *)&actor->turn_a = 0;
    actor->unk_70 = 0;
    *(s32 *)&actor->airborne = 0;
    actor->flags |= 6;
    Obj_model_set(actor, (s32)(&actor->variant));
    matrix = &actor->draw_matrix[0];
    RotMatrixYXZ(&actor->pitch, matrix);
    scale[0] = 0x1000;
    scale[1] = 0x1000;
    scale[2] = 0x1000;
    ScaleMatrix((s32)matrix, (void *)scale);
    actor->model_color = 0x808080;
    actor->mode = 1;
    actor->life = 1;
    heading = actor->heading;
    actor->body_box = 0;
    actor->state.hittable = 1;
    work = (u8 *)actor + 0xCC;
    if (heading == 0) {
        spot[0] = -0xB00;
        spot[1] = -0x181;
        spot[2] = -0xD00;
        Map_block_model_set(Map_area_cell_get(1, spot), 0x31802);
    } else {
        spot[0] = -0x1B00;
        spot[1] = -0x181;
        spot[2] = -0x1100;
        Map_block_model_set(Map_area_cell_get(1, spot), 0x31702);
    }
    work->hit_word = 0;
}

extern void (*Shot1C_topple_act_tbl[])(void *);

typedef struct {
    s16 x, y, z, pad6;
    s32 hit;
    u8 padC[4];
    s16 hitPos[4];
    u8 pad18[0x28 - 0x18];
    s16 timer;
    u8 pad2A[4];
    u8 swing;
    u8 lit;
} SwingWork_80107DE0;
typedef struct {
    u8 x0, slot;
    u8 pad2[7];
    u8 step, stage;
    u8 padB[0x14 - 0xB];
    ActorVector pos;
    u8 pad1C[0x4C - 0x1C];
    s16 speed;
    u8 pad4E[6];
    ActorVector rot, prevRot;
    u8 pad64[0x6E - 0x64];
    s16 life;
    u8 pad70[0x8C - 0x70];
    s16 matrix[0x10];
    ActorVector place;
    u8 padB4[0xCC - 0xB4];
    SwingWork_80107DE0 work;
} SwingActor_80107DE0;
typedef struct {
    s32 x, y, z, pad;
} Scale_80107DE0;

/* One frame of a shot that can be knocked over. A hit from the front with the 0x20000000 bit
   starts the fall at once; other front damage takes life and starts the fall at 0, or else a
   rocking swing. Then runs the action, draws, and adds two hit spheres while byte 0xFB is set.
   With the 1 life the first frame gives, any front damage fells it, so no rocking is seen. */
void Shot1C_topple_play(SwingActor_80107DE0 *actor) {
    SwingWork_80107DE0 *work = &actor->work;
    Scale_80107DE0 scale;
    s32 damage;

    if (!(work->hit & 0x20000000)) {
        damage = work->hit & 0xFFFFFF;
        if (damage != 0) {
            Sound_call2(0xA0, &actor->pos);
            if ((u32)Hit_side_calc(&actor->pos, work->hitPos, actor->rot.y, 0) >> 16 == 0) {
                actor->life -= damage;
                if (actor->life <= 0) {
                    actor->step = 1;
                    actor->speed = 0;
                } else {
                    if (actor->step == 2) {
                        if (actor->rot.x > actor->prevRot.x && actor->prevRot.x >= 0x1000) {
                            actor->speed += 5;
                            work->timer = 0;
                            actor->stage = 1;
                        } else {
                            work->swing = 0;
                            actor->speed = 5;
                            work->timer = 0;
                            actor->rot.x = 0;
                            actor->prevRot.x = 0;
                            actor->stage = 0;
                        }
                    } else {
                        work->swing = 0;
                        actor->speed = 5;
                        work->timer = 0;
                        actor->rot.x = 0;
                        actor->prevRot.x = 0;
                        actor->stage = 0;
                    }
                    actor->step = 2;
                }
            }
        }
    } else {
        if ((u32)Hit_side_calc(&actor->pos, work->hitPos, actor->rot.y, 0) >> 16 == 0) {
            actor->step = 1;
        }
    }
    Shot1C_topple_act_tbl[actor->step](actor);
    RotMatrixYXZ(&actor->rot, actor->matrix);
    scale.x = 0x1000;
    scale.y = 0x1000;
    scale.z = 0x1000;
    ScaleMatrix((s32)actor->matrix, (void *)&scale);
    actor->place = actor->pos;
    Obj_solid_add((UpdateActor *)actor, 1, -1, 0);
    if (work->lit) {
        work->x = actor->pos.x;
        work->y = actor->pos.y - 0x78;
        work->z = actor->pos.z;
        Hit_sphere_add(work, 0x78, 0, 0x8000, actor->slot, &work->hit, 0x4080000, 0x800000, 0x80);
        work->x = actor->pos.x;
        work->y = actor->pos.y - 0x168;
        work->z = actor->pos.z;
        Hit_sphere_add(work, 0x78, 0, 0x8000, actor->slot, &work->hit, 0x4080000, 0x800000, 0x80);
    }
    work->hit = 0;
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Shot1C_topple_free alone has 144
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
void Shot1C_topple_free(void) {
    Actor_free();
}

/* Does nothing. */
void Shot1C_topple_act0(void) {
}

/* Action: falls about X, faster each frame. Past a quarter turn it stands the angle back at 0,
   takes variant 8 and its model, stops being hittable and changes the map block's model. */
void Shot1C_topple_act_fall(SHOT1C_WORK *actor) {
    s16 spot[4];
    s32 speed;

    if (actor->pitch != 0xC00) {
        speed = (u16)actor->accel_x - 0xA;
        actor->accel_x = speed;
        actor->pitch = ((u16)actor->pitch + speed) & 0xFFF;
    }
    if (actor->pitch < 0xC00) {
        actor->pitch = 0;
        actor->variant = 8;
        Obj_model_set(actor, (s32)(&actor->variant));
        actor->act = 0;
        actor->state.hittable = 0;
        Sound_call2(0x107, &actor->x);
        if (actor->heading == 0) {
            spot[0] = -0xB00;
            spot[1] = -0x181;
            spot[2] = -0xD00;
            Map_block_model_set(Map_area_cell_get(1, spot), 0x30802);
        } else {
            spot[0] = -0x1B00;
            spot[1] = -0x181;
            spot[2] = -0x1100;
            Map_block_model_set(Map_area_cell_get(1, spot), 0x30702);
        }
    }
}

/* Action: rocks about X, the speed changing by 1 a frame towards the other side; back to
   action 0 once two swings in a row differ by less than 3 in speed. */
void Shot1C_topple_act_rock(SHOT1C_WORK *actor) {
    SHOT1C_STATE *work = &actor->state;
    s32 unused[1];

    if (actor->step == 0) {
        if (actor->pitch == 0) {
            actor->state.swing_side ^= 1;
            if (__builtin_abs(actor->accel_x - actor->state.last_swing_speed) < 3) {
                goto stop;
            }
            actor->state.last_swing_speed = actor->accel_x;
        }
    } else {
        if (__builtin_abs(actor->prev_pitch - actor->pitch) >= 0x801) {
            actor->state.swing_side ^= 1;
            if (__builtin_abs(actor->accel_x - actor->state.last_swing_speed) < 3) {
            stop:
                actor->pitch = 0;
                actor->act = 0;
                return;
            }
            actor->state.last_swing_speed = actor->accel_x;
        }
    }
    if (work->swing_side) {
        actor->accel_x--;
    } else {
        actor->accel_x++;
    }
    actor->prev_pitch = (u16)actor->pitch;
    actor->pitch = ((u16)actor->pitch - (u16)actor->accel_x) & 0xFFF;
}

extern s32 (*Shot1C_swing_mode_tbl[])();
void RotMatrixYXZ(void *, void *);

/* Variant routine of the shot that turns a quarter turn when the player comes near one side of it:
   runs the mode, then builds the matrix at 0x8C from the angles at 0x54 with scale 0x1000. */
void Shot1C_swing_main(SHOT1C_WORK *actor) {
    s32 scale[3];

    Shot1C_swing_mode_tbl[actor->mode](actor);
    RotMatrixYXZ(&actor->pitch, &actor->draw_matrix[0]);
    scale[0] = 0x1000;
    scale[1] = 0x1000;
    scale[2] = 0x1000;
    ScaleMatrix((s32)(&actor->draw_matrix[0]), scale);
}

/* First frame of the shot that turns when the player comes near: sets the model and starts
   at action 0. */
void Shot1C_swing_init(SHOT1C_WORK *actor) {
    *(PlaceVec *)&actor->draw_pos[0] = *(PlaceVec *)&actor->x;
    actor->pitch = 0;
    actor->roll = 0;
    *(s32 *)&actor->speed_x = 0;
    *(s32 *)&actor->speed_z = 0;
    *(s32 *)&actor->turn_a = 0;
    actor->unk_70 = 0;
    *(s32 *)&actor->airborne = 0;
    actor->flags |= 6;
    Obj_model_set(actor, (s32)(&actor->variant));
    actor->mode = 1;
    actor->xD = 0x28;
    actor->act = 0;
    actor->model_color = 0x2C808080;
    actor->xE = 0x78;
}

extern void (*Shot1C_swing_act_tbl[])(u8 *);

/* One frame of the shot that turns when the player comes near: keeps last frame's angles and
   runs the action. */
void Shot1C_swing_play(SHOT_WORK *actor) {
    *(PlaceVec *)&actor->prev_pitch = *(PlaceVec *)&actor->pitch;
    Shot1C_swing_act_tbl[actor->act](actor);
}

s32 Obj_distance();

/* Action: waits until the player is within 0x384 and inside a narrow window a quarter
   turn from its heading, then
   starts the turn and changes the model of one of two map blocks (by byte 0xC). */
void Shot1C_swing_act_wait(SHOT_WORK *actor) {
    s16 spot[4];
    u8 *player = (u8 *)&Player_work;

    if (Obj_distance(player, actor) < 0x384) {
        if (Vec_facing_check_fixed(&actor->x_fixed, actor->heading + 0x400, 0x100, player + 0x1C,
                          Player_heading, 0x800)) {
            actor->act = 1;
            if (((s8 *)actor)[0xC] == 0) {
                spot[0] = -0x900;
                spot[1] = -0x12B;
                spot[2] = -0x2300;
                Map_block_model_set(Map_area_cell_get(2, spot), 0x60302);
            } else {
                spot[0] = -0x1700;
                spot[1] = -0x2AB;
                spot[2] = -0x2300;
                Map_block_model_set(Map_area_cell_get(2, spot), 0x60402);
            }
        }
    }
}

/* Action: turns the angle about Z down by 0x50 a frame until it reaches 0xC00 (a quarter
   turn), then goes to action 2. */
void Shot1C_swing_act_turn(SHOT_WORK *actor) {
    s32 angle = ((u16)actor->roll - 0x50) & 0xFFF;

    actor->roll = angle;
    if (angle < 0xC01) {
        actor->roll = 0xC00;
        actor->act = 2;
    }
}

/* Does nothing. */
void Shot1C_swing_act2(void) {
}

void Small_obj_free();

/* Mode 9: gives the small object slot back. */
void Shot1C_swing_free(void) {
    Small_obj_free();
}

/* Does nothing. */
void Shot1C_variant5_run(void) {
}

/* Does nothing. */
void Shot1C_variant6_run(void) {
}

/* Does nothing. */
void Shot1C_variant7_run(void) {
}

/* Variant 8, which a knocked-over shot changes to when it has fallen: runs the same mode
   routines as before the fall. */
void Shot1C_topple_fallen_main(u8 *actor) {
    Shot1C_topple_main(actor);
}

/* Entry: runs the mode routine. */
void Shot1E_main(SHOT_WORK *obj) {
    Shot1E_mode_tbl[obj->mode](obj);
}

/* First frame of shot kind 0x1E: clears the angles, speeds, damage total (0x6E), hit word and
   release timer (0xF0) and goes to mode 1. */
void Shot1E_init(SHOT1E_WORK *actor) {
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
    actor->body_box = 0;
    actor->life = 0;
    actor->airborne = 0;
    actor->hit_word = 0;
    actor->hit_state = 0;
    actor->release_timer = 0;
    actor->mode = 1;
    actor->act = 0;
    actor->step = 0;
    actor->xB = 0;
}

void Shot1E_damage_take();
void Shot1E_actor_release_try();
void RotMatrix(void *, void *);
void Shadow_queue_obj(UpdateActor *, s32, s32, s32);

/* One frame of shot kind 0x1E: takes damage; unless that destroyed it, releases actors of
   kind 0x3E while the player is near, adds its hit sphere and draws itself at scale 0x200. */
void Shot1E_play(SHOT1E_WORK *actor) {
    s32 scale[4];
    u8 *matrix;
    PlaceVec *rot;
    PlaceVec *point;

    *(PlaceVec *)&actor->prev_x = *(PlaceVec *)&actor->x;
    *(PlaceBlock *)&actor->prev_x_fixed = *(PlaceBlock *)&actor->x_fixed;
    *(PlaceVec *)&actor->prev_pitch = *(PlaceVec *)&actor->pitch;
    actor->model_color = 0x808080;
    Shot1E_damage_take(actor);
    rot = (PlaceVec *)(&actor->pitch);
    if (actor->mode != 2) {
        Shot1E_actor_release_try(actor);
        actor->hit_word = 0;
        point = (PlaceVec *)(&actor->sphere_pos[0]);
        *point = *(PlaceVec *)&actor->x;
        point->y -= 0x80;
        Hit_sphere_add(point, 0x80, 0, 0x8000, actor->id, &actor->hit_word, 0x04080000, 0, 0);
        *(PlaceVec *)&actor->draw_pos[0] = *(PlaceVec *)&actor->x;
        matrix = &actor->draw_matrix[0];
        RotMatrix(rot, matrix);
        scale[0] = 0x200;
        scale[1] = 0x200;
        scale[2] = 0x200;
        ScaleMatrix((s32)matrix, (void *)scale);
        if (actor->flags & 2) {
            Shadow_queue_obj((UpdateActor *)actor, 0x80, 0x200, 0);
        }
    }
}

#include "stage_blast_actor.h"

void Shot1E_actor_spawn(SHOT_WORK *);
void Shot1E_piece_spawn(SHOT_WORK *);

/* Adds this frame's damage to the total. At 16 times its life from Shot_param_tbl it blasts,
   throws out its pickups, releases actors of kind 0x3E up to the limit of eight at once,
   scatters pieces and goes to mode 2 (free). */
void Shot1E_damage_take(BlastActor *actor) {
    u32 damage;
    EFFECT80_WORK *effect;

    damage = actor->damage & 0xFFFFFF;
    if (damage) {
        actor->total += damage;
        Sound_call2(0xA0, &actor->pos);
        actor->color = 0xFFFFFF;
        if ((s16)actor->total >= Shot_param_tbl[actor->type][8] << 4) {
            effect = Effect_alloc();
            if (effect) {
                effect->flags = 5;
                effect->kind = 0x80;
                effect->variant = 0;
                *(BlastPos *)&effect->pos_x = actor->pos;
            }
            Obj_drops_spawn(actor, &actor->pos);
            while (Actor3E_live_count < 8) {
                Shot1E_actor_spawn((u8 *)actor);
                Actor3E_live_count++;
            }
            Shot1E_piece_spawn((u8 *)actor);
            Shot1E_piece_spawn((u8 *)actor);
            Sound_call2(0x157, &actor->pos);
            actor->state = 2;
            actor->step = 0;
            actor->substep = 0;
        }
    }
}

extern u16 Shot1E_wait_tbl[];

/* While the player is within 1500 and fewer than eight of its actors are alive: counts down a
   random wait, then releases one actor of kind 0x3E with a sound and some pieces. */
void Shot1E_actor_release_try(SHOT1E_WORK *actor) {
    if (actor->player_dist <= 0x22550F) {
        if (Actor3E_live_count < 8) {
            if (actor->release_timer == 0) {
                actor->release_timer = Shot1E_wait_tbl[rand() & 7];
                Sound_call2(0x157, &actor->x);
                Shot1E_actor_spawn(actor);
                Shot1E_piece_spawn(actor);
                Actor3E_live_count++;
            } else {
                (actor->release_timer)--;
            }
        }
    }
}

#include "stage_blast_rect.h"

u8 *Actor_alloc();

/* Makes an actor of kind 0x3E at this object's position with angles 0, if a slot is free.
   The callers count it whether or not one was. */
void Shot1E_actor_spawn(SHOT_WORK *actor) {
    OBJ_WORK *spawned;

    spawned = Actor_alloc();
    if (spawned) {
        spawned->flags = 1;
        spawned->kind = 0x3E;
        spawned->variant = 0;
        spawned->mode = 0;
        spawned->act = 0;
        spawned->step = 0;
        spawned->xB = 0;
        *(BlastPos *)&spawned->x = *(BlastPos *)&actor->x;
        *(BlastRect *)&spawned->x_fixed = *(BlastRect *)&actor->x_fixed;
        spawned->pitch = 0;
        spawned->heading = 0;
        spawned->roll = 0;
    }
}

extern u8 Shot1E_scatter_tbl[];
void Effect11_ring_spawn();

/* Throws six single pieces (effect 0x11, types 7 to 9, two of each) from points scattered
   round the object. */
void Shot1E_piece_spawn(SHOT_WORK *actor) {
    BlastPos pos;
    u32 i;

    for (i = 0; i < 3; i++) {
        pos = *(BlastPos *)&actor->x;
        pos.x += (s8)Shot1E_scatter_tbl[rand() & 7];
        pos.y += (s8)Shot1E_scatter_tbl[rand() & 7];
        pos.z += (s8)Shot1E_scatter_tbl[rand() & 7];
        Effect11_ring_spawn(0, i + 7, 1, &pos);
        pos = *(BlastPos *)&actor->x;
        pos.x += (s8)Shot1E_scatter_tbl[rand() & 7];
        pos.y += (s8)Shot1E_scatter_tbl[rand() & 7];
        pos.z += (s8)Shot1E_scatter_tbl[rand() & 7];
        Effect11_ring_spawn(0, i + 7, 1, &pos);
    }
}

/* Mode 2: gives the shot's slot back. */
void Shot1E_free(void) {
    Shot_free();
}

#include "stage_vec_pair.h"
extern void (*Shot2A_mode_tbl[])(u8 *);

/* Entry of shot kind 0x2A: keeps last frame's position and runs the mode. */
void Shot2A_main(SHOT_WORK *actor) {
    *(PairPos *)&actor->prev_x = *(PairPos *)&actor->x;
    *(PairRect *)&actor->prev_x_fixed = *(PairRect *)&actor->x_fixed;
    Shot2A_mode_tbl[actor->mode](actor);
}

#include "stage_debris_actor.h"

/* First frame of shot kind 0x2A, something to be picked up: variant 0 lies where it is placed
   (action 1) and any other starts with a throw (action 0). Clears its hit word. */
void Shot2A_init(SHOT2A_WORK *arg) {
    SHOT2A_WORK *actor = (DebrisActor *)arg;
    SHOT2A_STATE *work = &arg->state;

    actor->sprite_texture = 0x3DC8000B;
    arg->sprite_u = 0xA0;
    arg->sprite_v = 0xC0;
    actor->sprite_color = 0x2C808080;
    arg->sprite_size = 0x18;
    actor->pitch = 0;
    actor->heading = 0;
    actor->roll = 0;
    *(u32 *)&arg->speed_x = 0;
    *(u32 *)&arg->speed_z = 0;
    *(u32 *)&arg->turn_a = 0;
    ((SHOT2A_WORK *)arg)->unk_70 = 0;
    *(u32 *)&arg->airborne = 0;
    actor->flags |= 2;
    actor->mode++;
    if (actor->variant) {
        actor->act = 0;
    } else {
        actor->act = 1;
    }
    actor->speed_x = -0x28;
    actor->speed_y = -0x50;
    actor->speed_z = -0x28;
    actor->accel_y = 0xC;
    actor->life = 1;
    actor->body_box = 0;
    actor->sprite_x = (u16)actor->x;
    actor->sprite_y = (u16)actor->y;
    actor->sprite_z = (u16)actor->z;
    work->hit_word = 0;
}

s32 MojiTaskExec2(s32, s32);
void MojiTaskKill();

/* One frame of the pickup: in action 0 it flies and falls until it lands. It adds a hit sphere
   until its hit word is set; then it sets the flag its byte 0xC names (0x52E to 0x530), sets
   the next of flags 0x609 to 0x60B, shows the message for that count and goes to free. */
void Shot2A_play(SHOT2A_WORK *actor) {
    SHOT2A_STATE *work = &actor->state.sphere_pos[0];

    if (actor->state.hit_word == 0) {
        if (actor->act == 0) {
            actor->x += (u16)actor->speed_x;
            actor->y += (u16)actor->speed_y;
            actor->z += (u16)actor->speed_z;
            actor->speed_y += (u16)actor->accel_y;
            actor->x_fixed = actor->x << 16;
            actor->y_fixed = actor->y << 16;
            actor->z_fixed = actor->z << 16;
            if (actor->y >= 0) {
                actor->y = -0x10;
                actor->act++;
            }
        }
        actor->sprite_x = (u16)actor->x;
        actor->sprite_y = (u16)actor->y;
        actor->sprite_z = (u16)actor->z;
        *(PairPos *)&work->sphere_pos[0] = *(PairPos *)&actor->x;
        work->sphere_pos[1] -= 0x20;
        Hit_sphere_add(work, 0x20, 0, 0xA000, actor->id, &work->hit_word, 0x04080000, 0, 0x80);
        work->hit_word = 0;
    } else {
        if ((s8)actor->xC == 1) {
            Sce_flag_on(0x52F);
        } else if ((s8)actor->xC == 2) {
            Sce_flag_on(0x52E);
        } else if ((s8)actor->xC == 3) {
            Sce_flag_on(0x530);
        }
        switch (actor->step) {
        case 0:
            if (!Sce_flag_test(0x609)) {
                Sce_flag_on(0x609);
                work->message_no = 0xB;
            } else if (!Sce_flag_test(0x60A)) {
                Sce_flag_on(0x60A);
                work->message_no = 0xC;
            } else if (!Sce_flag_test(0x60B)) {
                Sce_flag_on(0x60B);
                work->message_no = 0xD;
            } else {
                break;
            }
            actor->step = 1;
            break;
        case 1:
            MojiTaskKill();
            MojiTaskExec2(4, work->message_no);
            actor->mode++;
            break;
        }
    }
}

/* Mode 2: gives the shot's slot back. */
void Shot2A_free(void) {
    Shot_free();
}

/* Entry: runs the mode routine. */
void Small_obj00_main(SMALL_OBJ_WORK *obj) {
    Small_obj00_mode_tbl[obj->mode](obj);
}

RODATA_FILE(02);
extern s32 *Small_obj00_zone_tbl[];
extern s8 Small_obj00_watch_list;
extern u8 Small_obj00_watch_object;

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
extern s32 Player_pos_z;
extern s32 Small_obj00_old_big_actor_bits, Small_obj00_old_actor_bits, Small_obj00_old_shot_bits, Small_obj00_old_small_obj_bits;
s32 Obj_class_from_id(u8);
extern u8 *Obj_work_get(s32);

/* What an area switches on when a watched object is gone: one record per object. */
typedef struct {
    u8 pad0[0x14];
    s32 flag;
} AreaEvent_8010918C;

/* One rectangle of the map, in grid squares. The list ends at start == -1. */
typedef struct {
    s16 start;
    s16 id;
    s8 left, top;
    u8 width, height;
    AreaEvent_8010918C *events;
} MapArea_8010918C;

/* A watched object and the event record that belongs to it. The list ends at object == 0xFF. */
typedef struct {
    s8 event;
    u8 object;
} WatchedObject_8010918C;

typedef void (*AreaHandler_8010918C)(u8 *);

#define WATCHED_8010918C ((WatchedObject_8010918C *)&Small_obj00_watch_list)

/* Looks the watched object up and works out whether it has gone since the last
   look: `m` keeps the bits that were set then and are clear now, `n` is the
   object's bit number.
   The original worked on a few reused variables, one step per statement, and
   used one variable first for the earlier bits and then for the object. Each
   of those shows in the registers: written as one expression, or with a
   variable of its own for each value, the object pointer is copied out of v0
   too early and `m` and `n` land in other registers. */
#define LOOK_UP_8010918C(now, before) \
    found = ((u8 *(*)(u8))Obj_work_get)(watch->object); \
    m = (now); \
    obj = (u8 *)(before); \
    m ^= (u32)obj; \
    m &= (u32)obj; \
    n = watch->object; \
    n &= 0x1F; \
    obj = found

/* The same test where the object itself is not needed. */
#define GONE_8010918C(now, before) \
    m = ((now) ^ (before)) & (before); \
    n = watch->object & 0x1F

#define SWITCH_ON_8010918C() Sce_flag_on(area->events[watch->event].flag)

/* Follows the player across the zones (rectangles of 512-unit grid squares) of the area's zone list.
   When the player is inside a zone other than the current one: each watched object that has gone since the
   last frame gets its event's story flag set, every other watched object is put in mode 2 and run (which
   removes it; this includes one that went earlier, as the list is not shortened), the zone is noted and this
   object goes to mode 2, which creates the new zone's objects. For the current zone only the flags of the
   gone objects are set. Ends by remembering which pool slots are in use, for the next comparison. */
void Small_obj00_play(SMALL_OBJ00_WATCHER_WORK *watcher) {
    SMALL_OBJ00_WATCHER_FROM_14 *work = &watcher->zone_list;
    MapArea_8010918C *area;
    WatchedObject_8010918C *watch;
    s32 n; /* the player's column first, a bit number later: one variable in the original */
    u32 m;
    u8 *found;
    s32 row;
    u8 *obj;

    for (area = (MapArea_8010918C *)watcher->zone_list; area->start != -1; area++) {
        if (area->id != (s8)((u8 *)work)[8]) {
            n = ((s16)*(u16 *)&Player_pos >> 9) - area->left;
            row = ((s16)*(u16 *)&Player_pos_z >> 9) - area->top;
            if ((u32)n < area->width && (u32)row < area->height) {
                if ((s8)((u8 *)work)[8] != -1) {
                    for (watch = WATCHED_8010918C; watch->object != 0xFF; watch++) {
                        switch (Obj_class_from_id(watch->object)) {
                        case 0x20:
                            LOOK_UP_8010918C(Actor_live_bits, Small_obj00_old_actor_bits);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_8010918C();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_8010918C ***)0x1F800058)[obj[2]][obj[4]](obj);
                            }
                            break;
                        case 0x40:
                            LOOK_UP_8010918C(Big_actor_live_bits, Small_obj00_old_big_actor_bits);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_8010918C();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_8010918C ***)0x1F80005C)[obj[2]][obj[4]](obj);
                            }
                            break;
                        case 0x60:
                            LOOK_UP_8010918C(Shot_live_bits, Small_obj00_old_shot_bits);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_8010918C();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_8010918C **)0x1F800060)[obj[2]](obj);
                            }
                            break;
                        case 0xE0:
                            LOOK_UP_8010918C(Small_obj_live_bits, Small_obj00_old_small_obj_bits);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_8010918C();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_8010918C **)0x1F80006C)[obj[2]](obj);
                            }
                            break;
                        }
                    }
                }
                work->current_zone = area;
                watcher->mode = 2;
            }
        } else {
            for (watch = WATCHED_8010918C; watch->object != 0xFF; watch++) {
                switch (Obj_class_from_id(watch->object)) {
                case 0x20:
                    GONE_8010918C(Actor_live_bits, Small_obj00_old_actor_bits);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_8010918C();
                    }
                    break;
                case 0x40:
                    GONE_8010918C(Big_actor_live_bits, Small_obj00_old_big_actor_bits);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_8010918C();
                    }
                    break;
                case 0x60:
                    GONE_8010918C(Shot_live_bits, Small_obj00_old_shot_bits);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_8010918C();
                    }
                    break;
                case 0xE0:
                    GONE_8010918C(Small_obj_live_bits, Small_obj00_old_small_obj_bits);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_8010918C();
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

/* Entry: runs the mode routine. */
void Small_obj16_main(SMALL_OBJ_WORK *obj) {
    Small_obj16_mode_tbl[obj->mode](obj);
}

#include "stage_part.h"
u8 *Small_obj_alloc();
extern u8 *Small_obj16_effects[];

/* First frame: variant 0 also makes seven effects of kind 0x18 owned by this object. Makes a
   second object of the same kind as variant 1, already in mode 1, at the same place. */
void Small_obj16_init(SMALL_OBJ16_WORK *actor) {
    u32 i;
    EFFECT_WORK *effect;
    SMALL_OBJ16_WORK *second;
    u8 kind;

    actor->flags |= 6;
    Obj_model_set(actor, (s32)(&actor->variant));
    actor->color = 0x02808080;
    actor->spin_angle = 0;
    if (actor->variant == 0) {
        for (i = 0; i < 7; i++) {
            effect = Effect_alloc();
            if (effect != 0) {
                Small_obj16_effects[i] = effect;
                effect->flags = 1;
                effect->kind = 0x18;
                effect->variant = 0;
                effect->xC = actor->id;
            }
        }
    }
    second = Small_obj_alloc();
    if (second != 0) {
        second->flags = actor->flags;
        kind = actor->kind;
        second->variant = 1;
        second->xC = 0;
        second->has_second = 0;
        second->xE = 0;
        second->xF = 0;
        second->kind = kind;
        second->x = (u16)actor->x;
        second->y = (u16)actor->y;
        second->z = (u16)actor->z;
        Obj_model_set(second, (s32)(&second->variant));
        second->color = 0x2C808080;
        second->spin_angle = 0;
        second->mode++;
        actor->second = second;
        actor->has_second++;
    }
    actor->mode++;
}

void RotMatrixY(s32, s32);
void ScaleMatrix(s32, void *);
extern s32 Small_obj16_scale;

/* One frame: turns about the vertical by 0x20 and builds the matrix at 0x18 at a reduced
   scale. */
void Small_obj16_play(SMALL_OBJ16_WORK *actor) {
    s32 matrix;

    matrix = actor->rotation;
    actor->rotation[1] = 0;
    actor->rotation[3] = 0;
    actor->translate_x = 0;
    actor->translate_y = 0;
    actor->translate_z = 0;
    actor->spin_angle += 0x20;
    actor->rotation[0] = 0x1000;
    actor->rotation[2] = 0x1000;
    actor->rotation[4] = 0x1000;
    RotMatrixY(actor->spin_angle, matrix);
    ScaleMatrix(matrix, &Small_obj16_scale);
}

void Effect_free();

/* Frees the object, its second object if it made one, and the seven effects. */
void Small_obj16_free(SMALL_OBJ16_WORK *actor) {
    u32 i;

    Small_obj_free();
    if (((s8 *)actor)[0xD] != 0) {
        Small_obj_free(actor->second);
    }
    for (i = 0; i < 7; i++) {
        Effect_free(Small_obj16_effects[i]);
    }
}

/* Runs the routine for the variant byte. */
void Small_obj17_main(SMALL_OBJ_WORK *obj) {
    Small_obj17_variant_tbl[obj->variant](obj);
}

/* Entry: runs the mode routine. */
void Small_obj17_lift_run(SMALL_OBJ_WORK *obj) {
    Small_obj17_lift_mode_tbl[obj->mode](obj);
}

extern u16 Lift_saved_y_0;
extern u16 Lift_saved_y_1;
extern u16 Lift_saved_y_2;
void Small_obj17_lift_play();
s32 Map_ground_height_box_get();

typedef struct { s16 x, y, z, pad; } Vec16_80109DEC;
typedef struct { s32 x, y, z, pad; } Vec32_80109DEC;
typedef struct { s8 number, part; s16 pad2; } Area_80109DEC;
typedef struct { s16 opened, pad2; } Doors_80109DEC;

typedef struct {
    u8 pad0[8];
    u8 routine, stage;
    u8 padA[0xA];
    Vec16_80109DEC pos;
    u8 pad1C[0x3A];
    s16 angle;
    u8 pad58[0x65];
    u8 flags;
    u8 padBE[0x428 - 0xBE];
    Vec32_80109DEC nextFixed;
    Vec16_80109DEC nextPos;
    s16 nextTilt, nextAngle, nextRoll;
    u8 pad446[2];
    u8 nextStep;
} Player_80109DEC;

typedef struct {
    s32 height;
    Vec16_80109DEC rot;
    Vec16_80109DEC pos;
} Part_80109DEC;

typedef struct {
    u8 flags;
    u8 pad1[4];
    u8 kind;
    u8 pad6[2];
    u8 step, routine, stage, side;
    u8 padC;
    u8 timer;
    s8 turn, direction;
    void *model;
    u8 pad14[4];
    s32 matrix[5];
    Part_80109DEC part;
    s32 color;
} Actor_80109DEC;

/* First frame of a lift (small object 0x17). In some areas it arrives from above with the
   player on it when the player stands at its position; elsewhere it takes back the height it
   was left at, kept in three words of main-program memory. */
void Small_obj17_lift_init(void *arg) {
    extern u8 Small_obj17_lift_ground_box[], Small_obj17_lift_box_dir0[], Small_obj17_lift_box_dir1[];
    Actor_80109DEC *actor = arg;
    Player_80109DEC *player;
    Part_80109DEC *part;

    actor->flags |= 6;
    actor->matrix[0] = 0x1000;
    actor->matrix[1] = 0;
    actor->matrix[2] = 0x1000;
    actor->matrix[3] = 0;
    actor->matrix[4] = 0x1000;
    actor->part.height = 0;
    *(s32 *)&actor->part.rot.x = 0;
    *(s32 *)&actor->part.rot.z = 0;
    actor->part.rot.x = 0;
    actor->part.rot.y = actor->direction << 4;
    actor->part.rot.z = 0;
    ((void (*)(void *, void *))RotMatrixYXZ)(&actor->part.rot, actor->matrix);
    player = (Player_80109DEC *)&Player_work;
    part = &actor->part;
    if (*(s8 *)&Game_stage_no == 0xE) {
        ((void (*)(void *, s32))Obj_model_set)(actor, 0);
    } else {
        ((void (*)(void *, s32))Obj_model_set)(actor, (s32)&actor->padC);
    }
    actor->side = actor->timer;
    if (((Area_80109DEC *)&Game_stage_no)->number == 0xE || ((Area_80109DEC *)&Game_stage_no)->number == 0x14
        || (((Area_80109DEC *)&Game_stage_no)->number == 0x13 && ((Area_80109DEC *)&Game_stage_no)->part == 0)) {
        actor->model = Small_obj17_lift_box_dir0;
        if ((actor->kind & 0xF) || ((Doors_80109DEC *)&Lift_arrived)->opened) {
            actor->routine = 0;
            actor->stage = 0;
            if (*(s8 *)&Game_stage_no == 0xE) {
                actor->part.pos.y = -0x181;
            } else if (*(s8 *)&Game_stage_no == 0x14) {
                actor->part.pos.y = -1;
            } else if (*(s8 *)&Game_stage_no == 0x13) {
                actor->part.pos.y = -1;
            }
            actor->turn = 8;
        } else if (actor->part.pos.x == player->pos.x && actor->part.pos.z == player->pos.z) {
            player->nextPos.x = player->pos.x = actor->part.pos.x;
            player->nextPos.y = player->pos.y = actor->part.pos.y;
            player->nextPos.z = player->pos.z = actor->part.pos.z;
            player->nextFixed.x = player->nextPos.x << 16;
            player->nextFixed.y = player->nextPos.y << 16;
            player->nextFixed.z = player->nextPos.z << 16;
            player->nextAngle = player->angle = (part->rot.y + 0x800) & 0xFFF;
            if (((s32 (*)(void *))Pl_control_take_try)(player) != 1) {
                return;
            }
            if (player->routine == 3) {
                return;
            }
            player->routine = 3;
            player->stage = 1;
            player->flags |= 0x10;
            player->nextPos.x = player->pos.x = actor->part.pos.x;
            player->nextPos.y = player->pos.y = actor->part.pos.y;
            player->nextPos.z = player->pos.z = actor->part.pos.z;
            player->nextFixed.x = player->nextPos.x << 16;
            player->nextFixed.y = player->nextPos.y << 16;
            player->nextFixed.z = player->nextPos.z << 16;
            player->nextTilt = 0;
            player->nextRoll = 0;
            player->nextStep = 0;
            player->nextAngle = player->angle = (part->rot.y + 0x800) & 0xFFF;
            actor->turn = 8;
            actor->routine = 2;
            part->height = ((s32 (*)(void *, void *, s32, s32))Map_ground_height_box_get)(&actor->part.pos, Small_obj17_lift_ground_box, 0, 0xFFFF);
            ((void (*)(s32, void *))Sound_call2)(0x176, &actor->part.pos);
            ((Doors_80109DEC *)&Lift_arrived)->opened = 1;
        } else {
            actor->routine = 0;
            actor->stage = 0;
            if (*(s8 *)&Game_stage_no == 0xE) {
                actor->part.pos.y = -0x181;
            } else if (*(s8 *)&Game_stage_no == 0x14) {
                actor->part.pos.y = -1;
            } else if (*(s8 *)&Game_stage_no == 0x13) {
                actor->part.pos.y = -1;
            }
            actor->turn = 8;
            ((Doors_80109DEC *)&Lift_arrived)->opened = 1;
        }
    } else {
        if (actor->direction == 0) {
            actor->model = Small_obj17_lift_box_dir0;
        } else {
            actor->model = Small_obj17_lift_box_dir1;
        }
        actor->routine = 0;
        actor->stage = 0;
        if ((actor->kind & 0xF) == 2) {
            if (*(s16 *)&Lift_saved_y_2 != 0) {
                part->height = actor->part.pos.y;
                actor->part.pos.y = *(s16 *)&Lift_saved_y_2;
                actor->kind = 0x11;
            } else {
                part->height = actor->part.pos.y;
            }
        } else {
            part->height = actor->part.pos.y;
            if (actor->side == 0) {
                if (*(s16 *)&Lift_saved_y_0 != 0) {
                    actor->part.pos.y = *(s16 *)&Lift_saved_y_0;
                    actor->kind = (actor->kind & 0xF0) | 2;
                }
            } else {
                if (*(s16 *)&Lift_saved_y_1 != 0) {
                    actor->part.pos.y = *(s16 *)&Lift_saved_y_1;
                    actor->kind = (actor->kind & 0xF0) | 2;
                }
            }
        }
    }
    {
        Actor_80109DEC *door = actor;

        door->step = 1;
        door->color = 0x2C808080;
        door->timer = 0x78;
        ((void (*)(void *))Small_obj17_lift_play)(door);
    }
}

extern s32 (*Small_obj17_lift_act_tbl[])();

/* One frame of the lift: runs the action and queues it for the test against solid objects. */
void Small_obj17_lift_play(UpdateActor *actor) {
    Small_obj17_lift_act_tbl[actor->step]();
    Obj_solid_add(actor, 5, -1, 0);
}

void Small_obj_free();

/* Mode 9: gives the small object slot back. */
void Small_obj17_lift_free(void) {
    Small_obj_free();
}

typedef struct { s16 x, y, z, pad; } Vec16_8010A2A4;
typedef struct { s32 x, y, z, pad; } Vec32_8010A2A4;
typedef struct { s8 number, part; s16 pad2; } Area_8010A2A4;

typedef struct {
    u8 pad0[8];
    u8 routine, stage;
    u8 padA[0xA];
    Vec16_8010A2A4 pos;
    u8 pad1C[0x3A];
    s16 angle;
    u8 pad58[0x65];
    u8 flags;
    u8 padBE[0xC6];
    void *held;
    u8 pad188[0x428 - 0x188];
    Vec32_8010A2A4 nextFixed;
    Vec16_8010A2A4 nextPos;
    s16 nextTilt, nextAngle, nextRoll;
    u8 pad446[2];
    u8 nextStep;
} Player_8010A2A4;

typedef struct {
    u8 pad0[6];
    s16 angle;
    u8 pad8[4];
    Vec16_8010A2A4 pos;
} Part_8010A2A4;

typedef struct {
    u8 pad0[5];
    u8 kind;
    u8 pad6[3];
    u8 routine, stage;
    u8 padB[2];
    s8 timer, turn;
    u8 padF[0x1D];
    Part_8010A2A4 part;
} Actor_8010A2A4;

/* Action: waits for the player to examine it from the front, shows the area's message, and
   unless the second answer is picked starts it rising or sinking. A sinking lift takes the
   player with it. */
void Small_obj17_lift_act_wait(void *arg) {
    Actor_8010A2A4 *actor = arg;
    Player_8010A2A4 *player = (Player_8010A2A4 *)&Player_work;
    Part_8010A2A4 *part = &actor->part;
    s32 message;

    if (*(s8 *)&Game_stage_no == 0x13 && ((s32 (*)(s32))Sce_flag_test)(0x64B)) {
        return;
    }
    if (actor->stage == 1 || !((s32 (*)(s32))Sce_flag_test)(0x49)) {
        message = *(s32 *)&Moji_flag;
    } else {
        message = 0;
    }
    if (actor->stage == 0) {
        if (player->angle > ((part->angle + 0x620) & 0xFFF) && player->angle < ((part->angle + 0x9E0) & 0xFFF)
            && player->held == actor) {
            actor->stage = 1;
            player->held = 0;
            player->flags |= 0x40;
            if (*(s8 *)&Game_stage_no == 0xE || *(s8 *)&Game_stage_no == 0x14) {
                ((void (*)(s32, s32))MojiTaskExec2)(0, 0x13);
            } else if (actor->kind == 0) {
                ((void (*)(s32, s32))MojiTaskExec2)(0, 0x17);
            } else if (!((s32 (*)(s32))Sce_flag_test)(0x49)) {
                ((void (*)(s32, s32))MojiTaskExec2)(0, 6);
            }
        }
        return;
    }
    if (message < 0) {
        return;
    }
    if ((message & 0xFF) == 0) {
        if (!((s32 (*)(void *))Pl_control_take_try)(player)) {
            return;
        }
        if (((Area_8010A2A4 *)&Game_stage_no)->number == 0xE || ((Area_8010A2A4 *)&Game_stage_no)->number == 0x14
            || (((Area_8010A2A4 *)&Game_stage_no)->number == 0x13 && ((Area_8010A2A4 *)&Game_stage_no)->part == 0)) {
            actor->routine = 1;
            actor->timer = -0x61;
            actor->turn *= -1;
            ((void (*)(s32, void *))Sound_call2)(0x178, &actor->part.pos);
            return;
        }
        if (((s32 (*)(s32))Sce_flag_test)(0x49)) {
            if ((actor->kind & 0xF) == 2) {
                ((s32 (*)(void *))Pl_control_take_try)(player);
                player->routine = 3;
                player->stage = 1;
                player->flags |= 0x10;
                player->nextPos.x = player->pos.x;
                player->nextPos.y = player->pos.y;
                player->nextPos.z = player->pos.z;
                player->nextFixed.x = player->nextPos.x << 16;
                player->nextFixed.y = player->nextPos.y << 16;
                player->nextFixed.z = player->nextPos.z << 16;
                player->nextTilt = 0;
                player->nextAngle = player->angle;
                player->nextRoll = 0;
                player->nextStep = 0;
                if (actor->kind & 0xF0) {
                    if (((s32 (*)(s32))Sce_flag_test)(0x6B)) {
                        actor->turn = 4;
                        actor->routine = 2;
                        player->nextAngle = 0x7FF;
                        ((void (*)(s32, void *))Sound_call2)(0x176, &actor->part.pos);
                    } else {
                        actor->turn = 0xC;
                        ((void (*)(s32))Sce_flag_on)(0x6B);
                        ((void (*)(s32, s32))MojiTaskExec2)(0, 0x13);
                        actor->routine = 5;
                        player->nextAngle = 0x7FF;
                    }
                } else {
                    actor->turn = 0xC;
                    actor->routine = 2;
                    ((void (*)(s32, void *))Sound_call2)(0x176, &actor->part.pos);
                }
            } else {
                actor->turn = -0xC;
                actor->routine = 1;
                ((void (*)(s32, void *))Sound_call2)(0x178, &actor->part.pos);
            }
            return;
        }
    }
    player->flags &= ~0x40;
    actor->stage = 0;
}

extern void Sound_call2(s32, void *);
extern u8 Player_status_flag;
extern u16 Lift_saved_y_0;
extern u16 Lift_saved_y_1;
extern u16 Lift_saved_y_2;

/* Action: raises the lift by its speed (byte 0xE) until it is at the top, then saves or clears
   the remembered height. Where the lift leaves the area, it rises for a fixed time, then fades out. */
void Small_obj17_lift_act_rise(SMALL_OBJ17_LIFT_WORK *actor) {
    u16 *stage;

    stage = &Game_stage_no;
    if (*(s8 *)stage == 0xE || *(s8 *)stage == 0x14 || *stage == 0x13) {
        if (actor->ride_frames != 0x30) {
            actor->y += actor->rise_speed;
            actor->ride_frames--;
        } else {
            Screen_fade_start(0xA);
            actor->act = 3;
        }
        return;
    }
    actor->y += actor->rise_speed;
    if ((actor->options & 0xF0) == 0) {
        if (__builtin_abs(actor->y - actor->start_height) >= 0x2E0) {
            *(u16 *)&actor->y = actor->start_height - 0x2E0;
            actor->act = 0;
            Player_status_flag &= 0xBF;
            actor->step = 0;
            Sound_call2(0x179, &actor->x);
            actor->options = (actor->options & 0xF0) | 2;
            if (actor->save_slot == 0) {
                Lift_saved_y_0 = (u16)actor->y;
            } else {
                Lift_saved_y_1 = (u16)actor->y;
            }
        }
    } else {
        if (actor->start_height >= actor->y) {
            *(u16 *)&actor->y = (u16)((u16)actor->y + 0x10) + ((u16)actor->y - actor->start_height);
            actor->act = 0;
            Player_status_flag &= 0xBF;
            actor->step = 0;
            Sound_call2(0x179, &actor->x);
            actor->options = (actor->options & 0xF0) | 2;
            Lift_saved_y_2 = 0;
        }
    }
}

extern s32 Player_place_y_fixed;
extern u16 Player_place_y;

/* Action: lowers the lift, moving the player's place down with it, until it reaches the
   height at 0x2C. One with a high nibble in byte 5 goes 0x460 below that instead. */
void Small_obj17_lift_act_sink(SMALL_OBJ17_LIFT_WORK *actor) {
    PLAYER_WORK *player = (u8 *)&Player_work;
    s32 *limit = (s32 *)(&actor->start_height);
    u16 *stage;

    stage = &Game_stage_no;
    if (*(s8 *)stage == 0xE || *(s8 *)stage == 0x14 || *stage == 0x13) {
        actor->y += actor->rise_speed;
        player->saved_y += actor->rise_speed;
        player->saved_y_fixed = (u16)player->saved_y << 16;
        if (actor->y >= *limit) {
            Pl_control_return((void *)player);
            player->control &= 0xBF;
            actor->y = *limit;
            actor->act = 0;
            actor->step = 0;
            Sound_call2(0x177, &actor->x);
        }
    } else if ((actor->options & 0xF0) == 0) {
        *(u16 *)&actor->y += actor->rise_speed;
        Player_place_y += actor->rise_speed;
        Player_place_y_fixed = Player_place_y << 16;
        if (actor->y >= *limit) {
            Pl_control_return((void *)player);
            actor->act = 0;
            Player_status_flag &= 0xBF;
            actor->step = 0;
            actor->options = (actor->options & 0xF0) | 1;
            Sound_call2(0x177, &actor->x);
            if (actor->save_slot == 0) {
                Lift_saved_y_0 = 0;
            } else {
                Lift_saved_y_1 = 0;
            }
        }
    } else {
        if (Player_heading == 0x7FF) {
            *(u16 *)&actor->y += actor->rise_speed;
            Player_place_y += actor->rise_speed;
            Player_place_y_fixed = Player_place_y << 16;
        }
        if (__builtin_abs(actor->y - actor->start_height) >= 0x460) {
            Pl_control_return((void *)player);
            actor->act = 0;
            Player_status_flag &= 0xBF;
            actor->step = 0;
            Lift_saved_y_2 = *(u16 *)&actor->y;
            actor->options = (actor->options & 0xF0) | 1;
            Sound_call2(0x177, &actor->x);
        }
    }
}

extern s8 Game_lift_route;
extern u8 Area_change_work;
extern s16 Area_change_pos;
extern s16 Area_change_pos_y;
extern s16 Area_change_pos_z;
extern s16 Area_change_heading;
extern s8 Area_change_state;
extern s8 Area_change_stage_no;
extern s8 Area_change_area_no;

/* Action: asks for the change of area the lift leads to, chosen by stage and by the byte
   at 0x800C1B8B. */
void Small_obj17_lift_act_area_change(SMALL_OBJ_WORK *actor) {
    u8 *change;

    change = &Area_change_work;
    Area_change_state = 1;
    Sound_call2(0x179, &actor->x);
    if (*(s8 *)&Game_stage_no == 0xE) {
        Area_change_stage_no = 0xC;
        Area_change_pos = 0xBEC;
        Area_change_pos_y = -1;
        Area_change_area_no = 0;
        Area_change_pos_z = 0x13FD;
        Area_change_heading = 0;
    } else if (*(s8 *)&Game_stage_no == 0x14) {
        Area_change_stage_no = 0xB;
        Area_change_area_no = 2;
        Area_change_pos = -0x200;
        Area_change_pos_y = -0x101;
        Area_change_pos_z = -0x271;
        Area_change_heading = 0;
    } else if (Game_lift_route != 0) {
        Area_change_stage_no = 0x13;
        Area_change_area_no = 0xC;
        Area_change_pos_y = -1;
        Area_change_pos_z = -0x1C0;
        Area_change_pos = 0;
        Area_change_heading = 0x800;
    } else {
        Area_change_stage_no = 0xA;
        Area_change_pos = -0x1A00;
        Area_change_pos_y = -0x601;
        Area_change_area_no = 0;
        Area_change_pos_z = 0x17E0;
        Area_change_heading = 0;
    }
    change[0x19] = 0xFF;
    change[0x15] = 0;
    change[0x18] = 2;
    actor->act++;
}

void Pl_control_return(void *);
extern s16 Screen_fade_state;
extern s8 Area_change_state;
extern s32 Player_work;

/* Action: waits until the request to change area has reached state 2 and the screen fade is over, then
   sets state 3, which loads the area, and gives the player back. */
void Small_obj17_lift_act_area_wait(void) {
    if ((Area_change_state == 2) && (Screen_fade_state == 0)) {
        Area_change_state += 1;
        Pl_control_return(&Player_work);
    }
}

s32 MojiTaskExec2(s32, s32);
extern s32 Moji_flag;

/* Action: waits for the message to close, then starts the lift sinking slowly and shows
   message 0x1B. */
void Small_obj17_lift_act_message_wait(SMALL_OBJ17_LIFT_WORK *actor) {
    if (!(Moji_flag & 0x08000000)) {
        actor->rise_speed = 4;
        actor->act = 2;
        Sound_call2(0x176, &actor->x);
        MojiTaskExec2(0, 0x1B);
    }
}

/* Entry: runs the mode routine. */
void Small_obj17_floor_run(SMALL_OBJ_WORK *obj) {
    Small_obj17_floor_mode_tbl[obj->mode](obj);
}

extern void Small_obj17_floor_act_run(SMALL_OBJ_WORK *);

/* First frame of a floor that gives way (variants 1 and 2 of small object 0x17): sets up the
   matrix and model and runs the action at once. */
void Small_obj17_floor_init(SMALL_OBJ17_TURNER_WORK *actor) {
    actor->rotation[0] = 0x1000;
    actor->rotation[1] = 0;
    actor->rotation[2] = 0x1000;
    actor->rotation[3] = 0;
    actor->rotation[4] = 0x1000;
    actor->matrix_x = 0;
    *(s32 *)&actor->model_pitch = 0;
    *(s32 *)&actor->model_roll = 0;
    actor->model_pitch = 0;
    actor->model_heading = 0;
    actor->model_roll = 0;
    actor->flags |= 6;
    RotMatrixYXZ(&actor->model_pitch, actor->rotation);
    Obj_model_set(actor, (s32)(&actor->variant));
    actor->mode = 1;
    actor->act = 0;
    actor->color = 0x2C808080;
    Small_obj17_floor_act_run(actor);
}

/* Runs the routine for the action byte. */
void Small_obj17_floor_act_run(SMALL_OBJ_WORK *obj) {
    Small_obj17_floor_act_tbl[obj->act](obj);
}

void Small_obj_free();

/* Mode 9: gives the small object slot back. */
void Small_obj17_floor_free(void) {
    Small_obj_free();
}

extern s8 Player_on_carrier;
extern void *Player_carrier;

/* Action: waits until the player stands on it, then changes to variant 2 and starts a delay
   of 30 frames. Stays queued for the test against solid objects. */
void Small_obj17_floor_act_wait(SMALL_OBJ_WORK *actor) {
    if (Player_on_carrier && Player_carrier == actor) {
        actor->act = 1;
        actor->variant = 2;
        Sound_call2(0x113, &actor->x);
        Obj_model_set(actor, (s32)(&actor->variant));
        actor->xD = 0x1E;
    }
    Obj_solid_add((UpdateActor *)actor, 5, -1, 0);
}

#include "stage_gate_pos.h"

extern void Obj_riders_release(u8 *);

/* Action: after the delay, bursts into rings of pieces over a grid of points, sets flag 0x60C
   if byte 5 is set, and goes to mode 2 (free). */
void Small_obj17_floor_act_collapse(SMALL_OBJ_WORK *actor) {
    GatePos pos;

    if ((s8)actor->xD != 0) {
        actor->xD--;
        Obj_solid_add((UpdateActor *)actor, 5, -1, 0);
        return;
    }
    pos = *(GatePos *)&actor->x;
    pos.y -= 0x301;
    pos.x -= 0x3E;
    pos.z -= 0x3E;
    Effect11_ring_spawn(0, 4, 1, &pos);
    pos.x -= 0x3E;
    pos.z -= 0x3E;
    Effect11_ring_spawn(0, 5, 1, &pos);
    pos.x -= 0x3E;
    Effect11_ring_spawn(0, 6, 1, &pos);
    pos.x -= 0x3E;
    Effect11_ring_spawn(0, 6, 1, &pos);
    pos.x = (u16)actor->x;
    pos.z = (u16)actor->z;
    pos.x += 0x3E;
    pos.z += 0x3E;
    Effect11_ring_spawn(0, 6, 1, &pos);
    pos.x += 0x3E;
    pos.z += 0x3E;
    Effect11_ring_spawn(0, 5, 1, &pos);
    pos.x += 0x3E;
    Effect11_ring_spawn(0, 4, 1, &pos);
    pos.x += 0x3E;
    Effect11_ring_spawn(0, 6, 1, &pos);
    pos.x = (u16)actor->x;
    pos.z = (u16)actor->z;
    pos.x -= 0x3E;
    pos.z += 0x3E;
    Effect11_ring_spawn(0, 5, 1, &pos);
    pos.x -= 0x3E;
    pos.z += 0x3E;
    Effect11_ring_spawn(0, 6, 1, &pos);
    pos.x -= 0x3E;
    Effect11_ring_spawn(0, 6, 1, &pos);
    pos.x -= 0x3E;
    Effect11_ring_spawn(0, 4, 1, &pos);
    pos.x = (u16)actor->x;
    pos.z = (u16)actor->z;
    pos.x += 0x3E;
    pos.z -= 0x3E;
    Effect11_ring_spawn(0, 6, 1, &pos);
    pos.x += 0x3E;
    pos.z -= 0x3E;
    Effect11_ring_spawn(0, 4, 1, &pos);
    pos.x += 0x3E;
    Effect11_ring_spawn(0, 5, 1, &pos);
    pos.x += 0x3E;
    Effect11_ring_spawn(0, 4, 1, &pos);
    Obj_riders_release(actor);
    if (actor->x5 != 0) {
        Sce_flag_on(0x60C);
    }
    actor->mode = 2;
    Sound_call2(0x114, &actor->x);
}

/* Entry: runs the mode routine. */
void Small_obj17_floor_v2_run(SMALL_OBJ_WORK *obj) {
    Small_obj17_floor_mode_tbl[obj->mode](obj);
}

/* Does nothing. */
void Small_obj17_variant3_run(void) {
}

extern s32 (*Small_obj17_swing_mode_tbl[])();

/* Variant routine of the small object that turns when the player comes near: runs the mode,
   then builds the matrix at 0x18 from the angles at 0x30 with scale 0x1000. */
void Small_obj17_swing_main(SMALL_OBJ_WORK *actor) {
    s32 scale[3];

    Small_obj17_swing_mode_tbl[actor->mode](actor);
    RotMatrixYXZ((u8 *)actor + 0x30, actor->rotation);
    scale[0] = 0x1000;
    scale[1] = 0x1000;
    scale[2] = 0x1000;
    ScaleMatrix((s32)(actor->rotation), scale);
}

/* First frame: sets the model and changes the model of one of two map blocks (by byte 0xC). */
void Small_obj17_swing_init(SMALL_OBJ17_TURNER_WORK *actor) {
    s16 pos[4];
    s32 value;

    actor->model_pitch = 0;
    actor->model_heading = 0;
    actor->model_roll = 0;
    actor->flags |= 6;
    Obj_model_set(actor, (s32)(&actor->variant));
    value = 0x2C808080;
    actor->color = value;
    value = (s8)actor->xC;
    actor->mode = 1;
    actor->xD = 0x28;
    actor->act = 0;
    actor->xE = 0x78;
    if (value == 0) {
        pos[0] = -0x900;
        pos[1] = -0x12B;
        pos[2] = -0x2300;
        Map_block_model_set(Map_area_cell_get(2, pos), 0x61302);
    } else {
        pos[0] = -0x1700;
        pos[1] = -0x2AB;
        pos[2] = -0x2300;
        Map_block_model_set(Map_area_cell_get(2, pos), 0x61402);
    }
}

/* Runs the routine for the action byte. */
void Small_obj17_swing_act_run(SMALL_OBJ_WORK *obj) {
    Small_obj17_swing_act_tbl[obj->act](obj);
}

extern s32 Vec_distance(void *, void *);
extern s32 Vec_facing_check_fixed(void *, s32, s32, void *, s32, s32);
extern void Map_block_model_set();
extern s32 Map_area_cell_get();

/* Action: waits until the player is within 0x384 and inside a narrow window a quarter
   turn from its heading, then
   starts the turn, changes the map block's model and plays a sound. */
void Small_obj17_swing_act_wait(SMALL_OBJ17_TURNER_WORK *actor) {
    s32 centre[4];
    s16 pos[4];
    PLAYER_WORK *player = (u8 *)&Player_work;

    if (Vec_distance(&player->x, &actor->x) < 0x384) {
        centre[0] = actor->x << 16;
        centre[1] = actor->y << 16;
        centre[2] = actor->z << 16;
        if (Vec_facing_check_fixed(centre, actor->model_heading + 0x400, 0x100, &player->x_fixed, Player_heading, 0x800) != 0) {
            actor->act = 1;
            if ((s8)actor->xC == 0) {
                pos[0] = -0x900;
                pos[1] = -0x12B;
                pos[2] = -0x2300;
                Map_block_model_set(Map_area_cell_get(2, pos), 0x60302);
            } else {
                pos[0] = -0x1700;
                pos[1] = -0x2AB;
                pos[2] = -0x2300;
                Map_block_model_set(Map_area_cell_get(2, pos), 0x60402);
            }
            Sound_call2(0x175, &actor->x);
        }
    }
}

/* Action: turns the angle about Z down by 0x50 a frame until it reaches 0xC00 (a quarter
   turn), then goes to action 2. */
void Small_obj17_swing_act_turn(SMALL_OBJ17_TURNER_WORK *actor) {
    s32 angle = ((u16)actor->model_roll - 0x50) & 0xFFF;

    actor->model_roll = angle;
    if (angle < 0xC01) {
        actor->model_roll = 0xC00;
        actor->act = 2;
    }
}

/* Does nothing. */
void Small_obj17_swing_act2(void) {
}

void Small_obj_free();

/* Mode 9: gives the small object slot back. */
void Small_obj17_swing_free(void) {
    Small_obj_free();
}

/* Does nothing. */
void Small_obj17_variant5_run(void) {
}

extern void (*Small_obj17_switch_mode_tbl[])(u8 *);

/* Variant routine of the timed switch: runs the mode, then builds the matrix with its height
   scaled by the word at 0x2C. */
void Small_obj17_switch_main(SMALL_OBJ17_SWITCH_WORK *actor) {
    s16 rot[4];
    s32 scale[3];

    Small_obj17_switch_mode_tbl[actor->mode](actor);
    rot[0] = 0;
    rot[1] = 0;
    rot[2] = 0;
    RotMatrixYXZ(rot, actor->rotation);
    scale[0] = 0x1000;
    scale[1] = actor->height_scale;
    scale[2] = 0x1000;
    ScaleMatrix((s32)(actor->rotation), scale);
}

/* First frame of the timed switch: sets the model and full height and goes to mode 1. */
void Small_obj17_switch_init(SMALL_OBJ17_SWITCH_WORK *actor) {
    actor->rotation[0] = 0x1000;
    actor->rotation[1] = 0;
    actor->rotation[2] = 0x1000;
    actor->rotation[3] = 0;
    actor->rotation[4] = 0x1000;
    actor->height_scale = 0;
    actor->matrix_y = 0;
    actor->matrix_z = 0;
    actor->flags |= 6;
    Obj_model_set(actor, (s32)(&actor->variant));
    actor->mode = 1;
    actor->act = 0;
    actor->step = 0;
    actor->color = 0x2C808080;
    actor->height_scale = 0x1000;
}

#include "stage_piece_pos.h"

extern void (*Small_obj17_switch_act_tbl[])(u8 *);

/* One frame of the timed switch: adds a hit sphere in front of it; a hit word starts (or
   restarts) action 1. Then runs the action. */
void Small_obj17_switch_play(SMALL_OBJ17_SWITCH_WORK *actor) {
    PiecePos pos;
    s32 *hit = (s32 *)(&actor->hit_word);

    if (*hit != 0) {
        actor->act = 1;
    }
    pos = *(PiecePos *)&actor->x;
    pos.y -= 0x28;
    pos.z -= 0x80;
    Hit_sphere_add(&pos, 0x3C, 0, 0xC000, actor->id, hit, 0x4000000, 0, 0x80);
    Small_obj17_switch_act_tbl[actor->act](actor);
    actor->hit_word = 0;
}

void Small_obj_free();

/* Mode 9: gives the small object slot back. */
void Small_obj17_switch_free(void) {
    Small_obj_free();
}

/* Does nothing. */
void Small_obj17_switch_act0(void) {
}

/* Action: turns on the story flag byte 5 picks (0x605, 0x606, 0x604), with a sound if it was
   off, flattens the switch and starts a wait of 0x80 frames. */
void Small_obj17_switch_act_on(SMALL_OBJ17_SWITCH_WORK *actor) {
    s32 *scale_y = (s32 *)((u8 *)actor + 0x2C);

    if (actor->options == 0) {
        if (Sce_flag_test(0x605) == 0) {
            Sound_call2(0x11E, &actor->x);
        }
        Sce_flag_on(0x605);
    } else if (actor->options == 1) {
        if (Sce_flag_test(0x606) == 0) {
            Sound_call2(0x11E, &actor->x);
        }
        Sce_flag_on(0x606);
    } else if (actor->options == 2) {
        if (Sce_flag_test(0x604) == 0) {
            Sound_call2(0x11E, &actor->x);
        }
        Sce_flag_on(0x604);
    }
    *scale_y = 0x10;
    actor->act = 2;
    actor->xB = 0x80;
}

extern void Sce_flag_off(s32);

/* Action: after the wait, restores the height and turns the flag off again. */
void Small_obj17_switch_act_off_wait(SMALL_OBJ17_SWITCH_WORK *actor) {
    if (actor->xB != 0) {
        actor->xB--;
        return;
    }
    actor->height_scale = 0x1000;
    actor->act = 0;
    if (actor->options == 0) {
        Sce_flag_off(0x605);
    } else if (actor->options == 1) {
        Sce_flag_off(0x606);
    } else if (actor->options == 2) {
        Sce_flag_off(0x604);
    }
}

extern void (*Small_obj17_barrier_mode_tbl[])(u8 *);

/* Variant routine of the barrier: runs the mode, then builds the matrix turned a quarter
   turn, with its height scaled by the word at 0x2C. */
void Small_obj17_barrier_main(SMALL_OBJ17_BARRIER_WORK *actor) {
    s16 rot[4];
    s32 scale[3];

    Small_obj17_barrier_mode_tbl[actor->mode](actor);
    rot[0] = 0;
    rot[1] = 0x400;
    rot[2] = 0;
    RotMatrixYXZ(rot, actor->rotation);
    scale[0] = 0x1000;
    scale[1] = actor->height_scale;
    scale[2] = 0x1000;
    ScaleMatrix((s32)(actor->rotation), scale);
}

extern u8 *Small_obj_alloc();
extern void Small_obj17_barrier_play(SMALL_OBJ17_BARRIER_WORK *);

/* First frame of the barrier: sets it up at full height, puts a small object of kind 0x16 at a
   fixed place for this stage and runs the play routine. */
void Small_obj17_barrier_init(SMALL_OBJ_WORK *actor) {
    SMALL_OBJ_WORK *child;
    s32 *scale_y;

    actor->rotation[0] = 0x1000;
    /* 0x1C and 0x24: words of rotation. 0x2C to 0x34: translation of the matrix (0x2C is later the height scale).
       Offsets stay: member stores change the code. */
    M2C_FIELD(actor, s32 *, 0x1C) = 0;
    actor->rotation[2] = 0x1000;
    M2C_FIELD(actor, s32 *, 0x24) = 0;
    actor->rotation[4] = 0x1000;
    M2C_FIELD(actor, s32 *, 0x2C) = 0;
    M2C_FIELD(actor, s32 *, 0x30) = 0;
    M2C_FIELD(actor, s32 *, 0x34) = 0;
    actor->flags |= 6;
    scale_y = (s32 *)((u8 *)actor + 0x2C);
    if (*(s8 *)&Game_stage_no == 0xE) {
        Obj_model_set(actor, (s32)(&actor->variant));
    } else {
        Obj_model_set(actor, (s32)(&actor->xC));
    }
    actor->color = 0x2E808080;
    actor->mode = 1;
    actor->act = 0;
    actor->step = 0;
    *scale_y = 0x1000;
    child = Small_obj_alloc();
    if (child != 0) {
        child->flags = 1;
        child->kind = 0x16;
        child->variant = 0;
        child->xC = 0;
        child->xD = 0;
        child->xE = 0;
        child->xF = 0;
        child->mode = 0;
        child->act = 0;
        child->step = 0;
        if (*(s8 *)&Game_stage_no == 0xE) {
            child->x = 0x4FE;
            child->y = -0x256;
            child->z = 0xB00;
        } else {
            child->x = -0x100;
            child->y = -0xDC;
            child->z = 0x300;
        }
        ((SMALL_OBJ17_BARRIER_WORK *)actor)->sealed_object = child;
    }
    Small_obj17_barrier_play(actor);
}

extern s32 Moji_word __asm__("Moji_flag");
extern void MojiTaskKill();
extern s32 MojiTaskExec2(s32, s32);

/* One frame of the barrier. When its first story flag is set it shows a message and holds the
   player. If the second flag is on and the first answer is picked, it sinks, is freed with its
   kind 0x16 object, sets the area's done flag and fades; otherwise it clears the first flag. */
void Small_obj17_barrier_play(SMALL_OBJ17_BARRIER_WORK *actor) {
    PiecePos pos;
    PLAYER_WORK *player;
    s32 *scale_y;
    u16 *stage;
    s32 flag;

    pos = *(PiecePos *)&actor->x;
    pos.y -= 0x96;
    Hit_sphere_add(&pos, 0x96, 0, 0x8000, actor->id, (s32 *)(&actor->hit_word), 0x4000001, 0, 0x80);
    player = (u8 *)&Player_work;
    scale_y = (s32 *)(&actor->height_scale);
    if (actor->step == 0) {
        if (*(s8 *)&Game_stage_no == 0xE) {
            flag = 0x608;
        } else {
            flag = 0x605;
        }
        if (Sce_flag_test(flag) != 0) {
            MojiTaskKill();
            MojiTaskExec2(0, 9);
            actor->step = 1;
            Player_status_flag |= 0x40;
        }
    }
    stage = &Game_stage_no;
    if (*(s8 *)stage == 0xE) {
        flag = 0x60B;
    } else {
        flag = 0x608;
    }
    if (actor->step == 1 && Moji_word >= 0) {
        if (Sce_flag_test(flag) != 0) {
            if (*(u8 *)&Moji_word == 0) {
                if (actor->sink_sound_played == 0) {
                    Sound_call2(0x17A, &actor->x);
                    actor->sink_sound_played++;
                }
                if (*scale_y != 0) {
                    *scale_y -= 0x40;
                } else {
                    actor->mode = 2;
                    player->control &= 0xBF;
                    if (*(s8 *)stage == 0xE) {
                        Sce_flag_on(0x1E);
                    } else {
                        Sce_flag_on(0x27);
                    }
                    (actor->sealed_object)[8] = 2;
                    Screen_fade_start(8);
                }
            } else {
                player->control &= 0xBF;
                actor->step = 0;
                if (*(s8 *)stage == 0xE) {
                    Sce_flag_off(0x608);
                } else if (*(s8 *)stage == 0x14) {
                    Sce_flag_off(0x605);
                }
            }
        } else {
            player->control &= 0xBF;
            actor->step = 0;
                if (*(s8 *)stage == 0xE) {
                    Sce_flag_off(0x608);
                } else if (*(s8 *)stage == 0x14) {
                    Sce_flag_off(0x605);
                }
        }
    }
}

void Small_obj_free();

/* Mode 9: gives the small object slot back. */
void Small_obj17_barrier_free(void) {
    Small_obj_free();
}

/* Runs the routine for the variant byte. */
void Small_obj08_main(SMALL_OBJ_WORK *obj) {
    Small_obj08_variant_tbl[obj->variant](obj);
}

/* Entry: runs the mode routine. */
void Small_obj08_signal_run(SMALL_OBJ08_WORK *obj) {
    Small_obj08_signal_mode_tbl[obj->mode](obj);
}

/* First frame of the signal object (variant 0): sets the model and a neutral colour, takes
   the story flag it watches (0x605, 0x606 or 0x604 by byte 5) and runs the play routine. */
void Small_obj08_signal_init(SMALL_OBJ08_SIGNAL_WORK *actor) {
    actor->rotation[0] = 0x1000;
    actor->rotation[1] = 0;
    actor->rotation[2] = 0x1000;
    actor->rotation[3] = 0;
    actor->rotation[4] = 0x1000;
    *(s32 *)&actor->model_pitch = 0;
    *(s32 *)&actor->model_roll = 0;
    *(s32 *)&actor->watched_flag = 0;
    actor->model_pitch = 0;
    actor->model_heading = 0;
    actor->model_roll = 0;
    actor->flags |= 6;
    Obj_model_set(actor, 0);
    actor->mode = 1;
    actor->act = 0;
    actor->step = 0;
    actor->timer = 0;
    actor->color = 0x2C808080;
    if (actor->signal_no == 0) {
        actor->watched_flag = 0x605;
    } else if (actor->signal_no == 1) {
        actor->watched_flag = 0x606;
    } else {
        actor->watched_flag = 0x604;
    }
    Small_obj08_signal_play(actor);
}

extern s32 (*Small_obj08_signal_act_tbl[])();

/* One frame of the signal object: runs the action, then builds the matrix at 0x18 from the
   angles at 0x2C with scale 0x200. */
void Small_obj08_signal_play(SMALL_OBJ_WORK *actor) {
    s32 scale[3];

    Small_obj08_signal_act_tbl[actor->act](actor);
    RotMatrixYXZ((u8 *)actor + 0x2C, actor->rotation);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix((s32)(actor->rotation), scale);
}

void Small_obj_free();

/* Mode 9: gives the small object slot back. */
void Small_obj08_signal_free(void) {
    Small_obj_free();
}

/* Action: while its flag is off, shows its own colour (by byte 5) for a moment every 0x80
   frames; once the flag is on, keeps that colour and goes to action 1. */
void Small_obj08_signal_act_blink(SMALL_OBJ08_SIGNAL_WORK *actor) {
    if (!Sce_flag_test(actor->watched_flag)) {
        if (actor->step) {
            if (actor->timer == 0) {
                actor->color = 0x2C808080;
                actor->step = 0;
                actor->timer = 0x80;
            } else {
                actor->timer--;
            }
        } else {
            if (actor->timer == 0) {
                if (actor->signal_no == 0) {
                    actor->color = 0x2C108010;
                } else if (actor->signal_no == 1) {
                    actor->color = 0x2C108080;
                } else {
                    actor->color = 0x2C101080;
                }
                actor->step = 1;
                actor->timer = 2;
            } else {
                actor->timer--;
            }
        }
    } else {
        actor->act = 1;
        if (actor->signal_no == 0) {
            actor->color = 0x2C108010;
        } else if (actor->signal_no == 1) {
            actor->color = 0x2C108080;
        } else {
            actor->color = 0x2C101080;
        }
    }
}

/* Action: stays lit until the watched flag is off again, then returns to blinking. */
void Small_obj08_signal_act_lit(SMALL_OBJ08_SIGNAL_WORK *actor) {
    if (Sce_flag_test((s32) actor->watched_flag) == 0) {
        actor->act = 0;
        actor->step = 0;
        actor->timer = 0;
    }
}

/* Entry: runs the mode routine. */
void Small_obj08_panel_run(SMALL_OBJ08_WORK *obj) {
    Small_obj08_panel_mode_tbl[obj->mode](obj);
}

#include "stage_panel_quad.h"
extern PanelVec Small_obj08_panel_uv_save_row0[][16];
extern u16 Small_obj08_panel_height_save[][25];
extern s32 Map_block_models[];
extern void *Small_obj08_panel_model_key;
PanelVec *Model_face_get();
void Model_face_uv_set();
s32 Model_find();
s32 Map_cell_get(u16 *);

/* First frame of a panel (variants 1 to 3), a face grid of 16 faces and 25 vertices. The
   scrolling changes the model itself, so it saves the texture corners and vertex heights;
   once flag 0x62D is set, it first writes the saved corners back. */
void Small_obj08_panel_init(SMALL_OBJ08_PANEL_WORK *actor) {
    PanelVec uv;
    PanelVec *src;
    u32 i;
    MODEL_MESH *model;
    s32 cell;

    actor->matrix_y = 0x400;
    actor->block_swapped = 0;
    actor->flags |= 6;
    Obj_model_set(actor, (s32)(&actor->variant));
    actor->color = 0x02808080;
    if (Sce_flag_test(0x62D)) {
        for (i = 0; i < 16; i++) {
            uv = Small_obj08_panel_uv_save_row0[actor->variant][i];
            Model_face_uv_set(actor->model, i | 0x10000, &uv);
        }
    }
    if (actor->variant == 3) {
        Sce_flag_on(0x62D);
    }
    for (i = 0; i < 16; i++) {
        src = Model_face_get(actor->model, i | 0x10000);
        Small_obj08_panel_uv_save_row0[actor->variant][i] = *src;
    }
    model = ((MODEL_DATA *)actor->model)->parts;
    src = (PanelVec *)model->points;
    for (i = 0; i < 25; i++) {
        Small_obj08_panel_height_save[actor->variant][i] = src[i].b;
    }
    actor->step = (actor->variant - 1) << 4;
    cell = Map_cell_get((u16 *)(&actor->x));
    actor->map_cell = cell;
    /* old_block_model; stays an offset: a member store changes the code. */
    M2C_FIELD(actor, s32 *, 0xC) = Map_block_models[cell * 3];
    actor->swap_block_model = Model_find(Small_obj08_panel_model_key);
    actor->mode = 1;
    actor->act = 0;
    actor->timer = 0;
}

typedef struct { s16 x, y, z, pad; } Vec16_8010C1C0;
typedef struct { u8 x0, y0, x1, y1, x2, y2, x3, y3; } Corners_8010C1C0;

#define FLAG_8010C1C0(n) ((s32 (*)(s32))Sce_flag_test)(n)

/* One frame of a panel. Each variant watches one story flag (1: 0x604; 2: 0x606; 3: 0x605).
   While it is off the panel is drawn with scrolling texture and jittering vertices, with a
   sound every 0x18 frames; once on it is drawn black. Variant 2 also changes a map block's
   model once all three flags are on, and back if one goes off. Every panel turns to the side
   the player is on. */
void Small_obj08_panel_play(SMALL_OBJ08_PANEL_WORK *actor) {
    extern Corners_8010C1C0 Small_obj08_panel_uv_save[][16];
    extern Corners_8010C1C0 Small_obj08_panel_uv_tbl[];
    Vec16_8010C1C0 rot;
    Corners_8010C1C0 quad;
    PLAYER_WORK *player = (u8 *)&Player_work;
    u32 i;
    u8 scroll;
    PanelVec *vertex;
    s8 done;

    if (actor->variant == 1) {
        if (FLAG_8010C1C0(0x604)) {
            done = 1;
            actor->timer = 0;
        } else {
            done = 0;
            if (++actor->timer == 0x18) {
                ((s32 (*)(s32, void *))Sound_call2)(0x11D, &actor->x);
                actor->timer = 0;
            }
        }
    } else if (actor->variant == 2) {
        if (!FLAG_8010C1C0(0x604) || !FLAG_8010C1C0(0x605) || !FLAG_8010C1C0(0x606)) {
            if (actor->block_swapped != 0) {
                rot.x = -0x2100;
                rot.y = -0xC81;
                rot.z = 0x1500;
                Map_block_model_set(Map_area_cell_get(0, &rot), 0x71202);
                actor->block_swapped = 0;
            }
        }
        if (FLAG_8010C1C0(0x606)) {
            done = 1;
            actor->timer = 0;
        } else {
            done = 0;
            if (++actor->timer == 0x18) {
                ((s32 (*)(s32, void *))Sound_call2)(0x11B, &actor->x);
                actor->timer = 0;
            }
        }
    } else {
        if (FLAG_8010C1C0(0x605)) {
            done = 1;
            actor->timer = 0;
        } else {
            done = 0;
            if (++actor->timer == 0x18) {
                ((s32 (*)(s32, void *))Sound_call2)(0x11A, &actor->x);
                actor->timer = 0;
            }
        }
    }
    if (!done) {
        actor->color = 0x2808080;
        actor->step += 2;
        if (actor->step >= 0x40) {
            actor->step = 0;
        }
        scroll = actor->step;
        for (i = 0; i < 16; i++) {
            quad = Small_obj08_panel_uv_tbl[i];
            quad.x0 = Small_obj08_panel_uv_save[actor->variant - 1][i].x0 + scroll;
            quad.x1 = Small_obj08_panel_uv_save[actor->variant - 1][i].x1 + scroll;
            quad.x2 = Small_obj08_panel_uv_save[actor->variant - 1][i].x2 + scroll;
            quad.x3 = Small_obj08_panel_uv_save[actor->variant - 1][i].x3 + scroll;
            quad.y0 = Small_obj08_panel_uv_save[actor->variant - 1][i].y0 - (actor->variant - 1) * 16;
            quad.y1 = Small_obj08_panel_uv_save[actor->variant - 1][i].y1 - (actor->variant - 1) * 16;
            quad.y2 = Small_obj08_panel_uv_save[actor->variant - 1][i].y2 - (actor->variant - 1) * 16;
            quad.y3 = Small_obj08_panel_uv_save[actor->variant - 1][i].y3 - (actor->variant - 1) * 16;
            Model_face_uv_set(actor->model, i | 0x10000, &quad);
        }
        vertex = *(PanelVec **)(((MODEL_DATA *)actor->model)->parts + 0x24);
        for (i = 0; i < 25; i++) {
            vertex[i].b = Small_obj08_panel_height_save[actor->variant][i] - ((rand() & 7) - 4);
        }
    } else {
        actor->color = 0x2000000;
        if (actor->variant == 2) {
            if (FLAG_8010C1C0(0x604) && FLAG_8010C1C0(0x605) && FLAG_8010C1C0(0x606)) {
                if (actor->variant == 2 && actor->block_swapped == 0) {
                    actor->block_swapped = 1;
                    rot.x = -0x2100;
                    rot.y = -0xC81;
                    rot.z = 0x1500;
                    Map_block_model_set(Map_area_cell_get(0, &rot), 0x70202);
                }
            }
        }
    }
    if (player->x >= -0x211F) {
        rot.x = 0;
        rot.y = 0x800;
        rot.z = 0;
    } else {
        rot.x = 0;
        rot.y = 0;
        rot.z = 0;
    }
    RotMatrixYXZ(&rot, actor->rotation);
}
#undef FLAG_8010C1C0

void Small_obj_free();

/* Mode 9: gives the small object slot back. */
void Small_obj08_panel_free(void) {
    Small_obj_free();
}

void Small_obj2C_list_spawn_by_flags();
void Small_obj2C_list_spawn();

typedef struct {
    u8 pad0[8];
    u8 count, opened;
    u8 padA[0x22];
    s32 flags[3];
} Actor_8010C6B4;

typedef struct {
    s8 number;
} Area_8010C6B4;

/* Small object 0x2C: each stage has three story flags and this counts the ones set, setting one, two or three
   flags of a second group to match. Then stage 0xE spawns the area's list and frees itself, stage 0x14 spawns
   it once and stays, and other stages spawn none; in stage 0x13 the first flag also shows a message once. When
   the stage's closing flag is set it only frees itself. */
void Small_obj2C_main(void *arg) {
    Actor_8010C6B4 *actor = arg;
    void *entry = NULL;
    u8 found = 0;
    s32 *flags = actor->flags;
    s32 done, first, second, third;
    extern void *Small_obj2C_st0E_list_tbl[];
    extern void *Small_obj2C_st14_list_tbl[];

    if (*(s8 *)&Game_stage_no == 0xE) {
        done = 0x1E;
        first = 0x609;
        second = 0x60A;
        third = 0x60B;
        actor->flags[0] = 0x52E;
        actor->flags[1] = 0x52F;
        actor->flags[2] = 0x530;
    } else if (*(s8 *)&Game_stage_no == 0x14) {
        done = 0x27;
        first = 0x606;
        second = 0x607;
        third = 0x608;
        actor->flags[0] = 0x531;
        actor->flags[1] = 0x532;
        actor->flags[2] = 0x533;
    } else {
        done = 0x44;
        first = 0x63E;
        second = 0x63F;
        third = 0x640;
        actor->flags[0] = 0x534;
        actor->flags[1] = 0x535;
        actor->flags[2] = 0x536;
    }
    if (!((s32 (*)(s32))Sce_flag_test)(done)) {
        if (((s32 (*)(s32))Sce_flag_test)(flags[0])) {
            found++;
        }
        if (((s32 (*)(s32))Sce_flag_test)(flags[1])) {
            found++;
        }
        if (((s32 (*)(s32))Sce_flag_test)(flags[2])) {
            found++;
        }
        if (found == 1) {
            ((void (*)(s32))Sce_flag_on)(first);
            if (*(s8 *)&Game_stage_no == 0x13 && !((s32 (*)(s32))Sce_flag_test)(0x4B) && !(*(s32 *)&Moji_flag & 0x800000)) {
                ((void (*)(s32))Sce_flag_on)(0x4B);
                ((s32 (*)(s32, s32))MojiTaskExec2)(4, 0xE);
                actor->count++;
            }
        } else if (found == 2) {
            ((void (*)(s32))Sce_flag_on)(first);
            ((void (*)(s32))Sce_flag_on)(second);
        } else if (found == 3) {
            ((void (*)(s32))Sce_flag_on)(first);
            ((void (*)(s32))Sce_flag_on)(second);
            ((void (*)(s32))Sce_flag_on)(third);
        }
        if (*(s8 *)&Game_stage_no == 0xE) {
            entry = Small_obj2C_st0E_list_tbl[*(s8 *)&Game_area_no];
        } else if (*(s8 *)&Game_stage_no == 0x14) {
            entry = Small_obj2C_st14_list_tbl[*(s8 *)&Game_area_no];
        }
        if (*(s8 *)&Game_stage_no == 0xE) {
            ((void (*)(void *, void *))Small_obj2C_list_spawn_by_flags)(actor, entry);
            ((void (*)(void *))Small_obj_free)(actor);
        } else if (*(s8 *)&Game_stage_no == 0x14) {
            if (actor->opened == 0) {
                ((void (*)(void *, void *))Small_obj2C_list_spawn)(actor, entry);
                actor->opened = 1;
            }
        }
    } else {
        ((void (*)(void *))Small_obj_free)(actor);
    }
}

#include "stage_room_spawn.h"

extern u8 *Shot_alloc();

/* Spawns a list of actors, shots and small objects, ended by a first byte of -1. Story flags of the owner leave
   out actor kind 0x35 and some of shot kind 0x2A. A skipped actor also makes every actor right after it be
   skipped, until an entry of another class. */
void Small_obj2C_list_spawn_by_flags(SMALL_OBJ2C_WORK *actor, RoomSpawn *entry) {
    s32 *flags = (s32 *)(&actor->flag_numbers[0]);
    s8 skip = 0;
    OBJ_WORK *work;
    SMALL_OBJ_WORK *part;

    do {
        if (entry->kind == 0x20) {
            if (entry->type == 0x35 && Sce_flag_test(flags[2]) != 0) {
                skip = 1;
            }
            if (skip == 0) {
                if (Sce_flag_test(0x60C) != 0) {
                    Sce_flag_off(0x60C);
                }
                work = Actor_alloc();
                if (work != 0) {
                    work->flags = entry->flags;
                    work->kind = entry->type;
                    work->variant = entry->variant;
                    work->x4 = entry->param4;
                    work->x5 = entry->param5;
                    work->heading = entry->angle << 4;
                    work->xC = entry->value8;
                    work->xD = entry->value9;
                    work->xE = entry->valueA;
                    work->xF = entry->valueB;
                    work->x = entry->x;
                    work->y = entry->y;
                    work->z = entry->z;
                    work->x_fixed = work->x << 16;
                    work->y_fixed = work->y << 16;
                    work->z_fixed = work->z << 16;
                }
            }
        } else {
            skip = 0;
            if (entry->kind == 0x60) {
                if (entry->type == 0x2A) {
                    if (entry->value8 == 2) {
                        skip = Sce_flag_test(flags[0]) != 0;
                    } else if (entry->value8 == 1 && Sce_flag_test(flags[1]) != 0) {
                        skip = 1;
                    }
                }
                if (skip == 0) {
                    work = Shot_alloc();
                    if (work != 0) {
                        work->flags = entry->flags;
                        work->kind = entry->type;
                        work->variant = entry->variant;
                        work->x4 = entry->param4;
                        work->x5 = entry->param5;
                        work->heading = entry->angle << 4;
                        work->xC = entry->value8;
                        work->xD = entry->value9;
                        work->xE = entry->valueA;
                        work->xF = entry->valueB;
                        work->x = entry->x;
                        work->y = entry->y;
                        work->z = entry->z;
                        work->x_fixed = work->x << 16;
                        work->y_fixed = work->y << 16;
                        work->z_fixed = work->z << 16;
                    }
                }
            } else if (entry->kind == 0xE0) {
                part = Small_obj_alloc();
                if (part != 0) {
                    part->flags = entry->flags;
                    part->kind = entry->type;
                    part->variant = entry->variant;
                    part->x4 = entry->param4;
                    part->x5 = entry->param5;
                    part->xC = entry->value8;
                    part->xD = entry->value9;
                    part->xE = entry->valueA;
                    part->xF = entry->valueB;
                    part->x = entry->x;
                    part->y = entry->y;
                    part->z = entry->z;
                }
            }
        }
        entry++;
    } while (entry->flags != -1);
}

/* Spawns a list of actors and small objects, ended by a first byte of -1. Shot entries are passed over and no
   story flag is tested. */
void Small_obj2C_list_spawn(SMALL_OBJ_WORK *actor, RoomSpawn *entry) {
    OBJ_WORK *work;
    SMALL_OBJ_WORK *part;

    while (entry->flags != -1) {
        if (entry->kind == 0x20) {
            work = Actor_alloc();
            if (work != 0) {
                work->flags = entry->flags;
                work->kind = entry->type;
                work->variant = entry->variant;
                work->x4 = entry->param4;
                work->x5 = entry->param5;
                work->heading = entry->angle << 4;
                work->xC = entry->value8;
                work->xD = entry->value9;
                work->xE = entry->valueA;
                work->xF = entry->valueB;
                ((RoomActor *)work)->x = entry->x;
                ((RoomActor *)work)->y = entry->y;
                ((RoomActor *)work)->z = entry->z;
                ((RoomActor *)work)->posX = ((RoomActor *)work)->x << 16;
                ((RoomActor *)work)->posY = ((RoomActor *)work)->y << 16;
                ((RoomActor *)work)->posZ = ((RoomActor *)work)->z << 16;
            }
        } else if (entry->kind == 0xE0) {
            part = Small_obj_alloc();
            if (part != 0) {
                part->flags = entry->flags;
                part->kind = entry->type;
                part->variant = entry->variant;
                part->x4 = entry->param4;
                part->x5 = entry->param5;
                part->xC = entry->value8;
                part->xD = entry->value9;
                part->xE = entry->valueA;
                part->xF = entry->valueB;
                part->x = entry->x;
                part->y = entry->y;
                part->z = entry->z;
            }
        }
        entry++;
    }
}

#include "stage_event_slot.h"
#include "stage_gte_macros.h"

typedef struct { s16 x, y, z, pad; } SVec_8010CE08;
typedef struct { s32 x, y, z, pad; } Vec_8010CE08;
typedef struct { s32 rotation[5]; s32 position[3]; } Matrix_8010CE08;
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
    SVec_8010CE08 pos;
    s32 color;
    s32 slot;
} Door_8010CE08;

/* Entry of one half of a two-part door. Variant 0xFF is not a half: it creates the halves for all
   the doors of the area and frees itself. A half runs the routine for its mode. Then, unless story flag 0x7B0 is set,
   it is drawn dim and see-through while the player is behind it as the camera sees it: farther away than
   the line from the door to a point 0x200 units to one side, and between the two on screen. */
void Small_obj2F_main(void *work) {
    /* The routine table follows the props' offsets. */
    extern struct { s16 offsets[2][4]; void (*routines[6])(); } Small_obj2F_offset_tbl;
    s32 Sce_flag_test();
    void RotMatrixY();
    void ApplyMatrix();
    void Small_obj2F_doors_spawn();
    Door_8010CE08 *door = work;
    SVec_8010CE08 playerScreen;
    SVec_8010CE08 besideScreen;
    SVec_8010CE08 doorScreen;
    SVec_8010CE08 beside;
    Vec_8010CE08 offset;
    Vec_8010CE08 playerView;
    Vec_8010CE08 besideView;
    Vec_8010CE08 doorView;
    Matrix_8010CE08 turn;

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
        gte_SetRotMatrix((Matrix_8010CE08 *)0x1F800008);
        gte_SetTransMatrix((Matrix_8010CE08 *)0x1F800008);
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

#include "stage_event_slot.h"
extern EventSlot slots[] asm("Map_block_models");

void Sound_call(s32, s32, s32);

/* Mode 2, the door opening: byte 0xB counts down and the width shrinks with it, turned by the quarter turns at
   0xC. On the last frame goes to the next mode, stops drawing the half, plays sound 0x185, clears story flag
   0x7B2 ("door moving") and gives the map block the model kept at 0x30. */
void Small_obj2F_open(SMALL_OBJ2F_WORK *door) {
    door->rotation[0] = 0x1000;
    door->rotation[1] = 0;
    door->rotation[2] = 0x1000;
    door->rotation[3] = 0;
    door->rotation[4] = 0x1000;
    *(s16 *)&door->rotation[0] = door->door_count << 8;
    RotMatrixY(door->quarter_turns << 10, door->rotation);
    if (--door->door_count == 0) {
        door->mode++;
        door->flags &= 0xFD;
        Sound_call(0x185, 0, 0);
        Sce_flag_off(0x7B2);
        slots[door->map_block].value = door->open_model;
    }
}

s32 Map_cell_get(u16 *);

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

/* Mode 5, after closing: gives the map block back the model kept at 0x2C and returns to mode 0. */
void Small_obj2F_block_restore(SMALL_OBJ2F_WORK *door) {
    Map_block_models[door->map_block * 3] = door->shut_model;
    door->mode = 0;
}

extern u8 Game_door_count;
extern s16 Stage_map_block_y_tbl[][6];
extern s16 Stage_map_block_z_tbl[][6];

typedef struct { s16 x, y, z, pad; } Vec16_8010D448;

typedef struct {
    s32 image;
    s32 model;
    s16 x, y, z;
    u8 parts[2];
} Prop_8010D448;

typedef struct { u8 area, room; Prop_8010D448 *props; } PropList_8010D448;

typedef struct {
    u8 u0, v0, u1, v1;
    u16 width, height;
    s16 *cells;
} AreaScratch_8010D448;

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
} Object_8010D448;

typedef struct { u8 value; } Count_8010D448;

typedef struct { s16 x, z; } Offset_8010D448;

#define SCRATCH_8010D448 ((AreaScratch_8010D448 *)0x1F800040)

/* Looks up the list of two-part doors for this stage and area. At every map block in the grid whose model is on
   the list, makes the two halves as small objects of kind 0x2F, one door number for each pair. */
void Small_obj2F_doors_spawn(void) {
    extern PropList_8010D448 Small_obj2F_door_list_tbl[];
    extern Offset_8010D448 Small_obj2F_offset_tbl[];
    Vec16_8010D448 pos;
    s32 i, n, x, cell;
    s32 left, right, top, bottom;
    s32 y, group, model;
    Prop_8010D448 *props = (Prop_8010D448 *)1;
    s32 found = 0;
    Object_8010D448 *object;

    for (i = 0; Small_obj2F_door_list_tbl[i].area != 0xFF; i++) {
        if (((s8 *)&Game_stage_no)[0] == Small_obj2F_door_list_tbl[i].area && ((s8 *)&Game_stage_no)[1] == Small_obj2F_door_list_tbl[i].room) {
            props = Small_obj2F_door_list_tbl[i].props;
            found = 1;
            break;
        }
    }
    if (found) {
        group = *(u8 *)&Game_door_count;
        left = SCRATCH_8010D448->u0;
        right = SCRATCH_8010D448->u1;
        top = SCRATCH_8010D448->v0;
        bottom = SCRATCH_8010D448->v1;
        for (y = top; y < bottom; y++) {
            for (x = left; x < right; x++) {
                cell = (SCRATCH_8010D448->cells + (x - left))[(y - top) * SCRATCH_8010D448->width];
                if (cell > 0) {
                    model = *((s32 *)slots[cell].value);
                    n = 0;
                    do {
                        if (props[n].model == model) {
                            for (i = 0; i < 2; i++) {
                                object = ((Object_8010D448 *(*)(void))Small_obj_alloc)();
                                if (object != NULL) {
                                    object->kind = 5;
                                    object->routine = 0x2F;
                                    object->stage = props[n].parts[i] >> 4;
                                    ((void (*)(void *, void *))Obj_model_set)(object, &object->stage);
                                    object->side = props[n].parts[i] & 0xF;
                                    object->group = group;
                                    pos = *(Vec16_8010D448 *)(0x8015C000 + cell * 12);
                                    object->x = (((Vec16_8010D448 *)(0x8015C000 + cell * 12))->x + props[n].x) + Small_obj2F_offset_tbl[object->side].x;
                                    object->z = Small_obj2F_offset_tbl[object->side].z + (Stage_map_block_z_tbl[cell][0] + props[n].z);
                                    object->y = Stage_map_block_y_tbl[cell][0] + props[n].y;
                                    object->matrix[0] = 0x1000;
                                    object->matrix[1] = 0;
                                    object->matrix[2] = 0x1000;
                                    object->matrix[3] = 0;
                                    object->matrix[4] = 0x1000;
                                    ((void (*)(s32, void *))RotMatrixY)(object->side << 10, object->matrix);
                                    object->cell = cell;
                                    object->model = ((s32 *)slots[cell].value);
                                    object->image = ((s32 (*)(s32))Model_find)(props[n].image);
                                }
                            }
                            group++;
                            ((Count_8010D448 *)&Game_door_count)->value++;
                        }
                        n++;
                    } while (props[n].image != 0);
                }
            }
        }
    }
}
#undef SCRATCH_8010D448

void *Sprite_queue_alloc();
extern s32 (*Effect11_mode_tbl[])();

/* Runs the mode. For a variant other than 0 it also queues a camera-facing sprite from
 * the record's colour, position, texture words and size. */
void Effect11_main(EFFECT11_WORK *effect) {
    u32 clut_page;
    SPRITE_PACKET *sprite;

    Effect11_mode_tbl[effect->mode]();
    if (effect->variant != 0) {
        sprite = Sprite_queue_alloc();
        sprite->color_code = (s32) effect->sprite_color;
        sprite->position_xy = (s32) *(s32 *)&effect->pos_x;
        sprite->position_z = (s32) *(s32 *)&effect->pos_z;
        sprite->uv0_clut = (s32) effect->sprite_uv_first;
        sprite->uv1_page = (s32) effect->sprite_uv_second;
        clut_page = effect->sprite_uv_rest;
        sprite->uv2 = (s32) (clut_page & 0xFFFF);
        sprite->uv3 = (u32) (clut_page >> 0x10);
        sprite->size = (s32) effect->size;
    }
}

/* Gives the piece 16 frames for its fade and goes to mode 1. Variant 0 also sets bit 1
 * of the first byte (the other variants are drawn by the entry routine). */
void Effect11_init(EFFECT11_WORK *effect) {
    if (effect->variant == 0) {
        effect->flags = (u8) (effect->flags | 2);
    }
    effect->fade_timer = 0x10;
    effect->mode++;
}

/* Moves the piece under gravity; when it stops rising (y speed no longer negative) it
 * goes on to the fade. */
void Effect11_play(EFFECT11_WORK *effect) {
    u16 speed_y;

    effect->pos_x = (u16) (effect->pos_x + (u16)effect->speed_x);
    speed_y = effect->speed_y + effect->gravity;
    effect->speed_y = speed_y;
    effect->pos_y += speed_y;
    effect->pos_z = (u16) (effect->pos_z + (u16)effect->speed_z);
    if ((s16) effect->speed_y >= 0) {
        effect->mode++;
    }
}

#include "stage_spark_80114fb4.h"

/* Keeps moving the piece while its grey level drops to 0 over its remaining frames,
 * then goes to the next mode, which frees it. */
void Effect11_fade(Spark80114FB4 *piece) {
    s32 level;

    if (--piece->life == 0) {
        piece->routine++;
    }
    level = piece->life << 3;
    piece->color = (((level << 16)|0x2E000000)|(level << 8))|level;
    piece->x += piece->vx;
    piece->vy += piece->gravity;
    piece->y += piece->vy;
    piece->z += piece->vz;
}

/* Frees the effect record. The argument is passed through to Effect_free untouched. */
void Effect11_mode3(void) {
    Effect_free();
}

#include "stage_burst_115270.h"
extern BurstA115270 Effect11_burst_tbl[];
extern BurstB115270 Effect11_burst_alt_tbl[];

/* Spawns `count` effects of kind 0x11 around `pos`, their directions spread round the circle from a
   random start. `kind` becomes their variant and picks which of two tables row `type` is read from. */
void Effect11_ring_spawn(s32 kind, s32 type, s32 count, u16 *pos) {
    s32 angle = rand() & 0xFFF;
    s32 step = 0x1000 / count;
    s32 i;
    EFFECT11_WORK *piece;
    u8 *entry;

    for (i = 0; i < count; i++) {
        piece = Effect_alloc();
        if (piece != NULL) {
            piece->flags = 1;
            piece->kind = 0x11;
            piece->variant = kind;
            piece->xC = type;
            piece->sprite_color = 0x2E808080;
            piece->pos_x = pos[0];
            piece->pos_y = pos[1];
            piece->pos_z = pos[2];
            if (kind != 0) {
                entry = (BurstA115270 *)&Effect11_burst_alt_tbl[type];
                piece->sprite_uv_first = ((BurstB115270 *)entry)->uv_first;
                piece->sprite_uv_second = ((BurstB115270 *)entry)->uv_second;
                piece->sprite_uv_rest = ((BurstB115270 *)entry)->uv_rest;
            } else {
                entry = &Effect11_burst_tbl[type];
                piece->sprite_texture = ((BurstA115270 *)entry)->sprite_word;
                piece->sprite_u = ((BurstA115270 *)entry)->sprite_u;
                piece->sprite_v = ((BurstA115270 *)entry)->sprite_v;
            }
            piece->speed_x = rsin(angle) * ((BurstA115270 *)entry)->radius >> 12;
            piece->speed_z = rcos(angle) * ((BurstA115270 *)entry)->radius >> 12;
            piece->speed_y = ((BurstA115270 *)entry)->speed_y;
            piece->gravity = ((BurstA115270 *)entry)->gravity;
            piece->size = ((BurstA115270 *)entry)->size;
        }
        angle += step + (rand() & 0x3F);
    }
}

/* Spawns `count` pieces of effect 0x11 at `pos`, spread from `angle` to `end` with a
 * little noise. `type` picks the table row (speeds and picture) and `kind` which table.
 * No caller is known. */
void Effect11_arc_spawn(s32 kind, s32 type, s32 count, u16 *pos, s32 angle, s32 end) {
    s32 step = (end - angle) / count;
    s32 i;
    EFFECT11_WORK *piece;
    u8 *entry;

    for (i = 0; i < count; i++) {
        piece = Effect_alloc();
        if (piece != NULL) {
            piece->flags = 1;
            piece->kind = 0x11;
            piece->variant = kind;
            piece->xC = type;
            piece->sprite_color = 0x2E808080;
            piece->pos_x = pos[0];
            piece->pos_y = pos[1];
            piece->pos_z = pos[2];
            if (kind != 0) {
                entry = (BurstA115270 *)&Effect11_burst_alt_tbl[type];
                piece->sprite_uv_first = ((BurstB115270 *)entry)->uv_first;
                piece->sprite_uv_second = ((BurstB115270 *)entry)->uv_second;
                piece->sprite_uv_rest = ((BurstB115270 *)entry)->uv_rest;
            } else {
                entry = &Effect11_burst_tbl[type];
                piece->sprite_texture = ((BurstA115270 *)entry)->sprite_word;
                piece->sprite_u = ((BurstA115270 *)entry)->sprite_u;
                piece->sprite_v = ((BurstA115270 *)entry)->sprite_v;
            }
            piece->speed_x = rsin(angle) * ((BurstA115270 *)entry)->radius >> 12;
            piece->speed_z = rcos(angle) * ((BurstA115270 *)entry)->radius >> 12;
            piece->speed_y = ((BurstA115270 *)entry)->speed_y;
            piece->gravity = ((BurstA115270 *)entry)->gravity;
            piece->size = ((BurstA115270 *)entry)->size;
        }
        angle += step + (rand() & 0x3F);
    }
}

/* Entry: runs the mode routine. */
void Effect18_main(EFFECT_WORK *obj) {
    Effect18_mode_tbl[obj->mode](obj);
}

#include "stage_spark.h"
extern SparkDef Effect18_line_tbl[];

/* Gives the four lines a random direction, delay and length, with the variant's speed values. */
void Effect18_init(EFFECT18_WORK *actor) {
    u8 i;
    Spark *sparks = (Spark *)(&actor->lines[0]);

    actor->mode = 1;
    actor->act = 0;
    actor->step = 0;
    actor->xB = 0;
    actor->xD = 0;
    actor->xE = 0;
    actor->xF = 0;
    for (i = 0; i < 4; i++) {
        sparks[i].x = rand() & 0x1F;
        sparks[i].y = rand() & 0xF;
        sparks[i].timer = (rand() & 0x3F) + 1;
        sparks[i].size = Effect18_line_tbl[actor->variant].size + (rand() & 0x1F);
        sparks[i].color = Effect18_line_tbl[actor->variant].color;
        sparks[i].speed = Effect18_line_tbl[actor->variant].speed + (rand() & 0x3F);
    }
}

#include "stage_spark_point.h"
/* Draws the four sparks around the parent actor and respawns the spent ones. */
extern u8 *Obj_work_get(s32);
extern void Effect18_line_queue(SparkPoint, SparkPoint, u8);
extern s32 rcos(s32);
/* Each of four lines, after its delay, closes in on the point at 0x38 of the object named by byte 0xC,
   and starts again from a new direction when it gets there. Spark's `speed` is the distance from that
   point, `color` the step inward and `size` the length. The step
   itself shrinks by 1 every other frame until it is 2. */
void Effect18_play(EFFECT18_WORK *actor) {
    Spark *sparks = (Spark *) (&actor->lines[0]);
    SMALL_OBJ_WORK *parent;
    SparkPoint from;
    SparkPoint to;
    s16 pitch;
    s32 yaw;
    s32 radius;
    s32 height;
    s32 tipRadius;
    s32 tipHeight;
    u8 brightness;
    u8 i;

    parent = Obj_work_get(actor->owner_id);
    for (i = 0; i < 4; i++) {
        if (*(s8 *) &sparks[i].timer == 0) {
            pitch = sparks[i].y << 8;
            yaw = sparks[i].x;
            radius = (rsin(pitch) * (s16) sparks[i].speed) >> 12;
            height = (rcos(pitch) * (s16) sparks[i].speed) >> 12;
            yaw <<= 7;
            from.vx = (u16)parent->x + ((rsin(yaw) * (s16) radius) >> 12);
            from.vz = (u16)parent->z + ((rcos(yaw) * (s16) radius) >> 12);
            from.vy = (u16)parent->y + height;
            tipRadius = (rsin(pitch) * ((s16) sparks[i].speed + sparks[i].size)) >> 12;
            tipHeight = (rcos(pitch) * ((s16) sparks[i].speed + sparks[i].size)) >> 12;
            to.vx = (u16)parent->x + ((rsin(yaw) * (s16) tipRadius) >> 12);
            to.vz = (u16)parent->z + ((rcos(yaw) * (s16) tipRadius) >> 12);
            to.vy = (u16)parent->y + tipHeight;
            brightness = (s16) sparks[i].speed < 0x18 ? (s16) sparks[i].speed - 8 : 0x10;
            Effect18_line_queue(from, to, brightness);
            if (*(u16 *) 0x1F800002 & 1) {
                if (sparks[i].color != 2) {
                    sparks[i].color--;
                }
            }
            sparks[i].speed -= sparks[i].color;
            if ((s16) sparks[i].speed < 8) {
                sparks[i].x = rand() & 0x1F;
                sparks[i].y = rand() & 0xF;
                sparks[i].timer = (rand() & 0x3F) + 1;
                sparks[i].size = Effect18_line_tbl[actor->variant].size + (rand() & 0x1F);
                sparks[i].color = Effect18_line_tbl[actor->variant].color;
                sparks[i].speed = Effect18_line_tbl[actor->variant].speed + (rand() & 0x3F);
            }
        } else {
            sparks[i].timer--;
        }
    }
}

/* Frees the effect record. The argument is passed through to Effect_free untouched. */
void Effect18_free(void) {
    Effect_free();
}

u8 *Line_queue_alloc();

/* Queues one half-transparent 3D line. Red, green and blue at `from` are each picked at random within a
   narrow range and scaled by brightness, so it flickers; at `to` it is nearly black. */
void Effect18_line_queue(SparkPoint from, SparkPoint to, u8 brightness) {
    u8 r = ((rand() & 7) + 6) * brightness;
    u8 g = ((rand() & 7) + 6) * brightness;
    u8 b = ((rand() & 7) + 6) * brightness;
    u32 *prim = (u32 *)Line_queue_alloc();

    prim[0] = *(u32 *)&to.vx;
    prim[3] = 0x10101;
    prim[2] = *(u32 *)&from.vx;
    prim[1] = ((r << 16) | 0x52000000 | (g << 8)) | b;
    prim[4] = ((s16)to.vz << 16) + from.vz;
    prim[6] = 0xE1000020;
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
void Eve_work13_main(EVE_OBJ_WORK *obj) {
    Eve_work13_mode_tbl[obj->mode](obj);
}

extern u16 Game_stage_vars;

/* Goes to mode 2 unless this is story phase 3 and not all six boxes are done, else to mode 1. */
void Eve_work13_init(EVE_OBJ_WORK *actor) {
    if (Game_story_phase != 3 || Game_stage_vars == 0x3F) {
        actor->mode = 2;
    } else {
        actor->mode = 1;
        actor->act = 0;
        actor->step = 0;
        actor->xB = 0;
    }
}

/* Runs the routine for the action byte. */
void Eve_work13_play(EVE_OBJ_WORK *obj) {
    Eve_work13_act_tbl[obj->act](obj);
}

/* The work of an area routine, as the routines here see it. */
typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  step;     /* 0x04 */
} EVE_WORK;
/* Closes the event work. */
void Eve_work13_free(EVE_WORK *work) {
    Close_EVE_WORK(work);
}

extern s32 (*Eve_work13_check_tbl[])();
extern s32 Eve_work13_flag_tbl[];
extern u8 Eve_work13_box_tbl[];
s32 Eve_work13_box_check(EVE_WORK13_OBJ_WORK *actor, CELL_BOX *box);

/* Action 0: finds which of six boxes of map cells holds the player. If that box is not done, its
   test passes and its story flag is off, starts action 1 (boxes 0 and 1) or action 2 (the others). */
void Eve_work13_act_wait(EVE_WORK13_OBJ_WORK *actor) {
    s8 i = 0;

    if (Game_story_phase != 3 || Game_stage_vars == 0x3F) {
        actor->mode = 2;
        return;
    }
    actor->box_no = -1;
    /* player_cell_x; stays an offset: a member store changes the code. */
    M2C_FIELD(actor, s16 *, 0x14) = *(s16 *)&Player_pos >> 9;
    actor->player_cell_z = *(s16 *)&Player_pos_z >> 9;
    for (; i < 6; i++) {
        if (Eve_work13_box_check(actor, &Eve_work13_box_tbl[i * 4])) {
            actor->box_no = i;
            break;
        }
    }
    if (actor->box_no != -1 && !((Game_stage_vars >> actor->box_no) & 1)) {
        if (Eve_work13_check_tbl[actor->box_no](actor) && !Sce_flag_test(Eve_work13_flag_tbl[actor->box_no])) {
            if ((3 >> actor->box_no) & 1) {
                actor->act = 1;
            } else {
                actor->act = 2;
            }
            actor->step = 0;
        }
    }
}

extern u8 Eve_work13_box_tbl[];
extern u8 Eve_work13_message_tbl[];
extern s32 Player_pos_z;

/* Action 1: if the player is still in the box, shows the box's message in window 0 with player status
   flag 0x40 held, and marks the box done in the stage variable. */
void Eve_work13_act_message(EVE_WORK13_OBJ_WORK *actor) {
    switch (actor->step) {
    case 0:
        if (!(Moji_flag & 0x08000000)) {
            *(u16 *)&actor->player_cell_x = (s16)*(u16 *)&Player_pos >> 9;
            actor->player_cell_z = (s16)*(u16 *)&Player_pos_z >> 9;
            if (Eve_work13_box_check(actor, &Eve_work13_box_tbl[actor->box_no * 4])) {
                actor->step++;
            } else {
                actor->act = 0;
                actor->step = 0;
            }
        }
        break;
    case 1:
        MojiTaskExec2(0, Eve_work13_message_tbl[actor->box_no]);
        Player_status_flag |= 0x40;
        { u16 *seen = &Game_stage_vars; *seen |= 1 << actor->box_no; }
        actor->step++;
        break;
    case 2:
        if (!(Moji_flag & 0x08000000)) {
            Player_status_flag &= 0xBF;
            actor->act = 0;
            actor->step = 0;
        }
        break;
    }
}

/* Action 2: as action 1 but in message window 4 and without the player status flag. */
void Eve_work13_act_message_window4(EVE_WORK13_OBJ_WORK *actor) {
    switch (actor->step) {
    case 0:
        if (!(Moji_flag & 0x00800000)) {
            *(u16 *)&actor->player_cell_x = (s16)*(u16 *)&Player_pos >> 9;
            actor->player_cell_z = (s16)*(u16 *)&Player_pos_z >> 9;
            if (Eve_work13_box_check(actor, &Eve_work13_box_tbl[actor->box_no * 4])) {
                actor->step++;
            } else {
                actor->act = 0;
                actor->step = 0;
            }
        }
        break;
    case 1:
        MojiTaskExec2(4, Eve_work13_message_tbl[actor->box_no]);
        { u16 *seen = &Game_stage_vars; *seen |= 1 << actor->box_no; }
        actor->step++;
        break;
    case 2:
        if (!(Moji_flag & 0x00800000)) {
            actor->act = 0;
            actor->step = 0;
        }
        break;
    }
}

/* Tests whether the object's X,Z bytes at 0x14 and 0x18 lie in a box {x, z, width, depth}. */
s32 Eve_work13_box_check(EVE_WORK13_OBJ_WORK *actor, CELL_BOX *box) {
    if (((u16)((s8)(u16)actor->player_cell_x - (s8)((u8 *)box)[0]) < (u16)((u8 *)box)[2]) &&
        ((u16)((s8)(u16)actor->player_cell_z - (s8)((u8 *)box)[1]) < (u16)((u8 *)box)[3])) {
        return 1;
    } else {
        return 0;
    }
}

/* The test of box 5: passes until story flags 0x604, 0x605 and 0x606 are all set. */
s32 Eve_work13_box5_check(void) {
    if (Sce_flag_test(0x604) && Sce_flag_test(0x605) && Sce_flag_test(0x606)) {
        return 0;
    }
    return 1;
}

/* A box test that always passes. */
s32 Eve_work13_box_open_check(void) {
    return 1;
}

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

