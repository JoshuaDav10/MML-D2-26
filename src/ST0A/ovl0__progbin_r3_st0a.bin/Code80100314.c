#include "common.h"
#include "stage_actor_update.h"
#include "stage_talk_update.h"
#include "stage_flyer_update.h"
#include "stage_hop_actor.h"
#include "stage_spawn_actor.h"
#include "stage_npc.h"
#include "stage_npc_actor.h"
#include "stage_flying_actor.h"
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
extern SCE_TBL D_80114EC8;
extern SCE_TBL D_80114ED0;
extern SCE_TBL D_80114ED8;
extern SCE_TBL D_80114EE0;

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*Scene14_step_tbl[])(u8 *);
extern void (*Scene15_step_tbl[])(u8 *);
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

extern s8 Game_area_no;
extern u8 Player_weapon_mode[];
extern u8 Area_change_pos_from_list;
s32 Bg_init();
s32 Obj_list_create();
s32 Area_look_load();
s32 Area_map_set();
void St0A_exit_locks_set(void);

typedef struct { u8 x, y, w, h; u32 *data; } TexRect_8010037C;
typedef struct {
    u8 x, y, right, bottom;
    s16 w, h;
    void *data;
    u32 buffer;
    void *table;
} TexSlot_8010037C;
typedef struct { u8 b[0x28]; } Panel_8010037C;
typedef struct { u8 b[8]; } Part_8010037C;
typedef struct { u8 on; } Flag_8010037C;
#define SLOT_8010037C ((TexSlot_8010037C *)0x1F800040)

/* Sets up the area numbered Game_area_no: background layers, the area's rectangle from
   Map_area_grids with its map data, the weapons put on, the placement list, the block looks,
   no on-screen area map, then the stage's own scene set-up. */
void Stage_area_enter(void) {
    extern s32 D_8011499C[];
    extern void *D_801149C8[];
    extern void *D_80114A14[];
    extern Panel_8010037C D_80114A18[];
    extern Part_8010037C D_80114A40[];
    extern s32 D_80114AD8[];
    extern TexRect_8010037C Map_area_grids[];
    s8 *area = (s8 *)&Game_area_no;
    s32 i;
    void *placements;
    void *mapData;

    ((void (*)(s32))Bg_init)(D_8011499C[*area]);
    i = *area;
    SLOT_8010037C->w = Map_area_grids[i].w;
    SLOT_8010037C->h = Map_area_grids[i].h;
    SLOT_8010037C->x = Map_area_grids[i].x;
    SLOT_8010037C->y = Map_area_grids[i].y;
    SLOT_8010037C->right = SLOT_8010037C->w + SLOT_8010037C->x;
    SLOT_8010037C->bottom = SLOT_8010037C->h + SLOT_8010037C->y;
    mapData = Map_area_grids[i].data;
    ((Flag_8010037C *)&Player_weapon_mode)->on = 1;
    placements = D_801149C8[i];
    SLOT_8010037C->buffer = 0x8015C000;
    SLOT_8010037C->data = mapData;
    SLOT_8010037C->table = D_80114A14[i];
    ((void (*)(void *, s32))Obj_list_create)(placements, *(s8 *)&Area_change_pos_from_list);
    ((void (*)(void *, void *))Area_look_load)(&D_80114A40[D_80114AD8[*area]], &D_80114A18[*area]);
    ((void (*)(s32))Area_map_set)(0);
    St0A_exit_locks_set();
}
#undef SLOT_8010037C

extern void Sce_actor_tbl_clear(void);
extern void Sce_exit_lock_set_list(void *, void *);
extern s32 Sce_area_step;
extern s8 Game_story_phase;
extern u8 D_80114EE8[];
extern u8 D_80114EF0[];
/* Empties the scene actor table, clears the area routine's step and locks or unlocks the exits
   by the list for the current story phase (8 bytes for each phase). */
void St0A_exit_locks_set(void) {
    Sce_actor_tbl_clear();
    Sce_area_step = 0;
    Sce_exit_lock_set_list(D_80114EE8, D_80114EF0 + Game_story_phase * 8);
}

extern s8 Game_story_phase;
extern s8 Game_area_no;
extern u8 Sce_area_work[];
extern void (**D_80114B08[])(void *);
/* Runs the area's own routine, picked by story phase and then area, on the area
   routine's work record. */
void Stage_event_check(void) {
    D_80114B08[Game_story_phase][Game_area_no](&Sce_area_work);
}

/* Does nothing. */
void func_80100584(EVE_WORK *work) {
}

extern s32 Sce_flag_test(s32);
extern void Sce_event_start(s32);
extern void Sce_exit_lock_set(s32, s32, s32);
extern u8 *Eve_work_alloc(void);
extern SCE_TBL D_80114EB8;
/* Area routine. Unless story flag 0x26 is set, spawns the area's actors and an event
   work of kind 0x0D; when the flag is set later, locks an exit and starts scene 0x14.
   When flag 0x10 is set, starts scene 0x15 and unlocks the exit, then spawns variant 1
   of the event work. The step is byte 4 of the work. */
void St0A_area0_phase1_run(u8 *work) {
    u8 *event;

    switch (work[4]) {
    case 0:
        if (Sce_flag_test(0x26) == 0) {
            Sce_actor_spawn_table(&D_80114EB8);
            event = Eve_work_alloc();
            if (event != NULL) {
                event[0] = 1;
                event[2] = 0xD;
                event[4] = 0;
                event[3] = 0;
            }
            work[4] = 1;
        } else {
            work[4] = 0xFF;
        }
        break;
    case 1:
        if (Sce_flag_test(0x26) != 0) {
            Sce_event_start(0x14);
            Sce_exit_lock_set(1, 1, 1);
            work[4] = 2;
        }
        break;
    case 2:
        if (Sce_flag_test(0x10) != 0) {
            Sce_event_start(0x15);
            Sce_exit_lock_set(1, 0, 0);
            work[4] = 3;
        }
        break;
    case 3:
        event = Eve_work_alloc();
        if (event != NULL) {
            event[0] = 1;
            event[2] = 0xD;
            event[4] = 0;
            event[3] = 1;
        }
        work[4] = 0xFF;
        break;
    }
}

/* Does nothing. */
void func_801006D4(EVE_WORK *work) {
}

/* Does nothing. */
void func_801006DC(EVE_WORK *work) {
}

/* Does nothing. */
void func_801006E4(EVE_WORK *work) {
}

/* Does nothing. */
void func_801006EC(EVE_WORK *work) {
}

/* Area routine: spawns the area's table of actors once. */
void func_801006F4(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_80114EC8);
        evp->x4 = 0xFF;
    }
}

/* Area routine: spawns the area's table of actors once. */
void func_80100740(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_80114ED0);
        evp->x4 = 0xFF;
    }
}

/* Area routine: spawns the area's table of actors once. */
void func_8010078C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_80114ED8);
        evp->x4 = 0xFF;
    }
}

/* Area routine: spawns the area's table of actors once. */
void func_801007D8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_spawn_table(&D_80114EE0);
        evp->x4 = 0xFF;
    }
}

/* Scene 0x14: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene14_main(u8 *scene) {
    Scene14_step_tbl[scene[0x4]](scene);
}

extern u8 Player_status_flag;
extern M2C_UNK *Sce_camera_script;
extern s16 Pad_script_held;
extern u8 Scene14_actor_tbl[][0x14];
extern u8 D_80114FE8[];
extern u8 D_80115034[];
extern void Obj_work_flag_change(s32, s32);
extern void Cd_xa_play(s32);
extern void Sce_camera_start(s32, s32, s32);
extern void Sce_actor_spawn(u8 *);
M2C_UNK Sce_camera_move();
M2C_UNK Sce_cue_update();
extern s32 Pl_control_take_try(u8 *);
/* Scene 0x14, step 0: camera and first cue list, frees the actors and player shots on the field,
   then spawns the scene's cast in two goes around taking control of the player (byte 5 counts).
   Ends by starting an XA clip and moving to step 1; byte 0xA = 0x80 bars skipping for now. */
void Scene14_cue_start(u8 *scene) {
    u8 *player = (u8 *) &Player_work;
    s8 i;

    switch (scene[5]) {
    case 0:
        Sce_camera_start(0, 0, 0);
        Sce_camera_script = (M2C_UNK *) D_80114FE8;
        *(u8 **) (scene + 0xA4) = D_80115034;
        *(s32 *) (scene + 0xC) = 0;
        Obj_work_flag_change(0xA, 0x80);
        Sce_actor_spawn(Scene14_actor_tbl[0]);
        Sce_actor_spawn(Scene14_actor_tbl[1]);
        scene[5]++;
        /* fallthrough */
    case 1:
        if (Pl_control_take_try(player) != 0) {
            player[8] = 3;
            player[9] = 1;
            *(s16 *) (player + 0x438) = -0xD00;
            *(s16 *) (player + 0x43A) = -0x601;
            *(s16 *) (player + 0x43C) = 0x2600;
            *(s16 *) (player + 0x440) = 0;
            *(s16 *) (player + 0x442) = 0;
            *(s16 *) (player + 0x444) = 0;
            player[0x448] = 0;
            player[0xBD] |= 0x10;
            *(s32 *) (player + 0x428) = *(s16 *) (player + 0x438) << 16;
            *(s32 *) (player + 0x42C) = *(s16 *) (player + 0x43A) << 16;
            *(s32 *) (player + 0x430) = *(s16 *) (player + 0x43C) << 16;
            scene[5]++;
        }
        break;
    case 2:
        for (i = 2; i < 7; i++) {
            Sce_actor_spawn(Scene14_actor_tbl[i]);
        }
        player[9]++;
        scene[5]++;
        break;
    case 3:
        Pad_script_held = 0;
        Player_status_flag |= 0x20;
        scene[0xA] = 0x80;
        scene[0xB] = 0;
        scene[6] = 0;
        Cd_xa_play(0x2000000A);
        scene[5] = 0;
        scene[4]++;
        break;
    }
    Sce_camera_move();
    Sce_cue_update();
}

extern s32 Cd_reading_check();
extern s32 Sce_skip_check();
M2C_UNK Sce_cue_reset();
extern u8 D_80115044[];
extern u8 Scene14_cue_tbl[];
/* Scene 0x14, step 1: once the drive reads (the XA clip), sets the real camera script and cue
   list and allows skipping; then calls the current cue's routine each frame. Moves to step 2
   when the player skips or the cue list reaches shot 0xFF. */
void Scene14_cue_run(u8 *scene) {
    u8 flags;

    if (Sce_skip_check() != 0) {
        scene[0xA] |= 1;
    }
    switch (scene[5]) {
    case 0:
        Sce_camera_move();
        if (Cd_reading_check() != 0) {
            Sce_cue_reset();
            Sce_camera_script = (M2C_UNK *) D_80115044;
            *(u8 **) (scene + 0xA4) = Scene14_cue_tbl;
            scene[0xA] &= 0x7F;
            scene[5]++;
        }
        break;
    case 1:
        if (scene[8] != 0xFF) {
            (*(void (**)(u8 *)) (*(u8 **) (scene + 0xA4) + 4))(scene);
            flags = scene[0xA];
            if ((flags & 1) && !(flags & 0x80)) {
                scene[5] = 0;
                scene[4]++;
            }
        } else {
            scene[5] = 0;
            scene[4]++;
        }
        Sce_camera_move();
        break;
    }
    Sce_cue_update();
}

extern void Sound_call(s32, s32, s32);
extern void Cd_xa_control(s32, s32, s32);
extern void Actor_free(void *);
extern void Big_actor_free(s32);
extern void Draw_scale_1(void);
extern void Camera_reset(void);
extern void Camera_return_from_last(void);
extern void Pl_control_return(void *);
extern void Scene14_big_actor_spawn(void);
extern u8 Sound_fade_bits;
extern s8 Camera_mode;
extern s16 D_800AD146;
extern s8 Player_mode;
extern s8 Player_action;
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
extern u8 Moji_flag[8];
/* Scene 0x14, step 2: frees scene slots 1 to 3 if a skip left them, stops the XA clip and places
   the player; gives control and camera back, spawns a big actor, frees slot 0 and shows message
   10. When the message has closed and any sound fade is over it sets the CD volume and ends. */
void Scene14_end(u8 *scene) {
    u8 substep = scene[5];

    switch (substep) {
    case 0:
        if ((scene[0xA] & 1) && (scene[0xB] == 0)) {
            Big_actor_free(*(s32 *) (scene + 0x28));
            Actor_free(*(void **) (scene + 0x2C));
            Actor_free(*(void **) (scene + 0x30));
        }
        Draw_scale_1();
        Cd_xa_control(0, 1, 0);
        Player_mode = 3;
        Player_action = 1;
        Player_place_x = -0xD00;
        Player_place_y = -1;
        Player_place_z = 0x1A00;
        Player_place_x_fixed = 0xF3000000;
        Player_place_y_fixed = 0xFFFF0000;
        Player_place_z_fixed = 0x1A000000;
        Player_place_rot_x = 0;
        Player_place_heading = 0x400;
        Player_place_rot_z = 0;
        Player_place_anim = 0;
        Player_status_flag |= 0x10;
        scene[5]++;
        break;
    case 1:
        Pl_control_return(&Player_work);
        Camera_mode = 1;
        if (scene[0xA] & 1) {
            Camera_reset();
        } else {
            Camera_return_from_last();
        }
        Scene14_big_actor_spawn();
        Big_actor_free(*(s32 *) (scene + 0x24));
        MojiTaskExec2(0, 0xA);
        scene[5]++;
        break;
    case 2:
        if (!(*(u32 *) Moji_flag & 0x08000000)) {
            scene[5] = substep + 1;
        }
        break;
    case 3:
        if (Sound_fade_bits == 0) {
            Sound_call(0xC, 0, 0);
            D_800AD146 = 0x73;
            scene[0] = 0;
        }
        break;
    }
}

/* Does nothing. */
void func_80100DD0(EVE_WORK *work) {
}

/* Does nothing. */
void func_80100DD8(EVE_WORK *work) {
}

/* Does nothing. */
void func_80100DE0(EVE_WORK *work) {
}

/* Cue routine of scene 0x14 (part 3): on its first frame places the actor of scene slot 1. */
void Scene14_cue_0_3(void *scene) {
    void *prop;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        prop = M2C_FIELD(scene, void **, 0x28);
        M2C_FIELD(prop, s16 *, 0x14) = -0x13B8;
        M2C_FIELD(prop, s16 *, 0x18) = 0x19B8;
        M2C_FIELD(prop, s16 *, 0x56) = 0x500;
        M2C_FIELD(prop, s32 *, 0x1C) = (s32) (M2C_FIELD(prop, s16 *, 0x14) << 0x10);
        M2C_FIELD(prop, s32 *, 0x24) = (s32) (M2C_FIELD(prop, s16 *, 0x18) << 0x10);
    }
}

/* Cue routine of scene 0x14 (part 4): on its first frame places the actor of scene slot 1. */
void Scene14_cue_0_4(void *scene) {
    void *prop;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        prop = M2C_FIELD(scene, void **, 0x28);
        M2C_FIELD(prop, s16 *, 0x14) = -0x1400;
        M2C_FIELD(prop, s16 *, 0x18) = 0x1a00;
        M2C_FIELD(prop, s16 *, 0x56) = 0x500;
        M2C_FIELD(prop, s32 *, 0x1C) = (s32) (M2C_FIELD(prop, s16 *, 0x14) << 0x10);
        M2C_FIELD(prop, s32 *, 0x24) = (s32) (M2C_FIELD(prop, s16 *, 0x18) << 0x10);
    }
}

/* Cue routine of scene 0x14 (part 5): on its first frame places the actor of scene slot 1,
   this time above the floor and with another heading. */
void Scene14_cue_0_5(u8 *scene) {
    u8 *prop;

    if (*(s32 *)(scene + 0x10) == 0) {
        prop = *(u8 **)(scene + 0x28);
        *(s16 *)(prop + 0x14) = -0x1400;
        *(s16 *)(prop + 0x16) = -0x2E4;
        *(s16 *)(prop + 0x18) = 0x1A00;
        *(s16 *)(prop + 0x56) = 0x900;
        *(s32 *)(prop + 0x1C) = *(s16 *)(prop + 0x14) << 16;
        *(s32 *)(prop + 0x20) = *(s16 *)(prop + 0x16) << 16;
        *(s32 *)(prop + 0x24) = *(s16 *)(prop + 0x18) << 16;
    }
}

/* Does nothing. */
void func_80100EE0(EVE_WORK *work) {
}

/* Does nothing. */
void func_80100EE8(EVE_WORK *work) {
}

extern s16 Player_pos_z;
extern u16 Player_heading;
extern u16 D_800B52D4;
extern u16 D_800B52DA;
/* Cue routine of scene 0x14 (part 8): drives the scripted pad until the player has walked and
   turned into place (byte 6 counts), then steps the player's scripted action. On its first
   frame frees scene slots 1 to 3; on that frame and frame 0x32 advances slot 0's mode. */
void Scene14_cue_0_8(u8 *scene) {
    s16 *pad = &Pad_script_held;
    s32 heading;

    *pad = 0;
    switch (scene[6]) {
    case 0:
        if (Player_pos_z < 0x1A00) {
            Player_place_x = -0xD00;
            Player_place_y = -1;
            Player_place_z = 0x1A00;
            Player_place_x_fixed = 0xF3000000;
            Player_place_y_fixed = 0xFFFF0000;
            Player_place_z_fixed = 0x1A000000;
            Player_place_rot_x = 0;
            Player_place_heading = 0;
            Player_place_rot_z = 0;
            Player_status_flag |= 0x10;
            scene[6]++;
        } else {
            *pad = D_800B52D4;
        }
        break;
    case 1:
        heading = Player_heading & 0xFFF;
        if (heading > 0x400) {
            Player_place_x = -0xD00;
            Player_place_y = -1;
            Player_place_z = 0x1A00;
            Player_place_x_fixed = 0xF3000000;
            Player_place_y_fixed = 0xFFFF0000;
            Player_place_z_fixed = 0x1A000000;
            Player_place_rot_x = 0;
            Player_place_heading = 0x400;
            Player_place_rot_z = 0;
            Player_status_flag |= 0x10;
            scene[6]++;
        } else {
            *pad = D_800B52DA;
        }
        break;
    case 2:
        Player_action = (u8) Player_action + 1;
        scene[6]++;
        break;
    case 3:
        if (*(u8 *) &Player_action == 0) {
            Player_status_flag = (Player_status_flag & 0xDF) | 0x40;
            scene[6]++;
        }
        break;
    }
    if (*(s32 *) (scene + 0x10) == 0) {
        Big_actor_free(*(s32 *) (scene + 0x28));
        Actor_free(*(void **) (scene + 0x2C));
        Actor_free(*(void **) (scene + 0x30));
        scene[0xB] = 1;
    }
    if (*(s32 *) (scene + 0x10) == 0 || *(s32 *) (scene + 0x10) == 0x32) {
        (*(u8 **) (scene + 0x24))[8]++;
    }
}

/* Scene 0x15: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene15_main(u8 *scene) {
    Scene15_step_tbl[scene[0x4]](scene);
}

extern u8 Scene15_actor_tbl[];
extern u8 D_80115558[];
extern u8 D_801155A4[];
extern s16 Scene15_lift_y;
extern s16 Scene15_lift_speed;
extern void Screen_fade_start(s32);
/* Scene 0x15, step 0: frees what is on the field, starts the camera, resets the lift height and
   places the player. After 45 frames spawns the first of the scene's cast, starts a screen
   fade and an XA clip and moves to step 1. */
void Scene15_cue_start(u8 *scene) {
    u8 *player = (u8 *) &Player_work;

    switch (scene[5]) {
    case 0:
        Obj_work_flag_change(0x5E, 0x80);
        Sce_camera_start(0, 0, 0);
        Sce_camera_script = (M2C_UNK *) D_80115558;
        *(u8 **) (scene + 0xA4) = D_801155A4;
        *(s32 *) (scene + 0xC) = 0;
        D_800AD146 = 0x7F;
        Scene15_lift_y = -0x259;
        Scene15_lift_speed = 8;
        scene[0xA] = 0x80;
        scene[0xB] = 0;
        scene[5]++;
        /* fallthrough */
    case 1:
        if (Pl_control_take_try(player) != 0) {
            player[8] = 3;
            player[9] = 1;
            *(s16 *) (player + 0x438) = -0x1280;
            *(s16 *) (player + 0x43A) = -1;
            *(s16 *) (player + 0x43C) = 0x1E80;
            *(s16 *) (player + 0x440) = 0;
            *(s16 *) (player + 0x442) = 0x400;
            *(s16 *) (player + 0x444) = 0;
            player[0x448] = 0x30;
            player[0] &= 0xFD;
            player[0xBD] |= 0x10;
            *(s32 *) (player + 0x428) = *(s16 *) (player + 0x438) << 16;
            *(s32 *) (player + 0x42C) = *(s16 *) (player + 0x43A) << 16;
            *(s32 *) (player + 0x430) = *(s16 *) (player + 0x43C) << 16;
            scene[5]++;
        }
        break;
    case 2:
        if (scene[0xB] < 0x2D) {
            scene[0xB]++;
        } else {
            scene[0xB] = 0;
            Sce_actor_spawn(Scene15_actor_tbl);
            Screen_fade_start(7);
            Cd_xa_play(0x20000009);
            scene[5] = 0;
            scene[4]++;
        }
        break;
    }
    Sce_camera_move();
    Sce_cue_update();
}

s32 Cd_reading_check();
s32 Sce_skip_check();
M2C_UNK Sce_camera_move();
M2C_UNK Sce_cue_update();
M2C_UNK Sce_cue_reset();
M2C_UNK Hud_bar_free_all();
extern M2C_UNK *Sce_camera_script;
extern M2C_UNK D_801155B4;
extern M2C_UNK Scene15_cue_tbl;

/* Scene 0x15, step 1: once the drive reads (the XA clip), sets the camera script and cue list;
   then calls the current cue's routine each frame. A skip or shot 0xFF moves to step 2. */
void Scene15_cue_run(void *scene) {
    u8 flags;
    u8 substep;

    substep = M2C_FIELD(scene, u8 *, 5);
    switch (substep) {                              /* irregular */
    case 0:
        Sce_camera_move();
        if (Cd_reading_check() != 0) {
            Hud_bar_free_all();
            Sce_cue_reset();
            Sce_camera_script = &D_801155B4;
            M2C_FIELD(scene, M2C_UNK **, 0xA4) = &Scene15_cue_tbl;
            M2C_FIELD(scene, u8 *, 5) = (u8) (M2C_FIELD(scene, u8 *, 5) + 1);
        }
        break;
    case 1:
        if (M2C_FIELD(scene, u8 *, 8) != 0xFF) {
            M2C_FIELD(M2C_FIELD(scene, M2C_UNK **, 0xA4), M2C_UNK (**)(void *), 4)(scene);
            if (Sce_skip_check() != 0) {
                flags = M2C_FIELD(scene, u8 *, 0xA);
                if (!(flags & 0x80)) {
                    M2C_FIELD(scene, u8 *, 0xA) = (u8) (flags | 1);
                    M2C_FIELD(scene, u8 *, 5) = 0U;
                    M2C_FIELD(scene, u8 *, 4) = (u8) (M2C_FIELD(scene, u8 *, 4) + 1);
                }
            }
        } else {
            M2C_FIELD(scene, u8 *, 5) = 0U;
            M2C_FIELD(scene, u8 *, 4) = (u8) (M2C_FIELD(scene, u8 *, 4) + 1);
        }
        Sce_camera_move();
        break;
    }
    Sce_cue_update();
}

extern void Game_logo_kill(s32);
extern void Moji_task_kill(s32);
/* Scene 0x15, step 2: frees what is on the field, stops the XA clip, closes an open message,
   gives control and camera back, and ends the scene once any sound fade is over. */
void Scene15_end(u8 *scene) {
    switch (scene[5]) {
    case 0:
        Obj_work_flag_change(0x156, 0x80);
        Draw_scale_1();
        Cd_xa_control(0, 1, 0);
        if (*(u32 *) Moji_flag & 0x08000000) {
            Moji_task_kill(0);
            Game_logo_kill(-1);
        }
        scene[5]++;
        break;
    case 1:
        Pl_control_return(&Player_work);
        Camera_mode = 1;
        if (scene[0xA] & 1) {
            Camera_reset();
        } else {
            Camera_return_from_last();
        }
        scene[5]++;
        break;
    case 2:
        if (Sound_fade_bits == 0) {
            scene[0] = 0;
        }
        break;
    }
}

extern s16 Screen_fade_state;
/* Cue routine of scene 0x15 (part 0): allows skipping once the screen fade is over. */
void Scene15_cue_0_0(u8 *scene) {
    if (*(s32 *) (scene + 0x10) == 0) {
        scene[6] = 0;
    }
    if (scene[6] == 0 && Screen_fade_state == 0) {
        scene[0xA] &= 0x7F;
        scene[6]++;
    }
}

extern s8 Scene15_dim_time;
s32 Scene15_lift_move(s32 mode);
s32 Scene15_dim_draw(s32 mode);
extern u8 D_8011551C[];

typedef struct {
    u8 pad0[0x16];
    s16 y;
    u8 pad18[0x20 - 0x18];
    s32 fixedY;
    u8 pad24[0x3A - 0x24];
    s16 height;
} LiftPart_8010162C;

typedef struct {
    u8 pad0[6];
    u8 step;
    u8 pad7[0x10 - 7];
    s32 timer;
    u8 pad14[0x24 - 0x14];
    LiftPart_8010162C *top, *middle, *bottom, *x30, *camera;
} LiftScene_8010162C;

/* Cue routine of scene 0x15 (part 1): spawns three more of the cast, dims the screen, brings the
   lift down to the floor with two riders, waits, then takes it back up with three riders.
   The member named camera is the small object of scene slot 4; its height follows the lift. */
void Scene15_cue_0_1(LiftScene_8010162C *scene) {
    if (scene->timer == 0) {
        Sce_actor_spawn(D_8011551C);
        Sce_actor_spawn(D_8011551C - 0x3C);
        Sce_actor_spawn(D_8011551C - 0x28);
        scene->step = 0;
    }
    switch (scene->step) {
    case 0:
        if (scene->timer == 0x14) {
            Scene15_dim_time = 0;
            scene->step++;
        }
        break;
    case 1:
        if (Scene15_dim_draw(0) != 0) {
            scene->step++;
        }
        break;
    case 2:
        Scene15_dim_draw(1);
        if (Scene15_lift_move(0) != 0) {
            scene->step++;
        }
        {
            LiftPart_8010162C *rider;
            s32 height = (u16)Scene15_lift_y - 0x54;

            rider = scene->middle;
            rider->y = height;
            rider->fixedY = height << 16;
            rider = scene->bottom;
            rider->y = height;
            rider->fixedY = height << 16;
        }
        break;
    case 3:
        Scene15_dim_draw(1);
        if (scene->timer == 0xB4) {
            scene->step++;
        }
        break;
    case 4:
        Scene15_dim_draw(1);
        if (scene->timer == 0x208) {
            scene->step++;
        }
        break;
    case 5:
        Scene15_dim_draw(1);
        if (Scene15_lift_move(1) != 0) {
            scene->step++;
        }
        {
            LiftPart_8010162C *rider;
            s32 height = (u16)Scene15_lift_y;

            rider = scene->top;
            rider->y = height;
            rider->fixedY = height << 16;
            height -= 0x34;
            rider = scene->middle;
            rider->y = height;
            rider->fixedY = height << 16;
            rider = scene->bottom;
            rider->y = height;
            rider->fixedY = height << 16;
        }
        break;
    default:
        Scene15_dim_draw(1);
        break;
    }
    scene->camera->height = Scene15_lift_y;
}

extern void Small_obj_free(s32);
extern u8 D_80115508[];
/* Cue routine of scene 0x15 (part 2): on its first frame swaps part of the cast, then raises the
   small objects of scene slots 5 and 6 by 5 a frame (negative y is up). */
void Scene15_cue_0_2(u8 *scene) {
    if (*(s32 *) (scene + 0x10) == 0) {
        Big_actor_free(*(s32 *) (scene + 0x24));
        Actor_free(*(void **) (scene + 0x28));
        Actor_free(*(void **) (scene + 0x2C));
        Small_obj_free(*(s32 *) (scene + 0x34));
        Sce_actor_spawn(D_80115508);
        Sce_actor_spawn(D_80115508 + 0x28);
        Sce_actor_spawn(D_80115508 + 0x3C);
        scene[6] = 0;
    }
    *(u16 *) (*(u8 **) (scene + 0x38) + 0x3A) -= 5;
    *(u16 *) (*(u8 **) (scene + 0x3C) + 0x3A) -= 5;
}

extern s8 D_800B5318;
extern s8 D_800B5319;
extern s8 Scene15_dim_time;
extern s32 Scene15_dim_draw(s32);
/* Cue routine of scene 0x15 (part 3): frees the two raised small objects, sets the player's
   animation, shows the player and takes the dimming off the screen. */
void Scene15_cue_0_3(u8 *scene) {
    if (*(s32 *) (scene + 0x10) == 0) {
        Small_obj_free(*(s32 *) (scene + 0x38));
        Small_obj_free(*(s32 *) (scene + 0x3C));
        scene[6] = 0;
        *(u8 *) &Player_place_anim = 0x80;
        D_800B5318 = 0;
        D_800B5319 = 6;
        *(u8 *) &Player_work |= 2;
    }
    switch (scene[6]) {
    case 0:
        Scene15_dim_time = 0;
        scene[6]++;
        /* fallthrough */
    case 1:
        if (Scene15_dim_draw(2) != 0) {
            scene[6]++;
        }
        break;
    case 2:
        break;
    }
}

extern s8 Player_place_anim;

/* Cue routine of scene 0x15 (part 4): on its first frame gives the player animation 0x30. */
void Scene15_cue_0_4(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        M2C_FIELD(scene, s8 *, 6) = 0;
        Player_place_anim = 0x30;
    }
}

/* Cue routine of scene 0x15 (part 5): frees slot 3's actor, shows message 0x28 at frame 0x1E and
   at frame 0x32 plays player animation 0x81, going back to 0 when it has ended. */
void Scene15_cue_0_5(u8 *scene) {
    u8 *player = (u8 *) &Player_work;

    if (*(s32 *) (scene + 0x10) == 0) {
        Actor_free(*(void **) (scene + 0x30));
        scene[6] = 0;
    } else if (*(s32 *) (scene + 0x10) == 0x1E) {
        MojiTaskExec2(0, 0x28);
    }
    switch (scene[6]) {
    case 0:
        if (*(s32 *) (scene + 0x10) == 0x32) {
            player[0x448] = 0x81;
            player[0x168] = 0;
            player[0x169] = 0;
            scene[6]++;
        }
        break;
    case 1:
        if (*(s8 *) (player + 0xA7) == -1) {
            player[0x448] = 0;
            scene[6]++;
        }
        break;
    }
}

/* Moves the lift height one frame: mode 0 down toward -1, slowing near the floor; any other mode
   up toward -0x258, speeding up as it leaves it. Returns 1 when that end is reached. */
s32 Scene15_lift_move(s32 mode) {
    s32 done = 0;

    if (mode == 0) {
        if (Scene15_lift_y >= -1) {
            Scene15_lift_speed = 0;
        } else if (Scene15_lift_y >= -0x3C) {
            Scene15_lift_speed = 2;
        } else if (Scene15_lift_y >= -0xB4) {
            Scene15_lift_speed = 4;
        } else if (Scene15_lift_y >= -0x168) {
            Scene15_lift_speed = 6;
        }
        if (Scene15_lift_speed > 0) {
            Scene15_lift_y += Scene15_lift_speed;
        } else {
            Scene15_lift_y = -1;
            done = 1;
        }
    } else {
        if (Scene15_lift_y < -0x169) {
            Scene15_lift_speed = 6;
        } else if (Scene15_lift_y < -0xB5) {
            Scene15_lift_speed = 6;
        } else if (Scene15_lift_y < -0x3D) {
            Scene15_lift_speed = 4;
        } else if (Scene15_lift_y < 0) {
            Scene15_lift_speed = 2;
        }
        if (Scene15_lift_y >= -0x258) {
            Scene15_lift_y -= Scene15_lift_speed;
        } else {
            done = 1;
        }
    }
    return done;
}

#include "stage_fade_tag.h"
extern u8 *Draw_buf_now;
extern void SetDrawMode(void *, s32, s32, s32, void *);
/* Draws a subtractive full-screen tile to dim the picture: mode 0 darkens step by step, mode 1
   holds at 0x32, mode 2 lightens again. Returns 1 when mode 0 or 2 has finished. */
s32 Scene15_dim_draw(s32 mode) {
    u8 *tile = *(u8 **) 0x1F800070;
    u8 *drawMode;
    u8 **cursor;
    u32 *ot;
    s32 done;
    s32 level;

    tile[3] = 3;
    tile[7] = 0x60;
    *(s16 *) (tile + 8) = *(s16 *) (tile + 0xA) = 0;
    *(s16 *) (tile + 0xC) = 0x140;
    *(s16 *) (tile + 0xE) = 0xF0;
    tile[7] |= 2;
    done = 0;
    switch (mode) {
    case 0:
        if ((u8) Scene15_dim_time < 0x19) {
            level = (u8) Scene15_dim_time * 2;
        } else {
            done = 1;
            level = 0x32;
        }
        tile[4] = tile[5] = tile[6] = level;
        if ((u8) Scene15_dim_time < 0xFF) {
            Scene15_dim_time = (u8) Scene15_dim_time + 1;
        }
        break;
    case 1:
        tile[4] = tile[5] = tile[6] = 0x32;
        break;
    case 2:
        if ((u8) Scene15_dim_time < 0x19) {
            level = 0x32 - (u8) Scene15_dim_time * 2;
            tile[4] = tile[5] = tile[6] = level;
        } else {
            done = 1;
            tile[4] = tile[5] = tile[6] = 0;
        }
        if ((u8) Scene15_dim_time < 0xFF) {
            Scene15_dim_time = (u8) Scene15_dim_time + 1;
        }
        break;
    }
    cursor = (u8 **) 0x1F800070;
    drawMode = *cursor + 0x28;
    *cursor = drawMode;
    SetDrawMode(drawMode, 0, 0, 0x4F, NULL);
    *cursor += 0x28;
    ot = (u32 *) (Draw_buf_now + 0x74);
    ((FadeTag *) tile)->addr = ((FadeTag *) ot)->addr;
    ((FadeTag *) ot)->addr = (u32) tile;
    ((FadeTag *) drawMode)->addr = ((FadeTag *) ot)->addr;
    ((FadeTag *) ot)->addr = (u32) drawMode;
    return done;
}

extern s32 (*Actor00_r1_mode_tbl[])();

/* Entry: runs the mode routine, then clears the hit word at 0x35C. */
void Actor00_r1_main(void *actor) {
    Actor00_r1_mode_tbl[M2C_FIELD(actor, u8 *, 8)]();
    M2C_FIELD(actor, s32 *, 0x35c) = 0;
}

extern u8 **Actor_param_tbl;
extern u8 D_80115914[];
s32 Sight_probe_init(void *, s32, s32);
s32 Actor00_r1_play(void *);

/* Mode 0: loads the model, life (from the kind's parameter row), body box and sight probe. The
   variant picks the first action: 0 waits, 1 jumps back (with flag 0x100, which lets hits count,
   cleared until that ends), 2 starts in action 3, the one used when life is gone. */
void Actor00_r1_init(u8 *work) {
    work[0] |= 2;
    Obj_model_set((s32)work, 0);
    M2C_FIELD(work, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(work, s32 *, 0x15C) = 0x200;
    M2C_FIELD(work, s16 *, 0x15E) = 0x4210;
    M2C_FIELD(work, s16 *, 0x54) = 0;
    M2C_FIELD(work, s16 *, 0x58) = 0;
    M2C_FIELD(work, s32 *, 0x64) = 0;
    M2C_FIELD(work, s32 *, 0x44) = 0;
    M2C_FIELD(work, s32 *, 0x48) = 0;
    M2C_FIELD(work, u16 *, 0x348) = 0x10E;
    M2C_FIELD(work, s32 *, 0x34C) = 0;
    M2C_FIELD(work, s32 *, 0x350) = 0;
    M2C_FIELD(work, s32 *, 0x35C) = 0;
    M2C_FIELD(work, s32 *, 0x360) = 0;
    M2C_FIELD(work, s16 *, 0x37C) = 0;
    Sight_probe_init(work + 0x36C, 0, -0x60);
    M2C_FIELD(work, s16 *, 0x37E) = 0x12C;
    M2C_FIELD(work, s16 *, 0xB2) = M2C_FIELD(work, s16 *, 0xB0) = M2C_FIELD(work, s16 *, 0x6E) = Actor_param_tbl[work[2]][0x18];
    M2C_FIELD(work, u8 **, 0x78) = D_80115914;
    M2C_FIELD(work, s32 *, 0x10) = 0;
    switch (work[3]) {
    case 0:
        work[8] = 1;
        work[9] = 0;
        M2C_FIELD(work, s16 *, 0xA) = 0;
        Obj_anim_set(work, 0, 0);
        break;
    case 1:
        work[8] = 1;
        work[9] = 2;
        M2C_FIELD(work, s16 *, 0xA) = 0;
        Obj_anim_set(work, 0, 0);
        M2C_FIELD(work, u16 *, 0x348) &= 0xFEFF;
        break;
    case 2:
        work[8] = 1;
        work[9] = 3;
        M2C_FIELD(work, s16 *, 0xA) = 0;
        Obj_anim_set(work, 0, 0);
        break;
    }
    Actor00_r1_play(work);
}

s32 Actor00_r1_damage_take(u8 *work);
void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
extern void (*Actor00_r1_act_tbl[])(void *);

typedef struct { s16 x, y, z, pad; } Vec16_8010A9EC;
typedef struct { s32 x, y, z, pad; } Vec32_8010A9EC;

typedef struct {
    u16 flags;
    s16 chance;
    s16 tick;
    u8 pad6[4];
    s16 wait;
    Vec16_8010A9EC mark;
    s32 markWork;
    u8 pad18[0x36 - 0x18];
    u16 rest;
} State_8010A9EC;

typedef struct {
    u8 state, slot;
    u8 pad2[4];
    u8 x6;
    u8 pad7[2];
    u8 routine, stage, sub;
    u8 padC[8];
    Vec16_8010A9EC pos;
    Vec32_8010A9EC fixed;
    Vec16_8010A9EC prevPos;
    Vec32_8010A9EC prevFixed;
    u8 pad44[0x54 - 0x44];
    Vec16_8010A9EC turn;
    Vec16_8010A9EC prevTurn;
    u8 pad64[0x80 - 0x64];
    u32 distance;
    u8 pad84[0xAC - 0x84];
    u8 action, prevAction;
    u8 padAE[0x15E - 0xAE];
    s16 x15E;
    u8 pad160[0x348 - 0x160];
    State_8010A9EC work;
} Actor_8010A9EC;

/* Mode 1: saves the last pose, takes damage while flags 4 and 0x100 are both set, and runs the action.
   Flag 1 means the action is done: actions 0, 1, 2 and 4 are followed by action 4. After the count at
   work + 0x36 runs out the actor is freed once it is far away and not marked as on screen. Then it
   animates, draws the shadow and, with flag 2, adds a hit sphere 0x28 above itself.
   The height is worked out before a `do { } while (0)` around the store and the call: only that form
   gives the original instruction order. */
s32 Actor00_r1_play(void *arg) {
    Actor_8010A9EC *actor = arg;
    State_8010A9EC *work;
    s32 y;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevTurn = actor->turn;
    actor->x15E = 0x4210;
    actor->work.chance = rand();
    work = &actor->work;
    if ((actor->work.flags & 0x104) == 0x104) {
        Actor00_r1_damage_take((u8 *)actor);
    }
    Actor00_r1_act_tbl[actor->routine](actor);
    if (actor->work.flags & 1) {
        switch (actor->routine) {
        case 0:
        case 1:
        case 2:
        case 4:
            actor->routine = 4;
            break;
        }
        *(s16 *)&actor->stage = 0;
        work->flags &= 0xFFFE;
    }
    if (work->rest == 0 && actor->distance > 0x800000 && !(actor->x6 & 0x80)) {
        Actor_free(actor);
    }
    if (work->wait != 0) {
        work->wait--;
    }
    if (work->rest != 0) {
        work->rest--;
    }
    if (actor->prevAction != actor->action) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step((UpdateActor *)actor);
    }
    if (actor->state & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->state & 1) {
        if (work->flags & 2) {
            work->mark = actor->pos;
            y = (u16)work->mark.y - 0x28;
            do {
                work->mark.y = y;
                Hit_sphere_add(&work->mark, 0x28, 0, 0x8000, actor->slot, &work->markWork, 0x04000000, 0x800000, 0x80);
            } while (0);
        }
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
 * These bodies recur across the whole game -- Actor00_r1_free alone has 144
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
s32  Talk_start(void *, s32, s32, s32);
s16  Angle_turn_step(s16, s16, s16);
void Vec_offset_by_heading(OFS *, s16, s16, s32, s32);
s32  MojiTaskExec2(s32, s32);

/* Mode 2 (remove): gives the actor's slot back. */
void Actor00_r1_free(void) {
    ((s32 (*)())Actor_free)();
}

#include "stage_bits_state.h"
/* Waits, holding animation 0, until flag 0x10 is set or the hit word shows damage; then marks the
   action done. */
void Actor00_r1_act_wait(u8 *actor) {
    BitsState *state = (BitsState *) (actor + 0x348);

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        actor[0xAC] = 0;
    case 1:
        if ((state->flags & 0x10) || (state->unk14 & 0xFFFFFF)) {
            state->flags |= 1;
        }
        break;
    }
}

void Obj_move_by_heading(void *, s32, s32, s32);
s32 Obj_map_collide(void *);

/* Leaps forward: crouches, rises and falls along an arc (a wall stops the forward speed), lands,
   recovers, then marks the action done and sets flags 8 and 0x100. */
void Actor00_r1_act_leap(HopActor *actor) {
    HopState *state = &actor->state;
    s32 contact;

    switch (actor->step) {
    case 0:
        actor->step++;
        actor->action = 0x21;
        actor->speedX = 13;
        actor->speedY = -24;
        actor->x110 = 7;
        state->timer = 4;
        state->x8 = 0;
        state->flags &= ~8;
        /* fallthrough */
    case 1:
        if (--state->timer >= 0) {
            if (state->timer < 2) {
                Obj_move_by_heading(actor, actor->speedX, actor->speedY, 0);
                Obj_map_collide(actor);
            }
            break;
        }
        state->timer = 7;
        actor->action = 0x22;
        actor->step++;
        /* fallthrough */
    case 2:
        state->timer--;
        actor->speedY = (4 - state->timer) << 3;
        Obj_move_by_heading(actor, actor->speedX * 16, actor->speedY * 16, 0);
        contact = Obj_map_collide(actor);
        if (contact) {
            if (contact & 0xF00) {
                actor->speedX = 0;
            }
            if ((contact & 0x1000) && state->timer <= 0) {
                state->timer = 18;
                actor->action = 0x23;
                actor->step++;
            }
        }
        break;
    case 3:
        if (--state->timer < 0) {
            actor->x110 = 6;
            state->flags |= 0x109;
        }
        break;
    }
}

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 tick;
    u8 pad6[2];
    s16 x8;
} State_8010AECC;

typedef struct {
    u8 pad0[0xA];
    u8 stage;
    u8 padB[0x44 - 0xB];
    s16 speed, rise;
    u8 pad48[0xAC - 0x48];
    u8 action;
    u8 padAD[0x110 - 0xAD];
    u8 x110;
    u8 pad111[0x348 - 0x111];
    State_8010AECC state;
} Actor_8010AECC;

/* Leaps back: crouches for four frames, leaps away from where it faces (the rise grows by 8 a frame
   from a negative start), lands, waits and gets up; then the action is done.
   In stage 2 the new count stays in a whole-number local, read without its sign: reading the field
   back after `tick--` would extend the sign first, two instructions more. */
void Actor00_r1_act_leap_back(Actor_8010AECC *actor) {
    State_8010AECC *state = &actor->state;
    s32 hit;
    s32 n;

    switch (actor->stage) {
    case 0:
        actor->action = 0x25;
        actor->speed = -0xB;
        actor->rise = -0x18;
        actor->x110 = 7;
        actor->stage++;
        state->tick = 4;
        state->x8 = 0;
        state->flags &= 0xFFF7;
    case 1:
        state->tick--;
        if (state->tick >= 0) {
            if (state->tick < 2) {
                Obj_move_by_heading(actor, actor->speed, actor->rise, 0);
                Obj_map_collide(actor);
            }
            break;
        }
        state->tick = 0xB;
        actor->action = 0x26;
        actor->stage++;
    case 2:
        n = (u16)state->tick - 1;
        state->tick = n;
        actor->rise = (8 - n) * 8;
        Obj_move_by_heading(actor, actor->speed << 4, actor->rise << 4, 0);
        hit = Obj_map_collide(actor);
        if (hit != 0) {
            if (hit & 0xF00) {
                actor->speed = 0;
            }
            if (hit & 0x1000) {
                if (state->tick <= 0) {
                    state->tick = 0x26;
                    actor->action = 0x27;
                    actor->stage++;
                }
            }
        }
        break;
    case 3:
        state->tick--;
        if (state->tick >= 0) {
            break;
        }
        state->tick = 0x11;
        actor->action = 0x28;
        actor->stage++;
    case 4:
        state->tick--;
        if (state->tick < 0) {
            state->flags |= 0x109;
            actor->x110 = 6;
        }
        break;
    }
}

s32 Hit_side_calc(void *, void *, s16, s32);
extern u8 D_80115920[];
extern u8 D_80115924[][4];
void Obj_drops_row_spawn(void *, void *, s32);

typedef struct { s16 x, y, z, pad; } Vec16_8010B0C4;

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 tick;
    u8 pad6[2];
    s16 x8;
    u8 padA[0x14 - 0xA];
    s32 hit;
    u8 pad18[4];
    u8 from[0x18];
    s16 dropped;
} State_8010B0C4;

typedef struct {
    u8 pad0[0xA];
    u8 stage, sub;
    u8 padC[8];
    Vec16_8010B0C4 pos;
    u8 pad1C[0x44 - 0x1C];
    s16 speed, rise;
    u8 pad48[6];
    s16 fall;
    u8 pad50[6];
    s16 angle;
    u8 pad58[0xA4 - 0x58];
    u8 xA4;
    u8 padA5[7];
    u8 action;
    u8 padAD[0x110 - 0xAD];
    u8 x110;
    u8 pad111[0x15E - 0x111];
    s16 x15E;
    u8 pad160[0x180 - 0x160];
    Vec16_8010B0C4 parts[57];
    State_8010B0C4 state;
} Actor_8010B0C4;

/* The action the damage routine sets when life is gone. It hops (turning first by the side of the hit,
   if one started the hop), and on landing it can throw out pickups, at most three times and never on
   the first landing. It then lies in step 4, starting puffs at four joints four times in every 64
   frames (no more after the third drop), until a hit with bit 0x20000000 starts another hop.
   Step 0 writes the speed twice, as the original does. */
void Actor00_r1_act_die(Actor_8010B0C4 *actor) {
    State_8010B0C4 *state = &actor->state;
    s32 i;
    u8 *effect;
    s32 hit;

    switch (actor->stage) {
    case 4:
        if (!(state->hit & 0x20000000)) {
            if (state->tick == D_80115920[actor->sub] && state->dropped < 3) {
                for (i = 0; i < 4; i++) {
                    effect = Effect_alloc();
                    if (effect == NULL) {
                        break;
                    }
                    effect[0] = 3;
                    effect[2] = 0x83;
                    effect[3] = 0;
                    *(s16 *)(effect + 0x1C) = actor->parts[D_80115924[actor->sub][i]].x;
                    *(s16 *)(effect + 0x1E) = actor->parts[D_80115924[actor->sub][i]].y - i * 0xC;
                    *(s16 *)(effect + 0x20) = actor->parts[D_80115924[actor->sub][i]].z;
                }
                actor->sub = (actor->sub + 1) & 3;
            }
            state->tick = (state->tick + 1) & 0x3F;
            break;
        }
        hit = Hit_side_calc(&actor->pos, state->from, actor->angle, 0);
        if (hit & 0xFFFF0000) {
            actor->angle = (hit + 0x800) & 0xFFF;
        } else {
            actor->angle = hit;
        }
        *(s16 *)&actor->stage = 0;
    case 0:
        actor->action = 4;
        actor->speed = -0x100;
        actor->rise = 0x300;
        actor->sub = 0;
        actor->x110 = 7;
        actor->stage++;
        state->x8 = 0;
        state->tick = 0;
        state->flags = (state->flags | 0x20) & 0xFFB3;
        actor->speed = 0x100;
        actor->rise = -0x300;
        actor->fall = 0x80;
        Sound_call2(0xA2, (s16 *)&actor->pos);
    case 1:
    case 2:
        Obj_move_by_heading(actor, actor->speed, actor->rise, 0);
        actor->rise += actor->fall;
        hit = Obj_map_collide(actor);
        if (hit != 0) {
            if (hit & 0xF00) {
                actor->angle = (actor->angle + 0x800) & 0xFFF;
            }
            if (hit & 0x1000) {
                if (!(state->flags & 0x40)) {
                    state->flags |= 0x40;
                    if ((state->flags & 0x80) && state->dropped < 3) {
                        state->dropped++;
                        Obj_drops_row_spawn(actor, &actor->pos, 1);
                    }
                    state->flags |= 0x80;
                }
                Sound_call2(0xDA, (s16 *)&actor->pos);
                actor->speed = 0x60;
                actor->rise = -0x200;
                actor->stage++;
            }
        }
        break;
    case 3:
        if (actor->xA4 == 0) {
            actor->sub = 0;
            actor->action = 5;
            actor->stage++;
        }
        break;
    }
    actor->x15E = 0x190C;
}

typedef struct { u8 b[8]; } Bytes8_8010B438;
typedef struct { s32 w[4]; } Words4_8010B438;

/* Runs away from the player: turns its heading to point away from them and moves forward. On a wall or a change
   of floor height over 0x10 it goes back to its last position and turns round. On a frame where the random
   halfword is a multiple of 0x200 it changes to action 1, the leap forward. */
void Actor00_r1_act_back_away(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *player = (u8 *)&Player_work;
    s32 hit;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        *(s16 *)(actor + 0x44) = 0xC0;
        *(s16 *)(actor + 0x66) = 0x18;
        actor[0xAC] = 9;
    case 1:
        *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(player + 0x14, actor + 0x14, *(s16 *)(actor + 0x56), 0x18)) & 0xFFF;
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), 0, 0);
        hit = Obj_map_collide(actor);
        *(s32 *)(actor + 0x20) = (*(s16 *)(actor + 0x16) = Obj_ground_height_get(actor)) << 16;
        if ((hit & 0xF00) || ((*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E)) >= 0 ? (*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E)) : -(*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E))) > 0x10) {
            *(Bytes8_8010B438 *)(actor + 0x14) = *(Bytes8_8010B438 *)(actor + 0x2C);
            *(Words4_8010B438 *)(actor + 0x1C) = *(Words4_8010B438 *)(actor + 0x34);
            *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + 0x800) & 0xFFF;
        }
        if (!(*(u16 *)(state + 2) & 0x1FF)) {
            actor[9] = 1;
            *(s16 *)(actor + 0xA) = 0;
        }
        break;
    }
}

extern u8 D_80115934[];
s32 Hit_side_calc(void *, void *, s16, s32);

/* Takes the damage in the hit word; only hits with a bit of 0x38000000 lower the life. At no life
   left it starts four puffs and sets action 3. Otherwise, with flag 8, a hit with bit 0x20000000 or
   enough added-up damage (parameter byte 0x19) turns the actor and sets action 2 (leap back) for a hit from
   the front or action 1 (leap forward) for one from behind. Flashes the colour. Returns 1 always. */
s32 Actor00_r1_damage_take(u8 *work) {
    u8 *st = work + 0x348;
    s32 damage = M2C_FIELD(work, s32 *, 0x35C) & 0xFFFFFF;
    s16 i;
    s32 turn;
    u8 *part;
    u8 *joint1;
    u8 *joint2;
    u8 *joint3;

    if (damage != 0) {
        if (M2C_FIELD(work, s32 *, 0x35C) & 0x38000000) {
            M2C_FIELD(work, s16 *, 0xB2) = M2C_FIELD(work, u16 *, 0x6E);
            M2C_FIELD(work, s16 *, 0x6E) -= damage;
            if (M2C_FIELD(work, s16 *, 0x6E) <= 0) {
                M2C_FIELD(work, s16 *, 0x6E) = M2C_FIELD(work, s16 *, 0xB2) = -1;
                M2C_FIELD(work, u16 *, 0x348) &= 0xFFF3;
                damage = Actor_param_tbl[work[2]][0x19];
                for (i = 0; i < 4; i++) {
                    part = (u8 *)Effect_alloc();
                    if (part == NULL) {
                        break;
                    }
                    part[0] = 1;
                    part[2] = 0x83;
                    part[3] = 3;
                    joint1 = work + D_80115934[i] * 8;
                    M2C_FIELD(part, u16 *, 0x1C) = M2C_FIELD(joint1, u16 *, 0x180);
                    joint2 = work + D_80115934[i] * 8;
                    M2C_FIELD(part, u16 *, 0x1E) = M2C_FIELD(joint2, u16 *, 0x182) - i * 12;
                    joint3 = work + D_80115934[i] * 8;
                    M2C_FIELD(part, u16 *, 0x20) = M2C_FIELD(joint3, u16 *, 0x184);
                }
                work[9] = 3;
                M2C_FIELD(work, s16 *, 0xA) = 0;
            }
            if (M2C_FIELD(st, u16 *, 0) & 8) {
                M2C_FIELD(st, s16 *, 0xA) += damage;
                if ((M2C_FIELD(st, s32 *, 0x14) & 0x20000000) || M2C_FIELD(st, s16 *, 0xA) >= Actor_param_tbl[work[2]][0x19]) {
                    Sound_call2(0xA2, (void *)(work + 0x14));
                    turn = Hit_side_calc(work + 0x14, st + 0x1C, M2C_FIELD(work, s16 *, 0x56), 0);
                    M2C_FIELD(work, s16 *, 0x56) = turn + 0x800;
                    if (turn & 0xFFFF0000) {
                        work[9] = 1;
                    } else {
                        work[9] = 2;
                    }
                    M2C_FIELD(st, s16 *, 0xA) = 0;
                }
                M2C_FIELD(work, s16 *, 0xA) = 0;
            } else {
                Sound_call2(0xA0, (void *)(work + 0x14));
            }
            M2C_FIELD(work, s16 *, 0x15E) = 0x7FFF;
        } else {
            Sound_call2(0xA3, (void *)(work + 0x14));
        }
    }
    return 1;
}

extern void (*Actor00_r2_v_tbl[])(UpdateActor *, void *, void *);
extern u8 Scene_work[];
/* Entry of the routine: keeps last frame's position and turn, runs the variant's (byte 3) code with the
 * scene record and the actor's work block at 0x348, then starts or steps the animation. */
void Actor00_r2_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    Actor00_r2_v_tbl[actor->pad3[0]](actor, Scene_work, &actor->state);
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
}

void Obj_model_set(s32, s32);
/* Variant 0 (byte 3): holds the first frame of animation 0x19 until the scene reaches part 5, then lets
 * it play. Byte 8 is its step here. Draws a shadow each frame. */
void Actor00_r2_v0_run(UpdateActor *actor, u8 *scene) {
    switch (actor->routine) {
    case 0:
        actor->flags |= 2;
        Obj_model_set((s32) actor, 0);
        *(s32 *) ((u8 *) actor + 0x158) = 0x02000200;
        *(s32 *) ((u8 *) actor + 0x15C) = 0x200;
        actor->x15E = 0x4210;
        actor->action = 0x19;
        *(s32 *) ((u8 *) actor + 0x78) = 0;
        actor->prevAction = 0xFF;
        actor->routine++;
        break;
    case 1:
        actor->prevAction = 0xFF;
        if (scene[9] == 5) {
            actor->routine++;
        }
        break;
    case 2:
        break;
    }
    Shadow_queue_obj(actor, 0x28, 0x200, 0);
}

/* Variant 1: sets animation 9 and, once the scene reaches part 5, moves forward every frame for as long
 * as the actor lives. */
void Actor00_r2_v1_run(UpdateActor *actor, void *scene) {
    u8 routine;

    routine = actor->routine;
    switch (routine) {                              /* irregular */
    case 0:
        actor->flags |= 2;
        Obj_model_set((s32) actor, 0);
        M2C_FIELD(actor, s32 *, 0x158) = 0x02000200;
        M2C_FIELD(actor, s32 *, 0x15C) = 0x200;
        actor->x15E = 0x4210;
        actor->action = 9;
        M2C_FIELD(actor, s32 *, 0x78) = 0;
        actor->prevAction = 0xFF;
        actor->routine += 1;
        break;
    case 1:
        if (M2C_FIELD(scene, u8 *, 9) == 5) {
            Obj_move_by_heading(actor, 0x80, 0, 0);
        }
        break;
    }
    Shadow_queue_obj(actor, 0x28, 0x200, 0);
}

extern void (*Actor00_r2_v2_mode_tbl[])(UpdateActor *);
/* Runs the script routine for byte 8, then draws a shadow once that script has set the second halfword
 * of the work block. */
void Actor00_r2_v2_run(UpdateActor *actor, s32 unused, s16 *work) {
    Actor00_r2_v2_mode_tbl[actor->routine](actor);
    if (work[1] != 0) {
        Shadow_queue_obj(actor, 0x28, 0x200, 0);
    }
}

/* Script routine 0: loads the model, sets animation 0x10 with the shadow off, and goes to the next
 * routine when scene byte 6 becomes 4. Byte 9 is the step. */
void Actor00_r2_v2_init(u8 *actor, u8 *scene, s16 *work) {
    switch (actor[9]) {
    case 0:
        actor[0] |= 2;
        Obj_model_set((s32) actor, 0);
        *(s32 *) (actor + 0x158) = 0x02000200;
        *(s32 *) (actor + 0x15C) = 0x200;
        *(s16 *) (actor + 0x15E) = 0x4210;
        actor[0xAC] = 0x10;
        *(s32 *) (actor + 0x78) = 0;
        actor[0xAD] = 0xFF;
        work[1] = 0;
        actor[9]++;
        break;
    case 1:
        if (scene[6] == 4) {
            actor[9] = 0;
            actor[8]++;
        }
        break;
    }
}

RODATA_FILE(01);
typedef struct { s16 timer; s16 fire; } Phase_80103168;

/* Ten steps: runs forward while turning, jumps down to height -0x34, runs, then jumps down again to
 * height -1 and goes to the next routine. Turns the shadow on 5 frames into the second jump. */
void Actor00_r2_v2_jump_down(void *arg, void *unused, Phase_80103168 *work) {
#define actor ((UpdateActor *)arg)
    switch (actor->step) {
    case 0:
        actor->action = 2;
        work->timer = 0;
        actor->step++;
    case 1:
        if (work->timer < 6) {
            actor->rot.y += 0x20;
            work->timer++;
        } else {
            actor->step++;
        }
        Obj_move_by_heading(actor, 0x80, 0, 0);
        break;
    case 2:
        actor->action = 7;
        work->timer = 0;
        actor->step++;
    case 3:
        if (work->timer < 8) {
            Obj_move_by_heading(actor, 0x30, 0x40, 0);
            work->timer++;
        } else {
            actor->step++;
        }
        break;
    case 4:
        actor->action = 8;
        actor->pos.y = -0x34;
        actor->fixed.y = -0x34 << 16;
        if (actor->seqCode == -1) {
            actor->step++;
        }
        break;
    case 5:
        actor->action = 2;
        work->timer = 0;
        actor->step++;
    case 6:
        if (work->timer < 0x14) {
            Obj_move_by_heading(actor, 0x80, 0, 0);
            work->timer++;
        } else {
            actor->step++;
        }
        break;
    case 7:
        actor->action = 7;
        work->timer = 0;
        actor->step++;
    case 8:
        if (work->timer == 5) {
            work->fire = 1;
        }
        if (work->timer < 0xD) {
            Obj_move_by_heading(actor, 0x30, 0x40, 0);
            work->timer++;
        } else {
            actor->step++;
        }
        break;
    case 9:
        actor->action = 8;
        actor->pos.y = -1;
        actor->fixed.y = -1 << 16;
        if (actor->seqCode == -1) {
            actor->step = 0;
            actor->routine++;
        }
        break;
    }
#undef actor
}

/* Runs forward 12 frames, then 6 more while turning, then sets scene byte 7 to 1 and goes to the next
 * routine. */
void Actor00_r2_v2_run_turn(u8 *actor, u8 *scene, s16 *timer) {
    switch (actor[9]) {
    case 0:
        actor[0xAC] = 2;
        *timer = 0;
        actor[9]++;
        /* fallthrough */
    case 1:
        if (*timer < 0xC) {
            Obj_move_by_heading(actor, 0x80, 0, 0);
            (*timer)++;
        } else {
            actor[9]++;
        }
        break;
    case 2:
        actor[0xAC] = 1;
        *timer = 0;
        actor[9]++;
        /* fallthrough */
    case 3:
        if (*timer < 6) {
            *(u16 *) (actor + 0x56) -= 0x80;
            Obj_move_by_heading(actor, 0x40, 0, 0);
            (*timer)++;
        } else {
            scene[7] = 1;
            *timer = 0;
            actor[9] = 0;
            actor[8]++;
        }
        break;
    }
}

/* Sets animation 0x12 and goes to the next routine once the timer reaches 0x39. */
void Actor00_r2_v2_pose(u8 *actor, u8 *unused, s16 *timer) {
    switch (actor[9]) {
    case 0:
        actor[0xAC] = 0x12;
        actor[0x110] = 8;
        actor[9]++;
        /* fallthrough */
    case 1:
        if (*timer < 0x39) {
            (*timer)++;
        } else {
            actor[9] = 0;
            actor[8]++;
        }
        break;
    }
}

/* Turns for 3 frames while moving backward, sets scene byte 7 to 2, then keeps backing away until that
 * byte is 3 and goes to the next routine. */
void Actor00_r2_v2_back_away(void *actor, void *scene, s16 *timer) {
    u8 step;

    step = M2C_FIELD(actor, u8 *, 9);
    switch (step) {                              /* irregular */
    case 0:
        *timer = 0;
        M2C_FIELD(actor, s8 *, 0xAC) = 0x13;
        M2C_FIELD(actor, u8 *, 9) = (u8) (M2C_FIELD(actor, u8 *, 9) + 1);
        /* fallthrough */
    case 1:
        if (*timer < 3) {
            M2C_FIELD(actor, u16 *, 0x56) = (u16) (M2C_FIELD(actor, u16 *, 0x56) + 0xC0);
            Obj_move_by_heading(actor, -0x30, 0, 0);
            *timer = (u16) *timer + 1;
            return;
        }
        M2C_FIELD(scene, u8 *, 7) = 2U;
        M2C_FIELD(actor, u8 *, 9) = (u8) (M2C_FIELD(actor, u8 *, 9) + 1);
        return;
    case 2:
        if (M2C_FIELD(scene, u8 *, 7) == 3) {
            M2C_FIELD(actor, u8 *, 9) = 0U;
            M2C_FIELD(actor, u8 *, 8) = (u8) (M2C_FIELD(actor, u8 *, 8) + 1);
            return;
        }
        Obj_move_by_heading(actor, -0x37, 0, 0);
        return;
    }
}

typedef struct {
    u8 pad00[9];
    u8 step;
    u8 pad0A[0xC];
    s16 y;
    u8 pad18[8];
    s32 fixedY;
    u8 pad24[0x32];
    u16 angle;
    u8 pad58[0x4C];
    u8 frame;
    u8 padA5[2];
    s8 hold;
    u8 padA8[4];
    u8 action;
    u8 padAD[0x63];
    u8 speed;
} Actor_80103630;

typedef struct {
    s16 timer;
    s16 count;
} Work_80103630;

/* Script routine: moves backward, turns, climbs up to height -0x34 during animation 0x15, then walks
 * and turns again and stays in animation 0x16. */
void Actor00_r2_v2_climb(void *arg, s32 unused, void *block) {
    Actor_80103630 *actor = arg;
    Work_80103630 *work = block;

    switch (actor->step) {
    case 0:
        work->timer = 0;
        actor->action = 1;
        actor->step++;
    case 1:
        if (work->timer < 0xF) {
            Obj_move_by_heading(actor, -0x30, 0, -0x30);
            work->timer++;
        } else {
            work->timer = 0;
            actor->step++;
        }
        break;
    case 2:
        if (work->timer < 0xC) {
            actor->angle -= 0x80;
            work->timer++;
        } else {
            work->timer = 0;
            actor->speed = 6;
            actor->step++;
        }
        break;
    case 3:
        if (work->timer < 4) {
            Obj_move_by_heading(actor, 0x40, 0, 0);
            work->timer++;
        } else {
            actor->step++;
        }
        break;
    case 4:
        work->timer = 0;
        actor->action = 0x15;
        actor->step++;
        break;
    case 5:
        if (actor->frame == 0x12) {
            work->count = 0;
        }
        if (actor->frame >= 0xA && actor->frame <= 0x1A) {
            Obj_move_by_heading(actor, 0x30, -0x30, 0);
        } else if (actor->frame == 0x1B) {
            actor->y = -0x34;
            actor->fixedY = -0x34 << 16;
        }
        if (actor->hold == -1) {
            actor->step++;
        }
        break;
    case 6:
        work->timer = 0;
        actor->action = 1;
        actor->step++;
    case 7:
        if (work->timer < 0x20) {
            actor->angle -= 0x20;
            Obj_move_by_heading(actor, 0x38, 0, 0);
            work->timer++;
        } else {
            actor->step++;
        }
        break;
    case 8:
        work->timer = 0;
        actor->action = 1;
        actor->step++;
    case 9:
        if (work->timer < 4) {
            actor->angle -= 0x100;
            work->timer++;
        } else {
            actor->step++;
        }
        break;
    case 10:
        actor->action = 0x16;
        break;
    }
}

extern void (*Actor00_r2_v3_mode_tbl[])(UpdateActor *);
/* Runs the script routine for byte 8, then draws a shadow once that script has set the second halfword
 * of the work block. */
void Actor00_r2_v3_run(UpdateActor *actor, s32 unused, s16 *flags) {
    Actor00_r2_v3_mode_tbl[actor->routine](actor);
    if (flags[1] != 0) {
        Shadow_queue_obj(actor, 0x28, 0x200, 0);
    }
}

/* Script routine 0 of variant 3: loads the model with the shadow off and spins until scene byte 6 is 3,
 * turns on to heading 0xC00, then waits for byte 6 to be 4 before the next routine. */
void Actor00_r2_v3_init(u8 *actor, u8 *scene, u8 *work) {
    s32 angle;

    switch (actor[9]) {
    case 0:
        actor[0] |= 2;
        Obj_model_set((s32)actor, 0);
        M2C_FIELD(actor, s32 *, 0x158) = 0x02000200;
        M2C_FIELD(actor, s32 *, 0x15C) = 0x200;
        M2C_FIELD(actor, s16 *, 0x15E) = 0x4210;
        actor[0xAC] = 9;
        actor[0xAD] = 0xFF;
        M2C_FIELD(actor, s32 *, 0x78) = 0;
        actor[0x110] = 7;
        M2C_FIELD(work, s16 *, 2) = 0;
        actor[9]++;
        break;
    case 1:
        M2C_FIELD(actor, u16 *, 0x56) += 0x80;
        if (scene[6] == 3) {
            actor[9]++;
        }
        break;
    case 2:
        angle = M2C_FIELD(actor, u16 *, 0x56) + 0x80;
        M2C_FIELD(actor, u16 *, 0x56) = angle;
        if ((angle & 0xFFF) > 0xC00) {
            M2C_FIELD(actor, u16 *, 0x56) = 0xC00;
            actor[9]++;
        }
        break;
    case 3:
        if (scene[6] == 4) {
            actor[9] = 0;
            actor[8]++;
        }
        break;
    }
}

typedef struct { s16 timer; s16 fire; } Phase_80103A3C;

/* Ten steps: runs forward, jumps down to height -0x34, runs while turning, jumps down again to height -1
 * and goes to the next routine. Turns the shadow on 5 frames into the second jump. */
void Actor00_r2_v3_jump_down(void *arg, void *unused, Phase_80103A3C *work) {
#define actor ((UpdateActor *)arg)
    switch (actor->step) {
    case 0:
        work->timer = 0;
        actor->action = 9;
        actor->step++;
    case 1: {
        s16 timer = work->timer;

        if (timer < 0xC) {
            work->timer = timer + 1;
        } else {
            actor->step++;
        }
        Obj_move_by_heading(actor, 0x80, 0, 0);
        break;
    }
    case 2:
        actor->action = 7;
        work->timer = 0;
        actor->step++;
    case 3:
        if (work->timer < 8) {
            Obj_move_by_heading(actor, 0x30, 0x40, 0);
            work->timer++;
        } else {
            actor->step++;
        }
        break;
    case 4:
        actor->action = 8;
        actor->pos.y = -0x34;
        actor->fixed.y = -0x34 << 16;
        if (actor->seqCode == -1) {
            actor->step++;
        }
        break;
    case 5:
        actor->action = 9;
        work->timer = 0;
        actor->step++;
    case 6:
        if (work->timer < 0x18) {
            actor->rot.y += 8;
            work->timer++;
        } else {
            actor->step++;
        }
        Obj_move_by_heading(actor, 0x80, 0, 0);
        break;
    case 7:
        actor->action = 7;
        work->timer = 0;
        actor->step++;
    case 8:
        if (work->timer == 5) {
            work->fire = 1;
        }
        if (work->timer < 0xD) {
            Obj_move_by_heading(actor, 0x30, 0x40, 0);
            work->timer++;
        } else {
            actor->step++;
        }
        break;
    case 9:
        actor->action = 8;
        actor->pos.y = -1;
        actor->fixed.y = -1 << 16;
        if (actor->seqCode == -1) {
            actor->step = 0;
            actor->routine++;
        }
        break;
    }
#undef actor
}

/* Runs forward, plays two animations (5 then 0x23) with a wait between, turns for 16 frames, moves on
 * at a slower speed for 0x2E frames and goes to the next routine. */
void Actor00_r2_v3_run_turn(u8 *actor, s32 unused, s16 *timer) {
    switch (actor[9]) {
    case 0:
        actor[0xAC] = 9;
        *timer = 0;
        actor[9]++;
        /* fallthrough */
    case 1:
        if (*timer < 4) {
            *(s16 *)(actor + 0x56) += 8;
            (*timer)++;
        } else {
            actor[9]++;
        }
        Obj_move_by_heading(actor, 0x80, 0, 0);
        break;
    case 2:
        actor[0xAC] = 5;
        *timer = 0;
        actor[9]++;
        break;
    case 3:
        if (*(s8 *)(actor + 0xA7) != -1) {
            Obj_move_by_heading(actor, 0x40, 0, 0);
        } else {
            actor[9]++;
        }
        break;
    case 4:
        if (*timer < 0x32) {
            (*timer)++;
        } else {
            actor[9]++;
        }
        break;
    case 5:
        actor[0xAC] = 0x23;
        actor[0x110] = 8;
        *timer = 0;
        actor[9]++;
        break;
    case 6:
        if (*(s8 *)(actor + 0xA7) == -1) {
            actor[9]++;
        }
        break;
    case 7:
        actor[0xAC] = 0x14;
        *timer = 0;
        actor[9]++;
        /* fallthrough */
    case 8:
        if (*timer < 0x10) {
            *(s16 *)(actor + 0x56) += 0x72;
            (*timer)++;
        } else {
            *timer = 0;
            actor[9]++;
        }
        break;
    case 9:
        if (*timer < 0x2E) {
            (*timer)++;
        } else {
            actor[9] = 0;
            actor[8]++;
        }
        Obj_move_by_heading(actor, 0x30, 0, 0);
        break;
    }
}

typedef struct {
    s16 timer, x2;
} LandingWork_80103E24;

/* Climbs up to height -0x34 during animation 0x15, turns while moving forward, and ends at heading 0xC00
 * holding animation 0x17. */
void Actor00_r2_v3_climb(UpdateActor *actor, s32 unused, LandingWork_80103E24 *work) {
    switch (actor->step) {
    case 0:
        work->timer = 0;
        actor->action = 0x15;
        actor->step++;
        break;
    case 1:
        if (actor->seq0 == 0x12) {
            work->x2 = 0;
        }
        if (actor->seq0 >= 0xA && actor->seq0 <= 0x1A) {
            Obj_move_by_heading(actor, 0x30, -0x30, 0);
        } else if (actor->seq0 == 0x1B) {
            actor->pos.y = -0x34;
            actor->fixed.y = -0x34 << 16;
        }
        if (actor->seqCode == -1) {
            actor->step++;
        }
        break;
    case 2:
        actor->action = 0x14;
        work->timer = 0;
        actor->step++;
    case 3:
        if (work->timer < 0x10) {
            work->timer++;
        } else {
            work->timer = 0;
            actor->step++;
        }
        actor->rot.y -= 0x38;
        Obj_move_by_heading(actor, 0x10, 0, 0);
        break;
    case 4:
        if (work->timer < 0xA) {
            work->timer++;
        } else {
            work->timer = 0;
            actor->step++;
        }
        Obj_move_by_heading(actor, 0x40, 0, 0);
        break;
    case 5:
        actor->rot.y = 0xC00;
        actor->action = 0x17;
        break;
    }
}

extern s32 (*Actor00_r6_mode_tbl[])();

/* Runs the routine for byte 8 (init, play, free), then clears the hit word at 0x33C. */
void Actor00_r6_main(void *actor) {
    Actor00_r6_mode_tbl[M2C_FIELD(actor, u8 *, 8)]();
    M2C_FIELD(actor, s32 *, 0x33c) = 0;
}

s32 Obj_work_get(s32);
void Actor00_r6_play(u8 *);
extern u8 Actor00_r6_body_box[];

/* Sets the actor up: model, life from the per-kind table, sight probe, home point (its start position)
 * and owner (the object named by script byte 0xC). Starts in action 2 and runs one frame. */
void Actor00_r6_init(u8 *actor) {
    u8 **table;
    s32 kind;

    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    M2C_FIELD(actor, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(actor, s32 *, 0x15C) = 0x200;
    M2C_FIELD(actor, s16 *, 0x15E) = 0x4210;
    M2C_FIELD(actor, s16 *, 0x54) = 0;
    M2C_FIELD(actor, s16 *, 0x58) = 0;
    M2C_FIELD(actor, s32 *, 0x64) = 0;
    M2C_FIELD(actor, s32 *, 0x44) = 0;
    M2C_FIELD(actor, s32 *, 0x48) = 0;
    M2C_FIELD(actor, s16 *, 0x328) = 0xE;
    M2C_FIELD(actor, s32 *, 0x32C) = 0;
    M2C_FIELD(actor, s32 *, 0x330) = 0;
    M2C_FIELD(actor, s32 *, 0x33C) = 0;
    M2C_FIELD(actor, s32 *, 0x340) = 0;
    Sight_probe_init(actor + 0x34C, 0, -0x60);
    M2C_FIELD(actor, ActorVector *, 0x35C) = M2C_FIELD(actor, ActorVector *, 0x14);
    M2C_FIELD(actor, s32 *, 0x364) = 0;
    M2C_FIELD(actor, s32 *, 0x368) = Obj_work_get(((signed char *)actor)[0xC]);
    kind = actor[2];
    table = Actor_param_tbl;
    M2C_FIELD(actor, s16 *, 0xB2) = M2C_FIELD(actor, s16 *, 0xB0) = M2C_FIELD(actor, s16 *, 0x6E) = table[kind][0x28];
    M2C_FIELD(actor, u8 **, 0x78) = Actor00_r6_body_box;
    M2C_FIELD(actor, s32 *, 0x10) = 0;
    actor[8] = 1;
    actor[9] = 2;
    M2C_FIELD(actor, s16 *, 0xA) = 0;
    Obj_anim_set(actor, 0, 0);
    Actor00_r6_play(actor);
}

s32 Sight_probe_check();
extern void (*Actor00_r6_act_tbl[])();

typedef struct {
    /* 0x00 */ u16 flags;
    /* 0x02 */ s16 seed;
    /* 0x04 */ u8 pad04[6];
    /* 0x0A */ s16 wait;
    /* 0x0C */ ActorVector shadow;
    /* 0x14 */ s32 shadowWork;
} Work_80104154;

/* One frame: notes in the work flags whether the sight probe succeeds, takes hits if flag 4 is set, runs
 * the action for byte 9, frees the actor on flag 1 in actions 1 and 2, then animates, draws the shadow
 * and, with flag 2, adds its hit sphere (attack word 0x4000000: no damage). */
void Actor00_r6_play(u8 *arg0) {
    s32 Actor00_r6_hurt_try(u8 *actor);
    UpdateActor *actor = (UpdateActor *)arg0;
    Work_80104154 *work;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->x15E = 0x4210;
    ((Work_80104154 *)((u8 *)actor + 0x328))->seed = rand();
    work = (Work_80104154 *)((u8 *)actor + 0x328);
    if (Sight_probe_check((u8 *)actor + 0x34C, actor) != 0) {
        work->flags |= 0x10;
    } else {
        work->flags &= 0xFFEF;
    }
    if (work->flags & 4) {
        Actor00_r6_hurt_try((u8 *)actor);
    }
    Actor00_r6_act_tbl[actor->step](actor);
    if (work->flags & 1) {
        switch (actor->step) {
        case 0:
            actor->step = 0;
            break;
        case 1:
        case 2:
            Actor_free(actor);
            break;
        }
        *(s16 *)((u8 *)actor + 0xA) = 0;
        work->flags &= 0xFFFE;
    }
    if (work->wait != 0) {
        work->wait--;
    }
    if (actor->prevAction != actor->action) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
    if ((actor->flags & 1) && (work->flags & 2)) {
        work->shadow = actor->pos;
        work->shadow.y -= 0x28;
        Hit_sphere_add(&work->shadow, 0x28, 0, 0x8000, actor->x1, &work->shadowWork, 0x4000000, 0x800000, 0);
    }
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor00_r6_free alone has 144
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

/* Mode 2 (remove): gives the actor's slot back. */
void Actor00_r6_free(void) {
    ((s32 (*)())Actor_free)();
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
void Actor00_r6_act_wait(BOSS_WORK *actor) {
    if (actor->phase == 0) {
        actor->phase++;
        actor->flags = 0;
    }
}

typedef struct { s16 x, y, z, pad; } Pos_801043F8;
typedef struct { s32 x, y, z, pad; } Fixed_801043F8;

typedef struct {
    u8 flags, x01, kind, group;
    u8 pad04[4];
    u8 routine;
    u8 pad09[0xB];
    Pos_801043F8 pos;
    Fixed_801043F8 fixed;
    u8 pad2C[0x38];
    s16 heading;
    u8 pad66[0x36];
    s32 speed;
    s32 lift;
} Load_801043F8;

typedef struct {
    u8 pad00[0xF];
    u8 signals;
} Owner_801043F8;

typedef struct {
    u16 flags;
    s16 pad02;
    s16 timer;
    s16 steps;
    u8 pad08[0x2C];
    Pos_801043F8 home;
    Load_801043F8 *load;
    Owner_801043F8 *owner;
} Work_801043F8;

typedef struct {
    u8 pad00[0xA];
    u8 step;
    u8 pad0B[9];
    Pos_801043F8 pos;
    Fixed_801043F8 fixed;
    u8 pad2C[0x2A];
    s16 heading;
    u8 pad58[0x4E];
    s8 footstep;
    u8 padA7[5];
    u8 anim;
    u8 padAD[0x27B];
    Work_801043F8 work;
} Actor_801043F8;

#define ABS_801043F8(x) ((x) < 0 ? -(x) : (x))

/* Action 2: brings out a shot (kind 6) held over its head while running forward, turns to the player,
 * throws it, turns back to the home point and runs back the same number of frames. Then sets work
 * flag 1 (the actor is freed) and bit value 2 of the owner's byte 0xF.
 * The shot pointer is used even when no slot was free. */
void Actor00_r6_act_throw(void *arg) {
    void *Shot_alloc();
    void Vec_fixed_to_short();
    Actor_801043F8 *actor = arg;
    Work_801043F8 *work = &actor->work;
    u8 *player = (u8 *)&Player_work;
    s16 turn;

    switch (actor->step) {
    case 0:
        actor->anim = 9;
        actor->step++;
        work->timer = 10;
        work->steps = 0;
        if ((work->load = Shot_alloc()) != NULL) {
            work->load->flags = 1;
            work->load->kind = 6;
            work->load->group = 0x81;
            work->load->routine = 4;
            work->flags |= 0x20;
        }
    case 1:
        if (--work->timer < 0) {
            actor->step++;
        }
        work->steps++;
        Obj_move_by_heading(actor, 0xC0, 0, 0);
        work->load->fixed = actor->fixed;
        work->load->fixed.y = (actor->pos.y - 0x64) << 16;
        ((void (*)(void *, void *))Vec_fixed_to_short)(&work->load->fixed, &work->load->pos);
        break;
    case 2:
        turn = Vec_turn_step(&actor->pos, player + 0x14, actor->heading, 0x80);
        actor->heading = (actor->heading + turn) & 0xFFF;
        if (ABS_801043F8(turn) < 0x80) {
            actor->anim = 0x30;
            actor->step++;
            work->timer = 15;
        }
        break;
    case 3:
        if (--work->timer == 0) {
            if (work->flags & 0x20) {
                work->load->group = 0x80;
                work->load->routine = 0;
                work->load->heading = actor->heading;
                work->load->speed = 0x20;
                work->load->lift = 0xC;
                work->flags &= 0xFFDF;
            }
            actor->anim = 9;
            actor->step++;
        }
        break;
    case 4:
        turn = Vec_turn_step(&actor->pos, &work->home, actor->heading, 0x80);
        actor->heading = (actor->heading + turn) & 0xFFF;
        if (turn == 0) {
            actor->step++;
            work->timer = 10;
        }
        break;
    case 5:
        work->steps--;
        if (--work->timer < 0) {
            actor->step++;
        }
        Obj_move_by_heading(actor, 0xC0, 0, 0);
        break;
    case 6:
        work->flags |= 1;
        work->owner->signals |= 2;
        break;
    }
    if (actor->footstep != 0) {
        Sound_call2(0xD7, (void *)&actor->pos);
    }
}
#undef ABS_801043F8

M2C_UNK Shot_free(void *);

/* Action 1, the reaction to enough damage: turns to the heading opposite the owner's and sends a held
 * shot off along the owner's heading. Backs off for as many frames as it had walked out, then frees
 * that shot and sets bit value 4 of the owner's byte 0xF. Ends by setting work flags 1 and 8 and bit
 * value 2 of that byte. */
void Actor00_r6_act_hurt(u8 *actor) {
    s32 angle;

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        actor[0xAC] = 0x25;
        angle = M2C_FIELD(M2C_FIELD(actor, u8 **, 0x368), u16 *, 0x56) + 0x800;
        actor[0x110] = 7;
        M2C_FIELD(actor, u16 *, 0x328) &= 0xFFF7;
        M2C_FIELD(actor, u16 *, 0x32C) = 4;
        angle &= 0xFFF;
        M2C_FIELD(actor, s16 *, 0x56) = angle;
        ((void (*)(s32, s16 *, s32))Sound_call2)(0xDA, (s16 *)(actor + 0x14), angle);
        break;
    case 1:
        if ((s16)--M2C_FIELD(actor, u16 *, 0x32C) < 0) {
            actor[0xAC] = 0x26;
            actor[0xA]++;
            if (M2C_FIELD(actor, u16 *, 0x328) & 0x20) {
                M2C_FIELD(actor, u8 **, 0x364)[8] = 0;
                M2C_FIELD(M2C_FIELD(actor, u8 **, 0x364), u16 *, 0x64) = M2C_FIELD(M2C_FIELD(actor, u8 **, 0x368), u16 *, 0x56);
                M2C_FIELD(M2C_FIELD(actor, u8 **, 0x364), s32 *, 0x9C) = 0x20;
                M2C_FIELD(M2C_FIELD(actor, u8 **, 0x364), s32 *, 0xA0) = 4;
            }
        }
        break;
    case 2:
        if ((s16)--M2C_FIELD(actor, u16 *, 0x32E) < 0) {
            actor[0xA]++;
            if (M2C_FIELD(actor, u16 *, 0x328) & 0x20) {
                Shot_free(M2C_FIELD(actor, u8 **, 0x364));
                M2C_FIELD(actor, u16 *, 0x328) &= 0xFFDF;
                M2C_FIELD(actor, u8 **, 0x368)[0xF] |= 4;
            }
        }
        Obj_move_by_heading(actor, -0xB0, 0, 0);
        break;
    case 3:
        M2C_FIELD(actor, u16 *, 0x328) |= 9;
        M2C_FIELD(actor, u8 **, 0x368)[0xF] |= 2;
        break;
    }
}

/* Handles this frame's hit word. While work flag 8 is set, the damage of hits with any of the bits
 * 0x38000000 adds up; past the per-kind limit (or with bit 0x20000000) the actor goes to action 1.
 * Life itself is not reduced here. Always returns 1. */
s32 Actor00_r6_hurt_try(u8 *actor) {
    s32 hit = M2C_FIELD(actor, s32 *, 0x33C);
    s32 damage = hit & 0xFFFFFF;
    s32 angle;

    if (damage != 0) {
        if (hit & 0x38000000) {
            if ((M2C_FIELD(actor, u16 *, 0x328) & 8) &&
                ((s16)(M2C_FIELD(actor, u16 *, 0x332) += damage),
                 (M2C_FIELD(actor, s32 *, 0x33C) & 0x20000000) || M2C_FIELD(actor, s16 *, 0x332) >= Actor_param_tbl[actor[2]][0x29])) {
                Sound_call2(0xA2, (s16 *)(actor + 0x14));
                angle = M2C_FIELD(M2C_FIELD(actor, u8 **, 0x368), u16 *, 0x56);
                actor[9] = 1;
                M2C_FIELD(actor, s16 *, 0xA) = 0;
                M2C_FIELD(actor, u16 *, 0x332) = 0;
                M2C_FIELD(actor, s16 *, 0x56) = (angle + 0x800) & 0xFFF;
            } else {
                Sound_call2(0xA0, (s16 *)(actor + 0x14));
            }
            M2C_FIELD(actor, s16 *, 0x15E) = 0x7FFF;
        } else {
            Sound_call2(0xA3, (s16 *)(actor + 0x14));
        }
    }
    return 1;
}

/* Entry: runs the mode routine. */
void Npc_main(u8 *obj) {
    Npc_mode_tbl[obj[0x8]](obj);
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
s32 func_80107380(struct ACTOR_WORK *, s16, s32);
void Npc_talk_try(UpdateActor *);
extern void (*Npc_act_tbl[])(UpdateActor *);

/* One frame of a townsperson; does nothing while the player is out of its range.
 * Takes an examine by the player, runs the action for byte 9, then keeps the actor
 * on the floor (unless options bit 5), steps the animation and queues its shadow. */
void Npc_play(UpdateActor *actor) {
    ActorParams *params = &Npc_shadow_tbl[actor->kind];
    UpdateState *state = &actor->state;

    if (!(func_80107380((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
        return;
    }
    saveActorPose(actor);
    if (state->flags & 2) {
        Npc_talk_try(actor);
    }
    Npc_act_tbl[actor->step](actor);

    finishActorUpdate(actor, state, params);
}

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

/* A second object genus in this cluster: actor/NPC handlers that talk to the
 * player. Kept as its own typedef because its 0x14 block is three u16 world
 * coords (not WORK's PosXYZ) and its 0x56 angle is u16 (not s16) -- and
 * signedness here is load-bearing, so merging the two would break both. */

/* Aggregate spelling is load-bearing: as a scalar, GCC 2.7 proves it cannot
 * alias a struct store and hoists the load above it. See LESSONS. */

/* Mode 2 (remove): gives the actor's slot back. */
void Npc_free(void) {
    ((s32 (*)())Actor_free)();
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Npc_act_stand(u8 *work) {
    Npc_stand_step_tbl[work[0xa]](work);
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
void Npc_act_stand_gesture(void *actor) {
    s16 timer;
    s16 left;

    timer = M2C_FIELD(actor, s16 *, 0x350);
    if (((timer == 0) || (left = timer - 1, M2C_FIELD(actor, s16 *, 0x350) = left, ((left << 0x10) == 0))) && (M2C_FIELD(actor, s8 *, 0xA7) < 0)) {
        if (M2C_FIELD(actor, u8 *, 2) == 0x49) {
            M2C_FIELD(actor, s8 *, 0xAC) = 9;
            M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
            return;
        }
        M2C_FIELD(actor, u8 *, 0xA) = 0U;
    }
}

/* Standing, step 3: when the animation ends, starts again at step 0. */
void Npc_act_stand_after(WORK *actor) {
    if (actor->xA7 < 0) {
        actor->xA = 0;
    }
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Npc_act_patrol(u8 *work) {
    Npc_patrol_step_tbl[work[0xa]](work);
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
    } else if (func_80107380((void *) actor, 0x40, 0x64) & 0xFF) {
        actor->action = Npc_idle_anim_get(actor->kind);
        actor->state.patrol.timer = 0x3C;
        actor->phase = 9;
    }
}

/* Counts the timer at 0x350 down and then goes back to step 1. */
void Npc_act_patrol_wait(WORK *actor) {
    if (--actor->x350 == 0) {
        actor->xA = 1;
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
void Npc_act_patrol_end_gesture(void *actor) {
    u16 timer;
    u8 kind;
    u8 kind_now;
    void *state;

    state = actor + 0x348;
    if (M2C_FIELD(actor, s8 *, 0xA7) < 0) {
        kind = M2C_FIELD(actor, u8 *, 2);
        if (kind != 0x49) {
            M2C_FIELD(actor, s8 *, 0xAC) = Npc_idle_anim_get(kind);
        }
    }
    timer = M2C_FIELD(state, u16 *, 8) - 1;
    M2C_FIELD(state, u16 *, 8) = timer;
    if ((timer << 0x10) == 0) {
        kind_now = M2C_FIELD(actor, u8 *, 2);
        if (kind_now == 0x49) {
            M2C_FIELD(actor, s8 *, 0xAC) = 9;
            M2C_FIELD(actor, u8 *, 0xA) = 0xAU;
        } else {
            M2C_FIELD(actor, s8 *, 0xAC) = Npc_walk_anim_get(kind_now);
            M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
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
void Npc_act_patrol_blocked(struct ACTOR_WORK *actor) {
    u16 time_left;

    time_left = M2C_FIELD(actor, u16 *, 0x350) - 1;
    M2C_FIELD(actor, u16 *, 0x350) = time_left;
    if ((time_left << 0x10) == 0) {
        if (func_80107380(actor, 0x40, 0x64) & 0xFF) {
            if (M2C_FIELD(actor, s16 *, 0x35E) >= (M2C_FIELD(actor, s16 *, 0x366) - 5)) {
                M2C_FIELD(actor, u16 *, 0x350) = 0x3CU;
                return;
            }
            M2C_FIELD(actor, s8 *, 0xAC) = Npc_walk_anim_get(M2C_FIELD(actor, u8 *, 2));
            M2C_FIELD(actor, s8 *, 0xA) = 4;
            M2C_FIELD(actor, s16 *, 0x64) = (s16) ((M2C_FIELD(actor, u16 *, 0x56) + 0x800) & 0xFFF);
            return;
        }
        M2C_FIELD(actor, s8 *, 0xA) = 1;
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
void Npc_act_circuit(u8 *work) {
    Npc_circuit_step_tbl[work[0xa]](work);
}

/* Circuit, step 0: the course is two straight sides of (byte 0xE) * 8 frames joined by
 * half turns. Clears the flags for the side, the direction and the turning. */
void Npc_act_circuit_start(WORK *actor) {
    actor->x35C = 0;
    actor->x35E = 0;
    actor->x362 = 0;
    actor->x46 = 0;
    actor->x48 = 0;
    actor->x366 = actor->xE * 8;
    actor->x360 = actor->x366;
    actor->xA++;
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
    } else if ((u8)func_80107380((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
        actor->action = Npc_idle_anim_get(actor->kind);
        state->timer = 60;
        actor->phase = 6;
    }
}

/* Circuit, step 3: walks round a half turn, at the turn rate in the byte at 0xF. It
 * stops for 60 frames if the player is in the way. */
void Npc_act_circuit_bend(u8 *actor) {
    u8 *state = actor + 0x348;
    s16 turn;

    turn = Angle_turn_step(M2C_FIELD(actor, s16 *, 0x64), M2C_FIELD(actor, s16 *, 0x56), M2C_FIELD(actor, s8 *, 0xF));
    if ((M2C_FIELD(actor, s16 *, 0x362) == 0 && turn < 0) || (M2C_FIELD(actor, s16 *, 0x362) != 0 && turn > 0)) {
        turn = -turn;
    }
    if (turn == 0) {
        M2C_FIELD(state, s16 *, 0x14) = 1 - M2C_FIELD(state, u16 *, 0x14);
        M2C_FIELD(state, s16 *, 0x18) = M2C_FIELD(state, u16 *, 0x1E);
        M2C_FIELD(state, s16 *, 0x16) = 1 - M2C_FIELD(state, u16 *, 0x16);
        actor[0xA] = 1;
    } else if (--M2C_FIELD(state, s16 *, 8) != 0) {
        if ((u8)func_80107380((void *)actor, 0x40, 0x64)) {
            actor[0xAC] = Npc_idle_anim_get(actor[2]);
            M2C_FIELD(state, s16 *, 8) = 0x3C;
            actor[0xA] = 6;
            return;
        }
    } else {
        actor[0xA] = 1;
    }
    M2C_FIELD(actor, s16 *, 0x56) = (M2C_FIELD(actor, u16 *, 0x56) + turn) & 0xFFF;
    Obj_move_by_heading((void *)actor, M2C_FIELD(actor, s16 *, 0x44), 0, 0);
}

/* Counts the timer at 0x350 down and then goes back to step 1. */
void Npc_act_circuit_wait(WORK *actor) {
    if (--actor->x350 == 0) {
        actor->xA = 1;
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
void Npc_act_circuit_blocked(struct ACTOR_WORK *actor) {
    u16 time_left;

    time_left = M2C_FIELD(actor, u16 *, 0x350) - 1;
    M2C_FIELD(actor, u16 *, 0x350) = time_left;
    if ((time_left << 0x10) == 0) {
        if (func_80107380(actor, 0x40, 0x64) & 0xFF) {
            M2C_FIELD(actor, s8 *, 0xAC) = Npc_walk_anim_get(M2C_FIELD(actor, u8 *, 2));
            M2C_FIELD(actor, u16 *, 0x350) = 0x64U;
            M2C_FIELD(actor, s8 *, 0xA) = 5;
            M2C_FIELD(actor, s16 *, 0x364) = (s16) ((M2C_FIELD(actor, u16 *, 0x56) + 0x800) & 0xFFF);
            return;
        }
        M2C_FIELD(actor, s8 *, 0xA) = 1;
    }
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Npc_act_wander(u8 *work) {
    Npc_wander_step_tbl[work[0xa]](work);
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

    if ((u8)func_80107380((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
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
void Npc_act_wander_wait(WORK *actor) {
    if (--actor->x350 == 0) {
        actor->xA = 1;
    }
}

/* Wander step 4: moves the townsperson while turning them by 0x80 a frame, so in a circle, until the timer ends and
   step 1 picks again. If the player is just ahead, saves step and animation and goes to step 6. */
void Npc_act_wander_circle(struct ACTOR_WORK *actor) {
    u16 timer;
    u8 savedStep;

    if (func_80107380(actor, 0x40, 0x64) & 0xFF) {
        savedStep = M2C_FIELD(actor, u8 *, 0xA);
        M2C_FIELD(actor, u8 *, 0xA) = 6U;
        M2C_FIELD(actor, s16 *, 0x360) = (s16) savedStep;
        M2C_FIELD(actor, s16 *, 0x362) = (s16) M2C_FIELD(actor, u8 *, 0xAC);
        M2C_FIELD(actor, u8 *, 0xAC) = Npc_idle_anim_get(M2C_FIELD(actor, u8 *, 2));
        return;
    }
    timer = M2C_FIELD(actor, u16 *, 0x350) - 1;
    M2C_FIELD(actor, u16 *, 0x350) = timer;
    if ((timer << 0x10) == 0) {
        M2C_FIELD(actor, u8 *, 0xA) = 1U;
    }
    Obj_move_by_heading(actor, (s32) M2C_FIELD(actor, s16 *, 0x44), 0, 0);
    M2C_FIELD(actor, u16 *, 0x56) = (u16) ((M2C_FIELD(actor, u16 *, 0x56) + 0x80) & 0xFFF);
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
void Npc_act_talk(u8 *actor) {
    Npc_talk_step_tbl[actor[0x34b]](actor);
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
void Npc_act_talk_listen(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *player = (u8 *)&Player_work;

    if (!(actor[0xD] & 0x40)) {
        ((struct { s16 v; } *)(actor + 0x56))->v = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x34E))) & 0xFFF;
        if (*(s32 *)Moji_flag & 0x200000) {
            actor[0xAC] = Npc_gesture_anim_get(actor[2]);
            state[3] = state[3] + 1;
        }
    }
    if (Talk_work[0] == 0) {
        state[3] = 3;
        *(u16 *)state &= 0xFFFB;
        actor[0xAC] = Npc_idle_anim_get(actor[2]);
    }
}

extern M2C_UNK Player_pos;

/* Talk, step 2: faces the player while the gesture plays, then returns to step 1.
 * Goes to step 3 when the message has ended. */
void Npc_act_talk_gesture(void *actor) {
    M2C_FIELD(actor, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(actor, s16 *, 0x56) + Vec_turn_step(actor + 0x14, &Player_pos, M2C_FIELD(actor, s16 *, 0x56), M2C_FIELD(actor, s16 *, 0x34E))) & 0xFFF);
    if (M2C_FIELD(actor, s8 *, 0xA7) < 0) {
        M2C_FIELD(actor, s8 *, 0xAC) = Npc_idle_anim_get(M2C_FIELD(actor, u8 *, 2));
        M2C_FIELD(actor, u8 *, 0x34B) = (u8) (M2C_FIELD(actor, u8 *, 0x34B) - 1);
    }
    if (*Talk_work == 0) {
        M2C_FIELD(actor, u8 *, 0x34B) = 3U;
        M2C_FIELD(actor, u16 *, 0x348) = (u16) (M2C_FIELD(actor, u16 *, 0x348) & 0xFFFB);
        M2C_FIELD(actor, s8 *, 0xAC) = Npc_idle_anim_get(M2C_FIELD(actor, u8 *, 2));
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
void Npc_act_talk2(u8 *actor) {
    Npc_talk2_step_tbl[actor[0x34b]](actor);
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
void Npc_act_talk2_listen(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *player = (u8 *)&Player_work;

    if (!(actor[0xD] & 0x40)) {
        ((struct { s16 v; } *)(actor + 0x56))->v = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x34E))) & 0xFFF;
        if (*(s32 *)Moji_flag & 0x200000) {
            actor[0xAC] = Npc_gesture_anim_get(actor[2]);
            state[3] = state[3] + 1;
        }
    }
    if (Talk_work[0] == 0) {
        state[3] = 3;
        *(u16 *)state &= 0xFFFB;
        actor[0xAC] = Npc_idle_anim_get(actor[2]);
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
void Npc_act_talk_side(u8 *actor) {
    Npc_talk_side_step_tbl[actor[0x34b]](actor);
}

/* Talk, first step: with the player in front, the usual talk. If not, plays animation
 * 3 or 4 by the side the player is on (no turn) and starts the next message number. */
void Npc_act_talk_side_start(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;
    u8 voice;

    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    if ((u8)func_80107380((struct ACTOR_WORK *)actor, 0xFA, 0xC8)) {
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
void Npc_act_talk_save(u8 *actor) {
    Npc_talk_save_step_tbl[actor[0x34b]](actor);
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
void Npc_act_talk_save_open(ACTOR_WORK *work) {
    PL_WORK2 *player = &Player_work;

    if (Camera_in_move() == 0) {
        Talk_start(&work->x14, 0xD, 0, work->xC);
        work->x34B++;
    }
    work->x56 = (work->x56 + Vec_turn_step(&work->x14, &player->x14, work->x56, work->x34E)) & 0xFFF;
}

extern M2C_UNK Player_pos;
extern s8 Game_work;

/* Talk with the camera on the speaker, while the message shows: keeps turning
   to the player. When the message closes it ends the camera shot and skips to
   the turn back. If the game goes to its save routine (6) it moves on one
   step to wait for the return. */
void Npc_act_talk_save_listen(void *actor) {
    M2C_FIELD(actor, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(actor, s16 *, 0x56) + Vec_turn_step(actor + 0x14, &Player_pos, M2C_FIELD(actor, s16 *, 0x56), M2C_FIELD(actor, s16 *, 0x34E))) & 0xFFF);
    if (*Talk_work == 0) {
        M2C_FIELD(actor, u16 *, 0x348) = (u16) (M2C_FIELD(actor, u16 *, 0x348) & 0xFFFB);
        M2C_FIELD(actor, u8 *, 0x34B) = (u8) (M2C_FIELD(actor, u8 *, 0x34B) + 2);
        M2C_FIELD(actor, s8 *, 0xAC) = Npc_idle_anim_get(M2C_FIELD(actor, u8 *, 2));
        Camera_shot_end();
        return;
    }
    if (Game_work == 6) {
        M2C_FIELD(actor, u8 *, 0x34B) = (u8) (M2C_FIELD(actor, u8 *, 0x34B) + 1);
    }
}

/* Talk that led to the save screen: once the game is back in play (routine
   3), clears the text tasks, shows message 0xDC and goes back one step. */
void Npc_act_talk_save_after(void *actor_ptr) {
    u8 *actor = actor_ptr;
    if (*(s8 *)&Game_work == 3) {
        MojiTaskKill();
        MojiTaskExec2(0, 0xDC);
        actor[0x34B]--;
    }
}

/* Talk with a camera shot, step 4: turns back and, when the camera is still, frees the
 * player and resumes the old animation and the action in the options. */
void Npc_act_talk_save_return(ACTOR_WORK *actor) {
    PL_WORK2 *player = &Player_work;
    s16 turn = Angle_turn_step(actor->x34C, actor->x56, actor->x34E);

    if ((turn == 0) || (actor->xD & 0x80)) {
        if (Camera_in_move() == 0) {
            player->x0 |= 2;
            Player_work.x9 = 0;
            Player_work.xA = 0;
            actor->xAC = actor->x34A;
            actor->x348 |= 2;
            actor->x9 = actor->xD & 7;
        }
    }
    actor->x56 = (actor->x56 + turn) & 0xFFF;
}

/* Townsperson action 4, the ordinary talk: runs the routine for the talk step
   in byte 0x34B. */
void Npc_act_talk_anim8(u8 *actor) {
    Npc_talk_anim8_step_tbl[actor[0x34b]](actor);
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
void Npc_act_talk_anim8_listen(ACTOR_WORK *actor) {
    actor->x56 = (actor->x56 + Vec_turn_step(&actor->x14, &Player_work.x14, actor->x56, actor->x34E)) & 0xFFF;
    if (Talk_work[0] == 0) {
        actor->xAC = 9;
        actor->x348 &= ~4;
        actor->x34B++;
    }
}

/* Talk with animation 8, step 2: turns back; when turned and the animation has ended,
 * resumes the old animation and the action in the options. */
void Npc_act_talk_anim8_return(void *actor) {
    s16 turn;

    turn = Angle_turn_step(M2C_FIELD(actor, s16 *, 0x34C), M2C_FIELD(actor, s16 *, 0x56), M2C_FIELD(actor, s16 *, 0x34E));
    if ((M2C_FIELD(actor, s8 *, 0xA7) < 0) && ((turn << 0x10) == 0)) {
        M2C_FIELD(actor, u8 *, 0xAC) = Npc_idle_anim_get(M2C_FIELD(actor, u8 *, 2));
        M2C_FIELD(actor, u8 *, 0xAC) = (u8) M2C_FIELD(actor, u8 *, 0x34A);
        M2C_FIELD(actor, u16 *, 0x348) = (u16) (M2C_FIELD(actor, u16 *, 0x348) | 2);
        M2C_FIELD(actor, s8 *, 9) = (s8) (M2C_FIELD(actor, u8 *, 0xD) & 7);
    }
    M2C_FIELD(actor, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(actor, s16 *, 0x56) + turn) & 0xFFF);
}

extern NpcActor *Player_examine_obj;

/* If this actor is the one the player examines, starts a talk: action 6 for
   kind 0x34, 7 for kind 0x11, 8 for kind 0x49, else 4; talk step 0, flag 4
   set and flag 2 cleared. */
void Npc_talk_try(UpdateActor *actor) {
    u8 *work = (u8 *)actor;
    u8 *examined = (u8 *)Player_examine_obj;
    u8 *talk_state = work + 0x348;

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
s32 func_80107380(ACTOR_WORK *actor, s16 ahead, s32 range) {
    OFS ofs;
    s32 ox;
    s32 oz;
    s32 dx;
    s32 dz;

    Vec_offset_by_heading(&ofs, actor->x56, ahead << 4, 0, 0);
    ox = ofs.x2;
    oz = ofs.xA;
    dx = range + (actor->x14 + ox - Player_work.x14);
    dz = range + (actor->x18 + oz - Player_work.x18);
    if ((u16)dx < (u16)range * 2) {
        if ((u16)dz < (u16)range * 2) {
            return 1;
        }
    }
    return 0;
}

void Obj_model_set_extra(UpdateActor *, s32);
extern u8 Scene_part;
extern s32 Scene_cue_time;

/* A scripted flight: loads the model from the second list, starts moving forward and up at scene part 4,
 * and from frame 0x96 of a cue speeds up. The climb speed is capped by testing the forward speed, so it
 * keeps rising. */
void Actor0B_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    switch (actor->routine) {
    case 0:
        actor->flags |= 2;
        Obj_model_set_extra(actor, 0);
        M2C_FIELD(actor, s32 *, 0x158) = 0x02000200;
        M2C_FIELD(actor, s32 *, 0x15C) = 0x200;
        actor->x15E = 0x4210;
        actor->action = 0;
        actor->prevAction = 0xFF;
        M2C_FIELD(actor, s16 *, 0x44) = 0;
        M2C_FIELD(actor, s16 *, 0x46) = 0;
        actor->routine++;
        break;
    case 1:
        if (Scene_part == 4) {
            M2C_FIELD(actor, s16 *, 0x44) = 6;
            M2C_FIELD(actor, s16 *, 0x46) = 0xC;
            actor->routine++;
        }
        break;
    case 2:
        if (Scene_cue_time == 0x96) {
            actor->routine++;
        }
        break;
    case 3:
        if (M2C_FIELD(actor, s16 *, 0x44) < 0xC) {
            M2C_FIELD(actor, s16 *, 0x44) += 2;
        }
        if (M2C_FIELD(actor, s16 *, 0x44) < 0x18) {
            M2C_FIELD(actor, u16 *, 0x46) += 3;
        }
        break;
    }
    Obj_move_by_heading(actor, (s16)(M2C_FIELD(actor, u16 *, 0x44) * 16), (s16)(-M2C_FIELD(actor, u16 *, 0x46) * 16), 0);
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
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

extern u8 D_80116138[];
/* Setup of actor kind 0x10: model, body box, on the floor, turn rate 0x40, forward speed 0x80, no life,
 * step 0. The spin starts as 10 about x and 0 about y and z. */
void Actor10_setup(UpdateActor *actor) {
    s16 floorY;

    actor->rot.x = 0;
    actor->rot.z = 0;
    actor->turnRate = 0x40;
    actor->flags |= 2;
    Obj_model_set((s32) actor, 0);
    M2C_FIELD(actor, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(actor, s32 *, 0x15C) = 0x200;
    actor->x15E = 0x4210;
    M2C_FIELD(actor, u8 **, 0x78) = D_80116138;
    floorY = Obj_ground_height_get(&actor->flags);
    actor->pos.y = floorY;
    actor->fixed.y = floorY << 0x10;
    M2C_FIELD(actor, s16 *, 0x360) = 0xA;
    actor->forward = 0x80;
    M2C_FIELD(actor, s16 *, 0x6E) = 0;
    M2C_FIELD(actor, s16 *, 0xB0) = 0;
    M2C_FIELD(actor, s16 *, 0xB2) = 0;
    M2C_FIELD(actor, s32 *, 0x10) = 0;
    M2C_FIELD(actor, s16 *, 0x362) = 0;
    M2C_FIELD(actor, s16 *, 0x364) = 0;
    actor->x74 = 0;
    M2C_FIELD(actor, s32 *, 0x348) = 0;
    M2C_FIELD(actor, s32 *, 0x34C) = 0;
    actor->rise = 0;
    M2C_FIELD(actor, s16 *, 0x48) = 0;
    M2C_FIELD(actor, s32 *, 0x350) = 0;
    M2C_FIELD(actor, s32 *, 0x354) = 0x80;
    actor->step = 0;
    actor->padA[2] = 0;
}

void Actor10_setup(UpdateActor *);
void Actor10_parts12_show_set(UpdateActor *, s32);
void Actor10_part3_show_set(UpdateActor *, s32);
u8 Actor10_flyer_move(FlyingActor *actor, u32 *height);
void Actor10_flyer_spin_pick(UpdateActor *, u32);
void Actor10_flyer_player_watch(UpdateActor *);
void func_80108044(UpdateActor *, u32);

RODATA_FILE(02);
/* Frame routine of the flying form: the shared wander, back away, take off and circle routine of the
 * flyer header, with this object's own seven helpers. */
void Actor10_flyer_run(UpdateActor *actor) {
    updateWanderingFlyer(actor, Actor10_setup, Actor10_parts12_show_set, Actor10_part3_show_set,
                         Actor10_flyer_move, Actor10_flyer_spin_pick, Actor10_flyer_player_watch,
                         func_80108044);
}

s32 Actor10_talk_try(UpdateActor *);

/* Frame routine of the talking form: turns to the player when examined, shows message 0x2A, releases. */
void Actor10_talker_run(UpdateActor *actor) {
    updateTalkingActor(actor, Actor10_setup, Actor10_talk_try, 0x2A);
}

/* Sets the turn per frame at 0x362 (with 0 tilt on the other two axes). With no contact bits: random,
 * -0x20 to 0x1C. With them: bit 0x1000 (floor) gives +0x10; bit 0x2000 (head) negates the value (old or
 * just set). The wall bits 0x100 to 0x800 are not looked at: the value stays. */
void Actor10_flyer_spin_pick(UpdateActor *actor, u32 contactBits) {
    u8 *bytes = (u8 *)actor;
    s32 contact = contactBits;
    u8 *state = bytes + 0x348;
    s32 rate = M2C_FIELD(bytes, u16 *, 0x362);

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
    M2C_FIELD(state, s16 *, 0x18) = 0;
    M2C_FIELD(state, s16 *, 0x1A) = rate;
    M2C_FIELD(state, s16 *, 0x1C) = 0;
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
void Actor10_part3_show_set(UpdateActor *actor, s32 shown) {
    s8 hidden;

    if (shown & 0xFF) {
        *(s8 *)((u8 *)actor + 0x107) = 0;
        return;
    }
    hidden = -1;
    *(s8 *)((u8 *)actor + 0x107) = hidden;
}

/* Shows (flag nonzero) or hides model parts 1 and 2: writes their shown bytes at 0xFF and 0x103. */
void Actor10_parts12_show_set(UpdateActor *actor, s32 shown) {
    if (shown & 0xFF) {
        M2C_FIELD(actor, s8 *, 0xFF) = 0;
        M2C_FIELD(actor, s8 *, 0x103) = 0;
    } else {
        M2C_FIELD(actor, s8 *, 0xFF) = -1;
        M2C_FIELD(actor, s8 *, 0x103) = -1;
    }
}

extern NpcActor *Player_examine_obj;
extern s32 Camera_pitch;
extern ActorFixed D_8011B608;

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
        D_8011B608.x = actor->head.x;
        D_8011B608.y = actor->head.y - 0x20;
        D_8011B608.z = actor->head.z;
        Camera_shot_start(&D_8011B608, 0x100, Vec_heading(&player->pos, &actor->pos) + 0x800, Camera_pitch);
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
extern s32  Map_cell_get(void *);

/* A third genus in this cluster: the boss/enemy work struct. Kept separate from
 * ENEMY_WORK above because its `step` is at 0x9 (not 0xB) and its targetAngle is
 * at 0x34A (not 0x66) -- merging would silently move fields. */

extern void *Obj_map_hit_check(void);
extern void  Map_hit_life_get(BOSS_WORK *);
extern void  Map_break_hit(void *, s32);
extern void  Sce_flag_on(s32);
extern void  Sound_call2(s32, s16 *);

/* Counts the frames on which the flyer touched a wall (the count is not cleared between them). On the
   61st it aims about half a turn round and changes to routine 8, which turns there. */
void func_80108044(UpdateActor * actor, u32 contact) {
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
void func_80108128(ENEMY_WORK *actor) {
    actor->unk46 += 4;
    actor->speed += 0x20;
    if (actor->speed > 0x400) {
        actor->speed = 0x400;
    }
    Obj_anim_step_pose(actor);
    Obj_model_build_rot(actor);
}

/* Save the pose (position, fixed point, rotation), then run the routine at offset 8. */
typedef struct { s16 x, y, z, pad; } ActorVec16;
typedef struct { s32 x, y, z, pad; } ActorVec32;
extern void (*D_80116130[])();

/* Saves the last pose and runs the routine for mode byte 8 (the take-off, then the climb away).
 * No caller or table entry of this function was found. */
void Actor10_r1_main(u8 *actor) {
    *(ActorVec16 *)(actor + 0x2C) = *(ActorVec16 *)(actor + 0x14);
    *(ActorVec32 *)(actor + 0x34) = *(ActorVec32 *)(actor + 0x1C);
    *(ActorVec16 *)(actor + 0x5C) = *(ActorVec16 *)(actor + 0x54);
    D_80116130[actor[8]](actor);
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

u8 *Actor_alloc(void);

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
    u8 *effect;
    TrailWork *trail;
    u8 i;
    u8 j;

    effect = Actor_alloc();
    if (effect == NULL) {
        return NULL;
    }
    trail = (TrailWork *) (effect + 0x88);
    effect[0] = 1;
    effect[2] = 0x12;
    effect[4] = 0;
    effect[3] = style;
    *(s32 *) (effect + 0xC) = 0;
    switch ((s8) style) {
    case 0:
        effect[0x88] = 0;
        effect[0x8B] = 3;
        effect[0x93] = 1;
        *(s32 *) (effect + 0x98) = 0x2E808080;
        break;
    case 1:
        effect[0x88] = 1;
        effect[0x8B] = 6;
        effect[0x93] = 1;
        *(s32 *) (effect + 0x98) = 0x2E404040;
        break;
    case 3:
        effect[0x88] = 4;
        effect[0x8B] = 6;
        effect[0x93] = 2;
        *(s32 *) (effect + 0x98) = 0x2E404040;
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

/* Runs the routine for the variant (byte 3) with the object and its particle block at 0x88. */
void Actor12_main(u8 *actor) {
    Actor12_variant_tbl[actor[3]](actor, actor + 0x88);
}

extern s16 Game_stage_life;
extern s16 Game_stage_life_max;
s32 Actor12_particle_run(u8 *, u8, u8);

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

