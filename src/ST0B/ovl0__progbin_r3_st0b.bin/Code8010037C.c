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
#include "stage_actor_update.h"
#include "stage_channel_pair.h"
#include "stage_wide_face_anim.h"
#include "stage_spawn_actor.h"
#include "stage_npc.h"
#include "stage_npc_actor.h"
#include "stage_talk_update.h"
#include "stage_hazard.h"
#include "stage_thrown_object.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"
#include "auto_draft.h"

/* The work of an area routine, as the routines here see it. */
typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  step;     /* 0x04 */
} EVE_WORK;

typedef struct SCE_TBL {
    u32  num;
    u8  *list;
} SCE_TBL;

void Sce_actor_spawn_table(SCE_TBL *st);
extern SCE_TBL St0B_area2_phase6_actor_tbl;

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*Scene21_step_tbl[])(u8 *);
extern void (*Scene23_step_tbl[])(u8 *);
extern void (*Scene26_step_tbl[])(u8 *);
extern void (*Npc_mode_tbl[])(u8 *);
extern void (*Npc_stand_step_tbl[])(u8 *);
extern void (*Npc_patrol_step_tbl[])(u8 *);
extern void (*Npc_circuit_step_tbl[])(u8 *);
extern void (*Npc_wander_step_tbl[])(u8 *);
extern void (*Npc_talk_step_tbl[])(u8 *);
extern void (*Npc_talk2_step_tbl[])(u8 *);
extern void (*Npc_talk_side_step_tbl[])(u8 *);
extern void (*Npc_talk_save_step_tbl[])(u8 *);
extern void (*Npc_talk_anim8_step_tbl[])(u8 *);
extern void (*Actor31_mode_tbl[])(u8 *);
extern void (*Shot00_mode_tbl[])(u8 *);
extern void (*Shot02_mode_tbl[])(u8 *);
extern void (*Shot10_mode_tbl[])(u8 *);
extern void (*Effect00_piece_mode_tbl[])(u8 *);
extern void (*Effect0F_mode_tbl[])(u8 *);
extern void (*Effect10_mode_tbl[])(u8 *);
extern void (*Effect15_rear_mode_tbl[])(u8 *);
extern void (*Effect15_front_mode_tbl[])(u8 *);
extern void (*Effect15_front_small_mode_tbl[])(u8 *);
extern void (*Effect19_mode_tbl[])(u8 *);
extern void (*Eve_work04_mode_tbl[])(u8 *);
extern void (*Eve_work09_mode_tbl[])(u8 *);
extern void (*Eve_work09_act_tbl[])(u8 *);
extern void (*Eve_work0C_mode_tbl[])(u8 *);
extern void (*Small_obj15_v0_act_tbl[])(u8 *);
extern void (*Small_obj15_v1_act_tbl[])(u8 *);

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

#include "stage_area_picture.h"
void Stage_area_scene_reset(void);
extern s8 Game_area_no;
extern u8 Area_change_pos_from_list;
extern s8 Player_weapon_mode;
extern s8 Game_exit_item_on;
extern s8 Game_exit_stage_no;
extern s8 Game_exit_area_no;
extern s32 Stage_area_bg_tbl[];
extern s32 Stage_obj_list_tbl[];
extern s32 Stage_area_exit_tbl[];
extern u8 Stage_area_light_tbl[][0x28];
extern u8 Stage_block_look_tbl[][8];
extern s32 Stage_area_block_look_index_tbl[];
extern StageAreaPicture Map_area_grids[];

/* Sets up the area being entered: background, map grid, the objects of its placement list, the
   table of area changes (scratchpad 0x1F800050), the block looks and the map display. If Game_work
   byte 0x78 is set, the exit item is pointed at stage 8 area 0. */
void Stage_area_enter(void) {
    s8 *current = &Game_area_no;
    s32 area;
    s32 handle;
    s32 index;
    s32 mode;
    PictureScratch *scratch = (PictureScratch *)0x1F800040;
    u8 width, height, u, v;
    s32 address = 0x8015C000;

    Bg_init(Stage_area_bg_tbl[*current]);
    area = *current;
    width = Map_area_grids[area].w;
    scratch->width = width;
    height = Map_area_grids[area].h;
    scratch->height = height;
    u = Map_area_grids[area].x;
    scratch->u0 = u;
    v = Map_area_grids[area].y;
    scratch->u1 = width + u;
    scratch->v0 = v;
    scratch->v1 = height + v;
    handle = Map_area_grids[area].image;
    *(s32 *)0x1F80004C = address;
    Player_weapon_mode = 1;
    scratch->image = handle;
    if (Game_exit_item_on != 0) {
        Game_exit_stage_no = 8;
        Game_exit_area_no = 0;
    }
    handle = Stage_obj_list_tbl[area];
    mode = *(s8 *)&Area_change_pos_from_list;
    *(s32 *)0x1F800050 = Stage_area_exit_tbl[area];
    Obj_list_create(handle, mode);
    Area_look_load(Stage_block_look_tbl[Stage_area_block_look_index_tbl[*current]], Stage_area_light_tbl[*current]);
    Area_map_set(0);
    Stage_area_scene_reset();
}

void Sce_actor_tbl_clear();
extern s32 Sce_area_step;

/* Clears the scene actor slots and the area routine's step; the last thing the area set-up does. */
void Stage_area_scene_reset(void) {
    Sce_actor_tbl_clear();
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

/* Area routine: starts scene 0x21 once story flag 0x1B is set. If flag 0x1C is already set on entry, it
 * waits for flag 0x1F instead and starts scene 0x26. */
void St0B_area2_phase5_run(SCE_AREA_WORK *work) {
    switch (work->step) {
    case 0:
        if (Sce_flag_test(0x1C) != 0) {
            work->step = 2;
        } else {
            work->step = 1;
        }
        break;
    case 1:
        if (Sce_flag_test(0x1B) != 0) {
            Sce_event_start(0x21);
            work->step = 0xFF;
        }
        break;
    case 2:
        if (Sce_flag_test(0x1F) != 0) {
            Sce_event_start(0x26);
            work->step = 0xFF;
        }
        break;
    }
}

s32 Sce_flag_test(s32);
void Sce_event_start(s32);

/* Area routine of area 3 in story phase 5: starts scene 0x23 once when flag 0x1D is on (byte 5 marks it
   done). */
void St0B_area3_phase5_run(AREA_WORK *area) {
    if ((area->done_mark == 0) && (Sce_flag_test(0x1D) != 0)) {
        Sce_event_start(0x23);
        area->done_mark = 0xFFU;
    }
}

extern SCE_TBL St0B_area2_phase6_alt_actor_tbl;

/* Area routine of area 2 in story phase 6. With flag 0x27 on it spawns one of two actor tables (flag 0x54
   picks) and is done. Otherwise it spawns the first table and, unless flag 0x29 is on already, waits for that
   flag to start scene 0x27. */
void St0B_area2_phase6_run(SCE_AREA_WORK *area) {
    switch (area->step) {
    case 0:
        if (Sce_flag_test(0x27) != 0) {
            Sce_actor_spawn_table(Sce_flag_test(0x54) != 0 ? &St0B_area2_phase6_actor_tbl : &St0B_area2_phase6_alt_actor_tbl);
            area->step = 0xFF;
        } else {
            Sce_actor_spawn_table(&St0B_area2_phase6_actor_tbl);
            if (Sce_flag_test(0x29) != 0) {
                area->step = 0xFF;
            } else {
                area->step = 1;
            }
        }
        break;
    case 1:
        if (Sce_flag_test(0x29) != 0) {
            Sce_event_start(0x27);
            area->step = 0xFF;
        }
        break;
    case 2:
        break;
    }
}

/* Area routine: spawns the area's table of actors once. */
void St0B_area2_phase7_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_spawn_table(&St0B_area2_phase6_actor_tbl);
        evp->step = 0xFF;
    }
}

/* Scene 0x21: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene21_main(SCENE_WORK *scene) {
    Scene21_step_tbl[scene->step](scene);
}

#include "stage_w6_scene0b.h"

/* Scene 0x21, step 0: holds the player, fades, reads file 0x7D from the disc, starts XA clip
 * 0x2000000D, spawns the scene's actors and sets the camera script and cue list going. The screen is
 * kept darkened by the level at Scene21_dark_level; pressing skip sets bit 0 of byte 0xA. */
void Scene21_cue_start(SCENE_WORK *scene) {
    void Cd_read_comb(s32);
    s32 Cd_read_sync2(void);
    extern s16 Screen_fade_state;
    extern u8 *Sce_camera_script;
    extern W6Scene100E8C Scene21_actor_tbl[];
    extern u8 Scene21_start_camera[];
    extern u8 Scene21_run_camera[];
    extern u8 Scene21_start_cue_list[];
    extern u8 Scene21_cue_tbl[];
    extern u8 Scene21_dark_level;
    void Obj_work_flag_change(s32, s32);
    void Screen_fade_start(s32);
    s32 Cd_xa_play(s32);
    s32 Cd_reading_check(void);
    s32 Sce_skip_check();
    void Sce_camera_start(s32, s32, s32);
    s32 Sce_actor_spawn(void *);
    void Sce_camera_move();
    void Sce_cue_update();
    void Sce_cue_reset(void);
    void Big_actor_free(s32);
    s32 Pl_control_take_try(struct PL_WORK2 *);
    void Scene21_area_change_seamless(s32, s32);
    void Scene21_screen_tile_draw(u8 r, u8 g, u8 b, u16 abr);
    u8 *player = (u8 *)&Player_work;

    switch (scene->substep) {
    case 0: {
        OBJ_WORK *part;

        Obj_work_flag_change(0x7E, 0x80);
        Sce_camera_start(0, 0, 0);
        scene->xA = 0x80;
        *(s32 *)((u8 *)&scene->timer) = 0;
        Sce_camera_script = Scene21_start_camera;
        scene->cue = Scene21_start_cue_list;
        Sce_actor_spawn((void *)&Scene21_actor_tbl[0]);
        part = scene->actors[0];
        part->act = 9;
        part->step = 0;
        Scene21_area_change_seamless(0, 0);
        scene->substep++;
        break;
    }
    case 1:
        if (Pl_control_take_try((struct PL_WORK2 *)player)) {
            ((PLAYER_WORK *)player)->mode = 3;
            ((PLAYER_WORK *)player)->act = 0;
            ((PLAYER_WORK *)player)->flags |= 1;
            ((PLAYER_WORK *)player)->control |= 0x10;
            scene->substep++;
        }
        break;
    case 2:
        Screen_fade_start(2);
        Cd_read_comb(0x7D);
        scene->substep++;
        break;
    case 3:
        if (Screen_fade_state == 0 && Cd_read_sync2() == 0) {
            Cd_xa_play(0x2000000D);
            Big_actor_free((s32)scene->actors[0]);
            Sce_actor_spawn((void *)&Scene21_actor_tbl[0]);
            Sce_actor_spawn((void *)&Scene21_actor_tbl[1]);
            Sce_actor_spawn((void *)&Scene21_actor_tbl[2]);
            scene->substep++;
        }
        break;
    case 4:
        if (Cd_reading_check()) {
            Sce_cue_reset();
            Sce_camera_script = Scene21_run_camera;
            scene->cue = Scene21_cue_tbl;
            scene->substep = 0;
            scene->xA &= 1;
            scene->step++;
        }
        break;
    }
    Scene21_screen_tile_draw(Scene21_dark_level, Scene21_dark_level, Scene21_dark_level, 2);
    if (Sce_skip_check()) {
        scene->xA |= 1;
    }
    Sce_camera_move();
    Sce_cue_update();
}

/* Runs the actor's handler and ends the state once it is done. */
void Scene21_cue_run(SCENE_WORK *actor) {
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

extern s16 Screen_fade_state;
extern u8 Camera_mode;
extern u8 Player_on_carrier;
void Cd_read_comb(s32);
s32 Cd_read_sync2(void);
void Obj_work_flag_change(s32, s32);
void Cd_xa_control(s32, s32, s32);
void Sce_camera_move();
void Sce_cue_update();
void Draw_scale_1();
void Camera_reset();
void Pl_control_return();
void Scene21_area_change_seamless(s32 tilted, s32 mode);
/* Scene 0x21, last step, after the fade: stops the XA sound, reads file 0x7E, resets the camera and
 * the player and asks for the change to area 2 at the boat's start place. Byte 0 = 0 ends the scene. */
void Scene21_end(SCENE_WORK *scene) {
    if (Screen_fade_state == 0) {
        switch (scene->substep) {
        case 0:
            Cd_xa_control(0, 1, 0);
            Obj_work_flag_change(0x7E, 0x80);
            Cd_read_comb(0x7E);
            scene->substep++;
            break;
        case 1:
            if (Cd_read_sync2() == 0) {
                Draw_scale_1();
                scene->substep++;
            }
            break;
        case 2:
            Camera_mode = 1;
            Camera_reset();
            Pl_control_return(&Player_work);
            Player_on_carrier = 0;
            *(u8 *)&Player_work |= 3;
            scene->substep++;
            break;
        case 3:
            Scene21_area_change_seamless(1, 2);
            scene->active = 0;
            break;
        }
    }
    if (scene->xA != 0) {
        Sce_camera_move();
        Sce_cue_update();
    }
}

void Scene21_screen_tile_draw(u8 r, u8 g, u8 b, u16 abr);
extern u8 Scene21_dark_level;

/* Cue of scene 0x21, shot 0 part 0: fades the picture in by lowering the darkness level by one a
 * frame; at frame 100 clears byte 0xD of the slot 0 actor. */
void Scene21_cue_0_0(SCENE_WORK *scene) {
    if (Scene21_dark_level != 0) {
        Scene21_screen_tile_draw(Scene21_dark_level, Scene21_dark_level, Scene21_dark_level, 2);
        Scene21_dark_level -= 1;
    }
    if (scene->cue_time == 0x64) {
        ((OBJ_WORK *)scene->actors[0])->xD = 0;
    }
}

/* Cue of scene 0x21, shot 0 part 1: slot 0 takes action 2; byte 0xD of the actors in slots 0, 1 and
 * 2 is cleared at frames 0, 40 and 50. */
void Scene21_cue_0_1(SCENE_WORK *scene) {
    switch (scene->cue_time) {
    case 0: {
        u8 *object = scene->actors[0];
        object[9] = 2;
        object[0xA] = 0;
        object[0xD] = 0;
        break;
    }
    case 0x28: {
        u8 *object = scene->actors[1];
        object[0xD] = 0;
        break;
    }
    case 0x32: {
        u8 *object = scene->actors[2];
        object[0xD] = 0;
        break;
    }
    }
}

void Actor_free(s32);
void Big_actor_free(s32);
void Scene21_area_change_seamless(s32, s32);

/* Cue of scene 0x21, shot 1 part 0: on its first frame frees the actors of slots 0 to 2 and asks for
 * the change to area 2. */
void Scene21_cue_1_0(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        Big_actor_free((s32)scene->actors[0]);
        Big_actor_free((s32)scene->actors[1]);
        Actor_free((s32)scene->actors[2]);
        Scene21_area_change_seamless(0, 2);
    }
}

/* Cue of scene 0x21, shot 1 part 1: at frame 30 spawns two effects of kind 5 at fixed points. */
void Scene21_cue_1_1(SCENE_WORK *scene) {
    EFFECT_WORK *effect;
    EFFECT_WORK *effect2;

    if (scene->cue_time == 0x1E) {
        effect = Effect_alloc();
        if (effect != NULL) {
            effect->flags = 1;
            effect->kind = 5;
            ((EFFECT05_WORK *)effect)->particle_kind = 5;
            ((EFFECT05_WORK *)effect)->color_type = 2;
            effect->x = -0x1068;
            effect->y = -0x1CF;
            ((EFFECT05_WORK *)effect)->is_particle = 0;
            effect->z = -0x15EF;
        }
        effect2 = Effect_alloc();
        if (effect2 != NULL) {
            effect2->flags = 1;
            effect2->kind = 5;
            ((EFFECT05_WORK *)effect2)->particle_kind = 5;
            ((EFFECT05_WORK *)effect2)->color_type = 2;
            effect2->x = -0x1068;
            effect2->y = -0x1CF;
            ((EFFECT05_WORK *)effect2)->is_particle = 0;
            effect2->z = -0x1630;
        }
    }
}

extern u8 Scene21_cue_1_2_actor_tbl[];
s32 Sce_actor_spawn(void *);

/* Cue of scene 0x21, shot 1 part 2: on its first frame spawns five scene actors. */
void Scene21_cue_1_2(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        Sce_actor_spawn((void *)Scene21_cue_1_2_actor_tbl);
        Sce_actor_spawn((void *)(Scene21_cue_1_2_actor_tbl + 0x14));
        Sce_actor_spawn((void *)(Scene21_cue_1_2_actor_tbl + 0x28));
        Sce_actor_spawn((void *)(Scene21_cue_1_2_actor_tbl + 0x3C));
        Sce_actor_spawn((void *)(Scene21_cue_1_2_actor_tbl + 0x50));
    }
}

#include "stage_w6_scene0b.h"
extern W6Scene100E8C Scene21_actor_tbl[];

/* Cue of scene 0x21, shot 2 part 0: frees the actors of slots 1 to 5, asks for the change to area 0,
 * then spawns the scene's three actors and gives them actions 3, 2 and 0. Byte 6 marks that as done. */
void Scene21_cue_2_0(SCENE_WORK *scene) {
    OBJ_WORK *part;
    OBJ_WORK *last;

    if (scene->cue_time == 0) {
        Big_actor_free((s32)scene->actors[1]);
        Actor_free((s32)scene->actors[2]);
        Actor_free((s32)scene->actors[3]);
        Actor_free((s32)scene->actors[4]);
        Actor_free((s32)scene->actors[5]);
        Scene21_area_change_seamless(0, 0);
        scene->cue_step = 0;
    }
    if (scene->cue_step == 0) {
        Sce_actor_spawn((void *)&Scene21_actor_tbl[0]);
        part = scene->actors[0];
        part->act = 3;
        part->step = 0;
        Sce_actor_spawn((void *)&Scene21_actor_tbl[1]);
        part = scene->actors[1];
        part->act = 2;
        part->step = 0;
        Sce_actor_spawn((void *)&Scene21_actor_tbl[2]);
        last = scene->actors[2];
        last->act = 0;
        last->step = 0;
        scene->cue_step++;
    }
}

/* Cue of scene 0x21, shot 2 part 1: at frame 10 clears byte 0xD of the slot 1 actor. */
void Scene21_cue_2_1(SCENE_WORK *scene) {
    if (scene->cue_time == 0xA) {
        ((OBJ_WORK *)scene->actors[1])->xD = 0;
    }
}

/* Cue of scene 0x21, shot 2 part 2: on its first frame the slot 0 actor takes action 5 and the slot
 * 1 actor action 4. */
void Scene21_cue_2_2(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        actor = (void *)scene->actors[0];
        actor->act = 5;
        actor->step = 0;
        ((OBJ_WORK *)scene->actors[1])->act = 4;
    }
}

/* Cue of scene 0x21, shot 2 part 3: the slot 0 actor takes actions 6, 7 and 8 at frames 0, 0x50 and
 * 0x104. */
void Scene21_cue_2_3(SCENE_WORK *scene)
{
    OBJ_WORK *actor;

    switch (scene->cue_time) {
    case 0:
        actor = scene->actors[0];
        actor->act = 6;
        actor->step = 0;
        break;
    case 0x50:
        actor = scene->actors[0];
        actor->act = 7;
        actor->step = 0;
        break;
    case 0x104:
        actor = scene->actors[0];
        actor->act = 8;
        actor->step = 0;
        break;
    }
}

/* Cue of scene 0x21, shot 2 part 4: on its first frame the slot 1 actor takes action 5. */
void Scene21_cue_2_4(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        actor = (void *)scene->actors[1];
        actor->act = 5;
        actor->step = 0;
    }
}

extern s16 Area_change_pos;
extern s16 Area_change_pos_y;
extern s16 Area_change_pos_z;
extern s16 Area_change_heading;
extern u8 Area_change_state;
extern u8 Area_change_stage_no;
extern u8 Area_change_area_no;
extern u8 Area_change_fade_in;
extern u8 Area_change_fade_out;

/* Asks for a change to area "mode" of stage 0xB with no fades: at the boat's start position and
 * heading if "tilted" is not 0, else at the origin. */
void Scene21_area_change_seamless(s32 tilted, s32 mode) {
    *(s8 *)&Area_change_state = -1;
    Area_change_stage_no = 0xB;
    Area_change_area_no = mode;
    Area_change_pos_from_list = 0;
    Area_change_fade_out = 0xFF;
    Area_change_fade_in = 0xFF;
    if (tilted != 0) {
        Area_change_pos = 0xA00;
        Area_change_pos_y = -0x262;
        Area_change_pos_z = -0x2000;
        Area_change_heading = 0x600;
    } else {
        Area_change_pos = 0;
        Area_change_pos_y = 0;
        Area_change_pos_z = 0;
        Area_change_heading = 0;
    }
}

#include "stage_w3_tag.h"
extern u8 *Draw_buf_now;
void SetDrawMode(void *, s32, s32, s32, void *);

/* Draws a half-transparent rectangle over the whole 320x240 screen in the colour
   (r, g, b), mixed by the console's blend mode abr (0 to 3). Lasts one frame. */
void Scene21_screen_tile_draw(u8 r, u8 g, u8 b, u16 abr) {
    TILE_PRIM *tile = *(u8 **)0x1F800070;
    u8 *mode;
    u8 *context;

    tile->word_count = 3;
    tile->prim_code = 0x60;
    tile->width = 0x140;
    tile->green = g;
    tile->screen_y = 0;
    tile->screen_x = 0;
    tile->height = 0xF0;
    tile->red = r;
    tile->blue = b;
    tile->prim_code |= 2;
    *(u8 **)0x1F800070 += 0x28;
    mode = *(u8 **)0x1F800070;
    SetDrawMode(mode, 0, 0, (abr << 5) | 0xF, 0);
    *(u8 **)0x1F800070 += 0x28;
    context = Draw_buf_now;
    ((W3Tag *)tile)->addr = ((W3Tag *)(context + 0x74))->addr;
    ((W3Tag *)(context + 0x74))->addr = (u32)tile;
    ((W3Tag *)mode)->addr = ((W3Tag *)(context + 0x74))->addr;
    ((W3Tag *)(context + 0x74))->addr = (u32)mode;
}

/* Scene 0x23: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene23_main(SCENE_WORK *scene) {
    Scene23_step_tbl[scene->step](scene);
}

RODATA_FILE(01);
/* Scene 0x23, step 0: frees the objects of the area, takes the camera, asks for a seamless change
   to area 4, holds the player in mode 3, then spawns three actors, starts XA clip 0x2000000C and,
   once the drive is reading, hands the scene its cue list and camera script. Scene byte 0xA: bit
   0x80 blocks skipping, bit 0 records a skip. */
void Scene23_cue_start(void *arg) {
    extern u8 *Sce_camera_script;
    extern u8 Scene23_start_actor_tbl[];
    extern u8 Scene23_start_camera[];
    extern u8 Scene23_camera_script[];
    extern u8 Scene23_wait_cue_tbl[];
    extern u8 Scene23_cue_tbl[];
    extern void Screen_fade_start(s32);
    extern s32 Cd_xa_play(s32);
    extern s32 Cd_reading_check(void);
    extern s32 Sce_skip_check();
    extern void Sce_camera_start(s32, s32, s32);
    extern s32 Sce_cue_reset();
    extern s32 Pl_control_take_try(struct PL_WORK2 *);
    extern void Scene23_area_change_seamless(s32 mode);
    SCENE_WORK *scene = arg;
    u8 *player = (u8 *)&Player_work;

    switch (scene->substep) {
    case 0:
        Obj_work_flag_change(0x7E, 0x80);
        Sce_camera_start(0, 0, 0);
        scene->xA = 0x80;
        *(s32 *)((u8 *)&scene->timer) = 0;
        Sce_camera_script = Scene23_start_camera;
        scene->cue = Scene23_wait_cue_tbl;
        Scene23_area_change_seamless(4);
        Cd_read_comb(0x7F);
        scene->substep++;
        break;
    case 1:
        if (Pl_control_take_try((struct PL_WORK2 *)player) != 0) {
            ((PLAYER_WORK *)player)->mode = 3;
            ((PLAYER_WORK *)player)->act = 0;
            ((PLAYER_WORK *)player)->flags &= 0xFC;
            ((PLAYER_WORK *)player)->control |= 0x10;
            scene->substep++;
        }
        break;
    case 2:
        ((PLAYER_WORK *)player)->act++;
        scene->substep++;
        break;
    case 3:
        if (Cd_read_sync2() == 0) {
            Sce_actor_spawn((void *)Scene23_start_actor_tbl);
            Sce_actor_spawn((void *)(Scene23_start_actor_tbl + 0x14));
            Sce_actor_spawn((void *)(Scene23_start_actor_tbl + 0x28));
            Cd_xa_play(0x2000000C);
            scene->substep++;
        }
        break;
    case 4:
        if (Cd_reading_check() != 0) {
            Screen_fade_start(2);
            Sce_cue_reset();
            Sce_camera_script = Scene23_camera_script;
            scene->cue = Scene23_cue_tbl;
            scene->substep++;
        }
        break;
    case 5:
        if (Screen_fade_state == 0) {
            scene->substep = 0;
            scene->cue_step = 0;
            scene->x7 = 0;
            scene->xA &= 1;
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
s32 Sce_skip_check();

/* Scene 0x23, step 1: runs the current cue's routine until the cue list ends (shot 0xFF in scene
   byte 8), a skip is asked outside shot 2, or byte 0xA says one was asked earlier; then starts a
   fade and goes to step 2. */
void Scene23_cue_run(SCENE_WORK *scene) {
    if (scene->shot == 0xFF) {
        Screen_fade_start(0xA);
        scene->substep = 0;
        scene->step++;
    } else {
        (*(void (**)(u8 *))(scene->cue + 4))(scene);
        if (scene->shot != 2 && Sce_skip_check() != 0) {
            Screen_fade_start(8);
            scene->substep = 0;
            scene->step++;
        } else if (scene->xA == 1) {
            Screen_fade_start(8);
            scene->substep = 0;
            scene->step++;
        }
    }
    Sce_camera_move();
    Sce_cue_update();
}

extern u8 Game_pl_control_mode;
void Sce_phase_advance();

/* Scene 0x23, step 2: once the fade is done, stops the XA sound, frees the objects, resets camera
   and player, asks for a change to stage 0x0B area 2, advances the story phase and ends the scene.
   After a skip (byte 0xA non-zero) the camera and cues keep running meanwhile. */
void Scene23_end(SCENE_WORK *scene) {
    PLAYER_WORK *player;

    if (Screen_fade_state == 0) {
        switch (scene->substep) {
        case 0:
            Cd_xa_control(0, 1, 0);
            Obj_work_flag_change(0x7E, 0x80);
            scene->substep++;
            break;
        case 1:
            Draw_scale_1();
            Camera_mode = 1;
            Camera_reset();
            Pl_control_return((u8 *)&Player_work);
            scene->substep++;
            break;
        case 2:
            Area_change_state = 2;
            Area_change_stage_no = 0xB;
            Area_change_pos = -0x200;
            Area_change_pos_y = -0x101;
            Area_change_pos_z = -0x300;
            Area_change_area_no = 2;
            Area_change_heading = 0x800;
            Area_change_pos_from_list = 0;
            Area_change_fade_out = 0xFF;
            Area_change_fade_in = 2;
            Player_on_carrier = 0;
            Game_pl_control_mode = 0;
            player = (u8 *)&Player_work;
            player->flags |= 3;
            Sce_phase_advance();
            scene->active = 0;
            break;
        }
    }
    if (scene->xA != 0) {
        Sce_camera_move();
        Sce_cue_update();
    }
}

extern s16 Scene23_shake_y_tbl[];
extern s32 Sce_camera_origin_y;

/* Cue 0 of shot 0 in scene 0x23. At frame 0x1E clears byte 0xD of the slot 0, 1 and 6 actors and
   starts the camera shake (scene byte 6); from frame 0x23 on, three spells (byte 7) lay a
   half-transparent subtracting grey tile over the screen. */
void Scene23_cue_0_0(SCENE_WORK *scene) {
    switch (scene->cue_time) {
    case 0x1E:
        scene->actors[0][0xD] = 0;
        scene->actors[1][0xD] = 0;
        scene->actors[6][0xD] = 0;
        scene->cue_step++;
        break;
    case 0x23:
    case 0x3A:
    case 0x3E:
        scene->x7++;
        break;
    case 0x37:
    case 0x3B:
    case 0x3F:
        scene->x7 = 0;
        break;
    }
    if (scene->cue_step != 0) {
        Sce_camera_origin_y = Scene23_shake_y_tbl[*(u16 *)0x1F800002 & 3] << 16;
    }
    if (scene->x7 != 0) {
        Scene23_screen_tile_draw(0x80, 0x80, 0x80, 2);
    }
}

extern s16 Scene23_shake_small_y_tbl[];

/* Cue 1 of shot 0 in scene 0x23. Frame 0: stops the shake and sets the slot 0 actor to action 2.
   Shakes the height of the camera's target from frame 0xB4 until 0xFA. */
void Scene23_cue_0_1(SCENE_WORK *scene) {
    u8 *object;

    switch (scene->cue_time) {
    case 0:
        scene->cue_step = 0;
        Sce_camera_origin_y = 0;
        object = *scene->actors;
        object[9] = 2;
        object[0xA] = 0;
        object[0xD] = 0;
        break;
    case 0xB4:
        scene->cue_step++;
        break;
    case 0xFA:
        scene->cue_step = 0;
        Sce_camera_origin_y = 0;
        break;
    }
    if (scene->cue_step != 0) {
        Sce_camera_origin_y = Scene23_shake_small_y_tbl[*(u16 *)0x1F800002 & 3] << 0x10;
    }
}

/* Cue 2 of shot 0 in scene 0x23: on its first frame sets the slot 1 actor to action 2. */
void Scene23_cue_0_2(SCENE_WORK *scene) {
    OBJ_WORK *object;

    if (scene->cue_time == 0) {
        object = (void *)scene->actors[1];
        object->act = 0x2;
        object->step = 0;
        object->xD = 0;
    }
}

/* Cue 3 of shot 0 in scene 0x23: on its first frame sets the slot 6 actor to action 2. */
void Scene23_cue_0_3(SCENE_WORK *scene) {
    OBJ_WORK *object;

    if (scene->cue_time == 0) {
        object = (void *)scene->actors[6];
        object->act = 0x2;
        object->step = 0;
        object->xD = 0;
    }
}

/* Cue 4 of shot 0 in scene 0x23: on its first frame sets the slot 0 actor to action 3. */
void Scene23_cue_0_4(SCENE_WORK *scene) {
    OBJ_WORK *object;

    if (scene->cue_time == 0) {
        object = (void *)scene->actors[0];
        object->act = 0x3;
        object->step = 0;
        object->xD = 0;
    }
}

/* Cue 5 of shot 0 in scene 0x23: on its first frame sets the slot 0 actor to action 4. */
void Scene23_cue_0_5(SCENE_WORK *scene) {
    OBJ_WORK *object;

    if (scene->cue_time == 0) {
        object = (void *)scene->actors[0];
        object->act = 0x4;
        object->step = 0;
        object->xD = 0;
    }
}

void Screen_fade_start(s32);
s32 Sce_actor_spawn(void *);
void Scene23_area_change_seamless(s32 mode);
void Scene23_blast_spawn(void *arg);
extern s32 Scene23_cue_1_0_spawn;

/* Cue 0 of shot 1 in scene 0x23. First frame: frees the slot 0, 1 and 6 actors, spawns a big actor
   0x0C in slot 0 with action 2 and asks for area 5. Sets off blasts all through; starts screen fade
   0xE at frame 0x46. */
void Scene23_cue_1_0(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        Big_actor_free((s32)scene->actors[0]);
        Big_actor_free((s32)scene->actors[1]);
        Actor_free((s32)scene->actors[6]);
        Sce_actor_spawn(&Scene23_cue_1_0_spawn);
        ((OBJ_WORK *)scene->actors[0])->act = 2;
        Scene23_area_change_seamless(5);
    }
    if (scene->cue_time == 0x46) {
        Screen_fade_start(0xE);
    }
    Scene23_blast_spawn(scene);
}

extern u8 Scene23_start_actor_tbl[];
extern u8 Scene23_cue_4_0_actor_tbl[];
extern u8 Scene23_cue_6_0_actor_tbl[];
s32 Cd_xa_play(s32);
void Sce_cue_next();
void Shot_free(void *work);
s32 Cd_reading_check(void);
s32 Sce_skip_check(void);

/* Cue 0 of shot 2 in scene 0x23 (no set length). Frees the slot 0 actor and other objects, loads
   packed file 0x80 and starts XA clip 0x20000010; skipping is blocked until the actors for slots 0
   to 3, 5 and 6 are spawned at frame 0x14. At frame 0x1F4 takes the next cue, frees them, spawns
   the slot 0 big actor again and asks for area 1. */
void Scene23_cue_2_0(SCENE_WORK *scene) {
    s32 i;

    switch (scene->substep) {
    case 0:
        if (Screen_fade_state == 0) {
            Cd_xa_control(0, 1, 0);
            Big_actor_free((s32)scene->actors[0]);
            Obj_work_flag_change(0x7E, 0x80);
            scene->xA = 0x80;
            Screen_fade_start(7);
            Cd_read_comb(0x80);
            scene->substep++;
        }
        break;
    case 1:
        if (Cd_read_sync2() == 0 && Screen_fade_state == 0) {
            Cd_xa_play(0x20000010);
            scene->cue_time = 0;
            scene->substep++;
        }
        break;
    case 2:
        if (Cd_reading_check() != 0) {
            if (scene->cue_time == 0x14) {
                for (i = 0; i < 4; i++) {
                    Sce_actor_spawn((void *)(Scene23_cue_4_0_actor_tbl + i * 0x14));
                }
                Sce_actor_spawn((void *)Scene23_cue_6_0_actor_tbl);
                Sce_actor_spawn((void *)(Scene23_cue_6_0_actor_tbl + 0x8C));
                scene->xA &= 1;
                scene->substep++;
            }
        } else {
            scene->cue_time = 0;
        }
        break;
    case 3:
        if (scene->cue_time == 0x1F4) {
            scene->substep = 0;
            Sce_cue_next();
            for (i = 0; i < 4; i++) {
                Actor_free(*(s32 *)((u8 *)scene + i * 4 + 0x24));
            }
            Actor_free((s32)scene->actors[6]);
            Shot_free((void *)scene->actors[5]);
            Sce_actor_spawn((void *)Scene23_start_actor_tbl);
            Scene23_area_change_seamless(1);
        }
        break;
    }
    if (Sce_skip_check() != 0) {
        scene->xA |= 1;
    }
}

s32 Sce_actor_spawn(void *);
extern s32 Scene23_cue_3_0_spawn;

/* Cue 0 of shot 3 in scene 0x23: at frame 0x96 clears byte 0xD of the slot 0 actor; at 0xB4 spawns
   the big actor of slot 1. */
void Scene23_cue_3_0(SCENE_WORK *scene) {
    s32 time;

    time = scene->cue_time;
    switch (time) {                              /* irregular */
    case 0x96:
        ((OBJ_WORK *)scene->actors[0])->xD = 0;
        return;
    case 0xB4:
        Sce_actor_spawn(&Scene23_cue_3_0_spawn);
        return;
    }
}

/* Cue 1 of shot 3 in scene 0x23: on its first frame adds 1 to byte 0xD of the slot 0 actor. */
void Scene23_cue_3_1(SCENE_WORK *scene) {
    OBJ_WORK *object;

    if (scene->cue_time == 0) {
        object = (void *)scene->actors[0];
        object->xD++;
    }
}

/* Cue 0 of shot 4 in scene 0x23: on its first frame frees the two big actors of slots 0 and 1,
   spawns the actors of slots 0 and 6 and the shot of slot 5, and asks for area 5. */
void Scene23_cue_4_0(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        Big_actor_free((s32)scene->actors[0]);
        Big_actor_free((s32)scene->actors[1]);
        Sce_actor_spawn((void *)Scene23_cue_4_0_actor_tbl);
        Sce_actor_spawn((void *)(Scene23_cue_4_0_actor_tbl - 0x28));
        Sce_actor_spawn((void *)(Scene23_cue_4_0_actor_tbl + 0x64));
        Scene23_area_change_seamless(5);
    }
}

/* Cue 0 of shot 5 in scene 0x23: on its first frame frees the slot 0, 5 and 6 objects, spawns the
   big actors of slots 0 and 1 again and asks for area 1. */
void Scene23_cue_5_0(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        Actor_free((s32)scene->actors[6]);
        Shot_free((void *)scene->actors[5]);
        Actor_free((s32)scene->actors[0]);
        Sce_actor_spawn((void *)Scene23_start_actor_tbl);
        Sce_actor_spawn((void *)(Scene23_start_actor_tbl + 0x14));
        Scene23_area_change_seamless(1);
    }
}

/* Cue 1 of shot 5 in scene 0x23. First frame: slot 0 actor to action 7 and 1 added to its byte 0xD.
   Frame 0x1E: clears byte 0xD of the slot 1 actor. */
void Scene23_cue_5_1(SCENE_WORK *scene) {
    OBJ_WORK *object;

    if (scene->cue_time == 0) {
        ((OBJ_WORK *)scene->actors[0])->act = 7;
        object = (void *)scene->actors[0];
        object->xD++;
    }
    if (scene->cue_time == 0x1E) {
        ((OBJ_WORK *)scene->actors[1])->xD = 0;
    }
}

/* Cue 0 of shot 6 in scene 0x23: on its first frame frees the two big actors, spawns the slot 6
   actor, the slot 5 shot and five actors in slots 0 to 4, and asks for area 5. */
void Scene23_cue_6_0(SCENE_WORK *scene) {
    s32 i;
    u8 *entry;

    if (scene->cue_time == 0) {
        Big_actor_free((s32)scene->actors[0]);
        Big_actor_free((s32)scene->actors[1]);
        Sce_actor_spawn(Scene23_cue_6_0_actor_tbl);
        Sce_actor_spawn(Scene23_cue_6_0_actor_tbl + 0x8C);
        for (i = 0, entry = Scene23_cue_6_0_actor_tbl + 0x28; i < 5; i++, entry += 0x14) {
            Sce_actor_spawn(entry);
        }
        Scene23_area_change_seamless(5);
    }
}

/* Asks for a seamless change (state -1, no fades) to the given area of stage 0x0B, at position and
   heading 0. Scene 0x23 moves between areas with it. */
void Scene23_area_change_seamless(s32 area) {
    Area_change_stage_no = 0xB;
    *(s8 *)&Area_change_state = -1;
    Area_change_area_no = area;
    Area_change_pos_from_list = 0;
    Area_change_pos = 0;
    Area_change_pos_y = 0;
    Area_change_pos_z = 0;
    Area_change_heading = 0;
    Area_change_fade_out = 0xFF;
    Area_change_fade_in = 0xFF;
}

/* Draws a half-transparent rectangle over the whole 320x240 screen in the colour
   (r, g, b), mixed by the console's blend mode abr (0 to 3). Lasts one frame. */
void Scene23_screen_tile_draw(u8 r, u8 g, u8 b, u16 abr) {
    TILE_PRIM *tile = *(u8 **)0x1F800070;
    u8 *mode;
    u8 *context;

    tile->word_count = 3;
    tile->prim_code = 0x60;
    tile->width = 0x140;
    tile->green = g;
    tile->screen_y = 0;
    tile->screen_x = 0;
    tile->height = 0xF0;
    tile->red = r;
    tile->blue = b;
    tile->prim_code |= 2;
    *(u8 **)0x1F800070 += 0x28;
    mode = *(u8 **)0x1F800070;
    SetDrawMode(mode, 0, 0, (abr << 5) | 0xF, 0);
    *(u8 **)0x1F800070 += 0x28;
    context = Draw_buf_now;
    ((W3Tag *)tile)->addr = ((W3Tag *)(context + 0x74))->addr;
    ((W3Tag *)(context + 0x74))->addr = (u32)tile;
    ((W3Tag *)mode)->addr = ((W3Tag *)(context + 0x74))->addr;
    ((W3Tag *)(context + 0x74))->addr = (u32)mode;
}

RODATA_WORDS(Scene23_blast_spot_tbl, "0xFF9CFF48, 0x0000FE0C, 0xFD440064, 0x000000C8, 0xFF8800DC, 0x0000FFF6, 0xFF38FF4C, 0x000000FA, 0xFF6A0082, 0x0000FED4, 0xFE5CFF24, 0x0000FF24, 0xFE70FF38, 0x0000FED4, 0xFCE0FFD7, 0x00000078");
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Spot_80101FB4;

typedef struct {
    Spot_80101FB4 at[8];
} Spots_80101FB4;

typedef struct {
    u8 active;
    u8 pad01;
    u8 kind;
    u8 variant;
    u8 step;
    u8 pad05[7];
    u8 frame;
    u8 size;
    u8 pad0E[0x2A];
    s16 x;
    s16 y;
    s16 z;
} Effect_80101FB4;

typedef struct {
    u8 pad00[0x10];
    s32 time;
} Scene_80101FB4;

/* Blasts of scene 0x23, by the cue clock: on the listed frames one of size 0 at a place picked at
   random from eight (x, y and z each drawn separately); on frames 20 to 76 of the first group also
   one of size 3 near a place from a list. */
void Scene23_blast_spawn(void *arg) {
    extern Spots_80101FB4 Scene23_blast_spot_tbl;
    extern Spot_80101FB4 Scene23_blast_tbl[];
    u8 *Effect_alloc(void);
    s32 rand(void);
    Scene_80101FB4 *scene = arg;
    Spots_80101FB4 spots = Scene23_blast_spot_tbl;
    Effect_80101FB4 *effect;

    switch (scene->time) {
    case 20:
    case 28:
    case 36:
    case 40:
    case 48:
    case 56:
    case 60:
    case 68:
    case 76:
        effect = (Effect_80101FB4 *)Effect_alloc();
        if (effect != NULL) {
            effect->active = 5;
            effect->kind = 0x80;
            effect->variant = 0x41;
            effect->step = 0;
            effect->frame = 0;
            effect->size = 3;
            effect->x = Scene23_blast_tbl[scene->time / 20 - 1].x + (rand() & 0x1F);
            effect->y = Scene23_blast_tbl[scene->time / 20 - 1].y + (rand() & 0x1F);
            effect->z = Scene23_blast_tbl[scene->time / 20 - 1].z - 0x1F;
        }
    case 10:
    case 30:
    case 52:
    case 70:
    case 80:
    case 88:
        effect = (Effect_80101FB4 *)Effect_alloc();
        if (effect != NULL) {
            effect->active = 5;
            effect->kind = 0x80;
            effect->step = 0;
            effect->variant = 0x40;
            effect->frame = 0;
            effect->size = 0;
            effect->x = spots.at[rand() & 7].x;
            effect->y = spots.at[rand() & 7].y;
            effect->z = spots.at[rand() & 7].z;
        }
        break;
    }
}

/* Scene 0x26: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene26_main(SCENE_WORK *scene) {
    Scene26_step_tbl[scene->step](scene);
}

s32 Pl_control_take_try(struct PL_WORK2 *);
extern u8 Player_mode;
extern u8 Player_action;
extern u8 *Sce_camera_script;
void Sce_camera_start(s32, s32, s32);
extern s32 Scene26_start_shot;
extern u8 Scene26_camera_script[];
extern u8 Scene26_cue_tbl[];
extern u8 Scene26_start_camera[];
extern u8 Scene26_start_cue_list[];
extern s16 Scene26_slot0_speed;

/* Scene 0x26, step 0: waits until the player can be taken (mode 3), spawns a shot (kind 0x12,
   variant 4) into slot 0 and starts XA clip 0x20010008, shows a first view, and after the fade sets
   the camera script and cue list the next step plays. */
void Scene26_cue_start(SCENE_WORK *scene) {
    u8 *player = (u8 *)&Player_work;
    u8 *shot;

    switch (scene->substep) {
    case 0:
        if (Pl_control_take_try((struct PL_WORK2 *)player) != 0) {
            Player_mode = 3;
            Player_action = 0;
            ((PLAYER_WORK *)player)->flags &= 0xFD;
            scene->substep++;
            Scene26_slot0_speed = 0x190;
        }
        break;
    case 1:
        Obj_work_flag_change(0x56, 0x80);
        shot = (u8 *)Sce_actor_spawn(&Scene26_start_shot);
        shot[6] &= 0xDF;
        Cd_xa_play((s32)0x20010008);
        scene->substep++;
        break;
    case 2:
        Sce_camera_start(0, 0, 0);
        *(s32 *)((u8 *)&scene->timer) = 0;
        Sce_camera_script = Scene26_start_camera;
        scene->cue = Scene26_start_cue_list;
        Screen_fade_start((s32)2);
        Sce_camera_move();
        Sce_cue_update();
        scene->substep++;
    case 3:
        Sce_camera_move();
        Sce_cue_update();
        if (Screen_fade_state == 0) {
            Sce_camera_script = Scene26_camera_script;
            scene->cue = Scene26_cue_tbl;
            scene->substep = 0;
            scene->cue_step = 0;
            scene->x7 = 0;
            scene->step++;
        }
        break;
    }
}

/* Scene 0x26, step 1: runs the current cue's routine; a skip starts a fade and goes to step 2.
   When the cue list ends (shot 0xFF) goes straight to step 3. */
void Scene26_cue_run(SCENE_WORK *scene) {
    u8 flags;

    if (scene->shot != 0xFF) {
        (*(void (**)(u8 *))(scene->cue + 4))(scene);
        if (Sce_skip_check() != 0) {
            flags = scene->xA;
            if (!(flags & 0x80)) {
                scene->xA = flags | 1;
                Screen_fade_start(0xA);
                scene->substep = 0;
                scene->step++;
            }
        }
    } else {
        scene->substep = 0;
        scene->step += 2;
    }
    Sce_camera_move();
    Sce_cue_update();
}

void Sce_camera_move();
void Sce_cue_update();
extern s16 Screen_fade_state;

/* Scene 0x26, step 2 (reached by skipping): keeps the cue running until the screen fade is over. */
void Scene26_fade_wait(SCENE_WORK *scene) {
    if (scene->shot != 0xFF) {
        ((SCENE_CUE *)scene->cue)->run();
    }
    if (Screen_fade_state == 0) {
        scene->step++;
    }
    Sce_camera_move();
    Sce_cue_update();
}

s32 Sce_flag_off(s32);

/* Scene 0x26, step 3: after the fade frees objects, resets player and camera, stops the XA sound,
   then asks for a change to stage 0x0D area 0, clears story flag 0x1F and ends the scene. */
void Scene26_end(SCENE_WORK *scene)
{
    switch (scene->substep) {
    case 0:
        scene->substep++;
        break;
    case 1:
        if (Screen_fade_state == 0) {
            Obj_work_flag_change(0x56, 0x80);
            if (scene->xA & 1) {
                Draw_scale_1();
            }
            Sce_cue_next();
            Pl_control_return(&Player_work);
            Camera_mode = 1;
            Camera_reset();
            Cd_xa_control(0, 1, 0);
            scene->substep++;
        }
        break;
    case 2:
        Area_change_state = 2;
        Area_change_stage_no = 0xD;
        Area_change_area_no = 0;
        Area_change_pos = 0x708;
        Area_change_pos_y = -0x81;
        Area_change_pos_z = -0x28;
        Area_change_heading = 0;
        Area_change_pos_from_list = 0;
        Area_change_fade_out = 0xFF;
        Area_change_fade_in = 2;
        Player_on_carrier = 0;
        Game_pl_control_mode = 0;
        *(u8 *)&Player_work |= 3;
        Sce_flag_off(0x1F);
        scene->active = 0;
        break;
    }
}

void Sce_cue_next();

/* Moves on to the next scene cue at once. No cue list or call that reaches it was found. */
void Scene26_cue_0_0(void) {
    Sce_cue_next();
}

void Vec_offset_by_heading(void *, s32, s32, s32, s32);
void Vec_fixed_to_short(void *, void *);

/* Cue routine of scene 0x26: moves the slot 0 object along its heading at a shared speed, which
   first drops by 8 a frame to about 0xC8 and, from cue frame 0x74, rises by 0x10 a frame to 0x3C0.
   Scene byte 6 holds which of the two it is. */
void Scene26_cue_slot0_drive(SCENE_WORK *scene) {
    SHOT12_WORK *object = scene->actors[0];
    u8 offset[0x10];
    u8 moved[0x8];
    s32 speed;

    switch (scene->cue_step) {
    case 0:
        speed = Scene26_slot0_speed;
        if (speed < 0xC9) {
            if (scene->cue_time >= 0x74) {
                scene->cue_step++;
            }
        } else {
            Scene26_slot0_speed = Scene26_slot0_speed - 8;
        }
        break;
    case 1:
        speed = Scene26_slot0_speed;
        if (speed < 0x3C0) {
            Scene26_slot0_speed = Scene26_slot0_speed + 0x10;
        }
        break;
    }
    Vec_offset_by_heading(offset, object->heading, Scene26_slot0_speed, 0, 0);
    Vec_fixed_to_short(offset, moved);
    *(s16 *)((u8 *)&object->x) += *(u16 *)(moved + 0);
    object->z += *(u16 *)(moved + 4);
}

/* Last cue routine of scene 0x26: two frames on starts screen fade 0xA and takes the next cue when
   it is done, moving the slot 0 object on at the speed the earlier cues left. */
void Scene26_cue_0_4(SCENE_WORK *scene) {
    u8 step = scene->cue_step;
    SHOT12_WORK *object = scene->actors[0];
    s16 offset[8];
    u16 move[4];

    switch (step) {
    case 0:
    case 1:
        scene->cue_step = step + 1;
        break;
    case 2:
        Screen_fade_start(0xA);
        scene->cue_step++;
        break;
    case 3:
        if (Screen_fade_state == 0) {
            Sce_cue_next();
        }
        break;
    }
    Vec_offset_by_heading(offset, object->heading, Scene26_slot0_speed, 0, 0);
    Vec_fixed_to_short(offset, move);
    object->x += move[0];
    object->z += move[2];
}

extern void (*Big_actor09_r8_act_tbl[])(u8 *);

/* Runs the action (byte 9), steps the animation unless byte 0xD is set, then steps the two face
 * tracks kept at 0x4E0. */
void Big_actor09_r8_main(OBJ_WORK *actor) {
    WideFaceAnim *face = (WideFaceAnim *)((u8 *)actor + 0x4E0);

    Big_actor09_r8_act_tbl[actor->act](actor);
    if ((s8)actor->xD == 0) {
        Obj_anim_step((UpdateActor *)actor);
    }
    Big_actor09_r8_face_step(actor, face);
}

extern u8 Scene_shot;
void Obj_model_set(s32, s32);
void Big_actor09_r8_face_set(s32 unused, ChannelPair *channels, s32 index);

/* Action 0: loads the model and, by the scene's shot (0, 3 or 5), picks the animation, the face and the next
   action (1, 3 or 4); shots 3 and 5 also set the position. It raises byte 0xD, which holds the animation
   still. */
void Big_actor09_r8_act_init(OBJ_WORK *actor) {
    ChannelPair *face;

    *(s32 *)&actor->scale_x = 0x2000200;
    *(s32 *)&actor->scale_z = 0x42100200;
    actor->flags |= 2;
    Obj_model_set((s32)actor, (s32)(&actor->variant));
    face = (ChannelPair *)((u8 *)actor + 0x4E0);
    switch (Scene_shot) {
    case 0:
        Obj_anim_set(actor, 8, 0);
        Big_actor09_r8_face_set((s32)actor, face, 3);
        actor->act = 1;
        break;
    case 3:
        Obj_anim_set(actor, 0xA, 0);
        Big_actor09_r8_face_set((s32)actor, face, 4);
        actor->x = 0x104;
        actor->y = 0x14;
        actor->z = 0xD2;
        actor->act = 3;
        break;
    case 5:
        Obj_anim_set(actor, 0xB, 0);
        Big_actor09_r8_face_set((s32)actor, face, 7);
        actor->x = 0x104;
        actor->y = 0x14;
        actor->z = 0xD2;
        actor->act = 4;
        break;
    }
    actor->step = 0;
    actor->xD++;
}

extern s32 Scene_cue_time;

/* Action 1: sets animation 8 with face 3, then face 0 at cue time 0x1E. */
void Big_actor09_r8_act1(OBJ_WORK *actor) {
    ChannelPair *face = (ChannelPair *)((u8 *)actor + 0x4E0);

    if (actor->step == 0) {
        Obj_anim_set(actor, 8, 0);
        Big_actor09_r8_face_set((s32)actor, face, 3);
        actor->step++;
    }
    if (Scene_cue_time == 0x1E) {
        Big_actor09_r8_face_set((s32)actor, face, 0);
    }
}

extern s32 Scene_cue_time;
/* Action 2: sets animation 9 with face 1, then face 2 at cue time 0x19 and face 5 at cue time 0x91. */
void Big_actor09_r8_act2(OBJ_WORK *actor) {
    ChannelPair *face = (ChannelPair *)((u8 *)actor + 0x4E0);

    if (actor->step == 0) {
        Obj_anim_set(actor, 9, 0);
        Big_actor09_r8_face_set((s32)actor, face, 1);
        actor->step++;
    }
    if (Scene_cue_time == 0x19) {
        Big_actor09_r8_face_set((s32)actor, face, 2);
    }
    if (Scene_cue_time == 0x91) {
        Big_actor09_r8_face_set((s32)actor, face, 5);
    }
}

void Big_actor09_r8_face_set(s32, ChannelPair *, s32);

/* Action 3: sets animation 0xA, then changes the face at set cue times; cue time 1 also clears byte 0xD so
   that the animation runs. */
void Big_actor09_r8_act3(OBJ_WORK *actor) {
    ChannelPair *face = (ChannelPair *)((u8 *)actor + 0x4E0);

    if (actor->step == 0) {
        Obj_anim_set(actor, 0xA, 0);
        actor->step++;
    }
    switch (Scene_cue_time) {
    case 1:
        Big_actor09_r8_face_set((s32)actor, face, 4);
        actor->xD = 0;
        break;
    case 0x55:
        Big_actor09_r8_face_set((s32)actor, face, 4);
        break;
    case 0x48:
        Big_actor09_r8_face_set((s32)actor, face, 6);
        break;
    case 0xAA:
        Big_actor09_r8_face_set((s32)actor, face, 6);
        break;
    }
}

extern u8 Scene_part;

/* Action 4: sets animation 0xB with face 7; in part 1 of the shot it goes to face 8 and then face 9 at set
   cue times. */
void Big_actor09_r8_act4(OBJ_WORK *actor) {
    ChannelPair *face = (ChannelPair *)((u8 *)actor + 0x4E0);

    if (actor->step == 0) {
        Obj_anim_set(actor, 0xB, 0);
        Big_actor09_r8_face_set((s32)actor, face, 7);
        actor->step++;
    }
    if (Scene_part == 1) {
        switch (Scene_cue_time) {
        case 0x20:
            Big_actor09_r8_face_set((s32)actor, face, 8);
            break;
        case 0x12C:
            Big_actor09_r8_face_set((s32)actor, face, 9);
            break;
        case 0x15E:
            Big_actor09_r8_face_set((s32)actor, face, 9);
            break;
        }
    }
}

extern s32 Big_actor09_r8_first_face_tbl[];
extern s32 Big_actor09_r8_second_face_tbl[];

/* Starts face script pair N: rewinds both tracks and points them at entry N of the two script
 * tables. The first argument is not used. */
void Big_actor09_r8_face_set(s32 unused, ChannelPair *face, s32 script_no) {
    face->first.timer = 0;
    face->first.step = 0;
    face->second.timer = 0;
    face->second.step = 0;
    face->second.current = -1;
    face->first.current = -1;
    face->firstScript = Big_actor09_r8_first_face_tbl[script_no];
    face->secondScript = Big_actor09_r8_second_face_tbl[script_no];
}

s32 Uv_cell_offset(s32, s32, s32, s32);
void Model_part_uv_copy(void *, s32, s32);

/* Steps the face's two picture lists by one entry (0x3FFF holds the last one, 0x7FFF starts again). For each
   picture that changed it writes the texture coordinates of model part 0xF (first list) or 0x11 (second): those
   of part 0x10 or 0x12 moved to the picture's cell. */
void Big_actor09_r8_face_step(OBJ_WORK *actor, WideFaceAnim *face) {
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
        Model_part_uv_copy(actor->model, 0x10000F,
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
        Model_part_uv_copy(actor->model, 0x120011,
                      Uv_cell_offset(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

extern void (*Big_actor09_r9_act_tbl[])(u8 *);

/* Runs the action (byte 9), steps the animation unless byte 0xD is set, then steps the two face
 * tracks kept at 0x4E0. */
void Big_actor09_r9_main(OBJ_WORK *actor) {
    WideFaceAnim *face = (WideFaceAnim *)((u8 *)actor + 0x4E0);

    Big_actor09_r9_act_tbl[actor->act](actor);
    if ((s8)actor->xD == 0) {
        Obj_anim_step((UpdateActor *)actor);
    }
    Big_actor09_r9_face_step(actor, face);
}

/* Action 0: loads the model, sets animation 1 and face 0 and goes to action 1. It raises byte 0xD, which
   holds the animation still. */
void Big_actor09_r9_act_init(OBJ_WORK *actor) {
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x42100200;
    actor->flags = (u8) (actor->flags | 2);
    Obj_model_set((s32) actor, 0);
    Obj_anim_set(actor, 1, 0);
    Big_actor09_r9_face_set((s32) actor, (u8 *)actor + 0x4E0, 0);
    actor->act = 1;
    actor->step = 0;
    actor->xD++;
}

void Big_actor09_r9_face_set();

/* Action 1: sets animation 1, then face 1 at cue time 0x28 and face 0 again at 0x41. */
void Big_actor09_r9_act1(OBJ_WORK *actor) {
    u8 *face = (u8 *)actor + 0x4E0;

    if (actor->step == 0) {
        Obj_anim_set(actor, 1, 0);
        actor->step++;
    }
    switch (Scene_cue_time) {
    case 0x28:
        Big_actor09_r9_face_set(actor, face, 1);
        break;
    case 0x41:
        Big_actor09_r9_face_set(actor, face, 0);
        break;
    }
}

/* Action 2: loads the model again, sets animation 2 and face 0xB and goes to action 3, with the animation
   held still. */
void Big_actor09_r9_act2(OBJ_WORK *actor) {
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x42100200;
    actor->flags = (u8) (actor->flags | 2);
    Obj_model_set((s32) actor, 0);
    Obj_anim_set(actor, 2, 0);
    Big_actor09_r9_face_set((s32) actor, (u8 *)actor + 0x4E0, 0xB);
    actor->act = 3;
    actor->step = 0;
    actor->xD++;
}

void Big_actor09_r9_face_set(s32 unused, ChannelPair *channels, s32 index);

/* Action 3: sets animation 2 with face 2, then switches between faces 3 and 0xB at set cue times. */
void Big_actor09_r9_act3(OBJ_WORK *actor) {
    ChannelPair *face = (ChannelPair *)((u8 *)actor + 0x4E0);

    if (actor->step == 0) {
        Obj_anim_set(actor, 2, 0);
        Big_actor09_r9_face_set((s32)actor, face, 2);
        actor->step++;
    }
    switch (Scene_cue_time) {
    case 0xA:
    case 0x2D:
    case 0x96:
        Big_actor09_r9_face_set((s32)actor, face, 3);
        break;
    case 0x1E:
    case 0x87:
    case 0xC0:
        Big_actor09_r9_face_set((s32)actor, face, 0xB);
        break;
    }
}

/* Does nothing. */
void Big_actor09_r9_act4(EVE_WORK *work) {
}

/* Action 5: sets animation 3 with face 5, lets the animation run, and changes the face at set cue times. */
void Big_actor09_r9_act5(OBJ_WORK *actor) {
    ChannelPair *face = (ChannelPair *)((u8 *)actor + 0x4E0);

    if (actor->step == 0) {
        Obj_anim_set(actor, 3, 0);
        Big_actor09_r9_face_set(actor, face, 5);
        actor->xD = 0;
        actor->step++;
    }
    switch (Scene_cue_time) {
    case 0x64:
        Big_actor09_r9_face_set(actor, face, 6);
        break;
    case 0x50:
    case 0x91:
        Big_actor09_r9_face_set(actor, face, 7);
        break;
    case 0x9B:
    case 0xD2:
        Big_actor09_r9_face_set(actor, face, 0xC);
        break;
    case 0xB4:
    case 0x11D:
        Big_actor09_r9_face_set(actor, face, 5);
        break;
    case 0x12C:
        Big_actor09_r9_face_set(actor, face, 8);
        break;
    case 0x140:
        Big_actor09_r9_face_set(actor, face, 0xD);
        break;
    case 0x16D:
        Big_actor09_r9_face_set(actor, face, 0xE);
        break;
    case 0x190:
        Big_actor09_r9_face_set(actor, face, 0xA);
        break;
    }
}

extern s32 Big_actor09_r9_first_face_tbl[];
extern s32 Big_actor09_r9_second_face_tbl[];

/* Starts face script pair N: rewinds both tracks and points them at entry N of the two script
 * tables. The first argument is not used. */
void Big_actor09_r9_face_set(s32 unused, ChannelPair *face, s32 script_no) {
    face->first.timer = 0;
    face->first.step = 0;
    face->second.timer = 0;
    face->second.step = 0;
    face->second.current = -1;
    face->first.current = -1;
    face->firstScript = Big_actor09_r9_first_face_tbl[script_no];
    face->secondScript = Big_actor09_r9_second_face_tbl[script_no];
}

/* Steps the face's two picture lists by one entry (0x3FFF holds the last one, 0x7FFF starts again). For each
   picture that changed it writes the texture coordinates of model part 0xF (first list) or 0x11 (second): those
   of part 0x10 or 0x12 moved to the picture's cell. */
void Big_actor09_r9_face_step(OBJ_WORK *actor, WideFaceAnim *face) {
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
        Model_part_uv_copy(actor->model, 0x10000F,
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
        Model_part_uv_copy(actor->model, 0x120011,
                      Uv_cell_offset(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

extern void (*Big_actor0B_r5_act_tbl[])(u8 *);

/* Runs the action (byte 9), steps the animation unless byte 0xD is set, then steps the two face
 * tracks kept at 0x4E0. */
void Big_actor0B_r5_main(OBJ_WORK *actor) {
    WideFaceAnim *face = (WideFaceAnim *)((u8 *)actor + 0x4E0);

    Big_actor0B_r5_act_tbl[actor->act](actor);
    if ((s8)actor->xD == 0) {
        Obj_anim_step((UpdateActor *)actor);
    }
    Big_actor0B_r5_face_step(actor, face);
}

void Big_actor0B_r5_face_set();

/* Action 0: puts the actor into the scene. The scene's shot number (0, 3 or 5) picks
 * the animation, the face list and the action that follows; shots 3 and 5 also set the
 * position. Byte 0xD is counted up, and the animation is not stepped while it is non-zero. */
void Big_actor0B_r5_act_init(OBJ_WORK *actor) {
    u8 *face;

    *(s32 *)&actor->scale_x = 0x2000200;
    *(s32 *)&actor->scale_z = 0x42100200;
    actor->flags |= 2;
    Obj_model_set((s32)actor, 0);
    face = (u8 *)actor + 0x4E0;
    switch (Scene_shot) {
    case 0:
        Obj_anim_set(actor, 8, 0);
        Big_actor0B_r5_face_set(actor, face, 1);
        actor->act = 1;
        break;
    case 3:
        Obj_anim_set(actor, 0xC, 0);
        Big_actor0B_r5_face_set(actor, face, 6);
        actor->x = 0xFF;
        actor->y = 0;
        actor->z = 0x190;
        Obj_anim_step((UpdateActor *)actor);
        actor->act = 5;
        break;
    case 5:
        Obj_anim_set(actor, 0xD, 0);
        Big_actor0B_r5_face_set(actor, face, 8);
        actor->x = 0xFF;
        actor->y = 0;
        actor->z = 0x190;
        Obj_anim_step((UpdateActor *)actor);
        actor->act = 6;
        break;
    }
    actor->step = 0;
    actor->xD++;
}

/* Action 1: animation 8 with face list 1; 30 frames into the scene's cue the face
 * changes to list 0. */
void Big_actor0B_r5_act1(OBJ_WORK *actor) {
    ChannelPair *face = (ChannelPair *)((u8 *)actor + 0x4E0);

    if (actor->step == 0) {
        Obj_anim_set(actor, 8, 0);
        Big_actor0B_r5_face_set((s32)actor, face, 1);
        actor->step++;
    }
    if (Scene_cue_time == 0x1E) {
        Big_actor0B_r5_face_set((s32)actor, face, 0);
    }
}

/* Action 2: animation 9. The face list changes to 2 at frame 10 of the scene's cue and
 * back to 1 at frame 35. */
void Big_actor0B_r5_act2(OBJ_WORK *actor) {
    ChannelPair *face = (ChannelPair *)((u8 *)actor + 0x4E0);

    if (actor->step == 0) {
        Obj_anim_set(actor, 9, 0);
        Big_actor0B_r5_face_set((s32)actor, face, 1);
        actor->step++;
    }
    if (Scene_cue_time == 0xa) {
        Big_actor0B_r5_face_set((s32)actor, face, 2);
    }
    if (Scene_cue_time == 0x23) {
        Big_actor0B_r5_face_set((s32)actor, face, 1);
    }
}

/* Action 3: animation 10 with face list 3, set once. */
void Big_actor0B_r5_act3(OBJ_WORK *actor) {
    ChannelPair *face = (ChannelPair *)((u8 *)actor + 0x4E0);

    if (actor->step == 0) {
        Obj_anim_set(actor, 0xA, 0);
        Big_actor0B_r5_face_set((s32)actor, face, 3);
        actor->step++;
    }
}

/* Action 4: animation 11; face list 4 at frame 7 of the scene's cue and 5 at frame 75. */
void Big_actor0B_r5_act4(OBJ_WORK *actor) {
    u8 *face = (u8 *)actor + 0x4E0;

    if (actor->step == 0) {
        Obj_anim_set(actor, 0xB, 0);
        actor->step++;
    }
    if (Scene_cue_time == 7) {
        Big_actor0B_r5_face_set(actor, face, 4);
    }
    if (Scene_cue_time == 0x4B) {
        Big_actor0B_r5_face_set(actor, face, 5);
    }
}

/* Action 5: animation 12. The face list goes from 6 to 7 at cue frame 5, back at frame
 * 128 and to 7 again at frame 140. */
void Big_actor0B_r5_act5(OBJ_WORK *actor) {
    u8 *face = (u8 *)actor + 0x4E0;

    if (actor->step == 0) {
        Obj_anim_set(actor, 0xC, 0);
        Big_actor0B_r5_face_set(actor, face, 6);
        actor->step++;
    }
    switch (Scene_cue_time) {
    case 5:
    case 0x8C:
        Big_actor0B_r5_face_set(actor, face, 7);
        break;
    case 0x80:
        Big_actor0B_r5_face_set(actor, face, 6);
        break;
    }
}

/* Action 6: animation 13. In part 0 of the shot, frame numbers of the scene's cue
 * change the face list and hold (byte 0xD non-zero) or let go of the animation. */
void Big_actor0B_r5_act6(OBJ_WORK *actor)
{
    u8 *face = (u8 *)actor + 0x4E0;

    if (actor->step == 0) {
        Obj_anim_set(actor, 0xD, 0);
        Big_actor0B_r5_face_set(actor, face, 8);
        actor->step++;
    }
    if (Scene_part == 0) {
        switch (Scene_cue_time) {
        case 0x14:
        case 0x46:
            Big_actor0B_r5_face_set(actor, face, 0xB);
            break;
        case 0x32:
            Big_actor0B_r5_face_set(actor, face, 8);
            actor->xD = 0;
            break;
        case 0x50:
            Big_actor0B_r5_face_set(actor, face, 9);
            break;
        case 0x10E:
            Big_actor0B_r5_face_set(actor, face, 9);
            actor->xD = 0;
            break;
        case 0x39:
        case 0x11D:
            actor->xD++;
            break;
        case 0xF0:
        case 0x172:
            Big_actor0B_r5_face_set(actor, face, 0xC);
            break;
        case 0x190:
            Big_actor0B_r5_face_set(actor, face, 0xA);
            actor->xD = 0;
            break;
        }
    }
}

/* Does nothing. */
void Big_actor0B_r5_act7(EVE_WORK *work) {
}

extern s32 Big_actor0B_r5_first_face_tbl[];
extern s32 Big_actor0B_r5_second_face_tbl[];

/* Starts face script pair N: rewinds both tracks and points them at entry N of the two script
 * tables. The first argument is not used. */
void Big_actor0B_r5_face_set(s32 unused, ChannelPair *face, s32 script_no) {
    face->first.timer = 0;
    face->first.step = 0;
    face->second.timer = 0;
    face->second.step = 0;
    face->second.current = -1;
    face->first.current = -1;
    face->firstScript = Big_actor0B_r5_first_face_tbl[script_no];
    face->secondScript = Big_actor0B_r5_second_face_tbl[script_no];
}

/* Steps both face tracks one entry a call (0x3FFF holds; 0x7FFF goes back to the start) and, when a
 * track's picture changes, copies that cell (42 x 64; 6 a row) onto its model part. */
void Big_actor0B_r5_face_step(OBJ_WORK *actor, WideFaceAnim *face) {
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

extern u8 Scene_actor_signal;
extern void (*Big_actor0B_r6_act_tbl[])(u8 *);
void Big_actor0B_r6_face_step();

/* Runs the action picked by byte 9, steps the animation unless byte 0xD holds it, and
 * animates the face while the byte at 0x800C4C4F is 0. */
void Big_actor0B_r6_main(OBJ_WORK *actor) {
    u8 *face = (u8 *)actor + 0x4E0;

    Big_actor0B_r6_act_tbl[actor->act](actor);
    if ((s8)actor->xD == 0) {
        Obj_anim_step((UpdateActor *)actor);
    }
    if (Scene_actor_signal == 0) {
        Big_actor0B_r6_face_step(actor, face);
    }
}

/* Action 0: loads the model, sets animation 1 and face 0 and goes to action 1. It raises byte 0xD, which
   holds the animation still. */
void Big_actor0B_r6_act_init(OBJ_WORK *actor) {
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x42100200;
    actor->flags = (u8) (actor->flags | 2);
    Obj_model_set((s32) actor, 0);
    Obj_anim_set(actor, 1, 0);
    Big_actor0B_r6_face_set((s32) actor, (u8 *)actor + 0x4E0, 0);
    actor->act = 1;
    actor->step = 0;
    actor->xD++;
}

void Big_actor0B_r6_face_set();

/* Action 1: animation 1. The face list is 0, then 1 at frames 80 and 170 of the
 * scene's cue and 2 at frames 150 and 260. */
void Big_actor0B_r6_act1(OBJ_WORK *actor) {
    u8 *face = (u8 *)actor + 0x4E0;

    if (actor->step == 0) {
        Obj_anim_set(actor, 1, 0);
        Big_actor0B_r6_face_set((s32)actor, face, 0);
        actor->step++;
    }
    switch (Scene_cue_time) {
    case 0x50:
    case 0xAA:
        Big_actor0B_r6_face_set((s32)actor, face, 1);
        break;
    case 0x96:
    case 0x104:
        Big_actor0B_r6_face_set((s32)actor, face, 2);
        break;
    }
}

extern s32 Scene_cue_time;

/* Action 2: animation 2 with face list 3; list 2 from frame 40 of the scene's cue. */
void Big_actor0B_r6_act2(OBJ_WORK *actor) {
    ChannelPair *face;

    face = (u8 *)actor + 0x4E0;
    if (actor->step == 0) {
        Obj_anim_set(actor, 2, 0);
        Big_actor0B_r6_face_set((s32) actor, face, 3);
        actor->step++;
    }
    if (Scene_cue_time == 0x28) {
        Big_actor0B_r6_face_set((s32) actor, face, 2);
    }
}

/* Action 3: sets up the model, scale and animation 3, moves on to action 4 and counts
 * byte 0xD up, which holds the animation. */
void Big_actor0B_r6_act3(OBJ_WORK *actor) {
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x42100200;
    actor->flags = (u8) (actor->flags | 2);
    Obj_model_set((s32) actor, 0);
    Obj_anim_set(actor, 3, 0);
    actor->act = 4;
    actor->step = 0;
    actor->xD++;
}

/* Action 4: lets the animation go (byte 0xD = 0) and plays animation 3; face list 4,
 * then 5 at frame 20 of the scene's cue and 4 again at frame 195. */
void Big_actor0B_r6_act4(OBJ_WORK *actor) {
    ChannelPair *face = (ChannelPair *)((u8 *)actor + 0x4E0);

    if (actor->step == 0) {
        Obj_anim_set(actor, 3, 0);
        Big_actor0B_r6_face_set((s32)actor, face, 4);
        actor->xD = 0;
        actor->step++;
    }
    switch (Scene_cue_time) {
    case 0x14:
        Big_actor0B_r6_face_set((s32)actor, face, 5);
        break;
    case 0xC3:
        Big_actor0B_r6_face_set((s32)actor, face, 4);
        break;
    }
}

void Big_actor0B_r6_face_set(s32 unused, ChannelPair *channels, s32 index);

/* Action 5: animation 4. The face list is 7, 6 at frames 25 and 170 of the scene's cue
 * and 7 again at frame 40. */
void Big_actor0B_r6_act5(OBJ_WORK *actor) {
    ChannelPair *face = (ChannelPair *)((u8 *)actor + 0x4E0);

    if (actor->step == 0) {
        Obj_anim_set(actor, 4, 0);
        Big_actor0B_r6_face_set((s32)actor, face, 7);
        actor->xD = 0;
        actor->step++;
    }
    switch (Scene_cue_time) {
    case 0x19:
    case 0xAA:
        Big_actor0B_r6_face_set((s32)actor, face, 6);
        break;
    case 0x28:
        Big_actor0B_r6_face_set((s32)actor, face, 7);
        break;
    }
}

/* Action 6: animation 5; face list 8, then 9 at frame 10 of the scene's cue and 10 at
 * frame 75. */
void Big_actor0B_r6_act6(OBJ_WORK *actor) {
    u8 *face = (u8 *)actor + 0x4E0;

    if (actor->step == 0) {
        Obj_anim_set(actor, 5, 0);
        Big_actor0B_r6_face_set((s32)actor, (void *)face, 8);
        actor->xD = 0;
        actor->step++;
    }
    switch (Scene_cue_time) {
    case 0xA:
        Big_actor0B_r6_face_set((s32)actor, (void *)face, 9);
        break;
    case 0x4B:
        Big_actor0B_r6_face_set((s32)actor, (void *)face, 0xA);
        break;
    }
}

/* Action 7: animation 6 with face list 9; list 10 at frame 220 of the scene's cue. */
void Big_actor0B_r6_act7(OBJ_WORK *actor) {
    ChannelPair *face;

    face = (u8 *)actor + 0x4E0;
    if (actor->step == 0) {
        Obj_anim_set(actor, 6, 0);
        Big_actor0B_r6_face_set((s32) actor, face, 9);
        actor->xD = 0;
        actor->step++;
    }
    if (Scene_cue_time == 0xDC) {
        Big_actor0B_r6_face_set((s32) actor, face, 0xA);
    }
}

/* Action 8: animation 7 with face list 9; list 11 at frame 295 of the scene's cue. */
void Big_actor0B_r6_act8(OBJ_WORK *actor) {
    ChannelPair *face;

    face = (u8 *)actor + 0x4E0;
    if (actor->step == 0) {
        Obj_anim_set(actor, 7, 0);
        Big_actor0B_r6_face_set((s32) actor, face, 9);
        actor->xD = 0;
        actor->step++;
    }
    if (Scene_cue_time == 0x127) {
        Big_actor0B_r6_face_set((s32) actor, face, 0xB);
    }
}

void Obj_model_set_extra(u8 *, s32);
void Big_actor0B_r6_face_set(s32, ChannelPair *, s32);

/* Action 9: first-frame setup with the model taken from the second model list
 * (Obj_model_set_extra), animation 0 and face list 0. Byte 0xD is counted up to hold
 * the animation. */
void Big_actor0B_r6_act9(OBJ_WORK *actor) {
    ChannelPair *face = (ChannelPair *)((u8 *)actor + 0x4E0);

    if (actor->step == 0) {
        *(s32 *)&actor->scale_x = 0x02000200;
        *(s32 *)&actor->scale_z = 0x42100200;
        actor->flags |= 2;
        Obj_model_set_extra(actor, 0);
        Obj_anim_set(actor, 0, 0);
        Big_actor0B_r6_face_set((s32)actor, face, 0);
        actor->xD++;
        actor->step++;
    }
}

extern s32 Big_actor0B_r6_first_face_tbl[];
extern s32 Big_actor0B_r6_second_face_tbl[];

/* Starts face script pair N: rewinds both tracks and points them at entry N of the two script
 * tables. The first argument is not used. */
void Big_actor0B_r6_face_set(s32 unused, ChannelPair *face, s32 script_no) {
    face->first.timer = 0;
    face->first.step = 0;
    face->second.timer = 0;
    face->second.step = 0;
    face->second.current = -1;
    face->first.current = -1;
    face->firstScript = Big_actor0B_r6_first_face_tbl[script_no];
    face->secondScript = Big_actor0B_r6_second_face_tbl[script_no];
}

/* Steps both face tracks one entry a call (0x3FFF holds; 0x7FFF goes back to the start) and, when a
 * track's picture changes, copies that cell (42 x 64; 6 a row) onto its model part. */
void Big_actor0B_r6_face_step(OBJ_WORK *actor, WideFaceAnim *face) {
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

extern s32 (*Big_actor0C_r1_mode_tbl[])();

/* Runs the mode routine, then clears the six hit words that this frame's hit spheres
 * reported into (five hit zones and the attack's own at 0x464). */
void Big_actor0C_r1_main(BIG_ACTOR0C_R1_WORK *actor) {
    Big_actor0C_r1_mode_tbl[actor->mode]();
    actor->state.attack_hit_word = 0;
    actor->state.zone_hit_word_5 = 0;
    actor->state.zone_hit_word_1 = 0;
    actor->state.zone_hit_word_2 = 0;
    actor->state.zone_hit_word_3 = 0;
    actor->state.zone_hit_word_4 = 0;
}

#include "stage_pos_1045f8.h"
extern u8 **Big_actor_param_tbl;
extern u8 Big_actor0C_volley_tbl[];
extern u8 Big_actor0C_body_box[];
void Big_actor0C_r1_play(BIG_ACTOR0C_R1_WORK *actor);
u8 *Actor_alloc(void);
void *Obj_work_get(s8);
void Sight_probe_init(void *, s32, s32);

/* Sets up the model, the life of the five hit zones from Big_actor_param_tbl and the
 * flag word at 0x380, then takes an actor of kind 0x31 as a part of this object (kept
 * at 0x450); frees itself if there is none. Variant 0 starts in mode 3, action 1;
 * variant 1 in mode 1, action 0. The first zone's life is copied from 0xB0 before this
 * routine sets 0xB0, so it holds what an earlier setup left there. */
void Big_actor0C_r1_init(Actor_1045F8 *actor) {
    Work_1045F8 *work = &actor->work;
    Actor_1045F8 *part;
    s32 i;
    s32 life;
    s16 color;

    actor->flags |= 2;
    actor->unk6 |= 0x20;
    Obj_model_set((s32)actor, 0);
    actor->unk158 = 0x02800280;
    actor->unk15C = 0x280;
    *((s16 *)&actor->unk15C + 1) = 0;
    color = 0x4210;
    for (i = 8; i >= 0; i--) {
        actor->parts[i].color = color;
    }
    actor->angle.x = 0;
    actor->angle.z = 0;
    actor->unk64 = 0;
    actor->unk44 = 0;
    actor->unk48 = 0;
    actor->unkD = 0;
    work->flags = 0x467C;
    work->unkD8 = 0;
    work->unk4 = 0;
    work->unk8 = 0;
    Sight_probe_init(work->unk38, 0, -0x60);
    work->unkC = 0;
    work->motion = Obj_work_get(actor->message);
    work->unkE = 0;
    *(s32 *)((u8 *)work + 0xA4) = 0; /* work->unkA4; the plain member changes the code */
    *(s32 *)((u8 *)work + 0xAC) = 0; /* work->unkAC; the plain member changes the code */
    work->unkF = 0;
    *(s32 *)((u8 *)work + 0xB4) = 0; /* work->unkB4; the plain member changes the code */
    work->unk64 = 0;
    work->unkCC = 0;
    work->unkE4 = 0;
    work->unkE8 = 0;
    work->unk98 = 0;
    work->unk9C = 0;
    work->unkA0 = work->unkA2 = actor->unkB0;
    work->unkDC = 0;
    work->table = Big_actor0C_volley_tbl;
    for (i = 0; i < 2; i++) {
        work->slots[i].x = 0;
        work->slots[i].y = 0;
        work->moreSlots[i].x = 0;
        work->moreSlots[i].y = 0;
        work->slots[i].size = work->slots[i].maxSize = Big_actor_param_tbl[actor->moveSet][0xA] << 5;
        work->moreSlots[i].size = work->moreSlots[i].maxSize = Big_actor_param_tbl[actor->moveSet][0xB] << 5;
    }
    life = Big_actor_param_tbl[actor->moveSet][8] << 5;
    actor->unk78 = Big_actor0C_body_box;
    actor->unk10 = 0;
    actor->life = life;
    actor->unkB0 = life;
    actor->unkB2 = life;
    switch (actor->kind) {
    case 0:
        actor->state = 3;
        actor->routine = 1;
        *(s16 *)&actor->stage = 0;
        Obj_anim_set(actor, 0, 0);
        actor->unkE = 0;
        work->unkDA = -1;
        break;
    case 1:
        actor->state = 1;
        actor->routine = 0;
        *(s16 *)&actor->stage = 0;
        Obj_anim_set(actor, actor->action, actor->frame);
        work->unkDA = -1;
        work->flags |= 0x2000;
        break;
    }
    part = (Actor_1045F8 *)Actor_alloc();
    if (part != NULL) {
        work->shadow = (u8 *)part;
        part->flags = 1;
        part->moveSet = 0x31;
        part->unk4 = 0;
        part->kind = 0;
        part->pos = actor->pos;
        part->fixed = actor->fixed;
        part->angle = actor->angle;
        part->message = actor->unk1;
    } else {
        Big_actor_free((s32)actor);
    }
    Big_actor0C_r1_play((u8 *)actor);
}

typedef struct { s16 x, y, z, pad; } Vec16_801048FC;
typedef struct { s32 x, y, z, pad; } Vec32_801048FC;
/* A body sphere: its centre and the damage it took. */
typedef struct { Vec16_801048FC pos; s32 hit; s32 padC[2]; } Sphere_801048FC;
typedef struct { u8 step, pad[7]; } Gun_801048FC;
typedef struct Actor_801048FC Actor_801048FC;
typedef struct {
    u16 flags;
    s16 random;
    u8 pad4[6];
    s16 wait;
    u16 delay;
    u8 gun, padF;
    Sphere_801048FC left, right;
    u8 pad38[0x68 - 0x38];
    Sphere_801048FC leftFoot, rightFoot, blast;
    Gun_801048FC guns[2];
    u8 mode;
    u8 padB5[7];
    u8 volley;
    u8 padBD[0xCC - 0xBD];
    s32 bob;
    Actor_801048FC *partner;
    u8 padD4[4];
    u16 said;
} Work_801048FC;
struct Actor_801048FC {
    u8 flags, layer, kind, pad3[6], step;
    s16 phase;
    u8 padC;
    s8 partsLost, talks;
    u8 padF[5];
    Vec16_801048FC pos;
    Vec32_801048FC fixed;
    Vec16_801048FC prevPos;
    Vec32_801048FC prevFixed;
    u8 pad44[0x10];
    Vec16_801048FC rot;
    Vec16_801048FC prevRot;
    u8 pad64[0xAC - 0x64];
    u8 action, prevAction;
    u8 padAE[0x15E - 0xAE];
    s16 tint;
    u8 pad160[0x20];
    Vec16_801048FC joints[64];
    Work_801048FC work;
};

#define actor ((Actor_801048FC *)arg0)
#define TEST_801048FC(SPHERE, RADIUS, TAIL) \
    ((void (*)(void *, s32, s32, s32, s32, s32 *, s32, s32, s32))Hit_sphere_add)( \
        &work->SPHERE.pos, RADIUS, 0, 0x8000, actor->layer, &work->SPHERE.hit, 0x4080000, 0, TAIL);
#define SAY_801048FC(n) ((s32 (*)(s32, s32))MojiTaskExec2)(4, n)

/* The fighting mode. Each frame: turns slowly, bobs, runs the action and whichever of
 * the two guns, the homing shot and the volley the flag word enables, animates, and
 * adds a hit sphere for each zone still standing. Flag 1 from an action switches
 * between actions 0 and 2 (from any other it goes to 0). Once the four outer zones are
 * gone and the body has faced the player, the part at 0x450 is shown, 0xE0 behind the
 * centre, with its own hit zone, and the homing shot starts.
 * Shows a message as the count of broken parts (byte 0xD) passes 0, 1, 3 and 4. */
void Big_actor0C_r1_play(BIG_ACTOR0C_R1_WORK *arg0) {
    extern void (*Big_actor0C_gun_step_tbl[])();
    extern void (*Big_actor0C_homing_step_tbl[])();
    extern s16 Big_actor0C_partner_offset_x;
    extern s16 Big_actor0C_partner_offset_y;
    extern s16 Big_actor0C_partner_offset_z;
    extern s16 Sin64_tbl[];
    extern void (*Big_actor0C_r1_act_tbl[])(UpdateActor *);
    extern void (*Big_actor0C_volley_step_tbl[])(UpdateActor *);
    void Vec_move_by_heading(u8 *, u8 *, s32, s32, s32, s32);
    s32 Vec_facing_check(void *, s32, s32, void *, s32, s32);
    void Obj_anim_set_pose();
    void Obj_anim_step_pose();
    void Obj_model_build_yaw();
    void Obj_pose_unpack(UpdateActor *);
    void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
    void Hud_alert_mark_once(void);
    s32 Big_actor0C_damage_take(void *arg);
    void Big_actor0C_trail_spawn(BIG_ACTOR0C_WORK *actor_);
    s32 rand(void);
    Work_801048FC *work = &actor->work;
    PLAYER_WORK *player = (u8 *)&Player_work;
    s32 i;
    s32 tint;
    s16 y;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    if (work->flags & 0x4000) {
        tint = 0x4210;
        for (i = 8; i >= 0; i--) {
            actor->joints[i].pad = tint;
        }
    } else {
        actor->tint = 0x4210;
    }
    work->partner->tint = 0x4210;
    work->random = rand();
    Hud_alert_mark_once();
    if (work->flags & 0x40) {
        Big_actor0C_damage_take(actor);
    }
    if (work->flags & 0x1000) {
        if (Vec_facing_check(&actor->pos, actor->rot.y, 0x20, &player->x, player->heading, 0x800) != 0) {
            work->flags = (work->flags & 0xEFFF) | 2;
        }
    }
    actor->rot.y = ((u16)actor->rot.y - 2) & 0xFFF;
    y = (Sin64_tbl[work->bob++] >> 8) - 1;
    actor->pos.y = y;
    actor->fixed.y = y << 16;
    work->bob &= 0x3F;
    Big_actor0C_r1_act_tbl[actor->step]((UpdateActor *)actor);
    for (i = 0; i < 2; i++) {
        work->gun = i;
        if (work->flags & (0x10 << i)) {
            Big_actor0C_gun_step_tbl[work->guns[i].step](actor);
        }
    }
    if (work->flags & 2) {
        Big_actor0C_homing_step_tbl[work->volley](actor);
    }
    if (work->flags & 0x400) {
        Big_actor0C_volley_step_tbl[work->mode]((UpdateActor *)actor);
    }
    if (work->flags & 1) {
        switch (actor->step) {
        case 0:
            actor->step = 2;
            actor->phase = 0;
            break;
        case 2:
            actor->step = 0;
            actor->phase = 0;
            break;
        default:
            actor->step = 0;
            actor->phase = 0;
            break;
        }
        work->flags &= 0xFFFE;
    }
    if (work->delay) {
        work->delay--;
    }
    if (work->wait) {
        work->wait--;
    }
    if (work->flags & 0x200) {
        if (actor->prevAction != actor->action) {
            Obj_anim_set_pose(actor, actor->action, 0);
        } else {
            Obj_anim_step_pose(actor);
        }
        *(u16 *)0x1F80016A = *(u16 *)((u8 *)work + 0xA8);
        *(u16 *)0x1F800162 = *(u16 *)((u8 *)work + 0xB0);
        Obj_model_build_yaw(actor);
    } else {
        Obj_pose_unpack((UpdateActor *)actor);
        Obj_model_build_yaw(actor);
    }
    Obj_solid_add((UpdateActor *)actor, 1, 0, 0);
    if (actor->flags & 1) {
        if (work->flags & 2) {
            work->partner->flags |= 2;
            work->partner->pos = actor->pos;
            work->partner->fixed = actor->fixed;
            *(s16 *)((u8 *)work->partner + 0x56) = actor->rot.y;
            Vec_move_by_heading((u8 *)&work->partner->pos, (u8 *)&work->partner->fixed, actor->rot.y, Big_actor0C_partner_offset_x << 4, Big_actor0C_partner_offset_y << 4, Big_actor0C_partner_offset_z << 4);
            work->blast.pos = work->partner->pos;
            work->blast.pos.y = work->partner->pos.y - 0x40;
            TEST_801048FC(blast, 0x60, 0x80)
        } else {
            work->partner->flags &= 0xFD;
            work->partner->pos = actor->pos;
            work->partner->fixed = actor->fixed;
        }
        if (work->flags & 4) {
            work->left.pos = actor->joints[4];
            TEST_801048FC(left, 0xA0, 0)
        }
        if (work->flags & 8) {
            work->right.pos = actor->joints[6];
            TEST_801048FC(right, 0xA0, 0)
        }
        if (work->flags & 0x10) {
            work->leftFoot.pos = actor->joints[8];
            work->leftFoot.pos.y -= 0x40;
            TEST_801048FC(leftFoot, 0x60, 0)
        }
        if (work->flags & 0x20) {
            work->rightFoot.pos = actor->joints[7];
            work->rightFoot.pos.y -= 0x40;
            TEST_801048FC(rightFoot, 0x60, 0)
        }
    }
    if (actor->talks != 0 && *(s32 *)&Moji_flag >= 0) {
        if (!(work->said & 8) && actor->partsLost >= 4) {
            work->said |= 0xF;
            SAY_801048FC(0x10);
            work->flags &= 0xDFFF;
        }
        if (!(work->said & 4) && actor->partsLost == 3) {
            work->said |= 7;
            SAY_801048FC(0xE);
        }
        if (!(work->said & 2) && actor->partsLost == 1) {
            work->said |= 3;
            SAY_801048FC(0xA);
        }
        if (!(work->said & 1) && actor->partsLost == 0) {
            work->said |= 1;
            SAY_801048FC(0xD);
        }
    }
    Big_actor0C_trail_spawn((u8 *)actor);
}
#undef SAY_801048FC
#undef TEST_801048FC
#undef actor

extern s16 Sin64_tbl[];
void Obj_anim_set_pose();
void Obj_anim_step_pose();
void Obj_model_build_yaw();
void Big_actor0C_trail_spawn(BIG_ACTOR0C_WORK *actor);
s32 rand(void);
void Obj_pose_unpack(UpdateActor *);
void Hud_alert_mark_once(void);
extern void (*Big_actor0C_r1_act_tbl[])(UpdateActor *);
extern void (*Big_actor0C_volley_step_tbl[])(UpdateActor *);

typedef struct {
    s16 pad0[3];
    s16 color;
} PartTint_80105118;
typedef struct {
    u16 flags;
    s16 random;
    u8 pad4[0xA - 4];
    s16 wait;
    u16 delay;
    u8 padE[0xB4 - 0xE];
    u8 mode;
    u8 padB5[0xCC - 0xB5];
    s32 bob;
    UpdateActor *partner;
    u8 padD4[0xDA - 0xD4];
    s16 baseY;
} HoverWork_80105118;

/* The mode variant 0 starts in: the same frame work as the fighting mode, but with no
 * hit zones, guns or homing shot, and bobbing about the height at 0x45A. Flag 1 takes
 * action 1 to action 3; after action 3 it sets variant 1 and mode 0, so the init runs
 * again as the other variant. */
void Big_actor0C_r1_mode3(UpdateActor *actor) {
    HoverWork_80105118 *work;
    s32 i;
    s16 y;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    work = (HoverWork_80105118 *)((u8 *)actor + 0x380);
    if (work->flags & 0x4000) {
        s32 tint = 0x4210;

        for (i = 8; i >= 0; i--) {
            ((PartTint_80105118 *)((u8 *)actor + 0x180))[i].color = tint;
        }
    } else {
        actor->color = 0x4210;
    }
    work->partner->color = 0x4210;
    work->random = rand();
    Hud_alert_mark_once();
    y = work->baseY + (Sin64_tbl[work->bob++] >> 8);
    actor->pos.y = y;
    actor->fixed.y = y << 16;
    work->bob &= 0x3F;
    Big_actor0C_r1_act_tbl[actor->step](actor);
    if (work->flags & 0x400) {
        Big_actor0C_volley_step_tbl[work->mode](actor);
    }
    if (work->flags & 1) {
        switch (actor->step) {
        case 1:
            actor->step = 3;
            *(s16 *)&((BIG_ACTOR0C_R1_WORK *)actor)->step = 0;
            break;
        case 3:
            actor->routine = 0;
            ((u8 *)actor)[3] = 1;
            *(s16 *)&((BIG_ACTOR0C_R1_WORK *)actor)->step = 0;
            break;
        default:
            *(s16 *)&((BIG_ACTOR0C_R1_WORK *)actor)->step = 0;
            break;
        }
        work->flags &= 0xFFFE;
    }
    if (work->delay) {
        work->delay--;
    }
    if (work->wait) {
        work->wait--;
    }
    if (work->flags & 0x200) {
        if (actor->prevAction != actor->action) {
            Obj_anim_set_pose(actor, actor->action, 0);
        } else {
            Obj_anim_step_pose(actor);
        }
    } else {
        Obj_pose_unpack(actor);
    }
    Obj_model_build_yaw(actor);
    Obj_solid_add(actor, 1, 0, 0);
    Big_actor0C_trail_spawn((u8 *)actor);
}

/* Frees this big actor and the actor kept at 0x450. */
void Big_actor0C_r1_free(work)
    u8 *work;
{
    Big_actor_free((s32)work);
    Actor_free((s32)((BIG_ACTOR0C_WORK *)work)->state.rear_part);
}

typedef struct BOSS_WORK {
    u8      pad0[0x8];
    u8      routine;             /* 0x008 top-level state */
    u8      step;                /* 0x009 sub-state */
    u8      phase;               /* 0x00A intro/spawn phase counter */
    u8      padB[0x14 - 0xB];
    s16     pos[4];              /* 0x014 position (passed by address) */
    u8      pad1C[0x46 - 0x1C];
    s16     pitch;               /* 0x046 */
    u8      pad48[0x56 - 0x48];
    s16     angle;               /* 0x056 facing (12-bit) */
    u8      pad58[0x66 - 0x58];
    s16     targetPitch;         /* 0x066 */
    u8      pad68[0xAC - 0x68];
    u8      flags;               /* 0x0AC */
    u8      padAD[0x348 - 0xAD];
    u16     timer;               /* 0x348 frame counter (u16: andi+sltiu) */
    s16     targetAngle;         /* 0x34A */
    s16     wobble;              /* 0x34C odd 1..0x7F */
} BOSS_WORK;
/* Action that only sets animation 0, once. */
void Big_actor0C_r1_act4(BOSS_WORK *actor) {
    if (actor->phase == 0) {
        actor->phase++;
        actor->flags = 0;
    }
}

s32 Sound_call2(s32, void *);
s32 Vec_facing_check(void *, s32, s32, void *, s32, s32);

/* Waits. While the zones with flag bits 4 or 8 stand, sets flag 1 (on to the strike)
 * once it faces the player; with all four outer zones gone it turns the volley on.
 * Plays a sound on marks of the animation for each of those two zones still there. */
void Big_actor0C_r1_act_wait(BIG_ACTOR0C_R1_WORK *actor) {
    u16 *flags = (u16 *)(&actor->state.state_flags);
    PLAYER_WORK *player = (u8 *)&Player_work;

    switch (actor->step) {
    case 0:
        actor->step++;
        actor->anim_no = 3;
        actor->state.state_flags = (actor->state.state_flags | 0x200) & 0xFBFF;
    case 1:
        if (*flags & 0xC) {
            if (Vec_facing_check(&actor->x, actor->heading, 0x100, &player->x, player->heading, 0x800) != 0) {
                *flags |= 1;
            }
        } else if (!(*flags & 0x3C)) {
            *flags |= 0x400;
        }
        break;
    }
    if ((*flags & 4) && (s8)actor->anim_marks == 1) {
        Sound_call2(0x143, &actor->x);
    }
    if ((*flags & 8) && (s8)actor->anim_marks == 2) {
        Sound_call2(0x146, &actor->x);
    }
}

#include "stage_point_8010552c.h"
extern s16 Player_heading;
u8 *Effect_alloc(void);
void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
void Big_actor0C_player_burst_spawn(BIG_ACTOR0C_WORK *actor);
/* Attacks with the joint of one of the zones with flag bits 4 and 8, taking turns when
 * both stand, and turns the volley on (flag 0x400) meanwhile. On the animation mark that
 * names a joint: effect 0x0F there, the burst near the player, and a hit sphere put on
 * the player's own position, however far away. When the animation ends it sets flag 1 if
 * the player is not in front, else attacks again. */
void Big_actor0C_r1_act_attack(BIG_ACTOR0C_R1_WORK *actor) {
    PLAYER_WORK *player = (u8 *)&Player_work;
    BIG_ACTOR0C_R1_STATE *work = &actor->state;
    u8 state = actor->step;
    EFFECT0F_WORK *effect;
    s32 joint;
    u16 flags;

    switch (state) {
    case 0:
        actor->step = state + 1;
        actor->state.state_flags |= 0x600;
    case 1:
        flags = work->state_flags;
        if ((flags & 0xC) == 0xC) {
            actor->anim_no = work->attack_side + 1;
            work->attack_side ^= 1;
        } else {
            actor->anim_no = (flags & 4) ? 1 : 2;
        }
        actor->step++;
        break;
    case 2:
        {
            s32 bits = (s8)actor->anim_marks & 0xF0;

            joint = bits >> 4;
            if (bits == 0) {
                break;
            }
        }
        {
            effect = Effect_alloc();
            if (effect != NULL) {
                effect->flags = 9;
                effect->kind = 0xF;
                effect->variant = 3;
                effect->xC = 0;
                ((EFFECT_WORK *)effect)->x = ((Part_8010552C *)actor)->point[joint].x;
                ((EFFECT_WORK *)effect)->y = ((Part_8010552C *)actor)->point[joint].y;
                ((EFFECT_WORK *)effect)->z = ((Part_8010552C *)actor)->point[joint].z;
            }
            Big_actor0C_player_burst_spawn(actor);
            actor->step++;
            Hit_sphere_add(&player->x, 0x60, 0, 0x8000, actor->id, (s32 *)(&actor->state.attack_hit_word), Big_actor_param_tbl[actor->kind][0xE] | 0x4000000, 0, 0x80);
        }
        break;
    case 3:
        if (actor->anim_end < 0) {
            if (Vec_facing_check(&actor->x, actor->heading, 0x100, &player->x, Player_heading, 0x800) == 0) {
                actor->state.state_flags |= 1;
            } else {
                actor->step = 1;
                actor->anim_no = 0;
            }
        }
        break;
    }
    if ((actor->anim_marks & 0xF) == 1) {
        Sound_call2(0x152, &actor->x);
    }
    if ((actor->anim_marks & 0xF) == 2) {
        Sound_call2(0x153, &actor->x);
    }
}

s32 Vec_distance_xz_sq(void *, void *);
void Obj_move_by_heading(NpcActor *, s16, s16, s16);

/* Comes toward the player, turning a little each frame: speed goes up while far and
 * down while near (it can pass 0 and go on falling). Sets flag 1 and turns the volley
 * off when the frame count at 0x3E4 reaches 0x5AB. */
void Big_actor0C_r1_act_chase(BIG_ACTOR0C_R1_WORK *actor) {
    BIG_ACTOR0C_R1_STATE *part = &actor->state.state_flags;
    PLAYER_WORK *player = (u8 *)&Player_work;

    switch (actor->step) {
    case 0:
        actor->step++;
        actor->anim_no = 3;
        actor->speed_x = 0x80;
        actor->accel_x = 0x20;
        actor->state.frame_count = 0;
        actor->state.state_flags |= 0x200;
    case 1:
        if (Vec_distance_xz_sq(&actor->x, &player->x) < 0x800000) {
            if (actor->speed_x != 0) {
                actor->speed_x -= 0x20;
            }
        } else {
            if (actor->speed_x < 0x100) {
                actor->speed_x += 0x10;
            }
        }
        actor->heading =
            ((u16)actor->heading +
             Vec_turn_step(&actor->x, &player->x, actor->heading, 0x40)) & 0xFFF;
        Obj_move_by_heading((NpcActor *)actor, actor->speed_x, 0, 0);
        if (part->frame_count >= 0x5AB) {
            part->state_flags = (part->state_flags | 1) & 0xFBFF;
        }
        break;
    }
    part->frame_count += 1;
}

typedef struct { s16 x, y, z, turn; } Point_801058E4;
typedef struct {
    u8 pad0[0xA];
    u8 phase, group;
    u8 padC[8];
    Point_801058E4 pos;
    s32 fixedX, fixedY, fixedZ;
    u8 pad28[0x44 - 0x28];
    s16 speed;
    u8 pad46[6];
    s16 accel;
    u8 pad4E[8];
    s16 heading;
    u8 pad58[0xAC - 0x58];
    u8 action;
    u8 padAD[0xFB - 0xAD];
    struct { s8 shown; u8 pad[3]; } parts[9];
} Actor_801058E4;
typedef struct {
    u16 flags, random;
    s16 index, bumps;
    u8 pad8[0x64 - 8];
    s32 age;
    u8 pad68[0xD4 - 0x68];
    Point_801058E4 *target;
    u8 padD8[2];
    s16 baseY;
    u8 padDC[4];
    u16 *script;
} Work_801058E4;

/* Hides all parts but part 2, moves to a fixed start with the body far below height 0 and
 * follows the area's route. On the way to waypoint 2, if the route has one, it fires
 * volleys and bursts near the player. At the route's last point it slows down while the
 * body rises to height 0 and the parts are shown again in four groups; when that is
 * done and it stands still it sets flag 1. */
void Big_actor0C_r1_act_rise(u8 *arg) {
    extern Point_801058E4 Big_actor0C_route_tbl[][4];
    extern Point_801058E4 Big_actor0C_rise_start;
    extern u16 Big_actor0C_show_delay_tbl[][4];
    extern u8 Big_actor0C_show_part_tbl[][8];
    void Big_actor0C_burst_spawn(BIG_ACTOR0C_WORK *work);
    Actor_801058E4 *actor = (Actor_801058E4 *)arg;
    Work_801058E4 *work = (Work_801058E4 *)((u8 *)actor + 0x380);
    u8 *player = (u8 *)&Player_work;
    u8 phase = actor->phase;
    s32 i; /* also the distance along x */
    u32 dx, dz;

    switch (phase) {
    case 0:
        actor->phase = phase + 1;
        actor->action = 3;
        actor->speed = 0x180;
        actor->accel = 0x40;
        work->index = 0;
        work->bumps = 0;
        work->baseY = 0x45F;
        work->flags |= 0x200;
        work->script++;
        work->flags &= 0xFBFF;
        actor->pos.x = Big_actor0C_rise_start.x;
        actor->pos.y = Big_actor0C_rise_start.y;
        actor->pos.z = Big_actor0C_rise_start.z;
        actor->fixedX = Big_actor0C_rise_start.x << 16;
        actor->fixedY = Big_actor0C_rise_start.y << 16;
        actor->fixedZ = Big_actor0C_rise_start.z << 16;
        actor->heading = Big_actor0C_rise_start.turn;
        actor->parts[0].shown = -1;
        actor->parts[1].shown = -1;
        actor->parts[3].shown = -1;
        actor->parts[4].shown = -1;
        actor->parts[5].shown = -1;
        actor->parts[6].shown = -1;
        actor->parts[7].shown = -1;
        actor->parts[8].shown = -1;
    case 1:
        work->target = &Big_actor0C_route_tbl[Game_area_no][work->index];
        actor->heading = ((u16)actor->heading + Vec_turn_step(&actor->pos, work->target, actor->heading, 0x40)) & 0xFFF;
        if (Vec_distance_xz_sq(&actor->pos, player + 0x14) < 0x800000) {
            if (actor->speed != 0) {
                actor->speed -= 0x40;
            }
        } else {
            if (actor->speed < 0x300) {
                actor->speed += 0x20;
            }
        }
        Obj_move_by_heading((NpcActor *)actor, actor->speed, 0, 0);
        i = actor->pos.x - (work->target->x - 0x200);
        dz = actor->pos.z - (work->target->z - 0x200);
        if ((u32)i < 0x400 && dz < 0x400) {
            work->index++;
            if (work->target[1].turn < 0) {
                work->target++;
                actor->group = 0;
                actor->phase++;
                work->index = Big_actor0C_show_delay_tbl[0][0];
            }
        } else if (work->index == 2) {
            if (work->bumps == 0) {
                Big_actor0C_player_burst_spawn((u8 *)actor);
            }
            work->bumps = (work->bumps + 1) & 0x3F;
            work->flags |= 0x400;
        }
        break;
    case 2:
        actor->heading = ((u16)actor->heading + Vec_turn_step(&actor->pos, work->target, actor->heading, 0x40)) & 0xFFF;
        if (Vec_distance_xz_sq(&actor->pos, work->target) < 0x20000) {
            if (actor->speed != 0) {
                actor->speed -= 0x40;
            }
        } else {
            if (actor->speed < 0x300) {
                actor->speed += 0x20;
            }
        }
        if (actor->speed != 0) {
            Obj_move_by_heading((NpcActor *)actor, actor->speed, 0, 0);
        }
        if (actor->group != 4) {
            work->baseY -= 0x20;
            if ((*(u16 *)0x1F800002 & 0xF) < 8u) {
                Big_actor0C_burst_spawn((u8 *)actor);
            }
        }
        if (actor->group != 4) {
            if (--work->index == 0) {
                for (i = 0; Big_actor0C_show_part_tbl[actor->group][i] != 0xFF; i++) {
                    actor->parts[Big_actor0C_show_part_tbl[actor->group][i]].shown = 0;
                }
                actor->group++;
                if (actor->group < 4) {
                    work->index = Big_actor0C_show_delay_tbl[actor->group][0];
                }
            }
        }
        if (actor->speed == 0 && actor->group == 4) {
            actor->phase++;
            work->flags |= 1;
            work->script++;
        }
        break;
    }
    work->age++;
}

/* Step 0 of a gun (byte 0x38E picks which of two): clears its angle and sweep and
 * goes on to step 1. */
void Big_actor0C_gun_init(BIG_ACTOR0C_WORK *actor) {
    u8 *gun = (u8 *)actor + actor->state.gun_index * 8;

    gun += 0x424;
    ((BIG_ACTOR0C_GUN *)gun)->sweep_angle = 0;
    ((BIG_ACTOR0C_GUN *)gun)->sweep_speed = 0;
    ((BIG_ACTOR0C_GUN *)gun)->state++;
}

#include "stage_w6_gun.h"
extern u8 Big_actor0C_gun_sweep_tbl[];
extern s16 Big_actor0C_gun_offset_x;
extern s16 Big_actor0C_gun_offset_y;
extern s16 Big_actor0C_gun_offset_z;
s32 Vec_distance_xz(void *, void *);
void Vec_move_by_heading(u8 *, u8 *, s32, s32, s32, s32);
u8 *Shot_alloc(void);
s32 rand(void);

/* Runs a gun: after a random delay, sweeps its angle within 0x190 either side of the
 * rear of the body and lobs a shot of kind 0x06 from its joint when the player is a
 * little to one side of the aim (0x21 to 0x9F). Launch speed and lift come from the
 * distance and height to the player. The end of the arc starts it over with a new delay
 * and sweep (byte 1 of the gun back to 0). */
void Big_actor0C_gun_run(BIG_ACTOR0C_WORK *actor) {
    BIG_ACTOR0C_STATE *state = &actor->state;
    BIG_ACTOR0C_GUN *gun = (W6Gun105DF4 *)((u8 *)state + (state->gun_index * 8 + 0xA4));
    PLAYER_WORK *player = (u8 *)&Player_work;
    SHOT06_WORK *shot;
    s32 aim;
    s32 heading;

    switch (gun->step) {
    case 0:
        gun->step++;
        gun->sweep_speed = (s8)Big_actor0C_gun_sweep_tbl[actor->state.random_value & 7];
        gun->shot_cooldown = 0;
        gun->start_delay = (rand() & 0x1F) + 0x10;
    case 1:
        if (gun->shot_cooldown != 0) {
            gun->shot_cooldown--;
        }
        if (gun->start_delay == 0) {
            if (((gun->sweep_angle + gun->sweep_speed + 0x190) & 0xFFF) < 0x320) {
                gun->sweep_angle = (gun->sweep_angle + gun->sweep_speed) & 0xFFF;
                aim = ((s32 (*)(u8 *, u8 *, s32, s32))Vec_turn_step)((u8 *)actor + 0x180 + (8 - state->gun_index) * 8, &player->x,
                                    (actor->heading + gun->sweep_angle + 0x800) & 0xFFF, 0x800);
                if (gun->shot_cooldown == 0 && (u16)(aim + 0x9F) < 0x7F) {
                    shot = Shot_alloc();
                    if (shot != NULL) {
                        gun->shot_cooldown = 0x14;
                        shot->flags = 3;
                        shot->kind = 6;
                        shot->variant = 0x80;
                        /* 0x180: the model joints, 8 bytes each */
                        *(W6Muzzle105DF4 *)&shot->x = *(W6Muzzle105DF4 *)((u8 *)actor + 0x180 + (8 - state->gun_index) * 8);
                        shot->x_fixed = shot->x << 16;
                        shot->y_fixed = shot->y << 16;
                        shot->z_fixed = shot->z << 16;
                        heading = ((u16)actor->heading + (u16)gun->sweep_angle + 0x800) & 0xFFF;
                        *(u16 *)&shot->aim_heading = heading;
                        Vec_move_by_heading(&shot->x, &shot->x_fixed, heading, Big_actor0C_gun_offset_x << 4, Big_actor0C_gun_offset_y << 4, Big_actor0C_gun_offset_z << 4);
                        shot->hit_word = Vec_distance_xz(&player->x, &actor->x) / 24;
                        shot->launch_lift = (player->y - actor->y >= 0
                                                     ? player->y - actor->y
                                                     : actor->y - player->y) / 20;
                        Sound_call2(0x145, &shot->x);
                    }
                }
            } else {
                gun->step = 0;
            }
        } else {
            gun->start_delay--;
        }
        break;
    }
}

/* Step 0 of the volley (byte 0x434): clears its counters and goes on to step 1. */
void Big_actor0C_volley_init(BIG_ACTOR0C_WORK *actor) {
    actor->state.volley_timer = 0;
    actor->state.volley_interval = 0;
    actor->state.volley_state++;
}

s32 Big_actor0C_shot_spawn(BIG_ACTOR0C_WORK *actor, s32 side);

/* Volley step 1: when the delay at 0x38C is over, reads the shot count and interval
 * from the row at 0x460, then fires one shot each interval from alternate sides and
 * waits 120 frames before the next volley. */
void Big_actor0C_volley_run(BIG_ACTOR0C_WORK *actor)
{
    BIG_ACTOR0C_STATE *work = &actor->state;
    BIG_ACTOR0C_FROM_434 *volley = &actor->state.volley_state;

    switch (volley->volley_step) {
    case 0:
        volley->volley_step++;
        volley->unk_436 = 0;
    case 1:
        if ((u16)work->volley_delay == 0) {
            volley->volley_step++;
            volley->volley_shots = *work->volley_row + 1;
            volley->volley_timer = (work->volley_row)[1];
            volley->volley_interval = (work->volley_row)[1];
        }
        break;
    case 2:
        if (--volley->volley_timer < 0) {
            if (--volley->volley_shots == 0) {
                volley->volley_step = 1;
                work->volley_delay = 0x78;
            } else {
                Big_actor0C_shot_spawn(actor, volley->volley_shots & 1);
            }
            volley->volley_timer = (u16)volley->volley_interval;
        }
        break;
    }
}

/* Step 0 of the homing shot (byte 0x43C): restores the colour, stops tinting each
 * part by itself (flag 0x4000), shows the part at 0x450 and adds one to byte 0xD, the
 * count of broken parts. */
void Big_actor0C_homing_init(BIG_ACTOR0C_WORK *actor) {
    OBJ_WORK *part;

    actor->color = 0x4210;
    actor->state.unk_440 = 0;
    actor->state.homing_timer = 0;
    actor->state.homing_state++;
    actor->broken_count++;
    part = actor->state.rear_part;
    actor->state.own_flags = (u16) (actor->state.own_flags & 0xBFFF);
    part->flags |= 2;
    actor->state.unk_45E = 0;
}

#include "stage_shot_80106278.h"
extern s16 Big_actor0C_homing_offset_x;
extern s16 Big_actor0C_homing_offset_y;
extern s16 Big_actor0C_homing_offset_z;

/* Homing shot, step 1: when the player is on the rear side of the body (within 0x400 of
 * straight behind, seen from the part at 0x450), takes a shot of kind 0x02 and holds it
 * behind the body while it charges (flag 0x800); once the shot says it is ready, sets
 * its delay byte negative to let it go. Then waits the frames of Big_actor_param_tbl
 * byte 0xD. Hits can free the charging shot first. */
void Big_actor0C_homing_run(BIG_ACTOR0C_WORK *actor) {
    BIG_ACTOR0C_STATE *work = &actor->state;
    PLAYER_WORK *player = (u8 *)&Player_work;
    BIG_ACTOR0C_FROM_43C *state = &actor->state.homing_state;
    SHOT_WORK *shot;
    u16 value;

    switch (actor->state.homing_step) {
    case 0:
        actor->state.homing_step++;
        actor->state.unk_43E = 0;
    case 1:
        if (Vec_facing_check((void *)((s32)work->rear_part + 0x14), (actor->heading + 0x800) & 0xFFF, 0x400,
                          &player->x, player->heading, 0x800) != 0) {
            work->charge_shot = Shot_alloc();
            if (work->charge_shot != NULL) {
                shot = work->charge_shot;
                shot->flags = 1;
                shot->kind = 2;
                shot->x4 = 0;
                shot->variant = 0;
                shot->xD = 1;
                *(Short80106278 *)&shot->x = *(Short80106278 *)&actor->x;
                *(Long80106278 *)&shot->x_fixed = *(Long80106278 *)&actor->x_fixed;
                Vec_move_by_heading(&shot->x, &shot->x_fixed, actor->heading, Big_actor0C_homing_offset_x << 4, Big_actor0C_homing_offset_y << 4,
                              Big_actor0C_homing_offset_z << 4);
                work->own_flags |= 0x800;
                state->homing_step++;
            }
        }
        break;
    case 2:
        shot = actor->state.charge_shot;
        if (actor->state.own_flags & 0x800) {
            if ((s8)shot->xC != 0) {
                actor->state.homing_step++;
                *(s8 *)&shot->xC += -0x80;
                value = Big_actor_param_tbl[actor->kind][0xD];
                actor->state.own_flags &= 0xF7FF;
                actor->state.homing_timer = value;
            }
            *(Short80106278 *)&shot->x = *(Short80106278 *)&actor->x;
            *(Long80106278 *)&shot->x_fixed = *(Long80106278 *)&actor->x_fixed;
            Vec_move_by_heading(&shot->x, &shot->x_fixed, actor->heading, Big_actor0C_homing_offset_x << 4, Big_actor0C_homing_offset_y << 4,
                          Big_actor0C_homing_offset_z << 4);
        } else {
            actor->state.homing_step++;
            actor->state.homing_timer = Big_actor_param_tbl[actor->kind][0xD];
        }
        break;
    case 3:
        if (--actor->state.homing_timer < 0) {
            actor->state.homing_step = 0;
            actor->state.unk_43E = 0;
            actor->state.unk_45E = 0;
        }
        break;
    }
}

typedef struct {
    u8 pad00[8];
    s32 hit;        /* 0x08, damage in the low 24 bits, kind of hit above */
    u8 pad0C[4];
    s16 life;       /* 0x10 */
    u8 pad12[2];
} HitZone_80106550;

typedef struct {
    u8 pad00[6];
    u16 color;      /* 0x06 */
} Part_80106550;

typedef struct {
    u8 pad00[0x15E];
    u16 color;      /* 0x15E */
} Holder_80106550;

typedef struct {
    u8 pad00[2];
    u8 kind;        /* 0x02 */
    u8 pad03[0x11];
    s16 pos[4];     /* 0x14 */
    u8 pad1C[0x52];
    s16 life;       /* 0x6E */
    u8 pad70[0xEE];
    u16 color;      /* 0x15E */
    u8 pad160[0x20];
    Part_80106550 parts[8]; /* 0x180 */
} Actor_80106550;

typedef struct {
    u16 flags;      /* 0x00 */
    u8 pad02[8];
    s16 damage;     /* 0x0A, damage added up since the last heavy hit */
    u8 pad0C[4];
    HitZone_80106550 zoneB; /* 0x10 */
    HitZone_80106550 zoneC; /* 0x24 */
    u8 pad38[0x28];
    void *effect;   /* 0x60 */
    u8 pad64[4];
    HitZone_80106550 zoneD; /* 0x68 */
    HitZone_80106550 zoneE; /* 0x7C */
    HitZone_80106550 zoneA; /* 0x90 */
    u8 padA4[0x2C];
    Holder_80106550 *body;  /* 0xD0 */
    u8 padD4[0xA];
    u16 timer;      /* 0xDE */
} Work_80106550;

#define START_80106550(actor) ((Work_80106550 *)((u8 *)(actor) + 0x380))

/* Takes this frame's hits on the five hit zones. A hit of a damaging kind lowers the
 * zone's life, flashes its part and plays a sound; a zone at 0 life clears its flag bit
 * and runs its break routine. Enough hits while a shot charges free the shot. The
 * first zone's life is also the object's life. Other hits only make a sound. Returns 1. */
s32 Big_actor0C_damage_take(void *arg) {
    extern void (*Big_actor0C_break_tbl[])();
    extern u8 Big_actor0C_zone_part_tbl[];
    s32 Sound_call2();
    Actor_80106550 *actor = arg;
    Work_80106550 *work;
    HitZone_80106550 *zones[5] = {
        &START_80106550(actor)->zoneA, &START_80106550(actor)->zoneB, &START_80106550(actor)->zoneC, &START_80106550(actor)->zoneD, &START_80106550(actor)->zoneE,
    };
    HitZone_80106550 *zone;
    s32 damage;
    s32 i;

    work = START_80106550(actor);
    for (i = 0; i < 5; i++) {
        zone = zones[i];
        if (zone->life > 0) {
            damage = zone->hit & 0xFFFFFF;
            if (damage != 0) {
                if (zone->hit & 0x38000000) {
                    zone->life -= damage;
                    if (zone->life <= 0) {
                        zone->life = 0;
                        damage = Big_actor_param_tbl[actor->kind][9];
                        work->flags &= ~(2 << i);
                        Big_actor0C_break_tbl[i](actor);
                        work->timer = Big_actor_param_tbl[actor->kind][0xC];
                    }
                    if (work->flags & 0x800) {
                        work->timer++;
                        if (work->timer >= Big_actor_param_tbl[actor->kind][0xC]) {
                            work->timer = 0;
                            Shot_free(work->effect);
                            work->flags &= 0xF7FF;
                        }
                    }
                    if (work->flags & 0x80) {
                        work->damage += damage;
                        if ((zone->hit & 0x20000000) || work->damage >= Big_actor_param_tbl[actor->kind][9]) {
                            Sound_call2(0xA2, actor->pos);
                            work->damage = 0;
                        } else {
                            Sound_call2(0xA0, actor->pos);
                        }
                    } else {
                        Sound_call2(0xA0, actor->pos);
                    }
                    if (i != 0) {
                        if (!(work->flags & 0x3C)) {
                            work->flags |= 0x1000;
                        }
                        actor->parts[Big_actor0C_zone_part_tbl[i]].color = 0x7FFF;
                        if (i < 3) {
                            actor->parts[Big_actor0C_zone_part_tbl[i] - 1].color = 0x7FFF;
                        }
                    } else {
                        work->body->color = 0x7FFF;
                        actor->color = 0x7FFF;
                        actor->life = work->zoneA.life;
                    }
                } else {
                    Sound_call2(0xA3, actor->pos);
                }
            }
        }
    }
    return 1;
}
#undef START_80106550

u8 *Effect_alloc(void);

/* Break routine of the second hit zone: a blast (effect 0x80) at joint 4, hides parts
 * 3 and 4 and counts one more broken part. */
void Big_actor0C_break1(BIG_ACTOR0C_WORK *actor) {
    EFFECT80_WORK *effect = Effect_alloc();

    if (effect != NULL) {
        effect->flags = 5;
        effect->kind = 0x80;
        effect->variant = 0x42;
        effect->sound_on = 1;
        effect->blast_row = 2;
        *(ActorVector *)&effect->pos_x = *(ActorVector *)&actor->joint4_x;
    }
    actor->part3_hidden = -1;
    actor->part4_hidden = -1;
    actor->broken_count++;
}

/* Break routine of the third hit zone: a blast at joint 6, hides parts 5 and 6 and
 * counts one more broken part. */
void Big_actor0C_break2(BIG_ACTOR0C_WORK *actor) {
    EFFECT80_WORK *effect = Effect_alloc();

    if (effect != NULL) {
        effect->flags = 5;
        effect->kind = 0x80;
        effect->variant = 0x42;
        effect->sound_on = 1;
        effect->blast_row = 2;
        *(ActorVector *)&effect->pos_x = *(ActorVector *)&actor->joint6_x;
    }
    actor->part5_hidden = -1;
    actor->part6_hidden = -1;
    actor->broken_count++;
}

/* Break routine of the fourth hit zone: a blast at joint 8, hides part 8 and counts
 * one more broken part. */
void Big_actor0C_break3(BIG_ACTOR0C_WORK *actor) {
    EFFECT80_WORK *effect = Effect_alloc();

    if (effect != NULL) {
        effect->flags = 5;
        effect->kind = 0x80;
        effect->variant = 0x42;
        effect->sound_on = 1;
        effect->blast_row = 2;
        *(ActorVector *)&effect->pos_x = *(ActorVector *)&actor->joint8_x;
    }
    actor->part8_hidden = -1;
    actor->broken_count++;
}

/* Break routine of the fifth hit zone: a blast at joint 7, hides part 7 and counts
 * one more broken part. */
void Big_actor0C_break4(BIG_ACTOR0C_WORK *actor) {
    EFFECT80_WORK *effect = Effect_alloc();

    if (effect != NULL) {
        effect->flags = 5;
        effect->kind = 0x80;
        effect->variant = 0x42;
        effect->sound_on = 1;
        effect->blast_row = 2;
        *(ActorVector *)&effect->pos_x = *(ActorVector *)&actor->joint7_x;
    }
    actor->part7_hidden = -1;
    actor->broken_count++;
}

/* Break routine of the first hit zone: a blast at the actor kept at 0x450, which is
 * then hidden. */
void Big_actor0C_break0(BIG_ACTOR0C_WORK *actor) {
    EFFECT80_WORK *effect = Effect_alloc();

    if (effect != NULL) {
        effect->flags = 5;
        effect->kind = 0x80;
        effect->variant = 0x42;
        effect->sound_on = 1;
        effect->blast_row = 2;
        *(ActorVector *)&effect->pos_x = (*(ActorVector *)&((OBJ_WORK *)actor->state.rear_part)->x);
    }
    (actor->state.rear_part)[0] &= 0xFD;
}

extern u8 Player_body_pos[];
extern s16 Big_actor0C_shot_offset_x;
extern s16 Big_actor0C_shot_offset_y;
extern s16 Big_actor0C_shot_offset_z;
void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, s32 *);
typedef struct { s16 x, y, z, pad; } Vec_80106B08;

/* Fires a shot of kind 0x00, variant 4, from joint 2, offset to the side picked by
 * `side`, with sound 0x144. Returns 0 when no shot is free. */
s32 Big_actor0C_shot_spawn(BIG_ACTOR0C_WORK *actor, s32 side) {
    SHOT00_WORK *shot = Shot_alloc();
    BIG_ACTOR0C_STATE *state = &actor->state;
    u8 *matrix;

    if (shot != 0) {
        shot->flags = 1;
        shot->variant = 4;
        shot->kind = 0;
        shot->target_pos = Player_body_pos;
        *(Vec_80106B08 *)&shot->x = *(Vec_80106B08 *)&actor->joint2_x;
        shot->x_fixed = shot->x << 16;
        shot->y_fixed = shot->y << 16;
        shot->z_fixed = shot->z << 16;
        if (side != 0) {
            Vec_move_by_heading(&shot->x, &shot->x_fixed, actor->heading, Big_actor0C_shot_offset_x << 4, Big_actor0C_shot_offset_y << 4, Big_actor0C_shot_offset_z << 4);
        } else {
            Vec_move_by_heading(&shot->x, &shot->x_fixed, actor->heading, Big_actor0C_shot_offset_x << 4, Big_actor0C_shot_offset_y << 4, -Big_actor0C_shot_offset_z << 4);
        }
        matrix = &shot->matrix[0];
        *(s32 *)&state->scratch_x = 0;
        *(s32 *)&state->scratch_z = 0;
        state->scratch_x = 0xC00;
        state->scratch_y = (u16)actor->heading;
        state->scratch_z = 0;
        RotMatrixYXZ(&state->scratch_x, matrix);
        state->scratch_fixed[0] = 0x200;
        state->scratch_fixed[1] = 0x200;
        state->scratch_fixed[2] = 0x200;
        state->scratch_fixed_w = 0;
        ScaleMatrix(matrix, (s32 *)(&state->scratch_fixed[0]));
        Sound_call2(0x144, &actor->x);
        return 1;
    }
    return 0;
}

#include "stage_w11_vec106c.h"
extern u8 Player_pos_fixed[];
extern int rand(void);
s32 Vec_heading(ActorVector *, ActorVector *);
void Effect11_ring_spawn(s32 kind, s32 type, s32 count, u16 *pos);
void Swing_Camera2(s32, s32, s32, u8 *);

/* Picks a point 0x100 to 0x280 units from the player in the direction of the heading
 * from the player to this object, spawns effect 0x10 (variants 0 and 1) and a burst
 * of effect 0x11 pieces there, and shakes the camera. No hit is added here. */
void Big_actor0C_player_burst_spawn(BIG_ACTOR0C_WORK *actor) {
    PLAYER_WORK *player = (u8 *)&Player_work;
    EFFECT10_WORK *effect;
    s32 speed;
    s32 angle;

    *(ActorVector *)&actor->state.scratch_x = *(ActorVector *)&player->x;
    *(Vec32_80106C90 *)&actor->state.scratch_fixed[0] = *(Vec32_80106C90 *)Player_pos_fixed;
    speed = ((rand() & 3) << 7) + 0x100;
    angle = Vec_heading((ActorVector *)(&player->x), (ActorVector *)(&actor->x));
    Vec_move_by_heading(&actor->state.scratch_x, &actor->state.scratch_fixed[0], (angle + ((rand() & 3) << 5)) & 0xFFF, speed << 4, 0, 0);
    effect = Effect_alloc();
    if (effect != 0) {
        effect->flags = 5;
        effect->kind = 0x10;
        effect->variant = 0;
        effect->table_row = 0;
        *(ActorVector *)&effect->state.pos_x = *(ActorVector *)&actor->state.scratch_x;
        effect->state.pos_y = -1;
    }
    effect = Effect_alloc();
    if (effect != 0) {
        effect->flags = 5;
        effect->kind = 0x10;
        effect->variant = 1;
        effect->table_row = 0;
        *(ActorVector *)&effect->state.pos_x = *(ActorVector *)&actor->state.scratch_x;
        effect->state.pos_y = -1;
    }
    Swing_Camera2(0x10, 0x400, 0x2000, &actor->x);
    Effect11_ring_spawn(1, 0, 8, (u16 *)(&actor->state.scratch_x));
}

#include "stage_pos_106e4c.h"

/* Every 16th call leaves effect 0x10, variant 1, under the body. The point moved
 * ahead into 0x3C8 is not the one the effect gets. */
void Big_actor0C_trail_spawn(BIG_ACTOR0C_WORK *actor) {
    BIG_ACTOR0C_STATE *work = &actor->state;
    EFFECT10_WORK *effect;

    if (actor->state.trail_timer == 0) {
        effect = Effect_alloc();
        if (effect != NULL) {
            *(Pos106E4C *)&actor->state.scratch_x = *(Pos106E4C *)&actor->x;
            *(Long106E4C *)&actor->state.scratch_fixed[0] = *(Long106E4C *)&actor->x_fixed;
            Vec_move_by_heading(&actor->state.scratch_x, &actor->state.scratch_fixed[0], actor->heading, 0x1000, 0, 0);
            effect->flags = 5;
            effect->kind = 0x10;
            effect->variant = 1;
            if (actor->state.bob_y != -1) {
                effect->table_row = 1;
            } else {
                effect->table_row = 2;
            }
            *(Pos106E4C *)&effect->state.pos_x = *(Pos106E4C *)&actor->x;
            effect->state.pos_y = -1;
        }
    }
    work->trail_timer = ((u16)work->trail_timer + 1) & 0xF;
}

/* Spawns effect 0x10 (variants 0 and 1) and a burst of effect 0x11 pieces a short way
 * ahead of the object. */
void Big_actor0C_burst_spawn(BIG_ACTOR0C_WORK *actor) {
    typedef struct { s16 x, y, z, pad; } SVec80106F6C;
    typedef struct { s32 x, y, z, pad; } Vec80106F6C;
    EFFECT10_WORK *effect;
    u8 *pos;

    *(SVec80106F6C *)&actor->state.scratch_x = *(SVec80106F6C *)&actor->x;
    *(Vec80106F6C *)&actor->state.scratch_fixed[0] = *(Vec80106F6C *)&actor->x_fixed;
    pos = &actor->state.scratch_x;
    Vec_move_by_heading(pos, &actor->state.scratch_fixed[0], actor->heading, 0x1000, 0, 0);
    effect = Effect_alloc();
    if (effect != NULL) {
        effect->flags = 5;
        effect->kind = 0x10;
        effect->variant = 0;
        effect->table_row = 0;
        *(SVec80106F6C *)&effect->state.pos_x = *(SVec80106F6C *)&actor->state.scratch_x;
        effect->state.pos_y = -1;
    }
    effect = Effect_alloc();
    if (effect != NULL) {
        effect->flags = 5;
        effect->kind = 0x10;
        effect->variant = 1;
        effect->table_row = 0;
        *(SVec80106F6C *)&effect->state.pos_x = *(SVec80106F6C *)&actor->state.scratch_x;
        effect->state.pos_y = -1;
    }
    Effect11_ring_spawn(1, 0, 8, (u16 *)pos);
}

void Big_actor0C_r1_free();

/* Has no code of its own: only calls Big_actor0C_r1_free. */
void Big_actor0C_r1_free_unused(void) {
    Big_actor0C_r1_free();
}

extern void (*Big_actor0C_r2_act_tbl[])();

/* Runs the action picked by byte 9, passing the work area at 0x380, then steps the
 * animation unless byte 0xD is non-zero. */
void Big_actor0C_r2_main(OBJ_WORK *actor) {
    Big_actor0C_r2_act_tbl[actor->act](actor, (u8 *)actor + 0x380);
    if ((s8)actor->xD == 0) {
        Obj_anim_step((UpdateActor *)actor);
    }
}

/* Action 0: sets up scale, the model of this variant and animation 0, then goes to
 * action 1. */
void Big_actor0C_r2_act_init(OBJ_WORK *actor) {
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x42100200;
    actor->flags = (u8) (actor->flags | 2);
    Obj_model_set((s32) actor, (s32) (&actor->variant));
    Obj_anim_set(actor, 0, 0);
    actor->xD = 0;
    actor->act = 1;
    actor->step = 0;
}

/* Action 1: while the step byte is 0 (nothing here changes it), drifts 2 units in x
 * and -1 in y each frame. */
void Big_actor0C_r2_act_drift(OBJ_WORK *actor) {
    if (actor->step == 0) {
        actor->x = (u16) ((u16)actor->x + 2);
        actor->y = (u16) ((u16)actor->y - 1);
    }
}

extern u8 Big_actor0C_trail_pos[];
void *Actor12_masked_spawn();
/* Action 2: sets the model up again with parts 3 to 8 hidden, takes a three-row trail
 * for itself and stores it in `out`, then goes to action 3, which does nothing. */
void Big_actor0C_r2_act2(OBJ_WORK *actor, s32 *out) {
    u8 *table[4];
    u32 i;
    s32 trail;

    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x42100200;
    actor->flags |= 2;
    Obj_model_set((s32)actor, (s32)(&actor->variant));
    Obj_anim_set(actor, 0, 0);
    for (i = 3; i < 9; i++) {
        ((s8 *)actor)[i * 4 + 0xFB] = -1;
    }
    actor->act = 3;
    actor->step = 0;
    actor->xD++;
    table[0] = Big_actor0C_trail_pos;
    trail = Actor12_masked_spawn(actor, 3, table[0]);
    *out = trail;
    (*(u8 *)&((ACTOR12_WORK *)trail)->frame_count) = 7;
}

/* Does nothing. */
void Big_actor0C_r2_act3(EVE_WORK *work) {
}

/* Entry: runs the mode routine. */
void Npc_main(NPC_WORK *obj) {
    Npc_mode_tbl[obj->mode](obj);
}

extern u8 Npc_examine_box[];
void Obj_model_set(s32, s32);
void Npc_play(UpdateActor *);

/* Sets up a townsperson: model, scale by kind, home point and facing, and how near
 * the player must be for it to run (more when options bit 4 is set). The low three
 * bits of the options pick its first action. Runs one frame at once. */
void Npc_init(SpawnActor *actor) {
    SpawnState *state = &actor->state;

    actor->flags |= 2;
    if (actor->variant) {
        Obj_model_set((s32)actor, (s32)&actor->variant);
    } else {
        Obj_model_set((s32)actor, 0);
    }
    if (actor->kind == 0x26) {
        actor->scale_xy = 0x01D701D7;
        actor->scale_z_color.word = 0x1D7;
    } else if (actor->kind == 0x24 || actor->kind == 0x30 ||
               actor->kind == 0x42 || actor->kind == 0x53 ||
               actor->kind == 0x5C || actor->kind == 0x44) {
        actor->scale_xy = 0x021A021A;
        actor->scale_z_color.word = 0x21A;
    } else if (actor->kind == 0x5E) {
        actor->scale_xy = 0x020001C0;
        actor->scale_z_color.word = 0x180;
    } else {
        actor->scale_xy = 0x02000200;
        actor->scale_z_color.word = 0x200;
    }
    actor->scale_z_color.halves.color = 0x4210;
    state->mode = 2;
    state->timer = 0;
    if (actor->options & 0x10) {
        state->range = 10000;
    } else {
        state->range = 5000;
    }
    state->home = actor->pos;
    state->homeAngle = actor->heading;
    actor->examine_box = Npc_examine_box;
    actor->pitch = 0;
    actor->roll = 0;
    actor->speed_x = 0;
    actor->speed_z = 0;
    actor->life = 0;
    actor->life_max = 0;
    actor->life_before = 0;
    actor->body_box = 0;
    actor->mode = 1;
    actor->step = 0;
    actor->xB = 0;
    actor->act = actor->options & 7;
    Obj_anim_set(actor, 0, 0);
    Npc_play((UpdateActor *)actor);
}

extern ActorParams Npc_shadow_tbl[];
s32 Npc_ahead_near_player(NPC_WORK *, s16, s32);
void Npc_talk_try(NPC_WORK *);
extern void (*Npc_act_tbl[])(UpdateActor *);

/* One frame of a townsperson; does nothing while the player is out of its range.
 * Takes an examine by the player, runs the action for byte 9, then keeps the actor
 * on the floor (unless options bit 5), steps the animation and queues its shadow. */
void Npc_play(UpdateActor *actor) {
    ActorParams *params = &Npc_shadow_tbl[actor->kind];
    UpdateState *state = &actor->state;

    if (!(Npc_ahead_near_player((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
        return;
    }
    saveActorPose(actor);
    if (state->flags & 2) {
        Npc_talk_try(actor);
    }
    Npc_act_tbl[actor->step](actor);

    finishActorUpdate(actor, state, params);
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
 * These bodies recur across the whole game -- Npc_free alone has 144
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
    u8      param0;                  /* 0x00E placement number that sizes the path, in units of 8 */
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
    s8      anim_end;                 /* 0x0A7 signed state flag */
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
    u8      act;                  /* 0x009 routine */
    u8      padA[0xC - 0xA];
    u8      voice;                  /* 0x00C */
    u8      options;                  /* 0x00D next-routine; bit 7 = force */
    u8      padE[0x14 - 0xE];
    u16     x;                 /* 0x014 world X */
    u16     y;                 /* 0x016 */
    u16     z;                 /* 0x018 world Z */
    u8      pad1A[0x56 - 0x1A];
    u16     heading;                 /* 0x056 facing angle (12-bit) */
    u8      pad58[0xAC - 0x58];
    u8      anim_no;                 /* 0x0AC requested action id */
    u8      padAD[0x348 - 0xAD];
    u16     talk_flags;                /* 0x348 flag bits */
    u8      talk_saved_anim;                /* 0x34A action id to run on arrival */
    u8      talk_step;                /* 0x34B subtask refcount */
    s16     talk_saved_heading;                /* 0x34C target angle */
    s16     talk_turn_rate;                /* 0x34E turn rate */
} ACTOR_WORK;

typedef struct PL_WORK2 {
    u8      flags;                  /* 0x000 status flag bits */
    u8      pad1[0x9 - 0x1];
    u8      act;                  /* 0x009 routine */
    u8      step;                  /* 0x00A sub-routine */
    u8      padB[0x14 - 0xB];
    u16     x;                 /* 0x014 world X */
    u16     y;
    u16     z;                 /* 0x018 world Z */
} PL_WORK2;

typedef struct GAME_WORK2 {
    s8      routine_0;
} GAME_WORK2;

/* A 16.16 vector read as halves, as Vec_offset_by_heading writes it. */
typedef struct {
    s16 x_frac, x, y_frac, y, z_frac, z, w_frac, w;
} OFS;

/* Aggregate spelling is load-bearing: as a scalar, GCC 2.7 proves it cannot
 * alias a struct store and hoists the load above it. See LESSONS. */
extern s8 Talk_work[];

s32  Camera_in_move(void);
s16  Angle_turn_step(s16, s16, s16);
s32  MojiTaskKill();

/* Trap mode 2: frees the actor. */
void Npc_free(void) {
    ((void (*)())Actor_free)();
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Npc_act_stand(NPC_WORK *work) {
    Npc_stand_step_tbl[work->step](work);
}

extern u8 Npc_stand_wait_tbl[][16];

s32 Npc_idle_anim_get(u8 kind);
s32 rand(void);

/* Standing, step 0: plays the idle animation and picks a random wait from the row
 * that the placement byte at 0xE selects. */
void Npc_act_stand_start(StageNpc *npc) {
    u8 *waits = Npc_stand_wait_tbl[npc->param0 & 3];

    npc->action = Npc_idle_anim_get(npc->kind);
    npc->timer = waits[rand() & 0xF];
    npc->step++;
}

s32 Npc_gesture_anim_get(u8 kind);

/* Standing, step 1: when the wait ends, plays a gesture animation. Kind 0x49 then
 * waits 120 frames in the next step and every other kind 1. */
void Npc_act_stand_wait(StageNpc *npc) {
    if (--npc->timer == 0) {
        if (npc->kind == 0x49) {
            npc->timer = 120;
        } else {
            npc->timer = 1;
        }
        npc->action = Npc_gesture_anim_get(npc->kind);
        npc->step++;
    }
}

/* Standing, step 2: waits for the timer and the end of the animation. Kind 0x49 plays
 * animation 9 and goes to step 3; other kinds start again at step 0. */
void Npc_act_stand_gesture(NPC_WORK *actor) {
    s16 timer;
    s16 left;

    timer = actor->timer;
    if (((timer == 0) || (left = timer - 1, actor->timer = left, ((left << 0x10) == 0))) && (actor->anim_end < 0)) {
        if (actor->kind == 0x49) {
            actor->anim_no = 9;
            actor->step++;
            return;
        }
        actor->step = 0U;
    }
}

/* Standing, step 3: when the animation ends, starts again at step 0. */
void Npc_act_stand_after(NPC_WORK *actor) {
    if (actor->anim_end < 0) {
        actor->step = 0;
    }
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Npc_act_patrol(NPC_WORK *work) {
    Npc_patrol_step_tbl[work->step](work);
}

s32 Npc_speed_get(void *, s32);

/* Patrol, step 0: the path is a straight line of (byte 0xE) * 8 frames of walking.
 * Sets the walking speed and the frames left to the far end. */
void Npc_act_patrol_start(StageNpc *npc) {
    npc->u.path.back = 0;
    npc->u.path.length = npc->param0 * 8;
    npc->u.path.left = npc->u.path.length;
    npc->speedX = Npc_speed_get(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->step++;
}

extern u8 Npc_patrol_choice_tbl[], Npc_patrol_time_tbl[], Npc_patrol_back_time_tbl[];
s32 Npc_walk_anim_get(u8 kind);

/* Patrol, step 1: picks at random to walk on, stand, or turn back (not when at the
 * start of the line) and how long. Options bits 4 and 5 choose the row of choices. */
void Npc_act_patrol_pick(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *waits = Npc_patrol_time_tbl;
    u8 *choices = Npc_patrol_choice_tbl + (actor->options & 0x30);
    u8 choice = choices[rand() & 0xF];

    switch (choice) {
    case 0:
        actor->action = Npc_walk_anim_get(actor->kind);
        actor->speed = Npc_speed_get(actor, 1);
        break;
    case 1:
        waits += 0x10;
        actor->action = Npc_idle_anim_get(actor->kind);
        break;
    default:
        if (state->lane == state->limit) {
            choice = 0xFF;
        } else {
            actor->action = Npc_walk_anim_get(actor->kind);
            if (state->returning != 0) {
                actor->targetAngle = state->homeAngle;
            } else {
                actor->targetAngle = (state->homeAngle + 0x800) & 0xFFF;
            }
            waits = Npc_patrol_back_time_tbl;
        }
        break;
    }
    state->timer = waits[rand() & 0xF];
    if (choice != 0xFF) {
        actor->phase += choice + 1;
    }
}

/* Townsperson patrol, walking: one frame forward. At the end of the line it
   takes a facing from the placement byte and goes to step 5; when the walk
   time is up it picks again (step 1); with the player just ahead it stands
   and goes to step 9. */
void Npc_act_patrol_walk(NpcActor *actor) {
    Obj_move_by_heading(actor, actor->speed, 0, 0);
    if (--actor->state.patrol.lane == 0) {
        if (actor->state.patrol.returning != 0) {
            actor->targetAngle = (actor->padE[1] & 0xF) << 8;
        } else {
            actor->targetAngle = ((u8) actor->padE[1] >> 4) << 8;
        }
        actor->phase = 5;
    } else if (--actor->state.patrol.timer == 0) {
        actor->phase = 1;
    } else if (Npc_ahead_near_player((void *) actor, 0x40, 0x64) & 0xFF) {
        actor->action = Npc_idle_anim_get(actor->kind);
        actor->state.patrol.timer = 0x3C;
        actor->phase = 9;
    }
}

/* Counts the timer at 0x350 down and then goes back to step 1. */
void Npc_act_patrol_wait(NPC_WORK *actor) {
    if (--actor->timer == 0) {
        actor->step = 1;
    }
}

/* Patrol, step 4: turns round on the spot, then walks the other way. The frames left
 * become the frames already walked. */
void Npc_act_patrol_turn_back(WORK *actor) {
    s16 turn = Angle_turn_step(actor->targetAngle, actor->angle, 0x40);

    if (turn == 0) {
        actor->step = 1;
        actor->back = 1 - actor->back;
        actor->left = actor->length - actor->left;
    }
    actor->angle = (actor->angle + turn) & 0xFFF;
}

s16 Angle_turn_step(s16 target, s16 current, s16 step);

/* Patrol, step 5: turns at the end of the line, then stands for 20 frames. */
void Npc_act_patrol_end_turn(StageNpc *npc) {
    s16 turn = Angle_turn_step(npc->targetAngle, npc->angle, 0x40);

    if (turn == 0) {
        npc->timer = 20;
        npc->action = Npc_idle_anim_get(npc->kind);
        npc->step++;
    }
    npc->angle = (npc->angle + turn) & 0xFFF;
}

/* Patrol, step 6: after the wait, plays a gesture animation for 70 frames. */
void Npc_act_patrol_end_wait(StageNpc *npc) {
    if (--npc->timer == 0) {
        npc->action = Npc_gesture_anim_get(npc->kind);
        npc->timer = 70;
        npc->step++;
    }
}

/* Patrol, step 7: when the 70 frames end, sets the facing to go back along the line.
 * Kind 0x49 first plays animation 9 (step 10); other kinds turn at once (step 8). */
void Npc_act_patrol_end_gesture(NPC_WORK *actor) {
    u16 timer;
    u8 kind;
    u8 kind_now;
    NPC_STATE *state;

    state = &actor->talk_flags;
    if (actor->anim_end < 0) {
        kind = actor->kind;
        if (kind != 0x49) {
            actor->anim_no = Npc_idle_anim_get(kind);
        }
    }
    timer = (u16)state->timer - 1;
    state->timer = timer;
    if ((timer << 0x10) == 0) {
        kind_now = actor->kind;
        if (kind_now == 0x49) {
            actor->anim_no = 9;
            actor->step = 0xAU;
        } else {
            actor->anim_no = Npc_walk_anim_get(kind_now);
            actor->step++;
        }
        if (state->back != 0) {
            actor->turn_a = (u16) (u16)state->home_heading;
        } else {
            actor->turn_a = (u16) (((u16)state->home_heading + 0x800) & 0xFFF);
        }
        state->left = (u16) (u16)state->length;
    }
}

/* Patrol, step 8: turns to the new direction. After a walk back it is also put at its
 * home point and facing again, so that errors do not build up. */
void Npc_act_patrol_end_back(WORK *actor) {
    s16 turn = Angle_turn_step(actor->targetAngle, actor->angle, 0x40);

    actor->angle = (actor->angle + turn) & 0xFFF;
    if (turn == 0) {
        actor->step = 1;
        if (actor->back != 0) {
            actor->pos = actor->homePos;
            actor->posFxX = actor->pos.x << 16;
            actor->posFxY = actor->pos.y << 16;
            actor->posFxZ = actor->pos.z << 16;
            actor->angle = actor->homeAngle;
        }
        actor->back = 1 - actor->back;
    }
}

/* Townsperson patrol, blocked by the player: when the wait ends and the
   player is still just ahead, either waits 60 frames more (within 5 frames of
   the start of the line) or turns back (step 4). With the way clear it picks
   again (step 1). */
void Npc_act_patrol_blocked(NPC_WORK *actor) {
    u16 time_left;

    time_left = (u16)actor->timer - 1;
    actor->timer = time_left;
    if ((time_left << 0x10) == 0) {
        if (Npc_ahead_near_player(actor, 0x40, 0x64) & 0xFF) {
            if (actor->u.path.left >= (actor->u.path.length - 5)) {
                actor->timer = 0x3CU;
                return;
            }
            actor->anim_no = Npc_walk_anim_get(actor->kind);
            actor->step = 4;
            actor->turn_a = (s16) (((u16)actor->heading + 0x800) & 0xFFF);
            return;
        }
        actor->step = 1;
    }
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

/* Patrol, step 10: when the animation ends, goes on to the turn in step 8. */
void Npc_act_patrol_end_anim(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->step = 8;
        npc->action = Npc_walk_anim_get(npc->kind);
    }
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Npc_act_circuit(NPC_WORK *work) {
    Npc_circuit_step_tbl[work->step](work);
}

/* Circuit, step 0: the course is two straight sides of (byte 0xE) * 8 frames joined by
 * half turns. Clears the flags for the side, the direction and the turning. */
void Npc_act_circuit_start(NPC_WORK *actor) {
    actor->u.path.back = 0;
    actor->u.path.left = 0;
    actor->u.path.reversed = 0;
    actor->speed_y = 0;
    actor->speed_z = 0;
    actor->u.path.length = actor->param0 * 8;
    actor->u.path.side_left = actor->u.path.length;
    actor->step++;
}

extern u8 Npc_circuit_choice_tbl[], Npc_circuit_time_tbl[];

/* Circuit, step 1: picks at random to go on (straight or round the bend), stand, or
 * turn back the other way, and how long. Options bit 3 makes it run. */
void Npc_act_circuit_pick(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *waits = Npc_circuit_time_tbl;

    switch (Npc_circuit_choice_tbl[rand() & 0xF]) {
    case 0:
        if (state->lane == 0) {
            actor->phase += 1;
        } else {
            actor->phase += 2;
        }
        if (actor->options & 8) {
            actor->speed = Npc_speed_get(actor, 2);
            actor->action = 2;
        } else {
            actor->speed = Npc_speed_get(actor, 1);
            actor->action = Npc_walk_anim_get(actor->kind);
        }
        waits = Npc_circuit_time_tbl;
        break;
    case 1:
        actor->action = Npc_idle_anim_get(actor->kind);
        waits += 0x10;
        actor->phase += 3;
        break;
    case 2:
        actor->action = Npc_walk_anim_get(actor->kind);
        waits += 0x20;
        state->laneAngle = (actor->rot.y + 0x800) & 0xFFF;
        actor->phase += 4;
        break;
    }
    state->timer = waits[rand() & 0xF];
}

void Obj_move_by_heading(NpcActor *, s16, s16, s16);

/* Circuit, step 2: walks a straight side, then goes on to the half turn. At the home end
 * of the first side (its start, or its last frame the other way round) the position and
 * facing are set back to the home point. With the player in the way it stops for 60 frames. */
void Npc_act_circuit_side(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;

    if (state->reversed == 0 && state->returning == 0 && state->stepsLeft == state->limit) {
        actor->rot.y = state->homeAngle;
        actor->pos = state->home;
        actor->fixed.x = actor->pos.x << 16;
        actor->fixed.y = actor->pos.y << 16;
        actor->fixed.z = actor->pos.z << 16;
    } else if (state->reversed != 0 && state->returning == 0 && state->stepsLeft == 1) {
        actor->rot.y = (state->homeAngle + 0x800) & 0xFFF;
        actor->pos = state->home;
        actor->fixed.x = actor->pos.x << 16;
        actor->fixed.y = actor->pos.y << 16;
        actor->fixed.z = actor->pos.z << 16;
    }
    Obj_move_by_heading(actor, actor->speed, 0, 0);
    if (--state->stepsLeft == 0) {
        actor->targetAngle = (actor->rot.y + 0x800) & 0xFFF;
        state->lane = 1 - state->lane;
        actor->phase = 1;
    } else if (--state->timer == 0) {
        actor->phase = 1;
    } else if ((u8)Npc_ahead_near_player((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
        actor->action = Npc_idle_anim_get(actor->kind);
        state->timer = 60;
        actor->phase = 6;
    }
}

/* Circuit, step 3: walks round a half turn, at the turn rate in the byte at 0xF. It
 * stops for 60 frames if the player is in the way. */
void Npc_act_circuit_bend(NPC_WORK *actor) {
    NPC_STATE *state = &actor->talk_flags;
    s16 turn;

    turn = Angle_turn_step(actor->turn_a, actor->heading, (s8)actor->param1);
    if ((actor->u.path.reversed == 0 && turn < 0) || (actor->u.path.reversed != 0 && turn > 0)) {
        turn = -turn;
    }
    if (turn == 0) {
        state->back = 1 - (u16)state->back;
        state->side_left = (u16)state->length;
        state->left = 1 - (u16)state->left;
        actor->step = 1;
    } else if (--state->timer != 0) {
        if ((u8)Npc_ahead_near_player((void *)actor, 0x40, 0x64)) {
            actor->anim_no = Npc_idle_anim_get(actor->kind);
            state->timer = 0x3C;
            actor->step = 6;
            return;
        }
    } else {
        actor->step = 1;
    }
    actor->heading = ((u16)actor->heading + turn) & 0xFFF;
    Obj_move_by_heading((void *)actor, actor->speed_x, 0, 0);
}

/* Counts the timer at 0x350 down and then goes back to step 1. */
void Npc_act_circuit_wait(NPC_WORK *actor) {
    if (--actor->timer == 0) {
        actor->step = 1;
    }
}

/* Circuit, step 5: turns round on the spot to go round the course the other way, at the
 * rate in the word at 0x350. */
void Npc_act_circuit_turn_back(WORK *actor) {
    s16 turn = Angle_turn_step(actor->turn_target, actor->angle, actor->turn_rate);

    if (turn == 0) {
        if (actor->left != 0) {
            actor->back = 1 - actor->back;
        }
        actor->step = 1;
        actor->reversed = 1 - actor->reversed;
        actor->side_left = actor->length - actor->side_left + 1;
    }
    actor->angle = (actor->angle + turn) & 0xFFF;
}

/* Townsperson circuit, blocked by the player: when the wait ends and the
   player is still just ahead it turns to go round the other way (step 5),
   writing 0x64 to the timer word that the turn uses as its rate. With the way
   clear it picks again (step 1). */
void Npc_act_circuit_blocked(NPC_WORK *actor) {
    u16 time_left;

    time_left = (u16)actor->timer - 1;
    actor->timer = time_left;
    if ((time_left << 0x10) == 0) {
        if (Npc_ahead_near_player(actor, 0x40, 0x64) & 0xFF) {
            actor->anim_no = Npc_walk_anim_get(actor->kind);
            actor->timer = 0x64U;
            actor->step = 5;
            actor->u.path.turn_target = (s16) (((u16)actor->heading + 0x800) & 0xFFF);
            return;
        }
        actor->step = 1;
    }
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Npc_act_wander(NPC_WORK *work) {
    Npc_wander_step_tbl[work->step](work);
}

/* Wander, step 0: the area reaches (byte 0xE) * 16 in x and (byte 0xF) * 16 in z to
 * each side of the home point. */
void Npc_act_wander_start(StageNpc *npc) {
    npc->speedX = Npc_speed_get(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    ((NPC_WORK *)npc)->u.wander.reach_x = npc->param0 * 16;
    ((NPC_WORK *)npc)->u.wander.reach_z = npc->param1 * 16;
    npc->step++;
}

extern u8 Npc_wander_choice_tbl[], Npc_wander_2A_choice_tbl[], Npc_wander_run_tbl[], Npc_wander_2A_run_tbl[], Npc_wander_time_tbl[];

/* Wander, step 1: picks at random to walk or run, stand, or turn to a random angle, and
 * how long. Kind 0x2A can also run in a circle, when it is near its home point. */
void Npc_act_wander_pick(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;
    u8 *choices;
    u8 *runChances;
    u8 *waits;
    u8 choice;
    u16 x;
    u16 z;

    if (actor->kind == 0x2A) {
        choices = Npc_wander_2A_choice_tbl;
        runChances = Npc_wander_2A_run_tbl;
        waits = Npc_wander_time_tbl;
    } else {
        choices = Npc_wander_choice_tbl;
        runChances = Npc_wander_run_tbl;
        waits = Npc_wander_time_tbl;
    }
    choice = choices[rand() & 0xF];
    switch (choice) {
    case 0:
        if ((actor->options & 8) || runChances[rand() & 0xF]) {
            actor->action = 2;
            actor->speed = Npc_speed_get(actor, 2);
        } else {
            actor->action = Npc_walk_anim_get(actor->kind);
            actor->speed = Npc_speed_get(actor, 1);
        }
        break;
    case 1:
        actor->action = Npc_idle_anim_get(actor->kind);
        break;
    case 2:
        x = actor->pos.x - state->home.x + (state->width >> 1);
        z = actor->pos.z - state->home.z + (state->depth >> 1);
        if (x < state->width && z < state->depth) {
            actor->speed = Npc_speed_get(actor, 1);
            actor->action = 2;
        } else {
            choice = 0xFF;
        }
        break;
    default:
        actor->targetAngle = rand() & 0xFFF;
        actor->action = Npc_walk_anim_get(actor->kind);
        state->nextPhase = 1;
        break;
    }
    state->timer = waits[rand() & 0xF];
    if (choice != 0xFF) {
        actor->phase += choice + 1;
    }
}

/* Wander, step 2: walks or runs forward and turns off the edges of its area. With the
 * player in the way it picks again; kind 0x2A turns round instead. */
void Npc_act_wander_walk(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;

    if ((u8)Npc_ahead_near_player((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
        if (actor->kind == 0x2A) {
            state->savedPhase = actor->phase;
            state->savedAction = actor->action;
            actor->phase = 6;
        } else {
            actor->phase = 1;
        }
        return;
    }
    Obj_move_by_heading(actor, actor->speed, 0, 0);
    if (actor->pos.x > state->home.x + state->width) {
        actor->pos.x = state->home.x + state->width;
        actor->phase = 5;
        state->nextPhase = 2;
        actor->targetAngle = 0x1000 - actor->rot.y;
        state->timer += 10;
    } else if (actor->pos.x < state->home.x - state->width) {
        actor->pos.x = state->home.x - state->width;
        actor->phase = 5;
        state->nextPhase = 2;
        actor->targetAngle = 0x1000 - actor->rot.y;
        state->timer += 10;
    }
    if (actor->pos.z > state->home.z + state->depth) {
        actor->pos.z = state->home.z + state->depth;
        actor->phase = 5;
        actor->targetAngle = (0x800 - actor->rot.y) & 0xFFF;
        state->nextPhase = 2;
        state->timer += 10;
    } else if (actor->pos.z < state->home.z - state->depth) {
        actor->pos.z = state->home.z - state->depth;
        actor->phase = 5;
        actor->targetAngle = (0x800 - actor->rot.y) & 0xFFF;
        state->nextPhase = 2;
        state->timer += 10;
    }
    actor->fixed.x = actor->pos.x << 16;
    actor->fixed.y = actor->pos.y << 16;
    actor->fixed.z = actor->pos.z << 16;
    if (--state->timer == 0) {
        actor->phase = 1;
    }
}

/* Counts the timer at 0x350 down and then goes back to step 1. */
void Npc_act_wander_wait(NPC_WORK *actor) {
    if (--actor->timer == 0) {
        actor->step = 1;
    }
}

/* Wandering townsperson, running in a circle: moves forward while turning
   0x80 a frame, until the time is up (step 1). With the player just ahead it
   goes to step 6, the half turn; it first stores the step and animation, but
   no step of the wander action reads them back. */
void Npc_act_wander_circle(NPC_WORK *actor) {
    u16 time_left;
    u8 step;

    if (Npc_ahead_near_player(actor, 0x40, 0x64) & 0xFF) {
        step = actor->step;
        actor->step = 6U;
        actor->u.wander.saved_step = (s16) step;
        actor->u.wander.saved_anim = (s16) actor->anim_no;
        actor->anim_no = Npc_idle_anim_get(actor->kind);
        return;
    }
    time_left = (u16)actor->timer - 1;
    actor->timer = time_left;
    if ((time_left << 0x10) == 0) {
        actor->step = 1U;
    }
    Obj_move_by_heading((NpcActor *) actor, actor->speed_x, 0, 0);
    actor->heading = (u16) (((u16)actor->heading + 0x80) & 0xFFF);
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

/* Wander, step 5: turns to the target angle and then goes to the step held at 0x366. */
void Npc_act_wander_turn(WORK *actor) {
    s16 turn = Angle_turn_step(actor->targetAngle, actor->angle, 0x40);

    if (turn == 0) {
        actor->step = ((NPC_WORK *)actor)->u.wander.next_step;
    }
    actor->angle = (actor->angle + turn) & 0xFFF;
}

/* Wander, step 6: sets up a half turn, after which it picks again (step 1). */
void Npc_act_wander_half_turn(StageNpc *npc) {
    npc->targetAngle = (npc->angle + 0x800) & 0xFFF;
    npc->action = Npc_walk_anim_get(npc->kind);
    ((NPC_WORK *)npc)->u.wander.next_step = 1;
    npc->step = 5;
}

/* Townsperson action 4, the ordinary talk: runs the routine for the talk step
   in byte 0x34B. */
void Npc_act_talk(NPC_WORK *actor) {
    Npc_talk_step_tbl[actor->talk_step](actor);
}

s32 Talk_start(void *, s32, s32, s32);

/* Talk, first step: keeps the facing and animation to return to, sets a turn rate of an
 * eighth of the angle to the player and starts the message numbered at byte 0xC. */
void Npc_act_talk_start(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = Npc_idle_anim_get(actor->kind);
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    Talk_start(&actor->pos, 0, 0, actor->voice);
}

extern s8 Talk_work[];
extern u8 Moji_flag[8];
/* Talk, step 1: faces the player and plays a gesture each time the message opens or turns
 * a page (Moji_flag bit 0x200000); neither with options bit 6. Goes to step 3 at its end. */
void Npc_act_talk_listen(NPC_WORK *actor) {
    u8 *state = &actor->talk_flags;
    u8 *player = (u8 *)&Player_work;

    if (!(actor->options & 0x40)) {
        ((struct { s16 v; } *)(&actor->heading))->v = ((u16)actor->heading + Vec_turn_step(&actor->x, player + 0x14, actor->heading, actor->talk_turn_rate)) & 0xFFF;
        if (*(s32 *)Moji_flag & 0x200000) {
            actor->anim_no = Npc_gesture_anim_get(actor->kind);
            state[3] = state[3] + 1;
        }
    }
    if (Talk_work[0] == 0) {
        state[3] = 3;
        *(u16 *)state &= 0xFFFB;
        actor->anim_no = Npc_idle_anim_get(actor->kind);
    }
}

extern s32 Player_pos;

/* Talk, step 2: faces the player while the gesture plays, then returns to step 1.
 * Goes to step 3 when the message has ended. */
void Npc_act_talk_gesture(NPC_WORK *actor) {
    actor->heading = (s16) (((u16) actor->heading + Vec_turn_step(&actor->x, &Player_pos, actor->heading, actor->talk_turn_rate)) & 0xFFF);
    if (actor->anim_end < 0) {
        actor->anim_no = Npc_idle_anim_get(actor->kind);
        actor->talk_step--;
    }
    if (*Talk_work == 0) {
        actor->talk_step = 3U;
        actor->talk_flags = (u16) (actor->talk_flags & 0xFFFB);
        actor->anim_no = Npc_idle_anim_get(actor->kind);
    }
}

typedef struct {
    u8 pad0[0xA];
    u8 phase;
    u8 padB[0x34A - 0xB];
    u8 savedAction;
} Actor_801096AC;

/* Tells whether the interrupted animation and step are ones where the actor was already
 * turning (animation 1 at step 4, 5 or 8; animation 3 at step 4 or 5). */
u8 Npc_talk_return_skip_check(NpcActor *arg) {
    Actor_801096AC *actor = (void *)arg;

    switch (actor->savedAction) {
    case 1:
        switch (actor->phase) {
        case 4:
        case 5:
        case 8:
            return 1;
        }
        break;
    case 3:
        switch (actor->phase) {
        case 4:
        case 5:
            return 1;
        }
        break;
    }
    return 0;
}

u8 Npc_talk_return_skip_check(NpcActor *actor);

/* Talk, last step: turns back to the old facing, then resumes the old animation and the
 * action in the options. No turn back with options bit 7 or if it was turning before. */
void Npc_act_talk_return(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = Angle_turn_step(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || Npc_talk_return_skip_check(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

/* Townsperson action 4, the ordinary talk: runs the routine for the talk step
   in byte 0x34B. */
void Npc_act_talk2(NPC_WORK *actor) {
    Npc_talk2_step_tbl[actor->talk_step](actor);
}

/* Talk, first step: keeps the facing and animation to return to, sets a turn rate of an
 * eighth of the angle to the player and starts the message numbered at byte 0xC. */
void Npc_act_talk2_start(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = Npc_idle_anim_get(actor->kind);
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    Talk_start(&actor->pos, 0, 0, actor->voice);
}

/* Talk, step 1: faces the player and plays a gesture each time the message opens or turns
 * a page (Moji_flag bit 0x200000); neither with options bit 6. Goes to step 3 at its end. */
void Npc_act_talk2_listen(NPC_WORK *actor) {
    u8 *state = &actor->talk_flags;
    u8 *player = (u8 *)&Player_work;

    if (!(actor->options & 0x40)) {
        ((struct { s16 v; } *)(&actor->heading))->v = ((u16)actor->heading + Vec_turn_step(&actor->x, player + 0x14, actor->heading, actor->talk_turn_rate)) & 0xFFF;
        if (*(s32 *)Moji_flag & 0x200000) {
            actor->anim_no = Npc_gesture_anim_get(actor->kind);
            state[3] = state[3] + 1;
        }
    }
    if (Talk_work[0] == 0) {
        state[3] = 3;
        *(u16 *)state &= 0xFFFB;
        actor->anim_no = Npc_idle_anim_get(actor->kind);
    }
}

/* Talk, last step: turns back to the old facing, then resumes the old animation and the
 * action in the options. No turn back with options bit 7 or if it was turning before. */
void Npc_act_talk2_return(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = Angle_turn_step(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || Npc_talk_return_skip_check(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

/* Townsperson action 4, the ordinary talk: runs the routine for the talk step
   in byte 0x34B. */
void Npc_act_talk_side(NPC_WORK *actor) {
    Npc_talk_side_step_tbl[actor->talk_step](actor);
}

/* Talk, first step: with the player in front, the usual talk. If not, plays animation
 * 3 or 4 by the side the player is on (no turn) and starts the next message number. */
void Npc_act_talk_side_start(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;
    u8 voice;

    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    if ((u8)Npc_ahead_near_player((struct ACTOR_WORK *)actor, 0xFA, 0xC8)) {
        actor->action = Npc_idle_anim_get(actor->kind);
        state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        state->step++;
        voice = actor->voice;
    } else {
        /* This keeps the result of the comparison, not the turn itself. */
        if ((state->turnRate = Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x20) > 0)) {
            actor->action = 3;
        } else {
            actor->action = 4;
        }
        state->step = 4;
        voice = actor->voice + 1;
    }
    Talk_start(&actor->pos, 0, 0, voice);
}

extern s8 Talk_work[];

/* Talk from the side, step 4: when the message has ended, plays animation 5 or 6, to
 * match the side chosen at the start. */
void Npc_act_talk_side_end(StageNpc *npc) {
    NpcTalk *talk = &npc->talk;

    if (Talk_work[0] == 0) {
        talk->flags &= ~4;
        if (talk->turnRate != 0) {
            npc->action = 5;
        } else {
            npc->action = 6;
        }
        talk->step++;
    }
}

/* Talk from the side, step 5: when that animation ends, resumes the old animation and
 * the action in the options. */
void Npc_act_talk_side_return(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->action = Npc_idle_anim_get(npc->kind);
        npc->action = npc->talk.arrivalAction;
        npc->talk.flags |= 2;
        npc->routine = npc->nextRoutine & 7;
    }
}

/* Townsperson action 4, the ordinary talk: runs the routine for the talk step
   in byte 0x34B. */
void Npc_act_talk_save(NPC_WORK *actor) {
    Npc_talk_save_step_tbl[actor->talk_step](actor);
}

extern s32 Camera_pitch;
s32 Vec_heading(ActorVector *, ActorVector *);
void Camera_shot_start(ActorFixed *, s32, s32, s32);

/* Talk with a camera shot, first step: puts the player in action 0x10, aims the camera at
 * the speaker and works out the turn rate toward the player. */
void Npc_act_talk_save_start(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;
    ActorFixed target;
    ActorVector pos;

    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    player->flags &= ~2;
    /* Going through `player` here would change the code. */
    ((NpcPlayer *)&Player_work)->routine = 0x10;
    ((NpcPlayer *)&Player_work)->step = 0;
    pos = actor->pos;
    target.x = actor->pos.x;
    target.y = actor->pos.y - 0x30;
    target.z = actor->pos.z;
    Camera_shot_start(&target, 0x100, Vec_heading(&pos, &player->pos), Camera_pitch + 0x6C);
    actor->action = Npc_idle_anim_get(actor->kind);
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    state->step++;
}

/* Talk with a camera shot, step 1: faces the player and starts the message once the
 * camera has stopped moving. */
void Npc_act_talk_save_open(NPC_WORK *work) {
    PL_WORK2 *player = &Player_work;

    if (Camera_in_move() == 0) {
        Talk_start(&work->x, 0xD, 0, work->voice);
        work->talk_step++;
    }
    work->heading = (work->heading + Vec_turn_step(&work->x, &player->x, work->heading, work->talk_turn_rate)) & 0xFFF;
}

extern s32 Player_pos;
extern s8 Game_work;

/* Talk with the camera on the speaker, while the message shows: keeps turning
   to the player. When the message closes it ends the camera shot and skips to
   the turn back. If the game goes to its save routine (6) it moves on one
   step to wait for the return. */
void Npc_act_talk_save_listen(NPC_WORK *actor) {
    actor->heading = (s16) (((u16) actor->heading + Vec_turn_step(&actor->x, &Player_pos, actor->heading, actor->talk_turn_rate)) & 0xFFF);
    if (*Talk_work == 0) {
        actor->talk_flags = (u16) (actor->talk_flags & 0xFFFB);
        actor->talk_step += 2;
        actor->anim_no = Npc_idle_anim_get(actor->kind);
        Camera_shot_end();
        return;
    }
    if (Game_work == 6) {
        actor->talk_step++;
    }
}

/* Talk that led to the save screen: once the game is back in play (routine
   3), clears the text tasks, shows message 0xDC and goes back one step. */
void Npc_act_talk_save_after(void *actor_ptr) {
    NPC_WORK *actor = actor_ptr;
    if (*(s8 *)&Game_work == 3) {
        MojiTaskKill();
        MojiTaskExec2(0, 0xDC);
        actor->talk_step--;
    }
}

/* Talk with a camera shot, step 4: turns back and, when the camera is still, frees the
 * player and resumes the old animation and the action in the options. */
void Npc_act_talk_save_return(NPC_WORK *actor) {
    PL_WORK2 *player = &Player_work;
    s16 turn = Angle_turn_step(actor->talk_saved_heading, actor->heading, actor->talk_turn_rate);

    if ((turn == 0) || (actor->options & 0x80)) {
        if (Camera_in_move() == 0) {
            player->flags |= 2;
            Player_work.act = 0;
            Player_work.step = 0;
            actor->anim_no = actor->talk_saved_anim;
            actor->talk_flags |= 2;
            actor->act = actor->options & 7;
        }
    }
    actor->heading = (actor->heading + turn) & 0xFFF;
}

/* Townsperson action 4, the ordinary talk: runs the routine for the talk step
   in byte 0x34B. */
void Npc_act_talk_anim8(NPC_WORK *actor) {
    Npc_talk_anim8_step_tbl[actor->talk_step](actor);
}

/* Talk with animation 8, first step: starts the animation and the message and keeps the
 * facing and animation to return to. */
void Npc_act_talk_anim8_start(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    u8 old = actor->action;

    actor->action = 8;
    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = old;
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &Player_pos, actor->rot.y, 0x800)) >> 3;
    Talk_start(&actor->pos, 0, 0, actor->voice);
}

/* Talk with animation 8, step 1: faces the player until the message ends, then plays
 * animation 9. */
void Npc_act_talk_anim8_listen(NPC_WORK *actor) {
    actor->heading = (actor->heading + Vec_turn_step(&actor->x, &Player_work.x, actor->heading, actor->talk_turn_rate)) & 0xFFF;
    if (Talk_work[0] == 0) {
        actor->anim_no = 9;
        actor->talk_flags &= ~4;
        actor->talk_step++;
    }
}

/* Talk with animation 8, step 2: turns back; when turned and the animation has ended,
 * resumes the old animation and the action in the options. */
void Npc_act_talk_anim8_return(NPC_WORK *actor) {
    s16 turn;

    turn = Angle_turn_step(actor->talk_saved_heading, actor->heading, actor->talk_turn_rate);
    if ((actor->anim_end < 0) && ((turn << 0x10) == 0)) {
        actor->anim_no = Npc_idle_anim_get(actor->kind);
        actor->anim_no = (u8) actor->talk_saved_anim;
        actor->talk_flags = (u16) (actor->talk_flags | 2);
        actor->act = (s8) (actor->options & 7);
    }
    actor->heading = (s16) (((u16) actor->heading + turn) & 0xFFF);
}

extern NpcActor *Player_examine_obj;

/* If this actor is the one the player examines, starts a talk: action 6 for
   kind 0x34, 7 for kind 0x11, 8 for kind 0x49, else 4; talk step 0, flag 4
   set and flag 2 cleared. */
void Npc_talk_try(NPC_WORK *actor) {
    NPC_WORK *work = (u8 *)actor;
    NPC_WORK *examined = (u8 *)Player_examine_obj;
    NPC_STATE *talk_state = &work->talk_flags;

    if (examined == work) {
        if (examined->kind == 0x34) {
            examined->act = 6;
        } else if (examined->kind == 0x11) {
            examined->act = 7;
        } else if (examined->kind == 0x49) {
            examined->act = 8;
        } else {
            examined->act = 4;
        }
        talk_state->talk_step = 0;
        talk_state->talk_flags = (talk_state->talk_flags | 4) & 0xFFFD;
    }
}

/* Returns the number of the gesture animation for a kind; random (8 or 9) for kind 0x53. */
s32 Npc_gesture_anim_get(u8 kind) {
    switch (kind) {
    case 0x0:
    case 0x50:
        return 0;
    case 0x11:
        return 1;
    case 0x39:
        return 0;
    case 0x2A:
        return 9;
    case 0x53:
        return (rand() & 1) | 8;
    default:
        return 8;
    }
}

/* Returns the number of the idle animation: 1 for kind 0x11 and 0 for the others. */
s32 Npc_idle_anim_get(u8 kind) {
    return kind == 0x11;
}

/* Returns the number of the walk animation: 0 for kinds 0x39, 0x4C and 0x4D and 1 for others. */
s32 Npc_walk_anim_get(u8 kind) {
    switch (kind) {
    case 0x39:
    case 0x4C:
    case 0x4D:
        return 0;
    }
    return 1;
}

extern u8 Npc_walk_speed_tbl[];
/* Returns a speed for the actor's kind: mode 1 is the walking speed from a table, any
 * other mode a faster (running) speed. */
s32 Npc_speed_get(void *obj, s32 mode) {
    NpcActor *actor = obj;
    if ((mode & 0xFF) != 1) {
        if (actor->kind == 0x2A) {
            return 0x40;
        }
        if (actor->kind == 5) {
            return 0x140;
        }
        return 0x180;
    }
    return Npc_walk_speed_tbl[actor->kind];
}

/* Tests whether the point `ahead` world units in front of the object is within `range` of the player on both X and Z.
   Height is not looked at. */
s32 Npc_ahead_near_player(NPC_WORK *obj, s16 ahead, s32 range) {
    extern void Vec_offset_by_heading(void *, s32, s32, s32, s32);
    extern s16 Player_pos_z;
    NPC_WORK *work = (u8 *)obj;
    struct { s16 x0, x2, x4, x6, x8, xA, xC, xE; } ofs;
    s32 ox;
    s32 oz;
    s32 dx;
    s32 dz;

    Vec_offset_by_heading(&ofs, work->heading, (s16)(ahead << 4), 0, 0);
    ox = ofs.x2;
    oz = ofs.xA;
    dx = range + ((u16)work->x + ox - *(u16 *)&Player_pos);
    dz = range + ((u16)work->z + oz - *(u16 *)&Player_pos_z);
    if ((u16)dx < (u16)range * 2) {
        if ((u16)dz < (u16)range * 2) {
            return 1;
        }
    }
    return 0;
}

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
    ((ACTOR12_EMITTER_WORK *)emitter)->frame_count = 0;
    ((ACTOR12_EMITTER_WORK *)emitter)->examine_box = 0;
    emitter[0x88] = 3;
    emitter[6] |= 0x20;
    emitter[0x89] = 0x3F;
    work->owner = owner[1];
    emitter[0x8B] = count;
    emitter[0x93] = 0;
    ((ACTOR12_EMITTER_WORK *)emitter)->particle_color = 0x2E808080;
    ((ACTOR12_EMITTER_WORK *)emitter)->anim_steps = 0;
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
void Actor12_draw_mask_set(ACTOR12_EMITTER_WORK *trail, s32 alpha) {
    trail->draw_mask = (s8) (alpha & 0x3F);
}

extern s32 (*Actor12_variant_tbl[])();

/* Calls the handler selected by byte 3, passing the actor and its sub-block at 0x88. */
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

RODATA_FILE(02);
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

extern void Actor1D_r3_init(OBJ_WORK *, void *);
extern void Actor1D_circle_move(OBJ_WORK *, void *);

/* Keeps the old position and angles; the first frame (byte 8 at 0) runs the init routine and starts animation 0,
   later frames fly the circle and step the animation. */
void Actor1D_r3_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    if (actor->routine == 0) {
        Actor1D_r3_init(actor, &actor->state);
        Obj_anim_set(actor, 0, 0);
        actor->routine++;
    } else {
        Actor1D_circle_move(actor, &actor->state);
        Obj_anim_step(actor);
    }
}

/* Loads the model at scale 0x100 and fills the flight record: speed, height of the bob, frames in one bob, turn
   per frame, phase 0 and the placed height as the base. The numbers are fixed here and pass through bytes 0xC to
   0xF; nothing is read from the placement but the variant. One other than 0 is slower and turns the other way. */
void Actor1D_r3_init(OBJ_WORK *bird, void *path) {
    OBJ_WORK *actor = (u8 *)bird;
    s16 *flight = path;

    actor->flags |= 2;
    Obj_model_set((s32)actor, 0);
    *(s32 *)&actor->scale_x = 0x1000100;
    *(s32 *)&actor->scale_z = 0x100;
    actor->color = 0x4210;
    actor->xD = 5;
    actor->body_box = 0;
    actor->xE = 0x14;
    if (actor->variant != 0) {
        actor->xC = 0x1C;
        *(s8 *)&actor->xF = -0x10;
    } else {
        actor->xC = 0x20;
        actor->xF = 0x10;
    }
    flight[0] = (s8)actor->xC * 10;
    flight[1] = (s8)actor->xD * 10;
    flight[2] = (s8)actor->xE * 10;
    flight[3] = (s8)actor->xF;
    flight[4] = 0;
    flight[5] = (u16)actor->y;
}

extern s16 Sin64_tbl[];

/* Moves forward and turns by a fixed step, so it flies a circle, and bobs the height on a sine around the
   base height while the period is above 0. */
void Actor1D_circle_move(OBJ_WORK *self, void *flight) {
    OBJ_WORK *actor = (u8 *)self;
    s16 *circle = flight;

    Obj_move_by_heading((NpcActor *)actor, circle[0], 0, 0);
    actor->heading = ((u16)actor->heading + (u16)circle[3]) & 0xFFF;
    if (circle[2] > 0) {
        actor->y = (u16)circle[5] + ((circle[1] * Sin64_tbl[(circle[4] << 6) / circle[2]]) >> 12);
        actor->y_fixed = actor->y << 16;
        circle[4]++;
        circle[4] %= circle[2];
    }
}

extern void (*Actor2B_act_tbl[])(void *);

/* Runs the action (byte 9) and steps the animation while byte 0xD is 0. */
void Actor2B_main(OBJ_WORK *actor) {
    Actor2B_act_tbl[actor->act](actor);
    if ((s8)actor->xD == 0) {
        Obj_anim_step((UpdateActor *)actor);
    }
}

#include "stage_w6_move.h"
extern u8 Scene_work[];

/* Action 0: picks the set-up by the scene's shot. Shot 0 plays animation 2 and goes to action 1; shots 2, 4
   and 6 play animation 0, take the position of the scene's actor 0, 0x39A lower, and go to action 3. Byte 0xD
   is raised, which holds the animation still. */
void Actor2B_act_init(OBJ_WORK *actor) {
    SCENE_WORK *scene;
    OBJ_WORK *lead;

    actor->flags |= 2;
    Obj_model_set((s32)actor, (s32)(&actor->variant));
    scene = Scene_work;
    switch (Scene_shot) {
    case 0:
        *(s32 *)&actor->scale_x = 0x02000200;
        *(s32 *)&actor->scale_z = 0x200;
        actor->color = 0x4210;
        Obj_anim_set(actor, 2, 0);
        actor->act = 1;
        break;
    case 2:
    case 4:
    case 6:
        *(s32 *)&actor->scale_x = 0x04000400;
        *(s32 *)&actor->scale_z = 0x400;
        actor->color = 0x4210;
        Obj_anim_set(actor, 0, 0);
        lead = scene->actors[0];
        *(W6SVec *)&actor->x = *(W6SVec *)&lead->x;
        actor->y += 0x39A;
        *(W6LVec *)&actor->x_fixed = *(W6LVec *)&lead->x_fixed;
        actor->y_fixed += 0x39A;
        Obj_anim_step((UpdateActor *)actor);
        actor->act = 3;
        break;
    }
    actor->step = 0;
    actor->xD++;
}

/* On the first step, starts animation 2 and advances. */
void Actor2B_act_anim2(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 2, 0);
        actor->step++;
    }
}

/* Action 2: sets animation 3 once and clears byte 0xD so that it plays. */
void Actor2B_act2(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 3, 0);
        actor->xD = 0;
        actor->step++;
    }
}

extern u8 *Scene_actors;

/* Action 3: each frame takes the position of the scene's actor 0, 0x39A lower (y grows downward), and lets
   the animation run. */
void Actor2B_act_follow(UpdateActor *actor)
{
    UpdateActor *lead;

    ((u8 *)actor)[0xD] = 0;
    lead = (UpdateActor *)Scene_actors;
    actor->pos = lead->pos;
    actor->pos.y += 0x39A;
    actor->fixed = lead->fixed;
    actor->fixed.y += 0x39A;
}

extern void (*Actor2B_r1_act_tbl[])(void *);

/* Runs the action (byte 9) and steps the animation while byte 0xD is 0. */
void Actor2B_r1_main(OBJ_WORK *actor) {
    Actor2B_r1_act_tbl[actor->act](actor);
    if ((s8)actor->xD == 0) {
        Obj_anim_step((UpdateActor *)actor);
    }
}

/* Action 0 of routine 1: loads the model, sets animation 1 and goes to action 1, with the animation held
   still. */
void Actor2B_r1_act_init(OBJ_WORK *actor) {
    actor->flags = (u8) (actor->flags | 2);
    Obj_model_set((s32) actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x200;
    actor->color = 0x4210;
    Obj_anim_set(actor, 1, 0);
    actor->act = 1;
    actor->step = 0;
    actor->xD++;
}

/* On the first step starts animation 1; after that does nothing. */
void Actor2B_r1_act_anim1(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 1, 0);
        actor->step++;
    }
}

#include "stage_vec_8010b4bc.h"
extern void (*Actor2C_mode_tbl[])(u8 *, u8 *);
void Actor2C_color_set(ACTOR2C_WORK *arg0, s16 arg1);
void Obj_anim_set_pose();
void Obj_anim_step_pose();
void Obj_model_build_yaw();

/* Actor 0x2C: keeps the old position, angles and animation number, resets the colour, runs the mode and
   animates. While variant 0 attacks, it rebuilds the model with a joint turned to the gun's heading. It then
   adds its hit sphere 0x400 ahead; once it is leaving or out of life the sphere gets state 0x80. */
void Actor2C_main(ACTOR2C_WORK *actor) {
    ACTOR2C_FROM_308 *body;
    u8 *pose;
    Long8010B4BC ahead;
    s32 gone;

    *(Short8010B4BC *)&actor->prev_x = *(Short8010B4BC *)&actor->x;
    *(Long8010B4BC *)&actor->prev_x_fixed = *(Long8010B4BC *)&actor->x_fixed;
    *(Short8010B4BC *)&actor->prev_pitch = *(Short8010B4BC *)&actor->pitch;
    actor->prev_anim_no = actor->anim_no;
    actor->random_value = rand();
    Actor2C_color_set(actor, 0x4210);
    body = &actor->controller;
    Actor2C_mode_tbl[actor->mode](actor, body);
    if (actor->variant == 0 && (actor->action_flags & 4)) {
        pose = (u8 *)0x1F800140;
        if (actor->prev_anim_no != actor->anim_no) {
            Obj_anim_set_pose(actor, actor->anim_no, 0);
        } else {
            Obj_anim_step_pose(actor);
        }
        /* pose is in the scratchpad: the second value turns the gun joint */
        *(u16 *)(pose + 2) = ((u16)body->gun_heading - ((u16)actor->heading - 0x800)) & 0xFFF;
        Obj_model_build_yaw(actor);
    } else if (actor->anim_no != actor->prev_anim_no) {
        Obj_anim_set(actor, actor->anim_no, 0);
    } else {
        Obj_anim_step((UpdateActor *)actor);
    }
    Vec_offset_by_heading(&ahead, actor->heading, 0x400, 0, 0);
    Vec_fixed_to_short(&ahead, &body->hit_x);
    body->hit_x += (u16)actor->x;
    body->hit_z += (u16)actor->z;
    body->hit_y = (u16)actor->y - 0x80;
    gone = (body->action_flags & 0xC00) != 0;
    Hit_sphere_add(&body->hit_x, 0x100, 0, 0x8000, actor->id, (s32 *)(&body->hit_word), 0x4880000, 0,
                  gone << 7);
    body->hit_word = 0;
}

extern u8 **Actor_param_tbl;

/* Mode 0. Reads from the placement the top speed (byte 0xC), the distance to drive (0xD), which way to circle
   and how tight (0xE) and a height at offset 0x28 of the state block (0xF). Sets up the sight probe, model
   and life, puts the actor 0x100 below its placed height and goes to mode 1, action 0. */
void Actor2C_init(ACTOR2C_WORK *actor, ACTOR2C_FROM_308 *body) {
    s32 height;
    s32 life;

    body->action_flags = 0;
    body->sight_timer = 0;
    body->gun_heading = ((u16)actor->heading + 0x800) & 0xFFF;
    body->top_speed = (s8)actor->xC * 16;
    body->drive_distance = (s8)actor->xD * 100;
    if (actor->xE & 1) {
        body->action_flags |= 0x80;
    } else if (actor->xE & 2) {
        body->action_flags |= 0x100;
    }
    if (body->action_flags & 0x180) {
        if (actor->xE & 4) {
            body->circle_kind = 1;
            body->circle_timer = 0x200;
        } else {
            body->circle_kind = 2;
            body->circle_timer = 0x100;
        }
    } else {
        body->circle_kind = 0;
        body->circle_timer = 0;
    }
    height = (s8)actor->xF;
    body->cooldown_timer = 0x2D;
    body->bob_phase = 0;
    body->hit_word = 0;
    body->unk_38 = 0;
    body->placed_height = height * 20;
    body->action_flags |= 8;
    Sight_probe_init(&body->sight_probe[0], 0xA, 0);
    Obj_model_set((s32)actor, (s32)(&actor->variant));
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x200;
    *(s32 *)&actor->turn_a = 0;
    Actor2C_color_set(actor, 0x4210);
    if (actor->variant == 1) {
        actor->part2_hidden = -1;
    }
    actor->prev_anim_no = 0xFF;
    actor->anim_no = 0;
    life = Actor_param_tbl[actor->kind][8] * 4;
    actor->body_box = 0;
    actor->speed_x = 0;
    actor->act = 0;
    actor->step = 0;
    actor->xB = 0;
    actor->y += 0x100;
    actor->y_fixed = (u16)actor->y << 16;
    actor->mode = 1;
    actor->life = life;
    actor->life_max = life;
    actor->life_before = life;
}

/* Sets the actor's colour. Variant 0 takes it for the whole object; other variants give it to the first
   three parts and clear the fourth. */
void Actor2C_color_set(ACTOR2C_WORK *actor, s16 colour) {
    s32 i;
    void *part;

    i = 0;
    if (actor->variant == 0) {
        actor->color = colour;
        return;
    }
    actor->color = 0;
    part = actor;
    do {
        ((ACTOR2C_WORK *)part)->part_color = colour;
        i += 1;
        part += 8;
    } while (i < 3);
    actor->last_part_color = 0;
}

void Actor2C_damage_take(ACTOR2C_WORK *actor, ACTOR2C_FROM_308 *body);
void Actor2C_drive_move();
extern s32 (*Actor2C_act_tbl[])();

/* Mode 1. While flag 2 is set it drives (flag 0x40) and takes hits. It picks the animation (1 while variant 1
   attacks, 2 with no life left), runs the action (byte 9) and, when that reports done, chooses the next: wait
   leads to attack, leave or die; attack back to wait with a 0x2D frame cooldown; leave and die end in mode 2. */
void Actor2C_play(ACTOR2C_WORK *actor, ACTOR2C_FROM_308 *body) {
    if (body->action_flags & 2) {
        if (body->action_flags & 0x40) {
            Actor2C_drive_move(actor, body);
        }
        Actor2C_damage_take(actor, body);
    }
    if (actor->anim_no == 0) {
        if (actor->variant == 1 && (body->action_flags & 4)) {
            actor->anim_no = 1;
        }
        if (body->action_flags & 0x800) {
            actor->anim_no = 2;
        }
    } else if (actor->anim_no == 1) {
        if (actor->anim_end == -1) {
            actor->anim_no = 0;
        }
        if (body->action_flags & 0x800) {
            actor->anim_no = 2;
        }
    }
    Actor2C_act_tbl[actor->act](actor, body);
    if (body->action_flags & 1) {
        switch (actor->act) {
        case 1:
            if (body->action_flags & 0x800) {
                actor->act = 4;
            } else {
                if (body->action_flags & 0x200) {
                    actor->act = 3;
                } else {
                    if (body->action_flags & 4) {
                        actor->act = 2;
                    }
                }
            }
            break;
        case 2:
            if (body->action_flags & 0x800) {
                actor->act = 4;
            } else {
                if (body->action_flags & 0x200) {
                    actor->act = 3;
                } else {
                    actor->act = 1;
                    body->cooldown_timer = 0x2D;
                    body->action_flags |= 8;
                }
            }
            break;
        case 3:
            if (body->action_flags & 0x400) {
                actor->mode = 2;
                actor->act = 0;
            } else {
                actor->act = 4;
            }
            break;
        case 4:
            actor->mode = 2;
            actor->act = 0;
            break;
        }
        actor->step = 0;
        body->action_flags &= 0xFFFE;
    }
}

/* Applies the hit received this frame. A damaging hit takes life and flashes the colour; at 0 it flags the
   actor done and dead. Any other hit only makes a sound. */
void Actor2C_damage_take(ACTOR2C_WORK *actor, ACTOR2C_FROM_308 *body) {
    s32 hit = body->hit_word;
    s32 damage = hit & 0xFFFFFF;

    if (damage != 0) {
        if (hit & 0x18000000) {
            actor->life_before = (u16)actor->life;
            actor->life -= damage;
            if (actor->life <= 0) {
                body->action_flags = (body->action_flags & 0xFFC9) | 0x801;
            }
            Sound_call2(0xA0, &body->hit_x);
            Actor2C_color_set(actor, 0x7FFF);
        } else {
            Sound_call2(0xA3, &body->hit_x);
        }
    }
}

typedef struct {
    u8 pad00;
    u8 owner;
    u8 pad02[9];
    u8 step;
    u8 pad0C[0x38];
    s16 pitch;
    u8 pad46[0x10];
    s16 heading;
} Actor_8010BBA0;

typedef struct {
    u8 pad00[0x14];
    u16 flags;
    u8 pad16[6];
    s16 distance;
    s16 topPitch;
    s16 slow;
    s16 turns;
} Work_8010BBA0;

/* The drive, in byte 0xA: speed up to the top speed and run the set distance, then circle (a quarter turn
   wide and fast, or a half turn tight and slower) and brake to a stop. The s16 named pitch here is the forward
   speed. A start also makes two effects of kind 0x15 that follow the actor. */
void Actor2C_drive_move(OBJ_WORK *self, void *state) {
    Actor_8010BBA0 *actor = self;
    Work_8010BBA0 *work = state;
    EFFECT_WORK *trail;

    switch (actor->step) {
    case 0:
        if (work->topPitch == 0 || work->distance == 0) {
            if (work->flags & 0x180) {
                work->flags |= 0x1000;
                actor->pitch = work->slow == 1 ? 0xFB : 0x97;
                actor->step = 2;
            } else {
                actor->pitch = 0;
                actor->step = 4;
            }
        } else {
            actor->pitch = 8;
            work->flags |= 0x1000;
            actor->step = 1;
        }
        break;
    case 1:
        if (actor->pitch < work->topPitch) {
            actor->pitch += 8;
        } else {
            actor->pitch = work->topPitch;
        }
        Obj_move_by_heading((NpcActor *)actor, actor->pitch, 0, 0);
        work->distance -= actor->pitch >> 4;
        if (work->distance <= 0) {
            if (work->flags & 0x180) {
                actor->pitch = work->slow == 1 ? 0xFB : 0x97;
                actor->step = 2;
            } else {
                actor->step = 3;
            }
        }
        break;
    case 2:
        actor->pitch = work->slow == 1 ? 0xFB : 0x97;
        if (work->turns > 0) {
            if (work->flags & 0x80) {
                actor->heading += work->slow == 1 ? 2 : 8;
            } else {
                actor->heading -= work->slow == 1 ? 2 : 8;
            }
            actor->heading &= 0xFFF;
            Obj_move_by_heading((NpcActor *)actor, actor->pitch, 0, 0);
            work->turns--;
        } else {
            actor->step = 3;
        }
        break;
    case 3:
        if (actor->pitch <= 0) {
            actor->step = 4;
        } else {
            Obj_move_by_heading((NpcActor *)actor, actor->pitch, 0, 0);
            actor->pitch -= 0x10;
        }
        break;
    case 4:
        work->flags &= 0xFFBF;
        work->flags |= 0x201;
        break;
    }
    if (work->flags & 0x1000) {
        trail = Effect_alloc();
        if (trail != NULL) {
            trail->flags = 1;
            trail->kind = 0x15;
            trail->variant = 0;
            trail->xC = actor->owner;
            trail->xD = 1;
        }
        trail = Effect_alloc();
        if (trail != NULL) {
            trail->flags = 1;
            trail->kind = 0x15;
            trail->variant = 2;
            trail->xC = actor->owner;
            trail->xD = 1;
        }
        work->flags &= 0xEFFF;
    }
}

/* Bobs the height around -1 by a sine of a frame counter. */
void Actor2C_bob_move(actor, body)
    u8 *actor;
    u8 *body;
{
    s16 height;

    height = ((Sin64_tbl[((ACTOR2C_FROM_308 *)body)->bob_phase & 0x3F] * 5) >> 12) - 1;
    ((ACTOR2C_WORK *)actor)->y = height;
    ((ACTOR2C_WORK *)actor)->y_fixed = height << 16;
    (((ACTOR2C_FROM_308 *)body)->bob_phase)++;
}

/* Action 0: starts effect 0x10 variant 5 at height 0 and rises 0x10 a frame, the parts below height 0 tinted
   blue by depth (it looks like coming out of water; a guess). Above height 0 it sets flags 0x42 (driving and
   active) and goes to action 1. */
void Actor2C_act_rise(ACTOR2C_WORK *actor, ACTOR2C_FROM_308 *body) {
    s32 i;
    s32 level;
    s32 half;
    EFFECT10_WORK *effect;

    actor->color = 0;
    for (i = 0; i < 4; i++) {
        *(s16 *)((u8 *)actor + i * 8 + 0x186) = -0x7DF0;
        if (*(s16 *)((u8 *)actor + i * 8 + 0x182) > 0) {
            level = 0x1F - (*(s16 *)((u8 *)actor + i * 8 + 0x182) >> 5);
            half = level >> 1;
            if (level < 0) {
                level = 0;
            }
            *(u16 *)((u8 *)actor + i * 8 + 0x186) = (level << 10) | ((half << 5) | -0x8000) | half;
        }
    }
    switch (actor->step) {
    case 0:
        actor->flags |= 2;
        effect = Effect_alloc();
        body->splash_effect = effect;
        if (effect != NULL) {
            effect->flags = 5;
            (body->splash_effect)[2] = 0x10;
            (body->splash_effect)[3] = 5;
            ((EFFECT10_WORK *)body->splash_effect)->state.pos_x = (u16)actor->x;
            ((EFFECT10_WORK *)body->splash_effect)->state.pos_y = 0;
            ((EFFECT10_WORK *)body->splash_effect)->state.pos_z = (u16)actor->z;
            Sound_call2(0x149, &actor->x);
        }
        actor->step++;
    case 1:
        actor->y -= 0x10;
        if (actor->y < 0) {
            body->action_flags |= 0x42;
            actor->y = -1;
            actor->act = 1;
            actor->step = 0;
            actor->color = 0x4210;
        }
        actor->y_fixed = actor->y << 16;
        break;
    }
}

void Sight_probe_reset(void *);

/* Action 1, wait: bobs and watches with the sight probe. Variant 0 looks along its gun heading; on seeing the
   player it picks the side to swing the gun and attacks. Variant 1 attacks on a random check every 16 frames of
   sight. Nothing is looked for while the cooldown runs. */
void Actor2C_act_wait(ACTOR2C_WORK *actor, ACTOR2C_FROM_308 *body) {
    PLAYER_WORK *player;

    Actor2C_bob_move(actor, body);
    player = (u8 *)&Player_work;
    if (actor->step == 0) {
        body->gun_heading = ((u16)actor->heading + 0x800) & 0xFFF;
        body->sight_timer = 0;
        actor->step++;
    }
    if (!(body->action_flags & 0x800)) {
        if (body->action_flags & 8) {
            Sight_probe_reset(&body->sight_probe[0]);
            if (--body->cooldown_timer <= 0) {
                body->sight_timer = 0;
                body->action_flags &= 0xFFF7;
            }
        } else if (actor->variant == 0) {
            if (Sight_probe_check_heading((s32)(&body->sight_probe[0]), actor, body->gun_heading)) {
                body->sight_timer = 0;
                if (Vec_turn_step(&actor->x, &player->x, body->gun_heading, 0x800) > 0) {
                    body->action_flags |= 0x15;
                } else {
                    body->action_flags |= 0x25;
                }
            }
        } else if (Sight_probe_check((s32)(&body->sight_probe[0]), actor)) {
            if (!(body->sight_timer & 0xF) && !((u16)body->random_value & 3)) {
                body->action_flags |= 5;
            }
            body->sight_timer += 1;
        }
    }
}

s32 Sight_probe_check(s32, void *);
void Sight_probe_check_heading(s32, void *, s16);
void Actor2C_bob_move();
void Actor2C_pair_attack(OBJ_WORK *arg0, void *arg1);
void Actor2C_gun_attack(void *arg0, void *arg1);

/* Action 2, attack: bobs, feeds the sight probe and runs the gun (variant 0) or the pair of shots
   (other variants). */
void Actor2C_act_attack(ACTOR2C_WORK *actor, ACTOR2C_FROM_308 *body) {
    s32 probe;

    Actor2C_bob_move();
    probe = &body->sight_probe[0];
    if (actor->variant == 0) {
        Sight_probe_check_heading(probe, actor, body->gun_heading);
        Actor2C_gun_attack(actor, body);
        return;
    }
    Sight_probe_check(probe, actor);
    Actor2C_pair_attack(actor, body);
}

#include "stage_vec_8010c264.h"

#define self8010C264 ((u8 *)arg0)
/* Variant 1's attack, in byte 0xA: at animation step 9 fires two shots of kind 0x20 (they home) 0x100 to each
   side of the heading, then reports done when the animation ends. */
void Actor2C_pair_attack(OBJ_WORK *arg0, void *arg1) {
    OBJ_WORK *work = arg1;
    s32 i;

    switch (self8010C264[0xA]) {
    case 0:
        if (self8010C264[0xA4] == 9) {
            self8010C264[0xA]++;
        }
        break;
    case 1:
        for (i = 0; i < 2; i++) {
            SHOT_WORK *shot = Shot_alloc();

            if (shot != 0) {
                shot->flags = 1;
                shot->kind = 0x20;
                *(Vec8010C264 *)&shot->x = *(Vec8010C264 *)&((OBJ_WORK *)self8010C264)->x;
                *(u16 *)&shot->heading = *(u16 *)&((OBJ_WORK *)self8010C264)->heading + (i * 0x200 - 0x100);
            }
        }
        Sound_call2(0x14A, self8010C264 + 0x14);
        self8010C264[0xA]++;
        break;
    case 2:
        if (((OBJ_WORK *)self8010C264)->anim_end == -1) {
            work->x = ((u16)work->x & 0xFFFB) | 1;
        }
        break;
    }
}
#undef self8010C264

typedef struct {
    s16 x, y, z, pad;
} Vec_8010C3B0;

typedef struct {
    s32 x, y, z, pad;
} Fixed_8010C3B0;

typedef struct {
    u8 pad00[0xA];
    u8 stage;           /* 0x0A */
    u8 pad0B[0x49];
    Vec_8010C3B0 rot;   /* 0x54 */
    u8 pad5C[0x13C];
    Vec_8010C3B0 muzzle;    /* 0x198 */
} Actor_8010C3B0;

typedef struct {
    u8 pad00[0x14];
    u16 flags;          /* 0x14 */
    u8 pad16[2];
    s16 timer;          /* 0x18 */
    s16 heading;        /* 0x1A */
} Work_8010C3B0;

typedef struct {
    u8 used;            /* 0x00 */
    u8 pad01;
    u8 kind;            /* 0x02 */
    u8 step;            /* 0x03 */
    u8 pad04[0x10];
    Vec_8010C3B0 pos;   /* 0x14 */
    u8 pad1C[0x70];
    s32 matrix[8];      /* 0x8C */
    u8 padAC[0xC];
    void *target;       /* 0xB8 */
} Shot_8010C3B0;

typedef struct {
    u8 pad00[0x1C];
    Fixed_8010C3B0 fixed;   /* 0x1C */
    u8 pad2C[0x37C];
    s32 body;               /* 0x3A8 */
} Player_8010C3B0;

#define TURN_OFF_8010C3B0(a, b) ((a) - (b) < 0 ? (b) - (a) < 0x20 : (a) - (b) < 0x20)

#define AHEAD_8010C3B0(a, b) ((a) - (b) >= 0 ? (a) - (b) < 0x20 : (b) - (a) < 0x20)
#define actor ((Actor_8010C3B0 *)arg0)
#define work ((Work_8010C3B0 *)arg1)

/* Variant 0's attack, in byte 0xA: swings the gun toward the player (giving up after 0x30 frames), fires one
   shot of kind 0 from the muzzle, waits 0x3C frames and swings the gun back to rest, half a turn from the
   body's heading. The heading tests do not allow for the wrap at 0x1000. */
void Actor2C_gun_attack(void *arg0, void *arg1) {
    s32 Vec_heading_fixed(void *, void *);
    s32 Sound_call2();
    Player_8010C3B0 *player = (Player_8010C3B0 *)&Player_work;
    Shot_8010C3B0 *shot;
    Fixed_8010C3B0 from;
    Fixed_8010C3B0 scale;
    Vec_8010C3B0 angle;

    switch (actor->stage) {
    case 0:
        if (work->timer < 0x30) {
            if (work->flags & 0x10) {
                work->heading = (work->heading + 0x20) & 0xFFF;
            } else {
                work->heading = (work->heading - 0x20) & 0xFFF;
            }
            from.x = actor->muzzle.x << 16;
            from.y = actor->muzzle.y << 16;
            from.z = actor->muzzle.z << 16;
            if (TURN_OFF_8010C3B0(work->heading, Vec_heading_fixed(&from, &player->fixed))) {
                work->timer = 0;
                actor->stage = 1;
            } else {
                work->timer++;
            }
        } else {
            work->timer = 0;
            actor->stage = 2;
        }
        break;
    case 1:
        if (work->timer == 0) {
            shot = (Shot_8010C3B0 *)Shot_alloc();
            if (shot != NULL) {
                shot->used = 1;
                shot->kind = 0;
                shot->step = 0;
                shot->target = &player->body;
                shot->pos.x = actor->muzzle.x;
                shot->pos.y = actor->muzzle.y - 0x28;
                shot->pos.z = actor->muzzle.z;
                angle.x = angle.z = 0;
                angle.y = work->heading;
                RotMatrixYXZ(&angle, shot->matrix);
                scale.x = scale.y = scale.z = 0x200;
                ScaleMatrix(shot->matrix, (s32 *)&scale);
                Sound_call2(0x14C, &actor->muzzle);
            }
        }
        work->timer++;
        if (work->timer == 0x3C) {
            work->timer = 0;
            actor->stage = 2;
        }
        break;
    case 2:
        if (work->flags & 0x10) {
            work->heading = (work->heading - 0x20) & 0xFFF;
        } else {
            work->heading = (work->heading + 0x20) & 0xFFF;
        }
        if (AHEAD_8010C3B0((actor->rot.y + 0x800) & 0xFFF, work->heading)) {
            work->heading = (actor->rot.y + 0x800) & 0xFFF;
            actor->stage = 3;
        }
        break;
    case 3:
        work->flags = (work->flags & 0xFFCB) | 1;
        break;
    }
}
#undef TURN_OFF_8010C3B0
#undef AHEAD_8010C3B0
#undef work
#undef actor

extern s16 Actor2C_part_height_tbl[];
#include "stage_rise_8010c69c.h"
/* Action 3, leave: after the delay it waits until the player is far, then sinks 0x12 a frame with effect 0x10
   variant 5 at height 0, the parts tinted blue as they go down. Below 0x258 it reports done. */
void Actor2C_act_leave(ACTOR2C_WORK *actor, Rise_8010C69C *body) {
    s32 i;

    switch (actor->step) {
    case 0:
        actor->speed_x = 0;
        actor->speed_y = 0;
        if (body->delay > 0) {
            body->delay--;
        } else {
            actor->step++;
        }
        break;
    case 1:
        if (actor->player_dist > 0x240000) {
            body->flags = (body->flags | 0x400) & 0xFFFD;
            actor->speed_y = 0x12;
            actor->step++;
        }
        break;
    case 2:
        body->effect = Effect_alloc();
        if (body->effect != NULL) {
            body->effect[0] = 5;
            body->effect[2] = 0x10;
            body->effect[3] = 5;
            ((EFFECT10_WORK *)body->effect)->state.pos_x = (u16)actor->x;
            ((EFFECT10_WORK *)body->effect)->state.pos_y = 0;
            ((EFFECT10_WORK *)body->effect)->state.pos_z = (u16)actor->z;
        }
        actor->step++;
    case 3:
        if (actor->y > 0x258) {
            body->flags |= 1;
        }
        break;
    }
    if (actor->step != 0) {
        actor->color = 0;
        for (i = 0; i < 4; i++) {
            s32 height = *(s16 *)((u8 *)actor + i * 8 + 0x182);

            *(u16 *)((u8 *)actor + i * 8 + 0x186) = 0x4210;
            if (Actor2C_part_height_tbl[i] < height) {
                s32 level = 0x1F - (height - 0x6A) / 16;
                s32 half;

                if (level < 0) {
                    level = 0;
                }
                half = level >> 1;
                *(u16 *)((u8 *)actor + i * 8 + 0x186) = (level << 10) | ((half << 5) | 0x8000) | half;
            }
        }
        actor->y += (u16)actor->speed_y;
        actor->y_fixed = actor->y << 16;
    }
}

#include "stage_rising_actor_8010c8c0.h"

/* Action 4, die: starts effects 0x10 variants 2 to 4, waits for the animation to end and the player to be
   far, then sinks, shrinking the effects from height 300 on. Past 600 it ends them and reports done. */
void Actor2C_act_die(RisingActor_8010C8C0 *actor, RisingWork_8010C8C0 *body) {
    extern u8 *Effect_alloc(void);
    extern s32 Sound_call2(s32, void *);
    s32 i;
    s32 height;
    s32 level;
    s32 half;

    switch (actor->step) {
    case 0:
        actor->speedX = 0;
        actor->speedY = 0;
        body->effects[0] = (RisingEffect_8010C8C0 *)Effect_alloc();
        if (body->effects[0]) {
            body->effects[0]->kind = 5;
            body->effects[0]->group = 0x10;
            body->effects[0]->number = 2;
            body->effects[0]->pos = actor->pos;
        }
        body->effects[1] = (RisingEffect_8010C8C0 *)Effect_alloc();
        if (body->effects[1]) {
            body->effects[1]->kind = 5;
            body->effects[1]->group = 0x10;
            body->effects[1]->number = 3;
            body->effects[1]->pos = actor->pos;
        }
        body->effects[2] = (RisingEffect_8010C8C0 *)Effect_alloc();
        if (body->effects[2]) {
            body->effects[2]->kind = 5;
            body->effects[2]->group = 0x10;
            body->effects[2]->number = 4;
            body->effects[2]->pos = actor->pos;
        }
        Sound_call2(0x14D, &actor->pos);
        actor->step++;
        break;
    case 1:
        if (actor->trigger == -1 && actor->distance > 0x240000) {
            Sound_call2(0x14E, &actor->pos);
            actor->speedY = 8;
            actor->step++;
        }
        break;
    case 2:
        if (actor->distance <= 0x240000) {
            actor->speedY = 0x10;
        }
        if (actor->pos.y > 600) {
            actor->step++;
        } else if (actor->pos.y > 300) {
            for (i = 0; i < 3; i++) {
                if (body->effects[i]) {
                    body->effects[i]->state = 4;
                    body->effects[i]->size = (600 - actor->pos.y) * 128 / 300;
                }
            }
        }
        break;
    case 3:
        for (i = 0; i < 3; i++) {
            if (body->effects[i]) {
                body->effects[i]->state = 5;
                body->effects[i]->phase = 0;
                body->effects[i]->size = 0x10;
            }
        }
        body->flags |= 1;
        break;
    }
    actor->turn = 0;
    for (i = 0; i < 4; i++) {
        actor->parts[i].color = 0x4210;
        height = actor->parts[i].height;
        if (height > 0x20) {
            level = 0x1F - (height - 0x6A) / 16;
            if (level < 0) {
                level = 0;
            }
            half = level >> 1;
            actor->parts[i].color = ((level << 10) | ((half << 5) | 0x8000)) | half;
        }
    }
    actor->pos.y += actor->speedY;
    actor->fixedY = actor->pos.y << 16;
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor2C_free alone has 144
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
void Actor2C_free(void) {
    ((void (*)())Actor_free)();
}

/* Entry: runs the mode routine. */
void Actor31_main(OBJ_WORK *obj) {
    Actor31_mode_tbl[obj->mode](obj);
}

#include "stage_vec_10cc94.h"
extern Vec10CC94 Actor31_ahead_fixed;
void Actor31_play();

/* Mode 0 of actor 0x31: loads the model, clears speed, life, body box and state, keeps a point 0x100 ahead,
   then sets mode 1 and runs the first play frame. */
void Actor31_init(ACTOR31_WORK *actor) {
    Obj_model_set((s32)actor, 0);
    *(s32 *)&actor->scale_x = 0x2000200;
    *(s32 *)&actor->scale_z = 0x200;
    actor->color = 0x4210;
    actor->work_flags = 0;
    actor->unk_34C = 0;
    Actor31_ahead_fixed = *(Vec10CC94 *)&actor->x_fixed;
    *(SVec10CC94 *)&actor->ahead_point[0] = *(SVec10CC94 *)&actor->x;
    Vec_move_by_heading(&actor->ahead_point[0], (u8 *)&Actor31_ahead_fixed, actor->heading, 0x100, 0, 0);
    actor->pitch = 0;
    actor->roll = 0;
    *(s32 *)&actor->speed_x = 0;
    *(s32 *)&actor->speed_z = 0;
    actor->life = 0;
    actor->life_max = 0;
    actor->life_before = 0;
    actor->body_box = 0;
    actor->examine_box = 0;
    actor->mode = 1;
    actor->act = 0;
    *(u16 *)&actor->step = 0;
    Obj_anim_set(actor, 0, 0);
    Actor31_play(actor);
}

#include "stage_w5_copy_8010cd90.h"
extern void (*Actor31_act_tbl[])(u8 *);

/* Mode 1: keeps the old position, angles and animation number, runs the action (byte 9), goes back to action 0
   when it reports done, and sets or steps the animation. */
void Actor31_play(ACTOR31_WORK *actor) {
    actor->prev_anim_no = actor->anim_no;
    *(Pair_8010CD90 *)&actor->prev_x = *(Pair_8010CD90 *)&actor->x;
    *(Rect_8010CD90 *)&actor->prev_x_fixed = *(Rect_8010CD90 *)&actor->x_fixed;
    *(Pair_8010CD90 *)&actor->prev_pitch = *(Pair_8010CD90 *)&actor->pitch;
    actor->random = rand();
    Actor31_act_tbl[actor->act](actor);
    if (actor->work_flags & 1) {
        actor->act = 0;
        *(s16 *)&actor->step = 0;
        actor->work_flags &= 0xFFFE;
    }
    if (actor->prev_anim_no != actor->anim_no) {
        Obj_anim_set(actor, actor->anim_no, 0);
    } else {
        Obj_anim_step((UpdateActor *)actor);
    }
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor31_free alone has 144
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
void Actor31_free(void) {
    ((void (*)())Actor_free)();
}

/* Action that only sets animation 0, once. */
void Actor31_act0(BOSS_WORK *actor) {
    if (actor->phase == 0) {
        actor->phase++;
        actor->flags = 0;
    }
}

extern void (*Actor32_r2_mode_tbl[])();
s32 Obj_map_collide();

typedef struct {
    /* 0x00 */ u8 pad00[0x14];
    /* 0x14 */ u16 flags;
    /* 0x16 */ s16 seed;
    /* 0x18 */ u8 pad18[6];
    /* 0x1E */ u16 color;
    /* 0x20 */ u8 pad20[0xC];
    /* 0x2C */ s32 hit;
    /* 0x30 */ s32 onGround;
    /* 0x34 */ s32 hasGround;
    /* 0x38 */ s32 shadow;
} Body_8010CEE0;

/* Actor 0x32 routine 2: runs the mode and animates (unless dead or playing animation 1, the body is built with
   its pitch, or its roll when the pitch is 0, at the root), finds the floor height and map collision and adds
   a hit sphere. */
void Actor32_r2_main(UpdateActor *actor) {
    Body_8010CEE0 *body;
    ActorVector *root;
    s16 floor;
    s32 dead;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->color = 0x4210;
    ((ACTOR32_R2_WORK *)actor)->random = rand();
    body = (Body_8010CEE0 *)((u8 *)actor + 0x308);
    Actor32_r2_mode_tbl[actor->routine](actor, body);
    if ((((ACTOR32_R2_WORK *)actor)->state_flags & 0x80) || actor->action == 1) {
        if (actor->prevAction != actor->action) {
            Obj_anim_set(actor, actor->action, 0);
        } else {
            Obj_anim_step(actor);
        }
    } else {
        root = (ActorVector *)0x1F800128;
        if (actor->prevAction != actor->action) {
            Obj_anim_set_pose(actor, actor->action, 0);
        } else {
            Obj_anim_step_pose(actor);
        }
        root->x = actor->rot.x;
        root->z = actor->rot.x ? 0 : actor->rot.z;
        Obj_model_build_yaw(actor);
    }
    floor = Obj_ground_height_get((u8 *)actor);
    body->onGround = 0;
    body->hit = Obj_map_collide(actor);
    if (!(body->hit & 0x1000) && actor->pos.y == floor) {
        body->onGround = 1;
    }
    dead = body->flags & 0x80;
    body->hasGround = floor != -1;
    Hit_sphere_add((u8 *)actor + 0x180, 0xC0, 0, 0x8000, actor->x1, &body->shadow, body->color | 0x5880000, 0x800000, dead);
    body->shadow = 0;
}

extern u8 Actor32_r2_body_box[];

/* Mode 0: fills the state block from Actor_param_tbl and the placement: leg length (bytes 0xC and 0xD) and
   cruise height (byte 0xE). Sets up the sight probe, model, body box and life and goes to mode 1. */
void Actor32_r2_init(ACTOR32_R2_WORK *actor, ACTOR32_R2_FROM_308 *body) {
    s32 life;

    body->state_flags = 2;
    body->action_timer = 0;
    body->unk_1A = 0;
    body->attack = Actor_param_tbl[actor->kind][0xA];
    if (actor->flight_kind == 1) {
        body->leg_left = actor->leg_length * 0x200;
    } else {
        body->leg_left = 0;
    }
    body->sink_speed = 8;
    body->rise_speed = 8;
    body->cruise_height = actor->height_level * 200 - 1700;
    body->unk_2C = 0;
    body->unk_30 = 0;
    body->unk_34 = 0;
    body->roll_step = -1;
    body->hit_word = 0;
    body->unk_3C = 0;
    Sight_probe_init(&body->sight_probe[0], 0xB, 0);
    actor->flags |= 2;
    Obj_model_set((s32)actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x200;
    actor->color = 0x4210;
    actor->prev_anim_no = 0xFF;
    *(s32 *)&actor->turn_a = 0;
    actor->anim_no = 0;
    life = Actor_param_tbl[actor->kind][0xB];
    actor->body_box = Actor32_r2_body_box;
    actor->mode = 1;
    actor->act = 0;
    actor->step = 0;
    actor->life = life << 4;
    actor->life_max = life << 4;
    actor->life_before = life << 4;
}

void Actor32_r2_damage_take(ACTOR32_R2_WORK *actor, ACTOR32_R2_FROM_308 *body);
void Actor32_r2_attack_move(OBJ_WORK *actor, u16 *part);
void Actor32_r2_turn_move(ACTOR32_R2_WORK *work, ACTOR32_R2_FROM_308 *params);
void Actor32_r2_height_move(ACTOR32_R2_WORK *actor, ACTOR32_R2_FROM_308 *work);
extern s32 (*Actor32_r2_act_tbl[])();

/* Mode 1: takes hits, and while alive runs the attack lean, the turning and the height. Picks the animation
   (1 hit, 2 then 3 once dying), runs the action (byte 9) and chooses the next when it reports done: fly and
   turn alternate, death leads to the die action, and that to mode 2. */
void Actor32_r2_play(ACTOR32_R2_WORK *actor, ACTOR32_R2_FROM_308 *body) {
    if (body->state_flags & 2) {
        Actor32_r2_damage_take(actor, body);
    }
    if (!(body->state_flags & 0x80)) {
        Actor32_r2_attack_move(actor, (u16 *)body);
        Actor32_r2_turn_move(actor, body);
        Actor32_r2_height_move(actor, body);
    }
    switch (actor->anim_no) {
    case 0:
        if (body->state_flags & 4) {
            actor->anim_no = 1;
        }
        if (body->state_flags & 0x100) {
            actor->anim_no = 2;
        }
        break;
    case 1:
        if (actor->anim_end == -1) {
            if (body->state_flags & 4) {
                actor->anim_no = 1;
                actor->prev_anim_no = 0xFF;
            } else {
                actor->anim_no = 0;
            }
        }
        if (body->state_flags & 0x100) {
            actor->anim_no = 2;
        }
        break;
    case 2:
        if (actor->anim_end == -1) {
            actor->anim_no = 3;
        }
        break;
    }
    Actor32_r2_act_tbl[actor->act](actor, body);
    if (body->state_flags & 1) {
        switch (actor->act) {
        case 0:
            if (!(body->state_flags & 0x80)) {
                actor->act = 1;
            } else {
                actor->act = 2;
            }
            break;
        case 1:
            if (!(body->state_flags & 0x80)) {
                actor->act = 0;
            } else {
                actor->act = 2;
            }
            break;
        case 2:
            actor->mode = 2;
            actor->act = 0;
            break;
        }
        *(s16 *)&actor->step = 0;
        body->state_flags &= 0xFFFE;
    }
}

/* Applies the hit received this frame: a damaging hit takes life, flashes the colour and at 0 flags the actor
   done and dead; other hits only make a sound. Flag 4 is set on a frame with a hit and cleared otherwise. */
void Actor32_r2_damage_take(ACTOR32_R2_WORK *actor, ACTOR32_R2_FROM_308 *body) {
    s32 damage = body->hit_word & 0xFFFFFF;

    if (damage != 0) {
        if (body->hit_word & 0x18000000) {
            actor->life_before = (u16)actor->life;
            actor->life -= damage;
            if (actor->life <= 0) {
                body->state_flags = (body->state_flags & 0xFFC5) | 0x81;
            }
            Sound_call2(0xA0, &actor->x);
            actor->color = 0x7FFF;
        } else {
            Sound_call2(0xA3, &actor->x);
        }
        body->state_flags |= 4;
    } else {
        body->state_flags &= 0xFFFB;
    }
}

void Actor32_shot_pair_spawn(u8 *, u16 *);

/* While flag 0x20 is set it leans forward (pitch up to 0x200) and then drops a pair of shots every 4 frames;
   otherwise it levels out. A hit (animation 1) clears the flag. It also sounds 0x150 once each time the player
   comes near. */
void Actor32_r2_attack_move(OBJ_WORK *actor, u16 *body) {

    if (actor->anim_no == 1) {
        body[10] &= 0xFFDF;
    }
    if (body[10] & 0x20) {
        if (body[10] & 0x40) {
            if (!(body[13] & 3)) {
                Actor32_shot_pair_spawn(actor, body);
            }
            body[13]++;
        } else {
            if (actor->pitch >= 0x200) {
                actor->pitch = 0x200;
                body[10] |= 0x40;
            } else {
                actor->pitch += 0x20;
            }
        }
    } else {
        body[13] = 0;
        body[10] &= 0xFFBF;
        if (actor->pitch > 0) {
            actor->pitch -= 0x20;
        }
    }
    if (actor->player_dist <= 0x8FFFF) {
        if (!(body[10] & 0x200)) {
            body[10] |= 0x200;
            Sound_call2(0x150, (void *)(&actor->x));
        }
    }
    if (actor->player_dist > 0x240000) {
        body[10] &= 0xFDFF;
    }
}

void Vec_offset_by_heading(void *, s32, s32, s32, s32);
typedef struct { s32 v[4]; } Fix8011986C;

/* Spawns two shots of kind 1, one at each side of the actor, moving its way and
 * downward, with one sound. When only the first shot got a slot, the sound's place is
 * read through a null pointer. */
void Actor32_shot_pair_spawn(u8 *actor, u16 *unused) {
    s32 spawned;
    s32 forward[4];
    s16 forwardShort[4];
    s32 offset[4];
    u8 *shot;

    spawned = 0;
    Vec_offset_by_heading(forward, ((ACTOR32_WORK *)actor)->heading, 0x600, 0, 0);
    Vec_fixed_to_short(forward, forwardShort);
    shot = (u8 *)Shot_alloc();
    if (shot != 0) {
        shot[0] = 3;
        shot[2] = 1;
        shot[4] = 0;
        shot[0xF] = 0x24;
        Vec_offset_by_heading(offset, ((ACTOR32_WORK *)actor)->heading, 0xC80, 0x1900, 0x480);
        *(Fix8011986C *)&((SHOT01_WORK *)shot)->x_fixed = *(Fix8011986C *)offset;
        ((SHOT01_WORK *)shot)->x_fixed += ((ACTOR32_WORK *)actor)->x_fixed;
        ((SHOT01_WORK *)shot)->y_fixed += ((ACTOR32_WORK *)actor)->y_fixed;
        ((SHOT01_WORK *)shot)->z_fixed += ((ACTOR32_WORK *)actor)->z_fixed;
        Vec_fixed_to_short(shot + 0x1C, shot + 0x14);
        /* the shot: 0x44 speed_x, 0x46 speed_y, 0x4A the pad after speed_z, 0x4C to 0x50 accel. Read by offset: a struct member here changes the code. */
        *(s16 *)(shot + 0x44) = *(u16 *)&forwardShort[0] << 8;
        *(s16 *)(shot + 0x46) = 0x6000;
        ((SHOT01_WORK *)shot)->speed_z = *(u16 *)&forwardShort[2] << 8;
        ((SHOT_WORK *)shot)->frames_left = 0;
        ((SHOT_WORK *)shot)->accel_z = 0;
        *(s16 *)(shot + 0x4E) = 0;
        *(s16 *)(shot + 0x4C) = 0;
        spawned = 1;
    }
    shot = (u8 *)Shot_alloc();
    if (shot != 0) {
        shot[0] = 3;
        shot[2] = 1;
        shot[4] = 0;
        shot[0xF] = 0x24;
        Vec_offset_by_heading(offset, ((ACTOR32_WORK *)actor)->heading, 0xC80, 0x1900, -0x480);
        *(Fix8011986C *)&((SHOT01_WORK *)shot)->x_fixed = *(Fix8011986C *)offset;
        ((SHOT01_WORK *)shot)->x_fixed += ((ACTOR32_WORK *)actor)->x_fixed;
        ((SHOT01_WORK *)shot)->y_fixed += ((ACTOR32_WORK *)actor)->y_fixed;
        ((SHOT01_WORK *)shot)->z_fixed += ((ACTOR32_WORK *)actor)->z_fixed;
        Vec_fixed_to_short(shot + 0x1C, shot + 0x14);
        *(s16 *)(shot + 0x44) = *(u16 *)&forwardShort[0] << 8;
        *(s16 *)(shot + 0x46) = 0x6000;
        ((SHOT01_WORK *)shot)->speed_z = *(u16 *)&forwardShort[2] << 8;
        ((SHOT_WORK *)shot)->frames_left = 0;
        ((SHOT_WORK *)shot)->accel_z = 0;
        *(s16 *)(shot + 0x4E) = 0;
        *(s16 *)(shot + 0x4C) = 0;
        spawned = 1;
    }
    if (spawned) {
        Sound_call2(0xD0, (s16 *)(shot + 0x14));
    }
}

extern u16 Actor32_r2_roll_tbl[];

/* Turns the heading and banks while flag 0x10 or 8 asks for a turn. With no turn it levels the roll and then
   rocks by the roll table, starting at one of its first four entries at random. */
void Actor32_r2_turn_move(ACTOR32_R2_WORK *actor, ACTOR32_R2_FROM_308 *body) {
    if (body->state_flags & 0x10) {
        actor->heading = ((u16)actor->heading + 0x20) & 0xFFF;
        if (actor->roll >= -0x7F) {
            actor->roll -= 8;
        }
        body->roll_step = -1;
    } else if (body->state_flags & 0x8) {
        actor->heading = ((u16)actor->heading - 0x20) & 0xFFF;
        if (actor->roll < 0x80) {
            actor->roll += 8;
        }
        body->roll_step = -1;
    } else if (body->roll_step == -1) {
        if (actor->roll) {
            if (actor->roll > 0) {
                actor->roll -= 8;
            } else {
                actor->roll += 8;
            }
            if (actor->roll) {
                return;
            }
        }
        body->roll_step = ((u16)body->random >> 4) & 3;
    } else {
        actor->roll = Actor32_r2_roll_tbl[body->roll_step % 36];
        body->roll_step = ((u16)body->roll_step + 1) & 0x7FFF;
    }
}

#define ABS8010DA20(x) ((x) < 0 ? -(x) : (x))

/* Eases the platform's height toward the water or floor level. */
/* Moves the height toward its goal with a speed that builds up to 0x20: the cruise height while the actor is
   inside a fixed box of the map, else -0x7D0 (y grows downward). */
void Actor32_r2_height_move(ACTOR32_R2_WORK *actor, ACTOR32_R2_FROM_308 *body)
{
    s16 goal;

    if (ABS8010DA20(actor->x - 0x1200) < 0x2C00 && ABS8010DA20(actor->z + 0x600) < 0x2A00) {
        goal = (u16)body->cruise_height;
    } else {
        goal = -0x7D0;
    }
    if (actor->y > goal) {
        if (body->rise_speed < 0x20) {
            body->rise_speed += 8;
        }
        body->sink_speed = 8;
        actor->y -= (u16)body->rise_speed;
        if (actor->y < goal) {
            actor->y = goal;
        }
    } else if (actor->y < goal) {
        if (body->sink_speed < 0x20) {
            body->sink_speed += 8;
        }
        body->rise_speed = 8;
        actor->y += (u16)body->sink_speed;
        if (goal < actor->y) {
            actor->y = goal;
        }
    } else {
        body->sink_speed = 8;
        body->rise_speed = 8;
    }
    actor->y_fixed = actor->y << 16;
}
#undef ABS8010DA20

/* Returns 1 when the actor faces the target within 0x50. */
extern u8 Player_pos_fixed[];
s32 Vec_heading_fixed(void *, void *);

/* Returns 1 when the actor faces the target within 0x50. */
#define actor ((u8 *)arg)
/* Returns 1 when the heading is within 0x50 of the direction to the player. The
 * difference is not wrapped, so it can fail across heading 0. */
s32 Actor32_facing_check(void *arg) {
    if (((ACTOR32_WORK *)actor)->heading - Vec_heading_fixed(actor + 0x1C, Player_pos_fixed) < 0) {
 if (Vec_heading_fixed(actor + 0x1C, Player_pos_fixed) - ((ACTOR32_WORK *)actor)->heading < 0x50) goto yes;
 return 0;
    } else {
 if (((ACTOR32_WORK *)actor)->heading - Vec_heading_fixed(actor + 0x1C, Player_pos_fixed) < 0x50) goto yes;
    }
    goto no;
yes:
    return 1;
no:
    return 0;
#undef actor
}

/* Turns toward the player and picks the pad buttons of the walker. */

/* Action 0, fly: forward at 0x300. It asks for the attack lean while the sight probe finds the player. Byte
   0xC picks what else: 1 turns back after the set leg length, 2 turns toward the player when the timer is out
   (only with byte 0xF at 0). */
void Actor32_r2_act_fly(ACTOR32_R2_WORK *actor, ACTOR32_R2_FROM_308 *body) {
    PLAYER_WORK *player = (u8 *)&Player_work;
    s32 seen;
    s16 distance;

    if (actor->step == 0) {
        body->action_timer = body->random % 40 + 0x5A;
        actor->step++;
    }
    seen = Sight_probe_check((s32)(&body->sight_probe[0]), actor);
    Obj_move_by_heading((NpcActor *)actor, 0x300, 0, 0);
    distance = body->leg_left;
    if (distance >= 0) {
        body->leg_left = distance - 0x30;
    }
    if (seen != 0) {
        body->state_flags |= 0x20;
    } else {
        body->state_flags &= 0xFFDF;
        if (actor->flight_kind == 2 && body->action_timer < 0 && (s8)actor->xF == 0) {
            if (Vec_turn_step(&actor->x, &player->x, actor->heading, 0x800) > 0) {
                body->state_flags |= 0x11;
            } else {
                body->state_flags |= 9;
            }
        }
    }
    if (actor->flight_kind == 1 && body->leg_left < 0) {
        body->state_flags = (body->state_flags & 0xFFDF) | 9;
    }
    body->action_timer -= 1;
}

/* Action 1, turn: drifts forward at 0x120 while the turn flags turn it. With byte 0xC at 1 (or byte 0xF at 1) it
   ends on the timer and clears byte 0xC, so no further turn is asked for; with byte 0xC at 2 it ends as soon as
   it faces the player, or on the timer. */
void Actor32_r2_act_turn(ACTOR32_R2_WORK *actor, ACTOR32_R2_FROM_308 *body) {
    if (actor->step == 0) {
        if (actor->flight_kind == 1) {
            body->action_timer = 0x40;
        } else {
            body->action_timer = ((u16)body->random & 0x1F) + 0x40;
        }
        actor->step++;
    }
    Obj_move_by_heading((NpcActor *)actor, 0x120, 0, 0);
    if (actor->flight_kind == 1 || (s8)actor->xF == 1) {
        Sight_probe_reset(&body->sight_probe[0]);
        if (body->action_timer == 0) {
            actor->flight_kind = 0;
            body->state_flags = (body->state_flags & 0xFFE7) | 1;
        }
    } else if (actor->flight_kind == 2) {
        Sight_probe_check((s32)(&body->sight_probe[0]), actor);
        if (Actor32_facing_check(actor) != 0 || body->action_timer == 0) {
            body->state_flags = (body->state_flags & 0xFFE7) | 1;
        }
    }
    ((u16)body->action_timer)--;
}

typedef struct { s16 x, y, z, pad; } Pos_8010DEF4;
typedef struct { s32 x, y, z, pad; } Fixed_8010DEF4;

typedef struct {
    u8 type;
    u8 unk1;
    u8 kind;
    u8 variant;
    u8 pad04[5];
    u8 depth;
    u8 pad0A[2];
    u8 stepX;
    u8 stepY;
    u8 life;
    u8 fade;
    u8 pad10[0xC];
    s16 x, y, z;
    u8 pad22[0x38 - 0x22];
    Pos_8010DEF4 pos;
} Effect_8010DEF4;

typedef struct {
    u8 flags;
    u8 pad01[9];
    u8 step;
    u8 pad0B[9];
    Pos_8010DEF4 pos;
    Fixed_8010DEF4 fixed;
    u8 pad2C[0x56 - 0x2C];
    s16 angle;
} Actor_8010DEF4;

typedef struct {
    u8 pad00[4];
    Effect_8010DEF4 *blast;
    u8 pad08[0x14 - 8];
    u16 flags;
    u8 depth;
    u8 pad17;
    s16 timer;
    u8 pad1A[2];
    s16 count;
    u8 pad1E[6];
    s16 fall;
    u8 pad26[6];
    s32 ground;
    s32 landed;
    s32 inWater;
} Work_8010DEF4;

/* Action 2, die: a blast, then a fall that speeds up with smoke behind it, moving forward for 0x3C frames. On
   the ground it bursts: with a floor height, a string of blasts; where the floor height is -1, one blast and
   effect 0x10 variant 5 at height 0 (a splash, by guess). Then it reports done. */
void Actor32_r2_act_die(void *arg, void *arg1) {
    s32 Sound_call2();
    Actor_8010DEF4 *actor = arg;
    Work_8010DEF4 *work = arg1;
    Effect_8010DEF4 *effect;
    Fixed_8010DEF4 fixed;
    Pos_8010DEF4 pos;

    switch (actor->step) {
    case 0:
        effect = (Effect_8010DEF4 *)Effect_alloc();
        if (effect != NULL) {
            effect->type = 5;
            effect->kind = 0x80;
            effect->variant = 0x41;
            effect->pos = actor->pos;
        }
        Sound_call2(0xA1, &actor->pos);
        work->flags |= 0x100;
        work->timer = 0x78;
        work->fall = 8;
        work->count = 0;
        Vec_offset_by_heading(&fixed, actor->angle, 0x3C00, 0, 0);
        fixed.x += actor->fixed.x;
        fixed.z += actor->fixed.z;
        Vec_fixed_to_short(&fixed, &pos);
        actor->step++;
        break;
    case 1:
        if (work->count == 0xA) {
            work->fall = 8;
        }
        if (work->count == 0x1E) {
            work->fall = 0xC;
        } else if (work->count == 0x32) {
            work->fall = 0x10;
        }
        if (work->count < 0x3C) {
            Obj_move_by_heading((void *)actor, 0x100, 0, 0);
        }
        actor->pos.y += work->fall;
        actor->fixed.y = actor->pos.y << 16;
        if ((work->ground & 0x1000) || work->landed == 1) {
            work->timer = 0;
            actor->step++;
        }
        break;
    case 2:
        if (work->inWater == 1) {
            if (!(work->timer & 3)) {
                effect = (Effect_8010DEF4 *)Effect_alloc();
                if (effect != NULL) {
                    effect->type = 5;
                    effect->kind = 0x80;
                    effect->variant = 0x42;
                    effect->pos.x = actor->pos.x + (rand() & 0x3F);
                    effect->pos.y = actor->pos.y + (rand() & 0x3F);
                    effect->pos.z = actor->pos.z + (rand() & 0x3F);
                }
                Sound_call2(0xA1, &effect->pos);
            }
        } else if (work->timer == 0) {
            effect = (Effect_8010DEF4 *)Effect_alloc();
            if (effect != NULL) {
                effect->type = 5;
                effect->kind = 0x80;
                effect->variant = 0x42;
                effect->pos.x = actor->pos.x + (rand() & 0x3F);
                effect->pos.y = actor->pos.y + (rand() & 0x3F);
                effect->pos.z = actor->pos.z + (rand() & 0x3F);
            }
            work->blast = (Effect_8010DEF4 *)Effect_alloc();
            if (work->blast != NULL) {
                work->blast->type = 5;
                work->blast->kind = 0x10;
                work->blast->variant = 5;
                work->blast->pos.x = actor->pos.x;
                work->blast->pos.y = 0;
                work->blast->pos.z = actor->pos.z;
            }
            Sound_call2(0x14D, &effect->pos);
        }
        if (work->timer == 2) {
            actor->flags &= ~2;
        } else if (work->timer == 7) {
            actor->step++;
        }
        work->timer++;
        break;
    case 3:
        work->flags |= 1;
        break;
    }
    if (actor->step < 2) {
        effect = (Effect_8010DEF4 *)Effect_alloc();
        if (effect != NULL) {
            effect->type = 1;
            effect->kind = 0xB;
            effect->variant = 3;
            effect->stepX = 0;
            effect->stepY = 0;
            effect->life = 0x14;
            effect->fade = 8;
            effect->x = actor->pos.x;
            effect->y = actor->pos.y;
            effect->z = actor->pos.z;
            effect->depth = work->depth & 0xF;
        }
    }
    work->count++;
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor32_r2_free alone has 144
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
void Actor32_r2_free(void) {
    ((void (*)())Actor_free)();
}

typedef struct { s16 v[5]; } Heights_8010E36C;
typedef struct { s16 x, y, z, pad; } Vec_8010E36C;
typedef struct { s32 x, y, z, pad; } Fix_8010E36C;
extern Heights_8010E36C Actor32_r4_height_tbl;
extern void (*Actor32_r4_script_tbl[])(u8 *);
void Actor32_r4_act_init(ACTOR32_R4_WORK *arg0);

/* Actor 0x32 routine 4, run by a scene: action 0 sets up, byte 0xC picks one of four scripts and one of five
   heights to bob around. While byte 0xD is set it moves by the bytes at 0xE (y) and 0xF (z) each frame; for
   byte 0xC above 0 the bob overwrites the y part. */
void Actor32_r4_main(ACTOR32_R4_WORK *actor) {
    Heights_8010E36C heights = Actor32_r4_height_tbl;

    if (actor->act == 0) {
        Actor32_r4_act_init(actor);
    }
    Actor32_r4_script_tbl[actor->script_no](actor);
    if (actor->script_no != 0) {
        if (actor->moving != 0) {
            actor->y -= actor->drift_y;
            actor->z -= actor->drift_z;
        }
        actor->y = heights.v[actor->script_no] + ((Sin64_tbl[(actor->bob_count + actor->script_no * 7) & 0x3F] * 16) >> 12);
    } else {
        if (actor->moving != 0) {
            actor->y -= actor->drift_y;
            actor->z -= actor->drift_z;
        } else {
            actor->y = heights.v[0] + ((Sin64_tbl[actor->bob_count & 0x3F] * 16) >> 12);
        }
    }
    *(Vec_8010E36C *)&actor->prev_x = *(Vec_8010E36C *)&actor->x;
    *(Fix_8010E36C *)&actor->prev_x_fixed = *(Fix_8010E36C *)&actor->x_fixed;
    *(Vec_8010E36C *)&actor->prev_pitch = *(Vec_8010E36C *)&actor->pitch;
    actor->bob_count++;
    Obj_anim_step((UpdateActor *)actor);
}

/* Sets up the scene's flyer: scale, colour, model and animation 0, the moving flag and bob counter cleared,
   action raised to 1. */
void Actor32_r4_act_init(ACTOR32_R4_WORK *actor) {
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x200;
    actor->color = 0x4210;
    actor->flags = (u8) (actor->flags | 2);
    Obj_model_set((s32) actor, &actor->variant);
    Obj_anim_set(actor, 0, 0);
    actor->moving = 0;
    actor->step = 0;
    actor->bob_count = 0;
    actor->act++;
}

/* Script 0: moving from the start when the scene is in shot 2, stopped at cue time 0xDE of that shot. */
void Actor32_r4_script0(ACTOR32_R4_WORK *actor) {
    SCENE_WORK *scene = Scene_work;

    if (actor->step == 0) {
        Obj_anim_set(actor, 0, 0);
        if (Scene_shot == 2) {
            actor->moving++;
        } else {
            actor->moving = 0;
        }
        actor->step++;
    }
    if (scene->shot == 2 && scene->cue_time == 0xDE) {
        actor->moving = 0;
    }
}

extern u8 Scene_shot;

/* Script 1: in shot 2 of the scene, starts moving at cue time 0x64 and stops at 0x17C. */
void Actor32_r4_script1(ACTOR32_R4_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 0, 0);
        actor->step++;
    }
    if (Scene_shot == 2) {
        if (Scene_cue_time == 0x64) {
            actor->moving++;
        } else if (Scene_cue_time == 0x17C) {
            actor->moving = 0;
        }
    }
}

/* Script 2: in shot 2 of the scene, starts moving at cue time 0x64 and stops at 0x118. */
void Actor32_r4_script2(ACTOR32_R4_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 0, 0);
        actor->step++;
    }
    if (Scene_shot == 2) {
        if (Scene_cue_time == 0x64) {
            actor->moving++;
        } else if (Scene_cue_time == 0x118) {
            actor->moving = 0;
        }
    }
}

/* Script 3: in shot 2 of the scene, starts moving at cue time 0x1E and stops at 0x8C. */
void Actor32_r4_script3(ACTOR32_R4_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 0, 0);
        actor->step++;
    }
    if (Scene_shot == 2) {
        if (Scene_cue_time == 0x1e) {
            actor->moving++;
        } else if (Scene_cue_time == 0x8c) {
            actor->moving = 0;
        }
    }
}

/* Starts animation 0 once and lets it run. */
void Actor32_r4_script4(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 0, 0);
        actor->step++;
    }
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
void Shot00_mode2(EVE_WORK *work) {
}

/* Start routine 0 of a homing shot: plays sound 0x144 at the shot. */
void Shot00_start0(s32 shot) {
    Sound_call2(0x144, shot + 0x14);
}

s32 Sound_call2(s32, void *);

/* Start routine 1 of a homing shot: sets the count at byte 0xC to 10 for the
   per-frame routine and plays sound 0x141 at the shot. */
void Shot00_start1(SHOT00_WORK *shot) {
    shot->sound_delay = 0xA;
    Sound_call2(0x141, &shot->x);
}

/* Does nothing. */
void Shot00_frame0_none(EVE_WORK *work) {
}

s32 Sound_call2(s32, void *);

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
void Shot01_blast_set(SHOT01_WORK *work, EFFECT80_WORK *spawned);
void Shot01_puff_set(SHOT01_WORK *work, EFFECT83_WORK *spawned);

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

/* Sets up the effect as a blast (kind 0x80, variant 0x42) at the shot's position. */
void Shot01_blast_set(SHOT01_WORK *work, EFFECT80_WORK *effect) {
    typedef struct { s16 x, y, z, w; } Pos_801209F8;
    effect->flags = 7;
    effect->kind = 0x80;
    effect->variant = 0x42;
    *(Pos_801209F8 *)&effect->pos_x = *(Pos_801209F8 *)&work->x;
}

/* Sets up the effect as a puff (kind 0x83) at the x and z of the shot, at height -1. */
void Shot01_puff_set(SHOT01_WORK *work, EFFECT83_WORK *effect) {
    effect->flags = 3;
    effect->kind = 0x83;
    effect->variant = 0;
    effect->pos_x = (u16)work->x;
    effect->pos_y = -1;
    effect->pos_z = (u16)work->z;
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

void Shot02_trail_draw();

typedef struct { s16 x, y, z, pad; } Vec16_80110438;
typedef struct { s32 x, y, z, pad; } Vec32_80110438;

typedef struct {
    u8 flags, layer;
    u8 pad2[6];
    u8 step;
    u8 pad9[2];
    u8 timer;
    s8 delay, kind;
    u8 padE[6];
    Vec16_80110438 pos;
    Vec32_80110438 fixed;
    Vec16_80110438 prevPos;
    Vec32_80110438 prevFixed;
    s16 speedX, speedY, speedZ;
    u8 pad4A[0x46];
    s16 hitX, hitY, hitZ;
    u8 pad96[6];
    s32 hitFlags;
    u8 padA0[4];
    Vec16_80110438 heading;
    u8 padAC[0x20];
    s32 unkCC;
    u8 padD0[4];
    Vec16_80110438 trail[6];
} Actor_80110438;

/* Mode 2: the flight. A map hit (which can break a block) or a hit on a target starts the burst.
   While byte 0xC is not negative the holder still has it and the trail stays on one point;
   once released it turns toward the player, moves, shifts its trail and lasts 256 frames. */
void Shot02_fly(void *arg) {
    extern s32 Shot02_break_tbl[], Shot02_attack_tbl[];
    Actor_80110438 *shot = arg;
    Vec32_80110438 *fixed;
    Vec16_80110438 *pos;
    Vec16_80110438 heading;
    Vec16_80110438 wanted;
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
        wanted = ((Vec16_80110438 (*)(void *))Shot02_player_dir_get)(shot);
        heading = ((Vec16_80110438 (*)(void *, void *, s32, s32))Vec_turn_toward)(&wanted, &shot->heading, 0x32, 0xFFFB10B);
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

extern s16 Player_heading;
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

#include "stage_effect_vec.h"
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

/* Moves a thrown object against the map and handles what it touched. On the floor it stops
   if its vertical speed is 0xA00 or less, else bounces at five eighths of it with half the
   sideways speed. A touch makes sound 0xB3 and a puff (effect 0x83) with the object's picture.
   In stage 0x0B, on the floor at height -1, it instead frees the object with Pl_shot_free,
   plays sound 0x102 and spawns effect 0x19. Returns 1 once it has stopped. */
s16 Shot06_map_step(ThrownObject *object) {
    extern s8 Game_stage_no;
    s16 landed = 0;
    s32 touched = Obj_map_collide(object);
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
            if (Game_stage_no == 0xB && object->pos.y == -1) {
                Pl_shot_free(object);
                Sound_call2(0x102, &object->pos);
                effect = Effect_alloc();
                if (effect != 0) {
                    effect->sprite = *(SpriteWords *)&object->texture;
                }
                Effect19_fill(object, effect);
            } else {
                Sound_call2(0xB3, &object->pos);
                effect = Effect_alloc();
                if (effect != 0) {
                    effect->active = 1;
                    effect->kind = 0x83;
                    effect->x3 = 0;
                    effect->sprite = *(SpriteWords *)&object->texture;
                }
            }
        } else {
            if (Game_stage_no != 0xB || object->pos.y != -1) {
                Sound_call2(0xB3, &object->pos);
            }
            effect = Effect_alloc();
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
void Shot10_main(SHOT_WORK *obj) {
    Shot10_mode_tbl[obj->mode](obj);
}

extern u8 *Scene_actors;
extern s32 Shot10_scale[];

/* Mode 0: takes the position of the actor in scene slot 0, loads the model,
   builds an unturned matrix at scale 0x200 and goes to mode 1. */
void Shot10_init(SHOT10_WORK *actor) {
    OBJ_WORK *owner = Scene_actors;

    *(EffectVecS *)&actor->x = *(EffectVecS *)&owner->x;
    *(EffectVecL *)&actor->x_fixed = *(EffectVecL *)&owner->x_fixed;
    actor->flags |= 6;
    Obj_model_set((s32) actor, 0);
    actor->draw_color = 0x808080;
    actor->body_box = 0;
    actor->draw_matrix[0] = 0x1000;
    actor->draw_matrix[1] = 0;
    actor->draw_matrix[2] = 0x1000;
    actor->draw_matrix[3] = 0;
    actor->draw_matrix[4] = 0x1000;
    actor->draw_matrix[5] = 0;
    actor->draw_matrix[6] = 0;
    actor->draw_matrix[7] = 0;
    actor->mode++;
    ScaleMatrix(&actor->draw_matrix[0], Shot10_scale);
    *(EffectVecS *)&actor->draw_x = *(EffectVecS *)&actor->x;
}

#include "stage_w5_copy_8011f3dc.h"

/* Mode 1: stays at the position of the actor in scene slot 0, with no roll. */
void Shot10_play(SHOT10_WORK *actor) {
    OBJ_WORK *owner = Scene_actors;

    *(Pair_8011F3DC *)&actor->x = *(Pair_8011F3DC *)&owner->x;
    *(Rect_8011F3DC *)&actor->x_fixed = *(Rect_8011F3DC *)&owner->x_fixed;
    actor->roll = 0;
    *(Pair_8011F3DC *)&actor->draw_x = *(Pair_8011F3DC *)&actor->x;
}

#include "stage_home_vec.h"

/* Mode 2: stays at the position of the actor in scene slot 0, and is drawn 8 to
   one side and the other on alternate frames, so it shakes. */
void Shot10_shake(SHOT10_WORK *work) {
    extern u8 *Scene_actors;
    OBJ_WORK *owner = Scene_actors;

    *(HomeShortVec *)&work->x = *(HomeShortVec *)&owner->x;
    *(HomeLongVec *)&work->x_fixed = *(HomeLongVec *)&owner->x_fixed;
    work->xC ^= 1;
    *(HomeShortVec *)&work->draw_x = *(HomeShortVec *)&work->x;
    if (work->xC & 1) {
        work->draw_x += 8;
    } else {
        work->draw_x -= 8;
    }
}

extern s32 (*Shot12_variant_tbl[])();

/* Runs the routine for the shot's variant (byte 3), passing the work block at 0xCC. */
void Shot12_main(SHOT12_WORK *actor) {
    Shot12_variant_tbl[actor->variant](actor, &actor->bob_phase);
}

extern ActorFixed Shot12_scale;
extern void (*Shot12_v0_mode_tbl[])(void *, s32);
extern void RotMatrixYXZ(void *, void *);
extern void ScaleMatrix(void *, s32 *);

/* Frame of shot 0x12 variant 0: keeps the last position and angles, runs the mode routine,
   rebuilds the model matrix (scale 0x200) and queues the shot for the test against solid
   objects. */
void Shot12_v0_main(SHOT12_WORK *actor, s32 work) {
    ActorFixed scale = Shot12_scale;

    *(EffectVecS *)&actor->prev_x = *(EffectVecS *)&actor->x;
    *(EffectVecL *)&actor->prev_x_fixed = *(EffectVecL *)&actor->x_fixed;
    *(EffectVecS *)&actor->prev_pitch = *(EffectVecS *)&actor->pitch;
    Shot12_v0_mode_tbl[actor->mode](actor, work);
    RotMatrixYXZ(&actor->pitch, (u8 *)actor + 0x8C);
    ScaleMatrix((u8 *)actor + 0x8C, (s32 *) &scale);
    *(EffectVecS *)&actor->draw_pos[0] = *(EffectVecS *)&actor->x;
    Obj_solid_add((UpdateActor *) actor, 1, -1, 0);
}

/* Init of shot 0x12 variants 0 and 4: loads the model (from the second model list in stage 0x0D),
   remembers the height in the work block and spawns two effects of kind 0x15 that belong to it. */
void Shot12_v0_init(SHOT12_WORK *shot, SHOT12_FROM_CC *bob) {
    extern s8 Game_stage_no;
    void Obj_model_set_extra(u8 *, s32);
    EFFECT_WORK *effect;

    shot->flags |= 6;
    if (Game_stage_no == 0xD) {
        Obj_model_set_extra(shot, 0);
    } else {
        Obj_model_set((s32)shot, 0);
    }
    shot->model_color = 0x808080;
    shot->examine_box = 0;
    bob->bob_phase = 0;
    bob->base_y = (u16)shot->y;
    shot->speed_x = 0;
    shot->speed_y = 0;
    shot->speed_z = 0;
    effect = Effect_alloc();
    if (effect != NULL) {
        effect->flags = 1;
        effect->kind = 0x15;
        effect->variant = 0;
        effect->xC = shot->id;
        effect->enable |= 0x20;
        effect->xD = 0;
    }
    effect = Effect_alloc();
    if (effect != NULL) {
        effect->flags = 1;
        effect->kind = 0x15;
        effect->variant = 1;
        effect->xC = shot->id;
        effect->enable |= 0x20;
    }
    shot->mode++;
}

extern s16 Sin64_tbl[];
extern u8 Scene_work[];

/* Mode 1 of shot 0x12 variant 0. Action 0 bobs on a sine wave. Action 1 (set from outside) starts
   it off: speed up to 0x190, a turn while the scene's cue clock is from 0x14 to 0x77, and at 0x78
   on to speed 0x300. */
void Shot12_v0_play(SHOT_WORK *shot, u16 *bob) {
    u8 *scene = Scene_work;

    switch (shot->act) {
    case 0:
        shot->y = bob[1] + ((Sin64_tbl[bob[0] & 0x3F] * 5) >> 12);
        bob[0]++;
        shot->y_fixed = shot->y << 16;
        break;
    case 1:
        shot->xC = 1;
        shot->y = bob[1];
        shot->y_fixed = shot->y << 16;
        shot->act++;
    case 2:
        if (shot->speed_x < 0x190) {
            shot->speed_x += 8;
        }
        if ((u32)(((SCENE_WORK *)scene)->cue_time - 0x14) < 0x64) {
            shot->heading += 8;
        } else if (((SCENE_WORK *)scene)->cue_time == 0x78) {
            shot->act++;
        }
        break;
    case 3:
        if (shot->speed_x < 0x300) {
            shot->speed_x += 0x10;
        }
        break;
    }
    Obj_move_by_heading((NpcActor *)shot, shot->speed_x, 0, 0);
    Vec_fixed_to_short(&shot->x_fixed, &shot->x);
}

extern void (*Shot12_v1_mode_tbl[])(void *, void *);
void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, s32 *);
void Shot12_v1_hit_add(SHOT12_WORK *, SHOT12_FROM_CC *);

/* Frame of shot 0x12 variants 1 and 2: keeps the last position and angles, runs the mode routine,
   rebuilds the matrix, queues it for the test against solid objects, adds its hit spheres and
   clears their hit words. */
void Shot12_v1_main(UpdateActor *actor) {
    ActorFixed scale = Shot12_scale;
    u8 *work;
    u8 *matrix;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    work = (u8 *)actor + 0xCC;
    Shot12_v1_mode_tbl[actor->routine](actor, work);
    matrix = (u8 *)actor + 0x8C;
    RotMatrixYXZ((u8 *)actor + 0x54, matrix);
    ScaleMatrix(matrix, (s32 *)&scale);
    *(ActorVector *)&((SHOT12_WORK *)actor)->draw_pos[0] = actor->pos;
    Obj_solid_add(actor, 1, -1, 0);
    Shot12_v1_hit_add(actor, work);
    ((SHOT12_WORK *)actor)->big_sphere_hit_word = 0;
    ((SHOT12_WORK *)actor)->small_sphere_hit_word = 0;
}

#include "stage_w4_spawn_fx.h"
void *Actor12_masked_spawn();
void Shot12_step_rates_set(SHOT12_WORK *, SHOT12_FROM_CC *);
extern u8 Shot12_v1_step_tbl[];
extern u8 Shot12_v2_step_tbl[];

/* Init of shot 0x12 variants 1 and 2: model, speeds, the list of driving steps for the variant, two
   effects of kind 0x15 and a trail. */
void Shot12_v1_init(SHOT12_WORK *actor, SHOT12_FROM_CC *move) {
    EFFECT_WORK *fx;
    u8 *points[2];

    actor->flags |= 6;
    Obj_model_set((s32)actor, 0);
    actor->speed_x = 0x100;
    actor->model_color = 0x808080;
    actor->examine_box = 0;
    actor->speed_y = 0;
    actor->speed_z = 0;
    move->speed_x_fixed = actor->speed_x << 16;
    move->speed_z_fixed = actor->speed_z << 16;
    move->heading_fixed = actor->heading << 16;
    if (actor->variant == 1) {
        move->step_list = Shot12_v1_step_tbl;
    } else {
        move->step_list = Shot12_v2_step_tbl;
    }
    Shot12_step_rates_set(actor, move);
    actor->big_sphere_hit_word = 0;
    actor->big_sphere_hit_state = 0;
    actor->small_sphere_hit_word = 0;
    actor->small_sphere_hit_state = 0;
    fx = (SpawnFx *)Effect_alloc();
    if (fx != 0) {
        fx->flags = 1;
        fx->kind = 0x15;
        fx->variant = 0;
        fx->xC = actor->id;
        fx->enable |= 0x20;
        fx->xD = 0;
    }
    fx = (SpawnFx *)Effect_alloc();
    if (fx != 0) {
        fx->flags = 1;
        fx->kind = 0x15;
        fx->variant = 1;
        fx->xC = actor->id;
        fx->enable |= 0x20;
    }
    points[0] = points[1] = &actor->x;
    move->trail = Actor12_masked_spawn(actor, 2, &actor->x);
    actor->act = 0;
    actor->mode++;
}

extern u16 Game_stage_vars;
extern s16 Shot12_loop_start_point[];

typedef struct { s16 x, y, z, pad; } Vec16_80112004;
typedef struct { s32 x, y, z, pad; } Vec32_80112004;

typedef struct {
    s16 jump, x, z, angle;
    u16 time;
    s16 next;
} Step_80112004;

typedef struct {
    Vec32_80112004 fixed;
    Vec16_80112004 prevPos;
    Vec32_80112004 prevFixed;
} Place_80112004;

typedef struct {
    u8 pad0[0xC];
    u8 flags;
} Owner_80112004;

typedef struct {
    u8 pad0[4];
    s16 timer;
    s16 nextX, nextZ, nextAngle, link;
    u8 padE[2];
    s32 speedX, speedZ, accelX, accelZ;
    s32 angle, turn;
    Owner_80112004 *owner;
    Step_80112004 *step;
} Move_80112004;

typedef struct {
    u8 pad0[9];
    u8 routine;
    u8 padA[0xA];
    Vec16_80112004 pos;
    Vec32_80112004 fixed;
    Vec16_80112004 prevPos;
    Vec32_80112004 prevFixed;
    s16 forward, up, side, pad4A;
    u8 pad4C[8];
    Vec16_80112004 rot;
    u8 pad5C[0xBC - 0x5C];
    s32 hitA;
    u8 padC0[4];
    s32 hitB;
} Actor_80112004;

#define actor ((Actor_80112004 *)arg0)
#define move ((Move_80112004 *)arg1)
#define place ((Place_80112004 *)&Player_pos_fixed)
/* Mode 1 of shot 0x12 variants 1 and 2: drives along a list of steps. A step with a jump moves the
   shot and the player by the same distance. In action 0 it switches to a looping list on reaching
   a set point. A hit on either sphere (unless the first of Game_stage_vars is set) shakes the camera
   and is taken off the stage life (Game_work 0x5C), never below 0; at half of its maximum (0x5E) or
   less, each hit also sets bit 0 of byte 0xC of the trail object the shot carries. */
void Shot12_v1_play(void *arg0, void *arg1) {
    extern Step_80112004 Shot12_loop_step_tbl[];
    s32 damageA = 0;
    s32 damageB = 0;
    s32 dx;
    s32 dz;
    s16 link;
    Vec32_80112004 *fixed;
    Vec32_80112004 *prevFixed;

    if (--move->timer <= 0) {
        if (move->timer == 0) {
            move->speedX = move->nextX << 16;
            move->speedZ = move->nextZ << 16;
            move->angle = move->nextAngle << 16;
            link = move->link;
            if (link < 0) {
                if (link != -1) {
                    move->step = &Shot12_loop_step_tbl[link & 0x7F];
                }
            } else {
                move->step++;
            }
        }
        if (move->step->jump != 0) {
            dx = (move->step->x - actor->pos.x) << 16;
            dz = (move->step->z - actor->pos.z) << 16;
            actor->fixed.x += dx;
            actor->fixed.z += dz;
            actor->prevFixed.x += dx;
            actor->prevFixed.z += dz;
            ((void (*)(void *, void *))Vec_fixed_to_short)(&actor->fixed, &actor->pos);
            ((void (*)(void *, void *))Vec_fixed_to_short)(&actor->prevFixed, &actor->prevPos);
            fixed = &place->fixed;
            fixed->x += dx;
            fixed->z += dz;
            prevFixed = &place->prevFixed;
            prevFixed->x += dx;
            prevFixed->z += dz;
            ((void (*)(void *, void *))Vec_fixed_to_short)(fixed, (u8 *)fixed - 8);
            ((void (*)(void *, void *))Vec_fixed_to_short)(prevFixed, &place->prevPos);
            move->step++;
        }
        ((void (*)(void *, void *))Shot12_step_rates_set)(actor, move);
    }
    move->speedX += move->accelX;
    actor->forward = move->speedX >> 16;
    move->speedZ += move->accelZ;
    actor->side = move->speedZ >> 16;
    move->angle += move->turn;
    actor->rot.y = move->angle >> 16;
    ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->forward, 0, actor->side);
    if (actor->routine == 0 && ((u32 (*)(void *, void *))Vec_distance_xz)(&actor->pos, (void *)&Shot12_loop_start_point) < 0x40) {
        move->step = Shot12_loop_step_tbl;
        if (move->step->jump != 0) {
            move->timer = Shot12_loop_step_tbl[0].time;
        } else {
            ((void (*)(void *, void *))Shot12_step_rates_set)(actor, move);
        }
        actor->routine++;
    }
    if ((actor->hitA & 0xFFFFFF) && (actor->hitA & 0x1C000000)) {
        damageA = actor->hitA & 0xFFFFFF;
    }
    if ((actor->hitB & 0xFFFFFF) && (actor->hitB & 0x1C000000)) {
        damageB = actor->hitB & 0xFFFFFF;
    }
    if (damageA < damageB) {
        damageA = damageB;
    }
    if (damageA != 0 && *(u16 *)&Game_stage_vars == 0) {
        ((void (*)(s32, s32, s32, void *))Swing_Camera2)(0x1E, 0x400, 0x2800, &actor->pos);
        *(s16 *)&Game_stage_life -= damageA;
        if (*(s16 *)&Game_stage_life < 0) {
            *(s16 *)&Game_stage_life = 0;
        }
        if (*(s16 *)&Game_stage_life <= *(s16 *)&Game_stage_life_max / 2) {
            move->owner->flags |= 1;
        }
    }
}
#undef actor
#undef move
#undef place

/* Takes the current driving step: its time, target speeds, target heading and what follows, and
   works out the change per frame that reaches them in that time. */
void Shot12_step_rates_set(SHOT12_WORK *shot, SHOT12_FROM_CC *move) {
    s16 *step = (s16 *)move->step_list;
    s32 turn;

    move->step_time = step[4];
    move->goal_speed_x = step[1];
    move->goal_speed_z = step[2];
    move->goal_heading = step[3];
    move->step_next = step[5];
    move->speed_x_rate = ((move->goal_speed_x - shot->speed_x) << 16) / move->step_time;
    move->speed_z_rate = ((move->goal_speed_z - shot->speed_z) << 16) / move->step_time;
    turn = (move->goal_heading - shot->heading) & 0xFFF;
    if (turn > 0x800) {
        turn -= 0x1000;
    }
    if (turn < -0x800) {
        turn = 0x1000 - turn;
    }
    move->heading_rate = (turn << 16) / move->step_time;
}

/* While the shot is visible, adds two hit spheres for it: radius 0x100 at 0x280 above its position
   and radius 0x60 at its position, each with its own hit word. */
void Shot12_v1_hit_add(SHOT12_WORK *shot, SHOT12_FROM_CC *move) {
    typedef struct { s16 x, y, z, pad; } SVec8011250C;
    SHOT12_WORK *work = shot;
    SHOT12_FROM_CC *data = move;

    if (work->flags & 1) {
        *(SVec8011250C *)&data->small_sphere_pos[0] = *(SVec8011250C *)&work->x;
        *(SVec8011250C *)&data->big_sphere_pos[0] = *(SVec8011250C *)&data->small_sphere_pos[0];
        data->small_sphere_pos[1] -= 0x280;
        Hit_sphere_add(&data->big_sphere_pos[0], 0x100, 0, 0, work->id, (s32 *)(&work->big_sphere_hit_word), 0x2000000, 0, 0);
        Hit_sphere_add(&data->small_sphere_pos[0], 0x60, 0, 0, work->id, (s32 *)(&work->small_sphere_hit_word), 0x2000000, 0, 0);
    }
}

extern void (*Shot12_v3_mode_tbl[])(u8 *, u16 *);

/* Frame of shot 0x12 variant 3: keeps the last position, runs the mode routine, bobs on a sine
   wave, rebuilds the matrix and queues it for the test against solid objects. */
void Shot12_v3_main(SHOT12_WORK *shot, u16 *bob) {
    ActorFixed scale = Shot12_scale;

    *(ActorVec16 *)&shot->prev_x = *(ActorVec16 *)&shot->x;
    *(ActorVec32 *)&shot->prev_x_fixed = *(ActorVec32 *)&shot->x_fixed;
    *(ActorVec16 *)&shot->prev_pitch = *(ActorVec16 *)&shot->pitch;
    Shot12_v3_mode_tbl[shot->mode](shot, bob);
    shot->y = bob[1] + ((Sin64_tbl[bob[0] & 0x3F] * 5) >> 12);
    bob[0]++;
    shot->x_fixed = shot->x << 16;
    shot->y_fixed = shot->y << 16;
    shot->z_fixed = shot->z << 16;
    RotMatrixYXZ(&shot->pitch, (u8 *)shot + 0x8C);
    ScaleMatrix((u8 *)shot + 0x8C, (s32 *)&scale);
    *(ActorVec16 *)&shot->draw_pos[0] = *(ActorVec16 *)&shot->x;
    Obj_solid_add((UpdateActor *)shot, 1, -1, 0);
}

extern s8 Game_stage_no;
void Obj_model_set_extra(u8 *, s32);
extern u8 Shot12_v3_examine_box[];

/* Init of shot 0x12 variant 3: model (from the second model list in stage 0x0D), animation data,
   bob base height and no speed. Sets byte 0xE, so the first visit may already take the exit. */
void Shot12_v3_init(SHOT12_WORK *shot, u16 *bob) {
    shot->flags |= 6;
    if (Game_stage_no == 0xD) {
        Obj_model_set_extra(shot, 0);
    } else {
        Obj_model_set((s32)shot, 0);
    }
    shot->model_color = 0x808080;
    shot->examine_box = Shot12_v3_examine_box;
    shot->xC = 0;
    shot->leave_now = 1;
    bob[0] = 0;
    bob[1] = (u16)shot->y;
    shot->speed_x = 0;
    shot->speed_y = 0;
    shot->speed_z = 0;
    shot->act = 0;
    shot->mode++;
}

RODATA_WORDS(Actor32_r4_height_tbl, "0xF448F76B, 0xF510F2B8, 0x0000F254");
RODATA_WORDS(Shot12_scale, "0x00000200, 0x00000200, 0x00000200");
void Sce_flag_on();
s32 Obj_riders_release();

typedef struct {
    u16 posX, posY, posZ, angle;
    u8 stage, area, entry;
} Exit_8011285C;

typedef struct {
    u8 pad0[0xBD];
    u8 flags;
    u8 padBE[0x184 - 0xBE];
    void *target;
} Player_8011285C;

typedef struct {
    u8 pad0[9];
    u8 step;
    u8 padA[3];
    s8 kind;
    s8 done;
} Actor_8011285C;

typedef struct {
    s16 posX, posY, posZ;
    u8 pad6[4];
    s16 angle;
    u8 stage, mode, area, entry, effect, sound;
} Request_8011285C;

/* Mode 1 of shot 0x12 variant 3: something the player can examine. Byte 0xD picks the message, the
   two story flags and the exit. When examined it shows the message. If the tested flag is then set it
   fades out and sets the done flag, and with byte 0xE at 1 (as init leaves it) asks for the exit and
   frees itself. If the tested flag is clear it lets the player go and waits to be examined again,
   with byte 0xE back at 1. The request struct's field names are shifted: its stage, mode, area, entry,
   effect and sound are the area change's state, pos-from-list, stage, area, fade in and fade out. */
void Shot12_v3_play(Actor_8011285C *actor) {
    extern s32 Shot12_v3_message_tbl[];
    extern s32 Shot12_v3_done_flag_tbl[];
    extern Exit_8011285C *Shot12_v3_exit_tbl[];
    extern s32 Shot12_v3_test_flag_tbl[];
#define REQUEST ((Request_8011285C *)&Area_change_pos)
    Player_8011285C *player = (Player_8011285C *)&Player_work;
    s32 message = Shot12_v3_message_tbl[actor->kind];
    s32 doneFlag = Shot12_v3_done_flag_tbl[actor->kind];
    s32 testFlag = Shot12_v3_test_flag_tbl[actor->kind];
    Exit_8011285C *exit;

    switch (actor->step) {
    case 0:
        if (player->target == actor) {
            player->target = 0;
            player->flags |= 0x40;
            actor->step++;
        }
        break;
    case 1:
        if (message != 0x7FFFFFFF) {
            ((s32 (*)(s32, s32))MojiTaskExec2)(0, message);
        }
        actor->step++;
        break;
    case 2:
        if (message != 0x7FFFFFFF) {
            if (!(*(s32 *)&Moji_flag & 0x8000000)) {
                if (testFlag != 0x7FFFFFFF) {
                    if (((s32 (*)(s32))Sce_flag_test)(testFlag) != 0) {
                        ((void (*)(s32))Screen_fade_start)(0xA);
                        actor->step = 3;
                    } else {
                        actor->done = 0;
                        actor->step = 4;
                    }
                } else {
                    actor->step = 4;
                }
            }
        } else {
            if (testFlag != 0x7FFFFFFF) {
                if (((s32 (*)(s32))Sce_flag_test)(testFlag) != 0) {
                    ((void (*)(s32))Screen_fade_start)(0xA);
                    actor->step = 3;
                } else {
                    actor->done = 0;
                    actor->step = 4;
                }
            } else {
                actor->step = 4;
            }
        }
        break;
    case 3:
        if (*(s16 *)&Screen_fade_state == 0) {
            actor->step++;
        }
        break;
    case 4:
        player->flags &= ~0x40;
        actor->step++;
        break;
    case 5:
        if (doneFlag != 0x7FFFFFFF) {
            if (testFlag == 0x7FFFFFFF || ((s32 (*)(s32))Sce_flag_test)(testFlag) != 0) {
                ((void (*)(s32))Sce_flag_on)(doneFlag);
            }
        }
        if (actor->done == 1) {
            exit = Shot12_v3_exit_tbl[actor->kind];
            if ((s32)exit != 0x7FFFFFFF) {
                REQUEST->stage = exit->stage;
                REQUEST->area = exit->area;
                REQUEST->entry = exit->entry;
                REQUEST->posX = exit->posX;
                REQUEST->posY = exit->posY;
                REQUEST->posZ = exit->posZ;
                REQUEST->angle = exit->angle;
                REQUEST->mode = 0;
                REQUEST->sound = 0xFF;
                if (actor->kind == 4) {
                    REQUEST->effect = 0xFF;
                } else {
                    REQUEST->effect = 2;
                }
            }
            ((void (*)(void *))Obj_riders_release)(actor);
            ((void (*)(void *))Shot_free)(actor);
        } else {
            actor->done = 1;
            actor->step = 0;
        }
        break;
    }
}
#undef REQUEST

extern void (*Shot12_v4_mode_tbl[])(u8 *, s32);

/* Frame of shot 0x12 variant 4: keeps the last position and angles, runs the mode routine and
   rebuilds the matrix. Unlike the other variants it does not queue it for the test against solid objects. */
void Shot12_v4_main(SHOT12_WORK *actor, s32 work) {
    ActorFixed scale = Shot12_scale;

    *(ActorVec16 *)&actor->prev_x = *(ActorVec16 *)&actor->x;
    *(ActorVec32 *)&actor->prev_x_fixed = *(ActorVec32 *)&actor->x_fixed;
    *(ActorVec16 *)&actor->prev_pitch = *(ActorVec16 *)&actor->pitch;
    Shot12_v4_mode_tbl[actor->mode](actor, work);
    RotMatrixYXZ(&actor->pitch, (u8 *)actor + 0x8C);
    ScaleMatrix((u8 *)actor + 0x8C, (s32 *)&scale);
    *(ActorVec16 *)&actor->draw_pos[0] = *(ActorVec16 *)&actor->x;
}

/* Mode 1 of shot 0x12 variant 4: bobs on a sine wave while byte 0xC is 0, else stays at the base
   height; then remakes the 16.16 position. */
void Shot12_v4_play(SHOT_WORK *shot, u16 *bob) {
    if ((s8)shot->xC == 0) {
        shot->y = bob[1] + (Sin64_tbl[bob[0] & 0x3F] * 5 >> 12);
        bob[0]++;
    } else {
        shot->y = bob[1];
    }
    shot->x_fixed = shot->x << 16;
    shot->y_fixed = shot->y << 16;
    shot->z_fixed = shot->z << 16;
}

extern void (*Shot20_mode_tbl[])();
void Shot20_burst_try(SHOT20_WORK *actor);
void Shot20_hit_add(SHOT20_WORK *actor);

/* Frame of shot kind 0x20: after init it first tests whether it ends, then runs the mode routine
   and adds its hit sphere. */
void Shot20_main(SHOT_WORK *actor) {
    if (actor->mode != 0) {
        Shot20_burst_try(actor);
    }
    Shot20_mode_tbl[actor->mode](actor);
    Shot20_hit_add(actor);
}

extern u8 Shot20_body_box[];
extern u8 Shot20_u_tbl;
extern u8 Shot20_v_tbl;
/* Init of shot kind 0x20: body box, a velocity of minus 2.5 times the sine and cosine of its heading,
   five trail points at its position, 180 frames to live. */
void Shot20_init(SHOT20_WORK *actor) {
    UpdateActor *a = (UpdateActor *)actor;
    s32 unused[4];

    actor->body_box = Shot20_body_box;
    actor->sprite_texture = 0x3DC8002A;
    actor->sprite_color = 0x2E808080;
    actor->flags |= 2;
    a->fixed.x = a->pos.x << 16;
    a->fixed.y = a->pos.y << 16;
    a->fixed.z = a->pos.z << 16;
    actor->hit_word = 0;
    actor->hit_state = 0;
    actor->sprite_x = a->pos.x;
    actor->sprite_y = a->pos.y;
    actor->sprite_z = a->pos.z;
    a->prevFixed = a->fixed;
    a->prevPos = a->pos;
    *(ActorVector *)&actor->trail_point_1[0] = a->pos;
    *(ActorVector *)&actor->trail_point_2[0] = *(ActorVector *)&actor->trail_point_1[0];
    *(ActorVector *)&actor->trail_point_3[0] = *(ActorVector *)&actor->trail_point_2[0];
    *(ActorVector *)&actor->trail_point_4[0] = *(ActorVector *)&actor->trail_point_3[0];
    *(ActorVector *)&actor->trail_point_5[0] = *(ActorVector *)&actor->trail_point_4[0];
    actor->sprite_u = Shot20_u_tbl;
    actor->sprite_v = Shot20_v_tbl;
    actor->sprite_size = 0x64;
    actor->speed_x = (u32)(-rsin(a->rot.y) * 5) >> 1;
    actor->speed_y = 0;
    actor->speed_z = (u32)(-rcos(a->rot.y) * 5) >> 1;
    actor->accel_x = 0;
    actor->accel_y = 0;
    actor->accel_z = 0;
    actor->step = 0;
    actor->life_timer = 0xB4;
    actor->solid_hit = 0;
    actor->mode++;
    Shot20_hit_add(actor);
}

#include "stage_vec_112f18.h"
void Shot20_trail_draw();
void Shot20_burst_spawn(SHOT20_WORK *actor);

/* Flight of shot kind 0x20: shifts the trail, moves, turns toward the point at Player_body_pos (in the
   player's record) by up to 0x40 a frame and draws the trail. Bursts when its 180 frames run out;
   sounds 0x14B every ten frames after the first two dozen. */
void Shot20_play(SHOT20_WORK *actor) {
    *(SVec112F18 *)&actor->trail_point_5[0] = *(SVec112F18 *)&actor->trail_point_4[0];
    *(SVec112F18 *)&actor->trail_point_4[0] = *(SVec112F18 *)&actor->trail_point_3[0];
    *(SVec112F18 *)&actor->trail_point_3[0] = *(SVec112F18 *)&actor->trail_point_2[0];
    *(SVec112F18 *)&actor->trail_point_2[0] = *(SVec112F18 *)&actor->trail_point_1[0];
    *(SVec112F18 *)&actor->trail_point_1[0] = *(SVec112F18 *)&actor->x;
    actor->x_fixed += actor->speed_x << 8;
    actor->y_fixed += actor->speed_y << 8;
    actor->z_fixed += actor->speed_z << 8;
    actor->sprite_x = actor->x = ((u16 *)&actor->x_fixed)[1];
    actor->sprite_y = actor->y = ((u16 *)&actor->y_fixed)[1];
    actor->sprite_z = actor->z = ((u16 *)&actor->z_fixed)[1];
    actor->heading +=
        Vec_turn_step(&actor->x, Player_body_pos, (u16)actor->heading & 0xFFF, 0x40);
    actor->speed_x = (u32)(-rsin(actor->heading) * 5) >> 1;
    actor->speed_y = 0;
    actor->speed_z = (u32)(-rcos(actor->heading) * 5) >> 1;
    if (--actor->life_timer == 0) {
        Shot20_burst_spawn(actor);
        Shot_free(actor);
    } else {
        if (actor->life_timer < 0x9D) {
            if (++actor->step >= 0xA) {
                actor->step = 0;
                Sound_call2(0x14B, &actor->x);
            }
        }
        Shot20_trail_draw(actor);
    }
}

#include "stage_w5_copy_80113120.h"
s32 Map_ground_height_box_get(u8 *, s32, s32, s32);

/* Bursts and frees the shot on a hit, when the floor test gives less than -0x10, on a solid touch
   (0x7C) or within 0x100 of the player; else keeps the position as the last one. */
void Shot20_burst_try(SHOT20_WORK *shot) {
    s32 unused[4];

    if ((shot->hit_word & 0x1A000000) || Map_ground_height_box_get(&shot->x, 0, 0, 0xFFFF) < -0x10 ||
        shot->solid_hit != 0 || shot->player_dist <= 0xFFFF) {
        Shot20_burst_spawn(shot);
        Shot_free(shot);
    } else {
        *(Rect_80113120 *)&shot->prev_x_fixed = *(Rect_80113120 *)&shot->x_fixed;
        *(Pair_80113120 *)&shot->prev_x = *(Pair_80113120 *)&shot->x;
    }
}

extern u8 **Shot_param_tbl;

/* Adds the shot's hit sphere (radius 0x64), with the attack from its kind's parameter row. */
void Shot20_hit_add(SHOT20_WORK *shot) {
    Hit_sphere_add(&shot->x, 0x64, 0, 0x8000, shot->id, (s32 *)(&shot->hit_word),
                  Shot_param_tbl[shot->kind][9] | 0x04000000, 0, 0);
}

/* The shot's burst: two effects of kind 0x10 (variants 0 and 1) and a ring of eight of kind 0x11. */
void Shot20_burst_spawn(SHOT20_WORK *shot)
{
    EFFECT10_WORK *effect;

    effect = Effect_alloc();
    if (effect != 0) {
        effect->flags = 5;
        effect->kind = 0x10;
        effect->variant = 0;
        effect->table_row = 0;
        *(ActorVector *)&effect->state.pos_x = *(ActorVector *)&shot->x;
    }
    effect = Effect_alloc();
    if (effect != 0) {
        effect->flags = 5;
        effect->kind = 0x10;
        effect->variant = 1;
        effect->table_row = 0;
        *(ActorVector *)&effect->state.pos_x = *(ActorVector *)&shot->x;
    }
    Effect11_ring_spawn(1, 0, 8, (u16 *)(&shot->x));
}

/* Emits five textured strips between the actor's point pairs, one texture corner (u, v) each. */
void *Sprite_queue_alloc();

/* Draws the trail: five textured quads, one for each of the five kept positions. */
void Shot20_trail_draw(u8 *shot) {
    s32 i;
    s32 u, v, row, uv0, uv1;
    s32 *prim;
    s32 offset;

    for (i = 0; i < 5; i++) {
        offset = (i + 1) * 2;
        u = (&Shot20_u_tbl)[offset];
        v = (&Shot20_v_tbl)[offset];
        prim = Sprite_queue_alloc();
        prim[1] = 0x2E808080;
        prim[2] = *(s32 *)&((SHOT20_WORK *)shot)->trail_point_1[i * 4];
        prim[4] = *(s32 *)&((SHOT20_WORK *)shot)->trail_point_1[i * 4 + 2];
        row = v << 8;
        uv0 = u | 0x3DC80000;
        prim[3] = row | uv0;
        uv1 = (u + 0x1F) | 0x2A0000;
        prim[5] = row | uv1;
        prim[7] = ((v + 0x1F) << 8) | u;
        prim[9] = ((v + 0x1F) << 8) | (u + 0x1F);
        prim[6] = 0x64;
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
void Effect00_piece_mode2(void) {
    Effect_free();
}

/* Entry: runs the mode routine. */
void Effect00_piece_run(EFFECT_WORK *obj) {
    Effect00_piece_mode_tbl[obj->mode](obj);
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
                Effect00_piece_run(part);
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
        Effect00_piece_run(effect);
    } else if (effect->mode != 2) {
        Effect00_emitter_run(effect);
    } else {
        Effect_free(effect);
    }
}

/* Starts an emitter (effect kind 0, variant 0) at a point and returns it, or 0. type is the
   first value of each piece's s16 at 0x24 and variant what is added to it every frame (guess:
   size and growth); param is added to each piece's y every frame; flag keeps the emitter
   across an area change; the emitter is run `frames` times at once. */
u8 *Effect00_emitter_spawn(u16 *position, s8 type, s8 variant, s16 frames, s32 param, u8 flag) {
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
        work->x = position[0];
        work->y = position[1];
        work->z = position[2];
        work->pending_runs = frames;
        if (flag != 0) {
            work->enable |= 0x20;
        } else {
            work->enable &= 0xDF;
        }
        work->rise_speed = param;
        for (i = 0; i < frames; i++) {
            Effect00_emitter_run(work);
        }
    }
    return work;
}

extern void (*Effect05_mode_tbl[])();
extern void (*Effect05_emit_tbl[])();

/* Entry. While byte 0xD is 0 the record is an emitter, run by variant; a spawned particle (byte 0xD set) runs
 * by mode. */
void Effect05_main(EFFECT05_WORK *effect) {
    void (*handler)();

    if (effect->is_particle == 0) {
        handler = Effect05_emit_tbl[effect->variant];
    } else {
        handler = Effect05_mode_tbl[effect->mode];
    }
    handler();
}

/* Emitter: spawns one particle of its kind and variant when the counter is 0 and 16, then frees itself. */
void Effect05_emit(EFFECT05_WORK *emitter) {
    EFFECT05_WORK *particle;

    if (!(emitter->frame_count & 0xF)) {
        particle = Effect_alloc();
        particle->flags = 3;
        particle->kind = emitter->particle_kind;
        particle->variant = emitter->variant;
        particle->particle_kind = emitter->particle_kind;
        particle->is_particle = 1;
        particle->color_type = (u8)emitter->color_type;
        particle->x = (u16)emitter->x;
        particle->y = (u16)emitter->y;
        particle->z = (u16)emitter->z;
        if ((s8)particle->color_type == 7) {
            particle->sprite_texture = 0x3D48000E;
        } else {
            particle->sprite_texture = 0x3D48002E;
        }
        particle->sprite_color = 0x2E000000;
        particle->sprite_u = 0xA0;
        particle->sprite_v = 0x60;
        particle->sprite_size = 0x10;
        if (particle->variant == 0) {
            particle->frame_count = 0x4E;
        } else {
            particle->frame_count = 0xF0;
        }
    }
    if (emitter->frame_count >= 0x10) {
        Effect_free(emitter);
    }
    emitter->frame_count++;
}

extern s32 Effect05_color_unit_tbl[];

/* A particle's mode 0, run every frame: fades its colour in over the first 16 frames. Variant 0 also fades out
 * over the last 32. Byte 0xB counts the life down, then mode 1. */
void Effect05_particle_run(EFFECT05_WORK *arg0) {
    EFFECT05_WORK *a;
    u8 c;

    a = (u8 *)arg0;
    switch (a->variant) {
    case 0:
        c = a->frame_count;
        if (c >= 0x3F) {
            goto add;
        }
        if (c < 0x21) {
            a->sprite_color = a->sprite_color - (Effect05_color_unit_tbl[(s8)((u8 *)a)[0xE]] << 2);
        }
        break;
    case 1:
        if (a->frame_count < 0xE1) {
            break;
        }
add:
        a->sprite_color = a->sprite_color + (Effect05_color_unit_tbl[(s8)((u8 *)a)[0xE]] << 3);
        break;
    }
    a->frame_count--;
    if (a->frame_count == 0) {
        a->mode++;
    }
}

/* Mode 1: frees the effect. */
void Effect05_free(void) {
    ((void (*)())Effect_free)();
}

extern void (*Effect0B_particle_tbl[])();
extern void (*Effect0B_emitter_tbl[])();

/* Effect 0x0B: byte 0xD says which table is used by variant (byte 3): 0 is an emitter, not
 * drawn; otherwise it is one of the drawn particles that an emitter made. */
void Effect0B_main(EFFECT0B_WORK *work) {
    void (*handler)();

    if (work->is_particle == 0) {
        handler = Effect0B_emitter_tbl[work->variant];
    } else {
        handler = Effect0B_particle_tbl[work->variant];
    }
    handler();
}

/* Variant 0 emitter: while its counter (byte 9) is a multiple of 4 it adds a small particle
 * each frame; the counter goes up on about half the frames and the emitter frees itself at 7. */
void Effect0B_var0_emit(EFFECT_WORK *emitter) {
    EFFECT_WORK *particle;

    if (emitter->act < 7) {
        if (!(emitter->act & 3)) {
            particle = Effect_alloc();
            if (particle != NULL) {
                particle->flags = 3;
                particle->kind = emitter->kind;
                particle->variant = emitter->variant;
                particle->xC = emitter->xC;
                particle->xD = 1;
                particle->xE = 8;
                particle->z = (u16)emitter->z;
                particle->x = (u16)emitter->x;
                particle->y = (u16)emitter->y;
                particle->sprite_texture = 0x3D48004E;
                particle->sprite_color = 0x2E404040;
                particle->sprite_u = 0x20;
                particle->sprite_v = 0;
                particle->sprite_size = (rand() & 1) + 1;
            }
        }
        emitter->act += rand() & 1;
    } else {
        Effect_free(emitter);
    }
}

/* Variant 0 particle: while life (byte 0xE) lasts it rises 1 to 3 units, drifts in x and z,
 * grows every other frame and darkens. Byte 0x22 is the u of its picture: every third frame it
 * moves to the next 32 wide picture, up to u 0x80. Then it frees itself. */
void Effect0B_var0_move(EFFECT0B_WORK *particle) {
    if ((s8)((u8 *)particle)[0xE] > 0) {
        if ((s8)((u8 *)particle)[0xE] % 3 == 0) {
            if (particle->sprite_u < 0x80) {
                particle->sprite_u += 0x20;
            }
        }
        particle->x += rand() & 1;
        particle->z += rand() & 1;
        if (!((u8)particle->life_left & 1)) {
            *(u16 *)&particle->y = (u16)((u16)particle->y - 2) - (rand() & 1);
        } else {
            *(u16 *)&particle->y = (u16)((u16)particle->y - 1) - (rand() & 1);
        }
        if (!((u8)particle->life_left & 1)) {
            particle->sprite_size += 1;
        }
        particle->sprite_color += 0xFFFDFDFE;
        particle->life_left--;
    } else {
        Effect_free(particle);
    }
}

/* Variant 1 emitter: while its counter (byte 9) is a multiple of 16 it adds a particle a few
 * units off its position each frame; the counter rises by 0 to 3 and it frees itself at 0x30. */
void Effect0B_var1_emit(EFFECT_WORK *emitter) {
    EFFECT_WORK *particle;

    if (emitter->act < 0x30) {
        if (!(emitter->act & 0xF)) {
            particle = Effect_alloc();
            if (particle != NULL) {
                particle->flags = 3;
                particle->kind = emitter->kind;
                particle->variant = emitter->variant;
                particle->xC = emitter->xC;
                particle->xD = 1;
                particle->xE = 0x10;
                particle->z = (u16)emitter->z + (rand() & 3);
                particle->x = (u16)emitter->x + (rand() & 3);
                particle->y = (u16)emitter->y + (rand() & 3);
                particle->sprite_texture = 0x3D48004E;
                particle->sprite_color = 0x2E404040;
                particle->sprite_u = 0x20;
                particle->sprite_v = 0;
                particle->sprite_size = (rand() & 1) + 2;
            }
        }
        emitter->act += rand() & 3;
    } else {
        Effect_free(emitter);
    }
}

/* Variant 1 particle: as the variant 0 one (rise, drift, grow, darken, free at the end of its
 * life) but it moves to the next picture (u in byte 0x22) only every sixth frame. */
void Effect0B_var1_move(EFFECT0B_WORK *particle) {

    if (*(s8 *)&((u8 *)particle)[0xE] > 0) {
        if (*(s8 *)&((u8 *)particle)[0xE] % 6 == 0) {
            if (((u8 *)particle)[0x22] < 0x80) {
                ((u8 *)particle)[0x22] += 0x20;
            }
        }
        particle->x += ((s32 (*)(void))rand)() & 1;
        particle->z += ((s32 (*)(void))rand)() & 1;
        if (!(((u8 *)particle)[0xE] & 1)) {
            *(u16 *)&particle->y = (u16)((u16)particle->y - 2) - (((s32 (*)(void))rand)() & 1);
        } else {
            *(u16 *)&particle->y = (u16)((u16)particle->y - 1) - (((s32 (*)(void))rand)() & 1);
        }
        if (!(((u8 *)particle)[0xE] & 1)) {
            particle->sprite_size += 1;
        }
        particle->sprite_color += 0xFFFDFDFE;
        ((u8 *)particle)[0xE]--;
    } else {
        ((void (*)(void *))Effect_free)(((u8 *)particle));
    }
}
#undef work

/* Variant 2 emitter: while byte 0xF is 1 it adds large particles, up to 0x7F units off down x
 * and z, while its counter is a multiple of 8 (it rises by 0 to 3 a frame). It never frees
 * itself here. */
void Effect0B_var2_emit(EFFECT_WORK *emitter) {
    EFFECT_WORK *particle;

    if ((s8)emitter->xF == 1) {
        if (!(emitter->act & 7)) {
            particle = Effect_alloc();
            if (particle != NULL) {
                particle->flags = 3;
                particle->kind = emitter->kind;
                particle->variant = emitter->variant;
                particle->xC = emitter->xC;
                particle->xD = 1;
                particle->xE = 0x40 - (rand() & 0xF);
                particle->xF = emitter->xF;
                particle->x = (u16)emitter->x - (rand() & 0x7F);
                particle->z = (u16)emitter->z - (rand() & 0x7F);
                particle->y = (u16)emitter->y;
                particle->sprite_texture = 0x3D48004E;
                particle->sprite_color = 0x2E404040;
                particle->sprite_u = 0x20;
                particle->sprite_v = 0;
                particle->sprite_size = (rand() & 0x3F) + 0xDC;
            }
        }
        emitter->act += rand() & 3;
    }
}

/* Variant 2 particle: rises 10 to 17 units a frame, drifts down x and z, grows and darkens;
 * frees itself when its life (byte 0xE) runs out. */
void Effect0B_var2_move(EFFECT0B_WORK *particle) {
    s32 r;
    u16 y;

    if (particle->life_left > 0) {
        particle->x -= rand() & 7;
        particle->z -= rand() & 7;
        r = rand() & 7;
        y = (u16)particle->y - 0xA;
        particle->y = y - r;
        particle->life_left--;
        particle->sprite_size += 2;
        particle->sprite_color += 0xFFFEFEFF;
    } else {
        Effect_free(particle);
    }
}

/* Variant 3 emitter: like the variant 0 one, but its particles are large, spread up to 0x3F
 * units and take their life and rising speed from the emitter's bytes 0xE and 0xF. */
void Effect0B_var3_emit(EFFECT0B_WORK *emitter) {
    EFFECT0B_WORK *particle;

    if (emitter->act < 7) {
        if (!(emitter->act & 3)) {
            particle = (u8 *)Effect_alloc();
            if (particle != NULL) {
                particle->flags = 3;
                particle->kind = emitter->kind;
                particle->variant = emitter->variant;
                particle->xC = emitter->xC;
                particle->is_particle = 1;
                particle->life_left = (u8)emitter->life_left - (rand() & 0xF);
                particle->xF = emitter->xF;
                particle->x = (u16)emitter->x - (rand() & 0x3F);
                particle->z = (u16)emitter->z - (rand() & 0x3F);
                particle->y = (u16)emitter->y;
                particle->sprite_texture = 0x3D48004E;
                particle->sprite_color = 0x2E404040;
                particle->sprite_u = 0x20;
                particle->sprite_v = 0;
                particle->sprite_size = (rand() & 0x1F) + 0xA0;
            }
        }
        emitter->act += rand() & 1;
    } else {
        Effect_free(emitter);
    }
}

#include "stage_fading_spark.h"

/* Variant 3 particle: rises by its speed plus 0 to 3, drifts down x and z, grows and darkens;
 * frees itself when its life runs out. */
void Effect0B_var3_move(FadingSpark *particle) {
    if (particle->life > 0) {
        particle->x -= rand() & 3;
        particle->z -= rand() & 3;
        particle->y -= particle->speed + (rand() & 3);
        particle->life--;
        particle->size += 2;
        particle->color += 0xFFFEFEFF;
    } else {
        Effect_free(particle);
    }
}

/* Entry: runs the mode routine. */
void Effect0F_main(EFFECT_WORK *obj) {
    Effect0F_mode_tbl[obj->mode](obj);
}

#include "stage_effect_init.h"
/* Mode 0: sets the sprite up by variant, which also picks the mode that runs it. */
void Effect0F_init(StageEffect *effect) {
    initStageEffect(effect);
}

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
void Effect10_main(EFFECT_WORK *obj) {
    Effect10_mode_tbl[obj->mode](obj);
}

extern u16 Effect10_width_speed_tbl[][4];
extern u16 Effect10_width_accel_tbl[][4];
extern u16 Effect10_height_speed_tbl[];
extern u16 Effect10_height_accel_tbl[][4];

/* Sets up a spinning model. Variants 0 and 1 take their growth speeds from tables
 * (row in byte 0xC) and go to mode 1; variant 0 also plays sound 0x14F. Variants 2 to
 * 4 go to mode 3 and variant 5 to mode 4, both on models picked by a second id. */
void Effect10_init(EFFECT10_WORK *effect) {
    s32 model_id;

    effect->flags |= 2;
    if (effect->variant >= 2) {
        effect->mode = 3;
        switch (effect->variant - 2) {
        case 0:
        case 1:
            model_id = 0;
            break;
        case 2:
            model_id = 1;
            break;
        case 3:
            model_id = 0;
            effect->mode = 4;
            break;
        }
        Obj_model_set((s32)effect, (s32)&model_id);
        *(s32 *)&effect->scale_x = 0x1000;
        effect->matrix_cells_02_10 = 0;
        *(s32 *)&effect->scale_y = 0x1000;
        effect->matrix_cells_20_21 = 0;
        *(s32 *)&effect->scale_z = 0x1000;
        effect->scale_z = 0;
        effect->scale_y = 0;
        effect->scale_x = 0;
        effect->state.model_color = 0x02808080;
    } else {
        effect->state.width = 0;
        effect->state.width_speed = Effect10_width_speed_tbl[effect->variant][effect->table_row];
        effect->state.width_accel = Effect10_width_accel_tbl[effect->variant][effect->table_row];
        if (effect->variant == 0) {
            effect->state.height_speed = Effect10_height_speed_tbl[effect->table_row];
            effect->state.height_accel = Effect10_height_accel_tbl[effect->variant][effect->table_row];
            effect->state.height = 0;
            Sound_call2(0x14F, &effect->state.pos_x);
        }
        Obj_model_set((s32)effect, (s32)(&effect->variant));
        *(s32 *)&effect->scale_x = 0x1000;
        *(s32 *)&effect->scale_y = 0x1000;
        *(s32 *)&effect->scale_z = 0x1000;
        effect->state.model_color = 0x02808080;
        effect->matrix_cells_02_10 = 0;
        effect->matrix_cells_20_21 = 0;
        effect->scale_z = 0;
        effect->scale_y = 0;
        effect->scale_x = 0;
        effect->act = 0;
        effect->step = 0;
        effect->fade_level = 0x20;
        effect->mode++;
    }
}

void RotMatrixY(s32, void *);

/* Widens the model by a speed that drops each frame, and turns it. Variant 0 also raises
 * its height, which slows and comes back down; variant 1 fades. Frees itself when the
 * widening speed or the height turns negative. */
void Effect10_play(u8 *effect) {
    u8 *state = effect + 0x2C;
    u8 fade;
    s32 level;

    ((EFFECT10_WORK *)effect)->state.width_speed += ((EFFECT10_WORK *)effect)->state.width_accel;
    ((EFFECT10_WORK *)effect)->state.width += ((EFFECT10_WORK *)effect)->state.width_speed;
    if (((EFFECT10_WORK *)effect)->variant == 0) {
        ((EFFECT10_WORK *)effect)->state.height_speed += ((EFFECT10_WORK *)effect)->state.height_accel;
        ((EFFECT10_WORK *)effect)->state.height += ((EFFECT10_WORK *)effect)->state.height_speed;
    } else {
        fade = ((EFFECT10_WORK *)effect)->fade_level;
        level = fade << 2;
        if (fade != 0) {
((EFFECT10_WORK *)effect)->fade_level = fade - 1;
}
        ((EFFECT10_WORK *)effect)->state.model_color = 0x2000000 | (level << 16) | (level << 8) | level;
    }
    if (*(s16 *)&((EFFECT10_STATE *)state)->height < 0 || *(s16 *)state < 0) {
        Effect_free(effect);
        return;
    }
    *(s32 *)&((EFFECT10_WORK *)effect)->scale_x = 0x1000;
    *(s32 *)&((EFFECT10_WORK *)effect)->scale_y = 0x1000;
    *(s32 *)&((EFFECT10_WORK *)effect)->scale_z = 0x1000;
    ((EFFECT10_WORK *)effect)->matrix_cells_02_10 = 0;
    ((EFFECT10_WORK *)effect)->matrix_cells_20_21 = 0;
    ((EFFECT10_WORK *)effect)->scale_x = ((EFFECT10_WORK *)effect)->scale_z = ((EFFECT10_STATE *)state)->width;
    ((EFFECT10_WORK *)effect)->scale_y = ((EFFECT10_STATE *)state)->height;
    RotMatrixY(++((EFFECT10_WORK *)effect)->act << 7, effect + 0x18);
}

/* Mode 1: frees the effect. */
void Effect10_free(void) {
    ((void (*)())Effect_free)();
}

/* Spins the model while its length (y scale) grows to full over the first frames;
 * variants 2 and 3 add a swing from the sine table. Never ends by itself. */
void Effect10_mode3(EFFECT10_WORK *effect) {
    s32 size;
    s32 grow;
    s32 angle;

    *(s32 *)&effect->scale_x = 0x1000;
    *(s32 *)&effect->scale_y = 0x1000;
    *(s32 *)&effect->scale_z = 0x1000;
    effect->matrix_cells_02_10 = 0;
    effect->matrix_cells_20_21 = 0;
    grow = effect->step;
    if (grow == 0x80) {
        size = 0x80;
    } else {
        grow += 0x10;
        size = grow - effect->act;
        if (size >= 0x80) {
            size = 0x80;
        }
        effect->step = size;
    }
    angle = (u8)++effect->act * 128;
    switch (effect->variant - 2) {
    case 0:
        effect->scale_x = effect->scale_z = 0x300;
        effect->scale_y = size * 12 + rsin(angle) / 32;
        break;
    case 1:
        effect->scale_x = effect->scale_z = 0x200;
        effect->scale_y = size * 16 + rcos(angle) / 16;
        break;
    case 2:
        effect->scale_x = effect->scale_z = 0x300;
        break;
    }
    RotMatrixY(effect->act << 7, &effect->scale_x);
}

extern u8 Effect10_length_tbl[];

/* Spins the model at a fixed size taken from byte 0xA; variant 5 instead follows a
 * table of lengths for 32 frames and is freed. */
void Effect10_mode4(EFFECT10_WORK *effect) {
    s32 count;
    s32 type;
    u8 size;

    *(s32 *)&effect->scale_x = 0x1000;
    *(s32 *)&effect->scale_y = 0x1000;
    *(s32 *)&effect->scale_z = 0x1000;
    effect->matrix_cells_02_10 = 0;
    effect->matrix_cells_20_21 = 0;
    effect->act++;
    count = effect->act;
    type = effect->variant - 2;
    size = effect->step;
    switch (type) {
    case 0:
        effect->scale_x = effect->scale_z = 0x300;
        effect->scale_y = size * 12;
        break;
    case 1:
        effect->scale_x = effect->scale_z = 0x200;
        effect->scale_y = size << 4;
        break;
    case 2:
        effect->scale_x = effect->scale_z = 0x300;
        break;
    case 3:
        if ((u8)count >= 0x20) {
            Effect_free(effect);
            return;
        }
        effect->scale_x = effect->scale_z = 0x300;
        effect->scale_y = Effect10_length_tbl[effect->act] << 4;
        break;
    }
    RotMatrixY(effect->act << 7, &effect->scale_x);
}

/* Fades the colour out as the count in byte 0xA runs down, then frees the effect.
 * Variant 4 also gets wider. */
void Effect10_fade(EFFECT10_WORK *effect) {
    u8 count;
    s32 low;
    effect->act++;
    count = --effect->step;
    if (count == 0) {
        Effect_free(effect);
    } else {
        low = count << 3;
        if (effect->variant == 4) {
            effect->scale_x = effect->scale_z = (effect->act + 0xC) << 6;
        }
        effect->state.model_color = (count << 19) | 0x2000000 | (count << 11) | low;
    }
}

/* Mode 1: frees the effect. */
void Effect10_mode6(void) {
    ((void (*)())Effect_free)();
}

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

/* Mode 1: frees the effect. */
void Effect11_mode3(void) {
    ((void (*)())Effect_free)();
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

void *Obj_work_get(s8);
extern s8 Game_stage_no;
extern s32 (*Effect15_variant_tbl[])();

/* Effect kind 0x15: a trail of sprites that follows the object named by byte 0xC. Byte 3 picks
 * one of three forms. In stage 0xD it does nothing while that object's byte 0xC is 0. */
void Effect15_main(EFFECT15_WORK *effect) {
    SHOT12_WORK *owner;

    owner = Obj_work_get(effect->owner_id);
    if ((Game_stage_no != 0xD) || ((s8)owner->xC != 0)) {
        Effect15_variant_tbl[effect->variant](effect);
    }
}

/* Entry: runs the mode routine. */
void Effect15_rear_run(EFFECT15_WORK *obj) {
    Effect15_rear_mode_tbl[obj->mode](obj);
}

/* Init, the same for all three forms of the trail: sets mode 1, clears the growth count at byte 0xF
 * and empties the sixteen 2-byte sprite slots (flags and frame) at 0x28. */
void Effect15_init(EFFECT15_WORK *effect) {
    u32 i = 0;
    u8 *slot = &effect->state.sprite_slots[0];

    effect->mode = 1;
    effect->act = 0;
    effect->step = 0;
    effect->xB = 0;
    effect->age = 0;
    do {
        slot[0] = 0;
        slot[1] = 0;
        slot += 2;
    } while (++i < 0x10);
}

typedef struct { u8 flags; s8 frame; } TrailSlot80115570;
void Effect15_rear_sprites_queue(EFFECT15_WORK *, s32, s8);
extern s32 Effect15_rear_distance_tbl[];
extern s32 Effect15_rear_height_tbl[];

/* Play of the form byte 3 = 0: sits behind the owner by a distance picked by byte 0xD and ages six
 * sprites (frames 0 to 0x18), starting one more every 4 frames. Byte 0xD = 0 ends it when the owner
 * is no longer live; 1 ends it when the owner's forward speed (0x44) is 0; other values never end it here. */
void Effect15_rear_play(EFFECT15_WORK *effect) {
    TrailSlot80115570 *slots = (TrailSlot80115570 *)(&effect->state.sprite_slots[0]);
    u8 *slot;
    OBJ_WORK *owner = Obj_work_get(effect->owner_id);
    s32 speed;
    u32 i;
    s32 mode;
    s32 state;

    mode = effect->size_row;
    if (mode == 0) {
        state = owner->flags & 1;
    } else if (mode == 1) {
        state = owner->speed_x;
    } else {
        goto follow;
    }
    if (state == 0) {
        effect->mode++;
        return;
    }
follow:
    if (effect->age < 0x40) {
        effect->age++;
    }
    effect->x = (u16)owner->x;
    effect->y = (u16)owner->y;
    effect->z = (u16)owner->z;
    speed = Effect15_rear_distance_tbl[effect->size_row];
    effect->x += (u32)(rsin((owner->heading + 0x800) & 0xFFF) * speed) >> 12;
    effect->z += (u32)(rcos((owner->heading + 0x800) & 0xFFF) * speed) >> 12;
    effect->y -= Effect15_rear_height_tbl[effect->size_row];
    for (i = 0; i < 6; i++) {
            slot = &slots[i];
        if (((TrailSlot80115570 *)slot)->flags & 1) {
            Effect15_rear_sprites_queue(effect, ((u16)owner->heading + 0x800) & 0xFFF, ((TrailSlot80115570 *)slot)->frame);
            if (++((TrailSlot80115570 *)slot)->frame >= 0x19) {
                ((TrailSlot80115570 *)slot)->frame = 0;
            }
        } else if (i < (effect->age >> 2)) {
            ((TrailSlot80115570 *)slot)->flags |= 1;
        }
    }
}

/* Mode 1: frees the effect. */
void Effect15_free_mode(void) {
    ((void (*)())Effect_free)();
}

extern s32 Effect15_rear_size_tbl[];
typedef struct { s16 x; s16 y; s16 z; s16 pad; } Vec80115780;

/* Queues the two camera-facing sprites of one trail frame, one to each side of the heading given.
 * The later the frame, the farther out and the wider the angle from the heading; the height follows a half sine up to
 * frame 0x10. Byte 0xD picks the base of the size word, which shrinks with the frame. */
void Effect15_rear_sprites_queue(EFFECT15_WORK *effect, s32 heading, s8 index) {
    Vec80115780 pos;
    s16 angle;
    s8 step = index;
    s16 radius;
    s32 turn;
    s32 lift;
    s32 *prim;
    u8 r = 0xF0;
    u8 g = 0xA0;
    u8 b = 0xA0;
    u8 u = 0x80;
    u8 v = 0x40;

    turn = step * 16 + 0x400;
    angle = (heading + turn) & 0xFFF;
    lift = (step << 7) & 0xFFF;
    radius = step * 15;
    pos.x = effect->x + ((rsin(angle) * radius) >> 12);
    pos.z = effect->z + ((rcos(angle) * radius) >> 12);
    if (step < 0x11) {
        pos.y = effect->y - ((rsin(lift) * 0x28) >> 12);
    } else {
        pos.y = effect->y;
    }
    prim = Sprite_queue_alloc();
    {
        s32 high = r << 16;
        s32 low = (g << 8) | 0x2E000000;
        s32 row = v << 8;
        s32 left = u | 0x3D480000;
        s32 right = (u + 0x1F) | 0xE0000;

        prim[1] = b | (high | low);
        prim[3] = row | left;
        prim[5] = row | right;
        prim[7] = ((v + 0x1F) << 8) | u;
        prim[9] = ((v + 0x1F) << 8) | (u + 0x1F);
    }
    prim[2] = *(s32 *) &pos.x;
    prim[4] = *(s32 *) &pos.z;
    prim[6] = Effect15_rear_size_tbl[effect->size_row] - step * 2;
    prim[8] = 0;

    angle -= 0x800;
    angle = (angle - step * 32) & 0xFFF;
    pos.x = effect->x + ((rsin(angle) * radius) >> 12);
    pos.z = effect->z + ((rcos(angle) * radius) >> 12);
    prim = Sprite_queue_alloc();
    {
        s32 high = r << 16;
        s32 low = (g << 8) | 0x2E000000;
        s32 row = v << 8;
        s32 left = u | 0x3D480000;
        s32 right = (u + 0x1F) | 0xE0000;

        prim[1] = b | (high | low);
        prim[3] = row | left;
        prim[5] = row | right;
        prim[7] = ((v + 0x1F) << 8) | u;
        prim[9] = ((v + 0x1F) << 8) | (u + 0x1F);
    }
    prim[2] = *(s32 *) &pos.x;
    prim[4] = *(s32 *) &pos.z;
    prim[6] = Effect15_rear_size_tbl[effect->size_row] - step * 2;
    prim[8] = 0;
}

/* Entry: runs the mode routine. */
void Effect15_front_run(EFFECT15_WORK *obj) {
    Effect15_front_mode_tbl[obj->mode](obj);
}

#include "stage_trail_piece.h"

/* Play of the form byte 3 = 1: sits 500 units along the owner's heading and 0x60 up and ages six
 * sprites (frames 0 to 0xC), starting one more every 2 frames. Ends when the owner is no longer live. */
void Effect15_front_play(EFFECT15_WORK *effect) {
    void Effect15_front_sprites_queue(u8 *, s32, s32);
    TrailPieceState *piece = (TrailPieceState *)(&effect->state.sprite_slots[0]);
    OBJ_WORK *owner;
    u32 i;
    s8 age;

    owner = Obj_work_get(effect->owner_id);
    if (!(owner->flags & 1)) {
        effect->mode++;
        return;
    }
    age = effect->age;
    if (age < 0x40) {
        effect->age = age + 1;
    }
    effect->x = (u16)owner->x;
    effect->y = (u16)owner->y;
    effect->z = (u16)owner->z;
    effect->x += (rsin((u16)owner->heading & 0xFFF) * 500) >> 12;
    effect->z += (rcos((u16)owner->heading & 0xFFF) * 500) >> 12;
    effect->y -= 0x60;
    for (i = 0; i < 6; i++) {
        if (piece[i].flags & 1) {
            Effect15_front_sprites_queue(effect, (u16)owner->heading & 0xFFF, piece[i].frame);
            piece[i].frame++;
            if (piece[i].frame >= 0xD) {
                piece[i].frame = 0;
            }
        } else if (i < (u32)(effect->age >> 1)) {
            piece[i].flags |= 1;
        }
    }
}

#include "stage_pos_115bcc.h"

/* Queues two camera-facing sprites 100 units to either side of the trail's line, "frame" steps of
 * 30 units along the heading. Each step adds 4 to y and takes 4 off the size word. */
void Effect15_front_sprites_queue(u8 *effect, s32 angle, s8 frame) {
    Pos115BCC pos;
    s32 *record;
    s16 heading = angle;
    s32 colour0 = 0x2EF0A0A0;
    s32 colour1 = 0x3D484080;
    s32 uv = 0xE409F;

    pos.x = ((EFFECT15_WORK *)effect)->x + (((rsin(heading) * 15) << 1) * frame >> 12);
    pos.z = ((EFFECT15_WORK *)effect)->z + (((rcos(heading) * 15) << 1) * frame >> 12);
    pos.y = ((EFFECT15_WORK *)effect)->y + frame * 4;
    angle += 0x400;
    angle &= 0xFFF;
    pos.x += rsin(angle) * 100 >> 12;
    pos.z += rcos(angle) * 100 >> 12;
    record = Sprite_queue_alloc();
    record[7] = 0x5F80;
    record[1] = colour0;
    record[3] = colour1;
    record[5] = uv;
    record[9] = 0x5F9F;
    record[6] = 0x80 - frame * 4;
    record[8] = 0;
    record[2] = *(s32 *)&pos.x;
    record[4] = *(s32 *)&pos.z;
    pos.x = ((EFFECT15_WORK *)effect)->x + (((rsin(heading) * 15) << 1) * frame >> 12);
    pos.z = ((EFFECT15_WORK *)effect)->z + (((rcos(heading) * 15) << 1) * frame >> 12);
    angle -= 0x800;
    angle &= 0xFFF;
    pos.x += rsin(angle) * 100 >> 12;
    pos.z += rcos(angle) * 100 >> 12;
    record = Sprite_queue_alloc();
    record[7] = 0x5F80;
    record[1] = colour0;
    record[3] = colour1;
    record[5] = uv;
    record[9] = 0x5F9F;
    record[6] = 0x80 - frame * 4;
    record[8] = 0;
    record[2] = *(s32 *)&pos.x;
    record[4] = *(s32 *)&pos.z;
}

/* Entry: runs the mode routine. */
void Effect15_front_small_run(EFFECT15_WORK *obj) {
    Effect15_front_small_mode_tbl[obj->mode](obj);
}

#include "stage_trail_slot.h"
void Effect15_front_small_sprite_queue(void *, s32, s8);

/* Play of the form byte 3 = 2: sits 0x140 units along the owner's heading and ages four sprites
 * (frames 0 to 8), starting one more every 2 frames. Ends when the owner's forward speed (0x44) is 0. */
void Effect15_front_small_play(EFFECT15_WORK *effect) {
    TrailSlot *slot = (TrailSlot *)(&effect->state.sprite_slots[0]);
    OBJ_WORK *owner = Obj_work_get(effect->owner_id);
    u32 i;

    if (owner->speed_x == 0) {
        effect->mode++;
        return;
    }
    if (effect->age < 0x40) {
        effect->age++;
    }
    effect->x = (u16)owner->x;
    effect->y = (u16)owner->y;
    effect->z = (u16)owner->z;
    effect->x += (rsin((u16)owner->heading & 0xFFF) * 0x140) >> 12;
    effect->z += (rcos((u16)owner->heading & 0xFFF) * 0x140) >> 12;
    effect->y -= 0x10;
    for (i = 0; i < 4; i++) {
        if (slot[i].flags & 1) {
            Effect15_front_small_sprite_queue(effect, (u16)owner->heading & 0xFFF, slot[i].frame);
            slot[i].frame++;
            if (slot[i].frame >= 9) {
                slot[i].frame = 0;
            }
        } else if (i < (u32)(effect->age >> 1)) {
            slot[i].flags |= 1;
        }
    }
}

/* Queues one camera-facing sprite of the trail, "frame" steps of 30 units from the effect along the
 * heading; each step adds 4 to y and takes 4 off the size word. */
void Effect15_front_small_sprite_queue(void *arg, s32 angle, s8 frame) {
    u8 *effect = arg;
    s16 end[4];
    s32 *prim;
    s32 reach;

    reach = rsin((s16)angle) * 30;
    end[0] = ((EFFECT15_WORK *)effect)->x + ((reach * frame) >> 12);
    reach = rcos((s16)angle) * 30;
    end[2] = ((EFFECT15_WORK *)effect)->z + ((reach * frame) >> 12);
    end[1] = ((EFFECT15_WORK *)effect)->y + frame * 4;
    prim = Sprite_queue_alloc();
    prim[1] = 0x2EF0A0A0;
    prim[3] = 0x3D484080;
    prim[5] = 0x000E409F;
    prim[7] = 0x5F80;
    prim[9] = 0x5F9F;
    prim[6] = 0x40 - frame * 4;
    prim[8] = 0;
    prim[2] = *(s32 *)&end[0];
    prim[4] = *(s32 *)&end[2];
}

/* Entry: runs the mode routine. */
void Effect19_main(EFFECT_WORK *obj) {
    Effect19_mode_tbl[obj->mode](obj);
}

extern u8 Effect19_u_tbl;
extern u8 Effect19_v_tbl;
extern u8 Effect19_frame_time_tbl;
extern u8 Effect19_size_tbl;

/* Sets up a six-frame sprite: texture corner, size and frame time from tables, sound 0x9B if byte 0xC
 * is set. The low byte of its y is kept at 0xD so that play can raise it by half of each new size. */
void Effect19_init(EFFECT19_WORK *effect) {
    effect->flags |= 2;
    /* 0x14 sprite_texture, 0x18 sprite_color, 0x24 sprite_size; offsets stay: member stores change the code. */
    M2C_FIELD(effect, s32 *, 0x14) = 0x3DC8000A;
    M2C_FIELD(effect, s32 *, 0x18) = 0x2E808080;
    effect->sprite_u = Effect19_u_tbl;
    effect->sprite_v = Effect19_v_tbl;
    M2C_FIELD(effect, s16 *, 0x24) = Effect19_size_tbl;
    effect->frame_timer = Effect19_frame_time_tbl;
    effect->step = 0;
    effect->act = 0;
    effect->mode++;
    if (effect->play_sound != 0) {
        Sound_call2(0x9B, (u8 *)effect + 0x1C);
    }
    effect->base_y = effect->y;
}

/* Takes the next frame when the frame time runs out and frees the effect after the sixth. The size
 * grows with the frame and y moves up by half of it, computed from the y byte saved at 0xD. */
void Effect19_play(EFFECT19_WORK *effect)
{
    s32 unused[2];
    u8 frame;

    effect->act++;
    if (--effect->frame_timer == 0) {
        frame = ++effect->step;
        if (frame >= 6) {
            Effect_free(effect);
        } else {
            effect->frame_timer = ((u8 *)&Effect19_frame_time_tbl)[frame];
            effect->sprite_u = ((u8 *)&Effect19_u_tbl)[frame * 2];
            effect->sprite_v = ((u8 *)&Effect19_v_tbl)[frame * 2];
            effect->sprite_size = ((u8 *)&Effect19_size_tbl)[effect->act];
            effect->y = (s8)((u8 *)effect)[0xD] - (((u8 *)&Effect19_size_tbl)[effect->act] >> 1);
        }
    }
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
void Eve_work09_main(EVE_OBJ_WORK *obj) {
    Eve_work09_mode_tbl[obj->mode](obj);
}

extern u8 Player_invincible;
extern u8 *Eve_work09_boat;
extern u8 Camera_zoom_step;
void Sound_call(s32, s32, s32);
void Eve_work09_boat_spawn(EVE_OBJ_WORK *actor);
void Sce_flag_on();
void Hud_stage_gauge_on();
void Eve_work09_big_actor_spawn();

#include "stage_vec_80116728.h"

/* Sets up the controller of the boat battle. It removes itself if story flag 0x1D is set or the story
 * phase is not 5, and waits while a scene runs. Variant 0 is the start, 1 the part after flag 0x1B, 2 a
 * later entry once flag 0x1C is set. Sets the stage life, here the boat's, to its maximum (variant 1
 * keeps what is left) and turns the stage gauge on. Spawns the boat (and the big actor for variants 1
 * and 2), puts the player on it and starts action 0, 2 or 4. */
void Eve_work09_init(EVE_WORK09_OBJ_WORK *work) {
    PLAYER_WORK *player;

    if (Sce_flag_test(0x1D) != 0 || Game_story_phase != 5) {
        work->mode = 2;
        return;
    }
    if (Scene_work[0] != 0) {
        return;
    }
    Game_stage_vars = 0;
    Game_stage_life_max = Shot_param_tbl[0x12][8] << 4;
    work->enable |= 0x20;
    if (Sce_flag_test(0x1B) == 0) {
        Game_stage_life = Game_stage_life_max;
        work->variant = 0;
    } else {
        if (Sce_flag_test(0x1C) == 0) {
            work->variant = 1;
            Sce_flag_on(0x1C);
            Screen_fade_start(2);
        } else {
            work->variant = 2;
            Game_stage_life = Game_stage_life_max;
        }
        Sound_call(0x10, 0, 0);
    }
    Sound_call(0x100, 0, 0);
    Hud_stage_gauge_on(0, 0, Shot_param_tbl[0x12][0xA]);
    Eve_work09_boat_spawn(work);
    if (work->variant != 0) {
        Eve_work09_big_actor_spawn(work);
    }
    player = (u8 *)&Player_work;
    player->flags |= 3;
    *(s8 *)&Player_invincible = -1;
    if (work->variant == 0) {
        *(s16 *)&Player_pos = 0x3200;
        Player_pos_y = -0x262;
        Player_pos_z = 0x400;
        Player_heading = 0x400;
    } else {
        *(s16 *)&Player_pos = 0xA00;
        Player_pos_y = -0x262;
        Player_pos_z = -0x2000;
        Player_heading = 0x600;
    }
    player->roll = 0;
    player->pitch = 0;
    player->x_fixed = player->x << 16;
    player->y_fixed = player->y << 16;
    player->z_fixed = player->z << 16;
    *(Short80116728 *)&player->prev_x = *(Short80116728 *)&player->x;
    *(Long80116728 *)&player->prev_x_fixed = *(Long80116728 *)&player->x_fixed;
    *(Short80116728 *)&player->prev_pitch = *(Short80116728 *)&player->pitch;
    player->ridden = 1;
    player->airborne = 0;
    player->carrier = Eve_work09_boat;
    *(s32 *)&work->timer = 0;
    Camera_zoom_step = 1;
    Game_pl_control_mode = 1;
    work->mode = 1;
    work->line_index = 0;
    switch (work->variant) {
    case 0:
        work->act = 0;
        break;
    case 1:
        work->act = 2;
        break;
    case 2:
        work->act = 4;
        break;
    }
    work->step = 0;
    work->sound_step = 0;
}

/* Runs the routine for the action byte. */
void Eve_work09_play(EVE_OBJ_WORK *obj) {
    Eve_work09_act_tbl[obj->act](obj);
}

/* Closes the event work. */
void Eve_work09_free(EVE_WORK *work) {
    Close_EVE_WORK(work);
}

RODATA_FILE(03);
/* The object that walks through the phases of this scene. */
typedef struct {
    u8 pad0[9];
    u8 step;
    u8 phase;
    u8 padB;
    u8 shown;
    u8 padD[0xF];
    u32 timer;
} WaveActor_80116A88;

/* An object spawned by the scene. */
typedef struct {
    s8 active;
    u8 pad1;
    u8 kind;
    u8 pad3[0xC];
    u8 leave;
} WaveEnemy_80116A88;

/* First part of the battle, one wave after another. Each wave starts when the player passes the next
 * boundary line (byte 0xC counts them), spawns actors of kinds 0x2C and 0x32 and often opens a
 * warning message. After the last line it goes to action 1. Action 5 follows if the boat's life is 0. */
void Eve_work09_act_waves(WaveActor_80116A88 *work) {
    extern u16 Eve_work09_kind2C_pos_tbl[][4];
    extern u16 Eve_work09_kind32_pos_tbl[][4];
    extern WaveEnemy_80116A88 *Eve_work09_kind32_actors[];
    s32 Pl_arm_busy_check();
    void Moji_task_kill(s32);
    s32 Eve_work09_player_line_check(u8 *, s32);
    void Eve_work09_actor_spawn(void *parent, s32 kind, s32 index, u16 *pos);
    void Eve_work09_game_over_try(EVE_OBJ_WORK *arg0);
    s32 crossed;
    s32 i;
    u8 *player = (u8 *)&Player_work;

    crossed = Eve_work09_player_line_check((u8 *)work, 0);
    switch (work->phase) {
    case 0:
        if (work->timer < 0x14) {
            work->timer++;
        } else {
            MojiTaskExec2(4, 1);
            work->timer = 0;
            work->phase++;
        }
        break;
    case 1:
        if (crossed) {
            Eve_work09_actor_spawn(work, 0x2C, 0, Eve_work09_kind2C_pos_tbl[0]);
            work->shown++;
            work->timer = 0;
            if (*(s32 *)Moji_flag & 0x800000) {
                Moji_task_kill(4);
                Cd_xa_control(0, 1, 0);
            }
            MojiTaskExec2(4, 0);
            work->phase++;
        }
        break;
    case 2:
        if (crossed && !(*(s32 *)Moji_flag & 0x800000)) {
            work->timer = 0;
            player[0xBD] |= 0x40;
            work->phase++;
        }
        break;
    case 3:
        if (Pl_arm_busy_check(player) == 0) {
            Sound_call(0x101, 0, 0);
            MojiTaskExec2(0, 0x18);
            work->shown++;
            work->timer = 0;
            work->phase++;
        }
        break;
    case 4:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            player[0xBD] &= 0xBF;
            Sound_call(0x100, 0, 0);
            Sound_call(0xE, 0, 0);
            work->phase++;
        }
        break;
    case 5:
        if (crossed) {
            for (i = 1; i < 4; i++) {
                Eve_work09_actor_spawn(work, 0x2C, i, Eve_work09_kind2C_pos_tbl[i]);
            }
            work->shown++;
            work->phase++;
        }
        break;
    case 6:
        if (crossed) {
            for (i = 4; i < 7; i++) {
                Eve_work09_actor_spawn(work, 0x2C, i, Eve_work09_kind2C_pos_tbl[i]);
            }
            for (i = 0; i < 4; i++) {
                Eve_work09_actor_spawn(work, 0x32, i, Eve_work09_kind32_pos_tbl[i]);
            }
            MojiTaskExec2(4, 0x19);
            work->shown++;
            work->phase++;
        }
        break;
    case 7:
        if (crossed) {
            for (i = 0; i < 4; i++) {
                if (Eve_work09_kind32_actors[i]->active != 0 && Eve_work09_kind32_actors[i]->kind == 0x32) {
                    Actor_free((s32)Eve_work09_kind32_actors[i]);
                }
            }
            for (i = 7; i < 10; i++) {
                Eve_work09_actor_spawn(work, 0x2C, i, Eve_work09_kind2C_pos_tbl[i]);
            }
            MojiTaskExec2(4, 0x1A);
            work->shown++;
            work->timer = 0;
            work->phase++;
        }
        break;
    case 8:
        if (work->timer < 0x258) {
            work->timer++;
        } else if (work->timer == 0x258 && Player_pos_z > 0) {
            MojiTaskExec2(4, 0xB);
            work->timer++;
        }
        if (crossed) {
            for (i = 4; i < 8; i++) {
                Eve_work09_actor_spawn(work, 0x32, i, Eve_work09_kind32_pos_tbl[i]);
            }
            MojiTaskExec2(4, 0x1B);
            work->shown++;
            work->timer = 0;
            work->phase++;
        }
        break;
    case 9:
        if (crossed) {
            for (i = 10; i < 13; i++) {
                Eve_work09_actor_spawn(work, 0x2C, i, Eve_work09_kind2C_pos_tbl[i]);
            }
            MojiTaskExec2(4, 0x1A);
            work->shown++;
            work->timer = 0;
            work->phase++;
        }
        break;
    case 10:
        if (crossed) {
            for (i = 13; i < 17; i++) {
                Eve_work09_actor_spawn(work, 0x2C, i, Eve_work09_kind2C_pos_tbl[i]);
            }
            MojiTaskExec2(4, 0x19);
            work->shown++;
            work->timer = 0;
            work->phase++;
        }
        break;
    case 11:
        if (work->timer < 0x352) {
            work->timer++;
        } else if (work->timer == 0x352) {
            if (Game_stage_life_max / 2 < Game_stage_life) {
                MojiTaskExec2(4, 0xC);
            }
            work->timer++;
        }
        if (crossed) {
            for (i = 17; i < 20; i++) {
                Eve_work09_actor_spawn(work, 0x2C, i, Eve_work09_kind2C_pos_tbl[i]);
            }
            MojiTaskExec2(4, 0x1A);
            work->shown++;
            work->timer = 0;
            work->phase++;
        }
        break;
    case 12:
        if (crossed) {
            for (i = 20; i < 24; i++) {
                Eve_work09_actor_spawn(work, 0x2C, i, Eve_work09_kind2C_pos_tbl[i]);
            }
            work->shown++;
            work->timer = 0;
            work->phase++;
        }
        break;
    case 13:
        if (crossed) {
            Eve_work09_actor_spawn(work, 0x2C, 0x18, Eve_work09_kind2C_pos_tbl[0x18]);
            work->shown++;
            work->timer = 0;
            work->phase++;
        }
        break;
    case 14:
        if (crossed) {
            Eve_work09_actor_spawn(work, 0x2C, 0x19, Eve_work09_kind2C_pos_tbl[0x19]);
            for (i = 4; i < 8; i++) {
                if (Eve_work09_kind32_actors[i]->active != 0 && Eve_work09_kind32_actors[i]->kind == 0x32) {
                    Eve_work09_kind32_actors[i]->leave = 1;
                }
            }
            work->shown++;
            work->timer = 0;
            work->phase++;
        }
        break;
    case 15:
        if (crossed) {
            work->timer = 0;
            work->step = 1;
            work->phase = 0;
            work->shown++;
        }
        break;
    }
    Eve_work09_game_over_try(work);
}

/* End of the first part: stops damage to the boat, shows message 2, fades out, puts the player in
 * scripted mode, sets story flag 0x1B and removes the controller. With no life left, goes to action 5. */
void Eve_work09_act_waves_end(void *arg) {
    typedef struct {
        u8 pad0[0x8];
        u8 routine, step, phase;
        u8 padB[0x1C - 0xB];
        s32 timer;
    } Actor_801170A8;
    typedef struct {
        u8 flags;
        u8 pad1[0x8 - 0x1];
        u8 mode, step;
        u8 padA[0x44 - 0xA];
        s16 forward, rise, side;
        u8 pad4A[0x76 - 0x4A];
        u8 x76;
        u8 pad77[0xBD - 0x77];
        u8 hold;
        u8 padBE[0x449 - 0xBE];
        u8 x449;
    } Player_801170A8;
    extern u8 Sound_fade_bits;
    void Sound_fade_request(s32);
    s32 Stage_damage_stop_try(void);
    void Hud_stage_gauge_off();
    Actor_801170A8 *work = arg;
    Player_801170A8 *player = (Player_801170A8 *)&Player_work;

    switch (work->phase) {
    case 0:
        if (Stage_damage_stop_try()) {
            player->hold |= 0x40;
            MojiTaskExec2(0, 2);
            work->timer = 0;
            work->phase++;
        } else {
            work->step = 5;
            work->phase = 0;
        }
        break;
    case 1:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            Sound_call(0x101, 0, 0);
            work->phase++;
        }
        break;
    case 2:
        Sound_fade_request(0x10);
        Screen_fade_start(0xA);
        work->phase++;
        break;
    case 3:
        if (Screen_fade_state == 0 && Sound_fade_bits == 0) {
            Hud_stage_gauge_off();
            work->phase++;
        }
        break;
    case 4:
        if (Pl_control_take_try((struct PL_WORK2 *)player)) {
            player->mode = 3;
            player->step = 0;
            work->phase++;
        }
        break;
    case 5:
        player->x76 = 0;
        player->x449 = 0;
        player->forward = 0;
        player->rise = 0;
        player->side = 0;
        player->flags &= 0xFC;
        Sce_flag_on(0x1B);
        work->routine = 2;
        work->step = 0;
        work->phase = 0;
        break;
    }
}

extern u8 Player_status_flag;
s32 Eve_work09_player_line_check(u8 *, s32);
void Eve_work09_game_over_try(EVE_OBJ_WORK *arg0);

/* Opens the second part: message 3 after 360 frames, then, once the player passes the line for this
 * wave, takes the player's pad and goes to action 3. Action 5 follows if the boat's life is 0. */
void Eve_work09_act_part2_start(EVE_WORK09_OBJ_WORK *work) {
    switch (work->step) {
    case 0:
        if (work->timer < 0x168) {
            work->timer += 1;
        } else {
            MojiTaskExec2(4, 3);
            work->timer = 0;
            work->step++;
        }
        break;
    case 1:
        if (Eve_work09_player_line_check(work, 1) != 0) {
            u8 *flags = &Player_status_flag;

            *flags |= 0x40;
            work->timer = 0;
            work->act = 3;
            work->step = 0;
            work->line_index++;
        }
        break;
    }
    if (work->step < 2) {
        Eve_work09_game_over_try(work);
    }
}

typedef struct {
    u8 pad00[8];
    u8 state;
    u8 step;
    u8 phase;
    u8 pad0B[0x11];
    s32 timer;
} Scene_80117300;

typedef struct {
    u8 flags;
    u8 pad01[7];
    u8 state;
    u8 step;
    u8 pad0A[0x3A];
    s16 speedX;
    s16 speedY;
    s16 speedZ;
    u8 pad4A[0x2C];
    u8 locked;
    u8 pad77[0x46];
    u8 modes;
    u8 padBE[0x38B];
    u8 carried;
} Player_80117300;

/* Asks "Fight, or retreat?" (message 4). Story flag 0x604 after the answer means retreat: fade out,
 * set flag 0x1F and remove the controller. Otherwise damage is on again and action 4 starts. With no
 * boat life left at the start, goes to action 5. */
void Eve_work09_act_retreat_ask(void *arg) {
    extern u8 Sound_fade_bits;
    void Sound_fade_request(s32);
    void Moji_task_kill(s32);
    s32 Stage_damage_stop_try(void);
    s32 Pl_arm_busy_check();
    void Hud_stage_gauge_off();
    Scene_80117300 *work = arg;
    Player_80117300 *player = (Player_80117300 *)&Player_work;

    switch (work->phase) {
    case 0:
        if (Stage_damage_stop_try()) {
            player->modes |= 0x40;
            work->phase++;
        } else {
            work->step = 5;
            work->phase = 0;
        }
        break;
    case 1:
        if (((s32 (*)(void *))Pl_arm_busy_check)(player) == 0) {
            Obj_work_flag_change(0x7F, 1);
            if (*(s32 *)Moji_flag & 0x8000000) {
                Moji_task_kill(0);
                Cd_xa_control(0, 1, 0);
            }
            MojiTaskExec2(0, 4);
            Sound_call(0x101, 0, 0);
            work->timer = 0;
            work->phase++;
        }
        break;
    case 2:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            Obj_work_flag_change(0x7F, 2);
            if (Sce_flag_test(0x604)) {
                MojiTaskExec2(4, 5);
                work->phase = 4;
            } else {
                MojiTaskExec2(4, 6);
                Sound_call(0x100, 0, 0);
                work->phase = 3;
            }
        }
        break;
    case 3:
        Game_stage_vars = 0;
        player->modes &= 0xBF;
        work->step = 4;
        work->phase = 0;
        break;
    case 4:
        if (!(*(s32 *)Moji_flag & 0x800000)) {
            Sound_fade_request(0x10);
            Screen_fade_start(10);
            work->phase++;
        }
        break;
    case 5:
        if (Screen_fade_state == 0 && Sound_fade_bits == 0) {
            Hud_stage_gauge_off();
            work->phase++;
        }
        break;
    case 6:
        if (((s32 (*)(void *))Pl_control_take_try)(player)) {
            player->state = 3;
            player->step = 0;
            work->phase++;
        }
        break;
    case 7:
        player->locked = 0;
        player->carried = 0;
        player->speedX = 0;
        player->speedY = 0;
        player->speedZ = 0;
        player->flags &= 0xFC;
        ((void (*)(s32))Sce_flag_on)(0x1F);
        work->state = 2;
        work->step = 0;
        work->phase = 0;
        break;
    }
}

/* The fight with the big actor, run once the area is 3: two messages at two boundary lines, a life bar
 * for the big actor, then a wait until its life (0x6E) is 0. If any stage life (the boat's) is left:
 * message, fade out, stage gauge off, remove the big actor, set story flag 0x1D and remove the
 * controller. Action 5 follows if the stage life is 0. */
void Eve_work09_act_big_actor(EVE_WORK09_OBJ_WORK *arg) {
    extern u8 Sound_fade_bits;
    extern u8 *Eve_work09_big_actor;
    void Sound_fade_request(s32);
    void Moji_task_kill(s32);
    void Hud_bar_color_alloc();
    void Hud_bar_free();
    void Hud_stage_gauge_off();
    s32 Stage_damage_stop_try(void);
    void Eve_work09_sound_change_run(EVE_WORK09_OBJ_WORK *work);
    EVE_WORK09_OBJ_WORK *work = arg;
    u8 *player = (u8 *)&Player_work;

    switch (work->step) {
    case 0:
        if (Game_area_no == 3) {
            work->line_index = 0;
            work->step++;
        }
        break;
    case 1:
        if (Eve_work09_player_line_check(work, 2)) {
            MojiTaskExec2(4, 7);
            work->line_index++;
            work->step++;
        }
        break;
    case 2:
        if (Eve_work09_player_line_check(work, 2)) {
            if (*(s32 *)Moji_flag & 0x800000) {
                Moji_task_kill(4);
                Cd_xa_control(0, 1, 0);
            }
            MojiTaskExec2(4, 9);
            Hud_bar_color_alloc(Eve_work09_big_actor, 0, 0, 0x50, 0x2C400040);
            Eve_work09_big_actor[0xE] = 1;
            work->timer = 0;
            work->sound_step = 0;
            work->line_index++;
            work->step++;
        }
        break;
    case 3:
        Eve_work09_sound_change_run(work);
        if (((OBJ_WORK *)Eve_work09_big_actor)->life <= 0) {
            if (Stage_damage_stop_try()) {
                if (*(s32 *)Moji_flag & 0x800000) {
                    Moji_task_kill(4);
                    Cd_xa_control(0, 1, 0);
                }
                work->sound_step = 0;
                work->step++;
            } else {
                work->act = 5;
                work->step = 0;
            }
        }
        break;
    case 4:
        if (Pl_control_take_try((struct PL_WORK2 *)player)) {
            MojiTaskExec2(0, 0x1F);
            work->step++;
        }
        break;
    case 5:
        if (!(*(s32 *)Moji_flag & 0x08000000)) {
            Sound_fade_request(0x10);
            Sound_call(0x101, 0, 0);
            Screen_fade_start(10);
            work->step++;
        }
        break;
    case 6:
        if (Screen_fade_state == 0 && Sound_fade_bits == 0) {
            Eve_work09_big_actor[8] = 2;
            Hud_stage_gauge_off();
            Hud_bar_free(Eve_work09_big_actor);
            work->step++;
        }
        break;
    case 7:
        if (Pl_control_take_try((struct PL_WORK2 *)player)) {
            player[8] = 3;
            player[9] = 0;
            work->step++;
        }
        break;
    case 8:
        Sce_flag_on(0x1D);
        work->mode = 2;
        work->act = 0;
        work->step = 0;
        break;
    }
    if (work->step < 4) {
        Eve_work09_game_over_try(work);
    }
}

extern u8 Player_fire_enable;
extern u8 Game_routine_step;
void Pl00_shot_enable_off(void *);
void Sound_fade_request(s32);
void Moji_task_kill(s32);

/* The boat's life ran out: stops the player's shooting, shows message 0x12, then sets the game to
 * routine 0xA (game over) and removes the controller. */
void Eve_work09_act_game_over(EVE_OBJ_WORK *work) {
    switch (work->step) {
    case 0:
        Pl00_shot_enable_off(&Player_work);
        Player_invincible = 1;
        Player_fire_enable = 0;
        Sound_fade_request(0x10);
        if (*(s32 *)Moji_flag & 0x08000000) {
            Moji_task_kill(0);
            Cd_xa_control(0, 1, 0);
        }
        MojiTaskExec2(0, 0x12);
        work->step++;
        break;
    case 1:
        if (!(*(s32 *)Moji_flag & 0x08000000)) {
            Sound_call(0x101, 0, 0);
            Game_work = 0xA;
            Game_routine_step = 0;
            work->mode = 2;
            work->act = 0;
            work->step = 0;
        }
        break;
    }
}

#include "stage_w11_vec117.h"

/* Spawns the boat (shot kind 0x12) at the start point of the controller's variant, kept across area
 * changes, and remembers it in Eve_work09_boat. */
void Eve_work09_boat_spawn(EVE_OBJ_WORK *work) {
    SHOT_WORK *boat = Shot_alloc();

    if (boat != 0) {
        boat->flags = 1;
        boat->kind = 0x12;
        if (work->variant == 0) {
            boat->x = 0x3200;
            boat->variant = 1;
            boat->z = 0x400;
            boat->heading = 0x400;
        } else {
            boat->variant = 2;
            boat->x = 0xA00;
            boat->z = -0x2000;
            boat->heading = 0x600;
            boat->enable |= 0x20;
        }
        boat->y = -1;
        boat->roll = 0;
        boat->pitch = 0;
        boat->speed_x = 0;
        boat->speed_y = 0;
        boat->speed_z = 0;
        boat->x_fixed = boat->x << 16;
        boat->y_fixed = boat->y << 16;
        boat->z_fixed = boat->z << 16;
        *(Vec16_80117938 *)&boat->prev_x = *(Vec16_80117938 *)&boat->x;
        *(Vec32_80117938 *)&boat->prev_x_fixed = *(Vec32_80117938 *)&boat->x_fixed;
        *(Vec16_80117938 *)&boat->prev_pitch = *(Vec16_80117938 *)&boat->pitch;
        Eve_work09_boat = boat;
    }
}

#include "stage_spawn_117a74.h"
u8 *Big_actor_alloc(void);
extern u8 *Eve_work09_big_actor;

/* Spawns the big actor of kind 0xC that the last part is fought against, gives it the boat's id in
 * byte 0xC and remembers it in Eve_work09_big_actor. */
void Eve_work09_big_actor_spawn() {
    Spawn117A74 *big = (Spawn117A74 *)Big_actor_alloc();

    if (big != NULL) {
        big->kind = 0xC;
        big->x = -0x200;
        big->flags = 1;
        big->fx = big->x << 16;
        big->state = 1;
        big->y = -1;
        big->z = -0x1600;
        big->fy = big->y << 16;
        big->fz = big->z << 16;
        big->angle = 0xC00;
        big->variant = 0;
        big->xC = Eve_work09_boat[1];
        big->xF = 1;
        Eve_work09_big_actor = (u8 *)big;
    }
}

#include "stage_area_edge.h"
/* True when the player has passed boundary line number byte 0xC of the list picked by "table" (0, 1,
 * else the third). The line's "axis" picks a test on z alone or on x above or below the line, and
 * "side" 3 or 5 adds a test for z above or below it. An axis of 0xFF is never passed. */
s32 Eve_work09_player_line_check(u8 *work, s32 table) {
    extern AreaEdge_80117B14 Eve_work09_first_line_tbl[];
    extern AreaEdge_80117B14 Eve_work09_second_line_tbl[];
    extern AreaEdge_80117B14 Eve_work09_third_line_tbl[];
    s32 past = 0;
    AreaEdge_80117B14 *edge;
    s16 *pos;

    switch (table) {
    case 0:
        edge = &Eve_work09_first_line_tbl[(s8)work[0xC]];
        break;
    case 1:
        edge = &Eve_work09_second_line_tbl[(s8)work[0xC]];
        break;
    default:
        edge = &Eve_work09_third_line_tbl[(s8)work[0xC]];
        break;
    }
    if (edge->axis == 0xFF) {
        return 0;
    }
    pos = (s16 *)&Player_pos;
    if (edge->axis == 1) {
        if (edge->side == 3) {
            if (Player_pos_z > edge->z) {
                past = 1;
            }
        } else {
            if (Player_pos_z < edge->z) {
                past = 1;
            }
        }
    } else {
        if (edge->axis == 0) {
          if (pos[0] > edge->x) {
            if (edge->side == 3) {
                if (Player_pos_z > edge->z) {
                    past = 1;
                }
            } else if (edge->side == 5) {
                if (Player_pos_z < edge->z) {
                    past = 1;
                }
            } else {
                past = 1;
            }
          }
        } else {
          if (pos[0] < edge->x) {
            if (edge->side == 3) {
                if (Player_pos_z > edge->z) {
                    past = 1;
                }
            } else if (edge->side == 5) {
                if (Player_pos_z < edge->z) {
                    past = 1;
                }
            } else {
                past = 1;
            }
          }
        }
    }
    return past;
}

/* Spawns one actor of the battle at pos (x, y, z, heading): kind 0x2C with variant and settings from
 * row "index" of one table, or else kind 0x32 routine 2 from another. Keeps the pointer by index and
 * stores the controller at actor + 0x308. */
void Eve_work09_actor_spawn(void *parent, s32 kind, s32 index, u16 *pos) {
    typedef struct { s32 type; u8 b4, b5, b6, b7; } Big_80117C50;
    typedef struct { u8 a, b, c, pad; } Small_80117C50;
    typedef struct { u8 pad0[0x14]; s16 x, y, z, pad1A; s32 fx, fy, fz; u8 pad28[0x2C]; s16 h54, angle, h58; } Obj_80117C50;
    extern Big_80117C50 Eve_work09_kind2C_set_tbl[];
    extern Small_80117C50 Eve_work09_kind32_set_tbl[];
    extern u8 *Eve_work09_kind2C_actors[];
    extern u8 *Eve_work09_kind32_actors[];
    ACTOR2C_WORK *obj = ((u8 *(*)(void))Actor_alloc)();

    if (obj != NULL) {
        Obj_80117C50 *o = (Obj_80117C50 *)obj;
        obj->flags = 1;
        o->x = pos[0];
        o->y = pos[1];
        o->z = pos[2];
        o->fx = o->x << 16;
        o->fy = o->y << 16;
        o->fz = o->z << 16;
        o->h58 = 0;
        o->h54 = 0;
        o->angle = pos[3];
        if (kind == 0x2C) {
            Big_80117C50 *entry;
            Eve_work09_kind2C_actors[index] = obj;
            obj->kind = 0x2C;
            entry = &Eve_work09_kind2C_set_tbl[index];
            obj->x4 = 0;
            obj->variant = entry->type;
            obj->xC = entry->b4;
            obj->xD = entry->b5;
            obj->xE = entry->b6;
            obj->xF = entry->b7;
        } else {
            Eve_work09_kind32_actors[index] = obj;
            obj->kind = 0x32;
            obj->variant = 0;
            obj->x4 = 2;
            obj->xC = Eve_work09_kind32_set_tbl[index].a;
            obj->xD = Eve_work09_kind32_set_tbl[index].b;
            obj->xE = Eve_work09_kind32_set_tbl[index].c;
        }
        obj->controller = parent;
    }
}

extern s16 Game_stage_life;

/* Sends the controller to action 5 when the stage life (Game_stage_life, here the boat's) is 0. */
void Eve_work09_game_over_try(EVE_OBJ_WORK *work) {
    if (Game_stage_life == 0) {
        work->act = 5;
        work->step = 0;
    }
}

extern u16 Game_stage_vars;

/* If any stage life (Game_stage_life) is left, sets Game_stage_vars so that no more damage is taken from
 * it and returns 1; otherwise returns 0. */
s32 Stage_damage_stop_try(void) {
    if (Game_stage_life > 0) {
        Game_stage_vars = 0xFFFF;
        return 1;
    }
    return 0;
}

/* Step counter at byte 0xB: after 60 frames fades the current sound out and, when the fade is done,
 * starts sound 0x2A. */
void Eve_work09_sound_change_run(EVE_WORK09_OBJ_WORK *work) {
    extern u8 Sound_fade_bits;

    switch (work->sound_step) {
    case 0:
        if (work->timer < 0x3C) {
            (work->timer)++;
            break;
        }
        Sound_fade_request(0x10);
        work->timer = 0;
        work->sound_step++;
        break;
    case 1:
        if (Sound_fade_bits == 0) {
            Sound_call(0x2A, 0, 0);
            work->sound_step++;
        }
        break;
    case 2:
        break;
    }
}

/* Entry: runs the mode routine. */
void Eve_work0C_main(EVE_OBJ_WORK *obj) {
    Eve_work0C_mode_tbl[obj->mode](obj);
}

/* Zeroes byte 9 and the four scroll counters (0xA to 0xD) and goes to mode 1. */
void Eve_work0C_init(EVE_OBJ_WORK *work) {
    work->act = 0;
    work->step = 0;
    work->xB = 0;
    work->xC = 0;
    work->xD = 0;
    work->mode++;
}

#include "stage_texture_scroll.h"

/* Scroll one wrapping texture column by moving video memory in two pieces. */
#define SCROLL_80117F30(X, Y, W, H, FROM) \
    prim = (*(ScrollMovePrim **)0x1F800070)++; \
    rect.x = X; \
    rect.y = Y + scroll; \
    rect.w = W; \
    rect.h = H - scroll; \
    func_8007C8A8(prim, &rect, X, FROM); \
    SCROLL_ADD_PRIM(Draw_buf_now + 0x88, prim); \
    if (scroll != 0) { \
        prim = (*(ScrollMovePrim **)0x1F800070)++; \
        rect.y = Y; \
        rect.h = scroll; \
        func_8007C8A8(prim, &rect, X, Y - scroll); \
        SCROLL_ADD_PRIM(Draw_buf_now + 0x88, prim); \
    }

/* Scrolls two wrapping textures, each with a half-size copy, one step towards higher v per frame by
 * copying each from a second place in video memory in two pieces. Bytes 0xA to 0xD count the rows. */
void Eve_work0C_play(EVE_OBJ_WORK *work) {
    s32 func_8007C8A8();
    ScrollRect rect;
    ScrollMovePrim *prim;
    s32 scroll;

    scroll = work->step;
    SCROLL_80117F30(0x2D0, 0x140, 0x10, 0x40, 0x100)
    if (scroll == 0) {
        work->step = 0x3E;
    } else {
        work->step -= 2;
    }
    scroll = work->xB;
    SCROLL_80117F30(0x2C8, 0x120, 8, 0x20, 0x100)
    if (scroll == 0) {
        work->xB = 0x1F;
    } else {
        work->xB -= 1;
    }
    scroll = (s8)work->xC;
    SCROLL_80117F30(0x370, 0x140, 0x10, 0x40, 0x100)
    if (scroll == 0) {
        work->xC = 0x3E;
    } else {
        work->xC -= 2;
    }
    scroll = (s8)work->xD;
    SCROLL_80117F30(0x368, 0x160, 8, 0x20, 0x140)
    if (scroll == 0) {
        work->xD = 0x1F;
    } else {
        work->xD -= 1;
    }
}
#undef SCROLL_80117F30

/* Does nothing. */
void Small_obj15_v0_act0(EVE_WORK *work) {
}

typedef struct SWEEP_WORK {
    u8  pad0[0x9];
    u8  x9;                      /* 0x009 routine */
    u8  padA[0xC - 0xA];
    s16 xC;                      /* 0x00C */
    u8  padE[0x22 - 0xE];
    u8  x22;                     /* 0x022 */
    u8  pad23[0x38 - 0x23];
    s16 x38;                     /* 0x038 */
    s16 x3A;                     /* 0x03A */
} SWEEP_WORK;
#include "types.h"
/* Action 1 of small object 0x15 variant 0: X up 2 and Y down 1 a frame; next action when Y reaches
   -0x64. */
void Small_obj15_v0_act_out(SMALL_OBJ_WORK *object) {
    object->x += 2;
    object->y -= 1;
    if (object->y == -0x64) {
        object->act++;
    }
}

/* Does nothing. */
void Small_obj15_v0_act2(EVE_WORK *work) {
}

/* Action 3 of small object 0x15 variant 0: the way back, until Y is 0 again; then action 0. */
void Small_obj15_v0_act_back(SMALL_OBJ_WORK *object) {
    object->x -= 2;
    if (++object->y == 0) {
        object->act = 0;
    }
}

/* Runs the routine for the action byte. */
void Small_obj15_v0_run(SMALL_OBJ_WORK *obj) {
    Small_obj15_v0_act_tbl[obj->act](obj);
}

/* Does nothing. */
void Small_obj15_v1_act0(EVE_WORK *work) {
}

/* Action 1 of small object 0x15 variant 1: X down 2 and Y up 1 a frame; next action when Y reaches
   0x64. */
void Small_obj15_v1_act_out(SMALL_OBJ_WORK *object) {
    object->x -= 2;
    object->y += 1;
    if (object->y == 0x64) {
        object->act++;
    }
}

/* Does nothing. */
void Small_obj15_v1_act2(EVE_WORK *work) {
}

/* Action 3 of small object 0x15 variant 1: the way back, until X is 0 again; then action 0. */
void Small_obj15_v1_act_back(SMALL_OBJ_WORK *object) {
    object->x += 2;
    object->y -= 1;
    if (object->x == 0) {
        object->act = 0;
    }
}

/* Runs the routine for the action byte. */
void Small_obj15_v1_run(SMALL_OBJ_WORK *obj) {
    Small_obj15_v1_act_tbl[obj->act](obj);
}

/* Does nothing. */
void Small_obj15_v2_act0_none(EVE_WORK *work) {
}

/* Turns small object 0x15 by 0x11 a frame (the angle at 0xC). */
void Small_obj15_v2_spin(SMALL_OBJ_WORK *object) {
    (*(u16 *)&object->xC) += 0x11;
}

void Small_obj15_v2_act0_none(EVE_WORK *evp);
void Small_obj15_v2_spin(SMALL_OBJ_WORK *work);

/* Small object 0x15 variant 2: still while byte 9 is 0, turning otherwise. */
void Small_obj15_v2_main(SMALL_OBJ_WORK *object) {
    if (object->act == 0) {
        Small_obj15_v2_act0_none(object);
    } else {
        Small_obj15_v2_spin(object);
    }
}

void MulMatrix(void *, void *);
void func_8007BE08(s32, void *);
extern void (*Small_obj15_variant_tbl[])(u8 *);

#define W4M(p, n) (*(s32 *)((u8 *)(p) + (n)))
/* Frame of small object kind 0x15: sets the model up once, runs the variant's routine and rebuilds
   the matrix from the angle at 0xC. */
void Small_obj15_main(SMALL_OBJ_WORK *object) {
    s32 scale[4];
    s16 spare[4];
    s32 turn[8];
    s32 unused[16];

    if (object->mode == 0) {
        object->flags |= 4;
        Obj_model_set((s32)object, (s32)&object->variant);
        *(s16 *)&object->examine_box = 0;
        object->color = 0x808080;
        object->mode++;
    }
    Small_obj15_variant_tbl[object->variant](object);
    W4M(object, 0x18) = 0x1000;
    W4M(object, 0x1C) = 0;
    W4M(object, 0x20) = 0x1000;
    W4M(object, 0x24) = 0;
    W4M(object, 0x28) = 0x1000;
    W4M(object, 0x2C) = 0;
    W4M(object, 0x30) = 0;
    W4M(object, 0x34) = 0;
    scale[0] = scale[1] = scale[2] = 0x1000;
    ScaleMatrix(object->rotation, scale);
    turn[0] = 0x1000;
    turn[1] = 0;
    turn[2] = 0x1000;
    turn[3] = 0;
    turn[4] = 0x1000;
    turn[5] = 0;
    turn[6] = 0;
    turn[7] = 0;
    func_8007BE08(*(s16 *)&object->xC, turn);
    MulMatrix(object->rotation, turn);
}

/* Asks for a seamless change (state -1, no fades) to the given area of the stage now loaded. */
void Scene27_area_change_seamless(s32 area) {
    *(s8 *)&Area_change_state = -1;
    Area_change_area_no = area;
    Area_change_pos_from_list = 0;
    Area_change_fade_out = 0xFF;
    Area_change_fade_in = 0xFF;
    Area_change_stage_no = *(u8 *)&Game_stage_no;
}

typedef struct LATCH_WORK {
    u8  pad0[0xD];
    s8  xD;                      /* 0x00D pending-next-routine */
    u8  padE[0x168 - 0xE];
    u8  x168;
    u8  x169;
    u8  pad16A[0x448 - 0x16A];
    u8  x448;                    /* 0x448 requested action */
} LATCH_WORK;
/* Entry 0 of the stage's scripted player routines (picked by player byte 0xC; 0xD is the step):
   asks once for animation 0. */
void Sce_pl_script_stand(PLAYER_WORK *player) {
    if (*(s8 *)&player->script_step == 0) {
        /* Store first: writing xD++ first reuses the cached lb and emits a
         * spurious frame; store-first forces a genuine lbu reload of xD and the
         * scheduler sinks the store into its load-delay slot. See LESSONS. */
        player->script_anim = 0;
        player->script_step++;
    }
}

/* Entry 1 of the stage's scripted player routines: asks for animation 0xD and lowers the Z of the
   player's place by 5 a frame for 30 frames, then goes back to routine 0. */
void Sce_pl_script_z_dec(PLAYER_WORK *player) {
    s8 step;

    step = (s8)player->script_step;
    switch (step) {                              /* irregular */
    case 0:
        player->script_anim = 0xD;
        player->script_timer = 0U;
        player->script_step = (s8) ((u8) (s8)player->script_step + 1);
        return;
    case 1:
        player->script_timer++;
        player->saved_z_fixed += 0xFFFB0000;
        if ((s8) player->script_timer == 0x1E) {
            player->script_no = 0;
            player->script_step = 0;
        }
        return;
    }
}

/* Entry 2 of the stage's scripted player routines: asks for animation 0xC and then raises the Z of
   the player's place by 5 every frame, with no end of its own. */
void Sce_pl_script_z_inc(PLAYER_WORK *player) {
    s8 step;

    step = (s8)player->script_step;
    switch (step) {                              /* irregular */
    case 0:
        player->script_anim = 0xC;
        player->script_step = (s8) ((u8) (s8)player->script_step + 1);
        return;
    case 1:
        player->saved_z_fixed += 0x50000;
        return;
    }
}

/* Entry 3 of the stage's scripted player routines: asks once for animation 0x80 and sets the two
   face bytes (0x168, 0x169) to 0. */
void Sce_pl_script_face_reset(PLAYER_WORK *player) {
    if (*(s8 *)&player->script_step == 0) {
        player->script_anim = 0x80;
        player->face_a = 0;
        player->face_b = 0;
        player->script_step++;
    }
}

extern s32 (*Sce_pl_script_tbl[])();

/* Runs the scene's script for the player, picked by the player's byte 0xC,
   then rounds the scripted place and the position into their s16 copies. */
void Sce_pl_script_run(PLAYER_WORK *player) {
    Sce_pl_script_tbl[(s8)player->script_no]();
    Vec_fixed_to_short(&player->saved_x_fixed, &player->saved_x);
    Vec_fixed_to_short(&player->x_fixed, &player->x);
}

extern s32 Player_place_x_fixed;
extern s32 Player_place_y_fixed;
extern s32 Player_place_z_fixed;

/* Cue 0 of scene 0x27. First frame: seamless change to area 2 in stage 0x0B (area 0 elsewhere)
   and the player's place and heading for it. Frame 10: scripted player routine 1. */
void Scene27_cue_0_0(SCENE_WORK *scene) {
    PLAYER_WORK *player = (u8 *)&Player_work;

    if (scene->cue_time == 0) {
        if (Game_stage_no == 0xB) {
            Scene27_area_change_seamless(2);
            Player_place_x_fixed = 0xFE000000;
            Player_place_z_fixed = 0xFE000000;
            Player_place_y_fixed = 0xFEFF0000;
        } else {
            Scene27_area_change_seamless(0);
            Player_place_x_fixed = 0x0C000000;
            Player_place_z_fixed = 0x14000000;
            Player_place_y_fixed = 0xFFFF0000;
        }
        player->saved_heading = 0x800;
    }
    if (scene->cue_time == 0xA) {
        player->script_no = 1;
        player->script_step = 0;
    }
}

void Scene27_area_change_seamless(s32);

/* Cue 1 of scene 0x27. First frame: seamless change to area 6 in stage 0x0B (area 1 elsewhere) and
   shows the slot 0 object. Frame 5: an effect of kind 5; frames 0x72 to 0xAC: the slot 0 object in
   action 1. */
void Scene27_cue_0_1(SCENE_WORK *scene) {
    OBJ_WORK *object;
    EFFECT_WORK *effect;

    if (scene->cue_time == 0) {
        Scene27_area_change_seamless(Game_stage_no == 0xB ? 6 : 1);
        object = scene->actors[0];
        object->flags |= 2;
    }
    if (scene->cue_time == 5) {
        effect = Effect_alloc();
        if (effect != 0) {
            effect->flags = 1;
            effect->kind = 5;
            ((EFFECT05_WORK *)effect)->particle_kind = 5;
            ((EFFECT05_WORK *)effect)->color_type = 2;
            effect->x = 0x85;
            effect->y = -0x16E;
            ((EFFECT05_WORK *)effect)->is_particle = 0;
            effect->z = -0xC8;
        }
    }
    if (scene->cue_time == 0x72) {
        object = scene->actors[0];
        object->act = 1;
    }
    if (scene->cue_time == 0xAC) {
        object = scene->actors[0];
        object->act = 0;
    }
}

/* Cue 2 of scene 0x27. First frame: seamless change to area 2 in stage 0x0B (area 0 elsewhere),
   hides the slot 0 object and starts scripted player routine 3. The player is hidden from frame 1
   to frame 0x14. */
void Scene27_cue_0_2(SCENE_WORK *scene) {
    u8 *player = (u8 *)&Player_work;

    if (scene->cue_time == 0) {
        if (Game_stage_no == 0xB) {
            Scene27_area_change_seamless(2);
        } else {
            Scene27_area_change_seamless(0);
        }
        *scene->actors[0] &= 0xFD;
        player[0xC] = 3;
        player[0xD] = 0;
    }
    if (scene->cue_time == 1) {
        ((PLAYER_WORK *)player)->flags &= 0xFE;
    }
    if (scene->cue_time == 0x14) {
        ((PLAYER_WORK *)player)->flags |= 1;
    }
}

/* Cue 3 of scene 0x27. First frame: shows the slot 1 and 2 objects, seamless change to area 7 in
   stage 0x0B (area 2 elsewhere), player's place to 0. Frame 0xF moves both objects to their next
   action; frame 0x46 starts scripted player routine 2. */
void Scene27_cue_0_3(SCENE_WORK *scene) {
    PLAYER_WORK *player = (u8 *)&Player_work;

    if (scene->cue_time == 0) {
        *scene->actors[1] |= 2;
        *scene->actors[2] |= 2;
        if (Game_stage_no == 0xB) {
            Scene27_area_change_seamless(7);
        } else {
            Scene27_area_change_seamless(2);
        }
        player->saved_x_fixed = 0;
        player->saved_z_fixed = 0;
        player->saved_y_fixed = 0;
        player->script_step = 0;
        player->script_no = 0;
    }
    if (scene->cue_time == 0xF) {
        ((OBJ_WORK *)scene->actors[1])->act++;
        ((OBJ_WORK *)scene->actors[2])->act++;
    }
    if (scene->cue_time == 0x46) {
        player->script_no = 2;
        player->script_step = 0;
    }
}

void Sce_camera_start(s32, s32, s32);
void Obj_work_flag_change(s32, s32);
extern u8 Player_mode;
extern u8 Player_action;
extern s32 Player_script_no;
extern u8 *Sce_camera_script;
extern u8 Scene27_actor_tbl[];
extern u8 Scene27_camera_script[];
extern u8 Scene27_stage0B_camera_script[];
extern u8 Scene27_cue_tbl[];
/* Sets up scene 0x27: takes the camera, frees objects, picks the camera script by stage, sets the
   cue list, spawns ten scene entries and puts the player in mode 3. Only the first three entries of
   the table have a class that spawns anything. */
void Scene27_setup(SCENE_WORK *scene) {
    s32 i;

    Sce_camera_start(0, 0, 0);
    Obj_work_flag_change(0x56, 0x80);
    if (Game_stage_no == 0xB) {
        Sce_camera_script = Scene27_stage0B_camera_script;
    } else {
        Sce_camera_script = Scene27_camera_script;
    }
    scene->cue = Scene27_cue_tbl;
    for (i = 0; i < 10; i++) {
        Sce_actor_spawn((void *)(Scene27_actor_tbl + i * 0x14));
    }
    Player_mode = 3;
    Player_action = 1;
    Player_script_no = 0;
}

/* The per-entity "act" trampoline: unless the routine byte is the 0xFF dead
 * sentinel, call slot 1 of the vtable at 0xA4. This body appears 34 times
 * across the level files.
 *
 * Caveat: the target sets up no $a0 (the parameter is already in place), so
 * `act(work)` and `act()` are byte-identical -- the byte match does NOT prove
 * the callee takes an argument. The (work) form is kept as the sensible one.
 *
 * Mirror lives at src/ST03B/... Keep in sync.
 */
typedef struct ENTITY_FUNCS {
    void (*init)(void *);
    void (*act)(void *);
} ENTITY_FUNCS;

typedef struct ENTITY_WORK {
    u8             pad0[0x8];
    u8             routine;      /* 0x008; 0xFF = dead */
    u8             pad9[0xA4 - 0x9];
    ENTITY_FUNCS  *funcs;        /* 0x0A4 */
} ENTITY_WORK;

/* Runs the routine of the scene's current cue, unless its shot byte is 0xFF (the end of the cue list). */
void Scene27_cue_run(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

RODATA_FILE(04);
extern s16 Player_place_x_fixed_int;
extern s16 Player_place_y_fixed_int;
extern s16 Player_place_z_fixed_int;
extern s16 Player_place_heading;
extern u8 Sound_fade_bits;
void Sound_effect_off_all();
void Scene27_cue_run();

typedef struct {
    u8 active;
    u8 pad1[3];
    u8 step;
    u8 pad5[7];
    s32 timer;
    u8 pad10[0x94];
    u8 *script;
} Scene_80118D40;

typedef struct {
    s8 mode;
} Request_80118D40;

/* Scene 0x27: takes hold of the player, starts an XA clip (one for stage 0x0B, another elsewhere),
   sets the scene up, plays its cues until they end or are skipped, then changes to stage 0x14 (from
   stage 0x0B) or stage 0x0E and lets the player go. */
void Scene27_main(void *arg) {
    Scene_80118D40 *scene = arg;

    switch (scene->step) {
    case 0:
        if (((s32 (*)(void *))Pl_control_take_try)(&Player_work)) {
            ((void (*)(s32))Sound_fade_request)(0x10);
            ((void (*)(void))Sound_effect_off_all)();
            if (*(s8 *)&Game_stage_no == 0xB) {
                ((void (*)(s32))Cd_xa_play)(0x20010013);
            } else {
                ((void (*)(s32))Cd_xa_play)(0x2000000E);
            }
            scene->step++;
        }
        break;
    case 1:
        if (((s32 (*)(void))Cd_reading_check)()) {
            scene->timer = 0x17;
            scene->step++;
        }
        break;
    case 2:
        if (--scene->timer == 0) {
            scene->step++;
        }
        break;
    case 3:
        ((void (*)(void *))Scene27_setup)(scene);
        scene->step++;
    case 4:
        if (*(s16 *)&Screen_fade_state == 0 && (*scene->script == 0xFF || ((s32 (*)(void))Sce_skip_check)())) {
            ((void (*)(s32))Screen_fade_start)(10);
            scene->step++;
        }
    case 5:
        ((void (*)(void *))Scene27_cue_run)(scene);
        ((void (*)(void *))Sce_pl_script_run)(&Player_work);
        if (((Request_80118D40 *)&Area_change_state)->mode == -1) {
            s32 x = *(s16 *)&Player_place_x_fixed_int;
            s32 y = *(s16 *)&Player_place_y_fixed_int;
            s32 z = *(s16 *)&Player_place_z_fixed_int;
            u16 angle = *(u16 *)&Player_place_heading;
            *(s16 *)&Area_change_pos = x;
            *(s16 *)&Area_change_pos_y = y;
            *(s16 *)&Area_change_pos_z = z;
            *(s16 *)&Area_change_heading = angle;
        }
        ((void (*)(void))Sce_camera_move)();
        ((void (*)(void))Sce_cue_update)();
        if (scene->step == 5 && *(s16 *)&Screen_fade_state == 0 && *(u8 *)&Sound_fade_bits == 0) {
            if (*(s8 *)&Game_stage_no == 0xB) {
                ((Request_80118D40 *)&Area_change_state)->mode = 2;
                *(u8 *)&Area_change_stage_no = 0x14;
                *(s16 *)&Area_change_pos = 0x100;
                *(s16 *)&Area_change_pos_y = -1;
                *(s16 *)&Area_change_pos_z = -0x7300;
                *(u8 *)&Area_change_area_no = 0;
                *(s16 *)&Area_change_heading = 0;
                *(u8 *)&Area_change_pos_from_list = 0;
                *(u8 *)&Area_change_fade_out = 0xFF;
                *(u8 *)&Area_change_fade_in = 2;
            } else {
                ((Request_80118D40 *)&Area_change_state)->mode = 2;
                *(u8 *)&Area_change_stage_no = 0xE;
                *(s16 *)&Area_change_pos = -0xC6B;
                *(s16 *)&Area_change_pos_y = -0x181;
                *(s16 *)&Area_change_pos_z = 0xB00;
                *(s16 *)&Area_change_heading = 0x400;
                *(u8 *)&Area_change_area_no = 0;
                *(u8 *)&Area_change_pos_from_list = 0;
                *(u8 *)&Area_change_fade_out = 0xFF;
                *(u8 *)&Area_change_fade_in = 2;
            }
            scene->active = 0;
            ((void (*)(s32, s32, s32))Cd_xa_control)(0, 1, 0);
            *(u8 *)&Player_work |= 1;
            ((void (*)(void *))Pl_control_return)(&Player_work);
        }
        break;
    }
}

