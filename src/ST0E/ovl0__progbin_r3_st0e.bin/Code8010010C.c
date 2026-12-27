#include "common.h"
#include "stage_channel_pair.h"
#include "stage_wide_face_anim.h"
#include "stage_actor_update.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*Scene19_step_tbl[])(u8 *);
extern void (*Actor37_act_stand_attack_step_tbl[])(u8 *);
extern void (*Actor3E_mode_tbl[])(u8 *);
extern void (*Shot13_mode_tbl[])(u8 *);
extern void (*Shot1C_topple_mode_tbl[])(u8 *);
extern void (*Shot1E_mode_tbl[])(u8 *);
extern void (*Small_obj00_mode_tbl[])(u8 *);
extern void (*Small_obj16_mode_tbl[])(u8 *);
extern void (*D_80110604[])(u8 *);
extern void (*D_80110624[])(u8 *);
extern void (*D_80110648[])(u8 *);
extern void (*D_80110654[])(u8 *);
extern void (*D_80110668[])(u8 *);
extern void (*D_801106A0[])(u8 *);
extern void (*D_801106B0[])(u8 *);
extern void (*D_801106C4[])(u8 *);
extern void (*Effect18_mode_tbl[])(u8 *);
extern void (*Eve_work0E_mode_tbl[])(u8 *);
extern void (*Eve_work13_mode_tbl[])(u8 *);
extern void (*Eve_work13_act_tbl[])(u8 *);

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

#include "types.h"
#include "stage_area_tex.h"
s32 Sce_flag_test(M2C_UNK);
void Obj_list_create();
void Area_look_load();
void Area_map_set();
extern u8 Player_weapon_mode[];
extern s8 Game_area_no;
extern s8 D_800C1B88;
extern u8 Game_exit_stage_no;
extern u8 Game_exit_area_no;
extern s8 Area_change_pos_from_list;
extern s32 D_8010F294[];
extern s32 D_8010FC8C[];
extern s32 D_8010FE18[];
typedef struct { u8 pad[0x28]; } AreaRow;
extern AreaRow D_8010FE24[];
typedef struct { u8 pad[8]; } AreaRect;
extern AreaRect D_8010FE9C[];
extern s32 D_8010FED4[];
extern AreaTex Map_area_grids[];

/* Sets up an area of the stage: the map grid and block table in scratch memory, the exit table, the object list,
   the block looks, the on-screen map and the area routine's step. Sets Player_weapon_mode. When byte 0x78 of
   Game_work is set and story flag 0x1E is clear, sets the exit stage and area to 0xC and 0. */
void Stage_area_enter(void) {
    PictureScratch *scratch = (PictureScratch *)0x1F800040;
    u8 width, height, u, v;
    s32 image;
    s32 address = 0x8015C000;
    s8 *area;

    width = Map_area_grids[Game_area_no].w;
    scratch->width = width;
    height = Map_area_grids[Game_area_no].h;
    scratch->height = height;
    u = Map_area_grids[Game_area_no].u;
    scratch->u0 = u;
    v = Map_area_grids[Game_area_no].v;
    scratch->u1 = width + u;
    scratch->v0 = v;
    scratch->v1 = height + v;
    image = Map_area_grids[Game_area_no].clut;
    scratch->address = address;
    Player_weapon_mode[0] = 1;
    scratch->image = image;
    if (D_800C1B88 != 0 && !Sce_flag_test(0x1E)) {
        Game_exit_stage_no = 0xC;
        Game_exit_area_no = 0;
    }
    area = &Game_area_no;
    *(s32 *)0x1F800050 = D_8010FE18[*area];
    Obj_list_create(D_8010FC8C[*area], Area_change_pos_from_list);
    Area_look_load(&D_8010FE9C[D_8010FED4[*area]], &D_8010FE24[*area]);
    Area_map_set(D_8010F294[*area]);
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
extern void (**D_8010FF04[])(void *);
/* Runs the area's own routine, picked by story phase and then area, on the area
   routine's work record. */
void Stage_event_check(void) {
    D_8010FF04[Game_story_phase][Game_area_no](&Sce_area_work);
}

M2C_UNK Sce_event_start(M2C_UNK);
void Sce_exit_lock_set();
extern s16 D_800C1CA4;

/* Routine of area 0 (story phase 3). Exit 3 is locked until story flag 0x43 is set; then flag 0x1E starts
   scene 0x19. The first step also clears the word that says a lift has arrived. Story flag
   0x7B0 starts scene 0 instead. */
void St0E_area0_phase3_run(u8 *area) {
    if (Sce_flag_test(0x7B0)) {
        Sce_event_start(0);
        return;
    }
    switch (area[4]) {
    case 0:
        D_800C1CA4 = 0;
        area[4] = 1;
        break;
    case 1:
        if (Sce_flag_test(0x43)) {
            area[4] = 3;
        } else {
            Sce_exit_lock_set(3, 1, 0);
            area[4] = 2;
        }
        break;
    case 2:
        if (Sce_flag_test(0x43)) {
            Sce_exit_lock_set(3, 0, 0);
            area[4] = 3;
        }
        break;
    case 0xFF:
        break;
    case 3:
        if (Sce_flag_test(0x1E)) {
            Sce_event_start(0x19);
            area[4] = 0xFF;
        }
        break;
    }
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_event_start(M2C_UNK);

/* Area routine of an area with nothing of its own: starts scene 0 while story flag
 * 0x7B0 is set, which the exit code does when a flagged exit is taken. */
void func_80100474(void) {
    if (Sce_flag_test(0x7B0) != 0) {
        Sce_event_start(0);
    }
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_event_start(M2C_UNK);

/* Area routine of an area with nothing of its own: starts scene 0 while story flag
 * 0x7B0 is set, which the exit code does when a flagged exit is taken. */
void func_801004A4(void) {
    if (Sce_flag_test(0x7B0) != 0) {
        Sce_event_start(0);
    }
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_event_start(M2C_UNK);

/* Area routine of an area with nothing of its own: starts scene 0 while story flag
 * 0x7B0 is set, which the exit code does when a flagged exit is taken. */
void func_801004D4(void) {
    if (Sce_flag_test(0x7B0) != 0) {
        Sce_event_start(0);
    }
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_event_start(M2C_UNK);

/* Area routine of an area with nothing of its own: starts scene 0 while story flag
 * 0x7B0 is set, which the exit code does when a flagged exit is taken. */
void func_80100504(void) {
    if (Sce_flag_test(0x7B0) != 0) {
        Sce_event_start(0);
    }
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_event_start(M2C_UNK);

/* Area routine of an area with nothing of its own: starts scene 0 while story flag
 * 0x7B0 is set, which the exit code does when a flagged exit is taken. */
void func_80100534(void) {
    if (Sce_flag_test(0x7B0) != 0) {
        Sce_event_start(0);
    }
}

/* Scene 0x19: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene19_main(u8 *scene) {
    Scene19_step_tbl[scene[0x4]](scene);
}

extern u8 Sound_fade_bits;
extern s16 Screen_fade_state;
extern void *Sce_camera_script;
extern u8 D_8010FF50[][0x14];
extern u8 D_8010FF78[];
extern u8 D_8010FFC8[];
extern u8 D_80110118[];
extern u8 D_80110128[];
extern M2C_UNK Player_work;
void Obj_work_flag_change();
void Screen_fade_start();
void Sound_fade_request();
s32 Sce_skip_check();
void Sce_camera_move();
void Sce_cue_update();
s32 Pl_control_take_try(u8 *);
void Cd_xa_play();
s32 Cd_reading_check();
void Sce_camera_start();
void Sce_actor_spawn();
void Sce_cue_reset();

/* Scene 0x19, step 0: waits until the player can be taken over, fades the sound, starts the scripted
   camera, spawns a big actor (slot 0) and a small object (slot 1), plays the XA sound and
   then sets the main cue list going. */
void Scene19_cue_start(void *arg) {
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
            *(void **)&Sce_camera_script = D_8010FF78;
            *(void **)(scene + 0xA4) = D_80110118;
            ((void (*)(void *))Sce_actor_spawn)(&D_8010FF50[0]);
            ((void (*)(void *))Sce_actor_spawn)(&D_8010FF50[1]);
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
        ((void (*)(s32))Cd_xa_play)(0x20000016);
        ((void (*)(s32))Screen_fade_start)(1);
        ((void (*)(void))Sce_camera_move)();
        ((void (*)(void))Sce_cue_update)();
        scene[5]++;
        break;
    case 4:
        if (((s32 (*)(void))Cd_reading_check)() != 0 && *(s16 *)&Screen_fade_state == 0) {
            ((void (*)(void))Sce_cue_reset)();
            *(void **)&Sce_camera_script = D_8010FFC8;
            *(void **)(scene + 0xA4) = D_80110128;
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

void Screen_fade_start();
s32 Sce_skip_check();
void Sce_camera_move();
void Sce_cue_update();

/* Scene 0x19, step 1: runs the routine of the current cue until the shot number is 0xFF or a skip
   is asked for, now or already during step 0; then fades and goes to the next step. A skip also puts the
   slot 1 object in mode 2 if it is still there. */
void Scene19_cue_run(u8 *scene) {
    if (scene[8] == 0xFF) {
        Screen_fade_start(0x14);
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

void Cd_xa_control();
void Sound_fade_request();
void Sce_phase_advance();
void Sce_karma_add();
void Big_actor_free();
void Draw_scale_1();
void Camera_reset();
void Obj_work_flag_change();
void Sce_flag_on();
M2C_UNK Pl_control_return(M2C_UNK *);
extern M2C_UNK Player_work;
extern s16 Screen_fade_state;
extern u8 Camera_mode;

/* Scene 0x19, step 2: once the fade is done, frees the big actor, gives camera and player back, then
   sets flag 0x528, adds deed 0xD, advances the story phase and ends the scene. */
void Scene19_end(u8 *scene) {
    if (Screen_fade_state == 0) {
        switch (scene[5]) {
        case 0:
            Big_actor_free(*(u8 **)(scene + 0x24));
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
            Sce_flag_on(0x528);
            Sce_karma_add(0xD);
            Sce_phase_advance();
            Sound_fade_request(0x20);
            scene[0] = 0;
            Screen_fade_start(2);
            break;
        }
    }
    if (scene[0xA] != 0) {
        Sce_camera_move();
        Sce_cue_update();
    }
}

M2C_UNK Sound_call2(M2C_UNK, void *);

/* Cue routine: by frame of the cue, starts actions 1 to 3 of the slot 0 actor, puts the slot 1 object
   in mode 2 at 0xCD, and plays sound 0x90 at the slot 0 actor on six frames. */
void Scene19_cue_0_0(u8 *scene) {
    u8 *big;

    switch (*(s32 *)(scene + 0x10)) {
    case 0x5:
        big = *(u8 **)(scene + 0x24);
        big[9] = 1;
        big[0xA] = 0;
        break;
    case 0x43:
        big = *(u8 **)(scene + 0x24);
        big[9] = 2;
        big[0xA] = 0;
        break;
    case 0x8D:
        big = *(u8 **)(scene + 0x24);
        big[9] = 3;
        big[0xA] = 0;
        break;
    case 0xCD:
        scene[0xA] &= 1;
        (*(u8 **)(scene + 0x28))[8] = 2;
        break;
    case 0x9:
    case 0x19:
    case 0x29:
    case 0x39:
    case 0x48:
    case 0x55:
        big = *(u8 **)(scene + 0x24);
        Sound_call2(0x90, big + 0x14);
        break;
    }
}

/* Does nothing. */
void func_80100AB8(void) {
}

/* Cue routine: at frame 0x1E of the cue starts action 4 of the slot 0 actor. */
void Scene19_cue_0_2(void *scene) {
    void *big;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0x1E) {
        big = M2C_FIELD(scene, void **, 0x24);
        M2C_FIELD(big, s8 *, 9) = 4;
        M2C_FIELD(big, s8 *, 0xA) = 0;
    }
}

/* Cue routine: at frame 0 starts action 5 of the slot 0 actor with its animation held (byte 0xD);
   at frame 0x32 lets it run. */
void Scene19_cue_0_3(u8 *scene) {
    u8 *big;

    if (*(s32 *)(scene + 0x10) == 0) {
        big = *(u8 **)(scene + 0x24);
        big[9] = 5;
        big[0xA] = 0;
        big[0xD]++;
    }
    if (*(s32 *)(scene + 0x10) == 0x32) {
        big = *(u8 **)(scene + 0x24);
        big[0xD] = 0;
    }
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
void Obj_model_set(u8 *, s32);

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
    func_80101090((s32)actor, channels, 0);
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
        func_80101090((s32)actor, channels, 1);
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
        func_80101090((s32) actor, channels, 2);
        return;
    case 0xC9:
        func_80101090((s32) actor, channels, 3);
        return;
    case 0xCD:
        func_80101090((s32) actor, channels, 4);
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
        func_80101090((s32)actor, channels, 5);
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
        func_80101090((s32)actor, channels, 8);
        actor[0xA]++;
    }
    switch (scene[4]) {
    case 0x1E:
    case 0xA0:
        func_80101090((s32)actor, channels, 6);
        break;
    case 0x46:
    case 0x7C:
        func_80101090((s32)actor, channels, 7);
        break;
    case 0x5A:
    case 0x8C:
        func_80101090((s32)actor, channels, 8);
        break;
    }
}

extern s32 D_8011024C[];
extern s32 D_80110270[];

/* Starts face script pair N: rewinds both tracks and points them at entry N of the two script
 * tables. The first argument is not used. */
void func_80101090(s32 unused, ChannelPair *face, s32 script_no) {
    face->first.timer = 0;
    face->first.step = 0;
    face->second.timer = 0;
    face->second.step = 0;
    face->second.current = -1;
    face->first.current = -1;
    face->firstScript = D_8011024C[script_no];
    face->secondScript = D_80110270[script_no];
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

extern void (*D_80110294[])(UpdateActor *);

/* Actor kind 0x35, once a frame: keeps the last pose, runs the routine picked by the variant (byte 3) and
   queues the shadow while drawn. */
void Actor35_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_80110294[actor->pad3[0]](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 12, 0x200, 0);
    }
}

void Obj_model_set(u8 *, s32);
void Sight_probe_init(u8 *, s32, s32);
typedef struct { u8 b[8]; } Bytes8_80106974;
Bytes8_80106974 *Actor35_offset_by_heading(Bytes8_80106974 *, s32, s32, s32, s32);
extern u8 **Actor_param_tbl;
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

RODATA_FILE(01);
extern s32 Moji_flag;
M2C_UNK Hit_sphere_add(void *, M2C_UNK, M2C_UNK, M2C_UNK, s32, void *, s32, s32, s32);
s32 Actor35_full_check(void *arg0);
s32 Actor35_front_check(u8 *actor);
s32 Pl_control_take_try(u8 *);
void Text_found_start(s32, s32, s32, s32);
void Talk_start(void *, s32, s32, s32);

/* At actor + 0x308. Bit 0x02 of `flags`: the player can not take what is on
   offer, so the giving steps are skipped. `hit` is what the engine reports for
   the actor's hit box. */
typedef struct {
    u16 flags;
    u8 pad2[0x18 - 2];
    s32 hit;
} TalkState_8010148C;

/* Variant 0: an object the player examines that hands something over. actor[8] is the step: set up,
   wait to be examined, hold the player, open (skipped once emptied), give, close, let the player go.
   Byte 0xD says what: 0 only shows message byte 0xE; 1 message 0; bit 0x80 money (low 7 bits and byte 0xE);
   else thing number 0xE (-1 is nothing). Byte 0xC + 0x400 is the story flag set when money or a thing is given.
   `kind` and `item` are one-byte variables also tested as whole numbers, which keeps the stack frame. */
void Actor35_give_run(u8 *actor) {
    TalkState_8010148C *state = (TalkState_8010148C *)(actor + 0x308);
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
s32  MojiTaskExec2(s32, s32);

/* Mode 2: gives the actor's slot back. */
void Actor35_trap_free(void) {
    Actor_free();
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

#include "stage_effect_vec.h"
extern u8 Player_aim_point[];
extern M2C_UNK Player_pos;
extern s32 Obj_aim_bearing_flags(u8 *, u8 *, s16 *, u8 *);

/* Returns 0 when the player is behind the actor, else 1. First stores the actor's and the player's
   points that the view test compares. */
s32 Actor35_front_check(u8 *actor) {
    u8 out[16];
    s16 shifts[4];

    *(EffectVecS *)(actor + 0xC4) = *(EffectVecS *)(actor + 0x180);
    *(EffectVecS *)Player_aim_point = *(EffectVecS *)&Player_pos;
    shifts[0] = 2;
    shifts[1] = 9;
    shifts[2] = 4;
    if (Obj_aim_bearing_flags(actor, (u8 *)&Player_work, shifts, out) & 0x10) {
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

extern void (*Actor35_r1_mode_tbl[])(u8 *);

/* Keeps the position and angles of the last frame, then runs the routine of the mode. */
void Actor35_r1_main(u8 *actor) {
    *(PlaceVec *)(actor + 0x2C) = *(PlaceVec *)(actor + 0x14);
    *(PlaceBlock *)(actor + 0x34) = *(PlaceBlock *)(actor + 0x1C);
    *(PlaceVec *)(actor + 0x5C) = *(PlaceVec *)(actor + 0x54);
    *(s16 *)(actor + 0x15E) = 0x4200;
    Actor35_r1_mode_tbl[actor[8]](actor);
}

void Actor35_r1_play();
extern u8 D_801102C8[];

/* Sets model, size, body box and life (from the kind's parameter row), goes to mode 1 and runs it once. */
void Actor35_r1_init(u8 *actor) {
    s32 life;

    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    actor[0] |= 2;
    Obj_model_set(actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    life = Actor_param_tbl[actor[2]][8];
    actor[8] = 1;
    *(s16 *)(actor + 0x15E) = 0x4210;
    actor[0x74] = 1;
    *(u8 **)(actor + 0x78) = D_801102C8;
    *(u8 **)(actor + 0x10) = D_801102C8;
    actor[0xAC] = 0;
    *(s16 *)(actor + 0x6E) = life;
    *(s16 *)(actor + 0xB0) = life;
    *(s16 *)(actor + 0xB2) = life;
    Obj_anim_set(actor, 0, 0);
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x44) = 0;
    *(s16 *)(actor + 0x48) = 0;
    *(s16 *)(actor + 0x4E) = 0x30;
    Actor35_r1_play(actor);
}

typedef struct {
    u8 active;      /* 0x00 */
    u8 pad01;
    u8 kind;        /* 0x02 */
    u8 variant;     /* 0x03 */
    u8 pad04[8];
    u8 count;       /* 0x0C */
    u8 pad0D[7];
    ActorVector pos;    /* 0x14 */
    u8 pad1C[0x1C];
    ActorVector start;  /* 0x38 */
} Effect_801021D4;

typedef struct {
    u8 pad00[8];
    u8 routine, step;   /* 0x08 */
    u8 pad0A[0x17A];
    void *target;       /* 0x184 */
} Player_801021D4;

/* An examinable object. Once its X position is above 0 it bursts (blast, pieces, shot kind 0x2A) and
   goes to mode 2. While story flag 0x60C is set it moves and falls until it lands (byte 9). Byte 0xA
   runs the examine: when examined it shows message 0x1A. Nothing seen here sets step 1. */
void Actor35_r1_play(UpdateActor *actor) {
    extern u8 D_801102D4[];
    M2C_UNK Map_trigger_run();
    s32 MojiTaskExec2(s32, s32);
    M2C_UNK Obj_move_by_heading(void *, s16, s16, s16);
    u8 *Shot_alloc();
    u8 *Effect_alloc();
    s32 Obj_map_collide();
    void Obj_riders_release(u8 *);
    void Effect11_ring_spawn();
    Player_801021D4 *player = (Player_801021D4 *)&Player_work;
    Effect_801021D4 *effect;
    s32 ground;

    if (actor->pos.x > 0) {
        effect = (Effect_801021D4 *)Effect_alloc();
        if (effect != NULL) {
            effect->active = 5;
            effect->kind = 0x80;
            effect->variant = 0x40;
            effect->start = *(ActorVector *)((u8 *)actor + 0x188);
        }
        ((void (*)(s32, s32, s32, void *))Effect11_ring_spawn)(0, 1, 2, (u8 *)actor + 0x188);
        ((void (*)(s32, s32, s32, void *))Effect11_ring_spawn)(0, 2, 2, (u8 *)actor + 0x188);
        ((void (*)(s32, s32, s32, void *))Effect11_ring_spawn)(0, 3, 4, (u8 *)actor + 0x188);
        effect = (Effect_801021D4 *)Shot_alloc();
        if (effect != NULL) {
            effect->active = 1;
            effect->kind = 0x2A;
            effect->variant = 1;
            effect->pos = actor->pos;
            effect->count = 3;
        }
        Obj_riders_release((u8 *)actor);
        actor->routine = 2;
        return;
    }
    if (Sce_flag_test(0x60C)) {
        if (actor->step == 0) {
            Obj_move_by_heading(actor, actor->forward, actor->rise, 0);
            actor->rise += *(u16 *)((u8 *)actor + 0x4E);
            Obj_map_collide(actor);
            ground = Obj_ground_height_get((u8 *)actor);
            if (ground - actor->prevPos.y < 0x10) {
                actor->pos.y = ground;
                actor->fixed.y = ground << 16;
                actor->x74 = 0;
                actor->step = 1;
                Sound_call2(0x187, &actor->pos);
            }
        } else {
            Obj_move_by_heading(actor, actor->forward, actor->rise, 0);
            Obj_map_collide(actor);
        }
    }
    Obj_anim_step(actor);
    *(void **)((u8 *)actor + 0x78) = D_801102D4;
    Map_trigger_run(actor);
    *(void **)((u8 *)actor + 0x78) = D_801102C8;
    Obj_solid_add(actor, 1, 0, 0);
    if (actor->step != 0) {
        if (Obj_ground_height_get((u8 *)actor) != actor->prevPos.y) {
            actor->rise += 0xC;
        } else if (actor->rise != 0) {
            Sound_call2(0x187, &actor->pos);
            actor->rise = 0;
        }
    }
    switch (actor->padA[0]) {
    case 0:
        if (player->target == actor) {
            player->target = NULL;
            actor->padA[0] = 2;
        }
        break;
    case 1:
        if (Pl_control_take_try((u8 *)player)) {
            player->routine = 3;
            player->step = 0;
            actor->padA[0]++;
        }
        break;
    case 2:
        if (!(Moji_flag & 0x8000000)) {
            MojiTaskExec2(0, 0x1A);
            actor->padA[0] = 3;
        }
        break;
    case 3:
        if (!(Moji_flag & 0x8000000)) {
            player->target = NULL;
            actor->padA[0] = 0;
        }
        break;
    }
}

M2C_UNK Actor_free();
extern s32 Player_examine_obj;

/* Mode 2: drops the player's examine pointer if it is this actor, then frees the actor. */
void Actor35_r1_free(s32 actor) {
    if (Player_examine_obj == actor) {
        Player_examine_obj = 0;
    }
    Actor_free();
}

extern void (*Actor37_mode_tbl[])();
s32 rand();

typedef struct { s16 x, y, z, pad; } Vec16_8010254C;
typedef struct { s32 x, y, z, pad; } Vec32_8010254C;

typedef struct {
    s8 red, green, blue, sounding;
} Glow_8010254C;

typedef struct {
    u8 pad0[8];
    u32 hit;
} Work_8010254C;

typedef struct {
    u8 flags;
    u8 pad1[2];
    u8 kind;
    u8 pad4[4];
    u8 state;
    u8 pad9[0xB];
    Vec16_8010254C pos;
    Vec32_8010254C fixed;
    Vec16_8010254C prevPos;
    Vec32_8010254C prevFixed;
    u8 pad44[0x10];
    Vec16_8010254C angle, prevAngle;
    Glow_8010254C glow;
    u8 pad68[0x15E - 0x68];
    s16 color;
    u8 pad160[0x1DA - 0x160];
    s16 noise;
    u8 pad1DC[0x348 - 0x1DC];
    Work_8010254C work;
} Actor_8010254C;

/* One frame: remember the old position and angles, draw a random number for
   the frame and run the current mode. Variant 2 also plays a sound when its red
   colour level leaves or returns to 0, is hidden once it has faded out, and
   flashes when hit. */
void Actor37_main(Actor_8010254C *actor) {
    Work_8010254C *work = &actor->work;
    Glow_8010254C *glow = &actor->glow;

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

extern u8 D_801102EC[];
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
    *(void **)(actor + 0x78) = D_801102EC;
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

extern s16 Player_heading;
s32 Vec_turn_step(s32, M2C_UNK *, s16, M2C_UNK);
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

/* Mode 2: gives the actor's slot back. */
void Actor37_free(void) {
    Actor_free();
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

extern void (*D_8011032C[])(u8 *);
/* Action 0: walking about, with quarter turns to one side, and following the player in step 6. Runs the
   step routine, then for variant 2 fades the colour away. */
void Actor37_act_walk(u8 *actor) {
    u16 r;
    u16 g;
    u16 b;

    D_8011032C[actor[0xA]](actor);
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

M2C_UNK Obj_move_by_heading(void *, s16, s16, s16);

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
} Actor_80103710;
typedef struct {
    u8 pad00[0x3A];
    s16 turn;
} Work_80103710;

/* Turns toward the player and moves ahead at its own speed: a walk in action 0, a run
   in actions 1 and 2. Variant 2 in action 0, step 6 does so for 180 frames and then
   starts action 1. */
void Actor37_follow(void *arg) {
    Actor_80103710 *actor = arg;
    Work_80103710 *work = (Work_80103710 *)((u8 *)arg + 0x348);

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
    extern void (*D_80110348[])();
#define actor ((Actor_8010BFE4 *)arg)
    s8 delay;

    D_80110348[actor->step]();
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

extern M2C_UNK Player_pos;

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
    Actor37_act_stand_attack_step_tbl[work[0xa]](work);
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

extern void (*D_80110378[])();
s32 Obj_map_collide();

typedef struct { s16 x, y, z, pad; } Vec16_801042EC;
typedef struct { s32 x, y, z, pad; } Vec32_801042EC;

typedef struct {
    s32 hit;
    u8 pad4[2];
    u8 flags;
} Ground_801042EC;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[5];
    u8 routine, step;
    u8 padB[9];
    Vec16_801042EC pos;
    Vec32_801042EC fixed;
    Vec16_801042EC prevPos;
    u8 pad34[0x64 - 0x34];
    s8 red, green, blue;
    u8 pad67[0x74 - 0x67];
    u8 unk74;
    u8 pad75[0xAC - 0x75];
    u8 action;
    u8 padAD[0xC4 - 0xAD];
    Ground_801042EC ground;
    u8 padCC[0x15E - 0xCC];
    s16 color;
} Actor_801042EC;

/* Action 5: a jump. Runs the step routine, fades variant 2 away, then moves it
   against the map. Unless bit 0x40 of byte 0xCA is set it also tests the floor: a
   floor 0x10 or more below starts this action if the step routine has just left it,
   and reaching the floor while in it starts the landing step. */
void Actor37_act_jump(Actor_801042EC *actor) {
    Ground_801042EC *ground = &actor->ground;
    s32 y;

    ((void (**)(void *))D_80110378)[actor->step](actor);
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

extern s32 (*D_80110384[])();

/* Action 8 (variant 2): runs the step routine; after a delay it fades the
   colour away. */
void Actor37_act_fade_run(u8 *work) {
    s8 delay;

    D_80110384[work[0xA]]();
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
void Actor3E_main(u8 *obj) {
    Actor3E_mode_tbl[obj[0x8]](obj);
}

M2C_UNK Actor3E_act_rise_set();
s32 rand();
extern u8 Actor3E_body_box[];

/* Gives a random heading, the body box, sight probe and life, puts the actor at height -0x200 and
   starts action 0. */
void Actor3E_init(u8 *actor) {
    s32 life;

    *(s16 *)(actor + 0x158) = 0x200;
    *(s16 *)(actor + 0x15A) = 0x200;
    *(s16 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s16 *)(actor + 0x54) = 0;
    actor[0] |= 2;
    *(s16 *)(actor + 0x56) = (rand() & 0x1F) << 7;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x48) = 0;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x44) = 0;
    *(s16 *)(actor + 0x50) = 0;
    *(s16 *)(actor + 0x4E) = 0;
    *(s16 *)(actor + 0x4C) = 0;
    Obj_model_set(actor, 0);
    Sight_probe_init(actor + 0x348, 9, -0x60);
    *(u8 **)(actor + 0x78) = Actor3E_body_box;
    life = Actor_param_tbl[actor[2]][8];
    *(s16 *)(actor + 0x16) = -0x200;
    actor[0x74] = 1;
    *(s32 *)(actor + 0x358) = 0;
    *(s32 *)(actor + 0x35C) = 0;
    *(s32 *)(actor + 0x368) = 0;
    *(s32 *)(actor + 0x36C) = 0;
    *(s32 *)(actor + 0x370) = 0;
    *(s32 *)(actor + 0x20) = 0xFE000000;
    life <<= 4;
    *(s16 *)(actor + 0xB0) = life;
    *(s16 *)(actor + 0x6E) = life;
    Obj_anim_set(actor, 3, 0);
    actor[8] = 1;
    Actor3E_act_rise_set(actor);
}

void Actor3E_damage_take(u8 *actor);
void Actor3E_map_step(UpdateActor *arg0);
void Actor3E_hit_add(u8 *actor);
extern void (*Actor3E_act_tbl[])();

/* Mode 1: frees the actor when far away (unless byte 6 bit 0x80), else takes damage, looks for the
   player, runs the action, steps the animation and the map test, and adds the hit sphere while alive. */
void Actor3E_play(UpdateActor *actor) {
    UpdateState *state = &actor->state;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    actor->x15E = 0x4210;
    if (*(u32 *)((u8 *)actor + 0x80) > 0x5F5E0F && !(((u8 *)actor)[6] & 0x80)) {
        actor->routine = 2;
        actor->step = 0;
        return;
    }
    Actor3E_damage_take((u8 *)actor);
    *(s32 *)((u8 *)state + 0x10) = Sight_probe_check((s32)state, (s32)actor);
    Actor3E_act_tbl[actor->step](actor);
    if (actor->routine != 2) {
        if (actor->action != actor->prevAction) {
            Obj_anim_set(actor, actor->action, 0);
        } else {
            Obj_anim_step(actor);
        }
        Actor3E_map_step(actor);
        if (*(s16 *)((u8 *)actor + 0x6E) != 0) {
            Actor3E_hit_add((u8 *)actor);
        }
        if (actor->flags & 2) {
            Shadow_queue_obj(actor, 0x40, 0x200, 0);
        }
    }
}

/* Takes the damage of a hit from life. At 0 or less it starts action 4: thrown upward under gravity. */
void Actor3E_damage_take(u8 *actor) {
    s16 health;
    s32 hit;
    s32 damage;

    if (*(s16 *)(actor + 0x6E) != 0) {
        health = *(s16 *)(actor + 0x6E);
        hit = *(s32 *)(actor + 0x368);
        if (hit & 0x38000000) {
            damage = hit & 0xFFFFFF;
            if (damage != 0) {
                *(s16 *)(actor + 0x6E) = health - damage;
                Sound_call2(0xA0, actor + 0x14);
                *(s16 *)(actor + 0x15E) = 0x7FFF;
                if (*(s16 *)(actor + 0x6E) <= 0) {
                    s32 phase = 4;

                    actor[0xAC] = phase;
                    *(s16 *)(actor + 0x46) = -0x280;
                    *(s16 *)(actor + 0x4E) = 0x40;
                    *(s16 *)(actor + 0x6E) = 0;
                    *(s16 *)(actor + 0x44) = 0;
                    actor[0x74] = 1;
                    actor[9] = phase;
                    actor[0xA] = 0;
                }
            }
        }
    }
}

/* Runs the map test and notes the result at 0x35C: bit 1 a wall (flags 0xF00), bit 2 on the floor. */
void Actor3E_map_step(UpdateActor *actor) {
    M2C_FIELD(actor, s32 *, 0x35C) = 0;
    if (Obj_map_collide(actor) & 0xF00) {
        M2C_FIELD(actor, s32 *, 0x35C) = (s32) (M2C_FIELD(actor, s32 *, 0x35C) | 1);
    }
    if ((s8) actor->x74 == 0) {
        M2C_FIELD(actor, s32 *, 0x35C) = (s32) (M2C_FIELD(actor, s32 *, 0x35C) | 2);
    }
}

M2C_UNK Hit_sphere_add(void *, M2C_UNK, M2C_UNK, M2C_UNK, s32, void *, s32, s32, s32);

/* Adds this frame's hit sphere at the actor. Its attack is the word at 0x370, 0 while not attacking. */
void Actor3E_hit_add(u8 *actor) {
    *(s32 *)(actor + 0x368) = 0;
    *(PlaceVec *)(actor + 0x360) = *(PlaceVec *)(actor + 0x14);
    Hit_sphere_add(actor + 0x360, 0x40, 0, 0x8000, actor[1], actor + 0x368,
                  *(s32 *)(actor + 0x370) | 0x04000000, 0, 0);
}

/* When the sight probe found the player, starts action 3 (chase) for 0x3C frames. From action 1 it
   begins with the take-off step; otherwise the attack is put on at once and that step is skipped. */
M2C_UNK Actor3E_chase_try(actor)
u8 *actor;
{
    s32 attack;
    s32 kind;
    u8 **table;
    u8 *probe = actor + 0x348;

    if (*(s32 *)(actor + 0x358) != 0) {
        if (actor[9] == 1) {
            actor[0xAC] = 1;
            *(s16 *)(actor + 0x44) = 0x180;
            *(s16 *)(actor + 0x46) = -0xF0;
            *(s16 *)(actor + 0x4E) = 0;
            Sound_call2(0x158, actor + 0x14);
            actor[0xA] = 0;
        } else {
            *(s16 *)(actor + 0x44) = 0x180;
            kind = actor[2];
            table = Actor_param_tbl;
            *(s16 *)(actor + 0x46) = 0;
            *(s16 *)(actor + 0x4E) = 0;
            attack = table[kind][0xA];
            *(s32 *)(actor + 0x370) = attack;
            actor[0xA] = 1;
        }
        *(s16 *)(probe + 0x30) = 0x3C;
        actor[9] = 3;
    }
}

M2C_UNK Obj_move_by_heading(void *, s16, s16, s16);
void Actor3E_act_wait_set();
void Actor3E_ceiling_clamp();

/* Action 0: moves by its speeds (up and ahead as set) until the animation gives its mark, then waits. */
void Actor3E_act_rise(u8 *actor) {
    Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
    Actor3E_ceiling_clamp(actor);
    if (((s8 *)actor)[0xA7] != 0) {
        Actor3E_act_wait_set(actor);
    }
}

M2C_UNK Actor3E_chase_try();
M2C_UNK Actor3E_act_fly_set();

/* Action 1: turns 0x20 a frame on the spot; in the last 0x40 frames it also looks for the player.
   When the count ends it flies on (action 2). */
void Actor3E_act_wait(void *actor) {
    u16 timer;

    timer = M2C_FIELD(actor, u16 *, 0x376) - 1;
    M2C_FIELD(actor, u16 *, 0x376) = timer;
    if (!(timer & 0xFFFF)) {
        Actor3E_act_fly_set();
        return;
    }
    M2C_FIELD(actor, u16 *, 0x56) = (u16) ((M2C_FIELD(actor, u16 *, 0x56) + 0x20) & 0xFFF);
    if ((u16) M2C_FIELD(actor, u16 *, 0x376) < 0x41U) {
        Actor3E_chase_try();
    }
}

void Actor3E_fly_start(u8 *actor);
M2C_UNK Actor3E_hover_clamp(void *);
void Actor3E_act_fly_cruise();

/* Action 2: moves ahead; step 0 is the take-off, then it cruises. */
void Actor3E_act_fly(u8 *actor) {
    Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
    Actor3E_hover_clamp(actor);
    if (actor[0xA] == 0) {
        Actor3E_fly_start(actor);
    } else {
        Actor3E_act_fly_cruise(actor);
    }
}

/* Step 0 of actions 2 and 3: the vertical speed turns downward at animation pose 9; at the mark it
   levels off with animation 2, goes to step 1 and, in action 3, puts the attack on. */
void Actor3E_fly_start(u8 *actor) {
    if (((s8 *)actor)[0xA7] != 0) {
        actor[0xAC] = 2;
        if (actor[9] == 3) {
            *(s32 *)(actor + 0x370) = Actor_param_tbl[actor[2]][0xA];
        }
        *(s16 *)(actor + 0x46) = 0;
        actor[0xA]++;
    } else if (actor[0xA4] == 9) {
        *(s16 *)(actor + 0x46) = 0xF0;
    }
}

M2C_UNK Actor3E_chase_try();
M2C_UNK Actor3E_act_rise_set();

/* Step 1 of action 2: a wall or the end of the count goes back to action 0, else it looks for the player. */
void Actor3E_act_fly_cruise(void *actor) {
    u16 timer;

    if ((M2C_FIELD(actor, s32 *, 0x35C) & 1) || (timer = M2C_FIELD(actor, u16 *, 0x378) - 1, M2C_FIELD(actor, u16 *, 0x378) = timer, ((timer & 0xFFFF) == 0))) {
        Actor3E_act_rise_set();
        return;
    }
    Actor3E_chase_try();
}

M2C_UNK Obj_move_by_heading(void *, s16, s16, s16);
s32 Vec_turn_step(s32, M2C_UNK *, s16, M2C_UNK);
void Actor3E_fly_start(u8 *actor);
M2C_UNK Actor3E_act_chase_cruise(void *);
M2C_UNK Actor3E_hover_clamp(void *);
extern M2C_UNK Player_pos;

/* Action 3, chase: turns toward the player by up to 0x60 a frame and moves; step 0 is the take-off. */
void Actor3E_act_chase(void *actor) {
    M2C_FIELD(actor, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(actor, s16 *, 0x56) + Vec_turn_step(actor + 0x14, &Player_pos, M2C_FIELD(actor, s16 *, 0x56), 0x60)) & 0xFFF);
    Obj_move_by_heading(actor, M2C_FIELD(actor, s16 *, 0x44), M2C_FIELD(actor, s16 *, 0x46), M2C_FIELD(actor, s16 *, 0x48));
    Actor3E_hover_clamp(actor);
    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        Actor3E_fly_start(actor);
        return;
    }
    Actor3E_act_chase_cruise(actor);
}

/* Step 1 of the chase: a wall, hit bits 0x2000000 or 0x4000000 or the end of the count takes the
   attack off and goes back to action 0. */
M2C_UNK Actor3E_act_chase_cruise(void *actor) {
    s32 stop = *(s32 *)((u8 *)actor + 0x35C) & 1;
    s32 hit = *(s32 *)((u8 *)actor + 0x368);

    if (hit & 0x02000000) {
        stop = 1;
    }
    if (hit & 0x04000000) {
        stop = 1;
    }
    if (--*(u16 *)((u8 *)actor + 0x378) == 0) {
        stop = 1;
    }
    if (stop) {
        *(s32 *)((u8 *)actor + 0x370) = 0;
        Actor3E_act_rise_set(actor);
    }
}

u8 *Effect_alloc();
void Obj_drops_spawn();

/* Action 4, dying: moves under gravity; on a wall or floor it makes a blast, throws out its pickups and
   goes to mode 2. */
void Actor3E_act_die(u8 *actor) {
    u8 *effect;

    if (*(s32 *)(actor + 0x35C) != 0) {
        effect = Effect_alloc();
        if (effect != 0) {
            effect[0] = 5;
            effect[2] = 0x80;
            effect[3] = 0;
            *(PlaceVec *)(effect + 0x38) = *(PlaceVec *)(actor + 0x14);
        }
        Obj_drops_spawn(actor, actor + 0x14);
        actor[8] = 2;
        actor[9] = 0;
        actor[0xA] = 0;
    } else {
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
        *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
    }
}

extern u16 Actor3E_fly_speed_tbl[];

/* Starts action 0 with animation 3, moving ahead and up, and picks at random how fast the next flight
   (action 2) goes. */
M2C_UNK Actor3E_act_rise_set(actor)
u8 *actor;
{
    actor[0xAC] = 3;
    *(s16 *)(actor + 0x44) = 0x100;
    *(s16 *)(actor + 0x46) = -0xF0;
    *(s16 *)(actor + 0x4E) = 0;
    *(u16 *)(actor + 0x374) = Actor3E_fly_speed_tbl[rand() & 3];
    actor[9] = 0;
    actor[0xA] = 0;
}

/* Starts action 1: a 0x80 frame wait with animation 0. */
void Actor3E_act_wait_set(void *actor) {
    M2C_FIELD(actor, s16 *, 0x376) = 0x80;
    M2C_FIELD(actor, s8 *, 0xAC) = 0;
    M2C_FIELD(actor, s8 *, 9) = 1;
    M2C_FIELD(actor, s8 *, 0xA) = 0;
}

/* Starts action 2: flies for 0x3C frames at the speed picked earlier. */
M2C_UNK Actor3E_act_fly_set(actor)
u8 *actor;
{
    s32 speed = *(u16 *)(actor + 0x374);

    actor[0xAC] = 1;
    *(s16 *)(actor + 0x46) = -0xF0;
    *(s16 *)(actor + 0x378) = 0x3C;
    *(s16 *)(actor + 0x4E) = 0;
    actor[9] = 2;
    actor[0xA] = 0;
    *(s16 *)(actor + 0x44) = speed;
}

/* Keeps the actor from going higher than -0x32C (up is negative). */
void Actor3E_ceiling_clamp(void *actor) {
    if (M2C_FIELD(actor, s16 *, 0x16) < -0x32C) {
        M2C_FIELD(actor, s16 *, 0x16) = -0x32C;
        M2C_FIELD(actor, s32 *, 0x20) = 0xFCD40000;
        M2C_FIELD(actor, s16 *, 0x46) = 0;
    }
}

/* Keeps the actor from going lower than -0x200 (up is negative). */
M2C_UNK Actor3E_hover_clamp(void *obj) {
    u8 *actor = obj;

    if (*(s16 *)(actor + 0x16) >= -0x1FF) {
        *(s16 *)(actor + 0x16) = -0x200;
        *(s32 *)(actor + 0x20) = 0xFE000000;
        *(s16 *)(actor + 0x46) = 0;
    }
}

M2C_UNK Actor_free();
extern u16 Actor3E_live_count;

/* Mode 2: takes one from the count of these actors and frees this one. */
void Actor3E_free(void) {
    Actor3E_live_count -= 1;
    Actor_free();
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

/* Mode 2: gives the shot's slot back. */
void Shot0D_free(void) {
    Shot_free();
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

/* Entry: runs the mode routine. */
void Shot13_main(u8 *obj) {
    Shot13_mode_tbl[obj[0x8]](obj);
}

M2C_UNK Shot13_act_pick(u8 *);
extern u8 Shot13_body_box[];

/* Mode 0: clears pitch, roll, velocity, gravity and hit words, sets the model, sight probe and map
   collision box, enters mode 1 and picks the first action (which also runs one frame). */
void Shot13_init(u8 *actor) {
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x48) = 0;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x44) = 0;
    *(s16 *)(actor + 0x50) = 0;
    *(s16 *)(actor + 0x4E) = 0;
    *(s16 *)(actor + 0x4C) = 0;
    actor[0] |= 6;
    Obj_model_set(actor, 0);
    Sight_probe_init(actor + 0xD8, 9, -0x60);
    *(u8 **)(actor + 0x78) = Shot13_body_box;
    actor[0x74] = 0;
    actor[0xCC] = 0;
    *(s32 *)(actor + 0xE8) = 0;
    *(s32 *)(actor + 0xEC) = 0;
    *(s32 *)(actor + 0xF8) = 0;
    *(s32 *)(actor + 0xFC) = 0;
    *(s16 *)(actor + 0x108) = 0;
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
    Shot13_act_pick(actor);
}

#include "stage_w5_vec.h"
extern void (*Shot13_act_tbl[])(u8 *);
extern u16 Shot13_bob_tbl[];
M2C_UNK Shot13_die_try();
M2C_UNK Shot13_map_step();
M2C_UNK Shot13_hit_add();

/* Mode 1: checks for a hit taken, looks for the player, runs the action, then unless removed builds
   the drawn matrix (at 1/8 scale, with a bobbing height), settles against the map and adds its hit sphere
   (not while dying). */
void Shot13_play(u8 *actor) {
    s32 scale[3];

    *(W5Vec16 *)(actor + 0x2C) = *(W5Vec16 *)(actor + 0x14);
    *(W5Vec32 *)(actor + 0x34) = *(W5Vec32 *)(actor + 0x1C);
    *(W5Vec16 *)(actor + 0x5C) = *(W5Vec16 *)(actor + 0x54);
    *(s32 *)(actor + 0xB4) = 0x808080;
    actor[0x75] = actor[0x74];
    Shot13_die_try(actor);
    *(s32 *)(actor + 0xE8) = Sight_probe_check(actor + 0xD8, (UpdateActor *)actor);
    Shot13_act_tbl[actor[9]](actor);
    if (actor[8] != 2) {
        *(W5Vec16 *)(actor + 0xAC) = *(W5Vec16 *)(actor + 0x14);
        *(u16 *)(actor + 0xAE) += Shot13_bob_tbl[actor[0xCC]++];
        actor[0xCC] &= 0x1F;
        RotMatrixYXZ(actor + 0x54, actor + 0x8C);
        scale[0] = 0x200;
        scale[1] = 0x200;
        scale[2] = 0x200;
        ScaleMatrix(actor + 0x8C, scale);
        Shot13_map_step(actor);
        if (actor[9] != 6) {
            Shot13_hit_add(actor);
        }
        if (actor[0] & 2) {
            Shadow_queue_obj((UpdateActor *)actor, 0x28, 0x200, 0);
        }
    }
}

extern u16 Shot13_time_tbl[];

/* Picks the next idle action at random and runs a frame: 14 in 16 it walks, turning one way or
   the other, else it waits (action 2). The frame count comes from a table of eight. When an action
   calls this, play runs inside play, so the bob, map and hit sphere steps are done twice that frame. */
M2C_UNK Shot13_act_pick(u8 *actor) {
    if ((rand() & 0xF) < 0xE) {
        actor[0xCD] = rand() & 1;
        *(s16 *)(actor + 0x44) = 0x64;
        *(s16 *)(actor + 0x46) = 0;
        *(s16 *)(actor + 0x4E) = 0;
        *(u16 *)(actor + 0xCE) = Shot13_time_tbl[rand() & 7];
        actor[9] = 0;
    } else {
        *(u16 *)(actor + 0xD0) = Shot13_time_tbl[rand() & 7];
        actor[9] = 2;
    }
    actor[0xA] = 0;
    Shot13_play(actor);
}

/* If the sight probe found the player, starts the chase (action 4): faster speed, pitch rocking
   and a limit of 90 frames. */
void Shot13_chase_try(void *actor) {
    if (M2C_FIELD(actor, s32 *, 0xE8) != 0) {
        M2C_FIELD(actor, s16 *, 0x54) = 0x40;
        M2C_FIELD(actor, s16 *, 0x44) = 0xC8;
        M2C_FIELD(actor, s16 *, 0x10A) = 0x20;
        M2C_FIELD(actor, s16 *, 0xD2) = 0x5A;
        M2C_FIELD(actor, s16 *, 0x46) = 0;
        M2C_FIELD(actor, s16 *, 0x4E) = 0;
        M2C_FIELD(actor, s8 *, 9) = 4;
        M2C_FIELD(actor, s8 *, 0xA) = 0;
    }
}

/* Unless already dying: on a hit (bits 0x38000000 of the hit word) knocks the actor up and away
   from the source, turns its attack off and starts action 6, the death, with 8 frames to run. */
M2C_UNK Shot13_die_try(actor)
    u8 *actor;
{
    u8 *state = actor + 0xCC;
    s32 side;

    if (actor[9] != 6 && (*(s32 *)(actor + 0xF8) & 0x38000000)) {
        *(s16 *)(actor + 0x108) = 0;
        side = Hit_side_calc(actor + 0x14, actor + 0x100, *(s16 *)(actor + 0x56), 0);
        if (side & 0xFFFF0000) {
            *(s16 *)(actor + 0x56) = (side + 0x800) & 0xFFF;
        } else {
            *(s16 *)(actor + 0x56) = side;
        }
        *(s16 *)(actor + 0x44) = 0x80;
        *(s16 *)(actor + 0x46) = -0x300;
        *(s16 *)(actor + 0x4E) = 0x80;
        *(s16 *)(state + 8) = 8;
        actor[0x74] = 1;
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
        actor[9] = 6;
        actor[0xA] = 0;
        *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
    }
}

/* Collides with the map with the pitch zeroed. Result bits at 0xEC: 1 a wall was hit; 4 the floor
   height changed while on the ground, so the step is undone; 2 the floor was looked up (not airborne). */
M2C_UNK Shot13_map_step(UpdateActor *actor) {
    u8 *state = (u8 *)actor + 0xCC;
    u16 pitch = M2C_FIELD(actor, u16 *, 0x54);
    s32 floorY;

    M2C_FIELD(actor, s16 *, 0x54) = 0;
    M2C_FIELD(actor, s32 *, 0xEC) = 0;
    if (Obj_map_collide(actor) & 0xF00) {
        M2C_FIELD(actor, s32 *, 0xEC) |= 1;
    }
    if ((s8)actor->x74 == 0) {
        floorY = Obj_ground_height_get((u8 *)actor);
        if (floorY != actor->prevPos.y) {
            if ((s8)actor->pad75[0] == 0) {
                actor->pos = actor->prevPos;
                actor->fixed = actor->prevFixed;
                M2C_FIELD(actor, s32 *, 0xEC) |= 4;
            }
        } else {
            actor->pos.y = floorY;
            M2C_FIELD(actor, s32 *, 0x38) = floorY << 16;
        }
        M2C_FIELD(state, s32 *, 0x20) |= 2;
    }
    M2C_FIELD(actor, u16 *, 0x54) = pitch;
}

/* Draws the glow slightly above the actor. */
#include "stage_vec_801162ec.h"

/* Adds this frame's hit sphere 0x28 above the actor, carrying the attack held at 0x108; hits
   taken are written to the word at 0xF8. */
M2C_UNK Shot13_hit_add(u8 *actor) {
    *(s32 *)(actor + 0xF8) = 0;
    *(StageVec801162EC *)(actor + 0xF0) = *(StageVec801162EC *)(actor + 0x14);
    *(s16 *)(actor + 0xF2) -= 0x28;
    Hit_sphere_add(actor + 0xF0, 0x28, 0, 0x8000, actor[1], (s32 *)(actor + 0xF8),
                  *(u16 *)(actor + 0x108) | 0x4080000, 0x800000, 0);
}

void Shot13_act_walk_tilt(u8 *work);
void Shot13_act_walk_go(u8 *work);

/* Runs one routine while the object's step (byte 0xA) is 0 and another one after it. */
void Shot13_act_walk(u8 *work) {
    if (work[0xA] == 0) {
        Shot13_act_walk_tilt(work);
    } else {
        Shot13_act_walk_go(work);
    }
}

/* Walk step 0: raises the pitch by 0x20 a frame until it is 0xC0, then goes to the next step. */
void Shot13_act_walk_tilt(u8 *actor) {
    s16 pitch;

    pitch = M2C_FIELD(actor, s16 *, 0x54);
    if (pitch == 0xC0) {
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
        return;
    }
    M2C_FIELD(actor, s16 *, 0x54) = (s16) (pitch + 0x20);
}

/* Walk step 1: unless a wall or ledge takes over, moves forward, turning by 0x40 on some frames,
   and starts the chase if the player is seen. Picks a new action when the frame count runs out. */
void Shot13_act_walk_go(u8 *actor) {
    if (Shot13_obstacle_try(actor) == 0) {
        if (--*(u16 *)(actor + 0xCE) == 0) {
            Shot13_act_pick(actor);
            return;
        }
        if ((rand() & 0xF) >= 10) {
            if (*(s8 *)(actor + 0xCD) != 0) {
                *(u16 *)(actor + 0x56) += 0x40;
            } else {
                *(u16 *)(actor + 0x56) -= 0x40;
            }
            *(u16 *)(actor + 0x56) &= 0xFFF;
        }
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
        Shot13_chase_try(actor);
    }
}

extern void Shot13_turn_back_set(u8 *);
extern void Shot13_attack_jump_set(u8 *);

/* Acts on the map result: a wall turns the actor back (returns 1), a change of floor height makes
   it leap (returns -1); otherwise returns 0. */
s32 Shot13_obstacle_try(u8 *actor) {
    if (*(s32 *)(actor + 0xEC) & 1) {
        Shot13_turn_back_set(actor);
        return 1;
    }
    if (*(s32 *)(actor + 0xEC) & 4) {
        Shot13_attack_jump_set(actor);
        return -1;
    }
    return 0;
}

#include "stage_back_8011650c.h"

/* Starts action 1, turning to the opposite heading. Also copies back the position from the start of
   the frame, which changes nothing here: the actor has not moved yet when an action calls this. */
void Shot13_turn_back_set(u8 *arg) {
    Actor_8011650C *actor = (Actor_8011650C *)arg;

    actor->pos = actor->prevPos;
    actor->fixed = actor->prevFixed;
    actor->step = 1;
    actor->state = 0;
    actor->heading = (actor->angle + 0x800) & 0xFFF;
}

extern u8 **Shot_param_tbl;

/* Starts the leap attack (action 5): plays sound 0x15C, throws the actor forward and up and
   takes its attack from byte 0xA of the shot kind's parameter row. */
void Shot13_attack_jump_set(u8 *actor) {
    u8 attack;

    *(s16 *)(actor + 0x44) = 0x180;
    *(s16 *)(actor + 0x46) = -0x200;
    *(s16 *)(actor + 0x4E) = 0x50;
    *(s16 *)(actor + 0x54) = 0xE80;
    Sound_call2(0x15C, actor + 0x14);
    actor[0x74] = 1;
    Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
    *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
    attack = Shot_param_tbl[actor[2]][0xA];
    actor[9] = 5;
    actor[0xA] = 0;
    *(s16 *)(actor + 0x108) = attack;
}

/* Action 1, turn: brings the pitch back to 0 and turns 0x40 a frame to the heading wanted at 0xD6,
   then picks a new action. */
void Shot13_act_turn(u8 *actor) {
    s16 *state = (s16 *)(actor + 0xCC);

    if (*(s16 *)(actor + 0x56) == *(s16 *)(actor + 0xD6)) {
        Shot13_act_pick(actor);
    } else {
        if (*(s16 *)(actor + 0x54) != 0) {
            if (*(s16 *)(actor + 0x54) < 0x800) {
                *(s16 *)(actor + 0x54) = *(s16 *)(actor + 0x54) - 0x20;
            } else {
                *(s16 *)(actor + 0x54) = *(s16 *)(actor + 0x54) + 0x20;
            }
            *(u16 *)(actor + 0x54) &= 0xFFF;
        }
        if (state[5] < *(s16 *)(actor + 0x56)) {
            *(s16 *)(actor + 0x56) = *(s16 *)(actor + 0x56) - 0x40;
        } else {
            *(s16 *)(actor + 0x56) = *(s16 *)(actor + 0x56) + 0x40;
        }
        *(u16 *)(actor + 0x56) &= 0xFFF;
    }
}

/* Actions 2 and 3, wait: levels the pitch and counts down, then picks a new action. Only action 2
   starts a chase when the player is seen. */
void Shot13_act_wait(u8 *actor)
{
    u8 *state = actor + 0xCC;

    if (*(s16 *)(actor + 0x54) != 0) {
        if (*(s16 *)(actor + 0x54) < 0x800) {
            *(s16 *)(actor + 0x54) -= 0x20;
        } else {
            *(s16 *)(actor + 0x54) += 0x20;
        }
        *(u16 *)(actor + 0x54) &= 0xFFF;
    }
    if (*(u16 *)(state + 4) == 0) {
        Shot13_act_pick(actor);
    } else {
        (*(u16 *)(state + 4))--;
        if (actor[9] == 2) {
            Shot13_chase_try(actor);
        }
    }
}

void Shot13_act_chase_turn(u8 *work);
void Shot13_act_chase_walk(u8 *work);

/* Runs one routine while the object's step (byte 0xA) is 0 and another one after it. */
void Shot13_act_chase(u8 *work) {
    if (work[0xA] == 0) {
        Shot13_act_chase_turn(work);
    } else {
        Shot13_act_chase_walk(work);
    }
}

extern s32 Player_pos;

/* Chase step 0: turns toward the player by 0x80 a frame (the last turn can be nearly twice that);
   goes to the next step once no turn is left. */
void Shot13_act_chase_turn(u8 *actor) {
    s16 turn;

    turn = Vec_turn_step(actor + 0x14, &Player_pos, M2C_FIELD(actor, s16 *, 0x56), 0x80);
    if ((turn << 0x10) != 0) {
        M2C_FIELD(actor, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(actor, s16 *, 0x56) + turn) & 0xFFF);
        return;
    }
    M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
}

/* Chase step 1: swings the pitch between 0x40 and 0x180 and runs straight on; leaps when the player is
   within 200 and it is heading near them. Stops for 30 frames (action 3) when the time is up, or when
   it is not heading near the player and is more than 500 away. */
void Shot13_act_chase_walk(u8 *actor) {
    u8 *player = (u8 *)&Player_work;
    s32 Shot13_obstacle_try(u8 *actor);
    void Shot13_attack_jump_set(u8 *actor);

    if (Shot13_obstacle_try(actor) != 0) {
        return;
    }
    *(s16 *)(actor + 0x54) += *(u16 *)(actor + 0x10A);
    if (*(s16 *)(actor + 0x54) == 0x40) {
        *(s16 *)(actor + 0x10A) = 0x20;
    }
    if (*(s16 *)(actor + 0x54) == 0x180) {
        *(s16 *)(actor + 0x10A) = -0x20;
    }
    if (*(u16 *)(actor + 0xD2) != 0) {
        (*(u16 *)(actor + 0xD2))--;
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
        if (Vec_facing_check_fixed(actor + 0x1C, *(s16 *)(actor + 0x56), 0x400, player + 0x1C, Player_heading, 0x800) != 0) {
            if (*(u32 *)(actor + 0x80) <= 0x9C40) {
                Shot13_attack_jump_set(actor);
            }
            return;
        }
        if (*(u32 *)(actor + 0x80) <= 0x3D08F) {
            return;
        }
    }
    *(s16 *)(actor + 0xD0) = 0x1E;
    actor[9] = 3;
    actor[0xA] = 0;
}

void Shot13_act_attack_jump_fly(u8 *work);
void Shot13_act_attack_jump_back(u8 *work);

/* Runs one routine while the object's step (byte 0xA) is 0 and another one after it. */
void Shot13_act_attack_jump(u8 *work) {
    if (work[0xA] == 0) {
        Shot13_act_attack_jump_fly(work);
    } else {
        Shot13_act_attack_jump_back(work);
    }
}

/* Leap step 0: flies under gravity (stopping forward at a wall). On touching the player (hit bit
   0x2000000, carried by the hit spheres of the player and of the player's shield weapon) it
   reverses heading and turns the attack off; on landing it waits 30 frames (action 3). */
void Shot13_act_attack_jump_fly(u8 *actor) {
    if (*(s32 *)(actor + 0xEC) & 1) {
        *(s16 *)(actor + 0x44) = 0;
    }
    if (*(s8 *)(actor + 0x74) == 0) {
        *(s16 *)(actor + 0xD0) = 0x1E;
        *(s16 *)(actor + 0x108) = 0;
        actor[9] = 3;
        actor[0xA] = 0;
    } else if (*(s32 *)(actor + 0xF8) & 0x2000000) {
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + 0x800) & 0xFFF;
        actor[0xA]++;
        *(s16 *)(actor + 0x108) = 0;
    } else {
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
        *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
    }
}

/* Leap step 1: flies on in the reversed heading (stopping forward at a wall) until it lands, then
   waits 30 frames (action 3). */
void Shot13_act_attack_jump_back(u8 *actor) {
    if (M2C_FIELD(actor, s32 *, 0xEC) & 1) {
        M2C_FIELD(actor, s16 *, 0x44) = 0;
    }
    if (M2C_FIELD(actor, s8 *, 0x74) == 0) {
        M2C_FIELD(actor, s16 *, 0xD0) = 0x1E;
        M2C_FIELD(actor, s8 *, 9) = 3;
        M2C_FIELD(actor, s8 *, 0xA) = 0;
        return;
    }
    Obj_move_by_heading(actor, (s32) M2C_FIELD(actor, s16 *, 0x44), (s32) M2C_FIELD(actor, s16 *, 0x46), (s32) M2C_FIELD(actor, s16 *, 0x48));
    M2C_FIELD(actor, s16 *, 0x46) = (s16) ((u16) M2C_FIELD(actor, s16 *, 0x46) + M2C_FIELD(actor, u16 *, 0x4E));
}

#include "stage_w3_pos8.h"

/* Action 6, death: tumbles until 8 frames pass, it hits a wall or it lands; then spawns a blast
   (effect kind 0x80), drops its pickups and goes to mode 2. */
void Shot13_act_die(u8 *actor) {
    u16 timer;
    s32 over;
    u8 *effect;

    timer = *(u16 *)(actor + 0xD4) - 1;
    over = timer == 0;
    *(u16 *)(actor + 0x54) = (*(u16 *)(actor + 0x54) + 0x200) & 0xFFF;
    *(u16 *)(actor + 0xD4) = timer;
    if (*(s32 *)(actor + 0xEC) & 1) {
        over = 1;
    }
    if (*(s8 *)(actor + 0x74) == 0) {
        over = 1;
    }
    if (over) {
        effect = (u8 *)Effect_alloc();
        if (effect != 0) {
            effect[0] = 5;
            effect[2] = 0x80;
            effect[3] = 0;
            *(W3Pos8 *)(effect + 0x38) = *(W3Pos8 *)(actor + 0x14);
        }
        Obj_drops_spawn(actor, actor + 0x14);
        actor[8] = 2;
        actor[9] = 0;
        actor[0xA] = 0;
    } else {
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
        *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
    }
}

/* Mode 2: gives the shot's slot back. */
void Shot13_free(void) {
    Shot_free();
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

void Vec_fixed_to_short(void *, void *);
s32 rsin(s32);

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

s32 Vec_move_by_heading(void *, void *, s32, s16, s32, s32);
void Angle_wall_reflect();

typedef struct { s16 x, y, z, pad; } Vec16_8010714C;
typedef struct { s32 x, y, z, pad; } Vec32_8010714C;

typedef struct {
    u8 pad0[0x14];
    Vec16_8010714C pos;
    Vec32_8010714C fixed;
} Player_8010714C;

typedef struct {
    u8 pad0[0x10];
    s16 phase, base, rise, top;
} Work_8010714C;

typedef struct {
    u8 pad0[9];
    u8 routine;
    u8 padA[0xA];
    Vec16_8010714C pos;
    Vec32_8010714C fixed;
    u8 pad2C[0x18];
    s16 speed, climb;
    u8 pad48[0xE];
    s16 angle;
    u8 pad58[0xE];
    s16 heading;
    u8 pad68[0xCC - 0x68];
    Work_8010714C work;
} Actor_8010714C;

#define ABS_8010714C(x) ((x) < 0 ? -(x) : (x))

/* Chasing: bobs, climbs or sinks toward the player's height, turns toward the player by 0x20 a
   frame and speeds up to 160. It follows the floor in steps of 10 and turns away from walls; back to
   action 0 when it loses sight. `here` is never read, and the step variable and the order of the
   limit test are there for the match. */
void Shot1A_act_chase(Actor_8010714C *actor) {
    Vec16_8010714C here;
    s32 unused[4];
    Work_8010714C *work = &actor->work;
    Player_8010714C *player = (Player_8010714C *)&Player_work;
    Vec16_8010714C *pos;
    s32 hit;
    s32 step;
    s16 ground, d;

    if (((s32 (*)(void *))Shot1A_lost_check)(actor) != 0) {
        actor->routine = 0;
    }
    actor->work.phase += 0x22;
    actor->fixed.y = (actor->work.base + actor->work.rise) << 16;
    if (((Player_8010714C *)&Player_work)->fixed.y - actor->fixed.y < 0) {
        step = -5;
    } else {
        step = 5;
    }
    actor->climb += step;
    if (ABS_8010714C(actor->climb) > 0xA0) {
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
            if (ABS_8010714C(d) > 0xA) {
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
#undef ABS_8010714C

#include "stage_st03_vec.h"

s32 Vec_move_by_heading(void *, void *, s32, s16, s32, s32);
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
M2C_UNK Hit_sphere_add(void *, M2C_UNK, M2C_UNK, M2C_UNK, s32, void *, s32, s32, s32);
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

/* Mode 2: gives the shot's slot back. */
void Shot1A_free(void) {
    Shot_free();
}

void RotMatrix(void *, void *);
M2C_UNK ScaleMatrix(s32, M2C_UNK *);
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

extern void (*Shot1B_mode_tbl[])(u8 *);

/* Keeps the last position and angles, then runs the mode. The angle compare here follows the copy and
   so never finds a difference. */
void Shot1B_main(u8 *actor) {
    *(PlaceVec *)(actor + 0x2C) = *(PlaceVec *)(actor + 0x14);
    *(PlaceBlock *)(actor + 0x34) = *(PlaceBlock *)(actor + 0x1C);
    *(PlaceVec *)(actor + 0x5C) = *(PlaceVec *)(actor + 0x54);
    actor[0xD] = actor[0xC];
    if (*(s16 *)(actor + 0x54) != *(s16 *)(actor + 0x5C)) {
        actor[0xC] = 1;
    }
    Shot1B_mode_tbl[actor[8]](actor);
}

void RotMatrixYXZ(void *, void *);
M2C_UNK ScaleMatrix(s32, M2C_UNK *);
extern u8 **Shot_param_tbl;

/* Sets up a model at full size, with attack and life from the shot parameter row, and goes to mode 1. */
void Shot1B_init(u8 *actor) {
    s32 scale[4];
    u8 *matrix;
    u8 **table;
    s32 kind;

    *(PlaceVec *)(actor + 0xAC) = *(PlaceVec *)(actor + 0x14);
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    actor[0] |= 6;
    Obj_model_set(actor, 0);
    matrix = actor + 0x8C;
    RotMatrixYXZ(actor + 0x54, matrix);
    scale[0] = 0x1000;
    scale[1] = 0x1000;
    scale[2] = 0x1000;
    ScaleMatrix((s32)matrix, (M2C_UNK *)scale);
    actor[8] = 1;
    *(s32 *)(actor + 0xB4) = 0x808080;
    kind = actor[2];
    table = Shot_param_tbl;
    *(s32 *)(actor + 0x78) = 0;
    actor[0x73] = table[kind][0xA];
    *(s16 *)(actor + 0x6E) = Shot_param_tbl[actor[2]][8];
    *(s32 *)(actor + 0xD4) = 0;
}

/* While story flag 0x60F is set it turns in pitch. Adds three attack spheres in a row along Z. */
void Shot1B_play(u8 *actor) {
    s32 scale[4];
    u8 *matrix;
    PlaceVec *point = (PlaceVec *)(actor + 0xCC);

    if (Sce_flag_test(0x60F)) {
        *(u16 *)(actor + 0x54) = (*(u16 *)(actor + 0x54) + 0x1E) & 0xFFF;
    }
    matrix = actor + 0x8C;
    RotMatrixYXZ(actor + 0x54, matrix);
    scale[0] = 0x1000;
    scale[1] = 0x1000;
    scale[2] = 0x1000;
    ScaleMatrix((s32)matrix, (M2C_UNK *)scale);
    *(PlaceVec *)(actor + 0xAC) = *(PlaceVec *)(actor + 0x14);
    *point = *(PlaceVec *)(actor + 0x14);
    Hit_sphere_add(point, 0x78, 0, 0x8000, actor[1], actor + 0xD4,
                  ((s8 *)actor)[0x73] | 0x05000000, 0, 0x80);
    *point = *(PlaceVec *)(actor + 0x14);
    point->z += 0xB4;
    Hit_sphere_add(point, 0x78, 0, 0x8000, actor[1], actor + 0xD4,
                  ((s8 *)actor)[0x73] | 0x05000000, 0, 0x80);
    *point = *(PlaceVec *)(actor + 0x14);
    point->z -= 0xB4;
    Hit_sphere_add(point, 0x78, 0, 0x8000, actor[1], actor + 0xD4,
                  ((s8 *)actor)[0x73] | 0x05000000, 0, 0x80);
    *(s32 *)(actor + 0xD4) = 0;
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Shot1B_mode2 alone has 144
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

/* Mode 2: gives the actor's slot back. */
void Shot1B_mode2(void) {
    Actor_free();
}

extern void (*Shot1C_variant_tbl[])(u8 *);

/* Entry of shot kind 0x1C: keeps last frame's position, runs the routine for the variant
   (byte 3; several variants have an empty one) and clears the hit word at 0xD4. */
void Shot1C_main(u8 *actor) {
    *(PlaceVec *)(actor + 0x2C) = *(PlaceVec *)(actor + 0x14);
    *(PlaceBlock *)(actor + 0x34) = *(PlaceBlock *)(actor + 0x1C);
    Shot1C_variant_tbl[actor[3]](actor);
    *(s32 *)(actor + 0xD4) = 0;
}

/* Does nothing. */
void func_80107C40(void) {
}

/* Does nothing. */
void func_80107C48(void) {
}

/* Does nothing. */
void func_80107C50(void) {
}

/* Entry: runs the mode routine. */
void Shot1C_topple_main(u8 *obj) {
    Shot1C_topple_mode_tbl[obj[0x8]](obj);
}

s32 Map_area_cell_get();
void Map_block_model_set();

/* First frame of a shot that can be knocked over: sets it up with 1 life and hit spheres on,
   and gives the map block at one of two fixed spots (by heading 0 or not) a model. */
void Shot1C_topple_init(u8 *actor) {
    s32 scale[4];
    s16 spot[4];
    u8 *matrix;
    u8 *work;
    s32 heading;

    *(PlaceVec *)(actor + 0xAC) = *(PlaceVec *)(actor + 0x14);
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    actor[0] |= 6;
    Obj_model_set(actor, (s32)(actor + 3));
    matrix = actor + 0x8C;
    RotMatrixYXZ(actor + 0x54, matrix);
    scale[0] = 0x1000;
    scale[1] = 0x1000;
    scale[2] = 0x1000;
    ScaleMatrix((s32)matrix, (M2C_UNK *)scale);
    *(s32 *)(actor + 0xB4) = 0x808080;
    actor[8] = 1;
    *(s16 *)(actor + 0x6E) = 1;
    heading = *(s16 *)(actor + 0x56);
    *(s32 *)(actor + 0x78) = 0;
    actor[0xFB] = 1;
    work = actor + 0xCC;
    if (heading == 0) {
        spot[0] = -0xB00;
        spot[1] = -0x181;
        spot[2] = -0xD00;
        Map_block_model_set(Map_area_cell_get(1, spot), 0x31802);
    } else {
        spot[0] = -0x1B00;
        spot[1] = -0x181;
        spot[2] = -0x1100;
        Map_block_model_set(Map_area_cell_get(1, spot), 0x31702);
    }
    *(s32 *)(work + 8) = 0;
}

extern void (*Shot1C_topple_act_tbl[])(void *);

typedef struct {
    s16 x, y, z, pad6;
    s32 hit;
    u8 padC[4];
    s16 hitPos[4];
    u8 pad18[0x28 - 0x18];
    s16 timer;
    u8 pad2A[4];
    u8 swing;
    u8 lit;
} SwingWork_80107DE0;
typedef struct {
    u8 x0, slot;
    u8 pad2[7];
    u8 step, stage;
    u8 padB[0x14 - 0xB];
    ActorVector pos;
    u8 pad1C[0x4C - 0x1C];
    s16 speed;
    u8 pad4E[6];
    ActorVector rot, prevRot;
    u8 pad64[0x6E - 0x64];
    s16 life;
    u8 pad70[0x8C - 0x70];
    s16 matrix[0x10];
    ActorVector place;
    u8 padB4[0xCC - 0xB4];
    SwingWork_80107DE0 work;
} SwingActor_80107DE0;
typedef struct {
    s32 x, y, z, pad;
} Scale_80107DE0;

/* One frame of a shot that can be knocked over. A hit from the front with the 0x20000000 bit
   starts the fall at once; other front damage takes life and starts the fall at 0, or else a
   rocking swing. Then runs the action, draws, and adds two hit spheres while byte 0xFB is set.
   With the 1 life the first frame gives, any front damage fells it, so no rocking is seen. */
void Shot1C_topple_play(SwingActor_80107DE0 *actor) {
    SwingWork_80107DE0 *work = &actor->work;
    Scale_80107DE0 scale;
    s32 damage;

    if (!(work->hit & 0x20000000)) {
        damage = work->hit & 0xFFFFFF;
        if (damage != 0) {
            Sound_call2(0xA0, &actor->pos);
            if ((u32)Hit_side_calc(&actor->pos, work->hitPos, actor->rot.y, 0) >> 16 == 0) {
                actor->life -= damage;
                if (actor->life <= 0) {
                    actor->step = 1;
                    actor->speed = 0;
                } else {
                    if (actor->step == 2) {
                        if (actor->rot.x > actor->prevRot.x && actor->prevRot.x >= 0x1000) {
                            actor->speed += 5;
                            work->timer = 0;
                            actor->stage = 1;
                        } else {
                            work->swing = 0;
                            actor->speed = 5;
                            work->timer = 0;
                            actor->rot.x = 0;
                            actor->prevRot.x = 0;
                            actor->stage = 0;
                        }
                    } else {
                        work->swing = 0;
                        actor->speed = 5;
                        work->timer = 0;
                        actor->rot.x = 0;
                        actor->prevRot.x = 0;
                        actor->stage = 0;
                    }
                    actor->step = 2;
                }
            }
        }
    } else {
        if ((u32)Hit_side_calc(&actor->pos, work->hitPos, actor->rot.y, 0) >> 16 == 0) {
            actor->step = 1;
        }
    }
    Shot1C_topple_act_tbl[actor->step](actor);
    RotMatrixYXZ(&actor->rot, actor->matrix);
    scale.x = 0x1000;
    scale.y = 0x1000;
    scale.z = 0x1000;
    ScaleMatrix((s32)actor->matrix, (M2C_UNK *)&scale);
    actor->place = actor->pos;
    Obj_solid_add((UpdateActor *)actor, 1, -1, 0);
    if (work->lit) {
        work->x = actor->pos.x;
        work->y = actor->pos.y - 0x78;
        work->z = actor->pos.z;
        Hit_sphere_add(work, 0x78, 0, 0x8000, actor->slot, &work->hit, 0x4080000, 0x800000, 0x80);
        work->x = actor->pos.x;
        work->y = actor->pos.y - 0x168;
        work->z = actor->pos.z;
        Hit_sphere_add(work, 0x78, 0, 0x8000, actor->slot, &work->hit, 0x4080000, 0x800000, 0x80);
    }
    work->hit = 0;
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- func_80108084 alone has 144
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

/* Mode 2: gives the actor's slot back. */
void func_80108084(void) {
    Actor_free();
}

/* Does nothing. */
void func_801080A4(void) {
}

/* Action: falls about X, faster each frame. Past a quarter turn it stands the angle back at 0,
   takes variant 8 and its model, stops being hittable and changes the map block's model. */
void Shot1C_topple_act_fall(u8 *actor) {
    s16 spot[4];
    s32 speed;

    if (*(s16 *)(actor + 0x54) != 0xC00) {
        speed = *(u16 *)(actor + 0x4C) - 0xA;
        *(s16 *)(actor + 0x4C) = speed;
        *(u16 *)(actor + 0x54) = (*(u16 *)(actor + 0x54) + speed) & 0xFFF;
    }
    if (*(s16 *)(actor + 0x54) < 0xC00) {
        *(s16 *)(actor + 0x54) = 0;
        actor[3] = 8;
        Obj_model_set(actor, (s32)(actor + 3));
        actor[9] = 0;
        actor[0xFB] = 0;
        Sound_call2(0x107, actor + 0x14);
        if (*(s16 *)(actor + 0x56) == 0) {
            spot[0] = -0xB00;
            spot[1] = -0x181;
            spot[2] = -0xD00;
            Map_block_model_set(Map_area_cell_get(1, spot), 0x30802);
        } else {
            spot[0] = -0x1B00;
            spot[1] = -0x181;
            spot[2] = -0x1100;
            Map_block_model_set(Map_area_cell_get(1, spot), 0x30702);
        }
    }
}

/* Action: rocks about X, the speed changing by 1 a frame towards the other side; back to
   action 0 once two swings in a row differ by less than 3 in speed. */
void Shot1C_topple_act_rock(u8 *actor) {
    u8 *work = actor + 0xCC;
    s32 unused[1];

    if (actor[0xA] == 0) {
        if (*(s16 *)(actor + 0x54) == 0) {
            actor[0xFA] ^= 1;
            if (__builtin_abs(*(s16 *)(actor + 0x4C) - *(s16 *)(actor + 0xF4)) < 3) {
                goto stop;
            }
            *(s16 *)(actor + 0xF4) = *(s16 *)(actor + 0x4C);
        }
    } else {
        if (__builtin_abs(*(s16 *)(actor + 0x5C) - *(s16 *)(actor + 0x54)) >= 0x801) {
            actor[0xFA] ^= 1;
            if (__builtin_abs(*(s16 *)(actor + 0x4C) - *(s16 *)(actor + 0xF4)) < 3) {
            stop:
                *(s16 *)(actor + 0x54) = 0;
                actor[9] = 0;
                return;
            }
            *(s16 *)(actor + 0xF4) = *(s16 *)(actor + 0x4C);
        }
    }
    if (work[0x2E]) {
        *(s16 *)(actor + 0x4C) = *(u16 *)(actor + 0x4C) - 1;
    } else {
        *(s16 *)(actor + 0x4C) = *(u16 *)(actor + 0x4C) + 1;
    }
    *(u16 *)(actor + 0x5C) = *(u16 *)(actor + 0x54);
    *(u16 *)(actor + 0x54) = (*(u16 *)(actor + 0x54) - *(u16 *)(actor + 0x4C)) & 0xFFF;
}

extern s32 (*Shot1C_swing_mode_tbl[])();
void RotMatrixYXZ(void *, void *);

/* Variant routine of the shot that turns a quarter turn when the player comes near one side of it:
   runs the mode, then builds the matrix at 0x8C from the angles at 0x54 with scale 0x1000. */
void Shot1C_swing_main(void *actor) {
    s32 scale[3];

    Shot1C_swing_mode_tbl[*((u8 *)actor + 8)](actor);
    RotMatrixYXZ((u8 *)actor + 0x54, (u8 *)actor + 0x8C);
    scale[0] = 0x1000;
    scale[1] = 0x1000;
    scale[2] = 0x1000;
    ScaleMatrix((s32)((u8 *)actor + 0x8C), scale);
}

/* First frame of the shot that turns when the player comes near: sets the model and starts
   at action 0. */
void Shot1C_swing_init(u8 *actor) {
    *(PlaceVec *)(actor + 0xAC) = *(PlaceVec *)(actor + 0x14);
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    actor[0] |= 6;
    Obj_model_set(actor, (s32)(actor + 3));
    actor[8] = 1;
    actor[0xD] = 0x28;
    actor[9] = 0;
    *(s32 *)(actor + 0xB4) = 0x2C808080;
    actor[0xE] = 0x78;
}

extern void (*Shot1C_swing_act_tbl[])(u8 *);

/* One frame of the shot that turns when the player comes near: keeps last frame's angles and
   runs the action. */
void Shot1C_swing_play(u8 *actor) {
    *(PlaceVec *)(actor + 0x5C) = *(PlaceVec *)(actor + 0x54);
    Shot1C_swing_act_tbl[actor[9]](actor);
}

s32 Obj_distance();

/* Action: waits until the player is within 0x384 and inside a narrow window a quarter
   turn from its heading, then
   starts the turn and changes the model of one of two map blocks (by byte 0xC). */
void Shot1C_swing_act_wait(u8 *actor) {
    s16 spot[4];
    u8 *player = (u8 *)&Player_work;

    if (Obj_distance(player, actor) < 0x384) {
        if (Vec_facing_check_fixed(actor + 0x1C, *(s16 *)(actor + 0x56) + 0x400, 0x100, player + 0x1C,
                          Player_heading, 0x800)) {
            actor[9] = 1;
            if (((s8 *)actor)[0xC] == 0) {
                spot[0] = -0x900;
                spot[1] = -0x12B;
                spot[2] = -0x2300;
                Map_block_model_set(Map_area_cell_get(2, spot), 0x60302);
            } else {
                spot[0] = -0x1700;
                spot[1] = -0x2AB;
                spot[2] = -0x2300;
                Map_block_model_set(Map_area_cell_get(2, spot), 0x60402);
            }
        }
    }
}

/* Action: turns the angle about Z down by 0x50 a frame until it reaches 0xC00 (a quarter
   turn), then goes to action 2. */
void Shot1C_swing_act_turn(u8 *actor) {
    s32 angle = (*(u16 *)(actor + 0x58) - 0x50) & 0xFFF;

    *(u16 *)(actor + 0x58) = angle;
    if (angle < 0xC01) {
        *(u16 *)(actor + 0x58) = 0xC00;
        actor[9] = 2;
    }
}

/* Does nothing. */
void func_80108574(void) {
}

M2C_UNK Small_obj_free();

/* Mode 9: gives the small object slot back. */
void func_8010857C(void) {
    Small_obj_free();
}

/* Does nothing. */
void func_8010859C(void) {
}

/* Does nothing. */
void func_801085A4(void) {
}

/* Does nothing. */
void func_801085AC(void) {
}

/* Variant 8, which a knocked-over shot changes to when it has fallen: runs the same mode
   routines as before the fall. */
void Shot1C_topple_fallen_main(u8 *actor) {
    Shot1C_topple_main(actor);
}

/* Entry: runs the mode routine. */
void Shot1E_main(u8 *obj) {
    Shot1E_mode_tbl[obj[0x8]](obj);
}

/* First frame of shot kind 0x1E: clears the angles, speeds, damage total (0x6E), hit word and
   release timer (0xF0) and goes to mode 1. */
void Shot1E_init(u8 *actor) {
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x48) = 0;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x44) = 0;
    *(s16 *)(actor + 0x50) = 0;
    *(s16 *)(actor + 0x4E) = 0;
    *(s16 *)(actor + 0x4C) = 0;
    actor[0] |= 6;
    Obj_model_set(actor, 0);
    *(s32 *)(actor + 0x78) = 0;
    *(s16 *)(actor + 0x6E) = 0;
    actor[0x74] = 0;
    *(s32 *)(actor + 0xE8) = 0;
    *(s32 *)(actor + 0xEC) = 0;
    *(s16 *)(actor + 0xF0) = 0;
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
}

void Shot1E_damage_take();
void Shot1E_actor_release_try();
void RotMatrix(void *, void *);
void Shadow_queue_obj(UpdateActor *, s32, s32, s32);

/* One frame of shot kind 0x1E: takes damage; unless that destroyed it, releases actors of
   kind 0x3E while the player is near, adds its hit sphere and draws itself at scale 0x200. */
void Shot1E_play(u8 *actor) {
    s32 scale[4];
    u8 *matrix;
    PlaceVec *rot;
    PlaceVec *point;

    *(PlaceVec *)(actor + 0x2C) = *(PlaceVec *)(actor + 0x14);
    *(PlaceBlock *)(actor + 0x34) = *(PlaceBlock *)(actor + 0x1C);
    *(PlaceVec *)(actor + 0x5C) = *(PlaceVec *)(actor + 0x54);
    *(s32 *)(actor + 0xB4) = 0x808080;
    Shot1E_damage_take(actor);
    rot = (PlaceVec *)(actor + 0x54);
    if (actor[8] != 2) {
        Shot1E_actor_release_try(actor);
        *(s32 *)(actor + 0xE8) = 0;
        point = (PlaceVec *)(actor + 0xE0);
        *point = *(PlaceVec *)(actor + 0x14);
        point->y -= 0x80;
        Hit_sphere_add(point, 0x80, 0, 0x8000, actor[1], actor + 0xE8, 0x04080000, 0, 0);
        *(PlaceVec *)(actor + 0xAC) = *(PlaceVec *)(actor + 0x14);
        matrix = actor + 0x8C;
        RotMatrix(rot, matrix);
        scale[0] = 0x200;
        scale[1] = 0x200;
        scale[2] = 0x200;
        ScaleMatrix((s32)matrix, (M2C_UNK *)scale);
        if (actor[0] & 2) {
            Shadow_queue_obj((UpdateActor *)actor, 0x80, 0x200, 0);
        }
    }
}

#include "stage_blast_actor.h"

void Shot1E_actor_spawn(u8 *);
void Shot1E_piece_spawn(u8 *);

/* Adds this frame's damage to the total. At 16 times its life from Shot_param_tbl it blasts,
   throws out its pickups, releases actors of kind 0x3E up to the limit of eight at once,
   scatters pieces and goes to mode 2 (free). */
void Shot1E_damage_take(BlastActor *actor) {
    u32 damage;
    u8 *effect;

    damage = actor->damage & 0xFFFFFF;
    if (damage) {
        actor->total += damage;
        Sound_call2(0xA0, &actor->pos);
        actor->color = 0xFFFFFF;
        if ((s16)actor->total >= Shot_param_tbl[actor->type][8] << 4) {
            effect = Effect_alloc();
            if (effect) {
                effect[0] = 5;
                effect[2] = 0x80;
                effect[3] = 0;
                *(BlastPos *)(effect + 0x38) = actor->pos;
            }
            Obj_drops_spawn(actor, &actor->pos);
            while (Actor3E_live_count < 8) {
                Shot1E_actor_spawn((u8 *)actor);
                Actor3E_live_count++;
            }
            Shot1E_piece_spawn((u8 *)actor);
            Shot1E_piece_spawn((u8 *)actor);
            Sound_call2(0x157, &actor->pos);
            actor->state = 2;
            actor->step = 0;
            actor->substep = 0;
        }
    }
}

extern u16 Shot1E_wait_tbl[];

/* While the player is within 1500 and fewer than eight of its actors are alive: counts down a
   random wait, then releases one actor of kind 0x3E with a sound and some pieces. */
void Shot1E_actor_release_try(u8 *actor) {
    if (*(u32 *)(actor + 0x80) <= 0x22550F) {
        if (Actor3E_live_count < 8) {
            if (*(u16 *)(actor + 0xF0) == 0) {
                *(u16 *)(actor + 0xF0) = Shot1E_wait_tbl[rand() & 7];
                Sound_call2(0x157, actor + 0x14);
                Shot1E_actor_spawn(actor);
                Shot1E_piece_spawn(actor);
                Actor3E_live_count++;
            } else {
                (*(u16 *)(actor + 0xF0))--;
            }
        }
    }
}

#include "stage_blast_rect.h"

u8 *Actor_alloc();

/* Makes an actor of kind 0x3E at this object's position with angles 0, if a slot is free.
   The callers count it whether or not one was. */
void Shot1E_actor_spawn(u8 *actor) {
    u8 *spawned;

    spawned = Actor_alloc();
    if (spawned) {
        spawned[0] = 1;
        spawned[2] = 0x3E;
        spawned[3] = 0;
        spawned[8] = 0;
        spawned[9] = 0;
        spawned[10] = 0;
        spawned[11] = 0;
        *(BlastPos *)(spawned + 0x14) = *(BlastPos *)(actor + 0x14);
        *(BlastRect *)(spawned + 0x1C) = *(BlastRect *)(actor + 0x1C);
        *(u16 *)(spawned + 0x54) = 0;
        *(u16 *)(spawned + 0x56) = 0;
        *(u16 *)(spawned + 0x58) = 0;
    }
}

extern u8 Shot1E_scatter_tbl[];
void Effect11_ring_spawn();

/* Throws six single pieces (effect 0x11, types 7 to 9, two of each) from points scattered
   round the object. */
void Shot1E_piece_spawn(u8 *actor) {
    BlastPos pos;
    u32 i;

    for (i = 0; i < 3; i++) {
        pos = *(BlastPos *)(actor + 0x14);
        pos.x += (s8)Shot1E_scatter_tbl[rand() & 7];
        pos.y += (s8)Shot1E_scatter_tbl[rand() & 7];
        pos.z += (s8)Shot1E_scatter_tbl[rand() & 7];
        Effect11_ring_spawn(0, i + 7, 1, &pos);
        pos = *(BlastPos *)(actor + 0x14);
        pos.x += (s8)Shot1E_scatter_tbl[rand() & 7];
        pos.y += (s8)Shot1E_scatter_tbl[rand() & 7];
        pos.z += (s8)Shot1E_scatter_tbl[rand() & 7];
        Effect11_ring_spawn(0, i + 7, 1, &pos);
    }
}

/* Mode 2: gives the shot's slot back. */
void Shot1E_free(void) {
    Shot_free();
}

#include "stage_vec_pair.h"
extern void (*Shot2A_mode_tbl[])(u8 *);

/* Entry of shot kind 0x2A: keeps last frame's position and runs the mode. */
void Shot2A_main(u8 *actor) {
    *(PairPos *)(actor + 0x2C) = *(PairPos *)(actor + 0x14);
    *(PairRect *)(actor + 0x34) = *(PairRect *)(actor + 0x1C);
    Shot2A_mode_tbl[actor[8]](actor);
}

#include "stage_debris_actor.h"

/* First frame of shot kind 0x2A, something to be picked up: variant 0 lies where it is placed
   (action 1) and any other starts with a throw (action 0). Clears its hit word. */
void Shot2A_init(u8 *arg) {
    DebrisActor *actor = (DebrisActor *)arg;
    u8 *work = arg + 0xCC;

    actor->tpage = 0x3DC8000B;
    arg[0x96] = 0xA0;
    arg[0x97] = 0xC0;
    actor->color = 0x2C808080;
    *(u16 *)(arg + 0x98) = 0x18;
    actor->rotX = 0;
    actor->rotY = 0;
    actor->rotZ = 0;
    *(u32 *)(arg + 0x44) = 0;
    *(u32 *)(arg + 0x48) = 0;
    *(u32 *)(arg + 0x64) = 0;
    *(u32 *)(arg + 0x70) = 0;
    *(u32 *)(arg + 0x74) = 0;
    actor->flags |= 2;
    actor->state++;
    if (actor->variant) {
        actor->step = 0;
    } else {
        actor->step = 1;
    }
    actor->velX = -0x28;
    actor->velY = -0x50;
    actor->velZ = -0x28;
    actor->gravity = 0xC;
    actor->life = 1;
    actor->unk78 = 0;
    actor->oldX = actor->x;
    actor->oldY = actor->y;
    actor->oldZ = actor->z;
    *(u32 *)(work + 8) = 0;
}

M2C_UNK MojiTaskExec2(M2C_UNK, M2C_UNK);
void MojiTaskKill();

/* One frame of the pickup: in action 0 it flies and falls until it lands. It adds a hit sphere
   until its hit word is set; then it sets the flag its byte 0xC names (0x52E to 0x530), sets
   the next of flags 0x609 to 0x60B, shows the message for that count and goes to free. */
void Shot2A_play(u8 *actor) {
    u8 *work = actor + 0xCC;

    if (*(u32 *)(actor + 0xD4) == 0) {
        if (actor[9] == 0) {
            *(u16 *)(actor + 0x14) += *(u16 *)(actor + 0x44);
            *(u16 *)(actor + 0x16) += *(u16 *)(actor + 0x46);
            *(u16 *)(actor + 0x18) += *(u16 *)(actor + 0x48);
            *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
            *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0x14) << 16;
            *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
            *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
            if (*(s16 *)(actor + 0x16) >= 0) {
                *(s16 *)(actor + 0x16) = -0x10;
                actor[9]++;
            }
        }
        *(u16 *)(actor + 0x90) = *(u16 *)(actor + 0x14);
        *(u16 *)(actor + 0x92) = *(u16 *)(actor + 0x16);
        *(u16 *)(actor + 0x94) = *(u16 *)(actor + 0x18);
        *(PairPos *)work = *(PairPos *)(actor + 0x14);
        *(u16 *)(work + 2) -= 0x20;
        Hit_sphere_add(work, 0x20, 0, 0xA000, actor[1], work + 8, 0x04080000, 0, 0x80);
        *(u32 *)(work + 8) = 0;
    } else {
        if (*(s8 *)(actor + 0xC) == 1) {
            Sce_flag_on(0x52F);
        } else if (*(s8 *)(actor + 0xC) == 2) {
            Sce_flag_on(0x52E);
        } else if (*(s8 *)(actor + 0xC) == 3) {
            Sce_flag_on(0x530);
        }
        switch (actor[10]) {
        case 0:
            if (!Sce_flag_test(0x609)) {
                Sce_flag_on(0x609);
                work[0x10] = 0xB;
            } else if (!Sce_flag_test(0x60A)) {
                Sce_flag_on(0x60A);
                work[0x10] = 0xC;
            } else if (!Sce_flag_test(0x60B)) {
                Sce_flag_on(0x60B);
                work[0x10] = 0xD;
            } else {
                break;
            }
            actor[10] = 1;
            break;
        case 1:
            MojiTaskKill();
            MojiTaskExec2(4, work[0x10]);
            actor[8]++;
            break;
        }
    }
}

/* Mode 2: gives the shot's slot back. */
void Shot2A_free(void) {
    Shot_free();
}

/* Entry: runs the mode routine. */
void Small_obj00_main(u8 *obj) {
    Small_obj00_mode_tbl[obj[0x8]](obj);
}

RODATA_FILE(02);
extern s32 *Small_obj00_zone_tbl[];
extern s8 Small_obj00_watch_list;
extern u8 D_80110CD9;

/* This file declares the area number as a 16-bit value. Here it is read as a signed byte
   through its address, which is how the original holds that address in a register. */
typedef struct {
    s8 number;
} AreaByte78B4;

/* Set-up of the object that follows the player across the map's zones: takes the zone list of this stage
   and area, sets "no zone yet", empties the watch list, clears one story flag picked by the stage number
   (its use is unknown), then runs the play routine at once. */
void Small_obj00_init(u8 *watcher) {
    watcher[0] = 1;
    M2C_FIELD(watcher, s8 *, 0x1D) = -1;
    M2C_FIELD(watcher, s8 *, 0x1C) = -1;
    M2C_FIELD(watcher, s32 *, 0x14) = Small_obj00_zone_tbl[((AreaByte78B4 *)&Game_stage_no)->number][Game_area_no];
    M2C_FIELD(watcher, s32 *, 0x18) = 0;
    Small_obj00_watch_list = -1;
    D_80110CD9 = 0xFF;
    switch (((AreaByte78B4 *)&Game_stage_no)->number) {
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
    watcher[8] = 1;
    Small_obj00_play(watcher);
}

extern s32 Shot_live_bits, Actor_live_bits, Small_obj_live_bits, Big_actor_live_bits;
extern s32 Player_pos_z;
extern s32 D_80110CC8, D_80110CCC, D_80110CD0, D_80110CD4;
s32 Obj_class_from_id(u8);
extern u8 *Obj_work_get(s32);

/* What an area switches on when a watched object is gone: one record per object. */
typedef struct {
    u8 pad0[0x14];
    s32 flag;
} AreaEvent_8010918C;

/* One rectangle of the map, in grid squares. The list ends at start == -1. */
typedef struct {
    s16 start;
    s16 id;
    s8 left, top;
    u8 width, height;
    AreaEvent_8010918C *events;
} MapArea_8010918C;

/* A watched object and the event record that belongs to it. The list ends at object == 0xFF. */
typedef struct {
    s8 event;
    u8 object;
} WatchedObject_8010918C;

typedef void (*AreaHandler_8010918C)(u8 *);

#define WATCHED_8010918C ((WatchedObject_8010918C *)&Small_obj00_watch_list)

/* Looks the watched object up and works out whether it has gone since the last
   look: `m` keeps the bits that were set then and are clear now, `n` is the
   object's bit number.
   The original worked on a few reused variables, one step per statement, and
   used one variable first for the earlier bits and then for the object. Each
   of those shows in the registers: written as one expression, or with a
   variable of its own for each value, the object pointer is copied out of v0
   too early and `m` and `n` land in other registers. */
#define LOOK_UP_8010918C(now, before) \
    found = ((u8 *(*)(u8))Obj_work_get)(watch->object); \
    m = (now); \
    obj = (u8 *)(before); \
    m ^= (u32)obj; \
    m &= (u32)obj; \
    n = watch->object; \
    n &= 0x1F; \
    obj = found

/* The same test where the object itself is not needed. */
#define GONE_8010918C(now, before) \
    m = ((now) ^ (before)) & (before); \
    n = watch->object & 0x1F

#define SWITCH_ON_8010918C() Sce_flag_on(area->events[watch->event].flag)

/* Follows the player across the zones (rectangles of 512-unit grid squares) of the area's zone list.
   When the player is inside a zone other than the current one: each watched object that has gone since the
   last frame gets its event's story flag set, every other watched object is put in mode 2 and run (which
   removes it; this includes one that went earlier, as the list is not shortened), the zone is noted and this
   object goes to mode 2, which creates the new zone's objects. For the current zone only the flags of the
   gone objects are set. Ends by remembering which pool slots are in use, for the next comparison. */
void Small_obj00_play(u8 *watcher) {
    u8 *work = watcher + 0x14;
    MapArea_8010918C *area;
    WatchedObject_8010918C *watch;
    s32 n; /* the player's column first, a bit number later: one variable in the original */
    u32 m;
    u8 *found;
    s32 row;
    u8 *obj;

    for (area = *(MapArea_8010918C **)(watcher + 0x14); area->start != -1; area++) {
        if (area->id != (s8)work[8]) {
            n = ((s16)*(u16 *)&Player_pos >> 9) - area->left;
            row = ((s16)*(u16 *)&Player_pos_z >> 9) - area->top;
            if ((u32)n < area->width && (u32)row < area->height) {
                if ((s8)work[8] != -1) {
                    for (watch = WATCHED_8010918C; watch->object != 0xFF; watch++) {
                        switch (Obj_class_from_id(watch->object)) {
                        case 0x20:
                            LOOK_UP_8010918C(Actor_live_bits, D_80110CCC);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_8010918C();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_8010918C ***)0x1F800058)[obj[2]][obj[4]](obj);
                            }
                            break;
                        case 0x40:
                            LOOK_UP_8010918C(Big_actor_live_bits, D_80110CC8);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_8010918C();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_8010918C ***)0x1F80005C)[obj[2]][obj[4]](obj);
                            }
                            break;
                        case 0x60:
                            LOOK_UP_8010918C(Shot_live_bits, D_80110CD0);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_8010918C();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_8010918C **)0x1F800060)[obj[2]](obj);
                            }
                            break;
                        case 0xE0:
                            LOOK_UP_8010918C(Small_obj_live_bits, D_80110CD4);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_8010918C();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_8010918C **)0x1F80006C)[obj[2]](obj);
                            }
                            break;
                        }
                    }
                }
                *(MapArea_8010918C **)(work + 4) = area;
                watcher[8] = 2;
            }
        } else {
            for (watch = WATCHED_8010918C; watch->object != 0xFF; watch++) {
                switch (Obj_class_from_id(watch->object)) {
                case 0x20:
                    GONE_8010918C(Actor_live_bits, D_80110CCC);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_8010918C();
                    }
                    break;
                case 0x40:
                    GONE_8010918C(Big_actor_live_bits, D_80110CC8);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_8010918C();
                    }
                    break;
                case 0x60:
                    GONE_8010918C(Shot_live_bits, D_80110CD0);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_8010918C();
                    }
                    break;
                case 0xE0:
                    GONE_8010918C(Small_obj_live_bits, D_80110CD4);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_8010918C();
                    }
                    break;
                }
            }
        }
    }
    D_80110CCC = Actor_live_bits;
    D_80110CC8 = Big_actor_live_bits;
    D_80110CD0 = Shot_live_bits;
    D_80110CD4 = Small_obj_live_bits;
}

u8 *Big_actor_alloc();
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
void Small_obj17_main(u8 *obj) {
    D_80110604[obj[0x3]](obj);
}

/* Entry: runs the mode routine. */
void func_80109DB0(u8 *obj) {
    D_80110624[obj[0x8]](obj);
}

extern u16 D_800C1CA6;
extern u16 D_800C1CA8;
extern u16 D_800C1CAA;
void Small_obj17_lift_play();
s32 Map_ground_height_box_get();

typedef struct { s16 x, y, z, pad; } Vec16_80109DEC;
typedef struct { s32 x, y, z, pad; } Vec32_80109DEC;
typedef struct { s8 number, part; s16 pad2; } Area_80109DEC;
typedef struct { s16 opened, pad2; } Doors_80109DEC;

typedef struct {
    u8 pad0[8];
    u8 routine, stage;
    u8 padA[0xA];
    Vec16_80109DEC pos;
    u8 pad1C[0x3A];
    s16 angle;
    u8 pad58[0x65];
    u8 flags;
    u8 padBE[0x428 - 0xBE];
    Vec32_80109DEC nextFixed;
    Vec16_80109DEC nextPos;
    s16 nextTilt, nextAngle, nextRoll;
    u8 pad446[2];
    u8 nextStep;
} Player_80109DEC;

typedef struct {
    s32 height;
    Vec16_80109DEC rot;
    Vec16_80109DEC pos;
} Part_80109DEC;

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
    Part_80109DEC part;
    s32 color;
} Actor_80109DEC;

/* First frame of a lift (small object 0x17). In some areas it arrives from above with the
   player on it when the player stands at its position; elsewhere it takes back the height it
   was left at, kept in three words of main-program memory. */
void Small_obj17_lift_init(void *arg) {
    extern u8 D_801105E0[], D_801105EC[], D_801105F8[];
    Actor_80109DEC *actor = arg;
    Player_80109DEC *player;
    Part_80109DEC *part;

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
    player = (Player_80109DEC *)&Player_work;
    part = &actor->part;
    if (*(s8 *)&Game_stage_no == 0xE) {
        ((void (*)(void *, s32))Obj_model_set)(actor, 0);
    } else {
        ((void (*)(void *, s32))Obj_model_set)(actor, (s32)&actor->padC);
    }
    actor->side = actor->timer;
    if (((Area_80109DEC *)&Game_stage_no)->number == 0xE || ((Area_80109DEC *)&Game_stage_no)->number == 0x14
        || (((Area_80109DEC *)&Game_stage_no)->number == 0x13 && ((Area_80109DEC *)&Game_stage_no)->part == 0)) {
        actor->model = D_801105EC;
        if ((actor->kind & 0xF) || ((Doors_80109DEC *)&D_800C1CA4)->opened) {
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
            part->height = ((s32 (*)(void *, void *, s32, s32))Map_ground_height_box_get)(&actor->part.pos, D_801105E0, 0, 0xFFFF);
            ((void (*)(s32, void *))Sound_call2)(0x176, &actor->part.pos);
            ((Doors_80109DEC *)&D_800C1CA4)->opened = 1;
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
            ((Doors_80109DEC *)&D_800C1CA4)->opened = 1;
        }
    } else {
        if (actor->direction == 0) {
            actor->model = D_801105EC;
        } else {
            actor->model = D_801105F8;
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
        Actor_80109DEC *door = actor;

        door->step = 1;
        door->color = 0x2C808080;
        door->timer = 0x78;
        ((void (*)(void *))Small_obj17_lift_play)(door);
    }
}

extern s32 (*Small_obj17_lift_act_tbl[])();

/* One frame of the lift: runs the action and queues it for the test against solid objects. */
void Small_obj17_lift_play(UpdateActor *actor) {
    Small_obj17_lift_act_tbl[actor->step]();
    Obj_solid_add(actor, 5, -1, 0);
}

M2C_UNK Small_obj_free();

/* Mode 9: gives the small object slot back. */
void func_8010A284(void) {
    Small_obj_free();
}

typedef struct { s16 x, y, z, pad; } Vec16_8010A2A4;
typedef struct { s32 x, y, z, pad; } Vec32_8010A2A4;
typedef struct { s8 number, part; s16 pad2; } Area_8010A2A4;

typedef struct {
    u8 pad0[8];
    u8 routine, stage;
    u8 padA[0xA];
    Vec16_8010A2A4 pos;
    u8 pad1C[0x3A];
    s16 angle;
    u8 pad58[0x65];
    u8 flags;
    u8 padBE[0xC6];
    void *held;
    u8 pad188[0x428 - 0x188];
    Vec32_8010A2A4 nextFixed;
    Vec16_8010A2A4 nextPos;
    s16 nextTilt, nextAngle, nextRoll;
    u8 pad446[2];
    u8 nextStep;
} Player_8010A2A4;

typedef struct {
    u8 pad0[6];
    s16 angle;
    u8 pad8[4];
    Vec16_8010A2A4 pos;
} Part_8010A2A4;

typedef struct {
    u8 pad0[5];
    u8 kind;
    u8 pad6[3];
    u8 routine, stage;
    u8 padB[2];
    s8 timer, turn;
    u8 padF[0x1D];
    Part_8010A2A4 part;
} Actor_8010A2A4;

/* Action: waits for the player to examine it from the front, shows the area's message, and
   unless the second answer is picked starts it rising or sinking. A sinking lift takes the
   player with it. */
void Small_obj17_lift_act_wait(void *arg) {
    Actor_8010A2A4 *actor = arg;
    Player_8010A2A4 *player = (Player_8010A2A4 *)&Player_work;
    Part_8010A2A4 *part = &actor->part;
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
        if (((Area_8010A2A4 *)&Game_stage_no)->number == 0xE || ((Area_8010A2A4 *)&Game_stage_no)->number == 0x14
            || (((Area_8010A2A4 *)&Game_stage_no)->number == 0x13 && ((Area_8010A2A4 *)&Game_stage_no)->part == 0)) {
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

extern M2C_UNK Sound_call2(M2C_UNK, void *);
extern u8 Player_status_flag;
extern u16 D_800C1CA6;
extern u16 D_800C1CA8;
extern u16 D_800C1CAA;

/* Action: raises the lift by its speed (byte 0xE) until it is at the top, then saves or clears
   the remembered height. Where the lift leaves the area, it rises for a fixed time, then fades out. */
void Small_obj17_lift_act_rise(u8 *actor) {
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

extern s32 Player_place_y_fixed;
extern u16 Player_place_y;

/* Action: lowers the lift, moving the player's place down with it, until it reaches the
   height at 0x2C. One with a high nibble in byte 5 goes 0x460 below that instead. */
void Small_obj17_lift_act_sink(u8 *actor) {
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
void Small_obj17_lift_act_area_change(u8 *actor) {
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
void Small_obj17_lift_act_area_wait(void) {
    if ((Area_change_state == 2) && (Screen_fade_state == 0)) {
        Area_change_state += 1;
        Pl_control_return(&Player_work);
    }
}

M2C_UNK MojiTaskExec2(M2C_UNK, M2C_UNK);
extern s32 Moji_flag;

/* Action: waits for the message to close, then starts the lift sinking slowly and shows
   message 0x1B. */
void Small_obj17_lift_act_message_wait(void *actor) {
    if (!(Moji_flag & 0x08000000)) {
        M2C_FIELD(actor, s8 *, 0xE) = 4;
        M2C_FIELD(actor, s8 *, 9) = 2;
        Sound_call2(0x176, actor + 0x38);
        MojiTaskExec2(0, 0x1B);
    }
}

/* Entry: runs the mode routine. */
void func_8010AC74(u8 *obj) {
    D_80110648[obj[0x8]](obj);
}

extern void func_8010AD48(u8 *);

/* First frame of a floor that gives way (variants 1 and 2 of small object 0x17): sets up the
   matrix and model and runs the action at once. */
void Small_obj17_floor_init(u8 *actor) {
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
    func_8010AD48(actor);
}

/* Runs the routine for the action byte. */
void func_8010AD48(u8 *obj) {
    D_80110654[obj[0x9]](obj);
}

M2C_UNK Small_obj_free();

/* Mode 9: gives the small object slot back. */
void func_8010AD84(void) {
    Small_obj_free();
}

extern s8 D_800B5226;
extern void *D_800B5270;

/* Action: waits until the player stands on it, then changes to variant 2 and starts a delay
   of 30 frames. Stays queued for the test against solid objects. */
void Small_obj17_floor_act_wait(u8 *actor) {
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
void Small_obj17_floor_act_collapse(u8 *actor) {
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
    Effect11_ring_spawn(0, 4, 1, &pos);
    pos.x -= 0x3E;
    pos.z -= 0x3E;
    Effect11_ring_spawn(0, 5, 1, &pos);
    pos.x -= 0x3E;
    Effect11_ring_spawn(0, 6, 1, &pos);
    pos.x -= 0x3E;
    Effect11_ring_spawn(0, 6, 1, &pos);
    pos.x = *(u16 *)(actor + 0x38);
    pos.z = *(u16 *)(actor + 0x3C);
    pos.x += 0x3E;
    pos.z += 0x3E;
    Effect11_ring_spawn(0, 6, 1, &pos);
    pos.x += 0x3E;
    pos.z += 0x3E;
    Effect11_ring_spawn(0, 5, 1, &pos);
    pos.x += 0x3E;
    Effect11_ring_spawn(0, 4, 1, &pos);
    pos.x += 0x3E;
    Effect11_ring_spawn(0, 6, 1, &pos);
    pos.x = *(u16 *)(actor + 0x38);
    pos.z = *(u16 *)(actor + 0x3C);
    pos.x -= 0x3E;
    pos.z += 0x3E;
    Effect11_ring_spawn(0, 5, 1, &pos);
    pos.x -= 0x3E;
    pos.z += 0x3E;
    Effect11_ring_spawn(0, 6, 1, &pos);
    pos.x -= 0x3E;
    Effect11_ring_spawn(0, 6, 1, &pos);
    pos.x -= 0x3E;
    Effect11_ring_spawn(0, 4, 1, &pos);
    pos.x = *(u16 *)(actor + 0x38);
    pos.z = *(u16 *)(actor + 0x3C);
    pos.x += 0x3E;
    pos.z -= 0x3E;
    Effect11_ring_spawn(0, 6, 1, &pos);
    pos.x += 0x3E;
    pos.z -= 0x3E;
    Effect11_ring_spawn(0, 4, 1, &pos);
    pos.x += 0x3E;
    Effect11_ring_spawn(0, 5, 1, &pos);
    pos.x += 0x3E;
    Effect11_ring_spawn(0, 4, 1, &pos);
    Obj_riders_release(actor);
    if (actor[5] != 0) {
        Sce_flag_on(0x60C);
    }
    actor[8] = 2;
    Sound_call2(0x114, actor + 0x38);
}

/* Entry: runs the mode routine. */
void func_8010B164(u8 *obj) {
    D_80110648[obj[0x8]](obj);
}

/* Does nothing. */
void func_8010B1A0(void) {
}

extern s32 (*Small_obj17_swing_mode_tbl[])();

/* Variant routine of the small object that turns when the player comes near: runs the mode,
   then builds the matrix at 0x18 from the angles at 0x30 with scale 0x1000. */
void Small_obj17_swing_main(void *actor) {
    s32 scale[3];

    Small_obj17_swing_mode_tbl[*((u8 *)actor + 8)](actor);
    RotMatrixYXZ((u8 *)actor + 0x30, (u8 *)actor + 0x18);
    scale[0] = 0x1000;
    scale[1] = 0x1000;
    scale[2] = 0x1000;
    ScaleMatrix((s32)((u8 *)actor + 0x18), scale);
}

/* First frame: sets the model and changes the model of one of two map blocks (by byte 0xC). */
void Small_obj17_swing_init(u8 *actor) {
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
void func_8010B2FC(u8 *obj) {
    D_80110668[obj[0x9]](obj);
}

extern s32 Vec_distance(void *, void *);
extern s32 Vec_facing_check_fixed(void *, s32, s32, void *, s32, s32);
extern void Map_block_model_set();
extern s32 Map_area_cell_get();

/* Action: waits until the player is within 0x384 and inside a narrow window a quarter
   turn from its heading, then
   starts the turn, changes the map block's model and plays a sound. */
void Small_obj17_swing_act_wait(u8 *actor) {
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
void Small_obj17_swing_act_turn(u8 *actor) {
    s32 angle = (*(u16 *)(actor + 0x34) - 0x50) & 0xFFF;

    *(u16 *)(actor + 0x34) = angle;
    if (angle < 0xC01) {
        *(u16 *)(actor + 0x34) = 0xC00;
        actor[9] = 2;
    }
}

/* Does nothing. */
void func_8010B49C(void) {
}

M2C_UNK Small_obj_free();

/* Mode 9: gives the small object slot back. */
void func_8010B4A4(void) {
    Small_obj_free();
}

/* Does nothing. */
void func_8010B4C4(void) {
}

extern void (*Small_obj17_switch_mode_tbl[])(u8 *);

/* Variant routine of the timed switch: runs the mode, then builds the matrix with its height
   scaled by the word at 0x2C. */
void Small_obj17_switch_main(u8 *actor) {
    s16 rot[4];
    s32 scale[3];

    Small_obj17_switch_mode_tbl[actor[8]](actor);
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
void Small_obj17_switch_init(u8 *actor) {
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

extern void (*Small_obj17_switch_act_tbl[])(u8 *);

/* One frame of the timed switch: adds a hit sphere in front of it; a hit word starts (or
   restarts) action 1. Then runs the action. */
void Small_obj17_switch_play(u8 *actor) {
    PiecePos pos;
    s32 *hit = (s32 *)(actor + 0x48);

    if (*hit != 0) {
        actor[9] = 1;
    }
    pos = *(PiecePos *)(actor + 0x38);
    pos.y -= 0x28;
    pos.z -= 0x80;
    Hit_sphere_add(&pos, 0x3C, 0, 0xC000, actor[1], hit, 0x4000000, 0, 0x80);
    Small_obj17_switch_act_tbl[actor[9]](actor);
    *(s32 *)(actor + 0x48) = 0;
}

M2C_UNK Small_obj_free();

/* Mode 9: gives the small object slot back. */
void func_8010B6A8(void) {
    Small_obj_free();
}

/* Does nothing. */
void func_8010B6C8(void) {
}

/* Action: turns on the story flag byte 5 picks (0x605, 0x606, 0x604), with a sound if it was
   off, flattens the switch and starts a wait of 0x80 frames. */
void Small_obj17_switch_act_on(u8 *actor) {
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
void Small_obj17_switch_act_off_wait(u8 *actor) {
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

extern void (*Small_obj17_barrier_mode_tbl[])(u8 *);

/* Variant routine of the barrier: runs the mode, then builds the matrix turned a quarter
   turn, with its height scaled by the word at 0x2C. */
void Small_obj17_barrier_main(u8 *actor) {
    s16 rot[4];
    s32 scale[3];

    Small_obj17_barrier_mode_tbl[actor[8]](actor);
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
extern void Small_obj17_barrier_play(u8 *);

/* First frame of the barrier: sets it up at full height, puts a small object of kind 0x16 at a
   fixed place for this stage and runs the play routine. */
void Small_obj17_barrier_init(u8 *actor) {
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
    Small_obj17_barrier_play(actor);
}

extern s32 Moji_word __asm__("Moji_flag");
extern void MojiTaskKill();
extern s32 MojiTaskExec2(s32, s32);

/* One frame of the barrier. When its first story flag is set it shows a message and holds the
   player. If the second flag is on and the first answer is picked, it sinks, is freed with its
   kind 0x16 object, sets the area's done flag and fades; otherwise it clears the first flag. */
void Small_obj17_barrier_play(u8 *actor) {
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
void func_8010BC44(void) {
    Small_obj_free();
}

/* Runs the routine for the variant byte. */
void Small_obj08_main(u8 *obj) {
    D_801106A0[obj[0x3]](obj);
}

/* Entry: runs the mode routine. */
void func_8010BCA0(u8 *obj) {
    D_801106B0[obj[0x8]](obj);
}

/* First frame of the signal object (variant 0): sets the model and a neutral colour, takes
   the story flag it watches (0x605, 0x606 or 0x604 by byte 5) and runs the play routine. */
void Small_obj08_signal_init(u8 *actor) {
    *(s32 *)(actor + 0x18) = 0x1000;
    *(s32 *)(actor + 0x1C) = 0;
    *(s32 *)(actor + 0x20) = 0x1000;
    *(s32 *)(actor + 0x24) = 0;
    *(s32 *)(actor + 0x28) = 0x1000;
    *(s32 *)(actor + 0x2C) = 0;
    *(s32 *)(actor + 0x30) = 0;
    *(s32 *)(actor + 0x34) = 0;
    *(u16 *)(actor + 0x2C) = 0;
    *(u16 *)(actor + 0x2E) = 0;
    *(u16 *)(actor + 0x30) = 0;
    actor[0] |= 6;
    Obj_model_set(actor, 0);
    actor[8] = 1;
    actor[9] = 0;
    actor[10] = 0;
    actor[11] = 0;
    *(u32 *)(actor + 0x40) = 0x2C808080;
    if (actor[5] == 0) {
        *(u16 *)(actor + 0x34) = 0x605;
    } else if (actor[5] == 1) {
        *(u16 *)(actor + 0x34) = 0x606;
    } else {
        *(u16 *)(actor + 0x34) = 0x604;
    }
    Small_obj08_signal_play(actor);
}

extern s32 (*Small_obj08_signal_act_tbl[])();

/* One frame of the signal object: runs the action, then builds the matrix at 0x18 from the
   angles at 0x2C with scale 0x200. */
void Small_obj08_signal_play(void *actor) {
    s32 scale[3];

    Small_obj08_signal_act_tbl[*((u8 *)actor + 9)](actor);
    RotMatrixYXZ((u8 *)actor + 0x2c, (u8 *)actor + 0x18);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix((s32)((u8 *)actor + 0x18), scale);
}

M2C_UNK Small_obj_free();

/* Mode 9: gives the small object slot back. */
void func_8010BE04(void) {
    Small_obj_free();
}

/* Action: while its flag is off, shows its own colour (by byte 5) for a moment every 0x80
   frames; once the flag is on, keeps that colour and goes to action 1. */
void Small_obj08_signal_act_blink(u8 *actor) {
    if (!Sce_flag_test(*(u16 *)(actor + 0x34))) {
        if (actor[10]) {
            if (actor[11] == 0) {
                *(u32 *)(actor + 0x40) = 0x2C808080;
                actor[10] = 0;
                actor[11] = 0x80;
            } else {
                actor[11]--;
            }
        } else {
            if (actor[11] == 0) {
                if (actor[5] == 0) {
                    *(u32 *)(actor + 0x40) = 0x2C108010;
                } else if (actor[5] == 1) {
                    *(u32 *)(actor + 0x40) = 0x2C108080;
                } else {
                    *(u32 *)(actor + 0x40) = 0x2C101080;
                }
                actor[10] = 1;
                actor[11] = 2;
            } else {
                actor[11]--;
            }
        }
    } else {
        actor[9] = 1;
        if (actor[5] == 0) {
            *(u32 *)(actor + 0x40) = 0x2C108010;
        } else if (actor[5] == 1) {
            *(u32 *)(actor + 0x40) = 0x2C108080;
        } else {
            *(u32 *)(actor + 0x40) = 0x2C101080;
        }
    }
}

/* Action: stays lit until the watched flag is off again, then returns to blinking. */
void Small_obj08_signal_act_lit(void *actor) {
    if (Sce_flag_test((s32) M2C_FIELD(actor, u16 *, 0x34)) == 0) {
        M2C_FIELD(actor, s8 *, 9) = 0;
        M2C_FIELD(actor, s8 *, 0xA) = 0;
        M2C_FIELD(actor, s8 *, 0xB) = 0;
    }
}

/* Entry: runs the mode routine. */
void func_8010BF78(u8 *obj) {
    D_801106C4[obj[0x8]](obj);
}

#include "stage_panel_quad.h"
extern PanelVec Small_obj08_panel_uv_save_row0[][16];
extern u16 Small_obj08_panel_height_save[][25];
extern s32 Map_block_models[];
extern void *D_80110698;
PanelVec *Model_face_get();
void Model_face_uv_set();
s32 Model_find();
s32 Map_cell_get(u16 *);

/* First frame of a panel (variants 1 to 3), a face grid of 16 faces and 25 vertices. The
   scrolling changes the model itself, so it saves the texture corners and vertex heights;
   once flag 0x62D is set, it first writes the saved corners back. */
void Small_obj08_panel_init(u8 *actor) {
    PanelVec uv;
    PanelVec *src;
    u32 i;
    u8 *model;
    s32 cell;

    *(s32 *)(actor + 0x30) = 0x400;
    *(s32 *)(actor + 0x34) = 0;
    actor[0] |= 6;
    Obj_model_set(actor, (s32)(actor + 3));
    *(u32 *)(actor + 0x40) = 0x02808080;
    if (Sce_flag_test(0x62D)) {
        for (i = 0; i < 16; i++) {
            uv = Small_obj08_panel_uv_save_row0[actor[3]][i];
            Model_face_uv_set(*(u8 **)(actor + 0x14), i | 0x10000, &uv);
        }
    }
    if (actor[3] == 3) {
        Sce_flag_on(0x62D);
    }
    for (i = 0; i < 16; i++) {
        src = Model_face_get(*(u8 **)(actor + 0x14), i | 0x10000);
        Small_obj08_panel_uv_save_row0[actor[3]][i] = *src;
    }
    model = *(u8 **)(*(u8 **)(actor + 0x14) + 0x70);
    src = *(PanelVec **)(model + 0x24);
    for (i = 0; i < 25; i++) {
        Small_obj08_panel_height_save[actor[3]][i] = src[i].b;
    }
    actor[10] = (actor[3] - 1) << 4;
    cell = Map_cell_get((u16 *)(actor + 0x38));
    *(s32 *)(actor + 0x44) = cell;
    *(s32 *)(actor + 0xC) = Map_block_models[cell * 3];
    *(s32 *)(actor + 0x2C) = Model_find(D_80110698);
    actor[8] = 1;
    actor[9] = 0;
    actor[11] = 0;
}

typedef struct { s16 x, y, z, pad; } Vec16_8010C1C0;
typedef struct { u8 x0, y0, x1, y1, x2, y2, x3, y3; } Corners_8010C1C0;

#define FLAG_8010C1C0(n) ((s32 (*)(s32))Sce_flag_test)(n)

/* One frame of a panel. Each variant watches one story flag (1: 0x604; 2: 0x606; 3: 0x605).
   While it is off the panel is drawn with scrolling texture and jittering vertices, with a
   sound every 0x18 frames; once on it is drawn black. Variant 2 also changes a map block's
   model once all three flags are on, and back if one goes off. Every panel turns to the side
   the player is on. */
void Small_obj08_panel_play(u8 *actor) {
    extern Corners_8010C1C0 Small_obj08_panel_uv_save[][16];
    extern Corners_8010C1C0 D_80110EF4[];
    Vec16_8010C1C0 rot;
    Corners_8010C1C0 quad;
    u8 *player = (u8 *)&Player_work;
    u32 i;
    u8 scroll;
    PanelVec *vertex;
    s8 done;

    if (actor[3] == 1) {
        if (FLAG_8010C1C0(0x604)) {
            done = 1;
            actor[0xB] = 0;
        } else {
            done = 0;
            if (++actor[0xB] == 0x18) {
                ((s32 (*)(s32, void *))Sound_call2)(0x11D, actor + 0x38);
                actor[0xB] = 0;
            }
        }
    } else if (actor[3] == 2) {
        if (!FLAG_8010C1C0(0x604) || !FLAG_8010C1C0(0x605) || !FLAG_8010C1C0(0x606)) {
            if (*(s32 *)(actor + 0x34) != 0) {
                rot.x = -0x2100;
                rot.y = -0xC81;
                rot.z = 0x1500;
                Map_block_model_set(Map_area_cell_get(0, &rot), 0x71202);
                *(s32 *)(actor + 0x34) = 0;
            }
        }
        if (FLAG_8010C1C0(0x606)) {
            done = 1;
            actor[0xB] = 0;
        } else {
            done = 0;
            if (++actor[0xB] == 0x18) {
                ((s32 (*)(s32, void *))Sound_call2)(0x11B, actor + 0x38);
                actor[0xB] = 0;
            }
        }
    } else {
        if (FLAG_8010C1C0(0x605)) {
            done = 1;
            actor[0xB] = 0;
        } else {
            done = 0;
            if (++actor[0xB] == 0x18) {
                ((s32 (*)(s32, void *))Sound_call2)(0x11A, actor + 0x38);
                actor[0xB] = 0;
            }
        }
    }
    if (!done) {
        *(s32 *)(actor + 0x40) = 0x2808080;
        actor[0xA] += 2;
        if (actor[0xA] >= 0x40) {
            actor[0xA] = 0;
        }
        scroll = actor[0xA];
        for (i = 0; i < 16; i++) {
            quad = D_80110EF4[i];
            quad.x0 = Small_obj08_panel_uv_save[actor[3] - 1][i].x0 + scroll;
            quad.x1 = Small_obj08_panel_uv_save[actor[3] - 1][i].x1 + scroll;
            quad.x2 = Small_obj08_panel_uv_save[actor[3] - 1][i].x2 + scroll;
            quad.x3 = Small_obj08_panel_uv_save[actor[3] - 1][i].x3 + scroll;
            quad.y0 = Small_obj08_panel_uv_save[actor[3] - 1][i].y0 - (actor[3] - 1) * 16;
            quad.y1 = Small_obj08_panel_uv_save[actor[3] - 1][i].y1 - (actor[3] - 1) * 16;
            quad.y2 = Small_obj08_panel_uv_save[actor[3] - 1][i].y2 - (actor[3] - 1) * 16;
            quad.y3 = Small_obj08_panel_uv_save[actor[3] - 1][i].y3 - (actor[3] - 1) * 16;
            Model_face_uv_set(*(u8 **)(actor + 0x14), i | 0x10000, &quad);
        }
        vertex = *(PanelVec **)(*(u8 **)(*(u8 **)(actor + 0x14) + 0x70) + 0x24);
        for (i = 0; i < 25; i++) {
            vertex[i].b = Small_obj08_panel_height_save[actor[3]][i] - ((rand() & 7) - 4);
        }
    } else {
        *(s32 *)(actor + 0x40) = 0x2000000;
        if (actor[3] == 2) {
            if (FLAG_8010C1C0(0x604) && FLAG_8010C1C0(0x605) && FLAG_8010C1C0(0x606)) {
                if (actor[3] == 2 && *(s32 *)(actor + 0x34) == 0) {
                    *(s32 *)(actor + 0x34) = 1;
                    rot.x = -0x2100;
                    rot.y = -0xC81;
                    rot.z = 0x1500;
                    Map_block_model_set(Map_area_cell_get(0, &rot), 0x70202);
                }
            }
        }
    }
    if (*(s16 *)(player + 0x14) >= -0x211F) {
        rot.x = 0;
        rot.y = 0x800;
        rot.z = 0;
    } else {
        rot.x = 0;
        rot.y = 0;
        rot.z = 0;
    }
    RotMatrixYXZ(&rot, actor + 0x18);
}
#undef FLAG_8010C1C0

M2C_UNK Small_obj_free();

/* Mode 9: gives the small object slot back. */
void func_8010C694(void) {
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
    extern void *D_801107D4[];
    extern void *D_801107E0[];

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
            entry = D_801107D4[*(s8 *)&Game_area_no];
        } else if (*(s8 *)&Game_stage_no == 0x14) {
            entry = D_801107E0[*(s8 *)&Game_area_no];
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

extern u8 *Shot_alloc();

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

typedef struct { s16 x, y, z, pad; } SVec_8010CE08;
typedef struct { s32 x, y, z, pad; } Vec_8010CE08;
typedef struct { s32 rotation[5]; s32 position[3]; } Matrix_8010CE08;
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
    SVec_8010CE08 pos;
    s32 color;
    s32 slot;
} Door_8010CE08;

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
    Door_8010CE08 *door = work;
    SVec_8010CE08 playerScreen;
    SVec_8010CE08 besideScreen;
    SVec_8010CE08 doorScreen;
    SVec_8010CE08 beside;
    Vec_8010CE08 offset;
    Vec_8010CE08 playerView;
    Vec_8010CE08 besideView;
    Vec_8010CE08 doorView;
    Matrix_8010CE08 turn;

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
        gte_SetRotMatrix((Matrix_8010CE08 *)0x1F800008);
        gte_SetTransMatrix((Matrix_8010CE08 *)0x1F800008);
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
extern EventSlot slots[] asm("Map_block_models");

M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);

/* Mode 2, the door opening: byte 0xB counts down and the width shrinks with it, turned by the quarter turns at
   0xC. On the last frame goes to the next mode, stops drawing the half, plays sound 0x185, clears story flag
   0x7B2 ("door moving") and gives the map block the model kept at 0x30. */
void Small_obj2F_open(u8 *door) {
    *(s32 *)(door + 0x18) = 0x1000;
    *(s32 *)(door + 0x1C) = 0;
    *(s32 *)(door + 0x20) = 0x1000;
    *(s32 *)(door + 0x24) = 0;
    *(s32 *)(door + 0x28) = 0x1000;
    *(s16 *)(door + 0x18) = door[0xB] << 8;
    RotMatrixY(*(s8 *)(door + 0xC) << 10, door + 0x18);
    if (--door[0xB] == 0) {
        door[8]++;
        door[0] &= 0xFD;
        Sound_call(0x185, 0, 0);
        Sce_flag_off(0x7B2);
        slots[*(s32 *)(door + 0x44)].value = *(s32 *)(door + 0x30);
    }
}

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

/* Mode 5, after closing: gives the map block back the model kept at 0x2C and returns to mode 0. */
void Small_obj2F_block_restore(u8 *door) {
    Map_block_models[*(s32 *)(door + 0x44) * 3] = *(s32 *)(door + 0x2C);
    door[8] = 0;
}

extern u8 Game_door_count;
extern s16 D_8015C002[][6];
extern s16 D_8015C004[][6];

typedef struct { s16 x, y, z, pad; } Vec16_8010D448;

typedef struct {
    s32 image;
    s32 model;
    s16 x, y, z;
    u8 parts[2];
} Prop_8010D448;

typedef struct { u8 area, room; Prop_8010D448 *props; } PropList_8010D448;

typedef struct {
    u8 u0, v0, u1, v1;
    u16 width, height;
    s16 *cells;
} AreaScratch_8010D448;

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
} Object_8010D448;

typedef struct { u8 value; } Count_8010D448;

typedef struct { s16 x, z; } Offset_8010D448;

#define SCRATCH_8010D448 ((AreaScratch_8010D448 *)0x1F800040)

/* Looks up the list of two-part doors for this stage and area. At every map block in the grid whose model is on
   the list, makes the two halves as small objects of kind 0x2F, one door number for each pair. */
void Small_obj2F_doors_spawn(void) {
    extern PropList_8010D448 D_801109D4[];
    extern Offset_8010D448 Small_obj2F_offset_tbl[];
    Vec16_8010D448 pos;
    s32 i, n, x, cell;
    s32 left, right, top, bottom;
    s32 y, group, model;
    Prop_8010D448 *props = (Prop_8010D448 *)1;
    s32 found = 0;
    Object_8010D448 *object;

    for (i = 0; D_801109D4[i].area != 0xFF; i++) {
        if (((s8 *)&Game_stage_no)[0] == D_801109D4[i].area && ((s8 *)&Game_stage_no)[1] == D_801109D4[i].room) {
            props = D_801109D4[i].props;
            found = 1;
            break;
        }
    }
    if (found) {
        group = *(u8 *)&Game_door_count;
        left = SCRATCH_8010D448->u0;
        right = SCRATCH_8010D448->u1;
        top = SCRATCH_8010D448->v0;
        bottom = SCRATCH_8010D448->v1;
        for (y = top; y < bottom; y++) {
            for (x = left; x < right; x++) {
                cell = (SCRATCH_8010D448->cells + (x - left))[(y - top) * SCRATCH_8010D448->width];
                if (cell > 0) {
                    model = *((s32 *)slots[cell].value);
                    n = 0;
                    do {
                        if (props[n].model == model) {
                            for (i = 0; i < 2; i++) {
                                object = ((Object_8010D448 *(*)(void))Small_obj_alloc)();
                                if (object != NULL) {
                                    object->kind = 5;
                                    object->routine = 0x2F;
                                    object->stage = props[n].parts[i] >> 4;
                                    ((void (*)(void *, void *))Obj_model_set)(object, &object->stage);
                                    object->side = props[n].parts[i] & 0xF;
                                    object->group = group;
                                    pos = *(Vec16_8010D448 *)(0x8015C000 + cell * 12);
                                    object->x = (((Vec16_8010D448 *)(0x8015C000 + cell * 12))->x + props[n].x) + Small_obj2F_offset_tbl[object->side].x;
                                    object->z = Small_obj2F_offset_tbl[object->side].z + (D_8015C004[cell][0] + props[n].z);
                                    object->y = D_8015C002[cell][0] + props[n].y;
                                    object->matrix[0] = 0x1000;
                                    object->matrix[1] = 0;
                                    object->matrix[2] = 0x1000;
                                    object->matrix[3] = 0;
                                    object->matrix[4] = 0x1000;
                                    ((void (*)(s32, void *))RotMatrixY)(object->side << 10, object->matrix);
                                    object->cell = cell;
                                    object->model = ((s32 *)slots[cell].value);
                                    object->image = ((s32 (*)(s32))Model_find)(props[n].image);
                                }
                            }
                            group++;
                            ((Count_8010D448 *)&Game_door_count)->value++;
                        }
                        n++;
                    } while (props[n].image != 0);
                }
            }
        }
    }
}
#undef SCRATCH_8010D448

void *Sprite_queue_alloc();
extern s32 (*Effect11_mode_tbl[])();

/* Runs the mode. For a variant other than 0 it also queues a camera-facing sprite from
 * the record's colour, position, texture words and size. */
void Effect11_main(void *effect) {
    u32 clut_page;
    void *sprite;

    Effect11_mode_tbl[M2C_FIELD(effect, u8 *, 8)]();
    if (M2C_FIELD(effect, u8 *, 3) != 0) {
        sprite = Sprite_queue_alloc();
        M2C_FIELD(sprite, s32 *, 4) = (s32) M2C_FIELD(effect, s32 *, 0x18);
        M2C_FIELD(sprite, s32 *, 8) = (s32) M2C_FIELD(effect, s32 *, 0x1C);
        M2C_FIELD(sprite, s32 *, 0x10) = (s32) M2C_FIELD(effect, s32 *, 0x20);
        M2C_FIELD(sprite, s32 *, 0xC) = (s32) M2C_FIELD(effect, s32 *, 0x34);
        M2C_FIELD(sprite, s32 *, 0x14) = (s32) M2C_FIELD(effect, s32 *, 0x38);
        clut_page = M2C_FIELD(effect, u32 *, 0x3C);
        M2C_FIELD(sprite, s32 *, 0x1C) = (s32) (clut_page & 0xFFFF);
        M2C_FIELD(sprite, u32 *, 0x24) = (u32) (clut_page >> 0x10);
        M2C_FIELD(sprite, s32 *, 0x18) = (s32) M2C_FIELD(effect, u16 *, 0x24);
    }
}

/* Gives the piece 16 frames for its fade and goes to mode 1. Variant 0 also sets bit 1
 * of the first byte (the other variants are drawn by the entry routine). */
void Effect11_init(void *effect) {
    if (M2C_FIELD(effect, u8 *, 3) == 0) {
        M2C_FIELD(effect, u8 *, 0) = (u8) (M2C_FIELD(effect, u8 *, 0) | 2);
    }
    M2C_FIELD(effect, s16 *, 0x30) = 0x10;
    M2C_FIELD(effect, u8 *, 8) = (u8) (M2C_FIELD(effect, u8 *, 8) + 1);
}

/* Moves the piece under gravity; when it stops rising (y speed no longer negative) it
 * goes on to the fade. */
void Effect11_play(void *effect) {
    u16 speed_y;

    M2C_FIELD(effect, u16 *, 0x1C) = (u16) (M2C_FIELD(effect, u16 *, 0x1C) + M2C_FIELD(effect, u16 *, 0x28));
    speed_y = M2C_FIELD(effect, u16 *, 0x2A) + M2C_FIELD(effect, u16 *, 0x2E);
    M2C_FIELD(effect, u16 *, 0x2A) = speed_y;
    M2C_FIELD(effect, u16 *, 0x1E) = (u16) (M2C_FIELD(effect, u16 *, 0x1E) + speed_y);
    M2C_FIELD(effect, u16 *, 0x20) = (u16) (M2C_FIELD(effect, u16 *, 0x20) + M2C_FIELD(effect, u16 *, 0x2C));
    if ((s16) M2C_FIELD(effect, u16 *, 0x2A) >= 0) {
        M2C_FIELD(effect, u8 *, 8) = (u8) (M2C_FIELD(effect, u8 *, 8) + 1);
    }
}

#include "stage_spark_80114fb4.h"

/* Keeps moving the piece while its grey level drops to 0 over its remaining frames,
 * then goes to the next mode, which frees it. */
void Effect11_fade(Spark80114FB4 *piece) {
    s32 level;

    if (--piece->life == 0) {
        piece->routine++;
    }
    level = piece->life << 3;
    piece->color = (((level << 16)|0x2E000000)|(level << 8))|level;
    piece->x += piece->vx;
    piece->vy += piece->gravity;
    piece->y += piece->vy;
    piece->z += piece->vz;
}

/* Frees the effect record. The argument is passed through to Effect_free untouched. */
void Effect11_mode3(void) {
    Effect_free();
}

#include "stage_burst_115270.h"
extern BurstA115270 D_80110B3C[];
extern BurstB115270 D_80110BDC[];

/* Spawns `count` effects of kind 0x11 around `pos`, their directions spread round the circle from a
   random start. `kind` becomes their variant and picks which of two tables row `type` is read from. */
void Effect11_ring_spawn(s32 kind, s32 type, s32 count, u16 *pos) {
    s32 angle = rand() & 0xFFF;
    s32 step = 0x1000 / count;
    s32 i;
    u8 *piece;
    BurstA115270 *entry;

    for (i = 0; i < count; i++) {
        piece = Effect_alloc();
        if (piece != NULL) {
            piece[0] = 1;
            piece[2] = 0x11;
            piece[3] = kind;
            piece[0xC] = type;
            *(s32 *)(piece + 0x18) = 0x2E808080;
            *(u16 *)(piece + 0x1C) = pos[0];
            *(u16 *)(piece + 0x1E) = pos[1];
            *(u16 *)(piece + 0x20) = pos[2];
            if (kind != 0) {
                entry = (BurstA115270 *)&D_80110BDC[type];
                *(s32 *)(piece + 0x34) = ((BurstB115270 *)entry)->x8;
                *(s32 *)(piece + 0x38) = ((BurstB115270 *)entry)->xC;
                *(s32 *)(piece + 0x3C) = ((BurstB115270 *)entry)->x10;
            } else {
                entry = &D_80110B3C[type];
                *(s32 *)(piece + 0x14) = entry->x8;
                piece[0x22] = entry->xC;
                piece[0x23] = entry->xD;
            }
            *(s16 *)(piece + 0x28) = rsin(angle) * entry->radius >> 12;
            *(s16 *)(piece + 0x2C) = rcos(angle) * entry->radius >> 12;
            *(u16 *)(piece + 0x2A) = entry->y;
            *(u16 *)(piece + 0x2E) = entry->vz;
            *(u16 *)(piece + 0x24) = entry->life;
        }
        angle += step + (rand() & 0x3F);
    }
}

/* Spawns `count` pieces of effect 0x11 at `pos`, spread from `angle` to `end` with a
 * little noise. `type` picks the table row (speeds and picture) and `kind` which table.
 * No caller is known. */
void Effect11_arc_spawn(s32 kind, s32 type, s32 count, u16 *pos, s32 angle, s32 end) {
    s32 step = (end - angle) / count;
    s32 i;
    u8 *piece;
    BurstA115270 *entry;

    for (i = 0; i < count; i++) {
        piece = Effect_alloc();
        if (piece != NULL) {
            piece[0] = 1;
            piece[2] = 0x11;
            piece[3] = kind;
            piece[0xC] = type;
            *(s32 *)(piece + 0x18) = 0x2E808080;
            *(u16 *)(piece + 0x1C) = pos[0];
            *(u16 *)(piece + 0x1E) = pos[1];
            *(u16 *)(piece + 0x20) = pos[2];
            if (kind != 0) {
                entry = (BurstA115270 *)&D_80110BDC[type];
                *(s32 *)(piece + 0x34) = ((BurstB115270 *)entry)->x8;
                *(s32 *)(piece + 0x38) = ((BurstB115270 *)entry)->xC;
                *(s32 *)(piece + 0x3C) = ((BurstB115270 *)entry)->x10;
            } else {
                entry = &D_80110B3C[type];
                *(s32 *)(piece + 0x14) = entry->x8;
                piece[0x22] = entry->xC;
                piece[0x23] = entry->xD;
            }
            *(s16 *)(piece + 0x28) = rsin(angle) * entry->radius >> 12;
            *(s16 *)(piece + 0x2C) = rcos(angle) * entry->radius >> 12;
            *(u16 *)(piece + 0x2A) = entry->y;
            *(u16 *)(piece + 0x2E) = entry->vz;
            *(u16 *)(piece + 0x24) = entry->life;
        }
        angle += step + (rand() & 0x3F);
    }
}

/* Entry: runs the mode routine. */
void Effect18_main(u8 *obj) {
    Effect18_mode_tbl[obj[0x8]](obj);
}

#include "stage_spark.h"
extern SparkDef Effect18_line_tbl[];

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

/* Frees the effect record. The argument is passed through to Effect_free untouched. */
void Effect18_free(void) {
    Effect_free();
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
void Eve_work13_main(u8 *obj) {
    Eve_work13_mode_tbl[obj[0x8]](obj);
}

extern u16 Game_stage_vars;

/* Goes to mode 2 unless this is story phase 3 and not all six boxes are done, else to mode 1. */
void Eve_work13_init(u8 *actor) {
    if (Game_story_phase != 3 || Game_stage_vars == 0x3F) {
        actor[8] = 2;
    } else {
        actor[8] = 1;
        actor[9] = 0;
        actor[10] = 0;
        actor[11] = 0;
    }
}

/* Runs the routine for the action byte. */
void Eve_work13_play(u8 *obj) {
    Eve_work13_act_tbl[obj[0x9]](obj);
}

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - event step */
} EVE_WORK;
/* Closes the event work. */
void Eve_work13_free(EVE_WORK *work) {
    Close_EVE_WORK(work);
}

extern s32 (*Eve_work13_check_tbl[])();
extern s32 Eve_work13_flag_tbl[];
extern u8 Eve_work13_box_tbl[];
s32 Eve_work13_box_check(u8 *actor, u8 *box);

/* Action 0: finds which of six boxes of map cells holds the player. If that box is not done, its
   test passes and its story flag is off, starts action 1 (boxes 0 and 1) or action 2 (the others). */
void Eve_work13_act_wait(u8 *actor) {
    s8 i = 0;

    if (Game_story_phase != 3 || Game_stage_vars == 0x3F) {
        actor[8] = 2;
        return;
    }
    *(s8 *)(actor + 0xC) = -1;
    *(s16 *)(actor + 0x14) = *(s16 *)&Player_pos >> 9;
    *(s16 *)(actor + 0x18) = *(s16 *)&Player_pos_z >> 9;
    for (; i < 6; i++) {
        if (Eve_work13_box_check(actor, &Eve_work13_box_tbl[i * 4])) {
            *(s8 *)(actor + 0xC) = i;
            break;
        }
    }
    if (*(s8 *)(actor + 0xC) != -1 && !((Game_stage_vars >> *(s8 *)(actor + 0xC)) & 1)) {
        if (Eve_work13_check_tbl[*(s8 *)(actor + 0xC)](actor) && !Sce_flag_test(Eve_work13_flag_tbl[*(s8 *)(actor + 0xC)])) {
            if ((3 >> *(s8 *)(actor + 0xC)) & 1) {
                actor[9] = 1;
            } else {
                actor[9] = 2;
            }
            actor[0xA] = 0;
        }
    }
}

extern u8 Eve_work13_box_tbl[];
extern u8 Eve_work13_message_tbl[];
extern s32 Player_pos_z;

/* Action 1: if the player is still in the box, shows the box's message in window 0 with player status
   flag 0x40 held, and marks the box done in the stage variable. */
void Eve_work13_act_message(u8 *actor) {
    switch (actor[10]) {
    case 0:
        if (!(Moji_flag & 0x08000000)) {
            *(u16 *)(actor + 0x14) = (s16)*(u16 *)&Player_pos >> 9;
            *(u16 *)(actor + 0x18) = (s16)*(u16 *)&Player_pos_z >> 9;
            if (Eve_work13_box_check(actor, &Eve_work13_box_tbl[*(s8 *)(actor + 0xC) * 4])) {
                actor[10]++;
            } else {
                actor[9] = 0;
                actor[10] = 0;
            }
        }
        break;
    case 1:
        MojiTaskExec2(0, Eve_work13_message_tbl[*(s8 *)(actor + 0xC)]);
        Player_status_flag |= 0x40;
        { u16 *seen = &Game_stage_vars; *seen |= 1 << *(s8 *)(actor + 0xC); }
        actor[10]++;
        break;
    case 2:
        if (!(Moji_flag & 0x08000000)) {
            Player_status_flag &= 0xBF;
            actor[9] = 0;
            actor[10] = 0;
        }
        break;
    }
}

/* Action 2: as action 1 but in message window 4 and without the player status flag. */
void Eve_work13_act_message_window4(u8 *actor) {
    switch (actor[10]) {
    case 0:
        if (!(Moji_flag & 0x00800000)) {
            *(u16 *)(actor + 0x14) = (s16)*(u16 *)&Player_pos >> 9;
            *(u16 *)(actor + 0x18) = (s16)*(u16 *)&Player_pos_z >> 9;
            if (Eve_work13_box_check(actor, &Eve_work13_box_tbl[*(s8 *)(actor + 0xC) * 4])) {
                actor[10]++;
            } else {
                actor[9] = 0;
                actor[10] = 0;
            }
        }
        break;
    case 1:
        MojiTaskExec2(4, Eve_work13_message_tbl[*(s8 *)(actor + 0xC)]);
        { u16 *seen = &Game_stage_vars; *seen |= 1 << *(s8 *)(actor + 0xC); }
        actor[10]++;
        break;
    case 2:
        if (!(Moji_flag & 0x00800000)) {
            actor[9] = 0;
            actor[10] = 0;
        }
        break;
    }
}

/* Tests whether the object's X,Z bytes at 0x14 and 0x18 lie in a box {x, z, width, depth}. */
s32 Eve_work13_box_check(u8 *actor, u8 *box) {
    if (((u16)((s8)*(u16 *)(actor + 0x14) - (s8)box[0]) < (u16)box[2]) &&
        ((u16)((s8)*(u16 *)(actor + 0x18) - (s8)box[1]) < (u16)box[3])) {
        return 1;
    } else {
        return 0;
    }
}

/* The test of box 5: passes until story flags 0x604, 0x605 and 0x606 are all set. */
s32 Eve_work13_box5_check(void) {
    if (Sce_flag_test(0x604) && Sce_flag_test(0x605) && Sce_flag_test(0x606)) {
        return 0;
    }
    return 1;
}

/* A box test that always passes. */
s32 Eve_work13_box_open_check(void) {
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

