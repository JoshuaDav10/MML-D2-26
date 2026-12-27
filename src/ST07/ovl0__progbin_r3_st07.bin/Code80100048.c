#include "common.h"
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
extern void (*D_801066D0[])(u8 *);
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
extern s32 D_80105658[];
extern void *D_80105728[];
extern void *D_80105760[];
extern StageScreenEntry D_80105780[];
extern StageScreenPart D_801058C0[];
extern s32 D_80105B00[];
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

    Bg_init(D_80105658[*areaNo]);
    i = *areaNo;
    placements = D_80105728[i];
    STAGE_TEX_SLOT->w = Map_area_grids[i].w;
    STAGE_TEX_SLOT->h = Map_area_grids[i].h;
    STAGE_TEX_SLOT->x = Map_area_grids[i].x;
    STAGE_TEX_SLOT->y = Map_area_grids[i].y;
    STAGE_TEX_SLOT->right = STAGE_TEX_SLOT->w + STAGE_TEX_SLOT->x;
    STAGE_TEX_SLOT->bottom = STAGE_TEX_SLOT->h + STAGE_TEX_SLOT->y;
    STAGE_TEX_SLOT->data = Map_area_grids[i].data;
    STAGE_TEX_SLOT->buffer = 0x8015C000;
    STAGE_TEX_SLOT->table = D_80105760[i];
    Obj_list_create(placements, *(s8 *)&Area_change_pos_from_list);
    Area_look_load(&D_801058C0[D_80105B00[*areaNo]], &D_80105780[*areaNo]);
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
extern void (**D_80105B40[])(void *);
/* Runs the area's own routine, picked by story phase and then area, on the area
   routine's work record. */
void Stage_event_check(void) {
    D_80105B40[Game_story_phase][Game_area_no](&Sce_area_work);
}

M2C_UNK Sce_event_start(M2C_UNK);
extern s8 Game_start_flags;

/* Area routine of area 0: while bit 7 of Game_work+0x82 is set (the demonstration flag, a guess), starts
 * scene 0x0A once. */
void St07_area0_run(void *work) {
    if ((Game_start_flags & 0x80) && (M2C_FIELD(work, u8 *, 4) == 0)) {
        Sce_event_start(0xA);
        M2C_FIELD(work, u8 *, 4) = (u8) (M2C_FIELD(work, u8 *, 4) + 1);
    }
}

M2C_UNK Sce_event_start(M2C_UNK);
extern s8 Game_story_phase;

/* Area routine of area 5: starts scene 0x16 once, or scene 0x24 in story phase 6. */
void St07_area5_run(void *work) {
    M2C_UNK scene_no;

    if (M2C_FIELD(work, u8 *, 4) == 0) {
        scene_no = 0x16;
        if (Game_story_phase == 6) {
            scene_no = 0x24;
        }
        Sce_event_start(scene_no);
        M2C_FIELD(work, u8 *, 4) = (u8) (M2C_FIELD(work, u8 *, 4) + 1);
    }
}

/* Scene 0x0A: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene0A_main(u8 *scene) {
    Scene0A_step_tbl[scene[0x4]](scene);
}

void Sce_camera_start(s32, s32, s32);
void Sce_actor_spawn(void *);
M2C_UNK Sce_camera_move(u8);
M2C_UNK Sce_cue_update();
M2C_UNK Screen_fade_start(M2C_UNK);
extern u8 *Sce_camera_script;
extern u16 Pad_pressed;
extern volatile s32 Scene0A_frame_count;
extern u8 D_80105B8C[];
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
void Scene0A_step_start(u8 *scene) {
    s32 Cd_reading_check();
    void Cd_xa_play(s32);
    void Sce_cue_reset();
    extern Panel_8010036C Bg_layers[];
    extern PanelStart_8010036C D_80106124[];
    extern s16 D_800BBC26;
    extern s32 D_800BBC20;
    s32 i;

    switch (scene[5]) {
    case 0:
        Sce_camera_start(0, 0, 0);
        Sce_camera_script = Scene0A_start_camera_script;
        *(u8 **)(scene + 0xA4) = Scene0A_start_cue_tbl;
        scene[0xA] = 0x80;
        scene[0xB] = 0;
        *(s32 *)(scene + 0xC) = 0;
        Sce_actor_spawn(D_80105B8C);
        for (i = 0; i < 8; i++) {
            Bg_layers[i].flags = D_80106124[i].flags;
            Bg_layers[i].x = D_80106124[i].x;
            Bg_layers[i].y = D_80106124[i].y;
        }
        D_800BBC26 = 0xF0;
        D_800BBC20 = 0xF00000;
        Scene0A_frame_count = 0;
        Cd_xa_play(0x20000005);
        scene[5]++;
        break;
    case 1:
        (*(void (**)(u8 *))(*(u8 **)(scene + 0xA4) + 4))(scene);
        if (Cd_reading_check() != 0) {
            scene[5]++;
        }
        break;
    case 2:
        (*(void (**)(u8 *))(*(u8 **)(scene + 0xA4) + 4))(scene);
        if (scene[0xB] == 0xA) {
            Screen_fade_start(2);
        }
        if (scene[0xB] == 0x1E) {
            Sce_cue_reset();
            Sce_camera_script = Scene0A_camera_script;
            *(u8 **)(scene + 0xA4) = Scene0A_cue_tbl;
            scene[4] = 1;
            scene[5] = 0;
        }
        scene[0xB]++;
        break;
    }
    if (Pad_pressed & 8) {
        scene[0xA] |= 1;
    }
    ((void (*)(void))Sce_camera_move)();
    Sce_cue_update();
}

extern s16 Screen_fade_state;

/* Second step of the scene: after the fade-in, runs the cue routines until the cue list ends or Start is
 * pressed, then fades out and goes to step 2. */
void Scene0A_step_run(u8 *scene) {
    switch (scene[5]) {
    case 0:
        (*(void (**)(u8 *))(*(u8 **)(scene + 0xA4) + 4))(scene);
        if (Screen_fade_state == 0) {
            scene[0xA] &= 0x7F;
            scene[5]++;
        }
        break;
    case 1:
        if (scene[8] == 0xFF) {
            Screen_fade_start(0x14);
            scene[4] = 2;
            scene[5] = 0;
            scene[0xA] |= 0x80;
        } else {
            (*(void (**)(u8 *))(*(u8 **)(scene + 0xA4) + 4))(scene);
            if ((scene[0xA] & 1) && !(scene[0xA] & 0x80)) {
                Screen_fade_start(0xA);
                scene[4] = 2;
                scene[5] = 0;
            }
        }
        break;
    }
    if (Pad_pressed & 8) {
        scene[0xA] |= 1;
    }
    ((void (*)(void))Sce_camera_move)();
    Sce_cue_update();
}

#include "stage_byte_1006d8.h"
M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);
M2C_UNK Task_chain(M2C_UNK *);
M2C_UNK Cd_xa_control(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Sce_camera_move(u8);
M2C_UNK Draw_scale_1();
M2C_UNK Camera_reset();
extern u8 Code800133D8_work[];
extern M2C_UNK Title_task;
extern s16 Screen_fade_state;
extern s8 Title_step;
extern s8 Camera_mode;

/* Last step of the scene: once the fade is over, stops the XA sound, then clears bit 7 of Game_work+0x82,
 * ends the scene and hands the task over to Title_task. */
void Scene0A_step_end(u8 *scene) {
    switch (scene[5]) {
    case 0:
        if (Screen_fade_state == 0) {
            Obj_work_flag_change(0x56, 0x80);
            Draw_scale_1();
            Cd_xa_control(0, 1, 0);
            scene[5]++;
        }
        if ((scene[0xA] & 1) && !(scene[0xA] & 0x80)) {
            Sce_camera_move(scene[0xA]);
        }
        break;
    case 1:
        Camera_mode = 1;
        Camera_reset();
        ((Byte1006D8 *)&Game_start_flags)->value &= 0x7F;
        scene[0] = 0;
        Title_step = 0;
        Code800133D8_work[0]++;
        Task_chain(&Title_task);
        break;
    }
}

extern s8 D_800BBB00;
extern s8 D_800BBB70;
extern s8 D_800BBBA8;
extern s8 D_800BBBE0;
extern volatile s32 Scene0A_frame_count;

/* Scene cue routine: counts frames and, on the count 0xDE, turns background layers 2, 4, 5 and 6 off.
 * The count is not reset here. */
void Scene0A_cue_0_0(void) {
    if (Scene0A_frame_count == 0xDE) {
        D_800BBB00 = 0;
        D_800BBB70 = 0;
        D_800BBBA8 = 0;
        D_800BBBE0 = 0;
    }
    Scene0A_frame_count = Scene0A_frame_count + 1;
}

extern s8 Bg_layers;
extern s8 D_800BBAC8;
extern s8 D_800BBB38;
extern s8 D_800BBC18;

/* Scene cue routine: on the cue's first frame turns layer 0 off and layers 1, 3 and 7 on. */
void Scene0A_cue_0_1(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        Bg_layers = 0;
        D_800BBAC8 = 3;
        D_800BBB38 = 3;
        D_800BBC18 = 3;
    }
}

/* Scene cue routine: turns layers 3 and 7 off at once; at frame 0x82 starts four emitters of effect 0x08
 * (variant 0) in a row, with staggered first beats. */
void Scene0A_cue_0_2(u8 *scene) {
    s16 i = 0;

    if (*(s32 *)(scene + 0x10) == 0) {
        D_800BBB38 = 0;
        D_800BBC18 = 0;
    }
    if (*(s32 *)(scene + 0x10) == 0x82) {
        for (; i < 4; i++) {
            u8 *effect = Effect_alloc();

            effect[0] = 1;
            effect[2] = 8;
            *(s16 *)(effect + 0x1C) = -0x100;
            *(s16 *)(effect + 0x1E) = -0x2A0 - i * 32;
            *(s16 *)(effect + 0x20) = i * 63 + 0x118;
            effect[3] = 0;
            effect[0xC] = 0;
            effect[0xD] = 0;
            effect[9] = 6 - i * 2;
            effect[6] |= 0x20;
        }
    }
}

extern u8 D_80105BA0[];
void Sce_actor_spawn(void *);
void Actor_free(s32);
void Scene0A_area_change_seamless(u8 index);
/* Scene cue routine: on the first frame frees the slot 0 actor, turns layer 1 off, spawns three actors and
 * asks for a seamless change to area 1. */
void Scene0A_cue_1_0(u8 *scene) {
    s32 i;
    u8 *entry;

    if (*(s32 *)(scene + 0x10) == 0) {
        Actor_free(*(s32 *)(scene + 0x24));
        D_800BBAC8 = 0;
        for (i = 1, entry = D_80105BA0; i < 4; i++, entry += 0x14) {
            Sce_actor_spawn(entry);
        }
        Scene0A_area_change_seamless(1);
    }
}

#include "stage_w6_records.h"
extern W6Slot100B98 D_800A3B40[];
extern W6Scene100B98 D_80105BDC[];
u8 *Effect_alloc();
void Effect_free(void *);

/* Scene cue routine: on the first frame frees three slot actors and all effects, spawns three actors and
 * asks for area 2; at frame 0x82 starts two emitters of effect 0x08 (variant 1). */
void Scene0A_cue_2_0(u8 *scene) {
    s32 i;
    u8 *emitter;

    if (*(s32 *)(scene + 0x10) == 0) {
        for (i = 0; i < 3; i++) {
            Actor_free(*(s32 *)(scene + 0x24 + i * 4));
        }
        for (i = 0; i < 0x40; i++) {
            Effect_free(&D_800A3B40[i]);
        }
        for (i = 4; i < 7; i++) {
            Sce_actor_spawn(&D_80105BDC[i - 4]);
        }
        Scene0A_area_change_seamless(2);
    }
    if (*(s32 *)(scene + 0x10) == 0x82) {
        emitter = Effect_alloc();
        emitter[0] = 1;
        emitter[2] = 8;
        *(s16 *)(emitter + 0x1C) = -0x12;
        emitter[3] = 1;
        emitter[0xC] = 0;
        emitter[0xD] = 0;
        *(s16 *)(emitter + 0x1E) = -0x4F;
        *(s16 *)(emitter + 0x20) = 0xC8;
        emitter[9] = 8;
        emitter[6] |= 0x20;
        emitter = Effect_alloc();
        *(s16 *)(emitter + 0x1C) = 0x1C;
        emitter[0] = 1;
        emitter[2] = 8;
        emitter[3] = 1;
        emitter[0xC] = 0;
        emitter[0xD] = 0;
        *(s16 *)(emitter + 0x1E) = -0x4F;
        *(s16 *)(emitter + 0x20) = 0xC8;
        emitter[9] = 4;
        emitter[6] |= 0x20;
    }
}

extern u8 D_80105C18[];

/* Scene cue routine: on the first frame frees three slot actors, spawns five and asks for area 3. */
void Scene0A_cue_3_0(u8 *scene) {
    s32 i;
    u8 *entry;

    if (*(s32 *)(scene + 0x10) == 0) {
        for (i = 0; i < 3; i++) {
            Actor_free(((s32 *)(scene + 0x24))[i]);
        }
        for (i = 7, entry = D_80105C18; i < 0xC; i++, entry += 0x14) {
            Sce_actor_spawn(entry);
        }
        Scene0A_area_change_seamless(3);
    }
}

extern W6Scene100B98 D_80105C7C[];

/* Scene cue routine: on the first frame frees five slot actors and all effects, turns layer 0 on, spawns
 * three actors and asks for area 4. */
void Scene0A_cue_4_0(u8 *scene) {
    s32 i;

    if (*(s32 *)(scene + 0x10) == 0) {
        for (i = 0; i < 5; i++) {
            Actor_free(*(s32 *)(scene + 0x24 + i * 4));
        }
        for (i = 0; i < 0x40; i++) {
            Effect_free(&D_800A3B40[i]);
        }
        Bg_layers = 3;
        for (i = 0xC; i < 0xF; i++) {
            Sce_actor_spawn(&D_80105C7C[i - 0xC]);
        }
        Scene0A_area_change_seamless(4);
    }
}

#include "stage_w7_80100c4c.h"

extern Slot80100C4C D_80105CB8[];

/* Scene cue routine: on the first frame frees the actors of slots 0 to 2 and spawns fourteen scene objects. */
void Scene0A_cue_4_1(u8 *scene)
{
    s32 i;

    if (*(s32 *)(scene + 0x10) == 0) {
        Actor_free(*(s32 *)(scene + 0x24));
        Actor_free(*(s32 *)(scene + 0x28));
        Actor_free(*(s32 *)(scene + 0x2C));
        for (i = 0xF; i < 0x1D; i++) {
            Sce_actor_spawn(&D_80105CB8[i - 0xF]);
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
extern s16 D_800BBAB0;
extern s16 Bg_layer2_speed_x;
extern s16 D_800BBB90;
extern s16 D_800BBBC8;
extern s16 D_800BBC00;

/* Scene cue routine: on the first frame asks for area 7, shows the slot 0 actor, gives the actors of slots
 * 4 to 8 their actions, sets the scroll speed of five background layers and turns layers 0, 2, 4, 5, 6 on. */
void Scene16_cue_0_0(u8 *scene) {
    u8 *part;

    if (*(s32 *)(scene + 0x10) == 0) {
        Scene16_area_change_seamless(7);
        part = *(u8 **)(scene + 0x24);
        part[0] |= 2;
        part = *(u8 **)(scene + 0x34);
        part[9] = 1;
        part[0xA] = 0;
        part = *(u8 **)(scene + 0x38);
        part[9] = 2;
        part[0xA] = 0;
        part = *(u8 **)(scene + 0x3C);
        part[9] = 3;
        part[0xA] = 0;
        part = *(u8 **)(scene + 0x40);
        part[9] = 4;
        part[0xA] = 0;
        part = *(u8 **)(scene + 0x44);
        part[9] = 8;
        part[0xA] = 0;
        D_800BBAB0 = -0x80;
        Bg_layer2_speed_x = -0x168;
        D_800BBB90 = -0x168;
        D_800BBBC8 = -0x168;
        D_800BBC00 = -0x168;
        ((Flag80100D9C *)&Bg_layers)->value |= 3;
        D_800BBB00 |= 3;
        D_800BBB70 |= 3;
        D_800BBBA8 |= 3;
        D_800BBBE0 |= 3;
    }
}

extern s8 D_800BBB00;
extern s8 D_800BBB70;
extern s8 D_800BBBA8;
extern s8 D_800BBBE0;
typedef struct { s8 bits; } FlagByte80100ED0;

/* Scene cue routine: on the first frame asks for area 5, hides the slot 0 actor and turns background layers
 * 0, 2, 4, 5 and 6 off. */
void Scene16_cue_1_0(u8 *scene) {
    if (*(s32 *)(scene + 0x10) == 0) {
        Scene16_area_change_seamless(5);
        **(u8 **)(scene + 0x24) &= 0xFD;
        ((FlagByte80100ED0 *)&Bg_layers)->bits &= ~3;
        D_800BBB00 &= ~3;
        D_800BBB70 &= ~3;
        D_800BBBA8 &= ~3;
        D_800BBBE0 &= ~3;
    }
}

u8 *Effect0D_spawn(u16 *pos);

/* Scene cue routine: on the first frame asks for area 6, shows the actors of slots 1 to 8, sets the
 * actions of slots 1, 2, 3 and 5, starts five effect 0x0D emitters and places the slot 9 object. Later, at frames 0x1E and 0x5A,
 * releases the slot 1 actor's animation hold and changes the slot 7 actor's action. */
void Scene16_cue_2_0(u8 *scene) {
    u16 pos[4];
    u8 *lead;
    u8 *part;

    if (*(s32 *)(scene + 0x10) == 0) {
        Scene16_area_change_seamless(6);
        lead = *(u8 **)(scene + 0x28);
        lead[9] = 1;
        lead[0xA] = 0;
        lead[0xC] = 1;
        lead[0] |= 2;
        lead = *(u8 **)(scene + 0x2C);
        lead[0xA] = 0;
        lead[9] = 0;
        lead[0] |= 2;
        part = *(u8 **)(scene + 0x30);
        part[0xA] = 0;
        part[9] = 0;
        part[0] |= 2;
        part = *(u8 **)(scene + 0x34);
        part[0] |= 2;
        part = *(u8 **)(scene + 0x38);
        part[9] = 2;
        part[0xA] = 0;
        part[0] |= 2;
        part = *(u8 **)(scene + 0x3C);
        part[0] |= 2;
        part = *(u8 **)(scene + 0x40);
        part[0] |= 2;
        part = *(u8 **)(scene + 0x44);
        part[0] |= 2;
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
        part = *(u8 **)(scene + 0x48);
        *(s16 *)(part + 0x38) = 0xF0;
        *(s16 *)(part + 0x3A) = -0x46;
        part[9] = 2;
        *(s16 *)(part + 0x3C) = 0x7C;
    }
    if (*(s32 *)(scene + 0x10) == 0x1E) {
        lead = *(u8 **)(scene + 0x28);
        lead[0xC] = 0;
    }
    if (*(s32 *)(scene + 0x10) == 0x5A) {
        part = *(u8 **)(scene + 0x40);
        part[9] = 4;
        part[0xA] = 0;
    }
}

/* Scene cue routine: puts the slot 1 actor in action 2, and in action 3 at frame 0x96. */
void Scene16_cue_2_1(void *scene) {
    void *actor;
    void *actor2;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        actor = M2C_FIELD(scene, void **, 0x28);
        M2C_FIELD(actor, s8 *, 9) = 2;
        M2C_FIELD(actor, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x96) {
        actor2 = M2C_FIELD(scene, void **, 0x28);
        M2C_FIELD(actor2, s8 *, 9) = 3;
        M2C_FIELD(actor2, s8 *, 0xA) = 0;
    }
}

/* Scene cue routine: shows the slot 2 actor in action 1, then at set frames restarts the step of the slot 5
 * actor and changes the actions of slots 7 and 4. */
void Scene16_cue_2_2(void *scene) {
    u8 *actor;
    u8 *part;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        actor = M2C_FIELD(scene, u8 **, 0x2C);
        M2C_FIELD(actor, s8 *, 9) = 1;
        M2C_FIELD(actor, s8 *, 0xA) = 0;
        M2C_FIELD(actor, u8 *, 0) = (u8) (M2C_FIELD(actor, u8 *, 0) | 2);
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0xA) {
        part = M2C_FIELD(scene, u8 **, 0x38);
        M2C_FIELD(part, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x3C) {
        part = M2C_FIELD(scene, u8 **, 0x40);
        M2C_FIELD(part, s8 *, 9) = 4;
        M2C_FIELD(part, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x41) {
        part = M2C_FIELD(scene, u8 **, 0x34);
        M2C_FIELD(part, s8 *, 9) = 1;
        M2C_FIELD(part, s8 *, 0xA) = 0;
    }
}

/* Scene cue routine: puts the slot 1 actor in action 4, and in action 5 at frame 0x3C. */
void Scene16_cue_2_3(void *scene) {
    void *actor;
    void *actor2;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        actor = M2C_FIELD(scene, void **, 0x28);
        M2C_FIELD(actor, s8 *, 9) = 4;
        M2C_FIELD(actor, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x3c) {
        actor2 = M2C_FIELD(scene, void **, 0x28);
        M2C_FIELD(actor2, s8 *, 9) = 5;
        M2C_FIELD(actor2, s8 *, 0xA) = 0;
    }
}

/* Scene cue routine: sets the face of the slot 6 actor, gives the slot 8 actor action 6 with its animation
 * held and places the slot 9 object at x 0x180; at frame 0x1E starts it flying from x -0x80. Later releases
 * slot 8 with face 9 and changes slot 5's action. */
void Scene16_cue_2_4(void *scene) {
    void *actor8;
    void *object;
    void *object2;
    void *actor8_2;
    void *actor5;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(scene, void **, 0x3C), s8 *, 0x110) = 0xA;
        actor8 = M2C_FIELD(scene, void **, 0x44);
        M2C_FIELD(actor8, s8 *, 0xC) = 1;
        M2C_FIELD(actor8, s8 *, 9) = 6;
        M2C_FIELD(actor8, s8 *, 0xA) = 0;
        object = M2C_FIELD(scene, void **, 0x48);
        M2C_FIELD(object, s16 *, 0x38) = 0x180;
        M2C_FIELD(object, s16 *, 0x3A) = -0xC8;
        M2C_FIELD(object, s16 *, 0x3C) = 0;
        M2C_FIELD(object, s8 *, 9) = 0;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x1E) {
        object2 = M2C_FIELD(scene, void **, 0x48);
        M2C_FIELD(object2, s16 *, 0x38) = -0x80;
        M2C_FIELD(object2, s16 *, 0x3A) = -0xC8;
        M2C_FIELD(object2, s16 *, 0x3C) = 0;
        M2C_FIELD(object2, s8 *, 9) = 1;
        M2C_FIELD(object2, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x28) {
        actor8_2 = M2C_FIELD(scene, void **, 0x44);
        M2C_FIELD(actor8_2, s8 *, 0x110) = 9;
        M2C_FIELD(actor8_2, s8 *, 0xC) = 0;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x3C) {
        actor5 = M2C_FIELD(scene, void **, 0x38);
        M2C_FIELD(actor5, s8 *, 9) = 2;
        M2C_FIELD(actor5, s8 *, 0xA) = 0;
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
void Scene16_cue_start(u8 *scene) {
    s32 i;

    Sce_camera_start(0, 0, 0);
    Sce_camera_script = Scene16_camera_script;
    *(u8 **) (scene + 0xA4) = Scene16_cue_tbl;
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
    M2C_UNK Screen_fade_start(M2C_UNK);
    M2C_UNK Cd_xa_control(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK Sce_camera_move(u8);
    M2C_UNK Sce_cue_update();
    M2C_UNK Cd_xa_play();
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
void Scene24_cue_0_0(u8 *scene) {
    u8 *part;

    if (*(s32 *)(scene + 0x10) == 0) {
        Scene24_area_change_seamless(7);
        part = *(u8 **)(scene + 0x24);
        part[0] |= 2;
        part = *(u8 **)(scene + 0x34);
        part[9] = 1;
        part[0xA] = 0;
        part = *(u8 **)(scene + 0x38);
        part[9] = 1;
        part[0xA] = 0;
        part = *(u8 **)(scene + 0x3C);
        part[9] = 1;
        part[0xA] = 0;
        part = *(u8 **)(scene + 0x40);
        part[9] = 1;
        part[0xA] = 0;
        part = *(u8 **)(scene + 0x44);
        part[9] = 1;
        part[0xA] = 0;
        D_800BBAB0 = -0x80;
        Bg_layer2_speed_x = -0x168;
        D_800BBB90 = -0x168;
        D_800BBBC8 = -0x168;
        D_800BBC00 = -0x168;
        *(u8 *)&Bg_layers |= 3;
        D_800BBB00 |= 3;
        D_800BBB70 |= 3;
        D_800BBBA8 |= 3;
        D_800BBBE0 |= 3;
    }
}

/* Scene cue routine: on the first frame asks for area 5, hides the slot 0 actor and turns background layers
 * 0, 2, 4, 5 and 6 off. */
void Scene24_cue_1_0(u8 *scene) {
    if (*(s32 *)(scene + 0x10) == 0) {
        Scene24_area_change_seamless(5);
        **(u8 **)(scene + 0x24) &= 0xFD;
        ((struct { s8 bits; } *)&Bg_layers)->bits &= ~3;
        D_800BBB00 &= ~3;
        D_800BBB70 &= ~3;
        D_800BBBA8 &= ~3;
        D_800BBBE0 &= ~3;
    }
}

/* Scene cue routine: on the first frame asks for area 6, shows the actors of slots 1 to 8 (slots 1 and 2
 * given actions with their animation held) and starts five effect 0x0D emitters. */
void Scene24_cue_2_0(u8 *scene) {
    s16 pos[4];
    u8 *part;

    if (*(s32 *)(scene + 0x10) == 0) {
        Scene24_area_change_seamless(6);
        part = *(u8 **)(scene + 0x28);
        part[9] = 6;
        part[0xA] = 0;
        part[0xC] = 1;
        part[0] |= 2;
        part = *(u8 **)(scene + 0x2C);
        part[9] = 2;
        part[0xA] = 0;
        part[0xC] = 1;
        part[0] |= 2;
        (*(u8 **)(scene + 0x30))[0] |= 2;
        (*(u8 **)(scene + 0x34))[0] |= 2;
        (*(u8 **)(scene + 0x38))[0] |= 2;
        (*(u8 **)(scene + 0x3C))[0] |= 2;
        (*(u8 **)(scene + 0x40))[0] |= 2;
        (*(u8 **)(scene + 0x44))[0] |= 2;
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
void Scene24_cue_2_1(u8 *scene) {
    u8 *actor;

    if (*(s32 *)(scene + 0x10) == 0) {
        actor = *(u8 **)(scene + 0x28);
        actor[0xC] = 0;
    }
    if (*(s32 *)(scene + 0x10) == 0x50) {
        actor = *(u8 **)(scene + 0x28);
        actor[9] = 7;
        actor[0xA] = 0;
    }
}

/* Scene cue routine: releases the slot 2 actor's animation hold, then puts it in action 3 at frame 0x1E and
 * in action 4 at frame 0x140. */
void Scene24_cue_2_2(u8 *scene) {
    u8 *actor2;

    if (*(s32 *)(scene + 0x10) == 0) {
        actor2 = *(u8 **)(scene + 0x2C);
        actor2[0xC] = 0;
    }
    if (*(s32 *)(scene + 0x10) == 0x1E) {
        actor2 = *(u8 **)(scene + 0x2C);
        actor2[9] = 3;
        actor2[0xA] = 0;
    }
    if (*(s32 *)(scene + 0x10) == 0x140) {
        actor2 = *(u8 **)(scene + 0x2C);
        actor2[9] = 4;
        actor2[0xA] = 0;
    }
}

/* Scene cue routine: hides the slot 3 actor and sets actions for slots 1 and 2. Slot 1's animation is held
 * until slot 2 shows pose 9; slot 2's is held from frame 0xA to 0xC1. Returns no value. */
s32 Scene24_cue_2_3(u8 *scene) {
    u8 *part;

    if (*(s32 *)(scene + 0x10) == 0) {
        part = *(u8 **)(scene + 0x30);
        part[0] &= 0xFD;
        part = *(u8 **)(scene + 0x28);
        part[9] = 8;
        part[0xA] = 0;
        part[0xC] = 1;
        part = *(u8 **)(scene + 0x2C);
        part[9] = 5;
        part[0xA] = 0;
    }
    part = *(u8 **)(scene + 0x2C);
    if (**(u8 **)(part + 0x98) == 9) {
        part = *(u8 **)(scene + 0x28);
        part[0xC] = 0;
    }
    if (*(s32 *)(scene + 0x10) == 0xA) {
        part = *(u8 **)(scene + 0x2C);
        part[0xC] = 1;
    }
    if (*(s32 *)(scene + 0x10) == 0xC1) {
        part = *(u8 **)(scene + 0x2C);
        part[0xC] = 0;
    }
}

/* Scene cue routine: on the first frame puts the slot 2 actor in action 6. */
void Scene24_cue_2_4(void *scene) {
    void *actor;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        actor = M2C_FIELD(scene, void **, 0x2C);
        M2C_FIELD(actor, s8 *, 9) = 6;
        M2C_FIELD(actor, s8 *, 0xA) = 0;
    }
}

/* Scene cue routine: on the first frame puts the slot 1 actor in action 9. */
void Scene24_cue_2_5(void *scene) {
    void *actor;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        actor = M2C_FIELD(scene, void **, 0x28);
        M2C_FIELD(actor, s8 *, 9) = 9;
        M2C_FIELD(actor, s8 *, 0xA) = 0;
    }
}

/* Scene cue routine: on the first frame puts the slot 1 actor in action 10. */
void Scene24_cue_2_6(void *scene) {
    void *actor;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        actor = M2C_FIELD(scene, void **, 0x28);
        M2C_FIELD(actor, s8 *, 9) = 10;
        M2C_FIELD(actor, s8 *, 0xA) = 0;
    }
}

/* Scene cue routine: first sets slots 1 and 2, shows slot 3 and turns slots 5 and 6; then from frame 0x78
 * puts slots 4 to 8 one group after another in action 7 with face 9. */
void Scene24_cue_2_7(u8 *scene) {
    u8 *part;
    u8 *prop;

    if (*(s32 *)(scene + 0x10) == 0) {
        prop = *(u8 **)(scene + 0x28);
        prop[9] = 0xB;
        prop[0xA] = 0;
        part = *(u8 **)(scene + 0x30);
        part[0] |= 2;
        part = *(u8 **)(scene + 0x38);
        *(u16 *)(part + 0x56) = 0x955;
        part = *(u8 **)(scene + 0x3C);
        *(u16 *)(part + 0x56) = 0x555;
        prop = *(u8 **)(scene + 0x2C);
        prop[0xC] = 1;
        prop[9] = 7;
        prop[0xA] = 0;
    }
    if (*(s32 *)(scene + 0x10) == 0x78) {
        prop = *(u8 **)(scene + 0x2C);
        prop[0xC] = 0;
        part = *(u8 **)(scene + 0x34);
        part[0x110] = 9;
        part[9] = 7;
        part[0xA] = 0;
    }
    if (*(s32 *)(scene + 0x10) == 0x7B) {
        part = *(u8 **)(scene + 0x38);
        part[0x110] = 9;
        part[9] = 7;
        part[0xA] = 0;
        part = *(u8 **)(scene + 0x3C);
        part[0x110] = 9;
        part[9] = 7;
        part[0xA] = 0;
    }
    if (*(s32 *)(scene + 0x10) == 0x81) {
        part = *(u8 **)(scene + 0x40);
        part[0x110] = 9;
        part[9] = 7;
        part[0xA] = 0;
    }
    if (*(s32 *)(scene + 0x10) == 0x83) {
        part = *(u8 **)(scene + 0x44);
        part[0x110] = 9;
        part[9] = 7;
        part[0xA] = 0;
    }
}

extern u8 D_80106394[];
extern u8 D_80106448[];
extern u8 Scene24_cue_tbl[];
/* Starts a scene's script: takes the camera, sets its camera script and cue list and spawns its ten scene
 * objects. */
void Scene24_cue_start(u8 *scene) {
    s32 i;

    Sce_camera_start(0, 0, 0);
    Sce_camera_script = D_80106448;
    *(u8 **) (scene + 0xA4) = Scene24_cue_tbl;
    for (i = 0; i < 10; i++) {
        Sce_actor_spawn(&D_80106394[i * 0x14]);
    }
}

/* Runs the routine of the scene's current cue, unless its shot byte is 0xFF (the end of the cue list). */
void Scene24_cue_run(void *arg) {
    u8 *work = arg;
    if (work[8] != 0xFF) {
        (*(void (**)())(*(u8 **)(work + 0xA4) + 4))();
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
            player[8] = 3;
            player[9] = 1;
            player[0xBD] |= 0x10;
            player[0] &= 0xFC;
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
            player[0] |= 1;
            Pl_control_return(Player_work);
            Sce_flag_on(0x54);
        }
        break;
    }
}

#include "stage_w5_copy_8010205c.h"
extern void (*Actor00_r4_script_tbl[])(u8 *);
void Actor00_r4_init(u8 *);

/* Scene actor: set up on the first frame, keeps last frame's position and angles, then runs the routine
 * picked by its script byte (0xC). */
void Actor00_r4_main(u8 *actor) {
    if (actor[8] == 0) {
        Actor00_r4_init(actor);
        actor[8]++;
    }
    *(Pair_8010205C *)(actor + 0x2C) = *(Pair_8010205C *)(actor + 0x14);
    *(Rect_8010205C *)(actor + 0x34) = *(Rect_8010205C *)(actor + 0x1C);
    *(Pair_8010205C *)(actor + 0x5C) = *(Pair_8010205C *)(actor + 0x54);
    Actor00_r4_script_tbl[*(s8 *)(actor + 0xC)](actor);
}

void Obj_model_set(void *, s32);
s32 Obj_ground_height_get(u8 *);

/* First frame of the scene actor: shows it, sets the model, scale 0x400 or 0x200 (byte 0xE) and one of two
 * colours (byte 0xF), and adds the floor height under it to its y. */
void Actor00_r4_init(u8 *actor) {
    s32 floor;

    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    actor[0] |= 2;
    Obj_model_set(actor, 0);
    if (*(s8 *)(actor + 0xE) == 1) {
        *(s32 *)(actor + 0x158) = 0x04000400;
        *(s32 *)(actor + 0x15C) = 0x400;
    } else {
        *(s32 *)(actor + 0x158) = 0x02000200;
        *(s32 *)(actor + 0x15C) = 0x200;
    }
    if (*(s8 *)(actor + 0xF) == 1) {
        *(s16 *)(actor + 0x15E) = 0x318C;
    } else {
        *(s16 *)(actor + 0x15E) = 0x4210;
    }
    *(s32 *)(actor + 0x78) = 0;
    floor = Obj_ground_height_get(actor);
    *(s32 *)(actor + 0x20) = (*(s16 *)(actor + 0x16) = *(u16 *)(actor + 0x16) + floor) << 16;
    actor[9] = 0;
}

M2C_UNK Obj_anim_step(void *);

/* Script routine: plays animation number byte 0xD; no shadow. */
void Actor00_r4_script_stay(void *actor) {
    if (M2C_FIELD(actor, u8 *, 9) == 0) {
        Obj_anim_set(actor, (s32) M2C_FIELD(actor, s8 *, 0xD), 0);
        M2C_FIELD(actor, u8 *, 9) = (u8) (M2C_FIELD(actor, u8 *, 9) + 1);
        return;
    }
    Obj_anim_step(actor);
}

M2C_UNK Shadow_queue_obj(void *, M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Obj_anim_step(void *);

/* Script routine: plays animation number byte 0xD in place, with a shadow sized by the scale. */
void Actor00_r4_script_stay_shadow(void *actor) {
    M2C_UNK radius;

    if (M2C_FIELD(actor, u8 *, 9) == 0) {
        Obj_anim_set(actor, (s32) M2C_FIELD(actor, s8 *, 0xD), 0);
        M2C_FIELD(actor, u8 *, 9) = (u8) (M2C_FIELD(actor, u8 *, 9) + 1);
    } else {
        Obj_anim_step(actor);
    }
    radius = 0x28;
    if (M2C_FIELD(actor, s16 *, 0x158) == 0x400) {
        radius = 0x50;
    }
    Shadow_queue_obj(actor, radius, 0x200, 0);
}

M2C_UNK Shadow_queue_obj(void *, M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Obj_anim_step(void *);
extern s32 Scene_cue_time;

/* Script routine: animates while the actor is slid by the cue time: toward -z for 20 frames, then toward +x
 * and -z up to frame 40. */
void Actor00_r4_script_slide_plus_x(void *actor) {
    if (Scene_cue_time < 0x14) {
        M2C_FIELD(actor, u16 *, 0x18) = (u16) (M2C_FIELD(actor, u16 *, 0x18) - 3);
        M2C_FIELD(actor, s32 *, 0x24) = (s32) (M2C_FIELD(actor, s32 *, 0x24) + 0xFFFC6A7F);
    } else if (Scene_cue_time < 0x28) {
        M2C_FIELD(actor, u16 *, 0x14) = (u16) (M2C_FIELD(actor, u16 *, 0x14) + 1);
        M2C_FIELD(actor, u16 *, 0x18) = (u16) (M2C_FIELD(actor, u16 *, 0x18) - 1);
        M2C_FIELD(actor, s32 *, 0x1C) = (s32) (M2C_FIELD(actor, s32 *, 0x1C) + 0x19581);
        M2C_FIELD(actor, s32 *, 0x24) = (s32) (M2C_FIELD(actor, s32 *, 0x24) - 0x19581);
    }
    if (M2C_FIELD(actor, u8 *, 9) == 0) {
        Obj_anim_set(actor, (s32) M2C_FIELD(actor, s8 *, 0xD), 0);
        M2C_FIELD(actor, u8 *, 9) = (u8) (M2C_FIELD(actor, u8 *, 9) + 1);
    } else {
        Obj_anim_step(actor);
    }
    Shadow_queue_obj(actor, 0x28, 0x200, 0);
}

void Obj_move_by_heading(void *, s32, s32, s32);
void Obj_anim_set(void *, s32, s32);

/* Script routine: animates and walks forward at 0x80. */
void Actor00_r4_script_walk(u8 *actor) {
    Obj_move_by_heading(actor, 0x80, 0, 0);
    if (actor[9] == 0) {
        Obj_anim_set(actor, *(s8 *)(actor + 0xD), 0);
        actor[9]++;
    } else {
        Obj_anim_step(actor);
    }
    Shadow_queue_obj(actor, 0x28, 0x200, 0);
}

M2C_UNK Shadow_queue_obj(void *, M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Obj_anim_step(void *);

/* Script routine: animates while the actor is slid by the cue time: toward -x and -z for 20 frames, then
 * toward -z up to frame 40. */
void Actor00_r4_script_slide_minus_x(void *actor) {
    if (Scene_cue_time < 0x14) {
        M2C_FIELD(actor, u16 *, 0x18) = (u16) (M2C_FIELD(actor, u16 *, 0x18) - 3);
        M2C_FIELD(actor, s32 *, 0x24) = (s32) (M2C_FIELD(actor, s32 *, 0x24) + 0xFFFC6A7F);
        M2C_FIELD(actor, u16 *, 0x14) = (u16) (M2C_FIELD(actor, u16 *, 0x14) - 3);
        M2C_FIELD(actor, s32 *, 0x1C) = (s32) (M2C_FIELD(actor, s32 *, 0x1C) + 0xFFFC6A7F);
    } else if (Scene_cue_time < 0x28) {
        M2C_FIELD(actor, u16 *, 0x18) = (u16) (M2C_FIELD(actor, u16 *, 0x18) - 1);
        M2C_FIELD(actor, s32 *, 0x24) = (s32) (M2C_FIELD(actor, s32 *, 0x24) + 0xFFFE6A7F);
    }
    if (M2C_FIELD(actor, u8 *, 9) == 0) {
        Obj_anim_set(actor, (s32) M2C_FIELD(actor, s8 *, 0xD), 0);
        M2C_FIELD(actor, u8 *, 9) = (u8) (M2C_FIELD(actor, u8 *, 9) + 1);
    } else {
        Obj_anim_step(actor);
    }
    Shadow_queue_obj(actor, 0x50, 0x200, 0);
}

/* Script routine: animates; from cue frame 0x4C it also walks forward at 0x100. */
void Actor00_r4_script_walk_late(u8 *actor)
{
    if (Scene_cue_time >= 0x4C) {
        Obj_move_by_heading(actor, 0x100, 0, 0);
    }
    if (actor[9] == 0) {
        Obj_anim_set(actor, *(s8 *)(actor + 0xD), 0);
        actor[9]++;
    } else {
        Obj_anim_step(actor);
    }
    Shadow_queue_obj(actor, 0x50, 0x200, 0);
}

/* Script routine: animates, walks forward from cue frame 0x51 to 0x8A and changes to animation 0x13 at
 * frame 0x7D. */
void Actor00_r4_script_walk_pose(u8 *actor) {
    if (actor[9] == 0) {
        Obj_anim_set(actor, *(s8 *)(actor + 0xD), 0);
        actor[9]++;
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
void Actor00_r4_script_walk_slow(u8 *actor) {
    Obj_move_by_heading(actor, 0x40, 0, 0);
    if (actor[9] == 0) {
        Obj_anim_set(actor, *(s8 *)(actor + 0xD), 0);
        actor[9]++;
    } else {
        Obj_anim_step(actor);
    }
    Shadow_queue_obj(actor, 0x28, 0x200, 0);
}

/* Init of a scene actor: sets the model, animation 0, scale 0x200 and colour, goes to mode 1 and runs it at
 * once. */
void Actor00_r22_init(void *arg0) {
    u8 *work = arg0;

    Obj_model_set(work, 0);
    Obj_anim_set(work, 0, 0);
    *(s32 *)(work + 0x158) = 0x02000200;
    *(s32 *)(work + 0x15C) = 0x42100200;
    work[8]++;
    Actor00_r22_play(work);
}

/* Starts animation 0 once and lets it run. */
void Actor00_r22_act0(void *actor) {
    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        Obj_anim_set(actor, 0, 0);
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
}

void Obj_anim_set(void *, s32, s32);

/* On the first step starts animation 1; after that does nothing. */
void Actor00_r22_act1(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 1, 0);
        actor[0xA]++;
    }
}

/* On the first step, sets face 9 and byte 0x100 to 0xC (use unknown) and starts animation 2. */
void Actor00_r22_act2(void *actor) {
    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        M2C_FIELD(actor, s8 *, 0x110) = 9;
        M2C_FIELD(actor, s8 *, 0x100) = 0xC;
        Obj_anim_set(actor, 2, 0);
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
}

/* On the first step, sets face 9 and starts animation 3. */
void Actor00_r22_act3(void *actor) {
    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        M2C_FIELD(actor, s8 *, 0x110) = 9;
        Obj_anim_set(actor, 3, 0);
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
}

/* On the first step, starts animation 4 and advances. */
void Actor00_r22_act4(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 4, 0);
        actor[0xA]++;
    }
}

/* On the first step starts animation 5; after that does nothing. */
void Actor00_r22_act5(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 5, 0);
        actor[0xA]++;
    }
}

/* On the first step starts animation 6; after that does nothing. */
void Actor00_r22_act6(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 6, 0);
        actor[0xA]++;
    }
}

/* On the first step starts animation 7; after that does nothing. */
void Actor00_r22_act7(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 7, 0);
        actor[0xA]++;
    }
}

/* On the first step starts animation 8; after that does nothing. */
void Actor00_r22_act8(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 8, 0);
        actor[0xA]++;
    }
}

M2C_UNK Vec_fixed_to_short(void *, void *);
M2C_UNK Obj_anim_step(void *);
extern s32 (*Actor00_r22_act_tbl[])();

/* Play: runs the action, rounds the position and steps the animation unless a scene holds it (byte 0xC). */
void Actor00_r22_play(void *actor) {
    Actor00_r22_act_tbl[M2C_FIELD(actor, u8 *, 9)]();
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
    if (M2C_FIELD(actor, s8 *, 0xC) == 0) {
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

/* Trap mode 2: frees the actor. */
void Actor00_r22_free(void) {
    ((void (*)())Actor_free)();
}

/* Entry: runs the mode routine. */
void Actor00_r22_main(u8 *obj) {
    Actor00_r22_mode_tbl[obj[0x8]](obj);
}

/* Runs the routine for the variant byte. */
void Actor0B_r10_main(u8 *obj) {
    D_801066D0[obj[0x3]](obj);
}

#include "stage_kept_transform.h"

void Obj_model_set(void *, s32);

/* Variant 0 of this actor: sets it up once (shown, scale 0x200, animation 0), then each frame keeps the
 * last position and angles and animates it. */
void Actor0B_r10_v0_run(u8 *actor) {
    if (actor[8] == 0) {
        actor[0] |= 2;
        Obj_model_set(actor, 0);
        *(s32 *)(actor + 0x158) = 0x02000200;
        *(s32 *)(actor + 0x15C) = 0x200;
        *(u16 *)(actor + 0x15E) = 0x4210;
        Obj_anim_set(actor, 0, 0);
        actor[8]++;
    } else {
        *(KeptPos *)(actor + 0x2C) = *(KeptPos *)(actor + 0x14);
        *(KeptFixed *)(actor + 0x34) = *(KeptFixed *)(actor + 0x1C);
        *(KeptPos *)(actor + 0x5C) = *(KeptPos *)(actor + 0x54);
        Obj_anim_step(actor);
    }
}

/* Init of a scene actor: sets the model, animation 0, scale 0x200 and colour, goes to mode 1 and runs it at
 * once. */
void Actor0B_r22_init(void *arg0) {
    u8 *work = arg0;

    Obj_model_set(work, 0);
    Obj_anim_set(work, 0, 0);
    *(s32 *)(work + 0x158) = 0x02000200;
    *(s32 *)(work + 0x15C) = 0x42100200;
    work[8]++;
    Actor0B_r22_play(work);
}

/* Starts animation 0 once and lets it run. */
void Actor0B_r22_act0(void *actor) {
    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        Obj_anim_set(actor, 0, 0);
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
}

extern s32 (*Actor0B_r22_act_tbl[])();

/* Play: runs the action, rounds the position and steps the animation. */
void Actor0B_r22_play(void *actor) {
    Actor0B_r22_act_tbl[M2C_FIELD(actor, u8 *, 9)]();
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
    Obj_anim_step(actor);
}

M2C_UNK Big_actor_free();

/* Mode 2: gives the slot back with Big_actor_free. That is right for a big actor only: for a record of the
   smaller actor pool it clears the in-use byte but marks no slot, so the slot stays taken until the whole pool
   is freed or cleared. */
void Actor0B_r22_mode2(void) {
    Big_actor_free();
}

/* Entry: runs the mode routine. */
void Actor0B_r22_main(u8 *obj) {
    Actor0B_r22_mode_tbl[obj[0x8]](obj);
}

#include "stage_pose_80102d84.h"

/* A scene's standing actor: on the first frame sets it up with animation 0x13 and adds the floor height to
 * its y; then keeps the last position and angles and animates it. Queues a shadow every frame. */
void Actor28_r10_main(u8 *actor) {
    Actor_80102D84 *self = (Actor_80102D84 *)actor;

    if (self->routine == 0) {
        self->flags |= 2;
        Obj_model_set(self, 0);
        *(s32 *)(actor + 0x158) = 0x02000200;
        *(s32 *)(actor + 0x15C) = 0x200;
        self->tint = 0x4210;
        *(s32 *)(actor + 0x78) = 0;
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
void Actor2B_r22_init(void *arg0) {
    u8 *work = arg0;

    Obj_model_set(work, 0);
    Obj_anim_set(work, 0, 0);
    *(s32 *)(work + 0x158) = 0x02000200;
    *(s32 *)(work + 0x15C) = 0x42100200;
    work[8]++;
    Actor2B_r22_play(work);
}

/* Starts animation 0 once and lets it run. */
void Actor2B_r22_act0(void *actor) {
    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        Obj_anim_set(actor, 0, 0);
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
}

extern s32 (*Actor2B_r22_act_tbl[])();

/* Play: runs the action, rounds the position and steps the animation. */
void Actor2B_r22_play(void *actor) {
    Actor2B_r22_act_tbl[M2C_FIELD(actor, u8 *, 9)]();
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
    Obj_anim_step(actor);
}

M2C_UNK Big_actor_free();

/* Mode 2: gives the slot back with Big_actor_free. That is right for a big actor only: for a record of the
   smaller actor pool it clears the in-use byte but marks no slot, so the slot stays taken until the whole pool
   is freed or cleared. */
void Actor2B_r22_mode2(void) {
    Big_actor_free();
}

/* Entry: runs the mode routine. */
void Actor2B_r22_main(u8 *obj) {
    Actor2B_r22_mode_tbl[obj[0x8]](obj);
}

extern ScriptState D_80108C10;

s32 Uv_cell_offset(s32, s32, s32, s32);
void Model_part_uv_copy(void *, s32, s32);

/* Restarts the frame count of the first texture animation and shows its current cell: model part 0x0F takes
 * the texture coordinates of part 0x10, moved to the cell. */
void Big_actor09_r22_face_a_set(u8 *actor) {
    s32 offset;

    D_80108C10.frame = 0;
    offset = Uv_cell_offset(*D_80108C10.entry, 0x33, 0x37, 5);
    Model_part_uv_copy(*(void **)(actor + 0x88), 0x10000F, offset);
}

extern ScriptState D_80108C18;

/* Restarts the frame count of the second texture animation and shows its current cell: model part 0x11
 * takes the texture coordinates of part 0x12, moved to the cell. */
void Big_actor09_r22_face_b_set(u8 *actor) {
    s32 offset;

    D_80108C18.frame = 0;
    offset = Uv_cell_offset(*D_80108C18.entry, 0x33, 0x37, 5);
    Model_part_uv_copy(*(void **)(actor + 0x88), 0x120011, offset);
}

typedef struct { s16 value, frames; } Entry_801031F0;

#define FRAMES_801031F0(track) (((Entry_801031F0 *)(track).entry)->frames)

/* One frame of two texture animations (lists of cell and frame count). A negative count jumps back in the
 * list, zero stops, otherwise the cell stays that many frames. */
void Big_actor09_r22_face_step(void *actor) {
    if (FRAMES_801031F0(D_80108C10) != 0) {
        if (FRAMES_801031F0(D_80108C10) < 0) {
            D_80108C10.entry += FRAMES_801031F0(D_80108C10) * 4;
            ((void (*)(void *))Big_actor09_r22_face_a_set)(actor);
        } else if (++D_80108C10.frame == FRAMES_801031F0(D_80108C10)) {
            D_80108C10.entry += 4;
            ((void (*)(void *))Big_actor09_r22_face_a_set)(actor);
        }
    }
    if (FRAMES_801031F0(D_80108C18) != 0) {
        if (FRAMES_801031F0(D_80108C18) < 0) {
            D_80108C18.entry += FRAMES_801031F0(D_80108C18) * 4;
            ((void (*)(void *))Big_actor09_r22_face_b_set)(actor);
        } else if (++D_80108C18.frame == FRAMES_801031F0(D_80108C18)) {
            D_80108C18.entry += 4;
            ((void (*)(void *))Big_actor09_r22_face_b_set)(actor);
        }
    }
}
#undef FRAMES_801031F0

struct SCENE_WORK;
extern struct SCENE_WORK Scene_work;
extern FaceCue *D_80108C20, *D_80108C24;
extern u8 *D_80106720[], *D_801067F4[];
extern ScriptState D_80108C10, D_80108C18;
void Big_actor09_r22_face_step(void *);

/* When the next cue of either texture animation is due (scene shot and part, and time in the part), starts
 * that list; then steps both animations. A shot byte of 0xFF ends a cue list. */
void Big_actor09_r22_face_cue_run(void *actor) {
    CueScene *scene = (CueScene *)&Scene_work;

    if (*(u8 *)&D_80108C20->scene != 0xFF && D_80108C20->scene == scene->scene &&
        D_80108C20->time == scene->time) {
        D_80108C10.entry = D_80106720[D_80108C20->frames];
        Big_actor09_r22_face_a_set(actor);
        D_80108C20++;
    }
    if (*(u8 *)&D_80108C24->scene != 0xFF && D_80108C24->scene == scene->scene &&
        D_80108C24->time == scene->time) {
        D_80108C18.entry = D_801067F4[D_80108C24->frames];
        Big_actor09_r22_face_b_set(actor);
        D_80108C24++;
    }
    Big_actor09_r22_face_step(actor);
}

extern FaceCue D_8010682C[];
extern FaceCue D_80106844[];
extern FaceCue D_8010687C[];
extern FaceCue D_801068AC[];

/* Init: sets the model, animation 0, scale 0x200 and colour, picks the two texture cue lists by story phase
 * (6 has its own), then goes to mode 1 and runs it. */
void Big_actor09_r22_init(u8 *actor) {
    Obj_model_set(actor, 0);
    Obj_anim_set(actor, 0, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x42100200;
    if (Game_story_phase == 6) {
        D_80108C20 = D_8010687C;
        D_80108C24 = D_801068AC;
    } else {
        D_80108C20 = D_8010682C;
        D_80108C24 = D_80106844;
    }
    actor[8]++;
    Big_actor09_r22_play(actor);
}

/* Starts animation 0 once and lets it run. */
void Big_actor09_r22_act0(void *actor) {
    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        Obj_anim_set(actor, 0, 0);
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
}

/* On the first step starts animation 1; after that does nothing. */
void Big_actor09_r22_act1(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 1, 0);
        actor[0xA]++;
    }
}

/* On the first step starts animation 1; after that does nothing. */
void Big_actor09_r22_act2(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 1, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 2 and advances. */
void Big_actor09_r22_act3(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 2, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 3 and advances. */
void Big_actor09_r22_act4(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 3, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 4 and advances. */
void Big_actor09_r22_act5(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 4, 0);
        actor[0xA]++;
    }
}

/* On the first step starts animation 5; after that does nothing. */
void Big_actor09_r22_act6(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 5, 0);
        actor[0xA]++;
    }
}

/* On the first step starts animation 6; after that does nothing. */
void Big_actor09_r22_act7(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 6, 0);
        actor[0xA]++;
    }
}

M2C_UNK Vec_fixed_to_short(void *, void *);
M2C_UNK Obj_anim_step(void *);
extern s32 (*Big_actor09_r22_act_tbl[])();

/* Play: runs the action, rounds the position, animates unless held (byte 0xC) and runs the texture cues. */
void Big_actor09_r22_play(void *actor) {
    Big_actor09_r22_act_tbl[M2C_FIELD(actor, u8 *, 9)]();
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
    if (M2C_FIELD(actor, s8 *, 0xC) == 0) {
        Obj_anim_step(actor);
    }
    Big_actor09_r22_face_cue_run(actor);
}

M2C_UNK Big_actor_free();

/* Mode 2: gives the slot back with Big_actor_free. That is right for a big actor only: for a record of the
   smaller actor pool it clears the in-use byte but marks no slot, so the slot stays taken until the whole pool
   is freed or cleared. */
void Big_actor09_r22_free(void) {
    Big_actor_free();
}

/* Entry: runs the mode routine. */
void Big_actor09_r22_main(u8 *obj) {
    Big_actor09_r22_mode_tbl[obj[0x8]](obj);
}

#include "stage_pos_10384c.h"
extern u8 Scene_shot;
extern u8 Scene_part;
void Big_actor0B_r10_face_set();
void Big_actor0B_r10_face_step();

/* A scene's actor with an animated face: sets up once, changes its face lists at set frames of shot 4 and
 * steps them every frame. */
void Big_actor0B_r10_main(u8 *actor) {
    u8 *face = actor + 0x4E0;
    s32 y;

    if (actor[8] == 0) {
        actor[0] |= 2;
        Obj_model_set(actor, 0);
        *(s32 *)(actor + 0x158) = 0x02000200;
        *(s32 *)(actor + 0x15C) = 0x200;
        *(s16 *)(actor + 0x15E) = 0x4210;
        *(s32 *)(actor + 0x78) = 0;
        y = *(u16 *)(actor + 0x16) + Obj_ground_height_get(actor);
        *(s16 *)(actor + 0x16) = y;
        *(s32 *)(actor + 0x20) = y << 16;
        Obj_anim_set(actor, 0, 0);
        Big_actor0B_r10_face_set(actor, face, 0);
        actor[8]++;
    } else {
        *(Pos10384C *)(actor + 0x2C) = *(Pos10384C *)(actor + 0x14);
        *(Long10384C *)(actor + 0x34) = *(Long10384C *)(actor + 0x1C);
        *(Pos10384C *)(actor + 0x5C) = *(Pos10384C *)(actor + 0x54);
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

extern s32 D_80106944[];
extern s32 D_80106950[];

/* Restarts both face animations with the pair of frame lists picked by `index`. */
void Big_actor0B_r10_face_set(s32 unused, u8 *face, s32 index) {
    face[0xA] = 0;
    face[8] = 0;
    face[0xD] = 0;
    face[0xB] = 0;
    ((s8 *)face)[0xC] = -1;
    ((s8 *)face)[9] = -1;
    *(s32 *)face = D_80106944[index];
    *(s32 *)(face + 4) = D_80106950[index];
}

/* One frame of the two face animations (0x7E holds, 0x7F restarts a list); a changed frame copies that
 * cell onto model part 0x10 or 0x12. */
void Big_actor0B_r10_face_step(u8 *actor, SmallFaceAnim *face) {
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

extern ScriptState D_80108C28;

/* Restarts the frame count of the first texture animation and shows its current cell: model part 0x10 takes
 * the texture coordinates of part 0x11, moved to the cell. */
void Big_actor0B_r22_face_a_set(u8 *actor) {
    s32 offset;

    D_80108C28.frame = 0;
    offset = Uv_cell_offset(*D_80108C28.entry, 0x2A, 0x40, 6);
    Model_part_uv_copy(*(void **)(actor + 0x88), 0x110010, offset);
}

extern ScriptState D_80108C30;

/* Restarts the frame count of the second texture animation and shows its current cell: model part 0x12
 * takes the texture coordinates of part 0x13, moved to the cell. */
void Big_actor0B_r22_face_b_set(u8 *actor) {
    s32 offset;

    D_80108C30.frame = 0;
    offset = Uv_cell_offset(*D_80108C30.entry, 0x2A, 0x40, 6);
    Model_part_uv_copy(*(void **)(actor + 0x88), 0x130012, offset);
}

typedef struct { s16 value, frames; } Entry_80103C6C;

#define FRAMES_80103C6C(track) (((Entry_80103C6C *)(track).entry)->frames)

/* One frame of two texture animations (lists of cell and frame count). A negative count jumps back in the
 * list, zero stops, otherwise the cell stays that many frames. */
void Big_actor0B_r22_face_step(void *actor) {
    if (FRAMES_80103C6C(D_80108C28) != 0) {
        if (FRAMES_80103C6C(D_80108C28) < 0) {
            D_80108C28.entry += FRAMES_80103C6C(D_80108C28) * 4;
            ((void (*)(void *))Big_actor0B_r22_face_a_set)(actor);
        } else if (++D_80108C28.frame == FRAMES_80103C6C(D_80108C28)) {
            D_80108C28.entry += 4;
            ((void (*)(void *))Big_actor0B_r22_face_a_set)(actor);
        }
    }
    if (FRAMES_80103C6C(D_80108C30) != 0) {
        if (FRAMES_80103C6C(D_80108C30) < 0) {
            D_80108C30.entry += FRAMES_80103C6C(D_80108C30) * 4;
            ((void (*)(void *))Big_actor0B_r22_face_b_set)(actor);
        } else if (++D_80108C30.frame == FRAMES_80103C6C(D_80108C30)) {
            D_80108C30.entry += 4;
            ((void (*)(void *))Big_actor0B_r22_face_b_set)(actor);
        }
    }
}
#undef FRAMES_80103C6C

struct SCENE_WORK;
extern struct SCENE_WORK Scene_work;
extern FaceCue *D_80108C38, *D_80108C3C;
extern u8 *D_80106A38[], *D_80106AC8[];
extern ScriptState D_80108C28, D_80108C30;
void Big_actor0B_r22_face_step(void *);

/* When the next cue of either texture animation is due (scene shot and part, and time in the part), starts
 * that list; then steps both animations. A shot byte of 0xFF ends a cue list. */
void Big_actor0B_r22_face_cue_run(void *actor) {
    CueScene *scene = (CueScene *)&Scene_work;

    if (*(u8 *)&D_80108C38->scene != 0xFF && D_80108C38->scene == scene->scene &&
        D_80108C38->time == scene->time) {
        D_80108C28.entry = D_80106A38[D_80108C38->frames];
        Big_actor0B_r22_face_a_set(actor);
        D_80108C38++;
    }
    if (*(u8 *)&D_80108C3C->scene != 0xFF && D_80108C3C->scene == scene->scene &&
        D_80108C3C->time == scene->time) {
        D_80108C30.entry = D_80106AC8[D_80108C3C->frames];
        Big_actor0B_r22_face_b_set(actor);
        D_80108C3C++;
    }
    Big_actor0B_r22_face_step(actor);
}

extern FaceCue D_80106B0C[];
extern FaceCue D_80106B20[];
extern FaceCue D_80106B7C[];
void Big_actor0B_r22_play(void *arg0);

/* Init: sets the model, animation 0, scale 0x200 and colour, picks the texture cue lists by story phase
 * (in phase 6 both animations take the same list), then goes to mode 1 and runs it. */
void Big_actor0B_r22_init(u8 *actor) {
    Obj_model_set(actor, 0);
    Obj_anim_set(actor, 0, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x42100200;
    if (Game_story_phase == 6) {
        D_80108C38 = D_80106B7C;
        D_80108C3C = D_80106B7C;
    } else {
        D_80108C38 = D_80106B0C;
        D_80108C3C = D_80106B20;
    }
    actor[8]++;
    Big_actor0B_r22_play(actor);
}

/* Starts animation 0 once and lets it run. */
void Big_actor0B_r22_act0(void *actor) {
    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        Obj_anim_set(actor, 0, 0);
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
}

/* On the first step starts animation 1; after that does nothing. */
void Big_actor0B_r22_act1(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 1, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 2 and advances. */
void Big_actor0B_r22_act2(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 2, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 3 and advances. */
void Big_actor0B_r22_act3(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 3, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 4 and advances. */
void Big_actor0B_r22_act4(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 4, 0);
        actor[0xA]++;
    }
}

/* On the first step starts animation 5; after that does nothing. */
void Big_actor0B_r22_act5(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 5, 0);
        actor[0xA]++;
    }
}

/* On the first step starts animation 1; after that does nothing. */
void Big_actor0B_r22_act6(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 1, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 2 and advances. */
void Big_actor0B_r22_act7(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 2, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 3 and advances. */
void Big_actor0B_r22_act8(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 3, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 4 and advances. */
void Big_actor0B_r22_act9(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 4, 0);
        actor[0xA]++;
    }
}

/* On the first step starts animation 5; after that does nothing. */
void Big_actor0B_r22_act10(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 5, 0);
        actor[0xA]++;
    }
}

/* On the first step starts animation 6; after that does nothing. */
void Big_actor0B_r22_act11(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 6, 0);
        actor[0xA]++;
    }
}

M2C_UNK Vec_fixed_to_short(void *, void *);
M2C_UNK Obj_anim_step(void *);
extern s32 (*Big_actor0B_r22_act_tbl[])();

/* Play: runs the action, rounds the position, animates unless held (byte 0xC) and runs the texture cues. */
void Big_actor0B_r22_play(void *actor) {
    Big_actor0B_r22_act_tbl[M2C_FIELD(actor, u8 *, 9)]();
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
    if (M2C_FIELD(actor, s8 *, 0xC) == 0) {
        Obj_anim_step(actor);
    }
    Big_actor0B_r22_face_cue_run(actor);
}

M2C_UNK Big_actor_free();

/* Mode 2: gives the slot back with Big_actor_free. That is right for a big actor only: for a record of the
   smaller actor pool it clears the in-use byte but marks no slot, so the slot stays taken until the whole pool
   is freed or cleared. */
void Big_actor0B_r22_free(void) {
    Big_actor_free();
}

/* Entry: runs the mode routine. */
void Big_actor0B_r22_main(u8 *obj) {
    Big_actor0B_r22_mode_tbl[obj[0x8]](obj);
}

/* Does nothing. */
void func_801043F0(void) {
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
void Small_obj14_act_spin(void *object) {
    M2C_FIELD(object, u16 *, 0xC) = (u16) (M2C_FIELD(object, u16 *, 0xC) + 0x18);
    M2C_FIELD(object, u16 *, 0xE) = (u16) (M2C_FIELD(object, u16 *, 0xE) + 0x14);
}

extern void (*Small_obj14_act_tbl[])(u8 *);
void MulMatrix(void *, void *);
void RotMatrix(void *, void *);
void ScaleMatrix(void *, void *);
/* A small object a scene sends about: set up on the first frame, then runs its action and rebuilds its
 * matrix from the angles, at scale 0x200 (0x100 in action 2). */
void Small_obj14_main(u8 *object) {
    s32 scale[4];
    s16 angles[4];
    s32 rotation[8];
    u8 code[8];

    if (object[8] == 0) {
        object[0] |= 6;
        code[0] = 0;
        Obj_model_set(object, (s32)code);
        *(s32 *)(object + 0x40) = 0x808080;
        *(s16 *)(object + 0x10) = 0;
        *(s16 *)(object + 0xC) = 0;
        *(s16 *)(object + 0xE) = 0xC00;
        *(s16 *)(object + 0x44) = 0;
        *(s16 *)(object + 0x46) = 0;
        object[8]++;
    } else {
        Small_obj14_act_tbl[object[9]](object);
    }
    *(s32 *)(object + 0x18) = 0x1000;
    *(s32 *)(object + 0x20) = 0x1000;
    *(s32 *)(object + 0x28) = 0x1000;
    *(s32 *)(object + 0x1C) = 0;
    *(s32 *)(object + 0x24) = 0;
    *(s32 *)(object + 0x2C) = 0;
    *(s32 *)(object + 0x30) = 0;
    *(s32 *)(object + 0x34) = 0;
    if (object[9] == 2) {
        scale[0] = scale[1] = scale[2] = 0x100;
    } else {
        scale[0] = scale[1] = scale[2] = 0x200;
    }
    ScaleMatrix(object + 0x18, scale);
    angles[0] = *(u16 *)(object + 0xC);
    angles[1] = *(u16 *)(object + 0xE);
    angles[2] = *(u16 *)(object + 0x44);
    rotation[0] = 0x1000;
    rotation[1] = 0;
    rotation[2] = 0x1000;
    rotation[3] = 0;
    rotation[4] = 0x1000;
    rotation[5] = 0;
    rotation[6] = 0;
    rotation[7] = 0;
    RotMatrix(angles, rotation);
    MulMatrix(object + 0x18, rotation);
}

extern void (*D_80106C1C[])();
extern void (*D_80106C14[])();

/* Effect 0x08: byte 0xD says which table is used by variant (byte 3): 0 is an emitter, not
 * drawn; otherwise it is one of the drawn particles that an emitter made. */
void Effect08_main(u8 *work) {
    void (*handler)();

    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        handler = D_80106C14[work[3]];
    } else {
        handler = D_80106C1C[work[3]];
    }
    handler();
}

/* Emitter, variant 0: every eighth frame starts a sprite of effect 0x08 at its position. */
void Effect08_v0_emit(u8 *emitter) {
    u8 *sprite;

    if (!(emitter[9] & 7)) {
        sprite = Effect_alloc();
        if (sprite != 0) {
            sprite[0] = 3;
            sprite[2] = 8;
            sprite[0xD] = 1;
            sprite[3] = 0;
            sprite[0xC] = 0;
            sprite[0xE] = 0x14;
            *(u16 *)(sprite + 0x20) = *(u16 *)(emitter + 0x20);
            *(u16 *)(sprite + 0x1C) = *(u16 *)(emitter + 0x1C);
            *(u16 *)(sprite + 0x1E) = *(u16 *)(emitter + 0x1E);
            *(u32 *)(sprite + 0x14) = 0x3D48000E;
            *(u32 *)(sprite + 0x18) = 0x2E808080;
            sprite[0x22] = 0x20;
            sprite[0x23] = 0;
            *(u16 *)(sprite + 0x24) = (rand() & 7) + 0x10;
        }
    }
    emitter[9]++;
}

/* Sprite, variant 0: drawn only in shot 1. Moves up and grows while its life (byte 0xE, 20 frames) runs
 * down, then frees itself. */
void Effect08_v0_run(u8 *sprite) {
    if (Scene_shot == 1) {
        sprite[0] |= 2;
    } else {
        sprite[0] &= 0xFD;
    }
    if (*(s8 *)(sprite + 0xE) > 0) {
        switch (*(s8 *)(sprite + 0xE)) {
        case 5:
        case 10:
        case 15:
            sprite[0x22] += 0x20;
            break;
        }
        *(u16 *)(sprite + 0x1E) = (u16)(*(u16 *)(sprite + 0x1E) - 1) - (s8)((s8)sprite[0xE] / 3);
        *(u16 *)(sprite + 0x24) += (s8)((s8)sprite[0xE] / 6) + 1;
        sprite[0xE]--;
    } else {
        Effect_free(sprite);
    }
}

/* Emitter, variant 1: every eighth frame starts a sprite of effect 0x08 near its position. */
void Effect08_v1_emit(u8 *emitter) {
    u8 *sprite;

    if (!(emitter[9] & 7)) {
        sprite = Effect_alloc();
        if (sprite != NULL) {
            sprite[0] = 3;
            sprite[2] = 8;
            sprite[3] = 1;
            sprite[0xC] = 0;
            sprite[0xD] = 1;
            sprite[0xE] = 0x20;
            *(s16 *)(sprite + 0x20) = *(u16 *)(emitter + 0x20) + (rand() & 3);
            *(s16 *)(sprite + 0x1C) = *(u16 *)(emitter + 0x1C) + (rand() & 3);
            *(s16 *)(sprite + 0x1E) = *(u16 *)(emitter + 0x1E);
            *(s32 *)(sprite + 0x14) = 0x3D4E002E;
            *(s32 *)(sprite + 0x18) = 0x2E404040;
            sprite[0x22] = 0x20;
            sprite[0x23] = 0;
            *(s16 *)(sprite + 0x24) = (rand() & 3) + 0x12;
        }
    }
    emitter[9]++;
}

/* Sprite, variant 1: drawn only in shot 3. Darkens and moves up (faster for the last 16 frames), then frees
 * itself. */
void Effect08_v1_run(u8 *sprite)
{
    if (Scene_shot == 3 && Scene_cue_time > 0) {
        sprite[0] |= 2;
    } else {
        sprite[0] &= 0xFD;
    }
    if (*(s8 *)(sprite + 0xE) > 0) {
        *(s32 *)(sprite + 0x18) += 0xFFFDFDFE;
        if (*(s8 *)(sprite + 0xE) >= 0x11) {
            *(u16 *)(sprite + 0x1E) -= 1;
        } else {
            *(u16 *)(sprite + 0x1E) -= 2;
        }
        sprite[0xE]--;
    } else {
        Effect_free(sprite);
    }
}

M2C_UNK Effect0D_v1_run(void *);
s32 rand();

/* Init of the drifting sprite: fade level 0, width 8, random byte 0x22; runs the first frame at once. */
void Effect0D_v1_init(void *sprite) {
    M2C_FIELD(sprite, s8 *, 0xD) = 0;
    M2C_FIELD(sprite, s32 *, 0x14) = 0x3D48002E;
    M2C_FIELD(sprite, u8 *, 0) = (u8) (M2C_FIELD(sprite, u8 *, 0) | 0x22);
    M2C_FIELD(sprite, s8 *, 0x22) = (s8) (((rand() & 3) << 5) + 0x20);
    M2C_FIELD(sprite, s8 *, 0x23) = 0;
    M2C_FIELD(sprite, s16 *, 0x26) = 0;
    M2C_FIELD(sprite, s32 *, 0x38) = 0x80000;
    M2C_FIELD(sprite, s16 *, 0x3E) = 0;
    M2C_FIELD(sprite, s16 *, 0x3C) = 0;
    M2C_FIELD(sprite, u8 *, 8) = (u8) (M2C_FIELD(sprite, u8 *, 8) + 1);
    Effect0D_v1_run(sprite);
}

/* Drifting sprite: moves up, widens and turns while swaying in x; brightens for 32 frames, then dims and
 * goes to mode 2.
 * The original was probably plain double arithmetic, which calls the soft-float helpers. Our compiler
 * writes double constants wrongly, so each constant is given as the bits of the double. The tests of the
 * pointer do nothing: they only split the block, so that the constant is loaded ahead of the other
 * argument as in the original. */
M2C_UNK Effect0D_v1_run(void *arg) {
    s32 rsin();
    double func_80069630(s32);
    double func_80069870(double, long long);
    double func_80069038(double, long long);
    s32 func_80069530(double);
    u8 *sprite = arg;
    double value;
    long long amount;
    s32 sway;

    if (sprite[9] == 0) {
        if (++*(s8 *)(sprite + 0xD) == 0x20) {
            sprite[9]++;
        }
    } else {
        if (--*(s8 *)(sprite + 0xD) == 0) {
            sprite[8]++;
        }
    }
    value = func_80069630(*(s32 *)(sprite + 0x30));
    amount = 0x40C3333333333333LL; /* 9830.4 */
    if (sprite != NULL) {
        sway = 0;
    }
    *(s32 *)(sprite + 0x30) = func_80069530(func_80069870(value, amount));
    value = func_80069630(*(s32 *)(sprite + 0x38));
    amount = 0x40B999999999999ALL; /* 6553.6 */
    if (sprite != NULL) {
        sway = 0;
    }
    *(s32 *)(sprite + 0x38) = func_80069530(func_80069038(value, amount));
    value = func_80069630(*(s16 *)(sprite + 0x3C));
    amount = 0x4060000000000000LL; /* 128.0 */
    if (sprite != NULL) {
        sway = 0;
    }
    *(s16 *)(sprite + 0x3C) = func_80069530(func_80069038(value, amount));
    *(s16 *)(sprite + 0x3E) += 0x89;
    sway = rsin(*(s16 *)(sprite + 0x3E)) << 4;
    *(s16 *)(sprite + 0x1C) = (*(s32 *)(sprite + 0x2C) + sway) >> 16;
    *(s16 *)(sprite + 0x1E) = *(s32 *)(sprite + 0x30) >> 16;
    *(s16 *)(sprite + 0x20) = *(s32 *)(sprite + 0x34) >> 16;
    *(s16 *)(sprite + 0x24) = *(s32 *)(sprite + 0x38) >> 16;
    *(s32 *)(sprite + 0x18) = *(s8 *)(sprite + 0xD) * 0x10101 + 0x2E000000;
    *(s16 *)(sprite + 0x26) = *(s16 *)(sprite + 0x3C) >> 8;
}

/* Mode 1: frees the effect. */
void Effect0D_v1_free(void) {
    ((void (*)())Effect_free)();
}

s32 rand();

/* Init of the emitter: waits 30 to 37 frames before its first sprite. */
void Effect0D_v0_init(void *emitter) {
    M2C_FIELD(emitter, s8 *, 0xD) = (s8) ((rand() & 7) + 0x1E);
    M2C_FIELD(emitter, u8 *, 8) = (u8) (M2C_FIELD(emitter, u8 *, 8) + 1);
}

/* Emitter: each time its count runs out, starts a variant 1 sprite at its position and draws a new count of
 * 30 to 37 frames. */
void Effect0D_v0_emit(u8 *emitter) {
    u8 *sprite;
    s32 count = emitter[0xD] - 1;

    emitter[0xD] = count;
    if ((count << 24) == 0) {
        sprite = Effect_alloc();
        if (sprite != NULL) {
            sprite[0] = 1;
            sprite[2] = 0xD;
            sprite[3] = 1;
            sprite[0xC] = 0xD;
            *(u8 **)(sprite + 0x28) = emitter;
            sprite[6] |= 0x20;
            *(s32 *)(sprite + 0x2C) = *(s16 *)(emitter + 0x1C) << 16;
            *(s32 *)(sprite + 0x30) = *(s16 *)(emitter + 0x1E) << 16;
            *(s32 *)(sprite + 0x34) = *(s16 *)(emitter + 0x20) << 16;
        }
        emitter[0xD] = (rand() & 7) + 0x1E;
    }
}

/* Mode 1: frees the effect. */
void Effect0D_v0_free(void) {
    ((void (*)())Effect_free)();
}

extern void (*Effect0D_v0_mode_tbl[])();
extern void (*Effect0D_v1_mode_tbl[])();

/* Effect 0x0D: variant 0 is an emitter, any other the sprite it leaves; each has its own mode table. */
void Effect0D_main(u8 *actor) {
    void (*handler)();

    if (actor[3] == 0) {
        handler = Effect0D_v0_mode_tbl[actor[8]];
    } else {
        handler = Effect0D_v1_mode_tbl[actor[8]];
    }
    handler();
}

u8 *Effect_alloc(void);

/* Starts an emitter of effect 0x0D (variant 0) at a position; returns it, or 0 if no effect slot is free. */
u8 *Effect0D_spawn(u16 *pos) {
    u8 *effect = Effect_alloc();

    if (effect != 0) {
        effect[0] = 1;
        effect[2] = 0xD;
        effect[0xC] = 0xD;
        *(u16 *)(effect + 0x1C) = pos[0];
        *(u16 *)(effect + 0x1E) = pos[1];
        *(u16 *)(effect + 0x20) = pos[2];
        effect[3] = 0;
        effect[6] |= 0x20;
        return effect;
    }
    return 0;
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

