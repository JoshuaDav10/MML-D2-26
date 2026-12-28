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
#include "stage_actor_update.h"
#include "stage_channel_pair.h"
#include "stage_wide_face_anim.h"
#include "stage_thrown_object.h"
#include "stage_projectile.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*Scene25_step_tbl[])(u8 *);
extern void (*Scene28_step_tbl[])(u8 *);
extern void (*Small_obj00_mode_tbl[])(u8 *);
extern void (*Small_obj16_mode_tbl[])(u8 *);
extern void (*Small_obj2D_variant_tbl[])(u8 *);
extern void (*Small_obj2D_lift_mode_tbl[])(u8 *);
extern void (*Small_obj2D_floor_mode_tbl[])(u8 *);
extern void (*Small_obj2D_floor_act_tbl[])(u8 *);
extern void (*Small_obj2D_swing_act_tbl[])(u8 *);
extern void (*Effect0F_mode_tbl[])(u8 *);
extern void (*Effect17_mode_tbl[])(u8 *);
extern void (*Effect18_mode_tbl[])(u8 *);
extern void (*Actor37_act_stand_attack_step_tbl[])(u8 *);
extern void (*Actor3D_mode_tbl[])(u8 *);
extern void (*Actor3D_act_attack_step_tbl[])(u8 *);
extern void (*Big_actor17_mode_tbl[])(u8 *);
extern void (*Big_actor17_act_jump_home_step_tbl[])(u8 *);
extern void (*Shot09_mode_tbl[])(u8 *);
extern void (*Shot28_mode_tbl[])(u8 *);
extern void (*Eve_work04_mode_tbl[])(u8 *);
extern void (*Eve_work0E_mode_tbl[])(u8 *);
extern void (*Eve_work17_mode_tbl[])(u8 *);
extern void (*Eve_work17_act_tbl[])(u8 *);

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

#include "stage_title_picture.h"
extern s8 Player_weapon_mode[];
extern s8 Game_area_no;
extern s8 Area_change_pos_from_list;
extern StagePicture Map_area_grids[];
extern s32 Stage_area_map_tbl[];
extern s32 Stage_obj_list_tbl[];
extern s32 Stage_area_exit_tbl[];
extern u8 Stage_area_light_tbl[][40];
extern u8 Stage_block_look_tbl[][8];
extern s32 Stage_area_block_look_index_tbl[];
void Obj_list_create();
void Area_look_load();
void Area_map_set();
void St14_exit_locks_set();

/* Sets up the area that is entered: the map grid's box and cells, the area's object list, the block
   looks, the on-screen map and the exit locks. Also sets Player_weapon_mode to 1. */
void Stage_area_enter(void) {
    PictureScratch *scratch = (PictureScratch *)0x1F800040;
    u8 width;
    u8 height;
    u8 u;
    u8 v;
    s8 *stage = &Game_area_no;
    u32 image;
    u32 address = 0x8015C000;
    s32 handle;

    width = Map_area_grids[*stage].width;
    scratch->width = width;
    height = Map_area_grids[*stage].height;
    scratch->height = height;
    u = Map_area_grids[*stage].u;
    scratch->u0 = u;
    v = Map_area_grids[*stage].v;
    scratch->u1 = width + u;
    scratch->v0 = v;
    scratch->v1 = height + v;
    image = Map_area_grids[*stage].image;
    Player_weapon_mode[0] = 1;
    handle = Stage_obj_list_tbl[*stage];
    scratch->address = address;
    scratch->image = image;
    scratch->data = Stage_area_exit_tbl[*stage];
    Obj_list_create(handle, Area_change_pos_from_list);
    Area_look_load(Stage_block_look_tbl[Stage_area_block_look_index_tbl[*stage]], Stage_area_light_tbl[*stage]);
    Area_map_set(Stage_area_map_tbl[*stage]);
    St14_exit_locks_set();
}

extern s8 Game_story_phase;
extern s32 St14_exit_lock_tbl;
extern s32 Sce_area_step;
extern u8 St14_exit_lock_state_tbl[];

/* Sets the exit locks from the row of eight states for the story phase and puts the area routine back
   at step 0. */
void St14_exit_locks_set(void) {
    Sce_exit_lock_set_list(&St14_exit_lock_tbl, Game_story_phase * 8 + St14_exit_lock_state_tbl);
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

s32 Sce_flag_test(s32);
void Sce_event_start(s32);
extern s16 Lift_arrived;

/* Area routine with nothing of its own: on its first frame clears word 8 of the stage's
   notes (Lift_arrived), then starts scene 0 while story flag 0x7B0 is set. */
void St14_area0_run(SCE_AREA_WORK *work) {
    u8 step;

    step = work->step;
    switch (step) {                              /* irregular */
    case 0:
        Lift_arrived = 0;
        work->step++;
        return;
    case 1:
        if (Sce_flag_test(0x7B0) != 0) {
            Sce_event_start(0);
        }
        return;
    }
}

s32 Sce_flag_test(s32);
void Sce_event_start(s32);

/* Area routine of an area with nothing of its own: starts scene 0 while story flag
 * 0x7B0 is set, which the exit code does when a flagged exit is taken. */
void St14_area1_run(void) {
    if (Sce_flag_test(0x7B0) != 0) {
        Sce_event_start(0);
    }
}

s32 Sce_flag_test(s32);
void Sce_event_start(s32);

/* Area routine of an area with nothing of its own: starts scene 0 while story flag
 * 0x7B0 is set, which the exit code does when a flagged exit is taken. */
void St14_area2_run(void) {
    if (Sce_flag_test(0x7B0) != 0) {
        Sce_event_start(0);
    }
}

s32 Sce_flag_test(s32);
void Sce_event_start(s32);

/* Area routine with nothing of its own: on its first frame clears word 8 of the stage's
   notes (Lift_arrived), then starts scene 0 while story flag 0x7B0 is set. */
void St14_area3_run(SCE_AREA_WORK *work) {
    u8 step;

    step = work->step;
    switch (step) {                              /* irregular */
    case 0:
        Lift_arrived = 0;
        work->step++;
        return;
    case 1:
        if (Sce_flag_test(0x7B0) != 0) {
            Sce_event_start(0);
        }
        return;
    }
}

#include "stage_cell_box.h"
s32 St14_player_cell_check(CellBox *);
extern s32 St14_area4_cell_box;
extern s32 St14_exit_lock_tbl;
extern s32 St14_area4_event_exit_state_tbl;
extern s32 St14_area4_done_exit_state_tbl;
extern s32 St14_area4_run_spawn;
s32 MojiTaskExec2(s32, s32);
void Sce_flag_on(s32);
void Sce_exit_lock_set_list();
void Sce_actor_spawn();

/* Area routine; byte 4 is the step. Starts scene 0 while story flag 0x7B0 is set. Else, unless flag
   0x50 is already set: spawns a scene actor, starts scene 0x25 on flag 0x27, and when the player enters
   a box of map cells sets flag 0x41, starts scene 0x28 and locks three exits. Once flag 0x50 is set it
   shows a message and unlocks them. */
void St14_area4_run(SCE_AREA_WORK *work) {
    if (Sce_flag_test(0x7B0)) {
        Sce_event_start(0);
        return;
    }
    switch (work->step) {
    case 0:
        if (!Sce_flag_test(0x50)) {
            Sce_actor_spawn(&St14_area4_run_spawn);
            work->step++;
        } else {
            work->step = 0xFF;
        }
        break;
    case 1:
        if (Sce_flag_test(0x27)) {
            Sce_event_start(0x25);
            work->step++;
        }
        break;
    case 2:
        if (St14_player_cell_check((CellBox *)&St14_area4_cell_box)) {
            Sce_flag_on(0x41);
            Sce_event_start(0x28);
            Sce_exit_lock_set_list(&St14_exit_lock_tbl, &St14_area4_event_exit_state_tbl);
            work->step++;
        }
        break;
    case 3:
        if (Sce_flag_test(0x50)) {
            MojiTaskExec2(4, 0x10);
            Sce_exit_lock_set_list(&St14_exit_lock_tbl, &St14_area4_done_exit_state_tbl);
            work->step = 0xFF;
        }
        break;
    case 0xFF:
        break;
    }
}

extern u16 Player_pos;
extern u16 Player_pos_z;

/* 1 when the player's map cell (0x200 units a side) lies in the box: first cell x and z, then
   width and depth in cells. */
s32 St14_player_cell_check(CellBox *box) {
    if (((u16)((s8)((s16)Player_pos >> 9) - (s8)box->x) < (u16)box->dx) &&
        ((u16)((s8)((s16)Player_pos_z >> 9) - (s8)box->z) < (u16)box->dz)) {
        return 1;
    } else {
        return 0;
    }
}

/* Scene 0x25: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene25_main(SCENE_WORK *scene) {
    Scene25_step_tbl[scene->step](scene);
}

extern u8 Sound_fade_bits;
extern s16 Screen_fade_state;
extern void *Sce_camera_script;
extern u8 Scene25_actor_entry[][0x14];
extern u8 Scene25_load_camera_script[];
extern u8 Scene25_camera_script[];
extern u8 Scene25_load_cue_tbl[];
extern u8 Scene25_cue_tbl[];
extern s32 Player_work;
void Obj_work_flag_change(s32, s32);
void Screen_fade_start();
void Sound_fade_request(s32);
s32 Sce_skip_check();
void Sce_camera_move();
void Sce_cue_update();
s32 Pl_control_take_try(void *);
void Cd_xa_play();
s32 Cd_reading_check();
void Sce_camera_start();
void Sce_cue_reset();

/* Scene 0x25 step 0: once the player can be held, starts a first camera script with two actors and
   asks for XA clip 0x2001000C; when the drive is reading it sets the second camera script and cue list.
   The skip button sets bit 0 of byte 0xA. */
void Scene25_cue_start(void *arg) {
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
            *(void **)&Sce_camera_script = Scene25_load_camera_script;
            scene->cue = Scene25_load_cue_tbl;
            ((void (*)(void *))Sce_actor_spawn)(&Scene25_actor_entry[0]);
            ((void (*)(void *))Sce_actor_spawn)(&Scene25_actor_entry[1]);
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
        ((void (*)(s32))Cd_xa_play)(0x2001000C);
        ((void (*)(s32))Screen_fade_start)(1);
        ((void (*)(void))Sce_camera_move)();
        ((void (*)(void))Sce_cue_update)();
        scene->substep++;
        break;
    case 4:
        if (((s32 (*)(void))Cd_reading_check)() != 0 && *(s16 *)&Screen_fade_state == 0) {
            ((void (*)(void))Sce_cue_reset)();
            *(void **)&Sce_camera_script = Scene25_camera_script;
            scene->cue = Scene25_cue_tbl;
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

#include "types.h"
void Screen_fade_start();
s32 Sce_skip_check();
void Sce_camera_move();
void Sce_cue_update();

/* Scene 0x25 step 1: runs the current cue routine until the cue list ends (shot 0xFF), byte 0xA
   becomes 3 or the scene is skipped; then removes the slot 1 actor where asked, starts a fade and
   moves on. */
void Scene25_cue_run(SCENE_WORK *scene) {
    if (scene->shot == 0xFF) {
        Screen_fade_start(0xa);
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

extern s16 Screen_fade_state;
extern s8 Camera_mode;
extern s32 Player_work;
void Obj_work_flag_change(s32, s32);
void Cd_xa_control(s32, s32, s32);
void Sce_karma_add(s32);
void Draw_scale_1();
void Camera_reset();

/* Scene 0x25 step 2: with the fade over, frees the slot 0 big actor, gives back the camera and the
   player, sets story flag 0x529, adds entry 0xE to the deeds meter and ends the scene. */
void Scene25_end(SCENE_WORK *scene) {
    if (Screen_fade_state == 0) {
        switch (scene->substep) {
        case 0:
            Big_actor_free((void *)scene->actors[0]);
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
            Sce_flag_on(0x529);
            Sce_karma_add(0xE);
            Sound_fade_request(0x20);
            scene->active = 0;
            Screen_fade_start(2);
            break;
        }
    }
    if (scene->xA) {
        Sce_camera_move();
        Sce_cue_update();
    }
}

s32 Sound_call2(s32, void *);

/* Cue routine of scene 0x25 shot 0 part 0: at set cue times gives the slot 0 actor actions 1, 2 and 3,
   removes the slot 1 actor, or plays a sound at the slot 0 actor. */
void Scene25_cue_0_0(SCENE_WORK *actor) {
    OBJ_WORK *child;

    switch (actor->cue_time) {
    case 0x5:
        child = actor->actors[0];
        child->act = 1;
        child->step = 0;
        break;
    case 0x43:
        child = actor->actors[0];
        child->act = 2;
        child->step = 0;
        break;
    case 0x8D:
        child = actor->actors[0];
        child->act = 3;
        child->step = 0;
        break;
    case 0xCD:
        actor->xA &= 1;
        ((OBJ_WORK *)actor->actors[1])->mode = 2;
        break;
    case 0x9:
    case 0x19:
    case 0x29:
    case 0x39:
    case 0x48:
    case 0x55:
        child = actor->actors[0];
        Sound_call2(0x90, &child->x);
        break;
    }
}

/* Does nothing. */
void Scene25_cue_0_1(void) {
}

/* Cue routine: at frame 0x1E of the cue starts action 4 of the slot 0 actor. */
void Scene25_cue_0_2(SCENE_WORK *scene) {
    OBJ_WORK *big;

    if (scene->cue_time == 0x1E) {
        big = (void *)scene->actors[0];
        big->act = 4;
        big->step = 0;
    }
}

/* Scene 0x28: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene28_main(SCENE_WORK *scene) {
    Scene28_step_tbl[scene->step](scene);
}

RODATA_FILE(01);
/* Scene 0x28 step 0: once the player can be held, frees some of the other objects, spawns the scene actor,
   asks for XA clip 0x2000001B and, when the drive reads and the fade is over, sets the second camera
   script and cue list. */
void Scene28_cue_start(SCENE_WORK *scene) {
    typedef struct { u8 bits; } PlayerFlags;
    extern u8 Sound_fade_bits;
    extern s16 Screen_fade_state;
    extern void *Sce_camera_script;
    extern s32 Scene28_actor_entry[];
    extern s32 Scene28_load_camera_script[];
    extern s32 Scene28_camera_script[];
    extern s32 Scene28_load_cue_tbl[];
    extern s32 Scene28_cue_tbl[];

    switch (scene->substep) {
    case 0:
        if (Pl_control_take_try(&Player_work) != 0) {
            scene->xA = 0x80;
            Sound_fade_request(0x10);
            scene->substep++;
        }
        break;
    case 1:
        if (Sound_fade_bits == 0) {
            ((PlayerFlags *)&Player_work)->bits &= 0xFC;
            Obj_work_flag_change(0x10, 0x80);
            Obj_work_flag_change(0x56, 5);
            Obj_work_flag_change(0x28, 0x80);
            Sce_camera_start(0, 0, 0);
            *(s32 *)((u8 *)&scene->timer) = 0;
            Sce_camera_script = Scene28_load_camera_script;
            scene->cue = Scene28_load_cue_tbl;
            Sce_actor_spawn(Scene28_actor_entry);
            Sce_camera_move();
            Sce_cue_update();
            scene->substep++;
        }
        break;
    case 2:
        if (Screen_fade_state == 0) {
            Cd_xa_play(0x2000001B);
            scene->substep++;
        }
        Sce_camera_move();
        Sce_cue_update();
        break;
    case 3:
        if (Cd_reading_check() != 0) {
            scene->substep++;
        }
        Sce_camera_move();
        Sce_cue_update();
        break;
    case 4:
        if (Screen_fade_state == 0) {
            Sce_cue_reset();
            Sce_camera_script = Scene28_camera_script;
            scene->cue = Scene28_cue_tbl;
            scene->substep = 0;
            scene->xA &= 1;
            scene->step++;
        }
        Sce_camera_move();
        Sce_cue_update();
        break;
    }
    if (Sce_skip_check() != 0) {
        scene->xA |= 1;
    }
}

/* Scene 0x28 step 1: runs the current cue routine until the cue list ends (shot 0xFF), the skip
   button is pressed or byte 0xA is 1. */
void Scene28_cue_run(SCENE_WORK *scene) {
    if (scene->shot == 0xFF) {
        scene->substep = 0;
        scene->step++;
    } else {
        (*(void (**)(u8 *))(scene->cue + 4))(scene);
        if (Sce_skip_check() != 0 || scene->xA == 1) {
            scene->substep = 0;
            scene->step++;
        }
    }
    Sce_camera_move();
    Sce_cue_update();
}

void Pl_control_return(void *);
void Sound_call(s32, s32, s32);
void Big_actor_free(void *);

/* Scene 0x28 step 2: stops the XA sound, frees the scene's big actor and spawns the big actor of
   kind 0x17 in its place, then gives back the player and the camera and ends the scene. */
void Scene28_end(SCENE_WORK *scene) {
    Cd_xa_control(0, 1, 0);
    Obj_work_flag_change(0x56, 0xA);
    Big_actor_free((void *)scene->actors[0]);
    Big_actor17_spawn();
    Pl_control_return(&Player_work);
    *(u8 *)&Player_work |= 3;
    Draw_scale_1();
    Camera_mode = 1;
    Camera_reset();
    Sound_call(0x28, 0, 0);
    scene->active = 0;
}

/* Cue routine of scene 0x28 shot 0 part 0: at cue times 0xEB, 0x14F and 0x163 changes the action and
   bytes 0xD and 0xE of the slot 0 actor. */
void Scene28_cue_0_0(SCENE_WORK *scene) {
    s32 time;
    OBJ_WORK *slot0;

    time = scene->cue_time;
    slot0 = (void *)scene->actors[0];
    switch (time) {                              /* irregular */
    case 0xEB:
        slot0->act = 1;
        slot0->xD = 0U;
        slot0->xE = 0U;
        return;
    case 0x14F:
        slot0->xD++;
        slot0->xE++;
        return;
    case 0x163:
        slot0->act = 2;
        slot0->step = 0;
        return;
    }
}

/* Does nothing. */
void Scene28_cue_0_1(void) {
}

/* Cue routine of scene 0x28 shot 0 part 2: the slot 0 actor takes action 3 at cue time 0 and
   action 4 at cue time 100. */
void Scene28_cue_0_2(u8 *obj) {
    switch (((SCENE_WORK *)obj)->cue_time) {
    case 0:
        obj = ((SCENE_WORK *)obj)->actors[0];
        ((OBJ_WORK *)obj)->act = 3;
        ((OBJ_WORK *)obj)->xE = 0;
        break;
    case 0x64:
        obj = ((SCENE_WORK *)obj)->actors[0];
        ((OBJ_WORK *)obj)->act = 4;
        ((OBJ_WORK *)obj)->xD = 0;
        break;
    }
}

void *Big_actor_alloc();
void Hud_bar_color_alloc(void *, s32, s32, s32, s32);

/* Spawns big actor kind 0x17 at x -260, z -5600 and claims a life bar for it (type 0x51, colour
   0x7080). */
void Big_actor17_spawn(void) {
    OBJ_WORK *obj;

    obj = Big_actor_alloc();
    if (obj != NULL) {
        obj->flags = 1;
        obj->kind = 0x17;
        obj->x = -0x104;
        obj->y = 0;
        obj->z = -0x15E0;
        obj->x4 = 0;
        obj->variant = 0;
        obj->xC = 0;
        obj->xD = 0;
        obj->xE = 0;
        obj->xF = 0;
        obj->mode = 0;
        obj->x_fixed = (s32) (obj->x << 0x10);
        obj->y_fixed = (s32) (obj->y << 0x10);
        obj->z_fixed = (s32) (obj->z << 0x10);
        Hud_bar_color_alloc(obj, 0, 0, 0x51, 0x7080);
    }
}

/* Entry: runs the mode routine. */
void Small_obj00_main(SMALL_OBJ_WORK *obj) {
    Small_obj00_mode_tbl[obj->mode](obj);
}

RODATA_FILE(02);
extern s32 *Small_obj00_zone_tbl[];
extern s8 Small_obj00_watch_list;
extern u8 Small_obj00_watch_object;

/* Set-up of the object that loads and unloads things by zone of the map: takes this stage and
   area's zone list, empties the watched list, clears one story flag that depends on the stage,
   and runs its first frame. */
void Small_obj00_init(SMALL_OBJ00_WORK *obj) {
    /* The original reads the area number through its address, as an array element. */
    extern s8 Game_stage_no[];

    obj->flags = 1;
    ((SMALL_OBJ00_WATCHER_WORK *)obj)->unk_1D = -1;
    *(s8 *)&obj->rotation[1] = -1;
    *(s32 *)&obj->zone_list = Small_obj00_zone_tbl[Game_stage_no[0]][Game_area_no];
    obj->rotation[0] = 0;
    Small_obj00_watch_list = -1;
    Small_obj00_watch_object = 0xFF;
    switch (Game_stage_no[0]) {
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
    obj->mode = 1;
    Small_obj00_play(obj);
}

extern s32 Shot_live_bits, Actor_live_bits, Small_obj_live_bits, Big_actor_live_bits;
extern s32 Small_obj00_big_actor_bits_prev, Small_obj00_actor_bits_prev, Small_obj00_shot_bits_prev, Small_obj00_small_obj_bits_prev;
s32 Obj_class_from_id(u8);

/* What an area switches on when a watched object is gone: one record per object. */
typedef struct {
    u8 pad0[0x14];
    s32 flag;
} AreaEvent_80111810;

/* One rectangle of the map, in grid squares. The list ends at start == -1. */
typedef struct {
    s16 start;
    s16 id;
    s8 left, top;
    u8 width, height;
    AreaEvent_80111810 *events;
} MapArea_80111810;

/* A watched object and the event record that belongs to it. The list ends at object == 0xFF. */
typedef struct {
    s8 event;
    u8 object;
} WatchedObject_80111810;

typedef void (*AreaHandler_80111810)(u8 *);

#define WATCHED_80111810 ((WatchedObject_80111810 *)&Small_obj00_watch_list)

/* Looks the watched object up and works out whether it has gone since the last
   look: `m` keeps the bits that were set then and are clear now, `n` is the
   object's bit number.
   The original worked on a few reused variables, one step per statement, and
   used one variable first for the earlier bits and then for the object. Each
   of those shows in the registers: written as one expression, or with a
   variable of its own for each value, the object pointer is copied out of v0
   too early and `m` and `n` land in other registers. */
#define LOOK_UP_80111810(now, before) \
    found = Obj_work_get(watch->object); \
    m = (now); \
    obj = (u8 *)(before); \
    m ^= (u32)obj; \
    m &= (u32)obj; \
    n = watch->object; \
    n &= 0x1F; \
    obj = found

/* The same test where the object itself is not needed. */
#define GONE_80111810(now, before) \
    m = ((now) ^ (before)) & (before); \
    n = watch->object & 0x1F

#define SWITCH_ON_80111810() Sce_flag_on(area->events[watch->event].flag)

/* Watches the zones. When the player steps into another zone, each listed object still there
   is removed (mode 2) and each one that has gone sets its record's story flag; then it goes to
   mode 2 to fill the new zone. In the current zone only the flags of gone objects are set. */
void Small_obj00_play(SMALL_OBJ00_WATCHER_WORK *self) {
    SMALL_OBJ00_WATCHER_FROM_14 *self_bytes = &self->zone_list;
    MapArea_80111810 *area;
    WatchedObject_80111810 *watch;
    s32 n; /* the player's column first, a bit number later: one variable in the original */
    u32 m;
    u8 *found;
    s32 z;
    u8 *obj;

    for (area = (MapArea_80111810 *)self->zone_list; area->start != -1; area++) {
        if (area->id != (s8)((u8 *)self_bytes)[8]) {
            n = ((s16)Player_pos >> 9) - area->left;
            z = ((s16)Player_pos_z >> 9) - area->top;
            if ((u32)n < area->width && (u32)z < area->height) {
                if ((s8)((u8 *)self_bytes)[8] != -1) {
                    for (watch = WATCHED_80111810; watch->object != 0xFF; watch++) {
                        switch (Obj_class_from_id(watch->object)) {
                        case 0x20:
                            LOOK_UP_80111810(Actor_live_bits, Small_obj00_actor_bits_prev);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_80111810();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_80111810 ***)0x1F800058)[obj[2]][obj[4]](obj);
                            }
                            break;
                        case 0x40:
                            LOOK_UP_80111810(Big_actor_live_bits, Small_obj00_big_actor_bits_prev);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_80111810();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_80111810 ***)0x1F80005C)[obj[2]][obj[4]](obj);
                            }
                            break;
                        case 0x60:
                            LOOK_UP_80111810(Shot_live_bits, Small_obj00_shot_bits_prev);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_80111810();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_80111810 **)0x1F800060)[obj[2]](obj);
                            }
                            break;
                        case 0xE0:
                            LOOK_UP_80111810(Small_obj_live_bits, Small_obj00_small_obj_bits_prev);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_80111810();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_80111810 **)0x1F80006C)[obj[2]](obj);
                            }
                            break;
                        }
                    }
                }
                self_bytes->current_zone = area;
                self->mode = 2;
            }
        } else {
            for (watch = WATCHED_80111810; watch->object != 0xFF; watch++) {
                switch (Obj_class_from_id(watch->object)) {
                case 0x20:
                    GONE_80111810(Actor_live_bits, Small_obj00_actor_bits_prev);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_80111810();
                    }
                    break;
                case 0x40:
                    GONE_80111810(Big_actor_live_bits, Small_obj00_big_actor_bits_prev);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_80111810();
                    }
                    break;
                case 0x60:
                    GONE_80111810(Shot_live_bits, Small_obj00_shot_bits_prev);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_80111810();
                    }
                    break;
                case 0xE0:
                    GONE_80111810(Small_obj_live_bits, Small_obj00_small_obj_bits_prev);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_80111810();
                    }
                    break;
                }
            }
        }
    }
    Small_obj00_actor_bits_prev = Actor_live_bits;
    Small_obj00_big_actor_bits_prev = Big_actor_live_bits;
    Small_obj00_shot_bits_prev = Shot_live_bits;
    Small_obj00_small_obj_bits_prev = Small_obj_live_bits;
}

u8 *Actor_alloc();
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
void Obj_model_set(u8 *, s32);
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

s32 RotMatrixY(s32, s32);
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

void Small_obj_free();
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
void Small_obj2D_main(SMALL_OBJ_WORK *obj) {
    Small_obj2D_variant_tbl[obj->variant](obj);
}

/* Entry: runs the mode routine. */
void Small_obj2D_lift_run(SMALL_OBJ2D_WORK *obj) {
    Small_obj2D_lift_mode_tbl[obj->mode](obj);
}

extern u16 Lift_saved_y_0;
extern u16 Lift_saved_y_1;
extern u16 Lift_saved_y_2;
void RotMatrixYXZ(void *, void *);
s32 Pl_control_take_try(void *);
void Small_obj2D_lift_play();
s32 Map_ground_height_box_get();

extern u16 Game_stage_no;
typedef struct { s16 x, y, z, pad; } Vec16_80101F2C;
typedef struct { s32 x, y, z, pad; } Vec32_80101F2C;
typedef struct { s8 number, part; s16 pad2; } Area_80101F2C;
typedef struct { s16 opened, pad2; } Doors_80101F2C;

typedef struct {
    u8 pad0[8];
    u8 routine, stage;
    u8 padA[0xA];
    Vec16_80101F2C pos;
    u8 pad1C[0x3A];
    s16 angle;
    u8 pad58[0x65];
    u8 flags;
    u8 padBE[0x428 - 0xBE];
    Vec32_80101F2C nextFixed;
    Vec16_80101F2C nextPos;
    s16 nextTilt, nextAngle, nextRoll;
    u8 pad446[2];
    u8 nextStep;
} Player_80101F2C;

typedef struct {
    s32 height;
    Vec16_80101F2C rot;
    Vec16_80101F2C pos;
} Part_80101F2C;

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
    Part_80101F2C part;
    s32 color;
} Actor_80101F2C;

/* First frame of a lift (small object 0x2D). In some areas it arrives from above with the
   player on it when the player stands at its position; elsewhere it takes back the height it
   was left at, kept in three words of main-program memory. */
void Small_obj2D_lift_init(void *arg) {
    extern u8 Small_obj2D_lift_ground_box[], Small_obj2D_lift_box_dir0[], Small_obj2D_lift_box_dir1[];
    Actor_80101F2C *actor = arg;
    Player_80101F2C *player;
    Part_80101F2C *part;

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
    player = (Player_80101F2C *)&Player_work;
    part = &actor->part;
    if (*(s8 *)&Game_stage_no == 0xE) {
        ((void (*)(void *, s32))Obj_model_set)(actor, 0);
    } else {
        ((void (*)(void *, s32))Obj_model_set)(actor, (s32)&actor->padC);
    }
    actor->side = actor->timer;
    if (((Area_80101F2C *)&Game_stage_no)->number == 0xE || ((Area_80101F2C *)&Game_stage_no)->number == 0x14
        || (((Area_80101F2C *)&Game_stage_no)->number == 0x13 && ((Area_80101F2C *)&Game_stage_no)->part == 0)) {
        actor->model = Small_obj2D_lift_box_dir0;
        if ((actor->kind & 0xF) || ((Doors_80101F2C *)&Lift_arrived)->opened) {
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
            part->height = ((s32 (*)(void *, void *, s32, s32))Map_ground_height_box_get)(&actor->part.pos, Small_obj2D_lift_ground_box, 0, 0xFFFF);
            ((void (*)(s32, void *))Sound_call2)(0x176, &actor->part.pos);
            ((Doors_80101F2C *)&Lift_arrived)->opened = 1;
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
            ((Doors_80101F2C *)&Lift_arrived)->opened = 1;
        }
    } else {
        if (actor->direction == 0) {
            actor->model = Small_obj2D_lift_box_dir0;
        } else {
            actor->model = Small_obj2D_lift_box_dir1;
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
        Actor_80101F2C *door = actor;

        door->step = 1;
        door->color = 0x2C808080;
        door->timer = 0x78;
        ((void (*)(void *))Small_obj2D_lift_play)(door);
    }
}

extern s32 (*Small_obj2D_lift_act_tbl[])();

/* One frame of the lift: runs the action and queues it for the test against solid objects. */
void Small_obj2D_lift_play(UpdateActor *actor) {
    Small_obj2D_lift_act_tbl[actor->step]();
    Obj_solid_add(actor, 5, -1, 0);
}

void Small_obj_free();

/* Mode 9: gives the small object slot back. */
void Small_obj2D_lift_free(void) {
    Small_obj_free();
}

extern s32 Moji_flag;

typedef struct { s16 x, y, z, pad; } Vec16_801023E4;
typedef struct { s32 x, y, z, pad; } Vec32_801023E4;
typedef struct { s8 number, part; s16 pad2; } Area_801023E4;

typedef struct {
    u8 pad0[8];
    u8 routine, stage;
    u8 padA[0xA];
    Vec16_801023E4 pos;
    u8 pad1C[0x3A];
    s16 angle;
    u8 pad58[0x65];
    u8 flags;
    u8 padBE[0xC6];
    void *held;
    u8 pad188[0x428 - 0x188];
    Vec32_801023E4 nextFixed;
    Vec16_801023E4 nextPos;
    s16 nextTilt, nextAngle, nextRoll;
    u8 pad446[2];
    u8 nextStep;
} Player_801023E4;

typedef struct {
    u8 pad0[6];
    s16 angle;
    u8 pad8[4];
    Vec16_801023E4 pos;
} Part_801023E4;

typedef struct {
    u8 pad0[5];
    u8 kind;
    u8 pad6[3];
    u8 routine, stage;
    u8 padB[2];
    s8 timer, turn;
    u8 padF[0x1D];
    Part_801023E4 part;
} Actor_801023E4;

/* Action: waits for the player to examine it from the front, shows the area's message, and
   unless the second answer is picked starts it rising or sinking. A sinking lift takes the
   player with it. */
void Small_obj2D_lift_act_wait(void *arg) {
    Actor_801023E4 *actor = arg;
    Player_801023E4 *player = (Player_801023E4 *)&Player_work;
    Part_801023E4 *part = &actor->part;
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
        if (((Area_801023E4 *)&Game_stage_no)->number == 0xE || ((Area_801023E4 *)&Game_stage_no)->number == 0x14
            || (((Area_801023E4 *)&Game_stage_no)->number == 0x13 && ((Area_801023E4 *)&Game_stage_no)->part == 0)) {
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

extern u16 Game_stage_no;
extern s32 Sound_call2(s32, void *);
extern u8 Player_status_flag;
extern u16 Lift_saved_y_0;
extern u16 Lift_saved_y_1;
extern u16 Lift_saved_y_2;

/* Action: raises the lift by its speed (byte 0xE) until it is at the top, then saves or clears
   the remembered height. Where the lift leaves the area, it rises for a fixed time, then fades out. */
void Small_obj2D_lift_act_rise(SMALL_OBJ2D_LIFT_WORK *actor) {
    u16 *stage;

    stage = &Game_stage_no;
    if (*(s8 *)stage == 0xE || *(s8 *)stage == 0x14 || *stage == 0x13) {
        if ((s8)actor->timer != 0x30) {
            actor->y += actor->lift_speed;
            actor->timer--;
        } else {
            Screen_fade_start(0xA);
            actor->act = 3;
        }
        return;
    }
    actor->y += actor->lift_speed;
    if ((actor->options & 0xF0) == 0) {
        if (__builtin_abs(actor->y - actor->start_height) >= 0x2E0) {
            *(u16 *)&actor->y = actor->start_height - 0x2E0;
            actor->act = 0;
            Player_status_flag &= 0xBF;
            actor->step = 0;
            Sound_call2(0x179, &actor->x);
            actor->options = (actor->options & 0xF0) | 2;
            if (actor->xB == 0) {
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

extern s16 Player_heading;
extern s32 Player_place_y_fixed;
extern u16 Player_place_y;

/* Action: lowers the lift, moving the player's place down with it, until it reaches the
   height at 0x2C. One with a high nibble in byte 5 goes 0x460 below that instead. */
void Small_obj2D_lift_act_sink(SMALL_OBJ2D_LIFT_WORK *actor) {
    PLAYER_WORK *player = (u8 *)&Player_work;
    s32 *limit = (s32 *)(&actor->start_height);
    u16 *stage;

    stage = &Game_stage_no;
    if (*(s8 *)stage == 0xE || *(s8 *)stage == 0x14 || *stage == 0x13) {
        actor->y += actor->lift_speed;
        player->saved_y += actor->lift_speed;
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
        *(u16 *)&actor->y += actor->lift_speed;
        Player_place_y += actor->lift_speed;
        Player_place_y_fixed = Player_place_y << 16;
        if (actor->y >= *limit) {
            Pl_control_return((void *)player);
            actor->act = 0;
            Player_status_flag &= 0xBF;
            actor->step = 0;
            actor->options = (actor->options & 0xF0) | 1;
            Sound_call2(0x177, &actor->x);
            if (actor->xB == 0) {
                Lift_saved_y_0 = 0;
            } else {
                Lift_saved_y_1 = 0;
            }
        }
    } else {
        if (Player_heading == 0x7FF) {
            *(u16 *)&actor->y += actor->lift_speed;
            Player_place_y += actor->lift_speed;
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
void Small_obj2D_lift_act_area_change(SMALL_OBJ_WORK *actor) {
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
void Small_obj2D_lift_act_area_wait(void) {
    if ((Area_change_state == 2) && (Screen_fade_state == 0)) {
        Area_change_state += 1;
        Pl_control_return(&Player_work);
    }
}

s32 MojiTaskExec2(s32, s32);
extern s32 Moji_flag;

/* Action: waits for the message to close, then starts the lift sinking slowly and shows
   message 0x1B. */
void Small_obj2D_lift_act_message_wait(SMALL_OBJ2D_WORK *actor) {
    if (!(Moji_flag & 0x08000000)) {
        actor->lift_speed = 4;
        actor->act = 2;
        Sound_call2(0x176, &actor->x);
        MojiTaskExec2(0, 0x1B);
    }
}

/* Entry: runs the mode routine. */
void Small_obj2D_floor_run(SMALL_OBJ2D_WORK *obj) {
    Small_obj2D_floor_mode_tbl[obj->mode](obj);
}

extern void Small_obj2D_floor_act_run(SMALL_OBJ2D_WORK *);

/* First frame of a floor that gives way (variants 1 and 2 of small object 0x2D): sets up the
   matrix and model and runs the action at once. */
void Small_obj2D_floor_init(SMALL_OBJ2D_WORK *actor) {
    actor->rotation[0] = 0x1000;
    actor->rotation[1] = 0;
    actor->rotation[2] = 0x1000;
    actor->rotation[3] = 0;
    actor->rotation[4] = 0x1000;
    actor->matrix_trans_x = 0;
    *(s32 *)&actor->angle_x = 0;
    *(s32 *)&actor->angle_z = 0;
    actor->angle_x = 0;
    actor->angle_y = 0;
    actor->angle_z = 0;
    actor->flags |= 6;
    RotMatrixYXZ(&actor->angle_x, actor->rotation);
    Obj_model_set(actor, (s32)(&actor->variant));
    actor->mode = 1;
    actor->act = 0;
    actor->color = 0x2C808080;
    Small_obj2D_floor_act_run(actor);
}

/* Runs the routine for the action byte. */
void Small_obj2D_floor_act_run(SMALL_OBJ2D_WORK *obj) {
    Small_obj2D_floor_act_tbl[obj->act](obj);
}

void Small_obj_free();

/* Mode 9: gives the small object slot back. */
void Small_obj2D_floor_free(void) {
    Small_obj_free();
}

extern s8 Player_on_carrier;
extern void *Player_carrier;

/* Action: waits until the player stands on it, then changes to variant 2 and starts a delay
   of 30 frames. Stays queued for the test against solid objects. */
void Small_obj2D_floor_act_wait(SMALL_OBJ2D_WORK *actor) {
    if (Player_on_carrier && Player_carrier == actor) {
        actor->act = 1;
        actor->variant = 2;
        Sound_call2(0x113, &actor->x);
        Obj_model_set(actor, (s32)(&actor->variant));
        actor->timer = 0x1E;
    }
    Obj_solid_add((UpdateActor *)actor, 5, -1, 0);
}

#include "stage_gate_pos.h"

extern void Obj_riders_release(u8 *);

/* Action: after the delay, bursts into rings of pieces over a grid of points, sets flag 0x60C
   if byte 5 is set, and goes to mode 2 (free). */
void Small_obj2D_floor_act_collapse(SMALL_OBJ2D_WORK *actor) {
    GatePos pos;

    if ((s8)actor->timer != 0) {
        actor->timer--;
        Obj_solid_add((UpdateActor *)actor, 5, -1, 0);
        return;
    }
    pos = *(GatePos *)&actor->x;
    pos.y -= 0x301;
    pos.x -= 0x3E;
    pos.z -= 0x3E;
    func_8010D9F8(0, 4, 1, &pos);
    pos.x -= 0x3E;
    pos.z -= 0x3E;
    func_8010D9F8(0, 5, 1, &pos);
    pos.x -= 0x3E;
    func_8010D9F8(0, 6, 1, &pos);
    pos.x -= 0x3E;
    func_8010D9F8(0, 6, 1, &pos);
    pos.x = (u16)actor->x;
    pos.z = (u16)actor->z;
    pos.x += 0x3E;
    pos.z += 0x3E;
    func_8010D9F8(0, 6, 1, &pos);
    pos.x += 0x3E;
    pos.z += 0x3E;
    func_8010D9F8(0, 5, 1, &pos);
    pos.x += 0x3E;
    func_8010D9F8(0, 4, 1, &pos);
    pos.x += 0x3E;
    func_8010D9F8(0, 6, 1, &pos);
    pos.x = (u16)actor->x;
    pos.z = (u16)actor->z;
    pos.x -= 0x3E;
    pos.z += 0x3E;
    func_8010D9F8(0, 5, 1, &pos);
    pos.x -= 0x3E;
    pos.z += 0x3E;
    func_8010D9F8(0, 6, 1, &pos);
    pos.x -= 0x3E;
    func_8010D9F8(0, 6, 1, &pos);
    pos.x -= 0x3E;
    func_8010D9F8(0, 4, 1, &pos);
    pos.x = (u16)actor->x;
    pos.z = (u16)actor->z;
    pos.x += 0x3E;
    pos.z -= 0x3E;
    func_8010D9F8(0, 6, 1, &pos);
    pos.x += 0x3E;
    pos.z -= 0x3E;
    func_8010D9F8(0, 4, 1, &pos);
    pos.x += 0x3E;
    func_8010D9F8(0, 5, 1, &pos);
    pos.x += 0x3E;
    func_8010D9F8(0, 4, 1, &pos);
    Obj_riders_release(actor);
    if (actor->options != 0) {
        Sce_flag_on(0x60C);
    }
    actor->mode = 2;
    Sound_call2(0x114, &actor->x);
}

/* Entry: runs the mode routine. */
void Small_obj2D_swing_run(SMALL_OBJ2D_WORK *obj) {
    Small_obj2D_floor_mode_tbl[obj->mode](obj);
}

/* Does nothing. */
void Small_obj2D_variant3_run(void) {
}

/* Runs the state routine, then rebuilds the pose matrix at 0x18 from the rotation at 0x30 with unit scale 0x1000. */
extern s32 (*Small_obj2D_swing_mode_tbl[])();
void RotMatrixYXZ(void *, void *);

/* Variant routine of the small object that turns when the player comes near: runs the mode,
   then builds the matrix at 0x18 from the angles at 0x30 with scale 0x1000. */
void Small_obj2D_swing_main(SMALL_OBJ2D_WORK *actor) {
    s32 scale[3];

    Small_obj2D_swing_mode_tbl[actor->mode](actor);
    RotMatrixYXZ(&actor->angle_x, actor->rotation);
    scale[0] = 0x1000;
    scale[1] = 0x1000;
    scale[2] = 0x1000;
    ScaleMatrix((s32)(actor->rotation), scale);
}

/* First frame: sets the model and changes the model of one of two map blocks (by byte 0xC). */
void Small_obj2D_swing_init(SMALL_OBJ2D_WORK *actor) {
    s16 pos[4];
    s32 value;

    actor->angle_x = 0;
    actor->angle_y = 0;
    actor->angle_z = 0;
    actor->flags |= 6;
    Obj_model_set(actor, (s32)(&actor->variant));
    value = 0x2C808080;
    actor->color = value;
    value = (s8)actor->xC;
    actor->mode = 1;
    actor->timer = 0x28;
    actor->act = 0;
    actor->lift_speed = 0x78;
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
void Small_obj2D_swing_act_run(SMALL_OBJ2D_WORK *obj) {
    Small_obj2D_swing_act_tbl[obj->act](obj);
}

extern s32 Vec_distance(void *, void *);
extern s32 Vec_facing_check_fixed(void *, s32, s32, void *, s32, s32);
extern void Map_block_model_set();
extern s32 Map_area_cell_get();

/* Action: waits until the player is within 0x384 and inside a narrow window a quarter
   turn from its heading, then
   starts the turn, changes the map block's model and plays a sound. */
void Small_obj2D_swing_act_wait(SMALL_OBJ2D_WORK *actor) {
    s32 centre[4];
    s16 pos[4];
    u8 *player = (u8 *)&Player_work;

    if (Vec_distance(player + 0x14, &actor->x) < 0x384) {
        centre[0] = actor->x << 16;
        centre[1] = actor->y << 16;
        centre[2] = actor->z << 16;
        if (Vec_facing_check_fixed(centre, actor->angle_y + 0x400, 0x100, player + 0x1C, Player_heading, 0x800) != 0) {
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
void Small_obj2D_swing_act_turn(SMALL_OBJ2D_WORK *actor) {
    s32 angle = (actor->angle_z - 0x50) & 0xFFF;

    actor->angle_z = angle;
    if (angle < 0xC01) {
        actor->angle_z = 0xC00;
        actor->act = 2;
    }
}

/* Does nothing. */
void Small_obj2D_swing_act2(void) {
}

void Small_obj_free();

/* Mode 9: gives the small object slot back. */
void Small_obj2D_swing_free(void) {
    Small_obj_free();
}

/* Does nothing. */
void Small_obj2D_variant5_run(void) {
}

extern void (*Small_obj2D_switch_mode_tbl[])(u8 *);

/* Variant routine of the timed switch: runs the mode, then builds the matrix with its height
   scaled by the word at 0x2C. */
void Small_obj2D_switch_main(SMALL_OBJ2D_SWITCH_WORK *actor) {
    s16 rot[4];
    s32 scale[3];

    Small_obj2D_switch_mode_tbl[actor->mode](actor);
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
void Small_obj2D_switch_init(SMALL_OBJ2D_SWITCH_WORK *actor) {
    actor->rotation[0] = 0x1000;
    actor->rotation[1] = 0;
    actor->rotation[2] = 0x1000;
    actor->rotation[3] = 0;
    actor->rotation[4] = 0x1000;
    actor->height_scale = 0;
    *(s32 *)&actor->angle_x = 0;
    *(s32 *)&actor->angle_z = 0;
    actor->flags |= 6;
    Obj_model_set(actor, (s32)(&actor->variant));
    actor->mode = 1;
    actor->act = 0;
    actor->step = 0;
    actor->color = 0x2C808080;
    actor->height_scale = 0x1000;
}

#include "stage_piece_pos.h"

extern void (*Small_obj2D_switch_act_tbl[])(u8 *);

/* One frame of the timed switch: adds a hit sphere in front of it; a hit word starts (or
   restarts) action 1. Then runs the action. */
void Small_obj2D_switch_play(SMALL_OBJ2D_SWITCH_WORK *actor) {
    PiecePos pos;
    s32 *hit = (s32 *)(&actor->hit_word);

    if (*hit != 0) {
        actor->act = 1;
    }
    pos = *(PiecePos *)&actor->x;
    pos.y -= 0x28;
    pos.z -= 0x80;
    Hit_sphere_add(&pos, 0x3C, 0, 0xC000, actor->id, hit, 0x4000000, 0, 0x80);
    Small_obj2D_switch_act_tbl[actor->act](actor);
    actor->hit_word = 0;
}

void Small_obj_free();

/* Mode 9: gives the small object slot back. */
void Small_obj2D_switch_free(void) {
    Small_obj_free();
}

/* Does nothing. */
void Small_obj2D_switch_act0(void) {
}

/* Action: turns on the story flag byte 5 picks (0x605, 0x606, 0x604), with a sound if it was
   off, flattens the switch and starts a wait of 0x80 frames. */
void Small_obj2D_switch_act_on(SMALL_OBJ2D_WORK *actor) {
    s32 *scale_y = (s32 *)(&actor->matrix_trans_x);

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
void Small_obj2D_switch_act_off_wait(SMALL_OBJ2D_SWITCH_WORK *actor) {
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

extern void (*Small_obj2D_barrier_mode_tbl[])(u8 *);

/* Variant routine of the barrier: runs the mode, then builds the matrix turned a quarter
   turn, with its height scaled by the word at 0x2C. */
void Small_obj2D_barrier_main(SMALL_OBJ2D_BARRIER_WORK *actor) {
    s16 rot[4];
    s32 scale[3];

    Small_obj2D_barrier_mode_tbl[actor->mode](actor);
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
extern void Small_obj2D_barrier_play(SMALL_OBJ2D_BARRIER_WORK *);

/* First frame of the barrier: sets it up at full height, puts a small object of kind 0x16 at a
   fixed place for this stage and runs the play routine. */
void Small_obj2D_barrier_init(SMALL_OBJ2D_WORK *actor) {
    SMALL_OBJ2D_BARRIER_WORK *child;
    s32 *scale_y;

    actor->rotation[0] = 0x1000;
    /* 0x1C and 0x24: words of rotation. 0x2C: translation of the matrix (later the height scale).
       Offsets stay: member stores change the code. */
    M2C_FIELD(actor, s32 *, 0x1C) = 0;
    actor->rotation[2] = 0x1000;
    M2C_FIELD(actor, s32 *, 0x24) = 0;
    actor->rotation[4] = 0x1000;
    M2C_FIELD(actor, s32 *, 0x2C) = 0;
    *(s32 *)&actor->angle_x = 0;
    *(s32 *)&actor->angle_z = 0;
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
        child->timer = 0;
        child->lift_speed = 0;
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
        ((SMALL_OBJ2D_BARRIER_WORK *)actor)->spawned_object = child;
    }
    Small_obj2D_barrier_play(actor);
}

extern s32 Moji_word __asm__("Moji_flag");
extern void MojiTaskKill();
extern s32 MojiTaskExec2(s32, s32);

/* One frame of the barrier. When its first story flag is set it shows a message and holds the
   player. If the second flag is on and the first answer is picked, it sinks, is freed with its
   kind 0x16 object, sets the area's done flag and fades; otherwise it clears the first flag. */
void Small_obj2D_barrier_play(SMALL_OBJ2D_BARRIER_WORK *actor) {
    PiecePos pos;
    PLAYER_WORK *player;
    s32 *scale_y;
    u16 *stage;
    s32 flag;

    pos = *(PiecePos *)&actor->x;
    pos.y -= 0x96;
    Hit_sphere_add(&pos, 0x96, 0, 0x8000, actor->id, (s32 *)(&actor->angle_x), 0x4000001, 0, 0x80);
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
                if (actor->xB == 0) {
                    Sound_call2(0x17A, &actor->x);
                    actor->xB++;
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
                    (actor->spawned_object)[8] = 2;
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
void Small_obj2D_barrier_free(void) {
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
    extern void *Small_obj2C_list_tbl[];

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
            entry = Small_obj2C_list_tbl[*(s8 *)&Game_area_no];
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

typedef struct { s16 x, y, z, pad; } SVec_801044F8;
typedef struct { s32 x, y, z, pad; } Vec_801044F8;
typedef struct { s32 rotation[5]; s32 position[3]; } Matrix_801044F8;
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
    SVec_801044F8 pos;
    s32 color;
    s32 slot;
} Door_801044F8;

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
    Door_801044F8 *door = work;
    SVec_801044F8 playerScreen;
    SVec_801044F8 besideScreen;
    SVec_801044F8 doorScreen;
    SVec_801044F8 beside;
    Vec_801044F8 offset;
    Vec_801044F8 playerView;
    Vec_801044F8 besideView;
    Vec_801044F8 doorView;
    Matrix_801044F8 turn;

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
        gte_SetRotMatrix((Matrix_801044F8 *)0x1F800008);
        gte_SetTransMatrix((Matrix_801044F8 *)0x1F800008);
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
extern EventSlot Map_block_models[];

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

extern u16 Player_pos;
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

#include "stage_event_slot.h"
extern EventSlot Map_block_models[];

/* Shut again: gives the map block its first model back and returns to mode 0. */
void Small_obj2F_block_restore(SMALL_OBJ2F_WORK *obj) {
    Map_block_models[obj->map_block].value = obj->shut_model;
    obj->mode = 0;
}

s32 RotMatrixY();
u8 *Model_find(s32);
extern u8 Game_door_count;
extern s16 Stage_map_block_y_tbl[][6];
extern s16 Stage_map_block_z_tbl[][6];

typedef struct { s16 x, y, z, pad; } Vec16_80108B70;

typedef struct {
    s32 image;
    s32 model;
    s16 x, y, z;
    u8 parts[2];
} Prop_80108B70;

typedef struct { u8 area, room; Prop_80108B70 *props; } PropList_80108B70;

typedef struct {
    u8 u0, v0, u1, v1;
    u16 width, height;
    s16 *cells;
} AreaScratch_80108B70;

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
} Object_80108B70;

typedef struct { u8 value; } Count_80108B70;

typedef struct { s16 x, z; } Offset_80108B70;

#define SCRATCH_80108B70 ((AreaScratch_80108B70 *)0x1F800040)

/* Finds the door list of the loaded stage and area, then looks at every map block of the area: where the
   block's model is on the list, creates two small objects there, the halves of a door, and gives the pair
   the next number from a running count.
   A list entry gives each half a variant (high 4 bits) and a quarter turn (low 4 bits).
   Each half keeps the block's own model and a second one for the mode routines to swap in. */
void Small_obj2F_doors_spawn(void) {
    extern PropList_80108B70 Small_obj2F_door_tbl[];
    extern Offset_80108B70 Small_obj2F_offset_tbl[];
    Vec16_80108B70 pos;
    s32 i, n, x, cell;
    s32 left, right, top, bottom;
    s32 y, pairNo, model;
    Prop_80108B70 *props = (Prop_80108B70 *)1;
    s32 found = 0;
    Object_80108B70 *half;

    for (i = 0; Small_obj2F_door_tbl[i].area != 0xFF; i++) {
        if (((s8 *)&Game_stage_no)[0] == Small_obj2F_door_tbl[i].area && ((s8 *)&Game_stage_no)[1] == Small_obj2F_door_tbl[i].room) {
            props = Small_obj2F_door_tbl[i].props;
            found = 1;
            break;
        }
    }
    if (found) {
        pairNo = *(u8 *)&Game_door_count;
        left = SCRATCH_80108B70->u0;
        right = SCRATCH_80108B70->u1;
        top = SCRATCH_80108B70->v0;
        bottom = SCRATCH_80108B70->v1;
        for (y = top; y < bottom; y++) {
            for (x = left; x < right; x++) {
                cell = (SCRATCH_80108B70->cells + (x - left))[(y - top) * SCRATCH_80108B70->width];
                if (cell > 0) {
                    model = *((s32 *)Map_block_models[cell].value);
                    n = 0;
                    do {
                        if (props[n].model == model) {
                            for (i = 0; i < 2; i++) {
                                half = ((Object_80108B70 *(*)(void))Small_obj_alloc)();
                                if (half != NULL) {
                                    half->kind = 5;
                                    half->routine = 0x2F;
                                    half->stage = props[n].parts[i] >> 4;
                                    ((void (*)(void *, void *))Obj_model_set)(half, &half->stage);
                                    half->side = props[n].parts[i] & 0xF;
                                    half->group = pairNo;
                                    pos = *(Vec16_80108B70 *)(0x8015C000 + cell * 12);
                                    half->x = (((Vec16_80108B70 *)(0x8015C000 + cell * 12))->x + props[n].x) + Small_obj2F_offset_tbl[half->side].x;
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
                            ((Count_80108B70 *)&Game_door_count)->value++;
                        }
                        n++;
                    } while (props[n].image != 0);
                }
            }
        }
    }
}
#undef SCRATCH_80108B70

/* Entry: runs the mode routine. */
void Effect0F_main(EFFECT_WORK *obj) {
    Effect0F_mode_tbl[obj->mode](obj);
}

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
void Effect17_main(EFFECT_WORK *obj) {
    Effect17_mode_tbl[obj->mode](obj);
}

extern u16 Effect17_grow_speed_tbl[][4];
extern u16 Effect17_grow_speed_alt_tbl[][4];
extern u16 Effect17_grow_accel_tbl[][4];
extern u16 Effect17_length_speed_tbl[][4];
extern u16 Effect17_length_accel_tbl[][4];
extern u16 Effect17_brightness_tbl[];

/* Loads the speeds and accelerations for the variant (the start speed also by bit 1 of byte 0xC),
   sets the model, turns it a quarter turn one way or the other by bit 2 of byte 0xC, starts at size 0
   and goes to mode 1. */
void Effect17_init(EFFECT17_WORK *actor) {
    s16 rot[4];
    s32 scale[4];
    u16 *motion = (u16 *)(&actor->grow_speed);

    actor->flags |= 2;
    actor->size = 0;
    if (actor->side_bits & 1) {
        actor->grow_speed = Effect17_grow_speed_alt_tbl[actor->variant][0];
    } else {
        actor->grow_speed = Effect17_grow_speed_tbl[actor->variant][0];
    }
    motion[1] = Effect17_grow_accel_tbl[actor->variant][0];
    motion[3] = Effect17_length_speed_tbl[actor->variant][0];
    motion[4] = Effect17_length_accel_tbl[actor->variant][0];
    motion[5] = 0;
    Obj_model_set(actor, (s32)(&actor->variant));
    rot[0] = 0;
    rot[1] = ((actor->side_bits << 10) & 0x800) - 0x400;
    rot[2] = 0;
    RotMatrixYXZ(rot, (u8 *)actor + 0x18);
    scale[0] = scale[1] = scale[2] = (s16)motion[2];
    ScaleMatrix((s32)((u8 *)actor + 0x18), (void *)scale);
    actor->color = 0x02808080;
    actor->step = 0x80;
    actor->act = 0;
    actor->mode++;
    actor->brightness = Effect17_brightness_tbl[actor->variant];
}

#include "stage_ring_pos.h"
TrailEffect *Effect_alloc(void);

/* Variant 0 grows, most along its length, spawns a variant 1 effect when the growth speed reaches 0,
   then shrinks in length, widens and fades until it is removed. Other variants grow in all directions
   and dim until their growth speed turns negative. */
void Effect17_play(EFFECT17_WORK *actor) {
    s16 rot[4];
    s32 scale[4];
    u16 *motion = (u16 *)(&actor->grow_speed);
    EFFECT17_WORK *spark;
    u8 level;
    s32 blue;

    actor->grow_speed += actor->grow_accel;
    actor->size += (u16)actor->grow_speed;
    if (actor->variant) {
        level = actor->brightness;
        blue = level * 4;
        if (level) {
            actor->brightness = level - 1;
        }
        actor->color = ((level << 18) | 0x02000000 | (level << 10)) | blue;
        if (actor->grow_speed < 0) {
            goto kill;
        }
        scale[0] = scale[1] = scale[2] = actor->size;
    } else {
        if (actor->length_speed > 0) {
            actor->length_speed += actor->length_accel;
            actor->length += (u16)actor->length_speed;
            if (actor->length_speed == 0) {
                if (actor->side_bits & 1) {
                    actor->grow_accel = actor->length * 3 / 4;
                } else {
                    actor->grow_accel = actor->length / 2;
                }
                spark = (u8 *)Effect_alloc();
                if (spark) {
                    spark->flags = 5;
                    spark->kind = 0x17;
                    spark->variant = 1;
                    spark->side_bits = actor->side_bits;
                    *(RingPos *)&spark->model_pos[0] = *(RingPos *)&actor->model_pos[0];
                }
            }
            if ((s16)motion[3] > 0) {
                goto grow;
            }
        }
            level = actor->step;
            if (level) {
                actor->step = level - 0x10;
            }
            actor->color = ((level << 16) | 0x02000000 | (level << 8)) | level;
            motion[5] -= 0x32;
            motion[1] += 0x14;
            scale[0] = scale[1] = (s16)motion[1];
        goto finish;
    grow:
            if (actor->side_bits & 1) {
                scale[0] = scale[1] = (s16)motion[5] * 3 / 4;
            } else {
                scale[0] = scale[1] = (s16)motion[5] / 2;
            }
    finish:
        scale[2] = (s16)motion[5] * 2;
        if ((s16)motion[5] >= 0 && actor->step) {
            goto draw;
        }
    kill:
        Effect_free(actor);
        return;
    }
draw:
    rot[0] = 0;
    rot[1] = ((actor->side_bits << 10) & 0x800) - 0x400;
    rot[2] = 0;
    RotMatrixYXZ(rot, (u8 *)actor + 0x18);
    ScaleMatrix((s32)((u8 *)actor + 0x18), (void *)scale);
}

/* Mode 1: frees the effect. */
void Effect17_free(void) {
    ((void (*)())Effect_free)();
}

/* Entry: runs the mode routine. */
void Effect18_main(EFFECT_WORK *obj) {
    Effect18_mode_tbl[obj->mode](obj);
}

#include "stage_spark.h"
extern SparkDef Effect18_line_tbl[];
s32 rand();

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

/* Mode 1: frees the effect. */
void Effect18_free(void) {
    ((void (*)())Effect_free)();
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

s32 Sound_call2();
s32 Sight_probe_check();
void Actor_free();
void Obj_drops_row_spawn(void *, void *, s32);
s32 Actor03_patrol_pick();
s32 Actor03_damage_take();

typedef struct { s16 x, y, z, pad; } Vec16_80102600;

typedef struct {
    u8 kind, pad1, size, look;
    u8 pad4[0x34];
    Vec16_80102600 pos;
} Effect_80102600;

typedef struct {
    u16 flags;
    s16 count, timer, move, pause, total;
    u8 padC[0x18];
    u8 sight[0x10];
    s16 rest, wait, fuse;
    u8 pad3A[6];
    Effect_80102600 *effect;
} Work_80102600;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[5];
    u8 routine, stage, step;
    u8 padC[2];
    u8 blocked;
    u8 padF[5];
    Vec16_80102600 pos;
    u8 pad1C[0x52];
    s16 life;
    u8 pad70[0x110];
    Vec16_80102600 centre;
    u8 pad188[0x328 - 0x188];
    Work_80102600 work;
} Actor_80102600;

/* Mode 1: looks for the player (flag 0x10), takes a hit while flag 2 allows
   it, runs the action and, when the action says it is done (flag 1), picks the
   next one. A flinch at life 50 or less leads to the self-destruct action.
   Runs the countdowns; flag 0x40 is the death fuse, after which the actor
   blasts, drops its pickups and is removed. */
void Actor03_play(Actor_80102600 *actor) {
    extern void (*Actor03_act_tbl[])();
    Work_80102600 *work = &actor->work;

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

s32  Camera_in_move(void);
s16  Angle_turn_step(s16, s16, s16);
void Vec_offset_by_heading(OFS *, s16, s16, s32, s32);
s32  MojiTaskExec2(s32, s32);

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

s32 Vec_turn_step(s32, s32, s16, s32);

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
    } Work_80106568;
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
        Work_80106568 work;
    } Actor_80106568;
    Actor_80106568 *actor = arg;
    Work_80106568 *work = &actor->work;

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

RODATA_FILE(03);
s32 Vec_turn_step(s32, s32, s16, s32);
void Obj_move_by_heading(void *, s32, s32, s32);
s32 Obj_map_collide();
void Actor_free(u8 *);

typedef struct { s16 x, y, z, pad; } Vec16_80106850;
typedef struct { s32 x, y, z, pad; } Vec32_80106850;

typedef struct {
    u8 pad0[0xA];
    u8 pause;
    u8 padB[5];
} Move_80106850;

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
} Work_80106850;

typedef struct {
    u8 pad0[2];
    u8 moveSet, bits;
    u8 pad4[5];
    u8 routine, stage, sub;
    u8 padC;
    u8 wait;
    u8 padE[6];
    Vec16_80106850 pos;
    Vec32_80106850 fixed;
    Vec16_80106850 prevPos;
    Vec32_80106850 prevFixed;
    u8 pad44[0x12];
    s16 angle;
    u8 pad58[0xC];
    s16 turnRate;
    u8 pad66[0xAC - 0x66];
    u8 action;
    u8 padAD[0x328 - 0xAD];
    Work_80106850 work;
} Actor_80106850;

#define ABS_80106850(x) ((x) < 0 ? -(x) : (x))

/* Action 3: rush attack. A short wind-up, then it runs along the floor,
   turning toward the player only in the last 4 frames. The contact attack goes
   off once it connects, which leads to action 6. A floor step over 32 puts it
   back and drops it into action 8; variant bit 0x20 removes it at the end. */
void Actor03_act_attack_rush(Actor_80106850 *actor) {
    Work_80106850 *work = &actor->work;

    if (actor->work.hit & 0x2000000) {
        actor->work.pause = 0;
    }
    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 2;
        actor->turnRate = 0;
        work->timer = 5;
        work->pause = ((Move_80106850 *)(*(u8 ***)&Actor_param_tbl)[actor->moveSet])[work->move].pause;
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
            if (ABS_80106850(actor->pos.y - actor->prevPos.y) > 0x20) {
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
#undef ABS_80106850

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

extern u8 Actor03_hurt_back_tbl[];
extern u8 Actor03_hurt_back_time_tbl[];

typedef struct {
    u16 flags, pad2;
    s16 timer;
    u8 pad6[0x48 - 6];
    s32 hit;
} BounceState_80103654;

/* Action 7: knocked back. Thrown backward in up to five bounces, each timed by
   a table of byte pairs, with no hit sphere if its life is gone. After the last
   landing it is done if dead; if not, it turns toward the player for a while
   first. */
void Actor03_act_hurt_back(ACTOR03_WORK *actor) {
    BounceState_80103654 *state = (BounceState_80103654 *)(&actor->state.work_flags);
    s32 turn;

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
        state->hit = Obj_map_collide(actor);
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
s32 Vec_turn_step(s32, s32, s16, s32);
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

RODATA_FILE(04);
void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
s32 Pl_control_take_try(void *);
void Talk_start(void *, s32, s32, s32);
s32 Actor35_full_check(ACTOR35_WORK *arg0);
s32 Actor35_front_check(ACTOR35_WORK *actor);
void Text_found_start(s32, s32, s32, s32);

/* At actor + 0x308. Bit 0x02 of `flags`: the player can not take what is on
   offer, so the giving steps are skipped. `hit` is what the engine reports for
   the actor's hit box. */
typedef struct {
    u16 flags;
    u8 pad2[0x18 - 2];
    s32 hit;
} TalkState_80108290;

/* Variant 0: an object the player examines that hands something over. actor[8] is the step: set up,
   wait to be examined, hold the player, open (skipped once emptied), give, close, let the player go.
   Byte 0xD says what: 0 only shows message byte 0xE; 1 message 0; bit 0x80 money (low 7 bits and byte 0xE);
   else thing number 0xE (-1 is nothing). Byte 0xC + 0x400 is the story flag set when money or a thing is given.
   `kind` and `item` are one-byte variables also tested as whole numbers, which keeps the stack frame. */
void Actor35_give_run(ACTOR35_WORK *actor) {
    TalkState_80108290 *state = (TalkState_80108290 *)(&actor->state_flags);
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

/* Trap mode 2: frees the actor. */
void Actor35_trap_free(void) {
    ((void (*)())Actor_free)();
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

#include "stage_vec_pair.h"
/* Sets the actor's aim point to its first joint and the player's to the player's position, then
   returns 1 unless the player is behind the actor. */
s32 Actor35_front_check(ACTOR35_WORK *actor) {
    extern PairPos Player_aim_point;
    s32 Obj_aim_bearing_flags();
    u8 out[16];
    s16 size[4];

    *(PairPos *)&actor->aim_x = *(PairPos *)&actor->joint_x;
    Player_aim_point = *(PairPos *)&Player_pos;
    size[0] = 2;
    size[1] = 9;
    size[2] = 4;
    if (((s32 (*)(u8 *, void *, s16 *, u8 *))Obj_aim_bearing_flags)(actor, &Player_work, size, out) & 0x10) {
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

/* Trap mode 2: frees the actor. */
void Actor37_free(void) {
    ((void (*)())Actor_free)();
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

void Obj_move_by_heading(void *, s32, s32, s32);
/* Action 3, chase: turns toward the player 0x40 a frame while moving. Turns around at a wall or a
   change of floor height. When the player is ahead and the value at 0x80 (squared distance) is at most
   1000000, starts the attack (action 4). */
void Actor3D_act_chase(ACTOR3D_WORK *actor) {
    u8 *player = (u8 *)&Player_work;
    if (actor->state.map_flags & 5) {
        Actor3D_turn_back_set(actor);
    } else {
        actor->heading = ((u16)actor->heading + ((s16 (*)(void *, void *, s16, s32))Vec_turn_step)(&actor->x, (void *)(player + 0x14), actor->heading, 0x40)) & 0xFFF;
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
    Actor3D_act_attack_step_tbl[work->step](work);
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

/* Action 5, back away: turns toward the player 0x80 a frame while moving at the speed set for
   backing (stopped at a wall or a change of floor height), and walks when the timer at 0x382 ends. */
void Actor3D_act_back_away(ACTOR3D_WORK *actor) {
    u8 *player = (u8 *)&Player_work;

    if (actor->state.map_flags & 5) {
        actor->speed_x = 0;
    }
    if (--actor->state.back_timer == 0) {
        Actor3D_walk_set(actor);
    } else {
        actor->heading = ((u16)actor->heading +
            ((s16 (*)(void *, void *, s16, s32))Vec_turn_step)(&actor->x, player + 0x14, actor->heading, 0x80)) & 0xFFF;
        Obj_move_by_heading(actor, actor->speed_x, actor->speed_y, actor->speed_z);
    }
}

void Actor3D_act_hurt_fall(u8 *work);
void Actor3D_act_hurt_bounce(OBJ_WORK *work);

/* Runs one routine while the object's step (byte 0xA) is 0 and another one after it. */
void Actor3D_act_hurt(ACTOR3D_WORK *work) {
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

/* Trap mode 2: frees the actor. */
void Actor3D_free(void) {
    ((void (*)())Actor_free)();
}

#include "stage_vec_pair.h"
extern void (*Actor4B_mode_tbl[])(u8 *);
void Obj_anim_step();

/* Each frame: saves the last position, angles and animation, draws a new random number for the work
   area and runs the mode routine. Then starts a changed animation, or steps it (held on one frame while
   flag 0x10 is clear), and adds the hit sphere while flag 8 is set. */
void Actor4B_main(ACTOR4B_WORK *actor) {
    ACTOR4B_STATE *work;

    actor->last_anim = actor->anim_no;
    *(PairPos *)&actor->prev_x = *(PairPos *)&actor->x;
    *(PairRect *)&actor->prev_x_fixed = *(PairRect *)&actor->x_fixed;
    *(PairPos *)&actor->prev_pitch = *(PairPos *)&actor->pitch;
    actor->color = 0x4210;
    actor->state.random = rand();
    Actor4B_mode_tbl[actor->mode](actor);
    work = (u8 *)actor + 0x328;
    if (actor->last_anim != actor->anim_no) {
        Obj_anim_set(actor, actor->anim_no, 0);
    } else if (actor->state.work_flags & 0x10) {
        Obj_anim_step(actor);
    } else {
        Obj_anim_set(actor, actor->last_anim, actor->anim_frame);
    }
    if (work->work_flags & 8) {
        Actor4B_hit_add(actor);
    }
}

#include "stage_spawn_fields.h"
extern u8 Actor4B_body_box[];

/* Sets up the model, scale, sight probe, body box and life (16 times the kind's table value) and
   goes to mode 1 in action 1. The work flags at 0x32C start as 0x5A: takes damage (2), hit sphere (8),
   animation runs (0x10) and 0x40, whose use was not found. */
void Actor4B_init(ACTOR4B_WORK *actor) {
    u8 value;
    SpawnFields *fields = (SpawnFields *)actor;

    actor->xF = 1;
    actor->pitch = 0;
    actor->roll = 0;
    *(u32 *)&actor->turn_a = 0;
    actor->flags |= 2;
    Obj_model_set(actor, (s32)(&actor->variant));
    *(u32 *)&actor->scale_x = 0x02000200;
    *(u32 *)&actor->scale_z = 0x200;
    actor->state.work_flags = 0x5A;
    *(u32 *)&actor->state.action_timer = 0;
    *(u32 *)&actor->state.attack_power = 0;
    Sight_probe_init(&actor->state.sight_probe, Actor_param_tbl[actor->kind][0xF], -0x60);
    fields->unk340 = 0;
    fields->unk344 = 0;
    fields->unk354 = 0;
    fields->unk366 = 0;
    value = Actor_param_tbl[actor->kind][8];
    actor->body_box = Actor4B_body_box;
    actor->mode = 1;
    actor->act = 1;
    *(u16 *)&actor->step = 0;
    actor->life = value << 4;
    actor->life_max = value << 4;
    actor->life_before = value << 4;
    Obj_anim_set(actor, 1, 0);
    actor->color = 0x4210;
    actor->speed_x = 0x180;
    actor->speed_z = 0;
    actor->speed_y = 0;
    *(u32 *)&actor->accel_x = 0;
    *(u32 *)&actor->accel_z = 0;
}

void Actor4B_effect17_spawn();
void Actor4B_act_pick(void *arg);
s32 Actor4B_damage_take(s32);
extern s32 (*Actor4B_act_tbl[])();

/* Each frame: notes whether the sight probe saw the player (flag 0x20), takes damage, runs the action,
   and when x crosses one of four lines around the strip from -0x400 to 0 spawns an effect of kind 0x17
   at that side of it. When the action has set flag 1 it picks the next action. The damage total for the
   stagger falls by 1 a frame. */
void Actor4B_play(s32 actor) {
    s16 pile;
    s16 prevX;
    s32 crossing;
    u16 flags;
    ACTOR4B_STATE *work;

    work = actor + 0x328;
    if (Sight_probe_check(actor + 0x350, actor) != 0) {
        flags = ((ACTOR4B_WORK *)actor)->state.work_flags | 0x20;
    } else {
        flags = ((ACTOR4B_WORK *)actor)->state.work_flags & 0xFFDF;
    }
    ((ACTOR4B_WORK *)actor)->state.work_flags = flags;
    if (work->work_flags & 2) {
        Actor4B_damage_take(actor);
    }
    Actor4B_act_tbl[((ACTOR4B_WORK *)actor)->act](actor);
    prevX = ((ACTOR4B_WORK *)actor)->prev_x;
    crossing = 0;
    if (prevX < -0x500) {
        crossing = ((ACTOR4B_WORK *)actor)->x >= -0x500;
    }
    if ((prevX >= -0x2FF) && (((ACTOR4B_WORK *)actor)->x < -0x2FF)) {
        crossing = 2;
    }
    if ((((ACTOR4B_WORK *)actor)->prev_x >= 0x101) && (((ACTOR4B_WORK *)actor)->x < 0x101)) {
        crossing = 3;
    }
    if ((((ACTOR4B_WORK *)actor)->prev_x < -0x100) && (((ACTOR4B_WORK *)actor)->x >= -0x100)) {
        crossing = 4;
    }
    if (crossing != 0) {
        Actor4B_effect17_spawn(actor, crossing - 1);
    }
    if (work->work_flags & 1) {
        Actor4B_act_pick(actor);
        (*(s16 *)&((ACTOR4B_WORK *)actor)->step) = 0;
        work->work_flags = (u16) (work->work_flags & 0xFFFE);
    }
    pile = work->damage_pile;
    if (pile != 0) {
        work->damage_pile = (s16) (pile - 1);
    }
    work->hit_word = 0;
}

void Obj_move_by_heading(void *, s32, s32, s32);
void Actor_free(u8 *);
void Obj_drops_spawn(void *, void *);
void Actor4B_effect_spawn(u16 *pos);

/* Mode 2, dying: falls with animation 4 until y reaches -1, then makes blasts at four joints,
   drops its pickups and frees itself. */
void Actor4B_die(ACTOR4B_WORK *actor) {
    u8 *parts;

    switch (actor->attack_stage) {
    case 0:
        actor->speed_x = 0;
        actor->speed_y = 0;
        actor->speed_z = 0;
        actor->anim_no = 4;
        actor->attack_stage++;
        break;
    case 1:
        actor->speed_y += 0x40;
        Obj_move_by_heading(actor, 0, actor->speed_y, 0);
        if (actor->y >= -1) {
            parts = &actor->body_x;
            Actor4B_effect_spawn(parts);
            Actor4B_effect_spawn(&actor->muzzle_x);
            Actor4B_effect_spawn((u8 *)actor + 0x1B8);
            Actor4B_effect_spawn(&actor->attack_joint_x);
            Obj_drops_spawn(actor, parts);
            Actor_free(actor);
        }
        break;
    }
}

/* Mode 3: only selects animation 0. What sets this mode is unknown. */
void Actor4B_mode3(OBJ_WORK *actor) {
    actor->anim_no = 0;
}

/* Action 0, wait: turns toward the player 8 a frame. After 30 frames it asks for the next action,
   noting that the player was seen (0x80) and was also straight ahead (0x100). */
void Actor4B_act_wait(ACTOR4B_WORK *actor) {
    ACTOR4B_STATE *work = &actor->state;
    s32 hit;
    u16 flags;

    hit = Actor4B_turn_to_player(actor, 2, 8);
    switch (actor->attack_stage) {
    case 0:
        actor->state.action_timer = 0x1E;
        actor->anim_no = 0;
        actor->attack_stage = 1;
        break;
    case 1:
        if (--*(s16 *)&actor->state.action_timer == 0) {
            actor->attack_stage = 2;
        }
        break;
    case 2:
        flags = actor->state.work_flags;
        if (flags & 0x20) {
            actor->state.work_flags = flags | 0x80;
            if (hit & 2) {
                actor->state.work_flags = flags | 0x180;
            }
        }
        work->work_flags |= 1;
        break;
    }
}

RODATA_FILE(05);
typedef struct { s16 x, y, z, pad; } Vec_8010CB98;
typedef struct { s32 x, y, z, pad; } Fixed_8010CB98;
typedef struct {
    u8 pad0[0xB];
    u8 step;
    u8 padC[8];
    Vec_8010CB98 pos;
    Fixed_8010CB98 fixed;
    Vec_8010CB98 prevPos;
    Fixed_8010CB98 prevFixed;
    s16 speed;
    u8 pad46[0x10];
    s16 angle;
    u8 pad58[0x4F];
    s8 animEnd;
    u8 padA8[4];
    u8 action;
} Actor_8010CB98;
typedef struct { u8 pad0[4]; u16 flags; u16 random; s16 timer; u8 padA[0x32]; s16 turn; } Work_8010CB98;
/* Action 1, wander: at a height held at y -0x200, goes straight, curves or stops and turns round, by
   random timers. Turns round when the floor ahead changes or it leaves its two ranges of x. Seeing the
   player asks for the next action. */
void Actor4B_act_wander(void *arg) {
    extern s32 Actor4B_edge_check(OBJ_WORK *actor);
    Actor_8010CB98 *actor = arg;
    Work_8010CB98 *work = (Work_8010CB98 *)((u8 *)actor + 0x328);
    s32 roll;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        work->timer = work->random % 60 + 0x1E;
        break;
    case 1:
        if (--work->timer == 0) {
            roll = work->random & 0xF;
            actor->speed = 0x180;
            if (roll < 7) {
                work->turn = 0;
                actor->step = 0;
            } else if (roll < 0xB) {
                work->turn = 0x20;
                actor->step = 0;
            } else if (roll < 0xF) {
                work->turn = -0x20;
                actor->step = 0;
            } else {
                work->turn = 0;
                actor->speed = 0;
                actor->step = 2;
            }
        }
        break;
    case 2:
        actor->step = 3;
        actor->action = 2;
        break;
    case 3:
        if (actor->animEnd == -1) {
            actor->step = 4;
        }
        break;
    case 4:
        actor->step = 1;
        actor->speed = 0x180;
        actor->action = 1;
        actor->angle -= 0x800;
        work->timer = 2;
        break;
    }
    actor->angle = (actor->angle + work->turn) & 0xFFF;
    Obj_move_by_heading(actor, actor->speed, 0, 0);
    if ((s16)Actor4B_edge_check((u8 *)actor) != 0) {
        actor->pos = actor->prevPos;
        actor->fixed = actor->prevFixed;
        work->turn = 0;
        actor->speed = 0;
        actor->step = 2;
    }
    actor->pos.y = -0x200;
    actor->fixed.y = 0xFE000000;
    if (work->flags & 0x20) {
        work->flags |= 1;
    }
}

typedef struct {
    u8 pad0[0xB];
    u8 step;
    u8 padC[8];
    s16 x, y, z, pad1A;
    s32 fixedX, fixedY, fixedZ, pad28;
    u8 pad2C[0x18];
    s16 speed, rise;
    s32 climb;
    u8 pad4C[0xA];
    s16 angle;
    u8 pad58[0x4F];
    s8 animEnd;
    u8 padA8[4];
    u8 action;
} Actor_8010CDB0;
typedef struct {
    u8 pad0[4];
    u16 flags;
    u8 pad6[2];
    s16 timer, span;
    u8 padC[0x2C];
    s16 from, to;
} Work_8010CDB0;
/* Action 2, jump down: walks to a starting point on its side, turns toward the middle, runs and
   leaps, falls to y -1, is put at x -0x200, slides to a stop and asks for the next action. */
void Actor4B_act_jump_down(void *arg) {
#define actor ((Actor_8010CDB0 *)arg)
#define MOVE_8010CDB0 ((s32 (*)(void *, s32, s32, s32))Obj_move_by_heading)
    Work_8010CDB0 *work = (Work_8010CDB0 *)((u8 *)actor + 0x328);

    switch (actor->step) {
    case 0:
        actor->action = 1;
        if (actor->x < -0x200) {
            if (actor->x < -0x800) {
                actor->step = 5;
                work->to = 0xC00;
            } else {
                actor->step = 1;
                work->to = 0x400;
            }
        } else if (actor->x > 0x400) {
            actor->step = 5;
            work->to = 0x400;
        } else {
            actor->step = 1;
            work->to = 0xC00;
        }
        work->from = actor->angle;
        work->timer = work->span = 0x1E;
        if (work->to - work->from >= 0x800) {
            work->from += 0x1000;
        } else if (work->from - work->to >= 0x800) {
            work->to += 0x1000;
        }
        break;
    case 1:
        work->timer--;
        actor->angle = (work->timer * work->from + (work->span - work->timer) * work->to) / work->span;
        if (work->timer == 0) {
            actor->angle = work->to & 0xFFF;
            actor->speed = 0x200;
            actor->step = 2;
        }
        break;
    case 2:
        MOVE_8010CDB0(actor, actor->speed, 0, 0);
        if (actor->x < -0x200) {
            if (actor->x < -0xA00) {
                actor->action = 2;
                actor->step = 3;
            }
        } else if (actor->x > 0x600) {
            actor->action = 2;
            actor->step = 3;
        }
        break;
    case 3:
        if (actor->animEnd == -1) {
            actor->step = 4;
        }
        break;
    case 4:
        actor->action = 1;
        actor->step = 6;
        actor->angle = (actor->angle + 0x800) & 0xFFF;
        break;
    case 5:
        work->timer--;
        actor->angle = (work->timer * work->from + (work->span - work->timer) * work->to) / work->span;
        if (work->timer == 0) {
            actor->angle = work->to & 0xFFF;
            actor->speed = 0x200;
            actor->step = 6;
        }
        break;
    case 6:
        MOVE_8010CDB0(actor, actor->speed, 0, 0);
        if (actor->x < -0x200) {
            if (actor->x > -0x800) {
                actor->action = 8;
                actor->step = 7;
            }
        } else if (actor->x < 0x400) {
            actor->action = 8;
            actor->step = 7;
        }
        break;
    case 7:
        MOVE_8010CDB0(actor, actor->speed, 0, 0);
        if (actor->animEnd == -1) {
            actor->action = 9;
            actor->step = 8;
        }
        break;
    case 8:
        MOVE_8010CDB0(actor, actor->speed, 0, 0);
        if (actor->animEnd == -1) {
            actor->action = 0xA;
            actor->step = 9;
            actor->rise = 0;
        }
        break;
    case 9:
        actor->rise += 0x40;
        MOVE_8010CDB0(actor, actor->speed, actor->rise, 0);
        if (actor->y >= -1) {
            actor->x = -0x200;
            actor->y = -1;
            actor->action = 0xB;
            actor->step = 0xA;
            actor->rise = 0;
            actor->climb = 0;
            actor->fixedX = actor->x << 16;
            actor->fixedY = actor->y << 16;
        }
        break;
    case 10:
        actor->speed -= 0x20;
        MOVE_8010CDB0(actor, actor->speed, 0, 0);
        if (actor->speed == 0) {
            actor->action = 0;
            work->flags |= 1;
        }
        break;
    }
#undef MOVE_8010CDB0
#undef actor
}

/* Action 3, jump up: crouches, leaps forward and up with a sound, lands and moves on a little, then
   resets the sight probe and asks for the next action. */
void Actor4B_act_jump_up(void *arg) {
    typedef struct {
        u8 pad0[0x4];
        u16 flags;
        u8 pad6[0x8 - 0x6];
        s16 timer;
        u8 padA[0x28 - 0xA];
        u8 effect[4];
    } State_8010D1E4;
    typedef struct {
        u8 pad0[0xB];
        u8 step;
        u8 padC[0x14 - 0xC];
        s16 pos[4];
        u8 pad1C[0x44 - 0x1C];
        s16 forward, rise;
        u8 pad48[0xA7 - 0x48];
        s8 animCode;
        u8 padA8[0xAC - 0xA8];
        u8 action;
        u8 padAD[0x328 - 0xAD];
        State_8010D1E4 state;
    } Actor_8010D1E4;
    void Sight_probe_reset();
    Actor_8010D1E4 *actor = arg;
    State_8010D1E4 *state = &actor->state;

    switch (actor->step) {
    case 0:
        actor->action = 0xC;
        actor->step = 1;
        break;
    case 1:
        if (actor->animCode == -1) {
            actor->forward = 0x200;
            actor->rise = -0x400;
            state->timer = 0x10;
            actor->action = 0xD;
            actor->step = 2;
            Sound_call2(0x194, actor->pos);
        }
        break;
    case 2:
        state->timer--;
        Obj_move_by_heading(actor, actor->forward, actor->rise, 0);
        actor->rise += 0x40;
        if (state->timer == 0) {
            actor->action = 0xE;
            actor->step = 3;
        }
        break;
    case 3:
        actor->rise = 0;
        Obj_move_by_heading(actor, actor->forward, 0, 0);
        if (actor->animCode == -1) {
            actor->forward = 0x180;
            actor->rise = 0;
            actor->action = 0xF;
            actor->step = 4;
        }
        break;
    case 4:
        Obj_move_by_heading(actor, actor->forward, 0, 0);
        if (actor->animCode == -1) {
            Sight_probe_reset(state->effect);
            actor->action = 1;
            state->flags |= 1;
        }
        break;
    }
}

typedef struct {
    s16 x, y, z, pad;
} Vec_8010D374;

typedef struct {
    s32 x, y, z, pad;
} Fixed_8010D374;

typedef struct {
    u8 pad00[4];
    u16 flags;          /* 0x04 */
    u16 random;         /* 0x06 */
    s16 timer;          /* 0x08 */
    s16 duration;       /* 0x0A */
    u8 pad0C[0x2C];
    s16 fromHeading;    /* 0x38 */
    s16 toHeading;      /* 0x3A */
    u8 pad3C[2];
    s16 count;          /* 0x3E */
    Vec_8010D374 from;  /* 0x40 */
    Vec_8010D374 to;    /* 0x48 */
} Work_8010D374;

typedef struct {
    u8 pad00[0xB];
    u8 step;            /* 0x0B */
    u8 pad0C[8];
    Vec_8010D374 pos;   /* 0x14 */
    Fixed_8010D374 fixed;   /* 0x1C */
    u8 pad2C[0x1A];
    s16 rise;           /* 0x46 */
    u8 pad48[0xC];
    Vec_8010D374 rot;   /* 0x54 */
    u8 pad5C[0x4B];
    s8 seqCode;         /* 0xA7 */
    u8 padA8[4];
    u8 action;          /* 0xAC */
    u8 padAD[0x27B];
    Work_8010D374 work; /* 0x328 */
} Actor_8010D374;

/* Action 4, a jump of 30 frames. If the player was seen and fewer than three attacks were made, it
   turns to the player on the way and keeps its x; else it turns along x and lands at x -0x200. */
void Actor4B_act_jump_turn(Actor_8010D374 *actor) {
    Work_8010D374 *work = &actor->work;
    Actor_8010D374 *player = (Actor_8010D374 *)&Player_work;
    s16 heading;

    switch (actor->step) {
    case 0:
        work->to = actor->pos;
        work->from = work->to;
        work->fromHeading = actor->rot.y;
        if ((work->flags & 0x80) && work->count < 3) {
            work->toHeading = Vec_heading(&work->to, &player->pos);
        } else {
            heading = 0xC00;
            if (work->random & 1) {
                heading = 0x400;
            }
            work->toHeading = heading;
            work->to.x = -0x200;
        }
        if (work->toHeading - work->fromHeading >= 0x800) {
            work->fromHeading += 0x1000;
        } else if (work->fromHeading - work->toHeading >= 0x800) {
            work->toHeading += 0x1000;
        }
        work->timer = work->duration = 0x1E;
        actor->action = 0x10;
        actor->step = 1;
        break;
    case 1:
        if (actor->seqCode == -1) {
            actor->action = 0x11;
            actor->rise = -0x400;
            actor->step = 2;
            Sound_call2(0x194, &actor->pos);
        }
        break;
    case 2:
        if (actor->rise >= 0) {
            actor->action = 0x12;
        }
        work->timer--;
        Obj_move_by_heading(actor, 0, actor->rise += 0x40, 0);
        actor->pos.x = (work->timer * work->from.x + (work->duration - work->timer) * work->to.x) / work->duration;
        actor->rot.y = (work->timer * work->fromHeading + (work->duration - work->timer) * work->toHeading) / work->duration;
        if (work->timer == 0) {
            actor->pos = work->to;
            actor->action = 0x13;
            actor->step = 3;
            actor->fixed.x = actor->pos.x << 16;
            actor->fixed.y = actor->pos.y << 16;
            actor->fixed.z = actor->pos.z << 16;
            actor->rot.y = work->toHeading & 0xFFF;
        }
        break;
    case 3:
        if (actor->seqCode == -1) {
            work->flags |= 1;
        }
        break;
    }
}

s32 Actor4B_shot_spawn(ACTOR4B_WORK *);
s32 Actor4B_turn_to_player(ACTOR4B_WORK *, s32, s32);

/* Action 5, shoot: raises into the pose, then for 60 frames turns toward the player and fires every
   16th frame (three shots), lowers again and asks for the next action. */
void Actor4B_act_shoot(ACTOR4B_WORK *actor) {
    u16 timer;
    u8 step;

    step = actor->attack_stage;
    switch (step) {                              /* irregular */
    case 0:
        actor->anim_no = 5;
        actor->attack_stage = 1U;
        return;
    case 1:
        if (actor->anim_end == -1) {
            actor->state.action_timer = 0x3CU;
            actor->anim_no = 6;
            actor->attack_stage = 2U;
            return;
        }
        return;
    case 2:
        Actor4B_turn_to_player(actor, 2, 0x10);
        if (!(actor->state.action_timer & 0xF)) {
            Actor4B_shot_spawn(actor);
        }
        timer = actor->state.action_timer - 1;
        actor->state.action_timer = timer;
        if ((timer << 0x10) == 0) {
            actor->anim_no = 7;
            actor->attack_stage = 3U;
            return;
        }
        break;
    case 3:
        if (actor->anim_end == -1) {
            actor->state.work_flags = (u16) (actor->state.work_flags | 1);
        }
        break;
    }
}

/* Action 6, attack: plays animation 3 once and asks for the next action. While it runs, the hit
   sphere moves to joint 8 with the second attack of the kind's table. */
void Actor4B_act_attack(ACTOR4B_WORK *actor) {
    u8 step;

    step = actor->attack_stage;
    switch (step) {                              /* irregular */
    case 0:
        actor->anim_no = 3;
        actor->attack_stage = 1U;
        return;
    case 1:
        if (actor->anim_end == -1) {
            actor->state.work_flags = (u16) (actor->state.work_flags | 1);
        }
        return;
    }
}

/* Action 7, hurt: plays animation 4 once and asks for the next action. Picked when damage taken
   while attacking reaches the limit. */
void Actor4B_act_hurt(ACTOR4B_WORK *actor) {
    u8 step;

    step = actor->attack_stage;
    switch (step) {                              /* irregular */
    case 0:
        actor->anim_no = 4;
        actor->attack_stage = 1U;
        return;
    case 1:
        if (actor->anim_end == -1) {
            actor->state.work_flags = (u16) (actor->state.work_flags | 1);
        }
        return;
    }
}

/* Spawns a child effect at the given position. */
void Actor4B_effect_spawn(u16 *pos) {
    EFFECT80_WORK *child = Effect_alloc();

    if (child != 0) {
        child->flags = 5;
        child->kind = 0x80;
        child->variant = 0x42;
        child->pos_x = pos[0];
        child->pos_y = pos[1];
        child->pos_z = pos[2];
    }
}

/* Takes a shot slot for a kind 0x28 shot at joint 1 with the actor's pitch and heading, and plays
   sound 0x193 even when no slot was free. */
s32 Actor4B_shot_spawn(ACTOR4B_WORK *actor) {
    SHOT28_WORK *effect;

    effect = (u8 *)Shot_alloc();
    if (effect) {
        effect->flags = 5;
        effect->kind = 0x28;
        effect->variant = 0;
        *(PairPos *)&effect->x = *(PairPos *)&actor->muzzle_x;
        effect->aim_pitch = (u16)actor->pitch;
        effect->aim_heading = (u16)actor->heading;
    }
    return Sound_call2(0x193, &actor->x);
}

/* Spawns an effect of kind 0x17 on one of two lines: x 0 when side has the value 2 in it, else x
   -0x400. y is 0x80 above the actor. The lowest bit of side picks which of two sounds plays. */
void Actor4B_effect17_spawn(actor, side)
    u8 *actor;
    u8 side;
{
    u8 *effect = (u8 *)Effect_alloc();
    u8 *pos;

    if (effect) {
        effect[0] = 5;
        effect[2] = 0x17;
        effect[3] = 0;
        effect[0xC] = side;
        /* The pointer goes through a second variable on both arms. The
           compiler then places the copy of `side` after the call, as the
           original does. The loop that runs once keeps `actor` in s0. */
        if (side & 2) {
            ((EFFECT80_WORK *)effect)->pos_x = 0;
            pos = effect;
        } else {
            ((EFFECT80_WORK *)effect)->pos_x = -0x400;
            pos = effect;
        }
        effect = pos;
        ((EFFECT80_WORK *)effect)->pos_y = *(u16 *)&((ACTOR4B_WORK *)actor)->y - 0x80;
        do {
            ((EFFECT80_WORK *)effect)->pos_z = *(u16 *)&((ACTOR4B_WORK *)actor)->z;
        } while (0);
    }
    Sound_call2(!(side & 1) ? 0x192 : 0x195, actor + 0x14);
}
extern PairPos Player_aim_point;
extern PairPos Player_body_pos;
s32 Obj_aim_bearing_flags();

/* Turns the heading toward the player by speed unless the player is already ahead within the angle
   that shift gives (tangent 2^(shift - 9)). Returns the bearing flags. */
s32 Actor4B_turn_to_player(ACTOR4B_WORK *actor, s32 shift, s32 speed) {
    s16 local[8];
    PairPos shifts;
    s32 hit;

    Player_aim_point = Player_body_pos;
    *(PairPos *)&actor->aim_origin_x = *(PairPos *)&actor->body_x;
    shifts.x = shift;
    shifts.y = 9;
    shifts.z = 4;
    hit = Obj_aim_bearing_flags(actor, &Player_work, &shifts, local);
    if (!(hit & 2)) {
        if (hit & 1) {
            actor->heading -= speed;
        } else {
            actor->heading += speed;
        }
        actor->heading &= 0xFFF;
    }
    return hit;
}

typedef struct {
    u8 pad0[4];
    u16 flags, roll;
    u8 pad8[0x3E - 8];
    s16 tries;
} ChooseWork_8010DB28;

typedef struct {
    u8 pad0[9];
    u8 step;
    u8 padA[0x80 - 0xA];
    u32 distance;
    u8 pad84[0x328 - 0x84];
    ChooseWork_8010DB28 work;
} ChooseActor_8010DB28;

/* Picks the next action from the present one. After a stagger (flag 0x200): action 7. After the wait it
   shoots (5) or strikes (6) when the player was seen straight ahead, else it jumps (4). After the jump
   it attacks when the player had been seen, up to three attacks in a row; else it jumps back up (3),
   wanders (1), jumps down (2) and jumps again (4). */
void Actor4B_act_pick(void *arg) {
    ChooseActor_8010DB28 *actor = arg;
    ChooseWork_8010DB28 *work = &actor->work;

    if (work->flags & 0x200) {
        work->flags &= ~0x200;
        actor->step = 7;
    } else {
        switch (actor->step) {
        case 0:
            {
                u16 flags = work->flags;

                work->flags = flags & ~4;
                if ((flags & 0x100) && work->tries < 3) {
                    work->flags |= 4;
                    if (actor->distance > 0x40000) {
                        actor->step = 5;
                    } else if ((work->roll & 0xF) < 0xD) {
                        actor->step = 6;
                    } else {
                        actor->step = 5;
                    }
                } else {
                    actor->step = 4;
                }
                work->flags &= ~0x100;
            }
            break;
        case 1:
            actor->step = 2;
            break;
        case 2:
            work->flags |= 0x80;
            actor->step = 4;
            break;
        case 3:
            actor->step = 1;
            break;
        case 4:
            if (work->flags & 0x80) {
                if (work->tries < 3) {
                    work->flags |= 4;
                    if (actor->distance > 0x40000) {
                        actor->step = 5;
                    } else if ((work->roll & 0xF) < 0xD) {
                        actor->step = 6;
                    } else {
                        actor->step = 5;
                    }
                } else {
                    work->tries = 0;
                    actor->step = 3;
                }
            } else {
                work->tries = 0;
                actor->step = 3;
            }
            work->flags &= ~0x80;
            break;
        case 5:
        case 6:
            work->tries++;
        case 7:
            actor->step = 0;
            break;
        }
    }
}

s32 Map_ground_height_box_get();

/* 1 when the floor 0x100 ahead (in z) differs from the floor here, or x is outside the two ranges
   -0x1100 to -0x500 and 0x100 to 0xD00. */
s32 Actor4B_edge_check(OBJ_WORK *actor) {
    PairPos ahead;
    s32 blocked = 0;
    s16 floorAhead;
    s16 x;

    ahead = *(PairPos *)&actor->x;
    if ((u32)((u16)actor->heading - 0x400) >= 0x800) {
        ahead.z -= 0x100;
    } else {
        ahead.z += 0x100;
    }
    floorAhead = Map_ground_height_box_get(&ahead, 0, 0, actor->id);
    if (floorAhead != (s16)Map_ground_height_box_get(&actor->x, 0, 0, actor->id)) {
        blocked = 1;
    }
    x = actor->x;
    if (x < -0x200) {
        if ((u16)(x + 0x1100) >= 0xC01) {
            blocked = 1;
        }
    } else if ((u16)(x - 0x100) >= 0xC01) {
        blocked = 1;
    }
    return blocked;
}

void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

/* Adds this frame's hit sphere (radius 0x80): normally at joint 0 with the first attack of the
   kind's table, in step 1 of action 6 at joint 8 with the second. Returns 1. */
s32 Actor4B_hit_add(ACTOR4B_WORK *actor) {
    typedef struct { u8 b[8]; } Vec8;

    if ((*(u32 *)&actor->mode & 0xFF00FF00) == 0x01000600) {
        actor->state.attack_power = Actor_param_tbl[actor->kind][0xB];
        *(Vec8 *)&actor->state.hit_sphere_x = *(Vec8 *)&actor->attack_joint_x;
        Hit_sphere_add(&actor->state.hit_sphere_x, 0x80, 0, 0x8000, actor->id, (s32 *)(&actor->state.hit_word),
                      actor->state.attack_power | 0x05880000, 0x800000, 0);
    } else {
        actor->state.attack_power = Actor_param_tbl[actor->kind][0xA];
        *(Vec8 *)&actor->state.hit_sphere_x = *(Vec8 *)&actor->body_x;
        Hit_sphere_add(&actor->state.hit_sphere_x, 0x80, 0, 0x8000, actor->id, (s32 *)(&actor->state.hit_word),
                      actor->state.attack_power | 0x04880000, 0x800000, 0);
    }
    return 1;
}

/* Takes the damage of a hit from the hit word. Life ends (blast and mode 2) only with x from -0x400
   to 0; elsewhere it stays at 1. While flag 4 is set the damage also adds up, and at 4 times the table's
   limit the actor staggers. */
s32 Actor4B_damage_take(s32 actorAddr) {
    ACTOR4B_WORK *actor = (u8 *)actorAddr;
    ACTOR4B_STATE *work = &actor->state;
    s32 hit = actor->state.hit_word;
    s32 damage = hit & 0xFFFFFF;

    actor->life_before = (u16)actor->life;
    if (damage != 0 && (hit & 0x18000000)) {
        actor->color = 0x7FFF;
        actor->life -= damage;
        Sound_call2(0xA0, &actor->x);
    }
    damage = actor->life_before - actor->life;
    if (damage != 0) {
        if (actor->life <= 0) {
            if ((u16)((u16)actor->x + 0x400) < 0x401) {
                Actor4B_effect_spawn(&actor->x);
                actor->mode = 2;
                actor->act = 0;
                *(u16 *)&actor->step = 0;
                return 1;
            }
            actor->life = 1;
        }
        if (work->work_flags & 4) {
            work->damage_pile += damage;
            if (work->damage_pile >= Actor_param_tbl[actor->kind][9] * 4) {
                work->damage_pile = 0;
                work->work_flags |= 0x201;
            }
        }
    }
    return 1;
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

extern s32 Stage_face_first_script_tbl[];
extern s32 Stage_face_second_script_tbl[];

/* Starts face script pair N: rewinds both tracks and points them at entry N of the two script
 * tables. The first argument is not used. */
void Big_actor05_r6_face_start(s32 unused, ChannelPair *face, s32 script_no) {
    face->first.timer = 0;
    face->first.step = 0;
    face->second.timer = 0;
    face->second.step = 0;
    face->second.current = -1;
    face->first.current = -1;
    face->firstScript = Stage_face_first_script_tbl[script_no];
    face->secondScript = Stage_face_second_script_tbl[script_no];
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

#include "stage_st14_pose.h"
extern void (*Big_actor15_act_tbl[])(u8 *);
void Obj_pose_unpack(void *);
void Obj_model_build_yaw(void *);

/* Runs the action picked by byte 9 (no mode table), saves the last position and angles, and steps
   the animation; while byte 0xD is not 0 it only rebuilds the present pose. */
void Big_actor15_main(OBJ_WORK *actor) {
    Big_actor15_act_tbl[actor->act](actor);
    *(St14Vec *)&actor->prev_x = *(St14Vec *)&actor->x;
    *(St14Fix *)&actor->prev_x_fixed = *(St14Fix *)&actor->x_fixed;
    *(St14Vec *)&actor->prev_pitch = *(St14Vec *)&actor->pitch;
    if ((s8)actor->xD == 0) {
        Obj_anim_step((void *)actor);
    } else {
        Obj_pose_unpack(actor);
        Obj_model_build_yaw(actor);
    }
}

/* Action 0: once, sets the model, scale, colour, heading 0x800 and animation 0, and sets bytes 0xD
   and 0xE so that the pose is held. */
void Big_actor15_act_init(OBJ_WORK *actor) {
    typedef struct {
        u8 pad0[0xA];
        u8 state;
        u8 padB[2];
        u8 countD;
        u8 countE;
    } Part;
    Part *part = (Part *)actor;

    if (part->state == 0) {
        actor->flags |= 2;
        Obj_model_set(actor, (s32)(&actor->variant));
        *(s32 *)&actor->scale_x = 0x02000200;
        *(s32 *)&actor->scale_z = 0x200;
        actor->color = 0x4210;
        actor->heading = 0x800;
        Obj_anim_set(actor, 0, 0);
        part->countD++;
        part->countE++;
        part->state++;
    }
}

/* Action 1: rises 6 a frame while byte 0xE is 0. */
void Big_actor15_act_rise(OBJ_WORK *actor) {
    if ((s8)actor->xE == 0) {
        actor->y -= 6;
    }
}

/* Action 2: plays animation 1 and holds the pose once animation frame 0x56 is reached. */
void Big_actor15_act_anim(BIG_ACTOR15_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 1, 0);
        actor->xD = 0U;
        actor->step++;
    }
    if (actor->anim_frame == 0x56) {
        actor->xD++;
    }
}

/* Action 3: sinks 3 a frame while byte 0xE is 0. */
void Big_actor15_act_sink(OBJ_WORK *actor) {
    if ((s8)actor->xE == 0) {
        actor->y += 3;
    }
}

/* Action 4: moves y and z a little each frame, by amounts that depend on the animation frame in
   byte 0xA4; both stop from frame 0x6F. */
void Big_actor15_act_drift(BIG_ACTOR15_WORK *actor) {
    u16 y;
    u16 z;
    u8 frame;
    u8 frame2;

    frame = actor->anim_frame;
    if (frame < 0x5EU) {
        y = (u16)actor->y + 5;
        goto block_4;
    }
    if (frame < 0x6FU) {
        y = (u16)actor->y - 1;
block_4:
        actor->y = y;
    }
    frame2 = actor->anim_frame;
    if (frame2 < 0x67U) {
        z = (u16)actor->z + 0xB;
        goto block_9;
    }
    if (frame2 < 0x6FU) {
        z = (u16)actor->z - 0x10;
block_9:
        actor->z = z;
    }
}

/* Entry: runs the mode routine. */
void Big_actor17_main(OBJ_WORK *obj) {
    Big_actor17_mode_tbl[obj->mode](obj);
}

extern u8 **Big_actor_param_tbl;
extern u8 Big_actor17_body_box[];
void Hud_alert_mark_hold(void);

/* Sets up the scale, body box, floor height, life (16 times the kind's table value), the home point at
   work + 4 that it jumps back to and the walk timer, and goes to mode 1. Also turns on the blinking
   mark on the life gauge (Hud_alert_mark_hold), which the death turns off. */
void Big_actor17_init(BIG_ACTOR17_WORK *actor) {
    BIG_ACTOR17_STATE *part;
    u32 i;
    s32 ground;
    s16 health;
    u8 hp;

    actor->scale_x = 0x200;
    actor->scale_y = 0x200;
    actor->scale_z = 0x200;
    actor->color = 0x4210;
    actor->pitch = 0;
    actor->heading = 0x800;
    actor->roll = 0;
    actor->speed_z = 0;
    actor->speed_y = 0;
    actor->speed_x = 0;
    actor->accel_z = 0;
    actor->accel_y = 0;
    actor->accel_x = 0;
    actor->flags |= 2;
    ground = Obj_ground_height_get(actor);
    actor->y_fixed = ground;
    actor->y = ground >> 16;
    Obj_model_set(actor, 0);
    part = &actor->state.map_flags;
    Hud_alert_mark_hold();
    actor->body_box = Big_actor17_body_box;
    hp = Big_actor_param_tbl[actor->kind][8];
    actor->life_before = 0;
    actor->airborne = 0;
    actor->state.map_flags = 0;
    actor->state.armoured = 0;
    actor->state.message_shown = 0;
    health = hp * 16;
    actor->life_max = health;
    actor->life = health;
    for (i = 0; i < 6; i++) {
        *(s32 *)((u8 *)part + i * 8 + 0x3C) = 0;
        *(s32 *)((u8 *)part + i * 8 + 0x40) = 0;
        *(s32 *)((u8 *)part + i * 4 + 0x6C) = 0;
    }
    part->step_timer = 0x72;
    part->home_x = -0x100;
    part->home_z = -0x1700;
    part->attack_cooldown = 0;
    part->home_y = -1;
    Obj_anim_set(actor, 0, 0);
    actor->mode = 1;
    actor->act = 0;
    actor->step = 0;
    actor->xB = 0;
}

void Big_actor17_damage_take(BIG_ACTOR17_WORK *actor);
void Big_actor17_hit_add(BIG_ACTOR17_WORK *actor);
void Big_actor17_map_step(UpdateActor *actor);
extern void (*Big_actor17_act_tbl[])();
extern u32 Big_actor17_dist_band_tbl[];

typedef struct {
    u8 pad0[4];
    s16 target[4];
    u8 padC[0x84 - 0xC];
    s32 distance;
    u8 pad88[4];
    u16 level;
} Work_8010EB70;

/* Each frame: saves the pose, takes damage, sets a distance band (how many table values the value at
   0x80 has passed) and the distance from home, runs the action, then animates, tests the map and adds the
   hit spheres. */
void Big_actor17_play(UpdateActor *actor) {
    Work_8010EB70 *work = (Work_8010EB70 *)((u8 *)actor + 0x4E0);
    u32 i;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    actor->color = 0x4210;
    actor->pad75[0] = actor->airborne;
    Big_actor17_damage_take((u8 *)actor);
    work->level = 0;
    for (i = 0; i < 6; i++) {
        if (((BIG_ACTOR17_WORK *)actor)->player_dist >= Big_actor17_dist_band_tbl[i]) {
            work->level++;
        }
    }
    work->distance = Vec_distance(&actor->pos, work->target);
    Big_actor17_act_tbl[actor->step](actor);
    if (actor->routine != 2) {
        if (actor->action != actor->prevAction) {
            Obj_anim_set(actor, actor->action, 0);
        } else {
            Obj_anim_step(actor);
        }
        Big_actor17_map_step(actor);
        Big_actor17_hit_add((u8 *)actor);
        if (actor->flags & 2) {
            Shadow_queue_obj(actor, 0x138, 0x200, 0);
        }
    }
}

/* Damage. Only a hit on sphere 0 alone costs life; when spheres 1 to 5 are hit too, or the flag at work
   + 0x90 is set, there is only a sound. At three quarters of life a message shows once. Enough damage
   in a short time asks for the flinch; life 0 asks for the death. */
void Big_actor17_damage_take(BIG_ACTOR17_WORK *actor) {
    BIG_ACTOR17_STATE *part = &actor->state;
    s32 i;
    s32 hit;

    typedef struct {
        u16 pad0;
        u16 frame;
    } Scratch;

    u16 frame = ((Scratch *)0x1F800000)->frame;

    actor->state.hurt_request = 0;
    if (!(frame & 3) && actor->life_before != 0) {
        actor->life_before -= 1;
    }
    hit = 0;
    for (i = 1; i < 6; i++) {
        hit |= *(s32 *)((u8 *)part + i * 8 + 0x3C) & 0xFFFFFF;
    }
    if (hit == 0) {
        hit = part->sphere_hit_word & 0xFFFFFF;
        if (hit == 0) {
            return;
        }
        if (part->armoured == 0) {
            goto apply;
        }
    }
    Sound_call2(0xA3, &actor->x);
    return;
apply:
    actor->life -= hit;
    actor->life_before += hit;
    Sound_call2(0xA0, &actor->x);
    actor->color = 0x7FFF;
    if (actor->life <= 0) {
        actor->life = 0;
        part->hurt_request = -1;
        return;
    }
    if (part->message_shown == 0 && actor->life_max / 4 * 3 >= actor->life) {
        MojiTaskExec2(0, 0xF);
        part->message_shown = 1;
    }
    if (actor->life_before >= Big_actor_param_tbl[actor->kind][9] * 16) {
        part->hurt_request = 1;
    }
}

extern s16 Big_actor17_hit_radius_5;
extern s8 Big_actor17_hit_joint_tbl[];
extern s16 Big_actor17_hit_radius_tbl[];

/* Adds the six hit spheres at joints listed in a table, each with its own radius, hit word and
   attack. Sphere 5 is larger while its attack is set. */
void Big_actor17_hit_add(BIG_ACTOR17_WORK *actor) {
    typedef struct { u8 b[8]; } Vec8;
    BIG_ACTOR17_STATE *part = &actor->state;
    u32 i;

    if (actor->state.sphere_attack[5] == 0) {
        Big_actor17_hit_radius_5 = 0x48;
    } else {
        Big_actor17_hit_radius_5 = 0xC0;
    }
    for (i = 0; i < 6; i++) {
        *(s32 *)((u8 *)part + i * 8 + 0x3C) = 0;
        *(Vec8 *)((u8 *)part + i * 8 + 0xC) = *(Vec8 *)((u8 *)actor + Big_actor17_hit_joint_tbl[i] * 8 + 0x180);
        if (i == 0) {
            Hit_sphere_add((u8 *)part + 0xC, Big_actor17_hit_radius_tbl[0], 0, 0x8000, actor->id, (s32 *)(&part->sphere_hit_word),
                          part->sphere_attack[0] | 0x04080000, 0, 0);
        } else {
            Hit_sphere_add((u8 *)part + (i * 8 + 0xC), Big_actor17_hit_radius_tbl[i], 0, 0x8000, actor->id, (s32 *)((u8 *)part + (i * 8 + 0x3C)),
                          *(s32 *)((u8 *)part + i * 4 + 0x6C) | 0x04080000, 0, 0x80);
        }
    }
}

/* Collides with the map and notes a wall (bit 1 of the word at work + 0). On the ground a change of
   floor height takes the move back and sets bit 4, unless the actor was in the air last frame. */
void Big_actor17_map_step(UpdateActor *actor) {
    BIG_ACTOR17_STATE *work = (BIG_ACTOR17_STATE *)((u8 *)actor + 0x4E0);
    s32 y;

    ((BIG_ACTOR17_WORK *)actor)->state.map_flags = 0;
    if (Obj_map_collide(actor) & 0xF00) {
        ((BIG_ACTOR17_WORK *)actor)->state.map_flags |= 1;
    }
    if ((s8)actor->airborne == 0) {
        y = Obj_ground_height_get((u8 *)actor);
        if (y != actor->prevPos.y) {
            if ((s8)actor->pad75[0] == 0) {
                actor->pos = actor->prevPos;
                actor->fixed = actor->prevFixed;
                ((BIG_ACTOR17_WORK *)actor)->state.map_flags |= 4;
            }
        } else {
            actor->pos.y = y;
            actor->prevFixed.y = y << 16;
        }
        work->map_flags |= 2;
    }
}

void Big_actor17_walk_set();

/* Action 0: only starts the walk. */
void Big_actor17_act_start(void) {
    Big_actor17_walk_set();
}

void Swing_Camera2(s32, s32, s32, void *);
s32 Big_actor17_hurt_try(BIG_ACTOR17_WORK *);

/* Action 1, walk toward the player with heavy steps that jolt the camera. Jumps home when 0x600 or
   more from it, strikes when the player is close and the cooldown has run out, and charges when the walk
   timer ends. */
void Big_actor17_act_walk(BIG_ACTOR17_WORK *actor) {
    BIG_ACTOR17_STATE *part = &actor->state;
    u8 *player = (u8 *)&Player_work;
    s32 footfall;

    if (Big_actor17_hurt_try(actor) != 0) {
        return;
    }
    actor->heading = ((u16)actor->heading +
        Vec_turn_step((s32)(&actor->x), (s32)(player + 0x14), actor->heading, 0x10)) & 0xFFF;
    if ((u32)actor->state.home_distance >= 0x600) {
        Big_actor17_jump_home_set(actor);
        return;
    }
    if (actor->state.attack_cooldown == 0) {
        if (actor->player_dist <= 90000) {
            Big_actor17_attack_set(actor);
            return;
        }
    } else {
        actor->state.attack_cooldown -= 1;
    }
    if (part->step_timer != 0) {
        part->step_timer -= 1;
    } else if (actor->life != 0) {
        Big_actor17_charge_set(actor);
        return;
    } else {
        part->step_timer = 0x72;
    }
    footfall = actor->anim_frame == 0xC;
    if (actor->anim_frame == 0x2A) {
        footfall = 1;
    }
    if (footfall) {
        Swing_Camera2(0x1E, 0x64, 0xFA0, &actor->x);
        Sound_call2(0x198, &actor->x);
    }
    Obj_move_by_heading(actor, actor->speed_x, actor->speed_y, actor->speed_z);
}

/* Action 2, charge: at set animation frames it gets speed (faster in a farther distance band) and
   an attack on spheres 0 and 1, and rushes while steering at the player. Stops at frame 0x28 or when a hit
   word has 0x02000000; walks again when the animation ends. */
void Big_actor17_act_charge(BIG_ACTOR17_WORK *actor) {
    BIG_ACTOR17_STATE *part = &actor->state;
    u8 *player = (u8 *)&Player_work;
    s32 i;
    s32 blocked;
    s32 turn;
    typedef struct {
        s16 speed;
    } Motion;

    if (actor->anim_end != 0) {
        Big_actor17_walk_set(actor);
        return;
    }
    if (actor->anim_frame == 0x12) {
        actor->speed_x = 0x400;
    }
    if (actor->anim_frame == 0x15) {
        Sound_call2(0x19C, &actor->x);
        ((Motion *)(&actor->speed_x))->speed = (actor->state.distance_band + 1) * 320;
        actor->state.sphere_attack[0] = Big_actor_param_tbl[actor->kind][0xA] | 0x01000000;
        actor->state.sphere_attack[1] = Big_actor_param_tbl[actor->kind][0xA] | 0x01000000;
    }
    if (actor->anim_frame == 0x20) {
        Sound_call2(0x19D, &actor->x);
        Swing_Camera2(0x1E, 0x64, 0x1388, &actor->x);
    }
    blocked = 0;
    for (i = 0; i < 6; i++) {
        blocked |= *(s32 *)((u8 *)part + i * 8 + 0x3C) & 0x02000000;
    }
    if (actor->anim_frame == 0x28 || blocked != 0) {
        actor->speed_x = 0;
        part->sphere_attack[0] = 0;
        part->sphere_attack[1] = 0;
    }
    if (actor->speed_x != 0) {
        turn = Vec_turn_step((s32)(&actor->x), (s32)(player + 0x14), actor->heading, 0x30);
        actor->heading = ((u16)actor->heading + turn) & 0xFFF;
        Obj_move_by_heading(actor, actor->speed_x, actor->speed_y, actor->speed_z);
    }
}

/* Action 3, attack from the spot: turns 8 a frame, from animation frame 0xD gives sphere 5 its
   attack, and walks again when the animation ends. */
void Big_actor17_act_attack(BIG_ACTOR17_WORK *actor) {
    if (Big_actor17_hurt_try(actor) == 0) {
        actor->heading = ((u16)actor->heading + 8) & 0xFFF;
        if (actor->anim_frame == 0xD) {
            Sound_call2(0x199, &actor->x);
            actor->state.sphere_attack[5] = Big_actor_param_tbl[actor->kind][0xB] | 0x01000000;
        }
        if (actor->anim_end != 0) {
            actor->state.sphere_attack[5] = 0;
            Big_actor17_walk_set(actor);
        }
    }
}

void Big_actor17_walk_set();

/* Action 4, hurt: walks again when the animation ends. */
void Big_actor17_act_hurt(OBJ_WORK *actor) {
    if (actor->anim_end != 0) {
        Big_actor17_walk_set();
    }
}

void Hud_alert_mark_off(void);
void Hud_bar_free(void *);

/* Action 5, die: when the animation ends, makes a blast, drops the pickups, turns off the mark on the
   life gauge, frees the life bar that belongs to the actor and goes to mode 2. */
void Big_actor17_act_die(BIG_ACTOR17_WORK *actor) {
    typedef struct { u8 b[8]; } Vec8;
    EFFECT80_WORK *effect;

    if (actor->anim_end != 0) {
        effect = (u8 *)Effect_alloc();
        if (effect != 0) {
            effect->flags = 5;
            effect->kind = 0x80;
            effect->variant = 0;
            *(Vec8 *)&effect->pos_x = *(Vec8 *)&actor->x;
            effect->blast_row = 2;
        }
        Obj_drops_spawn(actor, &actor->x);
        Hud_alert_mark_off();
        Hud_bar_free(actor);
        actor->mode = 2;
        actor->act = 0;
        actor->step = 0;
        actor->flags &= 0xFD;
    }
}

/* Action 6: jumps back to the home point. Runs the step routine picked by byte 0xA. */
void Big_actor17_act_jump_home(OBJ_WORK *work) {
    Big_actor17_act_jump_home_step_tbl[work->step](work);
}

/* Jump home, step 0: turns toward home and, when the animation ends, takes off with a sound. */
void Big_actor17_act_jump_home_takeoff(OBJ_WORK *actor) {
    typedef struct {
        u8 pad0[0xA];
        u8 step;
        u8 padB[0x44 - 0xB];
        s16 speed;
        s16 rise;
        u8 pad48[0x4E - 0x48];
        s16 gravity;
        u8 pad50[0x74 - 0x50];
        s8 airborne;
        u8 pad75[0xA7 - 0x75];
        s8 animDone;
        u8 padA8[0xAC - 0xA8];
        s8 motion;
    } Jumper;
    Jumper *jumper = (Jumper *)actor;

    Big_actor17_turn_home(actor);
    if (jumper->animDone != 0) {
        jumper->motion = 7;
        jumper->speed = 0x300;
        jumper->rise = -0x480;
        jumper->gravity = 0x48;
        jumper->airborne = 1;
        Sound_call2(0x19A, &actor->x);
        jumper->step++;
    }
}

s32 Big_actor17_turn_home();

/* Jump home, step 1: flies under gravity, turning toward home, until the animation ends. */
void Big_actor17_act_jump_home_rise(OBJ_WORK *actor) {
    Big_actor17_turn_home();
    Obj_move_by_heading(actor, (s32) actor->speed_x, (s32) actor->speed_y, (s32) actor->speed_z);
    actor->speed_y = (s16) ((u16) actor->speed_y + (u16)actor->accel_y);
    if (actor->anim_end != 0) {
        actor->anim_no = 8;
        actor->step++;
    }
}

/* Jump home, step 2: flies on until it is on the ground, then lands with a sound and a blast effect,
   keeps the effect's address and sets three camera jolts. */
void Big_actor17_act_jump_home_land(BIG_ACTOR17_WORK *actor) {
    typedef struct { u8 b[8]; } Vec8;
    EFFECT80_WORK *effect;

    Big_actor17_turn_home(actor);
    if (actor->airborne == 0) {
        actor->anim_no = 9;
        actor->state.landing_effect = 0;
        actor->state.step_timer = 0;
        actor->state.attack_cooldown = 3;
        Sound_call2(0x19B, &actor->x);
        effect = (u8 *)Effect_alloc();
        if (effect != 0) {
            effect->flags = 5;
            effect->kind = 0x80;
            effect->variant = 6;
            *(Vec8 *)&effect->pos_x = *(Vec8 *)&actor->x;
            effect->sound_on = 0;
            effect->blast_row = 0;
            effect->blast_attacks = 0;
            effect->xF = 1;
            actor->state.landing_effect = effect;
        }
        actor->step++;
    } else {
        Obj_move_by_heading(actor, actor->speed_x, actor->speed_y, actor->speed_z);
        actor->speed_y += (u16)actor->accel_y;
    }
}

extern s16 Big_actor17_shake_power_tbl[];
extern u16 Big_actor17_shake_wait_tbl[];

/* Jump home, step 3: makes the camera jolts at timed gaps; walks again once the landing effect is
   gone and the animation has ended. */
void Big_actor17_act_jump_home_shake(BIG_ACTOR17_WORK *actor) {
    BIG_ACTOR17_STATE *part = &actor->state;
    typedef struct {
        u16 shakes;
    } Jolts;
    Jolts *count = (Jolts *)(&actor->state.attack_cooldown);

    if (actor->state.step_timer == 0) {
        if (count->shakes != 0) {
            count->shakes--;
            Swing_Camera2(0x1E, 0x64, Big_actor17_shake_power_tbl[count->shakes], &actor->x);
        }
        actor->state.step_timer = Big_actor17_shake_wait_tbl[count->shakes];
    } else {
        actor->state.step_timer -= 1;
    }
    if (*(s8 *)part->landing_effect == 0 && actor->anim_end != 0) {
        Big_actor17_walk_set(actor);
    }
}

/* Starts the walk: action 1, animation 1, speed 0x68, walk timer 0x72, and hits on sphere 0 count
   again. */
void Big_actor17_walk_set(BIG_ACTOR17_WORK *actor) {
    actor->anim_no = 1;
    actor->speed_x = 0x68;
    actor->speed_y = 0;
    actor->accel_y = 0;
    actor->state.step_timer = 0x72;
    actor->state.armoured = 0;
    actor->act = 1;
    actor->step = 0;
}

/* Starts the charge: action 2, animation 2, speeds cleared. */
void Big_actor17_charge_set(OBJ_WORK *actor) {
    actor->anim_no = 2;
    actor->speed_z = 0;
    actor->speed_y = 0;
    actor->speed_x = 0;
    actor->accel_z = 0;
    actor->accel_y = 0;
    actor->accel_x = 0;
    actor->act = 2;
    actor->step = 0;
}

/* Starts the attack from the spot: action 3, animation 3, and a cooldown of 0x39 frames. */
void Big_actor17_attack_set(BIG_ACTOR17_WORK *actor) {
    actor->anim_no = 3;
    actor->state.attack_cooldown = 0x39;
    actor->act = 3;
    actor->step = 0;
}

/* Starts the jump home: action 6, animation 6, speeds cleared; hits on sphere 0 do not count. */
void Big_actor17_jump_home_set(BIG_ACTOR17_WORK *actor) {
    actor->anim_no = 6;
    actor->state.armoured = 1;
    actor->speed_z = 0;
    actor->speed_y = 0;
    actor->speed_x = 0;
    actor->accel_z = 0;
    actor->accel_y = 0;
    actor->accel_x = 0;
    actor->act = 6;
    actor->step = 0;
}

/* If the damage routine asked for it, clears the attacks, stops hits counting and starts the flinch
   (action 4), or the death (action 5) when the request is negative. Returns 1 if it did. */
s32 Big_actor17_hurt_try(BIG_ACTOR17_WORK *actor) {
    BIG_ACTOR17_STATE *part = &actor->state;
    u32 i;

    if (actor->state.hurt_request == 0) {
        return 0;
    }
    actor->life_before = 0;
    for (i = 0; i < 6; i++) {
        *(s32 *)((u8 *)part + i * 4 + 0x6C) = 0;
    }
    part->armoured = 1;
    if (part->hurt_request > 0) {
        actor->anim_no = 5;
        actor->act = 4;
    } else {
        actor->anim_no = 4;
        actor->act = 5;
    }
    actor->step = 0;
    return 1;
}

s32 Vec_turn_step(s32, s32, s16, s32);

/* Turns the heading toward the home point, up to 0x80 a frame; returns the step taken. */
s32 Big_actor17_turn_home(BIG_ACTOR17_WORK *actor) {
    s32 turn;

    turn = Vec_turn_step(&actor->x, &actor->state.home_x, actor->heading, 0x80);
    actor->heading = (s16) (((u16) actor->heading + turn) & 0xFFF);
    return turn;
}

void Sce_flag_on(s32);
void Sound_call(s32, s32, s32);
void Sound_fade_request(s32);
void Big_actor_free(void *);
extern u8 Sound_fade_bits;

/* Mode 2, after death: starts a sound fade, waits for it to end, then sets story flag 0x50, plays
   a sound and frees the actor. */
void Big_actor17_free(OBJ_WORK *actor) {
    if (actor->act == 0) {
        if (Sound_fade_bits == 0) {
            Sound_fade_request(0x10);
            actor->act++;
        }
    } else if (Sound_fade_bits == 0) {
        Sce_flag_on(0x50);
        Sound_call(0x27, 0, 0);
        Big_actor_free(actor);
    }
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

s32 Obj_distance(void *, void *);
typedef struct { u8 b[8]; } Bytes8_80110970;
typedef struct { s32 w[4]; } Words4_80110970;

/* Mode 0: sets up the picture, then by variant: 0 and 3 fly along the given heading and rise or fall toward
 * the player's height (mode 1; 3 is larger and another colour), 1 goes to mode 2 and 2 to mode 3, both
 * level along the heading. Frees itself at once if it starts inside the map's solid parts. */
void Shot09_init(SHOT09_WORK *obj) {
    u8 *player = (u8 *)&Player_work;

    obj->sprite_texture = 0x3D08000E;
    obj->sprite_color = 0x2C808080;
    obj->examine_box = 0;
    obj->body_box = 0;
    obj->flags |= 0x22;
    obj->sprite_x = obj->x = obj->x_fixed >> 16;
    obj->sprite_y = obj->y = obj->y_fixed >> 16;
    obj->sprite_z = obj->z = obj->z_fixed >> 16;
    *(Words4_80110970 *)&obj->prev_x_fixed = *(Words4_80110970 *)&obj->x_fixed;
    *(Bytes8_80110970 *)&obj->prev_x = *(Bytes8_80110970 *)&obj->x;
    obj->sprite_u = 0xE0;
    obj->sprite_v = 0x20;
    obj->sprite_size = 0x20;
    obj->attack_value = 0x14;
    *(s16 *)&obj->spin = 0;
    switch (obj->variant) {
    case 3:
        obj->sprite_size = 0x30;
        obj->sprite_color = 0x2C8080FF;
        obj->attack_value = 0x28;
    case 0:
        obj->mode = 1;
        obj->act = 0;
        obj->step = 0;
        obj->life_timer = 0x78;
        obj->xE = 0;
        obj->speed_x = (u32)(-rsin(obj->aim_heading) * 9) >> 10;
        obj->speed_y = (((PLAYER_WORK *)player)->part_pos[8].y /* y of the player's hit point */ - obj->y) / ((Obj_distance(obj, player) + 0x24) / 36);
        obj->speed_z = (u32)(-rcos(obj->aim_heading) * 9) >> 10;
        obj->accel_x = 0;
        obj->accel_y = 0;
        obj->accel_z = 0;
        break;
    case 1:
        obj->mode = 2;
        obj->life_timer = 0x3C;
        obj->act = 0;
        obj->step = 0;
        obj->xE = 0;
        obj->speed_x = 0x200;
        obj->speed_y = 0;
        obj->speed_z = 0;
        obj->accel_x = 0;
        obj->accel_y = 0;
        obj->accel_z = 0;
        obj->pitch = 0;
        obj->roll = 0;
        obj->heading = (u16)obj->aim_heading;
        break;
    case 2:
        obj->mode = 3;
        obj->life_timer = 0x3C;
        obj->act = 0;
        obj->step = 0;
        obj->xE = 0;
        obj->speed_y = 0;
        obj->speed_z = 0;
        obj->accel_x = 0;
        obj->accel_y = 0;
        obj->accel_z = 0;
        obj->pitch = 0;
        obj->roll = 0;
        obj->speed_x = obj->script_speed << 4;
        obj->heading = (u16)obj->aim_heading;
        break;
    }
    if (Obj_map_hit_check(obj)) {
        Shot_free(obj);
    }
    obj->hit_word = 0;
    Sound_call2(0x1AF, &obj->x);
}

extern u8 Shot09_frame_uv_tbl[];
void Shot_free(void *);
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

void Angle_wall_reflect();

typedef struct { s16 x, y, z, pad; } Vec16_801125F8;
typedef struct { s32 x, y, z, pad; } Vec32_801125F8;

typedef struct {
    u8 pad0[0x14];
    Vec16_801125F8 pos;
    Vec32_801125F8 fixed;
} Player_801125F8;

typedef struct {
    u8 pad0[0x10];
    s16 phase, base, rise, top;
} Work_801125F8;

typedef struct {
    u8 pad0[9];
    u8 routine;
    u8 padA[0xA];
    Vec16_801125F8 pos;
    Vec32_801125F8 fixed;
    u8 pad2C[0x18];
    s16 speed, climb;
    u8 pad48[0xE];
    s16 angle;
    u8 pad58[0xE];
    s16 heading;
    u8 pad68[0xCC - 0x68];
    Work_801125F8 work;
} Actor_801125F8;

#define ABS_801125F8(x) ((x) < 0 ? -(x) : (x))

/* Chasing: bobs, climbs or sinks toward the player's height, turns toward the player by 0x20 a
   frame and speeds up to 160. It follows the floor in steps of 10 and turns away from walls; back to
   action 0 when it loses sight. `here` is never read, and the step variable and the order of the
   limit test are there for the match. */
void Shot1A_act_chase(Actor_801125F8 *actor) {
    Vec16_801125F8 here;
    s32 unused[4];
    Work_801125F8 *work = &actor->work;
    Player_801125F8 *player = (Player_801125F8 *)&Player_work;
    Vec16_801125F8 *pos;
    s32 hit;
    s32 step;
    s16 ground, d;

    if (((s32 (*)(void *))Shot1A_lost_check)(actor) != 0) {
        actor->routine = 0;
    }
    actor->work.phase += 0x22;
    actor->fixed.y = (actor->work.base + actor->work.rise) << 16;
    if (((Player_801125F8 *)&Player_work)->fixed.y - actor->fixed.y < 0) {
        step = -5;
    } else {
        step = 5;
    }
    actor->climb += step;
    if (ABS_801125F8(actor->climb) > 0xA0) {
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
            if (ABS_801125F8(d) > 0xA) {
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
#undef ABS_801125F8

#include "stage_st03_vec.h"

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

/* Gives the shot slot back. */
void Shot1A_free(void) {
    ((void (*)())Shot_free)();
}

void RotMatrix(void *, void *);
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

extern void (*Shot23_mode_tbl[])(UpdateActor *);

/* Keeps the last position and angles, runs the mode routine and, while drawn, queues the floor shadow. */
void Shot23_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    Shot23_mode_tbl[actor->routine](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
}

extern u8 Shot23_examine_box[];
void RotMatrix(void *, void *);

/* Faces heading 0x800, scales the model matrix to 0x200 on each axis, sets the grey colour and the
   model of the variant. */
void Shot23_init(SHOT23_WORK *actor) {
    typedef struct { u8 b[8]; } Vec8;
    u8 *matrix = &actor->state.draw_matrix[0];
    s32 scale[4];

    actor->pitch = 0;
    actor->heading = 0x800;
    actor->roll = 0;
    actor->flags |= 6;
    *(Vec8 *)&actor->state.draw_pos[0] = *(Vec8 *)&actor->x;
    RotMatrix(&actor->pitch, matrix);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix((s32)matrix, scale);
    actor->state.model_color = 0x808080;
    Obj_model_set(actor, (s32)(&actor->variant));
    actor->body_box = 0;
    actor->examine_box = Shot23_examine_box;
    actor->mode++;
}

void Sce_flag_on(s32);
s32 Sce_flag_test(s32);
extern s32 Player_examine_obj;

/* When the player examines this object for the first time (story flag 0x635), goes to mode 2 to show a
   message. Every frame it queues itself for the test against solid objects. */
void Shot23_play(UpdateActor *shot) {
    if (Player_examine_obj == shot) {
        if (Sce_flag_test(0x635) == 0) {
            Sce_flag_on(0x635);
            shot->step = 0;
            shot->routine += 1;
        }
    }
    Obj_solid_add(shot, 1, -1, 0);
}

extern s8 Talk_work;
extern u8 Player_mode;
extern u8 Player_action;
extern s32 Player_script_no;
extern u8 Player_place_anim;
void Camera_shot_end(void);
s32 Camera_in_move(void);
s32 Pl_control_take_try(void *);
void Talk_start(void *, s32, s32, s32);

/* Mode 2 (not a removal here): holds the player, asks for message 0xA, waits until the talk and the
   camera move are over, gives back control and returns to mode 1. */
void Shot23_talk(SHOT_WORK *shot) {
    u8 *player = (u8 *)&Player_work;

    switch (shot->act) {
    case 0:
        if (Pl_control_take_try(player) != 0) {
            Player_mode = 3;
            Player_action = 0;
            Player_script_no = 0;
            Talk_start(&shot->x, 2, 0, 0xA);
            Player_examine_obj = 0;
            shot->act++;
        }
        break;
    case 1:
        Player_place_anim = 0x30;
        shot->act++;
        break;
    case 2:
        if (Talk_work == 0) {
            Camera_shot_end();
            shot->act++;
        }
        break;
    case 3:
        if (Camera_in_move() == 0) {
            Pl_control_return((void *)player);
            player[0] |= 2;
            shot->mode = 1;
            shot->act = 0;
        }
        break;
    }
}

/* Entry: runs the mode routine. */
void Shot28_main(SHOT_WORK *obj) {
    Shot28_mode_tbl[obj->mode](obj);
}

extern u8 Shot28_body_box[];
void Shot28_hit_add(SHOT28_WORK *);

/* Sets the shot moving flat along the heading at 0x66, turns and stretches its model matrix that way
   and adds its first hit sphere. */
void Shot28_init(SHOT28_WORK *shot) {
    typedef struct { u8 b[8]; } Vec8;
    typedef struct { s32 v[4]; } Pos;
    u16 angle[4];
    s32 scale[4];
    u8 *matrix = &shot->state.model_matrix[0];

    shot->body_box = Shot28_body_box;
    shot->state.hit_word = 0;
    shot->state.hit_word_second = 0;
    shot->state.hit_word_third = 0;
    shot->state.hit_word_fourth = 0;
    shot->flags |= 6;
    angle[0] = (shot->aim_pitch + 0x400) & 0xFFF;
    angle[1] = (u16)shot->aim_heading & 0xFFF;
    angle[2] = 0;
    RotMatrixYXZ(angle, matrix);
    scale[2] = 0x100;
    scale[0] = 0x100;
    scale[1] = 0x200;
    ScaleMatrix((s32)matrix, scale);
    shot->speed_x = (u32)(-rsin(shot->aim_heading) * 25) >> 11;
    shot->speed_y = 0;
    shot->speed_z = (u32)(-rcos(shot->aim_heading) * 25) >> 11;
    shot->x += (u16)shot->speed_x;
    shot->y += (u16)shot->speed_y;
    shot->z += (u16)shot->speed_z;
    shot->accel_x = 0;
    shot->accel_y = 0;
    shot->accel_z = 0;
    shot->state.draw_x = (u16)shot->x;
    shot->state.draw_y = (u16)shot->y;
    shot->state.draw_z = (u16)shot->z;
    shot->x_fixed = shot->x << 16;
    shot->y_fixed = shot->y << 16;
    shot->z_fixed = shot->z << 16;
    *(Pos *)&shot->prev_x_fixed = *(Pos *)&shot->x_fixed;
    *(Vec8 *)&shot->prev_x = *(Vec8 *)&shot->x;
    shot->state.model_color = 0x02808080;
    Obj_model_set(shot, 0);
    Shot28_hit_add(shot);
    shot->frame_count = 0;
    shot->mode++;
}

s32 Shot_hit_check(void *, s32);

/* Moves the shot straight on, darkens it from frame 0x30 and widens it every frame; it adds a hit
   sphere for the first 0x3C frames. Freed on a hit or at frame 0x40. */
void Shot28_play(SHOT28_WORK *shot) {
    typedef struct { u8 b[8]; } Vec8;
    typedef struct { s32 v[4]; } Pos;
    u16 angle[4];
    s32 scale[4];
    SHOT28_FROM_88 *trail = (u8 *)shot + 0x88;
    u8 *matrix;
    s32 shade;
    s32 code;
    s32 color;
    s32 size;

    if (Shot_hit_check(shot, 0) != 0 || ++shot->frame_count == 0x40) {
        Shot_free(shot);
        return;
    }
    if (shot->frame_count < 0x30) {
        shot->state.model_color = 0x02808080;
    } else {
        shade = (-0x80 - (shot->frame_count - 0x30) * 8) & 0xFF;
        color = shade << 16;
        code = shade << 8;
        code += 0x02000000;
        color += code;
        color += shade;
        shot->state.model_color = color;
    }
    matrix = &shot->state.model_matrix[0];
    angle[0] = (shot->aim_pitch + 0x400) & 0xFFF;
    angle[1] = (u16)shot->aim_heading & 0xFFF;
    angle[2] = 0;
    RotMatrixYXZ(angle, matrix);
    size = (shot->frame_count << 5) + 0x200;
    scale[1] = 0x200;
    scale[2] = size;
    scale[0] = size;
    ScaleMatrix((s32)matrix, scale);
    *(Pos *)&shot->prev_x_fixed = *(Pos *)&shot->x_fixed;
    *(Vec8 *)&shot->prev_x = *(Vec8 *)&shot->x;
    shot->x_fixed += shot->speed_x << 16;
    shot->y_fixed += shot->speed_y << 16;
    shot->z_fixed += shot->speed_z << 16;
    trail->draw_x = shot->x = ((u16 *)&shot->x_fixed)[1];
    trail->draw_y = shot->y = ((u16 *)&shot->y_fixed)[1];
    trail->draw_z = shot->z = ((u16 *)&shot->z_fixed)[1];
    if (shot->frame_count < 0x3C) {
        Shot28_hit_add(shot);
    }
}

/* Adds the shot's hit sphere for this frame (radius 0x40 plus 3 for each frame of age) and clears its
   four hit words at 0xBC. */
void Shot28_hit_add(SHOT28_WORK *shot) {
    Hit_sphere_add(&shot->x, (shot->frame_count * 3) + 0x40, 0, 0xA000, (s32) shot->id, &shot->state.hit_word, 0x08000020, 0, 0x80);
    shot->state.hit_word = 0;
    shot->state.hit_word_second = 0;
    shot->state.hit_word_third = 0;
    shot->state.hit_word_fourth = 0;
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
void Eve_work17_main(EVE_OBJ_WORK *obj) {
    Eve_work17_mode_tbl[obj->mode](obj);
}

extern u16 Game_stage_vars[];

/* Marks in bits of Game_stage_vars[0] which of the seven zone messages are no longer wanted, from
   story flags (all but bit 4 once flag 0x5E is set). With the mask at 0x6F the work frees itself,
   otherwise it starts watching the zones. */
void Eve_work17_init(EVE_WORK17_OBJ_WORK *work) {
    if (Sce_flag_test(0x5E) == 0) {
        if (Sce_flag_test(0x531) != 0 || Sce_flag_test(0x532) != 0 || Sce_flag_test(0x533) != 0) {
            Game_stage_vars[0] |= 3;
        }
        if (Sce_flag_test(0x5D) != 0) {
            Game_stage_vars[0] |= 0x18;
        }
        if (Sce_flag_test(0x6E) != 0) {
            Game_stage_vars[0] |= 4;
        }
        if (Sce_flag_test(0x41) != 0) {
            Game_stage_vars[0] |= 0x40;
        }
    } else {
        Game_stage_vars[0] = 0x6F;
    }
    if (Game_stage_vars[0] == 0x6F) {
        work->mode = 2;
    } else {
        work->skip_zone_check = 0;
        work->mode = 1;
        work->act = 0;
        work->step = 0;
        work->xB = 0;
    }
}

/* Runs the routine for the action byte. */
void Eve_work17_play(EVE_OBJ_WORK *obj) {
    Eve_work17_act_tbl[obj->act](obj);
}

/* The work of an area routine, as the routines here see it. */
typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  step;     /* 0x04 */
} EVE_WORK;
/* Closes the event work. */
void Eve_work17_free(EVE_WORK *work) {
    Close_EVE_WORK(work);
}

extern s32 (*Eve_work17_msg_check_tbl[])(u8 *);

/* Action 0: keeps the player's map cell at 0x14 and 0x18 and asks each of the seven checks; the first
   one that passes with its bit still clear gives the number at 0xC and action 1. Frees the work when
   the mask is 0x6F. */
void Eve_work17_act_watch(EVE_WORK17_OBJ_WORK *work) {
    s8 i = 0;

    if (Game_stage_vars[0] == 0x6F) {
        work->mode = 2;
        return;
    }
    work->zone_no = -1;
    /* player_cell_x; stays an offset: a member store changes the code. */
    M2C_FIELD(work, s16 *, 0x14) = (s16)Player_pos >> 9;
    work->player_cell_z = (s16)Player_pos_z >> 9;
    for (; i < 7; i++) {
        work->zone_no = i;
        if (Eve_work17_msg_check_tbl[i](work) != 0 && !((Game_stage_vars[0] >> work->zone_no) & 1)) {
            work->act = 1;
            work->step = 0;
            break;
        }
    }
}

extern u8 Eve_work17_zone_tbl[][5];
extern u8 Eve_work17_msg_tbl[];
extern s32 Eve_work17_zone_check(EVE_WORK17_OBJ_WORK *, CELL_ZONE *);

/* Action 1: once text task 0 is free, looks again that the player is in the zone (skipped when byte
   0xD is 1), shows the zone's message in text task 4 and sets its bit, then goes back to action 0.
   Messages 3 and 6 hold the pad until the message is over. */
void Eve_work17_act_talk(EVE_WORK17_OBJ_WORK *work) {
    switch (work->step) {
    case 0:
        if (Moji_flag & 0x08000000) {
            break;
        }
        /* player_cell_x; stays an offset: a member store changes the code. */
        M2C_FIELD(work, s16 *, 0x14) = (s16)Player_pos >> 9;
        work->player_cell_z = (s16)Player_pos_z >> 9;
        if (work->skip_zone_check == 1) {
            work->skip_zone_check = 0;
            work->step++;
        } else if (Eve_work17_zone_check(work, Eve_work17_zone_tbl[work->zone_no]) != 0) {
            work->step++;
        } else {
            work->act = 0;
            work->step = 0;
        }
        break;
    case 1:
        MojiTaskExec2(4, Eve_work17_msg_tbl[work->zone_no]);
        if ((0x48 >> work->zone_no) & 1) {
            Player_status_flag |= 0x40;
        }
        Game_stage_vars[0] |= 1 << work->zone_no;
        work->step++;
        break;
    case 2:
        if (Moji_flag & 0x00800000) {
            break;
        }
        if ((0x48 >> work->zone_no) & 1) {
            Player_status_flag &= 0xBF;
        }
        work->act = 0;
        work->step = 0;
        break;
    }
}

/* Non-zero when the cell at 0x14 (x) and 0x18 (z) of the work is inside `zone` (x, z, width, depth)
   and the zone's fifth byte is the current area or -1. */
s32 Eve_work17_zone_check(EVE_WORK17_OBJ_WORK *work, CELL_ZONE *zone) {
    EVE_WORK17_OBJ_WORK *bytes = (u8 *)work;

    if ((u16)((s8)(u16)bytes->player_cell_x - (s8)((u8 *)zone)[0]) < zone->width &&
        (u16)((s8)(u16)bytes->player_cell_z - (s8)((u8 *)zone)[1]) < zone->depth) {
        if (zone->area_no == Game_area_no || zone->area_no == -1) {
            return 1;
        }
    }
    return 0;
}

/* Check 0 of the zone messages: the player is inside the zone numbered by byte 0xC. */
s32 Eve_work17_msg0_check(EVE_WORK17_OBJ_WORK *work) {
    return Eve_work17_zone_check(work, Eve_work17_zone_tbl[work->zone_no]) != 0;
}

/* Check 5: passes inside the zone while story flag 0x41 is set, and then also sets flag 0x5E. */
s32 Eve_work17_msg5_try(EVE_WORK17_OBJ_WORK *work) {
    if (Eve_work17_zone_check(work, Eve_work17_zone_tbl[work->zone_no]) != 0 && Sce_flag_test(0x41) != 0) {
        Sce_flag_on(0x5E);
        return 1;
    }
    return 0;
}

/* Check 3: passes inside the zone and then also sets story flag 0x5D. */
s32 Eve_work17_msg3_try(EVE_WORK17_OBJ_WORK *work) {
    if (Eve_work17_zone_check(work, Eve_work17_zone_tbl[work->zone_no]) != 0) {
        Sce_flag_on(0x5D);
        return 1;
    }
    return 0;
}

/* Check 2: passes inside the zone and then also sets story flag 0x6E. */
s32 Eve_work17_msg2_try(EVE_WORK17_OBJ_WORK *work) {
    if (Eve_work17_zone_check(work, Eve_work17_zone_tbl[work->zone_no]) != 0) {
        Sce_flag_on(0x6e);
        return 1;
    }
    return 0;
}

/* Check 4: passes inside the zone while story flag 0x521 is clear. */
s32 Eve_work17_msg4_check(EVE_WORK17_OBJ_WORK *work) {
    if (Eve_work17_zone_check(work, Eve_work17_zone_tbl[work->zone_no]) != 0 && Sce_flag_test(0x521) == 0) {
        return 1;
    }
    return 0;
}

s32 Sce_flag_test(s32);

/* Check 1: looks at no zone. Passes while story flag 0x531, 0x532 or 0x533 is set, and sets byte 0xD
   so that the message action does not test a zone either. */
s32 Eve_work17_msg1_check(EVE_WORK17_OBJ_WORK *work) {
    if ((Sce_flag_test(0x531) != 0) || (Sce_flag_test(0x532) != 0) || (Sce_flag_test(0x533) != 0)) {
        work->skip_zone_check = 1;
        return 1;
    }
    return 0;
}

/* Check 6: looks at no zone. Passes while story flag 0x529 is set and no scene is running. */
s32 Eve_work17_msg6_check(void) {
    s32 flag = Sce_flag_test(0x529);

    if (flag != 0 && *(u8 *)Scene_work == 0) {
        return 1;
    }
    return 0;
}

/* A box test that always passes. */
s32 Box_check_pass(void) {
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

