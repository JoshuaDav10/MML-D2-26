#include "common.h"
#include "memory_map.h"
#include "rock_neo/big_actor_kinds.h"
#include "rock_neo/effect_kinds.h"
#include "rock_neo/obj_work.h"
#include "rock_neo/part_kinds.h"
#include "rock_neo/scene_work.h"
#include "rock_neo/player_work.h"
#include "stage_face_track.h"
#include "stage_face_anim.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"
#include "auto_draft.h"

/* The work of an area routine, as the routines here see it. */
typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  step;     /* 0x04 */
} EVE_WORK;

void Sce_event_start(s32);

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*Big_actor06_r49_act_tbl[])(u8 *);
extern void (*Big_actor06_r50_act_tbl[])(u8 *);
extern void (*Eve_work04_mode_tbl[])(u8 *);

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

#include "stage_screen_setup.h"

extern s8 Game_area_no;
extern u8 Area_change_pos_from_list;
extern u8 Player_weapon_mode[];
extern s32 Stage_area_bg_tbl[];
extern void *Stage_obj_list_tbl[];
extern void *Stage_area_exit_tbl[];
extern StageScreenEntry Stage_area_light_tbl[];
extern StageScreenPart Stage_block_look_tbl[];
extern s32 Stage_area_block_look_index_tbl[];
extern StageTexRect Map_area_grids[];
void Bg_init(s32);
void Obj_list_create(void *, s32);
void Area_look_load(void *, void *);
void Area_map_set(s32);
void Stage_area_step_reset(void);

/* Sets up the area that is entered: background layers, the map grid's box and cells, the object list,
   the block looks, no on-screen map, and the area routine back at step 0. */
void Stage_area_enter(void) {
    s8 *room = &Game_area_no;
    s32 i;
    void *tex;
    void *data;

    Bg_init(Stage_area_bg_tbl[*room]);
    i = *room;
    STAGE_TEX_SLOT->w = Map_area_grids[i].w;
    STAGE_TEX_SLOT->h = Map_area_grids[i].h;
    STAGE_TEX_SLOT->x = Map_area_grids[i].x;
    STAGE_TEX_SLOT->y = Map_area_grids[i].y;
    STAGE_TEX_SLOT->right = STAGE_TEX_SLOT->w + STAGE_TEX_SLOT->x;
    STAGE_TEX_SLOT->bottom = STAGE_TEX_SLOT->h + STAGE_TEX_SLOT->y;
    data = Map_area_grids[i].data;
    Player_weapon_mode[0] = 0;
    tex = Stage_obj_list_tbl[i];
    STAGE_TEX_SLOT->buffer = MEM_STAGE_IDX;
    STAGE_TEX_SLOT->data = data;
    STAGE_TEX_SLOT->table = Stage_area_exit_tbl[i];
    Obj_list_create(tex, *(s8 *)&Area_change_pos_from_list);
    Area_look_load(&Stage_block_look_tbl[Stage_area_block_look_index_tbl[*room]], &Stage_area_light_tbl[*room]);
    Area_map_set(0);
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

/* Routine of one area, run while no scene runs: starts scene 0x31 once. Byte 4 of
   the area work is its step. */
void St16_area0_scene31_start(EVE_WORK *area) {
    if (area->step == 0) {
        Sce_event_start(49);
        area->step++;
    }
}

/* Does nothing. */
void St16_area1_run(EVE_WORK *work) {
}

/* Routine of one area, run while no scene runs: starts scene 0x32 once. Byte 4 of
   the area work is its step. */
void St16_area2_scene32_start(EVE_WORK *area) {
    if (area->step == 0) {
        Sce_event_start(50);
        area->step++;
    }
}

extern s16 Area_change_pos_z;
extern s16 Area_change_pos_y;
extern s16 Area_change_pos;
extern s16 Area_change_heading;
extern s8 Area_change_state;
extern u8 Area_change_pos_from_list;
extern u8 Area_change_stage_no;
extern u8 Area_change_area_no;
extern u8 Area_change_fade_in;
extern u8 Area_change_fade_out;

/* Asks for a change to the given area of stage 0x10 with state -1, the seamless
   change: no fade on leaving or arriving. */
void Scene31_area_change(u8 area) {
    Area_change_state = -1;
    Area_change_stage_no = 16;
    Area_change_area_no = area;
    Area_change_pos_z = 0;
    Area_change_pos_y = 0;
    Area_change_pos = 0;
    Area_change_heading = 0;
    Area_change_pos_from_list = 0;
    Area_change_fade_out = 0xFF;
    Area_change_fade_in = 0xFF;
}

/* Cue routine: on the cue's first frame, stops showing the scene's slot 1 actor
   (flag 2 of byte 0) and sets the slot 0 actor to action 1, step 0. */
void Scene31_cue_0_0(void *sceneArg) {
    SCENE_WORK *scene = sceneArg;
    OBJ_WORK *flags;

    if (scene->cue_time == 0) {
        OBJ_WORK *slot0;

        flags = (s8 *)scene->actors[1];
        *(s8 *)&flags->flags &= ~2;
        slot0 = scene->actors[0];
        *(s8 *)&flags->flags &= ~2;
        slot0->act = 1;
        slot0->step = 0;
    }
}

/* Cue routine: on the cue's first frame, changes area seamlessly (area 1), turns off
   flags 1 and 2 of the slot 0 actor and sets the slot 1 actor, shown, to action 1. */
void Scene31_cue_1_0(SCENE_WORK *scene) {
    OBJ_WORK *slot0;
    OBJ_WORK *slot1;

    if (scene->cue_time == 0) {
        Scene31_area_change(1U);
        slot0 = scene->actors[0];
        slot0->flags &= 0xFC;
        slot1 = (void *)scene->actors[1];
        slot1->act = 1;
        slot1->step = 1;
        slot1->flags = (u8) (slot1->flags | 2);
    }
}

/* Cue routine: on frame 8 of the cue, sets the slot 1 actor to action 2, step 1,
   and shows it. */
void Scene31_cue_1_1(SCENE_WORK *scene) {
    OBJ_WORK *slot1;

    if (scene->cue_time == 8) {
        slot1 = (void *)scene->actors[1];
        slot1->act = 2;
        slot1->step = 1;
        slot1->flags = (u8) (slot1->flags | 2);
    }
}

/* Cue routine: on the cue's first frame, changes area seamlessly (area 0), turns off
   the slot 1 actor, hides the slot 2 actor, and sets the slot 0 actor to mode 2,
   action 1, step 2. */
void Scene31_cue_0_0b(SCENE_WORK *scene) {
    OBJ_WORK *slot1;
    OBJ_WORK *other;

    if (scene->cue_time == 0) {
        Scene31_area_change(0);
        slot1 = scene->actors[1];
        slot1->flags &= 0xFC;
        other = scene->actors[2];
        other->flags &= 0xFD;
        other = scene->actors[0];
        other->mode = 2;
        other->act = 1;
        other->step = 2;
        other->flags |= 3;
    }
}

void Screen_fade_start(s32);
extern s16 Screen_fade_state;

/* Cue routine: once no screen fade is running, starts fade 3, changes area
   seamlessly (area 2) and sets the slot 0 actor to mode 2, action 1, step 5.
   Byte 5 of the scene makes this happen once. */
void Scene31_cue_2_0(SCENE_WORK *scene) {
    OBJ_WORK *slot0;

    if ((scene->substep == 0) && (Screen_fade_state == 0)) {
        Screen_fade_start(3);
        Scene31_area_change(2U);
        slot0 = (void *)scene->actors[0];
        slot0->mode = 2;
        slot0->act = 1;
        slot0->step = 5;
        scene->substep++;
    }
}

void Sce_camera_start(s32, s32, s32);
void Sce_actor_spawn(void *);
extern u8 *Sce_camera_script;
extern u8 Scene31_actor_tbl[];
extern u8 Scene31_camera_script[];
extern u8 Scene31_cue_tbl[];
/* Starts the cues of a scene: takes the camera, sets the camera script and the cue
   list and spawns the scene's three actors. */
void Scene31_cue_start(SCENE_WORK *scene) {
    s32 i;

    Sce_camera_start(0, 0, 0);
    Sce_camera_script = Scene31_camera_script;
    scene->cue = Scene31_cue_tbl;
    for (i = 0; i < 3; i++) {
        Sce_actor_spawn(&Scene31_actor_tbl[i * 0x14]);
    }
}

/* Runs the routine of the scene's current cue, unless its shot byte is 0xFF (the end of the cue list). */
void Scene31_cue_run(void *arg) {
    SCENE_WORK *work = arg;
    if (work->shot != 0xFF) {
        (*(void (**)())(work->cue + 4))();
    }
}

typedef struct {
    u8 active;
    u8 pad01[3];
    u8 step;
    u8 pad05[7];
    s32 timer;
    u8 pad10[0x94];
    u8 *script;
} Scene_801006A8;

/* Scene 0x31. Takes control from the player, plays one of three XA tracks picked by
   chance and runs the cue list. When the list ends, or on a skip, fades out, sets
   flag 0x25 and goes to stage 0x13, area 0xB. Byte 0xA of the scene work is set to
   0xFF for the third track, which a cue-timed face reads. */
void Scene31_main(void *work) {
    extern u8 Player_work[];
    extern u8 Scene_work[];
    extern s8 Game_lift_route;
    extern s16 Scene31_xa_no;
    s32 rand(void);
    void Sce_flag_on(s32);
    void Sound_seq_stop_all();
    void Cd_xa_control();
    void Cd_xa_play(s32);
    s32 Cd_reading_check(void);
    s32 Sce_skip_check(void);
    void Sce_camera_move();
    void Sce_cue_update();
    s32 Pl_control_take_try(u8 *);
    void Pl_control_return(u8 *);
    void Scene31_cue_run(void *);
    Scene_801006A8 *scene = work;
    u8 *sceneWork = Scene_work;

    switch (scene->step) {
    case 0:
        if (Pl_control_take_try(Player_work)) {
            Sce_camera_start(0, 0, 0);
            scene->step++;
        }
        break;
    case 1:
        Sound_seq_stop_all();
        Scene31_xa_no = (rand() >> 8) & 3;
        sceneWork[0xA] = 0;
        switch (Scene31_xa_no) {
        case 0:
            Cd_xa_play(0x20010010);
            break;
        case 2:
            sceneWork[0xA] = 0xFF;
            Cd_xa_play(0x20010012);
            break;
        case 1:
        case 3:
            Cd_xa_play(0x20010011);
            break;
        }
        scene->step++;
        break;
    case 2:
        if (Cd_reading_check()) {
            scene->timer = 2;
            scene->step++;
        }
        break;
    case 3:
        if (--scene->timer == 0) {
            scene->step++;
        }
        break;
    case 4:
        Screen_fade_start(2);
        scene->step++;
    case 5:
        Scene31_cue_start((u8 *)scene);
        scene->step++;
    case 6:
        if (Screen_fade_state == 0 && (*scene->script == 0xFF || Sce_skip_check())) {
            Screen_fade_start(10);
            scene->step = 10;
            Sce_flag_on(0x25);
        }
    case 10:
        Scene31_cue_run(scene);
        Sce_camera_move();
        Sce_cue_update();
        if (scene->step == 10 && Screen_fade_state == 0) {
            Area_change_state = 2;
            Area_change_stage_no = 0x13;
            Area_change_area_no = 0xB;
            Area_change_pos = -0x40;
            Area_change_pos_y = -1;
            Area_change_pos_z = 0xC0;
            Area_change_heading = 0x800;
            Area_change_pos_from_list = 0;
            Area_change_fade_out = 0xFF;
            Area_change_fade_in = 2;
            scene->active = 0;
            Game_lift_route = 1;
            Cd_xa_control(0, 1, 0);
            Pl_control_return(Player_work);
        }
        break;
    }
}

extern s16 Area_change_pos_z;
extern s16 Area_change_pos_y;
extern s16 Area_change_pos;
extern s16 Area_change_heading;
extern s8 Area_change_state;
extern u8 Area_change_pos_from_list;
extern u8 Area_change_stage_no;
extern u8 Area_change_area_no;
extern u8 Area_change_fade_in;
extern u8 Area_change_fade_out;

/* Asks for a change to the given area of stage 0x0A with state -1, the seamless
   change: no fade on leaving or arriving. */
void Scene32_area_change(u8 area) {
    Area_change_state = -1;
    Area_change_stage_no = 10;
    Area_change_area_no = area;
    Area_change_pos_z = 0;
    Area_change_pos_y = 0;
    Area_change_pos = 0;
    Area_change_heading = 0;
    Area_change_pos_from_list = 0;
    Area_change_fade_out = 0xFF;
    Area_change_fade_in = 0xFF;
}

/* Cue routine: on the cue's first frame, sets the slot 0 actor to action 1, step 0,
   and turns on its flags 1 and 2. */
void Scene32_cue_0_0(SCENE_WORK *scene) {
    OBJ_WORK *slot0;

    if (scene->cue_time == 0) {
        slot0 = (void *)scene->actors[0];
        slot0->act = 1;
        slot0->step = 0;
        slot0->flags = (u8) (slot0->flags | 3);
    }
}

/* Cue routine: on the cue's first frame, changes area seamlessly (area 1), turns off
   flags 1 and 2 of the slot 0 actor and shows the slot 1 actor. */
void Scene32_cue_1_0(SCENE_WORK *scene) {
    OBJ_WORK *slot0;
    OBJ_WORK *slot1;

    if (scene->cue_time == 0) {
        Scene32_area_change(1U);
        slot0 = scene->actors[0];
        slot0->flags &= 0xFC;
        slot1 = scene->actors[1];
        slot1->flags |= 2;
    }
}

/* Does nothing. */
void Scene32_cue_1_1(EVE_WORK *work) {
}

extern u8 Player_work[];

/* Cue routine: on the cue's first frame, changes area seamlessly (area 2), sets the
   slot 0 actor to action 2, hides the slot 1 and slot 2 actors and turns off flag 1
   of the player. */
void Scene32_cue_0_0b(SCENE_WORK *scene) {
    u8 *player = (u8 *)&Player_work;
    OBJ_WORK *slot;

    if (scene->cue_time == 0) {
        ((void (*)(s32))Scene32_area_change)(2);
        slot = scene->actors[0];
        slot->act = 2;
        slot->step = 0;
        slot->flags |= 3;
        **(s8 **)&scene->actors[1] &= ~2;
        slot = scene->actors[2];
        *(s8 *)&slot->flags &= ~2;
        ((PLAYER_WORK *)player)->flags &= 0xFE;
    }
}

s32 Sce_flag_test(s32);

/* Cue routine, run once (byte 5 of the scene). In story phase 7 with flag 0x21 set
   it ends the cue list by writing 0xFF as the cue's shot. Otherwise, when no fade is
   running: fade 3, a seamless change to area 0 and slot 0 actor to action 3. */
void Scene32_cue_2_0(SCENE_WORK *work) {
    OBJ_WORK *slot0;

    if (work->substep == 0) {
        if (Game_story_phase == 7 && Sce_flag_test(0x21) != 0) {
            *work->cue = 0xFF;
            return;
        }
        if (Screen_fade_state == 0) {
            Screen_fade_start(3);
            Scene32_area_change(0);
            slot0 = work->actors[0];
            slot0->act = 3;
            slot0->step = 0;
            slot0->flags |= 3;
            work->substep++;
        }
    }
}

extern u8 Scene32_actor_tbl[];
extern u8 Scene32_camera_script[];
extern u8 Scene32_cue_tbl[];

/* Starts the cues of a scene: sets the camera script and the cue list and spawns the
   scene's three actors. The camera was taken over before. */
void Scene32_cue_start(SCENE_WORK *scene) {
    s32 i = 0;
    u8 *entry = Scene32_actor_tbl;

    Sce_camera_script = Scene32_camera_script;
    scene->cue = Scene32_cue_tbl;
    do {
        Sce_actor_spawn(entry);
        i++;
        entry += 0x14;
    } while (i < 3);
}

/* Runs the routine of the scene's current cue, unless its shot byte is 0xFF (the end of the cue list). */
void Scene32_cue_run(void *arg) {
    SCENE_WORK *work = arg;
    if (work->shot != 0xFF) {
        (*(void (**)())(work->cue + 4))();
    }
}

RODATA_FILE(01);
typedef struct {
    u8 active;
    u8 pad01[3];
    u8 step;
    u8 pad05[7];
    s32 timer;
    u8 pad10[0x94];
    u8 *script;
} Scene_80100C84;

/* Scene 0x32. Takes control from the player, plays one of two XA tracks picked by
   chance and runs the cue list. When the list ends, or on a skip, fades out and goes
   to stage 0x17, area 3 (story phase 7 with flag 0x21) or else stage 0x1B, area 6. */
void Scene32_main(void *work) {
    extern s8 Game_lift_route;
    s32 rand(void);
    void Sound_seq_stop_all();
    void Cd_xa_control();
    void Cd_xa_play(s32);
    s32 Cd_reading_check(void);
    s32 Sce_skip_check(void);
    void Sce_camera_move();
    void Sce_cue_update();
    s32 Pl_control_take_try(u8 *);
    void Pl_control_return(u8 *);
    void Scene32_cue_run(void *);
    Scene_80100C84 *scene = work;
    u8 *player = Player_work;

    switch (scene->step) {
    case 0:
        if (Pl_control_take_try(Player_work)) {
            Sce_camera_start(0, 0, 0);
            scene->step++;
        }
        break;
    case 1:
        Sound_seq_stop_all();
        switch ((rand() >> 8) & 1) {
        case 0:
            Cd_xa_play(0x2001001C);
            break;
        case 1:
            Cd_xa_play(0x2001001D);
            break;
        }
        scene->step++;
        break;
    case 2:
        if (Cd_reading_check()) {
            scene->timer = 2;
            scene->step++;
        }
        break;
    case 3:
        if (--scene->timer == 0) {
            scene->step++;
        }
        break;
    case 4:
        Screen_fade_start(2);
        scene->step++;
    case 5:
        Scene32_cue_start((u8 *)scene);
        scene->step++;
    case 6:
        if (Screen_fade_state == 0 && (*scene->script == 0xFF || Sce_skip_check())) {
            Screen_fade_start(10);
            scene->step = 10;
        }
    case 10:
        Scene32_cue_run(scene);
        Sce_camera_move();
        Sce_cue_update();
        if (scene->step == 10 && Screen_fade_state == 0) {
            if (Game_story_phase == 7 && Sce_flag_test(0x21)) {
                Area_change_stage_no = 0x17;
                Area_change_area_no = 3;
                Area_change_pos = 0;
                Area_change_pos_y = 0;
                Area_change_pos_z = 0;
                Area_change_heading = 0;
            } else {
                Area_change_stage_no = 0x1B;
                Area_change_area_no = 6;
                Area_change_pos = -0x40;
                Area_change_pos_y = -1;
                Area_change_pos_z = 0xC0;
                Area_change_heading = 0x800;
            }
            Area_change_state = 2;
            Area_change_pos_from_list = 0;
            Area_change_fade_out = 0xFF;
            Area_change_fade_in = 2;
            scene->active = 0;
            Game_lift_route = 0;
            ((PLAYER_WORK *)player)->flags |= 1;
            Cd_xa_control(0, 1, 0);
            Pl_control_return(Player_work);
        }
        break;
    }
}

/* Does nothing. */
void Actor0A_r49_act0(EVE_WORK *work) {
}

RODATA_FILE(02);
/* Action 1: moves by the step in byte 0xA on the height at 0xE (less is higher).
   Steps 0 and 1 bob; 2 to 4 rise away, with screen fade 0xB on the way; 5 and 6
   place it and fly it along -z; 7 stays. A scene picks the step. */
void Actor0A_r49_act_fly(void *actorArg) {
    typedef struct {
        u8 pad0[0xA];
        u8 step;
        u8 padB[0xE - 0xB];
        s16 height;
        u8 pad10[0x14 - 0x10];
        s16 x, y, z;
    } Work_80100F68;
    Work_80100F68 *actor = actorArg;

    switch (actor->step) {
    case 0:
        actor->height--;
        if (actor->height < -0x31F) {
            actor->step++;
        }
        break;
    case 1:
        actor->height++;
        if (actor->height >= -0x30C) {
            actor->step--;
        }
        break;
    case 2:
        actor->height = -0x44C;
        actor->step++;
        break;
    case 3:
        actor->height -= 6;
        if (actor->height < -0x12BF) {
            Screen_fade_start(0xB);
            actor->step++;
        }
        break;
    case 4:
        actor->height -= 6;
        if (actor->height < -0x176F) {
            actor->step = 7;
        }
        break;
    case 5:
        actor->height = -0x4E2;
        actor->x = 0x3E8;
        actor->z = 0xAF0;
        actor->step++;
        break;
    case 6:
        actor->z -= 8;
        if (actor->z < -0x12B) {
            actor->step++;
        }
        break;
    case 7:
        break;
    }
}

/* Does nothing. */
void Actor0A_r49_act2(EVE_WORK *work) {
}

void Obj_model_set(void *, s32);
void Obj_anim_set(void *, s32, s32);
extern s32 (*Actor0A_r49_act_tbl[])();

/* Entry. Mode 0 sets up the model and goes to mode 1, which only animates. In mode 2
   the height at 0xE is copied to y and the action in byte 9 runs; a scene sets that
   mode. */
void Actor0A_r49_main(OBJ_WORK *actor) {
    u8 mode;

    mode = actor->mode;
    switch (mode) {                              /* irregular */
    case 0:
        actor->flags = (u8) (actor->flags | 2);
        Obj_model_set(actor, 0);
        *(s32 *)&actor->scale_x = 0x02000200;
        *(s32 *)&actor->scale_z = 0x200;
        actor->body_box = 0;
        actor->examine_box = 0;
        actor->color = 0x4210;
        actor->mode++;
    case 1:
        break;
    case 2:
        actor->y = (u16) *(u16 *)&actor->xE;
        Actor0A_r49_act_tbl[actor->act](actor);
        break;
    }
    Obj_anim_set(actor, 0, 0);
}

s32 Obj_model_build_yaw();
s32 Obj_pose_unpack();

/* Action: starts animation 1 once and then holds it: each frame only unpacks the
   pose and builds the model, without stepping the animation. */
void Big_actor06_r49_act_pose_hold(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 1, 0);
        actor->step++;
    }
    Obj_pose_unpack(actor);
    Obj_model_build_yaw(actor);
}

void Obj_anim_step(void *);

/* Action: starts animation 1 once, then steps it every frame. */
void Big_actor06_r49_act_anim_play(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 1, 0);
        actor->step++;
    }
    Obj_anim_step(actor);
}

/* Runs the routine for the action byte. */
void Big_actor06_r49_act_run(OBJ_WORK *obj) {
    Big_actor06_r49_act_tbl[obj->act](obj);
}

typedef struct {
    s16 x, y, z, pad;
} ActorVec16_801012A0;
typedef struct {
    s32 x, y, z, pad;
} ActorVec32_801012A0;
extern u8 Scene_shot;
extern u8 Scene_part;
extern u8 Scene51_score;
void Big_actor06_r49_face_a_set();
void Big_actor06_r49_face_b_set();
void Big_actor06_r49_face_step();

/* Entry. Keeps last frame's position and angles; on the first frame sets up the model
   and the two face scripts. Runs the action, and in shot 1 changes the scripts at set
   counts of a frame counter at 0x4E0 and steps the face. In part 0 the value of byte
   0xA of the scene work picks the second track's script. */
void Big_actor06_r49_main(BIG_ACTOR06_R49_WORK *actor) {
    s16 *face;

    *(ActorVec16_801012A0 *)&actor->prev_x = *(ActorVec16_801012A0 *)&actor->x;
    *(ActorVec32_801012A0 *)&actor->prev_x_fixed = *(ActorVec32_801012A0 *)&actor->x_fixed;
    *(ActorVec16_801012A0 *)&actor->prev_pitch = *(ActorVec16_801012A0 *)&actor->pitch;
    actor->prev_anim_no = actor->anim_no;
    face = (s16 *)((u8 *)actor + 0x4E0);
    if (actor->mode == 0) {
        Obj_model_set(actor, 0);
        *(s32 *)&actor->scale_x = 0x2000200;
        *(s32 *)&actor->scale_z = 0x200;
        actor->color = 0x4210;
        actor->body_box = 0;
        actor->anim_no = 0;
        actor->prev_anim_no = 0xFF;
        face[0] = face[1] = 0;
        Big_actor06_r49_face_a_set(actor, face, 0);
        Big_actor06_r49_face_b_set(actor, face, 0);
        actor->mode++;
    }
    Big_actor06_r49_act_run(actor);
    if (Scene_shot == 1) {
        switch (Scene_part) {
        case 0:
            if (face[0] == 0xA) {
                if (Scene51_score == 0) {
                    Big_actor06_r49_face_b_set(actor, face, 1);
                    Big_actor06_r49_face_a_set(actor, face, 1);
                } else {
                    Big_actor06_r49_face_b_set(actor, face, 3);
                    Big_actor06_r49_face_a_set(actor, face, 1);
                }
            }
            break;
        case 1:
            switch (face[0]) {
            case 0x32:
                Big_actor06_r49_face_b_set(actor, face, 0);
                break;
            case 0x3C:
                Big_actor06_r49_face_a_set(actor, face, 1);
                break;
            }
            break;
        }
        Big_actor06_r49_face_step(actor, face);
        face[0]++;
    }
}

extern s32 Big_actor06_r49_face_a_tbl[];

/* Starts script N on the first face track: rewinds it and points it at the list. */
void Big_actor06_r49_face_a_set(s32 unused, FACE_LISTS *face, s32 index) {
    face->face_a_index = 0;
    face->face_a_frame = 0;
    face->face_a_shown = -1;
    face->face_a_list = Big_actor06_r49_face_a_tbl[index];
}

extern s32 Big_actor06_r49_face_b_tbl[];

/* Starts script N on the second face track: rewinds it and points it at the list. */
void Big_actor06_r49_face_b_set(s32 unused, FACE_LISTS *face, s32 index) {
    face->face_b_index = 0;
    face->face_b_frame = 0;
    face->face_b_shown = -1;
    face->face_b_list = Big_actor06_r49_face_b_tbl[index];
}

s32 Uv_cell_offset(s32, s32, s32, s32);
void Model_part_uv_copy(void *, s32, s32);

/* Steps the two face scripts (tracks on model parts 0x11 and 0x13 copied to 0x10 and
   0x12): 0x7E holds the last picture and 0x7F starts over. A changed picture is put
   on the model. */
void Big_actor06_r49_face_step(OBJ_WORK *actor, FaceAnim *face) {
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

void Actor27_r49_play(OBJ_WORK *);

/* Mode 0: sets flags 1 and 2 and the model's scale words, clears the angles and runs
   mode 1 once; then sets the angle at 0x58 (about z) to 0xB4. */
void Actor27_r49_init(OBJ_WORK *actor) {
    actor->flags |= 3;
    actor->mode++;
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x200;
    actor->color = 0x4210;
    actor->roll = 0;
    actor->pitch = 0;
    actor->heading = 0;
    actor->body_box = 0;
    Actor27_r49_play(actor);
    actor->roll = 0xB4;
}

extern s32 Scene_cue_time;

#define actor ((u8 *)arg)
/* Mode 1, action 0. Outside shot 1, shows model variant 0 with animation 0. At frame 8
   of the cue of shot 1 part 1, changes to variant 1 and animation 1, sets the angle
   at 0x58 to 0 and goes to action 1, which does nothing. */
void Actor27_r49_play(OBJ_WORK *arg) {
    if (actor[9] == 0) {
        if (Scene_shot == 1) {
            if (Scene_part == Scene_shot && Scene_cue_time == 8) {
                actor[0xC] = 1;
                Obj_model_set(actor, (s32)(actor + 0xC));
                Obj_anim_set(actor, 1, 0);
                ((OBJ_WORK *)actor)->roll = 0;
                actor[9]++;
            }
        } else {
            actor[0xC] = 0;
            Obj_model_set(actor, (s32)(actor + 0xC));
            Obj_anim_set(actor, 0, 0);
        }
    }
}
#undef actor

extern void (*D_80116F44[])(void);
extern void (*D_80117054[])(void);
extern void (*D_80116EA8[])(void);
extern void (*D_8011700C[])(void);
extern void (*D_80116E58[])(void);
extern void (*D_80117028[])(void);
extern void (*D_80116FA0[])(void);
extern void (*D_80117040[])(void);
extern void (*D_8011701C[])(void);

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

void Actor_free(void);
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
s16  Vec_turn_step(void *, void *, s16, s16);
s16  Angle_turn_step(s16, s16, s16);
void Vec_offset_by_heading(OFS *, s16, s16, s32, s32);
s32  MojiTaskKill();
s32  MojiTaskExec2(s32, s32);

/* Mode 2: gives the actor's slot back. */
void Actor27_r49_free(void) {
    Actor_free();
}

void Obj_anim_step_pose(void *);
void Obj_model_build_rot(void *);
extern s32 (*Actor27_r49_mode_tbl[])();

/* Entry: runs the mode routine of byte 8, rounds the position, steps the pose and builds the model. */
void Actor27_r49_main(OBJ_WORK *actor) {
    Actor27_r49_mode_tbl[actor->mode]();
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
    Obj_anim_step_pose(actor);
    Obj_model_build_rot(actor);
}

/* Does nothing. */
void Actor0A_r50_act0(EVE_WORK *work) {
}

/* Does nothing. */
void Actor0A_r50_act1(EVE_WORK *work) {
}

typedef struct {
    u8 pad00[8];
    s8 state;
} Glow_80101804;

typedef struct {
    u8 pad00[0xA];
    u8 step;
    u8 pad0B;
    s16 timer;
    u8 pad0E[6];
    s16 x, y, z;
    u8 pad1A[0x3A];
    s16 pitch, yaw, roll;
} Actor_80101804;

/* Action 2, by the step in byte 0xA: turns, spawns a pair of effects 6 at x +-0x14A
   and replaces them with variant 1 and then variant 2, then flies off, frees them and
   puts itself at a fixed place. Fade 0xB starts on the way, except in story phase 7
   with flag 0x21 set. */
void Actor0A_r50_act_fly_off(void *actorArg) {
    void *Effect06_spawn();
    void Obj_move_by_heading();
    extern Glow_80101804 *Actor0A_r50_effect0;
    extern Glow_80101804 *Actor0A_r50_effect1;
    Actor_80101804 *actor = actorArg;

    switch (actor->step) {
    case 0:
        actor->yaw += 4;
        if (actor->yaw > 0xC41) {
            actor->step++;
        }
        break;
    case 1:
        actor->pitch--;
        actor->yaw += 4;
        if (actor->pitch < -0x1D) {
            actor->step++;
        }
        break;
    case 2:
        actor->timer = 0x46;
        actor->step++;
        break;
    case 3:
        if (--actor->timer == 0) {
            actor->timer = 0x40;
            Actor0A_r50_effect0 = ((void *(*)(void *, s32, s32, s32, s32))Effect06_spawn)(actor, 0x14A, 0xA, 0x244, 0);
            Actor0A_r50_effect1 = ((void *(*)(void *, s32, s32, s32, s32))Effect06_spawn)(actor, -0x14A, 0xA, 0x244, 0);
            actor->step++;
        }
        break;
    case 4:
        if (--actor->timer == 0) {
            Actor0A_r50_effect0->state = 2;
            Actor0A_r50_effect1->state = 2;
            Actor0A_r50_effect0 = ((void *(*)(void *, s32, s32, s32, s32))Effect06_spawn)(actor, 0x14A, 0xA, 0x244, 1);
            Actor0A_r50_effect1 = ((void *(*)(void *, s32, s32, s32, s32))Effect06_spawn)(actor, -0x14A, 0xA, 0x244, 1);
            actor->timer = 0x20;
            actor->step++;
        }
        break;
    case 5:
        if (--actor->timer == 0) {
            actor->timer = 0x28;
            Actor0A_r50_effect0->state = 2;
            Actor0A_r50_effect1->state = 2;
            Actor0A_r50_effect0 = ((void *(*)(void *, s32, s32, s32, s32))Effect06_spawn)(actor, 0x14A, 0xA, 0x244, 2);
            Actor0A_r50_effect1 = ((void *(*)(void *, s32, s32, s32, s32))Effect06_spawn)(actor, -0x14A, 0xA, 0x244, 2);
            actor->step++;
            if (Game_story_phase != 7 || Sce_flag_test(0x21) == 0) {
                Screen_fade_start(0xB);
            }
        }
        break;
    case 6:
        actor->y -= 2;
        actor->x += 0x18;
        actor->roll -= 0x10;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x900, -0xFA, 0);
        if (--actor->timer == 0) {
            Actor0A_r50_effect0->state = 2;
            Actor0A_r50_effect1->state = 2;
            actor->x = -0x12AC;
            actor->y = -0x76C;
            actor->z = 0x118;
            actor->step++;
        }
        break;
    case 7:
        break;
    }
}

/* Action 3: step 0 puts the actor at a fixed place with x and y angles 0; step 1
   moves it down (y grows) 3 units a frame. */
void Actor0A_r50_act_descend(OBJ_WORK *actor) {
    switch (actor->step) {
    case 0:
        actor->x = -0x12AC;
        actor->y = -0x76C;
        actor->pitch = 0;
        actor->heading = 0;
        actor->z = 0x118;
        actor->step++;
        break;
    case 1:
        actor->y += 3;
        break;
    }
}

#define actor ((u8 *)arg0)
/* Entry. Mode 0 sets up the model and animation 0 facing 0x800. Every frame it runs
   the action in byte 9 and steps the animation. */
void Actor0A_r50_main(OBJ_WORK *arg0) {
    extern void (*Actor0A_r50_act_tbl[])(void *);
    if (actor[8] == 0) {
        (*(s32 *)&((OBJ_WORK *)actor)->scale_x) = 0x02000200;
        (*(s32 *)&((OBJ_WORK *)actor)->scale_z) = 0x200;
        ((OBJ_WORK *)actor)->roll = 0;
        ((OBJ_WORK *)actor)->pitch = 0;
        ((OBJ_WORK *)actor)->heading = 0;
        ((OBJ_WORK *)actor)->body_box = 0;
        ((OBJ_WORK *)actor)->examine_box = 0;
        ((OBJ_WORK *)actor)->color = 0x4210;
        actor[0] |= 2;
        Obj_model_set(actor, 0);
        Obj_anim_set(actor, 0, 0);
        ((OBJ_WORK *)actor)->heading = 0x800;
        actor[8]++;
    }
    Actor0A_r50_act_tbl[actor[9]](actor);
    Obj_anim_step(actor);
}
#undef actor

/* Action: starts animation 1 once. In shot 1 it steps the animation in part 1 and
   holds the pose in other parts; in other shots it does neither. */
void Big_actor06_r50_act_anim_cued(OBJ_WORK *actor) {
    extern u8 Scene_shot;
    extern u8 Scene_part;
    s32 Obj_model_build_yaw();
    s32 Obj_pose_unpack();

    if (actor->step == 0) {
        Obj_anim_set(actor, 1, 0);
        actor->step++;
    }
    if (Scene_shot == 1) {
        if (Scene_part == Scene_shot) {
            Obj_anim_step(actor);
            return;
        }
        Obj_pose_unpack(actor);
        Obj_model_build_yaw(actor);
    }
}

/* Does nothing. */
void Big_actor06_r50_act_none(EVE_WORK *work) {
}

/* Runs the routine for the action byte. */
void Big_actor06_r50_act_run(OBJ_WORK *obj) {
    Big_actor06_r50_act_tbl[obj->act](obj);
}

#include "stage_st16_vec_80101d24.h"
/* Entry. Keeps last frame's position and angles; on the first frame sets up the model
   and the two face scripts. Runs the action, and in shot 1 changes the scripts at set
   counts of a frame counter at 0x4E0 and steps the face. */
void Big_actor06_r50_main(BIG_ACTOR06_R50_WORK *actor) {
    FACE_LISTS *face;
    extern u8 Scene_shot, Scene_part;
    void Big_actor06_r50_face_a_set();
    void Big_actor06_r50_face_b_set();
    void Big_actor06_r50_face_a_alt_set();
    void Big_actor06_r50_face_b_alt_set();
    void Big_actor06_r50_face_step();

    *(SVec_80101D24 *)&actor->prev_x = *(SVec_80101D24 *)&actor->x;
    *(LVec_80101D24 *)&actor->prev_x_fixed = *(LVec_80101D24 *)&actor->x_fixed;
    *(SVec_80101D24 *)&actor->prev_pitch = *(SVec_80101D24 *)&actor->pitch;
    actor->prev_anim_no = actor->anim_no;
    face = (u8 *)actor + 0x4E0;
    if (actor->mode == 0) {
        ((void (*)(void *, s32))Obj_model_set)(actor, 0);
        *(s32 *)&actor->scale_x = 0x02000200;
        *(s32 *)&actor->scale_z = 0x200;
        actor->color = 0x4210;
        actor->body_box = 0;
        actor->anim_no = 0;
        actor->prev_anim_no = 0xFF;
        face->anim_start_frame = 0;
        face->frame_count = 0;
        ((void (*)(void *, void *, s32))Big_actor06_r50_face_a_set)(actor, face, 0);
        ((void (*)(void *, void *, s32))Big_actor06_r50_face_b_set)(actor, face, 0);
        actor->mode++;
    }
    ((void (*)(void *))Big_actor06_r50_act_run)(actor);
    if (*(u8 *)&Scene_shot == 1) {
        switch (*(u8 *)&Scene_part) {
        case 0:
            switch (face->frame_count) {
            case 0x28:
                ((void (*)(void *, void *, s32))Big_actor06_r50_face_b_set)(actor, face, 1);
                ((void (*)(void *, void *, s32))Big_actor06_r50_face_a_set)(actor, face, 1);
                break;
            case 0x78:
                ((void (*)(void *, void *, s32))Big_actor06_r50_face_b_set)(actor, face, 0);
                break;
            }
            break;
        case 1:
            switch (face->frame_count) {
            case 0xAA:
                ((void (*)(void *, void *, s32))Big_actor06_r50_face_b_alt_set)(actor, face, 1);
                ((void (*)(void *, void *, s32))Big_actor06_r50_face_a_alt_set)(actor, face, 1);
                break;
            case 0xDC:
                ((void (*)(void *, void *, s32))Big_actor06_r50_face_b_set)(actor, face, 0);
                break;
            }
            break;
        }
        ((void (*)(void *, void *))Big_actor06_r50_face_step)(actor, face);
        ((u16)face->frame_count)++;
    }
}

extern s32 Big_actor06_r50_face_a_tbl[];

/* Starts script N on the first face track: rewinds it and points it at the list. */
void Big_actor06_r50_face_a_set(s32 unused, FACE_LISTS *face, s32 index) {
    face->face_a_index = 0;
    face->face_a_frame = 0;
    face->face_a_shown = -1;
    face->face_a_list = Big_actor06_r50_face_a_tbl[index];
}

extern s32 Big_actor06_r50_face_b_tbl[];

/* Starts script N on the second face track: rewinds it and points it at the list. */
void Big_actor06_r50_face_b_set(s32 unused, FACE_LISTS *face, s32 index) {
    face->face_b_index = 0;
    face->face_b_frame = 0;
    face->face_b_shown = -1;
    face->face_b_list = Big_actor06_r50_face_b_tbl[index];
}

extern s32 Big_actor06_r50_face_a_alt_tbl[];

/* Starts script N on the first face track: rewinds it and points it at the list. */
void Big_actor06_r50_face_a_alt_set(s32 unused, FACE_LISTS *face, s32 index) {
    face->face_a_index = 0;
    face->face_a_frame = 0;
    face->face_a_shown = -1;
    face->face_a_list = Big_actor06_r50_face_a_alt_tbl[index];
}

extern s32 Big_actor06_r50_face_b_alt_tbl[];

/* Starts script N on the second face track: rewinds it and points it at the list. */
void Big_actor06_r50_face_b_alt_set(s32 unused, FACE_LISTS *face, s32 index) {
    face->face_b_index = 0;
    face->face_b_frame = 0;
    face->face_b_shown = -1;
    face->face_b_list = Big_actor06_r50_face_b_alt_tbl[index];
}

/* Steps the two face scripts (tracks on model parts 0x11 and 0x13 copied to 0x10 and
   0x12): 0x7E holds the last picture and 0x7F starts over. A changed picture is put
   on the model. */
void Big_actor06_r50_face_step(OBJ_WORK *actor, FaceAnim *face) {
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

void Actor27_r50_play(OBJ_WORK *);

/* Mode 0: sets flags 1 and 2 and the model's scale words, clears the angles and runs
   mode 1 once; then sets the angle at 0x58 (about z) to 0xB4. */
void Actor27_r50_init(OBJ_WORK *actor) {
    actor->flags |= 3;
    actor->mode++;
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x200;
    actor->color = 0x4210;
    actor->roll = 0;
    actor->pitch = 0;
    actor->heading = 0;
    actor->body_box = 0;
    Actor27_r50_play(actor);
    actor->roll = 0xB4;
}

#define actor ((u8 *)arg)
/* Mode 1, action 0. Outside shot 1, shows model variant 0 with animation 0. In shot 1
   part 1, changes to variant 1 and animation 1, sets the angle at 0x58 to 0 and goes
   to action 1, which does nothing. */
void Actor27_r50_play(OBJ_WORK *arg) {
    if (actor[9] == 0) {
        if (Scene_shot == 1) {
            if (Scene_part == Scene_shot) {
                actor[0xC] = 1;
                Obj_model_set(arg, (s32)(&arg->xC));
                Obj_anim_set(arg, 1, 0);
                ((OBJ_WORK *)actor)->roll = 0;
                actor[9]++;
            }
        } else {
            actor[0xC] = 0;
            Obj_model_set(arg, (s32)(&arg->xC));
            Obj_anim_set(arg, 0, 0);
        }
    }
}
#undef actor


/* A second object genus in this cluster: actor/NPC handlers that talk to the
 * player. Kept as its own typedef because its 0x14 block is three u16 world
 * coords (not WORK's PosXYZ) and its 0x56 angle is u16 (not s16) -- and
 * signedness here is load-bearing, so merging the two would break both. */

/* Aggregate spelling is load-bearing: as a scalar, GCC 2.7 proves it cannot
 * alias a struct store and hoists the load above it. See LESSONS. */

/* Mode 2: gives the actor's slot back. */
void Actor27_r50_free(void) {
    Actor_free();
}

void Obj_anim_step_pose(void *);
void Obj_model_build_rot(void *);
extern s32 (*Actor27_r50_mode_tbl[])();

/* Entry: runs the mode routine of byte 8, rounds the position, steps the pose and builds the model. */
void Actor27_r50_main(OBJ_WORK *actor) {
    Actor27_r50_mode_tbl[actor->mode]();
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
    Obj_anim_step_pose(actor);
    Obj_model_build_rot(actor);
}

#include "stage_effect_vec.h"
void Effect_free(void *work);
s32 rcos(s32);
s32 rsin(s32);
void RotMatrixY(s16, void *);
void ApplyMatrixSV(void *matrix, EffectVecS *in, EffectVecS *out);

/* A piece that circles its parent effect: angle and radius are stepped each frame (the radius speed keeps
 * falling), and it is freed when the radius goes below 0. The circle is turned to the stored heading. */
void Effect06_orbit_move(EFFECT06_ORBIT_WORK *piece) {
    s32 matrix[8];
    EffectVecS offset;
    EffectVecS turned;
    s32 angle;
    s32 turn;
    s32 heading;

    piece->turn_speed_fixed += 0x8000;
    piece->radius_speed_fixed -= 0x147A;
    piece->orbit_radius += piece->radius_speed_fixed >> 16;
    turn = ((s16 *)&piece->turn_speed_fixed)[1];
    angle = ((u16)piece->orbit_angle + turn) & 0xFFF;
    piece->orbit_angle = angle;
    if (piece->orbit_radius < 0) {
        Effect_free(piece);
        return;
    }
    offset.x = (rcos(angle) * piece->orbit_radius) >> 12;
    offset.y = (rsin(piece->orbit_angle) * piece->orbit_radius) >> 12;
    offset.z = 0;
    matrix[1] = 0;
    matrix[3] = 0;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    matrix[2] = 0x1000;
    matrix[4] = 0x1000;
    heading = piece->orbit_heading;
    matrix[0] = 0x1000;
    RotMatrixY(heading, matrix);
    ApplyMatrixSV(matrix, &offset, &turned);
    piece->x = ((EFFECT_WORK *)piece->owner)->x + turned.x;
    piece->y = ((EFFECT_WORK *)piece->owner)->y + turned.y;
    piece->z = ((EFFECT_WORK *)piece->owner)->z + turned.z;
}

typedef struct { u8 flags, pad1[7], step; } Actor_80117CCC;
#define actor ((Actor_80117CCC *)arg)
/* A spawned piece: sets bit 1 of byte 0 on its first frame, then runs its routine for this frame. */
void Effect06_orbit_run(void *arg) {
    if (actor->step == 0) {
        actor->flags |= 2;
        actor->step++;
    }
    ((void (*)(void *))Effect06_orbit_move)(actor);
}
#undef actor

extern s8 Game_stage_no;

/* First frame of the variant 0 glow: drawn, texture page by stage, grey, start values for the pieces it will
 * throw; then mode 1.
 * Old-style definition: the caller passes its argument through and is recorded as calling with none. */
void Effect06_glow_init(glow)
    u8 *glow;
{
    ((EFFECT06_GLOW_WORK *)glow)->piece_timer = 0;
    ((EFFECT06_GLOW_WORK *)glow)->flags |= 2;
    if (Game_stage_no == 0x16) {
        ((EFFECT06_GLOW_WORK *)glow)->sprite_word = 0x3CC80027;
    } else {
        ((EFFECT06_GLOW_WORK *)glow)->sprite_word = 0x3C880026;
    }
    ((EFFECT06_GLOW_WORK *)glow)->sprite_color = 0x2E808080;
    ((EFFECT06_GLOW_WORK *)glow)->piece_turn_speed = 0xA0000;
    ((EFFECT06_GLOW_WORK *)glow)->anim_frame = 0;
    ((EFFECT06_GLOW_WORK *)glow)->size_fixed = 0;
    ((EFFECT06_GLOW_WORK *)glow)->piece_radius_speed = 0xFFFF0000;
    ((EFFECT06_GLOW_WORK *)glow)->mode++;
}

#include "stage_spin_frame.h"
extern SpinFrame Effect06_glow_uv_tbl[];
void *Effect_alloc();
s32 rand(void);

#define work ((u8 *)arg)
/* Each frame the glow sits at its offset from the parent, turned to the parent's heading; it grows up to 0x90
 * and cycles four pictures. Every 4th frame it spawns one circling piece at a random angle and radius. */
void Effect06_glow_run(EFFECT06_WORK *arg) {
    s32 matrix[8];
    EffectVecS offset;
    EffectVecS turned;
    OBJ_WORK *parent;
    EFFECT06_ORBIT_WORK *piece;
    s16 heading;
    s16 angle;
    s16 radius;
    s32 spin;

    parent = ((EFFECT06_GLOW_WORK *)work)->owner;
    heading = parent->heading;
    offset.x = ((EFFECT06_GLOW_WORK *)work)->offset_x;
    offset.y = ((EFFECT06_GLOW_WORK *)work)->offset_y;
    matrix[0] = 0x1000;
    offset.z = ((EFFECT06_GLOW_WORK *)work)->offset_z;
    matrix[1] = 0;
    matrix[2] = 0x1000;
    matrix[3] = 0;
    matrix[4] = 0x1000;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    RotMatrixY(heading, matrix);
    ApplyMatrixSV(matrix, (void *)&offset, (void *)&turned);
    ((EFFECT06_GLOW_WORK *)work)->x = turned.x + (parent->x_fixed >> 16);
    ((EFFECT06_GLOW_WORK *)work)->y = turned.y + (parent->y_fixed >> 16);
    ((EFFECT06_GLOW_WORK *)work)->z = turned.z + (parent->z_fixed >> 16);
    if (((EFFECT06_GLOW_WORK *)work)->size_fixed < 0x900000) {
        ((EFFECT06_GLOW_WORK *)work)->size_fixed += 0x170A3;
        ((EFFECT06_GLOW_WORK *)work)->piece_turn_speed += 0x8000;
        ((EFFECT06_GLOW_WORK *)work)->piece_radius_speed -= 0x147A;
    }
    ((EFFECT06_GLOW_WORK *)work)->anim_frame = (((EFFECT06_GLOW_WORK *)work)->anim_frame + 1) & 3;
    spin = ((s16 *)&((EFFECT06_GLOW_WORK *)work)->size_fixed)[1];
    ((EFFECT06_GLOW_WORK *)work)->size = spin;
    work[0x22] = Effect06_glow_uv_tbl[((EFFECT06_GLOW_WORK *)work)->anim_frame].u;
    work[0x23] = Effect06_glow_uv_tbl[((EFFECT06_GLOW_WORK *)work)->anim_frame].v;
    work[0xE]++;
    if ((s8)work[0xE] == 4) {
        piece = Effect_alloc();
        if (piece != NULL) {
            piece->flags = 1;
            piece->kind = 6;
            piece->variant = 0;
            piece->xC = 6;
            piece->is_piece = 1;
            angle = rand() & 0xFFF;
            radius = (rand() & 0x1F) + 0x64;
            piece->sprite_word = 0x3C48002E;
            piece->size = 0x12;
            piece->tex_u = 0x80;
            piece->sprite_color = 0x2E202020;
            piece->tex_v = 0xA0;
            piece->owner = work;
            piece->orbit_angle = angle;
            piece->orbit_radius = radius;
            piece->orbit_heading = heading;
            piece->turn_speed_fixed = ((EFFECT06_GLOW_WORK *)work)->piece_turn_speed;
            piece->radius_speed_fixed = ((EFFECT06_GLOW_WORK *)work)->piece_radius_speed;
        }
        work[0xE] = 0;
    }
}
#undef work

void Effect06_orbit_run(void *);
void Effect06_glow_init();
void Effect06_glow_run(EFFECT06_WORK *);

/* One variant of the effect. The emitter (byte 0xD is 0) is set up in mode 0 and run in the same frame; a spawned
 * piece (byte 0xD set) runs its own routine. */
void Effect06_variant0_run(EFFECT06_WORK *effect) {
    if (effect->is_piece == 0) {
        if (effect->mode == 0) {
            Effect06_glow_init();
        }
        Effect06_glow_run(effect);
        return;
    }
    Effect06_orbit_run(effect);
}

/* First frame of the variant 1 glow: drawn, texture page by stage, grey; then mode 1.
 * Old-style definition: the caller passes its argument through and is recorded as calling with none. */
void Effect06_glow2_init(glow)
    u8 *glow;
{
    ((EFFECT06_WORK *)glow)->flags |= 2;
    if (Game_stage_no == 0x16) {
        ((EFFECT06_WORK *)glow)->sprite_word = 0x3CC80027;
    } else {
        ((EFFECT06_WORK *)glow)->sprite_word = 0x3C880026;
    }
    ((EFFECT06_WORK *)glow)->sprite_color = 0x2E808080;
    ((EFFECT06_WORK *)glow)->anim_frame = 0;
    ((EFFECT06_WORK *)glow)->mode++;
}

#include "stage_glow_frame.h"
extern GlowFrame Effect06_glow2_frame_tbl[];

/* A glow that rides on its parent at a fixed offset turned to the parent's heading; its picture (texture
 * corner and size) cycles through four frames of a table. */
void Effect06_glow2_run(EFFECT06_WORK *glow) {
    s32 matrix[8];
    EffectVecS offset;
    EffectVecS turned;
    OBJ_WORK *parent;
    s16 heading;

    parent = glow->owner;
    heading = parent->heading;
    offset.x = glow->offset_x;
    offset.y = glow->offset_y;
    matrix[0] = 0x1000;
    offset.z = glow->offset_z;
    matrix[1] = 0;
    matrix[2] = 0x1000;
    matrix[3] = 0;
    matrix[4] = 0x1000;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    RotMatrixY(heading, matrix);
    ApplyMatrixSV(matrix, (void *)&offset, (void *)&turned);
    glow->x = turned.x + (parent->x_fixed >> 16);
    glow->y = turned.y + (parent->y_fixed >> 16);
    glow->z = turned.z + (parent->z_fixed >> 16);
    (glow->anim_frame)++;
    if (glow->anim_frame == 4) {
        glow->anim_frame = 0;
    }
    glow->tex_u = Effect06_glow2_frame_tbl[glow->anim_frame].u;
    glow->tex_v = Effect06_glow2_frame_tbl[glow->anim_frame].v;
    glow->size = Effect06_glow2_frame_tbl[glow->anim_frame].size;
}

void Effect06_glow2_init();
void Effect06_glow2_run(EFFECT06_WORK *work);

/* Variant 1: sets the glow up in mode 0 and runs it each frame; does nothing when byte 0xD is set. */
void Effect06_variant1_run(EFFECT06_WORK *effect) {
    if (effect->is_piece == 0) {
        if (effect->mode == 0) {
            Effect06_glow2_init();
        }
        Effect06_glow2_run(effect);
    }
}

extern s32 Effect06_flash_color_tbl[];

/* Each frame takes the next colour from the table and grows by 16, up to 288; frees itself on the 8th. */
void Effect06_flash_run(EFFECT06_WORK *flash) {
    flash->flash_frame++;
    if (flash->flash_frame == 8) {
        Effect_free(flash);
    } else {
        flash->sprite_color = Effect06_flash_color_tbl[flash->flash_frame];
        flash->size += 0x10;
        if ((u16)flash->size > 0x120) {
            flash->size = 0x120;
        }
    }
}

typedef struct { u8 flags, pad1[7], step; } Actor_80118264;
#define actor ((Actor_80118264 *)arg)
/* A spawned piece: sets bit 1 of byte 0 on its first frame, then runs its routine for this frame. */
void Effect06_flash_piece_run(void *arg) {
    if (actor->step == 0) {
        actor->flags |= 2;
        actor->step++;
    }
    ((void (*)(void *))Effect06_flash_run)(actor);
}
#undef actor

/* Goes to the next mode. */
void Effect06_mode_next(effect)
u8 *effect;
{
    effect[8]++;
}

/* Spawns two variant 2 pieces (sizes 0x90 and 0x24) at the stored offset from the parent, turned to the
 * parent's heading, in the stage's texture page. Does not free the emitter here. */
void Effect06_flash_spawn(EFFECT06_WORK *emitter) {
    s32 matrix[8];
    EffectVecS offset;
    EffectVecS turned;
    OBJ_WORK *parent;
    EFFECT06_WORK *piece;
    s16 heading;

    parent = emitter->owner;
    heading = parent->heading;
    offset.x = emitter->offset_x;
    offset.y = emitter->offset_y;
    matrix[0] = 0x1000;
    offset.z = emitter->offset_z;
    matrix[1] = 0;
    matrix[2] = 0x1000;
    matrix[3] = 0;
    matrix[4] = 0x1000;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    RotMatrixY(heading, matrix);
    ApplyMatrixSV(matrix, (void *)&offset, (void *)&turned);
    piece = Effect_alloc();
    if (piece != NULL) {
        piece->flags = 1;
        piece->kind = 6;
        piece->variant = 2;
        piece->xC = 6;
        piece->is_piece = 1;
        piece->xE = 0;
        piece->flash_frame = 0;
        if (Game_stage_no == 0x16) {
            piece->sprite_word = 0x3CC80027;
        } else {
            piece->sprite_word = 0x3C880026;
        }
        piece->size = 0x90;
        piece->tex_u = 0xA0;
        piece->tex_v = 0x20;
        piece->x = turned.x + (parent->x_fixed >> 16);
        piece->y = turned.y + (parent->y_fixed >> 16);
        piece->z = turned.z + (parent->z_fixed >> 16);
        piece->sprite_color = 0x2E808080;
    }
    piece = Effect_alloc();
    if (piece != NULL) {
        piece->flags = 1;
        piece->kind = 6;
        piece->variant = 2;
        piece->xC = 6;
        piece->is_piece = 1;
        piece->xE = 1;
        piece->flash_frame = 0;
        if (Game_stage_no == 0x16) {
            piece->sprite_word = 0x3CC80027;
        } else {
            piece->sprite_word = 0x3C880026;
        }
        piece->size = 0x24;
        piece->tex_u = 0xA0;
        piece->tex_v = 0x20;
        piece->x = turned.x + (parent->x_fixed >> 16);
        piece->y = turned.y + (parent->y_fixed >> 16);
        piece->z = turned.z + (parent->z_fixed >> 16);
        piece->sprite_color = 0x2E808080;
    }
}

void Effect06_flash_piece_run(void *);
void Effect06_mode_next();
void Effect06_flash_spawn(EFFECT06_WORK *work);

/* One variant of the effect. The emitter (byte 0xD is 0) is set up in mode 0 and run in the same frame; a spawned
 * piece (byte 0xD set) runs its own routine. */
void Effect06_variant2_run(EFFECT06_WORK *effect) {
    if (effect->is_piece == 0) {
        if (effect->mode == 0) {
            Effect06_mode_next();
        }
        Effect06_flash_spawn(effect);
        return;
    }
    Effect06_flash_piece_run(effect);
}

/* Does nothing. */
void Effect06_variant3_root_none(void) {
}

void Effect06_variant3_root_none(void);

/* Runs the emitter's routine while byte 0xD is 0, else the routine of a spawned piece. */
void Effect06_variant3_run(EFFECT06_WORK *effect) {
    if (effect->is_piece == 0) {
        Effect06_variant3_root_none();
        return;
    }
    Effect06_flash_piece_run(effect);
}

extern s32 (*Effect06_variant_tbl[])();

/* Entry: frees the effect in mode 2, else runs the routine for its variant. */
void Effect06_main(EFFECT_WORK *effect) {
    if (effect->mode == 2) {
        Effect_free(effect);
        return;
    }
    Effect06_variant_tbl[effect->variant]();
}

/* Starts an effect of kind 6 and the given variant, tied to `owner` at an
   offset from it. Returns the effect, or NULL when none is free. */
void *Effect06_spawn(s32 owner, s16 x, s16 y, s16 z, u8 kind) {
    EFFECT06_WORK *effect = Effect_alloc();
    if (effect != NULL) {
    effect->flags = 1;
    effect->kind = 6;
    effect->variant = kind;
    effect->is_piece = 0;
    effect->owner = owner;
    effect->offset_x = x;
    effect->offset_y = y;
    effect->offset_z = z;
        return effect;
    }
    return NULL;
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

