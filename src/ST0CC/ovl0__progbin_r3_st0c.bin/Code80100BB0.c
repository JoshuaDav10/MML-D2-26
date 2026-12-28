#include "common.h"
#include "rock_neo/effect_kinds.h"
#include "rock_neo/part_kinds.h"
#include "rock_neo/actor_kinds.h"
#include "rock_neo/obj_work.h"
#include "rock_neo/player_work.h"
#include "rock_neo/scene_work.h"
#include "rock_neo/shot_kinds.h"
#include "auto_draft.h"

/* Scene 0x1E: runs the routine for the scene's step (byte 4): 0 plays the event, 1 leaves for
 * stage 3, 2 puts things in their final places after a skip. */
void Scene1E_main(void *record) {
    extern void (*Scene1E_step_tbl[])();
    SCENE_WORK *scene = record;
    Scene1E_step_tbl[scene->step]();
}

struct PL_WORK2;
extern struct PL_WORK2 Player_work;
extern u8 Moji_flag[8];
extern u8 *Sce_camera_script;
s32 MojiTaskExec2(s32, s32);
void Obj_work_flag_change(s32, s32);
void Sound_call2(s32, s16 *);
s32 Sce_skip_check();
void Sce_camera_start(s32, s32, s32);
void Sce_camera_move();
void Sce_cue_update();
u8 *Actor_alloc(void);
u8 *Shot_alloc(void);
s32 Pl_control_take_try();
s32 Pl_control_return();

typedef struct {
    u8 flags;
    u8 pad1;
    u8 kind;
    u8 x3;
    u8 x4;
    u8 x5;
    u8 pad6;
    u8 angle;
    u8 xC;
    u8 xD;
    u8 xE;
    u8 xF;
    s16 x;
    s16 y;
    s16 z;
    s16 pad12;
} Entry_80100168;

typedef struct {
    u8 flags;
    u8 pad1;
    u8 kind;
    u8 x3;
    u8 x4;
    u8 x5;
    u8 pad6[0xC - 0x6];
    u8 xC;
    u8 xD;
    u8 xE;
    u8 xF;
    u8 pad10[0x14 - 0x10];
    s16 x;
    s16 y;
    s16 z;
    u8 pad1A[0x1C - 0x1A];
    s32 fineX;
    s32 fineY;
    s32 fineZ;
    u8 pad28[0x56 - 0x28];
    s16 angle;
    u8 pad58[0xCC - 0x58];
    void *parts[4];
} Object_80100168;

typedef struct {
    u8 pad0[0x8];
    u8 x8;
    u8 x9;
    u8 padA[0x14 - 0xA];
    s16 x;
    s16 y;
    s16 z;
    u8 pad1A[0x1C - 0x1A];
    s32 fineX;
    s32 fineY;
    s32 fineZ;
    u8 pad28[0xBD - 0x28];
    u8 xBD;
    u8 padBE[0x124 - 0xBE];
    u16 x124;
    u8 pad126[0x428 - 0x126];
    s32 goalFineX;
    s32 goalFineY;
    s32 goalFineZ;
    u8 pad434[0x438 - 0x434];
    s16 goalX;
    s16 goalY;
    s16 goalZ;
    u8 pad43E[0x440 - 0x43E];
    s16 x440;
    s16 x442;
    s16 x444;
    u8 pad446[0x448 - 0x446];
    u8 x448;
} Player_80100168;

/* Scene 0x1E, step 0, run by the sub-step at byte 5. Puts down a shot of kind 0x11 and two sets of
 * four actors, shows messages, puts the player in scripted mode and walks them forward until their
 * z is below 0x1C20, then starts the shot moving, waits 0xF0 frames and releases the player. If the
 * low byte of Moji_flag is not 0 after the second message, it goes to step 1 instead. A skip from
 * sub-step 2 on goes to step 2. */
void Scene1E_play(SCENE_WORK *scene) {
    extern u8 Camera_mode;
    extern u16 Pad_script_held;
    extern Entry_80100168 St0c_event_actors_b[];
    extern Entry_80100168 St0c_event_actors_a[];
    extern u8 Scene1E_start_camera[];
    extern u8 Scene1E_shot_camera[];
    extern u8 Scene1E_play_cue_tbl[];
    extern u8 Scene1E_shot_cue_list[];
    extern Object_80100168 *St0c_event_shot;
    void Sce_cue_next();
    void Camera_reset();
    void Camera_return_from_last();
    void Moji_task_kill();
    Player_80100168 *player = (Player_80100168 *)&Player_work;
    Object_80100168 *vehicle;
    Object_80100168 *object;
    void **slot;
    s8 i;

    switch (scene->substep) {
    case 0:
        Sce_camera_start(0, 0, 0);
        Sce_camera_script = Scene1E_start_camera;
        scene->cue = Scene1E_play_cue_tbl;
        scene->timer = 0;
        if (Pl_control_take_try(player)) {
            vehicle = (Object_80100168 *)Shot_alloc();
            St0c_event_shot = vehicle;
            vehicle->flags = 1;
            vehicle->kind = 0x11;
            vehicle->x = -0x1AFF;
            vehicle->y = -1;
            vehicle->z = 0x21DF;
            vehicle->x3 = 0;
            vehicle->x4 = 0;
            vehicle->x5 = 0;
            vehicle->xC = 1;
            vehicle->xD = 0;
            vehicle->xE = 0;
            vehicle->xF = 0;
            vehicle->fineX = vehicle->x << 16;
            vehicle->fineY = vehicle->y << 16;
            vehicle->fineZ = vehicle->z << 16;
            slot = vehicle->parts;
            i = 3;
            do {
                object = (Object_80100168 *)Actor_alloc();
                if (object != 0) {
                    object->flags = St0c_event_actors_a[i].flags;
                    object->kind = St0c_event_actors_a[i].kind;
                    object->x3 = St0c_event_actors_a[i].x3;
                    object->x4 = St0c_event_actors_a[i].x4;
                    object->x5 = St0c_event_actors_a[i].x5;
                    object->angle = St0c_event_actors_a[i].angle << 4;
                    object->xC = St0c_event_actors_a[i].xC;
                    object->xD = St0c_event_actors_a[i].xD;
                    object->xE = St0c_event_actors_a[i].xE;
                    object->xF = St0c_event_actors_a[i].xF;
                    object->x = St0c_event_actors_a[i].x;
                    object->y = St0c_event_actors_a[i].y;
                    object->z = St0c_event_actors_a[i].z;
                    object->fineX = object->x << 16;
                    object->fineY = object->y << 16;
                    object->fineZ = object->z << 16;
                    *slot = object;
                }
                slot++;
            } while (--i >= 0);
            i = 3;
            do {
                object = (Object_80100168 *)Actor_alloc();
                if (object != 0) {
                    object->flags = St0c_event_actors_b[i].flags;
                    object->kind = St0c_event_actors_b[i].kind;
                    object->x3 = St0c_event_actors_b[i].x3;
                    object->x4 = St0c_event_actors_b[i].x4;
                    object->x5 = St0c_event_actors_b[i].x5;
                    object->angle = St0c_event_actors_b[i].angle << 4;
                    object->xC = St0c_event_actors_b[i].xC;
                    object->xD = St0c_event_actors_b[i].xD;
                    object->xE = St0c_event_actors_b[i].xE;
                    object->xF = St0c_event_actors_b[i].xF;
                    object->x = St0c_event_actors_b[i].x;
                    object->y = St0c_event_actors_b[i].y;
                    object->z = St0c_event_actors_b[i].z;
                    object->fineX = object->x << 16;
                    object->fineY = object->y << 16;
                    object->fineZ = object->z << 16;
                }
            } while (--i >= 0);
            scene->substep++;
        }
        break;
    case 1:
        Obj_work_flag_change(8, 1);
        scene->substep++;
        break;
    case 2:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            MojiTaskExec2(0, 6);
            scene->substep++;
        }
        break;
    case 3:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            Camera_mode = 1;
            Camera_reset();
            MojiTaskExec2(0, 9);
            scene->substep++;
        }
        break;
    case 4:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            if (!(*(s32 *)&Moji_flag & 0xFF)) {
                scene->substep++;
                player->x8 = 3;
                player->x9 = 1;
                player->xBD |= 0x10;
                player->goalX = player->x;
                player->goalY = player->y;
                player->goalZ = player->z;
                player->x440 = 0;
                player->x442 = 0;
                player->x444 = 0;
                player->x448 = 0;
                player->goalFineX = player->goalX << 16;
                player->goalFineY = player->goalY << 16;
                player->goalFineZ = player->goalZ << 16;
            } else {
                scene->substep = 0;
                scene->step++;
            }
        }
        break;
    case 5:
        scene->substep++;
        player->x9++;
        break;
    case 6:
        player->xBD |= 0x20;
        Pad_script_held = player->x124;
        scene->substep++;
        break;
    case 7:
        if (player->z < 0x1C20) {
            Pad_script_held = 0;
            St0c_event_shot->flags |= 6;
            Sce_camera_start(0, 0, 0);
            Sce_camera_script = Scene1E_shot_camera;
            scene->cue = Scene1E_shot_cue_list;
            scene->timer = 0;
            scene->cue_step = 0xF0;
            scene->substep++;
        }
        break;
    case 8:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            MojiTaskExec2(0, 0xA);
            scene->substep++;
            player->x = player->goalX = -0x188C;
            player->goalY = player->y = -1;
            player->goalZ = player->z = 0x18C0;
            player->x440 = 0x400;
            player->x442 = 0;
            player->x444 = 0;
            player->goalFineX = player->fineX = player->goalX << 16;
            player->goalFineY = player->fineY = player->goalY << 16;
            player->goalFineZ = player->fineZ = player->goalZ << 16;
        }
        break;
    case 9:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            St0c_event_shot->xC = 0;
            Sound_call2(0x17B, &St0c_event_shot->x);
            scene->substep++;
            Sce_cue_next();
        }
        break;
    case 10:
        if (scene->cue_step == 0) {
            scene->substep++;
        } else {
            scene->cue_step--;
        }
        break;
    case 11:
        Sound_call2(0x17D, &St0c_event_shot->x);
        Pl_control_return(&Player_work);
        Obj_work_flag_change(8, 2);
        Camera_mode = 1;
        Camera_return_from_last();
        scene->active = 0;
        break;
    }
    Sce_camera_move();
    Sce_cue_update();
    if (Sce_skip_check() && scene->substep >= 2) {
        Sound_call2(0x188, &St0c_event_shot->x);
        Moji_task_kill(0);
        Camera_mode = 1;
        Camera_reset();
        scene->step = 2;
        scene->substep = 0;
    }
}
/* Scene 0x1E, step 1: fades the screen, asks for an area change to stage 3, area 1, then ends the
 * scene and lets the player go. */
void Scene1E_leave(SCENE_WORK *scene) {
    extern u8 Moji_flag[8];
    extern struct PL_WORK2 Player_work;
    extern s16 Screen_fade_state;
    extern u8 Game_exit_stage_no;
    extern u8 Game_exit_area_no;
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
    s32 Screen_fade_start();
    void Sce_camera_move();
    void Sce_cue_update();
    s32 Pl_control_return();

    if (!(*(s32 *)Moji_flag & 0x08000000)) {
        if (scene->substep == 0) {
            Screen_fade_start(0xA);
            scene->substep++;
        } else if (scene->substep == 1) {
            Area_change_state = 1;
            Area_change_stage_no = 3;
            Area_change_area_no = 1;
            Area_change_pos_from_list = 0;
            Area_change_pos = -0xCA0;
            Area_change_pos_y = -1;
            Area_change_pos_z = 0x600;
            Area_change_heading = 0xC00;
            Area_change_fade_out = 0xFF;
            Area_change_fade_in = 2;
            Game_exit_stage_no = 3;
            Game_exit_area_no = 1;
            scene->substep++;
        } else if (Area_change_state == 2 && Screen_fade_state == 0) {
            Area_change_state++;
            scene->active = 0;
            ((void (*)(void *))Pl_control_return)(&Player_work);
        }
    }
    Sce_camera_move();
    Sce_cue_update();
}

/* Scene 0x1E, step 2, reached by skipping: puts the player and the kind 0x11 shot straight at
 * their final places, sets the shot to action 3, lets the player go and ends the scene. */
void Scene1E_skip_end(SCENE_WORK *scene) {
    extern u8 Player_pos[];
    extern s16 Player_pos_y;
    extern s16 Player_pos_z;
    extern s32 Player_pos_fixed;
    extern s32 Player_pos_fixed_y;
    extern s32 Player_pos_fixed_z;
    extern s32 Player_place_x_fixed;
    extern s32 Player_place_y_fixed;
    extern s32 Player_place_z_fixed;
    extern s16 Player_place_x;
    extern s16 Player_place_y;
    extern s16 Player_place_z;
    extern s16 Player_place_rot_x;
    extern s16 Player_place_heading;
    extern s16 Player_place_rot_z;
    extern u8 *St0c_event_shot;
    extern struct PL_WORK2 Player_work;
    void Obj_work_flag_change(s32, s32);
    s32 Pl_control_return();
    SHOT11_WORK *shot = St0c_event_shot;
    s16 value = -1;

    Player_place_x = *(s16 *)Player_pos = -0x188C;
    Player_place_y = Player_pos_y = value;
    Player_place_z = Player_pos_z = 0x18C0;
    Player_place_x_fixed = Player_pos_fixed = 0xE7740000;
    Player_place_y_fixed = Player_pos_fixed_y = 0xFFFF0000;
    Player_place_z_fixed = Player_pos_fixed_z = 0x18C00000;
    Player_place_rot_x = 0x400;
    Player_place_heading = 0;
    Player_place_rot_z = 0;
    shot->flags |= 6;
    ((SHOT11_WORK *)St0c_event_shot)->act = 3;
    ((SHOT11_WORK *)St0c_event_shot)->xC = 0;
    ((SHOT11_WORK *)St0c_event_shot)->x = -0x1ADA;
    ((SHOT11_WORK *)St0c_event_shot)->y = value;
    ((SHOT11_WORK *)St0c_event_shot)->z = 0x149B;
    ((SHOT11_WORK *)St0c_event_shot)->pitch = 0;
    value = ((SHOT11_WORK *)St0c_event_shot)->x;
    ((SHOT11_WORK *)St0c_event_shot)->x_fixed = value << 16;
    ((SHOT11_WORK *)St0c_event_shot)->y_fixed = ((SHOT11_WORK *)St0c_event_shot)->y << 16;
    value = ((SHOT11_WORK *)St0c_event_shot)->z;
    ((SHOT11_WORK *)St0c_event_shot)->z_fixed = value << 16;
    ((SHOT11_WORK *)St0c_event_shot)->heading = 0x5B;
    ((SHOT11_WORK *)St0c_event_shot)->roll = 0;
    shot->state.path_point = 2;
    ((SHOT11_WORK *)St0c_event_shot)->speed_x = 0x140;
    ((void (*)(void *))Pl_control_return)(&Player_work);
    Obj_work_flag_change(8, 2);
    scene->active = 0;
}

#include "stage_actor_update.h"
#include "stage_talk_update.h"
#include "stage_flyer_update.h"
#include "stage_hop_actor.h"
#include "stage_npc.h"
#include "stage_npc_actor.h"
#include "stage_flying_actor.h"
#include "stage_anim_actor.h"
#include "stage_spinning_actor.h"
#include "stage_hazard.h"
#include "stage_path_actor.h"

extern void (*Npc_mode_tbl[])(void);
extern void (*Npc_stand_action_step_tbl[])(void);
extern void (*Npc_patrol_action_step_tbl[])(void);
extern void (*Npc_circuit_action_step_tbl[])(void);
extern void (*Npc_wander_action_step_tbl[])(void);
void Sce_event_start(s32);

extern void (*Npc_act_talk2_step_tbl[])(void);
extern void (*Npc_act_talk_anim8_step_tbl[])(void);
extern void (*Npc_act_talk_save_step_tbl[])(void);
extern void (*Npc_act_talk_side_step_tbl[])(void);
extern void (*Npc_act_talk_step_tbl[])(void);
extern void (*Shot11_variant_tbl[])(void);

/* ST0C ovl0 (== ST0CB == ST0CC, sha1-verified over the whole code chunk).
 * Whole text is one C segment; the 34 bodies below were already solved in ST03
 * and are byte-identical here (the body hash is over raw instruction words, so
 * identical bodies imply identical call targets). Each one was still
 * re-verified against ST0C's OWN asm before landing -- 34/34.
 * Everything else is INCLUDE_ASM, including the jump-table users.
 */

/* The work of an area routine, as the routines here see it. */
typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  step;     /* 0x04 */
} EVE_WORK;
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
    u8      padA8[0x328 - 0xA8];
    s16     x328;                /* 0x328 stepped/clamped angle output */
    u8      pad32A[0x350 - 0x32A];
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

typedef struct EFFECT_REQ {
    u8      flags;                  /* 0x000 effect kind */
    u8      pad1;
    u8      kind;                  /* 0x002 sub-kind / flags */
    u8      variant;                  /* 0x003 parameter */
    u8      pad4[0x1C - 0x4];
    s16     x;                 /* 0x01C X */
    s16     y;                 /* 0x01E Y (-1 = use default) */
    s16     z;                 /* 0x020 Z */
    u8      pad22[0x38 - 0x22];
    PosXYZ  pos;                 /* 0x038 */
} EFFECT_REQ;

typedef struct SCE_TBL {
    u32  num;
    u8  *list;
} SCE_TBL;

void Sce_actor_spawn_table(SCE_TBL *st);
extern SCE_TBL St0C_area0_phase1_actor_tbl;
extern SCE_TBL St0C_area0_phase6_actor_tbl;
extern SCE_TBL St0C_area0_phase8_actor_tbl;
extern SCE_TBL St0C_area0_phase9_actor_tbl;
extern SCE_TBL St0C_area0_phase10_actor_tbl;

typedef struct LATCH_WORK {
    u8  pad0[0xD];
    s8  xD;                      /* 0x00D pending-next-routine */
    u8  padE[0x168 - 0xE];
    u8  x168;
    u8  x169;
    u8  pad16A[0x448 - 0x16A];
    u8  x448;                    /* 0x448 requested action */
} LATCH_WORK;

typedef struct FLAG_WORK {
    u8  pad0[0xFF];
    s8  xFF;
    u8  pad100[0x103 - 0x100];
    s8  x103;
    u8  pad104[0x107 - 0x104];
    s8  x107;
} FLAG_WORK;

extern SCE_TBL St0C_area0_phase4_actor_tbl;
void Map_block_life_clear(u16 id);
extern u8 Game_stage_no;
extern s8 Area_change_state;
extern u8 Area_change_pos_from_list;
extern u8 Area_change_stage_no;
extern u8 Area_change_area_no;
extern u8 Area_change_fade_in;
extern u8 Area_change_fade_out;

void func_80103AB0(s32 idx);
void func_80101B70(void);
s32  Sce_flag_test(s32 id);
void Sce_flag_on(s32 id);
u8  *Actor_alloc(void);
void Sce_actor_spawn_unslotted(u8 *p);
extern u8 D_801151DC[];
s16 x;
s16 y;
s16 z;
s16 unk6;
void Actor_free(void);
s16  Angle_turn_step(s16 target, s16 current, s16 step);
u16     x16;
extern PL_WORK2 Player_work;
s8      routine_0;
extern GAME_WORK2 Game_work;
s16 x0;
s16 x4;
s16 x6;
s16 x8;
s16 xC;
s16 xE;
extern s8 Talk_work[];
s32  Camera_in_move(void);
s32  Talk_start(void *, s32, s32, s32);
s16  Vec_turn_step(void *, void *, s16, s16);
s16  Angle_turn_step(s16, s16, s16);
void Vec_offset_by_heading(OFS *, s16, s16, s32, s32);
s32  MojiTaskKill();
s32  MojiTaskExec2(s32, s32);
void Shot_free(void);
extern s32  rand(void);
extern void Obj_anim_step_pose(ENEMY_WORK *);
extern void Obj_model_build_rot(ENEMY_WORK *);
extern s32  Map_cell_get(void *);
extern u8   Player_pos[];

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
extern s8 Game_story_phase;
extern u8 Player_weapon_mode;
extern u8 Stage_exit_dest_stage;
void Bg_init();
void Obj_list_create();
void Area_look_load();
void Area_map_set();
void St0C_exit_locks_set(void);

#ifndef STAGE_AREA_PICTURE_H
#include "stage_area_picture.h"
#endif
/* Sets up the current area: background layers, the map grid, whether the player has the weapons on
 * (in story phase 0 only once flag 0x1A is set, later always), the stage that one exit leads to (3
 * before phase 7, 0x1B from then on), the exit table, the objects of the placement list, the block
 * looks, no on-screen map, and the exit locks. */
void Stage_area_enter(void) {
    extern StageAreaPicture Map_area_grids[];
    extern s32 Stage_area_bg_tbl[];
    extern s32 Stage_obj_list_tbl[];
    extern s32 Stage_area_exit_tbl[];
    extern s32 Stage_area_light_tbl[][10];
    extern u8 Stage_block_look_tbl[][8];
    extern s32 Stage_area_block_look_index_tbl[];
    s8 *current = (s8 *)&Game_area_no;
    s32 area;
    PictureScratch *scratch = (PictureScratch *)0x1F800040;
    u8 width, height, u, v;
    s32 image;
    s32 address = 0x8015C000;
    PLAYER_WORK *player;

    ((void (*)(s32))Bg_init)(Stage_area_bg_tbl[*current]);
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
    image = Map_area_grids[area].image;
    scratch->image = image;
    scratch->address = address;
    player = (u8 *)&Player_work;
    if (*(s8 *)&Game_story_phase == 0) {
        if (((s32 (*)(s32))Sce_flag_test)(0x1A) == 0) {
            *(u8 *)&Player_weapon_mode = 0;
        } else {
            *(u8 *)&Player_weapon_mode = 1;
        }
    } else {
        if (*(s8 *)&Game_story_phase < 7) {
            *(u8 *)&Stage_exit_dest_stage = 3;
        } else {
            *(u8 *)&Stage_exit_dest_stage = 0x1B;
        }
        player->weapon_mode = 1;
    }
    current = (s8 *)&Game_area_no;
    *(s32 *)0x1F800050 = Stage_area_exit_tbl[*current];
    ((void (*)(s32, s32))Obj_list_create)(Stage_obj_list_tbl[*current], *(s8 *)&Area_change_pos_from_list);
    ((void (*)(void *, void *))Area_look_load)(Stage_block_look_tbl[Stage_area_block_look_index_tbl[*current]], Stage_area_light_tbl[*current]);
    ((void (*)(s32))Area_map_set)(0);
    ((void (*)(void))St0C_exit_locks_set)();
}

void Sce_actor_tbl_clear(void);
void Sce_exit_lock_set_list(void *, void *);
extern u8 St0C_exit_lock_tbl[];
extern u8 St0C_phase_exit_lock_tbl[];
extern s8 Game_story_phase;
extern u8 Sce_area_step;
/* Empties the scene actor slots, sets the exit locks from a common list and the list of the
 * story phase, and clears the area routine's step. */
void St0C_exit_locks_set(void) {
    Sce_actor_tbl_clear();
    Sce_exit_lock_set_list(St0C_exit_lock_tbl, St0C_phase_exit_lock_tbl + Game_story_phase * 8);
    *(s32 *) &Sce_area_step = 0;
}

/* Runs the first event handler when flag 0x1FF is clear, else the table handler for the pair of indices. */
extern s32 (*Stage_area_prep_tbl[])();
extern s32 *Stage_area_phase_tbl[];
extern s32 Sce_area_work[];
extern s8 Game_area_no;

/* Each frame with no scene running: calls the area's own routine while story
   flag 0x1FF is clear, then the routine for this story phase and area once it
   is set. */
void Stage_event_check(void) {
    s32 *row;

    if (Sce_flag_test(0x1FF) == 0) {
        Stage_area_prep_tbl[Game_area_no]((void *)Sce_area_work);
    }
    if (Sce_flag_test(0x1FF) != 0) {
        row = Stage_area_phase_tbl[Game_story_phase];
        ((void (*)(void *))row[Game_area_no])((void *)Sce_area_work);
    }
}

void *Map_block_model_set();
void Sce_actor_spawn(u8 *);
extern u8 St0C_area0_phase0_actor[];

/* Area routine of area 0 in story phase 0. Once: spawns one scene entry, clears bit 0x20 of its
 * byte 6 and swaps the model of the map block at (0xB00, 0, 0x900). */
void St0C_area0_phase0_run(void *record) {
    SCE_AREA_WORK *area = record;
    s16 point[3];
    u8 *actor;

    if (area->step == 0) {
        actor = ((u8 *(*)(u8 *))Sce_actor_spawn)(St0C_area0_phase0_actor);
        actor[6] &= 0xDF;
        point[0] = 0xB00;
        point[1] = 0;
        point[2] = 0x900;
        ((s32 (*)(s32, s32))Map_block_model_set)(Map_cell_get(point), 0xE0100);
        area->step = 0xFF;
    }
}

/* Area routine: spawns the area's table of actors once. */
void St0C_area0_phase1_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_spawn_table(&St0C_area0_phase1_actor_tbl);
        evp->step = 0xFF;
    }
}

/* Does nothing. */
void St0C_area1_phase1_run(EVE_WORK *work) {
}

/* Area routine: spawns the area's table of actors once. */
void St0C_area0_phase2_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_spawn_table(&St0C_area0_phase1_actor_tbl);
        evp->step = 0xFF;
    }
}

/* Does nothing. */
void St0C_area1_phase2_run(EVE_WORK *work) {
}

extern u8 St0C_area0_phase3_lock_tbl[];

/* Area routine of area 0 in story phase 3. Starts scene 0x1E if story flag 0x30 is clear. Once
 * that flag is set, empties the life of map block 0x19D, sets new exit locks and stops. */
void St0C_area0_phase3_run(SCE_AREA_WORK *area) {
    switch (area->step) {
    case 0:
        if (Sce_flag_test(0x30) == 0) {
            Sce_event_start(0x1E);
            area->step++;
        } else {
            area->step++;
        }
        break;
    case 1:
        if (Sce_flag_test(0x30) != 0) {
            Map_block_life_clear(0x19D);
            Sce_exit_lock_set_list(St0C_exit_lock_tbl, St0C_area0_phase3_lock_tbl);
            area->step = 0xFF;
        }
        break;
    case 2:
        break;
    }
}

/* Area routine of area 1 in story phase 3: starts scene 0x18 while story flag 0x28 is set. */
void St0C_area1_phase3_run(void) {
    if (Sce_flag_test(0x28)) {
        Sce_event_start(0x18);
    }
}

/* Area routine, once: spawns a table of scene actors and empties the life of map block 0x19D. */
void St0C_area0_phase4_run(SCE_AREA_WORK *area) {
    if (area->step == 0) {
        Sce_actor_spawn_table(&St0C_area0_phase4_actor_tbl);
        Map_block_life_clear(0x19D);
        area->step = 0xFF;
    }
}

/* Area routine, once: spawns a table of scene actors and empties the life of map block 0x19D. */
void St0C_area0_phase5_run(SCE_AREA_WORK *area) {
    if (area->step == 0) {
        Sce_actor_spawn_table(&St0C_area0_phase4_actor_tbl);
        Map_block_life_clear(0x19D);
        area->step = 0xFF;
    }
}

/* Area routine, once: spawns a table of scene actors and empties the life of map block 0x19D. */
void St0C_area0_phase6_run(SCE_AREA_WORK *area) {
    if (area->step == 0) {
        Sce_actor_spawn_table(&St0C_area0_phase6_actor_tbl);
        Map_block_life_clear(0x19D);
        area->step = 0xFF;
    }
}

/* Area routine, once: spawns a table of scene actors and empties the life of map block 0x19D. */
void St0C_area0_phase8_run(SCE_AREA_WORK *area) {
    if (area->step == 0) {
        Sce_actor_spawn_table(&St0C_area0_phase8_actor_tbl);
        Map_block_life_clear(0x19D);
        area->step = 0xFF;
    }
}

/* Area routine, once: spawns a table of scene actors and empties the life of map block 0x19D. */
void St0C_area0_phase9_run(SCE_AREA_WORK *area) {
    if (area->step == 0) {
        Sce_actor_spawn_table(&St0C_area0_phase9_actor_tbl);
        Map_block_life_clear(0x19D);
        area->step = 0xFF;
    }
}

/* Area routine, once: spawns a table of scene actors and empties the life of map block 0x19D. */
void St0C_area0_phase10_run(SCE_AREA_WORK *area) {
    if (area->step == 0) {
        Sce_actor_spawn_table(&St0C_area0_phase10_actor_tbl);
        Map_block_life_clear(0x19D);
        area->step = 0xFF;
    }
}

extern u8 Sce_area_step;
extern u8 St0C_area0_prep_actor;

/* Area routine of area 0 while story flag 0x1FF is clear. On the first step, if flag 0x21B is set
 * and 0x22A is not, spawns one scene entry (not kept in a slot). Then sets flag 0x1FF. */
s32 St0C_area0_prep_run(void) {
    if ((Sce_area_step == 0) && (Sce_flag_test(0x21B) != 0) && (Sce_flag_test(0x22A) == 0)) {
        Sce_actor_spawn_unslotted(&St0C_area0_prep_actor);
    }
    Sce_flag_on(0x1FF);
    return 0;
}

/* Area routine that only sets story flag 0x1FF, so that the routine of the story phase runs. */
s32 St0C_area1_prep_run(void) {
    Sce_flag_on(0x1FF);
    return 0;
}

/* Asks for a change to another area of the current stage with no fade (state -1). */
void Scene18_area_change_seamless(u8 area) {
    Area_change_state = -1;
    Area_change_area_no = area;
    Area_change_pos_from_list = 0;
    Area_change_fade_out = 0xFF;
    Area_change_fade_in = 0xFF;
    Area_change_stage_no = Game_stage_no;
}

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

void Vec_fixed_to_short(void *, void *);
extern s32 (*Sce_pl_script_no_tbl[])();

/* Runs the scene's script for the player, picked by the player's byte 0xC,
   then rounds the scripted place and the position into their s16 copies. */
void Sce_pl_script_run(PLAYER_WORK *player) {
    Sce_pl_script_no_tbl[(s8)player->script_no]();
    Vec_fixed_to_short(&player->saved_x_fixed, &player->saved_x);
    Vec_fixed_to_short(&player->x_fixed, &player->x);
}

extern s32 Player_place_x_fixed;
extern s32 Player_place_y_fixed;
extern s32 Player_place_z_fixed;

/* Scene 0x18, cue routine of shot 0 part 0. At cue time 0 changes area (2 in stage 0xB, else 0),
 * sets the player's scripted place and heading; at time 10 starts player script routine 1. */
void Scene18_cue_0_0(SCENE_WORK *scene) {
    PLAYER_WORK *player = (u8 *)&Player_work;

    if (scene->cue_time == 0) {
        if (*(s8 *)&Game_stage_no == 0xB) {
            Scene18_area_change_seamless(2);
            Player_place_x_fixed = 0xFE000000;
            Player_place_z_fixed = 0xFE000000;
            Player_place_y_fixed = 0xFEFF0000;
        } else {
            Scene18_area_change_seamless(0);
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

EFFECT_REQ *Effect_alloc(void);

/* Scene 0x18, cue routine of shot 0 part 1. Changes area (6 in stage 0xB, else 1), sets flag 2 on the
 * actor of slot 0, spawns an effect of kind 5 at time 5, and sets that actor to action 1 at time
 * 0x72 and back to 0 at 0xAC. */
void Scene18_cue_0_1(SCENE_WORK *scene) {
    OBJ_WORK *other;
    EFFECT_WORK *effect;

    if (scene->cue_time == 0) {
        Scene18_area_change_seamless((s8)Game_stage_no == 0xB ? 6 : 1);
        other = scene->actors[0];
        other->flags |= 2;
    }
    if (scene->cue_time == 5) {
        effect = (u8 *)Effect_alloc();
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
        other = scene->actors[0];
        other->act = 1;
    }
    if (scene->cue_time == 0xAC) {
        other = scene->actors[0];
        other->act = 0;
    }
}

/* Scene 0x18, cue routine of shot 0 part 2. Changes area (2 in stage 0xB, else 0), clears flag 2 on
 * the slot 0 actor, starts player script routine 3, and clears flag 1 of the player's first byte
 * from time 1 to time 0x14. */
void Scene18_cue_0_2(SCENE_WORK *scene) {
    u8 *player = (u8 *)&Player_work;

    if (scene->cue_time == 0) {
        if (*(s8 *)&Game_stage_no == 0xB) {
            Scene18_area_change_seamless(2);
        } else {
            Scene18_area_change_seamless(0);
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

/* Scene 0x18, cue routine of shot 0 part 3. Sets flag 2 on the actors of slots 1 and 2, changes
 * area (7 in stage 0xB, else 2) and zeroes the player's scripted place. At time 15 moves both
 * actors to their next action; at time 0x46 starts player script routine 2. */
void Scene18_cue_0_3(SCENE_WORK *scene) {
    PLAYER_WORK *player = (u8 *)&Player_work;

    if (scene->cue_time == 0) {
        *scene->actors[1] |= 2;
        *scene->actors[2] |= 2;
        if (*(s8 *)&Game_stage_no == 0xB) {
            Scene18_area_change_seamless(7);
        } else {
            Scene18_area_change_seamless(2);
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
void Sce_actor_spawn(u8 *);
void Obj_work_flag_change(s32, s32);
extern u8 Player_mode;
extern u8 Player_action;
extern s32 Player_script_step;
extern u8 *Sce_camera_script;
extern u8 Scene18_actor_tbl[];
extern u8 Scene18_other_stage_camera[];
extern u8 Scene18_st0B_camera[];
extern u8 Scene18_cue_tbl[];
/* Sets up the scene: starts the scripted camera with the script for this stage, sets the cue list,
 * frees the objects of several pools, spawns the scene's entries and puts the player in scripted
 * mode. The loop reads ten entries but the table has three: the rest is camera script, whose class
 * bytes spawn nothing. */
void Scene18_cue_start(SCENE_WORK *scene) {
    s32 i;

    Sce_camera_start(0, 0, 0);
    Obj_work_flag_change(0x56, 0x80);
    if (*(s8 *)&Game_stage_no == 0xB) {
        Sce_camera_script = Scene18_st0B_camera;
    } else {
        Sce_camera_script = Scene18_other_stage_camera;
    }
    scene->cue = Scene18_cue_tbl;
    for (i = 0; i < 10; i++) {
        Sce_actor_spawn((Scene18_actor_tbl + i * 0x14));
    }
    Player_mode = 3;
    Player_action = 1;
    Player_script_step = 0;
}

/* Runs the routine of the scene's current cue, unless its shot byte is 0xFF (the end of the cue list). */
void Sce_cue_run(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

extern s16 Screen_fade_state;
extern s16 Area_change_pos;
extern s16 Area_change_pos_y;
extern s16 Area_change_pos_z;
extern s16 Area_change_heading;
extern s16 Player_place_x_fixed_int;
extern s16 Player_place_y_fixed_int;
extern s16 Player_place_z_fixed_int;
extern s16 Player_place_heading;
extern u8 Sound_fade_bits;
s32 Pl_control_take_try();
s32 Cd_reading_check();
s32 Sce_skip_check();
void Sound_fade_request();
void Sound_effect_off_all();
void Cd_xa_play();
s32 Screen_fade_start();
void Sce_camera_move();
void Sce_cue_update();
void Cd_xa_control();
s32 Pl_control_return();

typedef struct {
    u8 active;
    u8 pad1[3];
    u8 step;
    u8 pad5[7];
    s32 timer;
    u8 pad10[0x94];
    u8 *script;
} Scene_801019A8;

typedef struct {
    s8 mode;
} Request_801019A8;

/* Scene 0x18: takes hold of the player, starts an XA clip (one for stage 0x0B, another elsewhere),
   sets the scene up, plays its cues until they end or are skipped, then changes to stage 0x14 (from
   stage 0x0B) or stage 0x0E and lets the player go. */
void Scene18_main(void *arg) {
    Scene_801019A8 *scene = arg;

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
        ((void (*)(void *))Scene18_cue_start)(scene);
        scene->step++;
    case 4:
        if (*(s16 *)&Screen_fade_state == 0 && (*scene->script == 0xFF || ((s32 (*)(void))Sce_skip_check)())) {
            ((void (*)(s32))Screen_fade_start)(10);
            scene->step++;
        }
    case 5:
        ((void (*)(void *))Sce_cue_run)(scene);
        ((void (*)(void *))Sce_pl_script_run)(&Player_work);
        if (((Request_801019A8 *)&Area_change_state)->mode == -1) {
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
                ((Request_801019A8 *)&Area_change_state)->mode = 2;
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
                ((Request_801019A8 *)&Area_change_state)->mode = 2;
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

extern s32 (*Actor00_r1_mode_tbl[])();

/* Entry: runs the mode routine, then clears the hit word at 0x35C. */
void Actor00_r1_main(ACTOR00_R1_WORK *actor) {
    Actor00_r1_mode_tbl[actor->mode]();
    actor->state.hit_word = 0;
}

extern u8 **Actor_param_tbl;
extern u8 Actor00_r1_body_box[];
s32 Sight_probe_init(void *, s32, s32);
s32 Actor00_r1_play(void *);

/* Mode 0: loads the model, life (from the kind's parameter row), body box and sight probe. The
   variant picks the first action: 0 waits, 1 jumps back (with flag 0x100, which lets hits count,
   cleared until that ends), 2 starts in action 3, the one used when life is gone. */
void Actor00_r1_init(ACTOR00_R1_WORK *work) {
    work->flags |= 2;
    Obj_model_set((s32)work, 0);
    *(s32 *)&work->scale_x = 0x02000200;
    *(s32 *)&work->scale_z = 0x200;
    work->color = 0x4210;
    work->pitch = 0;
    work->roll = 0;
    *(s32 *)&work->turn_a = 0;
    *(s32 *)&work->speed_x = 0;
    *(s32 *)&work->speed_z = 0;
    work->state.work_flags = 0x10E;
    work->state.unk_34C = 0;
    *(s32 *)&work->state.unk_350 = 0;
    work->state.hit_word = 0;
    work->state.unk_360 = 0;
    work->state.wait_timer = 0;
    Sight_probe_init(&work->state.sight_probe, 0, -0x60);
    work->state.keep_timer = 0x12C;
    work->life_before = work->life_max = work->life = Actor_param_tbl[work->kind][0x18];
    work->body_box = Actor00_r1_body_box;
    work->examine_box = 0;
    switch (work->variant) {
    case 0:
        work->mode = 1;
        work->act = 0;
        *(s16 *)&work->step = 0;
        Obj_anim_set(work, 0, 0);
        break;
    case 1:
        work->mode = 1;
        work->act = 2;
        *(s16 *)&work->step = 0;
        Obj_anim_set(work, 0, 0);
        work->state.work_flags &= 0xFEFF;
        break;
    case 2:
        work->mode = 1;
        work->act = 3;
        *(s16 *)&work->step = 0;
        Obj_anim_set(work, 0, 0);
        break;
    }
    Actor00_r1_play(work);
}

s32 Actor00_r1_damage_take();
void Hit_sphere_add();
extern void (*Actor00_r1_act_tbl[])(void *);

typedef struct { s16 x, y, z, pad; } Vec16_80101E90;
typedef struct { s32 x, y, z, pad; } Vec32_80101E90;

typedef struct {
    u16 flags;
    s16 chance;
    s16 tick;
    u8 pad6[4];
    s16 wait;
    Vec16_80101E90 mark;
    s32 markWork;
    u8 pad18[0x36 - 0x18];
    u16 rest;
} State_80101E90;

typedef struct {
    u8 state, slot;
    u8 pad2[4];
    u8 x6;
    u8 pad7[2];
    u8 routine, stage, sub;
    u8 padC[8];
    Vec16_80101E90 pos;
    Vec32_80101E90 fixed;
    Vec16_80101E90 prevPos;
    Vec32_80101E90 prevFixed;
    u8 pad44[0x54 - 0x44];
    Vec16_80101E90 turn;
    Vec16_80101E90 prevTurn;
    u8 pad64[0x80 - 0x64];
    u32 distance;
    u8 pad84[0xAC - 0x84];
    u8 action, prevAction;
    u8 padAE[0x15E - 0xAE];
    /* 0x15E */ s16 color;
    u8 pad160[0x348 - 0x160];
    State_80101E90 work;
} Actor_80101E90;

/* Per-frame play of actor kind 0x00, routine 1. Keeps last frame's pose, takes damage, runs the
 * action of byte 9 and sends actions 0, 1, 2 and 4 to action 4 when flag 1 of the work flags is
 * set. Also: frees the actor when it is far from the player and its countdown is over, runs two
 * countdowns, animates, queues the shadow, and while flag 2 of the work flags is set adds a hit
 * sphere 0x28 above it.
 * The height is worked out before a do { } while (0) that holds the store and the call. It is
 * there for the match: only this form leaves the empty slot after the load. The original
 * probably had a macro that ended in such a loop. */
s32 Actor00_r1_play(void *arg) {
    Actor_80101E90 *actor = arg;
    State_80101E90 *work;
    s32 y;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevTurn = actor->turn;
    actor->color = 0x4210;
    actor->work.chance = rand();
    work = &actor->work;
    if ((actor->work.flags & 0x104) == 0x104) {
        ((s32 (*)(void *))Actor00_r1_damage_take)(actor);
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
        ((void (*)(void *))Actor_free)(actor);
    }
    if (work->wait != 0) {
        work->wait--;
    }
    if (work->rest != 0) {
        work->rest--;
    }
    if (actor->prevAction != actor->action) {
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, actor->action, 0);
    } else {
        ((void (*)(void *))Obj_anim_step)(actor);
    }
    if (actor->state & 2) {
        ((void (*)(void *, s32, s32, s32))Shadow_queue_obj)(actor, 0x30, 0x200, 0);
    }
    if (actor->state & 1) {
        if (work->flags & 2) {
            work->mark = actor->pos;
            y = (u16)work->mark.y - 0x28;
            do {
                work->mark.y = y;
                ((void (*)(void *, s32, s32, s32, s32, s32 *, s32, s32, s32))Hit_sphere_add)(&work->mark, 0x28, 0, 0x8000, actor->slot, &work->markWork, 0x04000000, 0x800000, 0x80);
            } while (0);
        }
    }
}

/* Mode 2: gives the actor's slot back. */
void Actor00_r1_free(void) {
    Actor_free();
}

#include "stage_bits_state.h"
/* Waits, holding animation 0, until flag 0x10 is set or the hit word shows damage; then marks the
   action done. */
void Actor00_r1_act_wait(ACTOR00_R1_WORK *actor) {
    BitsState *state = (BitsState *) (&actor->state.work_flags);

    switch (actor->step) {
    case 0:
        actor->step++;
        actor->anim_no = 0;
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
extern u8 Actor00_r1_die_drop_tick_tbl[];
extern u8 Actor00_r1_die_part_tbl[][4];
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
    /* 0x15E */ s16 color;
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
    EFFECT83_WORK *effect;
    s32 hit;

    switch (actor->stage) {
    case 4:
        if (!(state->hit & 0x20000000)) {
            if (state->tick == Actor00_r1_die_drop_tick_tbl[actor->sub] && state->dropped < 3) {
                for (i = 0; i < 4; i++) {
                    effect = Effect_alloc();
                    if (effect == NULL) {
                        break;
                    }
                    effect->flags = 3;
                    effect->kind = 0x83;
                    effect->variant = 0;
                    effect->pos_x = actor->parts[Actor00_r1_die_part_tbl[actor->sub][i]].x;
                    effect->pos_y = actor->parts[Actor00_r1_die_part_tbl[actor->sub][i]].y - i * 0xC;
                    effect->pos_z = actor->parts[Actor00_r1_die_part_tbl[actor->sub][i]].z;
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
    actor->color = 0x190C;
}

typedef struct { u8 b[8]; } Bytes8_8010B438;
typedef struct { s32 w[4]; } Words4_8010B438;

/* Runs away from the player: turns its heading to point away from them and moves forward. On a wall or a change
   of floor height over 0x10 it goes back to its last position and turns round. On a frame where the random
   halfword is a multiple of 0x200 it changes to action 1, the leap forward. */
void Actor00_r1_act_back_away(ACTOR00_R1_WORK *actor) {
    ACTOR00_R1_STATE *state = &actor->state;
    u8 *player = (u8 *)&Player_work;
    s32 hit;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->speed_x = 0xC0;
        actor->walk_turn = 0x18;
        actor->anim_no = 9;
    case 1:
        actor->heading = ((u16)actor->heading + Vec_turn_step(player + 0x14, &actor->x, actor->heading, 0x18)) & 0xFFF;
        Obj_move_by_heading(actor, actor->speed_x, 0, 0);
        hit = Obj_map_collide(actor);
        actor->y_fixed = (actor->y = Obj_ground_height_get(actor)) << 16;
        if ((hit & 0xF00) || ((actor->y - actor->prev_y) >= 0 ? (actor->y - actor->prev_y) : -(actor->y - actor->prev_y)) > 0x10) {
            *(Bytes8_8010B438 *)&actor->x = *(Bytes8_8010B438 *)&actor->prev_x;
            *(Words4_8010B438 *)&actor->x_fixed = *(Words4_8010B438 *)&actor->prev_x_fixed;
            actor->heading = ((u16)actor->heading + 0x800) & 0xFFF;
        }
        if (!(state->random & 0x1FF)) {
            actor->act = 1;
            *(s16 *)&actor->step = 0;
        }
        break;
    }
}

extern u8 Actor00_r1_damage_part_tbl[];
s32 Hit_side_calc(void *, void *, s16, s32);

/* Takes the damage in the hit word; only hits with a bit of 0x38000000 lower the life. At no life
   left it starts four puffs and sets action 3. Otherwise, with flag 8, a hit with bit 0x20000000 or
   enough added-up damage (parameter byte 0x19) turns the actor and sets action 2 (leap back) for a hit from
   the front or action 1 (leap forward) for one from behind. Flashes the colour. Returns 1 always. */
s32 Actor00_r1_damage_take(ACTOR00_R1_WORK *work) {
    ACTOR00_R1_STATE *st = &work->state;
    s32 damage = work->state.hit_word & 0xFFFFFF;
    s16 i;
    s32 turn;
    EFFECT83_WORK *part;
    ACTOR_JOINT_STEP *joint1;
    ACTOR_JOINT_STEP *joint2;
    ACTOR_JOINT_STEP *joint3;

    if (damage != 0) {
        if (work->state.hit_word & 0x38000000) {
            work->life_before = (u16)work->life;
            work->life -= damage;
            if (work->life <= 0) {
                work->life = work->life_before = -1;
                work->state.work_flags &= 0xFFF3;
                damage = Actor_param_tbl[work->kind][0x19];
                for (i = 0; i < 4; i++) {
                    part = (u8 *)Effect_alloc();
                    if (part == NULL) {
                        break;
                    }
                    part->flags = 1;
                    part->kind = 0x83;
                    part->variant = 3;
                    joint1 = (u8 *)work + Actor00_r1_damage_part_tbl[i] * 8;
                    part->pos_x = joint1->joint_x;
                    joint2 = (u8 *)work + Actor00_r1_damage_part_tbl[i] * 8;
                    part->pos_y = joint2->joint_y - i * 12;
                    joint3 = (u8 *)work + Actor00_r1_damage_part_tbl[i] * 8;
                    part->pos_z = joint3->joint_z;
                }
                work->act = 3;
                *(s16 *)&work->step = 0;
            }
            if (st->work_flags & 8) {
                st->damage_sum += damage;
                if ((st->hit_word & 0x20000000) || st->damage_sum >= Actor_param_tbl[work->kind][0x19]) {
                    Sound_call2(0xA2, (void *)(&work->x));
                    turn = Hit_side_calc(&work->x, &st->hit_from_x, work->heading, 0);
                    work->heading = turn + 0x800;
                    if (turn & 0xFFFF0000) {
                        work->act = 1;
                    } else {
                        work->act = 2;
                    }
                    st->damage_sum = 0;
                }
                *(s16 *)&work->step = 0;
            } else {
                Sound_call2(0xA0, (void *)(&work->x));
            }
            work->color = 0x7FFF;
        } else {
            Sound_call2(0xA3, (void *)(&work->x));
        }
    }
    return 1;
}

/* Entry: runs the mode routine of byte 8. */
void Npc_main(NPC_WORK *actor) {
    Npc_mode_tbl[actor->mode]();
}

typedef struct {
    s16 mode;
    u8 pad2[6];
    s16 timer;
    u16 homeAngle;
    PosXYZ home;
    u8 pad14[0x20 - 0x14];
    s16 range;
} SpawnState;

typedef struct {
    u8 flags, id, kind, variant;
    u8 pad4[4];
    u8 mode, act, step, xB, voice, options;
    u8 padE[2];
    void *examine_box;
    PosXYZ pos;
    u8 pad1C[0x44 - 0x1C];
    s16 speed_x, speed_y, speed_z;
    u8 pad4A[10];
    s16 pitch;
    u16 heading;
    s16 roll;
    u8 pad5A[0x6E - 0x5A];
    s16 life;
    u8 pad70[8];
    s32 body_box;
    u8 pad7C[0xB0 - 0x7C];
    s16 life_max, life_before;
    u8 padB4[0x158 - 0xB4];
    u32 scale_xy;                /* scale_x and scale_y */
    /* The initial word store also clears the high half before setting it. */
    union {
        u32 word;
        struct { u16 scale_z, color; } halves;
    } scale_z_color;
    u8 pad160[0x348 - 0x160];
    SpawnState state;
} SpawnActor;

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
s32 Npc_player_near_ahead_check(NPC_WORK *work, s16 arg1, s32 range);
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

/* Mode 2: gives the actor's slot back. */
void Npc_free(void) {
    Actor_free();
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Npc_act_stand(u8 *o) {
    Npc_stand_action_step_tbl[o[0xA]]();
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
void Npc_act_patrol(u8 *o) {
    Npc_patrol_action_step_tbl[o[0xA]]();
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

/* Patrol, step 2: walks forward. At the end of the line it turns to the facing that a
 * nibble of the byte at 0xF gives; if the player is in the way it stops for 60 frames. */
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
    } else if (Npc_player_near_ahead_check((ACTOR_WORK *) actor, 0x40, 0x64) & 0xFF) {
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

/* Patrol, step 9: after stopping for the player. If the player is still in the way it
 * turns back, or waits longer near the start of the line; if not it walks on. */
void Npc_act_patrol_blocked(NPC_WORK *actor) {
    u16 timer;

    timer = (u16)actor->timer - 1;
    actor->timer = timer;
    if ((timer << 0x10) == 0) {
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

/* Patrol, step 10: when the animation ends, goes on to the turn in step 8. */
void Npc_act_patrol_end_anim(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->step = 8;
        npc->action = Npc_walk_anim_get(npc->kind);
    }
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Npc_act_circuit(u8 *o) {
    Npc_circuit_action_step_tbl[o[0xA]]();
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

/* Circuit, step 6: after stopping for the player. If the player is still in the way it
 * turns back the other way; if not it picks again. */
void Npc_act_circuit_blocked(NPC_WORK *actor) {
    u16 timer;

    timer = (u16)actor->timer - 1;
    actor->timer = timer;
    if ((timer << 0x10) == 0) {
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

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Npc_act_wander(u8 *o) {
    Npc_wander_action_step_tbl[o[0xA]]();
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

/* Wander, step 4: runs in a small circle until the timer ends. With the player in the
 * way it stops and turns round (step 6). */
void Npc_act_wander_circle(NPC_WORK *actor) {
    u16 timer;
    u8 phase;

    if (Npc_player_near_ahead_check(actor, 0x40, 0x64) & 0xFF) {
        phase = actor->step;
        actor->step = 6;
        actor->u.wander.saved_step = (s16) phase;
        actor->u.wander.saved_anim = (s16) actor->anim_no;
        actor->anim_no = Npc_idle_anim_get(actor->kind);
        return;
    }
    timer = (u16)actor->timer - 1;
    actor->timer = timer;
    if ((timer << 0x10) == 0) {
        actor->step = 1;
    }
    Obj_move_by_heading((NpcActor *) actor, actor->speed_x, 0, 0);
    actor->heading = ((u16)actor->heading + 0x80) & 0xFFF;
}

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

/* Talking to the player: runs the routine for the talk step (byte 0x34B). */
void Npc_act_talk(u8 *o) {
    Npc_act_talk_step_tbl[o[0x34B]]();
}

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

/* Townsperson talk, gesture step: keeps turning to the player; when the animation ends goes back
 * to the idle one and the step before; when the message ends skips to the return step. */
void Npc_act_talk_gesture(NPC_WORK *actor) {
    actor->heading = (s16) (((u16) actor->heading + Vec_turn_step(&actor->x, Player_pos, actor->heading, actor->talk_turn_rate)) & 0xFFF);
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

/* Talking to the player: runs the routine for the talk step (byte 0x34B). */
void Npc_act_talk2(u8 *o) {
    Npc_act_talk2_step_tbl[o[0x34B]]();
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

/* Talking to the player: runs the routine for the talk step (byte 0x34B). */
void Npc_act_talk_side(u8 *o) {
    Npc_act_talk_side_step_tbl[o[0x34B]]();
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

/* Talking to the player: runs the routine for the talk step (byte 0x34B). */
void Npc_act_talk_save(u8 *o) {
    Npc_act_talk_save_step_tbl[o[0x34B]]();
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

/* Townsperson talk with the save screen, listening step: keeps turning to the player. When the
 * message ends, ends the camera shot and skips to the return step. When the save screen opens
 * (Game_work.routine_0 is 6), goes to the next step. */
void Npc_act_talk_save_listen(NPC_WORK *actor) {
    actor->heading = (s16) (((u16) actor->heading + Vec_turn_step(&actor->x, Player_pos, actor->heading, actor->talk_turn_rate)) & 0xFFF);
    if (*Talk_work == 0) {
        actor->talk_flags = (u16) (actor->talk_flags & 0xFFFB);
        actor->talk_step += 2;
        actor->anim_no = Npc_idle_anim_get(actor->kind);
        Camera_shot_end();
        return;
    }
    if (Game_work.routine_0 == 6) {
        actor->talk_step++;
    }
}

/* Talk with a camera shot, step 3: once back in play after the save screen, shows message
 * 0xDC and returns to step 2. */
void Npc_act_talk_save_after(NPC_WORK *actor) {
    if (Game_work.routine_0 == 3) {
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

/* Talking to the player: runs the routine for the talk step (byte 0x34B). */
void Npc_act_talk_anim8(u8 *o) {
    Npc_act_talk_anim8_step_tbl[o[0x34B]]();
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
void Actor10_parts12_show_set(ACTOR10_WORK *p, u8 f);
void Actor10_part3_show_set(ACTOR10_WORK *p, u8 f);
u8 Actor10_flyer_move(FlyingActor *actor, u32 *height);
void Actor10_flyer_spin_pick(ACTOR10_WORK *, u32);
void Actor10_flyer_player_watch(UpdateActor *);
void Actor10_flyer_wall_turn(ENEMY_WORK *work, s32 enable);

RODATA_FILE(01);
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

/* Shows (flag set) or hides model part 3: writes 0 or -1 to that part's shown byte, 0x107 of the
 * record. */
void Actor10_part3_show_set(ACTOR10_WORK *actor, u8 show) {
    if (show) {
        actor->part3_hidden = 0;
    } else {
        actor->part3_hidden = -1;
    }
}

/* Shows (flag set) or hides model parts 1 and 2: writes 0 or -1 to their shown bytes, 0xFF and
 * 0x103 of the record. */
void Actor10_parts12_show_set(ACTOR10_WORK *actor, u8 show) {
    if (show) {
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

/* Counts frames with wall contact (the count is never reset by a free frame). Past 60 it sets the target
 * angle to about 0x7D0 from the heading, nearly a half turn, and goes to mode 8. */
void Actor10_flyer_wall_turn(ENEMY_WORK *actor, s32 blocked) {
    if (blocked) {
        actor->timer++;
        if (actor->timer >= 0x3D) {
            actor->timer = 0;
            /* The three summands must stay FLAT and left-to-right with the
             * constant in the middle -- parenthesising the rand term attaches
             * the addiu to the angle register instead. See LESSONS. */
            actor->targetAngle = (actor->angle + 0x7D0 + (rand() & 0x3F)) & 0xFFF;
            actor->routine = 8;
        }
    }
}

s32 Map_outside_check(s16 *position);

/* Moves the flyer one frame with the map test. Returns 1 after freeing it if it left the map grid;
 * else puts the map contact flags in the second argument and returns 0. */
u8 Actor10_flyer_move(FlyingActor *actor, u32 *contact) {
    Obj_move_by_heading(actor, actor->speedX, actor->speedY, 0);
    if (Map_outside_check(&actor->x)) {
        ((void (*)(void *))Actor_free)(actor);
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

/* Save the pose (position, fixed point, rotation), then run the routine at offset 8. */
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

/* Removes the actor when it falls too far below the ground. Otherwise applies
 * gravity, moves it and updates its animation unless the move removed it. */
void Actor10_r1_play(FlyingActor *actor) {
    u32 height = (s16)Obj_ground_height_get((u8 *)actor) - 2000;

    if (actor->y < height) {
        ((void (*)(void *))Actor_free)(actor);
    }
    actor->speedY -= 0x10;
    if (!Actor10_flyer_move(actor, &height)) {
        Obj_anim_step(actor);
    }
}

typedef struct { s16 x, y, z, pad; } Vec_80104D04;
typedef struct { s32 x, y, z, pad; } Fixed_80104D04;
typedef struct {
    u8 pad00[8];
    u8 routine;
    u8 pad09[0xB];
    Vec_80104D04 pos;
    Fixed_80104D04 fixed;
    Vec_80104D04 prevPos;
    Fixed_80104D04 prevFixed;
    u8 pad44[0x10];
    Vec_80104D04 rot;
    Vec_80104D04 prevRot;
    u8 pad64[0xFA];
    s16 color;
    u8 pad160[0x190];
    s32 found;
} Actor_80104D04;

/* Saves last frame's position and angles, sets the colour word to 0x4210, runs the
   routine for the actor's mode, then clears the hit word of its hit sphere. */
void Actor33_main(void *arg) {
    extern void (*Actor33_mode_tbl[])();
    Actor_80104D04 *actor = arg;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->color = 0x4210;
    Actor33_mode_tbl[actor->routine](actor);
    actor->found = 0;
}

void Obj_model_set_extra(void *, void *);
void Obj_anim_set_pose(void *, s32, s32);
void Obj_model_build_yaw(void *);
extern u8 Actor33_body_box[];

/* Init of actor kind 0x33: model (a second one in stage 0xA area 0), flags and counters of the
 * record at 0x2E8, sight probe and life from Actor_param_tbl. Variant 1 starts with speed 0xA0. */
void Actor33_init(ACTOR33_WORK *actor) {
    ACTOR33_STATE *body;
    s16 life;

    actor->pitch = 0;
    actor->roll = 0;
    actor->flags |= 2;
    body = (u8 *)actor + 0x2E8;
    if (*(u16 *)&Game_stage_no == 0xA) {
        Obj_model_set_extra(actor, 0);
    } else {
        Obj_model_set((s32)actor, 0);
    }
    *(s32 *)&actor->scale_x = 0x03000300;
    *(s32 *)&actor->scale_z = 0x300;
    body->body_flags = 8;
    body->view_shifts[0] = 2;
    body->view_shifts[1] = 9;
    body->turret_yaw = 0;
    body->hit_word = 0;
    body->unk_2F4 = 0;
    body->view_shifts[2] = 4;
    body->burst_delay = 0;
    body->cannon_cooldown = 0;
    body->player_near = 0;
    body->gun_flags = 0;
    body->tread_sound_wait = 0;
    body->unk_331 = 0;
    body->damage_pile = 0;
    switch (actor->variant) {
    case 0:
        break;
    case 1:
        actor->speed_x = 0xA0;
        break;
    }
    body->unk_32A = 0;
    Sight_probe_init(&body->sight_probe[0], 0xB, -0x60);
    life = Actor_param_tbl[actor->kind][8] << 4;
    actor->anim_no = 0;
    actor->mode = 1;
    actor->color = 0x4210;
    actor->last_anim = 0;
    actor->act = 0;
    actor->airborne = 0;
    actor->body_box = Actor33_body_box;
    actor->life = life;
    actor->life_max = life;
    actor->life_before = life;
    Obj_anim_set_pose(actor, actor->anim_no, 0);
    Obj_model_build_yaw(actor);
}

extern u8 Scene_work[];
s32 Sight_probe_check();
s32 Hit_side_calc();
void Obj_anim_step_pose();
void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

typedef struct { s16 x, y, z, pad; } Vec16_80109664;

typedef struct {
    u8 pad0[0x76];
    s8 holding;
    u8 pad77[0x49];
    void *held;
} Player_80109664;

typedef struct {
    Vec16_80109664 mark;
    s32 hit;
    u8 padC[4];
    Vec16_80109664 from;
    u8 sight[0x28];
    u16 total, markLook;
    s16 reach;
    u8 pad46[4];
    u8 flags, recoil, routineBefore;
} Work_80109664;

typedef struct {
    u8 status, slot, moveSet;
    u8 pad3[6];
    u8 routine, stage;
    u8 padB[9];
    Vec16_80109664 pos;
    u8 pad1C[0x28];
    s16 speed;
    u8 pad46[0x10];
    s16 angle;
    u8 pad58[0x16];
    s16 life;
    u8 pad70[0x3C];
    u8 action;
    u8 padAD[5];
    s16 lifeBefore;
    u8 padB4[0xAA];
    s16 flash;
    u8 pad160[0x20];
    Vec16_80109664 centre;
    u8 pad188[0x2E8 - 0x188];
    Work_80109664 work;
} Actor_80109664;

/* Mode 1: notes whether the player is in sight, then takes any damage. Life at 0
   starts action 6; otherwise, unless the player stands on it (player 0x76 and 0xC0), damage adds up
   and past a per-kind limit starts action 5, reacting to the side the hit came from.
   Runs the action (not while a scene runs), turns the model's turret, queues itself
   for the solid-object test, draws the shadow and adds its hit sphere. */
void Actor33_play(Actor_80109664 *actor) {
    extern void (*Actor33_act_tbl[])();
    Work_80109664 *work = &actor->work;
    Player_80109664 *player = (Player_80109664 *)&Player_work;
    s32 damage;
    s32 held;
    u32 side;

    if (((s32 (*)(void *, void *))Sight_probe_check)(work->sight, actor) == 0) {
        work->flags &= ~0x10;
    } else {
        work->flags |= 0x10;
    }
    if (work->total != 0) {
        work->total--;
    }
    damage = work->hit & 0xFFFFFF;
    if (damage != 0) {
        actor->lifeBefore = actor->life;
        actor->life -= damage;
        if (actor->life <= 0) {
            work->flags &= ~8;
            actor->routine = 6;
        } else {
            if (player->holding == 0) {
                held = 0;
            } else {
                held = player->held == actor;
            }
            if (!held) {
                work->total += damage;
                if (!(work->flags & 4) && work->total >= (*(u8 ***)&Actor_param_tbl)[actor->moveSet][9]) {
                    work->flags |= 4;
                    work->total = 0;
                    work->routineBefore = actor->routine;
                    actor->routine = 5;
                    side = ((u32 (*)(void *, void *, s32, s32))Hit_side_calc)(&actor->pos, &work->from, actor->angle, 1) >> 16;
                    switch (side) {
                    case 0:
                    case 1:
                        actor->stage = side;
                        work->recoil = 8;
                        actor->speed = 0x8C;
                        break;
                    case 2:
                        actor->stage = 2;
                        actor->action = 3;
                        break;
                    case 3:
                        actor->stage = 2;
                        actor->action = 2;
                        break;
                    }
                    ((void (*)(s32, void *))Sound_call2)(0xA2, &actor->pos);
                } else {
                    ((void (*)(s32, void *))Sound_call2)(0xA0, &actor->pos);
                }
            } else {
                ((void (*)(s32, void *))Sound_call2)(0xA0, &actor->pos);
            }
            actor->flash = 0x7FFF;
        }
    }
    if (*(u8 *)&Scene_work == 0) {
        Actor33_act_tbl[actor->routine](actor);
    }
    ((void (*)(void *))Obj_anim_step_pose)(actor);
    *(s16 *)0x1F800132 = work->reach;
    ((void (*)(void *))Obj_model_build_yaw)(actor);
    if (work->flags & 8) {
        ((void (*)(void *, s32, s32, s32))Obj_solid_add)(actor, 1, -1, 0x1000008);
    }
    if (actor->status & 2) {
        ((void (*)(void *, s32, s32, s32))Shadow_queue_obj)(actor, 0xA0, 0x200, 0);
    }
    if (work->flags & 8) {
        work->mark.x = actor->centre.x;
        work->mark.y = actor->centre.y - 0x8C;
        work->mark.z = actor->centre.z;
        ((void (*)(void *, s32, s32, s32, s32, void *, s32, s32, s32))Hit_sphere_add)(
            &work->mark, 0x118, 0, 0x8000, actor->slot, &work->hit, work->markLook | 0x4080000, 0x800000, 0);
    }
}

/* Mode 2: gives the actor's slot back. */
void Actor33_free(void) {
    Actor_free();
}

/* Action 0: waits until the player is in sight. Then starts action 1, or, when the
   variant's high digit is set, action 2 with a timer of byte 0xD times 60 frames. */
void Actor33_act_wait(ACTOR33_WORK *actor) {
    if (!(actor->variant & 0xF0)) {
        if (actor->state.body_flags & 0x10) {
            actor->act = 1;
        }
    } else if (actor->state.body_flags & 0x10) {
        actor->act = 2;
        actor->state.action_timer = (s16) ((s8)actor->xD * 0x3C);
    }
}

void Obj_move_by_heading(void *, s32, s32, s32);
void Actor33_attack_pick();

typedef struct { s16 x, y, z, pad; } Vec16_801099DC;
typedef struct { s32 x, y, z, pad; } Vec32_801099DC;

typedef struct {
    u8 pad0[0x44];
    s16 head, stun;
    s8 treadSound, headSound;
    u8 flags;
    u8 pad4B[3];
    u8 state;
} Work_801099DC;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[5];
    u8 routine;
    u8 padA[4];
    u8 lean;
    u8 padF[5];
    Vec16_801099DC pos;
    Vec32_801099DC fixed;
    u8 pad2C[0x18];
    s16 speed;
    u8 pad46[0x10];
    s16 angle;
    u8 pad58[0x2E8 - 0x58];
    Work_801099DC work;
} Actor_801099DC;

#define AIM_801099DC(angle, step) \
    ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, (void *)&Player_pos, (angle) & 0xFFF, step)
#define SOUND_801099DC(n) ((void (*)(s32, void *))Sound_call2)(n, &actor->pos)
/* Plays a sound when the count is at zero and reloads it, else counts down. */
#define TICK_801099DC(count, sound, reload) \
    if (count == 0) { \
        SOUND_801099DC(sound); \
        count = reload; \
    } else { \
        count--; \
    }
/* The head turns fast toward the player when it lags the body's turn and
   slowly when it already turns the same way. */
#define HEAD_801099DC(same) \
    if (same) { \
        aim = AIM_801099DC(actor->angle + work->head, 6); \
    } else { \
        aim = AIM_801099DC(actor->angle + work->head, 0x18); \
    }

/* Action 1: turns the body and the turret toward the player and runs the weapons.
   The variant's low digit picks the movement: 0 turns on the spot, 1 also drives
   forward and starts action 4 when it meets a wall, 2 drives while turning by byte
   0xE each frame. Variants 0 and 1 do nothing while the player is out of sight. The
   tread and the turret each have a sound with its own repeat count. */
void Actor33_act_attack(void *arg) {
    Actor_801099DC *actor = arg;
    Work_801099DC *work = &actor->work;
    s32 mode;
    s32 turn, hit;
    s16 body, aim;

    mode = actor->kind & 0xF;
    if (mode == 0) {
        if (!(work->flags & 0x10)) {
            return;
        }
        turn = AIM_801099DC(actor->angle, 6);
        body = turn;
        aim = AIM_801099DC(actor->angle + work->head, 0xC);
        actor->angle = (actor->angle + turn) & 0xFFF;
        if ((s16)turn != 0) {
            TICK_801099DC(work->treadSound, 0xDB, 0x18)
        } else {
            work->treadSound = 0;
        }
        if (aim != 0) {
            TICK_801099DC(work->headSound, 0xDC, 8)
        } else {
            work->headSound = 0;
        }
        HEAD_801099DC(aim * body > 0)
        work->head = (work->head + aim) & 0xFFF;
        ((void (*)(void *))Actor33_attack_pick)(actor);
    } else if (mode == 1) {
        if (!(work->flags & 0x10)) {
            return;
        }
        if (!(work->state & 8)) {
            body = AIM_801099DC(actor->angle, 0xC);
            actor->angle = (actor->angle + body) & 0xFFF;
        } else {
            body = 0;
        }
        aim = AIM_801099DC(actor->angle + work->head, 0xC);
        if (body != 0) {
            TICK_801099DC(work->treadSound, 0xDB, 0x18)
        } else {
            work->treadSound = 0;
        }
        if (aim != 0) {
            TICK_801099DC(work->headSound, 0xDC, 8)
        } else {
            work->headSound = 0;
        }
        if (body != 0) {
            HEAD_801099DC(body * aim > 0)
        }
        work->head = (work->head + aim) & 0xFFF;
        actor->speed = 0xA0;
        TICK_801099DC(work->treadSound, 0xDB, 0x10)
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, 0, 0);
        hit = ((s32 (*)(void *))Obj_map_collide)(actor);
        if (!(hit & 0x3000)) {
            actor->pos.y = ((s32 (*)(void *))Obj_ground_height_get)(actor);
            actor->fixed.y = actor->pos.y << 16;
        }
        if (hit & 0xF00) {
            actor->routine = 4;
            work->stun = 0x3C;
            return;
        }
        ((void (*)(void *))Actor33_attack_pick)(actor);
    } else if (mode == 2) {
        actor->angle = (actor->angle + (s8)actor->lean) & 0xFFF;
        aim = AIM_801099DC(actor->angle + work->head, 0xC);
        if (aim != 0) {
            TICK_801099DC(work->headSound, 0xDC, 8)
        } else {
            work->headSound = 0;
        }
        HEAD_801099DC(aim * (s8)actor->lean > 0)
        work->head = (work->head + aim) & 0xFFF;
        actor->speed = 0xA0;
        TICK_801099DC(work->treadSound, 0xDB, 0x18)
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, 0, 0);
        ((void (*)(void *))Actor33_attack_pick)(actor);
    }
}
#undef AIM_801099DC
#undef SOUND_801099DC
#undef TICK_801099DC
#undef HEAD_801099DC

void Actor33_act_attack(void *);

/* Action 2: for the frames counted at 0x32E, turns body and head toward the player and drives
 * forward; goes to action 1 when the player is in sight. When the count is 0, goes back to
 * action 0. */
void Actor33_act_chase(ACTOR33_WORK *actor) {
    s32 headTurn;
    s32 heading;

    if (actor->state.action_timer != 0) {
        if ((actor->state.slide_timer & 0x18) == 0x18) {
            Sound_call2(0xDB, &actor->x);
        }
        heading = ((u16)actor->heading + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->x, Player_pos, (u16)actor->heading & 0xFFF, 0xC)) & 0xFFF;
        actor->heading = heading;
        headTurn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->x, Player_pos, (heading + actor->state.turret_yaw) & 0xFFF, 0xC);
        actor->speed_x = 0xA0;
        actor->state.turret_yaw = (s16) (((u16) actor->state.turret_yaw + headTurn) & 0xFFF);
        Obj_move_by_heading(actor, 0xA0, 0, 0);
        actor->state.action_timer = (s16) ((u16) actor->state.action_timer - 1);
        if (actor->state.body_flags & 0x10) {
            actor->act = 1;
            Actor33_act_attack(actor);
        }
    } else {
        actor->act = 0;
        actor->state.tread_sound_wait = 0;
        Actor33_act_wait(actor);
    }
}

extern s16 Player_aim_point_y;
extern s16 Player_aim_point_z;
void Vec_move_by_heading(void *, void *, s32, s32, s32, s32);
s32 Obj_bearing_flags_heading(void *, void *, void *, void *, s32);
void Obj_aim_velocity(void *, void *, s32);
u8 *Shot_alloc(void);
void Sound_call2(s32, s16 *);
EFFECT_REQ *Effect_alloc(void);

/* Action 3: the head's shot. On the animation change it fires a shot of kind 1 that starts 192
 * units ahead of the muzzle and flies straight along the head's heading, slightly down, with a flash
 * effect; the player's aim point only serves as scratch space for the target. While the cooldown at
 * record 0x53 runs, a lost view of the player returns to the saved action and step. Once the
 * animation has ended it returns there too: the branch that would fire again needs record 0x52 to be
 * 0, and the only code that sets it writes 3. */
void Actor33_act_shoot(OBJ_WORK *arg) {
    OBJ_WORK *actor = arg;
    u8 *body = (u8 *)actor + 0x2E8;
    u8 *player = (u8 *)&Player_work;
    SHOT_WORK *shot;
    EFFECT_WORK *flash;
    u8 *aim;

    body[0x48] = 0;
    if (actor->prev_anim_no != actor->anim_no) {
        if (body[0x53] == 0) {
            Obj_anim_set_pose(actor, actor->anim_no, 0);
            actor->prev_anim_no = actor->anim_no;
            shot = Shot_alloc();
            if (shot != NULL) {
                Sound_call2(0xDD, (s16 *)(&actor->x));
                shot->flags = 3;
                shot->kind = 1;
                shot->x4 = 0;
                shot->xF = 3;
                shot->x = ((ACTOR33_WORK *)actor)->muzzle_x;
                shot->y = ((ACTOR33_WORK *)actor)->muzzle_y - 0x41;
                shot->z = ((ACTOR33_WORK *)actor)->muzzle_z;
                shot->x_fixed = shot->x << 16;
                shot->y_fixed = shot->y << 16;
                shot->z_fixed = shot->z << 16;
                Vec_move_by_heading(&shot->x, &shot->x_fixed, (actor->heading + ((ACTOR33_STATE *)body)->turret_yaw) & 0xFFF, 0xC00, 0, 0);
                *(ActorVector *)&((PLAYER_WORK *)player)->aim_x = *(ActorVector *)&shot->x;
                aim = (u8 *)&((PLAYER_WORK *)player)->aim_x;
                *(s32 *)&((ACTOR33_STATE *)body)->aim_fixed[0] = ((PLAYER_WORK *)player)->aim_x << 16;
                /* 0x34 of the state is aim_fixed[1]. Read by offset: a struct member here changes the code. */
                *(s32 *)(body + 0x34) = Player_aim_point_y << 16;
                ((ACTOR33_STATE *)body)->aim_fixed[2] = Player_aim_point_z << 16;
                Vec_move_by_heading(aim, body + 0x30, (actor->heading + ((ACTOR33_STATE *)body)->turret_yaw) & 0xFFF, 0x2000, 0, 0);
                Player_aim_point_y += 0x50;
                Obj_aim_velocity(shot, aim, 0x30);
                flash = (u8 *)Effect_alloc();
                if (flash != NULL) {
                    flash->flags = 3;
                    flash->kind = 0xF;
                    flash->variant = 3;
                    flash->xC = 1;
                    flash->x = shot->x;
                    flash->y = shot->y;
                    flash->z = shot->z;
                }
            }
        } else {
            body[0x53]--;
            if (!(Obj_bearing_flags_heading(actor, player, body + 0x28, body + 0x30, actor->heading + ((ACTOR33_STATE *)body)->turret_yaw) & 2)) {
                actor->anim_no = 0;
                Obj_anim_set_pose(actor, 0, 0);
                actor->prev_anim_no = actor->anim_no;
                actor->act = body[0x4C];
                actor->step = body[0x4D];
                body[0x53] = 0x1E;
            }
        }
    } else if (actor->anim_end == -1) {
        if ((Obj_bearing_flags_heading(actor, player, body + 0x28, body + 0x30, actor->heading + ((ACTOR33_STATE *)body)->turret_yaw) & 2) && body[0x52] == 0) {
            actor->anim_no = 1;
            actor->prev_anim_no = 0;
            body[0x4E] |= 4;
            body[0x52]--;
        } else {
            actor->anim_no = 0;
            Obj_anim_set_pose(actor, 0, 0);
            actor->prev_anim_no = actor->anim_no;
            actor->act = body[0x4C];
            actor->step = body[0x4D];
            body[0x53] = 0x1E;
        }
    }
}

/* Action 4, after running into a wall: drives backward while the timer lasts, with
   the tread sound, keeping to the floor. Then returns to action 1. */
void Actor33_act_back_away(ACTOR33_WORK *actor) {
    s16 floorY;
    s8 soundTimer;
    ACTOR33_STATE *body = &actor->state;

    if (actor->state.action_timer != 0) {
        soundTimer = actor->state.tread_sound_wait;
        if (soundTimer == 0) {
            Sound_call2(0xDB, &actor->x);
            actor->state.tread_sound_wait = 0x30;
        } else {
            actor->state.tread_sound_wait = soundTimer - 1;
        }
        Vec_move_by_heading(&actor->x, &actor->x_fixed, actor->heading + 0x800, actor->speed_x, 0, 0);
        if (!(Obj_map_collide(actor) & 0x3000)) {
            floorY = Obj_ground_height_get(actor);
            actor->y = floorY;
            actor->y_fixed = (s32) (floorY << 0x10);
        }
        body->action_timer--;
        return;
    }
    actor->act = 1;
    actor->state.gun_flags = 0;
    actor->state.cannon_cooldown = 0;
}

/* Action 5, the reaction to heavy damage. Steps 0 and 1 slide it backward or forward
   for the frames counted at body 0x4B, losing speed; step 2 waits for its animation
   to end. Each then goes back to action 1. The actor is put on the floor unless the
   map test reports an up or down push. */
void Actor33_act_hurt(ACTOR33_WORK *actor) {
    ACTOR33_STATE *body = &actor->state;
    s32 y;

    body->tread_sound_wait = 0;
    switch (actor->step) {
    case 0:
        if (body->slide_timer != 0) {
            body->slide_timer--;
            Vec_move_by_heading(&actor->x, &actor->x_fixed, actor->heading + 0x800, actor->speed_x, 0, 0);
            actor->speed_x -= 0xA;
        } else {
            actor->act = 1;
            body->gun_flags = 0;
            body->cannon_cooldown = 0;
            body->body_flags &= ~4;
        }
        break;
    case 1:
        if (body->slide_timer != 0) {
            body->slide_timer--;
            Vec_move_by_heading(&actor->x, &actor->x_fixed, actor->heading, actor->speed_x, 0, 0);
            actor->speed_x -= 0xA;
        } else {
            actor->act = 1;
            body->gun_flags = 0;
            body->cannon_cooldown = 0;
            body->body_flags &= ~4;
        }
        break;
    case 2:
        if (actor->last_anim != actor->anim_no) {
            Obj_anim_set_pose(actor, actor->anim_no, 0);
            actor->last_anim = actor->anim_no;
        } else if (actor->anim_end == -1) {
            actor->act = 1;
            body->gun_flags = 0;
            body->cannon_cooldown = 0;
            body->body_flags &= ~4;
            actor->anim_no = 0;
            Obj_anim_set_pose(actor, 0, 0);
            actor->last_anim = actor->anim_no;
        }
        break;
    }
    if (!(Obj_map_collide(actor) & 0x3000)) {
        y = Obj_ground_height_get(actor);
        actor->y = y;
        actor->y_fixed = y << 16;
    }
}

#include "stage_w5_pos_8010a5b0.h"
void Obj_drops_spawn(u8 *, u8 *, u8 *);
void Obj_riders_release(u8 *);

/* Action 6, death: leaves a blast at its centre and throws out its pickups. Then it
   turns its own record into actor kind 0, variant 1, routine 1, placed at the point
   at 0x190 and moved back and up from there. */
void Actor33_act_die(ACTOR33_WORK *actor) {
    EFFECT80_WORK *effect = Effect_alloc();

    if (effect != NULL) {
        effect->flags = 5;
        effect->kind = 0x80;
        effect->variant = 0x40;
        *(Pos_8010A5B0 *)&effect->pos_x = *(Pos_8010A5B0 *)&actor->muzzle_x;
        Obj_drops_spawn(actor, &actor->body_x, effect);
    }
    Obj_riders_release(actor);
    actor->flags = 1;
    actor->kind = 0;
    actor->variant = 1;
    actor->x4 = 1;
    *(s32 *)&actor->mode = 0;
    *(s32 *)&actor->xC = 0;
    *(Pos_8010A5B0 *)&actor->x = *(Pos_8010A5B0 *)&actor->wreck_x;
    actor->x_fixed = actor->muzzle_x << 16;
    actor->y_fixed = actor->muzzle_y << 16;
    actor->z_fixed = actor->muzzle_z << 16;
    Obj_move_by_heading(actor, (s32)-0x300, (s32)-0x400, (s32)0);
    *(Pos_8010A5B0 *)&actor->pitch = *(Pos_8010A5B0 *)&actor->pitch;
}

s32 Obj_aim_bearing_flags(void *, void *, void *, void *);
s32 Actor33_gun_run(ACTOR33_WORK *);
extern ActorVector Player_aim_point;

/* Attack choice of actor kind 0x33, called from action 1. If the player is near and in the head's
 * view cone and the cooldown is over, saves the action and step and goes to action 3 (the shot).
 * Unless it is in action 3: starts a burst when the player is in the body's cone, then runs the
 * burst routine. */
void Actor33_attack_pick(ACTOR33_WORK *actor) {
    u8 action;
    u8 gunFlags;
    ACTOR33_STATE *work;
    u8 *player;

    Player_aim_point = *(ActorVector *)&Player_pos;
    *(ActorVector *)&actor->aim_origin_x = *(ActorVector *)&actor->muzzle_x;
    work = (u8 *)actor + 0x2E8;
    player = (u8 *)&Player_work;
    if (((u32) actor->player_dist <= 0x7FFFFFU) && (actor->enable & 0x80)) {
        if (Obj_bearing_flags_heading(actor, player, &actor->state.view_shifts[0], &actor->state.aim_fixed[0], actor->heading + actor->state.turret_yaw) & 2) {
            if (actor->state.cannon_cooldown == 0) {
                action = actor->act;
                actor->act = 3U;
                actor->state.saved_action = action;
                actor->state.saved_step = (u8) actor->step;
                actor->state.gun_flags = (u8) (actor->state.gun_flags | 4);
            } else {
                goto block_6;
            }
        } else if (actor->state.cannon_cooldown != 0) {
block_6:
            work->cannon_cooldown--;
        }
    }
    if (actor->act != 3) {
        *(ActorVector *)&actor->aim_origin_x = *(ActorVector *)&actor->body_x;
        if (Obj_aim_bearing_flags(actor, player, &work->view_shifts[0], &work->aim_fixed[0]) & 2) {
            gunFlags = work->gun_flags;
            if (!(gunFlags & 0xA)) {
                work->gun_flags = (u8) (gunFlags | 2);
                work->burst_delay = 0x14;
                work->gun_bursts = 3;
                work->shot_delay = 0;
            }
        }
    }
    if (actor->act == 3) {
        actor->anim_no = 1;
        work->cannon_repeat = 3;
        work->cannon_cooldown = 0U;
        work->gun_flags = (u8) (work->gun_flags & 0xF5);
        Actor33_act_shoot(actor);
    } else {
        Actor33_gun_run(actor);
    }
}

/* The gun burst. While bit 1 or 3 of the gun flags at body 0x4E is set it waits out
   two counters, then spawns a pair of shots, one to each side, and counts down the
   bursts at body 0x4F. When the player is near, the pair starts lower and closer
   together and shot field 0x66 is 0 instead of 0x80. */
s32 Actor33_gun_run(ACTOR33_WORK *arg) {
    ACTOR33_WORK *actor = arg;
    ACTOR33_STATE *body = &actor->state;
    SHOT2E_WORK *shot;
    s8 side;

    if (actor->player_dist <= 0x1FFFFF) {
        body->player_near = 1;
    } else {
        body->player_near = 0;
    }
    if (body->gun_flags & 0xA) {
        if ((u8)body->burst_delay == 0) {
            body->gun_flags |= 8;
            if ((u8)body->shot_delay == 0) {
                body->shot_delay = 5;
                if ((u8)body->gun_bursts != 0) {
                    side = 1;
                    do {
                        shot = Shot_alloc();
                        if (shot != NULL) {
                            Sound_call2(0xEB, &actor->x);
                            shot->flags = 1;
                            shot->kind = 0x2E;
                            shot->variant = 0x42;
                            shot->aim_heading = actor->heading;
                            shot->x = actor->muzzle_x;
                            shot->z = actor->muzzle_z;
                            shot->x_fixed = shot->x << 16;
                            shot->z_fixed = shot->z << 16;
                            if (body->player_near == 0) {
                                s32 y = (u16)actor->muzzle_y + 0x22;

                                shot->aim_pitch = 0x80;
                                shot->y = y;
                                shot->y_fixed = y << 16;
                                if (side != 0) {
                                    Vec_move_by_heading(&shot->x, &shot->x_fixed, (u16)actor->heading & 0xFFF, 0x800, 0, 0x8F0);
                                } else {
                                    Vec_move_by_heading(&shot->x, &shot->x_fixed, (u16)actor->heading & 0xFFF, 0x800, 0, -0x8F0 & 0xFFFFF);
                                }
                            } else {
                                s32 y = (u16)actor->muzzle_y + 0x78;

                                shot->aim_pitch = 0;
                                shot->y = y;
                                shot->y_fixed = y << 16;
                                if (side != 0) {
                                    Vec_move_by_heading(&shot->x, &shot->x_fixed, (u16)actor->heading & 0xFFF, 0x800, 0, 0x280);
                                } else {
                                    Vec_move_by_heading(&shot->x, &shot->x_fixed, (u16)actor->heading & 0xFFF, 0x800, 0, -0x280 & 0xFFFFF);
                                }
                            }
                        }
                    } while (--side >= 0);
                    body->gun_bursts--;
                } else {
                    body->gun_flags &= 0xF5;
                }
            } else {
                body->shot_delay--;
            }
        } else {
            body->burst_delay--;
        }
    }
}

extern void (*Actor3B_mode_tbl[])(u8 *);
void Mem_copy_words(void *, void *, s32);
void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

/* Entry of the second turret actor. Saves last frame's position and turret angles,
   runs the routine for its mode, builds the model and draws the shadow. While flag 8
   at 0x36A is set it plays a sound as the turret turns, adds its hit sphere and
   clears the hit word. */
void Actor3B_main(ACTOR3B_WORK *actor) {
    ACTOR3B_STATE *body = &actor->state.sphere_pos[0];
    s16 *pos = (s16 *)(&actor->x);

    *(ActorVector *)&actor->prev_x = *(ActorVector *)&actor->x;
    *(ActorFixed *)&actor->prev_x_fixed = *(ActorFixed *)&actor->x_fixed;
    *(ActorVector *)&actor->prev_pitch = *(ActorVector *)&actor->state.turret_pitch;
    actor->color = 0x4210;
    Actor3B_mode_tbl[actor->mode](actor);
    Mem_copy_words((u8 *)actor + 0x310, (void *)0x1F800120, 8);
    Obj_model_build_yaw(actor);
    if (actor->flags & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x50, 0x200, 0);
    }
    if (actor->state.body_flags & 8) {
        if (*(s32 *)&actor->prev_pitch != *(s32 *)&actor->state.turret_pitch) {
            if (actor->state.sound_timer == 0) {
                Sound_call2(0x147, pos);
                actor->state.sound_timer = 0xA;
            } else {
                (actor->state.sound_timer)--;
            }
        } else {
            actor->state.sound_timer = 0;
        }
        *(ActorVector *)&body->sphere_pos[0] = *(ActorVector *)&actor->body_point_x;
        Hit_sphere_add(body, 0xA0, 0, 0x8000, actor->id, (s32 *)(&body->hit_word),
                      body->contact_attack | 0x04080000, 0, 0);
    }
    body->hit_word = 0;
}

/* Mode 0 of the second turret actor: loads the model, clears the turret angles and
   work at 0x308, takes its contact attack and life from the parameter table and sets
   up its sight probe. */
void Actor3B_init(ACTOR3B_WORK *actor) {
    u8 value;
    s32 link;
    u16 size;

    actor->pitch = 0;
    actor->roll = 0;
    actor->flags |= 2;
    Obj_model_set(actor, 0);
    *(s32 *)&actor->state.gun_pitch = 0;
    size = (u16)actor->state.gun_pitch;
    link = (s32)actor->player_dist;
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x200;
    actor->state.body_flags = 8;
    actor->state.shot_speed = 0x28;
    actor->state.view_shifts[0] = 2;
    actor->state.view_shifts[1] = 9;
    actor->state.view_shifts[2] = 4;
    actor->state.unk_310 = 0;
    actor->state.unk_314 = 0;
    actor->state.unk_318 = 0;
    actor->state.unk_31C = 0;
    *(s32 *)&actor->state.turret_pitch = 0;
    *(s32 *)&actor->state.turret_roll = 0;
    actor->state.unk_32C = 0;
    actor->state.hit_word = 0;
    actor->state.unk_334 = 0;
    actor->state.cooldown_timer = 0;
    actor->state.notice_timer = 0;
    actor->state.sound_timer = 0;
    actor->state.gun_pitch_wanted = size;
    ((s32 *)actor)[0x348 / 4] = link;
    actor->state.contact_attack = Actor_param_tbl[actor->kind][0xA];
    Sight_probe_init(&actor->state.sight_probe[0], 0xC, -0x60);
    value = Actor_param_tbl[actor->kind][8];
    actor->mode = 1;
    actor->act = 0;
    actor->step = 0;
    actor->color = 0x4210;
    actor->body_box = 0;
    actor->life = value << 4;
    actor->life_max = value << 4;
    actor->life_before = value << 4;
}

s32 Sight_probe_check_heading(void *, void *, s32);
extern void (*Actor3B_act_tbl[])(u8 *);

/* Mode 1 of the second turret actor. Notes whether the player is in sight along the
   turret's heading, takes off any damage (low 24 bits of the hit word), starts action
   3 when life is gone, then runs the action. */
void Actor3B_play(ACTOR3B_WORK *actor) {
    ACTOR3B_STATE *body = &actor->state;
    s32 damage;

    if (Sight_probe_check_heading(&body->sight_probe[0], actor, actor->heading + body->turret_yaw) == 0) {
        body->body_flags &= ~0x10;
    } else {
        body->body_flags = (body->body_flags | 0x10) & ~4;
    }
    damage = body->hit_word & 0xFFFFFF;
    if (damage != 0) {
        actor->color = 0x7FFF;
        actor->life_before = actor->life;
        actor->life -= damage;
        body->body_flags |= 4;
        if (actor->life <= 0) {
            actor->act = 3;
            actor->step = 0;
            body->body_flags &= ~8;
        } else {
            Sound_call2(0xA0, &actor->x);
        }
    }
    Actor3B_act_tbl[actor->act](actor);
}

/* Mode 2: gives the actor's slot back. */
void Actor3B_free(void) {
    Actor_free();
}

void Actor3B_gun_pitch_move(ACTOR3B_WORK *);

/* Action 0 of actor kind 0x3B: waits. Remembers a sighting of the player for 0xB4 frames. When the
 * player is seen, is in range and in the view cone, goes to action 1 with three shots. While the
 * player is seen or has just hit it (flag 4), turns the head toward them and sets the gun pitch. */
void Actor3B_act_wait(ACTOR3B_WORK *actor) {
    s8 cooldown;
    u8 flags;
    u8 memory;
    ACTOR3B_STATE *work;
    PLAYER_WORK *player;

    work = &actor->state.sphere_pos[0];
    player = (u8 *)&Player_work;
    cooldown = actor->state.cooldown_timer;
    if (cooldown != 0) {
        actor->state.cooldown_timer = (s8) (cooldown - 1);
    }
    flags = actor->state.body_flags;
    if (!(flags & 0x10)) {
        memory = actor->state.notice_timer;
        if (memory == 0) {
            actor->state.body_flags = (u8) (flags & 0xEF);
        } else {
            actor->state.notice_timer = (u8) (memory - 1);
            actor->state.body_flags = (u8) (actor->state.body_flags | 0x10);
        }
    } else {
        actor->state.notice_timer = 0xB4U;
        if ((u32) ((s32)actor->player_dist + 0xFFFF7FFF) <= 0xA17FFEU) {
            Player_aim_point = *(ActorVector *)&Player_pos;
            *(ActorVector *)&actor->aim_from[0] = *(ActorVector *)&actor->body_point_x;
            if ((Obj_bearing_flags_heading(actor, player, &actor->state.view_shifts[0], &actor->state.aim_fixed[0], actor->heading + actor->state.turret_yaw) & 2) && (actor->state.cooldown_timer == 0)) {
                actor->act = 1;
                actor->state.shot_wait_timer = 0;
                actor->state.shots_left = 3;
            }
        }
    }
    if (work->body_flags & 0x14) {
        work->turret_yaw = (s16) (((u16) work->turret_yaw + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->x, &player->x, (actor->heading + work->turret_yaw) & 0xFFF, 0x10)) & 0xFFF);
        Actor3B_gun_pitch_move(actor);
    }
}

extern s16 Player_pos_y;
extern s16 Player_pos_z;
s32 SquareRoot0(s32);
void Obj_throw_at_gravity(void *, void *, s32, s32, s32);
s32 rcos(s32);
s32 rsin(s32);

/* Action 1: if shots are left, turns the head a little toward the player and throws a shot of kind
 * 1 under gravity, with a puff. The point aimed at is the player if in the view cone, else a
 * point straight ahead of the head at the player's distance. Then uses up one shot and goes to
 * action 2. */
void Actor3B_act_shoot(u8 *actor) {
    u8 *body = actor + 0x308;
    u8 *player = (u8 *)&Player_work;
    u8 *shot;
    u8 *flash;
    s32 cosine;
    s32 facing;

    if (((ACTOR3B_STATE *)body)->shots_left != 0) {
        facing = (((ACTOR3B_WORK *)actor)->heading + ((ACTOR3B_STATE *)body)->turret_yaw) & 0xFFF;
        ((ACTOR3B_STATE *)body)->turret_yaw = (*(u16 *)&((ACTOR3B_STATE *)body)->turret_yaw + Vec_turn_step(actor + 0x14, player + 0x14, facing, 0x10)) & 0xFFF;
        shot = Shot_alloc();
        if (shot != NULL) {
            Sound_call2(0x148, actor + 0x14);
            shot[0] = 3;
            shot[2] = 1;
            shot[4] = 0;
            shot[0xF] = 3;
            ((SHOT01_WORK *)shot)->x = ((ACTOR3B_WORK *)actor)->muzzle_x;
            ((SHOT01_WORK *)shot)->y = ((ACTOR3B_WORK *)actor)->muzzle_y;
            ((SHOT01_WORK *)shot)->z = ((ACTOR3B_WORK *)actor)->muzzle_z;
            ((SHOT01_WORK *)shot)->x_fixed = ((SHOT01_WORK *)shot)->x << 16;
            ((SHOT01_WORK *)shot)->y_fixed = ((SHOT01_WORK *)shot)->y << 16;
            ((SHOT01_WORK *)shot)->z_fixed = ((SHOT01_WORK *)shot)->z << 16;
            *(ActorVector *)&((PLAYER_WORK *)&Player_work)->aim_x = *(ActorVector *)&((PLAYER_WORK *)player)->x;
            *(ActorVector *)&((ACTOR3B_WORK *)actor)->aim_from[0] = *(ActorVector *)&((ACTOR3B_WORK *)actor)->body_point_x;
            if (Obj_bearing_flags_heading(actor, player, body + 0x44, body + 0x4C, ((ACTOR3B_WORK *)actor)->heading + ((ACTOR3B_STATE *)body)->turret_yaw) & 2) {
                Player_aim_point.x = ((PLAYER_WORK *)player)->x;
                Player_aim_point_y = Player_pos_y - 0x50;
                Player_aim_point_z = Player_pos_z;
            } else {
                ((ACTOR3B_WORK *)actor)->player_dist = SquareRoot0(((ACTOR3B_WORK *)actor)->player_dist);
                cosine = rcos(((ACTOR3B_WORK *)actor)->heading + 0x800 + ((ACTOR3B_STATE *)body)->turret_yaw);
                /* 0x14 is x and 0x80 is player_dist. Read by offset: a struct member here changes the code. */
                Player_aim_point.x = *(s16 *)(actor + 0x14) + ((rsin(((ACTOR3B_WORK *)actor)->heading + 0x800 + ((ACTOR3B_STATE *)body)->turret_yaw) * ((ACTOR3B_WORK *)actor)->player_dist) >> 12);
                Player_aim_point_y = Player_pos_y - 0x50;
                Player_aim_point_z = ((ACTOR3B_WORK *)actor)->z + ((cosine * *(u32 *)(actor + 0x80)) >> 12);
            }
            Obj_throw_at_gravity(shot, player, ((ACTOR3B_STATE *)body)->shot_speed, 0, 0xAC);
            Actor3B_gun_pitch_move(actor);
            flash = (u8 *)Effect_alloc();
            if (flash != NULL) {
                flash[0] = 3;
                flash[2] = 0x83;
                flash[3] = 0;
                ((EFFECT83_WORK *)flash)->pos_x = ((ACTOR3B_WORK *)actor)->muzzle_x;
                ((EFFECT83_WORK *)flash)->pos_y = ((ACTOR3B_WORK *)actor)->muzzle_y;
                ((EFFECT83_WORK *)flash)->pos_z = ((ACTOR3B_WORK *)actor)->muzzle_z;
            }
        }
        body[0x66] = 0x46;
        body[0x65]--;
        actor[0x9] = 2;
    }
}

/* Action 2: the wait after a shot; keeps turning the head for a while. Then goes back to action 1
 * if shots are left, else reloads three, sets a cooldown and goes to action 0. */
void Actor3B_act_shoot_wait(ACTOR3B_WORK *actor) {
    u8 wait;
    ACTOR3B_STATE *work;
    s32 heading;
    PLAYER_WORK *player;

    work = &actor->state.sphere_pos[0];
    player = (u8 *)&Player_work;
    if ((actor->state.body_flags & 0x14) && ((u8) actor->state.shot_wait_timer < 0x3CU)) {
        heading = actor->heading + actor->state.turret_yaw;
        actor->state.turret_yaw = (s16) (((u16) actor->state.turret_yaw + Vec_turn_step(&actor->x, &player->x, heading & 0xFFF, 0x10)) & 0xFFF);
        Actor3B_gun_pitch_move(actor);
    }
    wait = work->shot_wait_timer;
    if (wait == 0) {
        if (work->shots_left != 0) {
            actor->act = 1;
            return;
        }
        work->shots_left = 3;
        work->cooldown_timer = 0x3C;
        actor->act = 0;
        return;
    }
    work->shot_wait_timer = (u8) (wait - 1);
}

/* Action 3 of the second turret actor, death: leaves a blast at its body point and
   throws out its pickups. Variant 0 then turns its own record into actor kind 0,
   variant 1, routine 1 at that point; other variants go to mode 2.
   The test of actor after the move does nothing. It keeps actor in use past the call,
   as the original must have, so that the lines before it read through the saved
   register. */
void Actor3B_act3(ACTOR3B_WORK *actor) {
    EFFECT80_WORK *blast = Effect_alloc();

    if (blast != NULL) {
        blast->flags = 5;
        blast->kind = 0x80;
        blast->variant = 0x40;
        *(ActorVector *)&blast->pos_x = *(ActorVector *)&actor->body_point_x;
        Obj_drops_spawn(actor, (u8 *)actor + 0x180, blast);
    }
    if (actor->variant == 0) {
        actor->flags = 1;
        actor->kind = 0;
        actor->variant = 1;
        actor->x4 = 1;
        *(s32 *)&actor->mode = 0;
        *(s32 *)&actor->xC = 0;
        *(ActorVector *)&actor->x = *(ActorVector *)&actor->body_point_x;
        actor->x_fixed = actor->body_point_x << 16;
        actor->y_fixed = actor->body_point_y << 16;
        actor->z_fixed = actor->body_point_z << 16;
        Obj_move_by_heading(actor, -0x300, -0x400, 0);
        if (actor != NULL) {
            blast = NULL;
        }
    } else {
        actor->mode = 2;
    }
}

s32 Vec_throw_pitch(void *, void *, s32, s32, s32);
void Actor3B_gun_pitch_wrap_move(void *arg, s16 wanted, s16 current);
void Actor3B_gun_pitch_direct_move(void *, s32, s32);

/* Aims the gun's pitch at the player. A new launch pitch is worked out only when the
   distance to the player has changed; otherwise the pitch keeps stepping toward the
   stored one. A change that crosses the 0 angle is stepped through 0. */
void Actor3B_gun_pitch_move(ACTOR3B_WORK *arg) {
    ACTOR3B_WORK *actor = arg;
    ACTOR3B_STATE *body = &actor->state;
    PLAYER_WORK *player = (u8 *)&Player_work;
    s16 from;
    s16 to;

    if (actor->state.aim_distance == (s32)actor->player_dist) {
        if (actor->state.gun_pitch_wanted != actor->state.gun_pitch) {
            to = actor->state.gun_pitch & 0xFFF;
            from = actor->state.gun_pitch_wanted & 0xFFF;
            if (from >= 0 && from < 0x800) {
                if (to >= 0x800 && to < 0xFFF) {
                    Actor3B_gun_pitch_wrap_move(actor, from, to);
                } else {
                    Actor3B_gun_pitch_direct_move(actor, from, to);
                }
            }
            if (from >= 0x800 && from < 0xFFF) {
                if (to >= 0 && to < 0x800) {
                    Actor3B_gun_pitch_wrap_move(actor, from, to);
                } else {
                    Actor3B_gun_pitch_direct_move(actor, from, to);
                }
            }
        }
    } else {
        from = actor->state.gun_pitch & 0xFFF;
        *(ActorVector *)&player->aim_x = *(ActorVector *)&Player_pos;
        to = actor->state.gun_pitch = actor->state.gun_pitch_wanted = Vec_throw_pitch(&actor->muzzle_x, &player->aim_x, actor->state.shot_speed, 0, 0xAC) & 0xFFF;
        if (from >= 0 && from < 0x800) {
            if (to >= 0x800 && to < 0xFFF) {
                Actor3B_gun_pitch_wrap_limit(actor, from, to);
            } else {
                Actor3B_gun_pitch_direct_limit(actor, from, to);
            }
        }
        if (from >= 0x800 && from < 0xFFF) {
            if (to >= 0 && to < 0x800) {
                Actor3B_gun_pitch_wrap_limit(actor, from, to);
            } else {
                Actor3B_gun_pitch_direct_limit(actor, from, to);
            }
        }
    }
    body->aim_distance = (s32)actor->player_dist;
}

/* Steps the pitch toward the wanted one by 0x20 the way round through 0, or sets it
   when the two are within 0x20 as numbers. */
void Actor3B_gun_pitch_wrap_move(void *arg, s16 wanted, s16 current) {
    typedef struct { u8 pad0[0x328]; s16 angle; } Actor_8010B710;
    Actor_8010B710 *actor = arg;

    if (__builtin_abs(wanted - current) > 0x20) {
        if (current < wanted) {
            actor->angle = current - 0x20;
        } else {
            actor->angle = current + 0x20;
        }
    } else {
        actor->angle = wanted;
    }
}

/* Steps the pitch toward the wanted one by 0x20 without passing through 0, or sets it
   when the two are within 0x20. */
void Actor3B_gun_pitch_direct_move(arg, wanted, current)
    void *arg;
    s16 wanted;
    s16 current;
{
    typedef struct { u8 pad0[0x328]; s16 angle; } Actor_8010B768;
    Actor_8010B768 *actor = arg;

    if (__builtin_abs(wanted - current) > 0x20) {
        if (current < wanted) {
            actor->angle = current + 0x20;
        } else {
            actor->angle = current - 0x20;
        }
    } else {
        actor->angle = wanted;
    }
}

/* Gun pitch step when the old and new angles are in different halves of the circle: if they are
 * more than 0x20 apart, sets the pitch 0x20 from the old angle, the way round through 0. */
void Actor3B_gun_pitch_wrap_limit(ACTOR3B_WORK *actor, s16 old, s16 target) {
    s32 gap;

    gap = old - target;
    if (gap < 0) {
        gap = -gap;
    }
    if (gap >= 0x21) {
        actor->state.gun_pitch = (target < old) ? old + 0x20 : old - 0x20;
    }
}

/* Gun pitch step when the old and new angles are in the same half of the circle: if they are more
 * than 0x20 apart, sets the pitch 0x20 from the old angle toward the new one. */
void Actor3B_gun_pitch_direct_limit(ACTOR3B_WORK *actor, s16 old, s16 target) {
    s32 gap;

    gap = old - target;
    if (gap < 0) {
        gap = -gap;
    }
    if (gap >= 0x21) {
        actor->state.gun_pitch = (target < old) ? old - 0x20 : old + 0x20;
    }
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

/* Mode 2: gives the actor's slot back. */
void Actor4E_free(void) {
    Actor_free();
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
#undef actor

/* Picks the next wander: 1 to 127 frames (0x34C), vertical speed 8 to 23 (0x46, down) and turn rate
 * -8 to 7 (0x66). */
void Actor4E_wander_set(BOSS_WORK *actor) {
    actor->wobble = (rand() & 0x7F) | 1;
    actor->pitch = (rand() & 0xF) + 8;
    actor->targetPitch = (rand() & 0xF) - 8;
}

/* Save the pose (position, fixed point, rotation), then run the routine at offset 8. */
typedef struct { s16 x, y, z, pad; } PoseVec16;
typedef struct { s32 x, y, z, pad; } PoseVec32;
extern void (*Shot01_mode_tbl[])();

/* Saves the pose and runs the routine for byte 8 from a table. In some programs no call or table reaches this
   function. */
void Shot01_main(SHOT_WORK *actor) {
    *(PoseVec16 *)&actor->prev_x = *(PoseVec16 *)&actor->x;
    *(PoseVec32 *)&actor->prev_x_fixed = *(PoseVec32 *)&actor->x_fixed;
    *(PoseVec16 *)&actor->prev_pitch = *(PoseVec16 *)&actor->pitch;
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

extern void Map_break_hit(void *, s32);
void Shadow_queue_pos(void *, s32, s32, s32);
extern u8 Shot01_v_tbl[], Shot01_v2_tbl[];
/* Play of shot kind 0x01: animates, moves with its velocity and acceleration until its time runs
 * out or it reaches height 0, and adds its hit sphere. A struck hit word or the map sends it to
 * mode 2; unless flag 4 of byte 0xF is set, a breakable block it meets is damaged. */
void Shot01_play(SHOT01_WORK *shot) {
    s32 frame;
    s32 hit;

    shot->life_timer--;
    if (!(shot->options & 1)) {
        shot->spin = (shot->spin + 8) & 0x3F;
    } else {
        frame = (0xF0 - shot->life_timer) % 6;
        if (!(shot->options & 8)) {
            shot->sprite_u = Shot01_uv_tbl[frame * 2];
            shot->sprite_v = Shot01_v_tbl[frame * 2];
        } else {
            shot->sprite_u = Shot01_uv2_tbl[frame * 2];
            shot->sprite_v = Shot01_v2_tbl[frame * 2];
        }
        shot->sprite_color = 0x2C808080;
        Shadow_queue_pos(&shot->x, 0x30, 0x200, 0);
    }
    if ((shot->life_timer != 0) && (shot->y < 0)) {
        shot->speed_x += (u16)shot->accel_x;
        shot->speed_y += (u16)shot->accel_y;
        shot->speed_z += (u16)shot->accel_z;
        shot->x_fixed += shot->speed_x << 8;
        shot->y_fixed += shot->speed_y << 8;
        shot->z_fixed += shot->speed_z << 8;
        Vec_fixed_to_short(&shot->x_fixed, &shot->x);
        shot->sprite_x = (u16)shot->x;
        shot->sprite_y = (u16)shot->y;
        shot->sprite_z = (u16)shot->z;
    } else {
        shot->flags = 0;
        ((void (*)(void *)) Shot_free)(shot);
    }
    if (shot->hit_word & 0x02000000) {
        shot->hit_word = 0;
        shot->mode++;
    } else {
        Hit_sphere_add(&shot->x, (u16)shot->sprite_size, 0, 0xA000, shot->id,
                      (s32 *) (&shot->hit_word), shot->attack | 0x08000000, 0, 0x80);
        shot->hit_word = 0;
        hit = ((s32 (*)(void *)) Obj_map_hit_check)(shot);
        if (hit != 0) {
            shot->mode++;
        }
        if (!(shot->options & 4)) {
            ((void (*)(s32, s32)) Map_break_hit)(hit, 0x28);
        }
    }
}

EFFECT_REQ *Effect_alloc(void);
void Shot01_blast_set(WORK *work, EFFECT_REQ *spawned);
void Shot01_puff_set(WORK *work, EFFECT83_WORK *spawned);

/* Mode 2 of shot kind 0x01: leaves a blast (flag 1 of byte 0xF) or a puff, then frees the shot. */
void Shot01_free(SHOT01_WORK *shot) {
    EFFECT_REQ *effect = Effect_alloc();

    if (effect != 0) {
        if (shot->options & 1) {
            Shot01_blast_set((WORK *)shot, effect);
        } else {
            Shot01_puff_set((WORK *)shot, effect);
        }
    }
    shot->flags = 0;
    ((void (*)(void *))Shot_free)(shot);
}

/* Sets an allocated effect up as a blast (kind 0x80, variant 0x42) at the shot. */
void Shot01_blast_set(WORK *shot, EFFECT_REQ *effect) {
    effect->flags = 7;
    effect->kind = 0x80;
    effect->variant = 0x42;
    effect->pos = shot->pos;
}

/* Sets an allocated effect up as a puff (kind 0x83) at the shot's x and z and height -1. */
void Shot01_puff_set(WORK *shot, EFFECT83_WORK *effect) {
    effect->flags = 3;
    effect->kind = 0x83;
    effect->variant = 0;
    /* Field order (x1C then x1E) is load-bearing even though the target STORES
     * x1E first -- the scheduler does that swap; source order decides which
     * register the lhu gets. See LESSONS. */
    effect->pos_x = shot->pos.x;
    effect->pos_y = -1;
    effect->pos_z = shot->pos.z;
}

/* Shot kind 0x11: variant (byte 3) picks between the one that drives a path (0) and the one that
   stands still (1): placed so, or changed to it once the path is done. */
void Shot11_main(SHOT_WORK *shot) {
    Shot11_variant_tbl[shot->variant]();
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

extern u8 Game_exit_stage_no, Game_exit_area_no;

typedef struct {
    u8 pad0[9];
    u8 step;
} Actor_8011F988;

/* Mode 3 of the path driver, once no message is up: starts fade 0xA, asks for a change to stage 3
   area 1 and, when that has gone through and the fade is over, calls Pl_control_return on the player. */
void Shot11_path_leave(void *arg) {
#define actor ((Actor_8011F988 *)arg)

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

void Shot11_block_break_try(void *);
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

void Shot11_path_act_point(void *);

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

