#include "common.h"
#include "memory_map.h"
#include "rock_neo/actor_kinds.h"
#include "rock_neo/effect_kinds.h"
#include "rock_neo/obj_work.h"
#include "rock_neo/part_kinds.h"
#include "rock_neo/scene_work.h"
#include "rock_neo/small_obj_kinds.h"
#include "rock_neo/player_work.h"
#include "stage_script_state.h"
#include "stage_face_cue.h"
#include "stage_face_track.h"
#include "stage_small_face_anim.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*Scene0A_step_tbl[])(u8 *);
extern void (*Actor00_r22_mode_tbl[])(u8 *);
extern void (*Actor0B_r10_variant_tbl[])(u8 *);
extern void (*Actor0B_r22_mode_tbl[])(u8 *);
extern void (*Actor2B_r22_mode_tbl[])(u8 *);
extern void (*Big_actor09_r22_mode_tbl[])(u8 *);
extern void (*Big_actor0B_r22_mode_tbl[])(u8 *);
extern void (*Eve_work04_mode_tbl[])(u8 *);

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

#include "stage_screen_setup.h"

extern s8 Game_area_no;
extern u8 Area_change_pos_from_list;
extern s32 St06_area_bg_tbl[];
extern void *St07_area_obj_list_tbl[];
extern void *Stage_area_exit_tbl[];
extern StageScreenEntry St07_area_light_tbl[];
extern StageScreenPart St07_area_block_look_tbl[];
extern s32 St07_area_block_look_index_tbl[];
extern StageTexRect Map_area_grids[];
void Bg_init(s32);
void Obj_list_create(void *, s32);
void Area_look_load(void *, void *);
void Area_map_set(s32);
void Stage_area_step_reset(void);

/* Sets the area up: background, the area grid record in the scratchpad with its
   table pointer at 0x1F800050, the area's objects and block looks, then puts the
   area routine back at step 0. */
void Stage_area_enter(void) {
    s8 *areaNo = &Game_area_no;
    s32 i;
    void *placements;

    Bg_init(St06_area_bg_tbl[*areaNo]);
    i = *areaNo;
    placements = St07_area_obj_list_tbl[i];
    STAGE_TEX_SLOT->w = Map_area_grids[i].w;
    STAGE_TEX_SLOT->h = Map_area_grids[i].h;
    STAGE_TEX_SLOT->x = Map_area_grids[i].x;
    STAGE_TEX_SLOT->y = Map_area_grids[i].y;
    STAGE_TEX_SLOT->right = STAGE_TEX_SLOT->w + STAGE_TEX_SLOT->x;
    STAGE_TEX_SLOT->bottom = STAGE_TEX_SLOT->h + STAGE_TEX_SLOT->y;
    STAGE_TEX_SLOT->data = Map_area_grids[i].data;
    STAGE_TEX_SLOT->buffer = MEM_STAGE_IDX;
    STAGE_TEX_SLOT->table = Stage_area_exit_tbl[i];
    Obj_list_create(placements, *(s8 *)&Area_change_pos_from_list);
    Area_look_load(&St07_area_block_look_tbl[St07_area_block_look_index_tbl[*areaNo]], &St07_area_light_tbl[*areaNo]);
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

void Sce_event_start(s32);
extern s8 Game_start_flags;

/* Area routine of area 0: while bit 7 of Game_work+0x82 is set (the demonstration flag, a guess), starts
 * scene 0x0A once. */
void St07_area0_run(SCE_AREA_WORK *work) {
    if ((Game_start_flags & 0x80) && (work->step == 0)) {
        Sce_event_start(0xA);
        work->step++;
    }
}

void Sce_event_start(s32);
extern s8 Game_story_phase;

/* Area routine of area 5: starts scene 0x16 once, or scene 0x24 in story phase 6. */
void St07_area5_run(SCE_AREA_WORK *work) {
    s32 scene_no;

    if (work->step == 0) {
        scene_no = 0x16;
        if (Game_story_phase == 6) {
            scene_no = 0x24;
        }
        Sce_event_start(scene_no);
        work->step++;
    }
}

/* Scene 0x0A: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene0A_main(SCENE_WORK *scene) {
    Scene0A_step_tbl[scene->step](scene);
}

void Sce_camera_start(s32, s32, s32);
void Sce_actor_spawn(void *);
void Sce_camera_move(u8);
void Sce_cue_update();
void Screen_fade_start(s32);
extern u8 *Sce_camera_script;
extern u16 Pad_pressed;
extern volatile s32 Scene0A_frame_count;
extern u8 Scene0A_step_start_spawn[];
extern u8 Scene0A_start_camera_script[];
extern u8 Scene0A_start_cue_tbl[];
extern u8 Scene0A_camera_script[];
extern u8 Scene0A_cue_tbl[];

/* One picture panel as placed on screen, and where the scene puts it. */
typedef struct {
    /* 0x00 */ u8 flags;
    /* 0x01 */ u8 pad01[0x1F];
    /* 0x20 */ u16 x;
    /* 0x22 */ u16 y;
    /* 0x24 */ u8 pad24[0x14];
} Panel_8010036C;

typedef struct {
    /* 0x0 */ u8 flags;
    /* 0x1 */ u8 pad1[3];
    /* 0x4 */ u16 x;
    /* 0x6 */ u16 y;
} PanelStart_8010036C;

/* First step of the scene: takes the camera, sets the flags and scroll speed of eight background layers, spawns
 * one actor and starts an XA clip. Its cue routine runs while the disc loads and for 30 frames more (fade-in
 * at frame 10), then the main cue list is set and the scene goes to step 1. The Start button is remembered. */
void Scene0A_step_start(SCENE_WORK *scene) {
    s32 Cd_reading_check();
    void Cd_xa_play(s32);
    void Sce_cue_reset();
    extern Panel_8010036C Bg_layers[];
    extern PanelStart_8010036C Scene0A_bg_layer_tbl[];
    extern s16 Bg_layer7_pixel_y;
    extern s32 Bg_layer7_scroll_y;
    s32 i;

    switch (scene->substep) {
    case 0:
        Sce_camera_start(0, 0, 0);
        Sce_camera_script = Scene0A_start_camera_script;
        scene->cue = Scene0A_start_cue_tbl;
        scene->xA = 0x80;
        scene->xB = 0;
        scene->timer = 0;
        Sce_actor_spawn(Scene0A_step_start_spawn);
        for (i = 0; i < 8; i++) {
            Bg_layers[i].flags = Scene0A_bg_layer_tbl[i].flags;
            Bg_layers[i].x = Scene0A_bg_layer_tbl[i].x;
            Bg_layers[i].y = Scene0A_bg_layer_tbl[i].y;
        }
        Bg_layer7_pixel_y = 0xF0;
        Bg_layer7_scroll_y = 0xF00000;
        Scene0A_frame_count = 0;
        Cd_xa_play(0x20000005);
        scene->substep++;
        break;
    case 1:
        (*(void (**)(u8 *))(scene->cue + 4))(scene);
        if (Cd_reading_check() != 0) {
            scene->substep++;
        }
        break;
    case 2:
        (*(void (**)(u8 *))(scene->cue + 4))(scene);
        if (scene->xB == 0xA) {
            Screen_fade_start(2);
        }
        if (scene->xB == 0x1E) {
            Sce_cue_reset();
            Sce_camera_script = Scene0A_camera_script;
            scene->cue = Scene0A_cue_tbl;
            scene->step = 1;
            scene->substep = 0;
        }
        scene->xB++;
        break;
    }
    if (Pad_pressed & 8) {
        scene->xA |= 1;
    }
    ((void (*)(void))Sce_camera_move)();
    Sce_cue_update();
}

extern s16 Screen_fade_state;

/* Second step of the scene: after the fade-in, runs the cue routines until the cue list ends or Start is
 * pressed, then fades out and goes to step 2. */
void Scene0A_step_run(SCENE_WORK *scene) {
    switch (scene->substep) {
    case 0:
        (*(void (**)(u8 *))(scene->cue + 4))(scene);
        if (Screen_fade_state == 0) {
            scene->xA &= 0x7F;
            scene->substep++;
        }
        break;
    case 1:
        if (scene->shot == 0xFF) {
            Screen_fade_start(0x14);
            scene->step = 2;
            scene->substep = 0;
            scene->xA |= 0x80;
        } else {
            (*(void (**)(u8 *))(scene->cue + 4))(scene);
            if ((scene->xA & 1) && !(scene->xA & 0x80)) {
                Screen_fade_start(0xA);
                scene->step = 2;
                scene->substep = 0;
            }
        }
        break;
    }
    if (Pad_pressed & 8) {
        scene->xA |= 1;
    }
    ((void (*)(void))Sce_camera_move)();
    Sce_cue_update();
}

#include "stage_byte_1006d8.h"
void Obj_work_flag_change(s32, s32);
void Task_chain(void *);
void Cd_xa_control(s32, s32, s32);
void Sce_camera_move(u8);
void Draw_scale_1();
void Camera_reset();
extern u8 Code800133D8_work[];
extern s32 Title_task;
extern s16 Screen_fade_state;
extern s8 Title_step;
extern s8 Camera_mode;

/* Last step of the scene: once the fade is over, stops the XA sound, then clears bit 7 of Game_work+0x82,
 * ends the scene and hands the task over to Title_task. */
void Scene0A_step_end(SCENE_WORK *scene) {
    switch (scene->substep) {
    case 0:
        if (Screen_fade_state == 0) {
            Obj_work_flag_change(0x56, 0x80);
            Draw_scale_1();
            Cd_xa_control(0, 1, 0);
            scene->substep++;
        }
        if ((scene->xA & 1) && !(scene->xA & 0x80)) {
            Sce_camera_move(scene->xA);
        }
        break;
    case 1:
        Camera_mode = 1;
        Camera_reset();
        ((Byte1006D8 *)&Game_start_flags)->value &= 0x7F;
        scene->active = 0;
        Title_step = 0;
        Code800133D8_work[0]++;
        Task_chain(&Title_task);
        break;
    }
}

extern s8 Bg_layer2_flags;
extern s8 Bg_layer4_flags;
extern s8 Bg_layer5_flags;
extern s8 Bg_layer6_flags;
extern volatile s32 Scene0A_frame_count;

/* Scene cue routine: counts frames and, on the count 0xDE, turns background layers 2, 4, 5 and 6 off.
 * The count is not reset here. */
void Scene0A_cue_0_0(void) {
    if (Scene0A_frame_count == 0xDE) {
        Bg_layer2_flags = 0;
        Bg_layer4_flags = 0;
        Bg_layer5_flags = 0;
        Bg_layer6_flags = 0;
    }
    Scene0A_frame_count = Scene0A_frame_count + 1;
}

extern s8 Bg_layers;
extern s8 Bg_layer1_flags;
extern s8 Bg_layer3_flags;
extern s8 Bg_layer7_flags;

/* Scene cue routine: on the cue's first frame turns layer 0 off and layers 1, 3 and 7 on. */
void Scene0A_cue_0_1(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        Bg_layers = 0;
        Bg_layer1_flags = 3;
        Bg_layer3_flags = 3;
        Bg_layer7_flags = 3;
    }
}

/* Scene cue routine: turns layers 3 and 7 off at once; at frame 0x82 starts four emitters of effect 0x08
 * (variant 0) in a row, with staggered first beats. */
void Scene0A_cue_0_2(SCENE_WORK *scene) {
    s16 i = 0;

    if (scene->cue_time == 0) {
        Bg_layer3_flags = 0;
        Bg_layer7_flags = 0;
    }
    if (scene->cue_time == 0x82) {
        for (; i < 4; i++) {
            EFFECT_WORK *effect = Effect_alloc();

            effect->flags = 1;
            effect->kind = 8;
            effect->x = -0x100;
            effect->y = -0x2A0 - i * 32;
            effect->z = i * 63 + 0x118;
            effect->variant = 0;
            effect->xC = 0;
            effect->xD = 0;
            effect->act = 6 - i * 2;
            effect->enable |= 0x20;
        }
    }
}

extern u8 Scene0A_cue_1_actor_tbl[];
void Sce_actor_spawn(void *);
void Actor_free(s32);
void Scene0A_area_change_seamless(u8 index);
/* Scene cue routine: on the first frame frees the slot 0 actor, turns layer 1 off, spawns three actors and
 * asks for a seamless change to area 1. */
void Scene0A_cue_1_0(SCENE_WORK *scene) {
    s32 i;
    u8 *entry;

    if (scene->cue_time == 0) {
        Actor_free((s32)scene->actors[0]);
        Bg_layer1_flags = 0;
        for (i = 1, entry = Scene0A_cue_1_actor_tbl; i < 4; i++, entry += 0x14) {
            Sce_actor_spawn(entry);
        }
        Scene0A_area_change_seamless(1);
    }
}

#include "stage_w6_records.h"
extern W6Slot100B98 Effect_pool[];
extern W6Scene100B98 Scene0A_cue_2_actor_tbl[];
u8 *Effect_alloc();
void Effect_free(void *);

/* Scene cue routine: on the first frame frees three slot actors and all effects, spawns three actors and
 * asks for area 2; at frame 0x82 starts two emitters of effect 0x08 (variant 1). */
void Scene0A_cue_2_0(SCENE_WORK *scene) {
    s32 i;
    EFFECT_WORK *emitter;

    if (scene->cue_time == 0) {
        for (i = 0; i < 3; i++) {
            Actor_free(*(s32 *)((u8 *)scene + 0x24 + i * 4));
        }
        for (i = 0; i < 0x40; i++) {
            Effect_free(&Effect_pool[i]);
        }
        for (i = 4; i < 7; i++) {
            Sce_actor_spawn(&Scene0A_cue_2_actor_tbl[i - 4]);
        }
        Scene0A_area_change_seamless(2);
    }
    if (scene->cue_time == 0x82) {
        emitter = Effect_alloc();
        emitter->flags = 1;
        emitter->kind = 8;
        emitter->x = -0x12;
        emitter->variant = 1;
        emitter->xC = 0;
        emitter->xD = 0;
        emitter->y = -0x4F;
        emitter->z = 0xC8;
        emitter->act = 8;
        emitter->enable |= 0x20;
        emitter = Effect_alloc();
        emitter->x = 0x1C;
        emitter->flags = 1;
        emitter->kind = 8;
        emitter->variant = 1;
        emitter->xC = 0;
        emitter->xD = 0;
        emitter->y = -0x4F;
        emitter->z = 0xC8;
        emitter->act = 4;
        emitter->enable |= 0x20;
    }
}

extern u8 Scene0A_cue_3_actor_tbl[];

/* Scene cue routine: on the first frame frees three slot actors, spawns five and asks for area 3. */
void Scene0A_cue_3_0(SCENE_WORK *scene) {
    s32 i;
    u8 *entry;

    if (scene->cue_time == 0) {
        for (i = 0; i < 3; i++) {
            Actor_free(((s32 *)(&scene->actors[0]))[i]);
        }
        for (i = 7, entry = Scene0A_cue_3_actor_tbl; i < 0xC; i++, entry += 0x14) {
            Sce_actor_spawn(entry);
        }
        Scene0A_area_change_seamless(3);
    }
}

extern W6Scene100B98 Scene0A_cue_4_actor_tbl[];

/* Scene cue routine: on the first frame frees five slot actors and all effects, turns layer 0 on, spawns
 * three actors and asks for area 4. */
void Scene0A_cue_4_0(SCENE_WORK *scene) {
    s32 i;

    if (scene->cue_time == 0) {
        for (i = 0; i < 5; i++) {
            Actor_free(*(s32 *)((u8 *)scene + 0x24 + i * 4));
        }
        for (i = 0; i < 0x40; i++) {
            Effect_free(&Effect_pool[i]);
        }
        Bg_layers = 3;
        for (i = 0xC; i < 0xF; i++) {
            Sce_actor_spawn(&Scene0A_cue_4_actor_tbl[i - 0xC]);
        }
        Scene0A_area_change_seamless(4);
    }
}

#include "stage_w7_80100c4c.h"

extern Slot80100C4C Scene0A_cue_4_object_tbl[];

/* Scene cue routine: on the first frame frees the actors of slots 0 to 2 and spawns fourteen scene objects. */
void Scene0A_cue_4_1(SCENE_WORK *scene)
{
    s32 i;

    if (scene->cue_time == 0) {
        Actor_free((s32)scene->actors[0]);
        Actor_free((s32)scene->actors[1]);
        Actor_free((s32)scene->actors[2]);
        for (i = 0xF; i < 0x1D; i++) {
            Sce_actor_spawn(&Scene0A_cue_4_object_tbl[i - 0xF]);
        }
    }
}

/* Does nothing. */
void Scene0A_cue_4_2(void) {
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

/* Asks for a seamless change (no fades, position and heading zeroed) to the given area of stage 7. */
void Scene0A_area_change_seamless(u8 area) {
    Area_change_state = -1;
    Area_change_stage_no = 7;
    Area_change_area_no = area;
    Area_change_pos = 0;
    Area_change_pos_y = 0;
    Area_change_pos_z = 0;
    Area_change_heading = 0;
    Area_change_pos_from_list = 0;
    Area_change_fade_out = 0xFF;
    Area_change_fade_in = 0xFF;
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

/* Asks for a seamless change (no fades, position and heading zeroed) to the given area of stage 7. */
void Scene16_area_change_seamless(u8 area) {
    Area_change_state = -1;
    Area_change_stage_no = 7;
    Area_change_area_no = area;
    Area_change_pos_z = 0;
    Area_change_pos_y = 0;
    Area_change_pos = 0;
    Area_change_heading = 0;
    Area_change_pos_from_list = 0;
    Area_change_fade_out = 0xFF;
    Area_change_fade_in = 0xFF;
}

#include "stage_flag_80100d9c.h"
extern s16 Bg_layer0_speed_x;
extern s16 Bg_layer2_speed_x;
extern s16 Bg_layer4_speed_x;
extern s16 Bg_layer5_speed_x;
extern s16 Bg_layer6_speed_x;

/* Scene cue routine: on the first frame asks for area 7, shows the slot 0 actor, gives the actors of slots
 * 4 to 8 their actions, sets the scroll speed of five background layers and turns layers 0, 2, 4, 5, 6 on. */
void Scene16_cue_0_0(SCENE_WORK *scene) {
    OBJ_WORK *part;

    if (scene->cue_time == 0) {
        Scene16_area_change_seamless(7);
        part = scene->actors[0];
        part->flags |= 2;
        part = scene->actors[4];
        part->act = 1;
        part->step = 0;
        part = scene->actors[5];
        part->act = 2;
        part->step = 0;
        part = scene->actors[6];
        part->act = 3;
        part->step = 0;
        part = scene->actors[7];
        part->act = 4;
        part->step = 0;
        part = scene->actors[8];
        part->act = 8;
        part->step = 0;
        Bg_layer0_speed_x = -0x80;
        Bg_layer2_speed_x = -0x168;
        Bg_layer4_speed_x = -0x168;
        Bg_layer5_speed_x = -0x168;
        Bg_layer6_speed_x = -0x168;
        ((Flag80100D9C *)&Bg_layers)->value |= 3;
        Bg_layer2_flags |= 3;
        Bg_layer4_flags |= 3;
        Bg_layer5_flags |= 3;
        Bg_layer6_flags |= 3;
    }
}

extern s8 Bg_layer2_flags;
extern s8 Bg_layer4_flags;
extern s8 Bg_layer5_flags;
extern s8 Bg_layer6_flags;
typedef struct { s8 bits; } FlagByte80100ED0;

/* Scene cue routine: on the first frame asks for area 5, hides the slot 0 actor and turns background layers
 * 0, 2, 4, 5 and 6 off. */
void Scene16_cue_1_0(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        Scene16_area_change_seamless(5);
        *scene->actors[0] &= 0xFD;
        ((FlagByte80100ED0 *)&Bg_layers)->bits &= ~3;
        Bg_layer2_flags &= ~3;
        Bg_layer4_flags &= ~3;
        Bg_layer5_flags &= ~3;
        Bg_layer6_flags &= ~3;
    }
}

u8 *Effect0D_spawn(u16 *pos);

/* Scene cue routine: on the first frame asks for area 6, shows the actors of slots 1 to 8, sets the
 * actions of slots 1, 2, 3 and 5, starts five effect 0x0D emitters and places the slot 9 object. Later, at frames 0x1E and 0x5A,
 * releases the slot 1 actor's animation hold and changes the slot 7 actor's action. */
void Scene16_cue_2_0(SCENE_WORK *scene) {
    u16 pos[4];
    OBJ_WORK *lead;
    OBJ_WORK *part;

    if (scene->cue_time == 0) {
        Scene16_area_change_seamless(6);
        lead = scene->actors[1];
        lead->act = 1;
        lead->step = 0;
        lead->xC = 1;
        lead->flags |= 2;
        lead = scene->actors[2];
        lead->step = 0;
        lead->act = 0;
        lead->flags |= 2;
        part = scene->actors[3];
        part->step = 0;
        part->act = 0;
        part->flags |= 2;
        part = scene->actors[4];
        part->flags |= 2;
        part = scene->actors[5];
        part->act = 2;
        part->step = 0;
        part->flags |= 2;
        part = scene->actors[6];
        part->flags |= 2;
        part = scene->actors[7];
        part->flags |= 2;
        part = scene->actors[8];
        part->flags |= 2;
        pos[0] = 0xB8;
        *(s16 *)&pos[1] = -0x6E;
        pos[2] = 0x12C;
        Effect0D_spawn(pos);
        pos[0] = 0x46;
        pos[2] = 0x10E;
        Effect0D_spawn(pos);
        pos[0] = 0x3F;
        pos[2] = 0xB4;
        Effect0D_spawn(pos);
        pos[2] = 0x28;
        Effect0D_spawn(pos);
        pos[0] = 0xC8;
        pos[2] = 0x8C;
        Effect0D_spawn(pos);
        part = scene->actors[9];
        *(s16 *)&part->prev_y_fixed = 0xF0;
        ((s16 *)&part->prev_y_fixed)[1] = -0x46;
        part->act = 2;
        *(s16 *)&part->prev_z_fixed = 0x7C;
    }
    if (scene->cue_time == 0x1E) {
        lead = scene->actors[1];
        lead->xC = 0;
    }
    if (scene->cue_time == 0x5A) {
        part = scene->actors[7];
        part->act = 4;
        part->step = 0;
    }
}

/* Scene cue routine: puts the slot 1 actor in action 2, and in action 3 at frame 0x96. */
void Scene16_cue_2_1(SCENE_WORK *scene) {
    OBJ_WORK *actor;
    OBJ_WORK *actor2;

    if (scene->cue_time == 0) {
        actor = (void *)scene->actors[1];
        actor->act = 2;
        actor->step = 0;
    }
    if (scene->cue_time == 0x96) {
        actor2 = (void *)scene->actors[1];
        actor2->act = 3;
        actor2->step = 0;
    }
}

/* Scene cue routine: shows the slot 2 actor in action 1, then at set frames restarts the step of the slot 5
 * actor and changes the actions of slots 7 and 4. */
void Scene16_cue_2_2(SCENE_WORK *scene) {
    OBJ_WORK *actor;
    OBJ_WORK *part;

    if (scene->cue_time == 0) {
        actor = scene->actors[2];
        actor->act = 1;
        actor->step = 0;
        actor->flags = (u8) (actor->flags | 2);
    }
    if (scene->cue_time == 0xA) {
        part = scene->actors[5];
        part->step = 0;
    }
    if (scene->cue_time == 0x3C) {
        part = scene->actors[7];
        part->act = 4;
        part->step = 0;
    }
    if (scene->cue_time == 0x41) {
        part = scene->actors[4];
        part->act = 1;
        part->step = 0;
    }
}

/* Scene cue routine: puts the slot 1 actor in action 4, and in action 5 at frame 0x3C. */
void Scene16_cue_2_3(SCENE_WORK *scene) {
    OBJ_WORK *actor;
    OBJ_WORK *actor2;

    if (scene->cue_time == 0) {
        actor = (void *)scene->actors[1];
        actor->act = 4;
        actor->step = 0;
    }
    if (scene->cue_time == 0x3c) {
        actor2 = (void *)scene->actors[1];
        actor2->act = 5;
        actor2->step = 0;
    }
}

/* Scene cue routine: sets the face of the slot 6 actor, gives the slot 8 actor action 6 with its animation
 * held and places the slot 9 object at x 0x180; at frame 0x1E starts it flying from x -0x80. Later releases
 * slot 8 with face 9 and changes slot 5's action. */
void Scene16_cue_2_4(SCENE_WORK *scene) {
    OBJ_WORK *actor8;
    OBJ_WORK *object;
    OBJ_WORK *object2;
    OBJ_WORK *actor8_2;
    OBJ_WORK *actor5;

    if (scene->cue_time == 0) {
        ((SCENE_ACTOR_PARTS *)scene->actors[6])->part[6].mesh = 0xA;
        actor8 = (void *)scene->actors[8];
        actor8->xC = 1;
        actor8->act = 6;
        actor8->step = 0;
        object = (void *)scene->actors[9];
        *(s16 *)&object->prev_y_fixed = 0x180;
        ((s16 *)&object->prev_y_fixed)[1] = -0xC8;
        *(s16 *)&object->prev_z_fixed = 0;
        object->act = 0;
    }
    if (scene->cue_time == 0x1E) {
        object2 = (void *)scene->actors[9];
        *(s16 *)&object2->prev_y_fixed = -0x80;
        ((s16 *)&object2->prev_y_fixed)[1] = -0xC8;
        *(s16 *)&object2->prev_z_fixed = 0;
        object2->act = 1;
        object2->step = 0;
    }
    if (scene->cue_time == 0x28) {
        actor8_2 = (void *)scene->actors[8];
        ((SCENE_ACTOR_PARTS *)actor8_2)->part[6].mesh = 9;
        actor8_2->xC = 0;
    }
    if (scene->cue_time == 0x3C) {
        actor5 = (void *)scene->actors[5];
        actor5->act = 2;
        actor5->step = 0;
    }
}

void Sce_camera_start(s32, s32, s32);
void Sce_actor_spawn(void *);
extern u8 *Sce_camera_script;
extern u8 Scene16_actor_tbl[];
extern u8 Scene16_camera_script[];
extern u8 Scene16_cue_tbl[];
/* Starts a scene's script: takes the camera, sets its camera script and cue list and spawns its ten scene
 * objects. */
void Scene16_cue_start(SCENE_WORK *scene) {
    s32 i;

    Sce_camera_start(0, 0, 0);
    Sce_camera_script = Scene16_camera_script;
    scene->cue = Scene16_cue_tbl;
    for (i = 0; i < 10; i++) {
        Sce_actor_spawn(&Scene16_actor_tbl[i * 0x14]);
    }
}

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
void Scene16_cue_run(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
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
} Scene_80101430;

typedef struct {
    u8 flags;
    u8 pad01[7];
    u8 state;
    u8 step;
    u8 pad0A[0xB3];
    u8 modes;
} Player_80101430;

/* The scene: waits until the player can be held, plays an XA clip, fades and runs the cue list to its end or
 * a skip. Then it asks for stage 6 (area 1 if Map_state_get(6, 0x205) is 3, else area 4) and sets story
 * flag 0x19. */
void Scene16_main(void *work) {
    extern struct PL_WORK2 Player_work;
    void Sce_flag_on();
    void Screen_fade_start(s32);
    void Cd_xa_control(s32, s32, s32);
    void Sce_camera_move(u8);
    void Sce_cue_update();
    void Cd_xa_play();
    s32 Cd_reading_check();
    s32 Sce_skip_check();
    s32 Map_state_get();
    s32 Pl_control_take_try();
    void Pl_control_return();
    void Scene16_cue_run();
    Scene_80101430 *scene = work;
    Player_80101430 *player = (Player_80101430 *)&Player_work;

    switch (scene->step) {
    case 0:
        if (((s32 (*)(void *))Pl_control_take_try)(player)) {
            player->state = 3;
            player->step = 1;
            player->modes |= 0x10;
            player->flags &= 0xFC;
            ((void (*)(s32))Cd_xa_play)(0x20000008);
            scene->step++;
        }
        break;
    case 1:
        if (((s32 (*)(void))Cd_reading_check)()) {
            scene->timer = 0x19;
            scene->step++;
        }
        break;
    case 2:
        if (--scene->timer == 0) {
            ((void (*)(s32))Screen_fade_start)(2);
            scene->step++;
        }
        break;
    case 3:
        ((void (*)(void *))Scene16_cue_start)(scene);
        scene->step++;
    case 4:
        if (*(s16 *)&Screen_fade_state == 0 && (*scene->script == 0xFF || ((s32 (*)(void))Sce_skip_check)())) {
            ((void (*)(s32))Screen_fade_start)(10);
            scene->step++;
        }
    case 5:
        ((void (*)(void *))Scene16_cue_run)(scene);
        ((void (*)(void))Sce_camera_move)();
        ((void (*)(void))Sce_cue_update)();
        if (scene->step == 5 && *(s16 *)&Screen_fade_state == 0) {
            Area_change_state = 2;
            Area_change_stage_no = 6;
            if (((s32 (*)(s32, s32))Map_state_get)(6, 0x205) == 3) {
                Area_change_area_no = 1;
            } else {
                Area_change_area_no = 4;
            }
            Area_change_pos = 0;
            Area_change_pos_y = 0;
            Area_change_pos_z = -0x1C2;
            Area_change_heading = 0x800;
            Area_change_pos_from_list = 0;
            Area_change_fade_out = 0xFF;
            Area_change_fade_in = 2;
            scene->active = 0;
            ((void (*)(s32, s32, s32))Cd_xa_control)(0, 1, 0);
            player->flags |= 1;
            ((void (*)(void *))Pl_control_return)(player);
            ((void (*)(s32))Sce_flag_on)(0x19);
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

/* Requests sound sequence `index` of bank 7 and resets the playback state. */
void Scene24_area_change_seamless(u8 index) {
    Area_change_state = -1;
    Area_change_stage_no = 7;
    Area_change_area_no = index;
    Area_change_pos_z = 0;
    Area_change_pos_y = 0;
    Area_change_pos = 0;
    Area_change_heading = 0;
    Area_change_pos_from_list = 0;
    Area_change_fade_out = 0xFF;
    Area_change_fade_in = 0xFF;
}

/* Scene cue routine: on the first frame asks for area 7, shows the slot 0 actor, puts the actors of slots 4
 * to 8 in action 1, sets the scroll speed of five background layers and turns layers 0, 2, 4, 5, 6 on. */
void Scene24_cue_0_0(SCENE_WORK *scene) {
    OBJ_WORK *part;

    if (scene->cue_time == 0) {
        Scene24_area_change_seamless(7);
        part = scene->actors[0];
        part->flags |= 2;
        part = scene->actors[4];
        part->act = 1;
        part->step = 0;
        part = scene->actors[5];
        part->act = 1;
        part->step = 0;
        part = scene->actors[6];
        part->act = 1;
        part->step = 0;
        part = scene->actors[7];
        part->act = 1;
        part->step = 0;
        part = scene->actors[8];
        part->act = 1;
        part->step = 0;
        Bg_layer0_speed_x = -0x80;
        Bg_layer2_speed_x = -0x168;
        Bg_layer4_speed_x = -0x168;
        Bg_layer5_speed_x = -0x168;
        Bg_layer6_speed_x = -0x168;
        *(u8 *)&Bg_layers |= 3;
        Bg_layer2_flags |= 3;
        Bg_layer4_flags |= 3;
        Bg_layer5_flags |= 3;
        Bg_layer6_flags |= 3;
    }
}

/* Scene cue routine: on the first frame asks for area 5, hides the slot 0 actor and turns background layers
 * 0, 2, 4, 5 and 6 off. */
void Scene24_cue_1_0(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        Scene24_area_change_seamless(5);
        *scene->actors[0] &= 0xFD;
        ((struct { s8 bits; } *)&Bg_layers)->bits &= ~3;
        Bg_layer2_flags &= ~3;
        Bg_layer4_flags &= ~3;
        Bg_layer5_flags &= ~3;
        Bg_layer6_flags &= ~3;
    }
}

/* Scene cue routine: on the first frame asks for area 6, shows the actors of slots 1 to 8 (slots 1 and 2
 * given actions with their animation held) and starts five effect 0x0D emitters. */
void Scene24_cue_2_0(SCENE_WORK *scene) {
    s16 pos[4];
    OBJ_WORK *part;

    if (scene->cue_time == 0) {
        Scene24_area_change_seamless(6);
        part = scene->actors[1];
        part->act = 6;
        part->step = 0;
        part->xC = 1;
        part->flags |= 2;
        part = scene->actors[2];
        part->act = 2;
        part->step = 0;
        part->xC = 1;
        part->flags |= 2;
        ((OBJ_WORK *)scene->actors[3])->flags |= 2;
        ((OBJ_WORK *)scene->actors[4])->flags |= 2;
        ((OBJ_WORK *)scene->actors[5])->flags |= 2;
        ((OBJ_WORK *)scene->actors[6])->flags |= 2;
        ((OBJ_WORK *)scene->actors[7])->flags |= 2;
        ((OBJ_WORK *)scene->actors[8])->flags |= 2;
        pos[0] = 0xB8;
        pos[1] = -0x6E;
        pos[2] = 0x12C;
        Effect0D_spawn((u16 *)pos);
        pos[0] = 0x46;
        pos[2] = 0x10E;
        Effect0D_spawn((u16 *)pos);
        pos[0] = 0x3F;
        pos[2] = 0xB4;
        Effect0D_spawn((u16 *)pos);
        pos[2] = 0x28;
        Effect0D_spawn((u16 *)pos);
        pos[0] = 0xC8;
        pos[2] = 0x8C;
        Effect0D_spawn((u16 *)pos);
    }
}

/* Scene cue routine: releases the slot 1 actor's animation hold, and at frame 0x50 puts it in action 7. */
void Scene24_cue_2_1(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        actor = scene->actors[1];
        actor->xC = 0;
    }
    if (scene->cue_time == 0x50) {
        actor = scene->actors[1];
        actor->act = 7;
        actor->step = 0;
    }
}

/* Scene cue routine: releases the slot 2 actor's animation hold, then puts it in action 3 at frame 0x1E and
 * in action 4 at frame 0x140. */
void Scene24_cue_2_2(SCENE_WORK *scene) {
    OBJ_WORK *actor2;

    if (scene->cue_time == 0) {
        actor2 = scene->actors[2];
        actor2->xC = 0;
    }
    if (scene->cue_time == 0x1E) {
        actor2 = scene->actors[2];
        actor2->act = 3;
        actor2->step = 0;
    }
    if (scene->cue_time == 0x140) {
        actor2 = scene->actors[2];
        actor2->act = 4;
        actor2->step = 0;
    }
}

/* Scene cue routine: hides the slot 3 actor and sets actions for slots 1 and 2. Slot 1's animation is held
 * until slot 2 shows pose 9; slot 2's is held from frame 0xA to 0xC1. Returns no value. */
s32 Scene24_cue_2_3(SCENE_WORK *scene) {
    OBJ_WORK *part;

    if (scene->cue_time == 0) {
        part = scene->actors[3];
        part->flags &= 0xFD;
        part = scene->actors[1];
        part->act = 8;
        part->step = 0;
        part->xC = 1;
        part = scene->actors[2];
        part->act = 5;
        part->step = 0;
    }
    part = scene->actors[2];
    if (*part->anim_step == 9) {
        part = scene->actors[1];
        part->xC = 0;
    }
    if (scene->cue_time == 0xA) {
        part = scene->actors[2];
        part->xC = 1;
    }
    if (scene->cue_time == 0xC1) {
        part = scene->actors[2];
        part->xC = 0;
    }
}

/* Scene cue routine: on the first frame puts the slot 2 actor in action 6. */
void Scene24_cue_2_4(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        actor = (void *)scene->actors[2];
        actor->act = 6;
        actor->step = 0;
    }
}

/* Scene cue routine: on the first frame puts the slot 1 actor in action 9. */
void Scene24_cue_2_5(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        actor = (void *)scene->actors[1];
        actor->act = 9;
        actor->step = 0;
    }
}

/* Scene cue routine: on the first frame puts the slot 1 actor in action 10. */
void Scene24_cue_2_6(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        actor = (void *)scene->actors[1];
        actor->act = 10;
        actor->step = 0;
    }
}

/* Scene cue routine: first sets slots 1 and 2, shows slot 3 and turns slots 5 and 6; then from frame 0x78
 * puts slots 4 to 8 one group after another in action 7 with face 9. */
void Scene24_cue_2_7(SCENE_WORK *scene) {
    OBJ_WORK *part;
    OBJ_WORK *prop;

    if (scene->cue_time == 0) {
        prop = scene->actors[1];
        prop->act = 0xB;
        prop->step = 0;
        part = scene->actors[3];
        part->flags |= 2;
        part = scene->actors[5];
        part->heading = 0x955;
        part = scene->actors[6];
        part->heading = 0x555;
        prop = scene->actors[2];
        prop->xC = 1;
        prop->act = 7;
        prop->step = 0;
    }
    if (scene->cue_time == 0x78) {
        prop = scene->actors[2];
        prop->xC = 0;
        part = scene->actors[4];
        ((SCENE_ACTOR_PARTS *)part)->part[6].mesh = 9;
        part->act = 7;
        part->step = 0;
    }
    if (scene->cue_time == 0x7B) {
        part = scene->actors[5];
        ((SCENE_ACTOR_PARTS *)part)->part[6].mesh = 9;
        part->act = 7;
        part->step = 0;
        part = scene->actors[6];
        ((SCENE_ACTOR_PARTS *)part)->part[6].mesh = 9;
        part->act = 7;
        part->step = 0;
    }
    if (scene->cue_time == 0x81) {
        part = scene->actors[7];
        ((SCENE_ACTOR_PARTS *)part)->part[6].mesh = 9;
        part->act = 7;
        part->step = 0;
    }
    if (scene->cue_time == 0x83) {
        part = scene->actors[8];
        ((SCENE_ACTOR_PARTS *)part)->part[6].mesh = 9;
        part->act = 7;
        part->step = 0;
    }
}

extern u8 Scene24_actor_tbl[];
extern u8 Scene24_camera_script[];
extern u8 Scene24_cue_tbl[];
/* Starts a scene's script: takes the camera, sets its camera script and cue list and spawns its ten scene
 * objects. */
void Scene24_cue_start(SCENE_WORK *scene) {
    s32 i;

    Sce_camera_start(0, 0, 0);
    Sce_camera_script = Scene24_camera_script;
    scene->cue = Scene24_cue_tbl;
    for (i = 0; i < 10; i++) {
        Sce_actor_spawn(&Scene24_actor_tbl[i * 0x14]);
    }
}

/* Runs the routine of the scene's current cue, unless its shot byte is 0xFF (the end of the cue list). */
void Scene24_cue_run(void *arg) {
    SCENE_WORK *work = arg;
    if (work->shot != 0xFF) {
        (*(void (**)())(work->cue + 4))();
    }
}

typedef struct {
    u8 active;
    u8 pad1[3];
    u8 step;
    u8 pad5[7];
    s32 timer;
    u8 pad10[0xA4 - 0x10];
    u8 *script;
} Scene_80101E20;

/* The scene: waits until the player can be held, plays an XA clip, fades and runs the cue list to its end or
 * a skip. Then it asks for area 0 of stage 0xD and sets story flag 0x54. */
void Scene24_main(void *work) {
    extern u8 Player_work[];
    void Sce_flag_on(s32);
    void Cd_xa_play(s32);
    s32 Cd_reading_check(void);
    s32 Sce_skip_check(void);
    s32 Pl_control_take_try(u8 *);
    void Pl_control_return(u8 *);
    void Scene24_cue_run(void *);
    Scene_80101E20 *scene = work;
    u8 *player = Player_work;

    switch (scene->step) {
    case 0:
        if (Pl_control_take_try(Player_work)) {
            ((PLAYER_WORK *)player)->mode = 3;
            ((PLAYER_WORK *)player)->act = 1;
            ((PLAYER_WORK *)player)->control |= 0x10;
            ((PLAYER_WORK *)player)->flags &= 0xFC;
            Cd_xa_play(0x20000011);
            scene->step++;
        }
        break;
    case 1:
        if (Cd_reading_check()) {
            scene->timer = 0x19;
            scene->step++;
        }
        break;
    case 2:
        if (--scene->timer == 0) {
            Screen_fade_start(2);
            scene->step++;
        }
        break;
    case 3:
        Scene24_cue_start((u8 *)scene);
        scene->step++;
    case 4:
        if (Screen_fade_state == 0 && (*scene->script == 0xFF || Sce_skip_check())) {
            Screen_fade_start(10);
            scene->step++;
        }
    case 5:
        Scene24_cue_run(scene);
        ((void (*)(void))Sce_camera_move)();
        Sce_cue_update();
        if (scene->step == 5 && Screen_fade_state == 0) {
            Area_change_state = 2;
            Area_change_stage_no = 0xD;
            Area_change_pos = 0x708;
            Area_change_pos_y = -0x81;
            Area_change_pos_z = 0x50;
            Area_change_heading = 0x800;
            Area_change_area_no = 0;
            Area_change_pos_from_list = 0;
            Area_change_fade_out = 0xFF;
            Area_change_fade_in = 2;
            scene->active = 0;
            Cd_xa_control(0, 1, 0);
            ((PLAYER_WORK *)player)->flags |= 1;
            Pl_control_return(Player_work);
            Sce_flag_on(0x54);
        }
        break;
    }
}

#include "stage_w5_copy_8010205c.h"
extern void (*Actor00_r4_script_tbl[])(u8 *);
void Actor00_r4_init(OBJ_WORK *);

/* Scene actor: set up on the first frame, keeps last frame's position and angles, then runs the routine
 * picked by its script byte (0xC). */
void Actor00_r4_main(ACTOR00_R4_WORK *actor) {
    if (actor->mode == 0) {
        Actor00_r4_init(actor);
        actor->mode++;
    }
    *(Pair_8010205C *)&actor->prev_x = *(Pair_8010205C *)&actor->x;
    *(Rect_8010205C *)&actor->prev_x_fixed = *(Rect_8010205C *)&actor->x_fixed;
    *(Pair_8010205C *)&actor->prev_pitch = *(Pair_8010205C *)&actor->pitch;
    Actor00_r4_script_tbl[actor->model_list](actor);
}

void Obj_model_set(void *, s32);
s32 Obj_ground_height_get(u8 *);

/* First frame of the scene actor: shows it, sets the model, scale 0x400 or 0x200 (byte 0xE) and one of two
 * colours (byte 0xF), and adds the floor height under it to its y. */
void Actor00_r4_init(OBJ_WORK *actor) {
    s32 floor;

    actor->pitch = 0;
    actor->roll = 0;
    actor->flags |= 2;
    Obj_model_set(actor, 0);
    if ((s8)actor->xE == 1) {
        *(s32 *)&actor->scale_x = 0x04000400;
        *(s32 *)&actor->scale_z = 0x400;
    } else {
        *(s32 *)&actor->scale_x = 0x02000200;
        *(s32 *)&actor->scale_z = 0x200;
    }
    if ((s8)actor->xF == 1) {
        actor->color = 0x318C;
    } else {
        actor->color = 0x4210;
    }
    actor->body_box = 0;
    floor = Obj_ground_height_get(actor);
    actor->y_fixed = (actor->y = (u16)actor->y + floor) << 16;
    actor->act = 0;
}

void Obj_anim_step(void *);

/* Script routine: plays animation number byte 0xD; no shadow. */
void Actor00_r4_script_stay(ACTOR00_R4_WORK *actor) {
    if (actor->act == 0) {
        Obj_anim_set(actor, (s32) actor->talk_no, 0);
        actor->act++;
        return;
    }
    Obj_anim_step(actor);
}

void Shadow_queue_obj(void *, s32, s32, s32);
void Obj_anim_step(void *);

/* Script routine: plays animation number byte 0xD in place, with a shadow sized by the scale. */
void Actor00_r4_script_stay_shadow(ACTOR00_R4_WORK *actor) {
    s32 radius;

    if (actor->act == 0) {
        Obj_anim_set(actor, (s32) actor->talk_no, 0);
        actor->act++;
    } else {
        Obj_anim_step(actor);
    }
    radius = 0x28;
    if (actor->scale_x == 0x400) {
        radius = 0x50;
    }
    Shadow_queue_obj(actor, radius, 0x200, 0);
}

void Shadow_queue_obj(void *, s32, s32, s32);
void Obj_anim_step(void *);
extern s32 Scene_cue_time;

/* Script routine: animates while the actor is slid by the cue time: toward -z for 20 frames, then toward +x
 * and -z up to frame 40. */
void Actor00_r4_script_slide_plus_x(ACTOR00_R4_WORK *actor) {
    if (Scene_cue_time < 0x14) {
        actor->z -= 3;
        actor->z_fixed += 0xFFFC6A7F;
    } else if (Scene_cue_time < 0x28) {
        actor->x++;
        actor->z--;
        actor->x_fixed += 0x19581;
        actor->z_fixed -= 0x19581;
    }
    if (actor->act == 0) {
        Obj_anim_set(actor, (s32) actor->talk_no, 0);
        actor->act++;
    } else {
        Obj_anim_step(actor);
    }
    Shadow_queue_obj(actor, 0x28, 0x200, 0);
}

void Obj_move_by_heading(void *, s32, s32, s32);
void Obj_anim_set(void *, s32, s32);

/* Script routine: animates and walks forward at 0x80. */
void Actor00_r4_script_walk(ACTOR00_R4_WORK *actor) {
    Obj_move_by_heading(actor, 0x80, 0, 0);
    if (actor->act == 0) {
        Obj_anim_set(actor, actor->talk_no, 0);
        actor->act++;
    } else {
        Obj_anim_step(actor);
    }
    Shadow_queue_obj(actor, 0x28, 0x200, 0);
}

void Shadow_queue_obj(void *, s32, s32, s32);
void Obj_anim_step(void *);

/* Script routine: animates while the actor is slid by the cue time: toward -x and -z for 20 frames, then
 * toward -z up to frame 40. */
void Actor00_r4_script_slide_minus_x(ACTOR00_R4_WORK *actor) {
    if (Scene_cue_time < 0x14) {
        actor->z -= 3;
        actor->z_fixed += 0xFFFC6A7F;
        actor->x -= 3;
        actor->x_fixed += 0xFFFC6A7F;
    } else if (Scene_cue_time < 0x28) {
        actor->z--;
        actor->z_fixed += 0xFFFE6A7F;
    }
    if (actor->act == 0) {
        Obj_anim_set(actor, (s32) actor->talk_no, 0);
        actor->act++;
    } else {
        Obj_anim_step(actor);
    }
    Shadow_queue_obj(actor, 0x50, 0x200, 0);
}

/* Script routine: animates; from cue frame 0x4C it also walks forward at 0x100. */
void Actor00_r4_script_walk_late(ACTOR00_R4_WORK *actor)
{
    if (Scene_cue_time >= 0x4C) {
        Obj_move_by_heading(actor, 0x100, 0, 0);
    }
    if (actor->act == 0) {
        Obj_anim_set(actor, actor->talk_no, 0);
        actor->act++;
    } else {
        Obj_anim_step(actor);
    }
    Shadow_queue_obj(actor, 0x50, 0x200, 0);
}

/* Script routine: animates, walks forward from cue frame 0x51 to 0x8A and changes to animation 0x13 at
 * frame 0x7D. */
void Actor00_r4_script_walk_pose(ACTOR00_R4_WORK *actor) {
    if (actor->act == 0) {
        Obj_anim_set(actor, actor->talk_no, 0);
        actor->act++;
    } else {
        if (Scene_cue_time > 0x50) {
            if (Scene_cue_time < 0x7D) {
                Obj_move_by_heading(actor, 0x80, 0, 0);
            } else if (Scene_cue_time < 0x8B) {
                Obj_move_by_heading(actor, 0x80, 0, 0);
                if (Scene_cue_time == 0x7D) {
                    Obj_anim_set(actor, 0x13, 0);
                    goto draw;
                }
            }
        }
        Obj_anim_step(actor);
    }
draw:
    Shadow_queue_obj(actor, 0x28, 0x200, 0);
}

/* Script routine: animates and walks forward at 0x40. */
void Actor00_r4_script_walk_slow(ACTOR00_R4_WORK *actor) {
    Obj_move_by_heading(actor, 0x40, 0, 0);
    if (actor->act == 0) {
        Obj_anim_set(actor, actor->talk_no, 0);
        actor->act++;
    } else {
        Obj_anim_step(actor);
    }
    Shadow_queue_obj(actor, 0x28, 0x200, 0);
}

/* Init of a scene actor: sets the model, animation 0, scale 0x200 and colour, goes to mode 1 and runs it at
 * once. */
void Actor00_r22_init(OBJ_WORK *arg0) {
    OBJ_WORK *work = arg0;

    Obj_model_set(work, 0);
    Obj_anim_set(work, 0, 0);
    *(s32 *)&work->scale_x = 0x02000200;
    *(s32 *)&work->scale_z = 0x42100200;
    work->mode++;
    Actor00_r22_play(work);
}

/* Starts animation 0 once and lets it run. */
void Actor00_r22_act0(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 0, 0);
        actor->step++;
    }
}

void Obj_anim_set(void *, s32, s32);

/* On the first step starts animation 1; after that does nothing. */
void Actor00_r22_act1(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 1, 0);
        actor->step++;
    }
}

/* On the first step, sets face 9 and byte 0x100 to 0xC (use unknown) and starts animation 2. */
void Actor00_r22_act2(ACTOR00_R22_WORK *actor) {
    if (actor->step == 0) {
        actor->face_no = 9;
        actor->part2_mesh = 0xC;
        Obj_anim_set(actor, 2, 0);
        actor->step++;
    }
}

/* On the first step, sets face 9 and starts animation 3. */
void Actor00_r22_act3(ACTOR00_R22_WORK *actor) {
    if (actor->step == 0) {
        actor->face_no = 9;
        Obj_anim_set(actor, 3, 0);
        actor->step++;
    }
}

/* On the first step, starts animation 4 and advances. */
void Actor00_r22_act4(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 4, 0);
        actor->step++;
    }
}

/* On the first step starts animation 5; after that does nothing. */
void Actor00_r22_act5(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 5, 0);
        actor->step++;
    }
}

/* On the first step starts animation 6; after that does nothing. */
void Actor00_r22_act6(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 6, 0);
        actor->step++;
    }
}

/* On the first step starts animation 7; after that does nothing. */
void Actor00_r22_act7(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 7, 0);
        actor->step++;
    }
}

/* On the first step starts animation 8; after that does nothing. */
void Actor00_r22_act8(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 8, 0);
        actor->step++;
    }
}

void Vec_fixed_to_short(void *, void *);
void Obj_anim_step(void *);
extern s32 (*Actor00_r22_act_tbl[])();

/* Play: runs the action, rounds the position and steps the animation unless a scene holds it (byte 0xC). */
void Actor00_r22_play(OBJ_WORK *actor) {
    Actor00_r22_act_tbl[actor->act]();
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
    if ((s8)actor->xC == 0) {
        Obj_anim_step(actor);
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
 * These bodies recur across the whole game -- Actor00_r22_free alone has 144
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
s32  MojiTaskKill();

/* Trap mode 2: frees the actor. */
void Actor00_r22_free(void) {
    ((void (*)())Actor_free)();
}

/* Entry: runs the mode routine. */
void Actor00_r22_main(OBJ_WORK *obj) {
    Actor00_r22_mode_tbl[obj->mode](obj);
}

/* Runs the routine for the variant byte. */
void Actor0B_r10_main(OBJ_WORK *obj) {
    Actor0B_r10_variant_tbl[obj->variant](obj);
}

#include "stage_kept_transform.h"

void Obj_model_set(void *, s32);

/* Variant 0 of this actor: sets it up once (shown, scale 0x200, animation 0), then each frame keeps the
 * last position and angles and animates it. */
void Actor0B_r10_v0_run(OBJ_WORK *actor) {
    if (actor->mode == 0) {
        actor->flags |= 2;
        Obj_model_set(actor, 0);
        *(s32 *)&actor->scale_x = 0x02000200;
        *(s32 *)&actor->scale_z = 0x200;
        actor->color = 0x4210;
        Obj_anim_set(actor, 0, 0);
        actor->mode++;
    } else {
        *(KeptPos *)&actor->prev_x = *(KeptPos *)&actor->x;
        *(KeptFixed *)&actor->prev_x_fixed = *(KeptFixed *)&actor->x_fixed;
        *(KeptPos *)&actor->prev_pitch = *(KeptPos *)&actor->pitch;
        Obj_anim_step(actor);
    }
}

/* Init of a scene actor: sets the model, animation 0, scale 0x200 and colour, goes to mode 1 and runs it at
 * once. */
void Actor0B_r22_init(OBJ_WORK *arg0) {
    OBJ_WORK *work = arg0;

    Obj_model_set(work, 0);
    Obj_anim_set(work, 0, 0);
    *(s32 *)&work->scale_x = 0x02000200;
    *(s32 *)&work->scale_z = 0x42100200;
    work->mode++;
    Actor0B_r22_play(work);
}

/* Starts animation 0 once and lets it run. */
void Actor0B_r22_act0(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 0, 0);
        actor->step++;
    }
}

extern s32 (*Actor0B_r22_act_tbl[])();

/* Play: runs the action, rounds the position and steps the animation. */
void Actor0B_r22_play(OBJ_WORK *actor) {
    Actor0B_r22_act_tbl[actor->act]();
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
    Obj_anim_step(actor);
}

void Big_actor_free();

/* Mode 2: gives the slot back with Big_actor_free. That is right for a big actor only: for a record of the
   smaller actor pool it clears the in-use byte but marks no slot, so the slot stays taken until the whole pool
   is freed or cleared. */
void Actor0B_r22_mode2(void) {
    Big_actor_free();
}

/* Entry: runs the mode routine. */
void Actor0B_r22_main(OBJ_WORK *obj) {
    Actor0B_r22_mode_tbl[obj->mode](obj);
}

#include "stage_pose_80102d84.h"

/* A scene's standing actor: on the first frame sets it up with animation 0x13 and adds the floor height to
 * its y; then keeps the last position and angles and animates it. Queues a shadow every frame. */
void Actor28_r10_main(OBJ_WORK *actor) {
    Actor_80102D84 *self = (Actor_80102D84 *)actor;

    if (self->routine == 0) {
        self->flags |= 2;
        Obj_model_set(self, 0);
        *(s32 *)&actor->scale_x = 0x02000200;
        *(s32 *)&actor->scale_z = 0x200;
        self->tint = 0x4210;
        actor->body_box = 0;
        self->pos.y += Obj_ground_height_get(actor);
        self->fixed.y = (u16)self->pos.y << 16;
        Obj_anim_set(self, 0x13, 0);
        self->routine++;
    } else {
        self->prevPos = self->pos;
        self->prevFixed = self->fixed;
        self->prevRot = self->rot;
        Obj_anim_step(self);
    }
    Shadow_queue_obj(self, 0x30, 0x200, 0);
}

typedef struct { s16 x, y, z, pad; } Vec_80102EA8;
typedef struct { s32 x, y, z, pad; } Fix_80102EA8;
typedef struct {
    u8 flags, x1, kind, x3;
    u8 pad4[4];
    u8 routine;
    u8 pad9[0x14 - 9];
    Vec_80102EA8 pos;
    Fix_80102EA8 fixed;
    Vec_80102EA8 prevPos;
    Fix_80102EA8 prevFixed;
    u8 pad44[0x54 - 0x44];
    Vec_80102EA8 rot, prevRot;
} Actor_80102EA8;

/* A scene's standing actor: on the first frame sets it up with animation 0 and adds the floor height to its
 * y; then keeps the last position and angles and animates it. Queues a shadow every frame. */
void Actor2B_r10_main(Actor_80102EA8 *actor) {
    if (actor->routine == 0) {
        actor->flags |= 2;
        Obj_model_set(actor, 0);
        *(s32 *)((u8 *)actor + 0x158) = 0x2000200;
        *(s32 *)((u8 *)actor + 0x15C) = 0x200;
        *(u16 *)((u8 *)actor + 0x15E) = 0x4210;
        *(s32 *)((u8 *)actor + 0x78) = 0;
        actor->pos.y += Obj_ground_height_get((u8 *)actor);
        actor->fixed.y = actor->pos.y << 16;
        Obj_anim_set(actor, 0, 0);
        actor->routine++;
    } else {
        actor->prevPos = actor->pos;
        actor->prevFixed = actor->fixed;
        actor->prevRot = actor->rot;
        Obj_anim_step(actor);
    }
    Shadow_queue_obj(actor, 0x30, 0x200, 0);
}

/* Init of a scene actor: sets the model, animation 0, scale 0x200 and colour, goes to mode 1 and runs it at
 * once. */
void Actor2B_r22_init(OBJ_WORK *arg0) {
    OBJ_WORK *work = arg0;

    Obj_model_set(work, 0);
    Obj_anim_set(work, 0, 0);
    *(s32 *)&work->scale_x = 0x02000200;
    *(s32 *)&work->scale_z = 0x42100200;
    work->mode++;
    Actor2B_r22_play(work);
}

/* Starts animation 0 once and lets it run. */
void Actor2B_r22_act0(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 0, 0);
        actor->step++;
    }
}

extern s32 (*Actor2B_r22_act_tbl[])();

/* Play: runs the action, rounds the position and steps the animation. */
void Actor2B_r22_play(OBJ_WORK *actor) {
    Actor2B_r22_act_tbl[actor->act]();
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
    Obj_anim_step(actor);
}

void Big_actor_free();

/* Mode 2: gives the slot back with Big_actor_free. That is right for a big actor only: for a record of the
   smaller actor pool it clears the in-use byte but marks no slot, so the slot stays taken until the whole pool
   is freed or cleared. */
void Actor2B_r22_mode2(void) {
    Big_actor_free();
}

/* Entry: runs the mode routine. */
void Actor2B_r22_main(OBJ_WORK *obj) {
    Actor2B_r22_mode_tbl[obj->mode](obj);
}

extern ScriptState Big_actor09_r22_face_a;

s32 Uv_cell_offset(s32, s32, s32, s32);
void Model_part_uv_copy(void *, s32, s32);

/* Restarts the frame count of the first texture animation and shows its current cell: model part 0x0F takes
 * the texture coordinates of part 0x10, moved to the cell. */
void Big_actor09_r22_face_a_set(OBJ_WORK *actor) {
    s32 offset;

    Big_actor09_r22_face_a.frame = 0;
    offset = Uv_cell_offset(*Big_actor09_r22_face_a.entry, 0x33, 0x37, 5);
    Model_part_uv_copy(actor->model, 0x10000F, offset);
}

extern ScriptState Big_actor09_r22_face_b;

/* Restarts the frame count of the second texture animation and shows its current cell: model part 0x11
 * takes the texture coordinates of part 0x12, moved to the cell. */
void Big_actor09_r22_face_b_set(OBJ_WORK *actor) {
    s32 offset;

    Big_actor09_r22_face_b.frame = 0;
    offset = Uv_cell_offset(*Big_actor09_r22_face_b.entry, 0x33, 0x37, 5);
    Model_part_uv_copy(actor->model, 0x120011, offset);
}

typedef struct { s16 value, frames; } Entry_801031F0;

#define FRAMES_801031F0(track) (((Entry_801031F0 *)(track).entry)->frames)

/* One frame of two texture animations (lists of cell and frame count). A negative count jumps back in the
 * list, zero stops, otherwise the cell stays that many frames. */
void Big_actor09_r22_face_step(void *actor) {
    if (FRAMES_801031F0(Big_actor09_r22_face_a) != 0) {
        if (FRAMES_801031F0(Big_actor09_r22_face_a) < 0) {
            Big_actor09_r22_face_a.entry += FRAMES_801031F0(Big_actor09_r22_face_a) * 4;
            ((void (*)(void *))Big_actor09_r22_face_a_set)(actor);
        } else if (++Big_actor09_r22_face_a.frame == FRAMES_801031F0(Big_actor09_r22_face_a)) {
            Big_actor09_r22_face_a.entry += 4;
            ((void (*)(void *))Big_actor09_r22_face_a_set)(actor);
        }
    }
    if (FRAMES_801031F0(Big_actor09_r22_face_b) != 0) {
        if (FRAMES_801031F0(Big_actor09_r22_face_b) < 0) {
            Big_actor09_r22_face_b.entry += FRAMES_801031F0(Big_actor09_r22_face_b) * 4;
            ((void (*)(void *))Big_actor09_r22_face_b_set)(actor);
        } else if (++Big_actor09_r22_face_b.frame == FRAMES_801031F0(Big_actor09_r22_face_b)) {
            Big_actor09_r22_face_b.entry += 4;
            ((void (*)(void *))Big_actor09_r22_face_b_set)(actor);
        }
    }
}
#undef FRAMES_801031F0

struct SCENE_WORK;
extern struct SCENE_WORK Scene_work;
extern FaceCue *Big_actor09_r22_face_a_cue, *Big_actor09_r22_face_b_cue;
extern u8 *Big_actor09_r22_face_a_list_tbl[], *Big_actor09_r22_face_b_list_tbl[];
extern ScriptState Big_actor09_r22_face_a, Big_actor09_r22_face_b;
void Big_actor09_r22_face_step(void *);

/* When the next cue of either texture animation is due (scene shot and part, and time in the part), starts
 * that list; then steps both animations. A shot byte of 0xFF ends a cue list. */
void Big_actor09_r22_face_cue_run(void *actor) {
    CueScene *scene = (CueScene *)&Scene_work;

    if (*(u8 *)&Big_actor09_r22_face_a_cue->scene != 0xFF && Big_actor09_r22_face_a_cue->scene == scene->scene &&
        Big_actor09_r22_face_a_cue->time == scene->time) {
        Big_actor09_r22_face_a.entry = Big_actor09_r22_face_a_list_tbl[Big_actor09_r22_face_a_cue->frames];
        Big_actor09_r22_face_a_set(actor);
        Big_actor09_r22_face_a_cue++;
    }
    if (*(u8 *)&Big_actor09_r22_face_b_cue->scene != 0xFF && Big_actor09_r22_face_b_cue->scene == scene->scene &&
        Big_actor09_r22_face_b_cue->time == scene->time) {
        Big_actor09_r22_face_b.entry = Big_actor09_r22_face_b_list_tbl[Big_actor09_r22_face_b_cue->frames];
        Big_actor09_r22_face_b_set(actor);
        Big_actor09_r22_face_b_cue++;
    }
    Big_actor09_r22_face_step(actor);
}

extern FaceCue Big_actor09_r22_face_a_cue_tbl[];
extern FaceCue Big_actor09_r22_face_b_cue_tbl[];
extern FaceCue Big_actor09_r22_face_a_phase6_cue_tbl[];
extern FaceCue Big_actor09_r22_face_b_phase6_cue_tbl[];

/* Init: sets the model, animation 0, scale 0x200 and colour, picks the two texture cue lists by story phase
 * (6 has its own), then goes to mode 1 and runs it. */
void Big_actor09_r22_init(OBJ_WORK *actor) {
    Obj_model_set(actor, 0);
    Obj_anim_set(actor, 0, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x42100200;
    if (Game_story_phase == 6) {
        Big_actor09_r22_face_a_cue = Big_actor09_r22_face_a_phase6_cue_tbl;
        Big_actor09_r22_face_b_cue = Big_actor09_r22_face_b_phase6_cue_tbl;
    } else {
        Big_actor09_r22_face_a_cue = Big_actor09_r22_face_a_cue_tbl;
        Big_actor09_r22_face_b_cue = Big_actor09_r22_face_b_cue_tbl;
    }
    actor->mode++;
    Big_actor09_r22_play(actor);
}

/* Starts animation 0 once and lets it run. */
void Big_actor09_r22_act0(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 0, 0);
        actor->step++;
    }
}

/* On the first step starts animation 1; after that does nothing. */
void Big_actor09_r22_act1(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 1, 0);
        actor->step++;
    }
}

/* On the first step starts animation 1; after that does nothing. */
void Big_actor09_r22_act2(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 1, 0);
        actor->step++;
    }
}

/* On the first step, starts animation 2 and advances. */
void Big_actor09_r22_act3(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 2, 0);
        actor->step++;
    }
}

/* On the first step, starts animation 3 and advances. */
void Big_actor09_r22_act4(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 3, 0);
        actor->step++;
    }
}

/* On the first step, starts animation 4 and advances. */
void Big_actor09_r22_act5(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 4, 0);
        actor->step++;
    }
}

/* On the first step starts animation 5; after that does nothing. */
void Big_actor09_r22_act6(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 5, 0);
        actor->step++;
    }
}

/* On the first step starts animation 6; after that does nothing. */
void Big_actor09_r22_act7(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 6, 0);
        actor->step++;
    }
}

void Vec_fixed_to_short(void *, void *);
void Obj_anim_step(void *);
extern s32 (*Big_actor09_r22_act_tbl[])();

/* Play: runs the action, rounds the position, animates unless held (byte 0xC) and runs the texture cues. */
void Big_actor09_r22_play(OBJ_WORK *actor) {
    Big_actor09_r22_act_tbl[actor->act]();
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
    if ((s8)actor->xC == 0) {
        Obj_anim_step(actor);
    }
    Big_actor09_r22_face_cue_run(actor);
}

void Big_actor_free();

/* Mode 2: gives the slot back with Big_actor_free. That is right for a big actor only: for a record of the
   smaller actor pool it clears the in-use byte but marks no slot, so the slot stays taken until the whole pool
   is freed or cleared. */
void Big_actor09_r22_free(void) {
    Big_actor_free();
}

/* Entry: runs the mode routine. */
void Big_actor09_r22_main(OBJ_WORK *obj) {
    Big_actor09_r22_mode_tbl[obj->mode](obj);
}

#include "stage_pos_10384c.h"
extern u8 Scene_shot;
extern u8 Scene_part;
void Big_actor0B_r10_face_set();
void Big_actor0B_r10_face_step();

/* A scene's actor with an animated face: sets up once, changes its face lists at set frames of shot 4 and
 * steps them every frame. */
void Big_actor0B_r10_main(OBJ_WORK *actor) {
    u8 *face = (u8 *)actor + 0x4E0;
    s32 y;

    if (actor->mode == 0) {
        actor->flags |= 2;
        Obj_model_set(actor, 0);
        *(s32 *)&actor->scale_x = 0x02000200;
        *(s32 *)&actor->scale_z = 0x200;
        actor->color = 0x4210;
        actor->body_box = 0;
        y = (u16)actor->y + Obj_ground_height_get(actor);
        actor->y = y;
        actor->y_fixed = y << 16;
        Obj_anim_set(actor, 0, 0);
        Big_actor0B_r10_face_set(actor, face, 0);
        actor->mode++;
    } else {
        *(Pos10384C *)&actor->prev_x = *(Pos10384C *)&actor->x;
        *(Long10384C *)&actor->prev_x_fixed = *(Long10384C *)&actor->x_fixed;
        *(Pos10384C *)&actor->prev_pitch = *(Pos10384C *)&actor->pitch;
        if (Scene_shot == 4) {
            if (Scene_part == 1) {
                if (Scene_cue_time == 0xA) {
                    Big_actor0B_r10_face_set(actor, face, 2);
                } else if (Scene_cue_time == 0x5A) {
                    Big_actor0B_r10_face_set(actor, face, 0);
                }
            } else if (Scene_part == 2) {
                if (Scene_cue_time == 1) {
                    Big_actor0B_r10_face_set(actor, face, 2);
                } else if (Scene_cue_time == 0x32) {
                    Big_actor0B_r10_face_set(actor, face, 1);
                }
            }
        }
        Obj_anim_step(actor);
    }
    Big_actor0B_r10_face_step(actor, face);
}

extern s32 Big_actor0B_r10_face_a_tbl[];
extern s32 Big_actor0B_r10_face_b_tbl[];

/* Restarts both face animations with the pair of frame lists picked by `index`. */
void Big_actor0B_r10_face_set(s32 unused, FACE_LISTS_BARE *face, s32 index) {
    face->face_a_index = 0;
    face->face_a_frame = 0;
    face->face_b_index = 0;
    face->face_b_frame = 0;
    ((s8 *)face)[0xC] = -1;
    ((s8 *)face)[9] = -1;
    face->face_a_list = Big_actor0B_r10_face_a_tbl[index];
    face->face_b_list = Big_actor0B_r10_face_b_tbl[index];
}

/* One frame of the two face animations (0x7E holds, 0x7F restarts a list); a changed frame copies that
 * cell onto model part 0x10 or 0x12. */
void Big_actor0B_r10_face_step(OBJ_WORK *actor, SmallFaceAnim *face) {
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

extern ScriptState Big_actor0B_r22_face_a;

/* Restarts the frame count of the first texture animation and shows its current cell: model part 0x10 takes
 * the texture coordinates of part 0x11, moved to the cell. */
void Big_actor0B_r22_face_a_set(OBJ_WORK *actor) {
    s32 offset;

    Big_actor0B_r22_face_a.frame = 0;
    offset = Uv_cell_offset(*Big_actor0B_r22_face_a.entry, 0x2A, 0x40, 6);
    Model_part_uv_copy(actor->model, 0x110010, offset);
}

extern ScriptState Big_actor0B_r22_face_b;

/* Restarts the frame count of the second texture animation and shows its current cell: model part 0x12
 * takes the texture coordinates of part 0x13, moved to the cell. */
void Big_actor0B_r22_face_b_set(OBJ_WORK *actor) {
    s32 offset;

    Big_actor0B_r22_face_b.frame = 0;
    offset = Uv_cell_offset(*Big_actor0B_r22_face_b.entry, 0x2A, 0x40, 6);
    Model_part_uv_copy(actor->model, 0x130012, offset);
}

typedef struct { s16 value, frames; } Entry_80103C6C;

#define FRAMES_80103C6C(track) (((Entry_80103C6C *)(track).entry)->frames)

/* One frame of two texture animations (lists of cell and frame count). A negative count jumps back in the
 * list, zero stops, otherwise the cell stays that many frames. */
void Big_actor0B_r22_face_step(void *actor) {
    if (FRAMES_80103C6C(Big_actor0B_r22_face_a) != 0) {
        if (FRAMES_80103C6C(Big_actor0B_r22_face_a) < 0) {
            Big_actor0B_r22_face_a.entry += FRAMES_80103C6C(Big_actor0B_r22_face_a) * 4;
            ((void (*)(void *))Big_actor0B_r22_face_a_set)(actor);
        } else if (++Big_actor0B_r22_face_a.frame == FRAMES_80103C6C(Big_actor0B_r22_face_a)) {
            Big_actor0B_r22_face_a.entry += 4;
            ((void (*)(void *))Big_actor0B_r22_face_a_set)(actor);
        }
    }
    if (FRAMES_80103C6C(Big_actor0B_r22_face_b) != 0) {
        if (FRAMES_80103C6C(Big_actor0B_r22_face_b) < 0) {
            Big_actor0B_r22_face_b.entry += FRAMES_80103C6C(Big_actor0B_r22_face_b) * 4;
            ((void (*)(void *))Big_actor0B_r22_face_b_set)(actor);
        } else if (++Big_actor0B_r22_face_b.frame == FRAMES_80103C6C(Big_actor0B_r22_face_b)) {
            Big_actor0B_r22_face_b.entry += 4;
            ((void (*)(void *))Big_actor0B_r22_face_b_set)(actor);
        }
    }
}
#undef FRAMES_80103C6C

struct SCENE_WORK;
extern struct SCENE_WORK Scene_work;
extern FaceCue *Big_actor0B_r22_face_a_cue, *Big_actor0B_r22_face_b_cue;
extern u8 *Big_actor0B_r22_face_a_list_tbl[], *Big_actor0B_r22_face_b_list_tbl[];
extern ScriptState Big_actor0B_r22_face_a, Big_actor0B_r22_face_b;
void Big_actor0B_r22_face_step(void *);

/* When the next cue of either texture animation is due (scene shot and part, and time in the part), starts
 * that list; then steps both animations. A shot byte of 0xFF ends a cue list. */
void Big_actor0B_r22_face_cue_run(void *actor) {
    CueScene *scene = (CueScene *)&Scene_work;

    if (*(u8 *)&Big_actor0B_r22_face_a_cue->scene != 0xFF && Big_actor0B_r22_face_a_cue->scene == scene->scene &&
        Big_actor0B_r22_face_a_cue->time == scene->time) {
        Big_actor0B_r22_face_a.entry = Big_actor0B_r22_face_a_list_tbl[Big_actor0B_r22_face_a_cue->frames];
        Big_actor0B_r22_face_a_set(actor);
        Big_actor0B_r22_face_a_cue++;
    }
    if (*(u8 *)&Big_actor0B_r22_face_b_cue->scene != 0xFF && Big_actor0B_r22_face_b_cue->scene == scene->scene &&
        Big_actor0B_r22_face_b_cue->time == scene->time) {
        Big_actor0B_r22_face_b.entry = Big_actor0B_r22_face_b_list_tbl[Big_actor0B_r22_face_b_cue->frames];
        Big_actor0B_r22_face_b_set(actor);
        Big_actor0B_r22_face_b_cue++;
    }
    Big_actor0B_r22_face_step(actor);
}

extern FaceCue Big_actor0B_r22_face_a_cue_tbl[];
extern FaceCue Big_actor0B_r22_face_b_cue_tbl[];
extern FaceCue Big_actor0B_r22_face_phase6_cue_tbl[];
void Big_actor0B_r22_play(OBJ_WORK *arg0);

/* Init: sets the model, animation 0, scale 0x200 and colour, picks the texture cue lists by story phase
 * (in phase 6 both animations take the same list), then goes to mode 1 and runs it. */
void Big_actor0B_r22_init(OBJ_WORK *actor) {
    Obj_model_set(actor, 0);
    Obj_anim_set(actor, 0, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x42100200;
    if (Game_story_phase == 6) {
        Big_actor0B_r22_face_a_cue = Big_actor0B_r22_face_phase6_cue_tbl;
        Big_actor0B_r22_face_b_cue = Big_actor0B_r22_face_phase6_cue_tbl;
    } else {
        Big_actor0B_r22_face_a_cue = Big_actor0B_r22_face_a_cue_tbl;
        Big_actor0B_r22_face_b_cue = Big_actor0B_r22_face_b_cue_tbl;
    }
    actor->mode++;
    Big_actor0B_r22_play(actor);
}

/* Starts animation 0 once and lets it run. */
void Big_actor0B_r22_act0(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 0, 0);
        actor->step++;
    }
}

/* On the first step starts animation 1; after that does nothing. */
void Big_actor0B_r22_act1(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 1, 0);
        actor->step++;
    }
}

/* On the first step, starts animation 2 and advances. */
void Big_actor0B_r22_act2(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 2, 0);
        actor->step++;
    }
}

/* On the first step, starts animation 3 and advances. */
void Big_actor0B_r22_act3(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 3, 0);
        actor->step++;
    }
}

/* On the first step, starts animation 4 and advances. */
void Big_actor0B_r22_act4(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 4, 0);
        actor->step++;
    }
}

/* On the first step starts animation 5; after that does nothing. */
void Big_actor0B_r22_act5(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 5, 0);
        actor->step++;
    }
}

/* On the first step starts animation 1; after that does nothing. */
void Big_actor0B_r22_act6(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 1, 0);
        actor->step++;
    }
}

/* On the first step, starts animation 2 and advances. */
void Big_actor0B_r22_act7(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 2, 0);
        actor->step++;
    }
}

/* On the first step, starts animation 3 and advances. */
void Big_actor0B_r22_act8(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 3, 0);
        actor->step++;
    }
}

/* On the first step, starts animation 4 and advances. */
void Big_actor0B_r22_act9(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 4, 0);
        actor->step++;
    }
}

/* On the first step starts animation 5; after that does nothing. */
void Big_actor0B_r22_act10(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 5, 0);
        actor->step++;
    }
}

/* On the first step starts animation 6; after that does nothing. */
void Big_actor0B_r22_act11(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 6, 0);
        actor->step++;
    }
}

void Vec_fixed_to_short(void *, void *);
void Obj_anim_step(void *);
extern s32 (*Big_actor0B_r22_act_tbl[])();

/* Play: runs the action, rounds the position, animates unless held (byte 0xC) and runs the texture cues. */
void Big_actor0B_r22_play(OBJ_WORK *actor) {
    Big_actor0B_r22_act_tbl[actor->act]();
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
    if ((s8)actor->xC == 0) {
        Obj_anim_step(actor);
    }
    Big_actor0B_r22_face_cue_run(actor);
}

void Big_actor_free();

/* Mode 2: gives the slot back with Big_actor_free. That is right for a big actor only: for a record of the
   smaller actor pool it clears the in-use byte but marks no slot, so the slot stays taken until the whole pool
   is freed or cleared. */
void Big_actor0B_r22_free(void) {
    Big_actor_free();
}

/* Entry: runs the mode routine. */
void Big_actor0B_r22_main(OBJ_WORK *obj) {
    Big_actor0B_r22_mode_tbl[obj->mode](obj);
}

/* Does nothing. */
void Small_obj14_act0(void) {
}

/* Action 1: flies the object in x and y while its angle at 0x44 rocks by 0x40 a frame: up to 0xC0, a
 * 5-frame pause, down to -0xC0, then at once from 0 again. Past x 0x180 it goes back to action 0. Nothing sets
 * step 4, a second pause: the way down sets the timer for it but goes to step 0. */
void Small_obj14_act_fly(void *arg) {
    typedef struct {
        u8 pad0[0x9];
        u8 active, step, timer;
        s16 pitch, turn;
        u8 pad10[0x38 - 0x10];
        s16 x, y;
        u8 pad3C[0x44 - 0x3C];
        s16 swing;
    } Actor_801043F8;
    Actor_801043F8 *actor = arg;

    switch (actor->step) {
    case 0:
        actor->swing = 0;
        actor->pitch = 0;
        actor->turn = 0xC00;
        actor->step++;
        /* fall through */
    case 1:
        actor->swing += 0x40;
        if (actor->swing >= 0xC0) {
            actor->timer = 5;
            actor->step++;
        }
        break;
    case 2:
        if (--actor->timer == 0) {
            actor->step++;
        }
        break;
    case 3:
        actor->swing -= 0x40;
        if (actor->swing < -0xBF) {
            actor->step = 0;
            actor->timer = 5;
        }
        break;
    case 4:
        if (--actor->timer == 0) {
            actor->step = 1;
        }
        break;
    }
    actor->x += 5;
    actor->y++;
    if (actor->x > 0x180) {
        actor->active = 0;
    }
}

/* Action 2: turns the object on two axes by fixed steps. */
void Small_obj14_act_spin(SMALL_OBJ14_WORK *object) {
    object->spin_pitch += 0x18;
    object->spin_heading += 0x14;
}

extern void (*Small_obj14_act_tbl[])(u8 *);
void MulMatrix(void *, void *);
void RotMatrix(void *, void *);
void ScaleMatrix(void *, void *);
/* A small object a scene sends about: set up on the first frame, then runs its action and rebuilds its
 * matrix from the angles, at scale 0x200 (0x100 in action 2). */
void Small_obj14_main(SMALL_OBJ14_WORK *object) {
    s32 scale[4];
    s16 angles[4];
    s32 rotation[8];
    u8 code[8];

    if (object->mode == 0) {
        object->flags |= 6;
        code[0] = 0;
        Obj_model_set(object, (s32)code);
        object->color = 0x808080;
        *(s16 *)&object->examine_box = 0;
        object->spin_pitch = 0;
        object->spin_heading = 0xC00;
        object->spin_roll = 0;
        object->unk_46 = 0;
        object->mode++;
    } else {
        Small_obj14_act_tbl[object->act](object);
    }
    object->rotation[0] = 0x1000;
    object->rotation[2] = 0x1000;
    object->rotation[4] = 0x1000;
    object->rotation[1] = 0;
    object->rotation[3] = 0;
    object->matrix_x = 0;
    object->matrix_y = 0;
    object->matrix_z = 0;
    if (object->act == 2) {
        scale[0] = scale[1] = scale[2] = 0x100;
    } else {
        scale[0] = scale[1] = scale[2] = 0x200;
    }
    ScaleMatrix(object->rotation, scale);
    angles[0] = (u16)object->spin_pitch;
    angles[1] = (u16)object->spin_heading;
    angles[2] = (u16)object->spin_roll;
    rotation[0] = 0x1000;
    rotation[1] = 0;
    rotation[2] = 0x1000;
    rotation[3] = 0;
    rotation[4] = 0x1000;
    rotation[5] = 0;
    rotation[6] = 0;
    rotation[7] = 0;
    RotMatrix(angles, rotation);
    MulMatrix(object->rotation, rotation);
}

extern void (*Effect08_particle_tbl[])();
extern void (*Effect08_emitter_tbl[])();

/* Effect 0x08: byte 0xD says which table is used by variant (byte 3): 0 is an emitter, not
 * drawn; otherwise it is one of the drawn particles that an emitter made. */
void Effect08_main(EFFECT_WORK *work) {
    void (*handler)();

    if ((s8)work->xD == 0) {
        handler = Effect08_emitter_tbl[work->variant];
    } else {
        handler = Effect08_particle_tbl[work->variant];
    }
    handler();
}

/* Emitter, variant 0: every eighth frame starts a sprite of effect 0x08 at its position. */
void Effect08_v0_emit(EFFECT_WORK *emitter) {
    EFFECT_WORK *sprite;

    if (!(emitter->act & 7)) {
        sprite = Effect_alloc();
        if (sprite != 0) {
            sprite->flags = 3;
            sprite->kind = 8;
            sprite->xD = 1;
            sprite->variant = 0;
            sprite->xC = 0;
            sprite->xE = 0x14;
            sprite->z = (u16)emitter->z;
            sprite->x = (u16)emitter->x;
            sprite->y = (u16)emitter->y;
            sprite->sprite_texture = 0x3D48000E;
            sprite->sprite_color = 0x2E808080;
            sprite->sprite_u = 0x20;
            sprite->sprite_v = 0;
            sprite->sprite_size = (rand() & 7) + 0x10;
        }
    }
    emitter->act++;
}

/* Sprite, variant 0: drawn only in shot 1. Moves up and grows while its life (byte 0xE, 20 frames) runs
 * down, then frees itself. */
void Effect08_v0_run(EFFECT_WORK *sprite) {
    if (Scene_shot == 1) {
        sprite->flags |= 2;
    } else {
        sprite->flags &= 0xFD;
    }
    if ((s8)sprite->xE > 0) {
        switch ((s8)sprite->xE) {
        case 5:
        case 10:
        case 15:
            sprite->sprite_u += 0x20;
            break;
        }
        *(u16 *)&sprite->y = (u16)((u16)sprite->y - 1) - (s8)((s8)((u8 *)sprite)[0xE] / 3);
        *(u16 *)&sprite->sprite_size += (s8)((s8)((u8 *)sprite)[0xE] / 6) + 1;
        sprite->xE--;
    } else {
        Effect_free(sprite);
    }
}

/* Emitter, variant 1: every eighth frame starts a sprite of effect 0x08 near its position. */
void Effect08_v1_emit(EFFECT_WORK *emitter) {
    EFFECT_WORK *sprite;

    if (!(emitter->act & 7)) {
        sprite = Effect_alloc();
        if (sprite != NULL) {
            sprite->flags = 3;
            sprite->kind = 8;
            sprite->variant = 1;
            sprite->xC = 0;
            sprite->xD = 1;
            sprite->xE = 0x20;
            sprite->z = (u16)emitter->z + (rand() & 3);
            sprite->x = (u16)emitter->x + (rand() & 3);
            sprite->y = (u16)emitter->y;
            sprite->sprite_texture = 0x3D4E002E;
            sprite->sprite_color = 0x2E404040;
            sprite->sprite_u = 0x20;
            sprite->sprite_v = 0;
            sprite->sprite_size = (rand() & 3) + 0x12;
        }
    }
    emitter->act++;
}

/* Sprite, variant 1: drawn only in shot 3. Darkens and moves up (faster for the last 16 frames), then frees
 * itself. */
void Effect08_v1_run(EFFECT_WORK *sprite)
{
    if (Scene_shot == 3 && Scene_cue_time > 0) {
        sprite->flags |= 2;
    } else {
        sprite->flags &= 0xFD;
    }
    if ((s8)sprite->xE > 0) {
        sprite->sprite_color += 0xFFFDFDFE;
        if ((s8)sprite->xE >= 0x11) {
            sprite->y -= 1;
        } else {
            sprite->y -= 2;
        }
        sprite->xE--;
    } else {
        Effect_free(sprite);
    }
}

void Effect0D_v1_run(EFFECT0D_WORK *);
s32 rand();

/* Init of the drifting sprite: fade level 0, width 8, random byte 0x22; runs the first frame at once. */
void Effect0D_v1_init(EFFECT0D_WORK *sprite) {
    sprite->xD = 0;
    sprite->sprite_texture = 0x3D48002E;
    sprite->flags = (u8) (sprite->flags | 0x22);
    sprite->sprite_u = (s8) (((rand() & 3) << 5) + 0x20);
    sprite->sprite_v = 0;
    sprite->spin_angle = 0;
    sprite->size_fixed = 0x80000;
    sprite->sway_angle = 0;
    sprite->spin_fixed = 0;
    sprite->mode++;
    Effect0D_v1_run(sprite);
}

/* Drifting sprite: moves up, widens and turns while swaying in x; brightens for 32 frames, then dims and
 * goes to mode 2.
 * The original was probably plain double arithmetic, which calls the soft-float helpers. Our compiler
 * writes double constants wrongly, so each constant is given as the bits of the double. The tests of the
 * pointer do nothing: they only split the block, so that the constant is loaded ahead of the other
 * argument as in the original. */
void Effect0D_v1_run(EFFECT0D_WORK *arg) {
    s32 rsin();
    double func_80069630(s32);
    double func_80069870(double, long long);
    double func_80069038(double, long long);
    s32 func_80069530(double);
    EFFECT0D_WORK *sprite = arg;
    double value;
    long long amount;
    s32 sway;

    if (sprite->act == 0) {
        if (++*(s8 *)&sprite->xD == 0x20) {
            sprite->act++;
        }
    } else {
        if (--*(s8 *)&sprite->xD == 0) {
            sprite->mode++;
        }
    }
    value = func_80069630(sprite->pos_fixed_y);
    amount = 0x40C3333333333333LL; /* 9830.4 */
    if (sprite != NULL) {
        sway = 0;
    }
    sprite->pos_fixed_y = func_80069530(func_80069870(value, amount));
    value = func_80069630(sprite->size_fixed);
    amount = 0x40B999999999999ALL; /* 6553.6 */
    if (sprite != NULL) {
        sway = 0;
    }
    sprite->size_fixed = func_80069530(func_80069038(value, amount));
    value = func_80069630(sprite->spin_fixed);
    amount = 0x4060000000000000LL; /* 128.0 */
    if (sprite != NULL) {
        sway = 0;
    }
    sprite->spin_fixed = func_80069530(func_80069038(value, amount));
    sprite->sway_angle += 0x89;
    sway = rsin(sprite->sway_angle) << 4;
    sprite->x = (sprite->pos_fixed_x + sway) >> 16;
    sprite->y = sprite->pos_fixed_y >> 16;
    sprite->z = sprite->pos_fixed_z >> 16;
    sprite->sprite_size = sprite->size_fixed >> 16;
    sprite->sprite_color = (s8)sprite->xD * 0x10101 + 0x2E000000;
    sprite->spin_angle = sprite->spin_fixed >> 8;
}

/* Mode 1: frees the effect. */
void Effect0D_v1_free(void) {
    ((void (*)())Effect_free)();
}

s32 rand();

/* Init of the emitter: waits 30 to 37 frames before its first sprite. */
void Effect0D_v0_init(EFFECT_WORK *emitter) {
    emitter->xD = (s8) ((rand() & 7) + 0x1E);
    emitter->mode++;
}

/* Emitter: each time its count runs out, starts a variant 1 sprite at its position and draws a new count of
 * 30 to 37 frames. */
void Effect0D_v0_emit(EFFECT0D_WORK *emitter) {
    EFFECT0D_WORK *sprite;
    s32 count = emitter->xD - 1;

    emitter->xD = count;
    if ((count << 24) == 0) {
        sprite = Effect_alloc();
        if (sprite != NULL) {
            sprite->flags = 1;
            sprite->kind = 0xD;
            sprite->variant = 1;
            sprite->xC = 0xD;
            sprite->owner = emitter;
            sprite->enable |= 0x20;
            sprite->pos_fixed_x = emitter->x << 16;
            sprite->pos_fixed_y = emitter->y << 16;
            sprite->pos_fixed_z = emitter->z << 16;
        }
        emitter->xD = (rand() & 7) + 0x1E;
    }
}

/* Mode 1: frees the effect. */
void Effect0D_v0_free(void) {
    ((void (*)())Effect_free)();
}

extern void (*Effect0D_v0_mode_tbl[])();
extern void (*Effect0D_v1_mode_tbl[])();

/* Effect 0x0D: variant 0 is an emitter, any other the sprite it leaves; each has its own mode table. */
void Effect0D_main(EFFECT_WORK *actor) {
    void (*handler)();

    if (actor->variant == 0) {
        handler = Effect0D_v0_mode_tbl[actor->mode];
    } else {
        handler = Effect0D_v1_mode_tbl[actor->mode];
    }
    handler();
}

u8 *Effect_alloc(void);

/* Starts an emitter of effect 0x0D (variant 0) at a position; returns it, or 0 if no effect slot is free. */
u8 *Effect0D_spawn(u16 *pos) {
    EFFECT_WORK *effect = Effect_alloc();

    if (effect != 0) {
        effect->flags = 1;
        effect->kind = 0xD;
        effect->xC = 0xD;
        effect->x = pos[0];
        effect->y = pos[1];
        effect->z = pos[2];
        effect->variant = 0;
        effect->enable |= 0x20;
        return effect;
    }
    return 0;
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

