#include "common.h"
#include "memory_map.h"
#include "rock_neo/actor_kinds.h"
#include "rock_neo/big_actor_kinds.h"
#include "rock_neo/obj_work.h"
#include "rock_neo/scene_work.h"
#include "stage_script_state.h"
#include "stage_face_cue.h"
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

/* Area routine: at step 0 starts scene 0x4A, once. */
void St15_area0_phase11_run(SCE_AREA_WORK *area) {
    if (area->step == 0) {
        Sce_event_start(74);
        area->step++;
    }
}

/* Does nothing. */
void St15_area1_phase11_run(EVE_WORK *work) {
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

/* Asks for a move without fades to area `area` of stage 21, at position 0 with heading 0. */
void Scene4A_area_change_set(u8 area) {
    Area_change_state = -1;
    Area_change_stage_no = 21;
    Area_change_area_no = area;
    Area_change_pos_z = 0;
    Area_change_pos_y = 0;
    Area_change_pos = 0;
    Area_change_heading = 0;
    Area_change_pos_from_list = 0;
    Area_change_fade_out = 0xFF;
    Area_change_fade_in = 0xFF;
}

/* Cue routine of scene 0x4A shot 1: at cue time 0 moves to area 1 and shows the actors of slots 2, 4 and 5. */
void Scene4A_cue_1_0(SCENE_WORK *scene) {
    OBJ_WORK *slot4;
    OBJ_WORK *slot2;
    OBJ_WORK *slot5;

    if (scene->cue_time == 0) {
        Scene4A_area_change_set(1U);
        slot4 = scene->actors[4];
        slot4->flags |= 2;
        slot2 = scene->actors[2];
        slot2->flags |= 2;
        slot5 = scene->actors[5];
        slot5->flags |= 2;
    }
}

/* Cue routine of scene 0x4A shot 2: moves to area 0, places the slot 0 actor at x -200, z -100 and shows slots 0, 1
   and 3 in place of 2, 4 and 5. At cue time 0x96 slot 0 takes action 1. */
void Scene4A_cue_2_0(SCENE_WORK *scene) {
    OBJ_WORK *obj;
    OBJ_WORK *lead;
    s32 mask = ~2;

    if (scene->cue_time == 0) {
        Scene4A_area_change_set(0);
        obj = scene->actors[4];
        obj->flags &= mask;
        obj = scene->actors[2];
        obj->flags &= mask;
        obj = scene->actors[5];
        obj->act = 1;
        obj->flags &= mask;
        lead = scene->actors[0];
        lead->x_fixed = 0xFF380000;
        lead->act = 0;
        lead->step = 0;
        lead->z_fixed = 0xFF9C0000;
        lead->flags |= 2;
        lead = scene->actors[1];
        lead->flags |= 2;
        obj = scene->actors[3];
        obj->flags |= 2;
    }
    if (scene->cue_time == 0x96) {
        lead = scene->actors[0];
        lead->act = 1;
        lead->step = 0;
    }
}

/* Cue routine of scene 0x4A shot 3: slot 1 takes action 0; at cue time 0xD2 slot 3 takes action 0 and byte 0x110
   of it is set to 9. */
void Scene4A_cue_3_0(SCENE_WORK *scene) {
    OBJ_WORK *slot1;
    OBJ_WORK *slot3;

    if (scene->cue_time == 0) {
        slot1 = (void *)scene->actors[1];
        slot1->act = 0;
        slot1->step = 0;
    }
    if (scene->cue_time == 0xD2) {
        slot3 = (void *)scene->actors[3];
        slot3->act = 0;
        slot3->step = 0;
        ((SCENE_ACTOR_PARTS *)slot3)->part[6].mesh = 9;
    }
}

/* Cue routine of scene 0x4A shot 4: the slot 0 actor takes action 2, and action 3 at cue time 0x29. */
void Scene4A_cue_4_0(SCENE_WORK *scene) {
    OBJ_WORK *slot0;
    OBJ_WORK *slot0_again;

    if (scene->cue_time == 0) {
        slot0 = (void *)scene->actors[0];
        slot0->act = 2;
        slot0->step = 0;
    }
    if (scene->cue_time == 0x29) {
        slot0_again = (void *)scene->actors[0];
        slot0_again->act = 3;
        slot0_again->step = 0;
    }
}

/* Cue routine of scene 0x4A shot 5: the slot 0 actor takes action 4. */
void Scene4A_cue_5_0(SCENE_WORK *scene) {
    OBJ_WORK *slot0;

    if (scene->cue_time == 0) {
        slot0 = (void *)scene->actors[0];
        slot0->act = 4;
        slot0->step = 0;
    }
}

/* Cue routine of scene 0x4A shot 6: moves to area 1, hides slots 0, 1 and 3 and shows slots 4 and 2. */
void Scene4A_cue_6_0(SCENE_WORK *scene) {
    OBJ_WORK *obj;
    s32 mask = ~2;

    if (scene->cue_time == 0) {
        Scene4A_area_change_set(1);
        obj = scene->actors[0];
        obj->flags &= mask;
        obj = scene->actors[1];
        obj->flags &= mask;
        obj = scene->actors[3];
        obj->flags &= mask;
        obj = scene->actors[4];
        obj->flags |= 2;
        obj = scene->actors[2];
        obj->flags |= 2;
    }
}

/* Cue routine of scene 0x4A shot 7: moves back to area 0 with slots 0, 1 and 3 shown; the slot 0 actor takes
   actions 5, 6, 7 and 8 at cue times 0, 0x46, 0x73 and 0xAA. */
void Scene4A_cue_7_0(SCENE_WORK *scene) {
    OBJ_WORK *obj;
    s32 mask = ~2;

    if (scene->cue_time == 0) {
        Scene4A_area_change_set(0);
        obj = scene->actors[0];
        obj->act = 5;
        obj->step = 0;
        obj->heading = 0xA28;
        obj->flags |= 2;
        obj = scene->actors[1];
        obj->flags |= 2;
        obj = scene->actors[3];
        obj->flags |= 2;
        obj = scene->actors[4];
        obj->flags &= mask;
        obj = scene->actors[2];
        obj->flags &= mask;
    }
    if (scene->cue_time == 0x46) {
        obj = scene->actors[0];
        obj->act = 6;
        obj->step = 0;
        obj->flags |= 2;
    }
    if (scene->cue_time == 0x73) {
        obj = scene->actors[0];
        obj->act = 7;
        obj->step = 0;
        obj->flags |= 2;
    }
    if (scene->cue_time == 0xAA) {
        obj = scene->actors[0];
        obj->act = 8;
        obj->step = 0;
        obj->flags |= 2;
    }
}

/* Cue routine of scene 0x4A shot 8: slot 1 takes action 1 with its animation held (byte 0xD) for ten frames; the
   slot 3 actor is hidden. */
void Scene4A_cue_8_0(SCENE_WORK *scene) {
    OBJ_WORK *obj;

    if (scene->cue_time == 0) {
        obj = scene->actors[1];
        obj->act = 1;
        obj->step = 0;
        obj->xD = 1;
        obj = scene->actors[3];
        obj->flags &= 0xFD;
    }
    if (scene->cue_time == 0xA) {
        obj = scene->actors[1];
        obj->xD = 0;
    }
}

/* Cue routine of scene 0x4A shot 9: the slot 1 actor takes action 2. */
void Scene4A_cue_9_0(SCENE_WORK *scene) {
    OBJ_WORK *slot1;

    if (scene->cue_time == 0) {
        slot1 = (void *)scene->actors[1];
        slot1->act = 2;
        slot1->step = 0;
    }
}

void Screen_fade_start(s32);

/* Cue routine of scene 0x4A shot 10: moves to area 1, shows slots 4 and 2 in place of 0, 1 and 3 and moves each of
   the two on one step; fades at cue time 0x352. */
void Scene4A_cue_10_0(SCENE_WORK *scene) {
    OBJ_WORK *obj;
    s32 mask = ~2;

    if (scene->cue_time == 0) {
        Scene4A_area_change_set(1);
        obj = scene->actors[0];
        obj->flags &= mask;
        obj = scene->actors[1];
        obj->flags &= mask;
        obj = scene->actors[3];
        obj->flags &= mask;
        obj = scene->actors[4];
        obj->flags |= 2;
        obj->step++;
        obj = scene->actors[2];
        obj->flags |= 2;
        obj->step++;
    }
    if (scene->cue_time == 0x352) {
        Screen_fade_start(0xB);
    }
}

/* Cue routine of scene 0x4A shot 11: swaps through three background layers, shows the Clear Time text
   and, after up to 0x5DC frames or Start, fades and moves the scene on. */
void Scene4A_cue_11_0(SCENE_WORK *scene) {
    typedef struct { u8 bits; } ObjectFlags;
    s32 Obj_work_flag_change();
    s32 Game_clear_time_text_set();
    s32 MojiTaskExec();
    s32 MojiTaskKill();
    extern s16 Screen_fade_state;
    extern s32 Clear_time_msg_script;
    extern u8 Bg_layers;
    extern u8 Bg_layer1_flags;
    extern u8 Bg_layer2_flags;
    extern u16 Pad_pressed;

    switch (scene->substep) {
    case 0:
        if (Screen_fade_state == 0) {
            ((ObjectFlags *)&Bg_layers)->bits &= 0xFC;
            Bg_layer1_flags |= 3;
            Obj_work_flag_change(0x56, 0x80);
            Screen_fade_start(2);
            scene->timer = 0;
            scene->substep++;
        }
        break;
    case 1:
        if (scene->timer == 0x12C) {
            Screen_fade_start(0xA);
            scene->substep++;
        }
        break;
    case 2:
        if (Screen_fade_state == 0) {
            ((ObjectFlags *)&Bg_layer1_flags)->bits &= 0xFC;
            Bg_layer2_flags |= 3;
            Screen_fade_start(2);
            scene->timer = 0;
            scene->substep++;
            Game_clear_time_text_set();
            MojiTaskExec(0, Clear_time_msg_script, -1);
        }
        break;
    case 3:
        if (scene->timer == 0x12C) {
            scene->substep++;
        }
        break;
    case 4:
        if (scene->timer == 0x5DC || (Pad_pressed & 8)) {
            Screen_fade_start(0xB);
            scene->substep++;
        }
        break;
    case 5:
        if (Screen_fade_state == 0) {
            scene->step++;
            MojiTaskKill();
        }
        break;
    }
    (scene->timer)++;
}

extern u8 Scene4A_cue_tbl[];
extern u8 Scene4A_camera_script[];
extern u8 Scene4A_actor_entry[];
void Sce_camera_start(s32, s32, s32);
void Sce_script_set(void *, void *);
void Sce_actor_spawn(u8 *);

/* Takes the camera, gives scene 0x4A its cue list and camera script and spawns its seven actors. */
void Scene4A_cue_start(void) {
    s32 i;

    Sce_camera_start(0, 0, 0);
    Sce_script_set(Scene4A_cue_tbl, Scene4A_camera_script);
    for (i = 0; i < 7; i++) {
        Sce_actor_spawn(&Scene4A_actor_entry[i * 0x14]);
    }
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
void Scene4A_cue_run(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

typedef struct {
    /* 0x00 */ u8 active;
    /* 0x01 */ u8 pad01[3];
    /* 0x04 */ u8 step;
    /* 0x05 */ u8 pad05[7];
    /* 0x0C */ s32 timer;
} Event_80100B34;

typedef struct {
    u8 bits;
} Flags_80100B34;

void Task_chain(void *);
void Cd_xa_control(s32, s32, s32);
void Cd_xa_play(s32);
s32 Cd_reading_check();
void Sce_camera_move();
void Sce_cue_update();
void Camera_reset();
s32 Pl_control_take_try(void *);
void Pl_control_return(void *);
void Scene4A_cue_run(ENTITY_WORK *work);
extern s32 Code800133D8_work;
extern u8 Title_task[];
extern s16 Screen_fade_state;
extern s8 Camera_mode;
extern u8 Game_start_flags;
extern u8 Player_work[];

/* Scene 0x4A: holds the player, plays XA clip 0x2001000A, runs the cues and at the end gives control
   back and chains this task into the title screen task. */
void Scene4A_main(Event_80100B34 *scene) {
    switch (scene->step) {
    case 0:
        if (Pl_control_take_try(Player_work) != 0) {
            ((Flags_80100B34 *)Player_work)->bits &= 0xFC;
            Cd_xa_play(0x2001000A);
            scene->step++;
        }
        break;
    case 1:
        if (Cd_reading_check() != 0) {
            scene->timer = 1;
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
        ((void (*)(void *))Scene4A_cue_start)(scene);
        scene->step++;
    case 4:
    case 5:
        Scene4A_cue_run(scene);
        Sce_camera_move();
        Sce_cue_update();
        if (scene->step == 5 && Screen_fade_state == 0) {
            Cd_xa_control(0, 1, 0);
            scene->active = 0;
            ((Flags_80100B34 *)Player_work)->bits |= 1;
            Pl_control_return(Player_work);
            Camera_mode = 1;
            Camera_reset();
            Code800133D8_work = 0;
            ((Flags_80100B34 *)&Game_start_flags)->bits &= 0x7F;
            Task_chain(Title_task);
        }
        break;
    }
}

extern ScriptState Big_actor09_face_a_state;

s32 Uv_cell_offset(u8, s32, s32, s32);
void Model_part_uv_copy(void *, s32, s32);

/* Restarts the frame count of the first texture animation and shows its current cell: model part 0x0F takes
 * the texture coordinates of part 0x10, moved to the cell. */
void Big_actor09_face_a_show(OBJ_WORK *actor) {
    s32 offset;

    Big_actor09_face_a_state.frame = 0;
    offset = Uv_cell_offset(*Big_actor09_face_a_state.entry, 0x33, 0x37, 5);
    Model_part_uv_copy(actor->model, 0x10000F, offset);
}

extern ScriptState Big_actor09_face_b_state;

/* Restarts the frame count of the second texture animation and shows its current cell: model part 0x11
 * takes the texture coordinates of part 0x12, moved to the cell. */
void Big_actor09_face_b_show(OBJ_WORK *actor) {
    s32 offset;

    Big_actor09_face_b_state.frame = 0;
    offset = Uv_cell_offset(*Big_actor09_face_b_state.entry, 0x33, 0x37, 5);
    Model_part_uv_copy(actor->model, 0x120011, offset);
}

typedef struct { s16 value, frames; } Entry_801031F0;

#define FRAMES_801031F0(track) (((Entry_801031F0 *)(track).entry)->frames)

/* One frame of two texture animations (lists of cell and frame count). A negative count jumps back in the
 * list, zero stops, otherwise the cell stays that many frames. */
void Big_actor09_face_anim_step(void *actor) {
    if (FRAMES_801031F0(Big_actor09_face_a_state) != 0) {
        if (FRAMES_801031F0(Big_actor09_face_a_state) < 0) {
            Big_actor09_face_a_state.entry += FRAMES_801031F0(Big_actor09_face_a_state) * 4;
            ((void (*)(void *))Big_actor09_face_a_show)(actor);
        } else if (++Big_actor09_face_a_state.frame == FRAMES_801031F0(Big_actor09_face_a_state)) {
            Big_actor09_face_a_state.entry += 4;
            ((void (*)(void *))Big_actor09_face_a_show)(actor);
        }
    }
    if (FRAMES_801031F0(Big_actor09_face_b_state) != 0) {
        if (FRAMES_801031F0(Big_actor09_face_b_state) < 0) {
            Big_actor09_face_b_state.entry += FRAMES_801031F0(Big_actor09_face_b_state) * 4;
            ((void (*)(void *))Big_actor09_face_b_show)(actor);
        } else if (++Big_actor09_face_b_state.frame == FRAMES_801031F0(Big_actor09_face_b_state)) {
            Big_actor09_face_b_state.entry += 4;
            ((void (*)(void *))Big_actor09_face_b_show)(actor);
        }
    }
}
#undef FRAMES_801031F0

struct SCENE_WORK;
extern struct SCENE_WORK Scene_work;
extern FaceCue *Big_actor09_face_a_cue_ptr, *Big_actor09_face_b_cue_ptr;
extern u8 *Big_actor09_face_a_list_tbl[], *Big_actor09_face_b_list_tbl[];
extern ScriptState Big_actor09_face_a_state, Big_actor09_face_b_state;
void Big_actor09_face_anim_step(void *);

/* When the next cue of either texture animation is due (scene shot and part, and time in the part), starts
 * that list; then steps both animations. A shot byte of 0xFF ends a cue list. */
void Big_actor09_face_cue_step(void *actor) {
    CueScene *scene = (CueScene *)&Scene_work;

    if (*(u8 *)&Big_actor09_face_a_cue_ptr->scene != 0xFF && Big_actor09_face_a_cue_ptr->scene == scene->scene &&
        Big_actor09_face_a_cue_ptr->time == scene->time) {
        Big_actor09_face_a_state.entry = Big_actor09_face_a_list_tbl[Big_actor09_face_a_cue_ptr->frames];
        Big_actor09_face_a_show(actor);
        Big_actor09_face_a_cue_ptr++;
    }
    if (*(u8 *)&Big_actor09_face_b_cue_ptr->scene != 0xFF && Big_actor09_face_b_cue_ptr->scene == scene->scene &&
        Big_actor09_face_b_cue_ptr->time == scene->time) {
        Big_actor09_face_b_state.entry = Big_actor09_face_b_list_tbl[Big_actor09_face_b_cue_ptr->frames];
        Big_actor09_face_b_show(actor);
        Big_actor09_face_b_cue_ptr++;
    }
    Big_actor09_face_anim_step(actor);
}

void Obj_model_set(s32, s32);
extern FaceCue Big_actor09_face_a_cue_tbl;
extern FaceCue Big_actor09_face_b_cue_tbl;

/* Init: sets the model, scale 0x200 and colour 0x4210, points the two face tracks at their cue lists
   and goes to mode 1. */
void Big_actor09_init(OBJ_WORK *actor) {
    Obj_model_set((s32)actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x42100200;
    Big_actor09_face_a_cue_ptr = &Big_actor09_face_a_cue_tbl;
    Big_actor09_face_b_cue_ptr = &Big_actor09_face_b_cue_tbl;
    actor->mode++;
}

void Obj_anim_set(void *, s32, s32);

/* On the first step starts animation 1; after that does nothing. */
void Big_actor09_act_anim1(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 1, 0);
        actor->step++;
    }
}

/* On the first step, starts animation 2 and advances. */
void Big_actor09_act_anim2(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 2, 0);
        actor->step++;
    }
}

/* On the first step, starts animation 3 and advances. */
void Big_actor09_act_anim3(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 3, 0);
        actor->step++;
    }
}

extern s32 (*Big_actor09_act_tbl[])();

/* One frame: runs the action of byte 9, rounds the position and steps the animation unless byte 0xD
   is set, then updates the two face tracks. */
void Big_actor09_play(OBJ_WORK *actor) {
    Big_actor09_act_tbl[actor->act]();
    if ((s8)actor->xD == 0) {
        Vec_fixed_to_short(&actor->x_fixed, &actor->x);
        Obj_anim_step(actor);
    }
    Big_actor09_face_cue_step(actor);
}

void Big_actor09_init(OBJ_WORK *work);
void Big_actor09_play(OBJ_WORK *work);

/* Runs the init routine while byte 8 is 0, then the frame routine every frame. */
void Big_actor09_main(OBJ_WORK *actor) {
    if (actor->mode == 0) {
        Big_actor09_init(actor);
    }
    Big_actor09_play(actor);
}

extern ScriptState Big_actor0B_face_a_state;

/* Restarts the frame count of the first texture animation and shows its current cell: model part 0x10 takes
 * the texture coordinates of part 0x11, moved to the cell. */
void Big_actor0B_face_a_show(BIG_ACTOR0B_WORK *actor) {
    s32 offset;

    Big_actor0B_face_a_state.frame = 0;
    offset = Uv_cell_offset(*Big_actor0B_face_a_state.entry, 0x2A, 0x40, 6);
    Model_part_uv_copy(actor->model, 0x110010, offset);
}

extern ScriptState Big_actor0B_face_b_state;

/* Restarts the frame count of the second texture animation and shows its current cell: model part 0x12
 * takes the texture coordinates of part 0x13, moved to the cell. */
void Big_actor0B_face_b_show(BIG_ACTOR0B_WORK *actor) {
    s32 offset;

    Big_actor0B_face_b_state.frame = 0;
    offset = Uv_cell_offset(*Big_actor0B_face_b_state.entry, 0x2A, 0x40, 6);
    Model_part_uv_copy(actor->model, 0x130012, offset);
}

typedef struct { s16 value, frames; } Entry_80103C6C;

#define FRAMES_80103C6C(track) (((Entry_80103C6C *)(track).entry)->frames)

/* One frame of two texture animations (lists of cell and frame count). A negative count jumps back in the
 * list, zero stops, otherwise the cell stays that many frames. */
void Big_actor0B_face_anim_step(void *actor) {
    if (FRAMES_80103C6C(Big_actor0B_face_a_state) != 0) {
        if (FRAMES_80103C6C(Big_actor0B_face_a_state) < 0) {
            Big_actor0B_face_a_state.entry += FRAMES_80103C6C(Big_actor0B_face_a_state) * 4;
            ((void (*)(void *))Big_actor0B_face_a_show)(actor);
        } else if (++Big_actor0B_face_a_state.frame == FRAMES_80103C6C(Big_actor0B_face_a_state)) {
            Big_actor0B_face_a_state.entry += 4;
            ((void (*)(void *))Big_actor0B_face_a_show)(actor);
        }
    }
    if (FRAMES_80103C6C(Big_actor0B_face_b_state) != 0) {
        if (FRAMES_80103C6C(Big_actor0B_face_b_state) < 0) {
            Big_actor0B_face_b_state.entry += FRAMES_80103C6C(Big_actor0B_face_b_state) * 4;
            ((void (*)(void *))Big_actor0B_face_b_show)(actor);
        } else if (++Big_actor0B_face_b_state.frame == FRAMES_80103C6C(Big_actor0B_face_b_state)) {
            Big_actor0B_face_b_state.entry += 4;
            ((void (*)(void *))Big_actor0B_face_b_show)(actor);
        }
    }
}
#undef FRAMES_80103C6C

struct SCENE_WORK;
extern struct SCENE_WORK Scene_work;
extern FaceCue *Big_actor0B_face_a_cue_ptr, *Big_actor0B_face_b_cue_ptr;
extern u8 *Big_actor0B_face_list_tbl[], *Big_actor0B_face_list_tbl[];
extern ScriptState Big_actor0B_face_a_state, Big_actor0B_face_b_state;
void Big_actor0B_face_anim_step(void *);

/* Starts the next frame list on either face track when its cue's shot, part and part time match the
   running scene, then steps both tracks. */
void Big_actor0B_face_cue_run(void *actor) {
    CueScene *scene = (CueScene *)&Scene_work;

    if (*(u8 *)&Big_actor0B_face_a_cue_ptr->scene != 0xFF && Big_actor0B_face_a_cue_ptr->scene == scene->scene &&
        Big_actor0B_face_a_cue_ptr->time == scene->time) {
        Big_actor0B_face_a_state.entry = Big_actor0B_face_list_tbl[Big_actor0B_face_a_cue_ptr->frames];
        Big_actor0B_face_a_show(actor);
        Big_actor0B_face_a_cue_ptr++;
    }
    if (*(u8 *)&Big_actor0B_face_b_cue_ptr->scene != 0xFF && Big_actor0B_face_b_cue_ptr->scene == scene->scene &&
        Big_actor0B_face_b_cue_ptr->time == scene->time) {
        Big_actor0B_face_b_state.entry = Big_actor0B_face_list_tbl[Big_actor0B_face_b_cue_ptr->frames];
        Big_actor0B_face_b_show(actor);
        Big_actor0B_face_b_cue_ptr++;
    }
    Big_actor0B_face_anim_step(actor);
}

extern FaceCue Big_actor0B_face_cue_tbl;

/* Init: sets the model, scale 0x200 and colour 0x4210, points both face tracks at one cue list, starts
   animation 0 and goes to mode 1. */
void Big_actor0B_init(OBJ_WORK *actor) {
    Obj_model_set((s32)actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x42100200;
    Big_actor0B_face_a_cue_ptr = &Big_actor0B_face_cue_tbl;
    Big_actor0B_face_b_cue_ptr = &Big_actor0B_face_cue_tbl;
    Obj_anim_set(actor, 0, 0);
    actor->mode++;
}

/* On the first step starts animation 1; after that does nothing. */
void Big_actor0B_act_anim1(BIG_ACTOR0B_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 1, 0);
        actor->step++;
    }
}

/* On the first step, starts animation 2 and advances. */
void Big_actor0B_act_anim2(BIG_ACTOR0B_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 2, 0);
        actor->step++;
    }
}

void Obj_move_by_heading(void *, s32, s32, s32);

/* Action 2: starts animation 3 and moves forward at 0x1A for 24 frames, then stays. */
void Big_actor0B_act_walk(BIG_ACTOR0B_WORK *actor) {
    u8 frames;
    u8 step;

    step = actor->step;
    switch (step) {                              /* irregular */
    case 0:
        actor->walk_frames = 0U;
        Obj_anim_set(actor, 3, 0);
        actor->step++;
        return;
    case 1:
        frames = actor->walk_frames + 1;
        actor->walk_frames = frames;
        if ((s8) frames == 0x18) {
            actor->step++;
        }
        Obj_move_by_heading(actor, 0x1A, 0, 0);
        return;
    }
}

/* On the first step, starts animation 4 and advances. */
void Big_actor0B_act_anim4(BIG_ACTOR0B_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 4, 0);
        actor->step++;
    }
}

/* On the first step starts animation 5; after that does nothing. */
void Big_actor0B_act_anim5(BIG_ACTOR0B_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 5, 0);
        actor->step++;
    }
}

/* On the first step starts animation 6; after that does nothing. */
void Big_actor0B_act_anim6(BIG_ACTOR0B_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 6, 0);
        actor->step++;
    }
}

/* On the first step starts animation 7; after that does nothing. */
void Big_actor0B_act_anim7(BIG_ACTOR0B_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 7, 0);
        actor->step++;
    }
}

/* Action 7: plays animation 8, then animation 9 when it reaches pose frame 4 (first byte of the
   current animation step, at 0x98). */
void Big_actor0B_act7(OBJ_WORK *actor) {
    switch (actor->step) {
    case 0:
        Obj_anim_set(actor, 8, 0);
        actor->step++;
        break;
    case 1:
        if (*actor->anim_step == 4) {
            Obj_anim_set(actor, 9, 0);
            actor->step++;
        }
        break;
    }
}

/* Action 8: plays animation 10, then animation 11 when it reaches pose frame 31 (first byte of the
   current animation step, at 0x98). */
void Big_actor0B_act8(OBJ_WORK *actor) {
    switch (actor->step) {
    case 0:
        Obj_anim_set(actor, 10, 0);
        actor->step++;
        break;
    case 1:
        if (*actor->anim_step == 31) {
            Obj_anim_set(actor, 11, 0);
            actor->step++;
        }
        break;
    }
}

extern s32 (*Big_actor0B_act_tbl[])();

/* One frame: runs the action of byte 9, rounds the position and steps the animation unless byte 0xD
   is set, then updates the two face tracks. */
void Big_actor0B_play(BIG_ACTOR0B_WORK *actor) {
    Big_actor0B_act_tbl[actor->act]();
    if ((s8)actor->anim_hold == 0) {
        Vec_fixed_to_short(&actor->x_fixed, &actor->x);
        Obj_anim_step(actor);
    }
    Big_actor0B_face_cue_run(actor);
}

void Big_actor0B_init(OBJ_WORK *work);
void Big_actor0B_play(BIG_ACTOR0B_WORK *work);

/* Runs the init routine while byte 8 is 0, then the frame routine every frame. */
void Big_actor0B_main(OBJ_WORK *actor) {
    if (actor->mode == 0) {
        Big_actor0B_init(actor);
    }
    Big_actor0B_play(actor);
}

/* Init: sets the model, scale 0x200 on each axis and colour 0x4210 and goes to mode 1. */
void Actor00_init(OBJ_WORK *actor) {
    Obj_model_set((s32)actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x42100200;
    actor->mode++;
}

/* Action 0: starts animation 16 once. */
void Actor00_act0(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 16, 0);
        actor->step++;
    }
}

/* Starts animation 0 once and lets it run. */
void Actor00_play_act1(ACTOR00_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 0, 0);
        actor->step++;
    }
}

void Vec_fixed_to_short(u8 *, u8 *);
void Obj_anim_step(u8 *);
extern s32 (*Actor00_play_act_tbl[])();

/* Play: runs the action of byte 9. Then, unless byte 0xD is set, rounds the position and steps the
   animation. */
void Actor00_play(ACTOR00_WORK *actor) {
    Actor00_play_act_tbl[actor->act]();
    if (actor->repeat_count == 0) {
        Vec_fixed_to_short(&actor->x_fixed, &actor->x);
        Obj_anim_step(actor);
    }
}

void Actor00_init(OBJ_WORK *work);
void Actor00_play(ACTOR00_WORK *work);

/* Runs the init routine while byte 8 is 0, then the frame routine every frame. */
void Actor00_main(OBJ_WORK *actor) {
    if (actor->mode == 0) {
        Actor00_init(actor);
    }
    Actor00_play(actor);
}

/* Action 0: moves forward at 0x100 every frame. */
void Actor0A_act_forward(void *actor) {
    Obj_move_by_heading(actor, 0x100, 0, 0);
}

/* Does nothing. */
void Actor0A_act1(EVE_WORK *work) {
}

extern s32 (*Actor0A_act_tbl[])(u8 *);

/* Sets up on the first frame (model, scale 0xC8, colour 0x4210, animation 0), then every frame runs
   the action of byte 9 and steps the animation. */
void Actor0A_main(OBJ_WORK *actor) {
    if (actor->mode == 0) {
        Obj_model_set((s32)actor, 0);
        *(s32 *)&actor->scale_x = 0xC800C8;
        *(s32 *)&actor->scale_z = 0x421000C8;
        Obj_anim_set(actor, 0, 0);
        actor->mode++;
    }
    Actor0A_act_tbl[actor->act](actor);
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
    Obj_anim_step(actor);
}

/* Init: sets the model, scale 0x200 on each axis and colour 0x4210 and goes to mode 1. */
void Actor5F_init(OBJ_WORK *actor) {
    Obj_model_set((s32)actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x42100200;
    actor->mode++;
}

s32 rsin(s32);

/* Action 0: starts animation 1, then bobs the height 10 units up and down on a sine of the counter at
   0xC. In step 2 it also drifts -1 a frame along z. */
void Actor5F_act_bob(OBJ_WORK *actor) {
    u8 phase;
    u8 step;

    step = actor->step;
    switch (step) {                              /* irregular */
    case 1:
        break;
    case 0:
        Obj_anim_set(actor, 1, 0);
        actor->step++;
        break;
    case 2:
        actor->z_fixed += 0xFFFF0000;
        break;
    }
    phase = actor->xC + 1;
    actor->xC = phase;
    actor->y_fixed = (s32) (rsin((s32) (phase << 0x18) >> 0x13) * 0xA0);
}

void Vec_fixed_to_short(u8 *, u8 *);
void Obj_anim_step(u8 *);
extern s32 (*Actor5F_act_tbl[])();

/* Play: runs the action of byte 9. Then, unless byte 0xD is set, rounds the position and steps the
   animation. */
void Actor5F_play(OBJ_WORK *actor) {
    Actor5F_act_tbl[actor->act]();
    if ((s8)actor->xD == 0) {
        Vec_fixed_to_short(&actor->x_fixed, &actor->x);
        Obj_anim_step(actor);
    }
}

void Actor5F_init(OBJ_WORK *work);
void Actor5F_play(OBJ_WORK *work);

/* Runs the init routine while byte 8 is 0, then the frame routine every frame. */
void Actor5F_main(OBJ_WORK *actor) {
    if (actor->mode == 0) {
        Actor5F_init(actor);
    }
    Actor5F_play(actor);
}

/* Init: sets the model, scale 0x200 and animation 0, gives six parts the colour 0x4210 (part 3 also its
   semi-transparent bit), zeroes the turn angle at 0xE and goes to mode 1. */
void Actor60_init(ACTOR60_WORK *actor) {
    s32 i;
    u16 color;

    Obj_model_set((s32)actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x200;
    Obj_anim_set(actor, 0, 0);
    color = 0x4210;
    for (i = 5; i >= 0; i--) {
        *(u16 *)((u8 *)actor + i * 8 + 0x186) = color;
    }
    actor->turn_angle = 0;
    actor->part3_color |= 0x8000;
    actor->mode++;
}

s32 rsin(s32);

/* Action 0: starts animation 0, then bobs the height 10 units up and down on a sine of the counter at
   0xC. In step 2 it also drifts -1 a frame along z. */
void Actor60_act_bob(OBJ_WORK *actor) {
    u8 phase;
    u8 step;

    step = actor->step;
    switch (step) {                              /* irregular */
    case 1:
        break;
    case 0:
        Obj_anim_set(actor, 0, 0);
        actor->step++;
        break;
    case 2:
        actor->z_fixed += 0xFFFF0000;
        break;
    }
    phase = actor->xC + 1;
    actor->xC = phase;
    actor->y_fixed = (s32) (rsin((s32) (phase << 0x18) >> 0x13) * 0xA0);
}

void Vec_fixed_to_short(u8 *, u8 *);
void Obj_anim_step(u8 *);
extern s32 (*Actor60_act_tbl[])();

/* Play: runs the action of byte 9. Then, unless byte 0xD is set, rounds the position and steps the
   animation. */
void Actor60_play(OBJ_WORK *actor) {
    Actor60_act_tbl[actor->act]();
    if ((s8)actor->xD == 0) {
        Vec_fixed_to_short(&actor->x_fixed, &actor->x);
        Obj_anim_step(actor);
    }
}

typedef struct { s32 m[8]; } PropMatrix;
void MulMatrix(void *, void *);
void RotMatrixY(s32, void *);
void Actor60_init(ACTOR60_WORK *);

/* Sets up on the first frame, runs the action, then turns the angle at 0xE by 4 a frame and applies
   that yaw to the part matrices at 0x248 and 0x288. */
void Actor60_main(ACTOR60_WORK *actor) {
    PropMatrix yaw;
    PropMatrix copy;

    if (actor->mode == 0) {
        Actor60_init(actor);
    }
    Actor60_play(actor);
    actor->turn_angle += 4;
    yaw.m[0] = 0x1000;
    yaw.m[1] = 0;
    yaw.m[2] = 0x1000;
    yaw.m[3] = 0;
    yaw.m[4] = 0x1000;
    yaw.m[5] = 0;
    yaw.m[6] = 0;
    yaw.m[7] = 0;
    RotMatrixY((s16)actor->turn_angle, &yaw);
    copy = yaw;
    MulMatrix((u8 *)actor + 0x248, &copy);
    MulMatrix((u8 *)actor + 0x288, &yaw);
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

