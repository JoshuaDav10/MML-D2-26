#include "common.h"
#include "stage_actor_update.h"
#include "stage_channel_pair.h"
#include "stage_wide_face_anim.h"
#include "stage_thrown_object.h"
#include "stage_projectile.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*Scene25_step_tbl[])(u8 *);
extern void (*Scene28_step_tbl[])(u8 *);
extern void (*Small_obj00_mode_tbl[])(u8 *);
extern void (*Small_obj16_mode_tbl[])(u8 *);
extern void (*D_801154E0[])(u8 *);
extern void (*D_80115500[])(u8 *);
extern void (*D_80115524[])(u8 *);
extern void (*D_80115530[])(u8 *);
extern void (*D_80115544[])(u8 *);
extern void (*Effect0F_mode_tbl[])(u8 *);
extern void (*Effect17_mode_tbl[])(u8 *);
extern void (*Effect18_mode_tbl[])(u8 *);
extern void (*D_80115B98[])(u8 *);
extern void (*Actor3D_mode_tbl[])(u8 *);
extern void (*D_80115C10[])(u8 *);
extern void (*Big_actor17_mode_tbl[])(u8 *);
extern void (*D_80115E10[])(u8 *);
extern void (*Shot09_mode_tbl[])(u8 *);
extern void (*Shot28_mode_tbl[])(u8 *);
extern void (*Eve_work04_mode_tbl[])(u8 *);
extern void (*Eve_work0E_mode_tbl[])(u8 *);
extern void (*Eve_work17_mode_tbl[])(u8 *);
extern void (*Eve_work17_act_tbl[])(u8 *);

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

#include "stage_title_picture.h"
extern s8 Player_weapon_mode[];
extern s8 Game_area_no;
extern s8 Area_change_pos_from_list;
extern StagePicture Map_area_grids[];
extern s32 Stage_area_map_tbl[];
extern s32 Stage_obj_list_tbl[];
extern s32 D_80114E70[];
extern u8 D_80114E84[][40];
extern u8 D_80114F4C[][8];
extern s32 D_80114F7C[];
M2C_UNK Obj_list_create();
M2C_UNK Area_look_load();
M2C_UNK Area_map_set();
M2C_UNK St14_exit_locks_set();

/* Sets up the area that is entered: the map grid's box and cells, the area's object list, the block
   looks, the on-screen map and the exit locks. Also sets Player_weapon_mode to 1. */
void Stage_area_enter(void) {
    PictureScratch *scratch = (PictureScratch *)0x1F800040;
    u8 width;
    u8 height;
    u8 u;
    u8 v;
    s8 *stage = &Game_area_no;
    u32 image;
    u32 address = 0x8015C000;
    s32 handle;

    width = Map_area_grids[*stage].width;
    scratch->width = width;
    height = Map_area_grids[*stage].height;
    scratch->height = height;
    u = Map_area_grids[*stage].u;
    scratch->u0 = u;
    v = Map_area_grids[*stage].v;
    scratch->u1 = width + u;
    scratch->v0 = v;
    scratch->v1 = height + v;
    image = Map_area_grids[*stage].image;
    Player_weapon_mode[0] = 1;
    handle = Stage_obj_list_tbl[*stage];
    scratch->address = address;
    scratch->image = image;
    scratch->data = D_80114E70[*stage];
    Obj_list_create(handle, Area_change_pos_from_list);
    Area_look_load(D_80114F4C[D_80114F7C[*stage]], D_80114E84[*stage]);
    Area_map_set(Stage_area_map_tbl[*stage]);
    St14_exit_locks_set();
}

extern s8 Game_story_phase;
extern s32 St14_exit_lock_tbl;
extern s32 Sce_area_step;
extern u8 St14_exit_lock_state_tbl[];

/* Sets the exit locks from the row of eight states for the story phase and puts the area routine back
   at step 0. */
M2C_UNK St14_exit_locks_set(void) {
    Sce_exit_lock_set_list(&St14_exit_lock_tbl, Game_story_phase * 8 + St14_exit_lock_state_tbl);
    Sce_area_step = 0;
}

extern s8 Game_story_phase;
extern s8 Game_area_no;
extern u8 Sce_area_work[];
extern void (**D_80114FB8[])(void *);
/* Runs the area's own routine, picked by story phase and then area, on the area
   routine's work record. */
void Stage_event_check(void) {
    D_80114FB8[Game_story_phase][Game_area_no](&Sce_area_work);
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_event_start(M2C_UNK);
extern s16 D_800C1CA4;

/* Area routine with nothing of its own: on its first frame clears word 8 of the stage's
   notes (D_800C1CA4), then starts scene 0 while story flag 0x7B0 is set. */
void St14_area0_run(void *work) {
    u8 step;

    step = M2C_FIELD(work, u8 *, 4);
    switch (step) {                              /* irregular */
    case 0:
        D_800C1CA4 = 0;
        M2C_FIELD(work, u8 *, 4) = (u8) (M2C_FIELD(work, u8 *, 4) + 1);
        return;
    case 1:
        if (Sce_flag_test(0x7B0) != 0) {
            Sce_event_start(0);
        }
        return;
    }
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_event_start(M2C_UNK);

/* Area routine of an area with nothing of its own: starts scene 0 while story flag
 * 0x7B0 is set, which the exit code does when a flagged exit is taken. */
void func_801004B4(void) {
    if (Sce_flag_test(0x7B0) != 0) {
        Sce_event_start(0);
    }
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_event_start(M2C_UNK);

/* Area routine of an area with nothing of its own: starts scene 0 while story flag
 * 0x7B0 is set, which the exit code does when a flagged exit is taken. */
void func_801004E4(void) {
    if (Sce_flag_test(0x7B0) != 0) {
        Sce_event_start(0);
    }
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_event_start(M2C_UNK);

/* Area routine with nothing of its own: on its first frame clears word 8 of the stage's
   notes (D_800C1CA4), then starts scene 0 while story flag 0x7B0 is set. */
void St14_area3_run(void *work) {
    u8 step;

    step = M2C_FIELD(work, u8 *, 4);
    switch (step) {                              /* irregular */
    case 0:
        D_800C1CA4 = 0;
        M2C_FIELD(work, u8 *, 4) = (u8) (M2C_FIELD(work, u8 *, 4) + 1);
        return;
    case 1:
        if (Sce_flag_test(0x7B0) != 0) {
            Sce_event_start(0);
        }
        return;
    }
}

#include "stage_cell_box.h"
s32 St14_player_cell_check(CellBox *);
extern s32 D_80114FF8;
extern s32 St14_exit_lock_tbl;
extern s32 D_80115064;
extern s32 D_8011506C;
extern s32 D_80115074;
M2C_UNK MojiTaskExec2(M2C_UNK, M2C_UNK);
M2C_UNK Sce_flag_on(M2C_UNK);
M2C_UNK Sce_exit_lock_set_list();
M2C_UNK Sce_actor_spawn();

/* Area routine; byte 4 is the step. Starts scene 0 while story flag 0x7B0 is set. Else, unless flag
   0x50 is already set: spawns a scene actor, starts scene 0x25 on flag 0x27, and when the player enters
   a box of map cells sets flag 0x41, starts scene 0x28 and locks three exits. Once flag 0x50 is set it
   shows a message and unlocks them. */
void St14_area4_run(u8 *work) {
    if (Sce_flag_test(0x7B0)) {
        Sce_event_start(0);
        return;
    }
    switch (work[4]) {
    case 0:
        if (!Sce_flag_test(0x50)) {
            Sce_actor_spawn(&D_80115074);
            work[4]++;
        } else {
            work[4] = 0xFF;
        }
        break;
    case 1:
        if (Sce_flag_test(0x27)) {
            Sce_event_start(0x25);
            work[4]++;
        }
        break;
    case 2:
        if (St14_player_cell_check((CellBox *)&D_80114FF8)) {
            Sce_flag_on(0x41);
            Sce_event_start(0x28);
            Sce_exit_lock_set_list(&St14_exit_lock_tbl, &D_80115064);
            work[4]++;
        }
        break;
    case 3:
        if (Sce_flag_test(0x50)) {
            MojiTaskExec2(4, 0x10);
            Sce_exit_lock_set_list(&St14_exit_lock_tbl, &D_8011506C);
            work[4] = 0xFF;
        }
        break;
    case 0xFF:
        break;
    }
}

extern u16 Player_pos;
extern u16 Player_pos_z;

/* 1 when the player's map cell (0x200 units a side) lies in the box: first cell x and z, then
   width and depth in cells. */
s32 St14_player_cell_check(CellBox *box) {
    if (((u16)((s8)((s16)Player_pos >> 9) - (s8)box->x) < (u16)box->dx) &&
        ((u16)((s8)((s16)Player_pos_z >> 9) - (s8)box->z) < (u16)box->dz)) {
        return 1;
    } else {
        return 0;
    }
}

/* Scene 0x25: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene25_main(u8 *scene) {
    Scene25_step_tbl[scene[0x4]](scene);
}

extern u8 Sound_fade_bits;
extern s16 Screen_fade_state;
extern void *Sce_camera_script;
extern u8 Scene25_actor_entry[][0x14];
extern u8 Scene25_load_camera_script[];
extern u8 Scene25_camera_script[];
extern u8 Scene25_load_cue_tbl[];
extern u8 Scene25_cue_tbl[];
extern M2C_UNK Player_work;
M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);
void Screen_fade_start();
M2C_UNK Sound_fade_request(M2C_UNK);
s32 Sce_skip_check();
void Sce_camera_move();
void Sce_cue_update();
s32 Pl_control_take_try(void *);
void Cd_xa_play();
s32 Cd_reading_check();
void Sce_camera_start();
void Sce_cue_reset();

/* Scene 0x25 step 0: once the player can be held, starts a first camera script with two actors and
   asks for XA clip 0x2001000C; when the drive is reading it sets the second camera script and cue list.
   The skip button sets bit 0 of byte 0xA. */
void Scene25_cue_start(void *arg) {
    u8 *scene = arg;

    switch (scene[5]) {
    case 0:
        if (((s32 (*)(void *))Pl_control_take_try)((void *)&Player_work) != 0) {
            ((void (*)(s32))Sound_fade_request)(0x10);
            scene[5]++;
        }
        break;
    case 1:
        if (*(u8 *)&Sound_fade_bits == 0) {
            *(u8 *)&Player_work &= 0xFC;
            ((void (*)(s32, s32))Obj_work_flag_change)(0x56, 5);
            ((void (*)(s32, s32))Obj_work_flag_change)(0x28, 0x80);
            ((void (*)(s32, s32, s32))Sce_camera_start)(0, 0, 0);
            scene[0xA] = 2;
            *(s32 *)(scene + 0xC) = 0;
            *(void **)&Sce_camera_script = Scene25_load_camera_script;
            *(void **)(scene + 0xA4) = Scene25_load_cue_tbl;
            ((void (*)(void *))Sce_actor_spawn)(&Scene25_actor_entry[0]);
            ((void (*)(void *))Sce_actor_spawn)(&Scene25_actor_entry[1]);
            ((void (*)(void))Sce_camera_move)();
            ((void (*)(void))Sce_cue_update)();
            scene[5]++;
        }
        break;
    case 2:
        if (*(s16 *)&Screen_fade_state == 0) {
            scene[5]++;
        }
        ((void (*)(void))Sce_camera_move)();
        ((void (*)(void))Sce_cue_update)();
        break;
    case 3:
        ((void (*)(s32))Cd_xa_play)(0x2001000C);
        ((void (*)(s32))Screen_fade_start)(1);
        ((void (*)(void))Sce_camera_move)();
        ((void (*)(void))Sce_cue_update)();
        scene[5]++;
        break;
    case 4:
        if (((s32 (*)(void))Cd_reading_check)() != 0 && *(s16 *)&Screen_fade_state == 0) {
            ((void (*)(void))Sce_cue_reset)();
            *(void **)&Sce_camera_script = Scene25_camera_script;
            *(void **)(scene + 0xA4) = Scene25_cue_tbl;
            scene[5] = 0;
            scene[0xA] &= 3;
            scene[4]++;
        }
        ((void (*)(void))Sce_camera_move)();
        ((void (*)(void))Sce_cue_update)();
        break;
    }
    if (((s32 (*)(void))Sce_skip_check)() != 0) {
        scene[0xA] |= 1;
    }
}

#include "types.h"
void Screen_fade_start();
s32 Sce_skip_check();
void Sce_camera_move();
void Sce_cue_update();

/* Scene 0x25 step 1: runs the current cue routine until the cue list ends (shot 0xFF), byte 0xA
   becomes 3 or the scene is skipped; then removes the slot 1 actor where asked, starts a fade and
   moves on. */
void Scene25_cue_run(u8 *scene) {
    if (scene[8] == 0xFF) {
        Screen_fade_start(0xa);
        scene[5] = 0;
        scene[4]++;
    } else {
        (*(void (**)(u8 *))(*(u8 **)(scene + 0xA4) + 4))(scene);
        if (scene[0xA] == 3) {
            (*(u8 **)(scene + 0x28))[8] = 2;
            Screen_fade_start(8);
            scene[5] = 0;
            scene[4]++;
        } else if (Sce_skip_check()) {
            if (scene[0xA] & 2) {
                (*(u8 **)(scene + 0x28))[8] = 2;
            }
            Screen_fade_start(8);
            scene[5] = 0;
            scene[4]++;
        }
    }
    Sce_camera_move();
    Sce_cue_update();
}

extern s16 Screen_fade_state;
extern s8 Camera_mode;
extern M2C_UNK Player_work;
M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);
M2C_UNK Cd_xa_control(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Sce_karma_add(M2C_UNK);
M2C_UNK Draw_scale_1();
M2C_UNK Camera_reset();

/* Scene 0x25 step 2: with the fade over, frees the slot 0 big actor, gives back the camera and the
   player, sets story flag 0x529, adds entry 0xE to the deeds meter and ends the scene. */
void Scene25_end(u8 *scene) {
    if (Screen_fade_state == 0) {
        switch (scene[5]) {
        case 0:
            Big_actor_free(*(void **)(scene + 0x24));
            scene[5]++;
            break;
        case 1:
            Cd_xa_control(0, 1, 0);
            Draw_scale_1();
            Camera_mode = 1;
            Camera_reset();
            Pl_control_return(&Player_work);
            *(u8 *)&Player_work |= 3;
            scene[5]++;
            break;
        case 2:
            Obj_work_flag_change(0x56, 0xA);
            Sce_flag_on(0x529);
            Sce_karma_add(0xE);
            Sound_fade_request(0x20);
            scene[0] = 0;
            Screen_fade_start(2);
            break;
        }
    }
    if (scene[0xA]) {
        Sce_camera_move();
        Sce_cue_update();
    }
}

M2C_UNK Sound_call2(M2C_UNK, void *);

/* Cue routine of scene 0x25 shot 0 part 0: at set cue times gives the slot 0 actor actions 1, 2 and 3,
   removes the slot 1 actor, or plays a sound at the slot 0 actor. */
void Scene25_cue_0_0(u8 *actor) {
    u8 *child;

    switch (*(s32 *)(actor + 0x10)) {
    case 0x5:
        child = *(u8 **)(actor + 0x24);
        child[9] = 1;
        child[0xA] = 0;
        break;
    case 0x43:
        child = *(u8 **)(actor + 0x24);
        child[9] = 2;
        child[0xA] = 0;
        break;
    case 0x8D:
        child = *(u8 **)(actor + 0x24);
        child[9] = 3;
        child[0xA] = 0;
        break;
    case 0xCD:
        actor[0xA] &= 1;
        (*(u8 **)(actor + 0x28))[8] = 2;
        break;
    case 0x9:
    case 0x19:
    case 0x29:
    case 0x39:
    case 0x48:
    case 0x55:
        child = *(u8 **)(actor + 0x24);
        Sound_call2(0x90, child + 0x14);
        break;
    }
}

/* Does nothing. */
void func_80100C94(void) {
}

/* Cue routine: at frame 0x1E of the cue starts action 4 of the slot 0 actor. */
void Scene25_cue_0_2(void *scene) {
    void *big;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0x1E) {
        big = M2C_FIELD(scene, void **, 0x24);
        M2C_FIELD(big, s8 *, 9) = 4;
        M2C_FIELD(big, s8 *, 0xA) = 0;
    }
}

/* Scene 0x28: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene28_main(u8 *scene) {
    Scene28_step_tbl[scene[0x4]](scene);
}

RODATA_FILE(01);
/* Scene 0x28 step 0: once the player can be held, frees some of the other objects, spawns the scene actor,
   asks for XA clip 0x2000001B and, when the drive reads and the fade is over, sets the second camera
   script and cue list. */
void Scene28_cue_start(u8 *scene) {
    typedef struct { u8 bits; } PlayerFlags;
    extern u8 Sound_fade_bits;
    extern s16 Screen_fade_state;
    extern void *Sce_camera_script;
    extern M2C_UNK Scene28_actor_entry[];
    extern M2C_UNK Scene28_load_camera_script[];
    extern M2C_UNK Scene28_camera_script[];
    extern M2C_UNK Scene28_load_cue_tbl[];
    extern M2C_UNK Scene28_cue_tbl[];

    switch (scene[5]) {
    case 0:
        if (Pl_control_take_try(&Player_work) != 0) {
            scene[0xA] = 0x80;
            Sound_fade_request(0x10);
            scene[5]++;
        }
        break;
    case 1:
        if (Sound_fade_bits == 0) {
            ((PlayerFlags *)&Player_work)->bits &= 0xFC;
            Obj_work_flag_change(0x10, 0x80);
            Obj_work_flag_change(0x56, 5);
            Obj_work_flag_change(0x28, 0x80);
            Sce_camera_start(0, 0, 0);
            *(s32 *)(scene + 0xC) = 0;
            Sce_camera_script = Scene28_load_camera_script;
            *(M2C_UNK **)(scene + 0xA4) = Scene28_load_cue_tbl;
            Sce_actor_spawn(Scene28_actor_entry);
            Sce_camera_move();
            Sce_cue_update();
            scene[5]++;
        }
        break;
    case 2:
        if (Screen_fade_state == 0) {
            Cd_xa_play(0x2000001B);
            scene[5]++;
        }
        Sce_camera_move();
        Sce_cue_update();
        break;
    case 3:
        if (Cd_reading_check() != 0) {
            scene[5]++;
        }
        Sce_camera_move();
        Sce_cue_update();
        break;
    case 4:
        if (Screen_fade_state == 0) {
            Sce_cue_reset();
            Sce_camera_script = Scene28_camera_script;
            *(M2C_UNK **)(scene + 0xA4) = Scene28_cue_tbl;
            scene[5] = 0;
            scene[0xA] &= 1;
            scene[4]++;
        }
        Sce_camera_move();
        Sce_cue_update();
        break;
    }
    if (Sce_skip_check() != 0) {
        scene[0xA] |= 1;
    }
}

/* Scene 0x28 step 1: runs the current cue routine until the cue list ends (shot 0xFF), the skip
   button is pressed or byte 0xA is 1. */
void Scene28_cue_run(u8 *scene) {
    if (scene[8] == 0xFF) {
        scene[5] = 0;
        scene[4]++;
    } else {
        (*(void (**)(u8 *))(*(u8 **)(scene + 0xA4) + 4))(scene);
        if (Sce_skip_check() != 0 || scene[0xA] == 1) {
            scene[5] = 0;
            scene[4]++;
        }
    }
    Sce_camera_move();
    Sce_cue_update();
}

M2C_UNK Pl_control_return(M2C_UNK *);
M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Big_actor_free(void *);

/* Scene 0x28 step 2: stops the XA sound, frees the scene's big actor and spawns the big actor of
   kind 0x17 in its place, then gives back the player and the camera and ends the scene. */
void Scene28_end(u8 *scene) {
    Cd_xa_control(0, 1, 0);
    Obj_work_flag_change(0x56, 0xA);
    Big_actor_free(*(void **)(scene + 0x24));
    Big_actor17_spawn();
    Pl_control_return(&Player_work);
    *(u8 *)&Player_work |= 3;
    Draw_scale_1();
    Camera_mode = 1;
    Camera_reset();
    Sound_call(0x28, 0, 0);
    scene[0] = 0;
}

/* Cue routine of scene 0x28 shot 0 part 0: at cue times 0xEB, 0x14F and 0x163 changes the action and
   bytes 0xD and 0xE of the slot 0 actor. */
void Scene28_cue_0_0(void *scene) {
    s32 time;
    void *slot0;

    time = M2C_FIELD(scene, s32 *, 0x10);
    slot0 = M2C_FIELD(scene, void **, 0x24);
    switch (time) {                              /* irregular */
    case 0xEB:
        M2C_FIELD(slot0, s8 *, 9) = 1;
        M2C_FIELD(slot0, u8 *, 0xD) = 0U;
        M2C_FIELD(slot0, u8 *, 0xE) = 0U;
        return;
    case 0x14F:
        M2C_FIELD(slot0, u8 *, 0xD) = (u8) (M2C_FIELD(slot0, u8 *, 0xD) + 1);
        M2C_FIELD(slot0, u8 *, 0xE) = (u8) (M2C_FIELD(slot0, u8 *, 0xE) + 1);
        return;
    case 0x163:
        M2C_FIELD(slot0, s8 *, 9) = 2;
        M2C_FIELD(slot0, s8 *, 0xA) = 0;
        return;
    }
}

/* Does nothing. */
void func_801010A0(void) {
}

/* Cue routine of scene 0x28 shot 0 part 2: the slot 0 actor takes action 3 at cue time 0 and
   action 4 at cue time 100. */
void Scene28_cue_0_2(u8 *obj) {
    switch (*(s32 *)(obj + 0x10)) {
    case 0:
        obj = *(u8 **)(obj + 0x24);
        obj[9] = 3;
        obj[0xE] = 0;
        break;
    case 0x64:
        obj = *(u8 **)(obj + 0x24);
        obj[9] = 4;
        obj[0xD] = 0;
        break;
    }
}

void *Big_actor_alloc();
M2C_UNK Hud_bar_color_alloc(void *, M2C_UNK, M2C_UNK, M2C_UNK, s32);

/* Spawns big actor kind 0x17 at x -260, z -5600 and claims a life bar for it (type 0x51, colour
   0x7080). */
void Big_actor17_spawn(void) {
    void *obj;

    obj = Big_actor_alloc();
    if (obj != NULL) {
        M2C_FIELD(obj, s8 *, 0) = 1;
        M2C_FIELD(obj, s8 *, 2) = 0x17;
        M2C_FIELD(obj, s16 *, 0x14) = -0x104;
        M2C_FIELD(obj, s16 *, 0x16) = 0;
        M2C_FIELD(obj, s16 *, 0x18) = -0x15E0;
        M2C_FIELD(obj, s8 *, 4) = 0;
        M2C_FIELD(obj, s8 *, 3) = 0;
        M2C_FIELD(obj, s8 *, 0xC) = 0;
        M2C_FIELD(obj, s8 *, 0xD) = 0;
        M2C_FIELD(obj, s8 *, 0xE) = 0;
        M2C_FIELD(obj, s8 *, 0xF) = 0;
        M2C_FIELD(obj, s8 *, 8) = 0;
        M2C_FIELD(obj, s32 *, 0x1C) = (s32) (M2C_FIELD(obj, s16 *, 0x14) << 0x10);
        M2C_FIELD(obj, s32 *, 0x20) = (s32) (M2C_FIELD(obj, s16 *, 0x16) << 0x10);
        M2C_FIELD(obj, s32 *, 0x24) = (s32) (M2C_FIELD(obj, s16 *, 0x18) << 0x10);
        Hud_bar_color_alloc(obj, 0, 0, 0x51, 0x7080);
    }
}

/* Entry: runs the mode routine. */
void Small_obj00_main(u8 *obj) {
    Small_obj00_mode_tbl[obj[0x8]](obj);
}

RODATA_FILE(02);
extern s32 *Small_obj00_zone_tbl[];
extern s8 Small_obj00_watch_list;
extern u8 D_80116261;

/* Set-up of the object that loads and unloads things by zone of the map: takes this stage and
   area's zone list, empties the watched list, clears one story flag that depends on the stage,
   and runs its first frame. */
void Small_obj00_init(u8 *obj) {
    /* The original reads the area number through its address, as an array element. */
    extern s8 Game_stage_no[];

    obj[0] = 1;
    M2C_FIELD(obj, s8 *, 0x1D) = -1;
    M2C_FIELD(obj, s8 *, 0x1C) = -1;
    M2C_FIELD(obj, s32 *, 0x14) = Small_obj00_zone_tbl[Game_stage_no[0]][Game_area_no];
    M2C_FIELD(obj, s32 *, 0x18) = 0;
    Small_obj00_watch_list = -1;
    D_80116261 = 0xFF;
    switch (Game_stage_no[0]) {
    case 0:
        Sce_flag_off(0x630);
        break;
    case 9:
        Sce_flag_off(0x610);
        break;
    case 14:
        Sce_flag_off(0x610);
        break;
    case 19:
        Sce_flag_off(0x620);
        break;
    case 20:
        Sce_flag_off(0x609);
        break;
    case 26:
        Sce_flag_off(0x605);
        break;
    case 29:
        Sce_flag_off(0x604);
        break;
    }
    obj[8] = 1;
    Small_obj00_play(obj);
}

extern s32 Shot_live_bits, Actor_live_bits, Small_obj_live_bits, Big_actor_live_bits;
extern s32 Small_obj00_big_actor_bits_prev, Small_obj00_actor_bits_prev, Small_obj00_shot_bits_prev, Small_obj00_small_obj_bits_prev;
s32 Obj_class_from_id(u8);

/* What an area switches on when a watched object is gone: one record per object. */
typedef struct {
    u8 pad0[0x14];
    s32 flag;
} AreaEvent_80111810;

/* One rectangle of the map, in grid squares. The list ends at start == -1. */
typedef struct {
    s16 start;
    s16 id;
    s8 left, top;
    u8 width, height;
    AreaEvent_80111810 *events;
} MapArea_80111810;

/* A watched object and the event record that belongs to it. The list ends at object == 0xFF. */
typedef struct {
    s8 event;
    u8 object;
} WatchedObject_80111810;

typedef void (*AreaHandler_80111810)(u8 *);

#define WATCHED_80111810 ((WatchedObject_80111810 *)&Small_obj00_watch_list)

/* Looks the watched object up and works out whether it has gone since the last
   look: `m` keeps the bits that were set then and are clear now, `n` is the
   object's bit number.
   The original worked on a few reused variables, one step per statement, and
   used one variable first for the earlier bits and then for the object. Each
   of those shows in the registers: written as one expression, or with a
   variable of its own for each value, the object pointer is copied out of v0
   too early and `m` and `n` land in other registers. */
#define LOOK_UP_80111810(now, before) \
    found = Obj_work_get(watch->object); \
    m = (now); \
    obj = (u8 *)(before); \
    m ^= (u32)obj; \
    m &= (u32)obj; \
    n = watch->object; \
    n &= 0x1F; \
    obj = found

/* The same test where the object itself is not needed. */
#define GONE_80111810(now, before) \
    m = ((now) ^ (before)) & (before); \
    n = watch->object & 0x1F

#define SWITCH_ON_80111810() Sce_flag_on(area->events[watch->event].flag)

/* Watches the zones. When the player steps into another zone, each listed object still there
   is removed (mode 2) and each one that has gone sets its record's story flag; then it goes to
   mode 2 to fill the new zone. In the current zone only the flags of gone objects are set. */
void Small_obj00_play(u8 *self) {
    u8 *self_bytes = self + 0x14;
    MapArea_80111810 *area;
    WatchedObject_80111810 *watch;
    s32 n; /* the player's column first, a bit number later: one variable in the original */
    u32 m;
    u8 *found;
    s32 z;
    u8 *obj;

    for (area = *(MapArea_80111810 **)(self + 0x14); area->start != -1; area++) {
        if (area->id != (s8)self_bytes[8]) {
            n = ((s16)Player_pos >> 9) - area->left;
            z = ((s16)Player_pos_z >> 9) - area->top;
            if ((u32)n < area->width && (u32)z < area->height) {
                if ((s8)self_bytes[8] != -1) {
                    for (watch = WATCHED_80111810; watch->object != 0xFF; watch++) {
                        switch (Obj_class_from_id(watch->object)) {
                        case 0x20:
                            LOOK_UP_80111810(Actor_live_bits, Small_obj00_actor_bits_prev);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_80111810();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_80111810 ***)0x1F800058)[obj[2]][obj[4]](obj);
                            }
                            break;
                        case 0x40:
                            LOOK_UP_80111810(Big_actor_live_bits, Small_obj00_big_actor_bits_prev);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_80111810();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_80111810 ***)0x1F80005C)[obj[2]][obj[4]](obj);
                            }
                            break;
                        case 0x60:
                            LOOK_UP_80111810(Shot_live_bits, Small_obj00_shot_bits_prev);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_80111810();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_80111810 **)0x1F800060)[obj[2]](obj);
                            }
                            break;
                        case 0xE0:
                            LOOK_UP_80111810(Small_obj_live_bits, Small_obj00_small_obj_bits_prev);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_80111810();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_80111810 **)0x1F80006C)[obj[2]](obj);
                            }
                            break;
                        }
                    }
                }
                *(MapArea_80111810 **)(self_bytes + 4) = area;
                self[8] = 2;
            }
        } else {
            for (watch = WATCHED_80111810; watch->object != 0xFF; watch++) {
                switch (Obj_class_from_id(watch->object)) {
                case 0x20:
                    GONE_80111810(Actor_live_bits, Small_obj00_actor_bits_prev);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_80111810();
                    }
                    break;
                case 0x40:
                    GONE_80111810(Big_actor_live_bits, Small_obj00_big_actor_bits_prev);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_80111810();
                    }
                    break;
                case 0x60:
                    GONE_80111810(Shot_live_bits, Small_obj00_shot_bits_prev);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_80111810();
                    }
                    break;
                case 0xE0:
                    GONE_80111810(Small_obj_live_bits, Small_obj00_small_obj_bits_prev);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_80111810();
                    }
                    break;
                }
            }
        }
    }
    Small_obj00_actor_bits_prev = Actor_live_bits;
    Small_obj00_big_actor_bits_prev = Big_actor_live_bits;
    Small_obj00_shot_bits_prev = Shot_live_bits;
    Small_obj00_small_obj_bits_prev = Small_obj_live_bits;
}

u8 *Actor_alloc();
u8 *Small_obj_alloc();

/* One thing an area creates when the player walks in. The list ends at id == -1. */
typedef struct {
    u8 id;
    u8 kind;
    u8 x2, x3, x4, x5, x6;
    u8 turn;
    s32 x8;
    ActorVector pos;
    s32 flag; /* the thing is not created once this scenario flag is set */
} AreaSpawn_80111CD0;

typedef struct {
    s16 start;
    s16 id;
    s8 left, top;
    u8 width, height;
    AreaSpawn_80111CD0 *spawns;
} MapArea_80111CD0;

typedef struct {
    s8 event;
    u8 object;
} WatchedObject_80111CD0;

#define BYTES_80111CD0 ((u8 *)obj)

/* Puts the new object where its record says, standing still and facing its turn. */
#define PLACE_80111CD0() \
    obj->fixed.x = obj->prevFixed.x = spawn->pos.x << 16; \
    obj->fixed.y = obj->prevFixed.y = spawn->pos.y << 16; \
    obj->fixed.z = obj->prevFixed.z = spawn->pos.z << 16; \
    obj->pos = obj->prevPos = spawn->pos; \
    obj->rot.x = obj->prevRot.x = 0; \
    obj->rot.y = obj->prevRot.y = spawn->turn << 4; \
    obj->rot.z = obj->prevRot.z = 0

/* Adds the new object to the watched list, with the number of its record. */
#define LIST_80111CD0() \
    watch->object = BYTES_80111CD0[1]; \
    watch->event = i; \
    watch++

/* Creates the things on the entered zone's list whose story flag is not set (actors, big
   actors, shots, small objects), notes each on the watched list, and goes back to mode 1. */
void Small_obj00_zone_spawn(u8 *self) {
    u8 *self_bytes = self + 0x14;
    s32 i = 0;
    MapArea_80111CD0 *area = *(MapArea_80111CD0 **)(self + 0x18);
    WatchedObject_80111CD0 *watch = (WatchedObject_80111CD0 *)&Small_obj00_watch_list;
    AreaSpawn_80111CD0 *spawn;
    UpdateActor *obj;

    for (spawn = area->spawns; (s8)spawn->id != -1; spawn++, i++) {
        if (Sce_flag_test(spawn->flag) == 0) {
            switch (spawn->kind) {
            case 0x20:
                obj = (UpdateActor *)Actor_alloc();
                if (obj != NULL) {
                    BYTES_80111CD0[0] = spawn->id;
                    BYTES_80111CD0[2] = spawn->x2;
                    BYTES_80111CD0[3] = spawn->x3;
                    BYTES_80111CD0[4] = spawn->x4;
                    BYTES_80111CD0[5] = spawn->x5;
                    *(s32 *)(BYTES_80111CD0 + 0xC) = spawn->x8;
                    PLACE_80111CD0();
                    LIST_80111CD0();
                }
                break;
            case 0x40:
                obj = (UpdateActor *)Big_actor_alloc();
                if (obj != NULL) {
                    BYTES_80111CD0[0] = spawn->id;
                    BYTES_80111CD0[2] = spawn->x2;
                    BYTES_80111CD0[3] = spawn->x3;
                    BYTES_80111CD0[4] = spawn->x4;
                    BYTES_80111CD0[5] = spawn->x5;
                    *(s32 *)(BYTES_80111CD0 + 0xC) = spawn->x8;
                    PLACE_80111CD0();
                    LIST_80111CD0();
                }
                break;
            case 0x60:
                obj = (UpdateActor *)Shot_alloc();
                if (obj != NULL) {
                    BYTES_80111CD0[0] = spawn->id;
                    BYTES_80111CD0[2] = spawn->x2;
                    BYTES_80111CD0[3] = spawn->x3;
                    *(s32 *)(BYTES_80111CD0 + 0xC) = spawn->x8;
                    PLACE_80111CD0();
                    LIST_80111CD0();
                }
                break;
            case 0xE0:
                obj = (UpdateActor *)Small_obj_alloc();
                if (obj != NULL) {
                    BYTES_80111CD0[0] = spawn->id;
                    BYTES_80111CD0[2] = spawn->x2;
                    BYTES_80111CD0[3] = spawn->x3;
                    *(s32 *)(BYTES_80111CD0 + 0xC) = spawn->x8;
                    *(ActorVector *)(BYTES_80111CD0 + 0x38) = spawn->pos;
                    *(s16 *)(BYTES_80111CD0 + 0x1C) = spawn->pos.x;
                    *(s16 *)(BYTES_80111CD0 + 0x1E) = spawn->pos.y;
                    *(s16 *)(BYTES_80111CD0 + 0x20) = spawn->pos.z;
                    LIST_80111CD0();
                }
                break;
            }
        }
    }
    watch->event = -1;
    watch->object = 0xFF;
    self_bytes[8] = area->id;
    self_bytes[9] = area->start;
    self[8] = 1;
}

/* Entry: runs the mode routine. */
void Small_obj16_main(u8 *obj) {
    Small_obj16_mode_tbl[obj[0x8]](obj);
}

#include "stage_part.h"
void Obj_model_set(u8 *, s32);
u8 *Small_obj_alloc();
extern u8 *Small_obj16_effects[];

/* First frame: variant 0 also makes seven effects of kind 0x18 owned by this object. Makes a
   second object of the same kind as variant 1, already in mode 1, at the same place. */
void Small_obj16_init(u8 *actor) {
    u32 i;
    u8 *effect;
    u8 *second;
    u8 kind;

    actor[0] |= 6;
    Obj_model_set(actor, (s32)(actor + 3));
    *(s32 *)(actor + 0x40) = 0x02808080;
    *(s32 *)(actor + 0x4C) = 0;
    if (actor[3] == 0) {
        for (i = 0; i < 7; i++) {
            effect = Effect_alloc();
            if (effect != 0) {
                Small_obj16_effects[i] = effect;
                effect[0] = 1;
                effect[2] = 0x18;
                effect[3] = 0;
                effect[0xC] = actor[1];
            }
        }
    }
    second = Small_obj_alloc();
    if (second != 0) {
        second[0] = actor[0];
        kind = actor[2];
        second[3] = 1;
        second[0xC] = 0;
        second[0xD] = 0;
        second[0xE] = 0;
        second[0xF] = 0;
        second[2] = kind;
        *(u16 *)(second + 0x38) = *(u16 *)(actor + 0x38);
        *(u16 *)(second + 0x3A) = *(u16 *)(actor + 0x3A);
        *(u16 *)(second + 0x3C) = *(u16 *)(actor + 0x3C);
        Obj_model_set(second, (s32)(second + 3));
        *(s32 *)(second + 0x40) = 0x2C808080;
        *(s32 *)(second + 0x4C) = 0;
        second[8]++;
        *(u8 **)(actor + 0x48) = second;
        actor[0xD]++;
    }
    actor[8]++;
}

M2C_UNK RotMatrixY(s32, s32);
M2C_UNK ScaleMatrix(s32, M2C_UNK *);
extern M2C_UNK Small_obj16_scale;

/* One frame: turns about the vertical by 0x20 and builds the matrix at 0x18 at a reduced
   scale. */
void Small_obj16_play(void *actor) {
    s32 matrix;

    matrix = actor + 0x18;
    M2C_FIELD(actor, s32 *, 0x1C) = 0;
    M2C_FIELD(actor, s32 *, 0x24) = 0;
    M2C_FIELD(actor, s32 *, 0x2C) = 0;
    M2C_FIELD(actor, s32 *, 0x30) = 0;
    M2C_FIELD(actor, s32 *, 0x34) = 0;
    M2C_FIELD(actor, s32 *, 0x4C) = (s32) (M2C_FIELD(actor, s32 *, 0x4C) + 0x20);
    M2C_FIELD(actor, s32 *, 0x18) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x20) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x28) = 0x1000;
    RotMatrixY(M2C_FIELD(actor, s32 *, 0x4C), matrix);
    ScaleMatrix(matrix, &Small_obj16_scale);
}

M2C_UNK Small_obj_free();
void Effect_free();

/* Frees the object, its second object if it made one, and the seven effects. */
void Small_obj16_free(u8 *actor) {
    u32 i;

    Small_obj_free();
    if (((s8 *)actor)[0xD] != 0) {
        Small_obj_free(*(u8 **)(actor + 0x48));
    }
    for (i = 0; i < 7; i++) {
        Effect_free(Small_obj16_effects[i]);
    }
}

/* Runs the routine for the variant byte. */
void Small_obj2D_main(u8 *obj) {
    D_801154E0[obj[0x3]](obj);
}

/* Entry: runs the mode routine. */
void func_80101EF0(u8 *obj) {
    D_80115500[obj[0x8]](obj);
}

extern u16 D_800C1CA6;
extern u16 D_800C1CA8;
extern u16 D_800C1CAA;
void RotMatrixYXZ(void *, void *);
s32 Pl_control_take_try(void *);
void Small_obj2D_lift_play();
s32 Map_ground_height_box_get();

extern u16 Game_stage_no;
typedef struct { s16 x, y, z, pad; } Vec16_80101F2C;
typedef struct { s32 x, y, z, pad; } Vec32_80101F2C;
typedef struct { s8 number, part; s16 pad2; } Area_80101F2C;
typedef struct { s16 opened, pad2; } Doors_80101F2C;

typedef struct {
    u8 pad0[8];
    u8 routine, stage;
    u8 padA[0xA];
    Vec16_80101F2C pos;
    u8 pad1C[0x3A];
    s16 angle;
    u8 pad58[0x65];
    u8 flags;
    u8 padBE[0x428 - 0xBE];
    Vec32_80101F2C nextFixed;
    Vec16_80101F2C nextPos;
    s16 nextTilt, nextAngle, nextRoll;
    u8 pad446[2];
    u8 nextStep;
} Player_80101F2C;

typedef struct {
    s32 height;
    Vec16_80101F2C rot;
    Vec16_80101F2C pos;
} Part_80101F2C;

typedef struct {
    u8 flags;
    u8 pad1[4];
    u8 kind;
    u8 pad6[2];
    u8 step, routine, stage, side;
    u8 padC;
    u8 timer;
    s8 turn, direction;
    void *model;
    u8 pad14[4];
    s32 matrix[5];
    Part_80101F2C part;
    s32 color;
} Actor_80101F2C;

/* First frame of a lift (small object 0x2D). In some areas it arrives from above with the
   player on it when the player stands at its position; elsewhere it takes back the height it
   was left at, kept in three words of main-program memory. */
void Small_obj2D_lift_init(void *arg) {
    extern u8 D_801154BC[], D_801154C8[], D_801154D4[];
    Actor_80101F2C *actor = arg;
    Player_80101F2C *player;
    Part_80101F2C *part;

    actor->flags |= 6;
    actor->matrix[0] = 0x1000;
    actor->matrix[1] = 0;
    actor->matrix[2] = 0x1000;
    actor->matrix[3] = 0;
    actor->matrix[4] = 0x1000;
    actor->part.height = 0;
    *(s32 *)&actor->part.rot.x = 0;
    *(s32 *)&actor->part.rot.z = 0;
    actor->part.rot.x = 0;
    actor->part.rot.y = actor->direction << 4;
    actor->part.rot.z = 0;
    ((void (*)(void *, void *))RotMatrixYXZ)(&actor->part.rot, actor->matrix);
    player = (Player_80101F2C *)&Player_work;
    part = &actor->part;
    if (*(s8 *)&Game_stage_no == 0xE) {
        ((void (*)(void *, s32))Obj_model_set)(actor, 0);
    } else {
        ((void (*)(void *, s32))Obj_model_set)(actor, (s32)&actor->padC);
    }
    actor->side = actor->timer;
    if (((Area_80101F2C *)&Game_stage_no)->number == 0xE || ((Area_80101F2C *)&Game_stage_no)->number == 0x14
        || (((Area_80101F2C *)&Game_stage_no)->number == 0x13 && ((Area_80101F2C *)&Game_stage_no)->part == 0)) {
        actor->model = D_801154C8;
        if ((actor->kind & 0xF) || ((Doors_80101F2C *)&D_800C1CA4)->opened) {
            actor->routine = 0;
            actor->stage = 0;
            if (*(s8 *)&Game_stage_no == 0xE) {
                actor->part.pos.y = -0x181;
            } else if (*(s8 *)&Game_stage_no == 0x14) {
                actor->part.pos.y = -1;
            } else if (*(s8 *)&Game_stage_no == 0x13) {
                actor->part.pos.y = -1;
            }
            actor->turn = 8;
        } else if (actor->part.pos.x == player->pos.x && actor->part.pos.z == player->pos.z) {
            player->nextPos.x = player->pos.x = actor->part.pos.x;
            player->nextPos.y = player->pos.y = actor->part.pos.y;
            player->nextPos.z = player->pos.z = actor->part.pos.z;
            player->nextFixed.x = player->nextPos.x << 16;
            player->nextFixed.y = player->nextPos.y << 16;
            player->nextFixed.z = player->nextPos.z << 16;
            player->nextAngle = player->angle = (part->rot.y + 0x800) & 0xFFF;
            if (((s32 (*)(void *))Pl_control_take_try)(player) != 1) {
                return;
            }
            if (player->routine == 3) {
                return;
            }
            player->routine = 3;
            player->stage = 1;
            player->flags |= 0x10;
            player->nextPos.x = player->pos.x = actor->part.pos.x;
            player->nextPos.y = player->pos.y = actor->part.pos.y;
            player->nextPos.z = player->pos.z = actor->part.pos.z;
            player->nextFixed.x = player->nextPos.x << 16;
            player->nextFixed.y = player->nextPos.y << 16;
            player->nextFixed.z = player->nextPos.z << 16;
            player->nextTilt = 0;
            player->nextRoll = 0;
            player->nextStep = 0;
            player->nextAngle = player->angle = (part->rot.y + 0x800) & 0xFFF;
            actor->turn = 8;
            actor->routine = 2;
            part->height = ((s32 (*)(void *, void *, s32, s32))Map_ground_height_box_get)(&actor->part.pos, D_801154BC, 0, 0xFFFF);
            ((void (*)(s32, void *))Sound_call2)(0x176, &actor->part.pos);
            ((Doors_80101F2C *)&D_800C1CA4)->opened = 1;
        } else {
            actor->routine = 0;
            actor->stage = 0;
            if (*(s8 *)&Game_stage_no == 0xE) {
                actor->part.pos.y = -0x181;
            } else if (*(s8 *)&Game_stage_no == 0x14) {
                actor->part.pos.y = -1;
            } else if (*(s8 *)&Game_stage_no == 0x13) {
                actor->part.pos.y = -1;
            }
            actor->turn = 8;
            ((Doors_80101F2C *)&D_800C1CA4)->opened = 1;
        }
    } else {
        if (actor->direction == 0) {
            actor->model = D_801154C8;
        } else {
            actor->model = D_801154D4;
        }
        actor->routine = 0;
        actor->stage = 0;
        if ((actor->kind & 0xF) == 2) {
            if (*(s16 *)&D_800C1CAA != 0) {
                part->height = actor->part.pos.y;
                actor->part.pos.y = *(s16 *)&D_800C1CAA;
                actor->kind = 0x11;
            } else {
                part->height = actor->part.pos.y;
            }
        } else {
            part->height = actor->part.pos.y;
            if (actor->side == 0) {
                if (*(s16 *)&D_800C1CA6 != 0) {
                    actor->part.pos.y = *(s16 *)&D_800C1CA6;
                    actor->kind = (actor->kind & 0xF0) | 2;
                }
            } else {
                if (*(s16 *)&D_800C1CA8 != 0) {
                    actor->part.pos.y = *(s16 *)&D_800C1CA8;
                    actor->kind = (actor->kind & 0xF0) | 2;
                }
            }
        }
    }
    {
        Actor_80101F2C *door = actor;

        door->step = 1;
        door->color = 0x2C808080;
        door->timer = 0x78;
        ((void (*)(void *))Small_obj2D_lift_play)(door);
    }
}

extern s32 (*Small_obj2D_lift_act_tbl[])();

/* One frame of the lift: runs the action and queues it for the test against solid objects. */
void Small_obj2D_lift_play(UpdateActor *actor) {
    Small_obj2D_lift_act_tbl[actor->step]();
    Obj_solid_add(actor, 5, -1, 0);
}

M2C_UNK Small_obj_free();

/* Mode 9: gives the small object slot back. */
void func_801023C4(void) {
    Small_obj_free();
}

extern s32 Moji_flag;

typedef struct { s16 x, y, z, pad; } Vec16_801023E4;
typedef struct { s32 x, y, z, pad; } Vec32_801023E4;
typedef struct { s8 number, part; s16 pad2; } Area_801023E4;

typedef struct {
    u8 pad0[8];
    u8 routine, stage;
    u8 padA[0xA];
    Vec16_801023E4 pos;
    u8 pad1C[0x3A];
    s16 angle;
    u8 pad58[0x65];
    u8 flags;
    u8 padBE[0xC6];
    void *held;
    u8 pad188[0x428 - 0x188];
    Vec32_801023E4 nextFixed;
    Vec16_801023E4 nextPos;
    s16 nextTilt, nextAngle, nextRoll;
    u8 pad446[2];
    u8 nextStep;
} Player_801023E4;

typedef struct {
    u8 pad0[6];
    s16 angle;
    u8 pad8[4];
    Vec16_801023E4 pos;
} Part_801023E4;

typedef struct {
    u8 pad0[5];
    u8 kind;
    u8 pad6[3];
    u8 routine, stage;
    u8 padB[2];
    s8 timer, turn;
    u8 padF[0x1D];
    Part_801023E4 part;
} Actor_801023E4;

/* Action: waits for the player to examine it from the front, shows the area's message, and
   unless the second answer is picked starts it rising or sinking. A sinking lift takes the
   player with it. */
void Small_obj2D_lift_act_wait(void *arg) {
    Actor_801023E4 *actor = arg;
    Player_801023E4 *player = (Player_801023E4 *)&Player_work;
    Part_801023E4 *part = &actor->part;
    s32 message;

    if (*(s8 *)&Game_stage_no == 0x13 && ((s32 (*)(s32))Sce_flag_test)(0x64B)) {
        return;
    }
    if (actor->stage == 1 || !((s32 (*)(s32))Sce_flag_test)(0x49)) {
        message = *(s32 *)&Moji_flag;
    } else {
        message = 0;
    }
    if (actor->stage == 0) {
        if (player->angle > ((part->angle + 0x620) & 0xFFF) && player->angle < ((part->angle + 0x9E0) & 0xFFF)
            && player->held == actor) {
            actor->stage = 1;
            player->held = 0;
            player->flags |= 0x40;
            if (*(s8 *)&Game_stage_no == 0xE || *(s8 *)&Game_stage_no == 0x14) {
                ((void (*)(s32, s32))MojiTaskExec2)(0, 0x13);
            } else if (actor->kind == 0) {
                ((void (*)(s32, s32))MojiTaskExec2)(0, 0x17);
            } else if (!((s32 (*)(s32))Sce_flag_test)(0x49)) {
                ((void (*)(s32, s32))MojiTaskExec2)(0, 6);
            }
        }
        return;
    }
    if (message < 0) {
        return;
    }
    if ((message & 0xFF) == 0) {
        if (!((s32 (*)(void *))Pl_control_take_try)(player)) {
            return;
        }
        if (((Area_801023E4 *)&Game_stage_no)->number == 0xE || ((Area_801023E4 *)&Game_stage_no)->number == 0x14
            || (((Area_801023E4 *)&Game_stage_no)->number == 0x13 && ((Area_801023E4 *)&Game_stage_no)->part == 0)) {
            actor->routine = 1;
            actor->timer = -0x61;
            actor->turn *= -1;
            ((void (*)(s32, void *))Sound_call2)(0x178, &actor->part.pos);
            return;
        }
        if (((s32 (*)(s32))Sce_flag_test)(0x49)) {
            if ((actor->kind & 0xF) == 2) {
                ((s32 (*)(void *))Pl_control_take_try)(player);
                player->routine = 3;
                player->stage = 1;
                player->flags |= 0x10;
                player->nextPos.x = player->pos.x;
                player->nextPos.y = player->pos.y;
                player->nextPos.z = player->pos.z;
                player->nextFixed.x = player->nextPos.x << 16;
                player->nextFixed.y = player->nextPos.y << 16;
                player->nextFixed.z = player->nextPos.z << 16;
                player->nextTilt = 0;
                player->nextAngle = player->angle;
                player->nextRoll = 0;
                player->nextStep = 0;
                if (actor->kind & 0xF0) {
                    if (((s32 (*)(s32))Sce_flag_test)(0x6B)) {
                        actor->turn = 4;
                        actor->routine = 2;
                        player->nextAngle = 0x7FF;
                        ((void (*)(s32, void *))Sound_call2)(0x176, &actor->part.pos);
                    } else {
                        actor->turn = 0xC;
                        ((void (*)(s32))Sce_flag_on)(0x6B);
                        ((void (*)(s32, s32))MojiTaskExec2)(0, 0x13);
                        actor->routine = 5;
                        player->nextAngle = 0x7FF;
                    }
                } else {
                    actor->turn = 0xC;
                    actor->routine = 2;
                    ((void (*)(s32, void *))Sound_call2)(0x176, &actor->part.pos);
                }
            } else {
                actor->turn = -0xC;
                actor->routine = 1;
                ((void (*)(s32, void *))Sound_call2)(0x178, &actor->part.pos);
            }
            return;
        }
    }
    player->flags &= ~0x40;
    actor->stage = 0;
}

extern u16 Game_stage_no;
extern M2C_UNK Sound_call2(M2C_UNK, void *);
extern u8 Player_status_flag;
extern u16 D_800C1CA6;
extern u16 D_800C1CA8;
extern u16 D_800C1CAA;

/* Action: raises the lift by its speed (byte 0xE) until it is at the top, then saves or clears
   the remembered height. Where the lift leaves the area, it rises for a fixed time, then fades out. */
void Small_obj2D_lift_act_rise(u8 *actor) {
    u16 *stage;

    stage = &Game_stage_no;
    if (*(s8 *)stage == 0xE || *(s8 *)stage == 0x14 || *stage == 0x13) {
        if (*(s8 *)(actor + 0xD) != 0x30) {
            *(u16 *)(actor + 0x3A) += *(s8 *)(actor + 0xE);
            actor[0xD]--;
        } else {
            Screen_fade_start(0xA);
            actor[9] = 3;
        }
        return;
    }
    *(u16 *)(actor + 0x3A) += *(s8 *)(actor + 0xE);
    if ((actor[5] & 0xF0) == 0) {
        if (__builtin_abs(*(s16 *)(actor + 0x3A) - *(s32 *)(actor + 0x2C)) >= 0x2E0) {
            *(u16 *)(actor + 0x3A) = *(s32 *)(actor + 0x2C) - 0x2E0;
            actor[9] = 0;
            Player_status_flag &= 0xBF;
            actor[0xA] = 0;
            Sound_call2(0x179, actor + 0x38);
            actor[5] = (actor[5] & 0xF0) | 2;
            if (actor[0xB] == 0) {
                D_800C1CA6 = *(u16 *)(actor + 0x3A);
            } else {
                D_800C1CA8 = *(u16 *)(actor + 0x3A);
            }
        }
    } else {
        if (*(s32 *)(actor + 0x2C) >= *(s16 *)(actor + 0x3A)) {
            *(u16 *)(actor + 0x3A) = (u16)(*(u16 *)(actor + 0x3A) + 0x10) + (*(u16 *)(actor + 0x3A) - *(s32 *)(actor + 0x2C));
            actor[9] = 0;
            Player_status_flag &= 0xBF;
            actor[0xA] = 0;
            Sound_call2(0x179, actor + 0x38);
            actor[5] = (actor[5] & 0xF0) | 2;
            D_800C1CAA = 0;
        }
    }
}

extern s16 Player_heading;
extern s32 Player_place_y_fixed;
extern u16 Player_place_y;

/* Action: lowers the lift, moving the player's place down with it, until it reaches the
   height at 0x2C. One with a high nibble in byte 5 goes 0x460 below that instead. */
void Small_obj2D_lift_act_sink(u8 *actor) {
    u8 *player = (u8 *)&Player_work;
    s32 *limit = (s32 *)(actor + 0x2C);
    u16 *stage;

    stage = &Game_stage_no;
    if (*(s8 *)stage == 0xE || *(s8 *)stage == 0x14 || *stage == 0x13) {
        *(u16 *)(actor + 0x3A) += *(s8 *)(actor + 0xE);
        *(u16 *)(player + 0x43A) += *(s8 *)(actor + 0xE);
        *(s32 *)(player + 0x42C) = *(u16 *)(player + 0x43A) << 16;
        if (*(s16 *)(actor + 0x3A) >= *limit) {
            Pl_control_return((M2C_UNK *)player);
            player[0xBD] &= 0xBF;
            *(u16 *)(actor + 0x3A) = *limit;
            actor[9] = 0;
            actor[0xA] = 0;
            Sound_call2(0x177, actor + 0x38);
        }
    } else if ((actor[5] & 0xF0) == 0) {
        *(u16 *)(actor + 0x3A) += *(s8 *)(actor + 0xE);
        Player_place_y += *(s8 *)(actor + 0xE);
        Player_place_y_fixed = Player_place_y << 16;
        if (*(s16 *)(actor + 0x3A) >= *(s32 *)(actor + 0x2C)) {
            Pl_control_return((M2C_UNK *)player);
            actor[9] = 0;
            Player_status_flag &= 0xBF;
            actor[0xA] = 0;
            actor[5] = (actor[5] & 0xF0) | 1;
            Sound_call2(0x177, actor + 0x38);
            if (actor[0xB] == 0) {
                D_800C1CA6 = 0;
            } else {
                D_800C1CA8 = 0;
            }
        }
    } else {
        if (Player_heading == 0x7FF) {
            *(u16 *)(actor + 0x3A) += *(s8 *)(actor + 0xE);
            Player_place_y += *(s8 *)(actor + 0xE);
            Player_place_y_fixed = Player_place_y << 16;
        }
        if (__builtin_abs(*(s16 *)(actor + 0x3A) - *(s32 *)(actor + 0x2C)) >= 0x460) {
            Pl_control_return((M2C_UNK *)player);
            actor[9] = 0;
            Player_status_flag &= 0xBF;
            actor[0xA] = 0;
            D_800C1CAA = *(u16 *)(actor + 0x3A);
            actor[5] = (actor[5] & 0xF0) | 1;
            Sound_call2(0x177, actor + 0x38);
        }
    }
}

extern s8 D_800C1B8B;
extern u8 Area_change_work;
extern s16 Area_change_pos;
extern s16 Area_change_pos_y;
extern s16 Area_change_pos_z;
extern s16 Area_change_heading;
extern s8 Area_change_state;
extern s8 Area_change_stage_no;
extern s8 Area_change_area_no;

/* Action: asks for the change of area the lift leads to, chosen by stage and by the byte
   at 0x800C1B8B. */
void Small_obj2D_lift_act_area_change(u8 *actor) {
    u8 *change;

    change = &Area_change_work;
    Area_change_state = 1;
    Sound_call2(0x179, actor + 0x38);
    if (*(s8 *)&Game_stage_no == 0xE) {
        Area_change_stage_no = 0xC;
        Area_change_pos = 0xBEC;
        Area_change_pos_y = -1;
        Area_change_area_no = 0;
        Area_change_pos_z = 0x13FD;
        Area_change_heading = 0;
    } else if (*(s8 *)&Game_stage_no == 0x14) {
        Area_change_stage_no = 0xB;
        Area_change_area_no = 2;
        Area_change_pos = -0x200;
        Area_change_pos_y = -0x101;
        Area_change_pos_z = -0x271;
        Area_change_heading = 0;
    } else if (D_800C1B8B != 0) {
        Area_change_stage_no = 0x13;
        Area_change_area_no = 0xC;
        Area_change_pos_y = -1;
        Area_change_pos_z = -0x1C0;
        Area_change_pos = 0;
        Area_change_heading = 0x800;
    } else {
        Area_change_stage_no = 0xA;
        Area_change_pos = -0x1A00;
        Area_change_pos_y = -0x601;
        Area_change_area_no = 0;
        Area_change_pos_z = 0x17E0;
        Area_change_heading = 0;
    }
    change[0x19] = 0xFF;
    change[0x15] = 0;
    change[0x18] = 2;
    actor[9]++;
}

M2C_UNK Pl_control_return(M2C_UNK *);
extern s16 Screen_fade_state;
extern s8 Area_change_state;
extern M2C_UNK Player_work;

/* Action: waits until the request to change area has reached state 2 and the screen fade is over, then
   sets state 3, which loads the area, and gives the player back. */
void Small_obj2D_lift_act_area_wait(void) {
    if ((Area_change_state == 2) && (Screen_fade_state == 0)) {
        Area_change_state += 1;
        Pl_control_return(&Player_work);
    }
}

M2C_UNK MojiTaskExec2(M2C_UNK, M2C_UNK);
extern s32 Moji_flag;

/* Action: waits for the message to close, then starts the lift sinking slowly and shows
   message 0x1B. */
void Small_obj2D_lift_act_message_wait(void *actor) {
    if (!(Moji_flag & 0x08000000)) {
        M2C_FIELD(actor, s8 *, 0xE) = 4;
        M2C_FIELD(actor, s8 *, 9) = 2;
        Sound_call2(0x176, actor + 0x38);
        MojiTaskExec2(0, 0x1B);
    }
}

/* Entry: runs the mode routine. */
void func_80102DB4(u8 *obj) {
    D_80115524[obj[0x8]](obj);
}

extern void func_80102E88(u8 *);

/* First frame of a floor that gives way (variants 1 and 2 of small object 0x2D): sets up the
   matrix and model and runs the action at once. */
void Small_obj2D_floor_init(u8 *actor) {
    *(s32 *)(actor + 0x18) = 0x1000;
    *(s32 *)(actor + 0x1C) = 0;
    *(s32 *)(actor + 0x20) = 0x1000;
    *(s32 *)(actor + 0x24) = 0;
    *(s32 *)(actor + 0x28) = 0x1000;
    *(s32 *)(actor + 0x2C) = 0;
    *(s32 *)(actor + 0x30) = 0;
    *(s32 *)(actor + 0x34) = 0;
    *(s16 *)(actor + 0x30) = 0;
    *(s16 *)(actor + 0x32) = 0;
    *(s16 *)(actor + 0x34) = 0;
    actor[0] |= 6;
    RotMatrixYXZ(actor + 0x30, actor + 0x18);
    Obj_model_set(actor, (s32)(actor + 3));
    actor[8] = 1;
    actor[9] = 0;
    *(s32 *)(actor + 0x40) = 0x2C808080;
    func_80102E88(actor);
}

/* Runs the routine for the action byte. */
void func_80102E88(u8 *obj) {
    D_80115530[obj[0x9]](obj);
}

M2C_UNK Small_obj_free();

/* Mode 9: gives the small object slot back. */
void func_80102EC4(void) {
    Small_obj_free();
}

extern s8 D_800B5226;
extern void *D_800B5270;

/* Action: waits until the player stands on it, then changes to variant 2 and starts a delay
   of 30 frames. Stays queued for the test against solid objects. */
void Small_obj2D_floor_act_wait(u8 *actor) {
    if (D_800B5226 && D_800B5270 == actor) {
        actor[9] = 1;
        actor[3] = 2;
        Sound_call2(0x113, actor + 0x38);
        Obj_model_set(actor, (s32)(actor + 3));
        actor[0xD] = 0x1E;
    }
    Obj_solid_add((UpdateActor *)actor, 5, -1, 0);
}

#include "stage_gate_pos.h"

extern void Obj_riders_release(u8 *);

/* Action: after the delay, bursts into rings of pieces over a grid of points, sets flag 0x60C
   if byte 5 is set, and goes to mode 2 (free). */
void Small_obj2D_floor_act_collapse(u8 *actor) {
    GatePos pos;

    if (*(s8 *)(actor + 0xD) != 0) {
        actor[0xD] = *(s8 *)(actor + 0xD) - 1;
        Obj_solid_add((UpdateActor *)actor, 5, -1, 0);
        return;
    }
    pos = *(GatePos *)(actor + 0x38);
    pos.y -= 0x301;
    pos.x -= 0x3E;
    pos.z -= 0x3E;
    func_8010D9F8(0, 4, 1, &pos);
    pos.x -= 0x3E;
    pos.z -= 0x3E;
    func_8010D9F8(0, 5, 1, &pos);
    pos.x -= 0x3E;
    func_8010D9F8(0, 6, 1, &pos);
    pos.x -= 0x3E;
    func_8010D9F8(0, 6, 1, &pos);
    pos.x = *(u16 *)(actor + 0x38);
    pos.z = *(u16 *)(actor + 0x3C);
    pos.x += 0x3E;
    pos.z += 0x3E;
    func_8010D9F8(0, 6, 1, &pos);
    pos.x += 0x3E;
    pos.z += 0x3E;
    func_8010D9F8(0, 5, 1, &pos);
    pos.x += 0x3E;
    func_8010D9F8(0, 4, 1, &pos);
    pos.x += 0x3E;
    func_8010D9F8(0, 6, 1, &pos);
    pos.x = *(u16 *)(actor + 0x38);
    pos.z = *(u16 *)(actor + 0x3C);
    pos.x -= 0x3E;
    pos.z += 0x3E;
    func_8010D9F8(0, 5, 1, &pos);
    pos.x -= 0x3E;
    pos.z += 0x3E;
    func_8010D9F8(0, 6, 1, &pos);
    pos.x -= 0x3E;
    func_8010D9F8(0, 6, 1, &pos);
    pos.x -= 0x3E;
    func_8010D9F8(0, 4, 1, &pos);
    pos.x = *(u16 *)(actor + 0x38);
    pos.z = *(u16 *)(actor + 0x3C);
    pos.x += 0x3E;
    pos.z -= 0x3E;
    func_8010D9F8(0, 6, 1, &pos);
    pos.x += 0x3E;
    pos.z -= 0x3E;
    func_8010D9F8(0, 4, 1, &pos);
    pos.x += 0x3E;
    func_8010D9F8(0, 5, 1, &pos);
    pos.x += 0x3E;
    func_8010D9F8(0, 4, 1, &pos);
    Obj_riders_release(actor);
    if (actor[5] != 0) {
        Sce_flag_on(0x60C);
    }
    actor[8] = 2;
    Sound_call2(0x114, actor + 0x38);
}

/* Entry: runs the mode routine. */
void func_801032A4(u8 *obj) {
    D_80115524[obj[0x8]](obj);
}

/* Does nothing. */
void func_801032E0(void) {
}

/* Runs the state routine, then rebuilds the pose matrix at 0x18 from the rotation at 0x30 with unit scale 0x1000. */
extern s32 (*Small_obj2D_swing_mode_tbl[])();
void RotMatrixYXZ(void *, void *);

/* Variant routine of the small object that turns when the player comes near: runs the mode,
   then builds the matrix at 0x18 from the angles at 0x30 with scale 0x1000. */
void Small_obj2D_swing_main(void *actor) {
    s32 scale[3];

    Small_obj2D_swing_mode_tbl[*((u8 *)actor + 8)](actor);
    RotMatrixYXZ((u8 *)actor + 0x30, (u8 *)actor + 0x18);
    scale[0] = 0x1000;
    scale[1] = 0x1000;
    scale[2] = 0x1000;
    ScaleMatrix((s32)((u8 *)actor + 0x18), scale);
}

/* First frame: sets the model and changes the model of one of two map blocks (by byte 0xC). */
void Small_obj2D_swing_init(u8 *actor) {
    s16 pos[4];
    s32 value;

    *(s16 *)(actor + 0x30) = 0;
    *(s16 *)(actor + 0x32) = 0;
    *(s16 *)(actor + 0x34) = 0;
    actor[0] |= 6;
    Obj_model_set(actor, (s32)(actor + 3));
    value = 0x2C808080;
    *(s32 *)(actor + 0x40) = value;
    value = *(s8 *)(actor + 0xC);
    actor[8] = 1;
    actor[0xD] = 0x28;
    actor[9] = 0;
    actor[0xE] = 0x78;
    if (value == 0) {
        pos[0] = -0x900;
        pos[1] = -0x12B;
        pos[2] = -0x2300;
        Map_block_model_set(Map_area_cell_get(2, pos), 0x61302);
    } else {
        pos[0] = -0x1700;
        pos[1] = -0x2AB;
        pos[2] = -0x2300;
        Map_block_model_set(Map_area_cell_get(2, pos), 0x61402);
    }
}

/* Runs the routine for the action byte. */
void func_8010343C(u8 *obj) {
    D_80115544[obj[0x9]](obj);
}

extern s32 Vec_distance(void *, void *);
extern s32 Vec_facing_check_fixed(void *, s32, s32, void *, s32, s32);
extern void Map_block_model_set();
extern s32 Map_area_cell_get();

/* Action: waits until the player is within 0x384 and inside a narrow window a quarter
   turn from its heading, then
   starts the turn, changes the map block's model and plays a sound. */
void Small_obj2D_swing_act_wait(u8 *actor) {
    s32 centre[4];
    s16 pos[4];
    u8 *player = (u8 *)&Player_work;

    if (Vec_distance(player + 0x14, actor + 0x38) < 0x384) {
        centre[0] = *(s16 *)(actor + 0x38) << 16;
        centre[1] = *(s16 *)(actor + 0x3A) << 16;
        centre[2] = *(s16 *)(actor + 0x3C) << 16;
        if (Vec_facing_check_fixed(centre, *(s16 *)(actor + 0x32) + 0x400, 0x100, player + 0x1C, Player_heading, 0x800) != 0) {
            actor[9] = 1;
            if (*(s8 *)(actor + 0xC) == 0) {
                pos[0] = -0x900;
                pos[1] = -0x12B;
                pos[2] = -0x2300;
                Map_block_model_set(Map_area_cell_get(2, pos), 0x60302);
            } else {
                pos[0] = -0x1700;
                pos[1] = -0x2AB;
                pos[2] = -0x2300;
                Map_block_model_set(Map_area_cell_get(2, pos), 0x60402);
            }
            Sound_call2(0x175, actor + 0x38);
        }
    }
}

/* Action: turns the angle about Z down by 0x50 a frame until it reaches 0xC00 (a quarter
   turn), then goes to action 2. */
void Small_obj2D_swing_act_turn(u8 *actor) {
    s32 angle = (*(u16 *)(actor + 0x34) - 0x50) & 0xFFF;

    *(u16 *)(actor + 0x34) = angle;
    if (angle < 0xC01) {
        *(u16 *)(actor + 0x34) = 0xC00;
        actor[9] = 2;
    }
}

/* Does nothing. */
void func_801035DC(void) {
}

M2C_UNK Small_obj_free();

/* Mode 9: gives the small object slot back. */
void func_801035E4(void) {
    Small_obj_free();
}

/* Does nothing. */
void func_80103604(void) {
}

extern void (*Small_obj2D_switch_mode_tbl[])(u8 *);

/* Variant routine of the timed switch: runs the mode, then builds the matrix with its height
   scaled by the word at 0x2C. */
void Small_obj2D_switch_main(u8 *actor) {
    s16 rot[4];
    s32 scale[3];

    Small_obj2D_switch_mode_tbl[actor[8]](actor);
    rot[0] = 0;
    rot[1] = 0;
    rot[2] = 0;
    RotMatrixYXZ(rot, actor + 0x18);
    scale[0] = 0x1000;
    scale[1] = *(s32 *)(actor + 0x2C);
    scale[2] = 0x1000;
    ScaleMatrix((s32)(actor + 0x18), scale);
}

/* First frame of the timed switch: sets the model and full height and goes to mode 1. */
void Small_obj2D_switch_init(u8 *actor) {
    *(s32 *)(actor + 0x18) = 0x1000;
    *(s32 *)(actor + 0x1C) = 0;
    *(s32 *)(actor + 0x20) = 0x1000;
    *(s32 *)(actor + 0x24) = 0;
    *(s32 *)(actor + 0x28) = 0x1000;
    *(s32 *)(actor + 0x2C) = 0;
    *(s32 *)(actor + 0x30) = 0;
    *(s32 *)(actor + 0x34) = 0;
    actor[0] |= 6;
    Obj_model_set(actor, (s32)(actor + 3));
    actor[8] = 1;
    actor[9] = 0;
    actor[10] = 0;
    *(u32 *)(actor + 0x40) = 0x2C808080;
    *(s32 *)(actor + 0x2C) = 0x1000;
}

#include "stage_piece_pos.h"

extern void (*Small_obj2D_switch_act_tbl[])(u8 *);

/* One frame of the timed switch: adds a hit sphere in front of it; a hit word starts (or
   restarts) action 1. Then runs the action. */
void Small_obj2D_switch_play(u8 *actor) {
    PiecePos pos;
    s32 *hit = (s32 *)(actor + 0x48);

    if (*hit != 0) {
        actor[9] = 1;
    }
    pos = *(PiecePos *)(actor + 0x38);
    pos.y -= 0x28;
    pos.z -= 0x80;
    Hit_sphere_add(&pos, 0x3C, 0, 0xC000, actor[1], hit, 0x4000000, 0, 0x80);
    Small_obj2D_switch_act_tbl[actor[9]](actor);
    *(s32 *)(actor + 0x48) = 0;
}

M2C_UNK Small_obj_free();

/* Mode 9: gives the small object slot back. */
void func_801037E8(void) {
    Small_obj_free();
}

/* Does nothing. */
void func_80103808(void) {
}

/* Action: turns on the story flag byte 5 picks (0x605, 0x606, 0x604), with a sound if it was
   off, flattens the switch and starts a wait of 0x80 frames. */
void Small_obj2D_switch_act_on(u8 *actor) {
    s32 *scale_y = (s32 *)(actor + 0x2C);

    if (actor[5] == 0) {
        if (Sce_flag_test(0x605) == 0) {
            Sound_call2(0x11E, actor + 0x38);
        }
        Sce_flag_on(0x605);
    } else if (actor[5] == 1) {
        if (Sce_flag_test(0x606) == 0) {
            Sound_call2(0x11E, actor + 0x38);
        }
        Sce_flag_on(0x606);
    } else if (actor[5] == 2) {
        if (Sce_flag_test(0x604) == 0) {
            Sound_call2(0x11E, actor + 0x38);
        }
        Sce_flag_on(0x604);
    }
    *scale_y = 0x10;
    actor[9] = 2;
    actor[0xB] = 0x80;
}

extern void Sce_flag_off(s32);

/* Action: after the wait, restores the height and turns the flag off again. */
void Small_obj2D_switch_act_off_wait(u8 *actor) {
    if (actor[0xB] != 0) {
        actor[0xB]--;
        return;
    }
    *(s32 *)(actor + 0x2C) = 0x1000;
    actor[9] = 0;
    if (actor[5] == 0) {
        Sce_flag_off(0x605);
    } else if (actor[5] == 1) {
        Sce_flag_off(0x606);
    } else if (actor[5] == 2) {
        Sce_flag_off(0x604);
    }
}

extern void (*Small_obj2D_barrier_mode_tbl[])(u8 *);

/* Variant routine of the barrier: runs the mode, then builds the matrix turned a quarter
   turn, with its height scaled by the word at 0x2C. */
void Small_obj2D_barrier_main(u8 *actor) {
    s16 rot[4];
    s32 scale[3];

    Small_obj2D_barrier_mode_tbl[actor[8]](actor);
    rot[0] = 0;
    rot[1] = 0x400;
    rot[2] = 0;
    RotMatrixYXZ(rot, actor + 0x18);
    scale[0] = 0x1000;
    scale[1] = *(s32 *)(actor + 0x2C);
    scale[2] = 0x1000;
    ScaleMatrix((s32)(actor + 0x18), scale);
}

extern u8 *Small_obj_alloc();
extern void Small_obj2D_barrier_play(u8 *);

/* First frame of the barrier: sets it up at full height, puts a small object of kind 0x16 at a
   fixed place for this stage and runs the play routine. */
void Small_obj2D_barrier_init(u8 *actor) {
    u8 *child;
    s32 *scale_y;

    *(s32 *)(actor + 0x18) = 0x1000;
    *(s32 *)(actor + 0x1C) = 0;
    *(s32 *)(actor + 0x20) = 0x1000;
    *(s32 *)(actor + 0x24) = 0;
    *(s32 *)(actor + 0x28) = 0x1000;
    *(s32 *)(actor + 0x2C) = 0;
    *(s32 *)(actor + 0x30) = 0;
    *(s32 *)(actor + 0x34) = 0;
    actor[0] |= 6;
    scale_y = (s32 *)(actor + 0x2C);
    if (*(s8 *)&Game_stage_no == 0xE) {
        Obj_model_set(actor, (s32)(actor + 3));
    } else {
        Obj_model_set(actor, (s32)(actor + 0xC));
    }
    *(s32 *)(actor + 0x40) = 0x2E808080;
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    *scale_y = 0x1000;
    child = Small_obj_alloc();
    if (child != 0) {
        child[0] = 1;
        child[2] = 0x16;
        child[3] = 0;
        child[0xC] = 0;
        child[0xD] = 0;
        child[0xE] = 0;
        child[0xF] = 0;
        child[8] = 0;
        child[9] = 0;
        child[0xA] = 0;
        if (*(s8 *)&Game_stage_no == 0xE) {
            *(s16 *)(child + 0x38) = 0x4FE;
            *(s16 *)(child + 0x3A) = -0x256;
            *(s16 *)(child + 0x3C) = 0xB00;
        } else {
            *(s16 *)(child + 0x38) = -0x100;
            *(s16 *)(child + 0x3A) = -0xDC;
            *(s16 *)(child + 0x3C) = 0x300;
        }
        *(u8 **)(actor + 0x48) = child;
    }
    Small_obj2D_barrier_play(actor);
}

extern s32 Moji_word __asm__("Moji_flag");
extern void MojiTaskKill();
extern s32 MojiTaskExec2(s32, s32);

/* One frame of the barrier. When its first story flag is set it shows a message and holds the
   player. If the second flag is on and the first answer is picked, it sinks, is freed with its
   kind 0x16 object, sets the area's done flag and fades; otherwise it clears the first flag. */
void Small_obj2D_barrier_play(u8 *actor) {
    PiecePos pos;
    u8 *player;
    s32 *scale_y;
    u16 *stage;
    s32 flag;

    pos = *(PiecePos *)(actor + 0x38);
    pos.y -= 0x96;
    Hit_sphere_add(&pos, 0x96, 0, 0x8000, actor[1], (s32 *)(actor + 0x30), 0x4000001, 0, 0x80);
    player = (u8 *)&Player_work;
    scale_y = (s32 *)(actor + 0x2C);
    if (actor[0xA] == 0) {
        if (*(s8 *)&Game_stage_no == 0xE) {
            flag = 0x608;
        } else {
            flag = 0x605;
        }
        if (Sce_flag_test(flag) != 0) {
            MojiTaskKill();
            MojiTaskExec2(0, 9);
            actor[0xA] = 1;
            Player_status_flag |= 0x40;
        }
    }
    stage = &Game_stage_no;
    if (*(s8 *)stage == 0xE) {
        flag = 0x60B;
    } else {
        flag = 0x608;
    }
    if (actor[0xA] == 1 && Moji_word >= 0) {
        if (Sce_flag_test(flag) != 0) {
            if (*(u8 *)&Moji_word == 0) {
                if (actor[0xB] == 0) {
                    Sound_call2(0x17A, actor + 0x38);
                    actor[0xB]++;
                }
                if (*scale_y != 0) {
                    *scale_y -= 0x40;
                } else {
                    actor[8] = 2;
                    player[0xBD] &= 0xBF;
                    if (*(s8 *)stage == 0xE) {
                        Sce_flag_on(0x1E);
                    } else {
                        Sce_flag_on(0x27);
                    }
                    (*(u8 **)(actor + 0x48))[8] = 2;
                    Screen_fade_start(8);
                }
            } else {
                player[0xBD] &= 0xBF;
                actor[0xA] = 0;
                if (*(s8 *)stage == 0xE) {
                    Sce_flag_off(0x608);
                } else if (*(s8 *)stage == 0x14) {
                    Sce_flag_off(0x605);
                }
            }
        } else {
            player[0xBD] &= 0xBF;
            actor[0xA] = 0;
                if (*(s8 *)stage == 0xE) {
                    Sce_flag_off(0x608);
                } else if (*(s8 *)stage == 0x14) {
                    Sce_flag_off(0x605);
                }
        }
    }
}

M2C_UNK Small_obj_free();

/* Mode 9: gives the small object slot back. */
void func_80103D84(void) {
    Small_obj_free();
}

void Small_obj2C_list_spawn_by_flags();
void Small_obj2C_list_spawn();

typedef struct {
    u8 pad0[8];
    u8 count, opened;
    u8 padA[0x22];
    s32 flags[3];
} Actor_8010C6B4;

typedef struct {
    s8 number;
} Area_8010C6B4;

/* Small object 0x2C: each stage has three story flags and this counts the ones set, setting one, two or three
   flags of a second group to match. Then stage 0xE spawns the area's list and frees itself, stage 0x14 spawns
   it once and stays, and other stages spawn none; in stage 0x13 the first flag also shows a message once. When
   the stage's closing flag is set it only frees itself. */
void Small_obj2C_main(void *arg) {
    Actor_8010C6B4 *actor = arg;
    void *entry = NULL;
    u8 found = 0;
    s32 *flags = actor->flags;
    s32 done, first, second, third;
    extern void *D_80115678[];
    extern void *D_80115684[];

    if (*(s8 *)&Game_stage_no == 0xE) {
        done = 0x1E;
        first = 0x609;
        second = 0x60A;
        third = 0x60B;
        actor->flags[0] = 0x52E;
        actor->flags[1] = 0x52F;
        actor->flags[2] = 0x530;
    } else if (*(s8 *)&Game_stage_no == 0x14) {
        done = 0x27;
        first = 0x606;
        second = 0x607;
        third = 0x608;
        actor->flags[0] = 0x531;
        actor->flags[1] = 0x532;
        actor->flags[2] = 0x533;
    } else {
        done = 0x44;
        first = 0x63E;
        second = 0x63F;
        third = 0x640;
        actor->flags[0] = 0x534;
        actor->flags[1] = 0x535;
        actor->flags[2] = 0x536;
    }
    if (!((s32 (*)(s32))Sce_flag_test)(done)) {
        if (((s32 (*)(s32))Sce_flag_test)(flags[0])) {
            found++;
        }
        if (((s32 (*)(s32))Sce_flag_test)(flags[1])) {
            found++;
        }
        if (((s32 (*)(s32))Sce_flag_test)(flags[2])) {
            found++;
        }
        if (found == 1) {
            ((void (*)(s32))Sce_flag_on)(first);
            if (*(s8 *)&Game_stage_no == 0x13 && !((s32 (*)(s32))Sce_flag_test)(0x4B) && !(*(s32 *)&Moji_flag & 0x800000)) {
                ((void (*)(s32))Sce_flag_on)(0x4B);
                ((s32 (*)(s32, s32))MojiTaskExec2)(4, 0xE);
                actor->count++;
            }
        } else if (found == 2) {
            ((void (*)(s32))Sce_flag_on)(first);
            ((void (*)(s32))Sce_flag_on)(second);
        } else if (found == 3) {
            ((void (*)(s32))Sce_flag_on)(first);
            ((void (*)(s32))Sce_flag_on)(second);
            ((void (*)(s32))Sce_flag_on)(third);
        }
        if (*(s8 *)&Game_stage_no == 0xE) {
            entry = D_80115678[*(s8 *)&Game_area_no];
        } else if (*(s8 *)&Game_stage_no == 0x14) {
            entry = D_80115684[*(s8 *)&Game_area_no];
        }
        if (*(s8 *)&Game_stage_no == 0xE) {
            ((void (*)(void *, void *))Small_obj2C_list_spawn_by_flags)(actor, entry);
            ((void (*)(void *))Small_obj_free)(actor);
        } else if (*(s8 *)&Game_stage_no == 0x14) {
            if (actor->opened == 0) {
                ((void (*)(void *, void *))Small_obj2C_list_spawn)(actor, entry);
                actor->opened = 1;
            }
        }
    } else {
        ((void (*)(void *))Small_obj_free)(actor);
    }
}

#include "stage_room_spawn.h"

/* Spawns a list of actors, shots and small objects, ended by a first byte of -1. Story flags of the owner leave
   out actor kind 0x35 and some of shot kind 0x2A. A skipped actor also makes every actor right after it be
   skipped, until an entry of another class. */
void Small_obj2C_list_spawn_by_flags(u8 *actor, RoomSpawn *entry) {
    s32 *flags = (s32 *)(actor + 0x2C);
    s8 skip = 0;
    u8 *work;
    u8 *part;

    do {
        if (entry->kind == 0x20) {
            if (entry->type == 0x35 && Sce_flag_test(flags[2]) != 0) {
                skip = 1;
            }
            if (skip == 0) {
                if (Sce_flag_test(0x60C) != 0) {
                    Sce_flag_off(0x60C);
                }
                work = Actor_alloc();
                if (work != 0) {
                    work[0] = entry->flags;
                    work[2] = entry->type;
                    work[3] = entry->variant;
                    work[4] = entry->param4;
                    work[5] = entry->param5;
                    *(u16 *)(work + 0x56) = entry->angle << 4;
                    work[0xC] = entry->value8;
                    work[0xD] = entry->value9;
                    work[0xE] = entry->valueA;
                    work[0xF] = entry->valueB;
                    ((RoomActor *)work)->x = entry->x;
                    ((RoomActor *)work)->y = entry->y;
                    ((RoomActor *)work)->z = entry->z;
                    ((RoomActor *)work)->posX = ((RoomActor *)work)->x << 16;
                    ((RoomActor *)work)->posY = ((RoomActor *)work)->y << 16;
                    ((RoomActor *)work)->posZ = ((RoomActor *)work)->z << 16;
                }
            }
        } else {
            skip = 0;
            if (entry->kind == 0x60) {
                if (entry->type == 0x2A) {
                    if (entry->value8 == 2) {
                        skip = Sce_flag_test(flags[0]) != 0;
                    } else if (entry->value8 == 1 && Sce_flag_test(flags[1]) != 0) {
                        skip = 1;
                    }
                }
                if (skip == 0) {
                    work = Shot_alloc();
                    if (work != 0) {
                        work[0] = entry->flags;
                        work[2] = entry->type;
                        work[3] = entry->variant;
                        work[4] = entry->param4;
                        work[5] = entry->param5;
                        *(u16 *)(work + 0x56) = entry->angle << 4;
                        work[0xC] = entry->value8;
                        work[0xD] = entry->value9;
                        work[0xE] = entry->valueA;
                        work[0xF] = entry->valueB;
                        ((RoomActor *)work)->x = entry->x;
                        ((RoomActor *)work)->y = entry->y;
                        ((RoomActor *)work)->z = entry->z;
                        ((RoomActor *)work)->posX = ((RoomActor *)work)->x << 16;
                        ((RoomActor *)work)->posY = ((RoomActor *)work)->y << 16;
                        ((RoomActor *)work)->posZ = ((RoomActor *)work)->z << 16;
                    }
                }
            } else if (entry->kind == 0xE0) {
                part = Small_obj_alloc();
                if (part != 0) {
                    part[0] = entry->flags;
                    part[2] = entry->type;
                    part[3] = entry->variant;
                    part[4] = entry->param4;
                    part[5] = entry->param5;
                    part[0xC] = entry->value8;
                    part[0xD] = entry->value9;
                    part[0xE] = entry->valueA;
                    part[0xF] = entry->valueB;
                    *(u16 *)(part + 0x38) = entry->x;
                    *(u16 *)(part + 0x3A) = entry->y;
                    *(u16 *)(part + 0x3C) = entry->z;
                }
            }
        }
        entry++;
    } while (entry->flags != -1);
}

/* Spawns a list of actors and small objects, ended by a first byte of -1. Shot entries are passed over and no
   story flag is tested. */
void Small_obj2C_list_spawn(u8 *actor, RoomSpawn *entry) {
    u8 *work;
    u8 *part;

    while (entry->flags != -1) {
        if (entry->kind == 0x20) {
            work = Actor_alloc();
            if (work != 0) {
                work[0] = entry->flags;
                work[2] = entry->type;
                work[3] = entry->variant;
                work[4] = entry->param4;
                work[5] = entry->param5;
                *(u16 *)(work + 0x56) = entry->angle << 4;
                work[0xC] = entry->value8;
                work[0xD] = entry->value9;
                work[0xE] = entry->valueA;
                work[0xF] = entry->valueB;
                ((RoomActor *)work)->x = entry->x;
                ((RoomActor *)work)->y = entry->y;
                ((RoomActor *)work)->z = entry->z;
                ((RoomActor *)work)->posX = ((RoomActor *)work)->x << 16;
                ((RoomActor *)work)->posY = ((RoomActor *)work)->y << 16;
                ((RoomActor *)work)->posZ = ((RoomActor *)work)->z << 16;
            }
        } else if (entry->kind == 0xE0) {
            part = Small_obj_alloc();
            if (part != 0) {
                part[0] = entry->flags;
                part[2] = entry->type;
                part[3] = entry->variant;
                part[4] = entry->param4;
                part[5] = entry->param5;
                part[0xC] = entry->value8;
                part[0xD] = entry->value9;
                part[0xE] = entry->valueA;
                part[0xF] = entry->valueB;
                *(u16 *)(part + 0x38) = entry->x;
                *(u16 *)(part + 0x3A) = entry->y;
                *(u16 *)(part + 0x3C) = entry->z;
            }
        }
        entry++;
    }
}

#include "stage_event_slot.h"
#include "stage_gte_macros.h"

typedef struct { s16 x, y, z, pad; } SVec_801044F8;
typedef struct { s32 x, y, z, pad; } Vec_801044F8;
typedef struct { s32 rotation[5]; s32 position[3]; } Matrix_801044F8;
typedef struct {
    u8 flags;
    u8 pad1[2];
    u8 side;
    u8 pad4[4];
    u8 routine;
    u8 pad9[3];
    s8 facing;
    s8 step;
    u8 padE[0x22];
    s32 value;
    u8 pad34[4];
    SVec_801044F8 pos;
    s32 color;
    s32 slot;
} Door_801044F8;

/* Entry of one half of a two-part door. Variant 0xFF is not a half: it creates the halves for all
   the doors of the area and frees itself. A half runs the routine for its mode. Then, unless story flag 0x7B0 is set,
   it is drawn dim and see-through while the player is behind it as the camera sees it: farther away than
   the line from the door to a point 0x200 units to one side, and between the two on screen. */
void Small_obj2F_main(void *work) {
    /* The routine table follows the props' offsets. */
    extern struct { s16 offsets[2][4]; void (*routines[6])(); } Small_obj2F_offset_tbl;
    s32 Sce_flag_test();
    M2C_UNK RotMatrixY();
    void ApplyMatrix();
    void Small_obj2F_doors_spawn();
    Door_801044F8 *door = work;
    SVec_801044F8 playerScreen;
    SVec_801044F8 besideScreen;
    SVec_801044F8 doorScreen;
    SVec_801044F8 beside;
    Vec_801044F8 offset;
    Vec_801044F8 playerView;
    Vec_801044F8 besideView;
    Vec_801044F8 doorView;
    Matrix_801044F8 turn;

    if (door->side == 0xFF) {
        ((void (*)(void))Small_obj2F_doors_spawn)();
        ((void (*)(void *))Small_obj_free)(door);
        return;
    }
    Small_obj2F_offset_tbl.routines[door->routine](door);
    if (Sce_flag_test(0x7B0) == 0) {
        beside.x = -0x200;
        beside.y = 0;
        beside.z = 0;
        turn.rotation[0] = 0x1000;
        turn.rotation[1] = 0;
        turn.rotation[2] = 0x1000;
        turn.rotation[3] = 0;
        turn.rotation[4] = 0x1000;
        ((void (*)(s32, void *))RotMatrixY)((door->facing << 10) + 0x800, &turn);
        ((void (*)(void *, void *, void *))ApplyMatrix)(&turn, &beside, &offset);
        beside.x = offset.x += door->pos.x;
        beside.y = offset.y += door->pos.y;
        beside.z = offset.z += door->pos.z;
        gte_SetRotMatrix((Matrix_801044F8 *)0x1F800008);
        gte_SetTransMatrix((Matrix_801044F8 *)0x1F800008);
        gte_ldv0(&Player_pos);
        gte_rt();
        gte_stlvnl(&playerView);
        gte_rtps();
        gte_stsxy(&playerScreen);
        gte_ldv0(&beside);
        gte_rt();
        gte_stlvnl(&besideView);
        gte_rtps();
        gte_stsxy(&besideScreen);
        gte_ldv0(&door->pos);
        gte_rt();
        gte_stlvnl(&doorView);
        gte_rtps();
        gte_stsxy(&doorScreen);
        if (doorView.x != besideView.x &&
            (doorView.z - besideView.z) * (playerView.x - besideView.x) /
                        (doorView.x - besideView.x) + besideView.z < playerView.z &&
            ((playerScreen.x < besideScreen.x && doorScreen.x < playerScreen.x) ||
             (besideScreen.x < playerScreen.x && playerScreen.x < doorScreen.x))) {
            door->color = 0x2404040;
            return;
        }
    }
    door->color = 0x808080;
}

/* Mode 0: sets the value 2 in the flag byte, which makes the main program draw the object (the mode that
   ends the opening clears it), and goes on to mode 1. */
void Small_obj2F_init(u8 *obj) {
    u8 state = obj[8] + 1;

    obj[0] |= 2;
    obj[8] = state;
}

/* Mode 1, door shut: when story flag 0x7B1 asks for a door to open and the player is on this door's map
   block (number at 0x44), starts mode 2 with a 16-frame count in byte 0xB, sets flag 0x7B2 ("door moving")
   and plays sound 0x105. The unused array is there for the match. */
void Small_obj2F_play(u8 *door) {
    s32 unused[14];

    if (Sce_flag_test(0x7B1) != 0 && *(s32 *)(door + 0x44) == Map_cell_get((M2C_UNK *)&Player_pos)) {
        door[8] = 2;
        door[0xB] = 0x10;
        Sce_flag_on(0x7B2);
        Sound_call2(0x105, door + 0x38);
    }
}

#include "stage_event_slot.h"
extern EventSlot Map_block_models[];

/* Opening: narrows the door over 0x10 frames, then hides it, gives the map block the other
   model, plays sound 0x185 and clears flag 0x7B2. */
void Small_obj2F_open(u8 *obj) {
    *(s32 *)(obj + 0x18) = 0x1000;
    *(s32 *)(obj + 0x1C) = 0;
    *(s32 *)(obj + 0x20) = 0x1000;
    *(s32 *)(obj + 0x24) = 0;
    *(s32 *)(obj + 0x28) = 0x1000;
    *(s16 *)(obj + 0x18) = obj[0xB] << 8;
    RotMatrixY(*(s8 *)(obj + 0xC) << 10, obj + 0x18);
    if (--obj[0xB] == 0) {
        obj[8]++;
        obj[0] &= 0xFD;
        Sound_call(0x185, 0, 0);
        Sce_flag_off(0x7B2);
        Map_block_models[*(s32 *)(obj + 0x44)].value = *(s32 *)(obj + 0x30);
    }
}

extern u16 Player_pos;
s32 Map_cell_get(u16 *);

/* Mode 3, door open: starts closing when story flag 0x7B0 is set and 0x7B1 is clear, or, with 0x7B0 clear, when
   the player has left this door's map block (then also clears 0x7B1). Shows the half again at zero width with a
   16-frame count, sets flag 0x7B2 ("door moving"), plays sound 0x106 and goes to mode 4. */
void Small_obj2F_mode3(u8 *work) {
    if (Sce_flag_test(0x7B0) != 0) {
        if (Sce_flag_test(0x7B1) == 0) {
        work[0xB] = 0x10;
        M2C_FIELD(work, s32 *, 0x18) = 0x1000;
        M2C_FIELD(work, s32 *, 0x1C) = 0;
        M2C_FIELD(work, s32 *, 0x20) = 0x1000;
        M2C_FIELD(work, s32 *, 0x24) = 0;
        M2C_FIELD(work, s32 *, 0x28) = 0x1000;
        M2C_FIELD(work, s16 *, 0x18) = 0;
        work[8]++;
        RotMatrixY(M2C_FIELD(work, s8 *, 0xC) << 0xA, work + 0x18);
        work[0] |= 2;
        Sce_flag_on(0x7B2);
        Sound_call2(0x106, work + 0x38);
        }
    } else if (M2C_FIELD(work, s32 *, 0x44) != Map_cell_get(&Player_pos)) {
        work[0xB] = 0x10;
        M2C_FIELD(work, s32 *, 0x18) = 0x1000;
        M2C_FIELD(work, s32 *, 0x1C) = 0;
        M2C_FIELD(work, s32 *, 0x20) = 0x1000;
        M2C_FIELD(work, s32 *, 0x24) = 0;
        M2C_FIELD(work, s32 *, 0x28) = 0x1000;
        M2C_FIELD(work, s16 *, 0x18) = 0;
        work[8]++;
        RotMatrixY(M2C_FIELD(work, s8 *, 0xC) << 0xA, work + 0x18);
        work[0] |= 2;
        Sce_flag_on(0x7B2);
        Sound_call2(0x106, work + 0x38);
        Sce_flag_off(0x7B1);
    }
}

/* Door closing, one frame: byte 0xB counts down from 16 and the width grows from 1/16 to full, turned by
   the quarter turns at 0xC. On the last frame goes to the next mode, plays sound 0x186 and clears story
   flag 0x7B2, the "door moving" flag. */
void Small_obj2F_close(u8 *door) {
    if (--door[0xB] == 0) {
        door[8]++;
        Sound_call(0x186, 0, 0);
        Sce_flag_off(0x7B2);
    }
    *(s32 *)(door + 0x18) = 0x1000;
    *(s32 *)(door + 0x20) = 0x1000;
    *(s32 *)(door + 0x28) = 0x1000;
    *(s32 *)(door + 0x1C) = 0;
    *(s32 *)(door + 0x24) = 0;
    *(s16 *)(door + 0x18) = (0x10 - door[0xB]) << 8;
    RotMatrixY(*(s8 *)(door + 0xC) << 10, door + 0x18);
}

#include "stage_event_slot.h"
extern EventSlot Map_block_models[];

/* Shut again: gives the map block its first model back and returns to mode 0. */
void Small_obj2F_block_restore(u8 *obj) {
    Map_block_models[*(s32 *)(obj + 0x44)].value = *(s32 *)(obj + 0x2C);
    obj[8] = 0;
}

s32 RotMatrixY();
u8 *Model_find(s32);
extern u8 Game_door_count;
extern s16 D_8015C002[][6];
extern s16 D_8015C004[][6];

typedef struct { s16 x, y, z, pad; } Vec16_80108B70;

typedef struct {
    s32 image;
    s32 model;
    s16 x, y, z;
    u8 parts[2];
} Prop_80108B70;

typedef struct { u8 area, room; Prop_80108B70 *props; } PropList_80108B70;

typedef struct {
    u8 u0, v0, u1, v1;
    u16 width, height;
    s16 *cells;
} AreaScratch_80108B70;

typedef struct {
    u8 kind, x1, routine, stage;
    u8 pad4[8];
    s8 side;
    u8 group;
    u8 padE[0xA];
    s32 matrix[5];
    s32 *model;
    s32 image;
    u8 pad34[4];
    s16 x, y, z, pad3E;
    u8 pad40[4];
    s32 cell;
} Object_80108B70;

typedef struct { u8 value; } Count_80108B70;

typedef struct { s16 x, z; } Offset_80108B70;

#define SCRATCH_80108B70 ((AreaScratch_80108B70 *)0x1F800040)

/* Finds the door list of the loaded stage and area, then looks at every map block of the area: where the
   block's model is on the list, creates two small objects there, the halves of a door, and gives the pair
   the next number from a running count.
   A list entry gives each half a variant (high 4 bits) and a quarter turn (low 4 bits).
   Each half keeps the block's own model and a second one for the mode routines to swap in. */
void Small_obj2F_doors_spawn(void) {
    extern PropList_80108B70 Small_obj2F_door_tbl[];
    extern Offset_80108B70 Small_obj2F_offset_tbl[];
    Vec16_80108B70 pos;
    s32 i, n, x, cell;
    s32 left, right, top, bottom;
    s32 y, pairNo, model;
    Prop_80108B70 *props = (Prop_80108B70 *)1;
    s32 found = 0;
    Object_80108B70 *half;

    for (i = 0; Small_obj2F_door_tbl[i].area != 0xFF; i++) {
        if (((s8 *)&Game_stage_no)[0] == Small_obj2F_door_tbl[i].area && ((s8 *)&Game_stage_no)[1] == Small_obj2F_door_tbl[i].room) {
            props = Small_obj2F_door_tbl[i].props;
            found = 1;
            break;
        }
    }
    if (found) {
        pairNo = *(u8 *)&Game_door_count;
        left = SCRATCH_80108B70->u0;
        right = SCRATCH_80108B70->u1;
        top = SCRATCH_80108B70->v0;
        bottom = SCRATCH_80108B70->v1;
        for (y = top; y < bottom; y++) {
            for (x = left; x < right; x++) {
                cell = (SCRATCH_80108B70->cells + (x - left))[(y - top) * SCRATCH_80108B70->width];
                if (cell > 0) {
                    model = *((s32 *)Map_block_models[cell].value);
                    n = 0;
                    do {
                        if (props[n].model == model) {
                            for (i = 0; i < 2; i++) {
                                half = ((Object_80108B70 *(*)(void))Small_obj_alloc)();
                                if (half != NULL) {
                                    half->kind = 5;
                                    half->routine = 0x2F;
                                    half->stage = props[n].parts[i] >> 4;
                                    ((void (*)(void *, void *))Obj_model_set)(half, &half->stage);
                                    half->side = props[n].parts[i] & 0xF;
                                    half->group = pairNo;
                                    pos = *(Vec16_80108B70 *)(0x8015C000 + cell * 12);
                                    half->x = (((Vec16_80108B70 *)(0x8015C000 + cell * 12))->x + props[n].x) + Small_obj2F_offset_tbl[half->side].x;
                                    half->z = Small_obj2F_offset_tbl[half->side].z + (D_8015C004[cell][0] + props[n].z);
                                    half->y = D_8015C002[cell][0] + props[n].y;
                                    half->matrix[0] = 0x1000;
                                    half->matrix[1] = 0;
                                    half->matrix[2] = 0x1000;
                                    half->matrix[3] = 0;
                                    half->matrix[4] = 0x1000;
                                    ((void (*)(s32, void *))RotMatrixY)(half->side << 10, half->matrix);
                                    half->cell = cell;
                                    half->model = ((s32 *)Map_block_models[cell].value);
                                    half->image = ((s32 (*)(s32))Model_find)(props[n].image);
                                }
                            }
                            pairNo++;
                            ((Count_80108B70 *)&Game_door_count)->value++;
                        }
                        n++;
                    } while (props[n].image != 0);
                }
            }
        }
    }
}
#undef SCRATCH_80108B70

/* Entry: runs the mode routine. */
void Effect0F_main(u8 *obj) {
    Effect0F_mode_tbl[obj[0x8]](obj);
}

#include "stage_effect_init.h"
/* Mode 0: sets the sprite up by variant, which also picks the mode that runs it. */
void Effect0F_init(StageEffect *effect) {
    initStageEffect(effect);
}

void Effect_free(void *work);

/* Mode 1: each frame dims the colour by 0x20 a channel and grows by 8; freed when the count runs out. */
void Effect0F_play(StageEffect *effect) {
    if (--effect->xA.bytes.high == 0) {
        Effect_free(effect);
    } else {
        effect->color += 0xFFDFDFE0;
        effect->x24 += 8;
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
    s16 size = effect->x24;

    if (size <= 0) {
        Effect_free(effect);
    } else {
        effect->x24 = size - 8;
        effect->color -= effect->x26;
    }
}

/* Mode 4: dims by 10 a channel and grows by byte 0xC each frame; freed when byte 9 has counted down. */
void Effect0F_resize_fade(StageEffect *effect) {
    if (effect->x9 == 0) {
        Effect_free(effect);
    } else {
        effect->color += 0xFFF5F5F6;
        effect->x24 += effect->variant;
        effect->x9--;
    }
}

/* Entry: runs the mode routine. */
void Effect17_main(u8 *obj) {
    Effect17_mode_tbl[obj[0x8]](obj);
}

extern u16 D_801159F4[][4];
extern u16 D_801159F6[][4];
extern u16 D_80115A0C[][4];
extern u16 D_80115A24[][4];
extern u16 D_80115A3C[][4];
extern u16 D_80115A54[];

/* Loads the speeds and accelerations for the variant (the start speed also by bit 1 of byte 0xC),
   sets the model, turns it a quarter turn one way or the other by bit 2 of byte 0xC, starts at size 0
   and goes to mode 1. */
void Effect17_init(u8 *actor) {
    s16 rot[4];
    s32 scale[4];
    u16 *motion = (u16 *)(actor + 0x2C);

    actor[0] |= 2;
    *(u16 *)(actor + 0x30) = 0;
    if (actor[0xC] & 1) {
        *(u16 *)(actor + 0x2C) = D_801159F6[actor[3]][0];
    } else {
        *(u16 *)(actor + 0x2C) = D_801159F4[actor[3]][0];
    }
    motion[1] = D_80115A0C[actor[3]][0];
    motion[3] = D_80115A24[actor[3]][0];
    motion[4] = D_80115A3C[actor[3]][0];
    motion[5] = 0;
    Obj_model_set(actor, (s32)(actor + 3));
    rot[0] = 0;
    rot[1] = ((actor[0xC] << 10) & 0x800) - 0x400;
    rot[2] = 0;
    RotMatrixYXZ(rot, actor + 0x18);
    scale[0] = scale[1] = scale[2] = (s16)motion[2];
    ScaleMatrix((s32)(actor + 0x18), (M2C_UNK *)scale);
    *(u32 *)(actor + 0x40) = 0x02808080;
    actor[0xA] = 0x80;
    actor[9] = 0;
    actor[8]++;
    actor[0xB] = D_80115A54[actor[3]];
}

#include "stage_ring_pos.h"
TrailEffect *Effect_alloc(void);

/* Variant 0 grows, most along its length, spawns a variant 1 effect when the growth speed reaches 0,
   then shrinks in length, widens and fades until it is removed. Other variants grow in all directions
   and dim until their growth speed turns negative. */
void Effect17_play(u8 *actor) {
    s16 rot[4];
    s32 scale[4];
    u16 *motion = (u16 *)(actor + 0x2C);
    u8 *spark;
    u8 level;
    s32 blue;

    *(u16 *)(actor + 0x2C) += *(u16 *)(actor + 0x2E);
    *(u16 *)(actor + 0x30) += *(u16 *)(actor + 0x2C);
    if (actor[3]) {
        level = actor[0xB];
        blue = level * 4;
        if (level) {
            actor[0xB] = level - 1;
        }
        *(u32 *)(actor + 0x40) = ((level << 18) | 0x02000000 | (level << 10)) | blue;
        if (*(s16 *)(actor + 0x2C) < 0) {
            goto kill;
        }
        scale[0] = scale[1] = scale[2] = *(s16 *)(actor + 0x30);
    } else {
        if (*(s16 *)(actor + 0x32) > 0) {
            *(u16 *)(actor + 0x32) += *(u16 *)(actor + 0x34);
            *(u16 *)(actor + 0x36) += *(u16 *)(actor + 0x32);
            if (*(s16 *)(actor + 0x32) == 0) {
                if (actor[0xC] & 1) {
                    *(u16 *)(actor + 0x2E) = *(s16 *)(actor + 0x36) * 3 / 4;
                } else {
                    *(u16 *)(actor + 0x2E) = *(s16 *)(actor + 0x36) / 2;
                }
                spark = (u8 *)Effect_alloc();
                if (spark) {
                    spark[0] = 5;
                    spark[2] = 0x17;
                    spark[3] = 1;
                    spark[0xC] = actor[0xC];
                    *(RingPos *)(spark + 0x38) = *(RingPos *)(actor + 0x38);
                }
            }
            if ((s16)motion[3] > 0) {
                goto grow;
            }
        }
            level = actor[0xA];
            if (level) {
                actor[0xA] = level - 0x10;
            }
            *(u32 *)(actor + 0x40) = ((level << 16) | 0x02000000 | (level << 8)) | level;
            motion[5] -= 0x32;
            motion[1] += 0x14;
            scale[0] = scale[1] = (s16)motion[1];
        goto finish;
    grow:
            if (actor[0xC] & 1) {
                scale[0] = scale[1] = (s16)motion[5] * 3 / 4;
            } else {
                scale[0] = scale[1] = (s16)motion[5] / 2;
            }
    finish:
        scale[2] = (s16)motion[5] * 2;
        if ((s16)motion[5] >= 0 && actor[0xA]) {
            goto draw;
        }
    kill:
        Effect_free(actor);
        return;
    }
draw:
    rot[0] = 0;
    rot[1] = ((actor[0xC] << 10) & 0x800) - 0x400;
    rot[2] = 0;
    RotMatrixYXZ(rot, actor + 0x18);
    ScaleMatrix((s32)(actor + 0x18), (M2C_UNK *)scale);
}

/* Mode 1: frees the effect. */
void Effect17_free(void) {
    ((void (*)())Effect_free)();
}

/* Entry: runs the mode routine. */
void Effect18_main(u8 *obj) {
    Effect18_mode_tbl[obj[0x8]](obj);
}

#include "stage_spark.h"
extern SparkDef Effect18_line_tbl[];
s32 rand();

/* Gives the four lines a random direction, delay and length, with the variant's speed values. */
void Effect18_init(u8 *actor) {
    u8 i;
    Spark *sparks = (Spark *)(actor + 0x28);

    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
    actor[0xD] = 0;
    actor[0xE] = 0;
    actor[0xF] = 0;
    for (i = 0; i < 4; i++) {
        sparks[i].x = rand() & 0x1F;
        sparks[i].y = rand() & 0xF;
        sparks[i].timer = (rand() & 0x3F) + 1;
        sparks[i].size = Effect18_line_tbl[actor[3]].size + (rand() & 0x1F);
        sparks[i].color = Effect18_line_tbl[actor[3]].color;
        sparks[i].speed = Effect18_line_tbl[actor[3]].speed + (rand() & 0x3F);
    }
}

#include "stage_spark_point.h"
/* Draws the four sparks around the parent actor and respawns the spent ones. */
extern u8 *Obj_work_get(s32);
extern void Effect18_line_queue(SparkPoint, SparkPoint, u8);
extern s32 rcos(s32);
/* Each of four lines, after its delay, closes in on the point at 0x38 of the object named by byte 0xC,
   and starts again from a new direction when it gets there. Spark's `speed` is the distance from that
   point, `color` the step inward and `size` the length. The step
   itself shrinks by 1 every other frame until it is 2. */
void Effect18_play(u8 *actor) {
    Spark *sparks = (Spark *) (actor + 0x28);
    u8 *parent;
    SparkPoint from;
    SparkPoint to;
    s16 pitch;
    s32 yaw;
    s32 radius;
    s32 height;
    s32 tipRadius;
    s32 tipHeight;
    u8 brightness;
    u8 i;

    parent = Obj_work_get(*(s8 *) (actor + 0xC));
    for (i = 0; i < 4; i++) {
        if (*(s8 *) &sparks[i].timer == 0) {
            pitch = sparks[i].y << 8;
            yaw = sparks[i].x;
            radius = (rsin(pitch) * (s16) sparks[i].speed) >> 12;
            height = (rcos(pitch) * (s16) sparks[i].speed) >> 12;
            yaw <<= 7;
            from.vx = *(u16 *) (parent + 0x38) + ((rsin(yaw) * (s16) radius) >> 12);
            from.vz = *(u16 *) (parent + 0x3C) + ((rcos(yaw) * (s16) radius) >> 12);
            from.vy = *(u16 *) (parent + 0x3A) + height;
            tipRadius = (rsin(pitch) * ((s16) sparks[i].speed + sparks[i].size)) >> 12;
            tipHeight = (rcos(pitch) * ((s16) sparks[i].speed + sparks[i].size)) >> 12;
            to.vx = *(u16 *) (parent + 0x38) + ((rsin(yaw) * (s16) tipRadius) >> 12);
            to.vz = *(u16 *) (parent + 0x3C) + ((rcos(yaw) * (s16) tipRadius) >> 12);
            to.vy = *(u16 *) (parent + 0x3A) + tipHeight;
            brightness = (s16) sparks[i].speed < 0x18 ? (s16) sparks[i].speed - 8 : 0x10;
            Effect18_line_queue(from, to, brightness);
            if (*(u16 *) 0x1F800002 & 1) {
                if (sparks[i].color != 2) {
                    sparks[i].color--;
                }
            }
            sparks[i].speed -= sparks[i].color;
            if ((s16) sparks[i].speed < 8) {
                sparks[i].x = rand() & 0x1F;
                sparks[i].y = rand() & 0xF;
                sparks[i].timer = (rand() & 0x3F) + 1;
                sparks[i].size = Effect18_line_tbl[actor[3]].size + (rand() & 0x1F);
                sparks[i].color = Effect18_line_tbl[actor[3]].color;
                sparks[i].speed = Effect18_line_tbl[actor[3]].speed + (rand() & 0x3F);
            }
        } else {
            sparks[i].timer--;
        }
    }
}

/* Mode 1: frees the effect. */
void Effect18_free(void) {
    ((void (*)())Effect_free)();
}

u8 *Line_queue_alloc();

/* Queues one half-transparent 3D line. Red, green and blue at `from` are each picked at random within a
   narrow range and scaled by brightness, so it flickers; at `to` it is nearly black. */
void Effect18_line_queue(SparkPoint from, SparkPoint to, u8 brightness) {
    u8 r = ((rand() & 7) + 6) * brightness;
    u8 g = ((rand() & 7) + 6) * brightness;
    u8 b = ((rand() & 7) + 6) * brightness;
    u32 *prim = (u32 *)Line_queue_alloc();

    prim[0] = *(u32 *)&to.vx;
    prim[3] = 0x10101;
    prim[2] = *(u32 *)&from.vx;
    prim[1] = ((r << 16) | 0x52000000 | (g << 8)) | b;
    prim[4] = ((s16)to.vz << 16) + from.vz;
    prim[6] = 0xE1000020;
}

s32 rand(void);
extern s32 (*Actor03_mode_tbl[])();

/* One frame of this actor: keeps last frame's position and angles, rolls a new
   random number for its picks, runs the mode, plays animation byte 0xAC, draws
   the shadow and adds its hit sphere, which both takes hits and carries the
   contact attack of the current action. */
void Actor03_main(UpdateActor *actor) {
    u8 *work;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->x15E = 0x4210;
    M2C_FIELD(actor, s16 *, 0x32A) = rand();
    Actor03_mode_tbl[actor->routine](actor);
    work = (u8 *)actor + 0x328;
    if (actor->prevAction != actor->action) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
    if ((actor->flags & 1) && (M2C_FIELD(work, u16 *, 0) & 4)) {
        M2C_FIELD(work, ActorVector *, 0xC) = M2C_FIELD(actor, ActorVector *, 0x180);
        Hit_sphere_add(work + 0xC, 0x50, 0, 0x8000, actor->x1, work + 0x14, M2C_FIELD(work, u16 *, 8) | 0x04880000, 0x800000, 0);
    }
    M2C_FIELD(work, s32 *, 0x14) = 0;
}

extern u8 **Actor_param_tbl;
extern u8 Actor03_body_box[];

/* Mode 0: model, body box, sight probe and life from the kind's parameter row
   (script bit 0x10 takes the second row). Variant 0x20 starts without sight,
   hit sphere or damage; variant 0x40 starts in action 8, the forward tumble,
   and any other starts standing in action 0. */
void Actor03_init(u8 *actor) {
    u8 *mine = actor + 0x328;
    s32 life;
    s32 y;

    actor[0] |= 2;
    M2C_FIELD(actor, s16 *, 0x54) = 0;
    M2C_FIELD(actor, s16 *, 0x58) = 0;
    M2C_FIELD(actor, s32 *, 0x64) = 0;
    M2C_FIELD(actor, s32 *, 0x44) = 0;
    M2C_FIELD(actor, s32 *, 0x48) = 0;
    Obj_model_set(actor, 0);
    M2C_FIELD(actor, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(actor, s32 *, 0x15C) = 0x200;
    if (actor[3] & 0x20) {
        M2C_FIELD(actor, s16 *, 0x328) = 0;
    } else {
        M2C_FIELD(actor, s16 *, 0x328) = 0xE;
    }
    M2C_FIELD(mine, s32 *, 4) = 0;
    if (actor[0xC] & 0x10) {
        M2C_FIELD(mine, s16 *, 6) = 1;
    }
    M2C_FIELD(mine, s32 *, 8) = 0;
    M2C_FIELD(mine, s32 *, 0x14) = 0;
    M2C_FIELD(mine, s32 *, 0x18) = 0;
    Sight_probe_init(mine + 0x24, ((u8 (*)[16])Actor_param_tbl[actor[2]])[M2C_FIELD(mine, s16 *, 6)][0xF], -0x60);
    M2C_FIELD(mine, s16 *, 0x34) = 0;
    M2C_FIELD(mine, s16 *, 0x36) = 0;
    M2C_FIELD(mine, s16 *, 0x38) = 4;
    M2C_FIELD(mine, u16 *, 0x3A) = M2C_FIELD(actor, u16 *, 0x1A);
    M2C_FIELD(mine, s32 *, 0x40) = 0;
    M2C_FIELD(mine, s16 *, 0x44) = 0;
    M2C_FIELD(mine, s32 *, 0x48) = 0;
    life = ((u8 (*)[16])Actor_param_tbl[actor[2]])[M2C_FIELD(mine, s16 *, 6)][8] * 16;
    M2C_FIELD(actor, s16 *, 0xB2) = M2C_FIELD(actor, s16 *, 0xB0) = M2C_FIELD(actor, s16 *, 0x6E) = life * ((actor[0xF] & 0x7F) + 1);
    M2C_FIELD(actor, u8 **, 0x78) = Actor03_body_box;
    M2C_FIELD(actor, s32 *, 0x10) = 0;
    if (actor[3] & 0x40) {
        actor[8] = 1;
        actor[9] = 8;
        M2C_FIELD(actor, s16 *, 0xA) = 0;
        M2C_FIELD(actor, u16 *, 0x16) += 0x20;
        M2C_FIELD(actor, s32 *, 0x20) = M2C_FIELD(actor, u16 *, 0x16) << 16;
        Obj_anim_set(actor, 0xC, 0);
    } else {
        y = Obj_ground_height_get(actor);
        M2C_FIELD(actor, s16 *, 0x16) = y;
        M2C_FIELD(actor, s32 *, 0x20) = y << 16;
        actor[8] = 1;
        actor[9] = 0;
        M2C_FIELD(actor, s16 *, 0xA) = 0;
        Obj_anim_set(actor, 0, 0);
    }
    M2C_FIELD(actor, s16 *, 0x15E) = 0x4210;
}

M2C_UNK Sound_call2();
s32 Sight_probe_check();
void Actor_free();
void Obj_drops_row_spawn(void *, void *, s32);
s32 Actor03_patrol_pick();
s32 Actor03_damage_take();

typedef struct { s16 x, y, z, pad; } Vec16_80102600;

typedef struct {
    u8 kind, pad1, size, look;
    u8 pad4[0x34];
    Vec16_80102600 pos;
} Effect_80102600;

typedef struct {
    u16 flags;
    s16 count, timer, move, pause, total;
    u8 padC[0x18];
    u8 sight[0x10];
    s16 rest, wait, fuse;
    u8 pad3A[6];
    Effect_80102600 *effect;
} Work_80102600;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[5];
    u8 routine, stage, step;
    u8 padC[2];
    u8 blocked;
    u8 padF[5];
    Vec16_80102600 pos;
    u8 pad1C[0x52];
    s16 life;
    u8 pad70[0x110];
    Vec16_80102600 centre;
    u8 pad188[0x328 - 0x188];
    Work_80102600 work;
} Actor_80102600;

/* Mode 1: looks for the player (flag 0x10), takes a hit while flag 2 allows
   it, runs the action and, when the action says it is done (flag 1), picks the
   next one. A flinch at life 50 or less leads to the self-destruct action.
   Runs the countdowns; flag 0x40 is the death fuse, after which the actor
   blasts, drops its pickups and is removed. */
void Actor03_play(Actor_80102600 *actor) {
    extern void (*Actor03_act_tbl[])();
    Work_80102600 *work = &actor->work;

    if (!(actor->kind & 0x20) && ((s32 (*)(void *, void *))Sight_probe_check)(work->sight, actor) != 0) {
        work->flags |= 0x10;
    } else {
        work->flags &= ~0x10;
    }
    if (work->flags & 2) {
        ((s32 (*)(void *))Actor03_damage_take)(actor);
    }
    Actor03_act_tbl[actor->routine](actor);
    if (work->flags & 1) {
        switch (actor->routine) {
        case 1:
            actor->routine = actor->blocked;
            break;
        case 6:
            if (actor->life < 0x33) {
                actor->routine = 5;
            } else if (work->flags & 0x10) {
                actor->routine = 9;
            } else {
                ((s32 (*)(void *))Actor03_patrol_pick)(actor);
            }
            break;
        default:
            if (work->flags & 0x10) {
                actor->routine = 9;
            } else {
                ((s32 (*)(void *))Actor03_patrol_pick)(actor);
            }
            break;
        }
        *(s16 *)&actor->stage = 0;
        actor->kind &= ~0x40;
        work->flags &= ~1;
    }
    if (work->rest != 0) {
        work->rest--;
    }
    if (work->wait != 0) {
        work->wait--;
    }
    if (work->total != 0) {
        work->total--;
    }
    if ((work->flags & 0x40) && --work->fuse < 0) {
        work->effect = ((void *(*)(void))Effect_alloc)();
        if (work->effect != 0) {
            work->effect->kind = 5;
            work->effect->size = 0x80;
            work->effect->look = 0x41;
            work->effect->pos = actor->pos;
        }
        ((void (*)(void *))Actor_free)(actor);
        ((void (*)(void *, void *, s32))Obj_drops_row_spawn)(actor, &actor->centre, work->move);
        ((void (*)(s32, void *))Sound_call2)(0xA1, &actor->centre);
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
 * These bodies recur across the whole game -- Actor03_free alone has 144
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

s32  Camera_in_move(void);
s16  Angle_turn_step(s16, s16, s16);
void Vec_offset_by_heading(OFS *, s16, s16, s32, s32);
s32  MojiTaskExec2(s32, s32);

/* Mode 2: gives the actor's slot back. */
void Actor03_free(void) {
    Actor_free();
}

/* Action 0: wait. Stands for 30 frames and is done. With variant bit 0x80 it
   lies in wait instead, until the player comes near or it is hit (or, with
   variant bit 0x20, until a story flag is set), then starts action 3. */
void Actor03_act_wait(u8 *actor) {
    u16 *state = (u16 *)(actor + 0x328);
    s32 ready;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        if (actor[3] & 0x80) {
            actor[0xA] = 2;
        }
        actor[0xAC] = 0;
        *(s16 *)(actor + 0x32C) = 0x1E;
        *(s16 *)(actor + 0x330) = 0;
        actor[3] &= 0x7F;
    case 1:
        if ((s16)--state[2] < 0) {
            state[0] |= 1;
        }
        break;
    case 2:
        *(u16 *)(actor + 0x328) |= 0x20;
        if (actor[3] & 0x20) {
            ready = Sce_flag_test(*(u16 *)(actor + 0x362));
        } else {
            if (*(u32 *)(actor + 0x80) <= 0x31FFFF) {
                goto advance;
            }
            ready = *(s32 *)(actor + 0x33C) & 0xFFFFFF;
        }
        if (ready) {
        advance:
            actor[9] = 3;
            *(s16 *)(actor + 0xA) = 0;
        }
        break;
    }
}

s32 Vec_turn_step(s32, s32, s16, M2C_UNK);

/* Action 1: turn. Takes an eighth of the angle to the player as the rate, then
   turns toward the player for 8 frames and is done. */
void Actor03_act_turn(void *arg) {
    typedef struct {
        u16 flags;
        u8 pad2[2];
        s16 timer;
        u8 pad6[2];
        s16 count;
        u8 padA[0x3A];
        s16 turn;
    } Work_80106568;
    typedef struct {
        u8 pad0[0xA];
        u8 step;
        u8 padB[9];
        s16 pos[4];
        u8 pad1C[0x3A];
        s16 angle;
        u8 pad58[0xE];
        s16 speed;
        u8 pad68[0x44];
        u8 action;
        u8 padAD[0x27B];
        Work_80106568 work;
    } Actor_80106568;
    Actor_80106568 *actor = arg;
    Work_80106568 *work = &actor->work;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        actor->action = 1;
        actor->speed = (u32)(((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor->pos, (void *)&Player_pos, actor->angle, 0x800) < 0
            ? -((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor->pos, (void *)&Player_pos, actor->angle, 0x800)
            : ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor->pos, (void *)&Player_pos, actor->angle, 0x800)) >> 3;
        work->timer = 8;
        work->count = 0;
    case 1:
        if (--work->timer < 0) {
            work->flags |= 1;
        }
        work->turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor->pos, (void *)&Player_pos, actor->angle, actor->speed);
        actor->angle = (actor->angle + work->turn) & 0xFFF;
        break;
    }
}

#include "stage_effect_vec.h"
#include "stage_guard_state.h"
#ifndef ABS
#define ABS(x) ((x) < 0 ? -(x) : (x))
#endif
/* Action 2: walk. Moves forward, turning by the rate the pick chose. A wall or
   a floor step over 32 sends it to the turn action, followed by shooting if it
   has seen the player and more walking if not. Done once it sees the player. */
void Actor03_act_walk(u8 *actor) {
    GuardState *state = (GuardState *) (actor + 0x328);
    s16 height;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 1;
        *(s16 *) (actor + 0x330) = 0;
    case 1:
        if (*(s8 *) (actor + 0xA6) == 1) {
            Sound_call2(0xB0, actor + 0x14);
        }
        *(u16 *) (actor + 0x56) = (*(u16 *) (actor + 0x56) + *(u16 *) (actor + 0x66)) & 0xFFF;
        Obj_move_by_heading(actor, 0x34, 0, 0);
        state->hit = Obj_map_collide(actor);
        height = Obj_ground_height_get(actor);
        *(s16 *) (actor + 0x16) = height;
        *(s32 *) (actor + 0x20) = height << 0x10;
        if (ABS(*(s16 *) (actor + 0x16) - *(s16 *) (actor + 0x2E)) > 0x20) {
            *(EffectVecS *) (actor + 0x14) = *(EffectVecS *) (actor + 0x2C);
            *(EffectVecL *) (actor + 0x1C) = *(EffectVecL *) (actor + 0x34);
            actor[9] = 1;
            *(s16 *) (actor + 0xA) = 0;
            if (state->flags & 0x10) {
                actor[0xE] = 4;
            } else {
                actor[0xE] = 2;
            }
        } else if (state->hit & 0xF00) {
            actor[9] = 1;
            *(s16 *) (actor + 0xA) = 0;
            if (state->flags & 0x10) {
                actor[0xE] = 4;
            } else {
                actor[0xE] = 2;
            }
        } else if (state->flags & 0x10) {
            state->flags |= 1;
        }
        break;
    }
}

RODATA_FILE(03);
s32 Vec_turn_step(s32, s32, s16, M2C_UNK);
void Obj_move_by_heading(void *, s32, s32, s32);
s32 Obj_map_collide();
void Actor_free(u8 *);

typedef struct { s16 x, y, z, pad; } Vec16_80106850;
typedef struct { s32 x, y, z, pad; } Vec32_80106850;

typedef struct {
    u8 pad0[0xA];
    u8 pause;
    u8 padB[5];
} Move_80106850;

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer, move, pause;
    u8 padA[0xA];
    s32 hit;
    u8 pad18[0x1C];
    s16 rest;
    u8 pad36[0xE];
    s16 turn;
    u8 pad46[2];
    s32 ground;
} Work_80106850;

typedef struct {
    u8 pad0[2];
    u8 moveSet, bits;
    u8 pad4[5];
    u8 routine, stage, sub;
    u8 padC;
    u8 wait;
    u8 padE[6];
    Vec16_80106850 pos;
    Vec32_80106850 fixed;
    Vec16_80106850 prevPos;
    Vec32_80106850 prevFixed;
    u8 pad44[0x12];
    s16 angle;
    u8 pad58[0xC];
    s16 turnRate;
    u8 pad66[0xAC - 0x66];
    u8 action;
    u8 padAD[0x328 - 0xAD];
    Work_80106850 work;
} Actor_80106850;

#define ABS_80106850(x) ((x) < 0 ? -(x) : (x))

/* Action 3: rush attack. A short wind-up, then it runs along the floor,
   turning toward the player only in the last 4 frames. The contact attack goes
   off once it connects, which leads to action 6. A floor step over 32 puts it
   back and drops it into action 8; variant bit 0x20 removes it at the end. */
void Actor03_act_attack_rush(Actor_80106850 *actor) {
    Work_80106850 *work = &actor->work;

    if (actor->work.hit & 0x2000000) {
        actor->work.pause = 0;
    }
    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 2;
        actor->turnRate = 0;
        work->timer = 5;
        work->pause = ((Move_80106850 *)(*(u8 ***)&Actor_param_tbl)[actor->moveSet])[work->move].pause;
    case 1:
        if (--work->timer >= 0) {
            break;
        }
        actor->stage = 2;
        work->timer = 5;
    case 2:
        if (--work->timer > 0) {
            break;
        }
        actor->stage = 3;
        ((void (*)(s32, void *))Sound_call2)(0xB4, &actor->pos);
        if (work->flags & 0x20) {
            work->timer = (s8)actor->wait;
            work->flags &= ~0x20;
        } else {
            work->timer = 0x2D;
        }
        break;
    case 3:
        if (work->timer < 4) {
            actor->stage = 4;
            actor->turnRate = 0x100;
        }
    case 4:
        if (--work->timer < 0) {
            actor->stage = 5;
            actor->action++;
            work->timer = 0xA;
            work->pause = 0;
        } else {
            if (work->hit & 0x2000000) {
                actor->routine = 6;
                *(s16 *)&actor->stage = 0;
                break;
            }
            work->turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, &Player_pos, actor->angle, actor->turnRate);
            actor->angle = (actor->angle + work->turn) & 0xFFF;
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x300, 0, 0);
            work->ground = ((s32 (*)(void *))Obj_map_collide)(actor);
            actor->pos.y = ((s32 (*)(void *))Obj_ground_height_get)(actor);
            actor->fixed.y = actor->pos.y << 16;
            if (ABS_80106850(actor->pos.y - actor->prevPos.y) > 0x20) {
                actor->routine = 8;
                *(s16 *)&actor->stage = 0;
                actor->bits |= 0x40;
                actor->pos = actor->prevPos;
                actor->fixed = actor->prevFixed;
                work->timer = -1;
            }
            if (work->ground & 0xF00) {
                work->timer = -1;
            }
            break;
        }
    case 5:
        if (actor->bits & 0x20) {
            ((void (*)(void *))Actor_free)(actor);
        }
        if (--work->timer < 0) {
            work->rest = 0x1E;
            work->flags |= 1;
        }
        break;
    }
}
#undef ABS_80106850

void Actor03_shot_spawn();

typedef struct { s16 x, y, z, pad; } Vec16_80102FC0;
typedef struct { s32 x, y, z, pad; } Vec32_80102FC0;

typedef struct {
    u8 pad0[0xC];
    u8 rest;
    u8 padD[3];
} Move_80102FC0;

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer, move, pause;
    u8 padA[0x2A];
    s16 rest;
} Work_80102FC0;

typedef struct {
    u8 pad0[2];
    u8 moveSet;
    u8 pad3[7];
    u8 stage;
    u8 padB[9];
    Vec16_80102FC0 pos;
    Vec32_80102FC0 fixed;
    Vec16_80102FC0 prevPos;
    Vec32_80102FC0 prevFixed;
    u8 pad44[0xAC - 0x44];
    u8 action;
    u8 padAD[0x328 - 0xAD];
    Work_80102FC0 work;
} Actor_80102FC0;

#define ABS_80102FC0(x) ((x) < 0 ? -(x) : (x))

/* Moves the actor along the way it faces, puts it on the ground, and puts
   it back where it was if the ground changed height by more than 32. It is
   written out at each of its three uses, as the original's layout shows. */
#define SLIDE_80102FC0(actor, speed) \
    ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, speed, 0, 0); \
    ((s32 (*)(void *))Obj_map_collide)(actor); \
    actor->pos.y = ((s32 (*)(void *))Obj_ground_height_get)(actor); \
    actor->fixed.y = actor->pos.y << 16; \
    if (ABS_80102FC0(actor->pos.y - actor->prevPos.y) > 0x20) { \
        actor->pos = actor->prevPos; \
        actor->fixed = actor->prevFixed; \
    }

/* Action 4: shoot. Steps back for 13 frames, waits (not with the second
   parameter row), fires one shot, recoils, steps forward again and sets the
   rest time before it may shoot again. A move over a floor step is undone. */
void Actor03_act_shoot(Actor_80102FC0 *actor) {
    Work_80102FC0 *work = &actor->work;

    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 0x15;
        work->timer = 0xD;
        work->pause = 0;
        ((void (*)(s32, void *))Sound_call2)(0xB1, &actor->pos);
    case 1:
        if (--work->timer < 0) {
            actor->stage = 2;
            if (work->move != 0) {
                work->timer = 0;
            } else {
                work->timer = 0x10;
            }
        } else {
            SLIDE_80102FC0(actor, -0x70);
            break;
        }
    case 2:
        if (--work->timer > 0) {
            break;
        }
        actor->stage = 3;
        actor->action++;
        work->timer = 0xB;
        ((void (*)(void *))Actor03_shot_spawn)(actor);
        break;
    case 3:
        if (--work->timer < 0) {
            actor->stage = 4;
            work->timer = 6;
        } else {
            SLIDE_80102FC0(actor, -work->timer << 5);
            break;
        }
    case 4:
        if (--work->timer < 0) {
            work->rest = ((Move_80102FC0 *)(*(u8 ***)&Actor_param_tbl)[actor->moveSet])[work->move].rest;
            work->flags |= 1;
            break;
        }
        SLIDE_80102FC0(actor, 0xE0);
        break;
    }
}
#undef SLIDE_80102FC0
#undef ABS_80102FC0

void Vec_fixed_to_short(void *, void *);
s32 rsin(s32);
s32 rcos(s32);

typedef struct { s16 x, y, z, pad; } Vec16_8010324C;
typedef struct { s32 x, y, z, pad; } Vec32_8010324C;

typedef struct {
    u8 pad0[0xA];
    u8 pause;
    u8 padB[5];
} Move_8010324C;

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer, move, pause;
    u8 padA[0xA];
    s32 hit;
    u8 pad18[0x20];
    s16 x38;
    u8 pad3A[0xE];
    s32 ground;
} Work_8010324C;

typedef struct {
    u8 pad0[2];
    u8 moveSet;
    u8 pad3[7];
    u8 stage;
    u8 padB[9];
    Vec16_8010324C pos;
    Vec32_8010324C fixed;
    u8 pad2C[0x18];
    s16 speedX, speedY, speedZ;
    u8 pad4A[4];
    s16 gravity;
    u8 pad50[6];
    s16 angle;
    u8 pad58[0x16];
    s16 power;
    u8 pad70[0x36];
    s8 frame;
    u8 padA7[5];
    u8 action;
    u8 padAD[0x328 - 0xAD];
    Work_8010324C work;
} Actor_8010324C;

/* Action 5: self-destruct. With its contact attack on it pauses for 15 frames,
   then slides forward the way it faced at the start, bouncing off walls, until
   it connects or 115 frames in all pass; then its life is set to 0 and the death
   fuse starts. The starting speeds are shifted
   as unsigned values: the original uses a logical shift there. */
void Actor03_act_self_destruct(Actor_8010324C *actor) {
    Work_8010324C *work = &actor->work;

    if (actor->work.hit & 0x2000000) {
        actor->work.pause = 0;
    }
    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 4;
        actor->speedX = (u32)-((s32 (*)(s32))rsin)(actor->angle) >> 7;
        actor->speedY = 0x20;
        actor->gravity = 0x10;
        actor->speedZ = (u32)-((s32 (*)(s32))rcos)(actor->angle) >> 7;
        actor->work.timer = 0x73;
        actor->work.pause = ((Move_8010324C *)(*(u8 ***)&Actor_param_tbl)[actor->moveSet])[actor->work.move].pause;
        actor->work.flags &= ~8;
    case 1:
        if (actor->frame == 1) {
            ((void (*)(s32, void *))Sound_call2)(0xB5, &actor->pos);
        }
        if (--work->timer < 0 || (work->hit & 0x2000000)) {
            work->pause = 0;
            actor->stage = 2;
            work->timer = 2;
        } else {
            if (actor->power <= 0) {
                work->flags |= 1;
                break;
            }
            if (work->timer < 100) {
                actor->fixed.x += actor->speedX << 16;
                if (actor->pos.y != ((s32 (*)(void *))Obj_ground_height_get)(actor)) {
                    actor->fixed.y += actor->speedY << 16;
                    actor->speedY += actor->gravity;
                } else {
                    actor->speedY = 0x20;
                }
                actor->fixed.z += actor->speedZ << 16;
                ((void (*)(void *, void *))Vec_fixed_to_short)(&actor->fixed, &actor->pos);
            }
            if ((work->ground = ((s32 (*)(void *))Obj_map_collide)(actor)) != 0) {
                if (work->ground & 0xF00) {
                    ((void (*)(s32, void *))Sound_call2)(0xDE, &actor->pos);
                }
                if (work->ground & 0x100) {
                    actor->speedX = -__builtin_abs(actor->speedX);
                } else if (work->ground & 0x200) {
                    actor->speedX = __builtin_abs(actor->speedX);
                }
                if (work->ground & 0x400) {
                    actor->speedZ = -__builtin_abs(actor->speedZ);
                } else if (work->ground & 0x800) {
                    actor->speedZ = __builtin_abs(actor->speedZ);
                }
            }
            break;
        }
    case 2:
        if (--work->timer < 0) {
            actor->power = 0;
            work->x38 = 0;
            work->flags |= 0x41;
        }
        break;
    }
}

/* Action 6: flinch. For 10 frames it sinks faster and faster, and it is done
   once that time is over and it is on the floor. Light hits lead here, and so
   does a rush attack that connects. */
void Actor03_act_flinch(u8 *actor) {
    u8 *mine = actor + 0x328;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 6;
        M2C_FIELD(actor, s16 *, 0x32C) = 0xA;
        M2C_FIELD(actor, s16 *, 0x330) = 0;
        /* fallthrough */
    case 1:
        if (--M2C_FIELD(mine, s16 *, 4) < 0) {
            actor[0xA] = 2;
        } else {
            M2C_FIELD(actor, s16 *, 0x46) = 0xA - M2C_FIELD(mine, s16 *, 4);
        }
        /* fallthrough */
    case 2:
        Obj_move_by_heading(actor, 0, M2C_FIELD(actor, s16 *, 0x46) << 7, 0);
        if ((Obj_map_collide(actor) & 0x1000) && M2C_FIELD(mine, s16 *, 4) < 0) {
            M2C_FIELD(mine, u16 *, 0) |= 1;
        }
        break;
    }
}

extern u8 Actor03_hurt_back_tbl[];
extern u8 D_80115AC5[];

typedef struct {
    u16 flags, pad2;
    s16 timer;
    u8 pad6[0x48 - 6];
    s32 hit;
} BounceState_80103654;

/* Action 7: knocked back. Thrown backward in up to five bounces, each timed by
   a table of byte pairs, with no hit sphere if its life is gone. After the last
   landing it is done if dead; if not, it turns toward the player for a while
   first. */
void Actor03_act_hurt_back(u8 *actor) {
    BounceState_80103654 *state = (BounceState_80103654 *)(actor + 0x328);
    s32 turn;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 7;
        *(s16 *)(actor + 0x44) = -0x10;
        state->timer = Actor03_hurt_back_tbl[0];
        *(s16 *)(actor + 0x330) = 0;
        state->flags &= 0xFFF7;
        if (*(s16 *)(actor + 0x6E) <= 0) {
            state->flags &= 0xFFFB;
        }
    case 1:
        if (state->timer < 0) {
            actor[0xA] = 2;
        }
    case 2:
        state->timer--;
        *(s16 *)(actor + 0x46) = (D_80115AC5[actor[0xB]] - state->timer) << 3;
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44) << 4, *(s16 *)(actor + 0x46) << 4, 0);
        state->hit = Obj_map_collide(actor);
        if (state->hit) {
            if (state->hit & 0xF00) {
                *(s16 *)(actor + 0x44) = 0;
            }
            if (state->hit & 0x1000) {
                Sound_call2(0xDE, actor + 0x14);
                actor[0xB] += 2;
                if (actor[0xB] < 0xA) {
                    actor[0xA] = 1;
                    *(s16 *)(actor + 0x44) = -0x10;
                    actor[0xAC]++;
                    state->timer = Actor03_hurt_back_tbl[actor[0xB]];
                    state->flags |= 8;
                } else if (*(s16 *)(actor + 0x6E) <= 0) {
                    state->flags |= 1;
                } else {
                    actor[0xA] = 3;
                    actor[0xAC] = 0x11;
                    state->timer = 0x12;
                }
            }
        }
        break;
    case 3:
        if ((s16)--*(u16 *)(actor + 0x32C) < 0) {
            *(u16 *)(actor + 0x328) |= 9;
        } else {
            turn = Vec_turn_step(actor + 0x14, &Player_pos, *(s16 *)(actor + 0x56), 0x80);
            *(s16 *)(actor + 0x36C) = turn;
            *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn) & 0xFFF;
        }
        break;
    }
}

extern u8 Actor03_hurt_forward_tbl[];
extern u8 Actor03_hurt_forward_slow_tbl[];

typedef struct { s16 x, y, z, pad; } Vec16_8010388C;

typedef struct {
    u8 pad0[0xB];
    u8 pause;
    u8 padC[4];
} Move_8010388C;

typedef struct {
    u16 flags;
    s16 count, timer, move, pause;
    u8 padA[0x32];
    u8 *steps;
    u8 pad40[4];
    s16 turn;
    u8 pad46[2];
    s32 hit;
} Work_8010388C;

typedef struct {
    u8 pad0[2];
    u8 moveSet, kind;
    u8 pad4[6];
    u8 stage, step;
    u8 padC[8];
    Vec16_8010388C pos;
    u8 pad1C[0x28];
    s16 speed, climb;
    u8 pad48[0xE];
    s16 angle;
    u8 pad58[0x16];
    s16 life;
    u8 pad70[0xAC - 0x70];
    u8 action;
    u8 padAD[0x328 - 0xAD];
    Work_8010388C work;
} Actor_8010388C;

/* Action 8: thrown forward. Bounces like the backward knockdown, then turns
   toward the player unless its life is gone. With variant bit 0x40 (set at the
   start, or by a rush off a floor step) it goes slower, from its own table,
   with its contact attack on. */
void Actor03_act_hurt_forward(Actor_8010388C *actor) {
    Work_8010388C *work = &actor->work;

    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 0xC;
        work->pause = 0;
        work->flags &= ~8;
        if (actor->kind & 0x40) {
            actor->speed = 8;
            work->steps = (u8 *)&Actor03_hurt_forward_slow_tbl;
            work->timer = work->steps[0];
            work->count = 7;
            work->pause = ((Move_8010388C *)(*(u8 ***)&Actor_param_tbl)[actor->moveSet])[work->move].pause;
        } else {
            actor->speed = 0x10;
            work->steps = (u8 *)&Actor03_hurt_forward_tbl;
            work->timer = work->steps[0];
        }
        if (actor->life <= 0) {
            work->flags &= ~4;
        }
    case 1:
        if (work->timer < 0) {
            actor->stage = 2;
        }
    case 2:
        work->timer--;
        actor->climb = (work->steps[actor->step + 1] - work->timer) << 3;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed << 4, actor->climb << 4, 0);
        work->hit = ((s32 (*)(void *))Obj_map_collide)(actor);
        if (work->hit == 0) {
            break;
        }
        if (work->hit & 0xF00) {
            actor->speed = 0;
        }
        if (work->hit & 0x1000) {
            ((void (*)(s32, void *))Sound_call2)(0xDE, &actor->pos);
            actor->step += 2;
            if (actor->step < 10) {
                actor->stage = 1;
                actor->action++;
                if (actor->kind & 0x40) {
                    actor->speed = 8;
                } else {
                    actor->speed = 0x10;
                }
                work->timer = work->steps[actor->step];
                work->flags |= 8;
            } else if (actor->life <= 0) {
                work->flags |= 1;
            } else {
                actor->stage = 3;
                actor->action = 0x11;
                work->timer = 0x12;
            }
        }
        break;
    case 3:
        if (--work->timer < 0) {
            work->flags |= 9;
        } else {
            work->turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, (void *)&Player_pos, actor->angle, 0x80);
            actor->angle = (actor->angle + work->turn) & 0xFFF;
        }
        break;
    }
}

s32 Vec_heading(void *, void *);

typedef struct { s16 x, y, z, pad; } Vec16_80103B58;
typedef struct { s32 x, y, z, pad; } Vec32_80103B58;

typedef struct {
    u16 flags;
    s16 count, timer, move, pause;
    u8 padA[0x2A];
    s16 rest, wait;
    u8 pad38[0xC];
    s16 turn, aim;
    s32 hit;
} Work_80103B58;

typedef struct {
    u8 pad0[9];
    u8 routine;
    u8 stage, step;
    u8 padC[2];
    u8 blocked;
    u8 padF[5];
    Vec16_80103B58 pos;
    Vec32_80103B58 fixed;
    Vec16_80103B58 prevPos;
    Vec32_80103B58 prevFixed;
    u8 pad44[0x12];
    s16 angle;
    u8 pad58[0x28];
    u32 range;
    u8 pad84[0x22];
    s8 frame;
    u8 padA7[5];
    u8 action;
    u8 padAD[0x328 - 0xAD];
    Work_80103B58 work;
} Actor_80103B58;

#define ABS_80103B58(x) ((x) < 0 ? -(x) : (x))

/* Action 9: chase. Walks toward the player. Starts the rush when far from a
   player it sees, the close attack when very near, and the shot when in range
   with each facing the other; a wall or a floor step leads to a turn and then
   the shot. Done when it has lost sight of the player. */
void Actor03_act_chase(Actor_80103B58 *actor) {
    Work_80103B58 *work = &actor->work;
    Vec16_80103B58 *pos;

    work->aim = ((s32 (*)(void *, void *))Vec_heading)((void *)&Player_pos, &actor->pos) - *(u16 *)&Player_heading;
    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 1;
        work->timer = 0x5A;
        work->pause = 0;
    case 1:
        pos = &actor->pos;
        if (actor->range > 0x480000 && (work->flags & 0x10)) {
            actor->routine = 3;
            *(s16 *)&actor->stage = 0;
            break;
        }
        work->turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(pos, (void *)&Player_pos, actor->angle, 0x20);
        actor->angle = (actor->angle + work->turn) & 0xFFF;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0x34, 0, 0);
        work->hit = ((s32 (*)(void *))Obj_map_collide)(actor);
        if (actor->frame == 1) {
            ((void (*)(s32, void *))Sound_call2)(0xB0, pos);
        }
        actor->pos.y = ((s32 (*)(void *))Obj_ground_height_get)(actor);
        actor->fixed.y = actor->pos.y << 16;
        if (ABS_80103B58(actor->pos.y - actor->prevPos.y) > 0x20) {
            actor->pos = actor->prevPos;
            actor->fixed = actor->prevFixed;
            actor->routine = 1;
            *(s16 *)&actor->stage = 0;
            actor->blocked = 4;
            break;
        }
        if (work->hit & 0xF00) {
            actor->routine = 1;
            *(s16 *)&actor->stage = 0;
            actor->blocked = 4;
            break;
        }
        if (work->wait == 0 && actor->range < 0x12000) {
            actor->routine = 0xA;
            *(s16 *)&actor->stage = 0;
            work->flags &= ~1;
            break;
        }
        if (work->rest == 0 && actor->range < 0x120000 && ABS_80103B58(work->turn) < 0x10
            && ((work->aim + 0x400) & 0xFFF) < 0x800) {
            actor->routine = 4;
            *(s16 *)&actor->stage = 0;
            break;
        }
        if (!(work->flags & 0x10)) {
            work->flags |= 1;
        }
        break;
    }
}
#undef ABS_80103B58

#ifndef ABS
#define ABS(x) ((x) < 0 ? -(x) : (x))
#endif
s32 Vec_turn_step(s32, s32, s16, M2C_UNK);
/* Close attack: walks at the player for 45 frames with animation 4 and a repeated sound,
   turning a little each frame. The hit sphere carries the attack from the parameter row
   meanwhile. A height change over 32 puts it back where it was. Entered when the player is
   very close; at the end it sets the wait before it can be entered again. */
void Actor03_act_attack_near(u8 *actor) {
    GuardState *state = (GuardState *) (actor + 0x328);
    s16 height;
    s16 turn;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 4;
        *(s16 *) (actor + 0x32C) = 0x2D;
        *(s16 *) (actor + 0x330) = ((u8 *) (*(s16 *) (actor + 0x32E) * 0x10 + Actor_param_tbl[actor[2]]))[0xA];
    case 1:
        if (*(s8 *) (actor + 0xA6) == 1) {
            Sound_call2(0xB5, actor + 0x14);
        }
        if ((s16) --state->timer <= 0) {
            state->reload = 0x2D;
            state->flags |= 1;
        }
        turn = ((s32 (*)(void *, void *, s32, s32)) Vec_turn_step)(actor + 0x14, &Player_pos, *(s16 *) (actor + 0x56), 0x20);
        state->turn = turn;
        *(u16 *) (actor + 0x56) = (*(u16 *) (actor + 0x56) + turn) & 0xFFF;
        Obj_move_by_heading(actor, 0x34, 0, 0);
        state->hit = Obj_map_collide(actor);
        height = Obj_ground_height_get(actor);
        *(s16 *) (actor + 0x16) = height;
        *(s32 *) (actor + 0x20) = height << 0x10;
        if (ABS(*(s16 *) (actor + 0x16) - *(s16 *) (actor + 0x2E)) > 0x20) {
            *(EffectVecS *) (actor + 0x14) = *(EffectVecS *) (actor + 0x2C);
            *(EffectVecL *) (actor + 0x1C) = *(EffectVecL *) (actor + 0x34);
        }
        break;
    }
}

extern u8 Actor03_patrol_weight_tbl[];

/* Picks what to do without a target, from the frame's random number and four
   weights: walk straight, walk curving one way or the other, or wait. */
s32 Actor03_patrol_pick(u8 *actor) {
    s16 sum = 0;
    s16 i;
    s32 roll = M2C_FIELD(actor, u16 *, 0x32A) & 0xF;

    for (i = 0; i < 4; i++) {
        sum += Actor03_patrol_weight_tbl[i];
        if (roll < sum) {
            break;
        }
    }
    actor[9] = 2;
    M2C_FIELD(actor, s16 *, 0xA) = 0;
    switch (i) {
    case 0:
        M2C_FIELD(actor, s16 *, 0x66) = 0;
        break;
    case 1:
        M2C_FIELD(actor, s16 *, 0x66) = 0x10;
        break;
    case 2:
        M2C_FIELD(actor, s16 *, 0x66) = -0x10;
        break;
    default:
        actor[9] = 0;
        break;
    }
    return 1;
}

M2C_UNK Vec_move_by_heading(void *, void *, s16, M2C_UNK, s32, s32);
s8 *Shot_alloc();

/* Fires one shot from above the actor, along its facing: shot kind 6 with a
   sound, or kind 9 variant 3 with the second parameter row. The shot is kept
   at actor + 0x374 and moved ahead before its first frame. */
void Actor03_shot_spawn(void *actor) {
    s8 *shot;
    void *placed;
    void *moved;
    void *work;

    shot = Shot_alloc();
    work = actor + 0x328;
    M2C_FIELD(actor, s8 **, 0x374) = shot;
    if (shot != NULL) {
        *shot = 1;
        if (M2C_FIELD(actor, s16 *, 0x32E) == 0) {
            M2C_FIELD(M2C_FIELD(actor, s8 **, 0x374), s8 *, 2) = 6;
            M2C_FIELD(M2C_FIELD(actor, s8 **, 0x374), s8 *, 3) = 0;
            M2C_FIELD(M2C_FIELD(actor, s8 **, 0x374), s32 *, 0x20) = (s32) (M2C_FIELD(actor, s32 *, 0x20) + 0xFFC40000);
            M2C_FIELD(M2C_FIELD(actor, s8 **, 0x374), s32 *, 0x9C) = 0x20;
            M2C_FIELD(M2C_FIELD(actor, s8 **, 0x374), s32 *, 0xA0) = 0x10;
            Sound_call2(0xB2, actor + 0x14);
        } else {
            M2C_FIELD(M2C_FIELD(actor, s8 **, 0x374), s8 *, 2) = 9;
            M2C_FIELD(M2C_FIELD(actor, s8 **, 0x374), s8 *, 3) = 3;
            M2C_FIELD(M2C_FIELD(actor, s8 **, 0x374), s32 *, 0x20) = (s32) (M2C_FIELD(actor, s32 *, 0x20) + 0xFFB00000);
        }
        M2C_FIELD(M2C_FIELD(work, void **, 0x4C), s32 *, 0x1C) = (s32) M2C_FIELD(actor, s32 *, 0x1C);
        M2C_FIELD(M2C_FIELD(work, void **, 0x4C), s32 *, 0x24) = (s32) M2C_FIELD(actor, s32 *, 0x24);
        M2C_FIELD(M2C_FIELD(work, void **, 0x4C), u16 *, 0x64) = (u16) M2C_FIELD(actor, u16 *, 0x56);
        placed = M2C_FIELD(work, void **, 0x4C);
        Vec_fixed_to_short(placed + 0x1C, placed + 0x14);
        moved = M2C_FIELD(work, void **, 0x4C);
        Vec_move_by_heading(moved + 0x14, moved + 0x1C, (s16) M2C_FIELD(moved, u16 *, 0x64), 0x6E0, 0, 0);
    }
}

extern u8 Actor03_zero_vec[];

typedef struct { s16 x, y, z, flag; } Vec16_801041B0;

typedef struct {
    u8 pad0[9];
    u8 limit;
    u8 padA[6];
} Move_801041B0;

typedef struct {
    u16 flags;
    s16 count, timer, move, pause, total;
    u8 padC[8];
    s32 hit;
    u8 pad18[4];
    Vec16_801041B0 from;
    u8 pad24[0x20];
    s16 turn;
} Work_801041B0;

typedef struct {
    u8 pad0[2];
    u8 moveSet, kind;
    u8 pad4[5];
    u8 routine, stage, step;
    u8 padC[8];
    Vec16_801041B0 pos;
    u8 pad1C[0x3A];
    s16 angle;
    u8 pad58[0x16];
    s16 life;
    u8 pad70[0x42];
    s16 lifeBefore;
    u8 padB4[0xAA];
    s16 flash;
    u8 pad160[0x328 - 0x160];
    Work_801041B0 work;
} Actor_801041B0;

#define LIMIT_801041B0 (((Move_801041B0 *)(*(u8 ***)&Actor_param_tbl)[actor->moveSet])[work->move].limit)

/* Takes this frame's hit: low 24 bits are damage, and a hit without the bits
   0x38000000 only makes a sound. At life 0 the death fuse starts. While flag 8
   is set, a heavy hit or enough added damage throws the actor back or forward
   by the side it came from, and less makes it flinch (first parameter row
   only). */
s32 Actor03_damage_take(Actor_801041B0 *actor) {
    Work_801041B0 *work = &actor->work;
    Vec16_801041B0 *pos;
    s32 damage;

    damage = work->hit & 0xFFFFFF;
    if (damage != 0) {
        if (work->hit & 0x38000000) {
            actor->lifeBefore = actor->life;
            actor->life -= damage;
            if (actor->life <= 0) {
                work->flags = (work->flags & ~2) | 0x48;
                damage = LIMIT_801041B0;
            }
            if (work->flags & 8) {
                work->total += damage;
                if (!(work->hit & 0x20000000) && work->total < LIMIT_801041B0) {
                    if (work->move == 0) {
                        if (actor->routine != 6) {
                            *(s16 *)&actor->stage = 0;
                        }
                        actor->routine = 6;
                    }
                    ((void (*)(s32, void *))Sound_call2)(0xA0, &actor->pos);
                } else if (actor->routine == 5) {
                    ((void (*)(s32, void *))Sound_call2)(0xA0, &actor->pos);
                } else {
                    pos = &actor->pos;
                    ((void (*)(s32, void *))Sound_call2)(0xA2, pos);
                    if (work->from.flag & 1) {
                        work->turn = ((s32 (*)(void *, void *))Vec_heading)(pos, &work->from);
                        if (((actor->angle - work->turn + 0x400) & 0xFFF) < 0x800) {
                            actor->routine = 7;
                            actor->angle = work->turn;
                        } else {
                            actor->routine = 8;
                            actor->angle = (work->turn + 0x800) & 0xFFF;
                        }
                    } else {
                        work->turn = ((s32 (*)(void *, void *))Vec_heading)((void *)&Actor03_zero_vec, &work->from);
                        if (((work->turn - actor->angle + 0x400) & 0xFFF) < 0x800) {
                            actor->routine = 8;
                            actor->angle = work->turn;
                        } else {
                            actor->routine = 7;
                            actor->angle = (work->turn + 0x800) & 0xFFF;
                        }
                    }
                    *(s16 *)&actor->stage = 0;
                    work->total = 0;
                }
            } else if (!(work->hit & 0x20000000) && work->total < LIMIT_801041B0) {
                ((void (*)(s32, void *))Sound_call2)(0xA0, &actor->pos);
            } else if (actor->routine != 5) {
                ((void (*)(s32, void *))Sound_call2)(0xA2, &actor->pos);
            } else {
                ((void (*)(s32, void *))Sound_call2)(0xA0, &actor->pos);
            }
            actor->flash = 0x7FFF;
            actor->kind &= ~0x40;
        } else {
            ((void (*)(s32, void *))Sound_call2)(0xA3, &actor->pos);
        }
    }
    return 1;
}
#undef LIMIT_801041B0

extern void (*D_80115AF4[])(UpdateActor *);

/* Actor kind 0x35, once a frame: keeps the last pose, runs the routine picked by the variant (byte 3) and
   queues the shadow while drawn. */
void Actor35_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_80115AF4[actor->pad3[0]](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 12, 0x200, 0);
    }
}

void Obj_model_set(u8 *, s32);
void Sight_probe_init(u8 *, s32, s32);
typedef struct { u8 b[8]; } Bytes8_80106974;
Bytes8_80106974 *Actor35_offset_by_heading(Bytes8_80106974 *, s32, s32, s32, s32);
extern u8 Actor35_solid_shape[];
extern u8 Actor35_body_box[];

/* Common set-up of both variants: model, scale, colour, floor height, solid shape and body box, the centre
   of the hit sphere (behind and above the position), its attack word, sight probe and life from
   Actor_param_tbl. */
void Actor35_init(u8 *actor) {
    Bytes8_80106974 offset;
    s32 life;

    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x64) = 0x40;
    actor[0] |= 6;
    Obj_model_set(actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x20) = (*(s16 *)(actor + 0x16) = Obj_ground_height_get(actor)) << 16;
    *(void **)(actor + 0x78) = Actor35_body_box;
    *(void **)(actor + 0x10) = Actor35_solid_shape;
    *(s16 *)(actor + 0x44) = 0xA;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x48) = 0;
    actor[0x74] = 0;
    *(s16 *)(actor + 0x308) = 0;
    *(Bytes8_80106974 *)(actor + 0x310) = *(Bytes8_80106974 *)(actor + 0x14);
    *(s16 *)(actor + 0x318) = -0x30;
    *(s16 *)(actor + 0x31A) = -0x48;
    *(s16 *)(actor + 0x31E) = 0x48;
    *(s16 *)(actor + 0x31C) = 0;
    *(s32 *)(actor + 0x30C) = 0x08880000;
    *(s16 *)(actor + 0x30A) = 0;
    Sight_probe_init(actor + 0x328, 0, -0x60);
    Actor35_offset_by_heading(&offset, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x318), *(s16 *)(actor + 0x31A), *(s16 *)(actor + 0x31C));
    *(Bytes8_80106974 *)(actor + 0x310) = offset;
    *(u16 *)(actor + 0x310) += *(u16 *)(actor + 0x14);
    *(u16 *)(actor + 0x312) += *(u16 *)(actor + 0x16);
    *(u16 *)(actor + 0x314) += *(u16 *)(actor + 0x18);
    life = Actor_param_tbl[actor[2]][8];
    actor[9] = 0;
    *(s16 *)(actor + 0x6E) = life;
    *(s16 *)(actor + 0xB0) = life;
    *(s16 *)(actor + 0xB2) = life;
}

RODATA_FILE(04);
void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
s32 Pl_control_take_try(void *);
void Talk_start(void *, s32, s32, s32);
s32 Actor35_full_check(void *arg0);
s32 Actor35_front_check(u8 *actor);
void Text_found_start(s32, s32, s32, s32);

/* At actor + 0x308. Bit 0x02 of `flags`: the player can not take what is on
   offer, so the giving steps are skipped. `hit` is what the engine reports for
   the actor's hit box. */
typedef struct {
    u16 flags;
    u8 pad2[0x18 - 2];
    s32 hit;
} TalkState_80108290;

/* Variant 0: an object the player examines that hands something over. actor[8] is the step: set up,
   wait to be examined, hold the player, open (skipped once emptied), give, close, let the player go.
   Byte 0xD says what: 0 only shows message byte 0xE; 1 message 0; bit 0x80 money (low 7 bits and byte 0xE);
   else thing number 0xE (-1 is nothing). Byte 0xC + 0x400 is the story flag set when money or a thing is given.
   `kind` and `item` are one-byte variables also tested as whole numbers, which keeps the stack frame. */
void Actor35_give_run(u8 *actor) {
    TalkState_80108290 *state = (TalkState_80108290 *)(actor + 0x308);
    u8 *player = (u8 *)&Player_work;
    s8 kind;
    s8 item;
    s32 amount;

    switch (actor[8]) {
    case 0:
        Actor35_init(actor);
        actor[8]++;
    case 1:
        if (Actor35_full_check(actor) & 0xFF) {
            Obj_anim_set(actor, 0, 0);
        } else {
            Obj_anim_set(actor, 2, 0x10);
            state->flags |= 2;
        }
        actor[8]++;
    case 2:
        if (*(u8 **)(player + 0x184) == actor) {
            if (Actor35_front_check(actor) & 0xFF) {
                actor[8]++;
            } else {
                *(u8 **)(player + 0x184) = NULL;
            }
        }
        break;
    case 3:
        if (((s32 (*)(void *))Pl_control_take_try)(player) != 0) {
            player[8] = 3;
            player[9] = 0;
            player[0x448] = 0x30;
            *(s32 *)(player + 0xC) = 0;
            Obj_work_flag_change(0x3FE, 1);
            actor[0] |= 1;
            actor[6] |= 1;
            actor[8]++;
        }
        break;
    case 4:
        actor[8]++;
        break;
    case 5:
        if (!(state->flags & 2)) {
            Obj_anim_set(actor, 1, 0);
            Sound_call2(0x103, actor + 0x14);
        } else {
            actor[8]++;
        }
        actor[8]++;
        break;
    case 7:
        if (Actor35_full_check(actor) & 0xFF) {
            kind = actor[0xD];
            if (kind == 0) {
                Talk_start(actor + 0x14, 2, 0, (s8)actor[0xE]);
            } else if (kind == 1) {
                Talk_start(actor + 0x14, 2, 0, 0);
            } else if (kind & 0x80) {
                /* Times ten, then a tenth: written as one expression the
                   compiler cancels the two, and the original does both. */
                amount = (((kind & 0x7F) << 8) | actor[0xE]) * 10;
                Text_found_start(2, 1, amount / 10, 0);
                Sce_flag_on((s8)actor[0xC] + 0x400);
            } else {
                item = actor[0xE];
                if (item == -1) {
                    Text_found_start(2, 2, 0, 0);
                } else {
                    if ((s8)actor[0xC] == 0x40 || (s8)actor[0xC] == 0x42) {
                        Talk_start(actor + 0x14, 2, 0, 0xC);
                    } else {
                        Text_found_start(2, 0, (u8)item, 0);
                    }
                    Sce_flag_on((s8)actor[0xC] + 0x400);
                    player[0x448] = 0x35;
                }
            }
        } else {
            Text_found_start(2, 2, 0, 0);
        }
        actor[8]++;
        break;
    case 8:
        if (!(*(s32 *)&Moji_flag & 0x08000000)) {
            if (!(state->flags & 2)) {
                Obj_anim_set(actor, 2, 0);
                Sound_call2(0x104, actor + 0x14);
            } else {
                actor[8]++;
            }
            actor[8]++;
        }
        break;
    case 6:
    case 9:
        if ((s8)actor[0xA7] < 0) {
            actor[8]++;
        }
        Obj_anim_step((void *)actor);
        break;
    case 10:
        Obj_work_flag_change(0x3FE, 2);
        ((void (*)(void *))Pl_control_return)(player);
        *(u8 **)(player + 0x184) = NULL;
        player[0] |= 2;
        state->flags &= 0xFFFD;
        actor[8] = 1;
        break;
    }
    Obj_solid_add((void *)actor, 1, 0, 0);
    Hit_sphere_add(actor + 0x14, 0x28, 0, 0x8000, actor[1], &state->hit, 0x04000000, 0, 0x80);
    state->hit = 0;
}

extern s32 (*Actor35_trap_mode_tbl[])();

/* Variant 1, the same object as a trap: flies the sight probe (from mode 1 on), runs the mode routine, then
   queues the solid object test while unopened, or adds its hit sphere once opened. */
void Actor35_trap_run(UpdateActor *arg0) {
    u8 *work;
    u16 flags;

    arg0->prevAction = arg0->action;
    work = (u8 *)arg0 + 0x308;
    arg0->x15E = 0x4210;
    if (arg0->routine != 0) {
        if (Sight_probe_check((u8 *)arg0 + 0x328, arg0) != 0) {
            flags = *(u16 *)work | 1;
        } else {
            flags = *(u16 *)work & 0xFFFE;
        }
        *(u16 *)((u8 *)arg0 + 0x308) = flags;
    }
    Actor35_trap_mode_tbl[arg0->routine](arg0);
    if (arg0->routine == 0) {
        Obj_solid_add(arg0, 1, -1, 0x01000000);
    } else {
        Hit_sphere_add(work + 8, *(s16 *)(work + 0x16), 0, 0x8000, arg0->x1, work + 0x18, *(s32 *)(work + 4), 0, 0);
    }
    if (arg0->prevAction == arg0->action) {
        Obj_anim_step(arg0);
    }
    *(s32 *)(work + 0x18) = 0;
}

s32 MojiTaskExec();
extern s32 D_8008CE74;

typedef struct {
    s32 unk0;
    s32 item;
} Work_80107060;

typedef struct {
    u8 pad0[8];
    u8 state, step;
    u8 timer;
    u8 padB[0x14 - 0xB];
    s16 pos[4];
    u8 pad1C[0x308 - 0x1C];
    Work_80107060 work;
} Actor_80107060;

typedef struct {
    u8 pad0[0x184];
    void *target;
} Player_80107060;

/* Trap mode 0: sets up, waits to be examined from the front, shows message 4 and opens. Then goes to mode 1
   with a 45 frame pause and arms the hit sphere with a new attack word. */
void Actor35_trap_wait(Actor_80107060 *actor) {
    Player_80107060 *player = (Player_80107060 *)&Player_work;
    Work_80107060 *work = &actor->work;

    switch (actor->step) {
    case 0:
        ((void (*)(void *))Actor35_init)(actor);
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 0, 0);
        actor->step++;
        break;
    case 1:
        if (player->target == actor) {
            if (((u8 (*)(void *))Actor35_front_check)(actor) != 0) {
                actor->step++;
            } else {
                player->target = NULL;
            }
        }
        break;
    case 2:
        actor->step++;
        break;
    case 3:
        ((void (*)(s32, s32, s32))MojiTaskExec)(4, *(s32 *)&D_8008CE74, -1);
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 1, 0);
        ((s32 (*)(s32, void *))Sound_call2)(0x103, actor->pos);
        actor->step++;
    case 4:
        player->target = NULL;
        actor->timer = 1;
        actor->step++;
        break;
    case 5:
        actor->timer--;
        if (actor->timer == 0) {
            actor->state = 1;
            actor->step = 0;
            actor->timer = 0x2D;
            work->item = 0x48C0002;
        }
        break;
    }
}

M2C_UNK Actor35_trap_damage_take();

/* Trap mode 1: counts the pause at 0xA down, then goes to the shooting mode. Takes damage. */
void Actor35_trap_pause(void *arg0) {
    s32 step_word;
    u8 step;
    u8 pause;

    step = M2C_FIELD(arg0, u8 *, 9);
    step_word = step & 0xFF;
    switch (step_word) {                              /* irregular */
    case 0:
        M2C_FIELD(arg0, u8 *, 9) = (u8) (step + 1);
        /* fallthrough */
    case 1:
        pause = M2C_FIELD(arg0, u8 *, 0xA) - 1;
        M2C_FIELD(arg0, u8 *, 0xA) = pause;
        if (!(pause & 0xFF)) {
            M2C_FIELD(arg0, s8 *, 8) = 3;
            M2C_FIELD(arg0, u8 *, 9) = 0U;
        }
        break;
    }
    Actor35_trap_damage_take();
}

/* Trap mode 3: once the player is seen, fires three shots 4 frames apart (waiting for a free shot slot each
   time), then goes back to the pause for 30 frames. Takes damage. */
void Actor35_trap_shoot(u8 *work) {
    u16 *flags = (u16 *)(work + 0x308);

    switch (work[9]) {
    case 0:
        if (*flags & 1) {
            work[9]++;
        }
        break;
    case 1:
    case 3:
    case 5:
        if (Actor35_trap_shot_spawn(work) & 0xFF) {
            work[0xA] = 4;
            work[9]++;
        }
        break;
    case 2:
    case 4:
    case 6:
        work[0xA]--;
        if (work[0xA] == 0) {
            work[9]++;
        }
        break;
    case 7:
        work[8] = 1;
        work[9] = 0;
        work[0xA] = 0x1E;
        break;
    }
    Actor35_trap_damage_take(work);
}

void Obj_drops_spawn(void *, void *);

/* Trap mode 4: leaves a blast at the hit sphere's centre, throws out the pickups and frees the actor. */
void Actor35_trap_die(u8 *actor) {
    u8 *blast = Effect_alloc();

    if (blast != NULL) {
        blast[0] = 5;
        blast[2] = 0x80;
        blast[3] = 0;
        *(ActorVector *)(blast + 0x38) = *(ActorVector *)(actor + 0x310);
        Obj_drops_spawn(actor, actor + 0x14);
        Actor_free(actor);
    }
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor35_trap_free alone has 144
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
void Actor35_trap_free(void) {
    ((void (*)())Actor_free)();
}

/* True while there is still something to hand over: the story flag (0x400 + byte 0xC) is off and byte 0xE
   is not -1. */
s32 Actor35_full_check(void *arg0) {
    if (Sce_flag_test(*(s8 *)((u8 *)arg0 + 0xC) + 0x400) == 0) {
        if (*(s8 *)((u8 *)arg0 + 0xE) != -1) {
            goto used;
        }
    }
    return 0;
used:
    return 1;
}

#include "stage_vec_pair.h"
/* Sets the actor's aim point to its first joint and the player's to the player's position, then
   returns 1 unless the player is behind the actor. */
s32 Actor35_front_check(u8 *actor) {
    extern PairPos Player_aim_point;
    s32 Obj_aim_bearing_flags();
    u8 out[16];
    s16 size[4];

    *(PairPos *)(actor + 0xC4) = *(PairPos *)(actor + 0x180);
    Player_aim_point = *(PairPos *)&Player_pos;
    size[0] = 2;
    size[1] = 9;
    size[2] = 4;
    if (((s32 (*)(u8 *, void *, s16 *, u8 *))Obj_aim_bearing_flags)(actor, &Player_work, size, out) & 0x10) {
        return 0;
    }
    return 1;
}

/* Takes a pending damaging hit: lowers life and flashes the model; at zero life goes to mode 4. */
M2C_UNK Actor35_trap_damage_take(u8 *actor) {
    s32 hit = *(s32 *)(actor + 0x320);
    s32 damage = hit & 0xFFFFFF;

    if (damage != 0 && (hit & 0x38000000)) {
        *(u16 *)(actor + 0xB2) = *(u16 *)(actor + 0x6E);
        *(u16 *)(actor + 0x6E) -= damage;
        *(s16 *)(actor + 0x30A) = 0xA;
        if (*(s16 *)(actor + 0x6E) <= 0) {
            actor[8] = 4;
            actor[9] = 0;
        }
        *(s16 *)(actor + 0x15E) = 0x7FFF;
    }
}

typedef struct { s32 m[8]; } Mat801074F0;
extern void ApplyMatrixSV(void *matrix, EffectVecS *in, EffectVecS *out);

/* Turns a forward, up and side offset by a heading into three s16 and returns out. A negative forward is
   first mirrored (both signs flipped, half a turn added), which gives the same point. */
Bytes8_80106974 *Actor35_offset_by_heading(Bytes8_80106974 *out, s32 heading, s32 forward, s32 up, s32 side) {
    EffectVecS in;
    EffectVecS rotated;
    Mat801074F0 matrix;
    s16 x = forward;
    s16 z = side;
    s16 y = up;

    if (x < 0) {
        x = -x;
        z = -z;
        heading += 0x800;
    }
    matrix.m[0] = 0x1000;
    matrix.m[1] = 0;
    matrix.m[2] = 0x1000;
    matrix.m[3] = 0;
    matrix.m[4] = 0x1000;
    matrix.m[5] = 0;
    matrix.m[6] = 0;
    matrix.m[7] = 0;
    RotMatrixY(heading, &matrix);
    ((s16 *) &in)[0] = z;
    ((s16 *) &in)[1] = y;
    ((s16 *) &in)[2] = -x;
    ApplyMatrixSV(&matrix, &in, &rotated);
    *out = *(Bytes8_80106974 *) &rotated;
    return out;
}

#include "stage_home_vec.h"

/* Fires one shot (kind 6, variant 0) along the heading from in front of and above the actor, with a sound.
   The actor is moved there to place it and then put back to last frame's position. Returns whether a shot
   slot was free. */
s32 Actor35_trap_shot_spawn(u8 *work) {
    M2C_UNK Sound_call2(M2C_UNK, void *);
    s8 *shot;

    shot = Shot_alloc();
    if (shot != NULL) {
        shot[0] = 3;
        shot[2] = 6;
        shot[3] = 0;
        Obj_move_by_heading(work, 0x6E, 0, 0);
        *(u16 *)(work + 0x16) -= 0x3C;
        *(HomeShortVec *)(shot + 0x14) = *(HomeShortVec *)(work + 0x14);
        *(s32 *)(shot + 0x1C) = *(s16 *)(shot + 0x14) << 16;
        *(s32 *)(shot + 0x20) = *(s16 *)(shot + 0x16) << 16;
        *(s32 *)(shot + 0x24) = *(s16 *)(shot + 0x18) << 16;
        *(u16 *)(shot + 0x64) = *(u16 *)(work + 0x56);
        *(s32 *)(shot + 0x9C) = 0x20;
        *(s32 *)(shot + 0xA0) = 0x10;
        *(HomeShortVec *)(work + 0x14) = *(HomeShortVec *)(work + 0x2C);
        *(HomeLongVec *)(work + 0x1C) = *(HomeLongVec *)(work + 0x34);
        Sound_call2(0xB2, work + 0x14);
    }
    return shot != NULL;
}

extern void (*Actor37_mode_tbl[])();

typedef struct { s16 x, y, z, pad; } Vec16_8010AD14;
typedef struct { s32 x, y, z, pad; } Vec32_8010AD14;

typedef struct {
    s8 red, green, blue, sounding;
} Glow_8010AD14;

typedef struct {
    u8 pad0[8];
    u32 hit;
} Work_8010AD14;

typedef struct {
    u8 flags;
    u8 pad1[2];
    u8 kind;
    u8 pad4[4];
    u8 state;
    u8 pad9[0xB];
    Vec16_8010AD14 pos;
    Vec32_8010AD14 fixed;
    Vec16_8010AD14 prevPos;
    Vec32_8010AD14 prevFixed;
    u8 pad44[0x10];
    Vec16_8010AD14 angle, prevAngle;
    Glow_8010AD14 glow;
    u8 pad68[0x15E - 0x68];
    s16 color;
    u8 pad160[0x1DA - 0x160];
    s16 noise;
    u8 pad1DC[0x348 - 0x1DC];
    Work_8010AD14 work;
} Actor_8010AD14;

/* One frame: remember the old position and angles, draw a random number for
   the frame and run the current mode. Variant 2 also plays a sound when its red
   colour level leaves or returns to 0, is hidden once it has faded out, and
   flashes when hit. */
void Actor37_main(Actor_8010AD14 *actor) {
    Work_8010AD14 *work = &actor->work;
    Glow_8010AD14 *glow = &actor->glow;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevAngle = actor->angle;
    actor->color = 0x4210;
    actor->noise = ((s32 (*)(void))rand)();
    if (actor->kind == 2 && actor->state != 0) {
        actor->flags |= 2;
    }
    ((void (**)(void *))Actor37_mode_tbl)[actor->state](actor);
    if (actor->kind == 2 && actor->state != 0) {
        if (glow->sounding != 0 && glow->red == 0) {
            ((s32 (*)(s32, void *))Sound_call2)(0x190, &actor->pos);
            glow->sounding = 0;
        }
        if (glow->sounding == 0 && glow->red > 0) {
            ((s32 (*)(s32, void *))Sound_call2)(0x191, &actor->pos);
            glow->sounding = 1;
        }
        if ((actor->color & 0x8000) && glow->blue == 0) {
            actor->flags &= ~2;
        }
    }
    if (actor->kind == 2 && (work->hit & 0xFFFFFF)) {
        actor->color = 0x7FFF;
    }
    work->hit = 0;
}

extern u8 D_80115B28[];
void Obj_part_scale_init(void *);
void Actor37_play(void *);

/* Init: model, life and hit numbers from the parameter table, sight probe.
   Variant 0 goes to mode 1 and walks; other variants go to mode 3 and wait. Either way
   the play routine of mode 1 is run once at the end. */
void Actor37_init(u8 *actor) {
    u8 *state;

    Obj_part_scale_init(actor);
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    actor[0] |= 2;
    Obj_model_set(actor, 0);
    *(s32 *)(actor + 0x158) = 0x01000100;
    *(s32 *)(actor + 0x15C) = 0x100;
    *(void **)(actor + 0x78) = D_80115B28;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    actor[0x386] = 0;
    actor[0x73] = Actor_param_tbl[actor[2]][0xA];
    *(s16 *)(actor + 0xC8) = Actor_param_tbl[actor[2]][0xB];
    actor[0x1DC] = 0;
    *(s16 *)(actor + 0x1D8) = 0;
    actor[0x1DD] = 0x1E;
    actor[0x67] = 0;
    actor[0xCA] = 0;
    Sight_probe_init(actor + 0x368, 5, -0x60);
    state = actor + 0x348;
    *(s16 *)(actor + 0xB2) = *(s16 *)(actor + 0xB0) = *(s16 *)(actor + 0x6E) = Actor_param_tbl[actor[2]][8] << 4;
    actor[8] = 1;
    if (actor[3] == 0) {
        *(s16 *)(actor + 0x44) = 0x50;
        actor[9] = 0;
        actor[0xA] = 0;
        actor[0xF] = 0;
        actor[0xAC] = 1;
        actor[0x385] = 0x78;
        actor[0x384] = 0;
    } else {
        actor[8] = 3;
        *(s16 *)(actor + 0x44) = 0x1E0;
        actor[0xAC] = 0;
        actor[0x385] = 0x78;
        actor[0x384] = 0;
    }
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s16 *)(actor + 0x4E) = 0x30;
    Obj_anim_set(actor, actor[0xAC], 0);
    *(s32 *)(state + 8) = 0;
    Actor37_play(actor);
}

s32 Vec_facing_check_fixed(void *, s32, s32, void *, s32, s32);
s32 Sight_probe_check(s32, s32);
void Actor37_ground_step(UpdateActor *arg0);
s32 Hit_side_calc(void *, void *, s32, s32);
void ApplyMatrix(void *, void *, void *);
extern void (*Actor37_act_tbl[])(void *);

typedef struct { s16 x, y, z, pad; } Vec16_801028BC;
typedef struct { s32 x, y, z, pad; } Vec32_801028BC;

/* Three bytes at actor + 0x64. What they hold is not known yet. */
typedef struct {
    u8 x0, x1;
    s8 x2;
} Turn_801028BC;

/* At actor + 0xC4. Bits of `flags` used here: 0x02 the two extra hit boxes are
   on, 0x08 the player is touching it this frame, 0x10 it is being knocked back. */
typedef struct {
    u8 pad0[4];
    u16 x4;
    u8 flags;
    u8 x7;
} Body_801028BC;

/* At actor + 0x1D8: how the latest hits add up. `taken` runs down by one a
   frame, `cooldown` is the time left before a light hit counts again. */
typedef struct {
    u16 taken;
    u8 pad2[2];
    u8 hits;
    u8 cooldown;
} Hurt_801028BC;

/* At actor + 0x348: the hit box given to the engine and what came back from
   it. The low 24 bits of `hit` are the damage taken this frame. */
typedef struct {
    Vec16_801028BC pos;
    s32 hit;
    u8 padC[4];
    u8 x10[8];
    s32 x18;
    u8 pad1C[4];
    u8 x20[0x1A];
    s16 x3A;
    u8 x3C, x3D;
    s8 x3E;
} Touch_801028BC;

typedef struct {
    u8 flags, x1, kind, variant;
    u8 pad4[4];
    u8 routine, step, stage, xB;
    u8 padC[3];
    u8 xF;
    u8 pad10[4];
    Vec16_801028BC pos;
    Vec32_801028BC fixed;
    u8 pad2C[0x44 - 0x2C];
    s16 speed, rise;
    u8 pad48[0x56 - 0x48];
    s16 angle;
    u8 pad58[0x64 - 0x58];
    Turn_801028BC turn;
    u8 pad67[0x6E - 0x67];
    s16 hp;
    u8 pad70[3];
    s8 x73;
    u8 pad74[0x80 - 0x74];
    u32 distance;
    u8 pad84[0xA6 - 0x84];
    u8 xA6;
    u8 padA7[0xAC - 0xA7];
    u8 action;
    u8 padAD[0xB2 - 0xAD];
    s16 prevHp;
    u8 padB4[0xC4 - 0xB4];
    Body_801028BC body;
    u8 padCC[0x15E - 0xCC];
    s16 x15E;
    u8 pad160[0x180 - 0x160];
    Vec16_801028BC x180;
    u8 pad188[8];
    Vec16_801028BC part1;
    u8 pad198[8];
    Vec16_801028BC part2;
    u8 pad1A8[0x1D8 - 0x1A8];
    Hurt_801028BC hurt;
    u8 pad1DE[0x228 - 0x1DE];
    u8 m228[0x40];
    u8 m268[0x40];
    u8 pad2A8[0x348 - 0x2A8];
    Touch_801028BC touch;
} Actor_801028BC;

/* Mode 1. First what happened to it: a hit takes life, and then it dies
   (action 7), is knocked back (a heavy hit, or too much damage in a short time),
   jumps after a second light hit during a chase, or flinches when it and the
   player are not facing each other. Without a hit it picks the next action from whether the sight probe
   reaches the player, the facing and the distance. Then the action runs, and last
   the hit spheres for the next frame are added: the body, and two more that
   follow two moving parts while an attack has them on.
   Where a field is reached through `actor` and where through one of the four
   pointers into it is as the original has it; each choice shows in the base
   register of the instruction. */
void Actor37_play(void *arg) {
    Actor_801028BC *actor = arg;
    Touch_801028BC *touch = &actor->touch;
    Body_801028BC *body = &actor->body;
    Hurt_801028BC *hurt = &actor->hurt;
    Turn_801028BC *turn = &actor->turn;
    u8 *player = (u8 *)&Player_work;
    s32 damage;
    s32 angle;
    Vec16_801028BC in;
    Vec32_801028BC out;

    actor->body.flags &= 0xF7;
    if (((s32 (*)(void *, void *))Sight_probe_check)(actor->touch.x20, actor) != 0) {
        actor->body.flags |= 8;
    }
    if (actor->hurt.cooldown != 0) {
        actor->hurt.cooldown--;
    }
    if (actor->hurt.taken != 0) {
        actor->hurt.taken--;
    }
    damage = actor->touch.hit & 0xFFFFFF;
    if (damage != 0) {
        if (actor->step == 1) {
            actor->hurt.hits++;
        }
        actor->prevHp = actor->hp;
        actor->hp -= damage;
        actor->hurt.taken += damage;
        if (actor->hp <= 0) {
            actor->step = 7;
            actor->body.flags &= 0xFD;
        } else {
            actor->x15E = 0x7FFF;
            if ((!(actor->body.flags & 0x10) && actor->hurt.taken >= Actor_param_tbl[actor->kind][9]) ||
                (actor->touch.hit & 0x20000000)) {
                if (actor->step != 5) {
                    Sound_call2(0xA2, &actor->pos);
                    body->flags = (body->flags | 0x10) & 0xDF;
                    hurt->taken = 0;
                    hurt->hits = 0;
                    hurt->cooldown = 0x1E;
                    actor->step = 6;
                    angle = Hit_side_calc(&actor->pos, touch->x10, actor->angle, 0);
                    actor->speed = 0xC0;
                    actor->rise = -0xC0;
                    body->flags &= 0xFD;
                    actor->angle = (angle + 0x800) & 0xFFF;
                    if (!(angle & 0xFFFF0000)) {
                        actor->stage = 0;
                        actor->action = 8;
                        Obj_anim_set(actor, 8, 0);
                    } else {
                        actor->stage = 1;
                        actor->action = 0xA;
                        Obj_anim_set(actor, 0xA, 0);
                    }
                }
            } else {
                Sound_call2(0xA0, &actor->pos);
                if (actor->hurt.cooldown != 0) {
                    if (actor->hurt.hits == 2 && actor->step != 5) {
                        actor->step = 5;
                        actor->stage = 0;
                        actor->action = 6;
                        Obj_anim_set(actor, 6, 0);
                        actor->body.flags |= 0x40;
                    }
                } else {
                    actor->hurt.cooldown = 0x1E;
                    actor->hurt.hits = 0;
                    if (Vec_facing_check_fixed(&actor->fixed, actor->angle, 0x400, player + 0x1C, Player_heading, 0x400) == 0 &&
                        actor->step != 8) {
                        actor->step = 6;
                        actor->stage = 4;
                        ((s32 (*)(void *, void *, s16, s32))Vec_turn_step)(&actor->pos, player + 0x14, actor->angle, actor->touch.x3A);
                        actor->action = 0xD;
                        Obj_anim_set(actor, 0xD, 0);
                    }
                }
            }
        }
    } else if (actor->step != 2 && actor->step != 3 && actor->step != 4 && actor->step != 5 &&
               !(actor->body.flags & 0x10) && actor->step != 8) {
        if (actor->touch.x3E != 0) {
            actor->touch.x3E--;
        }
        if (actor->body.flags & 8) {
            if (actor->step != 1) {
                if (Vec_facing_check_fixed(&actor->fixed, actor->angle, 0x400, player + 0x1C, Player_heading, 0x400) != 0) {
                    if (actor->distance > 0x80000) {
                        actor->step = 1;
                        actor->stage = 0;
                    } else if (actor->distance <= 0x1E847 && actor->touch.x3E == 0) {
                        if (actor->variant != 2) {
                            actor->step = 3;
                            actor->stage = 0;
                        } else {
                            actor->step = 3;
                            actor->stage = 5;
                            actor->turn.x2 = 0;
                            actor->turn.x1 = 0;
                            actor->turn.x0 = 0;
                        }
                        touch->x3A = 0x80;
                    } else {
                        actor->step = 0;
                        actor->stage = 6;
                        if (!(body->flags & 0x80)) {
                            body->x7 = 0;
                            body->flags |= 0x80;
                        }
                        touch->x3A = 0x10;
                        if (actor->variant != 2 && !(body->flags & 1)) {
                            actor->step = 4;
                            actor->action = 5;
                            body->flags = (body->flags | 3) & 0x7F;
                            Obj_anim_set(actor, actor->action, 0);
                        }
                    }
                } else {
                    actor->step = 0;
                    actor->stage = 6;
                    if (!(actor->body.flags & 0x80)) {
                        actor->body.x7 = 0;
                        actor->body.flags |= 0x80;
                    }
                    actor->touch.x3A = 0x10;
                    if (actor->distance <= 0x1E847 && actor->touch.x3E == 0) {
                        if (actor->variant != 2) {
                            actor->step = 3;
                            actor->stage = 0;
                        } else {
                            actor->step = 3;
                            actor->stage = 5;
                            actor->turn.x2 = 0;
                            actor->turn.x1 = 0;
                            actor->turn.x0 = 0;
                        }
                        body->flags &= 0x7F;
                        touch->x3A = 0x80;
                    }
                }
            }
            if (actor->step == 0 && actor->stage == 6 && actor->action != 1) {
                actor->action = 1;
                Obj_anim_set(actor, 1, 0);
            }
        } else if (actor->step == 0) {
            if (actor->stage == 6) {
                actor->speed = 0x50;
                actor->stage = 0;
                actor->xF = 0;
                actor->touch.x3D = 0x78;
                actor->touch.x3C = 0;
                actor->body.flags &= 0x7E;
            }
        }
    }
    Actor37_act_tbl[actor->step](actor);
    if (actor->xA6 & 4) {
        Sound_call2(0x159, &actor->pos);
    } else if (actor->xA6 & 8) {
        Sound_call2(0x15A, &actor->pos);
    }
    if (actor->step != 5 && actor->step != 6 && actor->step != 7) {
        Actor37_ground_step((void *)actor);
    }
    if (actor->variant == 2) {
        if ((actor->x15E & 0x8000) && turn->x2 == 0) {
            actor->flags &= 0xFD;
        }
        if (!(actor->flags & 2)) {
            touch->pos = actor->x180;
            Hit_sphere_add(touch, 0x50, 0, 0x8000, actor->x1, &touch->hit, actor->x73 | 0x04080000, 0x800000, 0x80);
        } else {
            touch->pos = actor->x180;
            Hit_sphere_add(touch, 0x50, 0, 0x8000, actor->x1, &touch->hit, actor->x73 | 0x04080000, 0x800000, 0);
        }
    } else {
        touch->pos = actor->x180;
        Hit_sphere_add(touch, 0x50, 0, 0x8000, actor->x1, &touch->hit, actor->x73 | 0x04080000, 0x800000, 0);
    }
    if (body->flags & 2) {
        in.x = 0;
        in.y = 0x4D0;
        in.z = -0x20;
        ApplyMatrix(actor->m228, &in, &out);
        touch->pos.x = actor->part1.x + out.x;
        touch->pos.y = actor->part1.y + out.y;
        touch->pos.z = actor->part1.z + out.z;
        Hit_sphere_add(touch, 0x28, 0, 0x8000, actor->x1, &touch->x18, body->x4 | 0x05080000, 0, 0x80);
        ApplyMatrix(actor->m268, &in, &out);
        touch->pos.x = actor->part2.x + out.x;
        touch->pos.y = actor->part2.y + out.y;
        touch->pos.z = actor->part2.z + out.z;
        Hit_sphere_add(touch, 0x28, 0, 0x8000, actor->x1, &touch->x18, body->x4 | 0x05080000, 0, 0x80);
    }
    if (actor->variant != 2 && (actor->flags & 2)) {
        Shadow_queue_obj((void *)actor, 0xA0, 0x200, 0);
    }
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor37_free alone has 144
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
void Actor37_free(void) {
    ((void (*)())Actor_free)();
}

/* Mode check: reset to the held state when the timer is low or the mode is 0x21D, else run the common update; a type-2 actor clears its flag. */
extern u16 Game_stage_no;

/* Mode 3: waits until the player is near (or the stage number is 0x21D), then
   goes to mode 1 with the jump action. Variant 2 stays faded out meanwhile. */
void Actor37_wait(UpdateActor *arg0) {
    u8 *s1;

    s1 = (u8 *)arg0 + 0x64;
    if (*(u32 *)((u8 *)arg0 + 0x80) <= 0x80000 || Game_stage_no == 0x21D) {
        *((u8 *)arg0 + 0x8) = 1;
        *((u8 *)arg0 + 0x9) = 5;
        *((u8 *)arg0 + 0xA) = 0;
        *((u8 *)arg0 + 0xAC) = 6;
        Obj_anim_set(arg0, 6, 0);
        *((u8 *)arg0 + 0xCA) = *((u8 *)arg0 + 0xCA) | 0x40;
    } else {
        Obj_anim_step(arg0);
    }
    if (*((u8 *)arg0 + 0x3) == 2) {
        *(s16 *)((u8 *)arg0 + 0x15E) = -0x8000;
        s1[2] = 0;
        s1[1] = 0;
        s1[0] = 0;
    }
}

extern void (*D_80115B68[])(u8 *);
/* Action 0: walking about, with quarter turns to one side, and following the player in step 6. Runs the
   step routine, then for variant 2 fades the colour away. */
void Actor37_act_walk(u8 *actor) {
    u16 r;
    u16 g;
    u16 b;

    D_80115B68[actor[0xA]](actor);
    if (actor[3] == 2) {
        r = actor[0x64] & 0x1F;
        g = actor[0x65] & 0x1F;
        b = actor[0x66] & 0x1F;
        M2C_FIELD(actor, u16 *, 0x15E) = r | (g << 5) | (b << 0xA);
        actor[0x64] -= 4;
        actor[0x65] -= 4;
        if ((s8) actor[0x64] < 0) {
            actor[0x64] = 0;
            actor[0x65] = 0;
            M2C_FIELD(actor, u16 *, 0x15E) |= 0x8000;
        }
        if (M2C_FIELD(actor, s16 *, 0x15E) & 0x8000) {
            if ((s8) --actor[0x66] < 0) {
                actor[0x66] = 0;
            }
        }
    }
}

s32 Actor37_act_walk_turn(void *);

/* Walk step: turns around at a wall. After the walk timer, at an animation
   mark, it may stop for a quarter turn, which starts from the heading stored here. */
void Actor37_act_walk_move(u8 *actor) {
    s32 unused[1];

    if (M2C_FIELD(actor, s32 *, 0xC4) & 0xF00) {
        M2C_FIELD(actor, s16 *, 0x380) = (M2C_FIELD(actor, u16 *, 0x56) + 0x800) & 0xFFF;
        actor[0xA] = 5;
        if (M2C_FIELD(actor, s16 *, 0x56) > M2C_FIELD(actor, s16 *, 0x380)) {
            actor[0xAC] = 0xE;
        } else {
            actor[0xAC] = 0xD;
        }
        Obj_anim_set(actor, actor[0xAC], 0);
        Actor37_act_walk_turn(actor);
        return;
    }
    Obj_move_by_heading((void *)actor, M2C_FIELD(actor, s16 *, 0x44), 0, 0);
    if (M2C_FIELD(actor, s8 *, 0x385) == 0) {
        if (M2C_FIELD(actor, s8 *, 0xA6) == 1) {
            if (!(M2C_FIELD(actor, u16 *, 0x1DA) & 1)) {
                if (M2C_FIELD(actor, s8 *, 0xF) == 0) {
                    actor[0x384]++;
                }
                if (actor[0x384] != 1) {
                    actor[0x385] = 0x78;
                    actor[0xF] = 0;
                    return;
                }
            }
            actor[0xA] = 3;
            M2C_FIELD(actor, s8 *, 0xD) = -0x80;
            actor[0xE] = 0;
            actor[0xF] = 3;
            M2C_FIELD(actor, ActorVector *, 0x378) = M2C_FIELD(actor, ActorVector *, 0x14);
            M2C_FIELD(actor, u16 *, 0x380) = M2C_FIELD(actor, u16 *, 0x56);
            actor[0x385] = 0xA;
            actor[0x384] = 0;
        }
    } else {
        M2C_FIELD(actor, s8 *, 0x385)--;
    }
}

/* Turns by 0x40 a frame until it is a quarter turn from the stored heading, to
   one side or the other (byte 0xE), then sets step 2 and a timer of 5. Actions 0
   and 8 both use it. The end is an exact match, so it is only sure to come when
   the turn began at the stored heading. */
void Actor37_quarter_turn(void *actor) {
    s16 heading;
    s16 heading2;
    s16 turned;

    if (M2C_FIELD(actor, s8 *, 0xE) == 0) {
        heading = M2C_FIELD(actor, s16 *, 0x56);
        if (heading != ((M2C_FIELD(actor, s16 *, 0x380) - 0x400) & 0xFFF)) {
            turned = heading - 0x40;
            goto block_6;
        }
        goto block_4;
    }
    heading2 = M2C_FIELD(actor, s16 *, 0x56);
    if (heading2 == ((M2C_FIELD(actor, s16 *, 0x380) + 0x400) & 0xFFF)) {
block_4:
        M2C_FIELD(actor, s8 *, 0xA) = 2;
        M2C_FIELD(actor, s8 *, 0x385) = 5;
    } else {
        turned = heading2 + 0x40;
block_6:
        M2C_FIELD(actor, s16 *, 0x56) = turned;
    }
    M2C_FIELD(actor, s16 *, 0x56) = (s16) ((u16) M2C_FIELD(actor, s16 *, 0x56) & 0xFFF);
}

/* When the wait after the quarter turn ends, walks on in the new heading. */
void Actor37_act_walk_quarter_end(void *actor) {
    u8 timer;

    timer = M2C_FIELD(actor, u8 *, 0x385) - 1;
    M2C_FIELD(actor, u8 *, 0x385) = timer;
    if ((timer << 0x18) == 0) {
        M2C_FIELD(actor, s16 *, 0x44) = 0x50;
        M2C_FIELD(actor, u8 *, 0x385) = 0x78U;
        M2C_FIELD(actor, s8 *, 0xA) = 0;
        M2C_FIELD(actor, s8 *, 0xAC) = 1;
        M2C_FIELD(actor, u8 *, 0xCA) = (u8) (M2C_FIELD(actor, u8 *, 0xCA) & 0xFE);
        Obj_anim_set(actor, 1, 0);
    }
}

/* Starts the quarter turn; a random bit of the frame picks the side. */
void Actor37_act_walk_quarter_start(u8 *actor) {
    actor[0xA] = 1;
    actor[0x385] = 0xA;
    if (*(u16 *)(actor + 0x1DA) & 1) {
        actor[0xE] = 0;
        actor[0xAC] = 0xD;
    } else {
        actor[0xE] = 1;
        actor[0xAC] = 0xE;
    }
    Obj_anim_set(actor, actor[0xAC], 0);
}

/* Waits for the timer, then goes to step 1 (the quarter turn). Nothing was found
   that sets this step. */
void Actor37_act_walk_wait(void *actor) {
    s8 timer;

    timer = M2C_FIELD(actor, s8 *, 0x385);
    if (timer == 0) {
        M2C_FIELD(actor, s8 *, 0xA) = 1;
        return;
    }
    M2C_FIELD(actor, s8 *, 0x385) = (s8) (timer - 1);
}

/* Turns toward the stored heading by 0x80 a frame. On arrival it walks again. */
s32 Actor37_act_walk_turn(void *arg) {
    u8 *actor = arg;
    s16 heading = *(s16 *)(actor + 0x56);
    s16 target = *(s16 *)(actor + 0x380);

    if (heading == target) {
        *(s16 *)(actor + 0x44) = 0x50;
        actor[0xA] = 0;
        actor[0xF] = 0;
        actor[0x384] = 0;
        actor[0xAC] = 1;
        actor[0xCA] &= 0xFE;
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 1, 0);
    } else if (target < heading) {
        *(s16 *)(actor + 0x56) = heading - 0x80;
    } else {
        *(s16 *)(actor + 0x56) = heading + 0x80;
    }
    *(u16 *)(actor + 0x56) &= 0xFFF;
}

typedef struct {
    u8 pad00[3];
    u8 kind;
    u8 pad04[4];
    s32 id;
    u8 pad0C[8];
    s16 pos[4];
    u8 pad1C[0x28];
    s16 speed;
    u8 pad46[0x10];
    u16 angle;
    u8 pad58[0x72];
    u8 flags;
    u8 count;
} Actor_8010BED8;
typedef struct {
    u8 pad00[0x3A];
    s16 turn;
} Work_8010BED8;

/* Turns toward the player and moves ahead at its own speed: a walk in action 0, a run
   in actions 1 and 2. Variant 2 in action 0, step 6 does so for 180 frames and then
   starts action 1. */
void Actor37_follow(void *arg) {
    Actor_8010BED8 *actor = arg;
    Work_8010BED8 *work = (Work_8010BED8 *)((u8 *)arg + 0x348);

    if (actor->kind == 2 && (actor->id & 0xFFFF00) == 0x60000) {
        if (actor->count < 0xB4) {
            actor->angle = (actor->angle + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor->pos, (void *)&Player_pos, *(s16 *)&actor->angle, work->turn)) & 0xFFF;
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, 0, 0);
            actor->count++;
        } else {
            actor->count = 0;
            ((u8 *)actor)[9] = 1;
            ((u8 *)actor)[0xA] = 0;
            actor->flags &= 0x7F;
        }
    } else {
        actor->angle = (actor->angle + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor->pos, (void *)&Player_pos, *(s16 *)&actor->angle, work->turn)) & 0xFFF;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, 0, 0);
    }
}

typedef struct {
    u8 pad0[3];
    u8 variant;
    u8 pad4[6];
    u8 step;
    u8 padB[0x64 - 0xB];
    s8 red, green, blue;
    u8 pad67[0x15E - 0x67];
    s16 color;
    u8 pad160[0x387 - 0x160];
    s8 delay;
} Actor_8010BFE4;

/* Action 1: chasing the player. Runs the step routine; variant 2 then waits out
   its delay and fades its colour in. */
void Actor37_act_chase(void *arg) {
    extern void (*D_80115B84[])();
#define actor ((Actor_8010BFE4 *)arg)
    s8 delay;

    D_80115B84[actor->step]();
    if (actor->variant == 2) {
        delay = actor->delay;
        if (delay == 0) {
            actor->color = (actor->red & 0x1F) | ((actor->green & 0x1F) << 5) | ((actor->blue & 0x1F) << 10);
            actor->blue++;
            actor->color |= 0x8000;
            if (actor->blue >= 0x10) {
                s8 red;

                actor->color &= 0x7FFF;
                actor->blue = 0x10;
                red = actor->red;
                if (red != 0x10) {
                    actor->red = red + 4;
                    actor->green += 4;
                }
            }
        } else {
            actor->delay = delay - 1;
            actor->color = -0x8000;
            actor->blue = 0;
            actor->green = 0;
            actor->red = 0;
        }
    }
}
#undef actor

/* Chase start: standing animation, a short wait, and the time limit of the chase. */
void Actor37_act_chase_start(void *actor) {
    M2C_FIELD(actor, s8 *, 0xAC) = 0;
    Obj_anim_set(actor, 0, 0);
    M2C_FIELD(actor, s8 *, 0x385) = 0xA;
    M2C_FIELD(actor, s8 *, 0x1DE) = 0x5A;
    M2C_FIELD(actor, s8 *, 0xA) = 1;
    M2C_FIELD(actor, s8 *, 0x387) = 1;
}

/* Turns toward the player until the wait ends, then starts running. */
void Actor37_act_chase_turn(u8 *actor) {
    s8 two;

    M2C_FIELD(actor, s8 *, 0x387) = 1;
    if (M2C_FIELD(actor, s8 *, 0x385) != 0) {
        M2C_FIELD(actor, s8 *, 0x385)--;
        M2C_FIELD(actor, u16 *, 0x56) = (M2C_FIELD(actor, u16 *, 0x56) + Vec_turn_step(actor + 0x14, &Player_pos, M2C_FIELD(actor, s16 *, 0x56), 0x80)) & 0xFFF;
    } else {
        two = 2;
        actor[0xAC] = two;
        Obj_anim_set(actor, 2, 0);
        if (actor[3] == 2) {
            actor[0x387] = 7;
            actor[0x64] = 0;
            actor[0x65] = 0;
            actor[0x66] = 0;
        }
        M2C_FIELD(actor, s16 *, 0x44) = 0x1E0;
        actor[0xA] = two;
        M2C_FIELD(actor, s16 *, 0x382) = 0x10;
    }
}

s32 Vec_facing_check_fixed(void *, s32, s32, void *, s32, s32);
void Actor37_follow(void *);
void Actor37_act_chase_pass(u8 *);
void Actor37_act_run_attack(void *);
extern u8 Player_pos_fixed[];
extern s16 Player_heading;
/* Runs at the player. Close enough, it starts the attack of action 2. When the two
   no longer face each other or time runs out it runs straight on (step 3); variant 2
   out of time jumps (action 5) instead. */
void Actor37_act_chase_run(u8 *actor) {
    if ((Vec_facing_check_fixed(actor + 0x1C, *(s16 *) (actor + 0x56), 0x400, Player_pos_fixed, Player_heading, 0x400) == 0 ||
         actor[0x1DE] == 0)) {
        if (actor[3] == 2 && actor[0x1DE] == 0) {
            actor[9] = 5;
            actor[0xA] = 0;
            actor[0xAC] = 6;
            Obj_anim_set(actor, 6, 0);
            actor[0xCA] |= 0x40;
        } else {
            actor[0xA] = 3;
            actor[0x385] = 0x14;
            actor[0xCB] = 0;
            actor[0xCA] |= 0x80;
            Actor37_act_chase_pass(actor);
        }
    } else {
        actor[0x1DE]--;
        if (*(u32 *) (actor + 0x80) <= 0x1387F) {
            actor[0xAC] = 4;
            actor[9] = 2;
            actor[0xCA] |= 2;
            Obj_anim_set(actor, actor[0xAC], 0);
            Sound_call2(0x15B, actor + 0x14);
            *(u16 *) (actor + 0xC8) = Actor_param_tbl[actor[2]][0xC];
            Actor37_act_run_attack(actor);
        } else {
            Actor37_follow(actor);
        }
    }
}

/* Running straight on: turns around at a wall, else keeps going for the timer and
   then to the next animation mark, and returns to action 0. The step stays 3, which
   in action 0 starts a quarter turn; the heading that turn is measured from is not
   stored here. */
void Actor37_act_chase_pass(u8 *actor) {
    if (*(s32 *)(actor + 0xC4) & 0xF00) {
        *(s16 *)(actor + 0x44) = 0x50;
        actor[0xA] = 5;
        actor[9] = 0;
        *(s16 *)(actor + 0x380) = (*(u16 *)(actor + 0x56) + 0x800) & 0xFFF;
        if (*(s16 *)(actor + 0x380) < *(s16 *)(actor + 0x56)) {
            actor[0xAC] = 0xE;
        } else {
            actor[0xAC] = 0xD;
        }
        Obj_anim_set(actor, actor[0xAC], 0);
        Actor37_act_walk_turn(actor);
    } else if (*(s8 *)(actor + 0x385) != 0) {
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), 0, 0);
        actor[0x385]--;
    } else if (*(s8 *)(actor + 0xA6) != 1) {
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), 0, 0);
    } else {
        actor[9] = 0;
        *(s16 *)(actor + 0x44) = 0x50;
    }
}

/* Waits for the timer, then returns to action 0 without changing the step (4).
   Nothing was found that sets this step. */
void Actor37_act_chase_wait(void *actor) {
    s8 timer;

    timer = M2C_FIELD(actor, s8 *, 0x385);
    if (timer != 0) {
        M2C_FIELD(actor, s8 *, 0x385) = (s8) (timer - 1);
        return;
    }
    M2C_FIELD(actor, s8 *, 9) = 0;
    M2C_FIELD(actor, s16 *, 0x44) = 0x50;
}

typedef struct {
    u8 pad0[0x3A];
    s16 delay;
    u8 pad3C[2];
    u8 count;
} Work_8010C4A4;

typedef struct {
    u8 pad0[6];
    u8 flags, hit;
} Body_8010C4A4;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[5];
    u8 routine, stage;
    u8 padB[0x39];
    s16 speedY;
    u8 pad46[0x1E];
    s8 red, green, blue;
    u8 pad67[0x3F];
    s8 frame, ended;
    u8 padA8[0x1C];
    Body_8010C4A4 body;
    u8 padCC[0x15E - 0xCC];
    s16 color;
    u8 pad160[0x348 - 0x160];
    Work_8010C4A4 work;
} Actor_8010C4A4;

/* Action 2: the attack out of a chase, with the two moving hit spheres on. It
   turns and moves while the animation mark is still 0. At the end of the
   animation it goes to action 0 and leaves the step as it was (2, the wait after a
   quarter turn); variant 2 goes to action 8. Variant 2 fades its colour in meanwhile. */
void Actor37_act_run_attack(void *arg) {
    Actor_8010C4A4 *actor = arg;
    Work_8010C4A4 *work = &actor->work;
    Body_8010C4A4 *body = &actor->body;

    if (actor->frame == 0) {
        work->delay = 0x20;
        ((void (*)(void *))Actor37_follow)(actor);
    }
    if (actor->kind == 2) {
        actor->color = (actor->red & 0x1F) | ((actor->green & 0x1F) << 5) | ((actor->blue & 0x1F) << 10);
        actor->blue++;
        actor->color |= 0x8000;
        if (actor->blue >= 0x10) {
            actor->color &= 0x7FFF;
            actor->blue = 0x10;
            if (actor->red != 0x10) {
                actor->red += 4;
                actor->green += 4;
            }
        }
    }
    if (actor->ended == -1) {
        if (actor->kind != 2) {
            body->flags &= ~2;
            actor->speedY = 0x50;
            actor->routine = 0;
            work->delay = 0x10;
            work->count = 0x3C;
            body->hit = 0;
            body->flags |= 0x80;
        } else {
            actor->routine = 8;
            actor->stage = 0;
        }
    }
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Actor37_act_stand_attack(u8 *work) {
    D_80115B98[work[0xa]](work);
}

/* Action 3 step: turns toward the player; once facing, starts the attack
   animation and switches the two moving hit spheres on. */
void Actor37_act_stand_attack_turn(u8 *actor)
{
    s16 delta;

    delta = Vec_turn_step(actor + 0x14, &Player_pos, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x382));
    *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + delta) & 0xFFF;
    if (delta == 0) {
        actor[0xAC] = 3;
        actor[0xCA] |= 2;
        Obj_anim_set(actor, actor[0xAC], 0);
        *(u16 *)(actor + 0xC8) = Actor_param_tbl[actor[2]][0xB];
        actor[0xA] = 1;
    }
}

/* Action 3 step: waits for animation mark 2. */
void Actor37_act_stand_attack_wait(void *actor) {
    if (M2C_FIELD(actor, s8 *, 0xA6) == 2) {
        M2C_FIELD(actor, s8 *, 0xA) = 2;
    }
}

/* Action 3 step: raises the byte at 0x395 by 8 a frame until animation mark 1.
   Nothing was found that reads that byte for anything else. */
void Actor37_act_stand_attack_raise(void *actor) {
    M2C_FIELD(actor, u8 *, 0x395) = (u8) (M2C_FIELD(actor, u8 *, 0x395) + 8);
    if (M2C_FIELD(actor, s8 *, 0xA6) == 1) {
        M2C_FIELD(actor, s8 *, 0xA) = 3;
    }
}

/* Action 3 step: lowers the byte at 0x395 again; at 0x20 or less the two moving
   hit spheres go off. */
void Actor37_act_stand_attack_lower(void *actor) {
    u8 level;

    level = M2C_FIELD(actor, u8 *, 0x395) - 8;
    M2C_FIELD(actor, u8 *, 0x395) = level;
    if ((u32) (level & 0xFF) < 0x21U) {
        M2C_FIELD(actor, s8 *, 0xA) = 4;
        M2C_FIELD(actor, u8 *, 0xCA) = (u8) (M2C_FIELD(actor, u8 *, 0xCA) & 0xFD);
    }
}

/* Action 3 step: at the end of the animation, back to action 0 at step 6, which
   follows the player; variant 2 goes to action 8 instead. */
void Actor37_act_stand_attack_end(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *motion = actor + 0xC4;

    if (*(s8 *) (actor + 0xA7) == -1) {
        actor[0x386] = 0x3C;
        if (actor[3] != 2) {
            actor[9] = 0;
            actor[0xA] = 6;
        } else {
            actor[9] = 8;
            actor[0xA] = 0;
        }
        if (motion[6] & 0x80) {
            motion[7] = 0;
            motion[6] |= 0x80;
        }
        *(s16 *) (state + 0x3A) = 0x10;
        actor[0xAC] = 1;
        Obj_anim_set(actor, 1, 0);
    }
}

typedef struct {
    u8 pad0[0xA];
    u8 stage;
    u8 padB[0x64 - 0xB];
    s8 red, green, blue;
    u8 pad67[0xAC - 0x67];
    u8 action;
    u8 padAD[0x15E - 0xAD];
    s16 colour;
} Actor_8010C7F4;

/* Action 3 step, where variant 2 enters: starts animation 5, goes on to step 6 and
   begins to fade the colour in. */
void Actor37_act_stand_attack_appear(Actor_8010C7F4 *actor) {
    s8 red;

    actor->action = 5;
    Obj_anim_set(actor, 5, 0);
    actor->stage = 6;
    actor->colour = (actor->red & 0x1F) | ((actor->green & 0x1F) << 5) | ((actor->blue & 0x1F) << 10);
    actor->blue++;
    actor->colour |= 0x8000;
    if (actor->blue >= 0x10) {
        actor->colour &= 0x7FFF;
        actor->blue = 0x10;
        red = actor->red;
        if (red != 0x10) {
            actor->red = red + 4;
            actor->green += 4;
        }
    }
}

typedef struct {
    u8 pad0[0xA];
    u8 step;
    u8 padB[9];
    s16 pos[4];
    u8 pad1C[0x56 - 0x1C];
    s16 angle;
    u8 pad58[0xC];
    s8 red, green, blue;
    u8 pad67[0xA7 - 0x67];
    s8 frame;
    u8 padA8[0x15E - 0xA8];
    s16 color;
    u8 pad160[0x382 - 0x160];
    s16 turnSpeed;
} Actor_8010C8BC;

/* Action 3 step: turns toward the player until the animation ends, fading the
   colour in. */
void Actor37_act_stand_attack_appear_turn(Actor_8010C8BC *actor) {
    actor->angle = (actor->angle
        + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor->pos, (void *)&Player_pos, actor->angle, actor->turnSpeed)) & 0xFFF;
    if (actor->frame == -1) {
        actor->step = 0;
    }
    actor->color = (actor->red & 0x1F) | ((actor->green & 0x1F) << 5) | ((actor->blue & 0x1F) << 10);
    actor->blue++;
    actor->color |= 0x8000;
    if (actor->blue >= 0x10) {
        actor->color &= 0x7FFF;
        actor->blue = 0x10;
        if (actor->red != 0x10) {
            actor->red += 4;
            actor->green += 4;
        }
    }
}

/* Action 4: turns toward the player until the animation ends, then chases.
   Variant 2 fades its colour away meanwhile. */
void Actor37_act_turn(u8 *actor) {
    u16 r;
    u16 g;
    u16 b;

    *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, &Player_pos, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x382))) & 0xFFF;
    if (*(s8 *)(actor + 0xA7) == -1) {
        actor[9] = 1;
        actor[0xA] = 0;
    }
    if (actor[3] == 2) {
        r = actor[0x64] & 0x1F;
        g = actor[0x65] & 0x1F;
        b = actor[0x66] & 0x1F;
        *(u16 *)(actor + 0x15E) = r | (g << 5) | (b << 0xA);
        actor[0x64] -= 4;
        actor[0x65] -= 4;
        if ((s8)actor[0x64] < 0) {
            actor[0x64] = 0;
            actor[0x65] = 0;
            *(u16 *)(actor + 0x15E) |= 0x8000;
        }
        if (*(s16 *)(actor + 0x15E) & 0x8000) {
            if ((s8)--actor[0x66] < 0) {
                actor[0x66] = 0;
            }
        }
    }
}

extern void (*D_80115BB4[])();

typedef struct { s16 x, y, z, pad; } Vec16_8010CAB4;
typedef struct { s32 x, y, z, pad; } Vec32_8010CAB4;

typedef struct {
    s32 hit;
    u8 pad4[2];
    u8 flags;
} Ground_8010CAB4;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[5];
    u8 routine, step;
    u8 padB[9];
    Vec16_8010CAB4 pos;
    Vec32_8010CAB4 fixed;
    Vec16_8010CAB4 prevPos;
    u8 pad34[0x64 - 0x34];
    s8 red, green, blue;
    u8 pad67[0x74 - 0x67];
    u8 unk74;
    u8 pad75[0xAC - 0x75];
    u8 action;
    u8 padAD[0xC4 - 0xAD];
    Ground_8010CAB4 ground;
    u8 padCC[0x15E - 0xCC];
    s16 color;
} Actor_8010CAB4;

/* Action 5: a jump. Runs the step routine, fades variant 2 away, then moves it
   against the map. Unless bit 0x40 of byte 0xCA is set it also tests the floor: a
   floor 0x10 or more below starts this action if the step routine has just left it,
   and reaching the floor while in it starts the landing step. */
void Actor37_act_jump(Actor_8010CAB4 *actor) {
    Ground_8010CAB4 *ground = &actor->ground;
    s32 y;

    ((void (**)(void *))D_80115BB4)[actor->step](actor);
    if (actor->kind == 2) {
        s8 blue = actor->blue;

        if (blue == 0) {
            actor->color = 0x8000;
            actor->blue = 0;
            actor->green = 0;
            actor->red = 0;
        } else {
            actor->color = (actor->red & 0x1F) | ((actor->green & 0x1F) << 5) | ((blue & 0x1F) << 10);
            actor->red -= 4;
            actor->green -= 4;
            if (actor->red < 0) {
                actor->red = 0;
                actor->green = 0;
                *(u16 *)&actor->color |= 0x8000;
            }
            if (actor->color & 0x8000) {
                actor->blue--;
                if (actor->blue < 0) {
                    actor->blue = 0;
                }
            }
        }
    }
    ((void (*)(void *))Obj_anim_step)(actor);
    ground->hit = ((s32 (*)(void *))Obj_map_collide)(actor);
    y = ((s32 (*)(void *))Obj_ground_height_get)(actor);
    if (!(ground->flags & 0x40)) {
        if (y - actor->prevPos.y >= 0x10) {
            if (actor->routine != 5) {
                actor->routine = 5;
                actor->step = 0;
                actor->action = 6;
                ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 6, 0);
            }
        } else {
            if (actor->routine == 5 && actor->step != 2) {
                actor->step = 2;
                actor->action = 7;
                ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 7, 0);
                actor->unk74 = 0;
            }
            actor->pos.y = y;
            actor->fixed.y = y << 16;
        }
    }
}

M2C_UNK Sound_call2(M2C_UNK, void *);

/* Jump start: at animation mark 1, takes off upward with a sound. */
void Actor37_act_jump_start(void *actor) {
    if (M2C_FIELD(actor, s8 *, 0xA6) == 1) {
        M2C_FIELD(actor, s16 *, 0x46) = -0x200;
        M2C_FIELD(actor, s8 *, 0xA) = 1;
        M2C_FIELD(actor, s8 *, 0x74) = 1;
        Sound_call2(0x15F, actor + 0x14);
    }
}

/* In the air: moves and adds gravity. Once falling it stops ignoring the floor,
   and turns toward the player if it jumped because of two light hits. */
void Actor37_act_jump_air(u8 *actor) {
    Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), 0);
    *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
    if (*(s16 *)(actor + 0x46) >= 0) {
        if (actor[0x1DC] == 2) {
            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, (M2C_UNK *)&Player_pos, *(s16 *)(actor + 0x56), 0x10)) & 0xFFF;
        }
        actor[0xCA] &= 0xBF;
    }
}

/* Landing: when the animation ends, returns to walking. */
void Actor37_act_jump_land(void *actor) {
    if (M2C_FIELD(actor, s8 *, 0xA7) == -1) {
        M2C_FIELD(actor, s8 *, 0xAC) = 1;
        Obj_anim_set(actor, 1, 0);
        M2C_FIELD(actor, s16 *, 0x44) = 0x50;
        M2C_FIELD(actor, s8 *, 9) = 0;
        M2C_FIELD(actor, s8 *, 0xA) = 0;
        M2C_FIELD(actor, s8 *, 0xF) = 0;
        M2C_FIELD(actor, s8 *, 0x385) = 0x78;
        M2C_FIELD(actor, s8 *, 0x384) = 0;
        M2C_FIELD(actor, u8 *, 0xCA) = (u8) (M2C_FIELD(actor, u8 *, 0xCA) & 0xFC);
    }
}

typedef struct { s16 x, y, z, pad; } Vec16_8010CDEC;
typedef struct { s32 x, y, z, pad; } Vec32_8010CDEC;

typedef struct {
    s32 ground;
    union {
        s32 word;
        struct { u8 b0, b1, flags, b3; } b;
    } touch;
} Body_8010CDEC;

typedef struct {
    u8 pad0[0x3C];
    u8 x3C, x3D;
    u8 pad3E[0x4D - 0x3E];
    u8 x4D;
} State_8010CDEC;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[5];
    u8 routine, stage;
    u8 padB[4];
    u8 xF;
    u8 pad10[4];
    Vec16_8010CDEC pos;
    Vec32_8010CDEC fixed;
    u8 pad2C[0x44 - 0x2C];
    s16 speed, rise;
    u8 pad48[6];
    s16 fall;
    u8 pad50[6];
    s16 angle;
    u8 pad58[0x64 - 0x58];
    s8 red, green, blue;
    u8 pad67[0xA7 - 0x67];
    s8 animEnd;
    u8 padA8[4];
    u8 action;
    u8 padAD[0xC4 - 0xAD];
    Body_8010CDEC body;
    u8 padCC[0x15E - 0xCC];
    s16 colour;
    u8 pad160[0x348 - 0x160];
    State_8010CDEC state;
} Actor_8010CDEC;

/* Action 6: knocked back or flinching. Variant 2 fades its colour in while it runs. Stage 0
   slides it backwards and stage 1 forwards, both falling; on landing it plays the
   landing animation (stage 2), then gets up (stage 3), and when that ends it goes
   back to action 0, or to action 8 if it is variant 2 and bit 0x10 of byte 0xCA
   is set. Stage 4 is the flinch: it turns toward the player until the end.
   The stage reset is written in both arms because the original keeps it
   ahead of the stores that follow the join; one copy after the join is
   scheduled in among them. The angle sum is its own statement because the
   original loads the angle signed there and unsigned in the next case. */
void Actor37_act_hurt(Actor_8010CDEC *actor) {
    State_8010CDEC *state = &actor->state;
    Body_8010CDEC *body = &actor->body;
    s32 ground;
    s8 red;
    s32 angle;

    if (actor->kind == 2) {
        actor->colour = (actor->red & 0x1F) | ((actor->green & 0x1F) << 5) | ((actor->blue & 0x1F) << 10);
        actor->blue++;
        actor->colour |= 0x8000;
        if (actor->blue >= 0x10) {
            actor->colour &= 0x7FFF;
            actor->blue = 0x10;
            red = actor->red;
            if (red != 0x10) {
                actor->red = red + 4;
                actor->green += 4;
            }
        }
    }
    switch (actor->stage) {
    case 0:
        angle = actor->angle + 0x800;
        Vec_move_by_heading(&actor->pos, &actor->fixed, angle & 0xFFF, actor->speed, actor->rise, 0);
        actor->rise += actor->fall;
        break;
    case 1:
        Vec_move_by_heading(&actor->pos, &actor->fixed, actor->angle & 0xFFF, actor->speed, actor->rise, 0);
        actor->rise += actor->fall;
        break;
    case 2:
        if (actor->animEnd == -1) {
            actor->action = 0xC;
            Obj_anim_set(actor, 0xC, 0);
            actor->stage = 3;
        }
        break;
    case 3:
    case 4:
        if (actor->animEnd == -1) {
            if (actor->kind == 2 && (body->touch.b.flags & 0x10)) {
                actor->routine = 8;
                actor->stage = 0;
            } else {
                actor->action = 1;
                Obj_anim_set(actor, 1, 0);
                actor->routine = 0;
                actor->stage = 0;
            }
            actor->speed = 0x50;
            actor->xF = 0;
            state->x3D = 0x78;
            state->x3C = 0;
            body->touch.b.flags = 0;
            actor->state.x4D = 0x20;
        }
        if (actor->stage == 4) {
            actor->angle = (actor->angle + Vec_turn_step(&actor->pos, &Player_pos, actor->angle, 0x80)) & 0xFFF;
        }
        break;
    }
    Obj_anim_step((UpdateActor *)actor);
    body->ground = Obj_map_collide((UpdateActor *)actor);
    ground = Obj_ground_height_get((u8 *)actor);
    if ((body->touch.word & 0x300000) == 0x100000 && ground == actor->pos.y) {
        if (actor->stage == 0) {
            actor->action = 9;
            Obj_anim_set(actor, 9, 0);
        } else {
            actor->action = 0xB;
            Obj_anim_set(actor, 0xB, 0);
        }
        actor->stage = 2;
        body->touch.b.flags |= 0x20;
    }
}

#include "stage_vec_10d0c0.h"

/* Action 7: death. A blast effect and thrown pickup pieces at the body, then
   mode 2 (free). With no free effect slot the pickup pieces are left out too. */
void Actor37_act_die(u8 *actor) {
    u8 *effect = (u8 *)Effect_alloc();

    if (effect != NULL) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 0x40;
        *(Vec10D0C0 *)(effect + 0x38) = *(Vec10D0C0 *)(actor + 0x180);
        Obj_drops_spawn(actor, actor + 0x180);
    }
    actor[8] = 2;
    actor[0] &= 0xFD;
}

extern s32 (*D_80115BC0[])();

/* Action 8 (variant 2): runs the step routine; after a delay it fades the
   colour away. */
void Actor37_act_fade_run(u8 *work) {
    s8 delay;

    D_80115BC0[work[0xA]]();
    delay = M2C_FIELD(work, s8 *, 0x387);
    if (delay == 0) {
        M2C_FIELD(work, s16 *, 0x15E) = (M2C_FIELD(work, s8 *, 0x64) & 0x1F) | ((M2C_FIELD(work, s8 *, 0x65) & 0x1F) << 5) | ((M2C_FIELD(work, s8 *, 0x66) & 0x1F) << 10);
        M2C_FIELD(work, s8 *, 0x64) -= 4;
        M2C_FIELD(work, s8 *, 0x65) -= 4;
        if (M2C_FIELD(work, s8 *, 0x64) < 0) {
            M2C_FIELD(work, s8 *, 0x64) = 0;
            M2C_FIELD(work, s8 *, 0x65) = 0;
            M2C_FIELD(work, s16 *, 0x15E) |= 0x8000;
        }
        if (M2C_FIELD(work, s16 *, 0x15E) & 0x8000) {
            if (--M2C_FIELD(work, s8 *, 0x66) < 0) {
                M2C_FIELD(work, s8 *, 0x66) = 0;
            }
        }
    } else {
        M2C_FIELD(work, s8 *, 0x387) = delay - 1;
        M2C_FIELD(work, s16 *, 0x15E) = 0x4210;
    }
}

/* Action 8 start: a random bit picks a side for a quarter turn. */
void Actor37_act_fade_run_start(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *tint = actor + 0x64;

    if (*(u16 *)(actor + 0x1DA) & 1) {
        actor[0xAC] = 0xD;
        Obj_anim_set(actor, 0xD, 0);
        actor[0xE] = 0;
        *(u16 *)(actor + 0x380) = *(u16 *)(actor + 0x56);
    } else {
        actor[0xAC] = 0xE;
        Obj_anim_set(actor, 0xE, 0);
        actor[0xE] = 1;
        *(u16 *)(actor + 0x380) = *(u16 *)(actor + 0x56);
    }
    actor[0xA] = 1;
    state[0x3F] = 1;
    tint[0] = 0x10;
    tint[1] = 0x10;
    tint[2] = 0x10;
}

/* The quarter turn (the same routine as in action 0), holding the fade back. */
void Actor37_act_fade_run_quarter(void *actor) {
    Actor37_quarter_turn(actor);
    M2C_FIELD(actor, s8 *, 0x387) = 1;
    M2C_FIELD(actor, s8 *, 0x64) = 0x10;
    M2C_FIELD(actor, s8 *, 0x65) = 0x10;
    M2C_FIELD(actor, s8 *, 0x66) = 0x10;
}

/* Starts running off and sets the delay before the fade. */
void Actor37_act_fade_run_go(void *actor) {
    M2C_FIELD(actor, s8 *, 0xAC) = 2;
    Obj_anim_set(actor, 2, 0);
    M2C_FIELD(actor, s8 *, 0xA) = 3;
    M2C_FIELD(actor, s16 *, 0x44) = 0x1E0;
    M2C_FIELD(actor, s16 *, 0x382) = 0x10;
    M2C_FIELD(actor, s8 *, 0x387) = 0xF;
    M2C_FIELD(actor, s8 *, 0x64) = 0x10;
    M2C_FIELD(actor, s8 *, 0x65) = 0x10;
    M2C_FIELD(actor, s8 *, 0x66) = 0x10;
}

typedef struct {
    u8 pad00[0xA];
    u8 step;
    u8 pad0B[0x39];
    s16 speed;
    u8 pad46[0x10];
    s16 angle;
    u8 pad58[0x28];
    u32 distance;
    u8 pad84[0x28];
    u8 action;
    u8 padAD[0x17];
    s32 contact;
} Actor_8010D3A4;
typedef struct {
    u8 pad00[0x38];
    s16 goal;
} Work_8010D3A4;

/* Runs on. At a wall or far from the player it starts a turn to the opposite
   heading. */
void Actor37_act_fade_run_move(void *arg) {
    Actor_8010D3A4 *actor = arg;
    Work_8010D3A4 *work = (Work_8010D3A4 *)((u8 *)arg + 0x348);

    if ((actor->contact & 0xF00) || actor->distance > 0x200000) {
        work->goal = (actor->angle + 0x800) & 0xFFF;
        if (work->goal < actor->angle) {
            actor->action = 0xE;
        } else {
            actor->action = 0xD;
        }
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, actor->action, 0);
        actor->step = 4;
        work->goal = (actor->angle + 0x800) & 0xFFF;
    } else {
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, 0, 0);
    }
}

/* Turns toward the stored heading; on arrival returns to action 0, walking. */
void Actor37_act_fade_run_turn(u8 *actor) {
    s16 heading = *(s16 *) (actor + 0x56);
    s16 target = *(s16 *) (actor + 0x380);

    if (heading == target) {
        *(s16 *) (actor + 0x44) = 0x50;
        actor[9] = 0;
        actor[0xA] = 0;
        actor[0xF] = 0;
        actor[0x384] = 0;
        actor[0xAC] = 1;
        actor[0xCA] &= 0xFE;
        Obj_anim_set(actor, 1, 0);
    } else if (target < heading) {
        *(s16 *) (actor + 0x56) = heading - 0x80;
    } else {
        *(s16 *) (actor + 0x56) = heading + 0x80;
    }
    *(u16 *) (actor + 0x56) &= 0xFFF;
}

s32 Obj_map_collide(UpdateActor *);

/* The frame's movement outside actions 5 to 7: steps the animation and tests
   the map. A floor 0x10 or more lower starts action 5 from its first step, so it
   takes off upward before it falls; else it stays on the floor. */
void Actor37_ground_step(UpdateActor *actor) {
    s32 floorY;

    Obj_anim_step(actor);
    M2C_FIELD(actor, s32 *, 0xC4) = Obj_map_collide(actor);
    floorY = Obj_ground_height_get(&actor->flags);
    if ((floorY - actor->prevPos.y) >= 0x10) {
        actor->step = 5;
        actor->padA[0] = 0;
        actor->action = 6;
        Obj_anim_set(actor, 6, 0);
        return;
    }
    actor->pos.y = (s16) floorY;
    actor->fixed.y = floorY << 0x10;
}

/* Entry: runs the mode routine. */
void Actor3D_main(u8 *obj) {
    Actor3D_mode_tbl[obj[0x8]](obj);
}

extern u8 Actor3D_body_box[];

/* Sets up the actor: scale and colour, speeds cleared, model, sight probe, hit box, life (16 times
   the value in the kind's table) and the attack its hit sphere carries. Starts in action 0 with a 0x100-frame
   wait timer. */
void Actor3D_init(u8 *actor) {
    s32 health;
    s32 attack;
    u8 *params;

    ((s16 *)actor)[0x158 / 2] = 0x200;
    ((s16 *)actor)[0x15A / 2] = 0x200;
    ((s16 *)actor)[0x15C / 2] = 0x200;
    ((s16 *)actor)[0x15E / 2] = 0x4210;
    ((s16 *)actor)[0x54 / 2] = 0;
    ((s16 *)actor)[0x58 / 2] = 0;
    ((s16 *)actor)[0x48 / 2] = 0;
    ((s16 *)actor)[0x46 / 2] = 0;
    ((s16 *)actor)[0x44 / 2] = 0;
    ((s16 *)actor)[0x50 / 2] = 0;
    ((s16 *)actor)[0x4E / 2] = 0;
    ((s16 *)actor)[0x4C / 2] = 0;
    actor[0] |= 2;
    Obj_model_set(actor, 0);
    Sight_probe_init(actor + 0x348, 4, -0x60);
    ((u8 * *)actor)[0x78 / 4] = Actor3D_body_box;
    ((s16 *)actor)[0x6E / 2] = ((s16 *)actor)[0xB0 / 2] = Actor_param_tbl[actor[2]][8] * 16;
    actor[0x74] = 0;
    ((s16 *)actor)[0xB2 / 2] = 0;
    ((s32 *)actor)[0x358 / 4] = 0;
    ((s32 *)actor)[0x35C / 4] = 0;
    ((s32 *)actor)[0x368 / 4] = 0;
    ((s32 *)actor)[0x36C / 4] = 0;
    params = Actor_param_tbl[actor[2]];
    attack = params[0xB];
    ((s16 *)actor)[0x37C / 2] = 0x100;
    ((s16 *)actor)[0x37E / 2] = 0x40;
    ((s32 *)actor)[0x378 / 4] = attack | 0x1000000;
    Obj_anim_set(actor, 0, 0);
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
}

extern void (*Actor3D_act_tbl[])(UpdateActor *);
void Actor3D_hit_sphere_add(UpdateActor *actor);
/* Each frame: saves the pose, takes the damage received, and unless that removed the actor runs the
   sight probe and the action, steps the animation, collides with the map, adds the hit sphere and queues the
   shadow. Both arms of the test on `state` are the same and are there for the match. */
M2C_UNK Actor3D_play(void *arg0) {
#define actor ((UpdateActor *)arg0)
    UpdateState *state;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    actor->x15E = 0x4210;
    actor->pad75[0] = actor->x74;
    Actor3D_damage_take(actor);
    if (actor->routine != 2) {
        state = &actor->state;
        *(s32 *)((u8 *)actor + 0x358) = Sight_probe_check(state, actor);
        Actor3D_act_tbl[actor->step](actor);
        if (actor->action != actor->prevAction) {
            Obj_anim_set(actor, actor->action, 0);
        } else {
            Obj_anim_step(actor);
        }
        Actor3D_map_step(actor);
        if (state != NULL) {
            Actor3D_hit_sphere_add(actor);
        } else {
            Actor3D_hit_sphere_add(actor);
        }
        if (actor->flags & 2) {
            Shadow_queue_obj(actor, 0x78, 0x200, 0);
        }
    }
#undef actor
}

typedef struct { u8 pad0[0xB2]; s16 timer; u8 padB4[0x386 - 0xB4]; s16 total; } Hit10D838;
extern void Actor3D_hurt_set(u8 *);

/* Takes the damage in the hit word. It is ignored in actions 6 and 8 (thrown back). In action 7 it
   comes off life, and at 0 the actor leaves a blast and its drops and is removed. In other actions it only
   adds to a total that falls by 1 a frame; at the limit, or on a heavy hit (0x20000000), the actor is thrown
   back (action 6). In action 7 a second total, or a heavy hit, throws it again (action 8). */
void Actor3D_damage_take(u8 *actor) {
    TrailEffect *blast;
    s32 damage;
    s32 ignored;
    u8 limit;

    if (*(s16 *)(actor + 0xB2) != 0) {
        *(s16 *)(actor + 0xB2) = *(s16 *)(actor + 0xB2) - 1;
    }
    damage = *(s32 *)(actor + 0x368) & 0xFFFFFF;
    if (damage != 0) {
        ignored = actor[9] == 6;
        if (actor[9] == 8) {
            ignored = 1;
        }
        if (!ignored) {
            limit = Actor_param_tbl[actor[2]][9];
            if (actor[9] == 7) {
                *(s16 *)(actor + 0x6E) -= damage;
                Sound_call2(0xA0, actor + 0x14);
                *(s16 *)(actor + 0x15E) = 0x7FFF;
                if (*(s16 *)(actor + 0x6E) <= 0) {
                    blast = Effect_alloc();
                    if (blast != NULL) {
                        blast->flags = 5;
                        blast->type = 0x80;
                        blast->kind = 0;
                        *(EffectVecS *)((u8 *)blast + 0x38) = *(EffectVecS *)(actor + 0x14);
                    }
                    Obj_drops_spawn(actor, actor + 0x14);
                    actor[8] = 2;
                    actor[9] = 0;
                    actor[0xA] = 0;
                } else {
                    *(s16 *)(actor + 0x386) += damage;
                    if ((*(s32 *)(actor + 0x368) & 0x20000000) || *(s16 *)(actor + 0x386) >= limit * 16) {
                        actor[0xAC] = 5;
                        Actor3D_hurt_set(actor);
                        actor[9] = 8;
                        actor[0xA] = 0;
                    }
                }
            } else {
                *(s16 *)(actor + 0xB2) += damage;
                if ((*(s32 *)(actor + 0x368) & 0x20000000) || *(s16 *)(actor + 0xB2) >= limit * 16) {
                    actor[0xAC] = 3;
                    ((Hit10D838 *)actor)->timer = 0;
                    ((Hit10D838 *)actor)->total = 0;
                    *(s32 *)(actor + 0x378) = Actor_param_tbl[actor[2]][0xB] | 0x1000000;
                    Actor3D_hurt_set(actor);
                    actor[9] = 6;
                    actor[0xA] = 0;
                } else {
                    Sound_call2(0xA3, actor + 0x14);
                }
            }
        } else {
            Sound_call2(0xA3, actor + 0x14);
        }
    }
}

void Actor3D_fall_step(u8 *actor);

/* Starts the throw after a hit: sound, heading set straight away from where the hit came from (front
   or back alike), forward speed 0x80, upward speed 0x280 and gravity 0x40, and the first frame of the flight.
   The caller sets the action. */
void Actor3D_hurt_set(u8 *actor) {
    s32 code;

    Sound_call2(0x197, actor + 0x14);
    code = Hit_side_calc(actor + 0x14, actor + 0x370, *(s16 *)(actor + 0x56), 0);
    if (code & 0xFFFF0000) {
        *(s16 *)(actor + 0x56) = (code + 0x800) & 0xFFF;
    } else {
        *(s16 *)(actor + 0x56) = code;
    }
    *(s16 *)(actor + 0x44) = 0x80;
    *(s16 *)(actor + 0x46) = -0x280;
    *(s16 *)(actor + 0x4E) = 0x40;
    Actor3D_fall_step(actor);
}

/* Clears the hit words and adds this frame's hit sphere (radius 0x50, at 0x50 above the position)
   with the attack held at 0x378. What it hits or is hit by is read from 0x368 on the next frame. */
void Actor3D_hit_sphere_add(UpdateActor *actor) {
    typedef struct { s16 x, y, z, pad; } SVec8010DAFC;
    u8 *work = (u8 *)actor;

    *(s32 *)(work + 0x368) = 0;
    *(SVec8010DAFC *)(work + 0x360) = *(SVec8010DAFC *)(work + 0x14);
    *(u16 *)(work + 0x362) -= 0x50;
    Hit_sphere_add(work + 0x360, 0x50, 0, 0x8000, work[1], (s32 *)(work + 0x368),
                  *(s32 *)(work + 0x378) | 0x4080000, 0x800000, 0);
}

/* Collides with the map and notes a wall (bit 1 of the flags at 0x35C). On the ground (0x74 clear) a
   change of floor height takes the move back and sets bit 4, unless the actor was in the air last frame;
   bit 2 is then set whenever it is on the ground. */
void Actor3D_map_step(UpdateActor *actor) {
    u8 *probe = (u8 *)actor + 0x348;
    s32 floorY;

    M2C_FIELD(actor, s32 *, 0x35C) = 0;
    if (Obj_map_collide(actor) & 0xF00) {
        M2C_FIELD(actor, s32 *, 0x35C) |= 1;
    }
    if ((s8)actor->x74 == 0) {
        floorY = Obj_ground_height_get((u8 *)actor);
        if (floorY != actor->prevPos.y) {
            if ((s8)actor->pad75[0] == 0) {
                actor->pos = actor->prevPos;
                actor->fixed = actor->prevFixed;
                M2C_FIELD(actor, s32 *, 0x35C) |= 4;
            }
        } else {
            actor->pos.y = floorY;
            actor->fixed.y = floorY << 16;
        }
        M2C_FIELD(probe, s32 *, 0x14) |= 2;
    }
}

/* If the sight probe saw the player, starts the chase (action 3, animation 1, speed 0x20). */
M2C_UNK Actor3D_chase_try(actor)
    u8 *actor;
{

    if (*(s32 *)(actor + 0x358) != 0) {
        actor[0xAC] = 1;
        *(s16 *)(actor + 0x44) = 0x20;
        *(s16 *)(actor + 0x46) = 0;
        *(s16 *)(actor + 0x4E) = 0;
        actor[9] = 3;
        actor[0xA] = 0;
    }
}

M2C_UNK Actor3D_chase_try();
void Actor3D_walk_set();

/* Action 0, wait: counts down the timer at 0x37C and then starts walking. While it waits, seeing the
   player starts the chase. */
void Actor3D_act_wait(void *actor) {
    u16 timer;

    timer = M2C_FIELD(actor, u16 *, 0x37C) - 1;
    M2C_FIELD(actor, u16 *, 0x37C) = timer;
    if (!(timer & 0xFFFF)) {
        Actor3D_walk_set();
        return;
    }
    Actor3D_chase_try();
}

M2C_UNK Actor3D_chase_try(void *);
M2C_UNK Actor3D_wait_set(void *);
M2C_UNK Actor3D_turn_back_set();

/* Action 1, walk: moves ahead until the timer at 0x37E runs out (back to the wait). A wall or a change
   of floor height, up or down (values 1 and 4 at 0x35C), turns it around. Seeing the player starts the chase. */
void Actor3D_act_walk(void *actor) {
    u16 timer;

    if (M2C_FIELD(actor, s32 *, 0x35C) & 5) {
        Actor3D_turn_back_set();
        return;
    }
    timer = M2C_FIELD(actor, u16 *, 0x37E) - 1;
    M2C_FIELD(actor, u16 *, 0x37E) = timer;
    if (!(timer & 0xFFFF)) {
        Actor3D_wait_set(actor);
        return;
    }
    Obj_move_by_heading(actor, (s32) M2C_FIELD(actor, s16 *, 0x44), (s32) M2C_FIELD(actor, s16 *, 0x46), (s32) M2C_FIELD(actor, s16 *, 0x48));
    Actor3D_chase_try(actor);
}

/* Action 2, turn: turns 0x10 a frame toward the heading at 0x384, then walks. Seeing the player
   starts the chase. */
void Actor3D_act_turn(u8 *actor) {
    s16 angle = *(s16 *)(actor + 0x56);
    s16 target = *(s16 *)(actor + 0x384);
    s16 current;

    if (angle == target) {
        Actor3D_walk_set(actor);
    } else {
        current = angle;
        if (target < angle) {
            *(s16 *)(actor + 0x56) = current - 0x10;
        } else {
            *(s16 *)(actor + 0x56) = current + 0x10;
        }
        *(s16 *)(actor + 0x56) &= 0xFFF;
        Actor3D_chase_try(actor);
    }
}

void Obj_move_by_heading(void *, s32, s32, s32);
/* Action 3, chase: turns toward the player 0x40 a frame while moving. Turns around at a wall or a
   change of floor height. When the player is ahead and the value at 0x80 (squared distance) is at most
   1000000, starts the attack (action 4). */
void Actor3D_act_chase(u8 *actor) {
    u8 *player = (u8 *)&Player_work;
    if (*(s32 *)(actor + 0x35C) & 5) {
        Actor3D_turn_back_set(actor);
    } else {
        *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + ((s16 (*)(void *, void *, s16, s32))Vec_turn_step)(actor + 0x14, (M2C_UNK *)(player + 0x14), *(s16 *)(actor + 0x56), 0x40)) & 0xFFF;
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
        if (Vec_facing_check_fixed(actor + 0x1C, *(s16 *)(actor + 0x56), 0x400, player + 0x1C, Player_heading, 0x800) != 0
            && *(u32 *)(actor + 0x80) <= 0xF4240) {
            *(s16 *)(actor + 0x380) = 0x10;
            actor[0xAC] = 2;
            actor[9] = 4;
            actor[0xA] = 0;
        }
    }
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Actor3D_act_attack(u8 *work) {
    D_80115C10[work[0xa]](work);
}

/* First step of action 4: turns toward the player, with sound 0x196 when the low byte of 0xA4 is 0
   or 4. When the timer at 0x380 ends it takes the kind's second attack value and speed 0x200 for a dash of at
   most 0x3C frames. */
void Actor3D_act_attack_turn(u8 *actor) {
    u8 *pos = actor + 0x14;
    s16 turn = Vec_turn_step(pos, &Player_pos, *(s16 *)(actor + 0x56), 0x40);
    s32 footfall;

    *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn) & 0xFFF;
    footfall = actor[0xA4] == 0;
    if (actor[0xA4] == 4) {
        footfall = 1;
    }
    if (footfall) {
        Sound_call2(0x196, pos);
    }
    if (--*(u16 *)(actor + 0x380) == 0) {
        *(u16 *)(actor + 0x380) = 0x3C;
        *(s16 *)(actor + 0x44) = 0x200;
        ((s16 *)actor)[0x46 / 2] = 0;
        ((s16 *)actor)[0x4E / 2] = 0;
        *(s32 *)(actor + 0x378) = Actor_param_tbl[actor[2]][0xA] | 0x1000000;
        actor[0xA]++;
    }
}

void Swing_Camera2(s32 mode, s32 a, s32 b, void *pos);

/* Second step of action 4, the dash: runs ahead until a wall, a change of floor height or the timer ends it. At a wall,
   if bit 0x80 of byte 6 is set, the camera is jolted. Then puts the normal attack back and waits 0x30 frames. */
void Actor3D_act_attack_dash(u8 *actor) {
    u8 *probe = actor + 0x348;
    s32 done = 0;
    s32 footfall;

    if (*(s32 *)(actor + 0x35C) & 1) {
        done = 1;
        if (actor[6] & 0x80) {
            Swing_Camera2(0x1E, 0x3E8, 0x1388, actor + 0x14);
        }
    }
    footfall = actor[0xA4] == 0;
    if (actor[0xA4] == 4) {
        footfall = 1;
    }
    if (footfall) {
        Sound_call2(0x196, actor + 0x14);
    }
    if (*(s32 *)(probe + 0x14) & 4) {
        done = 1;
    }
    if (--*(u16 *)(probe + 0x38) == 0) {
        done = 1;
    }
    if (done) {
        actor[0xAC] = 0;
        *(s32 *)(probe + 0x30) = Actor_param_tbl[actor[2]][0xB] | 0x1000000;
        *(u16 *)(probe + 0x38) = 0x30;
        actor[0xA]++;
    } else {
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
    }
}

M2C_UNK Actor3D_back_away_set();

/* Last step of action 4: counts down the timer at 0x380, then backs away (action 5). */
void Actor3D_act_attack_wait(void *actor) {
    u16 timer;

    timer = M2C_FIELD(actor, u16 *, 0x380) - 1;
    M2C_FIELD(actor, u16 *, 0x380) = timer;
    if (!(timer & 0xFFFF)) {
        Actor3D_back_away_set();
    }
}

/* Action 5, back away: turns toward the player 0x80 a frame while moving at the speed set for
   backing (stopped at a wall or a change of floor height), and walks when the timer at 0x382 ends. */
void Actor3D_act_back_away(u8 *actor) {
    u8 *player = (u8 *)&Player_work;

    if (*(s32 *)(actor + 0x35C) & 5) {
        *(s16 *)(actor + 0x44) = 0;
    }
    if (--*(u16 *)(actor + 0x382) == 0) {
        Actor3D_walk_set(actor);
    } else {
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) +
            ((s16 (*)(void *, void *, s16, s32))Vec_turn_step)(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), 0x80)) & 0xFFF;
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
    }
}

void Actor3D_act_hurt_fall(u8 *work);
void Actor3D_act_hurt_bounce(u8 *work);

/* Runs one routine while the object's step (byte 0xA) is 0 and another one after it. */
void func_8010C35C(u8 *work) {
    if (work[0xA] == 0) {
        Actor3D_act_hurt_fall(work);
    } else {
        Actor3D_act_hurt_bounce(work);
    }
}

#include "stage_w4_launch.h"
#define W4A ((LaunchActor *)work)
/* First step of the thrown-back actions: moves through the air and, once on the ground again, starts
   a smaller bounce (higher in action 6 than in the other) and goes to the next step. A wall stops the
   forward speed. */
void Actor3D_act_hurt_fall(u8 *work) {
    Actor3D_wall_stop(work);
    if (W4A->busy == 0) {
        if (W4A->sub == 6) {
            W4A->velX = 0x40;
            W4A->velY = -0xE0;
        } else {
            W4A->velX = 0x40;
            W4A->velY = -0xA0;
        }
        do {
            W4A->accel = 0x20;
        } while (0);
        W4A->step++;
    }
    Actor3D_fall_step(work);
}

M2C_UNK Actor3D_wall_stop();
void Actor3D_fall_step(u8 *actor);
M2C_UNK Actor3D_turn_back_set(u8 *);

/* Second step of the thrown-back actions: flies until it is on the ground. Then action 6 goes on to
   action 7 (animation 4) and the other turns around and walks. */
void Actor3D_act_hurt_bounce(u8 *work) {
    Actor3D_wall_stop();
    if (M2C_FIELD(work, s8 *, 0x74) == 0) {
        if (M2C_FIELD(work, u8 *, 9) == 6) {
            M2C_FIELD(work, s8 *, 0xAC) = 4;
            M2C_FIELD(work, u8 *, 9) = 7U;
            M2C_FIELD(work, s8 *, 0xA) = 0;
            return;
        }
        Actor3D_turn_back_set(work);
        return;
    }
    Actor3D_fall_step(work);
}

/* If the map check noted a wall, clears the forward and side speeds. Returns that bit. */
s32 Actor3D_wall_stop(void *actor) {
    s32 wall;

    wall = M2C_FIELD(actor, s32 *, 0x35C) & 1;
    if (wall != 0) {
        M2C_FIELD(actor, s16 *, 0x44) = 0;
        M2C_FIELD(actor, s16 *, 0x48) = 0;
    }
    return wall;
}

/* One frame in the air: marks the actor off the ground, moves by its speeds and adds gravity (0x4E)
   to the vertical speed. */
void Actor3D_fall_step(u8 *actor) {
    actor[0x74] = 1;
    Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
    *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
}

/* Does nothing. */
void Actor3D_act_weak(void) {
}

/* Starts the wait: action 0, animation 0, timer 0x100. */
M2C_UNK Actor3D_wait_set(void *arg) {
    u8 *actor = arg;

    *(s16 *)(actor + 0x37C) = 0x100;
    actor[0xAC] = 0;
    actor[9] = 0;
    actor[0xA] = 0;
}

/* Starts the walk: action 1, animation 1, speed 0x18 for 0x40 frames. */
void Actor3D_walk_set(u8 *actor) {
    actor[0xAC] = 1;
    *(s16 *)(actor + 0x44) = 0x18;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x4E) = 0;
    *(s16 *)(actor + 0x37E) = 0x40;
    actor[9] = 1;
    actor[0xA] = 0;
}

/* Starts turning around: action 2, animation 1, target heading half a turn from the present one
   (also returned). */
s32 Actor3D_turn_back_set(u8 *actor) {
    s16 away;

    if (M2C_FIELD(actor, u8 *, 0xAC) != 1) {
        M2C_FIELD(actor, u8 *, 0xAC) = 1U;
    }
    M2C_FIELD(actor, s8 *, 9) = 2;
    M2C_FIELD(actor, s8 *, 0xA) = 0;
    away = (M2C_FIELD(actor, u16 *, 0x56) + 0x800) & 0xFFF;
    M2C_FIELD(actor, s16 *, 0x384) = away;
    return (s32) away;
}

/* Starts backing away: action 5, animation 2, speed -0x80 for 12 frames. */
M2C_UNK Actor3D_back_away_set(u8 *actor)
{
    actor[0xAC] = 2;
    *(s16 *)(actor + 0x44) = -0x80;
    *(s16 *)(actor + 0x382) = 0xC;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x4E) = 0;
    actor[9] = 5;
    actor[0xA] = 0;
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor3D_free alone has 144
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
void Actor3D_free(void) {
    ((void (*)())Actor_free)();
}

#include "stage_vec_pair.h"
extern void (*Actor4B_mode_tbl[])(u8 *);
void Obj_anim_step();

/* Each frame: saves the last position, angles and animation, draws a new random number for the work
   area and runs the mode routine. Then starts a changed animation, or steps it (held on one frame while
   flag 0x10 is clear), and adds the hit sphere while flag 8 is set. */
void Actor4B_main(u8 *actor) {
    u8 *work;

    actor[0xAD] = actor[0xAC];
    *(PairPos *)(actor + 0x2C) = *(PairPos *)(actor + 0x14);
    *(PairRect *)(actor + 0x34) = *(PairRect *)(actor + 0x1C);
    *(PairPos *)(actor + 0x5C) = *(PairPos *)(actor + 0x54);
    *(u16 *)(actor + 0x15E) = 0x4210;
    *(u16 *)(actor + 0x32E) = rand();
    Actor4B_mode_tbl[actor[8]](actor);
    work = actor + 0x328;
    if (actor[0xAD] != actor[0xAC]) {
        Obj_anim_set(actor, actor[0xAC], 0);
    } else if (*(u16 *)(actor + 0x32C) & 0x10) {
        Obj_anim_step(actor);
    } else {
        Obj_anim_set(actor, actor[0xAD], actor[0xA4]);
    }
    if (*(u16 *)(work + 4) & 8) {
        Actor4B_hit_add(actor);
    }
}

#include "stage_spawn_fields.h"
extern u8 Actor4B_body_box[];

/* Sets up the model, scale, sight probe, body box and life (16 times the kind's table value) and
   goes to mode 1 in action 1. The work flags at 0x32C start as 0x5A: takes damage (2), hit sphere (8),
   animation runs (0x10) and 0x40, whose use was not found. */
void Actor4B_init(u8 *actor) {
    u8 value;
    SpawnFields *fields = (SpawnFields *)actor;

    actor[0xF] = 1;
    *(u16 *)(actor + 0x54) = 0;
    *(u16 *)(actor + 0x58) = 0;
    *(u32 *)(actor + 0x64) = 0;
    actor[0] |= 2;
    Obj_model_set(actor, (s32)(actor + 3));
    *(u32 *)(actor + 0x158) = 0x02000200;
    *(u32 *)(actor + 0x15C) = 0x200;
    *(u16 *)(actor + 0x32C) = 0x5A;
    *(u32 *)(actor + 0x330) = 0;
    *(u32 *)(actor + 0x334) = 0;
    Sight_probe_init(actor + 0x350, Actor_param_tbl[actor[2]][0xF], -0x60);
    fields->unk340 = 0;
    fields->unk344 = 0;
    fields->unk354 = 0;
    fields->unk366 = 0;
    value = Actor_param_tbl[actor[2]][8];
    *(u8 **)(actor + 0x78) = Actor4B_body_box;
    actor[8] = 1;
    actor[9] = 1;
    *(u16 *)(actor + 0xA) = 0;
    *(u16 *)(actor + 0x6E) = value << 4;
    *(u16 *)(actor + 0xB0) = value << 4;
    *(u16 *)(actor + 0xB2) = value << 4;
    Obj_anim_set(actor, 1, 0);
    *(u16 *)(actor + 0x15E) = 0x4210;
    *(u16 *)(actor + 0x44) = 0x180;
    *(u16 *)(actor + 0x48) = 0;
    *(u16 *)(actor + 0x46) = 0;
    *(u32 *)(actor + 0x4C) = 0;
    *(u32 *)(actor + 0x50) = 0;
}

M2C_UNK Actor4B_effect17_spawn();
void Actor4B_act_pick(void *arg);
M2C_UNK Actor4B_damage_take(s32);
extern s32 (*Actor4B_act_tbl[])();

/* Each frame: notes whether the sight probe saw the player (flag 0x20), takes damage, runs the action,
   and when x crosses one of four lines around the strip from -0x400 to 0 spawns an effect of kind 0x17
   at that side of it. When the action has set flag 1 it picks the next action. The damage total for the
   stagger falls by 1 a frame. */
void Actor4B_play(s32 actor) {
    s16 pile;
    s16 prevX;
    s32 crossing;
    u16 flags;
    void *work;

    work = actor + 0x328;
    if (Sight_probe_check(actor + 0x350, actor) != 0) {
        flags = M2C_FIELD(actor, u16 *, 0x32C) | 0x20;
    } else {
        flags = M2C_FIELD(actor, u16 *, 0x32C) & 0xFFDF;
    }
    M2C_FIELD(actor, u16 *, 0x32C) = flags;
    if (M2C_FIELD(work, u16 *, 4) & 2) {
        Actor4B_damage_take(actor);
    }
    Actor4B_act_tbl[M2C_FIELD(actor, u8 *, 9)](actor);
    prevX = M2C_FIELD(actor, s16 *, 0x2C);
    crossing = 0;
    if (prevX < -0x500) {
        crossing = M2C_FIELD(actor, s16 *, 0x14) >= -0x500;
    }
    if ((prevX >= -0x2FF) && (M2C_FIELD(actor, s16 *, 0x14) < -0x2FF)) {
        crossing = 2;
    }
    if ((M2C_FIELD(actor, s16 *, 0x2C) >= 0x101) && (M2C_FIELD(actor, s16 *, 0x14) < 0x101)) {
        crossing = 3;
    }
    if ((M2C_FIELD(actor, s16 *, 0x2C) < -0x100) && (M2C_FIELD(actor, s16 *, 0x14) >= -0x100)) {
        crossing = 4;
    }
    if (crossing != 0) {
        Actor4B_effect17_spawn(actor, crossing - 1);
    }
    if (M2C_FIELD(work, u16 *, 4) & 1) {
        Actor4B_act_pick(actor);
        M2C_FIELD(actor, s16 *, 0xA) = 0;
        M2C_FIELD(work, u16 *, 4) = (u16) (M2C_FIELD(work, u16 *, 4) & 0xFFFE);
    }
    pile = M2C_FIELD(work, s16 *, 0xE);
    if (pile != 0) {
        M2C_FIELD(work, s16 *, 0xE) = (s16) (pile - 1);
    }
    M2C_FIELD(work, s32 *, 0x18) = 0;
}

void Obj_move_by_heading(void *, s32, s32, s32);
void Actor_free(u8 *);
void Obj_drops_spawn(void *, void *);
void func_8010D890(u16 *pos);

/* Mode 2, dying: falls with animation 4 until y reaches -1, then makes blasts at four joints,
   drops its pickups and frees itself. */
void Actor4B_die(u8 *actor) {
    u8 *parts;

    switch (actor[0xB]) {
    case 0:
        *(u16 *)(actor + 0x44) = 0;
        *(u16 *)(actor + 0x46) = 0;
        *(u16 *)(actor + 0x48) = 0;
        actor[0xAC] = 4;
        actor[0xB]++;
        break;
    case 1:
        *(u16 *)(actor + 0x46) += 0x40;
        Obj_move_by_heading(actor, 0, *(s16 *)(actor + 0x46), 0);
        if (*(s16 *)(actor + 0x16) >= -1) {
            parts = actor + 0x180;
            func_8010D890(parts);
            func_8010D890(actor + 0x188);
            func_8010D890(actor + 0x1B8);
            func_8010D890(actor + 0x1C0);
            Obj_drops_spawn(actor, parts);
            Actor_free(actor);
        }
        break;
    }
}

/* Mode 3: only selects animation 0. What sets this mode is unknown. */
void Actor4B_mode3(void *actor) {
    M2C_FIELD(actor, s8 *, 0xAC) = 0;
}

/* Action 0, wait: turns toward the player 8 a frame. After 30 frames it asks for the next action,
   noting that the player was seen (0x80) and was also straight ahead (0x100). */
void Actor4B_act_wait(u8 *actor) {
    u8 *work = actor + 0x328;
    s32 hit;
    u16 flags;

    hit = Actor4B_turn_to_player(actor, 2, 8);
    switch (actor[0xB]) {
    case 0:
        *(u16 *)(actor + 0x330) = 0x1E;
        actor[0xAC] = 0;
        actor[0xB] = 1;
        break;
    case 1:
        if (--*(s16 *)(actor + 0x330) == 0) {
            actor[0xB] = 2;
        }
        break;
    case 2:
        flags = *(u16 *)(actor + 0x32C);
        if (flags & 0x20) {
            *(u16 *)(actor + 0x32C) = flags | 0x80;
            if (hit & 2) {
                *(u16 *)(actor + 0x32C) = flags | 0x180;
            }
        }
        *(u16 *)(work + 4) |= 1;
        break;
    }
}

RODATA_FILE(05);
typedef struct { s16 x, y, z, pad; } Vec_8010CB98;
typedef struct { s32 x, y, z, pad; } Fixed_8010CB98;
typedef struct {
    u8 pad0[0xB];
    u8 step;
    u8 padC[8];
    Vec_8010CB98 pos;
    Fixed_8010CB98 fixed;
    Vec_8010CB98 prevPos;
    Fixed_8010CB98 prevFixed;
    s16 speed;
    u8 pad46[0x10];
    s16 angle;
    u8 pad58[0x4F];
    s8 animEnd;
    u8 padA8[4];
    u8 action;
} Actor_8010CB98;
typedef struct { u8 pad0[4]; u16 flags; u16 random; s16 timer; u8 padA[0x32]; s16 turn; } Work_8010CB98;
/* Action 1, wander: at a height held at y -0x200, goes straight, curves or stops and turns round, by
   random timers. Turns round when the floor ahead changes or it leaves its two ranges of x. Seeing the
   player asks for the next action. */
void Actor4B_act_wander(void *arg) {
    extern s32 Actor4B_edge_check(u8 *actor);
    Actor_8010CB98 *actor = arg;
    Work_8010CB98 *work = (Work_8010CB98 *)((u8 *)actor + 0x328);
    s32 roll;

    switch (actor->step) {
    case 0:
        actor->step = 1;
        work->timer = work->random % 60 + 0x1E;
        break;
    case 1:
        if (--work->timer == 0) {
            roll = work->random & 0xF;
            actor->speed = 0x180;
            if (roll < 7) {
                work->turn = 0;
                actor->step = 0;
            } else if (roll < 0xB) {
                work->turn = 0x20;
                actor->step = 0;
            } else if (roll < 0xF) {
                work->turn = -0x20;
                actor->step = 0;
            } else {
                work->turn = 0;
                actor->speed = 0;
                actor->step = 2;
            }
        }
        break;
    case 2:
        actor->step = 3;
        actor->action = 2;
        break;
    case 3:
        if (actor->animEnd == -1) {
            actor->step = 4;
        }
        break;
    case 4:
        actor->step = 1;
        actor->speed = 0x180;
        actor->action = 1;
        actor->angle -= 0x800;
        work->timer = 2;
        break;
    }
    actor->angle = (actor->angle + work->turn) & 0xFFF;
    Obj_move_by_heading(actor, actor->speed, 0, 0);
    if ((s16)Actor4B_edge_check((u8 *)actor) != 0) {
        actor->pos = actor->prevPos;
        actor->fixed = actor->prevFixed;
        work->turn = 0;
        actor->speed = 0;
        actor->step = 2;
    }
    actor->pos.y = -0x200;
    actor->fixed.y = 0xFE000000;
    if (work->flags & 0x20) {
        work->flags |= 1;
    }
}

typedef struct {
    u8 pad0[0xB];
    u8 step;
    u8 padC[8];
    s16 x, y, z, pad1A;
    s32 fixedX, fixedY, fixedZ, pad28;
    u8 pad2C[0x18];
    s16 speed, rise;
    s32 climb;
    u8 pad4C[0xA];
    s16 angle;
    u8 pad58[0x4F];
    s8 animEnd;
    u8 padA8[4];
    u8 action;
} Actor_8010CDB0;
typedef struct {
    u8 pad0[4];
    u16 flags;
    u8 pad6[2];
    s16 timer, span;
    u8 padC[0x2C];
    s16 from, to;
} Work_8010CDB0;
/* Action 2, jump down: walks to a starting point on its side, turns toward the middle, runs and
   leaps, falls to y -1, is put at x -0x200, slides to a stop and asks for the next action. */
void Actor4B_act_jump_down(void *arg) {
#define actor ((Actor_8010CDB0 *)arg)
#define MOVE_8010CDB0 ((s32 (*)(void *, s32, s32, s32))Obj_move_by_heading)
    Work_8010CDB0 *work = (Work_8010CDB0 *)((u8 *)actor + 0x328);

    switch (actor->step) {
    case 0:
        actor->action = 1;
        if (actor->x < -0x200) {
            if (actor->x < -0x800) {
                actor->step = 5;
                work->to = 0xC00;
            } else {
                actor->step = 1;
                work->to = 0x400;
            }
        } else if (actor->x > 0x400) {
            actor->step = 5;
            work->to = 0x400;
        } else {
            actor->step = 1;
            work->to = 0xC00;
        }
        work->from = actor->angle;
        work->timer = work->span = 0x1E;
        if (work->to - work->from >= 0x800) {
            work->from += 0x1000;
        } else if (work->from - work->to >= 0x800) {
            work->to += 0x1000;
        }
        break;
    case 1:
        work->timer--;
        actor->angle = (work->timer * work->from + (work->span - work->timer) * work->to) / work->span;
        if (work->timer == 0) {
            actor->angle = work->to & 0xFFF;
            actor->speed = 0x200;
            actor->step = 2;
        }
        break;
    case 2:
        MOVE_8010CDB0(actor, actor->speed, 0, 0);
        if (actor->x < -0x200) {
            if (actor->x < -0xA00) {
                actor->action = 2;
                actor->step = 3;
            }
        } else if (actor->x > 0x600) {
            actor->action = 2;
            actor->step = 3;
        }
        break;
    case 3:
        if (actor->animEnd == -1) {
            actor->step = 4;
        }
        break;
    case 4:
        actor->action = 1;
        actor->step = 6;
        actor->angle = (actor->angle + 0x800) & 0xFFF;
        break;
    case 5:
        work->timer--;
        actor->angle = (work->timer * work->from + (work->span - work->timer) * work->to) / work->span;
        if (work->timer == 0) {
            actor->angle = work->to & 0xFFF;
            actor->speed = 0x200;
            actor->step = 6;
        }
        break;
    case 6:
        MOVE_8010CDB0(actor, actor->speed, 0, 0);
        if (actor->x < -0x200) {
            if (actor->x > -0x800) {
                actor->action = 8;
                actor->step = 7;
            }
        } else if (actor->x < 0x400) {
            actor->action = 8;
            actor->step = 7;
        }
        break;
    case 7:
        MOVE_8010CDB0(actor, actor->speed, 0, 0);
        if (actor->animEnd == -1) {
            actor->action = 9;
            actor->step = 8;
        }
        break;
    case 8:
        MOVE_8010CDB0(actor, actor->speed, 0, 0);
        if (actor->animEnd == -1) {
            actor->action = 0xA;
            actor->step = 9;
            actor->rise = 0;
        }
        break;
    case 9:
        actor->rise += 0x40;
        MOVE_8010CDB0(actor, actor->speed, actor->rise, 0);
        if (actor->y >= -1) {
            actor->x = -0x200;
            actor->y = -1;
            actor->action = 0xB;
            actor->step = 0xA;
            actor->rise = 0;
            actor->climb = 0;
            actor->fixedX = actor->x << 16;
            actor->fixedY = actor->y << 16;
        }
        break;
    case 10:
        actor->speed -= 0x20;
        MOVE_8010CDB0(actor, actor->speed, 0, 0);
        if (actor->speed == 0) {
            actor->action = 0;
            work->flags |= 1;
        }
        break;
    }
#undef MOVE_8010CDB0
#undef actor
}

/* Action 3, jump up: crouches, leaps forward and up with a sound, lands and moves on a little, then
   resets the sight probe and asks for the next action. */
void Actor4B_act_jump_up(void *arg) {
    typedef struct {
        u8 pad0[0x4];
        u16 flags;
        u8 pad6[0x8 - 0x6];
        s16 timer;
        u8 padA[0x28 - 0xA];
        u8 effect[4];
    } State_8010D1E4;
    typedef struct {
        u8 pad0[0xB];
        u8 step;
        u8 padC[0x14 - 0xC];
        s16 pos[4];
        u8 pad1C[0x44 - 0x1C];
        s16 forward, rise;
        u8 pad48[0xA7 - 0x48];
        s8 animCode;
        u8 padA8[0xAC - 0xA8];
        u8 action;
        u8 padAD[0x328 - 0xAD];
        State_8010D1E4 state;
    } Actor_8010D1E4;
    void Sight_probe_reset();
    Actor_8010D1E4 *actor = arg;
    State_8010D1E4 *state = &actor->state;

    switch (actor->step) {
    case 0:
        actor->action = 0xC;
        actor->step = 1;
        break;
    case 1:
        if (actor->animCode == -1) {
            actor->forward = 0x200;
            actor->rise = -0x400;
            state->timer = 0x10;
            actor->action = 0xD;
            actor->step = 2;
            Sound_call2(0x194, actor->pos);
        }
        break;
    case 2:
        state->timer--;
        Obj_move_by_heading(actor, actor->forward, actor->rise, 0);
        actor->rise += 0x40;
        if (state->timer == 0) {
            actor->action = 0xE;
            actor->step = 3;
        }
        break;
    case 3:
        actor->rise = 0;
        Obj_move_by_heading(actor, actor->forward, 0, 0);
        if (actor->animCode == -1) {
            actor->forward = 0x180;
            actor->rise = 0;
            actor->action = 0xF;
            actor->step = 4;
        }
        break;
    case 4:
        Obj_move_by_heading(actor, actor->forward, 0, 0);
        if (actor->animCode == -1) {
            Sight_probe_reset(state->effect);
            actor->action = 1;
            state->flags |= 1;
        }
        break;
    }
}

typedef struct {
    s16 x, y, z, pad;
} Vec_8010D374;

typedef struct {
    s32 x, y, z, pad;
} Fixed_8010D374;

typedef struct {
    u8 pad00[4];
    u16 flags;          /* 0x04 */
    u16 random;         /* 0x06 */
    s16 timer;          /* 0x08 */
    s16 duration;       /* 0x0A */
    u8 pad0C[0x2C];
    s16 fromHeading;    /* 0x38 */
    s16 toHeading;      /* 0x3A */
    u8 pad3C[2];
    s16 count;          /* 0x3E */
    Vec_8010D374 from;  /* 0x40 */
    Vec_8010D374 to;    /* 0x48 */
} Work_8010D374;

typedef struct {
    u8 pad00[0xB];
    u8 step;            /* 0x0B */
    u8 pad0C[8];
    Vec_8010D374 pos;   /* 0x14 */
    Fixed_8010D374 fixed;   /* 0x1C */
    u8 pad2C[0x1A];
    s16 rise;           /* 0x46 */
    u8 pad48[0xC];
    Vec_8010D374 rot;   /* 0x54 */
    u8 pad5C[0x4B];
    s8 seqCode;         /* 0xA7 */
    u8 padA8[4];
    u8 action;          /* 0xAC */
    u8 padAD[0x27B];
    Work_8010D374 work; /* 0x328 */
} Actor_8010D374;

/* Action 4, a jump of 30 frames. If the player was seen and fewer than three attacks were made, it
   turns to the player on the way and keeps its x; else it turns along x and lands at x -0x200. */
void Actor4B_act_jump_turn(Actor_8010D374 *actor) {
    Work_8010D374 *work = &actor->work;
    Actor_8010D374 *player = (Actor_8010D374 *)&Player_work;
    s16 heading;

    switch (actor->step) {
    case 0:
        work->to = actor->pos;
        work->from = work->to;
        work->fromHeading = actor->rot.y;
        if ((work->flags & 0x80) && work->count < 3) {
            work->toHeading = Vec_heading(&work->to, &player->pos);
        } else {
            heading = 0xC00;
            if (work->random & 1) {
                heading = 0x400;
            }
            work->toHeading = heading;
            work->to.x = -0x200;
        }
        if (work->toHeading - work->fromHeading >= 0x800) {
            work->fromHeading += 0x1000;
        } else if (work->fromHeading - work->toHeading >= 0x800) {
            work->toHeading += 0x1000;
        }
        work->timer = work->duration = 0x1E;
        actor->action = 0x10;
        actor->step = 1;
        break;
    case 1:
        if (actor->seqCode == -1) {
            actor->action = 0x11;
            actor->rise = -0x400;
            actor->step = 2;
            Sound_call2(0x194, &actor->pos);
        }
        break;
    case 2:
        if (actor->rise >= 0) {
            actor->action = 0x12;
        }
        work->timer--;
        Obj_move_by_heading(actor, 0, actor->rise += 0x40, 0);
        actor->pos.x = (work->timer * work->from.x + (work->duration - work->timer) * work->to.x) / work->duration;
        actor->rot.y = (work->timer * work->fromHeading + (work->duration - work->timer) * work->toHeading) / work->duration;
        if (work->timer == 0) {
            actor->pos = work->to;
            actor->action = 0x13;
            actor->step = 3;
            actor->fixed.x = actor->pos.x << 16;
            actor->fixed.y = actor->pos.y << 16;
            actor->fixed.z = actor->pos.z << 16;
            actor->rot.y = work->toHeading & 0xFFF;
        }
        break;
    case 3:
        if (actor->seqCode == -1) {
            work->flags |= 1;
        }
        break;
    }
}

M2C_UNK Actor4B_shot_spawn(void *);
M2C_UNK Actor4B_turn_to_player(void *, M2C_UNK, M2C_UNK);

/* Action 5, shoot: raises into the pose, then for 60 frames turns toward the player and fires every
   16th frame (three shots), lowers again and asks for the next action. */
void Actor4B_act_shoot(void *actor) {
    u16 timer;
    u8 step;

    step = M2C_FIELD(actor, u8 *, 0xB);
    switch (step) {                              /* irregular */
    case 0:
        M2C_FIELD(actor, s8 *, 0xAC) = 5;
        M2C_FIELD(actor, u8 *, 0xB) = 1U;
        return;
    case 1:
        if (M2C_FIELD(actor, s8 *, 0xA7) == -1) {
            M2C_FIELD(actor, u16 *, 0x330) = 0x3CU;
            M2C_FIELD(actor, s8 *, 0xAC) = 6;
            M2C_FIELD(actor, u8 *, 0xB) = 2U;
            return;
        }
        return;
    case 2:
        Actor4B_turn_to_player(actor, 2, 0x10);
        if (!(M2C_FIELD(actor, u16 *, 0x330) & 0xF)) {
            Actor4B_shot_spawn(actor);
        }
        timer = M2C_FIELD(actor, u16 *, 0x330) - 1;
        M2C_FIELD(actor, u16 *, 0x330) = timer;
        if ((timer << 0x10) == 0) {
            M2C_FIELD(actor, s8 *, 0xAC) = 7;
            M2C_FIELD(actor, u8 *, 0xB) = 3U;
            return;
        }
        break;
    case 3:
        if (M2C_FIELD(actor, s8 *, 0xA7) == -1) {
            M2C_FIELD(actor, u16 *, 0x32C) = (u16) (M2C_FIELD(actor, u16 *, 0x32C) | 1);
        }
        break;
    }
}

/* Action 6, attack: plays animation 3 once and asks for the next action. While it runs, the hit
   sphere moves to joint 8 with the second attack of the kind's table. */
void Actor4B_act_attack(void *actor) {
    u8 step;

    step = M2C_FIELD(actor, u8 *, 0xB);
    switch (step) {                              /* irregular */
    case 0:
        M2C_FIELD(actor, s8 *, 0xAC) = 3;
        M2C_FIELD(actor, u8 *, 0xB) = 1U;
        return;
    case 1:
        if (M2C_FIELD(actor, s8 *, 0xA7) == -1) {
            M2C_FIELD(actor, u16 *, 0x32C) = (u16) (M2C_FIELD(actor, u16 *, 0x32C) | 1);
        }
        return;
    }
}

/* Action 7, hurt: plays animation 4 once and asks for the next action. Picked when damage taken
   while attacking reaches the limit. */
void Actor4B_act_hurt(void *actor) {
    u8 step;

    step = M2C_FIELD(actor, u8 *, 0xB);
    switch (step) {                              /* irregular */
    case 0:
        M2C_FIELD(actor, s8 *, 0xAC) = 4;
        M2C_FIELD(actor, u8 *, 0xB) = 1U;
        return;
    case 1:
        if (M2C_FIELD(actor, s8 *, 0xA7) == -1) {
            M2C_FIELD(actor, u16 *, 0x32C) = (u16) (M2C_FIELD(actor, u16 *, 0x32C) | 1);
        }
        return;
    }
}

/* Spawns a child effect at the given position. */
void func_8010D890(u16 *pos) {
    u8 *child = Effect_alloc();

    if (child != 0) {
        child[0] = 5;
        child[2] = 0x80;
        child[3] = 0x42;
        *(u16 *)(child + 0x38) = pos[0];
        *(u16 *)(child + 0x3A) = pos[1];
        *(u16 *)(child + 0x3C) = pos[2];
    }
}

/* Takes a shot slot for a kind 0x28 shot at joint 1 with the actor's pitch and heading, and plays
   sound 0x193 even when no slot was free. */
s32 Actor4B_shot_spawn(void *actor) {
    u8 *effect;

    effect = (u8 *)Shot_alloc();
    if (effect) {
        effect[0] = 5;
        effect[2] = 0x28;
        effect[3] = 0;
        *(PairPos *)(effect + 0x14) = *(PairPos *)((u8 *)actor + 0x188);
        *(u16 *)(effect + 0x64) = *(u16 *)((u8 *)actor + 0x54);
        *(u16 *)(effect + 0x66) = *(u16 *)((u8 *)actor + 0x56);
    }
    return Sound_call2(0x193, actor + 0x14);
}

/* Spawns an effect of kind 0x17 on one of two lines: x 0 when side has the value 2 in it, else x
   -0x400. y is 0x80 above the actor. The lowest bit of side picks which of two sounds plays. */
M2C_UNK Actor4B_effect17_spawn(actor, side)
    u8 *actor;
    u8 side;
{
    u8 *effect = (u8 *)Effect_alloc();
    u8 *pos;

    if (effect) {
        effect[0] = 5;
        effect[2] = 0x17;
        effect[3] = 0;
        effect[0xC] = side;
        /* The pointer goes through a second variable on both arms. The
           compiler then places the copy of `side` after the call, as the
           original does. The loop that runs once keeps `actor` in s0. */
        if (side & 2) {
            *(u16 *)(effect + 0x38) = 0;
            pos = effect;
        } else {
            *(s16 *)(effect + 0x38) = -0x400;
            pos = effect;
        }
        effect = pos;
        *(u16 *)(effect + 0x3A) = *(u16 *)(actor + 0x16) - 0x80;
        do {
            *(u16 *)(effect + 0x3C) = *(u16 *)(actor + 0x18);
        } while (0);
    }
    Sound_call2(!(side & 1) ? 0x192 : 0x195, actor + 0x14);
}
extern PairPos Player_aim_point;
extern PairPos D_800B5558;
s32 Obj_aim_bearing_flags();

/* Turns the heading toward the player by speed unless the player is already ahead within the angle
   that shift gives (tangent 2^(shift - 9)). Returns the bearing flags. */
M2C_UNK Actor4B_turn_to_player(void *actor, M2C_UNK shift, M2C_UNK speed) {
    s16 local[8];
    PairPos shifts;
    s32 hit;

    Player_aim_point = D_800B5558;
    *(PairPos *)((u8 *)actor + 0xC4) = *(PairPos *)((u8 *)actor + 0x180);
    shifts.x = shift;
    shifts.y = 9;
    shifts.z = 4;
    hit = Obj_aim_bearing_flags(actor, &Player_work, &shifts, local);
    if (!(hit & 2)) {
        if (hit & 1) {
            *(u16 *)((u8 *)actor + 0x56) -= speed;
        } else {
            *(u16 *)((u8 *)actor + 0x56) += speed;
        }
        *(u16 *)((u8 *)actor + 0x56) &= 0xFFF;
    }
    return hit;
}

typedef struct {
    u8 pad0[4];
    u16 flags, roll;
    u8 pad8[0x3E - 8];
    s16 tries;
} ChooseWork_8010DB28;

typedef struct {
    u8 pad0[9];
    u8 step;
    u8 padA[0x80 - 0xA];
    u32 distance;
    u8 pad84[0x328 - 0x84];
    ChooseWork_8010DB28 work;
} ChooseActor_8010DB28;

/* Picks the next action from the present one. After a stagger (flag 0x200): action 7. After the wait it
   shoots (5) or strikes (6) when the player was seen straight ahead, else it jumps (4). After the jump
   it attacks when the player had been seen, up to three attacks in a row; else it jumps back up (3),
   wanders (1), jumps down (2) and jumps again (4). */
void Actor4B_act_pick(void *arg) {
    ChooseActor_8010DB28 *actor = arg;
    ChooseWork_8010DB28 *work = &actor->work;

    if (work->flags & 0x200) {
        work->flags &= ~0x200;
        actor->step = 7;
    } else {
        switch (actor->step) {
        case 0:
            {
                u16 flags = work->flags;

                work->flags = flags & ~4;
                if ((flags & 0x100) && work->tries < 3) {
                    work->flags |= 4;
                    if (actor->distance > 0x40000) {
                        actor->step = 5;
                    } else if ((work->roll & 0xF) < 0xD) {
                        actor->step = 6;
                    } else {
                        actor->step = 5;
                    }
                } else {
                    actor->step = 4;
                }
                work->flags &= ~0x100;
            }
            break;
        case 1:
            actor->step = 2;
            break;
        case 2:
            work->flags |= 0x80;
            actor->step = 4;
            break;
        case 3:
            actor->step = 1;
            break;
        case 4:
            if (work->flags & 0x80) {
                if (work->tries < 3) {
                    work->flags |= 4;
                    if (actor->distance > 0x40000) {
                        actor->step = 5;
                    } else if ((work->roll & 0xF) < 0xD) {
                        actor->step = 6;
                    } else {
                        actor->step = 5;
                    }
                } else {
                    work->tries = 0;
                    actor->step = 3;
                }
            } else {
                work->tries = 0;
                actor->step = 3;
            }
            work->flags &= ~0x80;
            break;
        case 5:
        case 6:
            work->tries++;
        case 7:
            actor->step = 0;
            break;
        }
    }
}

s32 Map_ground_height_box_get();

/* 1 when the floor 0x100 ahead (in z) differs from the floor here, or x is outside the two ranges
   -0x1100 to -0x500 and 0x100 to 0xD00. */
s32 Actor4B_edge_check(u8 *actor) {
    PairPos ahead;
    s32 blocked = 0;
    s16 floorAhead;
    s16 x;

    ahead = *(PairPos *)(actor + 0x14);
    if ((u32)(*(u16 *)(actor + 0x56) - 0x400) >= 0x800) {
        ahead.z -= 0x100;
    } else {
        ahead.z += 0x100;
    }
    floorAhead = Map_ground_height_box_get(&ahead, 0, 0, actor[1]);
    if (floorAhead != (s16)Map_ground_height_box_get(actor + 0x14, 0, 0, actor[1])) {
        blocked = 1;
    }
    x = *(s16 *)(actor + 0x14);
    if (x < -0x200) {
        if ((u16)(x + 0x1100) >= 0xC01) {
            blocked = 1;
        }
    } else if ((u16)(x - 0x100) >= 0xC01) {
        blocked = 1;
    }
    return blocked;
}

void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

/* Adds this frame's hit sphere (radius 0x80): normally at joint 0 with the first attack of the
   kind's table, in step 1 of action 6 at joint 8 with the second. Returns 1. */
s32 Actor4B_hit_add(u8 *actor) {
    typedef struct { u8 b[8]; } Vec8;

    if ((*(u32 *)(actor + 8) & 0xFF00FF00) == 0x01000600) {
        *(u16 *)(actor + 0x334) = Actor_param_tbl[actor[2]][0xB];
        *(Vec8 *)(actor + 0x338) = *(Vec8 *)(actor + 0x1C0);
        Hit_sphere_add(actor + 0x338, 0x80, 0, 0x8000, actor[1], (s32 *)(actor + 0x340),
                      *(u16 *)(actor + 0x334) | 0x05880000, 0x800000, 0);
    } else {
        *(u16 *)(actor + 0x334) = Actor_param_tbl[actor[2]][0xA];
        *(Vec8 *)(actor + 0x338) = *(Vec8 *)(actor + 0x180);
        Hit_sphere_add(actor + 0x338, 0x80, 0, 0x8000, actor[1], (s32 *)(actor + 0x340),
                      *(u16 *)(actor + 0x334) | 0x04880000, 0x800000, 0);
    }
    return 1;
}

/* Takes the damage of a hit from the hit word. Life ends (blast and mode 2) only with x from -0x400
   to 0; elsewhere it stays at 1. While flag 4 is set the damage also adds up, and at 4 times the table's
   limit the actor staggers. */
M2C_UNK Actor4B_damage_take(s32 actorAddr) {
    u8 *actor = (u8 *)actorAddr;
    u8 *work = actor + 0x328;
    s32 hit = *(s32 *)(actor + 0x340);
    s32 damage = hit & 0xFFFFFF;

    *(u16 *)(actor + 0xB2) = *(u16 *)(actor + 0x6E);
    if (damage != 0 && (hit & 0x18000000)) {
        *(s16 *)(actor + 0x15E) = 0x7FFF;
        *(u16 *)(actor + 0x6E) -= damage;
        Sound_call2(0xA0, actor + 0x14);
    }
    damage = *(s16 *)(actor + 0xB2) - *(s16 *)(actor + 0x6E);
    if (damage != 0) {
        if (*(s16 *)(actor + 0x6E) <= 0) {
            if ((u16)(*(u16 *)(actor + 0x14) + 0x400) < 0x401) {
                func_8010D890(actor + 0x14);
                actor[8] = 2;
                actor[9] = 0;
                *(u16 *)(actor + 0xA) = 0;
                return 1;
            }
            *(u16 *)(actor + 0x6E) = 1;
        }
        if (*(u16 *)(work + 4) & 4) {
            *(u16 *)(work + 0xE) += damage;
            if (*(s16 *)(work + 0xE) >= Actor_param_tbl[actor[2]][9] * 4) {
                *(u16 *)(work + 0xE) = 0;
                *(u16 *)(work + 4) |= 0x201;
            }
        }
    }
    return 1;
}

extern void (*Big_actor05_r6_act_tbl[])(u8 *);

/* Runs the action (byte 9), steps the animation unless byte 0xD holds it, then steps the two
   texture animations. */
void Big_actor05_r6_main(u8 *actor) {
    WideFaceAnim *face = (WideFaceAnim *)(actor + 0x500);

    Big_actor05_r6_act_tbl[actor[9]](actor);
    if (*(s8 *)(actor + 0xD) == 0) {
        Obj_anim_step((UpdateActor *)actor);
    }
    Big_actor05_r6_uv_step(actor, face);
}

void Obj_anim_set(void *, s32, s32);

/* Action 0: set-up. Heading by variant, size, model, first animation and texture script; holds the
   animation (byte 0xD). */
void Big_actor05_r6_act_init(u8 *actor) {
    u32 i;
    ChannelPair *channels = (ChannelPair *)(actor + 0x500);

    actor[0] |= 2;
    *(s16 *)(actor + 0x54) = 0;
    if (actor[3] == 0) {
        *(s16 *)(actor + 0x56) = 0xC00;
    } else {
        *(s16 *)(actor + 0x56) = 0x800;
    }
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0;
    for (i = 0; i < 0x18; i++) {
        *(s16 *)(actor + i * 8 + 0x186) = 0x4210;
    }
    *(u16 *)(actor + 0x22E) |= 0x8000;
    Obj_model_set(actor, 0);
    Obj_anim_set(actor, 0, 0);
    func_8010E594((s32)actor, channels, 0);
    actor[0x10B] = 0;
    actor[0x117] = 0;
    ((s8 *)actor)[0x143] = -1;
    ((s8 *)actor)[0x147] = -1;
    ((s8 *)actor)[0x14B] = -1;
    ((s8 *)actor)[0x14F] = -1;
    actor[0xA] = 0;
    actor[0xD]++;
}

#include "stage_placement.h"

/* Action 1: with animation 2, moves 3 a frame along X (variant 0) or Z. */
void Big_actor05_r6_act_walk(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 2, 0);
        actor[0xD] = 0;
        actor[0xA]++;
    }
    if (actor[3] == 0) {
        ((PlaceVec *)(actor + 0x14))->x += 3;
    } else {
        ((PlaceVec *)(actor + 0x14))->z += 3;
    }
    *(PlaceVec *)(actor + 0x2C) = *(PlaceVec *)(actor + 0x14);
    *(PlaceBlock *)(actor + 0x34) = *(PlaceBlock *)(actor + 0x1C);
    *(PlaceVec *)(actor + 0x5C) = *(PlaceVec *)(actor + 0x54);
}

extern s32 Scene_cue_time;

/* Action 2: animation 0x10; picks texture script 1 when the cue's frame count is 0x4B. */
void Big_actor05_r6_act2(u8 *actor) {
    ChannelPair *channels = (ChannelPair *)(actor + 0x500);

    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 0x10, 0);
        actor[0xA]++;
    }
    if (Scene_cue_time == 0x4B) {
        func_8010E594((s32)actor, channels, 1);
    }
}

extern s32 Scene_cue_time;

/* Action 3: animation 0x11; picks texture scripts 2, 3 and 4 at cue frames 0xBF, 0xC9 and 0xCD. */
void Big_actor05_r6_act3(void *actor) {
    ChannelPair *channels;

    channels = actor + 0x500;
    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        Obj_anim_set(actor, 0x11, 0);
        M2C_FIELD(actor, s8 *, 0x10B) = -1;
        M2C_FIELD(actor, s8 *, 0x117) = -1;
        M2C_FIELD(actor, s8 *, 0x143) = 0;
        M2C_FIELD(actor, s8 *, 0x147) = 0;
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
    switch (Scene_cue_time) {                           /* irregular */
    case 0xBF:
        func_8010E594((s32) actor, channels, 2);
        return;
    case 0xC9:
        func_8010E594((s32) actor, channels, 3);
        return;
    case 0xCD:
        func_8010E594((s32) actor, channels, 4);
        M2C_FIELD(actor, s8 *, 0x14B) = 0;
        M2C_FIELD(actor, s8 *, 0x14F) = 0;
        return;
    }
}

/* Action 4: animation 0x12 with texture script 5. */
void Big_actor05_r6_act4(u8 *actor) {
    ChannelPair *channels = (ChannelPair *)(actor + 0x500);

    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 0x12, 0);
        func_8010E594((s32)actor, channels, 5);
        actor[0xA]++;
    }
}

extern s32 Scene_work[];

/* Action 5: animation 0x14, turned by variant; switches among texture scripts 6, 7 and 8 at set
   frames of the cue. */
void Big_actor05_r6_act5(u8 *actor) {
    s32 *scene = Scene_work;
    ChannelPair *channels = (ChannelPair *)(actor + 0x500);

    if (actor[0xA] == 0) {
        if (actor[3] == 0) {
            *(s16 *)(actor + 0x56) = 0x100;
        } else {
            *(s16 *)(actor + 0x56) = 0x400;
        }
        Obj_anim_set(actor, 0x14, 0);
        actor[0x117] = 0;
        actor[0x10B] = 0;
        ((s8 *)actor)[0x14B] = -1;
        ((s8 *)actor)[0x147] = -1;
        ((s8 *)actor)[0x143] = -1;
        ((s8 *)actor)[0x14F] = -1;
        func_8010E594((s32)actor, channels, 8);
        actor[0xA]++;
    }
    switch (scene[4]) {
    case 0x1E:
    case 0xA0:
        func_8010E594((s32)actor, channels, 6);
        break;
    case 0x46:
    case 0x7C:
        func_8010E594((s32)actor, channels, 7);
        break;
    case 0x5A:
    case 0x8C:
        func_8010E594((s32)actor, channels, 8);
        break;
    }
}

extern s32 D_80115D54[];
extern s32 D_80115D78[];

/* Starts face script pair N: rewinds both tracks and points them at entry N of the two script
 * tables. The first argument is not used. */
void func_8010E594(s32 unused, ChannelPair *face, s32 script_no) {
    face->first.timer = 0;
    face->first.step = 0;
    face->second.timer = 0;
    face->second.step = 0;
    face->second.current = -1;
    face->first.current = -1;
    face->firstScript = D_80115D54[script_no];
    face->secondScript = D_80115D78[script_no];
}

s32 Uv_cell_offset(s32, s32, s32, s32);
void Model_part_uv_copy(void *, s32, s32);

/* Steps the two frame lists (0x3FFF holds, 0x7FFF loops) and copies the new UVs to the model part
   whose frame changed. */
void Big_actor05_r6_uv_step(u8 *actor, WideFaceAnim *face) {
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
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x110010,
                      Uv_cell_offset(face->track[0].frame, 0x2A, 0x33, 6));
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
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x130012,
                      Uv_cell_offset(face->track[1].frame, 0x2A, 0x33, 6));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

#include "stage_st14_pose.h"
extern void (*D_80115D9C[])(u8 *);
void Obj_pose_unpack(void *);
void Obj_model_build_yaw(void *);

/* Runs the action picked by byte 9 (no mode table), saves the last position and angles, and steps
   the animation; while byte 0xD is not 0 it only rebuilds the present pose. */
void Big_actor15_main(u8 *actor) {
    D_80115D9C[actor[9]](actor);
    *(St14Vec *)(actor + 0x2C) = *(St14Vec *)(actor + 0x14);
    *(St14Fix *)(actor + 0x34) = *(St14Fix *)(actor + 0x1C);
    *(St14Vec *)(actor + 0x5C) = *(St14Vec *)(actor + 0x54);
    if (*(s8 *)(actor + 0xD) == 0) {
        Obj_anim_step((void *)actor);
    } else {
        Obj_pose_unpack(actor);
        Obj_model_build_yaw(actor);
    }
}

/* Action 0: once, sets the model, scale, colour, heading 0x800 and animation 0, and sets bytes 0xD
   and 0xE so that the pose is held. */
void Big_actor15_act_init(u8 *actor) {
    typedef struct {
        u8 pad0[0xA];
        u8 state;
        u8 padB[2];
        u8 countD;
        u8 countE;
    } Part;
    Part *part = (Part *)actor;

    if (part->state == 0) {
        actor[0] |= 2;
        Obj_model_set(actor, (s32)(actor + 3));
        *(s32 *)(actor + 0x158) = 0x02000200;
        *(s32 *)(actor + 0x15C) = 0x200;
        *(s16 *)(actor + 0x15E) = 0x4210;
        *(s16 *)(actor + 0x56) = 0x800;
        Obj_anim_set(actor, 0, 0);
        part->countD++;
        part->countE++;
        part->state++;
    }
}

/* Action 1: rises 6 a frame while byte 0xE is 0. */
void Big_actor15_act_rise(void *actor) {
    if (M2C_FIELD(actor, s8 *, 0xE) == 0) {
        M2C_FIELD(actor, u16 *, 0x16) = (u16) (M2C_FIELD(actor, u16 *, 0x16) - 6);
    }
}

/* Action 2: plays animation 1 and holds the pose once animation frame 0x56 is reached. */
void Big_actor15_act_anim(void *actor) {
    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        Obj_anim_set(actor, 1, 0);
        M2C_FIELD(actor, u8 *, 0xD) = 0U;
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
    if (M2C_FIELD(actor, u8 *, 0xA4) == 0x56) {
        M2C_FIELD(actor, u8 *, 0xD) = (u8) (M2C_FIELD(actor, u8 *, 0xD) + 1);
    }
}

/* Action 3: sinks 3 a frame while byte 0xE is 0. */
void Big_actor15_act_sink(void *actor) {
    if (M2C_FIELD(actor, s8 *, 0xE) == 0) {
        M2C_FIELD(actor, u16 *, 0x16) = (u16) (M2C_FIELD(actor, u16 *, 0x16) + 3);
    }
}

/* Action 4: moves y and z a little each frame, by amounts that depend on the animation frame in
   byte 0xA4; both stop from frame 0x6F. */
void Big_actor15_act_drift(void *actor) {
    u16 y;
    u16 z;
    u8 frame;
    u8 frame2;

    frame = M2C_FIELD(actor, u8 *, 0xA4);
    if (frame < 0x5EU) {
        y = M2C_FIELD(actor, u16 *, 0x16) + 5;
        goto block_4;
    }
    if (frame < 0x6FU) {
        y = M2C_FIELD(actor, u16 *, 0x16) - 1;
block_4:
        M2C_FIELD(actor, u16 *, 0x16) = y;
    }
    frame2 = M2C_FIELD(actor, u8 *, 0xA4);
    if (frame2 < 0x67U) {
        z = M2C_FIELD(actor, u16 *, 0x18) + 0xB;
        goto block_9;
    }
    if (frame2 < 0x6FU) {
        z = M2C_FIELD(actor, u16 *, 0x18) - 0x10;
block_9:
        M2C_FIELD(actor, u16 *, 0x18) = z;
    }
}

/* Entry: runs the mode routine. */
void Big_actor17_main(u8 *obj) {
    Big_actor17_mode_tbl[obj[0x8]](obj);
}

extern u8 **Big_actor_param_tbl;
extern u8 D_80115DBC[];
void Hud_alert_mark_hold(void);

/* Sets up the scale, body box, floor height, life (16 times the kind's table value), the home point at
   work + 4 that it jumps back to and the walk timer, and goes to mode 1. Also turns on the blinking
   mark on the life gauge (Hud_alert_mark_hold), which the death turns off. */
void Big_actor17_init(u8 *actor) {
    u8 *part;
    u32 i;
    s32 ground;
    s16 health;
    u8 hp;

    *(s16 *)(actor + 0x158) = 0x200;
    *(s16 *)(actor + 0x15A) = 0x200;
    *(s16 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x56) = 0x800;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x48) = 0;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x44) = 0;
    *(s16 *)(actor + 0x50) = 0;
    *(s16 *)(actor + 0x4E) = 0;
    *(s16 *)(actor + 0x4C) = 0;
    actor[0] |= 2;
    ground = Obj_ground_height_get(actor);
    *(s32 *)(actor + 0x20) = ground;
    *(s16 *)(actor + 0x16) = ground >> 16;
    Obj_model_set(actor, 0);
    part = actor + 0x4E0;
    Hud_alert_mark_hold();
    *(u8 **)(actor + 0x78) = D_80115DBC;
    hp = Big_actor_param_tbl[actor[2]][8];
    *(s16 *)(actor + 0xB2) = 0;
    actor[0x74] = 0;
    *(s32 *)(actor + 0x4E0) = 0;
    *(s16 *)(actor + 0x570) = 0;
    *(s16 *)(actor + 0x572) = 0;
    health = hp * 16;
    *(s16 *)(actor + 0xB0) = health;
    *(s16 *)(actor + 0x6E) = health;
    for (i = 0; i < 6; i++) {
        *(s32 *)(part + i * 8 + 0x3C) = 0;
        *(s32 *)(part + i * 8 + 0x40) = 0;
        *(s32 *)(part + i * 4 + 0x6C) = 0;
    }
    *(s16 *)(part + 0x88) = 0x72;
    *(s16 *)(part + 4) = -0x100;
    *(s16 *)(part + 8) = -0x1700;
    *(s16 *)(part + 0x8A) = 0;
    *(s16 *)(part + 6) = -1;
    Obj_anim_set(actor, 0, 0);
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
}

void Big_actor17_damage_take(u8 *actor);
void Big_actor17_hit_add(u8 *actor);
void Big_actor17_map_step(UpdateActor *actor);
extern void (*Big_actor17_act_tbl[])();
extern u32 D_80115DE4[];

typedef struct {
    u8 pad0[4];
    s16 target[4];
    u8 padC[0x84 - 0xC];
    s32 distance;
    u8 pad88[4];
    u16 level;
} Work_8010EB70;

/* Each frame: saves the pose, takes damage, sets a distance band (how many table values the value at
   0x80 has passed) and the distance from home, runs the action, then animates, tests the map and adds the
   hit spheres. */
void Big_actor17_play(UpdateActor *actor) {
    Work_8010EB70 *work = (Work_8010EB70 *)((u8 *)actor + 0x4E0);
    u32 i;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    actor->x15E = 0x4210;
    actor->pad75[0] = actor->x74;
    Big_actor17_damage_take((u8 *)actor);
    work->level = 0;
    for (i = 0; i < 6; i++) {
        if (*(u32 *)((u8 *)actor + 0x80) >= D_80115DE4[i]) {
            work->level++;
        }
    }
    work->distance = Vec_distance(&actor->pos, work->target);
    Big_actor17_act_tbl[actor->step](actor);
    if (actor->routine != 2) {
        if (actor->action != actor->prevAction) {
            Obj_anim_set(actor, actor->action, 0);
        } else {
            Obj_anim_step(actor);
        }
        Big_actor17_map_step(actor);
        Big_actor17_hit_add((u8 *)actor);
        if (actor->flags & 2) {
            Shadow_queue_obj(actor, 0x138, 0x200, 0);
        }
    }
}

/* Damage. Only a hit on sphere 0 alone costs life; when spheres 1 to 5 are hit too, or the flag at work
   + 0x90 is set, there is only a sound. At three quarters of life a message shows once. Enough damage
   in a short time asks for the flinch; life 0 asks for the death. */
void Big_actor17_damage_take(u8 *actor) {
    u8 *part = actor + 0x4E0;
    s32 i;
    s32 hit;

    typedef struct {
        u16 pad0;
        u16 frame;
    } Scratch;

    u16 frame = ((Scratch *)0x1F800000)->frame;

    *(s16 *)(actor + 0x56E) = 0;
    if (!(frame & 3) && *(s16 *)(actor + 0xB2) != 0) {
        *(s16 *)(actor + 0xB2) -= 1;
    }
    hit = 0;
    for (i = 1; i < 6; i++) {
        hit |= *(s32 *)(part + i * 8 + 0x3C) & 0xFFFFFF;
    }
    if (hit == 0) {
        hit = *(s32 *)(part + 0x3C) & 0xFFFFFF;
        if (hit == 0) {
            return;
        }
        if (*(s16 *)(part + 0x90) == 0) {
            goto apply;
        }
    }
    Sound_call2(0xA3, actor + 0x14);
    return;
apply:
    *(u16 *)(actor + 0x6E) -= hit;
    *(u16 *)(actor + 0xB2) += hit;
    Sound_call2(0xA0, actor + 0x14);
    *(s16 *)(actor + 0x15E) = 0x7FFF;
    if (*(s16 *)(actor + 0x6E) <= 0) {
        *(u16 *)(actor + 0x6E) = 0;
        *(s16 *)(part + 0x8E) = -1;
        return;
    }
    if (*(s16 *)(part + 0x92) == 0 && *(s16 *)(actor + 0xB0) / 4 * 3 >= *(s16 *)(actor + 0x6E)) {
        MojiTaskExec2(0, 0xF);
        *(s16 *)(part + 0x92) = 1;
    }
    if (*(s16 *)(actor + 0xB2) >= Big_actor_param_tbl[actor[2]][9] * 16) {
        *(s16 *)(part + 0x8E) = 1;
    }
}

extern s16 D_80115E0E;
extern s8 D_80115DFC[];
extern s16 D_80115E04[];

/* Adds the six hit spheres at joints listed in a table, each with its own radius, hit word and
   attack. Sphere 5 is larger while its attack is set. */
void Big_actor17_hit_add(u8 *actor) {
    typedef struct { u8 b[8]; } Vec8;
    u8 *part = actor + 0x4E0;
    u32 i;

    if (*(s32 *)(actor + 0x560) == 0) {
        D_80115E0E = 0x48;
    } else {
        D_80115E0E = 0xC0;
    }
    for (i = 0; i < 6; i++) {
        *(s32 *)(part + i * 8 + 0x3C) = 0;
        *(Vec8 *)(part + i * 8 + 0xC) = *(Vec8 *)(actor + D_80115DFC[i] * 8 + 0x180);
        if (i == 0) {
            Hit_sphere_add(part + 0xC, D_80115E04[0], 0, 0x8000, actor[1], (s32 *)(part + 0x3C),
                          *(s32 *)(part + 0x6C) | 0x04080000, 0, 0);
        } else {
            Hit_sphere_add(part + (i * 8 + 0xC), D_80115E04[i], 0, 0x8000, actor[1], (s32 *)(part + (i * 8 + 0x3C)),
                          *(s32 *)(part + i * 4 + 0x6C) | 0x04080000, 0, 0x80);
        }
    }
}

/* Collides with the map and notes a wall (bit 1 of the word at work + 0). On the ground a change of
   floor height takes the move back and sets bit 4, unless the actor was in the air last frame. */
void Big_actor17_map_step(UpdateActor *actor) {
    u8 *work = (u8 *)actor + 0x4E0;
    s32 y;

    M2C_FIELD(actor, s32 *, 0x4e0) = 0;
    if (Obj_map_collide(actor) & 0xF00) {
        M2C_FIELD(actor, s32 *, 0x4e0) |= 1;
    }
    if ((s8)actor->x74 == 0) {
        y = Obj_ground_height_get((u8 *)actor);
        if (y != actor->prevPos.y) {
            if ((s8)actor->pad75[0] == 0) {
                actor->pos = actor->prevPos;
                actor->fixed = actor->prevFixed;
                M2C_FIELD(actor, s32 *, 0x4e0) |= 4;
            }
        } else {
            actor->pos.y = y;
            actor->prevFixed.y = y << 16;
        }
        M2C_FIELD(work, s32 *, 0x0) |= 2;
    }
}

M2C_UNK Big_actor17_walk_set();

/* Action 0: only starts the walk. */
void Big_actor17_act_start(void) {
    Big_actor17_walk_set();
}

void Swing_Camera2(s32, s32, s32, void *);
s32 Big_actor17_hurt_try(u8 *);

/* Action 1, walk toward the player with heavy steps that jolt the camera. Jumps home when 0x600 or
   more from it, strikes when the player is close and the cooldown has run out, and charges when the walk
   timer ends. */
void Big_actor17_act_walk(u8 *actor) {
    u8 *part = actor + 0x4E0;
    u8 *player = (u8 *)&Player_work;
    s32 footfall;

    if (Big_actor17_hurt_try(actor) != 0) {
        return;
    }
    *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) +
        Vec_turn_step((s32)(actor + 0x14), (s32)(player + 0x14), *(s16 *)(actor + 0x56), 0x10)) & 0xFFF;
    if (*(u32 *)(actor + 0x564) >= 0x600) {
        Big_actor17_jump_home_set(actor);
        return;
    }
    if (*(u16 *)(actor + 0x56A) == 0) {
        if (*(u32 *)(actor + 0x80) <= 90000) {
            Big_actor17_attack_set(actor);
            return;
        }
    } else {
        *(u16 *)(actor + 0x56A) -= 1;
    }
    if (*(u16 *)(part + 0x88) != 0) {
        *(u16 *)(part + 0x88) -= 1;
    } else if (*(s16 *)(actor + 0x6E) != 0) {
        Big_actor17_charge_set(actor);
        return;
    } else {
        *(u16 *)(part + 0x88) = 0x72;
    }
    footfall = actor[0xA4] == 0xC;
    if (actor[0xA4] == 0x2A) {
        footfall = 1;
    }
    if (footfall) {
        Swing_Camera2(0x1E, 0x64, 0xFA0, actor + 0x14);
        Sound_call2(0x198, actor + 0x14);
    }
    Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
}

/* Action 2, charge: at set animation frames it gets speed (faster in a farther distance band) and
   an attack on spheres 0 and 1, and rushes while steering at the player. Stops at frame 0x28 or when a hit
   word has 0x02000000; walks again when the animation ends. */
void Big_actor17_act_charge(u8 *actor) {
    u8 *part = actor + 0x4E0;
    u8 *player = (u8 *)&Player_work;
    s32 i;
    s32 blocked;
    s32 turn;
    typedef struct {
        s16 speed;
    } Motion;

    if (*(s8 *)(actor + 0xA7) != 0) {
        Big_actor17_walk_set(actor);
        return;
    }
    if (actor[0xA4] == 0x12) {
        *(u16 *)(actor + 0x44) = 0x400;
    }
    if (actor[0xA4] == 0x15) {
        Sound_call2(0x19C, actor + 0x14);
        ((Motion *)(actor + 0x44))->speed = (*(u16 *)(actor + 0x56C) + 1) * 320;
        *(s32 *)(actor + 0x54C) = Big_actor_param_tbl[actor[2]][0xA] | 0x01000000;
        *(s32 *)(actor + 0x550) = Big_actor_param_tbl[actor[2]][0xA] | 0x01000000;
    }
    if (actor[0xA4] == 0x20) {
        Sound_call2(0x19D, actor + 0x14);
        Swing_Camera2(0x1E, 0x64, 0x1388, actor + 0x14);
    }
    blocked = 0;
    for (i = 0; i < 6; i++) {
        blocked |= *(s32 *)(part + i * 8 + 0x3C) & 0x02000000;
    }
    if (actor[0xA4] == 0x28 || blocked != 0) {
        *(u16 *)(actor + 0x44) = 0;
        *(s32 *)(part + 0x6C) = 0;
        *(s32 *)(part + 0x70) = 0;
    }
    if (*(s16 *)(actor + 0x44) != 0) {
        turn = Vec_turn_step((s32)(actor + 0x14), (s32)(player + 0x14), *(s16 *)(actor + 0x56), 0x30);
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn) & 0xFFF;
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
    }
}

/* Action 3, attack from the spot: turns 8 a frame, from animation frame 0xD gives sphere 5 its
   attack, and walks again when the animation ends. */
void Big_actor17_act_attack(u8 *actor) {
    if (Big_actor17_hurt_try(actor) == 0) {
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + 8) & 0xFFF;
        if (actor[0xA4] == 0xD) {
            Sound_call2(0x199, actor + 0x14);
            *(s32 *)(actor + 0x560) = Big_actor_param_tbl[actor[2]][0xB] | 0x01000000;
        }
        if (*(s8 *)(actor + 0xA7) != 0) {
            *(s32 *)(actor + 0x560) = 0;
            Big_actor17_walk_set(actor);
        }
    }
}

M2C_UNK Big_actor17_walk_set();

/* Action 4, hurt: walks again when the animation ends. */
void Big_actor17_act_hurt(void *actor) {
    if (M2C_FIELD(actor, s8 *, 0xA7) != 0) {
        Big_actor17_walk_set();
    }
}

void Hud_alert_mark_off(void);
void Hud_bar_free(void *);

/* Action 5, die: when the animation ends, makes a blast, drops the pickups, turns off the mark on the
   life gauge, frees the life bar that belongs to the actor and goes to mode 2. */
void Big_actor17_act_die(u8 *actor) {
    typedef struct { u8 b[8]; } Vec8;
    u8 *effect;

    if (*(s8 *)(actor + 0xA7) != 0) {
        effect = (u8 *)Effect_alloc();
        if (effect != 0) {
            effect[0] = 5;
            effect[2] = 0x80;
            effect[3] = 0;
            *(Vec8 *)(effect + 0x38) = *(Vec8 *)(actor + 0x14);
            effect[0xD] = 2;
        }
        Obj_drops_spawn(actor, actor + 0x14);
        Hud_alert_mark_off();
        Hud_bar_free(actor);
        actor[8] = 2;
        actor[9] = 0;
        actor[0xA] = 0;
        actor[0] &= 0xFD;
    }
}

/* Action 6: jumps back to the home point. Runs the step routine picked by byte 0xA. */
void Big_actor17_act_jump_home(u8 *work) {
    D_80115E10[work[0xa]](work);
}

/* Jump home, step 0: turns toward home and, when the animation ends, takes off with a sound. */
void Big_actor17_act_jump_home_takeoff(u8 *actor) {
    typedef struct {
        u8 pad0[0xA];
        u8 step;
        u8 padB[0x44 - 0xB];
        s16 speed;
        s16 rise;
        u8 pad48[0x4E - 0x48];
        s16 gravity;
        u8 pad50[0x74 - 0x50];
        s8 airborne;
        u8 pad75[0xA7 - 0x75];
        s8 animDone;
        u8 padA8[0xAC - 0xA8];
        s8 motion;
    } Jumper;
    Jumper *jumper = (Jumper *)actor;

    Big_actor17_turn_home(actor);
    if (jumper->animDone != 0) {
        jumper->motion = 7;
        jumper->speed = 0x300;
        jumper->rise = -0x480;
        jumper->gravity = 0x48;
        jumper->airborne = 1;
        Sound_call2(0x19A, actor + 0x14);
        jumper->step++;
    }
}

M2C_UNK Big_actor17_turn_home();

/* Jump home, step 1: flies under gravity, turning toward home, until the animation ends. */
void Big_actor17_act_jump_home_rise(void *actor) {
    Big_actor17_turn_home();
    Obj_move_by_heading(actor, (s32) M2C_FIELD(actor, s16 *, 0x44), (s32) M2C_FIELD(actor, s16 *, 0x46), (s32) M2C_FIELD(actor, s16 *, 0x48));
    M2C_FIELD(actor, s16 *, 0x46) = (s16) ((u16) M2C_FIELD(actor, s16 *, 0x46) + M2C_FIELD(actor, u16 *, 0x4E));
    if (M2C_FIELD(actor, s8 *, 0xA7) != 0) {
        M2C_FIELD(actor, s8 *, 0xAC) = 8;
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
}

/* Jump home, step 2: flies on until it is on the ground, then lands with a sound and a blast effect,
   keeps the effect's address and sets three camera jolts. */
void Big_actor17_act_jump_home_land(u8 *actor) {
    typedef struct { u8 b[8]; } Vec8;
    u8 *effect;

    Big_actor17_turn_home(actor);
    if (*(s8 *)(actor + 0x74) == 0) {
        *(s8 *)(actor + 0xAC) = 9;
        *(u8 **)(actor + 0x574) = 0;
        *(s16 *)(actor + 0x568) = 0;
        *(s16 *)(actor + 0x56A) = 3;
        Sound_call2(0x19B, actor + 0x14);
        effect = (u8 *)Effect_alloc();
        if (effect != 0) {
            effect[0] = 5;
            effect[2] = 0x80;
            effect[3] = 6;
            *(Vec8 *)(effect + 0x38) = *(Vec8 *)(actor + 0x14);
            effect[0xC] = 0;
            effect[0xD] = 0;
            effect[0xE] = 0;
            effect[0xF] = 1;
            *(u8 **)(actor + 0x574) = effect;
        }
        actor[0xA]++;
    } else {
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
        *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
    }
}

extern s16 D_80115E20[];
extern u16 D_80115E28[];

/* Jump home, step 3: makes the camera jolts at timed gaps; walks again once the landing effect is
   gone and the animation has ended. */
void Big_actor17_act_jump_home_shake(u8 *actor) {
    u8 *part = actor + 0x4E0;
    typedef struct {
        u16 shakes;
    } Jolts;
    Jolts *count = (Jolts *)(actor + 0x56A);

    if (*(u16 *)(actor + 0x568) == 0) {
        if (count->shakes != 0) {
            count->shakes--;
            Swing_Camera2(0x1E, 0x64, D_80115E20[count->shakes], actor + 0x14);
        }
        *(u16 *)(actor + 0x568) = D_80115E28[count->shakes];
    } else {
        *(u16 *)(actor + 0x568) -= 1;
    }
    if (**(s8 **)(part + 0x94) == 0 && *(s8 *)(actor + 0xA7) != 0) {
        Big_actor17_walk_set(actor);
    }
}

/* Starts the walk: action 1, animation 1, speed 0x68, walk timer 0x72, and hits on sphere 0 count
   again. */
M2C_UNK Big_actor17_walk_set(u8 *actor) {
    *(s8 *)(actor + 0xAC) = 1;
    *(s16 *)(actor + 0x44) = 0x68;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x4E) = 0;
    *(s16 *)(actor + 0x568) = 0x72;
    *(s16 *)(actor + 0x570) = 0;
    actor[9] = 1;
    actor[0xA] = 0;
}

/* Starts the charge: action 2, animation 2, speeds cleared. */
void Big_actor17_charge_set(void *actor) {
    M2C_FIELD(actor, s8 *, 0xAC) = 2;
    M2C_FIELD(actor, s16 *, 0x48) = 0;
    M2C_FIELD(actor, s16 *, 0x46) = 0;
    M2C_FIELD(actor, s16 *, 0x44) = 0;
    M2C_FIELD(actor, s16 *, 0x50) = 0;
    M2C_FIELD(actor, s16 *, 0x4E) = 0;
    M2C_FIELD(actor, s16 *, 0x4C) = 0;
    M2C_FIELD(actor, s8 *, 9) = 2;
    M2C_FIELD(actor, s8 *, 0xA) = 0;
}

/* Starts the attack from the spot: action 3, animation 3, and a cooldown of 0x39 frames. */
void Big_actor17_attack_set(void *actor) {
    M2C_FIELD(actor, s8 *, 0xAC) = 3;
    M2C_FIELD(actor, s16 *, 0x56A) = 0x39;
    M2C_FIELD(actor, s8 *, 9) = 3;
    M2C_FIELD(actor, s8 *, 0xA) = 0;
}

/* Starts the jump home: action 6, animation 6, speeds cleared; hits on sphere 0 do not count. */
void Big_actor17_jump_home_set(void *actor) {
    M2C_FIELD(actor, s8 *, 0xAC) = 6;
    M2C_FIELD(actor, s16 *, 0x570) = 1;
    M2C_FIELD(actor, s16 *, 0x48) = 0;
    M2C_FIELD(actor, s16 *, 0x46) = 0;
    M2C_FIELD(actor, s16 *, 0x44) = 0;
    M2C_FIELD(actor, s16 *, 0x50) = 0;
    M2C_FIELD(actor, s16 *, 0x4E) = 0;
    M2C_FIELD(actor, s16 *, 0x4C) = 0;
    M2C_FIELD(actor, s8 *, 9) = 6;
    M2C_FIELD(actor, s8 *, 0xA) = 0;
}

/* If the damage routine asked for it, clears the attacks, stops hits counting and starts the flinch
   (action 4), or the death (action 5) when the request is negative. Returns 1 if it did. */
s32 Big_actor17_hurt_try(u8 *actor) {
    u8 *part = actor + 0x4E0;
    u32 i;

    if (*(s16 *)(actor + 0x56E) == 0) {
        return 0;
    }
    *(s16 *)(actor + 0xB2) = 0;
    for (i = 0; i < 6; i++) {
        *(s32 *)(part + i * 4 + 0x6C) = 0;
    }
    *(s16 *)(part + 0x90) = 1;
    if (*(s16 *)(part + 0x8E) > 0) {
        actor[0xAC] = 5;
        actor[9] = 4;
    } else {
        actor[0xAC] = 4;
        actor[9] = 5;
    }
    actor[0xA] = 0;
    return 1;
}

s32 Vec_turn_step(s32, s32, s16, M2C_UNK);

/* Turns the heading toward the home point, up to 0x80 a frame; returns the step taken. */
s32 Big_actor17_turn_home(void *actor) {
    s32 turn;

    turn = Vec_turn_step(actor + 0x14, actor + 0x4E4, M2C_FIELD(actor, s16 *, 0x56), 0x80);
    M2C_FIELD(actor, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(actor, s16 *, 0x56) + turn) & 0xFFF);
    return turn;
}

M2C_UNK Sce_flag_on(M2C_UNK);
M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Sound_fade_request(M2C_UNK);
M2C_UNK Big_actor_free(void *);
extern u8 Sound_fade_bits;

/* Mode 2, after death: starts a sound fade, waits for it to end, then sets story flag 0x50, plays
   a sound and frees the actor. */
void Big_actor17_free(void *actor) {
    if (M2C_FIELD(actor, u8 *, 9) == 0) {
        if (Sound_fade_bits == 0) {
            Sound_fade_request(0x10);
            M2C_FIELD(actor, u8 *, 9) = (u8) (M2C_FIELD(actor, u8 *, 9) + 1);
        }
    } else if (Sound_fade_bits == 0) {
        Sce_flag_on(0x50);
        Sound_call(0x27, 0, 0);
        Big_actor_free(actor);
    }
}

void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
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
void Vec_map_reflect(void *, s32);
void Effect19_fill(ThrownObject *, void *);

/* Checks a thrown shot against the map and handles what it touched. On the floor
   it bounces at five eighths of its vertical speed and half its ground speed; a
   slow one stops, and only then is 1 returned. Each touch makes a sound and a
   small effect, and the speed is turned back from the sides that were hit. In
   stage 0x0B, touching the floor at height -1 removes it with effect kind 0x19. */
s16 Shot06_map_step(ThrownObject *object) {
    s16 landed = 0;
    s32 touched = Obj_map_collide((void *)object);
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
            if (*(s8 *)&Game_stage_no == 0xB && object->pos.y == -1) {
                Pl_shot_free(object);
                Sound_call2(0x102, &object->pos);
                effect = (LandingEffect *)Effect_alloc();
                if (effect != 0) {
                    effect->sprite = *(SpriteWords *)&object->texture;
                }
                Effect19_fill(object, effect);
            } else {
                Sound_call2(0xB3, &object->pos);
                effect = (LandingEffect *)Effect_alloc();
                if (effect != 0) {
                    effect->active = 1;
                    effect->kind = 0x83;
                    effect->x3 = 0;
                    effect->sprite = *(SpriteWords *)&object->texture;
                }
            }
        } else {
            if (*(s8 *)&Game_stage_no != 0xB || object->pos.y != -1) {
                Sound_call2(0xB3, &object->pos);
            }
            effect = (LandingEffect *)Effect_alloc();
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

#undef W4A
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

/* Entry: runs the mode routine. */
void Shot09_main(u8 *obj) {
    Shot09_mode_tbl[obj[0x8]](obj);
}

s32 Obj_distance(void *, void *);
typedef struct { u8 b[8]; } Bytes8_80110970;
typedef struct { s32 w[4]; } Words4_80110970;

/* Mode 0: sets up the picture, then by variant: 0 and 3 fly along the given heading and rise or fall toward
 * the player's height (mode 1; 3 is larger and another colour), 1 goes to mode 2 and 2 to mode 3, both
 * level along the heading. Frees itself at once if it starts inside the map's solid parts. */
void Shot09_init(u8 *obj) {
    u8 *player = (u8 *)&Player_work;

    *(s32 *)(obj + 0x88) = 0x3D08000E;
    *(s32 *)(obj + 0x8C) = 0x2C808080;
    *(s32 *)(obj + 0x10) = 0;
    *(s32 *)(obj + 0x78) = 0;
    obj[0] |= 0x22;
    *(s16 *)(obj + 0x90) = *(s16 *)(obj + 0x14) = *(s32 *)(obj + 0x1C) >> 16;
    *(s16 *)(obj + 0x92) = *(s16 *)(obj + 0x16) = *(s32 *)(obj + 0x20) >> 16;
    *(s16 *)(obj + 0x94) = *(s16 *)(obj + 0x18) = *(s32 *)(obj + 0x24) >> 16;
    *(Words4_80110970 *)(obj + 0x34) = *(Words4_80110970 *)(obj + 0x1C);
    *(Bytes8_80110970 *)(obj + 0x2C) = *(Bytes8_80110970 *)(obj + 0x14);
    obj[0x96] = 0xE0;
    obj[0x97] = 0x20;
    *(s16 *)(obj + 0x98) = 0x20;
    obj[0xD] = 0x14;
    *(s16 *)(obj + 0x9A) = 0;
    switch (obj[3]) {
    case 3:
        *(s16 *)(obj + 0x98) = 0x30;
        *(s32 *)(obj + 0x8C) = 0x2C8080FF;
        obj[0xD] = 0x28;
    case 0:
        obj[8] = 1;
        obj[9] = 0;
        obj[0xA] = 0;
        obj[0xB] = 0x78;
        obj[0xE] = 0;
        *(s16 *)(obj + 0x44) = (u32)(-rsin(*(s16 *)(obj + 0x64)) * 9) >> 10;
        *(s16 *)(obj + 0x46) = (*(s16 *)(player + 0x3EA) - *(s16 *)(obj + 0x16)) / ((Obj_distance(obj, player) + 0x24) / 36);
        *(s16 *)(obj + 0x48) = (u32)(-rcos(*(s16 *)(obj + 0x64)) * 9) >> 10;
        *(s16 *)(obj + 0x4C) = 0;
        *(s16 *)(obj + 0x4E) = 0;
        *(s16 *)(obj + 0x50) = 0;
        break;
    case 1:
        obj[8] = 2;
        obj[0xB] = 0x3C;
        obj[9] = 0;
        obj[0xA] = 0;
        obj[0xE] = 0;
        *(s16 *)(obj + 0x44) = 0x200;
        *(s16 *)(obj + 0x46) = 0;
        *(s16 *)(obj + 0x48) = 0;
        *(s16 *)(obj + 0x4C) = 0;
        *(s16 *)(obj + 0x4E) = 0;
        *(s16 *)(obj + 0x50) = 0;
        *(s16 *)(obj + 0x54) = 0;
        *(s16 *)(obj + 0x58) = 0;
        *(s16 *)(obj + 0x56) = *(u16 *)(obj + 0x64);
        break;
    case 2:
        obj[8] = 3;
        obj[0xB] = 0x3C;
        obj[9] = 0;
        obj[0xA] = 0;
        obj[0xE] = 0;
        *(s16 *)(obj + 0x46) = 0;
        *(s16 *)(obj + 0x48) = 0;
        *(s16 *)(obj + 0x4C) = 0;
        *(s16 *)(obj + 0x4E) = 0;
        *(s16 *)(obj + 0x50) = 0;
        *(s16 *)(obj + 0x54) = 0;
        *(s16 *)(obj + 0x58) = 0;
        *(s16 *)(obj + 0x44) = *(s8 *)(obj + 0xC) << 4;
        *(s16 *)(obj + 0x56) = *(u16 *)(obj + 0x64);
        break;
    }
    if (Obj_map_hit_check(obj)) {
        Shot_free(obj);
    }
    *(s32 *)(obj + 0x9C) = 0;
    Sound_call2(0x1AF, obj + 0x14);
}

extern u8 D_80115E88[];
void Shot_free(void *);
s32 Obj_map_hit_check(void *);

typedef struct { s16 x, y, z; } Point_80113D08;
typedef struct { s16 x, y, z, pad; } Vec16_80113D08;
typedef struct { s32 x, y, z, pad; } Vec32_80113D08;

typedef struct {
    u8 state, x1, kind, sub;
    u8 pad4[8];
    u8 xC;
    u8 padD[0xF];
    s16 x, y, z;
} Trail_80113D08;

typedef struct {
    u8 flags, slot;
    u8 pad2[6];
    u8 state, x9, stage, life;
    u8 padC;
    s8 team, trailWait;
    u8 padF[5];
    Vec16_80113D08 pos;
    Vec32_80113D08 fixed;
    Vec16_80113D08 prevPos;
    Vec32_80113D08 prevFixed;
    s16 speedX, speedY, speedZ;
    u8 pad4A[2];
    s16 pushX;
    u8 pad4E[2];
    s16 pushZ;
    u8 pad52[0x90 - 0x52];
    Point_80113D08 last;
    u8 frameU, frameV;
    u16 size;
    u16 spin;
    s32 hit;
} Shot_80113D08;

/* Mode 1: a shot flying at a fixed velocity, with a second x and z term added.
   Each frame it steps its four-frame picture and moves, and every second frame
   leaves a trail effect where it was a frame before. It is freed when its life
   runs out. On entering the map or touching the player it goes to mode 4;
   otherwise it adds its attack as a hit sphere. */
void Shot09_play(Shot_80113D08 *shot) {
    Trail_80113D08 *trail;
    s32 stage, next;

    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    if (--shot->life == 0) {
        ((void (*)(void *))Shot_free)(shot);
    } else {
        stage = shot->stage;
        if (stage == 6) {
            next = 0;
        } else {
            next = stage + 2;
        }
        shot->stage = next;
        shot->frameU = ((u8 *)&D_80115E88)[shot->stage];
        shot->frameV = ((u8 *)&D_80115E88)[shot->stage + 1];
        shot->spin = (shot->spin + 8) & 0x3F;
        shot->fixed.x += (shot->speedX + shot->pushX) << 16;
        shot->fixed.y += shot->speedY << 16;
        shot->fixed.z += (shot->speedZ + shot->pushZ) << 16;
        ((void (*)(void *, void *))Vec_fixed_to_short)(&shot->fixed, &shot->pos);
        if (shot->trailWait == 0 || --shot->trailWait == 0) {
            trail = ((Trail_80113D08 *(*)(void))Effect_alloc)();
            if (trail != 0) {
                trail->state = 1;
                trail->kind = 0xF;
                trail->sub = 4;
                trail->xC = 0;
                trail->x = shot->last.x;
                trail->y = shot->last.y;
                trail->z = shot->last.z;
                shot->trailWait = 2;
            }
        }
        shot->last.x = shot->pos.x;
        shot->last.y = shot->pos.y;
        shot->last.z = shot->pos.z;
    }
    if (((s32 (*)(void *))Obj_map_hit_check)(shot) != 0 || (shot->hit & 0x2000000)) {
        shot->state = 4;
        shot->frameU = 0;
        shot->frameV = 0x40;
    } else if (shot->flags & 1) {
        ((void (*)(void *, s32, s32, s32, s32, s32 *, s32, s32, s32))Hit_sphere_add)(
            &shot->pos, shot->size + 0x10, 0, 0xA000, shot->slot, &shot->hit, shot->team | 0x08000000, 0, 0x80);
    }
    shot->hit = 0;
}

extern u8 D_80115E88[];
void Shot_free(void *);
void Obj_move_by_heading(void *, s32, s32, s32);
TrailEffect *Effect_alloc(void);
s32 Obj_map_hit_check(void *);
void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

/* A flying shot whose three speeds are taken relative to its heading. Each frame
   it steps its four-frame picture and moves, and every second frame leaves a
   trail effect where it was a frame before. It is freed when its life runs out.
   On entering the map or touching the player it goes to mode 4; otherwise it adds
   its attack as a hit sphere. */
void Shot09_mode2(Projectile *shot) {
    TrailEffect *trail;
    s32 frame;
    u8 next;

    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    if (--shot->lifetime == 0) {
        Shot_free(shot);
    } else {
        frame = shot->frame;
        next = frame == 6 ? 0 : frame + 2;
        shot->frame = next;
        shot->u = D_80115E88[shot->frame];
        shot->v = D_80115E88[shot->frame + 1];
        shot->spin = (shot->spin + 8) & 0x3F;
        Obj_move_by_heading(shot, shot->speedX, shot->speedY, shot->speedZ);
        if (shot->trailTimer == 0 || --shot->trailTimer == 0) {
            trail = Effect_alloc();
            if (trail) {
                trail->flags = 1;
                trail->type = 15;
                trail->kind = 4;
                trail->variant = 0;
                trail->x = shot->trailX;
                trail->y = shot->trailY;
                trail->z = shot->trailZ;
                shot->trailTimer = 2;
            }
        }
        shot->trailX = shot->pos.x;
        shot->trailY = shot->pos.y;
        shot->trailZ = shot->pos.z;
    }
    if (Obj_map_hit_check(shot) || (shot->hit & 0x2000000)) {
        shot->routine = 4;
        shot->u = 0;
        shot->v = 0x40;
    } else if (shot->flags & 1) {
        Hit_sphere_add(&shot->pos, shot->radius + 0x10, 0, 0xA000, shot->x1, &shot->hit,
                      shot->power | 0x8000000, 0, 0x80);
    }
    shot->hit = 0;
}

extern u8 D_80115E88[];

/* A flying shot whose three speeds are taken relative to its heading. Each frame
   it steps its four-frame picture and moves, and every second frame leaves a
   trail effect where it was a frame before. It is freed when its life runs out.
   On entering the map or touching the player it goes to mode 4; otherwise it adds
   its attack as a hit sphere. */
void Shot09_mode3(Projectile *shot) {
    TrailEffect *trail;
    s32 frame;
    u8 next;

    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    if (--shot->lifetime == 0) {
        Shot_free(shot);
    } else {
        frame = shot->frame;
        next = frame == 6 ? 0 : frame + 2;
        shot->frame = next;
        shot->u = D_80115E88[shot->frame];
        shot->v = D_80115E88[shot->frame + 1];
        shot->spin = (shot->spin + 8) & 0x3F;
        Obj_move_by_heading(shot, shot->speedX, shot->speedY, shot->speedZ);
        if (shot->trailTimer == 0 || --shot->trailTimer == 0) {
            trail = Effect_alloc();
            if (trail) {
                trail->flags = 1;
                trail->type = 15;
                trail->kind = 4;
                trail->variant = 0;
                trail->x = shot->trailX;
                trail->y = shot->trailY;
                trail->z = shot->trailZ;
                shot->trailTimer = 2;
            }
        }
        shot->trailX = shot->pos.x;
        shot->trailY = shot->pos.y;
        shot->trailZ = shot->pos.z;
    }
    if (Obj_map_hit_check(shot) || (shot->hit & 0x2000000)) {
        shot->routine = 4;
        shot->u = 0;
        shot->v = 0x40;
    } else if (shot->flags & 1) {
        Hit_sphere_add(&shot->pos, shot->radius + 0x10, 0, 0xA000, shot->x1, &shot->hit,
                      shot->power | 0x8000000, 0, 0x80);
    }
    shot->hit = 0;
}

/* Gives the shot slot back. */
void Shot09_mode4(void) {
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

#include "stage_st03_vec.h"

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

void RotMatrix(void *, void *);
M2C_UNK MulMatrix();
s32 Shadow_queue_pos();

typedef struct { s16 x, y, z, w; } Vec16_8010766C;
typedef struct { s32 x, y, z, w; } Vec32_8010766C;
typedef struct { s32 m00, m02, m11, m20, m22, t[3]; } Matrix_8010766C;
typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 mode;
    u8 pad9[0xB];
    Vec16_8010766C pos;
    Vec32_8010766C pos32;
    Vec16_8010766C oldPos;
    Vec32_8010766C oldPos32;
    u8 pad44[0x10];
    Vec16_8010766C rot;
    Vec16_8010766C oldRot;
    u8 pad64[0x28];
    Matrix_8010766C matrix;
    Vec16_8010766C drawPos;
    u8 padB4[0x32];
    s16 size;
    u8 padE8[0x10];
    s32 scale[3];
} Actor_8010766C;

/* Entry of shot kind 0x1A: saves the last pose, runs the mode, rebuilds the matrix (scaled by the
   size at 0xE6, then turned) and queues a shadow under it. */
void Shot1A_main(void *arg) {
    extern void (*Shot1A_mode_tbl[])();
    Actor_8010766C *actor = arg;
    Matrix_8010766C turn;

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

extern void (*Shot23_mode_tbl[])(UpdateActor *);

/* Keeps the last position and angles, runs the mode routine and, while drawn, queues the floor shadow. */
void Shot23_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    Shot23_mode_tbl[actor->routine](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
}

extern u8 D_80115EB4[];
void RotMatrix(void *, void *);

/* Faces heading 0x800, scales the model matrix to 0x200 on each axis, sets the grey colour and the
   model of the variant. */
void Shot23_init(u8 *actor) {
    typedef struct { u8 b[8]; } Vec8;
    u8 *matrix = actor + 0x8C;
    s32 scale[4];

    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x56) = 0x800;
    *(s16 *)(actor + 0x58) = 0;
    actor[0] |= 6;
    *(Vec8 *)(actor + 0xAC) = *(Vec8 *)(actor + 0x14);
    RotMatrix(actor + 0x54, matrix);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix((s32)matrix, scale);
    *(s32 *)(actor + 0xB4) = 0x808080;
    Obj_model_set(actor, (s32)(actor + 3));
    *(s32 *)(actor + 0x78) = 0;
    *(u8 **)(actor + 0x10) = D_80115EB4;
    actor[8]++;
}

M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
extern s32 Player_examine_obj;

/* When the player examines this object for the first time (story flag 0x635), goes to mode 2 to show a
   message. Every frame it queues itself for the test against solid objects. */
void Shot23_play(UpdateActor *shot) {
    if (Player_examine_obj == shot) {
        if (Sce_flag_test(0x635) == 0) {
            Sce_flag_on(0x635);
            shot->step = 0;
            shot->routine += 1;
        }
    }
    Obj_solid_add(shot, 1, -1, 0);
}

extern s8 Talk_work;
extern u8 Player_mode;
extern u8 Player_action;
extern s32 D_800B51BC;
extern u8 Player_place_anim;
void Camera_shot_end(void);
s32 Camera_in_move(void);
s32 Pl_control_take_try(void *);
void Talk_start(void *, s32, s32, s32);

/* Mode 2 (not a removal here): holds the player, asks for message 0xA, waits until the talk and the
   camera move are over, gives back control and returns to mode 1. */
void Shot23_talk(u8 *shot) {
    u8 *player = (u8 *)&Player_work;

    switch (shot[9]) {
    case 0:
        if (Pl_control_take_try(player) != 0) {
            Player_mode = 3;
            Player_action = 0;
            D_800B51BC = 0;
            Talk_start(shot + 0x14, 2, 0, 0xA);
            Player_examine_obj = 0;
            shot[9]++;
        }
        break;
    case 1:
        Player_place_anim = 0x30;
        shot[9]++;
        break;
    case 2:
        if (Talk_work == 0) {
            Camera_shot_end();
            shot[9]++;
        }
        break;
    case 3:
        if (Camera_in_move() == 0) {
            Pl_control_return((M2C_UNK *)player);
            player[0] |= 2;
            shot[8] = 1;
            shot[9] = 0;
        }
        break;
    }
}

/* Entry: runs the mode routine. */
void Shot28_main(u8 *obj) {
    Shot28_mode_tbl[obj[0x8]](obj);
}

extern u8 Shot28_body_box[];
void Shot28_hit_add(void *);

/* Sets the shot moving flat along the heading at 0x66, turns and stretches its model matrix that way
   and adds its first hit sphere. */
void Shot28_init(u8 *shot) {
    typedef struct { u8 b[8]; } Vec8;
    typedef struct { s32 v[4]; } Pos;
    u16 angle[4];
    s32 scale[4];
    u8 *matrix = shot + 0x8C;

    *(u8 **)(shot + 0x78) = Shot28_body_box;
    *(s32 *)(shot + 0xBC) = 0;
    *(s32 *)(shot + 0xC0) = 0;
    *(s32 *)(shot + 0xC4) = 0;
    *(s32 *)(shot + 0xC8) = 0;
    shot[0] |= 6;
    angle[0] = (*(u16 *)(shot + 0x64) + 0x400) & 0xFFF;
    angle[1] = *(u16 *)(shot + 0x66) & 0xFFF;
    angle[2] = 0;
    RotMatrixYXZ(angle, matrix);
    scale[2] = 0x100;
    scale[0] = 0x100;
    scale[1] = 0x200;
    ScaleMatrix((s32)matrix, scale);
    *(s16 *)(shot + 0x44) = (u32)(-rsin(*(s16 *)(shot + 0x66)) * 25) >> 11;
    *(s16 *)(shot + 0x46) = 0;
    *(s16 *)(shot + 0x48) = (u32)(-rcos(*(s16 *)(shot + 0x66)) * 25) >> 11;
    *(u16 *)(shot + 0x14) += *(u16 *)(shot + 0x44);
    *(u16 *)(shot + 0x16) += *(u16 *)(shot + 0x46);
    *(u16 *)(shot + 0x18) += *(u16 *)(shot + 0x48);
    *(s16 *)(shot + 0x4C) = 0;
    *(s16 *)(shot + 0x4E) = 0;
    *(s16 *)(shot + 0x50) = 0;
    *(u16 *)(shot + 0xAC) = *(u16 *)(shot + 0x14);
    *(u16 *)(shot + 0xAE) = *(u16 *)(shot + 0x16);
    *(u16 *)(shot + 0xB0) = *(u16 *)(shot + 0x18);
    *(s32 *)(shot + 0x1C) = *(s16 *)(shot + 0x14) << 16;
    *(s32 *)(shot + 0x20) = *(s16 *)(shot + 0x16) << 16;
    *(s32 *)(shot + 0x24) = *(s16 *)(shot + 0x18) << 16;
    *(Pos *)(shot + 0x34) = *(Pos *)(shot + 0x1C);
    *(Vec8 *)(shot + 0x2C) = *(Vec8 *)(shot + 0x14);
    *(s32 *)(shot + 0xB4) = 0x02808080;
    Obj_model_set(shot, 0);
    Shot28_hit_add(shot);
    shot[0xF] = 0;
    shot[8]++;
}

s32 Shot_hit_check(void *, s32);

/* Moves the shot straight on, darkens it from frame 0x30 and widens it every frame; it adds a hit
   sphere for the first 0x3C frames. Freed on a hit or at frame 0x40. */
void Shot28_play(u8 *shot) {
    typedef struct { u8 b[8]; } Vec8;
    typedef struct { s32 v[4]; } Pos;
    u16 angle[4];
    s32 scale[4];
    u8 *trail = shot + 0x88;
    u8 *matrix;
    s32 shade;
    s32 code;
    s32 color;
    s32 size;

    if (Shot_hit_check(shot, 0) != 0 || ++*(s8 *)(shot + 0xF) == 0x40) {
        Shot_free(shot);
        return;
    }
    if (*(s8 *)(shot + 0xF) < 0x30) {
        *(s32 *)(shot + 0xB4) = 0x02808080;
    } else {
        shade = (-0x80 - (*(s8 *)(shot + 0xF) - 0x30) * 8) & 0xFF;
        color = shade << 16;
        code = shade << 8;
        code += 0x02000000;
        color += code;
        color += shade;
        *(s32 *)(shot + 0xB4) = color;
    }
    matrix = shot + 0x8C;
    angle[0] = (*(u16 *)(shot + 0x64) + 0x400) & 0xFFF;
    angle[1] = *(u16 *)(shot + 0x66) & 0xFFF;
    angle[2] = 0;
    RotMatrixYXZ(angle, matrix);
    size = (*(s8 *)(shot + 0xF) << 5) + 0x200;
    scale[1] = 0x200;
    scale[2] = size;
    scale[0] = size;
    ScaleMatrix((s32)matrix, scale);
    *(Pos *)(shot + 0x34) = *(Pos *)(shot + 0x1C);
    *(Vec8 *)(shot + 0x2C) = *(Vec8 *)(shot + 0x14);
    *(s32 *)(shot + 0x1C) += *(s16 *)(shot + 0x44) << 16;
    *(s32 *)(shot + 0x20) += *(s16 *)(shot + 0x46) << 16;
    *(s32 *)(shot + 0x24) += *(s16 *)(shot + 0x48) << 16;
    *(u16 *)(trail + 0x24) = *(u16 *)(shot + 0x14) = *(u16 *)(shot + 0x1E);
    *(u16 *)(trail + 0x26) = *(u16 *)(shot + 0x16) = *(u16 *)(shot + 0x22);
    *(u16 *)(trail + 0x28) = *(u16 *)(shot + 0x18) = *(u16 *)(shot + 0x26);
    if (*(s8 *)(shot + 0xF) < 0x3C) {
        Shot28_hit_add(shot);
    }
}

/* Adds the shot's hit sphere for this frame (radius 0x40 plus 3 for each frame of age) and clears its
   four hit words at 0xBC. */
void Shot28_hit_add(void *shot) {
    Hit_sphere_add(shot + 0x14, (M2C_FIELD(shot, s8 *, 0xF) * 3) + 0x40, 0, 0xA000, (s32) M2C_FIELD(shot, u8 *, 1), shot + 0xBC, 0x08000020, 0, 0x80);
    M2C_FIELD(shot, s32 *, 0xBC) = 0;
    M2C_FIELD(shot, s32 *, 0xC0) = 0;
    M2C_FIELD(shot, s32 *, 0xC4) = 0;
    M2C_FIELD(shot, s32 *, 0xC8) = 0;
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

/* Entry: runs the mode routine. */
void Eve_work0E_main(u8 *obj) {
    Eve_work0E_mode_tbl[obj[0x8]](obj);
}

/* Clears the action, step and side bytes and goes to mode 1. Byte 0xA is the scroll offset and
   byte 0xB the direction. */
void Eve_work0E_init(void *work) {
    M2C_FIELD(work, s8 *, 9) = 0;
    M2C_FIELD(work, s8 *, 0xA) = 0;
    M2C_FIELD(work, s8 *, 0xB) = 0;
    M2C_FIELD(work, u8 *, 8) = (u8) (M2C_FIELD(work, u8 *, 8) + 1);
}

#include "stage_texture_scroll.h"
extern ScrollEntry Eve_work0E_scroll_tbl[];
extern u8 *Draw_buf_now;
s32 func_8007C8A8(void *, ScrollRect *, s32, s32);

/* While the variant's story flag is set, redraws a scrolling texture: copies the 64-row strip at the
   table's place to the 64 rows above it, wrapped by the offset, and the same at half size. Byte 0xC: 1 skips
   the half size copy, 2 skips the full one. The offset then moves by the table's speed; byte 0xB picks the way. */
void Eve_work0E_play(u8 *work) {
    ScrollRect rect;
    s32 variant = work[3];
    s32 scroll = work[0xA];
    ScrollMovePrim *prim;

    if (Sce_flag_test(Eve_work0E_scroll_tbl[variant].flag) == 0) {
        return;
    }
    if (M2C_FIELD(work, s8 *, 0xC) != 2) {
        prim = (*(ScrollMovePrim **)0x1F800070)++;
        
        rect.x = Eve_work0E_scroll_tbl[variant].bigX;
        rect.y = Eve_work0E_scroll_tbl[variant].bigY + scroll;
        rect.w = 0x10;
        rect.h = 0x40 - scroll;
        func_8007C8A8(prim, &rect, Eve_work0E_scroll_tbl[variant].bigX, Eve_work0E_scroll_tbl[variant].bigY - 0x40);
        SCROLL_ADD_PRIM(Draw_buf_now + 0x88, prim);
        if (scroll != 0) {
            prim = (*(ScrollMovePrim **)0x1F800070)++;
            
            rect.y = Eve_work0E_scroll_tbl[variant].bigY;
            rect.h = scroll;
            func_8007C8A8(prim, &rect, Eve_work0E_scroll_tbl[variant].bigX, Eve_work0E_scroll_tbl[variant].bigY - scroll);
            SCROLL_ADD_PRIM(Draw_buf_now + 0x88, prim);
        }
    }
    scroll >>= 1;
    if (M2C_FIELD(work, s8 *, 0xC) != 1) {
        prim = (*(ScrollMovePrim **)0x1F800070)++;
        
        rect.x = Eve_work0E_scroll_tbl[variant].smallX;
        rect.y = Eve_work0E_scroll_tbl[variant].smallY + scroll;
        rect.w = 8;
        rect.h = 0x20 - scroll;
        func_8007C8A8(prim, &rect, Eve_work0E_scroll_tbl[variant].smallX, Eve_work0E_scroll_tbl[variant].smallY - 0x20);
        SCROLL_ADD_PRIM(Draw_buf_now + 0x88, prim);
        if (scroll != 0) {
            prim = (*(ScrollMovePrim **)0x1F800070)++;
            
            rect.y = Eve_work0E_scroll_tbl[variant].smallY;
            rect.h = scroll;
            func_8007C8A8(prim, &rect, Eve_work0E_scroll_tbl[variant].smallX, Eve_work0E_scroll_tbl[variant].smallY - scroll);
            SCROLL_ADD_PRIM(Draw_buf_now + 0x88, prim);
        }
    }
    if (work[0xB] != 0) {
        work[0xA] = (work[0xA] + Eve_work0E_scroll_tbl[variant].speed) & 0x3F;
    } else {
        work[0xA] = (work[0xA] - Eve_work0E_scroll_tbl[variant].speed) & 0x3F;
    }
}

/* Entry: runs the mode routine. */
void Eve_work17_main(u8 *obj) {
    Eve_work17_mode_tbl[obj[0x8]](obj);
}

extern u16 Game_stage_vars[];

/* Marks in bits of Game_stage_vars[0] which of the seven zone messages are no longer wanted, from
   story flags (all but bit 4 once flag 0x5E is set). With the mask at 0x6F the work frees itself,
   otherwise it starts watching the zones. */
void Eve_work17_init(u8 *work) {
    if (Sce_flag_test(0x5E) == 0) {
        if (Sce_flag_test(0x531) != 0 || Sce_flag_test(0x532) != 0 || Sce_flag_test(0x533) != 0) {
            Game_stage_vars[0] |= 3;
        }
        if (Sce_flag_test(0x5D) != 0) {
            Game_stage_vars[0] |= 0x18;
        }
        if (Sce_flag_test(0x6E) != 0) {
            Game_stage_vars[0] |= 4;
        }
        if (Sce_flag_test(0x41) != 0) {
            Game_stage_vars[0] |= 0x40;
        }
    } else {
        Game_stage_vars[0] = 0x6F;
    }
    if (Game_stage_vars[0] == 0x6F) {
        work[8] = 2;
    } else {
        work[0xD] = 0;
        work[8] = 1;
        work[9] = 0;
        work[0xA] = 0;
        work[0xB] = 0;
    }
}

/* Runs the routine for the action byte. */
void Eve_work17_play(u8 *obj) {
    Eve_work17_act_tbl[obj[0x9]](obj);
}

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - event step */
} EVE_WORK;
/* Closes the event work. */
void Eve_work17_free(EVE_WORK *work) {
    Close_EVE_WORK(work);
}

extern s32 (*Eve_work17_msg_check_tbl[])(u8 *);

/* Action 0: keeps the player's map cell at 0x14 and 0x18 and asks each of the seven checks; the first
   one that passes with its bit still clear gives the number at 0xC and action 1. Frees the work when
   the mask is 0x6F. */
void Eve_work17_act_watch(u8 *work) {
    s8 i = 0;

    if (Game_stage_vars[0] == 0x6F) {
        work[8] = 2;
        return;
    }
    *(s8 *)(work + 0xC) = -1;
    *(s16 *)(work + 0x14) = (s16)Player_pos >> 9;
    *(s16 *)(work + 0x18) = (s16)Player_pos_z >> 9;
    for (; i < 7; i++) {
        work[0xC] = i;
        if (Eve_work17_msg_check_tbl[i](work) != 0 && !((Game_stage_vars[0] >> *(s8 *)(work + 0xC)) & 1)) {
            work[9] = 1;
            work[0xA] = 0;
            break;
        }
    }
}

extern u8 Eve_work17_zone_tbl[][5];
extern u8 Eve_work17_msg_tbl[];
extern s32 Eve_work17_zone_check(void *, u8 *);

/* Action 1: once text task 0 is free, looks again that the player is in the zone (skipped when byte
   0xD is 1), shows the zone's message in text task 4 and sets its bit, then goes back to action 0.
   Messages 3 and 6 hold the pad until the message is over. */
void Eve_work17_act_talk(u8 *work) {
    switch (work[0xA]) {
    case 0:
        if (Moji_flag & 0x08000000) {
            break;
        }
        *(s16 *)(work + 0x14) = (s16)Player_pos >> 9;
        *(s16 *)(work + 0x18) = (s16)Player_pos_z >> 9;
        if (*(s8 *)(work + 0xD) == 1) {
            work[0xD] = 0;
            work[0xA]++;
        } else if (Eve_work17_zone_check(work, Eve_work17_zone_tbl[*(s8 *)(work + 0xC)]) != 0) {
            work[0xA]++;
        } else {
            work[9] = 0;
            work[0xA] = 0;
        }
        break;
    case 1:
        MojiTaskExec2(4, Eve_work17_msg_tbl[*(s8 *)(work + 0xC)]);
        if ((0x48 >> *(s8 *)(work + 0xC)) & 1) {
            Player_status_flag |= 0x40;
        }
        Game_stage_vars[0] |= 1 << *(s8 *)(work + 0xC);
        work[0xA]++;
        break;
    case 2:
        if (Moji_flag & 0x00800000) {
            break;
        }
        if ((0x48 >> *(s8 *)(work + 0xC)) & 1) {
            Player_status_flag &= 0xBF;
        }
        work[9] = 0;
        work[0xA] = 0;
        break;
    }
}

/* Non-zero when the cell at 0x14 (x) and 0x18 (z) of the work is inside `zone` (x, z, width, depth)
   and the zone's fifth byte is the current area or -1. */
s32 Eve_work17_zone_check(void *work, u8 *zone) {
    u8 *bytes = (u8 *)work;

    if ((u16)((s8)*(u16 *)(bytes + 0x14) - (s8)zone[0]) < zone[2] &&
        (u16)((s8)*(u16 *)(bytes + 0x18) - (s8)zone[1]) < zone[3]) {
        if (*(s8 *)(zone + 4) == Game_area_no || *(s8 *)(zone + 4) == -1) {
            return 1;
        }
    }
    return 0;
}

/* Check 0 of the zone messages: the player is inside the zone numbered by byte 0xC. */
s32 Eve_work17_msg0_check(u8 *work) {
    return Eve_work17_zone_check(work, Eve_work17_zone_tbl[*(s8 *)(work + 0xC)]) != 0;
}

/* Check 5: passes inside the zone while story flag 0x41 is set, and then also sets flag 0x5E. */
s32 Eve_work17_msg5_try(u8 *work) {
    if (Eve_work17_zone_check(work, Eve_work17_zone_tbl[*(s8 *)(work + 0xC)]) != 0 && Sce_flag_test(0x41) != 0) {
        Sce_flag_on(0x5E);
        return 1;
    }
    return 0;
}

/* Check 3: passes inside the zone and then also sets story flag 0x5D. */
s32 Eve_work17_msg3_try(u8 *work) {
    if (Eve_work17_zone_check(work, Eve_work17_zone_tbl[*(s8 *) (work + 0xC)]) != 0) {
        Sce_flag_on(0x5D);
        return 1;
    }
    return 0;
}

/* Check 2: passes inside the zone and then also sets story flag 0x6E. */
s32 Eve_work17_msg2_try(u8 *work) {
    if (Eve_work17_zone_check(work, Eve_work17_zone_tbl[*(s8 *) (work + 0xC)]) != 0) {
        Sce_flag_on(0x6e);
        return 1;
    }
    return 0;
}

/* Check 4: passes inside the zone while story flag 0x521 is clear. */
s32 Eve_work17_msg4_check(u8 *work) {
    if (Eve_work17_zone_check(work, Eve_work17_zone_tbl[*(s8 *)(work + 0xC)]) != 0 && Sce_flag_test(0x521) == 0) {
        return 1;
    }
    return 0;
}

s32 Sce_flag_test(M2C_UNK);

/* Check 1: looks at no zone. Passes while story flag 0x531, 0x532 or 0x533 is set, and sets byte 0xD
   so that the message action does not test a zone either. */
s32 Eve_work17_msg1_check(void *work) {
    if ((Sce_flag_test(0x531) != 0) || (Sce_flag_test(0x532) != 0) || (Sce_flag_test(0x533) != 0)) {
        M2C_FIELD(work, s8 *, 0xD) = 1;
        return 1;
    }
    return 0;
}

/* Check 6: looks at no zone. Passes while story flag 0x529 is set and no scene is running. */
s32 Eve_work17_msg6_check(void) {
    s32 flag = Sce_flag_test(0x529);

    if (flag != 0 && *(u8 *)Scene_work == 0) {
        return 1;
    }
    return 0;
}

/* A box test that always passes. */
s32 func_80113330(void) {
    return 1;
}

void *Small_obj_alloc_at(s32);
/* Spawns a small object of kind 0 in the highest free slot, then closes itself. */
void Eve_work21_main(void *work) {
    s32 i;
    u8 *slot;

    for (i = 0x1F; i >= 0; i--) {
        slot = Small_obj_alloc_at(i);
        if (slot != NULL) {
            slot[0] = 1;
            slot[2] = 0;
            break;
        }
    }
    Close_EVE_WORK(work);
}

