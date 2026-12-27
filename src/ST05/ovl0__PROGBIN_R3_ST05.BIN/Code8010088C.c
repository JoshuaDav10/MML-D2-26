#include "common.h"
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

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - event step */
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
extern void (*D_80137664[])(u8 *);
extern void (*Small_obj19_mode_tbl[])(u8 *);
extern void (*D_801376A8[])(u8 *);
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
extern s32 D_8012DCFC[];
extern s32 D_8012DFB8[];
extern s32 D_8012E1F4[];
extern u8 D_8012E208[][0x28];
extern u8 D_8012E2D0[][8];
extern s32 D_8012E438[];
extern u8 D_8012E44C[];
extern StageAreaPicture Map_area_grids[];
extern s8 D_800B5321;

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

    Bg_init(D_8012DCFC[*current]);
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
            D_800B5321 = 0;
            Player_weapon_mode = -1;
        } else if (Sce_flag_test(0x235) != 0) {
            D_800B5321 = 1;
            Player_weapon_right_no = 0;
            Player_weapon_mode = -1;
        } else {
            Player_weapon_mode = 0;
        }
        if (Sce_flag_test(0x214) != 0 && Sce_flag_test(0x24A) == 0) {
            entry = D_8012E44C;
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
    handle = D_8012DFB8[index];
    *(s32 *)0x1F800050 = D_8012E1F4[index];
    Obj_list_create(handle, mode);
    Area_look_load(D_8012E2D0[D_8012E438[*current]], D_8012E208[*current]);
    Area_map_set(0);
    St05_exit_locks_set();
}

/* Cue routine of scene 5, only in the cue list used while story flag 0x641 is on: puts the slot 1 actor in
 * mode 5 (stands at a fixed spot) at the start, mode 9 (another animation) at frame 60 and mode 6 (turns
 * and moves off) at frame 90. */
void Scene05_cue_slot1_leave(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(scene, void **, 0x28), s8 *, 8) = 5;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x28), s8 *, 9) = 0;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x3C) {
        M2C_FIELD(M2C_FIELD(scene, void **, 0x28), s8 *, 8) = 9;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x28), s8 *, 9) = 0;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x5A) {
        M2C_FIELD(M2C_FIELD(scene, void **, 0x28), s8 *, 8) = 6;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x28), s8 *, 9) = 0;
    }
}

extern void *D_80137DA0;
void Actor_free(void *actor);

/* Cue routine of scene 5. At the first frame frees the slot 1 actor (bit 0x20 of byte 0xA
 * remembers it) and places the player at a fixed spot and heading with animation 0x30;
 * at frame 15 gives the player animation 0x80 and starts message 7. */
void Scene05_cue_slot1_free(u8 *scene) {
    if (*(s32 *)(scene + 0x10) == 0) {
        Actor_free(*(void **)(scene + 0x28));
        scene[0xA] |= 0x20;
        *(s32 *)((u8 *)D_80137DA0 + 0x428) = 0x072C0000;
        *(s32 *)((u8 *)D_80137DA0 + 0x42C) = 0xFFFF0000;
        *(s32 *)((u8 *)D_80137DA0 + 0x430) = 0x137B0000;
        *(s16 *)((u8 *)D_80137DA0 + 0x438) = 0x72C;
        *(s16 *)((u8 *)D_80137DA0 + 0x43A) = -1;
        *(s16 *)((u8 *)D_80137DA0 + 0x43C) = 0x137B;
        *(s16 *)((u8 *)D_80137DA0 + 0x442) = 0xC00;
        ((u8 *)D_80137DA0)[0x448] = 0x30;
    }
    if (*(s32 *)(scene + 0x10) == 0xF) {
        ((u8 *)D_80137DA0)[0x448] = 0x80;
        MojiTaskExec2(0, 7);
    }
}

M2C_UNK Model_part_uv_copy(s32, M2C_UNK, s32);
s32 Uv_cell_offset(s8, M2C_UNK, M2C_UNK, M2C_UNK);
extern s8 D_8012E45E;
extern s8 D_8012E45F;
extern void *D_80137DA0;

/* Cue routine of scene 5. At frame 30 turns the player to heading 0x800, flips the player's
 * visible bit and sets animation 0x30, and puts the slot 0 big actor in mode 2, which plays a list of
 * animations (byte 0xD is the entry, 9, and byte 0xE its frame count, 0xF). At frame 172 changes that
 * actor's eyes and mouth (model parts 0xF and 0x11). */
void Scene05_cue_slot0_anim_start(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x1E) {
        M2C_FIELD(D_80137DA0, s16 *, 0x442) = 0x800;
        M2C_FIELD(D_80137DA0, u8 *, 0) = (u8) (M2C_FIELD(D_80137DA0, u8 *, 0) ^ 2);
        M2C_FIELD(D_80137DA0, s8 *, 0x448) = 0x30;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 8) = 2;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 0xD) = 9;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 0xE) = 0xF;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0xAC) {
        Model_part_uv_copy(M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s32 *, 0x88), 0x10000F, Uv_cell_offset(D_8012E45E, 0x33, 0x37, 5));
        Model_part_uv_copy(M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s32 *, 0x88), 0x120011, Uv_cell_offset(D_8012E45F, 0x33, 0x37, 5));
    }
}

#include "stage_sink_piece.h"

void Sound_call2(s32, s16 *);

/* Cue routine of scene 5: at the first frame takes 0x40 off the s16 at 0x18 (z position) of the
 * slot 0 big actor and shows the player; plays sound 0x111 at it on frames its animation
 * marks with 1 (byte 0xA6). */
void Scene05_cue_slot0_shift(u8 *scene) {
    u8 *partner;

    if (*(s32 *)(scene + 0x10) == 0) {
        (*(SinkPiece **)(scene + 0x24))->z -= 0x40;
        *(u8 *)D_80137DA0 |= 2;
    }
    partner = *(u8 **)(scene + 0x24);
    if (*(s8 *)(partner + 0xA6) == 1) {
        Sound_call2(0x111, (s16 *)(partner + 0x14));
    }
}

extern s8 D_8012E45C;
extern s8 D_8012E45D;
extern s8 D_8012E466;
extern s8 D_8012E467;
extern s16 Scene05_mouth_tbl[];

/* Cue routine of scene 5 that works the slot 0 big actor's face (parts 0xF eyes and 0x11 mouth,
 * probably): flips the player's visible bit, shows three eye and mouth pairs at frames 3 to 5
 * and another at 15, starts message 9 at 30, runs the mouth list on frames 45 to 136
 * (-1 restarts it and 0 steps back by the next entry) and sets a last mouth at 137.
 * Byte 0xA of the scene is reused as the list position although its bits also say which actors are
 * freed (0x10, 0x20) and whether the scene can be skipped (1). A skip is taken only while the position
 * is odd; at some of those positions bit 0x10 is set, and then the end step does not free the big actor. */
void Scene05_cue_slot0_talk(u8 *scene) {
    s32 time;

    if (*(s32 *)(scene + 0x10) == 0) {
        *(u8 *)D_80137DA0 ^= 2;
        scene[0xA] = 0;
    }
    time = *(s32 *)(scene + 0x10);
    if (time >= 3 && time <= 5) {
        Model_part_uv_copy(*(s32 *)(*(u8 **)(scene + 0x24) + 0x88), 0x10000F,
                      Uv_cell_offset(*(s8 *)((u8 *)&D_8012E45C + ((*(s32 *)(scene + 0x10) - 1) << 1)), 0x33, 0x37, 5));
        Model_part_uv_copy(*(s32 *)(*(u8 **)(scene + 0x24) + 0x88), 0x120011,
                      Uv_cell_offset(*(s8 *)((u8 *)&D_8012E45D + ((*(s32 *)(scene + 0x10) - 1) << 1)), 0x33, 0x37, 5));
    }
    if (*(s32 *)(scene + 0x10) == 0xF) {
        Model_part_uv_copy(*(s32 *)(*(u8 **)(scene + 0x24) + 0x88), 0x10000F, Uv_cell_offset(D_8012E466, 0x33, 0x37, 5));
        Model_part_uv_copy(*(s32 *)(*(u8 **)(scene + 0x24) + 0x88), 0x120011, Uv_cell_offset(D_8012E467, 0x33, 0x37, 5));
    }
    if (*(s32 *)(scene + 0x10) == 0x1E) {
        MojiTaskExec2(0, 9);
    }
    if (*(s32 *)(scene + 0x10) >= 0x2D && *(s32 *)(scene + 0x10) <= 0x88) {
        if (Scene05_mouth_tbl[scene[0xA]] == -1) {
            scene[0xA] = 0;
        } else if (Scene05_mouth_tbl[scene[0xA]] == 0) {
            scene[0xA] -= *(u8 *)&Scene05_mouth_tbl[scene[0xA] + 1];
        }
        Model_part_uv_copy(*(s32 *)(*(u8 **)(scene + 0x24) + 0x88), 0x120011,
                      ((s32 (*)(s32, s32, s32, s32))Uv_cell_offset)(Scene05_mouth_tbl[scene[0xA]], 0x33, 0x37, 5));
        scene[0xA]++;
    }
    if (*(s32 *)(scene + 0x10) == 0x89) {
        Model_part_uv_copy(*(s32 *)(*(u8 **)(scene + 0x24) + 0x88), 0x120011, Uv_cell_offset(D_8012E467, 0x33, 0x37, 5));
    }
}

s32 Vec_heading(void *, void *);

/* Cue routine of scene 5: at the first frame shows the player, moves the slot 0 big actor 0x80
 * down x and copies its position to the 16.16 words; spins its heading for 10 frames, then
 * sets it to 0x708 and starts that actor's mode 3, a run. The player keeps facing it. */
void Scene05_cue_slot0_run(u8 *scene) {
    u8 *partner;

    if (*(s32 *)(scene + 0x10) == 0) {
        *(u8 *)D_80137DA0 |= 2;
        ((u8 *)D_80137DA0)[0x448] = 0x30;
        *(u16 *)(*(u8 **)(scene + 0x24) + 0x14) -= 0x80;
        partner = *(u8 **)(scene + 0x24);
        *(s32 *)(partner + 0x1C) = *(s16 *)(partner + 0x14) << 16;
        partner = *(u8 **)(scene + 0x24);
        *(s32 *)(partner + 0x20) = *(s16 *)(partner + 0x16) << 16;
        partner = *(u8 **)(scene + 0x24);
        *(s32 *)(partner + 0x24) = *(s16 *)(partner + 0x18) << 16;
    }
    if (*(s32 *)(scene + 0x10) < 0xA) {
        *(u16 *)(*(u8 **)(scene + 0x24) + 0x56) += 0xB4;
    }
    if (*(s32 *)(scene + 0x10) == 0xA) {
        *(u16 *)(*(u8 **)(scene + 0x24) + 0x56) = 0x708;
        (*(u8 **)(scene + 0x24))[8] = 3;
        (*(u8 **)(scene + 0x24))[0xD] = 0;
        (*(u8 **)(scene + 0x24))[0xF] = 0;
    }
    *(u16 *)((u8 *)D_80137DA0 + 0x442) = Vec_heading((u8 *)D_80137DA0 + 0x14, *(u8 **)(scene + 0x24) + 0x14);
}

M2C_UNK Big_actor_free();
/* Cue routine of scene 5: at the first frame gives the player animation 0x81, starts message 5
 * and frees the slot 0 big actor if it is still live (bit 0x10 of byte 0xA remembers it). */
void Scene05_cue_slot0_free(u8 *scene) {
    u8 *partner;

    if (*(s32 *)(scene + 0x10) == 0) {
        *((u8 *)D_80137DA0 + 0x448) = 0x81;
        MojiTaskExec2(0, 5);
        partner = *(u8 **)(scene + 0x24);

        if (*partner & 1) {
            Big_actor_free(partner);
            scene[0xA] |= 0x10;
        }
    }
}

/* Does nothing. */
void func_80101220(EVE_WORK *work) {
}

/* Cue routine of scene 5, only in the cue list used while story flag 0x641 is off: at the
 * first frame starts message 0xE and puts the slot 1 actor in mode 8 (byte 0xF cleared). */
void Scene05_cue_slot1_run_in(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        MojiTaskExec2(0, 0xE);
        M2C_FIELD(M2C_FIELD(scene, void **, 0x28), s8 *, 8) = 8;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x28), s8 *, 0xF) = 0;
    }
}

M2C_UNK Model_part_uv_copy(s32, M2C_UNK, s32);
s32 Uv_cell_offset(s8, M2C_UNK, M2C_UNK, M2C_UNK);
extern s8 D_8012E45C;
extern s8 D_8012E45D;

/* Cue routine of scene 5: at the first frame sets the slot 0 big actor's first eyes and mouth,
 * starts message 8 and puts that actor in mode 4 (byte 0xF cleared). */
void Scene05_cue_slot0_message(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        Model_part_uv_copy(M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s32 *, 0x88), 0x10000F, Uv_cell_offset(D_8012E45C, 0x33, 0x37, 5));
        Model_part_uv_copy(M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s32 *, 0x88), 0x120011, Uv_cell_offset(D_8012E45D, 0x33, 0x37, 5));
        MojiTaskExec2(0, 8);
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 0xF) = 0;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 8) = 4;
    }
}

extern M2C_UNK *Sce_camera_script;
s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_camera_start(M2C_UNK, M2C_UNK, M2C_UNK);
extern u8 Scene05_camera_641_script[], Scene05_camera_script[], Scene05_cue_641_tbl[], Scene05_cue_tbl[];
extern s32 D_80138088, D_8013808C;

/* Starts scene 5's cues: takes the camera, picks the camera script and the cue list by story
 * flag 0x641, fills slots 0 and 1 with the big actor and the actor that stored their own
 * addresses when they were set up, and sets byte 0xA to 1 (the scene can be skipped). */
void Scene05_cue_start(u8 *scene) {
    s32 unused[2];

    Sce_camera_start(0, 0, 0);
    if (Sce_flag_test(0x641) != 0) {
        Sce_camera_script = (M2C_UNK *)Scene05_camera_641_script;
        *(u8 **)(scene + 0xA4) = Scene05_cue_641_tbl;
    } else {
        Sce_camera_script = (M2C_UNK *)Scene05_camera_script;
        *(u8 **)(scene + 0xA4) = Scene05_cue_tbl;
    }
    *(s32 *)(scene + 0x24) = D_80138088;
    *(s32 *)(scene + 0x28) = D_8013808C;
    scene[0xB] = 0;
    scene[0xA] = 0;
    *(s32 *)(scene + 0xC) = 0;
    scene[0xA] = 1;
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
void func_801013E0(ENTITY_WORK *work) {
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
    extern s16 D_800AD146;
    extern M2C_UNK Player_pos;
    extern s16 Player_pos_y;
    extern s16 Player_pos_z;
    extern s16 Player_heading;
    extern M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK Cd_xa_control(M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK Sound_fade_request(M2C_UNK);
    extern M2C_UNK Sce_camera_move();
    extern M2C_UNK Sce_cue_update();
    extern void Vec_fixed_to_short(void *, void *);
    extern void Pl_control_return(void *);
    extern s32 Pl_control_take_try();
    extern s32 Sce_skip_check();
    extern void Camera_view_from_set();
    extern s32 Moji_task_kill();
    extern void func_801013E0();
    u8 *scene = arg0;
    s32 target[4];

    D_80137DA0 = &Player_work;
    switch (scene[4]) {
    case 0:
        Scene05_cue_start(scene);
        scene[4]++;
        break;
    case 1:
        if (Pl_control_take_try(D_80137DA0) != 0) {
            ((Player_80101420 *)D_80137DA0)->routine = 3;
            ((Player_80101420 *)D_80137DA0)->step = 0;
            ((Player_80101420 *)D_80137DA0)->pose = 0x30;
            scene[4]++;
        }
        break;
    case 2:
        if (scene[8] == 0xFF) {
            scene[4]++;
        } else if (Sce_skip_check() != 0 && (scene[0xA] & 1)) {
            Moji_task_kill(0);
            Cd_xa_control(0, 1, 0);
            scene[4]++;
        } else {
            func_801013E0(scene);
            Sce_camera_move();
            Sce_cue_update();
        }
        break;
    case 3:
        if (!(*(s32 *)Moji_flag & 0x08000000)) {
            Sound_fade_request(0x10);
            scene[4]++;
        }
        break;
    case 4:
        if (Sound_fade_bits == 0) {
            Sound_call(7, 0, 0);
            scene[4]++;
        }
        break;
    case 5: {
        Player_80101420 *player = D_80137DA0;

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
        Vec_fixed_to_short((u8 *)D_80137DA0 + 0x1C, (u8 *)D_80137DA0 + 0x14);
        ((u8 *)&Player_work)[9]++;
        ((Player_80101420 *)D_80137DA0)->flags |= 2;
        target[0] = *(s16 *)&Player_pos;
        target[1] = Player_pos_y - 0x96;
        target[2] = Player_pos_z;
        Camera_shot_end();
        Camera_view_from_set(target, 0x258, (Player_heading - 0x824) & 0xFFF, 0);
        scene[0] = 0;
        if (!(scene[0xA] & 0x10)) {
            Big_actor_free(*(void **)(scene + 0x24));
        }
        if (!(scene[0xA] & 0x20)) {
            Actor_free(*(void **)(scene + 0x28));
        }
        D_800AD146 = 0x7F;
        Pl_control_return(&Player_work);
        break;
    }
    }
}

/* Does nothing. */
void func_801016E8(EVE_WORK *work) {
}

void *Actor_alloc();
void *Big_actor_alloc();

/* Spawns, at two fixed places side by side, a big actor of kind 9 (routine 5) and an
 * actor of kind 0x2A. */
void St05_area0_actors_spawn(void) {
    void *bigActor;
    void *actor;

    bigActor = Big_actor_alloc();
    if (bigActor != NULL) {
        M2C_FIELD(bigActor, s8 *, 0) = 1;
        M2C_FIELD(bigActor, s8 *, 2) = 9;
        M2C_FIELD(bigActor, s8 *, 4) = 5;
        M2C_FIELD(bigActor, s32 *, 0x1C) = 0x072C0000;
        M2C_FIELD(bigActor, s32 *, 0x20) = 0xFFFF0000;
        M2C_FIELD(bigActor, s8 *, 3) = 0;
        M2C_FIELD(bigActor, s8 *, 0xC) = 0;
        M2C_FIELD(bigActor, s8 *, 0xD) = 0;
        M2C_FIELD(bigActor, s8 *, 0xE) = 0;
        M2C_FIELD(bigActor, s8 *, 0xF) = 0;
        M2C_FIELD(bigActor, s32 *, 0x24) = 0x145F0000;
        Vec_fixed_to_short(bigActor + 0x1C, bigActor + 0x14);
    }
    actor = Actor_alloc();
    if (actor != NULL) {
        M2C_FIELD(actor, s8 *, 0) = 1;
        M2C_FIELD(actor, s8 *, 2) = 0x2A;
        M2C_FIELD(actor, s32 *, 0x1C) = 0x07EC0000;
        M2C_FIELD(actor, s32 *, 0x20) = 0xFFFF0000;
        M2C_FIELD(actor, s8 *, 4) = 0;
        M2C_FIELD(actor, s8 *, 3) = 0;
        M2C_FIELD(actor, s8 *, 0xC) = 0;
        M2C_FIELD(actor, s8 *, 0xD) = 0;
        M2C_FIELD(actor, s8 *, 0xE) = 0;
        M2C_FIELD(actor, s8 *, 0xF) = 0;
        M2C_FIELD(actor, s32 *, 0x24) = 0x145F0000;
        Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
    }
}

/* Scene 0x06, in two parts, each with its own cue list; scene[5] is 0 in the first and 1 in the second.
 * Between them it waits for the disc queue, starts an XA clip and frees the first part's big actor (slot 1).
 * A skip or the end of the second list goes to the closing step. Part two may darken and shake the view. */
void Scene06_main(void *arg) {
    extern s32 Cd_read_sync2();
    extern s8 Scene06_dim_on;
    extern s8 Scene06_shake_on;
    extern s32 D_800BC7D4;
    extern s16 Scene06_shake_tbl[];
    extern M2C_UNK Sce_camera_move();
    extern M2C_UNK Sce_cue_update();
    extern void Scene06_part1_cue_start(void *arg0);
    extern void Scene06_part2_cue_start(u8 *actor);
    extern void Scene06_end(u8 *actor);
    extern void Scene06_dim_draw(void);
    extern s32 Cd_xa_play();
    extern s32 Cd_reading_check();
    extern s32 Sce_skip_check();
    extern s32 func_80101BE4();
    u8 *scene = arg;

    switch (scene[4]) {
    case 0:
        if (Pl_control_take_try(&Player_work) != 0) {
            Scene06_part1_cue_start(scene);
            scene[4]++;
        }
        break;
    case 1:
        if (scene[8] == 0xFF) {
            scene[4]++;
            scene[5]++;
        } else {
            if (Sce_skip_check() != 0) {
                scene[4] = 6;
                scene[5] = 0;
                *(s16 *)(scene + 6) = 0;
            }
            func_80101BE4(scene);
            Sce_camera_move();
            Sce_cue_update();
        }
        break;
    case 2:
        if (Cd_read_sync2() == 0) {
            scene[4]++;
        }
        break;
    case 3:
        Cd_xa_play(0x20000000);
        scene[4]++;
        break;
    case 4:
        if (Cd_reading_check() == 0) {
            break;
        }
        Big_actor_free(*(void **)(scene + 0x28));
        Scene06_part2_cue_start(scene);
        scene[4]++;
    case 5:
        if (scene[8] == 0xFF) {
            scene[4]++;
        } else {
            if (Sce_skip_check() != 0) {
                scene[4] = 6;
                *(s16 *)(scene + 6) = 0;
            }
            func_80101BE4(scene);
            Sce_camera_move();
            if (*(u8 *)&Scene06_dim_on != 0) {
                Scene06_dim_draw();
            }
            switch (*(u8 *)&Scene06_shake_on) {
            case 0:
                D_800BC7D4 = 0;
                break;
            case 1:
                D_800BC7D4 = Scene06_shake_tbl[*(u16 *)0x1F800002 & 3] << 16;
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

M2C_UNK Sce_camera_start(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Sce_actor_spawn(M2C_UNK *);
extern u8 D_800A395A;
extern u8 D_800A395B;
extern M2C_UNK *Sce_camera_script;
extern M2C_UNK D_8012E7FC;
extern M2C_UNK D_8012E874;
extern M2C_UNK Scene06_part1_cue_tbl;
extern s8 Scene06_dim_on;
extern s8 Scene06_shake_on;

/* Sets up the first part of scene 0x06: camera script, one spawned big actor (slot 1) and the cue
 * list. The two camera bytes copied into the work are zeroed again at once, so the closing step cannot restore them. */
void Scene06_part1_cue_start(void *scene) {
    M2C_FIELD(scene, u8 *, 0xB) = (u8) D_800A395A;
    M2C_FIELD(scene, u8 *, 0xA) = (u8) D_800A395B;
    Sce_camera_start(0, 0, 0);
    Sce_camera_script = &D_8012E874;
    Sce_actor_spawn(&D_8012E7FC);
    M2C_FIELD(scene, M2C_UNK **, 0xA4) = &Scene06_part1_cue_tbl;
    M2C_FIELD(scene, u8 *, 0xB) = 0U;
    M2C_FIELD(scene, u8 *, 0xA) = 0U;
    M2C_FIELD(scene, s32 *, 0xC) = 0;
    Scene06_shake_on = 0;
    Scene06_dim_on = 0;
}

extern u8 Scene06_dim_tile[];
extern s8 D_80137DC4;
extern s8 D_80137DC5;
extern s8 D_80137DC6;
extern s8 D_80137DD4;
extern s8 D_80137DD5;
extern s8 D_80137DD6;
extern u8 D_8012E7E8[];
extern u8 D_8012E8E8[];
extern u8 Scene06_part2_cue_tbl[];
extern u8 D_80137DC7;
extern u8 D_80137DD7;
extern s16 D_80137DC8;
extern s16 D_80137DCA;
extern s16 D_80137DCC;
extern s16 D_80137DCE;
extern s16 D_80137DD8;
extern s16 D_80137DDA;
extern s16 D_80137DDC;
extern s16 D_80137DDE;
M2C_UNK func_8007C7C0(u8 *);

/* Sets up the second part: camera script, six spawned objects (slot 0 and slots 2 to 6), two full-screen
 * semi-transparent tiles (one per screen buffer) used to darken the view, and the second cue list. */
void Scene06_part2_cue_start(u8 *scene) {
    u8 *entries;
    u8 *tiles;

    *(s32 *)(scene + 0x14) = 0;
    Sce_camera_start(0, 0, 0);
    entries = D_8012E7E8;
    Sce_camera_script = (M2C_UNK *)D_8012E8E8;
    Sce_actor_spawn((M2C_UNK *)entries);
    Sce_actor_spawn((M2C_UNK *)(entries + 0x28));
    Sce_actor_spawn((M2C_UNK *)(entries + 0x3C));
    Sce_actor_spawn((M2C_UNK *)(entries + 0x50));
    Sce_actor_spawn((M2C_UNK *)(entries + 0x64));
    Sce_actor_spawn((M2C_UNK *)(entries + 0x78));
    tiles = Scene06_dim_tile;
    func_8007C7C0(tiles);
    func_8007C7C0(tiles + 0x10);
    D_80137DC4 = D_80137DD4 = 8;
    D_80137DC5 = D_80137DD5 = 8;
    D_80137DC6 = D_80137DD6 = 8;
    D_80137DCC = D_80137DDC = 0x140;
    D_80137DCE = D_80137DDE = 0xF0;
    D_80137DC8 = D_80137DD8 = 0;
    D_80137DCA = D_80137DDA = 0;
    D_80137DC7 |= 2;
    D_80137DD7 |= 2;
    *(u8 **)(scene + 0xA4) = Scene06_part2_cue_tbl;
    scene[0xB] = 0;
    scene[0xA] = 0;
    *(s32 *)(scene + 0xC) = 0;
    scene[8] = 1;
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
void func_80101BE4(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

extern u8 Sound_fade_bits;
extern s16 Screen_fade_state;
extern s8 Camera_mode;
extern M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);
extern M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
extern M2C_UNK Screen_fade_start(M2C_UNK);
extern M2C_UNK Cd_xa_control(M2C_UNK, M2C_UNK, M2C_UNK);
extern M2C_UNK Sound_fade_request(M2C_UNK);
extern M2C_UNK Sce_camera_move();
extern M2C_UNK Sce_cue_update();
extern M2C_UNK Camera_reset();
extern void Pl_control_return(void *);
extern void Hud_bar_color_alloc(u8 *actor, s32 a, s32 b, s32 c, s32 d);
extern M2C_UNK St05_area_change_seamless(M2C_UNK);
extern s32 Cd_read_sync2();
extern u8 D_8012EDE0[];

/* Closing steps of scene 0x06. Skipped in part one: fades out first. In part two: stops the XA sound.
 * Both ask for area 1, place the player, then spawn a big actor with a HUD panel (guess: its life gauge),
 * give control and the camera back and end the scene. A failed spawn is still written through. */
void Scene06_end(u8 *scene) {
    u8 *player = (u8 *) &Player_work;
    u8 *bigActor;

    switch (scene[6]) {
    case 0:
        if (scene[5] == 0) {
            if (scene[7] == 0) {
                scene[7] = 1;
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
        scene[6]++;
    case 1:
        Obj_work_flag_change(0x156, 0x80);
        Sce_camera_script = (M2C_UNK *) D_8012EDE0;
        Sce_camera_move();
        Sce_cue_update();
        *(s16 *) (player + 0x438) = 0x400;
        *(s16 *) (player + 0x43A) = -1;
        *(s16 *) (player + 0x43C) = 0x1BE0;
        *(s16 *) (player + 0x442) = 0x800;
        *(s16 *) (player + 0x440) = 0;
        *(s16 *) (player + 0x444) = 0;
        player[0] |= 2;
        *(s32 *) (player + 0x428) = *(s16 *) (player + 0x438) << 16;
        *(s32 *) (player + 0x42C) = *(s16 *) (player + 0x43A) << 16;
        *(s32 *) (player + 0x430) = *(s16 *) (player + 0x43C) << 16;
        player[0xBD] |= 0x10;
        player[9]++;
        scene[6]++;
        break;
    case 2:
        bigActor = Big_actor_alloc();
        if (bigActor) {
            bigActor[0] = 1;
            *(s32 *) (bigActor + 0xC) = 0;
            bigActor[0xF] = 1;
            *(s16 *) (bigActor + 0x14) = 0x400;
            *(s16 *) (bigActor + 0x16) = -1;
            *(s16 *) (bigActor + 0x18) = 0x2100;
            bigActor[2] = 0;
            bigActor[4] = 0;
            bigActor[3] = 0;
            *(s32 *) (bigActor + 8) = 0;
            *(s32 *) (bigActor + 0x44) = 0;
            *(s32 *) (bigActor + 0x48) = 0;
            *(s32 *) (bigActor + 0x1C) = *(s16 *) (bigActor + 0x14) << 16;
            *(s32 *) (bigActor + 0x20) = *(s16 *) (bigActor + 0x16) << 16;
            *(s32 *) (bigActor + 0x24) = *(s16 *) (bigActor + 0x18) << 16;
        }
        *(s16 *) (bigActor + 0xB0) = 0;
        *(s16 *) (bigActor + 0x6E) = 0;
        Hud_bar_color_alloc(bigActor, 0, 0, 0x60, 0x2C203080);
        Pl_control_return(player);
        Camera_mode = 1;
        Camera_reset();
        D_800A395A = scene[0xB];
        D_800A395B = scene[0xA];
        scene[0] = 0;
        Sound_call(6, 0, 0);
        break;
    }
}

/* Cue routine. On its first frame: player to mode 3 and not drawn, frees objects whose models are about to
 * be loaded over and starts reading packed file 0x55. */
void Scene06_cue_file_load(u8 *scene) {
    extern s8 Player_mode;
    void func_8002FBF4(u8 *);
    void Cd_read_comb(s32);
    u8 *player = (u8 *)&Player_work;

    if (*(s32 *)(scene + 0x10) == 0) {
        *(s16 *)&Player_mode = 3;
        player[0] &= 0xFD;
        func_8002FBF4(player);
        Cd_read_comb(0x55);
    }
}

extern s8 D_80137DC4;
extern s8 D_80137DC5;
extern s8 D_80137DC6;
extern s8 D_80137DD4;
extern s8 D_80137DD5;
extern s8 D_80137DD6;

/* Cue routine. Turns the darkening tile on and sets the actors in slots 4 to 6 to step 0, in which they walk
 * forward; the slot 5 actor gets step 1 (it stands) at frame 0x64 and the other two at frame 0x6C. */
void Scene06_cue_trio_walk(void *scene) {
    void *actor5;
    void *actor6;
    void *actor4;

    actor4 = M2C_FIELD(scene, void **, 0x34);
    actor5 = M2C_FIELD(scene, void **, 0x38);
    actor6 = M2C_FIELD(scene, void **, 0x3C);
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        M2C_FIELD(actor4, s16 *, 0xA) = 0;
        M2C_FIELD(actor5, s16 *, 0xA) = 0;
        M2C_FIELD(actor6, s16 *, 0xA) = 0;
        Scene06_dim_on = 1;
        D_80137DC4 = 0x40;
        D_80137DC5 = 0x40;
        D_80137DC6 = 0x10;
        D_80137DD4 = 0x48;
        D_80137DD5 = 0x48;
        D_80137DD6 = 0x12;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x64) {
        M2C_FIELD(actor5, s16 *, 0xA) = 1;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x6C) {
        M2C_FIELD(actor4, s16 *, 0xA) = 1;
        M2C_FIELD(actor6, s16 *, 0xA) = 1;
    }
}

M2C_UNK St05_area_change_seamless(M2C_UNK);

/* Cue routine. Enters area 3 behind the scene, resets action and step of the slot 2 actor and turns the
 * darkening tile off. */
void func_80101FC0(void *scene) {
    void *actor2;

    actor2 = M2C_FIELD(scene, void **, 0x2C);
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        St05_area_change_seamless(3);
        M2C_FIELD(actor2, s8 *, 9) = 0;
        M2C_FIELD(actor2, s16 *, 0xA) = 0;
        Scene06_dim_on = 0;
    }
}

M2C_UNK St05_area_change_seamless(M2C_UNK);

/* Cue routine. Enters area 1 behind the scene, sets the actors in slots 4 to 6 to step 2, in which they spin,
 * and turns the darkening tile on. */
void func_80102008(void *scene) {
    void *actor6;
    void *actor4;
    void *actor5;

    actor4 = M2C_FIELD(scene, void **, 0x34);
    actor5 = M2C_FIELD(scene, void **, 0x38);
    actor6 = M2C_FIELD(scene, void **, 0x3C);
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        St05_area_change_seamless(1);
        M2C_FIELD(actor4, s16 *, 0xA) = 2;
        M2C_FIELD(actor5, s16 *, 0xA) = 2;
        M2C_FIELD(actor6, s16 *, 0xA) = 2;
        Scene06_dim_on = 1;
        D_80137DC4 = 0x40;
        D_80137DC5 = 0x40;
        D_80137DC6 = 0x10;
        D_80137DD4 = 0x48;
        D_80137DD5 = 0x48;
        D_80137DD6 = 0x12;
    }
}

M2C_UNK St05_area_change_seamless(M2C_UNK);

/* Cue routine. Enters area 3 behind the scene, sets the actors in slots 4 to 6 to mode 2 (removal), sets the
 * slot 2 actor to step 1 and turns the darkening tile off. */
void func_801020B4(void *scene) {
    void *actor4;
    void *actor5;
    void *actor6;
    void *actor2;

    actor4 = M2C_FIELD(scene, void **, 0x34);
    actor5 = M2C_FIELD(scene, void **, 0x38);
    actor6 = M2C_FIELD(scene, void **, 0x3C);
    actor2 = M2C_FIELD(scene, void **, 0x2C);
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        St05_area_change_seamless(3);
        M2C_FIELD(actor4, s8 *, 8) = 2;
        M2C_FIELD(actor5, s8 *, 8) = 2;
        M2C_FIELD(actor6, s8 *, 8) = 2;
        M2C_FIELD(actor2, s16 *, 0xA) = 1;
        Scene06_dim_on = 0;
    }
}

/* Cue routine. Sets the slot 2 actor to action 0, step 2. */
void func_80102130(void *scene) {
    void *actor2;

    actor2 = M2C_FIELD(scene, void **, 0x2C);
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        M2C_FIELD(actor2, s8 *, 9) = 0;
        M2C_FIELD(actor2, s16 *, 0xA) = 2;
    }
}

/* Cue routine. Sets the slot 2 actor to step 3. */
void func_80102150(u8 *scene) {
    u8 *actor2 = *(u8 **)(scene + 0x2C);

    if (*(s32 *)(scene + 0x10) == 0) {
        *(s16 *)(actor2 + 0xA) = 3;
    }
}

/* Cue routine. Sets the slot 2 actor to step 4. */
void func_8010216C(u8 *scene) {
    u8 *actor2 = *(u8 **)(scene + 0x2C);

    if (*(s32 *)(scene + 0x10) == 0) {
        *(s16 *)(actor2 + 0xA) = 4;
    }
}

/* Cue routine. Hides the slot 2 actor, starts action 1 of the slot 0 actor and enters area 1 behind the
 * scene. */
void func_80102188(void *scene) {
    u8 *actor2;
    void *actor0;

    actor0 = M2C_FIELD(scene, void **, 0x24);
    actor2 = M2C_FIELD(scene, u8 **, 0x2C);
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        *actor2 &= 0xFD;
        M2C_FIELD(actor0, s8 *, 9) = 1;
        M2C_FIELD(actor0, s16 *, 0xA) = 0;
        St05_area_change_seamless(1);
    }
}

/* Cue routine. At frame 0x19 sets the slot 0 actor to action 4. */
void func_801021D4(u8 *scene) {
    u8 *actor0 = *(u8 **)(scene + 0x24);

    if (*(s32 *)(scene + 0x10) == 0x19) {
        actor0[9] = 4;
    }
}

extern s8 D_800B5318;
extern s8 D_800B5319;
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
void Scene06_cue_player_dim(u8 *scene) {
    u8 *player = (u8 *)&Player_work;
    u8 *actor0 = *(u8 **)(scene + 0x24);

    if (*(s32 *)(scene + 0x10) == 0) {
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
        D_80137DC4 = D_80137DD4 = 8;
        D_80137DC5 = D_80137DD5 = 8;
        D_80137DC6 = D_80137DD6 = 8;
        *player |= 2;
    } else if (*(s32 *)(scene + 0x10) < 0x1A) {
        D_80137DC4 = D_80137DD4 += 3;
        D_80137DC5 = D_80137DD5 += 3;
        D_80137DC6 = D_80137DD6 += 3;
    }
    if (*(s32 *)(scene + 0x10) < 0x41) {
        D_800B5318 = 0;
        D_800B5319 = 0;
    } else {
        D_800B5318 = 0xC;
        D_800B5319 = 0xC;
    }
}

/* Cue routine. First frame: tile off and slot 0 actor to action 5. Later frames keep the face at 0. */
void func_80102374(u8 *scene) {
    u8 *actor0 = *(u8 **)(scene + 0x24);

    if (*(s32 *)(scene + 0x10) == 0) {
        Scene06_dim_on = 0;
        actor0[9] = 5;
    } else {
        D_800B5318 = 0;
        D_800B5319 = 0;
    }
}

extern s8 D_800B5224;
extern s16 Scene06_player_speed_y;

/* Cue routine. Sets the slot 0 actor to action 6 and waits until its height is -1. Then throws the player
 * up and backwards (animation 0x22, falling speed grows each frame) with 4 frames of camera shake. */
void Scene06_cue_player_launch(u8 *scene) {
    u8 *player = (u8 *)&Player_work;
    u8 *actor0 = *(u8 **)(scene + 0x24);
    s32 unused[1];

    if (*(s32 *)(scene + 0x10) == 0) {
        actor0[9] = 6;
        actor0[0xA] = 0;
        Player_place_heading = 0x800;
        scene[7] = 0;
    }
    if (scene[7] == 0) {
        if (*(s16 *)(actor0 + 0x16) == -1) {
            scene[7] = 1;
            Scene06_player_speed_y = -0x160;
            Player_place_anim = 0x22;
            D_800B5224 = 1;
            Scene06_shake_on = 1;
            scene[6] = 4;
        }
    } else {
        if (scene[6] != 0) {
            scene[6]--;
        } else {
            Scene06_shake_on = 0;
        }
        *(s32 *)(player + 0x42C) += Scene06_player_speed_y << 12;
        *(s16 *)(player + 0x43A) = *(s32 *)(player + 0x42C) >> 16;
        Scene06_player_speed_y += 0x30;
        *(u16 *)(player + 0x43C) -= 0x14;
    }
}

/* Cue routine. First frame: hides the player and clears scene[6..7]. At frame 0x46 sets the slot 0 actor
 * to action 7. */
void func_8010249C(u8 *scene) {
    u8 *player = (u8 *)&Player_work;
    u8 *actor0 = *(u8 **)(scene + 0x24);

    if (*(s32 *)(scene + 0x10) == 0) {
        Player_place_anim = 0;
        *player &= 0xFD;
        Player_place_z_fixed = Player_place_z << 16;
        *(s16 *)(scene + 6) = 0;
    }
    if (*(s32 *)(scene + 0x10) == 0x46) {
        actor0[9] = 7;
    }
}

#include "stage_scene_prop.h"

/* Cue routine. First frame: places the slot 2 big actor at a fixed point and sets its action to 1, sets
 * byte 0xF of it and of the slot 3 object and shows the player. */
void Scene06_cue_actor_place(u8 *scene) {
    u8 *player = (u8 *)&Player_work;
    SceneProp *bigActor = *(SceneProp **)(scene + 0x2C);
    s32 time = *(s32 *)(scene + 0x10);
    u8 *object3 = *(u8 **)(scene + 0x30);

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
        player[0] |= 2;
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
    extern s16 D_80137DAC;
    extern u8 D_80137DB0;
    extern s16 D_80137DB4;
    extern s16 D_80137DB8;
    Scene_80102588 *scene = work;
    u8 *actor2 = scene->partner;
    u8 *player = (u8 *)&Player_work;

    if (scene->time == 0) {
        actor2[0xD] = 1;
        actor2[0xE]++;
    } else if (scene->time == 1) {
        D_80137DAC = 0;
        D_80137DB0 = 0;
        D_80137DB4 = 0;
        D_80137DB8 = 0;
    }
    if (scene->stage == 2) {
        if (scene->time == 0) {
            player[0x448] = 0x81;
        }
        D_80137DB4 = 6;
        if (scene->time == 0xF || scene->time == 0x2D) {
            D_80137DB0 = 1;
        } else if (scene->time == 0x19) {
            D_80137DB0 = 0;
            D_80137DAC = 0;
            D_80137DB8 = 0;
        } else if (scene->time == 0x7D) {
            D_80137DB0 = 0;
            D_80137DAC = 0;
            D_80137DB8 = 6;
        }
        if (D_80137DB0 != 0) {
            switch ((D_80137DAC / 3) & 7) {
            case 0:
            case 4:
            case 6:
                D_80137DB8 = 0xA;
                break;
            case 2:
            case 5:
                D_80137DB8 = 6;
                break;
            case 1:
            case 3:
            case 7:
                D_80137DB8 = 0;
                break;
            }
            D_80137DAC++;
        }
    } else if (scene->stage == 4) {
        D_80137DB4 = 6;
        D_80137DB8 = 6;
    } else if (scene->stage == 7) {
        if (scene->time == 0) {
            player[0x448] = 0x82;
        }
        D_80137DB4 = 4;
        if (scene->time == 0xA) {
            D_80137DB0 = 1;
        }
        if (scene->time == 0x3C) {
            D_80137DB0 = 0;
            D_80137DAC = 0;
            D_80137DB8 = 0;
        }
        if (D_80137DB0 != 0) {
            switch ((D_80137DAC / 3) & 7) {
            case 0:
            case 4:
            case 6:
                D_80137DB8 = 0x16;
                break;
            case 2:
            case 5:
                D_80137DB8 = 0xA;
                break;
            case 1:
            case 3:
            case 7:
                D_80137DB8 = 0;
                break;
            }
            D_80137DAC++;
        }
    }
    D_800B5318 = D_80137DB4;
    D_800B5319 = D_80137DB8;
}

/* Cue routine. First frame: asks the slot 2 big actor for its next part (sets byte 0xD and adds
 * 1 to byte 0xE). At frame 0x122 frees it and sets byte 0xF of the slot 3 object. */
void func_80102854(void *scene) {
    void *actor2;
    void *object3;

    actor2 = M2C_FIELD(scene, void **, 0x2C);
    object3 = M2C_FIELD(scene, void **, 0x30);
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        M2C_FIELD(actor2, s8 *, 0xD) = 1;
        M2C_FIELD(actor2, u8 *, 0xE) = (u8) (M2C_FIELD(actor2, u8 *, 0xE) + 1);
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x122) {
        Big_actor_free(actor2, actor2);
        M2C_FIELD(object3, s8 *, 0xF) = 1;
    }
}

extern s8 D_800B5318;
extern s8 D_800B5319;

/* Cue routine. Sets the player's two face frames to 0. */
void Scene06_cue_face_clear(void) {
    D_800B5318 = 0;
    D_800B5319 = 0;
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
M2C_UNK St05_area_change_seamless(M2C_UNK index) {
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
void Scene07_main(u8 *scene) {
    Scene07_step_tbl[scene[0x4]](scene);
}

extern u8 D_8012EF50[], D_8012F144[];

#include "stage_pose_102aa8.h"

/* Scene 0x07, first step: once the player can be taken over, starts the camera script, puts the player in
 * mode 3 at the entrance point and goes to the next step. */
void Scene07_start(u8 *scene) {
    Pose102AA8 *player = (Pose102AA8 *)&Player_work;

    switch (scene[5]) {
    case 0:
        Obj_work_flag_change(8, 0x80);
        scene[5]++;
    case 1:
        if (Pl_control_take_try(player) != 0) {
            Sce_camera_start(0, 0, 0);
            Sce_camera_script = (M2C_UNK *)D_8012EF50;
            *(u8 **)(scene + 0xA4) = D_8012F144;
            *(s32 *)(scene + 0xC) = 0;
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
            scene[5] = 0;
            scene[7] = 0;
            scene[4]++;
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
    extern s32 D_8012F154;
    extern Script_80102BDC Scene07_cue_tbl;
    s32 Cd_reading_check();
    s32 Sce_skip_check();
    M2C_UNK Sce_cue_reset();
    M2C_UNK Hud_bar_free_all();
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
            *(void **)&Sce_camera_script = &D_8012F154;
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
M2C_UNK Cd_xa_control(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Draw_scale_1();
M2C_UNK Camera_reset();
M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);
void St05_face_list_set(s32 index);
void St05_face_list_run(u8 *actor);

/* Scene 0x07, last step; scene[6] says how it got here. 0: frees the slot 1 actor. 1 (skip on the way in)
 * and 2 (skip in the cues): frees objects, stops the XA sound and sets the player's final place or face.
 * Then gives control and the camera back and ends the scene. */
void Scene07_end(u8 *scene) {
    switch (scene[6]) {
    case 0:
        Actor_free(*(void **)(scene + 0x28));
        Pl_control_return(&Player_work);
        Camera_mode = 1;
        Camera_reset();
        scene[0] = 0;
        break;
    case 1:
        switch (scene[5]) {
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
            scene[5]++;
            break;
        case 1:
            Pl_control_return(&Player_work);
            Camera_mode = 1;
            Camera_reset();
            scene[0] = 0;
            break;
        }
        break;
    case 2:
        switch (scene[5]) {
        case 0:
            Draw_scale_1();
            Obj_work_flag_change(0x56, 0x80);
            Cd_xa_control(0, 1, 0);
            St05_face_list_set(0);
            St05_face_list_run((u8 *)&Player_work);
            scene[5]++;
            break;
        case 1:
            Pl_control_return(&Player_work);
            Camera_mode = 1;
            Camera_reset();
            scene[0] = 0;
            break;
        }
        break;
    }
}

/* Walks the player in by holding pad buttons for the player: turn, walk, turn, checking heading and X and snapping
 * to the exact place each time. Then waits for the other actor's path and starts an XA clip. */
void Scene07_player_walk_in(u8 *scene) {
    extern u16 Pad_script_held;
    void Cd_xa_play();
    u8 *player = (u8 *)&Player_work;

    Pad_script_held = 0;
    switch (scene[0xA]) {
    case 0:
        if (*(s32 *)(scene + 0x10) == 0x3C) {
            scene[0xA]++;
        }
        break;
    case 1:
        if ((*(s16 *)(player + 0x56) & 0xFFF) < 0x400) {
            *(s16 *)(player + 0x438) = 0x400;
            *(s16 *)(player + 0x43A) = -1;
            *(s16 *)(player + 0x43C) = 0x1900;
            *(s16 *)(player + 0x440) = 0;
            *(s16 *)(player + 0x442) = 0x400;
            *(s16 *)(player + 0x444) = 0;
            player[0xBD] |= 0x10;
            *(s32 *)(player + 0x428) = *(s16 *)(player + 0x438) << 16;
            *(s32 *)(player + 0x42C) = *(s16 *)(player + 0x43A) << 16;
            *(s32 *)(player + 0x430) = *(s16 *)(player + 0x43C) << 16;
            scene[0xA]++;
        } else {
            Pad_script_held = *(u16 *)(player + 0x128);
        }
        break;
    case 2:
        Pad_script_held = 0;
        if (*(s32 *)(scene + 0x10) == 0x82) {
            scene[0xA]++;
        }
        break;
    case 3:
        if (*(s16 *)(player + 0x14) < -0x1C0) {
            *(s16 *)(player + 0x438) = -0x1C0;
            *(s16 *)(player + 0x43A) = -1;
            *(s16 *)(player + 0x43C) = 0x1900;
            *(s16 *)(player + 0x440) = 0;
            *(s16 *)(player + 0x442) = 0x400;
            *(s16 *)(player + 0x444) = 0;
            player[0xBD] |= 0x10;
            *(s32 *)(player + 0x428) = *(s16 *)(player + 0x438) << 16;
            *(s32 *)(player + 0x42C) = *(s16 *)(player + 0x43A) << 16;
            *(s32 *)(player + 0x430) = *(s16 *)(player + 0x43C) << 16;
            scene[0xA]++;
        } else {
            Pad_script_held = *(u16 *)(player + 0x124);
        }
        break;
    case 4:
        if ((*(s16 *)(player + 0x56) & 0xFFF) > 0x800) {
            *(s16 *)(player + 0x438) = -0x1C0;
            *(s16 *)(player + 0x43A) = -1;
            *(s16 *)(player + 0x43C) = 0x1900;
            *(s16 *)(player + 0x440) = 0;
            *(s16 *)(player + 0x442) = 0x800;
            *(s16 *)(player + 0x444) = 0;
            player[0xBD] |= 0x10;
            *(s32 *)(player + 0x428) = *(s16 *)(player + 0x438) << 16;
            *(s32 *)(player + 0x42C) = *(s16 *)(player + 0x43A) << 16;
            *(s32 *)(player + 0x430) = *(s16 *)(player + 0x43C) << 16;
            scene[0xA]++;
        } else {
            Pad_script_held = *(u16 *)(player + 0x12A);
        }
        break;
    case 5:
        player[9]++;
        scene[0xA]++;
        break;
    case 6:
        if (player[9] == 0 && scene[0xB] == 5) {
            player[0xBD] = (player[0xBD] & 0xDF) | 0x40;
            Cd_xa_play(0x20000006);
            scene[5]++;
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
    extern s32 D_8012EF14[];
    extern s16 Sin64_tbl[];
    Scene_801032A0 *scene = work;
    Rider_801032A0 *mover = scene->rider;
    s32 t;

    switch (scene->step) {
    case 0:
        if (scene->time == 0x3C) {
            ((void (*)(void *))Sce_actor_spawn)(D_8012EF14);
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
void func_80103558(EVE_WORK *work) {
}

/* Cue routine. Shows the player with animation 0x88 and switches between face lists 1 and 2 at set frames
 * (2 cycles the second face frame), stepping the face every frame. */
void Scene07_cue_player_face(u8 *scene) {
    u8 *player = (u8 *) &Player_work;
    s32 time;

    if (*(s32 *) (scene + 0x10) == 0) {
        *(u8 *) &Player_place_anim = 0x88;
        player[0] |= 2;
        St05_face_list_set(1);
    }
    time = *(s32 *) (scene + 0x10);
    if (time == 0x14 || time == 0x32 || time == 0x50) {
        St05_face_list_set(2);
    } else if (time == 0x28 || time == 0x46 || time == 0x64) {
        St05_face_list_set(1);
    }
    St05_face_list_run(player);
}

/* Cue routine. First frame: face frames 0, hides the player and sends the slot 0 actor to its next mode. */
void Scene07_cue_player_hide(u8 *scene) {
    u8 *player;

    if (*(s32 *)(scene + 0x10) == 0) {
        player = (u8 *)&Player_work;
        D_800B5318 = 0;
        D_800B5319 = 0;
        player[0] &= 0xFD;
        Scene07_actor_mode_next(scene);
    }
}

extern u8 D_800A3B40[];
extern M2C_UNK D_8012EF28;

/* Cue routine. First frame: frees all 64 effects and spawns one actor. */
void Scene07_cue_effects_clear(u8 *scene) {
    s32 i;

    if (*(s32 *)(scene + 0x10) == 0) {
        for (i = 0; i < 0x40; i++) {
            Effect_free(&D_800A3B40[i * 0x48]);
        }
        Sce_actor_spawn(&D_8012EF28);
    }
}

M2C_UNK Sce_actor_spawn(M2C_UNK *);
M2C_UNK Scene07_actor_mode_next();
extern M2C_UNK D_8012EF3C;

/* Cue routine. First frame: sends the slot 0 actor to its next mode. When something else has set scene[7]
 * to 1, spawns one actor and counts scene[7] on. */
void func_801036C8(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        Scene07_actor_mode_next();
    }
    if (M2C_FIELD(scene, u8 *, 7) == 1) {
        Sce_actor_spawn(&D_8012EF3C);
        M2C_FIELD(scene, u8 *, 7) = (u8) (M2C_FIELD(scene, u8 *, 7) + 1);
    }
}

/* Does nothing. */
void func_80103734(EVE_WORK *work) {
}

/* Does nothing. */
void func_8010373C(EVE_WORK *work) {
}

/* Adds 1 to the mode of the scene's slot 0 actor, clears its action and returns it. */
s32 Scene07_actor_mode_next(void *scene) {
    void *result;
    void *actor0;

    actor0 = M2C_FIELD(scene, void **, 0x24);
    M2C_FIELD(actor0, u8 *, 8) = (u8) (M2C_FIELD(actor0, u8 *, 8) + 1);
    result = M2C_FIELD(scene, void **, 0x24);
    M2C_FIELD(result, s8 *, 9) = 0;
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
void St05_face_list_run(u8 *player) {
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
    player[0x168] = face->from.x;
    player[0x169] = face->to.x;
}

#include "stage_w5_vec.h"
M2C_UNK Sce_cue_reset();
M2C_UNK Hud_bar_free_all();

/* Third routine of the scene: takes the player (mode 3, animation 0x35), frees the life bars and shows message
   0x28; when no message task is left it releases the player, ends the scene and sets story flags 0x620 and 0x52D. */
void Scene0E_step2(u8 *work) {
    u8 *player = (u8 *)&Player_work;

    switch (work[6]) {
    case 0:
        if (Pl_control_take_try(player) == 0) {
            break;
        }
        Sce_cue_reset();
        work[6]++;
    case 1:
        player[8] = 3;
        player[9] = 1;
        player[0xBD] |= 0x10;
        *(W5Vec16 *)(player + 0x438) = *(W5Vec16 *)(player + 0x14);
        *(W5Vec32 *)(player + 0x428) = *(W5Vec32 *)(player + 0x1C);
        *(W5Vec16 *)(player + 0x440) = *(W5Vec16 *)(player + 0x54);
        player[0x448] = 0x35;
        Sce_flag_off(0x60A);
        *(s32 *)(work + 0xC) = 0x2D;
        work[6]++;
        Hud_bar_free_all();
        MojiTaskExec2(0, 0x28);
        break;
    case 2:
        if (*(s32 *)Moji_flag >= 0) {
            work[6]++;
        }
        break;
    case 3:
        Pl_control_return(player);
        work[0] = 0;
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
void Scene0E_main(u8 *scene) {
    StageTaskSlot *slot;

    Scene0C_step_tbl[scene[4]]();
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
    extern s8 D_800C1B11;
    extern Step_80103B10 D_80130224[];
    extern M2C_UNK D_801302AC[];
    void MojiTaskKill();
    M2C_UNK Sce_flag_off(M2C_UNK);
    void Sce_flag_on(s32);
    void Sound_effect_off_all();
    s32 Sce_skip_check();
    M2C_UNK Sce_cue_next();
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
            Sce_camera_script = D_801302AC;
            scene->script = D_80130224;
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
        if (D_800C1B11 == 2) {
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
    extern Actor_80104000 *D_8013804C;
    s32 Sce_flag_off(s32);
    void Sce_flag_on(s32);
    M2C_UNK Sce_cue_next();
    void Sce_task_start(u8, u8);
    void Sce_task_stop(s32);
    Scene_80104000 *scene = arg;
    Actor_80104000 *player = (Actor_80104000 *)&Player_work;

    switch (scene->step) {
    case 0:
        D_8013804C->flags |= 8;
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
            D_8013804C->flags |= 0x10;
            scene->timer = 0x10;
            scene->step++;
        }
        break;
    case 3:
        if (--scene->timer == 0) {
            Actor_80104000 *actor = (Actor_80104000 *)Sce_actor_set_slot_tbl[0];
            Actor_80104000 *other = D_8013804C;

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
            D_8013804C->flags |= 0x10;
            Sce_task_stop(1);
        }
        break;
    }
}

/* Task of the scene: signals the slot 3 actor (byte 0xF), then puts the slot 1 actor 0x18C above it, facing the
   player, and lets it rise for one message and drop again on flag 0x608. Starts the task in slot 3 and at the end
   stops slot 2. */
void Scene0E_actor1_rise_task(u8 *work) {
    typedef struct { s16 x, y, z, w; } Pos_80104250;
    typedef struct { s32 x, y, z, w; } Fixed_80104250;
    extern u8 *D_8013803C;
    extern u8 *D_80138044;
    void Sce_cue_next();
    void Sce_task_start();
    void Sce_task_stop();
    void Sce_flag_off();
    void Sce_flag_on();
    u8 *player = (u8 *)&Player_work;

    switch (*(s8 *)(work + 2)) {
    case 0:
        *(s16 *)(work + 8) = 0xF;
        work[2]++;
    case 1:
        if (--*(s16 *)(work + 8) == 0) {
            D_80138044[0xF] |= 8;
            *(s16 *)(work + 8) = 0x14;
            work[2]++;
        }
        break;
    case 2:
        if (--*(s16 *)(work + 8) == 0) {
            Sce_cue_next();
            Sce_task_start(3, 0xB);
            work[2]++;
        }
        break;
    case 3:
        if (Sce_flag_test(0x608)) {
            Sce_flag_off(0x608);
            D_80138044[0xF] |= 0x10;
            *(s16 *)(work + 8) = 0x10;
            work[2]++;
        }
        break;
    case 4:
        if (--*(s16 *)(work + 8) == 0) {
            u8 *rider = D_8013803C;
            u8 *lift = D_80138044;

            rider[0xA] = 1;
            *(Pos_80104250 *)(rider + 0x14) = *(Pos_80104250 *)(lift + 0x14);
            *(Fixed_80104250 *)(rider + 0x1C) = *(Fixed_80104250 *)(lift + 0x1C);
            *(s16 *)(rider + 0x16) -= 0x18C;
            *(s32 *)(rider + 0x20) = *(s16 *)(rider + 0x16) << 16;
            *(s16 *)(rider + 0x56) = Vec_heading(rider + 0x14, player + 0x14);
            *(s16 *)(work + 8) = 0x10;
            work[2]++;
        }
        break;
    case 5:
        if (--*(s16 *)(work + 8) == 0) {
            MojiTaskExec2(0, 1);
            work[2]++;
        }
        break;
    case 6:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            Sce_cue_next();
            Sce_flag_on(0x609);
            work[2]++;
        }
        break;
    case 7:
        if (Sce_flag_test(0x608)) {
            *(s16 *)(work + 8) = 0xA;
            work[2]++;
        }
        break;
    case 8:
        if (--*(s16 *)(work + 8) == 0) {
            D_8013803C[0xA] = 4;
            D_80138044[0xF] |= 0x10;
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
    extern u8 *D_80138040;
    extern Actor_801044F4 *D_80138048;
    s32 Sce_flag_off(s32);
    void Sce_flag_on(s32);
    M2C_UNK Sce_cue_next();
    void Sce_task_stop(s32);
    Scene_801044F4 *scene = arg;
    Actor_801044F4 *player = (Actor_801044F4 *)&Player_work;

    switch (scene->step) {
    case 0:
        D_80138048->flags |= 8;
        scene->step++;
        break;
    case 1:
        if (Sce_flag_test(0x609)) {
            Sce_flag_off(0x609);
            D_80138048->flags |= 0x10;
            scene->timer = 0x10;
            scene->step++;
        }
        break;
    case 2:
        if (--scene->timer == 0) {
            Actor_801044F4 *actor = (Actor_801044F4 *)D_80138040;
            Actor_801044F4 *other = D_80138048;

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
            ((Actor_801044F4 *)D_80138040)->phase = 4;
            D_80138048->flags |= 0x10;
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
    M2C_UNK Sce_cue_next();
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
void Scene0E_actor1_task(u8 *event) {
    extern u8 *D_8013803C;
    s32 Sce_flag_off();
    void Sce_flag_on();
    u8 *actor = D_8013803C;

    switch (*(s8 *)(event + 2)) {
    case 0:
        break;
    case 1:
        if (Sce_flag_test(0x60C) == 0) {
            return;
        }
        actor[9] = 1;
        *(s16 *)(actor + 0xA) = 0;
        Sce_flag_off(0x60C);
        MojiTaskExec2(0, 7);
        break;
    case 2:
        if (*(s32 *)Moji_flag & 0x08000000) {
            return;
        }
        actor[9] = 0;
        *(s16 *)(actor + 0xA) = 0;
        Sce_flag_on(0x60B);
        break;
    case 3:
        if (Sce_flag_test(0x60C) == 0) {
            return;
        }
        actor[9] = 2;
        *(s16 *)(actor + 0xA) = 0;
        *(s16 *)(actor + 0xC) = 0x20;
        actor[0xF] &= 0xFD;
        Sce_flag_off(0x60C);
        break;
    case 4:
        if (Sce_flag_test(0x60C) == 0) {
            return;
        }
        actor[9] = 2;
        *(s16 *)(actor + 0xA) = 0;
        *(s16 *)(actor + 0xC) = 0x800;
        actor[0xF] |= 2;
        Sce_flag_off(0x60C);
        MojiTaskExec2(0, 0xC);
        break;
    case 5:
        if (*(s32 *)Moji_flag & 0x08000000) {
            return;
        }
        actor[9] = 0;
        *(s16 *)(actor + 0xA) = 0;
        Sce_flag_on(0x60A);
        break;
    case 6:
        if (Sce_flag_test(0x60C) == 0) {
            return;
        }
        actor[9] = 2;
        *(s16 *)(actor + 0xA) = 0;
        *(s16 *)(actor + 0xC) = 0x20;
        actor[0xF] |= 2;
        Sce_flag_off(0x60C);
        MojiTaskExec2(0, 0xE);
        break;
    case 7:
        if (*(s32 *)Moji_flag & 0x08000000) {
            return;
        }
        actor[9] = 2;
        *(s16 *)(actor + 0xA) = 0;
        *(s16 *)(actor + 0xC) = 0x20;
        actor[0xF] &= 0xFD;
        Sce_flag_on(0x61D);
        break;
    case 8:
    default:
        return;
    }
    event[2]++;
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
    extern u8 *D_80138040;
    s32 Sce_flag_off(s32);
    void Sce_flag_on(s32);
    Script_80104FFC *script = arg;
    Person_80104FFC *person = (Person_80104FFC *)D_80138040;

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
void Scene0C_main(u8 *scene) {
    StageTaskSlot *slot;

    Scene0C_step_tbl[scene[4]]();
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
    extern s8 D_800C1B11;
    extern s16 D_800AD146;
    extern u8 D_80130184[];
    extern u8 D_80130194[];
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
        Sce_camera_script = (void *)D_80130194;
        event->script = (SceneStep_801052D8 *)D_80130184;
        event->step++;
        D_800AD146 = 0x64;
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
        if (D_800C1B11 != 2) {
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
                D_800AD146 = 0x7F;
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
void Scene0C_actor0_task(u8 *work) {
    u8 *other = Sce_actor_set_slot_tbl[0];

    switch (M2C_FIELD(work, s8 *, 2)) {
    case 0:
        if (Sce_flag_test(0x606)) {
            Sce_flag_off(0x606);
            other[9] = 1;
            M2C_FIELD(other, s16 *, 0xA) = 0;
            work[2]++;
        }
        break;
    case 1:
        if (Sce_flag_test(0x606)) {
            Sce_flag_off(0x606);
            other[9] = 0;
            M2C_FIELD(other, s16 *, 0xA) = 0;
            work[2]++;
        }
        break;
    case 2:
        if (Sce_flag_test(0x606)) {
            Sce_flag_off(0x606);
            other[9] = 2;
            M2C_FIELD(other, s16 *, 0xA) = 0;
            work[2]++;
        }
        break;
    case 3:
        if (Sce_flag_test(0x606)) {
            Sce_flag_off(0x606);
            other[9] = 3;
            M2C_FIELD(other, s16 *, 0xA) = 0;
            work[2]++;
        }
        break;
    case 4:
        break;
    }
}

extern u8 *D_8013803C;

/* Task of the scene for the slot 1 actor: three raises of flag 0x607 give it actions 1, 1, 2. Flag 0x61A then
   removes the actor, stops this task and sets 0x61D. */
void Scene0C_actor1_task(u8 *work) {
    u8 *partner = D_8013803C;
    void Sce_actor_set_remove_one2();
    void Sce_task_stop();
    void Sce_flag_on();

    switch (*(s8 *)(work + 2)) {
    case 0:
        if (Sce_flag_test(0x607)) {
            Sce_flag_off(0x607);
            partner[9] = 1;
            *(s16 *)(partner + 0xA) = 0;
            work[2]++;
        }
        break;
    case 1:
        if (Sce_flag_test(0x607)) {
            Sce_flag_off(0x607);
            partner[9] = 1;
            *(s16 *)(partner + 0xA) = 0;
            work[2]++;
        }
        break;
    case 2:
        if (Sce_flag_test(0x607)) {
            Sce_flag_off(0x607);
            partner[9] = 2;
            *(s16 *)(partner + 0xA) = 0;
            work[2]++;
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

extern u8 *D_80138040;

/* Task of the scene for the slot 2 actor: raises of flag 0x608 and timed waits give it actions 1, 1, 2, 3 (3 is
   left out if flag 0x60E comes first). Flag 0x61B then gives it action 0. */
void Scene0C_actor2_task(u8 *work) {
    u8 *partner = D_80138040;

    switch (*(s8 *)(work + 2)) {
    case 0:
        if (Sce_flag_test(0x608)) {
            Sce_flag_off(0x608);
            partner[9] = 1;
            *(s16 *)(partner + 0xA) = 0;
            work[2]++;
        }
        break;
    case 1:
        if (Sce_flag_test(0x608)) {
            Sce_flag_off(0x608);
            partner[9] = 1;
            *(s16 *)(partner + 0xA) = 0;
            work[2]++;
        }
        break;
    case 2:
        if (Sce_flag_test(0x608)) {
            Sce_flag_off(0x608);
            *(s16 *)(work + 8) = 0x3C;
            work[2]++;
        }
        break;
    case 3:
        if (--*(s16 *)(work + 8) == 0) {
            partner[9] = 2;
            *(s16 *)(partner + 0xA) = 0;
            *(s16 *)(work + 8) = 0xF0;
            work[2]++;
        }
        break;
    case 4:
        if (--*(s16 *)(work + 8) == 0) {
            partner[9] = 3;
            *(s16 *)(partner + 0xA) = 0;
            work[2]++;
        } else if (Sce_flag_test(0x60E)) {
            work[2]++;
        }
        break;
    case 5:
        if (Sce_flag_test(0x61B)) {
            partner[9] = 0;
            *(s16 *)(partner + 0xA) = 0;
            work[2]++;
        }
        break;
    case 6:
        break;
    }
}

extern u8 *D_80138044;

/* Task of the scene for the slot 3 actor: raises of flag 0x609 and a wait give it actions 1, 1, 2. Flag 0x61C
   then removes the actor, stops this task and sets 0x61E. */
void Scene0C_actor3_task(u8 *work) {
    u8 *partner = D_80138044;
    void Sce_actor_set_remove_one2();
    void Sce_task_stop();
    void Sce_flag_on();

    switch (*(s8 *)(work + 2)) {
    case 0:
        if (Sce_flag_test(0x609)) {
            Sce_flag_off(0x609);
            partner[9] = 1;
            *(s16 *)(partner + 0xA) = 0;
            work[2]++;
        }
        break;
    case 1:
        if (Sce_flag_test(0x609)) {
            Sce_flag_off(0x609);
            partner[9] = 1;
            *(s16 *)(partner + 0xA) = 0;
            work[2]++;
        }
        break;
    case 2:
        if (Sce_flag_test(0x609)) {
            Sce_flag_off(0x609);
            *(s16 *)(work + 8) = 0x1E;
            work[2]++;
        }
        break;
    case 3:
        if (--*(s16 *)(work + 8) == 0) {
            partner[9] = 2;
            *(s16 *)(partner + 0xA) = 0;
            work[2]++;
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

M2C_UNK Sce_camera_move();
M2C_UNK Sce_cue_update();

/* A cue routine that only keeps the scene going: runs the scene's camera
   script for this frame, then advances the cue clocks. */
void func_80105BF0(void) {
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
extern M2C_UNK Sce_actor_set_remove_one2(n) s8 n; {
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
    extern u8 D_800BC730[];
    extern s16 Player_heading;
    extern s32 Player_pos_fixed;
    extern s32 D_800B51D0;
    extern s32 D_800B51D4;
    extern s8 D_80137E78;
    s32 Pl_control_take_try();
    void Sce_flag_on(s32);
    s32 rsin(s32);
    s32 rcos(s32);
    SceneCamera_801060D4 *camera = (SceneCamera_801060D4 *)D_800BC730;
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
            D_80137E78 = rand() % 24;
            event[4]++;
        }
        break;
    case 6:
        angle = ((Facing_801060D4 *)&Player_heading)->angle;
        angle += 0x800;
        angle &= 0xFFF;
        camera->turn = (((Facing_801060D4 *)&Player_heading)->angle + 0x800) << 16;
        camera->x = Player_pos_fixed - rsin(angle) * 0x3840;
        camera->z = D_800B51D4 - rcos(angle) * 0x3840;
        camera->y = D_800B51D0 - 0x2BC0000;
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
void func_80106514(EVE_WORK *work) {
}

/* Does nothing. */
void func_8010651C(EVE_WORK *work) {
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
void func_80106524(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

M2C_UNK Screen_fade_start(M2C_UNK);

/* Scene 0x52: fades out, asks for stage 0xF area 1 and ends. */
void Scene52_main(u8 *scene) {
    switch (scene[4]) {
    case 0:
        Screen_fade_start(0xA);
        scene[4]++;
        break;
    case 1:
        if (Screen_fade_state == 0) {
            scene[4]++;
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
        scene[0] = 0;
        break;
    }
}

M2C_UNK Sce_cue_next();
/* Cue routine. Shows message 0x78; once it is gone, starts fade 9, forbids skipping and goes to the next
 * cue. */
void Scene58_cue_message(u8 *scene) {
    if (*(s32 *)(scene + 0x10) == 0) {
        MojiTaskExec2(0, 0x78);
    }
    if (!(*(s32 *)Moji_flag & 0x08000000)) {
        Screen_fade_start((M2C_UNK)9);
        scene[0xA] = 0;
        Sce_cue_next();
    }
}

M2C_UNK Screen_fade_start(M2C_UNK);
M2C_UNK Sce_camera_start(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Sce_actor_spawn(M2C_UNK *);
M2C_UNK Sce_cue_next();
extern s16 Screen_fade_state;
extern s32 Player_place_x_fixed;
extern s32 Player_place_y_fixed;
extern s32 Player_place_z_fixed;
extern s16 Player_place_x;
extern s16 Player_place_y;
extern s16 Player_place_z;
extern s16 Player_place_heading;
extern M2C_UNK D_80130774;
extern M2C_UNK D_80130788;

/* Cue routine. When the fade is done: spawns the actor, places the player, starts the camera script, fades
 * in and goes to the next cue. */
void Scene58_cue_view_start(void *scene) {
    if (Screen_fade_state == 0) {
        Sce_actor_spawn(&D_80130774);
        Player_place_x = -0x100;
        Player_place_y = -1;
        Player_place_z = 0xB00;
        Player_place_x_fixed = 0xFF000000;
        Player_place_y_fixed = 0xFFFF0000;
        Player_place_z_fixed = 0x0B000000;
        Player_place_heading = 0x200;
        M2C_FIELD(scene, s8 *, 7) = 1;
        Sce_camera_start(0, 0, 0);
        Sce_camera_script = &D_80130788;
        Screen_fade_start(1);
        Sce_cue_next();
    }
}

M2C_UNK Sce_cue_next();

/* Cue routine. When the fade is done, allows the scene to be skipped and goes to the next cue. */
void Sce_cue_skip_allow(void *scene) {
    if (Screen_fade_state == 0) {
        M2C_FIELD(scene, s8 *, 0xA) = 1;
        Sce_cue_next();
    }
}

M2C_UNK Sce_cue_next();

/* Cue routine. At frame 1 shows message 0x79 and sets bytes 0xE and 0xD of the slot 0 actor; at frame 0x3D
 * goes to the next cue. */
void Scene58_cue_actor_message(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 1) {
        MojiTaskExec2(0, 0x79);
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 0xE) = 8;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 0xD) = 1;
    }
    if (M2C_FIELD(scene, s32 *, 0x10) == 0x3D) {
        Sce_cue_next();
    }
}

/* Cue routine. Once no message is up and 0xB6 frames have passed: fade 9, forbids skipping, next cue. */
void Scene58_cue_end(u8 *scene) {
    if (!(*(s32 *)Moji_flag & 0x08000000) && *(s32 *)(scene + 0x10) >= 0xB6) {
        Screen_fade_start(9);
        scene[0xA] = 0;
        Sce_cue_next();
    }
}

/* Does nothing. */
void func_8010689C(EVE_WORK *work) {
}

M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);
M2C_UNK Sce_flag_off(M2C_UNK);
extern M2C_UNK Scene58_cue_tbl;

/* Sets up scene 0x58: the cue list, its counters, Obj_work_flag_change(0x56, 5) and story flag 0x246 off. */
void Scene58_cue_start(void *scene) {
    M2C_FIELD(scene, M2C_UNK **, 0xA4) = &Scene58_cue_tbl;
    M2C_FIELD(scene, s8 *, 0xB) = 0;
    M2C_FIELD(scene, s8 *, 0xA) = 0;
    M2C_FIELD(scene, s32 *, 0xC) = 0;
    M2C_FIELD(scene, s8 *, 7) = 0;
    M2C_FIELD(scene, s8 *, 0xA) = 0;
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
s32 func_801068F4(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

/* Scene 0x58: holds the player still, runs its cue list behind fades, lets a button skip it when allowed,
 * then frees the slot 0 actor, restores objects and camera, records deed 0xF and gives control back. */
void Scene58_main(u8 *scene) {
    u8 *player = (u8 *)&Player_work;
    s32 Sce_skip_check();
    s32 func_801068F4();
    void Sce_karma_add();
    s32 Moji_task_kill();

    switch (scene[4]) {
    case 0:
        Scene58_cue_start(scene);
        scene[4]++;
        break;
    case 1:
        if (Pl_control_take_try((struct PL_WORK2 *)player) != 0) {
            Player_mode = 3;
            Player_action = 0;
            player[0x448] = 0x30;
            scene[4]++;
            Screen_fade_start(1);
        }
        break;
    case 2:
        if (Screen_fade_state == 0) {
            scene[4]++;
        }
        break;
    case 3:
        if (scene[8] == 0xFF) {
            scene[4]++;
        } else if (Sce_skip_check() != 0 && scene[0xA] == 1 && Screen_fade_state == 0) {
            Moji_task_kill(0);
            Screen_fade_start(9);
            scene[4]++;
        } else {
            func_801068F4(scene);
            if (scene[7] != 0) {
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
            scene[4]++;
            Actor_free(*(void **)(scene + 0x24));
            Obj_work_flag_change(0x56, 0xA);
            Sce_karma_add(0xF);
            Camera_reset();
        }
        break;
    case 5:
        if (Screen_fade_state == 0) {
            Pl_control_return(&Player_work);
            scene[0] = 0;
        }
        break;
    }
}

extern u8 D_801309B4[];
extern u8 D_801309BC[];
extern s8 Game_story_phase;
extern s32 Sce_area_step;
void Sce_exit_lock_set_list(u8 *, u8 *);
void Map_spot_block_model_set(void);

/* Sets the exit locks for the story phase (phase 0 with flag 1 or 2 uses another list), swaps a map block in
 * area 0 of phases 9 and 10, and resets the area routine's step. */
void St05_exit_locks_set(void) {
    u8 *exits = D_801309B4;
    s8 *phase = &Game_story_phase;

    Sce_exit_lock_set_list(exits, D_801309BC + *phase * 8);
    if (*phase == 0) {
        if (Sce_flag_test(1) != 0) {
            Sce_exit_lock_set_list(exits, D_801309BC + 0x68);
        } else if (Sce_flag_test(2) != 0) {
            Sce_exit_lock_set_list(exits, D_801309BC + 0x60);
        }
    }
    if ((u8)(*(u8 *)&Game_story_phase - 9) < 2 && Game_area_no == 0) {
        Map_spot_block_model_set();
    }
    Sce_area_step = 0;
}

extern u8 Sce_area_work[];
extern s32 *D_80130930[];
extern void (*D_80130970[])(void *);
extern void Sce_flag_on(s32);

/* Runs each frame outside scenes. Until flag 0x1FF is set it calls the area's first routine (story phase 0xB
 * just sets the flag); once set, the routine for the story phase and area. */
void Stage_event_check(void) {
    s32 *row;

    if (Sce_flag_test(0x1FF) == 0) {
        if (Game_story_phase != 0xB) {
            D_80130970[Game_area_no](Sce_area_work);
        } else {
            Sce_flag_on(0x1FF);
        }
    }
    if (Sce_flag_test(0x1FF) != 0) {
        row = D_80130930[Game_story_phase];
        ((void (*)(void *)) row[Game_area_no])(Sce_area_work);
    }
}

extern u8 flag80106CCC[] asm("Scene_step");
extern M2C_UNK sound80106CCC(M2C_UNK) asm("Sce_event_start");
extern M2C_UNK Sce_actor_set_remove_one2(M2C_UNK);
extern s32 Small_obj32_spawn_try(void);
extern u8 D_80130A24[];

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
            Sce_exit_lock_set_list(D_801309B4, D_80130A24);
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
    extern u8 D_801309B4[];
    extern u8 D_80130A2C[];
    extern u8 D_80130A34[];
    extern M2C_UNK D_80130A3C;
    s32 Map_cell_get(M2C_UNK *);
    void Sce_event_start(s32);
    void Sce_exit_lock_set_list(u8 *, u8 *);
    void Actor32_pair_spawn(void);
    void Sce_flag_on(s32);

    switch (event[4]) {
    case 0:
        Map_block_model_set(Map_cell_get(&D_80130A3C), 0xB0E00);
        if (Sce_flag_test(0x59) != 0) {
            event[4] = 5;
        } else if (Sce_flag_test(9) != 0) {
            event[4] = 3;
        } else {
            Sce_event_start(0xE);
            Sce_exit_lock_set_list(D_801309B4, D_80130A2C);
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
        Sce_exit_lock_set_list(D_801309B4, D_80130A2C);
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
        Sce_exit_lock_set_list(D_801309B4, D_80130A34);
        event[4] = 0xFF;
        break;
    case 0xFF:
        break;
    }
}

/* Area routine: loads scene actor set 7 once. */
void St05_area2_phase0_run(EVE_WORK *event) {
    if (event->x4 == 0) {
        Sce_actor_set_spawn(7);
        event->x4 = 0xFF;
    }
}

s32 Map_cell_attr_get(M2C_UNK *);
M2C_UNK Sce_actor_set_remove_one2(M2C_UNK);
s32 Small_obj32_spawn_try();
extern M2C_UNK D_80130984;

/* Area routine, run once: unless story flag 0x200 is set, loads scene actor set 8 and
 * drops its slot 3 again if the map cell at a fixed point has attribute 0x100. */
void St05_area0_phase1_run(void *event) {
    if (M2C_FIELD(event, u8 *, 4) == 0) {
        if (!(Small_obj32_spawn_try() & 0xFF)) {
            Sce_actor_set_spawn(8);
            if (Map_cell_attr_get(&D_80130984) == 0x100) {
                Sce_actor_set_remove_one2(3);
            }
        }
        M2C_FIELD(event, u8 *, 4) = 0xFFU;
    }
}

/* Area routine: loads scene actor sets 7 and 24 once. */
void St05_area2_phase1_run(EVE_WORK *event) {
    if (event->x4 == 0) {
        Sce_actor_set_spawn(7);
        Sce_actor_set_spawn(24);
        event->x4 = 0xFF;
    }
}

s32 Map_cell_attr_get(M2C_UNK *);
M2C_UNK Sce_actor_set_remove_one2(M2C_UNK);
s32 Small_obj32_spawn_try();

/* Area routine, run once: unless story flag 0x200 is set, loads scene actor set 9 and
 * drops its slot 7 again if the map cell at a fixed point has attribute 0x100. */
void St05_area0_phase2_run(void *event) {
    if (M2C_FIELD(event, u8 *, 4) == 0) {
        if (!(Small_obj32_spawn_try() & 0xFF)) {
            Sce_actor_set_spawn(9);
            if (Map_cell_attr_get(&D_80130984) == 0x100) {
                Sce_actor_set_remove_one2(7);
            }
        }
        M2C_FIELD(event, u8 *, 4) = 0xFFU;
    }
}

/* Area routine: on its first frame spawns actor set 11, then does nothing more. */
void St05_area2_phase2_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(11);
        evp->x4 = 0xFF;
    }
}

s32 Map_cell_attr_get(M2C_UNK *);
M2C_UNK Sce_actor_set_remove_one2(M2C_UNK);
s32 Small_obj32_spawn_try();

/* Area routine, run once: unless story flag 0x200 is set, loads scene actor set 9 and
 * drops its slot 7 again if the map cell at a fixed point has attribute 0x100. */
void St05_area0_phase3_run(void *event) {
    if (M2C_FIELD(event, u8 *, 4) == 0) {
        if (!(Small_obj32_spawn_try() & 0xFF)) {
            Sce_actor_set_spawn(9);
            if (Map_cell_attr_get(&D_80130984) == 0x100) {
                Sce_actor_set_remove_one2(7);
            }
        }
        M2C_FIELD(event, u8 *, 4) = 0xFFU;
    }
}

/* Area routine: on its first frame spawns actor set 11, then does nothing more. */
void St05_area2_phase3_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(11);
        evp->x4 = 0xFF;
    }
}

/* Does nothing. */
void St05_area4_phase3_run(EVE_WORK *work) {
}

s32 Map_cell_attr_get(M2C_UNK *);
M2C_UNK Sce_actor_set_remove_one2(M2C_UNK);
s32 Small_obj32_spawn_try();

/* Area routine, run once: unless story flag 0x200 is set, loads scene actor set 10 and
 * drops its slot 8 again if the map cell at a fixed point has attribute 0x100. */
void St05_area0_phase4_run(void *event) {
    if (M2C_FIELD(event, u8 *, 4) == 0) {
        if (!(Small_obj32_spawn_try() & 0xFF)) {
            Sce_actor_set_spawn(10);
            if (Map_cell_attr_get(&D_80130984) == 0x100) {
                Sce_actor_set_remove_one2(8);
            }
        }
        M2C_FIELD(event, u8 *, 4) = 0xFFU;
    }
}

/* Area routine: on its first frame spawns actor set 12, then does nothing more. */
void St05_area2_phase4_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(12);
        evp->x4 = 0xFF;
    }
}

s32 Map_cell_attr_get(M2C_UNK *);
M2C_UNK Sce_actor_set_remove_one2(M2C_UNK);
s32 Small_obj32_spawn_try();

/* Area routine, run once: unless story flag 0x200 is set, loads scene actor set 10 and
 * drops its slot 8 again if the map cell at a fixed point has attribute 0x100. */
void St05_area0_phase5_run(void *event) {
    if (M2C_FIELD(event, u8 *, 4) == 0) {
        if (!(Small_obj32_spawn_try() & 0xFF)) {
            Sce_actor_set_spawn(10);
            if (Map_cell_attr_get(&D_80130984) == 0x100) {
                Sce_actor_set_remove_one2(8);
            }
        }
        M2C_FIELD(event, u8 *, 4) = 0xFFU;
    }
}

/* Area routine: loads scene actor sets 12 and 25 once. */
void St05_area2_phase5_run(EVE_WORK *event) {
    if (event->x4 == 0) {
        Sce_actor_set_spawn(12);
        Sce_actor_set_spawn(25);
        event->x4 = 0xFF;
    }
}

s32 Map_cell_attr_get(M2C_UNK *);
M2C_UNK Sce_actor_set_remove_one2(M2C_UNK);
s32 Small_obj32_spawn_try();

/* Area routine, run once: unless story flag 0x200 is set, loads scene actor set 0xD and
 * drops its slot 0 again if the map cell at a fixed point has attribute 0x100. */
void St05_area0_phase6_run(void *event) {
    if (M2C_FIELD(event, u8 *, 4) == 0) {
        if (!(Small_obj32_spawn_try() & 0xFF)) {
            Sce_actor_set_spawn(0xD);
            if (Map_cell_attr_get(&D_80130984) == 0x100) {
                Sce_actor_set_remove_one2(0);
            }
        }
        M2C_FIELD(event, u8 *, 4) = 0xFFU;
    }
}

/* Area routine: loads scene actor sets 14 and 25 once. */
void St05_area2_phase6_run(EVE_WORK *event) {
    if (event->x4 == 0) {
        Sce_actor_set_spawn(14);
        Sce_actor_set_spawn(25);
        event->x4 = 0xFF;
    }
}

s32 Map_cell_attr_get(M2C_UNK *);
M2C_UNK Sce_actor_set_remove_one2(M2C_UNK);
s32 Small_obj32_spawn_try();

/* Area routine, run once: unless story flag 0x200 is set, loads scene actor set 0xD and
 * drops its slot 0 again if the map cell at a fixed point has attribute 0x100. */
void St05_area0_phase7_run(void *event) {
    if (M2C_FIELD(event, u8 *, 4) == 0) {
        if (!(Small_obj32_spawn_try() & 0xFF)) {
            Sce_actor_set_spawn(0xD);
            if (Map_cell_attr_get(&D_80130984) == 0x100) {
                Sce_actor_set_remove_one2(0);
            }
        }
        M2C_FIELD(event, u8 *, 4) = 0xFFU;
    }
}

/* Area routine: on its first frame spawns actor set 14, then does nothing more. */
void St05_area2_phase7_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(14);
        evp->x4 = 0xFF;
    }
}

s32 Sce_flag_test(M2C_UNK);
s32 Map_cell_attr_get(M2C_UNK *);
M2C_UNK Sce_actor_set_remove_one2(M2C_UNK);
s32 Small_obj32_spawn_try();

/* Area routine, run once: unless story flag 0x200 is set, loads scene actor set 0xF and
 * drops its slot 0 if the map cell at a fixed point has attribute 0x100. With flag 0x209
 * set and 0x211 clear it also drops slots 5 and 6. */
void St05_area0_phase8_run(void *event) {
    if (M2C_FIELD(event, u8 *, 4) == 0) {
        if (!(Small_obj32_spawn_try() & 0xFF)) {
            Sce_actor_set_spawn(0xF);
            if (Map_cell_attr_get(&D_80130984) == 0x100) {
                Sce_actor_set_remove_one2(0);
            }
        }
        if ((Sce_flag_test(0x209) != 0) && (Sce_flag_test(0x211) == 0)) {
            Sce_actor_set_remove_one2(5);
            Sce_actor_set_remove_one2(6);
        }
        M2C_FIELD(event, u8 *, 4) = 0xFFU;
    }
}

/* Area routine: on its first frame spawns actor set 16, then does nothing more. */
void St05_area2_phase8_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(16);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 26, then does nothing more. */
void St05_area4_phase8_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(26);
        evp->x4 = 0xFF;
    }
}

s32 Sce_flag_test(M2C_UNK);
s32 Map_cell_attr_get(M2C_UNK *);
M2C_UNK Sce_actor_set_remove_one2(M2C_UNK);
s32 Small_obj32_spawn_try();

/* Area routine, run once: unless story flag 0x200 is set, loads scene actor set 0x11 and
 * drops its slot 0 if the map cell at a fixed point has attribute 0x100. With flag 0x209
 * set and 0x211 clear it also drops slots 5 and 6. */
void St05_area0_phase9_run(void *event) {
    if (M2C_FIELD(event, u8 *, 4) == 0) {
        if (!(Small_obj32_spawn_try() & 0xFF)) {
            Sce_actor_set_spawn(0x11);
            if (Map_cell_attr_get(&D_80130984) == 0x100) {
                Sce_actor_set_remove_one2(0);
            }
        }
        if ((Sce_flag_test(0x209) != 0) && (Sce_flag_test(0x211) == 0)) {
            Sce_actor_set_remove_one2(5);
            Sce_actor_set_remove_one2(6);
        }
        M2C_FIELD(event, u8 *, 4) = 0xFFU;
    }
}

/* Area routine: on its first frame spawns actor set 18, then does nothing more. */
void St05_area2_phase9_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(18);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 26, then does nothing more. */
void St05_area4_phase9_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(26);
        evp->x4 = 0xFF;
    }
}

s32 Sce_flag_test(M2C_UNK);
s32 Map_cell_attr_get(M2C_UNK *);
M2C_UNK Sce_actor_set_remove_one2(M2C_UNK);
s32 Small_obj32_spawn_try();

/* Area routine, run once: unless story flag 0x200 is set, loads scene actor set 0x13 and
 * drops its slot 0 if the map cell at a fixed point has attribute 0x100. With flag 0x209
 * set and 0x211 clear it also drops slots 5 and 6. */
void St05_area0_phase10_run(void *event) {
    if (M2C_FIELD(event, u8 *, 4) == 0) {
        if (!(Small_obj32_spawn_try() & 0xFF)) {
            Sce_actor_set_spawn(0x13);
            if (Map_cell_attr_get(&D_80130984) == 0x100) {
                Sce_actor_set_remove_one2(0);
            }
        }
        if ((Sce_flag_test(0x209) != 0) && (Sce_flag_test(0x211) == 0)) {
            Sce_actor_set_remove_one2(5);
            Sce_actor_set_remove_one2(6);
        }
        M2C_FIELD(event, u8 *, 4) = 0xFFU;
    }
}

/* Area routine: on its first frame spawns actor set 20, then does nothing more. */
void St05_area2_phase10_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(20);
        evp->x4 = 0xFF;
    }
}

/* Area routine: on its first frame spawns actor set 27, then does nothing more. */
void St05_area4_phase10_run(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        Sce_actor_set_spawn(27);
        evp->x4 = 0xFF;
    }
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_actor_set_remove_one2(M2C_UNK);

/* Area routine, run once: loads scene actor set 0x15, drops slots 5 and 7 if story
 * flag 0x234 is set and slots 4 and 6 if not, and sets flag 0x6F. */
void St05_area0_phase11_run(void *event) {
    M2C_UNK slot;

    if (M2C_FIELD(event, u8 *, 4) == 0) {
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
        M2C_FIELD(event, u8 *, 4) = 0xFFU;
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
s32 St05_area0_prep_run(void *arg) {
    extern Placement_801079D0 D_8013776C[], D_80137780[], D_801377D0[];
    extern Placement_801079D0 D_8013232C[], D_8013098C[];
    extern u8 D_800C1B88;
    u8 *Sce_actor_spawn_unslotted(void *);
    void Sce_flag_pick_2E0(s32);
    void Sce_karma_add(s32);
    M2C_UNK Sce_event_start();
    u8 *event = arg;
    u8 *first;

    switch (event[4]) {
    case 0:
        if (Sce_flag_test(0x200)) {
            break;
        }
        if (Sce_flag_test(0x204) && !Sce_flag_test(0x206)) {
            Sce_actor_spawn_unslotted(D_8013776C);
            Sce_actor_spawn_unslotted(&D_80137780[*(u16 *)0x1F800002 & 3]);
            Sce_actor_spawn_unslotted(&D_801377D0[(*(u16 *)0x1F800002 & 0x30) >> 4]);
            Sce_actor_set_spawn(0x16);
            Sce_flag_on(0x7E0);
            event[4] = 0xFE;
            return 1;
        }
        if (Sce_flag_test(0x212) && !Sce_flag_test(0x213)) {
            first = Sce_actor_spawn_unslotted(&D_8013232C[0]);
            *(u8 **)(first + 0xB8) = Sce_actor_spawn_unslotted(&D_8013232C[1]);
            Sce_actor_set_spawn(0x17);
            Sce_flag_on(0x235);
            Sce_flag_on(0x7E0);
            event[4] = 0xA;
            return 1;
        }
        if (Sce_flag_test(0x209) && !Sce_flag_test(0x211)) {
            Sce_actor_spawn_unslotted(&D_8013098C[0]);
            if (Sce_flag_test(0x20D)) {
                Sce_actor_spawn_unslotted(&D_8013098C[1]);
            }
            event[4] = 0xFF;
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
                D_800C1B88 = 1;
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
        event[4] = 0xFE;
        return 1;
    case 0xFF:
        Sce_flag_on(0x1FF);
        break;
    }
    event[4] = 0;
    Sce_flag_on(0x1FF);
    return 0;
}

/* Area routine that only sets story flag 0x1FF, so that the routine of the story phase
 * runs; returns 0. */
s32 St05_area1_prep_run(void *event) {
    M2C_FIELD(event, s8 *, 4) = 0;
    Sce_flag_on(0x1FF);
    return 0;
}

void *Actor_alloc();

/* Spawns two actors of kind 0x32, at places 0 and 1 (byte 0xC). */
void Actor32_pair_spawn(void) {
    s8 next;
    s8 place;
    void *actor;

    place = 0;
    do {
        actor = Actor_alloc();
        if (actor != NULL) {
            M2C_FIELD(actor, s8 *, 0) = 1;
            M2C_FIELD(actor, s8 *, 2) = 0x32;
            M2C_FIELD(actor, s8 *, 4) = 0;
            M2C_FIELD(actor, s8 *, 3) = 0;
            M2C_FIELD(actor, s8 *, 0xC) = place;
        }
        next = place + 1;
        place = next;
    } while (next < 2);
}

/* With story flag 0x200 set, spawns a small object of kind 0x32 and returns 1;
 * otherwise returns 0. */
s32 Small_obj32_spawn_try(void) {
    u8 *obj;

    if (Sce_flag_test(0x200)) {
        obj = Small_obj_alloc();
        if (obj != NULL) {
            obj[0] = 1;
            obj[2] = 0x32;
        }
        return 1;
    }
    return 0;
}

#include "stage_home_vec.h"

/* Changes the model of the map block that lies under one fixed position. */
void Map_spot_block_model_set(void) {
    extern HomeShortVec D_801002E0;
    void Map_block_model_set(s32, s32);
    HomeShortVec pos = D_801002E0;

    Map_block_model_set(Map_cell_get((M2C_UNK *)&pos), 0x80100000);
}

void Npc_main(u8 *work);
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
    actor->x15E = 0x4210;
}

RODATA_WORDS(D_801002E0, "0x0000FF00, 0x00001B00");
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
void Actor00_free(void *actor) {
    if (M2C_FIELD(actor, s8 *, 0xC) != 0) {
        M2C_FIELD(M2C_FIELD(actor, void **, 0x380), s8 *, 8) = 0;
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
void Actor00_act_die(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *piece;
    s16 i;
    u16 *point;
    s32 left;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        *(s16 *)(actor + 0x34C) = 0x40;
        *(s16 *)(actor + 0x4E) = 0x40;
        *(u16 *)(actor + 0x348) &= 0xFFFD;
        *(s16 *)(actor + 0x34E) = 0;
        actor[0xC] = 0;
        actor[0xAC] = 0;
        *(s16 *)(actor + 0x4C) = 0x30;
        for (i = 0; i < 6; i++) {
            piece = Effect_alloc();
            if (piece == 0) {
                break;
            }
            piece[0] = 3;
            piece[2] = 0x83;
            point = (u16 *)(actor + i * 8 + 0x180);
            *(u16 *)(piece + 0x1C) = point[0];
            *(u16 *)(piece + 0x1E) = point[1];
            *(u16 *)(piece + 0x20) = point[2];
        }
        ((s8 *)actor)[0xFB] = -1;
        ((s8 *)actor)[0x103] = -1;
        ((s8 *)actor)[0x107] = -1;
        ((s8 *)actor)[0x10B] = -1;
        ((s8 *)actor)[0x10F] = -1;
        Obj_drops_spawn(actor, actor + 0x180);
    case 1:
        left = *(u16 *)(state + 4) - 1;
        *(u16 *)(state + 4) = left;
        if ((s16)left <= 0) {
            actor[0xA] = 2;
        } else {
            *(s16 *)(actor + 0x46) = (*(u16 *)(actor + 0x4C) - left) * 2;
        }
    case 2:
        actor[0] |= 2;
        *(u16 *)(state + 6) = (*(u16 *)(state + 6) + 1) & 3;
        if (*(s16 *)(actor + 0x6E) <= 0 && *(u16 *)(state + 6) == 0) {
            actor[0] &= 0xFD;
        }
        Obj_move_by_heading(actor, 0, *(s16 *)(actor + 0x46) << 4, 0);
        *(u16 *)(actor + 0x16) -= 0x34;
        *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
        if (Obj_map_collide(actor) & 0x1000) {
            if (++actor[0xB] == 3) {
                *(s16 *)(state + 4) = 0x16;
                actor[0xA] = 3;
            } else {
                actor[0xA] = 1;
                actor[0] |= 2;
                *(s16 *)(actor + 0x4C) >>= 1;
                *(s16 *)(actor + 0x4E) >>= 1;
                *(s16 *)(state + 4) = *(s16 *)(actor + 0x4E);
            }
        }
        *(u16 *)(actor + 0x16) += 0x34;
        *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
        break;
    case 3:
        actor[0] ^= 2;
        if (--*(s16 *)(actor + 0x34C) < 0) {
            *(u16 *)(actor + 0x348) |= 1;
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

extern M2C_UNK Player_pos;

/* Action: turns until it faces the player; a variant below 2 that carries nothing turns its back on
 * the player instead. */
void Actor00_act_turn(u8 *actor) {
    u16 *flags = (u16 *)(actor + 0x348);
    s16 delta;

    switch (actor[0xA]) {
    case 0:
        actor[0xAC] = 1;
        actor[0xA] = 1;
        *(s16 *)(actor + 0x350) = 0;
    case 1:
        if (actor[3] < 2 && *(s8 *)(actor + 0xC) == 0) {
            delta = Vec_turn_step(&Player_pos, actor + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x66));
        } else {
            delta = Vec_turn_step(actor + 0x14, &Player_pos, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x66));
        }
        if (delta == 0) {
            *flags |= 1;
        } else {
            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + delta) & 0xFFF;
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
void Actor00_act_idle(u8 *actor) {
    u16 *flags = (u16 *)(actor + 0x348);
    s16 *timer;

    switch (actor[0xA]) {
    case 0:
        *(s16 *)(actor + 0x34C) = 0xE;
        actor[0xA] = 1;
        *(s16 *)(actor + 0x350) = 0;
        actor[0xAC] = 0xC;
    case 1:
        if (--*(s16 *)&flags[2] >= 0) {
            break;
        }
        flags[2] = (flags[1] & 0x1F) + 8;
        actor[0xA] = 2;
        actor[0xAC] = 0xD;
    case 2:
        if (--*(s16 *)&flags[2] >= 0) {
            break;
        }
        flags[2] = 7;
        actor[0xA] = 3;
        actor[0xAC] = 0xE;
    case 3:
        if (--*(s16 *)&flags[2] < 0) {
            flags[0] |= 1;
        }
        break;
    }
    if (flags[0] & 0x10) {
        actor[0xD] = 0;
        flags[0] |= 1;
    }
}

/* Action: stops being drawn (clears flag bit 2 of byte 0) and does nothing else. */
void Actor00_act_hide(u8 *actor) {
    *actor &= 0xFD;
}

/* Action in two halves, with steps 0 and 3 waiting for someone else to set the step: first rises for
 * eight frames, then later drops for eight frames and stops being drawn. */
void Actor00_act_rise_drop(UpdateActor *actor) {
    UpdateState *state = &actor->state;

    switch (actor->padA[0]) {
    case 1:
        actor->padA[0] = 2;
        actor->action = 0x11;
        actor->flags |= 2;
        M2C_FIELD(state, s16 *, 4) = 8;
        M2C_FIELD(state, s16 *, 8) = 0;
        M2C_FIELD(actor, s8 *, 0x10B) = -1;
        M2C_FIELD(actor, s8 *, 0x10F) = -1;
        /* fall through */
    case 2:
        M2C_FIELD(state, s16 *, 4)--;
        if (M2C_FIELD(state, s16 *, 4) < 0) {
            actor->padA[0] = 3;
            actor->action = 10;
        } else {
            actor->pos.y -= 4;
        }
        break;
    case 4:
        actor->padA[0] = 5;
        actor->action = 0x11;
        M2C_FIELD(state, s16 *, 4) = 8;
        /* fall through */
    case 5:
        M2C_FIELD(state, s16 *, 4)--;
        if (M2C_FIELD(state, s16 *, 4) < 0) {
            actor->padA[0] = 6;
            actor->flags &= ~2;
        } else {
            actor->pos.y += 8;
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
            *(u16 *)((u8 *)actor + 0xA) = 0;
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
            *(u16 *)((u8 *)actor + 0xA) = 0;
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
extern UpdateActor *D_80138094;
extern UpdateActor *D_801380A0[];
extern void Obj_throw_at(void *, void *, s32, s32);

/* Action: like the pop-up throw, but what it lifts is a shot that already exists (a pointer held by the
 * program). It turns to the object numbered by byte 0xE, throws the shot at a point 0x140 above that
 * object's first body point and clears bit 0x40 of byte 0xF of a further object, then drops and
 * hides. */
void Actor00_act_pop_throw_at(UpdateActor *actor) {
    UpdateActor *thrown = D_80138094;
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
            actor->rot.y = (actor->rot.y + Vec_turn_step(&actor->pos, &D_801380A0[((s8 *)actor)[0xE]]->pos, actor->rot.y, 0x40)) & 0xFFF;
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
            St03PartPose *part = (St03PartPose *)D_801380A0[((s8 *)actor)[0xE]];
            part->saved = part->pose;
        }
        ((St03PartPose *)D_801380A0[((s8 *)actor)[0xE]])->saved.y -= 0x140;
        Obj_throw_at(thrown, D_801380A0[((s8 *)actor)[0xE]], 0x18, 0);
        *(u8 *)((u8 *)D_801380A0[((s8 *)D_801380A0[((s8 *)actor)[0xE]])[0xD]] + 0xF) &= 0xBF;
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
            *(u16 *)((u8 *)actor + 0xA) = 0;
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
s32 Actor00_wander_pick(void *arg) {
    extern u8 Actor00_wander_weight_odd_tbl[];
    extern u8 Actor00_wander_weight_even_tbl[];
    u8 *actor = arg;
    s16 *work = (s16 *)(actor + 0x348);
    u8 *weight = Actor00_wander_weight_even_tbl;
    s16 sum;
    s16 i;
    s32 roll;

    if (actor[3] & 1) {
        weight = Actor00_wander_weight_odd_tbl;
    }
    sum = 0;
    roll = *(u16 *)(actor + 0x34A) & 0xF;
    for (i = 0; i < 6; i++, weight++) {
        sum += *weight;
        if (roll < sum) {
            break;
        }
    }
    switch (i) {
    case 0:
        *(s16 *)(actor + 0x66) = 0;
        break;
    case 1:
        *(s16 *)(actor + 0x66) = 6;
        break;
    case 2:
        *(s16 *)(actor + 0x66) = -6;
        break;
    case 3:
        actor[9] = 4;
        *(s16 *)(actor + 0xA) = 0;
        *(s16 *)(actor + 0x66) = 0x10;
        work[2] = 0x40;
        break;
    case 4:
        actor[9] = 4;
        *(s16 *)(actor + 0xA) = 0;
        *(s16 *)(actor + 0x66) = -0x10;
        work[2] = 0x40;
        break;
    default:
        actor[9] = 0;
        *(s16 *)(actor + 0xA) = 0;
        break;
    }
    return 1;
}

extern ActorVector D_80100384;
s32 Vec_heading(void *, void *);

/* Picks the reaction to this frame's hit: hurt, or once the damage adds up (or on a flagged heavy
 * hit, off the floor, or with no life) a leap forward or back away from where the hit came. Flashes
 * the actor. Always returns 1. */
s32 Actor00_hurt_pick(u8 *actor) {
    ActorVector zero = D_80100384;
    u8 *state = actor + 0x348;
    u32 hit = *(u32 *)(actor + 0x35C);
    s32 damage;
    s16 angle;

    damage = hit & 0xFFFFFF;
    if (damage && (hit & 0x38000000)) {
        if (*(s16 *)(actor + 0x6E) <= 0) {
            *(u16 *)(actor + 0x348) = (*(u16 *)(actor + 0x348) & 0xFFFB) | 8;
            damage = Actor_param_tbl[actor[2]][9];
        }
        if (*(u16 *)(actor + 0x348) & 8) {
            *(u16 *)(actor + 0x352) += damage;
            if ((*(u32 *)(actor + 0x35C) & 0x20000000) || *(s16 *)(actor + 0x352) >= Actor_param_tbl[actor[2]][9]
                || *(s16 *)(actor + 0x16) != Obj_ground_height_get(actor)) {
            if (*(u16 *)(state + 0x22) & 1) {
                angle = Vec_heading(actor + 0x14, state + 0x1C);
                if (((*(s16 *)(actor + 0x56) - angle + 0x400) & 0xFFF) < 0x800) {
                    actor[9] = 0xB;
                    *(u16 *)(actor + 0x56) = angle;
                } else {
                    actor[9] = 0xA;
                    *(u16 *)(actor + 0x56) = (angle + 0x800) & 0xFFF;
                }
            } else {
                angle = Vec_heading(&zero, state + 0x1C);
                if (((angle - *(s16 *)(actor + 0x56) + 0x400) & 0xFFF) < 0x800) {
                    actor[9] = 0xA;
                    *(u16 *)(actor + 0x56) = angle;
                } else {
                    actor[9] = 0xB;
                    *(u16 *)(actor + 0x56) = (angle + 0x800) & 0xFFF;
                }
            }
            *(u16 *)(state + 0xA) = 0;
            } else {
                actor[9] = 9;
            }
            *(u16 *)(actor + 0xA) = 0;
        }
        *(u16 *)(actor + 0x15E) = 0x7FFF;
    }
    return 1;
}

extern s32 (*Actor00_r1_mode_tbl[])();

/* Entry: runs the mode routine, then clears the hit word at 0x35C. */
void Actor00_r1_main(void *actor) {
    Actor00_r1_mode_tbl[M2C_FIELD(actor, u8 *, 8)]();
    M2C_FIELD(actor, s32 *, 0x35c) = 0;
}

extern u8 **Actor_param_tbl;
extern u8 D_80130ACC[];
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
    M2C_FIELD(work, u8 **, 0x78) = D_80130ACC;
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
s16  Angle_turn_step(s16, s16, s16);

/* Trap mode 2: frees the actor. */
void Actor00_r1_free(void) {
    ((void (*)())Actor_free)();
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

RODATA_FILE(02);
RODATA_WORDS(D_80100384, "0x00000000, 0x00000000");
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
extern u8 D_80130AD8[];
extern u8 D_80130ADC[][4];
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
            if (state->tick == D_80130AD8[actor->sub] && state->dropped < 3) {
                for (i = 0; i < 4; i++) {
                    effect = Effect_alloc();
                    if (effect == NULL) {
                        break;
                    }
                    effect[0] = 3;
                    effect[2] = 0x83;
                    effect[3] = 0;
                    *(s16 *)(effect + 0x1C) = actor->parts[D_80130ADC[actor->sub][i]].x;
                    *(s16 *)(effect + 0x1E) = actor->parts[D_80130ADC[actor->sub][i]].y - i * 0xC;
                    *(s16 *)(effect + 0x20) = actor->parts[D_80130ADC[actor->sub][i]].z;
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

extern u8 D_80130AEC[];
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
                    joint1 = work + D_80130AEC[i] * 8;
                    M2C_FIELD(part, u16 *, 0x1C) = M2C_FIELD(joint1, u16 *, 0x180);
                    joint2 = work + D_80130AEC[i] * 8;
                    M2C_FIELD(part, u16 *, 0x1E) = M2C_FIELD(joint2, u16 *, 0x182) - i * 12;
                    joint3 = work + D_80130AEC[i] * 8;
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

typedef struct { s16 x, y, z, pad; } ActorVec16;
typedef struct { s32 x, y, z, pad; } ActorVec32;
extern void (*Actor00_r3_mode_tbl[])();

/* Saves the last pose and runs the routine for mode byte 8. */
void Actor00_r3_main(u8 *actor) {
    *(ActorVec16 *)(actor + 0x2C) = *(ActorVec16 *)(actor + 0x14);
    *(ActorVec32 *)(actor + 0x34) = *(ActorVec32 *)(actor + 0x1C);
    *(ActorVec16 *)(actor + 0x5C) = *(ActorVec16 *)(actor + 0x54);
    Actor00_r3_mode_tbl[actor[8]](actor);
}

/* Mode 0 of routine 3: on its first frame adds the floor height under it to its height and starts
   animation 0xC; when that ends it goes to mode 1. */
void Actor00_r3_init(u8 *actor) {
    if (actor[9] == 0) {
        actor[0] |= 2;
        Obj_model_set((s32)actor, 0);
        *(s32 *)(actor + 0x158) = 0x02000200;
        *(s32 *)(actor + 0x15C) = 0x200;
        actor[0xC] = 0;
        *(s16 *)(actor + 0x15E) = 0x4210;
        *(s32 *)(actor + 0x78) = 0;
        *(s32 *)(actor + 0x20) = (*(s16 *)(actor + 0x16) += Obj_ground_height_get(actor)) << 16;
        ((UpdateActor *)actor)->prevPos = ((UpdateActor *)actor)->pos;
        ((UpdateActor *)actor)->prevFixed = ((UpdateActor *)actor)->fixed;
        ((UpdateActor *)actor)->prevRot = ((UpdateActor *)actor)->rot;
        Obj_anim_set(actor, 0xC, 0);
        actor[9]++;
    } else {
        if (*(s8 *)(actor + 0xA7) == -1) {
            actor[9] = 0;
            actor[8]++;
        }
        Obj_anim_step((UpdateActor *)actor);
    }
}

/* Mode 1: plays animation 0xD to its end, then animation 0x2A for 0x20 frames, then goes to mode 2. */
void Actor00_r3_play(u8 *work) {
    u8 step = work[9];

    switch (step) {
    case 0:
        Obj_anim_set(work, 0xD, 0);
        work[9]++;
        break;
    case 1:
        if (*(s8 *)(work + 0xA7) == -1) {
            work[9] = step + 1;
        }
        Obj_anim_step((UpdateActor *)work);
        break;
    case 2:
        Obj_anim_set(work, 0x2A, 0);
        work[9]++;
        break;
    case 3:
        if (++*(s8 *)(work + 0xC) == 0x20) {
            work[0xC] = 0;
            work[9] = 0;
            work[8]++;
        }
        Obj_anim_step((UpdateActor *)work);
        break;
    }
}

extern s8 D_800C4C4F;

/* Mode 2: holds animation 0x2A at step 7 for 15 frames (on the third it writes 3 to byte
   D_800C4C4F, byte 7 of the scene's record), then plays animation 0xE and frees the actor. */
void Actor00_r3_mode2(u8 *actor) {
    switch (actor[9]) {
    case 0:
        Obj_anim_set(actor, 0x2A, 7);
        if ((s8)++actor[0xC] == 3) {
            D_800C4C4F = 3;
        }
        if ((s8)actor[0xC] == 0xF) {
            actor[9]++;
        }
        break;
    case 1:
        Obj_anim_set(actor, 0xE, 0);
        actor[9]++;
        break;
    case 2:
        if (*(s8 *)(actor + 0xA7) == -1) {
            Actor_free(actor);
        }
        Obj_anim_step((UpdateActor *)actor);
        break;
    }
}

/* Entry: runs the mode routine. */
void Actor00_r5_main(u8 *obj) {
    Actor00_r5_mode_tbl[obj[0x8]](obj);
}

#include "stage_homing_vec.h"
extern u8 D_80130B18[];

/* Mode 0: loads the model, sets life to 0x80 and the body box, keeps a point 0x100 ahead of itself at 0x374,
   and starts action 0 in mode 1. */
void Actor00_r5_init(u8 *work) {
    HomingVec pos;

    work[0] |= 2;
    Obj_model_set((s32)work, 0);
    *(s32 *)(work + 0x158) = 0x02000200;
    *(s32 *)(work + 0x15C) = 0x200;
    *(s16 *)(work + 0x15E) = 0x4210;
    *(s16 *)(work + 0x368) = 0;
    *(s32 *)(work + 0x36C) = 0;
    pos = *(HomingVec *)(work + 0x1C);
    *(HomingSVec *)(work + 0x374) = *(HomingSVec *)(work + 0x14);
    Vec_move_by_heading(work + 0x374, &pos, *(s16 *)(work + 0x56), 0x100, 0, 0);
    *(s16 *)(work + 0x6E) = 0x80;
    *(s16 *)(work + 0xB0) = 0x80;
    *(s16 *)(work + 0xB2) = 0x80;
    *(u8 **)(work + 0x78) = D_80130B18;
    *(s32 *)(work + 0x10) = 0;
    *(s16 *)(work + 0x54) = 0;
    *(s16 *)(work + 0x58) = 0;
    *(s32 *)(work + 0x44) = 0;
    *(s32 *)(work + 0x48) = 0;
    work[8] = 1;
    work[9] = 0;
    *(s16 *)(work + 0xA) = 0;
    Obj_anim_set(work, 0, 0);
    Actor00_r5_play((UpdateActor *)work);
}

extern void (*Actor00_r5_act_tbl[])(void *);

/* Mode 1: saves the pose, runs the action, returns to action 0 when flag 1 is set, animates and draws
   the shadow. */
void Actor00_r5_play(UpdateActor *actor) {
    saveActorPose(actor);
    *(s16 *)((u8 *)actor + 0x36A) = rand();
    Actor00_r5_act_tbl[actor->step](actor);
    if (*(u16 *)((u8 *)actor + 0x368) & 1) {
        actor->step = 0;
        *(s16 *)((u8 *)actor + 0xA) = 0;
        *(u16 *)((u8 *)actor + 0x368) &= 0xFFFE;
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
void Actor00_r5_act_wait(u8 *actor) {
    u8 phase = actor[0xA];

    switch (phase) {
    case 0:
        actor[0xA] = phase + 1;
        actor[0x110] = 9;
        actor[0xAC] = 0;
        *(u16 *)(actor + 0x36C) = 0xA;
        break;
    case 1:
        if ((s16)--*(u16 *)(actor + 0x36C) < 0) {
            actor[0x110] = 0xA;
            *(u16 *)(actor + 0x36C) = 5;
            actor[0xA]++;
        }
        break;
    case 2:
        if ((s16)--*(u16 *)(actor + 0x36C) < 0) {
            actor[0x110] = 9;
            *(u16 *)(actor + 0x36C) = (*(u16 *)(actor + 0x36A) & 0x3F) + 0x10;
            actor[0xA]--;
        }
        break;
    }
}

/* Plays animation 0x13 once with face 0xA, then goes back to animation 0 with face 9. What the
   gesture is has not been seen. */
void Actor00_r5_act1(u8 *actor) {
    u8 state = actor[0xA];

    switch (state) {
    case 0:
        actor[0xA] = state + 1;
        actor[0xAC] = 0x13;
        actor[0x110] = 0xA;
        break;
    case 1:
        if (*(s8 *)(actor + 0xA7) < 0) {
            actor[0xAC] = 0;
            actor[0x110] = 9;
            actor[0xA]++;
        }
        break;
    case 2:
        break;
    }
}

/* Once: starts animation 0x21 with face 7 and plays sound 0xDA. */
void Actor00_r5_act3(void *actor) {
    u8 step;

    step = M2C_FIELD(actor, u8 *, 0xA);
    if (step == 0) {
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (step + 1);
        M2C_FIELD(actor, s8 *, 0xAC) = 0x21;
        Sound_call2(0xDA, actor + 0x14);
        M2C_FIELD(actor, s8 *, 0x110) = 7;
    }
}

#include "stage_home_spot.h"
extern HomeSpot D_80130B24[];
void Sce_flag_on(s32);

/* Walks, with blinking face and footstep sounds, to the spot its variant has in the table. Within
   about 45 units it stops and sets story flag 0x61A plus the variant. */
void Actor00_r5_act_walk(u8 *actor) {
    u16 speed;
    s32 dx;
    s32 dz;

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        actor[0xAC] = 2;
        *(s16 *)(actor + 0x44) = 0x80;
        speed = D_80130B24[actor[3]].speed;
        actor[0x110] = 9;
        *(s16 *)(actor + 0x36C) = 0xA;
        *(u16 *)(actor + 0x64) = speed;
        break;
    case 1:
        if (--*(s16 *)(actor + 0x36C) < 0) {
            if (actor[0x110] == 9) {
                actor[0x110] = 0xA;
                *(s16 *)(actor + 0x36C) = 5;
            } else {
                actor[0x110] = 9;
                *(s16 *)(actor + 0x36C) = (*(u16 *)(actor + 0x36A) & 0x1F) + 0x10;
            }
        }
        if (*(s8 *)(actor + 0xA6) != 0) {
            Sound_call2(0xD7, (s16 *)(actor + 0x14));
        }
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, &D_80130B24[actor[3]], *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x64))) & 0xFFF;
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
        dx = *(s16 *)(actor + 0x14) - D_80130B24[actor[3]].x;
        dz = *(s16 *)(actor + 0x18) - D_80130B24[actor[3]].z;
        if (dx * dx + dz * dz < 0x800) {
            actor[0xAC] = 0;
            *(s16 *)(actor + 0x44) = 0;
            actor[0xA]++;
            Sce_flag_on(actor[3] + 0x61A);
        }
        break;
    case 2:
        break;
    }
}

extern s32 (*Actor00_r6_mode_tbl[])();

/* Entry: runs the mode routine, then clears the hit word at 0x35C. */
void Actor00_r6_main(void *actor) {
    Actor00_r6_mode_tbl[M2C_FIELD(actor, u8 *, 8)]();
    M2C_FIELD(actor, s32 *, 0x35c) = 0;
}

extern u8 D_80130B60[];
void Actor00_r6_play(u8 *work);
/* Mode 0 of routine 6: loads the model, life, body box and sight probe. The variant picks the first
   action: 0 waits, 1 jumps back, 2 starts in action 3 (the one used when life is gone), 3 starts
   in action 5 with animation 0x21. */
void Actor00_r6_init(u8 *work) {
    work[0] |= 2;
    Obj_model_set((s32)work, 0);
    *(s32 *)(work + 0x158) = 0x02000200;
    *(s32 *)(work + 0x15C) = 0x200;
    *(s16 *)(work + 0x15E) = 0x4210;
    *(s16 *)(work + 0x54) = 0;
    *(s16 *)(work + 0x58) = 0;
    *(s32 *)(work + 0x64) = 0;
    *(s32 *)(work + 0x44) = 0;
    *(s32 *)(work + 0x48) = 0;
    *(u16 *)(work + 0x348) = 0xE;
    *(s32 *)(work + 0x34C) = 0;
    *(s32 *)(work + 0x350) = 0;
    *(s32 *)(work + 0x35C) = 0;
    *(s32 *)(work + 0x360) = 0;
    *(s16 *)(work + 0x37C) = 0;
    Sight_probe_init(work + 0x36C, 0, -0x60);
    *(s16 *)(work + 0xB2) = *(s16 *)(work + 0xB0) = *(s16 *)(work + 0x6E) = Actor_param_tbl[work[2]][0x18];
    *(u8 **)(work + 0x78) = D_80130B60;
    *(s32 *)(work + 0x10) = 0;
    switch (work[3]) {
    case 0:
        work[8] = 1;
        work[9] = 0;
        *(s16 *)(work + 0xA) = 0;
        Obj_anim_set(work, 0, 0);
        break;
    case 1:
        work[8] = 1;
        work[9] = 2;
        *(s16 *)(work + 0xA) = 0;
        Obj_anim_set(work, 0, 0);
        break;
    case 2:
        work[8] = 1;
        work[9] = 3;
        *(s16 *)(work + 0xA) = 0;
        Obj_anim_set(work, 0, 0);
        break;
    case 3:
        work[8] = 1;
        work[9] = 5;
        *(s16 *)(work + 0xA) = 0;
        Obj_anim_set(work, 0x21, 0);
        break;
    }
    Actor00_r6_play(work);
}

extern void (*Actor00_r6_act_tbl[])(u8 *);
s32 Sight_probe_check(s32, s32);
s32 Actor00_r6_damage_take(u8 *work);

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
void Actor00_r6_play(u8 *arg) {
    State_8010C37C *work;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->x15E = 0x4210;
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
        *(s16 *)(arg + 0xA) = 0;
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
                Hit_sphere_add(&work->mark, 0x28, 0, 0x8000, arg[1], work->markWork, 0x04000000, 0x800000, 0x80);
            } else {
                Hit_sphere_add(&work->mark, 0x28, 0, 0x8000, arg[1], work->markWork, 0x04000000, 0x800000, 0);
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
void Actor00_r6_act_wait(u8 *actor) {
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

extern u8 D_80130B6C[];
extern u8 D_80130B70[][4];

/* The action for no life left, as in routine 1: hops, can throw out pickups on later landings, then
   lies starting puffs (none after the third drop) until a hit with bit 0x20000000 starts a hop. Unlike
   routine 1 it frees the actor here once it is far away and not marked as on screen. */
void Actor00_r6_act_die(Actor_8010B0C4 *actor) {
    State_8010B0C4 *state = &actor->state;
    s32 i;
    u8 *effect;
    s32 hit;

    switch (actor->stage) {
    case 4:
        if (!(state->hit & 0x20000000)) {
            if (state->tick == D_80130B6C[actor->sub] && state->dropped < 3) {
                for (i = 0; i < 4; i++) {
                    effect = Effect_alloc();
                    if (effect == NULL) {
                        break;
                    }
                    effect[0] = 3;
                    effect[2] = 0x83;
                    effect[3] = 0;
                    *(s16 *)(effect + 0x1C) = actor->parts[D_80130B70[actor->sub][i]].x;
                    *(s16 *)(effect + 0x1E) = actor->parts[D_80130B70[actor->sub][i]].y - i * 0xC;
                    *(s16 *)(effect + 0x20) = actor->parts[D_80130B70[actor->sub][i]].z;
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
    if (*(u32 *)((u8 *)actor + 0x80) > 0x800000 && !(*((u8 *)actor + 6) & 0x80)) {
        Actor_free(actor);
    }
}

/* Runs away from the player, with footstep sounds: turns its heading to point away from them and moves forward.
   On a wall or a drop of more than 0x10 it goes back and turns round. On a frame where the random halfword is a
   multiple of 0x200 it changes to action 1, the leap forward. */
void Actor00_r6_act_back_away(u8 *actor) {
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
        if ((hit & 0xF00) || *(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E) > 0x10) {
            *(ActorVector *)(actor + 0x14) = *(ActorVector *)(actor + 0x2C);
            *(ActorFixed *)(actor + 0x1C) = *(ActorFixed *)(actor + 0x34);
            *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + 0x800) & 0xFFF;
        }
        if (!(*(u16 *)(state + 2) & 0x1FF)) {
            actor[9] = 1;
            *(s16 *)(actor + 0xA) = 0;
        }
        break;
    }
    if (actor[0xA4] == 0 || actor[0xA4] == 8) {
        Sound_call2(0xD7, (s16 *)(actor + 0x14));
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

extern u8 D_80130B88[];

/* Takes the damage in the hit word; only hits with a bit of 0x38000000 lower the life. At no life
   left it starts four puffs and sets action 3. Otherwise, with flag 8, a hit with bit 0x20000000 or
   enough added-up damage (parameter byte 0x19) turns the actor and sets action 2 (leap back) for a hit from
   the front or action 1 (leap forward) for one from behind. Flashes the colour. Returns 1 always. */
s32 Actor00_r6_damage_take(u8 *work) {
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
                    joint1 = work + D_80130B88[i] * 8;
                    M2C_FIELD(part, u16 *, 0x1C) = M2C_FIELD(joint1, u16 *, 0x180);
                    joint2 = work + D_80130B88[i] * 8;
                    M2C_FIELD(part, u16 *, 0x1E) = M2C_FIELD(joint2, u16 *, 0x182) - i * 12;
                    joint3 = work + D_80130B88[i] * 8;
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
s32 Npc_player_near_check(struct ACTOR_WORK *, s16, s32);
void Npc_talk_try(UpdateActor *);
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
    } else if (Npc_player_near_check((void *) actor, 0x40, 0x64) & 0xFF) {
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
        if (Npc_player_near_check(actor, 0x40, 0x64) & 0xFF) {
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
    } else if ((u8)Npc_player_near_check((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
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
        if ((u8)Npc_player_near_check((void *)actor, 0x40, 0x64)) {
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
        if (Npc_player_near_check(actor, 0x40, 0x64) & 0xFF) {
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

    if (Npc_player_near_check(actor, 0x40, 0x64) & 0xFF) {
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

/* A talk action of the townspeople: runs the routine for the talk step in byte 0x34B. */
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

/* A talk action of the townspeople: runs the routine for the talk step in byte 0x34B. */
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

/* A talk action of the townspeople: runs the routine for the talk step in byte 0x34B. */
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
void Npc_act_talk_save(u8 *actor) {
    Npc_talk_save_step_tbl[actor[0x34b]](actor);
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

/* A talk action of the townspeople: runs the routine for the talk step in byte 0x34B. */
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

/* Tests whether the point `ahead` world units in front of the object is within `range` of the player on both X and Z.
   Height is not looked at. */
s32 Npc_player_near_check(struct ACTOR_WORK *obj, s16 ahead, s32 range) {
    extern void Vec_offset_by_heading(void *, s32, s32, s32, s32);
    extern s16 Player_pos_z;
    u8 *work = (u8 *)obj;
    struct { s16 x0, x2, x4, x6, x8, xA, xC, xE; } ofs;
    s32 ox;
    s32 oz;
    s32 dx;
    s32 dz;

    Vec_offset_by_heading(&ofs, *(s16 *)(work + 0x56), (s16)(ahead << 4), 0, 0);
    ox = ofs.x2;
    oz = ofs.xA;
    dx = range + (*(u16 *)(work + 0x14) + ox - *(u16 *)&Player_pos);
    dz = range + (*(u16 *)(work + 0x18) + oz - *(u16 *)&Player_pos_z);
    if ((u16)dx < (u16)range * 2) {
        if ((u16)dz < (u16)range * 2) {
            return 1;
        }
    }
    return 0;
}

/* Entry: runs the mode routine. */
void Actor05_r3_main(u8 *obj) {
    Actor05_r3_mode_tbl[obj[0x8]](obj);
}

typedef struct { s32 w[4]; } Block8010FE4C;
extern void Actor05_r3_play(u8 *actor);

/* Mode 0 of routine 3: loads the model (by variant when that is not 0), clears the work fields, gives
   no life or body box, starts animation 2 and runs the first frame of mode 1. */
void Actor05_r3_init(u8 *actor) {
    u8 *sub = actor + 0x368;
    s32 saved[4];

    actor[0] |= 2;
    if (actor[3] != 0) {
        Obj_model_set((s32) actor, (s32) (actor + 3));
    } else {
        Obj_model_set((s32) actor, 0);
    }
    *(s32 *) (actor + 0x158) = 0x02000200;
    *(s32 *) (actor + 0x15C) = 0x200;
    *(s16 *) (actor + 0x15E) = 0x4210;
    *(s16 *) sub = 0;
    *(s32 *) (sub + 4) = 0;
    *(Block8010FE4C *) saved = *(Block8010FE4C *) (actor + 0x1C);
    *(s16 *) (sub + 0xC) = -0xDFC;
    *(s16 *) (sub + 0x10) = 0x190;
    *(s16 *) (sub + 0xE) = 0;
    *(s16 *) (sub + 0xA) = 0;
    *(s16 *) (actor + 0x54) = 0;
    *(s16 *) (actor + 0x58) = 0;
    *(s32 *) (actor + 0x44) = 0;
    *(s32 *) (actor + 0x48) = 0;
    *(s16 *) (actor + 0x6E) = 0;
    *(s16 *) (actor + 0xB0) = 0;
    *(s16 *) (actor + 0xB2) = 0;
    *(s32 *) (actor + 0x78) = 0;
    *(s32 *) (actor + 0x10) = 0;
    actor[8] = 1;
    actor[9] = 0;
    *(s16 *) (actor + 0xA) = 0;
    Obj_anim_set(actor, 2, 0);
    Actor05_r3_play(actor);
}

/* Mode 1: saves the pose, runs the action (flag 1 frees the actor), animates, hands the angle at
   0x372 to the model build (probably a turned head), draws the shadow and queues the actor for the
   test against solid objects. */
void Actor05_r3_play(u8 *actor) {
    extern void (*Actor05_r3_act_tbl[])(u8 *);
    void Obj_anim_set_pose(u8 *, s32, s32);
    void Obj_anim_step_pose(u8 *);
    void Obj_model_build_yaw(u8 *);

    actor[0xAD] = actor[0xAC];
    *(HomeShortVec *)(actor + 0x2C) = *(HomeShortVec *)(actor + 0x14);
    *(HomeLongVec *)(actor + 0x34) = *(HomeLongVec *)(actor + 0x1C);
    *(HomeShortVec *)(actor + 0x5C) = *(HomeShortVec *)(actor + 0x54);
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s16 *)(actor + 0x36A) = rand();
    Actor05_r3_act_tbl[actor[9]](actor);
    if (*(u16 *)(actor + 0x368) & 1) {
        Actor_free(actor);
        *(s16 *)(actor + 0xA) = 0;
        *(u16 *)(actor + 0x368) &= 0xFFFE;
    }
    if (actor[0xAD] != actor[0xAC]) {
        Obj_anim_set_pose(actor, actor[0xAC], 0);
    } else {
        Obj_anim_step_pose(actor);
    }
    *(s16 *)0x1F800132 = *(u16 *)(actor + 0x372);
    Obj_model_build_yaw(actor);
    if (actor[0] & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    Obj_solid_add((UpdateActor *)actor, 1, -1, 0);
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- func_801100BC alone has 144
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
void func_801100BC(void) {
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
void func_801100DC(BOSS_WORK *actor) {
    if (actor->phase == 0) {
        actor->phase++;
        actor->flags = 0;
    }
}

/* Action 1: plays animation 0x13 once, then changes to action 4. */
void func_801100FC(u8 *work) {
    switch (work[0xA]) {
    case 0:
        work[0xA]++;
        work[0xAC] = 0x13;
        break;
    case 1:
        if (*(s8 *)(work + 0xA7) < 0) {
            work[9] = 4;
            *(s16 *)(work + 0xA) = 0;
        }
        break;
    }
}

/* Action 2: plays animation 0x11 once, then returns to animation 0 and sets story flag 0x61F. */
void func_80110154(u8 *actor) {
    u8 state = actor[0xA];

    switch (state) {
    case 0:
        actor[0xA] = state + 1;
        actor[0xAC] = 0x11;
        break;
    case 1:
        if (*(s8 *)(actor + 0xA7) < 0) {
            actor[0xA] = state + 1;
            actor[0xAC] = 0;
            Sce_flag_on(0x61F);
        }
        break;
    case 2:
        break;
    }
}

/* Action 3: plays animation 0x12 once, then returns to animation 0. */
void func_801101C0(u8 *work) {
    u8 step = work[0xA];

    switch (step) {
    case 0:
        work[0xA] = step + 1;
        work[0xAC] = 0x12;
        break;
    case 1:
        if (*(s8 *)(work + 0xA7) < 0) {
            work[0xA] = step + 1;
            work[0xAC] = 0;
        }
        break;
    case 2:
        break;
    }
}

RODATA_FILE(04);
/* Action 5: with animation 1, turns toward the player for 0x28 frames; then, with animation 0, turns
   only the angle at 0x372 toward the player for 0x14 frames. */
void Actor05_r3_act_turn(u8 *actor) {
    u8 *work = actor + 0x368;
    u8 *player = (u8 *)&Player_work;
    s32 heading;

    switch (actor[0xA]) {
    case 0:
        actor[0xAC] = 1;
        *(s16 *)(actor + 0x64) = 0x20;
        actor[0xA]++;
        *(s16 *)(work + 4) = 0x28;
    case 1:
        *(s16 *)(actor + 0x56) = (*(s16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x64))) & 0xFFF;
        if (--*(s16 *)(work + 4) == 0) {
            actor[0xA]++;
        }
        break;
    case 2:
        actor[0xAC] = 0;
        actor[0xA]++;
        *(s16 *)(work + 4) = 0x14;
        break;
    case 3:
        heading = *(s16 *)(actor + 0x56) + *(s16 *)(work + 0xA);
        *(s16 *)(work + 0xA) = (*(s16 *)(work + 0xA) + Vec_turn_step(actor + 0x14, player + 0x14, heading & 0xFFF, *(s16 *)(actor + 0x64))) & 0xFFF;
        if (--*(s16 *)(work + 4) == 0) {
            actor[0xA]++;
        }
        break;
    case 4:
        break;
    }
}

#define actor_8010A914 ((u8 *)arg)
/* Talking animation: starts animation 0; plays animation 8 when the text system raises flag 0x200000 of
 * Moji_flag, and returns to animation 0 when that one ends. */
void func_80110344(void *arg) {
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
        if (*(s8 *)(actor_8010A914 + 0xA7) < 0) {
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
void Actor07_r7_main(u8 *actor) {
    *(W5Vec16 *)(actor + 0x2C) = *(W5Vec16 *)(actor + 0x14);
    *(W5Vec32 *)(actor + 0x34) = *(W5Vec32 *)(actor + 0x1C);
    *(W5Vec16 *)(actor + 0x5C) = *(W5Vec16 *)(actor + 0x54);
    Actor07_r7_mode_tbl[actor[8]](actor, &Scene_work, actor + 0x348);
    Shadow_queue_obj((UpdateActor *)actor, 0x100, 0x200, 0);
}

/* Mode 0: loads the model, puts the actor 0x4C0 above the floor under it, sets its downward speed to
   8.5 (16.16) and goes to mode 1. */
void Actor07_r7_init(u8 *actor, s32 unused, u8 *motion) {
    s32 y;

    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x78) = 0;
    y = *(u16 *)(actor + 0x16) + Obj_ground_height_get(actor) - 0x4C0;
    *(s16 *)(actor + 0x16) = y;
    *(s32 *)(actor + 0x20) = y << 16;
    *(s32 *)(motion + 4) = 0x88000;
    *(s16 *)(motion + 0) = 0;
    Obj_anim_set(actor, 0, 0);
    actor[8]++;
}

/* Mode 1: comes down, losing half a unit of speed every 16 frames. Once stopped, it waits for scene
   byte 9 to be 4 and the scene word at 0x10 to reach 0x79, then goes to mode 2. */
void Actor07_r7_play(UpdateActor *actor, void *scene, void *motion) {
    s32 speed;
    u16 timer;

    speed = M2C_FIELD(motion, s32 *, 4);
    if (speed > 0x8000) {
        actor->pos.y += speed >> 0x10;
        actor->fixed.y += M2C_FIELD(motion, s32 *, 4);
        timer = M2C_FIELD(motion, u16 *, 0) + 1;
        M2C_FIELD(motion, u16 *, 0) = timer;
        if ((s16) timer == 0x10) {
            M2C_FIELD(motion, u16 *, 0) = 0U;
            M2C_FIELD(motion, s32 *, 4) = (s32) (M2C_FIELD(motion, s32 *, 4) - 0x8000);
        }
    } else if ((M2C_FIELD(scene, u8 *, 9) == 4) && (M2C_FIELD(scene, s32 *, 0x10) >= 0x79)) {
        M2C_FIELD(motion, s16 *, 8) = 0;
        M2C_FIELD(motion, s16 *, 0xA) = 0xE;
        M2C_FIELD(motion, s16 *, 0xC) = 0;
        actor->routine += 1;
    }
    Obj_anim_step(actor);
}

/* Mode 2: raises an angle, ever faster, to 0x600 and hands it to the model build (which part turns is
   not known); on arrival sets scene byte 7. Goes to mode 3 when scene byte 9 is 6 and the scene word
   at 0x10 is over 0xA. */
void Actor07_r7_mode2(u8 *actor, u8 *scene, u8 *motion) {
    if (scene[7] == 0) {
        if (*(s16 *)(motion + 8) < 0x600) {
            s32 count = *(u16 *)(motion + 0xC);

            *(s16 *)(motion + 8) += *(u16 *)(motion + 0xA);
            *(u16 *)(motion + 0xC) = ++count;
            if (!(count & 3)) {
                *(u16 *)(motion + 0xA) += 0x14;
            }
        } else {
            *(u16 *)(motion + 8) = 0x600;
            *(u16 *)(motion + 0xA) = 0xE;
            *(u16 *)(motion + 0xC) = 0;
            scene[7] = 1;
        }
    }
    if (scene[9] == 6 && *(s32 *)(scene + 0x10) > 0xA) {
        actor[8]++;
    }
    Obj_anim_step_pose(actor);
    *(u16 *)0x1F800130 = *(u16 *)(motion + 8);
    Obj_model_build_yaw(actor);
}

void Obj_anim_step_pose(u8 *);
void Obj_model_build_yaw(u8 *);

/* Mode 3: brings the same angle back down to 0, ever faster. When scene byte 9 is 6 and the scene word
   at 0x10 reaches 0x33, sets the speed to 1.0 and goes to mode 4. */
void Actor07_r7_mode3(u8 *actor, u8 *scene, u8 *motion) {
    s16 angle;
    s32 unused[1];

    angle = *(s16 *)(motion + 8);
    if (angle > 0) {
        s32 count = *(u16 *)(motion + 0xC);
        s32 speed = *(u16 *)(motion + 0xA);
        count++;
        *(s16 *)(motion + 8) = angle - speed;
        *(u16 *)(motion + 0xC) = count;
        if (!(count & 3)) {
            *(u16 *)(motion + 0xA) += 0x14;
        }
    } else {
        *(s16 *)(motion + 8) = 0;
    }
    if (scene[9] == 6 && *(s32 *)(scene + 0x10) >= 0x33) {
        *(s16 *)motion = 0;
        *(s32 *)(motion + 4) = 0x10000;
        actor[8]++;
    }
    Obj_anim_step_pose(actor);
    *(u16 *)0x1F800130 = *(u16 *)(motion + 8);
    Obj_model_build_yaw(actor);
}

/* Mode 4: rises, gaining half a unit of speed every 5 frames. Nothing here ends it. */
void Actor07_r7_rise(u8 *actor, s32 unused, u8 *state) {
    s32 rise = *(s16 *)(state + 6);

    *(u16 *)(actor + 0x16) -= rise;
    *(s32 *)(actor + 0x20) -= *(s32 *)(state + 4);
    if ((s16)++*(u16 *)state == 5) {
        *(u16 *)state = 0;
        *(s32 *)(state + 4) += 0x8000;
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
    actor->x15E = 0x4210;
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
void Actor0C_r6_init(void *actor) {
    M2C_FIELD(actor, s8 *, 2) = 0;
    M2C_FIELD(actor, u8 *, 0) = (u8) (M2C_FIELD(actor, u8 *, 0) | 2);
    Obj_model_set((s32) actor, 0);
    M2C_FIELD(actor, s8 *, 2) = 0xC;
    M2C_FIELD(actor, s16 *, 0x15C) = 0x200;
    M2C_FIELD(actor, s16 *, 0x54) = 0;
    M2C_FIELD(actor, s16 *, 0x58) = 0;
    M2C_FIELD(actor, s32 *, 0x64) = 0;
    M2C_FIELD(actor, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(actor, s16 *, 0x348) = 1;
    M2C_FIELD(actor, s32 *, 0x34C) = 0;
    Obj_anim_set(actor, 9, 0);
    M2C_FIELD(actor, u8 *, 8) = (u8) (M2C_FIELD(actor, u8 *, 8) + 1);
}

/* Mode 1: byte 0xA picks a behaviour, set up when byte 0xB is 0: 0 walks forward; 1 stands and changes
   face at fixed counts; 2 spins round. The cue routines of scene 6 write both bytes. */
void Actor0C_r6_play(u8 *actor) {
    u8 *state = actor + 0x348;
    s32 count;

    if (actor[0xB] == 0) {
        actor[0xB] = 1;
        *(s16 *)(actor + 0x34C) = 0;
        switch (actor[0xA]) {
        case 0:
            actor[0xAC] = 9;
            actor[0x110] = 7;
            *(s16 *)(actor + 0x44) = 0xC0;
            Obj_move_by_heading(actor, 0xC0, 0, 0);
            break;
        case 1:
            actor[0xAC] = 0;
            actor[0x110] = 6;
            *(s16 *)(actor + 0x44) = 0;
            break;
        case 2:
            actor[0xAC] = 9;
            actor[0x110] = 7;
            break;
        }
    } else {
        count = *(u16 *)(actor + 0x34C) + 1;
        *(s16 *)(actor + 0x34C) = count;
        switch (actor[0xA]) {
        case 0:
            Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), 0, 0);
            break;
        case 1:
            if ((s16)count == 5 || (s16)count == 0xF) {
                actor[0x110] = 7;
            }
            if (*(s16 *)(state + 4) == 0xA || *(s16 *)(state + 4) == 0x14) {
                actor[0x110] = 6;
            }
            break;
        case 2:
            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + 0x100) & 0xFFF;
            break;
        }
    }
}

M2C_UNK Big_actor_free();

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

extern u8 D_80131374[];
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
    M2C_FIELD(actor, u8 **, 0x78) = D_80131374;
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
extern ActorFixed D_80137E80;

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
        D_80137E80.x = actor->head.x;
        D_80137E80.y = actor->head.y - 0x20;
        D_80137E80.z = actor->head.z;
        Camera_shot_start(&D_80137E80, 0x100, Vec_heading(&player->pos, &actor->pos) + 0x800, Camera_pitch);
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
void func_8011168C(ENEMY_WORK *actor) {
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
extern void (*D_8013136C[])();

/* Saves the pose and runs the routine for byte 8 from a table. In some programs no call or table reaches this
   function. */
void Actor10_r1_main(u8 *actor) {
    *(PoseVec16 *)(actor + 0x2C) = *(PoseVec16 *)(actor + 0x14);
    *(PoseVec32 *)(actor + 0x34) = *(PoseVec32 *)(actor + 0x1C);
    *(PoseVec16 *)(actor + 0x5C) = *(PoseVec16 *)(actor + 0x54);
    D_8013136C[actor[8]](actor);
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
    extern Matrix_80111898 D_80137E90;
    extern Matrix_80111898 D_80137EB0;
    extern Matrix_80111898 D_80137ED0;
    extern Matrix_80111898 D_80137EF0;
    extern Matrix_80111898 D_80137F10;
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
            RotMatrix(ANGLES_80111898, &D_80137E90);
            TransposeMatrix(&D_80137E90, &D_80137EB0);
            RotMatrix(&ANGLES_80111898[work->joint], &D_80137ED0);
            MulMatrix0(&D_80137E90, &D_80137ED0, &D_80137EF0);
            MulMatrix0(&D_80137EB0, &actor->matrices[work->joint], &D_80137F10);
            MulMatrix0(&D_80137EF0, &D_80137F10, &actor->matrices[work->joint]);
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
extern u8 D_801313BC[];
extern s32 D_80138024;

/* Sets up heading, model, sight probe and animation and finds the base (byte 0xD). Starts in mode 5 aiming when
 * bit 0x04 of the base's byte 0xF is set, else in play (variant 2 attacks in turns, the others wait), then creates
 * the actor of kind 0 that rides inside. */
void Actor1A_init(u8 *actor) {
    u8 *work = actor + 0x328;
    u8 *base;
    u8 *rider;
    s32 height;

    if (actor[3] & 0x40) {
        *(s16 *) (actor + 0x328) = 0x200;
    } else {
        *(s16 *) (actor + 0x328) = 0;
    }
    *(s16 *) (actor + 0x54) = 0;
    *(s16 *) (actor + 0x58) = 0;
    *(s32 *) (actor + 0x64) = 0;
    *(s32 *) (actor + 0x44) = 0;
    *(s32 *) (actor + 0x48) = 0;
    actor[0] |= 2;
    actor[3] &= 0x1F;
    *(u16 *) (actor + 0x56) = (actor[0xC] << 9) & 0xE00;
    actor[0xC] &= 0xF0;
    Obj_model_set((s32) actor, (s32) (actor + 3));
    *(s32 *) (actor + 0x158) = 0x02000200;
    *(s32 *) (actor + 0x15C) = 0x200;
    *(s32 *) (work + 4) = 0;
    *(s32 *) (work + 8) = 0;
    *(s32 *) (work + 0x14) = 0;
    *(s32 *) (work + 0x18) = 0;
    *(u16 *) work |= 0xB2;
    base = Obj_work_get(*(s8 *) (actor + 0xD));
    *(u8 **) (work + 0x34) = base;
    Sight_probe_init(work + 0x24, Actor_param_tbl[base[2]][0xF], -0x60);
    *(u8 **) (work + 0x3C) = work + 0x40;
    *(s16 *) (work + 0x40) = 0;
    *(s16 *) (work + 0x42) = 0;
    *(s32 *) (work + 0x48) = 0;
    *(s32 *) (work + 0x4C) = 0;
    *(s32 *) (work + 0x50) = 0;
    *(s32 *) (work + 0x54) = 0;
    *(s32 *) (work + 0x58) = 0;
    *(s32 *) (work + 0x5C) = 0;
    *(s16 *) (work + 0x38) = 0;
    *(s16 *) (actor + 0x6E) = 0;
    *(s16 *) (actor + 0xB0) = 0;
    *(s16 *) (actor + 0xB2) = 0;
    *(u8 **) (actor + 0x78) = D_801313BC;
    *(s32 *) (actor + 0x10) = 0;
    height = Obj_ground_height_get(actor);
    *(s16 *) (actor + 0x16) = height;
    *(s32 *) (actor + 0x20) = height << 16;
    if ((*(u8 **) (work + 0x34))[0xF] & 4) {
        actor[8] = 5;
        actor[9] = 4;
        *(s16 *) (actor + 0xA) = 0;
    } else {
        s32 type = actor[3];

        actor[8] = 1;
        if (type == 2) {
            actor[9] = 3;
            D_80138024 = type;
            *(s16 *) (actor + 0xA) = 0;
        } else {
            actor[9] = 1;
            *(s16 *) (actor + 0xA) = 0;
        }
    }
    Obj_anim_set(actor, 0, 0);
    *(s16 *) (actor + 0x15E) = 0x4210;
    rider = Actor_alloc();
    *(u8 **) (work + 0x44) = rider;
    if (rider) {
        rider[0] = 1;
        (*(u8 **) (work + 0x44))[2] = 0;
        (*(u8 **) (work + 0x44))[3] = 0x40;
        *(s32 *) (*(u8 **) (work + 0x44) + 8) = 0;
        *(s32 *) (*(u8 **) (work + 0x44) + 0xC) = 0;
        *(s32 *) (*(u8 **) (work + 0x44) + 0x1C) = *(s16 *) (actor + 0x180) << 16;
        *(s32 *) (*(u8 **) (work + 0x44) + 0x20) = (*(s16 *) (actor + 0x182) - 0x180) << 16;
        *(s32 *) (*(u8 **) (work + 0x44) + 0x24) = *(s16 *) (actor + 0x184) << 16;
        Vec_fixed_to_short(*(u8 **) (work + 0x44) + 0x1C, *(u8 **) (work + 0x44) + 0x14);
        *(Vec80111CEC *) (*(u8 **) (work + 0x44) + 0x54) = *(Vec80111CEC *) (actor + 0x54);
    }
}

RODATA_FILE(06);
/* Records whether the player is seen ahead (flag 0x100) and runs the action. When action 0, 6, 7 or 8 is done
 * comes 6 if alerted, else 0; after 1 or 3 comes 3 if alerted, else 1. The end of a catch (7) also lets a new
 * pass be picked after 240 frames. */
void Actor1A_play(u8 *actor) {
    typedef struct {
        u16 flags;
        u8 pad02[8];
        s16 wait;
        u8 pad0C[0x2C];
        s16 cooldown;
    } HunterWork;
    HunterWork *work = (HunterWork *)(actor + 0x328);
    s32 Sight_probe_check_heading();
    extern void (*Actor1A_act_tbl[])();
    extern s32 D_80138078;
    extern s32 D_80138080;

    if (Sight_probe_check_heading(actor + 0x34C, actor, *(s16 *)(actor + 0x56)) != 0) {
        work->flags |= 0x100;
    } else {
        work->flags &= 0xFEFF;
    }
    Actor1A_act_tbl[actor[9]](actor);
    if (work->flags & 1) {
        switch (actor[9]) {
        case 7:
            D_80138078 = 0;
            D_80138080 = 0xF0;
            /* fallthrough */
        case 0:
        case 6:
        case 8:
            if ((actor[0xE] & 1) || (work->flags & 0x100) || (actor[0xF] & 1)) {
                actor[9] = 6;
                actor[0xF] &= 0xFE;
            } else {
                actor[9] = 0;
            }
            break;
        case 1:
        case 3:
            if ((actor[0xE] & 1) || (work->flags & 0x100) || (actor[0xF] & 1)) {
                actor[9] = 3;
                actor[0xF] &= 0xFE;
            } else {
                actor[9] = 1;
                actor[0xF] &= 0xFE;
            }
            break;
        }
        *(s16 *)(actor + 0xA) = 0;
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
void Actor1A_mode5(u8 *work) {
    extern void (*Actor1A_act_tbl[])(u8 *);
    s32 Sight_probe_check_heading(u8 *, u8 *, s32);
    u8 *flags = work + 0x328;
    s16 wait;
    s16 cooldown;

    if (Sight_probe_check_heading(work + 0x34C, work, *(s16 *)(work + 0x56)) != 0) {
        *(u16 *)(work + 0x328) |= 0x100;
    } else {
        *(u16 *)(work + 0x328) &= 0xFEFF;
    }
    Actor1A_act_tbl[work[9]](work);
    if (*(u16 *)flags & 1) {
        work[9] = 1;
        *(s16 *)(work + 0xA) = 0;
        *(u16 *)flags &= 0xFFFE;
    }
    wait = *(s16 *)(flags + 0xA);
    if (wait != 0) {
        *(s16 *)(flags + 0xA) = wait - 1;
    }
    cooldown = *(s16 *)(flags + 0x38);
    if (cooldown != 0) {
        *(s16 *)(flags + 0x38) = cooldown - 1;
    }
}

/* Frees the actor and the rider that the init routine created for it. */
void Actor1A_free(void *actor) {
    Actor_free(actor);
    Actor_free(M2C_FIELD(actor, void **, 0x36C));
}

void Actor1A_act_wait();

/* Has no code of its own: only calls Actor1A_act_wait. */
void Actor1A_act0(void) {
    Actor1A_act_wait();
}

#include "stage_launch_vec.h"
extern LaunchSVec D_80137F30;
extern LaunchVec D_80137F38;

/* Turns to the heading of its base over 32 frames, then waits until it sees the player or is alerted (bit 0x01 of
   byte 0xE or 0xF) and marks itself done.
   Old-style because a caller above passes nothing. The line below lets the
   tool retype the earlier declaration to void:
void Actor1A_act_wait() {
*/
void Actor1A_act_wait(work)
    u8 *work;
{
    u8 *state = work + 0x328;

    switch (work[0xA]) {
    case 0:
        work[0xA]++;
        work[0xAC] = 0;
        *(s16 *)(work + 0x330) = 0;
        *(s16 *)(work + 0x32C) = 0x20;
        D_80137F30 = *(LaunchSVec *)(*(u8 **)(work + 0x35C) + 0x14);
        D_80137F38 = *(LaunchVec *)(*(u8 **)(work + 0x35C) + 0x1C);
        Vec_move_by_heading(&D_80137F30, &D_80137F38, *(s16 *)(*(u8 **)(work + 0x35C) + 0x56), 0x100, 0, 0);
        *(s16 *)(work + 0x66) = ((s32 (*)(void *, void *, s16, s16))Vec_turn_step)(work + 0x14, &D_80137F30, *(s16 *)(work + 0x56), 0x800) >> 5;
    case 1:
        if (--*(s16 *)(state + 4) < 0) {
            work[0xA]++;
            *(u16 *)(work + 0x56) = *(u16 *)(*(u8 **)(state + 0x34) + 0x56);
        } else {
            *(u16 *)(work + 0x56) = (*(u16 *)(work + 0x56) + *(u16 *)(work + 0x66)) & 0xFFF;
        }
    case 2:
        if ((*(u16 *)state & 0x100) || (work[0xF] & 1) || (work[0xE] & 1)) {
            *(u16 *)state |= 1;
        }
        break;
    }
}

/* Destroyed: stops the solid-object test, then throws the rider clear as a routine 1, variant 1 actor. At the end
 * drops the carried object if it has it (bit 0x40 of byte 0xF), leaves a blast and frees or hides itself. */
void Actor1A_act_die(u8 *actor) {
    u8 *work = actor + 0x328;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0xA;
        *(u16 *)(actor + 0x56) = *(u16 *)(*(u8 **)(actor + 0x35C) + 0x56);
        *(s16 *)(actor + 0x32C) = 0x3C;
        *(s16 *)(actor + 0x330) = 0;
        *(u16 *)(actor + 0x328) |= 0x40;
        Obj_riders_release(actor);
        (*(u8 **)(actor + 0x36C))[9] = 0xF;
    case 1:
        if (*(s16 *)(work + 4) == 0x2B) {
            *(u16 *)work &= 0xFF7F;
            (*(u8 **)(work + 0x44))[8] = 0;
            (*(u8 **)(work + 0x44))[3] = 1;
            (*(u8 **)(work + 0x44))[4] = 1;
            *(u16 *)(*(u8 **)(work + 0x44) + 0x56) = *(u16 *)(*(u8 **)(work + 0x34) + 0x56);
            *(ActorVector *)(*(u8 **)(work + 0x44) + 0x14) = *(ActorVector *)(actor + 0x188);
            *(s32 *)(*(u8 **)(work + 0x44) + 0x1C) = *(s16 *)(*(u8 **)(work + 0x44) + 0x14) << 16;
            *(s32 *)(*(u8 **)(work + 0x44) + 0x20) = *(s16 *)(*(u8 **)(work + 0x44) + 0x16) << 16;
            *(s32 *)(*(u8 **)(work + 0x44) + 0x24) = *(s16 *)(*(u8 **)(work + 0x44) + 0x18) << 16;
            Obj_move_by_heading(*(u8 **)(work + 0x44), -0x300, -0x400, 0);
            Sound_call2(0xE4, (s16 *)(actor + 0x14));
        }
        if (--*(s16 *)(work + 4) < 0) {
            if (actor[0xF] & 0x40) {
                D_80138094->step = 3;
                *(s16 *)((u8 *)D_80138094 + 0xA) = 0;
                D_80138094->pos = *(ActorVector *)(actor + 0x14);
                D_80138094->fixed = *(ActorFixed *)(actor + 0x1C);
            }
            if ((*(u8 **)(work + 0x4C) = Effect_alloc()) != 0) {
                (*(u8 **)(work + 0x4C))[0] = 5;
                (*(u8 **)(work + 0x4C))[2] = 0x80;
                (*(u8 **)(work + 0x4C))[3] = 0x42;
                *(ActorVector *)(*(u8 **)(work + 0x4C) + 0x38) = *(ActorVector *)(actor + 0x180);
            }
            if (*(u16 *)work & 0x200) {
                Actor_free(actor);
            }
            actor[0xF] = 0;
            actor[0] &= 0xFC;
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
    extern u8 D_801313D4[];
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
        ((Actor_801126CC *)D_801380A0[0])->bits |= 1;
        ((Actor_801126CC *)D_801380A0[1])->bits |= 1;
        ((Actor_801126CC *)D_801380A0[2])->bits |= 1;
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
            work->delay = D_801313D4[actor->slot];
        }
        break;
    case 3:
        *work->aim = (*work->aim + ((s32 (*)(void *, void *, s32, s32))Vec_pitch_step)(&actor->parts[work->arm], work->player + 0x3E8, *work->aim, 0x10)) & 0xFFF;
        if (D_80138024 == actor->slot && work->busy == 0 && actor->distance < 0xC80000) {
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
        } else if (D_80138024 == actor->slot) {
            actor->step++;
            work->delay = 0x1E;
        } else {
            work->flags |= 1;
            actor->bits &= ~1;
        }
        break;
    case 4:
        if (--work->delay < 0) {
            D_80138024 = (D_80138024 + 1) % 3;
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
    extern u32 D_801313C8[];
    extern u8 D_801313D8[];
    s16 Vec_pitch_step();
    s32 Vec_facing_check_fixed();
    M2C_UNK Sight_probe_reset(void *);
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
            work->timer = D_801313D8[actor->level];
        }
        break;
    case 3:
        *work->pitch = (*work->pitch + Vec_pitch_step(&actor->joints[work->gun], work->player + 0x3E8, *work->pitch, 0x10)) & 0xFFF;
        if (work->delay == 0 && actor->distance < D_801313C8[actor->level]) {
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
        turn = Vec_turn_step(&actor->pos, &D_801380A0[actor->partner]->pos, actor->angle, 0x20);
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
        if (((GreetActor_80113100 *)D_801380A0[actor->partner])->xE & 0x10) {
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
            ((GreetLeader_80113100 *)D_80138094)->step = 1;
            ((GreetLeader_80113100 *)D_80138094)->xA = 0;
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
#define W4TARGET ((u8 *)D_801380A0[*(s8 *)(work + 0xD)])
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
        *(s16 *)(work + 0x330) = 0;
        *(s16 *)(work + 0x32C) = 8;
        work[0xE] |= 0x80;
    case 1:
        turn = Vec_turn_step(work + 0x14, W4TARGET + 0x14, *(s16 *)(work + 0x56), 0x20);
        *(s16 *)(work + 0x56) = (*(u16 *)(work + 0x56) + turn) & 0xFFF;
        if (*(s16 *)(state + 4) == 0) {
            if (turn >= 0) {
                if (turn == 0) {
                if (W4TARGET[0xE] & 0x50) {
                    work[0xA] = 2;
                    W4SHOT[0xE] = work[0xD];
                    *(AimRot *)(W4SHOT + 0x54) = *(AimRot *)(work + 0x54);
                    *(s16 *)(W4SHOT + 0x16) = *(u16 *)(work + 0x182) - 0xD0;
                    *(s32 *)(W4SHOT + 0x20) = *(s16 *)(W4SHOT + 0x16) << 16;
                    W4SHOT[9] = 0x12;
                    *(s16 *)(W4SHOT + 0xA) = 0;
                }
            }
            }
        } else {
            (*(s16 *)(state + 4))--;
        }
        break;
    case 2:
        if (*(s8 *)(*(u8 **)(work + 0x36C) + 0xD) == 1) {
            work[0xA] = 3;
            work[0xAC] = 2;
            *(s16 *)(work + 0x32C) = 8;
            work[0xE] |= 0x10;
        }
        break;
    case 3:
        if (--*(s16 *)(work + 0x32C) < 0) {
            work[0xAC] = 0;
            work[0xE] &= 0x7F;
            *(u16 *)(work + 0x328) |= 1;
            work[0xE] &= 0xED;
        }
        break;
    }
}

s16 Vec_pitch_step();

/* In mode 5: once the base has bit 0x08 of its byte 0xF set, turns the body and pitches both arms at the player
 * until all three are on target, then goes to action 5. */
void Actor1A_act_aim(u8 *actor) {
    u8 *st = actor + 0x328;
    s16 turn;
    s16 left;
    s16 right;

    *(void **)(actor + 0x37C) = &Player_work;
    switch (actor[0xA]) {
    case 0:
        if (!((*(u8 **)(actor + 0x35C))[0xF] & 8)) {
            break;
        }
    case 1:
        actor[0xA]++;
        *(u16 *)st |= 4;
        *(s16 *)(st + 0x38) = 7;
        *(s16 *)(st + 8) = 0;
        Sound_call2(0xE1, (s16 *)(actor + 0x14));
        Sound_call2(0xE2, (s16 *)(actor + 0x14));
    case 2:
        turn = Vec_turn_step(actor + 0x14, (void *)(*(s32 *)(st + 0x54) + 0x3E8), *(s16 *)(actor + 0x56), 0x80);
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn) & 0xFFF;
        left = Vec_pitch_step(actor + 0x198, *(s32 *)(st + 0x54) + 0x3E8, *(s16 *)(st + 0x40), 0x80);
        *(u16 *)(st + 0x40) = (*(u16 *)(st + 0x40) + left) & 0xFFF;
        right = Vec_pitch_step(actor + 0x1A8, *(s32 *)(st + 0x54) + 0x3E8, *(s16 *)(st + 0x42), 0x80);
        *(u16 *)(st + 0x42) = (*(u16 *)(st + 0x42) + right) & 0xFFF;
        if (turn == 0 && left == 0 && right == 0) {
            actor[9] = 5;
            *(u16 *)(actor + 0xA) = 0;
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
    actor->x15E = 0x4210;
    *(s16 *)((u8 *)actor + 0x30A) = rand();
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
        body->shadow = *(ActorVector *)((u8 *)actor + 0x180);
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
void Actor1C_init(void *arg) {
    extern u8 *Actor1C_node_tbl[];
    extern s16 Actor1C_speed_tbl[];
    extern u16 Actor1C_accel_tbl[];
    extern s16 Actor1C_turn_rate_tbl[];
    extern u8 D_801317B4[];
    extern u8 D_801317B7[];
    extern u8 D_801317BA[];
    extern u8 D_8013143C[];
    extern s32 D_80138020;
    extern s32 D_80138080;
    extern Actor_801139EC *D_801380B8[];
    Actor_801139EC *actor = arg;
    Work_801139EC *work = (Work_801139EC *)((u8 *)arg + 0x308);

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
    actor->model = D_8013143C;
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
        work->path = (Path_801139EC *)Actor1C_node_tbl[actor->variant] + D_801317B4[actor->variant];
        work->pathEnd = (Path_801139EC *)Actor1C_node_tbl[actor->variant] + D_801317BA[actor->variant];
        work->lives = 3;
        work->time = work->path->time;
        work->unk42 = 0;
        work->height = work->path->height;
        work->course = D_801317B7[actor->variant];
        D_801380A0[actor->variant] = (void *)work->rider;
        D_801380B8[actor->variant] = actor;
        D_80138080 = 0;
        D_80138020 = *(u8 *)0x1F800000;
        if (actor->variant == 2) {
            D_80138094 = Shot_alloc();
            if (D_80138094 != NULL) {
                ((Actor_801139EC *)D_80138094)->flags = 1;
                ((Actor_801139EC *)D_80138094)->kind = 0xD;
                ((Actor_801139EC *)D_80138094)->variant = 0;
                ((Actor_801139EC *)D_801380A0[1])->setup.part.drawFlags |= 0x40;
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
    extern s32 D_80138078;
    extern s32 D_80138020;
    extern s32 D_80138080;
    extern Pair_80113E6C Actor1C_pair_tbl[];
    extern u8 Actor1C_run_next_tbl[];
    extern u32 D_80138028[];
    extern UpdateActor *D_801380A0[];
    extern Actor_80113E6C *D_801380B8[];
    extern Actor_80113E6C *D_80137F48;
    extern Actor_80113E6C *D_80137F4C;
    extern Actor_80113E6C *D_80137F50;
    extern Actor_80113E6C *D_80137F54;
    extern void (*Actor1C_act_tbl[])(u8 *);
    extern u8 Player_pos_fixed[];
    extern s16 Player_heading;
    s32 Vec_facing_check_fixed();
    s32 Actor1C_damage_take(u8 *);
    M2C_UNK Actor1C_path_reverse();
    Actor_80113E6C *actor = arg;
    State_80113E6C *state = &actor->state;
    s32 i;
    s32 dx, dz;

    if (D_80138078 == 0 && D_80138020 != *(u8 *)0x1F800000) {
        if (D_80138080 != 0) {
            D_80138080--;
        } else {
            for (i = 0; i < 3; i++) {
                D_80137F48 = (Actor_80113E6C *)D_801380A0[Actor1C_pair_tbl[i].first];
                D_80137F4C = (Actor_80113E6C *)D_801380A0[Actor1C_pair_tbl[i].second];
                dx = D_80137F48->pos.x - D_80137F4C->pos.x;
                dz = D_80137F48->pos.z - D_80137F4C->pos.z;
                D_80138028[i] = dx * dx + dz * dz;
            }
            for (i = 0; i < 3; i++) {
                if (D_80138028[i] <= 0x7FFFFF) {
                    D_80137F48 = (Actor_80113E6C *)D_801380A0[Actor1C_pair_tbl[i].first];
                    D_80137F4C = (Actor_80113E6C *)D_801380A0[Actor1C_pair_tbl[i].second];
                    D_80137F50 = D_801380B8[Actor1C_pair_tbl[i].first];
                    D_80137F54 = D_801380B8[Actor1C_pair_tbl[i].second];
                    if (((D_80137F48->bitsF | D_80137F4C->bitsF) & 0x40) &&
                        !(D_80137F48->bitsE & 0x4C) && !(D_80137F4C->bitsE & 0x4C)) {
                        D_80137F48->partner = Actor1C_pair_tbl[i].second;
                        D_80137F48->bitsE |= 2;
                        if (D_80137F48->bitsF & 0x40) {
                            D_80137F48->bitsE |= 0x80;
                            D_80137F48->stage = 8;
                            D_80137F50->stage = 0xA;
                        } else {
                            D_80137F48->stage = 7;
                            D_80137F50->stage = 0xA;
                        }
                        *(s16 *)&D_80137F48->step = 0;
                        *(s16 *)&D_80137F50->step = 0;
                        D_80137F4C->partner = Actor1C_pair_tbl[i].first;
                        D_80137F4C->bitsE |= 2;
                        if (D_80137F4C->bitsF & 0x40) {
                            D_80137F4C->bitsE |= 0x80;
                            D_80137F4C->stage = 8;
                            D_80137F54->stage = 0xA;
                        } else {
                            D_80137F4C->stage = 7;
                            D_80137F54->stage = 0xA;
                        }
                        *(s16 *)&D_80137F4C->step = 0;
                        *(s16 *)&D_80137F54->step = 0;
                        D_80138078 = 1;
                        break;
                    }
                }
            }
        }
        D_80138020 = *(u8 *)0x1F800000;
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

s32 Actor1C_damage_take(u8 *actor);
extern void (*Actor1C_act_tbl[])(u8 *);

/* Like the play routine without the pairing: sight check, damage, the current action (back to action 0
   when it is done) and the two countdown timers. */
void Actor1C_mode5(u8 *work) {
    u8 *state = work + 0x308;

    if (Sight_probe_check((s32)(work + 0x32C), (s32)work)) {
        *(u16 *)(work + 0x308) |= 0x10;
    } else {
        *(u16 *)(work + 0x308) &= 0xFFEF;
    }
    if (*(u16 *)state & 2) {
        Actor1C_damage_take(work);
    }
    Actor1C_act_tbl[work[9]](work);
    if (*(u16 *)state & 1) {
        work[9] = 0;
        *(s16 *)(work + 0xA) = 0;
        *(u16 *)state &= 0xFFFE;
    }
    if (*(s16 *)(state + 0xA) != 0) {
        (*(s16 *)(state + 0xA))--;
    }
    if (*(s16 *)(state + 0x52) != 0) {
        (*(s16 *)(state + 0x52))--;
    }
}

s32 Actor1C_wait_damage_take(u8 *actor);

/* Like the play routine without the pairing: sight check, damage, the current action (back to action 0
   when it is done) and the two countdown timers. */
void Actor1C_wait(u8 *work) {
    u8 *state = work + 0x308;

    if (Sight_probe_check((s32)(work + 0x32C), (s32)work)) {
        *(u16 *)(work + 0x308) |= 0x10;
    } else {
        *(u16 *)(work + 0x308) &= 0xFFEF;
    }
    if (*(u16 *)state & 2) {
        Actor1C_wait_damage_take(work);
    }
    Actor1C_act_tbl[work[9]](work);
    if (*(u16 *)state & 1) {
        work[9] = 0;
        *(s16 *)(work + 0xA) = 0;
        *(u16 *)state &= 0xFFFE;
    }
    if (*(s16 *)(state + 0xA) != 0) {
        (*(s16 *)(state + 0xA))--;
    }
    if (*(s16 *)(state + 0x52) != 0) {
        (*(s16 *)(state + 0x52))--;
    }
}

void Shot_free(void *work);

/* Frees this actor and removes its partner actor (mode 2, run once). Frees the extra shot too when the
   partner has bit 0x40 of byte 0xF. */
void Actor1C_free(u8 *actor) {
    u8 *object;

    Actor_free(actor);
    (*(u8 **)(actor + 0x33C))[8] = 2;
    object = *(u8 **)(actor + 0x33C);
    (*(void (****)(u8 *))0x1F800058)[object[2]][object[4]](object);
    if ((*(u8 **)(actor + 0x33C))[0xF] & 0x40) {
        Shot_free(D_80138094);
    }
}

/* Stands still for 60 frames, then reports done. */
void Actor1C_act_wait(u8 *actor) {
    u16 *state = (u16 *)(actor + 0x308);

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0;
        *(s16 *)(actor + 0x44) = 0;
        *(s16 *)(actor + 0x30C) = 0x3C;
        *(s16 *)(actor + 0x310) = 0;
        *(u16 *)(actor + 0x308) &= 0xFEFF;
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
void Actor1C_act_run(void *actor) {
    u8 variant;

    variant = M2C_FIELD(actor, u8 *, 3);
    M2C_FIELD(actor, u8 *, 0xA) = variant;
    Actor1C_run_variant_tbl[variant]();
}

extern s32 (*Actor1C_back_away_variant_tbl[])();

/* Drives along the node list: runs the variant's routine from Actor1C_back_away_variant_tbl. Actions 1 (forward) and 2 (backing up) are
   the same code with two tables. It also writes the variant into the step byte, which those routines do not
   use (they keep their step in byte 0xB). */
void Actor1C_act_back_away(void *actor) {
    u8 variant;

    variant = M2C_FIELD(actor, u8 *, 3);
    M2C_FIELD(actor, u8 *, 0xA) = variant;
    Actor1C_back_away_variant_tbl[variant]();
}

extern s16 Actor1C_speed_tbl[];

/* Turn at a junction: coasts, slowing to half of variant 0's speed, until it is inside the box of the
   node it just reached, then turns to the next node and reports done once it faces it. */
void Actor1C_act_turn(u8 *actor) {
    u8 *state = actor + 0x308;
    u8 *box;
    s16 turn;
    s32 px, pz, left, near;
    s16 width, depth;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        *(s16 *)(actor + 0x310) = 0;
        *(u16 *)(actor + 0x308) &= 0xFEFF;
    case 1:
        box = *(u8 **)(state + 0x3C);
        width = *(s16 *)(box + 8);
        left = *(s16 *)(box + 4) - (width >> 1);
        px = *(s16 *)(actor + 0x14) - left;
        depth = *(s16 *)(box + 0xA);
        near = *(s16 *)(box + 6) - (depth >> 1);
        pz = *(s16 *)(actor + 0x18) - near;
        if ((u32)px < width && (u32)pz < depth) {
            actor[0xA] = 2;
            goto turning;
        }
        if ((Actor1C_speed_tbl[0] >> 1) < *(s16 *)(actor + 0x44)) {
            *(s16 *)(actor + 0x44) -= *(u16 *)(actor + 0x4C);
        }
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), 0, 0);
        break;
    case 2:
    turning:
        if (((*(s16 *)(actor + 0x56) - (s16)Vec_heading(actor + 0x14, state + 0x40) + 0x200) & 0xFFF) < 0x400) {
            actor[0xA] = 3;
        }
    case 3:
        turn = Vec_turn_step(actor + 0x14, state + 0x40, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x66));
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn) & 0xFFF;
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), 0, 0);
        if (turn == 0) {
            *(u16 *)state |= 1;
            *(u8 *)(*(u8 **)(state + 0x34) + 0xE) &= 0xFB;
        }
        break;
    }
}

/* Turn at a junction while backing up: the same as the forward turn, moving backward and bringing its
   rear toward the next node. */
void Actor1C_act_back_turn(u8 *actor) {
    u8 *st = actor + 0x308;
    u8 *box;
    s16 turn;
    s32 dx, dz, heading;
    s16 width, depth;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        *(s16 *)(actor + 0x310) = 0;
        *(u16 *)(actor + 0x308) |= 0x100;
    case 1:
        box = *(u8 **)(st + 0x3C);
        width = *(s16 *)(box + 8);
        dx = *(s16 *)(actor + 0x14) - (*(s16 *)(box + 4) - (width >> 1));
        depth = *(s16 *)(box + 0xA);
        dz = *(s16 *)(actor + 0x18) - (*(s16 *)(box + 6) - (depth >> 1));
        if ((u32)dx < width && (u32)dz < depth) {
            actor[0xA] = 2;
        } else {
            if ((*(s16 *)Actor1C_speed_tbl >> 1) < *(s16 *)(actor + 0x44)) {
                *(s16 *)(actor + 0x44) -= *(u16 *)(actor + 0x4C);
            }
            Obj_move_by_heading(actor, -*(s16 *)(actor + 0x44), 0, 0);
            break;
        }
    case 2:
        heading = *(s16 *)(actor + 0x56);
        turn = Vec_turn_step(actor + 0x14, st + 0x40, (heading + 0x800) & 0xFFF, *(s16 *)(actor + 0x66));
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn) & 0xFFF;
        Obj_move_by_heading(actor, -*(s16 *)(actor + 0x44), 0, 0);
        if (turn == 0) {
            *(u16 *)st |= 1;
            *(u8 *)(*(u8 **)(st + 0x34) + 0xE) &= 0xFB;
        }
        break;
    }
}

/* Setting off: takes half of the variant's speed and animation 3, then after 5 frames animation 4 and
   reports done. It does not move here. */
void Actor1C_act_start(u8 *actor) {
    u16 *work = (u16 *)(actor + 0x308);

    s16 speed;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 3;
        speed = Actor1C_speed_tbl[actor[3]];
        *(s16 *)(actor + 0x30C) = 5;
        *(s16 *)(actor + 0x310) = 0;
        *(u16 *)(actor + 0x308) &= 0xFEFF;
        *(s16 *)(actor + 0x44) = speed >> 1;
    case 1:
        if ((s16)--work[2] < 0) {
            work[0] |= 1;
            actor[0xAC] = 4;
        }
        break;
    }
}

/* Brakes while going forward: slows to half of the variant's speed, then stops dead, waits 10 frames
   and reports done. */
void Actor1C_act_brake(u8 *actor) {
    u8 *state = actor + 0x308;
    s32 speed;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 5;
        *(s16 *)(actor + 0x310) = 0;
        *(u16 *)(actor + 0x308) &= 0xFEFF;
    case 1:
        if (((*(u16 *)&Actor1C_speed_tbl[actor[3]] << 16) >> 17) < *(s16 *)(actor + 0x44)) {
            *(s16 *)(actor + 0x44) = *(s16 *)(actor + 0x44) - *(u16 *)(actor + 0x4C);
            Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), 0, 0);
            break;
        }
        actor[0xA] = 2;
        actor[0xAC] = 6;
        *(s16 *)(actor + 0x44) = 0;
        *(s16 *)(state + 4) = 0xA;
    case 2:
        if ((s16)--*(u16 *)(state + 4) < 0) {
            *(u16 *)state |= 1;
        }
        break;
    }
}

/* Brakes while backing up: the same as the forward brake, moving backward. */
void Actor1C_act_back_brake(u8 *actor) {
    u8 *work = actor + 0x308;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 5;
        *(s16 *) (actor + 0x310) = 0;
        *(u16 *) (actor + 0x308) |= 0x100;
    case 1:
        if (*(s16 *) (actor + 0x44) > Actor1C_speed_tbl[actor[3]] >> 1) {
            *(s16 *) (actor + 0x44) -= *(u16 *) (actor + 0x4C);
            Obj_move_by_heading(actor, -*(s16 *) (actor + 0x44), 0, 0);
            break;
        }
        actor[0xA] = 2;
        actor[0xAC] = 6;
        *(s16 *) (actor + 0x44) = 0;
        *(s16 *) (work + 4) = 0xA;
    case 2:
        if ((s16) --*(u16 *) (work + 4) < 0) {
            *(u16 *) work |= 1;
        }
        break;
    }
}

/* Forward drive: turns toward the next node and speeds up; on reaching it picks a way out (a new
   direction starts the junction turn). When it sees the player and the cooldown is over, it reports
   done and turns its path around. */
void Actor1C_run_variant0(u8 *work) {
    extern u8 *Actor1C_node_tbl[];
    extern s16 Actor1C_speed_tbl[];
    extern u16 Actor1C_accel_tbl[];
    M2C_UNK Sight_probe_reset(void *);
    s32 Actor1C_path_exit_pick();
    M2C_UNK Actor1C_path_reverse();
    u8 *state = work + 0x308;
    u8 *node;
    s32 dx;
    s32 dz;
    s32 found;
    s8 side;
    u8 *owner;

    switch (work[0xB]) {
    case 0:
        work[0xB] = 1;
        *(s16 *)(work + 0x4C) = (s16)Actor1C_accel_tbl[work[3]] >> 1;
        *(s16 *)(work + 0x310) = 0;
        Sight_probe_reset(work + 0x32C);
        *(u16 *)(work + 0x308) &= 0xFEEF;
    case 1:
        node = *(u8 **)(state + 0x38);
        dx = *(s16 *)(work + 0x14) - *(s16 *)(node + 4);
        dz = *(s16 *)(work + 0x18) - *(s16 *)(node + 6);
        if (dx * dx + dz * dz <= 0x1FFFFF) {
            found = Actor1C_path_exit_pick(work);
            state[0x49] = *(u16 *)*(u8 **)(state + 0x38);
            *(u8 **)(state + 0x3C) = *(u8 **)(state + 0x38);
            node = Actor1C_node_tbl[work[3]] + *(s8 *)(*(u8 **)(state + 0x38) + (s16)found + 0xC) * 20;
            *(u8 **)(state + 0x38) = node;
            *(u16 *)(state + 0x40) = *(u16 *)(node + 4);
            *(s16 *)(state + 0x42) = 0;
            *(u16 *)(state + 0x44) = *(u16 *)(*(u8 **)(state + 0x38) + 6);
            side = found & 3;
            if (*(s8 *)(state + 0x4A) != side) {
                work[9] = 3;
                *(s16 *)(work + 0xA) = 0;
                owner = *(u8 **)(state + 0x34);
                owner[0xE] |= 4;
            }
            state[0x4A] = side;
            *(u16 *)state &= 0xFFEF;
        } else {
            *(s16 *)(work + 0x56) = (*(u16 *)(work + 0x56) + Vec_turn_step(work + 0x14, state + 0x40, *(s16 *)(work + 0x56), 0x800)) & 0xFFF;
        }
        if (*(s16 *)(work + 0x44) < Actor1C_speed_tbl[work[3]]) {
            *(u16 *)(work + 0x44) += *(u16 *)(work + 0x4C);
        }
        Obj_move_by_heading(work, *(s16 *)(work + 0x44), 0, 0);
        if (*(s16 *)(state + 0x52) == 0 && (*(u16 *)state & 0x10)) {
            *(u16 *)state |= 0x21;
            Actor1C_path_reverse(work);
        }
        break;
    }
}

extern u8 *Actor1C_node_tbl[];
extern u16 Actor1C_accel_tbl[];

/* Forward drive that never stops for the player: turns toward the next node, speeds up, and picks a way
   out at each node (a new direction starts the junction turn). */
void Actor1C_run_variant1(u8 *work) {
    u8 *part = work + 0x308;
    u8 *node;
    u8 *owner;
    s32 dx;
    s32 dz;
    s32 pick;
    s16 kind;

    switch (work[0xB]) {
    case 0:
        work[0xB] = 1;
        *(s16 *)(work + 0x4C) = (s16)Actor1C_accel_tbl[work[3]] >> 1;
        *(s16 *)(work + 0x310) = 0;
        *(u16 *)(work + 0x308) &= 0xFEFF;
    case 1:
        node = *(u8 **)(part + 0x38);
        dx = *(s16 *)(work + 0x14) - *(s16 *)(node + 4);
        dz = *(s16 *)(work + 0x18) - *(s16 *)(node + 6);
        if (dx * dx + dz * dz < 0x200000) {
            pick = Actor1C_path_exit_pick(work);
            part[0x49] = *(u16 *)*(u8 **)(part + 0x38);
            *(u8 **)(part + 0x3C) = *(u8 **)(part + 0x38);
            node = Actor1C_node_tbl[work[3]] + *(s8 *)(*(u8 **)(part + 0x38) + (s16)pick + 0xC) * 0x14;
            *(u8 **)(part + 0x38) = node;
            *(u16 *)(part + 0x40) = *(u16 *)(node + 4);
            *(s16 *)(part + 0x42) = 0;
            *(u16 *)(part + 0x44) = *(u16 *)(*(u8 **)(part + 0x38) + 6);
            kind = pick & 3;
            if (*(s8 *)(part + 0x4A) != kind) {
                work[9] = 3;
                *(s16 *)(work + 0xA) = 0;
                owner = *(u8 **)(part + 0x34);
                owner[0xE] |= 4;
            }
            part[0x4A] = kind;
        } else {
            *(u16 *)(work + 0x56) = (*(u16 *)(work + 0x56) + Vec_turn_step(work + 0x14, part + 0x40, *(s16 *)(work + 0x56), 0x800)) & 0xFFF;
        }
        if (*(s16 *)(work + 0x44) < Actor1C_speed_tbl[work[3]]) {
            *(s16 *)(work + 0x44) += *(u16 *)(work + 0x4C);
        }
        Obj_move_by_heading(work, *(s16 *)(work + 0x44), 0, 0);
        break;
    }
}

M2C_UNK Sight_probe_reset(void *);
s32 Actor1C_path_exit_pick();

/* Forward drive that reports done when it sees the player close (squared distance up to 0x120000) and
   the cooldown is over; otherwise follows the nodes like the other drive routines. */
void Actor1C_run_variant2(u8 *actor) {
    u8 *work = actor + 0x308;
    s32 dx;
    s32 dz;
    s32 found;
    s8 dir;
    u8 *node;
    u16 type;
    u16 speed;

    switch (actor[0xB]) {
    case 0:
        actor[0xB] = 1;
        speed = Actor1C_accel_tbl[actor[3]];
        *(s16 *)(actor + 0x310) = 0;
        *(s16 *)(actor + 0x4C) = (s16)speed >> 1;
        Sight_probe_reset(actor + 0x32C);
        *(u16 *)(actor + 0x308) &= 0xFEFF;
    case 1:
        dx = *(s16 *)(actor + 0x14) - *(s16 *)(*(u8 **)(work + 0x38) + 4);
        dz = *(s16 *)(actor + 0x18) - *(s16 *)(*(u8 **)(work + 0x38) + 6);
        if (dx * dx + dz * dz <= 0x1FFFFF) {
            found = Actor1C_path_exit_pick(actor);
            work[0x49] = *(u16 *)*(u8 **)(work + 0x38);
            *(u8 **)(work + 0x3C) = *(u8 **)(work + 0x38);
            node = Actor1C_node_tbl[actor[3]] + *(s8 *)(*(u8 **)(work + 0x38) + (s16)found + 0xC) * 0x14;
            *(u8 **)(work + 0x38) = node;
            *(u16 *)(work + 0x40) = *(u16 *)(node + 4);
            *(s16 *)(work + 0x42) = 0;
            *(u16 *)(work + 0x44) = *(u16 *)(*(u8 **)(work + 0x38) + 6);
            dir = found & 3;
            if (*(s8 *)(work + 0x4A) != dir) {
                actor[9] = 3;
                *(s16 *)(actor + 0xA) = 0;
                (*(u8 **)(work + 0x34))[0xE] |= 4;
            }
            work[0x4A] = dir;
            *(u16 *)work &= 0xFFEF;
        } else {
            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) +
                Vec_turn_step(actor + 0x14, work + 0x40, *(s16 *)(actor + 0x56), 0x800)) & 0xFFF;
        }
        if (*(s16 *)(actor + 0x44) < Actor1C_speed_tbl[actor[3]]) {
            *(s16 *)(actor + 0x44) += *(u16 *)(actor + 0x4C);
        }
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), 0, 0);
        if (*(s16 *)(work + 0x52) == 0 && (*(u16 *)work & 0x10) && *(u32 *)(actor + 0x80) <= 0x120000) {
            *(u16 *)work |= 0x21;
        }
        break;
    }
}

#include "stage_w5_path.h"

s32 Actor1C_path_branch_pick();
M2C_UNK Actor1C_path_reverse();

/* Backs along the node list, rear first. At a node with both a way straight on and a side way it backs
   straight past for a moment, stops, turns its path around and drives forward again; otherwise it picks
   a way out and keeps backing. */
void Actor1C_back_away_variant0(u8 *actor) {
    W5Path *st = (W5Path *)(actor + 0x308);
    W5Node *node;
    s32 dx;
    s32 dz;
    s32 dist = -1;
    s16 dir;
    s32 unused[2];

    switch (actor[0xB]) {
    case 0:
        actor[0xB] = 2;
        {
            u16 flags = st->flags | 0x100;

            *(s16 *)(actor + 0x4C) = (s16)Actor1C_accel_tbl[actor[3]] >> 1;
            st->flags = flags;
            if (flags & 0x40) {
            if (*(s8 *)(*(u8 **)(actor + 0x344) + ((*(s8 *)(actor + 0x352) + 2) & 3) + 0xC) != dist) {
                actor[0xB] = 3;
                *(u16 *)(actor + 0x358) |= 0x8000 >> ((*(s8 *)(actor + 0x353) + 2) & 3);
                goto check;
            }
            }
        }
        st->flags &= 0xFFBF;
    case 2:
        node = st->node;
        dx = *(s16 *)(actor + 0x14) - node->x;
        dz = *(s16 *)(actor + 0x18) - node->z;
        dist = dx * dx + dz * dz;
        if (dist <= 0x1FFFFF) {
            if ((s16)Actor1C_path_branch_pick(actor, dist) != 4) {
                actor[0xB] = 3;
                dir = st->dir;
            } else {
                dir = Actor1C_path_exit_pick(actor);
                if (st->dir != dir) {
                    actor[9] = 4;
                    *(u16 *)(actor + 0xA) = 0;
                    st->flags |= 0x40;
                    st->model[0xE] |= 4;
                }
            }
            st->nodeId = st->node->id;
            st->prevNode = st->node;
            st->node = (W5Node *)(Actor1C_node_tbl[actor[3]] + *(s8 *)((u8 *)st->node + dir + 0xC) * 0x14);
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
            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor + 0x14, &st->targetX, (*(s16 *)(actor + 0x56) + 0x800) & 0xFFF, 0x800)) & 0xFFF;
        }
        goto move;
    case 3:
    check:
        node = st->prevNode;
        dx = *(s16 *)(actor + 0x14) - node->x;
        dz = *(s16 *)(actor + 0x18) - node->z;
        dist = dx * dx + dz * dz;
        if (dist > 0x200000) {
            actor[0xB] = 4;
            actor[0xAC] = 6;
            *(s16 *)(actor + 0x44) = 0;
            st->timer = 0xA;
            goto wait;
        }
    move:
        if (*(s16 *)(actor + 0x44) < Actor1C_speed_tbl[actor[3]]) {
            *(u16 *)(actor + 0x44) += *(u16 *)(actor + 0x4C);
        }
        Obj_move_by_heading(actor, -*(s16 *)(actor + 0x44), 0, 0);
        break;
    case 4:
    wait:
        if (--st->timer < 0) {
            u16 flags;

            actor[9] = 5;
            *(u16 *)(actor + 0xA) = 0;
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
void Actor1C_back_away_variant2(u8 *actor) {
    W5Path *st = (W5Path *)(actor + 0x308);
    W5Node *node;
    s32 dx;
    s32 dz;
    s32 dist = -1;
    s16 dir;
    s32 unused[2];

    switch (actor[0xB]) {
    case 0:
        actor[0xB] = 2;
        {
            u16 flags = st->flags | 0x100;

            *(s16 *)(actor + 0x4C) = (s16)Actor1C_accel_tbl[actor[3]] >> 1;
            st->flags = flags;
            if (flags & 0x40) {
            if (*(s8 *)(*(u8 **)(actor + 0x344) + ((*(s8 *)(actor + 0x352) + 2) & 3) + 0xC) != dist) {
                actor[0xB] = 3;
                *(u16 *)(actor + 0x358) |= 0x8000 >> ((*(s8 *)(actor + 0x353) + 2) & 3);
                goto check;
            }
            }
        }
        st->flags &= 0xFFBF;
    case 2:
        node = st->node;
        dx = *(s16 *)(actor + 0x14) - node->x;
        dz = *(s16 *)(actor + 0x18) - node->z;
        dist = dx * dx + dz * dz;
        if (dist <= 0x1FFFFF) {
            if ((s16)Actor1C_path_branch_pick(actor, dist) != 4) {
                actor[0xB] = 3;
                dir = st->dir;
            } else {
                dir = Actor1C_path_exit_pick(actor);
                if (st->dir != dir) {
                    actor[9] = 4;
                    *(u16 *)(actor + 0xA) = 0;
                    st->flags |= 0x40;
                    st->model[0xE] |= 4;
                }
            }
            st->nodeId = st->node->id;
            st->prevNode = st->node;
            st->node = (W5Node *)(Actor1C_node_tbl[actor[3]] + *(s8 *)((u8 *)st->node + dir + 0xC) * 0x14);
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
            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor + 0x14, &st->targetX, (*(s16 *)(actor + 0x56) + 0x800) & 0xFFF, 0x800)) & 0xFFF;
        }
        goto move;
    case 3:
    check:
        node = st->prevNode;
        dx = *(s16 *)(actor + 0x14) - node->x;
        dz = *(s16 *)(actor + 0x18) - node->z;
        dist = dx * dx + dz * dz;
        if (dist > 0x200000) {
            actor[0xB] = 4;
            actor[0xAC] = 6;
            *(s16 *)(actor + 0x44) = 0;
            st->timer = 0xA;
            goto wait;
        }
    move:
        if (*(s16 *)(actor + 0x44) < Actor1C_speed_tbl[actor[3]]) {
            *(u16 *)(actor + 0x44) += *(u16 *)(actor + 0x4C);
        }
        Obj_move_by_heading(actor, -*(s16 *)(actor + 0x44), 0, 0);
        break;
    case 4:
    wait:
        if (--st->timer < 0) {
            u16 flags;

            actor[9] = 5;
            *(u16 *)(actor + 0xA) = 0;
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
void Actor1C_act_halt_near(u8 *work) {
    u8 *state = work + 0x308;
    u8 *held;

    switch (work[0xA]) {
    case 0:
        held = *(u8 **)(work + 0x33C);
        work[0xA] = 1;
        work[0xAC] = 6;
        *(s16 *)(work + 0x44) = 0;
        *(s16 *)(work + 0x30C) = 0xA;
        *(s16 *)(work + 0x310) = 0;
        held[0xE] |= 5;
        *(u16 *)(work + 0x308) &= 0xFEFF;
    case 1:
        if (--*(s16 *)(state + 4) < 0) {
            work[0xA] = 2;
            *(s16 *)(state + 4) = 0x78;
    case 2:
            if (--*(s16 *)(state + 4) < 0) {
                work[0xA] = 3;
    case 3:
                if (*(u32 *)(work + 0x80) > 0x120000) {
                    *(u16 *)state |= 1;
                    held = *(u8 **)(state + 0x34);
                    held[0xE] &= 0xFA;
                }
            }
        }
        break;
    }
}

/* Destroyed: the partner gets action 2; after 60 frames a blast, the actor is hidden (and freed when
   flag 0x200 is set) and its pickups are thrown out. */
void Actor1C_act_die(u8 *actor) {
    u8 *st = actor + 0x308;
    u8 *child;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0xD;
        *(s16 *)(actor + 0x30C) = 0x3C;
        *(s16 *)(actor + 0x310) = 0;
        (*(u8 **)(actor + 0x33C))[9] = 2;
        *(s16 *)(*(u8 **)(actor + 0x33C) + 0xA) = 0;
        *(u16 *)(actor + 0x308) &= 0xFEFF;
    case 1:
        if (--*(s16 *)(st + 4) < 0) {
            child = Effect_alloc();
            if (child != 0) {
                child[0] = 5;
                child[2] = 0x80;
                child[3] = 0x42;
                *(W5Vec16 *)(child + 0x38) = *(W5Vec16 *)(actor + 0x180);
            }
            if (*(u16 *)st & 0x200) {
                Actor_free(actor);
            }
            actor[0xE] = 0;
            actor[0xF] = 0;
            actor[0] &= 0xFC;
            Obj_drops_spawn(actor, actor + 0x14);
        }
        break;
    }
}

#include "stage_wait_state.h"

/* Stops while its partner is in the paired action: after 10 frames, reports done once bit 0x02 of the
   partner's byte 0xE is clear or bit 0x40 is set. */
void Actor1C_act_halt_pair(u8 *actor) {
    WaitState *state = (WaitState *)(actor + 0x308);

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 6;
        *(s16 *)(actor + 0x44) = 0;
        *(s16 *)(actor + 0x30C) = 0xA;
        *(s16 *)(actor + 0x310) = 0;
        *(u16 *)(actor + 0x308) &= 0xFEFF;
    case 1:
        if ((s16)--state->timer >= 0) {
            break;
        }
        actor[0xA] = 2;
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
s32 Actor1C_path_exit_pick(u8 *actor) {
    extern Sides_80115E98 D_801004E0;
    Sides_80115E98 sides = D_801004E0;
    Work_80115E98 *work = (Work_80115E98 *)(actor + 0x308);
    s16 i;
    s16 count;
    s16 pick;
    u8 *way;
    u32 side;

    if (actor[3] == 1) {
        side = (u32)((Vec_heading(actor + 0x14, &Player_pos) + 0x200) & 0xFFF) >> 10;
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
    if (actor[3] == 0) {
        way = &sides.open[(u32)((Vec_heading(actor + 0x14, &Player_pos) + 0x200) & 0xFFF) >> 10];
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
extern Found4 D_801004E0;

/* Used while backing: returns 4 unless the node goes on straight ahead and has a way to the left or
   right; then returns one of the side ways by the seed. The caller only tests for 4. */
s32 Actor1C_path_branch_pick(u8 *actor) {
    Found4 found = D_801004E0;
    s16 count = 0;
    s16 i;
    s16 pick;
    s32 slot;
    s32 next;

    slot = (*(s8 *)(actor + 0x352) - 1) & 3;
    if (*(s8 *)(*(u8 **)(actor + 0x340) + slot + 0xC) != -1) {
        found.b[slot] = 1;
        count = 1;
    }
    next = (*(s8 *)(actor + 0x352) + 1) & 3;
    if (*(s8 *)(*(u8 **)(actor + 0x340) + next + 0xC) != -1) {
        found.b[next] = 1;
        count++;
    }
    if (((Grid *)*(u8 **)(actor + 0x340))->cell[*(s8 *)(actor + 0x352)] == -1 || count == 0) {
        return 4;
    }
    pick = (*(u16 *)(actor + 0x30A) & 3) % count;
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
s32 Actor1C_damage_take(u8 *actor) {
    u8 *state = actor + 0x308;
    u32 hit = *(u32 *)(actor + 0x31C);
    s32 damage = hit & 0xFFFFFF;
    s16 health;

    if (damage != 0) {
        if (hit & 0x38000000) {
            (*(u8 **)(actor + 0x33C))[0xF] |= 1;
            health = *(s16 *)(actor + 0x6E);
            if (health > 0) {
                *(s16 *)(actor + 0xB2) = health;
                *(u16 *)(actor + 0x6E) -= damage;
                if (*(s16 *)(actor + 0x6E) > 0) {
                    goto alive;
                }
            }
            if (!(*(s8 *)(*(u8 **)(actor + 0x33C) + 0xE) & 0x80)) {
                Sound_call2(0xA2, (s16 *)(actor + 0x14));
                actor[9] = 8;
                *(s16 *)(actor + 0xA) = 0;
                *(u16 *)(actor + 0x308) = (*(u16 *)(actor + 0x308) & 0xFFFD) | 4;
                (*(u8 **)(actor + 0x33C))[0xE] = 0x40;
            } else {
            alive:
                Sound_call2(0xA0, (s16 *)(actor + 0x14));
            }
            *(s16 *)(actor + 0x15E) = 0x7FFF;
            (*(u8 **)(state + 0x34))[0xF] |= 2;
        } else {
            Sound_call2(0xA3, (s16 *)(actor + 0x14));
        }
    }
    return 1;
}

extern u8 D_801317CC[];
extern s32 D_801317D0[];
extern s32 D_80138020;
extern s32 D_80138078;
extern s32 D_80138080;
void Hud_bar_color_alloc(u8 *actor, s32 a, s32 b, s32 c, s32 d);
/* Damage for the waiting modes, from a life of its own at 0x35C. Reaching 0 sets story flag 0x605 (and
   the first time 0x610, with a message). While 0x605 is set, the actor joins mode 1 with the set-off
   action, its partner is restarted and a HUD panel is opened for it. Always returns 1. */
s32 Actor1C_wait_damage_take(u8 *actor) {
    u8 *st = actor + 0x308;
    s32 hit = *(s32 *)(actor + 0x31C) & 0xFFFFFF;

    if (hit != 0) {
        if (*(s32 *)(actor + 0x31C) & 0x38000000) {
            *(u8 *)(*(u8 **)(actor + 0x33C) + 0xF) |= 1;
            if ((*(s32 *)(actor + 0x35C) -= hit) <= 0 && !(*(s8 *)(*(u8 **)(actor + 0x33C) + 0xE) & 0x80)) {
                Sound_call2(0xA2, (s16 *)(actor + 0x14));
                Sce_flag_on(0x605);
                if (Sce_flag_test((M2C_UNK)0x610) == 0) {
                    MojiTaskExec2(4, 5);
                    Sce_flag_on(0x610);
                    D_80138078 = 0;
                    D_80138080 = 8;
                    D_80138020 = *(u8 *)0x1F800000;
                }
            } else {
                Sound_call2(0xA0, (s16 *)(actor + 0x14));
            }
            *(s16 *)(actor + 0x15E) = 0x7FFF;
            *(u8 *)(*(u8 **)(st + 0x34) + 0xF) |= 2;
        } else {
            Sound_call2(0xA3, (s16 *)(actor + 0x14));
        }
    }
    if (Sce_flag_test((M2C_UNK)0x605) != 0) {
        actor[8] = 1;
        actor[9] = 5;
        *(s16 *)(actor + 0xA) = 0;
        *(u8 *)(*(u8 **)(st + 0x34) + 9) = 0;
        *(u16 *)(*(u8 **)(st + 0x34) + 0xA) = 0;
        Hud_bar_color_alloc(actor, 0, D_801317CC[actor[3]], 0x60, D_801317D0[actor[3]]);
    }
    return 1;
}

#include "stage_swap_116528.h"

/* Turns the path around: the node ahead and the node behind change places, the target becomes the new
   node ahead and the direction is turned by two. */
M2C_UNK Actor1C_path_reverse(actor)
    u8 *actor;
{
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
void Actor4E_init(u8 *actor) {
    s32 startY;

    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x56) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x64) = 0x80;
    actor[0] |= 2;
    *(s16 *)(actor + 0x66) = (rand() & 0xF) - 8;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x01800180;
    *(s32 *)(actor + 0x15C) = 0x180;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x78) = 0;
    startY = Obj_ground_height_get(actor) - 0x64;
    *(s16 *)(actor + 0x16) = startY;
    *(s32 *)(actor + 0x20) = startY << 16;
    *(VecSt03 *)(actor + 0x364) = *(VecSt03 *)(actor + 0x14);
    *(s16 *)(actor + 0x6E) = 0;
    *(s16 *)(actor + 0xB0) = 0;
    *(s16 *)(actor + 0xB2) = 0;
    *(s16 *)(actor + 0x44) = 0x10;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x48) = 0;
    *(s16 *)(actor + 0x34C) = (rand() & 0x7F) | 1;
    Obj_anim_set(actor, 0, 0);
    actor[8] = 1;
    actor[0xB] = 0;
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
void Actor4E_return(u8 *work) {
    u8 *pos = work + 0x14;
    u8 *home = work + 0x364;

    M2C_FIELD(work, u32 *, 0x350) = Vec_distance((void *)pos, (void *)home) >> 7;
    switch (work[9]) {
    case 0:
        if (M2C_FIELD(work, u32 *, 0x350) < M2C_FIELD(work, s8 *, 0xD) || M2C_FIELD(work, s8 *, 0xD) == 0) {
            goto arrive;
        }
        work[9]++;
        break;
    case 1:
        M2C_FIELD(work, s16 *, 0x56) = (M2C_FIELD(work, u16 *, 0x56) + Vec_turn_step(pos, home, M2C_FIELD(work, s16 *, 0x56), M2C_FIELD(work, s16 *, 0x64))) & 0xFFF;
        if (M2C_FIELD(work, u32 *, 0x350) < 2) {
arrive:
            Actor4E_wander_set((void *)work);
            work[8] = 1;
            work[9] = 0;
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
void Actor24_r2_main(u8 *obj) {
    Actor24_r2_mode_tbl[obj[0x8]](obj);
}

typedef struct { s32 v[4]; } Fix80116A2C;
typedef struct { s16 x, y, z, pad; } Vec80116A2C;
extern u8 Actor24_r2_body_box[];
extern Fix80116A2C D_80137F58;
s32 Vec_move_by_heading(void *, void *, s32, s16, s32, s32);
void Actor24_r2_play(u8 *);

/* Sets up model, colour, life 0x80 and body box, keeps a point a short way ahead of it, goes to mode 1
   and runs the first frame. */
void Actor24_r2_init(u8 *actor) {
    u8 *work;

    actor[0] |= 2;
    work = actor + 0x348;
    if (actor[3] != 0) {
        Obj_model_set((s32)actor, (s32)(actor + 3));
    } else {
        Obj_model_set((s32)actor, 0);
    }
    *(s32 *)(actor + 0x158) = 0x021A021A;
    *(s32 *)(actor + 0x15C) = 0x21A;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s16 *)work = 0;
    *(s32 *)(work + 4) = 0;
    D_80137F58 = *(Fix80116A2C *)(actor + 0x1C);
    *(Vec80116A2C *)(work + 0xC) = *(Vec80116A2C *)(actor + 0x14);
    Vec_move_by_heading(work + 0xC, &D_80137F58, *(s16 *)(actor + 0x56), 0x100, 0, 0);
    *(s16 *)(work + 0xA) = 0;
    *(s16 *)(actor + 0x6E) = 0x80;
    *(s16 *)(actor + 0xB0) = 0x80;
    *(s16 *)(actor + 0xB2) = 0x80;
    *(u8 **)(actor + 0x78) = Actor24_r2_body_box;
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(s32 *)(actor + 0x10) = 0;
    actor[8] = 1;
    actor[9] = 0;
    *(s16 *)(actor + 0xA) = 0;
    Obj_anim_set(actor, 0, 0);
    Actor24_r2_play(actor);
}

typedef struct { s16 v[4]; } Vec80116B70;
typedef struct { s32 v[4]; } Long80116B70;
extern void (*Actor24_r2_act_tbl[])(u8 *);
extern void Obj_anim_set_pose(u8 *, s32, s32);

/* Mode 1: runs the action (back to action 0 when done), animates, applies the joint angle at 0x352,
   draws the shadow and queues itself for the test against solid objects. */
void Actor24_r2_play(u8 *actor) {
    actor[0xAD] = actor[0xAC];
    *(Vec80116B70 *) (actor + 0x2C) = *(Vec80116B70 *) (actor + 0x14);
    *(Long80116B70 *) (actor + 0x34) = *(Long80116B70 *) (actor + 0x1C);
    *(Vec80116B70 *) (actor + 0x5C) = *(Vec80116B70 *) (actor + 0x54);
    *(s16 *) (actor + 0x15E) = 0x4210;
    *(s16 *) (actor + 0x34A) = rand();
    Actor24_r2_act_tbl[actor[9]](actor);
    if (*(u16 *) (actor + 0x348) & 1) {
        actor[9] = 0;
        *(s16 *) (actor + 0xA) = 0;
        *(u16 *) (actor + 0x348) &= 0xFFFE;
    }
    if (actor[0xAD] != actor[0xAC]) {
        Obj_anim_set_pose(actor, actor[0xAC], 0);
    } else {
        Obj_anim_step_pose(actor);
    }
    *(u16 *) 0x1F800132 = *(u16 *) (actor + 0x352);
    Obj_model_build_yaw(actor);
    if (actor[0] & 2) {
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
void Actor24_r2_act1(void *arg) {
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
        if (*(s8 *)(actor_8010A914 + 0xA7) < 0) {
            actor_8010A914[0xA] = step - 1;
            actor_8010A914[0xAC] = 0;
        }
        break;
    }
}
#undef actor_8010A914

/* Keeps one joint turned toward the player (the angle at 0x352, the body heading stays). While bit 2 of
   byte 0xF is set, it uses animation 8 on message flag 0x200000 and 0 when the animation ends. */
void Actor24_r2_act_look(u8 *work) {
    u8 *state = work + 0x348;
    u8 *player = (u8 *)&Player_work;
    s16 turn;
    s32 facing;
    s32 offset;

    switch (work[0xA]) {
    case 0:
        work[0xA]++;
        work[0xAC] = 0;
        *(u16 *)(work + 0x64) = *(u16 *)(work + 0xC);
    case 1:
        facing = *(s16 *)(work + 0x56);
        offset = *(s16 *)(state + 0xA);
        turn = Vec_turn_step(work + 0x14, player + 0x14, (facing + offset) & 0xFFF, *(s16 *)(work + 0x64));
        *(u16 *)(state + 0xA) = (*(u16 *)(state + 0xA) + turn) & 0xFFF;
        break;
    }
    if (work[0xF] & 2) {
        if (*(s32 *)Moji_flag & 0x200000) {
            work[0xAC] = 8;
        } else if (*(s8 *)(work + 0xA7) < 0) {
            work[0xAC] = 0;
        }
    }
}

extern void (*D_80131820[])(AnimActor *);

/* Saves last frame's placement, runs the routine picked by the variant (byte 3), then
 * queues the shadow and steps the animation. The first call only sets byte 9. */
void Actor26_r3_main(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_80131820[actor->type](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->step != 0) {
        Obj_anim_step((UpdateActor *)actor);
    } else {
        actor->step++;
    }
}

RODATA_WORDS(D_801004E0, "0x00000000");
RODATA_FILE(08);
extern u8 D_800987B5;
void Actor26_r3_talk_init(u8 *arg0);
s32 func_801171D0(UpdateActor *update);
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
        if (func_801171D0(actor)) {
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
            if (D_800987B5 == 0x48) {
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

extern M2C_UNK D_80131824;

/* Set-up of the talking actor: model, colour, height from the floor, no life or body box, its size record
   at 0x10 and animation 0. */
void Actor26_r3_talk_init(u8 *actor) {
    s16 floorY;

    M2C_FIELD(actor, s16 *, 0x64) = 0x80;
    M2C_FIELD(actor, u8 *, 0) |= 2;
    Obj_model_set((s32) actor, 0);
    M2C_FIELD(actor, s32 *, 0x158) = 0x01D701D7;
    M2C_FIELD(actor, s32 *, 0x15C) = 0x1D7;
    M2C_FIELD(actor, s16 *, 0x15E) = 0x4210;
    M2C_FIELD(actor, s32 *, 0x78) = 0;
    floorY = Obj_ground_height_get(actor);
    M2C_FIELD(actor, s16 *, 0x16) = floorY;
    M2C_FIELD(actor, s32 *, 0x20) = (s32) (floorY << 0x10);
    M2C_FIELD(actor, s16 *, 0x6E) = 0;
    M2C_FIELD(actor, s16 *, 0xB0) = 0;
    M2C_FIELD(actor, s16 *, 0xB2) = 0;
    M2C_FIELD(actor, M2C_UNK **, 0x10) = &D_80131824;
    Obj_anim_set(actor, 0, 0);
    M2C_FIELD(actor, s8 *, 9) = 0;
}

extern NpcActor *Player_examine_obj;
extern s32 Camera_pitch;
extern ActorFixed D_80137F68;

/* If the player has examined this actor: sets its turn rate to 1/8 of the gap to the player, holds the
 * player (clears flag 2, sets bit 0x40 of 0xBD), starts a camera shot of the head and returns 1. */
s32 func_801171D0(UpdateActor *base) {
    NpcActor *actor = (NpcActor *)base;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    if (Player_examine_obj == actor) {
        actor->targetAngle = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x40;
        player->x184 = 0;
        D_80137F68.x = actor->head.x;
        D_80137F68.y = actor->head.y - 0x20;
        D_80137F68.z = actor->head.z;
        Camera_shot_start(&D_80137F68, 0x100, Vec_heading(&player->pos, &actor->pos) + 0x800, Camera_pitch);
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
void Actor28_r1_main(u8 *obj) {
    Actor28_r1_mode_tbl[obj[0x8]](obj);
}

extern u8 Actor28_r1_body_box[];

/* Mode 0: loads the model, sets life to 0x80 and the body box, keeps a point 0x100 ahead of itself at 0x374,
   and starts action 0 in mode 1. */
void Actor28_r1_init(u8 *work) {
    HomingVec pos;

    work[0] |= 2;
    Obj_model_set((s32)work, 0);
    *(s32 *)(work + 0x158) = 0x02000200;
    *(s32 *)(work + 0x15C) = 0x200;
    *(s16 *)(work + 0x15E) = 0x4210;
    *(s16 *)(work + 0x368) = 0;
    *(s32 *)(work + 0x36C) = 0;
    pos = *(HomingVec *)(work + 0x1C);
    *(HomingSVec *)(work + 0x374) = *(HomingSVec *)(work + 0x14);
    Vec_move_by_heading(work + 0x374, &pos, *(s16 *)(work + 0x56), 0x100, 0, 0);
    *(s16 *)(work + 0x6E) = 0x80;
    *(s16 *)(work + 0xB0) = 0x80;
    *(s16 *)(work + 0xB2) = 0x80;
    *(u8 **)(work + 0x78) = Actor28_r1_body_box;
    *(s32 *)(work + 0x10) = 0;
    *(s16 *)(work + 0x54) = 0;
    *(s16 *)(work + 0x58) = 0;
    *(s32 *)(work + 0x44) = 0;
    *(s32 *)(work + 0x48) = 0;
    work[8] = 1;
    work[9] = 0;
    *(s16 *)(work + 0xA) = 0;
    Obj_anim_set(work, 0, 0);
    Actor28_r1_play((UpdateActor *)work);
}

extern void (*Actor28_r1_act_tbl[])(void *);

/* Mode 1: saves the pose, runs the action, returns to action 0 when flag 1 is set, animates and draws
   the shadow. */
void Actor28_r1_play(UpdateActor *actor) {
    saveActorPose(actor);
    *(s16 *)((u8 *)actor + 0x36A) = rand();
    Actor28_r1_act_tbl[actor->step](actor);
    if (*(u16 *)((u8 *)actor + 0x368) & 1) {
        actor->step = 0;
        *(s16 *)((u8 *)actor + 0xA) = 0;
        *(u16 *)((u8 *)actor + 0x368) &= 0xFFFE;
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
void Actor28_r1_act1(u8 *actor) {
    u8 state = actor[0xA];

    switch (state) {
    case 0:
        actor[0xA] = state + 1;
        actor[0xAC] = 0x11;
        break;
    case 1:
        if (*(s8 *)(actor + 0xA7) < 0) {
            actor[0xAC] = 0;
            actor[0xA]++;
            *(u16 *)(actor + 0x36C) = (*(u16 *)(actor + 0x36A) & 0x1F) + 0x10;
        }
        break;
    case 2:
        if (--*(s16 *)(actor + 0x36C) < 0) {
            actor[0xAC] = 0x11;
            actor[0xA]--;
        }
        break;
    }
}

extern u8 Actor28_r1_turn_target[];
/* Waits for the animation to end, then turns toward a fixed point from a table and stays there. */
void Actor28_r1_act_turn(u8 *work) {
    u8 step = work[0xA];
    s16 turn;

    switch (step) {
    case 0:
        if (*(s8 *)(work + 0xA7) >= 0) {
            break;
        }
        work[0xA] = step + 1;
        work[0xAC] = 0x10;
        *(s16 *)(work + 0x64) = 0x1E;
    case 1:
        turn = Vec_turn_step(work + 0x14, Actor28_r1_turn_target, *(s16 *)(work + 0x56), *(s16 *)(work + 0x64));
        if (turn != 0) {
            *(s16 *)(work + 0x56) = (*(u16 *)(work + 0x56) + turn) & 0xFFF;
        } else {
            work[0xA]++;
        }
        break;
    case 2:
        break;
    }
}

extern s16 Actor28_r1_walk_target[];
extern s16 D_80131864;

/* After 16 frames, walks to a fixed point from a table with a sound on marked frames, and stops there. */
void Actor28_r1_act_walk(u8 *actor) {
    s32 dx;
    s32 dz;

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        actor[0xAC] = 0x12;
        *(s16 *)(actor + 0x36C) = 0x10;
        break;
    case 1:
        if (--*(s16 *)(actor + 0x36C) < 0) {
            actor[0xAC] = 1;
            *(s16 *)(actor + 0x44) = 0x38;
            *(s16 *)(actor + 0x64) = 0x20;
            actor[0xA]++;
        }
        break;
    case 2:
        if (*(s8 *)(actor + 0xA6) != 0) {
            Sound_call(0x111, 0, 0);
        }
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, Actor28_r1_walk_target, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x64))) & 0xFFF;
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
        dx = *(s16 *)(actor + 0x14) - Actor28_r1_walk_target[0];
        dz = *(s16 *)(actor + 0x18) - D_80131864;
        if (dx * dx + dz * dz < 0x800) {
            actor[0xAC] = 0;
            *(s16 *)(actor + 0x44) = 0;
            actor[0xA]++;
        }
        break;
    }
}

#include "stage_trail_transform.h"

extern void (*Actor2A_mode_tbl[])(u8 *);

/* Frame routine of actor kind 0x2A: keeps last frame's positions and angles, runs the
 * routine of its mode, draws the shadow while bit 1 of the flags is set and queues the
 * actor for the test against solid objects. */
void Actor2A_main(u8 *actor) {
    s32 unused[2];

    *(u16 *)(actor + 0x15E) = 0x4210;
    *(TrailPos *)(actor + 0x5C) = *(TrailPos *)(actor + 0x54);
    *(TrailFixed *)(actor + 0x34) = *(TrailFixed *)(actor + 0x1C);
    *(TrailPos *)(actor + 0x2C) = *(TrailPos *)(actor + 0x14);
    Actor2A_mode_tbl[actor[8]](actor);
    if (actor[0] & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x100, 0);
    }
    Obj_solid_add((UpdateActor *)actor, 3, -1, 0);
}

extern s32 D_8013808C;
extern u8 D_801318C0[];
extern u8 D_801318CC[];
extern s32 D_80131894_[][2] asm("D_80131894");

/* Sets the actor up where it is, on the floor and heading 0x400, and starts idle
 * animation 0. 0xD is the idle animation's number and 0xE its frame count, which starts
 * full so that the first frame of play picks again. The actor keeps a pointer to itself
 * in a word of the program. */
void Actor2A_init(u8 *actor) {
    s16 floorY;

    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    *(u8 **)(actor + 0x78) = D_801318CC;
    *(u8 **)(actor + 0x10) = D_801318C0;
    floorY = Obj_ground_height_get(actor);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s16 *)(actor + 0x16) = floorY;
    *(s16 *)(actor + 0x56) = 0x400;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x44) = 0;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x48) = 0;
    *(s16 *)(actor + 0x4C) = 0;
    *(s16 *)(actor + 0x4E) = 0;
    *(s16 *)(actor + 0x50) = 0;
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    actor[0xD] = 0;
    *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0x14) << 16;
    *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
    *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
    actor[0xE] = *(s32 *)D_80131894_;
    Obj_anim_set(actor, ((s32 *)D_80131894_)[*(s8 *)(actor + 0xD) * 2 - 1], 0);
    D_8013808C = (s32)actor;
    actor[8]++;
}

extern u8 D_80131898[];
extern s32 D_80131898_w asm("D_80131898");
extern s32 D_801318A0;
extern s32 D_80131890;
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
void Actor2A_play(u8 *actor) {
    u8 *player = (u8 *)&Player_work;
    s32 (*idle)[2] = D_80131894_;

    if ((s8)actor[0xE]++ == idle[*(s8 *)(actor + 0xD)][0]) {
        switch (*(s8 *)(actor + 0xD)) {
        case 0:
            if (!(rand() & 3)) {
                actor[0xD] = 1;
                Obj_anim_set(actor, D_80131898_w, 0);
            } else if (!(rand() & 3)) {
                actor[0xD] = 4;
                actor[8] = 2;
                Obj_anim_set(actor, ((AnimList *)((s32 *)idle - 1))->e[*(s8 *)(actor + 0xD)].frames, 0);
            } else {
                Sound_call2(0x16F, (s16 *)(actor + 0x14));
            }
            break;
        case 1:
            actor[0xD] = 2;
            Obj_anim_set(actor, D_801318A0, 0);
            break;
        case 2:
            if (!(rand() & 1)) {
                actor[0xD] = 3;
            }
            Obj_anim_set(actor, ((AnimList *)((s32 *)idle - 1))->e[*(s8 *)(actor + 0xD)].frames, 0);
            break;
        case 3:
            actor[0xD] = 0;
            Obj_anim_set(actor, D_80131890, 0);
            Sound_call2(0x16F, (s16 *)(actor + 0x14));
            break;
        }
        actor[0xE] = 0;
    } else {
        if ((*(u32 *)(actor + 0xC) & 0xFFFF00) == 0x80200) {
            Sound_call2(0x171, (s16 *)(actor + 0x14));
        }
        Obj_anim_step((UpdateActor *)actor);
    }
    if (*(u8 **)(player + 0x184) == actor) {
        *(u8 **)(player + 0x184) = 0;
        actor[0xD] = 0;
        Obj_anim_set(actor, D_80131890, 0);
        if (Sce_flag_test(0x640) != 0) {
            actor[8] = 4;
            actor[0xB] = 0;
        } else {
            actor[8] = 3;
            player[0] ^= 2;
        }
        actor[9] = 0;
        player[0xBD] |= 0x20;
    }
}

#include "stage_w3_exit.h"
#include "stage_w3_exit_list.h"
extern W3ExitEntry D_80131894[];
/* One hop: from frame 3 the actor rises and falls, at frame 0xB it is put back on the
 * floor, and when the idle animation's frames are used up it returns to mode 1. */
void Actor2A_jump(u8 *actor) {
    s32 unused[2];
    W3ExitEntry *idle;

    Obj_anim_step((UpdateActor *)actor);
    actor[0xE]++;
    *(u16 *)(actor + 0x16) += *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
    if (*(s8 *)(actor + 0xE) == 8) {
        Sound_call2(0x171, (s16 *)(actor + 0x14));
    }
    idle = D_80131894;
    if (*(s8 *)(actor + 0xE) == D_80131894[*(s8 *)(actor + 0xD)].value) {
        actor[0xD] = 0;
        actor[0xE] = 0;
        Obj_anim_set(actor, ((W3ExitList *)(idle - 1))->entries[*(s8 *)(actor + 0xD)].other, 0);
        actor[8]--;
    }
    if (*(s8 *)(actor + 0xE) == 3) {
        *(s16 *)(actor + 0x46) = -0x24;
        *(s16 *)(actor + 0x4E) = 8;
    } else if (*(s8 *)(actor + 0xE) == 0xB) {
        *(s16 *)(actor + 0x46) = 0;
        *(s16 *)(actor + 0x4E) = 0;
        *(s16 *)(actor + 0x16) = Obj_ground_height_get(actor);
    }
}

extern u8 D_800A3964[], D_800A3988[], D_80138034, D_80138084;
extern s8 D_800C4C49;

/* Answer to being examined: moves the camera to the actor, shows message 0xB, then
 * gives the camera and the player back and returns to mode 1. Byte 9 counts the steps. */
void Actor2A_talk(u8 *actor) {
    u8 *player = (u8 *)&Player_work;
    ActorFixed pos;

    Obj_anim_step((UpdateActor *)actor);
    switch (actor[9]) {
    case 0:
        *(u8 *)&D_800C4C49 = 0xFF;
        *(u8 *)&Scene_work = 1;
        player[0] &= 0xFD;
        pos.x = *(s16 *)(actor + 0x180);
        pos.y = *(s16 *)(actor + 0x182) - 0x20;
        pos.z = *(s16 *)(actor + 0x184);
        Camera_shot_start(&pos, 0x100, 0x400, Camera_pitch + 0x40);
        actor[9]++;
        break;
    case 1:
        if (Camera_in_move() == 0) {
            MojiTaskExec2(0, 0xB);
            actor[9]++;
        }
        break;
    case 2:
        if (!(*(s32 *)Moji_flag & 0x08000000)) {
            actor[9]++;
            Camera_shot_end();
        }
        break;
    case 3:
        if (Camera_in_move() == 0) {
            D_800A395A = D_80138084;
            D_800A395B = D_80138034;
            *(s32 *)D_800A3988 = *(s32 *)D_800A3964;
            Player_status_flag &= 0xDF;
            player[0] |= 2;
            actor[8] = 1;
            actor[0xE] = D_80131894_[*(s8 *)(actor + 0xD)][0];
            *(u8 *)&D_800C4C49 = 0;
            *(u8 *)&Scene_work = 0;
        }
        break;
    }
}

M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Sound_fade_request(M2C_UNK);
extern u8 Sound_fade_bits;
extern s16 D_800AD146;
extern s8 Player_mode;
extern s8 Player_action;
extern s8 Player_place_anim;

/* Action 0 of mode 4: once the player can be taken over, puts them in scripted mode,
 * fades the music out and then starts sound 0xB of Sound_call. Byte 0xB counts the
 * steps. */
void Actor2A_act_start(void *actor) {
    u8 step;

    step = M2C_FIELD(actor, u8 *, 0xB);
    switch (step) {                              /* irregular */
    case 0:
        if (Pl_control_take_try(&Player_work) != 0) {
            Player_mode = 3;
            Player_action = 0;
            Player_place_anim = 0;
            Sound_fade_request(0x10);
            D_800AD146 = 0x64;
            M2C_FIELD(actor, u8 *, 0xB) = (u8) (M2C_FIELD(actor, u8 *, 0xB) + 1);
            return;
        }
        return;
    case 1:
        if (Sound_fade_bits == 0) {
            Sound_call(0xB, 0, 0);
            M2C_FIELD(actor, u8 *, 0xB) = 0U;
            M2C_FIELD(actor, u8 *, 9) = (u8) (M2C_FIELD(actor, u8 *, 9) + 1);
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
extern s32 D_80138098;
extern s32 D_801380AC;

/* Action 1: points the camera between the actor and the player, sets the turn rate
 * toward the player and, if the player stands closer than 0x80, sets the speed that
 * pushes them away (0x348 says whether). */
void Actor2A_act_camera_start(u8 *actor) {
    s32 aim[4];
    s32 angle;
    s32 backHeading;
    u8 *pos;

    *(u8 *)&D_800C4C49 = 0xFF;
    Scene_work = 1;
    aim[0] = (*(s16 *)(actor + 0x180) + cameraX80118090) >> 1;
    aim[1] = ((*(s16 *)(actor + 0x182) + Player_pos_y) >> 1) - 0x60;
    aim[2] = (*(s16 *)(actor + 0x184) + Player_pos_z) >> 1;
    pos = actor + 0x14;
    angle = Vec_heading(&Player_pos, pos);
    do { backHeading = angle; } while (0);
    angle = Vec_heading(pos, &Player_pos);
    Camera_shot_start((ActorFixed *)aim, 0x180, backHeading - 0x500, Camera_pitch);
    *(s16 *)(actor + 0xB4) = Vec_turn_step(pos, &Player_pos, *(s16 *)(actor + 0x56), 0x80);
    Obj_anim_set(actor, 0x14, 0);
    if ((u32)Vec_distance2(&Player_pos, pos) < 0x80) {
        *(s32 *)(actor + 0x348) = 1;
        D_801380AC = -(rcos(angle) * 168) >> 10;
        D_80138098 = -(rsin(angle) * 168) >> 10;
    } else {
        *(s32 *)(actor + 0x348) = 0;
    }
    actor[9]++;
}

/* Action 2: turns the actor toward the player while the camera moves. A player closer
 * than 0x80 is slid away. Once the camera has arrived and the player is that far off,
 * the player and the actor are turned to face each other and the next action starts. */
void Actor2A_act_turn(u8 *actor) {
    u8 *player = (u8 *) &Player_work;
    s32 angle;

    if (Camera_in_move() == 0 && (u32) Vec_distance2(player + 0x14, actor + 0x14) >= 0x80) {
        actor[9]++;
        *(u8 *) &Player_place_anim = 0x82;
        actor[0xF] = 0;
        Obj_anim_set(actor, D_80131890, 0);
        angle = Vec_heading(player + 0x14, actor + 0x14);
        Player_place_heading = angle;
        *(s16 *) (actor + 0x56) = angle - 0x800;
        return;
    }
    if (Camera_in_move() != 0) {
        if (*(s16 *) (actor + 0x56) - Vec_heading(actor + 0x14, player + 0x14) < 0) {
            if (((Vec_heading(actor + 0x14, player + 0x14) - *(s16 *) (actor + 0x56)) & 0xFFF) < 0x83) {
                goto set;
            }
        } else if (((*(s16 *) (actor + 0x56) - Vec_heading(actor + 0x14, player + 0x14)) & 0xFFF) < 0x83) {
            goto set;
        }
        *(u16 *) (actor + 0x56) += *(u16 *) (actor + 0xB4);
    } else {
    set:
        *(s16 *) (actor + 0x56) = Vec_heading(actor + 0x14, player + 0x14);
    }
    if ((u32) Vec_distance2(player + 0x14, actor + 0x14) < 0x80) {
        ((struct { s32 v[4]; } *) (player + 0x428))->v[0] += D_80138098 << 8;
        ((struct { s32 v[4]; } *) (player + 0x428))->v[2] += D_801380AC << 8;
        Vec_fixed_to_short(player + 0x428, player + 0x438);
        player[0x448] = 0xD;
        *(s16 *) (player + 0x442) = Vec_heading(player + 0x14, actor + 0x14);
    }
}

/* Action 3: after 8 frames shows message 4 and clears the counters that action 4
 * uses. */
void Actor2A_act_message(void *actor) {
    u8 frames;

    frames = M2C_FIELD(actor, u8 *, 0xF) + 1;
    M2C_FIELD(actor, u8 *, 0xF) = frames;
    if ((s8) frames == 8) {
        MojiTaskExec2(0, 4);
        M2C_FIELD(actor, s8 *, 0xC) = 0;
        M2C_FIELD(actor, s8 *, 0xE) = 0;
        M2C_FIELD(actor, u8 *, 0xF) = 0U;
        M2C_FIELD(actor, u8 *, 9) = (u8) (M2C_FIELD(actor, u8 *, 9) + 1);
    }
}

/* Action 4: waits 0xAA frames, then runs through four stages (0xC the stage, 0xE its
 * frames): a jump on the spot first, then changes of animation, with a new one for the
 * player too. Then goes to the next action. */
void Actor2A_act_jump(u8 *actor) {
    extern s32 D_80131890;
    if (actor[0xF]++ >= 0xAA) {
        actor[0xE]++;
        switch (*(s8 *)(actor + 0xC)) {
        case 0:
            *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
            *(u16 *)(actor + 0x16) += *(u16 *)(actor + 0x46);
            if (*(s8 *)(actor + 0xE) == 0x13) {
                actor[0xD] = 2;
                actor[0xC] = 1;
                actor[0xE] = 0;
                Obj_anim_set(actor, (&D_80131890)[*(s8 *)(actor + 0xD) * 2], 0);
            }
            if (*(s8 *)(actor + 0xE) == 3) {
                *(s16 *)(actor + 0x46) = -0x24;
                *(s16 *)(actor + 0x4E) = 8;
            } else if (*(s8 *)(actor + 0xE) == 0xB) {
                *(s16 *)(actor + 0x46) = 0;
                *(s16 *)(actor + 0x4E) = 0;
                *(s16 *)(actor + 0x16) = Obj_ground_height_get(actor);
            }
            break;
        case 1:
            if (*(s8 *)(actor + 0xE) == 0xC) {
                *(u8 *)&Player_place_anim = 0x83;
                actor[0xD] = 2;
                actor[0xC] = 2;
                actor[0xE] = 0;
                Obj_anim_set(actor, (&D_80131890)[*(s8 *)(actor + 0xD) * 2], 0);
            }
            break;
        case 2:
            if (*(s8 *)(actor + 0xE) == 0xC) {
                actor[0xD] = 3;
                actor[0xC] = 3;
                actor[0xE] = 0;
                Obj_anim_set(actor, (&D_80131890)[*(s8 *)(actor + 0xD) * 2], 0);
            }
            break;
        case 3:
            if (*(s8 *)(actor + 0xE) == 6) {
                actor[0xD] = 0;
                actor[0xC] = 4;
                actor[0xE] = 0;
                Obj_anim_set(actor, (&D_80131890)[*(s8 *)(actor + 0xD) * 2], 0);
                actor[9]++;
            }
            break;
        }
    }
}

/* Action 5: once the message is closed, sets story flag 0x641 and goes on. */
void Actor2A_act_message_wait(u8 *actor) {
    if (!(*(s32 *)Moji_flag & 0x08000000)) {
        actor[9]++;
        Sce_flag_on(0x641);
    }
}

/* Action 6: once the camera is still, gives the player control back, ends the scene
 * marking and returns the actor to mode 1. */
void Actor2A_act_end(u8 *actor) {
    if (Camera_in_move() == 0) {
        Player_status_flag &= 0xDF;
        actor[8] = 1;
        actor[0xE] = D_80131894[*(s8 *)(actor + 0xD)].value;
        D_800C4C49 = 0;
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
void Actor2A_stand(u8 *actor) {
    if (actor[9] == 0) {
        *(s32 *)(actor + 0x24) = 0x105F0000;
        *(s32 *)(actor + 0x1C) = 0x07900000;
        Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
        *(s16 *)(actor + 0x56) = 0x800;
        actor[0xF] = 0;
        actor[0] |= 2;
        actor[9]++;
        Obj_anim_set(actor, D_80131890, 0);
    } else {
        Obj_anim_step((UpdateActor *)actor);
    }
}

/* Turns the actor until its heading reaches 0 and then moves it steadily toward lower
 * z, which is forward. It never ends by itself. A cue of scene 5 sets this mode. */
void Actor2A_leave(u8 *actor) {
    switch (actor[9]) {
    case 0:
        Obj_anim_set(actor, 0x14, 0);
        *(s16 *)(actor + 0xB4) = -0x80;
        actor[9]++;
        break;
    case 1:
        Obj_anim_step((UpdateActor *)actor);
        if ((s16)(*(u16 *)(actor + 0x56) += *(u16 *)(actor + 0xB4)) <= 0) {
            *(s16 *)(actor + 0x56) = 0;
            *(s16 *)(actor + 0x48) = -0x719;
            actor[9]++;
        }
        break;
    case 2:
        Obj_anim_step((UpdateActor *)actor);
        *(s32 *)(actor + 0x24) += *(s16 *)(actor + 0x48) << 8;
        Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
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
void Actor2A_thrown(u8 *actor) {
    u8 *player = (u8 *)&Player_work;
    u8 *puff;
    s32 contact;
    s32 vx;
    s32 vz;
    s32 vy;

    switch (*(s8 *)(actor + 0xF)) {
    case 0:
        Sce_flag_on(0x42);
        Obj_anim_set(actor, 0x16, 0);
        *(s16 *)(actor + 0x48) = -(rcos(Player_heading) << 10) >> 12;
        *(s16 *)(actor + 0x44) = -(rsin(Player_heading) << 10) >> 12;
        *(u16 *)(actor + 0x46) = Actor2A_bounce_speed_tbl[0];
        *(u16 *)(actor + 0x4E) = 0x80;
        actor[0xE] = 0;
        actor[0xF]++;
        Player_status_flag |= 0x20;
        Sound_fade_request(0x10);
        Sce_karma_add(3);
        D_800AD146 = 0x64;
        break;
    case 1:
        if (Sound_fade_bits == 0) {
            Sound_call(0xB, 0, 0);
            actor[0xF]++;
        }
        break;
    }
    if (*(s8 *)(actor + 0xF) != 0) {
        *(u16 *)(actor + 0x54) += 0x200;
        *(u16 *)(actor + 0x56) += 0x100;
        Obj_anim_step_pose(actor);
        Obj_pose_unpack(actor);
        *(u16 *)0x1F800128 = *(u16 *)(actor + 0x54);
        Obj_model_build_yaw(actor);
        *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
        *(s32 *)(actor + 0x1C) += *(s16 *)(actor + 0x44) << 12;
        *(s32 *)(actor + 0x24) += *(s16 *)(actor + 0x48) << 12;
        *(s32 *)(actor + 0x20) += *(s16 *)(actor + 0x46) << 12;
        Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
    }
    contact = Obj_map_collide(actor);
    if (contact != 0) {
        Sound_call2(0x129, (s16 *)(actor + 0x14));
        if (contact & 0x1000) {
            if (*(s8 *)(actor + 0xE) >= 2) {
                actor[0xE]++;
                *(s16 *)(actor + 0x44) = 0;
                *(s16 *)(actor + 0x46) = 0;
                *(s16 *)(actor + 0x48) = 0;
                *(s16 *)(actor + 0x4C) = 0;
                *(s16 *)(actor + 0x4E) = 0;
                *(s16 *)(actor + 0x50) = 0;
                *(s16 *)(actor + 0x54) = 0;
                return;
            }
            actor[0xE]++;
            *(u16 *)(actor + 0x46) = Actor2A_bounce_speed_tbl[*(s8 *)(actor + 0xE)];
            vx = *(s16 *)(actor + 0x44);
            vz = *(s16 *)(actor + 0x48);
            *(s16 *)(actor + 0x44) = (vx * 0x400) >> 12;
            *(s16 *)(actor + 0x48) = (vz * 0x400) >> 12;
            puff = Effect_alloc();
            if (puff != 0) {
                puff[0] = 1;
                puff[2] = 0x83;
                puff[3] = 0;
                *(u16 *)(puff + 0x1C) = *(u16 *)(actor + 0x14);
                *(u16 *)(puff + 0x1E) = *(u16 *)(actor + 0x16);
                *(u16 *)(puff + 0x20) = *(u16 *)(actor + 0x18);
            }
        }
        Vec_map_reflect(actor + 0x44, contact);
    }
    if (*(s8 *)(actor + 0xE) >= 3 && *(s8 *)(actor + 0xF) >= 2) {
        Sce_flag_on(0x642);
        player[0xBD] &= 0xDF;
    }
}

/* Runs away. Places the actor at a fixed spot; after about 10 frames it moves forward
 * leaving puffs, and after 0x46 frames it curves until its heading passes 0x400. A cue
 * of scene 5 sets this mode as it shows message 0xE, when story flag 0x641 is off. */
void Actor2A_run_away(u8 *actor) {
    u8 *puff;

    if (*(s8 *)(actor + 0xF) == 0x46) {
        *(s16 *)(actor + 0xB4) = 0x40;
    }
    if (*(s16 *)(actor + 0x56) > 0x400) {
        *(s16 *)(actor + 0xB4) = 0;
    }
    if (*(s8 *)(actor + 0xF) == 0) {
        *(s32 *)(actor + 0x1C) = 0x05430000;
        *(s32 *)(actor + 0x20) = 0xFFFF0000;
        *(s32 *)(actor + 0x24) = 0x11A00000;
        Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
        *(s16 *)(actor + 0x56) = 0;
        *(s16 *)(actor + 0xB4) = 0;
        actor[0xF]++;
    } else if (*(s8 *)(actor + 0xF) >= 0xA) {
        *(u16 *)(actor + 0x56) += *(u16 *)(actor + 0xB4);
        Obj_move_by_heading(actor, 0x500, 0, 0);
        puff = Effect_alloc();
        if (puff != 0) {
            puff[0] = 1;
            puff[2] = 0x83;
            puff[3] = 0;
            *(u16 *)(puff + 0x1C) = *(u16 *)(actor + 0x14) + (rand() & 0x1F) - 0xF;
            *(u16 *)(puff + 0x1E) = *(u16 *)(actor + 0x16) - (rand() & 0xF);
            *(u16 *)(puff + 0x20) = *(u16 *)(actor + 0x18) + (rand() & 0x1F) - 0xF;
        }
    }
    Obj_anim_step((UpdateActor *)actor);
    actor[0xF]++;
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
    actor->x15E = 0x4210;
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
void Actor32_init(u8 *actor, u8 *body) {
    u8 *place = Actor32_place_tbl + *(s8 *)(actor + 0xC) * 8;

    ((s16 *)body)[0 / 2] = 0xA;
    ((s16 *)body)[4 / 2] = 0;
    ((s16 *)body)[6 / 2] = 0;
    ((s16 *)body)[8 / 2] = 0;
    ((s16 *)body)[0xC / 2] = -1;
    ((s16 *)body)[0x10 / 2] = Actor_param_tbl[actor[2]][0xA];
    ((s32 *)body)[0x20 / 4] = 0;
    ((s32 *)body)[0x24 / 4] = 0;
    ((s32 *)body)[0x18 / 4] = 0;
    ((s32 *)body)[0x1C / 4] = 0;
    ((s16 *)body)[0x14 / 2] = 8;
    ((s16 *)body)[0x12 / 2] = 8;
    Sight_probe_init(body + 0x28, 0xB, 0);
    actor[0] |= 2;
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
    actor[0xAD] = 0xFF;
    ((s32 *)actor)[0x64 / 4] = 0;
    actor[0xAC] = 0;
    ((s16 *)actor)[0xB2 / 2] = ((s16 *)actor)[0xB0 / 2] = ((s16 *)actor)[0x6E / 2] = Actor_param_tbl[actor[2]][8] * 16;
    ((u8 * *)actor)[0x78 / 4] = Actor32_body_box;
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
}

void Actor32_damage_take(u8 *actor, u8 *body);
void Actor32_flags_update(u8 *actor, u8 *work);
void Actor32_attack_move(u8 *actor, u16 *part);
void Actor32_turn_move(u8 *work, u8 *params);
void Actor32_height_move(u8 *actor, u8 *work);
extern s32 (*Actor32_act_tbl[])();

/* Play mode. Takes hits, updates the flags, moves (unless dying), picks the animation
 * at 0xAC (0 normal, 1 hit, 2 then 3 falling) and runs the action. An action sets flag 1
 * when done: the order is wait, then fly and turn alternating, with die taking over
 * once the dying flag 0x200 is set; after die the actor goes to mode 2. */
void Actor32_play(u8 *actor, u8 *body) {
    if (*(u16 *)body & 2) {
        Actor32_damage_take(actor, body);
    }
    Actor32_flags_update(actor, body);
    if (!(*(u16 *)body & 0x200)) {
        Actor32_attack_move(actor, (u16 *)body);
        Actor32_turn_move(actor, body);
        Actor32_height_move(actor, body);
    }
    switch (actor[0xAC]) {
    case 0:
        if (*(u16 *)body & 4) {
            actor[0xAC] = 1;
        }
        if (*(u16 *)body & 0x400) {
            actor[0xAC] = 2;
        }
        break;
    case 1:
        if (*(s8 *)(actor + 0xA7) == -1) {
            if (*(u16 *)body & 4) {
                actor[0xAC] = 1;
                actor[0xAD] = 0xFF;
            } else {
                actor[0xAC] = 0;
            }
        }
        if (*(u16 *)body & 0x400) {
            actor[0xAC] = 2;
        }
        break;
    case 2:
        if (*(s8 *)(actor + 0xA7) == -1) {
            actor[0xAC] = 3;
        }
        break;
    }
    Actor32_act_tbl[actor[9]](actor, body);
    if (*(u16 *)body & 1) {
        switch (actor[9]) {
        case 0:
            if (*(u16 *)body & 0x200) {
                actor[9] = 3;
            } else {
                actor[9] = 1;
            }
            break;
        case 1:
            if (*(u16 *)body & 0x200) {
                actor[9] = 3;
            } else {
                actor[9] = 2;
            }
            break;
        case 2:
            if (*(u16 *)body & 0x200) {
                actor[9] = 3;
            } else {
                actor[9] = 1;
            }
            break;
        case 3:
            actor[8] = 2;
            actor[9] = 0;
            break;
        }
        *(s16 *)(actor + 0xA) = 0;
        *(u16 *)body &= 0xFFFE;
    }
}

/* Takes this frame's hit: an attack with bits 0x18000000 lowers the life at 0x6E,
 * flashes the actor and at 0 sets the dying flag; another attack only makes a sound.
 * Flag 4 says whether it was hit. */
void Actor32_damage_take(u8 *actor, u8 *body) {
    s32 damage = *(s32 *)(body + 0x20) & 0xFFFFFF;

    if (damage != 0) {
        if (*(s32 *)(body + 0x20) & 0x18000000) {
            *(u16 *)(actor + 0xB2) = *(u16 *)(actor + 0x6E);
            *(u16 *)(actor + 0x6E) -= damage;
            if (*(s16 *)(actor + 0x6E) <= 0) {
                *(u16 *)body = (*(u16 *)body & 0xFF1D) | 0x201;
            }
            Sound_call2(0xA0, (s16 *)(actor + 0x14));
            *(s16 *)(actor + 0x15E) = 0x7FFF;
        } else {
            Sound_call2(0xA3, (s16 *)(actor + 0x14));
        }
        *(u16 *)body |= 4;
    } else {
        *(u16 *)body &= 0xFFFB;
    }
}

extern s32 Actor32_outside_check(s16, s16, s32);

/* Counts down the wait of flag 0x10 and, when it is not waiting, clears flag 8 once
 * the actor is beyond the room's limits for the quarter it faces. */
void Actor32_flags_update(u8 *actor, u8 *body) {
    if (*(u16 *)body & 0x10) {
        if (*(s16 *)(body + 6) > 0) {
            *(s16 *)(body + 6) = *(s16 *)(body + 6) - 1;
            return;
        }
        *(u16 *)body &= 0xFFEF;
    }
    if (*(u16 *)body & 8) {
        if (Actor32_outside_check(*(s16 *)(actor + 0x14), *(s16 *)(actor + 0x18),
                          ((*(s16 *)(actor + 0x56) + 0x200) & 0xFFF) / 0x400) != 0) {
            *(u16 *)body &= 0xFFF7;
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
void Actor32_attack_move(u8 *actor, u16 *body) {

    if (actor[0xAC] == 1) {
        body[0] &= 0xFF7F;
    }
    if (body[0] & 0x80) {
        if (body[0] & 0x100) {
            if (!(body[4] & 3)) {
                Actor32_shot_pair_spawn(actor, body);
            }
            body[4]++;
        } else {
            if (*(s16 *)(actor + 0x54) >= 0x200) {
                *(s16 *)(actor + 0x54) = 0x200;
                body[0] |= 0x100;
            } else {
                *(s16 *)(actor + 0x54) = *(s16 *)(actor + 0x54) + 0x20;
            }
        }
    } else {
        body[4] = 0;
        body[0] &= 0xFEFF;
        if (*(s16 *)(actor + 0x54) > 0) {
            *(s16 *)(actor + 0x54) = *(s16 *)(actor + 0x54) - 0x20;
        }
    }
    if (*(u32 *)(actor + 0x80) <= 0x8FFFF) {
        if (!(body[0] & 0x800)) {
            body[0] |= 0x800;
            Sound_call2(0x150, (s16 *)(actor + 0x14));
        }
    }
    if (*(u32 *)(actor + 0x80) > 0x240000) {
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
    Vec_offset_by_heading(forward, *(s16 *)(actor + 0x56), 0x600, 0, 0);
    Vec_fixed_to_short(forward, forwardShort);
    shot = (u8 *)Shot_alloc();
    if (shot != 0) {
        shot[0] = 3;
        shot[2] = 1;
        shot[4] = 0;
        shot[0xF] = 0x24;
        Vec_offset_by_heading(offset, *(s16 *)(actor + 0x56), 0xC80, 0x1900, 0x480);
        *(Fix8011986C *)(shot + 0x1C) = *(Fix8011986C *)offset;
        *(s32 *)(shot + 0x1C) += *(s32 *)(actor + 0x1C);
        *(s32 *)(shot + 0x20) += *(s32 *)(actor + 0x20);
        *(s32 *)(shot + 0x24) += *(s32 *)(actor + 0x24);
        Vec_fixed_to_short(shot + 0x1C, shot + 0x14);
        *(s16 *)(shot + 0x44) = *(u16 *)&forwardShort[0] << 8;
        *(s16 *)(shot + 0x46) = 0x6000;
        *(s16 *)(shot + 0x48) = *(u16 *)&forwardShort[2] << 8;
        *(s16 *)(shot + 0x4A) = 0;
        *(s16 *)(shot + 0x50) = 0;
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
        Vec_offset_by_heading(offset, *(s16 *)(actor + 0x56), 0xC80, 0x1900, -0x480);
        *(Fix8011986C *)(shot + 0x1C) = *(Fix8011986C *)offset;
        *(s32 *)(shot + 0x1C) += *(s32 *)(actor + 0x1C);
        *(s32 *)(shot + 0x20) += *(s32 *)(actor + 0x20);
        *(s32 *)(shot + 0x24) += *(s32 *)(actor + 0x24);
        Vec_fixed_to_short(shot + 0x1C, shot + 0x14);
        *(s16 *)(shot + 0x44) = *(u16 *)&forwardShort[0] << 8;
        *(s16 *)(shot + 0x46) = 0x6000;
        *(s16 *)(shot + 0x48) = *(u16 *)&forwardShort[2] << 8;
        *(s16 *)(shot + 0x4A) = 0;
        *(s16 *)(shot + 0x50) = 0;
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
void Actor32_turn_move(u8 *actor, u8 *body) {
    if (*(u16 *)body & 0x40) {
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + 0x20) & 0xFFF;
        if (*(s16 *)(actor + 0x58) >= -0x7F) {
            *(s16 *)(actor + 0x58) -= 8;
        }
        *(s16 *)(body + 0xC) = -1;
    } else if (*(u16 *)body & 0x20) {
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) - 0x20) & 0xFFF;
        if (*(s16 *)(actor + 0x58) < 0x80) {
            *(s16 *)(actor + 0x58) += 8;
        }
        *(s16 *)(body + 0xC) = -1;
    } else if (*(s16 *)(body + 0xC) == -1) {
        if (*(s16 *)(actor + 0x58)) {
            if (*(s16 *)(actor + 0x58) > 0) {
                *(s16 *)(actor + 0x58) -= 8;
            } else {
                *(s16 *)(actor + 0x58) += 8;
            }
            if (*(s16 *)(actor + 0x58)) {
                return;
            }
        }
        *(u16 *)(body + 0xC) = (*(u16 *)(body + 2) >> 4) & 3;
    } else {
        *(u16 *)(actor + 0x58) = Actor32_roll_tbl[*(s16 *)(body + 0xC) % 36];
        *(u16 *)(body + 0xC) = (*(u16 *)(body + 0xC) + 1) & 0x7FFF;
    }
}

extern s32 Map_ground_height_box_get(void *, s32, s32, s32);

/* Moves the height toward -0x4C0, or -0x340 where the floor at a point ahead is at
 * -0x27F or lower down, with a speed that builds up to 0x18. */
void Actor32_height_move(u8 *actor, u8 *body) {
    s32 ahead[4];
    s16 spot[4];
    s16 target;
    s32 floorY;

    if (*(u16 *) body & 0x60) {
        Vec_offset_by_heading(ahead, *(s16 *) (actor + 0x56) + 0x80, 0x300, 0, 0);
    } else {
        Vec_offset_by_heading(ahead, *(s16 *) (actor + 0x56), 0x1800, 0, 0);
    }
    ahead[0] += *(s32 *) (actor + 0x1C);
    ahead[2] += *(s32 *) (actor + 0x24);
    Vec_fixed_to_short(ahead, spot);
    floorY = Map_ground_height_box_get(spot, (s32) Actor32_body_box, 0, 0xFFFF);
    target = -0x4C0;
    if (floorY >= -0x27F) {
        target = -0x340;
    }
    if (*(s16 *) (actor + 0x16) > target) {
        if (*(s16 *) (body + 0x12) < 0x18) {
            *(s16 *) (body + 0x12) += 8;
        }
        *(s16 *) (body + 0x14) = 8;
        *(s16 *) (actor + 0x16) -= *(u16 *) (body + 0x12);
        if (*(s16 *) (actor + 0x16) < target) {
            *(s16 *) (actor + 0x16) = target;
        }
    } else if (*(s16 *) (actor + 0x16) < target) {
        if (*(s16 *) (body + 0x14) < 0x18) {
            *(s16 *) (body + 0x14) += 8;
        }
        *(s16 *) (body + 0x12) = 8;
        *(s16 *) (actor + 0x16) += *(u16 *) (body + 0x14);
        if (target < *(s16 *) (actor + 0x16)) {
            *(s16 *) (actor + 0x16) = target;
        }
    } else {
        *(s16 *) (body + 0x14) = 8;
        *(s16 *) (body + 0x12) = 8;
    }
    *(s32 *) (actor + 0x20) = *(s16 *) (actor + 0x16) << 16;
}

extern u8 Player_pos_fixed[];
s32 Vec_heading_fixed(void *, void *);

#define actor ((u8 *)arg)
/* Returns 1 when the heading is within 0x50 of the direction to the player. The
 * difference is not wrapped, so it can fail across heading 0. */
s32 Actor32_facing_check(void *arg) {
    if (*(s16 *)(actor + 0x56) - Vec_heading_fixed(actor + 0x1C, Player_pos_fixed) < 0) {
 if (Vec_heading_fixed(actor + 0x1C, Player_pos_fixed) - *(s16 *)(actor + 0x56) < 0x50) goto yes;
 return 0;
    } else {
 if (*(s16 *)(actor + 0x56) - Vec_heading_fixed(actor + 0x1C, Player_pos_fixed) < 0x50) goto yes;
    }
    goto no;
yes:
    return 1;
no:
    return 0;
#undef actor
}

/* Action 0: bobs around height -0x400 until story flag 0x610 is set, then is done. */
void Actor32_act_wait(u8 *actor, u8 *body) {
    extern s16 Sin64_tbl[];
    s32 sine;

    if (Sce_flag_test(0x610) == 0) {
        sine = Sin64_tbl[*(u16 *)(body + 4) & 0x3F];
        *(s16 *)(actor + 0x16) = ((sine * 3) >> 9) - 0x400;
        *(u16 *)(body + 4) += 1;
    } else {
        *(s16 *)(actor + 0x16) = -0x400;
        *(u16 *)(body + 4) = 0;
        *(u16 *)body |= 1;
    }
    *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
}

/* Action 1: flies forward. While flag 8 holds it looks for the player, sets the attack
 * flag 0x80 when it sees them, and after its time picks the turn toward the player. The
 * time does not run while it attacks. Without flag 8 it picks a turn at random. */
void Actor32_act_fly(u8 *actor, u8 *body) {
    u8 *player = (u8 *)&Player_work;
    s32 seen;

    if (actor[0xA] == 0) {
        *(s16 *)(body + 4) = *(s16 *)(body + 2) % 40 + 0x5A;
        actor[0xA]++;
    }
    if (*(u16 *)body & 8) {
        seen = Sight_probe_check((s32)(body + 0x28), (s32)actor);
        Obj_move_by_heading(actor, 0x200, 0, 0);
        if (!(*(u16 *)body & 0x10)) {
            if (seen != 0) {
                *(u16 *)body |= 0x80;
            } else if (*(s16 *)(body + 4) < 0) {
                *(u16 *)body &= 0xFF7F;
                if (Vec_turn_step(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), 0x800) > 0) {
                    *(u16 *)body |= 0x41;
                } else {
                    *(u16 *)body |= 0x21;
                }
            }
        }
        if (!(*(u16 *)body & 0x80)) {
            --*(u16 *)(body + 4);
        }
    } else {
        Sight_probe_reset(body + 0x28);
        Obj_move_by_heading(actor, 0xC0, 0, 0);
        *(u16 *)body &= 0xFF7F;
        if (*(u16 *)(body + 2) & 1) {
            *(u16 *)body |= 0x41;
        } else {
            *(u16 *)body |= 0x21;
        }
    }
}

M2C_UNK Sight_probe_reset(void *);
s32 Actor32_facing_check(void *);

/* Action 2: moves slowly forward while the turn goes on. It ends when the actor faces
 * the player or its time is up; without flag 8 only on time, and then sets flags 8 and
 * 0x10 with a wait of 0x20 frames. */
void Actor32_act_turn(void *actor, void *body) {
    u16 flags;

    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        M2C_FIELD(body, s16 *, 4) = (s16) ((M2C_FIELD(body, u16 *, 2) & 0x1F) + 0x40);
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
    Obj_move_by_heading(actor, 0xC0, 0, 0);
    if (M2C_FIELD(body, u16 *, 0) & 8) {
        Sight_probe_check((s32) (body + 0x28), (s32) actor);
        if ((Actor32_facing_check(actor) != 0) || (M2C_FIELD(body, s16 *, 4) == 0)) {
            flags = (M2C_FIELD(body, u16 *, 0) & 0xFF9F) | 1;
            goto block_8;
        }
    } else {
        Sight_probe_reset(body + 0x28);
        if (M2C_FIELD(body, s16 *, 4) == 0) {
            M2C_FIELD(body, s16 *, 6) = 0x20;
            flags = (M2C_FIELD(body, u16 *, 0) & 0xFF9F) | 0x19;
block_8:
            M2C_FIELD(body, u16 *, 0) = flags;
        }
    }
    M2C_FIELD(body, s16 *, 4) = (s16) ((u16) M2C_FIELD(body, s16 *, 4) - 1);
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
    actor->x15E = 0x4210;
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
    *(s32 *)((u8 *)actor + 0x158) = 0x02000200;
    *(s32 *)((u8 *)actor + 0x15C) = 0x200;
    actor->rot.x = 0;
    actor->rot.z = 0;
    *(s32 *)((u8 *)actor + 0x78) = 0;
    *(s32 *)((u8 *)actor + 0x10) = 0;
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
    actor->x15E = 0x4210;
    *(s16 *)((u8 *)actor + 0x48) = 0;
    *(s16 *)((u8 *)actor + 0x4C) = 0;
    *(s16 *)((u8 *)actor + 0x4E) = 0;
    *(s16 *)((u8 *)actor + 0x50) = 0;
    actor->step = 0;
    Obj_anim_set(actor, *(s8 *)((u8 *)actor + 0xE), 0);
    actor->options = 0;
    actor->routine++;
}

/* Mode 2: moves forward at the actor's speed and animates, or starts the animation in byte 0xE when
   byte 0xD asks for it. */
void Actor05_r1_play(UpdateActor *actor) {
    Obj_move_by_heading(actor, actor->forward, 0, 0);
    if (M2C_FIELD(actor, s8 *, 0xD) == 0) {
        Obj_anim_step(actor);
        return;
    }
    Obj_anim_set(actor, M2C_FIELD(actor, s8 *, 0xE), 0);
    M2C_FIELD(actor, s8 *, 0xD) = 0;
}

#include "stage_big_walker_8011a9ec.h"

/* Runs big actor 0x00 for one frame: saves the last place, runs its mode, steps or holds its animation,
   adds its hit spheres, notes which of 16 boxes the player is in and which of 4 boxes it is in itself,
   and queues shadows under its body and under parts 3, 6, 9 and 12. */
void Big_actor00_main(void *arg) {
    extern void (*Big_actor00_mode_tbl[])();
    extern WalkerZone_8011A9EC Big_actor00_box_tbl[];
    extern void Shadow_queue_pos(void *, s32, s32, s32);
    extern s32 Big_actor00_hit_add(u8 *actor);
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
void Big_actor00_init(u8 *work) {
    u8 *state = work + 0x440;
    s16 i;
    s16 size;

    work[0] |= 2;
    *(s16 *)(work + 0x54) = 0;
    if (work[3] == 0) {
        *(s16 *)(work + 0x56) = (work[0xC] << 9) & 0xE00;
    }
    *(s16 *)(work + 0x58) = 0;
    *(s32 *)(work + 0x64) = 0;
    work[0xC] &= 0xF0;
    if (work[3] == 1) {
        Obj_model_set_extra((s32)work, 0);
    } else {
        Obj_model_set((s32)work, 0);
    }
    *(s32 *)(work + 0x158) = 0x04000400;
    *(s32 *)(work + 0x15C) = 0x400;
    *(s16 *)state = 0x19E;
    *(s32 *)(state + 4) = 0;
    *(s32 *)(state + 8) = 0;
    for (i = 0; i < 9; i++) {
        ((W4Slots *)state)->slot[i].a = 0;
        ((W4Slots *)state)->slot[i].b = 0;
    }
    Sight_probe_init(state + 0xA0, 0xA, -0x1F4);
    size = *(u8 *)(Big_actor_param_tbl[work[2]] + 8) << 6;
    *(u8 **)(work + 0x78) = Big_actor00_body_box;
    *(s16 *)(work + 0x6E) = size;
    *(s16 *)(work + 0xB0) = size;
    *(s16 *)(work + 0xB2) = size;
    switch (work[3]) {
    case 0:
        work[8] = 1;
        work[9] = 0;
        *(s16 *)(work + 0xA) = 0;
        break;
    case 2:
        work[8] = 3;
        work[9] = 0;
        *(s16 *)(work + 0xA) = 0;
        break;
    case 1:
        work[8] = 3;
        work[9] = 0;
        *(s16 *)(work + 0xA) = 0;
        break;
    }
    Obj_anim_set(work, 0, 0);
    for (i = 0; i < 0xE; i++) {
        ((W4Tinted *)work)->tint[i].colour = 0x4210;
    }
    *(s16 *)(work + 0x15E) = 0;
    state[0xED] = 1;
    state[0xEE] = 1;
    state[0xEB] = 0;
    state[0xEA] = 0;
    *(s16 *)(state + 4) = 0xF;
}

extern void (*Big_actor00_act_tbl[])(u8 *);
M2C_UNK Hud_alert_mark_once();
void Big_actor00_act_pick(void *arg);
M2C_UNK Big_actor00_damage_take();

/* One frame of play: takes hits (work flag 2), runs the action and, when the action reports done
   (flag 1), picks the next one. Counts down the damage pile, queues the actor and clears its nine hit
   words. Within 0x1800 of the player it also calls Hud_alert_mark_once, as a sight probe does on seeing the
   player. */
void Big_actor00_play(u8 *actor) {
    u8 *slot;
    s32 i;
    s16 timer;

    if (*(u32 *)(actor + 0x520) < 0x1801) {
        Hud_alert_mark_once();
    }
    if (*(u16 *)(actor + 0x440) & 2) {
        Big_actor00_damage_take(actor);
    }
    Big_actor00_act_tbl[actor[9]](actor);
    if (*(u16 *)(actor + 0x440) & 1) {
        Big_actor00_act_pick(actor);
        *(u16 *)(actor + 0xA) = 0;
        *(u16 *)(actor + 0x440) &= 0xFFFE;
    }
    timer = *(s16 *)(actor + 0x44A);
    if (timer != 0) {
        *(s16 *)(actor + 0x44A) = timer - 1;
    }
    Obj_solid_add((UpdateActor *)actor, 1, 0, 0x01000008);
    for (i = 8, slot = actor + 0x4C0; i >= 0; i--, slot -= 0x10) {
        *(s32 *)(slot + 0x10) = 0;
    }
}

M2C_UNK Big_actor_free();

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
void Big_actor00_act_start(void *actor) {
    s16 timer;

    timer = M2C_FIELD(actor, s16 *, 0x444);
    if (timer != 0) {
        M2C_FIELD(actor, s16 *, 0x444) = (s16) (timer - 1);
        return;
    }
    M2C_FIELD(actor, s8 *, 9) = 1;
}

s32 Big_actor00_spot_pick(u8 *);
void Big_actor00_attack_pick(u8 *);

/* Waits for a chance to act. Ends with a new spot to go to when the player's box calls for it or after
   150 frames (the middle spot, number 1); with little life left it goes to spot 1 at once. Each other
   frame it tries to pick an attack by the player's distance. */
void Big_actor00_act_wait(u8 *actor) {
    u8 step = actor[0xA];

    switch (step) {
    case 0:
        if ((s16)--*(u16 *)(actor + 0x444) <= 0) {
            actor[0xAC] = 0;
            actor[0xA]++;
        }
        break;
    case 1:
        actor[0xA] = step + 1;
        *(u16 *)(actor + 0x444) = 0x96;
        *(s16 *)(actor + 0x448) = 0;
        break;
    case 2:
        if (*(u16 *)(actor + 0x440) & 0x200) {
            if (actor[0x52D] != 1) {
                goto expire;
            }
        } else {
            if (Big_actor00_spot_pick(actor) != 0) {
                *(u16 *)(actor + 0x440) |= 1;
                break;
            }
            if ((s16)--*(u16 *)(actor + 0x444) <= 0) {
            expire:
                actor[0x52E] = 1;
                *(u16 *)(actor + 0x440) |= 1;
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
void Big_actor00_act_shoot(u8 *actor) {
    Body_8011BCF4 *work = (Body_8011BCF4 *)(actor + 0x440);
    void Big_actor00_shot_spawn();
    void Big_actor00_face_turn();

    if (actor[0xB] == 0) {
        actor[0xB] = 1;
        switch (actor[0xA]) {
        case 0:
            actor[0xAC] = 0x40;
            break;
        case 0xFF:
            actor[0xAC] = 0x42;
            break;
        default:
            actor[0xAC] = 0x41;
            break;
        }
    } else {
        switch (actor[0xA]) {
        case 0:
            if (*(s8 *)(actor + 0xA7) == -1) {
                actor[0xA]++;
                actor[0xB] = 0;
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
            if (*(s8 *)(actor + 0xA7) == -1) {
                work->flags |= 1;
            }
            break;
        default:
            if (work->mode == 2 || *(s8 *)(actor + 0xA7) == -1) {
                work->timer = 0;
                Big_actor00_shot_spawn(actor);
                actor[0xA] = actor[0xA] < work->rounds ? actor[0xA] + 1 : 0xFF;
                actor[0xB] = 0;
                actor[0xAD] = 0xFF;
            }
            break;
        }
    }
    Big_actor00_face_turn(actor, 2, !(work->flags & 0x400) ? 8 : 0x18);
}

/* The blast-line attack: after the wind-up, sets work flag 0x40 and places a blast every second frame,
   each farther ahead, until the blast placer clears the flag. Turns toward the player throughout. */
void Big_actor00_act_blast_line(u8 *actor) {
    u16 *work = (u16 *)(actor + 0x440);
    void Big_actor00_blast_spawn();
    void Big_actor00_face_turn();

    if (actor[0xB] == 0) {
        actor[0xB] = 1;
        switch (actor[0xA]) {
        case 0:
            actor[0xAC] = 8;
            break;
        case 0xFF:
            actor[0xAC] = 0xA;
            break;
        case 1:
            Sound_call2(0xCF, (s16 *)(actor + 0x14));
        default:
            actor[0xAC] = 9;
            break;
        }
    } else {
        switch (actor[0xA]) {
        case 0:
            if (*(s8 *)(actor + 0xA7) == -1) {
                actor[0xA]++;
                actor[0xB] = 0;
                *(u16 *)(actor + 0x444) = 0;
                *(u16 *)(actor + 0x440) |= 0x40;
            }
            break;
        case 0xFF:
            if (*(s8 *)(actor + 0xA7) == -1) {
                *(u16 *)(actor + 0x440) |= 1;
            }
            break;
        default:
            actor[0xA]++;
            if (!(++work[2] & 1)) {
                Big_actor00_blast_spawn(actor);
                if (!(work[0] & 0x40)) {
                    actor[0xA] = 0xFF;
                    actor[0xB] = 0;
                }
            }
            break;
        }
    }
    Big_actor00_face_turn(actor, 2, !(work[0] & 0x400) ? 2 : 6);
}

void Big_actor00_shot_lob_spawn(u8 *);
s32 Big_actor00_face_turn(u8 *actor, s32 range, s32 speed);

/* Lobs a shot at a random place around the player every fourth frame for about 60 frames, while turning
   toward the player. */
void Big_actor00_act_lob(u8 *actor) {
    u8 *work = actor + 0x440;

    if (actor[0xB] == 0) {
        actor[0xB] = 1;
        actor[0xAC] = 0x43;
    } else {
        switch (actor[0xA]) {
        case 0:
            if (actor[0xA4] == 0x10) {
                actor[0xA]++;
                *(s16 *)(actor + 0x444) = 0;
            }
            break;
        case 1:
            if (!(++*(u16 *)(actor + 0x444) & 3)) {
                Big_actor00_shot_lob_spawn(actor);
            }
            if (*(s16 *)(actor + 0x444) >= 0x3D) {
                *(u16 *)(actor + 0x440) |= 1;
            }
            break;
        }
    }
    Big_actor00_face_turn(actor, 2, !(*(u16 *)work & 0x400) ? 4 : 0x10);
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
void Big_actor00_act_spin(void *arg) {
    void Big_actor00_shot_spawn();
    void Big_actor00_puff_spawn();
    Actor_8011C198 *actor = arg;
    Work_8011C198 *work = (Work_8011C198 *)((u8 *)arg + 0x440);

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
void Big_actor00_act_hurt(u8 *actor) {
    u16 *work = (u16 *)(actor + 0x440);
    s32 floor;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0x20;
        *(s16 *)(actor + 0x44) = 0;
        work[2] = 0x1C;
        work[4] = 0;
        work[0] &= ~4;
        /* fall through */
    case 1:
        if ((s16)--work[2] <= 0) {
            work[0] |= 5;
        }
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44) << 3, 0, 0);
        Obj_map_collide(actor);
        floor = Obj_ground_height_get(actor);
        *(s16 *)(actor + 0x16) = floor;
        *(s32 *)(actor + 0x20) = floor << 16;
        if (((*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E) < 0)
                 ? *(s16 *)(actor + 0x2E) - *(s16 *)(actor + 0x16)
                 : *(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E)) > 0x20) {
            *(ActorVector *)(actor + 0x14) = *(ActorVector *)(actor + 0x2C);
            *(ActorFixed *)(actor + 0x1C) = *(ActorFixed *)(actor + 0x34);
        }
        break;
    }
}

typedef struct { u8 a; s8 state; u8 c, d; } Part8011C720;
extern u8 D_80131A1C[];
extern u8 Big_actor00_break_tbl[];
extern s16 D_800B521E;
M2C_UNK Obj_riders_release();
void Sound_seq_stop_all(void);
/* Death: sets story flag 0x660 and stops the music while the player lives. Moves to the middle spot,
   blows its parts off one every fourth frame, drops until part 0 reaches the floor, makes a last blast
   and goes to mode 2. */
void Big_actor00_act_die(u8 *actor) {
    ActorVector pos;
    u8 *effect;
    s32 part;

    if (D_800B521E >= 0) {
        Sce_flag_on(0x660);
        Sound_seq_stop_all();
    }
    switch (actor[0xA]) {
    case 0:
        *(ActorVector *)(actor + 0x14) = *(ActorVector *)D_80131A1C;
        *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0x14) << 16;
        *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
        *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
        actor[0xA]++;
        break;
    case 1:
        actor[0xAC] = 0x20;
        if ((actor[0xB] & 3) == 0) {
            effect = Effect_alloc();
            if (effect != NULL) {
                effect[0] = 7;
                effect[2] = 0x80;
                effect[3] = 2;
                part = Big_actor00_break_tbl[actor[0xB] >> 2];
                pos = *(ActorVector *)(actor + part * 8 + 0x180);
                *(ActorVector *)(effect + 0x38) = pos;
                *(s8 *)((s32)actor + (part << 2) + 0xF9) = -1;
            }
        }
        if (++actor[0xB] >= 0x30) {
            actor[0xB] = 0;
            *(s16 *)(actor + 0x46) = 0;
            actor[0xA]++;
        }
        break;
    case 2:
        *(u16 *)(actor + 0x46) += 0x80;
        Obj_move_by_heading(actor, 0, *(s16 *)(actor + 0x46), 0);
        if (*(s16 *)(actor + 0x182) >= -0x64) {
            actor[0xA]++;
        }
        break;
    case 3:
        pos = *(ActorVector *)(actor + 0x14);
        pos.y = -1;
        effect = Effect_alloc();
        if (effect != NULL) {
            effect[0] = 7;
            effect[2] = 0x80;
            effect[3] = 0x24;
            *(ActorVector *)(effect + 0x38) = pos;
        }
        actor[8] = 2;
        actor[9] = 0;
        *(s16 *)(actor + 0xA) = 0;
        Obj_riders_release(actor);
        break;
    }
}

extern void Obj_aim_velocity(void *, void *, s32);
extern void Big_actor00_shot_effect_spawn(void *, s32);

/* Fires one shot (shot kind 1) from part 0. Variant 0 flies straight at a point ahead, as far off as the
   player, with random spread; variant 1 is lobbed there. Bit 0 of the work byte 0xE8 picks the variant.
   Note: it overwrites the player's aim point to aim. */
void Big_actor00_shot_spawn(u8 *actor) {
    u8 *shot;
    u8 *player;
    u8 *work;
    s16 spread;
    s32 side, ahead;
    s32 speed;
    u8 *dest;
    s32 angle;
    s32 lobbed;

    player = (u8 *)&Player_work;
    shot = (u8 *)Shot_alloc();
    work = actor + 0x440;
    if (shot != NULL) {
        shot[0] = 3;
        shot[2] = 1;
        shot[4] = 0;
        lobbed = actor[0x528] & 1;
        shot[0xF] = lobbed;
        if (!lobbed) {
            if (!(actor[0x528] & 2)) {
                spread = (*(u16 *)(actor + 0x442) & 0x1F) - 0x10;
            } else {
                spread = (*(u16 *)(actor + 0x442) & 0x7F) - 0x40;
            }
        } else {
            spread = 0;
        }
        angle = spread + 0x800;
        ahead = rcos(*(s16 *)(actor + 0x56) + angle);
        side = rsin(*(s16 *)(actor + 0x56) + angle);
        *(s16 *)(actor + 0xC4) = *(u16 *)(actor + 0x14) + ((u32)(side * *(s32 *)(work + 0xE0)) >> 12);
        if (*(s8 *)(shot + 0xF) == 1) {
            *(u16 *)(actor + 0xC6) = *(u16 *)(player + 0x3AA) + 0x50;
        } else {
            *(u16 *)(actor + 0xC6) = *(u16 *)(player + 0x3AA);
        }
        *(s16 *)(actor + 0xC8) = *(u16 *)(actor + 0x18) + ((u32)(ahead * *(s32 *)(work + 0xE0)) >> 12);
        if (*(s8 *)(shot + 0xF) == 1) {
            *(s32 *)(shot + 0x1C) = *(s16 *)(actor + 0x180) + (side * 3 >> 5);
            *(s32 *)(shot + 0x20) = *(s16 *)(actor + 0x182) - 0x3C;
            *(s32 *)(shot + 0x24) = *(s16 *)(actor + 0x184) + (ahead * 3 >> 5);
        } else {
            *(s32 *)(shot + 0x1C) = *(s16 *)(actor + 0x180) + (side >> 4);
            *(s32 *)(shot + 0x20) = *(s16 *)(actor + 0x182) + 0x100;
            *(s32 *)(shot + 0x24) = *(s16 *)(actor + 0x184) + (ahead >> 4);
        }
        *(s32 *)(shot + 0x1C) <<= 16;
        *(s32 *)(shot + 0x20) <<= 16;
        *(s32 *)(shot + 0x24) <<= 16;
        Vec_fixed_to_short(shot + 0x1C, shot + 0x14);
        *(u16 *)(player + 0xC4) = *(u16 *)(actor + 0xC4);
        *(u16 *)(player + 0xC6) = *(u16 *)(actor + 0xC6);
        *(u16 *)(player + 0xC8) = *(u16 *)(actor + 0xC8);
        if (*(s8 *)(shot + 0xF) != 0) {
            speed = 0x28;
            if (work[0xE8] & 2) {
                speed = 0x78;
            }
            Obj_throw_at(shot, player, speed, *(s16 *)(work + 0xE6) << 9);
            Sound_call2(0xCE, (s16 *)(actor + 0x14));
        } else {
            speed = 0x60;
            do { dest = player + 0xC4; } while (0);
            if (work[0xE8] & 2) {
                speed = 0x80;
            }
            Obj_aim_velocity(shot, dest, speed);
            Sound_call2(0xE3, (s16 *)(actor + 0x14));
        }
        Big_actor00_shot_effect_spawn(shot, work[0xE8] & 1);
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
void Big_actor00_blast_spawn(u8 *actor) {
    s32 point = 0;
    u8 *effect = Effect_alloc();
    u8 *state = actor + 0x440;
    s32 sine;
    s32 hit;
    s16 pos[4];

    if (effect != 0) {
        effect[0] = 7;
        effect[2] = 0x80;
        effect[3] = 0xFE;
        point = rcos(*(s16 *)(actor + 0x56) + 0x800);
        sine = rsin(*(s16 *)(actor + 0x56) + 0x800);
        pos[0] = *(u16 *)(actor + 0x14) + ((sine * (actor[0xA] + 4)) >> 6);
        pos[1] = -1;
        pos[2] = *(u16 *)(actor + 0x18) + ((point * (actor[0xA] + 4)) >> 6);
        point = (s32)(effect + 0x14);
        *(Vec8011CC64 *)(effect + 0x38) = *(Vec8011CC64 *)pos;
    }
    if ((u32)Vec_distance((PathPoint *)(actor + 0x14), (PathPoint *)(point + 0x24)) > *(s32 *)(actor + 0x520) + 0x200
        && actor[0xA] >= 0x3D) {
        *(u16 *)(actor + 0x440) &= 0xFFBF;
    }
    point += 0x24;
    hit = Map_move_check((void *)point, (void *)point, 0, 0xFFFF);
    if (hit != 0) {
        if (Map_hit_life_get(hit) != 0) {
            Map_break_hit(hit, 0x190);
            *(u16 *)state &= 0xFFBF;
        } else if (Map_ground_height_box_get((void *)point, 0, 0, effect[1]) < -0x80) {
            *(u16 *)state &= 0xFFBF;
        }
    }
}

extern s16 Player_aim_point;
extern s16 Player_aim_point_y;
extern s16 D_800B5278;

/* Lobs a shot (shot kind 1, variant 1) from part 0 at a random point around the player. It overwrites
   the player's aim point to do so. */
void Big_actor00_shot_lob_spawn(u8 *actor) {
    u8 *shot = (u8 *) Shot_alloc();
    u16 roll;
    s32 cosine;
    s32 sine;
    s32 dist;

    if (shot) {
        shot[0] = 3;
        shot[2] = 1;
        shot[4] = 0;
        shot[0xF] = 1;
        roll = *(u16 *) (actor + 0x442);
        cosine = rcos(roll & 0xFFF);
        sine = rsin(roll & 0xFFF);
        dist = ((u16) (roll * 4) >> 6) + 0x80;
        *(s16 *) (actor + 0xC4) = *(u16 *) &Player_pos + ((sine * dist) >> 12);
        *(s16 *) (actor + 0xC6) = *(u16 *) &Player_pos_y;
        *(s16 *) (actor + 0xC8) = *(u16 *) &Player_pos_z + ((cosine * dist) >> 12);
        ((s32 *) (shot + 0x1C))[0] = *(s16 *) (actor + 0x180);
        ((s32 *) (shot + 0x1C))[1] = *(s16 *) (actor + 0x182) - 0x104;
        ((s32 *) (shot + 0x1C))[2] = *(s16 *) (actor + 0x184);
        ((s32 *) (shot + 0x1C))[0] <<= 16;
        ((s32 *) (shot + 0x1C))[1] <<= 16;
        ((s32 *) (shot + 0x1C))[2] <<= 16;
        Vec_fixed_to_short(shot + 0x1C, shot + 0x14);
        Player_aim_point = *(u16 *) (actor + 0xC4);
        Player_aim_point_y = *(u16 *) (actor + 0xC6);
        D_800B5278 = *(u16 *) (actor + 0xC8);
        Obj_throw_at(shot, &Player_work, 0x32, 0);
        Sound_call2(0xCE, (s16 *) (actor + 0x14));
    }
}

typedef struct { s16 x, y, z, pad6; u8 pad8[0x10]; } Part_8011CF8C;
typedef struct { u8 pad0[0x180]; Part_8011CF8C part[5]; } Actor_8011CF8C;
typedef struct { s8 x0; u8 x1; u8 x2; s8 x3, x4; u8 pad5[0x17]; s16 x, y, z; } Effect_8011CF8C;
/* Makes four puffs on the floor under parts 3, 6, 9 and 12. */
void Big_actor00_puff_spawn(Actor_8011CF8C *actor) {
    s16 i;
    Effect_8011CF8C *effect;

    for (i = 0; i < 4; i++) {
        effect = (Effect_8011CF8C *)Effect_alloc();
        if (effect != NULL) {
effect->x0 = 3;
effect->x2 = 0x83;
effect->x4 = 0;
effect->x3 = 3;
            effect->x = actor->part[i + 1].x;
            effect->y = -0x14;
            effect->z = actor->part[i + 1].z;
        }
    }
}

/* Makes an effect where a new shot starts: effect kind 0x84 for a straight shot, a puff (kind 0x83,
   variant 3) for a lobbed one. */
void Big_actor00_shot_effect_spawn(void *arg, s32 kind) {
#define actor ((u8 *)arg)
    u8 *effect = Effect_alloc();

    if (effect != 0) {
        if (!(kind & 0xFF)) {
            effect[0] = 1;
            effect[2] = 0x84;
            effect[3] = 1;
            effect[4] = 0;
            effect[0xC] = 0x20;
        } else {
            effect[0] = 1;
            effect[2] = 0x83;
            effect[4] = 0;
            effect[3] = 3;
        }
        *(u16 *)(effect + 0x1C) = *(u16 *)(actor + 0x14);
        *(u16 *)(effect + 0x1E) = *(u16 *)(actor + 0x16);
        *(u16 *)(effect + 0x20) = *(u16 *)(actor + 0x18);
    }
}
#undef actor

#include "stage_w5_pair_8011d0e8.h"
extern PairPos_8011D0E8 D_800B5558;
s32 Obj_aim_bearing_flags();

/* Turns the actor by `turn` toward the player unless the player is already inside the view window
   `window` (2 is very narrow, 9 is about 45 degrees to each side). Returns the view flags. First puts
   the player's aim point back to the position of their part 0. */
s32 Big_actor00_face_turn(u8 *actor, s32 window, s32 turn) {
    s32 hit;

    *(PairPos_8011D0E8 *)&Player_aim_point = D_800B5558;
    *(PairPos_8011D0E8 *)(actor + 0xC4) = *(PairPos_8011D0E8 *)(actor + 0x180);
    *(s16 *)(actor + 0x508) = window;
    *(s16 *)(actor + 0x50A) = 9;
    *(s16 *)(actor + 0x50C) = 4;
    hit = Obj_aim_bearing_flags(actor, &Player_work, actor + 0x508, actor + 0x510);
    if (!(hit & 2)) {
        if (hit & 1) {
            *(u16 *)(actor + 0x56) -= turn;
        } else {
            *(u16 *)(actor + 0x56) += turn;
        }
        *(u16 *)(actor + 0x56) &= 0xFFF;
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
s32 Big_actor00_spot_pick(u8 *actor) {
    s32 chosen = 0;
    Work_8011D580 *work = (Work_8011D580 *)(actor + 0x440);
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
void Big_actor00_attack_pick(u8 *actor) {
    u8 *player = (u8 *)&Player_work;
    s32 row = (s16)(*(s32 *)(actor + 0x520) >> 10);

    if (row >= 6) {
        actor[9] = 1;
        return;
    }
    actor[9] = Big_actor00_attack_tbl[row][*(u16 *)(actor + 0x442) & 3];
    *(s16 *)(actor + 0xA) = 0;
    if (actor[9] != 9) {
        if (!(((s32 (*)(u8 *, s32, s32))Big_actor00_face_turn)(actor, 9, 0) & 2)) {
            *(W6Vec8 *)(actor + 0x4F8) = *(W6Vec8 *)(actor + 0x14);
            *(W6Vec8 *)(actor + 0x500) = Big_actor00_spot_tbl[actor[0x52E]];
            *(s16 *)(actor + 0x506) = Vec_heading(actor + 0x500, player + 0x14);
            *(s16 *)(actor + 0x4FE) = *(u16 *)(actor + 0x56);
            actor[0x528] = 0;
            actor[9] = 5;
            *(s16 *)(actor + 0xA) = 0;
        }
    }
}

#include "stage_w7_8011d830.h"

/* Adds this frame's hit spheres: parts 3, 6, 9, 12, then 2, 5, 8, 11, and one in front of part 0. Each
   attacks with the parameter row's value and records the hits it takes in the work area. */
s32 Big_actor00_hit_add(u8 *actor)
{
    Work8011D830 *work;
    s16 i;

    work = (Work8011D830 *)(actor + 0x440);
    work->key = *(u8 *)(Big_actor_param_tbl[actor[2]] + 0xA);
    for (i = 0; i < 8; i++) {
        if (i < 4) {
            work->pos = ((Upper8011D830 *)actor)->upper[i].pos;
        } else {
            work->pos = ((Actor8011D830 *)actor)->lower[i].pos;
        }
        Hit_sphere_add(&work->pos, 0xC8, 0, 0x8000, actor[1], (s32 *)work->trail[i],
                      work->key | 0x04880000, 0x800000, 0);
    }
    work->pos = *(Vec8011D830 *)(actor + 0x180);
    work->pos.x += rsin(*(s16 *)(actor + 0x56) + 0x800) >> 5;
    work->pos.z += rcos(*(s16 *)(actor + 0x56) + 0x800) >> 5;
    Hit_sphere_add(&work->pos, 0xC8, 0, 0x8000, actor[1], (s32 *)work->last,
                  work->key | 0x04880000, 0x800000, 0);
    return 1;
}

#include "stage_walker_hits_8011da0c.h"

/* Takes the hits on the nine spheres off its life and lights the parts hit; during action 3 hits only
   sound. Life can reach 0 only in the box of spot 1 (action 11). Enough damage to the first limb, while
   on the ground, sets action 10; low life sets work flags 0x200 and 0x400. Returns 1. */
M2C_UNK Big_actor00_damage_take(void *arg) {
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
void Big_actor09_r5_main(UpdateActor *actor) {
    Big_actor09_r5_mode_tbl[actor->routine]();
    if ((actor->flags & 2) && (M2C_FIELD(actor, s32 *, 0x524) != 0)) {
        Shadow_queue_obj(actor, 0x20, 0x200, 0);
    }
}

#include "stage_rec_8011de74.h"
extern Rec8011DE74 Actor_pool[];
extern s32 D_80131A74[];
extern u8 Big_actor09_r5_talk_box[];
extern s16 Big_actor09_r5_face_no;

/* Sets up the actor on the floor with its first animation, remembers the live actor of kind 0x2A as its
   partner, saves itself for other code and goes to mode 1. */
void Big_actor09_r5_init(u8 *actor) {
    s16 i;
    s32 height;
    s32 facing;

    actor[0] |= 2;
    *(s16 *)(actor + 0x54) = 0;
    facing = *(s8 *)(actor + 0xC);
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x56) = facing << 4;
    Big_actor09_r5_face_no = 0;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x2000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x78) = 0;
    *(u8 **)(actor + 0x10) = Big_actor09_r5_talk_box;
    height = Obj_ground_height_get(actor);
    *(s16 *)(actor + 0x16) = height;
    *(s32 *)(actor + 0x20) = height << 16;
    actor[0xD] = 0;
    actor[0xE] = D_80131A74[0];
    Obj_anim_set(actor, D_80131A74[*(s8 *)(actor + 0xD) * 2 - 1], 0);
    for (i = 0; i < 0x10; i++) {
        if ((Actor_pool[i].flags & 1) && Actor_pool[i].kind == 0x2A) {
            *(Rec8011DE74 **)(actor + 0x520) = &Actor_pool[i];
        }
    }
    actor[9] = 0;
    *(s32 *)(actor + 0x524) = 0;
    D_80138088 = (s32)actor;
    actor[8]++;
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
    extern s32 D_80131A74[];
    extern Face_8011DFD4 Big_actor09_r5_face_tbl[];
    void Big_actor09_r5_talk();
    Actor_8011DFD4 *actor = arg;
    Player_8011DFD4 *player;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    player = (Player_8011DFD4 *)&Player_work;
    if (actor->frame++ == D_80131A74[actor->cue * 2]) {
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
        Obj_anim_set(actor, D_80131A74[actor->cue * 2 - 1], 0);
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
    extern s32 D_80131A74[];
    extern s32 Big_actor09_r5_cue_tbl[];
#define actor ((Actor_8011E334 *)arg)
    s8 timer = actor->timer++;
    s8 step = actor->step;

    if (timer == D_80131A74[step * 2]) {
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
    } else if (D_80131A74[step * 2 - 1] != -1) {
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
void Big_actor09_r5_mode4(void *actor) {
    if (M2C_FIELD(actor, s8 *, 0xF) == 0) {
        Obj_anim_set(actor, 2, 0);
        M2C_FIELD(actor, s8 *, 0xF) = (s8) ((u8) M2C_FIELD(actor, s8 *, 0xF) + 1);
    }
}

/* The talk: stops the player, points the camera at this actor and shows message 1, then points it at
   the other actor and shows message 0xB, then gives control back. */
void Big_actor09_r5_talk(u8 *actor) {
    u8 *player = (u8 *)&Player_work;
    ActorFixed pos;
    u8 *partner;

    switch (actor[0xA]) {
    case 0:
        *(u8 *)&D_800C4C49 = 0xFF;
        *(u8 *)&Scene_work = 1;
        player[0] &= 0xFD;
        pos.x = *(s16 *)(actor + 0x180);
        pos.y = *(s16 *)(actor + 0x182) + 0x10;
        pos.z = *(s16 *)(actor + 0x184);
        Camera_shot_start(&pos, 0x100, 0xC00, Camera_pitch);
        actor[0xF] = 0;
        actor[0xA]++;
        break;
    case 1:
        if (Camera_in_move() == 0) {
            MojiTaskExec2(0, 1);
            actor[0xA]++;
        }
        break;
    case 2:
        if (!(*(s32 *)Moji_flag & 0x08000000)) {
            actor[0xF] = 0;
            actor[0xA]++;
            partner = (u8 *)D_8013808C;
            pos.x = *(s16 *)(partner + 0x180);
            pos.y = *(s16 *)(partner + 0x182);
            pos.z = *(s16 *)(partner + 0x184);
            Camera_shot_start(&pos, 0x100, 0x400, 0x100);
        }
        break;
    case 3:
        if (Camera_in_move() == 0) {
            MojiTaskExec2(0, 0xB);
            actor[0xA]++;
        }
        break;
    case 4:
        if (!(*(s32 *)Moji_flag & 0x08000000)) {
            actor[0xA]++;
            Camera_shot_end();
        }
        break;
    case 5:
        if (Camera_in_move() == 0) {
            player[0xBD] &= 0xDF;
            player[0] |= 2;
            actor[9] = 0;
            *(u8 *)&D_800C4C49 = 0;
            *(u8 *)&Scene_work = 0;
        }
        break;
    }
}

extern void (*Big_actor09_r6_mode_tbl[])();
extern u16 *D_80137F80;
extern u16 *Big_actor09_r6_mouth_now;
extern u16 *D_80137F88;
extern u16 *D_80137F8C;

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
            actor->x15E = 0x3126;
        } else {
            actor->x15E = 0x3547;
        }
    } else {
        actor->x15E = 0x4210;
    }
    work->previous = work->held;
    work->random = rand();
    work->leftBefore = work->left;
    work->rightBefore = work->right;
    D_80137F88 = D_80137F80;
    D_80137F8C = Big_actor09_r6_mouth_now;
    Big_actor09_r6_mode_tbl[actor->routine](actor);
    if (actor->prevAction != actor->action) {
        Obj_anim_set(actor, actor->action, 0);
    } else if (work->held & 1) {
        Obj_anim_step(actor);
    } else {
        Obj_anim_set(actor, actor->action, actor->seq0);
    }
    if (work->leftBefore != work->left) {
        Model_part_uv_copy(*(s32 *)((u8 *)actor + 0x88), 0x10000F,
                      ((s32 (*)(s32, s32, s32, s32))Uv_cell_offset)(work->left, 0x33, 0x37, 5));
    }
    if (work->rightBefore != work->right) {
        Model_part_uv_copy(*(s32 *)((u8 *)actor + 0x88), 0x120011,
                      ((s32 (*)(s32, s32, s32, s32))Uv_cell_offset)(work->right, 0x33, 0x37, 5));
    }
}

/* Mode 0 of big actor 0x09 routine 6: clears the face record at 0x500 (animation running),
 * loads the model and animation 0, goes to mode 1 and runs it at once. */
void Big_actor09_r6_init(void *actor) {
    M2C_FIELD(actor, s16 *, 0x54) = 0;
    M2C_FIELD(actor, s16 *, 0x58) = 0;
    M2C_FIELD(actor, s32 *, 0x64) = 0;
    M2C_FIELD(actor, s16 *, 0x502) = 1;
    M2C_FIELD(actor, s16 *, 0x500) = 1;
    M2C_FIELD(actor, s32 *, 0x504) = 0;
    M2C_FIELD(actor, s32 *, 0x508) = 0;
    M2C_FIELD(actor, s32 *, 0x50C) = 0;
    M2C_FIELD(actor, s32 *, 0x510) = 0;
    M2C_FIELD(actor, u8 *, 0) = (u8) (M2C_FIELD(actor, u8 *, 0) | 2);
    Obj_model_set((s32) actor, 0);
    M2C_FIELD(actor, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(actor, s32 *, 0x15C) = 0x200;
    Obj_anim_set(actor, 0, 0);
    M2C_FIELD(actor, u8 *, 8) = (u8) (M2C_FIELD(actor, u8 *, 8) + 1);
    Big_actor09_r6_play(actor);
}

M2C_UNK Big_actor09_r6_mouth_talk(void *);
extern s32 (*Big_actor09_r6_act_tbl[])();

/* Mode 1: runs the action of byte 9, then the talking mouth. */
void Big_actor09_r6_play(void *actor) {
    Big_actor09_r6_act_tbl[M2C_FIELD(actor, u8 *, 9)]();
    Big_actor09_r6_mouth_talk(actor);
}

M2C_UNK Big_actor_free();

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
extern u16 *D_80137F8C;
#include "stage_repeat_8011f5a0.h"

/* The talking mouth: while face flag bit 2 is set, takes the next of six pictures from the
 * current talk table every third frame, in a loop of 16 frames. The loop restarts when the
 * table or that flag changes. */
M2C_UNK Big_actor09_r6_mouth_talk(void *self) {
#define actor ((Actor_8011F5A0 *)self)
    Repeat_8011F5A0 *talk = &actor->input;
    if (Big_actor09_r6_mouth_now != D_80137F8C || ((actor->input.held ^ actor->input.previous) & 4)) {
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
void Big_actor09_r7_face_run(UpdateActor *actor, u8 *work);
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
extern u8 D_800C4C4D;
extern u8 Scene_part;
extern s32 Scene_cue_time;
void Big_actor09_r7_face_set(u8 *, s32);
void Big_actor09_r7_emitters_spawn(UpdateActor *);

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
            *(s32 *)((u8 *)actor + 0x158) = 0x2000200;
            *(s32 *)((u8 *)actor + 0x15C) = 0x200;
            actor->x15E = 0x4210;
            *(s32 *)((u8 *)actor + 0x78) = 0;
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
            if (D_800C4C4D == 4 && Scene_part == 0 && Scene_cue_time == 1) {
                actor->step = 0;
                actor->padA[0] = 0;
                actor->routine++;
            }
        }
        break;
    }
    Shadow_queue_obj(actor, 0x30, 0x200, 0);
}

void Big_actor09_r7_emitters_high_spawn(u8 *);
void Big_actor09_r7_emitter_spawn(u8 *);

#include "stage_w11_scene.h"

/* Mode 1: the first frame resets the face and counters, throws a burst of particle emitters and starts the
 * motion. Later, at cue frames 14, 24 and 40 of part 0, sets face 1 and adds one small emitter. The struct's
 * "busy" is the scene's part and "mode" its cue time. */
void Big_actor09_r7_play(u8 *actor, u8 *state) {
    SceneView8011F988 *scene = (SceneView8011F988 *)&Scene_work;

    if (actor[9] == 0) {
        state[0x15] = 0;
        state[0x14] = 0;
        Big_actor09_r7_face_set(state, 0);
        Big_actor09_r7_emitters_high_spawn(actor);
        Obj_anim_set(actor, Big_actor09_r7_anim_tbl[actor[8]], 0);
        actor[9]++;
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

void Big_actor09_r7_face_set(u8 *state, s32 mode);

/* Mode 2: plays its motion while switching between faces 5 and 2 at fixed frame counts. */
void Big_actor09_r7_mode2(u8 *actor, u8 *state) {
    if (actor[9] == 0) {
        Big_actor09_r7_face_set(state, 5);
        Obj_anim_set(actor, Big_actor09_r7_anim_tbl[actor[8]], 0);
        state[0x16] = 0;
        actor[9]++;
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
void Big_actor09_r7_wait(u8 *actor, u8 *state) {
    if (*(u8 *)&D_800C4C4F == 3) {
        actor[9]++;
        D_800C4C4F++;
    }
    if (actor[9] == 0) {
        ((void (*)(u8 *, s32))Big_actor09_r7_face_set)(state, 3);
        Obj_anim_set(actor, Big_actor09_r7_anim_tbl[actor[8]], 0);
    } else {
        if (*(s8 *)(actor + 0xA7) == -1) {
            actor[9] = 0;
            *(u16 *)(actor + 0x56) += 0x80;
            actor[8]++;
        }
        Obj_anim_step((UpdateActor *)actor);
    }
    Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
}

/* Mode 4: faces 0x800 and moves about 4 units a frame along +z, playing sound 0x111 on marked
 * animation frames. The second time the animation reaches its end it goes to the next mode. */
void Big_actor09_r7_walk(u8 *actor, u8 *state) {
    if (actor[9] == 0) {
        *(s16 *)(actor + 0x56) = 0x800;
        Obj_anim_set(actor, Big_actor09_r7_anim_tbl[actor[8]], 0);
        state[0x14] = 0;
        actor[9]++;
    } else {
        if (*(s8 *)(actor + 0xA7) & 0x80) {
            if (state[0x14] != 0) {
                actor[9] = 0;
                actor[8]++;
                goto update;
            }
            state[0x14]++;
        }
        *(s32 *)(actor + 0x24) += 0x43E1D;
        *(u16 *)(actor + 0x18) += 4;
    update:
        Obj_anim_step((UpdateActor *)actor);
    }
    if (*(s8 *)(actor + 0xA6) != 0) {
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
void Big_actor09_r7_mode6(u8 *actor, u8 *state) {
    if (actor[9] == 0) {
        *(u16 *)(actor + 0x56) += 0x200;
        Big_actor09_r7_face_set(state, 6);
        Obj_anim_set(actor, Big_actor09_r7_anim_tbl[actor[8]], 0);
        state[0x15] = 0;
        state[0x16] = 0;
        actor[9]++;
    } else {
        if (*(s8 *)(actor + 0xA7) == -1) {
            actor[9] = 0;
            actor[8]++;
        }
        switch (state[0x16]) {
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
        state[0x16]++;
        if (state[0x15] < 0xAA && actor[0xA4] == 0xE) {
            Obj_anim_set(actor, Big_actor09_r7_anim_tbl[actor[8]], 0xE);
            state[0x15]++;
        } else {
            Obj_anim_step((UpdateActor *)actor);
        }
    }
}

/* Mode 7: plays its last motion and frees the big actor when it ends. */
void Big_actor09_r7_leave(u8 *actor, u8 *state) {
    if (actor[9] == 0) {
        Big_actor09_r7_face_set(state, 3);
        Obj_anim_set(actor, Big_actor09_r7_anim_tbl[actor[8]], 0);
        actor[9]++;
    } else {
        if (*(s8 *)(actor + 0xA7) == -1) {
            Big_actor_free(actor);
        }
        Obj_anim_step((UpdateActor *)actor);
    }
}

extern s32 Big_actor09_r7_eyes_tbl[];
extern s32 Big_actor09_r7_mouth_tbl[];

/* Starts the face of the given number: rewinds the eye and mouth tracks and points them at that
 * face's two picture lists. */
void Big_actor09_r7_face_set(u8 *face, s32 number) {
    *(s16 *)(face + 0x4) = 0;
    *(s16 *)(face + 0x2) = 0;
    *(s16 *)(face + 0x0) = 0;
    *(s16 *)(face + 0xA) = 0;
    *(s16 *)(face + 0x8) = 0;
    *(s16 *)(face + 0x6) = 0;
    *(s32 *)(face + 0xC) = Big_actor09_r7_eyes_tbl[number];
    *(s32 *)(face + 0x10) = Big_actor09_r7_mouth_tbl[number];
}

#include "stage_w7_80120120.h"

#define face ((Face80120120 *)work)

/* Advances the eye and mouth tracks one entry (0x3FFF holds the current one and 0x7FFF
 * goes back to the start) and uploads a picture to model part 0xF or 0x11 when it changed. */
void Big_actor09_r7_face_run(UpdateActor *actor, u8 *work)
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
        Model_part_uv_copy(*(s32 *)((u8 *)actor + 0x88), 0x10000F,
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
        Model_part_uv_copy(*(s32 *)((u8 *)actor + 0x88), 0x120011,
                      ((s32 (*)(s32, s32, s32, s32))Uv_cell_offset)(face->track[1].frame, 0x33, 0x37, 5));
    }
}
#undef face

extern u8 Big_actor09_r7_emitters_x_tbl[];
extern u8 Big_actor09_r7_emitters_z_tbl[];

/* Throws eight effects of kind 0x0B variant 1 (particle emitters) around the actor, at x and z
 * offsets from two tables and a random height. */
void Big_actor09_r7_emitters_spawn(UpdateActor *self) {
    u8 *actor = (u8 *)self;
    u8 *effect;
    s32 i;

    for (i = 0; i < 8; i++) {
        effect = Effect_alloc();
        if (effect != NULL) {
            effect[0] = 1;
            effect[2] = 0xB;
            effect[3] = 1;
            effect[0xC] = 0;
            effect[0xD] = 0;
            *(s16 *)(effect + 0x1C) = *(u16 *)(actor + 0x14) + (s8)Big_actor09_r7_emitters_x_tbl[i];
            *(s16 *)(effect + 0x1E) = *(u16 *)(actor + 0x16) + (rand() & 0x3F) - 0x20;
            *(s16 *)(effect + 0x20) = *(u16 *)(actor + 0x18) + (s8)Big_actor09_r7_emitters_z_tbl[i];
            effect[9] = rand() & 0xF;
        }
    }
}

extern u8 Big_actor09_r7_emitters_high_x_tbl[];
extern u8 Big_actor09_r7_emitters_high_y_tbl[];
extern u8 Big_actor09_r7_emitters_high_z_tbl[];

/* Throws eight effects of kind 0x0B variant 1 (particle emitters) around a point 0x78 above the
 * actor, at offsets from three tables. */
void Big_actor09_r7_emitters_high_spawn(u8 *actor) {
    u8 *effect;
    s32 i;
    for (i = 0; i < 8; i++) {
        effect = Effect_alloc();
        if (effect != NULL) {
            effect[0] = 1;
            effect[2] = 0xB;
            effect[3] = 1;
            effect[0xC] = 0;
            effect[0xD] = 0;
            *(s16 *)(effect + 0x1C) = *(u16 *)(actor + 0x14) + (s8)Big_actor09_r7_emitters_high_x_tbl[i];
            *(s16 *)(effect + 0x1E) = *(u16 *)(actor + 0x16) + (s8)Big_actor09_r7_emitters_high_y_tbl[i] - 0x78;
            *(s16 *)(effect + 0x20) = *(u16 *)(actor + 0x18) + (s8)Big_actor09_r7_emitters_high_z_tbl[i];
            effect[9] = rand() & 0xF;
        }
    }
}

/* Adds one effect of kind 0x0B variant 0 (an emitter of small particles) near the actor's x and z, at the
 * fixed height -0x84 (not measured from the actor). */
void Big_actor09_r7_emitter_spawn(u8 *actor) {
    u8 *effect = Effect_alloc();

    if (effect != 0) {
        effect[0] = 1;
        effect[2] = 0xB;
        effect[3] = 0;
        effect[0xC] = 0;
        effect[0xD] = 0;
        *(u16 *)(effect + 0x1C) = *(u16 *)(actor + 0x14) + ((rand() & 1) - 8);
        *(s16 *)(effect + 0x1E) = -0x84;
        *(u16 *)(effect + 0x20) = *(u16 *)(actor + 0x18) + ((rand() & 1) - 0xF);
        effect[9] = 0;
    }
}

#include "stage_w11_vec.h"
extern void (*Shot01_mode_tbl[])(u8 *);

/* Keeps the last position and angles, then runs the routine for the shot's mode. */
void Shot01_main(u8 *actor) {
    *(Vec16_801204C4 *)(actor + 0x2C) = *(Vec16_801204C4 *)(actor + 0x14);
    *(Vec32_801204C4 *)(actor + 0x34) = *(Vec32_801204C4 *)(actor + 0x1C);
    *(Vec16_801204C4 *)(actor + 0x5C) = *(Vec16_801204C4 *)(actor + 0x54);
    Shot01_mode_tbl[actor[8]](actor);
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
extern u8 D_80131CC5[], D_80131CD1[];
/* Moves the thrown shot by its speed and acceleration, turning it or cycling six frames. Frees it when its time ends
   or it reaches height 0; a hit or the map sends it to removal, and unless byte 0xF has 0x4 the block is damaged.
   After the free it still goes on to the hit tests. */
void Shot01_play(u8 *actor) {
    s32 frame;
    s32 hit;

    M2C_FIELD(actor, u8 *, 0xB)--;
    if (!(M2C_FIELD(actor, u8 *, 0xF) & 1)) {
        M2C_FIELD(actor, u16 *, 0x9A) = (M2C_FIELD(actor, u16 *, 0x9A) + 8) & 0x3F;
    } else {
        frame = (0xF0 - M2C_FIELD(actor, u8 *, 0xB)) % 6;
        if (!(M2C_FIELD(actor, u8 *, 0xF) & 8)) {
            M2C_FIELD(actor, u8 *, 0x96) = Shot01_uv_tbl[frame * 2];
            M2C_FIELD(actor, u8 *, 0x97) = D_80131CC5[frame * 2];
        } else {
            M2C_FIELD(actor, u8 *, 0x96) = Shot01_uv2_tbl[frame * 2];
            M2C_FIELD(actor, u8 *, 0x97) = D_80131CD1[frame * 2];
        }
        M2C_FIELD(actor, s32 *, 0x8C) = 0x2C808080;
        Shadow_queue_pos(actor + 0x14, 0x30, 0x200, 0);
    }
    if ((M2C_FIELD(actor, u8 *, 0xB) != 0) && (M2C_FIELD(actor, s16 *, 0x16) < 0)) {
        M2C_FIELD(actor, u16 *, 0x44) += M2C_FIELD(actor, u16 *, 0x4C);
        M2C_FIELD(actor, u16 *, 0x46) += M2C_FIELD(actor, u16 *, 0x4E);
        M2C_FIELD(actor, u16 *, 0x48) += M2C_FIELD(actor, u16 *, 0x50);
        M2C_FIELD(actor, s32 *, 0x1C) += M2C_FIELD(actor, s16 *, 0x44) << 8;
        M2C_FIELD(actor, s32 *, 0x20) += M2C_FIELD(actor, s16 *, 0x46) << 8;
        M2C_FIELD(actor, s32 *, 0x24) += M2C_FIELD(actor, s16 *, 0x48) << 8;
        Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
        M2C_FIELD(actor, u16 *, 0x90) = M2C_FIELD(actor, u16 *, 0x14);
        M2C_FIELD(actor, u16 *, 0x92) = M2C_FIELD(actor, u16 *, 0x16);
        M2C_FIELD(actor, u16 *, 0x94) = M2C_FIELD(actor, u16 *, 0x18);
    } else {
        M2C_FIELD(actor, u8 *, 0) = 0;
        Shot_free(actor);
    }
    if (M2C_FIELD(actor, s32 *, 0xBC) & 0x02000000) {
        M2C_FIELD(actor, s32 *, 0xBC) = 0;
        M2C_FIELD(actor, u8 *, 8)++;
    } else {
        Hit_sphere_add(actor + 0x14, M2C_FIELD(actor, u16 *, 0x98), 0, 0xA000, M2C_FIELD(actor, u8 *, 1),
                      (s32 *) (actor + 0xBC), M2C_FIELD(actor, s8 *, 0xE) | 0x08000000, 0, 0x80);
        M2C_FIELD(actor, s32 *, 0xBC) = 0;
        hit = Obj_map_hit_check(actor);
        if (hit != 0) {
            M2C_FIELD(actor, u8 *, 8)++;
        }
        if (!(M2C_FIELD(actor, u8 *, 0xF) & 4)) {
            Map_break_hit(hit, 0x28);
        }
    }
}

u8 *Effect_alloc(void);
void Shot_free(void *work);
void Shot01_blast_set(u8 *work, u8 *spawned);
void Shot01_puff_set(u8 *work, u8 *spawned);

/* Leaves an effect where the shot ends, a blast if byte 0xF has 0x1 and else a puff, and frees the shot. */
void Shot01_free(u8 *work) {
    u8 *effect = Effect_alloc();

    if (effect != 0) {
        if (work[0xF] & 1) {
            Shot01_blast_set(work, effect);
        } else {
            Shot01_puff_set(work, effect);
        }
    }
    work[0] = 0;
    Shot_free(work);
}

/* Sets up the effect as a blast (kind 0x80, variant 0x42) at the shot's position. */
void Shot01_blast_set(u8 *work, u8 *effect) {
    typedef struct { s16 x, y, z, w; } Pos_801209F8;
    effect[0] = 7;
    effect[2] = 0x80;
    effect[3] = 0x42;
    *(Pos_801209F8 *)(effect + 0x38) = *(Pos_801209F8 *)(work + 0x14);
}

/* Sets up the effect as a puff (kind 0x83) at the x and z of the shot, at height -1. */
void Shot01_puff_set(u8 *work, u8 *effect) {
    effect[0] = 3;
    effect[2] = 0x83;
    effect[3] = 0;
    *(s16 *)(effect + 0x1C) = *(u16 *)(work + 0x14);
    *(s16 *)(effect + 0x1E) = -1;
    *(s16 *)(effect + 0x20) = *(u16 *)(work + 0x18);
}

/* Entry: runs the mode routine. */
void Shot04_main(u8 *obj) {
    Shot04_mode_tbl[obj[0x8]](obj);
}

#include "stage_w4_hover_actor.h"
M2C_UNK RotMatrix(void *, void *);
M2C_UNK Shot04_pitch_set(void *, s32);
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
M2C_UNK Shot04_pitch_set();

/* Mode 1: keeps the last place and angles, runs the action (byte 9), puts the shot on the floor,
 * pitches it to the slope, builds the matrix and adds it to the frame's solid objects. */
void Shot04_play(u8 *shot) {
    s32 scale[3];

    *(ActorVec16 *)(shot + 0x2C) = *(ActorVec16 *)(shot + 0x14);
    *(ActorVec32 *)(shot + 0x34) = *(ActorVec32 *)(shot + 0x1C);
    *(ActorVec16 *)(shot + 0x5C) = *(ActorVec16 *)(shot + 0x54);
    *(s16 *)(shot + 0x58) = 0;
    *(s16 *)(shot + 0x54) = 0;
    Shot04_act_tbl[shot[9]](shot);
    *(s16 *)(shot + 0x16) = Map_ground_height_get(shot + 0x14);
    Shot04_pitch_set(shot, 0x100);
    *(s32 *)(shot + 0x20) = *(s16 *)(shot + 0x16) << 16;
    *(ActorVec16 *)(shot + 0xAC) = *(ActorVec16 *)(shot + 0x14);
    RotMatrixYXZ(shot + 0x54, shot + 0x8C);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(shot + 0x8C, scale);
    Obj_solid_add((UpdateActor *)shot, 1, -1, 0x01000008);
}

/* Gives the shot slot back. */
void Shot04_free(void) {
    ((void (*)())Shot_free)();
}

/* Does nothing. */
void Shot04_mode3(EVE_WORK *work) {
}

M2C_UNK Shot04_node_pick();

/* Action 0: picks the first node of the route and goes to action 1. The picker is called with no
 * argument: the shot is still in the register. */
void Shot04_act_start(void *shot) {
    Shot04_node_pick();
    M2C_FIELD(shot, u8 *, 9) = (u8) (M2C_FIELD(shot, u8 *, 9) + 1);
}

s32 Shot04_turn_try(void *);
M2C_UNK Shot04_turn_move(void *);
M2C_UNK Shot04_speed_set();

/* Action 1, driving: sets the speed for the node ahead and moves along the heading. Where a turn
 * starts it goes to action 2 and makes the first piece of the arc (speed * 3 / 32 added to the arc
 * angle). */
void Shot04_act_drive(void *shot) {
    Shot04_speed_set();
    if ((Shot04_turn_try(shot) << 0x10) == 0) {
        Obj_move_by_heading(shot, (s32) M2C_FIELD(shot, s16 *, 0x44), 0, 0);
        return;
    }
    M2C_FIELD(shot, s8 *, 9) = 2;
    M2C_FIELD(shot, u16 *, 0xDE) = (u16) (M2C_FIELD(shot, u16 *, 0xDE) + ((s32) (M2C_FIELD(shot, s16 *, 0x44) * 3) >> 5));
    Shot04_turn_move(shot);
}

#include "stage_grid_step.h"

/* Action 2, turning: runs round a quarter circle. When the arc angle passes 0x400 it takes the new
 * quarter heading, stands at the arc's end, picks the next node and returns to action 1. The distance
 * to the node is held at 0x7FFF meanwhile. */
void Shot04_act_turn(u8 *shot) {
    GridStep *step = (GridStep *)(shot + 0xCC);
    s32 angle;
    s8 dir;

    Shot04_speed_set(shot);
    step->limit = 0x7FFF;
    step->distance += (*(s16 *)(shot + 0x44) * 3) >> 5;
    if ((s16)step->distance > 0x400) {
        step->distance -= 0x400;
        if (step->data[step->index * 8 + 2] & 0x10) {
            dir = -1;
            angle = (step->heading << 10) + 0xC00;
        } else {
            dir = 1;
            angle = (step->heading << 10) + 0x400;
        }
        *(s16 *)(shot + 0x56) = angle & 0xFFF;
        *(s16 *)(shot + 0x14) = step->x;
        *(s16 *)(shot + 0x18) = step->z;
        if (step->heading == 0) {
            *(s16 *)(shot + 0x14) -= dir * step->distance;
            *(s16 *)(shot + 0x18) -= 0x200;
        } else if (step->heading == 1) {
            *(s16 *)(shot + 0x14) -= 0x200;
            *(s16 *)(shot + 0x18) += dir * step->distance;
        } else if (step->heading == 2) {
            *(s16 *)(shot + 0x14) += dir * step->distance;
            *(s16 *)(shot + 0x18) += 0x200;
        } else {
            *(s16 *)(shot + 0x14) += 0x200;
            *(s16 *)(shot + 0x18) -= dir * step->distance;
        }
        *(s32 *)(shot + 0x1C) = *(s16 *)(shot + 0x14) << 16;
        *(s32 *)(shot + 0x24) = *(s16 *)(shot + 0x18) << 16;
        Shot04_node_pick(shot);
        step->distance = 0;
        step->flags &= 0xFE;
        shot[9] = 1;
    } else {
        Shot04_turn_move(shot);
    }
}

#include "stage_tile_step.h"

/* Returns 1 and sets up the arc (centre, start angle, new heading) when the shot has just passed the node it
 * is driving to. Bit 0x10 of the node's flags gives the turn side; the start angle is the distance it is past
 * the node. After a timed wait at a node (bit 0x40 of the route flags left on) it first picks the next node
 * and returns 0. */
s32 Shot04_turn_try(void *shot) {
    u8 *work = shot;
    TileStepPart *part = (TileStepPart *)(work + 0xCC);
    u8 dir;
    u8 flip;
    s16 z;
    s16 x;
    s32 tileX;
    u16 base;
    s32 add;
    s32 result;

    if ((work[0xDB] & 0xE0) == 0x40) {
        Shot04_node_pick(work);
        work[0xDB] &= 0xBF;
        return 0;
    }
    result = 0;
    dir = *(s16 *)(work + 0x56) >> 10;
    tileX = *(s16 *)(work + 0x14) >> 9;
    x = tileX + 0x40;
    part->dir = dir;
    z = (*(s16 *)(work + 0x18) >> 9) + 0x40;
    if (dir == 0) {
        z++;
    } else if (dir == 1) {
        x++;
    }
    if (x == part->table[part->step].x && z == part->table[part->step].z) {
        flip = (part->table[part->step].flags & 0x10) >> 4;
        part->offset = (*(u16 *)(work + 0x14) & 0x1FF) + (*(u16 *)(work + 0x18) & 0x1FF);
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
M2C_UNK Shot04_turn_move(void *arg)
{
#define actor ((u8 *)arg)
    s8 dir;
    s32 side;
    s32 forward;
    s32 sine;
    u8 *part;

    dir = 1;
    part = actor + 0xCC;
    if ((*(u8 **)(actor + 0xCC))[actor[0xDA] * 8 + 2] & 0x10) {
        dir = -1;
    }
    side = rcos(*(s16 *)(actor + 0xDE)) << 13;
    sine = rsin(*(s16 *)(actor + 0xDE));
    *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0xE2) << 16;
    *(volatile s32 *)(actor + 0x24) = *(s16 *)(actor + 0xE4) << 16;
    forward = sine << 13;
    if (actor[0xD8] == 0) {
        *(s32 *)(actor + 0x24) -= forward;
        *(s32 *)(actor + 0x1C) += dir * side;
    } else if (actor[0xD8] == 1) {
        *(s32 *)(actor + 0x1C) -= forward;
        *(s32 *)(actor + 0x24) -= dir * side;
    } else if (actor[0xD8] == 2) {
        *(s32 *)(actor + 0x24) += forward;
        *(s32 *)(actor + 0x1C) -= dir * side;
    } else {
        *(s32 *)(actor + 0x1C) += forward;
        *(s32 *)(actor + 0x24) += dir * side;
    }
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
    *(s16 *)(actor + 0x56) = (part[0xC] << 10) + dir * *(u16 *)(part + 0x12);
#undef actor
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
M2C_UNK Shot04_speed_set(void *arg) {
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
M2C_UNK Shot04_pitch_set(void *arg0, s32 reach) {
#define actor ((u8 *)arg0)
    s16 pos[3];
    s16 flags;
    s16 front;
    s16 back;
    s32 speed;

    if ((s16)reach != 0) {
        flags = *(s16 *)(actor + 0x56) >> 10;
        pos[0] = *(u16 *)(actor + 0x14);
        pos[1] = *(u16 *)(actor + 0x16) - 0x80;
        pos[2] = *(u16 *)(actor + 0x18);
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
        *(u16 *)(actor + 0x54) += ((flags & 2) - 1) * (back - front) * 3;
        speed = *(s16 *)(actor + 0x4C);
        if (speed > 0) {
            *(u16 *)(actor + 0x54) -= speed >> 1;
        } else {
            *(u16 *)(actor + 0x54) -= speed << 1;
        }
    }
#undef actor
}

#include "stage_pick_1218a4.h"
extern Len1218A4 Shot04_loop_len_tbl[];

/* Picks the route node to drive to next (byte 0xDA). A record of kind 6 walks a fixed list in a loop.
 * Else up to three or four neighbours are tried, each taken by the chance (in
 * sixteenths) in its low four flag bits, and always if that is 0 or it is the last one;
 * the neighbours come from the record while in action 0 and from the current node after. */
M2C_UNK Shot04_node_pick(u8 *actor) {
    Set1218A4 *set = (Set1218A4 *)(actor + 0xCC);
    Step1218A4 *step = (Step1218A4 *)(*(s8 *)(actor + 0xD) * 8 + *(s32 *)(actor + 0xD0));
    u8 move;
    s16 i;
    s32 chance;
    s32 roll;

    if (step->b4 == 6) {
        if (actor[9] == 0) {
            *(s16 *)(actor + 0xE6) = step->b5;
        }
        actor[0xDA] = (*(u8 **)(actor + 0xD4))[*(s16 *)(actor + 0xE6)];
        *(s16 *)(actor + 0xE6) = (*(s16 *)(actor + 0xE6) + 1) % Shot04_loop_len_tbl[*(s8 *)(actor + 0xC)].count;
    } else {
        for (i = 0; i < 4; i++) {
            if (actor[9] == 0) {
                move = ((Seq1218A4 *)set->steps)[*(s8 *)(actor + 0xD)].next[i];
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
    spherePos[0] = M2C_FIELD(shot, u16 *, 0x90);
    spherePos[1] = M2C_FIELD(shot, u16 *, 0x92);
    spherePos[2] = M2C_FIELD(shot, u16 *, 0x94);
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
    object->xA = 0;
    object->xC = 0;
    object->xE = 0;
    object->frame = 0;
    object->x7C = 0;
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
    object->x78 = 0;
    if (object->kind & 0x80) {
        object->u = Shot06_alt_uv_tbl[object->frame].u;
        object->v = Shot06_alt_uv_tbl[object->frame].v;
    } else {
        object->u = Shot06_uv_tbl[object->frame].u;
        object->v = Shot06_uv_tbl[object->frame].v;
    }
    object->radius = 0x20;
    object->x74 = 1;
    object->flags |= 2;
    if (Shot06_map_step(object)) {
        object->routine = 3;
        object->xD = 0;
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
        obj->xA = 1;
        obj->launchSpeed = 0;
    } else if (obj->xA != 0) {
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
        if (obj->x7C == 0) {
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
    obj->x7C = 0;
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
        obj->xD = 0;
    }
    if (obj->xC >= 0x96) {
        obj->routine = 3;
        obj->xD = 0;
    } else {
        obj->xC++;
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
        obj->xA = 1;
        obj->routine = 1;
        obj->accelX = 0;
        obj->accelY = 0x200;
        obj->accelZ = 0;
        obj->launchSpeed = 0;
    } else if (obj->xA != 0) {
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
    timer = obj->xD;
    if (timer < 0x1E) {
        every = timer < 0xF ? 1 : -1;
        if (timer & every) {
            if (*(u8 *)&obj->color == 0xFF) {
                obj->color = 0x2C808080;
            } else {
                obj->color = 0x2CFFFFFF;
            }
        }
        obj->xD++;
        return;
    }
    BURST_THROWN_OBJECT(obj, effect);
}
#undef BURST_THROWN_OBJECT

#include "stage_effect_vec.h"
/* Mode 4: copies the current position over the previous ones and rebuilds the picture, and
   marks it visible. It does not move or change mode here. Shot06_init ends in this mode when
   the object is at rest at once; whether anything else sets it is unknown. */
void Shot06_mode4(u8 *actor) {
    EffectVecL unused;
    EffectVecS *pos;
    EffectVecS *old;

    M2C_FIELD(actor, s32 *, 0x88) = 0x3D48000E;
    M2C_FIELD(actor, s32 *, 0x8C) = 0x2C808080;
    M2C_FIELD(actor, s16 *, 0x7C) = 0;
    M2C_FIELD(actor, s8 *, 0x76) = 0;
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
    pos = (EffectVecS *) (actor + 0x14);
    old = (EffectVecS *) (actor + 0x90);
    old->x = pos->x;
    old->y = pos->y - 0x10;
    old->z = pos->z;
    *(EffectVecL *) (actor + 0x34) = *(EffectVecL *) (actor + 0x1C);
    *(EffectVecS *) (actor + 0x2C) = *(EffectVecS *) (actor + 0x14);
    if (M2C_FIELD(actor, u8 *, 3) & 0x80) {
        M2C_FIELD(actor, u8 *, 0x96) = Shot06_alt_uv_tbl[M2C_FIELD(actor, s8 *, 0xF)].u;
        M2C_FIELD(actor, u8 *, 0x97) = Shot06_alt_uv_tbl[M2C_FIELD(actor, s8 *, 0xF)].v;
    } else {
        M2C_FIELD(actor, u8 *, 0x96) = Shot06_uv_tbl[M2C_FIELD(actor, s8 *, 0xF)].u;
        M2C_FIELD(actor, u8 *, 0x97) = Shot06_uv_tbl[M2C_FIELD(actor, s8 *, 0xF)].v;
    }
    M2C_FIELD(actor, s16 *, 0x98) = 0x20;
    M2C_FIELD(actor, u8 *, 0) |= 2;
}

#include "stage_landing_effect.h"

void Pl_shot_free(void *);
void Effect19_fill(ThrownObject *, void *);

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
void Effect19_fill(ThrownObject *object, void *request) {
    u8 *req = (u8 *)request;

    req[0] = 1;
    req[2] = 0x19;
    req[3] = 0;
    *(DropPos *)(req + 0x38) = *(DropPos *)((u8 *)object + 0x14);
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
    *(s16 *)((u8 *)shot + 0xBE) = rand();
    matrix = (u8 *)shot + 0x8C;
    Shot0D_mode_tbl[shot->routine](shot);
    RotMatrixYXZ(&shot->rot, matrix);
    scale[2] = scale[1] = scale[0] = 0x200;
    ScaleMatrix(matrix, scale);
    if (shot->flags & 2) {
        rollAngle = shot->rot.z;
        Shadow_queue_obj(shot, 0x32 - (rollAngle >> 6), 0x2C0 - (rollAngle >> 4) * 3, 0);
    }
    if ((shot->flags & 1) && (*(u16 *)((u8 *)shot + 0xBC) & 2)) {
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
void Shot0D_init(u8 *shot) {
    s32 scale[4];

    *(Vec80122A9C *)(shot + 0xAC) = *(Vec80122A9C *)(shot + 0x14);
    *(s32 *)(shot + 0x54) = 0;
    *(s32 *)(shot + 0x58) = 0;
    *(s32 *)(shot + 0x44) = 0;
    *(s32 *)(shot + 0x48) = 0;
    *(s32 *)(shot + 0x64) = 0;
    *(s32 *)(shot + 0x70) = 0;
    *(s32 *)(shot + 0x74) = 0;
    *(s16 *)(shot + 0x54) = 0x400;
    *(s16 *)(shot + 0x58) = 0;
    shot[0] |= 6;
    *(s16 *)(shot + 0x56) = (shot[0xC] << 9) & 0xE00;
    Obj_model_set((s32)shot, 0);
    *(s16 *)(shot + 0xBC) = 0;
    *(s32 *)(shot + 0xC0) = 0;
    RotMatrixYXZ(shot + 0x54, shot + 0x8C);
    scale[2] = scale[1] = scale[0] = 0x200;
    ScaleMatrix(shot + 0x8C, scale);
    *(s16 *)(shot + 0x6E) = 0x400;
    *(u8 **)(shot + 0x78) = Shot0D_body_box;
    *(s32 *)(shot + 0x10) = 0;
    shot[8] = 1;
    shot[9] = 1;
    *(u16 *)(shot + 0xA) = 0;
    *(s32 *)(shot + 0xB4) = 0x808080;
}

#include "stage_st03_pose.h"
extern void (*Shot0D_act_tbl[])(u8 *);

/* Runs the action and copies the position for drawing; bit 0 of 0xBC, set by an action that is
   done, sends it back to action 0. */
void Shot0D_play(u8 *actor) {
    Shot0D_act_tbl[actor[9]](actor);
    *(St03Vec *)(actor + 0xAC) = *(St03Vec *)(actor + 0x14);
    if (*(u16 *)(actor + 0xBC) & 1) {
        actor[9] = 0;
        *(u16 *)(actor + 0xA) = 0;
        *(u16 *)(actor + 0xBC) &= 0xFFFE;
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
void Shot0D_act_hover(u8 *shot) {
    u8 *work = shot + 0xBC;
    u8 *player = (u8 *) &Player_work;
    s32 dx;
    s32 dz;
    s32 dy;

    switch (shot[0xA]) {
    case 0:
        *(s16 *) (shot + 0xC0) = 0x3C;
        shot[0] |= 2;
        shot[0xA]++;
    case 1:
        if ((s16) --*(u16 *) (work + 4) < 0) {
            *(s16 *) (shot + 0x46) = 0x10;
            shot[0xA]++;
            *(u16 *) (shot + 0x4E) = *(u16 *) (shot + 0x16);
            *(s16 *) (work + 4) = 0;
            goto hover;
        } else {
            *(u16 *) (shot + 0x16) -= 2;
            *(s32 *) (shot + 0x20) = *(s16 *) (shot + 0x46) << 12;
            break;
        }
    case 2:
        do { } while (0);
    hover:
        if (*(s16 *) (work + 4) == 0x40) {
            *(s16 *) (work + 4) = 0;
        }
        if (*(s16 *) (shot + 0x54) != 0) {
            *(u16 *) (shot + 0x54) = (*(s16 *) (shot + 0x54) - 0x10) & 0xFFF;
        }
        *(u16 *) (shot + 0x56) = (*(u16 *) (shot + 0x56) + 0x20) & 0xFFF;
        if (*(s16 *) (shot + 0x58) != 0x400) {
            *(u16 *) (shot + 0x58) = (*(s16 *) (shot + 0x58) + 0x10) & 0xFFF;
        }
        *(u16 *) (shot + 0x16) = *(u16 *) (shot + 0x4E) + ((*(s16 *) (shot + 0x46) * Sin64_tbl[*(s16 *) (work + 4)]) >> 12);
        *(s32 *) (shot + 0x20) = *(s16 *) (shot + 0x46) << 12;
        *(u16 *) (work + 4) = (*(u16 *) (work + 4) + 1) & 0x3F;
        break;
    }
    dx = *(s16 *) (shot + 0x14) - *(s16 *) (player + 0x14);
    dy = *(s16 *) (shot + 0x16) - *(s16 *) (player + 0x16);
    dz = *(s16 *) (shot + 0x18) - *(s16 *) (player + 0x18);
    if (__builtin_abs(dy) < 0x80 && dx * dx + dz * dz < 0x400) {
        Sound_call(5, 0, 0);
        shot[9] = 4;
        *(s16 *) (shot + 0xA) = 0;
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
void Shot0D_act_toss(u8 *shot) {
    switch (shot[0xA]) {
    case 0:
        shot[0xA] = 1;
        *(s16 *)(shot + 0x46) = -0x32;
        *(s16 *)(shot + 0x4E) = 4;
        shot[0] |= 2;
    case 1:
        *(u16 *)(shot + 0x16) += *(u16 *)(shot + 0x46);
        *(s32 *)(shot + 0x20) = *(s16 *)(shot + 0x16) << 16;
        *(u16 *)(shot + 0x46) += *(u16 *)(shot + 0x4E);
        if (Obj_map_collide(shot) & 0x1000) {
            shot[0xA] = 2;
            *(u16 *)(shot + 0xBC) |= 1;
        }
        break;
    case 2:
        break;
    }
}

/* Action 4, taken by the player: frees the shot and sets story flag 0x611, once. */
void Shot0D_act_taken(void *shot) {
    if (M2C_FIELD(shot, u8 *, 0xA) == 0) {
        Shot_free(shot);
        Sce_flag_on(0x611);
        M2C_FIELD(shot, u8 *, 0xA) = (u8) (M2C_FIELD(shot, u8 *, 0xA) + 1);
    }
}

/* Runs the routine for the variant byte. */
void Shot11_main(u8 *obj) {
    Shot11_variant_tbl[obj[0x3]](obj);
}

extern void (*Shot11_path_mode_tbl[])();
void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, s32 *);

/* Variant 0 of shot kind 0x11 (the one that drives a path): keeps the last place and angles, runs the
 * mode, builds the matrix at 1/8 size, then by bits 0 and 1 of byte 0 adds it to the solid objects and
 * draws a shadow. */
void Shot11_path_main(u8 *shot) {
    s32 scale[3];

    *(ActorVec16 *)(shot + 0x2C) = *(ActorVec16 *)(shot + 0x14);
    *(ActorVec32 *)(shot + 0x34) = *(ActorVec32 *)(shot + 0x1C);
    *(ActorVec16 *)(shot + 0x5C) = *(ActorVec16 *)(shot + 0x54);
    Shot11_path_mode_tbl[shot[8]](shot);
    RotMatrixYXZ(shot + 0x54, shot + 0x8C);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(shot + 0x8C, scale);
    *(ActorVec16 *)(shot + 0xAC) = *(ActorVec16 *)(shot + 0x14);
    if (shot[0] & 1) {
        Obj_solid_add(shot, 1, -1, 0x01000008);
    }
    if (shot[0] & 2) {
        Shadow_queue_obj(shot, 0x104, 0x200, 1);
    }
}

extern u8 Shot11_body_box[];
extern u8 D_80132270[];
void Shot11_path_play(void *);

typedef struct { u8 b[8]; } Bytes8_80110D70;

/* Part of the init below: sets top speed, animation and box pointers, mode 1 and grey tint, marks all
   four places blocked and runs the play routine once. The name says fade, but nothing fades. */
static inline void StartFade_80110D70(u8 *p) {
    *(s16 *)(p + 0x6E) = 0x400;
    *(void **)(p + 0x78) = Shot11_body_box;
    *(void **)(p + 0x10) = D_80132270;
    p[8] = 1;
    p[9] = 0;
    *(s32 *)(p + 0xB4) = 0x808080;
    p[0xEE] = 0xF;
    p[0xEF] = 0;
    p[0xF0] = 0;
    p[0xF1] = 0;
    p[0xF2] = 0;
    Shot11_path_play(p);
}

/* Init of the path driver: zeroes its turn and speed, takes a model, starts at path point 1 with
   top speed 0x140; sets the hit box, life 0x400, mode 1 and all four places blocked, then runs
   the play routine once (the inline helper's "fade" is not what it does). */
void Shot11_path_init(u8 *actor) {
    s32 scale[4];

    *(Bytes8_80110D70 *)(actor + 0xAC) = *(Bytes8_80110D70 *)(actor + 0x14);
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x56) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    *(s16 *)(actor + 0x4C) = 2;
    Obj_model_set((s32)actor, 0);
    actor[0xEC] = 1;
    *(s16 *)(actor + 0xEA) = 0x140;
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(actor + 0x8C, scale);
    StartFade_80110D70(actor);
}

#include "stage_player_hold.h"

extern u16 D_800B5260;
extern void (*Shot11_path_act_tbl[])();
extern u8 Shot11_hint_tbl[];

/* Mode 1 of the path variant, only while byte 0xC is 0: runs the action, then speaks. Message 0x15
 * once when the player's life is under half; a list of three hints, one each time player byte 0x71
 * turns negative; and when the player examines it, message 0x13 with input off, then mode 3. */
void Shot11_path_play(void *arg) {
    u8 *shot = arg;
    u8 *work = shot + 0xCC;
    PlayerHold *player = (PlayerHold *)&Player_work;
    u8 hint;

    if (*(s8 *)(shot + 0xC) != 0) {
        return;
    }
    Shot11_blocked_update(shot);
    Shot11_path_act_tbl[shot[9]](shot);
    if (shot[0xF0] == 0 && D_800B521E < (s16)D_800B5260 / 2 && !(*(s32 *)&Moji_flag & 0x08000000)) {
        MojiTaskExec2(0, 0x15);
        shot[0xF0] = 1;
    }
    if (work[0x25] != 0 && player->flags71 >= 0) {
        work[0x25] = 0;
    }
    if (player->flags71 < 0 && work[0x25] == 0 && !(*(s32 *)&Moji_flag & 0x08000000)) {
        MojiTaskExec2(0, Shot11_hint_tbl[work[0x26]]);
        hint = work[0x26];
        work[0x25] = 1;
        if (hint != 2) {
            work[0x26] = hint + 1;
        }
    }
    if (player->held == shot) {
        player->held = 0;
        if (!(*(s32 *)&Moji_flag & 0x08000000)) {
            player->flagsBD |= 0x40;
            Pl_control_take_try(player);
            MojiTaskExec2(0, 0x13);
            shot[8] = 3;
            shot[9] = 0;
        }
    }
}

/* Gives the shot slot back. */
void func_8012354C(void) {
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
void Shot11_path_act_drive(u8 *shot) {
    s16 speed;
    s32 distance;
    s32 angle;
    s32 turnGap;

    speed = M2C_FIELD(shot, s16 *, 0x44);
    if (speed != M2C_FIELD(shot, s16 *, 0xEA)) {
        M2C_FIELD(shot, s16 *, 0x44) = speed + M2C_FIELD(shot, u16 *, 0x4C);
    }
    ((void (*)(void *, s32, s32, s32)) Obj_move_by_heading)(shot, M2C_FIELD(shot, s16 *, 0x44), 0, 0);
    ((void (*)(void *)) Shot11_block_break_try)(shot);
    M2C_FIELD(shot, s32 *, 0xE0) = M2C_FIELD(shot, s32 *, 0xDC);
    distance = ((s32 (*)(void *, void *)) Vec_distance)((void *) (shot + 0x14), ((u8 *) Shot11_path_tbl + M2C_FIELD(shot, u8 *, 0xEC) * 8));
    M2C_FIELD(shot, s32 *, 0xDC) = distance;
    if (M2C_FIELD(shot, s32 *, 0xE0) < distance) {
        if (++M2C_FIELD(shot, u8 *, 0xEC) == 0xD) {
            M2C_FIELD(shot, u8 *, 9) = 3;
            M2C_FIELD(shot, u16 *, 0x4C) = 0x200;
            ((void (*)(s32, void *)) Sound_call2)(0x180, (s16 *) (shot + 0x14));
        } else {
            M2C_FIELD(shot, u8 *, 9) = 2;
            angle = ((s32 (*)(void *, void *)) Vec_heading)((s16 *) (shot + 0x14), ((u8 *) Shot11_path_tbl + M2C_FIELD(shot, u8 *, 0xEC) * 8)) & 0xFFF;
            M2C_FIELD(shot, s16 *, 0xE4) = angle;
            turnGap = __builtin_abs(M2C_FIELD(shot, s16 *, 0x56) - angle) & 0xFFF;
            M2C_FIELD(shot, s16 *, 0xE6) = turnGap;
            if (turnGap >= 0x800) {
                M2C_FIELD(shot, s16 *, 0xE6) = 0x1000 - turnGap;
            }
            M2C_FIELD(shot, s16 *, 0xE8) = M2C_FIELD(shot, s16 *, 0xE6) / 2;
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
extern PathPoint_80123A20 D_801321E8[];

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
                    Vec_distance((void *)&D_801321E8[script->pathIndex], (void *)&D_801321E8[script->pathIndex + 2]);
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
extern u8 D_801321F8[][8];

/* Path action: reverses, swinging its heading to 0x800, until it is close to the point after the
   one it is heading for; then stops, waits 60 frames in action 3 and may drive at speed 0x400. */
void Shot11_path_act_reverse(u8 *work) {
    u8 *st = work + 0xCC;
    u8 *pos;

    if (M2C_FIELD(work, s16 *, 0x44) != 0x140) {
        M2C_FIELD(work, s16 *, 0x44) += M2C_FIELD(work, u16 *, 0x4C);
    }
    if (M2C_FIELD(work, s16 *, 0x56) != 0x800) {
        M2C_FIELD(work, s16 *, 0x56) -= 0xA;
        if (M2C_FIELD(work, s16 *, 0x56) < 0x800) {
            M2C_FIELD(work, s16 *, 0x56) = 0x800;
        }
    }
    pos = work + 0x14;
    Vec_move_by_heading(pos, work + 0x1C, M2C_FIELD(work, s16 *, 0x56) + 0x800, M2C_FIELD(work, s16 *, 0x44), 0, 0);
    Shot11_block_break_try((void *)work);
    M2C_FIELD(st, s32 *, 0x10) = Vec_distance((void *)pos, (void *)D_801321F8[st[0x20]]);
    if (M2C_FIELD(st, s32 *, 0x10) < 0x25D) {
        M2C_FIELD(st, s32 *, 0x14) = M2C_FIELD(st, s32 *, 0x10) = Vec_distance((void *)pos, (void *)D_801321F8[st[0x20] - 1]);
        work[9] = 3;
        st[0x21] = 0x3C;
        M2C_FIELD(st, s16 *, 0x1E) = 0x400;
        M2C_FIELD(work, s16 *, 0x44) = 0;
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
void Shot11_blocked_update(void *shot) {
    if (M2C_FIELD(M2C_FIELD(shot, void **, 0xCC), u8 *, 2) != 0x33) {
        M2C_FIELD(shot, u8 *, 0xEE) = (u8) (M2C_FIELD(shot, u8 *, 0xEE) & 0xFE);
    }
    if (M2C_FIELD(M2C_FIELD(shot, void **, 0xD0), u8 *, 2) != 0x33) {
        M2C_FIELD(shot, u8 *, 0xEE) = (u8) (M2C_FIELD(shot, u8 *, 0xEE) & 0xFD);
    }
    if (M2C_FIELD(M2C_FIELD(shot, void **, 0xD4), u8 *, 2) != 0x33) {
        M2C_FIELD(shot, u8 *, 0xEE) = (u8) (M2C_FIELD(shot, u8 *, 0xEE) & 0xFB);
    }
    if (M2C_FIELD(M2C_FIELD(shot, void **, 0xD8), u8 *, 2) != 0x33) {
        M2C_FIELD(shot, u8 *, 0xEE) = (u8) (M2C_FIELD(shot, u8 *, 0xEE) & 0xF7);
    }
}

extern void (*Shot11_examine_mode_tbl[])();

/* Variant 1 of shot kind 0x11 (stands to be examined): like the path variant's entry with its own mode
 * table, and another value when it is added to the solid objects. */
void Shot11_examine_main(u8 *shot) {
    s32 scale[3];

    *(ActorVec16 *)(shot + 0x2C) = *(ActorVec16 *)(shot + 0x14);
    *(ActorVec32 *)(shot + 0x34) = *(ActorVec32 *)(shot + 0x1C);
    *(ActorVec16 *)(shot + 0x5C) = *(ActorVec16 *)(shot + 0x54);
    Shot11_examine_mode_tbl[shot[8]](shot);
    RotMatrixYXZ(shot + 0x54, shot + 0x8C);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(shot + 0x8C, scale);
    *(ActorVec16 *)(shot + 0xAC) = *(ActorVec16 *)(shot + 0x14);
    if (shot[0] & 1) {
        Obj_solid_add(shot, 1, -1, 0x20000008);
    }
    if (shot[0] & 2) {
        Shadow_queue_obj(shot, 0x104, 0x200, 1);
    }
}

typedef struct { u8 b[8]; } Bytes8_80111CAC;

/* Init of the standing variant: zeroes motion, takes a model and hit box; mode 3 (examine for a
   message) when byte 0xD is set, else mode 1. */
void Shot11_examine_init(u8 *actor) {
    *(Bytes8_80111CAC *)(actor + 0xAC) = *(Bytes8_80111CAC *)(actor + 0x14);
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    actor[0] |= 6;
    Obj_model_set((s32)actor, 0);
    *(void **)(actor + 0x78) = Shot11_body_box;
    *(void **)(actor + 0x10) = D_80132270;
    if (*(s8 *)(actor + 0xD) != 0) {
        actor[8] = 3;
    } else {
        actor[8] = 1;
    }
    actor[0xA] = 0;
    *(s32 *)(actor + 0xB4) = 0x808080;
}

extern u16 Game_stage_no;
extern u8 D_800C1B91;

/* Mode 1 of the examined variant. When the player examines it while heading the same way as it does (within
 * 0x180, so from behind), sets the byte at D_800C1B91. In stage 0x1B it first shows message 0xD2 and sets the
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
                    D_800C1B91 = 1;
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
                D_800C1B91 = 1;
            }
        }
    }
}

/* Mode 3 of the examined variant: when the player examines it, shows the message numbered by byte 0xC,
 * then waits for the talk to end before it can be asked again. */
void Shot11_examine_talk(u8 *shot) {
    u8 *player = (u8 *) &Player_work;

    switch (shot[0xA]) {
    case 0:
        shot[0xA]++;
        M2C_FIELD(shot, s32 *, 0x44) = 0;
        M2C_FIELD(shot, s32 *, 0x48) = 0;
    case 1:
        if (M2C_FIELD(player, u8 **, 0x184) == shot) {
            Talk_start(shot + 0x14, 0, 0, M2C_FIELD(shot, s8 *, 0xC));
            shot[0xA]++;
        }
        break;
    case 2:
        if (Talk_work[0] == 0) {
            shot[0xA] = 1;
        }
        break;
    }
}

/* Gives the shot slot back. */
void func_80124474(void) {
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
void Shot1A_init(u8 *shot) {
    u8 *work = shot + 0xCC;
    s32 floorY;

    shot[0] |= 6;
    Obj_model_set((s32) shot, 0);
    *(u8 **) (shot + 0x78) = Shot1A_body_box;
    shot[0x74] = 1;
    shot[0xC] = 0;
    *(s16 *) (shot + 0x44) = 0;
    *(s16 *) (shot + 0x56) = rand() & 0xFFF;
    *(s32 *) (shot + 0xB4) = 0x808080;
    *(s32 *) (shot + 0xE4) = 0x02000000;
    ((void (*)(void *, s32, s32)) Sight_probe_init)(work, 1, -0x60);
    *(s32 *) (shot + 0xEC) = 0;
    *(s32 *) (shot + 0xE8) = 0;
    *(s16 *) (shot + 0xDC) = rand() & 0xFFF;
    floorY = Obj_ground_height_get(shot);
    *(s16 *) (shot + 0xDE) = floorY;
    if ((s16) floorY - 0x82 < *(s16 *) (shot + 0x16)) {
        *(s16 *) (shot + 0x16) = floorY - 0x82;
        *(s16 *) (shot + 0xE0) = 0x82;
    } else {
        *(s16 *) (shot + 0xE0) = *(s16 *) (shot + 0x16) - floorY;
    }
    *(s16 *) (work + 0x16) = -0x82;
    shot[8]++;
}

/* Waiting: bobs on a sine wave and turns on the spot while it slows to a stop, following the floor
   height in steps of 10. Goes to action 1 when it sees the player. */
void Shot1A_act_wait(u8 *work) {
    u8 *fly = work + 0xCC;
    s16 floor;
    s16 diff;

    if (Shot1A_sight_check((s32)work) != 0) {
        work[9] = 1;
        M2C_FIELD(work, s16 *, 0x46) = 0;
        M2C_FIELD(work, u16 *, 0x66) = M2C_FIELD(work, u16 *, 0x56);
    }
    M2C_FIELD(work, s16 *, 0xDC) += 0x22;
    M2C_FIELD(work, s32 *, 0x20) = ((M2C_FIELD(work, s16 *, 0xDE) + M2C_FIELD(work, s16 *, 0xE0)) << 16) + rsin(M2C_FIELD(work, s16 *, 0xDC)) * 0x190;
    M2C_FIELD(work, u16 *, 0x56) = (M2C_FIELD(work, u16 *, 0x56) + 0x14) & 0xFFF;
    M2C_FIELD(work, s16 *, 0x44) -= 5;
    if (M2C_FIELD(work, s16 *, 0x44) < 0) {
        M2C_FIELD(work, s16 *, 0x44) = 0;
    }
    Vec_move_by_heading(work + 0x14, work + 0x1C, M2C_FIELD(work, s16 *, 0x66), M2C_FIELD(work, s16 *, 0x44), 0, 0);
    if (Obj_map_collide((void *)work) == 0) {
        floor = Obj_ground_height_get(work);
        diff = floor - M2C_FIELD(work, u16 *, 0xDE);
        if (diff >= 0 ? diff > 10 : -diff > 10) {
            if (diff >= 0) {
                M2C_FIELD(fly, u16 *, 0x12) += 10;
            } else {
                M2C_FIELD(fly, u16 *, 0x12) -= 10;
            }
        } else {
            M2C_FIELD(fly, u16 *, 0x12) = floor;
        }
        M2C_FIELD(work, s32 *, 0x20) = ((M2C_FIELD(fly, s16 *, 0x12) + M2C_FIELD(fly, s16 *, 0x14)) << 16) + rsin(M2C_FIELD(fly, s16 *, 0x10)) * 0x190;
        Vec_fixed_to_short(work + 0x1C, work + 0x14);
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
void Shot1A_act_die(u8 *actor) {
    u8 *blast;

    if (*(s8 *)(actor + 0xC) == 1) {
        *(s16 *)(actor + 0x56) += 0x190;
        *(s16 *)(actor + 0x54) += 0x190;
        Vec_move_by_heading(actor + 0x14, actor + 0x1C, *(s16 *)(actor + 0x66), 0x200, 0, 0);
    }
    if ((*(s32 *)(actor + 0xE4) += 0x330000) > 0x2FFFFFF) {
        blast = (u8 *)Effect_alloc();
        if (blast != 0) {
            blast[0] = 5;
            blast[2] = 0x80;
            blast[3] = 0x42;
            *(VecSt03 *)(blast + 0x38) = *(VecSt03 *)(actor + 0x14);
        }
        actor[8] = 2;
        Obj_drops_spawn(actor, actor + 0x14);
    }
    Obj_map_collide((void *)actor);
}

s16 Vec_heading_coords(M2C_UNK, M2C_UNK, s16, s16);
extern s32 (*Shot1A_act_tbl[])();

/* Mode 1: reads the hits received and goes to action 2 (with a knock-back heading for hit bit
   0x20000000), runs the action, then adds its hit sphere and clears the received word. */
void Shot1A_play(void *shot) {
    s32 hits;
    s32 hits2;
    void *work;

    hits = M2C_FIELD(shot, s32 *, 0xE8);
    work = shot + 0xCC;
    if (hits != 0) {
        if (hits & 0x20000000) {
            M2C_FIELD(shot, s8 *, 0xC) = 1;
            M2C_FIELD(shot, u8 *, 9) = 2U;
            M2C_FIELD(shot, s16 *, 0x66) = Vec_heading_coords(0, 0, M2C_FIELD(shot, s16 *, 0xF0), M2C_FIELD(shot, s16 *, 0xF4));
        }
        if (M2C_FIELD(shot, s32 *, 0xE8) & 0x02000000) {
            M2C_FIELD(shot, u8 *, 9) = 2U;
        }
        hits2 = M2C_FIELD(shot, s32 *, 0xE8);
        if ((hits2 & 0x08000000) && (hits2 & 0xFFFFFF)) {
            M2C_FIELD(shot, u8 *, 9) = 2U;
        }
    }
    Shot1A_act_tbl[M2C_FIELD(shot, u8 *, 9)](shot);
    Hit_sphere_add(shot + 0x14, 0x20, 0, 0x8000, (s32) M2C_FIELD(shot, u8 *, 1), work + 0x1C, 0x04080000, 0x800000, 0);
    M2C_FIELD(work, s32 *, 0x1C) = 0;
}

/* Gives the shot slot back. */
void Shot1A_free(void) {
    ((void (*)())Shot_free)();
}

M2C_UNK MulMatrix();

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
void Shot1F_matrix_set(u8 *shot, s16 size) {
    s32 scale[3];

    RotMatrixYXZ(shot + 0x54, shot + 0x8C);
    scale[0] = size;
    scale[1] = size;
    scale[2] = size;
    ScaleMatrix(shot + 0x8C, scale);
}

/* Mode 0 of shot kind 0x1F when byte 0xC is 0: a cone of the street race. Drops it onto the floor, clears
 * speeds and angles, sets the matrix at 1/8 size and the model of its variant. */
void Shot1F_cone_init(u8 *shot) {
    UpdateActor *shotView = (UpdateActor *)shot;

    shot[0] |= 6;
    shotView->fixed.x = shotView->prevFixed.x = shotView->pos.x << 16;
    shotView->fixed.z = shotView->prevFixed.z = shotView->pos.z << 16;
    shotView->pos.y = Obj_ground_height_get(shot);
    shotView->fixed.y = shotView->prevFixed.y = shotView->pos.y << 16;
    shotView->prevPos = shotView->pos;
    *(ActorVector *)(shot + 0xAC) = shotView->pos;
    *(s16 *)(shot + 0x54) = 0;
    *(s32 *)(shot + 0x58) = 0;
    *(s32 *)(shot + 0x44) = 0;
    *(s32 *)(shot + 0x48) = 0;
    *(s32 *)(shot + 0x64) = 0;
    *(s32 *)(shot + 0x70) = 0;
    *(s32 *)(shot + 0x74) = 0;
    shotView->prevRot = shotView->rot;
    *(s32 *)(shot + 0xBC) = 0;
    Shot1F_matrix_set(shot, 0x200);
    Obj_model_set((s32)shot, (s32)(shot + 3));
    *(s32 *)(shot + 0xB4) = 0x808080;
    shot[8]++;
}

#include "stage_vec_124f9c.h"

/* Mode 1 of a race cone. Variants below 4 mark the gates: they are solid and coloured by the race object's
 * (byte 0xE) next-gate count at 0xC against their own gate number at 0xF: dim for a later gate, pulsing for the
 * next, plain once passed. Variants 4 up are bonus cones: a hit (0x22000000) sounds 0x168, stops the race clock
 * for 30 frames (the race object's byte 0xD) and goes to mode 2. */
void Shot1F_cone_play(u8 *shot) {
    u8 *owner = Obj_work_get(*(s8 *)(shot + 0xE));
    Vec124F9C pos;
    u8 shade;
    u16 frame;

    if (shot[3] < 4) {
        if (*(s8 *)(owner + 0xC) < *(s8 *)(shot + 0xF)) {
            *(u32 *)(shot + 0xB4) = 0x404040;
        } else if (*(s8 *)(owner + 0xC) == *(s8 *)(shot + 0xF)) {
            frame = *(u16 *)0x1F800002;
            if (frame & 0x10) {
                shade = ((frame & 0xF) << 3) | 0x80;
            } else {
                shade = -0x10 - ((frame & 0xF) << 3);
            }
            *(u32 *)(shot + 0xB4) = shade | (shade << 8) | (shade << 16);
        } else {
            *(u32 *)(shot + 0xB4) = 0x808080;
        }
        Obj_solid_add((UpdateActor *)shot, 1, -1, 0);
    } else if (*(u32 *)(shot + 0xBC) & 0x22000000) {
        Sound_call2(0x168, &cameraX80118090);
        owner[0xD] = 0x1E;
        shot[9] = 0;
        shot[8]++;
    } else {
        pos = *(Vec124F9C *)(shot + 0x14);
        pos.y -= 0x32;
        Hit_sphere_add(&pos, 0x32, 0, 0x8000, shot[1], (s32 *)(shot + 0xBC), 0x8800000, 0, 0x80);
        *(s32 *)(shot + 0xBC) = 0;
    }
}

extern s16 D_800B51F4;

/* Mode 2, action 0: throws the cone up and along the player's heading, twice as fast level when the
 * hit had bit 0x20000000 or the player's forward speed is over 0x258, then goes to action 1. */
void Shot1F_cone_act_throw(u8 *shot) {
    *(s16 *)(shot + 0x48) = (rcos(Player_heading) * -0x600) >> 12;
    *(s16 *)(shot + 0x44) = (rsin(Player_heading) * -0x600) >> 12;
    *(s16 *)(shot + 0x46) = -0x640;
    *(s16 *)(shot + 0x4E) = 0x80;
    if ((*(s32 *)(shot + 0xBC) & 0x20000000) || D_800B51F4 > 0x258) {
        *(u16 *)(shot + 0x44) *= 2;
        *(u16 *)(shot + 0x48) *= 2;
    }
    shot[9]++;
}

#include "stage_w6_move.h"

/* Mode 2, action 1: tumbles and falls under gravity until the map test reports a hit, then stops and
 * goes to mode 3. */
void Shot1F_cone_act_fall(u8 *shot) {
    *(W6SVec *)(shot + 0x2C) = *(W6SVec *)(shot + 0x14);
    *(W6LVec *)(shot + 0x34) = *(W6LVec *)(shot + 0x1C);
    *(W6SVec *)(shot + 0x5C) = *(W6SVec *)(shot + 0x54);
    *(u16 *)(shot + 0x54) += 0x200;
    *(u16 *)(shot + 0x56) += 0x100;
    Shot1F_matrix_set(shot, 0x200);
    *(u16 *)(shot + 0x46) += *(u16 *)(shot + 0x4E);
    *(s32 *)(shot + 0x1C) += *(s16 *)(shot + 0x44) << 12;
    *(s32 *)(shot + 0x24) += *(s16 *)(shot + 0x48) << 12;
    *(s32 *)(shot + 0x20) += *(s16 *)(shot + 0x46) << 12;
    Vec_fixed_to_short(shot + 0x1C, shot + 0x14);
    *(W6SVec *)(shot + 0xAC) = *(W6SVec *)(shot + 0x14);
    if (Obj_map_collide(shot)) {
        *(s16 *)(shot + 0x44) = 0;
        *(s16 *)(shot + 0x46) = 0;
        *(s16 *)(shot + 0x48) = 0;
        *(s16 *)(shot + 0x4C) = 0;
        *(s16 *)(shot + 0x4E) = 0;
        *(s16 *)(shot + 0x50) = 0;
        shot[8]++;
    }
}

/* Runs the routine for the action byte. */
void Shot1F_cone_fly(u8 *obj) {
    Shot1F_cone_act_tbl[obj[0x9]](obj);
}

/* Gives the shot slot back. */
void Shot1F_cone_free(void) {
    ((void (*)())Shot_free)();
}

/* Entry: runs the mode routine. */
void Shot1F_cone_main(u8 *obj) {
    Shot1F_cone_mode_tbl[obj[0x8]](obj);
}

/* Moves the object on to the next mode. */
void func_801253EC(void *obj) {
    M2C_FIELD(obj, u8 *, 8) = (u8) (M2C_FIELD(obj, u8 *, 8) + 1);
}

/* Mode 1 of shot kind 0x1F when byte 0xC is 1: hides the player (clears 0x2 of the player's byte 0), stands at
 * the player's place and takes a model from shot kind 4's list by its variant, at 1/16 size. */
void Shot1F_follow_init(UpdateActor *shot)
{
    u8 *bytes = (u8 *)shot;

    *(u8 *)&Player_work &= 0xFD;
    shot->pos = *(ActorVector *)&Player_pos;
    shot->flags |= 6;
    *(ActorVector *)(bytes + 0xAC) = shot->pos;
    shot->rot.x = 0;
    *(s32 *)(bytes + 0x58) = 0;
    *(s32 *)(bytes + 0x44) = 0;
    *(s32 *)(bytes + 0x48) = 0;
    *(s32 *)(bytes + 0x64) = 0;
    *(s32 *)(bytes + 0x70) = 0;
    *(s32 *)(bytes + 0x74) = 0;
    *(s32 *)(bytes + 0xBC) = 0;
    shot->fixed.x = shot->prevFixed.x = shot->pos.x << 16;
    shot->fixed.y = shot->prevFixed.y = shot->pos.y << 16;
    shot->fixed.z = shot->prevFixed.z = shot->pos.z << 16;
    Shot1F_matrix_set(bytes, 0x100);
    shot->kind = 4;
    Obj_model_set((s32)shot, (s32)(bytes + 3));
    shot->kind = 0x1F;
    *(s32 *)(bytes + 0xB4) = 0x808080;
    shot->routine++;
}

#include "stage_vec_8012551c.h"
extern Vec8012551C D_800B5204;

/* Mode 2 when byte 0xC is 1: keeps the shot at the player's place and angles and draws a shadow under
 * it. */
void Shot1F_follow_play(u8 *shot) {
    *(Vec8012551C *)(shot + 0x54) = D_800B5204;
    *(Vec8012551C *)(shot + 0x14) = *(Vec8012551C *)&Player_pos;
    Shot1F_matrix_set(shot, 0x100);
    *(s32 *)(shot + 0x1C) = *(s32 *)(shot + 0x34) = *(s16 *)(shot + 0x14) << 16;
    *(s32 *)(shot + 0x20) = *(s32 *)(shot + 0x38) = *(s16 *)(shot + 0x16) << 16;
    *(s32 *)(shot + 0x24) = *(s32 *)(shot + 0x3C) = *(s16 *)(shot + 0x18) << 16;
    *(Vec8012551C *)(shot + 0xAC) = *(Vec8012551C *)(shot + 0x14);
    Shadow_queue_obj((UpdateActor *)shot, 0x30, 0x200, 0);
}

/* Entry: runs the mode routine. */
void Shot1F_follow_main(u8 *obj) {
    Shot1F_follow_mode_tbl[obj[0x8]](obj);
}

extern s32 (*Shot1F_type_tbl[])();

/* Runs the routine picked by byte 0xC from a table. */
void Shot1F_main(void *shot) {
    Shot1F_type_tbl[M2C_FIELD(shot, s8 *, 0xC)]();
}

extern void (*Shot22_mode_tbl[])(UpdateActor *);

/* Entry of shot kind 0x22: keeps the last place and angles, runs the mode (byte 8) and clears the hit
 * word. */
void Shot22_main(UpdateActor *shot) {
    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    shot->prevRot = shot->rot;
    Shot22_mode_tbl[shot->routine](shot);
    *(s32 *)((u8 *)shot + 0xBC) = 0;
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
    *(s16 *)((u8 *)shot + 0x4C) = 0x10;
    shot->turnRate = 0x40;
    ((s16 *)shot)[0x44 / 2] = ((s16 *)shot)[0x46 / 2] = ((s16 *)shot)[0x48 / 2] = 0;
    ((s16 *)shot)[0x4E / 2] = ((s16 *)shot)[0x50 / 2] = 0;
    shot->rot.x = 0;
    shot->rot.z = 0;
    *(s32 *)((u8 *)shot + 0xCC) = 0;
    *(s32 *)((u8 *)shot + 0x78) = 0;
    shot->pos.y = Map_ground_height_get(&shot->pos);
    *(ActorVector *)((u8 *)shot + 0xAC) = shot->pos;
    matrix = (u8 *)shot + 0x8C;
    RotMatrix(&shot->rot, matrix);
    scale[2] = scale[1] = scale[0] = 0x200;
    ScaleMatrix(matrix, scale);
    *(s32 *)((u8 *)shot + 0xB4) = 0x808080;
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
    extern void Shot22_break_run(u8 *work);
    extern void Shot22_scene_run(void *arg0);
    extern void Shot22_effect_try(void *arg, M2C_UNK mode);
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

M2C_UNK Obj_riders_release();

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
void Shot22_mode4(u8 *shot) {
    Vec16_80125C8C spherePos;
    s16 heading;

    Obj_solid_add((UpdateActor *)shot, 1, -1, 0);
    heading = *(u16 *)(shot + 0x56);
    spherePos = *(Vec16_80125C8C *)(shot + 0x14);
    spherePos.y -= 0x50;
    spherePos.x += (rsin(heading) * 0) >> 12;
    spherePos.z += (rcos(heading) * 0) >> 12;
    Hit_sphere_add(&spherePos, 0x80, 0, 0x8000, shot[1], (s32 *)(shot + 0xBC), 0x08880000, 0, 0x80);
    *(s32 *)(shot + 0xBC) = 0;
}

/* Action 0: goes straight to action 1. */
void Shot22_act_start(void *shot) {
    M2C_FIELD(shot, s8 *, 9) = 1;
}

#include "stage_aim_125d68.h"
extern AimEntry125D68 Shot22_leg_tbl[];
extern u8 Shot22_point_tbl[];
extern u8 D_801322CD[];
s16 Shot22_target_reached_check(u8 *actor);

/* Action 1: speeds up to 0x300 and turns toward the target point of its path leg (byte 0xA); within
 * 0x200 of it goes to action 2. */
void Shot22_act_go(u8 *shot) {
    s16 target[4];
    AimEntry125D68 *leg;

    *(s16 *)(shot + 0x44) += *(s16 *)(shot + 0x4C);
    if (*(s16 *)(shot + 0x44) > 0x300) {
        *(s16 *)(shot + 0x44) = 0x300;
    }
    leg = &Shot22_leg_tbl[shot[0xA]];
    target[0] = Shot22_point_tbl[leg->id * 2] << 8;
    target[2] = D_801322CD[leg->id * 2] << 8;
    target[1] = *(u16 *)(shot + 0x16);
    *(s16 *)(shot + 0x56) =
        (*(s16 *)(shot + 0x56) +
         Vec_turn_step(shot + 0x14, target, *(s16 *)(shot + 0x56), *(s16 *)(shot + 0x64))) & 0xFFF;
    if (Shot22_target_reached_check(shot)) {
        shot[9] = 2;
    }
}

/* Action 2: turns toward the second point of the path leg; once facing it, takes the next of 14 legs
 * and returns to action 1. */
void Shot22_act_turn(u8 *shot) {
    s16 target[4];
    AimEntry125D68 *leg = &Shot22_leg_tbl[shot[0xA]];
    s32 turn;

    target[0] = Shot22_point_tbl[leg->pad[2] * 2] << 8;
    target[2] = D_801322CD[leg->pad[2] * 2] << 8;
    target[1] = *(u16 *)(shot + 0x16);
    turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(shot + 0x14, target, *(s16 *)(shot + 0x56), *(s16 *)(shot + 0x64));
    *(u16 *)(shot + 0x56) = (*(u16 *)(shot + 0x56) + turn) & 0xFFF;
    if (turn == 0) {
        if (++shot[0xA] >= 0xE) {
            shot[0xA] = 0;
        }
        shot[9] = 1;
    }
}

/* Returns 1 when the shot is within 0x200 on both x and z of the target point of its path leg. */
s16 Shot22_target_reached_check(u8 *shot) {
    s32 spot = Shot22_leg_tbl[shot[0xA]].id;
    s32 z = (s16)(D_801322CD[spot * 2] << 8);
    s32 x = (s16)(Shot22_point_tbl[spot * 2] << 8);
    s32 ax = *(s16 *)(shot + 0x14);
    s32 az = *(s16 *)(shot + 0x18);

    if (__builtin_abs(x - ax) < 0x200 && __builtin_abs(z - az) < 0x200) {
        return 1;
    }
    return 0;
}

/* Routine 1 of byte 0x43B, the rush, taken after much damage: runs the rush step by byte
   0xB. */
void Shot22_break_run(u8 *work) {
    Shot22_break_tbl[work[0xb]](work);
}

extern s32 (*Shot22_scene_tbl[])();

/* Runs the routine picked by byte 0xC from a table. */
void Shot22_scene_run(void *shot) {
    Shot22_scene_tbl[M2C_FIELD(shot, s8 *, 0xC)]();
}

/* Does nothing. */
void func_80126034(EVE_WORK *work) {
}

void Shot22_effect_try(void *arg, M2C_UNK mode);

/* Break step 1: slows by 0x20 a frame to a stop, sounding 0x18B as the speed drops under 0x100, and
 * leaves effects. */
void Shot22_break_slow(void *shot) {
    s16 speed;

    speed = M2C_FIELD(shot, s16 *, 0x44);
    if (speed < 0x20) {
        M2C_FIELD(shot, s16 *, 0x44) = 0;
        M2C_FIELD(shot, s16 *, 0x4C) = 0;
        M2C_FIELD(shot, u8 *, 0xB) = (u8) (M2C_FIELD(shot, u8 *, 0xB) + 1);
    } else {
        M2C_FIELD(shot, s16 *, 0x44) = (s16) (speed - 0x20);
    }
    if (M2C_FIELD(shot, s16 *, 0x44) < 0x100) {
        if (speed >= 0x101) {
            Sound_call2(0x18B, shot + 0x14);
        }
    }
    Shot22_effect_try(shot, 1);
}

void Shot22_effect_try(void *arg, M2C_UNK mode);

/* Break step 2: waits for a hit that carries no damage, as the hit sphere of the partner (0xB8) gives when it
 * runs into this one. Then stops the partner and sends it to mode 4, starts off again at speed 0x300 and
 * sounds 0x18A. */
void Shot22_break_touch_wait(void *shot) {
    void *partner;

    if ((M2C_FIELD(shot, s32 *, 0xBC) & 0x08FFFFFF) == 0x08000000) {
        partner = M2C_FIELD(shot, void **, 0xB8);
        M2C_FIELD(partner, s16 *, 0x4C) = 0;
        M2C_FIELD(partner, s16 *, 0x44) = 0;
        M2C_FIELD(M2C_FIELD(shot, void **, 0xB8), s8 *, 8) = 4;
        M2C_FIELD(shot, s16 *, 0x44) = 0x300;
        M2C_FIELD(shot, s16 *, 0x50) = 0;
        M2C_FIELD(shot, s16 *, 0x4E) = 0;
        M2C_FIELD(shot, s16 *, 0x4C) = 0;
        M2C_FIELD(shot, u8 *, 0xB) = (u8) (M2C_FIELD(shot, u8 *, 0xB) + 1);
        Sound_call2(0x18A, shot + 0x14);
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
    u8 *model;
    u8 *effect;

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
        *(ActorVector *)(model + 0x38) = shot->pos;
        model[0xF] = *(u8 *)&shot->rot.y >> 6;

        piece = (UpdateActor *)Sce_actor_spawn_unslotted(Shot22_burst_entry_tbl + 0x28);
        piece->pos = (*(UpdateActor **)((u8 *)shot + 0xB8))->pos;
        piece->fixed = (*(UpdateActor **)((u8 *)shot + 0xB8))->fixed;
        piece->rot = (*(UpdateActor **)((u8 *)shot + 0xB8))->rot;
        Obj_move_by_heading(piece, 0, 0, -0xC80);

        effect = Effect_alloc();
        if (effect != NULL) {
            effect[0] = 5;
            effect[2] = 0x80;
            effect[3] = 0x41;
            *(ActorVector *)(effect + 0x38) = shot->pos;
            *(u16 *)(effect + 0x3A) = *(u16 *)&shot->pos.y - 0x64;
            *(u8 **)((u8 *)shot + 0xB8) = effect;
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

M2C_UNK Camera_reset();
extern s8 Camera_mode;

/* Break step 4: once the effect at 0xB8 is gone, gives the camera back (mode 1 and reset). */
void Shot22_break_camera_end(void *shot) {
    if (*M2C_FIELD(shot, s8 **, 0xB8) == 0) {
        Camera_mode = 1;
        Camera_reset();
        M2C_FIELD(shot, u8 *, 0xB) = (u8) (M2C_FIELD(shot, u8 *, 0xB) + 1);
    }
}

/* Break step 5: once the camera has arrived, releases the player, makes the player visible (0x2 of
 * byte 0) and sends the shot to mode 3. */
void Shot22_break_end(u8 *shot) {
    u8 *player = (u8 *)&Player_work;

    if (!Camera_in_move()) {
        Pl_control_return(player);
        player[0] |= 2;
        shot[8] = 3;
        shot[9] = 0;
        shot[0xA] = 0;
        shot[0xB] = 0;
    }
}

extern s32 D_800B51BC;

/* Break scene step 0: as soon as the player can be interrupted, puts the player in the scripted mode. */
void Shot22_scene_player_take(void *shot) {
    if (Pl_control_take_try(&Player_work) != 0) {
        Player_mode = 3;
        Player_action = 0;
        D_800B51BC = 0;
        M2C_FIELD(shot, u8 *, 0xC) = (u8) (M2C_FIELD(shot, u8 *, 0xC) + 1);
    }
}
/* Warning: struct PL_WORK2 is not defined (only forward-declared) */

extern u16 Pad_script_held;
extern u16 D_800C0F9A;
s32 Obj_bearing_flags();

/* Break scene step 1: drives the player with scripted pad input. Picks a turn key by the side the shot
 * is on, gives it with jump for two frames, and ends 11 frames later (counted in player byte 0xD). */
void Shot22_scene_player_jump(u8 *shot) {
    s16 range[4];
    s16 bearing[8];
    u8 *player = (u8 *)&Player_work;

    Pad_script_held = D_800C0F9A = 0;
    switch (*(s8 *)&D_800B51BC) {
    case 0:
        player[9]++;
        player[0xC]++;
        break;
    case 1:
        player[0xBD] |= 0x20;
        player[0xC]++;
        break;
    case 2:
        range[0] = 2;
        range[1] = 9;
        range[2] = 2;
        if (Obj_bearing_flags(shot, player, range, bearing) & 1) {
            player[0xC] = 0xA;
            Pad_script_held = D_800C0F9A = *(u16 *)(player + 0x128) | *(u16 *)(player + 0x138);
        } else {
            player[0xC] = 0x14;
            Pad_script_held = D_800C0F9A = *(u16 *)(player + 0x12A) | *(u16 *)(player + 0x138);
        }
        break;
    case 10:
        Pad_script_held = D_800C0F9A = *(u16 *)(player + 0x128) | *(u16 *)(player + 0x138);
        player[0xC]++;
    case 11:
        player[0xD]++;
        break;
    case 20:
        Pad_script_held = D_800C0F9A = *(u16 *)(player + 0x12A) | *(u16 *)(player + 0x138);
        player[0xC]++;
    case 21:
        player[0xD]++;
        break;
    }
    if (*(s8 *)(player + 0xD) > 0xA) {
        *(s32 *)(player + 0xC) = 0;
        shot[0xC]++;
    }
}

extern s32 D_800BC740;
extern s32 D_800BC744;
extern s32 D_800BC748;
extern s32 D_800BC770;
extern s32 D_800BC774;
extern s32 D_800BC778;

/* Break scene step 2: once the break steps reach 4, takes the camera over, looking 0x12C above the
 * shot from 0x600 off its heading. */
void Shot22_scene_camera_start(u8 *shot) {
    if (shot[0xB] >= 4) {
        Sce_camera_start(0, 0, 0);
        D_800BC740 = *(s16 *)(shot + 0x14) << 16;
        D_800BC744 = (*(s16 *)(shot + 0x16) - 0x12C) << 16;
        D_800BC748 = *(s16 *)(shot + 0x18) << 16;
        D_800BC770 = (*(s16 *)(shot + 0x56) + 0x600) << 16;
        D_800BC774 = 0x1000000;
        D_800BC778 = 0x3000000;
        shot[0xC]++;
    }
}

/* When the wait at byte 0xD runs out, makes one effect: mode 0 a puff 100 toward the player on x and z
 * (again after 2 frames), else effect 0x0B above the shot (again after 8). */
void Shot22_effect_try(void *arg, M2C_UNK mode) {
#define actor ((u8 *)arg)
    u8 *player = (u8 *)&Player_work;
    s8 wait = actor[0xD];
    u8 *effect;

    if (wait != 0) {
        actor[0xD] = wait - 1;
    } else {
        effect = Effect_alloc();
        if (effect != NULL) {
            if ((u8)mode == 0) {
                s16 dx = cameraX80118090 - *(s16 *)(actor + 0x14);
                s16 dz;

                if (dx >> 4) {
                    if (dx < 0) {
                        dx = -100;
                    } else {
                        dx = 100;
                    }
                }
                dz = *(s16 *)(player + 0x18) - *(s16 *)(actor + 0x18);
                if (dz >> 4) {
                    if (dz < 0) {
                        dz = -100;
                    } else {
                        dz = 100;
                    }
                }
                effect[0] = 3;
                effect[2] = 0x83;
                effect[3] = 0;
                *(s16 *)(effect + 0x1C) = *(u16 *)(actor + 0x14) + dx;
                *(s16 *)(effect + 0x1E) = *(u16 *)(actor + 0x16) - 0x50;
                *(s16 *)(effect + 0x20) = *(u16 *)(actor + 0x18) + dz;
                actor[0xD] = 2;
            } else {
                effect[0] = 1;
                effect[2] = 0xB;
                effect[3] = 3;
                effect[0xC] = 0;
                effect[0xD] = 0;
                effect[0xE] = 0x14;
                effect[0xF] = 8;
                *(s16 *)(effect + 0x1C) = *(u16 *)(actor + 0x14);
                *(s16 *)(effect + 0x1E) = *(u16 *)(actor + 0x16) - 0x50;
                *(s16 *)(effect + 0x20) = *(u16 *)(actor + 0x18) - 0x28;
                effect[9] = 4;
                actor[0xD] = 8;
            }
        }
    }
}
#undef actor

M2C_UNK Obj_mover_add(void *);
extern s32 (*Shot2E_mode_tbl[])();

/* Entry of shot kind 0x2E, the stage's copy of the weapon 2 shot: runs the mode, then queues the test
 * against solid objects. */
void Shot2E_main(void *shot) {
    Shot2E_mode_tbl[M2C_FIELD(shot, u8 *, 8)]();
    Obj_mover_add(shot);
}

s32 Shot2E_hit_add(void *arg);
void Shot2E_effect_spawn(void *arg, s32 variant);
void ApplyMatrix(void *, void *, void *);
extern s8 D_800B56B7, D_800B56B8;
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
    u8 x6;
    u8 pad7;
    u8 routine;
    u8 pad9[2];
    u8 xB;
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
    u8 *x78;
    s16 x7C;
    u8 pad7E[0x8C - 0x7E];
    u8 matrix[0x20];
    s16 drawX, drawY, drawZ;
    u8 padB2[2];
    u32 color;
    u8 padB8[0xC4 - 0xB8];
    s32 xC4, xC8;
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
    shot->xC4 = 0;
    shot->xC8 = 0;
    shot->x78 = Shot2E_body_box;
    shot->x6 |= 0x20;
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
        switch (D_800B56B8) {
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
    if (!(shot->opts & 0x40) && D_800B56B7 >= 3) {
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
    shot->x7C = 0;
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
    shot->xB = Weapon_range_get(&Player_work, 2);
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
void Shot2E_play(u8 *shot) {
    u8 life;

    if (Shot_hit_check(shot, 0) || M2C_FIELD(shot, s16 *, 0x7C) != 0) {
        if (shot[3] & 0x40) {
            Shot_free((void *)shot);
        } else {
            Pl_shot_free((void *)shot);
        }
        Shot2E_effect_spawn(shot, 1);
        return;
    }
    M2C_FIELD(shot, ActorFixed *, 0x34) = M2C_FIELD(shot, ActorFixed *, 0x1C);
    M2C_FIELD(shot, ActorVector *, 0x2C) = M2C_FIELD(shot, ActorVector *, 0x14);
    life = shot[0xB];
    shot[0xB] = life + 0xFF;
    if (life != 0) {
        M2C_FIELD(shot, s32 *, 0x1C) += M2C_FIELD(shot, s16 *, 0x44) << 8;
        M2C_FIELD(shot, s32 *, 0x20) += M2C_FIELD(shot, s16 *, 0x46) << 8;
        M2C_FIELD(shot, s32 *, 0x24) += M2C_FIELD(shot, s16 *, 0x48) << 8;
        M2C_FIELD(shot, u16 *, 0xAC) = M2C_FIELD(shot, u16 *, 0x14) = M2C_FIELD(shot, u16 *, 0x1E);
        M2C_FIELD(shot, u16 *, 0xAE) = M2C_FIELD(shot, u16 *, 0x16) = M2C_FIELD(shot, u16 *, 0x22);
        M2C_FIELD(shot, u16 *, 0xB0) = M2C_FIELD(shot, u16 *, 0x18) = M2C_FIELD(shot, u16 *, 0x26);
    } else {
        if (shot[3] & 0x40) {
            Shot_free((void *)shot);
        } else {
            Pl_shot_free((void *)shot);
        }
        return;
    }
    Shot2E_hit_add(shot);
}

extern s8 D_800B5321;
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
    if (D_800B5321 == 0) {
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
void Eve_work00_main(u8 *obj) {
    Eve_work00_mode_tbl[obj[0x8]](obj);
}

#include "stage_event_tables.h"

/* Mode 0 of event work 0x00: finds model 0x50000 (closes itself if it is not loaded), keeps
 * the word at 0x24 of its two records at 0x18 and 0x1C for the play routine, and goes to
 * mode 1. */
void Eve_work00_init(EventTableWork *work) {
    extern s32 D_80137F98;
    extern s32 D_80137F9C;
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
    D_80137F98 = (s32)res->first;
    D_80137F9C = (s32)res->second;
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
void Small_obj0B_main(u8 *obj) {
    Small_obj0B_mode_tbl[obj[0x8]](obj);
}

void RotMatrixY(s32, void *);
s32 *Model_face_get(s32, s32);
#define PRIM M2C_FIELD(actor, s32 **, 0x44)
/* Takes the model of this variant, turns it by byte 0xC quarter turns and, for variants 0 to 3,
   writes the texture coordinates of the model's first four quads. Then mode 1. */
void Small_obj0B_init(u8 *actor) {
    s32 *face;

    M2C_FIELD(actor, u8 *, 0) |= 6;
    Obj_model_set((s32) actor, (s32) (actor + 3));
    M2C_FIELD(actor, s32 *, 0x18) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x1C) = 0;
    M2C_FIELD(actor, s32 *, 0x20) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x24) = 0;
    M2C_FIELD(actor, s32 *, 0x28) = 0x1000;
    RotMatrixY(M2C_FIELD(actor, s8 *, 0xC) << 0xA, actor + 0x18);
    M2C_FIELD(actor, s32 *, 0x40) = 0x808080;
    M2C_FIELD(actor, u8 *, 8)++;
    face = Model_face_get(M2C_FIELD(actor, s32 *, 0x14), 0x10000);
    PRIM = face;
    switch (M2C_FIELD(actor, u8 *, 3)) {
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

s32 Sce_flag_test(M2C_UNK);
s32 Map_cell_get(M2C_UNK *);

/* Waits until the map grid holds the same number under the player as under
   this object while story flag 0x7B1 is set, then starts a 24-frame countdown
   in byte 0xB and moves to mode 2, which shrinks it. */
void Small_obj0B_play(void *obj) {
    s32 own_cell;

    own_cell = Map_cell_get(obj + 0x38);
    if ((own_cell == Map_cell_get(&Player_pos)) && (Sce_flag_test(0x7B1) != 0)) {
        M2C_FIELD(obj, s8 *, 0xB) = 0x18;
        M2C_FIELD(obj, u8 *, 8) = (u8) (M2C_FIELD(obj, u8 *, 8) + 1);
    }
}

extern u8 D_80137634[4][4];

/* Shrinking: takes the Y scale from 1 down to 0 over 24 frames while moving the V texture
   coordinates of the first four quads, then goes to mode 3. */
void Small_obj0B_shrink(u8 *obj) {
    s32 unused[4];
    s32 i;
    u8 *face;

    if (obj[0xB] != 0) {
        obj[0xB]--;
        M2C_FIELD(obj, s32 *, 0x18) = 0x1000;
        M2C_FIELD(obj, s32 *, 0x1C) = 0;
        M2C_FIELD(obj, s32 *, 0x20) = 0x1000;
        M2C_FIELD(obj, s32 *, 0x24) = 0;
        M2C_FIELD(obj, s32 *, 0x28) = 0x1000;
        M2C_FIELD(obj, s16 *, 0x20) = (obj[0xB] << 0xC) / 24;
        RotMatrixY(M2C_FIELD(obj, s8 *, 0xC) << 0xA, obj + 0x18);
        for (i = 0; i < 4; i++) {
            face = M2C_FIELD(obj, u8 **, 0x44) + i * 0xC;
            face[1] += D_80137634[i][0];
            face[3] += D_80137634[i][1];
            face[5] += D_80137634[i][2];
            face[7] += D_80137634[i][3];
        }
    } else {
        obj[8]++;
    }
}

/* Shrunk, waiting: when the map grid holds the same number under the player as
   under this object and story flag 0x7B1 is clear, moves to mode 4, which
   grows it back. */
void Small_obj0B_hidden(void *obj) {
    u8 *bytes = obj;
    if (Map_cell_get((void *)(bytes + 0x38)) == Map_cell_get((void *)&Player_pos)) {
        if (!Sce_flag_test(0x7B1)) {
            bytes[8]++;
            bytes[0xB] = 0;
        }
    }
}

#include "stage_sink_effect.h"

extern u8 D_80137634[][4];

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

            face->u0 -= D_80137634[i][0];
            face->v0 -= D_80137634[i][1];
            face->u1 -= D_80137634[i][2];
            face->v1 -= D_80137634[i][3];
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
void Small_obj0E_main(u8 *obj) {
    Small_obj0E_mode_tbl[obj[0x8]](obj);
}

/* Mode 0 of small object 0x0E: identity matrix at 1/8 size, sets the model and goes to mode 1. */
void Small_obj0E_init(u8 *obj) {
    s32 scale[4];

    obj[0] |= 6;
    *(s32 *)(obj + 0x18) = 0x1000;
    *(s32 *)(obj + 0x1C) = 0;
    *(s32 *)(obj + 0x20) = 0x1000;
    *(s32 *)(obj + 0x24) = 0;
    *(s32 *)(obj + 0x28) = 0x1000;
    *(s32 *)(obj + 0x2C) = 0;
    *(s32 *)(obj + 0x30) = 0;
    *(s32 *)(obj + 0x34) = 0;
    scale[0] = scale[1] = scale[2] = 0x200;
    ScaleMatrix(obj + 0x18, scale);
    Obj_model_set((s32)obj, 0);
    *(s32 *)(obj + 0x40) = 0x808080;
    obj[8]++;
}

/* Mode 1: adds the object to the frame's solid objects. It does not move. */
void Small_obj0E_play(void *obj) {
    Obj_solid_add(obj, 0x7, 0, 0);
}

/* Entry: runs the mode routine. */
void Small_obj0F_main(u8 *obj) {
    Small_obj0F_mode_tbl[obj[0x8]](obj);
}

extern s32 Small_obj0F_scale[];
extern s32 D_80137FA4;
extern s32 D_80137FA8;
extern s16 Small_obj0F_angle;

/* Mode 0 of small object 0x0F: waits until something sets byte 0xF, then sets a matrix at 1/4 size and
 * the model, angle 0, and goes to mode 1 with 16 frames to count. */
void Small_obj0F_init(u8 *obj) {
    if (*(s8 *)(obj + 0xF) != 0) {
        s32 *matrix = (s32 *)(obj + 0x18);
        matrix[0] = 0x1000;
        matrix[2] = 0x1000;
        matrix[4] = 0x1000;
        matrix[1] = 0;
        matrix[3] = 0;
        matrix[5] = 0;
        matrix[6] = 0;
        matrix[7] = 0;
        obj[0] |= 6;
        Small_obj0F_scale[0] = D_80137FA4 = D_80137FA8 = 0x400;
        ScaleMatrix(matrix, Small_obj0F_scale);
        Obj_model_set((s32)obj, 0);
        Small_obj0F_angle = 0;
        *(s32 *)(obj + 0x40) = 0x808080;
        obj[0xE] = 0x10;
        obj[0xF] = 0;
        obj[9] = 0;
        obj[8]++;
    }
}

/* Mode 1: turns a quarter turn about the X axis over 16 frames, waits for byte 0xF to be set again,
 * turns back over 8 frames and goes to mode 2. */
void Small_obj0F_play(u8 *obj) {
    s32 *matrix;

    switch (obj[9]) {
    case 0:
        if (*(s8 *)(obj + 0xE) != 0) {
            (*(s8 *)(obj + 0xE))--;
            Small_obj0F_angle -= 0x40;
        } else {
            obj[9] = 1;
        }
        break;
    case 1:
        if (*(s8 *)(obj + 0xF) != 0) {
            obj[9] = 2;
            obj[0xE] = 8;
            obj[0xF] = 0;
        }
        break;
    case 2:
        if (*(s8 *)(obj + 0xE) != 0) {
            (*(s8 *)(obj + 0xE))--;
            Small_obj0F_angle += 0x80;
        } else {
            obj[8]++;
        }
        break;
    }
    matrix = (s32 *)(obj + 0x18);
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
extern u8 D_80137674[];
/* Sets up the vending machine, turned by the low two bits of byte 3. In stage 5 area 1 it applies the three story
   flags of this machine (byte 0xD): 0x681 gone, 0x682 broken (model variant + 4, bit 2 of byte 0xC),
   0x683 sold out (bit 1 of byte 0xC). */
void Small_obj18_init(u8 *machine) {
    s32 unused[4];
    s8 slot;

    machine[0] |= 6;
    Obj_model_set((s32) machine, (s32) (machine + 3));
    *(s32 *) (machine + 0x18) = 0x1000;
    *(s32 *) (machine + 0x1C) = 0;
    *(s32 *) (machine + 0x20) = 0x1000;
    *(s32 *) (machine + 0x24) = 0;
    *(s32 *) (machine + 0x28) = 0x1000;
    *(s32 *) (machine + 0x2C) = 0;
    *(s32 *) (machine + 0x30) = 0;
    *(s32 *) (machine + 0x34) = 0;
    RotMatrixY((machine[3] & 3) << 0xA, machine + 0x18);
    *(s32 *) (machine + 0x40) = 0x808080;
    *(u8 **) (machine + 0x10) = D_80137674;
    *(s32 *) (machine + 0x48) = 0;
    *(s32 *) (machine + 0x4C) = 0;
    machine[9] = 0;
    machine[0xA] = 0;
    machine[0xC] = 0;
    machine[0xF] = 0x28;
    machine[8]++;
    if (Game_stage_no == 0x105) {
        slot = *(s8 *) (machine + 0xD);
        if (Sce_flag_test(slot * 4 + 0x681) != 0) {
            Small_obj_free(machine);
        } else if (Sce_flag_test(slot * 4 + 0x682) != 0) {
            machine[0xC] |= 2;
            machine[3] += 4;
            Obj_model_set((s32) machine, (s32) (machine + 3));
        } else if (Sce_flag_test(slot * 4 + 0x683) != 0) {
            machine[0xC] |= 1;
        }
    }
}

s32 Small_obj18_examine_try(void *);

/* While the player and the machine face each other: being examined starts the action for its state, and a hit with
   bit 0x20000000 starts action 3 (struck). A hit with the sign bit set blows it up at once, from any side. */
void Small_obj18_play(u8 *machine) {
    if (Small_obj18_facing_check(machine, &Player_work) & 0xFF) {
        if (Small_obj18_examine_try(machine) != 0) {
            machine[8]++;
        }
        if (M2C_FIELD(machine, s32 *, 0x48) & 0x20000000) {
            machine[8]++;
            machine[9] = 3;
            machine[0xA] = 0;
        }
    }
    if (M2C_FIELD(machine, s32 *, 0x48) < 0) {
        machine[0xC] |= 8;
        machine[9] = 3;
        machine[0xA] = 0x1E;
        machine[8]++;
    }
}

/* Runs the routine for the action byte. */
void Small_obj18_mode2(u8 *obj) {
    D_80137664[obj[0x9]](obj);
}

extern s8 D_800B51BA;
extern s32 Moji_script_tbl[];
void MojiTaskExec(s32, s32, s32);
void MojiTaskKill(void);

/* Actions 0 and 1: the player examines a machine that cannot be used. Shows the message in byte 0xB and lets the
   player go when the camera is still. A player in action 0xB or 0xC (flinch or knockdown) closes the text. */
void Small_obj18_act_message(u8 *machine) {
    u8 *player = (u8 *)&Player_work;
    u8 step = machine[0xA];

    switch (step) {
    case 0:
        Player_action = 0x10;
        D_800B51BA = 0;
        machine[0xA]++;
        break;
    case 1:
        MojiTaskExec(0, Moji_script_tbl[machine[0xB]], -1);
        machine[0xA]++;
        break;
    case 2:
        if (!(*(u32 *)Moji_flag & 0x8000000)) {
            machine[0xA] = step + 1;
        }
        break;
    case 3:
        if (Camera_in_move() == 0) {
            Player_examine_obj = 0;
            Player_action = 0;
            D_800B51BA = 0;
            machine[8] = 1;
            machine[9] = 0;
            machine[0xA] = 0;
        }
        break;
    }
    if ((u8)(player[9] - 0xB) < 2) {
        MojiTaskKill();
        *(s32 *)(player + 0x184) = 0;
        machine[8] = 1;
        machine[9] = 0;
        machine[0xA] = 0;
    }
}

extern s32 D_8008CE00, D_8008CE04, D_8008CE0C, D_8008CE3C;
extern s32 D_8008CE08;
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
            ((void (*)(s32, s32, s32))MojiTaskExec)(0, *(s32 *)&D_8008CE08, -1);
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
            ((void (*)(s32, s32, s32))MojiTaskExec)(0, *(s32 *)&D_8008CE00, -1);
            machine->step++;
        }
        break;
    case 8:
        if (!MOJI_BUSY_801280A8) {
            player->stage = 0x14;
            player->step = 0;
            ((void (*)(s32, s32, s32))MojiTaskExec)(0, *(s32 *)&D_8008CE04, -1);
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
            ((void (*)(s32, s32, s32))MojiTaskExec)(0, *(s32 *)&D_8008CE3C, -1);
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
extern s32 D_8008CE00, D_8008CE04, D_8008CE0C, D_8008CE3C;
s32 Pl_arm_busy_check(void *);
void Pl_life_add(s32, s32);
void Small_obj18_flag_set(s32, s32);

typedef struct { s16 x, y, z, pad; } Vec16_801283B0;
typedef struct { s16 x, z; } Offset_801283B0;
extern Offset_801283B0 D_80137680[];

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
        MojiTaskExec(0, D_8008CE00, -1);
        machine->stage++;
        break;
    case 12:
        if (!TALKING_801283B0) {
            player->routine = 0x14;
            player->stage = 0;
            MojiTaskExec(0, D_8008CE04, -1);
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
            MojiTaskExec(0, D_8008CE3C, -1);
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
        effect->x = machine->pos.x + D_80137680[machine->facing & 3].x;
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
        MojiTaskExec(0, D_8008CE0C, -1);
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

s32 Vec_facing_check(void *, s32, M2C_UNK, void *, s32, s32);

/* True when the machine and the player face each other (window 0x1FF each way); the machine's side comes from the
   low two bits of byte 3. */
s32 Small_obj18_facing_check(void *machine, void *player) {
    return Vec_facing_check(machine + 0x38, ((M2C_FIELD(machine, u8 *, 3) << 0xA) - 0x400) & 0xC00, 0x1FF, player + 0x14, (s32) M2C_FIELD(player, s16 *, 0x56), 0x1FF) & 0xFF;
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
void Small_obj19_main(u8 *obj) {
    Small_obj19_mode_tbl[obj[0x8]](obj);
}

extern u8 Small_obj19_examine_box[];
/* Sets up a container that can be examined or hit. For variant 0 the
   placement's word at 0x3E is kept at 0x44 as a story flag that its contents
   need. Loads the model, turns it by byte 0xF and sets at 0x10 the box that
   Pl_examine_check tests. */
void Small_obj19_init(u8 *actor) {
    s32 unused[4];

    actor[0] |= 6;
    if (actor[3] == 0) {
        s32 param = M2C_FIELD(actor, s16 *, 0x3E);

        M2C_FIELD(actor, s16 *, 0x3E) = 0;
        M2C_FIELD(actor, s32 *, 0x44) = param;
    }
    Obj_model_set((s32) actor, (s32) (actor + 3));
    M2C_FIELD(actor, s32 *, 0x18) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x1C) = 0;
    M2C_FIELD(actor, s32 *, 0x20) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x24) = 0;
    M2C_FIELD(actor, s32 *, 0x28) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x2C) = 0;
    M2C_FIELD(actor, s32 *, 0x30) = 0;
    M2C_FIELD(actor, s32 *, 0x34) = 0;
    RotMatrixY(M2C_FIELD(actor, s8 *, 0xF) << 6, actor + 0x18);
    M2C_FIELD(actor, s32 *, 0x40) = 0x808080;
    M2C_FIELD(actor, u8 **, 0x10) = Small_obj19_examine_box;
    M2C_FIELD(actor, s32 *, 0x48) = 0;
    M2C_FIELD(actor, s32 *, 0x4C) = 0;
    actor[8]++;
}

extern s32 (*Small_obj19_variant_tbl[])();

/* Runs the routine for the variant (container, container without its top, top
   in the air). All but the top also join the solid test and add a hit sphere
   0x2D above the position. */
void Small_obj19_play(u8 *obj) {
    ActorVector pos;

    Small_obj19_variant_tbl[obj[3]]();
    if (obj[3] != 2) {
        Obj_solid_add((void *)obj, 7, 0, 0);
        pos = M2C_FIELD(obj, ActorVector *, 0x38);
        pos.y -= 0x2D;
        Hit_sphere_add(&pos, 0x28, 0, 0x8000, obj[1], obj + 0x48, 0x04000000, 0, 0x80);
        M2C_FIELD(obj, s32 *, 0x48) = 0;
    }
}

void Small_obj_free(void *);

/* Destroyed: leaves effect 0x80 variant 0x41 0x28 above and frees itself. */
void Small_obj19_break(u8 *obj) {
    u8 *effect = Effect_alloc();

    if (effect != NULL) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 0x41;
        M2C_FIELD(effect, ActorVector *, 0x38) = M2C_FIELD(obj, ActorVector *, 0x38);
        M2C_FIELD(effect, u16 *, 0x3A) = M2C_FIELD(obj, u16 *, 0x3A) - 0x28;
        Small_obj_free(obj);
    }
}

/* Runs the routine for the action byte. */
void func_80128D08(u8 *obj) {
    D_801376A8[obj[0x9]](obj);
}

void Small_obj19_top_spawn(void *arg0);
s32 Small_obj19_contents_check(void *);

/* Waiting container. Examined: goes to action 1. Hit with bit 0x20000000:
   rocks (action 2) if it has contents, else its top flies off with sound
   0x13D. A hit with bit 31 of the hit words moves it to mode 2, destroyed. */
void Small_obj19_act_wait(void *obj) {
    s32 hits;

    if (Player_examine_obj == obj) {
        M2C_FIELD(obj, s8 *, 9) = 1;
        M2C_FIELD(obj, s8 *, 0xA) = 0;
        return;
    }
    hits = M2C_FIELD(obj, s32 *, 0x48);
    if (hits & 0x20000000) {
        if (Small_obj19_contents_check(obj) & 0xFF) {
            M2C_FIELD(obj, s8 *, 9) = 2;
            return;
        }
        Small_obj19_top_spawn(obj);
        Sound_call2(0x13D, obj + 0x38);
        return;
    }
    if (hits < 0) {
        M2C_FIELD(obj, s8 *, 9) = 0;
        M2C_FIELD(obj, u8 *, 8) = (u8) (M2C_FIELD(obj, u8 *, 8) + 1);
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
void Small_obj19_act_examine(u8 *obj) {
    u8 *player = (u8 *)&Player_work;
    u32 zenny;

    switch (obj[0xA]) {
    case 0:
        if (Pl_control_take_try(player)) {
            ((EventPlayer_801092F8 *)&Player_work)->routine = 3;
            ((EventPlayer_801092F8 *)&Player_work)->step = 0;
            ((EventPlayer_801092F8 *)&Player_work)->x448 = 0x30;
            ((EventPlayer_801092F8 *)&Player_work)->xC = 0;
            obj[0xA]++;
        }
        break;
    case 1:
        if ((u8)Small_obj19_contents_check(obj)) {
            if (*(s8 *)(obj + 0xD) == 0) {
                Talk_start(obj + 0x38, 2, 0, *(s8 *)(obj + 0xE));
            } else if (*(s8 *)(obj + 0xD) != 1) {
                if (*(s8 *)(obj + 0xD) & 0x80) {
                    zenny = (((*(s8 *)(obj + 0xD) & 0x7F) << 8) | obj[0xE]) * 10;
                    Text_found_start(0, 1, zenny / 10, 0);
                    Sce_flag_on(*(s8 *)(obj + 0xC) + 0x400);
                } else if (*(s8 *)(obj + 0xE) != -1) {
                    Text_found_start(0, 0, (u8)*(s8 *)(obj + 0xE), 0);
                    Sce_flag_on(*(s8 *)(obj + 0xC) + 0x400);
                } else {
                    Text_found_start(0, 2, 0, 0);
                }
            }
        } else {
            Text_found_start(0, 2, 0, 0);
        }
        obj[0xA]++;
        break;
    case 2:
        if (!(*(u32 *)Moji_flag & 0x8000000)) {
            Pl_control_return(player);
            Player_examine_obj = 0;
            player[0] |= 2;
            obj[9] = 0;
            obj[0xA] = 0;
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
void Small_obj19_top_spawn(void *obj) {
    u8 *self = obj;
    u8 *top = Small_obj_alloc();

    if (top != NULL) {
        top[0] = self[0];
        top[3] = 2;
        top[2] = self[2];
        M2C_FIELD(top, ActorVector *, 0x38) = M2C_FIELD(self, ActorVector *, 0x38);
        M2C_FIELD(top, u16 *, 0x3A) = M2C_FIELD(self, u16 *, 0x3A) - 0x50;
        top[9] = 0;
        top[0xB] = 0;
        M2C_FIELD(top, u8 **, 0x44) = self;
        Obj_model_set((s32)top, (s32)(top + 3));
        self[3] = 1;
        Obj_model_set((s32)self, (s32)(self + 3));
        M2C_FIELD(self, s32 *, 0x18) = 0x1000;
        M2C_FIELD(self, s32 *, 0x1C) = 0;
        M2C_FIELD(self, s32 *, 0x20) = 0x1000;
        M2C_FIELD(self, s32 *, 0x24) = 0;
        M2C_FIELD(self, s32 *, 0x28) = 0x1000;
        M2C_FIELD(self, s32 *, 0x2C) = 0;
        M2C_FIELD(self, s32 *, 0x30) = 0;
        M2C_FIELD(self, s32 *, 0x34) = 0;
        RotMatrixY(((signed char *)self)[0xF] << 6, self + 0x18);
        self[9] = 0;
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
void Small_obj19_actor_spawn(FallingPart *);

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
s32 Small_obj19_contents_check(void *obj) {
    u32 contents_key = M2C_FIELD(obj, u32 *, 0xC) & 0xFFFF00;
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
void Small_obj19_actor_spawn(FallingPart *obj) {
    u8 *bytes = (u8 *)obj;
    u8 *piece;
    u8 i;

    for (i = 0; i < 3; i++) {
        piece = Actor_alloc();
        if (piece != NULL) {
            piece[0] = 1;
            piece[2] = 0x10;
            piece[4] = 1;
            M2C_FIELD(piece, ActorVector *, 0x14) = M2C_FIELD(bytes, ActorVector *, 0x38);
            M2C_FIELD(piece, s16 *, 0x56) = i * 0x600;
            M2C_FIELD(piece, s32 *, 0x1C) = M2C_FIELD(piece, s16 *, 0x14) << 16;
            M2C_FIELD(piece, s32 *, 0x20) = M2C_FIELD(piece, s16 *, 0x16) << 16;
            M2C_FIELD(piece, s32 *, 0x24) = M2C_FIELD(piece, s16 *, 0x18) << 16;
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
void Small_obj1C_init(u8 *obj) {
    s32 unused[4];
    u8 flags = obj[0];
    s32 need_flag = M2C_FIELD(obj, s16 *, 0x3E);

    M2C_FIELD(obj, s16 *, 0x3E) = 0;
    obj[0] = flags | 6;
    M2C_FIELD(obj, s32 *, 0x44) = need_flag;
    Obj_model_set((s32) obj, (s32) (obj + 3));
    M2C_FIELD(obj, s32 *, 0x18) = 0x1000;
    M2C_FIELD(obj, s32 *, 0x1C) = 0;
    M2C_FIELD(obj, s32 *, 0x20) = 0x1000;
    M2C_FIELD(obj, s32 *, 0x24) = 0;
    M2C_FIELD(obj, s32 *, 0x28) = 0x1000;
    M2C_FIELD(obj, s32 *, 0x2C) = 0;
    M2C_FIELD(obj, s32 *, 0x30) = 0;
    M2C_FIELD(obj, s32 *, 0x34) = 0;
    RotMatrixY(M2C_FIELD(obj, s8 *, 0xF) << 10, obj + 0x18);
    M2C_FIELD(obj, s32 *, 0x40) = 0x808080;
    M2C_FIELD(obj, u8 **, 0x10) = Small_obj1C_examine_box;
    M2C_FIELD(obj, s32 *, 0x48) = 0;
    M2C_FIELD(obj, s32 *, 0x4C) = 0;
    obj[8]++;
}

/* Examined: moves to mode 2. A hit with bit 31 of the hit words moves it to
   mode 3, destroyed. */
void Small_obj1C_play(void *obj) {
    if (Player_examine_obj == obj) {
        M2C_FIELD(obj, u8 *, 8) = (u8) (M2C_FIELD(obj, u8 *, 8) + 1);
    }
    if (M2C_FIELD(obj, s32 *, 0x48) < 0) {
        M2C_FIELD(obj, u8 *, 8) = 3U;
    }
}

s32 Pl_control_take_try(void *);
void Pl_control_return(void *);
void Text_found_start(s32, s32, s32, s32);
void Sce_flag_on(s32);
s32 Small_obj1C_contents_check(TreasureEvent *);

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
void Small_obj1C_break(u8 *obj) {
    u8 *effect = Effect_alloc();

    if (effect != NULL) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 0x41;
        M2C_FIELD(effect, ActorVector *, 0x38) = M2C_FIELD(obj, ActorVector *, 0x38);
        M2C_FIELD(effect, u16 *, 0x3A) = M2C_FIELD(obj, u16 *, 0x3A) - 0x28;
        Small_obj_free(obj);
    }
}

/* Says whether this container has something to give: the story flag at 0x44,
   if any, is set, flag 0x400 plus byte 0xC is clear and byte 0xE is not -1. */
s32 Small_obj1C_contents_check(TreasureEvent *obj) {

    if (M2C_FIELD(obj, s32 *, 0x44) != 0) {
        if (Sce_flag_test(M2C_FIELD(obj, s32 *, 0x44)) == 0) {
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
void Small_obj1D_main(u8 *obj) {
    Small_obj1D_mode_tbl[obj[0x8]](obj);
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
    extern void *D_80137FC8[];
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
                D_80137FC8[i] = car;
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
extern void *D_80137FC8[];

/* Gives back every car of the set, then the controller. */
void Small_obj1D_free(u8 *controller) {
    s16 i;

    for (i = 0; i < groups80129D1C[controller[3]].count; i++) {
        Shot_free(D_80137FC8[i]);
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
void Small_obj1D_car_speed_limit_set(GroupMember *member);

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
void Small_obj1D_car_speed_limit_set(GroupMember *member) {
    u8 attr = (*(u8 **)(W4BASE + 0xCC))[W4BASE[0xDA] * 8 + 2];
    u8 flags = W4BASE[0xDB];
    u8 group = attr & 0xE0;

    if (!(flags & 0x20)) {
        if (flags & 0x10) {
            *(s16 *)(W4BASE + 0xDC) = 0;
            if (*(s16 *)(W4BASE + 0x44) == 0) {
                if (attr & 0x80) {
                    W4BASE[0xDB] |= 0x60;
                    if (group == 0x80) {
                        *(s16 *)(W4BASE + 0xE8) = 0xF;
                    } else if (group == 0xA0) {
                        *(s16 *)(W4BASE + 0xE8) = 0x1E;
                    } else {
                        *(s16 *)(W4BASE + 0xE8) = 0xF0;
                    }
                } else {
                    W4BASE[0xDB] |= 0x20;
                }
                *(s16 *)(W4BASE + 0x4C) = 0;
            }
        } else if (!(flags & 2)) {
            if (flags & 1) {
                *(s16 *)(W4BASE + 0xDC) = 0x140;
            } else {
                *(s16 *)(W4BASE + 0xDC) = (*(u8 **)(W4BASE + 0xD0))[*(s8 *)(W4BASE + 0xD) * 8 + 2] << 4;
            }
        }
    }
}

extern s32 (*Small_obj1E_mode_tbl[])();

/* Entry: runs the routine for byte 8, then clears the hit word at 0x48. */
void Small_obj1E_main(void *bomb) {
    Small_obj1E_mode_tbl[M2C_FIELD(bomb, u8 *, 8)]();
    M2C_FIELD(bomb, s32 *, 0x48) = 0;
}

extern u8 D_80137760[];

/* Sets up the bomb at a quarter size, 10 above the floor. */
void Small_obj1E_init(u8 *bomb) {
    s32 scale[4];

    bomb[0] |= 6;
    Obj_model_set((s32)bomb, 0);
    *(s32 *)(bomb + 0x18) = 0x1000;
    *(s32 *)(bomb + 0x1C) = 0;
    *(s32 *)(bomb + 0x20) = 0x1000;
    *(s32 *)(bomb + 0x24) = 0;
    *(s32 *)(bomb + 0x28) = 0x1000;
    *(s32 *)(bomb + 0x2C) = 0;
    *(s32 *)(bomb + 0x30) = 0;
    *(s32 *)(bomb + 0x34) = 0;
    scale[0] = scale[1] = scale[2] = 0x400;
    ScaleMatrix(bomb + 0x18, scale);
    *(s16 *)(bomb + 0x3A) = Map_ground_height_box_get(bomb + 0x38, 0, 0, bomb[1]) - 0xA;
    *(s32 *)(bomb + 0x40) = 0x808080;
    *(u8 **)(bomb + 0x10) = D_80137760;
    *(s32 *)(bomb + 0x48) = 0;
    *(s32 *)(bomb + 0x4C) = 0;
    bomb[9] = 0;
    bomb[8]++;
}

/* Runs the bomb's timer (0xC counts of 0x3C frames, 0xD frames), which stands still while flag 0x670 says a bomb
   scene is running. At zero the scene starts with the explosion (step 0); examined, it starts with the disarming
   (step 10). Both set flag 0x670. */
void Small_obj1E_play(u8 *bomb) {
    struct PL_WORK2 *player = &Player_work;

    if (!Sce_flag_test(0x670)) {
        if (*(s8 *)(bomb + 0xD)) {
            *(s8 *)(bomb + 0xD) = *(s8 *)(bomb + 0xD) - 1;
        } else if (*(s8 *)(bomb + 0xC) == 0) {
            bomb[9] = 0;
            bomb[8]++;
            Sce_flag_on(0x670);
            return;
        } else {
            *(s8 *)(bomb + 0xC) = *(s8 *)(bomb + 0xC) - 1;
            *(s8 *)(bomb + 0xD) = 0x3C;
        }
    }
    if (*(u8 **)((u8 *)player + 0x184) == bomb) {
        bomb[9] = 0xA;
        bomb[8]++;
        Sce_flag_on(0x670);
    } else {
        Hit_sphere_add(bomb + 0x38, 0x28, 0, 0x8000, bomb[1], (s32 *)(bomb + 0x48), 0x4000000, 0, 0x80);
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
    extern Camera_8012AB24 D_800BC730;
    extern Vec_8012AB24 D_80137820[];
    extern Vec_8012AB24 Small_obj1E_camera_tbl[][4];
    s32 Small_obj1E_all_done_try(void);
    Actor_8012AB24 *bomb = bombArg;
    Camera_8012AB24 *camera = &D_800BC730;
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
                Map_break_hit(Map_cell_get((M2C_UNK *)spot) | 0xF0000, 0x2710);
            } else if (bomb->kind == 1) {
                Map_break_hit(Map_cell_get((M2C_UNK *)spot) | 0xF0000, 0x2710);
                Sce_flag_on(0x671);
            } else if (bomb->kind == 2) {
                Map_break_hit(Map_cell_get((M2C_UNK *)&D_80137820[bomb->place]) | 0xF0000, 0x2710);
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

extern u8 D_800C1B88;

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
        D_800C1B88 = 1;
        return 1;
    }
    return 0;
}

/* Entry: runs the mode routine. */
void Small_obj23_main(u8 *obj) {
    Small_obj23_mode_tbl[obj[0x8]](obj);
}

extern u8 D_801378B0[];
/* Sets up the case of money (small object 0x23) at an eighth size, turned by byte 0xF quarters. */
void Small_obj23_init(u8 *trunk) {
    s32 unused[4];

    trunk[0] |= 6;
    Obj_model_set((s32)trunk, (s32)(trunk + 3));
    *(s32 *)(trunk + 0x18) = 0x1000;
    *(s32 *)(trunk + 0x1C) = 0;
    *(s32 *)(trunk + 0x20) = 0x1000;
    *(s32 *)(trunk + 0x24) = 0;
    *(s32 *)(trunk + 0x28) = 0x1000;
    *(s32 *)(trunk + 0x2C) = 0;
    *(s32 *)(trunk + 0x30) = 0;
    *(s32 *)(trunk + 0x34) = 0;
    RotMatrixY(*(s8 *)(trunk + 0xF) << 10, trunk + 0x18);
    Small_obj23_shrink_set(trunk);
    *(s32 *)(trunk + 0x40) = 0x808080;
    *(u8 **)(trunk + 0x10) = D_801378B0;
    *(s32 *)(trunk + 0x48) = 0;
    *(s32 *)(trunk + 0x4C) = 0;
    trunk[9] = 0;
    trunk[0xA] = 0;
    trunk[8]++;
}

void Small_obj23_shrink_set();

/* The case flies up, tumbling, and falls. When it passes the floor it is laid on its side there and waits to be
   examined (mode 2). */
void Small_obj23_play(u8 *trunk) {
    s16 height;

    *(s32 *)(trunk + 0x18) = 0x1000;
    *(s32 *)(trunk + 0x1C) = 0;
    *(s32 *)(trunk + 0x20) = 0x1000;
    *(s32 *)(trunk + 0x24) = 0;
    *(s32 *)(trunk + 0x28) = 0x1000;
    *(s32 *)(trunk + 0x2C) = 0;
    *(s32 *)(trunk + 0x30) = 0;
    *(s32 *)(trunk + 0x34) = 0;
    switch (trunk[9]) {
    case 0:
        *(s32 *)(trunk + 0x4C) = 0x400000;
        *(s32 *)(trunk + 0x48) = *(s16 *)(trunk + 0x3A) << 16;
        trunk[9]++;
    case 1:
        height = Map_ground_height_get(trunk + 0x38) - 0x14;
        *(s32 *)(trunk + 0x48) -= *(s32 *)(trunk + 0x4C);
        *(s32 *)(trunk + 0x4C) += -0x40000;
        *(u16 *)(trunk + 0x3A) = *(u16 *)(trunk + 0x4A);
        if (height < *(s16 *)(trunk + 0x3A)) {
            func_8007BAC8(0x400, trunk + 0x18);
            *(u16 *)(trunk + 0x3A) = height;
            trunk[0xA] = 0;
            trunk[8]++;
        } else {
            func_8007BAC8(trunk[0xA] << 4, trunk + 0x18);
            RotMatrixY(trunk[0xA] << 4, trunk + 0x18);
            trunk[0xA] += 0xD;
        }
        break;
    }
    Small_obj23_shrink_set(trunk);
}

/* Lies on the floor: goes on to the pick-up when the player examines it, and adds its hit sphere. */
void Small_obj23_wait(void *trunk) {
    if (Player_examine_obj == trunk) {
        M2C_FIELD(trunk, s8 *, 9) = 0;
        M2C_FIELD(trunk, u8 *, 8) = (u8) (M2C_FIELD(trunk, u8 *, 8) + 1);
    }
    Hit_sphere_add(trunk + 0x38, 0x28, 0, 0x8000, (s32) M2C_FIELD(trunk, u8 *, 1), trunk + 0x48, 0x04000000, 0, 0x80);
    M2C_FIELD(trunk, s32 *, 0x48) = 0;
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
void Small_obj23_shrink_set(u8 *trunk) {
    s32 scale[4];

    scale[0] = scale[1] = scale[2] = 0x200;
    scale[3] = 0;
    ScaleMatrix(trunk + 0x18, scale);
}

/* Creates one course cone (shot kind 0x1F) for the race: variant `kind`, its axis flag in `still`, the race
 * object's id in byte 0xE and the gate number `index` in byte 0xF. */
void Small_obj32_cone_spawn(u8 *race, s32 x, s32 z, u8 kind, u8 still, u8 index) {
    u8 *cone = (u8 *)Shot_alloc();

    if (cone != NULL) {
        cone[0] = 1;
        cone[2] = 0x1F;
        *(s16 *)(cone + 0x16) = -1;
        cone[3] = kind;
        cone[0xC] = 0;
        *(s16 *)(cone + 0x14) = x;
        *(s16 *)(cone + 0x18) = z;
        if (kind < 4 && still == 0) {
            *(s16 *)(cone + 0x56) = 0x400;
        } else {
            *(s16 *)(cone + 0x56) = 0;
        }
        cone[0xE] = race[1];
        cone[0xF] = index;
    }
}

#include "stage_w7_8012b544.h"

extern SpotSet8012B544 D_801379E4[];
extern PointSet8012B544 D_801379E8[];

/* Places the cones of the chosen course (byte 0xF): one shot for each gate in course order, then a variant 4
 * shot for each bonus point. */
void Small_obj32_course_spawn(u8 *race)
{
    Spot8012B544 *gate;
    Point8012B544 *bonus;
    s32 i;

    i = 0;
    for (gate = D_801379E4[*(s8 *)(race + 0xF)].spots; gate->x != 0; gate++) {
        if (gate->still == 0) {
            Small_obj32_cone_spawn(race, gate->x, gate->z, gate->kind, 0, i);
        } else {
            Small_obj32_cone_spawn(race, gate->x, gate->z, gate->kind, gate->still, i);
        }
        i++;
    }
    for (bonus = D_801379E8[*(s8 *)(race + 0xF)].points; bonus->x != 0; bonus++) {
        Small_obj32_cone_spawn(race, bonus->x, bonus->z, 4, 0, 0);
    }
}

typedef struct { s16 x, z, turn; u8 pad6[0x2E]; } Cam8012B680;
typedef struct { s32 x, y, z, pad; s16 px, py, pz, pad2; s16 rx, ry, rz, pad3; s8 done; } View8012B680;
#define VIEW_8012B680 ((View8012B680 *)&Player_place_x_fixed)
extern Cam8012B680 D_80137A10[];

/* Takes over the player and puts them at the start of the chosen course (byte 0xF), facing its start heading. */
void Small_obj32_player_place(u8 *race) {
    Player_mode = 3;
    Player_action = 1;
    Player_status_flag |= 0x10;
    VIEW_8012B680->px = D_80137A10[*(s8 *)(race + 0xF)].x;
    VIEW_8012B680->py = -1;
    VIEW_8012B680->pz = D_80137A10[*(s8 *)(race + 0xF)].z;
    VIEW_8012B680->x = VIEW_8012B680->px << 16;
    VIEW_8012B680->y = VIEW_8012B680->py << 16;
    VIEW_8012B680->z = VIEW_8012B680->pz << 16;
    VIEW_8012B680->rx = 0;
    VIEW_8012B680->ry = D_80137A10[*(s8 *)(race + 0xF)].turn;
    VIEW_8012B680->rz = 0;
    VIEW_8012B680->done = 0;
}
#undef VIEW_8012B680

#include "stage_course_player_8012b788.h"

/* Tests whether the player crossed a course gate this frame: 0 none, 1 a gate that is not the next one, 2 the
 * last gate, 3 the next one (byte 0xC then counts up). With `still` 0 the gate is crossed along x and spans z,
 * otherwise the reverse; `kind` + 1 gives its half width in steps of 64. */
u8 Small_obj32_gate_check(u8 *race) {
    s32 passed = 0;
    CoursePlayer8012B788 *player = (CoursePlayer8012B788 *)&Player_work;
    Spot8012B544 *gate = D_801379E4[*(s8 *)(race + 0xF)].spots;
    s16 *pos = (s16 *)(race + 0x14);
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
    if (passed != *(s8 *)(race + 0xC)) {
        return 1;
    }
    race[0xC]++;
    if (gate[1].x == 0) {
        return 2;
    }
    return 3;
}

M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);

/* Sends the race object back to its course menu: action and step to 0, and byte 0xE set to course + 1 so that the
 * menu asks about trying again. Also makes sound request 0x1D. */
void Small_obj32_menu_return(void *race) {
    Sound_call(0x1D, 1, 0);
    M2C_FIELD(race, s8 *, 9) = 0;
    M2C_FIELD(race, s8 *, 0xA) = 0;
    M2C_FIELD(race, s8 *, 0xB) = 0;
    M2C_FIELD(race, s8 *, 0xE) = (s8) (M2C_FIELD(race, u8 *, 0xF) + 1);
}

typedef struct { s32 state; u8 pad4[0x2C]; } Slot_8012B948;
typedef struct { s32 limit; s32 score[3]; s32 bonus; s32 pad14[8]; } Rank_8012B948;
extern Slot_8012B948 D_800C1BA0[];
extern Rank_8012B948 D_801379F8[];
void Text_arg_money_set(s32);

/* Sets the prize money that the result message pays. Below rank A it is fixed for the rank; at rank A it is a
 * base amount plus the square of the half seconds left under the time limit. */
void Small_obj32_prize_set(u8 *race) {
    s32 course = *(s8 *)(race + 0xF);
    s32 rank = D_800C1BA0[course].state;
    u32 left;
    s32 unused[2];

    if (rank == 3) {
        left = (u32)(D_801379F8[course].limit - (*(s32 *)(race + 0x48) & ~3)) / 15;
        Text_arg_money_set(D_801379F8[course].bonus + left * left);
    } else {
        Text_arg_money_set(D_801379F8[course].score[rank]);
    }
}

#include "stage_w11_record.h"
extern Record_8012BA14 D_800C1B94[];

/* Puts the run's time into the course's three best times, moving slower ones and their names down. Returns the
 * place taken (0 is a new record) or 3 when it is not among them. */
u8 Small_obj32_best_time_insert(u8 *run) {
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < 3; i++) {
        if (*(u32 *)(run + 0x48) <= D_800C1B94[*(s8 *)(run + 0xF) * 3 + i].time) {
            for (j = 2; j > i; j--) {
                D_800C1B94[*(s8 *)(run + 0xF) * 3 + j].time = D_800C1B94[*(s8 *)(run + 0xF) * 3 + j - 1].time;
                for (k = 0; k < 4; k++) {
                    D_800C1B94[*(s8 *)(run + 0xF) * 3 + j].name[k] = D_800C1B94[*(s8 *)(run + 0xF) * 3 + j - 1].name[k];
                }
            }
            D_800C1B94[*(s8 *)(run + 0xF) * 3 + i].time = *(u32 *)(run + 0x48);
            return i;
        }
    }
    return 3;
}

extern s32 Small_obj_live_bits;
extern u8 D_800BF118[];

/* Frees every live small object of kinds 0x0E, 0x18, 0x19 and 0x21 before the race. */
void Small_obj32_area_clear(void) {
    s32 mask = Small_obj_live_bits;
    u8 *object = D_800BF118;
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
void Small_obj32_init(u8 *actor) {
    switch (actor[9]) {
    case 0:
        Sound_fade_request(0x10);
        Sce_flag_on(0x7E0);
        Small_obj32_area_clear();
        actor[9]++;
        break;
    case 1:
        if (Pl_control_take_try(&Player_work)) {
            actor[9]++;
        }
        break;
    case 2:
        if (Screen_fade_state == 0 && Sound_fade_bits == 0) {
            D_800AD146 = 0x50;
            Sound_call(0x1D, 1, 0);
            MojiTaskExec2(0, 0x2F);
            actor[9]++;
        }
        break;
    case 3:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            actor[0xE] = 0;
            actor[9] = 0;
            actor[8]++;
        }
        break;
    }
}

RODATA_FILE(12);
typedef struct { u8 message; u8 course[4]; } Menu_8012BD2C;

/* Course menu to start line (step in byte 0xA): asks for a course (kept in byte 0xF) or quits to mode 2; fades,
 * places the player and the cones, resets gate count and time, shows the time limit for the rank, then shows the
 * time and limit windows and starts. */
void Small_obj32_act_start(u8 *actor) {
#define TALKING 0x8000000
    extern Menu_8012BD2C D_801378BC[];
    M2C_UNK Cd_xa_play(M2C_UNK);

    switch (actor[0xA]) {
    case 0:
        MojiTaskExec2(0, D_801378BC[(s8)actor[0xE]].message);
        actor[0xA]++;
        break;
    case 1:
        if (!(*(s32 *)Moji_flag & TALKING)) {
            u8 course = D_801378BC[(s8)actor[0xE]].course[*(s32 *)Moji_flag & 0xFF];

            if (course == 0xFF) {
                actor[9] = 0;
                actor[0xA] = 0;
                actor[8]++;
            } else {
                actor[0xF] = course;
                Screen_fade_start(9);
                actor[0xA]++;
            }
        }
        break;
    case 2:
        if (Screen_fade_state == 0) {
            Obj_work_flag_change(0x18, 0x80);
            Small_obj32_player_place(actor);
            actor[0xA]++;
        }
        break;
    case 3:
        Screen_fade_start(1);
        Small_obj32_course_spawn(actor);
        actor[0xC] = 0;
        *(s32 *)(actor + 0x48) = 0;
        actor[0xD] = 0;
        actor[0xA]++;
        break;
    case 4:
        if (Screen_fade_state == 0 && Sound_fade_bits == 0) {
            s32 course;
            s32 message;

            course = (s8)actor[0xF];
            message = D_800C1BA0[course].state + 0x4E;
            MojiTaskExec2(0, course * 4 + message);
            Sound_fade_request(0x10);
            actor[0xA]++;
        }
        break;
    case 5:
        if (!(*(s32 *)Moji_flag & TALKING) && Sound_fade_bits == 0) {
            s32 course;
            s32 message;

            Pl_control_return(&Player_work);
            MojiTaskExec2(2, 0x39);
            course = (s8)actor[0xF];
            message = D_800C1BA0[course].state + 0x64;
            MojiTaskExec2(3, course * 4 + message);
            Cd_xa_play(0x2001000D);
            actor[0xA] = 0;
            actor[9]++;
        }
        break;
    }
#undef TALKING
}

extern u8 D_80138018;
#include "stage_limits_8012bf74.h"
extern Limits8012BF74 D_801379EC[];
u8 Small_obj32_gate_check(u8 *run);
void Moji_task_kill(s32);

/* The race: counts the time (word at 0x48) except while the clock is stopped (byte 0xD) and tests the gates. A
 * wrong gate, passing the time limit or finishing goes to the result action with the result picked in byte 0xA:
 * 0 off course, 1 time up, 2 to 5 finished (new record or not; first rank A win or not). */
void Small_obj32_act_race(u8 *race) {
    if (*(s8 *)(race + 0xD) == 0) {
        *(s32 *)(race + 0x48) += 1;
    } else {
        if (*(s8 *)(race + 0xD) % 7 == 0) {
            Sound_call2(0x169, (s16 *)&Player_pos);
        }
        race[0xD]--;
    }
    switch (Small_obj32_gate_check(race)) {
    case 1:
        race[0xA] = 0;
        race[9]++;
        break;
    case 2:
        Sound_call2(0x16A, (s16 *)&Player_pos);
        D_80138018 = Small_obj32_best_time_insert(race);
        race[9]++;
        if (D_80138018 != 0) {
            if (D_800C1BA0[*(s8 *)(race + 0xF)].state == 3 && Sce_flag_test(*(s8 *)(race + 0xF) + 0x201) == 0) {
                race[0xA] = 3;
            } else {
                race[0xA] = 2;
            }
        } else {
            if (D_800C1BA0[*(s8 *)(race + 0xF)].state == 3 && Sce_flag_test(*(s8 *)(race + 0xF) + 0x201) == 0) {
                race[0xA] = 5;
            } else {
                race[0xA] = 4;
            }
        }
        break;
    case 3:
        Sound_call2(0x167, (s16 *)&Player_pos);
    case 0:
        if (*(u32 *)(race + 0x48) >= D_801379EC[*(s8 *)(race + 0xF)].limit[D_800C1BA0[*(s8 *)(race + 0xF)].state]) {
            race[0xA] = 1;
            race[9]++;
        }
        break;
    }
    if (race[9] == 2) {
        Moji_task_kill(2);
        Moji_task_kill(3);
        Sound_fade_request(0x40);
    }
}

s32 Sound_seq_playing_check(s32);

/* Result: off the course. Shows message 0x32 and goes back to the course menu. */
void Small_obj32_result_off_course(u8 *work) {
    switch (work[0xB]) {
    case 0:
        if (Pl_control_take_try(&Player_work)) {
            MojiTaskExec2(0, 0x32);
            work[0xB]++;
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
void Small_obj32_result_time_up(u8 *work) {
    switch (work[0xB]) {
    case 0:
        if (Pl_control_take_try(&Player_work)) {
            MojiTaskExec2(0, 0x34);
            work[0xB]++;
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
void Small_obj32_result_win(u8 *race) {
    switch (race[0xB]) {
    case 0:
        if (Pl_control_take_try(&Player_work) != 0) {
            Small_obj32_prize_set(race);
            Sce_karma_add(7);
            MojiTaskExec2(0, 0x35);
            if ((u32)D_800C1BA0[*(s8 *)(race + 0xF)].state < 3) {
                D_800C1BA0[*(s8 *)(race + 0xF)].state++;
            }
            race[0xB]++;
        }
        break;
    case 1:
        if (D_80138018 < 3) {
            if (!(*(s32 *)&Moji_flag & 0x8000000)) {
                Text_arg_index_set(*(s8 *)(race + 0xF) * 3 + D_80138018);
                MojiTaskExec2(0, 2);
                race[0xB]++;
            }
        } else {
            race[0xB] = 3;
        }
        break;
    case 2:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            MojiTaskExec2(0, *(s8 *)(race + 0xF) + 3);
            race[0xB]++;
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
extern W6Item8012C830 D_80137A0C[];
void Text_arg_item_set(u8);

/* Result: first win at rank A, no new record. Gives the course's prize item and sets its flag (0x201 + course),
 * adds karma, asks a name if the time made the best three, shows the best times and goes back to the menu. */
void Small_obj32_result_item(u8 *race) {
    switch (race[0xB]) {
    case 0:
        if (Pl_control_take_try(&Player_work)) {
            Sce_flag_on(*(s8 *)(race + 0xF) + 0x201);
            Text_arg_item_set(D_80137A0C[*(s8 *)(race + 0xF)].sound);
            Sce_karma_add(7);
            MojiTaskExec2(0, 0x36);
            race[0xB]++;
        }
        break;
    case 1:
        if (D_80138018 < 3) {
            if (!(*(u32 *)Moji_flag & 0x8000000)) {
                Text_arg_index_set(*(s8 *)(race + 0xF) * 3 + D_80138018);
                MojiTaskExec2(0, 2);
                race[0xB]++;
            }
        } else {
            race[0xB] = 3;
        }
        break;
    case 2:
        if (!(*(u32 *)Moji_flag & 0x8000000)) {
            MojiTaskExec2(0, *(s8 *)(race + 0xF) + 3);
            race[0xB]++;
        }
        break;
    case 3:
        if (!(*(u32 *)Moji_flag & 0x8000000) && !Sound_seq_playing_check(0)) {
            Sce_flag_on(*(s8 *)(race + 0xF) + 0x201);
            Small_obj32_menu_return(race);
        }
        break;
    }
}

/* Result: new record for prize money. Pays, adds karma, raises the course's rank (up to 3), asks a name, shows
 * the best times and goes back to the menu. */
void Small_obj32_result_record(u8 *race) {
    switch (race[0xB]) {
    case 0:
        if (Pl_control_take_try(&Player_work) != 0) {
            Small_obj32_prize_set(race);
            Sce_karma_add(7);
            MojiTaskExec2(0, 0x37);
            if ((u32)D_800C1BA0[*(s8 *)(race + 0xF)].state < 3) {
                D_800C1BA0[*(s8 *)(race + 0xF)].state++;
            }
            race[0xB]++;
        }
        break;
    case 1:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            Text_arg_index_set(*(s8 *)(race + 0xF) * 3 + D_80138018);
            MojiTaskExec2(0, 2);
            race[0xB]++;
        }
        break;
    case 2:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            MojiTaskExec2(0, *(s8 *)(race + 0xF) + 3);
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

/* Result: first win at rank A with a new record. Sets the course's flag and gives its prize item, adds karma,
 * asks a name, shows the best times and goes back to the menu. */
void Small_obj32_result_record_item(u8 *race) {
    switch (race[0xB]) {
    case 0:
        if (Pl_control_take_try(&Player_work)) {
            Sce_flag_on((s8)race[0xF] + 0x201);
            Text_arg_item_set(D_80137A0C[(s8)race[0xF]].sound);
            Sce_karma_add(7);
            MojiTaskExec2(0, 0x4D);
            race[0xB]++;
        }
        break;
    case 1:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            Text_arg_index_set((s8)race[0xF] * 3 + D_80138018);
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
void Small_obj32_act_result(u8 *work) {
    Small_obj32_result_step_tbl[work[0xa]](work);
}

M2C_UNK Text_arg_time_set(s32);
extern s32 (*Small_obj32_act_tbl[])();

/* Play mode: runs the action, then hands the run time to the message system for the time display. */
void Small_obj32_play(void *race) {
    Small_obj32_act_tbl[M2C_FIELD(race, u8 *, 9)]();
    Text_arg_time_set(M2C_FIELD(race, s32 *, 0x48));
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
            D_800AD146 = 0x7F;
            Sce_flag_off(0x7E0);
            Sce_flag_off(0x200);
            D_800C1B88 = 1;
            Pl_control_return(&Player_work);
            Small_obj_free(race);
        }
        break;
    }
}

#include "stage_vec_8012cba8.h"
extern Vec8012CBA8 D_800B51DC;
extern void (*Small_obj32_mode_tbl[])(u8 *);

/* The controller of the timed street race. Runs its mode, then copies the player's position at record offset
 * 0x2C onto itself. */
void Small_obj32_main(u8 *race) {
    Small_obj32_mode_tbl[race[8]](race);
    *(Vec8012CBA8 *)(race + 0x14) = D_800B51DC;
}

extern void (*Effect0B_move_tbl[])();
extern void (*Effect0B_emit_tbl[])();

/* Effect 0x0B: byte 0xD says which table is used by variant (byte 3): 0 is an emitter, not
 * drawn; otherwise it is one of the drawn particles that an emitter made. */
void Effect0B_main(u8 *work) {
    void (*handler)();

    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        handler = Effect0B_emit_tbl[work[3]];
    } else {
        handler = Effect0B_move_tbl[work[3]];
    }
    handler();
}

/* Variant 0 emitter: while its counter (byte 9) is a multiple of 4 it adds a small particle
 * each frame; the counter goes up on about half the frames and the emitter frees itself at 7. */
void Effect0B_var0_emit(u8 *emitter) {
    u8 *particle;

    if (emitter[9] < 7) {
        if (!(emitter[9] & 3)) {
            particle = Effect_alloc();
            if (particle != NULL) {
                particle[0] = 3;
                particle[2] = emitter[2];
                particle[3] = emitter[3];
                particle[0xC] = emitter[0xC];
                particle[0xD] = 1;
                particle[0xE] = 8;
                M2C_FIELD(particle, u16 *, 0x20) = M2C_FIELD(emitter, u16 *, 0x20);
                M2C_FIELD(particle, u16 *, 0x1C) = M2C_FIELD(emitter, u16 *, 0x1C);
                M2C_FIELD(particle, u16 *, 0x1E) = M2C_FIELD(emitter, u16 *, 0x1E);
                M2C_FIELD(particle, s32 *, 0x14) = 0x3D48004E;
                M2C_FIELD(particle, s32 *, 0x18) = 0x2E404040;
                particle[0x22] = 0x20;
                particle[0x23] = 0;
                M2C_FIELD(particle, s16 *, 0x24) = (rand() & 1) + 1;
            }
        }
        emitter[9] += rand() & 1;
    } else {
        Effect_free(emitter);
    }
}

s32 Effect_free(void *);

/* Variant 0 particle: while life (byte 0xE) lasts it rises 1 to 3 units, drifts in x and z,
 * grows every other frame and darkens. Byte 0x22 is the u of its picture: every third frame it
 * moves to the next 32 wide picture, up to u 0x80. Then it frees itself. */
void Effect0B_var0_move(u8 *particle) {
    if ((s8)particle[0xE] > 0) {
        if ((s8)particle[0xE] % 3 == 0) {
            if (particle[0x22] < 0x80) {
                particle[0x22] += 0x20;
            }
        }
        M2C_FIELD(particle, u16 *, 0x1C) += rand() & 1;
        M2C_FIELD(particle, u16 *, 0x20) += rand() & 1;
        if (!(particle[0xE] & 1)) {
            M2C_FIELD(particle, u16 *, 0x1E) = (u16)(M2C_FIELD(particle, u16 *, 0x1E) - 2) - (rand() & 1);
        } else {
            M2C_FIELD(particle, u16 *, 0x1E) = (u16)(M2C_FIELD(particle, u16 *, 0x1E) - 1) - (rand() & 1);
        }
        if (!(particle[0xE] & 1)) {
            M2C_FIELD(particle, u16 *, 0x24) += 1;
        }
        M2C_FIELD(particle, s32 *, 0x18) += 0xFFFDFDFE;
        particle[0xE]--;
    } else {
        Effect_free(particle);
    }
}

/* Variant 1 emitter: while its counter (byte 9) is a multiple of 16 it adds a particle a few
 * units off its position each frame; the counter rises by 0 to 3 and it frees itself at 0x30. */
void Effect0B_var1_emit(u8 *emitter) {
    u8 *particle;

    if (emitter[9] < 0x30) {
        if (!(emitter[9] & 0xF)) {
            particle = Effect_alloc();
            if (particle != NULL) {
                particle[0] = 3;
                particle[2] = emitter[2];
                particle[3] = emitter[3];
                particle[0xC] = emitter[0xC];
                particle[0xD] = 1;
                particle[0xE] = 0x10;
                *(s16 *)(particle + 0x20) = *(u16 *)(emitter + 0x20) + (rand() & 3);
                *(s16 *)(particle + 0x1C) = *(u16 *)(emitter + 0x1C) + (rand() & 3);
                *(s16 *)(particle + 0x1E) = *(u16 *)(emitter + 0x1E) + (rand() & 3);
                *(s32 *)(particle + 0x14) = 0x3D48004E;
                *(s32 *)(particle + 0x18) = 0x2E404040;
                particle[0x22] = 0x20;
                particle[0x23] = 0;
                *(s16 *)(particle + 0x24) = (rand() & 1) + 2;
            }
        }
        emitter[9] += rand() & 3;
    } else {
        Effect_free(emitter);
    }
}

/* Variant 1 particle: as the variant 0 one (rise, drift, grow, darken, free at the end of its
 * life) but it moves to the next picture (u in byte 0x22) only every sixth frame. */
void Effect0B_var1_move(void *particle) {
#define work ((u8 *)particle)

    if (*(s8 *)&work[0xE] > 0) {
        if (*(s8 *)&work[0xE] % 6 == 0) {
            if (work[0x22] < 0x80) {
                work[0x22] += 0x20;
            }
        }
        *(u16 *)(work + 0x1C) += ((s32 (*)(void))rand)() & 1;
        *(u16 *)(work + 0x20) += ((s32 (*)(void))rand)() & 1;
        if (!(work[0xE] & 1)) {
            *(u16 *)(work + 0x1E) = (u16)(*(u16 *)(work + 0x1E) - 2) - (((s32 (*)(void))rand)() & 1);
        } else {
            *(u16 *)(work + 0x1E) = (u16)(*(u16 *)(work + 0x1E) - 1) - (((s32 (*)(void))rand)() & 1);
        }
        if (!(work[0xE] & 1)) {
            *(u16 *)(work + 0x24) += 1;
        }
        *(s32 *)(work + 0x18) += 0xFFFDFDFE;
        work[0xE]--;
    } else {
        ((void (*)(void *))Effect_free)(work);
    }
}
#undef work

/* Variant 2 emitter: while byte 0xF is 1 it adds large particles, up to 0x7F units off down x
 * and z, while its counter is a multiple of 8 (it rises by 0 to 3 a frame). It never frees
 * itself here. */
void Effect0B_var2_emit(u8 *emitter) {
    u8 *particle;

    if (*(s8 *)(emitter + 0xF) == 1) {
        if (!(emitter[9] & 7)) {
            particle = Effect_alloc();
            if (particle != NULL) {
                particle[0] = 3;
                particle[2] = emitter[2];
                particle[3] = emitter[3];
                particle[0xC] = emitter[0xC];
                particle[0xD] = 1;
                particle[0xE] = 0x40 - (rand() & 0xF);
                particle[0xF] = emitter[0xF];
                *(u16 *)(particle + 0x1C) = *(u16 *)(emitter + 0x1C) - (rand() & 0x7F);
                *(u16 *)(particle + 0x20) = *(u16 *)(emitter + 0x20) - (rand() & 0x7F);
                *(u16 *)(particle + 0x1E) = *(u16 *)(emitter + 0x1E);
                *(s32 *)(particle + 0x14) = 0x3D48004E;
                *(s32 *)(particle + 0x18) = 0x2E404040;
                particle[0x22] = 0x20;
                particle[0x23] = 0;
                *(s16 *)(particle + 0x24) = (rand() & 0x3F) + 0xDC;
            }
        }
        emitter[9] += rand() & 3;
    }
}

/* Variant 2 particle: rises 10 to 17 units a frame, drifts down x and z, grows and darkens;
 * frees itself when its life (byte 0xE) runs out. */
void Effect0B_var2_move(u8 *particle) {
    s32 r;
    u16 y;

    if (M2C_FIELD(particle, s8 *, 0xE) > 0) {
        M2C_FIELD(particle, u16 *, 0x1C) -= rand() & 7;
        M2C_FIELD(particle, u16 *, 0x20) -= rand() & 7;
        r = rand() & 7;
        y = M2C_FIELD(particle, u16 *, 0x1E) - 0xA;
        M2C_FIELD(particle, u16 *, 0x1E) = y - r;
        particle[0xE]--;
        M2C_FIELD(particle, u16 *, 0x24) += 2;
        M2C_FIELD(particle, s32 *, 0x18) += 0xFFFEFEFF;
    } else {
        Effect_free(particle);
    }
}

/* Variant 3 emitter: like the variant 0 one, but its particles are large, spread up to 0x3F
 * units and take their life and rising speed from the emitter's bytes 0xE and 0xF. */
void Effect0B_var3_emit(u8 *emitter) {
    u8 *particle;

    if (emitter[9] < 7) {
        if (!(emitter[9] & 3)) {
            particle = (u8 *)Effect_alloc();
            if (particle != NULL) {
                particle[0] = 3;
                particle[2] = emitter[2];
                particle[3] = emitter[3];
                particle[0xC] = emitter[0xC];
                particle[0xD] = 1;
                particle[0xE] = emitter[0xE] - (rand() & 0xF);
                particle[0xF] = emitter[0xF];
                M2C_FIELD(particle, u16 *, 0x1C) = M2C_FIELD(emitter, u16 *, 0x1C) - (rand() & 0x3F);
                M2C_FIELD(particle, u16 *, 0x20) = M2C_FIELD(emitter, u16 *, 0x20) - (rand() & 0x3F);
                M2C_FIELD(particle, u16 *, 0x1E) = M2C_FIELD(emitter, u16 *, 0x1E);
                M2C_FIELD(particle, s32 *, 0x14) = 0x3D48004E;
                M2C_FIELD(particle, s32 *, 0x18) = 0x2E404040;
                particle[0x22] = 0x20;
                particle[0x23] = 0;
                M2C_FIELD(particle, s16 *, 0x24) = (rand() & 0x1F) + 0xA0;
            }
        }
        emitter[9] += rand() & 1;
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

