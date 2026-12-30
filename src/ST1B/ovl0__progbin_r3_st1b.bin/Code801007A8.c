#include "common.h"
#include "memory_map.h"
#include "rock_neo/actor_kinds.h"
#include "rock_neo/big_actor_kinds.h"
#include "rock_neo/eve_work_kinds.h"
#include "rock_neo/obj_work.h"
#include "rock_neo/part_kinds.h"
#include "rock_neo/player_work.h"
#include "rock_neo/scene_work.h"
#include "rock_neo/shot_kinds.h"
#include "rock_neo/small_obj_kinds.h"
#include "auto_draft.h"

/* Does nothing. */
void St1B_empty_1(void *arg) {
}

/* Does nothing. */
void St1B_empty_2(void *arg) {
}

/* Runs the routine of the scene's current cue, unless its shot byte is 0xFF (the end of the cue list). */
void Scene_cue_routine_run_unused(void *arg) {
    SCENE_WORK *work = arg;
    if (work->shot != 0xFF) {
        (*(void (**)())(work->cue + 4))();
    }
}

/* Scene 0x54: fades out, sets story flag 0x22D and asks for stage 8 area 1. */
void Scene54_main(SCENE_WORK *scene) {
    extern s16 Screen_fade_state;
    extern s16 Area_change_pos;
    extern s16 Area_change_pos_y;
    extern s16 Area_change_pos_z;
    extern s16 Area_change_heading;
    extern s8 Area_change_state;
    extern s8 Area_change_pos_from_list;
    extern s8 Area_change_stage_no;
    extern s8 Area_change_area_no;
    extern u8 Area_change_fade_in;
    extern u8 Area_change_fade_out;
    s32 Sce_flag_on(s32);
    s32 Screen_fade_start(s32);

    switch (scene->step) {
    case 0:
        Screen_fade_start(0xA);
        scene->step++;
        break;
    case 1:
        if (Screen_fade_state == 0) {
            Sce_flag_on(0x22D);
            scene->step++;
        }
        break;
    case 2:
        Area_change_state = 2;
        Area_change_stage_no = 8;
        Area_change_area_no = 1;
        Area_change_pos = -0x100;
        Area_change_pos_y = -1;
        Area_change_pos_z = 0x80;
        Area_change_heading = 0;
        Area_change_pos_from_list = 0;
        Area_change_fade_out = 0xFF;
        Area_change_fade_in = 2;
        scene->active = 0;
        break;
    }
}

/* Scene step 0: once the player can be taken over, fixes them where they stand with a new heading and
   sets up the scripted camera. */
void Scene56_start(SCENE_WORK *scene) {
    extern struct PL_WORK2 Player_work;
    extern s8 Player_mode;
    extern s8 Player_action;
    extern u16 Player_pos_y;
    extern u16 Player_pos_z;
    extern u8 Player_status_flag;
    extern s32 Player_place_x_fixed;
    extern s32 Player_place_y_fixed;
    extern s32 Player_place_z_fixed;
    extern u16 Player_place_x;
    extern u16 Player_place_y;
    extern u16 Player_place_z;
    extern s16 Player_place_rot_x;
    extern s16 Player_place_heading;
    extern s16 Player_place_rot_z;
    extern s32 Sce_camera_target_x;
    extern s32 Sce_camera_target_y;
    extern s32 Sce_camera_target_z;
    extern s32 Sce_camera_heading;
    extern s32 Sce_camera_pitch;
    extern s32 Sce_camera_distance;
    extern s32 Player_pos;
    s32 Pl_control_take_try();
    void Sce_camera_start(s32, s32, s32);

    if (Pl_control_take_try(&Player_work) != 0) {
        Player_mode = 3;
        Player_action = 1;
        Player_place_heading = 0xB2C;
        Player_place_rot_x = 0;
        Player_place_rot_z = 0;
        Player_status_flag |= 0x10;
        Player_place_x = *(u16 *)&Player_pos;
        Player_place_y = Player_pos_y;
        Player_place_z = Player_pos_z;
        Player_place_x_fixed = Player_place_x << 16;
        Player_place_y_fixed = Player_place_y << 16;
        Player_place_z_fixed = Player_place_z << 16;
        Sce_camera_start(0, 0, 0);
        Sce_camera_target_x = 0xFFEE0000;
        Sce_camera_target_y = 0xFF690000;
        Sce_camera_target_z = 0xFFCC0000;
        Sce_camera_heading = 0x10000000;
        Sce_camera_pitch = 0;
        Sce_camera_distance = 0;
        scene->substep = 0;
        scene->cue_step = 0;
        scene->x7 = 0;
        scene->step++;
    }
}

struct PL_WORK2;
extern struct PL_WORK2 Player_work;
extern u8 Moji_flag[8];
s32 MojiTaskExec2(s32, s32);

typedef struct {
    u8 pad0[0x10];
    s32 x10;
    s32 x14;
    s32 x18;
    u8 pad1C[0x40 - 0x1C];
    s32 x40;
} Camera_801004B4;

typedef struct {
    u8 pad0[8];
    s16 x8;
    s16 xA;
    s16 xC;
    u8 padE[0x12 - 0xE];
    s16 x12;
    s8 step;
    u8 x15;
    u8 x16;
    u8 x17;
    u8 x18;
    u8 x19;
} Fade_801004B4;

/* Scene step 1: message 0xA, an 8-frame camera move, message 0xB, a change to area 7 of stage 0x1B
   through the area-change request (state 1: this scene adds the last step), then message 0x2D. */
void Scene56_play(SCENE_WORK *scene) {
    extern s16 Screen_fade_state;
    extern u8 Camera_mode;
    extern Camera_801004B4 Sce_camera_work;
    extern u8 Area_change_work[];
    void Camera_reset();
    Camera_801004B4 *camera = &Sce_camera_work;
    Fade_801004B4 *fade = (Fade_801004B4 *)Area_change_work;
    u8 *player = (u8 *)&Player_work;
    s8 step;

    switch (scene->substep) {
    case 0:
        if (Screen_fade_state == 0) {
            MojiTaskExec2(0, 0xA);
            scene->substep++;
        }
        break;
    case 1:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            ((PLAYER_WORK *)player)->mode = 3;
            ((PLAYER_WORK *)player)->act = 1;
            ((PLAYER_WORK *)player)->script_anim = 0x30;
            player[0x168] = 0xC;
            player[0x169] = 0xC;
            ((PLAYER_WORK *)player)->control |= 0x10;
            scene->cue_time = 8;
            scene->substep++;
        }
        break;
    case 2:
        camera->x40 += (s32)0xFF658000;
        camera->x10 += (s32)0xFFE74000;
        camera->x14 += 0x52000;
        camera->x18 += (s32)0xFFF7A000;
        if (--scene->cue_time == 0) {
            camera->x10 = 0xFF280000;
            camera->x14 = 0xFF920000;
            camera->x18 = 0xFF890000;
            camera->x40 = 0x0B2C0000;
            MojiTaskExec2(0, 0xB);
            scene->substep++;
        }
        break;
    case 3:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            fade->step = 1;
            fade->x16 = 0x1B;
            fade->x17 = 7;
            fade->x8 = 0xC1;
            fade->xA = -1;
            fade->xC = -0x101;
            fade->x12 = 0;
            fade->x15 = 0;
            fade->x19 = 9;
            fade->x18 = 1;
            scene->substep++;
        }
        break;
    case 4:
        step = fade->step;
        if (step == 2) {
            fade->step = step + 1;
            Camera_mode = 1;
            Camera_reset();
            scene->substep++;
        }
        break;
    case 5:
        if (fade->step == 0) {
            MojiTaskExec2(0, 0x2D);
            ((PLAYER_WORK *)player)->script_anim = 0;
            player[0x168] = 0;
            player[0x169] = 0;
            scene->substep++;
        }
        break;
    case 6:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            scene->substep++;
        }
        break;
    case 7:
        scene->substep = 0;
        scene->step++;
        break;
    }
}
/* Scene step 2: frees the player, stops the XA sound and ends the scene. */
void Scene56_end(u8 *scene_active) {
    extern struct PL_WORK2 Player_work;
    void Pl_control_return();
    void Cd_xa_control();

    ((void (*)(void *))Pl_control_return)(&Player_work);
    Cd_xa_control(0, 1, 0);
    *scene_active = 0;
}

/* Scene 0x56: runs the routine for the scene's step (byte 4): 0 plays the event, 1 leaves for
 * stage 3, 2 puts things in their final places after a skip. */
void Scene56_main(void *record) {
    extern void (*Scene56_step_tbl[])();
    SCENE_WORK *scene = record;
    Scene56_step_tbl[scene->step]();
}

#include "stage_actor_update.h"
#include "stage_talk_update.h"
#include "stage_flyer_update.h"
#include "stage_spawn_actor.h"
#include "stage_npc.h"
#include "stage_npc_actor.h"
#include "stage_flying_actor.h"
#include "stage_anim_actor.h"
#include "stage_spinning_actor.h"
#include "stage_script_state.h"
#include "stage_face_cue.h"
#include "stage_path_actor.h"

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
extern SCE_TBL Stage_area0_phase4_actor_tbl;
extern SCE_TBL St1B_area0_phase7_actor_tbl;
extern SCE_TBL Stage_area1_phase7_actor_tbl;
extern SCE_TBL Stage_area2_phase7_actor_tbl;
extern SCE_TBL Stage_area7_actor_tbl;
extern SCE_TBL Stage_area0_phase8_actor_tbl;
extern SCE_TBL Stage_area1_phase8_actor_tbl;
extern SCE_TBL Stage_area2_phase8_actor_tbl;
extern SCE_TBL Stage_area0_phase9_actor_tbl;
extern SCE_TBL Stage_area1_phase9_actor_tbl;
extern SCE_TBL Stage_area2_phase9_actor_tbl;
extern SCE_TBL Stage_area0_phase10_actor_tbl;
extern SCE_TBL Stage_area1_phase10_actor_tbl;
extern SCE_TBL Stage_area2_phase10_actor_tbl;

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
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
extern void (*Big_actor06_r1_act_wait_step_tbl[])(u8 *);
extern void (*Big_actor06_r1_act_talk_step_tbl[])(u8 *);
extern void (*Shot11_variant_tbl[])(u8 *);
extern void (*Small_obj0B_mode_tbl[])(u8 *);
extern void (*Eve_work11_mode_tbl[])(u8 *);
extern void (*Eve_work14_mode_tbl[])(u8 *);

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

extern u8 Player_weapon_mode;
extern u8 Player_weapon_on;
extern u8 Game_exit_stage_no, Game_exit_area_no;
extern u8 Game_lift_route;
s32 Bg_init();
s32 Obj_list_create();
s32 Area_look_load();
s32 Area_map_set();
extern s8 Game_area_no;
extern s8 Game_story_phase;
extern s8 Area_change_pos_from_list;
void St1B_area_enter_reset(void);

typedef struct { u8 x, y, w, h; u32 *data; } TexRect_80100818;
typedef struct {
    u8 x, y, right, bottom;
    s16 w, h;
    void *data;
    u32 buffer;
    void *table;
} TexSlot_80100818;
typedef struct { u8 b[0x28]; } Panel_80100818;
typedef struct { u8 b[8]; } Part_80100818;

/* Sets up the entered area: background, map rectangle (scratchpad 0x1F800040), exit list, object
   list and block looks. Outside story phase 0xB it also sets player byte 0x44E in areas 0 to 2. */
void Stage_area_enter(void) {
    extern u8 Game_exit_item_on;
    extern s32 Stage_area_bg_tbl[];
    extern void *Stage_obj_list_tbl[];
    extern void *Stage_area_exit_tbl[];
    extern Panel_80100818 Stage_area_light_tbl[];
    extern Part_80100818 Stage_block_look_tbl[];
    extern s32 Stage_area_block_look_index_tbl[];
    extern TexRect_80100818 Map_area_grids[];
    s8 *room = &Game_area_no;
    s32 i;
    TexSlot_80100818 *slot = (TexSlot_80100818 *)0x1F800040;
    PLAYER_WORK *player;
    u8 width, height, x, y;
    void *data;
    u32 buffer = MEM_STAGE_IDX;

    ((void (*)(s32))Bg_init)(Stage_area_bg_tbl[*room]);
    i = *room;
    width = Map_area_grids[i].w;
    slot->w = width;
    height = Map_area_grids[i].h;
    slot->h = height;
    x = Map_area_grids[i].x;
    slot->x = x;
    y = Map_area_grids[i].y;
    slot->right = width + x;
    slot->y = y;
    slot->bottom = height + y;
    data = Map_area_grids[i].data;
    slot->buffer = buffer;
    slot->data = data;
    player = (u8 *)&Player_work;
    if (Game_story_phase != 0xB) {
        switch (i) {
        case 1:
            Game_exit_stage_no = 0x1B;
            Game_exit_area_no = 1;
            Game_lift_route = 0;
        case 0:
        case 2:
            player->weapon_mode = 1;
            break;
        default:
            player->weapon_mode = 0;
            break;
        }
    } else {
        Game_exit_item_on = 0;
        Game_lift_route = 0;
        Player_weapon_mode = 0;
        Player_weapon_on = 0;
    }
    room = &Game_area_no;
    *(void **)0x1F800050 = Stage_area_exit_tbl[*room];
    ((void (*)(void *, s32))Obj_list_create)(Stage_obj_list_tbl[*room], Area_change_pos_from_list);
    ((void (*)(void *, void *))Area_look_load)(&Stage_block_look_tbl[Stage_area_block_look_index_tbl[*room]], &Stage_area_light_tbl[*room]);
    ((void (*)(s32))Area_map_set)(0);
    St1B_area_enter_reset();
}

void Sce_actor_tbl_clear(void);
void Sce_exit_lock_set_list(void *, void *);
extern u8 Stage_exit_lock_common_tbl[];
extern u8 Stage_exit_lock_phase_tbl[];
extern s8 Game_story_phase;
extern u8 Sce_area_step;
/* Empties the scene actor slots, sets the exit locks from a common list and the list of the
 * story phase, and clears the area routine's step. */
void St1B_area_enter_reset(void) {
    Sce_actor_tbl_clear();
    Sce_exit_lock_set_list(Stage_exit_lock_common_tbl, Stage_exit_lock_phase_tbl + Game_story_phase * 8);
    *(s32 *) &Sce_area_step = 0;
}

extern u8 Sce_area_work[];
extern s32 *Stage_area_phase_tbl[];
extern void (*Stage_area_prep_tbl[])(void *);
extern s32 Sce_flag_on(s32);
extern s8 Game_area_no;

/* Runs each frame outside scenes. Until flag 0x1FF is set it calls the area's first routine (story phase 0xB
 * just sets the flag); once set, the routine for the story phase and area. */
void Stage_event_check(void) {
    s32 *row;

    if (Sce_flag_test(0x1FF) == 0) {
        if (Game_story_phase != 0xB) {
            Stage_area_prep_tbl[Game_area_no](Sce_area_work);
        } else {
            Sce_flag_on(0x1FF);
        }
    }
    if (Sce_flag_test(0x1FF) != 0) {
        row = Stage_area_phase_tbl[Game_story_phase];
        ((void (*)(void *)) row[Game_area_no])(Sce_area_work);
    }
}

/* Area routine: spawns its actor table once. */
void St1B_area0_phase4_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_spawn_table(&Stage_area0_phase4_actor_tbl);
        evp->step++;
    }
}

extern SCE_TBL St1B_area1_phase4_actor_tbl;
s32 Sce_flag_test(s32);
void Screen_fade_start(s32);
void Sce_event_start(s32);

/* Area routine: starts scene 0x48 on the first visit (flag 0x4D); otherwise spawns the area's actors and
   later, once flag 0x4E is set and no message shows, starts scene 0x49. */
void St1B_area1_phase4_run(SCE_AREA_WORK *work) {
    switch (work->step) {
    case 0:
        if (!Sce_flag_test(0x4D)) {
            Sce_flag_on(0x4D);
            Sce_event_start(0x48);
        } else {
            Sce_actor_spawn_table(&St1B_area1_phase4_actor_tbl);
            if (!Sce_flag_test(0x70)) {
                Sce_flag_on(0x70);
                Screen_fade_start(2);
            }
            work->step = 1;
        }
        break;
    case 1:
        if (Sce_flag_test(0x4E) && !(*(s32 *)Moji_flag & 0x08000000)) {
            Sce_flag_on(0x4E);
            Sce_event_start(0x49);
            work->step = 0xFF;
        }
        break;
    }
}

s32 Sce_flag_test(s32);
void Sce_actor_remove(s32);
extern SCE_TBL St1B_area2_phase4_actor_tbl;

/* Area routine: spawns the area's actors once; without story flag 0x6F removes scene actors 0 to 2. */
void St1B_area2_phase4_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        Sce_actor_spawn_table(&St1B_area2_phase4_actor_tbl);
        if (Sce_flag_test(0x6F) == 0) {
            Sce_actor_remove(0);
            Sce_actor_remove(1);
            Sce_actor_remove(2);
        }
        work->step++;
    }
}

/* Does nothing. */
void St1B_area3_phase4_run(EVE_WORK *work) {
}

/* Does nothing. */
void St1B_area4_phase4_run(EVE_WORK *work) {
}

/* Does nothing. */
void St1B_area5_phase4_run(EVE_WORK *work) {
}

s32 Sce_flag_on(s32);
s32 Sce_flag_test(s32);
void Sce_event_start(s32);

/* Area routine: once, starts scene 0x56 if story flag 0x21 is set and 0x33 is not. */
void St1B_area6_phase4_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        if ((Sce_flag_test(0x33) == 0) && (Sce_flag_test(0x21) != 0)) {
            Sce_event_start(0x56);
            Sce_flag_on(0x33);
        }
        work->step = 0xFFU;
    }
}

/* Does nothing. */
void St1B_area7_phase4_run(EVE_WORK *work) {
}

/* Does nothing. */
void St1B_area8_phase4_run(EVE_WORK *work) {
}

/* Area routine: spawns the area's table of actors once. */
void St1B_area0_phase7_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_spawn_table(&St1B_area0_phase7_actor_tbl);
        evp->step = 0xFF;
    }
}

/* Area routine: spawns the area's table of actors once. */
void St1B_area1_phase7_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_spawn_table(&Stage_area1_phase7_actor_tbl);
        evp->step = 0xFF;
    }
}

/* Area routine: spawns the area's table of actors once. */
void St1B_area2_phase7_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_spawn_table(&Stage_area2_phase7_actor_tbl);
        evp->step = 0xFF;
    }
}

/* Does nothing. */
void St1B_area5_phase7_run(EVE_WORK *work) {
}

s32 Sce_flag_on(s32);
s32 Sce_flag_test(s32);
void Sce_event_start(s32);
extern SCE_TBL St1B_area6_phase7_actor_tbl;

/* Area routine: once, starts scene 0x56 if story flag 0x21 is set and 0x33 is not; else spawns the
   area's actors. */
void St1B_area6_phase7_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        if ((Sce_flag_test(0x33) == 0) && (Sce_flag_test(0x21) != 0)) {
            Sce_event_start(0x56);
            Sce_flag_on(0x33);
        } else {
            Sce_actor_spawn_table(&St1B_area6_phase7_actor_tbl);
        }
        work->step = 0xFFU;
    }
}

/* Area routine: spawns the area's table of actors once. */
void St1B_area7_phase7_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_spawn_table(&Stage_area7_actor_tbl);
        evp->step = 0xFF;
    }
}

/* Does nothing. */
void St1B_area8_phase7_run(EVE_WORK *work) {
}

/* Area routine: spawns the area's table of actors once. */
void St1B_area0_phase8_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_spawn_table(&Stage_area0_phase8_actor_tbl);
        evp->step = 0xFF;
    }
}

/* Area routine: spawns the area's table of actors once. */
void St1B_area1_phase8_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_spawn_table(&Stage_area1_phase8_actor_tbl);
        evp->step = 0xFF;
    }
}

/* Area routine: spawns the area's table of actors once. */
void St1B_area2_phase8_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_spawn_table(&Stage_area2_phase8_actor_tbl);
        evp->step = 0xFF;
    }
}

/* Area routine: spawns the area's table of actors once. */
void St1B_area0_phase9_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_spawn_table(&Stage_area0_phase9_actor_tbl);
        evp->step = 0xFF;
    }
}

/* Area routine: spawns the area's table of actors once. */
void St1B_area1_phase9_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_spawn_table(&Stage_area1_phase9_actor_tbl);
        evp->step = 0xFF;
    }
}

/* Area routine: spawns the area's table of actors once. */
void St1B_area2_phase9_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_spawn_table(&Stage_area2_phase9_actor_tbl);
        evp->step = 0xFF;
    }
}

/* Area routine with nothing to do: it only marks its step as finished (0xFF). */
void St1B_area5_phase9_run(AREA_ROUTINE_WORK *work) {
    if (work->step == 0) {
        work->step = 0xFFU;
    }
}

/* Area routine: spawns the area's table of actors once. */
void St1B_area7_phase9_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_spawn_table(&Stage_area7_actor_tbl);
        evp->step = 0xFF;
    }
}

/* Area routine: spawns the area's table of actors once. */
void St1B_area0_phase10_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_spawn_table(&Stage_area0_phase10_actor_tbl);
        evp->step = 0xFF;
    }
}

/* Area routine: spawns the area's table of actors once. */
void St1B_area1_phase10_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_spawn_table(&Stage_area1_phase10_actor_tbl);
        evp->step = 0xFF;
    }
}

/* Area routine: spawns the area's table of actors once. */
void St1B_area2_phase10_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_spawn_table(&Stage_area2_phase10_actor_tbl);
        evp->step = 0xFF;
    }
}

s32 Sce_flag_on(s32);
s32 Sce_flag_test(s32);
void Sce_event_start(s32);
void Sce_actor_spawn_unslotted(void *);
extern s32 Actor62_group_spawn_tbl;

/* First area routine: by story flags 0x235, 0x22D, 0x22C and 0x22E sets four flags, spawns one actor or
   starts scene 0x54. Always sets flag 0x1FF. */
s32 St1B_area0_prep_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        if (Sce_flag_test(0x235) != 0) {
            Sce_flag_on(0x7E2);
            Sce_flag_on(0x7E3);
            Sce_flag_on(0x7E4);
            Sce_flag_on(0x7E8);
        } else if (Sce_flag_test(0x22D) == 0) {
            if ((Sce_flag_test(0x22C) != 0) && (Sce_flag_test(0x22E) == 0)) {
                Sce_actor_spawn_unslotted(&Actor62_group_spawn_tbl);
            }
        } else if ((Sce_flag_test(0x22C) != 0) && (Sce_flag_test(0x22E) == 0)) {
            Sce_event_start(0x54);
            work->step = 0xFFU;
        }
    }
    Sce_flag_on(0x1FF);
    return 0;
}

/* Area routine run while story flag 0x1FF is clear: if flag 0x235 is set, sets flags 0x7E2, 0x7E3,
 * 0x7E4 and 0x7E8; then sets 0x1FF. */
s32 St1B_area1_prep_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        if (Sce_flag_test(0x235)) {
            Sce_flag_on(0x7E2);
            Sce_flag_on(0x7E3);
            Sce_flag_on(0x7E4);
            Sce_flag_on(0x7E8);
        }
    }
    Sce_flag_on(0x1FF);
    return 0;
}

/* Area routine run while story flag 0x1FF is clear: if flag 0x235 is set, sets flags 0x7E2, 0x7E3,
 * 0x7E4 and 0x7E8; then sets 0x1FF. */
s32 St1B_area2_prep_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        if (Sce_flag_test(0x235)) {
            Sce_flag_on(0x7E2);
            Sce_flag_on(0x7E3);
            Sce_flag_on(0x7E4);
            Sce_flag_on(0x7E8);
        }
    }
    Sce_flag_on(0x1FF);
    return 0;
}

extern s32 St1B_area7_flag239_actor;
extern s32 St1B_area7_flag249_actor;
void Actor62_group_spawn(void);

/* First area routine: spawns actors as story flags 0x2A, 0x238, 0x239 and 0x249 allow, then sets flag
   0x1FF. Returns 1 only when its step is already 0xFF. */
s32 St1B_area7_prep_run(SCE_AREA_WORK *work) {
    switch (work->step) {
    case 0:
        if (Sce_flag_test(0x239) != 0) {
            Actor62_group_spawn();
        }
        if (Sce_flag_test(0x2A) != 0 && Sce_flag_test(0x249) == 0) {
            Sce_actor_spawn_unslotted(&St1B_area7_flag249_actor);
            Sce_flag_on(0x249);
            work->step = 0xFF;
        } else if (Sce_flag_test(0x238) != 0 && Sce_flag_test(0x239) == 0) {
            Sce_flag_on(0x239);
            Sce_actor_spawn_unslotted(&St1B_area7_flag239_actor);
        }
        break;
    case 0xFF:
        return 1;
    }
    Sce_flag_on(0x1FF);
    return 0;
}

s32 Sce_flag_off(s32);
s32 Sce_flag_on(s32);
s32 Sce_flag_test(s32);
void Actor62_group_spawn(void);

/* First area routine: clears flag 0x22D in one story state, else with flag 0x239 spawns the level
   actors. Sets flag 0x1FF. */
s32 St1B_area8_prep_run(SCE_AREA_WORK *work) {
    if (work->step == 0) {
        if ((Sce_flag_test(0x2A) != 0) && (Sce_flag_test(0x249) == 0)) {
            Sce_flag_off(0x22D);
        } else if (Sce_flag_test(0x239) != 0) {
            Actor62_group_spawn();
        }
    }
    Sce_flag_on(0x1FF);
    return 0;
}

/* Area routine that only sets story flag 0x1FF, so that the routine of the story phase runs. */
s32 St1B_area3_prep_run(void) {
    Sce_flag_on(0x1FF);
    return 0;
}

#include "stage_st03_prop_entry.h"
s32 Sce_flag_test(s32);
extern s8 Game_area_no;
extern u16 Game_stage_loads;
extern u8 Actor62_group_size_tbl[];
extern u8 Actor62_area8_group_size_tbl[];

/* Raises a two-bit level in flags 0x23A and 0x23B, and sets the count at 0x800C1B72 back to 0, when that
   count passes 10, 20 or 30. Then spawns actors by the level it read before the raise: 1, 2, 4 or 8 of
   them, and in area 8 none to 3. */
void Actor62_group_spawn(void) {
    s32 level;
    u8 *ptr;
    u8 first;
    u8 i;

    level = (Sce_flag_test(0x23B) << 1) | Sce_flag_test(0x23A);
    switch ((u8)level) {
    case 0:
        ptr = (u8 *)&Game_stage_loads;
        if (*(u16 *)ptr >= 0xB) {
            Sce_flag_on(0x23A);
            Sce_flag_off(0x23B);
            *(u16 *)ptr = 0;
        }
        break;
    case 1:
        ptr = (u8 *)&Game_stage_loads;
        if (*(u16 *)ptr >= 0x15) {
            Sce_flag_off(0x23A);
            Sce_flag_on(0x23B);
            *(u16 *)ptr = 0;
        }
        break;
    case 2:
        ptr = (u8 *)&Game_stage_loads;
        if (*(u16 *)ptr >= 0x1F) {
            Sce_flag_on(0x23A);
            Sce_flag_on(0x23B);
            *(u16 *)ptr = 0;
        }
        break;
    }
    if (Game_area_no == 8) {
        ptr = &Actor62_area8_group_size_tbl[(u8)level];
        first = 0xA;
    } else {
        ptr = &Actor62_group_size_tbl[(u8)level];
        first = 2;
    }
    for (i = 0; i < *ptr; i++) {
        Sce_actor_spawn_unslotted((void *)&((St03PropEntry *)&Actor62_group_spawn_tbl)[first + i]);
    }
}

/* Scene cue: at frame 0 sets slot 2 to action 5 and hides slot 5 (no entry of the scene's actor list
   fills that slot); frame 200 advances slot 2's step; frame 351 returns it to action 0 at height 0. */
void Scene48_cue_1_0(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        actor = scene->actors[2];
        actor->act = 5;
        actor->step = 0;
        actor = scene->actors[5];
        actor->flags &= 0xFD;
    }
    if (scene->cue_time == 0xC8) {
        actor = scene->actors[2];
        actor->step++;
    }
    if (scene->cue_time == 0x15F) {
        actor = scene->actors[2];
        actor->act = 0;
        actor->step = 0;
        actor->y_fixed = 0;
    }
}

/* Scene cue: at frame 0 places slot 2 and sets it to action 1. */
void Scene48_cue_2_0(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        actor = (void *)scene->actors[2];
        actor->act = 1;
        actor->x_fixed = 0xF0420000;
        actor->step = 0;
        actor->z_fixed = 0xFF380000;
    }
}

#define actor ((u8 *)arg0)
/* Scene cue: at frame 0 places slot 2 in action 2; later frames switch bytes 0xD and 0xC of slot 3. */
void Scene48_cue_3_0(SCENE_WORK *arg0) {
    OBJ_WORK *other;

    if (((SCENE_WORK *)actor)->cue_time == 0) {
        other = ((SCENE_WORK *)actor)->actors[2];
        other->act = 2;
        other->x_fixed = 0xF0920000;
        other->step = 0;
        other->z_fixed = 0xFD120000;
    }
    if (((SCENE_WORK *)actor)->cue_time == 0x64) {
        other = ((SCENE_WORK *)actor)->actors[3];
        other->xD = 0;
    }
    if (((SCENE_WORK *)actor)->cue_time == 0x19) {
        other = ((SCENE_WORK *)actor)->actors[3];
        other->xC = 1;
    }
    if (((SCENE_WORK *)actor)->cue_time == 0x82) {
        other = ((SCENE_WORK *)actor)->actors[3];
        other->xC = 0;
    }
    if (((SCENE_WORK *)actor)->cue_time == 0x8C) {
        other = ((SCENE_WORK *)actor)->actors[3];
        other->xC = 1;
    }
    if (((SCENE_WORK *)actor)->cue_time == 0x13B) {
        other = ((SCENE_WORK *)actor)->actors[3];
        other->xC = 0;
    }
}
#undef actor

/* Scene cue: at frame 0 places slot 4 and sets its heading and action 0. */
void Scene48_cue_4_0(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        actor = (void *)scene->actors[4];
        actor->heading = 0xA8C;
        actor->x_fixed = 0xEF980000;
        actor->act = 0;
        actor->step = 0;
        actor->z_fixed = 0xFCAE0000;
    }
}

#include "stage_cue_801018e8.h"
/* Scene cue: at frame 120 sets slots 3 and 4 to action 1. */
void Scene48_cue_5_0(Scene_801018E8 *scene) {
    Model_801018E8 *model;

    if (scene->timer == 0x78) {
        model = scene->first;
        model->state = 1;
        model->step = 0;
        model = scene->second;
        model->state = 1;
        model->step = 0;
    }
}

/* Scene cue: at frame 0 places slots 1 and 2, with headings, in actions 0 and 2. */
void Scene48_cue_6_0(SCENE_WORK *scene) {
    OBJ_WORK *first;
    OBJ_WORK *second;

    if (scene->cue_time == 0) {
        first = (void *)scene->actors[1];
        first->x_fixed = 0xF0920000;
        first->z_fixed = 0xFD120000;
        first->act = 0;
        first->step = 0;
        first->heading = 0x320;
        second = (void *)scene->actors[2];
        second->act = 2;
        second->x_fixed = 0xF0600000;
        second->z_fixed = 0xFD440000;
        second->step = 0;
        second->heading = 0x258;
    }
}

/* Scene cue: starts action 2 of slot 3, then switches its bytes 0xD and 0xC at set frames. */
void Scene48_cue_7_0(SCENE_WORK *scene) {
    OBJ_WORK *other;

    if (scene->cue_time == 0) {
        other = scene->actors[3];
        other->act = 2;
        other->step = 0;
    }
    if (scene->cue_time == 0x22) {
        other = scene->actors[3];
        other->xD = 1;
    }
    if (scene->cue_time == 0x3C) {
        other = scene->actors[3];
        other->xD = 0;
    }
    if (scene->cue_time == 0xF) {
        other = scene->actors[3];
        other->xC = 1;
    }
    if (scene->cue_time == 0x9F) {
        other = scene->actors[3];
        other->xC = 0;
    }
}

/* Scene cue: slot 4 takes action 2, has byte 0xD set from frame 25 to 55, then action 4 at frame 200. */
void Scene48_cue_10_0(SCENE_WORK *scene) {
    OBJ_WORK *person;

    if (scene->cue_time == 0) {
        person = scene->actors[4];
        person->act = 2;
        person->step = 0;
    }
    if (scene->cue_time == 0x19) {
        person = scene->actors[4];
        person->xD = 1;
    }
    if (scene->cue_time == 0x37) {
        person = scene->actors[4];
        person->xD = 0;
    }
    if (scene->cue_time == 0xC8) {
        person = scene->actors[4];
        person->act = 4;
        person->step = 0;
    }
}

/* Scene cue: slot 3 takes action 3 with byte 0xFC = 0xC; byte 0xC is set until frame 85. */
void Scene48_cue_11_0(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        actor = scene->actors[3];
        actor->act = 3;
        actor->step = 0;
        ((SCENE_ACTOR_PARTS *)actor)->part[1].mesh = 0xC;
        actor = scene->actors[3];
        actor->xC = 1;
        actor->xE = 1;
    }
    if (scene->cue_time == 0x55) {
        actor = scene->actors[3];
        actor->xC = 0;
    }
}

/* Scene cue: at frame 0 sets slot 1 to action 1 and slot 2 to action 3. */
void Scene48_cue_13_0(SCENE_WORK *scene) {
    OBJ_WORK *first;
    OBJ_WORK *second;

    if (scene->cue_time == 0) {
        first = (void *)scene->actors[1];
        first->act = 1;
        first->step = 0;
        second = (void *)scene->actors[2];
        second->act = 3;
        second->step = 0;
    }
}

/* Scene cue: at frame 0 places slots 1 and 2 and starts slots 1 and 4; at frames 5, 60 and 65 changes
   slots 2, 4 and 3. */
void Scene48_cue_14_0(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        actor = scene->actors[1];
        actor->act = 2;
        actor->step = 0;
        actor->x_fixed = 0xF0920000;
        actor->z_fixed = 0xFCE00000;
        actor->heading = 0x514;
        actor = scene->actors[2];
        actor->x_fixed = 0xF0C40000;
        actor->z_fixed = 0xFD440000;
        actor->heading = 0x258;
        actor = scene->actors[4];
        actor->xD = 1;
        actor->act = 3;
        actor->step = 0;
    }
    if (scene->cue_time == 5) {
        actor = scene->actors[2];
        actor->act = 4;
        actor->step = 0;
    }
    if (scene->cue_time == 0x3C) {
        actor = scene->actors[4];
        actor->xD = 0;
    }
    if (scene->cue_time == 0x41) {
        actor = scene->actors[3];
        actor->act = 4;
        actor->step = 0;
    }
}

extern u8 Scene48_cue_tbl[];
extern u8 Scene48_camera_script[];
extern u8 Scene48_actor_entry[];
void Sce_camera_start(s32, s32, s32);
void Sce_script_set(void *, void *);
void Sce_actor_spawn(u8 *);

/* Sets up scene 0x48: camera, camera script, cue list and seven scene actors. The actor list has only
   six entries: the seventh is read from the cue list behind it and makes nothing. */
void Scene48_cue_start(void) {
    s32 i;

    Sce_camera_start(0, 0, 0);
    Sce_script_set(Scene48_cue_tbl, Scene48_camera_script);
    for (i = 0; i < 7; i++) {
        Sce_actor_spawn(&Scene48_actor_entry[i * 0x14]);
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
void Scene48_cue_run(ENTITY_WORK *work) {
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
} Scene_80101CB0;

/* Scene 0x48: takes over the player and puts them at its mark, plays an XA clip, fades in and runs the
   cue list until it ends or is skipped, then fades out and frees the player. */
void Scene48_main(void *arg) {
    extern s16 Screen_fade_state;
    extern u8 Camera_mode;
    extern u8 Player_mode;
    extern u8 Player_action;
    extern s16 Player_life;
    extern u16 Player_life_max;
    extern s32 Player_place_x_fixed;
    extern s32 Player_place_y_fixed;
    extern s32 Player_place_z_fixed;
    extern s16 Player_place_x;
    extern s16 Player_place_y;
    extern s16 Player_place_z;
    extern s16 Player_place_heading;
    s32 Pl_control_take_try();
    void Pl_control_return();
    void Obj_work_flag_change();
    void Cd_xa_control();
    void Cd_xa_play();
    s32 Sce_skip_check();
    void Sce_camera_move();
    void Sce_cue_update();
    void Camera_reset();
    void Pl_shield_repair();
    void Scene48_cue_run();
    Scene_80101CB0 *scene = arg;

    switch (scene->step) {
    case 0:
        if (((s32 (*)(void *))Pl_control_take_try)(&Player_work)) {
            Player_mode = 3;
            Player_action = 1;
            Player_place_x_fixed = -0xE40 << 16;
            Player_place_y_fixed = -1 << 16;
            Player_place_z_fixed = -0x87 << 16;
            Player_place_x = -0xE40;
            Player_place_y = -1;
            Player_place_z = -0x87;
            Player_place_heading = 0x800;
            *(u8 *)&Player_work &= 0xFD;
            Cd_xa_play(0x20010009);
            scene->step++;
        }
        break;
    case 1:
        scene->timer = 0x32;
        scene->step++;
        break;
    case 2:
        if (--scene->timer == 0) {
            Screen_fade_start(2);
            scene->step++;
        }
        break;
    case 3:
        ((void (*)(void *))Scene48_cue_start)(scene);
        scene->step++;
    case 4:
        if (Screen_fade_state == 0 && (*scene->script == 0xFF || Sce_skip_check())) {
            Screen_fade_start(10);
            scene->step++;
        }
    case 5:
        Scene48_cue_run(scene);
        Sce_camera_move();
        Sce_cue_update();
        if (scene->step == 5 && Screen_fade_state == 0) {
            Cd_xa_control(0, 1, 0);
            Camera_mode = 1;
            Camera_reset();
            *(u8 *)&Player_work |= 2;
            ((void (*)(void *))Pl_control_return)(&Player_work);
            Player_life = Player_life_max;
            Pl_shield_repair();
            Obj_work_flag_change(0x56, 0x80);
            scene->step++;
        }
        break;
    case 6:
        scene->active = 0;
        break;
    }
}

/* Scene cue: slot 3 takes action 6; its bytes 0xD, 0xC and 0xE are switched at set frames. */
void Scene49_cue_1_0(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        actor = scene->actors[3];
        actor->act = 6;
        actor->step = 0;
        actor->xD = 1;
    }
    if (scene->cue_time == 0x64) {
        actor = scene->actors[3];
        actor->xD = 0;
    }
    if (scene->cue_time == 0xA) {
        actor = scene->actors[3];
        actor->xC = 1;
    }
    if (scene->cue_time == 0x5A) {
        actor = scene->actors[3];
        actor->xC = 0;
    }
    if (scene->cue_time == 0x69) {
        actor = scene->actors[3];
        actor->xC = 1;
        actor->xE = 1;
    }
    if (scene->cue_time == 0xA3) {
        actor = scene->actors[3];
        actor->xC = 0;
    }
}

/* Scene cue: starts actions of slots 1, 2, 4 and 5 at set frames and fades the screen out at frame 175. */
void Scene49_cue_2_0(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        actor = scene->actors[1];
        actor->act = 3;
        actor->step = 0;
        actor = scene->actors[2];
        actor->act = 6;
        actor->step = 0;
        actor->xD = 1;
        actor = scene->actors[4];
        actor->act = 5;
        actor->step = 0;
        actor->xD = 1;
    }
    if (scene->cue_time == 0x20) {
        actor = scene->actors[2];
        actor->xD = 0;
    }
    if (scene->cue_time == 0x34) {
        actor = scene->actors[4];
        actor->xD = 0;
    }
    if (scene->cue_time == 0x6E) {
        actor = scene->actors[5];
        actor->act = 1;
        actor->step = 0;
    }
    if (scene->cue_time == 0xAF) {
        Screen_fade_start(0xA);
    }
}

void Screen_fade_start(s32);

/* Scene cue: at frame 0 fades in, frees the two big actors (slots 1, 2) and two actors (slots 4, 5) and
   sets up slots 0 and 3; advances slot 0's step again at frame 75. */
void Scene49_cue_3_0(SCENE_WORK *scene) {
    OBJ_WORK *third;
    OBJ_WORK *first;
    OBJ_WORK *again;

    if (scene->cue_time == 0) {
        Screen_fade_start(2);
        Big_actor_free((s32)scene->actors[1]);
        Big_actor_free((s32)scene->actors[2]);
        Actor_free((void *)scene->actors[4]);
        Actor_free((void *)scene->actors[5]);
        third = (void *)scene->actors[3];
        third->heading = 0x65E;
        third->act = 7;
        third->step = 0;
        first = (void *)scene->actors[0];
        first->act = 1;
        first->step = 0U;
    }
    if (scene->cue_time == 0x4B) {
        again = (void *)scene->actors[0];
        again->step++;
    }
}

/* Scene cue: sets byte 0xC of slot 3 from frame 5 to frame 50. */
void Scene49_cue_4_0(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 5) {
        actor = scene->actors[3];
        actor->xC = 1;
        actor->xE = 0;
    }
    if (scene->cue_time == 0x32) {
        actor = scene->actors[3];
        actor->xC = 0;
    }
}

/* Scene cue: at frame 0 advances the step of slot 0. */
void Scene49_cue_5_0(SCENE_WORK *scene) {
    OBJ_WORK *actor;

    if (scene->cue_time == 0) {
        actor = (void *)scene->actors[0];
        actor->step++;
    }
}

/* Sets up scene 0x49: clears the actors, sets camera, cue list and six scene actors. Also counts one up
   at 0x800C1B28 and sets 0x800C1B2A on a condition of the frame total at 0x800C1B1C (guess: the record
   of a finished game). */
void Scene49_cue_start(void) {
    void Sce_actor_remove_all();
    extern u32 Game_play_time;
    extern u32 Game_clear_time;
    extern u16 Game_clear_count;
    extern s16 Game_hard_unlocked;
    extern s8 Game_difficulty;
    extern u8 Scene49_camera_script[];
    extern u8 Scene49_actor_tbl[];
    extern u8 Scene49_cue_tbl[];
    u16 *count;
    s32 i;

    Sce_actor_remove_all();
    Sce_camera_start(0, 0, 0);
    Sce_script_set(Scene49_cue_tbl, Scene49_camera_script);
    for (i = 0; i < 6; i++) {
        Sce_actor_spawn(Scene49_actor_tbl + i * 0x14);
    }
    count = &Game_clear_count;
    if (*count != 0xFFFF) {
        (*count)++;
    }
    Game_clear_time = Game_play_time;
    if (Game_play_time < 0x4F1A0 || Game_difficulty == 2) {
        Game_hard_unlocked = 1;
    }
}


/* Calls the routine of the scene's current cue with the scene work, unless the shot number is 0xFF (the
   end of the cue list). The names `routine` and `funcs->act` stand for scene +8 (shot) and the cue's
   routine at +4. */
s32 Scene49_cue_run(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

RODATA_FILE(01);
/* Scene 0x49: fades out, takes over the player, plays an XA clip, runs the cue list to its shot 0xFF,
   then asks for stage 0x1E area 0. */
void Scene49_main(void *arg) {
    extern s16 Screen_fade_state;
    extern s16 Area_change_pos;
    extern s16 Area_change_pos_y;
    extern s16 Area_change_pos_z;
    extern s16 Area_change_heading;
    extern s8 Area_change_state;
    extern s8 Area_change_stage_no;
    extern s8 Area_change_area_no;
    extern u8 Area_change_fade_in;
    extern u8 Area_change_fade_out;
    extern s32 Pl_control_take_try();
    extern void Pl_control_return();
    extern s32 Obj_work_flag_change();
    extern s32 Cd_xa_control();
    extern s32 Cd_xa_play();
    extern s32 Cd_reading_check();
    extern s32 Sce_camera_move();
    extern s32 Sce_cue_update();
    extern s32 Scene49_cue_run();
    extern void Scene49_cue_start(void);
    extern s8 Area_change_pos_from_list;
    SCENE_WORK *scene = arg;

    switch (scene->step) {
    case 0:
        Screen_fade_start(0xA);
        scene->step++;
        break;
    case 1:
        if (Pl_control_take_try(&Player_work) != 0) {
            *(u8 *)&Player_work &= 0xFC;
            Obj_work_flag_change(0x56, 0x80);
            Cd_xa_play(0x20000020);
            scene->step++;
        }
        break;
    case 2:
        if (Cd_reading_check() != 0) {
            scene->timer = 0x14;
            scene->step++;
        }
        break;
    case 3:
        if (--scene->timer == 0) {
            Screen_fade_start(2);
            scene->step++;
        }
        break;
    case 4:
        ((void (*)(void *))Scene49_cue_start)(scene);
        scene->step++;
    case 5:
        if (Screen_fade_state == 0 && *scene->cue == 0xFF) {
            Screen_fade_start(0xB);
            scene->step++;
        }
    case 6:
        Scene49_cue_run(scene);
        Sce_camera_move();
        Sce_cue_update();
        if (scene->step == 6 && Screen_fade_state == 0) {
            Area_change_state = 2;
            Area_change_stage_no = 0x1E;
            Area_change_area_no = 0;
            Area_change_pos = 0;
            Area_change_pos_y = 0;
            Area_change_pos_z = 0;
            Area_change_heading = 0;
            Area_change_pos_from_list = 0;
            Area_change_fade_in = Area_change_fade_out = 0xFF;
            scene->active = 0;
            Cd_xa_control(0, 1, 0);
            *(u8 *)&Player_work |= 1;
            Pl_control_return(&Player_work);
        }
        break;
    }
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
extern PL_WORK2 Player_work;

typedef struct GAME_WORK2 {
    s8      routine_0;
} GAME_WORK2;

/* A 16.16 vector read as halves, as Vec_offset_by_heading writes it. */
typedef struct {
    s16 x_frac, x, y_frac, y, z_frac, z, w_frac, w;
} OFS;

extern s8 Talk_work[];

s32  Camera_in_move(void);
s32  Talk_start(void *, s32, s32, s32);
s16  Vec_turn_step(void *, void *, s16, s16);
s16  Angle_turn_step(s16, s16, s16);
void Vec_offset_by_heading(OFS *, s16, s16, s32, s32);
s32  MojiTaskKill();
s32  MojiTaskExec2(s32, s32);

/* Mode 2: gives the actor's slot back. */
void Npc_free(void) {
    Actor_free();
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Npc_act_stand(NPC_WORK *work) {
    Npc_stand_step_tbl[work->step](work);
}

extern u8 Npc_stand_wait_tbl[][16];

s32 Npc_idle_anim_get(u8 kind);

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
        actor->step = 1;
        actor->back = 1 - actor->back;
        actor->left = actor->length - actor->left;
    }
    actor->angle = (actor->angle + turn) & 0xFFF;
}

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
        if (Npc_player_near_ahead_check(actor, 0x40, 0x64) & 0xFF) {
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

void Obj_move_by_heading(void *, s16, s16, s16);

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
        if ((u8)Npc_player_near_ahead_check((void *)actor, 0x40, 0x64)) {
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
s32 Vec_heading(void *, void *);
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

/* Tells whether the player is within `range` in x and in z of the point `ahead` in front
 * of the actor. Both are in whole position units; ahead 0 is the actor's own position. */
s32 Npc_player_near_ahead_check(NPC_WORK *actor, s16 ahead, s32 range) {
    OFS ofs;
    s32 ox;
    s32 oz;
    s32 dx;
    s32 dz;

    Vec_offset_by_heading(&ofs, actor->heading, ahead << 4, 0, 0);
    ox = ofs.x;
    oz = ofs.z;
    dx = range + ((u16)actor->x + ox - Player_work.x);
    dz = range + ((u16)actor->z + oz - Player_work.z);
    if ((u16)dx < (u16)range * 2) {
        if ((u16)dz < (u16)range * 2) {
            return 1;
        }
    }
    return 0;
}

/* Saves the previous pose, runs the mode, restarts or steps the animation as the number at 0xAC says, then
   queues the actor for the test against solid objects. */
void Actor0A_r8_main(UpdateActor *actor) {
    extern void (*Actor0A_r8_mode_tbl[])(UpdateActor *, u8 *);
    u8 anim;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    Actor0A_r8_mode_tbl[actor->routine](actor, (u8 *)actor + 0x328);
    anim = actor->action;
    if (anim != actor->prevAction) {
        Obj_anim_set(actor, anim, 0);
    } else {
        Obj_anim_step(actor);
    }
    Obj_solid_add(actor, 1, -1, 0);
}

/* Loads the model, clears the body-box pointer, animation number, wave count and speeds, and keeps
   the starting height in the caller's word as the middle of the bob. */
void Actor0A_r8_init(ACTOR0A_R8_WORK *actor, u16 *base_y) {
    actor->flags |= 0x42;
    ((void (*)(void *, s32))Obj_model_set)(actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x42100200;
    actor->body_box = 0;
    actor->anim_no = 0;
    actor->prev_anim = 0xFF;
    actor->wave_count = 0;
    actor->speed_z = 0;
    actor->speed_y = 0;
    actor->speed_x = 0;
    *base_y = (u16)actor->y;
    actor->act = 0;
    actor->mode++;
}

void Vec_fixed_to_short(void *, void *);
s32 rsin(s32);

/* Bobs the actor 20 units either side of its starting height on a sine wave of 64 frames. */
void Actor0A_r8_play(ACTOR0A_R8_WORK *actor, s16 *base_y) {
    u8 frame;

    frame = actor->wave_count + 1;
    actor->wave_count = frame;
    actor->y_fixed = (s32) ((rsin((s32) (frame << 0x18) >> 0x12) * 0x140) + (*base_y << 0x10));
    Vec_fixed_to_short(&actor->x_fixed, &actor->x);
}




/* Mode 2: gives the actor's slot back. */
void Actor0A_r8_free(void) {
    Actor_free();
}

/* Init: sets display flag 2, loads the model, sets the two words at 0x158 and 0x15C, starts animation 0
   and goes on to the next mode. */
void Actor0A_init(OBJ_WORK *actor) {
    actor->flags |= 2;
    Obj_model_set((s32) actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x42100200;
    Obj_anim_set(actor, 0, 0);
    actor->mode++;
}

s32 rsin(s32);

/* Action: swings the height 20 units either side of y -1000 on a sine wave of 64 frames. Byte 0xC is
   the wave's frame count. */
void Actor0A_act_bob(OBJ_WORK *actor) {
    u8 frame;

    if (actor->step == 0) {
        actor->xC = 0U;
        actor->step++;
        return;
    }
    frame = actor->xC + 1;
    actor->xC = frame;
    actor->y_fixed = (s32) ((rsin((s32) (frame << 0x18) >> 0x12) * 0x140) + 0xFC180000);
}

/* Action by step (negative y is up): 0 holds the actor at y -1000; 1 raises it one unit a frame; 2 and 3
   raise it faster and faster. Nothing here changes step 0 or 1. */
void Actor0A_act_rise(OBJ_WORK *actor) {
    switch (actor->step) {
    case 0:
        actor->y_fixed = -0x3E80000;
        break;
    case 1:
        actor->y_fixed -= 0x10000;
        break;
    case 2:
        actor->speed_y = -0x2000;
        actor->step++;
    case 3:
        actor->speed_y -= 0x88;
        actor->y_fixed += actor->speed_y << 4;
        break;
    }
}

/* One frame of play: runs the action of byte 9, then, while byte 0xD is 0, rounds the position and
   steps the animation. */
void Actor0A_play(OBJ_WORK *actor) {
    extern void (*Actor0A_act_tbl[])(void);

    Actor0A_act_tbl[actor->act]();
    if ((s8)actor->xD == 0) {
        Vec_fixed_to_short(&actor->x_fixed, &actor->x);
        Obj_anim_step((UpdateActor *)actor);
    }
}

void Actor0A_init(OBJ_WORK *work);
void Actor0A_play(OBJ_WORK *work);

/* Runs the init routine while byte 8 is 0, then the frame routine every frame. */
void Actor0A_main(OBJ_WORK *actor) {
    if (actor->mode == 0) {
        Actor0A_init(actor);
    }
    Actor0A_play(actor);
}

extern void (*Actor10_variant_tbl[])(UpdateActor *);

/* Actor kind 0x10, once a frame: keeps the last pose, runs the routine picked by the variant (byte 3) and
   queues the shadow while drawn. */
void Actor10_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    Actor10_variant_tbl[actor->pad3[0]](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 12, 0x200, 0);
    }
}

extern u8 Actor10_body_box[];
/* Setup of actor kind 0x10: model, body box, on the floor, turn rate 0x40, forward speed 0x80, no life,
 * step 0. The spin starts as 10 about x and 0 about y and z. */
void Actor10_setup(ACTOR10_WORK *actor) {
    s16 floorY;

    actor->pitch = 0;
    actor->roll = 0;
    actor->turn_a = 0x40;
    actor->flags |= 2;
    Obj_model_set((s32) actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x200;
    actor->color = 0x4210;
    actor->body_box = Actor10_body_box;
    floorY = Obj_ground_height_get((&actor->flags));
    actor->y = floorY;
    actor->y_fixed = floorY << 0x10;
    actor->state.spin_x = 0xA;
    actor->speed_x = 0x80;
    actor->life = 0;
    actor->life_max = 0;
    actor->life_before = 0;
    actor->examine_box = 0;
    actor->state.spin_y = 0;
    actor->state.spin_z = 0;
    actor->airborne = 0;
    actor->state.unk_348 = 0;
    actor->state.unk_34C = 0;
    actor->speed_y = 0;
    actor->speed_z = 0;
    actor->state.unk_350 = 0;
    actor->state.unk_354 = 0x80;
    actor->act = 0;
    actor->xC = 0;
}

void Actor10_setup(ACTOR10_WORK *);
void Actor10_parts12_show_set(ACTOR10_WORK *, s32);
void Actor10_part3_show_set(ACTOR10_WORK *, s32);
u8 Actor10_flyer_move(FlyingActor *actor, u32 *height);
void Actor10_flyer_spin_pick(ACTOR10_WORK *, u32);
void Actor10_flyer_player_watch(UpdateActor *);
void Actor10_flyer_wall_turn(UpdateActor *, u32);

RODATA_FILE(02);
/* Frame routine of the flying form: the shared wander, back away, take off and circle routine of the
 * flyer header, with this object's own seven helpers. */
void Actor10_flyer_run(UpdateActor *actor) {
    updateWanderingFlyer(actor, Actor10_setup, Actor10_parts12_show_set, Actor10_part3_show_set,
                         Actor10_flyer_move, Actor10_flyer_spin_pick, Actor10_flyer_player_watch,
                         Actor10_flyer_wall_turn);
}

s32 Actor10_talk_try(UpdateActor *);

/* Frame routine of the talking form: turns to the player when examined, shows message 0x2A, releases. */
void Actor10_talker_run(UpdateActor *actor) {
    updateTalkingActor(actor, Actor10_setup, Actor10_talk_try, 0x2A);
}

/* Sets the turn per frame at 0x362 (with 0 tilt on the other two axes). With no contact bits: random,
 * -0x20 to 0x1C. With them: bit 0x1000 (floor) gives +0x10; bit 0x2000 (head) negates the value (old or
 * just set). The wall bits 0x100 to 0x800 are not looked at: the value stays. */
void Actor10_flyer_spin_pick(ACTOR10_WORK *actor, u32 contactBits) {
    ACTOR10_WORK *bytes = (u8 *)actor;
    s32 contact = contactBits;
    ACTOR10_STATE *state = &bytes->state;
    s32 rate = (u16)bytes->state.spin_y;

    if (contact == 0) {
        rate = (((rand() * *(u16 *)0x1F800002) & 0xF) - 8) * 4;
    } else {
        contact >>= 0xC;
        if (contact & 1) {
            rate = 0x10;
        }
        if (contact & 2) {
            rate = -(s16)rate;
        }
    }
    state->spin_x = 0;
    state->spin_y = rate;
    state->spin_z = 0;
}

u32 Obj_distance(struct PL_WORK2 *, UpdateActor *);

/* Picks the mode by the distance to the player: under 400 mode 4; under 600 mode 3 (animation 2, parts 1
 * and 2 hidden); farther, back to mode 1 if in neither 1 nor 2. */
void Actor10_flyer_player_watch(UpdateActor *actor) {
    u32 dist = Obj_distance(&Player_work, actor);

    if (dist < 0x258) {
        if (dist < 0x190) {
            if (actor->routine != 4) {
                actor->routine = 4;
            }
        } else if (actor->routine != 3) {
            actor->routine = 3;
            Obj_anim_set(actor, 2, 0);
            Actor10_parts12_show_set(actor, 0);
            Actor10_part3_show_set(actor, 1);
        }
    } else if ((u32)(actor->routine - 1) >= 2) {
        actor->routine = 1;
        Obj_anim_set(actor, 1, 0);
        Actor10_parts12_show_set(actor, 0);
        Actor10_part3_show_set(actor, 1);
    }
}

/* Shows (flag nonzero) or hides model part 3: writes its shown byte at 0x107. */
void Actor10_part3_show_set(ACTOR10_WORK *actor, s32 shown) {
    s8 hidden;

    if (shown & 0xFF) {
        actor->part3_hidden = 0;
        return;
    }
    hidden = -1;
    actor->part3_hidden = hidden;
}

/* Shows (flag nonzero) or hides model parts 1 and 2: writes their shown bytes at 0xFF and 0x103. */
void Actor10_parts12_show_set(ACTOR10_WORK *actor, s32 shown) {
    if (shown & 0xFF) {
        actor->part1_hidden = 0;
        actor->part2_hidden = 0;
    } else {
        actor->part1_hidden = -1;
        actor->part2_hidden = -1;
    }
}

extern NpcActor *Player_examine_obj;
extern s32 Camera_pitch;
extern ActorFixed Actor10_talk_look_pos;

/* If the player has examined this actor: sets its turn rate to 1/8 of the gap to the player, holds the
 * player (clears flag 2, sets bit 0x40 of 0xBD), starts a camera shot of the head and returns 1. */
s32 Actor10_talk_try(UpdateActor *base) {
    NpcActor *actor = (NpcActor *)base;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    if (Player_examine_obj == actor) {
        actor->targetAngle = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x40;
        player->x184 = 0;
        Actor10_talk_look_pos.x = actor->head.x;
        Actor10_talk_look_pos.y = actor->head.y - 0x20;
        Actor10_talk_look_pos.z = actor->head.z;
        Camera_shot_start(&Actor10_talk_look_pos, 0x100, Vec_heading(&player->pos, &actor->pos) + 0x800, Camera_pitch);
        return 1;
    }
    return 0;
}

extern void (*D_80117104[])(void);
extern void (*D_80117140[])(void);
extern void (*D_80117460[])(void);
extern void (*D_8011734C[])(void);
extern void (*D_801170E0[])(void);
extern void (*D_801171D8[])(void);

/* ST03 ovl0, second high-duplicate cluster (119 functions).
 * 7 functions in this range use jump tables and MUST stay INCLUDE_ASM: a C
 * file's .rodata can only be a TAIL of the rodata section, so C-ifying a switch
 * here would shift every jump table after it.
 *
 * The tail-call wrappers below are the single most duplicated shape in the game:
 * the Shot_free one appears 6x in ST03 and 60x across all level files.
 * `void f(void)` and `void f(WORK *p) { callee(p); }` are byte-indistinguishable
 * here ($a0 is already in place), so the parameter is not recoverable from the
 * bytes; the void form is used for consistency.
 *
 * Mirror lives at src/ST03B/... (identical code chunk). Keep in sync.
 */
void Shot_free(void);
void Effect_free(void);

/* Merged from the three handlers in this cluster. NOTE: the 0x38 identifier
 * block is declared 8 bytes, not 0x10 -- only its OFFSET matters for codegen
 * (it is just passed as a pointer), and 0x10 would overlap unk46 at 0x46. */
typedef struct ENEMY_WORK {
    u8      pad0[0x8];
    u8      routine;             /* 0x008 */
    u8      pad9[0xB - 0x9];
    u8      step;                /* 0x00B */
    s8      timer;               /* 0x00C frame counter */
    u8      padD[0x38 - 0xD];
    u8      name[0x8];           /* 0x038 identifier block (passed by address) */
    u8      pad40[0x46 - 0x40];
    s16     unk46;               /* 0x046 */
    u8      pad48[0x54 - 0x48];
    s16     speed;               /* 0x054 clamped to 0x400 */
    s16     angle;               /* 0x056 facing (12-bit) */
    u8      pad58[0x66 - 0x58];
    s16     targetAngle;         /* 0x066 */
} ENEMY_WORK;

extern s32  rand(void);
extern void Obj_anim_step_pose(ENEMY_WORK *);
extern void Obj_model_build_rot(ENEMY_WORK *);
extern s32  Sce_flag_test(s32);

/* A third genus in this cluster: the boss/enemy work struct. Kept separate from
 * ENEMY_WORK above because its `step` is at 0x9 (not 0xB) and its targetAngle is
 * at 0x34A (not 0x66) -- merging would silently move fields. */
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

extern void *Obj_map_hit_check(void);
extern void  Map_hit_life_get(BOSS_WORK *);
extern void  Map_break_hit(void *, s32);
extern void  Sound_call2(s32, s16 *);

/* Counts the frames on which the flyer touched a wall (the count is not cleared between them). On the
   61st it aims about half a turn round and changes to routine 8, which turns there. */
void Actor10_flyer_wall_turn(UpdateActor * actor, u32 contact) {
    ENEMY_WORK * work = (ENEMY_WORK *)actor;
    s32 blocked = (s32)contact;
    if (blocked) {
        work->timer++;
        if (work->timer >= 0x3D) {
            work->timer = 0;
            /* The three summands must stay FLAT and left-to-right with the
             * constant in the middle -- parenthesising the rand term attaches
             * the addiu to the angle register instead. See LESSONS. */
            work->targetAngle = (work->angle + 0x7D0 + (rand() & 0x3F)) & 0xFFF;
            work->routine = 8;
        }
    }
}

void Actor_free(void *actor);
s32 Map_outside_check(s16 *position);
s32 Obj_map_collide(FlyingActor *actor);

/* One frame of motion: moves by the forward and vertical speeds. Outside the map grid the actor is freed
 * and 1 is returned; else the map test runs, its contact bits go to the argument and 0 is returned. */
u8 Actor10_flyer_move(FlyingActor *actor, u32 *contact) {
    Obj_move_by_heading(actor, actor->speedX, actor->speedY, 0);
    if (Map_outside_check(&actor->x)) {
        Actor_free(actor);
        return 1;
    }
    *contact = Obj_map_collide(actor);
    return 0;
}

/* No caller or table entry was found. Adds 4 to the vertical speed (down) and tips the actor forward by
 * 0x20 up to a quarter turn, then steps the pose and rebuilds the model. It does not move it. */
void Actor10_flyer_sink_unused(ENEMY_WORK *actor) {
    actor->unk46 += 4;
    actor->speed += 0x20;
    if (actor->speed > 0x400) {
        actor->speed = 0x400;
    }
    Obj_anim_step_pose(actor);
    Obj_model_build_rot(actor);
}

typedef struct { s16 x, y, z, pad; } ActorVec16;
typedef struct { s32 x, y, z, pad; } ActorVec32;
extern void (*Actor10_r1_mode_tbl[])();

/* Saves the last pose and runs the routine for mode byte 8 (the take-off, then the climb away).
 * No caller or table entry of this function was found. */
void Actor10_r1_main(OBJ_WORK *actor) {
    *(ActorVec16 *)&actor->prev_x = *(ActorVec16 *)&actor->x;
    *(ActorVec32 *)&actor->prev_x_fixed = *(ActorVec32 *)&actor->x_fixed;
    *(ActorVec16 *)&actor->prev_pitch = *(ActorVec16 *)&actor->pitch;
    Actor10_r1_mode_tbl[actor->mode](actor);
}

void Obj_anim_set();

typedef struct { s16 x, y, z, pad; } Vec16_8010C560;
typedef struct { s32 x, y, z, pad; } Vec32_8010C560;

typedef struct {
    u8 pad0[8];
    u8 routine;
    u8 pad9[0xB];
    Vec16_8010C560 pos;
    Vec32_8010C560 fixed;
    u8 pad2C[0x1A];
    s16 speedY;
    u8 pad48[0x2C];
    u8 airborne;
} Actor_8010C560;

/* Take-off for good: runs the setup, starts animation 3 at a random step (0 to 3), changes which model
 * parts show, lifts the actor 0x50, gives it an upward speed, plays sound 0x109 and goes to the next mode. */
void Actor10_r1_init(void *arg) {
    Actor_8010C560 *actor = arg;

    ((void (*)(void *))Actor10_setup)(actor);
    ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 3, ((s32 (*)(void))rand)() & 3);
    ((void (*)(void *, s32))Actor10_parts12_show_set)(actor, 1);
    ((void (*)(void *, s32))Actor10_part3_show_set)(actor, 0);
    actor->speedY = -0x10;
    actor->airborne = 1;
    actor->pos.y -= 0x50;
    actor->fixed.y = actor->pos.y << 16;
    actor->routine++;
    ((void (*)(s32, void *))Sound_call2)(0x109, &actor->pos);
}

/* Climbs away: the upward speed grows by 0x10 each frame, and the actor is freed once it is more than
 * 2000 above the floor. The comparison is unsigned, so a y of 0 or more may also pass it. */
void Actor10_r1_play(FlyingActor *actor) {
    u32 height = (s16)Obj_ground_height_get((u8 *)actor) - 2000;

    if (actor->y < height) {
        Actor_free(actor);
    }
    actor->speedY -= 0x10;
    if (!Actor10_flyer_move(actor, &height)) {
        Obj_anim_step(actor);
    }
}

/* Init: sets display flag 2, loads the model, sets the two words at 0x158 and 0x15C, starts animation 0
   and goes on to the next mode. */
void Actor11_init(OBJ_WORK *actor) {
    actor->flags |= 2;
    Obj_model_set((s32) actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x42100200;
    Obj_anim_set(actor, 0, 0);
    actor->mode++;
}

/* On the first step starts animation 1; after that does nothing. */
void Actor11_act_anim1(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 1, 0);
        actor->step++;
    }
}

/* Action 1: plays animation 8, and starts it again each time the byte at the animation pointer (0x98)
   reads 0x12. */
void Actor11_act1(OBJ_WORK *actor) {
    u8 step;

    step = actor->step;
    switch (step) {                              /* irregular */
    case 0:
        Obj_anim_set(actor, 8, 0);
        actor->step++;
        return;
    case 1:
        if (*actor->anim_step == 0x12) {
            actor->step = 0U;
        }
        return;
    }
}

/* One frame of play: runs the action of byte 9, then, while byte 0xD is 0, rounds the position and
   steps the animation. */
void Actor11_play(OBJ_WORK *actor) {
    extern void (*Actor11_act_tbl[])(void);

    Actor11_act_tbl[actor->act]();
    if ((s8)actor->xD == 0) {
        Vec_fixed_to_short(&actor->x_fixed, &actor->x);
        Obj_anim_step((UpdateActor *)actor);
    }
}

void Actor11_init(OBJ_WORK *work);
void Actor11_play(OBJ_WORK *work);

/* Runs the init routine while byte 8 is 0, then the frame routine every frame. */
void Actor11_main(OBJ_WORK *actor) {
    if (actor->mode == 0) {
        Actor11_init(actor);
    }
    Actor11_play(actor);
}

/* Init: sets display flag 2, loads the model, sets the two words at 0x158 and 0x15C and goes on to the
   next mode. */
void Actor14_init(actor)
    u8 *actor;
{
    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    *(s32 *)&((OBJ_WORK *)actor)->scale_x = 0x02000200;
    *(s32 *)&((OBJ_WORK *)actor)->scale_z = 0x42100200;
    actor[8]++;
}

/* On the first step starts animation 21; after that does nothing. */
void Actor14_act_anim21(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 21, 0);
        actor->step++;
    }
}

/* On the first step starts animation 22; after that does nothing. */
void Actor14_act_anim22(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 22, 0);
        actor->step++;
    }
}

/* On the first step starts animation 23; after that does nothing. */
void Actor14_act_anim23(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 23, 0);
        actor->step++;
    }
}

/* On the first step starts animation 24; after that does nothing. */
void Actor14_act_anim24(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 24, 0);
        actor->step++;
    }
}

/* On the first step starts animation 25; after that does nothing. */
void Actor14_act_anim25(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 25, 0);
        actor->step++;
    }
}

/* Action 5: starts animation 29 once. */
void Actor14_act5(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 29, 0);
        actor->step++;
    }
}

/* Action: starts animation 26 once. */
void Actor14_act_anim26(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 26, 0);
        actor->step++;
    }
}

/* Action 7: starts animation 27 once. */
void Actor14_act7(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 27, 0);
        actor->step++;
    }
}

#define actor ((u8 *)arg)
/* One frame of play: runs the action of byte 9 and, while byte 0xD is 0, rounds the position and steps
   the animation. Byte 0xFC is the mesh number of model part 1: while byte 0xC is set it swaps between
   two meshes every 4 frames (probably a mouth talking), else it rests on one. Byte 0xE picks the pair. */
void Actor14_play(UpdateActor *arg) {
    extern u8 Actor14_mesh_cycle_tbl[][32];
    extern u8 Actor14_mesh_tbl[];
    extern void (*Actor14_act_tbl[])(void);

    Actor14_act_tbl[actor[9]]();
    if (((s8 *)actor)[0xD] == 0) {
        Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
        Obj_anim_step((UpdateActor *)actor);
    }
    if (((s8 *)actor)[0xC] != 0) {
        actor[0xF] = (actor[0xF] + 1) & 0x1F;
        actor[0xFC] = Actor14_mesh_cycle_tbl[((s8 *)actor)[0xE]][actor[0xF]];
    } else {
        actor[0xFC] = Actor14_mesh_tbl[((s8 *)actor)[0xE]];
    }
}
#undef actor

void Actor14_init();
void Actor14_play(UpdateActor *);

/* Entry: runs the init on the first frame, then the frame of play, and draws the shadow. */
void Actor14_main(UpdateActor *actor) {
    if (actor->routine == 0) {
        Actor14_init();
    }
    Actor14_play(actor);
    Shadow_queue_obj(actor, 0x32, 0x2AB, 0);
}

extern void (*Actor25_r5_mode_tbl[])(AnimActor *);

/* Saves the previous pose, runs the current routine, then draws the shadow and
 * steps the animation. The first call only counts itself and does not animate. */
void Actor25_r5_main(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    Actor25_r5_mode_tbl[actor->routine](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->step != 0) {
        Obj_anim_step((UpdateActor *)actor);
    } else {
        actor->step++;
    }
}

/* Stands the actor on the floor in animation 0. Its turn speed (0x64) is set to an eighth of the angle
   to the player, for the talk that follows. */
void Actor25_r5_init(ACTOR25_R5_WORK *actor) {
    s16 ground;
    s32 turn;

    actor->flags |= 2;
    actor->pitch = 0;
    actor->roll = 0;
    if (Vec_turn_step(&actor->x, &Player_pos, actor->heading, 0x800) < 0) {
        turn = (u32)-Vec_turn_step(&actor->x, &Player_pos, actor->heading, 0x800) >> 3;
    } else {
        turn = Vec_turn_step(&actor->x, &Player_pos, actor->heading, 0x800) >> 3;
    }
    actor->turn_rate = turn;
    Obj_model_set((s32)actor, 0);
    *(s32 *)&actor->scale_x = 0x2000200;
    *(s32 *)&actor->scale_z = 0x200;
    actor->color = 0x4210;
    actor->body_box = 0;
    ground = Obj_ground_height_get(actor);
    actor->y = ground;
    actor->y_fixed = ground << 16;
    actor->life = 0;
    actor->life_max = 0;
    actor->life_before = 0;
    Obj_anim_set(actor, 0, 0);
    actor->mode = 1;
    actor->act = 0;
}

RODATA_FILE(03);
/* A talk that starts by itself: waits until the player can be taken over, frames the actor with the
   camera, turns both to face each other, shows message 0x35, then frees the player and switches the
   actor to routine 1. */
void Actor25_r5_play(ACTOR25_R5_WORK *actor) {
    extern s16 Screen_fade_state;
    s32 Pl_control_take_try();
    void Pl_control_return();
    PLAYER_WORK *player = (u8 *)&Player_work;

    switch (actor->step) {
    case 0:
        if (Pl_control_take_try(player)) {
            player->mode = 3;
            player->act = 0;
            *(s32 *)&player->script_no = 0;
            actor->step++;
        }
        break;
    case 1:
        if (Screen_fade_state == 0) {
            ActorFixed target;

            player->script_anim = 0x30;
            target.x = actor->joint0_x;
            target.y = actor->joint0_y - 0x20;
            target.z = actor->joint0_z;
            Camera_shot_start(&target, 0x100, Vec_heading(&player->x, &actor->x) + 0x800, Camera_pitch);
            player->flags &= 0xFD;
            actor->step++;
        }
        break;
    case 2: {
        s16 turn = Vec_turn_step(&actor->x, &player->x, actor->heading, actor->turn_rate);
        s16 playerTurn = Vec_turn_step(&player->x, &actor->x, player->heading, actor->turn_rate);

        actor->heading = ((u16)actor->heading + turn) & 0xFFF;
        player->saved_heading = ((u16)player->saved_heading + playerTurn) & 0xFFF;
        if (turn + playerTurn == 0 && Camera_in_move() == 0) {
            MojiTaskExec2(0, 0x35);
            Obj_anim_set(actor, 8, 0);
            actor->act = 0;
            actor->step++;
        }
        break;
    }
    case 3:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            Camera_shot_end();
            actor->step++;
        }
        break;
    case 4:
        if (Camera_in_move() == 0) {
            Pl_control_return(player);
            player->flags |= 2;
            actor->mode = actor->act = actor->step = actor->xB = 0;
            actor->xC = 0;
            actor->xD = actor->xE = actor->xF = 0;
            actor->x4 = 1;
        }
        break;
    }
}




/* Trap mode 2: frees the actor. */
void Actor25_r5_free(void) {
    ((void (*)())Actor_free)();
}

/* Init: sets display flag 2, loads the model, sets the two words at 0x158 and 0x15C and goes on to the
   next mode. */
void Actor25_init(actor)
    u8 *actor;
{
    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    *(s32 *)&((OBJ_WORK *)actor)->scale_x = 0x02000200;
    *(s32 *)&((OBJ_WORK *)actor)->scale_z = 0x42100200;
    actor[8]++;
}

/* On the first step starts animation 20; after that does nothing. */
void Actor25_r5_act_anim20(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 20, 0);
        actor->step++;
    }
}

/* On the first step starts animation 21; after that does nothing. */
void Actor25_r5_act_anim21(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 21, 0);
        actor->step++;
    }
}

/* On the first step starts animation 22; after that does nothing. */
void Actor25_r5_act_anim22(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 22, 0);
        actor->step++;
    }
}

/* On the first step starts animation 23; after that does nothing. */
void Actor25_r5_act_anim23(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 23, 0);
        actor->step++;
    }
}

/* Action: starts animation 26 once. */
void Actor25_r5_act_anim26(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 26, 0);
        actor->step++;
    }
}

/* Action: starts animation 0x18, walks backward at 0x40 from animation byte 0x31 on, changes to
   animation 0x19 at byte 0x45 and goes on backing away. */
void Actor25_act_back_away(OBJ_WORK *actor) {
    switch (actor->step) {
    case 0:
        Obj_anim_set(actor, 0x18, 0);
        actor->step++;
        break;
    case 1:
        if (*actor->anim_step >= 0x31) {
            Obj_move_by_heading(actor, -0x40, 0, 0);
        }
        if (*actor->anim_step == 0x45) {
            Obj_anim_set(actor, 0x19, 0);
            actor->step++;
        }
        break;
    case 2:
        Obj_move_by_heading(actor, -0x40, 0, 0);
        break;
    }
}

/* On the first step starts animation 25; after that does nothing. */
void Actor25_act_anim25(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 25, 0);
        actor->step++;
    }
}

/* One frame of play: runs the action of byte 9, then, while byte 0xD is 0, rounds the position and
   steps the animation. */
void Actor25_play(OBJ_WORK *actor) {
    extern void (*Actor25_act_tbl[])(void);

    Actor25_act_tbl[actor->act]();
    if ((s8)actor->xD == 0) {
        Vec_fixed_to_short(&actor->x_fixed, &actor->x);
        Obj_anim_step((UpdateActor *)actor);
    }
}

void Actor25_init();
void Actor25_play(OBJ_WORK *work);

/* Entry: runs the init on the first frame, then the frame of play, and draws the shadow. */
void Actor25_main(UpdateActor *actor) {
    if (actor->routine == 0) {
        Actor25_init();
    }
    Actor25_play(actor);
    Shadow_queue_obj(actor, 0x32, 0x2AB, 0);
}

extern void (*Actor39_r1_mode_tbl[])(AnimActor *);

/* Entry, once a frame: keeps the last position and angles, runs the mode (byte 8), queues the
   shadow and steps the animation (not on the first frame). */
void Actor39_r1_main(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    Actor39_r1_mode_tbl[actor->routine](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->phase != 0) {
        Obj_anim_step((UpdateActor *)actor);
    } else {
        actor->phase++;
    }
}

RODATA_FILE(04);
s32 Sce_flag_off();
s32 Camera_shot_end();
s32 Camera_in_move();
void Actor39_r1_setup(ACTOR39_R1_WORK *arg0);
s32 Actor13_r3_examine_start();

typedef struct {
    u8 pad0[9];
    u8 step;
    u8 padA[2];
    s8 item;
    u8 padD[7];
    s16 pos[4];
} Actor_8010E198;

typedef struct {
    u8 state;
    u8 pad1[0xBC];
    u8 flags;
} Player_8010E198;

/* By the step in byte 9: waits to be examined, then after the camera move queues a conversation with the
 * message in byte 0xC. Choice 0 clears story flag 0x1FF and resets Sce_area_step; any other choice
 * releases the player and waits to be examined again. */
void Actor39_r1_mode0(void *obj) {
#define actor ((Actor_8010E198 *)obj)
    Player_8010E198 *player = (Player_8010E198 *)&Player_work;

    switch (actor->step) {
    case 0:
        ((void (*)(void *))Actor39_r1_setup)(actor);
        actor->step++;
        break;
    case 1:
        if (((s32 (*)(void *))Actor13_r3_examine_start)(actor) != 0) {
            actor->step++;
        }
        break;
    case 2:
        if (((s32 (*)(void))Camera_in_move)() == 0) {
            ((void (*)(void *, s32, s32, s32))Talk_start)(&actor->pos, 5, 0, actor->item);
            actor->step++;
        }
        break;
    case 3:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            ((void (*)(void))Camera_shot_end)();
            actor->step++;
        }
        break;
    case 4:
        if (((s32 (*)(void))Camera_in_move)() == 0) {
            if (*(u8 *)&Moji_flag == 0) {
                actor->step++;
                *(s8 *)&Sce_area_step = 0;
                ((void (*)(s32))Sce_flag_off)(0x1FF);
            } else {
                player->flags &= ~0x40;
                actor->step = 0;
            }
            player->state |= 2;
        }
        break;
    }
    ((void (*)(void *, s32, s32, s32))Obj_solid_add)(actor, 1, -1, 0);
#undef actor
}

extern s32 Actor39_r1_setup_examine_box;

/* First step: loads the model, stands the actor on the floor in animation 3, sets its turn speed to
   0x80 and points 0x10 at a small table (its use is not checked). */
void Actor39_r1_setup(ACTOR39_R1_WORK *actor) {
    s16 floor_y;

    actor->pitch = 0;
    actor->roll = 0;
    actor->turn_speed = 0x80;
    actor->flags |= 2;
    Obj_model_set((s32) actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x200;
    actor->color = 0x4210;
    actor->body_box = 0;
    floor_y = Obj_ground_height_get(actor);
    actor->y = floor_y;
    actor->y_fixed = (s32) (floor_y << 0x10);
    actor->life = 0;
    actor->life_max = 0;
    actor->life_before = 0;
    actor->examine_box = &Actor39_r1_setup_examine_box;
    Obj_anim_set(actor, 3, 0);
    actor->step = 0;
}

extern NpcActor *Player_examine_obj;
extern s32 Camera_pitch;
extern ActorFixed Stage_examine_camera_pos;

/* If the player has examined this actor: sets its turn rate to 1/8 of the gap to the player, holds the
 * player (clears flag 2, sets bit 0x40 of 0xBD), starts a camera shot of the head and returns 1. */
s32 Actor13_r3_examine_start(UpdateActor *base) {
    NpcActor *actor = (NpcActor *)base;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    if (Player_examine_obj == actor) {
        actor->targetAngle = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x40;
        player->x184 = 0;
        Stage_examine_camera_pos.x = actor->head.x;
        Stage_examine_camera_pos.y = actor->head.y - 0x20;
        Stage_examine_camera_pos.z = actor->head.z;
        Camera_shot_start(&Stage_examine_camera_pos, 0x100, Vec_heading(&player->pos, &actor->pos) + 0x800, Camera_pitch);
        return 1;
    }
    return 0;
}

extern void (*Actor4E_mode_tbl[])(AnimActor *);

/* Frame routine of actor kind 0x4E: keeps last frame's positions and angles, runs the
 * routine of its mode, draws the shadow and steps the animation. The first frame only
 * counts itself and does not animate. */
void Actor4E_main(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    Actor4E_mode_tbl[actor->routine](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0xC, 0x200, 0);
    }
    if (actor->xB != 0) {
        Obj_anim_step((UpdateActor *)actor);
    } else {
        actor->xB++;
    }
}

#include "stage_st03_vec.h"

void Obj_anim_set();

/* Init: 100 above the floor, keeps that start point at 0x364, forward speed 0x10, random turn rate
 * (-8 to 7) and a random time (1 to 127 frames) to wander. */
void Actor4E_init(ACTOR4E_WORK *actor) {
    s32 startY;

    actor->pitch = 0;
    actor->heading = 0;
    actor->roll = 0;
    actor->turn_limit = 0x80;
    actor->flags |= 2;
    actor->turn_rate = (rand() & 0xF) - 8;
    Obj_model_set((s32)actor, 0);
    *(s32 *)&actor->scale_x = 0x01800180;
    *(s32 *)&actor->scale_z = 0x180;
    actor->color = 0x4210;
    actor->body_box = 0;
    startY = Obj_ground_height_get(actor) - 0x64;
    actor->y = startY;
    actor->y_fixed = startY << 16;
    *(VecSt03 *)&actor->state.home_x = *(VecSt03 *)&actor->x;
    actor->life = 0;
    actor->life_max = 0;
    actor->life_before = 0;
    actor->speed_x = 0x10;
    actor->speed_y = 0;
    actor->speed_z = 0;
    actor->action_timer = (rand() & 0x7F) | 1;
    Obj_anim_set(actor, 0, 0);
    actor->mode = 1;
    actor->first_frame_done = 0;
}

void Actor4E_hover_move(SpinningActor *actor);

/* Wander: turns by the turn rate and moves; when the time runs out it goes to mode 3. */
void Actor4E_play(SpinningActor *actor) {
    actor->angle = (actor->angle + actor->turnRate) & 0xFFF;
    if (--actor->timer == 0) {
        actor->routine = 3;
        actor->step = 0;
    }
    Actor4E_hover_move(actor);
}

/* Return toward the start position (0x364). Goes back to play at once if the actor is
 * closer to it than byte 0xD allows (in units of 0x80) or that byte is 0; else turns
 * toward it until within 0x100. It flies on all the while. */
void Actor4E_return(ACTOR4E_WORK *work) {
    u8 *pos = &work->x;
    u8 *home = &work->state.home_x;

    work->home_dist = Vec_distance((void *)pos, (void *)home) >> 7;
    switch (work->act) {
    case 0:
        if (work->home_dist < work->roam_range || work->roam_range == 0) {
            goto arrive;
        }
        work->act++;
        break;
    case 1:
        work->heading = ((u16)work->heading + Vec_turn_step(pos, home, work->heading, work->turn_limit)) & 0xFFF;
        if (work->home_dist < 2) {
arrive:
            Actor4E_wander_set((void *)work);
            work->mode = 1;
            work->act = 0;
        }
        break;
    }
    Actor4E_hover_move((void *)work);
}




/* Trap mode 2: frees the actor. */
void Actor4E_free(void) {
    ((void (*)())Actor_free)();
}

typedef struct {
    u8 pad0[0x14];
    s16 x, y, z, pad1A;
    u8 pad1C[0x28];
    s16 speed, rise;
} Actor_8010E820;

/* One frame of flight: moves, frees the actor outside the map, adds a bob from an 8-step table to the
 * height, and turns it back up or down at 0x64 and 0x190 above the floor. */
void Actor4E_hover_move(SpinningActor *obj) {
    extern u16 Actor4E_bob_tbl[];
#define actor ((Actor_8010E820 *)obj)
    s16 ground;
    u16 bob;

    ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, actor->rise, 0);
    if (((s32 (*)(void *))Map_outside_check)(&actor->x) != 0) {
        ((void (*)(void *))Actor_free)(actor);
        return;
    }
    ground = ((s32 (*)(void *))Obj_ground_height_get)(actor);
    bob = Actor4E_bob_tbl[*(u16 *)0x1F800002 & 7];
    if (ground - 0x64 < actor->y) {
        actor->y = ground - 0x64 + bob;
        actor->rise = -0x10;
    } else {
        s32 ceiling;

        do {
            ceiling = ground - 0x190;
        } while (0);
        if (actor->y < ceiling) {
            actor->y = ground - 0x190 + bob;
            actor->rise = 0x10;
        } else {
            actor->y += bob;
        }
    }
}
#undef actor

#undef actor

/* Picks the next wander: 1 to 127 frames (0x34C), vertical speed 8 to 23 (0x46, down) and turn rate
 * -8 to 7 (0x66). */
void Actor4E_wander_set(BOSS_WORK *actor) {
    actor->wobble = (rand() & 0x7F) | 1;
    actor->pitch = (rand() & 0xF) + 8;
    actor->targetPitch = (rand() & 0xF) - 8;
}

extern s32 (*Actor62_mode_tbl[])();

/* Actor 0x62 each frame: keeps the last position and angles, runs the routine of its mode, steps
 * the animation (not on the frame byte 0xB is still 0), queues the shadow, and except in mode 7
 * queues it as a solid object. In play it keeps at +0x35C a point 30 above itself (reader not
 * found). Ends by clearing the hit word at +0x354. */
void Actor62_main(ACTOR62_WORK *actor) {
    ACTOR62_FROM_348 *st;

    *(AnimVector *)&actor->prev_x = *(AnimVector *)&actor->x;
    *(AnimFixed *)&actor->prev_x_fixed = *(AnimFixed *)&actor->x_fixed;
    *(AnimVector *)&actor->prev_pitch = *(AnimVector *)&actor->pitch;
    actor->anim_prev = actor->anim_no;
    Actor62_mode_tbl[actor->mode](actor);
    st = (u8 *)actor + 0x348;
    if (actor->anim_wait != 0) {
        Obj_anim_step((void *)actor);
    } else {
        actor->anim_wait++;
    }
    if (actor->flags & 2) {
        Shadow_queue_obj((void *)actor, 0x30, 0x200, 0);
    }
    if (actor->mode != 7) {
        Obj_solid_add((void *)actor, 2, -1, 0);
    }
    if (actor->mode == 1) {
        *(AnimVector *)&st->above_point[0] = *(AnimVector *)&actor->x;
        st->above_point[1] -= 0x1E;
    }
    st->hit_word = 0;
}

extern u8 Actor62_examine_box[];
extern u8 Actor62_body_box[];
extern u16 Actor62_scale_tbl[];
typedef struct { u8 b[8]; } Bytes8_8010876C;

/* Sets up the actor with the size picked by byte 0xE. Variant 0 starts in mode 1 (walk about), 1 in
   mode 3 (wait for the player to come near), 2 in mode 7 (run off) and hidden. */
void Actor62_init(ACTOR62_WORK *actor) {
    actor->pitch = 0;
    actor->heading = 0;
    actor->roll = 0;
    actor->turn_rate = 0x40;
    actor->flags |= 2;
    Obj_model_set((s32)actor, 0);
    actor->scale_x = actor->scale_y = actor->scale_z = Actor62_scale_tbl[actor->scale_no];
    actor->color = 0x4210;
    actor->body_box = Actor62_body_box;
    actor->y_fixed = (actor->y = Obj_ground_height_get(actor)) << 16;
    *(Bytes8_8010876C *)&actor->home_pos[0] = *(Bytes8_8010876C *)&actor->x;
    actor->examine_box = Actor62_examine_box;
    actor->player_range = 0x7FFFFFFF;
    actor->life = 0;
    actor->life_max = 0;
    actor->life_before = 0;
    actor->speed_x = 0;
    actor->speed_y = 0;
    actor->speed_z = 0;
    actor->airborne = 0;
    actor->scale_no = 0;
    actor->xF = 0;
    actor->mode = 0;
    actor->act = 0;
    actor->step = 0;
    actor->anim_wait = 0;
    actor->unk_348 = 0;
    actor->hit_word = 0;
    actor->unk_358 = 0;
    switch (actor->variant) {
    case 0:
    default:
        Obj_anim_set(actor, 1, 0);
        actor->mode = 1;
        break;
    case 1:
        Obj_anim_set(actor, 3, 0);
        actor->mode = 3;
        break;
    case 2:
        Obj_anim_set(actor, 2, 0);
        actor->mode = 7;
        actor->flags &= 0xFD;
        break;
    }
}




/* Trap mode 2: frees the actor. */
void Actor62_free(void) {
    ((void (*)())Actor_free)();
}

RODATA_FILE(05);
void Sce_karma_add();
s32 Actor62_talk_try();
u32 Obj_distance();
s32 Actor62_player_block_try();
s32 Obj_map_collide();
void Actor62_fall_move();
s32 Vec_distance();
void Actor62_turn_rate_set();
void Actor62_wall_turn_try();
s16 Angle_turn_step(s16 target, s16 current, s16 step);

typedef struct {
    u16 flags;
    s16 heading;
    s16 timer;
    s16 pad6;
    u32 distance;
    s32 hit;
    u8 pad10[0x24 - 0x10];
    s16 target[4];
} Walk_80108C68;

typedef struct {
    u8 pad0[8];
    u8 routine, stage;
    u8 padA[3];
    u8 reach;
    u8 padE[6];
    s16 pos[4];
    u8 pad1C[0x44 - 0x1C];
    s16 speed, rise;
    u8 pad48[0x56 - 0x48];
    s16 angle;
    u8 pad58[0x64 - 0x58];
    s16 turnRate;
    s16 turn;
    u8 pad68[0xA7 - 0x68];
    s8 animEnd;
    u8 padA8[4];
    u8 action;
    u8 padAD[0x348 - 0xAD];
    Walk_80108C68 walk;
} Actor_80108C68;

/* Mode 1: walks about, faster while the player is within 300, and heads home when farther than byte 0xD
   allows. Steps 2 and 3 pause; 10, 11 and 15 go home; 20 turns about. A hit goes to mode 6, being
   examined to mode 4.
   The countdown at the end of steps 3 and 15 is written twice for the match: the compiler folds the two
   copies into the later one. A shared copy or a third one in step 2 changes the bytes. */
void Actor62_play(Actor_80108C68 *actor) {
    Walk_80108C68 *walk = &actor->walk;
    s32 floor;
    s8 reach;
    s16 turn;

    if (actor->walk.hit & 0x20000000) {
        ((void (*)(s32))Sce_karma_add)(2);
        actor->routine = 6;
        actor->stage = 0;
        return;
    }
    if (((s32 (*)(void *))Actor62_talk_try)(actor) != 0) {
        actor->routine = 4;
        actor->stage = 0;
        return;
    }
    actor->walk.distance = ((u32 (*)(void *, void *))Obj_distance)(&Player_work, actor);
    switch (actor->stage) {
    case 0:
        walk->timer = rand() & 0xFF;
        actor->stage++;
    case 1:
        if ((u8)((s32 (*)(void *))Actor62_player_block_try)(actor) == 0) {
            break;
        }
        if (walk->distance < 0x12C) {
            actor->speed = 0x80;
            if (actor->action != 2) {
                ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 2, 0);
            }
        } else {
            actor->speed = 0x40;
            if (actor->action != 1) {
                ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 1, 0);
            }
        }
        ((void (*)(void *, s16, s16, s16))Obj_move_by_heading)(actor, actor->speed, 0, 0);
        floor = ((s32 (*)(void *))Obj_map_collide)(actor);
        ((void (*)(void *, s32))Actor62_fall_move)(actor, floor);
        reach = actor->reach;
        if (reach != 0 && reach < ((s32 (*)(void *, void *))Vec_distance)(actor->pos, walk->target) >> 7) {
            actor->speed = 0x80;
            if (actor->action != 2) {
                ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 2, 0);
            }
            walk->timer = (s8)actor->reach << 2;
            actor->stage = 0xA;
            break;
        }
        ((void (*)(void *, s32))Actor62_turn_rate_set)(actor, floor);
        actor->angle = (actor->angle + actor->turn) & 0xFFF;
        ((void (*)(void *, s32))Actor62_wall_turn_try)(actor, floor);
        if (actor->rise != 0) {
            break;
        }
        if (walk->timer == 0) {
            actor->stage++;
            walk->timer = (rand() & 0x1F) + 1;
        } else {
            walk->timer--;
        }
        break;
    case 2:
        if (actor->animEnd < 0) {
            ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 0, 0);
            actor->speed = 0;
            actor->rise = 0;
            actor->stage++;
        }
    case 3:
        walk->timer--;
        if (walk->timer == 0) {
            actor->stage = 0;
        }
        break;
    case 10:
        turn = ((s16 (*)(void *, void *, s16, s16))Vec_turn_step)(actor->pos, walk->target, actor->angle, actor->turnRate);
        actor->angle = (actor->angle + turn) & 0xFFF;
        if (turn == 0) {
            actor->stage++;
        }
        break;
    case 11:
        if ((u8)((s32 (*)(void *))Actor62_player_block_try)(actor) == 0) {
            break;
        }
    case 15:
        ((void (*)(void *, s16, s16, s16))Obj_move_by_heading)(actor, actor->speed, 0, 0);
        ((void (*)(void *, s32))Actor62_fall_move)(actor, ((s32 (*)(void *))Obj_map_collide)(actor));
        walk->timer--;
        if (walk->timer == 0) {
            actor->stage = 0;
        }
        break;
    case 20:
        turn = ((s16 (*)(s16, s16, s16))Angle_turn_step)(walk->heading, actor->angle, actor->turnRate);
        actor->angle = (actor->angle + turn) & 0xFFF;
        if (turn == 0) {
            actor->stage = 1;
        }
        break;
    }
}

/* Mode 3: waits for the player to come within 300, plays animation 4, then goes to mode 1. */
void Actor62_wait_near(ACTOR62_WORK *actor) {
    u32 distance;
    s32 step;

    distance = Obj_distance(&Player_work, actor);
    step = actor->act;
    actor->player_range = distance;
    switch (step) {                              /* irregular */
    case 0:
        if (distance < 0x12CU) {
            Obj_anim_set(actor, 4, 0);
            actor->anim_wait = 0;
            actor->act += 1;
            return;
        }
        return;
    case 1:
        if (actor->anim_end < 0) {
            Obj_anim_set(actor, 0, 0);
            actor->mode = 1;
            actor->act = 0;
            actor->anim_wait = 0;
        }
        break;
    }
}

extern u16 Game_stage_no;
extern struct PL_WORK2 Player_work;

typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 state, step;
    u8 padA;
    u8 count;
    s8 message;
    u8 padD[0x56 - 0xD];
    s16 angle;
    u8 pad58[0xAC - 0x58];
    u8 action;
} Actor_80108D18;

typedef struct {
    u8 flags;
    u8 pad1[0xBC];
    u8 hold;
} Player_80108D18;

/* Mode 4, talk: shows the message numbered by byte 0xC, waits for it to close, then ends the
 * camera shot and gives the player control back before going to play. In stage 0x12, message 0,
 * when the low byte of Moji_flag is then 0, it takes steps 20 to 22 instead: the actor is hidden,
 * story flag 0x238 is set and the actor is freed. */
void Actor62_talk(Actor_80108D18 *actor) {
    s16 turn = 0;
    Player_80108D18 *player = (Player_80108D18 *)&Player_work;

    switch (actor->step) {
    case 0:
        if (actor->action != 3) {
            ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 0, 0);
            actor->count = 0;
            actor->step++;
        }
    case 1:
        actor->angle = (actor->angle + turn) & 0xFFF;
        if (turn == 0 && ((s32 (*)(void))Camera_in_move)() == 0) {
            ((s32 (*)(s32, s32))MojiTaskExec2)(0, actor->message);
            actor->step++;
        }
        break;
    case 2:
        if (*(s32 *)&Moji_flag & 0x8000000) {
            break;
        }
        if (*(s8 *)&Game_stage_no == 0x12 && actor->message == 0 && !(*(s32 *)&Moji_flag & 0xFF)) {
            actor->step = 0x14;
        } else {
            actor->step++;
        }
        break;
    case 4:
        if (((s32 (*)(void))Camera_in_move)() == 0) {
            player->hold &= ~0x40;
            player->flags |= 2;
            if (actor->action != 3) {
                actor->state = 1;
                actor->step = 0;
            }
        }
        break;
    case 20:
        actor->flags &= ~2;
        actor->step++;
        break;
    case 3:
    case 21:
        ((void (*)(void))Camera_shot_end)();
        actor->step++;
        break;
    case 22:
        if (((s32 (*)(void))Camera_in_move)() == 0) {
            player->hold &= ~0x40;
            ((void (*)(s32))Sce_flag_on)(0x238);
            player->flags |= 2;
            ((void (*)(void *))Actor_free)(actor);
        }
        break;
    }
}

/* Mode 5: goes straight back to play (mode 1, action 0). What sets mode 5 is unknown. */
void Actor62_mode5(BOSS_WORK *work) {
    work->routine = 1;
    work->step = 0;
}

extern s16 Player_heading;
void Vec_map_reflect();

typedef struct { s16 x, y, z, pad; } Vec16_80105F88;
typedef struct { s32 x, y, z, pad; } Vec32_80105F88;

typedef struct {
    u8 pad0[0xC];
    s32 flags;
    u8 pad10[0xC];
    s16 drag, x1E, x20;
    u8 pad22[2];
    Vec16_80105F88 start;
} Work_80105F88;

typedef struct {
    u8 pad0[8];
    u8 state, routine, padA, xB;
    u8 padC[8];
    Vec16_80105F88 pos;
    Vec32_80105F88 fixed;
    Vec16_80105F88 prevPos;
    Vec32_80105F88 prevFixed;
    s16 speed, rise, x48;
    u8 pad4A[0xC];
    s16 angle;
    u8 pad58[0xA7 - 0x58];
    s8 animEnd;
    u8 padA8[4];
    u8 action;
    u8 padAD[0x348 - 0xAD];
    Work_80105F88 work;
} Actor_80105F88;

#define SET_ACTION_80105F88(a, n, f) ((void (*)(void *, s32, s32))Obj_anim_set)(a, n, f)

/* Mode 6, hurt: slides along the player's heading at speed 0x200, slowing by 0x18 each frame and
 * bouncing off walls, until the animation ends; then back to play. It is put back where it was
 * last frame when more than 0x1000 from its start point, and does not move at all while bit 25 of
 * the hit word is set. */
void Actor62_hurt(Actor_80105F88 *actor) {
    Work_80105F88 *work = &actor->work;
    s32 hit;
    s16 speed, drag;

    switch (actor->routine) {
    case 0:
        actor->rise = 0x200;
        actor->speed = 0x200;
        actor->work.drag = 0x18;
        actor->work.x20 = 0;
        actor->work.x1E = 0;
        actor->angle = *(s16 *)&Player_heading;
        SET_ACTION_80105F88(actor, 4, 0);
        actor->xB = 0;
        actor->routine++;
    case 1:
        if (work->flags & 0x2000000) {
            actor->pos = actor->prevPos;
            actor->fixed = actor->prevFixed;
            if (actor->action != 0) {
                SET_ACTION_80105F88(actor, 0, 0);
                actor->xB = 0;
            }
            break;
        }
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, 0, 0);
        hit = ((s32 (*)(void *))Obj_map_collide)(actor);
        if (hit != 0) {
            ((void (*)(void *, s32))Vec_map_reflect)(&actor->speed, hit);
        }
        speed = actor->speed;
        drag = work->drag;
        if (__builtin_abs(speed) <= __builtin_abs(drag)) {
            work->drag = 0;
            actor->speed = 0;
        } else if (speed < 0) {
            actor->speed = speed + drag;
        } else {
            actor->speed = speed - drag;
        }
        if (((s32 (*)(void *, void *))Vec_distance)(&actor->pos, &work->start) > 0x1000) {
            actor->pos = actor->prevPos;
            actor->fixed = actor->prevFixed;
        }
        ((void (*)(void *, s32))Actor62_fall_move)(actor, hit);
        if (actor->animEnd < 0) {
            SET_ACTION_80105F88(actor, 0, 0);
            actor->x48 = 0;
            actor->rise = 0;
            actor->speed = 0;
            actor->state = 1;
            actor->routine = 0;
            actor->xB = 0;
        }
        break;
    }
}
#undef SET_ACTION_80105F88

extern s16 Screen_fade_state;
s32 Pl_control_take_try();
void Pl_control_return();
s32 Talk_start();

typedef struct { s16 x, y, z, pad; } Vec16_80109488;
typedef struct { s32 x, y, z, pad; } Vec32_80109488;

typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 state, routine;
    u8 padA[2];
    s32 xC;
    u8 pad10[4];
    Vec16_80109488 pos;
    Vec32_80109488 fixed;
    u8 pad2C[0x448 - 0x2C];
    u8 x448;
} Player_80109488;

typedef struct {
    u8 pad0[4];
    s16 timer;
    u8 pad6[0x24 - 6];
    Vec16_80109488 start;
} State_80109488;

typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 state, routine;
    u8 padA[0xA];
    Vec16_80109488 pos;
    Vec32_80109488 fixed;
    Vec16_80109488 prevPos;
    Vec32_80109488 prevFixed;
    s16 speed;
    u8 pad46[0x10];
    s16 angle;
    u8 pad58[0x348 - 0x58];
    State_80109488 work;
} Actor_80109488;

/* Mode 7: takes control of the player, shows message 5 after the screen fade, starts above the player and
   runs off; when the message has ended gives control back and sets story flag 0x239. */
void Actor62_run_off(Actor_80109488 *actor) {
    State_80109488 *work = &actor->work;
    Player_80109488 *player = (Player_80109488 *)&Player_work;

    switch (actor->routine) {
    case 0:
        if (((s32 (*)(void *))Pl_control_take_try)(player) != 0) {
            player->state = 3;
            player->routine = 0;
            player->xC = 0;
            actor->routine++;
        }
        break;
    case 1:
        player->x448 = 0x30;
        actor->routine++;
    case 2:
        if (*(s16 *)&Screen_fade_state == 0) {
            ((void (*)(void *, s32, s32, s32))Talk_start)(&actor->pos, 2, 0, 5);
            actor->speed = 0x200;
            actor->angle = 0xA8C;
            actor->flags |= 2;
            work->timer = 0xB4;
            actor->pos = player->pos;
            actor->prevPos = actor->pos;
            work->start = actor->prevPos;
            actor->fixed = player->fixed;
            actor->prevFixed = actor->fixed;
            actor->pos.y -= 0x32;
            actor->routine++;
        }
        break;
    case 3:
        if (--work->timer == 0) {
            actor->routine++;
        }
    case 4:
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, 0, 0);
        ((void (*)(void *, s32))Actor62_fall_move)(actor, ((s32 (*)(void *))Obj_map_collide)(actor));
        if (*(s8 *)&Talk_work == 0) {
            ((void (*)(void *))Pl_control_return)(player);
            player->flags |= 2;
            ((void (*)(s32))Sce_flag_on)(0x239);
            actor->state = 1;
            actor->routine = 0;
        }
        break;
    }
}

/* Updates the turn added to the heading each walking frame: random when the map test hit nothing,
 * +0x10 for hit bits 0x500, reversed for 0xA00, else unchanged. */
void Actor62_turn_rate_set(ACTOR62_WORK *actor, s32 flags) {
    s32 rate = (u16)actor->walk_turn;

    if (flags == 0) {
        rate = (((rand() * *(u16 *)0x1F800002) & 0xF) - 8) * 4;
    } else {
        if (flags & 0x500) {
            rate = 0x10;
        }
        if (flags & 0xA00) {
            rate = -(s16)rate;
        }
    }
    actor->walk_turn = rate;
}

typedef struct { s32 x, y, z; } LookTarget_801093EC;
extern LookTarget_801093EC Actor62_talk_camera_target;
typedef struct { u8 flags; u8 pad1[0xBD - 1]; u8 state; } PlayerHead_801093EC;

/* When the player examines this actor: takes control, hides the player and aims a camera shot at the
   point at 0x180. Returns 1 then. */
s32 Actor62_talk_try(ACTOR62_WORK *actor) {
    ACTOR62_WORK *target = (u8 *)Player_examine_obj;
    PLAYER_WORK *player = (PlayerHead_801093EC *)&Player_work;

    if (target == actor) {
        ((struct { NpcActor *p; } *)&Player_examine_obj)->p = 0;
        player->flags &= 0xFD;
        ((PlayerHead_801093EC *)&Player_work)->state |= 0x40;
        Actor62_talk_camera_target.x = target->head_x;
        Actor62_talk_camera_target.y = target->head_y - 0x20;
        Actor62_talk_camera_target.z = target->head_z;
        Camera_shot_start((void *)&Actor62_talk_camera_target, 0x100, Vec_heading((void *)(&player->x), (void *)(&target->x)) + 0x800, Camera_pitch);
        return 1;
    }
    return 0;
}

/* Lets the actor fall: adds 4 to the fall speed and moves it down, stopping at the floor. Map hit
 * bit 0x1000 puts it on the floor at once. */
void Actor62_fall_move(OBJ_WORK *actor, s32 hit) {
    s32 floor = Obj_ground_height_get(actor);
    s32 speed, y;

    if (!(hit & 0x1000)) {
        speed = (u16)actor->speed_y + 4;
        y = (u16)actor->y + speed;
        actor->y = y;
        actor->speed_y = speed;
        if ((s16)y <= (s16)floor) {
            goto done;
        }
    }
    actor->y = floor;
    actor->speed_y = 0;
done:
    actor->y_fixed = actor->y << 16;
}

/* While the walk keeps hitting the map, counts those frames; past 60 it sets the target heading to
 * about the opposite one and sends the actor to step 20 to turn there. The count is not cleared by
 * frames without a hit. */
void Actor62_wall_turn_try(BOSS_WORK *actor, s32 hit) {
    if (hit) {
        actor->timer++;
        if (actor->timer >= 0x3D) {
            actor->timer = 0;
            /* Flat, left-to-right, constant in the MIDDLE (see LESSONS). */
            actor->targetAngle = (actor->angle + 0x7D0 + (rand() & 0x3F)) & 0xFFF;
            /* Must come LAST: placed first, the `li 0x14` is delay-slot-safe and
             * gets stolen into the guarding bnez, costing a word. */
            actor->step = 0x14;
        }
    }
}

extern struct PL_WORK2 Player_work;
void Obj_anim_set(void *, s32, s32);
s32 Obj_aim_bearing_flags(void *, void *, s16 *, u8 *);
extern ActorVector Player_aim_point;

/* Returns 0 while the actor is held because the player is within 100 and not behind it: puts it back where it
   was last frame and after 61 frames sends it to step 0x14 to turn about. Else returns 1. */
s32 Actor62_player_block_try(NpcActor *actor) {
    u8 hit[16];
    s16 probe[3];
    u8 held;

    if (*(u32 *)((u8 *)actor + 0x350) < 100) {
        *(ActorVector *)((u8 *)actor + 0xC4) = actor->head;
        Player_aim_point = *(ActorVector *)&Player_pos;
        probe[0] = 2;
        probe[1] = 9;
        probe[2] = 4;
        if (!(Obj_aim_bearing_flags(actor, &Player_work, probe, hit) & 0x10)) {
            /* The player is not behind: go back to last frame's position, kept at 0x2C. */
            actor->pos = *(ActorVector *)((u8 *)actor + 0x2C);
            actor->fixed = *(ActorFixed *)((u8 *)actor + 0x34);
            if (actor->action != 0) {
                Obj_anim_set(actor, 0, 0);
                actor->xB = 0;
            } else {
                held = actor->xB + 1;
                actor->xB = held;
                if (held >= 61) {
                    Obj_anim_set(actor, 1, 0);
                    actor->step = 0x14;
                    *(s16 *)((u8 *)actor + 0x34A) = ((u16)actor->rot.y + 0x800) & 0xFFF;
                }
            }
            return 0;
        }
        return 1;
    }
    return 1;
}

extern ScriptState Big_actor05_face_a_script;

s32 Uv_cell_offset(u8, s32, s32, s32);
void Model_part_uv_copy(void *, s32, s32);

/* Restarts the first face-changing script: copies the UV of its first cell onto model part pair
   0x110010. */
void Big_actor05_face_a_set(OBJ_WORK *actor) {
    s32 uv;

    Big_actor05_face_a_script.frame = 0;
    uv = Uv_cell_offset(*Big_actor05_face_a_script.entry, 0x2A, 0x33, 6);
    Model_part_uv_copy(actor->model, 0x110010, uv);
}

extern ScriptState Big_actor05_face_b_script;

/* Restarts the second face-changing script: copies the UV of its first cell onto model part pair
   0x130012. */
void Big_actor05_face_b_set(OBJ_WORK *actor) {
    s32 uv;

    Big_actor05_face_b_script.frame = 0;
    uv = Uv_cell_offset(*Big_actor05_face_b_script.entry, 0x2A, 0x33, 6);
    Model_part_uv_copy(actor->model, 0x130012, uv);
}

typedef struct { s16 value, frames; } Entry_801031F0;

#define FRAMES_801031F0(track) (((Entry_801031F0 *)(track).entry)->frames)

/* One frame of two texture animations (lists of cell and frame count). A negative count jumps back in the
 * list, zero stops, otherwise the cell stays that many frames. */
void Big_actor05_face_anim_step(void *actor) {
    if (FRAMES_801031F0(Big_actor05_face_a_script) != 0) {
        if (FRAMES_801031F0(Big_actor05_face_a_script) < 0) {
            Big_actor05_face_a_script.entry += FRAMES_801031F0(Big_actor05_face_a_script) * 4;
            ((void (*)(void *))Big_actor05_face_a_set)(actor);
        } else if (++Big_actor05_face_a_script.frame == FRAMES_801031F0(Big_actor05_face_a_script)) {
            Big_actor05_face_a_script.entry += 4;
            ((void (*)(void *))Big_actor05_face_a_set)(actor);
        }
    }
    if (FRAMES_801031F0(Big_actor05_face_b_script) != 0) {
        if (FRAMES_801031F0(Big_actor05_face_b_script) < 0) {
            Big_actor05_face_b_script.entry += FRAMES_801031F0(Big_actor05_face_b_script) * 4;
            ((void (*)(void *))Big_actor05_face_b_set)(actor);
        } else if (++Big_actor05_face_b_script.frame == FRAMES_801031F0(Big_actor05_face_b_script)) {
            Big_actor05_face_b_script.entry += 4;
            ((void (*)(void *))Big_actor05_face_b_set)(actor);
        }
    }
}
#undef FRAMES_801031F0

struct SCENE_WORK;
extern struct SCENE_WORK Scene_work;
extern FaceCue *Big_actor05_face_a_cue, *Big_actor05_face_b_cue;
extern u8 *Big_actor05_face_a_tbl[], *Big_actor05_face_b_tbl[];
extern ScriptState Big_actor05_face_a_script, Big_actor05_face_b_script;
void Big_actor05_face_anim_step(void *);

/* When the next cue of either texture animation is due (scene shot and part, and time in the part), starts
 * that list; then steps both animations. A shot byte of 0xFF ends a cue list. */
void Big_actor05_face_cue_step(void *actor) {
    CueScene *scene = (CueScene *)&Scene_work;

    if (*(u8 *)&Big_actor05_face_a_cue->scene != 0xFF && Big_actor05_face_a_cue->scene == scene->scene &&
        Big_actor05_face_a_cue->time == scene->time) {
        Big_actor05_face_a_script.entry = Big_actor05_face_a_tbl[Big_actor05_face_a_cue->frames];
        Big_actor05_face_a_set(actor);
        Big_actor05_face_a_cue++;
    }
    if (*(u8 *)&Big_actor05_face_b_cue->scene != 0xFF && Big_actor05_face_b_cue->scene == scene->scene &&
        Big_actor05_face_b_cue->time == scene->time) {
        Big_actor05_face_b_script.entry = Big_actor05_face_b_tbl[Big_actor05_face_b_cue->frames];
        Big_actor05_face_b_set(actor);
        Big_actor05_face_b_cue++;
    }
    Big_actor05_face_anim_step(actor);
}

extern u8 Scene_no;
extern FaceCue Big_actor05_scene48_face_a_cue_tbl;
extern FaceCue Big_actor05_scene48_face_b_cue_tbl;
extern FaceCue Big_actor05_face_a_cue_tbl;
extern FaceCue Big_actor05_face_b_cue_tbl;

/* Init: loads the model and picks the two face cue lists, one pair for scene 0x48 and another
   otherwise. */
void Big_actor05_init(OBJ_WORK *actor) {
    actor->flags |= 2;
    Obj_model_set((s32)actor, 0);
    if (Scene_no == 0x48) {
        Big_actor05_face_a_cue = &Big_actor05_scene48_face_a_cue_tbl;
        Big_actor05_face_b_cue = &Big_actor05_scene48_face_b_cue_tbl;
    } else {
        Big_actor05_face_a_cue = &Big_actor05_face_a_cue_tbl;
        Big_actor05_face_b_cue = &Big_actor05_face_b_cue_tbl;
    }
    *(s32 *)&actor->scale_x = 0x2000200;
    *(s32 *)&actor->scale_z = 0x42100200;
    actor->mode++;
}

/* Action 0: starts animation 16 once. */
void Big_actor05_act_anim16(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 16, 0);
        actor->step++;
    }
}

/* Action: starts animation 17 once. */
void Big_actor05_act_anim17(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 17, 0);
        actor->step++;
    }
}

/* On the first step starts animation 18; after that does nothing. */
void Big_actor05_act_anim18(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 18, 0);
        actor->step++;
    }
}

/* Starts animation 19 once and lets it run. */
void Big_actor05_act_anim19(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 19, 0);
        actor->step++;
    }
}

extern s32 (*Big_actor05_act_tbl[])();

/* One frame: runs the action of byte 9, rounds the position and steps the animation unless byte 0xD
   is set, then updates the two face tracks. */
void Big_actor05_play(OBJ_WORK *actor) {
    Big_actor05_act_tbl[actor->act]();
    if ((s8)actor->xD == 0) {
        Vec_fixed_to_short(&actor->x_fixed, &actor->x);
        Obj_anim_step(actor);
    }
    Big_actor05_face_cue_step(actor);
}

/* Entry: init on the first frame, then the frame of play, then the shadow. */
void Big_actor05_main(OBJ_WORK *actor) {
    if (actor->mode == 0) {
        Big_actor05_init(actor);
    }
    Big_actor05_play(actor);
    Shadow_queue_obj((UpdateActor *) actor, 0x32, 0x2AB, 0);
}

extern s32 (*Big_actor06_r1_mode_tbl[])();

/* Entry: runs the mode of byte 8, then copies cell 0 onto both face part pairs every frame. */
void Big_actor06_r1_main(OBJ_WORK *actor) {
    Big_actor06_r1_mode_tbl[actor->mode]();
    Model_part_uv_copy(actor->model, 0x110010, Uv_cell_offset(0U, 0x33, 0x37, 5));
    Model_part_uv_copy(actor->model, 0x130012, Uv_cell_offset(0U, 0x33, 0x37, 5));
}

extern s32 Big_actor06_r1_examine_box;

/* Mode 0: clears turn and speeds, keeps the starting heading at 0x4EA, sets the talk flags at 0x4E0 to
   2 (may be examined) and starts animation 0. */
void Big_actor06_r1_init(BIG_ACTOR06_R1_WORK *actor) {
    actor->talk_flags = 2;
    actor->examine_box = &Big_actor06_r1_examine_box;
    actor->pitch = 0;
    actor->roll = 0;
    actor->speed_x = 0;
    actor->speed_z = 0;
    actor->life = 0;
    actor->life_max = 0;
    actor->life_before = 0;
    actor->body_box = 0;
    actor->act = 0;
    actor->flags = (u8) (actor->flags | 2);
    actor->start_heading = (u16) (u16)actor->heading;
    Obj_model_set((s32) actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x42100200;
    Obj_anim_set(actor, 0, 0);
    actor->mode++;
}

/* Mode 1: starts a talk if examined, runs the action of byte 9, then animates, draws the shadow and
   (unless talk flag 4 is set) queues the actor for the test against solid objects. */
void Big_actor06_r1_play(UpdateActor *actor) {
    extern s32 (*Big_actor06_r1_act_tbl[])();
    void Big_actor06_r1_talk_try();
    u16 *talk_flags;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    talk_flags = (u16 *)((u8 *)actor + 0x4E0);
    if (*talk_flags & 2) {
        Big_actor06_r1_talk_try(actor);
    }
    Big_actor06_r1_act_tbl[actor->step](actor);
    if (actor->prevAction != actor->action) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x32, 0x2AB, 0);
    }
    if (!(*talk_flags & 4)) {
        Obj_solid_add(actor, 1, -1, 0);
    }
}

void Big_actor_free();

/* Mode 2: gives the slot back with Big_actor_free. That is right for a big actor only: for a record of the
   smaller actor pool it clears the in-use byte but marks no slot, so the slot stays taken until the whole pool
   is freed or cleared. */
void Big_actor06_r1_free(void) {
    Big_actor_free();
}

/* Runs the step routine picked by byte 0xA. */
void Big_actor06_r1_act_wait(OBJ_WORK *work) {
    Big_actor06_r1_act_wait_step_tbl[work->step](work);
}

/* Wait step 0: animation 0 and a random wait of 30 to 150 frames at 0x4E8. */
void Big_actor06_r1_act_wait_set(BIG_ACTOR06_R1_WORK *arg0) {
    extern u8 Big_actor06_r1_wait_time_tbl[];
    BIG_ACTOR06_R1_WORK *actor = arg0;

    actor->anim_no = 0;
    actor->wait_timer = Big_actor06_r1_wait_time_tbl[rand() & 0xF];
    actor->step++;
}

/* Wait step 1: counts the wait down, then starts animation 9 and goes to the next step. */
void Big_actor06_r1_act_wait_count(BIG_ACTOR06_R1_WORK *actor) {
    u16 wait;

    wait = (u16)actor->wait_timer - 1;
    actor->wait_timer = wait;
    if ((wait << 0x10) == 0) {
        actor->anim_no = 9;
        actor->step++;
    }
}

/* Standing, step 3: when the animation ends, starts again at step 0. */
void Big_actor06_r1_act_wait_restart(OBJ_WORK *actor) {
    if (actor->anim_end < 0) {
        actor->step = 0;
    }
}

/* Action 1, the talk: runs the step of byte 0x4E3. */
void Big_actor06_r1_act_talk(BIG_ACTOR06_R1_WORK *actor) {
    Big_actor06_r1_act_talk_step_tbl[actor->talk_step](actor);
}

/* Talk step 0: keeps the heading and animation, sets the turn speed to an eighth of the angle to the
   player and asks for the message of the actor. */
void Big_actor06_r1_talk_start(NpcActor *actor) {
    NpcTalkState *state = (NpcTalkState *)((u8 *)actor + 0x4E0);
    u8 old_anim = actor->action;

    actor->action = 0;
    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = old_anim;
    state->turnRate = NPC_ABS(((s32 (*)(ActorVector *, void *, s16, s16))Vec_turn_step)(&actor->pos, &Player_pos, actor->rot.y, 0x800)) >> 3;
    Talk_start(&actor->pos, 0, 0, actor->voice);
}

/* Talk step 1: turns toward the player; message flag 0x200000 starts animation 9 and step 2. When the
   talk is over goes to step 3. */
void Big_actor06_r1_talk_turn(BIG_ACTOR06_R1_WORK *actor) {
    extern s8 Talk_work[];
    extern u8 Moji_flag[8];
    s16 Vec_turn_step(void *, void *, s16, s16);
    s32 turn;

    turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->x, &Player_pos, actor->heading, actor->turn_speed);
    ((u16 *)actor)[0x56 / 2] = (((u16 *)actor)[0x56 / 2] + turn) & 0xFFF;
    if (*(s32 *)Moji_flag & 0x200000) {
        actor->anim_no = 9;
        actor->talk_step++;
    }
    if (Talk_work[0] == 0) {
        actor->talk_step = 3;
        actor->anim_no = 0;
        actor->talk_flags &= 0xFFFB;
    }
}

/* Talk step 2: keeps turning toward the player until animation 9 ends, then returns to step 1. When
   the talk is over goes to step 3. */
void Big_actor06_r1_talk_anim(BIG_ACTOR06_R1_WORK *actor) {
    actor->heading = (s16) (((u16) actor->heading + Vec_turn_step(&actor->x, &Player_pos, actor->heading, actor->turn_speed)) & 0xFFF);
    if (actor->anim_end < 0) {
        actor->anim_no = 0;
        actor->talk_step--;
    }
    if (*Talk_work == 0) {
        actor->talk_step = 3U;
        actor->anim_no = 0;
        actor->talk_flags = (u16) (actor->talk_flags & 0xFFFB);
    }
}

s32 Sce_flag_test(s32);

/* Talk step 3: turns back to the kept heading; then (or at once with flag 0x4E) restores the kept
   animation and allows another talk. It writes action 1 again, so the actor stays in this step and does
   not go back to its random waits. */
void Big_actor06_r1_talk_turn_back(BIG_ACTOR06_R1_WORK *actor) {
    s16 turn;

    turn = Angle_turn_step(actor->return_heading, actor->heading, actor->turn_speed);
    if (((turn << 0x10) == 0) || (Sce_flag_test(0x4E) != 0)) {
        actor->act = 1;
        actor->anim_no = (u8) actor->return_anim_no;
        actor->talk_flags = (u16) (actor->talk_flags | 2);
        return;
    }
    actor->heading = (s16) (((u16) actor->heading + turn) & 0xFFF);
}

/* If the player examines this actor, starts the talk action (byte 9 = 1, step 0 of byte 0x4E3). */
void Big_actor06_r1_talk_try(BIG_ACTOR06_R1_WORK *actor) {
    BIG_ACTOR06_R1_WORK *talking = Player_examine_obj;

    if (talking == actor) {
        talking->act = 1;
        talking->talk_step = 0;
        talking->talk_flags = (talking->talk_flags | 4) & 0xFFFD;
    }
}

extern ScriptState Big_actor06_face_a_script;

/* Restarts the first face-changing script: copies the UV of its first cell onto model part pair
   0x110010. */
void Big_actor06_face_a_set(OBJ_WORK *actor) {
    s32 uv;

    Big_actor06_face_a_script.frame = 0;
    uv = Uv_cell_offset(*Big_actor06_face_a_script.entry, 0x33, 0x37, 5);
    Model_part_uv_copy(actor->model, 0x110010, uv);
}

extern ScriptState Big_actor06_face_b_script;

/* Restarts the second face-changing script: copies the UV of its first cell onto model part pair
   0x130012. */
void Big_actor06_face_b_set(OBJ_WORK *actor) {
    s32 uv;

    Big_actor06_face_b_script.frame = 0;
    uv = Uv_cell_offset(*Big_actor06_face_b_script.entry, 0x33, 0x37, 5);
    Model_part_uv_copy(actor->model, 0x130012, uv);
}

typedef struct { s16 value, frames; } Entry_80103C6C;

#define FRAMES_80103C6C(track) (((Entry_80103C6C *)(track).entry)->frames)

/* One frame of two texture animations (lists of cell and frame count). A negative count jumps back in the
 * list, zero stops, otherwise the cell stays that many frames. */
void Big_actor06_face_anim_step(void *actor) {
    if (FRAMES_80103C6C(Big_actor06_face_a_script) != 0) {
        if (FRAMES_80103C6C(Big_actor06_face_a_script) < 0) {
            Big_actor06_face_a_script.entry += FRAMES_80103C6C(Big_actor06_face_a_script) * 4;
            ((void (*)(void *))Big_actor06_face_a_set)(actor);
        } else if (++Big_actor06_face_a_script.frame == FRAMES_80103C6C(Big_actor06_face_a_script)) {
            Big_actor06_face_a_script.entry += 4;
            ((void (*)(void *))Big_actor06_face_a_set)(actor);
        }
    }
    if (FRAMES_80103C6C(Big_actor06_face_b_script) != 0) {
        if (FRAMES_80103C6C(Big_actor06_face_b_script) < 0) {
            Big_actor06_face_b_script.entry += FRAMES_80103C6C(Big_actor06_face_b_script) * 4;
            ((void (*)(void *))Big_actor06_face_b_set)(actor);
        } else if (++Big_actor06_face_b_script.frame == FRAMES_80103C6C(Big_actor06_face_b_script)) {
            Big_actor06_face_b_script.entry += 4;
            ((void (*)(void *))Big_actor06_face_b_set)(actor);
        }
    }
}
#undef FRAMES_80103C6C

struct SCENE_WORK;
extern struct SCENE_WORK Scene_work;
extern FaceCue *Big_actor06_face_a_cue, *Big_actor06_face_b_cue;
extern u8 *Big_actor06_face_a_tbl[], *Big_actor06_face_b_tbl[];
extern ScriptState Big_actor06_face_a_script, Big_actor06_face_b_script;
void Big_actor06_face_anim_step(void *);

/* When the next cue of either texture animation is due (scene shot and part, and time in the part), starts
 * that list; then steps both animations. A shot byte of 0xFF ends a cue list. */
void Big_actor06_face_cue_step(void *actor) {
    CueScene *scene = (CueScene *)&Scene_work;

    if (*(u8 *)&Big_actor06_face_a_cue->scene != 0xFF && Big_actor06_face_a_cue->scene == scene->scene &&
        Big_actor06_face_a_cue->time == scene->time) {
        Big_actor06_face_a_script.entry = Big_actor06_face_a_tbl[Big_actor06_face_a_cue->frames];
        Big_actor06_face_a_set(actor);
        Big_actor06_face_a_cue++;
    }
    if (*(u8 *)&Big_actor06_face_b_cue->scene != 0xFF && Big_actor06_face_b_cue->scene == scene->scene &&
        Big_actor06_face_b_cue->time == scene->time) {
        Big_actor06_face_b_script.entry = Big_actor06_face_b_tbl[Big_actor06_face_b_cue->frames];
        Big_actor06_face_b_set(actor);
        Big_actor06_face_b_cue++;
    }
    Big_actor06_face_anim_step(actor);
}

extern FaceCue Big_actor06_face_a_cue_tbl_1;
extern FaceCue Big_actor06_face_b_cue_tbl_1;
extern FaceCue Big_actor06_face_a_cue_tbl_2;
extern FaceCue Big_actor06_face_b_cue_tbl_2;

/* Init: loads the model and picks the two face cue lists, one pair for scene 0x48 and another
   otherwise. */
void Big_actor06_init(actor)
    u8 *actor;
{
    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    if (Scene_no == 0x48) {
        Big_actor06_face_a_cue = &Big_actor06_face_a_cue_tbl_1;
        Big_actor06_face_b_cue = &Big_actor06_face_b_cue_tbl_1;
    } else {
        Big_actor06_face_a_cue = &Big_actor06_face_a_cue_tbl_2;
        Big_actor06_face_b_cue = &Big_actor06_face_b_cue_tbl_2;
    }
    *(s32 *)&((OBJ_WORK *)actor)->scale_x = 0x2000200;
    *(s32 *)&((OBJ_WORK *)actor)->scale_z = 0x42100200;
    actor[8]++;
}

/* On the first step starts animation 1; after that does nothing. */
void Big_actor06_act_anim1(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 1, 0);
        actor->step++;
    }
}

/* Action 1: starts animation 2 once and moves forward 0x3D every frame. */
void Big_actor06_act_walk(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 2, 0);
        actor->step++;
    }
    Obj_move_by_heading(actor, 0x3D, 0, 0);
}

/* On the first step, starts animation 3 and advances. */
void Big_actor06_act_anim3(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 3, 0);
        actor->step++;
    }
}

/* On the first step, starts animation 4 and advances. */
void Big_actor06_act_anim4(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 4, 0);
        actor->step++;
    }
}

/* On the first step starts animation 5; after that does nothing. */
void Big_actor06_act_anim5(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 5, 0);
        actor->step++;
    }
}

RODATA_FILE(06);
typedef struct {
    /* 0x00 */ u8 pad00[0xA];
    /* 0x0A */ u8 phase;
    /* 0x0B */ u8 pad0B;
    /* 0x0C */ s8 timer;
    /* 0x0D */ u8 pad0D[0xF];
    /* 0x1C */ s32 fixedX;
    /* 0x20 */ s32 fixedY;
    /* 0x24 */ s32 fixedZ;
    /* 0x28 */ u8 pad28[0x2E];
    /* 0x56 */ s16 angle;
    /* 0x58 */ u8 pad58[0x40];
    /* 0x98 */ u8 *animFrame;
} Actor_80109988;

/* Action by step: animation 7; step 1 waits for something else to advance it; drifts in x and y for 80
   frames; turns a quarter in animation 8; from animation byte 0x11 moves along -z for 22 frames. */
void Big_actor06_act_path(Actor_80109988 *actor) {
    switch (actor->phase) {
    case 0:
        Obj_anim_set(actor, 7, 0);
        actor->timer = 0x50;
        actor->phase++;
        break;
    case 1:
        break;
    case 2:
        actor->fixedX += 0x3AEE;
        actor->fixedY += 0x39DCC;
        if (--actor->timer == 0) {
            actor->phase++;
        }
        break;
    case 3:
        Obj_anim_set(actor, 8, 0);
        actor->angle -= 0x400;
        actor->phase++;
        break;
    case 4:
        if (*actor->animFrame == 0x11) {
            actor->timer = 0x16;
            actor->phase++;
        }
        break;
    case 5:
        if (--actor->timer == 0) {
            actor->phase++;
        }
        actor->fixedZ += -0x32000;
        break;
    case 6:
        break;
    }
}

/* On the first step starts animation 6; after that does nothing. */
void Big_actor06_act_anim6(OBJ_WORK *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 6, 0);
        actor->step++;
    }
}

extern s32 (*Big_actor06_act_tbl[])();

/* One frame: runs the action of byte 9, rounds the position and steps the animation unless byte 0xD
   is set, then updates the two face tracks. */
void Big_actor06_play(OBJ_WORK *actor) {
    Big_actor06_act_tbl[actor->act]();
    if ((s8)actor->xD == 0) {
        Vec_fixed_to_short(&actor->x_fixed, &actor->x);
        Obj_anim_step(actor);
    }
    Big_actor06_face_cue_step(actor);
}

void Big_actor06_init();

/* Entry: init on the first frame, then the frame of play; draws the shadow except in actions 0 and 5. */
void Big_actor06_main(OBJ_WORK *actor) {
    u8 action;

    if (actor->mode == 0) {
        Big_actor06_init();
    }
    Big_actor06_play(actor);
    action = actor->act;
    if ((action != 0) && (action != 5)) {
        Shadow_queue_obj((UpdateActor *) actor, 0x32, 0x2AB, 0);
    }
}

/* Runs the routine for the variant byte. */
void Shot11_main(SHOT_WORK *obj) {
    Shot11_variant_tbl[obj->variant](obj);
}

/* Save the pose, run the routine, rebuild the scale matrix, copy the position and apply flags. */
extern void (*Shot11_path_mode_tbl[])();
void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, s32 *);

/* Variant 0 of shot kind 0x11 (the one that drives a path): keeps the last place and angles, runs the
 * mode, builds the matrix at 1/8 size, then by bits 0 and 1 of byte 0 adds it to the solid objects and
 * draws a shadow. */
void Shot11_path_main(SHOT11_WORK *shot) {
    s32 scale[3];

    *(ActorVec16 *)&shot->prev_x = *(ActorVec16 *)&shot->x;
    *(ActorVec32 *)&shot->prev_x_fixed = *(ActorVec32 *)&shot->x_fixed;
    *(ActorVec16 *)&shot->prev_pitch = *(ActorVec16 *)&shot->pitch;
    Shot11_path_mode_tbl[shot->mode](shot);
    RotMatrixYXZ(&shot->pitch, &shot->matrix[0]);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(&shot->matrix[0], scale);
    *(ActorVec16 *)&shot->model_pos[0] = *(ActorVec16 *)&shot->x;
    if (shot->flags & 1) {
        Obj_solid_add(shot, 1, -1, 0x01000008);
    }
    if (shot->flags & 2) {
        Shadow_queue_obj(shot, 0x104, 0x200, 1);
    }
}

extern u8 Shot11_body_box[];
extern u8 Shot11_examine_box[];
void Shot11_path_play(SHOT11_WORK *);

typedef struct { u8 b[8]; } Bytes8_80110D70;

/* Part of the init below: sets top speed, animation and box pointers, mode 1 and grey tint, marks all
   four places blocked and runs the play routine once. The name says fade, but nothing fades. */
static inline void StartFade_80110D70(u8 *p) {
    ((SHOT11_WORK *)p)->life = 0x400;
    ((SHOT11_WORK *)p)->body_box = Shot11_body_box;
    ((SHOT11_WORK *)p)->examine_box = Shot11_examine_box;
    ((SHOT11_WORK *)p)->mode = 1;
    ((SHOT11_WORK *)p)->act = 0;
    ((SHOT11_WORK *)p)->model_color = 0x808080;
    ((SHOT11_WORK *)p)->state.blocked_bits = 0xF;
    ((SHOT11_WORK *)p)->state.xEF[0] = 0;
    ((SHOT11_WORK *)p)->state.low_life_warned = 0;
    ((SHOT11_WORK *)p)->state.hint_shown = 0;
    ((SHOT11_WORK *)p)->state.hint_no = 0;
    Shot11_path_play(p);
}

/* Init of the path driver: zeroes its turn and speed, takes a model, starts at path point 1 with
   top speed 0x140; sets the hit box, life 0x400, mode 1 and all four places blocked, then runs
   the play routine once (the inline helper's "fade" is not what it does). */
void Shot11_path_init(SHOT11_WORK *actor) {
    s32 scale[4];

    *(Bytes8_80110D70 *)&actor->model_pos[0] = *(Bytes8_80110D70 *)&actor->x;
    actor->pitch = 0;
    actor->heading = 0;
    actor->roll = 0;
    *(s32 *)&actor->speed_x = 0;
    *(s32 *)&actor->speed_z = 0;
    *(s32 *)&actor->turn_a = 0;
    actor->unk_70 = 0;
    *(s32 *)&actor->airborne = 0;
    actor->accel_x = 2;
    Obj_model_set((s32)actor, 0);
    actor->state.path_point = 1;
    actor->state.speed_top = 0x140;
    RotMatrixYXZ(&actor->pitch, &actor->matrix[0]);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(&actor->matrix[0], scale);
    StartFade_80110D70(actor);
}

#include "stage_player_hold.h"

extern s16 Player_life;
extern u16 Player_life_max;
extern void (*Shot11_path_act_tbl[])();
extern u8 Shot11_hint_tbl[];

/* Mode 1 of the path variant, only while byte 0xC is 0: runs the action, then speaks. Message 0x15
 * once when the player's life is under half; a list of three hints, one each time player byte 0x71
 * turns negative; and when the player examines it, message 0x13 with input off, then mode 3. */
void Shot11_path_play(SHOT11_WORK *arg) {
    SHOT11_WORK *shot = arg;
    SHOT11_STATE *work = &shot->state;
    PlayerHold *player = (PlayerHold *)&Player_work;
    u8 hint;

    if ((s8)shot->xC != 0) {
        return;
    }
    Shot11_blocked_update(shot);
    Shot11_path_act_tbl[shot->act](shot);
    if (shot->state.low_life_warned == 0 && Player_life < (s16)Player_life_max / 2 && !(*(s32 *)&Moji_flag & 0x08000000)) {
        MojiTaskExec2(0, 0x15);
        shot->state.low_life_warned = 1;
    }
    if (work->hint_shown != 0 && player->flags71 >= 0) {
        work->hint_shown = 0;
    }
    if (player->flags71 < 0 && work->hint_shown == 0 && !(*(s32 *)&Moji_flag & 0x08000000)) {
        MojiTaskExec2(0, Shot11_hint_tbl[work->hint_no]);
        hint = work->hint_no;
        work->hint_shown = 1;
        if (hint != 2) {
            work->hint_no = hint + 1;
        }
    }
    if (player->held == shot) {
        player->held = 0;
        if (!(*(s32 *)&Moji_flag & 0x08000000)) {
            player->flagsBD |= 0x40;
            Pl_control_take_try(player);
            MojiTaskExec2(0, 0x13);
            shot->mode = 3;
            shot->act = 0;
        }
    }
}

/* Mode 2: gives the shot's slot back. */
void Shot11_path_free(void) {
    Shot_free();
}

extern s16 Area_change_pos;
extern s16 Area_change_pos_y;
extern s16 Area_change_pos_z;
extern s16 Area_change_heading;
extern s8 Area_change_state;
extern s8 Area_change_pos_from_list;
extern s8 Area_change_stage_no;
extern s8 Area_change_area_no;
extern u8 Area_change_fade_in;
extern u8 Area_change_fade_out;
extern u8 Game_exit_stage_no, Game_exit_area_no;

typedef struct {
    u8 pad0[9];
    u8 step;
} Actor_8010A074;

/* Mode 3 of the path driver, once no message is up: starts fade 0xA, asks for a change to stage 3
   area 1 and, when that has gone through and the fade is over, calls Pl_control_return on the player. */
void Shot11_path_leave(void *arg) {
#define actor ((Actor_8010A074 *)arg)

    if (*(s32 *)&Moji_flag & 0x08000000) {
        return;
    }
    if (actor->step == 0) {
        ((void (*)(s32))Screen_fade_start)(0xA);
        actor->step++;
    } else if (actor->step == 1) {
        *(s8 *)&Area_change_state = 1;
        *(s8 *)&Area_change_stage_no = 3;
        *(s8 *)&Area_change_area_no = 1;
        *(s8 *)&Area_change_pos_from_list = 0;
        *(s16 *)&Area_change_pos = -0xCA0;
        *(s16 *)&Area_change_pos_y = -1;
        *(s16 *)&Area_change_pos_z = 0x600;
        *(s16 *)&Area_change_heading = 0xC00;
        *(u8 *)&Area_change_fade_out = 0xFF;
        *(s8 *)&Area_change_fade_in = 2;
        *(s8 *)&Game_exit_stage_no = 3;
        *(s8 *)&Game_exit_area_no = 1;
        actor->step++;
    } else if (*(s8 *)&Area_change_state == 2 && *(s16 *)&Screen_fade_state == 0) {
        *(s8 *)&Area_change_state += 1;
        ((void (*)(void *))Pl_control_return)(&Player_work);
    }
}
#undef actor

extern PathPoint Shot11_path_tbl[];

s32 Vec_distance(PathPoint *from, PathPoint *to);

/* Path action: turns at once to face the next path point, stores the length of that stretch and
   starts driving (action 1). */
void Shot11_path_act_aim(PathActor *actor) {
    actor->angle = Vec_heading(&actor->pos, &Shot11_path_tbl[actor->pathIndex]) & 0xFFF;
    actor->step = 1;
    actor->remaining = actor->distance =
        Vec_distance(&Shot11_path_tbl[actor->pathIndex - 1], &Shot11_path_tbl[actor->pathIndex]);
}

void Shot11_block_break_try(BOSS_WORK *work);
/* Action 1 of the path variant: speeds up to the value at 0xEA, moves and breaks what block it hits.
 * When the distance to the path point grows again the point is passed: take the next one and go to
 * action 2 to turn to it, or to action 3 at point 0xD. */
void Shot11_path_act_drive(SHOT11_WORK *shot) {
    s16 speed;
    s32 distance;
    s32 angle;
    s32 turnGap;

    speed = shot->speed_x;
    if (speed != shot->state.speed_top) {
        shot->speed_x = speed + (u16)shot->accel_x;
    }
    ((void (*)(void *, s32, s32, s32)) Obj_move_by_heading)(shot, shot->speed_x, 0, 0);
    ((void (*)(void *)) Shot11_block_break_try)(shot);
    shot->state.prev_point_distance = shot->state.point_distance;
    distance = ((s32 (*)(void *, void *)) Vec_distance)((void *) (&shot->x), ((u8 *) Shot11_path_tbl + shot->state.path_point * 8));
    shot->state.point_distance = distance;
    if (shot->state.prev_point_distance < distance) {
        if (++shot->state.path_point == 0xD) {
            shot->act = 3;
            shot->accel_x = 0x200;
            ((void (*)(s32, void *)) Sound_call2)(0x180, (s16 *) (&shot->x));
        } else {
            shot->act = 2;
            angle = ((s32 (*)(void *, void *)) Vec_heading)((s16 *) (&shot->x), ((u8 *) Shot11_path_tbl + shot->state.path_point * 8)) & 0xFFF;
            shot->state.goal_heading = angle;
            turnGap = __builtin_abs(shot->heading - angle) & 0xFFF;
            shot->state.heading_gap = turnGap;
            if (turnGap >= 0x800) {
                shot->state.heading_gap = 0x1000 - turnGap;
            }
            shot->state.half_heading_gap = shot->state.heading_gap / 2;
        }
    }
}

typedef struct {
    u8 pad0[0x18];
    s16 heading;
    s16 limit, reach;
    u8 pad1E[2];
    u8 point;
} Patrol_80109974;

typedef struct {
    u8 pad0[9];
    u8 stage;
    u8 padA[0xA];
    s16 pos[4];
    u8 pad1C[0x44 - 0x1C];
    s16 speed;
    u8 pad46[6];
    s16 accel;
    u8 pad4E[8];
    s16 angle;
    u8 pad58[0xCC - 0x58];
    Patrol_80109974 patrol;
} Actor_80109974;

#define ABS_80109974(x) __builtin_abs(x)
#define ARRIVE_80109974() \
    actor->angle = actor->patrol.heading; \
    actor->stage = 3; \
    Shot11_path_act_point(actor)

/* Path action: turns toward the new heading 0x14 a frame, the short way round, while driving on;
   on arrival it runs action 3. It compares the whole turn with half of it and neither changes here,
   so it slows down through any turn above 0 (possibly a fault of the original).
   The arrival is written out in all four arms and the frame has 40 unused bytes: both for the match. */
void Shot11_path_act_turn(Actor_80109974 *actor) {
    Patrol_80109974 *patrol = &actor->patrol;

    if (ABS_80109974(actor->angle - actor->patrol.heading) >= 0x800) {
        if (actor->patrol.heading < actor->angle) {
            actor->angle = (actor->angle + 0x14) & 0xFFF;
            if (ABS_80109974(actor->angle - actor->patrol.heading) < 0x800 && actor->angle >= actor->patrol.heading) {
                ARRIVE_80109974();
            }
        } else {
            actor->angle = (actor->angle - 0x14) & 0xFFF;
            if (ABS_80109974(actor->angle - actor->patrol.heading) < 0x800 && actor->patrol.heading >= actor->angle) {
                ARRIVE_80109974();
            }
        }
    } else {
        if (actor->patrol.heading < actor->angle) {
            actor->angle = (actor->angle - 0x14) & 0xFFF;
            if (actor->patrol.heading >= actor->angle) {
                ARRIVE_80109974();
            }
        } else {
            actor->angle = (actor->angle + 0x14) & 0xFFF;
            if (actor->angle >= actor->patrol.heading) {
                ARRIVE_80109974();
            }
        }
    }
    if (patrol->limit > patrol->reach) {
        actor->speed -= actor->accel;
    } else {
        actor->speed += actor->accel;
    }
    Obj_move_by_heading(actor, actor->speed, 0, 0);
    Shot11_block_break_try(actor);
    patrol->heading = Vec_heading(actor->pos, &Shot11_path_tbl[patrol->point]) & 0xFFF;
}
#undef ABS_80109974
#undef ARRIVE_80109974

RODATA_FILE(07);
extern u8 Game_exit_stage_no, Game_exit_area_no;
void Cd_xa_seek(s32);

/* A point of the path. The table starts one point before the path itself. */
typedef struct {
    s16 x, y, z, pad;
} PathPoint_80123A20;
extern PathPoint_80123A20 Shot11_path_point_prev_tbl[];

/* The part of the actor that follows the scripted path, at actor + 0xCC. */
typedef struct {
    u8 pad0[0x10];
    s32 distance, remaining;
    u8 pad18[0x20 - 0x18];
    u8 pathIndex;
    s8 wait;
    u8 blocked; /* one bit for each place on the path where it has to wait */
    u8 warned;
} PathScript_80123A20;

typedef struct {
    u8 pad0[3];
    u8 x3;
    u8 pad4[4];
    u8 routine, step, stage;
    u8 padB[0x14 - 0xB];
    PathPoint_80123A20 pos;
    u8 pad1C[0x44 - 0x1C];
    s16 speed;
    u8 pad46[0x4C - 0x46];
    s16 slowdown;
    u8 pad4E[0xCC - 0x4E];
    PathScript_80123A20 script;
} ScriptedActor_80123A20;

#define TALKING_80123A20 (*(s32 *)&Moji_flag & 0x08000000)

/* Waits at a path point while its bit is set, sounding the horn once, and
   moves on to the next point as soon as it is clear. */
#define WAIT_WHILE_BLOCKED_80123A20(bit) \
    if (!(script->blocked & (bit))) { \
        actor->stage++; \
    } else { \
        if (script->warned == 0) { \
            Sound_call2(0x17D, (void *)&actor->pos); \
            script->warned = 1; \
        } \
        actor->speed = 0; \
    } \
    if (actor->stage != 0) { \
        actor->step = 0; \
        if (actor->speed == 0) { \
            Sound_call2(0x17C, (void *)&actor->pos); \
        } \
        script->warned = 0; \
        Shot11_path_act_aim((void *)actor); \
        actor->stage = 0

/* Path action at a path point: points 5 7 and 10 wait while that place is blocked, 2 shows messages
   around a wait, 12 talks, backs up and then charges at top speed 0x400, and after point 13 it brakes to a
   stop, becomes variant 1 and sets the game-exit stage and area. Others just drive on.
   The three waits are written out three times for the match. */
void Shot11_path_act_point(ScriptedActor_80123A20 *actor) {
    PathScript_80123A20 *script = &actor->script;

    switch (actor->script.pathIndex) {
    case 2:
        if (actor->stage == 0) {
            if (!TALKING_80123A20) {
                MojiTaskExec2(0, 0x17);
                actor->speed = 0;
                actor->stage++;
            }
        } else if (actor->stage == 1) {
            if (!(script->blocked & 1) && !TALKING_80123A20) {
                actor->stage++;
                Cd_xa_seek(0x140006);
            }
        } else if (actor->stage == 2) {
            MojiTaskExec2(0, 0x16);
            actor->stage++;
        } else if (actor->stage == 3) {
            if (!TALKING_80123A20) {
                actor->step = 0;
                Sound_call2(0x17C, (void *)&actor->pos);
                actor->speed = 0;
                Shot11_path_act_aim((void *)actor);
                actor->stage = 0;
            }
        }
        break;
    case 5:
        WAIT_WHILE_BLOCKED_80123A20(2);
        }
        break;
    case 7:
        WAIT_WHILE_BLOCKED_80123A20(4);
        }
        break;
    case 10:
        WAIT_WHILE_BLOCKED_80123A20(8);
            Cd_xa_seek(0x140009);
        }
        break;
    case 12:
        if (actor->stage == 0) {
            if (script->warned == 0) {
                Sound_call2(0x17D, (void *)&actor->pos);
                script->warned = 1;
            }
            if (!TALKING_80123A20) {
                actor->stage++;
                MojiTaskExec2(0, 0x18);
                script->remaining = script->distance =
                    Vec_distance((void *)&Shot11_path_point_prev_tbl[script->pathIndex], (void *)&Shot11_path_point_prev_tbl[script->pathIndex + 2]);
                actor->speed = 0;
            }
        } else if (actor->stage == 1) {
            if (!TALKING_80123A20) {
                actor->step = 4;
                Sound_call2(0x17B, (void *)&actor->pos);
                actor->stage++;
            }
        } else if (script->wait != 0) {
            script->wait--;
        } else {
            actor->step = 1;
            actor->slowdown = 0xF;
            Sound_call2(0x17E, (void *)&actor->pos);
            actor->stage = 0;
        }
        break;
    case 13:
        if (actor->speed > 0) {
            Obj_move_by_heading((void *)actor, actor->speed, 0, 0);
            actor->speed -= actor->slowdown;
        } else {
            actor->x3 = 1;
            actor->speed = 0;
            actor->routine = 0;
            actor->step = 0;
            actor->stage = 0;
            Game_exit_stage_no = 0xC;
            Game_exit_area_no = 0;
        }
        break;
    default:
        actor->step = 0;
        Shot11_path_act_aim((void *)actor);
        break;
    }
}

s32 Vec_move_by_heading(void *, void *, s32, s16, s32, s32);
extern u8 Shot11_path_point_tbl[][8];

/* Path action: reverses, swinging its heading to 0x800, until it is close to the point after the
   one it is heading for; then stops, waits 60 frames in action 3 and may drive at speed 0x400. */
void Shot11_path_act_reverse(SHOT11_WORK *work) {
    SHOT11_STATE *st = &work->state;
    u8 *pos;

    if (work->speed_x != 0x140) {
        work->speed_x += (u16)work->accel_x;
    }
    if (work->heading != 0x800) {
        work->heading -= 0xA;
        if (work->heading < 0x800) {
            work->heading = 0x800;
        }
    }
    pos = &work->x;
    Vec_move_by_heading(pos, &work->x_fixed, work->heading + 0x800, work->speed_x, 0, 0);
    Shot11_block_break_try((void *)work);
    st->point_distance = Vec_distance((void *)pos, (void *)Shot11_path_point_tbl[st->path_point]);
    if (st->point_distance < 0x25D) {
        st->prev_point_distance = st->point_distance = Vec_distance((void *)pos, (void *)Shot11_path_point_tbl[st->path_point - 1]);
        work->act = 3;
        st->wait_timer = 0x3C;
        st->speed_top = 0x400;
        work->speed_x = 0;
    }
}

/* Breaks a map block the object runs into (power 0x8000) and then sets story flags 0x30 and 0x31C
   with a sound. */
void Shot11_block_break_try(BOSS_WORK *work) {
    void *hit = Obj_map_hit_check();

    if (hit != 0) {
        Map_hit_life_get(work);
        Map_break_hit(hit, 0x8000);
        Sce_flag_on(0x30);
        Sce_flag_on(0x31C);
        Sound_call2(0x17F, work->pos);
    }
}

/* The work area starts with four object pointers; clears blocked bit i (byte 0xEE) once object i is
   no longer of kind 0x33. */
void Shot11_blocked_update(SHOT11_WORK *shot) {
    if (((OBJ_WORK *)shot->state.blocker_0)->kind != 0x33) {
        shot->state.blocked_bits = (u8) (shot->state.blocked_bits & 0xFE);
    }
    if (((OBJ_WORK *)shot->state.blocker_1)->kind != 0x33) {
        shot->state.blocked_bits = (u8) (shot->state.blocked_bits & 0xFD);
    }
    if (((OBJ_WORK *)shot->state.blocker_2)->kind != 0x33) {
        shot->state.blocked_bits = (u8) (shot->state.blocked_bits & 0xFB);
    }
    if (((OBJ_WORK *)shot->state.blocker_3)->kind != 0x33) {
        shot->state.blocked_bits = (u8) (shot->state.blocked_bits & 0xF7);
    }
}

/* Save the pose, run the routine, rebuild the scale matrix, copy the position and apply flags. */
extern void (*Shot11_examine_mode_tbl[])();

/* Variant 1 of shot kind 0x11 (stands to be examined): like the path variant's entry with its own mode
 * table, and another value when it is added to the solid objects. */
void Shot11_examine_main(SHOT11_WORK *shot) {
    s32 scale[3];

    *(ActorVec16 *)&shot->prev_x = *(ActorVec16 *)&shot->x;
    *(ActorVec32 *)&shot->prev_x_fixed = *(ActorVec32 *)&shot->x_fixed;
    *(ActorVec16 *)&shot->prev_pitch = *(ActorVec16 *)&shot->pitch;
    Shot11_examine_mode_tbl[shot->mode](shot);
    RotMatrixYXZ(&shot->pitch, &shot->matrix[0]);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(&shot->matrix[0], scale);
    *(ActorVec16 *)&shot->model_pos[0] = *(ActorVec16 *)&shot->x;
    if (shot->flags & 1) {
        Obj_solid_add(shot, 1, -1, 0x20000008);
    }
    if (shot->flags & 2) {
        Shadow_queue_obj(shot, 0x104, 0x200, 1);
    }
}

typedef struct { u8 b[8]; } Bytes8_80111CAC;

/* Init of the standing variant: zeroes motion, takes a model and hit box; mode 3 (examine for a
   message) when byte 0xD is set, else mode 1. */
void Shot11_examine_init(SHOT11_WORK *actor) {
    *(Bytes8_80111CAC *)&actor->model_pos[0] = *(Bytes8_80111CAC *)&actor->x;
    actor->pitch = 0;
    actor->roll = 0;
    *(s32 *)&actor->speed_x = 0;
    *(s32 *)&actor->speed_z = 0;
    *(s32 *)&actor->turn_a = 0;
    actor->unk_70 = 0;
    *(s32 *)&actor->airborne = 0;
    actor->flags |= 6;
    Obj_model_set((s32)actor, 0);
    actor->body_box = Shot11_body_box;
    actor->examine_box = Shot11_examine_box;
    if (actor->examinable != 0) {
        actor->mode = 3;
    } else {
        actor->mode = 1;
    }
    actor->step = 0;
    actor->model_color = 0x808080;
}

extern s16 Player_heading;
extern u16 Game_stage_no;
extern u8 Game_support_menu_request;

/* Mode 1 of the examined variant. When the player examines it while heading the same way as it does (within
 * 0x180, so from behind), sets the byte at Game_support_menu_request. In stage 0x1B it first shows message 0xD2 and sets the
 * byte only if the answer is 0. */
void Shot11_examine_play(NpcActor *shot) {
    s32 textFlags;
    s32 facingGap;

    if (*(s8 *)&Game_stage_no == 0x1B) {
        if (shot->phase == 0) {
            if (Player_examine_obj == shot) {
                Player_examine_obj = NULL;
                facingGap = ((Player_heading & 0xFFF) - (*(u16 *)&shot->rot.y & 0xFFF) + 0x180) & 0xFFF;
                if (facingGap < 0x300 && !(*(u32 *)&Moji_flag & 0x08000000)) {
                    Talk_start(&Player_work, 0, 0, 0xD2);
                    shot->phase = 1;
                }
            }
        } else {
            textFlags = *(u32 *)&Moji_flag;
            if (!(textFlags & 0x08000000)) {
                if ((textFlags & 0xFF) == 0) {
                    Game_support_menu_request = 1;
                    shot->phase = 0;
                } else if ((textFlags & 0xFF) == 1) {
                    shot->phase = 0;
                }
            }
        }
    } else {
        if (Player_examine_obj == shot) {
            Player_examine_obj = NULL;
            facingGap = ((Player_heading & 0xFFF) - (*(u16 *)&shot->rot.y & 0xFFF) + 0x180) & 0xFFF;
            if (facingGap < 0x300) {
                Game_support_menu_request = 1;
            }
        }
    }
}

/* Mode 3 of the examined variant: when the player examines it, shows the message numbered by byte 0xC,
 * then waits for the talk to end before it can be asked again. */
void Shot11_examine_talk(SHOT11_WORK *shot) {
    PLAYER_WORK *player = (u8 *) &Player_work;

    switch (shot->step) {
    case 0:
        shot->step++;
        *(s32 *)&shot->speed_x = 0;
        *(s32 *)&shot->speed_z = 0;
    case 1:
        if (player->examine_obj == shot) {
            Talk_start(&shot->x, 0, 0, (s8)shot->xC);
            shot->step++;
        }
        break;
    case 2:
        if (Talk_work[0] == 0) {
            shot->step = 1;
        }
        break;
    }
}

/* Mode 2: gives the shot's slot back. */
void Shot11_examine_free(void) {
    Shot_free();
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

/* Entry: runs the mode routine. */
void Small_obj0B_main(SMALL_OBJ_WORK *obj) {
    Small_obj0B_mode_tbl[obj->mode](obj);
}

void RotMatrixY(s32, void *);
s32 *Model_face_get(s32, s32);
#define PRIM M2C_FIELD(actor, s32 **, 0x44)
/* Takes the model of this variant, turns it by byte 0xC quarter turns and, for variants 0 to 3,
   writes the texture coordinates of the model's first four quads. Then mode 1. */
void Small_obj0B_init(SMALL_OBJ0B_WORK *actor) {
    s32 *face;

    actor->flags |= 6;
    Obj_model_set((s32) actor, (s32) (&actor->variant));
    actor->rotation[0] = 0x1000;
    actor->rotation[1] = 0;
    actor->rotation[2] = 0x1000;
    actor->rotation[3] = 0;
    actor->rotation[4] = 0x1000;
    RotMatrixY(actor->quarter_turns << 0xA, actor->rotation);
    actor->color = 0x808080;
    actor->mode++;
    face = Model_face_get((s32)actor->model_data, 0x10000);
    PRIM = face;
    switch (actor->variant) {
    case 0:
        *face = 0xB7D0B7E7;
        PRIM[1] = 0xA0D0A0E7;
        PRIM[3] = 0xA0FFA0E8;
        PRIM[4] = 0xB7FFB7E8;
        PRIM[6] = 0xCFD0CFE7;
        PRIM[7] = 0xB8D0B8E7;
        PRIM[9] = 0xB8FFB8E8;
        PRIM[10] = 0xCFFFCFE8;
        break;
    case 1:
        *face = 0xE7D0E7E7;
        PRIM[1] = 0xD0D0D0E7;
        PRIM[3] = 0xD0FFD0E8;
        PRIM[4] = 0xE7FFE7E8;
        PRIM[6] = 0xFFD0FFE7;
        PRIM[7] = 0xE8D0E8E7;
        PRIM[9] = 0xE8FFE8E8;
        PRIM[10] = 0xFFFFFFE8;
        break;
    case 2:
        *face = 0xA7A0A7B7;
        PRIM[1] = 0x90A090B7;
        PRIM[3] = 0x90CF90B8;
        PRIM[4] = 0xA7CFA7B8;
        PRIM[6] = 0xBFA0BFB7;
        PRIM[7] = 0xA8A0A8B7;
        PRIM[9] = 0xA8CFA8B8;
        PRIM[10] = 0xBFCFBFB8;
        break;
    case 3:
        *face = 0x87D087E7;
        PRIM[1] = 0x70D070E7;
        PRIM[3] = 0x70FF70E8;
        PRIM[4] = 0x87FF87E8;
        PRIM[6] = 0x9FD09FE7;
        PRIM[7] = 0x88D088E7;
        PRIM[9] = 0x88FF88E8;
        PRIM[10] = 0x9FFF9FE8;
        break;
    }
}

s32 Sce_flag_test(s32);
s32 Map_cell_get(void *);

/* Waits until the map grid holds the same number under the player as under
   this object while story flag 0x7B1 is set, then starts a 24-frame countdown
   in byte 0xB and moves to mode 2, which shrinks it. */
void Small_obj0B_play(SMALL_OBJ0B_WORK *obj) {
    s32 own_cell;

    own_cell = Map_cell_get(&obj->x);
    if ((own_cell == Map_cell_get(&Player_pos)) && (Sce_flag_test(0x7B1) != 0)) {
        obj->shrink_timer = 0x18;
        obj->mode++;
    }
}

extern u8 Small_obj0B_face_v_step_tbl[4][4];

/* Shrinking: takes the Y scale from 1 down to 0 over 24 frames while moving the V texture
   coordinates of the first four quads, then goes to mode 3. */
void Small_obj0B_shrink(SMALL_OBJ0B_WORK *obj) {
    s32 unused[4];
    s32 i;
    u8 *face;

    if (obj->shrink_timer != 0) {
        obj->shrink_timer--;
        obj->rotation[0] = 0x1000;
        obj->rotation[1] = 0;
        obj->rotation[2] = 0x1000;
        obj->rotation[3] = 0;
        obj->rotation[4] = 0x1000;
        *(s16 *)&obj->rotation[2] = (obj->shrink_timer << 0xC) / 24;
        RotMatrixY(obj->quarter_turns << 0xA, obj->rotation);
        for (i = 0; i < 4; i++) {
            face = obj->first_face + i * 0xC;
            face[1] += Small_obj0B_face_v_step_tbl[i][0];
            face[3] += Small_obj0B_face_v_step_tbl[i][1];
            face[5] += Small_obj0B_face_v_step_tbl[i][2];
            face[7] += Small_obj0B_face_v_step_tbl[i][3];
        }
    } else {
        obj->mode++;
    }
}

/* Shrunk, waiting: when the map grid holds the same number under the player as
   under this object and story flag 0x7B1 is clear, moves to mode 4, which
   grows it back. */
void Small_obj0B_hidden(SMALL_OBJ0B_WORK *obj) {
    SMALL_OBJ0B_WORK *bytes = obj;
    if (Map_cell_get((void *)(&bytes->x)) == Map_cell_get((void *)&Player_pos)) {
        if (!Sce_flag_test(0x7B1)) {
            bytes->mode++;
            bytes->shrink_timer = 0;
        }
    }
}

#include "stage_sink_effect.h"

extern u8 Small_obj0B_face_v_step_tbl[][4];

/* Growing back: takes the Y scale from 0 up to 1 over 24 frames, moving the V texture coordinates
   back, then returns to mode 1. */
void Small_obj0B_grow(SinkEffect *obj) {
    s32 pad[4];
    s32 i;

    if (obj->count < 0x18) {
        obj->count++;
        obj->matrix[0] = 0x1000;
        obj->matrix[1] = 0;
        obj->matrix[2] = 0x1000;
        obj->matrix[3] = 0;
        obj->matrix[4] = 0x1000;
        *(s16 *)&obj->matrix[2] = (obj->count << 12) / 24;
        RotMatrixY(obj->dir << 10, obj->matrix);
        for (i = 0; i < 4; i++) {
            SinkPrim *face = &obj->prims[i];

            face->u0 -= Small_obj0B_face_v_step_tbl[i][0];
            face->v0 -= Small_obj0B_face_v_step_tbl[i][1];
            face->u1 -= Small_obj0B_face_v_step_tbl[i][2];
            face->v1 -= Small_obj0B_face_v_step_tbl[i][3];
        }
    } else {
        obj->mode = 1;
    }
}

/* Does nothing. */
void Small_obj0B_mode5(EVE_WORK *work) {
}

/* Does nothing. */
void Small_obj0B_mode6(EVE_WORK *work) {
}

extern void (**Eve_work10_variant_mode_tbl[])(u8 *);

/* Event work 0x10: runs the routine that its variant and mode pick. */
void Eve_work10_main(EVE_OBJ_WORK *work) {
    Eve_work10_variant_mode_tbl[work->variant][work->mode](work);
}

extern s32 Eve_work10_model_id_tbl[];
extern u8 *Eve_work10_anim_tbl[];
u8 *Model_find(s32);
void Close_EVE_WORK(void *work);

/* Init of event work 0x10: finds the model of its variant (frees itself if not loaded) and starts
 * the variant's texture animation. */
void Eve_work10_init(EVE_WORK10_OBJ_WORK *work) {
    u8 *model = Model_find(Eve_work10_model_id_tbl[work->variant]);

    work->model = model;
    if (model == 0) {
        Close_EVE_WORK(work);
        return;
    }
    if (work->variant == 0) {
        work->anim_script = 0;
    } else if (work->variant == 2) {
        work->anim_script = 3;
    } else {
        work->anim_script = 1;
    }
    work->anim_index = 0;
    work->anim_timer = Eve_work10_anim_tbl[work->anim_script][0];
    work->mode++;
}

s32 Sce_flag_test(s32);

/* Waits for story flag 0x60D, then goes to the next mode (the talk) at step 0. */
void Eve_work10_wait(EVE_OBJ_WORK *work) {
    if (Sce_flag_test(0x60D) != 0) {
        work->act = 0;
        work->mode++;
    }
}

RODATA_WORDS(Shot14_scale, "0x00000200, 0x00000200, 0x00000200, 0x00000000");
void Eve_work10_anim_move(EVE_WORK10_OBJ_WORK *actor);
void Eve_work10_message_show(void);

/* Talk of event work 0x10: takes the player into mode 3, plays texture animation 1, shows a
 * message, plays animation 2, then releases the player, clears flag 0x60D and goes back to
 * waiting. Each animation is followed until its four steps are done. */
void Eve_work10_talk(void *arg) {
    typedef struct {
        u8 pad0[8];
        u8 mode;
        u8 step;
        u8 padA[2];
        s8 sequence;
        s8 frame;
        u8 timer;
    } Sequence_801138D8;
    typedef struct {
        u8 flags;
        u8 pad1[7];
        u8 mode;
        u8 step;
        u8 padA[2];
        s32 action;
        u8 pad10[0x438];
        u8 timer;
    } Player_801138D8;
    Sequence_801138D8 *work = arg;
    Player_801138D8 *player = (Player_801138D8 *)&Player_work;

    switch (work->step) {
    case 0:
        if (((s32 (*)(void *))Pl_control_take_try)(player)) {
            player->mode = 3;
            player->step = 0;
            player->timer = 0x30;
            player->action = 0;
            work->step++;
        }
        break;
    case 2:
        ((void (*)(void))Eve_work10_message_show)();
        work->step++;
        break;
    case 3:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            work->sequence = 2;
            work->frame = 0;
            work->timer = Eve_work10_anim_tbl[work->sequence][0];
            work->step++;
        }
        break;
    case 1:
    case 4:
        ((void (*)(void *))Eve_work10_anim_move)(work);
        if (work->frame == 4) {
            work->step++;
        }
        break;
    case 5:
        ((void (*)(void *))Pl_control_return)(player);
        player->flags |= 2;
        ((void (*)(s32))Sce_flag_off)(0x60D);
        work->sequence = 1;
        work->frame = 0;
        work->timer = Eve_work10_anim_tbl[work->sequence][0];
        work->mode = 1;
        break;
    }
}

#include "stage_st03_panel.h"
extern u8 Eve_work10_quad_group_tbl[];
extern St03PanelRect Eve_work10_uv_tbl[];

/* One frame of the texture animation of event work 0x10: counts down and, at the end of a step,
 * writes the next frame's coordinates into the first quad of its model. A step time of 0 holds,
 * 0xFF loops. Every step is given the time of the script's first step. */
void Eve_work10_anim_move(EVE_WORK10_OBJ_WORK *work) {
    St03PanelRect rect;
    St03Panel panel;
    u8 *step;

    step = Eve_work10_anim_tbl[work->anim_script] + work->anim_index * 2;
    if (step[0] == 0) {
        return;
    }
    Model_quads_get(&panel, (void *)work->model, 0, Eve_work10_quad_group_tbl[work->variant]);
    if (--work->anim_timer == 0) {
        step += 2;
        work->anim_index++;
        if (step[0] == 0xFF) {
            work->anim_index = 0;
            step = Eve_work10_anim_tbl[work->anim_script];
        } else if (step[0] == 0) {
            return;
        }
        work->anim_timer = Eve_work10_anim_tbl[work->anim_script][0];
    }
    Quad_uv_get(&rect, panel.data, 0);
    rect.b0 = Eve_work10_uv_tbl[((s8 *)step)[1]].b0;
    rect.b1 = Eve_work10_uv_tbl[((s8 *)step)[1]].b1;
    rect.b2 = Eve_work10_uv_tbl[((s8 *)step)[1]].b2;
    rect.b3 = Eve_work10_uv_tbl[((s8 *)step)[1]].b3;
    rect.b4 = Eve_work10_uv_tbl[((s8 *)step)[1]].b4;
    rect.b5 = Eve_work10_uv_tbl[((s8 *)step)[1]].b5;
    rect.b6 = Eve_work10_uv_tbl[((s8 *)step)[1]].b6;
    rect.b7 = Eve_work10_uv_tbl[((s8 *)step)[1]].b7;
    Quad_uv_set(panel.data, 0, &rect);
}

extern u8 Game_exit_item_on;
u8 Eve_work10_ready_check(void);

/* Shows message 0x22 until the ready test passes. The first time it passes: message 1, sets flags
 * 0x212, 0x235 and 0x7E5 to 0x7E7 and clears the byte at 0x800C1B88. After that: message 2. */
void Eve_work10_message_show(void) {
    if (Eve_work10_ready_check()) {
        if (!Sce_flag_test(0x235)) {
            Talk_start(0, 2, 0, 1);
            Sce_flag_on(0x7E5);
            Sce_flag_on(0x7E6);
            Sce_flag_on(0x7E7);
            Sce_flag_on(0x235);
            Sce_flag_on(0x212);
            Game_exit_item_on = 0;
        } else {
            Talk_start(0, 2, 0, 2);
        }
    } else {
        Talk_start(0, 2, 0, 0x22);
    }
}

s32 Map_state_get(s32, s32);

/* True outside stage 0x13 when flags 0x52 and 0x522 are set, 0x214 is clear and blocks 0xFC
 * and 0x120 of area 6 are whole. */
u8 Eve_work10_ready_check(void) {
    if (*(s8 *)&Game_stage_no == 0x13) {
        goto none;
    }
    if (Sce_flag_test(0x214)) {
        return 0;
    }
    if (!Sce_flag_test(0x52)) {
        return 0;
    }
    if (!Sce_flag_test(0x522) || Map_state_get(6, 0xFC) != 3) {
    none:
        return 0;
    }
    return Map_state_get(6, 0x120) == 3;
}

/* Entry: runs the mode routine. */
void Eve_work11_main(EVE_OBJ_WORK *obj) {
    Eve_work11_mode_tbl[obj->mode](obj);
}

extern u8 Eve_work11_track0_time_tbl[];
extern u8 Eve_work11_track1_time_tbl[];
extern u8 Eve_work11_track2_time_tbl[];
extern u8 Eve_work11_track3_time_tbl[];
extern u8 Eve_work11_track4_time_tbl[];

/* Sets up event work 0x11: finds models 0x130000 and 0x130200 (frees itself if either is missing)
 * and starts five texture animations at their first step. */
void Eve_work11_init(EVE_WORK11_OBJ_WORK *work) {
    if ((work->model_1 = Model_find(0x130000)) == 0
        || (work->model_2 = Model_find(0x130200)) == 0) {
        Close_EVE_WORK(work);
        return;
    }
    work->tex_step_2 = 0;
    *(u8 *)&work->examine_box = 0;
    work->tex_step_4 = 0;
    work->tex_step_3 = 0;
    work->tex_step_1 = 0;
    ((EVE_WORK11_TEX_OBJ_WORK *)work)->tex_wait_1 = Eve_work11_track0_time_tbl[0];
    ((EVE_WORK11_TEX_OBJ_WORK *)work)->tex_wait_2 = Eve_work11_track1_time_tbl[work->tex_step_2 * 2];
    ((EVE_WORK11_TEX_OBJ_WORK *)work)->tex_wait_3 = Eve_work11_track2_time_tbl[work->tex_step_3 * 2];
    work->tex_wait_4 = Eve_work11_track3_time_tbl[work->tex_step_4 * 2];
    work->tex_wait_5 = Eve_work11_track4_time_tbl[*(u8 *)&work->examine_box * 2];
    work->mode++;
}

#include "stage_st03_track.h"
extern St03TrackStep Eve_work11_track_tbl[][29];
extern u8 Eve_work11_u0_tbl[][4];
extern u8 Eve_work11_u1_tbl[][4];
extern u8 Eve_work11_u2_tbl[][4];
extern u8 Eve_work11_u3_tbl[][4];
extern u8 Eve_work11_quad_tbl[];
extern u8 Eve_work11_model_tbl[];
void Model_quads_get(St03TrackWork *, void *, s32, s32);
void Quad_uv_get(u8 *, void *, s32);
void Quad_uv_set(void *, s32, u8 *);

/* Steps the five texture animations of event work 0x11. Each has its own step table (0xFF loops)
 * and moves one quad's texture 64 across for each frame number. */
void Eve_work11_play(EVE_WORK11_TEX_OBJ_WORK *eve) {
    u8 rect[8];
    St03TrackWork work;
    EVE11_TEX_TRACK *track;
    s16 i;

    for (i = 0; i < 5; i++) {
        track = (u8 *)eve + i;
        if (--track->wait == 0) {
            if (Eve_work11_track_tbl[i][++track->step].frame == 0xFF) {
                track->step = 0;
            }
            track->wait = Eve_work11_track_tbl[i][track->step].time;
            Model_quads_get(&work, *(void **)((u8 *)eve + Eve_work11_model_tbl[i] * 4 + 0x1C), 0, 2);
            Quad_uv_get(rect, work.data, Eve_work11_quad_tbl[i]);
            rect[0] = Eve_work11_u0_tbl[i][0] + (Eve_work11_track_tbl[i][track->step].frame << 6);
            rect[2] = Eve_work11_u1_tbl[i][0] + (Eve_work11_track_tbl[i][track->step].frame << 6);
            rect[4] = Eve_work11_u2_tbl[i][0] + (Eve_work11_track_tbl[i][track->step].frame << 6);
            rect[6] = Eve_work11_u3_tbl[i][0] + (Eve_work11_track_tbl[i][track->step].frame << 6);
            Quad_uv_set(work.data, Eve_work11_quad_tbl[i], rect);
        }
    }
}

/* Entry: runs the mode routine. */
void Eve_work14_main(EVE_OBJ_WORK *obj) {
    Eve_work14_mode_tbl[obj->mode](obj);
}

/* Init of event work 0x14: goes straight to mode 1. */
void Eve_work14_init(EVE_OBJ_WORK *work) {
    work->mode = 1;
}

s32 Sce_flag_test(s32);

/* Waits for story flag 0x60C, then goes to mode 2 (the healing sequence). */
void Eve_work14_play(EVE_OBJ_WORK *work) {
    if (Sce_flag_test(0x60C) != 0) {
        work->mode = 2;
        work->act = 0;
    }
}

s32 MojiTaskExec();
extern s32 Drink_msg_script;
extern s32 Life_restore_done_msg_script;
s32 Sound_call();
s32 Pl_life_add();

typedef struct {
    u8 state;
    u8 pad01[7];
    u8 routine;
    u8 step;
    u8 pad0A[2];
    s32 phase;
    u8 pad10[0x97];
    s8 animEnd;
    u8 padA8[8];
    s16 item;
    u8 padB2[0xD2];
    s32 talkTo;
    u8 pad188[0x2C0];
    u8 pose;
} Player_80114140;

/* Healing sequence: takes the player into mode 3, shows a message with sound 0x13F, adds the
 * player's maximum life to the life (so it is full), shows a second message, then releases the
 * player, clears flag 0x60C and returns to waiting. */
void Eve_work14_heal(EVE_OBJ_WORK *arg) {
    EVE_OBJ_WORK *actor = arg;
    Player_80114140 *player = (Player_80114140 *)&Player_work;

    switch (actor->act) {
    case 0:
        if (((s32 (*)(void *))Pl_control_take_try)(player)) {
            player->routine = 3;
            player->step = 0;
            player->phase = 0;
            actor->act++;
        }
        break;
    case 1:
        player->pose = 0x30;
        actor->act++;
        break;
    case 2:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            player->pose = 0x36;
            ((void (*)(s32, s32, s32))MojiTaskExec)(0, *(s32 *)&Drink_msg_script, -1);
            ((void (*)(s32, s32, s32))Sound_call)(0x13F, 0, 0);
            actor->act++;
        }
        break;
    case 3:
        if (player->animEnd < 0) {
            ((void (*)(s32, s32))Pl_life_add)(player->item, 0);
            actor->act++;
        }
        break;
    case 4:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            ((void (*)(s32, s32, s32))MojiTaskExec)(0, *(s32 *)&Life_restore_done_msg_script, -1);
            player->pose = 0x35;
            actor->act++;
        }
        break;
    case 5:
        if (!(*(s32 *)&Moji_flag & 0x8000000) && player->animEnd < 0) {
            actor->act++;
        }
        break;
    case 6:
        if (((s32 (*)())Camera_in_move)() == 0) {
            ((void (*)(void *))Pl_control_return)((void *)&Player_work);
            player->talkTo = 0;
            player->state |= 2;
            actor->mode = 1;
            actor->act = 0;
            ((void (*)(s32))Sce_flag_off)(0x60C);
        }
        break;
    }
}

/* Waits for the story flag picked by byte 3 and for the message to end, fades screen and sound, then
   asks for stage 0x16 (area 2 for variant 0, else area 0) and closes itself. */
void Eve_work1C_main(EVE_OBJ_WORK *work) {
    extern s32 Eve_work1C_flag_tbl[];
    extern u8 Sound_fade_bits;
    extern s16 Screen_fade_state;
    extern u8 Player_status_flag;
    extern s16 Area_change_pos, Area_change_pos_y, Area_change_pos_z, Area_change_heading;
    extern s8 Area_change_state, Area_change_stage_no, Area_change_area_no;
    extern s8 Area_change_pos_from_list;
    extern u8 Area_change_fade_in;
    extern u8 Area_change_fade_out;
    void Sound_fade_request(s32);
    u8 *flags;
    u8 is_variant0; /* whether this is the first is_variant0 of trigger */

    switch (work->mode) {
    case 0:
        if (Sce_flag_test(Eve_work1C_flag_tbl[work->variant]) != 0) {
            flags = &Player_status_flag;
            *flags |= 0x40;
            work->mode++;
        }
        break;
    case 1:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            Screen_fade_start(0xA);
            Sound_fade_request(0x10);
            work->mode++;
        }
        break;
    case 2:
        if (Screen_fade_state == 0 && Sound_fade_bits == 0) {
            Area_change_state = 2;
            Area_change_stage_no = 0x16;
            is_variant0 = work->variant == 0;
            Area_change_pos = 0;
            Area_change_pos_y = 0;
            Area_change_pos_z = 0;
            Area_change_heading = 0;
            Area_change_pos_from_list = 0;
            Area_change_fade_out = 0xFF;
            Area_change_fade_in = 0xFF;
            Area_change_area_no = is_variant0 * 2;
            Close_EVE_WORK(work);
        }
        break;
    }
}

