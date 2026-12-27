#include "common.h"
#include "rock_neo/effect_kinds.h"
#include "rock_neo/obj_work.h"
#include "rock_neo/scene_work.h"
#include "rock_neo/shot_kinds.h"
#include "rock_neo/small_obj_kinds.h"
#include "stage_actor_update.h"
#include "stage_face_track.h"
#include "stage_face_anim.h"
#include "stage_spawn_actor.h"
#include "stage_npc.h"
#include "stage_npc_actor.h"
#include "stage_talk_update.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"
#include "stage_falling_part.h"
#include "stage_treasure_event.h"
#include "auto_draft.h"

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - event step */
} EVE_WORK;

typedef struct SCE_TBL {
    u32  num;
    u8  *list;
} SCE_TBL;

void Sce_actor_spawn_table(SCE_TBL *st);
void St0D_area0_block_set(int);
extern SCE_TBL St0D_area0_phase6_actor_tbl;
extern SCE_TBL St0D_area0_phase8_actor_tbl;
extern SCE_TBL St0D_area0_phase9_actor_tbl;
extern SCE_TBL St0D_area0_phase10_actor_tbl;

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*Scene20_step_tbl[])(u8 *);
extern void (*Scene22_step_tbl[])(u8 *);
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
extern void (*Actor55_mode_tbl[])(u8 *);
extern void (*Eve_work04_mode_tbl[])(u8 *);
extern void (*Small_obj19_mode_tbl[])(u8 *);
extern void (*Small_obj19_act_tbl[])(u8 *);
extern void (*Effect15_rear_mode_tbl[])(u8 *);
extern void (*Effect15_front_mode_tbl[])(u8 *);
extern void (*Effect15_front_small_mode_tbl[])(u8 *);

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

extern u8 Player_weapon_mode[];
s32 Bg_init();
s32 Obj_list_create();
s32 Area_look_load();
s32 Area_map_set();
extern u8 Sce_area_step;
extern s8 Game_area_no;
extern s8 Area_change_pos_from_list;
void St0D_exit_locks_set(void);

typedef struct { u8 x, y, w, h; u32 *data; } TexRect_801001EC;
typedef struct {
    u8 x, y, right, bottom;
    s16 w, h;
    void *data;
    u32 buffer;
    void *table;
} TexSlot_801001EC;
typedef struct { u8 b[0x28]; } Panel_801001EC;
typedef struct { u8 b[8]; } Part_801001EC;
typedef struct { u8 on; } Flag_801001EC;
#define SLOT_801001EC ((TexSlot_801001EC *)0x1F800040)

/* Sets up an area of the stage: background layers, the map grid, block table and exit table in scratch
   memory, the object list, the block looks, no on-screen map, the area routine's step and the exit locks. Also
   clears Player_weapon_mode. */
void Stage_area_enter(void) {
    extern s32 Stage_area_bg_tbl[];
    extern void *Stage_obj_list_tbl[];
    extern void *Stage_area_exit_tbl[];
    extern Panel_801001EC Stage_area_light_tbl[];
    extern Part_801001EC Stage_block_look_tbl[];
    extern s32 Stage_area_block_look_index_tbl[];
    extern TexRect_801001EC Map_area_grids[];
    s8 *room = &Game_area_no;
    s32 i;
    void *tex;
    void *data;

    ((void (*)(s32))Bg_init)(Stage_area_bg_tbl[*room]);
    i = *room;
    SLOT_801001EC->w = Map_area_grids[i].w;
    SLOT_801001EC->h = Map_area_grids[i].h;
    SLOT_801001EC->x = Map_area_grids[i].x;
    SLOT_801001EC->y = Map_area_grids[i].y;
    SLOT_801001EC->right = SLOT_801001EC->w + SLOT_801001EC->x;
    SLOT_801001EC->bottom = SLOT_801001EC->h + SLOT_801001EC->y;
    data = Map_area_grids[i].data;
    ((Flag_801001EC *)&Player_weapon_mode)->on = 0;
    tex = Stage_obj_list_tbl[i];
    SLOT_801001EC->buffer = 0x8015C000;
    SLOT_801001EC->data = data;
    SLOT_801001EC->table = Stage_area_exit_tbl[i];
    ((void (*)(void *, s32))Obj_list_create)(tex, Area_change_pos_from_list);
    ((void (*)(void *, void *))Area_look_load)(&Stage_block_look_tbl[Stage_area_block_look_index_tbl[*room]], &Stage_area_light_tbl[*room]);
    ((void (*)(s32))Area_map_set)(0);
    *(s32 *)&Sce_area_step = 0;
    St0D_exit_locks_set();
}
#undef SLOT_801001EC

void Sce_actor_tbl_clear(void);
void Sce_exit_lock_set_list(void *, void *);
extern u8 St0D_exit_lock_tbl[];
extern u8 St0D_phase_exit_lock_tbl[];
extern s8 Game_story_phase;
extern u8 Sce_area_step;
/* Empties the scene actor slots, sets the exit locks from a common list and the list of the
 * story phase, and clears the area routine's step. */
void St0D_exit_locks_set(void) {
    Sce_actor_tbl_clear();
    Sce_exit_lock_set_list(St0D_exit_lock_tbl, St0D_phase_exit_lock_tbl + Game_story_phase * 8);
    *(s32 *) &Sce_area_step = 0;
}

extern s8 Game_area_no;
extern u8 Sce_area_work[];
extern void (**St07_area_run_tbl[])(void *);
/* Runs the area's own routine, picked by story phase and then area, on the area
   routine's work record. */
void Stage_event_check(void) {
    St07_area_run_tbl[Game_story_phase][Game_area_no](&Sce_area_work);
}

extern SCE_TBL St0D_area0_phase2_actor_tbl;

/* Area routine of area 0: once, spawns the actor table and sets up the map block (look 0). */
void St0D_area0_phase2_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        Sce_actor_spawn_table(&St0D_area0_phase2_actor_tbl);
        St0D_area0_block_set(0);
        work->step++;
    }
}

s32 Sce_flag_test(M2C_UNK);
extern SCE_TBL St0D_area1_phase2_actor_tbl;

/* Area routine of area 1: once, spawns the actor table; sets flag 0x7E1 while story flag 0x31
 * is off and 0x7E3 while 0x32 is off. */
void St0D_area1_phase2_run(void *work) {
    if (M2C_FIELD(work, u8 *, 5) == 0) {
        Sce_actor_spawn_table(&St0D_area1_phase2_actor_tbl);
        if (Sce_flag_test(0x31) == 0) {
            Sce_flag_on(0x7E1);
        }
        if (Sce_flag_test(0x32) == 0) {
            Sce_flag_on(0x7E3);
        }
        M2C_FIELD(work, u8 *, 5) = (u8) (M2C_FIELD(work, u8 *, 5) + 1);
    }
}

/* Area routine of area 0: once, spawns the actor table and sets up the map block (look 0). */
void St0D_area0_phase3_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        Sce_actor_spawn_table(&St0D_area0_phase2_actor_tbl);
        St0D_area0_block_set(0);
        work->step++;
    }
}

s32 Sce_flag_test(M2C_UNK);

/* Area routine of area 1: once, spawns the actor table; sets flag 0x7E1 while story flag 0x31
 * is off and 0x7E3 while 0x32 is off. */
void St0D_area1_phase3_run(void *work) {
    if (M2C_FIELD(work, u8 *, 5) == 0) {
        Sce_actor_spawn_table(&St0D_area1_phase2_actor_tbl);
        if (Sce_flag_test(0x31) == 0) {
            Sce_flag_on(0x7E1);
        }
        if (Sce_flag_test(0x32) == 0) {
            Sce_flag_on(0x7E3);
        }
        M2C_FIELD(work, u8 *, 5) = (u8) (M2C_FIELD(work, u8 *, 5) + 1);
    }
}

M2C_UNK Sce_flag_off(M2C_UNK);
extern SCE_TBL St0D_area0_phase4_actor_tbl;
void St0D_area_change_fade_set(s8 arg0, s8 arg1);

/* Area routine of area 0: spawns the actor table and sets up the map block (look 1); then,
 * once flag 0x606 is on and no message shows, clears it and asks to go to area 4 of stage 0x0D. */
void St0D_area0_phase4_run(SCE_AREA_WORK *work) {
    switch (work->step) {
    case 0:
        Sce_actor_spawn_table(&St0D_area0_phase4_actor_tbl);
        St0D_area0_block_set(1);
        work->step++;
        break;
    case 1:
        if (!(*(s32 *)Moji_flag & 0x08000000) && Sce_flag_test(0x606)) {
            Sce_flag_off(0x606);
            St0D_area_change_fade_set(0xD, 4);
            work->step++;
        }
        break;
    }
}

s32 Sce_flag_test(M2C_UNK);

/* Area routine of area 1: once, spawns the actor table; sets flag 0x7E1 while story flag 0x31
 * is off and 0x7E3 while 0x32 is off. */
void St0D_area1_phase4_run(void *work) {
    if (M2C_FIELD(work, u8 *, 5) == 0) {
        Sce_actor_spawn_table(&St0D_area1_phase2_actor_tbl);
        if (Sce_flag_test(0x31) == 0) {
            Sce_flag_on(0x7E1);
        }
        if (Sce_flag_test(0x32) == 0) {
            Sce_flag_on(0x7E3);
        }
        M2C_FIELD(work, u8 *, 5) = (u8) (M2C_FIELD(work, u8 *, 5) + 1);
    }
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_event_start(M2C_UNK);
M2C_UNK Sce_flag_pick_2E0(M2C_UNK);

/* Area routine of area 4: the first time (flag 0x11) starts scene 0x20 and leaves only flag
 * 0x2EA of the group 0x2E0 to 0x2EB on. */
void St0D_area4_phase4_run(void) {
    if (Sce_flag_test(0x11) == 0) {
        Sce_flag_on(0x11);
        Sce_event_start(0x20);
        Sce_flag_pick_2E0(0x2EA);
    }
}

extern SCE_TBL St0D_area0_phase5_actor_tbl;

/* Area routine of area 0: spawns the actor table and sets up the map block and its prop
 * (look 2); starts scene 0x22 once flag 0x605 is on. */
void St0D_area0_phase5_run(SCE_AREA_WORK *work) {
    switch (work->step) {
    case 0:
        Sce_actor_spawn_table(&St0D_area0_phase5_actor_tbl);
        St0D_area0_block_set(2);
        work->step = 1;
        break;
    case 1:
        if (Sce_flag_test(0x605) != 0) {
            Sce_event_start(0x22);
            work->step = 0xFF;
        }
        break;
    }
}

s32 Sce_flag_test(M2C_UNK);
extern SCE_TBL St0D_area1_phase5_actor_tbl;

/* Area routine of area 1: once, spawns the actor table; sets flag 0x7E1 while story flag 0x31
 * is off and 0x7E3 while 0x32 is off. */
void St0D_area1_phase5_run(void *work) {
    if (M2C_FIELD(work, u8 *, 5) == 0) {
        Sce_actor_spawn_table(&St0D_area1_phase5_actor_tbl);
        if (Sce_flag_test(0x31) == 0) {
            Sce_flag_on(0x7E1);
        }
        if (Sce_flag_test(0x32) == 0) {
            Sce_flag_on(0x7E3);
        }
        M2C_FIELD(work, u8 *, 5) = (u8) (M2C_FIELD(work, u8 *, 5) + 1);
    }
}

/* Area routine of area 0: once, spawns the actor table and sets up the map block and its prop
 * (look 3). */
void St0D_area0_phase6_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&St0D_area0_phase6_actor_tbl);
        St0D_area0_block_set(3);
        evp->x4++;
    }
}

extern SCE_TBL St0D_area1_phase6_actor_tbl;

/* Area routine of area 1: once, spawns the actor table. */
void St0D_area1_phase6_run(void *work) {
    if (M2C_FIELD(work, u8 *, 5) == 0) {
        Sce_actor_spawn_table(&St0D_area1_phase6_actor_tbl);
        M2C_FIELD(work, u8 *, 5) = (u8) (M2C_FIELD(work, u8 *, 5) + 1);
    }
}

/* Area routine of area 0: once, spawns the actor table and sets up the map block and its prop
 * (look 3). */
void St0D_area0_phase7_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&St0D_area0_phase6_actor_tbl);
        St0D_area0_block_set(3);
        evp->x4++;
    }
}

/* Area routine of area 1: once, spawns the actor table. */
void St0D_area1_phase7_run(void *work) {
    if (M2C_FIELD(work, u8 *, 5) == 0) {
        Sce_actor_spawn_table(&St0D_area1_phase6_actor_tbl);
        M2C_FIELD(work, u8 *, 5) = (u8) (M2C_FIELD(work, u8 *, 5) + 1);
    }
}

/* Area routine of area 0: once, spawns the actor table and sets up the map block and its prop
 * (look 3). */
void St0D_area0_phase8_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&St0D_area0_phase8_actor_tbl);
        St0D_area0_block_set(3);
        evp->x4++;
    }
}

extern SCE_TBL St0D_area1_phase8_actor_tbl;

/* Area routine of area 1: once, spawns the actor table. */
void St0D_area1_phase8_run(void *work) {
    if (M2C_FIELD(work, u8 *, 5) == 0) {
        Sce_actor_spawn_table(&St0D_area1_phase8_actor_tbl);
        M2C_FIELD(work, u8 *, 5) = (u8) (M2C_FIELD(work, u8 *, 5) + 1);
    }
}

/* Area routine of area 0: once, spawns the actor table and sets up the map block and its prop
 * (look 3). */
void St0D_area0_phase9_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&St0D_area0_phase9_actor_tbl);
        St0D_area0_block_set(3);
        evp->x4++;
    }
}

extern SCE_TBL St0D_area1_phase9_actor_tbl;

/* Area routine of area 1: once, spawns the actor table. */
void St0D_area1_phase9_run(void *work) {
    if (M2C_FIELD(work, u8 *, 5) == 0) {
        Sce_actor_spawn_table(&St0D_area1_phase9_actor_tbl);
        M2C_FIELD(work, u8 *, 5) = (u8) (M2C_FIELD(work, u8 *, 5) + 1);
    }
}

/* Area routine of area 0: once, spawns the actor table and sets up the map block and its prop
 * (look 3). */
void St0D_area0_phase10_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&St0D_area0_phase10_actor_tbl);
        St0D_area0_block_set(3);
        evp->x4++;
    }
}

extern SCE_TBL St0D_area1_phase10_actor_tbl;

/* Area routine of area 1: once, spawns the actor table. */
void St0D_area1_phase10_run(void *work) {
    if (M2C_FIELD(work, u8 *, 5) == 0) {
        Sce_actor_spawn_table(&St0D_area1_phase10_actor_tbl);
        M2C_FIELD(work, u8 *, 5) = (u8) (M2C_FIELD(work, u8 *, 5) + 1);
    }
}

#include "stage_prop_80100ba4.h"
/* Sets the model of the map block at a fixed point for the given look (0 to 3): 0x1100 for
 * looks 0 and 1, 0x1200 for 2 and 3. Looks 2 and 3 also place a shot of kind 0x12, variant 3; in
 * look 2 its byte 0xD is 1 until story flag 0x12 is on, in look 3 it is 2. */
void St0D_area0_block_set(int look) {
    extern Vec_80100BA4 St0D_area0_block_pos;
    u8 *Shot_alloc();
    void Map_block_model_set();
    s32 Map_cell_get();
    s32 blockModel = 0x1100;
    Vec_80100BA4 at = St0D_area0_block_pos;
    Prop_80100BA4 *prop;

    switch (look) {
    case 0:
        break;
    case 1:
        break;
    case 2:
        blockModel = 0x1200;
        prop = (Prop_80100BA4 *)Shot_alloc();
        if (prop != NULL) {
            prop->active = 1;
            prop->kind = 0x12;
            prop->model = 3;
            prop->x = 0x700;
            prop->y = -1;
            prop->z = -0x4AA;
            prop->rotZ = 0;
            prop->rotX = 0;
            prop->step = 0;
            prop->fx = prop->x << 16;
            prop->fy = prop->y << 16;
            prop->fz = prop->z << 16;
            if (Sce_flag_test(0x12) != 0) {
                prop->mode = 0;
            } else {
                prop->mode = 1;
            }
            prop->rotY = 0;
        }
        break;
    case 3:
        blockModel = 0x1200;
        prop = (Prop_80100BA4 *)Shot_alloc();
        if (prop != NULL) {
            prop->active = 1;
            prop->kind = 0x12;
            prop->model = 3;
            prop->x = 0x700;
            prop->y = -1;
            prop->z = -0x4AA;
            prop->rotZ = 0;
            prop->rotX = 0;
            prop->rotY = 0;
            prop->step = 0;
            prop->mode = 2;
            prop->fx = prop->x << 16;
            prop->fy = prop->y << 16;
            prop->fz = prop->z << 16;
        }
        break;
    }
    Map_block_model_set(Map_cell_get(&at), blockModel);
}

extern s16 Area_change_pos;
extern s16 Area_change_pos_y;
extern s16 Area_change_pos_z;
extern s16 Area_change_heading;
extern s8 Area_change_state;
extern s8 Area_change_pos_from_list;
extern s8 Area_change_stage_no;
extern s8 Area_change_area_no;
extern s8 Area_change_fade_in;
extern s8 Area_change_fade_out;

/* Asks for an area change with fades (out 10, in 2) to the given stage and area, at position
 * 0,0,0 and heading 0. */
void St0D_area_change_fade_set(s8 stage, s8 area) {
    Area_change_state = 2;
    Area_change_stage_no = stage;
    Area_change_area_no = area;
    Area_change_pos = 0;
    Area_change_pos_y = 0;
    Area_change_pos_z = 0;
    Area_change_heading = 0;
    Area_change_pos_from_list = 0;
    Area_change_fade_out = 0xA;
    Area_change_fade_in = 2;
}

/* Scene 0x20: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene20_main(SCENE_WORK *scene) {
    Scene20_step_tbl[scene->step](scene);
}

/* Scene 0x20, step 0: takes the camera and spawns two scene actors; once the player can be
 * interrupted, hides the player, starts the streamed sound and goes on. */
void Scene20_cue_start(SCENE_WORK *scene) {
    extern u8 Scene20_start_actor_tbl[];
    extern u8 Scene20_start_camera[];
    extern u8 Scene20_start_cue_list[];
    extern void *Sce_camera_script;
    extern s8 Player_mode;
    extern s8 Player_action;
    SCENE_WORK *work = scene;
    M2C_UNK Cd_xa_play();
    M2C_UNK Sound_fade_request();
    M2C_UNK Sce_camera_start();
    M2C_UNK Sce_actor_spawn(M2C_UNK *);
    M2C_UNK Sce_camera_move();
    M2C_UNK Sce_cue_update();
    s32 Pl_control_take_try(void *);

    switch (work->substep) {
    case 0:
        Sce_camera_start(0, 0, 0);
        Sce_camera_script = Scene20_start_camera;
        work->cue = Scene20_start_cue_list;
        work->timer = 0;
        Sce_actor_spawn((M2C_UNK *)Scene20_start_actor_tbl);
        Sce_actor_spawn((M2C_UNK *)(Scene20_start_actor_tbl + 0x14));
        Sound_fade_request(0x10);
        work->substep++;
        /* fallthrough */
    case 1: {
        u8 *player = (u8 *)&Player_work;

        if (Pl_control_take_try(player) != 0) {
            Player_mode = 3;
            Player_action = 0;
            *player &= 0xFD;
            work->xA = 0;
            Cd_xa_play(0x20000012);
            work->substep = 0;
            work->step++;
        }
        break;
    }
    }
    Sce_camera_move();
    Sce_cue_update();
}

/* Scene 0x20, step 1: sets the camera script and cue list, then runs the current cue's routine each frame until
 * shot 0xFF. A skip asks for the area change and ends the step early.
 * Both arms of the test of actor are the same: it only keeps the two arguments in variables of
 * their own, set around the flag as in the original. */
void Scene20_cue_run(u8 *actor) {
    extern u8 Sound_fade_bits;
    extern s16 Screen_fade_state;
    extern u8 Sce_camera_script[];
    extern u8 Scene20_run_camera[];
    extern u8 Scene20_cue_tbl[];
    s32 Cd_reading_check();
    void Sce_cue_reset();
    u8 flags;
    s32 marked;
    s32 exit;
    s32 param;

    switch (actor[5]) {
    case 0:
        Sce_camera_move();
        if (Cd_reading_check() != 0) {
            Sce_cue_reset();
            *(u8 **)Sce_camera_script = Scene20_run_camera;
            *(u8 **)(actor + 0xA4) = Scene20_cue_tbl;
            actor[5]++;
        }
        break;
    case 1:
        if (actor[8] != 0xFF) {
            (*(void (**)(u8 *))(*(u8 **)(actor + 0xA4) + 4))(actor);
            if (Sce_skip_check() != 0) {
                flags = actor[0xA];
                if (!(flags & 0x80) && Sound_fade_bits == 0 && Screen_fade_state == 0) {
                    if (actor != NULL) {
                        exit = 1;
                        marked = flags | 1;
                        param = 0;
                    } else {
                        exit = 1;
                        marked = flags | 1;
                        param = 0;
                    }
                    actor[0xA] = marked;
                    St0D_area_change_set(exit, param);
                    goto advance;
                }
            }
        } else {
        advance:
            actor[5] = 0;
            actor[4]++;
        }
        Sce_camera_move();
        break;
    }
    Sce_cue_update();
}

extern u8 Camera_mode;
void Obj_work_flag_change();
void Cd_xa_control();
void Sce_phase_advance();
void Draw_scale_1();
void Camera_reset();
void Pl_control_return(void *);

/* Scene 0x20, step 2: stops the streamed sound; when the area change reaches state 2, gives the
 * player and camera back, advances the story phase, ends the scene and lets the change load. */
void Scene20_end(u8 *actor) {
    s8 *state;

    switch (actor[5]) {
    case 0:
        ((void (*)(s32, s32))Obj_work_flag_change)(0x56, 0x80);
        ((void (*)(void))Draw_scale_1)();
        ((void (*)(s32, s32, s32))Cd_xa_control)(0, 1, 0);
        actor[5]++;
        break;
    case 1:
        state = (s8 *)&Area_change_state;
        if (*state == 2) {
            ((void (*)(void *))Pl_control_return)(&Player_work);
            *(u8 *)&Camera_mode = 1;
            ((void (*)(void))Camera_reset)();
            ((void (*)(void))Sce_phase_advance)();
            actor[0] = 0;
            (*state)++;
        }
        break;
    }
}

/* Does nothing. */
void Scene20_cue_0_0(EVE_WORK *work) {
}

M2C_UNK St0D_area_change_set(M2C_UNK, M2C_UNK);

typedef struct {
    u8 pad00[0x14];
    s16 x, y, z, pad1A;
    s32 fixedX, fixedY, fixedZ;
    u8 pad28[0x2E];
    s16 heading;
} Person_80101118;

typedef struct {
    u8 pad00[0x10];
    s32 frame;
    u8 pad14[0x10];
    Person_80101118 *first;
    Person_80101118 *second;
} Scene_80101118;

/* Cue of scene 0x20: on its first frame places the slot 0 and slot 1 actors and asks for a
 * seamless change to area 2. */
void Scene20_cue_0_1(Scene_80101118 *scene) {
    Person_80101118 *person;

    if (scene->frame == 0) {
        person = scene->first;
        person->x = 0xAE;
        person->y = -0x18A;
        person->z = -0x105;
        person->fixedX = 0xAE0000;
        person->fixedY = -0x18A0000;
        person->fixedZ = -0x1050000;
        person->heading = 0x400;
        person = scene->second;
        person->x = 0x56;
        person->y = -0x1DD;
        person->z = -0x14B;
        person->fixedX = 0x560000;
        person->fixedY = -0x1DD0000;
        person->fixedZ = -0x14B0000;
        person->heading = 0x400;
        St0D_area_change_set(0, 2);
    }
}

/* Does nothing. */
void Scene20_cue_0_2(EVE_WORK *work) {
}

/* Does nothing. */
void Scene20_cue_0_3(EVE_WORK *work) {
}

M2C_UNK Sce_actor_spawn(M2C_UNK *);
extern M2C_UNK Scene20_cue_0_4_spawn;
extern M2C_UNK Scene20_cue_0_4_actor;

/* Cue of scene 0x20: on its first frame places the slot 0 actor and spawns the slot 2 one;
 * at frame 90 spawns the slot 4 one. */
void Scene20_cue_0_4(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        actor = (void *)scene->actors[0];
        actor->x = 0x84;
        actor->y = -0x1DD;
        actor->z = -0x104;
        actor->x_fixed = 0x840000;
        actor->y_fixed = 0xFE230000;
        actor->z_fixed = 0xFEFC0000;
        actor->heading = 0x5C7;
        Sce_actor_spawn(&Scene20_cue_0_4_spawn);
    }
    if (scene->cue_time == 0x5A) {
        Sce_actor_spawn(&Scene20_cue_0_4_actor);
    }
}

M2C_UNK Actor_free(s32);

/* Cue of scene 0x20: frees the slot 4 actor on its first frame. */
void Scene20_cue_0_5(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        Actor_free((s32)scene->actors[4]);
    }
}

M2C_UNK Screen_fade_start(M2C_UNK);

/* Cue of scene 0x20: at frame 30 fades out and sets scene flag 0x80, which holds off the
 * skip. */
void Scene20_cue_0_6(SCENE_WORK *scene) {
    if (scene->cue_time == 0x1E) {
        scene->xA = (u8) (scene->xA | 0x80);
        Screen_fade_start(0xA);
    }
}

M2C_UNK Screen_fade_start(M2C_UNK);
M2C_UNK Sce_actor_spawn(M2C_UNK *);
extern s16 Screen_fade_state;
extern M2C_UNK Scene20_cue_1_0_spawn;

/* Cue of scene 0x20: on its first frame spawns the slot 3 shot and fades in; clears scene flag
 * 0x80 once the fade is over. */
void Scene20_cue_1_0(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        Sce_actor_spawn(&Scene20_cue_1_0_spawn);
        Screen_fade_start(2);
    }
    if (Screen_fade_state == 0) {
        scene->xA = (u8) (scene->xA & 0x7F);
    }
}

void Shot_free(void *);

typedef struct {
    u8 pad00[0x14];
    s16 x, y, z;
    u8 pad1A[2];
    s32 fixedX, fixedY, fixedZ;
    u8 pad28[0x2E];
    s16 angle;
} Part_8010134C;

typedef struct {
    u8 pad00[0x10];
    s32 frame;
    u8 pad14[0x10];
    Part_8010134C *parts[4];
} Scene_8010134C;

/* Cue of scene 0x20: on its first frame places the slot 0, 1 and 2 actors and frees the slot 3
 * shot; at frame 0x82 moves the slot 1 actor. */
void Scene20_cue_1_1(Scene_8010134C *scene) {
    Part_8010134C *part;

    if (scene->frame == 0) {
        part = scene->parts[0];
        part->x = 0x30;
        part->y = -0x1DD;
        part->z = -0x122;
        part->fixedX = 0x300000;
        part->fixedY = 0xFE230000;
        part->fixedZ = 0xFEDE0000;
        part->angle = 0x4E3;
        part = scene->parts[1];
        part->x = 0;
        part->y = -0x17D;
        part->z = -0xA0;
        part->fixedX = 0;
        part->fixedY = 0xFE830000;
        part->fixedZ = 0xFF600000;
        part->angle = 0xC00;
        part = scene->parts[2];
        part->x = -0x16;
        part->y = -0x1DD;
        part->z = -0x14C;
        part->fixedX = 0xFFEA0000;
        part->fixedY = 0xFE230000;
        part->fixedZ = 0xFEB40000;
        part->angle = 0x7D0;
        Shot_free(scene->parts[3]);
    }
    if (scene->frame == 0x82) {
        part = scene->parts[1];
        part->x = 0;
        part->y = -0x1DD;
        part->z = -0x7A;
        part->fixedX = 0;
        part->fixedY = 0xFE230000;
        part->fixedZ = 0xFF860000;
        part->angle = 0;
    }
}

/* Cue of scene 0x20: on its first frame hides the slot 1 actor and turns the slot 2 actor. */
void Scene20_cue_1_2(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        actor = scene->actors[1];
        actor->flags &= 0xFD;
        ((OBJ_WORK *)scene->actors[2])->heading = 0x872;
    }
}

/* Cue of scene 0x20: on its first frame shows the slot 1 actor and hides the slot 2 one. */
void Scene20_cue_1_3(SCENE_WORK *scene) {
    OBJ_WORK *slot1;
    OBJ_WORK *slot2;

    if (scene->cue_time == 0) {
        slot1 = scene->actors[1];
        slot1->flags |= 2;
        slot2 = scene->actors[2];
        slot2->flags &= 0xFD;
    }
}

M2C_UNK St0D_area_change_set(M2C_UNK, M2C_UNK);

/* Cue of scene 0x20: hides the slot 1 actor on its first frame; at frame 60 asks for the
 * change to area 0. */
void Scene20_cue_1_4(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        actor = scene->actors[1];
        actor->flags &= 0xFD;
    }
    if (scene->cue_time == 0x3C) {
        St0D_area_change_set(2, 0);
    }
}

typedef struct {
    u8 pad0[8];
    s16 x, y, z;
    u8 padE[0x12 - 0xE];
    s16 angle;
    u8 pad14;
    u8 step, kind, param;
} Request_80101548;

/* Asks for a change to the given area of stage 0x0D, arriving at a fixed place. exit picks the
 * way: 0 seamless with no fades, 1 and 2 fades out of 8 and 10 (change state 1). The request struct's param field is the area number. */
M2C_UNK St0D_area_change_set(s32 exit, s32 area) {
    extern Request_80101548 Area_change_work;
    Request_80101548 *request = &Area_change_work;

    switch (exit) {
    case 0:
        Area_change_state = -1;
        *(u8 *)&Area_change_fade_out = 0xFF;
        *(u8 *)&Area_change_fade_in = 0xFF;
        break;
    case 1:
        Area_change_state = 1;
        Area_change_fade_out = 8;
        Area_change_fade_in = 2;
        break;
    case 2:
        Area_change_state = 1;
        Area_change_fade_out = 0xA;
        Area_change_fade_in = 2;
        break;
    }
    request->kind = 0xD;
    request->x = 0x708;
    request->y = -0x81;
    request->param = area;
    request->z = -0x28;
    request->angle = 0;
    request->step = 0;
}

/* Scene 0x22: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene22_main(SCENE_WORK *scene) {
    Scene22_step_tbl[scene->step](scene);
}

typedef struct {
    u8 pad00[4];
    u8 routine, step, phase, x07;
    u8 pad08[2];
    u8 flags;
    u8 seenBefore;
    s32 timer;
    u8 pad10[0x14];
    s32 owner;
    u8 pad28[0x7C];
    void *script;
} Scene_80101644;

typedef struct {
    u8 pad00[8];
    u8 routine, step;
    u8 pad0A[0x6A];
    u8 x74, pad75, x76;
    u8 pad77[0x46];
    u8 modes;
    u8 padBE[2];
    s32 owner;
    u8 padC4[0x364];
    s32 fixed[4];
    s16 pos[4];
    s16 turn[3];
    s16 pad446;
    u8 walkSpeed;
} Player_80101644;

/* Step 0 of the scene: opens it. Once the player can be taken over, frees the other objects, spawns the slot 0
   object and cuts to area 5. Story flag 0x12 picks the first or the repeat version: the first one also loads a
   file and spawns two more actors. Places the player, starts the camera, and when the streamed clip is being
   read sets the version's camera script and cue list and goes to step 1. */
void Scene22_cue_start(void *arg) {
    extern void *Sce_camera_script;
    extern s32 Scene22_cue_start_spawn[];
    extern s32 Scene22_start_actor_tbl[];
    extern u8 Scene22_start_camera[], Scene22_start_cue_list[], Scene22_run_camera[], Scene22_run_cue_list[];
    extern u8 Scene22_repeat_start_camera[], Scene22_repeat_run_camera[], Scene22_repeat_run_cue_list[];
    void Cd_read_comb();
    s32 Cd_read_sync2();
    void Sce_flag_on();
    void Cd_xa_play();
    void Sound_fade_request();
    s32 Cd_reading_check();
    s32 Sce_skip_check();
    void Sce_camera_start();
    M2C_UNK Sce_camera_move();
    M2C_UNK Sce_cue_update();
    void Sce_cue_reset();
    s32 Pl_control_take_try(void *);
    M2C_UNK Scene22_area_change_seamless(M2C_UNK);
    Scene_80101644 *scene = arg;
    Player_80101644 *player = (Player_80101644 *)&Player_work;

    switch (scene->step) {
    case 0:
        Sound_fade_request(0x10);
        scene->step++;
    case 1:
        if (Pl_control_take_try(player) != 0) {
            player->routine = 3;
            player->step = 0;
            scene->step++;
        }
        break;
    case 2:
        Obj_work_flag_change(0x56, 0x80);
        scene->flags = 0x80;
        if (Sce_flag_test(0x12) == 0) {
            scene->seenBefore = 0;
            Sce_flag_on(0x12);
        } else {
            scene->seenBefore = 1;
        }
        Sce_flag_off(0x604);
        Sce_actor_spawn(Scene22_cue_start_spawn);
        Scene22_area_change_seamless(5);
        scene->step++;
        break;
    case 3:
        player->routine = 3;
        player->step = 1;
        player->pos[0] = 0x700;
        player->pos[1] = -0x25C;
        player->pos[2] = -0x4AA;
        player->turn[0] = 0;
        player->turn[1] = 0;
        player->turn[2] = 0;
        player->walkSpeed = 0;
        player->x74 = 0;
        player->x76 = 1;
        player->modes |= 0x10;
        player->fixed[0] = player->pos[0] << 16;
        player->fixed[1] = player->pos[1] << 16;
        player->fixed[2] = player->pos[2] << 16;
        player->owner = scene->owner;
        Sce_camera_start(0, 0, 0);
        scene->timer = 0;
        if (scene->seenBefore == 0) {
            Sce_camera_script = Scene22_start_camera;
            scene->script = Scene22_start_cue_list;
            Sce_actor_spawn(Scene22_start_actor_tbl);
            Sce_actor_spawn(&Scene22_start_actor_tbl[5]);
            Cd_read_comb(0x8A);
        } else {
            Sce_camera_script = Scene22_repeat_start_camera;
            scene->script = Scene22_start_cue_list;
        }
        Screen_fade_start(2);
        Sce_camera_move();
        Sce_cue_update();
        scene->step++;
        break;
    case 4:
        if (Sce_skip_check() != 0) {
            scene->flags |= 1;
        }
        Sce_camera_move();
        Sce_cue_update();
        if (scene->seenBefore == 0) {
            if (Screen_fade_state == 0 && Cd_read_sync2() == 0) {
                Cd_xa_play(0x20000014);
                scene->step++;
            }
        } else if (Screen_fade_state == 0) {
            Cd_xa_play(0x20000015);
            scene->step++;
        }
        break;
    case 5:
        if (Sce_skip_check() != 0) {
            scene->flags |= 1;
        }
        player->modes |= 0x20;
        Sce_camera_move();
        Sce_cue_update();
        if (Cd_reading_check() != 0) {
            Sce_cue_reset();
            if (scene->seenBefore == 0) {
                Sce_camera_script = Scene22_run_camera;
                scene->script = Scene22_run_cue_list;
            } else {
                Sce_camera_script = Scene22_repeat_run_camera;
                scene->script = Scene22_repeat_run_cue_list;
            }
            scene->step = 0;
            scene->phase = 0;
            scene->x07 = 0;
            scene->flags &= 0x7F;
            scene->routine++;
        }
        break;
    }
}

M2C_UNK Screen_fade_start(M2C_UNK);
s32 Sce_skip_check();
M2C_UNK Sce_camera_move();
M2C_UNK Sce_cue_update();

/* Step 1 of the scene: runs the current cue's routine each frame. When the skip button was pressed it starts
   fade 8 and goes on to the next step, unless a cue has already started the closing fade (bit 0x80 at 0xA);
   the end of the cue list also goes on. */
void Scene22_cue_run(SCENE_WORK *scene) {
    u8 flags;

    if (Sce_skip_check() != 0) {
        scene->xA = (u8) (scene->xA | 1);
    }
    if (scene->shot != 0xFF) {
        M2C_FIELD((void *)scene->cue, M2C_UNK (**)(void *), 4)(scene);
        flags = scene->xA;
        if ((flags & 1) && !(flags & 0x80)) {
            Screen_fade_start(8);
            goto block_6;
        }
    } else {
block_6:
        scene->substep = 0;
        scene->step++;
    }
    Sce_camera_move();
    Sce_cue_update();
}

extern u8 Sound_fade_bits;
extern s8 Player_on_carrier;

/* Step 2 of the scene: frees the other objects and stops the streamed sound, waits for the fades, gives the
   player's state and the normal camera back, asks for stage 0xB area 2, turns the player's update and draw off
   and ends the scene. */
void Scene22_end(SCENE_WORK *scene) {
    switch (scene->substep) {
    case 0:
        Obj_work_flag_change(0x56, 0x80);
        Cd_xa_control(0, 1, 0);
        if (scene->xA & 1) {
            Draw_scale_1();
        }
        scene->substep++;
        break;
    case 1:
        if (Sound_fade_bits == 0 && Screen_fade_state == 0) {
            Pl_control_return(&Player_work);
            Camera_mode = 1;
            Camera_reset();
            scene->substep++;
        }
        break;
    case 2:
        Area_change_state = 2;
        Area_change_stage_no = 0xB;
        Area_change_area_no = 2;
        Area_change_pos = 0x3200;
        Area_change_pos_y = -0x262;
        Area_change_pos_z = 0x400;
        Area_change_heading = 0x400;
        Area_change_pos_from_list = 0;
        *(u8 *)&Area_change_fade_out = 0xFF;
        Area_change_fade_in = 2;
        Player_on_carrier = 0;
        *(u8 *)&Player_work &= 0xFC;
        scene->active = 0;
        break;
    }
}

/* Does nothing. */
void Scene22_cue_0_0(EVE_WORK *work) {
}

extern M2C_UNK Scene22_cue_0_1_spawn;
M2C_UNK Scene22_area_change_seamless(M2C_UNK);

/* Cue routine, on the cue's first frame: hides the player, frees the actors in scene slots 2 and 3, spawns the
   next scene entry and cuts to area 3. */
void Scene22_cue_0_1(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        *(u8 *)&Player_work &= 0xFD;
        Actor_free((s32)scene->actors[2]);
        Actor_free((s32)scene->actors[3]);
        Sce_actor_spawn(&Scene22_cue_0_1_spawn);
        Scene22_area_change_seamless(3);
    }
}

/* Cue routine by frame: at 0 shows the player, frees the big actor of slot 1, spawns two actors, sets the slot 0
   object to action 1 and cuts to area 5; at 0x5A spawns two more actors; at 0xFE starts fade 0xA and marks the
   closing fade as begun. */
void Scene22_cue_0_2(void *arg) {
    extern u8 Scene22_cue_start_actor_tbl[];
    extern u8 Scene22_cue_late_actor_tbl[];
    s32 Big_actor_free();
    M2C_UNK Scene22_area_change_seamless();
#define scene ((u8 *)arg)

    s32 frame = *(s32 *)(scene + 0x10);

    if (frame == 0) {
        *(u8 *)&Player_work |= 2;
        Big_actor_free(*(s32 *)(scene + 0x28));
        ((void (*)(void *))Sce_actor_spawn)(Scene22_cue_start_actor_tbl);
        ((void (*)(void *))Sce_actor_spawn)(Scene22_cue_start_actor_tbl + 0x14);
        *(*(u8 **)(scene + 0x24) + 9) = 1;
        ((void (*)(s32))Scene22_area_change_seamless)(5);
    } else if (frame == 0x5A) {
        ((void (*)(void *))Sce_actor_spawn)(Scene22_cue_late_actor_tbl);
        ((void (*)(void *))Sce_actor_spawn)(Scene22_cue_late_actor_tbl + 0x14);
    } else if (frame == 0xFE) {
        scene[0xA] |= 0x80;
        ((void (*)(s32))Screen_fade_start)(0xA);
    }
#undef scene
}

#define work ((u8 *)arg0)
/* Cue routine of the repeat version, by frame: at 0 shows the player, spawns two actors, sets the slot 0 object
   to action 1 and cuts to area 5; at 0x5A spawns two more; at 0xDD starts fade 0xA and marks the closing fade
   as begun. */
void Scene22_repeat_cue_0_0(void *arg0) {
    extern u8 Scene22_cue_start_actor_tbl[];
    extern u8 Scene22_cue_late_actor_tbl[];
    M2C_UNK Scene22_area_change_seamless();

    if (*(s32 *)(work + 0x10) == 0) {
        *(u8 *)&Player_work |= 2;
        ((void (*)(void *))Sce_actor_spawn)(Scene22_cue_start_actor_tbl);
        ((void (*)(void *))Sce_actor_spawn)(Scene22_cue_start_actor_tbl + 0x14);
        (*(u8 **)(work + 0x24))[9] = 1;
        ((void (*)(s32))Scene22_area_change_seamless)(5);
    } else if (*(s32 *)(work + 0x10) == 0x5A) {
        ((void (*)(void *))Sce_actor_spawn)(Scene22_cue_late_actor_tbl);
        ((void (*)(void *))Sce_actor_spawn)(Scene22_cue_late_actor_tbl + 0x14);
    } else if (*(s32 *)(work + 0x10) == 0xDD) {
        work[0xA] |= 0x80;
        ((void (*)(s32))Screen_fade_start)(0xA);
    }
}
#undef work

/* Cuts to another area of stage 0xD inside the scene: asks for a seamless area change (state -1, no
   fades) to area `index`, at the fixed place where the scene keeps the player. */
M2C_UNK Scene22_area_change_seamless(M2C_UNK index) {
    Area_change_state = -1;
    Area_change_stage_no = 0xD;
    Area_change_pos = 0x700;
    Area_change_pos_y = -0x25C;
    Area_change_pos_z = -0x4AA;
    Area_change_area_no = index;
    Area_change_heading = 0;
    Area_change_pos_from_list = 0;
    *(u8 *)&Area_change_fade_out = 0xFF;
    *(u8 *)&Area_change_fade_in = 0xFF;
}

extern s8 Player_mode;
extern s8 Player_action;
extern u8 Player_status_flag;
extern s32 Player_place_x_fixed;
extern s32 Player_place_y_fixed;
extern s32 Player_place_z_fixed;
extern s16 Player_place_x;
extern s16 Player_place_y;
extern s16 Player_place_z;
extern s16 Player_place_rot_x;
extern s16 Player_place_heading;
extern s16 Player_place_rot_z;
extern s8 Player_place_anim;

/* Puts the player in the scripted mode (3), action 1, at the scene's fixed place facing heading 0x400. */
void Scene53_player_place(void) {
    Player_mode = 3;
    Player_action = 1;
    Player_place_x = -0x19F;
    Player_place_y = -0x81;
    Player_place_z = -0xED;
    Player_place_x_fixed = 0xFE610000;
    Player_place_y_fixed = 0xFF7F0000;
    Player_place_z_fixed = 0xFF130000;
    Player_place_rot_x = 0;
    Player_place_heading = 0x400;
    Player_place_rot_z = 0;
    Player_place_anim = 0;
    Player_status_flag |= 0x10;
}

u8 *Actor_alloc(void);
s32 Pl_control_take_try(void *);
void Sce_camera_start();
extern s32 Sce_camera_target_x;
extern s32 Sce_camera_target_y;
extern s32 Sce_camera_target_z;
extern s32 Sce_camera_heading;
extern s32 Sce_camera_pitch;
extern s32 Sce_camera_distance;

/* Scene 0x53: once the player can be taken over, starts fade 9; when it has ended spawns an actor of kind 0x55,
   places the player, takes the camera over with a fixed view and starts fade 1. Step 3 does nothing, so what
   ends the scene is not in this routine. */
void Scene53_main(SCENE_WORK *scene) {
    u8 state = scene->step;
    u8 *obj;

    switch (state) {
    case 0:
        if (((s32 (*)(void *))Pl_control_take_try)(&Player_work) != 0) {
            ((void (*)(s32))Screen_fade_start)(9);
            scene->step++;
        }
        break;
    case 1:
        if (*(s16 *)&Screen_fade_state == 0) {
            obj = ((u8 *(*)(void))Actor_alloc)();
            if (obj != NULL) {
                obj[0] = 1;
                obj[2] = 0x55;
            }
            ((void (*)(void))Scene53_player_place)();
            ((void (*)(s32, s32, s32))Sce_camera_start)(0, 0, 0);
            *(s32 *)&Sce_camera_target_x = 0xFE610000;
            *(s32 *)&Sce_camera_target_y = 0xFEE90000;
            *(s32 *)&Sce_camera_target_z = 0xFF130000;
            *(s32 *)&Sce_camera_heading = 0x0C000000;
            *(s32 *)&Sce_camera_pitch = 0x01500000;
            *(s32 *)&Sce_camera_distance = 0x02000000;
            ((void (*)(s32))Screen_fade_start)(1);
            scene->step++;
        }
        break;
    case 2:
        if (*(s16 *)&Screen_fade_state == 0) {
            scene->step = state + 1;
        }
        break;
    }
}

extern u8 Scene_work[];
extern void (*Big_actor05_r5_mode_tbl[])(UpdateActor *, u8 *, u8 *);
/* Big actor 0x05 routine 5: saves last frame's place, runs the mode routine and the two face
 * tracks, then the animation. */
void Big_actor05_r5_main(UpdateActor *actor) {
    u8 *face;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    face = (u8 *)actor + 0x4E0;
    Big_actor05_r5_mode_tbl[actor->routine](actor, Scene_work, face);
    Big_actor05_r5_face_step((u8 *)actor, (FaceAnim *)face);
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, *(s16 *)((u8 *)actor + 0x4E2));
    } else {
        Obj_anim_step(actor);
    }
}

void Obj_model_set(s32, s32);
void Big_actor05_r5_face_a_set(s32 unused, s8 *entry, s32 index);
void Big_actor05_r5_face_b_set(s32 unused, s8 *entry, s32 index);

/* Mode 0: model, scale 0x200, neutral colour, no body box, first script on both face tracks. */
void Big_actor05_r5_init(OBJ_WORK *actor, s32 unused, s8 *face) {
    actor->flags |= 2;
    Obj_model_set((s32)actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x200;
    actor->color = 0x4210;
    actor->anim_no = 0x10;
    actor->body_box = 0;
    M2C_FIELD(actor, u8 *, 0xAD) = 0xFF;
    *(s16 *)(face + 2) = 0;
    Big_actor05_r5_face_a_set((s32)actor, face, 0);
    Big_actor05_r5_face_b_set((s32)actor, face, 0);
    actor->act = 0;
    actor->mode++;
}

typedef struct {
    u8 pad0[4];
    u8 loaded, started;
    u8 pad6[2];
    u8 scene, shot;
    u8 padA[6];
    s32 frame;
} Cutscene_80102210;
typedef struct { u8 pad0[2]; s16 timer; } Face_80102210;
typedef struct {
    u8 pad0[8];
    u8 routine, state;
    u8 padA[0x9A];
    u8 animFrame;
    u8 padA5[7];
    u8 action, prevAction;
} Actor_80102210;
/* Mode 1, its part in a scene: at set cue times of set shot parts walks, changes animation and
 * both face scripts; goes to mode 2 once the scene reaches shot 1. The local struct's fields scene
 * and shot are the scene's shot and part. */
void Big_actor05_r5_play(void *arg0, void *arg1, void *arg2) {
#define actor ((Actor_80102210 *)arg0)
#define cutscene ((Cutscene_80102210 *)arg1)
#define face ((Face_80102210 *)arg2)
    void Obj_move_by_heading();
    void Big_actor05_r5_face_a_set();
    void Big_actor05_r5_face_b_set();

    switch (actor->state) {
    case 0:
        actor->prevAction = 0xFF;
        if (*(u16 *)&cutscene->loaded == 0x101) {
            actor->state++;
        }
        break;
    case 1:
        Obj_move_by_heading(actor, 0, -0x24, 0);
        if (cutscene->shot == 1 && cutscene->frame == 1) {
            actor->action = 0x11;
            face->timer = 0;
            actor->state++;
        }
        break;
    case 2:
        if (actor->animFrame < 0x37) {
            Obj_move_by_heading(actor, 8, -0x18, 0);
        }
        if (cutscene->shot == 1) {
            if (cutscene->frame == 0x4B) {
                Big_actor05_r5_face_a_set(actor, face, 8);
            } else if (cutscene->frame == 0xAA) {
                Big_actor05_r5_face_a_set(actor, face, 9);
                Big_actor05_r5_face_b_set(actor, face, 1);
                actor->action = 0x12;
                face->timer = 0;
                actor->state++;
            }
        }
        break;
    case 3:
        if (cutscene->shot == 3 && cutscene->frame == 0x2D) {
            Big_actor05_r5_face_a_set(actor, face, 2);
            Big_actor05_r5_face_b_set(actor, face, 2);
            actor->action = 0x13;
            face->timer = 0;
            actor->state++;
        }
        break;
    case 4:
        if (cutscene->shot == 3) {
            if (cutscene->frame == 0x55) {
                Big_actor05_r5_face_b_set(actor, face, 6);
            } else if (cutscene->frame == 0xB4) {
                Big_actor05_r5_face_a_set(actor, face, 10);
                Big_actor05_r5_face_b_set(actor, face, 2);
            }
        }
        if (cutscene->shot == 4 && cutscene->frame == 1) {
            Big_actor05_r5_face_a_set(actor, face, 11);
            Big_actor05_r5_face_b_set(actor, face, 9);
            actor->action = 0x14;
            face->timer = 0;
            actor->state++;
        }
        break;
    case 5:
        if (actor->animFrame == 0x19) {
            actor->action = 0x14;
            actor->prevAction = 0xFF;
            face->timer = 0x19;
            actor->state++;
        }
        break;
    case 6:
        actor->prevAction = 0xFF;
        face->timer = 0x19;
        if (cutscene->shot == 4 && cutscene->frame == 0x28) {
            Big_actor05_r5_face_a_set(actor, face, 3);
            Big_actor05_r5_face_b_set(actor, face, 8);
            actor->state++;
        }
        break;
    case 7:
        if (cutscene->shot == 4 && cutscene->frame == 0x46) {
            Big_actor05_r5_face_b_set(actor, face, 3);
        } else if (cutscene->shot == 5 && cutscene->frame == 1) {
            Big_actor05_r5_face_a_set(actor, face, 1);
            Big_actor05_r5_face_b_set(actor, face, 4);
            actor->action = 0x15;
            face->timer = 0;
            actor->state++;
        }
        break;
    case 8:
        if (cutscene->shot == 5 && cutscene->frame == 0x14) {
            Big_actor05_r5_face_a_set(actor, face, 12);
        } else if (cutscene->shot == 6 && cutscene->frame == 2) {
            actor->action = 0;
            face->timer = 0;
            actor->state++;
        }
        break;
    case 9:
        if (cutscene->shot == 6 && cutscene->frame == 0xA) {
            actor->action = 2;
            face->timer = 0;
            actor->state++;
        }
        break;
    case 10:
        Obj_move_by_heading(actor, 0x30, 0, 0);
        if (cutscene->scene == 1) {
            Big_actor05_r5_face_a_set(actor, face, 0);
            Big_actor05_r5_face_b_set(actor, face, 0);
            actor->action = 0x16;
            actor->state = 0;
            actor->routine++;
        }
        break;
    }
#undef actor
#undef cutscene
#undef face
}

/* Mode 2, a later part of the scene: changes animation and face scripts at set cue times of
 * shot parts 2 to 4. */
void Big_actor05_r5_mode2(OBJ_WORK *arg, void *arg1, void *arg2) {
    OBJ_WORK *actor = arg;
    u8 *scene = arg1;
    s8 *face = arg2;

    switch (actor->act) {
    case 0:
        actor->act++;
        break;
    case 1:
        if (scene[9] == 2 && *(s32 *)(scene + 0x10) == 1) {
            Big_actor05_r5_face_a_set((s32)actor, face, 5);
            Big_actor05_r5_face_b_set((s32)actor, face, 5);
            actor->anim_no = 0x17;
            actor->act++;
        }
        break;
    case 2:
        if (scene[9] == 3 && *(s32 *)(scene + 0x10) == 0x14) {
            Big_actor05_r5_face_b_set((s32)actor, face, 0xB);
            actor->anim_no = 0x18;
            actor->act++;
        }
        break;
    case 3:
        if (M2C_FIELD(actor, u8 *, 0xA4) == 0xB) {
            actor->anim_no = 0x18;
            M2C_FIELD(actor, u8 *, 0xAD) = 0xFF;
            *(s16 *)(face + 2) = 0xB;
            actor->act++;
        }
        break;
    case 4:
        M2C_FIELD(actor, u8 *, 0xAD) = 0xFF;
        *(s16 *)(face + 2) = 0xB;
        if (scene[9] == 3) {
            if (*(s32 *)(scene + 0x10) == 0x50) {
                Big_actor05_r5_face_b_set((s32)actor, face, 5);
            } else if (*(s32 *)(scene + 0x10) == 0x64) {
                Big_actor05_r5_face_a_set((s32)actor, face, 0xD);
                actor->act++;
            }
        }
        break;
    case 5:
        if (scene[9] == 3 && *(s32 *)(scene + 0x10) == 0xA0) {
            actor->anim_no = 0x1A;
            *(s16 *)(face + 2) = 0;
            Big_actor05_r5_face_a_set((s32)actor, face, 0xD);
            actor->act++;
        }
        break;
    case 6:
        if (scene[9] == 4 && *(s32 *)(scene + 0x10) == 1) {
            Big_actor05_r5_face_a_set((s32)actor, face, 7);
            Big_actor05_r5_face_b_set((s32)actor, face, 4);
            actor->anim_no = 0x19;
            actor->act++;
        }
        break;
    case 7:
        break;
    }
}

extern s32 Big_actor05_r5_face_a_tbl[];

/* Starts script N on the first face track: rewinds it and points it at the list. */
void Big_actor05_r5_face_a_set(s32 unused, s8 *face, s32 index) {
    face[0xE] = 0;
    face[0xC] = 0;
    face[0xD] = -1;
    *(s32 *)(face + 4) = Big_actor05_r5_face_a_tbl[index];
}

extern s32 Big_actor05_r5_face_b_tbl[];

/* Starts script N on the second face track: rewinds it and points it at the list. */
void Big_actor05_r5_face_b_set(s32 unused, s8 *face, s32 index) {
    face[0x11] = 0;
    face[0xF] = 0;
    face[0x10] = -1;
    *(s32 *)(face + 8) = Big_actor05_r5_face_b_tbl[index];
}

s32 Uv_cell_offset(s32, s32, s32, s32);
void Model_part_uv_copy(void *, s32, s32);

/* Steps both face tracks and copies a new picture to model parts 0x10 and 0x12 when a frame
 * changes. In a list 0x7E holds the last frame and 0x7F starts over. */
void Big_actor05_r5_face_step(OBJ_WORK *actor, FaceAnim *face) {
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
                      Uv_cell_offset(face->track[0].frame, 0x2A, 0x33, 6));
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
                      Uv_cell_offset(face->track[1].frame, 0x2A, 0x33, 6));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

extern void (*Big_actor06_variant_tbl[])(UpdateActor *, u8 *, u8 *);
/* Big actor 0x06: saves last frame's place, runs the routine of its variant (byte 3) and the two
 * face tracks, then the animation. */
void Big_actor06_main(UpdateActor *actor) {
    u8 *face;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    face = (u8 *)actor + 0x4E0;
    Big_actor06_variant_tbl[((u8 *)actor)[3]](actor, Scene_work, face);
    Big_actor06_face_step((u8 *)actor, (FaceAnim *)face);
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, *(s16 *)((u8 *)actor + 0x4E2));
    } else {
        Obj_anim_step(actor);
    }
}

extern void (*Big_actor06_v0_mode_tbl[])(u8 *, u8 *);

/* Variant 0 of big actor 0x06: runs its mode routine (byte 8). */
void Big_actor06_v0_main(OBJ_WORK *actor) {
    Big_actor06_v0_mode_tbl[actor->mode](actor, Scene_work);
}

void Big_actor06_face_a_set(s32 unused, s8 *entry, s32 index);
void Big_actor06_face_b_set(s32 unused, s8 *entry, s32 index);

typedef struct {
    u8 pad00[0x186];
    struct { s16 color; s16 pad02[3]; } parts[0x12];
} Actor_80102B14;

/* Mode 0 of variant 0: model, every part its own neutral colour (one of them semi-transparent),
 * first script on both face tracks. */
void Big_actor06_v0_init(OBJ_WORK *actor, s32 unused, s8 *face) {
    s8 i;

    actor->flags |= 2;
    Obj_model_set((s32)actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x200;
    actor->color = 0;
    for (i = 0; i < 0x12; i++) {
        ((Actor_80102B14 *)actor)->parts[i].color = 0x4210;
    }
    M2C_FIELD(actor, s16 *, 0x216) = 0x4210;
    M2C_FIELD(actor, s16 *, 0x21E) = 0xC210;
    actor->anim_no = 1;
    actor->body_box = 0;
    M2C_FIELD(actor, u8 *, 0xAD) = 0xFF;
    *(s16 *)(face + 2) = 0;
    *(s16 *)(face + 0) = 0;
    Big_actor06_face_a_set((s32)actor, face, 0);
    Big_actor06_face_b_set((s32)actor, face, 0);
    actor->act = 0;
    actor->mode++;
}

#include "stage_scene_person_80102c00.h"

/* Mode 1 of variant 0, its part in a scene: at set cue times of shot parts 1 and 3 changes the
 * face scripts and animation and walks; goes to mode 2 once the scene reaches shot 1. */
void Big_actor06_v0_play(void *arg0, void *arg1, void *arg2) {
#define person ((ScenePerson_80102C00 *)arg0)
#define scene ((SceneClock_80102C00 *)arg1)
#define SCENE_PART (((u8 *)arg1)[9])
#define face ((s16 *)arg2)
#define FACE_A(index) ((void (*)(void *, void *, s32))Big_actor06_face_a_set)(person, face, index)
#define FACE_B(index) ((void (*)(void *, void *, s32))Big_actor06_face_b_set)(person, face, index)
    void Obj_move_by_heading(NpcActor *, s16, s16, s16);
    switch (person->step) {
    case 0:
        person->shownAction = 0xFF;
        if (scene->cue == 0x101) {
            person->step++;
        }
        break;
    case 1:
        person->shownAction = 0xFF;
        if (SCENE_PART == 1) {
            switch (scene->timer) {
            case 1:
                FACE_A(4);
                break;
            case 10:
                FACE_B(7);
                break;
            case 40:
                FACE_B(0);
                break;
            case 50:
                FACE_B(7);
                person->step++;
                break;
            }
        }
        break;
    case 2:
        if (SCENE_PART == 1) {
            switch (scene->timer) {
            case 110:
                FACE_B(0);
                break;
            case 120:
                FACE_A(1);
                FACE_B(2);
                break;
            case 150:
                person->action = 2;
                face[1] = 0;
                person->step++;
                break;
            }
        }
        break;
    case 3:
        if (person->animState == -1) {
            person->speedX = 0;
            person->speedZ = 0;
            person->action = 3;
            face[1] = 0;
            person->step++;
        }
        break;
    case 4:
        if (person->frame == 4) {
            FACE_A(0);
            FACE_B(7);
            person->action = 3;
            person->shownAction = 0xFF;
            face[1] = 4;
            person->step++;
        }
        break;
    case 5:
        person->shownAction = 0xFF;
        face[1] = 4;
        if (SCENE_PART == 1) {
            if (scene->timer == 175) {
                FACE_B(0);
            }
        } else if (SCENE_PART == 3) {
            if (scene->timer == 1) {
                FACE_B(0);
            } else if (scene->timer == 10) {
                FACE_A(5);
                person->step++;
            }
        }
        break;
    case 6:
        if (person->frame == 5) {
            person->speedX = 0x56;
            person->speedZ = -0x6B;
        } else if (person->frame == 0x14) {
            person->speedX = 0;
            person->speedZ = 0;
        } else if (person->frame == 0x34) {
            person->speedX = 0;
            person->speedZ = -0x80;
        } else if (person->animState == -1) {
            person->x147 = person->x143 = -1;
            person->flags &= 0xFD;
            person->step++;
        }
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(person, person->speedX, 0, person->speedZ);
        break;
    case 7:
        if (scene->finished == 1) {
            person->flags |= 2;
            person->action = 5;
            face[1] = 0;
            FACE_A(2);
            FACE_B(3);
            person->step = 0;
            person->routine++;
        }
        break;
    }
#undef person
#undef scene
#undef SCENE_PART
#undef face
#undef FACE_A
#undef FACE_B
}

typedef struct {
    u8 pad0[8];
    u8 scene, shot;
    u8 padA[6];
    s32 frame;
} Cutscene_80102F88;
typedef struct { s16 count, timer; } Face_80102F88;
typedef struct {
    u8 flags;
    u8 pad1[8];
    u8 state;
    u8 padA[2];
    u8 part;
    u8 padD[0xB];
    s16 z, pad1A;
    s32 fixedX, fixedY, fixedZ;
    u8 pad28[0x7C];
    u8 animFrame;
    u8 padA5[2];
    s8 animEnd;
    u8 padA8[4];
    u8 action, prevAction;
} Actor_80102F88;
/* Mode 2 of variant 0: walks, changes animation and face scripts at set cue times. The local
 * struct's fields scene and shot are the scene's shot and part. */
void Big_actor06_v0_mode2(void *arg0, void *arg1, void *arg2) {
#define actor ((Actor_80102F88 *)arg0)
#define cutscene ((Cutscene_80102F88 *)arg1)
#define face ((Face_80102F88 *)arg2)
    void Obj_move_by_heading();
    void Big_actor06_face_a_set();
    void Big_actor06_face_b_set();

    switch (actor->state) {
    case 0:
        actor->prevAction = 0xFF;
        if (cutscene->shot == 1 && cutscene->frame == 1) {
            actor->state++;
        }
        break;
    case 1:
        if (actor->animFrame >= 0x11 && actor->animEnd != -1) {
            actor->z--;
            actor->fixedZ = actor->z << 16;
        }
        if (cutscene->shot == 1) {
            switch (cutscene->frame) {
            case 5:
                Big_actor06_face_b_set(actor, face, 8);
                break;
            case 0x28:
                Big_actor06_face_b_set(actor, face, 6);
                break;
            case 0x32:
                Big_actor06_face_a_set(actor, face, 6);
                Big_actor06_face_b_set(actor, face, 9);
                break;
            case 0x82:
                Big_actor06_face_a_set(actor, face, 3);
                Big_actor06_face_b_set(actor, face, 4);
                actor->action = 6;
                face->timer = 9;
                face->count = 0;
                actor->state++;
                break;
            }
        }
        break;
    case 2:
        if (face->count < 0x26) {
            Obj_move_by_heading(actor, 0x21, 0, 0);
            face->count++;
        } else {
            actor->action = 7;
            face->timer = 0;
            face->count = 0;
            actor->state++;
        }
        break;
    case 3:
        if (cutscene->shot == 1 && cutscene->frame == 0xD7) {
            actor->action = 8;
            face->timer = 0;
            actor->state++;
        }
        break;
    case 4:
        if (cutscene->shot == 1 && cutscene->frame == 0x19A) {
            actor->action = 9;
            face->timer = 0;
            actor->state++;
        }
        break;
    case 5:
        if (actor->animFrame == 0xA) {
            Big_actor06_face_a_set(actor, face, 7);
            actor->action = 9;
            actor->prevAction = 0xFF;
            face->timer = 0xA;
            actor->state++;
        }
        break;
    case 6:
        actor->prevAction = 0xFF;
        face->timer = 0xA;
        if (cutscene->shot == 1 && cutscene->frame == 0x1C7) {
            Big_actor06_face_a_set(actor, face, 7);
            actor->state++;
        }
        break;
    case 7:
        if (cutscene->shot == 1 && (cutscene->frame == 0x203 || cutscene->frame == 0x230)) {
            Big_actor06_face_a_set(actor, face, 7);
        }
        if (cutscene->shot == 2 && cutscene->frame == 1) {
            Big_actor06_face_a_set(actor, face, 2);
            Big_actor06_face_b_set(actor, face, 3);
            actor->action = 0xA;
            face->timer = 0;
            actor->state++;
        }
        break;
    case 8:
        actor->prevAction = 0xFF;
        if (cutscene->shot == 3 && cutscene->frame == 0x64) {
            Big_actor06_face_a_set(actor, face, 8);
            actor->state++;
        }
        break;
    case 9:
        if (cutscene->frame == 0x78) {
            Big_actor06_face_b_set(actor, face, 0xA);
        }
        if (actor->animFrame == 0x23) {
            actor->action = 0xA;
            actor->prevAction = 0xFF;
            face->timer = 0x23;
            actor->state++;
        }
        break;
    case 10:
        actor->prevAction = 0xFF;
        face->timer = 0x23;
        if (cutscene->shot == 3) {
            switch (cutscene->frame) {
            case 0x9B:
                Big_actor06_face_b_set(actor, face, 3);
                break;
            case 0xA5:
                Big_actor06_face_a_set(actor, face, 8);
                break;
            case 0xAF:
                actor->state++;
                break;
            }
        }
        break;
    case 11:
        switch (cutscene->frame) {
        case 0xB4:
            Big_actor06_face_b_set(actor, face, 0xA);
            break;
        case 0xFF:
            Big_actor06_face_b_set(actor, face, 0xA);
            break;
        case 0x145:
            Big_actor06_face_a_set(actor, face, 8);
            break;
        case 0x140:
            Big_actor06_face_b_set(actor, face, 0xA);
            break;
        case 0xF5:
        case 0x12C:
        case 0x159:
            Big_actor06_face_b_set(actor, face, 3);
            break;
        }
        break;
    }
#undef actor
#undef cutscene
#undef face
}

typedef struct {
    u8 flags;
    u8 pad1[8 - 1];
    u8 routine;
    u8 pad9[0x78 - 9];
    s32 x78;
    u8 pad7C[0xA7 - 0x7C];
    s8 animState;
    u8 padA8[0xAC - 0xA8];
    u8 action, prevAction;
    u8 padAE[0x158 - 0xAE];
    s32 color0;
    s32 color1;
} Actor_80103474;
typedef struct { s16 frame, x2; } Face_80103474;
typedef struct { u8 pad0[0x10]; s32 time; } Scene_80103474;
#define SET_80103474(index) ((void (*)(void *, void *, s32))Big_actor06_face_a_set)(actor, face, index)
#define ALT_80103474(index) ((void (*)(void *, void *, s32))Big_actor06_face_b_set)(actor, face, index)

/* Variant 1 of big actor 0x06: sets itself up, plays animation 1 then 2, and changes its face
 * scripts at set times of whichever cue the scene is in. */
void Big_actor06_v1_main(Actor_80103474 *actor, Scene_80103474 *scene, Face_80103474 *face) {
    switch (actor->routine) {
    case 0:
        actor->flags |= 2;
        ((void (*)(void *, s32))Obj_model_set)(actor, 0);
        actor->color0 = 0x2000200;
        actor->color1 = 0x200;
        ((u16 *)&actor->color1)[1] = 0x4210;
        actor->action = 1;
        actor->x78 = 0;
        face->x2 = 0;
        actor->prevAction = 0xFF;
        SET_80103474(9);
        ALT_80103474(0xB);
        actor->routine++;
        break;
    case 1:
        if (actor->animState == -1) {
            actor->routine++;
        }
        break;
    case 2:
        actor->action = 2;
        face->x2 = 0;
        actor->routine++;
        break;
    }
    switch (scene->time) {
    case 0x14:
        ALT_80103474(0xE);
        break;
    case 0x23:
        ALT_80103474(0xB);
        break;
    case 0x32:
        ALT_80103474(0xE);
        break;
    case 0x4B:
        ALT_80103474(0xB);
        break;
    case 0x4D:
        SET_80103474(0xB);
        break;
    case 0x78:
        SET_80103474(0xC);
        ALT_80103474(0xF);
        break;
    case 0x82:
        ALT_80103474(0xD);
        break;
    }
}
#undef SET_80103474
#undef ALT_80103474

extern s32 Big_actor06_face_a_tbl[];

/* Starts script N on the first face track: rewinds it and points it at the list. */
void Big_actor06_face_a_set(s32 unused, s8 *face, s32 index) {
    face[0xE] = 0;
    face[0xC] = 0;
    face[0xD] = -1;
    *(s32 *)(face + 4) = Big_actor06_face_a_tbl[index];
}

extern s32 Big_actor06_face_b_tbl[];

/* Starts script N on the second face track: rewinds it and points it at the list. */
void Big_actor06_face_b_set(s32 unused, s8 *face, s32 index) {
    face[0x11] = 0;
    face[0xF] = 0;
    face[0x10] = -1;
    *(s32 *)(face + 8) = Big_actor06_face_b_tbl[index];
}

/* Steps both face tracks and copies a new picture to model parts 0x10 and 0x12 when a frame
 * changes. In a list 0x3F holds the last frame and 0x7F starts over. */
void Big_actor06_face_step(OBJ_WORK *actor, FaceAnim *face) {
    s8 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x3F) {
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
    if (next != 0x3F) {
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

void Big_actor0E_run(UpdateActor *actor, u8 *arg1, void *arg2);
void Big_actor0E_face_step();

/* Big actor 0x0E: saves last frame's place, runs its scene part and its face track, then the
 * animation. */
void Big_actor0E_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    Big_actor0E_run(actor, Scene_work, (u8 *)actor + 0x4E0);
    Big_actor0E_face_step(actor, (u8 *)actor + 0x4E0);
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
}

#include "stage_effect_vec.h"
typedef struct {
    u8 pad0[8];
    u8 scene, shot;
    u8 padA[6];
    s32 frame;
} Cutscene_8010390C;
typedef struct { u8 pad0[2]; s16 timer; } Face_8010390C;
/* Its part in a scene, stepped by byte 8: set-up, then walks, turns, changes animation and
 * starts face scripts at set cue times of set shot parts. The local struct's fields scene and shot
 * are the scene's shot and part. */
void Big_actor0E_run(UpdateActor *actor, u8 *arg1, void *arg2) {
#define cutscene ((Cutscene_8010390C *)arg1)
#define face ((Face_8010390C *)arg2)
    void Obj_move_by_heading();
    void Vec_offset_by_heading();
    void Vec_fixed_to_short();
    void Big_actor0E_face_set();
    EffectVecL step;
    EffectVecS whole;

    switch (actor->routine) {
    case 0:
        actor->flags |= 2;
        ((void (*)(void *, s32))Obj_model_set)(actor, 0);
        *(s32 *)((u8 *)actor + 0x158) = 0x02000200;
        *(s32 *)((u8 *)actor + 0x15C) = 0x200;
        *(s16 *)((u8 *)actor + 0x15E) = 0x4210;
        actor->action = 1;
        *(s32 *)((u8 *)actor + 0x78) = 0;
        actor->prevAction = 0xFF;
        Big_actor0E_face_set(actor, face, 0);
        actor->routine++;
        break;
    case 1:
        Obj_move_by_heading(actor, 0x2E, 0, 0);
        if (cutscene->frame > 0xC) {
            actor->rot.y -= 0x16;
        }
        if (cutscene->frame == 0x20) {
            actor->action = 2;
            actor->routine++;
        }
        break;
    case 2:
        if (*((u8 *)actor + 0xA4) < 0x11) {
            Vec_offset_by_heading(&step, actor->rot.y - 0x1B8, 0x2E, 0, 0);
            Vec_fixed_to_short(&step, &whole);
            actor->pos.x += whole.x;
            actor->pos.z += whole.z;
            actor->fixed.x += step.x;
            actor->fixed.z += step.z;
        }
        if (cutscene->shot == 4) {
            if (cutscene->frame == 0x69) {
                Big_actor0E_face_set(actor, face, 1);
            } else if (cutscene->frame == 0xB4) {
                actor->action = 3;
                actor->routine++;
            }
        }
        break;
    case 3:
        if (*((u8 *)actor + 0xA4) == 0x19) {
            Big_actor0E_face_set(actor, face, 2);
        } else if (*((u8 *)actor + 0xA4) == 0x1A) {
            Big_actor0E_face_set(actor, face, 3);
        }
        if (*(u16 *)&cutscene->scene == 1) {
            actor->routine++;
        }
        break;
    case 4:
        if (cutscene->shot == 1) {
            switch (cutscene->frame) {
            case 0x78:
            case 0xB4:
            case 0x10E:
                Big_actor0E_face_set(actor, face, 4);
                break;
            case 0x118:
                actor->routine++;
                break;
            }
        }
        break;
    case 5:
        if (cutscene->shot == 2 && cutscene->frame == 1) {
            actor->action = 6;
            face->timer = 0;
            actor->routine++;
        }
        break;
    case 6:
        actor->prevAction = 0xFF;
        if (cutscene->shot == 2) {
            if (cutscene->frame == 0x23 || cutscene->frame == 0x46) {
                Big_actor0E_face_set(actor, face, 4);
            } else if (cutscene->frame == 0x96) {
                actor->routine++;
            }
        }
        break;
    case 7:
        if (cutscene->shot == 2 && cutscene->frame == 0xE6) {
            actor->action = 4;
            face->timer = 0;
            Big_actor0E_face_set(actor, face, 5);
            actor->routine++;
        }
        break;
    case 8:
        if (*(s8 *)((u8 *)actor + 0xA7) == -1) {
            actor->routine++;
        }
        break;
    case 9:
        Big_actor0E_face_set(actor, face, 5);
        actor->routine++;
        break;
    case 10:
        break;
    }
#undef cutscene
#undef face
}

extern s32 Big_actor0E_face_tbl[];

/* Starts script N on the first face track: rewinds it and points it at the list. */
void Big_actor0E_face_set(s32 unused, s8 *face, s32 index) {
    face[0xE] = 0;
    face[0xC] = 0;
    face[0xD] = -1;
    *(s32 *)(face + 4) = Big_actor0E_face_tbl[index];
}

typedef struct {
    u8 pad0[4];
    s8 *script;
    u8 pad8[4];
    u8 frame;
    s8 shown;
    s8 index;
} FaceScript80103CB8;

/* Steps the face track and copies a new picture to model part 0xB when the frame changes. In
 * the list 0x7E holds the last frame and 0x7F starts over. */
void Big_actor0E_face_step(OBJ_WORK *actor, FaceScript80103CB8 *face) {
    s32 next;

    next = face->script[face->index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->index = 0;
        } else {
            face->index++;
        }
    }
    face->frame = face->script[face->index];
    if ((s8)face->frame != face->shown) {
        Model_part_uv_copy(actor->model, 0xC000B, Uv_cell_offset((s8)face->frame, 0x1F, 0x21, 8));
    }
    face->shown = face->frame;
}

extern s32 (*Shot12_variant_tbl[])();

/* Runs the routine for the shot's variant (byte 3), passing the work block at 0xCC. */
void Shot12_main(SHOT12_WORK *actor) {
    Shot12_variant_tbl[actor->variant](actor, &actor->bob_phase);
}

#include "stage_effect_vec.h"
extern ActorFixed Shot12_scale;
extern void (*Shot12_v0_mode_tbl[])(void *, s32);
extern void RotMatrixYXZ(void *, void *);
extern void ScaleMatrix(void *, s32 *);

/* Keeps last frame's pose, runs the mode routine (byte 8), then rebuilds the draw matrix from the angles
   and a fixed scale and adds the hit test shape. */
void Shot12_v0_main(SHOT12_WORK *actor, s32 arg1) {
    ActorFixed scale = Shot12_scale;

    *(EffectVecS *)&actor->prev_x = *(EffectVecS *)&actor->x;
    *(EffectVecL *)&actor->prev_x_fixed = *(EffectVecL *)&actor->x_fixed;
    *(EffectVecS *)&actor->prev_pitch = *(EffectVecS *)&actor->pitch;
    Shot12_v0_mode_tbl[actor->mode](actor, arg1);
    RotMatrixYXZ(&actor->pitch, (u8 *)actor + 0x8C);
    ScaleMatrix((u8 *)actor + 0x8C, (s32 *) &scale);
    *(EffectVecS *)&actor->draw_pos[0] = *(EffectVecS *)&actor->x;
    Obj_solid_add((UpdateActor *) actor, 1, -1, 0);
}

/* Init of shot 0x12 variants 0 and 4: loads the model (from the second model list in stage 0x0D),
   remembers the height in the work block and spawns two effects of kind 0x15 that belong to it. */
void Shot12_v0_init(SHOT_WORK *shot, u8 *bob) {
    extern s8 Game_stage_no;
    void Obj_model_set_extra(u8 *, s32);
    EFFECT_WORK *effect;

    shot->flags |= 6;
    if (Game_stage_no == 0xD) {
        Obj_model_set_extra(shot, 0);
    } else {
        Obj_model_set((s32)shot, 0);
    }
    M2C_FIELD(shot, s32 *, 0xB4) = 0x808080;
    shot->examine_box = 0;
    *(s16 *)bob = 0;
    *(u16 *)(bob + 2) = (u16)shot->y;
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
        if ((u32)(*(s32 *)(scene + 0x10) - 0x14) < 0x64) {
            shot->heading += 8;
        } else if (*(s32 *)(scene + 0x10) == 0x78) {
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
void Shot12_v1_hit_add(SHOT12_WORK *, void *);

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
    *(ActorVector *)((u8 *)actor + 0xAC) = actor->pos;
    Obj_solid_add(actor, 1, -1, 0);
    Shot12_v1_hit_add(actor, work);
    *(s32 *)((u8 *)actor + 0xBC) = 0;
    *(s32 *)((u8 *)actor + 0xC4) = 0;
}

#include "stage_w4_spawn_fx.h"
void *Actor12_masked_spawn();
void Shot12_step_rates_set(SHOT_WORK *, u8 *);
extern u8 Shot12_v1_step_tbl[];
extern u8 Shot12_v2_step_tbl[];

/* Init of shot 0x12 variants 1 and 2: model, speeds, the list of driving steps for the variant, two
   effects of kind 0x15 and a trail. */
void Shot12_v1_init(SHOT12_WORK *actor, u8 *move) {
    SpawnFx *fx;
    u8 *points[2];

    actor->flags |= 6;
    Obj_model_set((s32)actor, 0);
    actor->speed_x = 0x100;
    M2C_FIELD(actor, s32 *, 0xB4) = 0x808080;
    actor->examine_box = 0;
    actor->speed_y = 0;
    actor->speed_z = 0;
    *(s32 *)(move + 0x10) = actor->speed_x << 16;
    *(s32 *)(move + 0x14) = actor->speed_z << 16;
    *(s32 *)(move + 0x20) = actor->heading << 16;
    if (actor->variant == 1) {
        *(u8 **)(move + 0x2C) = Shot12_v1_step_tbl;
    } else {
        *(u8 **)(move + 0x2C) = Shot12_v2_step_tbl;
    }
    Shot12_step_rates_set(actor, move);
    actor->big_sphere_hit_word = 0;
    M2C_FIELD(actor, s32 *, 0xC0) = 0;
    actor->small_sphere_hit_word = 0;
    M2C_FIELD(actor, s32 *, 0xC8) = 0;
    fx = (SpawnFx *)Effect_alloc();
    if (fx != 0) {
        fx->active = 1;
        fx->type = 0x15;
        fx->param = 0;
        fx->owner = actor->id;
        fx->flags |= 0x20;
        fx->slot = 0;
    }
    fx = (SpawnFx *)Effect_alloc();
    if (fx != 0) {
        fx->active = 1;
        fx->type = 0x15;
        fx->param = 1;
        fx->owner = actor->id;
        fx->flags |= 0x20;
    }
    points[0] = points[1] = &actor->x;
    *(s32 *)(move + 0x28) = Actor12_masked_spawn(actor, 2, &actor->x);
    actor->act = 0;
    actor->mode++;
}

extern u8 Player_pos_fixed[];
extern s16 Game_stage_life;
extern s16 Game_stage_life_max;
extern u16 Game_stage_vars;
void Swing_Camera2();
void Obj_move_by_heading(NpcActor *, s16, s16, s16);
void Vec_fixed_to_short();
s32 Vec_distance_xz();
extern s16 Shot12_loop_start_point[];

typedef struct { s16 x, y, z, pad; } Vec16_80104444;
typedef struct { s32 x, y, z, pad; } Vec32_80104444;

typedef struct {
    s16 jump, x, z, angle;
    u16 time;
    s16 next;
} Step_80104444;

typedef struct {
    Vec32_80104444 fixed;
    Vec16_80104444 prevPos;
    Vec32_80104444 prevFixed;
} Place_80104444;

typedef struct {
    u8 pad0[0xC];
    u8 flags;
} Owner_80104444;

typedef struct {
    u8 pad0[4];
    s16 timer;
    s16 nextX, nextZ, nextAngle, link;
    u8 padE[2];
    s32 speedX, speedZ, accelX, accelZ;
    s32 angle, turn;
    Owner_80104444 *owner;
    Step_80104444 *step;
} Move_80104444;

typedef struct {
    u8 pad0[9];
    u8 routine;
    u8 padA[0xA];
    Vec16_80104444 pos;
    Vec32_80104444 fixed;
    Vec16_80104444 prevPos;
    Vec32_80104444 prevFixed;
    s16 forward, up, side, pad4A;
    u8 pad4C[8];
    Vec16_80104444 rot;
    u8 pad5C[0xBC - 0x5C];
    s32 hitA;
    u8 padC0[4];
    s32 hitB;
} Actor_80104444;

#define actor ((Actor_80104444 *)arg0)
#define move ((Move_80104444 *)arg1)
#define place ((Place_80104444 *)&Player_pos_fixed)
/* Mode 1 of shot 0x12 variants 1 and 2: drives along a list of steps. A step with a jump moves the
   shot and the player by the same distance. In action 0 it switches to a looping list on reaching
   a set point. A hit on either sphere (unless the first of Game_stage_vars is set) shakes the camera
   and is taken off the stage life (Game_work 0x5C), never below 0; at half of its maximum (0x5E) or
   less, each hit also sets bit 0 of byte 0xC of the trail object the shot carries. */
void Shot12_v1_play(void *arg0, void *arg1) {
    extern Step_80104444 Shot12_loop_step_tbl[];
    s32 damageA = 0;
    s32 damageB = 0;
    s32 dx;
    s32 dz;
    s16 link;
    Vec32_80104444 *fixed;
    Vec32_80104444 *prevFixed;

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
void Shot12_step_rates_set(SHOT_WORK *shot, u8 *move) {
    s16 *step = *(s16 **)(move + 0x2C);
    s32 turn;

    *(s16 *)(move + 4) = step[4];
    *(s16 *)(move + 6) = step[1];
    *(s16 *)(move + 8) = step[2];
    *(s16 *)(move + 0xA) = step[3];
    *(s16 *)(move + 0xC) = step[5];
    *(s32 *)(move + 0x18) = ((*(s16 *)(move + 6) - shot->speed_x) << 16) / *(s16 *)(move + 4);
    *(s32 *)(move + 0x1C) = ((*(s16 *)(move + 8) - shot->speed_z) << 16) / *(s16 *)(move + 4);
    turn = (*(s16 *)(move + 0xA) - shot->heading) & 0xFFF;
    if (turn > 0x800) {
        turn -= 0x1000;
    }
    if (turn < -0x800) {
        turn = 0x1000 - turn;
    }
    *(s32 *)(move + 0x24) = (turn << 16) / *(s16 *)(move + 4);
}

/* While the shot is visible, adds two hit spheres for it: radius 0x100 at 0x280 above its position
   and radius 0x60 at its position, each with its own hit word. */
void Shot12_v1_hit_add(SHOT12_WORK *shot, void *move) {
    typedef struct { s16 x, y, z, pad; } SVec8011250C;
    SHOT12_WORK *work = shot;
    u8 *data = move;

    if (work->flags & 1) {
        *(SVec8011250C *)(data + 0x38) = *(SVec8011250C *)&work->x;
        *(SVec8011250C *)(data + 0x30) = *(SVec8011250C *)(data + 0x38);
        *(u16 *)(data + 0x3A) -= 0x280;
        Hit_sphere_add(data + 0x30, 0x100, 0, 0, work->id, (s32 *)(&work->big_sphere_hit_word), 0x2000000, 0, 0);
        Hit_sphere_add(data + 0x38, 0x60, 0, 0, work->id, (s32 *)(&work->small_sphere_hit_word), 0x2000000, 0, 0);
    }
}

#include "stage_w5_vec.h"
extern void (*Shot12_v3_mode_tbl[])(u8 *, u16 *);

/* Variant 3 of shot 0x12: keeps the last pose, runs the routine for its mode, bobs the height on a sine wave,
   rebuilds the matrix at 1/8 scale and queues the object as solid. */
void Shot12_v3_main(SHOT12_WORK *actor, u16 *bob) {
    ActorFixed scale = Shot12_scale;

    *(W5Vec16 *)&actor->prev_x = *(W5Vec16 *)&actor->x;
    *(W5Vec32 *)&actor->prev_x_fixed = *(W5Vec32 *)&actor->x_fixed;
    *(W5Vec16 *)&actor->prev_pitch = *(W5Vec16 *)&actor->pitch;
    Shot12_v3_mode_tbl[actor->mode](actor, bob);
    actor->y = bob[1] + ((Sin64_tbl[bob[0] & 0x3F] * 5) >> 12);
    bob[0]++;
    actor->x_fixed = actor->x << 16;
    actor->y_fixed = actor->y << 16;
    actor->z_fixed = actor->z << 16;
    RotMatrixYXZ(&actor->pitch, (u8 *)actor + 0x8C);
    ScaleMatrix((u8 *)actor + 0x8C, (s32 *)&scale);
    *(W5Vec16 *)&actor->draw_pos[0] = *(W5Vec16 *)&actor->x;
    Obj_solid_add((UpdateActor *)actor, 1, -1, 0);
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
    M2C_FIELD(shot, s32 *, 0xB4) = 0x808080;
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

RODATA_FILE(01);
RODATA_WORDS(Shot12_scale, "0x00000200, 0x00000200, 0x00000200, 0x00000000");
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

typedef struct { s16 x, y, z, pad; } SaveVec16;
typedef struct { s32 x, y, z, pad; } SaveVec32;
extern void (*Shot12_v4_mode_tbl[])(u8 *, s32);

/* Variant 4 of shot 0x12: keeps the last pose, runs the routine for its mode and rebuilds the matrix at 1/8
   scale. Unlike variant 3 it does not queue the object as solid. */
void Shot12_v4_main(SHOT12_WORK *actor, s32 bob) {
    ActorFixed scale = Shot12_scale;

    *(SaveVec16 *)&actor->prev_x = *(SaveVec16 *)&actor->x;
    *(SaveVec32 *)&actor->prev_x_fixed = *(SaveVec32 *)&actor->x_fixed;
    *(SaveVec16 *)&actor->prev_pitch = *(SaveVec16 *)&actor->pitch;
    Shot12_v4_mode_tbl[actor->mode](actor, bob);
    RotMatrixYXZ(&actor->pitch, (u8 *)actor + 0x8C);
    ScaleMatrix((u8 *)actor + 0x8C, (s32 *)&scale);
    *(SaveVec16 *)&actor->draw_pos[0] = *(SaveVec16 *)&actor->x;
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

#include "stage_orbit_1050e8.h"
extern Scale1050E8 Shot14_scale;
extern s32 rcos(s32);
extern s32 rsin(s32);

/* Shot 0x14: circles the point where it was placed, on the ground plane. The first call takes the radius (ten
   times byte 0xD), the speed (byte 0xE), the direction (byte 0xF) and the model list (byte 0xC); later calls
   turn it one step along the circle. */
void Shot14_main(SHOT14_WORK *actor) {
    Scale1050E8 scale = Shot14_scale;
    Orbit1050E8 *orbit = (Orbit1050E8 *)((u8 *)actor + 0xCC);

    if (actor->mode == 0) {
        orbit->angle = 0x800;
        actor->pitch = 0;
        actor->roll = 0;
        actor->flags |= 6;
        orbit->x = actor->x;
        orbit->y = actor->y;
        orbit->z = actor->z;
        orbit->radius = actor->radius_tens * 10;
        if (actor->direction == 0) {
            actor->heading = 0x400;
            orbit->speed = actor->circle_speed;
        } else {
            actor->heading = 0xC00;
            orbit->speed = -actor->circle_speed;
        }
        actor->x = orbit->x + (orbit->radius * rsin(0x800) >> 12);
        actor->z = orbit->z + (orbit->radius * rcos(0x800) >> 12);
        *(ActorVector *)&actor->draw_x = *(ActorVector *)&actor->x;
        if (actor->model_list == 0) {
            Obj_model_set((s32)actor, 0);
        } else {
            Obj_model_set_extra(actor, 0);
        }
        actor->model_color = 0x808080;
        actor->mode++;
    } else {
        *(ActorVector *)&actor->prev_x = *(ActorVector *)&actor->x;
        *(ActorFixed *)&actor->prev_x_fixed = *(ActorFixed *)&actor->x_fixed;
        *(ActorVector *)&actor->prev_pitch = *(ActorVector *)&actor->pitch;
        orbit->angle = (orbit->angle + orbit->speed) & 0xFFF;
        actor->heading = ((u16)actor->heading + orbit->speed) & 0xFFF;
        actor->x = orbit->x + (orbit->radius * rsin((s16)orbit->angle) >> 12);
        actor->z = orbit->z + (orbit->radius * rcos((s16)orbit->angle) >> 12);
    }
    ((ActorFixed *)(&actor->x_fixed))->x = actor->x << 16;
    ((ActorFixed *)(&actor->x_fixed))->y = actor->y << 16;
    ((ActorFixed *)(&actor->x_fixed))->z = actor->z << 16;
    RotMatrixYXZ(&actor->pitch, (u8 *)actor + 0x8C);
    ScaleMatrix((u8 *)actor + 0x8C, (s32 *)&scale);
    *(ActorVector *)&actor->draw_x = *(ActorVector *)&actor->x;
}

/* Does nothing. */
void Shot25_main(EVE_WORK *work) {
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
    if (actor->param) {
        Obj_model_set((s32)actor, (s32)&actor->param);
    } else {
        Obj_model_set((s32)actor, 0);
    }
    if (actor->kind == 0x26) {
        actor->x158 = 0x01D701D7;
        actor->x15C.word = 0x1D7;
    } else if (actor->kind == 0x24 || actor->kind == 0x30 ||
               actor->kind == 0x42 || actor->kind == 0x53 ||
               actor->kind == 0x5C || actor->kind == 0x44) {
        actor->x158 = 0x021A021A;
        actor->x15C.word = 0x21A;
    } else if (actor->kind == 0x5E) {
        actor->x158 = 0x020001C0;
        actor->x15C.word = 0x180;
    } else {
        actor->x158 = 0x02000200;
        actor->x15C.word = 0x200;
    }
    actor->x15C.halves.high = 0x4210;
    state->mode = 2;
    state->timer = 0;
    if (actor->options & 0x10) {
        state->range = 10000;
    } else {
        state->range = 5000;
    }
    state->home = actor->pos;
    state->homeAngle = actor->angle;
    actor->table = Npc_examine_box;
    actor->speed = 0;
    actor->x58 = 0;
    actor->x44 = 0;
    actor->x48 = 0;
    actor->x6E = 0;
    actor->xB0 = 0;
    actor->xB2 = 0;
    actor->x78 = 0;
    actor->routine = 1;
    actor->xA = 0;
    actor->xB = 0;
    actor->step = actor->options & 7;
    Obj_anim_set(actor, 0, 0);
    Npc_play((UpdateActor *)actor);
}

extern ActorParams Npc_shadow_tbl[];
s32 Npc_player_near_ahead_check(NPC_WORK *, s16, s32);
void Npc_talk_try(NPC_WORK *);
extern void (*Npc_act_tbl[])(UpdateActor *);

/* One frame of a townsperson; does nothing while the player is out of its range.
 * Takes an examine by the player, runs the action for byte 9, then keeps the actor
 * on the floor (unless options bit 5), steps the animation and queues its shadow. */
void Npc_play(UpdateActor *actor) {
    ActorParams *params = &Npc_shadow_tbl[actor->kind];
    UpdateState *state = &actor->state;

    if (!(Npc_player_near_ahead_check((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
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
    npc->x35C = 0;
    npc->x366 = npc->param0 * 8;
    npc->x35E = npc->x366;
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
    } else if (Npc_player_near_ahead_check((void *) actor, 0x40, 0x64) & 0xFF) {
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
        actor->xA = 1;
        actor->x35C = 1 - actor->x35C;
        actor->x35E = actor->x366 - actor->x35E;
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
    void *state;

    state = &actor->talk_flags;
    if (actor->anim_end < 0) {
        kind = actor->kind;
        if (kind != 0x49) {
            actor->anim_no = Npc_idle_anim_get(kind);
        }
    }
    timer = M2C_FIELD(state, u16 *, 8) - 1;
    M2C_FIELD(state, u16 *, 8) = timer;
    if ((timer << 0x10) == 0) {
        kind_now = actor->kind;
        if (kind_now == 0x49) {
            actor->anim_no = 9;
            actor->step = 0xAU;
        } else {
            actor->anim_no = Npc_walk_anim_get(kind_now);
            actor->step++;
        }
        if (M2C_FIELD(state, s16 *, 0x14) != 0) {
            M2C_FIELD(actor, u16 *, 0x64) = (u16) M2C_FIELD(state, u16 *, 0xA);
        } else {
            M2C_FIELD(actor, u16 *, 0x64) = (u16) ((M2C_FIELD(state, u16 *, 0xA) + 0x800) & 0xFFF);
        }
        M2C_FIELD(state, u16 *, 0x16) = (u16) M2C_FIELD(state, u16 *, 0x1E);
    }
}

/* Patrol, step 8: turns to the new direction. After a walk back it is also put at its
 * home point and facing again, so that errors do not build up. */
void Npc_act_patrol_end_back(WORK *actor) {
    s16 turn = Angle_turn_step(actor->targetAngle, actor->angle, 0x40);

    actor->angle = (actor->angle + turn) & 0xFFF;
    if (turn == 0) {
        actor->xA = 1;
        if (actor->x35C != 0) {
            actor->pos = actor->homePos;
            actor->posFxX = actor->pos.x << 16;
            actor->posFxY = actor->pos.y << 16;
            actor->posFxZ = actor->pos.z << 16;
            actor->angle = actor->homeAngle;
        }
        actor->x35C = 1 - actor->x35C;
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
        if (Npc_player_near_ahead_check(actor, 0x40, 0x64) & 0xFF) {
            if (actor->u.path.left >= (actor->u.path.length - 5)) {
                actor->timer = 0x3CU;
                return;
            }
            actor->anim_no = Npc_walk_anim_get(actor->kind);
            actor->step = 4;
            M2C_FIELD(actor, s16 *, 0x64) = (s16) (((u16)actor->heading + 0x800) & 0xFFF);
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
    actor->u.path.length = actor->xE * 8;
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
    } else if ((u8)Npc_player_near_ahead_check((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
        actor->action = Npc_idle_anim_get(actor->kind);
        state->timer = 60;
        actor->phase = 6;
    }
}

/* Circuit, step 3: walks round a half turn, at the turn rate in the byte at 0xF. It
 * stops for 60 frames if the player is in the way. */
void Npc_act_circuit_bend(NPC_WORK *actor) {
    u8 *state = &actor->talk_flags;
    s16 turn;

    turn = Angle_turn_step(M2C_FIELD(actor, s16 *, 0x64), actor->heading, (s8)actor->xF);
    if ((actor->u.path.reversed == 0 && turn < 0) || (actor->u.path.reversed != 0 && turn > 0)) {
        turn = -turn;
    }
    if (turn == 0) {
        M2C_FIELD(state, s16 *, 0x14) = 1 - M2C_FIELD(state, u16 *, 0x14);
        M2C_FIELD(state, s16 *, 0x18) = M2C_FIELD(state, u16 *, 0x1E);
        M2C_FIELD(state, s16 *, 0x16) = 1 - M2C_FIELD(state, u16 *, 0x16);
        actor->step = 1;
    } else if (--M2C_FIELD(state, s16 *, 8) != 0) {
        if ((u8)Npc_player_near_ahead_check((void *)actor, 0x40, 0x64)) {
            actor->anim_no = Npc_idle_anim_get(actor->kind);
            M2C_FIELD(state, s16 *, 8) = 0x3C;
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
    s16 turn = Angle_turn_step(actor->x364, actor->angle, actor->x350);

    if (turn == 0) {
        if (actor->x35E != 0) {
            actor->x35C = 1 - actor->x35C;
        }
        actor->xA = 1;
        actor->x362 = 1 - actor->x362;
        actor->x360 = actor->x366 - actor->x360 + 1;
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
        if (Npc_player_near_ahead_check(actor, 0x40, 0x64) & 0xFF) {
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
    npc->x35C = npc->param0 * 16;
    npc->x35E = npc->param1 * 16;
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

    if ((u8)Npc_player_near_ahead_check((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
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

    if (Npc_player_near_ahead_check(actor, 0x40, 0x64) & 0xFF) {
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
        actor->xA = actor->x366;
    }
    actor->angle = (actor->angle + turn) & 0xFFF;
}

/* Wander, step 6: sets up a half turn, after which it picks again (step 1). */
void Npc_act_wander_half_turn(StageNpc *npc) {
    npc->targetAngle = (npc->angle + 0x800) & 0xFFF;
    npc->action = Npc_walk_anim_get(npc->kind);
    npc->x366 = 1;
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

    if (!(actor->xD & 0x40)) {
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

extern M2C_UNK Player_pos;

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

    if (!(actor->xD & 0x40)) {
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
    if ((u8)Npc_player_near_ahead_check((struct ACTOR_WORK *)actor, 0xFA, 0xC8)) {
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
        Talk_start(&work->x, 0xD, 0, work->xC);
        work->talk_step++;
    }
    work->heading = (work->heading + Vec_turn_step(&work->x, &player->x14, work->heading, work->talk_turn_rate)) & 0xFFF;
}

extern M2C_UNK Player_pos;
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

    if ((turn == 0) || (actor->xD & 0x80)) {
        if (Camera_in_move() == 0) {
            player->x0 |= 2;
            Player_work.x9 = 0;
            Player_work.xA = 0;
            actor->anim_no = actor->talk_saved_anim;
            actor->talk_flags |= 2;
            actor->act = actor->xD & 7;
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
    actor->heading = (actor->heading + Vec_turn_step(&actor->x, &Player_work.x14, actor->heading, actor->talk_turn_rate)) & 0xFFF;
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
        actor->act = (s8) (actor->xD & 7);
    }
    actor->heading = (s16) (((u16) actor->heading + turn) & 0xFFF);
}

extern s32 Player_examine_obj;

/* If this actor is the one the player examines, starts a talk: action 6 for
   kind 0x34, 7 for kind 0x11, 8 for kind 0x49, else 4; talk step 0, flag 4
   set and flag 2 cleared. */
void Npc_talk_try(NPC_WORK *actor) {
    NPC_WORK *work = (u8 *)actor;
    u8 *examined = (u8 *)Player_examine_obj;
    u8 *talk_state = &work->talk_flags;

    if (examined == work) {
        if (examined[2] == 0x34) {
            examined[9] = 6;
        } else if (examined[2] == 0x11) {
            examined[9] = 7;
        } else if (examined[2] == 0x49) {
            examined[9] = 8;
        } else {
            examined[9] = 4;
        }
        talk_state[3] = 0;
        M2C_FIELD(talk_state, u16 *, 0) = (M2C_FIELD(talk_state, u16 *, 0) | 4) & 0xFFFD;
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

/* Tells whether the player is within `range` in x and in z of the point `ahead` in front
 * of the actor. Both are in whole position units; ahead 0 is the actor's own position. */
s32 Npc_player_near_ahead_check(NPC_WORK *actor, s16 ahead, s32 range) {
    OFS ofs;
    s32 ox;
    s32 oz;
    s32 dx;
    s32 dz;

    Vec_offset_by_heading(&ofs, actor->heading, ahead << 4, 0, 0);
    ox = ofs.x2;
    oz = ofs.xA;
    dx = range + ((u16)actor->x + ox - Player_work.x14);
    dz = range + ((u16)actor->z + oz - Player_work.x18);
    if ((u16)dx < (u16)range * 2) {
        if ((u16)dz < (u16)range * 2) {
            return 1;
        }
    }
    return 0;
}

void Actor00_r4_init(UpdateActor *, UpdateState *);
void Actor00_r4_talk(UpdateActor *, UpdateState *);

/* One frame of routine 4 of ten actor kinds (0x00 is the lowest): set-up on the first, the talk
 * routine after. Then queues it as solid, adds its shadow and runs the animation. */
void Actor00_r4_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    if (actor->routine == 0) {
        Actor00_r4_init(actor, &actor->state);
    } else {
        Actor00_r4_talk(actor, &actor->state);
    }
    Obj_solid_add(actor, 1, -1, 0);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
}

/* Set-up of routine 4 of ten actor kinds: model (byte 0xC picks the model list), neutral colour, put
 * on the floor. Byte 0xD picks its message, the two story flags and the exit of its talk block. */
void Actor00_r4_init(UpdateActor *actor, UpdateState *state) {
    extern s32 D_8010E41C[];
    extern s32 Actor00_r4_message_tbl[];
    extern s32 Actor00_r4_done_flag_tbl[];
    extern s32 Actor00_r4_exit_tbl[];
    extern s32 Actor00_r4_test_flag_tbl[];
#define self ((u8 *)actor)
    s16 ground;

    actor->flags |= 2;
    if (*(s8 *)(self + 0xC) == 0) {
        Obj_model_set((s32)actor, (s32)(self + 3));
    } else {
        Obj_model_set_extra((u8 *)actor, (s32)(self + 3));
    }
    *(s32 *)(self + 0x158) = 0x02000200;
    *(s32 *)(self + 0x15C) = 0x200;
    *(u16 *)(self + 0x15E) = 0x4210;
    *(s32 *)(self + 0x78) = 0;
    ground = Obj_ground_height_get((u8 *)actor);
    actor->pos.y = ground;
    actor->fixed.y = ground << 16;
    *(s32 **)(self + 0x10) = D_8010E41C;
    *(s16 *)(self + 0x6E) = 0;
    *(s16 *)(self + 0xB0) = 0;
    *(s16 *)(self + 0xB2) = 0;
    actor->action = 0;
    actor->prevAction = 0xFF;
    ((s32 *)state)[0] = Actor00_r4_message_tbl[*(s8 *)(self + 0xD)];
    ((s32 *)state)[1] = Actor00_r4_done_flag_tbl[*(s8 *)(self + 0xD)];
    ((s32 *)state)[2] = Actor00_r4_test_flag_tbl[*(s8 *)(self + 0xD)];
    ((s32 *)state)[3] = 1;
    ((s32 *)state)[4] = Actor00_r4_exit_tbl[*(s8 *)(self + 0xD)];
    actor->step = 0;
    actor->routine += 1;
#undef self
}

RODATA_WORDS(Shot14_scale, "0x00000200, 0x00000200, 0x00000200, 0x00000000");
typedef struct {
    u16 posX, posY, posZ, angle;
    u8 stage, area, entry;
} Exit_80108040;

typedef struct {
    s32 message, doneFlag, testFlag, done;
    Exit_80108040 *exit;
} Talk_80108040;

typedef struct {
    u8 state;
    u8 pad1[0x14 - 1];
    ActorVector pos;
    u8 pad1C[0xBD - 0x1C];
    u8 flags;
    u8 padBE[0x184 - 0xBE];
    void *target;
} Player_80108040;

typedef struct {
    u8 pad0[9];
    u8 step;
    u8 padA[4];
    s8 kind;
    u8 padF[5];
    ActorVector pos;
    u8 pad1C[0x56 - 0x1C];
    s16 angle;
    u8 pad58[0x64 - 0x58];
    s16 turnRate;
    u8 pad66[0xAC - 0x66];
    u8 action;
    u8 padAD[0x180 - 0xAD];
    ActorVector head;
} Actor_80108040;

typedef struct {
    s16 posX, posY, posZ;
    u8 pad6[4];
    s16 angle;
    s8 stage, mode, area, entry, effect;
    u8 sound;
} Request_80108040;

/* The talk routine: when the player talks to the actor it turns to the player, a camera shot
 * closes on it and the message runs. Byte 0xE picks what follows: end (0), fade (1), fade only if
 * the test flag is on (2). Then sets the done flag, may ask for the area change in its exit record
 * and frees the actor; if the test failed in case 2 it waits to be talked to again.
 * The request struct's field names are shifted: stage, area, entry write state, stage number, area. */
void Actor00_r4_talk(UpdateActor *arg0, UpdateState *arg1) {
#define actor ((Actor_80108040 *)arg0)
#define talk ((Talk_80108040 *)arg1)
#define REQUEST ((Request_80108040 *)&Area_change_pos)
#define NONE 0x7FFFFFFF
#define TURN Vec_turn_step(&actor->pos, &player->pos, actor->angle, 0x800)
    Player_80108040 *player = (Player_80108040 *)&Player_work;
    s16 turn;
    ActorFixed spot;

    switch (actor->step) {
    case 0:
        if (player->target == actor) {
            actor->turnRate = (TURN < 0 ? -TURN : TURN) >> 3;
            player->target = 0;
            player->state &= 0xFD;
            player->flags |= 0x80;
            spot.x = actor->head.x;
            spot.y = actor->head.y - 0x20;
            spot.z = actor->head.z;
            Camera_shot_start(&spot, 0x100, Vec_heading(&player->pos, &actor->pos) + 0x800,
                          Camera_pitch);
            actor->step++;
        }
        break;
    case 1:
        turn = Vec_turn_step(&actor->pos, &player->pos, actor->angle, actor->turnRate);
        actor->angle = (actor->angle + turn) & 0xFFF;
        if (turn == 0 && Camera_in_move() == 0) {
            if (talk->message != NONE) {
                MojiTaskExec2(0, talk->message);
                actor->action = 8;
            }
            actor->step++;
        }
        break;
    case 2:
        if (talk->message != NONE) {
            if (!(*(s32 *)&Moji_flag & 0x8000000)) {
                switch (actor->kind) {
                case 0:
                    Camera_shot_end();
                    actor->step = 4;
                    break;
                case 1:
                    Screen_fade_start(0xA);
                    actor->step = 3;
                    break;
                case 2:
                    if (talk->testFlag != NONE) {
                        if (Sce_flag_test(talk->testFlag) != 0) {
                            Screen_fade_start(0xA);
                            actor->step = 3;
                        } else {
                            talk->done = 0;
                            Camera_shot_end();
                            actor->step = 4;
                        }
                    } else {
                        Camera_shot_end();
                        actor->step = 4;
                    }
                    break;
                }
            }
        } else {
            switch (actor->kind) {
            case 0:
                Camera_shot_end();
                actor->step = 4;
                break;
            case 1:
                Screen_fade_start(0xA);
                actor->step = 3;
                break;
            case 2:
                if (talk->testFlag != NONE) {
                    if (Sce_flag_test(talk->testFlag) != 0) {
                        Screen_fade_start(0xA);
                        actor->step = 3;
                    } else {
                        talk->done = 0;
                        Camera_shot_end();
                        actor->step = 4;
                    }
                } else {
                    Camera_shot_end();
                    actor->step = 4;
                }
                break;
            }
        }
        break;
    case 3:
        if (Screen_fade_state == 0) {
            Camera_shot_end();
            actor->step++;
        }
        break;
    case 4:
        if (Camera_in_move() == 0) {
            player->flags &= 0x7F;
            player->state |= 2;
            actor->step++;
        }
        break;
    case 5:
        if (talk->doneFlag != NONE) {
            if (talk->testFlag != NONE) {
                if (Sce_flag_test(talk->testFlag) != 0) {
                    Sce_flag_on(talk->doneFlag);
                }
            } else {
                Sce_flag_on(talk->doneFlag);
            }
        }
        if (talk->done == 1) {
            if ((s32)talk->exit != NONE) {
                REQUEST->stage = talk->exit->stage;
                REQUEST->area = talk->exit->area;
                REQUEST->entry = talk->exit->entry;
                REQUEST->posX = talk->exit->posX;
                REQUEST->posY = talk->exit->posY;
                REQUEST->posZ = talk->exit->posZ;
                REQUEST->angle = talk->exit->angle;
                REQUEST->mode = 0;
                REQUEST->sound = 0xFF;
                REQUEST->effect = 2;
            }
            Actor_free((s32)actor);
        } else {
            talk->done = 1;
            actor->step = 0;
        }
        break;
    }
}
#undef actor
#undef talk
#undef REQUEST
#undef NONE
#undef TURN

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
        M2C_FIELD(effect, u8 *, 0x8B) = 3;
        M2C_FIELD(effect, u8 *, 0x93) = 1;
        effect->anim_step = 0x2E808080;
        break;
    case 1:
        *(u8 *)&effect->model = 1;
        M2C_FIELD(effect, u8 *, 0x8B) = 6;
        M2C_FIELD(effect, u8 *, 0x93) = 1;
        effect->anim_step = 0x2E404040;
        break;
    case 3:
        *(u8 *)&effect->model = 4;
        M2C_FIELD(effect, u8 *, 0x8B) = 6;
        M2C_FIELD(effect, u8 *, 0x93) = 2;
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
void Actor12_draw_mask_set(void *trail, s32 alpha) {
    M2C_FIELD(trail, s8 *, 0x89) = (s8) (alpha & 0x3F);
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

extern int rand(void);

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

extern void Actor1D_r1_init(OBJ_WORK *, void *);
extern void Actor1D_circle_move(OBJ_WORK *, void *);

/* Keeps the old position and angles; the first frame (byte 8 at 0) runs the init routine and starts animation 0,
   later frames fly the circle and step the animation. */
void Actor1D_r1_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    if (actor->routine == 0) {
        Actor1D_r1_init(actor, &actor->state);
        Obj_anim_set(actor, 0, 0);
        actor->routine++;
    } else {
        Actor1D_circle_move(actor, &actor->state);
        Obj_anim_step(actor);
    }
}

/* Set-up of actor 0x1D routine 1: model, neutral colour, and its flight values from the script
 * bytes: speed (0xC), bob height (0xD) and period (0xE) in tens, turn per frame (0xF); the base height
 * is where it starts. */
void Actor1D_r1_init(OBJ_WORK *self, void *path) {
    OBJ_WORK *actor = (u8 *)self;
    s16 *vals = path;

    actor->flags |= 2;
    Obj_model_set_extra(actor, 0);
    *(s32 *)&actor->scale_x = 0x2000200;
    *(s32 *)&actor->scale_z = 0x200;
    actor->color = 0x4210;
    actor->body_box = 0;
    vals[0] = (s8)actor->xC * 10;
    vals[1] = (s8)actor->xD * 10;
    vals[2] = (s8)actor->xE * 10;
    vals[3] = (s8)actor->xF;
    vals[4] = 0;
    vals[5] = (u16)actor->y;
}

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

/* Actor 0x46: on the first frame sets the model and neutral colour; every frame runs its
 * animation. */
void Actor46_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    if (actor->routine == 0) {
        actor->flags |= 2;
        Obj_model_set((s32)actor, 0);
        *(s32 *)((u8 *)actor + 0x158) = 0x02000200;
        *(s32 *)((u8 *)actor + 0x15C) = 0x42100200;
        *(s32 *)((u8 *)actor + 0x78) = 0;
        actor->action = 0;
        actor->prevAction = 0xFF;
        actor->routine++;
    }
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
}

/* Set-up of actor 0x55: model, a fixed place on the floor facing 0xC00, speeds cleared,
 * animation 0. */
void Actor55_init(OBJ_WORK *actor) {
    s32 floor;

    actor->flags |= 2;
    ((void (*)(void *, s32))Obj_model_set)(actor, 0);
    actor->x = -0x4B0;
    M2C_FIELD(actor, s32 *, 0x64) = 0;
    *(s32 *)&actor->pitch = 0;
    *(s32 *)&actor->roll = 0;
    *(s32 *)&actor->speed_x = 0;
    *(s32 *)&actor->speed_z = 0;
    M2C_FIELD(actor, s32 *, 0x64) = 0;
    M2C_FIELD(actor, s32 *, 0x70) = 0;
    *(s32 *)&actor->airborne = 0;
    actor->z = -0xED;
    floor = ((s32 (*)(void *))Obj_ground_height_get)(actor);
    *(s32 *)&actor->scale_x = 0x02000200;
    actor->y = floor;
    actor->heading = 0xC00;
    *(s32 *)&actor->scale_z = 0x200;
    actor->color = 0x4210;
    actor->pitch = 0;
    actor->roll = 0;
    M2C_FIELD(actor, s8 *, 0x360) = 0;
    actor->x_fixed = actor->prev_x_fixed = actor->x << 16;
    actor->z_fixed = actor->prev_z_fixed = actor->z << 16;
    actor->y_fixed = actor->prev_y_fixed = actor->y << 16;
    ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 0, 0);
    M2C_FIELD(actor, s32 *, 0x350) = 0;
    actor->mode++;
}

extern u16 Pad_held;
extern u16 Pad_pressed;

/* A hand-driven mover (looks like a test routine): pad bit 0x2000 steps through animations 0
 * to 3; held bits 0x10/0x40 move x, 0x80/0x20 move z and 0x400/0x100 move y by 10. */
void Actor55_play(UpdateActor *actor) {
    if (Pad_pressed & 0x2000) {
        if (++actor->state.pad2[0x16] >= 4) {
            actor->state.pad2[0x16] = 0;
        }
        Obj_anim_set(actor, actor->state.pad2[0x16], 0);
        return;
    }
    if (Pad_held & 0x10) {
        actor->pos.x -= 0xA;
    }
    if (Pad_held & 0x40) {
        actor->pos.x += 0xA;
    }
    if (Pad_held & 0x80) {
        actor->pos.z -= 0xA;
    }
    if (Pad_held & 0x20) {
        actor->pos.z += 0xA;
    }
    if (Pad_held & 0x400) {
        actor->pos.y -= 0xA;
    }
    if (Pad_held & 0x100) {
        actor->pos.y += 0xA;
    }
    actor->fixed.x = (s16)actor->pos.x << 0x10;
    actor->fixed.z = (s16)actor->pos.z << 0x10;
    actor->fixed.y = (s16)actor->pos.y << 0x10;
    Obj_anim_step(actor);
}

/* Entry: runs the mode routine. */
void Actor55_main(OBJ_WORK *obj) {
    Actor55_mode_tbl[obj->mode](obj);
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
void Small_obj19_main(SMALL_OBJ_WORK *obj) {
    Small_obj19_mode_tbl[obj->mode](obj);
}

extern u8 Small_obj19_examine_box[];
/* Sets up a container that can be examined or hit. For variant 0 the
   placement's word at 0x3E is kept at 0x44 as a story flag that its contents
   need. Loads the model, turns it by byte 0xF and sets at 0x10 the box that
   Pl_examine_check tests. */
void Small_obj19_init(SMALL_OBJ19_WORK *actor) {
    s32 unused[4];

    actor->flags |= 6;
    if (actor->variant == 0) {
        s32 param = actor->param;

        actor->param = 0;
        M2C_FIELD(actor, s32 *, 0x44) = param;
    }
    Obj_model_set((s32) actor, (s32) (&actor->variant));
    actor->rotation[0] = 0x1000;
    actor->rotation[1] = 0;
    actor->rotation[2] = 0x1000;
    actor->rotation[3] = 0;
    actor->rotation[4] = 0x1000;
    M2C_FIELD(actor, s32 *, 0x2C) = 0;
    M2C_FIELD(actor, s32 *, 0x30) = 0;
    M2C_FIELD(actor, s32 *, 0x34) = 0;
    RotMatrixY(actor->yaw_steps << 6, actor->rotation);
    actor->color = 0x808080;
    actor->examine_box = Small_obj19_examine_box;
    actor->hit_word = 0;
    M2C_FIELD(actor, s32 *, 0x4C) = 0;
    actor->mode++;
}

extern s32 (*Small_obj19_variant_tbl[])();

/* Runs the routine for the variant (container, container without its top, top
   in the air). All but the top also join the solid test and add a hit sphere
   0x2D above the position. */
void Small_obj19_play(SMALL_OBJ19_WORK *obj) {
    ActorVector pos;

    Small_obj19_variant_tbl[obj->variant]();
    if (obj->variant != 2) {
        Obj_solid_add((void *)obj, 7, 0, 0);
        pos = *(ActorVector *)&obj->x;
        pos.y -= 0x2D;
        Hit_sphere_add(&pos, 0x28, 0, 0x8000, obj->id, &obj->hit_word, 0x04000000, 0, 0x80);
        obj->hit_word = 0;
    }
}

u8 *Effect_alloc(void);
void Small_obj_free(void *);

/* Destroyed: leaves effect 0x80 variant 0x41 0x28 above and frees itself. */
void Small_obj19_break(SMALL_OBJ_WORK *obj) {
    EFFECT_WORK *effect = Effect_alloc();

    if (effect != NULL) {
        effect->flags = 5;
        effect->kind = 0x80;
        effect->variant = 0x41;
        M2C_FIELD(effect, ActorVector *, 0x38) = *(ActorVector *)&obj->x;
        M2C_FIELD(effect, u16 *, 0x3A) = (u16)obj->y - 0x28;
        Small_obj_free(obj);
    }
}

/* Runs the routine for the action byte. */
void Small_obj19_v0_run(SMALL_OBJ19_WORK *obj) {
    Small_obj19_act_tbl[obj->act](obj);
}

M2C_UNK Sound_call2(M2C_UNK, void *);
void Small_obj19_top_spawn(SMALL_OBJ_WORK *arg0);
s32 Small_obj19_contents_check(SMALL_OBJ19_WORK *);
extern s32 Player_examine_obj;

/* Waiting container. Examined: goes to action 1. Hit with bit 0x20000000:
   rocks (action 2) if it has contents, else its top flies off with sound
   0x13D. A hit with bit 31 of the hit words moves it to mode 2, destroyed. */
void Small_obj19_act_wait(SMALL_OBJ19_WORK *obj) {
    s32 hits;

    if (Player_examine_obj == obj) {
        obj->act = 1;
        obj->step = 0;
        return;
    }
    hits = obj->hit_word;
    if (hits & 0x20000000) {
        if (Small_obj19_contents_check(obj) & 0xFF) {
            obj->act = 2;
            return;
        }
        Small_obj19_top_spawn(obj);
        Sound_call2(0x13D, &obj->x);
        return;
    }
    if (hits < 0) {
        obj->act = 0;
        obj->mode++;
    }
}

typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 routine, step;
    u8 padA[2];
    s32 xC;
    u8 pad10[0x448 - 0x10];
    u8 x448;
} EventPlayer_801092F8;

/* Examine the container: takes hold of the player, then shows the message for
   its contents (byte 0xD 0: message number in byte 0xE; 1: none; top bit:
   zenny; else item byte 0xE; nothing left: the empty message) and releases the
   player. Only zenny and items are marked taken, by flag 0x400 plus byte 0xC. */
void Small_obj19_act_examine(SMALL_OBJ19_WORK *obj) {
    u8 *player = (u8 *)&Player_work;
    u32 zenny;

    switch (obj->step) {
    case 0:
        if (Pl_control_take_try(player)) {
            ((EventPlayer_801092F8 *)&Player_work)->routine = 3;
            ((EventPlayer_801092F8 *)&Player_work)->step = 0;
            ((EventPlayer_801092F8 *)&Player_work)->x448 = 0x30;
            ((EventPlayer_801092F8 *)&Player_work)->xC = 0;
            obj->step++;
        }
        break;
    case 1:
        if ((u8)Small_obj19_contents_check(obj)) {
            if (obj->contents == 0) {
                Talk_start(&obj->x, 2, 0, obj->contents_no);
            } else if (obj->contents != 1) {
                if (obj->contents & 0x80) {
                    zenny = (((obj->contents & 0x7F) << 8) | (u8)obj->contents_no) * 10;
                    Text_found_start(0, 1, zenny / 10, 0);
                    Sce_flag_on(obj->taken_flag_no + 0x400);
                } else if (obj->contents_no != -1) {
                    Text_found_start(0, 0, (u8)obj->contents_no, 0);
                    Sce_flag_on(obj->taken_flag_no + 0x400);
                } else {
                    Text_found_start(0, 2, 0, 0);
                }
            }
        } else {
            Text_found_start(0, 2, 0, 0);
        }
        obj->step++;
        break;
    case 2:
        if (!(*(u32 *)Moji_flag & 0x8000000)) {
            Pl_control_return(player);
            Player_examine_obj = 0;
            player[0] |= 2;
            obj->act = 0;
            obj->step = 0;
        }
        break;
    }
}

extern s16 Small_obj19_tilt_tbl[];
void func_8007BE08(s32, void *);

/* Rocks the container after a hit: sound 0x13C (not when byte 0xD is 1),
   sixteen frames of tilt from a table with a turn of 0x40 a frame, then for
   byte 0xD 1 the message in byte 0xE, and back to waiting once it closes. */
void Small_obj19_act_rock(FallingPart *obj) {

    switch (obj->xA) {
    case 0:
        if (M2C_FIELD(obj, s8 *, 0xD) != 1) {
            Sound_call2(0x13C, (u8 *)obj + 0x38);
        }
        M2C_FIELD(obj, u8 *, 0xF) = (obj->count + 0x10) & 0x3F;
        obj->xA++;
        /* fall through */
    case 1:
        obj->xA++;
        /* fall through */
    case 2:
        if (M2C_FIELD(obj, s8 *, 0xF) != obj->count) {
            obj->matrix[0] = 0x1000;
            obj->matrix[1] = 0;
            obj->matrix[2] = 0x1000;
            obj->matrix[3] = 0;
            obj->matrix[4] = 0x1000;
            obj->matrix[5] = 0;
            obj->matrix[6] = 0;
            obj->matrix[7] = 0;
            func_8007BE08((s16)((u16 *)Small_obj19_tilt_tbl)[obj->count & 7] >> 2, obj->matrix);
            RotMatrixY(obj->count << 6, obj->matrix);
            obj->count = (obj->count + 1) & 0x3F;
        } else if (obj->xA == 2) {
            obj->xA++;
        }
        break;
    case 3:
        if (M2C_FIELD(obj, s8 *, 0xD) == 1 && M2C_FIELD(obj, s8 *, 0xE) != -1) {
            Talk_start((u8 *)obj + 0x38, 2, 0, M2C_FIELD(obj, s8 *, 0xE));
        }
        obj->xA++;
        break;
    case 4:
        if (!(*(s32 *)Moji_flag & 0x08000000)) {
            obj->step = 0;
            obj->xA = 0;
            M2C_FIELD(obj, s32 *, 0x48) = 0;
        }
        break;
    }
}

u8 *Small_obj_alloc(void);

/* The top flies off: makes a second object (variant 2) 0x50 above that points
   back to this one, changes this one to variant 1 and loads both models. */
void Small_obj19_top_spawn(SMALL_OBJ_WORK *obj) {
    SMALL_OBJ_WORK *self = obj;
    SMALL_OBJ_WORK *top = Small_obj_alloc();

    if (top != NULL) {
        top->flags = self->flags;
        top->variant = 2;
        top->kind = self->kind;
        *(ActorVector *)&top->x = *(ActorVector *)&self->x;
        top->y = (u16)self->y - 0x50;
        top->act = 0;
        top->xB = 0;
        M2C_FIELD(top, u8 **, 0x44) = self;
        Obj_model_set((s32)top, (s32)(&top->variant));
        self->variant = 1;
        Obj_model_set((s32)self, (s32)(&self->variant));
        self->rotation[0] = 0x1000;
        self->rotation[1] = 0;
        self->rotation[2] = 0x1000;
        self->rotation[3] = 0;
        self->rotation[4] = 0x1000;
        M2C_FIELD(self, s32 *, 0x2C) = 0;
        M2C_FIELD(self, s32 *, 0x30) = 0;
        M2C_FIELD(self, s32 *, 0x34) = 0;
        RotMatrixY(((signed char *)self)[0xF] << 6, self->rotation);
        self->act = 0;
    }
}

void RotMatrixY(s32, void *);

typedef struct { u8 pad0[0xB]; u8 facing; u8 padC[0xC]; s32 m[5]; s32 t[3]; } Actor_8010A748;

/* Variant 1, the container without its top: rebuilds its matrix from byte
   0xB, a tilt from a table and a turn of 0x40 for each count. The flying top
   advances the count. */
void Small_obj19_open_move(void *obj) {
    Actor_8010A748 *self = obj;
    extern s16 Small_obj19_tilt_tbl[];

    self->m[0] = 0x1000;
    self->m[1] = 0;
    self->m[2] = 0x1000;
    self->m[3] = 0;
    self->m[4] = 0x1000;
    self->t[0] = 0;
    self->t[1] = 0;
    self->t[2] = 0;
    ((void (*)(s32, void *))func_8007BE08)(Small_obj19_tilt_tbl[self->facing & 7] >> 2, self->m);
    ((void (*)(s32, void *))RotMatrixY)(self->facing << 6, self->m);
}

extern s16 Small_obj19_tilt_tbl[];
void Small_obj_free(void *);
void func_8007BAC8(s32, void *);
void func_8007BE08(s32, void *);
void RotMatrixY(s32, void *);
void Small_obj19_actor_spawn(SMALL_OBJ_WORK *);

/* The top in the air: rises, falls back and, at 0x50 above the container,
   turns the container back into variant 0 and frees itself. A container with
   byte 0xD 1 and byte 0xE 0x10 also throws out three actors at the start. */
void Small_obj19_top_move(FallingPart *top) {
    FallingPart *box = top->owner;
    s16 landing_y;

    switch (top->step) {
    case 0:
        top->fallSpeed = 0x200000;
        top->step = 1;
        top->height.fixed = top->y << 16;
        /* fallthrough */
    case 1:
        if ((box->xC & 0xFFFF00) == 0x100100) {
            Small_obj19_actor_spawn(box);
        }
        top->step++;
        /* fallthrough */
    case 2:
        landing_y = box->y - 0x50;
        top->height.fixed -= top->fallSpeed;
        top->fallSpeed -= 0x40000;
        top->y = top->height.part.high;
        if (landing_y < top->y) {
            box->x3 = 0;
            box->routine = 1;
            box->step = 0;
            box->height.fixed = 0;
            box->fallSpeed = 0;
            Obj_model_set(box, &box->x3);
            box->matrix[0] = 0x1000;
            box->matrix[1] = 0;
            box->matrix[2] = 0x1000;
            box->matrix[3] = 0;
            box->matrix[4] = 0x1000;
            box->matrix[5] = 0;
            box->matrix[6] = 0;
            box->matrix[7] = 0;
            func_8007BAC8(0, box->matrix);
            RotMatrixY(box->count << 6, box->matrix);
            func_8007BE08(0, box->matrix);
            Small_obj_free(top);
        } else {
            top->matrix[0] = 0x1000;
            top->matrix[1] = 0;
            top->matrix[2] = 0x1000;
            top->matrix[3] = 0;
            top->matrix[4] = 0x1000;
            top->matrix[5] = 0;
            top->matrix[6] = 0;
            top->matrix[7] = 0;
            func_8007BE08(Small_obj19_tilt_tbl[box->count & 7], top->matrix);
            RotMatrixY(((s8 *)top)[0xF] << 6, top->matrix);
            box->count++;
        }
        break;
    }
}

/* Says whether the container has something to give: not for byte 0xD 1 with
   byte 0xE 0x10, not while the story flag at 0x44 is clear, not once flag
   0x400 plus byte 0xC is set, and not when byte 0xE is -1. */
s32 Small_obj19_contents_check(SMALL_OBJ19_WORK *obj) {
    u32 contents_key = *(u32 *)&obj->taken_flag_no & 0xFFFF00;
    s32 need_flag = M2C_FIELD(obj, s32 *, 0x44);

    if (contents_key == 0x100100) {
        goto none;
    }
    if (need_flag != 0) {
        if (Sce_flag_test(need_flag) == 0) {
            goto none;
        }
    }
    if (Sce_flag_test(((signed char *)obj)[0xC] + 0x400) != 0) {
        goto none;
    }
    if (((signed char *)obj)[0xE] != -1) {
        return 1;
    }
none:
    return 0;
}

/* Makes three actors of kind 0x10 (routine 1) at this object's position,
   facing 0x600 apart. */
void Small_obj19_actor_spawn(SMALL_OBJ_WORK *obj) {
    SMALL_OBJ_WORK *bytes = (u8 *)obj;
    OBJ_WORK *piece;
    u8 i;

    for (i = 0; i < 3; i++) {
        piece = Actor_alloc();
        if (piece != NULL) {
            piece->flags = 1;
            piece->kind = 0x10;
            piece->x4 = 1;
            *(ActorVector *)&piece->x = *(ActorVector *)&bytes->x;
            piece->heading = i * 0x600;
            piece->x_fixed = piece->x << 16;
            piece->y_fixed = piece->y << 16;
            piece->z_fixed = piece->z << 16;
        }
    }
}

/* Runs the routine, then sends a copy of the vector at prevFixed.y (minus 45) to the effect helper. */
extern s32 (*Small_obj1C_mode_tbl[])();
void Hit_sphere_add(void *, s32, s32, s32, s32, void *, s32, s32, s32);

/* A second kind of container: joins the solid test, runs the mode and adds a
   hit sphere of radius 0x32 0x2D above its position. */
void Small_obj1C_main(UpdateActor *obj) {
    ActorVector center;

    Obj_solid_add(obj, 7, 0, 0);
    Small_obj1C_mode_tbl[obj->routine](obj);
    center = *(ActorVector *)&obj->prevFixed.y;
    center.y -= 0x2D;
    Hit_sphere_add(&center, 0x32, 0, 0x8000, obj->x1, obj->pad48, 0x04000000, 0, 0x80);
    *(s32 *)obj->pad48 = 0;
}

extern u8 Small_obj1C_examine_box[];
/* Keeps the placement's word at 0x3E at 0x44 as a story flag that the
   contents need, loads the model, turns it in quarter turns by byte 0xF and
   sets at 0x10 the box that Pl_examine_check tests. */
void Small_obj1C_init(SMALL_OBJ1C_WORK *obj) {
    s32 unused[4];
    u8 flags = obj->flags;
    s32 need_flag = obj->param;

    obj->param = 0;
    obj->flags = flags | 6;
    obj->need_flag = need_flag;
    Obj_model_set((s32) obj, (s32) (&obj->variant));
    obj->rotation[0] = 0x1000;
    obj->rotation[1] = 0;
    obj->rotation[2] = 0x1000;
    obj->rotation[3] = 0;
    obj->rotation[4] = 0x1000;
    M2C_FIELD(obj, s32 *, 0x2C) = 0;
    M2C_FIELD(obj, s32 *, 0x30) = 0;
    M2C_FIELD(obj, s32 *, 0x34) = 0;
    RotMatrixY(obj->quarter_turns << 10, obj->rotation);
    obj->color = 0x808080;
    obj->examine_box = Small_obj1C_examine_box;
    obj->hit_word = 0;
    M2C_FIELD(obj, s32 *, 0x4C) = 0;
    obj->mode++;
}

/* Examined: moves to mode 2. A hit with bit 31 of the hit words moves it to
   mode 3, destroyed. */
void Small_obj1C_play(SMALL_OBJ1C_WORK *obj) {
    if (Player_examine_obj == obj) {
        obj->mode++;
    }
    if (obj->hit_word < 0) {
        obj->mode = 3U;
    }
}

s32 Pl_control_take_try(void *);
void Pl_control_return(void *);
void Text_found_start(s32, s32, s32, s32);
void Sce_flag_on(s32);
s32 Small_obj1C_contents_check(SMALL_OBJ1C_WORK *);

/* Examine: takes hold of the player, shows the message for the contents (or
   that there is none), then releases the player and goes back to mode 1. Only
   zenny and items are marked taken, by flag 0x400 plus byte 0xC. */
void Small_obj1C_examine(TreasureEvent *obj) {
    EventPlayer *player = (EventPlayer *)&Player_work;
    s32 zenny;

    switch (obj->step) {
    case 0:
        if (Pl_control_take_try(player)) {
            player->routine = 3;
            player->step = 0;
            player->x448 = 0x30;
            player->xC = 0;
            obj->step++;
        }
        break;
    case 1:
        if ((u8)Small_obj1C_contents_check(obj)) {
            if (obj->contents == 0) {
                Talk_start(&obj->pos, 2, 0, obj->amount);
            } else if (obj->contents != 1) {
                if (obj->contents & 0x80) {
                    /* The original scales the amount by ten and straight back. */
                    zenny = (((obj->contents & 0x7F) << 8) | (u8)obj->amount) * 10;
                    Text_found_start(1, 1, zenny / 10, 0);
                    Sce_flag_on(obj->flag + 0x400);
                } else if (obj->amount != -1) {
                    Text_found_start(1, 0, (u8)obj->amount, 0);
                    Sce_flag_on(obj->flag + 0x400);
                } else {
                    Text_found_start(1, 2, 0, 0);
                }
            }
        } else {
            Text_found_start(1, 2, 0, 0);
        }
        obj->step++;
        break;
    case 2:
        if (!(*(u32 *)Moji_flag & 0x8000000)) {
            Pl_control_return(player);
            player->x184 = 0;
            player->flags |= 2;
            obj->routine = 1;
            obj->step = 0;
        }
        break;
    }
}

/* Destroyed: leaves effect 0x80 variant 0x41 0x28 above and frees itself. */
void Small_obj1C_break(SMALL_OBJ_WORK *obj) {
    EFFECT_WORK *effect = Effect_alloc();

    if (effect != NULL) {
        effect->flags = 5;
        effect->kind = 0x80;
        effect->variant = 0x41;
        M2C_FIELD(effect, ActorVector *, 0x38) = *(ActorVector *)&obj->x;
        M2C_FIELD(effect, u16 *, 0x3A) = (u16)obj->y - 0x28;
        Small_obj_free(obj);
    }
}

/* Says whether this container has something to give: the story flag at 0x44,
   if any, is set, flag 0x400 plus byte 0xC is clear and byte 0xE is not -1. */
s32 Small_obj1C_contents_check(SMALL_OBJ1C_WORK *obj) {

    if (obj->need_flag != 0) {
        if (Sce_flag_test(obj->need_flag) == 0) {
            goto none;
        }
    }
    if (Sce_flag_test(((signed char *)obj)[0xC] + 0x400) != 0) {
        goto none;
    }
    if (((signed char *)obj)[0xE] != -1) {
        return 1;
    }
none:
    return 0;
}

void *Obj_work_get(s8);
extern s8 Game_stage_no;
extern s32 (*Effect15_variant_tbl[])();

/* Effect kind 0x15: a trail of sprites that follows the object named by byte 0xC. Byte 3 picks
 * one of three forms. In stage 0xD it does nothing while that object's byte 0xC is 0. */
void Effect15_main(EFFECT15_WORK *effect) {
    void *owner;

    owner = Obj_work_get(effect->owner_id);
    if ((Game_stage_no != 0xD) || (M2C_FIELD(owner, s8 *, 0xC) != 0)) {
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

s32 rcos(s32);
s32 rsin(s32);
typedef struct { u8 flags; s8 frame; } TrailSlot80115570;
void Effect15_rear_sprites_queue(EFFECT15_WORK *, s32, s8);
extern s32 Effect15_rear_distance_tbl[];
extern s32 Effect15_rear_height_tbl[];

/* Play of the form byte 3 = 0: sits behind the owner by a distance picked by byte 0xD and ages six
 * sprites (frames 0 to 0x18), starting one more every 4 frames. Byte 0xD = 0 ends it when the owner
 * is no longer live; 1 ends it when the owner's forward speed (0x44) is 0; other values never end it here. */
void Effect15_rear_play(EFFECT15_WORK *effect) {
    TrailSlot80115570 *slots = (TrailSlot80115570 *)(&effect->state.sprite_slots[0]);
    TrailSlot80115570 *slot;
    u8 *owner = Obj_work_get(effect->owner_id);
    s32 speed;
    u32 i;
    s32 mode;
    s32 state;

    mode = effect->size_row;
    if (mode == 0) {
        state = owner[0] & 1;
    } else if (mode == 1) {
        state = *(s16 *)(owner + 0x44);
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
    M2C_FIELD(effect, u16 *, 0x1C) = *(u16 *)(owner + 0x14);
    M2C_FIELD(effect, u16 *, 0x1E) = *(u16 *)(owner + 0x16);
    M2C_FIELD(effect, u16 *, 0x20) = *(u16 *)(owner + 0x18);
    speed = Effect15_rear_distance_tbl[effect->size_row];
    M2C_FIELD(effect, u16 *, 0x1C) += (u32)(rsin((*(s16 *)(owner + 0x56) + 0x800) & 0xFFF) * speed) >> 12;
    M2C_FIELD(effect, u16 *, 0x20) += (u32)(rcos((*(s16 *)(owner + 0x56) + 0x800) & 0xFFF) * speed) >> 12;
    M2C_FIELD(effect, u16 *, 0x1E) -= Effect15_rear_height_tbl[effect->size_row];
    for (i = 0; i < 6; i++) {
            slot = &slots[i];
        if (slot->flags & 1) {
            Effect15_rear_sprites_queue(effect, (*(u16 *)(owner + 0x56) + 0x800) & 0xFFF, slot->frame);
            if (++slot->frame >= 0x19) {
                slot->frame = 0;
            }
        } else if (i < (effect->age >> 2)) {
            slot->flags |= 1;
        }
    }
}

/* Frees the effect record. The argument is passed through to Effect_free untouched. */
void Effect00_free(void) {
    Effect_free();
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
    pos.x = M2C_FIELD(effect, u16 *, 0x1C) + ((rsin(angle) * radius) >> 12);
    pos.z = M2C_FIELD(effect, u16 *, 0x20) + ((rcos(angle) * radius) >> 12);
    if (step < 0x11) {
        pos.y = M2C_FIELD(effect, u16 *, 0x1E) - ((rsin(lift) * 0x28) >> 12);
    } else {
        pos.y = M2C_FIELD(effect, u16 *, 0x1E);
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
    pos.x = M2C_FIELD(effect, u16 *, 0x1C) + ((rsin(angle) * radius) >> 12);
    pos.z = M2C_FIELD(effect, u16 *, 0x20) + ((rcos(angle) * radius) >> 12);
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
    u8 *owner;
    u32 i;
    s8 age;

    owner = Obj_work_get(effect->owner_id);
    if (!(owner[0] & 1)) {
        effect->mode++;
        return;
    }
    age = effect->age;
    if (age < 0x40) {
        effect->age = age + 1;
    }
    M2C_FIELD(effect, u16 *, 0x1C) = *(u16 *)(owner + 0x14);
    M2C_FIELD(effect, u16 *, 0x1E) = *(u16 *)(owner + 0x16);
    M2C_FIELD(effect, u16 *, 0x20) = *(u16 *)(owner + 0x18);
    M2C_FIELD(effect, u16 *, 0x1C) += (rsin(*(u16 *)(owner + 0x56) & 0xFFF) * 500) >> 12;
    M2C_FIELD(effect, u16 *, 0x20) += (rcos(*(u16 *)(owner + 0x56) & 0xFFF) * 500) >> 12;
    M2C_FIELD(effect, u16 *, 0x1E) -= 0x60;
    for (i = 0; i < 6; i++) {
        if (piece[i].flags & 1) {
            Effect15_front_sprites_queue(effect, *(u16 *)(owner + 0x56) & 0xFFF, piece[i].frame);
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

    pos.x = *(u16 *)(effect + 0x1C) + (((rsin(heading) * 15) << 1) * frame >> 12);
    pos.z = *(u16 *)(effect + 0x20) + (((rcos(heading) * 15) << 1) * frame >> 12);
    pos.y = *(u16 *)(effect + 0x1E) + frame * 4;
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
    pos.x = *(u16 *)(effect + 0x1C) + (((rsin(heading) * 15) << 1) * frame >> 12);
    pos.z = *(u16 *)(effect + 0x20) + (((rcos(heading) * 15) << 1) * frame >> 12);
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
    u8 *owner = Obj_work_get(effect->owner_id);
    u32 i;

    if (*(s16 *)(owner + 0x44) == 0) {
        effect->mode++;
        return;
    }
    if (effect->age < 0x40) {
        effect->age++;
    }
    M2C_FIELD(effect, u16 *, 0x1C) = *(u16 *)(owner + 0x14);
    M2C_FIELD(effect, u16 *, 0x1E) = *(u16 *)(owner + 0x16);
    M2C_FIELD(effect, u16 *, 0x20) = *(u16 *)(owner + 0x18);
    M2C_FIELD(effect, u16 *, 0x1C) += (rsin(*(u16 *)(owner + 0x56) & 0xFFF) * 0x140) >> 12;
    M2C_FIELD(effect, u16 *, 0x20) += (rcos(*(u16 *)(owner + 0x56) & 0xFFF) * 0x140) >> 12;
    M2C_FIELD(effect, u16 *, 0x1E) -= 0x10;
    for (i = 0; i < 4; i++) {
        if (slot[i].flags & 1) {
            Effect15_front_small_sprite_queue(effect, *(u16 *)(owner + 0x56) & 0xFFF, slot[i].frame);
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
    end[0] = *(u16 *)(effect + 0x1C) + ((reach * frame) >> 12);
    reach = rcos((s16)angle) * 30;
    end[2] = *(u16 *)(effect + 0x20) + ((reach * frame) >> 12);
    end[1] = *(u16 *)(effect + 0x1E) + frame * 4;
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

