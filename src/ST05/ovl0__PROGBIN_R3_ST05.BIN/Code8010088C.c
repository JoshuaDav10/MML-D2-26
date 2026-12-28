#include "common.h"
#include "rock_neo/actor_kinds.h"
#include "rock_neo/big_actor_kinds.h"
#include "rock_neo/effect_kinds.h"
#include "rock_neo/obj_work.h"
#include "rock_neo/part_kinds.h"
#include "rock_neo/player_work.h"
#include "rock_neo/scene_work.h"
#include "rock_neo/shot_kinds.h"
#include "rock_neo/small_obj_kinds.h"
#include "stage_actor_update.h"
#include "stage_talk_update.h"
#include "stage_flyer_update.h"
#include "stage_hop_actor.h"
#include "stage_spawn_actor.h"
#include "stage_npc.h"
#include "stage_npc_actor.h"
#include "stage_flying_actor.h"
#include "stage_anim_actor.h"
#include "stage_spinning_actor.h"
#include "stage_hazard.h"
#include "stage_thrown_object.h"
#include "stage_path_actor.h"
#include "stage_falling_part.h"
#include "stage_treasure_event.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"
#include "auto_draft.h"

/* The work of an area routine, as the routines here see it. */
typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  step;     /* 0x04 */
} EVE_WORK;

void Sce_actor_set_spawn(s8);

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*Scene07_step_tbl[])(u8 *);
extern void (*Actor00_r5_mode_tbl[])(u8 *);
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
extern void (*Actor05_r3_mode_tbl[])(u8 *);
extern void (*Actor24_r2_mode_tbl[])(u8 *);
extern void (*Actor28_r1_mode_tbl[])(u8 *);
extern void (*Shot04_mode_tbl[])(u8 *);
extern void (*Shot11_variant_tbl[])(u8 *);
extern void (*Shot1F_cone_act_tbl[])(u8 *);
extern void (*Shot1F_cone_mode_tbl[])(u8 *);
extern void (*Shot1F_follow_mode_tbl[])(u8 *);
extern void (*Shot22_break_tbl[])(u8 *);
extern void (*Eve_work00_mode_tbl[])(u8 *);
extern void (*Small_obj0B_mode_tbl[])(u8 *);
extern void (*Small_obj0E_mode_tbl[])(u8 *);
extern void (*Small_obj0F_mode_tbl[])(u8 *);
extern void (*Small_obj18_mode2_act_tbl[])(u8 *);
extern void (*Small_obj19_mode_tbl[])(u8 *);
extern void (*Small_obj19_act_tbl[])(u8 *);
extern void (*Small_obj1D_mode_tbl[])(u8 *);
extern void (*Small_obj23_mode_tbl[])(u8 *);
extern void (*Small_obj32_result_step_tbl[])(u8 *);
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

#include "stage_area_picture.h"
void Bg_init(s32);
void Obj_list_create(s32, s8);
void Area_look_load(void *, void *);
void Map_block_model_set(s32, s32);
void Area_map_set(s32);
void St05_exit_locks_set(void);
extern s8 Player_weapon_right_no;
extern s8 Player_weapon_mode;
extern s8 Game_area_no;
extern s8 Area_change_pos_from_list;
extern s32 Stage_area_bg_tbl[];
extern s32 Stage_obj_list_tbl[];
extern s32 Stage_area_exit_tbl[];
extern u8 Stage_area_light_tbl[][0x28];
extern u8 Stage_block_look_tbl[][8];
extern s32 Stage_area_block_look_index_tbl[];
extern u8 Stage_swap_block_pos_tbl[];
extern StageAreaPicture Map_area_grids[];
extern s8 Player_weapon_left_no;

/* Sets up the area being entered: background, map grid window in the scratchpad, exit table, object list, block
 * looks and map display. Areas 0 and 1 also set the player's weapons by story flags, and area 0 can swap two map
 * blocks. */
void Stage_area_enter(void) {
    s8 *current = &Game_area_no;
    s32 area;
    s32 handle;
    s32 mode;
    s32 index;
    PictureScratch *scratch = (PictureScratch *)0x1F800040;
    u8 width, height, u, v;
    s32 image;
    s32 address = 0x8015C000;
    u8 *entry;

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
    image = Map_area_grids[area].image;
    scratch->address = address;
    scratch->image = image;
    switch (area) {
    case 0:
        if (Sce_flag_test(0x208) != 0) {
            Player_weapon_right_no = 4;
            Player_weapon_left_no = 0;
            Player_weapon_mode = -1;
        } else if (Sce_flag_test(0x235) != 0) {
            Player_weapon_left_no = 1;
            Player_weapon_right_no = 0;
            Player_weapon_mode = -1;
        } else {
            Player_weapon_mode = 0;
        }
        if (Sce_flag_test(0x214) != 0 && Sce_flag_test(0x24A) == 0) {
            entry = Stage_swap_block_pos_tbl;
            Map_block_model_set(Map_cell_get(entry), 0xF0000);
            Map_block_model_set(Map_cell_get(entry + 8), 0xF0100);
        }
        break;
    case 1:
        if (Sce_flag_test(9) == 0) {
            Player_weapon_mode = 1;
        }
        break;
    }
    current = &Game_area_no;
    mode = Area_change_pos_from_list;
    index = *current;
    handle = Stage_obj_list_tbl[index];
    *(s32 *)0x1F800050 = Stage_area_exit_tbl[index];
    Obj_list_create(handle, mode);
    Area_look_load(Stage_block_look_tbl[Stage_area_block_look_index_tbl[*current]], Stage_area_light_tbl[*current]);
    Area_map_set(0);
    St05_exit_locks_set();
}

/* Cue routine of scene 5, only in the cue list used while story flag 0x641 is on: puts the slot 1 actor in
 * mode 5 (stands at a fixed spot) at the start, mode 9 (another animation) at frame 60 and mode 6 (turns
 * and moves off) at frame 90. */
void Scene05_cue_slot1_leave(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        ((OBJ_WORK *)scene->actors[1])->mode = 5;
        ((OBJ_WORK *)scene->actors[1])->act = 0;
    }
    if (scene->cue_time == 0x3C) {
        ((OBJ_WORK *)scene->actors[1])->mode = 9;
        ((OBJ_WORK *)scene->actors[1])->act = 0;
    }
    if (scene->cue_time == 0x5A) {
        ((OBJ_WORK *)scene->actors[1])->mode = 6;
        ((OBJ_WORK *)scene->actors[1])->act = 0;
    }
}

extern void *Scene05_player_ptr;
void Actor_free(void *actor);

/* Cue routine of scene 5. At the first frame frees the slot 1 actor (bit 0x20 of byte 0xA
 * remembers it) and places the player at a fixed spot and heading with animation 0x30;
 * at frame 15 gives the player animation 0x80 and starts message 7. */
void Scene05_cue_slot1_free(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        Actor_free((void *)scene->actors[1]);
        scene->xA |= 0x20;
        *(s32 *)((u8 *)Scene05_player_ptr + 0x428) = 0x072C0000;
        *(s32 *)((u8 *)Scene05_player_ptr + 0x42C) = 0xFFFF0000;
        *(s32 *)((u8 *)Scene05_player_ptr + 0x430) = 0x137B0000;
        *(s16 *)((u8 *)Scene05_player_ptr + 0x438) = 0x72C;
        *(s16 *)((u8 *)Scene05_player_ptr + 0x43A) = -1;
        *(s16 *)((u8 *)Scene05_player_ptr + 0x43C) = 0x137B;
        *(s16 *)((u8 *)Scene05_player_ptr + 0x442) = 0xC00;
        ((u8 *)Scene05_player_ptr)[0x448] = 0x30;
    }
    if (scene->cue_time == 0xF) {
        ((u8 *)Scene05_player_ptr)[0x448] = 0x80;
        MojiTaskExec2(0, 7);
    }
}

void Model_part_uv_copy(s32, s32, s32);
s32 Uv_cell_offset(s8, s32, s32, s32);
extern s8 Scene05_anim_start_eyes;
extern s8 Scene05_anim_start_mouth;
extern void *Scene05_player_ptr;

/* Cue routine of scene 5. At frame 30 turns the player to heading 0x800, flips the player's
 * visible bit and sets animation 0x30, and puts the slot 0 big actor in mode 2, which plays a list of
 * animations (byte 0xD is the entry, 9, and byte 0xE its frame count, 0xF). At frame 172 changes that
 * actor's eyes and mouth (model parts 0xF and 0x11). */
void Scene05_cue_slot0_anim_start(SCENE_WORK *scene) {
    if (scene->cue_time == 0x1E) {
        ((PLAYER_WORK *)Scene05_player_ptr)->saved_heading = 0x800;
        ((PLAYER_WORK *)Scene05_player_ptr)->flags = (u8) (((PLAYER_WORK *)Scene05_player_ptr)->flags ^ 2);
        ((PLAYER_WORK *)Scene05_player_ptr)->script_anim = 0x30;
        ((OBJ_WORK *)scene->actors[0])->mode = 2;
        ((OBJ_WORK *)scene->actors[0])->xD = 9;
        ((OBJ_WORK *)scene->actors[0])->xE = 0xF;
    }
    if (scene->cue_time == 0xAC) {
        Model_part_uv_copy((s32)((OBJ_WORK *)scene->actors[0])->model, 0x10000F, Uv_cell_offset(Scene05_anim_start_eyes, 0x33, 0x37, 5));
        Model_part_uv_copy((s32)((OBJ_WORK *)scene->actors[0])->model, 0x120011, Uv_cell_offset(Scene05_anim_start_mouth, 0x33, 0x37, 5));
    }
}

#include "stage_sink_piece.h"

void Sound_call2(s32, s16 *);

/* Cue routine of scene 5: at the first frame takes 0x40 off the s16 at 0x18 (z position) of the
 * slot 0 big actor and shows the player; plays sound 0x111 at it on frames its animation
 * marks with 1 (byte 0xA6). */
void Scene05_cue_slot0_shift(SCENE_WORK *scene) {
    OBJ_WORK *partner;

    if (scene->cue_time == 0) {
        ((SinkPiece *)scene->actors[0])->z -= 0x40;
        *(u8 *)Scene05_player_ptr |= 2;
    }
    partner = scene->actors[0];
    if ((s8)partner->anim_marks == 1) {
        Sound_call2(0x111, (s16 *)(&partner->x));
    }
}

extern s8 Scene05_face_pair_tbl;
extern s8 Scene05_mouth_pair_tbl;
extern s8 Scene05_talk_eyes;
extern s8 Scene05_talk_mouth;
extern s16 Scene05_mouth_tbl[];

/* Cue routine of scene 5 that works the slot 0 big actor's face (parts 0xF eyes and 0x11 mouth,
 * probably): flips the player's visible bit, shows three eye and mouth pairs at frames 3 to 5
 * and another at 15, starts message 9 at 30, runs the mouth list on frames 45 to 136
 * (-1 restarts it and 0 steps back by the next entry) and sets a last mouth at 137.
 * Byte 0xA of the scene is reused as the list position although its bits also say which actors are
 * freed (0x10, 0x20) and whether the scene can be skipped (1). A skip is taken only while the position
 * is odd; at some of those positions bit 0x10 is set, and then the end step does not free the big actor. */
void Scene05_cue_slot0_talk(SCENE_WORK *scene) {
    s32 time;

    if (scene->cue_time == 0) {
        *(u8 *)Scene05_player_ptr ^= 2;
        scene->xA = 0;
    }
    time = scene->cue_time;
    if (time >= 3 && time <= 5) {
        Model_part_uv_copy((s32)((OBJ_WORK *)scene->actors[0])->model, 0x10000F,
                      Uv_cell_offset(*(s8 *)((u8 *)&Scene05_face_pair_tbl + ((scene->cue_time - 1) << 1)), 0x33, 0x37, 5));
        Model_part_uv_copy((s32)((OBJ_WORK *)scene->actors[0])->model, 0x120011,
                      Uv_cell_offset(*(s8 *)((u8 *)&Scene05_mouth_pair_tbl + ((scene->cue_time - 1) << 1)), 0x33, 0x37, 5));
    }
    if (scene->cue_time == 0xF) {
        Model_part_uv_copy((s32)((OBJ_WORK *)scene->actors[0])->model, 0x10000F, Uv_cell_offset(Scene05_talk_eyes, 0x33, 0x37, 5));
        Model_part_uv_copy((s32)((OBJ_WORK *)scene->actors[0])->model, 0x120011, Uv_cell_offset(Scene05_talk_mouth, 0x33, 0x37, 5));
    }
    if (scene->cue_time == 0x1E) {
        MojiTaskExec2(0, 9);
    }
    if (scene->cue_time >= 0x2D && scene->cue_time <= 0x88) {
        if (Scene05_mouth_tbl[scene->xA] == -1) {
            scene->xA = 0;
        } else if (Scene05_mouth_tbl[scene->xA] == 0) {
            scene->xA -= *(u8 *)&Scene05_mouth_tbl[scene->xA + 1];
        }
        Model_part_uv_copy((s32)((OBJ_WORK *)scene->actors[0])->model, 0x120011,
                      ((s32 (*)(s32, s32, s32, s32))Uv_cell_offset)(Scene05_mouth_tbl[scene->xA], 0x33, 0x37, 5));
        scene->xA++;
    }
    if (scene->cue_time == 0x89) {
        Model_part_uv_copy((s32)((OBJ_WORK *)scene->actors[0])->model, 0x120011, Uv_cell_offset(Scene05_talk_mouth, 0x33, 0x37, 5));
    }
}

s32 Vec_heading(void *, void *);

/* Cue routine of scene 5: at the first frame shows the player, moves the slot 0 big actor 0x80
 * down x and copies its position to the 16.16 words; spins its heading for 10 frames, then
 * sets it to 0x708 and starts that actor's mode 3, a run. The player keeps facing it. */
void Scene05_cue_slot0_run(SCENE_WORK *scene) {
    OBJ_WORK *partner;

    if (scene->cue_time == 0) {
        *(u8 *)Scene05_player_ptr |= 2;
        ((u8 *)Scene05_player_ptr)[0x448] = 0x30;
        ((OBJ_WORK *)scene->actors[0])->x -= 0x80;
        partner = scene->actors[0];
        partner->x_fixed = partner->x << 16;
        partner = scene->actors[0];
        partner->y_fixed = partner->y << 16;
        partner = scene->actors[0];
        partner->z_fixed = partner->z << 16;
    }
    if (scene->cue_time < 0xA) {
        ((OBJ_WORK *)scene->actors[0])->heading += 0xB4;
    }
    if (scene->cue_time == 0xA) {
        ((OBJ_WORK *)scene->actors[0])->heading = 0x708;
        ((OBJ_WORK *)scene->actors[0])->mode = 3;
        scene->actors[0][0xD] = 0;
        scene->actors[0][0xF] = 0;
    }
    ((PLAYER_WORK *)Scene05_player_ptr)->saved_heading = Vec_heading((u8 *)Scene05_player_ptr + 0x14, scene->actors[0] + 0x14);
}

void Big_actor_free();
/* Cue routine of scene 5: at the first frame gives the player animation 0x81, starts message 5
 * and frees the slot 0 big actor if it is still live (bit 0x10 of byte 0xA remembers it). */
void Scene05_cue_slot0_free(SCENE_WORK *scene) {
    OBJ_WORK *partner;

    if (scene->cue_time == 0) {
        *((u8 *)Scene05_player_ptr + 0x448) = 0x81;
        MojiTaskExec2(0, 5);
        partner = scene->actors[0];

        if (partner->flags & 1) {
            Big_actor_free(partner);
            scene->xA |= 0x10;
        }
    }
}

/* Does nothing. */
void Scene05_cue_2_0(EVE_WORK *work) {
}

/* Cue routine of scene 5, only in the cue list used while story flag 0x641 is off: at the
 * first frame starts message 0xE and puts the slot 1 actor in mode 8 (byte 0xF cleared). */
void Scene05_cue_slot1_run_away(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        MojiTaskExec2(0, 0xE);
        ((OBJ_WORK *)scene->actors[1])->mode = 8;
        ((OBJ_WORK *)scene->actors[1])->xF = 0;
    }
}

void Model_part_uv_copy(s32, s32, s32);
s32 Uv_cell_offset(s8, s32, s32, s32);
extern s8 Scene05_face_pair_tbl;
extern s8 Scene05_mouth_pair_tbl;

/* Cue routine of scene 5: at the first frame sets the slot 0 big actor's first eyes and mouth,
 * starts message 8 and puts that actor in mode 4 (byte 0xF cleared). */
void Scene05_cue_slot0_message(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        Model_part_uv_copy((s32)((OBJ_WORK *)scene->actors[0])->model, 0x10000F, Uv_cell_offset(Scene05_face_pair_tbl, 0x33, 0x37, 5));
        Model_part_uv_copy((s32)((OBJ_WORK *)scene->actors[0])->model, 0x120011, Uv_cell_offset(Scene05_mouth_pair_tbl, 0x33, 0x37, 5));
        MojiTaskExec2(0, 8);
        ((OBJ_WORK *)scene->actors[0])->xF = 0;
        ((OBJ_WORK *)scene->actors[0])->mode = 4;
    }
}

extern void *Sce_camera_script;
s32 Sce_flag_test(s32);
s32 Sce_camera_start(s32, s32, s32);
extern u8 Scene05_camera_641_script[], Scene05_camera_script[], Scene05_cue_641_tbl[], Scene05_cue_tbl[];
extern s32 Scene05_big_actor, Scene05_actor2A;

/* Starts scene 5's cues: takes the camera, picks the camera script and the cue list by story
 * flag 0x641, fills slots 0 and 1 with the big actor and the actor that stored their own
 * addresses when they were set up, and sets byte 0xA to 1 (the scene can be skipped). */
void Scene05_cue_start(SCENE_WORK *scene) {
    s32 unused[2];

    Sce_camera_start(0, 0, 0);
    if (Sce_flag_test(0x641) != 0) {
        Sce_camera_script = (void *)Scene05_camera_641_script;
        scene->cue = Scene05_cue_641_tbl;
    } else {
        Sce_camera_script = (void *)Scene05_camera_script;
        scene->cue = Scene05_cue_tbl;
    }
    *(s32 *)&scene->actors[0] = Scene05_big_actor;
    scene->actors[1] = Scene05_actor2A;
    scene->xB = 0;
    scene->xA = 0;
    *(s32 *)((u8 *)&scene->timer) = 0;
    scene->xA = 1;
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
void Scene05_cue_run(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

typedef struct {
    u8 flags;
    u8 pad01[7];
    u8 routine;
    u8 step;
    u8 pad0A[0x12];
    s32 x;
    s32 y;
    s32 z;
    u8 pad28[0x2E];
    s16 angle;
    u8 pad58[0x3D0];
    s32 nextX;
    s32 nextY;
    s32 nextZ;
    u8 pad434[0xE];
    s16 nextAngle;
    u8 pad444[4];
    u8 pose;
} Player_80101420;

/* Scene 5 (Sce_event_tbl entry 0x05). Waits until the player can be interrupted and takes
 * control (mode 3), runs the cue list until shot 0xFF or a skip, waits for the message to close,
 * posts sound fade bit 0x10 and waits for it, plays sound 7, then puts the player and camera at fixed places, frees the two actors
 * if the cues did not, and ends the scene. Byte 4 is the step. */
void Scene05_main(void *arg0) {
    extern s8 Camera_mode;
    extern u8 Sound_fade_bits;
    extern s16 Sound_cd_volume;
    extern s32 Player_pos;
    extern s16 Player_pos_y;
    extern s16 Player_pos_z;
    extern s16 Player_heading;
    extern void Sound_call(s32, s32, s32);
    extern void Cd_xa_control(s32, s32, s32);
    extern void Sound_fade_request(s32);
    extern void Sce_camera_move();
    extern void Sce_cue_update();
    extern void Vec_fixed_to_short(void *, void *);
    extern void Pl_control_return(void *);
    extern s32 Pl_control_take_try();
    extern s32 Sce_skip_check();
    extern void Camera_view_from_set();
    extern s32 Moji_task_kill();
    extern void Scene05_cue_run();
    SCENE_WORK *scene = arg0;
    s32 target[4];

    Scene05_player_ptr = &Player_work;
    switch (scene->step) {
    case 0:
        Scene05_cue_start(scene);
        scene->step++;
        break;
    case 1:
        if (Pl_control_take_try(Scene05_player_ptr) != 0) {
            ((Player_80101420 *)Scene05_player_ptr)->routine = 3;
            ((Player_80101420 *)Scene05_player_ptr)->step = 0;
            ((Player_80101420 *)Scene05_player_ptr)->pose = 0x30;
            scene->step++;
        }
        break;
    case 2:
        if (scene->shot == 0xFF) {
            scene->step++;
        } else if (Sce_skip_check() != 0 && (scene->xA & 1)) {
            Moji_task_kill(0);
            Cd_xa_control(0, 1, 0);
            scene->step++;
        } else {
            Scene05_cue_run(scene);
            Sce_camera_move();
            Sce_cue_update();
        }
        break;
    case 3:
        if (!(*(s32 *)Moji_flag & 0x08000000)) {
            Sound_fade_request(0x10);
            scene->step++;
        }
        break;
    case 4:
        if (Sound_fade_bits == 0) {
            Sound_call(7, 0, 0);
            scene->step++;
        }
        break;
    case 5: {
        Player_80101420 *player = Scene05_player_ptr;

        Camera_mode = 1;
        player->nextX = 0x07380000;
        player->nextY = 0xFFFF0000;
        player->nextZ = 0x12E30000;
        player->nextAngle = 0x64;
        player->x = 0x07380000;
        player->y = 0xFFFF0000;
        player->z = 0x12E30000;
        player->angle = 0x64;
        Vec_fixed_to_short((u8 *)player + 0x428, (u8 *)player + 0x438);
        Vec_fixed_to_short((u8 *)Scene05_player_ptr + 0x1C, (u8 *)Scene05_player_ptr + 0x14);
        ((u8 *)&Player_work)[9]++;
        ((Player_80101420 *)Scene05_player_ptr)->flags |= 2;
        target[0] = *(s16 *)&Player_pos;
        target[1] = Player_pos_y - 0x96;
        target[2] = Player_pos_z;
        Camera_shot_end();
        Camera_view_from_set(target, 0x258, (Player_heading - 0x824) & 0xFFF, 0);
        scene->active = 0;
        if (!(scene->xA & 0x10)) {
            Big_actor_free((void *)scene->actors[0]);
        }
        if (!(scene->xA & 0x20)) {
            Actor_free((void *)scene->actors[1]);
        }
        Sound_cd_volume = 0x7F;
        Pl_control_return(&Player_work);
        break;
    }
    }
}

/* Does nothing. */
void Scene05_cue_last_none(EVE_WORK *work) {
}

void *Actor_alloc();
void *Big_actor_alloc();

/* Spawns, at two fixed places side by side, a big actor of kind 9 (routine 5) and an
 * actor of kind 0x2A. */
void St05_area0_actors_spawn(void) {
    OBJ_WORK *bigActor;
    OBJ_WORK *actor;

    bigActor = Big_actor_alloc();
    if (bigActor != NULL) {
        bigActor->flags = 1;
        bigActor->kind = 9;
        bigActor->x4 = 5;
        bigActor->x_fixed = 0x072C0000;
        bigActor->y_fixed = 0xFFFF0000;
        bigActor->variant = 0;
        bigActor->xC = 0;
        bigActor->xD = 0;
        bigActor->xE = 0;
        bigActor->xF = 0;
        bigActor->z_fixed = 0x145F0000;
        Vec_fixed_to_short(&bigActor->x_fixed, &bigActor->x);
    }
    actor = Actor_alloc();
    if (actor != NULL) {
        actor->flags = 1;
        actor->kind = 0x2A;
        actor->x_fixed = 0x07EC0000;
        actor->y_fixed = 0xFFFF0000;
        actor->x4 = 0;
        actor->variant = 0;
        actor->xC = 0;
        actor->xD = 0;
        actor->xE = 0;
        actor->xF = 0;
        actor->z_fixed = 0x145F0000;
        Vec_fixed_to_short(&actor->x_fixed, &actor->x);
    }
}

/* Scene 0x06, in two parts, each with its own cue list; scene[5] is 0 in the first and 1 in the second.
 * Between them it waits for the disc queue, starts an XA clip and frees the first part's big actor (slot 1).
 * A skip or the end of the second list goes to the closing step. Part two may darken and shake the view. */
void Scene06_main(void *arg) {
    extern s32 Cd_read_sync2();
    extern s8 Scene06_dim_on;
    extern s8 Scene06_shake_on;
    extern s32 Sce_camera_origin_y;
    extern s16 Scene06_shake_tbl[];
    extern void Sce_camera_move();
    extern void Sce_cue_update();
    extern void Scene06_part1_cue_start(SCENE_WORK *arg0);
    extern void Scene06_part2_cue_start(SCENE_WORK *actor);
    extern void Scene06_end(SCENE_WORK *actor);
    extern void Scene06_dim_draw(void);
    extern s32 Cd_xa_play();
    extern s32 Cd_reading_check();
    extern s32 Sce_skip_check();
    extern s32 Scene06_cue_run();
    SCENE_WORK *scene = arg;

    switch (scene->step) {
    case 0:
        if (Pl_control_take_try(&Player_work) != 0) {
            Scene06_part1_cue_start(scene);
            scene->step++;
        }
        break;
    case 1:
        if (scene->shot == 0xFF) {
            scene->step++;
            scene->substep++;
        } else {
            if (Sce_skip_check() != 0) {
                scene->step = 6;
                scene->substep = 0;
                *(s16 *)&scene->cue_step = 0;
            }
            Scene06_cue_run(scene);
            Sce_camera_move();
            Sce_cue_update();
        }
        break;
    case 2:
        if (Cd_read_sync2() == 0) {
            scene->step++;
        }
        break;
    case 3:
        Cd_xa_play(0x20000000);
        scene->step++;
        break;
    case 4:
        if (Cd_reading_check() == 0) {
            break;
        }
        Big_actor_free((void *)scene->actors[1]);
        Scene06_part2_cue_start(scene);
        scene->step++;
    case 5:
        if (scene->shot == 0xFF) {
            scene->step++;
        } else {
            if (Sce_skip_check() != 0) {
                scene->step = 6;
                *(s16 *)&scene->cue_step = 0;
            }
            Scene06_cue_run(scene);
            Sce_camera_move();
            if (*(u8 *)&Scene06_dim_on != 0) {
                Scene06_dim_draw();
            }
            switch (*(u8 *)&Scene06_shake_on) {
            case 0:
                Sce_camera_origin_y = 0;
                break;
            case 1:
                Sce_camera_origin_y = Scene06_shake_tbl[*(u16 *)0x1F800002 & 3] << 16;
                break;
            }
            Sce_cue_update();
        }
        break;
    case 6:
        Scene06_end(scene);
        break;
    }
}

s32 Sce_camera_start(s32, s32, s32);
s32 Sce_actor_spawn(void *);
extern u8 Camera_mix_weight;
extern u8 Camera_mix_bias;
extern void *Sce_camera_script;
extern s32 Scene06_part1_cue_start_spawn;
extern s32 Scene06_part1_camera_script;
extern s32 Scene06_part1_cue_tbl;
extern s8 Scene06_dim_on;
extern s8 Scene06_shake_on;

/* Sets up the first part of scene 0x06: camera script, one spawned big actor (slot 1) and the cue
 * list. The two camera bytes copied into the work are zeroed again at once, so the closing step cannot restore them. */
void Scene06_part1_cue_start(SCENE_WORK *scene) {
    scene->xB = (u8) Camera_mix_weight;
    scene->xA = (u8) Camera_mix_bias;
    Sce_camera_start(0, 0, 0);
    Sce_camera_script = &Scene06_part1_camera_script;
    Sce_actor_spawn(&Scene06_part1_cue_start_spawn);
    scene->cue = &Scene06_part1_cue_tbl;
    scene->xB = 0U;
    scene->xA = 0U;
    scene->timer = 0;
    Scene06_shake_on = 0;
    Scene06_dim_on = 0;
}

extern u8 Scene06_dim_tile[];
extern s8 Scene06_dim_tile_r;
extern s8 Scene06_dim_tile_g;
extern s8 Scene06_dim_tile_b;
extern s8 Scene06_dim_tile2_r;
extern s8 Scene06_dim_tile2_g;
extern s8 Scene06_dim_tile2_b;
extern u8 Scene06_part2_spawn_tbl[];
extern u8 Scene06_part2_camera_script[];
extern u8 Scene06_part2_cue_tbl[];
extern u8 Scene06_dim_tile_code;
extern u8 Scene06_dim_tile2_code;
extern s16 Scene06_dim_tile_x;
extern s16 Scene06_dim_tile_y;
extern s16 Scene06_dim_tile_w;
extern s16 Scene06_dim_tile_h;
extern s16 Scene06_dim_tile2_x;
extern s16 Scene06_dim_tile2_y;
extern s16 Scene06_dim_tile2_w;
extern s16 Scene06_dim_tile2_h;
void func_8007C7C0(u8 *);

/* Sets up the second part: camera script, six spawned objects (slot 0 and slots 2 to 6), two full-screen
 * semi-transparent tiles (one per screen buffer) used to darken the view, and the second cue list. */
void Scene06_part2_cue_start(SCENE_WORK *scene) {
    u8 *entries;
    u8 *tiles;

    scene->time = 0;
    Sce_camera_start(0, 0, 0);
    entries = Scene06_part2_spawn_tbl;
    Sce_camera_script = (void *)Scene06_part2_camera_script;
    Sce_actor_spawn((void *)entries);
    Sce_actor_spawn((void *)(entries + 0x28));
    Sce_actor_spawn((void *)(entries + 0x3C));
    Sce_actor_spawn((void *)(entries + 0x50));
    Sce_actor_spawn((void *)(entries + 0x64));
    Sce_actor_spawn((void *)(entries + 0x78));
    tiles = Scene06_dim_tile;
    func_8007C7C0(tiles);
    func_8007C7C0(tiles + 0x10);
    Scene06_dim_tile_r = Scene06_dim_tile2_r = 8;
    Scene06_dim_tile_g = Scene06_dim_tile2_g = 8;
    Scene06_dim_tile_b = Scene06_dim_tile2_b = 8;
    Scene06_dim_tile_w = Scene06_dim_tile2_w = 0x140;
    Scene06_dim_tile_h = Scene06_dim_tile2_h = 0xF0;
    Scene06_dim_tile_x = Scene06_dim_tile2_x = 0;
    Scene06_dim_tile_y = Scene06_dim_tile2_y = 0;
    Scene06_dim_tile_code |= 2;
    Scene06_dim_tile2_code |= 2;
    *(u8 * *)((u8 *)&scene->cue) = Scene06_part2_cue_tbl;
    scene->xB = 0;
    scene->xA = 0;
    *(s32 *)((u8 *)&scene->timer) = 0;
    scene->shot = 1;
    Scene06_shake_on = 0;
    Scene06_dim_on = 0;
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

/* Runs the routine of the scene's current cue, unless its shot byte is 0xFF (the end of the cue list). */
void Scene06_cue_run(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

extern u8 Sound_fade_bits;
extern s16 Screen_fade_state;
extern s8 Camera_mode;
extern s32 Obj_work_flag_change(s32, s32);
extern void Sound_call(s32, s32, s32);
extern s32 Screen_fade_start(s32);
extern void Cd_xa_control(s32, s32, s32);
extern void Sound_fade_request(s32);
extern void Sce_camera_move();
extern void Sce_cue_update();
extern void Camera_reset();
extern void Pl_control_return(void *);
extern void Hud_bar_color_alloc(u8 *actor, s32 a, s32 b, s32 c, s32 d);
extern void St05_area_change_seamless(s32);
extern s32 Cd_read_sync2();
extern u8 Scene06_end_camera_script[];

/* Closing steps of scene 0x06. Skipped in part one: fades out first. In part two: stops the XA sound.
 * Both ask for area 1, place the player, then spawn a big actor with a HUD panel (guess: its life gauge),
 * give control and the camera back and end the scene. A failed spawn is still written through. */
void Scene06_end(SCENE_WORK *scene) {
    PLAYER_WORK *player = (u8 *) &Player_work;
    OBJ_WORK *bigActor;

    switch (scene->cue_step) {
    case 0:
        if (scene->substep == 0) {
            if (scene->x7 == 0) {
                scene->x7 = 1;
                Screen_fade_start(0xA);
                Sound_fade_request(0x40);
            }
            if (Screen_fade_state != 0 || Sound_fade_bits != 0 || Cd_read_sync2() != 0) {
                break;
            }
            St05_area_change_seamless(1);
            Screen_fade_start(2);
        } else {
            St05_area_change_seamless(1);
            Cd_xa_control(0, 1, 0);
        }
        scene->cue_step++;
    case 1:
        Obj_work_flag_change(0x156, 0x80);
        Sce_camera_script = (void *) Scene06_end_camera_script;
        Sce_camera_move();
        Sce_cue_update();
        player->saved_x = 0x400;
        player->saved_y = -1;
        player->saved_z = 0x1BE0;
        player->saved_heading = 0x800;
        player->saved_pitch = 0;
        player->saved_roll = 0;
        player->flags |= 2;
        player->saved_x_fixed = player->saved_x << 16;
        player->saved_y_fixed = player->saved_y << 16;
        player->saved_z_fixed = player->saved_z << 16;
        player->control |= 0x10;
        player->act++;
        scene->cue_step++;
        break;
    case 2:
        bigActor = Big_actor_alloc();
        if (bigActor) {
            bigActor->flags = 1;
            *(s32 *)&bigActor->xC = 0;
            bigActor->xF = 1;
            bigActor->x = 0x400;
            bigActor->y = -1;
            bigActor->z = 0x2100;
            bigActor->kind = 0;
            bigActor->x4 = 0;
            bigActor->variant = 0;
            *(s32 *)&bigActor->mode = 0;
            *(s32 *)&bigActor->speed_x = 0;
            *(s32 *)&bigActor->speed_z = 0;
            bigActor->x_fixed = bigActor->x << 16;
            bigActor->y_fixed = bigActor->y << 16;
            bigActor->z_fixed = bigActor->z << 16;
        }
        bigActor->life_max = 0;
        bigActor->life = 0;
        Hud_bar_color_alloc(bigActor, 0, 0, 0x60, 0x2C203080);
        Pl_control_return(player);
        Camera_mode = 1;
        Camera_reset();
        Camera_mix_weight = scene->xB;
        Camera_mix_bias = scene->xA;
        scene->active = 0;
        Sound_call(6, 0, 0);
        break;
    }
}

/* Cue routine. On its first frame: player to mode 3 and not drawn, frees objects whose models are about to
 * be loaded over and starts reading packed file 0x55. */
void Scene06_cue_file_load(SCENE_WORK *scene) {
    extern s8 Player_mode;
    void Obj_free_below_load_area(u8 *);
    void Cd_read_comb(s32);
    u8 *player = (u8 *)&Player_work;

    if (scene->cue_time == 0) {
        *(s16 *)&Player_mode = 3;
        ((PLAYER_WORK *)player)->flags &= 0xFD;
        Obj_free_below_load_area(player);
        Cd_read_comb(0x55);
    }
}

extern s8 Scene06_dim_tile_r;
extern s8 Scene06_dim_tile_g;
extern s8 Scene06_dim_tile_b;
extern s8 Scene06_dim_tile2_r;
extern s8 Scene06_dim_tile2_g;
extern s8 Scene06_dim_tile2_b;

/* Cue routine. Turns the darkening tile on and sets the actors in slots 4 to 6 to step 0, in which they walk
 * forward; the slot 5 actor gets step 1 (it stands) at frame 0x64 and the other two at frame 0x6C. */
void Scene06_cue_trio_walk(SCENE_WORK *scene) {
    OBJ_WORK *actor5;
    OBJ_WORK *actor6;
    OBJ_WORK *actor4;

    actor4 = (void *)scene->actors[4];
    actor5 = (void *)scene->actors[5];
    actor6 = (void *)scene->actors[6];
    if (scene->cue_time == 0) {
        *(s16 *)&actor4->step = 0;
        *(s16 *)&actor5->step = 0;
        *(s16 *)&actor6->step = 0;
        Scene06_dim_on = 1;
        Scene06_dim_tile_r = 0x40;
        Scene06_dim_tile_g = 0x40;
        Scene06_dim_tile_b = 0x10;
        Scene06_dim_tile2_r = 0x48;
        Scene06_dim_tile2_g = 0x48;
        Scene06_dim_tile2_b = 0x12;
    }
    if (scene->cue_time == 0x64) {
        *(s16 *)&actor5->step = 1;
    }
    if (scene->cue_time == 0x6C) {
        *(s16 *)&actor4->step = 1;
        *(s16 *)&actor6->step = 1;
    }
}

void St05_area_change_seamless(s32);

/* Cue routine. Enters area 3 behind the scene, resets action and step of the slot 2 actor and turns the
 * darkening tile off. */
void Scene06_cue_area3_reset(SCENE_WORK *scene) {
    OBJ_WORK *actor2;

    actor2 = (void *)scene->actors[2];
    if (scene->cue_time == 0) {
        St05_area_change_seamless(3);
        actor2->act = 0;
        *(s16 *)&actor2->step = 0;
        Scene06_dim_on = 0;
    }
}

void St05_area_change_seamless(s32);

/* Cue routine. Enters area 1 behind the scene, sets the actors in slots 4 to 6 to step 2, in which they spin,
 * and turns the darkening tile on. */
void Scene06_cue_trio_spin(SCENE_WORK *scene) {
    OBJ_WORK *actor6;
    OBJ_WORK *actor4;
    OBJ_WORK *actor5;

    actor4 = (void *)scene->actors[4];
    actor5 = (void *)scene->actors[5];
    actor6 = (void *)scene->actors[6];
    if (scene->cue_time == 0) {
        St05_area_change_seamless(1);
        *(s16 *)&actor4->step = 2;
        *(s16 *)&actor5->step = 2;
        *(s16 *)&actor6->step = 2;
        Scene06_dim_on = 1;
        Scene06_dim_tile_r = 0x40;
        Scene06_dim_tile_g = 0x40;
        Scene06_dim_tile_b = 0x10;
        Scene06_dim_tile2_r = 0x48;
        Scene06_dim_tile2_g = 0x48;
        Scene06_dim_tile2_b = 0x12;
    }
}

void St05_area_change_seamless(s32);

/* Cue routine. Enters area 3 behind the scene, sets the actors in slots 4 to 6 to mode 2 (removal), sets the
 * slot 2 actor to step 1 and turns the darkening tile off. */
void Scene06_cue_trio_remove(SCENE_WORK *scene) {
    OBJ_WORK *actor4;
    OBJ_WORK *actor5;
    OBJ_WORK *actor6;
    OBJ_WORK *actor2;

    actor4 = (void *)scene->actors[4];
    actor5 = (void *)scene->actors[5];
    actor6 = (void *)scene->actors[6];
    actor2 = (void *)scene->actors[2];
    if (scene->cue_time == 0) {
        St05_area_change_seamless(3);
        actor4->mode = 2;
        actor5->mode = 2;
        actor6->mode = 2;
        *(s16 *)&actor2->step = 1;
        Scene06_dim_on = 0;
    }
}

/* Cue routine. Sets the slot 2 actor to action 0, step 2. */
void Scene06_cue_actor2_step2(SCENE_WORK *scene) {
    OBJ_WORK *actor2;

    actor2 = (void *)scene->actors[2];
    if (scene->cue_time == 0) {
        actor2->act = 0;
        *(s16 *)&actor2->step = 2;
    }
}

/* Cue routine. Sets the slot 2 actor to step 3. */
void Scene06_cue_actor2_step3(SCENE_WORK *scene) {
    OBJ_WORK *actor2 = scene->actors[2];

    if (scene->cue_time == 0) {
        *(s16 *)&actor2->step = 3;
    }
}

/* Cue routine. Sets the slot 2 actor to step 4. */
void Scene06_cue_actor2_step4(SCENE_WORK *scene) {
    OBJ_WORK *actor2 = scene->actors[2];

    if (scene->cue_time == 0) {
        *(s16 *)&actor2->step = 4;
    }
}

/* Cue routine. Hides the slot 2 actor, starts action 1 of the slot 0 actor and enters area 1 behind the
 * scene. */
void Scene06_cue_actor0_act1(SCENE_WORK *scene) {
    OBJ_WORK *actor2;
    OBJ_WORK *actor0;

    actor0 = (void *)scene->actors[0];
    actor2 = scene->actors[2];
    if (scene->cue_time == 0) {
        actor2->flags &= 0xFD;
        actor0->act = 1;
        *(s16 *)&actor0->step = 0;
        St05_area_change_seamless(1);
    }
}

/* Cue routine. At frame 0x19 sets the slot 0 actor to action 4. */
void Scene06_cue_actor0_act4(SCENE_WORK *scene) {
    u8 *actor0 = scene->actors[0];

    if (scene->cue_time == 0x19) {
        actor0[9] = 4;
    }
}

extern s8 Player_face_a;
extern s8 Player_face_b;
extern s32 Player_place_x_fixed;
extern s32 Player_place_y_fixed;
extern s32 Player_place_z_fixed;
extern s16 Player_place_x;
extern s16 Player_place_y;
extern s16 Player_place_z;
extern s16 Player_place_heading;
extern s8 Player_place_anim;
extern s16 Player_place_rot_x;
extern s16 Player_place_rot_z;

/* Cue routine. Places and shows the player and turns the darkening tile on, darker every frame up to frame
 * 0x19. The player's face frames are 0 up to frame 0x40 and 0xC after. */
void Scene06_cue_player_dim(SCENE_WORK *scene) {
    u8 *player = (u8 *)&Player_work;
    u8 *actor0 = scene->actors[0];

    if (scene->cue_time == 0) {
        actor0[9] = 0;
        Player_place_x = 0x400;
        Player_place_y = -1;
        Player_place_z = 0x1F00;
        Player_place_x_fixed = 0x04000000;
        Player_place_y_fixed = 0xFFFF0000;
        Player_place_z_fixed = 0x1F000000;
        Player_place_heading = 0xC00;
        *(u8 *)&Player_place_anim = 0x80;
        Player_place_rot_x = 0;
        Player_place_rot_z = 0;
        Scene06_dim_on = 1;
        Scene06_dim_tile_r = Scene06_dim_tile2_r = 8;
        Scene06_dim_tile_g = Scene06_dim_tile2_g = 8;
        Scene06_dim_tile_b = Scene06_dim_tile2_b = 8;
        ((PLAYER_WORK *)player)->flags |= 2;
    } else if (scene->cue_time < 0x1A) {
        Scene06_dim_tile_r = Scene06_dim_tile2_r += 3;
        Scene06_dim_tile_g = Scene06_dim_tile2_g += 3;
        Scene06_dim_tile_b = Scene06_dim_tile2_b += 3;
    }
    if (scene->cue_time < 0x41) {
        Player_face_a = 0;
        Player_face_b = 0;
    } else {
        Player_face_a = 0xC;
        Player_face_b = 0xC;
    }
}

/* Cue routine. First frame: tile off and slot 0 actor to action 5. Later frames keep the face at 0. */
void Scene06_cue_actor0_act5(SCENE_WORK *scene) {
    u8 *actor0 = scene->actors[0];

    if (scene->cue_time == 0) {
        Scene06_dim_on = 0;
        actor0[9] = 5;
    } else {
        Player_face_a = 0;
        Player_face_b = 0;
    }
}

extern s8 Player_airborne;
extern s16 Scene06_player_speed_y;

/* Cue routine. Sets the slot 0 actor to action 6 and waits until its height is -1. Then throws the player
 * up and backwards (animation 0x22, falling speed grows each frame) with 4 frames of camera shake. */
void Scene06_cue_player_launch(SCENE_WORK *scene) {
    PLAYER_WORK *player = (u8 *)&Player_work;
    OBJ_WORK *actor0 = scene->actors[0];
    s32 unused[1];

    if (scene->cue_time == 0) {
        actor0->act = 6;
        actor0->step = 0;
        Player_place_heading = 0x800;
        scene->x7 = 0;
    }
    if (scene->x7 == 0) {
        if (actor0->y == -1) {
            scene->x7 = 1;
            Scene06_player_speed_y = -0x160;
            Player_place_anim = 0x22;
            Player_airborne = 1;
            Scene06_shake_on = 1;
            scene->cue_step = 4;
        }
    } else {
        if (scene->cue_step != 0) {
            scene->cue_step--;
        } else {
            Scene06_shake_on = 0;
        }
        player->saved_y_fixed += Scene06_player_speed_y << 12;
        player->saved_y = player->saved_y_fixed >> 16;
        Scene06_player_speed_y += 0x30;
        player->saved_z -= 0x14;
    }
}

/* Cue routine. First frame: hides the player and clears scene[6..7]. At frame 0x46 sets the slot 0 actor
 * to action 7. */
void Scene06_cue_actor0_act7(SCENE_WORK *scene) {
    u8 *player = (u8 *)&Player_work;
    u8 *actor0 = scene->actors[0];

    if (scene->cue_time == 0) {
        Player_place_anim = 0;
        ((PLAYER_WORK *)player)->flags &= 0xFD;
        Player_place_z_fixed = Player_place_z << 16;
        *(s16 *)&scene->cue_step = 0;
    }
    if (scene->cue_time == 0x46) {
        actor0[9] = 7;
    }
}

#include "stage_scene_prop.h"

/* Cue routine. First frame: places the slot 2 big actor at a fixed point and sets its action to 1, sets
 * byte 0xF of it and of the slot 3 object and shows the player. */
void Scene06_cue_actor_place(SCENE_WORK *scene) {
    u8 *player = (u8 *)&Player_work;
    SceneProp *bigActor = (SceneProp *)scene->actors[2];
    s32 time = scene->cue_time;
    u8 *object3 = scene->actors[3];

    s32 x;
    if (time == 0) {
        bigActor->x = 0x400;
        bigActor->y = -0x400;
        bigActor->z = 0x2108;
        bigActor->unk8 = 0;
        bigActor->unkC = 0;
        ((u8 *)bigActor)[9] = 1;
        bigActor->unkF = 1;
        bigActor->unk44 = 0;
        bigActor->unk48 = 0;
        x = bigActor->x;
        x <<= 16;
        bigActor->fx = x;
        bigActor->fy = bigActor->y << 16;
        bigActor->fz = bigActor->z << 16;
        object3[0xF] = 1;
        ((PLAYER_WORK *)player)->flags |= 2;
    }
}

typedef struct {
    u8 pad00[9];
    u8 stage;
    u8 pad0A[6];
    s32 time;
    u8 pad14[0x18];
    u8 *partner;
} Scene_80102588;

/* Cue routine used by parts 1 to 8 of one shot: sets the player's two face frames. In parts 2 and 7 the second
 * one cycles for a while, with animation 0x81 in part 2 and 0x82 in part 7; part 4 holds 6 and 6; the other
 * parts keep the last pair for one frame and then hold 0 and 0. First frame of a part: byte 0xD of the slot 2
 * big actor on, byte 0xE up by one, which asks it for its next part. */
void Scene06_cue_player_face(void *work) {
    extern s16 Scene06_player_talk_tick;
    extern u8 Scene06_player_talking;
    extern s16 Scene06_player_eyes;
    extern s16 Scene06_player_mouth;
    Scene_80102588 *scene = work;
    u8 *actor2 = scene->partner;
    u8 *player = (u8 *)&Player_work;

    if (scene->time == 0) {
        actor2[0xD] = 1;
        actor2[0xE]++;
    } else if (scene->time == 1) {
        Scene06_player_talk_tick = 0;
        Scene06_player_talking = 0;
        Scene06_player_eyes = 0;
        Scene06_player_mouth = 0;
    }
    if (scene->stage == 2) {
        if (scene->time == 0) {
            ((PLAYER_WORK *)player)->script_anim = 0x81;
        }
        Scene06_player_eyes = 6;
        if (scene->time == 0xF || scene->time == 0x2D) {
            Scene06_player_talking = 1;
        } else if (scene->time == 0x19) {
            Scene06_player_talking = 0;
            Scene06_player_talk_tick = 0;
            Scene06_player_mouth = 0;
        } else if (scene->time == 0x7D) {
            Scene06_player_talking = 0;
            Scene06_player_talk_tick = 0;
            Scene06_player_mouth = 6;
        }
        if (Scene06_player_talking != 0) {
            switch ((Scene06_player_talk_tick / 3) & 7) {
            case 0:
            case 4:
            case 6:
                Scene06_player_mouth = 0xA;
                break;
            case 2:
            case 5:
                Scene06_player_mouth = 6;
                break;
            case 1:
            case 3:
            case 7:
                Scene06_player_mouth = 0;
                break;
            }
            Scene06_player_talk_tick++;
        }
    } else if (scene->stage == 4) {
        Scene06_player_eyes = 6;
        Scene06_player_mouth = 6;
    } else if (scene->stage == 7) {
        if (scene->time == 0) {
            ((PLAYER_WORK *)player)->script_anim = 0x82;
        }
        Scene06_player_eyes = 4;
        if (scene->time == 0xA) {
            Scene06_player_talking = 1;
        }
        if (scene->time == 0x3C) {
            Scene06_player_talking = 0;
            Scene06_player_talk_tick = 0;
            Scene06_player_mouth = 0;
        }
        if (Scene06_player_talking != 0) {
            switch ((Scene06_player_talk_tick / 3) & 7) {
            case 0:
            case 4:
            case 6:
                Scene06_player_mouth = 0x16;
                break;
            case 2:
            case 5:
                Scene06_player_mouth = 0xA;
                break;
            case 1:
            case 3:
            case 7:
                Scene06_player_mouth = 0;
                break;
            }
            Scene06_player_talk_tick++;
        }
    }
    Player_face_a = Scene06_player_eyes;
    Player_face_b = Scene06_player_mouth;
}

/* Cue routine. First frame: asks the slot 2 big actor for its next part (sets byte 0xD and adds
 * 1 to byte 0xE). At frame 0x122 frees it and sets byte 0xF of the slot 3 object. */
void Scene06_cue_actor2_part_next(SCENE_WORK *scene) {
    OBJ_WORK *actor2;
    OBJ_WORK *object3;

    actor2 = (void *)scene->actors[2];
    object3 = (void *)scene->actors[3];
    if (scene->cue_time == 0) {
        actor2->xD = 1;
        actor2->xE++;
    }
    if (scene->cue_time == 0x122) {
        Big_actor_free(actor2, actor2);
        object3->xF = 1;
    }
}

extern s8 Player_face_a;
extern s8 Player_face_b;

/* Cue routine. Sets the player's two face frames to 0. */
void Scene06_cue_face_clear(void) {
    Player_face_a = 0;
    Player_face_b = 0;
}

extern s16 Area_change_pos;
extern s16 Area_change_pos_y;
extern s16 Area_change_pos_z;
extern s16 Area_change_heading;
extern s8 Area_change_state;
extern s8 Area_change_stage_no;
extern s8 Area_change_area_no;
extern u8 Area_change_fade_in;
extern u8 Area_change_fade_out;

/* Asks for stage 5, area `index`, with state -1 (seamless) and a fixed position, so the area changes behind
 * a running scene. */
void St05_area_change_seamless(s32 index) {
    Area_change_state = -1;
    Area_change_stage_no = 5;
    Area_change_pos = 0x400;
    Area_change_pos_y = -1;
    Area_change_pos_z = 0x1BE0;
    Area_change_heading = 0x800;
    Area_change_area_no = index;
    Area_change_pos_from_list = 0;
    Area_change_fade_out = 0xFF;
    Area_change_fade_in = 0xFF;
}

#include "stage_prim_tag_80102944.h"
extern u8 *Draw_buf_now;
extern u8 Scene06_dim_mode[];
s32 GetTPage(s32, s32, s32, s32);
void SetDrawMode(void *, s32, s32, s32, s32);
/* Draws this frame's full-screen tile with a subtractive draw mode, which darkens the view by the tile's
 * colour. */
void Scene06_dim_draw(void) {
    u8 *prim = *(u8 **)0x1F800070;
    u8 *drawMode;

    *(u8 **)0x1F800070 = prim + 0x50;
    func_800176DC(Scene06_dim_tile + *(u8 *)0x1F800000 * 0x10, prim, 4);
    drawMode = prim + 0x28;
    func_800176DC(Scene06_dim_mode + *(u8 *)0x1F800000 * 0xC, drawMode, 3);
    SetDrawMode(drawMode, 0, 0, GetTPage(2, 2, 0, 0) & 0xFFFF, 0);
    ((Tag80102944 *)prim)->addr = ((Tag80102944 *)(Draw_buf_now + 0x74))->addr;
    ((Tag80102944 *)(Draw_buf_now + 0x74))->addr = (u32)prim;
    ((Tag80102944 *)drawMode)->addr = ((Tag80102944 *)(Draw_buf_now + 0x74))->addr;
    ((Tag80102944 *)(Draw_buf_now + 0x74))->addr = (u32)drawMode;
}

/* Scene entry: runs the routine for the scene's step (byte 4). */
void Scene07_main(SCENE_WORK *scene) {
    Scene07_step_tbl[scene->step](scene);
}

extern u8 Scene07_camera_script[], Scene07_start_cue_tbl[];

#include "stage_pose_102aa8.h"

/* Scene 0x07, first step: once the player can be taken over, starts the camera script, puts the player in
 * mode 3 at the entrance point and goes to the next step. */
void Scene07_start(SCENE_WORK *scene) {
    Pose102AA8 *player = (Pose102AA8 *)&Player_work;

    switch (scene->substep) {
    case 0:
        Obj_work_flag_change(8, 0x80);
        scene->substep++;
    case 1:
        if (Pl_control_take_try(player) != 0) {
            Sce_camera_start(0, 0, 0);
            Sce_camera_script = (void *)Scene07_camera_script;
            scene->cue = Scene07_start_cue_tbl;
            scene->timer = 0;
            player->mode = 3;
            player->step = 1;
            player->x = 0x400;
            player->y = -1;
            player->z = 0x1900;
            player->aimY = 0x800;
            player->aimX = 0;
            player->aimZ = 0;
            player->x448 = 0;
            player->flags |= 0x10;
            player->posX = player->x << 16;
            player->posY = player->y << 16;
            player->posZ = player->z << 16;
            scene->substep = 0;
            scene->x7 = 0;
            scene->step++;
            Sce_camera_move();
            Sce_cue_update();
        }
        break;
    }
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Vec_80102BDC;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} Fixed_80102BDC;

typedef struct {
    u8 pad00[0x14];
    Vec_80102BDC pos;
    Fixed_80102BDC fixed;
    u8 pad2C[0x28];
    Vec_80102BDC turn;
} Part_80102BDC;

typedef struct {
    void *text;
    void (*update)(void *);
} Script_80102BDC;

typedef struct {
    u8 pad00[4];
    u8 stage;
    u8 step;
    u8 skip;
    u8 line;
    u8 status;
    u8 pad09;
    u8 page;
    u8 count;
    u8 pad0C[0x18];
    Part_80102BDC *part;
    u8 pad28[0x7C];
    Script_80102BDC *script;
} Scene_80102BDC;

typedef struct {
    u8 flags;
    u8 pad01[7];
    u8 state;
    u8 step;
    u8 pad0A[0xB3];
    u8 modes;
    u8 padBE[0x36A];
    Fixed_80102BDC fixed;
    Vec_80102BDC pos;
    Vec_80102BDC turn;
    u8 speed;
} Player_80102BDC;

/* Scene 0x07, second step: walks the player and the slot 0 actor in, waits for the XA clip to read, places
 * both and runs the cue list. A skip or the end of the list goes to the last step. */
void Scene07_talk(void *work) {
    extern s32 Scene07_talk_camera_script;
    extern Script_80102BDC Scene07_cue_tbl;
    s32 Cd_reading_check();
    s32 Sce_skip_check();
    void Sce_cue_reset();
    void Hud_bar_free_all();
    void Scene07_player_walk_in();
    void Scene07_actor_enter();
    Scene_80102BDC *scene = work;
    Player_80102BDC *player = (Player_80102BDC *)&Player_work;
    Part_80102BDC *actor0;

    if (Sce_skip_check()) {
        scene->skip = 1;
    }
    switch (scene->step) {
    case 0:
        player->step++;
        scene->step++;
        Sce_camera_move();
        break;
    case 1:
        Hud_bar_free_all();
        player->modes |= 0x20;
        scene->skip = 0;
        scene->page = 0;
        scene->count = 0;
        scene->step++;
        Sce_camera_move();
        break;
    case 2:
        Scene07_player_walk_in(scene);
        Scene07_actor_enter(scene);
        if (scene->skip == 1) {
            scene->step = 0;
            scene->stage++;
        }
        Sce_camera_move();
        break;
    case 3:
        if (Cd_reading_check()) {
            Sce_cue_reset();
            *(void **)&Sce_camera_script = &Scene07_talk_camera_script;
            scene->script = &Scene07_cue_tbl;
            player->state = 3;
            player->step = 1;
            player->pos.x = -0x200;
            player->pos.y = -1;
            player->pos.z = 0x1900;
            player->turn.x = 0;
            player->turn.y = 0x940;
            player->turn.z = 0;
            player->speed = 0x30;
            player->flags &= 0xFD;
            player->modes |= 0x10;
            player->fixed.x = player->pos.x << 16;
            player->fixed.y = player->pos.y << 16;
            player->fixed.z = player->pos.z << 16;
            actor0 = scene->part;
            actor0->pos.x = -0x1C0;
            actor0->pos.y = -1;
            actor0->pos.z = 0x1978;
            actor0->fixed.x = actor0->pos.x << 16;
            actor0->fixed.y = actor0->pos.y << 16;
            actor0->fixed.z = actor0->pos.z << 16;
            actor0->turn.x = 0;
            actor0->turn.y = 0x140;
            actor0->turn.z = 0;
            scene->line = 0;
            scene->step++;
        }
        Sce_camera_move();
        break;
    case 4:
        if (scene->status != 0xFF) {
            scene->script->update(scene);
            if (scene->skip == 1) {
                scene->skip = 2;
                scene->step = 0;
                scene->stage++;
            }
        } else {
            scene->step = 0;
            scene->stage++;
        }
        Sce_camera_move();
        break;
    }
    Sce_cue_update();
}

extern struct PL_WORK2 Player_work;
extern s8 Player_mode;
extern s8 Player_action;
extern u8 Player_status_flag;
void Pl_control_return(void *);
void Cd_xa_control(s32, s32, s32);
void Draw_scale_1();
void Camera_reset();
s32 Obj_work_flag_change(s32, s32);
void St05_face_list_set(s32 index);
void St05_face_list_run(PLAYER_WORK *actor);

/* Scene 0x07, last step; scene[6] says how it got here. 0: frees the slot 1 actor. 1 (skip on the way in)
 * and 2 (skip in the cues): frees objects, stops the XA sound and sets the player's final place or face.
 * Then gives control and the camera back and ends the scene. */
void Scene07_end(SCENE_WORK *scene) {
    switch (scene->cue_step) {
    case 0:
        Actor_free((void *)scene->actors[1]);
        Pl_control_return(&Player_work);
        Camera_mode = 1;
        Camera_reset();
        scene->active = 0;
        break;
    case 1:
        switch (scene->substep) {
        case 0:
            Draw_scale_1();
            Obj_work_flag_change(0x76, 0x80);
            Cd_xa_control(0, 1, 0);
            Player_mode = 3;
            Player_action = 1;
            Player_place_x = -0x200;
            Player_place_y = -1;
            Player_place_z = 0x1900;
            Player_place_x_fixed = 0xFE000000;
            Player_place_y_fixed = 0xFFFF0000;
            Player_place_z_fixed = 0x19000000;
            Player_place_rot_x = 0;
            Player_place_heading = 0x940;
            Player_place_rot_z = 0;
            Player_place_anim = 0;
            Player_status_flag |= 0x10;
            scene->substep++;
            break;
        case 1:
            Pl_control_return(&Player_work);
            Camera_mode = 1;
            Camera_reset();
            scene->active = 0;
            break;
        }
        break;
    case 2:
        switch (scene->substep) {
        case 0:
            Draw_scale_1();
            Obj_work_flag_change(0x56, 0x80);
            Cd_xa_control(0, 1, 0);
            St05_face_list_set(0);
            St05_face_list_run((u8 *)&Player_work);
            scene->substep++;
            break;
        case 1:
            Pl_control_return(&Player_work);
            Camera_mode = 1;
            Camera_reset();
            scene->active = 0;
            break;
        }
        break;
    }
}

/* Walks the player in by holding pad buttons for the player: turn, walk, turn, checking heading and X and snapping
 * to the exact place each time. Then waits for the other actor's path and starts an XA clip. */
void Scene07_player_walk_in(SCENE_WORK *scene) {
    extern u16 Pad_script_held;
    void Cd_xa_play();
    PLAYER_WORK *player = (u8 *)&Player_work;

    Pad_script_held = 0;
    switch (scene->xA) {
    case 0:
        if (scene->cue_time == 0x3C) {
            scene->xA++;
        }
        break;
    case 1:
        if ((player->heading & 0xFFF) < 0x400) {
            player->saved_x = 0x400;
            player->saved_y = -1;
            player->saved_z = 0x1900;
            player->saved_pitch = 0;
            player->saved_heading = 0x400;
            player->saved_roll = 0;
            player->control |= 0x10;
            player->saved_x_fixed = player->saved_x << 16;
            player->saved_y_fixed = player->saved_y << 16;
            player->saved_z_fixed = player->saved_z << 16;
            scene->xA++;
        } else {
            Pad_script_held = player->key_turn_left;
        }
        break;
    case 2:
        Pad_script_held = 0;
        if (*(s32 *)((u8 *)&scene->cue_time) == 0x82) {
            scene->xA++;
        }
        break;
    case 3:
        if (player->x < -0x1C0) {
            player->saved_x = -0x1C0;
            player->saved_y = -1;
            player->saved_z = 0x1900;
            player->saved_pitch = 0;
            player->saved_heading = 0x400;
            player->saved_roll = 0;
            player->control |= 0x10;
            player->saved_x_fixed = player->saved_x << 16;
            player->saved_y_fixed = player->saved_y << 16;
            player->saved_z_fixed = player->saved_z << 16;
            scene->xA++;
        } else {
            Pad_script_held = player->key_forward;
        }
        break;
    case 4:
        if ((player->heading & 0xFFF) > 0x800) {
            player->saved_x = -0x1C0;
            player->saved_y = -1;
            player->saved_z = 0x1900;
            player->saved_pitch = 0;
            player->saved_heading = 0x800;
            player->saved_roll = 0;
            player->control |= 0x10;
            player->saved_x_fixed = player->saved_x << 16;
            player->saved_y_fixed = player->saved_y << 16;
            player->saved_z_fixed = player->saved_z << 16;
            scene->xA++;
        } else {
            Pad_script_held = player->key_turn_right;
        }
        break;
    case 5:
        player->act++;
        scene->xA++;
        break;
    case 6:
        if (player->act == 0 && scene->xB == 5) {
            player->control = (player->control & 0xDF) | 0x40;
            Cd_xa_play(0x20000006);
            scene->substep++;
        }
        break;
    }
}

typedef struct {
    u8 pad00[9];
    u8 state;
    u8 step;
    u8 pad0B[9];
    s16 x;
    s16 y;
    s16 z;
    s16 pad1A;
    s32 fixedX;
    s32 fixedY;
    s32 fixedZ;
} Rider_801032A0;

typedef struct {
    u8 pad00[0xB];
    u8 step;
    u8 pad0C[4];
    s32 time;
    u8 pad14[0x10];
    Rider_801032A0 *rider;
} Scene_801032A0;

/* Spawns the slot 0 actor and moves it in: a jump arc over 0x20 frames, then a 20 frame move on the floor,
 * adding 1 to its action after each and once more at frame 0xE6. */
void Scene07_actor_enter(void *work) {
    extern s32 Scene07_actor_placement[];
    extern s16 Sin64_tbl[];
    Scene_801032A0 *scene = work;
    Rider_801032A0 *mover = scene->rider;
    s32 t;

    switch (scene->step) {
    case 0:
        if (scene->time == 0x3C) {
            ((void (*)(void *))Sce_actor_spawn)(Scene07_actor_placement);
            scene->step++;
        }
        break;
    case 1:
        t = scene->time - 0x3C;
        mover->x = (t * 0x8C + (0x20 - t) * 0x400) / 32;
        mover->z = (t * 0x1C7B + (0x20 - t) * 0x2100) / 32;
        mover->y = ((s32 (*)(void *))Obj_ground_height_get)(mover) + (-(Sin64_tbl[t] * 0x200) >> 12);
        mover->fixedX = mover->x << 16;
        mover->fixedZ = mover->z << 16;
        mover->fixedY = mover->y << 16;
        if (scene->time == 0x5C) {
            mover->state++;
            mover->step = 0;
            scene->step++;
        }
        break;
    case 2:
        t = scene->time - 0x5C;
        mover->x = (t * -0x1C0 + (0x14 - t) * 0x8C) / 20;
        mover->z = (t * 0x1978 + (0x14 - t) * 0x1C7B) / 20;
        mover->y = ((s32 (*)(void *))Obj_ground_height_get)(mover);
        mover->fixedX = mover->x << 16;
        mover->fixedZ = mover->z << 16;
        mover->fixedY = mover->y << 16;
        if (scene->time == 0x70) {
            mover->state++;
            mover->step = 0;
            scene->step++;
        }
        break;
    case 3:
        if (scene->time == 0xE6) {
            mover->state++;
            mover->step = 0;
            scene->step++;
        }
        break;
    case 4:
        if (scene->time == 0x104) {
            scene->step++;
        }
        break;
    case 5:
        break;
    }
}

/* Does nothing. */
void Scene07_cue_0_0(EVE_WORK *work) {
}

/* Cue routine. Shows the player with animation 0x88 and switches between face lists 1 and 2 at set frames
 * (2 cycles the second face frame), stepping the face every frame. */
void Scene07_cue_player_face(SCENE_WORK *scene) {
    u8 *player = (u8 *) &Player_work;
    s32 time;

    if (scene->cue_time == 0) {
        *(u8 *) &Player_place_anim = 0x88;
        ((PLAYER_WORK *)player)->flags |= 2;
        St05_face_list_set(1);
    }
    time = scene->cue_time;
    if (time == 0x14 || time == 0x32 || time == 0x50) {
        St05_face_list_set(2);
    } else if (time == 0x28 || time == 0x46 || time == 0x64) {
        St05_face_list_set(1);
    }
    St05_face_list_run(player);
}

/* Cue routine. First frame: face frames 0, hides the player and sends the slot 0 actor to its next mode. */
void Scene07_cue_player_hide(SCENE_WORK *scene) {
    PLAYER_WORK *player;

    if (scene->cue_time == 0) {
        player = (u8 *)&Player_work;
        Player_face_a = 0;
        Player_face_b = 0;
        player->flags &= 0xFD;
        Scene07_actor_mode_next(scene);
    }
}

extern u8 Effect_pool[];
extern s32 Scene07_cue_effects_clear_spawn;

/* Cue routine. First frame: frees all 64 effects and spawns one actor. */
void Scene07_cue_effects_clear(SCENE_WORK *scene) {
    s32 i;

    if (scene->cue_time == 0) {
        for (i = 0; i < 0x40; i++) {
            Effect_free(&Effect_pool[i * 0x48]);
        }
        Sce_actor_spawn(&Scene07_cue_effects_clear_spawn);
    }
}

s32 Sce_actor_spawn(void *);
s32 Scene07_actor_mode_next();
extern s32 Scene07_cue_spawn_entry;

/* Cue routine. First frame: sends the slot 0 actor to its next mode. When something else has set scene[7]
 * to 1, spawns one actor and counts scene[7] on. */
void Scene07_cue_actor_spawn(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        Scene07_actor_mode_next();
    }
    if (scene->x7 == 1) {
        Sce_actor_spawn(&Scene07_cue_spawn_entry);
        scene->x7++;
    }
}

/* Does nothing. */
void Scene07_cue_0_5(EVE_WORK *work) {
}

/* Does nothing. */
void Scene07_cue_0_6(EVE_WORK *work) {
}

/* Adds 1 to the mode of the scene's slot 0 actor, clears its action and returns it. */
s32 Scene07_actor_mode_next(SCENE_WORK *scene) {
    OBJ_WORK *result;
    OBJ_WORK *actor0;

    actor0 = (void *)scene->actors[0];
    actor0->mode++;
    result = (void *)scene->actors[0];
    result->act = 0;
    return (s32) result;
}

#include "stage_w3_offsets.h"
extern s32 St05_face_a_list_tbl[];
extern s32 St05_face_b_list_tbl[];
extern W3OffsetPair St05_face_list_state;

/* Starts face animation `index`: clears both cursors and picks the two frame lists. */
void St05_face_list_set(s32 index) {
    St05_face_list_state.from.x = St05_face_list_state.from.y = St05_face_list_state.from.z = 0;
    St05_face_list_state.to.x = St05_face_list_state.to.y = St05_face_list_state.to.z = 0;
    St05_face_list_state.first = St05_face_a_list_tbl[index];
    St05_face_list_state.second = St05_face_b_list_tbl[index];
}

#define W4FIRST ((s16 *)face->first)
#define W4SECOND ((s16 *)face->second)
/* Steps both face frame lists (0x7FFF loops; 0x3FFF holds) and writes the two frames to the player record
 * at 0x168 and 0x169. */
void St05_face_list_run(PLAYER_WORK *player) {
    s16 next;
    s32 unused[1];
    W3OffsetPair *face = &St05_face_list_state;

    face->from.y = face->from.x;
    next = W4FIRST[face->from.z + 1];
    if (next != 0x3FFF) {
        if (next == 0x7FFF) {
            face->from.z = 0;
        } else {
            face->from.z++;
        }
    }
    face->from.x = W4FIRST[face->from.z];
    face->to.y = face->to.x;
    next = W4SECOND[face->to.z + 1];
    if (next != 0x3FFF) {
        if (next == 0x7FFF) {
            face->to.z = 0;
        } else {
            face->to.z++;
        }
    }
    face->to.x = W4SECOND[face->to.z];
    player->face_a = face->from.x;
    player->face_b = face->to.x;
}

#include "stage_w5_vec.h"
void Sce_cue_reset();
void Hud_bar_free_all();

/* Third routine of the scene: takes the player (mode 3, animation 0x35), frees the life bars and shows message
   0x28; when no message task is left it releases the player, ends the scene and sets story flags 0x620 and 0x52D. */
void Scene0E_step2(SCENE_WORK *work) {
    PLAYER_WORK *player = (u8 *)&Player_work;

    switch (work->cue_step) {
    case 0:
        if (Pl_control_take_try(player) == 0) {
            break;
        }
        Sce_cue_reset();
        work->cue_step++;
    case 1:
        player->mode = 3;
        player->act = 1;
        player->control |= 0x10;
        *(W5Vec16 *)&player->saved_x = *(W5Vec16 *)&player->x;
        *(W5Vec32 *)&player->saved_x_fixed = *(W5Vec32 *)&player->x_fixed;
        *(W5Vec16 *)&player->saved_pitch = *(W5Vec16 *)&player->pitch;
        player->script_anim = 0x35;
        Sce_flag_off(0x60A);
        work->timer = 0x2D;
        work->cue_step++;
        Hud_bar_free_all();
        MojiTaskExec2(0, 0x28);
        break;
    case 2:
        if (*(s32 *)Moji_flag >= 0) {
            work->cue_step++;
        }
        break;
    case 3:
        Pl_control_return(player);
        work->active = 0;
        Sce_flag_on(0x620);
        Sce_flag_on(0x52D);
        break;
    }
}

#ifndef STAGE_TASK_SLOT_H
#define STAGE_TASK_SLOT_H
#include "types.h"
typedef struct StageTaskSlot {
    u8 flags;
    u8 pad01[3];
    void (*run)(struct StageTaskSlot *);
    u8 pad08[4];
} StageTaskSlot;
#endif

extern void (*Scene0C_step_tbl[])(void);
extern StageTaskSlot Sce_task_slots[];

/* Scene event: runs the routine for the current step, then every task slot that is in use, then turns story
 * flags 0x619 to 0x61C off. */
void Scene0E_main(SCENE_WORK *scene) {
    StageTaskSlot *slot;

    Scene0C_step_tbl[scene->step]();
    for (slot = Sce_task_slots; slot < Sce_task_slots + 8; slot++) {
        if (slot->flags & 1) {
            slot->run(slot);
        }
    }
    Sce_flag_off(0x619);
    Sce_flag_off(0x61A);
    Sce_flag_off(0x61B);
    Sce_flag_off(0x61C);
}

typedef struct {
    u8 kind;
    u8 cue;
    u8 pad02[2];
    void (*update)(void *);
} Step_80103B10;

typedef struct {
    u8 active;
    u8 pad01[5];
    u8 step;
    u8 pad07[5];
    s32 timer;
    u8 pad10[0x94];
    Step_80103B10 *script;
} Scene_80103B10;

typedef struct {
    u8 pad00[0x428];
    s32 fixed[4];
    s16 pos[4];
    s16 turn[3];
    s16 pad446;
    u8 walkSpeed;
} Player_80103B10;

/* Second routine of the scene: spawns an actor set, starts its task slots and runs the cue list, then walks the
   player in and changes to further actor sets as the flags come in. The skip button jumps to the clean-up;
   the end shows message 4 and sets story flag 9. */
void Scene0E_step1(void *arg) {
    extern s8 Game_routine_step;
    extern Step_80103B10 Scene0E_cue_tbl[];
    extern s32 Scene0E_camera_script[];
    void MojiTaskKill();
    s32 Sce_flag_off(s32);
    void Sce_flag_on(s32);
    void Sound_effect_off_all();
    s32 Sce_skip_check();
    void Sce_cue_next();
    void Vec_fixed_to_short(void *, void *);
    s32 Pl_control_take_try();
    void Talk_reset();
    void Sce_actor_set_remove(void);
    void Sce_actor_set_remove_one();
    void Sce_task_start(u8, u8);
    void Sce_task_stop(s32);
    void Sce_task_clear(void);
    Scene_80103B10 *scene = arg;
    Player_80103B10 *player = (Player_80103B10 *)&Player_work;

    switch (scene->step) {
    case 0:
        if (Pl_control_take_try(player) != 0) {
            Sce_cue_reset();
            Sce_camera_start(0, 0, 0);
            Sce_camera_script = Scene0E_camera_script;
            scene->script = Scene0E_cue_tbl;
            Sce_actor_set_spawn(3);
            Sce_task_clear();
            Sce_task_start(0, 4);
            Sce_task_start(1, 5);
            Sce_task_start(2, 6);
            Sce_task_start(3, 7);
            scene->step++;
        }
        break;
    case 1:
        if (Game_routine_step == 2) {
            scene->step++;
            Sce_flag_on(0x60C);
        }
        break;
    case 2:
        if (Sce_flag_test(0x60F) != 0) {
            Sound_call(3, 0, 0);
            Sce_task_stop(0);
            Sce_task_stop(1);
            Sce_task_stop(2);
            Sce_task_stop(3);
            Sce_task_start(0, 8);
            Sce_flag_off(0x60F);
            Sce_actor_set_remove();
            Sce_actor_set_spawn(4);
            scene->step++;
            Sce_cue_next();
        }
        break;
    case 3:
        if (scene->script->cue == 9) {
            Sce_flag_on(0x607);
            scene->step++;
        }
        break;
    case 4:
        if (Sce_flag_test(0x60F) != 0) {
            Sce_flag_off(0x60F);
            scene->timer = 0x1E;
            scene->step++;
        }
        break;
    case 5:
        if (--scene->timer == 0) {
            scene->step++;
            Camera_mode = 1;
            Sce_actor_set_remove_one(3);
            Sce_actor_set_remove_one(4);
            Sce_actor_set_remove_one(5);
            Sce_actor_set_remove();
            player->fixed[0] = 0x3F8 << 16;
            player->fixed[1] = -1 << 16;
            player->fixed[2] = 0x1DA3 << 16;
            Vec_fixed_to_short(player->fixed, player->pos);
            player->turn[0] = 0;
            player->turn[1] = 0x800;
            player->turn[2] = 0;
            player->walkSpeed = 0;
            Sce_task_clear();
        }
        break;
    case 6:
        Sce_actor_set_spawn(5);
        scene->step++;
        break;
    case 7:
        MojiTaskExec2(0, 4);
        scene->active = 0;
        Pl_control_return(player);
        Sce_flag_on(9);
        break;
    }
    if (scene->step != 0 && scene->step < 5) {
        if (scene->script->kind != 0xFF) {
            scene->script->update(scene);
        }
    }
    if (scene->step >= 2 && scene->step < 5 && Sce_skip_check() != 0) {
        Sce_flag_off(0x60F);
        MojiTaskKill();
        Talk_reset();
        Cd_xa_control(0, 1, 0);
        Sound_effect_off_all();
        scene->step = 5;
        scene->timer = 1;
    }
}

/* Task of the scene: places the player, waits 0xA0 frames, moves them forward fast, pauses, then moves them slowly
   while changing the held animation. Ends by starting the next task in slot 1. */
void Scene0E_player_walk_task(void *arg) {
    typedef struct {
        u8 pad0[0x2];
        s8 step;
        u8 pad3[0x8 - 0x3];
        s16 timer;
    } Work_80103E68;
    typedef struct {
        u8 pad0[0x428];
        s32 fixed[4];
        s16 pos[4];
        s16 tilt, angle;
        u8 pad444[0x448 - 0x444];
        u8 action;
    } Player_80103E68;
    void Vec_fixed_to_short(void *, void *);
    void Sce_task_start(u8, u8);
    void Pl_place_move_by_heading();
    Work_80103E68 *work = arg;
    Player_80103E68 *player = (Player_80103E68 *)&Player_work;

    switch (work->step) {
    case 0:
        player->fixed[0] = 0x3F80000;
        player->fixed[1] = 0xFFFF0000;
        player->fixed[2] = 0x17EA0000;
        Vec_fixed_to_short(player->fixed, player->pos);
        player->angle = 0x800;
        player->action = 1;
        work->timer = 0xA0;
        work->step++;
        break;
    case 1:
        if (--work->timer == 0) {
            work->timer = 0xA0;
            work->step++;
        }
        break;
    case 2:
        if (--work->timer != 0x7C) {
            Pl_place_move_by_heading(player, 0x200, 0, 0);
            break;
        }
        work->step++;
        player->action = 0x30;
        /* fall through */
    case 3:
        if (--work->timer != 0x64) {
            break;
        }
        work->step++;
        player->action = 0xC;
        /* fall through */
    case 4:
        if (--work->timer == 0x1E) {
            work->step++;
            player->action = 0x30;
            Sce_task_start(1, 9);
        } else {
            Pl_place_move_by_heading(player, 0x50, 0, 0);
        }
        break;
    case 5:
        break;
    }
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Pos_80104000;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} Fixed_80104000;

typedef struct {
    u8 pad00[0xA];
    u8 phase;
    u8 pad0B[4];
    u8 flags;
    u8 pad10[4];
    Pos_80104000 pos;
    Fixed_80104000 fixed;
    u8 pad2C[0x2A];
    s16 angle;
} Actor_80104000;

typedef struct {
    u8 pad00[2];
    s8 step;
    u8 pad03[5];
    s16 timer;
} Scene_80104000;

/* Task of the scene: signals the slot 5 actor (byte 0xF), then puts the slot 0 actor 0x18C above it, facing the
   player, and lets it rise for one message and drop again on flag 0x607. Starts the task in slot 2 and at the end
   stops slot 1. */
void Scene0E_actor0_rise_task(void *arg) {
    extern u8 *Sce_actor_set_slot_tbl[];
    extern Actor_80104000 *Scene0E_slot5_actor;
    s32 Sce_flag_off(s32);
    void Sce_flag_on(s32);
    void Sce_cue_next();
    void Sce_task_start(u8, u8);
    void Sce_task_stop(s32);
    Scene_80104000 *scene = arg;
    Actor_80104000 *player = (Actor_80104000 *)&Player_work;

    switch (scene->step) {
    case 0:
        Scene0E_slot5_actor->flags |= 8;
        scene->timer = 0x23;
        scene->step++;
        break;
    case 1:
        if (--scene->timer == 0) {
            Sce_cue_next();
            Sce_task_start(2, 10);
            scene->step++;
        }
        break;
    case 2:
        if (Sce_flag_test(0x607)) {
            Sce_flag_off(0x607);
            Scene0E_slot5_actor->flags |= 0x10;
            scene->timer = 0x10;
            scene->step++;
        }
        break;
    case 3:
        if (--scene->timer == 0) {
            Actor_80104000 *actor = (Actor_80104000 *)Sce_actor_set_slot_tbl[0];
            Actor_80104000 *other = Scene0E_slot5_actor;

            actor->phase = 1;
            actor->pos = other->pos;
            actor->fixed = other->fixed;
            actor->pos.y -= 0x18C;
            actor->fixed.y = actor->pos.y << 16;
            actor->angle = Vec_heading(&actor->pos, &player->pos);
            scene->timer = 0x10;
            scene->step++;
        }
        break;
    case 4:
        if (--scene->timer == 0) {
            MojiTaskExec2(0, 0);
            scene->step++;
        }
        break;
    case 5:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            Sce_cue_next();
            Sce_flag_on(0x608);
            scene->step++;
        }
        break;
    case 6:
        if (Sce_flag_test(0x607)) {
            ((Actor_80104000 *)Sce_actor_set_slot_tbl[0])->phase = 4;
            Scene0E_slot5_actor->flags |= 0x10;
            Sce_task_stop(1);
        }
        break;
    }
}

/* Task of the scene: signals the slot 3 actor (byte 0xF), then puts the slot 1 actor 0x18C above it, facing the
   player, and lets it rise for one message and drop again on flag 0x608. Starts the task in slot 3 and at the end
   stops slot 2. */
void Scene0E_actor1_rise_task(SCENE_TASK *work) {
    typedef struct { s16 x, y, z, w; } Pos_80104250;
    typedef struct { s32 x, y, z, w; } Fixed_80104250;
    extern u8 *Scene0E_slot1_actor;
    extern u8 *Scene0E_slot3_actor;
    void Sce_cue_next();
    void Sce_task_start();
    void Sce_task_stop();
    void Sce_flag_off();
    void Sce_flag_on();
    PLAYER_WORK *player = (u8 *)&Player_work;

    switch (work->step) {
    case 0:
        work->timer = 0xF;
        work->step++;
    case 1:
        if (--work->timer == 0) {
            Scene0E_slot3_actor[0xF] |= 8;
            work->timer = 0x14;
            work->step++;
        }
        break;
    case 2:
        if (--work->timer == 0) {
            Sce_cue_next();
            Sce_task_start(3, 0xB);
            work->step++;
        }
        break;
    case 3:
        if (Sce_flag_test(0x608)) {
            Sce_flag_off(0x608);
            Scene0E_slot3_actor[0xF] |= 0x10;
            work->timer = 0x10;
            work->step++;
        }
        break;
    case 4:
        if (--work->timer == 0) {
            OBJ_WORK *rider = Scene0E_slot1_actor;
            OBJ_WORK *lift = Scene0E_slot3_actor;

            rider->step = 1;
            *(Pos_80104250 *)&rider->x = *(Pos_80104250 *)&lift->x;
            *(Fixed_80104250 *)&rider->x_fixed = *(Fixed_80104250 *)&lift->x_fixed;
            rider->y -= 0x18C;
            rider->y_fixed = rider->y << 16;
            rider->heading = Vec_heading(&rider->x, &player->x);
            work->timer = 0x10;
            work->step++;
        }
        break;
    case 5:
        if (--work->timer == 0) {
            MojiTaskExec2(0, 1);
            work->step++;
        }
        break;
    case 6:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            Sce_cue_next();
            Sce_flag_on(0x609);
            work->step++;
        }
        break;
    case 7:
        if (Sce_flag_test(0x608)) {
            work->timer = 0xA;
            work->step++;
        }
        break;
    case 8:
        if (--work->timer == 0) {
            Scene0E_slot1_actor[0xA] = 4;
            Scene0E_slot3_actor[0xF] |= 0x10;
            Sce_task_stop(2);
        }
        break;
    }
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Pos_801044F4;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} Fixed_801044F4;

typedef struct {
    u8 pad00[0xA];
    u8 phase;
    u8 pad0B[4];
    u8 flags;
    u8 pad10[4];
    Pos_801044F4 pos;
    Fixed_801044F4 fixed;
    u8 pad2C[0x2A];
    s16 angle;
} Actor_801044F4;

typedef struct {
    u8 pad00[2];
    s8 step;
    u8 pad03[5];
    s16 timer;
} Scene_801044F4;

/* Task of the scene: signals the slot 4 actor (byte 0xF), then puts the slot 2 actor 0x18C above it and lets it
   rise for two messages. Then flags 0x607 to 0x609 make all three raised actors drop; 0x60F is set when this one
   has been told to. */
void Scene0E_actor2_rise_task(void *arg) {
    extern u8 *Scene0E_slot2_actor;
    extern Actor_801044F4 *Scene0E_slot4_actor;
    s32 Sce_flag_off(s32);
    void Sce_flag_on(s32);
    void Sce_cue_next();
    void Sce_task_stop(s32);
    Scene_801044F4 *scene = arg;
    Actor_801044F4 *player = (Actor_801044F4 *)&Player_work;

    switch (scene->step) {
    case 0:
        Scene0E_slot4_actor->flags |= 8;
        scene->step++;
        break;
    case 1:
        if (Sce_flag_test(0x609)) {
            Sce_flag_off(0x609);
            Scene0E_slot4_actor->flags |= 0x10;
            scene->timer = 0x10;
            scene->step++;
        }
        break;
    case 2:
        if (--scene->timer == 0) {
            Actor_801044F4 *actor = (Actor_801044F4 *)Scene0E_slot2_actor;
            Actor_801044F4 *other = Scene0E_slot4_actor;

            actor->phase = 1;
            actor->pos = other->pos;
            actor->fixed = other->fixed;
            actor->pos.y -= 0x18C;
            actor->fixed.y = actor->pos.y << 16;
            actor->angle = Vec_heading(&actor->pos, &player->pos);
            scene->timer = 0x10;
            scene->step++;
        }
        break;
    case 3:
        if (--scene->timer == 0) {
            MojiTaskExec2(0, 2);
            scene->step++;
        }
        break;
    case 4:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            Sce_cue_next();
            MojiTaskExec2(0, 3);
            scene->step++;
        }
        break;
    case 5:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            Sce_flag_on(0x607);
            Sce_flag_on(0x608);
            Sce_flag_on(0x609);
            scene->step++;
        }
        break;
    case 6:
        if (Sce_flag_test(0x609)) {
            scene->timer = 0xF;
            scene->step++;
        }
        break;
    case 7:
        if (--scene->timer == 0) {
            ((Actor_801044F4 *)Scene0E_slot2_actor)->phase = 4;
            Scene0E_slot4_actor->flags |= 0x10;
            Sce_task_stop(3);
            Sce_flag_on(0x60F);
        }
        break;
    }
}

typedef struct { s8 kind, pad1; u8 state; u8 pad3[5]; s16 timer; } Event_80104774;
typedef struct {
    u8 pad0[8];
    u8 routine, step;
    u8 padA[0x9D];
    s8 animEnd;
    u8 padA8[0x15];
    u8 bits;
    u8 padBE[0x36A];
    s32 fixed[4];
    s16 pos[4];
    s16 rot[4];
    u8 action;
} Player_80104774;
/* The equal arms of `if (event != NULL)` below leave no code. They stand in for a plain
 * `extern s32 Moji_flag;`, which this file's u8[8] declaration of it rules out. */
/* Task of the scene for the player: places, moves and turns them, opens messages 8, 0xB, 0xD and 0x17, and trades
   flags 0x60A to 0x60D with the actors' tasks.
   The equal arms of `if (event != NULL)` leave no code. They stand in for a plain `extern s32 Moji_flag;`,
   which this file's u8[8] declaration of it rules out. */
void Scene0E_player_task(void *arg) {
#define event ((Event_80104774 *)arg)
#define TEXT_FLAGS_80104774 (*(s32 *)Moji_flag)
    void Sce_cue_next();
    void Pl_place_move_by_heading();
    void Vec_fixed_to_short();
    s32 Sce_flag_off();
    void Sce_flag_on();
    Player_80104774 *player = (Player_80104774 *)&Player_work;

    switch (*(s8 *)&event->state) {
    case 0:
        event->state++;
    case 1:
        player->routine = 3;
        player->step = 1;
        player->fixed[0] = 0x16020000;
        player->fixed[1] = 0xFFFF0000;
        player->fixed[2] = 0xF9C10000;
        player->bits |= 0x10;
        Vec_fixed_to_short(player->fixed, player->pos);
        player->rot[1] = 0x800;
        player->rot[0] = 0;
        player->rot[2] = 0;
        player->action = 0x30;
        event->state++;
        break;
    case 2:
        if (Sce_flag_test(0x60A)) {
            Sce_flag_off(0x60A);
            player->action = 0xC;
            event->timer = 0xC;
            event->state++;
        }
        break;
    case 3:
        if (--event->timer == 0) {
            player->action = 0x30;
            MojiTaskExec2(0, 8);
            event->state++;
        }
        Pl_place_move_by_heading(player, 0x50, 0, 0);
        break;
    case 4:
        if (TEXT_FLAGS_80104774 & 0x200000) {
            if (event != NULL) {
                player->action = 0x32;
            } else {
                player->action = 0x32;
            }
        }
        if (!(TEXT_FLAGS_80104774 & 0x8000000) && player->animEnd < 0) {
            Sce_cue_next();
            event->state++;
        }
        break;
    case 5:
        player->fixed[0] = 0x16020000;
        player->fixed[1] = 0xFFFF0000;
        player->fixed[2] = 0xFA610000;
        Vec_fixed_to_short(player->fixed, player->pos);
        player->rot[1] = 0x6D0;
        Sce_flag_on(0x60B);
        Sce_flag_on(0x60D);
        event->state++;
        break;
    case 6:
        if (Sce_flag_test(0x60A)) {
            Sce_flag_off(0x60A);
            MojiTaskExec2(0, 0xB);
            event->state++;
        }
        break;
    case 7:
        if (TEXT_FLAGS_80104774 & 0x200000) {
            if (event != NULL) {
                player->action = 0x32;
            } else {
                player->action = 0x32;
            }
        }
        if (!(TEXT_FLAGS_80104774 & 0x8000000)) {
            Sce_flag_on(0x60C);
            event->state++;
        }
        break;
    case 8:
        if (Sce_flag_test(0x60A)) {
            Sce_flag_off(0x60A);
            MojiTaskExec2(0, 0xD);
            event->state++;
        }
        break;
    case 9:
        if (TEXT_FLAGS_80104774 & 0x200000) {
            if (event != NULL) {
                player->action = 0x32;
            } else {
                player->action = 0x32;
            }
        }
        if (!(TEXT_FLAGS_80104774 & 0x8000000)) {
            Sce_flag_on(0x60B);
            event->state++;
        }
        break;
    case 10:
        if (Sce_flag_test(0x60A)) {
            Sce_flag_off(0x60A);
            MojiTaskExec2(0, 0x17);
            event->state++;
        }
        break;
    case 11:
        if (TEXT_FLAGS_80104774 & 0x200000) {
            if (event != NULL) {
                player->action = 0x32;
            } else {
                player->action = 0x32;
            }
        }
        if (!(TEXT_FLAGS_80104774 & 0x8000000)) {
            Sce_flag_on(0x60B);
            event->state++;
        }
        break;
    case 12:
        if (Sce_flag_test(0x60A)) {
            player->action = 0xD;
            event->timer = 0xC;
            Sce_flag_off(0x60A);
            event->state++;
        }
        break;
    case 13:
        if (--event->timer != 0) {
            player->rot[1] = (player->rot[1] - 0x30) & 0xFFF;
            break;
        }
        Sce_flag_on(0x60B);
        player->action = 1;
        event->timer = 0x6C;
        event->state++;
        Sce_flag_on(0x60C);
        Sce_flag_on(0x60D);
    case 14:
        if (--event->timer != 0) {
            Pl_place_move_by_heading(player, 0x200, 0, 0);
            break;
        }
        event->timer = 0x5A;
        event->state++;
    case 15:
        if (--event->timer == 0) {
            event->state++;
        } else {
            player->rot[1] = (player->rot[1] + 0xA) & 0xFFF;
            Pl_place_move_by_heading(player, 0x200, 0, 0);
        }
        break;
    case 16:
        break;
    }
#undef event
#undef TEXT_FLAGS_80104774
}

typedef struct {
    u8 pad0[9];
    u8 step;
    s16 timer;
    u8 padC[0x56 - 0xC];
    s16 angle;
} Person_80104BD0;
typedef struct { u8 pad0[2]; s8 step; } Script_80104BD0;

/* Task of the scene for the slot 0 actor: on its flags sets the actor's action (byte 9) and opens messages
   6, 0x16, 0x18 and 0x19, answering the other tasks with flags 0x60A, 0x60C and 0x60D. */
void Scene0E_actor0_task(void *arg) {
#define TALKING (*(s32 *)Moji_flag & 0x8000000)
    extern u8 *Sce_actor_set_slot_tbl[];
    s32 Sce_flag_off(s32);
    void Sce_flag_on(s32);
    void Sce_cue_next();
    Script_80104BD0 *script = arg;
    Person_80104BD0 *person = (Person_80104BD0 *)Sce_actor_set_slot_tbl[0];

    switch (script->step) {
    case 0:
        if (Sce_flag_test(0x60B)) {
            person->step = 1;
            person->timer = 0;
            Sce_flag_off(0x60B);
            MojiTaskExec2(0, 6);
            script->step++;
        }
        break;
    case 1:
        if (!TALKING) {
            person->step = 0;
            person->timer = 0;
            Sce_cue_next();
            Sce_flag_on(0x60C);
            Sce_flag_on(0x60D);
            script->step++;
        }
        break;
    case 2:
        if (Sce_flag_test(0x60B)) {
            person->angle = 0xE08;
            Sce_flag_off(0x60B);
            script->step++;
        }
        break;
    case 3:
        if (Sce_flag_test(0x60B)) {
            person->step = 4;
            person->timer = 0;
            Sce_flag_off(0x60B);
            MojiTaskExec2(0, 0x16);
            script->step++;
        }
        break;
    case 4:
        if (!TALKING) {
            person->step = 0;
            person->timer = 0;
            Sce_flag_on(0x60A);
            script->step++;
        }
        break;
    case 5:
        if (Sce_flag_test(0x60B)) {
            person->step = 2;
            person->timer = 0;
            Sce_flag_off(0x60B);
            Sce_flag_off(0x619);
            Sce_flag_off(0x61F);
            MojiTaskExec2(0, 0x18);
            script->step++;
        }
        break;
    case 6:
        if (!TALKING && Sce_flag_test(0x61F)) {
            person->step = 3;
            person->timer = 0;
            MojiTaskExec2(0, 0x19);
            Sce_flag_off(0x61F);
            script->step++;
        }
        break;
    case 7:
        if (!TALKING) {
            Sce_flag_on(0x60A);
            Sce_flag_on(0x60C);
            script->step++;
        }
        break;
    case 8:
        if (Sce_flag_test(0x60B)) {
            person->step = 5;
            person->timer = 0;
            script->step++;
        }
        break;
    case 9:
        break;
    }
#undef TALKING
}

/* Task of the scene for the slot 1 actor: each step waits for flag 0x60C or for the message to close, then sets
   the actor's action (byte 9) and turn values, and opens messages 7, 0xC and 0xE. */
void Scene0E_actor1_task(SCENE_TASK *event) {
    extern u8 *Scene0E_slot1_actor;
    s32 Sce_flag_off();
    void Sce_flag_on();
    OBJ_WORK *actor = Scene0E_slot1_actor;

    switch (event->step) {
    case 0:
        break;
    case 1:
        if (Sce_flag_test(0x60C) == 0) {
            return;
        }
        actor->act = 1;
        *(s16 *)&actor->step = 0;
        Sce_flag_off(0x60C);
        MojiTaskExec2(0, 7);
        break;
    case 2:
        if (*(s32 *)Moji_flag & 0x08000000) {
            return;
        }
        actor->act = 0;
        *(s16 *)&actor->step = 0;
        Sce_flag_on(0x60B);
        break;
    case 3:
        if (Sce_flag_test(0x60C) == 0) {
            return;
        }
        actor->act = 2;
        *(s16 *)&actor->step = 0;
        *(s16 *)&actor->xC = 0x20;
        actor->xF &= 0xFD;
        Sce_flag_off(0x60C);
        break;
    case 4:
        if (Sce_flag_test(0x60C) == 0) {
            return;
        }
        actor->act = 2;
        *(s16 *)&actor->step = 0;
        *(s16 *)&actor->xC = 0x800;
        actor->xF |= 2;
        Sce_flag_off(0x60C);
        MojiTaskExec2(0, 0xC);
        break;
    case 5:
        if (*(s32 *)Moji_flag & 0x08000000) {
            return;
        }
        actor->act = 0;
        *(s16 *)&actor->step = 0;
        Sce_flag_on(0x60A);
        break;
    case 6:
        if (Sce_flag_test(0x60C) == 0) {
            return;
        }
        actor->act = 2;
        *(s16 *)&actor->step = 0;
        *(s16 *)&actor->xC = 0x20;
        actor->xF |= 2;
        Sce_flag_off(0x60C);
        MojiTaskExec2(0, 0xE);
        break;
    case 7:
        if (*(s32 *)Moji_flag & 0x08000000) {
            return;
        }
        actor->act = 2;
        *(s16 *)&actor->step = 0;
        *(s16 *)&actor->xC = 0x20;
        actor->xF &= 0xFD;
        Sce_flag_on(0x61D);
        break;
    case 8:
    default:
        return;
    }
    event->step++;
}

typedef struct {
    u8 pad0[9];
    u8 step;
    s16 timer;
    s16 turnRate;
    u8 padE;
    u8 flags;
} Person_80104FFC;
typedef struct { u8 pad0[2]; s8 step; } Script_80104FFC;

/* Task of the scene for the slot 2 actor: sets its action and turn rate on flag 0x60D and opens messages 9, 0xA
   and 0xF. Its last step keeps setting flag 0x60F.
   The step after message 0xA tests 0x60D but clears 0x60C. */
void Scene0E_actor2_task(void *arg) {
#define TALKING (*(s32 *)Moji_flag & 0x8000000)
    extern u8 *Scene0E_slot2_actor;
    s32 Sce_flag_off(s32);
    void Sce_flag_on(s32);
    Script_80104FFC *script = arg;
    Person_80104FFC *person = (Person_80104FFC *)Scene0E_slot2_actor;

    switch (script->step) {
    case 0:
        if (Sce_flag_test(0x60D)) {
            person->step = 2;
            person->timer = 0;
            person->turnRate = 0x20;
            person->flags |= 2;
            Sce_flag_off(0x60D);
            Sce_flag_off(0x619);
            script->step++;
        }
        break;
    case 1:
        MojiTaskExec2(0, 9);
        script->step++;
    case 2:
        if (!TALKING) {
            person->step = 0;
            person->timer = 0;
            Sce_flag_on(0x60A);
            script->step++;
        }
        break;
    case 3:
        if (Sce_flag_test(0x60D)) {
            person->step = 2;
            person->timer = 0;
            person->turnRate = 0x800;
            person->flags |= 2;
            Sce_flag_off(0x60D);
            MojiTaskExec2(0, 0xA);
            script->step++;
        }
        break;
    case 4:
        if (!TALKING) {
            person->step = 0;
            person->timer = 0;
            Sce_flag_on(0x60A);
            script->step++;
        }
        break;
    case 5:
        if (Sce_flag_test(0x60D)) {
            person->step = 2;
            person->timer = 0;
            person->turnRate = 0x20;
            person->flags &= 0xFD;
            Sce_flag_off(0x60C);
            script->step++;
        }
        break;
    case 6:
        if (!TALKING && Sce_flag_test(0x61D)) {
            person->step = 2;
            person->timer = 0;
            person->turnRate = 0x20;
            person->flags |= 2;
            Sce_flag_off(0x61D);
            MojiTaskExec2(0, 0xF);
            script->step++;
        }
        break;
    case 7:
        if (!TALKING) {
            person->step = 0;
            person->timer = 0;
            Sce_flag_on(0x60F);
        }
        break;
    }
#undef TALKING
}

#ifndef STAGE_TASK_SLOT_H
#define STAGE_TASK_SLOT_H
typedef struct StageTaskSlot {
    u8 flags;
    u8 pad01[3];
    void (*run)(struct StageTaskSlot *);
    u8 pad08[4];
} StageTaskSlot;
#endif

/* Scene event: runs the routine for the current step, then every task slot that is in use, then turns story
 * flags 0x619 to 0x61C off. */
void Scene0C_main(SCENE_WORK *scene) {
    StageTaskSlot *slot;

    Scene0C_step_tbl[scene->step]();
    for (slot = Sce_task_slots; slot < Sce_task_slots + 8; slot++) {
        if (slot->flags & 1) {
            slot->run(slot);
        }
    }
    Sce_flag_off(0x619);
    Sce_flag_off(0x61A);
    Sce_flag_off(0x61B);
    Sce_flag_off(0x61C);
}

#include "stage_scene_event_801052d8.h"

/* First routine of the scene: places the player, spawns an actor set and starts four task slots, runs the cue list and
   messages 0xF to 0x12. Skippable. At the end it removes the set, spawns the next one, releases the player and
   sets story flag 5. */
void Scene0C_step0(void *arg) {
#define event ((SceneEvent_801052D8 *)arg)
#define MESSAGE_SHOWN (*(s32 *)Moji_flag & 0x8000000)
    extern s8 Game_routine_step;
    extern s16 Sound_cd_volume;
    extern u8 Scene0C_cue_tbl[];
    extern u8 Scene0C_camera_script[];
    void MojiTaskKill();
    void Sound_effect_off_all();
    s32 Sce_skip_check();
    void Talk_reset();
    s32 Pl_control_take_try();
    s32 Sce_flag_off(s32);
    void Sce_flag_on(s32);
    void Vec_fixed_to_short(void *, void *);
    void Sce_actor_set_spawn(s8 set);
    void Sce_actor_set_remove(void);
    void Sce_task_start(u8 arg0, u8 arg1);
    void Sce_task_stop(s32 arg0);
    void Sce_task_clear(void);
    ScenePlayer_801052D8 *player = (ScenePlayer_801052D8 *)&Player_work;

    switch (event->step) {
    case 0:
        if (!Pl_control_take_try(player)) {
            break;
        }
        Sound_fade_request(0x10);
        Sce_cue_reset();
        Sce_camera_start(0, 0, 0);
        Sce_camera_script = (void *)Scene0C_camera_script;
        event->script = (SceneStep_801052D8 *)Scene0C_cue_tbl;
        event->step++;
        Sound_cd_volume = 0x64;
    case 1:
        player->routine = 3;
        player->step = 1;
        player->spotX = 0x16160000;
        player->spotY = 0xFFFF0000;
        player->spotZ = 0xFA800000;
        player->xBD |= 0x10;
        Vec_fixed_to_short(&player->spotX, player->x438);
        player->rotX = 0;
        player->rotY = 0x494;
        player->rotZ = 0;
        player->x448 = 0x30;
        Sce_actor_set_spawn(0);
        Sce_task_clear();
        Sce_task_start(0, 0);
        Sce_task_start(1, 1);
        Sce_task_start(2, 2);
        Sce_task_start(3, 3);
        Sce_flag_off(0x606);
        Sce_flag_off(0x607);
        Sce_flag_off(0x608);
        Sce_flag_off(0x609);
        event->timer = 0x1E;
        event->step++;
        break;
    case 2:
        if (Game_routine_step != 2) {
            break;
        }
        event->step++;
    case 3:
        if (--event->timer < 0) {
            event->step++;
            Sce_flag_on(0x606);
            MojiTaskExec2(0, 0xF);
        }
        break;
    case 4:
        if (!MESSAGE_SHOWN) {
            event->timer = 7;
            event->step++;
            MojiTaskExec2(0, 0x10);
            Sce_flag_on(0x606);
            Sce_flag_on(0x607);
            Sce_flag_on(0x608);
            Sce_flag_on(0x609);
        }
        break;
    case 5:
        if (--event->timer < 0) {
            event->step++;
        }
        break;
    case 6:
        if (!MESSAGE_SHOWN) {
            event->timer = 0x46;
            event->step++;
            Sce_flag_on(0x607);
            Sce_flag_on(0x608);
            Sce_flag_on(0x609);
        }
        break;
    case 7:
        if (--event->timer == 0) {
            event->step++;
            MojiTaskExec2(0, 0x11);
        }
        break;
    case 8:
        if (!MESSAGE_SHOWN) {
            event->step++;
            MojiTaskExec2(0, 0x12);
            Sce_flag_on(0x606);
            Sce_flag_on(0x60E);
        }
        break;
    case 9:
        if (!MESSAGE_SHOWN) {
            event->timer = 0x88;
            event->step++;
        }
        break;
    case 10:
        if (Sound_fade_bits == 0) {
            if (--event->timer < 0) {
                Sce_task_stop(0);
                Sce_task_stop(1);
                Sce_task_stop(2);
                Sce_task_stop(3);
                Pl_control_return(player);
                event->active = 0;
                Camera_mode = 1;
                Sce_actor_set_remove();
                Sce_actor_set_spawn(1);
                Sce_flag_on(5);
                Sound_fade_request(0x20);
                Sound_cd_volume = 0x7F;
            }
        }
        break;
    }
    if (event->step != 0 && event->step < 10) {
        if (event->script->opcode != 0xFF) {
            event->script->run(event);
        }
    }
    if (event->step >= 3 && Sce_skip_check()) {
        MojiTaskKill();
        Talk_reset();
        Cd_xa_control(0, 1, 0);
        Sound_effect_off_all();
        event->step = 10;
        event->timer = 0;
        Sce_task_clear();
    }
#undef event
#undef MESSAGE_SHOWN
}

extern u8 *Sce_actor_set_slot_tbl[];
s32 Sce_flag_off(s32);
s32 Sce_flag_test(s32);

/* Task of the scene for the slot 0 actor: each time flag 0x606 is raised, clears it and gives the actor the next
   action in the order 1, 0, 2, 3. */
void Scene0C_actor0_task(SCENE_TASK *work) {
    OBJ_WORK *other = Sce_actor_set_slot_tbl[0];

    switch (work->step) {
    case 0:
        if (Sce_flag_test(0x606)) {
            Sce_flag_off(0x606);
            other->act = 1;
            *(s16 *)&other->step = 0;
            work->step++;
        }
        break;
    case 1:
        if (Sce_flag_test(0x606)) {
            Sce_flag_off(0x606);
            other->act = 0;
            *(s16 *)&other->step = 0;
            work->step++;
        }
        break;
    case 2:
        if (Sce_flag_test(0x606)) {
            Sce_flag_off(0x606);
            other->act = 2;
            *(s16 *)&other->step = 0;
            work->step++;
        }
        break;
    case 3:
        if (Sce_flag_test(0x606)) {
            Sce_flag_off(0x606);
            other->act = 3;
            *(s16 *)&other->step = 0;
            work->step++;
        }
        break;
    case 4:
        break;
    }
}

extern u8 *Scene0E_slot1_actor;

/* Task of the scene for the slot 1 actor: three raises of flag 0x607 give it actions 1, 1, 2. Flag 0x61A then
   removes the actor, stops this task and sets 0x61D. */
void Scene0C_actor1_task(SCENE_TASK *work) {
    OBJ_WORK *partner = Scene0E_slot1_actor;
    void Sce_actor_set_remove_one2();
    void Sce_task_stop();
    void Sce_flag_on();

    switch (work->step) {
    case 0:
        if (Sce_flag_test(0x607)) {
            Sce_flag_off(0x607);
            partner->act = 1;
            *(s16 *)&partner->step = 0;
            work->step++;
        }
        break;
    case 1:
        if (Sce_flag_test(0x607)) {
            Sce_flag_off(0x607);
            partner->act = 1;
            *(s16 *)&partner->step = 0;
            work->step++;
        }
        break;
    case 2:
        if (Sce_flag_test(0x607)) {
            Sce_flag_off(0x607);
            partner->act = 2;
            *(s16 *)&partner->step = 0;
            work->step++;
        }
        break;
    case 3:
        if (Sce_flag_test(0x61A)) {
            Sce_actor_set_remove_one2(1);
            Sce_task_stop(1);
            Sce_flag_on(0x61D);
        }
        break;
    }
}

extern u8 *Scene0E_slot2_actor;

/* Task of the scene for the slot 2 actor: raises of flag 0x608 and timed waits give it actions 1, 1, 2, 3 (3 is
   left out if flag 0x60E comes first). Flag 0x61B then gives it action 0. */
void Scene0C_actor2_task(SCENE_TASK *work) {
    OBJ_WORK *partner = Scene0E_slot2_actor;

    switch (work->step) {
    case 0:
        if (Sce_flag_test(0x608)) {
            Sce_flag_off(0x608);
            partner->act = 1;
            *(s16 *)&partner->step = 0;
            work->step++;
        }
        break;
    case 1:
        if (Sce_flag_test(0x608)) {
            Sce_flag_off(0x608);
            partner->act = 1;
            *(s16 *)&partner->step = 0;
            work->step++;
        }
        break;
    case 2:
        if (Sce_flag_test(0x608)) {
            Sce_flag_off(0x608);
            work->timer = 0x3C;
            work->step++;
        }
        break;
    case 3:
        if (--work->timer == 0) {
            partner->act = 2;
            *(s16 *)&partner->step = 0;
            work->timer = 0xF0;
            work->step++;
        }
        break;
    case 4:
        if (--work->timer == 0) {
            partner->act = 3;
            *(s16 *)&partner->step = 0;
            work->step++;
        } else if (Sce_flag_test(0x60E)) {
            work->step++;
        }
        break;
    case 5:
        if (Sce_flag_test(0x61B)) {
            partner->act = 0;
            *(s16 *)&partner->step = 0;
            work->step++;
        }
        break;
    case 6:
        break;
    }
}

extern u8 *Scene0E_slot3_actor;

/* Task of the scene for the slot 3 actor: raises of flag 0x609 and a wait give it actions 1, 1, 2. Flag 0x61C
   then removes the actor, stops this task and sets 0x61E. */
void Scene0C_actor3_task(SCENE_TASK *work) {
    OBJ_WORK *partner = Scene0E_slot3_actor;
    void Sce_actor_set_remove_one2();
    void Sce_task_stop();
    void Sce_flag_on();

    switch (work->step) {
    case 0:
        if (Sce_flag_test(0x609)) {
            Sce_flag_off(0x609);
            partner->act = 1;
            *(s16 *)&partner->step = 0;
            work->step++;
        }
        break;
    case 1:
        if (Sce_flag_test(0x609)) {
            Sce_flag_off(0x609);
            partner->act = 1;
            *(s16 *)&partner->step = 0;
            work->step++;
        }
        break;
    case 2:
        if (Sce_flag_test(0x609)) {
            Sce_flag_off(0x609);
            work->timer = 0x1E;
            work->step++;
        }
        break;
    case 3:
        if (--work->timer == 0) {
            partner->act = 2;
            *(s16 *)&partner->step = 0;
            work->step++;
        }
    case 4:
        if (Sce_flag_test(0x61C)) {
            Sce_actor_set_remove_one2(3);
            Sce_task_stop(3);
            Sce_flag_on(0x61E);
        }
        break;
    }
}

void Sce_camera_move();
void Sce_cue_update();

/* A cue routine that only keeps the scene going: runs the scene's camera
   script for this frame, then advances the cue clocks. */
void Scene0C_cue_camera_step(void) {
    Sce_camera_move();
    Sce_cue_update();
}

#include "stage_st03_model_set.h"
extern u8 *Scene_actors[];
extern u32 Sce_actor_set_live_bits;
extern St03ModelSet Sce_actor_set_tbl[];
extern u8 *Sce_actor_set_slot_tbl[];

/* Spawns every actor of one set for a scene, keeps a pointer to each by its scene slot, clears bit
 * 0x20 of its byte 6 and marks the slot in a bit mask of actors to remove later. */
void Sce_actor_set_spawn(s8 set) {
    St03ModelSet *list;
    s16 i;
    s32 id;
    u8 *actor;

    list = &Sce_actor_set_tbl[set];
    Sce_actor_set_live_bits = 0;
    for (i = 0; i < list->count; i++) {
        id = list->entries[i].id;
        Sce_actor_spawn(&list->entries[i]);
        actor = Sce_actor_set_slot_tbl[id] = Scene_actors[id];
        actor[6] &= 0xDF;
        Sce_actor_set_live_bits |= 0x80000000 >> id;
    }
}

extern u32 Sce_actor_set_live_bits;
extern u8 *Sce_actor_set_slot_tbl[];
s32 Obj_class_from_id(u8);
typedef void (*QueuedFn_80103BA0)(u8 *);

/* Removes every actor still marked in the mask: sets mode 2 and runs the object's own routine, for
 * the actor and shot pools. */
void Sce_actor_set_remove(void) {
    s32 i;
    u8 *obj;
    s32 pool_class;

    for (i = 0; Sce_actor_set_live_bits != 0; i++) {
        if (Sce_actor_set_live_bits & (0x80000000 >> i)) {
            obj = Sce_actor_set_slot_tbl[i];
            pool_class = Obj_class_from_id(obj[1]);
            switch (pool_class) {
            case 0x20:
                obj[8] = 2;
                (*(QueuedFn_80103BA0 ***)0x1F800058)[obj[2]][obj[4]](obj);
                break;
            case 0x60:
                obj[8] = 2;
                (*(QueuedFn_80103BA0 **)0x1F800060)[obj[2]](obj);
                break;
            }
            Sce_actor_set_live_bits &= ~(0x80000000 >> i);
        }
    }
}

/* Removes actor n of the spawned set if its bit is still set: puts the object in mode 2 and runs its
   own routine once, for an actor or a shot. */
extern void Sce_actor_set_remove_one2(n) s8 n; {
    u8 *obj;

    if (Sce_actor_set_live_bits & (0x80000000U >> n)) {
        obj = Sce_actor_set_slot_tbl[n];
        switch (((s32 (*)(u8))Obj_class_from_id)(obj[1])) {
        case 0x20:
            obj[8] = 2;
            (*(void (****)())0x1F800058)[obj[2]][obj[4]](obj);
            break;
        case 0x60:
            obj[8] = 2;
            (*(void (***)())0x1F800060)[obj[2]](obj);
            break;
        }
        Sce_actor_set_live_bits &= ~(0x80000000U >> n);
    }
}

/* Removes the marked actor in one scene slot (mode 2 and its own routine) and clears its mark. Does
 * nothing for a slot that is not marked. */
void Sce_actor_set_remove_one(slot) s8 slot; {
    u8 *obj;

    if (Sce_actor_set_live_bits & (0x80000000U >> slot)) {
        obj = Sce_actor_set_slot_tbl[slot];
        switch (((s32 (*)(u8))Obj_class_from_id)(obj[1])) {
        case 0x20:
            obj[8] = 2;
            (*(void (****)())0x1F800058)[obj[2]][obj[4]](obj);
            break;
        case 0x60:
            obj[8] = 2;
            (*(void (***)())0x1F800060)[obj[2]](obj);
            break;
        }
        Sce_actor_set_live_bits &= ~(0x80000000U >> slot);
    }
}

extern s32 Sce_task_routine_tbl[];
/* Starts a scene task slot on a routine of the stage's task table, from its first step. */
void Sce_task_start(u8 slotNo, u8 routineNo) {
    StageTaskSlot *slot = &Sce_task_slots[slotNo];

    slot->flags = 1;
    slot->pad01[1] = 0;
    slot->pad01[2] = 0;
    slot->run = *(void **)&Sce_task_routine_tbl[routineNo];
}

/* Stops a scene task slot. */
void Sce_task_stop(s32 slotNo) {
    Sce_task_slots[slotNo & 0xFF].flags = 0;
}

#ifndef STAGE_TASK_SLOT_H
#define STAGE_TASK_SLOT_H
typedef struct StageTaskSlot {
    u8 flags;
    u8 pad01[3];
    void (*run)(struct StageTaskSlot *);
    u8 pad08[4];
} StageTaskSlot;
#endif

/* Empties the eight scene task slots and writes each one's number in it. The store after the loop is the
   original's: it clears one byte just past the last slot. The do/while(0) is there for the match. */
void Sce_task_clear(void) {
    s32 i = 0;
    StageTaskSlot *slot = Sce_task_slots;

    for (; i < 8; i++) {
        slot->flags = 0;
        slot->pad01[0] = i;
        slot->pad01[1] = 0;
        slot->pad01[2] = 0;
        slot++;
    }
    do { slot->flags = 0; } while (0);
}

RODATA_FILE(01);
#include "stage_scene_camera_801060d4.h"

/* Scene 0x50: places the player, aims the scripted camera and shows messages 0x2F and 0x31. Then the player
 * is free while the camera follows, until something else sets step 7: message 0x35, then stage 8 area 2. */
void Scene50_main(u8 *event) {
#define MESSAGE_SHOWN (*(s32 *)Moji_flag & 0x8000000)
    extern u8 Sce_camera_work[];
    extern s16 Player_heading;
    extern s32 Player_pos_fixed;
    extern s32 Player_pos_fixed_y;
    extern s32 Player_pos_fixed_z;
    extern s8 Scene50_random_no;
    s32 Pl_control_take_try();
    void Sce_flag_on(s32);
    s32 rsin(s32);
    s32 rcos(s32);
    SceneCamera_801060D4 *camera = (SceneCamera_801060D4 *)Sce_camera_work;
    u16 angle;

    switch (event[4]) {
    case 0:
        Sce_flag_on(0x7E0);
        event[4]++;
        break;
    case 1:
        if (Pl_control_take_try(&Player_work)) {
            Player_mode = 3;
            Player_action = 1;
            Player_place_x = 0x400;
            Player_place_y = -1;
            Player_place_z = 0x1D1F;
            Player_place_x_fixed = 0x4000000;
            Player_place_y_fixed = 0xFFFF0000;
            Player_place_z_fixed = 0x1D1F0000;
            Player_place_rot_x = 0;
            Player_place_heading = 0;
            Player_place_rot_z = 0;
            Player_place_anim = 0;
            Player_status_flag |= 0x10;
            Sce_camera_start(0, 0, 0);
            angle = Player_heading;
            angle += 0x800;
            angle &= 0xFFF;
            camera->turn = (Player_heading + 0x800) << 16;
            camera->x = Player_place_x_fixed - rsin(angle) * 0x3840;
            camera->z = Player_place_z_fixed - rcos(angle) * 0x3840;
            camera->y = Player_place_y_fixed - 0x2BC0000;
            camera->tilt = 0x800000;
            camera->distance = 0x2000000;
            event[4]++;
        }
        break;
    case 2:
        if (Screen_fade_state == 0) {
            event[4]++;
        }
        break;
    case 3:
        MojiTaskExec2(0, 0x2F);
        event[4]++;
        break;
    case 4:
        if (!MESSAGE_SHOWN) {
            MojiTaskExec2(0, 0x31);
            event[4]++;
        }
        break;
    case 5:
        if (!MESSAGE_SHOWN) {
            Pl_control_return(&Player_work);
            Scene50_random_no = rand() % 24;
            event[4]++;
        }
        break;
    case 6:
        angle = ((Facing_801060D4 *)&Player_heading)->angle;
        angle += 0x800;
        angle &= 0xFFF;
        camera->turn = (((Facing_801060D4 *)&Player_heading)->angle + 0x800) << 16;
        camera->x = Player_pos_fixed - rsin(angle) * 0x3840;
        camera->z = Player_pos_fixed_z - rcos(angle) * 0x3840;
        camera->y = Player_pos_fixed_y - 0x2BC0000;
        break;
    case 7:
        if (Pl_control_take_try(&Player_work)) {
            MojiTaskExec2(0, 0x35);
            event[4]++;
        }
        break;
    case 8:
        if (!MESSAGE_SHOWN) {
            Area_change_state = 1;
            Area_change_stage_no = 8;
            Area_change_area_no = 2;
            Area_change_pos = -0x21;
            Area_change_pos_y = -0x41;
            Area_change_pos_z = 0x20F;
            Area_change_heading = 0x800;
            Area_change_pos_from_list = 0;
            Area_change_fade_out = 0xA;
            Area_change_fade_in = 2;
            event[4]++;
        }
        break;
    case 9:
        if (((Request_801060D4 *)&Area_change_state)->mode == 2) {
            ((Request_801060D4 *)&Area_change_state)->mode++;
            Sce_flag_off(0x7E0);
            Sce_flag_off(0x208);
            Pl_control_return(&Player_work);
            Camera_mode = 1;
            Camera_reset();
            event[0] = 0;
        }
        break;
    }
#undef MESSAGE_SHOWN
}

/* Does nothing. */
void St05_empty_1(EVE_WORK *work) {
}

/* Does nothing. */
void St05_empty_2(EVE_WORK *work) {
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

/* Runs the routine of the scene's current cue, unless its shot byte is 0xFF (the end of the cue list). */
void Scene_cue_routine_run_unused(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

s32 Screen_fade_start(s32);

/* Scene 0x52: fades out, asks for stage 0xF area 1 and ends. */
void Scene52_main(SCENE_WORK *scene) {
    switch (scene->step) {
    case 0:
        Screen_fade_start(0xA);
        scene->step++;
        break;
    case 1:
        if (Screen_fade_state == 0) {
            scene->step++;
        }
        break;
    case 2:
        Area_change_state = 2;
        Area_change_stage_no = 0xF;
        Area_change_area_no = 1;
        Area_change_pos = -0x40;
        Area_change_pos_y = -1;
        Area_change_pos_z = 0xD0;
        Area_change_heading = 0x400;
        Area_change_pos_from_list = 0;
        Area_change_fade_out = 0xFF;
        Area_change_fade_in = 2;
        scene->active = 0;
        break;
    }
}

void Sce_cue_next();
/* Cue routine. Shows message 0x78; once it is gone, starts fade 9, forbids skipping and goes to the next
 * cue. */
void Scene58_cue_message(SCENE_WORK *scene) {
    if (scene->cue_time == 0) {
        MojiTaskExec2(0, 0x78);
    }
    if (!(*(s32 *)Moji_flag & 0x08000000)) {
        Screen_fade_start((s32)9);
        scene->xA = 0;
        Sce_cue_next();
    }
}

s32 Screen_fade_start(s32);
s32 Sce_camera_start(s32, s32, s32);
s32 Sce_actor_spawn(void *);
void Sce_cue_next();
extern s16 Screen_fade_state;
extern s32 Player_place_x_fixed;
extern s32 Player_place_y_fixed;
extern s32 Player_place_z_fixed;
extern s16 Player_place_x;
extern s16 Player_place_y;
extern s16 Player_place_z;
extern s16 Player_place_heading;
extern s32 Scene58_cue_view_start_spawn;
extern s32 Scene58_camera_script;

/* Cue routine. When the fade is done: spawns the actor, places the player, starts the camera script, fades
 * in and goes to the next cue. */
void Scene58_cue_view_start(SCENE_WORK *scene) {
    if (Screen_fade_state == 0) {
        Sce_actor_spawn(&Scene58_cue_view_start_spawn);
        Player_place_x = -0x100;
        Player_place_y = -1;
        Player_place_z = 0xB00;
        Player_place_x_fixed = 0xFF000000;
        Player_place_y_fixed = 0xFFFF0000;
        Player_place_z_fixed = 0x0B000000;
        Player_place_heading = 0x200;
        scene->x7 = 1;
        Sce_camera_start(0, 0, 0);
        Sce_camera_script = &Scene58_camera_script;
        Screen_fade_start(1);
        Sce_cue_next();
    }
}

void Sce_cue_next();

/* Cue routine. When the fade is done, allows the scene to be skipped and goes to the next cue. */
void Sce_cue_skip_allow(SCENE_WORK *scene) {
    if (Screen_fade_state == 0) {
        scene->xA = 1;
        Sce_cue_next();
    }
}

void Sce_cue_next();

/* Cue routine. At frame 1 shows message 0x79 and sets bytes 0xE and 0xD of the slot 0 actor; at frame 0x3D
 * goes to the next cue. */
void Scene58_cue_actor_message(SCENE_WORK *scene) {
    if (scene->cue_time == 1) {
        MojiTaskExec2(0, 0x79);
        ((OBJ_WORK *)scene->actors[0])->xE = 8;
        ((OBJ_WORK *)scene->actors[0])->xD = 1;
    }
    if (scene->cue_time == 0x3D) {
        Sce_cue_next();
    }
}

/* Cue routine. Once no message is up and 0xB6 frames have passed: fade 9, forbids skipping, next cue. */
void Scene58_cue_end(SCENE_WORK *scene) {
    if (!(*(s32 *)Moji_flag & 0x08000000) && scene->cue_time >= 0xB6) {
        Screen_fade_start(9);
        scene->xA = 0;
        Sce_cue_next();
    }
}

/* Does nothing. */
void Scene58_cue_empty_unused(EVE_WORK *work) {
}

s32 Obj_work_flag_change(s32, s32);
s32 Sce_flag_off(s32);
extern s32 Scene58_cue_tbl;

/* Sets up scene 0x58: the cue list, its counters, Obj_work_flag_change(0x56, 5) and story flag 0x246 off. */
void Scene58_cue_start(SCENE_WORK *scene) {
    scene->cue = &Scene58_cue_tbl;
    scene->xB = 0;
    scene->xA = 0;
    scene->timer = 0;
    scene->x7 = 0;
    scene->xA = 0;
    Obj_work_flag_change(0x56, 5);
    Sce_flag_off(0x246);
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

/* Calls the routine of the scene's current cue with the scene work, unless the shot number is 0xFF (the
   end of the cue list). The names `routine` and `funcs->act` stand for scene +8 (shot) and the cue's
   routine at +4. */
s32 Scene58_cue_run(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

/* Scene 0x58: holds the player still, runs its cue list behind fades, lets a button skip it when allowed,
 * then frees the slot 0 actor, restores objects and camera, records deed 0xF and gives control back. */
void Scene58_main(SCENE_WORK *scene) {
    u8 *player = (u8 *)&Player_work;
    s32 Sce_skip_check();
    s32 Scene58_cue_run();
    void Sce_karma_add();
    s32 Moji_task_kill();

    switch (scene->step) {
    case 0:
        Scene58_cue_start(scene);
        scene->step++;
        break;
    case 1:
        if (Pl_control_take_try((struct PL_WORK2 *)player) != 0) {
            Player_mode = 3;
            Player_action = 0;
            ((PLAYER_WORK *)player)->script_anim = 0x30;
            scene->step++;
            Screen_fade_start(1);
        }
        break;
    case 2:
        if (Screen_fade_state == 0) {
            scene->step++;
        }
        break;
    case 3:
        if (scene->shot == 0xFF) {
            scene->step++;
        } else if (Sce_skip_check() != 0 && scene->xA == 1 && Screen_fade_state == 0) {
            Moji_task_kill(0);
            Screen_fade_start(9);
            scene->step++;
        } else {
            Scene58_cue_run(scene);
            if (scene->x7 != 0) {
                Sce_camera_move();
            }
            Sce_cue_update();
        }
        break;
    case 4:
        if (Screen_fade_state == 0) {
            Screen_fade_start(1);
            Camera_mode = 1;
            Camera_reset();
            scene->step++;
            Actor_free((void *)scene->actors[0]);
            Obj_work_flag_change(0x56, 0xA);
            Sce_karma_add(0xF);
            Camera_reset();
        }
        break;
    case 5:
        if (Screen_fade_state == 0) {
            Pl_control_return(&Player_work);
            scene->active = 0;
        }
        break;
    }
}

extern u8 St05_exit_list_tbl[];
extern u8 St05_exit_lock_tbl[];
extern s8 Game_story_phase;
extern s32 Sce_area_step;
void Sce_exit_lock_set_list(u8 *, u8 *);
void Map_spot_block_model_set(void);

/* Sets the exit locks for the story phase (phase 0 with flag 1 or 2 uses another list), swaps a map block in
 * area 0 of phases 9 and 10, and resets the area routine's step. */
void St05_exit_locks_set(void) {
    u8 *exits = St05_exit_list_tbl;
    s8 *phase = &Game_story_phase;

    Sce_exit_lock_set_list(exits, St05_exit_lock_tbl + *phase * 8);
    if (*phase == 0) {
        if (Sce_flag_test(1) != 0) {
            Sce_exit_lock_set_list(exits, St05_exit_lock_tbl + 0x68);
        } else if (Sce_flag_test(2) != 0) {
            Sce_exit_lock_set_list(exits, St05_exit_lock_tbl + 0x60);
        }
    }
    if ((u8)(*(u8 *)&Game_story_phase - 9) < 2 && Game_area_no == 0) {
        Map_spot_block_model_set();
    }
    Sce_area_step = 0;
}

extern u8 Sce_area_work[];
extern s32 *Stage_area_phase_tbl[];
extern void (*Stage_area_prep_tbl[])(void *);
extern void Sce_flag_on(s32);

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

extern u8 flag80106CCC[] asm("Scene_step");
extern void sound80106CCC(s32) asm("Sce_event_start");
extern void Sce_actor_set_remove_one2(s32);
extern s32 Small_obj32_spawn_try(void);
extern u8 St05_area0_lock_tbl[];

/* Area routine; byte 4 of the record is its step. By story flags it starts scene 0x50
 * or 0xC or loads a set of scene actors, or spawns the actor pair and then waits for
 * flag 0x641 or 0x642, on which it starts scene 5 and sets flag 1. */
void St05_area0_phase0_run(u8 *event) {
    switch (event[4]) {
    case 0:
        if (!(Small_obj32_spawn_try() & 0xFF)) {
            if (Sce_flag_test(0x208)) {
                sound80106CCC(0x50);
            } else if (Sce_flag_test(2)) {
                Sce_actor_set_spawn(2);
                if (Sce_flag_test(1)) {
                    Sce_actor_set_remove_one2(1);
                    Sce_actor_set_remove_one2(2);
                } else {
                    St05_area0_actors_spawn();
                    event[4] = 1;
                    break;
                }
            } else {
                if (!Sce_flag_test(5)) {
                    goto clear;
                }
                Sce_actor_set_spawn(1);
            }
        }
        event[4] = 0xFF;
        break;
    clear:
        sound80106CCC(0xC);
        flag80106CCC[0] = 0;
        event[4] = 0xFF;
        break;
    case 1:
        if (Sce_flag_test(0x641) || Sce_flag_test(0x642)) {
            sound80106CCC(5);
            Sce_flag_on(1);
            Sce_exit_lock_set_list(St05_exit_list_tbl, St05_area0_lock_tbl);
            event[4] = 0xFF;
            Sce_actor_set_remove_one2(1);
            Sce_actor_set_remove_one2(2);
        }
        break;
    case 2:
        break;
    }
}

/* Area routine of a story event, step in byte 4: starts scene 0xE, locks exits and
 * spawns two actors of kind 0x32; flag 0x611 starts the scene again, flag 0x620 scene 6
 * and flag 0x660 scene 7, after which flag 0x59 marks the event as over. */
void St05_area1_phase0_run(u8 *event) {
    extern u8 Scene_step;
    extern u8 St05_exit_list_tbl[];
    extern u8 St05_area1_start_lock_tbl[];
    extern u8 St05_area1_end_lock_tbl[];
    extern s32 St05_area1_block_pos;
    s32 Map_cell_get(void *);
    void Sce_event_start(s32);
    void Sce_exit_lock_set_list(u8 *, u8 *);
    void Actor32_pair_spawn(void);
    void Sce_flag_on(s32);

    switch (event[4]) {
    case 0:
        Map_block_model_set(Map_cell_get(&St05_area1_block_pos), 0xB0E00);
        if (Sce_flag_test(0x59) != 0) {
            event[4] = 5;
        } else if (Sce_flag_test(9) != 0) {
            event[4] = 3;
        } else {
            Sce_event_start(0xE);
            Sce_exit_lock_set_list(St05_exit_list_tbl, St05_area1_start_lock_tbl);
            Scene_step = 1;
            Actor32_pair_spawn();
            event[4]++;
        }
        break;
    case 1:
        if (Sce_flag_test(0x611) != 0) {
            Sce_event_start(0xE);
            Scene_step = 2;
            event[4]++;
        }
        break;
    case 2:
        if (Sce_flag_test(0x620) != 0) {
            Sce_flag_on(0x621);
            Sce_event_start(6);
            event[4]++;
        }
        break;
    case 3:
        Sce_exit_lock_set_list(St05_exit_list_tbl, St05_area1_start_lock_tbl);
        event[4]++;
        break;
    case 4:
        if (Sce_flag_test(0x660) != 0) {
            Sce_flag_on(0x59);
            Sce_event_start(7);
            event[4]++;
        }
        break;
    case 5:
        Sce_actor_set_spawn(6);
        Sce_exit_lock_set_list(St05_exit_list_tbl, St05_area1_end_lock_tbl);
        event[4] = 0xFF;
        break;
    case 0xFF:
        break;
    }
}

/* Area routine: loads scene actor set 7 once. */
void St05_area2_phase0_run(EVE_WORK *event) {
    if (event->step == 0) {
        Sce_actor_set_spawn(7);
        event->step = 0xFF;
    }
}

s32 Map_cell_attr_get(void *);
void Sce_actor_set_remove_one2(s32);
s32 Small_obj32_spawn_try();
extern s32 St05_area0_check_pos;

/* Area routine, run once: unless story flag 0x200 is set, loads scene actor set 8 and
 * drops its slot 3 again if the map cell at a fixed point has attribute 0x100. */
void St05_area0_phase1_run(AREA_WORK *event) {
    if (event->step == 0) {
        if (!(Small_obj32_spawn_try() & 0xFF)) {
            Sce_actor_set_spawn(8);
            if (Map_cell_attr_get(&St05_area0_check_pos) == 0x100) {
                Sce_actor_set_remove_one2(3);
            }
        }
        event->step = 0xFFU;
    }
}

/* Area routine: loads scene actor sets 7 and 24 once. */
void St05_area2_phase1_run(EVE_WORK *event) {
    if (event->step == 0) {
        Sce_actor_set_spawn(7);
        Sce_actor_set_spawn(24);
        event->step = 0xFF;
    }
}

s32 Map_cell_attr_get(void *);
void Sce_actor_set_remove_one2(s32);
s32 Small_obj32_spawn_try();

/* Area routine, run once: unless story flag 0x200 is set, loads scene actor set 9 and
 * drops its slot 7 again if the map cell at a fixed point has attribute 0x100. */
void St05_area0_phase2_run(AREA_WORK *event) {
    if (event->step == 0) {
        if (!(Small_obj32_spawn_try() & 0xFF)) {
            Sce_actor_set_spawn(9);
            if (Map_cell_attr_get(&St05_area0_check_pos) == 0x100) {
                Sce_actor_set_remove_one2(7);
            }
        }
        event->step = 0xFFU;
    }
}

/* Area routine: on its first frame spawns actor set 11, then does nothing more. */
void St05_area2_phase2_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_set_spawn(11);
        evp->step = 0xFF;
    }
}

s32 Map_cell_attr_get(void *);
void Sce_actor_set_remove_one2(s32);
s32 Small_obj32_spawn_try();

/* Area routine, run once: unless story flag 0x200 is set, loads scene actor set 9 and
 * drops its slot 7 again if the map cell at a fixed point has attribute 0x100. */
void St05_area0_phase3_run(AREA_WORK *event) {
    if (event->step == 0) {
        if (!(Small_obj32_spawn_try() & 0xFF)) {
            Sce_actor_set_spawn(9);
            if (Map_cell_attr_get(&St05_area0_check_pos) == 0x100) {
                Sce_actor_set_remove_one2(7);
            }
        }
        event->step = 0xFFU;
    }
}

/* Area routine: on its first frame spawns actor set 11, then does nothing more. */
void St05_area2_phase3_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_set_spawn(11);
        evp->step = 0xFF;
    }
}

/* Does nothing. */
void St05_area4_phase3_run(EVE_WORK *work) {
}

s32 Map_cell_attr_get(void *);
void Sce_actor_set_remove_one2(s32);
s32 Small_obj32_spawn_try();

/* Area routine, run once: unless story flag 0x200 is set, loads scene actor set 10 and
 * drops its slot 8 again if the map cell at a fixed point has attribute 0x100. */
void St05_area0_phase4_run(AREA_WORK *event) {
    if (event->step == 0) {
        if (!(Small_obj32_spawn_try() & 0xFF)) {
            Sce_actor_set_spawn(10);
            if (Map_cell_attr_get(&St05_area0_check_pos) == 0x100) {
                Sce_actor_set_remove_one2(8);
            }
        }
        event->step = 0xFFU;
    }
}

/* Area routine: on its first frame spawns actor set 12, then does nothing more. */
void St05_area2_phase4_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_set_spawn(12);
        evp->step = 0xFF;
    }
}

s32 Map_cell_attr_get(void *);
void Sce_actor_set_remove_one2(s32);
s32 Small_obj32_spawn_try();

/* Area routine, run once: unless story flag 0x200 is set, loads scene actor set 10 and
 * drops its slot 8 again if the map cell at a fixed point has attribute 0x100. */
void St05_area0_phase5_run(AREA_WORK *event) {
    if (event->step == 0) {
        if (!(Small_obj32_spawn_try() & 0xFF)) {
            Sce_actor_set_spawn(10);
            if (Map_cell_attr_get(&St05_area0_check_pos) == 0x100) {
                Sce_actor_set_remove_one2(8);
            }
        }
        event->step = 0xFFU;
    }
}

/* Area routine: loads scene actor sets 12 and 25 once. */
void St05_area2_phase5_run(EVE_WORK *event) {
    if (event->step == 0) {
        Sce_actor_set_spawn(12);
        Sce_actor_set_spawn(25);
        event->step = 0xFF;
    }
}

s32 Map_cell_attr_get(void *);
void Sce_actor_set_remove_one2(s32);
s32 Small_obj32_spawn_try();

/* Area routine, run once: unless story flag 0x200 is set, loads scene actor set 0xD and
 * drops its slot 0 again if the map cell at a fixed point has attribute 0x100. */
void St05_area0_phase6_run(AREA_WORK *event) {
    if (event->step == 0) {
        if (!(Small_obj32_spawn_try() & 0xFF)) {
            Sce_actor_set_spawn(0xD);
            if (Map_cell_attr_get(&St05_area0_check_pos) == 0x100) {
                Sce_actor_set_remove_one2(0);
            }
        }
        event->step = 0xFFU;
    }
}

/* Area routine: loads scene actor sets 14 and 25 once. */
void St05_area2_phase6_run(EVE_WORK *event) {
    if (event->step == 0) {
        Sce_actor_set_spawn(14);
        Sce_actor_set_spawn(25);
        event->step = 0xFF;
    }
}

s32 Map_cell_attr_get(void *);
void Sce_actor_set_remove_one2(s32);
s32 Small_obj32_spawn_try();

/* Area routine, run once: unless story flag 0x200 is set, loads scene actor set 0xD and
 * drops its slot 0 again if the map cell at a fixed point has attribute 0x100. */
void St05_area0_phase7_run(AREA_WORK *event) {
    if (event->step == 0) {
        if (!(Small_obj32_spawn_try() & 0xFF)) {
            Sce_actor_set_spawn(0xD);
            if (Map_cell_attr_get(&St05_area0_check_pos) == 0x100) {
                Sce_actor_set_remove_one2(0);
            }
        }
        event->step = 0xFFU;
    }
}

/* Area routine: on its first frame spawns actor set 14, then does nothing more. */
void St05_area2_phase7_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_set_spawn(14);
        evp->step = 0xFF;
    }
}

s32 Sce_flag_test(s32);
s32 Map_cell_attr_get(void *);
void Sce_actor_set_remove_one2(s32);
s32 Small_obj32_spawn_try();

/* Area routine, run once: unless story flag 0x200 is set, loads scene actor set 0xF and
 * drops its slot 0 if the map cell at a fixed point has attribute 0x100. With flag 0x209
 * set and 0x211 clear it also drops slots 5 and 6. */
void St05_area0_phase8_run(AREA_WORK *event) {
    if (event->step == 0) {
        if (!(Small_obj32_spawn_try() & 0xFF)) {
            Sce_actor_set_spawn(0xF);
            if (Map_cell_attr_get(&St05_area0_check_pos) == 0x100) {
                Sce_actor_set_remove_one2(0);
            }
        }
        if ((Sce_flag_test(0x209) != 0) && (Sce_flag_test(0x211) == 0)) {
            Sce_actor_set_remove_one2(5);
            Sce_actor_set_remove_one2(6);
        }
        event->step = 0xFFU;
    }
}

/* Area routine: on its first frame spawns actor set 16, then does nothing more. */
void St05_area2_phase8_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_set_spawn(16);
        evp->step = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 26, then does nothing more. */
void St05_area4_phase8_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_set_spawn(26);
        evp->step = 0xFF;
    }
}

s32 Sce_flag_test(s32);
s32 Map_cell_attr_get(void *);
void Sce_actor_set_remove_one2(s32);
s32 Small_obj32_spawn_try();

/* Area routine, run once: unless story flag 0x200 is set, loads scene actor set 0x11 and
 * drops its slot 0 if the map cell at a fixed point has attribute 0x100. With flag 0x209
 * set and 0x211 clear it also drops slots 5 and 6. */
void St05_area0_phase9_run(AREA_WORK *event) {
    if (event->step == 0) {
        if (!(Small_obj32_spawn_try() & 0xFF)) {
            Sce_actor_set_spawn(0x11);
            if (Map_cell_attr_get(&St05_area0_check_pos) == 0x100) {
                Sce_actor_set_remove_one2(0);
            }
        }
        if ((Sce_flag_test(0x209) != 0) && (Sce_flag_test(0x211) == 0)) {
            Sce_actor_set_remove_one2(5);
            Sce_actor_set_remove_one2(6);
        }
        event->step = 0xFFU;
    }
}

/* Area routine: on its first frame spawns actor set 18, then does nothing more. */
void St05_area2_phase9_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_set_spawn(18);
        evp->step = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 26, then does nothing more. */
void St05_area4_phase9_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_set_spawn(26);
        evp->step = 0xFF;
    }
}

s32 Sce_flag_test(s32);
s32 Map_cell_attr_get(void *);
void Sce_actor_set_remove_one2(s32);
s32 Small_obj32_spawn_try();

/* Area routine, run once: unless story flag 0x200 is set, loads scene actor set 0x13 and
 * drops its slot 0 if the map cell at a fixed point has attribute 0x100. With flag 0x209
 * set and 0x211 clear it also drops slots 5 and 6. */
void St05_area0_phase10_run(AREA_WORK *event) {
    if (event->step == 0) {
        if (!(Small_obj32_spawn_try() & 0xFF)) {
            Sce_actor_set_spawn(0x13);
            if (Map_cell_attr_get(&St05_area0_check_pos) == 0x100) {
                Sce_actor_set_remove_one2(0);
            }
        }
        if ((Sce_flag_test(0x209) != 0) && (Sce_flag_test(0x211) == 0)) {
            Sce_actor_set_remove_one2(5);
            Sce_actor_set_remove_one2(6);
        }
        event->step = 0xFFU;
    }
}

/* Area routine: on its first frame spawns actor set 20, then does nothing more. */
void St05_area2_phase10_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_set_spawn(20);
        evp->step = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 27, then does nothing more. */
void St05_area4_phase10_run(EVE_WORK *evp) {
    if (evp->step == 0) {
        Sce_actor_set_spawn(27);
        evp->step = 0xFF;
    }
}

s32 Sce_flag_test(s32);
void Sce_actor_set_remove_one2(s32);

/* Area routine, run once: loads scene actor set 0x15, drops slots 5 and 7 if story
 * flag 0x234 is set and slots 4 and 6 if not, and sets flag 0x6F. */
void St05_area0_phase11_run(AREA_WORK *event) {
    s32 slot;

    if (event->step == 0) {
        Sce_actor_set_spawn(0x15);
        if (Sce_flag_test(0x234) != 0) {
            Sce_actor_set_remove_one2(5);
            slot = 7;
        } else {
            Sce_actor_set_remove_one2(4);
            slot = 6;
        }
        Sce_actor_set_remove_one2(slot);
        Sce_flag_on(0x6F);
        event->step = 0xFFU;
    }
}

typedef struct {
    u8 bytes[0x14];
} Placement_801079D0;

/* Area routine that runs before story flag 0x1FF is set. By story flags it places one
 * of three groups of objects or starts scene 0x58. The first group then holds the routine
 * for good. The second waits for flag 0x679 with answer 0 to a message, which settles the
 * event, or for flag 0x213, on which it starts scene 0x52. Returns 0, after setting 0x1FF,
 * when nothing holds it. The step 0xFF written for the third group is overwritten with 0
 * on the way out. */
s32 St05_area0_prep_run(AREA_WORK *arg) {
    extern Placement_801079D0 St05_prep_group1_entry[], St05_prep_group1_pick_a_tbl[], St05_prep_group1_pick_b_tbl[];
    extern Placement_801079D0 St05_prep_group2_tbl[], St05_prep_group3_tbl[];
    extern u8 Game_exit_item_on;
    u8 *Sce_actor_spawn_unslotted(void *);
    void Sce_flag_pick_2E0(s32);
    void Sce_karma_add(s32);
    void Sce_event_start();
    AREA_WORK *event = arg;
    u8 *first;

    switch (event->step) {
    case 0:
        if (Sce_flag_test(0x200)) {
            break;
        }
        if (Sce_flag_test(0x204) && !Sce_flag_test(0x206)) {
            Sce_actor_spawn_unslotted(St05_prep_group1_entry);
            Sce_actor_spawn_unslotted(&St05_prep_group1_pick_a_tbl[*(u16 *)0x1F800002 & 3]);
            Sce_actor_spawn_unslotted(&St05_prep_group1_pick_b_tbl[(*(u16 *)0x1F800002 & 0x30) >> 4]);
            Sce_actor_set_spawn(0x16);
            Sce_flag_on(0x7E0);
            event->step = 0xFE;
            return 1;
        }
        if (Sce_flag_test(0x212) && !Sce_flag_test(0x213)) {
            first = Sce_actor_spawn_unslotted(&St05_prep_group2_tbl[0]);
            ((SHOT22_WORK *)first)->partner = Sce_actor_spawn_unslotted(&St05_prep_group2_tbl[1]);
            Sce_actor_set_spawn(0x17);
            Sce_flag_on(0x235);
            Sce_flag_on(0x7E0);
            event->step = 0xA;
            return 1;
        }
        if (Sce_flag_test(0x209) && !Sce_flag_test(0x211)) {
            Sce_actor_spawn_unslotted(&St05_prep_group3_tbl[0]);
            if (Sce_flag_test(0x20D)) {
                Sce_actor_spawn_unslotted(&St05_prep_group3_tbl[1]);
            }
            event->step = 0xFF;
            break;
        }
        if (Sce_flag_test(0x246) && !Sce_flag_test(0x200) && Game_story_phase < 11) {
            Sce_event_start(0x58);
            return 1;
        }
        break;
    case 0xFE:
        return 1;
    case 0xA:
        if (Sce_flag_test(0x679)) {
            if (*(s32 *)Moji_flag & 0x8000000) {
                return 1;
            }
            if ((*(s32 *)Moji_flag & 0xFF) == 0) {
                Sce_flag_off(0x7E0);
                Sce_flag_off(0x235);
                Sce_flag_on(0x24A);
                Sce_flag_on(0x213);
                Sce_flag_on(0x214);
                Sce_flag_pick_2E0(0x2E4);
                Sce_karma_add(6);
                Game_exit_item_on = 1;
            } else {
                Sce_flag_off(0x679);
                return 1;
            }
        } else {
            if (!Sce_flag_test(0x213)) {
                return 1;
            }
            Sce_event_start(0x52);
        }
        event->step = 0xFE;
        return 1;
    case 0xFF:
        Sce_flag_on(0x1FF);
        break;
    }
    event->step = 0;
    Sce_flag_on(0x1FF);
    return 0;
}

/* Area routine that only sets story flag 0x1FF, so that the routine of the story phase
 * runs; returns 0. */
s32 St05_area1_prep_run(AREA_WORK *event) {
    event->step = 0;
    Sce_flag_on(0x1FF);
    return 0;
}

void *Actor_alloc();

/* Spawns two actors of kind 0x32, at places 0 and 1 (byte 0xC). */
void Actor32_pair_spawn(void) {
    s8 next;
    s8 place;
    OBJ_WORK *actor;

    place = 0;
    do {
        actor = Actor_alloc();
        if (actor != NULL) {
            actor->flags = 1;
            actor->kind = 0x32;
            actor->x4 = 0;
            actor->variant = 0;
            actor->xC = place;
        }
        next = place + 1;
        place = next;
    } while (next < 2);
}

/* With story flag 0x200 set, spawns a small object of kind 0x32 and returns 1;
 * otherwise returns 0. */
s32 Small_obj32_spawn_try(void) {
    SMALL_OBJ_WORK *obj;

    if (Sce_flag_test(0x200)) {
        obj = Small_obj_alloc();
        if (obj != NULL) {
            obj->flags = 1;
            obj->kind = 0x32;
        }
        return 1;
    }
    return 0;
}

#include "stage_home_vec.h"

/* Changes the model of the map block that lies under one fixed position. */
void Map_spot_block_model_set(void) {
    extern HomeShortVec Map_spot_block_pos;
    void Map_block_model_set(s32, s32);
    HomeShortVec pos = Map_spot_block_pos;

    Map_block_model_set(Map_cell_get((void *)&pos), 0x80100000);
}

void Npc_main(NPC_WORK *work);
s32 rand(void);
void Obj_anim_set(void *, s32, s32);
void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

typedef struct { s16 x, y, z, pad; } Vec_80107E08;
typedef struct { s32 x, y, z, pad; } Fixed_80107E08;
typedef struct {
    u16 flags;
    s16 random;
    u8 pad04[4];
    u16 color;
    u8 pad0A[2];
    Vec_80107E08 shadowPos;
    s32 shadow;
} Work_80107E08;
typedef struct {
    u8 flags;
    u8 layer;
    u8 pad02[6];
    u8 routine;
    u8 pad09[0xB];
    Vec_80107E08 pos;
    Fixed_80107E08 fixed;
    Vec_80107E08 prevPos;
    Fixed_80107E08 prevFixed;
    u8 pad44[0x10];
    Vec_80107E08 rot;
    Vec_80107E08 prevRot;
    u8 pad64[0x48];
    u8 action;
    u8 prevAction;
    u8 padAE[0xB0];
    s16 tint;
    u8 pad160[0x1E8];
    Work_80107E08 work;
} Actor_80107E08;

/* Runs the actor once a frame. When the stage halfword is 5 (stage 5, area 0) it is run by the
   townsperson code instead. Otherwise it saves the last pose, runs the mode routine, animates, draws
   the shadow and, while work flag 2 is set, adds a hit sphere 0x28 above its position. */
void Actor00_main(void *arg) {
    extern s8 Game_stage_no;
    extern void (*Actor00_mode_tbl[])();
    Actor_80107E08 *actor = arg;
    Work_80107E08 *work;

    if (*(u16 *)&Game_stage_no == 5) {
        ((void (*)())Npc_main)(arg);
    } else {
        actor->prevAction = actor->action;
        actor->prevPos = actor->pos;
        actor->prevFixed = actor->fixed;
        actor->prevRot = actor->rot;
        actor->tint = 0x4210;
        actor->work.random = rand();
        Actor00_mode_tbl[actor->routine](actor);
        work = &actor->work;
        if (actor->prevAction != actor->action) {
            ((void (*)(void *, s32, s32))Obj_anim_set)(actor, actor->action, 0);
        } else {
            ((void (*)(void *))Obj_anim_step)(actor);
        }
        if ((actor->flags & 2) && !(work->flags & 0x20)) {
            ((void (*)(void *, s32, s32, s32))Shadow_queue_obj)(actor, 0x30, 0x200, 0);
        }
        if ((actor->flags & 1) && (work->flags & 2)) {
            work->shadowPos = actor->pos;
            work->shadowPos.y -= 0x28;
            ((void (*)(void *, s32, s32, s32, s32, void *, s32, s32, s32))Hit_sphere_add)(&work->shadowPos, 0x28, 0, 0x8000, actor->layer, &work->shadow, work->color | 0x4000000, 0x800000, 0x80);
        }
        work->shadow = 0;
    }
}

#include "stage_st03_carry.h"

extern u8 **Actor_param_tbl;
void Obj_model_set(s32, s32);
void Obj_anim_set(void *, s32, s32);
UpdateActor *Shot_alloc(void);
s32 Obj_ground_height_get(u8 *);

/* Mode 0 of the actor: model, life from Actor_param_tbl, floor height and first action, picked by the
 * high four bits of the variant (byte 3): wait, run straight, three poses, hidden (two ways) or leap
 * back. If byte 0xC is still non-zero it also takes a shot (kind 6) to carry over its head. */
void Actor00_init(UpdateActor *actor) {
    St03CarryState *state = (St03CarryState *)((u8 *)actor + 0x348);
    s32 y;
    s32 health;

    actor->flags |= 2;
    if ((((u8 *)actor)[3] & 0xF0) != 0x50) {
        actor->rot.x = 0;
        actor->rot.z = 0;
        actor->rot.y = (((u8 *)actor)[0xC] << 9) & 0xE00;
    }
    ((u8 *)actor)[0xC] &= 0xF0;
    *(s32 *)(((u8 *)actor) + 0x64) = 0;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(((u8 *)actor) + 0x158) = 0x2000200;
    *(s32 *)(((u8 *)actor) + 0x15C) = 0x200;
    state->flags = 0xE;
    *(s32 *)(((u8 *)actor) + 0x34C) = 0;
    *(s32 *)(((u8 *)actor) + 0x350) = 0;
    *(s32 *)(((u8 *)actor) + 0x35C) = 0;
    *(s32 *)(((u8 *)actor) + 0x360) = 0;
    Sight_probe_init(((u8 *)actor) + 0x36C, 0, -0x60);
    *(s32 *)(((u8 *)actor) + 0x37C) = 0x7FFFFFFF;
    health = Actor_param_tbl[((u8 *)actor)[2]][8];
    *(s32 *)(((u8 *)actor) + 0x78) = 0;
    *(s16 *)(((u8 *)actor) + 0x6E) = health;
    *(s16 *)(((u8 *)actor) + 0xB0) = health;
    *(s16 *)(((u8 *)actor) + 0xB2) = health;
    if ((((u8 *)actor)[3] & 0xF0) != 0x50) {
        y = Obj_ground_height_get(((u8 *)actor));
        actor->pos.y = y;
        actor->fixed.y = y << 16;
    }
    actor->routine = 1;
    switch (((u8 *)actor)[3] & 0xF0) {
    case 0:
        actor->step = 0;
        Obj_anim_set(actor, 0, 0);
        break;
    case 0x10:
        actor->step = 0xE;
        Obj_anim_set(actor, 1, 0);
        break;
    case 0x20:
        actor->step = 0xD;
        Obj_anim_set(actor, 0xC, 0);
        break;
    case 0x30:
        actor->step = 0x10;
        actor->flags &= 0xFD;
        state->flags = (state->flags & 0xFFF9) | 0x20;
        Obj_anim_set(actor, 0xA, 0);
        break;
    case 0x40:
        actor->step = 0xF;
        ((u8 *)actor)[0xD] = 0;
        actor->flags &= 0xFD;
        state->flags = (state->flags & 0xFFF9) | 0x20;
        Obj_anim_set(actor, 0, 0);
        break;
    case 0x50:
        actor->step = 0xB;
        Obj_anim_set(actor, 0x25, 0);
        break;
    }
    ((u8 *)actor)[3] &= 0xF;
    *(u16 *)(((u8 *)actor) + 0xA) = 0;
    if (*(s8 *)(((u8 *)actor) + 0xC) != 0) {
        state->child = Shot_alloc();
        if (state->child != 0) {
            state->child->flags = 1;
            state->child->kind = 6;
            ((u8 *)state->child)[3] = 0x80;
            state->child->pos.x = actor->pos.x;
            state->child->pos.y = actor->pos.y - 0x64;
            state->child->pos.z = actor->pos.z;
            state->child->fixed.x = state->child->pos.x << 16;
            state->child->fixed.y = state->child->pos.y << 16;
            state->child->fixed.z = state->child->pos.z << 16;
            state->child->routine = 4;
            *(s32 *)((u8 *)state->child + 0x9C) = 0x20;
            *(s32 *)((u8 *)state->child + 0xA0) = 0x10;
        }
    }
    actor->color = 0x4210;
}

RODATA_WORDS(Map_spot_block_pos, "0x0000FF00, 0x00001B00");
s32 Actor00_hurt_pick();
s32 Actor00_wander_pick();

typedef struct { s16 x, y, z, pad; } Vec16_80105694;
typedef struct { s32 x, y, z, pad; } Vec32_80105694;

typedef struct {
    u8 pad0[0x14];
    Vec16_80105694 pos;
    Vec32_80105694 fixed;
} Carried_80105694;

typedef struct {
    u16 flags;
    u8 pad2[8];
    s16 wait;
    u8 padC[0x2C];
    Carried_80105694 *carried;
} Work_80105694;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[5];
    u8 routine;
    s16 stage;
    s8 holding, repeat;
    u8 padE[6];
    Vec16_80105694 pos;
    u8 pad1C[0x4A];
    s16 stun;
    u8 pad68[6];
    s16 life;
    u8 pad70[0x348 - 0x70];
    Work_80105694 work;
} Actor_80105694;

/* Mode 1: takes a pending hit, runs the action (byte 9) and, when the action raises flag 1, picks the
 * next: die frees the actor; the throw, leap attack and turn lead to chase or run away; a hit reaction
 * leads to turn, or to die with no life left; otherwise chase, run away, wait or walk. Keeps the
 * carried shot above the actor and counts down the wait timer. */
void Actor00_play(void *arg) {
    extern void (*Actor00_act_tbl[])();
    Actor_80105694 *actor = arg;
    Work_80105694 *work = &actor->work;

    if (work->flags & 4) {
        ((void (*)(void *))Actor00_hurt_pick)(actor);
    }
    Actor00_act_tbl[actor->routine](actor);
    if (work->flags & 1) {
        switch (actor->routine) {
        case 8:
            ((void (*)(void *))Actor_free)(actor);
            break;
        case 5:
        case 6:
        case 7:
            if (actor->kind < 2 && actor->holding == 0) {
                actor->routine = 3;
            } else {
                actor->routine = 2;
            }
            break;
        case 9:
        case 10:
        case 11:
            if (actor->life > 0) {
                actor->stun = 0x80;
                actor->routine = 5;
            } else {
                work->flags &= ~4;
                actor->routine = 8;
            }
            break;
        case 13:
        case 14:
            if (actor->repeat != 0) {
                actor->repeat--;
                break;
            }
        default:
            if (work->flags & 0x10) {
                if (actor->kind < 2 && actor->holding == 0) {
                    actor->routine = 3;
                } else {
                    actor->routine = 2;
                }
            } else if (actor->kind & 1) {
                actor->routine = 0;
            } else {
                actor->routine = 1;
                ((void (*)(void *))Actor00_wander_pick)(actor);
            }
            break;
        }
        actor->stage = 0;
        work->flags &= ~1;
    }
    if (actor->holding != 0) {
        work->carried->pos.x = actor->pos.x;
        work->carried->pos.y = actor->pos.y - 0x64;
        work->carried->pos.z = actor->pos.z;
        work->carried->fixed.x = work->carried->pos.x << 16;
        work->carried->fixed.y = work->carried->pos.y << 16;
        work->carried->fixed.z = work->carried->pos.z << 16;
    }
    if (work->wait != 0) {
        work->wait--;
    }
}

/* Mode 2: when byte 0xC is not 0, writes mode 0 to the object whose address is kept at 0x380 (the
   shot the actor was carrying), then frees the actor. */
void Actor00_free(ACTOR00_WORK *actor) {
    if (actor->carrying != 0) {
        ((SHOT_WORK *)actor->state.carried_shot)->mode = 0;
    }
    Actor_free(actor);
}

void Obj_move_by_heading(void *, s32, s32, s32);
u8 *Effect_alloc(void);
void Obj_drops_spawn(void *, void *);
s32 Obj_map_collide(void *);

/* Action: die. Leaves six puffs at its body points and throws out its pickups, then goes up and down on
 * the spot in three falling bounces, flickering if its life is gone, blinks for some 22 more frames and
 * raises flag 1. */
void Actor00_act_die(ACTOR00_WORK *actor) {
    ACTOR00_STATE *state = &actor->state;
    EFFECT83_WORK *piece;
    s16 i;
    u16 *point;
    s32 left;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->state.step_timer = 0x40;
        actor->accel_y = 0x40;
        actor->state.work_flags &= 0xFFFD;
        actor->state.blink_count = 0;
        actor->carrying = 0;
        actor->anim_no = 0;
        actor->accel_x = 0x30;
        for (i = 0; i < 6; i++) {
            piece = Effect_alloc();
            if (piece == 0) {
                break;
            }
            piece->flags = 3;
            piece->kind = 0x83;
            point = (u16 *)((u8 *)actor + i * 8 + 0x180);
            piece->pos_x = point[0];
            piece->pos_y = point[1];
            piece->pos_z = point[2];
        }
        ((s8 *)actor)[0xFB] = -1;
        ((s8 *)actor)[0x103] = -1;
        ((s8 *)actor)[0x107] = -1;
        ((s8 *)actor)[0x10B] = -1;
        ((s8 *)actor)[0x10F] = -1;
        Obj_drops_spawn(actor, (u8 *)actor + 0x180);
    case 1:
        left = (u16)state->step_timer - 1;
        state->step_timer = left;
        if ((s16)left <= 0) {
            actor->step = 2;
        } else {
            actor->speed_y = ((u16)actor->accel_x - left) * 2;
        }
    case 2:
        actor->flags |= 2;
        state->blink_count = ((u16)state->blink_count + 1) & 3;
        if (actor->life <= 0 && (u16)state->blink_count == 0) {
            actor->flags &= 0xFD;
        }
        Obj_move_by_heading(actor, 0, actor->speed_y << 4, 0);
        actor->y -= 0x34;
        actor->y_fixed = actor->y << 16;
        if (Obj_map_collide(actor) & 0x1000) {
            if (++actor->xB == 3) {
                state->step_timer = 0x16;
                actor->step = 3;
            } else {
                actor->step = 1;
                actor->flags |= 2;
                actor->accel_x >>= 1;
                actor->accel_y >>= 1;
                state->step_timer = actor->accel_y;
            }
        }
        actor->y += 0x34;
        actor->y_fixed = actor->y << 16;
        break;
    case 3:
        actor->flags ^= 2;
        if (--actor->state.step_timer < 0) {
            actor->state.work_flags |= 1;
        }
        break;
    }
}

#include "stage_st03_part_actor.h"

/* Action: wait. Stands for 120 frames. */
void Actor00_act_wait(St03PartActor *actor) {
    St03PartState *state = &actor->state;

    switch (actor->phase) {
    case 0:
        actor->state.timer = 0x78;
        actor->phase = 1;
        actor->action = 0;
    case 1:
        if (--state->timer < 0) {
            state->flags |= 1;
        }
        break;
    }
}

#include "stage_st03_walker.h"

/* Action: walk. For 90 frames goes forward, turning by the turn rate each frame; follows the floor,
 * turns back at a wall and jumps at a drop. */
void Actor00_act_walk(St03Walker *actor) {
    St03WalkState *state = &actor->state;

    switch (actor->phase) {
    case 0:
        actor->phase = 1;
        actor->action = 1;
        actor->state.timer = 0x5A;
    case 1:
        if (--state->timer < 0) {
            state->flags |= 1;
        } else {
            actor->rot.y = (actor->rot.y + actor->turn) & 0xFFF;
            Obj_move_by_heading(actor, 0x30, 0, 0);
            st03WalkGround(actor);
        }
        break;
    }
}

/* Action: a short run straight ahead (15 frames at speed 0x80, the speed of the chase); turns back at a
 * wall and jumps at a drop. */
void Actor00_act_run(St03Walker *actor) {
    St03WalkState *state = &actor->state;

    switch (actor->phase) {
    case 0:
        actor->phase = 1;
        actor->action = 0xA;
        actor->state.timer = 0xF;
    case 1:
        if (--state->timer < 0) {
            state->flags |= 1;
        } else {
            Obj_move_by_heading(actor, 0x80, 0, 0);
            st03WalkGround(actor);
        }
        break;
    }
}

extern struct PL_WORK2 Player_work;
s16 Vec_turn_step(void *, void *, s16, s16);
s32 Vec_facing_away_check_fixed(void *, s32, s32, void *, s32, s32);

/* Walks slowly toward the player. The action is done when flag 0x10 (sees the player) is off. Seeing
   that the player is behind it, it goes to action 5; once nearly facing the player and near enough it
   goes to action 6 if byte 0xC is set (it carries something) or else to action 7. */
void Actor00_act_chase(St03Walker *actor) {
    St03WalkState *state = &actor->state;
    St03Walker *player = (St03Walker *)&Player_work;
    s16 delta;

    switch (actor->phase) {
    case 0:
        actor->phase = 1;
        actor->forward = 8;
        actor->turn = 0x10;
        if (actor->xC != 0) {
            actor->state.range = 0x80000;
            actor->action = 9;
        } else {
            actor->state.range = 0x8000;
            actor->action = 2;
        }
    case 1:
        if (!(state->flags & 0x10)) {
            state->flags |= 1;
        } else if (Vec_facing_away_check_fixed(&player->fixed, player->rot.y, 0x800, &actor->fixed, actor->rot.y, 0x400)) {
            actor->turn = 0x80;
            actor->step = 5;
            *(u16 *)&actor->phase = 0;
            actor->action = actor->prevAction;
        } else {
            delta = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, &player->pos, actor->rot.y, (s16)actor->turn);
            if ((delta >= 0 ? delta < 0x10 : -delta < 0x10) && actor->x80 < state->range) {
                if (actor->xC != 0) {
                    actor->step = 6;
                } else {
                    actor->step = 7;
                }
                *(u16 *)&actor->phase = 0;
                actor->action = actor->prevAction;
            } else {
                actor->rot.y = (actor->rot.y + delta) & 0xFFF;
                Obj_move_by_heading(actor, actor->forward << 4, 0, 0);
                st03WalkGround(actor);
            }
        }
        break;
    }
}

/* Action: run away from the player. If the player is in range and dead ahead it attacks (throw or
 * leap attack). Turns back at a wall, jumps at a drop, and now and then (random word) does the forward
 * leap. Ends when flag 0x10 is off. */
void Actor00_act_run_away(St03Walker *actor) {
    St03WalkState *state = &actor->state;
    St03Walker *player = (St03Walker *)&Player_work;
    s16 delta;
    s32 hit;
    s32 y;

    switch (actor->phase) {
    case 0:
        actor->phase = 1;
        actor->forward = 0xC;
        actor->turn = 0x18;
        actor->action = 9;
        if (actor->xC != 0) {
            actor->state.range = 0x80000;
        } else {
            actor->state.range = 0x8000;
        }
    case 1:
        if (!(state->flags & 0x10)) {
            state->flags |= 1;
            break;
        }
        delta = Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, (s16)actor->turn);
        if ((s16)__builtin_abs(delta) < 0x10 && actor->x80 < state->range) {
            if (actor->xC != 0) {
                actor->step = 6;
            } else {
                actor->step = 7;
            }
            *(u16 *)&actor->phase = 0;
            actor->action = actor->prevAction;
            break;
        }
        actor->rot.y = (actor->rot.y + Vec_turn_step(&player->pos, &actor->pos, actor->rot.y, (s16)actor->turn)) & 0xFFF;
        Obj_move_by_heading(actor, actor->forward << 4, 0, 0);
        hit = Obj_map_collide(actor);
        y = Obj_ground_height_get((u8 *)actor);
        actor->pos.y = y;
        actor->fixed.y = y << 16;
        if (actor->pos.y - actor->prevPos.y > 0x10) {
            actor->step = 0xC;
            *(u16 *)&actor->phase = 0;
            actor->pos = actor->prevPos;
            actor->fixed = actor->prevFixed;
        } else if (hit & 0xF00) {
            actor->rot.y = (actor->rot.y + 0x800) & 0xFFF;
        } else if (!(state->pad2 & 0x1FF)) {
            actor->step = 0xA;
            *(u16 *)&actor->phase = 0;
        }
        break;
    }
}

/* Action: turns in place by the turn rate until the timer, set by whoever picked this action, runs
 * out. */
void Actor00_act_turn_timed(St03PartActor *actor) {
    St03PartState *state = &actor->state;

    switch (actor->phase) {
    case 0:
        actor->phase = 1;
        actor->action = 1;
        actor->state.x8 = 0;
    case 1:
        if (--state->timer < 0) {
            state->flags |= 1;
        } else {
            actor->angle = (actor->angle + actor->turn) & 0xFFF;
        }
        break;
    }
}

extern s32 Player_pos;

/* Action: turns until it faces the player; a variant below 2 that carries nothing turns its back on
 * the player instead. */
void Actor00_act_turn(ACTOR00_WORK *actor) {
    u16 *flags = (u16 *)(&actor->state.work_flags);
    s16 delta;

    switch (actor->step) {
    case 0:
        actor->anim_no = 1;
        actor->step = 1;
        actor->state.attack_value = 0;
    case 1:
        if (actor->variant < 2 && actor->carrying == 0) {
            delta = Vec_turn_step(&Player_pos, &actor->x, actor->heading, actor->turn_speed);
        } else {
            delta = Vec_turn_step(&actor->x, &Player_pos, actor->heading, actor->turn_speed);
        }
        if (delta == 0) {
            *flags |= 1;
        } else {
            actor->heading = ((u16)actor->heading + delta) & 0xFFF;
        }
        break;
    }
}

/* Action: throw. After 15 frames lets go of the carried shot (mode 0, facing as the actor, 0x20 and
 * 0x10 in its words at 0x9C and 0xA0), then ends 8 frames later. */
void Actor00_act_throw(St03PartActor *actor) {
    St03PartState *state = &actor->state;

    switch (actor->phase) {
    case 0:
        actor->state.timer = 0xF;
        actor->action = 0x30;
        actor->phase = 1;
        actor->state.x8 = 0;
    case 1:
        if (--state->timer < 0) {
            state->child->routine = 0;
            state->child->angle = actor->angle;
            state->child->x9C = 0x20;
            state->child->xA0 = 0x10;
            actor->xC = 0;
            state->timer = 8;
            actor->phase = 2;
    case 2:
            if (--state->timer < 0) {
                state->flags |= 1;
            }
        }
        break;
    }
}

typedef struct { s16 x, y, z, w; } Vec16_801065F8;
typedef struct { s32 x, y, z, w; } Vec32_801065F8;
typedef struct { u8 pad0[0xA]; u8 count; } Move_801065F8;
typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer;
    u8 pad6[2];
    s16 count;
    u8 padA[0xA];
    s32 hit;
} Work_801065F8;
typedef struct {
    u8 pad0[2];
    u8 moveSet;
    u8 pad3[7];
    u8 stage;
    u8 padB[9];
    Vec16_801065F8 pos;
    Vec32_801065F8 pos32;
    Vec16_801065F8 oldPos;
    Vec32_801065F8 oldPos32;
    s16 speedX, speedY;
    u8 pad48[0x64];
    u8 anim;
    u8 padAD[0x348 - 0xAD];
    Work_801065F8 work;
} Actor_801065F8;

/* Action: leap attack. Crouches, jumps forward with the body's attack value set from Actor_param_tbl,
 * lands and slides to a stop. A slide that would drop the actor over an edge is undone. */
void Actor00_act_attack_jump(void *arg) {
    Actor_801065F8 *actor = arg;
    Work_801065F8 *work = &actor->work;
    s32 touched;

    if (work->hit & 0x2000000) {
        work->count = 0;
    }
    switch (actor->stage) {
    case 0:
        work->timer = 0xF;
        actor->anim = 0x15;
        actor->stage = 1;
    case 1:
        if (--work->timer >= 0) {
            break;
        }
        actor->stage = 2;
        actor->anim = 0x18;
        actor->speedX = 0xF;
        work->timer = 0xF;
        work->count = (*(Move_801065F8 ***)&Actor_param_tbl)[actor->moveSet]->count;
    case 2:
        work->timer--;
        if (work->hit & 0x2000000) {
            actor->speedX = 0;
        }
        actor->speedY = (8 - work->timer) << 2;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speedX * 0x10, actor->speedY * 0x10, 0);
        touched = ((s32 (*)(void *))Obj_map_collide)(actor);
        if (touched) {
            if (touched & 0xF00) {
                actor->speedX = 0;
            }
            if (touched & 0x1000) {
                work->timer = 0xF;
                work->count = 0;
                actor->anim = 0x17;
                actor->stage = 3;
            }
        }
        break;
    case 3:
        if (--work->timer < 0) {
            actor->stage = 4;
            work->timer = 0x12;
            actor->anim = 0x23;
        } else if (actor->speedX != 0) {
            actor->speedX--;
        }
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speedX * 0x10, 0, 0);
        ((s32 (*)(void *))Obj_map_collide)(actor);
        actor->pos.y = ((s32 (*)(void *))Obj_ground_height_get)(actor);
        actor->pos32.y = actor->pos.y << 16;
        if (actor->pos.y - actor->oldPos.y > 0x10) {
            actor->pos = actor->oldPos;
            actor->pos32 = actor->oldPos32;
        }
        break;
    case 4:
        if (--work->timer < 0) {
            work->flags |= 1;
        }
        break;
    }
}

#include "stage_st03_leaper.h"

/* Action: hurt (a hit too small to knock it away). Two short animations, then raises flags 1 and 8.
 * The first step never advances to the second, so both count the timer down in the same frame. */
void Actor00_act_hurt(St03Leaper *actor) {
    St03LeapState *state = &actor->state;

    switch (actor->phase) {
    case 0:
        actor->state.timer = 0xA;
        actor->phase = 1;
        actor->action = 0x20;
        actor->state.x8 = 0;
        actor->x110 = 7;
        actor->state.flags &= 0xFFF7;
    case 1:
        if (--state->timer < 0) {
            state->timer = 0xA;
            actor->action = 8;
            actor->x110 = 6;
        }
    case 2:
        if (--state->timer < 0) {
            state->flags |= 9;
        }
        break;
    }
}

/* Action: leap forward in an arc and get up. Used as a knock-away from a hit and as a leap while
 * running away. Lets go of a carried shot first and flickers when its life is gone. */
void Actor00_act_hop_forward(St03Leaper *actor) {
    St03LeapState *state = &actor->state;
    s32 hit;
    s32 left;
    s32 frame;

    switch (actor->phase) {
    case 0:
        actor->state.timer = 4;
        actor->phase = 1;
        actor->action = 0x21;
        actor->forward = 0xD;
        actor->rise = -0x18;
        actor->state.flags &= 0xFFF7;
        actor->rot.y &= 0xFFF;
        actor->state.x8 = 0;
        actor->x110 = 7;
        if (actor->xC != 0) {
            actor->state.child->routine = 0;
            actor->state.child->angle = actor->rot.y;
            actor->state.child->x9C = 0x20;
            actor->state.child->xA0 = 0x10;
            actor->xC = 0;
        }
    case 1:
        if (--state->timer >= 0) {
            if (state->timer < 2) {
                Obj_move_by_heading(actor, actor->forward, actor->rise, 0);
                Obj_map_collide(actor);
            }
            break;
        }
        state->timer = 7;
        actor->phase = 2;
        actor->action = 0x22;
    case 2:
        left = (u16)state->timer - 1;
        frame = 4 - left;
        state->timer = left;
        actor->rise = frame * 8;
        Obj_move_by_heading(actor, actor->forward << 4, (s16)(frame * 8) << 4, 0);
        hit = Obj_map_collide(actor);
        if (hit != 0) {
            if (hit & 0xF00) {
                actor->forward = 0;
            }
            if ((hit & 0x1000) && state->timer <= 0) {
                state->timer = 0x12;
                actor->phase = 3;
                actor->action = 0x23;
            }
        }
        break;
    case 3:
        if (--actor->state.timer < 0) {
            actor->state.flags |= 1;
            actor->x110 = 6;
            actor->state.flags |= 8;
        }
        break;
    }
    actor->flags |= 2;
    state->blink = (state->blink + 1) & 3;
    if (actor->x6E <= 0 && state->blink == 0) {
        actor->flags &= 0xFD;
    }
}

typedef struct {
    u8 pad0[8];
    u8 routine;
    u8 pad9[0x64 - 9];
    s16 angle;
    u8 pad66[0x9C - 0x66];
    s32 reach;
    s32 height;
} Child_80106BBC;

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer;
    u16 blink;
    u16 count;
    u8 padA[0x38 - 0xA];
    Child_80106BBC *child;
} Leap_80106BBC;

typedef struct {
    u8 flags;
    u8 pad1[9];
    u8 phase;
    u8 padB;
    s8 carrying;
    u8 padD[0x44 - 0xD];
    s16 forward;
    s16 rise;
    u8 pad48[0x56 - 0x48];
    u16 angle;
    u8 pad58[0x6E - 0x58];
    s16 grace;
    u8 pad70[0xAC - 0x70];
    u8 action;
    u8 padAD[0x110 - 0xAD];
    u8 mode;
    u8 pad111[0x348 - 0x111];
    Leap_80106BBC leap;
} Actor_80106BBC;

#define actor ((Actor_80106BBC *)arg)
/* Action: knocked or leaping backward. Crouches and lets go of a carried shot (sent the other way),
 * flies in an arc until it lands, then gets up. It flickers when its life is gone. */
void Actor00_act_jump_back(void *arg) {
    Leap_80106BBC *leap = &actor->leap;
    s32 hit;
    s32 left;
    s32 frame;

    switch (actor->phase) {
    case 0:
        leap->timer = 4;
        leap->blink = 0;
        leap->count = 0;
        leap->flags &= 0xFFF7;
        actor->phase = 1;
        actor->action = 0x25;
        actor->forward = -0xB;
        actor->rise = -0x18;
        actor->mode = 7;
        actor->angle &= 0xFFF;
        if (actor->carrying != 0) {
            leap->child->routine = 0;
            leap->child->angle = (actor->angle + 0x800) & 0xFFF;
            leap->child->reach = 0x20;
            leap->child->height = 0x10;
            actor->carrying = 0;
        }
    case 1:
        if (--leap->timer >= 0) {
            if (leap->timer < 2) {
                ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->forward, actor->rise, 0);
                ((s32 (*)(void *))Obj_map_collide)(actor);
            }
            break;
        }
        leap->timer = 0xB;
        actor->phase = 2;
        actor->action = 0x26;
    case 2:
        left = (u16)leap->timer - 1;
        frame = 8 - left;
        leap->timer = left;
        actor->rise = frame * 8;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->forward << 4, (s16)(frame * 8) << 4, 0);
        hit = ((s32 (*)(void *))Obj_map_collide)(actor);
        if (hit != 0) {
            if (hit & 0xF00) {
                actor->forward = 0;
            }
            if ((hit & 0x1000) && leap->timer <= 0) {
                leap->timer = 0x26;
                actor->phase = 3;
                actor->action = 0x27;
            }
        }
        break;
    case 3:
        if (--leap->timer >= 0) {
            break;
        }
        leap->timer = 0x11;
        actor->phase = 4;
        actor->action = 0x28;
    case 4:
        if (--leap->timer < 0) {
            leap->flags |= 1;
            actor->mode = 6;
            leap->flags |= 8;
        }
        break;
    }
    actor->flags |= 2;
    leap->blink = (leap->blink + 1) & 3;
    if (actor->grace <= 0 && leap->blink == 0) {
        actor->flags &= 0xFD;
    }
}
#undef actor

typedef struct {
    u8 pad0[8];
    u8 state;
    u8 pad9[0x64 - 9];
    s16 angle;
    u8 pad66[0x9C - 0x66];
    s32 speedX;
    s32 speedZ;
} Cargo_80106E54;

typedef struct {
    u16 flags;
    u16 kind;
    s16 timer;
    u8 pad6[2];
    s16 count;
    u8 padA[0x38 - 0xA];
    Cargo_80106E54 *cargo;
} Work_80106E54;

typedef struct {
    u8 pad0[0xA];
    u8 step;
    u8 padB;
    s8 carrying;
    u8 padD[0x44 - 0xD];
    s16 speedX;
    s16 speedY;
    u8 pad48[0x56 - 0x48];
    s16 angle;
    u8 pad58[0xAC - 0x58];
    u8 action;
    u8 padAD[0x110 - 0xAD];
    u8 voice;
    u8 pad111[0x348 - 0x111];
    Work_80106E54 work;
} Actor_80106E54;

/* Action: jump forward, as at a drop. One time in 16 (random word) the landing is a long one that
 * also lets go of the carried shot behind it. */
void Actor00_act_jump(void *arg) {
    Actor_80106E54 *actor = arg;
    Work_80106E54 *work = &actor->work;
    s32 hit;

    switch (actor->step) {
    case 0:
        work->timer = 5;
        work->count = 0;
        actor->step = 1;
        actor->action = 0x10;
        actor->speedX = 8;
        actor->speedY = -0xE;
    case 1:
        if (--work->timer >= 0) {
            break;
        }
        work->timer = 0xE;
        actor->step = 2;
        actor->action = 0x11;
    case 2:
        if (--work->timer < 0) {
            actor->step = 3;
            actor->speedX = 0;
        } else {
            actor->speedY = (7 - work->timer) << 1;
        }
    case 3:
        if (actor->step == 3) {
            work->timer--;
            actor->speedY = (7 - work->timer) << 1;
        }
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speedX * 0x10, actor->speedY * 0x10, 0);
        hit = ((s32 (*)(void *))Obj_map_collide)(actor);
        if (hit != 0) {
            if (hit & 0xF00) {
                actor->speedX = 0;
            }
            if (hit & 0x1000) {
                if ((work->kind & 0xF) == 0) {
                    work->timer = 0xE;
                    actor->step = 4;
                    actor->action += 3;
                    if (actor->carrying != 0) {
                        work->cargo->state = 0;
                        work->cargo->angle = (actor->angle + 0x800) & 0xFFF;
                        work->cargo->speedX = 0x20;
                        work->cargo->speedZ = 0x10;
                        actor->carrying = 0;
                    }
                    actor->voice = 7;
                } else {
                    work->timer = 7;
                    actor->step = 5;
                    actor->action += 2;
                }
            }
        }
        break;
    case 4:
        if (--work->timer >= 0) {
            break;
        }
        actor->voice = 6;
        work->timer = 0x26;
        actor->step = 5;
        actor->action = 0x28;
    case 5:
        if (--work->timer < 0) {
            work->flags |= 1;
        }
        break;
    }
}

/* Action: three timed animations (the middle one of random length). Flag 0x10 ends it at once and
 * clears the repeat count at byte 0xD. */
void Actor00_act_idle(ACTOR00_WORK *actor) {
    u16 *flags = (u16 *)(&actor->state.work_flags);
    s16 *timer;

    switch (actor->step) {
    case 0:
        actor->state.step_timer = 0xE;
        actor->step = 1;
        actor->state.attack_value = 0;
        actor->anim_no = 0xC;
    case 1:
        if (--*(s16 *)&flags[2] >= 0) {
            break;
        }
        flags[2] = (flags[1] & 0x1F) + 8;
        actor->step = 2;
        actor->anim_no = 0xD;
    case 2:
        if (--*(s16 *)&flags[2] >= 0) {
            break;
        }
        flags[2] = 7;
        actor->step = 3;
        actor->anim_no = 0xE;
    case 3:
        if (--*(s16 *)&flags[2] < 0) {
            flags[0] |= 1;
        }
        break;
    }
    if (flags[0] & 0x10) {
        actor->repeat_count = 0;
        flags[0] |= 1;
    }
}

/* Action: stops being drawn (clears flag bit 2 of byte 0) and does nothing else. */
void Actor00_act_hide(u8 *actor) {
    *actor &= 0xFD;
}

/* Action in two halves, with steps 0 and 3 waiting for someone else to set the step: first rises for
 * eight frames, then later drops for eight frames and stops being drawn. */
void Actor00_act_rise_drop(ACTOR00_WORK *actor) {
    ACTOR00_STATE *state = (&actor->state.work_flags);

    switch (actor->step) {
    case 1:
        actor->step = 2;
        actor->anim_no = 0x11;
        actor->flags |= 2;
        state->step_timer = 8;
        state->attack_value = 0;
        actor->part4_hidden = -1;
        actor->part5_hidden = -1;
        /* fall through */
    case 2:
        state->step_timer--;
        if (state->step_timer < 0) {
            actor->step = 3;
            actor->anim_no = 10;
        } else {
            actor->y -= 4;
        }
        break;
    case 4:
        actor->step = 5;
        actor->anim_no = 0x11;
        state->step_timer = 8;
        /* fall through */
    case 5:
        state->step_timer--;
        if (state->step_timer < 0) {
            actor->step = 6;
            actor->flags &= ~2;
        } else {
            actor->y += 8;
        }
        break;
    case 0:
    case 3:
        break;
    }
}

/* Action: takes a new shot (kind 6), rises for 15 frames while turning to the player with the shot
 * overhead, lets it go, drops back and hides. With no free shot slot it goes to the hide action. */
void Actor00_act_pop_throw(UpdateActor *actor) {
    St03CarryState *state = (St03CarryState *)((u8 *)actor + 0x348);

    switch (((u8 *)actor)[0xA]) {
    case 0:
        ((u8 *)actor)[0xD] = 0;
        state->child = Shot_alloc();
        if (state->child == 0) {
            actor->step = 0xF;
            *(u16 *)&((ACTOR00_WORK *)actor)->step = 0;
            ((u8 *)actor)[0xD] = 1;
            break;
        }
        state->child->flags = 1;
        state->child->routine = 4;
        state->child->kind = 6;
        ((u8 *)state->child)[3] = 0x80;
        actor->action = 0x30;
        state->timer = 0xF;
        ((u8 *)actor)[0xA] = 1;
        state->x8 = 0;
        ((s8 *)actor)[0x10B] = -1;
        ((s8 *)actor)[0x10F] = -1;
        actor->flags |= 2;
    case 1:
        if (--state->timer >= 0) {
            actor->rot.y = (actor->rot.y + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, &Player_pos, actor->rot.y, 0x40)) & 0xFFF;
            actor->pos.y -= 4;
            actor->fixed.y = actor->pos.y << 16;
            state->child->pos.x = actor->pos.x;
            state->child->pos.y = actor->pos.y - 0x64;
            state->child->pos.z = actor->pos.z;
            state->child->fixed.x = state->child->pos.x << 16;
            state->child->fixed.y = state->child->pos.y << 16;
            state->child->fixed.z = state->child->pos.z << 16;
            break;
        }
        state->child->routine = 0;
        state->child->turnRate = actor->rot.y;
        *(s32 *)((u8 *)state->child + 0x9C) = 0x18;
        *(s32 *)((u8 *)state->child + 0xA0) = 8;
        ((u8 *)actor)[0xC] = 0;
        state->timer = 8;
        ((u8 *)actor)[0xA] = 2;
    case 2:
        if (--state->timer >= 0) {
            break;
        }
        ((u8 *)actor)[0xA] = 3;
        actor->action = 0x11;
        state->timer = 8;
    case 3:
        if (--state->timer < 0) {
            actor->step = 0xF;
            *(u16 *)&((ACTOR00_WORK *)actor)->step = 0;
            ((u8 *)actor)[0xD] = 1;
            actor->flags &= 0xFD;
        } else {
            actor->pos.y += 8;
            actor->fixed.y = actor->pos.y << 16;
        }
        break;
    }
}

#include "stage_st03_part_pose.h"
extern UpdateActor *Actor1A_carried_shot;
extern UpdateActor *Actor1C_rider_tbl[];
extern void Obj_throw_at(void *, void *, s32, s32);

/* Action: like the pop-up throw, but what it lifts is a shot that already exists (a pointer held by the
 * program). It turns to the object numbered by byte 0xE, throws the shot at a point 0x140 above that
 * object's first body point and clears bit 0x40 of byte 0xF of a further object, then drops and
 * hides. */
void Actor00_act_pop_throw_at(UpdateActor *actor) {
    UpdateActor *thrown = Actor1A_carried_shot;
    St03CarryState *state = (St03CarryState *)((u8 *)actor + 0x348);

    switch (((u8 *)actor)[0xA]) {
    case 0:
        ((u8 *)actor)[0xA] = 1;
        actor->action = 0x30;
        ((s8 *)actor)[0x10B] = -1;
        ((s8 *)actor)[0x10F] = -1;
        state->timer = 0xF;
        ((u8 *)actor)[0xD] = 0;
        state->x8 = 0;
        actor->flags |= 2;
        thrown->step = 5;
        *(u16 *)((u8 *)thrown + 0xA) = 0;
    case 1:
        if (--state->timer >= 0) {
            actor->rot.y = (actor->rot.y + Vec_turn_step(&actor->pos, &Actor1C_rider_tbl[((s8 *)actor)[0xE]]->pos, actor->rot.y, 0x40)) & 0xFFF;
            actor->pos.y -= 4;
            actor->fixed.y = actor->pos.y << 16;
            thrown->pos.x = actor->pos.x;
            thrown->pos.y = actor->pos.y - 0x50;
            thrown->pos.z = actor->pos.z;
            thrown->fixed.x = thrown->pos.x << 16;
            thrown->fixed.y = thrown->pos.y << 16;
            thrown->fixed.z = thrown->pos.z << 16;
            thrown->rot.y = actor->rot.y;
            break;
        }
        ((u8 *)actor)[0xA] = 2;
        ((u8 *)actor)[0xC] = 0;
        state->timer = 8;
        thrown->step = 2;
        *(u16 *)((u8 *)thrown + 0xA) = 0;
        {
            St03PartPose *part = (St03PartPose *)Actor1C_rider_tbl[((s8 *)actor)[0xE]];
            part->saved = part->pose;
        }
        ((St03PartPose *)Actor1C_rider_tbl[((s8 *)actor)[0xE]])->saved.y -= 0x140;
        Obj_throw_at(thrown, Actor1C_rider_tbl[((s8 *)actor)[0xE]], 0x18, 0);
        *(u8 *)((u8 *)Actor1C_rider_tbl[((s8 *)Actor1C_rider_tbl[((s8 *)actor)[0xE]])[0xD]] + 0xF) &= 0xBF;
    case 2:
        if (--state->timer >= 0) {
            break;
        }
        ((u8 *)actor)[0xA] = 3;
        actor->action = 0x11;
        state->timer = 8;
    case 3:
        if (--state->timer < 0) {
            actor->step = 0xF;
            *(u16 *)&((ACTOR00_WORK *)actor)->step = 0;
            ((u8 *)actor)[0xD] = 1;
            actor->flags &= 0xFD;
        } else {
            actor->pos.y += 8;
            actor->fixed.y = actor->pos.y << 16;
        }
        break;
    }
}

/* Picks by weighted chance how to idle: walk straight or in a slow curve either way (turn rate), turn
 * in place either way, or wait. One weight table for odd variants and one for even, each adding up to
 * 16. Always returns 1. */
s32 Actor00_wander_pick(ACTOR00_WORK *arg) {
    extern u8 Actor00_wander_weight_odd_tbl[];
    extern u8 Actor00_wander_weight_even_tbl[];
    ACTOR00_WORK *actor = arg;
    s16 *work = (s16 *)(&actor->state.work_flags);
    u8 *weight = Actor00_wander_weight_even_tbl;
    s16 sum;
    s16 i;
    s32 roll;

    if (actor->variant & 1) {
        weight = Actor00_wander_weight_odd_tbl;
    }
    sum = 0;
    roll = actor->state.random & 0xF;
    for (i = 0; i < 6; i++, weight++) {
        sum += *weight;
        if (roll < sum) {
            break;
        }
    }
    switch (i) {
    case 0:
        actor->turn_speed = 0;
        break;
    case 1:
        actor->turn_speed = 6;
        break;
    case 2:
        actor->turn_speed = -6;
        break;
    case 3:
        actor->act = 4;
        *(s16 *)&actor->step = 0;
        actor->turn_speed = 0x10;
        work[2] = 0x40;
        break;
    case 4:
        actor->act = 4;
        *(s16 *)&actor->step = 0;
        actor->turn_speed = -0x10;
        work[2] = 0x40;
        break;
    default:
        actor->act = 0;
        *(s16 *)&actor->step = 0;
        break;
    }
    return 1;
}

extern ActorVector Actor00_hurt_zero_vec;
s32 Vec_heading(void *, void *);

/* Picks the reaction to this frame's hit: hurt, or once the damage adds up (or on a flagged heavy
 * hit, off the floor, or with no life) a leap forward or back away from where the hit came. Flashes
 * the actor. Always returns 1. */
s32 Actor00_hurt_pick(ACTOR00_WORK *actor) {
    ActorVector zero = Actor00_hurt_zero_vec;
    ACTOR00_STATE *state = &actor->state;
    u32 hit = actor->state.hit_word;
    s32 damage;
    s16 angle;

    damage = hit & 0xFFFFFF;
    if (damage && (hit & 0x38000000)) {
        if (actor->life <= 0) {
            actor->state.work_flags = (actor->state.work_flags & 0xFFFB) | 8;
            damage = Actor_param_tbl[actor->kind][9];
        }
        if (actor->state.work_flags & 8) {
            actor->state.damage_sum += damage;
            if ((actor->state.hit_word & 0x20000000) || actor->state.damage_sum >= Actor_param_tbl[actor->kind][9]
                || actor->y != Obj_ground_height_get(actor)) {
            if (state->hit_from_is_point & 1) {
                angle = Vec_heading(&actor->x, &state->hit_from[0]);
                if (((actor->heading - angle + 0x400) & 0xFFF) < 0x800) {
                    actor->act = 0xB;
                    actor->heading = angle;
                } else {
                    actor->act = 0xA;
                    actor->heading = (angle + 0x800) & 0xFFF;
                }
            } else {
                angle = Vec_heading(&zero, &state->hit_from[0]);
                if (((angle - actor->heading + 0x400) & 0xFFF) < 0x800) {
                    actor->act = 0xA;
                    actor->heading = angle;
                } else {
                    actor->act = 0xB;
                    actor->heading = (angle + 0x800) & 0xFFF;
                }
            }
            state->damage_sum = 0;
            } else {
                actor->act = 9;
            }
            *(u16 *)&actor->step = 0;
        }
        actor->color = 0x7FFF;
    }
    return 1;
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

s32 Actor00_r1_damage_take(ACTOR00_R1_WORK *work);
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
    /* 0x15E */ s16 color;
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
    actor->color = 0x4210;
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

/* Trap mode 2: frees the actor. */
void Actor00_r1_free(void) {
    ((void (*)())Actor_free)();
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

RODATA_FILE(02);
RODATA_WORDS(Actor00_hurt_zero_vec, "0x00000000, 0x00000000");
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

typedef struct { s16 x, y, z, pad; } ActorVec16;
typedef struct { s32 x, y, z, pad; } ActorVec32;
extern void (*Actor00_r3_mode_tbl[])();

/* Saves the last pose and runs the routine for mode byte 8. */
void Actor00_r3_main(OBJ_WORK *actor) {
    *(ActorVec16 *)&actor->prev_x = *(ActorVec16 *)&actor->x;
    *(ActorVec32 *)&actor->prev_x_fixed = *(ActorVec32 *)&actor->x_fixed;
    *(ActorVec16 *)&actor->prev_pitch = *(ActorVec16 *)&actor->pitch;
    Actor00_r3_mode_tbl[actor->mode](actor);
}

/* Mode 0 of routine 3: on its first frame adds the floor height under it to its height and starts
   animation 0xC; when that ends it goes to mode 1. */
void Actor00_r3_init(OBJ_WORK *actor) {
    if (actor->act == 0) {
        actor->flags |= 2;
        Obj_model_set((s32)actor, 0);
        *(s32 *)&actor->scale_x = 0x02000200;
        *(s32 *)&actor->scale_z = 0x200;
        actor->xC = 0;
        actor->color = 0x4210;
        actor->body_box = 0;
        actor->y_fixed = (actor->y += Obj_ground_height_get(actor)) << 16;
        ((UpdateActor *)actor)->prevPos = ((UpdateActor *)actor)->pos;
        ((UpdateActor *)actor)->prevFixed = ((UpdateActor *)actor)->fixed;
        ((UpdateActor *)actor)->prevRot = ((UpdateActor *)actor)->rot;
        Obj_anim_set(actor, 0xC, 0);
        actor->act++;
    } else {
        if (actor->anim_end == -1) {
            actor->act = 0;
            actor->mode++;
        }
        Obj_anim_step((UpdateActor *)actor);
    }
}

/* Mode 1: plays animation 0xD to its end, then animation 0x2A for 0x20 frames, then goes to mode 2. */
void Actor00_r3_play(OBJ_WORK *work) {
    u8 step = work->act;

    switch (step) {
    case 0:
        Obj_anim_set(work, 0xD, 0);
        work->act++;
        break;
    case 1:
        if (work->anim_end == -1) {
            work->act = step + 1;
        }
        Obj_anim_step((UpdateActor *)work);
        break;
    case 2:
        Obj_anim_set(work, 0x2A, 0);
        work->act++;
        break;
    case 3:
        if (++*(s8 *)&work->xC == 0x20) {
            work->xC = 0;
            work->act = 0;
            work->mode++;
        }
        Obj_anim_step((UpdateActor *)work);
        break;
    }
}

extern s8 Scene_actor_signal;

/* Mode 2: holds animation 0x2A at step 7 for 15 frames (on the third it writes 3 to byte
   Scene_actor_signal, byte 7 of the scene's record), then plays animation 0xE and frees the actor. */
void Actor00_r3_mode2(OBJ_WORK *actor) {
    switch (actor->act) {
    case 0:
        Obj_anim_set(actor, 0x2A, 7);
        if ((s8)++actor->xC == 3) {
            Scene_actor_signal = 3;
        }
        if ((s8)((u8 *)actor)[0xC] == 0xF) {
            actor->act++;
        }
        break;
    case 1:
        Obj_anim_set(actor, 0xE, 0);
        actor->act++;
        break;
    case 2:
        if (actor->anim_end == -1) {
            Actor_free(actor);
        }
        Obj_anim_step((UpdateActor *)actor);
        break;
    }
}

/* Entry: runs the mode routine. */
void Actor00_r5_main(OBJ_WORK *obj) {
    Actor00_r5_mode_tbl[obj->mode](obj);
}

#include "stage_homing_vec.h"
extern u8 Actor00_r5_body_box[];

/* Mode 0: loads the model, sets life to 0x80 and the body box, keeps a point 0x100 ahead of itself at 0x374,
   and starts action 0 in mode 1. */
void Actor00_r5_init(ACTOR00_R5_WORK *work) {
    HomingVec pos;

    work->flags |= 2;
    Obj_model_set((s32)work, 0);
    *(s32 *)&work->scale_x = 0x02000200;
    *(s32 *)&work->scale_z = 0x200;
    work->color = 0x4210;
    work->state_flags = 0;
    *(s32 *)&work->blink_timer = 0;
    pos = *(HomingVec *)&work->x_fixed;
    *(HomingSVec *)&work->target_x = *(HomingSVec *)&work->x;
    Vec_move_by_heading(&work->target_x, &pos, work->heading, 0x100, 0, 0);
    work->life = 0x80;
    work->life_max = 0x80;
    work->life_before = 0x80;
    work->body_box = Actor00_r5_body_box;
    work->examine_box = 0;
    work->pitch = 0;
    work->roll = 0;
    *(s32 *)&work->speed_x = 0;
    *(s32 *)&work->speed_z = 0;
    work->mode = 1;
    work->act = 0;
    *(s16 *)&work->step = 0;
    Obj_anim_set(work, 0, 0);
    Actor00_r5_play((UpdateActor *)work);
}

extern void (*Actor00_r5_act_tbl[])(void *);

/* Mode 1: saves the pose, runs the action, returns to action 0 when flag 1 is set, animates and draws
   the shadow. */
void Actor00_r5_play(UpdateActor *actor) {
    saveActorPose(actor);
    *(s16 *)&((ACTOR00_R5_WORK *)actor)->random = rand();
    Actor00_r5_act_tbl[actor->step](actor);
    if (((ACTOR00_R5_WORK *)actor)->state_flags & 1) {
        actor->step = 0;
        *(s16 *)&((ACTOR00_R5_WORK *)actor)->step = 0;
        ((ACTOR00_R5_WORK *)actor)->state_flags &= 0xFFFE;
    }
    if (actor->prevAction != actor->action) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor00_r5_free alone has 144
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
void Actor00_r5_free(void) {
    ((void (*)())Actor_free)();
}

/* Waits with animation 0 while the face number at 0x110 changes from 9 to 0xA for a few frames at
   random intervals (probably a blink). */
void Actor00_r5_act_wait(ACTOR00_R5_WORK *actor) {
    u8 phase = actor->step;

    switch (phase) {
    case 0:
        actor->step = phase + 1;
        actor->face_no = 9;
        actor->anim_no = 0;
        actor->blink_timer = 0xA;
        break;
    case 1:
        if ((s16)--actor->blink_timer < 0) {
            actor->face_no = 0xA;
            actor->blink_timer = 5;
            actor->step++;
        }
        break;
    case 2:
        if ((s16)--actor->blink_timer < 0) {
            actor->face_no = 9;
            actor->blink_timer = (actor->random & 0x3F) + 0x10;
            actor->step--;
        }
        break;
    }
}

/* Plays animation 0x13 once with face 0xA, then goes back to animation 0 with face 9. What the
   gesture is has not been seen. */
void Actor00_r5_act1(ACTOR00_R5_WORK *actor) {
    u8 state = actor->step;

    switch (state) {
    case 0:
        actor->step = state + 1;
        actor->anim_no = 0x13;
        actor->face_no = 0xA;
        break;
    case 1:
        if (actor->anim_end < 0) {
            actor->anim_no = 0;
            actor->face_no = 9;
            actor->step++;
        }
        break;
    case 2:
        break;
    }
}

/* Once: starts animation 0x21 with face 7 and plays sound 0xDA. */
void Actor00_r5_act3(ACTOR00_R5_WORK *actor) {
    u8 step;

    step = actor->step;
    if (step == 0) {
        actor->step = (u8) (step + 1);
        actor->anim_no = 0x21;
        Sound_call2(0xDA, &actor->x);
        actor->face_no = 7;
    }
}

#include "stage_home_spot.h"
extern HomeSpot Actor00_r5_walk_spot_tbl[];
void Sce_flag_on(s32);

/* Walks, with blinking face and footstep sounds, to the spot its variant has in the table. Within
   about 45 units it stops and sets story flag 0x61A plus the variant. */
void Actor00_r5_act_walk(ACTOR00_R5_WORK *actor) {
    u16 speed;
    s32 dx;
    s32 dz;

    switch (actor->step) {
    case 0:
        actor->step++;
        actor->anim_no = 2;
        actor->speed_x = 0x80;
        speed = Actor00_r5_walk_spot_tbl[actor->variant].speed;
        actor->face_no = 9;
        actor->blink_timer = 0xA;
        actor->turn_rate = speed;
        break;
    case 1:
        if (--actor->blink_timer < 0) {
            if (actor->face_no == 9) {
                actor->face_no = 0xA;
                actor->blink_timer = 5;
            } else {
                actor->face_no = 9;
                actor->blink_timer = (actor->random & 0x1F) + 0x10;
            }
        }
        if (actor->anim_mark != 0) {
            Sound_call2(0xD7, (s16 *)(&actor->x));
        }
        actor->heading = ((u16)actor->heading + Vec_turn_step(&actor->x, &Actor00_r5_walk_spot_tbl[actor->variant], actor->heading, actor->turn_rate)) & 0xFFF;
        Obj_move_by_heading(actor, actor->speed_x, actor->speed_y, actor->speed_z);
        dx = actor->x - Actor00_r5_walk_spot_tbl[actor->variant].x;
        dz = actor->z - Actor00_r5_walk_spot_tbl[actor->variant].z;
        if (dx * dx + dz * dz < 0x800) {
            actor->anim_no = 0;
            actor->speed_x = 0;
            actor->step++;
            Sce_flag_on(actor->variant + 0x61A);
        }
        break;
    case 2:
        break;
    }
}

extern s32 (*Actor00_r6_mode_tbl[])();

/* Entry: runs the mode routine, then clears the hit word at 0x35C. */
void Actor00_r6_main(ACTOR00_R6_WORK *actor) {
    Actor00_r6_mode_tbl[actor->mode]();
    actor->state.hit_word = 0;
}

extern u8 Actor00_r6_init_body_box[];
void Actor00_r6_play(OBJ_WORK *work);
/* Mode 0 of routine 6: loads the model, life, body box and sight probe. The variant picks the first
   action: 0 waits, 1 jumps back, 2 starts in action 3 (the one used when life is gone), 3 starts
   in action 5 with animation 0x21. */
void Actor00_r6_init(ACTOR00_R6_WORK *work) {
    work->flags |= 2;
    Obj_model_set((s32)work, 0);
    *(s32 *)&work->scale_x = 0x02000200;
    *(s32 *)&work->scale_z = 0x200;
    work->color = 0x4210;
    work->pitch = 0;
    work->roll = 0;
    *(s32 *)&work->turn_speed = 0;
    *(s32 *)&work->speed_x = 0;
    *(s32 *)&work->speed_z = 0;
    work->state.work_flags = 0xE;
    work->state.unk_34C = 0;
    *(s32 *)&work->state.unk_350 = 0;
    work->state.hit_word = 0;
    work->state.unk_360 = 0;
    work->state.wait_timer = 0;
    Sight_probe_init(&work->state.sight_probe, 0, -0x60);
    work->life_before = work->life_max = work->life = Actor_param_tbl[work->kind][0x18];
    work->body_box = Actor00_r6_init_body_box;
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
        break;
    case 2:
        work->mode = 1;
        work->act = 3;
        *(s16 *)&work->step = 0;
        Obj_anim_set(work, 0, 0);
        break;
    case 3:
        work->mode = 1;
        work->act = 5;
        *(s16 *)&work->step = 0;
        Obj_anim_set(work, 0x21, 0);
        break;
    }
    Actor00_r6_play(work);
}

extern void (*Actor00_r6_act_tbl[])(u8 *);
s32 Sight_probe_check(s32, s32);
s32 Actor00_r6_damage_take(ACTOR00_R6_WORK *work);

typedef struct {
    u16 flags;
    s16 random;
    u8 pad4[0xA - 4];
    s16 wait;
    ActorVector mark;
    s32 markWork[4];
    u8 seen[4];
} State_8010C37C;

#define actor ((UpdateActor *)arg)

/* Mode 1: saves the pose, sets flag 0x10 while the sight probe sees the player (not tested with flag
   0x20), takes damage with flag 4 and runs the action. When an action is done, actions 0, 1, 2, 4 and
   5 are followed by action 4. Animates, draws the shadow and, with flag 2, adds a hit sphere whose
   last argument is 0x80 once flag 0x20 is set. */
void Actor00_r6_play(OBJ_WORK *arg) {
    State_8010C37C *work;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->color = 0x4210;
    ((State_8010C37C *)&actor->state)->random = rand();
    work = (State_8010C37C *)&actor->state;
    if (!(work->flags & 0x20) && Sight_probe_check((s32)work->seen, (s32)actor)) {
        work->flags |= 0x10;
    } else {
        work->flags &= 0xFFEF;
    }
    if (work->flags & 4) {
        Actor00_r6_damage_take(arg);
    }
    Actor00_r6_act_tbl[actor->step](arg);
    if (work->flags & 1) {
        switch (actor->step) {
        case 0:
        case 1:
        case 2:
        case 4:
        case 5:
            actor->step = 4;
            break;
        }
        *(s16 *)&arg->step = 0;
        work->flags &= 0xFFFE;
    }
    if (work->wait) {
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
    if (actor->flags & 1) {
        if (work->flags & 2) {
            work->mark = actor->pos;
            work->mark.y -= 0x28;
            if (work->flags & 0x20) {
                Hit_sphere_add(&work->mark, 0x28, 0, 0x8000, arg->id, work->markWork, 0x04000000, 0x800000, 0x80);
            } else {
                Hit_sphere_add(&work->mark, 0x28, 0, 0x8000, arg->id, work->markWork, 0x04000000, 0x800000, 0);
            }
        }
    }
}
#undef actor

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

/* Trap mode 2: frees the actor. */
void Actor00_r6_free(void) {
    ((void (*)())Actor_free)();
}

/* Waits, holding animation 0, until flag 0x10 is set or the hit word shows damage; then marks the
   action done. */
void Actor00_r6_act_wait(ACTOR00_R6_WORK *actor) {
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

/* Leaps forward: crouches, rises and falls along an arc, lands, recovers, then marks the action done
   and sets flag 8. */
void Actor00_r6_act_leap(HopActor *actor) {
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
            state->flags |= 9;
        }
        break;
    }
}

RODATA_FILE(03);
/* Leaps back: crouches for four frames, leaps away from where it faces (the rise grows by 8 a frame
   from a negative start), lands, waits and gets up; then the action is done.
   In stage 2 the new count stays in a whole-number local, read without its sign: reading the field
   back after `tick--` would extend the sign first, two instructions more. */
void Actor00_r6_act_leap_back(Actor_8010AECC *actor) {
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
            state->flags |= 0x9;
            actor->x110 = 6;
        }
        break;
    }
}

extern u8 Actor00_r6_die_drop_tick_tbl[];
extern u8 Actor00_r6_die_part_tbl[][4];

/* The action for no life left, as in routine 1: hops, can throw out pickups on later landings, then
   lies starting puffs (none after the third drop) until a hit with bit 0x20000000 starts a hop. Unlike
   routine 1 it frees the actor here once it is far away and not marked as on screen. */
void Actor00_r6_act_die(Actor_8010B0C4 *actor) {
    State_8010B0C4 *state = &actor->state;
    s32 i;
    EFFECT83_WORK *effect;
    s32 hit;

    switch (actor->stage) {
    case 4:
        if (!(state->hit & 0x20000000)) {
            if (state->tick == Actor00_r6_die_drop_tick_tbl[actor->sub] && state->dropped < 3) {
                for (i = 0; i < 4; i++) {
                    effect = Effect_alloc();
                    if (effect == NULL) {
                        break;
                    }
                    effect->flags = 3;
                    effect->kind = 0x83;
                    effect->variant = 0;
                    effect->pos_x = actor->parts[Actor00_r6_die_part_tbl[actor->sub][i]].x;
                    effect->pos_y = actor->parts[Actor00_r6_die_part_tbl[actor->sub][i]].y - i * 0xC;
                    effect->pos_z = actor->parts[Actor00_r6_die_part_tbl[actor->sub][i]].z;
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
    if (*(u32 *)((u8 *)actor + 0x80) > 0x800000 && !(*((u8 *)actor + 6) & 0x80)) {
        Actor_free(actor);
    }
}

/* Runs away from the player, with footstep sounds: turns its heading to point away from them and moves forward.
   On a wall or a drop of more than 0x10 it goes back and turns round. On a frame where the random halfword is a
   multiple of 0x200 it changes to action 1, the leap forward. */
void Actor00_r6_act_back_away(ACTOR00_R6_WORK *actor) {
    ACTOR00_R6_STATE *state = &actor->state;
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
        if ((hit & 0xF00) || actor->y - actor->prev_y > 0x10) {
            *(ActorVector *)&actor->x = *(ActorVector *)&actor->prev_x;
            *(ActorFixed *)&actor->x_fixed = *(ActorFixed *)&actor->prev_x_fixed;
            actor->heading = ((u16)actor->heading + 0x800) & 0xFFF;
        }
        if (!(state->random & 0x1FF)) {
            actor->act = 1;
            *(s16 *)&actor->step = 0;
        }
        break;
    }
    if (actor->anim_frame == 0 || actor->anim_frame == 8) {
        Sound_call2(0xD7, (s16 *)(&actor->x));
    }
}

/* Leaps forward, faster and higher than action 1: crouch, arc, landing sound, recovery; then the
   action is done. The first action of variant 3. */
void Actor00_r6_act_leap_high(HopActor *actor) {
    HopState *state = &actor->state;
    s32 contact;
    s32 wait = 0xC;

    switch (actor->step) {
    case 0:
        actor->step++;
        actor->action = 0x21;
        actor->speedX = 0x12;
        actor->speedY = -0x40;
        actor->x110 = 7;
        state->timer = 4;
        state->x8 = 0;
        state->flags &= ~8;
    case 1:
        if (--state->timer >= 0) {
            if (state->timer < 2) {
                Obj_move_by_heading(actor, actor->speedX, actor->speedY, 0);
                Obj_map_collide(actor);
            }
            break;
        }
        state->timer = wait;
        actor->action = 0x22;
        actor->step++;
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
                state->timer = 0x12;
                actor->action = 0x23;
                actor->step++;
                Sound_call(0xD8, 0, 0);
            }
        }
        break;
    case 3:
        if (--state->timer < 0) {
            actor->x110 = 6;
            state->flags |= 9;
        }
        break;
    }
}

extern u8 Actor00_r6_damage_part_tbl[];

/* Takes the damage in the hit word; only hits with a bit of 0x38000000 lower the life. At no life
   left it starts four puffs and sets action 3. Otherwise, with flag 8, a hit with bit 0x20000000 or
   enough added-up damage (parameter byte 0x19) turns the actor and sets action 2 (leap back) for a hit from
   the front or action 1 (leap forward) for one from behind. Flashes the colour. Returns 1 always. */
s32 Actor00_r6_damage_take(ACTOR00_R6_WORK *work) {
    ACTOR00_R6_STATE *st = &work->state;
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
                    joint1 = (u8 *)work + Actor00_r6_damage_part_tbl[i] * 8;
                    part->pos_x = joint1->joint_x;
                    joint2 = (u8 *)work + Actor00_r6_damage_part_tbl[i] * 8;
                    part->pos_y = joint2->joint_y - i * 12;
                    joint3 = (u8 *)work + Actor00_r6_damage_part_tbl[i] * 8;
                    part->pos_z = joint3->joint_z;
                }
                work->act = 3;
                *(s16 *)&work->step = 0;
            }
            if (st->work_flags & 8) {
                st->damage_sum += damage;
                if ((st->hit_word & 0x20000000) || st->damage_sum >= Actor_param_tbl[work->kind][0x19]) {
                    Sound_call2(0xA2, (void *)(&work->x));
                    turn = Hit_side_calc(&work->x, &st->held_shot, work->heading, 0);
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
s32 Npc_player_near_check(NPC_WORK *, s16, s32);
void Npc_talk_try(NPC_WORK *);
extern void (*Npc_act_tbl[])(UpdateActor *);

/* One frame of a townsperson; does nothing while the player is out of its range.
 * Takes an examine by the player, runs the action for byte 9, then keeps the actor
 * on the floor (unless options bit 5), steps the animation and queues its shadow. */
void Npc_play(UpdateActor *actor) {
    ActorParams *params = &Npc_shadow_tbl[actor->kind];
    UpdateState *state = &actor->state;

    if (!(Npc_player_near_check((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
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
    } else if (Npc_player_near_check((void *) actor, 0x40, 0x64) & 0xFF) {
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
        if (Npc_player_near_check(actor, 0x40, 0x64) & 0xFF) {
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
    } else if ((u8)Npc_player_near_check((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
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
        if ((u8)Npc_player_near_check((void *)actor, 0x40, 0x64)) {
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
        if (Npc_player_near_check(actor, 0x40, 0x64) & 0xFF) {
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

    if ((u8)Npc_player_near_check((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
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

/* Wander step 4: moves the townsperson while turning them by 0x80 a frame, so in a circle, until the timer ends and
   step 1 picks again. If the player is just ahead, saves step and animation and goes to step 6. */
void Npc_act_wander_circle(NPC_WORK *actor) {
    u16 timer;
    u8 savedStep;

    if (Npc_player_near_check(actor, 0x40, 0x64) & 0xFF) {
        savedStep = actor->step;
        actor->step = 6U;
        actor->u.wander.saved_step = (s16) savedStep;
        actor->u.wander.saved_anim = (s16) actor->anim_no;
        actor->anim_no = Npc_idle_anim_get(actor->kind);
        return;
    }
    timer = (u16)actor->timer - 1;
    actor->timer = timer;
    if ((timer << 0x10) == 0) {
        actor->step = 1U;
    }
    Obj_move_by_heading(actor, (s32) actor->speed_x, 0, 0);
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

/* A talk action of the townspeople: runs the routine for the talk step in byte 0x34B. */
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

/* A talk action of the townspeople: runs the routine for the talk step in byte 0x34B. */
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

/* A talk action of the townspeople: runs the routine for the talk step in byte 0x34B. */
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
    if ((u8)Npc_player_near_check((struct ACTOR_WORK *)actor, 0xFA, 0xC8)) {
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

/* A talk action of the townspeople: runs the routine for the talk step in byte 0x34B. */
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

/* A talk action of the townspeople: runs the routine for the talk step in byte 0x34B. */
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
s32 Npc_player_near_check(NPC_WORK *obj, s16 ahead, s32 range) {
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

/* Entry: runs the mode routine. */
void Actor05_r3_main(OBJ_WORK *obj) {
    Actor05_r3_mode_tbl[obj->mode](obj);
}

typedef struct { s32 w[4]; } Block8010FE4C;
extern void Actor05_r3_play(ACTOR05_R3_WORK *actor);

/* Mode 0 of routine 3: loads the model (by variant when that is not 0), clears the work fields, gives
   no life or body box, starts animation 2 and runs the first frame of mode 1. */
void Actor05_r3_init(ACTOR05_R3_WORK *actor) {
    ACTOR05_R3_STATE *sub = &actor->state.work_flags;
    s32 saved[4];

    actor->flags |= 2;
    if (actor->variant != 0) {
        Obj_model_set((s32) actor, (s32) (&actor->variant));
    } else {
        Obj_model_set((s32) actor, 0);
    }
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x200;
    actor->color = 0x4210;
    sub->work_flags = 0;
    *(s32 *)&sub->turn_timer = 0;
    *(Block8010FE4C *) saved = *(Block8010FE4C *)&actor->x_fixed;
    sub->target_x = -0xDFC;
    sub->target_z = 0x190;
    sub->target_y = 0;
    sub->head_yaw = 0;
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
    *(s16 *)&actor->step = 0;
    Obj_anim_set(actor, 2, 0);
    Actor05_r3_play(actor);
}

/* Mode 1: saves the pose, runs the action (flag 1 frees the actor), animates, hands the angle at
   0x372 to the model build (probably a turned head), draws the shadow and queues the actor for the
   test against solid objects. */
void Actor05_r3_play(ACTOR05_R3_WORK *actor) {
    extern void (*Actor05_r3_act_tbl[])(u8 *);
    void Obj_anim_set_pose(u8 *, s32, s32);
    void Obj_anim_step_pose(u8 *);
    void Obj_model_build_yaw(u8 *);

    actor->prev_anim = actor->anim_no;
    *(HomeShortVec *)&actor->prev_x = *(HomeShortVec *)&actor->x;
    *(HomeLongVec *)&actor->prev_x_fixed = *(HomeLongVec *)&actor->x_fixed;
    *(HomeShortVec *)&actor->prev_pitch = *(HomeShortVec *)&actor->pitch;
    actor->color = 0x4210;
    actor->state.random = rand();
    Actor05_r3_act_tbl[actor->act](actor);
    if (actor->state.work_flags & 1) {
        Actor_free(actor);
        *(s16 *)&actor->step = 0;
        actor->state.work_flags &= 0xFFFE;
    }
    if (actor->prev_anim != actor->anim_no) {
        Obj_anim_set_pose(actor, actor->anim_no, 0);
    } else {
        Obj_anim_step_pose(actor);
    }
    *(s16 *)0x1F800132 = (u16)actor->state.head_yaw;
    Obj_model_build_yaw(actor);
    if (actor->flags & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    Obj_solid_add((UpdateActor *)actor, 1, -1, 0);
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor00_r1_trap_free alone has 144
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
void Actor00_r1_trap_free(void) {
    ((void (*)())Actor_free)();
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
void Actor05_r3_act_anim0(BOSS_WORK *actor) {
    if (actor->phase == 0) {
        actor->phase++;
        actor->flags = 0;
    }
}

/* Action 1: plays animation 0x13 once, then changes to action 4. */
void Actor05_r3_act_anim13(OBJ_WORK *work) {
    switch (work->step) {
    case 0:
        work->step++;
        work->anim_no = 0x13;
        break;
    case 1:
        if (work->anim_end < 0) {
            work->act = 4;
            *(s16 *)&work->step = 0;
        }
        break;
    }
}

/* Action 2: plays animation 0x11 once, then returns to animation 0 and sets story flag 0x61F. */
void Actor05_r3_act_anim11(OBJ_WORK *actor) {
    u8 state = actor->step;

    switch (state) {
    case 0:
        actor->step = state + 1;
        actor->anim_no = 0x11;
        break;
    case 1:
        if (actor->anim_end < 0) {
            actor->step = state + 1;
            actor->anim_no = 0;
            Sce_flag_on(0x61F);
        }
        break;
    case 2:
        break;
    }
}

/* Action 3: plays animation 0x12 once, then returns to animation 0. */
void Actor05_r3_act_anim12(OBJ_WORK *work) {
    u8 step = work->step;

    switch (step) {
    case 0:
        work->step = step + 1;
        work->anim_no = 0x12;
        break;
    case 1:
        if (work->anim_end < 0) {
            work->step = step + 1;
            work->anim_no = 0;
        }
        break;
    case 2:
        break;
    }
}

RODATA_FILE(04);
/* Action 5: with animation 1, turns toward the player for 0x28 frames; then, with animation 0, turns
   only the angle at 0x372 toward the player for 0x14 frames. */
void Actor05_r3_act_turn(ACTOR05_R3_WORK *actor) {
    ACTOR05_R3_STATE *work = &actor->state;
    PLAYER_WORK *player = (u8 *)&Player_work;
    s32 heading;

    switch (actor->step) {
    case 0:
        actor->anim_no = 1;
        actor->turn_speed = 0x20;
        actor->step++;
        work->turn_timer = 0x28;
    case 1:
        actor->heading = (actor->heading + Vec_turn_step(&actor->x, &player->x, actor->heading, actor->turn_speed)) & 0xFFF;
        if (--work->turn_timer == 0) {
            actor->step++;
        }
        break;
    case 2:
        actor->anim_no = 0;
        actor->step++;
        work->turn_timer = 0x14;
        break;
    case 3:
        heading = actor->heading + work->head_yaw;
        work->head_yaw = (work->head_yaw + Vec_turn_step(&actor->x, &player->x, heading & 0xFFF, actor->turn_speed)) & 0xFFF;
        if (--work->turn_timer == 0) {
            actor->step++;
        }
        break;
    case 4:
        break;
    }
}

#define actor_8010A914 ((u8 *)arg)
/* Talking animation: starts animation 0; plays animation 8 when the text system raises flag 0x200000 of
 * Moji_flag, and returns to animation 0 when that one ends. */
void Actor05_r3_act_talk(ACTOR05_R3_WORK *arg) {
    u8 step = actor_8010A914[0xA];

    switch (step) {
    case 0:
        actor_8010A914[0xA] = step + 1;
        actor_8010A914[0xAC] = 0;
    case 1:
        if (*(s32 *)&Moji_flag & 0x200000) {
            actor_8010A914[0xAC] = 8;
            actor_8010A914[0xA]++;
        }
        break;
    case 2:
        if (((ACTOR05_R3_WORK *)actor_8010A914)->anim_end < 0) {
            actor_8010A914[0xA] = step - 1;
            actor_8010A914[0xAC] = 0;
        }
        break;
    }
}
#undef actor_8010A914

extern void (*Actor07_r7_mode_tbl[])(u8 *, void *, u8 *);
extern s8 Scene_work;

/* Entry of actor 0x07, routine 7: saves the pose, runs the mode routine with the scene's record and
   the work area at 0x348, and draws a large shadow. */
void Actor07_r7_main(ACTOR07_R7_WORK *actor) {
    *(W5Vec16 *)&actor->prev_x = *(W5Vec16 *)&actor->x;
    *(W5Vec32 *)&actor->prev_x_fixed = *(W5Vec32 *)&actor->x_fixed;
    *(W5Vec16 *)&actor->prev_pitch = *(W5Vec16 *)&actor->pitch;
    Actor07_r7_mode_tbl[actor->mode](actor, &Scene_work, &actor->speed_timer);
    Shadow_queue_obj((UpdateActor *)actor, 0x100, 0x200, 0);
}

/* Mode 0: loads the model, puts the actor 0x4C0 above the floor under it, sets its downward speed to
   8.5 (16.16) and goes to mode 1. */
void Actor07_r7_init(ACTOR07_R7_WORK *actor, s32 unused, ACTOR07_R7_FROM_348 *motion) {
    s32 y;

    actor->flags |= 2;
    Obj_model_set((s32)actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x200;
    actor->color = 0x4210;
    actor->body_box = 0;
    y = (u16)actor->y + Obj_ground_height_get(actor) - 0x4C0;
    actor->y = y;
    actor->y_fixed = y << 16;
    motion->rise_speed = 0x88000;
    motion->speed_timer = 0;
    Obj_anim_set(actor, 0, 0);
    actor->mode++;
}

/* Mode 1: comes down, losing half a unit of speed every 16 frames. Once stopped, it waits for scene
   byte 9 to be 4 and the scene word at 0x10 to reach 0x79, then goes to mode 2. */
void Actor07_r7_play(ACTOR07_R7_WORK *actor, SCENE_WORK *scene, ACTOR07_R7_FROM_348 *motion) {
    s32 speed;
    u16 timer;

    speed = motion->rise_speed;
    if (speed > 0x8000) {
        actor->y += speed >> 0x10;
        actor->y_fixed += motion->rise_speed;
        timer = motion->speed_timer + 1;
        motion->speed_timer = timer;
        if ((s16) timer == 0x10) {
            motion->speed_timer = 0U;
            motion->rise_speed -= 0x8000;
        }
    } else if ((scene->part == 4) && (scene->cue_time >= 0x79)) {
        motion->joint_angle = 0;
        motion->joint_speed = 0xE;
        motion->joint_timer = 0;
        actor->mode += 1;
    }
    Obj_anim_step(actor);
}

/* Mode 2: raises an angle, ever faster, to 0x600 and hands it to the model build (which part turns is
   not known); on arrival sets scene byte 7. Goes to mode 3 when scene byte 9 is 6 and the scene word
   at 0x10 is over 0xA. */
void Actor07_r7_mode2(ACTOR07_R7_WORK *actor, SCENE_WORK *scene, ACTOR07_R7_FROM_348 *motion) {
    if (scene->x7 == 0) {
        if (motion->joint_angle < 0x600) {
            s32 count = motion->joint_timer;

            motion->joint_angle += motion->joint_speed;
            motion->joint_timer = ++count;
            if (!(count & 3)) {
                motion->joint_speed += 0x14;
            }
        } else {
            motion->joint_angle = 0x600;
            motion->joint_speed = 0xE;
            motion->joint_timer = 0;
            scene->x7 = 1;
        }
    }
    if (scene->part == 6 && scene->cue_time > 0xA) {
        actor->mode++;
    }
    Obj_anim_step_pose(actor);
    *(u16 *)0x1F800130 = (u16)motion->joint_angle;
    Obj_model_build_yaw(actor);
}

void Obj_anim_step_pose(u8 *);
void Obj_model_build_yaw(u8 *);

/* Mode 3: brings the same angle back down to 0, ever faster. When scene byte 9 is 6 and the scene word
   at 0x10 reaches 0x33, sets the speed to 1.0 and goes to mode 4. */
void Actor07_r7_mode3(ACTOR07_R7_WORK *actor, SCENE_WORK *scene, ACTOR07_R7_FROM_348 *motion) {
    s16 angle;
    s32 unused[1];

    angle = motion->joint_angle;
    if (angle > 0) {
        s32 count = motion->joint_timer;
        s32 speed = motion->joint_speed;
        count++;
        motion->joint_angle = angle - speed;
        motion->joint_timer = count;
        if (!(count & 3)) {
            motion->joint_speed += 0x14;
        }
    } else {
        motion->joint_angle = 0;
    }
    if (scene->part == 6 && scene->cue_time >= 0x33) {
        motion->speed_timer = 0;
        motion->rise_speed = 0x10000;
        actor->mode++;
    }
    Obj_anim_step_pose(actor);
    *(u16 *)0x1F800130 = (u16)motion->joint_angle;
    Obj_model_build_yaw(actor);
}

/* Mode 4: rises, gaining half a unit of speed every 5 frames. Nothing here ends it. */
void Actor07_r7_rise(ACTOR07_R7_WORK *actor, s32 unused, ACTOR07_R7_FROM_348 *state) {
    s32 rise = ((s16 *)&state->rise_speed)[1];

    actor->y -= rise;
    actor->y_fixed -= state->rise_speed;
    if ((s16)++state->speed_timer == 5) {
        state->speed_timer = 0;
        state->rise_speed += 0x8000;
    }
    Obj_anim_step((UpdateActor *)actor);
}

extern void (*Actor0C_r6_mode_tbl[])(UpdateActor *);

/* Entry of actor 0x0C, routine 6: saves the pose, runs the mode routine, animates (steps the animation
   while work flag 1 is set, else holds it at the step in seq0) and draws the shadow. */
void Actor0C_r6_main(UpdateActor *actor) {
    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->color = 0x4210;
    *(s16 *)((u8 *)actor + 0x34A) = rand();
    Actor0C_r6_mode_tbl[actor->routine](actor);
    if (actor->prevAction != actor->action) {
        Obj_anim_set(actor, actor->action, 0);
    } else if (actor->state.flags & 1) {
        Obj_anim_step(actor);
    } else {
        Obj_anim_set(actor, actor->action, actor->seq0);
    }
    Shadow_queue_obj(actor, 0x30, 0x200, 0);
}

/* Mode 0: loads the model of actor kind 0 (the kind byte is 0 during the load, then 0xC again), sets
   work flag 1, starts animation 9 and goes to mode 1. */
void Actor0C_r6_init(ACTOR0C_R6_WORK *actor) {
    actor->kind = 0;
    actor->flags = (u8) (actor->flags | 2);
    Obj_model_set((s32) actor, 0);
    actor->kind = 0xC;
    actor->scale_z = 0x200;
    actor->pitch = 0;
    actor->roll = 0;
    *(s32 *)&actor->turn_a = 0;
    *(s32 *)&actor->scale_x = 0x02000200;
    actor->state.work_flags = 1;
    *(s32 *)&actor->state.frame_count = 0;
    Obj_anim_set(actor, 9, 0);
    actor->mode++;
}

/* Mode 1: byte 0xA picks a behaviour, set up when byte 0xB is 0: 0 walks forward; 1 stands and changes
   face at fixed counts; 2 spins round. The cue routines of scene 6 write both bytes. */
void Actor0C_r6_play(ACTOR0C_R6_WORK *actor) {
    ACTOR0C_R6_STATE *state = &actor->state;
    s32 count;

    if (actor->behaviour_ready == 0) {
        actor->behaviour_ready = 1;
        actor->state.frame_count = 0;
        switch (actor->step) {
        case 0:
            actor->anim_no = 9;
            actor->face_no = 7;
            actor->speed_x = 0xC0;
            Obj_move_by_heading(actor, 0xC0, 0, 0);
            break;
        case 1:
            actor->anim_no = 0;
            actor->face_no = 6;
            actor->speed_x = 0;
            break;
        case 2:
            actor->anim_no = 9;
            actor->face_no = 7;
            break;
        }
    } else {
        count = actor->state.frame_count + 1;
        actor->state.frame_count = count;
        switch (actor->step) {
        case 0:
            Obj_move_by_heading(actor, actor->speed_x, 0, 0);
            break;
        case 1:
            if ((s16)count == 5 || (s16)count == 0xF) {
                actor->face_no = 7;
            }
            if ((s16)state->frame_count == 0xA || (s16)state->frame_count == 0x14) {
                actor->face_no = 6;
            }
            break;
        case 2:
            actor->heading = ((u16)actor->heading + 0x100) & 0xFFF;
            break;
        }
    }
}

void Big_actor_free();

/* Mode 2: gives the slot back with Big_actor_free. That is right for a big actor only: for a record of the
   smaller actor pool it clears the in-use byte but marks no slot, so the slot stays taken until the whole pool
   is freed or cleared. */
void Actor0C_r6_mode2(void) {
    Big_actor_free();
}

extern void (*Actor10_variant_tbl[])(UpdateActor *);

/* Once a frame: keeps the last pose, runs the routine picked by the variant (byte 3) and queues the shadow
   while drawn. */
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
void Actor10_flyer_blocked_try(UpdateActor *, u32);

RODATA_FILE(05);
/* Frame routine of the flying form: the shared wander, back away, take off and circle routine of the
 * flyer header, with this object's own seven helpers. */
void Actor10_flyer_run(UpdateActor *actor) {
    updateWanderingFlyer(actor, Actor10_setup, Actor10_parts12_show_set, Actor10_part3_show_set,
                         Actor10_flyer_move, Actor10_flyer_spin_pick, Actor10_flyer_player_watch,
                         Actor10_flyer_blocked_try);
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
extern void Obj_model_build_rot(ENEMY_WORK *);
extern s32  Sce_flag_test(s32);

/* A third genus in this cluster: the boss/enemy work struct. Kept separate from
 * ENEMY_WORK above because its `step` is at 0x9 (not 0xB) and its targetAngle is
 * at 0x34A (not 0x66) -- merging would silently move fields. */

extern void  Sound_call2(s32, s16 *);

/* Counts the frames on which the flyer touched a wall (the count is not cleared between them). On the
   61st it aims about half a turn round and changes to routine 8, which turns there. */
void Actor10_flyer_blocked_try(UpdateActor * actor, u32 contact) {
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
void Actor10_flyer_sink_unused(ENEMY_WORK *actor) {
    actor->unk46 += 4;
    actor->speed += 0x20;
    if (actor->speed > 0x400) {
        actor->speed = 0x400;
    }
    Obj_anim_step_pose(actor);
    Obj_model_build_rot(actor);
}

typedef struct { s16 x, y, z, pad; } PoseVec16;
typedef struct { s32 x, y, z, pad; } PoseVec32;
extern void (*Actor10_r1_mode_tbl[])();

/* Saves the pose and runs the routine for byte 8 from a table. In some programs no call or table reaches this
   function. */
void Actor10_r1_main(OBJ_WORK *actor) {
    *(PoseVec16 *)&actor->prev_x = *(PoseVec16 *)&actor->x;
    *(PoseVec32 *)&actor->prev_x_fixed = *(PoseVec32 *)&actor->x_fixed;
    *(PoseVec16 *)&actor->prev_pitch = *(PoseVec16 *)&actor->pitch;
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

typedef struct { s16 x, y, z, pad; } Vec_80111898;
typedef struct { s32 x, y, z, pad; } Fixed_80111898;
typedef struct { s32 m[8]; } Matrix_80111898;

typedef struct Actor_80111898 Actor_80111898;

typedef struct {
    u16 flags;
    s16 random;
    u8 pad04[4];
    u16 color;
    u8 pad0A[2];
    Vec_80111898 markPos;
    s32 hit;
    u8 pad18[0x34 - 0x18];
    Actor_80111898 *owner;
    u8 pad38[8];
    s16 bend[2];
    Actor_80111898 *rider;
    s32 joint;
} Work_80111898;

struct Actor_80111898 {
    u8 flags;
    u8 area;
    u8 pad02[6];
    u8 state;
    u8 pad09[6];
    u8 drawFlags;
    u8 pad10[4];
    Vec_80111898 pos;
    Fixed_80111898 fixed;
    Vec_80111898 lastPos;
    Fixed_80111898 lastFixed;
    u8 pad44[0x10];
    Vec_80111898 rot;
    Vec_80111898 lastRot;
    u8 pad64[0xAC - 0x64];
    u8 anim;
    u8 lastAnim;
    u8 padAE[0x15E - 0xAE];
    s16 tint;
    u8 pad160[0x180 - 0x160];
    Vec_80111898 parts[13];
    Matrix_80111898 matrices[10];
    Work_80111898 work;
};

#define ANGLES_80111898 ((Vec_80111898 *)0x1F800120)

/* A jointed actor that rides on another one (its base). Each frame: keeps the last pose, follows the base,
 * runs its mode, steps the animation, pitches the two gun arms, carries the rider in it and adds its hit sphere.
 * Work flags: 4 aim the arms, 0x20 follow the base, 0x40 no solid-object test, 0x80 carries the rider. */
void Actor1A_main(void *arg) {
    extern void (*Actor1A_mode_tbl[])();
    extern Matrix_80111898 Actor1A_aim_matrix;
    extern Matrix_80111898 Actor1A_aim_inv_matrix;
    extern Matrix_80111898 Actor1A_joint_rot_matrix;
    extern Matrix_80111898 Actor1A_aim_joint_matrix;
    extern Matrix_80111898 Actor1A_joint_local_matrix;
    s32 RotMatrix();
    void Vec_fixed_to_short();
    void Obj_anim_set_pose();
    extern s32 MulMatrix0();
    extern s32 TransposeMatrix();
    Actor_80111898 *actor = arg;
    Work_80111898 *work;

    if (actor->state == 0) {
        Actor1A_mode_tbl[0]();
    }
    actor->lastAnim = actor->anim;
    actor->lastPos = actor->pos;
    actor->lastFixed = actor->fixed;
    actor->lastRot = actor->rot;
    work = &actor->work;
    if (actor->drawFlags & 2) {
        actor->tint = 0x7FFF;
        actor->drawFlags &= ~2;
    } else {
        actor->tint = 0x4210;
    }
    work->random = rand();
    if (work->flags & 0x20) {
        actor->pos = work->owner->parts[0];
        actor->fixed.x = actor->pos.x << 16;
        actor->fixed.y = actor->pos.y << 16;
        actor->fixed.z = actor->pos.z << 16;
        actor->rot.y = (actor->rot.y + (work->owner->rot.y - work->owner->lastRot.y)) & 0xFFF;
    }
    Actor1A_mode_tbl[actor->state](actor);
    if (actor->lastAnim != actor->anim) {
        ((void (*)(void *, s32, s32))Obj_anim_set_pose)(actor, actor->anim, 0);
    } else {
        Obj_anim_step_pose((u8 *)actor);
    }
    if (work->flags & 4) {
        for (work->joint = 3; work->joint < 7; work->joint += 2) {
            ANGLES_80111898[work->joint].x = work->bend[work->joint >> 2];
            ANGLES_80111898[work->joint].y = 0;
            ANGLES_80111898[work->joint].z = 0;
            RotMatrix(ANGLES_80111898, &Actor1A_aim_matrix);
            TransposeMatrix(&Actor1A_aim_matrix, &Actor1A_aim_inv_matrix);
            RotMatrix(&ANGLES_80111898[work->joint], &Actor1A_joint_rot_matrix);
            MulMatrix0(&Actor1A_aim_matrix, &Actor1A_joint_rot_matrix, &Actor1A_aim_joint_matrix);
            MulMatrix0(&Actor1A_aim_inv_matrix, &actor->matrices[work->joint], &Actor1A_joint_local_matrix);
            MulMatrix0(&Actor1A_aim_joint_matrix, &Actor1A_joint_local_matrix, &actor->matrices[work->joint]);
        }
    }
    Obj_model_build_yaw((u8 *)actor);
    if (actor->flags & 2) {
        Shadow_queue_obj((void *)actor, 0x80, 0x200, 1);
    }
    if (!(work->flags & 0x40)) {
        Obj_solid_add((void *)actor, 1, -1, 0x1000008);
    }
    if (work->flags & 0x80) {
        work->rider->fixed.x = actor->parts[0].x << 16;
        work->rider->fixed.z = actor->parts[0].z << 16;
        Vec_fixed_to_short(&work->rider->fixed, &work->rider->pos);
    }
    if ((actor->flags & 1) && (work->flags & 8)) {
        work->markPos = actor->parts[0];
        work->markPos.y += 0x38;
        Hit_sphere_add(&work->markPos, 0x100, 0, 0x8000, actor->area, &work->hit, work->color | 0x4880000, 0x800000, 0);
    }
    work->hit = 0;
}
#undef ANGLES_80111898

typedef struct { s16 v[4]; } Vec80111CEC;
extern void *Obj_work_get(s8);
extern u8 Actor1A_body_box[];
extern s32 Actor1A_attack_turn;

/* Sets up heading, model, sight probe and animation and finds the base (byte 0xD). Starts in mode 5 aiming when
 * bit 0x04 of the base's byte 0xF is set, else in play (variant 2 attacks in turns, the others wait), then creates
 * the actor of kind 0 that rides inside. */
void Actor1A_init(ACTOR1A_WORK *actor) {
    ACTOR1A_STATE *work = &actor->state;
    OBJ_WORK *base;
    OBJ_WORK *rider;
    s32 height;

    if (actor->variant & 0x40) {
        actor->state.act_flags = 0x200;
    } else {
        actor->state.act_flags = 0;
    }
    actor->pitch = 0;
    actor->roll = 0;
    *(s32 *)&actor->turn_a = 0;
    *(s32 *)&actor->speed_x = 0;
    *(s32 *)&actor->speed_z = 0;
    actor->flags |= 2;
    actor->variant &= 0x1F;
    actor->heading = (actor->xC << 9) & 0xE00;
    actor->xC &= 0xF0;
    Obj_model_set((s32) actor, (s32) (&actor->variant));
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x200;
    *(s32 *)&work->attack_timer = 0;
    *(s32 *)&work->anim_start = 0;
    work->unk_33C = 0;
    work->unk_340 = 0;
    work->act_flags |= 0xB2;
    base = Obj_work_get(actor->link_id);
    work->base = base;
    Sight_probe_init((u8 *)work + 0x24, Actor_param_tbl[base->kind][0xF], -0x60);
    work->arm_pitches = &work->left_arm_pitch;
    work->left_arm_pitch = 0;
    work->right_arm_pitch = 0;
    work->unk_370 = 0;
    work->blast = 0;
    work->unk_378 = 0;
    work->target = 0;
    /* 0x380 and 0x384 of the actor, past the end of its record; what they are is not known */
    M2C_FIELD(work, s32 *, 0x58) = 0;
    M2C_FIELD(work, s32 *, 0x5C) = 0;
    work->aim_timer = 0;
    actor->life = 0;
    actor->life_max = 0;
    actor->life_before = 0;
    actor->body_box = Actor1A_body_box;
    actor->examine_box = 0;
    height = Obj_ground_height_get(actor);
    actor->y = height;
    actor->y_fixed = height << 16;
    if ((work->base)[0xF] & 4) {
        actor->mode = 5;
        actor->act = 4;
        *(s16 *)&actor->step = 0;
    } else {
        s32 type = actor->variant;

        actor->mode = 1;
        if (type == 2) {
            actor->act = 3;
            Actor1A_attack_turn = type;
            *(s16 *)&actor->step = 0;
        } else {
            actor->act = 1;
            *(s16 *)&actor->step = 0;
        }
    }
    Obj_anim_set(actor, 0, 0);
    actor->color = 0x4210;
    rider = Actor_alloc();
    work->rider = rider;
    if (rider) {
        rider->flags = 1;
        (work->rider)[2] = 0;
        (work->rider)[3] = 0x40;
        (*(s32 *)&((ACTOR00_WORK *)work->rider)->mode) = 0;
        (*(s32 *)&((ACTOR00_WORK *)work->rider)->carrying) = 0;
        ((ACTOR00_WORK *)work->rider)->x_fixed = actor->joint0_x << 16;
        ((ACTOR00_WORK *)work->rider)->y_fixed = (actor->joint0_y - 0x180) << 16;
        ((ACTOR00_WORK *)work->rider)->z_fixed = actor->joint0_z << 16;
        Vec_fixed_to_short(work->rider + 0x1C, work->rider + 0x14);
        (*(Vec80111CEC *)&((ACTOR00_WORK *)work->rider)->pitch) = *(Vec80111CEC *)&actor->pitch;
    }
}

RODATA_FILE(06);
/* Records whether the player is seen ahead (flag 0x100) and runs the action. When action 0, 6, 7 or 8 is done
 * comes 6 if alerted, else 0; after 1 or 3 comes 3 if alerted, else 1. The end of a catch (7) also lets a new
 * pass be picked after 240 frames. */
void Actor1A_play(ACTOR1A_WORK *actor) {
    typedef struct {
        u16 flags;
        u8 pad02[8];
        s16 wait;
        u8 pad0C[0x2C];
        s16 cooldown;
    } HunterWork;
    HunterWork *work = (HunterWork *)(&actor->state.act_flags);
    s32 Sight_probe_check_heading();
    extern void (*Actor1A_act_tbl[])();
    extern s32 Actor1C_pass_running;
    extern s32 Actor1C_pass_wait_timer;

    if (Sight_probe_check_heading((u8 *)actor + 0x34C, actor, actor->heading) != 0) {
        work->flags |= 0x100;
    } else {
        work->flags &= 0xFEFF;
    }
    Actor1A_act_tbl[actor->act](actor);
    if (work->flags & 1) {
        switch (actor->act) {
        case 7:
            Actor1C_pass_running = 0;
            Actor1C_pass_wait_timer = 0xF0;
            /* fallthrough */
        case 0:
        case 6:
        case 8:
            if ((actor->state_flags & 1) || (work->flags & 0x100) || (actor->option_flags & 1)) {
                actor->act = 6;
                actor->option_flags &= 0xFE;
            } else {
                actor->act = 0;
            }
            break;
        case 1:
        case 3:
            if ((actor->state_flags & 1) || (work->flags & 0x100) || (actor->option_flags & 1)) {
                actor->act = 3;
                actor->option_flags &= 0xFE;
            } else {
                actor->act = 1;
                actor->option_flags &= 0xFE;
            }
            break;
        }
        *(s16 *)&actor->step = 0;
        work->flags &= 0xFFFE;
    }
    if (work->wait != 0) {
        work->wait--;
    }
    if (work->cooldown != 0) {
        work->cooldown--;
    }
}

/* Mode 5: watches for the player and runs the action; a finished action leads to action 1. Counts down the two
 * timers. */
void Actor1A_mode5(ACTOR1A_WORK *work) {
    extern void (*Actor1A_act_tbl[])(u8 *);
    s32 Sight_probe_check_heading(u8 *, u8 *, s32);
    ACTOR1A_STATE *flags = &work->state;
    s16 wait;
    s16 cooldown;

    if (Sight_probe_check_heading((u8 *)work + 0x34C, work, work->heading) != 0) {
        work->state.act_flags |= 0x100;
    } else {
        work->state.act_flags &= 0xFEFF;
    }
    Actor1A_act_tbl[work->act](work);
    if (flags->act_flags & 1) {
        work->act = 1;
        *(s16 *)&work->step = 0;
        flags->act_flags &= 0xFFFE;
    }
    wait = flags->fire_delay;
    if (wait != 0) {
        flags->fire_delay = wait - 1;
    }
    cooldown = flags->aim_timer;
    if (cooldown != 0) {
        flags->aim_timer = cooldown - 1;
    }
}

/* Frees the actor and the rider that the init routine created for it. */
void Actor1A_free(ACTOR1A_WORK *actor) {
    Actor_free(actor);
    Actor_free((void *)actor->state.rider);
}

void Actor1A_act_wait();

/* Has no code of its own: only calls Actor1A_act_wait. */
void Actor1A_act0(void) {
    Actor1A_act_wait();
}

#include "stage_launch_vec.h"
extern LaunchSVec Actor1A_wait_ahead_pos;
extern LaunchVec Actor1A_wait_ahead_fixed;

/* Turns to the heading of its base over 32 frames, then waits until it sees the player or is alerted (bit 0x01 of
   byte 0xE or 0xF) and marks itself done.
   Old-style because a caller above passes nothing. The line below lets the
   tool retype the earlier declaration to void:
void Actor1A_act_wait() {
*/
void Actor1A_act_wait(u8 *work) {
    ACTOR1A_STATE *state = work + 0x328;

    switch (work[0xA]) {
    case 0:
        work[0xA]++;
        work[0xAC] = 0;
        ((ACTOR1A_WORK *)work)->state.anim_start = 0;
        ((ACTOR1A_WORK *)work)->state.attack_timer = 0x20;
        Actor1A_wait_ahead_pos = *(LaunchSVec *)(((ACTOR1A_WORK *)work)->state.base + 0x14);
        Actor1A_wait_ahead_fixed = *(LaunchVec *)(((ACTOR1A_WORK *)work)->state.base + 0x1C);
        Vec_move_by_heading(&Actor1A_wait_ahead_pos, &Actor1A_wait_ahead_fixed, *(s16 *)(((ACTOR1A_WORK *)work)->state.base + 0x56), 0x100, 0, 0);
        ((ACTOR1A_WORK *)work)->heading_step = ((s32 (*)(void *, void *, s16, s16))Vec_turn_step)(work + 0x14, &Actor1A_wait_ahead_pos, ((ACTOR1A_WORK *)work)->heading, 0x800) >> 5;
    case 1:
        if (--state->attack_timer < 0) {
            work[0xA]++;
            ((ACTOR1A_WORK *)work)->heading = (u16)((OBJ_WORK *)state->base)->heading;
        } else {
            ((ACTOR1A_WORK *)work)->heading = ((u16)((ACTOR1A_WORK *)work)->heading + (u16)((ACTOR1A_WORK *)work)->heading_step) & 0xFFF;
        }
    case 2:
        if ((state->act_flags & 0x100) || (work[0xF] & 1) || (work[0xE] & 1)) {
            state->act_flags |= 1;
        }
        break;
    }
}

/* Destroyed: stops the solid-object test, then throws the rider clear as a routine 1, variant 1 actor. At the end
 * drops the carried object if it has it (bit 0x40 of byte 0xF), leaves a blast and frees or hides itself. */
void Actor1A_act_die(ACTOR1A_WORK *actor) {
    ACTOR1A_STATE *work = &actor->state;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 0xA;
        actor->heading = (u16)((OBJ_WORK *)actor->state.base)->heading;
        actor->state.attack_timer = 0x3C;
        actor->state.anim_start = 0;
        actor->state.act_flags |= 0x40;
        Obj_riders_release(actor);
        (actor->state.rider)[9] = 0xF;
    case 1:
        if (work->attack_timer == 0x2B) {
            work->act_flags &= 0xFF7F;
            (work->rider)[8] = 0;
            (work->rider)[3] = 1;
            (work->rider)[4] = 1;
            ((ACTOR00_WORK *)work->rider)->heading = (u16)((OBJ_WORK *)work->base)->heading;
            (*(ActorVector *)&((ACTOR00_WORK *)work->rider)->x) = *(ActorVector *)&actor->seat_joint[0];
            ((ACTOR00_WORK *)work->rider)->x_fixed = ((ACTOR00_WORK *)work->rider)->x << 16;
            ((ACTOR00_WORK *)work->rider)->y_fixed = ((ACTOR00_WORK *)work->rider)->y << 16;
            ((ACTOR00_WORK *)work->rider)->z_fixed = ((ACTOR00_WORK *)work->rider)->z << 16;
            Obj_move_by_heading(work->rider, -0x300, -0x400, 0);
            Sound_call2(0xE4, (s16 *)(&actor->x));
        }
        if (--work->attack_timer < 0) {
            if (actor->option_flags & 0x40) {
                Actor1A_carried_shot->step = 3;
                (*(s16 *)&((SHOT_WORK *)Actor1A_carried_shot)->step) = 0;
                Actor1A_carried_shot->pos = *(ActorVector *)&actor->x;
                Actor1A_carried_shot->fixed = *(ActorFixed *)&actor->x_fixed;
            }
            if ((work->blast = Effect_alloc()) != 0) {
                (work->blast)[0] = 5;
                (work->blast)[2] = 0x80;
                (work->blast)[3] = 0x42;
                (*(ActorVector *)&((EFFECT80_WORK *)work->blast)->pos_x) = *(ActorVector *)&actor->joint0_x;
            }
            if (work->act_flags & 0x200) {
                Actor_free(actor);
            }
            actor->option_flags = 0;
            actor->flags &= 0xFC;
        }
        break;
    }
}

typedef struct { s16 x, y, z, pad; } Vec_801126CC;
typedef struct {
    u8 kind, pad1, type, slot;
    u8 pad4[6];
    u8 step;
    u8 padB[4];
    u8 bits;
    u8 pad10[4];
    Vec_801126CC pos;
    s32 fixedX, fixedY, fixedZ;
    u8 pad28[0x2E];
    s16 angle;
    u8 pad58[0xC];
    s16 heading, pitch;
    u8 pad68[0x18];
    u32 distance;
    u8 pad84[0xFC];
    Vec_801126CC parts[1];
} Actor_801126CC;
typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 delay, unk6, unk8;
    u8 padA[0x2E];
    s16 busy, arm;
    s16 *aim;
    s16 aims[2];
    u8 pad44[0xC];
    Actor_801126CC *shot;
    u8 *player;
} Work_801126CC;
/* The group's attack in turns: turns to the player and aims the arm on the nearer side. Only the variant whose
 * turn it is fires shot 0x2E, then hands the turn to the next of the three. Also sets bit 0 of byte 0xF on all
 * three. */
void Actor1A_act_attack_turns(void *arg) {
#define actor ((Actor_801126CC *)arg)
#define ABS_801126CC(x) ((x) < 0 ? -(x) : (x))
    s16 Vec_pitch_step();
    void Sight_probe_reset();
    extern u8 Actor1A_turn_delay_tbl[];
    Work_801126CC *work = (Work_801126CC *)((u8 *)actor + 0x328);
    s32 turn;
    s16 tilt;

    work->player = (u8 *)&Player_work;
    switch (actor->step) {
    case 0:
        actor->step = 1;
        work->unk8 = 0;
        work->flags |= 4;
        Sight_probe_reset((u8 *)work + 0x24);
        work->unk6 = 0x5A;
        ((Actor_801126CC *)Actor1C_rider_tbl[0])->bits |= 1;
        ((Actor_801126CC *)Actor1C_rider_tbl[1])->bits |= 1;
        ((Actor_801126CC *)Actor1C_rider_tbl[2])->bits |= 1;
    case 1:
        if (((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, work->player + 0x14, actor->angle, 0x800) < 0) {
            work->arm = 3;
            work->aim = &work->aims[0];
        } else {
            work->arm = 5;
            work->aim = &work->aims[1];
        }
        actor->step = 2;
    case 2:
        turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->parts[work->arm], work->player + 0x3E8, actor->angle, 0x20);
        actor->angle = (actor->angle + turn) & 0xFFF;
        tilt = ((s32 (*)(void *, void *, s32, s32))Vec_pitch_step)(&actor->parts[work->arm], work->player + 0x3E8, *work->aim, 0x10);
        *work->aim = (*work->aim + tilt) & 0xFFF;
        if (work->busy == 0 && ABS_801126CC((s16)turn) < 0x20 && ABS_801126CC((s16)tilt) < 0x10) {
            actor->step = 3;
            work->delay = Actor1A_turn_delay_tbl[actor->slot];
        }
        break;
    case 3:
        *work->aim = (*work->aim + ((s32 (*)(void *, void *, s32, s32))Vec_pitch_step)(&actor->parts[work->arm], work->player + 0x3E8, *work->aim, 0x10)) & 0xFFF;
        if (Actor1A_attack_turn == actor->slot && work->busy == 0 && actor->distance < 0xC80000) {
            work->shot = (Actor_801126CC *)Shot_alloc();
            if (work->shot != NULL) {
                work->shot->kind = 1;
                work->shot->type = 0x2E;
                if (work->arm == 3) {
                    work->shot->slot = 0x40;
                } else {
                    work->shot->slot = 0x41;
                }
                work->shot->heading = actor->angle;
                work->shot->pitch = (*work->aim + 0x400) & 0xFFF;
                work->shot->pos = actor->parts[work->arm];
                work->shot->fixedX = work->shot->pos.x << 16;
                work->shot->fixedY = work->shot->pos.y << 16;
                work->shot->fixedZ = work->shot->pos.z << 16;
                work->busy = 5;
                ((void (*)(s32, void *))Sound_call2)(0xE3, &actor->pos);
            }
        }
        if (work->delay != 0) {
            work->delay--;
        } else if (Actor1A_attack_turn == actor->slot) {
            actor->step++;
            work->delay = 0x1E;
        } else {
            work->flags |= 1;
            actor->bits &= ~1;
        }
        break;
    case 4:
        if (--work->delay < 0) {
            Actor1A_attack_turn = (Actor1A_attack_turn + 1) % 3;
            work->flags |= 1;
            actor->bits &= ~1;
        }
        break;
    }
#undef ABS_801126CC
#undef actor
}

#include "stage_gunner_80112b58.h"

/* Single attack: aims the nearer arm and fires shot 0x2E while the player is in range for its variant. Unless it
 * holds the carried object or work flag 0x200 is set: when the player is close and outside a wide arc ahead of
 * the base, it plays animation 1, sends the rider up to throw (rider action 17), then closes with animation 2. */
void Actor1A_act_attack(void *arg) {
#define actor ((GunnerActor_80112B58 *)arg)
#define ABS_80112B58(x) ((x) < 0 ? -(x) : (x))
    extern u32 Actor1A_fire_range_tbl[];
    extern u8 Actor1A_attack_time_tbl[];
    s16 Vec_pitch_step();
    s32 Vec_facing_check_fixed();
    void Sight_probe_reset(void *);
    GunnerWork_80112B58 *work = (GunnerWork_80112B58 *)((u8 *)arg + 0x328);
    s16 turn;
    s16 tilt;

    work->player = (u8 *)&Player_work;
    switch (actor->phase) {
    case 0:
        actor->phase = 1;
        work->flags |= 4;
        work->x8 = 0;
        Sight_probe_reset(work->x24);
        work->rest = 0x5A;
    case 1:
        if (((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, work->player + 0x14, actor->rot.y, 0x800) < 0) {
            work->gun = 3;
            work->pitch = &work->leftPitch;
        } else {
            work->gun = 5;
            work->pitch = &work->rightPitch;
        }
        actor->phase = 2;
    case 2:
        turn = Vec_turn_step(&actor->joints[work->gun], work->player + 0x3E8, actor->rot.y, 0x20);
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
        tilt = ((s32 (*)(void *, void *, s32, s32))Vec_pitch_step)(&actor->joints[work->gun], work->player + 0x3E8, *work->pitch, 0x10);
        *work->pitch = (*work->pitch + tilt) & 0xFFF;
        if (work->delay == 0 && ABS_80112B58(turn) < 0x20 && ABS_80112B58(tilt) < 0x10) {
            actor->phase = 3;
            work->timer = Actor1A_attack_time_tbl[actor->level];
        }
        break;
    case 3:
        *work->pitch = (*work->pitch + Vec_pitch_step(&actor->joints[work->gun], work->player + 0x3E8, *work->pitch, 0x10)) & 0xFFF;
        if (work->delay == 0 && actor->distance < Actor1A_fire_range_tbl[actor->level]) {
            work->shot = Shot_alloc();
            if (work->shot != NULL) {
                work->shot->flags = 1;
                work->shot->kind = 0x2E;
                if (work->gun == 3) {
                    ((u8 *)work->shot)[3] = 0x40;
                } else {
                    ((u8 *)work->shot)[3] = 0x41;
                }
                work->shot->turnRate = actor->rot.y;
                work->shot->targetAngle = (*work->pitch + 0x400) & 0xFFF;
                work->shot->pos = actor->joints[work->gun];
                work->shot->fixed.x = work->shot->pos.x << 16;
                work->shot->fixed.y = work->shot->pos.y << 16;
                work->shot->fixed.z = work->shot->pos.z << 16;
                work->delay = 5;
                Sound_call2(0xE3, (s16 *)&actor->pos);
            }
        }
        if (--work->timer < 0) {
            actor->phase = 1;
            work->delay = 0x2D;
            if (!(work->flags & 0x100)) {
                work->flags |= 1;
            }
        }
        break;
    }
    if (!(actor->options & 0x40) && !(work->flags & 0x200)) {
        if (work->rest == 0) {
            switch (actor->hatchPhase) {
            case 0:
                if (actor->distance > 0x200000) {
                    break;
                }
                if (Vec_facing_check_fixed(&actor->fixed, work->base->rot.y, 0x600, work->player + 0x1C, ((UpdateActor *)work->player)->rot.y, 0x800)) {
                    break;
                }
                actor->hatchPhase = 1;
                actor->xE |= 0x88;
                work->hatch->rot = actor->rot;
                work->hatch->pos.y = actor->joints[0].y - 0xD0;
                work->hatch->fixed.y = work->hatch->pos.y << 16;
            case 1:
                actor->hatchPhase = 2;
                actor->hatchTimer = 8;
                actor->action = 1;
                Sound_call2(0xDF, (s16 *)&actor->pos);
            case 2:
                if (--actor->hatchTimer == 0) {
                    actor->hatchPhase = 3;
                    work->hatch->step = 0x11;
                    *(s16 *)((u8 *)work->hatch + 0xA) = 0;
                }
                break;
            case 3:
                if (((s8 *)work->hatch)[0xD] == 1) {
                    actor->hatchPhase = 4;
                    actor->hatchTimer = 8;
                    actor->action = 2;
                }
                break;
            case 4:
                if (--actor->hatchTimer == 0) {
                    actor->hatchPhase = 0;
                    actor->action = 0;
                    actor->xE &= 0x7F;
                    work->rest = 0x5A;
                    actor->xE &= 0xF7;
                }
                break;
            }
        }
    }
    if (work->rest != 0) {
        work->rest--;
    }
#undef actor
#undef ABS_80112B58
}

typedef struct {
    u16 flags;
    u8 pad2[4 - 2];
    s16 timer;
    u8 pad6[8 - 6];
    s16 x8;
} GreetWork_80113100;

typedef struct {
    u8 pad0[9];
    u8 step, substep;
    u8 padB[0xD - 0xB];
    s8 partner;
    u8 xE, xF;
    u8 pad10[0x14 - 0x10];
    ActorVector pos;
    u8 pad1C[0x56 - 0x1C];
    s16 angle;
    u8 pad58[0xAC - 0x58];
    u8 action;
    u8 padAD[0xCA - 0xAD];
    s16 delay;
    u8 padCC[0x328 - 0xCC];
    GreetWork_80113100 work;
} GreetActor_80113100;

typedef struct {
    u8 pad0[9];
    u8 step;
    s16 xA;
} GreetLeader_80113100;

/* The receiving side of a pass: turns to the partner (variant in byte 0xD), waits until both are ready and the
 * flight time that Obj_throw_at wrote at 0xCA is over, then takes the carried object (bit 0x40 of byte 0xF). */
void Actor1A_act_catch(GreetActor_80113100 *actor) {
    GreetWork_80113100 *work = &actor->work;
    s16 turn;

    switch (actor->substep) {
    case 0:
        actor->substep = 1;
        actor->action = 1;
        work->x8 = 0;
    case 1:
        turn = Vec_turn_step(&actor->pos, &Actor1C_rider_tbl[actor->partner]->pos, actor->angle, 0x20);
        actor->angle = (actor->angle + turn) & 0xFFF;
        if (turn < 0) {
            break;
        }
        if (turn != 0) {
            break;
        }
        actor->substep = 2;
        actor->xE |= 0x10;
    case 2:
        if (((GreetActor_80113100 *)Actor1C_rider_tbl[actor->partner])->xE & 0x10) {
            actor->substep = 3;
        }
        if (actor->delay != 0) {
            actor->delay--;
        }
        break;
    case 3:
        if (actor->delay == 0) {
            actor->substep = 4;
            actor->action = 2;
            actor->xF |= 0x40;
            work->timer = 8;
            ((GreetLeader_80113100 *)Actor1A_carried_shot)->step = 1;
            ((GreetLeader_80113100 *)Actor1A_carried_shot)->xA = 0;
        } else {
            actor->delay--;
        }
        break;
    case 4:
        if (--work->timer < 0) {
            actor->action = 0;
            actor->xE &= 0xED;
            work->flags |= 1;
        }
        break;
    }
}

#include "stage_w4_aim_vec.h"
#define W4TARGET ((u8 *)Actor1C_rider_tbl[*(s8 *)(work + 0xD)])
#define W4SHOT (*(u8 **)(state + 0x44))
/* The passing side: turns to the partner (variant in byte 0xD) and, when the partner is ready, has its rider
 * throw the carried object across (rider action 18), then closes up. */
void Actor1A_act_pass(u8 *work) {
    u8 *state = work + 0x328;
    s16 turn;

    switch (work[0xA]) {
    case 0:
        work[0xA] = 1;
        work[0xAC] = 1;
        ((ACTOR1A_WORK *)work)->state.anim_start = 0;
        ((ACTOR1A_WORK *)work)->state.attack_timer = 8;
        work[0xE] |= 0x80;
    case 1:
        turn = Vec_turn_step(work + 0x14, W4TARGET + 0x14, ((ACTOR1A_WORK *)work)->heading, 0x20);
        ((ACTOR1A_WORK *)work)->heading = (*(u16 *)&((ACTOR1A_WORK *)work)->heading + turn) & 0xFFF;
        if (((ACTOR1A_STATE *)state)->attack_timer == 0) {
            if (turn >= 0) {
                if (turn == 0) {
                if (W4TARGET[0xE] & 0x50) {
                    work[0xA] = 2;
                    W4SHOT[0xE] = work[0xD];
                    *(AimRot *)&((OBJ_WORK *)W4SHOT)->pitch = *(AimRot *)&((ACTOR1A_WORK *)work)->pitch;
                    ((OBJ_WORK *)W4SHOT)->y = *(u16 *)&((ACTOR1A_WORK *)work)->joint0_y - 0xD0;
                    ((OBJ_WORK *)W4SHOT)->y_fixed = ((OBJ_WORK *)W4SHOT)->y << 16;
                    W4SHOT[9] = 0x12;
                    *(s16 *)&((OBJ_WORK *)W4SHOT)->step = 0;
                }
            }
            }
        } else {
            (((ACTOR1A_STATE *)state)->attack_timer)--;
        }
        break;
    case 2:
        if (*(s8 *)&((OBJ_WORK *)((ACTOR1A_WORK *)work)->state.rider)->xD == 1) {
            work[0xA] = 3;
            work[0xAC] = 2;
            ((ACTOR1A_WORK *)work)->state.attack_timer = 8;
            work[0xE] |= 0x10;
        }
        break;
    case 3:
        if (--((ACTOR1A_WORK *)work)->state.attack_timer < 0) {
            work[0xAC] = 0;
            work[0xE] &= 0x7F;
            ((ACTOR1A_WORK *)work)->state.act_flags |= 1;
            work[0xE] &= 0xED;
        }
        break;
    }
}

s16 Vec_pitch_step();

/* In mode 5: once the base has bit 0x08 of its byte 0xF set, turns the body and pitches both arms at the player
 * until all three are on target, then goes to action 5. */
void Actor1A_act_aim(ACTOR1A_WORK *actor) {
    ACTOR1A_STATE *st = &actor->state;
    s16 turn;
    s16 left;
    s16 right;

    actor->state.target = &Player_work;
    switch (actor->step) {
    case 0:
        if (!((actor->state.base)[0xF] & 8)) {
            break;
        }
    case 1:
        actor->step++;
        st->act_flags |= 4;
        st->aim_timer = 7;
        st->anim_start = 0;
        Sound_call2(0xE1, (s16 *)(&actor->x));
        Sound_call2(0xE2, (s16 *)(&actor->x));
    case 2:
        turn = Vec_turn_step(&actor->x, (void *)((s32)st->target + 0x3E8), actor->heading, 0x80);
        actor->heading = ((u16)actor->heading + turn) & 0xFFF;
        left = Vec_pitch_step(&actor->left_arm_joint[0], (s32)st->target + 0x3E8, st->left_arm_pitch, 0x80);
        st->left_arm_pitch = ((u16)st->left_arm_pitch + left) & 0xFFF;
        right = Vec_pitch_step(&actor->right_arm_joint[0], (s32)st->target + 0x3E8, st->right_arm_pitch, 0x80);
        st->right_arm_pitch = ((u16)st->right_arm_pitch + right) & 0xFFF;
        if (turn == 0 && left == 0 && right == 0) {
            actor->act = 5;
            *(u16 *)&actor->step = 0;
        }
        break;
    }
}

typedef struct {
    /* 0x00 */ u8 pad00[0xF];
    /* 0x0F */ u8 flags;
} Switch_8011366C;

typedef struct {
    /* 0x00 */ u8 pad00[4];
    /* 0x04 */ s16 timer;
    /* 0x06 */ u8 pad06[2];
    /* 0x08 */ s16 speed;
    /* 0x0A */ u8 pad0A[0x2A];
    /* 0x34 */ Switch_8011366C *trigger;
} Work_8011366C;

typedef struct {
    /* 0x000 */ u8 pad00[8];
    /* 0x008 */ u8 routine;
    /* 0x009 */ u8 step;
    /* 0x00A */ u8 phase;
    /* 0x00B */ u8 pad0B[9];
    /* 0x014 */ s16 pos[4];
    /* 0x01C */ u8 pad1C[0x90];
    /* 0x0AC */ u8 anim;
    /* 0x0AD */ u8 padAD[0x27B];
    /* 0x328 */ Work_8011366C work;
} Actor_8011366C;

/* In mode 5: when the base sets bit 0x10 of its byte 0xF, plays animation 1 with sound 0xDF; when it sets the bit
 * again, animation 2 with sound 0xE0. Bit 0x20 of that byte puts the actor in normal play, attacking in turns. */
void Actor1A_act_hatch(Actor_8011366C *actor) {
    Work_8011366C *work = &actor->work;

    switch (actor->phase) {
    case 0:
        if (work->trigger->flags & 0x20) {
            actor->routine = 1;
            actor->step = 3;
            *(s16 *)&actor->phase = 0;
            break;
        }
        if (!(work->trigger->flags & 0x10)) {
            break;
        }
    case 1:
        actor->phase++;
        actor->anim = 1;
        work->timer = 8;
        work->speed = 0;
        work->trigger->flags &= 0xEF;
        Sound_call2(0xDF, actor->pos);
    case 2:
        if (!(work->trigger->flags & 0x10)) {
            break;
        }
        work->trigger->flags &= 0xEF;
    case 3:
        actor->phase = 4;
        actor->anim = 2;
        work->timer = 8;
        work->speed = 0;
        Sound_call2(0xE0, actor->pos);
    case 4:
        if (--work->timer < 0) {
            actor->anim = 0;
            actor->phase = 0;
        }
        break;
    }
}

extern void (*Actor1C_mode_tbl[])();

typedef struct {
    /* 0x00 */ u16 flags;
    /* 0x02 */ s16 seed;
    /* 0x04 */ u8 pad04[4];
    /* 0x08 */ u16 color;
    /* 0x0A */ u8 pad0A[2];
    /* 0x0C */ ActorVector shadow;
    /* 0x14 */ s32 shadowWork;
    /* 0x18 */ u8 pad18[0x30];
    /* 0x48 */ s8 blend;
    /* 0x49 */ u8 pad49[5];
    /* 0x4E */ u16 wheel;
} Body_801137AC;

/* Frame entry of actor 0x1C: runs the routine for byte 8, poses it by its animation number, turns two
   joints by its forward speed (opposite way while flag 0x100, moving backward, is set), draws the
   shadow and adds a hit sphere above one joint, whose hit word is what the damage routines read. */
void Actor1C_main(UpdateActor *actor) {
    void Obj_anim_set_pose(u8 *, s32, s32);
    Body_801137AC *body;

    if (actor->routine == 0) {
        Actor1C_mode_tbl[0]();
    }
    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->color = 0x4210;
    *(s16 *)&((ACTOR1C_WORK *)actor)->state.frame_random = rand();
    Actor1C_mode_tbl[actor->routine](actor);
    body = (Body_801137AC *)((u8 *)actor + 0x308);
    if (actor->prevAction != actor->action) {
        Obj_anim_set_pose((u8 *)actor, actor->action, body->blend);
    } else {
        Obj_anim_step_pose((u8 *)actor);
    }
    body->blend = 0;
    if (body->flags & 0x100) {
        body->wheel = (body->wheel + (-actor->forward >> 2)) & 0xFFF;
    } else {
        body->wheel = (body->wheel + (actor->forward >> 2)) & 0xFFF;
    }
    ((ActorVector *)0x1F800138)->x = body->wheel;
    ((ActorVector *)0x1F800148)->x = body->wheel * 2;
    Obj_model_build_yaw((u8 *)actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x80, 0x200, 1);
    }
    if ((actor->flags & 1) && (body->flags & 8)) {
        body->shadow = *(ActorVector *)&((ACTOR1C_WORK *)actor)->joint0_x;
        body->shadow.y -= 0x40;
        Hit_sphere_add(&body->shadow, 0xC8, 0, 0x8000, actor->x1, &body->shadowWork, body->color | 0x4880000, 0x800000, 0);
    }
    body->shadowWork = 0;
}

typedef struct { s16 x, y, z, pad; } Pos_801139EC;
typedef struct { s32 x, y, z, pad; } Fixed_801139EC;
typedef struct { u8 pad00[4]; s16 time; s16 height; u8 pad08[0xC]; } Path_801139EC;

typedef struct {
    u8 flags;
    u8 area;
    u8 kind;
    u8 variant;
    u8 pad04[4];
    union { s32 word; struct { u8 state; u8 mode; s16 step; } part; } action;
    union { s32 word; struct { u8 options; u8 slot; u8 pad0E; u8 drawFlags; } part; } setup;
    s32 unk10;
    Pos_801139EC pos;
    Fixed_801139EC fixed;
    u8 pad2C[0x44 - 0x2C];
    s16 speed;
    u8 pad46[6];
    s16 turnSpeed;
    u8 pad4E[6];
    Pos_801139EC rot;
    u8 pad5C[8];
    union { s32 word; s16 half[2]; } spin;
    u8 pad68[6];
    s16 life;
    u8 pad70[8];
    void *model;
    u8 pad7C[0xB0 - 0x7C];
    s16 lifeShown;
    s16 lifeMax;
    u8 padB4[0x158 - 0xB4];
    s32 blink;
    s16 unk15C;
    s16 tint;
    u8 pad160[0x180 - 0x160];
    Pos_801139EC joint;
} Actor_801139EC;

typedef struct {
    u16 flags;
    s16 unk2;
    s32 unk4;
    s32 unk8;
    u8 pad0C[8];
    s32 hit;
    s32 unk18;
    u8 pad1C[8];
    u8 sight[0x10];
    Actor_801139EC *rider;
    Path_801139EC *path;
    Path_801139EC *pathEnd;
    s16 time;
    s16 unk42;
    s16 height;
    u8 pad46[2];
    u8 unk48;
    u8 lives;
    u8 course;
    u8 unk4B;
    s16 unk4C;
    s16 unk4E;
    s16 unk50;
    s16 unk52;
    s32 reach;
} Work_801139EC;

/* Makes the actor 0x1A that goes with this one (kept in the work area) and frees itself when there is
   no slot. Variant bits 0x20, 0x40, 0x80 pick modes 6, 4, 5, otherwise mode 1. Sets place, life and
   sight; unless bit 0x40 is set, also speed, turn rate and the start on the variant's node list, and
   records both actors by variant. Variant 2 also takes a shot slot (kind 0xD). */
void Actor1C_init(ACTOR1C_WORK *arg) {
    extern u8 *Actor1C_node_tbl[];
    extern s16 Actor1C_speed_tbl[];
    extern u16 Actor1C_accel_tbl[];
    extern s16 Actor1C_turn_rate_tbl[];
    extern u8 Actor1C_start_node_tbl[];
    extern u8 Actor1C_course_tbl[];
    extern u8 Actor1C_end_node_tbl[];
    extern u8 Actor1C_body_box[];
    extern s32 Actor1C_checked_frame;
    extern s32 Actor1C_pass_wait_timer;
    extern Actor_801139EC *Actor1C_variant_actor_tbl[];
    Actor_801139EC *actor = arg;
    Work_801139EC *work = (Work_801139EC *)(&arg->state.ai_flags);

    if (actor->variant & 0x20) {
        actor->action.part.state = 6;
        actor->action.part.mode = 0;
        work->flags = 8;
    } else if (actor->variant & 0x40) {
        actor->action.part.state = 4;
        actor->action.part.mode = 0;
        work->flags = 0x208;
    } else if (!(actor->variant & 0x80)) {
        actor->action.part.state = 1;
        actor->action.part.mode = 5;
        work->flags = 8;
    } else {
        actor->action.part.state = 5;
        actor->action.part.mode = 0;
        work->flags = 0;
    }
    actor->action.part.step = 0;
    work->rider = Actor_alloc();
    if (work->rider != NULL) {
        work->rider->flags = 1;
        work->rider->kind = 0x1A;
        work->rider->variant = actor->variant;
        work->rider->action.word = 0;
        work->rider->setup.word = actor->setup.word;
        work->rider->fixed.x = actor->joint.x << 16;
        work->rider->fixed.y = actor->joint.y << 16;
        work->rider->fixed.z = actor->joint.z << 16;
        work->rider->pos = actor->joint;
        work->rider->setup.part.slot = actor->area;
    } else {
        Actor_free(actor);
        return;
    }
    actor->flags |= 2;
    actor->rot.x = 0;
    actor->variant &= 0x1F;
    actor->rot.y = (actor->setup.part.options << 9) & 0xE00;
    actor->rot.z = 0;
    actor->spin.word = 0;
    if (!(work->flags & 0x200)) {
        actor->speed = Actor1C_speed_tbl[actor->variant];
        actor->turnSpeed = Actor1C_accel_tbl[actor->variant];
        actor->spin.half[1] = Actor1C_turn_rate_tbl[actor->variant];
    }
    actor->setup.part.options &= 0xF0;
    actor->lifeMax = actor->lifeShown = actor->life = Actor_param_tbl[actor->kind][actor->variant + 0xA] << 5;
    actor->model = Actor1C_body_box;
    actor->unk10 = 0;
    actor->pos.y = Obj_ground_height_get((u8 *)actor);
    actor->fixed.y = actor->pos.y << 16;
    actor->tint = 0x4210;
    Obj_model_set((s32)actor, (s32)&actor->variant);
    actor->blink = 0x2000200;
    *(s32 *)&actor->unk15C = 0x200;
    work->flags |= 6;
    work->unk4 = 0;
    work->unk8 = 0;
    work->hit = 0;
    work->unk18 = 0;
    Sight_probe_init(work->sight, Actor_param_tbl[actor->kind][0xF], -0x200);
    if (!(work->flags & 0x200)) {
        work->path = (Path_801139EC *)Actor1C_node_tbl[actor->variant] + Actor1C_start_node_tbl[actor->variant];
        work->pathEnd = (Path_801139EC *)Actor1C_node_tbl[actor->variant] + Actor1C_end_node_tbl[actor->variant];
        work->lives = 3;
        work->time = work->path->time;
        work->unk42 = 0;
        work->height = work->path->height;
        work->course = Actor1C_course_tbl[actor->variant];
        Actor1C_rider_tbl[actor->variant] = (void *)work->rider;
        Actor1C_variant_actor_tbl[actor->variant] = actor;
        Actor1C_pass_wait_timer = 0;
        Actor1C_checked_frame = *(u8 *)0x1F800000;
        if (actor->variant == 2) {
            Actor1A_carried_shot = Shot_alloc();
            if (Actor1A_carried_shot != NULL) {
                ((Actor_801139EC *)Actor1A_carried_shot)->flags = 1;
                ((Actor_801139EC *)Actor1A_carried_shot)->kind = 0xD;
                ((Actor_801139EC *)Actor1A_carried_shot)->variant = 0;
                ((Actor_801139EC *)Actor1C_rider_tbl[1])->setup.part.drawFlags |= 0x40;
            }
        }
    }
    work->unk4C = 0;
    work->unk4E = 0;
    work->unk48 = 0;
    work->unk52 = 0;
    work->reach = 0x140;
    work->unk50 = 0;
    work->unk4B = 0;
    ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 0, 0);
}

RODATA_FILE(07);
typedef struct {
    s16 x, y, z, pad;
} Vec_80113E6C;

typedef struct {
    u16 flags;
    u8 pad2[8];
    s16 delay;
    u8 padC[0x24 - 0xC];
    u8 beam[0x52 - 0x24];
    s16 rest;
} State_80113E6C;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[5];
    u8 stage;
    u8 step, phase;
    u8 padC;
    u8 partner;
    s8 bitsE;
    u8 bitsF;
    u8 pad10[4];
    Vec_80113E6C pos;
    s32 fixed[4];
    u8 pad2C[0x56 - 0x2C];
    s16 angle;
    u8 pad58[0x308 - 0x58];
    State_80113E6C state;
} Actor_80113E6C;

typedef struct {
    u8 first, second;
} Pair_80113E6C;

/* Mode 1. One of these actors per frame looks for two whose 0x1A actors are close (and one of them has
   bit 0x40 of byte 0xF); it starts action 7 or 8 in both of those and action 0xA here in both owners,
   then stops looking until the flag is cleared elsewhere. After that: sight check, damage, the action,
   and the next action when the action reports it is done. */
void Actor1C_play(void *arg) {
    extern s32 Actor1C_pass_running;
    extern s32 Actor1C_checked_frame;
    extern s32 Actor1C_pass_wait_timer;
    extern Pair_80113E6C Actor1C_pair_tbl[];
    extern u8 Actor1C_run_next_tbl[];
    extern u32 Actor1C_pair_distance_tbl[];
    extern UpdateActor *Actor1C_rider_tbl[];
    extern Actor_80113E6C *Actor1C_variant_actor_tbl[];
    extern Actor_80113E6C *Actor1C_pair_rider_a;
    extern Actor_80113E6C *Actor1C_pair_rider_b;
    extern Actor_80113E6C *Actor1C_pair_first_owner;
    extern Actor_80113E6C *Actor1C_pair_second_owner;
    extern void (*Actor1C_act_tbl[])(u8 *);
    extern u8 Player_pos_fixed[];
    extern s16 Player_heading;
    s32 Vec_facing_check_fixed();
    s32 Actor1C_damage_take(ACTOR1C_WORK *);
    void Actor1C_path_reverse();
    Actor_80113E6C *actor = arg;
    State_80113E6C *state = &actor->state;
    s32 i;
    s32 dx, dz;

    if (Actor1C_pass_running == 0 && Actor1C_checked_frame != *(u8 *)0x1F800000) {
        if (Actor1C_pass_wait_timer != 0) {
            Actor1C_pass_wait_timer--;
        } else {
            for (i = 0; i < 3; i++) {
                Actor1C_pair_rider_a = (Actor_80113E6C *)Actor1C_rider_tbl[Actor1C_pair_tbl[i].first];
                Actor1C_pair_rider_b = (Actor_80113E6C *)Actor1C_rider_tbl[Actor1C_pair_tbl[i].second];
                dx = Actor1C_pair_rider_a->pos.x - Actor1C_pair_rider_b->pos.x;
                dz = Actor1C_pair_rider_a->pos.z - Actor1C_pair_rider_b->pos.z;
                Actor1C_pair_distance_tbl[i] = dx * dx + dz * dz;
            }
            for (i = 0; i < 3; i++) {
                if (Actor1C_pair_distance_tbl[i] <= 0x7FFFFF) {
                    Actor1C_pair_rider_a = (Actor_80113E6C *)Actor1C_rider_tbl[Actor1C_pair_tbl[i].first];
                    Actor1C_pair_rider_b = (Actor_80113E6C *)Actor1C_rider_tbl[Actor1C_pair_tbl[i].second];
                    Actor1C_pair_first_owner = Actor1C_variant_actor_tbl[Actor1C_pair_tbl[i].first];
                    Actor1C_pair_second_owner = Actor1C_variant_actor_tbl[Actor1C_pair_tbl[i].second];
                    if (((Actor1C_pair_rider_a->bitsF | Actor1C_pair_rider_b->bitsF) & 0x40) &&
                        !(Actor1C_pair_rider_a->bitsE & 0x4C) && !(Actor1C_pair_rider_b->bitsE & 0x4C)) {
                        Actor1C_pair_rider_a->partner = Actor1C_pair_tbl[i].second;
                        Actor1C_pair_rider_a->bitsE |= 2;
                        if (Actor1C_pair_rider_a->bitsF & 0x40) {
                            Actor1C_pair_rider_a->bitsE |= 0x80;
                            Actor1C_pair_rider_a->stage = 8;
                            Actor1C_pair_first_owner->stage = 0xA;
                        } else {
                            Actor1C_pair_rider_a->stage = 7;
                            Actor1C_pair_first_owner->stage = 0xA;
                        }
                        *(s16 *)&Actor1C_pair_rider_a->step = 0;
                        *(s16 *)&Actor1C_pair_first_owner->step = 0;
                        Actor1C_pair_rider_b->partner = Actor1C_pair_tbl[i].first;
                        Actor1C_pair_rider_b->bitsE |= 2;
                        if (Actor1C_pair_rider_b->bitsF & 0x40) {
                            Actor1C_pair_rider_b->bitsE |= 0x80;
                            Actor1C_pair_rider_b->stage = 8;
                            Actor1C_pair_second_owner->stage = 0xA;
                        } else {
                            Actor1C_pair_rider_b->stage = 7;
                            Actor1C_pair_second_owner->stage = 0xA;
                        }
                        *(s16 *)&Actor1C_pair_rider_b->step = 0;
                        *(s16 *)&Actor1C_pair_second_owner->step = 0;
                        Actor1C_pass_running = 1;
                        break;
                    }
                }
            }
        }
        Actor1C_checked_frame = *(u8 *)0x1F800000;
    }
    if (((s32 (*)(void *, void *))Sight_probe_check)(state->beam, actor) != 0) {
        state->flags |= 0x10;
    } else {
        state->flags &= 0xFFEF;
    }
    if (state->flags & 2) {
        Actor1C_damage_take((u8 *)actor);
    }
    Actor1C_act_tbl[actor->stage]((u8 *)actor);
    if (state->flags & 1) {
        switch (actor->stage) {
        case 1:
            actor->stage = Actor1C_run_next_tbl[actor->kind];
            break;
        case 9:
            if (Vec_facing_check_fixed(actor->fixed, actor->angle, 0x400, Player_pos_fixed, Player_heading, 0x800) != 0) {
                Actor1C_path_reverse(actor);
                actor->stage = 5;
            } else {
                state->flags &= 0xFFDF;
                actor->stage = 5;
            }
            break;
        case 5:
            if (!(state->flags & 0x20)) {
                actor->stage = 1;
                break;
            }
        case 4:
            actor->stage = 2;
            break;
        case 3:
            actor->stage = 1;
            break;
        case 10:
            state->flags &= 0xFF7F;
        case 6:
        case 7:
            actor->stage = 5;
            break;
        case 2:
        case 8:
        default:
            actor->stage = 0;
            break;
        }
        *(s16 *)&actor->step = 0;
        state->flags &= 0xFFFE;
    }
    if (state->delay != 0) {
        state->delay--;
    }
    if (state->rest != 0) {
        state->rest--;
    }
}

s32 Actor1C_damage_take(ACTOR1C_WORK *actor);
extern void (*Actor1C_act_tbl[])(u8 *);

/* Like the play routine without the pairing: sight check, damage, the current action (back to action 0
   when it is done) and the two countdown timers. */
void Actor1C_mode5(ACTOR1C_WORK *work) {
    ACTOR1C_STATE *state = &work->state;

    if (Sight_probe_check((s32)(&work->state.sight_probe[0]), (s32)work)) {
        work->state.ai_flags |= 0x10;
    } else {
        work->state.ai_flags &= 0xFFEF;
    }
    if (state->ai_flags & 2) {
        Actor1C_damage_take(work);
    }
    Actor1C_act_tbl[work->act](work);
    if (state->ai_flags & 1) {
        work->act = 0;
        *(s16 *)&work->step = 0;
        state->ai_flags &= 0xFFFE;
    }
    if (state->second_timer != 0) {
        (state->second_timer)--;
    }
    if (state->turn_back_cooldown != 0) {
        (state->turn_back_cooldown)--;
    }
}

s32 Actor1C_wait_damage_take(ACTOR1C_WORK *actor);

/* Like the play routine without the pairing: sight check, damage, the current action (back to action 0
   when it is done) and the two countdown timers. */
void Actor1C_wait(ACTOR1C_WORK *work) {
    ACTOR1C_STATE *state = &work->state;

    if (Sight_probe_check((s32)(&work->state.sight_probe[0]), (s32)work)) {
        work->state.ai_flags |= 0x10;
    } else {
        work->state.ai_flags &= 0xFFEF;
    }
    if (state->ai_flags & 2) {
        Actor1C_wait_damage_take(work);
    }
    Actor1C_act_tbl[work->act](work);
    if (state->ai_flags & 1) {
        work->act = 0;
        *(s16 *)&work->step = 0;
        state->ai_flags &= 0xFFFE;
    }
    if (state->second_timer != 0) {
        (state->second_timer)--;
    }
    if (state->turn_back_cooldown != 0) {
        (state->turn_back_cooldown)--;
    }
}

void Shot_free(void *work);

/* Frees this actor and removes its partner actor (mode 2, run once). Frees the extra shot too when the
   partner has bit 0x40 of byte 0xF. */
void Actor1C_free(ACTOR1C_WORK *actor) {
    u8 *object;

    Actor_free(actor);
    (actor->state.partner)[8] = 2;
    object = actor->state.partner;
    (*(void (****)(u8 *))0x1F800058)[object[2]][object[4]](object);
    if ((actor->state.partner)[0xF] & 0x40) {
        Shot_free(Actor1A_carried_shot);
    }
}

/* Stands still for 60 frames, then reports done. */
void Actor1C_act_wait(ACTOR1C_WORK *actor) {
    u16 *state = (u16 *)(&actor->state.ai_flags);

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 0;
        actor->speed_x = 0;
        actor->state.wait_timer = 0x3C;
        actor->state.anim_start = 0;
        actor->state.ai_flags &= 0xFEFF;
    case 1:
        if (--*(s16 *)&state[2] < 0) {
            state[0] |= 1;
        }
        break;
    }
}

extern s32 (*Actor1C_run_variant_tbl[])();

/* Drives along the node list: runs the variant's routine from Actor1C_run_variant_tbl. Actions 1 (forward) and 2 (backing up) are
   the same code with two tables. It also writes the variant into the step byte, which those routines do not
   use (they keep their step in byte 0xB). */
void Actor1C_act_run(OBJ_WORK *actor) {
    u8 variant;

    variant = actor->variant;
    actor->step = variant;
    Actor1C_run_variant_tbl[variant]();
}

extern s32 (*Actor1C_back_away_variant_tbl[])();

/* Drives along the node list: runs the variant's routine from Actor1C_back_away_variant_tbl. Actions 1 (forward) and 2 (backing up) are
   the same code with two tables. It also writes the variant into the step byte, which those routines do not
   use (they keep their step in byte 0xB). */
void Actor1C_act_back_away(OBJ_WORK *actor) {
    u8 variant;

    variant = actor->variant;
    actor->step = variant;
    Actor1C_back_away_variant_tbl[variant]();
}

extern s16 Actor1C_speed_tbl[];

/* Turn at a junction: coasts, slowing to half of variant 0's speed, until it is inside the box of the
   node it just reached, then turns to the next node and reports done once it faces it. */
void Actor1C_act_turn(ACTOR1C_WORK *actor) {
    ACTOR1C_STATE *state = &actor->state;
    PATH_NODE *box;
    s16 turn;
    s32 px, pz, left, near;
    s16 width, depth;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->state.anim_start = 0;
        actor->state.ai_flags &= 0xFEFF;
    case 1:
        box = state->prev_node;
        width = box->width;
        left = box->pos_x - (width >> 1);
        px = actor->x - left;
        depth = box->depth;
        near = box->pos_z - (depth >> 1);
        pz = actor->z - near;
        if ((u32)px < width && (u32)pz < depth) {
            actor->step = 2;
            goto turning;
        }
        if ((Actor1C_speed_tbl[0] >> 1) < actor->speed_x) {
            actor->speed_x -= (u16)actor->accel_x;
        }
        Obj_move_by_heading(actor, actor->speed_x, 0, 0);
        break;
    case 2:
    turning:
        if (((actor->heading - (s16)Vec_heading(&actor->x, &state->target_x) + 0x200) & 0xFFF) < 0x400) {
            actor->step = 3;
        }
    case 3:
        turn = Vec_turn_step(&actor->x, &state->target_x, actor->heading, actor->turn_rate);
        actor->heading = ((u16)actor->heading + turn) & 0xFFF;
        Obj_move_by_heading(actor, actor->speed_x, 0, 0);
        if (turn == 0) {
            state->ai_flags |= 1;
            ((ACTOR1A_WORK *)state->partner)->state_flags &= 0xFB;
        }
        break;
    }
}

/* Turn at a junction while backing up: the same as the forward turn, moving backward and bringing its
   rear toward the next node. */
void Actor1C_act_back_turn(ACTOR1C_WORK *actor) {
    ACTOR1C_STATE *st = &actor->state;
    PATH_NODE *box;
    s16 turn;
    s32 dx, dz, heading;
    s16 width, depth;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->state.anim_start = 0;
        actor->state.ai_flags |= 0x100;
    case 1:
        box = st->prev_node;
        width = box->width;
        dx = actor->x - (box->pos_x - (width >> 1));
        depth = box->depth;
        dz = actor->z - (box->pos_z - (depth >> 1));
        if ((u32)dx < width && (u32)dz < depth) {
            actor->step = 2;
        } else {
            if ((*(s16 *)Actor1C_speed_tbl >> 1) < actor->speed_x) {
                actor->speed_x -= (u16)actor->accel_x;
            }
            Obj_move_by_heading(actor, -actor->speed_x, 0, 0);
            break;
        }
    case 2:
        heading = actor->heading;
        turn = Vec_turn_step(&actor->x, &st->target_x, (heading + 0x800) & 0xFFF, actor->turn_rate);
        actor->heading = ((u16)actor->heading + turn) & 0xFFF;
        Obj_move_by_heading(actor, -actor->speed_x, 0, 0);
        if (turn == 0) {
            st->ai_flags |= 1;
            ((ACTOR1A_WORK *)st->partner)->state_flags &= 0xFB;
        }
        break;
    }
}

/* Setting off: takes half of the variant's speed and animation 3, then after 5 frames animation 4 and
   reports done. It does not move here. */
void Actor1C_act_start(ACTOR1C_WORK *actor) {
    u16 *work = (u16 *)(&actor->state.ai_flags);

    s16 speed;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 3;
        speed = Actor1C_speed_tbl[actor->variant];
        actor->state.wait_timer = 5;
        actor->state.anim_start = 0;
        actor->state.ai_flags &= 0xFEFF;
        actor->speed_x = speed >> 1;
    case 1:
        if ((s16)--work[2] < 0) {
            work[0] |= 1;
            actor->anim_no = 4;
        }
        break;
    }
}

/* Brakes while going forward: slows to half of the variant's speed, then stops dead, waits 10 frames
   and reports done. */
void Actor1C_act_brake(ACTOR1C_WORK *actor) {
    ACTOR1C_STATE *state = &actor->state;
    s32 speed;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 5;
        actor->state.anim_start = 0;
        actor->state.ai_flags &= 0xFEFF;
    case 1:
        if (((*(u16 *)&Actor1C_speed_tbl[actor->variant] << 16) >> 17) < actor->speed_x) {
            actor->speed_x = actor->speed_x - (u16)actor->accel_x;
            Obj_move_by_heading(actor, actor->speed_x, 0, 0);
            break;
        }
        actor->step = 2;
        actor->anim_no = 6;
        actor->speed_x = 0;
        state->wait_timer = 0xA;
    case 2:
        if ((s16)--state->wait_timer < 0) {
            state->ai_flags |= 1;
        }
        break;
    }
}

/* Brakes while backing up: the same as the forward brake, moving backward. */
void Actor1C_act_back_brake(ACTOR1C_WORK *actor) {
    ACTOR1C_STATE *work = &actor->state;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 5;
        actor->state.anim_start = 0;
        actor->state.ai_flags |= 0x100;
    case 1:
        if (actor->speed_x > Actor1C_speed_tbl[actor->variant] >> 1) {
            actor->speed_x -= (u16)actor->accel_x;
            Obj_move_by_heading(actor, -actor->speed_x, 0, 0);
            break;
        }
        actor->step = 2;
        actor->anim_no = 6;
        actor->speed_x = 0;
        work->wait_timer = 0xA;
    case 2:
        if ((s16) --work->wait_timer < 0) {
            work->ai_flags |= 1;
        }
        break;
    }
}

/* Forward drive: turns toward the next node and speeds up; on reaching it picks a way out (a new
   direction starts the junction turn). When it sees the player and the cooldown is over, it reports
   done and turns its path around. */
void Actor1C_run_variant0(ACTOR1C_WORK *work) {
    extern u8 *Actor1C_node_tbl[];
    extern s16 Actor1C_speed_tbl[];
    extern u16 Actor1C_accel_tbl[];
    void Sight_probe_reset(void *);
    s32 Actor1C_path_exit_pick();
    void Actor1C_path_reverse();
    ACTOR1C_STATE *state = &work->state;
    PATH_NODE *node;
    s32 dx;
    s32 dz;
    s32 found;
    s8 side;
    u8 *owner;

    switch (work->drive_step) {
    case 0:
        work->drive_step = 1;
        work->accel_x = (s16)Actor1C_accel_tbl[work->variant] >> 1;
        work->state.anim_start = 0;
        Sight_probe_reset(&work->state.sight_probe[0]);
        work->state.ai_flags &= 0xFEEF;
    case 1:
        node = state->path_node;
        dx = work->x - node->pos_x;
        dz = work->z - node->pos_z;
        if (dx * dx + dz * dz <= 0x1FFFFF) {
            found = Actor1C_path_exit_pick(work);
            state->node_id = *(u16 *)state->path_node;
            state->prev_node = state->path_node;
            node = Actor1C_node_tbl[work->variant] + *(s8 *)(state->path_node + (s16)found + 0xC) * 20;
            state->path_node = node;
            state->target_x = (u16)node->pos_x;
            state->target_y = 0;
            state->target_z = (u16)((PATH_NODE *)state->path_node)->pos_z;
            side = found & 3;
            if (state->path_dir != side) {
                work->act = 3;
                *(s16 *)&work->step = 0;
                owner = state->partner;
                owner[0xE] |= 4;
            }
            state->path_dir = side;
            state->ai_flags &= 0xFFEF;
        } else {
            work->heading = ((u16)work->heading + Vec_turn_step(&work->x, &state->target_x, work->heading, 0x800)) & 0xFFF;
        }
        if (work->speed_x < Actor1C_speed_tbl[work->variant]) {
            work->speed_x += (u16)work->accel_x;
        }
        Obj_move_by_heading(work, work->speed_x, 0, 0);
        if (state->turn_back_cooldown == 0 && (state->ai_flags & 0x10)) {
            state->ai_flags |= 0x21;
            Actor1C_path_reverse(work);
        }
        break;
    }
}

extern u8 *Actor1C_node_tbl[];
extern u16 Actor1C_accel_tbl[];

/* Forward drive that never stops for the player: turns toward the next node, speeds up, and picks a way
   out at each node (a new direction starts the junction turn). */
void Actor1C_run_variant1(ACTOR1C_WORK *work) {
    ACTOR1C_STATE *part = &work->state;
    PATH_NODE *node;
    u8 *owner;
    s32 dx;
    s32 dz;
    s32 pick;
    s16 kind;

    switch (work->drive_step) {
    case 0:
        work->drive_step = 1;
        work->accel_x = (s16)Actor1C_accel_tbl[work->variant] >> 1;
        work->state.anim_start = 0;
        work->state.ai_flags &= 0xFEFF;
    case 1:
        node = part->path_node;
        dx = work->x - node->pos_x;
        dz = work->z - node->pos_z;
        if (dx * dx + dz * dz < 0x200000) {
            pick = Actor1C_path_exit_pick(work);
            part->node_id = *(u16 *)part->path_node;
            part->prev_node = part->path_node;
            node = Actor1C_node_tbl[work->variant] + *(s8 *)(part->path_node + (s16)pick + 0xC) * 0x14;
            part->path_node = node;
            part->target_x = (u16)node->pos_x;
            part->target_y = 0;
            part->target_z = (u16)((PATH_NODE *)part->path_node)->pos_z;
            kind = pick & 3;
            if (part->path_dir != kind) {
                work->act = 3;
                *(s16 *)&work->step = 0;
                owner = part->partner;
                owner[0xE] |= 4;
            }
            part->path_dir = kind;
        } else {
            work->heading = ((u16)work->heading + Vec_turn_step(&work->x, &part->target_x, work->heading, 0x800)) & 0xFFF;
        }
        if (work->speed_x < Actor1C_speed_tbl[work->variant]) {
            work->speed_x += (u16)work->accel_x;
        }
        Obj_move_by_heading(work, work->speed_x, 0, 0);
        break;
    }
}

void Sight_probe_reset(void *);
s32 Actor1C_path_exit_pick();

/* Forward drive that reports done when it sees the player close (squared distance up to 0x120000) and
   the cooldown is over; otherwise follows the nodes like the other drive routines. */
void Actor1C_run_variant2(ACTOR1C_WORK *actor) {
    ACTOR1C_STATE *work = &actor->state;
    s32 dx;
    s32 dz;
    s32 found;
    s8 dir;
    PATH_NODE *node;
    u16 type;
    u16 speed;

    switch (actor->drive_step) {
    case 0:
        actor->drive_step = 1;
        speed = Actor1C_accel_tbl[actor->variant];
        actor->state.anim_start = 0;
        actor->accel_x = (s16)speed >> 1;
        Sight_probe_reset(&actor->state.sight_probe[0]);
        actor->state.ai_flags &= 0xFEFF;
    case 1:
        dx = actor->x - ((PATH_NODE *)work->path_node)->pos_x;
        dz = actor->z - ((PATH_NODE *)work->path_node)->pos_z;
        if (dx * dx + dz * dz <= 0x1FFFFF) {
            found = Actor1C_path_exit_pick(actor);
            work->node_id = *(u16 *)work->path_node;
            work->prev_node = work->path_node;
            node = Actor1C_node_tbl[actor->variant] + *(s8 *)(work->path_node + (s16)found + 0xC) * 0x14;
            work->path_node = node;
            work->target_x = (u16)node->pos_x;
            work->target_y = 0;
            work->target_z = (u16)((PATH_NODE *)work->path_node)->pos_z;
            dir = found & 3;
            if (work->path_dir != dir) {
                actor->act = 3;
                *(s16 *)&actor->step = 0;
                (work->partner)[0xE] |= 4;
            }
            work->path_dir = dir;
            work->ai_flags &= 0xFFEF;
        } else {
            actor->heading = ((u16)actor->heading +
                Vec_turn_step(&actor->x, &work->target_x, actor->heading, 0x800)) & 0xFFF;
        }
        if (actor->speed_x < Actor1C_speed_tbl[actor->variant]) {
            actor->speed_x += (u16)actor->accel_x;
        }
        Obj_move_by_heading(actor, actor->speed_x, 0, 0);
        if (work->turn_back_cooldown == 0 && (work->ai_flags & 0x10) && actor->player_dist <= 0x120000) {
            work->ai_flags |= 0x21;
        }
        break;
    }
}

#include "stage_w5_path.h"

s32 Actor1C_path_branch_pick();
void Actor1C_path_reverse();

/* Backs along the node list, rear first. At a node with both a way straight on and a side way it backs
   straight past for a moment, stops, turns its path around and drives forward again; otherwise it picks
   a way out and keeps backing. */
void Actor1C_back_away_variant0(ACTOR1C_WORK *actor) {
    W5Path *st = (W5Path *)(&actor->state.ai_flags);
    W5Node *node;
    s32 dx;
    s32 dz;
    s32 dist = -1;
    s16 dir;
    s32 unused[2];

    switch (actor->drive_step) {
    case 0:
        actor->drive_step = 2;
        {
            u16 flags = st->flags | 0x100;

            actor->accel_x = (s16)Actor1C_accel_tbl[actor->variant] >> 1;
            st->flags = flags;
            if (flags & 0x40) {
            if (*(s8 *)(actor->state.prev_node + ((actor->state.path_dir + 2) & 3) + 0xC) != dist) {
                actor->drive_step = 3;
                actor->state.blocked_sides |= 0x8000 >> ((actor->state.prev_path_dir + 2) & 3);
                goto check;
            }
            }
        }
        st->flags &= 0xFFBF;
    case 2:
        node = st->node;
        dx = actor->x - node->x;
        dz = actor->z - node->z;
        dist = dx * dx + dz * dz;
        if (dist <= 0x1FFFFF) {
            if ((s16)Actor1C_path_branch_pick(actor, dist) != 4) {
                actor->drive_step = 3;
                dir = st->dir;
            } else {
                dir = Actor1C_path_exit_pick(actor);
                if (st->dir != dir) {
                    actor->act = 4;
                    *(u16 *)&actor->step = 0;
                    st->flags |= 0x40;
                    st->model[0xE] |= 4;
                }
            }
            st->nodeId = st->node->id;
            st->prevNode = st->node;
            st->node = (W5Node *)(Actor1C_node_tbl[actor->variant] + *(s8 *)((u8 *)st->node + dir + 0xC) * 0x14);
            st->targetX = st->node->x;
            st->targetY = 0;
            st->targetZ = st->node->z;
            {
                u8 old = st->dir;

                dir &= 3;
                st->dir = dir;
                st->prevDir = old;
            }
        } else {
            actor->heading = ((u16)actor->heading + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->x, &st->targetX, (actor->heading + 0x800) & 0xFFF, 0x800)) & 0xFFF;
        }
        goto move;
    case 3:
    check:
        node = st->prevNode;
        dx = actor->x - node->x;
        dz = actor->z - node->z;
        dist = dx * dx + dz * dz;
        if (dist > 0x200000) {
            actor->drive_step = 4;
            actor->anim_no = 6;
            actor->speed_x = 0;
            st->timer = 0xA;
            goto wait;
        }
    move:
        if (actor->speed_x < Actor1C_speed_tbl[actor->variant]) {
            actor->speed_x += (u16)actor->accel_x;
        }
        Obj_move_by_heading(actor, -actor->speed_x, 0, 0);
        break;
    case 4:
    wait:
        if (--st->timer < 0) {
            u16 flags;

            actor->act = 5;
            *(u16 *)&actor->step = 0;
            flags = st->flags;
            st->flags = flags & 0xFFDF;
            if (!(flags & 0x40)) {
                st->blocked |= 0x8000 >> ((st->dir + 2) & 3);
            }
            Actor1C_path_reverse(actor, dist);
            st->cooldown = 0x78;
            st->flags &= 0xFFBF;
        }
        break;
    }
}

/* Backs along the node list, rear first. At a node with both a way straight on and a side way it backs
   straight past for a moment, stops, turns its path around and drives forward again; otherwise it picks
   a way out and keeps backing. */
void Actor1C_back_away_variant2(ACTOR1C_WORK *actor) {
    W5Path *st = (W5Path *)(&actor->state.ai_flags);
    W5Node *node;
    s32 dx;
    s32 dz;
    s32 dist = -1;
    s16 dir;
    s32 unused[2];

    switch (actor->drive_step) {
    case 0:
        actor->drive_step = 2;
        {
            u16 flags = st->flags | 0x100;

            actor->accel_x = (s16)Actor1C_accel_tbl[actor->variant] >> 1;
            st->flags = flags;
            if (flags & 0x40) {
            if (*(s8 *)(actor->state.prev_node + ((actor->state.path_dir + 2) & 3) + 0xC) != dist) {
                actor->drive_step = 3;
                actor->state.blocked_sides |= 0x8000 >> ((actor->state.prev_path_dir + 2) & 3);
                goto check;
            }
            }
        }
        st->flags &= 0xFFBF;
    case 2:
        node = st->node;
        dx = actor->x - node->x;
        dz = actor->z - node->z;
        dist = dx * dx + dz * dz;
        if (dist <= 0x1FFFFF) {
            if ((s16)Actor1C_path_branch_pick(actor, dist) != 4) {
                actor->drive_step = 3;
                dir = st->dir;
            } else {
                dir = Actor1C_path_exit_pick(actor);
                if (st->dir != dir) {
                    actor->act = 4;
                    *(u16 *)&actor->step = 0;
                    st->flags |= 0x40;
                    st->model[0xE] |= 4;
                }
            }
            st->nodeId = st->node->id;
            st->prevNode = st->node;
            st->node = (W5Node *)(Actor1C_node_tbl[actor->variant] + *(s8 *)((u8 *)st->node + dir + 0xC) * 0x14);
            st->targetX = st->node->x;
            st->targetY = 0;
            st->targetZ = st->node->z;
            {
                u8 old = st->dir;

                dir &= 3;
                st->dir = dir;
                st->prevDir = old;
            }
        } else {
            actor->heading = ((u16)actor->heading + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->x, &st->targetX, (actor->heading + 0x800) & 0xFFF, 0x800)) & 0xFFF;
        }
        goto move;
    case 3:
    check:
        node = st->prevNode;
        dx = actor->x - node->x;
        dz = actor->z - node->z;
        dist = dx * dx + dz * dz;
        if (dist > 0x200000) {
            actor->drive_step = 4;
            actor->anim_no = 6;
            actor->speed_x = 0;
            st->timer = 0xA;
            goto wait;
        }
    move:
        if (actor->speed_x < Actor1C_speed_tbl[actor->variant]) {
            actor->speed_x += (u16)actor->accel_x;
        }
        Obj_move_by_heading(actor, -actor->speed_x, 0, 0);
        break;
    case 4:
    wait:
        if (--st->timer < 0) {
            u16 flags;

            actor->act = 5;
            *(u16 *)&actor->step = 0;
            flags = st->flags;
            st->flags = flags & 0xFFDF;
            if (!(flags & 0x40)) {
                st->blocked |= 0x8000 >> ((st->dir + 2) & 3);
            }
            Actor1C_path_reverse(actor, dist);
            st->cooldown = 0x78;
            st->flags &= 0xFFBF;
        }
        break;
    }
}

/* Stops and sets bits 0x01 and 0x04 of its partner's byte 0xE, waits 10 and then 120 frames, and reports done
   once the player is farther than a squared distance of 0x120000. */
void Actor1C_act_halt_near(ACTOR1C_WORK *work) {
    ACTOR1C_STATE *state = &work->state;
    u8 *held;

    switch (work->step) {
    case 0:
        held = work->state.partner;
        work->step = 1;
        work->anim_no = 6;
        work->speed_x = 0;
        work->state.wait_timer = 0xA;
        work->state.anim_start = 0;
        held[0xE] |= 5;
        work->state.ai_flags &= 0xFEFF;
    case 1:
        if (--state->wait_timer < 0) {
            work->step = 2;
            state->wait_timer = 0x78;
    case 2:
            if (--state->wait_timer < 0) {
                work->step = 3;
    case 3:
                if (work->player_dist > 0x120000) {
                    state->ai_flags |= 1;
                    held = state->partner;
                    held[0xE] &= 0xFA;
                }
            }
        }
        break;
    }
}

/* Destroyed: the partner gets action 2; after 60 frames a blast, the actor is hidden (and freed when
   flag 0x200 is set) and its pickups are thrown out. */
void Actor1C_act_die(ACTOR1C_WORK *actor) {
    ACTOR1C_STATE *st = &actor->state;
    EFFECT80_WORK *child;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 0xD;
        actor->state.wait_timer = 0x3C;
        actor->state.anim_start = 0;
        (actor->state.partner)[9] = 2;
        (*(s16 *)&((ACTOR1A_WORK *)actor->state.partner)->step) = 0;
        actor->state.ai_flags &= 0xFEFF;
    case 1:
        if (--st->wait_timer < 0) {
            child = Effect_alloc();
            if (child != 0) {
                child->flags = 5;
                child->kind = 0x80;
                child->variant = 0x42;
                *(W5Vec16 *)&child->pos_x = *(W5Vec16 *)&actor->joint0_x;
            }
            if (st->ai_flags & 0x200) {
                Actor_free(actor);
            }
            actor->xE = 0;
            actor->xF = 0;
            actor->flags &= 0xFC;
            Obj_drops_spawn(actor, &actor->x);
        }
        break;
    }
}

#include "stage_wait_state.h"

/* Stops while its partner is in the paired action: after 10 frames, reports done once bit 0x02 of the
   partner's byte 0xE is clear or bit 0x40 is set. */
void Actor1C_act_halt_pair(ACTOR1C_WORK *actor) {
    WaitState *state = (WaitState *)(&actor->state.ai_flags);

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 6;
        actor->speed_x = 0;
        actor->state.wait_timer = 0xA;
        actor->state.anim_start = 0;
        actor->state.ai_flags &= 0xFEFF;
    case 1:
        if ((s16)--state->timer >= 0) {
            break;
        }
        actor->step = 2;
    case 2:
        if (((*(s32 **)((u8 *)state + 0x34))[3] & 0x420000) != 0x20000) {
            state->flags |= 1;
        }
        break;
    }
}

typedef struct {
    u8 open[4];
} Sides_80115E98;

/* One cell of the grid. exits holds the next cell on each side, or -1. */
typedef struct {
    /* 0x0 */ u8 pad0[0xC];
    /* 0xC */ s8 exits[4];
} Cell_80115E98;

typedef struct {
    /* 0x00 */ u8 pad00[2];
    /* 0x02 */ u16 seed;
    /* 0x04 */ u8 pad04[0x34];
    /* 0x38 */ Cell_80115E98 *cell;
    /* 0x3C */ u8 pad3C[0xD];
    /* 0x49 */ s8 from;
    /* 0x4A */ u8 pad4A[6];
    /* 0x50 */ u16 blocked;
} Work_80115E98;

/* Picks the way out (0 to 3) of the node: not to where it came from and not a blocked side, else 4.
   Variant 1 takes the side toward the player when open; variant 0 drops that side when there is
   another. Otherwise the seed picks among the open ones. */
s32 Actor1C_path_exit_pick(ACTOR1C_WORK *actor) {
    extern Sides_80115E98 Actor1C_path_sides_init;
    Sides_80115E98 sides = Actor1C_path_sides_init;
    Work_80115E98 *work = (Work_80115E98 *)(&actor->state.ai_flags);
    s16 i;
    s16 count;
    s16 pick;
    u8 *way;
    u32 side;

    if (actor->variant == 1) {
        side = (u32)((Vec_heading(&actor->x, &Player_pos) + 0x200) & 0xFFF) >> 10;
        if (work->cell->exits[side] != -1 && work->from != work->cell->exits[side] && !(work->blocked & (0x8000 >> side))) {
            sides.open[side] = 1;
            count = 1;
            goto choose;
        }
    }
    count = 0;
    i = 0;
    do {
        if (work->cell->exits[i] != -1 && work->from != work->cell->exits[i] && !(work->blocked & (0x8000 >> i))) {
            sides.open[i] = 1;
            count++;
        }
        i++;
    } while (i < 4);
    if (actor->variant == 0) {
        way = &sides.open[(u32)((Vec_heading(&actor->x, &Player_pos) + 0x200) & 0xFFF) >> 10];
        if (*way != 0 && count >= 2) {
            *way = 0;
            count--;
        }
    }
choose:
    work->blocked = 0;
    if (count == 0) {
        return 4;
    }
    pick = (work->seed & 3) % count;
    count = 0;
    for (i = 0; i < 4; i++) {
        count += sides.open[i];
        if (pick < count) {
            break;
        }
    }
    return i;
}

typedef struct { u8 pad[0xC]; s8 cell[4]; } Grid;
typedef struct { u8 b[4]; } Found4;
extern Found4 Actor1C_path_sides_init;

/* Used while backing: returns 4 unless the node goes on straight ahead and has a way to the left or
   right; then returns one of the side ways by the seed. The caller only tests for 4. */
s32 Actor1C_path_branch_pick(ACTOR1C_WORK *actor) {
    Found4 found = Actor1C_path_sides_init;
    s16 count = 0;
    s16 i;
    s16 pick;
    s32 slot;
    s32 next;

    slot = (actor->state.path_dir - 1) & 3;
    if (*(s8 *)(actor->state.path_node + slot + 0xC) != -1) {
        found.b[slot] = 1;
        count = 1;
    }
    next = (actor->state.path_dir + 1) & 3;
    if (*(s8 *)(actor->state.path_node + next + 0xC) != -1) {
        found.b[next] = 1;
        count++;
    }
    if (((Grid *)actor->state.path_node)->cell[actor->state.path_dir] == -1 || count == 0) {
        return 4;
    }
    pick = (actor->state.frame_random & 3) % count;
    count = 0;
    for (i = 0; i < 4; i++) {
        count += found.b[i];
        if (pick < count) {
            break;
        }
    }
    return i;
}

/* Takes the damage in the hit word from the life (only hits of types 0x38000000 count; others just make
   a sound). At 0, unless the partner's byte 0xE has bit 0x80, starts the destroyed action and stops
   taking hits. Always returns 1. */
s32 Actor1C_damage_take(ACTOR1C_WORK *actor) {
    ACTOR1C_STATE *state = &actor->state;
    u32 hit = actor->state.hit_word;
    s32 damage = hit & 0xFFFFFF;
    s16 health;

    if (damage != 0) {
        if (hit & 0x38000000) {
            (actor->state.partner)[0xF] |= 1;
            health = actor->life;
            if (health > 0) {
                actor->life_before = health;
                actor->life -= damage;
                if (actor->life > 0) {
                    goto alive;
                }
            }
            if (!((s8)((ACTOR1A_WORK *)actor->state.partner)->state_flags & 0x80)) {
                Sound_call2(0xA2, (s16 *)(&actor->x));
                actor->act = 8;
                *(s16 *)&actor->step = 0;
                actor->state.ai_flags = (actor->state.ai_flags & 0xFFFD) | 4;
                (actor->state.partner)[0xE] = 0x40;
            } else {
            alive:
                Sound_call2(0xA0, (s16 *)(&actor->x));
            }
            actor->color = 0x7FFF;
            (state->partner)[0xF] |= 2;
        } else {
            Sound_call2(0xA3, (s16 *)(&actor->x));
        }
    }
    return 1;
}

extern u8 Actor1C_wait_bar_y_tbl[];
extern s32 Actor1C_wait_bar_color_tbl[];
extern s32 Actor1C_checked_frame;
extern s32 Actor1C_pass_running;
extern s32 Actor1C_pass_wait_timer;
void Hud_bar_color_alloc(u8 *actor, s32 a, s32 b, s32 c, s32 d);
/* Damage for the waiting modes, from a life of its own at 0x35C. Reaching 0 sets story flag 0x605 (and
   the first time 0x610, with a message). While 0x605 is set, the actor joins mode 1 with the set-off
   action, its partner is restarted and a HUD panel is opened for it. Always returns 1. */
s32 Actor1C_wait_damage_take(ACTOR1C_WORK *actor) {
    ACTOR1C_STATE *st = &actor->state;
    s32 hit = (s32)actor->state.hit_word & 0xFFFFFF;

    if (hit != 0) {
        if ((s32)actor->state.hit_word & 0x38000000) {
            ((ACTOR1A_WORK *)actor->state.partner)->option_flags |= 1;
            if ((actor->state.wait_life -= hit) <= 0 && !((s8)((ACTOR1A_WORK *)actor->state.partner)->state_flags & 0x80)) {
                Sound_call2(0xA2, (s16 *)(&actor->x));
                Sce_flag_on(0x605);
                if (Sce_flag_test((s32)0x610) == 0) {
                    MojiTaskExec2(4, 5);
                    Sce_flag_on(0x610);
                    Actor1C_pass_running = 0;
                    Actor1C_pass_wait_timer = 8;
                    Actor1C_checked_frame = *(u8 *)0x1F800000;
                }
            } else {
                Sound_call2(0xA0, (s16 *)(&actor->x));
            }
            actor->color = 0x7FFF;
            ((ACTOR1A_WORK *)st->partner)->option_flags |= 2;
        } else {
            Sound_call2(0xA3, (s16 *)(&actor->x));
        }
    }
    if (Sce_flag_test((s32)0x605) != 0) {
        actor->mode = 1;
        actor->act = 5;
        *(s16 *)&actor->step = 0;
        ((ACTOR1A_WORK *)st->partner)->act = 0;
        (*(u16 *)&((ACTOR1A_WORK *)st->partner)->step) = 0;
        Hud_bar_color_alloc(actor, 0, Actor1C_wait_bar_y_tbl[actor->variant], 0x60, Actor1C_wait_bar_color_tbl[actor->variant]);
    }
    return 1;
}

#include "stage_swap_116528.h"

/* Turns the path around: the node ahead and the node behind change places, the target becomes the new
   node ahead and the direction is turned by two. */
void Actor1C_path_reverse(u8 *actor) {
    Swap116528 *swap = (Swap116528 *)actor;
    Clip116528 *next;
    Clip116528 *old;

    swap->frame = swap->cur->h0;
    swap->first = swap->next->h4;
    swap->zero = 0;
    swap->second = swap->next->h6;
    old = swap->cur;
    swap->cur = swap->next;
    swap->next = old;
    swap->slot = (swap->slot + 2) & 3;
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

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor4E_free alone has 144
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

/* Entry: runs the mode routine. */
void Actor24_r2_main(OBJ_WORK *obj) {
    Actor24_r2_mode_tbl[obj->mode](obj);
}

typedef struct { s32 v[4]; } Fix80116A2C;
typedef struct { s16 x, y, z, pad; } Vec80116A2C;
extern u8 Actor24_r2_body_box[];
extern Fix80116A2C Actor24_r2_ahead_fixed_pos;
s32 Vec_move_by_heading(void *, void *, s32, s16, s32, s32);
void Actor24_r2_play(ACTOR24_R2_WORK *);

/* Sets up model, colour, life 0x80 and body box, keeps a point a short way ahead of it, goes to mode 1
   and runs the first frame. */
void Actor24_r2_init(ACTOR24_R2_WORK *actor) {
    ACTOR24_R2_STATE *work;

    actor->flags |= 2;
    work = &actor->state.act_flags;
    if (actor->variant != 0) {
        Obj_model_set((s32)actor, (s32)(&actor->variant));
    } else {
        Obj_model_set((s32)actor, 0);
    }
    *(s32 *)&actor->scale_x = 0x021A021A;
    *(s32 *)&actor->scale_z = 0x21A;
    actor->color = 0x4210;
    work->act_flags = 0;
    work->unk_34C = 0;
    Actor24_r2_ahead_fixed_pos = *(Fix80116A2C *)&actor->x_fixed;
    *(Vec80116A2C *)&work->ahead_x = *(Vec80116A2C *)&actor->x;
    Vec_move_by_heading(&work->ahead_x, &Actor24_r2_ahead_fixed_pos, actor->heading, 0x100, 0, 0);
    work->head_yaw = 0;
    actor->life = 0x80;
    actor->life_max = 0x80;
    actor->life_before = 0x80;
    actor->body_box = Actor24_r2_body_box;
    actor->pitch = 0;
    actor->roll = 0;
    *(s32 *)&actor->speed_x = 0;
    *(s32 *)&actor->speed_z = 0;
    actor->examine_box = 0;
    actor->mode = 1;
    actor->act = 0;
    *(s16 *)&actor->step = 0;
    Obj_anim_set(actor, 0, 0);
    Actor24_r2_play(actor);
}

typedef struct { s16 v[4]; } Vec80116B70;
typedef struct { s32 v[4]; } Long80116B70;
extern void (*Actor24_r2_act_tbl[])(u8 *);
extern void Obj_anim_set_pose(u8 *, s32, s32);

/* Mode 1: runs the action (back to action 0 when done), animates, applies the joint angle at 0x352,
   draws the shadow and queues itself for the test against solid objects. */
void Actor24_r2_play(ACTOR24_R2_WORK *actor) {
    actor->prev_anim_no = actor->anim_no;
    *(Vec80116B70 *)&actor->prev_x = *(Vec80116B70 *)&actor->x;
    *(Long80116B70 *)&actor->prev_x_fixed = *(Long80116B70 *)&actor->x_fixed;
    *(Vec80116B70 *)&actor->prev_pitch = *(Vec80116B70 *)&actor->pitch;
    actor->color = 0x4210;
    actor->state.random = rand();
    Actor24_r2_act_tbl[actor->act](actor);
    if (actor->state.act_flags & 1) {
        actor->act = 0;
        *(s16 *)&actor->step = 0;
        actor->state.act_flags &= 0xFFFE;
    }
    if (actor->prev_anim_no != actor->anim_no) {
        Obj_anim_set_pose(actor, actor->anim_no, 0);
    } else {
        Obj_anim_step_pose(actor);
    }
    *(u16 *) 0x1F800132 = actor->state.head_yaw;
    Obj_model_build_yaw(actor);
    if (actor->flags & 2) {
        Shadow_queue_obj((UpdateActor *) actor, 0x30, 0x200, 0);
    }
    Obj_solid_add((UpdateActor *) actor, 3, -1, 0);
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor24_r2_free alone has 144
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
void Actor24_r2_free(void) {
    ((void (*)())Actor_free)();
}

/* Action that only sets animation 0, once. */
void Actor24_r2_act0(BOSS_WORK *actor) {
    if (actor->phase == 0) {
        actor->phase++;
        actor->flags = 0;
    }
}

#define actor_8010A914 ((u8 *)arg)
/* Talking animation: starts animation 0; plays animation 8 when the text system raises flag 0x200000 of
 * Moji_flag, and returns to animation 0 when that one ends. */
void Actor24_r2_act1(ACTOR24_R2_WORK *arg) {
    u8 step = actor_8010A914[0xA];

    switch (step) {
    case 0:
        actor_8010A914[0xA] = step + 1;
        actor_8010A914[0xAC] = 0;
    case 1:
        if (*(s32 *)&Moji_flag & 0x200000) {
            actor_8010A914[0xAC] = 8;
            actor_8010A914[0xA]++;
        }
        break;
    case 2:
        if (((ACTOR24_R2_WORK *)actor_8010A914)->anim_end < 0) {
            actor_8010A914[0xA] = step - 1;
            actor_8010A914[0xAC] = 0;
        }
        break;
    }
}
#undef actor_8010A914

/* Keeps one joint turned toward the player (the angle at 0x352, the body heading stays). While bit 2 of
   byte 0xF is set, it uses animation 8 on message flag 0x200000 and 0 when the animation ends. */
void Actor24_r2_act_look(ACTOR24_R2_WORK *work) {
    ACTOR24_R2_STATE *state = &work->state;
    PLAYER_WORK *player = (u8 *)&Player_work;
    s16 turn;
    s32 facing;
    s32 offset;

    switch (work->step) {
    case 0:
        work->step++;
        work->anim_no = 0;
        work->turn_rate = *(u16 *)&work->xC;
    case 1:
        facing = work->heading;
        offset = (s16)state->head_yaw;
        turn = Vec_turn_step(&work->x, &player->x, (facing + offset) & 0xFFF, work->turn_rate);
        state->head_yaw = (state->head_yaw + turn) & 0xFFF;
        break;
    }
    if (work->xF & 2) {
        if (*(s32 *)Moji_flag & 0x200000) {
            work->anim_no = 8;
        } else if (work->anim_end < 0) {
            work->anim_no = 0;
        }
    }
}

extern void (*Actor26_r3_type_tbl[])(AnimActor *);

/* Saves last frame's placement, runs the routine picked by the variant (byte 3), then
 * queues the shadow and steps the animation. The first call only sets byte 9. */
void Actor26_r3_main(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    Actor26_r3_type_tbl[actor->type](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->step != 0) {
        Obj_anim_step((UpdateActor *)actor);
    } else {
        actor->step++;
    }
}

RODATA_WORDS(Actor1C_path_sides_init, "0x00000000");
RODATA_FILE(08);
extern u8 Talk_message_number;
void Actor26_r3_talk_init(ACTOR26_R3_WORK *arg0);
s32 Actor26_r3_talk_try(UpdateActor *update);
s32 Actor26_r3_line_pick(void);

/* An actor the player can talk to, by mode: set up, wait to be examined, turn to the player and show a
   line, wait for the message to end. If the line shown was 0x48 it changes story flags 0x546, 0x235 and 0x213
   and goes to mode 0xB, which does nothing; else it gives control back. */
void Actor26_r3_talk(UpdateActor *actor) {
    TalkPlayer *player = (TalkPlayer *)&Player_work;
    s16 turn;

    switch (actor->routine) {
    case 0:
        Actor26_r3_talk_init((u8 *)actor);
        actor->routine++;
        break;
    case 1:
        if (Actor26_r3_talk_try(actor)) {
            actor->routine++;
        }
        break;
    case 2:
        turn = Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, actor->turnRate);
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
        if (turn == 0 && !Camera_in_move()) {
            Talk_start(&actor->pos, 3, 0, Actor26_r3_line_pick());
            Obj_anim_set(actor, 8, 0);
            actor->step = 0;
            actor->routine++;
        }
        break;
    case 3:
        if (Talk_work[0] == 0) {
            Camera_shot_end();
            if (Talk_message_number == 0x48) {
                Sce_flag_off(0x546);
                Sce_flag_off(0x235);
                Sce_flag_on(0x213);
                actor->routine = 0xA;
            }
            actor->routine++;
        }
        break;
    case 4:
        if (!Camera_in_move()) {
            player->xBD &= ~0x40;
            player->flags |= 2;
            actor->routine = 1;
        }
        break;
    }
    Obj_solid_add(actor, 1, -1, 0);
}

extern s32 Actor26_r3_talk_examine_box;

/* Set-up of the talking actor: model, colour, height from the floor, no life or body box, its size record
   at 0x10 and animation 0. */
void Actor26_r3_talk_init(ACTOR26_R3_WORK *actor) {
    s16 floorY;

    actor->turn_rate = 0x80;
    actor->flags |= 2;
    Obj_model_set((s32) actor, 0);
    *(s32 *)&actor->scale_x = 0x01D701D7;
    *(s32 *)&actor->scale_z = 0x1D7;
    actor->color = 0x4210;
    actor->body_box = 0;
    floorY = Obj_ground_height_get(actor);
    actor->y = floorY;
    actor->y_fixed = (s32) (floorY << 0x10);
    actor->life = 0;
    actor->life_max = 0;
    actor->life_before = 0;
    actor->examine_box = &Actor26_r3_talk_examine_box;
    Obj_anim_set(actor, 0, 0);
    actor->act = 0;
}

extern NpcActor *Player_examine_obj;
extern s32 Camera_pitch;
extern ActorFixed Actor26_r3_talk_camera_target;

/* If the player has examined this actor: sets its turn rate to 1/8 of the gap to the player, holds the
 * player (clears flag 2, sets bit 0x40 of 0xBD), starts a camera shot of the head and returns 1. */
s32 Actor26_r3_talk_try(UpdateActor *base) {
    NpcActor *actor = (NpcActor *)base;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    if (Player_examine_obj == actor) {
        actor->targetAngle = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x40;
        player->x184 = 0;
        Actor26_r3_talk_camera_target.x = actor->head.x;
        Actor26_r3_talk_camera_target.y = actor->head.y - 0x20;
        Actor26_r3_talk_camera_target.z = actor->head.z;
        Camera_shot_start(&Actor26_r3_talk_camera_target, 0x100, Vec_heading(&player->pos, &actor->pos) + 0x800, Camera_pitch);
        return 1;
    }
    return 0;
}

/* Message line for the talk: 0x4A once story flag 0x679 is set, else 0x48 with flag 0x546 and 0x46
   without. */
s32 Actor26_r3_line_pick(void) {
    s32 line;

    if (!Sce_flag_test(0x679)) {
        if (Sce_flag_test(0x546)) {
            line = 0x48;
        } else {
            line = 0x46;
        }
    } else {
        line = 0x4A;
    }
    return line;
}

/* Entry: runs the mode routine. */
void Actor28_r1_main(OBJ_WORK *obj) {
    Actor28_r1_mode_tbl[obj->mode](obj);
}

extern u8 Actor28_r1_body_box[];

/* Mode 0: loads the model, sets life to 0x80 and the body box, keeps a point 0x100 ahead of itself at 0x374,
   and starts action 0 in mode 1. */
void Actor28_r1_init(ACTOR28_R1_WORK *work) {
    HomingVec pos;

    work->flags |= 2;
    Obj_model_set((s32)work, 0);
    *(s32 *)&work->scale_x = 0x02000200;
    *(s32 *)&work->scale_z = 0x200;
    work->color = 0x4210;
    work->act_flags = 0;
    *(s32 *)&work->wait_timer = 0;
    pos = *(HomingVec *)&work->x_fixed;
    *(HomingSVec *)&work->ahead_x = *(HomingSVec *)&work->x;
    Vec_move_by_heading(&work->ahead_x, &pos, work->heading, 0x100, 0, 0);
    work->life = 0x80;
    work->life_max = 0x80;
    work->life_before = 0x80;
    work->body_box = Actor28_r1_body_box;
    work->examine_box = 0;
    work->pitch = 0;
    work->roll = 0;
    *(s32 *)&work->speed_x = 0;
    *(s32 *)&work->speed_z = 0;
    work->mode = 1;
    work->act = 0;
    *(s16 *)&work->step = 0;
    Obj_anim_set(work, 0, 0);
    Actor28_r1_play((UpdateActor *)work);
}

extern void (*Actor28_r1_act_tbl[])(void *);

/* Mode 1: saves the pose, runs the action, returns to action 0 when flag 1 is set, animates and draws
   the shadow. */
void Actor28_r1_play(UpdateActor *actor) {
    saveActorPose(actor);
    *(s16 *)&((ACTOR28_R1_WORK *)actor)->random = rand();
    Actor28_r1_act_tbl[actor->step](actor);
    if (((ACTOR28_R1_WORK *)actor)->act_flags & 1) {
        actor->step = 0;
        *(s16 *)&((ACTOR28_R1_WORK *)actor)->step = 0;
        ((ACTOR28_R1_WORK *)actor)->act_flags &= 0xFFFE;
    }
    if (actor->prevAction != actor->action) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor28_r1_free alone has 144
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
void Actor28_r1_free(void) {
    ((void (*)())Actor_free)();
}

/* Action that only sets animation 0, once. */
void Actor28_r1_act0(BOSS_WORK *actor) {
    if (actor->phase == 0) {
        actor->phase++;
        actor->flags = 0;
    }
}

/* Plays animation 0x11 over and over, with a random pause of 16 to 47 frames in animation 0 between. */
void Actor28_r1_act1(ACTOR28_R1_WORK *actor) {
    u8 state = actor->step;

    switch (state) {
    case 0:
        actor->step = state + 1;
        actor->anim_no = 0x11;
        break;
    case 1:
        if (actor->anim_end < 0) {
            actor->anim_no = 0;
            actor->step++;
            actor->wait_timer = (actor->random & 0x1F) + 0x10;
        }
        break;
    case 2:
        if (--actor->wait_timer < 0) {
            actor->anim_no = 0x11;
            actor->step--;
        }
        break;
    }
}

extern u8 Actor28_r1_turn_target[];
/* Waits for the animation to end, then turns toward a fixed point from a table and stays there. */
void Actor28_r1_act_turn(ACTOR28_R1_WORK *work) {
    u8 step = work->step;
    s16 turn;

    switch (step) {
    case 0:
        if (work->anim_end >= 0) {
            break;
        }
        work->step = step + 1;
        work->anim_no = 0x10;
        work->turn_rate = 0x1E;
    case 1:
        turn = Vec_turn_step(&work->x, Actor28_r1_turn_target, work->heading, work->turn_rate);
        if (turn != 0) {
            work->heading = ((u16)work->heading + turn) & 0xFFF;
        } else {
            work->step++;
        }
        break;
    case 2:
        break;
    }
}

extern s16 Actor28_r1_walk_target[];
extern s16 Actor28_r1_walk_target_z;

/* After 16 frames, walks to a fixed point from a table with a sound on marked frames, and stops there. */
void Actor28_r1_act_walk(ACTOR28_R1_WORK *actor) {
    s32 dx;
    s32 dz;

    switch (actor->step) {
    case 0:
        actor->step++;
        actor->anim_no = 0x12;
        actor->wait_timer = 0x10;
        break;
    case 1:
        if (--actor->wait_timer < 0) {
            actor->anim_no = 1;
            actor->speed_x = 0x38;
            actor->turn_rate = 0x20;
            actor->step++;
        }
        break;
    case 2:
        if (actor->anim_mark != 0) {
            Sound_call(0x111, 0, 0);
        }
        actor->heading = ((u16)actor->heading + Vec_turn_step(&actor->x, Actor28_r1_walk_target, actor->heading, actor->turn_rate)) & 0xFFF;
        Obj_move_by_heading(actor, actor->speed_x, actor->speed_y, actor->speed_z);
        dx = actor->x - Actor28_r1_walk_target[0];
        dz = actor->z - Actor28_r1_walk_target_z;
        if (dx * dx + dz * dz < 0x800) {
            actor->anim_no = 0;
            actor->speed_x = 0;
            actor->step++;
        }
        break;
    }
}

#include "stage_trail_transform.h"

extern void (*Actor2A_mode_tbl[])(u8 *);

/* Frame routine of actor kind 0x2A: keeps last frame's positions and angles, runs the
 * routine of its mode, draws the shadow while bit 1 of the flags is set and queues the
 * actor for the test against solid objects. */
void Actor2A_main(OBJ_WORK *actor) {
    s32 unused[2];

    actor->color = 0x4210;
    *(TrailPos *)&actor->prev_pitch = *(TrailPos *)&actor->pitch;
    *(TrailFixed *)&actor->prev_x_fixed = *(TrailFixed *)&actor->x_fixed;
    *(TrailPos *)&actor->prev_x = *(TrailPos *)&actor->x;
    Actor2A_mode_tbl[actor->mode](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x100, 0);
    }
    Obj_solid_add((UpdateActor *)actor, 3, -1, 0);
}

extern s32 Scene05_actor2A;
extern u8 Actor2A_examine_box[];
extern u8 Actor2A_body_box[];
extern s32 D_80131894_[][2] asm("Actor2A_idle_frames_tbl");

/* Sets the actor up where it is, on the floor and heading 0x400, and starts idle
 * animation 0. 0xD is the idle animation's number and 0xE its frame count, which starts
 * full so that the first frame of play picks again. The actor keeps a pointer to itself
 * in a word of the program. */
void Actor2A_init(ACTOR2A_WORK *actor) {
    s16 floorY;

    actor->flags |= 2;
    Obj_model_set((s32)actor, 0);
    actor->body_box = Actor2A_body_box;
    actor->examine_box = Actor2A_examine_box;
    floorY = Obj_ground_height_get(actor);
    *(s32 *)&actor->scale_x = 0x02000200;
    actor->y = floorY;
    actor->heading = 0x400;
    *(s32 *)&actor->scale_z = 0x200;
    actor->speed_x = 0;
    actor->speed_y = 0;
    actor->speed_z = 0;
    actor->accel_x = 0;
    actor->accel_y = 0;
    actor->accel_z = 0;
    actor->pitch = 0;
    actor->roll = 0;
    actor->anim_index = 0;
    actor->x_fixed = actor->x << 16;
    actor->y_fixed = actor->y << 16;
    actor->z_fixed = actor->z << 16;
    actor->anim_count = *(s32 *)D_80131894_;
    Obj_anim_set(actor, ((s32 *)D_80131894_)[actor->anim_index * 2 - 1], 0);
    Scene05_actor2A = (s32)actor;
    actor->mode++;
}

extern u8 D_80131898[];
extern s32 D_80131898_w asm("D_80131898");
extern s32 Actor2A_idle_anim_2;
extern s32 Actor2A_idle_anim_tbl;
s32 rand(void);

#ifndef ANIM_TABLE_W8
#define ANIM_TABLE_W8
typedef struct { s32 frames; s32 next; } AnimEntry;
typedef struct { AnimEntry e[8]; } AnimList;
#endif

/* Idle mode. Plays idle animations 0 to 4 in turn (0xD number, 0xE frames): from 0 it
 * goes on by chance to 1, to mode 2 (the hop) with animation 4, or repeats 0 with
 * sound 0x16F; 1, 2 and 3 lead back to 0. When the player examines the actor it goes
 * to mode 4 if story flag 0x640 is set, else to mode 3 with the player hidden, and the
 * player loses control. */
void Actor2A_play(ACTOR2A_WORK *actor) {
    PLAYER_WORK *player = (u8 *)&Player_work;
    s32 (*idle)[2] = D_80131894_;

    if ((s8)((u8 *)actor)[0xE]++ == idle[actor->anim_index][0]) {
        switch (actor->anim_index) {
        case 0:
            if (!(rand() & 3)) {
                actor->anim_index = 1;
                Obj_anim_set(actor, D_80131898_w, 0);
            } else if (!(rand() & 3)) {
                actor->anim_index = 4;
                actor->mode = 2;
                Obj_anim_set(actor, ((AnimList *)((s32 *)idle - 1))->e[actor->anim_index].frames, 0);
            } else {
                Sound_call2(0x16F, (s16 *)(&actor->x));
            }
            break;
        case 1:
            actor->anim_index = 2;
            Obj_anim_set(actor, Actor2A_idle_anim_2, 0);
            break;
        case 2:
            if (!(rand() & 1)) {
                actor->anim_index = 3;
            }
            Obj_anim_set(actor, ((AnimList *)((s32 *)idle - 1))->e[actor->anim_index].frames, 0);
            break;
        case 3:
            actor->anim_index = 0;
            Obj_anim_set(actor, Actor2A_idle_anim_tbl, 0);
            Sound_call2(0x16F, (s16 *)(&actor->x));
            break;
        }
        actor->anim_count = 0;
    } else {
        if ((*(u32 *)&actor->jump_stage & 0xFFFF00) == 0x80200) {
            Sound_call2(0x171, (s16 *)(&actor->x));
        }
        Obj_anim_step((UpdateActor *)actor);
    }
    if (player->examine_obj == actor) {
        player->examine_obj = 0;
        actor->anim_index = 0;
        Obj_anim_set(actor, Actor2A_idle_anim_tbl, 0);
        if (Sce_flag_test(0x640) != 0) {
            actor->mode = 4;
            actor->start_step = 0;
        } else {
            actor->mode = 3;
            player->flags ^= 2;
        }
        actor->act = 0;
        player->control |= 0x20;
    }
}

#include "stage_w3_exit.h"
#include "stage_w3_exit_list.h"
extern W3ExitEntry Actor2A_idle_frames_tbl[];
/* One hop: from frame 3 the actor rises and falls, at frame 0xB it is put back on the
 * floor, and when the idle animation's frames are used up it returns to mode 1. */
void Actor2A_jump(ACTOR2A_WORK *actor) {
    s32 unused[2];
    W3ExitEntry *idle;

    Obj_anim_step((UpdateActor *)actor);
    actor->anim_count++;
    actor->y += actor->speed_y += (u16)actor->accel_y;
    if ((s8)actor->anim_count == 8) {
        Sound_call2(0x171, (s16 *)(&actor->x));
    }
    idle = Actor2A_idle_frames_tbl;
    if ((s8)actor->anim_count == Actor2A_idle_frames_tbl[actor->anim_index].value) {
        actor->anim_index = 0;
        actor->anim_count = 0;
        Obj_anim_set(actor, ((W3ExitList *)(idle - 1))->entries[actor->anim_index].other, 0);
        actor->mode--;
    }
    if ((s8)actor->anim_count == 3) {
        actor->speed_y = -0x24;
        actor->accel_y = 8;
    } else if ((s8)actor->anim_count == 0xB) {
        actor->speed_y = 0;
        actor->accel_y = 0;
        actor->y = Obj_ground_height_get(actor);
    }
}

extern u8 Camera_distance[], Camera_second_distance[], Actor2A_saved_camera_bias, Actor2A_saved_camera_weight;
extern s8 Scene_no;

/* Answer to being examined: moves the camera to the actor, shows message 0xB, then
 * gives the camera and the player back and returns to mode 1. Byte 9 counts the steps. */
void Actor2A_talk(ACTOR2A_WORK *actor) {
    PLAYER_WORK *player = (u8 *)&Player_work;
    ActorFixed pos;

    Obj_anim_step((UpdateActor *)actor);
    switch (actor->act) {
    case 0:
        *(u8 *)&Scene_no = 0xFF;
        *(u8 *)&Scene_work = 1;
        player->flags &= 0xFD;
        /* 0x180 is body_point_x. Read by offset: a struct member here changes the code. */
        pos.x = M2C_FIELD(actor, s16 *, 0x180);
        pos.y = actor->body_point_y - 0x20;
        pos.z = actor->body_point_z;
        Camera_shot_start(&pos, 0x100, 0x400, Camera_pitch + 0x40);
        actor->act++;
        break;
    case 1:
        if (Camera_in_move() == 0) {
            MojiTaskExec2(0, 0xB);
            actor->act++;
        }
        break;
    case 2:
        if (!(*(s32 *)Moji_flag & 0x08000000)) {
            actor->act++;
            Camera_shot_end();
        }
        break;
    case 3:
        if (Camera_in_move() == 0) {
            Camera_mix_weight = Actor2A_saved_camera_weight;
            Camera_mix_bias = Actor2A_saved_camera_bias;
            *(s32 *)Camera_second_distance = *(s32 *)Camera_distance;
            Player_status_flag &= 0xDF;
            player->flags |= 2;
            actor->mode = 1;
            actor->anim_count = D_80131894_[actor->anim_index][0];
            *(u8 *)&Scene_no = 0;
            *(u8 *)&Scene_work = 0;
        }
        break;
    }
}

void Sound_call(s32, s32, s32);
void Sound_fade_request(s32);
extern u8 Sound_fade_bits;
extern s16 Sound_cd_volume;
extern s8 Player_mode;
extern s8 Player_action;
extern s8 Player_place_anim;

/* Action 0 of mode 4: once the player can be taken over, puts them in scripted mode,
 * fades the music out and then starts sound 0xB of Sound_call. Byte 0xB counts the
 * steps. */
void Actor2A_act_start(ACTOR2A_WORK *actor) {
    u8 step;

    step = actor->start_step;
    switch (step) {                              /* irregular */
    case 0:
        if (Pl_control_take_try(&Player_work) != 0) {
            Player_mode = 3;
            Player_action = 0;
            Player_place_anim = 0;
            Sound_fade_request(0x10);
            Sound_cd_volume = 0x64;
            actor->start_step++;
            return;
        }
        return;
    case 1:
        if (Sound_fade_bits == 0) {
            Sound_call(0xB, 0, 0);
            actor->start_step = 0U;
            actor->act++;
        }
        break;
    }
}
/* Warning: struct PL_WORK2 is not defined (only forward-declared) */

extern s16 cameraX80118090 asm("Player_pos");
s32 rcos(s32);
s32 rsin(s32);
s32 Vec_distance2(void *, void *);
extern s16 Player_pos_y;
extern s16 Player_pos_z;
extern s32 Actor2A_push_speed_x;
extern s32 Actor2A_push_speed_z;

/* Action 1: points the camera between the actor and the player, sets the turn rate
 * toward the player and, if the player stands closer than 0x80, sets the speed that
 * pushes them away (0x348 says whether). */
void Actor2A_act_camera_start(ACTOR2A_WORK *actor) {
    s32 aim[4];
    s32 angle;
    s32 backHeading;
    u8 *pos;

    *(u8 *)&Scene_no = 0xFF;
    Scene_work = 1;
    /* 0x180 is body_point_x. Read by offset: a struct member here changes the code. */
    aim[0] = (M2C_FIELD(actor, s16 *, 0x180) + cameraX80118090) >> 1;
    aim[1] = ((actor->body_point_y + Player_pos_y) >> 1) - 0x60;
    aim[2] = (actor->body_point_z + Player_pos_z) >> 1;
    pos = &actor->x;
    angle = Vec_heading(&Player_pos, pos);
    do { backHeading = angle; } while (0);
    angle = Vec_heading(pos, &Player_pos);
    Camera_shot_start((ActorFixed *)aim, 0x180, backHeading - 0x500, Camera_pitch);
    actor->turn_rate = Vec_turn_step(pos, &Player_pos, actor->heading, 0x80);
    Obj_anim_set(actor, 0x14, 0);
    if ((u32)Vec_distance2(&Player_pos, pos) < 0x80) {
        actor->push_player = 1;
        Actor2A_push_speed_z = -(rcos(angle) * 168) >> 10;
        Actor2A_push_speed_x = -(rsin(angle) * 168) >> 10;
    } else {
        actor->push_player = 0;
    }
    actor->act++;
}

/* Action 2: turns the actor toward the player while the camera moves. A player closer
 * than 0x80 is slid away. Once the camera has arrived and the player is that far off,
 * the player and the actor are turned to face each other and the next action starts. */
void Actor2A_act_turn(ACTOR2A_WORK *actor) {
    PLAYER_WORK *player = (u8 *) &Player_work;
    s32 angle;

    if (Camera_in_move() == 0 && (u32) Vec_distance2(&player->x, &actor->x) >= 0x80) {
        actor->act++;
        *(u8 *) &Player_place_anim = 0x82;
        actor->act_count = 0;
        Obj_anim_set(actor, Actor2A_idle_anim_tbl, 0);
        angle = Vec_heading(&player->x, &actor->x);
        Player_place_heading = angle;
        actor->heading = angle - 0x800;
        return;
    }
    if (Camera_in_move() != 0) {
        if (actor->heading - Vec_heading(&actor->x, &player->x) < 0) {
            if (((Vec_heading(&actor->x, &player->x) - actor->heading) & 0xFFF) < 0x83) {
                goto set;
            }
        } else if (((actor->heading - Vec_heading(&actor->x, &player->x)) & 0xFFF) < 0x83) {
            goto set;
        }
        actor->heading += (u16)actor->turn_rate;
    } else {
    set:
        actor->heading = Vec_heading(&actor->x, &player->x);
    }
    if ((u32) Vec_distance2(&player->x, &actor->x) < 0x80) {
        ((struct { s32 v[4]; } *) (&player->saved_x_fixed))->v[0] += Actor2A_push_speed_x << 8;
        ((struct { s32 v[4]; } *) (&player->saved_x_fixed))->v[2] += Actor2A_push_speed_z << 8;
        Vec_fixed_to_short(&player->saved_x_fixed, &player->saved_x);
        player->script_anim = 0xD;
        player->saved_heading = Vec_heading(&player->x, &actor->x);
    }
}

/* Action 3: after 8 frames shows message 4 and clears the counters that action 4
 * uses. */
void Actor2A_act_message(ACTOR2A_WORK *actor) {
    u8 frames;

    frames = actor->act_count + 1;
    actor->act_count = frames;
    if ((s8) frames == 8) {
        MojiTaskExec2(0, 4);
        actor->jump_stage = 0;
        actor->anim_count = 0;
        actor->act_count = 0U;
        actor->act++;
    }
}

/* Action 4: waits 0xAA frames, then runs through four stages (0xC the stage, 0xE its
 * frames): a jump on the spot first, then changes of animation, with a new one for the
 * player too. Then goes to the next action. */
void Actor2A_act_jump(ACTOR2A_WORK *actor) {
    extern s32 Actor2A_idle_anim_tbl;
    if (actor->act_count++ >= 0xAA) {
        actor->anim_count++;
        switch (actor->jump_stage) {
        case 0:
            actor->speed_y += (u16)actor->accel_y;
            actor->y += (u16)actor->speed_y;
            if ((s8)actor->anim_count == 0x13) {
                actor->anim_index = 2;
                actor->jump_stage = 1;
                actor->anim_count = 0;
                Obj_anim_set(actor, (&Actor2A_idle_anim_tbl)[actor->anim_index * 2], 0);
            }
            if ((s8)actor->anim_count == 3) {
                actor->speed_y = -0x24;
                actor->accel_y = 8;
            } else if ((s8)actor->anim_count == 0xB) {
                actor->speed_y = 0;
                actor->accel_y = 0;
                actor->y = Obj_ground_height_get(actor);
            }
            break;
        case 1:
            if ((s8)actor->anim_count == 0xC) {
                *(u8 *)&Player_place_anim = 0x83;
                actor->anim_index = 2;
                actor->jump_stage = 2;
                actor->anim_count = 0;
                Obj_anim_set(actor, (&Actor2A_idle_anim_tbl)[actor->anim_index * 2], 0);
            }
            break;
        case 2:
            if ((s8)actor->anim_count == 0xC) {
                actor->anim_index = 3;
                actor->jump_stage = 3;
                actor->anim_count = 0;
                Obj_anim_set(actor, (&Actor2A_idle_anim_tbl)[actor->anim_index * 2], 0);
            }
            break;
        case 3:
            if ((s8)actor->anim_count == 6) {
                actor->anim_index = 0;
                actor->jump_stage = 4;
                actor->anim_count = 0;
                Obj_anim_set(actor, (&Actor2A_idle_anim_tbl)[actor->anim_index * 2], 0);
                actor->act++;
            }
            break;
        }
    }
}

/* Action 5: once the message is closed, sets story flag 0x641 and goes on. */
void Actor2A_act_message_wait(OBJ_WORK *actor) {
    if (!(*(s32 *)Moji_flag & 0x08000000)) {
        actor->act++;
        Sce_flag_on(0x641);
    }
}

/* Action 6: once the camera is still, gives the player control back, ends the scene
 * marking and returns the actor to mode 1. */
void Actor2A_act_end(ACTOR2A_WORK *actor) {
    if (Camera_in_move() == 0) {
        Player_status_flag &= 0xDF;
        actor->mode = 1;
        actor->anim_count = Actor2A_idle_frames_tbl[actor->anim_index].value;
        Scene_no = 0;
        Scene_work = 0;
    }
}

extern s32 (*Actor2A_act_tbl[])();

/* The longer event of examining the actor: steps the animation and runs the action
 * of byte 9. */
void Actor2A_event(UpdateActor *actor) {
    Obj_anim_step(actor);
    Actor2A_act_tbl[actor->step](actor);
}

/* Puts the actor at a fixed spot heading 0x800, shown, and plays its first idle
 * animation there. A cue of scene 5 sets this mode. */
void Actor2A_stand(OBJ_WORK *actor) {
    if (actor->act == 0) {
        actor->z_fixed = 0x105F0000;
        actor->x_fixed = 0x07900000;
        Vec_fixed_to_short(&actor->x_fixed, &actor->x);
        actor->heading = 0x800;
        actor->xF = 0;
        actor->flags |= 2;
        actor->act++;
        Obj_anim_set(actor, Actor2A_idle_anim_tbl, 0);
    } else {
        Obj_anim_step((UpdateActor *)actor);
    }
}

/* Turns the actor until its heading reaches 0 and then moves it steadily toward lower
 * z, which is forward. It never ends by itself. A cue of scene 5 sets this mode. */
void Actor2A_leave(ACTOR2A_WORK *actor) {
    switch (actor->act) {
    case 0:
        Obj_anim_set(actor, 0x14, 0);
        actor->turn_rate = -0x80;
        actor->act++;
        break;
    case 1:
        Obj_anim_step((UpdateActor *)actor);
        if ((s16)(actor->heading += (u16)actor->turn_rate) <= 0) {
            actor->heading = 0;
            actor->speed_z = -0x719;
            actor->act++;
        }
        break;
    case 2:
        Obj_anim_step((UpdateActor *)actor);
        actor->z_fixed += actor->speed_z << 8;
        Vec_fixed_to_short(&actor->x_fixed, &actor->x);
        break;
    }
}

void Sce_karma_add(s32);
void Obj_pose_unpack(u8 *);
void Vec_fixed_to_short(void *, void *);
void Vec_map_reflect(void *, s32);
extern s16 Player_heading;
extern u16 Actor2A_bounce_speed_tbl[];

/* The actor is sent flying the way the player faces, spinning; sets story flag 0x42,
 * adds entry 3 to the deeds meter and, after the music has faded, starts sound 0xB of
 * Sound_call. It bounces off the map with puffs, and on the third floor contact it
 * stops; then story flag 0x642 is set and the player gets control back. What sets this
 * mode was not found. */
void Actor2A_thrown(ACTOR2A_WORK *actor) {
    PLAYER_WORK *player = (u8 *)&Player_work;
    EFFECT83_WORK *puff;
    s32 contact;
    s32 vx;
    s32 vz;
    s32 vy;

    switch ((s8)actor->act_count) {
    case 0:
        Sce_flag_on(0x42);
        Obj_anim_set(actor, 0x16, 0);
        /* 0x48 is speed_z. Read by offset: a struct member here changes the code. */
        M2C_FIELD(actor, s16 *, 0x48) = -(rcos(Player_heading) << 10) >> 12;
        actor->speed_x = -(rsin(Player_heading) << 10) >> 12;
        *(u16 *)&actor->speed_y = Actor2A_bounce_speed_tbl[0];
        *(u16 *)&actor->accel_y = 0x80;
        actor->anim_count = 0;
        actor->act_count++;
        Player_status_flag |= 0x20;
        Sound_fade_request(0x10);
        Sce_karma_add(3);
        Sound_cd_volume = 0x64;
        break;
    case 1:
        if (Sound_fade_bits == 0) {
            Sound_call(0xB, 0, 0);
            actor->act_count++;
        }
        break;
    }
    if ((s8)actor->act_count != 0) {
        actor->pitch += 0x200;
        actor->heading += 0x100;
        Obj_anim_step_pose(actor);
        Obj_pose_unpack(actor);
        *(u16 *)0x1F800128 = (u16)actor->pitch;
        Obj_model_build_yaw(actor);
        actor->speed_y += (u16)actor->accel_y;
        actor->x_fixed += actor->speed_x << 12;
        actor->z_fixed += actor->speed_z << 12;
        actor->y_fixed += actor->speed_y << 12;
        Vec_fixed_to_short(&actor->x_fixed, &actor->x);
    }
    contact = Obj_map_collide(actor);
    if (contact != 0) {
        Sound_call2(0x129, (s16 *)(&actor->x));
        if (contact & 0x1000) {
            if ((s8)actor->anim_count >= 2) {
                actor->anim_count++;
                actor->speed_x = 0;
                actor->speed_y = 0;
                actor->speed_z = 0;
                actor->accel_x = 0;
                actor->accel_y = 0;
                actor->accel_z = 0;
                actor->pitch = 0;
                return;
            }
            actor->anim_count++;
            actor->speed_y = Actor2A_bounce_speed_tbl[(s8)actor->anim_count];
            vx = actor->speed_x;
            vz = actor->speed_z;
            actor->speed_x = (vx * 0x400) >> 12;
            actor->speed_z = (vz * 0x400) >> 12;
            puff = Effect_alloc();
            if (puff != 0) {
                puff->flags = 1;
                puff->kind = 0x83;
                puff->variant = 0;
                puff->pos_x = (u16)actor->x;
                puff->pos_y = (u16)actor->y;
                puff->pos_z = (u16)actor->z;
            }
        }
        Vec_map_reflect(&actor->speed_x, contact);
    }
    if ((s8)actor->anim_count >= 3 && (s8)actor->act_count >= 2) {
        Sce_flag_on(0x642);
        player->control &= 0xDF;
    }
}

/* Runs away. Places the actor at a fixed spot; after about 10 frames it moves forward
 * leaving puffs, and after 0x46 frames it curves until its heading passes 0x400. A cue
 * of scene 5 sets this mode as it shows message 0xE, when story flag 0x641 is off. */
void Actor2A_run_away(ACTOR2A_WORK *actor) {
    EFFECT83_WORK *puff;

    if ((s8)actor->act_count == 0x46) {
        actor->turn_rate = 0x40;
    }
    if (actor->heading > 0x400) {
        actor->turn_rate = 0;
    }
    if ((s8)actor->act_count == 0) {
        actor->x_fixed = 0x05430000;
        actor->y_fixed = 0xFFFF0000;
        actor->z_fixed = 0x11A00000;
        Vec_fixed_to_short(&actor->x_fixed, &actor->x);
        actor->heading = 0;
        actor->turn_rate = 0;
        actor->act_count++;
    } else if ((s8)actor->act_count >= 0xA) {
        actor->heading += (u16)actor->turn_rate;
        Obj_move_by_heading(actor, 0x500, 0, 0);
        puff = Effect_alloc();
        if (puff != 0) {
            puff->flags = 1;
            puff->kind = 0x83;
            puff->variant = 0;
            puff->pos_x = (u16)actor->x + (rand() & 0x1F) - 0xF;
            puff->pos_y = (u16)actor->y - (rand() & 0xF);
            puff->pos_z = (u16)actor->z + (rand() & 0x1F) - 0xF;
        }
    }
    Obj_anim_step((UpdateActor *)actor);
    actor->act_count++;
}

/* Plays animation 0x11 on the spot and nothing else. A cue of scene 5 sets this mode for
 * 30 frames, between modes 5 and 6. */
void Actor2A_stand_anim11(UpdateActor *actor) {
    if (actor->step == 0) {
        Obj_anim_set(actor, 0x11, 0);
        actor->step += 1;
        return;
    }
    Obj_anim_step(actor);
}

s32 SquareRoot0(s32);

/* 3D distance between two s16 points. */
s32 Vec_distance2(void *a, void *b) {
    s16 *first = a;
    s16 *second = b;

    return SquareRoot0((first[0] - second[0]) * (first[0] - second[0]) + (first[1] - second[1]) * (first[1] - second[1]) + (first[2] - second[2]) * (first[2] - second[2]));
}

extern void (*Actor32_mode_tbl[])();

typedef struct {
    u16 flags;
    s16 random;
    u8 pad4[0x10 - 4];
    u16 color;
    u8 pad12[0x18 - 0x12];
    s32 ground;
    s32 landed;
    s32 shadow;
} Work_80118DE0;

/* Frame routine of actor kind 0x32: keeps last frame's state, runs the routine of its
 * mode, sets the animation (tilting the model unless it is dying or in animation 1, the
 * hit), tests the map, notes whether it is on the floor and adds its hit sphere. The words from 0x328 on are its
 * own (flags, random number, timers). */
void Actor32_main(UpdateActor *actor) {
    Work_80118DE0 *work;
    s16 *pose;
    s32 sphereFlag;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->color = 0x4210;
    work = (Work_80118DE0 *)((u8 *)actor + 0x328);
    work->random = rand();
    Actor32_mode_tbl[actor->routine](actor, work);
    if ((work->flags & 0x200) || actor->action == 1) {
        if (actor->prevAction != actor->action) {
            Obj_anim_set(actor, actor->action, 0);
        } else {
            Obj_anim_step(actor);
        }
    } else {
        pose = (s16 *)0x1F800128;
        if (actor->prevAction != actor->action) {
            Obj_anim_set_pose((u8 *)actor, actor->action, 0);
        } else {
            Obj_anim_step_pose((u8 *)actor);
        }
        pose[0] = actor->rot.x;
        pose[2] = actor->rot.x != 0 ? 0 : actor->rot.z;
        Obj_model_build_yaw((u8 *)actor);
    }
    work->landed = 0;
    work->ground = Obj_map_collide(actor);
    if (!(work->ground & 0x1000) && actor->pos.y == (s16)Obj_ground_height_get((u8 *)actor)) {
        work->landed = 1;
    }
    sphereFlag = work->flags >> 2 & 0x80;
    Hit_sphere_add((u8 *)actor + 0x180, 0xC0, 0, 0x8000, actor->x1, &work->shadow,
                  work->color | 0x5880000, 0x800000, sphereFlag);
    work->shadow = 0;
}

extern u8 Actor32_place_tbl[];
extern u8 Actor32_body_box[];
/* Sets the actor up at one of the places of a table picked by byte 0xC (position and
 * heading), with its life from the parameter table, its flags at 0xA and a sight
 * probe. */
void Actor32_init(ACTOR32_WORK *actor, u8 *body) {
    u8 *place = Actor32_place_tbl + actor->place_no * 8;

    ((s16 *)body)[0 / 2] = 0xA;
    ((s16 *)body)[4 / 2] = 0;
    ((s16 *)body)[6 / 2] = 0;
    ((s16 *)body)[8 / 2] = 0;
    ((s16 *)body)[0xC / 2] = -1;
    ((s16 *)body)[0x10 / 2] = Actor_param_tbl[actor->kind][0xA];
    ((s32 *)body)[0x20 / 4] = 0;
    ((s32 *)body)[0x24 / 4] = 0;
    ((s32 *)body)[0x18 / 4] = 0;
    ((s32 *)body)[0x1C / 4] = 0;
    ((s16 *)body)[0x14 / 2] = 8;
    ((s16 *)body)[0x12 / 2] = 8;
    Sight_probe_init(body + 0x28, 0xB, 0);
    actor->flags |= 2;
    Obj_model_set((s32)actor, 0);
    ((s32 *)actor)[0x158 / 4] = 0x02000200;
    ((s32 *)actor)[0x15C / 4] = 0x200;
    ((s16 *)actor)[0x15E / 2] = 0x4210;
    ((s16 *)actor)[0x54 / 2] = 0;
    ((u16 *)actor)[0x56 / 2] = ((u16 *)place)[6 / 2];
    ((s16 *)actor)[0x58 / 2] = 0;
    ((u16 *)actor)[0x14 / 2] = ((u16 *)place)[0 / 2];
    ((u16 *)actor)[0x16 / 2] = ((u16 *)place)[2 / 2];
    ((u16 *)actor)[0x18 / 2] = ((u16 *)place)[4 / 2];
    ((s32 *)actor)[0x1C / 4] = ((s16 *)actor)[0x14 / 2] << 16;
    ((s32 *)actor)[0x20 / 4] = ((s16 *)actor)[0x16 / 2] << 16;
    ((s32 *)actor)[0x24 / 4] = ((s16 *)actor)[0x18 / 2] << 16;
    actor->prev_anim_no = 0xFF;
    ((s32 *)actor)[0x64 / 4] = 0;
    actor->anim_no = 0;
    ((s16 *)actor)[0xB2 / 2] = ((s16 *)actor)[0xB0 / 2] = ((s16 *)actor)[0x6E / 2] = Actor_param_tbl[actor->kind][8] * 16;
    ((u8 * *)actor)[0x78 / 4] = Actor32_body_box;
    actor->mode = 1;
    actor->act = 0;
    actor->step = 0;
}

void Actor32_damage_take(ACTOR32_WORK *actor, ACTOR32_FROM_328 *body);
void Actor32_flags_update(ACTOR32_WORK *actor, ACTOR32_FROM_328 *work);
void Actor32_attack_move(OBJ_WORK *actor, u16 *part);
void Actor32_turn_move(ACTOR32_WORK *work, ACTOR32_FROM_328 *params);
void Actor32_height_move(ACTOR32_WORK *actor, ACTOR32_FROM_328 *work);
extern s32 (*Actor32_act_tbl[])();

/* Play mode. Takes hits, updates the flags, moves (unless dying), picks the animation
 * at 0xAC (0 normal, 1 hit, 2 then 3 falling) and runs the action. An action sets flag 1
 * when done: the order is wait, then fly and turn alternating, with die taking over
 * once the dying flag 0x200 is set; after die the actor goes to mode 2. */
void Actor32_play(ACTOR32_WORK *actor, u8 *body) {
    if (*(u16 *)body & 2) {
        Actor32_damage_take(actor, body);
    }
    Actor32_flags_update(actor, body);
    if (!(*(u16 *)body & 0x200)) {
        Actor32_attack_move(actor, (u16 *)body);
        Actor32_turn_move(actor, body);
        Actor32_height_move(actor, body);
    }
    switch (actor->anim_no) {
    case 0:
        if (*(u16 *)body & 4) {
            actor->anim_no = 1;
        }
        if (*(u16 *)body & 0x400) {
            actor->anim_no = 2;
        }
        break;
    case 1:
        if (actor->anim_end == -1) {
            if (*(u16 *)body & 4) {
                actor->anim_no = 1;
                actor->prev_anim_no = 0xFF;
            } else {
                actor->anim_no = 0;
            }
        }
        if (*(u16 *)body & 0x400) {
            actor->anim_no = 2;
        }
        break;
    case 2:
        if (actor->anim_end == -1) {
            actor->anim_no = 3;
        }
        break;
    }
    Actor32_act_tbl[actor->act](actor, body);
    if (*(u16 *)body & 1) {
        switch (actor->act) {
        case 0:
            if (*(u16 *)body & 0x200) {
                actor->act = 3;
            } else {
                actor->act = 1;
            }
            break;
        case 1:
            if (*(u16 *)body & 0x200) {
                actor->act = 3;
            } else {
                actor->act = 2;
            }
            break;
        case 2:
            if (*(u16 *)body & 0x200) {
                actor->act = 3;
            } else {
                actor->act = 1;
            }
            break;
        case 3:
            actor->mode = 2;
            actor->act = 0;
            break;
        }
        *(s16 *)&actor->step = 0;
        *(u16 *)body &= 0xFFFE;
    }
}

/* Takes this frame's hit: an attack with bits 0x18000000 lowers the life at 0x6E,
 * flashes the actor and at 0 sets the dying flag; another attack only makes a sound.
 * Flag 4 says whether it was hit. */
void Actor32_damage_take(ACTOR32_WORK *actor, ACTOR32_FROM_328 *body) {
    s32 damage = body->hit_word & 0xFFFFFF;

    if (damage != 0) {
        if (body->hit_word & 0x18000000) {
            actor->life_before = (u16)actor->life;
            actor->life -= damage;
            if (actor->life <= 0) {
                body->work_flags = (body->work_flags & 0xFF1D) | 0x201;
            }
            Sound_call2(0xA0, (s16 *)(&actor->x));
            actor->color = 0x7FFF;
        } else {
            Sound_call2(0xA3, (s16 *)(&actor->x));
        }
        body->work_flags |= 4;
    } else {
        body->work_flags &= 0xFFFB;
    }
}

extern s32 Actor32_outside_check(s16, s16, s32);

/* Counts down the wait of flag 0x10 and, when it is not waiting, clears flag 8 once
 * the actor is beyond the room's limits for the quarter it faces. */
void Actor32_flags_update(ACTOR32_WORK *actor, ACTOR32_FROM_328 *body) {
    if (body->work_flags & 0x10) {
        if (body->wait_timer > 0) {
            body->wait_timer--;
            return;
        }
        body->work_flags &= 0xFFEF;
    }
    if (body->work_flags & 8) {
        if (Actor32_outside_check(actor->x, actor->z,
                          ((actor->heading + 0x200) & 0xFFF) / 0x400) != 0) {
            body->work_flags &= 0xFFF7;
        }
    }
}

/* Tells whether a ground point is outside an L-shaped room. Which limits are tested
 * depends on the part of the room the point is in and on the quarter turn (0 to 3) of
 * the heading given: the wall behind that heading is left out. */
s32 Actor32_outside_check(s16 x, s16 z, s32 quarter) {
    if (x < 0x200) {
        switch ((s16)quarter) {
        case 0:
            if (x < -0x848 || z < 0x1000) {
                return 1;
            }
            break;
        case 1:
            if (x < -0x848 || z < 0x1000 || z > 0x20B4) {
                return 1;
            }
            break;
        case 2:
            if (x < -0x848 || z > 0x20B4) {
                return 1;
            }
            break;
        case 3:
            if (z < 0x1000 || z > 0x20B4) {
                return 1;
            }
            break;
        }
    } else if (z > 0x1000) {
        switch ((s16)quarter) {
        case 0:
            if (x > 0x1A00) {
                return 1;
            }
            break;
        case 1:
            if (z > 0x20B4) {
                return 1;
            }
            break;
        case 2:
            if (x > 0x1A00 || z > 0x20B4) {
                return 1;
            }
            break;
        case 3:
            if (x > 0x1A00 || z > 0x20B4) {
                return 1;
            }
            break;
        }
    } else {
        switch ((s16)quarter) {
        case 0:
            if (x < 0x200 || x > 0x1A00 || z < -0x200) {
                return 1;
            }
            break;
        case 1:
            if (z < -0x200) {
                return 1;
            }
            break;
        case 2:
            if (x < 0x200 || x > 0x1A00) {
                return 1;
            }
            break;
        case 3:
            if (x > 0x1A00 || z < -0x200) {
                return 1;
            }
            break;
        }
    }
    return 0;
}

void Actor32_shot_pair_spawn(u8 *, u16 *);

/* Attack movement, on while flag 0x80 is set (the sight probe found the player): tips
 * the model forward to 0x200, then spawns a pair of shots every fourth frame. The hit
 * animation clears the flag. Without it the model tips back. Also plays sound 0x150 once when the player comes close. */
void Actor32_attack_move(OBJ_WORK *actor, u16 *body) {

    if (actor->anim_no == 1) {
        body[0] &= 0xFF7F;
    }
    if (body[0] & 0x80) {
        if (body[0] & 0x100) {
            if (!(body[4] & 3)) {
                Actor32_shot_pair_spawn(actor, body);
            }
            body[4]++;
        } else {
            if (actor->pitch >= 0x200) {
                actor->pitch = 0x200;
                body[0] |= 0x100;
            } else {
                actor->pitch += 0x20;
            }
        }
    } else {
        body[4] = 0;
        body[0] &= 0xFEFF;
        if (actor->pitch > 0) {
            actor->pitch -= 0x20;
        }
    }
    if (actor->player_dist <= 0x8FFFF) {
        if (!(body[0] & 0x800)) {
            body[0] |= 0x800;
            Sound_call2(0x150, (s16 *)(&actor->x));
        }
    }
    if (actor->player_dist > 0x240000) {
        body[0] &= 0xF7FF;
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

extern u16 Actor32_roll_tbl[];

/* Turning and roll. Flag 0x40 turns one way and flag 0x20 the other, rolling into the
 * turn. With neither it levels out and then rocks by a table of 36 roll angles, starting
 * at one of the first four. */
void Actor32_turn_move(ACTOR32_WORK *actor, ACTOR32_FROM_328 *body) {
    if (body->work_flags & 0x40) {
        actor->heading = ((u16)actor->heading + 0x20) & 0xFFF;
        if (actor->roll >= -0x7F) {
            actor->roll -= 8;
        }
        body->rock_step = -1;
    } else if (body->work_flags & 0x20) {
        actor->heading = ((u16)actor->heading - 0x20) & 0xFFF;
        if (actor->roll < 0x80) {
            actor->roll += 8;
        }
        body->rock_step = -1;
    } else if (body->rock_step == -1) {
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
        body->rock_step = (body->random >> 4) & 3;
    } else {
        actor->roll = Actor32_roll_tbl[body->rock_step % 36];
        body->rock_step = ((u16)body->rock_step + 1) & 0x7FFF;
    }
}

extern s32 Map_ground_height_box_get(void *, s32, s32, s32);

/* Moves the height toward -0x4C0, or -0x340 where the floor at a point ahead is at
 * -0x27F or lower down, with a speed that builds up to 0x18. */
void Actor32_height_move(ACTOR32_WORK *actor, ACTOR32_FROM_328 *body) {
    s32 ahead[4];
    s16 spot[4];
    s16 target;
    s32 floorY;

    if (body->work_flags & 0x60) {
        Vec_offset_by_heading(ahead, actor->heading + 0x80, 0x300, 0, 0);
    } else {
        Vec_offset_by_heading(ahead, actor->heading, 0x1800, 0, 0);
    }
    ahead[0] += actor->x_fixed;
    ahead[2] += actor->z_fixed;
    Vec_fixed_to_short(ahead, spot);
    floorY = Map_ground_height_box_get(spot, (s32) Actor32_body_box, 0, 0xFFFF);
    target = -0x4C0;
    if (floorY >= -0x27F) {
        target = -0x340;
    }
    if (actor->y > target) {
        if (body->rise_speed < 0x18) {
            body->rise_speed += 8;
        }
        body->sink_speed = 8;
        actor->y -= (u16)body->rise_speed;
        if (actor->y < target) {
            actor->y = target;
        }
    } else if (actor->y < target) {
        if (body->sink_speed < 0x18) {
            body->sink_speed += 8;
        }
        body->rise_speed = 8;
        actor->y += (u16)body->sink_speed;
        if (target < actor->y) {
            actor->y = target;
        }
    } else {
        body->sink_speed = 8;
        body->rise_speed = 8;
    }
    actor->y_fixed = actor->y << 16;
}

extern u8 Player_pos_fixed[];
s32 Vec_heading_fixed(void *, void *);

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

/* Action 0: bobs around height -0x400 until story flag 0x610 is set, then is done. */
void Actor32_act_wait(ACTOR32_WORK *actor, ACTOR32_FROM_328 *body) {
    extern s16 Sin64_tbl[];
    s32 sine;

    if (Sce_flag_test(0x610) == 0) {
        sine = Sin64_tbl[(u16)body->timer & 0x3F];
        actor->y = ((sine * 3) >> 9) - 0x400;
        body->timer += 1;
    } else {
        actor->y = -0x400;
        body->timer = 0;
        body->work_flags |= 1;
    }
    actor->y_fixed = actor->y << 16;
}

/* Action 1: flies forward. While flag 8 holds it looks for the player, sets the attack
 * flag 0x80 when it sees them, and after its time picks the turn toward the player. The
 * time does not run while it attacks. Without flag 8 it picks a turn at random. */
void Actor32_act_fly(ACTOR32_WORK *actor, ACTOR32_FROM_328 *body) {
    PLAYER_WORK *player = (u8 *)&Player_work;
    s32 seen;

    if (actor->step == 0) {
        body->timer = (s16)body->random % 40 + 0x5A;
        actor->step++;
    }
    if (body->work_flags & 8) {
        seen = Sight_probe_check((s32)(&body->sight_probe[0]), (s32)actor);
        Obj_move_by_heading(actor, 0x200, 0, 0);
        if (!(body->work_flags & 0x10)) {
            if (seen != 0) {
                body->work_flags |= 0x80;
            } else if (body->timer < 0) {
                body->work_flags &= 0xFF7F;
                if (Vec_turn_step(&actor->x, &player->x, actor->heading, 0x800) > 0) {
                    body->work_flags |= 0x41;
                } else {
                    body->work_flags |= 0x21;
                }
            }
        }
        if (!(body->work_flags & 0x80)) {
            --body->timer;
        }
    } else {
        Sight_probe_reset(&body->sight_probe[0]);
        Obj_move_by_heading(actor, 0xC0, 0, 0);
        body->work_flags &= 0xFF7F;
        if (body->random & 1) {
            body->work_flags |= 0x41;
        } else {
            body->work_flags |= 0x21;
        }
    }
}

void Sight_probe_reset(void *);
s32 Actor32_facing_check(void *);

/* Action 2: moves slowly forward while the turn goes on. It ends when the actor faces
 * the player or its time is up; without flag 8 only on time, and then sets flags 8 and
 * 0x10 with a wait of 0x20 frames. */
void Actor32_act_turn(ACTOR32_WORK *actor, ACTOR32_FROM_328 *body) {
    u16 flags;

    if (actor->step == 0) {
        body->timer = (s16) ((body->random & 0x1F) + 0x40);
        actor->step++;
    }
    Obj_move_by_heading(actor, 0xC0, 0, 0);
    if (body->work_flags & 8) {
        Sight_probe_check((s32) (&body->sight_probe[0]), (s32) actor);
        if ((Actor32_facing_check(actor) != 0) || (body->timer == 0)) {
            flags = (body->work_flags & 0xFF9F) | 1;
            goto block_8;
        }
    } else {
        Sight_probe_reset(&body->sight_probe[0]);
        if (body->timer == 0) {
            body->wait_timer = 0x20;
            flags = (body->work_flags & 0xFF9F) | 0x19;
block_8:
            body->work_flags = flags;
        }
    }
    body->timer = (s16) ((u16) body->timer - 1);
}

RODATA_FILE(09);
typedef struct {
    s16 x, y, z, w;
} Vec_8011A194;
typedef struct {
    s32 x, y, z, w;
} Fixed_8011A194;
typedef struct {
    /* 0x00 */ u8 flags;
    /* 0x01 */ u8 pad1;
    /* 0x02 */ u8 type;
    /* 0x03 */ u8 sub;
    /* 0x04 */ u8 mode;
    /* 0x05 */ u8 pad5[3];
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ Vec_8011A194 pos;
    /* 0x1C */ Fixed_8011A194 fixed;
    /* 0x2C */ u8 pad2C[0x28];
    /* 0x54 */ Vec_8011A194 angle;
} Actor_8011A194;
typedef struct {
    /* 0x00 */ u16 flags;
    /* 0x02 */ u8 phase;
    /* 0x03 */ u8 pad3;
    /* 0x04 */ s16 timer;
    /* 0x06 */ u8 pad6[4];
    /* 0x0A */ s16 age;
    /* 0x0C */ u8 padC[0xA];
    /* 0x16 */ s16 fallSpeed;
    /* 0x18 */ s32 hitFlags;
    /* 0x1C */ s32 hitKind;
} State_8011A194;
typedef struct {
    /* 0x00 */ u8 kind;
    /* 0x01 */ u8 pad1;
    /* 0x02 */ u8 type;
    /* 0x03 */ u8 sub;
    /* 0x04 */ u8 pad4[5];
    /* 0x09 */ u8 phase;
    /* 0x0A */ u8 padA[2];
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
    /* 0x0F */ u8 unkF;
    /* 0x10 */ u8 pad10[0xC];
    /* 0x1C */ s16 smokeX;
    /* 0x1E */ s16 smokeY;
    /* 0x20 */ s16 smokeZ;
    /* 0x22 */ u8 pad22[0x16];
    /* 0x38 */ Vec_8011A194 pos;
} Effect_8011A194;

#define SUBSTEP (((u8 *)actor)[0xA])
#define MOVE(speed) Obj_move_by_heading(actor, speed, 0, 0)
#define QUARTER (((actor->angle.y + 0x200) & 0xFFF) / 0x400)

/* Action 3, dying: after a blast, trailing an effect, it circles until the way ahead is inside the
 * room, flies until the floor ahead is low, then falls. If either flight lasts 0x78 frames
 * it breaks up in the air. It breaks up: it is hidden, an actor of kind 0 (routine 1) is put
 * near it, pickups drop and small blasts go off. Sets flag 1 at the end. */
void Actor32_act_die(Actor_8011A194 *actor, State_8011A194 *state) {
    Effect_8011A194 *effect;
    Actor_8011A194 *wreck;
    Fixed_8011A194 ahead;
    Vec_8011A194 spot;

    switch (SUBSTEP) {
    case 0:
        effect = (Effect_8011A194 *)Effect_alloc();
        if (effect != NULL) {
            effect->kind = 5;
            effect->type = 0x80;
            effect->sub = 0x41;
            effect->pos = actor->pos;
        }
        Sound_call2(0xA1, (s16 *)&actor->pos);
        state->timer = 0x78;
        state->fallSpeed = 8;
        state->age = 0;
        state->flags |= 4;
        Vec_offset_by_heading(&ahead, actor->angle.y, 0x3C00, 0, 0);
        ahead.x += actor->fixed.x;
        ahead.z += actor->fixed.z;
        Vec_fixed_to_short(&ahead, &spot);
        SUBSTEP = Actor32_outside_check(spot.x, spot.z, QUARTER) ? 1 : 2;
        break;
    case 1:
        actor->angle.y = (actor->angle.y + 0x20) & 0xFFF;
        MOVE(0xC0);
        Vec_offset_by_heading(&ahead, actor->angle.y, 0x3C00, 0, 0);
        ahead.x += actor->fixed.x;
        ahead.z += actor->fixed.z;
        Vec_fixed_to_short(&ahead, &spot);
        if (Actor32_outside_check(spot.x, spot.z, QUARTER) == 0) {
            state->timer = 0x78;
            state->flags |= 8;
            SUBSTEP++;
        } else if (state->timer <= 0) {
            state->timer = 0;
            SUBSTEP = 4;
        } else {
            state->timer--;
        }
        break;
    case 2:
        MOVE(0x100);
        Vec_offset_by_heading(&ahead, actor->angle.y, 0x3C00, 0, 0);
        ahead.x += actor->fixed.x;
        ahead.z += actor->fixed.z;
        Vec_fixed_to_short(&ahead, &spot);
        if (Actor32_outside_check(spot.x, spot.z, QUARTER) == 0) {
            if (Map_ground_height_box_get(&spot, (s32)Actor32_body_box, 0, 0xFFFF) >= -0x27F) {
                state->age = 0;
                state->flags |= 0x400;
                SUBSTEP++;
                break;
            }
        } else {
            actor->angle.y = (actor->angle.y + 0x20) & 0xFFF;
            MOVE(0xC0);
        }
        if (state->timer <= 0) {
            state->timer = 0;
            SUBSTEP = 4;
        } else {
            state->timer--;
        }
        break;
    case 3:
        if (state->age == 0xA) {
            state->fallSpeed = 8;
        }
        if (state->age == 0x1E) {
            state->fallSpeed = 0xC;
        } else if (state->age == 0x32) {
            state->fallSpeed = 0x10;
        }
        if (state->age < 0x3C) {
            MOVE(0x100);
        }
        actor->pos.y += state->fallSpeed;
        actor->fixed.y = actor->pos.y << 16;
        if (actor->pos.y >= -0xBF || (state->hitFlags & 0x1000) || state->hitKind == 1) {
            state->timer = 0;
            SUBSTEP++;
        }
        break;
    case 4:
        actor->pos.y += state->fallSpeed;
        actor->fixed.y = actor->pos.y << 16;
        if (state->timer == 4) {
            actor->flags &= ~2;
            wreck = (Actor_8011A194 *)Actor_alloc();
            if (wreck != NULL) {
                wreck->flags = 1;
                wreck->type = 0;
                wreck->mode = 1;
                wreck->sub = 1;
                wreck->unk8 = 0;
                wreck->unkC = 0;
                wreck->pos = actor->pos;
                wreck->fixed.y -= 0xC8;
                wreck->fixed.x = wreck->pos.x << 16;
                wreck->fixed.y = wreck->pos.y << 16;
                wreck->fixed.z = wreck->pos.z << 16;
                wreck->angle = actor->angle;
                Obj_move_by_heading(wreck, -0x300, -0x400, 0);
            }
            Obj_drops_spawn(actor, &actor->pos);
        }
        if ((state->timer & 3) == 0) {
            effect = (Effect_8011A194 *)Effect_alloc();
            if (effect != NULL) {
                effect->kind = 5;
                effect->type = 0x80;
                effect->sub = 0x42;
                effect->pos.x = actor->pos.x + (rand() & 0x3F);
                effect->pos.y = actor->pos.y + (rand() & 0x3F);
                effect->pos.z = actor->pos.z + (rand() & 0x3F);
            }
            Sound_call2(0xA1, (s16 *)&effect->pos);
        }
        if (state->timer == 9) {
            SUBSTEP++;
        } else {
            state->timer++;
        }
        break;
    case 5:
        state->flags |= 1;
        break;
    }
    if (SUBSTEP < 4) {
        effect = (Effect_8011A194 *)Effect_alloc();
        if (effect != NULL) {
            effect->kind = 1;
            effect->type = 0xB;
            effect->sub = 3;
            effect->unkE = 0x14;
            effect->unkC = 0;
            effect->unkD = 0;
            effect->unkF = 8;
            effect->smokeX = actor->pos.x;
            effect->smokeY = actor->pos.y;
            effect->smokeZ = actor->pos.z;
            effect->phase = state->phase & 0xF;
        }
    }
    state->age++;
}
#undef SUBSTEP
#undef MOVE
#undef QUARTER

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor32_free alone has 144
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
void Actor32_free(void) {
    ((void (*)())Actor_free)();
}

extern s32 (*Actor05_r1_mode_tbl[])();

/* Entry: draws the shadow, runs the mode routine and queues the actor for the test against solid objects (entry
   kind 3 when byte 9 is not 0, else 1). */
void Actor05_r1_main(UpdateActor *actor) {
    actor->color = 0x4210;
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
    Actor05_r1_mode_tbl[actor->routine](actor);
    if (actor->step != 0) {
        Obj_solid_add(actor, 3, -1, 0);
    } else {
        Obj_solid_add(actor, 1, -1, 0);
    }
}

/* Mode 0: loads the model, clears the speeds, copies the present pose to the last pose, starts the
   animation numbered at byte 0xE and goes to mode 1. */
void Actor05_r1_init(UpdateActor *actor) {
    actor->flags |= 2;
    Obj_model_set((s32)actor, 0);
    *(s32 *)&((ACTOR05_R1_WORK *)actor)->scale_x = 0x02000200;
    *(s32 *)&((ACTOR05_R1_WORK *)actor)->scale_z = 0x200;
    actor->rot.x = 0;
    actor->rot.z = 0;
    *(s32 *)&((ACTOR05_R1_WORK *)actor)->body_box = 0;
    *(s32 *)&((ACTOR05_R1_WORK *)actor)->examine_box = 0;
    actor->forward = 0;
    actor->rise = 0;
    actor->fixed.x = actor->pos.x << 16;
    actor->fixed.y = actor->pos.y << 16;
    actor->fixed.z = actor->pos.z << 16;
    actor->prevPos.y = actor->pos.y;
    actor->prevPos.z = actor->pos.z;
    actor->prevRot.x = actor->rot.x;
    actor->prevRot.y = actor->rot.y;
    actor->prevRot.z = actor->rot.z;
    actor->prevFixed.x = actor->fixed.x;
    actor->prevFixed.y = actor->fixed.y;
    actor->prevFixed.z = actor->fixed.z;
    actor->prevPos.x = actor->pos.x;
    actor->color = 0x4210;
    ((ACTOR05_R1_WORK *)actor)->speed_z = 0;
    ((ACTOR05_R1_WORK *)actor)->accel_x = 0;
    ((ACTOR05_R1_WORK *)actor)->accel_y = 0;
    ((ACTOR05_R1_WORK *)actor)->accel_z = 0;
    actor->step = 0;
    Obj_anim_set(actor, ((ACTOR05_R1_WORK *)actor)->requested_anim, 0);
    actor->options = 0;
    actor->routine++;
}

/* Mode 2: moves forward at the actor's speed and animates, or starts the animation in byte 0xE when
   byte 0xD asks for it. */
void Actor05_r1_play(ACTOR05_R1_WORK *actor) {
    Obj_move_by_heading(actor, actor->speed_x, 0, 0);
    if (actor->anim_request == 0) {
        Obj_anim_step(actor);
        return;
    }
    Obj_anim_set(actor, actor->requested_anim, 0);
    actor->anim_request = 0;
}

#include "stage_big_walker_8011a9ec.h"

/* Runs big actor 0x00 for one frame: saves the last place, runs its mode, steps or holds its animation,
   adds its hit spheres, notes which of 16 boxes the player is in and which of 4 boxes it is in itself,
   and queues shadows under its body and under parts 3, 6, 9 and 12. */
void Big_actor00_main(void *arg) {
    extern void (*Big_actor00_mode_tbl[])();
    extern WalkerZone_8011A9EC Big_actor00_box_tbl[];
    extern void Shadow_queue_pos(void *, s32, s32, s32);
    extern s32 Big_actor00_hit_add(BIG_ACTOR00_WORK *actor);
    WalkerActor_8011A9EC *actor = arg;
    WalkerActor_8011A9EC *player = (WalkerActor_8011A9EC *)&Player_work;
    WalkerWork_8011A9EC *work = &actor->work;
    WalkerPos_8011A9EC pos;
    s16 i;

    actor->oldAnim = actor->anim;
    actor->oldPos = actor->pos;
    actor->oldFixed = actor->fixed;
    actor->oldRot = actor->rot;
    for (i = 0; i < 14; i++) {
        actor->parts[i].color = 0x4210;
    }
    work->random = rand();
    work->distance = SquareRoot0(actor->distance);
    Big_actor00_mode_tbl[actor->mode](actor);
    if (actor->oldAnim != actor->anim) {
        Obj_anim_set(actor, actor->anim, 0);
    } else if (work->flags & 0x10) {
        Obj_anim_step((UpdateActor *)actor);
    } else {
        Obj_anim_set(actor, actor->anim, actor->blend);
    }
    if (work->flags & 8) {
        Big_actor00_hit_add((u8 *)actor);
    }
    for (i = 0; i < 16; i++) {
        if ((player->pos.x >> 9) >= Big_actor00_box_tbl[i].left && (player->pos.x >> 9) < Big_actor00_box_tbl[i].right
            && (player->pos.z >> 9) >= Big_actor00_box_tbl[i].top && (player->pos.z >> 9) < Big_actor00_box_tbl[i].bottom) {
            break;
        }
    }
    work->playerZone = i;
    for (i = 0; i < 4; i++) {
        if ((actor->pos.x >> 9) >= Big_actor00_box_tbl[i].left && (actor->pos.x >> 9) < Big_actor00_box_tbl[i].right
            && (actor->pos.z >> 9) >= Big_actor00_box_tbl[i].top && (actor->pos.z >> 9) < Big_actor00_box_tbl[i].bottom) {
            break;
        }
    }
    if (i == 4) {
        i = 3;
    }
    work->zone = i;
    if (work->flags & 0x100) {
        pos = actor->parts[0];
        pos.y += 0x1E0;
        Shadow_queue_pos(&pos, 0x12C, 0x200, 0);
    }
    if (work->flags & 0x80) {
        for (i = 3; i < 13; i += 3) {
            pos = actor->parts[i];
            pos.y += 0xA0;
            Shadow_queue_pos(&pos, 0xC8, 0x155, actor->rot.y);
        }
    }
}

void Obj_model_set_extra(s32, s32);
extern s32 *Big_actor_param_tbl;
extern u8 Big_actor00_body_box[];
typedef struct { s32 a, b, c, d; } W4Slot;
typedef struct { s32 head[4]; W4Slot slot[9]; } W4Slots;
typedef struct { s16 colour, rest[3]; } W4Tint;
typedef struct { u8 head[0x186]; W4Tint tint[14]; } W4Tinted;
/* Sets up the actor: model (variant 1 from the second model list), body box, sight probe, life from its
   parameter row. Variant 0 starts in play (mode 1); variants 1 and 2 start in mode 3, which other code
   drives. */
void Big_actor00_init(BIG_ACTOR00_WORK *work) {
    BIG_ACTOR00_STATE *state = &work->state.work_flags;
    s16 i;
    s16 size;

    work->flags |= 2;
    work->pitch = 0;
    if (work->variant == 0) {
        work->heading = (work->xC << 9) & 0xE00;
    }
    work->roll = 0;
    *(s32 *)&work->turn_a = 0;
    work->xC &= 0xF0;
    if (work->variant == 1) {
        Obj_model_set_extra((s32)work, 0);
    } else {
        Obj_model_set((s32)work, 0);
    }
    *(s32 *)&work->scale_x = 0x04000400;
    *(s32 *)&work->scale_z = 0x400;
    state->work_flags = 0x19E;
    *(s32 *)&state->timer = 0;
    *(s32 *)&state->unk_448 = 0; /* damage_pile too */
    for (i = 0; i < 9; i++) {
        ((W4Slots *)state)->slot[i].a = 0;
        ((W4Slots *)state)->slot[i].b = 0;
    }
    Sight_probe_init(&state->sight_probe, 0xA, -0x1F4);
    size = ((u8 *)Big_actor_param_tbl[work->kind])[8] << 6;
    work->body_box = Big_actor00_body_box;
    work->life = size;
    work->life_max = size;
    work->life_before = size;
    switch (work->variant) {
    case 0:
        work->mode = 1;
        work->act = 0;
        *(s16 *)&work->step = 0;
        break;
    case 2:
        work->mode = 3;
        work->act = 0;
        *(s16 *)&work->step = 0;
        break;
    case 1:
        work->mode = 3;
        work->act = 0;
        *(s16 *)&work->step = 0;
        break;
    }
    Obj_anim_set(work, 0, 0);
    for (i = 0; i < 0xE; i++) {
        ((W4Tinted *)work)->tint[i].colour = 0x4210;
    }
    work->color = 0;
    state->spot_now = 1;
    state->spot_next = 1;
    state->unk_52B = 0;
    state->unk_52A = 0;
    state->timer = 0xF;
}

extern void (*Big_actor00_act_tbl[])(u8 *);
void Hud_alert_mark_once();
void Big_actor00_act_pick(void *arg);
s32 Big_actor00_damage_take();

/* One frame of play: takes hits (work flag 2), runs the action and, when the action reports done
   (flag 1), picks the next one. Counts down the damage pile, queues the actor and clears its nine hit
   words. Within 0x1800 of the player it also calls Hud_alert_mark_once, as a sight probe does on seeing the
   player. */
void Big_actor00_play(BIG_ACTOR00_WORK *actor) {
    u8 *slot;
    s32 i;
    s16 timer;

    if ((u32)actor->state.player_dist_root < 0x1801) {
        Hud_alert_mark_once();
    }
    if (actor->state.work_flags & 2) {
        Big_actor00_damage_take(actor);
    }
    Big_actor00_act_tbl[actor->act](actor);
    if (actor->state.work_flags & 1) {
        Big_actor00_act_pick(actor);
        *(u16 *)&actor->step = 0;
        actor->state.work_flags &= 0xFFFE;
    }
    timer = actor->state.damage_pile;
    if (timer != 0) {
        actor->state.damage_pile = timer - 1;
    }
    Obj_solid_add((UpdateActor *)actor, 1, 0, 0x01000008);
    for (i = 8, slot = (u8 *)actor + 0x4C0; i >= 0; i--, slot -= 0x10) {
        ((HIT_SLOT *)slot)->hit_word = 0;
    }
}

void Big_actor_free();

/* Mode 2: gives the slot back with Big_actor_free. That is right for a big actor only: for a record of the
   smaller actor pool it clears the in-use byte but marks no slot, so the slot stays taken until the whole pool
   is freed or cleared. */
void Big_actor00_free(void) {
    Big_actor_free();
}

typedef struct {
    u8 pad00[9];
    u8 step;
    u8 tinted;
    u8 pad0B[9];
    s16 x, y, z, pad1A;
    s32 fixedX, fixedY, fixedZ;
    u8 pad28[0x1C];
    s16 speedX, speedY, speedZ;
    u8 pad4A[0xC];
    s16 heading;
    u8 pad58[0x4C];
    u8 frame;
    u8 padA5[7];
    u8 anim;
    u8 animDone;
    u8 padAE[0xD8];
    struct { u16 color; u8 pad[6]; } parts[14];
    u8 pad1F6[0x24A];
    u16 flags;
    u16 pad442;
    s16 timer;
} Actor_8011B0B4;

/* Scripted moves: byte 9 is used as the step and the cues of scene 6 write it. Steps: 1 crouch, 2 turn
   slowly and shake off puffs, then leap; 3 the flight, which goes on until other code changes the step;
   4 leap from a fixed place; 5 fall from high above another; 6 land; 7 shadows off. Byte 0xA, set by
   step 5, darkens the parts during the flight. */
void Big_actor00_scripted(void *arg) {
    void Big_actor00_puff_spawn();
    Actor_8011B0B4 *actor = arg;
    struct { u16 flags; u16 pad; s16 timer; } *work = (void *)&actor->flags;
    s16 i;

    switch (actor->step) {
    case 0:
        break;
    case 1:
        actor->anim = 0x10;
        if (actor->frame == 4) {
            work->timer = 0x78;
            work->flags &= 0xFFEF;
            actor->step++;
        }
        break;
    case 2:
        if (work->timer & 1) {
            ((void (*)(void *))Big_actor00_puff_spawn)(actor);
        }
        work->timer--;
        if (work->timer == 2) {
            work->flags |= 0x10;
        }
        if (work->timer == 0) {
            actor->speedY = -0x1000;
            actor->step++;
        }
        actor->heading = (actor->heading + 6) & 0xFFF;
        break;
    case 3:
        actor->anim = 0x11;
        actor->speedY += 0x80;
        Obj_move_by_heading(actor, 0, actor->speedY, 0);
        actor->fixedY = actor->y << 16;
        if (actor->tinted != 0) {
            for (i = 0; i < 14; i++) {
                actor->parts[i].color = 0x2108;
            }
        }
        break;
    case 4:
        work->flags = (work->flags & 0xFE7F) | 0x10;
        actor->x = 0x800;
        actor->y = -1;
        actor->z = 0x2A00;
        actor->speedY = -0x1400;
        actor->animDone = 0;
        actor->heading = 0;
        actor->step = 3;
        actor->fixedX = actor->x << 16;
        actor->fixedY = actor->y << 16;
        actor->fixedZ = actor->z << 16;
        break;
    case 5:
        work->flags |= 0x180;
        actor->x = 0x400;
        actor->y = -0x2800;
        actor->z = 0x2100;
        actor->step = 3;
        actor->animDone = 0;
        actor->speedY = 0;
        actor->tinted = 1;
        actor->fixedX = actor->x << 16;
        actor->fixedY = actor->y << 16;
        actor->fixedZ = actor->z << 16;
        for (i = 0; i < 14; i++) {
            actor->parts[i].color = 0x2108;
        }
        break;
    case 6:
        actor->speedY += 0x80;
        Obj_move_by_heading(actor, 0, actor->speedY, 0);
        if (actor->y >= 0) {
            actor->y = -1;
            actor->speedX = actor->speedY = actor->speedZ = 0;
            actor->anim = 0x13;
            actor->step = 0;
            ((void (*)(void *))Big_actor00_puff_spawn)(actor);
        }
        actor->fixedY = actor->y << 16;
        break;
    case 7:
        work->flags &= 0xFE7F;
        actor->step = 0;
        break;
    }
}

/* Action 0, the first one after init: counts the timer down, then goes to action 1. */
void Big_actor00_act_start(BIG_ACTOR00_WORK *actor) {
    s16 timer;

    timer = actor->state.timer;
    if (timer != 0) {
        actor->state.timer = (s16) (timer - 1);
        return;
    }
    actor->act = 1;
}

s32 Big_actor00_spot_pick(BIG_ACTOR00_WORK *);
void Big_actor00_attack_pick(BIG_ACTOR00_WORK *);

/* Waits for a chance to act. Ends with a new spot to go to when the player's box calls for it or after
   150 frames (the middle spot, number 1); with little life left it goes to spot 1 at once. Each other
   frame it tries to pick an attack by the player's distance. */
void Big_actor00_act_wait(BIG_ACTOR00_WORK *actor) {
    u8 step = actor->step;

    switch (step) {
    case 0:
        if ((s16)--actor->state.timer <= 0) {
            actor->anim_no = 0;
            actor->step++;
        }
        break;
    case 1:
        actor->step = step + 1;
        actor->state.timer = 0x96;
        actor->state.unk_448 = 0;
        break;
    case 2:
        if (actor->state.work_flags & 0x200) {
            if (actor->state.spot_now != 1) {
                goto expire;
            }
        } else {
            if (Big_actor00_spot_pick(actor) != 0) {
                actor->state.work_flags |= 1;
                break;
            }
            if ((s16)--actor->state.timer <= 0) {
            expire:
                actor->state.spot_next = 1;
                actor->state.work_flags |= 1;
                break;
            }
        }
        Big_actor00_attack_pick(actor);
        break;
    }
}

/* Does nothing. */
void Big_actor00_act2(EVE_WORK *work) {
}

#include "stage_return_hop_8011b534.h"

/* Runs from its spot to the next one: turns, runs for the frames the two spots' table entries add up
   to (puffs under it), is put exactly on the spot, then turns toward the player. Hits do no damage
   during this action. */
void Big_actor00_act_run(void *arg) {
    extern s16 Player_aim_point;
    extern HopPos_8011B534 Big_actor00_spot_tbl[];
    extern s32 Obj_aim_bearing_flags();
    extern void Big_actor00_puff_spawn();
    HopActor_8011B534 *actor = arg;
    HopWork_8011B534 *work = &actor->work;
    HopActor_8011B534 *player = (HopActor_8011B534 *)&Player_work;
    s32 view;
    s32 angle;
    s16 diff;

    if (actor->step == 0) {
        actor->step = 1;
        switch (actor->stage) {
        case 0:
            actor->anim = 2;
            break;
        case 1:
            actor->anim = 3;
            Sound_call2(0xCB, &actor->pos.x);
            break;
        case 3:
            actor->anim = 4;
            break;
        }
    } else {
        switch (actor->stage) {
        case 0:
            actor->yaw = (work->timer * work->toYaw + (14 - work->timer) * work->fromYaw) / 14;
            work->timer++;
            if (actor->animEnd == -1) {
                actor->stage++;
                actor->step = 0;
                actor->yaw = work->toYaw;
                work->timer = Big_actor00_spot_tbl[work->toSpot].pad + Big_actor00_spot_tbl[work->fromSpot].pad;
            }
            break;
        case 1:
            if (work->timer & 1) {
                Big_actor00_puff_spawn(actor);
            }
            actor->speed = 0x400;
            Obj_move_by_heading(actor, 0x400, 0, 0);
            if (--work->timer == 0) {
                actor->speed = 0;
                actor->pos = Big_actor00_spot_tbl[work->toSpot];
                *(HopPos_8011B534 *)&Player_aim_point = player->pos;
                actor->before = actor->pos;
                work->path[0] = 2;
                work->path[1] = 9;
                work->path[2] = 4;
                view = Obj_aim_bearing_flags(actor, player, work->path, work->result);
                angle = (Vec_heading(&actor->pos, &player->pos) + 0x1000) & 0xFFF;
                if (view & 1) {
                    s16 yaw;

                    work->side = -1;
                    do { do { yaw = actor->yaw; } while (0); } while (0);
                    diff = yaw - (s16)(angle - 0x1000);
                } else {
                    s16 from;

                    work->side = 1;
                    from = actor->yaw - 0x1000;
                    diff = angle - from;
                }
                work->timer = (diff & 0xFFF) / 64;
                actor->stage++;
            }
            break;
        case 2:
            if (work->timer & 1) {
                Big_actor00_puff_spawn(actor);
            }
            actor->yaw = (actor->yaw + (work->side * 64)) & 0xFFF;
            if (--work->timer <= 0) {
                actor->step = 0;
                actor->stage++;
            }
            break;
        case 3:
            if (actor->animEnd == -1) {
                work->flags |= 1;
            }
            break;
        }
    }
}

/* Does nothing. */
void Big_actor00_act4(EVE_WORK *work) {
}

typedef struct { s16 x, y, z, angle; } Place_8011B8F8;

typedef struct {
    u16 flags;
    s16 unk2;
    s16 time;
    u8 pad06[0xB8 - 0x6];
    Place_8011B8F8 from;
    Place_8011B8F8 to;
    u8 padC8[0xE8 - 0xC8];
    u8 high;
} Work_8011B8F8;

typedef struct {
    u8 pad00[0xA];
    u8 routine;
    u8 step;
    u8 pad0C[0x14 - 0xC];
    Place_8011B8F8 pos;
    s32 fixedX, fixedY, fixedZ;
    u8 pad28[0x44 - 0x28];
    s16 speedX, speedY, speedZ;
    u8 pad4A[0x56 - 0x4A];
    s16 angle;
    u8 pad58[0x74 - 0x58];
    s8 airborne;
    u8 pad75[0xA7 - 0x75];
    s8 animEnd;
    u8 padA8[0xAC - 0xA8];
    s8 anim;
    u8 padAD[0x440 - 0xAD];
    Work_8011B8F8 work;
} Actor_8011B8F8;

/* Jumps from the `from` place to the `to` place: crouch, fly along the line while turning, land with a
   sound, puffs and a camera shake. Byte 0xE8 of the work area doubles the launch speed and the time,
   for four times the height; the pickers of this action always clear it. */
void Big_actor00_act_jump(u8 *arg) {
    extern s32 Swing_Camera2();
    void Big_actor00_puff_spawn();
    Actor_8011B8F8 *actor = (Actor_8011B8F8 *)arg;
    Work_8011B8F8 *work = &actor->work;
    s16 duration;
    s16 fromAngle;
    s16 toAngle;

    if (actor->step == 0) {
        actor->step = 1;
        switch (actor->routine) {
        case 0:
            actor->anim = 0x10;
            break;
        case 1:
            actor->anim = 0x11;
            Sound_call2(0xC9, &actor->pos.x);
            break;
        case 2:
            actor->anim = 0x12;
            break;
        }
    } else {
        switch (actor->routine) {
        case 0:
            if (actor->animEnd == -1) {
                actor->routine++;
                actor->step = 0;
                actor->airborne = 1;
                if (work->high == 0) {
                    actor->speedY = -0x700;
                } else {
                    actor->speedY = -0xE00;
                }
                work->time = 0;
            }
            break;
        case 1:
            if (actor->animEnd == -1) {
                actor->routine++;
                actor->step = 0;
            }
            break;
        case 3:
            if (actor->animEnd == -1) {
                work->flags |= 1;
            }
            break;
        }
    }
    if (actor->airborne != 0) {
        duration = work->high == 0 ? 0x1C : 0x38;
        actor->speedY += 0x80;
        Obj_move_by_heading(actor, 0, actor->speedY, 0);
        actor->pos.x = (work->time * work->to.x + (duration - work->time) * work->from.x) / duration;
        actor->pos.z = (work->time * work->to.z + (duration - work->time) * work->from.z) / duration;
        fromAngle = work->from.angle;
        toAngle = work->to.angle;
        if (toAngle - fromAngle >= 0x800) {
            fromAngle += 0x1000;
        } else if (fromAngle - toAngle >= 0x800) {
            toAngle += 0x1000;
        }
        actor->angle = (work->time * toAngle + (duration - work->time) * fromAngle) / duration;
        work->time++;
        if (actor->pos.y >= 0) {
            actor->pos = work->to;
            actor->pos.angle = 0;
            actor->angle = work->to.angle;
            work->from = work->to;
            actor->routine = 3;
            actor->speedX = actor->speedY = actor->speedZ = 0;
            actor->airborne = 0;
            actor->anim = 0x13;
            Sound_call2(0xCA, &actor->pos.x);
            Big_actor00_puff_spawn(actor);
            Swing_Camera2(0x1E, 0x400, 0x2800, &actor->pos);
        }
        actor->fixedX = actor->pos.x << 16;
        actor->fixedY = actor->pos.y << 16;
        actor->fixedZ = actor->pos.z << 16;
    }
}

typedef struct {
    u16 flags;
    u16 side;
    u8 pad4[0xE2];
    s16 timer;
    u8 mode;
    u8 rounds;
    u8 leftCount;
    u8 rightCount;
} Body_8011BCF4;

/* Shoots: waits for the wind-up, takes one of four patterns (straight or lobbed, short or long; every
   fourth use of a kind is the long one, and with little life left always), fires that many shots while
   turning toward the player, then ends. */
void Big_actor00_act_shoot(BIG_ACTOR00_WORK *actor) {
    Body_8011BCF4 *work = (Body_8011BCF4 *)(&actor->state.work_flags);
    void Big_actor00_shot_spawn();
    void Big_actor00_face_turn();

    if (actor->xB == 0) {
        actor->xB = 1;
        switch (actor->step) {
        case 0:
            actor->anim_no = 0x40;
            break;
        case 0xFF:
            actor->anim_no = 0x42;
            break;
        default:
            actor->anim_no = 0x41;
            break;
        }
    } else {
        switch (actor->step) {
        case 0:
            if (actor->anim_end == -1) {
                actor->step++;
                actor->xB = 0;
                if (work->side & 1) {
                    if (work->leftCount != 3 && !(work->flags & 0x400)) {
                        work->mode = 0;
                        work->rounds = 8;
                    } else {
                        work->mode = 2;
                        work->rounds = 0x20;
                    }
                    work->leftCount = (work->leftCount + 1) & 3;
                } else {
                    if (work->rightCount != 3 && !(work->flags & 0x400)) {
                        work->mode = 1;
                        work->rounds = 4;
                    } else {
                        work->mode = 3;
                        work->rounds = 8;
                    }
                    work->rightCount = (work->rightCount + 1) & 3;
                }
            }
            break;
        case 0xFF:
            if (actor->anim_end == -1) {
                work->flags |= 1;
            }
            break;
        default:
            if (work->mode == 2 || actor->anim_end == -1) {
                work->timer = 0;
                Big_actor00_shot_spawn(actor);
                actor->step = actor->step < work->rounds ? actor->step + 1 : 0xFF;
                actor->xB = 0;
                actor->prev_anim_no = 0xFF;
            }
            break;
        }
    }
    Big_actor00_face_turn(actor, 2, !(work->flags & 0x400) ? 8 : 0x18);
}

/* The blast-line attack: after the wind-up, sets work flag 0x40 and places a blast every second frame,
   each farther ahead, until the blast placer clears the flag. Turns toward the player throughout. */
void Big_actor00_act_blast_line(BIG_ACTOR00_WORK *actor) {
    u16 *work = (u16 *)(&actor->state.work_flags);
    void Big_actor00_blast_spawn();
    void Big_actor00_face_turn();

    if (actor->xB == 0) {
        actor->xB = 1;
        switch (actor->step) {
        case 0:
            actor->anim_no = 8;
            break;
        case 0xFF:
            actor->anim_no = 0xA;
            break;
        case 1:
            Sound_call2(0xCF, (s16 *)(&actor->x));
        default:
            actor->anim_no = 9;
            break;
        }
    } else {
        switch (actor->step) {
        case 0:
            if (actor->anim_end == -1) {
                actor->step++;
                actor->xB = 0;
                actor->state.timer = 0;
                actor->state.work_flags |= 0x40;
            }
            break;
        case 0xFF:
            if (actor->anim_end == -1) {
                actor->state.work_flags |= 1;
            }
            break;
        default:
            actor->step++;
            if (!(++work[2] & 1)) {
                Big_actor00_blast_spawn(actor);
                if (!(work[0] & 0x40)) {
                    actor->step = 0xFF;
                    actor->xB = 0;
                }
            }
            break;
        }
    }
    Big_actor00_face_turn(actor, 2, !(work[0] & 0x400) ? 2 : 6);
}

void Big_actor00_shot_lob_spawn(BIG_ACTOR00_WORK *);
s32 Big_actor00_face_turn(BIG_ACTOR00_WORK *actor, s32 range, s32 speed);

/* Lobs a shot at a random place around the player every fourth frame for about 60 frames, while turning
   toward the player. */
void Big_actor00_act_lob(BIG_ACTOR00_WORK *actor) {
    BIG_ACTOR00_STATE *work = &actor->state;

    if (actor->xB == 0) {
        actor->xB = 1;
        actor->anim_no = 0x43;
    } else {
        switch (actor->step) {
        case 0:
            if (actor->anim_frame == 0x10) {
                actor->step++;
                actor->state.timer = 0;
            }
            break;
        case 1:
            if (!(++actor->state.timer & 3)) {
                Big_actor00_shot_lob_spawn(actor);
            }
            if (actor->state.timer >= 0x3D) {
                actor->state.work_flags |= 1;
            }
            break;
        }
    }
    Big_actor00_face_turn(actor, 2, !(work->work_flags & 0x400) ? 4 : 0x10);
}

typedef struct {
    u16 flags, roll;
    s16 timer;
    u8 pad6[0xE0 - 6];
    u32 distance;
    u8 padE4[0xE6 - 0xE4];
    s16 burst;
    u8 rush, chain;
    u8 padEA[0xED - 0xEA];
    u8 pose, prevPose;
} Work_8011C198;

typedef struct {
    u8 pad0[0xA];
    u8 stage, started;
    u8 padC[0x14 - 0xC];
    ActorVector pos;
    u8 pad1C[0x44 - 0x1C];
    s16 speed;
    u8 pad46[0x52 - 0x46];
    s16 turnRate;
    ActorVector rot;
    u8 pad5C[0xA7 - 0x5C];
    s8 seqCode;
    u8 padA8[0xAC - 0xA8];
    u8 anim;
} Actor_8011C198;

/* The spinning attack: winds up while turning toward the player, then spins faster and faster, moving at
   random speeds (on the spot with little life left) and shooting while the player is far. Some times,
   when it already faces the player, it instead shoots every fourth frame for 64 frames. */
void Big_actor00_act_spin(BIG_ACTOR00_WORK *arg) {
    void Big_actor00_shot_spawn();
    void Big_actor00_puff_spawn();
    Actor_8011C198 *actor = arg;
    Work_8011C198 *work = (Work_8011C198 *)(&arg->state.work_flags);

    if (actor->started == 0) {
        actor->started = 1;
        switch (actor->stage) {
        case 0:
            actor->anim = 2;
            break;
        case 1:
            actor->anim = 3;
            Sound_call2(0xCC, (s16 *)&actor->pos);
            break;
        case 3:
            actor->anim = 4;
            break;
        }
    } else {
        switch (actor->stage) {
        case 0:
            if (actor->seqCode == -1) {
                work->prevPose = work->pose;
                if (!(work->flags & 0x400)) {
                    work->timer = 0x3C;
                    work->chain = work->roll & 3;
                } else {
                    work->timer = 0x78;
                    work->chain = 0;
                }
                actor->turnRate = 0;
                actor->stage = 1;
                actor->started = 0;
            }
            break;
        case 1:
            if (work->timer & 1) {
                Big_actor00_puff_spawn(actor);
            }
            if (--work->timer == 0) {
                actor->stage = 2;
                work->rush = work->roll & 1;
                if (work->rush) {
                    work->timer = 0x70;
                } else {
                    work->timer = 0x90;
                }
            }
            if ((Big_actor00_face_turn((u8 *)actor, 2, !(work->flags & 0x400) ? 8 : 0x10) & 2) && work->chain == 0) {
                work->timer = 0x40;
                work->rush = 0;
                actor->stage = 4;
            }
            break;
        case 2:
            if (work->timer & 1) {
                Big_actor00_puff_spawn(actor);
            }
            if (work->timer % 10 == 0) {
                Sound_call2(0xCD, (s16 *)&actor->pos);
            }
            if (work->timer-- != 0) {
                if (work->rush) {
                    if (actor->turnRate < 0x80) {
                        actor->turnRate += 4;
                    } else {
                        if (!(work->flags & 0x200)) {
                            actor->speed = work->roll & 0x3FF;
                        } else {
                            actor->speed = 0;
                        }
                        if (work->timer >= 0x30 && work->distance >= 0x300) {
                            work->burst = 5;
                            Big_actor00_shot_spawn(actor);
                        }
                    }
                } else {
                    if (actor->turnRate < 0x40) {
                        actor->turnRate += 2;
                    } else {
                        if (!(work->flags & 0x200)) {
                            actor->speed = work->roll & 0x1FF;
                        } else {
                            actor->speed = 0;
                        }
                        if (work->timer >= 0x30 && work->timer <= 0x50 && work->distance >= 0x300) {
                            Big_actor00_shot_spawn(actor);
                        }
                    }
                }
                actor->rot.y = (actor->rot.y + actor->turnRate) & 0xFFF;
                Obj_move_by_heading(actor, actor->speed, 0, 0);
            } else {
                actor->speed = 0;
                actor->turnRate = 0;
                actor->stage = 3;
                actor->started = 0;
            }
            break;
        case 3:
            if (actor->seqCode == -1) {
                work->flags |= 1;
            }
            break;
        case 4:
            if (work->timer & 1) {
                Big_actor00_puff_spawn(actor);
            }
            Big_actor00_face_turn((u8 *)actor, 2, !(work->flags & 0x400) ? 0x10 : 0x20);
            if (work->timer-- != 0) {
                if (!(work->timer & 3)) {
                    Big_actor00_shot_spawn(actor);
                }
            } else {
                actor->speed = 0;
                actor->turnRate = 0;
                actor->stage = 3;
                actor->started = 0;
            }
            break;
        }
    }
}

/* Reaction to enough damage: holds its hurt animation for 28 frames, keeps to the map and floor, and
   goes back to its last place if the floor height changed by more than 32. Clears work flag 4 meanwhile,
   so no new damage is piled up toward another reaction. */
void Big_actor00_act_hurt(BIG_ACTOR00_WORK *actor) {
    u16 *work = (u16 *)(&actor->state.work_flags);
    s32 floor;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->anim_no = 0x20;
        actor->speed_x = 0;
        work[2] = 0x1C;
        work[4] = 0;
        work[0] &= ~4;
        /* fall through */
    case 1:
        if ((s16)--work[2] <= 0) {
            work[0] |= 5;
        }
        Obj_move_by_heading(actor, actor->speed_x << 3, 0, 0);
        Obj_map_collide(actor);
        floor = Obj_ground_height_get(actor);
        actor->y = floor;
        actor->y_fixed = floor << 16;
        if (((actor->y - actor->prev_y < 0)
                 ? actor->prev_y - actor->y
                 : actor->y - actor->prev_y) > 0x20) {
            *(ActorVector *)&actor->x = *(ActorVector *)&actor->prev_x;
            *(ActorFixed *)&actor->x_fixed = *(ActorFixed *)&actor->prev_x_fixed;
        }
        break;
    }
}

typedef struct { u8 a; s8 state; u8 c, d; } Part8011C720;
extern u8 Big_actor00_die_pos[];
extern u8 Big_actor00_break_tbl[];
extern s16 Player_life;
void Obj_riders_release();
void Sound_seq_stop_all(void);
/* Death: sets story flag 0x660 and stops the music while the player lives. Moves to the middle spot,
   blows its parts off one every fourth frame, drops until part 0 reaches the floor, makes a last blast
   and goes to mode 2. */
void Big_actor00_act_die(BIG_ACTOR00_WORK *actor) {
    ActorVector pos;
    EFFECT80_WORK *effect;
    s32 part;

    if (Player_life >= 0) {
        Sce_flag_on(0x660);
        Sound_seq_stop_all();
    }
    switch (actor->step) {
    case 0:
        *(ActorVector *)&actor->x = *(ActorVector *)Big_actor00_die_pos;
        actor->x_fixed = actor->x << 16;
        actor->y_fixed = actor->y << 16;
        actor->z_fixed = actor->z << 16;
        actor->step++;
        break;
    case 1:
        actor->anim_no = 0x20;
        if ((actor->xB & 3) == 0) {
            effect = Effect_alloc();
            if (effect != NULL) {
                effect->flags = 7;
                effect->kind = 0x80;
                effect->variant = 2;
                part = Big_actor00_break_tbl[actor->xB >> 2];
                pos = *(ActorVector *)((u8 *)actor + part * 8 + 0x180);
                *(ActorVector *)&effect->pos_x = pos;
                *(s8 *)((s32)(u8 *)actor + (part << 2) + 0xF9) = -1;
            }
        }
        if (++actor->xB >= 0x30) {
            actor->xB = 0;
            actor->speed_y = 0;
            actor->step++;
        }
        break;
    case 2:
        actor->speed_y += 0x80;
        Obj_move_by_heading(actor, 0, actor->speed_y, 0);
        if (actor->joint0_y >= -0x64) {
            actor->step++;
        }
        break;
    case 3:
        pos = *(ActorVector *)&actor->x;
        pos.y = -1;
        effect = Effect_alloc();
        if (effect != NULL) {
            effect->flags = 7;
            effect->kind = 0x80;
            effect->variant = 0x24;
            *(ActorVector *)&effect->pos_x = pos;
        }
        actor->mode = 2;
        actor->act = 0;
        *(s16 *)&actor->step = 0;
        Obj_riders_release(actor);
        break;
    }
}

extern void Obj_aim_velocity(void *, void *, s32);
extern void Big_actor00_shot_effect_spawn(SHOT01_WORK *, s32);

/* Fires one shot (shot kind 1) from part 0. Variant 0 flies straight at a point ahead, as far off as the
   player, with random spread; variant 1 is lobbed there. Bit 0 of the work byte 0xE8 picks the variant.
   Note: it overwrites the player's aim point to aim. */
void Big_actor00_shot_spawn(BIG_ACTOR00_WORK *actor) {
    SHOT01_WORK *shot;
    PLAYER_WORK *player;
    BIG_ACTOR00_STATE *work;
    s16 spread;
    s32 side, ahead;
    s32 speed;
    u8 *dest;
    s32 angle;
    s32 lobbed;

    player = (u8 *)&Player_work;
    shot = (u8 *)Shot_alloc();
    work = &actor->state.work_flags;
    if (shot != NULL) {
        shot->flags = 3;
        shot->kind = 1;
        shot->x4 = 0;
        lobbed = actor->state.shot_mode & 1;
        shot->options = lobbed;
        if (!lobbed) {
            if (!(actor->state.shot_mode & 2)) {
                spread = (actor->state.random & 0x1F) - 0x10;
            } else {
                spread = (actor->state.random & 0x7F) - 0x40;
            }
        } else {
            spread = 0;
        }
        angle = spread + 0x800;
        ahead = rcos(actor->heading + angle);
        side = rsin(actor->heading + angle);
        actor->aim_point_x = (u16)actor->x + ((u32)(side * work->player_dist_root) >> 12);
        if ((s8)shot->options == 1) {
            /* player + 0x3AA: y of Player_body_pos */
            actor->aim_point_y = ((PLAYER_WORK *)player)->part_pos[0].y + 0x50;
        } else {
            actor->aim_point_y = ((PLAYER_WORK *)player)->part_pos[0].y;
        }
        actor->aim_point_z = (u16)actor->z + ((u32)(ahead * work->player_dist_root) >> 12);
        if ((s8)shot->options == 1) {
            shot->x_fixed = actor->joint0_x + (side * 3 >> 5);
            shot->y_fixed = actor->joint0_y - 0x3C;
            shot->z_fixed = actor->joint0_z + (ahead * 3 >> 5);
        } else {
            shot->x_fixed = actor->joint0_x + (side >> 4);
            shot->y_fixed = actor->joint0_y + 0x100;
            shot->z_fixed = actor->joint0_z + (ahead >> 4);
        }
        shot->x_fixed <<= 16;
        shot->y_fixed <<= 16;
        shot->z_fixed <<= 16;
        Vec_fixed_to_short(&shot->x_fixed, &shot->x);
        player->aim_x = (u16)actor->aim_point_x;
        player->aim_y = (u16)actor->aim_point_y;
        player->aim_z = (u16)actor->aim_point_z;
        if ((s8)shot->options != 0) {
            speed = 0x28;
            if (work->shot_mode & 2) {
                speed = 0x78;
            }
            Obj_throw_at(shot, player, speed, work->lob_distance_cap << 9);
            Sound_call2(0xCE, (s16 *)(&actor->x));
        } else {
            speed = 0x60;
            do { dest = &player->aim_x; } while (0);
            if (work->shot_mode & 2) {
                speed = 0x80;
            }
            Obj_aim_velocity(shot, dest, speed);
            Sound_call2(0xE3, (s16 *)(&actor->x));
        }
        Big_actor00_shot_effect_spawn(shot, work->shot_mode & 1);
    }
}

typedef struct { s16 x, y, z, pad; } Vec8011CC64;
s32 Vec_distance(PathPoint *from, PathPoint *to);
void Map_break_hit(s32, s32);
s16 Map_hit_life_get(s32);
s32 Map_ground_height_box_get(void *, s32, s32, s32);
s32 Map_move_check(void *, void *, s32, s32);

/* Places the next blast of the line, (step + 4) * 64 ahead, and clears work flag 0x40 (end of the line)
   when it is past the player and late enough or meets the map. A cell with life takes 0x190 damage and
   ends the line; an unbreakable one ends it only where the ground is higher than 0x80. With no free
   effect slot it still reads through a null pointer. */
void Big_actor00_blast_spawn(BIG_ACTOR00_WORK *actor) {
    s32 point = 0;
    EFFECT80_WORK *effect = Effect_alloc();
    BIG_ACTOR00_STATE *state = &actor->state;
    s32 sine;
    s32 hit;
    s16 pos[4];

    if (effect != 0) {
        effect->flags = 7;
        effect->kind = 0x80;
        effect->variant = 0xFE;
        point = rcos(actor->heading + 0x800);
        sine = rsin(actor->heading + 0x800);
        pos[0] = (u16)actor->x + ((sine * (actor->step + 4)) >> 6);
        pos[1] = -1;
        pos[2] = (u16)actor->z + ((point * (actor->step + 4)) >> 6);
        point = (s32)((u8 *)effect + 0x14);
        *(Vec8011CC64 *)&effect->pos_x = *(Vec8011CC64 *)pos;
    }
    if ((u32)Vec_distance((PathPoint *)(&actor->x), (PathPoint *)(point + 0x24)) > actor->state.player_dist_root + 0x200
        && actor->step >= 0x3D) {
        actor->state.work_flags &= 0xFFBF;
    }
    point += 0x24;
    hit = Map_move_check((void *)point, (void *)point, 0, 0xFFFF);
    if (hit != 0) {
        if (Map_hit_life_get(hit) != 0) {
            Map_break_hit(hit, 0x190);
            state->work_flags &= 0xFFBF;
        } else if (Map_ground_height_box_get((void *)point, 0, 0, effect->id) < -0x80) {
            state->work_flags &= 0xFFBF;
        }
    }
}

extern s16 Player_aim_point;
extern s16 Player_aim_point_y;
extern s16 Player_aim_point_z;

/* Lobs a shot (shot kind 1, variant 1) from part 0 at a random point around the player. It overwrites
   the player's aim point to do so. */
void Big_actor00_shot_lob_spawn(BIG_ACTOR00_WORK *actor) {
    SHOT01_WORK *shot = (u8 *) Shot_alloc();
    u16 roll;
    s32 cosine;
    s32 sine;
    s32 dist;

    if (shot) {
        shot->flags = 3;
        shot->kind = 1;
        shot->x4 = 0;
        shot->options = 1;
        roll = actor->state.random;
        cosine = rcos(roll & 0xFFF);
        sine = rsin(roll & 0xFFF);
        dist = ((u16) (roll * 4) >> 6) + 0x80;
        *(u16 *)&actor->aim_point_x = *(u16 *) &Player_pos + ((sine * dist) >> 12);
        actor->aim_point_y = *(u16 *) &Player_pos_y;
        actor->aim_point_z = *(u16 *) &Player_pos_z + ((cosine * dist) >> 12);
        ((s32 *) (&shot->x_fixed))[0] = actor->joint0_x;
        ((s32 *) (&shot->x_fixed))[1] = actor->joint0_y - 0x104;
        ((s32 *) (&shot->x_fixed))[2] = actor->joint0_z;
        ((s32 *) (&shot->x_fixed))[0] <<= 16;
        ((s32 *) (&shot->x_fixed))[1] <<= 16;
        ((s32 *) (&shot->x_fixed))[2] <<= 16;
        Vec_fixed_to_short(&shot->x_fixed, &shot->x);
        Player_aim_point = (u16)actor->aim_point_x;
        Player_aim_point_y = *(u16 *)&actor->aim_point_y;
        Player_aim_point_z = *(u16 *)&actor->aim_point_z;
        Obj_throw_at(shot, &Player_work, 0x32, 0);
        Sound_call2(0xCE, (s16 *) (&actor->x));
    }
}

typedef struct { s16 x, y, z, pad6; u8 pad8[0x10]; } Part_8011CF8C;
typedef struct { u8 pad0[0x180]; Part_8011CF8C part[5]; } Actor_8011CF8C;
typedef struct { s8 flags; u8 x1; u8 kind; s8 variant, x4; u8 pad5[0x17]; s16 x, y, z; } Effect_8011CF8C;
/* Makes four puffs on the floor under parts 3, 6, 9 and 12. */
void Big_actor00_puff_spawn(Actor_8011CF8C *actor) {
    s16 i;
    Effect_8011CF8C *effect;

    for (i = 0; i < 4; i++) {
        effect = (Effect_8011CF8C *)Effect_alloc();
        if (effect != NULL) {
effect->flags = 3;
effect->kind = 0x83;
effect->x4 = 0;
effect->variant = 3;
            effect->x = actor->part[i + 1].x;
            effect->y = -0x14;
            effect->z = actor->part[i + 1].z;
        }
    }
}

/* Makes an effect where a new shot starts: effect kind 0x84 for a straight shot, a puff (kind 0x83,
   variant 3) for a lobbed one. */
void Big_actor00_shot_effect_spawn(SHOT01_WORK *arg, s32 kind) {
    EFFECT_WORK *effect = Effect_alloc();

    if (effect != 0) {
        if (!(kind & 0xFF)) {
            effect->flags = 1;
            effect->kind = 0x84;
            effect->variant = 1;
            effect->x4 = 0;
            effect->xC = 0x20;
        } else {
            effect->flags = 1;
            effect->kind = 0x83;
            effect->x4 = 0;
            effect->variant = 3;
        }
        effect->x = (u16)arg->x;
        effect->y = (u16)arg->y;
        effect->z = (u16)arg->z;
    }
}
#undef actor

#include "stage_w5_pair_8011d0e8.h"
extern PairPos_8011D0E8 Player_body_pos;
s32 Obj_aim_bearing_flags();

/* Turns the actor by `turn` toward the player unless the player is already inside the view window
   `window` (2 is very narrow, 9 is about 45 degrees to each side). Returns the view flags. First puts
   the player's aim point back to the position of their part 0. */
s32 Big_actor00_face_turn(BIG_ACTOR00_WORK *actor, s32 window, s32 turn) {
    s32 hit;

    *(PairPos_8011D0E8 *)&Player_aim_point = Player_body_pos;
    *(PairPos_8011D0E8 *)&actor->aim_point_x = *(PairPos_8011D0E8 *)&actor->joint0_x;
    actor->state.view_width = window;
    actor->state.view_height = 9;
    actor->state.view_depth = 4;
    hit = Obj_aim_bearing_flags(actor, &Player_work, &actor->state.view_width, (u8 *)actor + 0x510);
    if (!(hit & 2)) {
        if (hit & 1) {
            actor->heading -= turn;
        } else {
            actor->heading += turn;
        }
        actor->heading &= 0xFFF;
    }
    return hit;
}

#include "stage_w6_vec8.h"
typedef struct {
    u16 flags, turn;
    s16 timer;
    u8 pad6[0xB8 - 6];
    W6Vec8 from, to;
    u8 padC8[0x20];
    u8 progress;
    u8 padE9[4];
    u8 facing, next;
} Work_8011D1E0;
typedef struct {
    u8 pad0[9];
    u8 state;
    s16 step;
    u8 padC[8];
    W6Vec8 pos;
    u8 pad1C[0x3A];
    s16 angle;
    u8 pad58[0x16];
    s16 life;
} Actor_8011D1E0;
/* Picks the next action when one has ended (byte 9 still holds the old one): waits of different
   lengths, a jump onto its spot and a run to the next one, an attack, or death when life is gone. */
void Big_actor00_act_pick(void *arg) {
#define actor ((Actor_8011D1E0 *)arg)
#define ABS_8011D1E0(x) ((x) < 0 ? -(x) : (x))
    extern W6Vec8 Big_actor00_spot_tbl[];
    Work_8011D1E0 *work = (Work_8011D1E0 *)((u8 *)actor + 0x440);
    u8 *player = (u8 *)&Player_work;
    s16 angle;

    work->timer = 0;
    switch (actor->state) {
    case 1:
        if (work->facing != work->next) {
            angle = (work->facing - work->next + 4) << 10;
            if (work->next == 3) {
                angle += 0x800;
            }
            angle &= 0xFFF;
            if (angle - (actor->angle - 0x1000) < ABS_8011D1E0(angle - actor->angle)) {
                angle += 0x1000;
            }
            work->from = actor->pos;
            work->to = Big_actor00_spot_tbl[work->facing];
            work->from.w = actor->angle;
            work->to.w = angle;
            if (actor->pos.x == Big_actor00_spot_tbl[work->facing].x && actor->pos.z == Big_actor00_spot_tbl[work->facing].z) {
                actor->state = 3;
            } else {
                actor->state = 5;
                work->progress = 0;
                work->flags |= 0x40;
            }
        }
        break;
    case 5:
        if (work->flags & 0x40) {
            actor->state = 3;
            work->flags &= ~0x40;
        } else {
            actor->state = 1;
            work->timer = 0x1E;
        }
        break;
    case 3:
        work->timer = 0xA;
        Big_actor00_attack_pick((u8 *)actor);
        break;
    case 6:
        actor->state = 1;
        work->timer = 0xF;
        break;
    case 7:
        actor->state = 1;
        work->timer = 0x1E;
        break;
    case 8:
        actor->state = 1;
        work->timer = 0x5A;
        break;
    case 9:
        if ((work->flags & 0x200) && actor->pos.x == Big_actor00_spot_tbl[1].x && actor->pos.z == Big_actor00_spot_tbl[1].z) {
            actor->state = 1;
            actor->step = 0;
            work->timer = 0xA;
        } else {
            work->from = actor->pos;
            work->to = Big_actor00_spot_tbl[work->next];
            angle = Vec_heading(&work->to, player + 0x14);
            work->from.w = actor->angle;
            work->to.w = angle;
            work->progress = 0;
            actor->state = 5;
        }
        break;
    case 10:
        work->flags &= ~0x40;
        if (actor->life <= 0) {
            work->flags &= ~0x80;
            actor->state = 0xB;
            actor->step = 0;
        } else if (work->facing == work->next) {
            actor->state = 1;
            actor->step = 0;
            work->timer = 1;
        } else {
            work->from = actor->pos;
            work->to = Big_actor00_spot_tbl[work->facing];
            angle = Vec_heading(&work->to, player + 0x14);
            work->from.w = actor->angle;
            work->to.w = angle;
            work->progress = 0;
            actor->state = 5;
        }
        break;
    }
#undef ABS_8011D1E0
#undef actor
}

typedef struct {
    u16 flags, turn;
    u8 pad4[0xEC - 4];
    u8 area, facing, next;
} Work_8011D580;

/* Picks the spot to go to next from the actor's own spot and the box the player is in (some choices
   only one time in four). Returns 1 when it chose one. */
s32 Big_actor00_spot_pick(BIG_ACTOR00_WORK *actor) {
    s32 chosen = 0;
    Work_8011D580 *work = (Work_8011D580 *)(&actor->state.work_flags);
    s16 chance = work->turn & 3;
    u8 playerBox = work->area;

    switch (work->facing) {
    case 0:
        if (playerBox == 1 || playerBox == 5 || playerBox == 8 || (playerBox == 4 && chance == 0)) {
            work->next = 1;
            chosen = 1;
        }
        break;
    case 1:
        if (playerBox == 0 || (playerBox == 4 && chance == 0)) {
            work->next = 0;
            chosen = 1;
        } else if (playerBox == 2 || (playerBox == 5 && chance == 0)) {
            work->next = 2;
            chosen = 1;
        } else if (playerBox == 3 || playerBox == 0xE || (playerBox == 8 && chance == 0)) {
            work->next = 3;
            chosen = 1;
        }
        break;
    case 2:
        if (playerBox == 1 || playerBox == 4 || playerBox == 8 || (playerBox == 5 && chance == 0)) {
            work->next = 1;
            chosen = 1;
        }
        break;
    case 3:
        if (playerBox == 1 || playerBox == 4 || playerBox == 5 || (playerBox == 8 && chance == 0)) {
            work->next = 1;
            chosen = 1;
        }
        break;
    }
    return chosen;
}

#include "stage_w6_vec8.h"
extern W6Vec8 Big_actor00_spot_tbl[];
extern u8 Big_actor00_attack_tbl[][4];

/* Picks an attack from a table row for the player's distance (nothing at 0x1800 or more: action 1). For
   an attack other than action 9, when the player is not in front, it jumps toward its next spot,
   turning to the player, instead. */
void Big_actor00_attack_pick(BIG_ACTOR00_WORK *actor) {
    u8 *player = (u8 *)&Player_work;
    s32 row = (s16)(actor->state.player_dist_root >> 10);

    if (row >= 6) {
        actor->act = 1;
        return;
    }
    actor->act = Big_actor00_attack_tbl[row][actor->state.random & 3];
    *(s16 *)&actor->step = 0;
    if (actor->act != 9) {
        if (!(((s32 (*)(u8 *, s32, s32))Big_actor00_face_turn)(actor, 9, 0) & 2)) {
            *(W6Vec8 *)&actor->state.jump_from_x = *(W6Vec8 *)&actor->x;
            *(W6Vec8 *)&actor->state.jump_to_x = Big_actor00_spot_tbl[actor->state.spot_next];
            actor->state.jump_to_angle = Vec_heading(&actor->state.jump_to_x, player + 0x14);
            actor->state.jump_from_angle = (u16)actor->heading;
            actor->state.shot_mode = 0;
            actor->act = 5;
            *(s16 *)&actor->step = 0;
        }
    }
}

#include "stage_w7_8011d830.h"

/* Adds this frame's hit spheres: parts 3, 6, 9, 12, then 2, 5, 8, 11, and one in front of part 0. Each
   attacks with the parameter row's value and records the hits it takes in the work area. */
s32 Big_actor00_hit_add(BIG_ACTOR00_WORK *actor)
{
    Work8011D830 *work;
    s16 i;

    work = (Work8011D830 *)(&actor->state.work_flags);
    work->key = ((u8 *)Big_actor_param_tbl[actor->kind])[0xA];
    for (i = 0; i < 8; i++) {
        if (i < 4) {
            work->pos = ((Upper8011D830 *)actor)->upper[i].pos;
        } else {
            work->pos = ((Actor8011D830 *)actor)->lower[i].pos;
        }
        Hit_sphere_add(&work->pos, 0xC8, 0, 0x8000, actor->id, (s32 *)work->trail[i],
                      work->key | 0x04880000, 0x800000, 0);
    }
    work->pos = *(Vec8011D830 *)&actor->joint0_x;
    work->pos.x += rsin(actor->heading + 0x800) >> 5;
    work->pos.z += rcos(actor->heading + 0x800) >> 5;
    Hit_sphere_add(&work->pos, 0xC8, 0, 0x8000, actor->id, (s32 *)work->last,
                  work->key | 0x04880000, 0x800000, 0);
    return 1;
}

#include "stage_walker_hits_8011da0c.h"

/* Takes the hits on the nine spheres off its life and lights the parts hit; during action 3 hits only
   sound. Life can reach 0 only in the box of spot 1 (action 11). Enough damage to the first limb, while
   on the ground, sets action 10; low life sets work flags 0x200 and 0x400. Returns 1. */
s32 Big_actor00_damage_take(void *arg) {
    WalkerActor_8011DA0C *actor = arg;
    WalkerWork_8011DA0C *work = &actor->work;
    s32 headDamage = 0;
    s32 damage;
    s16 i;

    actor->lifeBefore = actor->life;
    if (actor->routine != 3) {
        for (i = 0; i < 4; i++) {
            damage = work->hits[i].hit & 0xFFFFFF;
            if (damage != 0 && (work->hits[i].hit & 0x18000000)) {
                actor->life -= damage;
                actor->parts[i * 3 + 1].color = 0x7FFF;
                actor->parts[i * 3 + 2].color = 0x7FFF;
                actor->parts[i * 3 + 3].color = 0x7FFF;
                if (i == 0) {
                    headDamage += damage;
                    Sound_call2(0xA2, actor->pos);
                } else {
                    Sound_call2(0xA0, actor->pos);
                }
            }
        }
        for (i = 4; i < 8; i++) {
            damage = work->hits[i].hit & 0xFFFFFF;
            if (damage != 0 && (work->hits[i].hit & 0x18000000)) {
                actor->life -= damage;
                actor->parts[(i - 4) * 3 + 1].color = 0x7FFF;
                actor->parts[(i - 4) * 3 + 2].color = 0x7FFF;
                actor->parts[(i - 4) * 3 + 3].color = 0x7FFF;
                if (i == 4) {
                    headDamage += damage;
                    Sound_call2(0xA2, actor->pos);
                } else {
                    Sound_call2(0xA0, actor->pos);
                }
            }
        }
        damage = work->hits[8].hit & 0xFFFFFF;
        if (damage != 0 && (work->hits[8].hit & 0x18000000)) {
            actor->life -= damage;
            actor->parts[0].color = 0x7FFF;
            actor->parts[13].color = 0x7FFF;
            Sound_call2(0xA0, actor->pos);
        }
        if (actor->weapon == 1) {
            headDamage = 0;
        }
    } else {
        for (i = 0; i < 9; i++) {
            damage = work->hits[i].hit & 0xFFFFFF;
            if (damage != 0 && (work->hits[i].hit & 0x18000000)) {
                Sound_call2(0xA3, actor->pos);
            }
        }
    }
    if (actor->lifeBefore != actor->life) {
        if (actor->life <= 0) {
            if (work->zone == 1) {
                work->flags |= 4;
                work->flags &= 0xFF7D;
                actor->routine = 0xB;
                actor->step = 0;
                return 1;
            }
            actor->life = 1;
        }
        if (work->flags & 4) {
            work->headDamage += headDamage;
            if (work->headDamage >= ((u8 **)Big_actor_param_tbl)[actor->kind][9] * 4) {
                actor->routine = 0xA;
                actor->step = 0;
                work->headDamage = 0;
            }
        }
        if (actor->life <= ((u8 **)Big_actor_param_tbl)[actor->kind][0xB] << 6) {
            work->flags |= 0x200;
        }
        if (actor->life <= ((u8 **)Big_actor_param_tbl)[actor->kind][0xC] << 6) {
            work->flags |= 0x400;
        }
    }
    return 1;
}

extern s32 (*Big_actor09_r5_mode_tbl[])();

/* Runs big actor 0x09 routine 5 for one frame: its mode, then its shadow once it is marked for one. */
void Big_actor09_r5_main(BIG_ACTOR09_R5_WORK *actor) {
    Big_actor09_r5_mode_tbl[actor->mode]();
    if ((actor->flags & 2) && (actor->shadow_wanted != 0)) {
        Shadow_queue_obj(actor, 0x20, 0x200, 0);
    }
}

#include "stage_rec_8011de74.h"
extern Rec8011DE74 Actor_pool[];
extern s32 Big_actor09_r5_anim_tbl[];
extern u8 Big_actor09_r5_examine_box[];
extern s16 Big_actor09_r5_face_no;

/* Sets up the actor on the floor with its first animation, remembers the live actor of kind 0x2A as its
   partner, saves itself for other code and goes to mode 1. */
void Big_actor09_r5_init(BIG_ACTOR09_R5_WORK *actor) {
    s16 i;
    s32 height;
    s32 facing;

    actor->flags |= 2;
    actor->pitch = 0;
    facing = (s8)actor->xC;
    actor->roll = 0;
    actor->heading = facing << 4;
    Big_actor09_r5_face_no = 0;
    Obj_model_set((s32)actor, 0);
    *(s32 *)&actor->scale_x = 0x2000200;
    *(s32 *)&actor->scale_z = 0x200;
    actor->color = 0x4210;
    actor->body_box = 0;
    actor->examine_box = Big_actor09_r5_examine_box;
    height = Obj_ground_height_get(actor);
    actor->y = height;
    actor->y_fixed = height << 16;
    actor->xD = 0;
    actor->xE = Big_actor09_r5_anim_tbl[0];
    Obj_anim_set(actor, Big_actor09_r5_anim_tbl[(s8)actor->xD * 2 - 1], 0);
    for (i = 0; i < 0x10; i++) {
        if ((Actor_pool[i].flags & 1) && Actor_pool[i].kind == 0x2A) {
            actor->partner_actor = &Actor_pool[i];
        }
    }
    actor->act = 0;
    *(u32 *)&actor->shadow_wanted = 0;
    Scene05_big_actor = (s32)actor;
    actor->mode++;
}

typedef struct { s16 x, y, z, pad; } Vec_8011DFD4;
typedef struct { s32 x, y, z, pad; } Fixed_8011DFD4;

typedef struct {
    s32 anim, frames;
} Cue_8011DFD4;

typedef struct {
    s8 mouth, eyes;
} Face_8011DFD4;

typedef struct {
    u8 pad00[8];
    u8 routine, step, phase;
    u8 pad0B[2];
    s8 cue;
    s8 frame;
    u8 x0F;
    u8 pad10[4];
    Vec_8011DFD4 pos;
    Fixed_8011DFD4 fixed;
    Vec_8011DFD4 prevPos;
    Fixed_8011DFD4 prevFixed;
    u8 pad44[0x10];
    Vec_8011DFD4 rot, prevRot;
    u8 pad64[0x24];
    s32 model;
    u8 pad8C[0x494];
    u8 *partner;
} Actor_8011DFD4;

typedef struct {
    u8 flags;
    u8 pad01[0xBC];
    u8 modes;
    u8 padBE[0xC6];
    void *target;
} Player_8011DFD4;

/* Plays its animation list with its mouth and eyes, switching to another run of the list when its
   partner is in mode 2. When the player examines it, starts the talk routine. The field called `mouth`
   goes to model part 0xF and `eyes` to part 0x11; a cue of scene 5 moves part 0x11 during a message, so
   the two names are probably the wrong way round. */
void Big_actor09_r5_play(void *arg) {
    extern Cue_8011DFD4 Big_actor09_r5_cue_tbl[];
    extern s32 Big_actor09_r5_anim_tbl[];
    extern Face_8011DFD4 Big_actor09_r5_face_tbl[];
    void Big_actor09_r5_talk();
    Actor_8011DFD4 *actor = arg;
    Player_8011DFD4 *player;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    player = (Player_8011DFD4 *)&Player_work;
    if (actor->frame++ == Big_actor09_r5_anim_tbl[actor->cue * 2]) {
        switch (actor->cue) {
        case 0:
            actor->cue++;
            Obj_anim_set(actor, Big_actor09_r5_cue_tbl[actor->cue].anim, 0);
            break;
        case 1:
            actor->cue++;
            Obj_anim_set(actor, Big_actor09_r5_cue_tbl[actor->cue].anim, 0);
            break;
        case 2:
            actor->cue = 9;
            break;
        case 4:
            Big_actor09_r5_face_no = 0;
            actor->cue++;
            Obj_anim_set(actor, Big_actor09_r5_cue_tbl[actor->cue].anim, 0);
            break;
        case 3:
        case 5:
            actor->cue++;
            break;
        case 7:
            actor->cue++;
            Obj_anim_set(actor, Big_actor09_r5_cue_tbl[actor->cue].anim, 0);
            break;
        case 8:
            Big_actor09_r5_face_no = 1;
            actor->cue = 3;
            Obj_anim_set(actor, Big_actor09_r5_cue_tbl[3].anim, 0);
            break;
        case 6:
        case 9:
            actor->cue = 0;
            Obj_anim_set(actor, Big_actor09_r5_cue_tbl[0].anim, 0);
            break;
        }
        actor->frame = 0;
    } else if (actor->partner[8] == 2 && Big_actor09_r5_face_no != 1) {
        Big_actor09_r5_face_no = 1;
        actor->cue = 3;
        actor->frame = 0;
        Obj_anim_set(actor, Big_actor09_r5_anim_tbl[actor->cue * 2 - 1], 0);
    } else if (Big_actor09_r5_cue_tbl[actor->cue].anim != -1) {
        Obj_anim_step((void *)actor);
    }
    Model_part_uv_copy(actor->model, 0x10000F, Uv_cell_offset(Big_actor09_r5_face_tbl[Big_actor09_r5_face_no].mouth, 0x33, 0x37, 5));
    Model_part_uv_copy(actor->model, 0x120011, Uv_cell_offset(Big_actor09_r5_face_tbl[Big_actor09_r5_face_no].eyes, 0x33, 0x37, 5));
    if (player->target == actor) {
        actor->step = 1;
        actor->phase = 0;
        actor->x0F = 0;
        player->target = NULL;
        player->modes |= 0x20;
        player->flags ^= 2;
    }
    if (actor->step == 1) {
        Big_actor09_r5_talk((void *)actor);
    }
}

/* Plays the later part of its animation list (entries 9 to 17), from the entry that a cue of scene 5
   puts in byte 0xD; on leaving entry 15 it turns its shadow on. */
void Big_actor09_r5_mode2(void *arg) {
    typedef struct {
        u8 pad0[0xD];
        s8 step, timer;
        u8 padF[0xA4 - 0xF];
        u8 seq;
        u8 padA5[0xAC - 0xA5];
        u8 action;
        u8 padAD[0x524 - 0xAD];
        s32 done;
    } Actor_8011E334;
    extern s32 Big_actor09_r5_anim_tbl[];
    extern s32 Big_actor09_r5_cue_tbl[];
#define actor ((Actor_8011E334 *)arg)
    s8 timer = actor->timer++;
    s8 step = actor->step;

    if (timer == Big_actor09_r5_anim_tbl[step * 2]) {
        switch (step) {
        case 9:
            actor->step = 10;
            Obj_anim_set(actor, Big_actor09_r5_cue_tbl[actor->step * 2], 0);
            break;
        case 10:
        case 11:
        case 13:
            actor->step++;
            Obj_anim_set(actor, Big_actor09_r5_cue_tbl[actor->step * 2], 0);
            break;
        case 15:
            actor->step++;
            Obj_anim_set(actor, Big_actor09_r5_cue_tbl[actor->step * 2], 0);
            actor->done = 1;
            break;
        case 12:
        case 14:
        case 16:
            actor->step++;
            break;
        case 17:
            break;
        }
        actor->timer = 0;
    } else if (Big_actor09_r5_anim_tbl[step * 2 - 1] != -1) {
        Obj_anim_step((UpdateActor *)actor);
    } else {
        Obj_anim_set(actor, actor->action, actor->seq);
    }
}
#undef actor

typedef struct {
    u8 pad00[0xD];
    s8 step;
    u8 pad0E;
    s8 timer;
    u8 pad10[4];
    s16 x;
    s16 y;
    s16 z;
    u8 pad1A[0x3C];
    u16 angle;
    u8 pad58[0x4C];
    u8 frame;
} Actor_8011E490;

typedef struct {
    u8 active;
    u8 pad01;
    u8 kind;
    u8 step;
    u8 pad04[0x18];
    s16 x;
    s16 y;
    s16 z;
} Effect_8011E490;

/* Runs: 60 frames straight, then 60 while turning, leaving puffs and sounding its steps, then stops. A
   further turning leg (step 3) is in the code, but step 2 jumps past it. */
void Big_actor09_r5_run(void *arg) {
    Actor_8011E490 *actor = arg;
    Effect_8011E490 *effect;

    if (actor->frame == 4 || actor->frame == 10) {
        Sound_call2(0x112, &actor->x);
    }
    switch (actor->step) {
    case 0:
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 6, 4);
        Obj_move_by_heading(actor, 0x166, 0, 0);
        effect = (Effect_8011E490 *)Effect_alloc();
        if (effect != NULL) {
            effect->active = 1;
            effect->kind = 0x83;
            effect->step = 0;
            effect->x = actor->x + (rand() & 0x3F) - 0x1F;
            effect->y = actor->y + (rand() & 0x1F) - 0xF;
            effect->z = actor->z + (rand() & 0x3F) - 0x1F;
        }
        actor->timer++;
        actor->step++;
        break;
    case 1:
        ((void (*)(void *))Obj_anim_step)(actor);
        if (++actor->timer == 0x3C) {
            actor->timer = 0;
            actor->step++;
        } else {
            Obj_move_by_heading(actor, 0x166, 0, 0);
            effect = (Effect_8011E490 *)Effect_alloc();
            if (effect != NULL) {
                effect->active = 1;
                effect->kind = 0x83;
                effect->step = 0;
                effect->x = actor->x + (rand() & 0x3F) - 0x1F;
                effect->y = actor->y + (rand() & 0x1F) - 0xF;
                effect->z = actor->z + (rand() & 0x3F) - 0x1F;
            }
        }
        break;
    case 2:
        ((void (*)(void *))Obj_anim_step)(actor);
        if (++actor->timer == 0x3C) {
            actor->timer = 0;
            actor->step += 2;
        } else {
            actor->angle = (actor->angle - 0x10) & 0xFFF;
            Obj_move_by_heading(actor, 0x166, 0, 0);
            effect = (Effect_8011E490 *)Effect_alloc();
            if (effect != NULL) {
                effect->active = 1;
                effect->kind = 0x83;
                effect->step = 0;
                effect->x = actor->x + (rand() & 0x3F) - 0x1F;
                effect->y = actor->y + (rand() & 0x1F) - 0xF;
                effect->z = actor->z + (rand() & 0x3F) - 0x1F;
            }
        }
        break;
    case 3:
        ((void (*)(void *))Obj_anim_step)(actor);
        if (++actor->timer == 0x78) {
            actor->step++;
        } else {
            actor->angle = (actor->angle - 0x10) & 0xFFF;
            Obj_move_by_heading(actor, 0x166, 0, 0);
            effect = (Effect_8011E490 *)Effect_alloc();
            if (effect != NULL) {
                effect->active = 1;
                effect->kind = 0x83;
                effect->step = 0;
                effect->x = actor->x + (rand() & 0x3F) - 0x1F;
                effect->y = actor->y + (rand() & 0x1F) - 0xF;
                effect->z = actor->z + (rand() & 0x3F) - 0x1F;
            }
        }
        break;
    case 4:
        break;
    }
}

/* Starts animation 2 once and then does nothing. */
void Big_actor09_r5_mode4(OBJ_WORK *actor) {
    if ((s8)actor->xF == 0) {
        Obj_anim_set(actor, 2, 0);
        actor->xF = (s8) ((u8) (s8)actor->xF + 1);
    }
}

/* The talk: stops the player, points the camera at this actor and shows message 1, then points it at
   the other actor and shows message 0xB, then gives control back. */
void Big_actor09_r5_talk(BIG_ACTOR09_R5_WORK *actor) {
    PLAYER_WORK *player = (u8 *)&Player_work;
    ActorFixed pos;
    ACTOR2A_WORK *partner;

    switch (actor->step) {
    case 0:
        *(u8 *)&Scene_no = 0xFF;
        *(u8 *)&Scene_work = 1;
        player->flags &= 0xFD;
        pos.x = (s16)*(u16 *)&actor->body_point_x;
        pos.y = actor->body_point_y + 0x10;
        pos.z = actor->body_point_z;
        Camera_shot_start(&pos, 0x100, 0xC00, Camera_pitch);
        actor->xF = 0;
        actor->step++;
        break;
    case 1:
        if (Camera_in_move() == 0) {
            MojiTaskExec2(0, 1);
            actor->step++;
        }
        break;
    case 2:
        if (!(*(s32 *)Moji_flag & 0x08000000)) {
            actor->xF = 0;
            actor->step++;
            partner = (u8 *)Scene05_actor2A;
            pos.x = partner->body_point_x;
            pos.y = partner->body_point_y;
            pos.z = partner->body_point_z;
            Camera_shot_start(&pos, 0x100, 0x400, 0x100);
        }
        break;
    case 3:
        if (Camera_in_move() == 0) {
            MojiTaskExec2(0, 0xB);
            actor->step++;
        }
        break;
    case 4:
        if (!(*(s32 *)Moji_flag & 0x08000000)) {
            actor->step++;
            Camera_shot_end();
        }
        break;
    case 5:
        if (Camera_in_move() == 0) {
            player->control &= 0xDF;
            player->flags |= 2;
            actor->act = 0;
            *(u8 *)&Scene_no = 0;
            *(u8 *)&Scene_work = 0;
        }
        break;
    }
}

extern void (*Big_actor09_r6_mode_tbl[])();
extern u16 *Big_actor09_r6_eyes_now;
extern u16 *Big_actor09_r6_mouth_now;
extern u16 *Big_actor09_r6_eyes_old;
extern u16 *Big_actor09_r6_mouth_old;

typedef struct {
    u16 held, previous;
    u8 pad4[0xC - 4];
    s16 left, leftBefore, right, rightBefore;
    s16 random;
} Work_8011E92C;

/* Frame of big actor 0x09 routine 6. While byte 9 is 0 the model colour alternates each frame
 * between two tints. Runs the mode, then the animation: it advances only while bit 0 of the
 * face flags is set and otherwise is rebuilt at the same step. Uploads the eyes (model part
 * 0xF) and mouth (part 0x11) when their picture numbers changed. */
void Big_actor09_r6_main(UpdateActor *actor) {
    Work_8011E92C *work;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    work = (Work_8011E92C *)((u8 *)actor + 0x500);
    if (actor->step == 0) {
        if (*(u16 *)0x1F800002 & 1) {
            actor->color = 0x3126;
        } else {
            actor->color = 0x3547;
        }
    } else {
        actor->color = 0x4210;
    }
    work->previous = work->held;
    work->random = rand();
    work->leftBefore = work->left;
    work->rightBefore = work->right;
    Big_actor09_r6_eyes_old = Big_actor09_r6_eyes_now;
    Big_actor09_r6_mouth_old = Big_actor09_r6_mouth_now;
    Big_actor09_r6_mode_tbl[actor->routine](actor);
    if (actor->prevAction != actor->action) {
        Obj_anim_set(actor, actor->action, 0);
    } else if (work->held & 1) {
        Obj_anim_step(actor);
    } else {
        Obj_anim_set(actor, actor->action, actor->seq0);
    }
    if (work->leftBefore != work->left) {
        Model_part_uv_copy(*(s32 *)&((BIG_ACTOR09_R6_WORK *)actor)->model, 0x10000F,
                      ((s32 (*)(s32, s32, s32, s32))Uv_cell_offset)(work->left, 0x33, 0x37, 5));
    }
    if (work->rightBefore != work->right) {
        Model_part_uv_copy(*(s32 *)&((BIG_ACTOR09_R6_WORK *)actor)->model, 0x120011,
                      ((s32 (*)(s32, s32, s32, s32))Uv_cell_offset)(work->right, 0x33, 0x37, 5));
    }
}

/* Mode 0 of big actor 0x09 routine 6: clears the face record at 0x500 (animation running),
 * loads the model and animation 0, goes to mode 1 and runs it at once. */
void Big_actor09_r6_init(BIG_ACTOR09_R6_WORK *actor) {
    actor->pitch = 0;
    actor->roll = 0;
    *(s32 *)&actor->turn_a = 0;
    actor->face_flags_before = 1;
    actor->face_flags = 1;
    actor->face_timer_word = 0;
    actor->talk_count_word = 0;
    actor->part15_picture_pair = 0;
    actor->part17_picture_pair = 0;
    actor->flags = (u8) (actor->flags | 2);
    Obj_model_set((s32) actor, 0);
    *(s32 *)&actor->scale_x = 0x02000200;
    *(s32 *)&actor->scale_z = 0x200;
    Obj_anim_set(actor, 0, 0);
    actor->mode++;
    Big_actor09_r6_play(actor);
}

void Big_actor09_r6_mouth_talk(void *);
extern s32 (*Big_actor09_r6_act_tbl[])();

/* Mode 1: runs the action of byte 9, then the talking mouth. */
void Big_actor09_r6_play(OBJ_WORK *actor) {
    Big_actor09_r6_act_tbl[actor->act]();
    Big_actor09_r6_mouth_talk(actor);
}

void Big_actor_free();

/* Mode 2: gives the slot back with Big_actor_free. That is right for a big actor only: for a record of the
   smaller actor pool it clears the in-use byte but marks no slot, so the slot stays taken until the whole pool
   is freed or cleared. */
void Big_actor09_r6_free(void) {
    Big_actor_free();
}

#include "stage_scene_face_8011ec1c.h"

/* Action 0: acting for one of five scene parts (byte 0xA). The first frame sets the animation,
 * eyes, mouth and talk table; later frames switch them at fixed frame numbers. Flag bit 2 of
 * the face makes the mouth talk. The header's field names "eyes" (0x510) and "mouth" (0x50C)
 * are probably the wrong way round: talking drives the one at 0x510. */
void Big_actor09_r6_act0(void *self) {
#define person ((ScenePerson_8011EC1C *)self)
    extern u16 *Big_actor09_r6_mouth_now;
    extern u16 *Big_actor09_r6_mouth_tbl[];
    SceneFace_8011EC1C *face = &person->face;

    if (person->started == 0) {
        person->started = 1;
        face->timer = 0;
        switch (person->phase) {
        case 0:
            person->action = 1;
            face->flags &= 0xFFFE;
            Big_actor09_r6_mouth_now = Big_actor09_r6_mouth_tbl[3];
            face->eyes = 0xC;
            face->mouth = 7;
            break;
        case 1:
            person->action = 1;
            face->flags &= 0xFFFE;
            Big_actor09_r6_mouth_now = Big_actor09_r6_mouth_tbl[0];
            face->eyes = 3;
            face->mouth = 0;
            break;
        case 2:
            person->action = 1;
            face->flags &= 0xFFFE;
            Big_actor09_r6_mouth_now = Big_actor09_r6_mouth_tbl[0];
            face->eyes = 3;
            face->mouth = 1;
            break;
        case 3:
            face->flags |= 1;
            Big_actor09_r6_mouth_now = Big_actor09_r6_mouth_tbl[1];
            face->eyes = 4;
            face->mouth = 4;
            break;
        case 4:
            person->action = 2;
            Big_actor09_r6_mouth_now = Big_actor09_r6_mouth_tbl[2];
            face->eyes = 9;
            face->mouth = 6;
            break;
        }
    } else {
        face->timer++;
        switch (person->phase) {
        case 0:
            switch (face->timer) {
            case 10:
                face->flags |= 4;
                break;
            case 210:
                face->eyes = 0xC;
                face->flags &= 0xFFFB;
                break;
            }
            break;
        case 1:
            switch (face->timer) {
            case 40:
                face->flags |= 4;
                break;
            case 70:
                face->eyes = 3;
                face->flags &= 0xFFFB;
                break;
            }
            break;
        case 2:
            switch (face->timer) {
            case 15:
            case 115:
                face->flags |= 4;
                break;
            case 85:
            case 195:
                face->eyes = 3;
                face->flags &= 0xFFFB;
                break;
            case 221:
                face->mouth = 3;
                break;
            case 220:
            case 224:
                face->mouth = 2;
                break;
            }
            break;
        case 3:
            switch (face->timer) {
            case 20:
            case 100:
                face->flags |= 4;
                break;
            case 80:
            case 210:
                face->eyes = 4;
                face->flags &= 0xFFFB;
                break;
            }
            if (face->timer == 255) {
                face->mouth = 5;
                face->eyes = 5;
            }
            break;
        case 4:
            switch (face->timer) {
            case 10:
                face->eyes = 7;
                break;
            case 35:
                face->eyes = 8;
                break;
            case 45:
                face->flags |= 4;
                break;
            case 100:
                face->eyes = 9;
                face->flags &= 0xFFFB;
                break;
            case 115:
            case 190:
                face->flags |= 4;
                break;
            case 170:
            case 382:
                face->eyes = 0xC;
                face->flags &= 0xFFFB;
                break;
            }
            if (face->timer == 110) {
                person->action = 3;
                Big_actor09_r6_mouth_now = Big_actor09_r6_mouth_tbl[3];
                face->eyes = 0xC;
                face->mouth = 7;
            }
            break;
        }
    }
#undef person
}

typedef struct {
    u16 flags;
    u8 pad2[4 - 2];
    s16 clock;
    u8 pad6[0xC - 6];
    s16 face, hold, mouth, x12;
} Work_8011EFF8;

typedef struct {
    u8 pad0[9];
    u8 ready, step, started;
    u8 padC;
    s8 changed;
    u8 next;
    u8 padF[0xAC - 0xF];
    u8 anim, prevAnim;
    u8 padAE[0x108 - 0xAE];
    u8 x108;
    u8 pad109[0x500 - 0x109];
    Work_8011EFF8 work;
} Actor_8011EFF8;

/* Action 1: acting through the parts of a longer scene (byte 0xA). A part is requested by
 * setting byte 0xD to non-zero and byte 0xE to its number. Each part switches animation, eyes
 * (the field "face" here) and mouth at fixed frames; flag bit 2 makes the mouth talk and bit 0
 * lets the animation run. A part with no first-frame case keeps what the earlier one set. */
void Big_actor09_r6_act1(void *self) {
    extern u16 *Big_actor09_r6_mouth_now;
    extern u16 *Big_actor09_r6_mouth_tbl[];
    Actor_8011EFF8 *actor = self;
    Work_8011EFF8 *work = &actor->work;

    if (actor->changed != 0) {
        actor->step = actor->next;
        actor->changed = 0;
        actor->started = 0;
    }
    if (actor->started == 0) {
        actor->started = 1;
        actor->work.clock = 0;
        switch (actor->step) {
        case 0:
            actor->anim = 4;
            work->face = 7;
            work->flags &= 0xFFFE;
            Big_actor09_r6_mouth_now = Big_actor09_r6_mouth_tbl[3];
            work->mouth = 0xC;
            work->x12 = work->hold = 0xFF;
            break;
        case 3:
            actor->anim = 5;
            work->face = 8;
            break;
        case 5:
            actor->anim = 6;
            actor->x108 = 0x13;
            Big_actor09_r6_mouth_now = Big_actor09_r6_mouth_tbl[4];
            work->mouth = 0xF;
            work->face = 9;
            break;
        case 6:
            actor->anim = 7;
            actor->x108 = 4;
            break;
        case 8:
            Big_actor09_r6_mouth_now = Big_actor09_r6_mouth_tbl[3];
            work->mouth = 4;
            work->face = 0xB;
            break;
        case 9:
            work->face = 7;
            Big_actor09_r6_mouth_now = Big_actor09_r6_mouth_tbl[2];
            work->flags |= 4;
            break;
        }
    } else {
        actor->work.clock++;
        switch (actor->step) {
        case 0:
            switch (work->clock) {
            case 0x28:
                work->flags |= 4;
                break;
            case 0x4B:
                work->mouth = 0xC;
                work->flags &= 0xFFFB;
                break;
            }
            if (work->clock == 0x10) {
                work->flags |= 1;
                actor->ready = 1;
            }
            break;
        case 1:
            switch (work->clock) {
            case 0xA:
                work->flags |= 4;
                break;
            case 0x50:
                work->mouth = 0xC;
                work->flags &= 0xFFFB;
                break;
            }
            break;
        case 3:
            switch (work->clock) {
            case 5:
            case 0x32:
            case 0x5A:
                work->flags |= 4;
                break;
            case 0x1E:
            case 0x55:
            case 0x94:
                work->mouth = 0xC;
                work->flags &= 0xFFFB;
                break;
            }
            break;
        case 5:
            switch (work->clock) {
            case 0xA:
                work->flags |= 4;
                break;
            case 0xAA:
                work->mouth = 0xF;
                work->flags &= 0xFFFB;
                break;
            case 0x32:
            case 0xB4:
                work->face = 0xA;
                break;
            case 0x36:
            case 0xB8:
                work->face = 9;
                break;
            }
            break;
        case 6:
            switch (work->clock) {
            case 5:
            case 0xAA:
                work->flags |= 4;
                break;
            case 0x87:
            case 0xFF:
                work->mouth = 0xF;
                work->flags &= 0xFFFB;
                break;
            case 0x28:
            case 0xC8:
                work->face = 0xA;
                break;
            case 0x2C:
            case 0xCC:
                work->face = 9;
                break;
            }
            break;
        case 8:
            switch (work->clock) {
            case 0x1E:
            case 0x46:
            case 0x78:
            case 0xC8:
                work->flags |= 4;
                break;
            case 0x41:
            case 0x73:
            case 0xB9:
            case 0xFF:
                work->mouth = 0xC;
                work->flags &= 0xFFFB;
                break;
            }
            switch (work->clock) {
            case 0x1E:
                actor->anim = 8;
                work->face = 7;
                break;
            case 0x46:
                actor->anim = 9;
                break;
            case 0x5A:
            case 0x7D:
                actor->prevAnim = 0;
                break;
            case 0xD2:
                actor->anim = 0xA;
                break;
            }
            break;
        case 9:
            switch (work->clock) {
            case 1:
                actor->anim = 0xB;
                break;
            case 0xBE:
            case 0x113:
                actor->anim = 0xC;
                break;
            case 0xF5:
                actor->anim = 0xD;
                work->face = 0xC;
                work->mouth = 0x10;
                work->flags &= 0xFFFB;
                break;
            }
            break;
        }
    }
}

extern u16 *Big_actor09_r6_mouth_now;
extern u16 *Big_actor09_r6_mouth_old;
#include "stage_repeat_8011f5a0.h"

/* The talking mouth: while face flag bit 2 is set, takes the next of six pictures from the
 * current talk table every third frame, in a loop of 16 frames. The loop restarts when the
 * table or that flag changes. */
void Big_actor09_r6_mouth_talk(void *self) {
#define actor ((Actor_8011F5A0 *)self)
    Repeat_8011F5A0 *talk = &actor->input;
    if (Big_actor09_r6_mouth_now != Big_actor09_r6_mouth_old || ((actor->input.held ^ actor->input.previous) & 4)) {
        actor->input.count = 0;
    }
    if (talk->held & 4) {
        s16 step = talk->count / 3;
        s16 rest = talk->count % 3;
        if (rest == 0) {
            talk->value = Big_actor09_r6_mouth_now[step];
        }
        talk->count = (talk->count + 1) & 0xF;
    }
}
#undef actor

extern void (*Big_actor09_r7_mode_tbl[])(UpdateActor *, u8 *);
void Big_actor09_r7_face_run(OBJ_WORK *actor, OBJ_WORK *work);
/* Frame of big actor 0x09 routine 7: saves the position and angles, runs the mode of byte 8
 * with the record at 0x4E0 (face tracks and counters), then advances the face. */
void Big_actor09_r7_main(UpdateActor *actor) {
    u8 *work;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    work = (u8 *)actor + 0x4E0;
    Big_actor09_r7_mode_tbl[actor->routine](actor, work);
    Big_actor09_r7_face_run(actor, work);
}

extern u8 Big_actor09_r7_anim_tbl[];
extern u8 Scene_substep;
extern u8 Scene_part;
extern s32 Scene_cue_time;
void Big_actor09_r7_face_set(FACE_PAIRS *, s32);
void Big_actor09_r7_emitters_spawn(OBJ_WORK *);

/* Mode 0: a scene picks the step in byte 9 (byte 0xA: its first frame is done). Steps 0 and 1 play a motion
 * and throw a burst of particle emitters at the start and on frames whose animation step number is even; step 2
 * holds a pose and bursts every other frame; step 3 bursts on animation step 9 and, when the scene is at substep
 * 4 and cue frame 1 of part 0, goes on to mode 1. */
void Big_actor09_r7_init(UpdateActor *actor, u8 *state) {
    switch (actor->step) {
    case 0:
        if (actor->padA[0] == 0) {
            actor->flags |= 2;
            Obj_model_set((s32)actor, (s32)&actor->kind + 1);
            *(s32 *)&((BIG_ACTOR09_R7_WORK *)actor)->scale_x = 0x2000200;
            *(s32 *)&((BIG_ACTOR09_R7_WORK *)actor)->scale_z = 0x200;
            actor->color = 0x4210;
            *(s32 *)&((BIG_ACTOR09_R7_WORK *)actor)->body_box = 0;
            actor->pos.y += Obj_ground_height_get((u8 *)actor);
            actor->fixed.y = actor->pos.y << 16;
            state[0x15] = 0;
            Big_actor09_r7_face_set(state, 0);
            Obj_anim_set(actor, Big_actor09_r7_anim_tbl[actor->routine], 0);
            Big_actor09_r7_emitters_spawn(actor);
            actor->padA[0]++;
        } else {
            if (!(actor->seq0 & 1)) {
                Big_actor09_r7_emitters_spawn(actor);
            }
            Obj_anim_step(actor);
        }
        break;
    case 1:
        if (actor->padA[0] == 0) {
            Obj_anim_set(actor, 0x19, 0);
            Big_actor09_r7_emitters_spawn(actor);
            actor->padA[0]++;
        } else {
            if (!(actor->seq0 & 1)) {
                Big_actor09_r7_emitters_spawn(actor);
            }
            Obj_anim_step(actor);
        }
        break;
    case 2:
        if (state[0x15] & 1) {
            Big_actor09_r7_emitters_spawn(actor);
        }
        state[0x15]++;
        Obj_anim_set(actor, 0x1A, 0);
        break;
    case 3:
        if (actor->padA[0] == 0) {
            Obj_anim_set(actor, 0x1A, 0);
            actor->padA[0]++;
        } else {
            if (actor->seq0 == 9) {
                Big_actor09_r7_emitters_high_spawn(actor);
            }
            Obj_anim_step(actor);
            if (Scene_substep == 4 && Scene_part == 0 && Scene_cue_time == 1) {
                actor->step = 0;
                actor->padA[0] = 0;
                actor->routine++;
            }
        }
        break;
    }
    Shadow_queue_obj(actor, 0x30, 0x200, 0);
}

void Big_actor09_r7_emitters_high_spawn(OBJ_WORK *);
void Big_actor09_r7_emitter_spawn(OBJ_WORK *);

#include "stage_w11_scene.h"

/* Mode 1: the first frame resets the face and counters, throws a burst of particle emitters and starts the
 * motion. Later, at cue frames 14, 24 and 40 of part 0, sets face 1 and adds one small emitter. The struct's
 * "busy" is the scene's part and "mode" its cue time. */
void Big_actor09_r7_play(OBJ_WORK *actor, u8 *state) {
    SceneView8011F988 *scene = (SceneView8011F988 *)&Scene_work;

    if (actor->act == 0) {
        state[0x15] = 0;
        state[0x14] = 0;
        Big_actor09_r7_face_set(state, 0);
        Big_actor09_r7_emitters_high_spawn(actor);
        Obj_anim_set(actor, Big_actor09_r7_anim_tbl[actor->mode], 0);
        actor->act++;
    } else {
        Obj_anim_step((UpdateActor *)actor);
    }
    if (scene->busy == 0) {
        if (scene->mode == 0xE || scene->mode == 0x18 || scene->mode == 0x28) {
            Big_actor09_r7_face_set(state, 1);
            Big_actor09_r7_emitter_spawn(actor);
        }
    }
    Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
}

void Big_actor09_r7_face_set(FACE_PAIRS *state, s32 mode);

/* Mode 2: plays its motion while switching between faces 5 and 2 at fixed frame counts. */
void Big_actor09_r7_mode2(OBJ_WORK *actor, u8 *state) {
    if (actor->act == 0) {
        Big_actor09_r7_face_set(state, 5);
        Obj_anim_set(actor, Big_actor09_r7_anim_tbl[actor->mode], 0);
        state[0x16] = 0;
        actor->act++;
    } else {
        switch (state[0x16]) {
        case 5:
        case 0x14:
        case 0x50:
            Big_actor09_r7_face_set(state, 2);
            break;
        case 0xA:
        case 0x46:
        case 0x87:
            Big_actor09_r7_face_set(state, 5);
            break;
        }
        Obj_anim_step((UpdateActor *)actor);
        state[0x16]++;
    }
    Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
}

/* Mode 3: holds the first frame of its motion until the scene's byte 7 is 3 (raising it
 * to 4), then plays it once, turns 0x80 and goes to the next mode. */
void Big_actor09_r7_wait(OBJ_WORK *actor, u8 *state) {
    if (*(u8 *)&Scene_actor_signal == 3) {
        actor->act++;
        Scene_actor_signal++;
    }
    if (actor->act == 0) {
        ((void (*)(u8 *, s32))Big_actor09_r7_face_set)(state, 3);
        Obj_anim_set(actor, Big_actor09_r7_anim_tbl[actor->mode], 0);
    } else {
        if (actor->anim_end == -1) {
            actor->act = 0;
            actor->heading += 0x80;
            actor->mode++;
        }
        Obj_anim_step((UpdateActor *)actor);
    }
    Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
}

/* Mode 4: faces 0x800 and moves about 4 units a frame along +z, playing sound 0x111 on marked
 * animation frames. The second time the animation reaches its end it goes to the next mode. */
void Big_actor09_r7_walk(BIG_ACTOR09_R7_WORK *actor, BIG_ACTOR09_R7_STATE *state) {
    if (actor->act == 0) {
        actor->heading = 0x800;
        Obj_anim_set(actor, Big_actor09_r7_anim_tbl[actor->mode], 0);
        state->walk_loops = 0;
        actor->act++;
    } else {
        if (actor->anim_end & 0x80) {
            if (state->walk_loops != 0) {
                actor->act = 0;
                actor->mode++;
                goto update;
            }
            state->walk_loops++;
        }
        actor->z_fixed += 0x43E1D;
        actor->z += 4;
    update:
        Obj_anim_step((UpdateActor *)actor);
    }
    if (actor->anim_marks != 0) {
        Sound_call(0x111, 0, 0);
    }
    Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
}

/* Mode 5: plays its motion once and then goes to the next mode. For the first 40 frames it
 * also rises and moves along +x each frame (the 16.16 and the s16 heights get different amounts).
 * The shadow is drawn only for the first frames. */
void Big_actor09_r7_mode5(UpdateActor *actor, u8 *state) {
    if (actor->step == 0) {
        Obj_anim_set(actor, Big_actor09_r7_anim_tbl[actor->routine], 0);
        state[0x15] = 0;
        actor->step++;
    } else {
        if (actor->seqCode == -1) {
            actor->step = 0;
            actor->routine++;
        } else {
            if (state[0x15] < 0x28) {
                if (!(state[0x15] & 1)) {
                    actor->fixed.y += 0xFFFC0000;
                    actor->pos.y -= 4;
                } else {
                    actor->fixed.y += 0xFFF98000;
                    actor->pos.y -= 3;
                }
                actor->fixed.x += 0x30000;
                actor->pos.x += 3;
            }
            state[0x15]++;
        }
        Obj_anim_step(actor);
    }
    if (state[0x15] < 8) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
}

void Big_actor09_r7_face_set();

/* Mode 6: turns 0x200, switches between faces 6 and 4 at fixed frame counts and holds
 * animation step 0xE for 170 frames; goes to the next mode when the motion ends. */
void Big_actor09_r7_mode6(BIG_ACTOR09_R7_WORK *actor, BIG_ACTOR09_R7_STATE *state) {
    if (actor->act == 0) {
        actor->heading += 0x200;
        Big_actor09_r7_face_set(state, 6);
        Obj_anim_set(actor, Big_actor09_r7_anim_tbl[actor->mode], 0);
        state->hold_count = 0;
        state->face_frame_count = 0;
        actor->act++;
    } else {
        if (actor->anim_end == -1) {
            actor->act = 0;
            actor->mode++;
        }
        switch (state->face_frame_count) {
        case 0:
        case 0x41:
        case 0xAA:
            Big_actor09_r7_face_set(state, 4);
            break;
        case 0x3C:
        case 0xA5:
        case 0xFF:
            Big_actor09_r7_face_set(state, 6);
            break;
        }
        state->face_frame_count++;
        if (state->hold_count < 0xAA && actor->anim_frame == 0xE) {
            Obj_anim_set(actor, Big_actor09_r7_anim_tbl[actor->mode], 0xE);
            state->hold_count++;
        } else {
            Obj_anim_step((UpdateActor *)actor);
        }
    }
}

/* Mode 7: plays its last motion and frees the big actor when it ends. */
void Big_actor09_r7_leave(OBJ_WORK *actor, u8 *state) {
    if (actor->act == 0) {
        Big_actor09_r7_face_set(state, 3);
        Obj_anim_set(actor, Big_actor09_r7_anim_tbl[actor->mode], 0);
        actor->act++;
    } else {
        if (actor->anim_end == -1) {
            Big_actor_free(actor);
        }
        Obj_anim_step((UpdateActor *)actor);
    }
}

extern s32 Big_actor09_r7_eyes_tbl[];
extern s32 Big_actor09_r7_mouth_tbl[];

/* Starts the face of the given number: rewinds the eye and mouth tracks and points them at that
 * face's two picture lists. */
void Big_actor09_r7_face_set(FACE_PAIRS *face, s32 number) {
    face->eyes_index = 0;
    face->eyes_shown = 0;
    face->eyes_frame = 0;
    face->mouth_index = 0;
    face->mouth_shown = 0;
    face->mouth_frame = 0;
    face->eyes_list = Big_actor09_r7_eyes_tbl[number];
    face->mouth_list = Big_actor09_r7_mouth_tbl[number];
}

#include "stage_w7_80120120.h"

#define face ((Face80120120 *)work)

/* Advances the eye and mouth tracks one entry (0x3FFF holds the current one and 0x7FFF
 * goes back to the start) and uploads a picture to model part 0xF or 0x11 when it changed. */
void Big_actor09_r7_face_run(OBJ_WORK *actor, OBJ_WORK *work)
{
    s16 next;

    face->track[0].prevFrame = face->track[0].frame;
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
        Model_part_uv_copy((s32)actor->model, 0x10000F,
                      ((s32 (*)(s32, s32, s32, s32))Uv_cell_offset)(face->track[0].frame, 0x33, 0x37, 5));
    }

    face->track[1].prevFrame = face->track[1].frame;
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
        Model_part_uv_copy((s32)actor->model, 0x120011,
                      ((s32 (*)(s32, s32, s32, s32))Uv_cell_offset)(face->track[1].frame, 0x33, 0x37, 5));
    }
}
#undef face

extern u8 Big_actor09_r7_emitters_x_tbl[];
extern u8 Big_actor09_r7_emitters_z_tbl[];

/* Throws eight effects of kind 0x0B variant 1 (particle emitters) around the actor, at x and z
 * offsets from two tables and a random height. */
void Big_actor09_r7_emitters_spawn(OBJ_WORK *self) {
    OBJ_WORK *actor = (u8 *)self;
    EFFECT_WORK *effect;
    s32 i;

    for (i = 0; i < 8; i++) {
        effect = Effect_alloc();
        if (effect != NULL) {
            effect->flags = 1;
            effect->kind = 0xB;
            effect->variant = 1;
            effect->xC = 0;
            effect->xD = 0;
            effect->x = (u16)actor->x + (s8)Big_actor09_r7_emitters_x_tbl[i];
            effect->y = (u16)actor->y + (rand() & 0x3F) - 0x20;
            effect->z = (u16)actor->z + (s8)Big_actor09_r7_emitters_z_tbl[i];
            effect->act = rand() & 0xF;
        }
    }
}

extern u8 Big_actor09_r7_emitters_high_x_tbl[];
extern u8 Big_actor09_r7_emitters_high_y_tbl[];
extern u8 Big_actor09_r7_emitters_high_z_tbl[];

/* Throws eight effects of kind 0x0B variant 1 (particle emitters) around a point 0x78 above the
 * actor, at offsets from three tables. */
void Big_actor09_r7_emitters_high_spawn(OBJ_WORK *actor) {
    EFFECT_WORK *effect;
    s32 i;
    for (i = 0; i < 8; i++) {
        effect = Effect_alloc();
        if (effect != NULL) {
            effect->flags = 1;
            effect->kind = 0xB;
            effect->variant = 1;
            effect->xC = 0;
            effect->xD = 0;
            effect->x = (u16)actor->x + (s8)Big_actor09_r7_emitters_high_x_tbl[i];
            effect->y = (u16)actor->y + (s8)Big_actor09_r7_emitters_high_y_tbl[i] - 0x78;
            effect->z = (u16)actor->z + (s8)Big_actor09_r7_emitters_high_z_tbl[i];
            effect->act = rand() & 0xF;
        }
    }
}

/* Adds one effect of kind 0x0B variant 0 (an emitter of small particles) near the actor's x and z, at the
 * fixed height -0x84 (not measured from the actor). */
void Big_actor09_r7_emitter_spawn(OBJ_WORK *actor) {
    EFFECT_WORK *effect = Effect_alloc();

    if (effect != 0) {
        effect->flags = 1;
        effect->kind = 0xB;
        effect->variant = 0;
        effect->xC = 0;
        effect->xD = 0;
        *(u16 *)&effect->x = (u16)actor->x + ((rand() & 1) - 8);
        effect->y = -0x84;
        *(u16 *)&effect->z = (u16)actor->z + ((rand() & 1) - 0xF);
        effect->act = 0;
    }
}

#include "stage_w11_vec.h"
extern void (*Shot01_mode_tbl[])(u8 *);

/* Keeps the last position and angles, then runs the routine for the shot's mode. */
void Shot01_main(SHOT_WORK *actor) {
    *(Vec16_801204C4 *)&actor->prev_x = *(Vec16_801204C4 *)&actor->x;
    *(Vec32_801204C4 *)&actor->prev_x_fixed = *(Vec32_801204C4 *)&actor->x_fixed;
    *(Vec16_801204C4 *)&actor->prev_pitch = *(Vec16_801204C4 *)&actor->pitch;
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
void Shot04_main(SHOT_WORK *obj) {
    Shot04_mode_tbl[obj->mode](obj);
}

#include "stage_w4_hover_actor.h"
void RotMatrix(void *, void *);
void Shot04_pitch_set(SHOT04_WORK *, s32);
extern s32 Shot04_node_tbl[];
extern HoverSpawn *Shot04_start_tbl[];
extern s32 Shot04_loop_tbl[];

/* Mode 0 of shot kind 0x04. Picks its route tables by byte 0xC, stands at the grid cell and quarter-
 * turn heading of its record (byte 0xD; a cell is 0x200) with the record's top speed, snaps to the
 * floor and pitches to the slope, scales its matrix to 1/8 and sets the model. */
void Shot04_init(HoverActor *shot) {
    s32 scale[4];

    shot->unkCC = Shot04_node_tbl[shot->type];
    shot->spawns = Shot04_start_tbl[shot->type];
    shot->unkD4 = Shot04_loop_tbl[shot->type];
    shot->flags |= 2;
    shot->pos.x = (shot->spawns[shot->index].x - 0x40) << 9;
    shot->pos.y = 0;
    shot->pos.z = (shot->spawns[shot->index].z - 0x40) << 9;
    shot->fpos.x = shot->pos.x << 16;
    shot->fpos.y = shot->pos.y << 16;
    shot->fpos.z = shot->pos.z << 16;
    shot->rot.x = 0;
    shot->rot.y = (shot->spawns[shot->index].flags & 0x30) << 6;
    shot->rot.z = 0;
    shot->unkD8 = shot->unkD9 = (shot->spawns[shot->index].flags & 0x30) >> 4;
    shot->prevFpos = shot->fpos;
    shot->prevPos = shot->pos;
    shot->prevRot = shot->rot;
    shot->vel.x = 0;
    shot->vel.y = 0;
    shot->vel.z = 0;
    shot->vel.pad = 0;
    shot->range = shot->spawns[shot->index].range << 4;
    shot->unkDB = 0;
    shot->unk78 = 0;
    shot->pos.y = Map_ground_height_get(&shot->pos);
    Shot04_pitch_set(shot, 0x100);
    shot->fpos.y = shot->pos.y << 16;
    shot->home = shot->pos;
    RotMatrix(&shot->rot, shot->matrix);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(shot->matrix, scale);
    shot->kind = shot->spawns[shot->index].kind;
    shot->colour = 0x808080;
    Obj_model_set((s32)shot, (s32)shot + 3);
    shot->unkE8 = 0;
    shot->unkE6 = 0;
    shot->sub = 0;
    shot->state++;
}

extern void (*Shot04_act_tbl[])(u8 *);
s32 Map_ground_height_get();
void Shot04_pitch_set();

/* Mode 1: keeps the last place and angles, runs the action (byte 9), puts the shot on the floor,
 * pitches it to the slope, builds the matrix and adds it to the frame's solid objects. */
void Shot04_play(SHOT04_WORK *shot) {
    s32 scale[3];

    *(ActorVec16 *)&shot->prev_x = *(ActorVec16 *)&shot->x;
    *(ActorVec32 *)&shot->prev_x_fixed = *(ActorVec32 *)&shot->x_fixed;
    *(ActorVec16 *)&shot->prev_pitch = *(ActorVec16 *)&shot->pitch;
    shot->roll = 0;
    shot->pitch = 0;
    Shot04_act_tbl[shot->act](shot);
    shot->y = Map_ground_height_get(&shot->x);
    Shot04_pitch_set(shot, 0x100);
    shot->y_fixed = shot->y << 16;
    *(ActorVec16 *)&shot->model_pos[0] = *(ActorVec16 *)&shot->x;
    RotMatrixYXZ(&shot->pitch, &shot->matrix[0]);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(&shot->matrix[0], scale);
    Obj_solid_add((UpdateActor *)shot, 1, -1, 0x01000008);
}

/* Gives the shot slot back. */
void Shot04_free(void) {
    ((void (*)())Shot_free)();
}

/* Does nothing. */
void Shot04_mode3(EVE_WORK *work) {
}

void Shot04_node_pick();

/* Action 0: picks the first node of the route and goes to action 1. The picker is called with no
 * argument: the shot is still in the register. */
void Shot04_act_start(SHOT_WORK *shot) {
    Shot04_node_pick();
    shot->act++;
}

s32 Shot04_turn_try(SHOT04_WORK *);
void Shot04_turn_move(SHOT04_WORK *);
void Shot04_speed_set();

/* Action 1, driving: sets the speed for the node ahead and moves along the heading. Where a turn
 * starts it goes to action 2 and makes the first piece of the arc (speed * 3 / 32 added to the arc
 * angle). */
void Shot04_act_drive(SHOT04_WORK *shot) {
    Shot04_speed_set();
    if ((Shot04_turn_try(shot) << 0x10) == 0) {
        Obj_move_by_heading(shot, (s32) shot->speed_x, 0, 0);
        return;
    }
    shot->act = 2;
    shot->arc_angle = (u16) (shot->arc_angle + ((s32) (shot->speed_x * 3) >> 5));
    Shot04_turn_move(shot);
}

#include "stage_grid_step.h"

/* Action 2, turning: runs round a quarter circle. When the arc angle passes 0x400 it takes the new
 * quarter heading, stands at the arc's end, picks the next node and returns to action 1. The distance
 * to the node is held at 0x7FFF meanwhile. */
void Shot04_act_turn(SHOT04_WORK *shot) {
    GridStep *step = (GridStep *)(&shot->route_nodes);
    s32 angle;
    s8 dir;

    Shot04_speed_set(shot);
    step->limit = 0x7FFF;
    step->distance += (shot->speed_x * 3) >> 5;
    if ((s16)step->distance > 0x400) {
        step->distance -= 0x400;
        if (step->data[step->index * 8 + 2] & 0x10) {
            dir = -1;
            angle = (step->heading << 10) + 0xC00;
        } else {
            dir = 1;
            angle = (step->heading << 10) + 0x400;
        }
        shot->heading = angle & 0xFFF;
        shot->x = step->x;
        shot->z = step->z;
        if (step->heading == 0) {
            shot->x -= dir * step->distance;
            shot->z -= 0x200;
        } else if (step->heading == 1) {
            shot->x -= 0x200;
            shot->z += dir * step->distance;
        } else if (step->heading == 2) {
            shot->x += dir * step->distance;
            shot->z += 0x200;
        } else {
            shot->x += 0x200;
            shot->z -= dir * step->distance;
        }
        shot->x_fixed = shot->x << 16;
        shot->z_fixed = shot->z << 16;
        Shot04_node_pick(shot);
        step->distance = 0;
        step->flags &= 0xFE;
        shot->act = 1;
    } else {
        Shot04_turn_move(shot);
    }
}

#include "stage_tile_step.h"

/* Returns 1 and sets up the arc (centre, start angle, new heading) when the shot has just passed the node it
 * is driving to. Bit 0x10 of the node's flags gives the turn side; the start angle is the distance it is past
 * the node. After a timed wait at a node (bit 0x40 of the route flags left on) it first picks the next node
 * and returns 0. */
s32 Shot04_turn_try(SHOT04_WORK *shot) {
    SHOT04_WORK *work = shot;
    TileStepPart *part = (TileStepPart *)(&work->route_nodes);
    u8 dir;
    u8 flip;
    s16 z;
    s16 x;
    s32 tileX;
    u16 base;
    s32 add;
    s32 result;

    if ((work->route_flags & 0xE0) == 0x40) {
        Shot04_node_pick(work);
        work->route_flags &= 0xBF;
        return 0;
    }
    result = 0;
    dir = work->heading >> 10;
    tileX = work->x >> 9;
    x = tileX + 0x40;
    part->dir = dir;
    z = (work->z >> 9) + 0x40;
    if (dir == 0) {
        z++;
    } else if (dir == 1) {
        x++;
    }
    if (x == part->table[part->step].x && z == part->table[part->step].z) {
        flip = (part->table[part->step].flags & 0x10) >> 4;
        part->offset = ((u16)work->x & 0x1FF) + ((u16)work->z & 0x1FF);
        if (part->dir < 2) {
            part->offset = 0x200 - part->offset;
        }
        part->x = x - 0x40;
        part->z = z - 0x40;
        if (part->dir & 1) {
            base = z - 0x41;
            part->z = base + (((((part->dir >> 1) & 1) + flip + 1) & 1) << 1);
        } else {
            add = ((((part->dir >> 1) & 1) + flip) & 1);
            base = part->x - 1;
            part->x = base + add * 2;
        }
        part->x <<= 9;
        part->z <<= 9;
        if (flip) {
            part->nextDir = (part->dir + 3) & 3;
        } else {
            part->nextDir = (part->dir + 1) & 3;
        }
        result = 1;
    }
    return result;
}

/* Places the shot on its quarter circle of radius 0x200: centre plus sine and cosine of the arc angle,
 * turned by the quarter heading the arc began with and mirrored for a node with flag 0x10. Sets the
 * facing to match. */
void Shot04_turn_move(SHOT04_WORK *arg) {
    s8 dir;
    s32 side;
    s32 forward;
    s32 sine;
    SHOT04_FROM_CC *part;

    dir = 1;
    part = &arg->route_nodes;
    if ((arg->route_nodes)[((u8 *)arg)[0xDA] * 8 + 2] & 0x10) {
        dir = -1;
    }
    side = rcos((s16)arg->arc_angle) << 13;
    sine = rsin((s16)arg->arc_angle);
    arg->x_fixed = arg->arc_center_x << 16;
    *(volatile s32 *)(&arg->z_fixed) = arg->arc_center_z << 16;
    forward = sine << 13;
    if (((u8 *)arg)[0xD8] == 0) {
        arg->z_fixed -= forward;
        arg->x_fixed += dir * side;
    } else if (((u8 *)arg)[0xD8] == 1) {
        arg->x_fixed -= forward;
        arg->z_fixed -= dir * side;
    } else if (((u8 *)arg)[0xD8] == 2) {
        arg->z_fixed += forward;
        arg->x_fixed -= dir * side;
    } else {
        arg->x_fixed += forward;
        arg->z_fixed += dir * side;
    }
    Vec_fixed_to_short(&arg->x_fixed, &arg->x);
    arg->heading = (part->turn_from_dir << 10) + dir * part->arc_angle;
}

typedef struct {
    u8 x, z, kind, pad3[5];
} Node_801214A0;
typedef struct {
    Node_801214A0 *path;
    u8 pad4[0xA];
    u8 index;
    u8 flags;
    s16 topSpeed;
    u8 pad12[2];
    s16 distance;
} Route_801214A0;
typedef struct {
    u8 pad0[0x14];
    s16 x, y, z;
    u8 pad1A[0x2A];
    s16 speed;
    u8 pad46[6];
    s16 accel;
    u8 pad4E[0xCC - 0x4E];
    Route_801214A0 route;
} Actor_801214A0;
/* Speed control toward the next node: stores the grid distance to it, marks the route for stopping or
 * slowing once within braking distance, then eases the speed toward the route's allowed speed with an
 * acceleration that changes by steps. */
void Shot04_speed_set(void *arg) {
    Actor_801214A0 *actor = arg;
    s32 limit = 8;
    Route_801214A0 *route = &actor->route;
    Node_801214A0 *node;
    u8 flags;
    u8 kind;
    s16 topSpeed;
    s16 distance;
    s32 brake;
    s32 turn;
    node = (Node_801214A0 *)(route->index * sizeof(Node_801214A0) + (s32)route->path);
    flags = route->flags;
    topSpeed = route->topSpeed;
    distance = __builtin_abs((node->x - 0x40) * 0x200 - actor->x) + __builtin_abs((node->z - 0x40) * 0x200 - actor->z);
    kind = node->kind;
    route->distance = distance + 0x1FF;
    if (flags & 4) {
        limit = 0x20;
    }
    if (!(flags & 0x11)) {
        turn = kind & 0xE0;
        if (turn != 0) {
            brake = actor->speed;
            brake = ((brake * ((brake >> 4) + 6)) >> 4) + 0x180;
            if (turn == 0x40) {
                brake += 0x200;
            } else if (turn == 0x60) {
                brake += 0x400;
            }
            if (distance <= brake) {
                route->flags |= 0x10;
                actor->accel = 0;
            }
        } else {
            brake = actor->speed - 0x140;
            brake = ((brake * brake) >> 7) - brake + 0x400;
            if (distance <= brake) {
                route->flags = flags | 1;
                if (actor->accel > 0) {
                    actor->accel = 0;
                }
            }
        }
    }
    if (actor->speed < topSpeed) {
        if (actor->accel < 0) {
            actor->accel = 0;
        }
        if (actor->speed < topSpeed - 0xD) {
            if (actor->accel < limit) {
                actor->accel++;
            }
        } else if (actor->accel >= 3) {
            actor->accel -= 2;
        } else {
            actor->speed = topSpeed;
            actor->accel = 0;
        }
        actor->speed += actor->accel;
        if (actor->speed > topSpeed) {
            actor->speed = topSpeed;
            actor->accel = 0;
        }
    } else if (actor->speed > topSpeed) {
        if (actor->accel > 0) {
            actor->accel = 0;
        }
        if (actor->speed > topSpeed + 0xD) {
            if (actor->accel > -limit) {
                actor->accel--;
            }
        } else if (actor->accel < -2) {
            actor->accel += 2;
        } else {
            actor->speed = topSpeed;
            actor->accel = 0;
        }
        actor->speed += actor->accel;
        if (actor->speed < topSpeed) {
            actor->speed = topSpeed;
            actor->accel = 0;
        }
    }
}

/* Pitches the shot to the ground: adds 3 times the floor height difference between two points `reach`
 * apart along its quarter heading, and takes off a share of the acceleration (half when speeding up,
 * double when braking). */
void Shot04_pitch_set(SHOT04_WORK *arg0, s32 reach) {
    s16 pos[3];
    s16 flags;
    s16 front;
    s16 back;
    s32 speed;

    if ((s16)reach != 0) {
        flags = arg0->heading >> 10;
        pos[0] = (u16)arg0->x;
        pos[1] = (u16)arg0->y - 0x80;
        pos[2] = (u16)arg0->z;
        if (flags & 1) {
            pos[0] -= (s16)reach >> 1;
            front = Map_ground_height_get(pos);
            pos[0] += reach;
            back = Map_ground_height_get(pos);
        } else {
            pos[2] -= (s16)reach >> 1;
            front = Map_ground_height_get(pos);
            pos[2] += reach;
            back = Map_ground_height_get(pos);
        }
        arg0->pitch += ((flags & 2) - 1) * (back - front) * 3;
        speed = arg0->accel_x;
        if (speed > 0) {
            arg0->pitch -= speed >> 1;
        } else {
            arg0->pitch -= speed << 1;
        }
    }
}

#include "stage_pick_1218a4.h"
extern Len1218A4 Shot04_loop_len_tbl[];

/* Picks the route node to drive to next (byte 0xDA). A record of kind 6 walks a fixed list in a loop.
 * Else up to three or four neighbours are tried, each taken by the chance (in
 * sixteenths) in its low four flag bits, and always if that is 0 or it is the last one;
 * the neighbours come from the record while in action 0 and from the current node after. */
void Shot04_node_pick(SHOT04_WORK *actor) {
    Set1218A4 *set = (Set1218A4 *)(&actor->route_nodes);
    Step1218A4 *step = (Step1218A4 *)(actor->start_node * 8 + (s32)actor->start_records);
    u8 move;
    s16 i;
    s32 chance;
    s32 roll;

    if (step->b4 == 6) {
        if (actor->act == 0) {
            actor->loop_index = step->b5;
        }
        actor->route_node = (actor->loop_nodes)[actor->loop_index];
        actor->loop_index = (actor->loop_index + 1) % Shot04_loop_len_tbl[actor->loop_no].count;
    } else {
        for (i = 0; i < 4; i++) {
            if (actor->act == 0) {
                move = ((Seq1218A4 *)set->steps)[actor->start_node].next[i];
                if (i == 2) {
                    break;
                }
            } else {
                move = ((Move1218A4 *)set->moves)[set->move].next[i];
                if (i == 3) {
                    break;
                }
            }
            roll = rand() >> (i * 4);
            chance = set->moves[move].b2 & 0xF;
            if ((roll & 0xF) < chance) {
                break;
            }
            if (chance == 0) {
                break;
            }
        }
        set->move = move;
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

extern void (*Shot0D_mode_tbl[])(UpdateActor *);

/* Entry of shot kind 0x0D: keeps the last place and angles, draws a random word into 0xBE, runs the
 * mode and builds the matrix at 1/8 size. While it is visible (0x2 of byte 0) it has a shadow; 0x1 of
 * byte 0 with 0x2 of 0xBC gives a hit sphere 0x20 above the place. */
void Shot0D_main(UpdateActor *shot) {
    s32 scale[4];
    s16 rollAngle;
    u8 *matrix;

    shot->prevPos = shot->pos;
    shot->prevFixed = shot->fixed;
    shot->prevRot = shot->rot;
    ((SHOT0D_WORK *)shot)->state.random = rand();
    matrix = (u8 *)shot + 0x8C;
    Shot0D_mode_tbl[shot->routine](shot);
    RotMatrixYXZ(&shot->rot, matrix);
    scale[2] = scale[1] = scale[0] = 0x200;
    ScaleMatrix(matrix, scale);
    if (shot->flags & 2) {
        rollAngle = shot->rot.z;
        Shadow_queue_obj(shot, 0x32 - (rollAngle >> 6), 0x2C0 - (rollAngle >> 4) * 3, 0);
    }
    if ((shot->flags & 1) && (((SHOT0D_WORK *)shot)->state.work_flags & 2)) {
        shot->pos.y -= 0x20;
        shot->fixed.y = shot->pos.y << 16;
        Hit_sphere_add(&shot->pos, 0x20, 0, 0x8000, shot->x1, (s32 *)((u8 *)shot + 0xC4), 0x04880000, 0, 0x80);
        shot->pos.y += 0x20;
        shot->fixed.y = shot->pos.y << 16;
    }
}

typedef struct { s16 x, y, z, pad; } Vec80122A9C;
void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, s32 *);
extern u8 Shot0D_body_box[];

/* Mode 0: clears speeds and angles, sets the pitch to 0x400 and the heading from byte 0xC (eighth
 * turns), sets the model and the box, and starts mode 1 in action 1. */
void Shot0D_init(SHOT0D_WORK *shot) {
    s32 scale[4];

    *(Vec80122A9C *)&shot->draw_pos[0] = *(Vec80122A9C *)&shot->x;
    *(s32 *)&shot->pitch = 0;
    *(s32 *)&shot->roll = 0;
    *(s32 *)&shot->speed_x = 0;
    *(s32 *)&shot->speed_z = 0;
    *(s32 *)&shot->turn_a = 0;
    shot->unk_70 = 0;
    *(s32 *)&shot->airborne = 0;
    shot->pitch = 0x400;
    shot->roll = 0;
    shot->flags |= 6;
    shot->heading = (shot->xC << 9) & 0xE00;
    Obj_model_set((s32)shot, 0);
    shot->state.work_flags = 0;
    *(s32 *)&shot->state.step_timer = 0;
    RotMatrixYXZ(&shot->pitch, (u8 *)shot + 0x8C);
    scale[2] = scale[1] = scale[0] = 0x200;
    ScaleMatrix((u8 *)shot + 0x8C, scale);
    shot->life = 0x400;
    shot->body_box = Shot0D_body_box;
    shot->examine_box = 0;
    shot->mode = 1;
    shot->act = 1;
    *(u16 *)&shot->step = 0;
    shot->model_color = 0x808080;
}

#include "stage_st03_pose.h"
extern void (*Shot0D_act_tbl[])(u8 *);

/* Runs the action and copies the position for drawing; bit 0 of 0xBC, set by an action that is
   done, sends it back to action 0. */
void Shot0D_play(SHOT0D_WORK *actor) {
    Shot0D_act_tbl[actor->act](actor);
    *(St03Vec *)&actor->draw_pos[0] = *(St03Vec *)&actor->x;
    if (actor->state.work_flags & 1) {
        actor->act = 0;
        *(u16 *)&actor->step = 0;
        actor->state.work_flags &= 0xFFFE;
    }
}

/* Gives the shot slot back. */
void Shot0D_free(void) {
    ((void (*)())Shot_free)();
}

extern s16 Sin64_tbl[];

/* Action 0: after 60 frames of rising it hovers, bobbing on a sine and spinning while the pitch goes to 0
 * and the roll to a quarter turn. When the player is within 0x20 across and 0x80 in height it sounds 5 and
 * goes to action 4. */
void Shot0D_act_hover(SHOT0D_WORK *shot) {
    SHOT0D_STATE *work = &shot->state;
    PLAYER_WORK *player = (u8 *) &Player_work;
    s32 dx;
    s32 dz;
    s32 dy;

    switch (shot->step) {
    case 0:
        shot->state.step_timer = 0x3C;
        shot->flags |= 2;
        shot->step++;
    case 1:
        if ((s16) --work->step_timer < 0) {
            shot->speed_y = 0x10;
            shot->step++;
            shot->accel_y = (u16)shot->y;
            work->step_timer = 0;
            goto hover;
        } else {
            shot->y -= 2;
            shot->y_fixed = shot->speed_y << 12;
            break;
        }
    case 2:
        do { } while (0);
    hover:
        if (work->step_timer == 0x40) {
            work->step_timer = 0;
        }
        if (shot->pitch != 0) {
            shot->pitch = (shot->pitch - 0x10) & 0xFFF;
        }
        shot->heading = ((u16)shot->heading + 0x20) & 0xFFF;
        if (shot->roll != 0x400) {
            shot->roll = (shot->roll + 0x10) & 0xFFF;
        }
        shot->y = (u16)shot->accel_y + ((shot->speed_y * Sin64_tbl[work->step_timer]) >> 12);
        shot->y_fixed = shot->speed_y << 12;
        work->step_timer = ((u16)work->step_timer + 1) & 0x3F;
        break;
    }
    dx = shot->x - player->x;
    dy = shot->y - player->y;
    dz = shot->z - player->z;
    if (__builtin_abs(dy) < 0x80 && dx * dx + dz * dz < 0x400) {
        Sound_call(5, 0, 0);
        shot->act = 4;
        *(s16 *)&shot->step = 0;
    }
}

/* Action: stops being drawn (clears flag bit 2 of byte 0) and does nothing else. */
void Shot0D_act_hide(u8 *actor) {
    *actor &= 0xFD;
}

/* Action 5: makes the shot visible (sets 0x2 of byte 0), which also gives it its shadow. */
void Shot0D_act_show(u8 *shot) {
    *shot |= 2;
}

#include "stage_bounce_122e88.h"

/* Action 2: moves under its speed and acceleration. On the floor it halves the level speeds, turns by
 * a spin that falls by 0x20 each time, and arms the hit sphere; a spin of 0 reports done, which sends
 * the shot back to action 0. */
void Shot0D_act_bounce(u8 *arg) {
    Bouncer122E88 *actor = (Bouncer122E88 *)arg;

    switch (actor->state) {
    case 0:
        actor->state = 1;
        actor->spin = 0x400;
        actor->flags |= 2;
    case 1:
        actor->velX += actor->accX;
        actor->velY += actor->accY;
        actor->velZ += actor->accZ;
        actor->posX += actor->velX << 8;
        actor->posY += actor->velY << 8;
        actor->posZ += actor->velZ << 8;
        Vec_fixed_to_short(&actor->posX, actor->out);
        if (Obj_map_collide(actor) & 0x1000) {
            if (actor->spin == 0) {
                actor->bits |= 1;
            }
            actor->velX >>= 1;
            actor->accX = 0;
            actor->velZ >>= 1;
            actor->angle = (actor->angle + actor->spin) & 0xFFF;
            actor->accZ = 0;
            actor->spin -= 0x20;
            actor->bits |= 2;
        }
        break;
    case 2:
        break;
    }
}

/* Action 3: tosses the shot straight up (speed -0x32, gravity 4) and reports done when it meets the
 * floor, which sends it back to action 0. */
void Shot0D_act_toss(SHOT0D_WORK *shot) {
    switch (shot->step) {
    case 0:
        shot->step = 1;
        shot->speed_y = -0x32;
        shot->accel_y = 4;
        shot->flags |= 2;
    case 1:
        shot->y += (u16)shot->speed_y;
        shot->y_fixed = shot->y << 16;
        shot->speed_y += (u16)shot->accel_y;
        if (Obj_map_collide(shot) & 0x1000) {
            shot->step = 2;
            shot->state.work_flags |= 1;
        }
        break;
    case 2:
        break;
    }
}

/* Action 4, taken by the player: frees the shot and sets story flag 0x611, once. */
void Shot0D_act_taken(SHOT_WORK *shot) {
    if (shot->step == 0) {
        Shot_free(shot);
        Sce_flag_on(0x611);
        shot->step++;
    }
}

/* Runs the routine for the variant byte. */
void Shot11_main(SHOT_WORK *obj) {
    Shot11_variant_tbl[obj->variant](obj);
}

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

/* Gives the shot slot back. */
void Shot11_path_free(void) {
    ((void (*)())Shot_free)();
}

extern u8 Game_exit_stage_no, Game_exit_area_no;
s32 Screen_fade_start();

typedef struct {
    u8 pad0[9];
    u8 step;
} Actor_80111070;

/* Mode 3 of the path driver, once no message is up: starts fade 0xA, asks for a change to stage 3
   area 1 and, when that has gone through and the fade is over, calls Pl_control_return on the player. */
void Shot11_path_leave(void *arg) {
#define actor ((Actor_80111070 *)arg)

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

/* Tests the shot's move against the map. On a hit it damages the block with 0x8000, sets story flags
 * 0x30 and 0x31C and sounds 0x17F. */
void Shot11_block_break_try(void * shot_) {
    BOSS_WORK * shot = (BOSS_WORK *)shot_;
    void *hitCode = ((void* (*)())Obj_map_hit_check)();

    if (hitCode != 0) {
        Map_hit_life_get(shot);
        Map_break_hit(hitCode, 0x8000);
        Sce_flag_on(0x30);
        Sce_flag_on(0x31C);
        Sound_call2(0x17F, shot->pos);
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

/* Gives the shot slot back. */
void Shot11_examine_free(void) {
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

void MulMatrix();

typedef struct { s16 x, y, z, w; } Vec16_80112B18;
typedef struct { s32 x, y, z, w; } Vec32_80112B18;
typedef struct { s32 m00, m02, m11, m20, m22, t[3]; } Matrix_80112B18;
typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 mode;
    u8 pad9[0xB];
    Vec16_80112B18 pos;
    Vec32_80112B18 pos32;
    Vec16_80112B18 oldPos;
    Vec32_80112B18 oldPos32;
    u8 pad44[0x10];
    Vec16_80112B18 rot;
    Vec16_80112B18 oldRot;
    u8 pad64[0x28];
    Matrix_80112B18 matrix;
    Vec16_80112B18 drawPos;
    u8 padB4[0x32];
    s16 size;
    u8 padE8[0x10];
    s32 scale[3];
} Actor_80112B18;

/* Entry of shot kind 0x1A: saves the last pose, runs the mode, rebuilds the matrix (scaled by the
   size at 0xE6, then turned) and queues a shadow under it. */
void Shot1A_main(void *arg) {
    extern void (*Shot1A_mode_tbl[])();
    Actor_80112B18 *actor = arg;
    Matrix_80112B18 turn;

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

/* Builds the shot's matrix from its angles, scaled evenly by `size` (0x1000 is full size). */
void Shot1F_matrix_set(SHOT_WORK *shot, s16 size) {
    s32 scale[3];

    RotMatrixYXZ(&shot->pitch, (u8 *)shot + 0x8C);
    scale[0] = size;
    scale[1] = size;
    scale[2] = size;
    ScaleMatrix((u8 *)shot + 0x8C, scale);
}

/* Mode 0 of shot kind 0x1F when byte 0xC is 0: a cone of the street race. Drops it onto the floor, clears
 * speeds and angles, sets the matrix at 1/8 size and the model of its variant. */
void Shot1F_cone_init(SHOT1F_WORK *shot) {
    SHOT1F_WORK *shotView = (UpdateActor *)shot;

    shot->flags |= 6;
    shotView->x_fixed = shotView->prev_x_fixed = shotView->x << 16;
    shotView->z_fixed = shotView->prev_z_fixed = shotView->z << 16;
    shotView->y = Obj_ground_height_get(shot);
    shotView->y_fixed = shotView->prev_y_fixed = shotView->y << 16;
    *(ActorVector *)&shotView->prev_x = *(ActorVector *)&shotView->x;
    *(ActorVector *)&shot->draw_pos[0] = *(ActorVector *)&shotView->x;
    shot->pitch = 0;
    *(s32 *)&shot->roll = 0;
    *(s32 *)&shot->speed_x = 0;
    *(s32 *)&shot->speed_z = 0;
    *(s32 *)&shot->turn_a = 0;
    shot->unk_70 = 0;
    *(s32 *)&shot->airborne = 0;
    *(ActorVector *)&shotView->prev_pitch = *(ActorVector *)&shotView->pitch;
    shot->hit_word = 0;
    Shot1F_matrix_set(shot, 0x200);
    Obj_model_set((s32)shot, (s32)(&shot->variant));
    shot->model_color = 0x808080;
    shot->mode++;
}

#include "stage_vec_124f9c.h"

/* Mode 1 of a race cone. Variants below 4 mark the gates: they are solid and coloured by the race object's
 * (byte 0xE) next-gate count at 0xC against their own gate number at 0xF: dim for a later gate, pulsing for the
 * next, plain once passed. Variants 4 up are bonus cones: a hit (0x22000000) sounds 0x168, stops the race clock
 * for 30 frames (the race object's byte 0xD) and goes to mode 2. */
void Shot1F_cone_play(SHOT1F_WORK *shot) {
    SMALL_OBJ32_WORK *owner = Obj_work_get((s8)shot->xE);
    Vec124F9C pos;
    u8 shade;
    u16 frame;

    if (shot->variant < 4) {
        if (owner->gate_count < (s8)shot->xF) {
            shot->model_color = 0x404040;
        } else if (owner->gate_count == (s8)shot->xF) {
            frame = *(u16 *)0x1F800002;
            if (frame & 0x10) {
                shade = ((frame & 0xF) << 3) | 0x80;
            } else {
                shade = -0x10 - ((frame & 0xF) << 3);
            }
            shot->model_color = shade | (shade << 8) | (shade << 16);
        } else {
            shot->model_color = 0x808080;
        }
        Obj_solid_add((UpdateActor *)shot, 1, -1, 0);
    } else if (shot->hit_word & 0x22000000) {
        Sound_call2(0x168, &cameraX80118090);
        owner->clock_stop = 0x1E;
        shot->act = 0;
        shot->mode++;
    } else {
        pos = *(Vec124F9C *)&shot->x;
        pos.y -= 0x32;
        Hit_sphere_add(&pos, 0x32, 0, 0x8000, shot->id, (s32 *)(&shot->hit_word), 0x8800000, 0, 0x80);
        shot->hit_word = 0;
    }
}

extern s16 Player_speed_x;

/* Mode 2, action 0: throws the cone up and along the player's heading, twice as fast level when the
 * hit had bit 0x20000000 or the player's forward speed is over 0x258, then goes to action 1. */
void Shot1F_cone_act_throw(SHOT1F_WORK *shot) {
    *(u16 *)&shot->speed_z = (rcos(Player_heading) * -0x600) >> 12;
    shot->speed_x = (rsin(Player_heading) * -0x600) >> 12;
    shot->speed_y = -0x640;
    shot->accel_y = 0x80;
    if (((s32)shot->hit_word & 0x20000000) || Player_speed_x > 0x258) {
        *(u16 *)&shot->speed_x *= 2;
        *(u16 *)&*(u16 *)&shot->speed_z *= 2;
    }
    shot->act++;
}

#include "stage_w6_move.h"

/* Mode 2, action 1: tumbles and falls under gravity until the map test reports a hit, then stops and
 * goes to mode 3. */
void Shot1F_cone_act_fall(SHOT1F_WORK *shot) {
    *(W6SVec *)&shot->prev_x = *(W6SVec *)&shot->x;
    *(W6LVec *)&shot->prev_x_fixed = *(W6LVec *)&shot->x_fixed;
    *(W6SVec *)&shot->prev_pitch = *(W6SVec *)&shot->pitch;
    shot->pitch += 0x200;
    shot->heading += 0x100;
    Shot1F_matrix_set(shot, 0x200);
    shot->speed_y += (u16)shot->accel_y;
    shot->x_fixed += shot->speed_x << 12;
    shot->z_fixed += shot->speed_z << 12;
    shot->y_fixed += shot->speed_y << 12;
    Vec_fixed_to_short(&shot->x_fixed, &shot->x);
    *(W6SVec *)&shot->draw_pos[0] = *(W6SVec *)&shot->x;
    if (Obj_map_collide(shot)) {
        shot->speed_x = 0;
        shot->speed_y = 0;
        shot->speed_z = 0;
        shot->accel_x = 0;
        shot->accel_y = 0;
        shot->accel_z = 0;
        shot->mode++;
    }
}

/* Runs the routine for the action byte. */
void Shot1F_cone_fly(SHOT_WORK *obj) {
    Shot1F_cone_act_tbl[obj->act](obj);
}

/* Gives the shot slot back. */
void Shot1F_cone_free(void) {
    ((void (*)())Shot_free)();
}

/* Entry: runs the mode routine. */
void Shot1F_cone_main(SHOT_WORK *obj) {
    Shot1F_cone_mode_tbl[obj->mode](obj);
}

/* Moves the object on to the next mode. */
void Shot1F_follow_mode_next(SHOT_WORK *obj) {
    obj->mode++;
}

/* Mode 1 of shot kind 0x1F when byte 0xC is 1: hides the player (clears 0x2 of the player's byte 0), stands at
 * the player's place and takes a model from shot kind 4's list by its variant, at 1/16 size. */
void Shot1F_follow_init(SHOT1F_WORK *shot) {
    SHOT1F_WORK *bytes = (u8 *)shot;

    *(u8 *)&Player_work &= 0xFD;
    *(ActorVector *)&shot->x = *(ActorVector *)&Player_pos;
    shot->flags |= 6;
    *(ActorVector *)&bytes->draw_pos[0] = *(ActorVector *)&shot->x;
    shot->pitch = 0;
    *(s32 *)&bytes->roll = 0;
    *(s32 *)&bytes->speed_x = 0;
    *(s32 *)&bytes->speed_z = 0;
    *(s32 *)&bytes->turn_a = 0;
    bytes->unk_70 = 0;
    *(s32 *)&bytes->airborne = 0;
    bytes->hit_word = 0;
    shot->x_fixed = shot->prev_x_fixed = shot->x << 16;
    shot->y_fixed = shot->prev_y_fixed = shot->y << 16;
    shot->z_fixed = shot->prev_z_fixed = shot->z << 16;
    Shot1F_matrix_set(bytes, 0x100);
    shot->kind = 4;
    Obj_model_set((s32)shot, (s32)(&bytes->variant));
    shot->kind = 0x1F;
    bytes->model_color = 0x808080;
    shot->mode++;
}

#include "stage_vec_8012551c.h"
extern Vec8012551C Player_pitch;

/* Mode 2 when byte 0xC is 1: keeps the shot at the player's place and angles and draws a shadow under
 * it. */
void Shot1F_follow_play(SHOT1F_WORK *shot) {
    *(Vec8012551C *)&shot->pitch = Player_pitch;
    *(Vec8012551C *)&shot->x = *(Vec8012551C *)&Player_pos;
    Shot1F_matrix_set(shot, 0x100);
    shot->x_fixed = shot->prev_x_fixed = shot->x << 16;
    shot->y_fixed = shot->prev_y_fixed = shot->y << 16;
    shot->z_fixed = shot->prev_z_fixed = shot->z << 16;
    *(Vec8012551C *)&shot->draw_pos[0] = *(Vec8012551C *)&shot->x;
    Shadow_queue_obj((UpdateActor *)shot, 0x30, 0x200, 0);
}

/* Entry: runs the mode routine. */
void Shot1F_follow_main(SHOT_WORK *obj) {
    Shot1F_follow_mode_tbl[obj->mode](obj);
}

extern s32 (*Shot1F_type_tbl[])();

/* Runs the routine picked by byte 0xC from a table. */
void Shot1F_main(SHOT_WORK *shot) {
    Shot1F_type_tbl[(s8)shot->xC]();
}

extern void (*Shot22_mode_tbl[])(UpdateActor *);

/* Entry of shot kind 0x22: keeps the last place and angles, runs the mode (byte 8) and clears the hit
 * word. */
void Shot22_main(UpdateActor *shot) {
    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    shot->prevRot = shot->rot;
    Shot22_mode_tbl[shot->routine](shot);
    ((SHOT22_WORK *)shot)->hit_word = 0;
}

typedef struct { u16 x, y, z, pad; } StartPos_80125724;
extern StartPos_80125724 Shot22_start_tbl[];

/* Mode 0: stands at the start point of its variant on the floor, with acceleration 0x10, turn rate
 * 0x40 and no speed, sets the model and goes to mode 1. */
void Shot22_init(UpdateActor *shot) {
    s32 scale[4];
    u8 *matrix;

    shot->flags |= 6;
    shot->pos.x = Shot22_start_tbl[((u8 *)shot)[3]].x;
    shot->pos.y = Shot22_start_tbl[((u8 *)shot)[3]].y;
    shot->pos.z = Shot22_start_tbl[((u8 *)shot)[3]].z;
    shot->fixed.x = shot->pos.x << 16;
    shot->fixed.y = shot->pos.y << 16;
    shot->fixed.z = shot->pos.z << 16;
    ((SHOT22_WORK *)shot)->accel_x = 0x10;
    shot->turnRate = 0x40;
    ((s16 *)shot)[0x44 / 2] = ((s16 *)shot)[0x46 / 2] = ((s16 *)shot)[0x48 / 2] = 0;
    ((s16 *)shot)[0x4E / 2] = ((s16 *)shot)[0x50 / 2] = 0;
    shot->rot.x = 0;
    shot->rot.z = 0;
    *(s32 *)((u8 *)shot + 0xCC) = 0;
    *(s32 *)&((SHOT22_WORK *)shot)->body_box = 0;
    shot->pos.y = Map_ground_height_get(&shot->pos);
    *(ActorVector *)&((SHOT22_WORK *)shot)->floor_pos[0] = shot->pos;
    matrix = (u8 *)shot + 0x8C;
    RotMatrix(&shot->rot, matrix);
    scale[2] = scale[1] = scale[0] = 0x200;
    ScaleMatrix(matrix, scale);
    ((SHOT22_WORK *)shot)->draw_color = 0x808080;
    Obj_model_set((s32)shot, (s32)shot + 3);
    shot->routine = 1;
    shot->step = 0;
    shot->padA[0] = 0;
    shot->padA[1] = 0;
}

#include "stage_spinner_80125880.h"

/* Mode 1: runs the action and reacts. An attack spins it and shows a message; a touch at the player's
 * height shakes it. Variant 0 loses a life by either and at 0 runs its break steps; variant 1 adds to
 * the deeds meter. Then moves, draws turned by the spin and adds its hit sphere. */
void Shot22_play(void *arg) {
    extern void (*Shot22_act_tbl[])();
    extern u8 Shot22_message_tbl[];
    extern u8 Shot22_v1_message_tbl[];
    extern s16 Shot22_shake_tbl[];
    extern void Shot22_break_run(SHOT22_WORK *work);
    extern void Shot22_scene_run(SHOT22_WORK *arg0);
    extern void Shot22_effect_try(SHOT22_WORK *arg, s32 mode);
    SpinActor_80125880 *shot = arg;
    SpinPart_80125880 *body = &shot->part;
    SpinActor_80125880 *player;
    SpinPos_80125880 pos;
    s32 scale[4];
    s32 value; /* the message to speak, later the shot's own turn */

    Shot22_act_tbl[shot->routine](shot);
    do { player = (SpinActor_80125880 *)&Player_work; } while (0);
    if (shot->broken != 0 && shot->kind == 0) {
        Shot22_break_run((u8 *)shot);
        Shot22_scene_run(shot);
    } else {
        if ((shot->hit & 0x28000000) == 0x8000000 && (shot->hit & 0xFFFFFF)) {
            shot->spin += 0x100;
            if (!(*(s32 *)Moji_flag & 0x8000000)) {
                if (shot->kind == 0) {
                    value = Shot22_message_tbl[shot->talk];
                    shot->talk = (shot->talk + 1) % 6;
                    if (--shot->life == 0) {
                        value = 0;
                        shot->roll = 0;
                        shot->broken = 1;
                    }
                } else {
                    value = Shot22_v1_message_tbl[shot->talk];
                    shot->talk = (shot->talk + 1) % 4;
                    Sce_karma_add(0x1C);
                }
                if (value != 0) {
                    MojiTaskExec2(0, value);
                }
            }
        }
        if (shot->shake == 0) {
            if (shot->hit & 0x2000000) {
                if (__builtin_abs(player->pos.y - shot->pos.y) < 0x10) {
                    if (shot->kind == 0 && --shot->life == 0) {
                        shot->roll = 0;
                        shot->broken = 1;
                    } else {
                        shot->shake = 0x18;
                    }
                    Sound_call2(0x189, &shot->pos.x);
                }
            }
        } else {
            if (shot->shake >= 9) {
                shot->yaw += Shot22_shake_tbl[shot->shake & 7];
                Shot22_effect_try(shot, 0);
            }
            shot->shake--;
        }
    }
    Obj_move_by_heading(shot, shot->speed, 0, 0);
    body->place = shot->pos;
    value = (u16)shot->yaw;
    shot->yaw = value + (shot->spin & 0xFFF);
    RotMatrixYXZ(&shot->pitch, body->matrix);
    scale[2] = scale[1] = scale[0] = 0x200;
    ScaleMatrix(body->matrix, scale);
    if (shot->spin > shot->drag) {
        shot->spin -= shot->drag;
    } else {
        shot->spin = 0;
    }
    shot->yaw = value;
    Obj_solid_add((UpdateActor *)shot, 1, -1, 0x1000008);
    value = (u16)shot->yaw;
    pos = shot->pos;
    pos.y -= 0x50;
    pos.x += rsin((s16)value) * 0;
    pos.z += rcos((s16)value) * 0;
    Hit_sphere_add(&pos, 0x80, 0, 0x8000, shot->number, &shot->hit, 0x8880000, 0, 0x80);
    shot->hit = 0;
}

void Obj_riders_release();

/* Mode 3: drops it through Obj_riders_release and frees the slot. */
void Shot22_mode3(void *shot) {
    Obj_riders_release();
    Shot_free(shot);
}

/* Does nothing. */
void Shot22_mode2(EVE_WORK *work) {
}

#include "stage_w11_vec125.h"

/* Mode 4: adds it to the solid objects and adds a hit sphere of radius 0x80 0x50 above it, then clears
 * the hit word. It makes no effect. */
void Shot22_mode4(SHOT22_WORK *shot) {
    Vec16_80125C8C spherePos;
    s16 heading;

    Obj_solid_add((UpdateActor *)shot, 1, -1, 0);
    heading = (u16)shot->heading;
    spherePos = *(Vec16_80125C8C *)&shot->x;
    spherePos.y -= 0x50;
    spherePos.x += (rsin(heading) * 0) >> 12;
    spherePos.z += (rcos(heading) * 0) >> 12;
    Hit_sphere_add(&spherePos, 0x80, 0, 0x8000, shot->id, (s32 *)(&shot->hit_word), 0x08880000, 0, 0x80);
    shot->hit_word = 0;
}

/* Action 0: goes straight to action 1. */
void Shot22_act_start(SHOT_WORK *shot) {
    shot->act = 1;
}

#include "stage_aim_125d68.h"
extern AimEntry125D68 Shot22_leg_tbl[];
extern u8 Shot22_point_tbl[];
extern u8 Shot22_point_z_tbl[];
s16 Shot22_target_reached_check(SHOT_WORK *actor);

/* Action 1: speeds up to 0x300 and turns toward the target point of its path leg (byte 0xA); within
 * 0x200 of it goes to action 2. */
void Shot22_act_go(SHOT22_WORK *shot) {
    s16 target[4];
    AimEntry125D68 *leg;

    shot->speed_x += shot->accel_x;
    if (shot->speed_x > 0x300) {
        shot->speed_x = 0x300;
    }
    leg = &Shot22_leg_tbl[shot->step];
    target[0] = Shot22_point_tbl[leg->id * 2] << 8;
    target[2] = Shot22_point_z_tbl[leg->id * 2] << 8;
    target[1] = (u16)shot->y;
    shot->heading =
        (shot->heading +
         Vec_turn_step(&shot->x, target, shot->heading, shot->turn_rate)) & 0xFFF;
    if (Shot22_target_reached_check(shot)) {
        shot->act = 2;
    }
}

/* Action 2: turns toward the second point of the path leg; once facing it, takes the next of 14 legs
 * and returns to action 1. */
void Shot22_act_turn(SHOT22_WORK *shot) {
    s16 target[4];
    AimEntry125D68 *leg = &Shot22_leg_tbl[shot->step];
    s32 turn;

    target[0] = Shot22_point_tbl[leg->pad[2] * 2] << 8;
    target[2] = Shot22_point_z_tbl[leg->pad[2] * 2] << 8;
    target[1] = (u16)shot->y;
    turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&shot->x, target, shot->heading, shot->turn_rate);
    shot->heading = ((u16)shot->heading + turn) & 0xFFF;
    if (turn == 0) {
        if (++shot->step >= 0xE) {
            shot->step = 0;
        }
        shot->act = 1;
    }
}

/* Returns 1 when the shot is within 0x200 on both x and z of the target point of its path leg. */
s16 Shot22_target_reached_check(SHOT_WORK *shot) {
    s32 spot = Shot22_leg_tbl[shot->step].id;
    s32 z = (s16)(Shot22_point_z_tbl[spot * 2] << 8);
    s32 x = (s16)(Shot22_point_tbl[spot * 2] << 8);
    s32 ax = shot->x;
    s32 az = shot->z;

    if (__builtin_abs(x - ax) < 0x200 && __builtin_abs(z - az) < 0x200) {
        return 1;
    }
    return 0;
}

/* Routine 1 of byte 0x43B, the rush, taken after much damage: runs the rush step by byte
   0xB. */
void Shot22_break_run(SHOT22_WORK *work) {
    Shot22_break_tbl[work->break_step](work);
}

extern s32 (*Shot22_scene_tbl[])();

/* Runs the routine picked by byte 0xC from a table. */
void Shot22_scene_run(SHOT22_WORK *shot) {
    Shot22_scene_tbl[shot->scene_step]();
}

/* Does nothing. */
void Shot22_break0_none(EVE_WORK *work) {
}

void Shot22_effect_try(SHOT22_WORK *arg, s32 mode);

/* Break step 1: slows by 0x20 a frame to a stop, sounding 0x18B as the speed drops under 0x100, and
 * leaves effects. */
void Shot22_break_slow(SHOT22_WORK *shot) {
    s16 speed;

    speed = shot->speed_x;
    if (speed < 0x20) {
        shot->speed_x = 0;
        shot->accel_x = 0;
        shot->break_step++;
    } else {
        shot->speed_x = (s16) (speed - 0x20);
    }
    if (shot->speed_x < 0x100) {
        if (speed >= 0x101) {
            Sound_call2(0x18B, &shot->x);
        }
    }
    Shot22_effect_try(shot, 1);
}

void Shot22_effect_try(SHOT22_WORK *arg, s32 mode);

/* Break step 2: waits for a hit that carries no damage, as the hit sphere of the partner (0xB8) gives when it
 * runs into this one. Then stops the partner and sends it to mode 4, starts off again at speed 0x300 and
 * sounds 0x18A. */
void Shot22_break_touch_wait(SHOT22_WORK *shot) {
    SHOT_WORK *partner;

    if ((shot->hit_word & 0x08FFFFFF) == 0x08000000) {
        partner = (void *)shot->partner;
        partner->accel_x = 0;
        partner->speed_x = 0;
        ((SHOT_WORK *)shot->partner)->mode = 4;
        shot->speed_x = 0x300;
        shot->accel_z = 0;
        shot->accel_y = 0;
        shot->accel_x = 0;
        shot->break_step++;
        Sound_call2(0x18A, &shot->x);
    }
    Shot22_effect_try(shot, 1);
}

extern u8 Shot22_burst_entry_tbl[];
u8 *Sce_actor_spawn_unslotted(void *);
/* Break step 3: spins and slows until slow or stopped by the map, then spawns two actors of kind 0, a
 * small object 0x23, an actor 0x26 and effect 0x80 variant 0x41, and hides itself. The effect replaces
 * the partner at 0xB8. */
void Shot22_break_burst(UpdateActor *shot) {
    UpdateActor *piece;
    SMALL_OBJ23_WORK *model;
    EFFECT80_WORK *effect;

    if (shot->forward < 0x20 || Obj_map_collide(shot) != 0) {
        piece = (UpdateActor *)Sce_actor_spawn_unslotted(Shot22_burst_entry_tbl);
        piece->pos = shot->pos;
        piece->fixed = shot->fixed;
        piece->rot = shot->rot;
        { u16 r = *(u16 *)0x1F800002; piece->rise = -0xC0; piece->rot.y += r & 0x1FF; }

        piece = (UpdateActor *)Sce_actor_spawn_unslotted(Shot22_burst_entry_tbl);
        piece->pos = shot->pos;
        piece->fixed = shot->fixed;
        piece->rot = shot->rot;
        { u16 r = *(u16 *)0x1F800002; piece->rise = -0xC0; piece->rot.y -= r & 0x1FF; }

        model = Sce_actor_spawn_unslotted(Shot22_burst_entry_tbl + 0x14);
        *(ActorVector *)&model->x = shot->pos;
        model->xF = *(u8 *)&shot->rot.y >> 6;

        piece = (UpdateActor *)Sce_actor_spawn_unslotted(Shot22_burst_entry_tbl + 0x28);
        piece->pos = (*(UpdateActor **)&((SHOT22_WORK *)shot)->partner)->pos;
        piece->fixed = (*(UpdateActor **)&((SHOT22_WORK *)shot)->partner)->fixed;
        piece->rot = (*(UpdateActor **)&((SHOT22_WORK *)shot)->partner)->rot;
        Obj_move_by_heading(piece, 0, 0, -0xC80);

        effect = Effect_alloc();
        if (effect != NULL) {
            effect->flags = 5;
            effect->kind = 0x80;
            effect->variant = 0x41;
            *(ActorVector *)&effect->pos_x = shot->pos;
            effect->pos_y = *(u16 *)&shot->pos.y - 0x64;
            ((SHOT22_WORK *)shot)->partner = effect;
            shot->forward = 0;
            shot->flags &= 0xFD;
            ((u8 *)shot)[0xB]++;
        }
    } else {
        shot->rot.y = (shot->rot.y + 0x40) & 0xFFF;
        shot->forward -= 0x20;
    }
    Shot22_effect_try(shot, 1);
}

void Camera_reset();
extern s8 Camera_mode;

/* Break step 4: once the effect at 0xB8 is gone, gives the camera back (mode 1 and reset). */
void Shot22_break_camera_end(SHOT22_WORK *shot) {
    if (*(s8 *)shot->partner == 0) {
        Camera_mode = 1;
        Camera_reset();
        shot->break_step++;
    }
}

/* Break step 5: once the camera has arrived, releases the player, makes the player visible (0x2 of
 * byte 0) and sends the shot to mode 3. */
void Shot22_break_end(SHOT22_WORK *shot) {
    u8 *player = (u8 *)&Player_work;

    if (!Camera_in_move()) {
        Pl_control_return(player);
        player[0] |= 2;
        shot->mode = 3;
        shot->act = 0;
        shot->step = 0;
        shot->break_step = 0;
    }
}

extern s32 Player_script_no;

/* Break scene step 0: as soon as the player can be interrupted, puts the player in the scripted mode. */
void Shot22_scene_player_take(SHOT22_WORK *shot) {
    if (Pl_control_take_try(&Player_work) != 0) {
        Player_mode = 3;
        Player_action = 0;
        Player_script_no = 0;
        shot->scene_step++;
    }
}
/* Warning: struct PL_WORK2 is not defined (only forward-declared) */

extern u16 Pad_script_held;
extern u16 Pad_script_pressed;
s32 Obj_bearing_flags();

/* Break scene step 1: drives the player with scripted pad input. Picks a turn key by the side the shot
 * is on, gives it with jump for two frames, and ends 11 frames later (counted in player byte 0xD). */
void Shot22_scene_player_jump(SHOT22_WORK *shot) {
    s16 range[4];
    s16 bearing[8];
    PLAYER_WORK *player = (u8 *)&Player_work;

    Pad_script_held = Pad_script_pressed = 0;
    switch (*(s8 *)&Player_script_no) {
    case 0:
        player->act++;
        player->script_no++;
        break;
    case 1:
        player->control |= 0x20;
        player->script_no++;
        break;
    case 2:
        range[0] = 2;
        range[1] = 9;
        range[2] = 2;
        if (Obj_bearing_flags(shot, player, range, bearing) & 1) {
            player->script_no = 0xA;
            Pad_script_held = Pad_script_pressed = player->key_turn_left | player->key_jump;
        } else {
            player->script_no = 0x14;
            Pad_script_held = Pad_script_pressed = player->key_turn_right | player->key_jump;
        }
        break;
    case 10:
        Pad_script_held = Pad_script_pressed = player->key_turn_left | player->key_jump;
        player->script_no++;
    case 11:
        player->script_step++;
        break;
    case 20:
        Pad_script_held = Pad_script_pressed = player->key_turn_right | player->key_jump;
        player->script_no++;
    case 21:
        player->script_step++;
        break;
    }
    if ((s8)player->script_step > 0xA) {
        *(s32 *)&player->script_no = 0;
        shot->scene_step++;
    }
}

extern s32 Sce_camera_target_x;
extern s32 Sce_camera_target_y;
extern s32 Sce_camera_target_z;
extern s32 Sce_camera_heading;
extern s32 Sce_camera_pitch;
extern s32 Sce_camera_distance;

/* Break scene step 2: once the break steps reach 4, takes the camera over, looking 0x12C above the
 * shot from 0x600 off its heading. */
void Shot22_scene_camera_start(SHOT22_WORK *shot) {
    if (shot->break_step >= 4) {
        Sce_camera_start(0, 0, 0);
        Sce_camera_target_x = shot->x << 16;
        Sce_camera_target_y = ((s16)*(u16 *)&shot->y - 0x12C) << 16;
        Sce_camera_target_z = (s16)*(u16 *)&shot->z << 16;
        Sce_camera_heading = ((s16)*(u16 *)&shot->heading + 0x600) << 16;
        Sce_camera_pitch = 0x1000000;
        Sce_camera_distance = 0x3000000;
        shot->scene_step++;
    }
}

/* When the wait at byte 0xD runs out, makes one effect: mode 0 a puff 100 toward the player on x and z
 * (again after 2 frames), else effect 0x0B above the shot (again after 8). */
void Shot22_effect_try(SHOT22_WORK *arg, s32 mode) {
    PLAYER_WORK *player = (u8 *)&Player_work;
    s8 wait = ((u8 *)arg)[0xD];
    EFFECT_WORK *effect;

    if (wait != 0) {
        ((u8 *)arg)[0xD] = wait - 1;
    } else {
        effect = Effect_alloc();
        if (effect != NULL) {
            if ((u8)mode == 0) {
                s16 dx = cameraX80118090 - arg->x;
                s16 dz;

                if (dx >> 4) {
                    if (dx < 0) {
                        dx = -100;
                    } else {
                        dx = 100;
                    }
                }
                dz = player->z - arg->z;
                if (dz >> 4) {
                    if (dz < 0) {
                        dz = -100;
                    } else {
                        dz = 100;
                    }
                }
                effect->flags = 3;
                effect->kind = 0x83;
                effect->variant = 0;
                effect->x = (u16)arg->x + dx;
                effect->y = (u16)arg->y - 0x50;
                effect->z = (u16)arg->z + dz;
                ((u8 *)arg)[0xD] = 2;
            } else {
                effect->flags = 1;
                effect->kind = 0xB;
                effect->variant = 3;
                effect->xC = 0;
                effect->xD = 0;
                effect->xE = 0x14;
                effect->xF = 8;
                effect->x = (u16)arg->x;
                effect->y = (u16)arg->y - 0x50;
                effect->z = (u16)arg->z - 0x28;
                effect->act = 4;
                ((u8 *)arg)[0xD] = 8;
            }
        }
    }
}
#undef actor

void Obj_mover_add(void *);
extern s32 (*Shot2E_mode_tbl[])();

/* Entry of shot kind 0x2E, the stage's copy of the weapon 2 shot: runs the mode, then queues the test
 * against solid objects. */
void Shot2E_main(SHOT_WORK *shot) {
    Shot2E_mode_tbl[shot->mode]();
    Obj_mover_add(shot);
}

s32 Shot2E_hit_add(void *arg);
void Shot2E_effect_spawn(void *arg, s32 variant);
void ApplyMatrix(void *, void *, void *);
extern s8 Player_weapon2_repeat_level, Player_weapon2_special_level;
extern u8 Shot2E_body_box[];
void Homing_slot_free(s32);
s32 Weapon_range_get(void *, s32);
s32 Camera_aim_pitch(void);

typedef struct { s16 x, y, z, pad; } Vec16_80126990;
typedef struct { s32 x, y, z, pad; } Vec32_80126990;
typedef struct { u16 lo; s16 hi; } Halves_80126990;

typedef struct {
    u8 flags, x1, kind, opts;
    u8 pad4[2];
    u8 enable;
    u8 pad7;
    u8 routine;
    u8 pad9[2];
    u8 range_timer;
    u8 padC;
    s8 aim;
    u8 padE[6];
    Vec16_80126990 pos;
    Vec32_80126990 fixed;
    Vec16_80126990 prevPos;
    Vec32_80126990 prevFixed;
    s16 speedX, speedY, speedZ;
    u8 pad4A[2];
    s16 accelX, accelY, accelZ;
    u8 pad52[0x64 - 0x52];
    u16 yaw, pitch;
    u8 pad68[0x78 - 0x68];
    u8 *body_box;
    s16 solid_hit;
    u8 pad7E[0x8C - 0x7E];
    u8 matrix[0x20];
    s16 drawX, drawY, drawZ;
    u8 padB2[2];
    u32 color;
    u8 padB8[0xC4 - 0xB8];
    s32 hit_word, hit_state;
} Shot_80126990;

/* Turns the aim a little off, by a random even number on each of two axes. */
#define SPREAD_80126990(mask, half) \
    rot.x += ((rand() & (mask)) - (half)) * 2; \
    rot.y += ((rand() & (mask)) - (half)) * 2

/* Mode 0. With bit 0x40 of the variant clear the shot is the player's (aiming pitch; faster from
 * weapon 2's repeat level 3; spread by its special level), else it keeps its own pitch, has a set
 * spread and starts 1.75 frames ahead. Sets the box and the life from the distance level, then the
 * first effect and attack and sound 0x120.
 * The `case 2` beside `default` and the order of the first five statements and of the three stores
 * into `dir` are there for the match. */
void Shot2E_init(Shot_80126990 *shot) {
    Vec16_80126990 rot;
    Vec32_80126990 dir;
    u8 *matrix;

    shot->flags |= 6;
    shot->hit_word = 0;
    shot->hit_state = 0;
    shot->body_box = Shot2E_body_box;
    shot->enable |= 0x20;
    if (shot->opts & 0x40) {
        rot.x = shot->pitch;
    } else {
        Homing_slot_free(shot->aim);
        rot.x = Camera_aim_pitch();
    }
    rot.y = shot->yaw & 0xFFF;
    rot.z = 0;
    if (shot->opts & 0x40) {
        SPREAD_80126990(7, 4);
    } else {
        switch (Player_weapon2_special_level) {
        case 0:
            SPREAD_80126990(3, 2);
            break;
        case 1:
            SPREAD_80126990(7, 4);
            break;
        case 2:
        default:
            SPREAD_80126990(0xF, 8);
            break;
        }
    }
    matrix = shot->matrix;
    RotMatrixYXZ(&rot, matrix);
    dir.y = 0x1000;
    dir.z = 0x1000;
    dir.x = 0x1000;
    ScaleMatrix(matrix, (s32 *)&dir);
    rot.x = 0;
    rot.y = 0;
    rot.z = -0x1000;
    ApplyMatrix(matrix, &rot, &dir);
    if (!(shot->opts & 0x40) && Player_weapon2_repeat_level >= 3) {
        shot->speedX = (u32)(dir.x * 15) >> 1;
        shot->speedY = (u32)(dir.y * 15) >> 1;
        shot->speedZ = (u32)(dir.z * 15) >> 1;
    } else {
        shot->speedX = (u32)(dir.x * 25) >> 2;
        shot->speedY = (u32)(dir.y * 25) >> 2;
        shot->speedZ = (u32)(dir.z * 25) >> 2;
    }
    shot->accelX = 0;
    shot->accelY = 0;
    shot->accelZ = 0;
    shot->solid_hit = 0;
    if (shot->opts & 0x40) {
        shot->fixed.x += shot->speedX * 0x1C0;
        shot->fixed.y += shot->speedY * 0x1C0;
        shot->fixed.z += shot->speedZ * 0x1C0;
    }
    shot->drawX = shot->pos.x = ((Halves_80126990 *)&shot->fixed.x)->hi;
    shot->drawY = shot->pos.y = ((Halves_80126990 *)&shot->fixed.y)->hi;
    shot->drawZ = shot->pos.z = ((Halves_80126990 *)&shot->fixed.z)->hi;
    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    shot->color = 0x02808080;
    shot->kind = 0x82;
    Obj_model_set((s32)shot, 0);
    shot->kind = 0x2E;
    shot->range_timer = Weapon_range_get(&Player_work, 2);
    shot->routine++;
    Shot2E_effect_spawn(shot, 0);
    Shot2E_hit_add(shot);
    Sound_call2(0x120, (s16 *)&shot->pos);
}
#undef SPREAD_80126990

s32 Shot_hit_check(void *, s32);
s32 Shot2E_hit_add(void *);
void Shot2E_effect_spawn(void *arg, s32 variant);

/* Mode 1: frees the shot with an effect on a hit or a touch with a solid object. Else counts down the
 * life at 0xB (freed without effect at 0), moves and adds its attack. Variant bit 0x40 means it is
 * from the shot pool and not the player's. */
void Shot2E_play(SHOT2E_WORK *shot) {
    u8 life;

    if (Shot_hit_check(shot, 0) || shot->solid_hit != 0) {
        if (shot->variant & 0x40) {
            Shot_free((void *)shot);
        } else {
            Pl_shot_free((void *)shot);
        }
        Shot2E_effect_spawn(shot, 1);
        return;
    }
    *(ActorFixed *)&shot->prev_x_fixed = *(ActorFixed *)&shot->x_fixed;
    *(ActorVector *)&shot->prev_x = *(ActorVector *)&shot->x;
    life = shot->range_timer;
    shot->range_timer = life + 0xFF;
    if (life != 0) {
        shot->x_fixed += shot->speed_x << 8;
        shot->y_fixed += shot->speed_y << 8;
        shot->z_fixed += shot->speed_z << 8;
        shot->draw_x = shot->x = ((u16 *)&shot->x_fixed)[1];
        shot->draw_y = shot->y = ((u16 *)&shot->y_fixed)[1];
        shot->draw_z = shot->z = ((u16 *)&shot->z_fixed)[1];
    } else {
        if (shot->variant & 0x40) {
            Shot_free((void *)shot);
        } else {
            Pl_shot_free((void *)shot);
        }
        return;
    }
    Shot2E_hit_add(shot);
}

extern s8 Player_weapon_left_no;
s32 Weapon_attack_get(void *, s32);
void Hit_capsule_add(void *, s32, void *, s32, s32, s32, s32, void *, s32, s32, s32);
typedef struct { s16 x, y, z, pad; } Vec_80126F10;

/* Adds the shot's attack for this frame: a capsule of radius 0x20 from the place to the point as far
 * ahead as the last place is behind, with weapon 2's attack
 * (0x1000 while player byte 0x171 is 0). Variant bit 0x40 uses its own value and
 * mask. */
s32 Shot2E_hit_add(void *arg) {
    Vec_80126F10 ahead;
    s32 attack = Weapon_attack_get(&Player_work, 2);

    ahead.x = *(s16 *)(((u8 *)arg) + 0x14) * 2 - *(u16 *)(((u8 *)arg) + 0x2C);
    ahead.y = *(s16 *)(((u8 *)arg) + 0x16) * 2 - *(u16 *)(((u8 *)arg) + 0x2E);
    ahead.z = *(s16 *)(((u8 *)arg) + 0x18) * 2 - *(u16 *)(((u8 *)arg) + 0x30);
    if (Player_weapon_left_no == 0) {
        attack = 0x1000;
    }
    if (((u8 *)arg)[3] & 0x40) {
        attack = 0x8000005;
        Hit_capsule_add(&ahead, 0x20, ((u8 *)arg) + 0x14, 0x20, 0x200, 0xA000, ((u8 *)arg)[1], ((u8 *)arg) + 0xC4, attack, 0, 0x80);
    } else if (*(s8 *)(((u8 *)arg) + 0xC) != 0) {
        Hit_capsule_add(&ahead, 0x20, ((u8 *)arg) + 0x14, 0x20, 0x200, 0x6000, ((u8 *)arg)[1], ((u8 *)arg) + 0xC4, attack | 0x8000000, 0, 0x80);
    } else {
        Hit_capsule_add(&ahead, 0x20, ((u8 *)arg) + 0x14, 0x20, 0x200, 0x4000, ((u8 *)arg)[1], ((u8 *)arg) + 0xC4, attack | 0x8000000, 0, 0x80);
    }
}

typedef struct {
    u8 state, pad1, kind, variant;
    u8 pad4[0x10];
    s16 x, y, z, pad1A;
    s16 startX, startY, startZ, pad22;
    u8 pad24[0xC];
    s16 childX, childY, childZ, pad36;
    u8 pad38[8];
    s32 angle;
    s16 speedX, speedY, speedZ, pad4A;
    u8 pad4C[0x18];
    s16 heading;
} Actor_80127054;

/* Makes effect 0x85 at the shot with its speed and a side angle (heading plus or minus a quarter turn,
 * or none) chosen by the variant. `variant` passed in is 0 at firing and 1 at a hit. */
void Shot2E_effect_spawn(void *arg, s32 variant) {
#define actor ((Actor_80127054 *)arg)
    Actor_80127054 *child = ((void *(*)(void))Effect_alloc)();

    if (child != NULL) {
        child->state = 1;
        child->kind = 0x85;
        child->startX = actor->x;
        child->startY = actor->y;
        child->startZ = actor->z;
        child->childX = actor->speedX;
        child->childY = actor->speedY;
        child->childZ = actor->speedZ;
        if (actor->variant == 0x40) {
            child->angle = (actor->heading + 0x400) & 0xFFF;
            child->variant = variant + 0x10;
        } else if (actor->variant == 0x41) {
            child->angle = (actor->heading - 0x400) & 0xFFF;
            child->variant = variant + 0x10;
        } else if (actor->variant == 0x42) {
            child->angle = 0xFFFF;
            child->variant = variant + 0x10;
        } else {
            child->angle = (actor->heading + 0x400) & 0xFFF;
            child->variant = variant;
        }
    }
}
#undef actor

/* Entry: runs the mode routine. */
void Eve_work00_main(EVE_OBJ_WORK *obj) {
    Eve_work00_mode_tbl[obj->mode](obj);
}

#include "stage_event_tables.h"

/* Mode 0 of event work 0x00: finds model 0x50000 (closes itself if it is not loaded), keeps
 * the word at 0x24 of its two records at 0x18 and 0x1C for the play routine, and goes to
 * mode 1. */
void Eve_work00_init(EventTableWork *work) {
    extern s32 Eve_work00_first_record;
    extern s32 Eve_work00_second_record;
    s32 Model_find(s32);
    void Close_EVE_WORK(void *work);
    EventResource *res;

    res = (EventResource *)Model_find(0x50000);
    if (res == NULL) {
        Close_EVE_WORK(work);
        return;
    }
    res = (EventResource *)((u32)res & 0xFFFFFF);
    work->step++;
    Eve_work00_first_record = (s32)res->first;
    Eve_work00_second_record = (s32)res->second;
    work->firstData = res->first->data;
    work->secondData = res->second->data;
}

/* Mode 1: slides the texture coordinates in the two kept blocks one texel along u each
 * frame, starting again 64 texels back, and writes the same pair to four places in each
 * (probably the four faces of a scrolling surface). */
void Eve_work00_play(u8 *work)
{
    s32 i;
    u32 *prim;
    u32 first;
    u32 second;

    for (i = 0; i < 2; i++) {
        prim = ((u32 **)(work + 0x1C))[i];
        first = prim[0];
        second = prim[1];
        first += 0x10001;
        second += 0x10001;
        if (first > 0xC0C0FEBF) {
            first = 0xC080FE80;
            second = 0xC0BFFEBF;
        }
        prim[0] = first;
        prim[1] = second;
        prim[2] = first;
        prim[3] = second;
        prim[4] = first;
        prim[5] = second;
        prim[6] = first;
        prim[7] = second;
    }
}

/* Does nothing. */
void Eve_work00_mode2(EVE_WORK *work) {
}

/* Does nothing. */
void Eve_work00_mode3(EVE_WORK *work) {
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

/* Entry: runs the mode routine. */
void Small_obj0E_main(SMALL_OBJ_WORK *obj) {
    Small_obj0E_mode_tbl[obj->mode](obj);
}

/* Mode 0 of small object 0x0E: identity matrix at 1/8 size, sets the model and goes to mode 1. */
void Small_obj0E_init(SMALL_OBJ0E_WORK *obj) {
    s32 scale[4];

    obj->flags |= 6;
    obj->rotation[0] = 0x1000;
    obj->rotation[1] = 0;
    obj->rotation[2] = 0x1000;
    obj->rotation[3] = 0;
    obj->rotation[4] = 0x1000;
    obj->matrix_x = 0;
    obj->matrix_y = 0;
    obj->matrix_z = 0;
    scale[0] = scale[1] = scale[2] = 0x200;
    ScaleMatrix(obj->rotation, scale);
    Obj_model_set((s32)obj, 0);
    obj->color = 0x808080;
    obj->mode++;
}

/* Mode 1: adds the object to the frame's solid objects. It does not move. */
void Small_obj0E_play(void *obj) {
    Obj_solid_add(obj, 0x7, 0, 0);
}

/* Entry: runs the mode routine. */
void Small_obj0F_main(SMALL_OBJ_WORK *obj) {
    Small_obj0F_mode_tbl[obj->mode](obj);
}

extern s32 Small_obj0F_scale[];
extern s32 Small_obj0F_scale_y;
extern s32 Small_obj0F_scale_z;
extern s16 Small_obj0F_angle;

/* Mode 0 of small object 0x0F: waits until something sets byte 0xF, then sets a matrix at 1/4 size and
 * the model, angle 0, and goes to mode 1 with 16 frames to count. */
void Small_obj0F_init(SMALL_OBJ_WORK *obj) {
    if ((s8)obj->xF != 0) {
        s32 *matrix = (s32 *)(&obj->rotation[0]);
        matrix[0] = 0x1000;
        matrix[2] = 0x1000;
        matrix[4] = 0x1000;
        matrix[1] = 0;
        matrix[3] = 0;
        matrix[5] = 0;
        matrix[6] = 0;
        matrix[7] = 0;
        obj->flags |= 6;
        Small_obj0F_scale[0] = Small_obj0F_scale_y = Small_obj0F_scale_z = 0x400;
        ScaleMatrix(matrix, Small_obj0F_scale);
        Obj_model_set((s32)obj, 0);
        Small_obj0F_angle = 0;
        obj->color = 0x808080;
        obj->xE = 0x10;
        obj->xF = 0;
        obj->act = 0;
        obj->mode++;
    }
}

/* Mode 1: turns a quarter turn about the X axis over 16 frames, waits for byte 0xF to be set again,
 * turns back over 8 frames and goes to mode 2. */
void Small_obj0F_play(SMALL_OBJ_WORK *obj) {
    s32 *matrix;

    switch (obj->act) {
    case 0:
        if ((s8)obj->xE != 0) {
            ((s8)obj->xE)--;
            Small_obj0F_angle -= 0x40;
        } else {
            obj->act = 1;
        }
        break;
    case 1:
        if ((s8)obj->xF != 0) {
            obj->act = 2;
            obj->xE = 8;
            obj->xF = 0;
        }
        break;
    case 2:
        if ((s8)obj->xE != 0) {
            ((s8)obj->xE)--;
            Small_obj0F_angle += 0x80;
        } else {
            obj->mode++;
        }
        break;
    }
    matrix = (s32 *)(&obj->rotation[0]);
    matrix[0] = 0x1000;
    matrix[1] = 0;
    matrix[2] = 0x1000;
    matrix[3] = 0;
    matrix[4] = 0x1000;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    func_8007BAC8(Small_obj0F_angle, matrix);
    ScaleMatrix(matrix, Small_obj0F_scale);
}

/* Mode 2: frees the small object. */
void Small_obj0F_free(void *obj) {
    Small_obj_free(obj);
}

extern s32 (*Small_obj18_mode_tbl[])();

/* Vending machine (small object 0x18): joins the test against solid objects, runs the routine for byte 8 and
   adds a hit sphere 0x50 above its position, then clears the hit word the next frame reads. */
void Small_obj18_main(UpdateActor *machine) {
    ActorVector spherePos;

    Obj_solid_add(machine, 7, 0, 0);
    Small_obj18_mode_tbl[machine->routine](machine);
    spherePos = *(ActorVector *)&machine->prevFixed.y;
    spherePos.y -= 0x50;
    Hit_sphere_add(&spherePos, 0x64, 0, 0x8000, machine->x1, machine->pad48, 0x04000000, 0, 0x80);
    *(s32 *)machine->pad48 = 0;
}

extern u16 Game_stage_no;
extern u8 Small_obj18_examine_box[];
/* Sets up the vending machine, turned by the low two bits of byte 3. In stage 5 area 1 it applies the three story
   flags of this machine (byte 0xD): 0x681 gone, 0x682 broken (model variant + 4, bit 2 of byte 0xC),
   0x683 sold out (bit 1 of byte 0xC). */
void Small_obj18_init(SMALL_OBJ18_WORK *machine) {
    s32 unused[4];
    s8 slot;

    machine->flags |= 6;
    Obj_model_set((s32) machine, (s32) (&machine->variant));
    machine->rotation[0] = 0x1000;
    machine->rotation[1] = 0;
    machine->rotation[2] = 0x1000;
    machine->rotation[3] = 0;
    machine->rotation[4] = 0x1000;
    machine->matrix_x = 0;
    machine->matrix_y = 0;
    machine->matrix_z = 0;
    RotMatrixY((machine->variant & 3) << 0xA, machine->rotation);
    machine->color = 0x808080;
    machine->examine_box = Small_obj18_examine_box;
    machine->hit_word = 0;
    machine->unk_4C = 0;
    machine->act = 0;
    machine->step = 0;
    machine->state_bits = 0;
    machine->xF = 0x28;
    machine->mode++;
    if (Game_stage_no == 0x105) {
        slot = machine->machine_no;
        if (Sce_flag_test(slot * 4 + 0x681) != 0) {
            Small_obj_free(machine);
        } else if (Sce_flag_test(slot * 4 + 0x682) != 0) {
            machine->state_bits |= 2;
            machine->variant += 4;
            Obj_model_set((s32) machine, (s32) (&machine->variant));
        } else if (Sce_flag_test(slot * 4 + 0x683) != 0) {
            machine->state_bits |= 1;
        }
    }
}

s32 Small_obj18_examine_try(void *);

/* While the player and the machine face each other: being examined starts the action for its state, and a hit with
   bit 0x20000000 starts action 3 (struck). A hit with the sign bit set blows it up at once, from any side. */
void Small_obj18_play(SMALL_OBJ18_WORK *machine) {
    if (Small_obj18_facing_check(machine, &Player_work) & 0xFF) {
        if (Small_obj18_examine_try(machine) != 0) {
            machine->mode++;
        }
        if (machine->hit_word & 0x20000000) {
            machine->mode++;
            machine->act = 3;
            machine->step = 0;
        }
    }
    if (machine->hit_word < 0) {
        machine->state_bits |= 8;
        machine->act = 3;
        machine->step = 0x1E;
        machine->mode++;
    }
}

/* Runs the routine for the action byte. */
void Small_obj18_mode2(SMALL_OBJ_WORK *obj) {
    Small_obj18_mode2_act_tbl[obj->act](obj);
}

extern s8 Player_action_step;
extern s32 Moji_script_tbl[];
void MojiTaskExec(s32, s32, s32);
void MojiTaskKill(void);

/* Actions 0 and 1: the player examines a machine that cannot be used. Shows the message in byte 0xB and lets the
   player go when the camera is still. A player in action 0xB or 0xC (flinch or knockdown) closes the text. */
void Small_obj18_act_message(SMALL_OBJ18_WORK *machine) {
    PLAYER_WORK *player = (u8 *)&Player_work;
    u8 step = machine->step;

    switch (step) {
    case 0:
        Player_action = 0x10;
        Player_action_step = 0;
        machine->step++;
        break;
    case 1:
        MojiTaskExec(0, Moji_script_tbl[machine->message_no], -1);
        machine->step++;
        break;
    case 2:
        if (!(*(u32 *)Moji_flag & 0x8000000)) {
            machine->step = step + 1;
        }
        break;
    case 3:
        if (Camera_in_move() == 0) {
            Player_examine_obj = 0;
            Player_action = 0;
            Player_action_step = 0;
            machine->mode = 1;
            machine->act = 0;
            machine->step = 0;
        }
        break;
    }
    if ((u8)(player->act - 0xB) < 2) {
        MojiTaskKill();
        player->examine_obj = 0;
        machine->mode = 1;
        machine->act = 0;
        machine->step = 0;
    }
}

extern s32 Vending_drink_msg_script, Drink_msg_script, Vending_dots_script, Life_restore_done_msg_script;
extern s32 Vending_no_money_script;
void Pl_life_add(s32, s32);
void Small_obj18_flag_set(s32, s32);
s32 Game_money_short_check();
s32 Game_money_add();

typedef struct {
    u8 pad0[8];
    u8 routine, stage, step, message, flags, slot;
    s8 timer;
    u8 padF[0x29];
    s16 pos[4];
} Actor_801280A8;
typedef struct {
    u8 pad0[9];
    u8 stage, step;
    u8 padB[0x9C];
    s8 signal;
    u8 padA8[8];
    s16 room;
    u8 padB2[0x184 - 0xB2];
    s32 talk;
} Player_801280A8;
#define MOJI_BUSY_801280A8 (*(s32 *)&Moji_flag & 0x8000000)

/* Action 2: buying a drink. Asks; on yes takes 10 zenny (or says there is not enough), plays the player's
   drinking poses and the messages, restores full life and marks the machine sold out. A flinch or knockdown of
   the player ends it. */
void Small_obj18_act_buy(void *machineArg) {
    extern s32 Moji_script_tbl[];
    Actor_801280A8 *machine = machineArg;
    Player_801280A8 *player = (Player_801280A8 *)&Player_work;

    switch (machine->step) {
    case 0:
        player->stage = 0x10;
        player->step = 0;
        machine->step++;
        break;
    case 1:
        ((void (*)(s32, s32, s32))MojiTaskExec)(0, Moji_script_tbl[machine->message], -1);
        machine->step++;
        break;
    case 2:
        if (!MOJI_BUSY_801280A8) {
            if ((*(s32 *)&Moji_flag & 0xFF) == 0) {
                machine->step++;
            } else {
                machine->step = 0x14;
            }
        }
        break;
    case 3:
        if (((s32 (*)(s32))Game_money_short_check)(-0xA) < 0) {
            ((void (*)(s32, s32, s32))MojiTaskExec)(0, *(s32 *)&Vending_no_money_script, -1);
            machine->step = 0x14;
        } else {
            ((void (*)(s32, s32, s32))Game_money_add)(-0xA, 0, 0);
            machine->timer = 0x10;
            machine->step++;
        }
        break;
    case 4:
        player->stage = 0x11;
        player->step = 0;
        machine->step++;
        break;
    case 5:
        if (player->signal < 0) {
            machine->timer = 0x10;
            machine->step++;
        }
        break;
    case 6:
        if (machine->timer != 0) {
            machine->timer--;
        } else {
            ((void (*)(s32, void *))Sound_call2)(0x13E, machine->pos);
            machine->timer = 0x10;
            machine->step++;
        }
        break;
    case 7:
        if (machine->timer != 0) {
            machine->timer--;
        } else {
            ((void (*)(s32, s32, s32))MojiTaskExec)(0, *(s32 *)&Vending_drink_msg_script, -1);
            machine->step++;
        }
        break;
    case 8:
        if (!MOJI_BUSY_801280A8) {
            player->stage = 0x14;
            player->step = 0;
            ((void (*)(s32, s32, s32))MojiTaskExec)(0, *(s32 *)&Drink_msg_script, -1);
            ((void (*)(s32, void *))Sound_call2)(0x13F, machine->pos);
            ((void (*)(s32, s32))Pl_life_add)(player->room, 0);
            machine->flags |= 1;
            ((void (*)(s32, s32))Small_obj18_flag_set)(machine->slot, 2);
            machine->step++;
        }
        break;
    case 9:
        if (player->signal < 0) {
            machine->step++;
        }
        break;
    case 10:
        if (!MOJI_BUSY_801280A8) {
            ((void (*)(s32, s32, s32))MojiTaskExec)(0, *(s32 *)&Life_restore_done_msg_script, -1);
            player->stage = 0x13;
            player->step = 0;
            machine->step++;
        }
        break;
    case 11:
        if (!MOJI_BUSY_801280A8 && player->signal < 0) {
            machine->step = 0x14;
        }
        break;
    case 20:
        if (!MOJI_BUSY_801280A8) {
            machine->step++;
        }
        break;
    case 21:
        if (((s32 (*)(void))Camera_in_move)() == 0) {
            player->stage = 0;
            player->step = 0;
            player->talk = 0;
            machine->routine = 1;
            machine->stage = 0;
            machine->step = 0;
        }
        break;
    }
    if (player->stage == 0xB || player->stage == 0xC) {
        ((void (*)(void))MojiTaskKill)();
        player->talk = 0;
        machine->routine = 1;
        machine->stage = 0;
        machine->step = 0;
    }
}
#undef MOJI_BUSY_801280A8

void Small_obj_free(void *);
void Small_obj18_destroy_count(void);
extern s32 Vending_drink_msg_script, Drink_msg_script, Vending_dots_script, Life_restore_done_msg_script;
s32 Pl_arm_busy_check(void *);
void Pl_life_add(s32, s32);
void Small_obj18_flag_set(s32, s32);

typedef struct { s16 x, y, z, pad; } Vec16_801283B0;
typedef struct { s16 x, z; } Offset_801283B0;
extern Offset_801283B0 Small_obj18_blast_offset_tbl[];

typedef struct {
    s8 active;
    u8 x1, kind, sub;
    u8 pad4[5];
    u8 x9;
    u8 padA[2];
    u8 xC, xD, xE, xF;
    u8 pad10[0x1C - 0x10];
    s16 x, y, z;
    u8 pad22[0x38 - 0x22];
    Vec16_801283B0 pos;
} Effect_801283B0;

typedef struct {
    u8 state, x1, x2, facing;
    u8 pad4[4];
    u8 routine, sub, stage, count, flags, who;
    s8 timer;
    u8 xF;
    u8 pad10[8];
    s32 matrix[8];
    Vec16_801283B0 pos;
    u8 pad40[4];
    Effect_801283B0 *effect;
} Actor_801283B0;

typedef struct {
    u8 pad0[9];
    u8 routine, stage;
    u8 padB[0xA7 - 0xB];
    s8 animEnd;
    u8 padA8[8];
    s16 xB0;
    u8 padB2[0xBD - 0xB2];
    u8 hold;
    u8 padBE[0x184 - 0xBE];
    s32 x184;
} Player_801283B0;

#define TALKING_801283B0 (*(s32 *)Moji_flag & 0x08000000)

/* Action 3: the machine was struck. The player is held. A machine already broken, or one hit with the sign bit,
   blows up (steps 30, 31): a blast, the model hidden and then the record freed. Otherwise one time in two it breaks
   (steps 20 to 24: model variant + 4, eight effects, a line of text) and one time in two it gives a free drink
   (steps 10 to 17: full life). Steps 40 and 41 let the player go. A flinch or knockdown closes the text and ends it.
   Every arm is written out in full, also where arms end alike. The compiler folds the alike ends together, and
   which copy it keeps gives the original's order of the code: writing a shared end once does not. */
void Small_obj18_act_struck(Actor_801283B0 *machine) {
    Player_801283B0 *player = (Player_801283B0 *)&Player_work;
    Effect_801283B0 *effect;

    switch (machine->stage) {
    case 0:
        player->hold |= 0x40;
        if (Pl_arm_busy_check(player) == 0) {
            player->routine = 0x10;
            player->stage = 0;
            machine->stage++;
        }
        break;
    case 1:
        if (machine->flags & 2) {
            machine->stage = 0x1E;
            break;
        }
        if (rand() & 1) {
            Small_obj18_flag_set(machine->who, 1);
            machine->stage = 0x14;
            machine->flags |= 2;
            break;
        }
        machine->timer = 0x10;
        machine->stage = 0xA;
        break;
    case 10:
        if (machine->timer != 0) {
            machine->timer--;
            break;
        }
        Sound_call2(0x13E, (s16 *)&machine->pos);
        machine->timer = 0x10;
        machine->stage++;
        break;
    case 11:
        if (machine->timer != 0) {
            machine->timer--;
            break;
        }
        MojiTaskExec(0, Vending_drink_msg_script, -1);
        machine->stage++;
        break;
    case 12:
        if (!TALKING_801283B0) {
            player->routine = 0x14;
            player->stage = 0;
            MojiTaskExec(0, Drink_msg_script, -1);
            Sound_call2(0x13F, (s16 *)&machine->pos);
            Pl_life_add(player->xB0, 0);
            machine->stage++;
        }
        break;
    case 13:
        if (player->animEnd < 0) {
            machine->stage++;
        }
        break;
    case 14:
        if (!TALKING_801283B0) {
            Sce_karma_add(0);
            machine->stage++;
        }
        break;
    case 15:
        if (!TALKING_801283B0) {
            MojiTaskExec(0, Life_restore_done_msg_script, -1);
            player->routine = 0x13;
            player->stage = 0;
            machine->stage++;
        }
        break;
    case 16:
        if (!TALKING_801283B0 && player->animEnd < 0) {
            player->routine = 0x10;
            player->stage = 0;
            machine->stage++;
        }
        break;
    case 17:
        if (!TALKING_801283B0 && player->animEnd < 0) {
            machine->stage = 0x28;
        }
        break;
    case 20:
        machine->facing += 4;
        Obj_model_set((s32)machine, (s32)&machine->facing);
        machine->matrix[0] = 0x1000;
        machine->matrix[1] = 0;
        machine->matrix[2] = 0x1000;
        machine->matrix[3] = 0;
        machine->matrix[4] = 0x1000;
        machine->matrix[5] = 0;
        machine->matrix[6] = 0;
        machine->matrix[7] = 0;
        RotMatrixY((machine->facing & 3) << 10, machine->matrix);
        machine->count = 0;
        machine->stage++;
        Sound_call2(0xA4, (s16 *)&machine->pos);
        break;
    case 21:
        effect = (Effect_801283B0 *)Effect_alloc();
        if (effect == NULL) {
            break;
        }
        effect->active = 1;
        effect->kind = 0xB;
        effect->sub = 3;
        effect->xE = 0x14;
        effect->xC = 0;
        effect->xD = 0;
        effect->xF = 8;
        effect->x = machine->pos.x + Small_obj18_blast_offset_tbl[machine->facing & 3].x;
        effect->y = machine->pos.y - 0xC8;
        effect->z = machine->pos.z;
        effect->x9 = 4;
        machine->timer = 2;
        machine->stage++;
        break;
    case 22:
        if (machine->timer != 0) {
            machine->timer--;
            break;
        }
        if (machine->count < 8) {
            machine->stage--;
            machine->count++;
            break;
        }
        machine->count = 0;
        machine->stage++;
        break;
    case 23:
        MojiTaskExec(0, Vending_dots_script, -1);
        machine->stage++;
        break;
    case 24:
        if (!TALKING_801283B0) {
            machine->stage = 0x28;
        }
        break;
    case 30:
        effect = (Effect_801283B0 *)Effect_alloc();
        if (effect == NULL) {
            break;
        }
        effect->active = 5;
        effect->kind = 0x80;
        effect->sub = 0x41;
        effect->pos = machine->pos;
        effect->pos.y = machine->pos.y - 0x64;
        machine->effect = effect;
        machine->state &= 0xFD;
        if (!(machine->flags & 8)) {
            Small_obj18_destroy_count();
        }
        Sce_karma_add(1);
        machine->flags |= 4;
        Small_obj18_flag_set(machine->who, 0);
        machine->stage++;
        break;
    case 31:
        effect = machine->effect;
        if (effect->active == 0) {
            machine->stage = 0x28;
        }
        break;
    case 40:
        if (Camera_in_move() == 0) {
            if (!(machine->flags & 8)) {
                player->routine = 0x10;
                player->stage = 2;
                player->x184 = 0;
                player->hold &= 0xBF;
            }
            machine->stage++;
        }
        break;
    case 41:
        machine->routine = 1;
        machine->sub = 0;
        machine->stage = 0;
        if (machine->flags & 4) {
            Small_obj_free(machine);
        }
        break;
    }
    if (player->routine == 0xB || player->routine == 0xC) {
        MojiTaskKill();
        player->x184 = 0;
        player->hold &= 0xBF;
        machine->routine = 1;
        machine->sub = 0;
        machine->stage = 0;
        if (machine->flags & 4) {
            Small_obj_free(machine);
        }
    }
}
#undef TALKING_801283B0

s32 Vec_facing_check(void *, s32, s32, void *, s32, s32);

/* True when the machine and the player face each other (window 0x1FF each way); the machine's side comes from the
   low two bits of byte 3. */
s32 Small_obj18_facing_check(SMALL_OBJ18_WORK *machine, PLAYER_WORK *player) {
    return Vec_facing_check(&machine->x, ((machine->variant << 0xA) - 0x400) & 0xC00, 0x1FF, &player->x, (s32) player->heading, 0x1FF) & 0xFF;
}

#define actor ((u8 *)arg)
/* When the player examines this machine: picks the action and message by byte 0xC (broken, sold out, or for sale)
   and returns 1. */
s32 Small_obj18_examine_try(void *arg) {
    u8 flags;
    s32 state;

    if (*(void **)&Player_examine_obj == arg) {
        flags = actor[0xC];
        if (flags & 2) {
            actor[9] = 0;
            state = 0xCB;
        } else if (flags & 1) {
            actor[9] = 1;
            state = 0xCA;
        } else {
            actor[9] = 2;
            state = 0xCC;
        }
        actor[0xB] = state;
        return 1;
    }
    return 0;
}
#undef actor

void Sce_flag_pick_2E0(s32);
/* Counts destroyed machines in story flags 0x220 (low bit) and 0x221 (high bit). On the fourth the count
 * goes back to 0 and flag 0x2E0 is picked from the set 0x2E0 to 0x2EB. */
void Small_obj18_destroy_count(void) {
    if (Sce_flag_test(0x220) != 0 && Sce_flag_test(0x221) != 0) {
        Sce_flag_off(0x220);
        Sce_flag_off(0x221);
        Sce_flag_pick_2E0(0x2E0);
    } else if (Sce_flag_test(0x220) == 0 && Sce_flag_test(0x221) != 0) {
        Sce_flag_on(0x220);
    } else if (Sce_flag_test(0x220) != 0 && Sce_flag_test(0x221) == 0) {
        Sce_flag_off(0x220);
        Sce_flag_on(0x221);
    } else {
        Sce_flag_on(0x220);
    }
}

/* In stage 5 area 1, turns on one story flag of a machine: the first argument is the machine's number, the second
   is 0 for gone, 1 for broken, 2 for sold out. */
void Small_obj18_flag_set(s32 machineNo, s32 which) {
    s32 bit;

    if (Game_stage_no == 0x105) {
        bit = (u8)machineNo * 4;
        bit += 0x681;
        Sce_flag_on(bit + (u8)which);
    }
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
        actor->need_flag = param;
    }
    Obj_model_set((s32) actor, (s32) (&actor->variant));
    actor->rotation[0] = 0x1000;
    actor->rotation[1] = 0;
    actor->rotation[2] = 0x1000;
    actor->rotation[3] = 0;
    actor->rotation[4] = 0x1000;
    actor->matrix_x = 0;
    actor->matrix_y = 0;
    actor->matrix_z = 0;
    RotMatrixY(actor->yaw_steps << 6, actor->rotation);
    actor->color = 0x808080;
    actor->examine_box = Small_obj19_examine_box;
    actor->hit_word = 0;
    actor->unk_4C = 0;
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

void Small_obj_free(void *);

/* Destroyed: leaves effect 0x80 variant 0x41 0x28 above and frees itself. */
void Small_obj19_break(SMALL_OBJ19_WORK *obj) {
    EFFECT80_WORK *effect = Effect_alloc();

    if (effect != NULL) {
        effect->flags = 5;
        effect->kind = 0x80;
        effect->variant = 0x41;
        *(ActorVector *)&effect->pos_x = *(ActorVector *)&obj->x;
        effect->pos_y = (u16)obj->y - 0x28;
        Small_obj_free(obj);
    }
}

/* Runs the routine for the action byte. */
void Small_obj19_v0_run(SMALL_OBJ19_WORK *obj) {
    Small_obj19_act_tbl[obj->act](obj);
}

void Small_obj19_top_spawn(SMALL_OBJ19_WORK *arg0);
s32 Small_obj19_contents_check(SMALL_OBJ19_WORK *);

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

    switch (obj->step) {
    case 0:
        if (((SMALL_OBJ19_WORK *)obj)->contents != 1) {
            Sound_call2(0x13C, (u8 *)obj + 0x38);
        }
        ((SMALL_OBJ19_WORK *)obj)->yaw_steps = (obj->count + 0x10) & 0x3F;
        obj->step++;
        /* fall through */
    case 1:
        obj->step++;
        /* fall through */
    case 2:
        if (((SMALL_OBJ19_WORK *)obj)->yaw_steps != obj->count) {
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
        } else if (obj->step == 2) {
            obj->step++;
        }
        break;
    case 3:
        if (((SMALL_OBJ19_WORK *)obj)->contents == 1 && ((SMALL_OBJ19_WORK *)obj)->contents_no != -1) {
            Talk_start((u8 *)obj + 0x38, 2, 0, ((SMALL_OBJ19_WORK *)obj)->contents_no);
        }
        obj->step++;
        break;
    case 4:
        if (!(*(s32 *)Moji_flag & 0x08000000)) {
            obj->act = 0;
            obj->step = 0;
            ((SMALL_OBJ19_WORK *)obj)->hit_word = 0;
        }
        break;
    }
}

u8 *Small_obj_alloc(void);

/* The top flies off: makes a second object (variant 2) 0x50 above that points
   back to this one, changes this one to variant 1 and loads both models. */
void Small_obj19_top_spawn(SMALL_OBJ19_WORK *obj) {
    SMALL_OBJ19_WORK *self = obj;
    SMALL_OBJ19_TOP_WORK *top = Small_obj_alloc();

    if (top != NULL) {
        top->flags = self->flags;
        top->variant = 2;
        top->kind = self->kind;
        *(ActorVector *)&top->x = *(ActorVector *)&self->x;
        top->y = (u16)self->y - 0x50;
        top->act = 0;
        top->xB = 0;
        top->bottom_object = self;
        Obj_model_set((s32)top, (s32)(&top->variant));
        self->variant = 1;
        Obj_model_set((s32)self, (s32)(&self->variant));
        self->rotation[0] = 0x1000;
        self->rotation[1] = 0;
        self->rotation[2] = 0x1000;
        self->rotation[3] = 0;
        self->rotation[4] = 0x1000;
        self->matrix_x = 0;
        self->matrix_y = 0;
        self->matrix_z = 0;
        RotMatrixY(((signed char *)self)[0xF] << 6, self->rotation);
        self->act = 0;
    }
}

typedef struct { u8 pad0[0xB]; u8 facing; u8 padC[0xC]; s32 m[5]; s32 t[3]; } Actor_80109754;

/* Variant 1, the container without its top: rebuilds its matrix from byte
   0xB, a tilt from a table and a turn of 0x40 for each count. The flying top
   advances the count. */
void Small_obj19_open_move(void *obj) {
    Actor_80109754 *self = obj;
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

    switch (top->act) {
    case 0:
        top->fallSpeed = 0x200000;
        top->act = 1;
        top->height.fixed = top->y << 16;
        /* fallthrough */
    case 1:
        if ((box->xC & 0xFFFF00) == 0x100100) {
            Small_obj19_actor_spawn(box);
        }
        top->act++;
        /* fallthrough */
    case 2:
        landing_y = box->y - 0x50;
        top->height.fixed -= top->fallSpeed;
        top->fallSpeed -= 0x40000;
        top->y = top->height.part.high;
        if (landing_y < top->y) {
            box->variant = 0;
            box->mode = 1;
            box->act = 0;
            box->height.fixed = 0;
            box->fallSpeed = 0;
            Obj_model_set(box, &box->variant);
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
    s32 need_flag = obj->need_flag;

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

extern s32 (*Small_obj1C_mode_tbl[])();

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
    obj->matrix_x = 0;
    obj->matrix_y = 0;
    obj->matrix_z = 0;
    RotMatrixY(obj->quarter_turns << 10, obj->rotation);
    obj->color = 0x808080;
    obj->examine_box = Small_obj1C_examine_box;
    obj->hit_word = 0;
    obj->unk_4C = 0;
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
void Small_obj1C_break(SMALL_OBJ1C_WORK *obj) {
    EFFECT80_WORK *effect = Effect_alloc();

    if (effect != NULL) {
        effect->flags = 5;
        effect->kind = 0x80;
        effect->variant = 0x41;
        *(ActorVector *)&effect->pos_x = *(ActorVector *)&obj->x;
        effect->pos_y = (u16)obj->y - 0x28;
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

/* Entry: runs the mode routine. */
void Small_obj1D_main(SMALL_OBJ_WORK *obj) {
    Small_obj1D_mode_tbl[obj->mode](obj);
}

/* Controller of a set of cars (shots of kind 4). Picks the set from the stage and the story phase, takes one shot
   for each car and keeps their slot numbers from 0x14 of this record. Frees itself where there is no set, which
   includes every area but area 0. */
void Small_obj1D_init(void *controllerArg) {
    typedef struct { u8 pad0[0x51]; s8 noGroup; } Game_80129ACC;
    typedef struct { s16 count; u8 pad2[6]; } Group_80129ACC;
    typedef struct {
        u8 flags;
        u8 pad1;
        u8 type;
        u8 kind;
        u8 pad4[4];
        u8 routine;
        u8 pad9[3];
        u8 group;
        u8 member;
        u8 padE[6];
        u8 slots[0xF8];
    } Actor_80129ACC;
    extern Group_80129ACC Small_obj1D_set_tbl[];
    extern u8 Shot_pool[];
    extern void *Small_obj1D_car_tbl[];
    Actor_80129ACC *controller = controllerArg;
    Game_80129ACC *game = (Game_80129ACC *)&Game_work;
    Actor_80129ACC *car;
    s16 i;

    switch (*(s8 *)&Game_stage_no) {
    case 5:
        if (*(s8 *)&Game_story_phase == 0) {
            controller->kind = 0;
        } else if (*(s8 *)&Game_story_phase == 1) {
            controller->kind = 1;
        } else if (*(s8 *)&Game_story_phase < 8) {
            controller->kind = 2;
        } else {
            controller->kind = 3;
        }
        break;
    case 6:
        if (*(s8 *)&Game_story_phase == 0) {
            controller->kind = 4;
        } else if (*(s8 *)&Game_story_phase < 6) {
            controller->kind = 5;
        } else if (*(s8 *)&Game_story_phase < 8) {
            controller->kind = 6;
        } else {
            controller->kind = 7;
        }
        break;
    case 8:
        if (*(s8 *)&Game_story_phase < 8) {
            controller->kind = 8;
        } else {
            controller->kind = 9;
        }
        break;
    case 0x19:
        controller->kind = 0xA;
        break;
    default:
        controller->kind = 0xFF;
        break;
    }
    if (game->noGroup) {
        controller->kind = 0xFF;
    }
    if (controller->kind == 0xFF) {
        ((void (*)(void *))Small_obj_free)(controller);
    } else {
        for (i = 0; i < Small_obj1D_set_tbl[controller->kind].count; i++) {
            car = ((Actor_80129ACC *(*)(void))Shot_alloc)();
            if (car != 0) {
                car->flags = 5;
                car->type = 4;
                car->group = controller->kind;
                car->member = i;
                ((u8 *)(i + (s32)controller))[0x14] = (u32)((u8 *)car - (u8 *)Shot_pool) / 0x10C;
                Small_obj1D_car_tbl[i] = car;
            }
        }
        controller->routine++;
    }
}

void Small_obj1D_slots_unpack();
void Small_obj1D_cars_wait_update(s32 arg0);
void Small_obj1D_cars_speed_limit_set(s32 arg0);

/* One frame for the set of cars: unpack the slot numbers, run the distance and right-of-way checks, then set each
   car's speed. */
void Small_obj1D_play(s32 controller) {
    Small_obj1D_slots_unpack();
    Small_obj1D_cars_wait_update(controller);
    Small_obj1D_cars_speed_limit_set(controller);
}

typedef struct { s16 count; s16 pad2[3]; } Group80129D1C;
extern Group80129D1C groups80129D1C[] asm("Small_obj1D_set_tbl");
extern void *Small_obj1D_car_tbl[];

/* Gives back every car of the set, then the controller. */
void Small_obj1D_free(u8 *controller) {
    s16 i;

    for (i = 0; i < groups80129D1C[controller[3]].count; i++) {
        Shot_free(Small_obj1D_car_tbl[i]);
    }
    Small_obj_free(controller);
}

/* Does nothing. */
void Small_obj1D_mode3(EVE_WORK *work) {
}

extern u8 Small_obj1D_slot_list[];
typedef struct { s16 count; s16 pad[3]; } Count80129DD4;
extern Count80129DD4 counts80129DD4[] asm("Small_obj1D_set_tbl");

/* Copies the set's slot numbers, packed four to a word from 0x14 of the controller, into the byte list Small_obj1D_slot_list. */
void Small_obj1D_slots_unpack(u8 *controller)
{
    s16 i;
    u32 word = 0;

    for (i = 0; i < counts80129DD4[controller[3]].count; i++) {
        if (!(i & 3)) {
            word = *(u32 *)(controller + 0x14 + (i >> 2) * 4);
            Small_obj1D_slot_list[i] = word;
        } else {
            Small_obj1D_slot_list[i] = word >> ((i & 3) << 3);
        }
    }
}

#include "stage_group_body_80129e84.h"
#include "stage_w3_group.h"
extern GroupMember Shot_pool[];
void Small_obj1D_car_gap_set(void *arg, void *arg2);
s16 Small_obj1D_way_clear_check();

/* For each car of the set: compares it with every other one for the distance ahead (which sets 0x2 and 0x4
 * of its flags). A waiting car (bit 0x20) goes on once the way has tested clear for 16 frames; with bit 0x40
 * it first runs down its wait timer and then needs only one clear frame. */
void Small_obj1D_cars_wait_update(s32 controllerArg) {
    u8 *controller = (u8 *)controllerArg;
    GroupView80129E84 *member;
    GroupBody80129E84 *body;
    s16 i;
    s16 j;
    s16 clear = 0;

    for (i = 0; i < counts80129DD4[controller[3]].count; i++) {
        member = (GroupView80129E84 *)&Shot_pool[Small_obj1D_slot_list[i]];
        member->body.flags &= 0xF9;
        body = &member->body;
        for (j = 0; j < counts80129DD4[controller[3]].count; j++) {
            if (i != j) {
                Small_obj1D_car_gap_set(member, &Shot_pool[Small_obj1D_slot_list[j]]);
            }
        }
        if (body->flags & 0x20) {
            if ((body->flags & 0x50) == 0x50) {
                if (body->timer > 0) {
                    body->timer--;
                    continue;
                }
                body->flags &= 0xEF;
                body->timer = 0xF;
            }
            for (j = 0; j < counts80129DD4[controller[3]].count; j++) {
                if (i != j) {
                    clear = Small_obj1D_way_clear_check(member, &Shot_pool[Small_obj1D_slot_list[j]]);
                    if (!clear) {
                        break;
                    }
                }
            }
            if (clear) {
                if (++body->timer >= 0x10) {
                    body->timer = 0;
                    if (!(body->flags & 0x40)) {
                        body->flags |= 1;
                    }
                    body->flags &= 0xCF;
                }
            } else {
                body->timer = 0;
            }
        }
    }
}

typedef struct {
    u8 pad0[0xC];
    u8 side;
    u8 facing;
    u8 padE;
    u8 flags;
    s16 height;
    u8 pad12[2];
    s16 gap;
} Contact_8012A16C;

typedef struct {
    u8 pad0[9];
    u8 kind;
    u8 padA[0xA];
    s16 x, y, z;
    u8 pad1A[0x2A];
    s16 speed;
    u8 pad46[0xCC - 0x46];
    Contact_8012A16C contact;
} Actor_8012A16C;

/* When the other car is in the same lane of the 0x200 grid and ahead within the braking distance: keeps the
   distance, takes the other's speed limit if this car is faster and sets bit 2. Closer than 0x3C0 it sets bit 4
   and the limit 0. */
void Small_obj1D_car_gap_set(void *carArg, void *otherArg) {
    Actor_8012A16C *car = carArg;
    Actor_8012A16C *other = otherArg;
    Contact_8012A16C *mine = &car->contact;
    Contact_8012A16C *theirs = &other->contact;
    s16 n;
    s16 lane;
    s16 otherLane;
    s16 height;
    s32 diff;
    s32 limit;

    n = car->contact.facing | (car->contact.side << 2) | (other->contact.facing << 4) | (other->contact.side << 6);
    if (n & 1) {
        lane = (car->z >> 9) + 0x40;
        otherLane = (other->z >> 9) + 0x40;
        if (car->kind == 2 && (n & 0xC) == 8) {
            lane++;
        }
        if (other->kind == 2 && ((n & 0x30) == 0 || (n & 0xF3) == 0xB3 || (n & 0xF3) == 0x91)) {
            otherLane++;
        }
    } else {
        lane = (car->x >> 9) + 0x40;
        otherLane = (other->x >> 9) + 0x40;
        if (car->kind == 2 && (n & 0xC) == 0xC) {
            lane++;
        }
        if (other->kind == 2 && ((n & 0x30) == 0x10 || (n & 0xF3) == 0xE2 || (n & 0xF3) == 0xC0)) {
            otherLane++;
        }
    }
    if (lane == otherLane) {
        diff = car->speed - other->speed;
        limit = (diff * ((diff >> 4) + 6)) >> 4;
        if (car->speed > 0x100 || car->speed == 0) {
            limit += 0x600;
        } else {
            limit += 0x400;
        }
        if (n & 1) {
            n = ((n & 3) - 2) * (other->x - car->x);
        } else {
            n = ((n & 3) - 1) * (other->z - car->z);
        }
        if (n >= 0 && n < limit && n < mine->gap) {
            do { height = theirs->height; } while (0);
            if (car->speed > height) {
                mine->height = height;
            }
            mine->flags |= 2;
            if (n < 0x3C0) {
                mine->flags |= 4;
                mine->height = 0;
            }
            do { mine->gap = n; } while (0);
        }
    }
}

s32 Small_obj1D_strip_miss_check(s16 *box, s16 side, s16 gap, s16 slack);

typedef struct {
    u8 pad0[3];
    u8 ways;
    u8 pad4[4];
} Step_8012A3A8;

typedef struct {
    Step_8012A3A8 *steps;
    u8 pad4[9];
    u8 side;
    u8 step;
} Work_8012A3A8;

typedef struct {
    u8 pad0[0x14];
    u16 x, y, z;
    u8 pad1A[0xCC - 0x1A];
    Work_8012A3A8 work;
} Actor_8012A3A8;

#define CLEAR_8012A3A8(side, gap, slack) \
    ((s16 (*)(s16 *, s32, s32, s32))Small_obj1D_strip_miss_check)(box, side, gap, slack)

/* Returns 1 when the way is clear: none of the squares named by the bits of the current route step holds the other
   car. The squares are placed from this car's square, one on when it heads in direction 3 or 2. */
s16 Small_obj1D_way_clear_check(u8 *carArg, u8 *otherArg) {
    s16 box[4];
    Actor_8012A3A8 *car = (Actor_8012A3A8 *)carArg;
    Actor_8012A3A8 *other = (Actor_8012A3A8 *)otherArg;
    Work_8012A3A8 *work = &car->work;
    s16 side = work->side;
    u8 ways;
    s16 clear;
    s16 squareX, squareZ;

    squareX = ((s16)car->x >> 9) + 0x40;
    if (side == 3) {
        box[0] = squareX + 1;
    } else {
        box[0] = squareX;
    }
    squareZ = ((s16)car->z >> 9) + 0x40;
    if (side == 2) {
        box[1] = squareZ + 1;
    } else {
        box[1] = squareZ;
    }
    box[2] = ((s16)other->x >> 9) + 0x40;
    box[3] = ((s16)other->z >> 9) + 0x40;
    ways = work->steps[work->step].ways;
    clear = 1;
    if (ways & 1) {
        if (CLEAR_8012A3A8(side, 1, 0x10) == 0) goto blocked;
    }
    if (ways & 0x10) {
        if (CLEAR_8012A3A8((side + 2) & 3, -1, 0x10) == 0) goto blocked;
    }
    if (ways & 2) {
        if (CLEAR_8012A3A8(side, 2, 0x10) == 0) goto blocked;
    }
    if (ways & 0x20) {
        if (CLEAR_8012A3A8((side + 2) & 3, -2, 0x10) == 0) goto blocked;
    }
    if (ways & 4) {
        if (CLEAR_8012A3A8(side, 3, 0x10) == 0) goto blocked;
    }
    if (ways & 0x40) {
        if (CLEAR_8012A3A8((side + 2) & 3, -3, 0x10) == 0) goto blocked;
    }
    if (ways & 8) {
        if (CLEAR_8012A3A8((side + 3) & 3, -1, 0x10) == 0) goto blocked;
    }
    if (ways & 0x80) {
        if (CLEAR_8012A3A8((side + 3) & 3, 0, 6) == 0) {
        blocked:
            clear = 0;
        }
    }
    return clear;
}
#undef CLEAR_8012A3A8

/* box is one square and then another, as x and z. Returns 0 when the second lies in the strip `gap` squares from the
   first on the given side (0 -z, 1 -x, 2 +z, 3 +x), reaching `slack` squares to one end and 1 to the other. */
s32 Small_obj1D_strip_miss_check(s16 *box, s16 side, s16 gap, s16 slack) {
    s16 x = box[0];
    s16 y = box[1];
    s16 px = box[2];
    s16 py = box[3];
    s8 miss = 1;

    switch (side) {
    case 0:
        if (py == y - gap && px >= x - slack && px <= x + 1) {
            miss = 0;
        }
        break;
    case 1:
        if (px == x - gap && py >= y - 1 && py <= y + slack) {
            miss = 0;
        }
        break;
    case 2:
        if (py == y + gap && px >= x - 1 && px <= x + slack) {
            miss = 0;
        }
        break;
    case 3:
        if (px == x + gap && py >= y - slack && py <= y + 1) {
            miss = 0;
        }
        break;
    }
    return miss;
}

#include "stage_w3_group.h"
extern GroupInfo Small_obj1D_set_tbl[];
extern GroupMember Shot_pool[];
void Small_obj1D_car_speed_limit_set(SHOT04_WORK *member);

/* Sets the speed limit of every car of the set. */
void Small_obj1D_cars_speed_limit_set(s32 controller) {
    s16 i;

    for (i = 0; i < Small_obj1D_set_tbl[((u8 *)controller)[3]].count; i++) {
        Small_obj1D_car_speed_limit_set(&Shot_pool[Small_obj1D_slot_list[i]]);
    }
}

#define W4BASE ((u8 *)member)
/* Sets a car's speed limit (0xDC). Told to stop (bit 0x10) the limit is 0, and once the car stands it becomes a
   waiting car; the top three bits of the route step give a wait of 15, 30 or 240 frames. With no car ahead it takes
   0x140 (bit 1) or the cruise speed of its row. */
void Small_obj1D_car_speed_limit_set(SHOT04_WORK *member) {
    u8 attr = (((SHOT04_WORK *)W4BASE)->route_nodes)[W4BASE[0xDA] * 8 + 2];
    u8 flags = W4BASE[0xDB];
    u8 group = attr & 0xE0;

    if (!(flags & 0x20)) {
        if (flags & 0x10) {
            ((SHOT04_WORK *)W4BASE)->speed_limit = 0;
            if (((SHOT04_WORK *)W4BASE)->speed_x == 0) {
                if (attr & 0x80) {
                    W4BASE[0xDB] |= 0x60;
                    if (group == 0x80) {
                        ((SHOT04_WORK *)W4BASE)->wait_timer = 0xF;
                    } else if (group == 0xA0) {
                        ((SHOT04_WORK *)W4BASE)->wait_timer = 0x1E;
                    } else {
                        ((SHOT04_WORK *)W4BASE)->wait_timer = 0xF0;
                    }
                } else {
                    W4BASE[0xDB] |= 0x20;
                }
                ((SHOT04_WORK *)W4BASE)->accel_x = 0;
            }
        } else if (!(flags & 2)) {
            if (flags & 1) {
                ((SHOT04_WORK *)W4BASE)->speed_limit = 0x140;
            } else {
                ((SHOT04_WORK *)W4BASE)->speed_limit = (((SHOT04_WORK *)W4BASE)->start_records)[((SHOT04_WORK *)W4BASE)->start_node * 8 + 2] << 4;
            }
        }
    }
}

extern s32 (*Small_obj1E_mode_tbl[])();

/* Entry: runs the routine for byte 8, then clears the hit word at 0x48. */
void Small_obj1E_main(SMALL_OBJ1E_WORK *bomb) {
    Small_obj1E_mode_tbl[bomb->mode]();
    bomb->hit_word = 0;
}

extern u8 Small_obj1E_examine_box[];

/* Sets up the bomb at a quarter size, 10 above the floor. */
void Small_obj1E_init(SMALL_OBJ1E_WORK *bomb) {
    s32 scale[4];

    bomb->flags |= 6;
    Obj_model_set((s32)bomb, 0);
    bomb->rotation[0] = 0x1000;
    bomb->rotation[1] = 0;
    bomb->rotation[2] = 0x1000;
    bomb->rotation[3] = 0;
    bomb->rotation[4] = 0x1000;
    bomb->matrix_x = 0;
    bomb->matrix_y = 0;
    bomb->matrix_z = 0;
    scale[0] = scale[1] = scale[2] = 0x400;
    ScaleMatrix(bomb->rotation, scale);
    bomb->y = Map_ground_height_box_get(&bomb->x, 0, 0, bomb->id) - 0xA;
    bomb->color = 0x808080;
    bomb->examine_box = Small_obj1E_examine_box;
    bomb->hit_word = 0;
    bomb->unk_4C = 0;
    bomb->act = 0;
    bomb->mode++;
}

/* Runs the bomb's timer (0xC counts of 0x3C frames, 0xD frames), which stands still while flag 0x670 says a bomb
   scene is running. At zero the scene starts with the explosion (step 0); examined, it starts with the disarming
   (step 10). Both set flag 0x670. */
void Small_obj1E_play(SMALL_OBJ1E_WORK *bomb) {
    struct PL_WORK2 *player = &Player_work;

    if (!Sce_flag_test(0x670)) {
        if (*(s8 *)&bomb->xD) {
            bomb->xD--;
        } else if ((s8)bomb->xC == 0) {
            bomb->act = 0;
            bomb->mode++;
            Sce_flag_on(0x670);
            return;
        } else {
            bomb->xC--;
            bomb->xD = 0x3C;
        }
    }
    if (*(u8 **)((u8 *)player + 0x184) == bomb) {
        bomb->act = 0xA;
        bomb->mode++;
        Sce_flag_on(0x670);
    } else {
        Hit_sphere_add(&bomb->x, 0x28, 0, 0x8000, bomb->id, (s32 *)(&bomb->hit_word), 0x4000000, 0, 0x80);
    }
}

RODATA_FILE(10);
typedef struct {
    s16 x, y, z, pad;
} Vec_8012AB24;

typedef struct {
    s32 x, y, z;
} View_8012AB24;

typedef struct {
    u8 pad0[0x10];
    View_8012AB24 eye;
    u8 pad1C[0x40 - 0x1C];
    View_8012AB24 target;
} Camera_8012AB24;

typedef struct {
    u8 state;
    u8 pad1[7];
    u8 action, step;
    u8 padA[2];
    s32 speed;
    u8 pad10[0xA7 - 0x10];
    s8 poseEnd;
    u8 padA8[0x448 - 0xA8];
    u8 pose;
} Player_8012AB24;

typedef struct {
    s8 state;
    u8 pad1;
    u8 kind, type;
    u8 pad4[0x38 - 4];
    Vec_8012AB24 spot;
} Effect_8012AB24;

typedef struct {
    u8 state;
    u8 pad1[2];
    u8 kind;
    u8 pad4[5];
    u8 step;
    u8 padA[2];
    s8 timer;
    u8 padD;
    s8 place;
    u8 padF[0x38 - 0xF];
    Vec_8012AB24 spot;
    u8 pad40[4];
    Effect_8012AB24 *blast;
} Actor_8012AB24;

/* The bomb's scene. Steps 0 to 6: hold the player, turn the camera to the bomb, blow it up (breaking the map block
   there), show a message. Steps 10 to 14: the player disarms it, with a message. Byte 3 says which bomb: 1 and 2
   set flags 0x671 and 0x672 either way. Steps 7 and 15 release the player, free the bomb and clear flag 0x670. */
void Small_obj1E_scene(void *bombArg) {
    extern Camera_8012AB24 Sce_camera_work;
    extern Vec_8012AB24 Small_obj1E_bomb_pos_tbl[];
    extern Vec_8012AB24 Small_obj1E_camera_tbl[][4];
    s32 Small_obj1E_all_done_try(void);
    Actor_8012AB24 *bomb = bombArg;
    Camera_8012AB24 *camera = &Sce_camera_work;
    Player_8012AB24 *player = (Player_8012AB24 *)&Player_work;
    Effect_8012AB24 *blast;
    Vec_8012AB24 *spot;

    switch (bomb->step) {
    case 0:
        if (Pl_control_take_try(player) != 0 && Camera_in_move() == 0) {
            bomb->step++;
        }
        break;
    case 1:
        Sce_camera_start(0, 0, 0);
        camera->eye.x = bomb->spot.x << 16;
        camera->eye.y = bomb->spot.y << 16;
        camera->eye.z = bomb->spot.z << 16;
        camera->target.x = Small_obj1E_camera_tbl[bomb->kind][bomb->place].x << 16;
        camera->target.y = Small_obj1E_camera_tbl[bomb->kind][bomb->place].y << 16;
        camera->target.z = Small_obj1E_camera_tbl[bomb->kind][bomb->place].z << 16;
        bomb->step++;
        break;
    case 2:
        if (Camera_in_move() == 0) {
            bomb->timer = 0x1E;
            bomb->step++;
        }
        break;
    case 3:
        bomb->timer--;
        if (bomb->timer == 0) {
            bomb->step++;
        }
        break;
    case 4:
        blast = (Effect_8012AB24 *)Effect_alloc();
        if (blast != NULL) {
            blast->state = 5;
            blast->kind = 0x80;
            blast->type = 0x41;
            blast->spot = bomb->spot;
            blast->spot.y = bomb->spot.y - 0x32;
            Sound_call(0xA4, 0, 0);
            spot = &bomb->spot;
            if (bomb->kind == 0) {
                Map_break_hit(Map_cell_get((void *)spot) | 0xF0000, 0x2710);
            } else if (bomb->kind == 1) {
                Map_break_hit(Map_cell_get((void *)spot) | 0xF0000, 0x2710);
                Sce_flag_on(0x671);
            } else if (bomb->kind == 2) {
                Map_break_hit(Map_cell_get((void *)&Small_obj1E_bomb_pos_tbl[bomb->place]) | 0xF0000, 0x2710);
                Sce_flag_on(0x672);
            }
            Small_obj1E_all_done_try();
            bomb->blast = blast;
            bomb->state &= 0xFD;
            bomb->step++;
        }
        break;
    case 5:
        blast = bomb->blast;
        if (blast->state == 0) {
            Talk_start(&bomb->spot, 2, 0, bomb->kind != 0 ? 0x41 : 0x3E);
            bomb->step++;
        }
        break;
    case 6:
        if (Talk_work[0] == 0) {
            Camera_mode = 1;
            Camera_reset();
            bomb->step++;
        }
        break;
    case 10:
        if (Pl_control_take_try(player) != 0) {
            player->action = 3;
            player->step = 0;
            player->pose = 0x30;
            player->speed = 0;
            bomb->step++;
        }
        break;
    case 11:
        player->pose = 0x34;
        bomb->timer = 0x10;
        bomb->step++;
        break;
    case 12:
        if (bomb->timer != 0) {
            bomb->timer--;
        } else {
            bomb->state &= 0xFD;
        }
        if (player->poseEnd < 0) {
            bomb->step++;
        }
        break;
    case 13:
        Talk_start(&bomb->spot, 2, 0,
                      Sce_flag_test(0x671) != 0 || Sce_flag_test(0x672) != 0 ? 0x40 : 0x3F);
        bomb->step++;
        break;
    case 14:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            if (bomb->kind == 1) {
                Sce_flag_on(0x671);
            } else if (bomb->kind == 2) {
                Sce_flag_on(0x672);
            }
            Small_obj1E_all_done_try();
            bomb->step++;
        }
        break;
    case 7:
    case 15:
        if (Camera_in_move() == 0) {
            Pl_control_return(player);
            player->state |= 2;
            Small_obj_free(bomb);
            Sce_flag_off(0x670);
        }
        break;
    case 20:
        break;
    }
}

extern u8 Game_exit_item_on;

/* Once flags 0x671 and 0x672 are both on: adds a deed value and picks a flag according to flags 0x575 and 0x576
   (their meaning is unknown), changes further story flags and returns 1. */
s32 Small_obj1E_all_done_try(void) {
    if (Sce_flag_test(0x671) != 0 && Sce_flag_test(0x672) != 0) {
        if (Sce_flag_test(0x575) == 0 || Sce_flag_test(0x576) == 0) {
            if (Sce_flag_test(0x575) != 0) {
                Sce_karma_add(4);
            } else if (Sce_flag_test(0x576) == 0) {
                Sce_karma_add(5);
            } else {
                Sce_karma_add(4);
            }
            Sce_flag_on(0x205);
            Sce_flag_pick_2E0(0x2E6);
        } else {
            Sce_karma_add(8);
            Sce_flag_pick_2E0(0x2E5);
        }
        Sce_flag_off(0x7E0);
        Sce_flag_off(0x236);
        Sce_flag_on(0x206);
        Game_exit_item_on = 1;
        return 1;
    }
    return 0;
}

/* Entry: runs the mode routine. */
void Small_obj23_main(SMALL_OBJ_WORK *obj) {
    Small_obj23_mode_tbl[obj->mode](obj);
}

extern u8 Small_obj23_examine_box[];
/* Sets up the case of money (small object 0x23) at an eighth size, turned by byte 0xF quarters. */
void Small_obj23_init(SMALL_OBJ23_WORK *trunk) {
    s32 unused[4];

    trunk->flags |= 6;
    Obj_model_set((s32)trunk, (s32)(&trunk->variant));
    trunk->rotation[0] = 0x1000;
    trunk->rotation[1] = 0;
    trunk->rotation[2] = 0x1000;
    trunk->rotation[3] = 0;
    trunk->rotation[4] = 0x1000;
    trunk->matrix_x = 0;
    trunk->matrix_y = 0;
    trunk->matrix_z = 0;
    RotMatrixY((s8)trunk->xF << 10, trunk->rotation);
    Small_obj23_shrink_set(trunk);
    trunk->color = 0x808080;
    trunk->examine_box = Small_obj23_examine_box;
    trunk->hit_word = 0;
    trunk->unk_4C = 0;
    trunk->act = 0;
    trunk->step = 0;
    trunk->mode++;
}

void Small_obj23_shrink_set();

/* The case flies up, tumbling, and falls. When it passes the floor it is laid on its side there and waits to be
   examined (mode 2). */
void Small_obj23_play(SMALL_OBJ23_FLYING_WORK *trunk) {
    s16 height;

    trunk->rotation[0] = 0x1000;
    trunk->rotation[1] = 0;
    trunk->rotation[2] = 0x1000;
    trunk->rotation[3] = 0;
    trunk->rotation[4] = 0x1000;
    trunk->matrix_x = 0;
    trunk->matrix_y = 0;
    trunk->matrix_z = 0;
    switch (trunk->act) {
    case 0:
        trunk->fly_speed_fixed = 0x400000;
        trunk->fly_y_fixed = trunk->y << 16;
        trunk->act++;
    case 1:
        height = Map_ground_height_get(&trunk->x) - 0x14;
        trunk->fly_y_fixed -= trunk->fly_speed_fixed;
        trunk->fly_speed_fixed += -0x40000;
        trunk->y = ((u16 *)&trunk->fly_y_fixed)[1];
        if (height < trunk->y) {
            func_8007BAC8(0x400, trunk->rotation);
            trunk->y = height;
            trunk->step = 0;
            trunk->mode++;
        } else {
            func_8007BAC8(trunk->step << 4, trunk->rotation);
            RotMatrixY(trunk->step << 4, trunk->rotation);
            trunk->step += 0xD;
        }
        break;
    }
    Small_obj23_shrink_set(trunk);
}

/* Lies on the floor: goes on to the pick-up when the player examines it, and adds its hit sphere. */
void Small_obj23_wait(SMALL_OBJ23_WORK *trunk) {
    if (Player_examine_obj == trunk) {
        trunk->act = 0;
        trunk->mode++;
    }
    Hit_sphere_add(&trunk->x, 0x28, 0, 0x8000, (s32) trunk->id, &trunk->hit_word, 0x04000000, 0, 0x80);
    trunk->hit_word = 0;
}

RODATA_FILE(11);
/* The pick-up: holds the player, plays the pose, hides the case, shows message 0x45 (a case full of cash), sets
   flag 0x546, then releases the player and frees the case. */
void Small_obj23_taken(void *trunkArg) {
    typedef struct {
        u8 flags;
        u8 pad1[0x9 - 0x1];
        u8 step, timer;
        u8 padB[0x38 - 0xB];
        s16 sound[4];
    } Actor_8012B314;
    typedef struct {
        u8 pad0[0x8];
        u8 mode, phase;
        u8 padA[0xC - 0xA];
        s32 xC;
        u8 pad10[0xA7 - 0x10];
        s8 animCode;
        u8 padA8[0x448 - 0xA8];
        u8 action;
    } Player_8012B314;
    Actor_8012B314 *trunk = trunkArg;
    Player_8012B314 *player = (Player_8012B314 *)&Player_work;

    switch (trunk->step) {
    case 0:
        if (Pl_control_take_try(player)) {
            player->mode = 3;
            player->phase = 0;
            player->xC = 0;
            trunk->timer = 0;
            trunk->step++;
        }
        break;
    case 1:
        player->action = 0x34;
        trunk->timer = 0;
        trunk->step++;
        break;
    case 2:
        if (trunk->timer > 0x10) {
            trunk->timer = 0;
            trunk->flags &= 0xFD;
            trunk->step++;
        } else {
            trunk->timer++;
        }
        break;
    case 3:
        if (player->animCode < 0) {
            Talk_start(trunk->sound, 2, 0, 0x45);
            Sce_flag_on(0x546);
            trunk->step++;
        }
        break;
    case 4:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            Pl_control_return(player);
            Small_obj_free(trunk);
        }
        break;
    }
}

/* Scales the matrix at 0x18 to an eighth. */
void Small_obj23_shrink_set(SMALL_OBJ_WORK *trunk) {
    s32 scale[4];

    scale[0] = scale[1] = scale[2] = 0x200;
    scale[3] = 0;
    ScaleMatrix(trunk->rotation, scale);
}

/* Creates one course cone (shot kind 0x1F) for the race: variant `kind`, its axis flag in `still`, the race
 * object's id in byte 0xE and the gate number `index` in byte 0xF. */
void Small_obj32_cone_spawn(SMALL_OBJ32_WORK *race, s32 x, s32 z, u8 kind, u8 still, u8 index) {
    SHOT_WORK *cone = (u8 *)Shot_alloc();

    if (cone != NULL) {
        cone->flags = 1;
        cone->kind = 0x1F;
        cone->y = -1;
        cone->variant = kind;
        cone->xC = 0;
        cone->x = x;
        cone->z = z;
        if (kind < 4 && still == 0) {
            cone->heading = 0x400;
        } else {
            cone->heading = 0;
        }
        cone->xE = race->id;
        cone->xF = index;
    }
}

#include "stage_w7_8012b544.h"

extern SpotSet8012B544 Small_obj32_gate_list_tbl[];
extern PointSet8012B544 Small_obj32_bonus_list_tbl[];

/* Places the cones of the chosen course (byte 0xF): one shot for each gate in course order, then a variant 4
 * shot for each bonus point. */
void Small_obj32_course_spawn(SMALL_OBJ32_WORK *race)
{
    Spot8012B544 *gate;
    Point8012B544 *bonus;
    s32 i;

    i = 0;
    for (gate = Small_obj32_gate_list_tbl[race->course].spots; gate->x != 0; gate++) {
        if (gate->still == 0) {
            Small_obj32_cone_spawn(race, gate->x, gate->z, gate->kind, 0, i);
        } else {
            Small_obj32_cone_spawn(race, gate->x, gate->z, gate->kind, gate->still, i);
        }
        i++;
    }
    for (bonus = Small_obj32_bonus_list_tbl[race->course].points; bonus->x != 0; bonus++) {
        Small_obj32_cone_spawn(race, bonus->x, bonus->z, 4, 0, 0);
    }
}

typedef struct { s16 x, z, turn; u8 pad6[0x2E]; } Cam8012B680;
typedef struct { s32 x, y, z, pad; s16 px, py, pz, pad2; s16 rx, ry, rz, pad3; s8 done; } View8012B680;
#define VIEW_8012B680 ((View8012B680 *)&Player_place_x_fixed)
extern Cam8012B680 Small_obj32_start_tbl[];

/* Takes over the player and puts them at the start of the chosen course (byte 0xF), facing its start heading. */
void Small_obj32_player_place(SMALL_OBJ32_WORK *race) {
    Player_mode = 3;
    Player_action = 1;
    Player_status_flag |= 0x10;
    VIEW_8012B680->px = Small_obj32_start_tbl[race->course].x;
    VIEW_8012B680->py = -1;
    VIEW_8012B680->pz = Small_obj32_start_tbl[race->course].z;
    VIEW_8012B680->x = VIEW_8012B680->px << 16;
    VIEW_8012B680->y = VIEW_8012B680->py << 16;
    VIEW_8012B680->z = VIEW_8012B680->pz << 16;
    VIEW_8012B680->rx = 0;
    VIEW_8012B680->ry = Small_obj32_start_tbl[race->course].turn;
    VIEW_8012B680->rz = 0;
    VIEW_8012B680->done = 0;
}
#undef VIEW_8012B680

#include "stage_course_player_8012b788.h"

/* Tests whether the player crossed a course gate this frame: 0 none, 1 a gate that is not the next one, 2 the
 * last gate, 3 the next one (byte 0xC then counts up). With `still` 0 the gate is crossed along x and spans z,
 * otherwise the reverse; `kind` + 1 gives its half width in steps of 64. */
u8 Small_obj32_gate_check(SMALL_OBJ32_WORK *race) {
    s32 passed = 0;
    CoursePlayer8012B788 *player = (CoursePlayer8012B788 *)&Player_work;
    Spot8012B544 *gate = Small_obj32_gate_list_tbl[race->course].spots;
    s16 *pos = (s16 *)(&race->player_x);
    s16 line;
    s32 width;

    for (;; passed++, gate++) {
        line = gate->x;
        if (line == 0) {
            return 0;
        }
        width = gate->kind + 1;
        if (gate->still == 0) {
            s32 mid = (player->z + player->prevZ) >> 1;

            if (gate->z + width * 64 < mid || mid < gate->z - width * 64) {
                continue;
            }
            {
                s16 before = line - player->prevX;
                s16 now = line - pos[0];

                if (before * now < 0) {
                    break;
                }
                if (before == 0) {
                    break;
                }
            }
        } else {
            s32 mid = (player->x + player->prevX) >> 1;

            if (line + width * 64 < mid || mid < line - width * 64) {
                continue;
            }
            {
                s16 before = gate->z - player->prevZ;
                s16 now = gate->z - pos[2];

                if (before * now < 0) {
                    break;
                }
                if (before == 0) {
                    break;
                }
            }
        }
    }
    if (passed != race->gate_count) {
        return 1;
    }
    race->gate_count++;
    if (gate[1].x == 0) {
        return 2;
    }
    return 3;
}

void Sound_call(s32, s32, s32);

/* Sends the race object back to its course menu: action and step to 0, and byte 0xE set to course + 1 so that the
 * menu asks about trying again. Also makes sound request 0x1D. */
void Small_obj32_menu_return(SMALL_OBJ32_WORK *race) {
    Sound_call(0x1D, 1, 0);
    race->act = 0;
    race->step = 0;
    race->result_step = 0;
    race->menu_no = (s8) ((u8)race->course + 1);
}

typedef struct { s32 state; u8 pad4[0x2C]; } Slot_8012B948;
typedef struct { s32 limit; s32 score[3]; s32 bonus; s32 pad14[8]; } Rank_8012B948;
extern Slot_8012B948 Small_obj32_course_tbl[];
extern Rank_8012B948 Small_obj32_prize_tbl[];
void Text_arg_money_set(s32);

/* Sets the prize money that the result message pays. Below rank A it is fixed for the rank; at rank A it is a
 * base amount plus the square of the half seconds left under the time limit. */
void Small_obj32_prize_set(SMALL_OBJ32_WORK *race) {
    s32 course = race->course;
    s32 rank = Small_obj32_course_tbl[course].state;
    u32 left;
    s32 unused[2];

    if (rank == 3) {
        left = (u32)(Small_obj32_prize_tbl[course].limit - (race->run_time & ~3)) / 15;
        Text_arg_money_set(Small_obj32_prize_tbl[course].bonus + left * left);
    } else {
        Text_arg_money_set(Small_obj32_prize_tbl[course].score[rank]);
    }
}

#include "stage_w11_record.h"
extern Record_8012BA14 Game_best_time_tbl[];

/* Puts the run's time into the course's three best times, moving slower ones and their names down. Returns the
 * place taken (0 is a new record) or 3 when it is not among them. */
u8 Small_obj32_best_time_insert(SMALL_OBJ32_WORK *run) {
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < 3; i++) {
        if ((u32)run->run_time <= Game_best_time_tbl[run->course * 3 + i].time) {
            for (j = 2; j > i; j--) {
                Game_best_time_tbl[run->course * 3 + j].time = Game_best_time_tbl[run->course * 3 + j - 1].time;
                for (k = 0; k < 4; k++) {
                    Game_best_time_tbl[run->course * 3 + j].name[k] = Game_best_time_tbl[run->course * 3 + j - 1].name[k];
                }
            }
            Game_best_time_tbl[run->course * 3 + i].time = (u32)run->run_time;
            return i;
        }
    }
    return 3;
}

extern s32 Small_obj_live_bits;
extern u8 Small_obj_pool[];

/* Frees every live small object of kinds 0x0E, 0x18, 0x19 and 0x21 before the race. */
void Small_obj32_area_clear(void) {
    s32 mask = Small_obj_live_bits;
    u8 *object = Small_obj_pool;
    s32 i;

    for (i = 0; i < 0x20; i++, object += 0x50) {
        if ((mask << i) < 0) {
            switch (object[2]) {
            case 0xE:
            case 0x18:
            case 0x19:
            case 0x21:
                ((void (*)(u8 *))Obj_riders_release)(object);
                Small_obj_free(object);
                break;
            }
        }
    }
}

/* The race object's first mode: fades the sound, sets flag 0x7E0, clears some small objects, takes over the
 * player, lowers the volume and asks whether to hear the rules, then goes on to play. */
void Small_obj32_init(SMALL_OBJ32_WORK *actor) {
    switch (actor->act) {
    case 0:
        Sound_fade_request(0x10);
        Sce_flag_on(0x7E0);
        Small_obj32_area_clear();
        actor->act++;
        break;
    case 1:
        if (Pl_control_take_try(&Player_work)) {
            actor->act++;
        }
        break;
    case 2:
        if (Screen_fade_state == 0 && Sound_fade_bits == 0) {
            Sound_cd_volume = 0x50;
            Sound_call(0x1D, 1, 0);
            MojiTaskExec2(0, 0x2F);
            actor->act++;
        }
        break;
    case 3:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            actor->menu_no = 0;
            actor->act = 0;
            actor->mode++;
        }
        break;
    }
}

RODATA_FILE(12);
typedef struct { u8 message; u8 course[4]; } Menu_8012BD2C;

/* Course menu to start line (step in byte 0xA): asks for a course (kept in byte 0xF) or quits to mode 2; fades,
 * places the player and the cones, resets gate count and time, shows the time limit for the rank, then shows the
 * time and limit windows and starts. */
void Small_obj32_act_start(SMALL_OBJ32_WORK *actor) {
    extern Menu_8012BD2C Small_obj32_course_menu_tbl[];
    void Cd_xa_play(s32);

    switch (actor->step) {
    case 0:
        MojiTaskExec2(0, Small_obj32_course_menu_tbl[(s8)((u8 *)actor)[0xE]].message);
        actor->step++;
        break;
    case 1:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            u8 course = Small_obj32_course_menu_tbl[(s8)((u8 *)actor)[0xE]].course[*(s32 *)Moji_flag & 0xFF];

            if (course == 0xFF) {
                actor->act = 0;
                actor->step = 0;
                actor->mode++;
            } else {
                actor->course = course;
                Screen_fade_start(9);
                actor->step++;
            }
        }
        break;
    case 2:
        if (Screen_fade_state == 0) {
            Obj_work_flag_change(0x18, 0x80);
            Small_obj32_player_place(actor);
            actor->step++;
        }
        break;
    case 3:
        Screen_fade_start(1);
        Small_obj32_course_spawn(actor);
        actor->gate_count = 0;
        actor->run_time = 0;
        actor->clock_stop = 0;
        actor->step++;
        break;
    case 4:
        if (Screen_fade_state == 0 && Sound_fade_bits == 0) {
            s32 course;
            s32 message;

            course = (s8)((u8 *)actor)[0xF];
            message = Small_obj32_course_tbl[course].state + 0x4E;
            MojiTaskExec2(0, course * 4 + message);
            Sound_fade_request(0x10);
            actor->step++;
        }
        break;
    case 5:
        if (!(*(s32 *)Moji_flag & 0x8000000) && Sound_fade_bits == 0) {
            s32 course;
            s32 message;

            Pl_control_return(&Player_work);
            MojiTaskExec2(2, 0x39);
            course = (s8)((u8 *)actor)[0xF];
            message = Small_obj32_course_tbl[course].state + 0x64;
            MojiTaskExec2(3, course * 4 + message);
            Cd_xa_play(0x2001000D);
            actor->step = 0;
            actor->act++;
        }
        break;
    }
}

extern u8 Small_obj32_best_time_rank;
#include "stage_limits_8012bf74.h"
extern Limits8012BF74 Small_obj32_time_limit_tbl[];
u8 Small_obj32_gate_check(SMALL_OBJ32_WORK *run);
void Moji_task_kill(s32);

/* The race: counts the time (word at 0x48) except while the clock is stopped (byte 0xD) and tests the gates. A
 * wrong gate, passing the time limit or finishing goes to the result action with the result picked in byte 0xA:
 * 0 off course, 1 time up, 2 to 5 finished (new record or not; first rank A win or not). */
void Small_obj32_act_race(SMALL_OBJ32_WORK *race) {
    if (race->clock_stop == 0) {
        race->run_time += 1;
    } else {
        if (race->clock_stop % 7 == 0) {
            Sound_call2(0x169, (s16 *)&Player_pos);
        }
        race->clock_stop--;
    }
    switch (Small_obj32_gate_check(race)) {
    case 1:
        race->step = 0;
        race->act++;
        break;
    case 2:
        Sound_call2(0x16A, (s16 *)&Player_pos);
        Small_obj32_best_time_rank = Small_obj32_best_time_insert(race);
        race->act++;
        if (Small_obj32_best_time_rank != 0) {
            if (Small_obj32_course_tbl[race->course].state == 3 && Sce_flag_test(race->course + 0x201) == 0) {
                race->step = 3;
            } else {
                race->step = 2;
            }
        } else {
            if (Small_obj32_course_tbl[race->course].state == 3 && Sce_flag_test(race->course + 0x201) == 0) {
                race->step = 5;
            } else {
                race->step = 4;
            }
        }
        break;
    case 3:
        Sound_call2(0x167, (s16 *)&Player_pos);
    case 0:
        if ((u32)race->run_time >= Small_obj32_time_limit_tbl[race->course].limit[Small_obj32_course_tbl[race->course].state]) {
            race->step = 1;
            race->act++;
        }
        break;
    }
    if (race->act == 2) {
        Moji_task_kill(2);
        Moji_task_kill(3);
        Sound_fade_request(0x40);
    }
}

s32 Sound_seq_playing_check(s32);

/* Result: off the course. Shows message 0x32 and goes back to the course menu. */
void Small_obj32_result_off_course(SMALL_OBJ32_WORK *work) {
    switch (work->result_step) {
    case 0:
        if (Pl_control_take_try(&Player_work)) {
            MojiTaskExec2(0, 0x32);
            work->result_step++;
        }
        break;
    case 1:
        if (!(*(s32 *)Moji_flag & 0x08000000) && !Sound_seq_playing_check(0)) {
            Small_obj32_menu_return(work);
        }
        break;
    }
}

/* Result: time up. Shows message 0x34 and goes back to the course menu. */
void Small_obj32_result_time_up(SMALL_OBJ32_WORK *work) {
    switch (work->result_step) {
    case 0:
        if (Pl_control_take_try(&Player_work)) {
            MojiTaskExec2(0, 0x34);
            work->result_step++;
        }
        break;
    case 1:
        if (!(*(s32 *)Moji_flag & 0x08000000) && !Sound_seq_playing_check(0)) {
            Small_obj32_menu_return(work);
        }
        break;
    }
}

void Text_arg_index_set(s32);
/* Result: finished for prize money, no new record. Pays, adds karma, raises the course's rank (up to 3), asks a
 * name if the time made the best three, shows the best times and goes back to the menu. */
void Small_obj32_result_win(SMALL_OBJ32_WORK *race) {
    switch (race->result_step) {
    case 0:
        if (Pl_control_take_try(&Player_work) != 0) {
            Small_obj32_prize_set(race);
            Sce_karma_add(7);
            MojiTaskExec2(0, 0x35);
            if ((u32)Small_obj32_course_tbl[race->course].state < 3) {
                Small_obj32_course_tbl[race->course].state++;
            }
            race->result_step++;
        }
        break;
    case 1:
        if (Small_obj32_best_time_rank < 3) {
            if (!(*(s32 *)&Moji_flag & 0x8000000)) {
                Text_arg_index_set(race->course * 3 + Small_obj32_best_time_rank);
                MojiTaskExec2(0, 2);
                race->result_step++;
            }
        } else {
            race->result_step = 3;
        }
        break;
    case 2:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            MojiTaskExec2(0, race->course + 3);
            race->result_step++;
        }
        break;
    case 3:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            if (Sound_seq_playing_check(0) == 0) {
                Small_obj32_menu_return(race);
            }
        }
        break;
    }
}

#include "stage_w6_item.h"
extern W6Item8012C830 Small_obj32_prize_item_tbl[];
void Text_arg_item_set(u8);

/* Result: first win at rank A, no new record. Gives the course's prize item and sets its flag (0x201 + course),
 * adds karma, asks a name if the time made the best three, shows the best times and goes back to the menu. */
void Small_obj32_result_item(SMALL_OBJ32_WORK *race) {
    switch (race->result_step) {
    case 0:
        if (Pl_control_take_try(&Player_work)) {
            Sce_flag_on(race->course + 0x201);
            Text_arg_item_set(Small_obj32_prize_item_tbl[race->course].sound);
            Sce_karma_add(7);
            MojiTaskExec2(0, 0x36);
            race->result_step++;
        }
        break;
    case 1:
        if (Small_obj32_best_time_rank < 3) {
            if (!(*(u32 *)Moji_flag & 0x8000000)) {
                Text_arg_index_set(race->course * 3 + Small_obj32_best_time_rank);
                MojiTaskExec2(0, 2);
                race->result_step++;
            }
        } else {
            race->result_step = 3;
        }
        break;
    case 2:
        if (!(*(u32 *)Moji_flag & 0x8000000)) {
            MojiTaskExec2(0, race->course + 3);
            race->result_step++;
        }
        break;
    case 3:
        if (!(*(u32 *)Moji_flag & 0x8000000) && !Sound_seq_playing_check(0)) {
            Sce_flag_on(race->course + 0x201);
            Small_obj32_menu_return(race);
        }
        break;
    }
}

/* Result: new record for prize money. Pays, adds karma, raises the course's rank (up to 3), asks a name, shows
 * the best times and goes back to the menu. */
void Small_obj32_result_record(SMALL_OBJ32_WORK *race) {
    switch (race->result_step) {
    case 0:
        if (Pl_control_take_try(&Player_work) != 0) {
            Small_obj32_prize_set(race);
            Sce_karma_add(7);
            MojiTaskExec2(0, 0x37);
            if ((u32)Small_obj32_course_tbl[race->course].state < 3) {
                Small_obj32_course_tbl[race->course].state++;
            }
            race->result_step++;
        }
        break;
    case 1:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            Text_arg_index_set(race->course * 3 + Small_obj32_best_time_rank);
            MojiTaskExec2(0, 2);
            race->result_step++;
        }
        break;
    case 2:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            MojiTaskExec2(0, race->course + 3);
            race->result_step++;
        }
        break;
    case 3:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            if (Sound_seq_playing_check(0) == 0) {
                Small_obj32_menu_return(race);
            }
        }
        break;
    }
}

/* Result: first win at rank A with a new record. Sets the course's flag and gives its prize item, adds karma,
 * asks a name, shows the best times and goes back to the menu. */
void Small_obj32_result_record_item(u8 *race) {
    switch (race[0xB]) {
    case 0:
        if (Pl_control_take_try(&Player_work)) {
            Sce_flag_on((s8)race[0xF] + 0x201);
            Text_arg_item_set(Small_obj32_prize_item_tbl[(s8)race[0xF]].sound);
            Sce_karma_add(7);
            MojiTaskExec2(0, 0x4D);
            race[0xB]++;
        }
        break;
    case 1:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            Text_arg_index_set((s8)race[0xF] * 3 + Small_obj32_best_time_rank);
            MojiTaskExec2(0, 2);
            race[0xB]++;
        }
        break;
    case 2:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            MojiTaskExec2(0, (s8)race[0xF] + 3);
            race[0xB]++;
        }
        break;
    case 3:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            if (Sound_seq_playing_check(0) == 0) {
                Small_obj32_menu_return(race);
            }
        }
        break;
    }
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Small_obj32_act_result(SMALL_OBJ_WORK *work) {
    Small_obj32_result_step_tbl[work->step](work);
}

void Text_arg_time_set(s32);
extern s32 (*Small_obj32_act_tbl[])();

/* Play mode: runs the action, then hands the run time to the message system for the time display. */
void Small_obj32_play(SMALL_OBJ32_WORK *race) {
    Small_obj32_act_tbl[race->act]();
    Text_arg_time_set(race->run_time);
}

/* Leaving the race: shows message 0x38, changes to stage 8 area 2, restores the volume, clears flags 0x7E0 and
 * 0x200, releases the player and frees the object. */
void Small_obj32_leave(u8 *race)
{
    switch (race[9]) {
    case 0:
        MojiTaskExec2(0, 0x38);
        race[9]++;
        break;
    case 1:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            Area_change_state = 1;
            Area_change_stage_no = 8;
            Area_change_area_no = 2;
            Area_change_pos = 0x35F;
            Area_change_pos_y = -0x41;
            Area_change_pos_z = 0x160;
            Area_change_heading = 0xC00;
            Area_change_pos_from_list = 0;
            Area_change_fade_out = 0xA;
            Area_change_fade_in = 2;
            race[9]++;
        }
        break;
    case 2:
        if (Area_change_state == 2) {
            Area_change_state++;
            Sound_cd_volume = 0x7F;
            Sce_flag_off(0x7E0);
            Sce_flag_off(0x200);
            Game_exit_item_on = 1;
            Pl_control_return(&Player_work);
            Small_obj_free(race);
        }
        break;
    }
}

#include "stage_vec_8012cba8.h"
extern Vec8012CBA8 Player_prev_pos;
extern void (*Small_obj32_mode_tbl[])(u8 *);

/* The controller of the timed street race. Runs its mode, then copies the player's position at record offset
 * 0x2C onto itself. */
void Small_obj32_main(SMALL_OBJ32_WORK *race) {
    Small_obj32_mode_tbl[race->mode](race);
    *(Vec8012CBA8 *)&race->player_x = Player_prev_pos;
}

extern void (*Effect0B_move_tbl[])();
extern void (*Effect0B_emit_tbl[])();

/* Effect 0x0B: byte 0xD says which table is used by variant (byte 3): 0 is an emitter, not
 * drawn; otherwise it is one of the drawn particles that an emitter made. */
void Effect0B_main(EFFECT0B_WORK *work) {
    void (*handler)();

    if (work->is_particle == 0) {
        handler = Effect0B_emit_tbl[work->variant];
    } else {
        handler = Effect0B_move_tbl[work->variant];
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

s32 Effect_free(void *);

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

