#include "common.h"
#include "stage_actor_update.h"
#include "stage_spawn_actor.h"
#include "stage_npc.h"
#include "stage_npc_actor.h"
#include "stage_talk_update.h"
#include "stage_face_track.h"
#include "stage_face_anim.h"
#include "stage_hazard.h"
#include "stage_projectile.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"
#include "auto_draft.h"

/* The dispatcher reads a byte index and passes the original work pointer
 * to the selected handler. Work layouts vary between tables. */
extern void (*Scene43_step_tbl[])(u8 *);
extern void (*Scene44_step_tbl[])(u8 *);
extern void (*Scene45_step_tbl[])(u8 *);
extern void (*D_80130514[])(u8 *);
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
extern void (*Actor3D_mode_tbl[])(u8 *);
extern void (*D_80131E80[])(u8 *);
extern void (*D_80131EDC[])(u8 *);
extern void (*Actor5D_act_tbl[])(u8 *);
extern void (*Big_actor11_mode_tbl[])(u8 *);
extern void (*D_80132B08[])(u8 *);
extern void (*Shot05_mode_tbl[])(u8 *);
extern void (*Shot09_mode_tbl[])(u8 *);
extern void (*Shot30_mode_tbl[])(u8 *);
extern void (*Shot32_mode_tbl[])(u8 *);
extern void (*Shot33_mode_tbl[])(u8 *);
extern void (*Small_obj00_mode_tbl[])(u8 *);
extern void (*D_8013323C[])(u8 *);
extern void (*D_801335C8[])(u8 *);
extern void (*D_801335DC[])(u8 *);
extern void (*D_801335FC[])(u8 *);
extern void (*D_80133678[])(u8 *);
extern void (*D_80133690[])(u8 *);
extern void (*Effect0F_mode_tbl[])(u8 *);
extern void (*D_80138CF8[])(u8 *);
extern void (*D_80138CFC[])(u8 *);
extern void (*Effect18_mode_tbl[])(u8 *);
extern void (*D_80138D74[])(u8 *);
extern void (*D_80138D88[])(u8 *);
extern void (*D_80138D94[])(u8 *);
extern void (*D_80138DA4[])(u8 *);
extern void (*D_80138DB0[])(u8 *);
extern void (*D_80138DBC[])(u8 *);
extern void (*Effect1D_mode_tbl[])(u8 *);
extern void (*Effect1E_mode_tbl[])(u8 *);
extern void (*Eve_work04_mode_tbl[])(u8 *);

/* Preserve the original order and boundaries while replacing these stubs. */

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

#include "stage_area_image.h"

extern s8 Game_area_no;
extern u8 Scene_work[];
extern struct PL_WORK2 Player_work;
extern u8 Area_change_pos_from_list;
extern u8 D_800C4C49;
extern s32 D_8012CF28[];
extern s32 D_8012DAFC[];
extern s32 D_8012E0E0[];
extern s32 D_8012E4CC[];
extern u8 D_8012E510[][40];
extern u8 D_8012E7B8[][8];
extern s32 D_8012E810[];
extern AreaImage Map_area_grids[];
void Pl00_shot_enable_off(void *);
void Pl00_shot_enable_on(void *);
void Bg_init(s32);
void Obj_list_create(s32, s32);
void Area_look_load(void *, void *);
void Area_map_set(s32);

/* Sets up the area being entered: background layers, map grid into the scratchpad, the
   player's weapons (byte 0x44E is set to 1; but in areas 2, 0xB and 0xF during a scene
   other than number 0, weapons 0 and 1 are put in, loaded again and byte 0x44E is set to
   -1), the exit list, the placed objects, the block looks and the on-screen map. Then runs
   the last part of the set-up. */
void Stage_area_enter(void) {
    s8 *areaPtr;
    u8 *player;
    s8 area;
    PictureScratch *scratch = (PictureScratch *)0x1F800040;
    u8 width, height, u, v;
    s32 image;
    s32 address = 0x8015C000;

    areaPtr = &Game_area_no;
    Bg_init(D_8012DAFC[*areaPtr]);
    area = *areaPtr;
    width = Map_area_grids[area].width;
    scratch->width = width;
    height = Map_area_grids[area].height;
    scratch->height = height;
    u = Map_area_grids[area].u;
    scratch->u0 = u;
    v = Map_area_grids[area].v;
    scratch->u1 = width + u;
    scratch->v0 = v;
    scratch->v1 = height + v;
    image = Map_area_grids[area].address;
    scratch->address = address;
    scratch->image = image;
    player = (u8 *)&Player_work;
    switch (area) {
    case 2:
    case 0xB:
    case 0xF:
        if (Scene_work[0] != 0 && D_800C4C49 != 0) {
            *(s8 *)(player + 0x44E) = -1;
            player[0x170] = 0;
            player[0x171] = 1;
            Pl00_shot_enable_off(player);
            Pl00_shot_enable_on(player);
            break;
        }
    default:
        *(s8 *)(player + 0x44E) = 1;
        break;
    }
    areaPtr = &Game_area_no;
    *(s32 *)0x1F800050 = D_8012E4CC[*areaPtr];
    Obj_list_create(D_8012E0E0[*areaPtr], *(s8 *)&Area_change_pos_from_list);
    Area_look_load(D_8012E7B8[D_8012E810[*areaPtr]], D_8012E510[*areaPtr]);
    Area_map_set(D_8012CF28[*areaPtr]);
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
extern void (**D_8012E8DC[])(void *);
/* Runs the area's own routine, picked by story phase and then area, on the area
   routine's work record. */
void Stage_event_check(void) {
    D_8012E8DC[Game_story_phase][Game_area_no](&Sce_area_work);
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_phase_advance();
M2C_UNK Sce_event_start(M2C_UNK);

/* Area routine run by step (byte 4). While story flag 0x7B0 is set it only starts scene 0 (walk
 * through an exit). Otherwise, in story phase 8, it waits for story flag 0x56 and then advances the phase. */
void St1A_area0_run(u8 *work) {
    if (Sce_flag_test(0x7B0) != 0) {
        Sce_event_start(0);
        return;
    }
    switch (work[4]) {
    case 0:
        if (Game_story_phase == 8) {
            work[4] = 1;
        } else {
            work[4] = 0xFF;
        }
        break;
    case 1:
        if (Sce_flag_test(0x56) != 0) {
            Sce_phase_advance();
            work[4] = 0xFF;
        }
        break;
    }
}

typedef struct { u8 b[8]; } EventPos;
extern EventPos D_80100004;
M2C_UNK Sce_flag_on(M2C_UNK);
extern void Map_block_model_set(s32, s32);
s32 Map_cell_get(u16 *);

/* Area routine run by step (byte 4); story flag 0x7B0 starts scene 0 instead. If flag 0x35 is set, changes the
 * model of the map block at a fixed point. If not, waits for flag 0x604, then sets 0x35 and starts scene 0x43. */
void St1A_area1_run(u8 *work) {
    EventPos pos = D_80100004;

    if (Sce_flag_test(0x7B0) != 0) {
        Sce_event_start(0);
        return;
    }
    switch (work[4]) {
    case 0:
        if (Sce_flag_test(0x35) != 0) {
            Map_block_model_set(Map_cell_get((u16 *)&pos), 0x31500);
            work[4] = 0xFF;
        } else {
            work[4] = 1;
        }
        break;
    case 1:
        if (Sce_flag_test(0x604) != 0) {
            Sce_flag_on(0x35);
            Sce_event_start(0x43);
            work[4] = 0xFF;
        }
        break;
    }
}

M2C_UNK Sce_actor_spawn_table(M2C_UNK *);
extern M2C_UNK D_8012E944;

/* Area routine run by step (byte 4); flag 0x7B0 starts scene 0. Unless story flag 0x57 is already set,
 * spawns a table of scene actors, waits for 0x57 and starts scene 0x44. (It sets 0x57 again, already set.) */
void St1A_area2_run(u8 *work) {
    if (Sce_flag_test(0x7B0) != 0) {
        Sce_event_start(0);
        return;
    }
    switch (work[4]) {
    case 0:
        if (Sce_flag_test(0x57) != 0) {
            work[4] = 0xFF;
        } else {
            Sce_actor_spawn_table(&D_8012E944);
            work[4] = 1;
        }
        break;
    case 1:
        if (Sce_flag_test(0x57) != 0) {
            Sce_flag_on(0x57);
            Sce_event_start(0x44);
            work[4] = 0xFF;
        }
        break;
    }
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_event_start(M2C_UNK);

/* Area routine of an area with nothing of its own: starts scene 0 while story flag
 * 0x7B0 is set, which the exit code does when a flagged exit is taken. */
void func_80100C24(void) {
    if (Sce_flag_test(0x7B0) != 0) {
        Sce_event_start(0);
    }
}

/* Does nothing. */
void func_80100C54(void) {
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_event_start(M2C_UNK);

/* Area routine of an area with nothing of its own: starts scene 0 while story flag
 * 0x7B0 is set, which the exit code does when a flagged exit is taken. */
void func_80100C5C(void) {
    if (Sce_flag_test(0x7B0) != 0) {
        Sce_event_start(0);
    }
}

/* Does nothing. */
void func_80100C8C(void) {
}

/* Does nothing. */
void func_80100C94(void) {
}

/* Does nothing. */
void func_80100C9C(void) {
}

/* Does nothing. */
void func_80100CA4(void) {
}

/* Does nothing. */
void func_80100CAC(void) {
}

/* Does nothing. */
void func_80100CB4(void) {
}

/* Does nothing. */
void func_80100CBC(void) {
}

/* Does nothing. */
void func_80100CC4(void) {
}

/* Does nothing. */
void func_80100CCC(void) {
}

M2C_UNK Screen_fade_start(M2C_UNK);
M2C_UNK Sound_fade_request(M2C_UNK);

/* Area routine run by step (byte 4). Waits for story flag 0x58 and starts scene 0x45. On an entry with
 * 0x58 already set it waits instead for flag 0x6C, fades the sound and screen out and starts scene 0x46. */
void St1A_area15_run(u8 *work) {
    switch (work[4]) {
    case 0:
        if (Sce_flag_test(0x58) == 0) {
            work[4] = 1;
        } else if (Sce_flag_test(0x6C) != 0) {
            work[4] = 0xFF;
        } else {
            work[4] = 2;
        }
        break;
    case 1:
        if (Sce_flag_test(0x58) != 0) {
            Sce_flag_on(0x58);
            Sce_event_start(0x45);
            work[4] = 0xFF;
        }
        break;
    case 2:
        if (Sce_flag_test(0x6C) != 0) {
            Sce_flag_on(0x6C);
            Sound_fade_request(0x10);
            Screen_fade_start(0xE);
            Sce_event_start(0x46);
            work[4] = 0xFF;
        }
        break;
    }
}

/* Does nothing. */
void func_80100DB8(void) {
}

/* Scene 0x43: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene43_main(u8 *scene) {
    Scene43_step_tbl[scene[0x4]](scene);
}

#include "stage_cutscene_player.h"
M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);
M2C_UNK Sce_camera_start(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Sce_actor_spawn(M2C_UNK *);
M2C_UNK Sce_camera_move();
M2C_UNK Sce_cue_update();
M2C_UNK Sce_file_load(M2C_UNK, M2C_UNK, M2C_UNK);
s32 Pl_control_take_try(struct PL_WORK2 *);
extern s8 Player_mode;
extern s8 Player_action;
extern M2C_UNK *Sce_camera_script;
extern M2C_UNK Scene43_actor_tbl;
extern M2C_UNK Scene43_camera_script;
extern M2C_UNK Scene43_cue_tbl;
extern u16 Scene43_block_pos;
extern s16 Scene43_block_no;
extern u16 Scene43_block_y;
extern u16 D_8015C002[][6];

/* Scene 0x43, step 0: once the player can be stopped, frees most live objects, notes the height
 * of the map block at x 0 and z 0x200 and takes the player over; then loads disc file 0xBC,
 * starts the camera script and the cue list, puts the player at x 0 and z 0 facing 0x800,
 * spawns the first scene entry and goes to step 1. Flag bit 0x80 (no skipping) is on until
 * the first cue ends. */
void Scene43_cue_start(u8 *scene) {
    CutscenePlayer *player = (CutscenePlayer *)&Player_work;

    switch (scene[5]) {
    case 0:
        if (Pl_control_take_try((struct PL_WORK2 *)player) != 0) {
            Obj_work_flag_change(0x15E, 0x80);
            scene[0xA] = 0x80;
            Scene43_block_no = Map_cell_get(&Scene43_block_pos);
            Scene43_block_y = D_8015C002[Scene43_block_no][0];
            Player_mode = 3;
            Player_action = 0;
            scene[5]++;
        }
        break;
    case 1:
        Sce_file_load(0xBC, 1, 1);
        scene[5]++;
    case 2:
        Sce_camera_start(0, 0, 0);
        Sce_camera_script = &Scene43_camera_script;
        *(M2C_UNK **)(scene + 0xA4) = &Scene43_cue_tbl;
        *(s32 *)(scene + 0xC) = 0;
        player->mode = 3;
        player->step = 1;
        player->rotY = -1;
        player->velY = 0xFFFF0000;
        player->aimY = 0x800;
        player->rotX = 0;
        player->rotZ = 0;
        player->velX = 0;
        player->velZ = 0;
        player->aimX = 0;
        player->aimZ = 0;
        player->timer = 0x30;
        player->flags |= 0x10;
        Sce_actor_spawn(&Scene43_actor_tbl);
        scene[4] = 1;
        scene[5] = 0;
        scene[6] = 0;
        scene[7] = 0;
        Sce_camera_move();
        Sce_cue_update();
        break;
    }
}

s32 Sce_skip_check();

/* Scene 0x43, step 1: runs the current cue's routine, the camera and the cue clocks. Byte 5 says
 * how: 1 lets a skip fade the screen out and go to step 2 (unless flag bit 0x80 is set); 0 and 2
 * do not; 3 is like 1 and goes to the next step once the cue's shot number is 0xFF. A skip press
 * sets flag bit 0. */
void Scene43_cue_run(u8 *scene) {
    switch (scene[5]) {
    case 0:
    case 2:
        (*(void (**)(u8 *))(*(u8 **)(scene + 0xA4) + 4))(scene);
        Sce_camera_move();
        break;
    case 1:
    run:
        (*(void (**)(u8 *))(*(u8 **)(scene + 0xA4) + 4))(scene);
        if (!(scene[0xA] & 0x80) && (scene[0xA] & 1)) {
            Screen_fade_start(8);
            scene[4] = 2;
            scene[5] = 0;
        }
        Sce_camera_move();
        break;
    case 3:
        if (scene[8] != 0xFF) {
            goto run;
        }
        scene[5] = 0;
        scene[4]++;
        Sce_camera_move();
        break;
    }
    if (Sce_skip_check() != 0) {
        scene[0xA] |= 1;
    }
    Sce_cue_update();
}

extern void Sound_call(s32, s32, s32);
M2C_UNK Cd_xa_control(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Draw_scale_1();
M2C_UNK Camera_reset();
M2C_UNK Pl_control_return(struct PL_WORK2 *);
extern s16 Screen_fade_state;
extern s8 Camera_mode;
extern u8 Player_status_flag;
extern s8 D_800B5318;
extern s8 D_800B5319;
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
extern s16 Area_change_pos;
extern s16 Area_change_pos_y;
extern s16 Area_change_pos_z;
extern s16 Area_change_heading;
extern s8 Area_change_state;
extern u8 Area_change_stage_no;
extern u8 Area_change_area_no;
extern u8 Area_change_fade_in;
extern u8 Area_change_fade_out;

/* Scene 0x43, step 2: when the fade is over, puts the player and camera back to normal (after a
 * skip it also restores the map block's height and model); then asks for a change to stage 0x1A
 * area 1 and ends the scene. */
void Scene43_end(u8 *scene) {
    u8 *player = (u8 *)&Player_work;

    switch (scene[5]) {
    case 0:
        if (Screen_fade_state == 0) {
            Obj_work_flag_change(0x156, 0x80);
            Player_mode = 3;
            Player_action = 1;
            Player_place_y = -1;
            Player_place_x = 0;
            Player_place_z = 0x800;
            Player_place_y_fixed = 0xFFFF0000;
            Player_place_x_fixed = 0;
            Player_place_z_fixed = 0x08000000;
            Player_place_rot_z = 0;
            Player_place_rot_x = 0;
            Player_place_heading = 0x800;
            Player_place_anim = 0;
            D_800B5318 = 0;
            D_800B5319 = 0;
            *player |= 2;
            Player_status_flag |= 0x10;
            Draw_scale_1();
            Camera_mode = 1;
            Camera_reset();
            Cd_xa_control(0, 1, 0);
            if (scene[0xA] & 1) {
                D_8015C002[Scene43_block_no][0] = Scene43_block_y;
                Map_block_model_set(Scene43_block_no, 0x31500);
            }
            Pl_control_return((struct PL_WORK2 *)player);
            scene[5]++;
        }
        break;
    case 1:
        Area_change_state = 2;
        Area_change_stage_no = 0x1A;
        Area_change_area_no = 1;
        Area_change_pos_y = -1;
        Area_change_pos_z = 0x800;
        Area_change_heading = 0x800;
        Area_change_pos = 0;
        Area_change_pos_from_list = 0;
        Area_change_fade_out = 0xFF;
        Area_change_fade_in = 1;
        Sound_call(0x2D, 0, 0);
        scene[0] = 0;
        break;
    }
}

s32 Cd_read_sync2();
M2C_UNK Cd_xa_play(M2C_UNK);
s32 Cd_reading_check();
M2C_UNK Sce_cue_next();

/* Cue, shot 0 part 0: waits for the disc read, starts XA clip 0x20000017 once the cue is 0x96
 * frames old, and when the drive is reading it allows skipping and moves to the next cue. */
void Scene43_cue_0_0(u8 *scene) {
    switch (scene[6]) {
    case 0:
        if (Cd_read_sync2() == 0) {
            scene[6]++;
        }
        break;
    case 1:
        if (*(s32 *)(scene + 0x10) >= 0x96) {
            Cd_xa_play(0x20000017);
            scene[6]++;
        }
        break;
    case 2:
        if (Cd_reading_check() != 0) {
            scene[5] = 1;
            scene[6] = 0;
            scene[0xA] &= 0x7F;
            Sce_cue_next();
        }
        break;
    }
}

/* Does nothing. */
void func_801013D4(void) {
}

/* Cue, shot 0 part 2: on its first frame gives the map block model 0x70000 and spawns scene
 * entries 1 to 10. */
void Scene43_cue_0_2(u8 *scene) {
    s8 i = 1;

    if (*(s32 *)(scene + 0x10) == 0) {
        Map_block_model_set(Scene43_block_no, 0x70000);
        do {
            Sce_actor_spawn((M2C_UNK *)((u8 *)&Scene43_actor_tbl + i * 0x14));
        } while (++i < 11);
    }
}

/* Cue routine: on its first frame clears bit 0x02 of the player's byte 0, which stops the player
 * being drawn. */
void Scene43_cue_0_3(u8 *scene) {
    if (*(s32 *)(scene + 0x10) == 0) {
        u8 *player = (u8 *)&Player_work;

        *player &= 0xFD;
    }
}

/* Does nothing. */
void func_80101494(void) {
}

/* Does nothing. */
void func_8010149C(void) {
}

void *Effect_alloc(void);

/* Cue, shot 0 part 6: on its first frame spawns 32 effects of kind 0x1C variant 1 (numbered in
 * byte 0xD), stops drawing the slot 3 object and spawns scene entries 11 to 13. */
void Scene43_cue_0_6(u8 *scene) {
    s8 i = 0;
    u8 *effect;

    if (*(s32 *)(scene + 0x10) == 0) {
        do {
            effect = Effect_alloc();
            if (effect != 0) {
                effect[0] = 1;
                effect[2] = 0x1C;
                effect[3] = 1;
                effect[0xC] = 0;
                effect[0xD] = i;
            }
        } while (++i < 0x20);
        **(u8 **)(scene + 0x30) &= 0xFD;
        i = 0xB;
        do {
            Sce_actor_spawn((M2C_UNK *)((u8 *)&Scene43_actor_tbl + i * 0x14));
        } while (++i < 0xE);
    }
}

/* Cue, shot 0 part 7: on its first frame stops drawing the objects of scene slots 4 to 9. */
void Scene43_cue_0_7(u8 *scene) {
    s8 i;

    if (*(s32 *)(scene + 0x10) == 0) {
        i = 4;
        do {
            **(s8 **)(scene + 0x24 + i * 4) &= ~2;
        } while (++i < 0xA);
    }
}

/* Does nothing. */
void func_801015E4(void) {
}

/* Does nothing. */
void func_801015EC(void) {
}

/* Does nothing. */
void func_801015F4(void) {
}

/* Does nothing. */
void func_801015FC(void) {
}

/* Does nothing. */
void func_80101604(void) {
}

/* Cue, shot 0 part 13: places the slot 11 actor, waits until the cue is 0x96 frames old, then
 * moves the map block and the slot 1, 2 and 10 objects down by 4 a frame until frame 0x116. Then
 * it hides those objects and gives the block back its old height and model 0x31500. */
void Scene43_cue_0_13(u8 *scene) {
    u8 state;

    if (*(s32 *)(scene + 0x10) == 0) {
        u8 *actor = *(u8 **)(scene + 0x50);

        *(s16 *)(actor + 0x16) = -1;
        *(s16 *)(actor + 0x18) = -0xC0;
        *(s32 *)(actor + 0x20) = 0xFFFF0000;
        *(s16 *)(actor + 0x14) = 0;
        *(s32 *)(actor + 0x1C) = 0;
        *(s32 *)(actor + 0x24) = 0xFF400000;
        *(s16 *)(actor + 0x58) = 0;
        *(s16 *)(actor + 0x54) = 0;
        *(s16 *)(actor + 0x56) = 0;
        scene[6] = 0;
    }
    state = scene[6];
    switch (state) {
    case 0:
        if (*(s32 *)(scene + 0x10) == 0x96) {
            scene[6] = state + 1;
        }
        break;
    case 1:
        D_8015C002[Scene43_block_no][0] += 4;
        *(u16 *)(*(u8 **)(scene + 0x28) + 0x3A) += 4;
        *(u16 *)(*(u8 **)(scene + 0x2C) + 0x3A) += 4;
        *(u16 *)(*(u8 **)(scene + 0x4C) + 0x3A) += 4;
        if (*(s32 *)(scene + 0x10) == 0x116) {
            scene[6]++;
        }
        break;
    case 2:
        **(s8 **)(scene + 0x28) &= ~2;
        **(s8 **)(scene + 0x2C) &= ~2;
        **(s8 **)(scene + 0x4C) &= ~2;
        D_8015C002[Scene43_block_no][0] = Scene43_block_y;
        Map_block_model_set(Scene43_block_no, 0x31500);
        scene[6]++;
        break;
    }
}

/* Does nothing. */
void func_801017F4(void) {
}

/* Does nothing. */
void func_801017FC(void) {
}

/* Does nothing. */
void func_80101804(void) {
}

/* Does nothing. */
void func_8010180C(void) {
}

/* Does nothing. */
void func_80101814(void) {
}

/* Does nothing. */
void func_8010181C(void) {
}

/* Does nothing. */
void func_80101824(void) {
}

/* Cue, shot 0 part 21: on its first frame puts the slot 0 actor at x 0, y -1, z -0x200, facing
 * 0x800. */
void Scene43_cue_0_21(void *scene) {
    void *actor;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        actor = M2C_FIELD(scene, void **, 0x24);
        M2C_FIELD(actor, s16 *, 0x16) = -1;
        M2C_FIELD(actor, s16 *, 0x18) = -0x200;
        M2C_FIELD(actor, s32 *, 0x20) = 0xFFFF0000;
        M2C_FIELD(actor, s32 *, 0x24) = 0xFE000000;
        M2C_FIELD(actor, s16 *, 0x14) = 0;
        M2C_FIELD(actor, s32 *, 0x1C) = 0;
        M2C_FIELD(actor, s16 *, 0x58) = 0;
        M2C_FIELD(actor, s16 *, 0x54) = 0;
        M2C_FIELD(actor, s16 *, 0x56) = 0x800;
        M2C_FIELD(scene, s8 *, 6) = 0;
    }
}

/* Does nothing. */
void func_80101884(void) {
}

/* Does nothing. */
void func_8010188C(void) {
}

/* Does nothing. */
void func_80101894(void) {
}

/* Cue, shot 0 part 25: on its first frame puts the slot 11 actor at x 0, y -1, z 0x400, heading 0,
 * and spawns scene entries 14 to 17. */
void Scene43_cue_0_25(u8 *scene) {
    s8 i = 0xE;

    if (*(s32 *)(scene + 0x10) == 0) {
        u8 *actor = *(u8 **)(scene + 0x50);

        *(s16 *)(actor + 0x16) = -1;
        *(s16 *)(actor + 0x18) = 0x400;
        *(s32 *)(actor + 0x20) = 0xFFFF0000;
        *(s16 *)(actor + 0x14) = 0;
        *(s32 *)(actor + 0x1C) = 0;
        *(s32 *)(actor + 0x24) = 0x04000000;
        *(s16 *)(actor + 0x58) = 0;
        *(s16 *)(actor + 0x54) = 0;
        *(s16 *)(actor + 0x56) = 0;
        do {
            Sce_actor_spawn((M2C_UNK *)((u8 *)&Scene43_actor_tbl + i * 0x14));
        } while (++i < 0x12);
    }
}

/* Does nothing. */
void func_8010194C(void) {
}

#include "stage_spark_effect.h"
extern void Scene43_flash_draw(s32, s32);

/* Cue, shot 0 part 27: on its first frame spawns three effects of kind 0x1C for each object of
 * scene slots 14 to 17 (one of variant 3 and two of variant 4; byte 0xC takes the object's id).
 * From frame 5 of the cue it draws the level 0 screen flash. */
void Scene43_cue_0_27(u8 *scene) {
    u8 i;
    s32 offset;
    SparkSource *object;
    SparkEffect *effect;

    if (*(s32 *)(scene + 0x10) == 0) {
        for (i = 0; i < 4; i++) {
            offset = i * 4;
            object = *(SparkSource **)(scene + offset + 0x5C);
            effect = Effect_alloc();
            if (effect != 0) {
                effect->active = 1;
                effect->type = 0x1C;
                effect->kind = 3;
                effect->id = object->id;
                effect->index = 0;
            }
            effect = Effect_alloc();
            if (effect != 0) {
                effect->active = 1;
                effect->type = 0x1C;
                effect->kind = 4;
                effect->id = object->id;
                effect->index = i;
                effect->side = 0;
            }
            effect = Effect_alloc();
            if (effect != 0) {
                effect->active = 1;
                effect->type = 0x1C;
                effect->kind = 4;
                effect->id = object->id;
                effect->index = i;
                effect->side = 1;
            }
        }
    }
    if (*(s32 *)(scene + 0x10) >= 5) {
        Scene43_flash_draw((s32)scene, 0);
    }
}

/* Cue, shot 0 part 28: draws the level 0 screen flash from frame 5 of the cue. */
void Scene43_cue_0_28(u8 *scene) {
    if (*(s32 *)(scene + 0x10) >= 5) {
        Scene43_flash_draw((s32)scene, 0);
    }
}

#ifndef STAGE_SPARK_EFFECT_H
#define STAGE_SPARK_EFFECT_H
#include "types.h"
typedef struct {
    u8 active;
    u8 pad1;
    u8 type;
    u8 kind;
    u8 pad4[8];
    u8 id;
    u8 index;
    u8 side;
} SparkEffect;
typedef struct {
    u8 pad0;
    u8 id;
} SparkSource;
#endif

/* Cue, shot 0 part 29: on its first frame spawns effect 0x1C variant 2, number 0, for the slot 0
 * actor; draws the level 0 screen flash every frame. */
void Scene43_cue_0_29(u8 *scene) {
    SparkEffect *effect;
    SparkSource *object;

    if (*(s32 *)(scene + 0x10) == 0) {
        effect = Effect_alloc();
        if (effect != 0) {
            object = *(SparkSource **)(scene + 0x24);
            effect->active = 1;
            effect->type = 0x1C;
            effect->kind = 2;
            effect->id = object->id;
            effect->index = 0;
        }
    }
    Scene43_flash_draw((s32)scene, 0);
}

/* Cue, shot 0 part 30: draws the level 1 screen flash every frame. */
void Scene43_cue_0_30(s32 scene) {
    Scene43_flash_draw(scene, 1);
}

/* Cue, shot 0 part 31: draws the level 2 screen flash every frame. */
void Scene43_cue_0_31(s32 scene) {
    Scene43_flash_draw(scene, 2);
}

#ifndef STAGE_SPARK_EFFECT_H
#define STAGE_SPARK_EFFECT_H
typedef struct {
    u8 active;
    u8 pad1;
    u8 type;
    u8 kind;
    u8 pad4[8];
    u8 id;
    u8 index;
    u8 side;
} SparkEffect;
typedef struct {
    u8 pad0;
    u8 id;
} SparkSource;
#endif

/* Cue, shot 0 part 32: like part 29 with effect number 1: spawns effect 0x1C variant 2 for the
 * slot 0 actor once, and draws the level 0 screen flash every frame. */
void Scene43_cue_0_32(u8 *scene) {
    SparkEffect *effect;
    SparkSource *object;

    if (*(s32 *)(scene + 0x10) == 0) {
        effect = Effect_alloc();
        if (effect != 0) {
            object = *(SparkSource **)(scene + 0x24);
            effect->active = 1;
            effect->type = 0x1C;
            effect->kind = 2;
            effect->id = object->id;
            effect->index = 1;
        }
    }
    Scene43_flash_draw((s32)scene, 0);
}

/* Cue, shot 0 part 33: moves the slot 11 actor 3 units a frame along z. */
void Scene43_cue_0_33(void *scene) {
    u16 z;
    void *actor;

    actor = M2C_FIELD(scene, void **, 0x50);
    z = M2C_FIELD(actor, u16 *, 0x18) + 3;
    M2C_FIELD(actor, u16 *, 0x18) = z;
    M2C_FIELD(actor, s32 *, 0x24) = (s32) (z << 0x10);
}

typedef struct {
    /* 0x00 */ u8 pad00[5];
    /* 0x05 */ u8 stage;
    /* 0x06 */ u8 step;
    /* 0x07 */ u8 pad07[3];
    /* 0x0A */ u8 flags;
    /* 0x0B */ u8 pad0B[5];
    /* 0x10 */ s32 frame;
} Scene_80101C14;

/* Cue, shot 0 part 34 (no time limit): frees most live objects, stops the XA sound, loads disc
 * file 0xBD and, from frame 0x78 of the cue, starts XA clip 0x20000018. Skipping is off until the
 * drive is reading it; then scene byte 5 becomes 3 and the next cue starts. */
void Scene43_cue_0_34(Scene_80101C14 *scene) {
    if (scene->frame == 0) {
        scene->step = 0;
    }
    switch (scene->step) {
    case 0:
        Obj_work_flag_change(0x156, 0x80);
        Cd_xa_control(0, 1, 0);
        scene->flags |= 0x80;
        scene->step++;
        break;
    case 1:
        Sce_file_load(0xBD, 1, 1);
        scene->stage = 2;
        scene->step++;
        break;
    case 2:
        if (Cd_read_sync2() == 0) {
            scene->step++;
        }
        break;
    case 3:
        if (scene->frame >= 0x78) {
            Cd_xa_play(0x20000018);
            scene->step++;
        }
        break;
    case 4:
        if (Cd_reading_check() != 0) {
            scene->stage = 3;
            scene->step = 0;
            scene->flags &= 0x7F;
            Sce_cue_next();
        }
        break;
    }
}

extern M2C_UNK Scene43_actor2_tbl;

/* Cue, shot 1 part 0: on frame 1 spawns the seven entries of the second scene table. */
void Scene43_cue_1_0(u8 *scene) {
    s8 i;

    if (*(s32 *)(scene + 0x10) == 1) {
        for (i = 0; i < 7; i++) {
            Sce_actor_spawn((M2C_UNK *)((u8 *)&Scene43_actor2_tbl + i * 0x14));
        }
    }
}

/* Does nothing. */
void func_80101DB8(void) {
}

#include "stage_debris_part.h"

/* Cue, shot 1 part 2: on its first frame places the actors of scene slots 1 and 2. */
void Scene43_cue_1_2(u8 *scene) {
    DebrisPart *actor;

    if (*(s32 *)(scene + 0x10) == 0) {
        actor = *(DebrisPart **)(scene + 0x28);
        actor->x = -0x1EA;
        actor->y = -1;
        actor->z = -0x99C;
        actor->xFixed = 0xFE160000;
        actor->yFixed = 0xFFFF0000;
        actor->zFixed = 0xF6640000;
        actor->rotZ = 0;
        actor->rotX = 0;
        actor->rotY = 0x9C8;
        actor = *(DebrisPart **)(scene + 0x2C);
        actor->x = -0x19E;
        actor->y = -1;
        actor->z = -0x950;
        actor->xFixed = 0xFE620000;
        actor->yFixed = 0xFFFF0000;
        actor->zFixed = 0xF6B00000;
        actor->rotZ = 0;
        actor->rotX = 0;
        actor->rotY = 0;
    }
}

/* Cue, shot 1 part 3: on its first frame spawns three effects of kind 0x1C for each object of
 * scene slots 3 to 6 and places the slot 1 and 2 actors; draws the level 1 screen flash every
 * frame. */
void Scene43_cue_1_3(u8 *scene) {
    u8 i;
    s32 offset;
    SparkSource *object;
    SparkEffect *effect;
    DebrisPart *actor;

    if (*(s32 *)(scene + 0x10) == 0) {
        for (i = 0; i < 4; i++) {
            offset = i * 4;
            object = *(SparkSource **)(scene + offset + 0x30);
            effect = Effect_alloc();
            if (effect != 0) {
                effect->active = 1;
                effect->type = 0x1C;
                effect->kind = 3;
                effect->id = object->id;
                effect->index = 0;
            }
            effect = Effect_alloc();
            if (effect != 0) {
                effect->active = 1;
                effect->type = 0x1C;
                effect->kind = 4;
                effect->id = object->id;
                effect->index = i;
                effect->side = 0;
            }
            effect = Effect_alloc();
            if (effect != 0) {
                effect->active = 1;
                effect->type = 0x1C;
                effect->kind = 4;
                effect->id = object->id;
                effect->index = i;
                effect->side = 1;
            }
        }
        actor = *(DebrisPart **)(scene + 0x28);
        actor->x = 0x227;
        actor->y = -1;
        actor->z = -0x15A;
        actor->xFixed = 0x02270000;
        actor->yFixed = 0xFFFF0000;
        actor->zFixed = 0xFEA60000;
        actor->rotZ = 0;
        actor->rotX = 0;
        actor->rotY = 0x4AA;
        actor = *(DebrisPart **)(scene + 0x2C);
        actor->x = 0x182;
        actor->y = -1;
        actor->z = -0x300;
        actor->xFixed = 0x01820000;
        actor->yFixed = 0xFFFF0000;
        actor->zFixed = 0xFD000000;
        actor->rotZ = 0;
        actor->rotX = 0;
        actor->rotY = 0x400;
    }
    Scene43_flash_draw((s32)scene, 1);
}

/* Cue, shot 1 part 4: draws the level 1 screen flash for the cue's first 0x55 frames. */
void Scene43_cue_1_4(u8 *scene) {
    if (*(s32 *)(scene + 0x10) < 0x55) {
        Scene43_flash_draw((s32)scene, 1);
    }
}

/* Cue, shot 1 part 5: on its first frame places the actors of scene slots 1 and 2. */
void Scene43_cue_1_5(u8 *scene) {
    DebrisPart *actor;

    if (*(s32 *)(scene + 0x10) == 0) {
        actor = *(DebrisPart **)(scene + 0x28);
        actor->x = 0x300;
        actor->y = -1;
        actor->z = -0x100;
        actor->xFixed = 0x03000000;
        actor->yFixed = 0xFFFF0000;
        actor->zFixed = 0xFF000000;
        actor->rotZ = 0;
        actor->rotX = 0;
        actor->rotY = 0x300;
        actor = *(DebrisPart **)(scene + 0x2C);
        actor->x = 0x200;
        actor->y = -1;
        actor->z = -0x2C0;
        actor->xFixed = 0x02000000;
        actor->yFixed = 0xFFFF0000;
        actor->zFixed = 0xFD400000;
        actor->rotZ = 0;
        actor->rotX = 0;
        actor->rotY = 0x500;
    }
}

/* Cue, shot 1 part 6: on its first frame places the slot 1 and 2 actors and stops drawing the
 * objects of slots 3 to 6. */
void Scene43_cue_1_6(u8 *scene) {
    DebrisPart *actor;
    s8 i;

    if (*(s32 *)(scene + 0x10) == 0) {
        i = 3;
        actor = *(DebrisPart **)(scene + 0x28);
        actor->x = -0xC0;
        actor->y = -1;
        actor->z = -0x140;
        actor->xFixed = 0xFF400000;
        actor->yFixed = 0xFFFF0000;
        actor->zFixed = 0xFEC00000;
        actor->rotZ = 0;
        actor->rotX = 0;
        actor->rotY = 0xE00;
        actor = *(DebrisPart **)(scene + 0x2C);
        actor->x = 0x3C;
        actor->y = -1;
        actor->z = -0x200;
        actor->xFixed = 0x3C0000;
        actor->yFixed = 0xFFFF0000;
        actor->zFixed = 0xFE000000;
        actor->rotZ = 0;
        actor->rotX = 0;
        actor->rotY = 0x800;
        do {
            **(s8 **)(scene + 0x24 + i * 4) &= ~2;
        } while (++i < 7);
    }
}

/* Does nothing. */
void func_80102198(void) {
}

/* Does nothing. */
void func_801021A0(void) {
}

/* Cue, shot 1 part 9: on its first frame puts the slot 0 actor at x 0, y -1, z 0x200, facing
 * 0x800. */
void Scene43_cue_1_9(void *scene) {
    void *actor;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        actor = M2C_FIELD(scene, void **, 0x24);
        M2C_FIELD(actor, s16 *, 0x16) = -1;
        M2C_FIELD(actor, s16 *, 0x18) = 0x200;
        M2C_FIELD(actor, s32 *, 0x20) = 0xFFFF0000;
        M2C_FIELD(actor, s32 *, 0x24) = 0x02000000;
        M2C_FIELD(actor, s16 *, 0x14) = 0;
        M2C_FIELD(actor, s32 *, 0x1C) = 0;
        M2C_FIELD(actor, s16 *, 0x58) = 0;
        M2C_FIELD(actor, s16 *, 0x54) = 0;
        M2C_FIELD(actor, s16 *, 0x56) = 0x800;
    }
}

/* Cue, shot 1 part 10: on its first frame puts the slot 1 and 2 actors side by side at z -0x200,
 * both facing 0x800. */
void Scene43_cue_1_10(u8 *scene) {
    DebrisPart *actor;

    if (*(s32 *)(scene + 0x10) == 0) {
        actor = *(DebrisPart **)(scene + 0x28);
        actor->x = -0x1F;
        actor->y = -1;
        actor->z = -0x200;
        actor->xFixed = 0xFFE10000;
        actor->yFixed = 0xFFFF0000;
        actor->zFixed = 0xFE000000;
        actor->rotZ = 0;
        actor->rotX = 0;
        actor->rotY = 0x800;
        actor = *(DebrisPart **)(scene + 0x2C);
        actor->x = 0x1F;
        actor->y = -1;
        actor->z = -0x200;
        actor->xFixed = 0x1F0000;
        actor->yFixed = 0xFFFF0000;
        actor->zFixed = 0xFE000000;
        actor->rotZ = 0;
        actor->rotX = 0;
        actor->rotY = 0x800;
    }
}

/* Does nothing. */
void func_80102288(void) {
}

M2C_UNK Screen_fade_start(M2C_UNK);

/* Cue, shot 1 part 12: at frame 0xDC of the cue starts screen fade 0xA and sets flag bit 0x80,
 * so a skip no longer acts. */
void Scene43_cue_1_12(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0xDC) {
        Screen_fade_start(0xA);
        M2C_FIELD(scene, u8 *, 0xA) = (u8) (M2C_FIELD(scene, u8 *, 0xA) | 0x80);
    }
}

#include "stage_flash_prim.h"
void SetDrawMode(void *, s32, s32, s32, void *);
s32 rand(void);
extern u8 *Draw_buf_now;
extern u8 Scene43_flash_tbl[][7];

/* Draws one screen-sized semi-transparent grey tile. A random byte of the level's row of 7 gives
 * the shade (low 7 bits; 0 draws nothing) and, by bit 7, whether it is added or subtracted. The
 * pick is 0 to 7, so it can read one byte past the row. The first argument is not used. */
void Scene43_flash_draw(s32 unused, s32 level) {
    u32 entry = Scene43_flash_tbl[level][rand() & 7];
    FlashTile *tile;
    u8 *packet;
    u8 *mode;
    u8 shade;

    if (entry != 0) {
        tile = *(FlashTile **)0x1F800070;
        shade = entry & 0x7F;
        ((u8 *)tile)[3] = 3;
        tile->code = 0x60;
        tile->w = 0x140;
        tile->y0 = 0;
        tile->x0 = 0;
        tile->h = 0xF0;
        tile->b0 = shade;
        tile->g0 = shade;
        tile->r0 = shade;
        tile->code |= 2;
        packet = *(u8 **)0x1F800070;
        mode = packet + 0x28;
        *(u8 **)0x1F800070 = mode;
        SetDrawMode(mode, 0, 0, (((entry >> 7) + 1) << 5) | 0xF, 0);
        *(u8 **)0x1F800070 += 0x28;
        ((PrimLink *)tile)->addr = ((PrimLink *)(Draw_buf_now + 0x74))->addr;
        ((PrimLink *)(Draw_buf_now + 0x74))->addr = (u32)tile;
        ((PrimLink *)(packet + 0x28))->addr = ((PrimLink *)(Draw_buf_now + 0x74))->addr;
        ((PrimLink *)(Draw_buf_now + 0x74))->addr = (u32)mode;
    }
}

extern s32 D_8012F74C[];
extern s32 D_80139708;
extern s8 D_80139700[];

/* Starts face script `index` on one face track: picks the script and sets the track's picture and position
   to 0. */
void func_80102438(s32 index) {
    D_80139700[2] = 0;
    D_80139700[1] = 0;
    D_80139700[0] = 0;
    D_80139708 = D_8012F74C[index];
}

extern s32 D_8012F794[];
extern s32 D_8013970C;
extern s8 D_80139703[];

/* Starts face script `index` on one face track: picks the script and sets the track's picture and position
   to 0. */
void func_80102470(s32 index) {
    D_80139703[2] = 0;
    D_80139703[1] = 0;
    D_80139703[0] = 0;
    D_8013970C = D_8012F794[index];
}

#include "stage_face_pair_b.h"
/* Steps the two face tracks one entry along their scripts (0x7E holds, 0x7F starts over) and writes their
   picture numbers to the player's bytes 0x168 and 0x169. */
void func_801024A8(void) {
    u8 *player = (u8 *) &Player_work;
    FacePairB *face = (FacePairB *) &D_80139700;
    s8 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].prev = face->track[0].frame = face->frames[0][face->track[0].index];
    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].prev = face->track[1].frame = face->frames[1][face->track[1].index];
    player[0x168] = face->track[0].frame;
    player[0x169] = face->track[1].frame;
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

/* Requests a change to area `area` of stage 0x1A, at position and heading 0, with no fade
 * (Area_change_state -1). Scene 0x44 changes area this way between its parts. */
void Scene44_area_change_seamless(u8 area) {
    Area_change_state = -1;
    Area_change_stage_no = 26;
    Area_change_area_no = area;
    Area_change_pos = 0;
    Area_change_pos_y = 0;
    Area_change_pos_z = 0;
    Area_change_heading = 0;
    Area_change_pos_from_list = 0;
    Area_change_fade_out = 0xFF;
    Area_change_fade_in = 0xFF;
}

void func_8007C658(void *, s32);
extern s32 rcos(s32);
extern s32 rsin(s32);

/* Draws a disc of 24 shaded triangles around screen point (x, y), red `red` at the centre and
 * black at the rim, in a draw mode that adds it to the picture. */
M2C_UNK Scene44_glow_draw(M2C_UNK x, M2C_UNK y, M2C_UNK size, s16 red) {
    s16 radius = size;
    s32 i;
    GlowTriangle *tri;
    u8 *mode;

    for (i = 0; i < 0x18; i++) {
        tri = *(GlowTriangle **)0x1F800070;
        ((u8 *)tri)[3] = 6;
        tri->code = 0x30;
        func_8007C658(tri, 1);
        tri->x0 = x;
        tri->y0 = y;
        tri->x1 = x + ((radius * rcos(i * 0xAA)) >> 0xC);
        tri->y1 = y + ((radius * rsin(i * 0xAA)) >> 0xC);
        tri->x2 = x + ((radius * rcos((i + 1) * 0xAA)) >> 0xC);
        tri->y2 = y + ((radius * rsin((i + 1) * 0xAA)) >> 0xC);
        tri->r0 = red;
        tri->r1 = 0;
        tri->r2 = 0;
        tri->g0 = 0;
        tri->g1 = 0;
        tri->g2 = 0;
        tri->b0 = 0;
        tri->b1 = 0;
        tri->b2 = 0;
        *(u8 **)0x1F800070 += 0x1C;
        ((PrimLink *)tri)->addr = ((PrimLink *)(Draw_buf_now + 0x74))->addr;
        ((PrimLink *)(Draw_buf_now + 0x74))->addr = (u32)tri;
    }
    mode = *(u8 **)0x1F800070;
    SetDrawMode(mode, 0, 0, 0x2F, 0);
    *(u8 **)0x1F800070 += 0xC;
    ((PrimLink *)mode)->addr = ((PrimLink *)(Draw_buf_now + 0x74))->addr;
    ((PrimLink *)(Draw_buf_now + 0x74))->addr = (u32)mode;
}

/* Starts an effect of kind 0x20 (a burst of textured quads), variant `variant`, and keeps its
 * pointer at scene + 0xA0 so that a later cue can free it. */
void Scene44_burst_spawn(void *scene, s8 variant) {
    void *effect;

    effect = Effect_alloc();
    if (effect != NULL) {
        M2C_FIELD(effect, s8 *, 0) = 1;
        M2C_FIELD(effect, s8 *, 2) = 0x20;
        M2C_FIELD(effect, s8 *, 3) = variant;
        M2C_FIELD(effect, u8 *, 6) = (u8) (M2C_FIELD(effect, u8 *, 6) | 0x20);
        M2C_FIELD(scene, void **, 0xA0) = effect;
    }
}

M2C_UNK Cd_read_comb(M2C_UNK);
extern s32 Scene44_skip_bits;

/* First cue of scene 0x44 (no set length): reads disc file 0x13; then, once the cue's clock is at
 * 0xB4, plays a streamed sound and takes the next cue when the drive is reading it.
 * Bit 0x80 of the flag word holds back a skip while the disc is busy. */
void Scene44_cue_0_0(u8 *scene) {
    switch (scene[6]) {
    case 0:
        Cd_read_comb(0x13);
        Scene44_skip_bits |= 0x80;
        scene[5]++;
        scene[6]++;
        break;
    case 1:
        if (Cd_read_sync2() == 0) {
            Scene44_skip_bits &= ~0x80;
            scene[5]++;
            scene[6]++;
        }
        break;
    case 2:
        if (*(s32 *)(scene + 0x10) >= 0xB4) {
            Cd_xa_play(0x2001001F);
            Scene44_skip_bits |= 0x80;
            scene[5]--;
            scene[6]++;
        }
        break;
    case 3:
        if (Cd_reading_check() != 0) {
            Scene44_skip_bits &= ~0x80;
            scene[6] = 0;
            scene[5]++;
            Sce_cue_next();
        }
        break;
    }
}

/* Scene 0x44 cue: sets the action of the slot 0 actor to 0 and steps it on at frames 30 and 40. */
void Scene44_cue_0_1(void *scene) {
    s32 frame;
    void *actor;

    frame = M2C_FIELD(scene, s32 *, 0x10);
    switch (frame) {                              /* irregular */
    case 0:
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), u8 *, 9) = 0U;
        return;
    case 30:
    case 40:
        actor = M2C_FIELD(scene, void **, 0x24);
        M2C_FIELD(actor, u8 *, 9) = (u8) (M2C_FIELD(actor, u8 *, 9) + 1);
        return;
    }
}

/* Scene 0x44 cue: sets the action of the slot 0 actor to 0 and steps it on at frame 0x78. */
void Scene44_cue_0_2(void *scene) {
    s32 frame;
    void *actor;

    frame = M2C_FIELD(scene, s32 *, 0x10);
    switch (frame) {                              /* irregular */
    case 0x0:
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), u8 *, 9) = 0U;
        return;
    case 0x78:
        actor = M2C_FIELD(scene, void **, 0x24);
        M2C_FIELD(actor, u8 *, 9) = (u8) (M2C_FIELD(actor, u8 *, 9) + 1);
        return;
    }
}

#include "stage_player_pose.h"
void *Small_obj_alloc(void);
void func_80102438(s32 index);
void func_80102470(s32 index);
void func_801024A8(void);

/* Scene 0x44 cue: spawns two small objects of kind 0x37 (variants 4 and 5), puts the scripted
 * player on a mark facing heading 0x800 and changes the player's face; runs the face each frame.
 * The pose struct calls the heading aimY and the starting animation timer. */
void Scene44_cue_0_3(u8 *scene) {
    PosePlayer *player = (PosePlayer *)&Player_work;
    u8 *effect;
    s32 i;

    switch (*(s32 *)(scene + 0x10)) {
    case 0:
        for (i = 0; i < 2; i++) {
            effect = Small_obj_alloc();
            if (effect != 0) {
                effect[2] = 0x37;
                effect[3] = i + 4;
                *(s16 *)(effect + 0x38) = i * 0x400 - 0x200;
                *(s16 *)(effect + 0x3A) = -0xC0;
                *(s16 *)(effect + 0x3C) = -0x300;
                effect[0] |= 1;
            }
        }
        player->mode = 3;
        player->step = 1;
        player->y = -0xC1;
        player->z = 0x898;
        player->aimY = 0x800;
        player->timer = 0x84;
        player->x = 0;
        player->aimX = 0;
        player->aimZ = 0;
        player->x76 = 0;
        player->x74 = 0;
        player->flags0 |= 3;
        player->flagsBD |= 0x10;
        player->posX = player->x << 16;
        player->posY = player->y << 16;
        player->posZ = player->z << 16;
        func_80102470(0);
        func_80102438(0);
        break;
    case 0x50:
        func_80102438(3);
        *(u8 *)&Player_place_anim = 0x85;
        break;
    }
    func_801024A8();
}

/* Scene 0x44 cue: face changes of the player; the action of the slot 0 actor is set to 0 and
 * stepped on at frame 0x3C. */
void Scene44_cue_0_4(u8 *scene) {
    switch (*(s32 *)(scene + 0x10)) {
    case 0:
        (*(u8 **)(scene + 0x24))[9] = 0;
        func_80102470(1);
        func_80102438(1);
        break;
    case 0x3C:
        (*(u8 **)(scene + 0x24))[9]++;
        break;
    case 0x64:
        func_80102438(4);
        break;
    }
    func_801024A8();
}

/* Scene 0x44 cue: sets the action of the slot 0 actor to 0 on its first frame. */
void Scene44_cue_0_5(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 9) = 0;
    }
}

/* Scene 0x44 cue: on the first frame changes to area 0xE, sets up background layer 0, hides
 * the player and the slot 0 actor and spawns the slot 1 actor; after that it moves the layer's
 * vertical scroll by -43690.88512 (16.16) a frame until frame 0x168.
 * The original was probably plain double arithmetic (scroll += -43690.88512), which calls the
 * three soft-float helpers. Our compiler writes double constants wrongly, so the amount is
 * given as the bits of the double. Both arms of the test of the scene pointer are the same: it
 * only keeps the constant in a register of its own, loaded ahead of the other argument. */
void Scene44_cue_0_6(u8 *scene) {
    extern s8 Bg_layers;
    extern s32 D_800BBA94;
    extern s32 D_800BBA98;
    extern s16 Bg_layer0_pixel_x;
    extern s16 D_800BBA9E;
    extern s32 Scene44_slot1_entry;
    double func_80069630(s32);
    double func_80069038(double, long long);
    s32 func_80069530(double);
    u8 *player;
    s32 frame = *(s32 *)(scene + 0x10);

    if (frame == 0) {
        Scene44_area_change_seamless(0xE);
        Bg_layers = 3;
        D_800BBA9E = 0xE0;
        Bg_layer0_pixel_x = 0;
        D_800BBA94 = 0;
        D_800BBA98 = 0xE00000;
        Scene44_burst_spawn(scene, 0);
        *(s16 *)((u8 *)Sce_actor_spawn((M2C_UNK *)&Scene44_slot1_entry) + 0x58) = 0x140;
        **(s8 **)(scene + 0x24) &= ~2;
        player = (u8 *)&Player_work;
        *(s8 *)player &= ~2;
    } else if (frame < 0x168) {
        double value;
        long long amount; /* -43690.88512 */

        value = func_80069630(D_800BBA98);
        if (scene != NULL) {
            player = NULL;
            amount = 0xC0E5555C52E72DA1LL;
        } else {
            player = NULL;
            amount = 0xC0E5555C52E72DA1LL;
        }
        D_800BBA98 = func_80069530(func_80069038(value, amount));
    }
}

M2C_UNK Scene44_glow_draw(M2C_UNK, M2C_UNK, M2C_UNK, s16);
extern s8 Bg_layers;

/* Scene 0x44 cue: swaps in quad burst 1, turns the slot 1 actor to heading 0x80 and turns
 * layer 0 off; then draws a red glow that rises over 32 frames, holds, and is gone by frame 0x60. */
void Scene44_cue_0_7(void *scene) {
    s16 red;
    s32 frame;

    frame = M2C_FIELD(scene, s32 *, 0x10);
    if (frame == 0) {
        Effect_free(M2C_FIELD(scene, void **, 0xA0));
        Scene44_burst_spawn(scene, 1);
        M2C_FIELD(M2C_FIELD(scene, void **, 0x28), s16 *, 0x56) = 0x80;
        Bg_layers = 0;
        red = 0;
    } else {
        red = frame * 8;
        if (frame >= 0x20) {
            red = 0xFF;
            if (frame >= 0x40) {
                if (frame < 0x60) {
                    red = 0xFF - ((frame - 0x40) * 8);
                } else {
                    red = 0;
                }
            }
        }
    }
    Scene44_glow_draw(0xAA, 0x6C, 0x1E, red);
}

void Effect_free(void *work);
extern M2C_UNK Scene44_slot2_entry;

/* Scene 0x44 cue: swaps in quad burst 2, turns the slot 1 actor to heading 0x800 and spawns a
 * small object of kind 0x29 that is given that actor's id; then adds 0x10 a frame to the
 * object's offset at 0x48. */
void Scene44_cue_0_8(u8 *scene) {
    u8 *object;

    if (*(s32 *)(scene + 0x10) == 0) {
        Effect_free(*(void **)(scene + 0xA0));
        Scene44_burst_spawn(scene, 2);
        *(s16 *)(*(u8 **)(scene + 0x28) + 0x56) = 0x800;
        object = (u8 *)Sce_actor_spawn(&Scene44_slot2_entry);
        object[0xC] = (*(u8 **)(scene + 0x28))[1];
        *(s32 *)(object + 0x48) = 0;
    } else {
        *(s32 *)(*(u8 **)(scene + 0x2C) + 0x48) += 0x10;
    }
}

M2C_UNK Actor_free(s32);
M2C_UNK Small_obj_free();
extern s8 D_800BBAC8;
extern s32 D_800BBACC;
extern s32 D_800BBAD0;
extern s16 D_800BBAD4;
extern s16 D_800BBAD6;
extern M2C_UNK Scene44_layer1_obj_entry;

/* Scene 0x44 cue: frees the slot 1 actor and the slot 2 object, swaps in quad burst 3, spawns
 * another kind 0x29 object (action 1) and turns background layer 1 on; then adds 0x30 a frame
 * to that object's offset at 0x48. */
void Scene44_cue_0_9(u8 *scene) {
    u8 *object;

    if (*(s32 *)(scene + 0x10) == 0) {
        Actor_free(*(s32 *)(scene + 0x28));
        Small_obj_free(*(s32 *)(scene + 0x2C));
        Effect_free(*(void **)(scene + 0xA0));
        Scene44_burst_spawn(scene, 3);
        object = (u8 *)Sce_actor_spawn(&Scene44_layer1_obj_entry);
        object[9] = 1;
        *(s32 *)(object + 0x48) = 0;
        D_800BBAC8 = 3;
        D_800BBAD4 = 0;
        D_800BBAD6 = 0;
        D_800BBACC = 0;
        D_800BBAD0 = 0;
    } else {
        *(s32 *)(*(u8 **)(scene + 0x28) + 0x48) += 0x30;
    }
}

extern s8 D_800BBAC8;
extern s8 D_800BBB00;
extern s32 D_800BBB04;
extern s32 D_800BBB08;
extern s16 D_800BBB0C;
extern s16 D_800BBB0E;
extern s32 Scene44_layer2_obj_entry;

/* Scene 0x44 cue: replaces the slot 1 object with another of kind 0x29 (action 2), frees the
 * quad burst and swaps background layer 1 for layer 2; then adds 8 a frame to the object's
 * offset at 0x48. */
void Scene44_cue_0_10(void *scene) {
    void *object;
    void *spawned;

    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        Small_obj_free(M2C_FIELD(scene, void **, 0x28));
        Effect_free(M2C_FIELD(scene, void **, 0xA0));
        object = Sce_actor_spawn(&Scene44_layer2_obj_entry);
        M2C_FIELD(object, s8 *, 9) = 2;
        M2C_FIELD(object, s32 *, 0x48) = 0;
        D_800BBAC8 = 0;
        D_800BBB00 = 3;
        D_800BBB0C = 0;
        D_800BBB0E = 0;
        D_800BBB04 = 0;
        D_800BBB08 = 0;
        return;
    }
    spawned = M2C_FIELD(scene, void **, 0x28);
    M2C_FIELD(spawned, s32 *, 0x48) = (s32) (M2C_FIELD(spawned, s32 *, 0x48) + 8);
}

/* Scene 0x44 cue: on its first frame frees the slot 1 object, turns layer 2 off and changes to
 * area 0xA. */
void Scene44_cue_0_11(void *scene) {
    if (M2C_FIELD(scene, s32 *, 0x10) == 0) {
        Small_obj_free(M2C_FIELD(scene, s32 *, 0x28));
        D_800BBB00 = 0;
        Scene44_area_change_seamless(0xAU);
    }
}

extern s8 D_800BBB38;
extern M2C_UNK Scene44_layer3_entry_tbl;

/* Scene 0x44 cue: on its first frame changes to area 0xD, turns layer 3 on and spawns seven
 * scene entries: six actors of kind 0x49 and a small object of kind 0x29 (action 3). */
void Scene44_cue_0_12(u8 *scene) {
    if (*(s32 *)(scene + 0x10) == 0) {
        u8 *entries;

        Scene44_area_change_seamless(0xD);
        D_800BBB38 = 3;
        entries = (u8 *)&Scene44_layer3_entry_tbl;
        Sce_actor_spawn((M2C_UNK *)entries);
        Sce_actor_spawn((M2C_UNK *)(entries + 0x14));
        Sce_actor_spawn((M2C_UNK *)(entries + 0x28));
        Sce_actor_spawn((M2C_UNK *)(entries + 0x3C));
        Sce_actor_spawn((M2C_UNK *)(entries + 0x50));
        Sce_actor_spawn((M2C_UNK *)(entries + 0x64));
        ((u8 *)Sce_actor_spawn((M2C_UNK *)(entries + 0x78)))[9] = 3;
    }
}

/* Scene 0x44 cue: frees the slot 7 object on the first frame and starts screen fade 8 at frame
 * 0x78. */
void Scene44_cue_0_13(u8 *scene) {
    if (*(s32 *)(scene + 0x10) == 0) {
        Small_obj_free(*(s32 *)(scene + 0x40));
    } else if (*(s32 *)(scene + 0x10) == 0x78) {
        Screen_fade_start(8);
    }
}

M2C_UNK Screen_fade_start(M2C_UNK);
M2C_UNK Actor_free(s32);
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
extern s8 D_800BBB38;

/* Scene 0x44 cue: turns layer 3 off, frees the actors in slots 1 to 6, changes to area 0xF,
 * shows the slot 0 actor again and starts screen fade 2; on frame 1 puts the scripted player
 * on a mark. */
void Scene44_cue_0_14(void *scene) {
    s32 frame;
    void *actor;

    frame = M2C_FIELD(scene, s32 *, 0x10);
    switch (frame) {                              /* irregular */
    case 0:
        D_800BBB38 = 0;
        Actor_free(M2C_FIELD(scene, s32 *, 0x28));
        Actor_free(M2C_FIELD(scene, s32 *, 0x2C));
        Actor_free(M2C_FIELD(scene, s32 *, 0x30));
        Actor_free(M2C_FIELD(scene, s32 *, 0x34));
        Actor_free(M2C_FIELD(scene, s32 *, 0x38));
        Actor_free(M2C_FIELD(scene, s32 *, 0x3C));
        Scene44_area_change_seamless(0xFU);
        actor = M2C_FIELD(scene, void **, 0x24);
        M2C_FIELD(actor, u8 *, 0) = (u8) (M2C_FIELD(actor, u8 *, 0) | 2);
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s8 *, 9) = 0;
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), s16 *, 0x16) = -0x15;
        Screen_fade_start(2);
        return;
    case 1:
        Player_mode = 3;
        Player_action = 1;
        Player_place_y = -1;
        Player_place_z = 0x898;
        Player_place_y_fixed = 0xFFFF0000;
        Player_place_z_fixed = 0x08980000;
        Player_place_heading = 0x800;
        Player_place_x = 0;
        Player_place_x_fixed = 0;
        Player_place_rot_x = 0;
        Player_place_rot_z = 0;
        Player_place_anim = 0x30;
        Player_status_flag |= 0x10;
        return;
    }
}

/* Scene 0x44 cue: shows the player, sets the slot 0 actor to action 0 and changes the player's
 * face at set frames; runs the face each frame. */
void Scene44_cue_0_15(u8 *scene) {
    u8 *player = (u8 *)&Player_work;

    switch (*(s32 *)(scene + 0x10)) {
    case 0:
        *player |= 2;
        func_80102470(2);
        func_80102438(2);
        (*(u8 **)(scene + 0x24))[9] = 0;
        break;
    case 0x78:
        func_80102438(5);
        break;
    case 0xF0:
        func_80102470(3);
        break;
    case 0x127:
        func_80102438(5);
        func_80102470(2);
        break;
    }
    func_801024A8();
}

/* Scene 0x44 cue: sets the action of the slot 0 actor to 0 and steps it on at frame 30. */
void Scene44_cue_0_16(void *scene) {
    s32 frame;
    void *actor;

    frame = M2C_FIELD(scene, s32 *, 0x10);
    switch (frame) {                              /* irregular */
    case 0x0:
        M2C_FIELD(M2C_FIELD(scene, void **, 0x24), u8 *, 9) = 0U;
        return;
    case 0x1e:
        actor = M2C_FIELD(scene, void **, 0x24);
        M2C_FIELD(actor, u8 *, 9) = (u8) (M2C_FIELD(actor, u8 *, 9) + 1);
        return;
    }
}

M2C_UNK Sce_cue_reset();
extern M2C_UNK Scene44_slot0_entry;
extern M2C_UNK Scene44_camera_script;
extern M2C_UNK Scene44_cue_tbl;

/* Step 0 of scene 0x44: calls sound 0x2E, hides the player, frees the other objects, takes the
 * camera, changes to area 2, sets the cue list and camera script and spawns the slot 0 big actor
 * (kind 0x13); moves on once Pl_control_take_try has taken control from the player. */
void Scene44_cue_start(u8 *scene) {
    u8 *player = (u8 *)&Player_work;

    switch (scene[5]) {
    case 0:
        Sound_call(0x2E, 1, 0);
        *player &= 0xFD;
        Obj_work_flag_change(0x17E, 0x80);
        Sce_camera_start(0, 0, 0);
        Scene44_area_change_seamless(2);
        Sce_cue_reset();
        Sce_camera_script = &Scene44_camera_script;
        *(M2C_UNK **)(scene + 0xA4) = &Scene44_cue_tbl;
        *(s32 *)(scene + 0xC) = 0;
        Sce_actor_spawn(&Scene44_slot0_entry);
        scene[5]++;
        break;
    case 1:
        if (Pl_control_take_try((struct PL_WORK2 *)player) != 0) {
            Obj_work_flag_change(0x100, 0x80);
            scene[5]++;
        }
        break;
    case 2:
        Scene44_skip_bits = 0;
        scene[5] = 0;
        scene[6] = 0;
        scene[7] = 0;
        scene[4]++;
        break;
    }
    Sce_camera_move();
    Sce_cue_update();
}

/* Step 1 of scene 0x44: runs the current cue's routine, the camera script and the cue clocks.
 * A skip sets bit 0 of the flag word; the step fades out and ends when no disc wait (bit 0x80)
 * is on, or when the cue list reaches shot 0xFF. */
void Scene44_cue_run(u8 *scene) {
    switch (scene[5]) {
    case 0:
        (*(void (**)(u8 *))(*(u8 **)(scene + 0xA4) + 4))(scene);
        if (!(Scene44_skip_bits & 0x80) && (Scene44_skip_bits & 1)) {
            Scene44_skip_bits |= 2;
            Screen_fade_start(8);
            scene[5] = 0;
            scene[4]++;
        }
        Sce_camera_move();
        break;
    case 1:
        (*(void (**)(u8 *))(*(u8 **)(scene + 0xA4) + 4))(scene);
        Sce_camera_move();
        break;
    case 2:
        if (scene[8] != 0xFF) {
            (*(void (**)(u8 *))(*(u8 **)(scene + 0xA4) + 4))(scene);
            if (!(Scene44_skip_bits & 0x80) && (Scene44_skip_bits & 1)) {
                Screen_fade_start(8);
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
    if (Sce_skip_check() != 0) {
        Scene44_skip_bits |= 1;
    }
    Sce_cue_update();
}

M2C_UNK Big_actor13_r2_spawn();

/* Step 2 of scene 0x44: puts the player at the origin, turns the scene's layers off and stops
 * the streamed sound; then frees the objects, shows the player, resets the camera, requests area
 * 0xF of stage 0x1A, spawns big actor kind 0x13 (routine 2) and ends the scene. If bit 1 of the
 * flag word is set it frees the objects earlier and reads file 0x13 before going on. */
void Scene44_end(u8 *scene) {
    u8 *player = (u8 *)&Player_work;

    switch (scene[5]) {
    case 0:
        if (Screen_fade_state == 0) {
            Player_mode = 3;
            Player_action = 1;
            Player_place_y = -1;
            Player_place_y_fixed = 0xFFFF0000;
            Bg_layers = 0;
            D_800BBAC8 = 0;
            D_800BBB00 = 0;
            D_800BBB38 = 0;
            Player_place_x = 0;
            Player_place_z = 0;
            Player_place_x_fixed = 0;
            Player_place_z_fixed = 0;
            Player_place_rot_z = 0;
            Player_place_rot_x = 0;
            Player_place_heading = 0x800;
            Player_place_anim = 0;
            D_800B5318 = 0;
            D_800B5319 = 0;
            Player_status_flag |= 0x10;
            Cd_xa_control(0, 1, 0);
            if (Scene44_skip_bits & 2) {
                Obj_work_flag_change(0x17E, 0x80);
                Cd_read_comb(0x13);
            }
            scene[5]++;
        }
        break;
    case 1:
        if (Scene44_skip_bits & 2) {
            scene[5] = 2;
        } else {
            scene[5] = 3;
        }
        break;
    case 2:
        if (Cd_read_sync2() == 0) {
            scene[5]++;
        }
        break;
    case 3:
        *player |= 3;
        if (!(Scene44_skip_bits & 2)) {
            Obj_work_flag_change(0x17E, 0x80);
        }
        Draw_scale_1();
        Camera_mode = 1;
        Camera_reset();
        if (Scene44_skip_bits != 0) {
            Screen_fade_start(0);
        }
        Area_change_state = -1;
        Area_change_fade_in = 0xFF;
        Area_change_stage_no = 0x1A;
        Area_change_area_no = 0xF;
        Area_change_pos_y = -1;
        Area_change_pos = 0;
        Area_change_pos_z = 0;
        Area_change_heading = 0x800;
        Area_change_pos_from_list = 0;
        Area_change_fade_out = 0xFF;
        Big_actor13_r2_spawn();
        Pl_control_return((struct PL_WORK2 *)player);
        scene[0] = 0;
        break;
    }
}

/* Scene 0x44: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene44_main(u8 *scene) {
    Scene44_step_tbl[scene[0x4]](scene);
}

extern s32 D_8012FF0C[];
extern s32 D_8013971C;
extern s8 D_80139714[];

/* Starts face script `index` on one face track: picks the script and sets the track's picture and position
   to 0. */
void func_801039DC(s32 index) {
    D_80139714[2] = 0;
    D_80139714[1] = 0;
    D_80139714[0] = 0;
    D_8013971C = D_8012FF0C[index];
}

extern s32 D_8012FF50[];
extern s32 D_80139720;
extern s8 D_80139717[];

/* Starts face script `index` on one face track: picks the script and sets the track's picture and position
   to 0. */
void func_80103A14(s32 index) {
    D_80139717[2] = 0;
    D_80139717[1] = 0;
    D_80139717[0] = 0;
    D_80139720 = D_8012FF50[index];
}

/* Steps the two face tracks one entry along their scripts (0x7E holds, 0x7F starts over) and writes their
   picture numbers to the player's bytes 0x168 and 0x169. */
void func_80103A4C(void) {
    u8 *player = (u8 *) &Player_work;
    FacePairB *face = (FacePairB *) &D_80139714;
    s8 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].prev = face->track[0].frame = face->frames[0][face->track[0].index];
    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].prev = face->track[1].frame = face->frames[1][face->track[1].index];
    player[0x168] = face->track[0].frame;
    player[0x169] = face->track[1].frame;
}

/* Requests a change to area `area` of stage 0x1A with the player's position (x, y, z) and
 * heading, and no fade (Area_change_state -1). */
void Scene45_area_change_seamless(u8 area, s16 x, s16 y, s16 z, u16 heading) {
    Area_change_state = -1;
    Area_change_stage_no = 0x1A;
    Area_change_area_no = area;
    Area_change_pos = x;
    Area_change_pos_y = y;
    Area_change_pos_z = z;
    Area_change_pos_from_list = 0;
    Area_change_fade_out = 0xFF;
    Area_change_fade_in = 0xFF;
    Area_change_heading = (s16) heading;
}

/* Draws one frame of a full-screen semi-transparent tile that subtracts `shade` from the
 * picture, which darkens it. */
void Scene45_darken_draw(s32 shade) {
    FlashTile *tile;
    u8 *packet;
    u8 *mode;

    tile = *(FlashTile **)0x1F800070;
    ((u8 *)tile)[3] = 3;
    tile->code = 0x60;
    tile->w = 0x140;
    tile->y0 = 0;
    tile->x0 = 0;
    tile->h = 0xF0;
    tile->r0 = shade;
    tile->g0 = shade;
    tile->b0 = shade;
    tile->code |= 2;
    packet = *(u8 **)0x1F800070;
    mode = packet + 0x10;
    *(u8 **)0x1F800070 = mode;
    SetDrawMode(mode, 0, 0, 0x4F, 0);
    *(u8 **)0x1F800070 += 0xC;
    ((PrimLink *)tile)->addr = ((PrimLink *)(Draw_buf_now + 0x74))->addr;
    ((PrimLink *)(Draw_buf_now + 0x74))->addr = (u32)tile;
    ((PrimLink *)(packet + 0x10))->addr = ((PrimLink *)(Draw_buf_now + 0x74))->addr;
    ((PrimLink *)(Draw_buf_now + 0x74))->addr = (u32)mode;
}

RODATA_FILE(01);
typedef struct { s16 x, y, z, pad; } Vec_80103CB8;
/* First cue of scene 0x45 (no set length): sets off blasts at random joints of the slot 0 actor
 * from frame 0xC9; once the actor routine moves scene byte 6 on, fades out, frees the actor
 * and the effects, reads disc file 0xBF, plays a streamed sound and takes the next cue. */
void Scene45_cue_0_0(void *arg) {
    extern s32 Scene45_skip_bits;
    extern M2C_UNK Big_actor_free();
    u8 *scene = arg;
    u8 *boss;
    u8 *blast;
    u8 joint;
    u16 chance;

    switch (scene[6]) {
    case 1:
        Screen_fade_start(0xF);
        Scene45_skip_bits |= 0x80;
        scene[6]++;
        break;
    case 2:
        if (Screen_fade_state == 0) {
            Big_actor_free(*(u8 **)(scene + 0x24));
            Obj_work_flag_change(0x60, 0x80);
            scene[0xA] = 0x3C;
            scene[6]++;
            break;
        }
    case 0:
        if (*(s32 *)(scene + 0x10) > 0xC8) {
            chance = *(u16 *)0x1F800002;
            if ((chance & 3) == 0) {
                boss = *(u8 **)(scene + 0x24);
                joint = (chance >> 2) % 14;
                blast = Effect_alloc();
                if (blast != NULL) {
                    blast[0] = 5;
                    blast[2] = 0x80;
                    blast[3] = 2;
                    blast[0xC] = 0;
                    blast[0xD] = 3;
                    blast[0xE] = 0;
                    *(Vec_80103CB8 *)(blast + 0x38) = *(Vec_80103CB8 *)(joint * 8 + boss + 0x180);
                }
            }
        }
        break;
    case 3:
        if (--scene[0xA] == 0) {
            scene[6]++;
        }
        break;
    case 4:
        Cd_read_comb(0xBF);
        scene[5]++;
        scene[6]++;
        break;
    case 5:
        if (Cd_read_sync2() == 0) {
            Cd_xa_play(0x20010022);
            scene[6]++;
        }
        break;
    case 6:
        if (Cd_reading_check() != 0) {
            Screen_fade_start(7);
            Sce_cue_next();
            scene[6] = 0;
        }
        break;
    }
}

void *Effect21_emitter_spawn(void *, s32, s32, s32, s32, s32, s32);
u8 *Effect21_tile_spawn(s16 x, s16 y, u8 kind, s32 vx, s32 vy, s32 vz);
extern s8 D_800B5224;
extern s8 D_800B5226;
extern s32 Scene45_skip_bits;

/* Scene 0x45 cue: puts the scripted player on a mark and starts three emitters of effect kind
 * 0x21; lets a skip through once the screen fade is over; throws spinning tiles across the
 * screen at set frames (at 0x2D two, as that case has no break) and frees one emitter at 0x5A. */
void Scene45_cue_0_1(u8 *scene) {
    u8 *player = (u8 *)&Player_work;
    s16 pos[4];

    switch (scene[6]) {
    case 0:
        Player_mode = 3;
        Player_action = 1;
        Player_place_x = 0;
        Player_place_y = -0xC1;
        Player_place_z = 0x5DC;
        Player_place_y_fixed = 0xFF3F0000;
        Player_place_z_fixed = 0x05DC0000;
        Player_place_heading = 0x800;
        Player_place_x_fixed = 0;
        Player_place_rot_x = 0;
        Player_place_rot_z = 0;
        *(u8 *)&Player_place_anim = 0x80;
        D_800B5226 = 0;
        D_800B5224 = 0;
        *player |= 3;
        Player_status_flag |= 0x10;
        func_80103A14(0);
        func_801039DC(0);
        pos[2] = 0x5DC;
        pos[0] = 0x96;
        pos[1] = -0xC1;
        *(void **)(scene + 0xA0) = Effect21_emitter_spawn(pos, 0xA, 1, 0x14, -3, 1, 1);
        pos[0] = 0;
        pos[1] = -0xC1;
        pos[2] = 0x898;
        *(void **)(scene + 0x9C) = Effect21_emitter_spawn(pos, 4, 2, 0x14, -3, 1, 0);
        pos[0] = -0x96;
        pos[1] = -0xC1;
        pos[2] = 0x960;
        *(void **)(scene + 0x98) = Effect21_emitter_spawn(pos, 0xA, 1, 0x14, -3, 1, 0);
        scene[6]++;
        break;
    case 1:
        *player &= 0xFE;
        scene[6]++;
        break;
    case 2:
        if (Screen_fade_state == 0) {
            func_801039DC(4);
            scene[5]++;
            Scene45_skip_bits &= ~0x80;
            scene[6]++;
        }
        break;
    }
    func_80103A4C();
    switch (*(s32 *)(scene + 0x10)) {
    case 0x1E:
        Effect21_tile_spawn(0, 0x50, 0, 0xF, 0x80, 3);
        break;
    case 0x28:
        Effect21_tile_spawn(0, 0x28, 3, 0x14, 0x60, 4);
        break;
    case 0x2D:
        Effect21_tile_spawn(0, 0x50, 2, 0x14, 0x80, 4);
    case 0x41:
        Effect21_tile_spawn(0, 0x32, 1, 0x14, 0x80, 6);
        break;
    }
    if (*(s32 *)(scene + 0x10) >= 0x1F && *(s32 *)(scene + 0x10) < 0x5A) {
        (*(u8 **)(scene + 0xA0))[0xD]++;
    } else if (*(s32 *)(scene + 0x10) == 0x5A) {
        Effect_free(*(void **)(scene + 0xA0));
    }
}

/* Scene 0x45 cue: sets bit 0 of the player's first byte and changes the player's face, again at
 * frame 0xF. */
void Scene45_cue_0_2(u8 *scene) {
    switch (*(s32 *)(scene + 0x10)) {
    case 0: {
        u8 *player = (u8 *)&Player_work;

        scene[6] = 0;
        *player |= 1;
        func_80103A14(4);
        func_801039DC(1);
        break;
    }
    case 0xF:
        func_80103A14(1);
        break;
    }
    func_80103A4C();
}

extern M2C_UNK Scene45_slot0_actor_entry;

/* Scene 0x45 cue: changes to area 2 and spawns a new slot 0 actor (kind 0x5B); steps byte 0xD
 * of the two remaining emitters and frees them at frame 0x40. */
void Scene45_cue_0_3(u8 *scene) {
    if (*(s32 *)(scene + 0x10) == 0) {
        Scene45_area_change_seamless(2, 0, 0, 0, 0);
        Sce_actor_spawn(&Scene45_slot0_actor_entry);
    } else if (*(s32 *)(scene + 0x10) < 0x40) {
        (*(u8 **)(scene + 0x9C))[0xD]++;
        (*(u8 **)(scene + 0x98))[0xD]++;
    } else if (*(s32 *)(scene + 0x10) == 0x40) {
        Effect_free(*(void **)(scene + 0x9C));
        Effect_free(*(void **)(scene + 0x98));
    }
}

/* Does nothing. */
void Scene45_cue_0_4(void) {
}

extern s32 Scene45_slot1_entry;

/* Scene 0x45 cue: on its first frame changes to area 0xB, hides the player, spawns a small
 * object of kind 0x3A and places the slot 0 actor with an upward speed. */
void Scene45_cue_0_5(u8 *scene) {
    u8 *actor = *(u8 **)(scene + 0x24);

    if (*(s32 *)(scene + 0x10) == 0) {
        Scene45_area_change_seamless(0xB, 0, 0, 0, 0);
        *(u8 *)&Player_work &= 0xFD;
        Sce_actor_spawn(&Scene45_slot1_entry);
        *(s16 *)(actor + 0x16) = -0x64;
        *(s16 *)(actor + 0x14) = 0;
        *(s16 *)(actor + 0x18) = -0xC8;
        *(s16 *)(actor + 0x46) = -0x18;
        *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0x14) << 16;
        *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
        *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
    }
}

/* Scene 0x45 cue: hides the slot 0 and slot 1 objects, changes to area 2 and puts the scripted
 * player on a mark; then moves the player 10 units a frame along +Z until frame 0x1C and
 * changes their face at frame 0x28. */
void Scene45_cue_0_6(u8 *scene) {
    u8 *player = (u8 *)&Player_work;

    switch (scene[6]) {
    case 0:
        **(s8 **)(scene + 0x28) &= ~2;
        **(s8 **)(scene + 0x24) &= ~2;
        *(s16 *)(*(u8 **)(scene + 0x24) + 0x46) = 0;
        Scene45_area_change_seamless(2, 0, -0xC1, 0x780, 0x800);
        Player_mode = 3;
        Player_action = 1;
        Player_place_y = -0xC1;
        Player_place_z = 0x780;
        Player_place_y_fixed = -0xC10000;
        Player_place_z_fixed = 0x07800000;
        Player_place_heading = 0x800;
        Player_place_x = 0;
        Player_place_x_fixed = 0;
        Player_place_rot_x = 0;
        Player_place_rot_z = 0;
        *(u8 *)&Player_place_anim = 0x81;
        D_800B5226 = 0;
        D_800B5224 = 0;
        *player |= 3;
        Player_status_flag |= 0x10;
        func_80103A14(2);
        func_801039DC(2);
        scene[6]++;
        break;
    case 1:
        Player_status_flag |= 0x10;
        Player_place_z += 0xA;
        Player_place_z_fixed = Player_place_z << 16;
        if (*(s32 *)(scene + 0x10) == 0x10) {
            *(u8 *)&Player_place_anim = 0x82;
        } else if (*(s32 *)(scene + 0x10) == 0x1C) {
            scene[6]++;
        }
        break;
    case 2:
        if (*(s32 *)(scene + 0x10) == 0x28) {
            func_801039DC(5);
        }
        break;
    }
    func_80103A4C();
}

/* Scene 0x45 cue: changes to area 0xB, hides the player and places the slot 0 actor with an
 * upward speed; the speed stops at frame 0x50, and at 0x6E speed 0x44 is set. */
void Scene45_cue_0_7(u8 *scene) {
    u8 *actor = *(u8 **)(scene + 0x24);

    switch (*(s32 *)(scene + 0x10)) {
    case 0:
        scene[6] = 0;
        Scene45_area_change_seamless(0xB, 0, 0, 0, 0);
        *(u8 *)&Player_work &= 0xFD;
        **(u8 **)(scene + 0x28) |= 2;
        *(s16 *)(actor + 0x16) = -0x12C;
        *(s16 *)(actor + 0x18) = -0x96;
        *(s16 *)(actor + 0x46) = -0x18;
        *(s16 *)(actor + 0x14) = 0;
        *(s16 *)(actor + 0x44) = 0;
        *actor |= 2;
        *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0x14) << 16;
        *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
        *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
        break;
    case 0x6E:
        *(s16 *)(actor + 0x44) = -0x18;
    case 0x50:
        *(s16 *)(actor + 0x46) = 0;
        break;
    }
}

/* Scene 0x45 cue: places the slot 0 actor with a small downward speed for 30 frames. */
void Scene45_cue_0_8(void *scene) {
    s32 frame;
    void *actor;

    frame = M2C_FIELD(scene, s32 *, 0x10);
    actor = M2C_FIELD(scene, void **, 0x24);
    switch (frame) {                              /* irregular */
    case 0:
        M2C_FIELD(actor, s16 *, 0x16) = -0x190;
        M2C_FIELD(actor, s16 *, 0x18) = -0x50;
        M2C_FIELD(actor, s8 *, 0xFB) = -1;
        M2C_FIELD(actor, s8 *, 0x103) = -1;
        M2C_FIELD(actor, s8 *, 0x107) = -1;
        M2C_FIELD(actor, s16 *, 0x46) = 4;
        M2C_FIELD(actor, s16 *, 0x14) = 0;
        M2C_FIELD(actor, s16 *, 0x44) = 0;
        M2C_FIELD(actor, u8 *, 0) = (u8) (M2C_FIELD(actor, u8 *, 0) | 2);
        M2C_FIELD(actor, s32 *, 0x1C) = (s32) (M2C_FIELD(actor, s16 *, 0x14) << 0x10);
        M2C_FIELD(actor, s32 *, 0x20) = (s32) (M2C_FIELD(actor, s16 *, 0x16) << 0x10);
        M2C_FIELD(actor, s32 *, 0x24) = (s32) (M2C_FIELD(actor, s16 *, 0x18) << 0x10);
        return;
    case 30:
        M2C_FIELD(actor, s16 *, 0x46) = 0;
        return;
    }
}

extern s32 Scene45_slot0_big_entry;

/* Scene 0x45 cue: frees the slot 1 object and the slot 0 actor and spawns a big actor of kind
 * 0x16 in slot 0; then moves two map blocks apart along X, 2 units a frame, until frame 0x96. */
void Scene45_cue_0_9(u8 *scene) {
    s16 pos[4];
    u8 step = scene[6];

    switch (step) {
    case 0:
        Small_obj_free(*(s32 *)(scene + 0x28));
        Actor_free(*(s32 *)(scene + 0x24));
        Sce_actor_spawn(&Scene45_slot0_big_entry);
        scene[6]++;
        break;
    case 1:
        if (*(s32 *)(scene + 0x10) < 0x96) {
            pos[0] = -0xF9;
            pos[1] = -1;
            pos[2] = -0x12;
            *(u16 *)(Map_cell_get((u16 *)pos) * 12 + 0x8015C000) -= 2;
            pos[0] = 0xF9;
            pos[1] = -1;
            pos[2] = -0x12;
            *(u16 *)(Map_cell_get((u16 *)pos) * 12 + 0x8015C000) += 2;
        } else {
            scene[6] = step + 1;
        }
        break;
    }
}

/* Scene 0x45 cue: at frame 0x96 sets the slot 0 big actor's speed (0x44) and, through bytes 0xC and
 * 0xD, has it start animation 0x15. */
void Scene45_cue_0_10(void *scene) {
    s32 frame;
    void *actor;

    frame = M2C_FIELD(scene, s32 *, 0x10);
    actor = M2C_FIELD(scene, void **, 0x24);
    switch (frame) {                              /* irregular */
    case 0x0:
        M2C_FIELD(scene, s8 *, 6) = 0;
        return;
    case 0x96:
        M2C_FIELD(actor, s16 *, 0x44) = 0x50;
        M2C_FIELD(actor, s8 *, 0xC) = 1;
        M2C_FIELD(actor, s8 *, 0xD) = 0x15;
        return;
    }
}

void Scene45_darken_draw(s32 shade);

/* Scene 0x45 cue: hides the slot 0 object, changes to area 2, puts the scripted player on a mark
 * and changes their face; draws the darkening tile every frame. */
void Scene45_cue_0_11(u8 *scene) {
    u8 *player = (u8 *)&Player_work;

    switch (*(s32 *)(scene + 0x10)) {
    case 0:
        **(u8 **)(scene + 0x24) &= 0xFD;
        Scene45_area_change_seamless(2, 0, -0xC1, 0x898, 0x800);
        Player_mode = 3;
        Player_action = 1;
        Player_place_y = -0xC1;
        Player_place_z = 0x898;
        Player_place_y_fixed = -0xC10000;
        Player_place_z_fixed = 0x08980000;
        Player_place_heading = 0x800;
        Player_place_x = 0;
        Player_place_x_fixed = 0;
        Player_place_rot_x = 0;
        Player_place_rot_z = 0;
        *(u8 *)&Player_place_anim = 0x83;
        D_800B5226 = 0;
        D_800B5224 = 0;
        *player |= 3;
        Player_status_flag |= 0x10;
        func_80103A14(3);
        func_801039DC(3);
        break;
    case 0x3C:
        func_801039DC(6);
        break;
    }
    func_80103A4C();
    Scene45_darken_draw(0x50);
}

/* Scene 0x45 cue: on the first frame changes to area 0xB, places the slot 0 big actor and has it
 * start animation 0x14; every frame moves the two map blocks together along X, 3 units a frame. */
void Scene45_cue_0_12(u8 *scene) {
    s16 pos[4];
    u8 *actor = *(u8 **)(scene + 0x24);

    if (*(s32 *)(scene + 0x10) == 0) {
        Scene45_area_change_seamless(0xB, 0, 0, 0, 0);
        *(s16 *)(actor + 0x16) = -1;
        *(s16 *)(actor + 0x18) = -0x15E;
        actor[0xC] = 1;
        actor[0xD] = 0x14;
        *(s16 *)(actor + 0x14) = 0;
        *(s16 *)(actor + 0x44) = 0;
        *actor |= 2;
        *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0x14) << 16;
        *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
        *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
    }
    pos[0] = -0xF9;
    pos[1] = -1;
    pos[2] = -0x12;
    *(u16 *)(Map_cell_get((u16 *)pos) * 12 + 0x8015C000) += 3;
    pos[0] = 0xF9;
    pos[1] = -1;
    pos[2] = -0x12;
    *(u16 *)(Map_cell_get((u16 *)pos) * 12 + 0x8015C000) -= 3;
}

extern s32 Scene45_slot0_entry;
extern M2C_UNK Scene45_start_camera_script;
extern M2C_UNK Scene45_start_cue_tbl;

/* Step 0 of scene 0x45: sets the right-hand weapon number to 0, hides the player, frees objects,
 * takes the camera, changes to area 0xF and spawns the slot 0 big actor (kind 0x13, variant 1);
 * once control has been taken from the player, starts a streamed sound and moves on. */
void Scene45_cue_start(u8 *scene) {
    u8 *player = (u8 *)&Player_work;

    switch (scene[5]) {
    case 0:
        Player_weapon_right_no = 0;
        *player &= 0xFD;
        Obj_work_flag_change(0x7E, 0x80);
        Sce_camera_start(0, 0, 0);
        Scene45_area_change_seamless(0xF, 0, 0, 0, 0);
        Sce_camera_script = &Scene45_start_camera_script;
        *(M2C_UNK **)(scene + 0xA4) = &Scene45_start_cue_tbl;
        *(s32 *)(scene + 0xC) = 0;
        Sce_actor_spawn(&Scene45_slot0_entry);
        scene[5]++;
        break;
    case 1:
        if (Pl_control_take_try((struct PL_WORK2 *)player) != 0) {
            scene[5]++;
        }
        break;
    case 2:
        Scene45_skip_bits = 0;
        Cd_xa_play(0x20010021);
        scene[5] = 0;
        scene[6] = 0;
        scene[7] = 0;
        scene[4]++;
        break;
    }
    Sce_camera_move();
    Sce_cue_update();
}

extern u8 Scene45_camera_script[];
extern u8 Scene45_cue_tbl[];

/* Step 1 of scene 0x45: waits for the streamed sound, sets the camera script and cue list, then
 * runs the current cue each frame. A skip sets bit 0 of the flag word; the step fades out,
 * frees the objects and ends when bit 0x80 allows it, or when the list reaches shot 0xFF. */
void Scene45_cue_run(u8 *scene) {
    switch (scene[5]) {
    case 0:
        Sce_camera_move();
        if (Cd_reading_check()) {
            Sce_cue_reset();
            Sce_camera_script = (M2C_UNK *)Scene45_camera_script;
            Scene45_skip_bits &= ~0x80;
            *(u8 **)(scene + 0xA4) = Scene45_cue_tbl;
            scene[5]++;
        }
        break;
    case 1:
        (*(void (**)(u8 *))(*(u8 **)(scene + 0xA4) + 4))(scene);
        if (!(Scene45_skip_bits & 0x80) && (Scene45_skip_bits & 1)) {
            Scene45_skip_bits |= 2;
            Screen_fade_start(8);
            Obj_work_flag_change(0x17E, 0x80);
            scene[5] = 0;
            scene[4]++;
        }
        Sce_camera_move();
        break;
    case 2:
        (*(void (**)(u8 *))(*(u8 **)(scene + 0xA4) + 4))(scene);
        Sce_camera_move();
        break;
    case 3:
        if (scene[8] != 0xFF) {
            (*(void (**)(u8 *))(*(u8 **)(scene + 0xA4) + 4))(scene);
            if (!(Scene45_skip_bits & 0x80) && (Scene45_skip_bits & 1)) {
                Screen_fade_start(8);
                Obj_work_flag_change(0x17E, 0x80);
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
    if (Sce_skip_check()) {
        Scene45_skip_bits |= 1;
    }
    Sce_cue_update();
}

s32 Map_area_cell_get(M2C_UNK, s16 *);
s32 Big_actor16_spawn();

/* Step 2 of scene 0x45: puts the player at the origin, resets the camera, sets the models of the
 * map blocks at two points in map grids 2 and 0xF, calls sound 0x2F, requests area 0xF of stage
 * 0x1A, spawns a big actor of kind 0x16 and ends the scene. If bit 1 of the flag word is set it
 * reads file 0xBF first. */
void Scene45_end(u8 *scene) {
    s16 pos[4];
    u8 *player = (u8 *)&Player_work;

    switch (scene[5]) {
    case 0:
        if (Screen_fade_state == 0) {
            Player_mode = 3;
            Player_action = 1;
            Player_place_y = -1;
            Player_place_y_fixed = -0x10000;
            Player_place_x = 0;
            Player_place_z = 0;
            Player_place_x_fixed = 0;
            Player_place_z_fixed = 0;
            Player_place_rot_z = 0;
            Player_place_rot_x = 0;
            Player_place_heading = 0x800;
            Player_place_anim = 0;
            D_800B5318 = 0;
            D_800B5319 = 0;
            *player |= 3;
            Player_status_flag |= 0x10;
            Cd_xa_control(0, 1, 0);
            if (Scene45_skip_bits & 2) {
                Cd_read_comb(0xBF);
            }
            scene[5]++;
        }
        break;
    case 1:
        if (Scene45_skip_bits & 2) {
            scene[5] = 2;
        } else {
            scene[5] = 3;
        }
        break;
    case 2:
        if (Cd_read_sync2() == 0) {
            scene[5]++;
        }
        break;
    case 3:
        if (!(Scene45_skip_bits & 2)) {
            Obj_work_flag_change(0x17E, 0x80);
        }
        Draw_scale_1();
        Camera_mode = 1;
        Camera_reset();
        if (Scene45_skip_bits != 0) {
            Screen_fade_start(0);
        }
        pos[0] = -0x100;
        pos[1] = 0;
        pos[2] = 0xB00;
        Map_block_model_set(Map_area_cell_get(2, pos), 0x40A00);
        Map_block_model_set(Map_area_cell_get(0xF, pos), 0x40A00);
        pos[0] = 0x100;
        pos[1] = 0;
        pos[2] = 0xB00;
        Map_block_model_set(Map_area_cell_get(2, pos), 0x40B00);
        Map_block_model_set(Map_area_cell_get(0xF, pos), 0x40B00);
        Area_change_state = -1;
        Area_change_stage_no = 0x1A;
        Area_change_area_no = 0xF;
        Area_change_pos_y = -1;
        Area_change_heading = 0x800;
        Area_change_pos = 0;
        Area_change_pos_z = 0;
        Area_change_pos_from_list = 0;
        Area_change_fade_out = 0xFF;
        Area_change_fade_in = 0xFF;
        *(s32 *)(scene + 0xA0) = Big_actor16_spawn();
        Sound_call(0x2F, 1, 0);
        Pl_control_return((struct PL_WORK2 *)player);
        scene[0] = 0;
        break;
    }
}

/* Scene 0x45: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene45_main(u8 *scene) {
    Scene45_step_tbl[scene[0x4]](scene);
}

/* Scene 0x46: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene46_main(u8 *scene) {
    D_80130514[scene[0x4]](scene);
}

RODATA_FILE(02);
/* Step 0 of the step table of scene 0x46: takes over the player and, once fades are over, loads disc file 0xC0,
   starts XA clip 0x2000001F, then sets the camera script and cue list, places the player and picks the first face
   picture lists. Byte 5 is its step; a skip press sets bit 0 of byte 0xA (bit 0x80 there blocks the skip). */
void Scene46_cue_start(void *sceneWork) {
    extern u8 Sound_fade_bits;
    extern u8 Scene46_camera_script[];
    extern u8 Scene46_cue_tbl[];
    extern s32 Hud_bar_free_all();
    extern void Scene46_face_a_set(s32 index);
    extern void Scene46_face_b_set(s32 index);
    extern M2C_UNK Scene46_face_step();
    u8 *scene = sceneWork;
    u8 *player = (u8 *)&Player_work;

    switch (scene[5]) {
    case 0:
        if (Pl_control_take_try((struct PL_WORK2 *)player) != 0) {
            player[8] = 3;
            player[9] = 0;
            scene[5]++;
        }
        break;
    case 1:
        if (Screen_fade_state == 0 && Sound_fade_bits == 0) {
            Sce_file_load(0xC0, 1, 1);
            Hud_bar_free_all();
            scene[0xA] = 0x80;
            scene[5]++;
        }
        break;
    case 2:
        if (Cd_read_sync2() == 0) {
            Cd_xa_play(0x2000001F);
            scene[5]++;
        }
        break;
    case 3:
        if (Cd_reading_check() != 0) {
            Sce_camera_start(0, 0, 0);
            Sce_camera_script = (M2C_UNK *)Scene46_camera_script;
            *(u8 **)(scene + 0xA4) = Scene46_cue_tbl;
            *(s32 *)(scene + 0xC) = 0;
            player[8] = 3;
            player[9] = 1;
            *(s16 *)(player + 0x438) = 0x80;
            *(s16 *)(player + 0x43A) = -1;
            *(s16 *)(player + 0x43C) = 0x580;
            *(s32 *)(player + 0x428) = 0x800000;
            *(s32 *)(player + 0x42C) = 0xFFFF0000;
            *(s32 *)(player + 0x430) = 0x5800000;
            *(s16 *)(player + 0x440) = 0;
            *(s16 *)(player + 0x442) = 0x800;
            *(s16 *)(player + 0x444) = 0;
            player[0x448] = 0x30;
            player[0x170] = 0;
            player[0xBD] |= 0x10;
            Scene46_face_a_set(0);
            Scene46_face_b_set(0);
            Sce_camera_move();
            Sce_cue_update();
            scene[5]++;
        }
        break;
    case 4:
        Screen_fade_start(6);
        Scene46_face_step();
        Sce_camera_move();
        Sce_cue_update();
        scene[4] = 1;
        scene[5] = 0;
        scene[6] = 0;
        scene[7] = 0;
        break;
    }
    if (Sce_skip_check() != 0) {
        scene[0xA] |= 1;
    }
}

M2C_UNK Screen_fade_start(M2C_UNK);
s32 Sce_skip_check();
M2C_UNK Sce_camera_move();
M2C_UNK Sce_cue_update();
M2C_UNK Scene46_face_step();

/* Step 1 of scene 0x46: runs the current cue's routine, the face pictures, camera and cues each frame.
   Byte 5 is 0 at first, 1 while a cue routine waits for the disc (no skip check) and 2 after that. A skip
   press while it is 0 or 2, or a cue with shot 0xFF while it is 2, moves to the end step. */
void Scene46_cue_run(void *sceneWork) {
    u8 phase;
    u8 skipBits;

    phase = M2C_FIELD(sceneWork, u8 *, 5);
    switch (phase) {                              /* irregular */
    case 1:
        M2C_FIELD(M2C_FIELD(sceneWork, void **, 0xA4), M2C_UNK (**)(void *), 4)(sceneWork);
        break;
    case 2:
        if (M2C_FIELD(sceneWork, u8 *, 8) != 0xFF) {
        case 0:
            M2C_FIELD(M2C_FIELD(sceneWork, void **, 0xA4), M2C_UNK (**)(void *), 4)(sceneWork);
            skipBits = M2C_FIELD(sceneWork, u8 *, 0xA);
            if (!(skipBits & 0x80) && (skipBits & 1)) {
                Screen_fade_start(8);
                goto block_11;
            }
        } else {
block_11:
            M2C_FIELD(sceneWork, s8 *, 4) = 2;
            M2C_FIELD(sceneWork, u8 *, 5) = 0U;
        }
        break;
    }
    if (Sce_skip_check() != 0) {
        M2C_FIELD(sceneWork, u8 *, 0xA) = (u8) (M2C_FIELD(sceneWork, u8 *, 0xA) | 1);
    }
    Scene46_face_step();
    Sce_camera_move();
    Sce_cue_update();
}

M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);
M2C_UNK Cd_xa_control(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Sce_phase_advance();
M2C_UNK Draw_scale_1();
M2C_UNK Camera_reset();
M2C_UNK Pl_control_return(struct PL_WORK2 *);
extern s16 Screen_fade_state;
extern s8 Camera_mode;
extern s16 D_800AD144;
extern s8 D_800B525C;
extern s8 D_800B5318;
extern s8 D_800B5319;

/* Step 2 of scene 0x46, the end: after the fade, restores the player, draw scale, camera and master volume and
   stops the XA sound; the next frame asks for stage 0x1B area 1, advances the story phase and ends the scene. */
void Scene46_end(void *sceneWork) {
    u8 phase;

    phase = M2C_FIELD(sceneWork, u8 *, 5);
    switch (phase) {                              /* irregular */
    case 0:
        if (Screen_fade_state == 0) {
            Obj_work_flag_change(0x156, 0x80);
            Pl_control_return(&Player_work);
            D_800B525C = 0;
            D_800B5318 = 0;
            D_800B5319 = 0;
            Draw_scale_1();
            Camera_mode = 1;
            Camera_reset();
            Cd_xa_control(0, 1, 0);
            D_800AD144 = 0x7F;
            M2C_FIELD(sceneWork, u8 *, 5) = (u8) (M2C_FIELD(sceneWork, u8 *, 5) + 1);
            return;
        }
        return;
    case 1:
        Area_change_state = 2;
        Area_change_stage_no = 0x1B;
        Area_change_area_no = 1;
        Area_change_pos = 0;
        Area_change_pos_y = 0;
        Area_change_pos_z = 0;
        Area_change_heading = 0;
        Area_change_pos_from_list = 0;
        Area_change_fade_out = 0xFF;
        Area_change_fade_in = 0xFF;
        Sce_phase_advance();
        M2C_FIELD(sceneWork, s8 *, 0) = 0;
        break;
    }
}

void Scene46_face_a_set(s32 index);
extern M2C_UNK Scene46_actor_tbl;

/* Cue shot 0 part 0: once the fade is over allows the skip; picks face list A 0xD at frame 0x5A and at frame 0x78
   spawns the slot 0 actor and moves to the next cue. */
void Scene46_cue_0_0(u8 *scene) {
    switch (scene[6]) {
    case 0:
        if (Screen_fade_state == 0) {
            scene[0xA] &= 0x7F;
            scene[6]++;
        }
        break;
    case 1:
        if (*(s32 *)(scene + 0x10) == 0x5A) {
            Scene46_face_a_set(0xD);
        }
        if (*(s32 *)(scene + 0x10) >= 0x78) {
            Sce_actor_spawn(&Scene46_actor_tbl);
            scene[6] = 0;
            Sce_cue_next();
        }
        break;
    }
}

/* Does nothing. */
void Scene46_cue_0_1(void) {
}

/* Does nothing. */
void Scene46_cue_0_2(void) {
}

void Scene46_area_change(u8 arg0);
M2C_UNK Scene46_tint_draw(M2C_UNK);
extern M2C_UNK D_80130534;

/* Cue shot 0 part 3: hides the player and the slot 0 actor, spawns a small object in slot 1, sets background layer 3
   and asks for area 0xD without a break. Every frame adds the brightening screen tint. */
void Scene46_cue_0_3(u8 *scene) {
    if (*(s32 *)(scene + 0x10) == 0) {
        *(s8 *)&Player_work &= ~2;
        **(s8 **)(scene + 0x24) &= ~2;
        Sce_actor_spawn(&D_80130534);
        D_800BBB38 = 3;
        Scene46_area_change(0xD);
    }
    Scene46_tint_draw(3);
}

s32 Scene46_tint_draw(M2C_UNK);
extern s8 Scene46_tint_time;

/* Cue shot 0 part 4: hides the slot 1 object, spawns the actors and shots of slots 2 to 0xA, then darkens the screen
   over 25 frames and holds it dark. */
void Scene46_cue_0_4(u8 *scene) {
    if (*(s32 *)(scene + 0x10) == 0) {
        s8 i;

        **(u8 **)(scene + 0x28) &= 0xFD;
        for (i = 2; i < 0xB; i++) {
            Sce_actor_spawn((M2C_UNK *)((u8 *)&Scene46_actor_tbl + i * 0x14));
        }
        Scene46_tint_time = 0;
        scene[6] = 0;
    }
    if (scene[6] == 0) {
        if (Scene46_tint_draw(0) != 0) {
            scene[6]++;
        }
    } else {
        Scene46_tint_draw(1);
    }
}

M2C_UNK Scene46_tint_draw(M2C_UNK);

/* Cue shot 0 part 5: holds the screen darkened. */
void Scene46_cue_0_5(void) {
    Scene46_tint_draw(1);
}

extern M2C_UNK D_801305FC;

/* Cue shot 0 part 6: first frame hides slots 2 to 0xA, turns background layer 3 off, spawns the slot 0xB actor and
   asks for area 0xC. */
void Scene46_cue_0_6(u8 *scene) {
    if (*(s32 *)(scene + 0x10) == 0) {
        s8 i;

        for (i = 2; i < 0xB; i++) {
            *((s8 **)(scene + 0x24))[i] &= ~2;
        }
        D_800BBB38 = 0;
        Sce_actor_spawn(&D_801305FC);
        Scene46_area_change(0xC);
    }
}

/* Cue shot 0 part 7: first frame hides the slot 0xB actor, shows the player and the slot 0 actor and asks for
   area 0xF. */
void Scene46_cue_0_7(u8 *scene) {
    if (*(s32 *)(scene + 0x10) == 0) {
        **(u8 **)(scene + 0x50) &= 0xFD;
        *(u8 *)&Player_work |= 2;
        **(u8 **)(scene + 0x24) |= 2;
        Scene46_area_change(0xF);
    }
}

void Scene46_face_b_set(s32 index);

/* Cue shot 0 part 8: puts the player (scripted mode) and the slot 0 actor at fixed places, then changes the player's
   animation and the two face picture lists at set cue frames. */
void Scene46_cue_0_8(u8 *scene) {
    u8 *actor;

    switch (*(s32 *)(scene + 0x10)) {
    case 0:
        Player_mode = 3;
        Player_action = 1;
        Player_place_x = 0x80;
        Player_place_y = -1;
        Player_place_z = 0x6C0;
        Player_place_x_fixed = 0x800000;
        Player_place_y_fixed = -0x10000;
        Player_place_z_fixed = 0x06C00000;
        Player_place_rot_x = 0;
        Player_place_heading = 0x800;
        Player_place_rot_z = 0;
        Player_status_flag |= 0x10;
        Scene46_face_a_set(0);
        Scene46_face_b_set(1);
        actor = *(u8 **)(scene + 0x24);
        *(s16 *)(actor + 0x16) = 8;
        *(s16 *)(actor + 0x18) = 0x740;
        *(s32 *)(actor + 0x20) = 0x80000;
        *(s32 *)(actor + 0x24) = 0x07400000;
        *(s16 *)(actor + 0x14) = 0x80;
        *(s32 *)(actor + 0x1C) = 0x800000;
        *(s16 *)(actor + 0x58) = 0;
        *(s16 *)(actor + 0x54) = 0;
        *(s16 *)(actor + 0x56) = 0xCE0;
        break;
    case 0xA:
        *(u8 *)&Player_place_anim = 0x80;
        Scene46_face_a_set(1);
        Scene46_face_b_set(0xB);
        break;
    case 0x1E:
        *(u8 *)&Player_place_anim = 0x81;
        Scene46_face_b_set(0xB);
        break;
    case 0x19:
    case 0x3C:
        Scene46_face_b_set(1);
        break;
    }
}

/* Does nothing. */
void Scene46_cue_0_9(void) {
}

/* Cue routine: on its first frame clears bit 0x02 of the player's byte 0, which stops the player
 * being drawn. */
void Scene46_cue_0_10(u8 *scene) {
    if (*(s32 *)(scene + 0x10) == 0) {
        u8 *player = (u8 *)&Player_work;

        *player &= 0xFD;
    }
}

/* Cue shot 0 part 11: shows the player again on the first frame. */
void Scene46_cue_0_11(u8 *scene) {
    if (*(s32 *)(scene + 0x10) == 0) {
        *(u8 *)&Player_work |= 2;
    }
}

/* Cue shot 0 part 12: changes the player's animation and the two face picture lists at set cue frames. */
void Scene46_cue_0_12(u8 *scene) {
    switch (*(s32 *)(scene + 0x10)) {
    case 0:
        Scene46_face_a_set(0);
        Scene46_face_b_set(0);
        *(u8 *)&Player_place_anim = 0x82;
        break;
    case 0x32:
        *(u8 *)&Player_place_anim = 0x83;
        Scene46_face_a_set(0xE);
        Scene46_face_b_set(0xC);
        break;
    case 0xBE:
    case 0x15E:
        Scene46_face_a_set(0xF);
        break;
    case 0x1F4:
        *(u8 *)&Player_place_anim = 0x84;
        Scene46_face_a_set(3);
        Scene46_face_b_set(0xD);
        break;
    case 0x208:
        Scene46_face_b_set(0xD);
        break;
    case 0x1FE:
    case 0x21E:
        Scene46_face_b_set(3);
        break;
    }
}

/* Cue shot 0 part 13: changes the player's animation and both face picture lists at cue frames 0x32 and 0x78. */
void Scene46_cue_0_13(u8 *scene) {
    switch (*(s32 *)(scene + 0x10)) {
    case 0x32:
        *(u8 *)&Player_place_anim = 0x85;
        Scene46_face_a_set(0x16);
        Scene46_face_b_set(0xE);
        break;
    case 0x78:
        *(u8 *)&Player_place_anim = 0x86;
        Scene46_face_a_set(0x17);
        Scene46_face_b_set(0x14);
        break;
    }
}

M2C_UNK Sce_actor_spawn(M2C_UNK *);
extern M2C_UNK D_80130610;

/* Cue shot 0 part 14: spawns the slot 0xC actor on the first frame. */
void Scene46_cue_0_14(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        Sce_actor_spawn(&D_80130610);
    }
}

/* Cue shot 0 part 15: hides the player and the slot 0xC actor, shows the slot 1 object, sets background layer 3 and
   asks for area 0xD. Every frame adds the brightening screen tint. */
void Scene46_cue_0_15(u8 *scene) {
    if (*(s32 *)(scene + 0x10) == 0) {
        Player_place_anim = 0x30;
        *(s8 *)&Player_work &= ~2;
        **(s8 **)(scene + 0x54) &= ~2;
        **(u8 **)(scene + 0x28) |= 2;
        D_800BBB38 = 3;
        Scene46_area_change(0xD);
    }
    Scene46_tint_draw(3);
}

/* Cue shot 0 part 16: shows slots 2 to 0xA again, then lifts the dark screen tint over 25 frames. */
void Scene46_cue_0_16(u8 *scene) {
    if (*(s32 *)(scene + 0x10) == 0) {
        s8 i;

        for (i = 2; i < 0xB; i++) {
            *((u8 **)(scene + 0x24))[i] |= 2;
        }
        Scene46_tint_time = 0;
        scene[6] = 0;
    }
    if (scene[6] == 0 && Scene46_tint_draw(2) != 0) {
        scene[6]++;
    }
}

s32 Scene46_tint_draw(M2C_UNK);
extern s8 Scene46_tint_time;

/* Cue shot 0 part 17: restarts the tint timer and lifts the dark screen tint over 25 frames once more. */
void Scene46_cue_0_17(void *sceneWork) {
    if (M2C_FIELD(sceneWork, s32 *, 0x10) == 0) {
        Scene46_tint_time = 0;
        M2C_FIELD(sceneWork, u8 *, 6) = 0U;
    }
    if ((M2C_FIELD(sceneWork, u8 *, 6) == 0) && (Scene46_tint_draw(2) != 0)) {
        M2C_FIELD(sceneWork, u8 *, 6) = (u8) (M2C_FIELD(sceneWork, u8 *, 6) + 1);
    }
}

/* Cue shot 0 part 18: first frame hides slots 1 to 0xA, turns background layer 3 off, shows the slot 0xB actor and
   asks for area 0xC. */
void Scene46_cue_0_18(u8 *scene) {
    if (*(s32 *)(scene + 0x10) == 0) {
        s8 i;

        for (i = 1; i < 0xB; i++) {
            *((s8 **)(scene + 0x24))[i] &= ~2;
        }
        D_800BBB38 = 0;
        **(u8 **)(scene + 0x50) |= 2;
        Scene46_area_change(0xC);
    }
}

/* Does nothing. */
void Scene46_cue_0_19(void) {
}

void Shot_free(void *work);
extern M2C_UNK D_80130624;

/* Cue shot 0 part 20: frees every slot's object, spawns a small object in slot 0 (its value at 0x48 falls by 8 a
   frame), sets background layer 2 and asks for area 0xE; then reads disc file 0xC1 and starts XA clip 0x20000021.
   The skip is blocked (byte 0xA bit 0x80; byte 5 is 1 while reading). Ends the cue itself once the drive is reading. */
void Scene46_cue_0_20(u8 *scene) {
    if (*(s32 *)(scene + 0x10) == 0) {
        s8 i;

        Actor_free(*(s32 *)(scene + 0x24));
        Small_obj_free(*(s32 *)(scene + 0x28));
        Actor_free(*(s32 *)(scene + 0x2C));
        Actor_free(*(s32 *)(scene + 0x30));
        for (i = 4; i < 0xA; i++) {
            Shot_free(((void **)(scene + 0x24))[i]);
        }
        Actor_free(*(s32 *)(scene + 0x4C));
        Actor_free(*(s32 *)(scene + 0x50));
        Actor_free(*(s32 *)(scene + 0x54));
        for (i = 0; i < 0xD; i++) {
            ((s32 *)(scene + 0x24))[i] = 0;
        }
        Sce_actor_spawn(&D_80130624);
        (*(u8 **)(scene + 0x24))[9] = 2;
        *(s32 *)(*(u8 **)(scene + 0x24) + 0x48) = 0x500;
        D_800BBB00 = 3;
        D_800BBB0C = 0;
        D_800BBB0E = 0;
        D_800BBB04 = 0;
        D_800BBB08 = 0;
        Cd_xa_control(0, 1, 0);
        scene[6] = 0;
        scene[0xA] |= 0x80;
        Scene46_area_change(0xE);
    } else {
        *(s32 *)(*(u8 **)(scene + 0x24) + 0x48) -= 8;
    }
    switch (scene[6]) {
    case 0:
        if (*(s32 *)(scene + 0x10) == 0xA) {
            Cd_read_comb(0xC1);
            scene[5] = 1;
            scene[6]++;
        }
        break;
    case 1:
        if (Cd_read_sync2() == 0) {
            scene[6]++;
        }
        break;
    case 2:
        if (*(s32 *)(scene + 0x10) >= 0xA0) {
            Cd_xa_play(0x20000021);
            scene[6]++;
        }
        break;
    case 3:
        if (Cd_reading_check() != 0) {
            scene[5] = 2;
            scene[6] = 0;
            Sce_cue_next();
        }
        break;
    }
}

extern M2C_UNK D_80130638;

/* Cue shot 0 part 21: allows the skip, frees the slot 0 small object, places the player, turns background layer 2 off,
   spawns a new slot 0 actor and asks for area 0xF; later frames change the face picture lists. */
void Scene46_cue_0_21(u8 *scene) {
    u8 *player = (u8 *)&Player_work;

    switch (*(s32 *)(scene + 0x10)) {
    case 1:
        scene[0xA] &= 0x7F;
        Small_obj_free(*(s32 *)(scene + 0x24));
        Player_mode = 3;
        Player_action = 1;
        Player_place_x = 0x80;
        Player_place_y = -1;
        Player_place_z = 0x640;
        Player_place_x_fixed = 0x800000;
        Player_place_y_fixed = -0x10000;
        D_800BBB00 = 0;
        Player_place_z_fixed = 0x06400000;
        Player_place_rot_x = 0;
        Player_place_heading = 0;
        Player_place_rot_z = 0;
        *player |= 2;
        Player_status_flag |= 0x10;
        Scene46_face_a_set(4);
        Scene46_face_b_set(4);
        *(u8 *)&Player_place_anim = 0x87;
        Sce_actor_spawn(&D_80130638);
        Scene46_area_change(0xF);
        break;
    case 0x2D:
        Scene46_face_b_set(0xF);
        break;
    case 0x37:
        Scene46_face_b_set(4);
        break;
    case 0x78:
        Scene46_face_a_set(0x10);
        break;
    }
}

/* Cue shot 0 part 22: changes the face picture lists and the player's animation at set cue frames. */
void Scene46_cue_0_22(u8 *scene) {
    switch (*(s32 *)(scene + 0x10)) {
    case 0:
        Scene46_face_a_set(4);
        Scene46_face_b_set(4);
        break;
    case 0x1E:
        Scene46_face_a_set(0x10);
        break;
    case 0x2D:
        Scene46_face_b_set(0xF);
        break;
    case 0x46:
        *(u8 *)&Player_place_anim = 0x88;
        break;
    case 0x5F:
        Scene46_face_b_set(4);
        break;
    }
}

/* Cue routine: on its first frame clears bit 0x02 of the player's byte 0, which stops the player
 * being drawn. */
void Scene46_cue_0_23(u8 *scene) {
    if (*(s32 *)(scene + 0x10) == 0) {
        u8 *player = (u8 *)&Player_work;

        *player &= 0xFD;
    }
}

/* Cue shot 0 part 24: shows the player, then changes the face picture lists and the player's animation at set cue
   frames. */
void Scene46_cue_0_24(u8 *scene) {
    u8 *player = (u8 *)&Player_work;

    switch (*(s32 *)(scene + 0x10)) {
    case 0:
        *player |= 2;
        Scene46_face_a_set(4);
        Scene46_face_b_set(4);
        break;
    case 0x78:
    case 0x136:
    case 0x1EA:
        Scene46_face_a_set(0x10);
        break;
    case 0x262:
        *(u8 *)&Player_place_anim = 0x89;
        Scene46_face_a_set(0x11);
        Scene46_face_b_set(0x10);
        break;
    }
}

/* Cue shot 0 part 25: changes the face picture lists and the player's animation in the first 20 cue frames. */
void Scene46_cue_0_25(u8 *scene) {
    switch (*(s32 *)(scene + 0x10)) {
    case 0:
        Scene46_face_a_set(5);
        Scene46_face_b_set(5);
        break;
    case 0xF:
        *(u8 *)&Player_place_anim = 0x8A;
        Scene46_face_a_set(0x12);
        break;
    case 0x14:
        Scene46_face_a_set(0xC);
        Scene46_face_b_set(6);
        break;
    }
}

/* Does nothing. */
void Scene46_cue_0_26(void) {
}

extern M2C_UNK D_8013064C;

/* Cue shot 0 part 27: first frame hides the player and the slot 0 actor, spawns a big actor in slot 1 and an actor in
   slot 2 and asks for area 0x10. */
void Scene46_cue_0_27(u8 *scene) {
    if (*(s32 *)(scene + 0x10) == 0) {
        *(s8 *)&Player_work &= ~2;
        **(s8 **)(scene + 0x24) &= ~2;
        Sce_actor_spawn(&D_8013064C);
        Sce_actor_spawn((M2C_UNK *)((u8 *)&D_8013064C + 0x14));
        Scene46_area_change(0x10);
    }
}

/* Cue shot 0 part 28: first frame hides slots 1 and 2, places and shows the player and the slot 0
   actor and asks for area 2; later frames change the player's animation and the face picture lists. */
void Scene46_cue_0_28(u8 *scene) {
    u8 *player = (u8 *)&Player_work;
    u8 *actor;

    switch (*(s32 *)(scene + 0x10)) {
    case 0:
        **(s8 **)(scene + 0x28) &= ~2;
        **(s8 **)(scene + 0x2C) &= ~2;
        Player_mode = 3;
        Player_action = 1;
        Player_place_x = 0x80;
        Player_place_y = -0xC1;
        Player_place_z = 0x640;
        Player_place_x_fixed = 0x800000;
        Player_place_y_fixed = -0xC10000;
        Player_place_z_fixed = 0x06400000;
        Player_place_rot_x = 0;
        Player_place_heading = 0;
        Player_place_rot_z = 0;
        *player |= 2;
        Player_status_flag |= 0x10;
        Scene46_face_a_set(6);
        Scene46_face_b_set(7);
        *(u8 *)&Player_place_anim = 0x80;
        actor = *(u8 **)(scene + 0x24);
        *(s16 *)(actor + 0x14) = 0x80;
        *(s16 *)(actor + 0x16) = -0xC1;
        *(s16 *)(actor + 0x18) = 0x5C0;
        *(s32 *)(actor + 0x1C) = 0x800000;
        *(s32 *)(actor + 0x20) = -0xC10000;
        *(s32 *)(actor + 0x24) = 0x05C00000;
        *(s16 *)(actor + 0x54) = *(s16 *)(actor + 0x58) = 0;
        *(s16 *)(actor + 0x56) = 0x800;
        *(u8 *)(actor + 0x0) |= 2;
        Scene46_area_change(2);
        break;
    case 0x46:
    case 0xB4:
        Scene46_face_a_set(0x13);
        break;
    case 0xFA:
        *(u8 *)&Player_place_anim = 0x8B;
        break;
    case 0xFE:
        Scene46_face_a_set(7);
        break;
    case 0x104:
        Scene46_face_a_set(8);
        break;
    case 0x124:
        Scene46_face_b_set(0x11);
        break;
    case 0x14A:
        Scene46_face_a_set(0x14);
        Scene46_face_b_set(0x11);
        break;
    case 0x168:
        Scene46_face_b_set(0x11);
        break;
    case 0x13B:
    case 0x159:
    case 0x186:
        Scene46_face_b_set(7);
        break;
    }
}

/* Cue shot 0 part 29: first frame hides the player and the slot 0 actor, shows the slot 1 and slot 2 objects and
   asks for area 0x10. */
void Scene46_cue_0_29(u8 *scene) {
    if (*(s32 *)(scene + 0x10) == 0) {
        *(s8 *)&Player_work &= ~2;
        **(s8 **)(scene + 0x24) &= ~2;
        **(u8 **)(scene + 0x28) |= 2;
        **(u8 **)(scene + 0x2C) |= 2;
        Scene46_area_change(0x10);
    }
}

M2C_UNK Big_actor_free();

/* Cue shot 0 part 30: frees the slot 1 big actor and slot 2 actor, shows the player and the slot 0 actor, asks for
   area 2; later frames change the face picture lists. */
void Scene46_cue_0_30(u8 *scene) {
    u8 *player = (u8 *)&Player_work;

    switch (*(s32 *)(scene + 0x10)) {
    case 0:
        Big_actor_free(*(s32 *)(scene + 0x28));
        Actor_free(*(s32 *)(scene + 0x2C));
        *(s32 *)(scene + 0x28) = 0;
        *(s32 *)(scene + 0x2C) = 0;
        *player |= 2;
        Scene46_face_a_set(6);
        Scene46_face_b_set(8);
        *(u8 *)&Player_place_anim = 0x80;
        **(u8 **)(scene + 0x24) |= 2;
        Scene46_area_change(2);
        break;
    case 0x2D:
    case 0x4B:
        Scene46_face_b_set(0x11);
        break;
    case 0x3C:
    case 0x5F:
        Scene46_face_b_set(8);
        break;
    case 0x69:
        Scene46_face_a_set(0x13);
        break;
    }
}

/* Cue shot 0 part 31: picks face picture lists at cue frame 1 and changes the player's animation at frames 1 and 0x14. */
void Scene46_cue_0_31(u8 *scene) {
    switch (*(s32 *)(scene + 0x10)) {
    case 1:
        Scene46_face_a_set(9);
        Scene46_face_b_set(9);
        *(u8 *)&Player_place_anim = 0x80;
        break;
    case 0x14:
        *(u8 *)&Player_place_anim = 0x8C;
        break;
    }
}

/* Cue shot 0 part 32: first frame hides the player and puts the slot 0 actor at its start place, shown. */
void Scene46_cue_0_32(u8 *scene) {
    u8 *actor;

    if (*(s32 *)(scene + 0x10) == 0) {
        *(u8 *)&Player_work &= 0xFD;
        actor = *(u8 **)(scene + 0x24);
        *(s16 *)(actor + 0x16) = -0xC1;
        *(s16 *)(actor + 0x18) = 0x620;
        *(s32 *)(actor + 0x20) = -0xC10000;
        *(s32 *)(actor + 0x24) = 0x06200000;
        *(s16 *)(actor + 0x14) = 0;
        *(s32 *)(actor + 0x1C) = 0;
        *(s16 *)(actor + 0x58) = 0;
        *(s16 *)(actor + 0x54) = 0;
        *(s16 *)(actor + 0x56) = 0x800;
        *actor |= 2;
    }
}

/* Cue shot 0 part 33: places and shows the player, changes the animation and face lists at set cue frames, and from
   frame 0xA9 moves the player and the slot 0 actor 0x10 a frame toward lower z. */
void Scene46_cue_0_33(u8 *scene) {
    u8 *player = (u8 *)&Player_work;
    u8 *actor;

    switch (*(s32 *)(scene + 0x10)) {
    case 0:
        Player_mode = 3;
        Player_action = 1;
        Player_place_y = -0xC1;
        Player_place_z = 0x640;
        Player_place_y_fixed = -0xC10000;
        Player_place_x = 0;
        Player_place_x_fixed = 0;
        Player_place_z_fixed = 0x06400000;
        Player_place_rot_x = 0;
        Player_place_heading = 0;
        Player_place_rot_z = 0;
        *player |= 2;
        Player_status_flag |= 0x10;
        scene[6] = 0;
        break;
    case 0xB:
        *(u8 *)&Player_place_anim = 0x8D;
        break;
    case 0x14:
        Scene46_face_a_set(0x14);
        Scene46_face_b_set(0x12);
        break;
    case 0x1E:
        Scene46_face_a_set(0xA);
        Scene46_face_b_set(0xA);
        break;
    case 0x3E:
        *(u8 *)&Player_place_anim = 0x8E;
        break;
    case 0x50:
        Scene46_face_a_set(0x15);
        break;
    case 0x8C:
        Scene46_face_a_set(0x15);
        Scene46_face_b_set(0x13);
        break;
    case 0x98:
        Scene46_face_b_set(0xA);
        break;
    case 0xA4:
        Scene46_face_a_set(0xB);
        *(u8 *)&Player_place_anim = 0x8F;
        break;
    case 0xA9:
        scene[6] = 1;
        break;
    }
    if (scene[6] == 1) {
        *(s16 *)(player + 0x43C) -= 0x10;
        *(s32 *)(player + 0x430) = *(s16 *)(player + 0x43C) << 16;
        actor = *(u8 **)(scene + 0x24);
        *(s16 *)(actor + 0x18) -= 0x10;
        *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
    }
}

extern u16 Scene46_bob_tbl[];

/* Cue shot 0 part 34, the last: moves the player and the slot 0 actor 0x10 a frame toward lower z, the actor bobbing
   by a 16-step height table; from cue frame 0x5A fades the screen and the master volume out and blocks the skip. */
void Scene46_cue_0_34(u8 *scene) {
    u8 *player = (u8 *)&Player_work;
    u8 *actor = *(u8 **)(scene + 0x24);
    u16 bob;

    if (*(s32 *)(scene + 0x10) == 2) {
        Player_place_anim = 1;
    }
    if (*(s32 *)(scene + 0x10) == 0x5A) {
        Screen_fade_start(0xA);
        scene[0xA] |= 0x80;
    }
    if (*(s32 *)(scene + 0x10) >= 0x5A) {
        s16 *fade = &D_800AD144;

        if (*fade > 0) {
            *fade -= 5;
            if (*fade < 0) {
                *fade = 0;
            }
        }
    }
    *(s16 *)(player + 0x43C) -= 0x10;
    *(s32 *)(player + 0x430) = *(s16 *)(player + 0x43C) << 16;
    bob = Scene46_bob_tbl[(*(s32 *)(scene + 0x10) - 2) & 0xF];
    *(s16 *)(actor + 0x18) -= 0x10;
    *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
    *(s16 *)(actor + 0x16) = bob - 0xC1;
    *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
}

/* Asks for a change to the given area of stage 0x17 without a break (state -1), with the player arriving at the
   scripted place and heading. */
void Scene46_area_change(u8 area) {
    Area_change_area_no = area;
    Area_change_state = -1;
    Area_change_stage_no = 0x17;
    Area_change_pos_from_list = 0;
    Area_change_fade_out = 0xFF;
    Area_change_fade_in = 0xFF;
    Area_change_pos = (s16) (u16) Player_place_x;
    Area_change_pos_y = (s16) (u16) Player_place_y;
    Area_change_pos_z = (s16) (u16) Player_place_z;
    Area_change_heading = (s16) (u16) Player_place_heading;
}

extern s32 Scene46_face_a_tbl[];
extern struct { s32 script; s32 pad; s8 a, b, c; } Scene46_face_state;

/* Selects face picture list A of the scene and restarts it. */
void Scene46_face_a_set(s32 index) {
    Scene46_face_state.c = 0;
    Scene46_face_state.b = 0;
    Scene46_face_state.a = 0;
    Scene46_face_state.script = Scene46_face_a_tbl[index];
}

extern s32 Scene46_face_b_tbl[];
extern struct { s32 script; u8 pad[3]; s8 a, b, c; } D_80139728;

/* Selects face picture list B of the scene and restarts it. */
void Scene46_face_b_set(s32 index) {
    D_80139728.c = 0;
    D_80139728.b = 0;
    D_80139728.a = 0;
    D_80139728.script = Scene46_face_b_tbl[index];
}

#include "stage_blink_state.h"

extern s8 D_8013972E;

/* Advances the two face picture lists of the scene by one frame (0x7E holds the last picture, 0x7F loops) and writes
   the two numbers to the player's face bytes (0x168, 0x169). */
M2C_UNK Scene46_face_step() {
    StageBlinkState *face = (StageBlinkState *)&Scene46_face_state;
    s8 next;

    next = face->list0[D_8013972E + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            D_8013972E = 0;
        } else {
            D_8013972E++;
        }
    }
    face->value0Copy = face->value0 = face->list0[face->index0];

    next = face->list1[face->index1 + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->index1 = 0;
        } else {
            face->index1++;
        }
    }
    face->value1Copy = face->value1 = face->list1[face->index1];
    D_800B5318 = face->value0;
    D_800B5319 = face->value1;
}

typedef struct { u32 addr : 24; u32 len : 8; } Tag;

/* Draws a half-transparent full-screen tile: mode 0 darkens more over 25 frames, 1 holds it dark, 2 lifts it, 3 adds
   a light tint. Returns 1 once a mode 0 or 2 ramp is done; the caller clears the frame counter before a ramp. */
s32 Scene46_tint_draw(mode)
    s32 mode;
{
    u8 *tile = *(u8 **)0x1F800070;
    u8 *drawMode;
    s32 done = 0;
    u8 *ot;
    u8 frame;

    tile[3] = 3;
    tile[7] = 0x60;
    *(s16 *)(tile + 0xC) = 0x140;
    *(s16 *)(tile + 0xA) = 0;
    *(s16 *)(tile + 0x8) = 0;
    *(s16 *)(tile + 0xE) = 0xF0;
    tile[7] |= 2;

    switch (mode) {
    case 0:
        frame = *(u8 *)&Scene46_tint_time;
        if (frame < 0x19) {
            tile[4] = tile[5] = tile[6] = frame * 2;
        } else {
            done = 1;
            tile[4] = tile[5] = tile[6] = 0x32;
        }
        frame = *(u8 *)&Scene46_tint_time;
        if (frame < 0xFF) {
            Scene46_tint_time = frame + 1;
        }
        break;
    case 1:
        tile[4] = tile[5] = tile[6] = 0x32;
        break;
    case 2:
        frame = *(u8 *)&Scene46_tint_time;
        if (frame < 0x19) {
            tile[4] = tile[5] = tile[6] = 0x32 - frame * 2;
        } else {
            done = 1;
            tile[4] = tile[5] = tile[6] = 0;
        }
        frame = *(u8 *)&Scene46_tint_time;
        if (frame < 0xFF) {
            Scene46_tint_time = frame + 1;
        }
        break;
    case 3:
        tile[4] = tile[5] = tile[6] = 0x30;
        break;
    }

    drawMode = *(u8 **)0x1F800070 += 0x28;
    if (mode != 3) {
        SetDrawMode(drawMode, 0, 0, 0x4F, 0);
    } else {
        SetDrawMode(drawMode, 0, 0, 0x2F, 0);
    }
    *(u8 **)0x1F800070 += 0x28;
    ot = Draw_buf_now;
    ((Tag *)tile)->addr = ((Tag *)(ot + 0x74))->addr;
    ((Tag *)(ot + 0x74))->addr = (u32)tile;
    ((Tag *)drawMode)->addr = ((Tag *)(ot + 0x74))->addr;
    ((Tag *)(ot + 0x74))->addr = (u32)drawMode;
    return done;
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

s32 Sight_probe_check(s32, s32);
void Obj_drops_row_spawn();
s32 Actor03_patrol_pick();
s32 Actor03_damage_take();

typedef struct { s16 x, y, z, pad; } Vec16_801076CC;

typedef struct {
    u8 kind, pad1, size, look;
    u8 pad4[0x34];
    Vec16_801076CC pos;
} Effect_801076CC;

typedef struct {
    u16 flags;
    s16 count, timer, move, pause, total;
    u8 padC[0x18];
    u8 sight[0x10];
    s16 rest, wait, fuse;
    u8 pad3A[6];
    Effect_801076CC *effect;
} Work_801076CC;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[5];
    u8 routine, stage, step;
    u8 padC[2];
    u8 blocked;
    u8 padF[5];
    Vec16_801076CC pos;
    u8 pad1C[0x52];
    s16 life;
    u8 pad70[0x110];
    Vec16_801076CC centre;
    u8 pad188[0x328 - 0x188];
    Work_801076CC work;
} Actor_801076CC;

/* Play mode. Notes whether the actor sees the player (flag 0x10; never with
   variant bit 0x20), takes a pending hit (flag 2) and runs the action. When
   the action is done (flag 1) picks the next: after a turn the one stored in
   byte 0xE; after a flinch at life 50 or less the self destruct; else the
   chase on sight or a new patrol step. Runs the countdowns (rest, wait, and
   the damage build-up) and, with flag 0x40, the death fuse: blast, pickups,
   free. */
void Actor03_play(Actor_801076CC *actor) {
    extern void (*Actor03_act_tbl[])();
    Work_801076CC *work = &actor->work;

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
        Sound_call2(0xA1, &actor->centre);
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
void Actor03_free(void) {
    ((void (*)())Actor_free)();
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

extern M2C_UNK Player_pos;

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
    } Work_80103B98;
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
        Work_80103B98 work;
    } Actor_80103B98;
    Actor_80103B98 *actor = arg;
    Work_80103B98 *work = &actor->work;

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
extern M2C_UNK Player_pos;
void Obj_move_by_heading(void *, s32, s32, s32);
s32 Obj_map_collide(void *);

typedef struct { s16 x, y, z, pad; } Vec16_80107D68;
typedef struct { s32 x, y, z, pad; } Vec32_80107D68;

typedef struct {
    u8 pad0[0xA];
    u8 pause;
    u8 padB[5];
} Move_80107D68;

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
} Work_80107D68;

typedef struct {
    u8 pad0[2];
    u8 moveSet, bits;
    u8 pad4[5];
    u8 routine, stage, sub;
    u8 padC;
    u8 wait;
    u8 padE[6];
    Vec16_80107D68 pos;
    Vec32_80107D68 fixed;
    Vec16_80107D68 prevPos;
    Vec32_80107D68 prevFixed;
    u8 pad44[0x12];
    s16 angle;
    u8 pad58[0xC];
    s16 turnRate;
    u8 pad66[0xAC - 0x66];
    u8 action;
    u8 padAD[0x328 - 0xAD];
    Work_80107D68 work;
} Actor_80107D68;

#define ABS_80107D68(x) ((x) < 0 ? -(x) : (x))

/* Rush: after a wind up of about ten frames runs along the floor at speed
   0x300, straight at first and turning toward the player (rate 0x100) only in
   the last few frames, with the contact attack of its parameter row on. A hit
   with bit 0x2000000 (its attack connected) turns the attack off and goes to
   action 6. A wall ends the run; a floor step over 32 puts it back and starts
   action 8. Ends with a short landing and sets the frames of rest; with
   variant bit 0x20 the actor is removed at the landing instead. */
void Actor03_act_attack_rush(Actor_80107D68 *actor) {
    Work_80107D68 *work = &actor->work;

    if (actor->work.hit & 0x2000000) {
        actor->work.pause = 0;
    }
    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 2;
        actor->turnRate = 0;
        work->timer = 5;
        work->pause = ((Move_80107D68 *)(*(u8 ***)&Actor_param_tbl)[actor->moveSet])[work->move].pause;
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
        Sound_call2(0xB4, &actor->pos);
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
            if (ABS_80107D68(actor->pos.y - actor->prevPos.y) > 0x20) {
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
#undef ABS_80107D68

void Actor03_shot_spawn();

typedef struct { s16 x, y, z, pad; } Vec16_8010808C;
typedef struct { s32 x, y, z, pad; } Vec32_8010808C;

typedef struct {
    u8 pad0[0xC];
    u8 rest;
    u8 padD[3];
} Move_8010808C;

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer, move, pause;
    u8 padA[0x2A];
    s16 rest;
} Work_8010808C;

typedef struct {
    u8 pad0[2];
    u8 moveSet;
    u8 pad3[7];
    u8 stage;
    u8 padB[9];
    Vec16_8010808C pos;
    Vec32_8010808C fixed;
    Vec16_8010808C prevPos;
    Vec32_8010808C prevFixed;
    u8 pad44[0xAC - 0x44];
    u8 action;
    u8 padAD[0x328 - 0xAD];
    Work_8010808C work;
} Actor_8010808C;

#define ABS_8010808C(x) ((x) < 0 ? -(x) : (x))

/* Moves the actor along the way it faces, puts it on the ground, and puts
   it back where it was if the ground changed height by more than 32. It is
   written out at each of its three uses, as the original's layout shows. */
#define SLIDE_8010808C(actor, speed) \
    ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, speed, 0, 0); \
    ((s32 (*)(void *))Obj_map_collide)(actor); \
    actor->pos.y = ((s32 (*)(void *))Obj_ground_height_get)(actor); \
    actor->fixed.y = actor->pos.y << 16; \
    if (ABS_8010808C(actor->pos.y - actor->prevPos.y) > 0x20) { \
        actor->pos = actor->prevPos; \
        actor->fixed = actor->prevFixed; \
    }

/* Shoot: steps back, waits (no wait with the second parameter row), fires its
   shot, recoils with less speed each frame, then steps forward. Ends by
   setting the rest countdown from the parameter row (byte 0xC). */
void Actor03_act_shoot(Actor_8010808C *actor) {
    Work_8010808C *work = &actor->work;

    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        actor->action = 0x15;
        work->timer = 0xD;
        work->pause = 0;
        Sound_call2(0xB1, &actor->pos);
    case 1:
        if (--work->timer < 0) {
            actor->stage = 2;
            if (work->move != 0) {
                work->timer = 0;
            } else {
                work->timer = 0x10;
            }
        } else {
            SLIDE_8010808C(actor, -0x70);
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
            SLIDE_8010808C(actor, -work->timer << 5);
            break;
        }
    case 4:
        if (--work->timer < 0) {
            work->rest = ((Move_8010808C *)(*(u8 ***)&Actor_param_tbl)[actor->moveSet])[work->move].rest;
            work->flags |= 1;
            break;
        }
        SLIDE_8010808C(actor, 0xE0);
        break;
    }
}
#undef SLIDE_8010808C
#undef ABS_8010808C

void Vec_fixed_to_short();

typedef struct { s16 x, y, z, pad; } Vec16_80108318;
typedef struct { s32 x, y, z, pad; } Vec32_80108318;

typedef struct {
    u8 pad0[0xA];
    u8 pause;
    u8 padB[5];
} Move_80108318;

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
} Work_80108318;

typedef struct {
    u8 pad0[2];
    u8 moveSet;
    u8 pad3[7];
    u8 stage;
    u8 padB[9];
    Vec16_80108318 pos;
    Vec32_80108318 fixed;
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
    Work_80108318 work;
} Actor_80108318;

/* Self destruct: slides forward, the way it faced at the start, with its
   contact attack on for up to 115 frames (moving only after the first 15),
   falling where there is no floor and bouncing off walls. A hit with bit
   0x2000000 (its attack connected) ends the slide early. Then sets life to 0
   and flag 0x40, which starts the death fuse. Ends at once if life is already
   gone. The two starting speeds are shifted as unsigned values: the original
   uses a logical shift there. */
void Actor03_act_self_destruct(Actor_80108318 *actor) {
    Work_80108318 *work = &actor->work;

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
        actor->work.pause = ((Move_80108318 *)(*(u8 ***)&Actor_param_tbl)[actor->moveSet])[actor->work.move].pause;
        actor->work.flags &= ~8;
    case 1:
        if (actor->frame == 1) {
            Sound_call2(0xB5, &actor->pos);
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
                    Sound_call2(0xDE, &actor->pos);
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

s32 Obj_map_collide(void *);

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

extern M2C_UNK Player_pos;
extern u8 Actor03_hurt_back_tbl[];
extern u8 D_80131605[];

typedef struct {
    u16 flags, pad2;
    s16 timer;
    u8 pad6[0x48 - 6];
    s32 hit;
} BounceState_80104838;

/* Knocked back by a heavy hit: thrown backward, bouncing with lower
   hops (timings from Actor03_hurt_back_tbl), turning its hit sphere off if life is gone. After the
   fifth landing it is done if dead; if not, it turns toward the player for a while first. */
void Actor03_act_hurt_back(u8 *actor) {
    BounceState_80104838 *state = (BounceState_80104838 *)(actor + 0x328);
    s16 turn;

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
        *(s16 *)(actor + 0x46) = (D_80131605[actor[0xB]] - state->timer) << 3;
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44) << 4, *(s16 *)(actor + 0x46) << 4, 0);
        state->hit = Obj_map_collide((UpdateActor *)actor);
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

typedef struct { s16 x, y, z, pad; } Vec16_80108958;

typedef struct {
    u8 pad0[0xB];
    u8 pause;
    u8 padC[4];
} Move_80108958;

typedef struct {
    u16 flags;
    s16 count, timer, move, pause;
    u8 padA[0x32];
    u8 *steps;
    u8 pad40[4];
    s16 turn;
    u8 pad46[2];
    s32 hit;
} Work_80108958;

typedef struct {
    u8 pad0[2];
    u8 moveSet, kind;
    u8 pad4[6];
    u8 stage, step;
    u8 padC[8];
    Vec16_80108958 pos;
    u8 pad1C[0x28];
    s16 speed, climb;
    u8 pad48[0xE];
    s16 angle;
    u8 pad58[0x16];
    s16 life;
    u8 pad70[0xAC - 0x70];
    u8 action;
    u8 padAD[0x328 - 0xAD];
    Work_80108958 work;
} Actor_80108958;

/* Thrown forward in bounces: each bounce takes its time and height from a
   table of five byte pairs. Variant bit 0x40 uses the slower table and has
   the contact attack on. After the last landing it is done if life is gone;
   else it turns toward the player for a while first. */
void Actor03_act_hurt_forward(Actor_80108958 *actor) {
    Work_80108958 *work = &actor->work;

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
            work->pause = ((Move_80108958 *)(*(u8 ***)&Actor_param_tbl)[actor->moveSet])[work->move].pause;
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
            Sound_call2(0xDE, &actor->pos);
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

extern s16 Player_heading;
s32 Vec_heading();

typedef struct { s16 x, y, z, pad; } Vec16_80108C24;
typedef struct { s32 x, y, z, pad; } Vec32_80108C24;

typedef struct {
    u16 flags;
    s16 count, timer, move, pause;
    u8 padA[0x2A];
    s16 rest, wait;
    u8 pad38[0xC];
    s16 turn, aim;
    s32 hit;
} Work_80108C24;

typedef struct {
    u8 pad0[9];
    u8 routine;
    u8 stage, step;
    u8 padC[2];
    u8 blocked;
    u8 padF[5];
    Vec16_80108C24 pos;
    Vec32_80108C24 fixed;
    Vec16_80108C24 prevPos;
    Vec32_80108C24 prevFixed;
    u8 pad44[0x12];
    s16 angle;
    u8 pad58[0x28];
    u32 range;
    u8 pad84[0x22];
    s8 frame;
    u8 padA7[5];
    u8 action;
    u8 padAD[0x328 - 0xAD];
    Work_80108C24 work;
} Actor_80108C24;

#define ABS_80108C24(x) ((x) < 0 ? -(x) : (x))

/* Chase: walks toward the player, turning a little each frame. Goes to the
   rush (action 3) when the player is seen and far; to the turn and then the
   shot when a wall or a floor step stops it; to the close attack (10) when
   very close and its wait is over; to the shot (4) when in middle range,
   rested, facing the player and in front of the player. Else, without sight,
   marks the action done. */
void Actor03_act_chase(Actor_80108C24 *actor) {
    Work_80108C24 *work = &actor->work;
    Vec16_80108C24 *pos;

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
            Sound_call2(0xB0, pos);
        }
        actor->pos.y = ((s32 (*)(void *))Obj_ground_height_get)(actor);
        actor->fixed.y = actor->pos.y << 16;
        if (ABS_80108C24(actor->pos.y - actor->prevPos.y) > 0x20) {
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
        if (work->rest == 0 && actor->range < 0x120000 && ABS_80108C24(work->turn) < 0x10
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
#undef ABS_80108C24

#ifndef ABS
#define ABS(x) ((x) < 0 ? -(x) : (x))
#endif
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

typedef struct { s16 x, y, z, flag; } Vec16_8010927C;

typedef struct {
    u8 pad0[9];
    u8 limit;
    u8 padA[6];
} Move_8010927C;

typedef struct {
    u16 flags;
    s16 count, timer, move, pause, total;
    u8 padC[8];
    s32 hit;
    u8 pad18[4];
    Vec16_8010927C from;
    u8 pad24[0x20];
    s16 turn;
} Work_8010927C;

typedef struct {
    u8 pad0[2];
    u8 moveSet, kind;
    u8 pad4[5];
    u8 routine, stage, step;
    u8 padC[8];
    Vec16_8010927C pos;
    u8 pad1C[0x3A];
    s16 angle;
    u8 pad58[0x16];
    s16 life;
    u8 pad70[0x42];
    s16 lifeBefore;
    u8 padB4[0xAA];
    s16 flash;
    u8 pad160[0x328 - 0x160];
    Work_8010927C work;
} Actor_8010927C;

#define LIMIT_8010927C (((Move_8010927C *)(*(u8 ***)&Actor_param_tbl)[actor->moveSet])[work->move].limit)

/* Takes a pending hit. The low 24 bits of the hit word are the damage; a hit
   with none of 0x38000000 only makes a sound. While flag 8 is set the damage
   builds up: a heavy hit (0x20000000), a killing one or enough small ones
   throws the actor backward (action 7) or forward (8) by the side the hit
   came from; less makes it flinch (6), except with the second parameter row.
   At life 0 it sets flag 0x40 (death fuse). Always returns 1. */
s32 Actor03_damage_take(Actor_8010927C *actor) {
    Work_8010927C *work = &actor->work;
    Vec16_8010927C *pos;
    s32 damage;

    damage = work->hit & 0xFFFFFF;
    if (damage != 0) {
        if (work->hit & 0x38000000) {
            actor->lifeBefore = actor->life;
            actor->life -= damage;
            if (actor->life <= 0) {
                work->flags = (work->flags & ~2) | 0x48;
                damage = LIMIT_8010927C;
            }
            if (work->flags & 8) {
                work->total += damage;
                if (!(work->hit & 0x20000000) && work->total < LIMIT_8010927C) {
                    if (work->move == 0) {
                        if (actor->routine != 6) {
                            *(s16 *)&actor->stage = 0;
                        }
                        actor->routine = 6;
                    }
                    Sound_call2(0xA0, &actor->pos);
                } else if (actor->routine == 5) {
                    Sound_call2(0xA0, &actor->pos);
                } else {
                    pos = &actor->pos;
                    Sound_call2(0xA2, pos);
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
            } else if (!(work->hit & 0x20000000) && work->total < LIMIT_8010927C) {
                Sound_call2(0xA0, &actor->pos);
            } else if (actor->routine != 5) {
                Sound_call2(0xA2, &actor->pos);
            } else {
                Sound_call2(0xA0, &actor->pos);
            }
            actor->flash = 0x7FFF;
            actor->kind &= ~0x40;
        } else {
            Sound_call2(0xA3, &actor->pos);
        }
    }
    return 1;
}
#undef LIMIT_8010927C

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
s32 func_8010BEA8(struct ACTOR_WORK *, s16, s32);
void Npc_talk_try(UpdateActor *);
extern void (*Npc_act_tbl[])(UpdateActor *);

/* One frame of a townsperson; does nothing while the player is out of its range.
 * Takes an examine by the player, runs the action for byte 9, then keeps the actor
 * on the floor (unless options bit 5), steps the animation and queues its shadow. */
void Npc_play(UpdateActor *actor) {
    ActorParams *params = &Npc_shadow_tbl[actor->kind];
    UpdateState *state = &actor->state;

    if (!(func_8010BEA8((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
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
    } else if (func_8010BEA8((void *) actor, 0x40, 0x64) & 0xFF) {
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
        if (func_8010BEA8(actor, 0x40, 0x64) & 0xFF) {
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

void Obj_move_by_heading(void *, s32, s32, s32);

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
    } else if ((u8)func_8010BEA8((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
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
        if ((u8)func_8010BEA8((void *)actor, 0x40, 0x64)) {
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
        if (func_8010BEA8(actor, 0x40, 0x64) & 0xFF) {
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

    if ((u8)func_8010BEA8((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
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

/* Wandering townsperson, running in a circle: moves forward while turning
   0x80 a frame, until the time is up (step 1). With the player just ahead it
   goes to step 6, the half turn; it first stores the step and animation, but
   no step of the wander action reads them back. */
void Npc_act_wander_circle(struct ACTOR_WORK *actor) {
    u16 time_left;
    u8 step;

    if (func_8010BEA8(actor, 0x40, 0x64) & 0xFF) {
        step = M2C_FIELD(actor, u8 *, 0xA);
        M2C_FIELD(actor, u8 *, 0xA) = 6U;
        M2C_FIELD(actor, s16 *, 0x360) = (s16) step;
        M2C_FIELD(actor, s16 *, 0x362) = (s16) M2C_FIELD(actor, u8 *, 0xAC);
        M2C_FIELD(actor, u8 *, 0xAC) = Npc_idle_anim_get(M2C_FIELD(actor, u8 *, 2));
        return;
    }
    time_left = M2C_FIELD(actor, u16 *, 0x350) - 1;
    M2C_FIELD(actor, u16 *, 0x350) = time_left;
    if ((time_left << 0x10) == 0) {
        M2C_FIELD(actor, u8 *, 0xA) = 1U;
    }
    Obj_move_by_heading((NpcActor *) actor, M2C_FIELD(actor, s16 *, 0x44), 0, 0);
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
    if ((u8)func_8010BEA8((struct ACTOR_WORK *)actor, 0xFA, 0xC8)) {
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
s32 func_8010BEA8(ACTOR_WORK *actor, s16 ahead, s32 range) {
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

extern u8 Scene_part[];
extern s32 Scene_cue_time;
void Actor11_init(u8 *obj, s16 *state);
void Actor11_talk_mesh_run(void *arg0, void *arg1);
/* Actor of a scripted scene. Mode 1 watches part 0xE of the scene's cue and
   turns the talking flag on and off at set frames; part 0xF ends that. Then
   swaps the talking mesh, animates and queues the shadow. */
void Actor11_main(UpdateActor *actor) {
    s16 *state;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    state = (s16 *)&actor->state;
    switch (actor->routine) {
    case 0:
        Actor11_init((u8 *)actor, state);
        break;
    case 1:
        if (Scene_part[0] == 0xE) {
            switch (Scene_cue_time) {
            case 0x3C:
            case 0x50:
            case 0x7D:
            case 0xB9:
            case 0x186:
            case 0x2B2:
            case 0x334:
                *(s16 *)((u8 *)actor + 0x34A) = 1;
                break;
            case 0x1E:
            case 0x46:
            case 0x6E:
            case 0xA8:
            case 0x163:
            case 0x288:
            case 0x320:
            case 0x382:
                state[1] = 0;
                break;
            }
        } else if (Scene_part[0] == 0xF) {
            actor->routine++;
        }
        break;
    }
    Actor11_talk_mesh_run(actor, state);
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, state[0]);
    } else {
        Obj_anim_step(actor);
    }
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x24, 0x200, 0);
    }
}

/* Mode 0: loads the model, starts animation 1 at its first step, sets the
   talking flag and goes to mode 1. */
void Actor11_init(u8 *obj, s16 *state) {
    *obj |= 2;
    Obj_model_set((s32)obj, 0);
    *(s32 *)(obj + 0x158) = 0x2000200;
    *(s32 *)(obj + 0x15C) = 0x42100200;
    *(s32 *)(obj + 0x78) = 0;
    obj[0xAC] = 1;
    obj[0xAD] = 0xFF;
    state[0] = 0;
    state[1] = 1;
    obj[8] = 1;
    obj[9] = 0;
    obj[0xA] = 0;
    obj[0xB] = 0;
}

/* While the talking flag is set, switches the mesh of model part 7 between 7
   and 8 every 4 frames; otherwise holds 7. Probably a mouth (guess). */
void Actor11_talk_mesh_run(void *actor, void *state) {
    u8 mesh;

    if (M2C_FIELD(state, s16 *, 2) == 0) {
        M2C_FIELD(actor, u8 *, 0x114) = 7U;
        return;
    }
    if (!(M2C_FIELD(actor, u8 *, 0xE) & 3)) {
        mesh = 7;
        if (M2C_FIELD(actor, u8 *, 0x114) == 7) {
            mesh = 8;
        }
        M2C_FIELD(actor, u8 *, 0x114) = mesh;
    }
    M2C_FIELD(actor, u8 *, 0xE) = (u8) (M2C_FIELD(actor, u8 *, 0xE) + 1);
}

extern void (*Actor30_variant_tbl[])(u8 *, u8 *, u8 *);
extern s32 D_80131DFC[];
typedef struct { s16 v[4]; } PackedVec_8010C2B0;
typedef struct { s32 v[4]; } WideVec_8010C2B0;

/* Saves last frame's position and angles, runs the routine of its variant
   (given the scene record), then animates and queues the shadow. */
void Actor30_main(u8 *obj) {
    *(PackedVec_8010C2B0 *)(obj + 0x2C) = *(PackedVec_8010C2B0 *)(obj + 0x14);
    *(WideVec_8010C2B0 *)(obj + 0x34) = *(WideVec_8010C2B0 *)(obj + 0x1C);
    *(PackedVec_8010C2B0 *)(obj + 0x5C) = *(PackedVec_8010C2B0 *)(obj + 0x54);
    obj[0xAD] = obj[0xAC];
    Actor30_variant_tbl[obj[3]](obj, Scene_work, obj + 0x348);
    if (obj[0xAC] != obj[0xAD]) {
        Obj_anim_set(obj, obj[0xAC], *(s16 *)(obj + 0x348));
    } else {
        Obj_anim_step((UpdateActor *)obj);
    }
    if (*obj & 2) {
        Shadow_queue_obj((UpdateActor *)obj, D_80131DFC[obj[3]], 0x200, 0);
    }
}

extern s32 Actor30_model_kind_tbl[];
extern u16 Actor30_anim_tbl[];

/* Set-up of all variants: loads the model of the actor kind that a table
   gives for the variant (byte 2 is changed only for the load), starts the
   variant's animation and goes to mode 1. */
void Actor30_init(u8 *obj, s16 *state) {
    *obj |= 2;
    obj[2] = Actor30_model_kind_tbl[obj[3]];
    Obj_model_set((s32)obj, 0);
    obj[2] = 0x30;
    *(s32 *)(obj + 0x158) = 0x2000200;
    *(s32 *)(obj + 0x15C) = 0x42100200;
    *(s32 *)(obj + 0x78) = 0;
    obj[0xAC] = Actor30_anim_tbl[obj[3]];
    obj[0xAD] = 0xFF;
    state[0] = 0;
    obj[8] = 1;
    obj[9] = 0;
    obj[0xA] = 0;
    obj[0xB] = 0;
}

void Actor30_init(u8 *obj, s16 *state);

/* Variants 0 and 1: waits for frame 1 of part 0x11 of the scene's cue, then
   turns: variant 0 to heading 0x400, also moving 0x28 down in x; variant 1 to
   0x800. */
void Actor30_v0_run(u8 *obj, u8 *owner, s16 *state) {
    switch (obj[8]) {
    case 0:
        Actor30_init(obj, state);
        break;
    case 1:
        if (owner[9] == 0x11 && *(s32 *)(owner + 0x10) == 1) {
            if (obj[3] == 0) {
                *(s16 *)(obj + 0x56) = 0x400;
                *(s16 *)(obj + 0x14) -= 0x28;
                *(s32 *)(obj + 0x1C) = *(s16 *)(obj + 0x14) << 16;
            } else {
                *(s16 *)(obj + 0x56) = 0x800;
            }
            obj[9]++;
        }
        break;
    case 2:
        break;
    }
}

RODATA_FILE(04);
void Actor30_talk_mesh_run(void *arg0);

/* Variant 2: follows the scene, one mode per wait on the cue's part and
   frame (parts 5, 6, 0x10, 0x11). Holds the start of its animation until
   part 5 frame 10, then lets it run. From part 0x10 frame 1 it takes
   animation 0x19 (held at its start until frame 0x1E) and talks until part
   0x11. */
void Actor30_v2_run(u8 *actor, u8 *script, s16 *state) {
    switch (actor[8]) {
    case 0:
        Actor30_init(actor, state);
        actor[0xFC] = 0xC;
        actor[0xD] = 0;
        actor[0xE] = 0x1E;
        actor[0xF] = 0;
        break;
    case 1:
        actor[0xAD] = 0xFF;
        if (script[9] == 5 && *(s32 *)(script + 0x10) == 1) {
            actor[8]++;
        }
        break;
    case 2:
        actor[0xAD] = 0xFF;
        if (script[9] == 5 && *(s32 *)(script + 0x10) == 0xA) {
            actor[8]++;
        }
        break;
    case 3:
        if (script[9] == 6 && *(s32 *)(script + 0x10) == 1) {
            actor[8]++;
        }
        break;
    case 4:
        if (script[9] == 0x10 && *(s32 *)(script + 0x10) == 1) {
            actor[0xAC] = 0x19;
            *state = 0;
            actor[8]++;
        }
        break;
    case 5:
        actor[0xAD] = 0xFF;
        Actor30_talk_mesh_run(actor);
        if (script[9] == 0x10 && *(s32 *)(script + 0x10) == 0x1E) {
            actor[8]++;
        }
        break;
    case 6:
        Actor30_talk_mesh_run(actor);
        if (script[9] == 0x11 && *(s32 *)(script + 0x10) == 1) {
            actor[8]++;
        }
        break;
    }
}

/* Variant 3: holds the start of its animation until frame 5 of part 6 of the
   scene's cue; at part 7 takes animation 0x14 (held at its start), and at
   part 0x13 frame 5 changes the mesh of model part 1. */
void Actor30_v3_run(u8 *actor, u8 *script, s16 *state) {
    switch (actor[8]) {
    case 0:
        Actor30_init(actor, state);
        break;
    case 1:
        actor[0xAD] = 0xFF;
        if (script[9] == 6 && *(s32 *)(script + 0x10) == 5) {
            actor[8]++;
        }
        break;
    case 2:
        if (script[9] == 7 && *(s32 *)(script + 0x10) == 1) {
            actor[0xAC] = 0x14;
            actor[0xAD] = 0xFF;
            *state = 0;
            actor[8]++;
        }
        break;
    case 3:
        actor[0xAD] = 0xFF;
        if (script[9] == 0x13 && *(s32 *)(script + 0x10) == 5) {
            actor[0xFC] = 0xF;
            actor[8]++;
        }
        break;
    case 4:
        break;
    }
}

typedef struct {
    /* 0x00 */ u8 pad00[8];
    /* 0x08 */ u8 routine;
    /* 0x09 */ u8 pad09[0x9E];
    /* 0xA7 */ s8 animDone;
    /* 0xA8 */ u8 padA8[4];
    /* 0xAC */ u8 anim;
    /* 0xAD */ u8 shownAnim;
} Actor_8010C784;

typedef struct {
    /* 0x00 */ u8 pad00[9];
    /* 0x09 */ u8 step;
    /* 0x0A */ u8 pad0A[6];
    /* 0x10 */ s32 frame;
} Scene_8010C784;

/* Variant 4: changes the animation at set frames of parts 0x1B and 0x1D of
   the scene's cue, then restarts it once when it reaches its end mark. */
void Actor30_v4_run(Actor_8010C784 *actor, Scene_8010C784 *scene, s16 *state) {
    switch (actor->routine) {
    case 0:
        Actor30_init((u8 *)actor, state);
        break;
    case 1:
        if (scene->step == 0x1B && scene->frame == 0x96) {
            actor->anim = 8;
            actor->routine++;
        }
        break;
    case 2:
        if (scene->step == 0x1B && scene->frame == 0xE6) {
            actor->anim = 0x13;
        }
        if (scene->step == 0x1D && scene->frame == 1) {
            actor->anim = 0;
            actor->routine++;
        }
        break;
    case 3:
        if (scene->step == 0x1D && scene->frame == 0xCD) {
            actor->anim = 8;
            actor->routine++;
        }
        break;
    case 4:
        if (actor->animDone == -1) {
            actor->shownAnim = 0xFF;
            actor->routine++;
        }
        break;
    case 5:
        break;
    }
}

/* Talking cycle: pauses 15 to 30 frames, then for 30 to 61 frames switches
   the mesh of model part 1 between 0xB and 1 every 4 frames. */
void Actor30_talk_mesh_run(void *actor) {
    s8 pause;
    s8 left;
    u8 mesh;

    pause = M2C_FIELD(actor, s8 *, 0xD);
    if (pause > 0) {
        left = pause - 1;
        M2C_FIELD(actor, s8 *, 0xD) = left;
        if ((left << 0x18) == 0) {
            M2C_FIELD(actor, s8 *, 0xE) = (s8) ((rand() & 0x1F) + 0x1E);
        }
    } else {
        if (M2C_FIELD(actor, s8 *, 0xE) > 0) {
            if (!(M2C_FIELD(actor, u8 *, 0xF) & 3)) {
                mesh = 0xB;
                if (M2C_FIELD(actor, u8 *, 0xFC) == 0xB) {
                    mesh = 1;
                }
                M2C_FIELD(actor, u8 *, 0xFC) = mesh;
            }
            M2C_FIELD(actor, s8 *, 0xE) = (s8) ((u8) M2C_FIELD(actor, s8 *, 0xE) - 1);
            M2C_FIELD(actor, u8 *, 0xF) = (u8) (M2C_FIELD(actor, u8 *, 0xF) + 1);
            return;
        }
        M2C_FIELD(actor, s8 *, 0xD) = (s8) ((rand() & 0xF) + 0xF);
    }
}

extern void (*D_80131E10[])(UpdateActor *);

/* Actor kind 0x35, once a frame: keeps the last pose, runs the routine picked by the variant (byte 3) and
   queues the shadow while drawn. */
void Actor35_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_80131E10[actor->pad3[0]](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 12, 0x200, 0);
    }
}

void Sight_probe_init(u8 *, s32, s32);
typedef struct { u8 b[8]; } Bytes8_8010B9F0;
Bytes8_8010B9F0 *Actor35_offset_by_heading(Bytes8_8010B9F0 *, s32, s32, s32, s32);
extern u8 Actor35_solid_shape[];
extern u8 Actor35_body_box[];

/* Common set-up of both variants: model, scale, colour, floor height, solid shape and body box, the centre
 * of the hit sphere (behind and above the position), its attack word, sight probe and life from the kind's
 * table byte 8. */
void Actor35_init(u8 *actor) {
    Bytes8_8010B9F0 offset;
    s32 life;

    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x64) = 0x40;
    actor[0] |= 6;
    Obj_model_set((s32)actor, 0);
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
    *(Bytes8_8010B9F0 *)(actor + 0x310) = *(Bytes8_8010B9F0 *)(actor + 0x14);
    *(s16 *)(actor + 0x318) = -0x30;
    *(s16 *)(actor + 0x31A) = -0x48;
    *(s16 *)(actor + 0x31E) = 0x48;
    *(s16 *)(actor + 0x31C) = 0;
    *(s32 *)(actor + 0x30C) = 0x08880000;
    *(s16 *)(actor + 0x30A) = 0;
    Sight_probe_init(actor + 0x328, 0, -0x60);
    Actor35_offset_by_heading(&offset, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x318), *(s16 *)(actor + 0x31A), *(s16 *)(actor + 0x31C));
    *(Bytes8_8010B9F0 *)(actor + 0x310) = offset;
    *(u16 *)(actor + 0x310) += *(u16 *)(actor + 0x14);
    *(u16 *)(actor + 0x312) += *(u16 *)(actor + 0x16);
    *(u16 *)(actor + 0x314) += *(u16 *)(actor + 0x18);
    life = Actor_param_tbl[actor[2]][8];
    actor[9] = 0;
    *(s16 *)(actor + 0x6E) = life;
    *(s16 *)(actor + 0xB0) = life;
    *(s16 *)(actor + 0xB2) = life;
}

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
} Work_8010D124;

typedef struct {
    u8 pad0[8];
    u8 state, step;
    u8 timer;
    u8 padB[0x14 - 0xB];
    s16 pos[4];
    u8 pad1C[0x308 - 0x1C];
    Work_8010D124 work;
} Actor_8010D124;

typedef struct {
    u8 pad0[0x184];
    void *target;
} Player_8010D124;

/* Trap variant, mode 0: waits until the player examines it (an examine from
   behind it is dropped), shows message 4, plays a sound and animation 1, then
   goes to mode 1 with a delay of 0x2D frames and a new attack word for its
   hit sphere (0x048C0002). */
void Actor35_trap_wait(Actor_8010D124 *actor) {
    Player_8010D124 *player = (Player_8010D124 *)&Player_work;
    Work_8010D124 *work = &actor->work;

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
        Sound_call2(0x103, actor->pos);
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

extern u8 Player_aim_point[];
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

typedef struct { s32 m[8]; } Mat8010C56C;
extern void ApplyMatrixSV(void *matrix, EffectVecS *in, EffectVecS *out);

/* Turns a forward, up and side offset by a heading into three s16. A negative forward is
 * mirrored and the heading turned half round, which gives the same point. */
Bytes8_8010B9F0 *Actor35_offset_by_heading(Bytes8_8010B9F0 *out, s32 angle, s32 forward, s32 height, s32 side_off) {
    EffectVecS in;
    EffectVecS rotated;
    Mat8010C56C matrix;
    s16 ahead = forward;
    s16 across = side_off;
    s16 up = height;

    if (ahead < 0) {
        ahead = -ahead;
        across = -across;
        angle += 0x800;
    }
    matrix.m[0] = 0x1000;
    matrix.m[1] = 0;
    matrix.m[2] = 0x1000;
    matrix.m[3] = 0;
    matrix.m[4] = 0x1000;
    matrix.m[5] = 0;
    matrix.m[6] = 0;
    matrix.m[7] = 0;
    RotMatrixY(angle, &matrix);
    ((s16 *) &in)[0] = across;
    ((s16 *) &in)[1] = up;
    ((s16 *) &in)[2] = -ahead;
    ApplyMatrixSV(&matrix, &in, &rotated);
    *out = *(Bytes8_8010B9F0 *) &rotated;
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

s32 Hit_side_calc(void *, void *, s32, s32);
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

/* Turns toward the player and switches to the attack state when in view. */
extern s16 Player_heading;
s32 Vec_facing_check_fixed(void *, s32, s32, void *, s32, s32);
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
    D_80131E80[work[0xa]](work);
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
void func_8010E430(u8 *work) {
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

void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

typedef struct { s16 x, y, z, pad; } Vec16_8010E6A8;
typedef struct { s32 x, y, z, pad; } Vec32_8010E6A8;

typedef struct {
    u16 flags;
    s16 seed;
    u8 pad4[0xC];
    u16 bodyHit;
    u8 pad12[2];
    s16 reachHit;
    u8 pad16[2];
    Vec16_8010E6A8 hitPos;
    s32 bodyWork[4];
    s32 reachWork[4];
    u8 sight[4];
} Work_8010E6A8;

typedef struct {
    u8 pad0;
    u8 slot, pad2, kind;
    u8 pad4[4];
    u8 routine;
    u8 pad9[0xB];
    Vec16_8010E6A8 pos;
    Vec32_8010E6A8 fixed;
    Vec16_8010E6A8 prevPos;
    Vec32_8010E6A8 prevFixed;
    u8 pad44[0x10];
    Vec16_8010E6A8 rot, prevRot;
    u8 pad64[0x10];
    s8 airborne, prevAirborne;
    u8 pad76[0xAC - 0x76];
    u8 action, prevAction;
    u8 padAE[0x15E - 0xAE];
    u16 color;
    u8 pad160[0x20];
    Vec16_8010E6A8 bodyPos;
    u8 pad188[0x348 - 0x188];
    Work_8010E6A8 work;
} Actor_8010E6A8;

#define actor ((Actor_8010E6A8 *)arg)
#define ABS_8010E6A8(v) ((v) < 0 ? -(v) : (v))
#define HIT_8010E6A8 ((void (*)(void *, s32, s32, s32, s32, void *, s32, s32, s32))Hit_sphere_add)

/* One frame: saves the last pose, draws a random number for the delays, runs the mode, notes whether
   the player is in sight, animates, moves against the map and settles on the floor (a floor step over 0x100
   clears the variant). Places a hit sphere on the body while flag 1 is set, and a second one 100 units
   ahead if flag 2 is set as well. */
void Actor43_main(void *arg) {
    extern void (*Actor43_mode_tbl[])();
    Work_8010E6A8 *work = &actor->work;
    s32 ground;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAirborne = actor->airborne;
    actor->color = 0x4210;
    work->seed = ((s32 (*)(void))rand)();
    Actor43_mode_tbl[actor->routine](actor);
    actor->fixed.x = actor->pos.x << 16;
    actor->fixed.y = actor->pos.y << 16;
    actor->fixed.z = actor->pos.z << 16;
    if (((s32 (*)(void *, void *))Sight_probe_check)(work->sight, actor)) {
        work->flags |= 0x20;
    } else {
        work->flags &= ~0x20;
    }
    if (actor->prevAction != actor->action) {
        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, actor->action, 0);
    } else {
        ((void (*)(void *))Obj_anim_step)(actor);
    }
    ((s32 (*)(void *))Obj_map_collide)(actor);
    ground = ((s32 (*)(void *))Obj_ground_height_get)(actor);
    if (actor->airborne == 0) {
        if (ABS_8010E6A8(actor->pos.y - (s16)ground) > 0x100) {
            actor->kind = 0;
        }
        if (actor->pos.y < (s16)ground) {
            actor->pos.y += 0x28;
            if (actor->pos.y > (s16)ground) {
                actor->pos.y = ground;
            }
        } else {
            actor->pos.y = ground;
        }
    }
    ((void (*)(void *, s32, s32, s32))Shadow_queue_obj)(actor, 0x80, 0x200, 0);
    if (work->flags & 1) {
        work->hitPos = actor->bodyPos;
        HIT_8010E6A8(&work->hitPos, 0x6E, 0, 0x8000, actor->slot, work->bodyWork, work->bodyHit | 0x04880000, 0x800000, 0);
        if (work->flags & 2) {
            work->hitPos.x += (((s32 (*)(s32))rsin)(actor->rot.y + 0x800) * 100) >> 12;
            work->hitPos.z += (((s32 (*)(s32))rcos)(actor->rot.y + 0x800) * 100) >> 12;
            HIT_8010E6A8(&work->hitPos, 0x50, 0, 0x8000, actor->slot, work->reachWork, work->reachHit | 0x04880000, 0x800000, 0);
        }
    }
    work->bodyWork[0] = 0;
    work->reachWork[0] = 0;
}
#undef actor
#undef ABS_8010E6A8
#undef HIT_8010E6A8

#include "stage_w5_vec.h"
#include "stage_w5_hit.h"

extern u8 Actor43_body_box[];

/* Sets up model, scale, sight probe, life, hit box and hit attacks, puts the actor on the floor and
   remembers that spot as its home. Starts in mode 1 with the body hit sphere on. */
void Actor43_init(u8 *actor) {
    s16 height;

    actor[0] |= 2;
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x56) = (actor[0xC] << 9) & 0xE00;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x64) = 0;
    *(s16 *)(actor + 0x66) = 0;
    actor[0x74] = 0;
    actor[0x75] = 0;
    Obj_model_set(actor, 0);
    *(s16 *)(actor + 0x158) = 0x200;
    *(s16 *)(actor + 0x15A) = 0x200;
    *(s16 *)(actor + 0x15C) = 0x200;
    Sight_probe_init(actor + 0x388, 3, -0xC8);
    *(s16 *)(actor + 0xB2) = *(s16 *)(actor + 0xB0) = *(s16 *)(actor + 0x6E) = Actor_param_tbl[actor[2]][8] << 4;
    *(u8 **)(actor + 0x78) = Actor43_body_box;
    height = Obj_ground_height_get(actor);
    *(s16 *)(actor + 0x16) = height;
    *(s32 *)(actor + 0x20) = height << 16;
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
    *(s16 *)(actor + 0x15E) = 0x4210;
    Obj_anim_set(actor, 5, 0);
    ((W5Hit *)(actor + 0x348))->timer = 0xB4;
    ((W5Hit *)(actor + 0x348))->x34E = 0;
    ((W5Hit *)(actor + 0x348))->flags |= 1;
    ((W5Hit *)(actor + 0x348))->x358 = Actor_param_tbl[actor[2]][0xB];
    ((W5Hit *)(actor + 0x348))->x35C = Actor_param_tbl[actor[2]][0xC];
    ((W5Hit *)(actor + 0x348))->x35A = 0;
    ((W5Hit *)(actor + 0x348))->x35E = 0;
    *(s32 *)(actor + 0x368) = 0;
    *(s32 *)(actor + 0x36C) = 0;
    *(s32 *)(actor + 0x378) = 0;
    *(s32 *)(actor + 0x37C) = 0;
    ((W5Hit *)(actor + 0x348))->x350 = 0;
    *(W5Vec16 *)(actor + 0x398) = *(W5Vec16 *)(actor + 0x14);
}

s32 Vec_distance(void *, void *);

/* Mode 1, idle. A nonzero variant more than 10 units from home walks back. A body hit goes to the
   hurt or death reaction (mode 5) or to shooting (mode 2). With the player in sight it turns toward the
   player and, when the animation ends, takes the next mode (shooting). */
void Actor43_play(u8 *actor) {
    u8 *work = actor + 0x348;
    s8 hit;

    if (actor[3] != 0 && Vec_distance(actor + 0x14, actor + 0x398) >= 0xB) {
        actor[8] = 6;
        actor[9] = 0;
    } else {
        hit = Actor43_damage_take(actor);
        if (hit != 0) {
            if (hit < 0) {
                actor[8] = 5;
                actor[9] = 0;
            } else {
                actor[8] = 2;
                actor[9] = 0;
                actor[0xAC] = 0;
            }
        } else if (*(u16 *)work & 0x20) {
            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, &Player_pos, *(s16 *)(actor + 0x56), 0x34)) & 0xFFF;
            if (*(s8 *)(actor + 0xA7) < 0) {
                actor[0xAC] = 0;
                actor[8]++;
            }
        }
    }
}

extern void (*Actor43_shoot_act_tbl[])(u8 *);

/* Mode 2, shooting: a body hit that returns -1 goes to mode 5; otherwise runs the shooting step
   and counts down the shooting time and the delay between shots. */
void Actor43_shoot(u8 *actor) {
    if ((s8)Actor43_damage_take(actor) < 0) {
        actor[8] = 5;
        actor[9] = 0;
        return;
    }
    Actor43_shoot_act_tbl[actor[9]](actor);
    if (*(s16 *)(actor + 0x34C)) {
        *(s16 *)(actor + 0x34C) -= 1;
    }
    if (*(s16 *)(actor + 0x350)) {
        *(s16 *)(actor + 0x350) -= 1;
    }
}

/* Shooting step 0: when the animation ends, starts animation 1 and sets the shooting time to a
   random 30 to 61 frames. */
void Actor43_act_shoot_ready(u8 *actor) {
    if (*(s8 *)(actor + 0xA7) < 0) {
        actor[0xAC] = 1;
        *(s16 *)(actor + 0x350) = 0;
        *(s16 *)(actor + 0x34C) = (*(u16 *)(actor + 0x34A) & 0x1F) + 0x1E;
        actor[9]++;
    }
}

/* Shooting step 1: when the animation ends, moves on; asks for animation 0x10 first if the player
   is more than 0x68 angle units off the heading. */
void Actor43_act_shoot_turn_start(void *actor) {
    s16 turn;

    if (M2C_FIELD(actor, s8 *, 0xA7) < 0) {
        turn = Vec_turn_step(actor + 0x14, &Player_pos, M2C_FIELD(actor, s16 *, 0x56), 0x400);
        if (turn >= 0) {
            if (turn < 0x69) {

            } else {
                goto block_5;
            }
        } else if (-turn >= 0x69) {
block_5:
            M2C_FIELD(actor, s8 *, 0xAC) = 0x10;
        }
        M2C_FIELD(actor, u8 *, 9) = (u8) (M2C_FIELD(actor, u8 *, 9) + 1);
    }
}

/* Shooting step 2: turns toward the player, with sound 0x1B6 at pose frames 5 and 0x14, and moves on
   once less than 0x34 angle units off. */
void Actor43_act_shoot_turn(u8 *actor) {
    s16 turn;

    turn = Vec_turn_step(actor + 0x14, &Player_pos, *(s16 *)(actor + 0x56), 0x34);
    *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn) & 0xFFF;
    if (actor[0xA4] == 5 || actor[0xA4] == 0x14) {
        Sound_call2(0x1B6, actor + 0x14);
    }
    if (turn >= 0 ? turn < 0x34 : -turn < 0x34) {
        actor[0xAC] = 3;
        actor[9]++;
    }
}

/* Shooting step 3: when the animation has ended and the delay is over, spawns a shot (kind 9,
   variant 3) ahead of the joint at 0x188 and sets a 15 frame delay. */
void Actor43_act_shoot_spawn(u8 *actor) {
    u8 *shot;

    if (*(s8 *)(actor + 0xA7) < 0 && *(s16 *)(actor + 0x350) == 0) {
        shot = (u8 *)Shot_alloc();
        if (shot != NULL) {
            shot[0] = 1;
            shot[2] = 9;
            shot[3] = 3;
            *(ActorVector *)(shot + 0x14) = *(ActorVector *)(actor + 0x188);
            *(s32 *)(shot + 0x1C) = *(s16 *)(shot + 0x14) << 16;
            *(s32 *)(shot + 0x20) = *(s16 *)(shot + 0x16) << 16;
            *(s32 *)(shot + 0x24) = *(s16 *)(shot + 0x18) << 16;
            Vec_move_by_heading(shot + 0x14, shot + 0x1C, *(u16 *)(actor + 0x56) & 0xFFF, 0x800, 0x140, 0);
            *(u16 *)(shot + 0x64) = *(u16 *)(actor + 0x56);
        }
        *(s16 *)(actor + 0x350) = 0xF;
        actor[0xAC] = 4;
        actor[9]++;
    }
}

/* Shooting step 4: when the animation ends, asks for animation 2 and moves on. */
void Actor43_act_shoot_recover(void *actor) {
    if (M2C_FIELD(actor, s8 *, 0xA7) < 0) {
        M2C_FIELD(actor, s8 *, 0xAC) = 2;
        M2C_FIELD(actor, u8 *, 9) = (u8) (M2C_FIELD(actor, u8 *, 9) + 1);
    }
}

/* Shooting step 5: when the animation ends, goes back to step 1. If the shooting time is used up
   it changes mode instead: variant 0 walks (mode 6), others raise the guard (mode 3). */
void Actor43_act_shoot_end(u8 *actor) {
    if (*(s8 *)(actor + 0xA7) < 0) {
        actor[0xAC] = 1;
        actor[9] = 1;
        if (*(s16 *)(actor + 0x34C) == 0) {
            if (actor[3] == 0) {
                actor[8] = 6;
            } else {
                actor[8] = 3;
            }
            actor[9] = 0;
        }
    }
}

extern void (*Actor43_guard_act_tbl[])(u8 *);
/* Mode 3, guard. Hits on the front hit sphere cost no life, and in that frame the body hit is not
   looked at. Too much added damage there, or a hit with bit 0x20000000, breaks the guard (mode 4).
   A body hit that returns -1 goes to mode 5. Otherwise runs the guard step. */
void Actor43_guard(u8 *actor) {
    s8 hit = Actor43_guard_hit_take(actor);

    if (hit != 0) {
        if (hit < 0) {
            actor[8] = 4;
            actor[9] = 0;
            actor[0xAC] = 9;
            *(u16 *)(actor + 0x34C) = 0;
            *(u16 *)(actor + 0x348) &= 0xFFFD;
            return;
        }
    } else if ((s8)Actor43_damage_take(actor) < 0) {
        actor[8] = 5;
        actor[9] = 0;
        return;
    }
    Actor43_guard_act_tbl[actor[9]](actor);
}

/* Guard step 0: asks for animation 5, turns the front hit sphere on and sets a random delay of
   30 to 61 frames. */
void Actor43_act_guard_start(u8 *actor) {
    actor[0xAC] = 5;
    *(u16 *)(actor + 0x348) |= 2;
    *(s16 *)(actor + 0x34C) = (*(u16 *)(actor + 0x34A) & 0x1F) + 0x1E;
    actor[9]++;
}

/* Guard step 1: once the animation has ended, counts the delay down; then asks for animation 0. */
void Actor43_act_guard_wait(void *actor) {
    u16 timer;

    if (M2C_FIELD(actor, s8 *, 0xA7) < 0) {
        timer = M2C_FIELD(actor, u16 *, 0x34C) - 1;
        M2C_FIELD(actor, u16 *, 0x34C) = timer;
        if ((timer << 0x10) == 0) {
            M2C_FIELD(actor, s8 *, 0xAC) = 0;
            M2C_FIELD(actor, u8 *, 9) = (u8) (M2C_FIELD(actor, u8 *, 9) + 1);
        }
    }
}

/* Guard step 2: when the animation ends, goes back to mode 1 and turns the front hit sphere off. */
void Actor43_act_guard_end(void *actor) {
    if (M2C_FIELD(actor, s8 *, 0xA7) < 0) {
        M2C_FIELD(actor, s8 *, 8) = 1;
        M2C_FIELD(actor, s8 *, 9) = 0;
        M2C_FIELD(actor, u16 *, 0x348) = (u16) (M2C_FIELD(actor, u16 *, 0x348) & 0xFFFD);
    }
}

/* Mode 4, guard broken: pushed back along the hit heading with a speed that changes by frame.
   When the animation ends, variant 0 goes to shooting (mode 2) and others walk (mode 6).
   A body hit that returns -1 goes to mode 5. */
void Actor43_guard_break(u8 *actor) {
    s16 speed;
    s16 frames;

    if ((s8)Actor43_damage_take(actor) < 0) {
        actor[8] = 5;
        actor[9] = 0;
    } else {
        frames = ++*(u16 *)(actor + 0x34C);
        speed = frames < 0x1B ? 3 : 0;
        if (frames < 0x15) {
            speed = 6;
        }
        if (frames < 0xF) {
            speed = 9;
        }
        if (frames < 9) {
            speed = 7;
        }
        if (frames < 4) {
            speed = 0;
        }
        *(u16 *)(actor + 0x14) += rsin(*(s32 *)(actor + 0x354) + 0x800) * speed >> 12;
        *(u16 *)(actor + 0x18) += rcos(*(s32 *)(actor + 0x354) + 0x800) * speed >> 12;
        if (*(s8 *)(actor + 0xA7) < 0) {
            if (actor[3] != 0) {
                actor[8] = 6;
                actor[9] = 0;
            } else {
                actor[8] = 2;
                actor[9] = 0;
            }
        }
    }
}

/* Runs the routine for the action byte. */
void Actor43_hurt(u8 *obj) {
    D_80131EDC[obj[0x9]](obj);
}

/* Hurt step 0 (mode 5): asks for animation 0xD if flag 8 is set (knocked down from the front), else
   0xA (from behind), marks the actor airborne and clears the two frame counters. No routine of this
   actor clears flag 8, so after one knock-down from the front every later one looks the same. */
void Actor43_act_hurt_start(u8 *actor) {
    u16 *work = (u16 *)(actor + 0x348);

    if (work[0] & 8) {
        actor[0xAC] = 0xD;
    } else {
        actor[0xAC] = 0xA;
    }
    actor[0x74] = 1;
    work[2] = 0;
    work[3] = 0;
    actor[9]++;
}

/* Hurt step 1: thrown away from where the hit came from, up for 5 frames and down for 4. When the
   animation ends it lands and picks the next animation by flag 8 (hit from the front). */
void Actor43_act_hurt_fly(u8 *actor) {
    s32 rise = 0;
    s16 push_time;
    s16 rise_time;
    s16 speed;

    push_time = *(s16 *)(actor + 0x34C);
    speed = push_time < 9 ? 0x18 : 0;
    if (push_time < 5) {
        speed = 0x38;
    }
    rise_time = *(s16 *)(actor + 0x34E);
    if (rise_time < 9) {
        rise = 0x15;
    }
    if (rise_time < 5) {
        rise = -0x15;
    }
    *(s16 *)(actor + 0x34C) = push_time + 1;
    ((u16 *)actor)[0x34E / 2]++;
    *(u16 *)(actor + 0x14) += rsin(*(s32 *)(actor + 0x354) + 0x800) * speed >> 12;
    *(u16 *)(actor + 0x18) += rcos(*(s32 *)(actor + 0x354) + 0x800) * speed >> 12;
    *(u16 *)(actor + 0x16) += rise;
    if (*(s8 *)(actor + 0xA7) < 0) {
        if (*(u16 *)(actor + 0x348) & 8) {
            actor[0xAC] = 0xE;
        } else {
            actor[0xAC] = 0xB;
        }
        actor[0x74] = 0;
        actor[9]++;
    }
}

typedef struct { s16 x[4]; } Pos8010F1B8;

/* Hurt step 2: slides back along the hit heading. When the animation ends, with no life left it
   spawns a blast (effect 0x80, variant 0x41) and goes to mode 7; otherwise it starts getting up. */
void Actor43_act_hurt_slide(u8 *actor)
{
    u8 *work;
    u8 *effect;

    work = actor + 0x348;
    *(u16 *)(actor + 0x14) += (rsin(*(s32 *)(actor + 0x354) + 0x800) * 5) >> 12;
    *(u16 *)(actor + 0x18) += (rcos(*(s32 *)(actor + 0x354) + 0x800) * 5) >> 12;
    if (*(s8 *)(actor + 0xA7) < 0) {
        if (*(s16 *)(actor + 0x6E) == 0) {
            effect = (u8 *)Effect_alloc();
            if (effect) {
                effect[0] = 5;
                effect[2] = 0x80;
                effect[3] = 0x41;
                *(Pos8010F1B8 *)(effect + 0x38) = *(Pos8010F1B8 *)(actor + 0x14);
            }
            actor[8] = 7;
            actor[9] = 0;
        } else {
            if (*(u16 *)work & 8) {
                actor[0xAC] = 0xF;
            } else {
                actor[0xAC] = 0xC;
            }
            *(s16 *)(work + 4) = 0;
            actor[9]++;
        }
    }
}

/* Sways the actor, less as the timer runs, then picks the next state. */
s32 rcos(s32);
/* Hurt step 3: moves back toward where the hit came from (the earlier steps move away from it) at a
   speed set by frame: frames 5 to 10 fast, 11 to 13 slower, else still. When the animation ends,
   variant 0 shoots (mode 2) and others walk (mode 6). */
void Actor43_act_hurt_end(u8 *work) {
    s16 speed;
    s16 time = *(s16 *)(work + 0x34C);

    speed = time < 0xE ? 0xA : 0;
    if (time < 0xB) {
        speed = 0x15;
    }
    if (time < 5) {
        speed = 0;
    }
    *(s16 *)(work + 0x34C) = time + 1;
    *(u16 *)(work + 0x14) += (rsin(*(s32 *)(work + 0x354)) * speed) >> 12;
    *(u16 *)(work + 0x18) += (rcos(*(s32 *)(work + 0x354)) * speed) >> 12;
    if (*(s8 *)(work + 0xA7) < 0) {
        if (work[3] != 0) {
            work[8] = 6;
        } else {
            work[8] = 2;
        }
        work[9] = 0;
    }
}

/* Mode 6, walking. A nonzero variant only sounds 0xA3 when either sphere is struck and takes no
   damage here. Variant 0 takes guard damage (break: mode 4) and body damage (-1: mode 5).
   Then runs the walking step. */
void Actor43_walk(u8 *actor) {
    extern void (*Actor43_walk_act_tbl[])(u8 *);
    s8 Actor43_damage_take(u8 *actor);
    s8 hit;

    if (actor[3] != 0) {
        if (*(s32 *)(actor + 0x368) & 0x38000000) {
            Sound_call2(0xA3, actor + 0x14);
        }
        if (*(s32 *)(actor + 0x378) & 0x38000000) {
            Sound_call2(0xA3, actor + 0x14);
        }
    } else {
        hit = Actor43_guard_hit_take(actor);
        if (hit != 0) {
            if (hit < 0) {
                actor[8] = 4;
                actor[9] = 0;
                actor[0xAC] = 9;
                *(s16 *)(actor + 0x34C) = 0;
                *(u16 *)(actor + 0x348) &= 0xFFFD;
                return;
            }
        } else if (Actor43_damage_take(actor) < 0) {
            actor[8] = 5;
            actor[9] = 0;
            return;
        }
    }
    Actor43_walk_act_tbl[actor[9]](actor);
}

/* Walk step 0: a nonzero variant turns toward its home; turns the front hit sphere on and asks for
   animation 6. */
void Actor43_act_walk_start(u8 *actor) {
    if (actor[3] != 0) {
        *(u16 *)(actor + 0x56) =
            (*(u16 *)(actor + 0x56) +
             Vec_turn_step(actor + 0x14, (M2C_UNK *)(actor + 0x398), *(s16 *)(actor + 0x56), 0x100)) & 0xFFF;
    }
    *(u16 *)(actor + 0x348) |= 2;
    actor[0xAC] = 6;
    actor[9]++;
}

typedef struct { s16 x, y, z, pad; } Vec16_8010F51C;

typedef struct {
    u16 flags;
    u16 delay;
    s16 timer;
    u8 pad6[0x4A];
    Vec16_8010F51C target;
} Work_8010F51C;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[5];
    u8 stage;
    u8 padA[0xA];
    Vec16_8010F51C pos;
    u8 pad1C[0x3A];
    s16 angle;
    u8 pad58[0xA7 - 0x58];
    s8 done;
    u8 padA8[4];
    u8 action;
    u8 padAD[0x348 - 0xAD];
    Work_8010F51C work;
} Actor_8010F51C;

#define actor ((Actor_8010F51C *)arg)
#define ABS_8010F51C(v) ((v) < 0 ? -(v) : (v))

/* Walk step 1: a nonzero variant turns toward its home. When the animation ends, sets the walk
   time (frames to home along the longer axis, or a random 30 to 61 for variant 0) and asks for
   animation 8. */
void Actor43_act_walk_ready(void *arg) {
    Work_8010F51C *work = &actor->work;

    if (actor->kind != 0) {
        actor->angle = (actor->angle + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, &actor->work.target, actor->angle, 0x100)) & 0xFFF;
    }
    if (actor->done < 0) {
        if (actor->kind != 0) {
            s16 framesZ = 0;
            s16 framesX = 0;
            s16 step;

            step = ABS_8010F51C((((s32 (*)(s32))rsin)(actor->angle + 0x800) * 6) >> 12);
            if (step != 0) {
                framesX = ABS_8010F51C(actor->pos.x - work->target.x) / step;
            }
            step = ABS_8010F51C((((s32 (*)(s32))rcos)(actor->angle + 0x800) * 6) >> 12);
            if (step != 0) {
                framesZ = ABS_8010F51C(actor->pos.z - work->target.z) / step;
            }
            if (framesX < framesZ) {
                work->timer = framesZ;
            } else {
                work->timer = framesX;
            }
        } else {
            actor->work.timer = (actor->work.delay & 0x1F) + 0x1E;
        }
        actor->action = 8;
        actor->stage++;
    }
}
#undef actor
#undef ABS_8010F51C

#include "stage_delay_8010f780.h"

/* Walk step 2: walks forward at 6 units a frame (a nonzero variant only while time is left), with
   sound 0x1B6 at pose frames 5 and 0x14. Moves on when the time is up and the animation ends. */
void Actor43_act_walk_move(u8 *actor) {
    Delay_8010F780 *work = (Delay_8010F780 *)(actor + 0x348);

    if (actor[3] == 0) {
        *(u16 *)(actor + 0x14) += (rsin(*(s16 *)(actor + 0x56) + 0x800) * 6) >> 12;
        *(u16 *)(actor + 0x18) += (rcos(*(s16 *)(actor + 0x56) + 0x800) * 6) >> 12;
    } else if (work->delay != 0) {
        *(u16 *)(actor + 0x14) += (rsin(*(s16 *)(actor + 0x56) + 0x800) * 6) >> 12;
        *(u16 *)(actor + 0x18) += (rcos(*(s16 *)(actor + 0x56) + 0x800) * 6) >> 12;
    }
    if (work->delay != 0) {
        work->delay--;
    }
    if (actor[0xA4] == 5 || actor[0xA4] == 0x14) {
        Sound_call2(0x1B6, actor + 0x14);
    }
    if (*(s8 *)(actor + 0xA7) < 0 && work->delay == 0) {
        actor[0xAC] = 7;
        actor[9]++;
    }
}

/* Walk step 3: when the animation ends, goes to shooting (mode 2) and turns the front hit sphere off. */
void Actor43_act_walk_end(void *actor) {
    if (M2C_FIELD(actor, s8 *, 0xA7) < 0) {
        M2C_FIELD(actor, s8 *, 8) = 2;
        M2C_FIELD(actor, s8 *, 9) = 0;
        M2C_FIELD(actor, u16 *, 0x348) = (u16) (M2C_FIELD(actor, u16 *, 0x348) & 0xFFFD);
    }
}

/* Mode 7, death: leaves the drops of its kind at the first joint and frees the actor. */
void Actor43_die(u8 *actor) {
    Obj_drops_spawn(actor, actor + 0x180);
    Actor_free(actor);
}

/* Takes the damage struck on the body off the life and keeps the heading away from where it came
   from. Returns 1 for a hit it stands, -1 when the damage added up passes the kind's limit or life
   reaches 0, else 0. With -1 it sets flag 8 for a hit from the front or 0x10 for one from behind. */
s32 Actor43_damage_take(u8 *actor) {
    s8 hit = 0;
    s32 limit = Actor_param_tbl[actor[2]][9];
    u8 *work = actor + 0x348;
    s32 damage = *(s32 *)(actor + 0x368) & 0xFFFFFF;

    if (damage) {
        if (*(s32 *)(actor + 0x368) & 0x38000000) {
            *(u16 *)(actor + 0x35A) += damage;
            *(u16 *)(actor + 0xB2) = *(u16 *)(actor + 0x6E);
            *(u16 *)(actor + 0x6E) -= damage;
            if (*(s16 *)(actor + 0x6E) < 0) {
                *(u16 *)(actor + 0x6E) = 0;
            }
            *(s32 *)(actor + 0x354) = Hit_side_calc(actor + 0x14, actor + 0x370, *(s16 *)(actor + 0x56), 0);
            *(u16 *)(actor + 0x15E) = 0x7FFF;
            if (*(u16 *)(actor + 0x35A) > limit || *(s16 *)(actor + 0x6E) == 0) {
                hit = -1;
                *(u16 *)(actor + 0x35A) = 0;
                Sound_call2(0xA2, actor + 0x14);
                if (*(s32 *)(actor + 0x354) & 0xFFFF0000) {
                    *(u16 *)(actor + 0x348) |= 0x10;
                } else {
                    *(u16 *)(actor + 0x348) |= 8;
                }
            } else {
                hit = 1;
                Sound_call2(0xA0, actor + 0x14);
            }
            if (*(s32 *)(work + 0xC) & 0xFFFF0000) {
                *(s32 *)(work + 0xC) += 0x800;
            }
            *(s32 *)(work + 0xC) = *(u16 *)(work + 0xC);
        }
    }
    return hit;
}

s32 rcos(s32);
s32 rsin(s32);

/* Takes hits on the front hit sphere; life is not reduced. Returns -1 when the added damage passes
   the kind's guard limit or the hit has bit 0x20000000; else pushes the actor back and returns 1.
   Returns 0 with no hit. */
s8 Actor43_guard_hit_take(u8 *actor) {
    u8 limit = Actor_param_tbl[actor[2]][0xA];
    s8 hit = 0;
    s32 damage = *(s32 *)(actor + 0x378) & 0xFFFFFF;

    if (damage != 0 && (*(s32 *)(actor + 0x378) & 0x38000000)) {
        *(u16 *)(actor + 0x35E) += damage;
        *(s32 *)(actor + 0x354) = Hit_side_calc(actor + 0x14, actor + 0x380, *(s16 *)(actor + 0x56), 0);
        if (*(s32 *)(actor + 0x354) & 0xFFFF0000) {
            *(s32 *)(actor + 0x354) += 0x800;
        }
        *(s32 *)(actor + 0x354) = *(u16 *)(actor + 0x354);
        if (*(s16 *)(actor + 0x35E) > limit || (*(s32 *)(actor + 0x378) & 0x20000000)) {
            hit = -1;
            *(s16 *)(actor + 0x35E) = 0;
        } else {
            hit = 1;
            *(u16 *)(actor + 0x14) += (rsin(*(s32 *)(actor + 0x354) + 0x800) * 25) >> 12;
            *(u16 *)(actor + 0x18) += (rcos(*(s32 *)(actor + 0x354) + 0x800) * 25) >> 12;
        }
        Sound_call2(0xA3, actor + 0x14);
    }
    return hit;
}

extern u8 Actor49_model_tbl[];
extern u8 D_80131EFD[];
extern u8 D_80131EFE[];

/* A figure with no interaction. The script byte picks the model kind, variant
   and shadow size from a table. It stands and animates; with script byte 4
   it first walks forward for 0x40 frames. */
void Actor49_main(u8 *obj) {
    switch (obj[8]) {
    case 0:
        *obj |= 2;
        obj[3] = D_80131EFD[(s8)obj[0xC] * 3];
        obj[2] = Actor49_model_tbl[(s8)obj[0xC] * 3];
        Obj_model_set((s32)obj, (s32)(obj + 3));
        obj[2] = 0x49;
        *(s16 *)(obj + 0x54) = 0;
        *(s32 *)(obj + 0x64) = 0;
        *(s32 *)(obj + 0x44) = 0;
        *(s32 *)(obj + 0x48) = 0;
        *(s32 *)(obj + 0x64) = 0;
        *(s32 *)(obj + 0x70) = 0;
        *(s32 *)(obj + 0x74) = 0;
        *(s32 *)(obj + 0x158) = 0x2000200;
        *(s32 *)(obj + 0x15C) = 0x42100200;
        *(s32 *)(obj + 0x1C) = *(s32 *)(obj + 0x34) = *(s16 *)(obj + 0x14) << 16;
        *(s32 *)(obj + 0x24) = *(s32 *)(obj + 0x3C) = *(s16 *)(obj + 0x18) << 16;
        *(s32 *)(obj + 0x20) = *(s32 *)(obj + 0x38) = *(s16 *)(obj + 0x16) << 16;
        Obj_anim_set(obj, 0, 0);
        if ((s8)obj[0xC] == 4) {
            obj[0xD] = 0x40;
            obj[8] = 2;
        } else {
            obj[8]++;
        }
        break;
    case 1:
        *(s32 *)(obj + 0x1C) = *(s32 *)(obj + 0x34) = *(s16 *)(obj + 0x14) << 16;
        *(s32 *)(obj + 0x24) = *(s32 *)(obj + 0x3C) = *(s16 *)(obj + 0x18) << 16;
        *(s32 *)(obj + 0x20) = *(s32 *)(obj + 0x38) = *(s16 *)(obj + 0x16) << 16;
        Obj_anim_step((UpdateActor *)obj);
        Shadow_queue_obj((UpdateActor *)obj, D_80131EFE[(s8)obj[0xC] * 3], 0x200, 0);
        break;
    case 2:
        obj[0xD]--;
        Obj_move_by_heading(obj, 0x20, 0, 0);
        if (*(s8 *)(obj + 0xD) == 0) {
            obj[8] = 1;
        }
        Obj_anim_step((UpdateActor *)obj);
        Shadow_queue_obj((UpdateActor *)obj, D_80131EFE[(s8)obj[0xC] * 3], 0x200, 0);
        break;
    }
}

extern void (*Actor57_mode_tbl[])(UpdateActor *);
/* Saves the pose, draws a new random number for this frame, runs the mode and
   clears the hit word. */
void Actor57_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->x15E = 0x4210;
    *(s16 *) ((u8 *) actor + 0x3B2) = rand();
    Actor57_mode_tbl[actor->routine](actor);
    *(s32 *) ((u8 *) actor + 0x350) = 0;
}

extern u8 Actor57_body_box[];
/* Mode 0: loads the model of the low variant bits; with no high variant bits
   the actor wanders, else it stands until it sees the player. Sets life (32
   times parameter byte 8), contact attack, sight probe, body box and the
   heading it turns back to, then goes to mode 1. */
void Actor57_init(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *timer = actor + 0x1D8;
    u8 weight;
    s16 range;

    *(s16 *) (actor + 0x54) = 0;
    *(s16 *) (actor + 0x58) = 0;
    actor[0] |= 2;
    actor[0xF] = actor[3] & 0xF;
    Obj_model_set((s32) actor, (s32) (actor + 0xF));
    *(s32 *) (actor + 0x158) = 0x02000200;
    *(s32 *) (actor + 0x15C) = 0x200;
    *(s32 *) (actor + 0x350) = 0;
    *(s32 *) (actor + 0x354) = 0;
    if (!(actor[3] & 0xF0)) {
        actor[0x3B4] = 0x28;
    } else {
        actor[0x3B4] = 8;
    }
    *(s16 *) (state + 0x66) = 0;
    *(s16 *) timer = 0;
    actor[0x73] = Actor_param_tbl[actor[2]][0xA];
    Sight_probe_init(state + 0x18, 7, -0x60);
    weight = Actor_param_tbl[actor[2]][8];
    actor[0xAC] = 0;
    actor[8] = 1;
    *(s16 *) (actor + 0x15E) = 0x4210;
    *(u8 **) (actor + 0x78) = Actor57_body_box;
    actor[9] = 0;
    actor[0x74] = 0;
    *(s16 *) (actor + 0x44) = 0x140;
    actor[0xAD] = 0;
    range = weight << 5;
    *(s16 *) (actor + 0x6E) = range;
    *(s16 *) (actor + 0xB0) = range;
    *(s16 *) (actor + 0xB2) = range;
    Obj_anim_set(actor, actor[0xAC], 0);
    *(s32 *) (state + 0x60) = Obj_map_collide(actor);
    *(u16 *) (state + 0x64) = (*(u16 *) (actor + 0x56) + 0x800) & 0xFFF;
}

extern void Sound_call2(s32, u8 *);

typedef struct { s16 x, y, z, pad; } Vec16_801101F4;
typedef struct { s32 x, y, z, pad; } Vec32_801101F4;

typedef struct {
    Vec16_801101F4 spot;
    s32 damage;
    u8 padC[0xC];
    u8 reach[0x48];
    s32 hit;
    s16 turn;
    u16 stun;
    u8 pad68[4];
    u8 state;
} Work_801101F4;

typedef struct {
    s16 count;
    u8 pad2[3];
    u8 step;
} Anim_801101F4;

typedef struct {
    u8 flags;
    u8 layer;
    u8 kind;
    u8 pad3[6];
    u8 routine;
    u8 stage;
    u8 padB;
    u8 side;
    u8 padD[7];
    Vec16_801101F4 pos;
    Vec32_801101F4 fixed;
    u8 pad2C[0x54 - 0x2C];
    Vec16_801101F4 rot;
    Vec16_801101F4 prevRot;
    u8 pad64[0x6E - 0x64];
    s16 life;
    u8 pad70[3];
    s8 color;
    u8 pad74[0xA6 - 0x74];
    u8 frameFlags;
    u8 padA7[5];
    u8 action;
    u8 prevAction;
    u8 padAE[4];
    s16 prevLife;
    u8 padB4[0x15E - 0xB4];
    s16 tint;
    u8 pad160[0x180 - 0x160];
    Vec16_801101F4 center;
    u8 pad188[0x1D8 - 0x188];
    Anim_801101F4 anim;
    u8 pad1DE[0x348 - 0x1DE];
    Work_801101F4 work;
} Actor_801101F4;

#define actor ((Actor_801101F4 *)arg)
/* Play mode: looks for the player, takes damage (death; a heavy hit once the
   damage built up reaches 16 times parameter byte 9; else a turn to the
   player unless attacking or in the heavy hit), runs the action, moves over
   the ground and, unless attacking, turns back at walls. The wall test can
   replace the heavy hit's action in the frame it starts; flag 4 then stays
   set and the actor cannot be staggered again. While flag 8 is set adds its
   hit sphere, which attacks and collects hits. */
void Actor57_play(void *arg) {
    extern void (*Actor57_act_tbl[])();
    Work_801101F4 *work = &actor->work;
    Anim_801101F4 *anim = &actor->anim;
    s32 damage;

    if (((s32 (*)(void *, void *))Sight_probe_check)(work->reach, actor) == 0) {
        work->state &= 0xEF;
    } else {
        work->state |= 0x10;
    }
    if (work->stun != 0) {
        work->stun--;
    }
    damage = work->damage & 0xFFFFFF;
    if (damage != 0) {
        actor->prevLife = actor->life;
        actor->life -= damage;
        if (actor->life <= 0) {
            work->state &= 0xF7;
            actor->routine = 5;
            actor->prevAction = actor->action = 9;
            ((void (*)(void *, s32, s32))Obj_anim_set)(actor, actor->action, 0);
            anim->count = 0;
            anim->step = 0;
        } else {
            work->stun += damage;
            if (!(work->state & 4) && work->stun >= ((u8 **)Actor_param_tbl)[actor->kind][9] * 16) {
                work->state |= 4;
                work->stun = 0;
                actor->routine = 4;
                actor->stage = 0;
                actor->prevAction = actor->action = 9;
                ((void (*)(void *, s32, s32))Obj_anim_set)(actor, actor->action, 0);
                ((void (*)(s32, void *))Sound_call2)(0xA2, &actor->pos);
                actor->tint = 0x7FFF;
            } else {
                ((void (*)(s32, void *))Sound_call2)(0xA0, &actor->pos);
                if (actor->routine != 2 && actor->routine != 4) {
                    actor->routine = 3;
                    if (actor->action == 0) {
                        actor->prevAction = actor->action = 1;
                        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, actor->action, 0);
                    }
                }
                actor->tint = 0x7FFF;
            }
        }
    }
    if ((work->state & 8) && actor->routine != 2 && ((work->hit & 0xF00) || actor->routine == 1)) {
        actor->routine = 1;
    }
    Actor57_act_tbl[actor->routine](actor);
    ((void (*)(void *))Obj_anim_step)(actor);
    if (actor->frameFlags & 0x40) {
        ((void (*)(s32, void *))Sound_call2)(0x1BD, &actor->pos);
    }
    work->hit = ((s32 (*)(void *))Obj_map_collide)(actor);
    actor->pos.y = ((s32 (*)(void *))Obj_ground_height_get)(actor);
    actor->fixed.y = actor->pos.y << 16;
    if ((work->state & 8) && actor->routine != 1 && (work->hit & 0xF00)) {
        work->turn = (actor->rot.y + 0x800) & 0xFFF;
        if (actor->rot.y - actor->prevRot.y > 0) {
            actor->side = 0;
        } else {
            actor->side = 1;
        }
    }
    if (actor->flags & 2) {
        ((void (*)(void *, s32, s32, s32))Shadow_queue_obj)(actor, 0xA0, 0x200, 0);
    }
    if (work->state & 8) {
        work->spot.x = actor->center.x;
        work->spot.y = actor->center.y - 0x2E;
        work->spot.z = actor->center.z;
        ((void (*)(void *, s32, s32, s32, s32, s32 *, s32, s32, s32))Hit_sphere_add)(
            &work->spot, 0xE0, 0, 0x8000, actor->layer, &work->damage, actor->color | 0x4080000, 0, 0);
    }
}
#undef actor

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor57_free alone has 144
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
void Actor57_free(void) {
    ((void (*)())Actor_free)();
}

/* Wander (if flag 0x20 is set): every 0x78 frames picks by chance to walk
   turning one way, the other, straight ahead, or to stand. On sight of the
   player goes to the attack (action 2). */
void Actor57_act_wander(u8 *actor) {
    u8 *state = actor + 0x348;
    s16 *timer = (s16 *) (actor + 0x1D8);
    u32 roll;
    u8 flags;

    if (actor[0x3B4] & 0x20) {
        if (*timer == 0) {
            roll = *(u16 *) (actor + 0x3B2) & 0xF;
            if (roll < 4) {
                actor[0xA] = 1;
            } else if (roll < 7) {
                actor[0xA] = 2;
            } else if (roll < 0xA) {
                actor[0xA] = 3;
            } else {
                actor[0xA] = 0;
                actor[0xAC] = 0;
                Obj_anim_set(actor, 0, 0);
            }
            *timer = 0x78;
        } else {
            (*timer)--;
        }
        if (actor[0xA] != 0) {
            if (actor[0xAC] != 1) {
                actor[0xAC] = 1;
                Obj_anim_set(actor, 1, 0);
                actor[0xAD] = actor[0xAC];
            }
            if (actor[0xA] == 1) {
                *(u16 *) (actor + 0x56) = (*(u16 *) (actor + 0x56) + 0x20) & 0xFFF;
            } else if (actor[0xA] == 2) {
                *(u16 *) (actor + 0x56) = (*(u16 *) (actor + 0x56) - 0x20) & 0xFFF;
            }
            Obj_move_by_heading(actor, *(s16 *) (actor + 0x44), 0, 0);
        }
    }
    flags = state[0x6C];
    if (flags & 0x10) {
        state[0x6C] = flags | 0x20;
        actor[9] = 2;
        actor[0xB] = 0;
        *timer = 0;
    }
}

/* Turns 0x20 a frame to the heading stored for the turn back from a wall,
   then returns to action 0. */
void Actor57_act_turn_back(u8 *actor) {
    s32 unused;

    if (*(s16 *) (actor + 0x56) == *(s16 *) (actor + 0x3AC)) {
        actor[9] = 0;
        *(s16 *) (actor + 0x1D8) = 0;
    } else {
        *(s16 *) (actor + 0x56) = (*(s8 *) (actor + 0xC) ? *(s16 *) (actor + 0x56) - 0x20 : *(s16 *) (actor + 0x56) + 0x20) & 0xFFF;
    }
}

void Actor57_shot_spawn(u8 *, s32);

typedef struct { s16 x, y, z, pad; } Vec16_80110778;

typedef struct {
    s16 rest;
    s16 shots;
    s8 delay;
    u8 pad5;
    u8 count;
} Work_80110778;

typedef struct {
    u8 pad0[3];
    u8 level;
    u8 pad4[5];
    u8 routine;
    u8 stage;
    u8 attack;
    u8 padC[2];
    s8 phase;
    u8 padF[5];
    Vec16_80110778 pos;
    u8 pad1C[0x44 - 0x1C];
    s16 speed;
    u8 pad46[0x56 - 0x46];
    s16 angle;
    u8 pad58[0xA6 - 0x58];
    s8 cue;
    s8 frame;
    u8 padA8[4];
    u8 action;
    u8 shown;
    u8 padAE[0x1D8 - 0xAE];
    Work_80110778 work;
    u8 pad1E0[0x3B4 - 0x1E0];
    u8 status;
} Actor_80110778;

/* Attack. Faces and walks at the player during the rest; when it is over the
   variant's pick routine chooses one of three attacks: 1 fires between two
   marks of its animation; 2 fires for 24 frames, one shot every 4; 3 throws
   volleys of four lobbed shots, four volleys and one more for each variant
   number. Each ends with 0x2D frames of rest. Returns to action 0 when the
   player is no longer seen and no attack is running. */
void Actor57_act_attack(void *arg) {
    extern void (*Actor57_attack_pick_tbl[])(void *);
    Actor_80110778 *actor = arg;
    Work_80110778 *work = &actor->work;

    if ((actor->status & 0x10) || actor->attack != 0) {
        if (actor->attack < 2) {
            actor->angle = (actor->angle + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, &Player_pos, actor->angle & 0xFFF, 0x20)) & 0xFFF;
        }
        if (actor->attack == 0) {
            ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, 0, 0);
        }
        if (work->rest == 0) {
            Actor57_attack_pick_tbl[actor->level & 0xF](actor);
            if (actor->attack == 1) {
                if (actor->cue & 1) {
                    actor->phase = 1;
                }
                if (actor->phase == 1) {
                    if (actor->cue != 4) {
                        if (work->delay == 0) {
                            ((void (*)(void *, s32))Actor57_shot_spawn)(actor, 0);
                            work->delay = 4 - (actor->level & 0xF);
                        } else {
                            work->delay--;
                        }
                    } else {
                        actor->phase = 2;
                    }
                } else if (actor->frame == -1) {
                    actor->shown = actor->action = 1;
                    ((void (*)(void *, s32, s32))Obj_anim_set)(actor, actor->action, 0);
                    work->rest = 0x2D;
                    actor->attack = 0;
                }
            }
            if (actor->attack == 2) {
                if (actor->phase == 0) {
                    if (actor->frame == -1) {
                        actor->shown = actor->action = 4;
                        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, actor->action, 0);
                        actor->phase = 1;
                        work->shots = 0x18;
                    }
                } else if (actor->phase == 1) {
                    if (work->shots != 0) {
                        if (work->delay == 0) {
                            ((void (*)(void *, s32))Actor57_shot_spawn)(actor, 1);
                            work->delay = 3;
                        } else {
                            work->delay--;
                        }
                        work->shots--;
                    } else {
                        actor->shown = actor->action = 5;
                        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, actor->action, 0);
                        actor->phase = 2;
                    }
                } else if (actor->frame == -1) {
                    actor->shown = actor->action = 1;
                    ((void (*)(void *, s32, s32))Obj_anim_set)(actor, actor->action, 0);
                    work->rest = 0x2D;
                    actor->attack = 0;
                }
            }
            if (actor->attack == 3) {
                if (actor->cue & 8) {
                    ((void (*)(s32, void *))Sound_call2)(0x1BF, &actor->pos);
                } else if (actor->cue & 0x10) {
                    ((void (*)(s32, void *))Sound_call2)(0x1C0, &actor->pos);
                } else if (actor->cue & 0x20) {
                    ((void (*)(s32, void *))Sound_call2)(0x1C1, &actor->pos);
                }
                if (actor->phase == 0) {
                    if (actor->frame == -1) {
                        actor->shown = actor->action = 7;
                        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, actor->action, 0);
                        actor->phase = 1;
                        work->shots = ((actor->level & 0xF) + 4) * 4 + 1;
                        work->count = 0;
                    }
                } else if (actor->phase == 1) {
                    if (work->shots != 0) {
                        if (work->shots != 1) {
                            if (work->delay == 0) {
                                ((void (*)(s32, void *))Sound_call2)(0x1C2, &actor->pos);
                                ((void (*)(void *, s32))Actor57_shot_spawn)(actor, 2);
                                work->shots--;
                                work->count++;
                                ((void (*)(void *, s32))Actor57_shot_spawn)(actor, 2);
                                work->shots--;
                                work->count++;
                                ((void (*)(void *, s32))Actor57_shot_spawn)(actor, 2);
                                work->shots--;
                                work->count++;
                                ((void (*)(void *, s32))Actor57_shot_spawn)(actor, 2);
                                work->delay = 0x1E;
                                work->count++;
                                work->shots--;
                                if (work->count >= 0x10) {
                                    work->count = 0;
                                }
                            } else {
                                work->delay--;
                            }
                        } else {
                            if (work->delay == 0) {
                                work->shots--;
                            } else {
                                work->delay--;
                            }
                        }
                    } else {
                        actor->shown = actor->action = 8;
                        ((void (*)(void *, s32, s32))Obj_anim_set)(actor, actor->action, 0);
                        actor->phase = 2;
                    }
                } else if (actor->frame == -1) {
                    actor->shown = actor->action = 1;
                    ((void (*)(void *, s32, s32))Obj_anim_set)(actor, actor->action, 0);
                    work->rest = 0x2D;
                    actor->attack = 0;
                }
            }
        } else {
            work->rest--;
        }
    } else {
        actor->routine = 0;
        actor->stage = 0;
        work->rest = 0;
    }
}

/* Attack pick of variant 0, when none is running: attack 1, 2 or 3 with odds
   1, 4 and 3 in 8. */
void Actor57_v0_attack_pick(u8 *actor) {
    u32 roll;

    if (actor[0xB] == 0) {
        actor[0x1DC] = 0;
        actor[0xE] = 0;
        roll = *(u16 *) (actor + 0x3B2) & 7;
        if (roll == 0) {
            actor[0xAC] = 2;
            actor[0xB] = 1;
            actor[0xAD] = 2;
            Obj_anim_set(actor, actor[0xAC], 0);
        } else if (roll < 5) {
            actor[0xAC] = 3;
            actor[0xB] = 2;
            actor[0xAD] = 3;
            Obj_anim_set(actor, actor[0xAC], 0);
        } else {
            actor[0xAC] = 6;
            actor[0xB] = 3;
            actor[0xAD] = 6;
            Obj_anim_set(actor, actor[0xAC], 0);
        }
    }
}

/* Attack pick of variant 1: attack 1 for 5 rolls in 16, else attack 2. The
   second test ((roll & 7) < 0xA) is always true, so attack 3 is never picked;
   probably a fault of the original. */
void Actor57_v1_attack_pick(u8 *actor) {
    u32 roll;

    if (actor[0xB] == 0) {
        actor[0x1DC] = 0;
        actor[0xE] = 0;
        roll = *(u16 *) (actor + 0x3B2);
        if ((roll & 0xF) < 5) {
            actor[0xAC] = 2;
            actor[0xB] = 1;
            actor[0xAD] = 2;
            Obj_anim_set(actor, actor[0xAC], 0);
        } else if ((roll & 7) < 0xA) {
            actor[0xAC] = 3;
            actor[0xB] = 2;
            actor[0xAD] = 3;
            Obj_anim_set(actor, actor[0xAC], 0);
        } else {
            actor[0xAC] = 6;
            actor[0xB] = 3;
            actor[0xAD] = 6;
            Obj_anim_set(actor, actor[0xAC], 0);
        }
    }
}

/* Attack pick of variant 2: attack 1, 2 or 3 with odds 4, 2 and 2 in 8. */
void Actor57_v2_attack_pick(u8 *actor) {
    u32 roll;

    if (actor[0xB] == 0) {
        actor[0x1DC] = 0;
        actor[0xE] = 0;
        roll = *(u16 *) (actor + 0x3B2) & 7;
        if (roll < 4) {
            actor[0xAC] = 2;
            actor[0xB] = 1;
            actor[0xAD] = 2;
            Obj_anim_set(actor, actor[0xAC], 0);
        } else if (roll < 6) {
            actor[0xAC] = 3;
            actor[0xB] = 2;
            actor[0xAD] = 3;
            Obj_anim_set(actor, actor[0xAC], 0);
        } else {
            actor[0xAC] = 6;
            actor[0xB] = 3;
            actor[0xAD] = 6;
            Obj_anim_set(actor, actor[0xAC], 0);
        }
    }
}

/* Turns toward the player. Once it sees the player goes to the attack; if it
   already faces the player without seeing them, back to action 0. */
void Actor57_act_turn_to_player(void *actor) {
    s16 turn;

    turn = Vec_turn_step(actor + 0x14, &Player_pos, M2C_FIELD(actor, u16 *, 0x56) & 0xFFF, 0x20);
    M2C_FIELD(actor, u16 *, 0x56) = (u16) ((M2C_FIELD(actor, u16 *, 0x56) + turn) & 0xFFF);
    if (M2C_FIELD(actor, u8 *, 0x3B4) & 0x10) {
        M2C_FIELD(actor, s8 *, 9) = 2;
        M2C_FIELD(actor, s8 *, 0xB) = 0;
        M2C_FIELD(actor, s16 *, 0x1D8) = 0;
        M2C_FIELD(actor, u8 *, 0x3B4) = (u8) (M2C_FIELD(actor, u8 *, 0x3B4) | 0x20);
        return;
    }
    if ((turn << 0x10) == 0) {
        M2C_FIELD(actor, s8 *, 9) = 0;
        M2C_FIELD(actor, s8 *, 0xA) = 0;
        M2C_FIELD(actor, s16 *, 0x1D8) = 0;
    }
}

/* Heavy hit: waits for the animation to end, clears flag 4 so that the actor
   can be staggered again, and goes to the attack. */
void Actor57_act_hurt(void *actor) {
    if ((M2C_FIELD(actor, s8 *, 0xA7) == -1) || (M2C_FIELD(actor, u8 *, 0xA) == 1)) {
        M2C_FIELD(actor, u8 *, 0xA) = 1U;
        M2C_FIELD(actor, u8 *, 0x3B4) = (u8) (M2C_FIELD(actor, u8 *, 0x3B4) & 0xFB);
        if (M2C_FIELD(actor, u8 *, 0xAD) != 1) {
            M2C_FIELD(actor, u8 *, 0xAC) = 1U;
            M2C_FIELD(actor, u8 *, 0xAD) = 1U;
            Obj_anim_set(actor, (s32) M2C_FIELD(actor, u8 *, 0xAC), 0);
        }
        M2C_FIELD(actor, s8 *, 9) = 2;
        M2C_FIELD(actor, s8 *, 0xB) = 0;
        M2C_FIELD(actor, s16 *, 0x1D8) = 0;
        M2C_FIELD(actor, u8 *, 0x3B4) = (u8) (M2C_FIELD(actor, u8 *, 0x3B4) | 0x20);
    }
}

extern u8 Actor57_die_blast_tbl[][2];
extern void Obj_drops_spawn(u8 *, u8 *);
/* Death: every 5 frames a blast at a body part taken from a table; after
   eight, a last one at part position 0, the pickups are thrown out and the
   actor goes to mode 2. */
void Actor57_act_die(u8 *actor) {
    s16 *timer = (s16 *) (actor + 0x1D8);
    u8 *effect;
    u8 part;
    u8 *spot;

    if (*timer == 0) {
        if (actor[0x1DD] == 8) {
            effect = Effect_alloc();
            if (effect != NULL) {
                effect[0] = 5;
                effect[2] = 0x80;
                effect[3] = 0x40;
                effect[0xD] = 3;
                *(u16 *) (effect + 0x38) = *(u16 *) (actor + 0x180);
                *(u16 *) (effect + 0x3A) = *(u16 *) (actor + 0x182);
                *(u16 *) (effect + 0x3C) = *(u16 *) (actor + 0x184);
            }
            Obj_drops_spawn(actor, actor + 0x180);
            actor[8] = 2;
        } else {
            part = Actor57_die_blast_tbl[actor[0x1DD]][0];
            effect = Effect_alloc();
            if (effect != NULL) {
                effect[0] = 5;
                effect[2] = 0x80;
                effect[3] = 0x40;
                effect[0xD] = Actor57_die_blast_tbl[actor[0x1DD]][1];
                spot = (u8 *) ((s32) actor + (part << 3));
                *(u16 *) (effect + 0x38) = *(u16 *) (spot + 0x180);
                *(u16 *) (effect + 0x3A) = *(u16 *) (spot + 0x182);
                *(u16 *) (effect + 0x3C) = *(u16 *) (spot + 0x184);
            }
        }
        *timer = 4;
        ((u8 *) timer)[5]++;
    } else {
        (*timer)--;
    }
}

extern void Sound_call2(s32, u8 *);
extern s32 SquareRoot0(s32);
extern void Obj_throw_at_gravity(s8 *, u8 *, s32, s32, s32);
extern void Obj_aim_velocity(s8 *, u8 *, s32);
extern u16 Actor57_lob_heading_tbl[];
/* Fires one shot. Modes 0 and 1 shoot straight from part position 0 toward a
   point at the player's distance (mode 0 with a random spread set by the
   variant); mode 2 lobs from part position 1 in the next direction of a
   table. The target point is handed over in the player's aim point, which
   other code fills again before each use. */
void Actor57_shot_spawn(u8 *actor, s32 mode) {
    s8 *shot;
    u8 *state;
    u8 *work;
    u8 *player;
    s32 radius;
    s32 dirZ;
    s32 dirX;
    s16 spread = 0;
    s32 angle;
    s32 jitter;
    u8 kind;

    radius = SquareRoot0(*(s32 *) (actor + 0x80));
    kind = mode;
    state = actor + 0x348;
    player = (u8 *) &Player_work;
    shot = Shot_alloc();
    work = actor + 0x1D8;
    if (shot != NULL) {
        shot[0] = 3;
        shot[2] = 1;
        shot[4] = 0;
        if (!(mode & 2)) {
            Sound_call2(0x1BE, actor + 0x14);
            shot[0xF] = 0x10;
        } else {
            shot[0xF] = 9;
        }
        if (kind == 0) {
            switch (actor[3] & 0xF) {
            case 0:
                spread = (*(u16 *) (state + 0x6A) & 0x3F) - 0x20;
                break;
            case 1:
                spread = (*(u16 *) (state + 0x6A) & 0x7F) - 0x40;
                break;
            case 2:
                spread = (*(u16 *) (state + 0x6A) & 0x3FF) - 0x200;
                break;
            }
            angle = spread + 0x800;
            dirZ = rcos(*(s16 *) (actor + 0x56) + angle);
            dirX = rsin(*(s16 *) (actor + 0x56) + angle);
        } else if (kind == 1) {
            dirZ = rcos(*(s16 *) (actor + 0x56) + 0x800);
            dirX = rsin(*(s16 *) (actor + 0x56) + 0x800);
        } else {
            dirZ = rcos(*(s16 *) (actor + 0x56) + Actor57_lob_heading_tbl[work[6]]);
            dirX = rsin(*(s16 *) (actor + 0x56) + Actor57_lob_heading_tbl[work[6]]);
        }
        if (shot[0xF] == 0x10) {
            *(u16 *) (shot + 0x14) = *(u16 *) (actor + 0x180);
            *(u16 *) (shot + 0x16) = *(u16 *) (actor + 0x182);
            *(u16 *) (shot + 0x18) = *(u16 *) (actor + 0x184);
            *(s32 *) (shot + 0x1C) = *(s16 *) (shot + 0x14) << 16;
            *(s32 *) (shot + 0x20) = *(s16 *) (shot + 0x16) << 16;
            *(s32 *) (shot + 0x24) = *(s16 *) (shot + 0x18) << 16;
            Vec_move_by_heading(shot + 0x14, shot + 0x1C, *(u16 *) (actor + 0x56) & 0xFFF, 0x550, 0, 0);
            *(s16 *) (player + 0xC4) = *(u16 *) (shot + 0x14) + ((dirX * radius) >> 12);
            if (kind == 0) {
                jitter = (*(u16 *) (state + 0x6A) & 0x3F) + 0xFFE0;
                *(u16 *) (player + 0xC6) = *(u16 *) (player + 0x3AA) + jitter;
            } else {
                *(u16 *) (player + 0xC6) = *(u16 *) (player + 0x3EA) + 0x30;
            }
            *(s16 *) (player + 0xC8) = *(u16 *) (shot + 0x18) + ((dirZ * radius) >> 12);
            Obj_aim_velocity(shot, player + 0xC4, 0x30);
        } else {
            *(u16 *) (shot + 0x14) = *(u16 *) (actor + 0x188);
            *(u16 *) (shot + 0x16) = *(u16 *) (actor + 0x18A);
            *(u16 *) (shot + 0x18) = *(u16 *) (actor + 0x18C);
            *(s32 *) (shot + 0x1C) = *(s16 *) (shot + 0x14) << 16;
            *(s32 *) (shot + 0x20) = *(s16 *) (shot + 0x16) << 16;
            *(s32 *) (shot + 0x24) = *(s16 *) (shot + 0x18) << 16;
            Vec_move_by_heading(shot + 0x14, shot + 0x1C, *(u16 *) (actor + 0x56) & 0xFFF, 0x550, 0, 0);
            *(s16 *) (player + 0xC4) = *(u16 *) (shot + 0x14) + ((dirX * ((*(u16 *) (state + 0x6A) & 0x3FF) + 0x80)) >> 12);
            *(u16 *) (player + 0xC6) = *(u16 *) (shot + 0x16);
            *(s16 *) (player + 0xC8) = *(u16 *) (shot + 0x18) + ((dirZ * ((*(u16 *) (state + 0x6A) & 0x3FF) + 0x80)) >> 12);
            Obj_throw_at_gravity(shot, player, 0x14, 0, 0xFF);
        }
    }
}

extern void (*Actor58_mode_tbl[])(u8 *, u8 *, u8 *);
typedef struct { s16 v[4]; } PackedVec_8011146C;
typedef struct { s32 v[4]; } WideVec_8011146C;

/* Actor of a scripted scene: saves the pose, runs the mode with the scene
   record, advances the two face textures, then animates and, while its
   shadow flag is set, queues the shadow. */
void Actor58_main(u8 *obj) {
    u8 *state;

    *(PackedVec_8011146C *)(obj + 0x2C) = *(PackedVec_8011146C *)(obj + 0x14);
    *(WideVec_8011146C *)(obj + 0x34) = *(WideVec_8011146C *)(obj + 0x1C);
    *(PackedVec_8011146C *)(obj + 0x5C) = *(PackedVec_8011146C *)(obj + 0x54);
    obj[0xAD] = obj[0xAC];
    state = obj + 0x348;
    Actor58_mode_tbl[obj[8]](obj, Scene_work, state);
    Actor58_face_step(obj, state);
    if (obj[0xAC] != obj[0xAD]) {
        Obj_anim_set(obj, obj[0xAC], *(s16 *)(obj + 0x34A));
    } else {
        Obj_anim_step((UpdateActor *)obj);
    }
    if (state[0x12] != 0 && (*obj & 2)) {
        Shadow_queue_obj((UpdateActor *)obj, 0x26, 0x200, 0);
    }
}

/* Mode 0: loads the model, turns the shadow flag on, starts both face frame
   lists at entry 1 and goes to mode 1. */
void Actor58_init(u8 *actor, s32 unused, u8 *state) {
    s32 one;

    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x42100200;
    *(s32 *)(actor + 0x78) = 0;
    actor[0xAC] = 0;
    actor[0xAD] = 0xFF;
    *(s16 *)(state + 2) = 0;
    *(s16 *)(state + 0) = 0;
    one = 1;
    state[0x12] = one;
    Actor58_face_a_set(actor, state, 1);
    Actor58_face_b_set(actor, state, 1);
    actor[0xC] = 0;
    actor[8] = one;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
}

typedef struct {
    u8 pad0[8];
    u8 scene, shot;
    u8 padA[6];
    s32 frame;
} Cutscene_80111658;
typedef struct { s16 count, timer; u8 pad4[0xE]; u8 closed; } Face_80111658;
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
} Actor_80111658;
/* Play mode: at set frames of the parts of the scene's cue changes the
   animation and the two face frame lists. In part 0xB spawns five blasts in
   turn and hides the actor at the fourth. */
void Actor58_play(void *arg0, void *arg1, void *arg2) {
#define actor ((Actor_80111658 *)arg0)
#define cutscene ((Cutscene_80111658 *)arg1)
#define face ((Face_80111658 *)arg2)
    void Actor58_face_a_set();
    void Actor58_face_b_set();
    void Actor58_blast_spawn();

    switch (actor->state) {
    case 0:
        if (cutscene->shot == 2 && cutscene->frame == 0x14) {
            actor->action = 1;
            face->timer = 0;
            actor->state++;
        }
        break;
    case 1:
        if (cutscene->shot == 2) {
            switch (cutscene->frame) {
            case 0x10E:
                actor->action = 2;
                face->timer = 0;
                break;
            case 0x22:
            case 0x7A:
            case 0xF0:
            case 0x140:
                Actor58_face_b_set(actor, face, 6);
                break;
            case 0x6E:
            case 0xC8:
            case 0x127:
            case 0x181:
                Actor58_face_b_set(actor, face, 1);
                break;
            }
        } else if (cutscene->shot == 7 && cutscene->frame == 1) {
            Actor58_face_b_set(actor, face, 7);
            actor->state++;
        }
        break;
    case 2:
        if (cutscene->shot == 7) {
            switch (cutscene->frame) {
            case 0x67:
            case 0xD5:
            case 0x125:
                Actor58_face_b_set(actor, face, 7);
                break;
            case 0x4A:
            case 0xC3:
            case 0x111:
            case 0x193:
                Actor58_face_b_set(actor, face, 5);
                break;
            }
        } else if (cutscene->shot == 9 && cutscene->frame == 1) {
            actor->action = 3;
            face->timer = 0;
            Actor58_face_b_set(actor, face, 2);
            actor->state++;
        }
        break;
    case 3:
        actor->prevAction = 0xFF;
        if (cutscene->shot == 9) {
            switch (cutscene->frame) {
            case 0xA:
            case 0x41:
            case 0x78:
                Actor58_face_b_set(actor, face, 8);
                break;
            case 0xD2:
            case 0xFA:
                Actor58_face_b_set(actor, face, 9);
                break;
            case 0x13E:
            case 0x186:
                Actor58_face_b_set(actor, face, 0xA);
                break;
            case 0x30:
            case 0x5A:
            case 0xBE:
            case 0xE1:
            case 0x131:
            case 0x172:
            case 0x1AE:
                Actor58_face_b_set(actor, face, 2);
                break;
            }
        } else if (cutscene->shot == 0xA && cutscene->frame == 1) {
            Actor58_face_b_set(actor, face, 2);
            actor->state++;
        }
        break;
    case 4:
        actor->prevAction = 0xFF;
        switch (cutscene->frame) {
        case 0x2D:
        case 0x96:
            Actor58_face_b_set(actor, face, 2);
            break;
        case 0x11:
        case 0x3C:
            Actor58_face_b_set(actor, face, 0xB);
            break;
        case 0xAA:
            Actor58_face_b_set(actor, face, 0xB);
            actor->state++;
            break;
        }
        break;
    case 5:
        switch (cutscene->frame) {
        case 0xF8:
            Actor58_face_b_set(actor, face, 2);
            break;
        case 0x118:
            Actor58_face_b_set(actor, face, 0xB);
            break;
        case 0x121:
            Actor58_face_a_set(actor, face, 2);
            Actor58_face_b_set(actor, face, 4);
            actor->state++;
            break;
        }
        break;
    case 6:
        if (cutscene->shot == 0xB) {
            switch (cutscene->frame) {
            case 0x19:
                Actor58_blast_spawn(actor);
                actor->part++;
                break;
            case 0x1E:
                Actor58_blast_spawn(actor);
                actor->part++;
                break;
            case 0x23:
                Actor58_blast_spawn(actor);
                actor->part++;
                break;
            case 0x28:
                actor->flags &= ~2;
                face->closed = 0;
                Actor58_blast_spawn(actor);
                actor->part++;
                break;
            case 0x2D:
                Actor58_blast_spawn(actor);
                actor->part++;
                actor->state++;
                break;
            }
        }
        break;
    }
#undef actor
#undef cutscene
#undef face
}

extern s32 D_801320F0[];

/* Starts script N on the first face track: rewinds it and points it at the list. */
void Actor58_face_a_set(s32 unused, s8 *face, s32 index) {
    face[0xE] = 0;
    face[0xC] = 0;
    face[0xD] = -1;
    *(s32 *)(face + 4) = D_801320F0[index];
}

extern s32 D_80132100[];

/* Starts script N on the second face track: rewinds it and points it at the list. */
void Actor58_face_b_set(s32 unused, s8 *face, s32 index) {
    face[0x11] = 0;
    face[0xF] = 0;
    face[0x10] = -1;
    *(s32 *)(face + 8) = D_80132100[index];
}

s32 Uv_cell_offset(s32, s32, s32, s32);
void Model_part_uv_copy(void *, s32, s32);

/* Steps the two face frame lists (0x7E stays on the last frame; 0x7F loops)
   and copies the new cell of the texture sheet to the model when the frame
   changes. */
void Actor58_face_step(u8 *actor, FaceAnim *face) {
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
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x50004,
                      Uv_cell_offset(face->track[0].frame, 0x3E, 0x3A, 4));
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
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x70006,
                      Uv_cell_offset(face->track[1].frame, 0x3E, 0x3A, 4));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

typedef struct {
    u16 x;
    u16 y;
    u16 z;
    u16 pad;
} SpawnOffset80132130;
extern SpawnOffset80132130 Actor58_blast_offset_tbl[];

/* Spawns a blast (effect 0x80) at the actor, moved by the offset that byte
   0xC picks from a table. */
void Actor58_blast_spawn(u8 *actor) {
    u8 *effect = Effect_alloc();

    if (effect != 0) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 0x41;
        effect[0xD] = 3;
        *(s16 *)(effect + 0x38) = *(u16 *)(actor + 0x14) + Actor58_blast_offset_tbl[(s8)actor[0xC]].x;
        *(s16 *)(effect + 0x3A) = *(u16 *)(actor + 0x16) + Actor58_blast_offset_tbl[(s8)actor[0xC]].y;
        *(s16 *)(effect + 0x3C) = *(u16 *)(actor + 0x18) + Actor58_blast_offset_tbl[(s8)actor[0xC]].z;
    }
}

/* Actor kind 0x5A. First frame: model 0, scale 0x200, takes its 16.16 position from the s16 one, animation 0.
 * Every frame rebuilds the pose and model without stepping the animation. The s16 at 0x58 is copied to
 * 0x1F80012C first; what reads it there for this actor was not traced. */
void Actor5A_main(u8 *actor) {
    switch (actor[8]) {
    case 0:
        actor[0] |= 2;
        Obj_model_set((s32)actor, 0);
        *(s32 *)(actor + 0x158) = 0x02000200;
        *(s32 *)(actor + 0x15C) = 0x42100200;
        *(u16 *)(actor + 0x54) = 0;
        *(s32 *)(actor + 0x64) = 0;
        *(s32 *)(actor + 0x44) = 0;
        *(s32 *)(actor + 0x48) = 0;
        *(s32 *)(actor + 0x64) = 0;
        *(s32 *)(actor + 0x70) = 0;
        *(s32 *)(actor + 0x74) = 0;
        *(s32 *)(actor + 0x34) = *(s16 *)(actor + 0x14) << 16;
        *(s32 *)(actor + 0x1C) = *(s32 *)(actor + 0x34);
        *(s32 *)(actor + 0x3C) = *(s16 *)(actor + 0x18) << 16;
        *(s32 *)(actor + 0x24) = *(s32 *)(actor + 0x3C);
        *(s32 *)(actor + 0x38) = *(s16 *)(actor + 0x16) << 16;
        *(s32 *)(actor + 0x20) = *(s32 *)(actor + 0x38);
        Obj_anim_set(actor, 0, 0);
        actor[8]++;
        /* fallthrough */
    case 1:
        Obj_pose_unpack(actor);
        *(u16 *)0x1F80012C = *(u16 *)(actor + 0x58);
        Obj_model_build_yaw(actor);
        break;
    }
}

extern s32 Actor5B_face_a_tbl[];

/* Starts face script `index` on the first of two face tracks: script pointer, entry and wait count. */
s32 Actor5B_face_a_set(s32 trackAddr, s32 index) {
    u8 *track = (u8 *)trackAddr;

    track[8] = 0;
    *(s32 *)(track) = Actor5B_face_a_tbl[index];
    track[9] = 0;
}

extern s32 Actor5B_face_b_tbl[];

/* Starts face script `index` on the second of two face tracks: script pointer, entry and wait count. */
s32 Actor5B_face_b_set(s32 trackAddr, s32 index) {
    u8 *track = (u8 *)trackAddr;

    track[0xA] = 0;
    *(s32 *)(track + 4) = Actor5B_face_b_tbl[index];
    track[0xB] = 0;
}

/* One frame of the two face tracks. A script is pairs of picture cell and frames to show it; 0x7E holds the
 * last picture and 0x7F starts over. A new cell is shown by copying one model part's texture coordinates
 * (part 5 to 4 for the first track, 7 to 6 for the second) with the cell's offset added. */
void Actor5B_face_step(u8 *actor, u8 *track) {
    s8 wait0;
    s8 wait1;

    wait0 = M2C_FIELD(track, s8 *, 0x9);
    if (wait0 == 0) {
        if (M2C_FIELD(track, s8 * *, 0x0)[M2C_FIELD(track, s8 *, 0x8)] != 0x7E) {
            if (M2C_FIELD(track, s8 * *, 0x0)[M2C_FIELD(track, s8 *, 0x8)] == 0x7F) {
                M2C_FIELD(track, s8 *, 0x8) = 0;
            }
            Model_part_uv_copy(M2C_FIELD(actor, void * *, 0x88), 0x50004, Uv_cell_offset(M2C_FIELD(track, s8 * *, 0x0)[M2C_FIELD(track, s8 *, 0x8)], 0x3E, 0x3A, 4));
            M2C_FIELD(track, s8 *, 0x9) = M2C_FIELD(track, u8 * *, 0x0)[M2C_FIELD(track, s8 *, 0x8) + 1];
            M2C_FIELD(track, s8 *, 0x8) += 2;
        }
    } else {
        M2C_FIELD(track, s8 *, 0x9) = wait0 - 1;
    }
    wait1 = M2C_FIELD(track, s8 *, 0xB);
    if (wait1 == 0) {
        if (M2C_FIELD(track, s8 * *, 0x4)[M2C_FIELD(track, s8 *, 0xA)] != 0x7E) {
            if (M2C_FIELD(track, s8 * *, 0x4)[M2C_FIELD(track, s8 *, 0xA)] == 0x7F) {
                M2C_FIELD(track, s8 *, 0xA) = 0;
            }
            Model_part_uv_copy(M2C_FIELD(actor, void * *, 0x88), 0x70006, Uv_cell_offset(M2C_FIELD(track, s8 * *, 0x4)[M2C_FIELD(track, s8 *, 0xA)], 0x3E, 0x3A, 4));
            M2C_FIELD(track, s8 *, 0xB) = M2C_FIELD(track, u8 * *, 0x4)[M2C_FIELD(track, s8 *, 0xA) + 1];
            M2C_FIELD(track, s8 *, 0xA) += 2;
        }
    } else {
        M2C_FIELD(track, s8 *, 0xB) = wait1 - 1;
    }
}

s32 rsin(s32);

/* Holds the actor bobbing 4 units about height -299 with a period of 64 counts of the counter at 0x1F800002. */
void Actor5B_bob_move(void *actor) {
    s32 y;

    y = 0xFED50000 - (rsin((*(u16 *)0x1F800002 & 0x7C) << 6) << 6);
    M2C_FIELD(actor, s32 *, 0x20) = y;
    M2C_FIELD(actor, s16 *, 0x16) = (s16) (y >> 0x10);
}

/* Mode 0: model 0, scale 0x200, no map test box, goes to mode 1 and runs it at once. */
void Actor5B_init(u8 *actor, s32 track) {
    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x42100200;
    *(s32 *)(actor + 0x78) = 0;
    actor[8]++;
    Actor5B_play(actor, track);
}

extern s32 Scene_cue_time;

/* Routine of scene part 3: bobs, plays animation 0 from the part's first frame and changes face scripts
 * at set cue times. */
void Actor5B_part3(u8 *actor, u8 *track) {
    Actor5B_bob_move(actor);
    if (Scene_cue_time == 1) {
        Obj_anim_set(actor, 0, 0);
    } else {
        Obj_anim_step((UpdateActor *)actor);
    }
    switch (Scene_cue_time) {
    case 1:
        Actor5B_face_b_set((s32)track, 0);
        Actor5B_face_a_set((s32)track, 0);
        break;
    case 0x3C:
        Actor5B_face_b_set((s32)track, 4);
        break;
    case 0xAA:
        Actor5B_face_b_set((s32)track, 0);
        break;
    }
}

/* Routine of scene part 4: bobs, steps the animation and switches the second face track between
 * scripts 4 and 0 at set cue times. */
void Actor5B_part4(u8 *actor, u8 *track) {
    Actor5B_bob_move(actor);
    Obj_anim_step((UpdateActor *)actor);
    switch (Scene_cue_time) {
    case 1:
        Actor5B_face_b_set((s32)track, 4);
        Actor5B_face_a_set((s32)track, 0);
        break;
    case 0x32:
        Actor5B_face_b_set((s32)track, 0);
        break;
    case 0x3C:
        Actor5B_face_b_set((s32)track, 4);
        break;
    case 0x8C:
        Actor5B_face_b_set((s32)track, 0);
        break;
    case 0x96:
        Actor5B_face_b_set((s32)track, 4);
        break;
    case 0xD2:
        Actor5B_face_b_set((s32)track, 0);
        break;
    case 0xDC:
        Actor5B_face_b_set((s32)track, 4);
        break;
    case 0x122:
        Actor5B_face_b_set((s32)track, 0);
        break;
    case 0x140:
        Actor5B_face_b_set((s32)track, 4);
        break;
    }
}

M2C_UNK Actor5B_face_a_set(M2C_UNK, M2C_UNK);
M2C_UNK Actor5B_face_b_set(M2C_UNK, M2C_UNK);
extern s32 Scene_cue_time;

/* Routine of scene part 5: sets face scripts on the first frame, then moves by the vertical speed (0x46)
 * only and steps the animation. */
void Actor5B_part5(UpdateActor *actor, M2C_UNK track) {
    if (Scene_cue_time == 1) {
        Actor5B_face_b_set(track, 5);
        Actor5B_face_a_set(track, 1);
    }
    Obj_move_by_heading(actor, 0, (s32) actor->rise, 0);
    Obj_anim_step(actor);
}

M2C_UNK Actor5B_face_a_set(M2C_UNK, M2C_UNK);
M2C_UNK Actor5B_face_b_set(M2C_UNK, M2C_UNK);

/* Routine of scene part 7: sets face scripts on the first frame, then moves by the forward and vertical
 * speeds and steps the animation. */
void Actor5B_part7(UpdateActor *actor, M2C_UNK track) {
    if (Scene_cue_time == 1) {
        Actor5B_face_b_set(track, 1);
        Actor5B_face_a_set(track, 1);
    }
    Obj_move_by_heading(actor, (s32) actor->forward, (s32) actor->rise, 0);
    Obj_anim_step(actor);
}

/* Routine of scene part 8: moves by the forward and vertical speeds and steps the animation. */
void Actor5B_part8(UpdateActor *actor) {
    Obj_move_by_heading(actor, (s32) actor->forward, (s32) actor->rise, 0);
    Obj_anim_step(actor);
}

extern u8 Scene_part[];
extern void (*Actor5B_part_tbl[])(UpdateActor *, s32);

/* Mode 1: runs the routine for the current part of the scene (Scene_part), if the table has one, after
 * keeping last frame's position and angles. In other parts the actor is not moved or animated here. */
void Actor5B_play(UpdateActor *actor, s32 track) {
    if (Actor5B_part_tbl[Scene_part[0]] != 0) {
        actor->prevPos = actor->pos;
        actor->prevFixed = actor->fixed;
        actor->prevRot = actor->rot;
        Actor5B_part_tbl[Scene_part[0]](actor, track);
    }
}

extern void (*Actor5B_mode_tbl[])(u8 *, u8 *);

/* Actor kind 0x5B, a scene actor: runs the mode routine, then a frame of its two face tracks (at 0x348). */
void Actor5B_main(u8 *actor) {
    u8 *track = actor + 0x348;

    Actor5B_mode_tbl[actor[8]](actor, track);
    Actor5B_face_step(actor, track);
}

extern void (*Actor5D_mode_tbl[])(UpdateActor *, u8 *, u8 *);

/* Actor kind 0x5D, a scene actor: keeps last frame's pose, runs the mode routine and the face script, then
 * sets or steps the animation. Byte 0xB of the work at 0x348 picks its shadow: 1 under the actor,
 * 2 under the point 0x70 lower in Z, 0 none. */
void Actor5D_main(UpdateActor *actor) {
    u8 *work;
    ActorVector effectPos;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    work = (u8 *)actor + 0x348;
    Actor5D_mode_tbl[actor->routine](actor, Scene_work, work);
    Actor5D_face_step(actor, work);
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, *(s16 *)(work + 2));
    } else {
        Obj_anim_step(actor);
    }
    if (actor->flags & 2) {
        if (work[0xB] == 1) {
            Shadow_queue_obj(actor, 0x24, 0x200, 0);
        } else if (work[0xB] == 2) {
            effectPos = actor->pos;
            effectPos.z -= 0x70;
            Shadow_queue_pos(&effectPos, 0x24, 0x200, 0);
        }
    }
}

M2C_UNK Actor5D_face_set(void *, M2C_UNK, M2C_UNK);

/* Mode 0: model 0, scale 0x200, animation 1, shadow kind 1, face script 1; goes to mode 1, action 0. */
void Actor5D_init(u8 *actor, s32 unused, u8 *work) {
    s32 one;

    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x42100200;
    *(s32 *)(actor + 0x78) = 0;
    one = 1;
    actor[0xAC] = one;
    actor[0xAD] = 0xFF;
    *(s16 *)(work + 2) = 0;
    *(s16 *)(work + 0) = 0;
    work[0xB] = one;
    Actor5D_face_set(actor, (s32)work, 1);
    actor[8] = one;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
}

/* Runs the routine for the action byte. */
void Actor5D_play(u8 *obj) {
    Actor5D_act_tbl[obj[0x9]](obj);
}

/* Changes the face script at set cue times of scene part 0x15; at part 0x17 goes to action 1. Setting the
 * previous animation (0xAD) to 0xFF makes the entry restart the animation each frame, which holds its pose. */
void Actor5D_act0(u8 *actor, u8 *scene, s32 work) {
    actor[0xAD] = 0xFF;
    if (scene[9] == 0x15) {
        switch (*(s32 *)(scene + 0x10)) {
        case 0xA:
            Actor5D_face_set(actor, work, 9);
            break;
        case 0x3C:
            Actor5D_face_set(actor, work, 8);
            break;
        case 0x6E:
            Actor5D_face_set(actor, work, 1);
            break;
        case 0xA0:
            Actor5D_face_set(actor, work, 8);
            break;
        case 0xE6:
            Actor5D_face_set(actor, work, 9);
            break;
        }
    } else if (scene[9] == 0x17 && *(s32 *)(scene + 0x10) == 1) {
        Actor5D_face_set(actor, work, 2);
        actor[9] = 1;
        actor[0xA] = 0;
    }
}

/* Holds the pose and changes the face script at set cue times of scene part 0x17; at part 0x18 goes to
 * action 2. */
void Actor5D_act1(u8 *actor, u8 *scene, s32 work) {
    actor[0xAD] = 0xFF;
    if (scene[9] == 0x17) {
        switch (*(s32 *)(scene + 0x10)) {
        case 0x14:
            Actor5D_face_set(actor, work, 0xB);
            break;
        case 0x32:
            Actor5D_face_set(actor, work, 0xA);
            break;
        case 0x3C:
            Actor5D_face_set(actor, work, 0x2);
            break;
        case 0x46:
            Actor5D_face_set(actor, work, 0xA);
            break;
        case 0x73:
            Actor5D_face_set(actor, work, 0x2);
            break;
        case 0x8C:
            Actor5D_face_set(actor, work, 0xA);
            break;
        case 0xD2:
            Actor5D_face_set(actor, work, 0x2);
            break;
        case 0xDC:
            Actor5D_face_set(actor, work, 0xA);
            break;
        case 0x102:
            Actor5D_face_set(actor, work, 0x2);
            break;
        case 0x113:
            Actor5D_face_set(actor, work, 0xB);
            break;
        }
    } else if (scene[9] == 0x18 && *(s32 *)(scene + 0x10) == 1) {
        Actor5D_face_set(actor, work, 1);
        actor[9] = 2;
        actor[0xA] = 0;
    }
}

/* Step 0 holds the pose and alternates face scripts 8 and 1 at set cue times, then at time 0x262 takes
 * animation 2. Step 1 lets it play and at scene part 0x1A takes animation 3 and action 3. */
void Actor5D_act2(u8 *actor, u8 *scene, s32 work) {
    switch (actor[0xA]) {
    case 0:
        actor[0xAD] = 0xFF;
        switch (*(s32 *)(scene + 0x10)) {
        case 0x32:
        case 0x7D:
        case 0xA0:
        case 0xE6:
        case 0x122:
        case 0x172:
        case 0x19F:
            Actor5D_face_set(actor, work, 8);
            break;
        case 0x6E:
        case 0x82:
        case 0xCA:
        case 0x110:
        case 0x154:
        case 0x186:
        case 0x1D1:
            Actor5D_face_set(actor, work, 1);
            break;
        case 0x262:
            actor[0xAC] = 2;
            Actor5D_face_set(actor, work, 0xC);
            actor[0xA]++;
            break;
        }
        break;
    case 1:
        if (scene[9] == 0x1A && *(s32 *)(scene + 0x10) == 1) {
            actor[0xAC] = 3;
            Actor5D_face_set(actor, work, 3);
            actor[9] = 3;
            actor[0xA] = 0;
        }
        break;
    }
}

M2C_UNK Actor5D_face_set(void *, M2C_UNK, M2C_UNK);

/* When the animation has ended, changes the face script; then changes it again in scene part 0x1A, and at
 * part 0x1F goes to action 4. */
void Actor5D_act3(void *actor, void *scene, M2C_UNK work) {
    u8 step;

    step = M2C_FIELD(actor, u8 *, 0xA);
    switch (step) {                              /* irregular */
    case 0:
        if (M2C_FIELD(actor, s8 *, 0xA7) == -1) {
            Actor5D_face_set(actor, work, 4);
            M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
            return;
        }
        return;
    case 1:
        if (M2C_FIELD(scene, u8 *, 9) == 0x1A) {
            if (M2C_FIELD(scene, s32 *, 0x10) == 0x1E) {
                Actor5D_face_set(actor, work, 0xD);
                return;
            }
            goto block_9;
        }
block_9:
        if ((M2C_FIELD(scene, u8 *, 9) == 0x1F) && (M2C_FIELD(scene, s32 *, 0x10) == 1)) {
            Actor5D_face_set(actor, work, 2);
            M2C_FIELD(actor, s8 *, 9) = 4;
            M2C_FIELD(actor, u8 *, 0xA) = 0U;
        }
        break;
    }
}

/* Waits for scene part 0x20, then takes animation 6, moves the shadow back (kind 2) and goes to action 5. */
void Actor5D_act4(u8 *actor, u8 *scene, u8 *work) {
    if (scene[9] == 0x20 && *(s32 *)(scene + 0x10) == 1) {
        actor[0xAC] = 6;
        *(s16 *)(work + 2) = 0;
        Actor5D_face_set(actor, (s32)work, 2);
        work[0xB] = 2;
        actor[9] = 5;
        actor[0xA] = 0;
    }
}

/* Holds the pose and changes the face script at cue times 0xA and 0x1E. Then turns the shadow off in scene
 * part 0x20, and at part 0x21 changes the scale from 0x200 to 0x199, takes animation 6 and goes to action 6. */
void Actor5D_act5(u8 *actor, u8 *scene, u8 *work) {
    s32 six;

    switch (actor[0xA]) {
    case 0:
        actor[0xAD] = 0xFF;
        switch (*(s32 *)(scene + 0x10)) {
        case 0xA:
            Actor5D_face_set(actor, (s32)work, 0x10);
            break;
        case 0x1E:
            Actor5D_face_set(actor, (s32)work, 2);
            break;
        case 0x3C:
            actor[0xA]++;
            break;
        }
        break;
    case 1:
        if (scene[9] == 0x20 && *(s32 *)(scene + 0x10) == 0x47) {
            work[0xB] = 0;
        } else if (scene[9] == 0x21 && *(s32 *)(scene + 0x10) == 1) {
            *(s32 *)(actor + 0x158) = 0x01990199;
            *(s32 *)(actor + 0x15C) = 0x42100199;
            six = 6;
            actor[0xAC] = six;
            actor[0xAD] = 0xFF;
            *(s16 *)(work + 2) = 0;
            Actor5D_face_set(actor, (s32)work, 5);
            actor[9] = six;
            actor[0xA] = 0;
        }
        break;
    }
}

/* Four steps: at cue time 0x3F takes animation 7; at its frame 0xD holds that frame; changes the face
 * script at set times; at scene part 0x22 goes to action 7, which does nothing. */
void Actor5D_act6(u8 *actor, u8 *scene, u8 *work) {
    switch (actor[0xA]) {
    case 0:
        if (*(s32 *)(scene + 0x10) == 0x3F) {
            actor[0xAC] = 7;
            *(s16 *)(work + 2) = 0;
            actor[0xA]++;
        }
        break;
    case 1:
        if (actor[0xA4] == 0xD) {
            actor[0xAC] = 7;
            *(s16 *)(work + 2) = 0xD;
            actor[0xA]++;
        }
        break;
    case 2:
        actor[0xAD] = 0xFF;
        switch (*(s32 *)(scene + 0x10)) {
        case 0x50:
            Actor5D_face_set(actor, (s32)work, 0xE);
            break;
        case 0x7D:
            Actor5D_face_set(actor, (s32)work, 5);
            break;
        case 0x8C:
            Actor5D_face_set(actor, (s32)work, 0xF);
            break;
        case 0xA4:
            actor[0xA]++;
            break;
        }
        break;
    case 3:
        if (scene[9] == 0x22 && *(s32 *)(scene + 0x10) == 1) {
            actor[9] = 7;
            actor[0xA] = 0;
        }
        break;
    }
}

/* Does nothing. */
void Actor5D_act7(void) {
}

extern s32 Actor5D_face_tbl[];

/* Starts face script `index` for this actor: entry and frame 0, shown frame -1 so it is loaded. */
M2C_UNK Actor5D_face_set(void *actor, M2C_UNK track, M2C_UNK index) {
    u8 *face = (u8 *)track;

    face[0xA] = 0;
    face[8] = 0;
    *(s8 *)(face + 9) = -1;
    *(s32 *)(face + 4) = Actor5D_face_tbl[index];
}

typedef struct {
    u8 pad0[4];
    s8 *script;
    u8 frame;
    s8 shown;
    s8 index;
} FaceScript801130D0;

/* One frame of the face script, one entry a frame: 0x7E holds, 0x7F starts over. When the cell changes,
 * copies part 8's texture coordinates to part 7 with the cell's offset added. */
void Actor5D_face_step(u8 *actor, FaceScript801130D0 *face) {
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
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x80007, Uv_cell_offset((s8)face->frame, 0x2D, 0x3C, 5));
    }
    face->shown = face->frame;
}

extern void (**Big_actor05_r7_variant_tbl[])(u8 *, u8 *, u8 *);

/* Big actor 0x05 routine 7: picks a mode table by the variant (byte 3), then the routine by the mode (byte 8).
 * Each gets the scene work and the face work at 0x4E0. */
void Big_actor05_r7_main(u8 *actor) {
    Big_actor05_r7_variant_tbl[actor[3]][actor[8]](actor, Scene_work, actor + 0x4E0);
}

#include "stage_face_lists.h"
void Big_actor05_r7_face_a_set(s32 unused, s8 *entry, s32 index);
void Big_actor05_r7_face_b_set(s32 unused, s8 *entry, s32 index);
void Big_actor05_r7_face_step(u8 *actor, FaceAnim *face);
void Big_actor05_r7_player_face_step(u8 *actor, StageFaceLists *face);

typedef struct {
    u8 pad0[9];
    u8 scene;
    u8 padA[6];
    s32 frame;
} SceneClock_801131DC;

#define LOOK(n) Big_actor05_r7_face_a_set((s32)actor, (s8 *)face, n)
#define TALK(n) Big_actor05_r7_face_b_set((s32)actor, (s8 *)face, n)
#define ANIMATE() Big_actor05_r7_player_face_step(actor, (StageFaceLists *)face)

/* Variant 0, mode 0. Before the actor has a model, runs two face frame lists that are written to the
 * player's face pictures, changing them at set frames of scene parts 1 and 2. In part 8 it sets up its own
 * model, animation and face and goes to mode 1. */
void Big_actor05_r7_v0_init(u8 *actor, SceneClock_801131DC *clock, u8 *face) {
    switch (actor[9]) {
    case 0:
        face[0x12] = 0;
        LOOK(0);
        TALK(0);
        ANIMATE();
        actor[9]++;
        break;
    case 1:
        if (clock->scene == 1) {
            switch (clock->frame) {
            case 1:
                TALK(0x11);
                break;
            case 0x23:
                TALK(0);
                break;
            }
        } else if (clock->scene == 2) {
            switch (clock->frame) {
            case 0x41:
            case 0x87:
            case 0xE6:
                TALK(0);
                break;
            case 0x14:
            case 0x50:
            case 0xD2:
            case 0xFF:
                TALK(0x11);
                break;
            case 0x12C:
                TALK(0);
                actor[9]++;
                break;
            }
        }
        ANIMATE();
        break;
    case 2:
        if (clock->scene == 8) {
            actor[0] |= 2;
            Obj_model_set((s32)actor, 0);
            *(s32 *)(actor + 0x158) = 0x2000200;
            *(s32 *)(actor + 0x15C) = 0x200;
            *(s16 *)(actor + 0x15E) = 0x4210;
            actor[0xAC] = 0x10;
            *(s32 *)(actor + 0x78) = 0;
            actor[0xAD] = 0xFF;
            *(s16 *)(face + 2) = 0;
            LOOK(1);
            TALK(0);
            Big_actor05_r7_face_step(actor, (FaceAnim *)face);
            face[0x12] = 1;
            actor[8]++;
            actor[9] = 0;
            actor[0xA] = 0;
            actor[0xB] = 0;
            Obj_anim_set(actor, actor[0xAC], *(s16 *)(face + 2));
        }
        break;
    }
}
#undef LOOK
#undef TALK
#undef ANIMATE

RODATA_FILE(05);
typedef struct {
    s16 x, y, z, w;
} Vec_80113460;
typedef struct {
    s32 x, y, z, w;
} Fixed_80113460;
typedef struct {
    /* 0x000 */ u8 pad0[9];
    /* 0x009 */ u8 step;
    /* 0x00A */ u8 padA[0xA];
    /* 0x014 */ Vec_80113460 pos;
    /* 0x01C */ Fixed_80113460 fixed;
    /* 0x02C */ Vec_80113460 lastPos;
    /* 0x034 */ Fixed_80113460 lastFixed;
    /* 0x044 */ u8 pad44[0x10];
    /* 0x054 */ Vec_80113460 angle;
    /* 0x05C */ Vec_80113460 lastAngle;
    /* 0x064 */ u8 pad64[0x40];
    /* 0x0A4 */ u8 frame;
    /* 0x0A5 */ u8 padA5[2];
    /* 0x0A7 */ s8 playing;
    /* 0x0A8 */ u8 padA8[4];
    /* 0x0AC */ u8 action;
    /* 0x0AD */ u8 lastAction;
    /* 0x0AE */ u8 padAE[0x5A];
    /* 0x108 */ u8 leftHand;
    /* 0x109 */ u8 pad109[0xB];
    /* 0x114 */ u8 rightHand;
} Actor_80113460;
typedef struct {
    u8 pad0[9];
    u8 scene;
    u8 padA[6];
    s32 frame;
} SceneClock_80113460;
typedef struct {
    u8 pad0[2];
    s16 start;
    u8 pad4[0xE];
    u8 shadow;
} Face_80113460;

#define LOOK(n) Big_actor05_r7_face_a_set((s32)actor, (s8 *)face, n)
#define TALK(n) Big_actor05_r7_face_b_set((s32)actor, (s8 *)face, n)

/* Variant 0, mode 1: plays this actor's part in the scene. Byte 9 counts the steps; by scene part and cue
 * time they change the animation and the two face lists, and in step 3 walk it forward until the animation
 * ends. Then steps face and animation and queues the shadow. */
void Big_actor05_r7_v0_play(Actor_80113460 *actor, SceneClock_80113460 *clock, Face_80113460 *face) {
    actor->lastPos = actor->pos;
    actor->lastFixed = actor->fixed;
    actor->lastAngle = actor->angle;
    actor->lastAction = actor->action;
    switch (actor->step) {
    case 0:
        actor->lastAction = 0xFF;
        if (clock->scene == 9 && clock->frame == 1) {
            actor->step++;
        }
        break;
    case 1:
        if (clock->scene == 9) {
            switch (clock->frame) {
            case 0xA:
                TALK(0x11);
                break;
            case 0x14:
                TALK(1);
                break;
            case 0x3C:
                TALK(0x11);
                break;
            case 0x64:
                TALK(1);
                break;
            }
        } else if (clock->scene == 0xC && clock->frame == 1) {
            LOOK(2);
            TALK(0);
        } else if (clock->scene == 0xE && clock->frame == 0x12C) {
            LOOK(0xE);
            TALK(0x12);
            actor->action = 0x11;
            face->start = 0;
            actor->step++;
        }
        break;
    case 2:
        if (clock->scene == 0xF && clock->frame == 1) {
            LOOK(3);
            TALK(1);
            actor->action = 0x12;
            face->start = 0;
            actor->step++;
        }
        break;
    case 3:
        if (clock->scene == 0xF) {
            switch (clock->frame) {
            case 5:
                TALK(0x11);
                break;
            case 0x14:
                TALK(1);
                break;
            case 0x28:
                TALK(0x11);
                break;
            case 0x50:
                TALK(1);
                break;
            }
        } else if (clock->scene == 0x11 && clock->frame == 1) {
            LOOK(2);
            TALK(3);
            actor->step++;
        }
        if (actor->playing != -1) {
            Obj_move_by_heading(actor, 0x2A, 0, 0);
        }
        break;
    case 4:
        if (clock->scene == 0x11) {
            if (clock->frame == 0xA) {
                LOOK(0xF);
            } else if (clock->frame == 0x1E) {
                LOOK(4);
                TALK(4);
                actor->action = 0x14;
                face->start = 0;
            }
        } else if (clock->scene == 0x12 && clock->frame == 1) {
            actor->angle.y = 0x700;
            LOOK(2);
            TALK(2);
            actor->step++;
        }
        break;
    case 5:
        if (clock->scene == 0x13 && clock->frame == 0xA) {
            LOOK(5);
            TALK(4);
            actor->action = 0x15;
            face->start = 0;
            actor->step++;
        }
        break;
    case 6:
        if (clock->scene == 0x13) {
            switch (clock->frame) {
            case 0xF:
                TALK(0x13);
                break;
            case 0x1E:
                TALK(2);
                break;
            case 0x28:
                TALK(0x13);
                break;
            case 0x37:
                TALK(2);
                break;
            case 0x50:
                TALK(0x13);
                break;
            case 0x78:
                TALK(2);
                break;
            }
        } else if (clock->scene == 0x15 && clock->frame == 1) {
            LOOK(2);
            TALK(2);
            actor->action = 0x16;
            face->start = 0;
            actor->step++;
        }
        break;
    case 7:
        if (clock->scene == 0x15 && clock->frame == 0xA) {
            LOOK(0xE);
            TALK(0x13);
        }
        if (actor->frame == 0xE) {
            actor->action = 0x16;
            actor->lastAction = 0xFF;
            face->start = 0xE;
            actor->step++;
        }
        break;
    case 8:
        actor->lastAction = 0xFF;
        if (clock->scene == 0x15) {
            switch (clock->frame) {
            case 0x32:
                LOOK(3);
                TALK(0x15);
                break;
            case 0x46:
                LOOK(0x11);
                TALK(0x16);
                face->start = 0xE;
                actor->step++;
                break;
            }
        }
        break;
    case 9:
        if (clock->scene == 0x15 && clock->frame == 0x78) {
            LOOK(7);
            TALK(5);
        } else if (clock->scene == 0x16 && clock->frame == 1) {
            actor->action = 0x17;
            face->start = 0;
            LOOK(2);
            TALK(6);
            actor->step++;
        }
        break;
    case 10:
        actor->lastAction = 0xFF;
        if (clock->scene == 0x17 && clock->frame == 0x69) {
            TALK(0x11);
            actor->step++;
        }
        break;
    case 11:
        if (actor->frame == 8) {
            actor->action = 0x17;
            actor->lastAction = 0xFF;
            face->start = 8;
            TALK(6);
            actor->step++;
        }
        break;
    case 12:
        actor->lastAction = 0xFF;
        switch (clock->frame) {
        case 0x78:
            TALK(0x11);
            break;
        case 0xBE:
            TALK(6);
            break;
        case 0xD2:
            TALK(0x11);
            break;
        case 0x104:
            TALK(6);
            break;
        case 0x118:
            LOOK(8);
            TALK(0x17);
            actor->step++;
            break;
        }
        break;
    case 13:
        if (clock->scene == 0x17 && clock->frame == 0x122) {
            TALK(7);
        } else if (clock->scene == 0x18 && clock->frame == 1) {
            actor->action = 0x18;
            face->start = 0;
            actor->leftHand = 0x14;
            actor->rightHand = 0x15;
            LOOK(9);
            TALK(9);
            actor->step++;
        }
        break;
    case 14:
        actor->lastAction = 0xFF;
        if (clock->scene == 0x19 && clock->frame == 5) {
            actor->step++;
        }
        break;
    case 15:
        if (clock->scene == 0x1D && clock->frame == 5) {
            actor->action = 0x19;
            face->start = 0;
            LOOK(0xA);
            TALK(0xA);
            actor->step++;
        }
        break;
    case 16:
        if (clock->scene == 0x20) {
            switch (clock->frame) {
            case 0x1E:
                actor->action = 0x1A;
                face->start = 0;
                LOOK(0x12);
                TALK(0x18);
                break;
            case 0x28:
                TALK(0xB);
                break;
            case 0x3C:
                TALK(0x18);
                break;
            case 0x55:
                TALK(0xB);
                break;
            }
        }
        break;
    }
    Big_actor05_r7_face_step((u8 *)actor, (FaceAnim *)face);
    if (actor->action != actor->lastAction) {
        Obj_anim_set(actor, actor->action, face->start);
    } else {
        Obj_anim_step((UpdateActor *)actor);
    }
    if (face->shadow != 0) {
        Shadow_queue_obj((UpdateActor *)actor, 0x32, 0x200, 0);
    }
}
#undef LOOK
#undef TALK

/* Variant 1, mode 0: model 0, scale 0x200, animation 0x1A, shadow on, face lists 0xB and 0xC; goes to mode 1. */
void Big_actor05_r7_v1_init(u8 *actor, s32 unused, u8 *face) {
    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(u16 *)(actor + 0x15E) = 0x4210;
    actor[0xAC] = 0x1A;
    actor[0xAD] = 0xFF;
    *(s32 *)(actor + 0x78) = 0;
    face[0x12] = 1;
    *(s16 *)(face + 2) = 0;
    actor[0x108] = 0x14;
    actor[0x114] = 0x15;
    Big_actor05_r7_face_a_set(actor, face, 0xB);
    Big_actor05_r7_face_b_set(actor, face, 0xC);
    Big_actor05_r7_face_step(actor, face);
    actor[8]++;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
    Obj_anim_set(actor, actor[0xAC], *(s16 *)(face + 2));
}

typedef struct {
    s16 x, y, z, pad;
} Vec_80113EE8;

typedef struct {
    s32 x, y, z, pad;
} LongVec_80113EE8;

typedef struct {
    u8 pad0[9];
    u8 step;
    u8 padA[0x14 - 0xA];
    Vec_80113EE8 pos;
    LongVec_80113EE8 fixed;
    Vec_80113EE8 oldPos;
    LongVec_80113EE8 oldFixed;
    u8 pad44[0x54 - 0x44];
    Vec_80113EE8 angle;
    Vec_80113EE8 oldAngle;
    u8 pad64[0xA4 - 0x64];
    u8 poseFrame;
    u8 padA5[2];
    s8 poseEnd;
    u8 padA8[4];
    u8 action, oldAction;
    u8 padAE[0x108 - 0xAE];
    u8 leftHand;
    u8 pad109[0x114 - 0x109];
    u8 rightHand;
} Actor_80113EE8;

typedef struct {
    u8 pad0[9];
    u8 scene;
    u8 padA[6];
    s32 frame;
} Clock_80113EE8;

typedef struct {
    u8 pad0[2];
    s16 blend;
    u8 pad4[0x12 - 4];
    u8 lit;
} Face_80113EE8;

#define LOOK(n) Big_actor05_r7_face_a_set((s32)actor, (s8 *)face, n)
#define TALK(n) Big_actor05_r7_face_b_set((s32)actor, (s8 *)face, n)

/* Variant 1, mode 1: plays this actor's part in scene parts 5 to 0xC, changing animation and face lists at
 * set cue times. Near the end it moves forward at 0x200, with a sound on two animation frames, until part
 * 0xC. Then steps face and animation and queues the shadow. */
void Big_actor05_r7_v1_play(Actor_80113EE8 *actor, Clock_80113EE8 *clock, Face_80113EE8 *face) {
    actor->oldPos = actor->pos;
    actor->oldFixed = actor->fixed;
    actor->oldAngle = actor->angle;
    actor->oldAction = actor->action;
    switch (actor->step) {
    case 0:
        if (clock->scene == 5 && clock->frame == 1) {
            actor->action = 0x1B;
            face->blend = 0;
            actor->step++;
        }
        break;
    case 1:
        if (clock->scene == 6 && clock->frame == 1) {
            actor->action = 0x1C;
            face->blend = 0;
            actor->step++;
        }
        break;
    case 2:
        if (clock->scene == 6 && clock->frame == 0xA0) {
            actor->action = 0x1D;
            LOOK(0x13);
            face->blend = 0;
            actor->step++;
        }
        break;
    case 3:
        if (actor->poseEnd == -1) {
            TALK(0xD);
            actor->step++;
        }
        break;
    case 4:
        actor->action = 0x1E;
        face->blend = 0;
        actor->step++;
        break;
    case 5:
        if (clock->scene == 6) {
            switch (clock->frame) {
            case 0xC8:
                LOOK(0x10);
                TALK(0x19);
                break;
            case 0xE6:
                LOOK(0xC);
                TALK(0xD);
                break;
            case 0xFA:
                TALK(0x19);
                break;
            case 0x113:
                TALK(0xD);
                break;
            }
        } else if (clock->scene == 7 && clock->frame == 1) {
            actor->action = 0x1F;
            face->blend = 0;
            actor->leftHand = 4;
            actor->rightHand = 7;
            LOOK(2);
            TALK(4);
            actor->step++;
        }
        break;
    case 6:
        actor->oldAction = 0xFF;
        if (clock->scene == 8 && clock->frame == 0xA) {
            actor->step++;
        }
        break;
    case 7:
        if (clock->frame == 0x32) {
            TALK(0x13);
        } else if (clock->frame == 0x41) {
            TALK(4);
            actor->step++;
        }
        break;
    case 8:
        actor->action = 0x20;
        face->blend = 0;
        actor->step++;
        break;
    case 9:
        if (clock->scene == 0xA && clock->frame == 1) {
            actor->action = 0x21;
            face->blend = 0;
            LOOK(0xD);
            TALK(0xE);
            actor->step++;
        }
        break;
    case 10:
        actor->oldAction = 0xFF;
        if (clock->scene == 0xA) {
            if (clock->frame == 0xA) {
                LOOK(6);
                TALK(0x1A);
            } else if (clock->frame == 0x1E) {
                TALK(0xF);
            } else if (clock->frame == 0x3C) {
                TALK(0x1A);
                actor->step++;
            }
        }
        break;
    case 11:
        if (actor->poseFrame == 0xD) {
            actor->action = 0x21;
            actor->rightHand = 0x16;
            face->blend = 0xD;
            actor->step++;
        }
        break;
    case 12:
        actor->oldAction = 0xFF;
        if (clock->scene == 0xA && clock->frame == 0x55) {
            TALK(0xF);
        } else if (clock->scene == 0xB && clock->frame == 1) {
            actor->rightHand = 7;
            LOOK(2);
            TALK(0x10);
            actor->step++;
        }
        break;
    case 13:
        if (actor->poseFrame == 0x12) {
            actor->step++;
        }
        break;
    case 14:
        Obj_move_by_heading(actor, 0x200, 0, 0);
        if (actor->poseEnd == -1) {
            actor->step++;
        }
        break;
    case 15:
        Obj_move_by_heading(actor, 0x200, 0, 0);
        actor->action = 1;
        face->blend = 0;
        actor->step++;
        break;
    case 16:
        Obj_move_by_heading(actor, 0x200, 0, 0);
        if (actor->poseFrame == 3 || actor->poseFrame == 0xB) {
            Sound_call2(0x91, (u8 *)&actor->pos);
        }
        if (clock->scene == 0xC && clock->frame == 1) {
            actor->step++;
        }
        break;
    case 17:
        break;
    }
    Big_actor05_r7_face_step((u8 *)actor, (FaceAnim *)face);
    if (actor->action != actor->oldAction) {
        Obj_anim_set(actor, actor->action, face->blend);
    } else {
        Obj_anim_step((UpdateActor *)actor);
    }
    if (face->lit != 0) {
        Shadow_queue_obj((UpdateActor *)actor, 0x32, 0x200, 0);
    }
}
#undef LOOK
#undef TALK

extern s32 Big_actor05_r7_face_a_tbl[];

/* Starts script N on the first face track: rewinds it and points it at the list. */
void Big_actor05_r7_face_a_set(s32 unused, s8 *face, s32 index) {
    face[0xE] = 0;
    face[0xC] = 0;
    face[0xD] = -1;
    *(s32 *)(face + 4) = Big_actor05_r7_face_a_tbl[index];
}

extern s32 Big_actor05_r7_face_b_tbl[];

/* Starts script N on the second face track: rewinds it and points it at the list. */
void Big_actor05_r7_face_b_set(s32 unused, s8 *face, s32 index) {
    face[0x11] = 0;
    face[0xF] = 0;
    face[0x10] = -1;
    *(s32 *)(face + 8) = Big_actor05_r7_face_b_tbl[index];
}

/* Steps both face tracks and copies a new picture to model parts 0x10 and 0x12 when a frame
 * changes. In a list 0x7E holds the last frame and 0x7F starts over. */
void Big_actor05_r7_face_step(u8 *actor, FaceAnim *face) {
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
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x130012,
                      Uv_cell_offset(face->track[1].frame, 0x2A, 0x33, 6));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

#include "stage_face_lists.h"

/* One frame of the two face frame lists (0x7E holds, 0x7F starts over). The cells are not loaded here: they
 * are written to the player's two face picture numbers (player 0x168 and 0x169). */
void Big_actor05_r7_player_face_step(u8 *actor, StageFaceLists *face) {
    u8 *player = (u8 *)&Player_work;
    s8 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    player[0x168] = face->track[0].prev = face->track[0].frame = face->frames[0][face->track[0].index];
    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    player[0x169] = face->track[1].prev = face->track[1].frame = face->frames[1][face->track[1].index];
}

/* Big actor 0x06 routine 6, a scene actor. Byte 8 counts its steps (0 sets it up): in scene parts 0x1B and
 * 0x1D and after, they change its two face lists and animation at set cue times. Each frame it then steps
 * face and animation. A previous animation of 0xFF holds the pose. The change at time 240 in step 6 is
 * never reached, because time 198 already goes on to step 7. */
void Big_actor06_r6_main(void *arg) {
#define actor ((UpdateActor *)arg)
#define CLOCK_PAGE (clock[9])
#define CLOCK_TIMER (*(s32 *)(clock + 0x10))
#define EYES(index) ((void (*)(void *, void *, s32))Big_actor06_r6_face_a_set)(actor, state, index)
#define MOUTH(index) ((void (*)(void *, void *, s32))Big_actor06_r6_face_b_set)(actor, state, index)
    void Big_actor06_r6_init(u8 *actor_, u8 *state_);
    void Big_actor06_r6_face_a_set(s32 unused, s8 *entry, s32 index);
    void Big_actor06_r6_face_b_set(s32 unused, s8 *entry, s32 index);
    void Big_actor06_r6_face_step(u8 *actor_, FaceAnim *face);
    u8 *clock;
    s16 *state;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    clock = Scene_work;
    actor->prevAction = actor->action;
    state = (s16 *)((u8 *)arg + 0x4E0);
    switch (actor->routine) {
    case 0:
        Big_actor06_r6_init((u8 *)actor, (u8 *)state);
        break;
    case 1:
        actor->prevAction = 0xFF;
        if (CLOCK_PAGE == 0x1B) {
            if (CLOCK_TIMER == 5) {
                MOUTH(2);
                actor->routine++;
            }
        }
        break;
    case 2:
        if (CLOCK_PAGE == 0x1B) {
            switch (CLOCK_TIMER) {
            case 100:
                EYES(1);
            case 30:
                MOUTH(2);
                break;
            case 215:
                EYES(0);
            case 20:
            case 50:
                MOUTH(0);
                break;
            case 60:
            case 250:
                EYES(3);
                break;
            }
        }
        if (CLOCK_PAGE == 0x1D) {
            if (CLOCK_TIMER == 1) {
                EYES(2);
                MOUTH(1);
                actor->routine++;
            }
        }
        break;
    case 3:
        if (CLOCK_TIMER == 25) {
            actor->action = 2;
            state[1] = 0;
            MOUTH(3);
            actor->routine++;
        }
        break;
    case 4:
        if (((u8 *)arg)[0xA4] == 0xF) {
            state[1] = 0xF;
            actor->routine++;
        }
        break;
    case 5:
        actor->prevAction = 0xFF;
        switch (CLOCK_TIMER) {
        case 95:
            MOUTH(1);
            break;
        case 110:
            EYES(4);
            break;
        case 130:
            MOUTH(3);
            actor->routine++;
            break;
        }
        break;
    case 6:
        switch (CLOCK_TIMER) {
        case 145:
            MOUTH(1);
            break;
        case 160:
            MOUTH(3);
            break;
        case 198:
            MOUTH(1);
            actor->routine++;
            break;
        case 240:
            EYES(4);
            break;
        }
        break;
    case 7:
        break;
    }
    Big_actor06_r6_face_step((u8 *)actor, (FaceAnim *)state);
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, state[1]);
    } else {
        Obj_anim_step(actor);
    }
#undef actor
#undef CLOCK_PAGE
#undef CLOCK_TIMER
#undef EYES
#undef MOUTH
}

/* Step 0: model 0, scale 0x200, animation 1, no map test box, both face lists 0; goes to step 1. */
void Big_actor06_r6_init(u8 *actor, u8 *face) {
    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x42100200;
    actor[0xAC] = 1;
    *(s32 *)(actor + 0x78) = 0;
    actor[0xAD] = 0xFF;
    *(s16 *)(face + 2) = 0;
    Big_actor06_r6_face_a_set(actor, face, 0);
    Big_actor06_r6_face_b_set(actor, face, 0);
    actor[8]++;
    actor[9] = 0;
}

extern s32 Big_actor06_r6_face_a_tbl[];

/* Starts script N on the first face track: rewinds it and points it at the list. */
void Big_actor06_r6_face_a_set(s32 unused, s8 *face, s32 index) {
    face[0xE] = 0;
    face[0xC] = 0;
    face[0xD] = -1;
    *(s32 *)(face + 4) = Big_actor06_r6_face_a_tbl[index];
}

extern s32 Big_actor06_r6_face_b_tbl[];

/* Starts script N on the second face track: rewinds it and points it at the list. */
void Big_actor06_r6_face_b_set(s32 unused, s8 *face, s32 index) {
    face[0x11] = 0;
    face[0xF] = 0;
    face[0x10] = -1;
    *(s32 *)(face + 8) = Big_actor06_r6_face_b_tbl[index];
}

/* Steps both face tracks and copies a new picture to model parts 0x10 and 0x12 when a frame
 * changes. In a list 0x3F holds the last frame and 0x7F starts over. */
void Big_actor06_r6_face_step(u8 *actor, FaceAnim *face) {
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
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x110010,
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
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x130012,
                      Uv_cell_offset(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

extern void (*Big_actor09_r11_mode_tbl[])(UpdateActor *, void *, u8 *);
void Big_actor09_r11_face_step(u8 *, FaceAnim *);
/* Big actor 0x09 routine 11, a scene actor: keeps last frame's pose, runs the mode routine and the face,
 * sets or steps the animation, and queues the shadow if byte 0x12 of the face work is set. */
void Big_actor09_r11_main(UpdateActor *actor) {
    u8 *face;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    face = (u8 *) actor + 0x4E0;
    Big_actor09_r11_mode_tbl[actor->routine](actor, Scene_work, face);
    Big_actor09_r11_face_step((u8 *) actor, (FaceAnim *) face);
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, *(s16 *) ((u8 *) actor + 0x4E2));
    } else {
        Obj_anim_step(actor);
    }
    if (face[0x12] != 0) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
}

void Big_actor09_r11_face_a_set(s32, s8 *, s32);
void Big_actor09_r11_face_b_set(s32, s8 *, s32);
/* Mode 0 of a scene actor: model 0, scale 0x200, colour 0x4210, animation 1, no map test box, shadow off,
 * both face lists 0; goes to mode 1. */
void Big_actor09_r11_init(u8 *actor, s32 unused, s8 *face) {
    actor[0] |= 2;
    Obj_model_set((s32) actor, 0);
    *(s32 *) (actor + 0x158) = 0x02000200;
    *(s32 *) (actor + 0x15C) = 0x200;
    *(s16 *) (actor + 0x15E) = 0x4210;
    actor[0xAC] = 1;
    *(s32 *) (actor + 0x78) = 0;
    actor[0xAD] = 0xFF;
    *(s16 *) (face + 0) = 0;
    *(s16 *) (face + 2) = 0;
    face[0x12] = 0;
    Big_actor09_r11_face_a_set((s32) actor, face, 0);
    Big_actor09_r11_face_b_set((s32) actor, face, 0);
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
    actor[8]++;
}

#include "stage_scene_cast.h"

/* Mode 1: plays this actor's part in scene parts 0 to 0xC. Byte 9 counts the steps; by part and cue time they
 * change the animation and the two face lists, and some move it forward. Step 21 is idle. */
void Big_actor09_r11_play(SceneCast *actor, SceneClock *scene, SceneFace *face) {
#define LIST_A(n) Big_actor09_r11_face_a_set((s32)actor, (s8 *)face, n)
#define LIST_B(n) Big_actor09_r11_face_b_set((s32)actor, (s8 *)face, n)

    switch (actor->step) {
    case 0:
        actor->prevAction = 0xFF;
        if (scene->cut == 0 && scene->frame == 0xA) {
            actor->step++;
        }
        break;
    case 1:
        if (scene->cut == 1) {
            switch (scene->frame) {
            case 0x14:
                LIST_B(0xB);
                actor->action = 2;
                face->startFrame = 0;
                break;
            case 0x28:
                LIST_B(0);
                break;
            case 0x2D:
                LIST_B(0xB);
                break;
            case 0x41:
                LIST_B(0);
                break;
            case 0x122:
                actor->action = 3;
                face->startFrame = 0;
                actor->step++;
                break;
            }
        }
        break;
    case 2:
        if (scene->cut == 2 && scene->frame == 1) {
            actor->action = 4;
            face->startFrame = 0;
            LIST_A(6);
            LIST_B(1);
            face->shadow = 1;
            actor->step++;
        }
        break;
    case 3:
        if (scene->cut == 2) {
            switch (scene->frame) {
            case 0x28:
                LIST_A(0xB);
                LIST_B(0xC);
                break;
            case 0x3C:
                LIST_B(1);
                break;
            case 0x46:
                LIST_B(0xC);
                break;
            case 0x78:
                LIST_B(1);
                break;
            case 0xDC:
                LIST_A(0xB);
                break;
            case 0x15E:
                actor->action = 5;
                face->startFrame = 0;
                LIST_A(6);
                LIST_B(0xC);
                actor->step++;
                break;
            }
        }
        break;
    case 4:
        if (actor->frame == 0xE) {
            actor->action = 5;
            face->startFrame = 0xE;
            actor->step++;
        }
        break;
    case 5:
        actor->prevAction = 0xFF;
        if (scene->frame == 0x186) {
            LIST_B(1);
        } else if (scene->frame == 0x1B3) {
            LIST_A(1);
            LIST_B(0xC);
            actor->action = 5;
            face->startFrame = 0xE;
            actor->step++;
        }
        break;
    case 6:
        if (scene->frame == 0x1EA) {
            LIST_B(1);
        } else if (scene->frame == 0x226) {
            LIST_A(8);
        } else if (scene->frame == 0x27B) {
            LIST_A(1);
            LIST_B(2);
            actor->action = 6;
            face->startFrame = 0;
            actor->step++;
        }
        break;
    case 7:
        if (actor->frame >= 7) {
            actor->x += 0xA;
            actor->fixedX = actor->x << 16;
            if (actor->hold == -1) {
                actor->step++;
            }
        }
        break;
    case 8:
        actor->action = 7;
        face->startFrame = 0;
        actor->turn = 0xC00;
        actor->x += 0xA;
        actor->fixedX = actor->x << 16;
        actor->step++;
        break;
    case 9:
        actor->x += 0xA;
        actor->fixedX = actor->x << 16;
        if (scene->frame == 0x2CE) {
            actor->step++;
        }
        break;
    case 10:
        if (scene->cut == 3 && scene->frame == 1) {
            actor->action = 8;
            face->startFrame = 0;
            LIST_A(2);
            LIST_B(3);
            actor->step++;
        }
        break;
    case 11:
        actor->prevAction = 0xFF;
        if (scene->cut == 4) {
            if (scene->frame == 0xA) {
                LIST_B(0xD);
            } else if (scene->frame == 0x32) {
                actor->step++;
            }
        }
        break;
    case 12:
        if (scene->cut == 4 && scene->frame == 0x50) {
            LIST_B(3);
        } else if (scene->cut == 5 && scene->frame == 1) {
            actor->action = 7;
            face->startFrame = 0;
            LIST_A(3);
            LIST_B(6);
            actor->step++;
        }
        break;
    case 13:
        if (scene->cut == 6 && scene->frame == 1) {
            actor->action = 9;
            face->startFrame = 0;
            LIST_A(3);
            LIST_B(6);
            actor->step++;
        } else {
            Obj_move_by_heading(actor, 0xA4, 0, 0);
        }
        break;
    case 14:
        if (scene->cut == 6) {
            switch (scene->frame) {
            case 0x1E:
                LIST_B(0xE);
                break;
            case 0x37:
                LIST_B(6);
                break;
            case 0x41:
                LIST_B(0xE);
                break;
            case 0x4B:
                LIST_B(6);
                break;
            case 0x11D:
                LIST_A(0xA);
                LIST_B(0x10);
                break;
            }
        } else if (scene->cut == 7 && scene->frame == 1) {
            actor->action = 0xA;
            face->startFrame = 0;
            LIST_A(4);
            LIST_B(7);
            actor->step++;
        }
        break;
    case 15:
        actor->prevAction = 0xFF;
        if (scene->cut == 8 && scene->frame == 0x14) {
            actor->step++;
        }
        break;
    case 16:
        if (scene->cut == 8 && scene->frame == 0x46) {
            LIST_A(5);
            LIST_B(8);
        } else if (scene->cut == 9 && scene->frame == 1) {
            actor->action = 0xB;
            face->startFrame = 0;
            LIST_A(6);
            LIST_B(9);
            actor->step++;
        }
        break;
    case 17:
        actor->prevAction = 0xFF;
        if (scene->cut == 9) {
            switch (scene->frame) {
            case 5:
                LIST_A(0xB);
                break;
            case 0x14:
                LIST_B(0xF);
                break;
            case 0x28:
                LIST_B(9);
                break;
            case 0x32:
                LIST_B(0xF);
                break;
            case 0x80:
                LIST_B(9);
                break;
            case 0xA5:
                LIST_B(0xF);
                actor->step++;
                break;
            }
        }
        break;
    case 18:
        if (scene->cut == 9) {
            switch (scene->frame) {
            case 0xF3:
                LIST_B(9);
                break;
            case 0xFA:
                LIST_A(0xB);
                break;
            case 0x104:
                LIST_A(0xB);
                break;
            }
        } else if (scene->cut == 0xC && scene->frame == 1) {
            actor->action = 0xC;
            face->startFrame = 0;
            LIST_A(7);
            LIST_B(0xA);
            actor->step++;
        }
        break;
    case 19:
        actor->prevAction = 0xFF;
        if (scene->cut == 0xC) {
            if (scene->frame == 0x5A) {
                LIST_A(0xC);
            } else if (scene->frame == 0xB9) {
                actor->step++;
            }
        }
        break;
    case 20:
        if (scene->cut == 0xC && scene->frame == 0xC8) {
            LIST_A(0xC);
            actor->step++;
        }
        break;
    case 21:
        break;
    }
#undef LIST_A
#undef LIST_B
}

extern s32 Big_actor09_r11_face_a_tbl[];

/* Starts script N on the first face track: rewinds it and points it at the list. */
void Big_actor09_r11_face_a_set(s32 unused, s8 *face, s32 index) {
    face[0xE] = 0;
    face[0xC] = 0;
    face[0xD] = -1;
    *(s32 *)(face + 4) = Big_actor09_r11_face_a_tbl[index];
}

extern s32 Big_actor09_r11_face_b_tbl[];

/* Starts script N on the second face track: rewinds it and points it at the list. */
void Big_actor09_r11_face_b_set(s32 unused, s8 *face, s32 index) {
    face[0x11] = 0;
    face[0xF] = 0;
    face[0x10] = -1;
    *(s32 *)(face + 8) = Big_actor09_r11_face_b_tbl[index];
}

/* Advances the two face tracks by one entry a frame: 0x7E holds the last picture and
 * 0x7F starts over. A changed picture is copied onto its model part. */
void Big_actor09_r11_face_step(u8 *actor, FaceAnim *face) {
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
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x10000F,
                      Uv_cell_offset(face->track[0].frame, 0x33, 0x37, 5));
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
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x120011,
                      Uv_cell_offset(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

extern void (*Big_actor0B_r11_mode_tbl[])(UpdateActor *, void *, u8 *);
void Big_actor0B_r11_face_step(u8 *, FaceAnim *);
/* Frame of a scene actor: keeps the last pose, runs the routine of its mode, steps its two face tracks, then
   starts its animation from the face record's start frame if the number changed and else steps it. */
void Big_actor0B_r11_main(UpdateActor *actor) {
    u8 *face;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    face = (u8 *) actor + 0x4E0;
    Big_actor0B_r11_mode_tbl[actor->routine](actor, Scene_work, face);
    Big_actor0B_r11_face_step((u8 *) actor, (FaceAnim *) face);
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, *(s16 *) ((u8 *) actor + 0x4E2));
    } else {
        Obj_anim_step(actor);
    }
    if (face[0x12] != 0) {
        Shadow_queue_obj(actor, 0x40, 0x200, 0);
    }
}

void Big_actor0B_r11_face_a_set(s32, s8 *, s32);
void Big_actor0B_r11_face_b_set(s32, s8 *, s32);
/* Mode 0 of a scene actor: model 0, scale 0x200, colour 0x4210, animation 1, no map test box, shadow off,
 * both face lists 0; goes to mode 1. */
void Big_actor0B_r11_init(u8 *actor, s32 unused, s8 *face) {
    actor[0] |= 2;
    Obj_model_set((s32) actor, 0);
    *(s32 *) (actor + 0x158) = 0x02000200;
    *(s32 *) (actor + 0x15C) = 0x200;
    *(s16 *) (actor + 0x15E) = 0x4210;
    actor[0xAC] = 1;
    *(s32 *) (actor + 0x78) = 0;
    actor[0xAD] = 0xFF;
    *(s16 *) (face + 0) = 0;
    *(s16 *) (face + 2) = 0;
    face[0x12] = 0;
    Big_actor0B_r11_face_a_set((s32) actor, face, 0);
    Big_actor0B_r11_face_b_set((s32) actor, face, 0);
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
    actor[8]++;
}

typedef struct {
    u8 pad00[9];
    u8 step;
    u8 pad0A[0xA];
    s16 x;
    s16 y;
    s16 z;
    s16 pad1A;
    s32 fixedX;
    s32 fixedY;
    s32 fixedZ;
    u8 pad28[0x2E];
    s16 heading;
    u8 pad58[0x4C];
    u8 pose;
    u8 padA5[2];
    s8 ended;
    u8 padA8[4];
    u8 motion;
    u8 blend;
} Actor_80115B48;

typedef struct {
    u8 pad00[9];
    u8 scene;
    u8 pad0A[6];
    s32 frame;
} Event_80115B48;

typedef struct {
    s16 pad00;
    s16 frame;
    u8 pad04[0xE];
    u8 looping;
} Work_80115B48;

typedef struct {
    s32 x, y, z, pad;
} Speed_80115B48;

typedef struct {
    s16 x, y, z, pad;
} Offset_80115B48;

/* The actor's part in a scene, one step after another: waits for a part of the scene and a frame of its cue
   (or for an animation frame), then changes its animation and face lists; in some steps it also walks or
   slides. Writing 0xFF as the previous animation holds the start frame. The field this code calls scene is
   the number of the scene's part; the field it calls looping turns the shadow on. */
void Big_actor0B_r11_play(Actor_80115B48 *actor, Event_80115B48 *clock, Work_80115B48 *face) {
    void Vec_offset_by_heading();
    Speed_80115B48 move;
    Offset_80115B48 moveShort;

    switch (actor->step) {
    case 0:
        actor->blend = 0xFF;
        if (clock->scene == 0 && clock->frame == 0x14) {
            actor->step++;
        }
        break;
    case 1:
        if (clock->scene == 1) {
            switch (clock->frame) {
            case 1:
                Big_actor0B_r11_face_b_set((s32)actor, (s8 *)face, 1);
                break;
            case 0x28:
                Big_actor0B_r11_face_a_set((s32)actor, (s8 *)face, 0xA);
                break;
            case 0x5A:
                Big_actor0B_r11_face_a_set((s32)actor, (s8 *)face, 0xB);
                Big_actor0B_r11_face_b_set((s32)actor, (s8 *)face, 9);
                actor->motion = 2;
                face->frame = 0;
                break;
            case 0xA:
                Big_actor0B_r11_face_a_set((s32)actor, (s8 *)face, 9);
                Big_actor0B_r11_face_b_set((s32)actor, (s8 *)face, 1);
                break;
            case 0x6E:
                Big_actor0B_r11_face_a_set((s32)actor, (s8 *)face, 0xB);
                Big_actor0B_r11_face_b_set((s32)actor, (s8 *)face, 9);
                break;
            case 0x96:
                Big_actor0B_r11_face_a_set((s32)actor, (s8 *)face, 9);
                Big_actor0B_r11_face_b_set((s32)actor, (s8 *)face, 1);
                break;
            case 0xAA:
                Big_actor0B_r11_face_a_set((s32)actor, (s8 *)face, 0xB);
                Big_actor0B_r11_face_b_set((s32)actor, (s8 *)face, 9);
                break;
            case 0x107:
                Big_actor0B_r11_face_a_set((s32)actor, (s8 *)face, 9);
                Big_actor0B_r11_face_b_set((s32)actor, (s8 *)face, 1);
                break;
            case 0x125:
                actor->motion = 3;
                face->frame = 0;
                actor->step++;
                break;
            }
        }
        break;
    case 2:
        if (clock->scene == 2 && clock->frame == 1) {
            actor->motion = 4;
            face->frame = 0;
            face->looping = 1;
            actor->step++;
        }
        break;
    case 3:
        if (actor->pose == 0x15) {
            actor->motion = 4;
            face->frame = 0x15;
            actor->step++;
        }
        break;
    case 4:
        actor->blend = 0xFF;
        if (clock->scene == 2 && clock->frame == 0x9B) {
            Big_actor0B_r11_face_a_set((s32)actor, (s8 *)face, 0xC);
            Big_actor0B_r11_face_b_set((s32)actor, (s8 *)face, 0xA);
            actor->step++;
        }
        break;
    case 5:
        if (actor->pose == 0x2A) {
            actor->motion = 4;
            face->frame = 0x2A;
            actor->step++;
        }
        break;
    case 6:
        actor->blend = 0xFF;
        if (clock->scene == 2) {
            switch (clock->frame) {
            case 0xB4:
                Big_actor0B_r11_face_a_set((s32)actor, (s8 *)face, 9);
                Big_actor0B_r11_face_b_set((s32)actor, (s8 *)face, 1);
                break;
            case 0xC8:
                Big_actor0B_r11_face_a_set((s32)actor, (s8 *)face, 0xC);
                Big_actor0B_r11_face_b_set((s32)actor, (s8 *)face, 0xA);
                break;
            case 0x136:
                Big_actor0B_r11_face_a_set((s32)actor, (s8 *)face, 9);
                Big_actor0B_r11_face_b_set((s32)actor, (s8 *)face, 1);
                break;
            case 0x1EA:
                Big_actor0B_r11_face_a_set((s32)actor, (s8 *)face, 1);
                Big_actor0B_r11_face_b_set((s32)actor, (s8 *)face, 2);
                break;
            case 0x1F4:
                actor->step++;
                break;
            }
        }
        break;
    case 7:
        switch (clock->frame) {
        case 0x212:
            Big_actor0B_r11_face_a_set((s32)actor, (s8 *)face, 0xA);
            break;
        case 0x21C:
            Big_actor0B_r11_face_a_set((s32)actor, (s8 *)face, 0xC);
            Big_actor0B_r11_face_b_set((s32)actor, (s8 *)face, 0xA);
            break;
        case 0x244:
            Big_actor0B_r11_face_a_set((s32)actor, (s8 *)face, 2);
            Big_actor0B_r11_face_b_set((s32)actor, (s8 *)face, 3);
            break;
        case 0x24E:
            Big_actor0B_r11_face_a_set((s32)actor, (s8 *)face, 8);
            Big_actor0B_r11_face_b_set((s32)actor, (s8 *)face, 0xB);
            actor->motion = 5;
            face->frame = 0;
            actor->step++;
            break;
        }
        break;
    case 8:
        if (actor->pose == 0x1F) {
            actor->motion = 5;
            face->frame = 0x1F;
            Big_actor0B_r11_face_a_set((s32)actor, (s8 *)face, 3);
            Big_actor0B_r11_face_b_set((s32)actor, (s8 *)face, 3);
            actor->step++;
        }
        break;
    case 9:
        actor->blend = 0xFF;
        if (clock->frame == 0x28F) {
            Big_actor0B_r11_face_a_set((s32)actor, (s8 *)face, 3);
            Big_actor0B_r11_face_b_set((s32)actor, (s8 *)face, 4);
            actor->step++;
        }
        break;
    case 10:
        if (actor->pose >= 0x25) {
            Vec_offset_by_heading(&move, 0xC00, 0xA4, 0, 0);
            Vec_fixed_to_short(&move, &moveShort);
            actor->x += moveShort.x;
            actor->z += moveShort.z;
            actor->fixedX += move.x;
            actor->fixedZ += move.z;
            if (actor->ended == -1) {
                actor->step++;
            }
        }
        break;
    case 11:
        actor->motion = 6;
        face->frame = 0;
        actor->heading = 0xC00;
        actor->x += 0xA;
        actor->fixedX = actor->x << 16;
        actor->step++;
        break;
    case 12:
        actor->x += 0xA;
        actor->fixedX = actor->x << 16;
        if (clock->frame == 0x2CE) {
            actor->step++;
        }
        break;
    case 13:
        if (clock->scene == 3 && clock->frame == 1) {
            actor->motion = 0xB;
            face->frame = 0x14;
            Obj_move_by_heading(actor, 0x2E, 0, 0);
            actor->step++;
        }
        break;
    case 14:
        Obj_move_by_heading(actor, 0x2E, 0, 0);
        if (actor->pose == 0x27) {
            actor->motion = 7;
            face->frame = 0;
            Big_actor0B_r11_face_a_set((s32)actor, (s8 *)face, 0xC);
            Big_actor0B_r11_face_b_set((s32)actor, (s8 *)face, 0xA);
            actor->step++;
        }
        break;
    case 15:
        if (actor->pose < 0x28) {
            Obj_move_by_heading(actor, 0x2E, 0, 0);
        }
        if (actor->ended == -1) {
            Big_actor0B_r11_face_a_set((s32)actor, (s8 *)face, 4);
            Big_actor0B_r11_face_b_set((s32)actor, (s8 *)face, 8);
            actor->step++;
        }
        break;
    case 16:
        if (clock->scene == 3 && clock->frame == 0x73) {
            actor->motion = 8;
            face->frame = 0;
            actor->step++;
        }
        break;
    case 17:
        if (clock->scene == 3) {
            switch (clock->frame) {
            case 0xA5:
                Big_actor0B_r11_face_a_set((s32)actor, (s8 *)face, 0xD);
                Big_actor0B_r11_face_b_set((s32)actor, (s8 *)face, 0xC);
                break;
            case 0xB9:
                Big_actor0B_r11_face_a_set((s32)actor, (s8 *)face, 5);
                Big_actor0B_r11_face_b_set((s32)actor, (s8 *)face, 5);
                break;
            case 0xC8:
                Big_actor0B_r11_face_a_set((s32)actor, (s8 *)face, 0xD);
                Big_actor0B_r11_face_b_set((s32)actor, (s8 *)face, 0xC);
                break;
            case 0xF0:
                Big_actor0B_r11_face_a_set((s32)actor, (s8 *)face, 5);
                Big_actor0B_r11_face_b_set((s32)actor, (s8 *)face, 5);
                break;
            }
        } else if (clock->scene == 5 && clock->frame == 1) {
            actor->motion = 6;
            face->frame = 0;
            Big_actor0B_r11_face_a_set((s32)actor, (s8 *)face, 2);
            Big_actor0B_r11_face_b_set((s32)actor, (s8 *)face, 3);
            actor->step++;
        }
        break;
    case 18:
        if (clock->scene == 6 && clock->frame == 1) {
            actor->motion = 9;
            face->frame = 0;
            Big_actor0B_r11_face_a_set((s32)actor, (s8 *)face, 6);
            Big_actor0B_r11_face_b_set((s32)actor, (s8 *)face, 6);
            actor->step++;
        } else {
            Obj_move_by_heading(actor, 0xA4, 0, 0);
        }
        break;
    case 19:
        actor->blend = 0xFF;
        if (clock->scene == 7 && clock->frame == 0x14) {
            Big_actor0B_r11_face_a_set((s32)actor, (s8 *)face, 0xE);
            Big_actor0B_r11_face_b_set((s32)actor, (s8 *)face, 0xD);
            actor->step++;
        }
        break;
    case 20:
        if (clock->scene == 7) {
            switch (clock->frame) {
            case 0x28:
                Big_actor0B_r11_face_a_set((s32)actor, (s8 *)face, 6);
                Big_actor0B_r11_face_b_set((s32)actor, (s8 *)face, 6);
                break;
            case 0x3C:
                Big_actor0B_r11_face_a_set((s32)actor, (s8 *)face, 0xE);
                Big_actor0B_r11_face_b_set((s32)actor, (s8 *)face, 0xD);
                break;
            case 0x5F:
                Big_actor0B_r11_face_a_set((s32)actor, (s8 *)face, 6);
                Big_actor0B_r11_face_b_set((s32)actor, (s8 *)face, 6);
                break;
            }
        } else if (clock->scene == 0xC && clock->frame == 1) {
            actor->motion = 0xA;
            face->frame = 0;
            Big_actor0B_r11_face_a_set((s32)actor, (s8 *)face, 7);
            Big_actor0B_r11_face_b_set((s32)actor, (s8 *)face, 7);
            actor->step++;
        }
        break;
    case 21:
        actor->blend = 0xFF;
        if (clock->scene == 0xC && clock->frame == 0x1E) {
            Big_actor0B_r11_face_a_set((s32)actor, (s8 *)face, 0xF);
            Big_actor0B_r11_face_b_set((s32)actor, (s8 *)face, 0xE);
            actor->step++;
        }
        break;
    case 22:
        switch (clock->frame) {
        case 0x49:
            Big_actor0B_r11_face_a_set((s32)actor, (s8 *)face, 7);
            Big_actor0B_r11_face_b_set((s32)actor, (s8 *)face, 7);
            break;
        case 0x64:
            Big_actor0B_r11_face_a_set((s32)actor, (s8 *)face, 0xF);
            Big_actor0B_r11_face_b_set((s32)actor, (s8 *)face, 0xE);
            break;
        case 0x96:
            Big_actor0B_r11_face_a_set((s32)actor, (s8 *)face, 7);
            Big_actor0B_r11_face_b_set((s32)actor, (s8 *)face, 7);
            break;
        }
        break;
    }
}

extern s32 D_80132A58[];

/* Starts script N on the first face track: rewinds it and points it at the list. */
void Big_actor0B_r11_face_a_set(s32 unused, s8 *face, s32 index) {
    face[0xE] = 0;
    face[0xC] = 0;
    face[0xD] = -1;
    *(s32 *)(face + 4) = D_80132A58[index];
}

extern s32 D_80132A98[];

/* Starts script N on the second face track: rewinds it and points it at the list. */
void Big_actor0B_r11_face_b_set(s32 unused, s8 *face, s32 index) {
    face[0x11] = 0;
    face[0xF] = 0;
    face[0x10] = -1;
    *(s32 *)(face + 8) = D_80132A98[index];
}

/* Steps the two looping frame lists of a face (0x7E holds, 0x7F restarts) and copies the picture of a
   track whose frame changed onto its model part. */
void Big_actor0B_r11_face_step(u8 *actor, FaceAnim *face) {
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

/* Entry: runs the mode routine. */
void Big_actor11_main(u8 *obj) {
    Big_actor11_mode_tbl[obj[0x8]](obj);
}

/* Mode 0: scale 0x200, shadow, model by variant, sight probe, body box, life (16 times the
 * kind's table byte 8), cleared hit words and animation 3. */
void Big_actor11_init(u8 *actor) {
    extern u8 **Big_actor_param_tbl;
    extern u8 Big_actor11_body_box[];
    void Obj_model_set(s32, s32);
    void Sight_probe_init(u8 *, s32, s32);
    s32 life;

    *(s16 *)(actor + 0x158) = 0x200;
    *(s16 *)(actor + 0x15A) = 0x200;
    *(s16 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x48) = 0;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x44) = 0;
    *(s16 *)(actor + 0x50) = 0;
    *(s16 *)(actor + 0x4E) = 0;
    *(s16 *)(actor + 0x4C) = 0;
    actor[0] |= 2;
    Obj_model_set((s32)actor, (s32)(actor + 3));
    Sight_probe_init(actor + 0x4E0, 7, -0x60);
    *(u8 **)(actor + 0x78) = Big_actor11_body_box;
    life = Big_actor_param_tbl[actor[2]][8];
    *(s16 *)(actor + 0xB2) = 0;
    actor[0x74] = 0;
    *(s32 *)(actor + 0x4F0) = 0;
    *(s32 *)(actor + 0x4F4) = 0;
    *(s32 *)(actor + 0x500) = 0;
    *(s32 *)(actor + 0x504) = 0;
    *(s32 *)(actor + 0x510) = 0;
    life <<= 4;
    *(s16 *)(actor + 0xB0) = life;
    *(s16 *)(actor + 0x6E) = life;
    Obj_anim_set(actor, 3, 0);
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
}

#include "stage_prev_pose.h"
extern void (*Big_actor11_act_tbl[])(u8 *);
void Big_actor11_damage_take(u8 *actor);
void Big_actor11_hit_sphere_add(u8 *);

/* Mode 1: keeps the last pose, takes damage, looks for the player (byte 0xC set; with it
 * clear the player counts as seen), runs the action, then the map test, the body's hit
 * sphere and the shadow. */
void Big_actor11_play(u8 *actor) {
    u8 *probe = actor + 0x4E0;

    *(PrevSVec *)(actor + 0x2C) = *(PrevSVec *)(actor + 0x14);
    *(PrevVec *)(actor + 0x34) = *(PrevVec *)(actor + 0x1C);
    *(PrevSVec *)(actor + 0x5C) = *(PrevSVec *)(actor + 0x54);
    actor[0xAD] = actor[0xAC];
    actor[0x75] = actor[0x74];
    *(s16 *)(actor + 0x15E) = 0x4210;
    Big_actor11_damage_take(actor);
    if (*(s8 *)(actor + 0xC) == 0) {
        *(s32 *)(actor + 0x4F0) = 1;
    } else {
        *(s32 *)(actor + 0x4F0) = Sight_probe_check(probe, (UpdateActor *)actor);
    }
    Big_actor11_act_tbl[actor[9]](actor);
    if (actor[8] != 2) {
        Big_actor11_map_move((UpdateActor *)actor);
        Big_actor11_hit_sphere_add(actor);
        if (actor[0] & 2) {
            Shadow_queue_obj((UpdateActor *)actor, 0x118, 0x200, 0);
        }
    }
}

extern u8 **Big_actor_param_tbl;

/* Takes the life of a hit while byte 0xD is set; action 6 only rings. When life runs out,
 * or the damage piled up (falls 1 every 4 frames) reaches 16 times the kind's table byte 9,
 * it is thrown back into action 6. */
void Big_actor11_damage_take(u8 *actor) {
    u8 *work = actor + 0x4E0;
    s32 damage;
    s32 knocked;
    s32 heading;

    if (*(s8 *)(actor + 0xD) != 0) {
        if (!(*(u16 *)0x1F800002 & 3) && *(s16 *)(actor + 0xB2) != 0) {
            *(s16 *)(actor + 0xB2) -= 1;
        }
        damage = *(s32 *)(work + 0x20) & 0xFFFFFF;
        if (damage != 0) {
            knocked = 0;
            if (actor[9] == 6) {
                Sound_call2(0xA3, actor + 0x14);
            } else {
                *(u16 *)(actor + 0x6E) -= damage;
                *(u16 *)(actor + 0xB2) += damage;
                Sound_call2(0xA0, actor + 0x14);
                *(s16 *)(actor + 0x15E) = 0x7FFF;
                if (*(s16 *)(actor + 0x6E) <= 0) {
                    *(s16 *)(actor + 0x6E) = 0;
                    knocked = 1;
                } else if (*(s16 *)(actor + 0xB2) >= Big_actor_param_tbl[actor[2]][9] * 16) {
                    knocked = 1;
                }
                if (knocked) {
                    Obj_anim_set(actor, 0xB, 0);
                    *(s16 *)(actor + 0xB2) = 0;
                    *(s32 *)(work + 0x30) = 0;
                    heading = Hit_side_calc(actor + 0x14, work + 0x28, *(s16 *)(actor + 0x56), 0);
                    if (heading & 0xFFFF0000) {
                        *(s16 *)(actor + 0x56) = heading;
                    } else {
                        *(s16 *)(actor + 0x56) = (heading + 0x800) & 0xFFF;
                    }
                    *(s16 *)(actor + 0x44) = -0x400;
                    *(s16 *)(actor + 0x46) = -0x100;
                    *(s16 *)(actor + 0x4E) = 0x40;
                    actor[0x74] = 1;
                    Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
                    actor[9] = 6;
                    actor[0xA] = 0;
                    *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
                }
            }
        }
    }
}

/* While byte 0xD is set, adds a hit sphere of radius 0x80 just above the actor; its attack
 * word is the one at 0x510 (set by the charge) with 0x4080000. */
void Big_actor11_hit_sphere_add(u8 *actor) {
    typedef struct { s16 x, y, z, pad; } SVec_80100FA4;

    if (*(s8 *)(actor + 0xD) != 0) {
        *(s32 *)(actor + 0x500) = 0;
        *(SVec_80100FA4 *)(actor + 0x4F8) = *(SVec_80100FA4 *)(actor + 0x14);
        *(u16 *)(actor + 0x4FA) -= 0x80;
        ((void (*)(void *, s32, s32, s32, s32, s32 *, s32, s32, s32))Hit_sphere_add)(
            actor + 0x4F8, 0x80, 0, 0x8000, actor[1], (s32 *)(actor + 0x500),
            *(s32 *)(actor + 0x510) | 0x4080000, 0x800000, 0);
    }
}

/* Map test of a frame: notes a wall hit, and on the ground puts the actor on the floor. If
 * the floor height changed and it was not in the air last frame, it steps back instead. */
void Big_actor11_map_move(UpdateActor *actor) {
    u8 *state = (u8 *)actor + 0x4E0;
    s32 floor_y;

    M2C_FIELD(actor, s32 *, 0x4F4) = 0;
    if (Obj_map_collide(actor) & 0xF00) {
        M2C_FIELD(actor, s32 *, 0x4F4) |= 1;
    }
    if ((s8)actor->x74 == 0) {
        floor_y = Obj_ground_height_get((u8 *)actor);
        if (floor_y != actor->prevPos.y) {
            if ((s8)actor->pad75[0] == 0) {
                actor->pos = actor->prevPos;
                actor->fixed = actor->prevFixed;
                M2C_FIELD(actor, s32 *, 0x4F4) |= 4;
            }
        } else {
            actor->pos.y = floor_y;
            actor->prevFixed.y = floor_y << 16;
        }
        M2C_FIELD(state, s32 *, 0x14) |= 2;
    }
}

void Big_actor11_act_wait_watch(u8 *work);
void Big_actor11_act_wait_end(u8 *work);

/* Runs one routine while the object's step (byte 0xA) is 0 and another one after it. */
void Big_actor11_act_wait(u8 *work) {
    if (work[0xA] == 0) {
        Big_actor11_act_wait_watch(work);
    } else {
        Big_actor11_act_wait_end(work);
    }
}

/* Wait, step 0: stands until the player is seen (byte 0xD set) or it has lost life, then
 * plays animation 4. */
void Big_actor11_act_wait_watch(u8 *actor) {
    s32 wake;

    wake = 0;
    if (M2C_FIELD(actor, s8 *, 0xD) != 0) {
        wake = M2C_FIELD(actor, s32 *, 0x4F0) != 0;
    }
    if (M2C_FIELD(actor, s16 *, 0x6E) != M2C_FIELD(actor, s16 *, 0xB0)) {
        wake = 1;
    }
    if (wake != 0) {
        Obj_anim_set(actor, 4, 0);
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
        return;
    }
    Obj_anim_step((UpdateActor *) actor);
}

M2C_UNK Big_actor11_chase_start_ready();

/* Plays the animation to its end (byte 0xA7), then starts the chase. */
void Big_actor11_act_wait_end(u8 *actor) {
    if (M2C_FIELD(actor, s8 *, 0xA7) != 0) {
        Big_actor11_chase_start_ready();
        return;
    }
    Obj_anim_step((UpdateActor *) actor);
}

void Big_actor11_act_chase_anim_wait(u8 *work);
void Big_actor11_act_chase_run(u8 *work);

/* Runs one routine while the object's step (byte 0xA) is 0 and another one after it. */
void Big_actor11_act_chase(u8 *work) {
    if (work[0xA] == 0) {
        Big_actor11_act_chase_anim_wait(work);
    } else {
        Big_actor11_act_chase_run(work);
    }
}

/* Chase, step 0: keeps moving to the end of the animation, then plays animation 2. */
void Big_actor11_act_chase_anim_wait(u8 *actor) {
    if (M2C_FIELD(actor, s8 *, 0xA7) != 0) {
        Obj_anim_set(actor, 2, 0);
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
        return;
    }
    Obj_anim_step((UpdateActor *) actor);
    Obj_move_by_heading(actor, (s32) M2C_FIELD(actor, s16 *, 0x44), (s32) M2C_FIELD(actor, s16 *, 0x46), (s32) M2C_FIELD(actor, s16 *, 0x48));
}

void Big_actor11_walk_start(u8 *);
void Big_actor11_charge_start(u8 *);
void Big_actor11_anim_change(UpdateActor *arg0, s32 arg1);

#define W4S32(o) (*(s32 *)(state + (o)))
/* Chase, step 1: turns toward the player and runs. When the wait at 0x516 is over, it has
 * been on screen 30 frames, is within 800 and has the player ahead, it shoots (7 in 16) or
 * charges. Every 60 frames or so, with the player not seen, it slows to a walk. */
void Big_actor11_act_chase_run(u8 *actor) {
    u8 *player = (u8 *)&Player_work;
    u8 *state = actor + 0x4E0;
    s32 seen;
    u16 heading;
    u16 last_heading;
    s16 delta;
    s16 turned;

    *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), 0x20)) & 0xFFF;
    seen = Vec_facing_check_fixed(actor + 0x1C, *(s16 *)(actor + 0x56), 0x400, player + 0x1C, Player_heading, 0x800);
    if (actor[6] & 0x80) {
        if (*(u16 *)(actor + 0x518) < 0x1E) {
            (*(u16 *)(actor + 0x518))++;
        }
    } else {
        *(u16 *)(actor + 0x518) = 0;
    }
    if (*(u16 *)(state + 0x36) != 0) {
        (*(u16 *)(state + 0x36))--;
    } else if (*(u16 *)(state + 0x38) >= 0x1E && *(u32 *)(actor + 0x80) <= 0x9C400 && seen) {
        if ((rand() & 0xF) < 7) {
            Big_actor11_shoot_start(actor);
        } else {
            Big_actor11_charge_start(actor);
        }
        return;
    }
    if (--*(u16 *)(state + 0x34) == 0) {
        if (*(s32 *)(state + 0x10) == 0) {
            Big_actor11_walk_start(actor);
            Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
            return;
        }
        *(u16 *)(state + 0x34) = 0x3C;
    }
    heading = *(u16 *)(actor + 0x56);
    last_heading = *(u16 *)(actor + 0x5E);
    delta = heading - last_heading;
    turned = delta;
    if (delta < 0) {
        turned = -delta;
    }
    if (turned < 0x11) {
        Big_actor11_anim_change((UpdateActor *)actor, 2);
    } else if ((s16)heading > (s16)last_heading) {
        Big_actor11_anim_change((UpdateActor *)actor, 7);
    } else {
        Big_actor11_anim_change((UpdateActor *)actor, 8);
    }
    Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
    if (actor[0xA4] == 2) {
        Sound_call2(0x1B8, actor + 0x14);
    }
}

void Big_actor11_shoot_start(void *);
extern s32 Player_pos;

/* Action 2: walks, turning toward the player. When the player is seen and it is on screen,
 * it shoots or starts the chase again, half and half. */
void Big_actor11_act_walk(u8 *actor) {
    s32 footfall;

    *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, &Player_pos, *(s16 *)(actor + 0x56), 0x40)) & 0xFFF;
    if (*(s32 *)(actor + 0x4F0) != 0 && (actor[6] & 0x80)) {
        if (rand() & 1) {
            Big_actor11_shoot_start(actor);
        } else {
            Big_actor11_chase_start_ready(actor);
            Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
        }
    } else {
        Obj_anim_step((UpdateActor *)actor);
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
        footfall = actor[0xA4] == 5;
        if (actor[0xA4] == 0x13) {
            footfall = 1;
        }
        if (footfall) {
            Sound_call2(0x1B7, actor + 0x14);
        }
    }
}

/* Does nothing. */
void Big_actor11_act3(void) {
}

void Big_actor11_act_shoot_end(u8 *);
void Big_actor11_act_shoot_back();

#include "stage_spawn_pos.h"

/* Action 4: backs off while aiming, then makes shot 0x05 at the point at 0x188 and plays
 * the animation out before chasing. */
void Big_actor11_act_shoot(u8 *actor) {
    u8 *shot;

    switch (actor[0xA]) {
    case 0:
        Big_actor11_act_shoot_back();
        break;
    case 1:
        shot = Shot_alloc();
        if (shot != 0) {
            shot[0] = 1;
            shot[2] = 5;
            shot[3] = 0;
            shot[0xF] = actor[1];
            *(SpawnPos16 *)(shot + 0x14) = *(SpawnPos16 *)(actor + 0x188);
            *(s32 *)(shot + 0x1C) = *(s16 *)(shot + 0x14) << 16;
            *(s32 *)(shot + 0x20) = *(s16 *)(shot + 0x16) << 16;
            *(s32 *)(shot + 0x24) = *(s16 *)(shot + 0x18) << 16;
        }
        Sound_call2(0x1BA, actor + 0x14);
        actor[0xA]++;
        break;
    case 2:
    default:
        Big_actor11_act_shoot_end(actor);
        break;
    }
}

/* Shoot, step 0: turns toward the player and moves back from step 3 to step 0xB of the animation, until the
 * animation ends and animation 5 starts. */
void Big_actor11_act_shoot_back(u8 *actor) {
    *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, &Player_pos, *(s16 *)(actor + 0x56), 0x80)) & 0xFFF;
    if (*(s8 *)(actor + 0xA7)) {
        Obj_anim_set(actor, 5, 0);
        actor[0xA]++;
    } else {
        if (actor[0xA4] == 3) {
            *(s16 *)(actor + 0x44) = -0x600;
        }
        if (actor[0xA4] == 9) {
            *(s16 *)(actor + 0x44) = -0x400;
        }
        if (actor[0xA4] == 0xB) {
            *(s16 *)(actor + 0x44) = 0;
        }
        Obj_anim_step((UpdateActor *)actor);
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
    }
}

M2C_UNK Big_actor11_chase_start_ready();

/* Plays the animation to its end (byte 0xA7), then starts the chase. */
void Big_actor11_act_shoot_end(u8 *actor) {
    if (M2C_FIELD(actor, s8 *, 0xA7) != 0) {
        Big_actor11_chase_start_ready();
        return;
    }
    Obj_anim_step((UpdateActor *) actor);
}

void Big_actor11_act_charge_run(u8 *work);
void Big_actor11_act_charge_turn(u8 *work);

/* Runs one routine while the object's step (byte 0xA) is 0 and another one after it. */
void Big_actor11_act_charge(u8 *work) {
    if (work[0xA] == 0) {
        Big_actor11_act_charge_run(work);
    } else {
        Big_actor11_act_charge_turn(work);
    }
}

/* Charge, step 0: runs on to the end of the animation, then drops the charge's attack and
 * picks a turn of 0x20 to one side at random. */
void Big_actor11_act_charge_run(u8 *actor) {
    if (M2C_FIELD(actor, s8 *, 0xA7) != 0) {
        Obj_anim_set(actor, 0xA, 0);
        M2C_FIELD(actor, s32 *, 0x510) = 0;
        if (rand() & 1) {
            M2C_FIELD(actor, s16 *, 0x51A) = 0x20;
        } else {
            M2C_FIELD(actor, s16 *, 0x51A) = -0x20;
        }
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
        return;
    }
    Obj_anim_step((UpdateActor *) actor);
    Obj_move_by_heading(actor, (s32) M2C_FIELD(actor, s16 *, 0x44), (s32) M2C_FIELD(actor, s16 *, 0x46), (s32) M2C_FIELD(actor, s16 *, 0x48));
}

M2C_UNK Big_actor11_chase_start();

/* Charge, step 1: turns by the picked amount until the animation ends, then chases again. */
void Big_actor11_act_charge_turn(u8 *actor) {
    if (M2C_FIELD(actor, s8 *, 0xA7) != 0) {
        Big_actor11_chase_start();
        return;
    }
    M2C_FIELD(actor, u16 *, 0x56) = (u16) ((M2C_FIELD(actor, u16 *, 0x56) + M2C_FIELD(actor, u16 *, 0x51A)) & 0xFFF);
    Obj_anim_step((UpdateActor *) actor);
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Big_actor11_act_hurt(u8 *work) {
    D_80132B08[work[0xa]](work);
}

/* Knocked back, step 0: flies until it is down (byte 0x74 clear). Then, with no life left,
 * it blasts, throws out its pickups and goes to mode 2; else it plays animation 0xC. */
void Big_actor11_act_hurt_fall(u8 *actor) {
    u8 *effect;

    if (*(s8 *)(actor + 0x74) == 0) {
        Sound_call2(0x1BC, actor + 0x14);
        if (*(s16 *)(actor + 0x6E) == 0) {
            effect = (u8 *)Effect_alloc();
            if (effect != NULL) {
                effect[0] = 5;
                effect[2] = 0x80;
                effect[3] = 0;
                *(ActorVector *)(effect + 0x38) = *(ActorVector *)(actor + 0x14);
            }
            Obj_drops_spawn(actor, actor + 0x14);
            actor[8] = 2;
            actor[9] = 0;
            actor[0xA] = 0;
        } else {
            Obj_anim_set(actor, 0xC, 0);
            actor[0xA]++;
        }
    } else {
        *(s8 *)(actor + 0x74) = 1;
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
        *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
        Obj_anim_step((UpdateActor *)actor);
    }
}

/* Knocked back, step 1: waits for the end of the animation (byte 0xA7), then plays animation 0xD. */
void Big_actor11_act_hurt_down(UpdateActor *actor) {
    if (actor->seqCode != 0) {
        Obj_anim_set(actor, 0xD, 0);
        actor->padA[0] += 1;
        return;
    }
    Obj_anim_step(actor);
}

/* Knocked back, step 2: at the end of the animation (byte 0xA7) turns 0x400 and starts the chase. */
void Big_actor11_act_hurt_rise(UpdateActor *actor) {
    if (actor->seqCode != 0) {
        actor->rot.y -= 0x400;
        Big_actor11_chase_start_ready();
        return;
    }
    Obj_anim_step(actor);
}

/* Advances the animation. If last frame's animation is not the one asked for, starts that
 * one at the current frame and adds one to the step. */
void Big_actor11_anim_change(UpdateActor *actor, s32 anim) {
    if (actor->prevAction != anim) {
        Obj_anim_set(actor, anim, (s32) actor->seq0);
        actor->padA[0] += 1;
        return;
    }
    Obj_anim_step(actor);
}

/* Starts the chase (action 1): animation 0xF, speed 0x200. */
s32 Big_actor11_chase_start(actor)
    u8 *actor;
{
    Obj_anim_set(actor, 0xF, 0);
    *(s16 *)(actor + 0x514) = 0x3C;
    *(s16 *)(actor + 0x44) = 0x200;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x4E) = 0;
    actor[9] = 1;
    actor[0xA] = 0;
}

s32 Big_actor11_chase_start();

/* Clears the wait before the next attack and starts the chase. */
s32 Big_actor11_chase_start_ready(void *actor) {
    M2C_FIELD(actor, s16 *, 0x516) = 0;
    return Big_actor11_chase_start();
}

/* Starts the walk (action 2): animation 1, speed 0x100. */
void Big_actor11_walk_start(u8 *actor) {
    Obj_anim_set(actor, 1, 0);
    *(s16 *)(actor + 0x514) = 0x78;
    *(s16 *)(actor + 0x44) = 0x100;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x4E) = 0;
    actor[9] = 2;
    actor[0xA] = 0;
}

/* Starts the shooting action (4): animation 6, standing still. */
void Big_actor11_shoot_start(void *actor) {
    Obj_anim_set(actor, 6, 0);
    M2C_FIELD(actor, s16 *, 0x44) = 0;
    M2C_FIELD(actor, s16 *, 0x46) = 0;
    M2C_FIELD(actor, s16 *, 0x4E) = 0;
    M2C_FIELD(actor, s8 *, 9) = 4;
    M2C_FIELD(actor, s8 *, 0xA) = 0;
}

/* Starts the charge (action 5): animation 9, speed 0x400, the attack word from the kind's
 * table byte 0xA, and 60 frames before the next attack. */
void Big_actor11_charge_start(u8 *actor) {
    Obj_anim_set(actor, 9, 0);
    *(s32 *)(actor + 0x510) = ((u8 **)Big_actor_param_tbl)[actor[2]][0xA] | 0x1000000;
    *(s16 *)(actor + 0x516) = 0x3C;
    *(s16 *)(actor + 0x44) = 0x400;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x4E) = 0;
    Sound_call2(0x1B9, actor + 0x14);
    actor[9] = 5;
    actor[0xA] = 0;
}

M2C_UNK Big_actor_free();

/* Mode 2: gives the slot back with Big_actor_free. That is right for a big actor only: for a record of the
   smaller actor pool it clears the in-use byte but marks no slot, so the slot stays taken until the whole pool
   is freed or cleared. */
void Big_actor11_free(void) {
    Big_actor_free();
}

extern s32 D_80132B2C[];

/* Starts face script `index` on the first of two face tracks: script pointer, entry and wait count. */
s32 Big_actor13_face_a_set(s32 trackAddr, s32 index) {
    u8 *track = (u8 *)trackAddr;

    track[8] = 0;
    *(s32 *)(track) = D_80132B2C[index];
    track[9] = 0;
}

extern s32 D_80132BAC[];

/* Starts face script `index` on the second of two face tracks: script pointer, entry and wait count. */
s32 Big_actor13_face_b_set(s32 trackAddr, s32 index) {
    u8 *track = (u8 *)trackAddr;

    track[0xA] = 0;
    *(s32 *)(track + 4) = D_80132BAC[index];
    track[0xB] = 0;
}

/* Steps the actor's two face tracks. Each list is pairs of picture and wait: 0x7F starts the list again and
   0x7E holds. A picture that comes up is copied onto its part of the model. */
void Big_actor13_face_step(u8 *actor, u8 *face) {
    s8 wait0;
    s8 wait1;

    wait0 = M2C_FIELD(face, s8 *, 0x9);
    if (wait0 == 0) {
        if (M2C_FIELD(face, s8 * *, 0x0)[M2C_FIELD(face, s8 *, 0x8)] != 0x7E) {
            if (M2C_FIELD(face, s8 * *, 0x0)[M2C_FIELD(face, s8 *, 0x8)] == 0x7F) {
                M2C_FIELD(face, s8 *, 0x8) = 0;
            }
            Model_part_uv_copy(M2C_FIELD(actor, void * *, 0x88), 0xe000d, Uv_cell_offset(M2C_FIELD(face, s8 * *, 0x0)[M2C_FIELD(face, s8 *, 0x8)], 0x3E, 0x3A, 4));
            M2C_FIELD(face, s8 *, 0x9) = M2C_FIELD(face, u8 * *, 0x0)[M2C_FIELD(face, s8 *, 0x8) + 1];
            M2C_FIELD(face, s8 *, 0x8) += 2;
        }
    } else {
        M2C_FIELD(face, s8 *, 0x9) = wait0 - 1;
    }
    wait1 = M2C_FIELD(face, s8 *, 0xB);
    if (wait1 == 0) {
        if (M2C_FIELD(face, s8 * *, 0x4)[M2C_FIELD(face, s8 *, 0xA)] != 0x7E) {
            if (M2C_FIELD(face, s8 * *, 0x4)[M2C_FIELD(face, s8 *, 0xA)] == 0x7F) {
                M2C_FIELD(face, s8 *, 0xA) = 0;
            }
            Model_part_uv_copy(M2C_FIELD(actor, void * *, 0x88), 0x10000f, Uv_cell_offset(M2C_FIELD(face, s8 * *, 0x4)[M2C_FIELD(face, s8 *, 0xA)], 0x3E, 0x3A, 4));
            M2C_FIELD(face, s8 *, 0xB) = M2C_FIELD(face, u8 * *, 0x4)[M2C_FIELD(face, s8 *, 0xA) + 1];
            M2C_FIELD(face, s8 *, 0xA) += 2;
        }
    } else {
        M2C_FIELD(face, s8 *, 0xB) = wait1 - 1;
    }
}

/* The set-up both variants share: loads model 0, sets scale 0x200 on each axis and the normal colour, and
   gives the actor no body box. */
void Big_actor13_common_init(void *actor) {
    M2C_FIELD(actor, u8 *, 0) = (u8) (M2C_FIELD(actor, u8 *, 0) | 2);
    Obj_model_set((s32) actor, 0);
    M2C_FIELD(actor, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(actor, s32 *, 0x15C) = 0x200;
    M2C_FIELD(actor, s16 *, 0x15E) = 0x4210;
    M2C_FIELD(actor, s32 *, 0x78) = 0;
}

/* Mode 0 of variant 0: the shared set-up, then on to mode 1 and one frame of it at once. */
void Big_actor13_v0_init(u8 *actor, s32 face) {
    ((void (*)(u8 *, s32))Big_actor13_common_init)(actor, face);
    actor[8]++;
    Big_actor13_v0_play(actor, face);
}

M2C_UNK Big_actor13_face_a_set(M2C_UNK, M2C_UNK);
M2C_UNK Big_actor13_face_b_set(M2C_UNK, M2C_UNK);

/* Variant 0, scene part 0: once, starts list 0 on both face tracks and animation 0x11. */
void Big_actor13_v0_part0(void *actor, M2C_UNK face) {
    if (M2C_FIELD(actor, u8 *, 9) == 0) {
        Big_actor13_face_a_set(face, 0);
        Big_actor13_face_b_set(face, 0);
        Obj_anim_set(actor, 0x11, 0);
        M2C_FIELD(actor, u8 *, 9) = (u8) (M2C_FIELD(actor, u8 *, 9) + 1);
    }
}

RODATA_FILE(06);
s32 Big_actor13_face_a_set(s32, s32);
s32 Big_actor13_face_b_set(s32, s32);

/* Variant 0, scene part 1: starts animation 0x11, steps it once and holds it at step 2. When something else moves
   the step on to 3 it changes both face lists and animates, until the step is moved on again to 5. */
void Big_actor13_v0_part1(UpdateActor *actor, s32 face) {
    switch (actor->step) {
    case 0:
        Obj_anim_set(actor, 0x11, 0);
        actor->step++;
        break;
    case 1:
        Obj_anim_step(actor);
        actor->step++;
        break;
    case 3:
        Big_actor13_face_b_set(face, 9);
        Big_actor13_face_a_set(face, 5);
        actor->step++;
        /* fall through */
    case 4:
        Obj_anim_step(actor);
        break;
    case 2:
    case 5:
        break;
    }
}

/* Variant 0, scene part 2: plays animation 0x12, then 0x13 with heading 0 once something else writes step 2.
   Changes the second face list at frames 0x32 and 0x78 of the cue. */
void Big_actor13_v0_part2(u8 *actor, u8 *face) {
    switch (actor[9]) {
    case 0:
        Big_actor13_face_b_set((s32)face, 1);
        Big_actor13_face_a_set((s32)face, 1);
        Obj_anim_set(actor, 0x12, 0);
        actor[9]++;
        break;
    case 1:
    case 3:
        Obj_anim_step((UpdateActor *)actor);
        break;
    case 2:
        *(s16 *)(actor + 0x56) = 0;
        Obj_anim_set(actor, 0x13, 0);
        actor[9]++;
        break;
    }
    switch (Scene_cue_time) {
    case 0x32:
        Big_actor13_face_b_set((s32)face, 4);
        break;
    case 0x78:
        Big_actor13_face_b_set((s32)face, 1);
        break;
    }
}

/* Variant 0, scene part 4: plays animation 0x14, then 0 once something else writes step 2. Sets both face
   lists when the cue starts and the second again at frame 0x96. */
void Big_actor13_v0_part4(u8 *actor, u8 *face) {
    switch (actor[9]) {
    case 0:
        Obj_anim_set(actor, 0x14, 0);
        actor[9]++;
        break;
    case 1:
    case 3:
        Obj_anim_step((UpdateActor *)actor);
        break;
    case 2:
        Obj_anim_set(actor, 0, 0);
        actor[9]++;
        break;
    }
    switch (Scene_cue_time) {
    case 0:
        Big_actor13_face_a_set((s32)face, 2);
        Big_actor13_face_b_set((s32)face, 5);
        break;
    case 0x96:
        Big_actor13_face_b_set((s32)face, 2);
        break;
    }
}

/* Variant 0, scene part 5: animates on and changes its face lists at set frames of the cue. */
void Big_actor13_v0_part5(u8 *actor, u8 *face) {
    Obj_anim_step((UpdateActor *)actor);
    switch (Scene_cue_time) {
    case 0:
        Big_actor13_face_a_set((s32)face, 1);
        Big_actor13_face_b_set((s32)face, 4);
        break;
    case 0x78:
        Big_actor13_face_b_set((s32)face, 1);
        break;
    case 0x82:
        Big_actor13_face_b_set((s32)face, 4);
        break;
    case 0xBE:
        Big_actor13_face_b_set((s32)face, 1);
        break;
    }
}

/* Variant 0, scene part 14: animates on and changes its face lists at set frames of the cue. */
void Big_actor13_v0_part14(u8 *actor, u8 *face) {
    Obj_anim_step((UpdateActor *)actor);
    switch (Scene_cue_time) {
    case 0:
        Big_actor13_face_a_set((s32)face, 1);
        Big_actor13_face_b_set((s32)face, 1);
        break;
    case 0x28:
        Big_actor13_face_b_set((s32)face, 4);
        break;
    case 0x6E:
        Big_actor13_face_b_set((s32)face, 1);
        break;
    case 0x78:
        Big_actor13_face_b_set((s32)face, 4);
        break;
    case 0xE6:
        Big_actor13_face_b_set((s32)face, 1);
        break;
    case 0x104:
        Big_actor13_face_b_set((s32)face, 4);
        break;
    case 0x17C:
        Big_actor13_face_b_set((s32)face, 1);
        break;
    }
}

/* Only steps the object's animation. */
void Big_actor13_v0_part15(void *arg0) {
    Obj_anim_step(arg0);
}

/* Variant 0, scene part 16: plays animation 0x15 until something else moves the step on to 2, and changes its
   face lists at set frames of the cue. */
void Big_actor13_v0_part16(u8 *actor, u8 *face) {
    switch (actor[9]) {
    case 0:
        Obj_anim_set(actor, 0x15, 0);
        actor[9]++;
        break;
    case 1:
        Obj_anim_step((UpdateActor *)actor);
        break;
    case 2:
        break;
    }
    switch (Scene_cue_time) {
    case 0:
        Big_actor13_face_a_set((s32)face, 3);
        Big_actor13_face_b_set((s32)face, 3);
        break;
    case 0x14:
        Big_actor13_face_b_set((s32)face, 6);
        break;
    case 0x28:
        Big_actor13_face_b_set((s32)face, 3);
        break;
    case 0x3C:
        Big_actor13_face_b_set((s32)face, 6);
        break;
    case 0x91:
        Big_actor13_face_b_set((s32)face, 3);
        break;
    }
}

extern void (*Big_actor13_v0_part_tbl[])(UpdateActor *, u8 *);

/* Mode 1 of variant 0: picks a routine by the part the scene's cue has reached. For a part that has one, keeps
   the last pose, runs it, steps the face and queues the shadow; for the others it does nothing. */
void Big_actor13_v0_play(UpdateActor *actor, u8 *face) {
    if (Big_actor13_v0_part_tbl[Scene_part[0]] != 0) {
        actor->prevPos = actor->pos;
        actor->prevFixed = actor->fixed;
        actor->prevRot = actor->rot;
        Big_actor13_v0_part_tbl[Scene_part[0]](actor, face);
        Big_actor13_face_step((u8 *)actor, face);
        Shadow_queue_obj(actor, 0x64, 0x200, 0);
    }
}

extern s32 (*Big_actor13_v0_mode_tbl[])();

/* Variant 0: runs the routine of its mode on the actor and its face record at 0x4E0. */
void Big_actor13_v0_run(u8 *actor) {
    Big_actor13_v0_mode_tbl[actor[8]](actor, actor + 0x4e0);
}

/* Mode 0 of variant 1: the shared set-up, its first two face lists and animation 0x16, then mode 1. */
void Big_actor13_v1_init(u8 *actor, M2C_UNK face) {
    ((void (*)(u8 *, M2C_UNK))Big_actor13_common_init)(actor, face);
    Big_actor13_face_a_set(face, 4);
    Big_actor13_face_b_set(face, 7);
    Obj_anim_set(actor, 0x16, 0);
    actor[8]++;
}

M2C_UNK Big_actor13_face_b_set(M2C_UNK, M2C_UNK);
extern u8 Scene_step;
extern u8 D_800C4C4E;

/* Mode 1 of variant 1: animates. While the scene's step is 1 it changes the second face list at set frames of
   the cue, and at frame 0xE6 adds 1 to the byte at 6 of the scene record. */
void Big_actor13_v1_play(UpdateActor *actor, M2C_UNK face) {
    if (Scene_step == 1) {
        switch (Scene_cue_time) {                       /* irregular */
        case 0x73:
        case 0x46:
            Big_actor13_face_b_set(face, 8);
            break;
        case 0xAF:
        case 0x64:
            Big_actor13_face_b_set(face, 7);
            break;
        case 0xE6:
            D_800C4C4E += 1;
            break;
        }
    }
    Obj_anim_step(actor);
}

extern void (*Big_actor13_v1_mode_tbl[])(u8 *, u8 *);

/* Variant 1: runs the routine of its mode, then steps its two face tracks. */
void Big_actor13_v1_run(u8 *actor, u8 *face) {
    Big_actor13_v1_mode_tbl[actor[8]](actor, actor + 0x4E0);
    Big_actor13_face_step(actor, face);
}

extern s32 (*Big_actor13_variant_tbl[])();

/* Entry of routine 0: the variant (byte 3) picks which of the two scene actors runs. */
void Big_actor13_main(u8 *actor) {
    Big_actor13_variant_tbl[actor[3]](actor, actor + 0x4e0);
}

extern void (*Big_actor13_r1_mode_tbl[])(UpdateActor *, void *, u8 *);
void Big_actor13_r1_face_step(u8 *, FaceAnim *);
/* Frame of the routine 1 actor: keeps the last pose, runs the routine of its mode, steps its two face tracks,
   then starts its animation from the face record's start frame if the number changed and else steps it. */
void Big_actor13_r1_main(UpdateActor *actor) {
    u8 *face;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    face = (u8 *) actor + 0x4E0;
    Big_actor13_r1_mode_tbl[actor->routine](actor, Scene_work, face);
    Big_actor13_r1_face_step((u8 *) actor, (FaceAnim *) face);
    if (actor->action != actor->prevAction) {
        Obj_anim_set(actor, actor->action, *(s16 *) ((u8 *) actor + 0x4E2));
    } else {
        Obj_anim_step(actor);
    }
    if (face[0x12] != 0) {
        Shadow_queue_obj(actor, 0x80, 0x200, 0);
    }
}

/* Mode 0: model, scale, no body box and the first face lists. Variant 0 starts almost black, with no shadow,
   and goes to mode 1 to play the scene; any other starts normally coloured with a shadow and goes to mode 2,
   which does nothing. */
void Big_actor13_r1_init(u8 *actor, s32 unused, u8 *face) {
    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s32 *)(actor + 0x78) = 0;
    actor[0xAD] = 0xFF;
    *(s16 *)(face + 0) = 0;
    *(s16 *)(face + 2) = 0;
    Big_actor13_r1_face_a_set(actor, face, 0);
    Big_actor13_r1_face_b_set(actor, face, 0);
    if (actor[3] == 0) {
        *(u16 *)(actor + 0x15E) = 0x421;
        actor[0xAC] = 1;
        face[0x12] = 0;
        actor[8] = 1;
    } else {
        *(u16 *)(actor + 0x15E) = 0x4210;
        actor[0xAC] = 0;
        face[0x12] = 1;
        actor[8] = 2;
    }
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
}

/* The actor's part in a scene, one step after another: waits for a part of the scene (the field this code
   calls cut) and a frame of its cue, then changes its animation, heading and face lists. Step 1 fades it in
   from dark. Writing 0xFF as the previous animation holds the start frame. */
void Big_actor13_r1_play(SceneCast *actor, SceneClock *scene, SceneFace *face) {
    void Big_actor13_r1_face_a_set();
    void Big_actor13_r1_face_b_set();
#define LIST_A(n) Big_actor13_r1_face_a_set(actor, face, n)
#define LIST_B(n) Big_actor13_r1_face_b_set(actor, face, n)

    switch (actor->step) {
    case 0:
        actor->prevAction = 0xFF;
        if (scene->cut == 6 && scene->frame == 0x3C) {
            actor->step++;
        }
        break;
    case 1:
        actor->prevAction = 0xFF;
        face->timer++;
        actor->color = ((face->timer >> 3) + 1) * 0x421;
        if (actor->color == 0x4210) {
            face->timer = 0;
            actor->step++;
        }
        break;
    case 2:
        actor->prevAction = 0xFF;
        if (scene->cut == 8 && scene->frame == 0x1E) {
            LIST_A(8);
        } else if (scene->cut == 0xA && scene->frame == 0xA) {
            LIST_A(9);
            LIST_B(9);
            actor->step++;
        }
        break;
    case 3:
        if (scene->cut == 0xB && scene->frame == 0x1E) {
            actor->action = 2;
            face->startFrame = 0;
            actor->step++;
        }
        break;
    case 4:
        if (scene->cut == 0xC && scene->frame == 1) {
            face->shadow = 1;
            actor->z -= 0x100;
            actor->fixedZ = actor->z << 16;
        }
        if (actor->hold == -1) {
            actor->action = 3;
            face->startFrame = 0;
            actor->step++;
        }
        break;
    case 5:
        if (scene->cut == 0xD && scene->frame == 1) {
            actor->action = 4;
            face->startFrame = 0;
            actor->step++;
        }
        break;
    case 6:
        if (scene->cut == 0xD) {
            switch (scene->frame) {
            case 0x1E:
                LIST_A(0xA);
                LIST_B(0xA);
                break;
            case 0x69:
                LIST_A(1);
                LIST_B(1);
                break;
            case 0x7D:
                LIST_A(0xA);
                LIST_B(0xA);
                break;
            case 0xC0:
                LIST_A(1);
                LIST_B(1);
                break;
            case 0xD2:
                LIST_A(0xA);
                LIST_B(0xA);
                break;
            case 0xEB:
                LIST_A(1);
                LIST_B(1);
                break;
            case 0x104:
                LIST_A(0xA);
                LIST_B(0xA);
                break;
            case 0x14D:
                LIST_A(1);
                LIST_B(1);
                break;
            case 0x16D:
                LIST_A(3);
                LIST_B(0xB);
                break;
            case 0x17C:
                LIST_B(0xC);
                break;
            case 0x1AE:
                LIST_B(3);
                break;
            }
        } else if (scene->cut == 0xF && scene->frame == 1) {
            LIST_A(4);
            LIST_B(4);
        } else if (scene->cut == 0x10 && scene->frame == 1) {
            LIST_A(3);
            LIST_B(5);
            actor->step++;
        }
        break;
    case 7:
        if (scene->cut == 0x10) {
            switch (scene->frame) {
            case 0xA:
                LIST_B(0xC);
                break;
            case 0x23:
                LIST_B(5);
                break;
            case 0x50:
                LIST_A(5);
                LIST_B(0xC);
                break;
            case 0x64:
                LIST_B(3);
                break;
            case 0x82:
                LIST_A(5);
                LIST_B(0xC);
                break;
            case 0xB4:
                LIST_B(3);
                break;
            case 0xC8:
                LIST_A(6);
                LIST_B(0xC);
                break;
            case 0x122:
                LIST_B(6);
                break;
            case 0x12C:
                actor->action = 5;
                face->startFrame = 0;
                actor->step++;
                break;
            }
        }
        break;
    case 8:
        if (scene->cut == 0x10) {
            if (scene->frame == 0x140) {
                LIST_A(4);
                LIST_B(0xD);
            } else if (scene->frame == 0x168) {
                LIST_B(7);
            }
        } else if (scene->cut == 0x12 && scene->frame == 1) {
            actor->turn = 0x100;
            LIST_A(4);
            LIST_B(4);
            actor->action = 4;
            face->startFrame = 0;
            actor->step++;
        }
        break;
    case 9:
        if (scene->cut == 0x12) {
            switch (scene->frame) {
            case 0x1E:
                LIST_B(0xD);
                break;
            case 0x78:
                actor->action = 6;
                face->startFrame = 0;
                break;
            case 0xDC:
                LIST_B(4);
                break;
            }
        } else if (scene->cut == 0x14 && scene->frame == 1) {
            LIST_A(1);
            LIST_B(1);
            actor->step++;
        }
        break;
    case 10:
        if (scene->cut == 0x14) {
            switch (scene->frame) {
            case 0x14:
                LIST_A(4);
                LIST_B(0xA);
                break;
            case 0x87:
                LIST_A(1);
                LIST_B(1);
                break;
            case 0x9F:
                LIST_A(4);
                LIST_B(0xA);
                break;
            case 0xFE:
                LIST_A(1);
                LIST_B(1);
                break;
            case 0x116:
                LIST_A(4);
                LIST_B(0xA);
                break;
            case 0x1A4:
                LIST_A(1);
                LIST_B(1);
                break;
            case 0x1A9:
                LIST_A(7);
                actor->action = 7;
                face->startFrame = 0;
                break;
            case 0x1AE:
                LIST_B(0xD);
                break;
            case 0x217:
                LIST_B(4);
                break;
            case 0x230:
                LIST_B(0xD);
                break;
            }
        } else if (scene->cut == 0x15 && scene->frame == 1) {
            actor->turn = 0x400;
            actor->action = 4;
            face->startFrame = 0;
            LIST_A(4);
            LIST_B(8);
            actor->step++;
        }
        break;
    case 11:
        if (scene->cut == 0x16) {
            switch (scene->frame) {
            case 0xA:
                LIST_B(0xE);
                break;
            case 0x28:
                LIST_B(8);
                break;
            case 0x3C:
                LIST_B(0xE);
                break;
            case 0x69:
                LIST_B(8);
                break;
            case 0x78:
                LIST_B(0xE);
                break;
            case 0xBE:
                LIST_B(8);
                break;
            case 0xC8:
                LIST_B(0xE);
                break;
            }
        } else if (scene->cut == 0x17 && scene->frame == 1) {
            actor->turn = 0;
            actor->action = 8;
            face->startFrame = 0;
            LIST_A(1);
            LIST_B(1);
            actor->step++;
        }
        break;
    case 12:
        actor->prevAction = 0xFF;
        if (scene->cut == 0x18 && scene->frame == 0xA) {
            actor->step++;
        }
        break;
    case 13:
        if (scene->cut == 0x19 && scene->frame == 1) {
            actor->action = 9;
            face->startFrame = 0;
            actor->step++;
        }
        break;
    case 14:
        actor->prevAction = 0xFF;
        if (scene->cut == 0x1E) {
            switch (scene->frame) {
            case 0x1E:
                LIST_A(0xA);
                LIST_B(0xA);
                break;
            case 0x3C:
                LIST_A(1);
                LIST_B(1);
                break;
            case 0x5A:
                LIST_A(0xA);
                LIST_B(0xA);
                break;
            case 0xDC:
                LIST_A(1);
                LIST_B(1);
                break;
            case 0xFA:
                LIST_A(0xA);
                LIST_B(0xA);
                break;
            case 0x190:
                LIST_A(1);
                LIST_B(1);
                break;
            case 0x19A:
                LIST_A(0xA);
                LIST_B(0xA);
                break;
            case 0x1D6:
                LIST_A(1);
                LIST_B(1);
                break;
            }
        } else if (scene->cut == 0x1F && scene->frame == 0xA) {
            LIST_A(0xA);
            LIST_B(0xA);
            actor->step++;
        }
        break;
    case 15:
        if (scene->cut == 0x1F && scene->frame == 0x14) {
            LIST_A(1);
            LIST_B(1);
        }
        if (actor->frame == 0x27) {
            actor->action = 9;
            face->startFrame = 0x27;
            actor->step++;
        }
        break;
    case 16:
        actor->prevAction = 0xFF;
        if (scene->cut == 0x21 && scene->frame == 1) {
            face->shadow = 0;
            actor->step++;
        }
        break;
    case 17:
        actor->prevAction = 0xFF;
        break;
    }
#undef LIST_A
#undef LIST_B
}

/* Does nothing. */
void Big_actor13_r1_mode2(void) {
}

extern s32 D_80132D38[];

/* Starts script N on the first face track: rewinds it and points it at the list. */
void Big_actor13_r1_face_a_set(s32 unused, s8 *face, s32 index) {
    face[0xE] = 0;
    face[0xC] = 0;
    face[0xD] = -1;
    *(s32 *)(face + 4) = D_80132D38[index];
}

extern s32 D_80132D64[];

/* Starts script N on the second face track: rewinds it and points it at the list. */
void Big_actor13_r1_face_b_set(s32 unused, s8 *face, s32 index) {
    face[0x11] = 0;
    face[0xF] = 0;
    face[0x10] = -1;
    *(s32 *)(face + 8) = D_80132D64[index];
}

/* Steps the two looping face lists, one picture each frame (0x7F starts a list again, 0x7E holds), and copies
   a changed picture onto its part of the model. */
void Big_actor13_r1_face_step(u8 *actor, FaceAnim *face) {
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
        Model_part_uv_copy(*(void **)(actor + 0x88), 0xE000D,
                      Uv_cell_offset(face->track[0].frame, 0x3E, 0x3A, 4));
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
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x10000F,
                      Uv_cell_offset(face->track[1].frame, 0x3E, 0x3A, 4));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

extern s16 D_800B521E;
extern void (*Big_actor13_r2_mode_tbl[])(u8 *);

/* Runs the routine of the mode. On a frame where the player's life is gone and the boss is not already on a
   late line, may play sound 0x1E9 (once, on a random bit). Clears the hit word for the next frame. */
void Big_actor13_r2_main(u8 *actor) {
    u8 *work;

    Big_actor13_r2_mode_tbl[actor[8]](actor);
    work = actor + 0x440;
    if (*(s16 *)(actor + 0x4BA) < 2) {
        if (D_800B521E <= 0) {
            if (!(*(u32 *)(actor + 0x440) & 0x10200)) {
                *(s16 *)(actor + 0x4BA) = 2;
                *(s16 *)(actor + 0x4B8) = 0x3C;
                Sound_call2(0x1E9, actor + 0x14);
            }
            *(u16 *)(actor + 0x440) |= 0x200;
        } else {
            *(u16 *)(actor + 0x440) &= ~0x200;
        }
    }
    *(s32 *)(work + 0x18) = 0;
}

#include "stage_boss_start_80119320.h"

/* Sets the boss up: clears its state, gives joints 5, 6, 0xA and 0xB to four shot objects of kind 0x34 (the
   joints themselves are hidden), sets life and the four life limits (9, 6, 4 and 1 tenths) at which it plays
   a sound, takes a life bar on the screen for it and runs one frame. */
void Big_actor13_r2_init(void *arg) {
    extern s32 D_80139738[];
    extern void Hud_bar_color_alloc();
    extern void Big_actor13_r2_play();
    BossActor_80119320 *actor = arg;
    BossWork_80119320 *work = &actor->work;
    s32 i;
    s32 color;

    actor->flags |= 2;
    ((void (*)(void *, s32))Obj_model_set)(actor, 0);
    actor->unk158 = 0x2000200;
    actor->unk15C = 0x200;
    ((s16 *)&actor->unk15C)[1] = 0;
    color = 0x4210;
    for (i = 15; i >= 0; i--) {
        actor->parts[i].color = color;
    }
    actor->pitch = 0;
    actor->roll = 0;
    actor->unk64 = 0;
    actor->speedX = 0;
    actor->speedZ = 0;
    work->flags = 0x26;
    work->unk4 = 0;
    work->unk8 = 0;
    work->unk18 = 0;
    work->unk1C = 0;
    Sight_probe_init(work->sight, 0, -0x60);
    work->unkC = 0;
    work->unk52 = 0;
    work->unk53 = 0;
    work->unk54 = 0;
    work->unk70 = 0;
    work->unk72 = 0;
    work->unk73 = 0;
    work->unk7A = -1;
    work->unk78 = 0;
    work->unk7E = 0;
    work->unk7C = 0;
    work->unk7D = 0;
    work->unk7F = 0;
    work->shields[0] = (BossShield_80119320 *)Shot_alloc();
    if (work->shields[0]) {
        work->shields[0]->kind = 1;
        work->shields[0]->routine = 0x34;
        work->shields[0]->owner = actor->number;
        work->shields[0]->joint = 5;
        actor->joints[5].hold = -1;
        work->shields[0]->flags |= 0x20;
    }
    work->shields[1] = (BossShield_80119320 *)Shot_alloc();
    if (work->shields[1]) {
        work->shields[1]->kind = 1;
        work->shields[1]->routine = 0x34;
        work->shields[1]->owner = actor->number;
        work->shields[1]->joint = 0xA;
        actor->joints[0xA].hold = -1;
        work->shields[1]->flags |= 0x20;
    }
    work->shields[2] = (BossShield_80119320 *)Shot_alloc();
    if (work->shields[2]) {
        work->shields[2]->kind = 1;
        work->shields[2]->routine = 0x34;
        work->shields[2]->owner = actor->number;
        work->shields[2]->joint = 6;
        actor->joints[6].hold = -1;
        work->shields[2]->flags |= 0x20;
    }
    work->shields[3] = (BossShield_80119320 *)Shot_alloc();
    if (work->shields[3]) {
        work->shields[3]->kind = 1;
        work->shields[3]->routine = 0x34;
        work->shields[3]->owner = actor->number;
        work->shields[3]->joint = 0xB;
        actor->joints[0xB].hold = -1;
        work->shields[3]->flags |= 0x20;
    }
    actor->lifeBefore = actor->maxLife = actor->life = Big_actor_param_tbl[actor->kind][8] << 7;
    actor->unk78 = 0;
    actor->unk10 = 0;
    D_80139738[0] = (s16)(actor->life / 10) * 9;
    D_80139738[1] = (s16)(actor->life / 10) * 6;
    D_80139738[2] = (s16)(actor->life / 10) * 4;
    D_80139738[3] = (s16)(actor->life / 10);
    D_80139738[4] = -1;
    work->lifeSteps = D_80139738;
    actor->mode = 1;
    actor->routine = 0;
    actor->step = 0;
    Obj_anim_set(actor, 0, 0);
    Hud_bar_color_alloc(actor, 0, 0, 0x81, 0x805058);
    Big_actor13_r2_play(actor);
}

typedef struct {
    s16 x, y, z, pad;
} Vec_80119714;

typedef struct {
    s32 x, y, z, pad;
} LongVec_80119714;

typedef struct {
    u16 flags;
    s16 random;
    u8 pad4[4];
    u16 color;
    s16 delay;
    s32 ground;
    Vec_80119714 shadow;
    s32 shadowWork[8];
    Vec_80119714 offset;
    LongVec_80119714 turned;
    u8 pad50[2];
    s8 kind;
    s8 mover;
    u8 pad54[0x70 - 0x54];
    u16 stun;
    u8 pad72[6];
    u16 combo;
    s16 comboHit;
} Work_80119714;

typedef struct {
    u8 state, slot;
    u8 pad2[7];
    u8 stage;
    s16 step;
    u8 padC[2];
    u8 bitsE, bitsF;
    u8 pad10[4];
    Vec_80119714 pos;
    LongVec_80119714 fixed;
    Vec_80119714 oldPos;
    LongVec_80119714 oldFixed;
    s16 speedX, speedY, speedZ;
    u8 pad4A[0x54 - 0x4A];
    Vec_80119714 angle;
    Vec_80119714 oldAngle;
    u8 pad64[0x6E - 0x64];
    s16 life;
    u8 pad70[8];
    s32 (*move)();
    u8 pad7C[0xAC - 0x7C];
    u8 action, oldAction;
    u8 padAE[0x180 - 0xAE];
    Vec_80119714 parts[24];
    u8 matrix[0x20];
    u8 pad260[0x440 - 0x260];
    Work_80119714 work;
} Actor_80119714;

/* Mode 1: keeps the old pose, takes a hit, runs the action and, when the action says it is done, picks the
   next one (a chase is always followed by action 2; life gone means action 7). Then steps the animation, works
   out its speed from the distance moved, queues its shadow and adds its hit sphere while that is switched on. */
void Big_actor13_r2_play(void *arg) {
    extern void (*Big_actor13_r2_act_tbl[])();
    extern s32 (*Big_actor13_r2_body_box_tbl[])();
    extern s32 Big_actor13_r2_hit_kind_tbl[];
    void Hud_alert_mark_once();
    void Obj_pose_unpack();
    void Obj_model_build_yaw();
    s32 Big_actor13_r2_damage_take();
    s32 Big_actor13_r2_act_pick();
    Actor_80119714 *actor = arg;
    Work_80119714 *work = &actor->work;
    s32 i;
    s32 normalColor;

    actor->oldAction = actor->action;
    actor->oldPos = actor->pos;
    actor->oldFixed = actor->fixed;
    actor->oldAngle = actor->angle;
    normalColor = 0x4210;
    for (i = 15; i >= 0; i--) {
        actor->parts[i].pad = normalColor;
    }
    work->random = rand();
    Hud_alert_mark_once();
    actor->bitsE &= 0xF8;
    actor->bitsF &= 0x11;
    if (work->flags & 4) {
        Big_actor13_r2_damage_take(actor);
    }
    Big_actor13_r2_act_tbl[actor->stage](actor);
    if ((actor->move = Big_actor13_r2_body_box_tbl[work->mover]) != 0) {
        work->ground = Obj_map_collide(actor);
    } else {
        work->ground = 0;
    }
    if (work->flags & 1) {
        switch (actor->stage) {
        case 5:
            if (actor->life <= 0) {
                actor->stage = 7;
                break;
            }
            if (--work->stun != 0) {
                break;
            }
        case 0:
        case 2:
        case 3:
        case 4:
        case 6:
            if (actor->life > 0) {
                Big_actor13_r2_act_pick(actor);
            } else {
                actor->stage = 7;
            }
            break;
        case 1:
            actor->stage = 2;
            break;
        default:
            actor->stage = 0;
            break;
        }
        actor->step = 0;
        work->flags &= ~1;
    }
    if (work->delay != 0) {
        work->delay--;
    }
    if (work->combo != 0) {
        work->combo--;
    } else {
        work->comboHit = -1;
    }
    if (work->flags & 0x20) {
        if (actor->oldAction != actor->action) {
            Obj_anim_set(actor, actor->action, 0);
        } else {
            Obj_anim_step((UpdateActor *)actor);
        }
    } else {
        Obj_pose_unpack(actor);
        Obj_model_build_yaw(actor);
    }
    actor->speedX = (actor->pos.x - actor->oldPos.x) << 4;
    actor->speedY = (actor->pos.y - actor->oldPos.y) << 4;
    actor->speedZ = (actor->pos.z - actor->oldPos.z) << 4;
    if ((actor->state & 2) && actor->parts[0].pad == 0x4210) {
        Shadow_queue_obj((UpdateActor *)actor, 0x80, 0x200, 0);
    }
    if ((actor->state & 1) && (work->flags & 2)) {
        work->offset.x = 0;
        if (work->flags & 0x400) {
            work->offset.y = -0x200;
        } else {
            work->offset.y = 0x200;
        }
        work->offset.z = 0;
        ApplyMatrix(actor->matrix, &work->offset, &work->turned);
        work->shadow.x = actor->parts[0].x + work->turned.x;
        work->shadow.y = actor->parts[0].y + work->turned.y;
        work->shadow.z = actor->parts[0].z + work->turned.z;
        Hit_sphere_add(&work->shadow, 0x68, 0, 0x8000, actor->slot, work->shadowWork,
                      Big_actor13_r2_hit_kind_tbl[work->kind] | work->color, 0, 0);
    }
}

M2C_UNK Big_actor_free();

/* Mode 2: gives the slot back with Big_actor_free. That is right for a big actor only: for a record of the
   smaller actor pool it clears the in-use byte but marks no slot, so the slot stays taken until the whole pool
   is freed or cleared. */
void Big_actor13_r2_free(void) {
    Big_actor_free();
}

extern u8 **Big_actor_param_tbl;
extern s16 Sin64_tbl[];

/* Action 0, the start: darkens the fog over 60 frames (with a shot of kind 0x33) and hovers over the floor for
   one full bob of 64 frames, then says it is done. */
void Big_actor13_r2_act_start(u8 *actor) {
    u8 *work = actor + 0x440;
    u8 *fog;
    s32 rise;

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        *(u16 *)(actor + 0x440) |= 0x20;
        *(s16 *)(actor + 0x490) = -0x60;
        actor[0xAC] = 0;
        *(s16 *)(actor + 0x444) = 0;
        *(u16 *)(actor + 0x448) = Big_actor_param_tbl[actor[2]][0xA];
        actor[0x493] = 0;
        actor[0x492] = 0;
        fog = (u8 *)Shot_alloc();
        if (fog != 0) {
            fog[0] = 1;
            fog[2] = 0x33;
            fog[3] = 0xFD;
            *(s16 *)(fog + 0x2C) = 0xC8;
            *(s16 *)(fog + 0x2E) = 0xC8;
            *(s16 *)(fog + 0x30) = 0xC8;
            *(s16 *)(fog + 0x32) = 0x700;
            *(s16 *)(fog + 0x16) = 0x10;
            *(s16 *)(fog + 0x18) = 0x10;
            *(s16 *)(fog + 0x1A) = 0x500;
            *(s16 *)(fog + 0x14) = 0;
            fog[0xB] = 0x3C;
            fog[0xA] = 0;
        }
        /* fallthrough */
    case 1:
        rise = *(u16 *)(work + 0x50) + Obj_ground_height_get(actor) - *(u16 *)(actor + 0x16);
        *(s16 *)(actor + 0x4E) = rise;
        Obj_move_by_heading(actor, 0, ((Sin64_tbl[*(s16 *)(work + 4)] * 16) >> 12) + (s16)rise, 0);
        if (*(s16 *)(work + 4) == 0x3F) {
            *(u16 *)work |= 1;
        }
        *(u16 *)(work + 4) = (*(u16 *)(work + 4) + 1) & 0x3F;
        break;
    }
}

typedef struct {
    s16 x, y, z, pad;
} Vec_80119CA0;

typedef struct {
    s32 x, y, z, pad;
} Fixed_80119CA0;

typedef struct {
    u8 flags, pad1, kind;
    u8 pad3[9 - 3];
    u8 action, step, count;
    u8 padC[0xF - 0xC];
    u8 options;
    u8 pad10[0x14 - 0x10];
    Vec_80119CA0 pos;
    Fixed_80119CA0 fixed;
    u8 pad2C[0x4C - 0x2C];
    s16 speed, rise;
    u8 pad50[0x54 - 0x50];
    Vec_80119CA0 rot;
    u8 pad5C[0x64 - 0x5C];
    s16 turnStep, turn;
    u8 pad68[0xA4 - 0x68];
    u8 frame;
    u8 padA5[0xA7 - 0xA5];
    s8 seqCode;
    u8 padA8[0xAC - 0xA8];
    u8 anim;
    u8 padAD[0x180 - 0xAD];
    Vec_80119CA0 joints[16];
} Actor_80119CA0;

/* State kept behind the common actor part. */
typedef struct {
    u16 flags, roll;
    s16 timer, pace, power;
    u8 padA[0xC - 0xA];
    s32 contact;
    u8 pad10[0x50 - 0x10];
    s16 depth;
    u8 x52, x53;
    s16 limit;
    u8 pad56[0x68 - 0x56];
    u8 *effects[2];
    u8 pad70[0x72 - 0x70];
    s8 age[2];
    u8 pad74[0x78 - 0x74];
    s16 delay, called;
} Work_80119CA0;

typedef struct {
    s16 y;
} Height_80119CA0;

/* Action 1: rises, then flies at the player with growing speed until it meets a wall or 120 frames pass, and
   eases back to its hovering height. */
void Big_actor13_r2_act_chase(void *arg) {
    extern s16 D_800BBD38[];
    extern s16 D_800B555A;
    Actor_80119CA0 *actor = arg;
    Work_80119CA0 *work = (Work_80119CA0 *)((u8 *)arg + 0x440);

    switch (actor->step) {
    case 0:
        actor->step++;
        actor->anim = 0xD;
        work->timer = 0;
        work->flags |= 0x20;
        work->power = Big_actor_param_tbl[actor->kind][0xB];
        work->x53 = 1;
        work->x52 = 0;
        if (work->called <= 0 && !(work->roll & 3)) {
            work->called = 1;
            work->delay = 0x3C;
            Sound_call2(0x1E4, (u8 *)&actor->pos);
        }
        break;
    case 1:
        if (actor->seqCode < 0) {
            actor->step++;
            actor->anim = 0xE;
            work->timer = 0x10;
            work->depth = -0x100;
            work->x52 = 1;
        }
        break;
    case 2:
        actor->rot.y = (actor->rot.y + Vec_turn_step(&actor->pos, &Player_pos, actor->rot.y, 0x100)) & 0xFFF;
        actor->rise = actor->pos.y - (work->depth + Obj_ground_height_get((u8 *)actor));
        Obj_move_by_heading(actor, 0, (D_800BBD38[work->timer] * actor->rise) >> 12, 0);
        if (--work->timer < 0) {
            actor->step++;
            actor->anim = 0xF;
            work->limit = 0x78;
            work->depth = 0xC0;
            work->timer = 0;
            work->pace = 0;
            work->x52 = 1;
            Sound_call2(0x1D3, (u8 *)&actor->pos);
            work->flags |= 0x400;
        }
        break;
    case 3:
        actor->rot.y = (actor->rot.y + Vec_turn_step(&actor->pos, &Player_pos, actor->rot.y, 8)) & 0xFFF;
        actor->rise = ((Height_80119CA0 *)&D_800B555A)->y + work->depth - actor->pos.y;
        Obj_move_by_heading(actor, actor->speed, ((Sin64_tbl[work->timer] * 0x40) >> 12) + actor->rise, 0);
        if (actor->speed < 0x600) {
            actor->speed += 0x60;
        }
        work->timer = (work->timer + 2) & 0x3F;
        if (work->pace < 0x40) {
            work->pace += 4;
        }
        if ((work->contact & 0xF00) || --work->limit < 0) {
            actor->step++;
            actor->anim = 0x10;
            work->timer = 0x10;
            work->depth = -0x180;
            work->x52 = 0;
            work->power = Big_actor_param_tbl[actor->kind][0xA];
            Sound_call2(0x1D4, (u8 *)&actor->pos);
        }
        break;
    case 4:
        actor->rise = actor->pos.y - (work->depth + Obj_ground_height_get((u8 *)actor));
        Obj_move_by_heading(actor, 0, (D_800BBD38[work->timer] * actor->rise) >> 12, 0);
        if (--work->timer < 0) {
            work->flags |= 1;
            work->flags &= 0xFBFF;
        }
        break;
    }
}

typedef struct { s16 x, y, z, pad; } Pos_8011A080;
typedef struct { s32 x, y, z, pad; } Fixed_8011A080;
typedef struct { s16 color; s16 pad[3]; } Part_8011A080;

typedef struct {
    u16 flags;
    s16 unk2;
    s16 timer;
    s16 unk6;
    s16 life;
    u8 pad0A[0x38 - 0xA];
    Pos_8011A080 pos;
    Fixed_8011A080 fixed;
    s16 height;
    u8 unk52;
    u8 unk53;
} Work_8011A080;

typedef struct {
    u8 flags;
    u8 unk1;
    u8 kind;
    u8 pad03[0xA - 3];
    u8 step;
    u8 pad0B[0xF - 0xB];
    u8 drawFlags;
    u8 pad10[4];
    Pos_8011A080 pos;
    Fixed_8011A080 fixed;
    Pos_8011A080 home;
    u8 pad34[0x4E - 0x34];
    s16 rise;
    u8 pad50[0x56 - 0x50];
    s16 angle;
    u8 pad58[0x64 - 0x58];
    s16 turnStep;
    s16 turn;
    u8 pad68[0xAC - 0x68];
    u8 anim;
    u8 padAD[0x186 - 0xAD];
    Part_8011A080 parts[16];
    u8 pad206[0x440 - 0x206];
    Work_8011A080 work;
} Actor_8011A080;

/* Action 2: sinks into the floor spinning and darkening, moves unseen to a point 0x300 from the middle of the
   arena toward where it was, then rises there facing the player and lights up again. */
void Big_actor13_r2_act_reappear(void *arg) {
    void Vec_fixed_to_short();
    Actor_8011A080 *actor = arg;
    Work_8011A080 *work = &actor->work;
    s32 i;
    s16 level;

    switch (actor->step) {
    case 0:
        actor->step++;
        actor->anim = 0xD;
        actor->turn = Vec_turn_step(&actor->pos, (void *)&Player_pos, actor->angle, 0x800);
        actor->turn = actor->turn < 0 ? -0x40 : 0x40;
        actor->turnStep = actor->turn >> 2;
        work->height = 0x60;
        work->timer = 0x10;
        work->flags |= 0x20;
        work->life = Big_actor_param_tbl[actor->kind][0xA];
        work->unk53 = 2;
        work->unk52 = 0;
        work->flags &= ~2;
        Sound_call2(0x1DC, (void *)&actor->pos);
        break;
    case 1:
        actor->angle = (actor->angle + actor->turn) & 0xFFF;
        actor->turn += actor->turnStep;
        actor->rise = work->height + Obj_ground_height_get((u8 *)actor) - actor->pos.y;
        Obj_move_by_heading(actor, 0, ((Sin64_tbl[work->timer] * 0x10) >> 12) + actor->rise, 0);
        for (i = 0; i < 16; i++) {
            level = work->timer & 0x1F;
            actor->parts[i].color = level | (level << 5) | (level << 10) | 0x8000;
        }
        actor->drawFlags |= 2;
        if (--work->timer < 0) {
            actor->step++;
            actor->flags &= ~2;
            work->timer = 0xF;
        }
        break;
    case 2:
        if (--work->timer >= 0) {
            break;
        }
        work->timer = 0x10;
        work->height = -0x60;
        actor->anim = 0;
        work->fixed.x = 0;
        work->fixed.y = 0xFF3F0000;
        work->fixed.z = 0x4000000;
        actor->flags |= 2;
        actor->step++;
        Vec_fixed_to_short(&work->fixed, &work->pos);
        Vec_move_by_heading(&work->pos, &work->fixed, Vec_heading((void *)&work->pos, (void *)&actor->home) & 0xFFF, 0x3000, 0, 0);
        actor->pos = work->pos;
        actor->fixed = work->fixed;
        actor->angle = Vec_heading((void *)&actor->pos, (void *)&Player_pos) & 0xFFF;
        Sound_call2(0x20B, (void *)&actor->pos);
    case 3:
        actor->rise = work->height + Obj_ground_height_get((u8 *)actor) - actor->pos.y;
        Obj_move_by_heading(actor, 0, ((Sin64_tbl[work->timer] * 0x10) >> 12) + actor->rise, 0);
        for (i = 0; i < 16; i++) {
            level = (0x10 - work->timer) & 0x1F;
            actor->parts[i].color = level | (level << 5) | (level << 10) | 0x8000;
        }
        actor->drawFlags |= 2;
        if (--work->timer < 0) {
            work->flags |= 3;
        }
        break;
    }
}

typedef struct {
    s16 x, y, z, pad;
} Vec_8011A488;

typedef struct {
    s32 x, y, z, pad;
} Fixed_8011A488;

typedef struct {
    u8 flags, pad1, kind;
    u8 pad3[9 - 3];
    u8 action, step, count;
    u8 padC[0xF - 0xC];
    u8 options;
    u8 pad10[0x14 - 0x10];
    Vec_8011A488 pos;
    Fixed_8011A488 fixed;
    u8 pad2C[0x4C - 0x2C];
    s16 speed, rise;
    u8 pad50[0x54 - 0x50];
    Vec_8011A488 rot;
    u8 pad5C[0x64 - 0x5C];
    s16 turnStep, turn;
    u8 pad68[0xA4 - 0x68];
    u8 frame;
    u8 padA5[0xA7 - 0xA5];
    s8 seqCode;
    u8 padA8[0xAC - 0xA8];
    u8 anim;
    u8 padAD[0x180 - 0xAD];
    Vec_8011A488 joints[16];
} Actor_8011A488;

/* State kept behind the common actor part. */
typedef struct {
    u16 flags, roll;
    s16 timer, pace, power;
    u8 padA[0xC - 0xA];
    s32 contact;
    u8 pad10[0x50 - 0x10];
    s16 depth;
    u8 x52, x53;
    s16 limit;
    u8 pad56[0x68 - 0x56];
    u8 *effects[2];
    u8 pad70[0x72 - 0x70];
    s8 age[2];
    u8 pad74[0x78 - 0x74];
    s16 delay, called;
} Work_8011A488;

typedef struct {
    s16 y;
} Height_8011A488;

/* Action 3: hovers at a height set from the player's, sends its four pieces down to the floor, fires a beam from
   the pieces of joints 6 and 0xB, spins faster and faster with the beams on, then ends them, waits for a piece
   to come back and returns to hovering height. */
void Big_actor13_r2_act_beam_spin(void *arg) {
    extern s16 D_800BBD38[];
    extern s16 D_800B555A;
    s32 Big_actor13_r2_beam_spawn(u8 *actor, s32 index);
    void Big_actor13_r2_charge_draw(u8 *actor, u8 part);
    Actor_8011A488 *actor = arg;
    Work_8011A488 *work = (Work_8011A488 *)((u8 *)arg + 0x440);

    switch (actor->step) {
    case 0:
        actor->step++;
        actor->anim = 6;
        work->depth = 0x60;
        work->timer = 0;
        work->flags |= 0x20;
        work->power = Big_actor_param_tbl[actor->kind][0xA];
        work->x53 = 0;
        work->x52 = 0;
        work->age[0] = 0;
        work->age[1] = 0;
        Sound_call2(0x1D7, (u8 *)&actor->pos);
        if (work->called <= 0) {
            work->called = 1;
            work->delay = 0x3C;
            Sound_call2(0x1E3, (u8 *)&actor->pos);
        }
        break;
    case 1:
        actor->rot.y = (actor->rot.y + Vec_turn_step(&actor->pos, &Player_pos, actor->rot.y, 0x80)) & 0xFFF;
        actor->rise = ((Height_8011A488 *)&D_800B555A)->y + work->depth - actor->pos.y;
        Obj_move_by_heading(actor, 0, ((Sin64_tbl[work->timer] * 0x40) >> 12) + actor->rise, 0);
        work->timer = (work->timer + 2) & 0x3F;
        if (actor->seqCode < 0) {
            actor->step++;
            actor->anim = 7;
            work->flags &= 0xFE7F;
            if (Big_actor13_r2_beam_spawn((u8 *)actor, 0) != 0) {
                work->flags |= 0x80;
            }
            if (Big_actor13_r2_beam_spawn((u8 *)actor, 1) != 0) {
                work->flags |= 0x100;
            }
            if (work->flags & 0x180) {
                Sound_call2(0x1D8, (u8 *)&actor->pos);
            }
            actor->turn = 0;
            actor->turnStep = (work->roll & 1) ? 2 : -2;
            actor->options |= 0x40;
        }
        Big_actor13_r2_charge_draw((u8 *)actor, 0);
        Big_actor13_r2_charge_draw((u8 *)actor, 1);
        work->age[0]++;
        work->age[1]++;
        break;
    case 2:
        actor->rot.y = (actor->rot.y + actor->turn) & 0xFFF;
        actor->turn += actor->turnStep;
        if (work->age[0] != 0) {
            Big_actor13_r2_charge_draw((u8 *)actor, 0);
            work->age[0]--;
        }
        if (work->age[1] != 0) {
            Big_actor13_r2_charge_draw((u8 *)actor, 1);
            work->age[1]--;
        }
        if (actor->seqCode < 0) {
            if (work->flags & 0x80) {
                work->effects[0][0xE] = 1;
            }
            if (work->flags & 0x100) {
                work->effects[1][0xE] = 1;
            }
            actor->step++;
            actor->options &= 0xEF;
            actor->options |= 0x80;
        }
        break;
    case 3:
        if (actor->options & 0x10) {
            actor->options &= 0xEF;
            actor->step++;
            actor->anim = 8;
            work->timer = 0x10;
            work->depth = -0x180;
        }
        break;
    case 4:
        actor->rise = actor->pos.y - (work->depth + Obj_ground_height_get((u8 *)actor));
        Obj_move_by_heading(actor, 0, (D_800BBD38[work->timer] * actor->rise) >> 12, 0);
        if (--work->timer < 0) {
            work->flags |= 1;
        }
        break;
    }
}

#include "stage_burrower_8011a8a8.h"

/* A grey of equal red, green and blue, with the top bit set. */
#define GREY_8011A8A8(n) (((n) & 0x1F) | (((n) & 0x1F) << 5) | (((n) & 0x1F) << 10) | 0x8000)

/* Action 4: dives into the floor, moves unseen to the middle of the arena while the camera shakes, and comes
   up there facing the player, swinging to one side and back. Its pieces are sent up and fall back round it (run
   by their own code). */
void Big_actor13_r2_act_burrow(void *arg) {
    extern s16 D_800BBD38[];
    Actor_8011A8A8 *actor = arg;
    Work_8011A8A8 *work = (Work_8011A8A8 *)((u8 *)arg + 0x440);
    s32 i;

    switch (actor->step) {
    case 0:
        actor->action = 0;
        actor->step++;
        work->timer = 0x10;
        work->depth = -0x180;
        work->flags |= 0x20;
        work->power = Big_actor_param_tbl[actor->kind][0xE];
        work->x53 = 0;
        work->x52 = 0;
        break;
    case 1:
        actor->height = actor->pos.y - (work->depth + Obj_ground_height_get((u8 *)actor));
        Obj_move_by_heading(actor, 0, (D_800BBD38[work->timer] * actor->height) >> 12, 0);
        if (--work->timer < 0) {
            actor->action = 0xD;
            actor->step++;
            actor->turn = Vec_turn_step(&actor->pos, &Player_pos, actor->rot.y, 0x800);
            actor->turn = actor->turn < 0 ? -0x40 : 0x40;
            actor->turnStep = actor->turn >> 2;
            work->x53 = 2;
            work->timer = 0x10;
            work->depth = 0x60;
            work->flags &= ~2;
            Sound_call2(0x1DC, (u8 *)&actor->pos);
        }
        break;
    case 2:
        actor->rot.y = (actor->rot.y + actor->turn) & 0xFFF;
        actor->turn += actor->turnStep;
        actor->height = work->depth + Obj_ground_height_get((u8 *)actor) - actor->pos.y;
        Obj_move_by_heading(actor, 0, ((Sin64_tbl[work->timer] * 0x10) >> 12) + actor->height, 0);
        for (i = 0; i < 16; i++) {
            actor->joints[i].pad = GREY_8011A8A8(work->timer);
        }
        actor->options |= 2;
        if (--work->timer < 0) {
            actor->flags &= 0xFD;
            actor->step++;
            work->timer = 0x40;
            work->shakes = 0;
            actor->fixed.x = 0;
            actor->fixed.y = -0x410000;
            actor->fixed.z = 0x4000000;
            Vec_fixed_to_short(&actor->fixed, &actor->pos);
            Sound_call2(0x1DD, (u8 *)&actor->pos);
        }
        break;
    case 3:
        if (work->timer % 3 == 0) {
            Swing_Camera2(++work->shakes, 0x800, 0xC00, &actor->pos);
        }
        if (!(work->shakes & 1)) {
            Effect_8011A8A8 *effect = Effect_alloc();

            if (effect != 0) {
                effect->type = 5;
                effect->x2 = 0x1D;
                effect->x3 = 0x42;
                effect->xC = 1;
                effect->xD = 1;
                effect->xE = 0;
                effect->pos = actor->pos;
                effect->pos.x += (rand() & 0xFF) - 0x80;
                effect->pos.y = Obj_ground_height_get((u8 *)actor);
                effect->pos.z += (rand() & 0xFF) - 0x80;
            }
        }
        if (--work->timer >= 0) {
            break;
        }
        actor->action = 0xB;
        actor->flags |= 2;
        actor->step++;
        work->timer = 0x10;
        work->depth = -0x100;
        actor->rot.y = Vec_heading((ActorVector *)&actor->pos, (ActorVector *)&Player_pos) & 0xFFF;
        actor->options |= 4;
        actor->turn = Vec_turn_step(&actor->pos, &Player_pos, actor->rot.y, 0x800);
        actor->turn = actor->turn < 0 ? -0x80 : 0x80;
        actor->turnStep = actor->turn >> 3;
        Sound_call2(0x20A, (u8 *)&actor->pos);
        Sound_call2(0x1DE, (u8 *)&actor->pos);
        /* fall through */
    case 4:
        if (work->timer % 3 == 0) {
            Swing_Camera2(++work->shakes, 0x800, 0xC00, &actor->pos);
        }
        if (!(work->shakes & 3)) {
            Effect_8011A8A8 *effect = Effect_alloc();

            if (effect != 0) {
                effect->type = 5;
                effect->x2 = 0x1D;
                effect->x3 = 0x42;
                effect->xC = 1;
                effect->xD = 1;
                effect->xE = 0;
                effect->pos = actor->pos;
                effect->pos.x += (rand() & 0xFF) - 0x80;
                effect->pos.y = Obj_ground_height_get((u8 *)actor);
                effect->pos.z += (rand() & 0xFF) - 0x80;
            }
        }
        actor->rot.y = (actor->rot.y + actor->turn) & 0xFFF;
        actor->turn -= actor->turnStep;
        actor->height = work->depth + Obj_ground_height_get((u8 *)actor) - actor->pos.y;
        Obj_move_by_heading(actor, 0, ((Sin64_tbl[work->timer] * 0x10) >> 12) + actor->height, 0);
        for (i = 0; i < 16; i++) {
            actor->joints[i].pad = GREY_8011A8A8(0x10 - work->timer);
        }
        if (--work->timer < 0) {
            actor->step++;
            work->flags |= 2;
            actor->options |= 8;
            actor->options &= 0xEF;
            Sound_call2(0x1DF, (u8 *)&actor->pos);
        }
        break;
    case 5:
        if (actor->options & 0x10) {
            actor->options &= 0xEF;
            actor->action = 0xC;
            actor->step++;
            if (work->called <= 0) {
                work->called = 1;
                work->delay = 0x3C;
                Sound_call2(0x1E8, (u8 *)&actor->pos);
            }
        }
        break;
    case 6:
        if (actor->seqCode < 0) {
            work->flags |= 1;
        }
        break;
    }
}
#undef GREY_8011A8A8

typedef struct { s16 x, y, z, pad; } Pos_8011B000;
typedef struct { s32 x, y, z, pad; } Fixed_8011B000;

typedef struct {
    u8 type;
    u8 unk1;
    u8 kind;
    u8 variant;
    u8 pad04[8];
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
    u8 pad10[0x38 - 0x10];
    Pos_8011B000 pos;
} Effect_8011B000;

typedef struct {
    u16 flags;
    s16 unk2;
    s16 timer;
    s16 unk6;
    s16 damage;
    u8 pad0A[0x38 - 0xA];
    Pos_8011B000 target;
    Fixed_8011B000 fixed;
    s16 height;
    u8 hitKind;
    u8 unk53;
} Work_8011B000;

typedef struct {
    u8 flags;
    u8 unk1;
    u8 kind;
    u8 pad03[0xA - 3];
    u8 step;
    u8 pad0B[9];
    Pos_8011B000 pos;
    Fixed_8011B000 fixed;
    u8 pad2C[0x4C - 0x2C];
    s16 speed;
    s16 rise;
    u8 pad50[0x56 - 0x50];
    s16 angle;
    u8 pad58[0xA7 - 0x58];
    s8 animEnd;
    u8 padA8[4];
    u8 anim;
    u8 padAD[0x440 - 0xAD];
    Work_8011B000 work;
} Actor_8011B000;

/* Action 5: jumps at the player, or, with the player outside the arena test, at a point 0x100 short of them
   seen from the middle. Lands with a blast, then drops effects and shakes the camera. */
void Big_actor13_r2_act_jump(void *arg) {
    void Vec_fixed_to_short();
    s32 St1A_arena_inner_check();
    extern s32 Vec_distance_xz();
    Actor_8011B000 *actor = arg;
    Work_8011B000 *work = &actor->work;
    Effect_8011B000 *effect;
    s32 heading;
    s16 ground;

    switch (actor->step) {
    case 0:
        actor->step++;
        actor->anim = 1;
        work->height = -0x60;
        work->timer = 0x1E;
        work->flags |= 0x20;
        work->damage = Big_actor_param_tbl[actor->kind][0xA];
        work->unk53 = 0;
        work->hitKind = 0;
        if (St1A_arena_inner_check(&Player_pos) != 0) {
            work->target = *(Pos_8011B000 *)&Player_pos;
        } else {
            work->fixed.x = 0;
            work->fixed.y = 0xFF3F0000;
            work->fixed.z = 0x4000000;
            Vec_fixed_to_short(&work->fixed, &work->target);
            heading = Vec_heading((void *)&work->target, (void *)&Player_pos) & 0xFFF;
            Vec_move_by_heading(&work->target, &work->fixed, heading, (Vec_distance_xz(&work->target, &Player_pos) - 0x100) << 4, 0, 0);
        }
        actor->angle = (actor->angle + Vec_turn_step(&actor->pos, &work->target, actor->angle, 0x800)) & 0xFFF;
        actor->speed = Vec_distance_xz(&actor->pos, &work->target) / (work->timer + 2);
        Sound_call2(0x1D5, (void *)&actor->pos);
        break;
    case 1:
        actor->rise = (0x10 - work->timer) << 2;
        work->timer--;
        Obj_move_by_heading(actor, actor->speed << 4, actor->rise << 4, 0);
        if (actor->animEnd < 0 && actor->anim != 4) {
            actor->anim++;
            if (actor->anim == 4) {
                work->damage = Big_actor_param_tbl[actor->kind][0xC];
                work->hitKind = 1;
            }
        }
        ground = Obj_ground_height_get((u8 *)actor);
        if (ground < actor->pos.y) {
            actor->pos.y = ground;
            actor->fixed.y = ground << 16;
            actor->anim = 5;
            actor->step++;
            work->timer = 0;
            work->damage = Big_actor_param_tbl[actor->kind][0xA];
            work->hitKind = 0;
            effect = Effect_alloc();
            if (effect != NULL) {
                effect->type = 5;
                effect->kind = 0x80;
                effect->variant = 6;
                effect->unkF = 2;
                effect->pos = actor->pos;
                effect->pos.y = Obj_ground_height_get((u8 *)actor);
                Sound_call2(0x1E0, (void *)&actor->pos);
                Sound_call2(0x1D6, (void *)&actor->pos);
            }
        }
        break;
    case 2:
        if (!(work->timer & 3)) {
            effect = Effect_alloc();
            if (effect != NULL) {
                effect->type = 5;
                effect->kind = 0x1D;
                effect->variant = 0x41;
                effect->unkC = 1;
                effect->unkD = 2;
                effect->unkE = 0;
                effect->pos = actor->pos;
                effect->pos.x += (rand() & 0x1FF) - 0x100;
                effect->pos.y = Obj_ground_height_get((u8 *)actor);
                effect->pos.z += (rand() & 0x1FF) - 0x100;
                Swing_Camera2(0x1E, 0x800, 0xC00, &effect->pos);
            }
        }
        work->timer++;
        if (actor->animEnd < 0) {
            actor->step++;
            work->timer = 0xA;
        }
        break;
    case 3:
        if (--work->timer < 0) {
            work->flags |= 1;
        }
        break;
    }
}

typedef struct { s16 x, y, z, pad; } Vec_8011B4B4;
typedef struct {
    u8 pad0[2];
    u8 type;
    u8 pad3[7];
    u8 step;
    u8 padB;
    s8 cue;
    u8 padD;
    u8 bits, flags;
    u8 pad10[4];
    Vec_8011B4B4 pos;
    u8 pad1C[0x32];
    s16 rise;
    u8 pad50[6];
    s16 angle;
    u8 pad58[0xE];
    s16 turnSpeed;
    u8 pad68[0x44];
    u8 action;
} Actor_8011B4B4;
typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer, delay, reach;
    u8 padA[0x46];
    s16 height;
    u8 unk52, unk53;
    u8 pad54[0x14];
    u8 *held[2];
    u8 pad70[2];
    s8 left, right;
    u8 pad74[4];
    s16 soundTimer, soundOn;
} Work_8011B4B4;
/* Action 6: hovers high, then for each pair of pieces in turn (joints 5 and 6, then 0xA and 0xB) turns to the
   player, draws the charge, sends the pair off and fires a beam from it; the beam ends when both pieces of the
   pair are gone. Last it calls all four pieces back. */
void Big_actor13_r2_act_piece_launch(void *arg) {
#define actor ((Actor_8011B4B4 *)arg)
    extern s16 D_800B555A;
    s32 Big_actor13_r2_beam_spawn();
    void Big_actor13_r2_charge_draw();
    Work_8011B4B4 *work = (Work_8011B4B4 *)((u8 *)actor + 0x440);

    switch (actor->step) {
    case 0:
        actor->action = 0;
        actor->step++;
        work->height = -0x180;
        work->timer = 0;
        work->delay = 0x10;
        work->flags |= 0x20;
        work->reach = Big_actor_param_tbl[actor->type][0xD];
        work->unk53 = 0;
        work->unk52 = 0;
        actor->cue = 0;
        if (work->soundOn <= 0) {
            work->soundOn = 1;
            work->soundTimer = 0x3C;
            Sound_call2(0x1E2, (u8 *)&actor->pos);
        }
        break;
    case 1:
        actor->rise = D_800B555A + work->height - actor->pos.y;
        Obj_move_by_heading(actor, 0, ((Sin64_tbl[work->timer] * 0x40) >> 12) + actor->rise, 0);
        work->timer = (work->timer + 2) & 0x3F;
        if (--work->delay < 0) {
            actor->action = 9;
            actor->step++;
            work->timer = 0x15;
            work->delay = 7;
            work->left = 0;
            work->right = 0;
            actor->turnSpeed = 0;
            Sound_call2(0x1D9, (u8 *)&actor->pos);
        }
        break;
    case 2:
        if (actor->turnSpeed < 0x80) {
            actor->turnSpeed += 0x10;
        }
        actor->angle = (actor->angle + Vec_turn_step((u8 *)actor + 0x1A8, &Player_pos, actor->angle, actor->turnSpeed)) & 0xFFF;
        if (work->delay == 0) {
        Big_actor13_r2_charge_draw(actor, 0);
        work->left++;
        if (work->timer == 0) {
            actor->step++;
            work->timer = 6;
            work->left += work->left & 1;
        } else {
            work->timer--;
        }
        } else {
            work->delay--;
        }
        break;
    case 3:
        if (actor->turnSpeed < 0x80) {
            actor->turnSpeed += 0x10;
        }
        actor->angle = (actor->angle + Vec_turn_step((u8 *)actor + 0x1A8, &Player_pos, actor->angle, actor->turnSpeed)) & 0xFFF;
        if (work->left < 0) {
            Big_actor13_r2_charge_draw(actor, 0);
            work->left -= 4;
        }
        if (--work->timer < 0) {
            actor->step++;
            actor->bits |= 2;
            work->flags &= ~0x80;
            if (Big_actor13_r2_beam_spawn(actor, 0) != 0) {
                work->flags |= 0x80;
            }
            if (work->flags & 0x80) {
                Sound_call2(0x1D8, (u8 *)&actor->pos);
            }
        }
        break;
    case 4:
        if (actor->cue == 2) {
            Sound_call2(0x1D9, (u8 *)&actor->pos);
            actor->step++;
            if (work->flags & 0x80) {
                work->held[0][0xE] = 1;
            }
            work->timer = 0x15;
            actor->turnSpeed = 0;
        }
        break;
    case 5:
        if (actor->turnSpeed < 0x80) {
            actor->turnSpeed += 0x10;
        }
        actor->angle = (actor->angle + Vec_turn_step((u8 *)actor + 0x1D0, &Player_pos, actor->angle, actor->turnSpeed)) & 0xFFF;
        Big_actor13_r2_charge_draw(actor, 1);
        work->right++;
        if (work->timer == 0) {
            actor->action = 0xA;
            actor->step++;
            work->timer = 6;
            work->right += work->right & 1;
        } else {
            work->timer--;
        }
        break;
    case 6:
        if (actor->turnSpeed < 0x80) {
            actor->turnSpeed += 0x10;
        }
        actor->angle = (actor->angle + Vec_turn_step((u8 *)actor + 0x1D0, &Player_pos, actor->angle, actor->turnSpeed)) & 0xFFF;
        if (work->right < 0) {
            Big_actor13_r2_charge_draw(actor, 1);
            work->right -= 4;
        }
        if (--work->timer < 0) {
            actor->step++;
            actor->bits |= 1;
            work->flags &= ~0x100;
            if (Big_actor13_r2_beam_spawn(actor, 1) != 0) {
                work->flags |= 0x100;
            }
            if (work->flags & 0x100) {
                Sound_call2(0x1D8, (u8 *)&actor->pos);
            }
        }
        break;
    case 7:
        if (actor->cue == 4) {
            actor->step++;
            if (work->flags & 0x100) {
                work->held[1][0xE] = 1;
            }
            actor->action = 0;
            actor->bits |= 4;
            work->timer = 8;
        }
        break;
    case 8:
        if (--work->timer < 0) {
            actor->flags &= ~0x10;
            work->flags |= 1;
        }
        break;
    }
#undef actor
}

/* Action 7, its death: brings the fog back over 60 frames, asks for a sound fade and bobs once, then frees
   itself and its four pieces, ends any beams and sets story flag 0x58. */
void Big_actor13_r2_act_die(u8 *actor) {
    u8 *work = actor + 0x440;
    u8 *fog;
    s32 rise;

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        *(u16 *)(actor + 0x440) |= 0x20;
        *(s16 *)(actor + 0x490) = -0x60;
        actor[0xAC] = 0;
        *(s16 *)(actor + 0x444) = 0;
        *(u16 *)(actor + 0x448) = Big_actor_param_tbl[actor[2]][0xA];
        actor[0x493] = 0;
        actor[0x492] = 0;
        fog = (u8 *)Shot_alloc();
        if (fog != 0) {
            fog[0] = 1;
            fog[2] = 0x33;
            fog[3] = 0xFD;
            *(s16 *)(fog + 0x14) = 0xC8;
            *(s16 *)(fog + 0x16) = 0xC8;
            *(s16 *)(fog + 0x18) = 0xC8;
            *(s16 *)(fog + 0x1A) = 0x700;
            *(s16 *)(fog + 0x2E) = 0x10;
            *(s16 *)(fog + 0x30) = 0x10;
            *(s16 *)(fog + 0x32) = 0x500;
            *(s16 *)(fog + 0x2C) = 0;
            fog[0xB] = 0x3C;
            fog[0xA] = 0;
        }
        Sound_fade_request(0x10);
        /* fallthrough */
    case 1:
        rise = *(u16 *)(work + 0x50) + Obj_ground_height_get(actor) - *(u16 *)(actor + 0x16);
        *(s16 *)(actor + 0x4E) = rise;
        Obj_move_by_heading(actor, 0, ((Sin64_tbl[*(s16 *)(work + 4)] * 16) >> 12) + (s16)rise, 0);
        if (*(s16 *)(work + 4) == 0x3F) {
            if (*(u16 *)work & 0x80) {
                (*(u8 **)(work + 0x68))[0xE] = 1;
            }
            if (*(u16 *)work & 0x100) {
                (*(u8 **)(work + 0x6C))[0xE] = 1;
            }
            *(u16 *)work &= 0xFE7F;
            Big_actor_free(actor);
            Shot_free(*(void **)(work + 0x58));
            Shot_free(*(void **)(work + 0x5C));
            Shot_free(*(void **)(work + 0x60));
            Shot_free(*(void **)(work + 0x64));
            Sce_flag_on(0x58);
        }
        *(u16 *)(work + 4) = (*(u16 *)(work + 4) + 1) & 0x3F;
        break;
    }
}

/* Spawns a big actor of kind 0x13, routine 2, at (0, -0xC1, 0x8FC) heading 0.
 * Returns 1 if no slot is free, else 0. */
M2C_UNK Big_actor13_r2_spawn() {
    u8 *object = (u8 *)Big_actor_alloc();
    s32 one = 1;

    if (object != 0) {
        object[2] = 0x13;
        object[4] = 2;
        *(s32 *)(object + 0x20) = 0xFF3F0000;
        object[0] = one;
        object[3] = 0;
        object[0xF] = one;
        *(s32 *)(object + 0x1C) = 0;
        *(s32 *)(object + 0x24) = 0x08FC0000;
        *(s16 *)(object + 0x56) = 0;
        Vec_fixed_to_short(object + 0x1C, object + 0x14);
        object[6] |= 0x20;
        return 0;
    }
    return 1;
}

#include "stage_part_effect_slots.h"

/* Starts a beam (shot kind 0x30) from the piece on joint 6 (index 0) or 0xB (index 1) and keeps it in the
   slot of that index. Returns 0 if no shot is free. The second piece is taken as the next record after the
   first in the shot pool, not by its own pointer. */
s32 Big_actor13_r2_beam_spawn(u8 *actor, s32 index) {
    StagePartEffectSlots *slots = (StagePartEffectSlots *)(actor + 0x440);
    u8 *beam = (u8 *)Shot_alloc();

    slots->effects[index] = beam;
    if (beam != 0) {
        beam[0] = 1;
        slots->effects[index][2] = 0x30;
        slots->effects[index][4] = 0;
        slots->effects[index][3] = 0;
        slots->effects[index][0xC] = (*(u8 **)(actor + 0x4A0))[index * 268 + 1];
        slots->effects[index][0xD] = index;
        slots->effects[index][0xE] = 0;
        slots->effects[index][0xF] = 0;
        return 1;
    }
    return 0;
}

#include "stage_spiral_sprite.h"

extern StageSpiralSprite Big_actor13_r2_charge_sprite_tbl[];

/* Queues the sprites of a charge: up to 24 squares, each live for 15 frames of the part's age, that spiral in
   toward the piece on joint 6 (part 0) or 0xB (part 1). The second piece is taken as the next record after the
   first in the shot pool, not by its own pointer. */
void Big_actor13_r2_charge_draw(u8 *actor, u8 part) {
    StageSpiralOwner *work = (StageSpiralOwner *)(actor + 0x440);
    StageSpiralPoint pos;
    u8 i;
    s16 height;
    s16 radius;
    s16 angle;
    s16 age;
    u8 r, g, b;
    u8 *prim;

    for (i = 0; i < 24; i++) {
        age = work->age[part];
        if (Big_actor13_r2_charge_sprite_tbl[i].start < age && age < Big_actor13_r2_charge_sprite_tbl[i].start + 0x10) {
            prim = (u8 *)Sprite_queue_alloc();
            age = work->age[part] - Big_actor13_r2_charge_sprite_tbl[i].start;
            angle = (Big_actor13_r2_charge_sprite_tbl[i].angle + age * 24) & 0xFFF;
            height = Big_actor13_r2_charge_sprite_tbl[i].height - age * (Big_actor13_r2_charge_sprite_tbl[i].height / 16);
            radius = Big_actor13_r2_charge_sprite_tbl[i].radius - age * (Big_actor13_r2_charge_sprite_tbl[i].radius / 16);

            if (age < 0x10) {
                b = g = r = (age + 1) * 8;
            } else {
                b = g = r = 0x80;
            }
            pos.x = work->parts[part].x + ((rsin(angle) * radius) >> 12);
            pos.z = work->parts[part].z + ((rcos(angle) * radius) >> 12);
            pos.y = work->parts[part].y + height;
            *(u32 *)(prim + 4) = 0x2E000000 | (b << 16) | (g << 8) | r;
            *(s32 *)(prim + 8) = (pos.y << 16) + pos.x;
            *(s32 *)(prim + 0x10) = pos.z;
            *(s32 *)(prim + 0xC) = 0x3D482040;
            *(s32 *)(prim + 0x14) = 0x2E205F;
            *(s32 *)(prim + 0x1C) = 0x3F40;
            *(s32 *)(prim + 0x24) = 0x3F5F;
            *(s32 *)(prim + 0x18) = age + 8;
            *(s32 *)(prim + 0x20) = 0;
        }
    }
}

extern u8 Big_actor13_r2_pick_first_weight_tbl[];
extern u8 Big_actor13_r2_pick_high_life_weight_tbl[];
extern u8 Big_actor13_r2_pick_low_life_weight_tbl[];
extern u8 D_80132ED4[];
extern u8 Big_actor13_r2_pick_act_tbl[];

/* Picks the next action by weighted chance: chase or jump every other time, and in between from a list chosen
   by whether life is below half. It means to bar an action from coming a fourth time in a row, and leaves its
   weight out of the total, but then draws from the unfiltered weights: the barred action can still come up,
   and it is the later ones in the list that lose chance. */
s32 Big_actor13_r2_act_pick(u8 *actor) {
    u8 *work = actor + 0x440;
    u8 *weights;
    s16 i;
    s16 total;
    s16 sum;
    u16 roll;
    u16 flags;

    flags = *(u16 *)(actor + 0x440);
    if (!(flags & 0x40)) {
        *(u16 *)(actor + 0x440) = flags | 0x40;
        weights = Big_actor13_r2_pick_first_weight_tbl;
    } else {
        if ((*(s16 *)(actor + 0xB0) >> 1) <= *(s16 *)(actor + 0x6E)) {
            weights = Big_actor13_r2_pick_high_life_weight_tbl;
            *(u16 *)(actor + 0x440) = flags & ~0x40;
        } else {
            weights = Big_actor13_r2_pick_low_life_weight_tbl;
            *(u16 *)(actor + 0x440) = flags & ~0x40;
        }
    }
    total = 0;
    for (i = 0; i < 5; i++) {
        if (work[0x7C] == Big_actor13_r2_pick_act_tbl[i] && work[0x7D] >= 2) {
            D_80132ED4[i] = 0;
        } else {
            total += weights[i];
            D_80132ED4[i] = weights[i];
        }
    }
    sum = 0;
    roll = *(u16 *)(work + 2);
    for (i = 0; i < 5; i++) {
        s32 remainder = roll % total;

        sum += weights[i];
        if (remainder < sum) {
            break;
        }
    }
    actor[9] = Big_actor13_r2_pick_act_tbl[i];
    *(s16 *)(actor + 0xA) = 0;
    if (actor[9] == 5) {
        *(s16 *)(work + 0x70) = 1;
    }
    if (work[0x7C] == actor[9]) {
        work[0x7D]++;
    } else {
        work[0x7D] = 0;
    }
    work[0x7C] = actor[9];
    return 1;
}

typedef struct {
    u8 pad00[6];
    s16 color;          /* 0x06 */
} Part_8011C260;

typedef struct {
    u8 pad00[2];
    u8 kind;            /* 0x02 */
    u8 pad03[0xC];
    u8 reactions;       /* 0x0F */
    u8 pad10[4];
    s16 pos[4];         /* 0x14 */
    u8 pad1C[0x52];
    s16 life;           /* 0x6E */
    u8 pad70[0x40];
    s16 fullLife;       /* 0xB0 */
    s16 lifeBefore;     /* 0xB2 */
    u8 padB4[0xCC];
    Part_8011C260 parts[16];    /* 0x180 */
} Actor_8011C260;

typedef struct {
    u16 flags;          /* 0x00 */
    u8 pad02[8];
    s16 damage;         /* 0x0A, damage added up since the last heavy hit */
    u8 pad0C[0xC];
    s32 hit;            /* 0x18, damage in the low 24 bits, kind of hit above */
    u8 pad1C[0x58];
    s32 *nextLimit;     /* 0x74, life below which the next line is spoken */
    s16 wait;           /* 0x78 */
    s16 line;           /* 0x7A */
} Work_8011C260;

#define actor ((Actor_8011C260 *)arg)

/* Takes the hit on the boss's sphere: hits of some kinds take life and flash all sixteen parts, others only
   sound. Plays a sound as life passes each limit. At no life it dies only if the player can be made safe from
   hits, and else keeps 1. Always returns 1. */
s32 Big_actor13_r2_damage_take(void *arg) {
    s32 Pl_invincible_on();
    Work_8011C260 *work = (Work_8011C260 *)((u8 *)arg + 0x440);
    s32 damage;
    s32 i;
    s32 flash;

    damage = work->hit & 0xFFFFFF;
    if (damage != 0) {
        if (work->hit & 0x38000000) {
            actor->lifeBefore = actor->life;
            actor->life -= damage;
            if (actor->life <= 0) {
                if (Pl_invincible_on()) {
                    work->flags &= 0xFFF3;
                    actor->lifeBefore = 0;
                    actor->life = 0;
                    damage = Big_actor_param_tbl[actor->kind][9];
                } else {
                    actor->life = 1;
                }
            }
            if (work->line < 0) {
                if (actor->life < *work->nextLimit) {
                    work->line = 0;
                    work->wait = 0x3C;
                    work->nextLimit++;
                    Sound_call2(0x1E1, (u8 *)actor->pos);
                }
            }
            if (work->line < 3) {
                if (actor->life < (s16)(actor->fullLife / 10) * 7 && !(work->flags & 0x800)) {
                    work->line = 3;
                    work->wait = 0x3C;
                    work->flags |= 0x800;
                    Sound_call2(0x1E5, (u8 *)actor->pos);
                } else if (actor->life < (s16)(actor->fullLife / 10) * 5 && !(work->flags & 0x1000)) {
                    work->line = 3;
                    work->wait = 0x3C;
                    work->flags |= 0x1000;
                    Sound_call2(0x1E6, (u8 *)actor->pos);
                } else if (actor->life < (s16)(actor->fullLife / 10) * 2 && !(work->flags & 0x2000)) {
                    work->line = 3;
                    work->wait = 0x3C;
                    work->flags |= 0x2000;
                    Sound_call2(0x1E7, (u8 *)actor->pos);
                }
            }
            if (work->flags & 8) {
                work->damage += damage;
                if ((work->hit & 0x20000000) || work->damage >= Big_actor_param_tbl[actor->kind][9]) {
                    Sound_call2(0xA2, (u8 *)actor->pos);
                    work->damage = 0;
                }
            } else {
                Sound_call2(0xA0, (u8 *)actor->pos);
            }
            flash = 0x7FFF;
            for (i = 15; i >= 0; i--) {
                actor->parts[i].color = flash;
            }
            actor->reactions |= 2;
        } else {
            Sound_call2(0xA3, (u8 *)actor->pos);
        }
    }
    return 1;
}
#undef actor

extern s32 (*Big_actor16_mode_tbl[])();

/* Each frame: runs the routine for the mode (byte 8: init, play, die) and queues the floor shadow. */
void Big_actor16_main(UpdateActor *actor) {
    Big_actor16_mode_tbl[actor->routine]();
    Shadow_queue_obj(actor, 0x100, 0x200, 0);
}

#include "stage_part_control.h"

extern s8 D_800C1B6B;

/* Mode 0: loads model 0, clears the work block at 0x440, puts the actor at (0, -0x33, 0x400) facing 0
   and starts animation 0. The word at 0x520 is set when Game_work.difficulty is 2 or more; it picks
   the harder row of the attack tables and adds a blast to action 6. Goes to mode 1. */
void Big_actor16_init(UpdateActor *actor) {
    StagePartControl *control;

    actor->flags |= 0x42;
    Obj_model_set((s32)actor, 0);
    Obj_part_scale_init_big(actor);
    control = (StagePartControl *)((u8 *)actor + 0x440);
    func_800177CC(control, (u8 *)actor + 0x520);
    *(s32 *)((u8 *)actor + 0x158) = 0x02000200;
    *(s32 *)((u8 *)actor + 0x15C) = 0x42100200;
    *(s32 *)((u8 *)actor + 0x51C) = 0;
    if (D_800C1B6B >= 2) {
        *(s32 *)((u8 *)actor + 0x520) = 1;
    } else {
        *(s32 *)((u8 *)actor + 0x520) = 0;
    }
    actor->pos.y = -0x33;
    actor->pos.x = 0;
    actor->pos.z = 0x400;
    actor->prevPos = actor->pos;
    actor->fixed.y = 0xFFCD0000;
    actor->fixed.x = 0;
    actor->fixed.z = 0x04000000;
    actor->prevFixed = actor->fixed;
    actor->routine = 1;
    actor->rot.x = 0;
    actor->rot.z = 0;
    *(s32 *)((u8 *)actor + 0x64) = 0;
    *(s32 *)((u8 *)actor + 0x44) = 0;
    *(s32 *)((u8 *)actor + 0x48) = 0;
    actor->rot.y = 0;
    *(s32 *)((u8 *)actor + 0x78) = 0;
    *(s32 *)((u8 *)actor + 0x10) = 0;
    actor->step = 0;
    control->pending = 1;
    control->anim = 0;
    control->animFrame = 0;
    if (control->pending > 0) {
        control->pending = 0;
        Obj_anim_set(actor, control->anim, control->animFrame);
    } else if (control->pending == 0) {
        Obj_anim_step(actor);
    }
}

extern void (*Big_actor16_act_tbl[])(UpdateActor *);

/* Mode 1: keeps last frame's position, takes this frame's damage, runs the action (byte 9), sets or
   steps the animation and adds the body's hit spheres at the current attack level (0x4DC). */
void Big_actor16_play(UpdateActor *actor) {
    StagePartControl *control;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    Big_actor16_damage_take(actor);
    Big_actor16_act_tbl[actor->step](actor);
    control = (StagePartControl *)((u8 *)actor + 0x440);
    if (*(s16 *)((u8 *)actor + 0x4D8) > 0) {
        *(s16 *)((u8 *)actor + 0x4D8) = 0;
        Obj_anim_set(actor, *(s8 *)((u8 *)actor + 0x4DA), *(s8 *)((u8 *)actor + 0x4DB));
    } else if (*(s16 *)((u8 *)actor + 0x4D8) == 0) {
        Obj_anim_step(actor);
    }
    Big_actor16_hit_add(actor, control->effectLevel);
}

RODATA_FILE(07);
/* Mode 2, the death: fades the fog to grey (shot kind 0x33), then for 90 frames puts blasts on three of
   fifteen part positions a frame, scattered by up to 0x80. Turns story flag 0x6C on 10 frames before the
   end. The later steps only count up and the actor is never freed here. */
void Big_actor16_die(u8 *actor) {
    void Hud_alert_mark_off();
    u8 *work = actor + 0x440;

    switch (actor[9]) {
    default:
    case 0: {
        u8 *flash = (u8 *)Shot_alloc();

        if (flash != 0) {
            flash[0] = 1;
            flash[2] = 0x33;
            flash[3] = 0xFC;
            *(s16 *)(flash + 0x14) = 0xC8;
            *(s16 *)(flash + 0x16) = 0xC8;
            *(s16 *)(flash + 0x18) = 0xC8;
            *(s16 *)(flash + 0x1A) = 0x700;
            flash[0xB] = 0x20;
            flash[0xA] = 0;
        }
        Sound_call(0x20C, 0, 0);
        Hud_alert_mark_off();
        *(s16 *)(work + 0xCE) = 0;
        actor[0xB] = 0x5A;
        actor[9]++;
        break;
    }
    case 1: {
        s32 first = *(s16 *)(work + 0xCE) * 3;
        s32 joint;

        for (joint = first; joint < first + 3; joint++) {
            u8 *blast = Effect_alloc();

            if (blast != 0) {
                blast[0] = 5;
                blast[2] = 0x80;
                blast[3] = 2;
                *(ActorVector *)(blast + 0x38) = ((ActorVector *)(actor + 0x180))[joint];
                *(s16 *)(blast + 0x38) += (rand() & 0xFF) - 0x80;
                *(s16 *)(blast + 0x3A) += (rand() & 0xFF) - 0x80;
                *(s16 *)(blast + 0x3C) += (rand() & 0xFF) - 0x80;
            }
        }
        if (++*(s16 *)(work + 0xCE) >= 5) {
            *(s16 *)(work + 0xCE) = 0;
        }
        if (--actor[0xB] == 0) {
            actor[9]++;
        }
        if (actor[0xB] == 10) {
            Sce_flag_on(0x6C);
        }
        break;
    }
    case 2:
        actor[9]++;
        break;
    case 3:
        actor[9]++;
        break;
    case 4:
        actor[9]++;
        break;
    case 5:
        actor[9]++;
        break;
    case 6:
        actor[9]++;
        break;
    case 7:
        actor[9]++;
        break;
    case 8:
        break;
    }
}

/* Action 0: starts a 30 frame fog change (shot kind 0x33, variant 0xFC), waits 30 frames, sets the
   pattern stage (0x4DE) to 0 and goes to action 1. */
void Big_actor16_act_start(u8 *actor) {
    u8 *fade;

    switch (actor[0xA]) {
    case 0:
    default:
        fade = (u8 *)Shot_alloc();
        if (fade != 0) {
            fade[0] = 1;
            fade[2] = 0x33;
            fade[3] = 0xFC;
            *(s16 *)(fade + 0x16) = 0x10;
            *(s16 *)(fade + 0x18) = 0x10;
            *(s16 *)(fade + 0x1A) = 0x500;
            *(s16 *)(fade + 0x14) = 0;
            fade[0xB] = 0x1E;
            fade[0xA] = 0;
        }
        actor[0xB] = 0x1E;
        actor[0xA]++;
        break;
    case 1:
        if (--actor[0xB] == 0) {
            *(s16 *)(actor + 0x4DE) = 0;
            actor[9] = 1;
            actor[0xA] = 0;
            actor[0xB] = 0;
        }
        break;
    }
}

typedef struct {
    u8 pad00[9];
    u8 action;      /* 0x09 */
    u8 stage;       /* 0x0A */
    u8 step;        /* 0x0B */
    u8 pad0C[0x62];
    s16 life;       /* 0x6E */
    u8 pad70[0x40];
    s16 fullLife;   /* 0xB0 */
} Actor_8011CB80;

typedef struct {
    u8 pad00[0x9E];
    s16 pace;       /* 0x9E, also the kind of choice at entry */
    u8 chosen[4];   /* 0xA0, newest first */
} Work_8011CB80;

typedef struct {
    Actor_8011CB80 actor;
    u8 padB2[0x440 - 0xB2];
    Work_8011CB80 work;
} Whole_8011CB80;

/* Action 1: picks the next attack at random and keeps the last four picks. The odds depend on where the
   pattern stands (work 0x9E): 0 after actions 4 to 6 (action 2 or 3 next), else 1, or 2 below half
   life, the only case that can pick action 6. In cases 1 and 2 it rolls up to 16 times to avoid the
   same attack three times in a row. */
void Big_actor16_act_pick(void *arg) {
    Actor_8011CB80 *actor = arg;
    Work_8011CB80 *work = &((Whole_8011CB80 *)arg)->work;
    u32 tries = 0;
    u32 roll;

    work->chosen[3] = work->chosen[2];
    work->chosen[2] = work->chosen[1];
    work->chosen[1] = work->chosen[0];
    switch (work->pace) {
    case 0:
        roll = rand() & 0xF;
        if (roll < 8) {
            work->chosen[0] = 2;
            actor->action = 2;
            actor->stage = 0;
            actor->step = 0;
        } else {
            work->chosen[0] = 3;
            actor->action = 3;
            actor->stage = 0;
            actor->step = 0;
        }
        if (actor->life < actor->fullLife / 2) {
            work->pace = 2;
        } else {
            work->pace = 1;
        }
        break;
    case 1:
    again:
            roll = rand() & 0xF;
            if (roll < 2) {
                work->chosen[0] = 2;
                actor->action = 2;
                actor->stage = 0;
                actor->step = 0;
                if (actor->life < actor->fullLife / 2) {
                    work->pace = 2;
                } else {
                    work->pace = 1;
                }
            } else if (roll < 3) {
                work->chosen[0] = 3;
                actor->action = 3;
                actor->stage = 0;
                actor->step = 0;
                if (actor->life < actor->fullLife / 2) {
                    work->pace = 2;
                } else {
                    work->pace = 1;
                }
            } else if (roll < 9) {
                work->chosen[0] = 4;
                actor->action = 4;
                actor->stage = 0;
                actor->step = 0;
                work->pace = 0;
            } else {
                work->chosen[0] = 5;
                actor->action = 5;
                actor->stage = 0;
                actor->step = 0;
                work->pace = 0;
            }
            if (work->chosen[1] != work->chosen[0] || work->chosen[2] != work->chosen[1]) {
                break;
            }
            tries++;
        if (tries < 16) {
            goto again;
        }
        break;
    case 2:
    retry:
            roll = rand() & 0xF;
            if (roll < 3) {
                work->chosen[0] = 2;
                actor->action = 2;
                actor->stage = 0;
                actor->step = 0;
                if (actor->life < actor->fullLife / 2) {
                    work->pace = 2;
                } else {
                    work->pace = 1;
                }
            } else if (roll < 8) {
                work->chosen[0] = 4;
                actor->action = 4;
                actor->stage = 0;
                actor->step = 0;
                work->pace = 0;
            } else if (roll < 10) {
                work->chosen[0] = 5;
                actor->action = 5;
                actor->stage = 0;
                actor->step = 0;
                work->pace = 0;
            } else {
                work->chosen[0] = 6;
                actor->action = 6;
                actor->stage = 0;
                actor->step = 0;
                work->pace = 0;
            }
            if (work->chosen[1] != work->chosen[0] || work->chosen[2] != work->chosen[1]) {
                break;
            }
            tries++;
        if (tries < 16) {
            goto retry;
        }
        break;
    }
}

typedef struct {
    s16 x, y, z, pad;
} Vec_8011CE4C;

typedef struct {
    s32 x, y, z, pad;
} Fixed_8011CE4C;

typedef struct {
    u8 flags, pad1, kind;
    u8 pad3[9 - 3];
    u8 action, step, count;
    u8 padC[0xF - 0xC];
    u8 options;
    u8 pad10[0x14 - 0x10];
    Vec_8011CE4C pos;
    Fixed_8011CE4C fixed;
    u8 pad2C[0x4C - 0x2C];
    s16 speed, rise;
    u8 pad50[0x54 - 0x50];
    Vec_8011CE4C rot;
    u8 pad5C[0x64 - 0x5C];
    s16 turnStep, turn;
    u8 pad68[0xA4 - 0x68];
    u8 frame;
    u8 padA5[0xA7 - 0xA5];
    s8 seqCode;
    u8 padA8[0xAC - 0xA8];
    u8 anim;
    u8 padAD[0x180 - 0xAD];
    Vec_8011CE4C joints[16];
} Actor_8011CE4C;

/* State kept behind the common actor part. */
typedef struct {
    Vec_8011CE4C target;
    u8 pad8[0x98 - 8];
    s16 active;
    u8 pose, poseStep;
    s16 trail;
    u8 pad9E[0xC8 - 0x9E];
    s16 timer;
} Work_8011CE4C;

typedef struct {
    u8 type, x1, kind, x3;
    u8 pad4[0xD - 4];
    u8 xD, xE;
    u8 padF[0x38 - 0xF];
    Vec_8011CE4C pos;
} Effect_8011CE4C;

#define TURN_8011CE4C ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)

/* Action 2, a charge: turns to where the player stood, lowers itself and runs forward (turning after
   the player for the first 9 frames) until it leaves the arena, leaving effect 0x1D at parts 11 and 15.
   Then rises, turns to face away from the middle and backs up into the middle. Goes to action 1. */
void Big_actor16_act_charge(void *arg) {
    extern s8 Big_actor16_charge_y_tbl[];
    s32 St1A_arena_inner_check();
    s32 Big_actor16_middle_check();
    Actor_8011CE4C *actor = arg;
    Work_8011CE4C *work = (Work_8011CE4C *)((u8 *)arg + 0x440);
    Effect_8011CE4C *effect;
    Vec_8011CE4C goal;
    s32 turn;

    switch (actor->step) {
    default:
    case 0:
        work->target = *(Vec_8011CE4C *)&Player_pos;
        actor->step++;
        break;
    case 1:
        turn = TURN_8011CE4C(&actor->pos, &work->target, actor->rot.y & 0xFFF, 0x80);
        if (turn == 0) {
            work->active = 1;
            work->pose = 1;
            work->poseStep = 0;
            if (!(rand() & 3)) {
                Sound_call2(0x1FC, (u8 *)&actor->pos);
            }
            Sound_call2(0x1EB, (u8 *)&actor->pos);
            actor->step++;
        } else {
            actor->rot.y += turn;
        }
        break;
    case 2:
        actor->rot.y += TURN_8011CE4C(&actor->pos, &Player_pos, actor->rot.y & 0xFFF, 0x80);
        actor->pos.y += Big_actor16_charge_y_tbl[actor->frame];
        actor->fixed.y = actor->pos.y << 16;
        if (actor->seqCode < 0) {
            work->active = 1;
            work->pose = 2;
            work->poseStep = 0;
            actor->step++;
        }
        break;
    case 3:
        if (actor->seqCode < 0) {
            Sound_call2(0x1EC, (u8 *)&actor->pos);
            work->active = 1;
            work->pose = 3;
            work->poseStep = 0;
            work->trail = 1;
            work->timer = 0;
            actor->step++;
        }
        break;
    case 4:
        if (++work->timer < 10) {
            actor->rot.y += TURN_8011CE4C(&actor->pos, &Player_pos, actor->rot.y & 0xFFF, 0x20);
        }
        Obj_move_by_heading(actor, 0x400, 0, 0);
        if (St1A_arena_inner_check(&actor->pos) == 0) {
            Sound_call2(0x1ED, (u8 *)&actor->pos);
            actor->step++;
        }
        effect = Effect_alloc();
        if (effect != 0) {
            effect->type = 5;
            effect->kind = 0x1D;
            effect->xE = 1;
            effect->xD = 0;
            effect->x3 = 0x22;
            if (*(u16 *)0x1F800002 & 1) {
                effect->pos = actor->joints[11];
            } else {
                effect->pos = actor->joints[15];
            }
            effect->pos.y = -0x1F;
        }
        break;
    case 5:
        work->active = 1;
        work->pose = 4;
        work->poseStep = 0;
        work->trail = 0;
        actor->step++;
        break;
    case 6:
        actor->pos.y -= 10;
        if (actor->pos.y < -0x32) {
            actor->pos.y = -0x33;
        }
        actor->fixed.y = actor->pos.y << 16;
        goal.x = actor->pos.x * 2;
        goal.y = actor->pos.y;
        goal.z = actor->pos.z * 2 - 0x400;
        turn = TURN_8011CE4C(&actor->pos, &goal, actor->rot.y & 0xFFF, 0x80);
        if (actor->seqCode < 0 && turn == 0 && actor->pos.y == -0x33) {
            work->active = 1;
            work->pose = 0;
            work->poseStep = 0;
            actor->step++;
        } else {
            actor->rot.y += turn;
        }
        break;
    case 7:
        Obj_move_by_heading(actor, -0x1E0, 0, 0);
        if (Big_actor16_middle_check(&actor->pos) != 0) {
            actor->step++;
        }
        break;
    case 8:
        actor->action = 1;
        actor->step = 0;
        actor->count = 0;
        break;
    }
}
#undef TURN_8011CE4C

typedef struct {
    s16 x, y, z, w;
} Vec_8011D240;
typedef struct {
    s32 x, y, z, w;
} Fixed_8011D240;
typedef struct {
    /* 0x00 */ Vec_8011D240 goal;
    /* 0x08 */ u8 pad8[0x90];
    /* 0x98 */ s16 active;
    /* 0x9A */ u8 pose;
    /* 0x9B */ u8 poseStep;
    /* 0x9C */ s16 blend;
    /* 0x9E */ u8 pad9E[6];
    /* 0xA4 */ s16 jumps;
    /* 0xA6 */ s16 unkA6;
    /* 0xA8 */ Vec_8011D240 start;
    /* 0xB0 */ Fixed_8011D240 inward;
    /* 0xC0 */ s16 airTime;
    /* 0xC2 */ s16 padC2;
    /* 0xC4 */ s16 heading;
} Work_8011D240;
typedef struct {
    /* 0x000 */ u8 pad0[9];
    /* 0x009 */ u8 step;
    /* 0x00A */ u8 substep;
    /* 0x00B */ u8 unkB;
    /* 0x00C */ u8 padC[8];
    /* 0x014 */ Vec_8011D240 pos;
    /* 0x01C */ Fixed_8011D240 fixed;
    /* 0x02C */ u8 pad2C[0x2A];
    /* 0x056 */ s16 angle;
    /* 0x058 */ u8 pad58[0x30];
    /* 0x088 */ s32 model;
    /* 0x08C */ u8 pad8C[0x18];
    /* 0x0A4 */ u8 frame;
    /* 0x0A5 */ u8 padA5[2];
    /* 0x0A7 */ s8 playing;
    /* 0x0A8 */ u8 padA8[0x150];
    /* 0x1F8 */ Vec_8011D240 hand;
    /* 0x200 */ u8 pad200[0x220];
    /* 0x420 */ Fixed_8011D240 matrix[2];
    /* 0x440 */ Work_8011D240 work;
} Actor_8011D240;
typedef struct {
    /* 0x00 */ u8 kind;
    /* 0x01 */ u8 pad1;
    /* 0x02 */ u8 type;
    /* 0x03 */ u8 sub;
    /* 0x04 */ u8 pad4[0x84];
    /* 0x88 */ s32 model;
    /* 0x8C */ Fixed_8011D240 matrix[2];
    /* 0xAC */ Vec_8011D240 pos;
} Effect_8011D240;

#define TURN(to, rate) ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, to, actor->angle & 0xFFF, rate)
#define SOUND(id) Sound_call2(id, (u8 *)&actor->pos)
#define PLAYER (*(Vec_8011D240 *)&Player_pos)

/* Action 3, jump attack: turns to the player and jumps in an arc of 20 frames at the player, or, when the
   player is outside the arena, at a point 100 units from the player toward the middle. A landing in
   the middle ends it, after fading copies of part 15 and a rise to hover height. Otherwise it jumps
   again: once more at the player, then at the middle. */
void Big_actor16_act_jump(Actor_8011D240 *actor) {
    extern s8 Big_actor16_jump_y_tbl[];
    s32 Big_actor16_arena_outer_check(s16 *point);
    s32 Big_actor16_middle_check(void *arg0);
    s32 Big_actor16_rise_move(u8 *work, s32 delta);
    void VectorNormalS();
    Work_8011D240 *work = &actor->work;
    Effect_8011D240 *effect;
    Vec_8011D240 delta;
    s32 turn;
    s32 time;

    switch (actor->substep) {
    case 0:
    default:
        work->jumps = 0;
        work->unkA6 = 0;
        actor->substep++;
        break;
    case 1:
        work->goal = PLAYER;
        actor->substep++;
        break;
    case 2:
        turn = TURN(&work->goal, 0x80);
        if (turn != 0) {
            actor->angle += turn;
        } else {
            if ((rand() & 3) == 0) {
                SOUND(0x200);
            }
            work->active = 1;
            work->pose = 0x11;
            work->poseStep = 0;
            actor->substep++;
        }
        break;
    case 3:
        if (actor->frame >= 0x10) {
            actor->angle += TURN(&Player_pos, 0x80);
            if (actor->frame == 0x10) {
                SOUND(0x1EE);
                delta.x = work->goal.x - actor->pos.x;
                delta.y = work->goal.y - actor->pos.y;
                delta.z = work->goal.z - actor->pos.z;
                SquareRoot0(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
                work->start = actor->pos;
                work->airTime = 0;
                work->heading = actor->angle + TURN(&work->goal, 0x800);
            } else {
                work->airTime++;
                if (work->airTime >= 0x14) {
                    work->jumps++;
                    if (Big_actor16_middle_check(&actor->pos) != 0) {
                        SOUND(0x1F0);
                        work->active = 1;
                        work->pose = 0x12;
                        work->poseStep = 0;
                        Swing_Camera2(0x28, 0x64, 0xFA0, &actor->pos);
                        work->blend = 2;
                        actor->substep++;
                    } else if (work->jumps == 2) {
                        SOUND(0x1EF);
                        work->active = 1;
                        work->pose = 0x13;
                        work->poseStep = 0;
                        Swing_Camera2(0x28, 0x64, 0xFA0, &actor->pos);
                        work->blend = 2;
                        actor->substep = 6;
                    } else {
                        SOUND(0x1EF);
                        work->active = 1;
                        work->pose = 0x13;
                        work->poseStep = 0;
                        Swing_Camera2(0x28, 0x64, 0xFA0, &actor->pos);
                        work->blend = 2;
                        actor->substep = 5;
                    }
                }
                time = work->airTime;
                actor->fixed.x = ((work->goal.x * time + work->start.x * (0x14 - time)) / 0x14) << 16;
                actor->fixed.z = ((work->goal.z * time + work->start.z * (0x14 - time)) / 0x14) << 16;
                actor->fixed.y = time * 0x70000 * time - time * 0x8C0000 - 0x10000;
                actor->pos.x = actor->fixed.x >> 16;
                actor->pos.y = actor->fixed.y >> 16;
                actor->pos.z = actor->fixed.z >> 16;
            }
        } else {
            if (Big_actor16_arena_outer_check((s16 *)&Player_pos) != 0) {
                work->goal = PLAYER;
            } else {
                work->inward.x = -PLAYER.x;
                work->inward.y = PLAYER.y;
                work->inward.z = 0x400 - PLAYER.z;
                VectorNormalS(&work->inward, &delta);
                work->goal.x = PLAYER.x + ((delta.x * 0x19) >> 10);
                work->goal.y = PLAYER.y + ((delta.y * 0x19) >> 10);
                work->goal.z = PLAYER.z + ((delta.z * 0x19) >> 10);
            }
            actor->pos.y += Big_actor16_jump_y_tbl[actor->frame];
            actor->fixed.y = actor->pos.y << 16;
            actor->angle += TURN(&work->goal, 0x80);
        }
        break;
    case 4:
        if (actor->frame < 0x18) {
            effect = (Effect_8011D240 *)Shot_alloc();
            if (effect != NULL) {
                effect->kind = 1;
                effect->type = 0x33;
                effect->sub = 0xFF;
                effect->model = actor->model;
                effect->pos = actor->hand;
                effect->pos.w = 0xF;
                effect->matrix[0] = actor->matrix[0];
                effect->matrix[1] = actor->matrix[1];
            }
        }
        if (Big_actor16_rise_move((u8 *)actor, -5) != 0 && actor->playing < 0) {
            work->active = 1;
            work->pose = 0;
            work->poseStep = 0;
            work->blend = 0;
            actor->substep = 0xF;
        }
        break;
    case 5:
        if (Big_actor16_arena_outer_check((s16 *)&Player_pos) != 0) {
            work->goal = PLAYER;
        } else {
            work->inward.x = -PLAYER.x;
            work->inward.y = PLAYER.y;
            work->inward.z = 0x400 - PLAYER.z;
            VectorNormalS(&work->inward, &delta);
            work->goal.x = PLAYER.x + ((delta.x * 0x19) >> 10);
            work->goal.y = PLAYER.y + ((delta.y * 0x19) >> 10);
            work->goal.z = PLAYER.z + ((delta.z * 0x19) >> 10);
        }
        actor->angle += TURN(&work->goal, 0x80);
        Big_actor16_rise_move((u8 *)actor, 0);
        if (actor->playing < 0) {
            work->active = 1;
            work->pose = 0;
            work->poseStep = 0x10;
            actor->substep = 3;
        }
        break;
    case 6:
        work->goal.x = 0;
        work->goal.y = -1;
        work->goal.z = 0x400;
        actor->angle += TURN(&work->goal, 0x80);
        Big_actor16_rise_move((u8 *)actor, 0);
        if (actor->playing < 0) {
            work->active = 1;
            work->pose = 0;
            work->poseStep = 0x10;
            actor->substep = 3;
        }
        break;
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
        break;
    case 15:
        actor->step = 1;
        actor->substep = 0;
        actor->unkB = 0;
        break;
    }
}
#undef TURN
#undef SOUND
#undef PLAYER

/* Action 4: turns to the player, lowers itself, and on even animation frames 2 to 10 sends a shot of
   kind 0x32, variant 3, along the floor from part 11, heading away from the body through that part.
   Then rises back to hover height and goes to action 1. */
void Big_actor16_act_ground_shot(u8 *actor) {
    typedef struct { s16 x, y, z, w; } Pos_8011DA38;
    typedef struct { s32 x, y, z, w; } Fixed_8011DA38;
    extern u8 Big_actor16_ground_shot_y_tbl[];
    void VectorNormalS();
    s32 Big_actor16_rise_move();
    u8 *work = actor + 0x440;
    Fixed_8011DA38 toward;

    switch (actor[0xA]) {
    default:
    case 0:
        *(Pos_8011DA38 *)work = *(Pos_8011DA38 *)&Player_pos;
        actor[0xA]++;
        break;
    case 1: {
        u8 *pos = actor + 0x14;
        s32 turn = ((s32 (*)())Vec_turn_step)(pos, work, *(u16 *)(actor + 0x56) & 0xFFF, 0x80);

        if (turn != 0) {
            *(u16 *)(actor + 0x56) += turn;
        } else {
            Sound_call2(0x1F1, pos);
            *(s16 *)(work + 0x98) = 1;
            work[0x9A] = 5;
            work[0x9B] = 0;
            actor[0xA]++;
        }
        break;
    }
    case 2: {
        u8 *pos = actor + 0x14;

        *(u16 *)(actor + 0x56) += ((s32 (*)())Vec_turn_step)(pos, &Player_pos, *(u16 *)(actor + 0x56) & 0xFFF, 0x80);
        *(s16 *)(actor + 0x16) += (s8)Big_actor16_ground_shot_y_tbl[actor[0xA4]];
        *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
        if (*(s8 *)(actor + 0xA7) < 0) {
            Sound_call2(0x1FF, pos);
            Sound_call2(0x1F2, pos);
            *(s16 *)(work + 0x98) = 1;
            work[0x9A] = 6;
            work[0x9B] = 0;
            actor[0xA]++;
        }
        break;
    }
    case 3:
        if (actor[0xA4] == 2) {
            Sound_call2(0x1F3, actor + 0x14);
        }
        if (actor[0xA4] >= 2 && actor[0xA4] < 0xB && !(actor[0xA4] & 1)) {
            u8 *shot = (u8 *)Shot_alloc();

            if (shot != NULL) {
                shot[0] = 1;
                shot[2] = 0x32;
                shot[3] = 3;
                toward.x = *(s16 *)(actor + 0x1D8) - *(s16 *)(actor + 0x14);
                toward.y = 0;
                toward.z = *(s16 *)(actor + 0x1DC) - *(s16 *)(actor + 0x18);
                VectorNormalS(&toward, shot + 0x44);
                *(Pos_8011DA38 *)(shot + 0x14) = *(Pos_8011DA38 *)(actor + 0x1D8);
                *(s16 *)(shot + 0x16) = -2;
            }
        }
        if (*(s8 *)(actor + 0xA7) < 0) {
            *(s16 *)(work + 0x98) = 1;
            work[0x9A] = 7;
            work[0x9B] = 0;
            actor[0xA]++;
        }
        break;
    case 4:
        if (*(s8 *)(actor + 0xA7) < 0) {
            *(s16 *)(work + 0x98) = 1;
            work[0x9A] = 0;
            work[0x9B] = 0;
            actor[0xA]++;
        }
        break;
    case 5:
        if (Big_actor16_rise_move(actor, -5)) {
            actor[9] = 1;
            actor[0xA] = 0;
            actor[0xB] = 0;
        }
        break;
    case 6:
    case 7:
    case 8:
        break;
    }
}

extern s16 D_800B5558;

typedef struct {
    ActorVector target;
    u8 pad8[0x98 - 8];
    s16 active;
    u8 pose, poseStep;
    u8 pad9C[0xD8 - 0x9C];
    u8 *beam;
} BeamWork_8011DCD8;

typedef struct {
    u8 pad0[9];
    u8 step, substep, xB;
    u8 padC[0x14 - 0xC];
    ActorVector pos;
    u8 pad1C[0x56 - 0x1C];
    s16 angle;
    u8 pad58[0xA4 - 0x58];
    u8 seq0, xA5, xA6;
    s8 seqCode;
    u8 padA8[0x440 - 0xA8];
    BeamWork_8011DCD8 work;
} BeamActor_8011DCD8;

/* Action 5: turns to where the player stood and makes shot kind 0x33, variant 1, which follows this
   actor's part 15 while it grows. On animation frame 9 it sets the shot's byte 0xC, which fires it at
   the player's part 0. Goes to action 1. */
void Big_actor16_act_shoot(BeamActor_8011DCD8 *actor) {
    BeamWork_8011DCD8 *work = &actor->work;
    u8 *ball;
    s32 turn;
    s32 unused[4];

    switch (actor->substep) {
    case 0:
    default:
        work->target = *(ActorVector *)&Player_pos;
        actor->substep++;
        break;
    case 1:
        turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, &work->target, actor->angle & 0xFFF, 0x80);
        if (turn != 0) {
            actor->angle += turn;
        } else {
            work->active = 1;
            work->pose = 0xF;
            work->poseStep = 0;
            actor->substep++;
            ball = (u8 *)Shot_alloc();
            if (ball != 0) {
                work->beam = ball;
                ball[0] = 1;
                ball[2] = 0x33;
                ball[3] = 1;
                *(void **)(ball + 0xB8) = &D_800B5558;
                *(void **)(ball + 0xD4) = actor;
            }
        }
        break;
    case 2:
        actor->angle += Vec_turn_step(&actor->pos, &Player_pos, actor->angle & 0xFFF, 0x80);
        if (actor->seqCode < 0) {
            work->active = 1;
            work->pose = 0x10;
            work->poseStep = 0;
            actor->substep++;
        }
        break;
    case 3:
        if (actor->seq0 == 9) {
            Sound_call2(0x1FD, (u8 *)&actor->pos);
            work->beam[0xC] = 1;
        }
        if (actor->seqCode < 0) {
            work->active = 1;
            work->pose = 0;
            work->poseStep = 0;
            actor->substep++;
        }
        break;
    case 4:
        actor->step = 1;
        actor->substep = 0;
        actor->xB = 0;
        break;
    case 5:
    case 6:
    case 7:
    case 8:
        break;
    }
}

typedef struct {
    s16 x, y, z, pad;
} Vec8011DE9C;

typedef struct {
    u8 kind;
    u8 pad1;
    u8 type;
    u8 sub;
    u8 pad4[9];
    s8 fade;
    u8 on;
    s8 glow;
    u8 pad10[0x28];
    Vec8011DE9C pos;
} Fx8011DE9C;

typedef struct {
    u8 kind;
    u8 pad1;
    u8 type;
    u8 sub;
    u8 pad4[6];
    u8 step;
    u8 life;
    u8 padC[8];
    Vec8011DE9C v;
} Flash8011DE9C;

typedef struct {
    Vec8011DE9C goal;
    u8 pad8[0x90];
    s16 timer;
    u8 motion;
    u8 frame;
    u8 pad9C[0x30];
    s16 count;
    u8 padCE[2];
    Fx8011DE9C *fx;
    u8 padD4[0xC];
    s32 burst;
} Work8011DE9C;

typedef struct {
    u8 pad0[9];
    u8 mode;
    u8 step;
    u8 sub;
    u8 padC[8];
    Vec8011DE9C pos;
    s32 fixedX;
    s32 fixedY;
    u8 pad24[0x32];
    s16 angle;
    u8 pad58[0x4C];
    u8 anim;
    u8 padA5[2];
    s8 done;
    u8 padA8[0x130];
    Vec8011DE9C left;
    u8 pad1E0[0x18];
    Vec8011DE9C right;
    u8 pad200[0x240];
    Work8011DE9C work;
} Actor8011DE9C;

#define TURN8011DE9C ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)

/* Action 6: turns to the player and, holding a glowing effect 0x1D between parts 11 and 15, sends shots
   of kind 0x32, variant 0, up from there, under a red fog. Then, at the end of each of ten animations,
   one shot drops over the player. Rises back to hover height and goes to action 1. */
void Big_actor16_act_rain(void *arg) {
    extern s16 D_800BAEB0[];
    extern u8 Big_actor16_rain_y_tbl[];
    s32 Big_actor16_rise_move(u8 *work, s32 delta);
    void Big_actor16_falling_shot_spawn(void);
    Actor8011DE9C *actor = arg;
    Work8011DE9C *work = &actor->work;
    Vec8011DE9C *pos;
    Fx8011DE9C *p;
    Flash8011DE9C *q;
    s16 *table;
    s32 i;
    s32 n;

    switch (actor->step) {
        default:
        case 0:
        case 10:
            work->goal = *(Vec8011DE9C *)&Player_pos;
            actor->step++;
            break;
        case 1:
            pos = &actor->pos;
            n = TURN8011DE9C(pos, work, actor->angle & 0xFFF, 0x80);
            if (n != 0) {
                actor->angle += n;
                break;
            }
            work->fx = Effect_alloc();
            if (work->fx != NULL) {
                work->fx->kind = 5;
                work->fx->type = 0x1D;
                work->fx->fade = -0x80;
                work->fx->on = 1;
                work->fx->glow = 1;
                work->fx->sub = 3;
                work->fx->pos.x = (actor->left.x + actor->right.x) >> 1;
                work->fx->pos.y = (actor->left.y + actor->right.y) >> 1;
                work->fx->pos.z = (actor->left.z + actor->right.z) >> 1;
            }
            Sound_call2(0x1FE, (u8 *)pos);
            Sound_call2(0x1F7, (u8 *)pos);
            work->timer = 1;
            work->motion = 8;
            work->frame = 0;
            actor->step++;
            work->count = 0;
            break;
        case 2:
            i = 0;
            work->count++;
            table = Sin64_tbl;
            n = rand() & 0x3F;
            do {
                p = Effect_alloc();
                if (p != NULL) {
                    p->kind = 5;
                    p->type = 0x1D;
                    p->fade = 3;
                    p->on = 1;
                    p->sub = 0x22;
                    p->pos.x = actor->pos.x + ((table[n] * 0x100) >> 12);
                    p->pos.y = -0x1F - (rand() & 0x3F);
                    p->pos.z = actor->pos.z + ((D_800BAEB0[n] * 0x100) >> 12);
                    n = (n + 0x15) & 0x3F;
                }
                i++;
            } while (i < 2);
            if (work->burst != 0 && work->count == 0x50) {
                p = Effect_alloc();
                if (p != NULL) {
                    p->kind = 5;
                    p->type = 0x80;
                    p->sub = 6;
                    p->glow = 3;
                    p->pos = actor->pos;
                    p->pos.y = -1;
                }
            }
            if (actor->anim >= 0x2B) {
                if (actor->anim == 0x2B) {
                    Sound_call2(0x1F8, (u8 *)&actor->pos);
                    q = (Flash8011DE9C *)Shot_alloc();
                    if (q != NULL) {
                        q->kind = 1;
                        q->type = 0x33;
                        q->sub = 0xFC;
                        q->v.x = 0xFF;
                        q->v.y = 0x10;
                        q->v.z = 0x10;
                        q->v.pad = 0x500;
                        q->life = 0x1E;
                        q->step = 0;
                    }
                }
                if (actor->anim == 0x30) {
                    p = Effect_alloc();
                    if (p != NULL) {
                        p->kind = 5;
                        p->type = 0x80;
                        p->sub = 6;
                        p->glow = 3;
                        p->pos = actor->pos;
                        p->pos.y = -1;
                    }
                }
                work->fx->pos.x = (actor->left.x + actor->right.x) >> 1;
                work->fx->pos.y = ((actor->left.y + actor->right.y) >> 1) - 0x64;
                work->fx->pos.z = (actor->left.z + actor->right.z) >> 1;
                work->fx->glow += 0xA;
                if ((u8)work->fx->glow >= 0xDC) {
                    work->fx->glow = 0xDC;
                }
                if (*(u16 *)0x1F800002 & 1) {
                    q = (Flash8011DE9C *)Shot_alloc();
                    if (q != NULL) {
                        q->kind = 1;
                        q->type = 0x32;
                        q->sub = 0;
                        q->v = work->fx->pos;
                    }
                }
            }
            actor->angle += TURN8011DE9C(&actor->pos, &Player_pos, actor->angle & 0xFFF, 0x80);
            actor->pos.y += (s8)Big_actor16_rain_y_tbl[actor->anim];
            actor->fixedY = actor->pos.y << 16;
            if (actor->done < 0 && work->count >= 0x5B) {
                q = (Flash8011DE9C *)Shot_alloc();
                if (q != NULL) {
                    q->kind = 1;
                    q->type = 0x33;
                    q->sub = 0xFC;
                    q->v.y = 0x10;
                    q->v.z = 0x10;
                    q->v.pad = 0x3E8;
                    q->v.x = 0;
                    q->life = 0x1E;
                    q->step = 0;
                }
                Sound_call(0x20C, 0, 0);
                work->timer = 1;
                work->motion = 9;
                work->frame = 0;
                actor->step++;
            }
            break;
        case 3:
            if (actor->anim < 8) {
                work->fx->pos.x = (actor->left.x + actor->right.x) >> 1;
                work->fx->pos.y = ((actor->left.y + actor->right.y) >> 1) - 0x64;
                work->fx->pos.z = (actor->left.z + actor->right.z) >> 1;
                work->fx->fade -= 0x10;
            } else if (actor->anim == 8) {
                Effect_free(work->fx);
            }
            actor->angle += TURN8011DE9C(&actor->pos, &Player_pos, actor->angle & 0xFFF, 0x80);
            if (actor->done < 0) {
                Big_actor16_falling_shot_spawn();
                work->timer = 1;
                work->motion = 0xA;
                work->frame = 0;
                actor->step++;
            }
            break;
        case 4:
            actor->angle += TURN8011DE9C(&actor->pos, &Player_pos, actor->angle & 0xFFF, 0x80) - 0x40;
            if (actor->done < 0) {
                Big_actor16_falling_shot_spawn();
                work->timer = 1;
                work->motion = 0xC;
                work->frame = 0;
                Swing_Camera2(0x1E, 0x64, 0xFA0, &actor->right);
                actor->step++;
            }
            break;
        case 5:
            actor->angle += TURN8011DE9C(&actor->pos, &Player_pos, actor->angle & 0xFFF, 0x80) + 0x40;
            if (actor->done < 0) {
                Big_actor16_falling_shot_spawn();
                work->timer = 1;
                work->motion = 0xB;
                work->frame = 0;
                Swing_Camera2(0x1E, 0x64, 0xFA0, &actor->left);
                actor->step++;
            }
            break;
        case 6:
            actor->angle += TURN8011DE9C(&actor->pos, &Player_pos, actor->angle & 0xFFF, 0x80) - 0x40;
            if (actor->done < 0) {
                Big_actor16_falling_shot_spawn();
                work->timer = 1;
                work->motion = 0xC;
                work->frame = 0;
                Swing_Camera2(0x1E, 0x64, 0xFA0, &actor->right);
                actor->step++;
            }
            break;
        case 7:
            actor->angle += TURN8011DE9C(&actor->pos, &Player_pos, actor->angle & 0xFFF, 0x80) + 0x40;
            if (actor->done < 0) {
                Big_actor16_falling_shot_spawn();
                work->timer = 1;
                work->motion = 0xB;
                work->frame = 0;
                Swing_Camera2(0x1E, 0x64, 0xFA0, &actor->left);
                actor->step++;
            }
            break;
        case 8:
            actor->angle += TURN8011DE9C(&actor->pos, &Player_pos, actor->angle & 0xFFF, 0x80) - 0x40;
            if (actor->done < 0) {
                Big_actor16_falling_shot_spawn();
                work->timer = 1;
                work->motion = 0xC;
                work->frame = 0;
                Swing_Camera2(0x1E, 0x64, 0xFA0, &actor->right);
                actor->step++;
            }
            break;
        case 9:
            actor->angle += TURN8011DE9C(&actor->pos, &Player_pos, actor->angle & 0xFFF, 0x80) + 0x40;
            if (actor->done < 0) {
                Big_actor16_falling_shot_spawn();
                work->timer = 1;
                work->motion = 0xB;
                work->frame = 0;
                Swing_Camera2(0x1E, 0x64, 0xFA0, &actor->left);
                actor->step++;
            }
            break;
        case 11:
            actor->angle += TURN8011DE9C(&actor->pos, &Player_pos, actor->angle & 0xFFF, 0x80) - 0x40;
            if (actor->done < 0) {
                Big_actor16_falling_shot_spawn();
                work->timer = 1;
                work->motion = 0xC;
                work->frame = 0;
                Swing_Camera2(0x1E, 0x64, 0xFA0, &actor->right);
                actor->step++;
            }
            break;
        case 12:
            actor->angle += TURN8011DE9C(&actor->pos, &Player_pos, actor->angle & 0xFFF, 0x80) + 0x40;
            if (actor->done < 0) {
                Big_actor16_falling_shot_spawn();
                work->timer = 1;
                work->motion = 0xB;
                work->frame = 0;
                Swing_Camera2(0x1E, 0x64, 0xFA0, &actor->left);
                actor->step++;
            }
            break;
        case 13:
            actor->angle += TURN8011DE9C(&actor->pos, &Player_pos, actor->angle & 0xFFF, 0x80) - 0x40;
            if (actor->done < 0) {
                Big_actor16_falling_shot_spawn();
                work->timer = 1;
                work->motion = 0xC;
                work->frame = 0;
                Swing_Camera2(0x1E, 0x64, 0xFA0, &actor->right);
                actor->step++;
            }
            break;
        case 14:
            actor->angle += TURN8011DE9C(&actor->pos, &Player_pos, actor->angle & 0xFFF, 0x80) + 0x40;
            if (actor->done < 0) {
                work->timer = 1;
                work->motion = 0xE;
                work->frame = 0;
                Swing_Camera2(0x1E, 0x64, 0xFA0, &actor->left);
                actor->step++;
            }
            break;
        case 15:
            if (actor->done < 0) {
                work->timer = 1;
                work->motion = 0;
                work->frame = 0;
                actor->step++;
            }
            break;
        case 16:
            if (Big_actor16_rise_move((u8 *)actor, -5) != 0) {
                actor->mode = 1;
                actor->step = 0;
                actor->sub = 0;
            }
            break;
    }
}

#undef TURN8011DE9C

/* Action 7: set when the life runs out. Puts the actor in mode 2, the death. */
void Big_actor16_act_die(void *actor) {
    M2C_FIELD(actor, s8 *, 8) = 2;
    M2C_FIELD(actor, s8 *, 9) = 0;
    M2C_FIELD(actor, s8 *, 0xA) = 0;
    M2C_FIELD(actor, s8 *, 0xB) = 0;
}

/* Returns 1 when the point's x and z lie inside an octagon centred on x 0, z 0x400 (half width 0x537). The boss
   routines use it to tell whether the player or the boss itself is inside the arena. */
s32 St1A_arena_inner_check(s16 *point) {
    s32 x = point[0];
    s32 z = point[2] - 0x400;

    if (x < 0x538 && z < 0x538 && x >= -0x537 && z >= -0x537 && z < x + 0x8E5 && z < -x + 0x8E5 &&
           x - 0x8E5 < z && -x - 0x8E5 < z) {
        return 1;
    }
    return 0;
}

/* 1 if the point is inside the wider of the two eight sided areas around (0, 0x400): within 0x59B on
   x and z, with the corners cut. The jump attack aims straight at a player inside it. */
s32 Big_actor16_arena_outer_check(s16 *point) {
    s32 x = point[0];
    s32 z = point[2] - 0x400;

    if (x < 0x59c && z < 0x59c && x >= -0x59b && z >= -0x59b && z < x + 0x973 && z < -x + 0x973 &&
           x - 0x973 < z && -x - 0x973 < z) {
        return 1;
    }
    return 0;
}

/* 1 if the point is less than 900 from (0, 0x400) on the floor plane, the middle of the arena. */
s32 Big_actor16_middle_check(void *point) {
    s16 x;
    s32 dz;

    x = M2C_FIELD(point, s16 *, 0);
    dz = M2C_FIELD(point, s16 *, 4) - 0x400;
    return ((x * x) + (dz * dz)) <= 0xC5C0F;
}

typedef struct { s16 x, y, z, w; } StageLimbOffset;
typedef struct { s16 x, y, z; u8 kind; u8 bone; } StageLimbGlow;

typedef struct { u8 pad0[0x180]; StageLimbOffset bone[1]; } StageLimbBody;

extern StageLimbGlow Big_actor16_hit_point_tbl[];
extern s32 D_80133020[][4];
extern s32 D_80133040[][4];

/* Adds the 18 hit spheres of the body, each at an offset from one part, with their hit words in the work
   block. The attack word comes from one table for the first 8 spheres and another for the last 10,
   picked by the flag at work 0xE0 and by the attack level. Draws nothing. */
void Big_actor16_hit_add(u8 *actor, s32 level) {
    u8 *work = actor + 0x440;
    s32 i;
    StageLimbOffset pos;

    for (i = 0; i < 8; i++) {
        ApplyMatrixSV(actor + 0x240 + Big_actor16_hit_point_tbl[i].bone * 32, &Big_actor16_hit_point_tbl[i], &pos);
        pos.x += ((StageLimbBody *)actor)->bone[Big_actor16_hit_point_tbl[i].bone].x;
        pos.y += ((StageLimbBody *)actor)->bone[Big_actor16_hit_point_tbl[i].bone].y;
        pos.z += ((StageLimbBody *)actor)->bone[Big_actor16_hit_point_tbl[i].bone].z;
        Hit_sphere_add(&pos, Big_actor16_hit_point_tbl[i].kind, 0, 0x8000, actor[1], (s32 *)(work + 8 + i * 8),
                      D_80133020[*(s32 *)(work + 0xE0)][level], 0, 0);
    }
    for (i = 8; i < 18; i++) {
        ApplyMatrixSV(actor + 0x240 + Big_actor16_hit_point_tbl[i].bone * 32, &Big_actor16_hit_point_tbl[i], &pos);
        pos.x += ((StageLimbBody *)actor)->bone[Big_actor16_hit_point_tbl[i].bone].x;
        pos.y += ((StageLimbBody *)actor)->bone[Big_actor16_hit_point_tbl[i].bone].y;
        pos.z += ((StageLimbBody *)actor)->bone[Big_actor16_hit_point_tbl[i].bone].z;
        Hit_sphere_add(&pos, Big_actor16_hit_point_tbl[i].kind, 0, 0x8000, actor[1], (s32 *)(work + 8 + i * 8),
                      D_80133040[*(s32 *)(work + 0xE0)][level], 0, 0x80);
    }
}

#include "stage_boss_life_8011ed6c.h"

/* Takes off the life the damage of the first of the 18 hit spheres that was hit, and lights the model
   up for that frame. When the damage is more than the life left and the player still has life, switches
   off the player's hit sphere and goes to action 7; a hit equal to the life left leaves 0 life, and only
   the next hit starts the death. Cries out once at each step down in life. */
void Big_actor16_damage_take(void *arg) {
    extern u8 D_800B55F9;
    BossActor_8011ED6C *actor = arg;
    BossWork_8011ED6C *work = &actor->work;
    s32 i;
    s32 damage;
    s32 unit;

    actor->lifeBefore = actor->life;
    for (i = 0; i < 18; i++) {
        damage = work->hits[i].damage & 0xFFFFFF;
        if (damage != 0) {
            break;
        }
    }
    for (i = 17; i >= 0; i--) {
        work->hits[i].damage = 0;
    }
    if (actor->life < damage) {
        if (D_800B521E >= 0) {
            D_800B55F9 = 1;
            actor->life = 0;
            work->timer = -1;
            actor->routine = 7;
            actor->step = 0;
            actor->phase = 0;
        } else {
            actor->life = 0;
        }
    } else if (damage != 0) {
        Sound_call2(0xA0, (u8 *)&actor->pos);
        actor->color = 0x7FFF;
        actor->life -= damage;
    } else {
        actor->color = 0x4210;
    }
    if (actor->life != actor->lifeBefore) {
        unit = actor->maxLife >> 6;
        if (unit * 6 >= actor->life) {
            if (!(work->said & 1)) {
                work->said |= 0x1;
                Sound_call2(0x204, (u8 *)&actor->pos);
            }
        } else if (unit * 12 >= actor->life) {
            if (!((work->said >> 1) & 1)) {
                work->said |= 0x2;
                if (rand() & 1) {
                    Sound_call2(0x1FA, (u8 *)&actor->pos);
                } else {
                    Sound_call2(0x1FB, (u8 *)&actor->pos);
                }
            }
        } else if (unit * 16 >= actor->life) {
            if (!((work->said >> 2) & 1)) {
                work->said |= 0x4;
                Sound_call2(0x203, (u8 *)&actor->pos);
            }
        } else if (unit * 19 >= actor->life) {
            if (!((work->said >> 3) & 1)) {
                work->said |= 0x8;
                if (rand() & 1) {
                    Sound_call2(0x1FA, (u8 *)&actor->pos);
                } else {
                    Sound_call2(0x1FB, (u8 *)&actor->pos);
                }
            }
        } else if (unit * 25 >= actor->life) {
            if (!((work->said >> 4) & 1)) {
                work->said |= 0x10;
                if (rand() & 1) {
                    Sound_call2(0x1FA, (u8 *)&actor->pos);
                } else {
                    Sound_call2(0x1FB, (u8 *)&actor->pos);
                }
            }
        } else if (unit * 32 >= actor->life) {
            if (!((work->said >> 5) & 1)) {
                work->said |= 0x20;
                Sound_call2(0x202, (u8 *)&actor->pos);
            }
        } else if (unit * 38 >= actor->life) {
            if (!((work->said >> 6) & 1)) {
                work->said |= 0x40;
                if (rand() & 1) {
                    Sound_call2(0x1FA, (u8 *)&actor->pos);
                } else {
                    Sound_call2(0x1FB, (u8 *)&actor->pos);
                }
            }
        } else if (unit * 44 >= actor->life) {
            if (!((work->said >> 7) & 1)) {
                work->said |= 0x80;
                if (rand() & 1) {
                    Sound_call2(0x1FA, (u8 *)&actor->pos);
                } else {
                    Sound_call2(0x1FB, (u8 *)&actor->pos);
                }
            }
        } else if (unit * 48 >= actor->life) {
            if (!((work->said >> 8) & 1)) {
                work->said |= 0x100;
                Sound_call2(0x201, (u8 *)&actor->pos);
            }
        } else if (unit * 51 >= actor->life) {
            if (!((work->said >> 9) & 1)) {
                work->said |= 0x200;
                if (rand() & 1) {
                    Sound_call2(0x1FA, (u8 *)&actor->pos);
                } else {
                    Sound_call2(0x1FB, (u8 *)&actor->pos);
                }
            }
        } else if (actor->life <= unit * 57) {
            if (!((work->said >> 10) & 1)) {
                work->said |= 0x400;
                if (rand() & 1) {
                    Sound_call2(0x1FA, (u8 *)&actor->pos);
                } else {
                    Sound_call2(0x1FB, (u8 *)&actor->pos);
                }
            }
        }
    }
}

/* Adds delta to the height and stops it at -0x33, the height the actor hovers at (up is negative), then
   copies the position into the 16.16 one. Returns 1 when it was stopped there. */
s32 Big_actor16_rise_move(u8 *actor, s32 delta) {
    s32 reached = 0;

    *(s16 *)(actor + 0x16) += delta;
    if (*(s16 *)(actor + 0x16) < -0x32) {
        *(s16 *)(actor + 0x16) = -0x33;
        reached = 1;
    }
    *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0x14) << 16;
    *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
    *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
    return reached;
}

/* Adds delta to the height and stops it at -1, the floor, then copies the position into the 16.16 one.
   Returns 1 when it was stopped. No call or table reaches it. */
s32 Big_actor16_fall_move(u8 *actor, s32 delta) {
    s32 reached = 0;

    *(s16 *)(actor + 0x16) += delta;
    if (*(s16 *)(actor + 0x16) >= -1) {
        *(s16 *)(actor + 0x16) = -1;
        reached = 1;
    }
    *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0x14) << 16;
    *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
    *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
    return reached;
}

#include "stage_pos8.h"
/* Makes a shot of kind 0x32, variant 1, 0x3E8 above the player. The shot stays above the player while it
   grows and then falls. */
void Big_actor16_falling_shot_spawn(void) {
    u8 *shot;

    shot = (u8 *)Shot_alloc();
    if (shot != NULL) {
        shot[0] = 1;
        shot[2] = 0x32;
        shot[3] = 1;
        *(StagePos8 *)(shot + 0x14) = *(StagePos8 *)&Player_pos;
        *(s16 *)(shot + 0x16) -= 0x3E8;
    }
}

#include "stage_vec16.h"
/* Spawns a big actor of kind 0x16 (routine 0) at (0, -0x33, 0x400), at rest, with its life from the
 * kind's parameters and a life bar on the screen; returns it, or 0 if no slot is free. */
s32 Big_actor16_spawn(void) {
    u8 *work;

    work = (u8 *)Big_actor_alloc();
    if (work != NULL) {
    work[0] = 1;
    work[2] = 0x16;
    *(s16 *)(work + 0x16) = -0x33;
    *(s16 *)(work + 0x18) = 0x400;
    *(s16 *)(work + 0x14) = 0;
    work[4] = 0;
    *(s16 *)(work + 0x54) = *(s16 *)(work + 0x56) = *(s16 *)(work + 0x58) = 0;
    *(s16 *)(work + 0x44) = *(s16 *)(work + 0x46) = *(s16 *)(work + 0x48) = 0;
    work[6] |= 0x20;
    *(s32 *)(work + 0x1C) = *(s16 *)(work + 0x14) << 16;
    *(s32 *)(work + 0x20) = *(s16 *)(work + 0x16) << 16;
    *(s32 *)(work + 0x24) = *(s16 *)(work + 0x18) << 16;
    *(StagePos8 *)(work + 0x2C) = *(StagePos8 *)(work + 0x14);
    *(StageVec16 *)(work + 0x34) = *(StageVec16 *)(work + 0x1C);
    *(StagePos8 *)(work + 0x5C) = *(StagePos8 *)(work + 0x54);
    Hud_bar_free_all();
    *(s16 *)(work + 0xB2) = *(s16 *)(work + 0xB0) = *(s16 *)(work + 0x6E) = Big_actor_param_tbl[work[2]][8] << 8;
    Hud_bar_color_alloc(work, 0, 0, 0x81, 0x806468);
    Hud_alert_mark_hold();
    return (s32)work;
    }
    return 0;
}

/* Routine 1: plays animation 0x14 and after that moves at the speed at 0x44 and changes animation when
   byte 0xC is set (number in byte 0xD). It takes no hits; what sets those bytes is not in this code. */
void Big_actor16_r1_main(u8 *actor) {
    switch (actor[8]) {
    case 0:
        actor[0] |= 2;
        Obj_model_set((s32)actor, 0);
        *(s32 *)(actor + 0x44) = 0;
        *(s32 *)(actor + 0x48) = 0;
        *(s32 *)(actor + 0x158) = 0x2000200;
        *(s32 *)(actor + 0x15C) = 0x42100200;
        *(s32 *)(actor + 0x78) = 0;
        Obj_anim_set(actor, 0x14, 0);
        actor[0xC] = 0;
        actor[0xD] = 0;
        actor[0xE] = 0;
        actor[0xF] = 0;
        actor[8]++;
        break;
    case 1:
        if (*(s16 *)(actor + 0x44) != 0) {
            Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), 0, 0);
        }
        if (*(s8 *)(actor + 0xC) == 0) {
            Obj_anim_step((void *)actor);
        } else {
            Obj_anim_set(actor, *(s8 *)(actor + 0xD), 0);
            actor[0xC] = 0;
        }
        break;
    }
}

/* Save the pose (position, fixed point, rotation), then run the routine at offset 8. */
typedef struct { s16 x, y, z, pad; } ActorVec16;
typedef struct { s32 x, y, z, pad; } ActorVec32;
extern void (*Shot01_mode_tbl[])();

/* Saves the last pose and runs the routine for mode byte 8 (the take-off, then the climb away).
 * No caller or table entry of this function was found. */
void Shot01_main(u8 *actor) {
    *(ActorVec16 *)(actor + 0x2C) = *(ActorVec16 *)(actor + 0x14);
    *(ActorVec32 *)(actor + 0x34) = *(ActorVec32 *)(actor + 0x1C);
    *(ActorVec16 *)(actor + 0x5C) = *(ActorVec16 *)(actor + 0x54);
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
extern u8 D_80133061[], D_8013306D[];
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
            M2C_FIELD(actor, u8 *, 0x97) = D_80133061[frame * 2];
        } else {
            M2C_FIELD(actor, u8 *, 0x96) = Shot01_uv2_tbl[frame * 2];
            M2C_FIELD(actor, u8 *, 0x97) = D_8013306D[frame * 2];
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

void *Effect_alloc(void);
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
void Shot05_main(u8 *obj) {
    Shot05_mode_tbl[obj[0x8]](obj);
}

extern s16 Player_pos_z;
s32 ratan2(s32, s32);

typedef struct { s16 x, y, z, pad; } Pos_80101D78;
typedef struct { s32 x, y, z, pad; } Fixed_80101D78;

/* Mode 0: takes its position, sets 24 pieces to make and the heading toward the player. */
void Shot05_init(void *obj) {
    u8 *shot = obj;
    u16 x = *(u16 *)(shot + 0x1E);
    u16 y = *(u16 *)(shot + 0x22);
    u16 z = *(u16 *)(shot + 0x26);

    shot[8] = 1;
    shot[9] = 0;
    shot[0xA] = 0;
    shot[0xB] = 0;
    shot[0xC] = 0;
    shot[0xD] = 0;
    shot[0xE] = 0x18;
    *(s16 *)(shot + 0x90) = *(s16 *)(shot + 0x14) = x;
    *(s16 *)(shot + 0x92) = *(s16 *)(shot + 0x16) = y;
    *(s16 *)(shot + 0x94) = *(s16 *)(shot + 0x18) = z;
    *(Fixed_80101D78 *)(shot + 0x34) = *(Fixed_80101D78 *)(shot + 0x1C);
    *(Pos_80101D78 *)(shot + 0x2C) = *(Pos_80101D78 *)(shot + 0x14);
    *(s32 *)(shot + 0xCC) = ratan2(*(s16 *)&Player_pos - *(s16 *)(shot + 0x14),
                                    *(s16 *)&Player_pos_z - *(s16 *)(shot + 0x18));
}

void *Obj_work_get(s8);

typedef struct {
    u8 x0, x1;
    u8 pad2[8 - 2];
    u8 routine;
    u8 pad9[0xC - 9];
    u8 made, index;
    s8 left, target;
    u8 pad10[0xCC - 0x10];
    s32 xCC;
} Spawner_80101E4C;
typedef struct {
    u8 active, x1, kind, x3;
    u8 pad4[0xC - 4];
    u8 xC, index;
    u8 padE[0x1C - 0xE];
    s16 x, y, z;
    u8 pad22[0x28 - 0x22];
    s32 x28;
} Effect_80101E4C;
typedef struct { u8 pad0[0x188]; s16 x, y, z; } Target_80101E4C;

/* Makes one effect 0x13 a frame at the owner's point 0x188 until all 24 are made. Byte 0xC
 * counts them; each takes one off as it ends. */
void Shot05_play(void *obj) {
    Spawner_80101E4C *shot = obj;
    Target_80101E4C *owner;
    Effect_80101E4C *piece;

    owner = ((Target_80101E4C *(*)(s32))Obj_work_get)(shot->target);
    piece = ((Effect_80101E4C *(*)(void))Effect_alloc)();
    if (piece != NULL) {
        piece->active = 1;
        piece->kind = 0x13;
        piece->x3 = 0;
        piece->xC = shot->x1;
        piece->index = shot->index;
        piece->x28 = shot->xCC;
        piece->x = owner->x;
        piece->y = owner->y;
        piece->z = owner->z;
        shot->made++;
        if (--shot->left == 0) {
            shot->routine++;
        }
    }
    shot->index++;
}

/* Frees the shot once none of its pieces is left. */
void Shot05_free(void *shot) {
    if (M2C_FIELD(shot, s8 *, 0xC) == 0) {
        Shot_free(shot);
    }
}

/* Entry: runs the mode routine. */
void Shot09_main(u8 *obj) {
    Shot09_mode_tbl[obj[0x8]](obj);
}

extern struct PL_WORK2 Player_work;
s32 Obj_distance(void *, void *);
typedef struct { u8 b[8]; } Bytes8_80102E40;
typedef struct { s32 w[4]; } Words4_80102E40;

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
    *(Words4_80102E40 *)(obj + 0x34) = *(Words4_80102E40 *)(obj + 0x1C);
    *(Bytes8_80102E40 *)(obj + 0x2C) = *(Bytes8_80102E40 *)(obj + 0x14);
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

extern u8 D_801330A4[];

typedef struct { s16 x, y, z; } Point_8011FFAC;
typedef struct { s16 x, y, z, pad; } Vec16_8011FFAC;
typedef struct { s32 x, y, z, pad; } Vec32_8011FFAC;

typedef struct {
    u8 state, x1, kind, sub;
    u8 pad4[8];
    u8 xC;
    u8 padD[0xF];
    s16 x, y, z;
} Trail_8011FFAC;

typedef struct {
    u8 flags, slot;
    u8 pad2[6];
    u8 state, x9, stage, life;
    u8 padC;
    s8 team, trailWait;
    u8 padF[5];
    Vec16_8011FFAC pos;
    Vec32_8011FFAC fixed;
    Vec16_8011FFAC prevPos;
    Vec32_8011FFAC prevFixed;
    s16 speedX, speedY, speedZ;
    u8 pad4A[2];
    s16 pushX;
    u8 pad4E[2];
    s16 pushZ;
    u8 pad52[0x90 - 0x52];
    Point_8011FFAC last;
    u8 frameU, frameV;
    u16 size;
    u16 spin;
    s32 hit;
} Shot_8011FFAC;

/* Mode 1: a shot flying at a fixed velocity, with a second x and z term added.
   Each frame it steps its four-frame picture and moves, and every second frame
   leaves a trail effect where it was a frame before. It is freed when its life
   runs out. On entering the map or touching the player it goes to mode 4;
   otherwise it adds its attack as a hit sphere. */
void Shot09_play(Shot_8011FFAC *shot) {
    Trail_8011FFAC *trail;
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
        shot->frameU = ((u8 *)&D_801330A4)[shot->stage];
        shot->frameV = ((u8 *)&D_801330A4)[shot->stage + 1];
        shot->spin = (shot->spin + 8) & 0x3F;
        shot->fixed.x += (shot->speedX + shot->pushX) << 16;
        shot->fixed.y += shot->speedY << 16;
        shot->fixed.z += (shot->speedZ + shot->pushZ) << 16;
        ((void (*)(void *, void *))Vec_fixed_to_short)(&shot->fixed, &shot->pos);
        if (shot->trailWait == 0 || --shot->trailWait == 0) {
            trail = ((Trail_8011FFAC *(*)(void))Effect_alloc)();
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

extern u8 D_801330A4[];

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
        shot->u = D_801330A4[shot->frame];
        shot->v = D_801330A4[shot->frame + 1];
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

extern u8 D_801330A4[];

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
        shot->u = D_801330A4[shot->frame];
        shot->v = D_801330A4[shot->frame + 1];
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

void Vec_fixed_to_short(void *, void *);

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
M2C_UNK ScaleMatrix(s32, M2C_UNK *);
M2C_UNK MulMatrix();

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

/* Entry: runs the mode routine. */
void Shot30_main(u8 *obj) {
    Shot30_mode_tbl[obj[0x8]](obj);
}

M2C_UNK Shot30_beam_place();
void Shot30_hit_add(u8 *work);
extern M2C_UNK Shot30_body_box;

/* Mode 0 of shot kind 0x30, a beam that starts ahead of the object that fired it: sets its flags, colour, model
   and body box, clears the hit words, places it and adds its first hit capsules. */
void Shot30_init(void *shot) {
    s32 i;
    void *word;

    M2C_FIELD(shot, s8 *, 8) = 1;
    M2C_FIELD(shot, s8 *, 9) = 0;
    M2C_FIELD(shot, s8 *, 0xA) = 0;
    M2C_FIELD(shot, s8 *, 0xB) = 0;
    M2C_FIELD(shot, s8 *, 0xF) = 0;
    M2C_FIELD(shot, u8 *, 0) = (u8) (M2C_FIELD(shot, u8 *, 0) | 0x46);
    Shot30_beam_place();
    M2C_FIELD(shot, s32 *, 0xB4) = 0x02202020;
    Obj_model_set((s32) shot, 0);
    i = 0xF;
    word = shot + 0x3C;
    do {
        M2C_FIELD(word, s32 *, 0xCC) = 0;
        i -= 1;
        word -= 4;
    } while (i >= 0);
    M2C_FIELD(shot, M2C_UNK **, 0x78) = &Shot30_body_box;
    Shot30_hit_add(shot);
}

s32 Shot30_map_trace();
s32 Shot30_hit_check();
/* Mode 1 of the beam: length (byte 0xF) grows by 8 to 0x40 and is cut where the map blocks it; freed when byte 0xE
   is set. Brighter while a segment has hit something; follows its owner and renews its hit capsules. */
void Shot30_play(u8 *shot) {
    s8 x;
    s32 r;

    x = *(s8 *)(shot + 0xF);
    shot[0xF] = x < 0x40 ? x + 8 : 0x40;
    if (*(s8 *)(shot + 0xE) != 0) {
        Shot_free(shot);
        return;
    }
    r = Shot30_map_trace(shot);
    if (r != 0) {
        shot[0xF] = r;
    }
    if (Shot30_hit_check(shot) != 0) {
        *(s32 *)(shot + 0xB4) = 0x2404040;
    } else {
        *(s32 *)(shot + 0xB4) = 0x2202020;
    }
    Shot30_beam_place(shot);
    Shot30_hit_add(shot);
}

#include "stage_beam_vec.h"
void *Obj_work_get(s8);
/* Places the beam from the owner's matrix and position (owner id in byte 0xC): start point ahead of the owner,
   direction step per length unit (0x44), and a drawing matrix rolled by the frame counter and stretched by the length. */
M2C_UNK Shot30_beam_place(u8 *shot) {
    StageBeamMatrix parent;
    StageBeamVec scale;
    StageBeamSvec rot;
    StageBeamSvec pos;
    u8 *owner;
    StageBeamMatrix *matrix;

    matrix = (StageBeamMatrix *)(shot + 0x8C);
    owner = (u8 *)Obj_work_get(*(s8 *)(shot + 0xC));
    parent = *(StageBeamMatrix *)(owner + 0x8C);
    pos = *(StageBeamSvec *)(owner + 0x14);
    *(s32 *)(shot + 0x8C) = 0x1000;
    matrix->w[1] = 0;
    matrix->w[2] = 0x1000;
    matrix->w[3] = 0;
    matrix->w[4] = 0x1000;
    matrix->w[5] = 0;
    matrix->w[6] = 0;
    matrix->w[7] = 0;
    rot.x = 0x400;
    rot.y = 0;
    rot.z = (*(u16 *)0x1F800002 & 0xF) << 8;
    RotMatrixYXZ(&rot, matrix);
    scale.x = scale.y = scale.z = 0x1000;
    ScaleMatrix(matrix, &scale);
    func_8007AC28(&parent, matrix);
    rot.x = 0;
    rot.y = 0;
    rot.z = -0x1000;
    ApplyMatrix(matrix, &rot, &scale);
    *(s16 *)(shot + 0x44) = scale.x * 15;
    *(s16 *)(shot + 0x46) = scale.y * 15;
    *(s16 *)(shot + 0x48) = scale.z * 15;
    *(s32 *)(shot + 0x1C) = (pos.x << 16) + (*(s16 *)(shot + 0x44) << 8);
    *(s32 *)(shot + 0x20) = (pos.y << 16) + (*(s16 *)(shot + 0x46) << 8);
    *(s32 *)(shot + 0x24) = (pos.z << 16) + (*(s16 *)(shot + 0x48) << 8);
    *(s16 *)(shot + 0xAC) = *(s16 *)(shot + 0x14) = *(u16 *)(shot + 0x1E);
    *(s16 *)(shot + 0xAE) = *(s16 *)(shot + 0x16) = *(u16 *)(shot + 0x22);
    *(s16 *)(shot + 0xB0) = *(s16 *)(shot + 0x18) = *(u16 *)(shot + 0x26);
    *(StageBeamVec *)(shot + 0x34) = *(StageBeamVec *)(shot + 0x1C);
    *(StageBeamSvec *)(shot + 0x2C) = *(StageBeamSvec *)(shot + 0x14);
    *(s16 *)(shot + 0x44) = (u32)(scale.x * 47) >> 1;
    *(s16 *)(shot + 0x46) = (u32)(scale.y * 47) >> 1;
    *(s16 *)(shot + 0x48) = (u32)(scale.z * 47) >> 1;
    scale.x = scale.y = 0x1400;
    scale.z = *(s8 *)(shot + 0xF) << 6;
    ScaleMatrix(matrix, &scale);
}

/* Adds the beam's hit capsules, one for each 8 units of length and one for the rest. A hit record is two words, but
   capsule i gets the one at 0xCC + 4 * i while the clearing steps 8 bytes, so each record overlaps the next. */
void Shot30_hit_add(u8 *shot) {
    StageBeamVec dir;
    StageBeamSvec head;
    StageBeamSvec tail;
    u8 i;
    u8 along;

    dir.x = *(s16 *)(shot + 0x44) << 8;
    dir.y = *(s16 *)(shot + 0x46) << 8;
    dir.z = *(s16 *)(shot + 0x48) << 8;
    for (i = 0; i < *(s8 *)(shot + 0xF) / 8; i++) {
        along = i * 8 + 6;
        head.x = (*(s32 *)(shot + 0x1C) + dir.x * along) >> 16;
        head.y = (*(s32 *)(shot + 0x20) + dir.y * along) >> 16;
        head.z = (*(s32 *)(shot + 0x24) + dir.z * along) >> 16;
        along = i * 8 + 1;
        tail.x = (*(s32 *)(shot + 0x1C) + dir.x * along) >> 16;
        tail.y = (*(s32 *)(shot + 0x20) + dir.y * along) >> 16;
        tail.z = (*(s32 *)(shot + 0x24) + dir.z * along) >> 16;
        Hit_capsule_add(&head, 0x48, &tail, 0x48, 0x200, 0xA000, shot[1],
                      shot + (i * 4 + 0xCC), 0x9000030, 0, 0x80);
        *(s32 *)(shot + i * 8 + 0xCC) = 0;
        *(s32 *)(shot + i * 8 + 0xD0) = 0;
    }
    if ((shot[0xF] & 7) && i < 8) {
        along = i * 8 + *(s8 *)(shot + 0xF) % 8;
        head.x = (*(s32 *)(shot + 0x1C) + dir.x * along) >> 16;
        head.y = (*(s32 *)(shot + 0x20) + dir.y * along) >> 16;
        head.z = (*(s32 *)(shot + 0x24) + dir.z * along) >> 16;
        along = i * 8;
        tail.x = (*(s32 *)(shot + 0x1C) + dir.x * along) >> 16;
        tail.y = (*(s32 *)(shot + 0x20) + dir.y * along) >> 16;
        tail.z = (*(s32 *)(shot + 0x24) + dir.z * along) >> 16;
        Hit_capsule_add(&head, 0x48, &tail, 0x48, 0x200, 0xA000, shot[1],
                      shot + (i * 4 + 0xCC), 0x9000030, 0, 0x80);
        *(s32 *)(shot + i * 8 + 0xCC) = 0;
        *(s32 *)(shot + i * 8 + 0xD0) = 0;
    }
}

/* Tests the beam against the map one length unit at a time. At the first blocked unit spawns effect 0x1E variant 1
   there and returns the length up to it; returns 0 when the whole length is clear. */
s32 Shot30_map_trace(u8 *shot) {
    StageBeamVec dir;
    StageBeamSvec head;
    StageBeamSvec tail;
    u8 i;
    u8 *spark;

    dir.x = *(s16 *)(shot + 0x44) << 8;
    dir.y = *(s16 *)(shot + 0x46) << 8;
    dir.z = *(s16 *)(shot + 0x48) << 8;
    for (i = 0; i < *(s8 *)(shot + 0xF); i++) {
        head.x = (*(s32 *)(shot + 0x1C) + dir.x * (u8)(i + 1)) >> 16;
        head.y = (*(s32 *)(shot + 0x20) + dir.y * (u8)(i + 1)) >> 16;
        head.z = (*(s32 *)(shot + 0x24) + dir.z * (u8)(i + 1)) >> 16;
        tail.x = (*(s32 *)(shot + 0x1C) + dir.x * i) >> 16;
        tail.y = (*(s32 *)(shot + 0x20) + dir.y * i) >> 16;
        tail.z = (*(s32 *)(shot + 0x24) + dir.z * i) >> 16;
        if (Map_move_check(&head, &tail, &Shot30_body_box, 0xFFFF) != 0) {
            spark = (u8 *)Effect_alloc();
            if (spark != NULL) {
                spark[0] = 1;
                spark[2] = 0x1E;
                spark[3] = 1;
                *(s16 *)(spark + 0x1C) = tail.x;
                *(s16 *)(spark + 0x1E) = tail.y;
                *(s16 *)(spark + 0x20) = tail.z;
            }
            return i + 1;
        }
    }
    return 0;
}

/* Returns 1 when the top byte of any hit word at 0xCC + 8 * i is set, for each whole 8 units of length. The records are
   handed out 4 bytes apart, so only hits on every second capsule are seen. */
s32 Shot30_hit_check(u8 *shot) {
    u8 i;

    for (i = 0; i < *(s8 *)(shot + 0xF) / 8; i++) {
        if (*(s32 *)(shot + i * 8 + 0xCC) & 0xFF000000) {
            return 1;
        }
    }
    return 0;
}

/* Entry: runs the mode routine. */
void Shot32_main(u8 *obj) {
    Shot32_mode_tbl[obj[0x8]](obj);
}

#include "stage_shot_model.h"
extern u8 Shot32_body_box[];
extern u16 Shot32_speed_tbl[];
extern s16 Shot32_level_speed[];
extern u16 Shot32_accel_tbl[];
extern u8 D_80133108[];
void Shot32_hit_add();
/* Mode 0 of shot kind 0x32. Variants 0 and 1 go straight up or down: speed, gravity, random spin, scale 0, first
   hit sphere. Variants 2 and 3 keep 200/256 of the x and z direction their spawner set and go to mode 3. */
void Shot32_init(u8 *shot) {
    StageBeamVec scale;
    u8 *base;
    u8 *matrix;
    u8 *self;
    s32 spin;

    if (shot[3] < 2) {
        *(u8 **)(shot + 0x78) = Shot32_body_box;
        *(s32 *)(shot + 0xBC) = 0;
        *(s32 *)(shot + 0xC0) = 0;
        *(s32 *)(shot + 0xC4) = 0;
        *(s32 *)(shot + 0xC8) = 0;
        shot[2] = 0x30;
        shot[0] |= 6;
        Obj_model_set((s32)shot, (s32)D_80133108);
        shot[2] = 0x32;
        *(s16 *)(shot + 0x6E) = 0;
        *(s16 *)(shot + 0x44) = 0;
        *(s16 *)(shot + 0x46) = Shot32_speed_tbl[shot[3]];
        *(s16 *)(shot + 0x48) = 0;
        *(s16 *)(shot + 0x4C) = 0;
        *(s16 *)(shot + 0x4E) = Shot32_accel_tbl[shot[3]];
        *(s16 *)(shot + 0x50) = 0;
        *(s16 *)(shot + 0xAC) = *(u16 *)(shot + 0x14);
        *(s16 *)(shot + 0xAE) = *(u16 *)(shot + 0x16);
        *(s16 *)(shot + 0xB0) = *(u16 *)(shot + 0x18);
        *(s32 *)(shot + 0x1C) = *(s16 *)(shot + 0x14) << 16;
        *(s32 *)(shot + 0x20) = *(s16 *)(shot + 0x16) << 16;
        *(s32 *)(shot + 0x24) = *(s16 *)(shot + 0x18) << 16;
        *(StageBeamVec *)(shot + 0x34) = *(StageBeamVec *)(shot + 0x1C);
        *(StageBeamSvec *)(shot + 0x2C) = *(StageBeamSvec *)(shot + 0x14);
        *(s32 *)(shot + 0xB4) = 0x2808080;
        shot[8]++;
        spin = rand() & 0xF;
        shot[9] = spin;
        self = shot;
        do {
            base = shot + 0x88;
            if (spin < 0) {
                spin = 0;
            }
            *(s32 *)(shot + 0x8C) = 0x200;
            *(s32 *)(shot + 0x90) = 0;
            *(s32 *)(shot + 0x94) = 0x200;
            *(s32 *)(shot + 0x98) = 0;
            *(s32 *)(shot + 0x9C) = 0x200;
        } while (0);
        shot = self;
        matrix = base + 4;
        RotMatrixY(shot[9] << 8, matrix);
        scale.x = scale.y = scale.z = *(s16 *)(shot + 0x6E);
        ScaleMatrix(matrix, &scale);
        Shot32_hit_add(shot);
    } else {
        *(s16 *)(shot + 0x44) = (*(s16 *)(shot + 0x44) * Shot32_level_speed[0]) >> 8;
        *(s16 *)(shot + 0x46) = 0;
        *(s16 *)(shot + 0x48) = (*(s16 *)(shot + 0x48) * Shot32_level_speed[0]) >> 8;
        *(u8 **)(shot + 0x78) = Shot32_body_box;
        *(s16 *)(shot + 0x4C) = 0;
        *(s16 *)(shot + 0x4E) = 0;
        *(s16 *)(shot + 0x50) = 0;
        *(s32 *)(shot + 0xBC) = 0;
        *(s32 *)(shot + 0xC0) = 0;
        *(s32 *)(shot + 0xC4) = 0;
        *(s32 *)(shot + 0xC8) = 0;
        *(s16 *)(shot + 0xAC) = *(u16 *)(shot + 0x14);
        *(s16 *)(shot + 0xAE) = *(u16 *)(shot + 0x16);
        *(s16 *)(shot + 0xB0) = *(u16 *)(shot + 0x18);
        *(s32 *)(shot + 0x1C) = *(s16 *)(shot + 0x14) << 16;
        *(s32 *)(shot + 0x20) = *(s16 *)(shot + 0x16) << 16;
        *(s32 *)(shot + 0x24) = *(s16 *)(shot + 0x18) << 16;
        *(StageBeamVec *)(shot + 0x34) = *(StageBeamVec *)(shot + 0x1C);
        *(StageBeamSvec *)(shot + 0x2C) = *(StageBeamSvec *)(shot + 0x14);
        shot[8] = 3;
    }
}

extern s16 Player_pos_z;
extern s16 Shot32_speed_limit_tbl[];
/* Mode 1 (variants 0 and 1): variant 0 rises until y is below -0x7D1; variant 1 falls until it reaches y 0, where it
   plays a sound and spawns effect 0x1D. While still small, variant 1 stays over the player. Then mode 2 for 8 frames. */
void Shot32_play(u8 *shot) {
    StageBeamVec scale;
    u8 *base;
    u8 *matrix;
    u8 *effect;
    u32 limit;

    if (shot[3] == 0) {
        if (*(s16 *)(shot + 0x16) < -0x7D1) {
            shot[0xA] = 8;
            shot[8]++;
        }
    } else if (*(s16 *)(shot + 0x16) >= 0) {
        Sound_call2(0x1F9, shot + 0x14);
        shot[0xA] = 8;
        shot[8]++;
        effect = (u8 *)Effect_alloc();
        if (effect != NULL) {
            effect[0] = 5;
            effect[2] = 0x1D;
            effect[0xD] = 1;
            effect[0xE] = 1;
            effect[3] = 2;
            *(s16 *)(effect + 0x38) = *(u16 *)(shot + 0x14);
            *(s16 *)(effect + 0x3A) = *(u16 *)(shot + 0x16);
            *(s16 *)(effect + 0x3C) = *(u16 *)(shot + 0x18);
        }
    }
    *(StageBeamVec *)(shot + 0x34) = *(StageBeamVec *)(shot + 0x1C);
    *(StageBeamSvec *)(shot + 0x2C) = *(StageBeamSvec *)(shot + 0x14);
    *(s16 *)(shot + 0x46) = *(u16 *)(shot + 0x46) + *(u16 *)(shot + 0x4E);
    if (shot[3] == 0) {
        if (*(s16 *)(shot + 0x46) < Shot32_speed_limit_tbl[0]) {
            *(s16 *)(shot + 0x46) = Shot32_speed_limit_tbl[0];
        }
    } else {
        if (*(s16 *)(shot + 0x46) > Shot32_speed_limit_tbl[shot[3]]) {
            *(s16 *)(shot + 0x46) = Shot32_speed_limit_tbl[shot[3]];
        }
    }
    *(s16 *)(shot + 0x16) = *(s32 *)(shot + 0x20) += *(s16 *)(shot + 0x46) << 10;
    *(s16 *)(shot + 0xAC) = *(s16 *)(shot + 0x14) = *(u16 *)(shot + 0x1E);
    *(s16 *)(shot + 0xB0) = *(s16 *)(shot + 0x18) = *(u16 *)(shot + 0x26);
    base = shot + 0x88;
    *(s16 *)(shot + 0xAE) = *(s16 *)(shot + 0x16) = *(u16 *)(shot + 0x22);
    *(s16 *)(shot + 0x6E) += 0x100;
    if (*(s16 *)(shot + 0x6E) < 0) {
        *(s16 *)(shot + 0x6E) = 0;
    }
    if (shot[3] != 0) {
        limit = 0x800;
        if (D_800C1B6B >= 2) {
            limit = 0x900;
        }
        if (*(s16 *)(shot + 0x6E) <= limit) {
            *(s32 *)(shot + 0x20) += 0x400000;
            *(s32 *)(shot + 0x1C) = *(s16 *)&Player_pos << 16;
            *(s32 *)(shot + 0x24) = Player_pos_z << 16;
        }
    }
    shot[9]++;
    if (*(s16 *)(shot + 0x6E) > 0x1000) {
        *(s16 *)(shot + 0x6E) = 0x1000;
    }
    *(s32 *)(base + 4) = 0x200;
    *(s32 *)(base + 8) = 0;
    *(s32 *)(base + 0xC) = 0x200;
    *(s32 *)(base + 0x10) = 0;
    *(s32 *)(base + 0x14) = 0x200;
    matrix = base + 4;
    RotMatrixY(shot[9] << 8, matrix);
    scale.x = scale.y = scale.z = *(s16 *)(shot + 0x6E);
    ScaleMatrix(matrix, &scale);
    Shot32_hit_add(shot);
}

/* Mode 2: flattens and fades the shot (variant 0 also moves its drawing up by 0x80 a frame) and frees it after 8
   frames. */
void Shot32_fade(u8 *shot) {
    StageBeamVec scale;
    u8 *base;
    u8 *matrix;
    u8 *self;
    s32 level;
    s32 shade;

    if (--shot[0xA] == 0) {
        Shot_free(shot);
    }
    base = shot + 0x88;
    *(s16 *)(shot + 0x6E) -= 0x200;
    shot[9]++;
    if (*(s16 *)(shot + 0x6E) > 0x1000) {
        *(s16 *)(shot + 0x6E) = 0x1000;
    }
    if (*(s16 *)(shot + 0x6E) < 0) {
        *(s16 *)(shot + 0x6E) = 0;
    }
    self = shot;
    do {
        *(s32 *)(shot + 0x8C) = 0x200;
        *(s32 *)(shot + 0x90) = 0;
        *(s32 *)(shot + 0x94) = 0x200;
        *(s32 *)(shot + 0x98) = 0;
        *(s32 *)(shot + 0x9C) = 0x200;
    } while (0);
    shot = self;
    matrix = base + 4;
    RotMatrixY(shot[9] << 8, matrix);
    scale.x = scale.z = 0x1000;
    scale.y = *(s16 *)(shot + 0x6E);
    if (shot[3] == 0) {
        *(s16 *)(base + 0x26) -= 0x80;
    }
    ScaleMatrix(matrix, &scale);
    shade = (*(s16 *)(shot + 0x6E) * 0x80) >> 12;
    *(s32 *)(shot + 0xB4) = (shade | 0x2000000 | (shade << 8)) | (shade << 16);
}

/* Adds the shot's hit sphere (radius 0x40) for this frame and clears its hit word. */
void Shot32_hit_add(void *shot) {
    Hit_sphere_add(shot + 0x14, 0x40, 0, 0xA000, (s32) M2C_FIELD(shot, u8 *, 1), shot + 0xC4, 0x04000040, 0, 0x80);
    M2C_FIELD(shot, s32 *, 0xC4) = 0;
}

/* Spawns a blast (effect 0x80 variant 2) at the object's position. No call or table reaching it was found. */
void Shot32_blast_spawn(obj)
    u8 *obj;
{
    u8 *blast = Effect_alloc();

    if (blast != 0) {
        blast[0] = 5;
        blast[2] = 0x80;
        blast[3] = 2;
        *(u16 *)(blast + 0x38) = *(u16 *)(obj + 0x14);
        *(u16 *)(blast + 0x3A) = *(u16 *)(obj + 0x16);
        *(u16 *)(blast + 0x3C) = *(u16 *)(obj + 0x18);
    }
}

/* Mode 3 (variants 2 and 3): flies along its direction, leaving effect 0x1D each frame; freed where the floor
   under it is higher than y -0x11. */
void Shot32_fly_level(u8 *shot) {
    u8 *effect;

    if (Map_ground_height_box_get(shot + 0x14, 0, 0, 0xFFFF) < -0x11) {
        Shot_free(shot);
        return;
    }
    *(StageBeamVec *)(shot + 0x34) = *(StageBeamVec *)(shot + 0x1C);
    *(StageBeamSvec *)(shot + 0x2C) = *(StageBeamSvec *)(shot + 0x14);
    *(s32 *)(shot + 0x1C) += *(s16 *)(shot + 0x44) << 12;
    *(s32 *)(shot + 0x20) += *(s16 *)(shot + 0x46) << 12;
    *(s32 *)(shot + 0x24) += *(s16 *)(shot + 0x48) << 12;
    *(s16 *)(shot + 0xAC) = *(s16 *)(shot + 0x14) = *(u16 *)(shot + 0x1E);
    *(s16 *)(shot + 0xAE) = *(s16 *)(shot + 0x16) = *(u16 *)(shot + 0x22);
    *(s16 *)(shot + 0xB0) = *(s16 *)(shot + 0x18) = *(u16 *)(shot + 0x26);
    effect = (u8 *)Effect_alloc();
    if (effect != NULL) {
        effect[0] = 5;
        effect[2] = 0x1D;
        effect[0xD] = 0;
        if (shot[3] == 2) {
            effect[0xE] = 0;
        } else {
            effect[0xE] = 1;
        }
        effect[3] = 2;
        *(s16 *)(effect + 0x38) = *(u16 *)(shot + 0x14);
        *(s16 *)(effect + 0x3A) = *(u16 *)(shot + 0x16);
        *(s16 *)(effect + 0x3C) = *(u16 *)(shot + 0x18);
    }
}

/* Entry: runs the mode routine. */
void Shot33_main(u8 *obj) {
    Shot33_mode_tbl[obj[0x8]](obj);
}

extern u8 Shot33_body_box[];
void Shot33_matrix_set();
/* Mode 0 of shot kind 0x33. Variants 0xFF to 0xFC only pick mode 7 to 10 (0xFC first saves the fog). Any other
   variant is the main shot: model, body box, placed at the point at 0x1F8 of its owner (pointer at 0xD4), mode 1. */
void Shot33_init(u8 *shot) {
    s32 unused[10];

    if (shot[3] == 0xFF) {
        shot[8] = 7;
        shot[0xB] = 0x80;
        *(s32 *)(shot + 0xB4) = 0x2808080;
        shot[0] |= 0x26;
    } else if (shot[3] == 0xFE) {
        shot[8] = 8;
        shot[0xA] = 0;
        shot[0xB] = 0x10;
    } else if (shot[3] == 0xFD) {
        shot[8] = 9;
    } else if (shot[3] == 0xFC) {
        Fog_get(shot + 0x2C);
        shot[8] = 0xA;
    } else {
        *(s32 *)(shot + 0xBC) = 0;
        *(s32 *)(shot + 0xC0) = 0;
        *(s32 *)(shot + 0xC4) = 0;
        *(s32 *)(shot + 0xC8) = 0;
        *(u8 **)(shot + 0x78) = Shot33_body_box;
        shot[0] |= 6;
        *(StageBeamSvec *)(shot + 0xCC) = *(StageBeamSvec *)(shot + 0x44);
        Obj_model_set((s32)shot, (s32)(shot + 3));
        *(StageBeamSvec *)(shot + 0x14) = *(StageBeamSvec *)(*(u8 **)(shot + 0xD4) + 0x1F8);
        *(s16 *)(shot + 0xAC) = *(u16 *)(shot + 0x14);
        *(s16 *)(shot + 0xAE) = *(u16 *)(shot + 0x16);
        *(s16 *)(shot + 0xB0) = *(u16 *)(shot + 0x18);
        *(s32 *)(shot + 0x1C) = *(s16 *)(shot + 0x14) << 16;
        *(s32 *)(shot + 0x20) = *(s16 *)(shot + 0x16) << 16;
        *(s32 *)(shot + 0x24) = *(s16 *)(shot + 0x18) << 16;
        *(StageBeamVec *)(shot + 0x34) = *(StageBeamVec *)(shot + 0x1C);
        *(StageBeamSvec *)(shot + 0x2C) = *(StageBeamSvec *)(shot + 0x14);
        *(s32 *)(shot + 0xB4) = 0x2808080;
        *(s16 *)(shot + 0xB2) = 0;
        shot[8]++;
        shot[0xB]++;
        Shot33_matrix_set(shot);
        Sound_call2(0x1F4, shot + 0x14);
    }
}

extern s16 D_800B5558;
extern s16 D_800B555A;
extern s16 D_800B555C;
extern u16 Shot33_speed_start;
extern s16 Shot33_speed_accel;
/* Mode 1: stays at the owner's point while growing for 29 frames; when the owner sets byte 0xC, aims at the player
   (the point at 0x3A8 of the player record), sets speed and acceleration and goes to mode 5. */
void Shot33_play(u8 *shot) {
    StageBeamVec delta;
    StageBeamSvec aim;
    s32 speed;

    *(StageBeamVec *)(shot + 0x34) = *(StageBeamVec *)(shot + 0x1C);
    *(StageBeamSvec *)(shot + 0x2C) = *(StageBeamSvec *)(shot + 0x14);
    if (++shot[0xA] < 0x1E) {
        *(s16 *)(shot + 0xB2) += 0x10;
    }
    shot[0xB]++;
    *(StageBeamSvec *)(shot + 0x14) = *(StageBeamSvec *)(*(u8 **)(shot + 0xD4) + 0x1F8);
    *(s16 *)(shot + 0xAC) = *(u16 *)(shot + 0x14);
    *(s16 *)(shot + 0xAE) = *(u16 *)(shot + 0x16);
    *(s16 *)(shot + 0xB0) = *(u16 *)(shot + 0x18);
    *(s32 *)(shot + 0x1C) = *(s16 *)(shot + 0x14) << 16;
    *(s32 *)(shot + 0x20) = *(s16 *)(shot + 0x16) << 16;
    *(s32 *)(shot + 0x24) = *(s16 *)(shot + 0x18) << 16;
    if (*(s8 *)(shot + 0xC) != 0) {
        Sound_call2(0x1F5, shot + 0x14);
        shot[0xC] = 0;
        shot[0xA] = 0;
        shot[8] = 5;
        delta.x = D_800B5558 - *(s16 *)(shot + 0x14);
        delta.y = D_800B555A - *(s16 *)(shot + 0x16);
        delta.z = D_800B555C - *(s16 *)(shot + 0x18);
        VectorNormalS(&delta, shot + 0x44);
        *(StageBeamSvec *)(shot + 0xCC) = *(StageBeamSvec *)(shot + 0x44);
        aim = *(StageBeamSvec *)(shot + 0xCC);
        *(s16 *)(shot + 0x6E) = Shot33_speed_start;
        speed = *(s16 *)(shot + 0x6E);
        *(s16 *)(shot + 0x44) = (aim.x * speed) >> 4;
        *(s16 *)(shot + 0x46) = (aim.y * speed) >> 4;
        *(s16 *)(shot + 0x48) = (aim.z * speed) >> 4;
        speed = Shot33_speed_accel;
        *(s16 *)(shot + 0x4C) = (aim.x * speed) >> 4;
        *(s16 *)(shot + 0x4E) = (aim.y * speed) >> 4;
        *(s16 *)(shot + 0x50) = (aim.z * speed) >> 4;
    }
    Shot33_matrix_set(shot);
}

/* Moves the object on to the next mode. */
void Shot33_mode2(void *obj) {
    M2C_FIELD(obj, u8 *, 8) = (u8) (M2C_FIELD(obj, u8 *, 8) + 1);
}

/* Moves the object on to the next mode. */
void Shot33_mode3(void *obj) {
    M2C_FIELD(obj, u8 *, 8) = (u8) (M2C_FIELD(obj, u8 *, 8) + 1);
}

/* Moves the object on to the next mode. */
void Shot33_mode4(void *obj) {
    M2C_FIELD(obj, u8 *, 8) = (u8) (M2C_FIELD(obj, u8 *, 8) + 1);
}

extern s16 Shot33_speed_max;
void Shot33_hit_add();
/* Mode 5, the flight: steers toward the target point at 0xB8 and speeds up for 9 frames, then flies straight until
   frame 0x3C. A touch or map hit, or time up, goes to mode 6. Leaves a variant 0xFE copy every 8th frame. */
void Shot33_fly(u8 *shot) {
    StageBeamSvec turned;
    StageBeamSvec normal;
    StageBeamVec delta;
    s32 hit;
    u8 *effect;
    u8 count;
    s32 speed;

    hit = Shot_hit_check(shot, 0);
    if (hit != 0) {
        if (hit != 0x7FFF || (*(s32 *)(shot + 0xC4) & 0xFF000000)) {
            shot[9] = 0;
            shot[0xA] = 0;
            shot[0xB] = 0;
            shot[8]++;
        }
    }
    *(StageBeamVec *)(shot + 0x34) = *(StageBeamVec *)(shot + 0x1C);
    *(StageBeamSvec *)(shot + 0x2C) = *(StageBeamSvec *)(shot + 0x14);
    if ((shot[0xA] & 7) == 0) {
        effect = (u8 *)Shot_alloc();
        if (effect != NULL) {
            effect[0] = 1;
            effect[2] = 0x33;
            effect[3] = 0xFE;
            *(StageBeamSvec *)(effect + 0xAC) = *(StageBeamSvec *)(shot + 0x14);
        }
    }
    count = ++shot[0xA];
    if (count < 10) {
        delta.x = (*(s16 **)(shot + 0xB8))[0] - *(s16 *)(shot + 0x14);
        delta.y = (*(s16 **)(shot + 0xB8))[1] - *(s16 *)(shot + 0x16);
        delta.z = (*(s16 **)(shot + 0xB8))[2] - *(s16 *)(shot + 0x18);
        if ((u32)(delta.x + 0x687E) > 0xD0FC || (u32)(delta.y + 0x687E) > 0xD0FC ||
            (u32)(delta.z + 0x687E) > 0xD0FC) {
            delta.x >>= 2;
            delta.y >>= 2;
            delta.z >>= 2;
        }
        VectorNormalS(&delta, &normal);
        Vec_turn_toward(&turned, &normal, shot + 0xCC, 0x165, 0xFF069DA);
        *(StageBeamSvec *)(shot + 0xCC) = turned;
        speed = *(s16 *)(shot + 0x6E);
        *(s16 *)(shot + 0x44) = (turned.x * speed) >> 4;
        *(s16 *)(shot + 0x46) = (turned.y * speed) >> 4;
        *(s16 *)(shot + 0x48) = (turned.z * speed) >> 4;
        speed = *(s16 *)(shot + 0x6E) + Shot33_speed_accel;
        if (speed >= Shot33_speed_max) {
            *(s16 *)(shot + 0x6E) = Shot33_speed_max;
        } else {
            *(s16 *)(shot + 0x6E) = speed;
        }
        goto fly;
    }
    if (count < 0x3C) {
    fly:
        *(s32 *)(shot + 0x1C) += *(s16 *)(shot + 0x44) << 8;
        *(s32 *)(shot + 0x20) += *(s16 *)(shot + 0x46) << 8;
        *(s32 *)(shot + 0x24) += *(s16 *)(shot + 0x48) << 8;
        *(s16 *)(shot + 0xAC) = *(s16 *)(shot + 0x14) = *(u16 *)(shot + 0x1E);
        *(s16 *)(shot + 0xAE) = *(s16 *)(shot + 0x16) = *(u16 *)(shot + 0x22);
        *(s16 *)(shot + 0xB0) = *(s16 *)(shot + 0x18) = *(u16 *)(shot + 0x26);
    } else {
        shot[9] = 0;
        shot[0xA] = 0;
        shot[0xB] = 0;
        shot[8]++;
    }
    shot[0xB]++;
    Shot33_matrix_set(shot);
    Shot33_hit_add(shot);
}

extern s16 Shot33_fan_angle_tbl[];
extern s32 ratan2(s32, s32);
/* Mode 6: first frame, if near the ground, throws 3 level shots of kind 0x32 variant 3 (5 at difficulty 2) in a fan
   toward the player; then fades out over 16 frames and is freed. */
void Shot33_burst(u8 *shot) {
    s32 unused[4];
    u8 *effect;
    s32 count;
    s32 angle;
    s32 i;
    s32 shade;

    if (shot[9] == 0) {
        shot[0xA] = 0x10;
        shot[9]++;
        if (*(s16 *)(shot + 0x16) >= -0x1E) {
            Sound_call2(0x1F6, shot + 0x14);
            count = 3;
            angle = ratan2(*(s16 *)&Player_pos - *(s16 *)(shot + 0x14),
                           Player_pos_z - *(s16 *)(shot + 0x18));
            if (D_800C1B6B >= 2) {
                count = 5;
            }
            for (i = 0; i < count; i++) {
                effect = (u8 *)Shot_alloc();
                if (effect != NULL) {
                    effect[0] = 1;
                    effect[2] = 0x32;
                    effect[3] = 3;
                    *(s16 *)(effect + 0x44) = rsin(angle + Shot33_fan_angle_tbl[i]);
                    *(s16 *)(effect + 0x46) = 0;
                    *(s16 *)(effect + 0x48) = rcos(angle + Shot33_fan_angle_tbl[i]);
                    *(StageBeamSvec *)(effect + 0x14) = *(StageBeamSvec *)(shot + 0x14);
                }
            }
        }
    } else {
        if (--shot[0xA] == 0) {
            Shot_free(shot);
        }
    }
    shade = shot[0xA];
    *(s32 *)(shot + 0xB4) = 0x2000000 | (shade << 3) | (shade << 11) | (shade << 19);
}

/* Adds the shot's hit sphere, radius half its size, and clears its hit word; the attack value is higher at
   difficulty 2. */
void Shot33_hit_add(u8 *shot) {
    if (D_800C1B6B >= 2) {
        Hit_sphere_add(shot + 0x14, *(s16 *)(shot + 0xB2) / 2, 0, 0xA000, shot[1],
                      (s32 *)(shot + 0xC4), 0x40A0060, 0, 0x80);
    } else {
        Hit_sphere_add(shot + 0x14, *(s16 *)(shot + 0xB2) / 2, 0, 0xA000, shot[1],
                      (s32 *)(shot + 0xC4), 0x40A0040, 0, 0x80);
    }
    *(s32 *)(shot + 0xC4) = 0;
}

/* Spawns a blast (effect 0x80 variant 2) at the object's position. No call or table reaching it was found. */
void Shot33_blast_spawn(actor)
    u8 *actor;
{
    u8 *child = Effect_alloc();

    if (child != 0) {
        child[0] = 5;
        child[2] = 0x80;
        child[3] = 2;
        *(u16 *)(child + 0x38) = *(u16 *)(actor + 0x14);
        *(u16 *)(child + 0x3A) = *(u16 *)(actor + 0x16);
        *(u16 *)(child + 0x3C) = *(u16 *)(actor + 0x18);
    }
}

/* Builds the drawing matrix: heading from the x and z of the velocity, a turn about its x axis from byte 0xB, scaled by
   the size at 0xB2. */
void Shot33_matrix_set(u8 *shot) {
    StageBeamSvec rot;
    StageBeamVec scale;
    s32 dx;
    s32 dz;

    dx = *(s16 *)(shot + 0x44);
    dz = *(s16 *)(shot + 0x48);
    rot.x = shot[0xB] << 7;
    rot.y = ratan2(dx, dz) + 0x800;
    rot.z = 0;
    RotMatrixYXZ(&rot, shot + 0x8C);
    scale.x = scale.y = scale.z = *(s16 *)(shot + 0xB2);
    ScaleMatrix(shot + 0x8C, &scale);
}

/* Mode 7 (variant 0xFF): lowers the grey level in byte 0xB by 0x20 a frame and frees the shot at 0. */
void Shot33_fade(u8 *shot) {
    s32 shade;

    shade = (u8)(shot[0xB] -= 0x20);
    if (shade <= 0) {
        Shot_free(shot);
    } else {
        *(s32 *)(shot + 0xB4) = 0x2000000 | (shade << 16) | (shade << 8) | shade;
    }
}

/* Mode 8 (variant 0xFE, the copy left behind in flight): counts bytes 0xA and 0xB up by 8 and frees the shot when
   0xB reaches 0xF0. */
void Shot33_mode8(void *shot) {
    M2C_FIELD(shot, u8 *, 0xB) = (u8) (M2C_FIELD(shot, u8 *, 0xB) + 8);
    M2C_FIELD(shot, u8 *, 0xA) = (u8) (M2C_FIELD(shot, u8 *, 0xA) + 8);
    if ((u8) M2C_FIELD(shot, u8 *, 0xB) >= 0xF0U) {
        Shot_free(shot);
    }
}

/* Blends the fog from the four values at 0x2C to the four at 0x14: byte 0xA counts up to the length in byte 0xB,
   then the shot is freed. */
void Shot33_fog_blend(u8 *shot) {
    s32 length;
    s32 frame;

    length = shot[0xB];
    frame = shot[0xA];
    if (length == 0) {
        Shot_free(shot);
    } else {
        Fog_set(
            (*(s16 *)(shot + 0x2C) * (length - frame) + *(s16 *)(shot + 0x14) * frame) / length,
            (*(s16 *)(shot + 0x2E) * (length - frame) + *(s16 *)(shot + 0x16) * frame) / length,
            (*(s16 *)(shot + 0x30) * (length - frame) + *(s16 *)(shot + 0x18) * frame) / length,
            (*(s16 *)(shot + 0x32) * (length - frame) + *(s16 *)(shot + 0x1A) * frame) / length);
        shot[0xA]++;
        if (shot[0xB] < shot[0xA]) {
            Shot_free(shot);
        }
    }
}

/* Blends the fog from the four values at 0x2C to the four at 0x14: byte 0xA counts up to the length in byte 0xB,
   then the shot is freed. */
void Shot33_fog_blend_current(u8 *work) {
    s32 total;
    s32 step;

    total = work[0xB];
    step = work[0xA];
    if (total == 0) {
        Shot_free(work);
    } else {
        Fog_set(
            (*(s16 *)(work + 0x2C) * (total - step) + *(s16 *)(work + 0x14) * step) / total,
            (*(s16 *)(work + 0x2E) * (total - step) + *(s16 *)(work + 0x16) * step) / total,
            (*(s16 *)(work + 0x30) * (total - step) + *(s16 *)(work + 0x18) * step) / total,
            (*(s16 *)(work + 0x32) * (total - step) + *(s16 *)(work + 0x1A) * step) / total);
        work[0xA]++;
        if (work[0xB] < work[0xA]) {
            Shot_free(work);
        }
    }
}

extern s32 (*Shot34_mode_tbl[])();

/* Runs the shot's mode routine, then clears the hit word at 0xD0 so a hit is seen once. */
void Shot34_main(void *actor) {
    Shot34_mode_tbl[M2C_FIELD(actor, u8 *, 8)]();
    M2C_FIELD(actor, s32 *, 0xD0) = 0;
}

extern u8 D_8013318C[];
void Shot34_play();
/* Mode 0: the shot is a piece carried on a part of another object (id at 0xC, part number at 0xD). Keeps the
   owner's pointer at 0xF0, takes its pointer at 0x88, gives itself life 0x400, sets the flags that make it
   follow that part (0x40 and 0x10 at 0xBC), goes to mode 1 and runs it. */
void Shot34_init(u8 *work) {
    *(u8 **)(work + 0xF0) = (u8 *)Obj_work_get(*(s8 *)(work + 0xC));
    *(s32 *)(work + 0x54) = 0;
    *(s32 *)(work + 0x58) = 0;
    *(s32 *)(work + 0x64) = 0;
    work[0] |= 0x26;
    *(s32 *)(work + 0x88) = *(s32 *)(*(u8 **)(work + 0xF0) + 0x88);
    *(s16 *)(work + 0xB2) = *(s8 *)(work + 0xD);
    *(s16 *)(work + 0xBC) = 0x50;
    *(s32 *)(work + 0xF4) = 0x1000;
    *(s32 *)(work + 0xF8) = 0x1000;
    *(s32 *)(work + 0xFC) = 0x1000;
    *(s16 *)(work + 0x6E) = 0x400;
    *(u8 **)(work + 0x78) = D_8013318C;
    *(s32 *)(work + 0xC0) = 0;
    *(s32 *)(work + 0xC4) = 0;
    *(s32 *)(work + 0xD0) = 0;
    work[8] = 1;
    work[9] = 0;
    *(s32 *)(work + 0xB4) = 0x808080;
    Shot34_play(work);
}

typedef struct { s16 x, y, z, pad; } Pos_80123260;
typedef struct { s16 x, y, z; u16 color; } Part_80123260;
typedef struct { s32 x, y, z, pad; } Fixed_80123260;
typedef struct { s32 m[8]; } Matrix_80123260;

typedef struct {
    u8 flags;
    u8 pad01[0xE - 1];
    u8 endFlags;
    u8 drawFlags;
    u8 pad10[0x180 - 0x10];
    Part_80123260 parts[24];
    Matrix_80123260 matrices[16];
} Owner_80123260;

typedef struct {
    u16 flags;
    s16 random;
    u8 pad04[6];
    s16 timer;
    u8 pad0C[0x34 - 0xC];
    Owner_80123260 *owner;
    u8 pad38[0x48 - 0x38];
    s16 drop;
} Work_80123260;

typedef struct {
    u8 flags;
    u8 pad01[8];
    u8 state;
    s16 step;
    u8 pad0C;
    s8 index;
    u8 pad0E[6];
    Pos_80123260 pos;
    Fixed_80123260 fixed;
    Pos_80123260 lastPos;
    Fixed_80123260 lastFixed;
    u8 pad44[0x54 - 0x44];
    Pos_80123260 angle;
    Pos_80123260 lastAngle;
    u8 pad64[0x8C - 0x64];
    Matrix_80123260 matrix;
    Pos_80123260 drawPos;
    s32 color;
    u8 padB8[4];
    Work_80123260 work;
} Actor_80123260;

/* Mode 1, a piece of a jointed boss. With work flag 0x40 it follows its owner's part (the whole position with
   0x10, else x and z only). The owner's byte 0xF orders: bit 4 starts action 1 (drop), bit 0x40 action 2
   (lower). Byte 0xE starts action 3 (fly): bit 2 for parts below 7, bit 1 for parts 8 and up. */
void Shot34_play(void *arg) {
    extern void (*Shot34_act_tbl[])();
    Actor_80123260 *actor = arg;
    Work_80123260 *work = &actor->work;
    s32 color;
    u16 shade;

    actor->lastPos = actor->pos;
    actor->lastFixed = actor->fixed;
    actor->lastAngle = actor->angle;
    work->random = rand();
    if (work->flags & 0x40) {
        if (work->flags & 0x10) {
            actor->pos = *(Pos_80123260 *)&work->owner->parts[actor->index];
            actor->fixed.x = actor->pos.x << 16;
            actor->fixed.y = actor->pos.y << 16;
            actor->fixed.z = actor->pos.z << 16;
            if (!(work->owner->flags & 2)) {
                actor->flags &= ~2;
            } else {
                actor->flags |= 2;
                shade = work->owner->parts[0].color;
                color = (shade & 0x1F) << 3;
                color |= (shade & 0x3E0) << 6;
                color |= (shade & 0x7C00) << 9;
                if ((work->owner->drawFlags & 2) && (shade & 0x8000)) {
                    actor->color = color | 0x2E000000;
                } else {
                    actor->color = color;
                }
            }
        } else {
            actor->pos.x = work->owner->parts[actor->index].x;
            actor->pos.z = work->owner->parts[actor->index].z;
            actor->fixed.x = actor->pos.x << 16;
            actor->fixed.z = actor->pos.z << 16;
        }
    }
    if (work->owner->drawFlags & 4) {
        actor->state = 1;
        actor->step = 0;
        work->flags &= ~0x10;
        actor->pos.y -= 0x400;
        actor->fixed.y = actor->pos.y << 16;
        work->drop = work->owner->parts[6].y - 0x400 < 0 ? 0x400 - work->owner->parts[6].y : work->owner->parts[6].y - 0x400;
    }
    if (work->owner->drawFlags & 0x40) {
        actor->state = 2;
        actor->step = 0;
        work->flags &= ~0x10;
    }
    if ((work->owner->endFlags & 2) && actor->index < 7) {
        actor->state = 3;
        actor->step = 0;
        work->flags &= ~0x50;
    }
    if ((work->owner->endFlags & 1) && actor->index >= 8) {
        actor->state = 3;
        actor->step = 0;
        work->flags &= ~0x50;
    }
    Shot34_act_tbl[actor->state](actor);
    if (work->flags & 0x40) {
        actor->matrix = work->owner->matrices[actor->index];
    }
    actor->drawPos = actor->pos;
    actor->drawPos.pad = actor->index;
    if (work->flags & 1) {
        actor->state = 0;
        actor->step = 0;
        work->flags &= ~1;
    }
    if (work->timer != 0) {
        work->timer--;
    }
}

/* Gives the shot slot back. */
void Shot34_free(void) {
    ((void (*)())Shot_free)();
}

/* Does nothing. */
void Shot34_act0(void) {
}

/* Action 1, drop: hidden until the owner sets bit 8 of its byte 0xF, then fades in and falls with growing
   speed, shedding effect 0x1D. The first piece to land in a frame shakes the camera (and makes the blast if it is
   the piece of part 5). Waits about 16 frames, tells the owner (bit 0x10 of the same byte), rises back to its part in
   60 frames and goes back to action 0. */
void Shot34_act_drop(u8 *shot) {
    u8 *sub;
    u8 *effect;

    sub = shot + 0xBC;
    switch (shot[0xA]) {
    case 0:
        if (!((*(u8 **)(shot + 0xF0))[0xF] & 8)) {
            shot[0] &= 0xFD;
            break;
        }
        *(s32 *)(shot + 0xB4) = 0x2E000000;
        *(s16 *)(shot + 0x4E) = 8;
        *(s16 *)(shot + 0x46) = 0;
        *(s16 *)(shot + 0xC0) = 0;
        shot[0] |= 2;
        shot[0xA]++;
    case 1:
        *(s16 *)(sub + 0x48) -= *(u16 *)(shot + 0x46);
        if (*(u32 *)(shot + 0xB4) < 0x2E808080) {
            *(u32 *)(shot + 0xB4) += 0x80808;
        } else {
            *(u32 *)(shot + 0xB4) = 0x808080;
        }
        effect = (u8 *)Effect_alloc();
        if (effect != NULL) {
            effect[0] = 5;
            effect[2] = 0x1D;
            effect[3] = 0x42;
            effect[0xD] = 3;
            effect[0xE] = 0;
            *(StagePos8 *)(effect + 0x38) = *(StagePos8 *)(shot + 0x14);
            *(s16 *)(effect + 0x38) += (rand() & 0xFF) - 0x80;
            *(s16 *)(effect + 0x3A) += (rand() & 0xFF) - 0x80;
            *(s16 *)(effect + 0x3C) += (rand() & 0xFF) - 0x80;
        }
        *(s16 *)(sub + 4) += 1;
        if (*(s16 *)(sub + 0x48) < 0) {
            u8 *owner = *(u8 **)(sub + 0x34);

            if (!(owner[0xF] & 0x20)) {
                owner[0xF] |= 0x20;
                Swing_Camera2(0x10, 0x400, 0x2000, shot + 0x14);
                if (*(s8 *)(shot + 0xD) == 5) {
                    effect = (u8 *)Effect_alloc();
                    if (effect != NULL) {
                        effect[0] = 5;
                        effect[2] = 0x80;
                        effect[3] = 6;
                        effect[0xF] = 2;
                        *(StagePos8 *)(effect + 0x38) = *(StagePos8 *)(*(u8 **)(sub + 0x34) + 0x14);
                        *(s16 *)(effect + 0x3A) = Obj_ground_height_get(shot);
                        Sound_call2(0x1E0, shot + 0x14);
                    }
                }
            }
            shot[0xA]++;
            *(s16 *)(sub + 4) = 0x10;
        } else {
            *(s32 *)(shot + 0x20) = (*(s16 *)(shot + 0x16) += *(u16 *)(shot + 0x46)) << 16;
            *(s16 *)(shot + 0x46) += *(u16 *)(shot + 0x4E);
        }
        break;
    case 2:
        if (--*(s16 *)(shot + 0xC0) < 0) {
            u8 *owner;

            shot[0xA]++;
            owner = *(u8 **)(shot + 0xF0) + *(s8 *)(shot + 0xD) * 8;
            *(s16 *)(shot + 0x46) = (*(s16 *)(owner + 0x182) - *(s16 *)(shot + 0x16)) / 60;
            *(s16 *)(shot + 0xC0) = 0x3C;
            (*(u8 **)(shot + 0xF0))[0xF] |= 0x10;
        }
        break;
    case 3:
        if (--*(s16 *)(shot + 0xC0) < 0) {
            u8 *owner = *(u8 **)(shot + 0xF0) + *(s8 *)(shot + 0xD) * 8;

            *(s16 *)(shot + 0x16) = *(u16 *)(owner + 0x182);
            *(s32 *)(shot + 0x20) = *(s16 *)(shot + 0x16) << 16;
            *(s16 *)(shot + 0xBC) |= 0x11;
        } else {
            *(s32 *)(shot + 0x20) = (*(s16 *)(shot + 0x16) += *(u16 *)(shot + 0x46)) << 16;
        }
        break;
    }
}

/* Action 2, lower: moves down in 8 frames by the owner's height above a point 0x20 below its ground, stays until the
   owner sets bit 0x80 of its byte 0xF, moves back up in 8, takes its part's height again, goes back to action 0
   and tells the owner (bit 0x10). */
void Shot34_act_lower(u8 *shot) {
    u8 *sub;
    s32 ground;

    sub = shot + 0xBC;
    switch (shot[0xA]) {
    case 0:
        shot[0xA]++;
        {
            ground = Obj_ground_height_get(*(u8 **)(shot + 0xF0));
            ground += 0x20;

            *(s16 *)(shot + 0x4E) = (*(s16 *)(*(u8 **)(shot + 0xF0) + 0x16) - ground) / 8;
        }
        *(s16 *)(shot + 0xC0) = 8;
    case 1:
        if (*(s16 *)(sub + 4) != 0) {
            *(s32 *)(shot + 0x20) = (*(s16 *)(shot + 0x16) -= *(s16 *)(shot + 0x4E)) << 16;
            *(s16 *)(sub + 4) -= 1;
        } else if (*(s8 *)(*(u8 **)(sub + 0x34) + 0xF) & 0x80) {
            shot[0xA]++;
            *(s16 *)(sub + 4) = 8;
        }
        break;
    case 2:
        if (*(s16 *)(shot + 0xC0) != 0) {
            *(s16 *)(shot + 0x16) += *(u16 *)(shot + 0x4E);
            *(s32 *)(shot + 0x20) = *(s16 *)(shot + 0x16) << 16;
            (*(s16 *)(shot + 0xC0))--;
        } else {
            u8 *joint = *(u8 **)(shot + 0xF0) + *(s8 *)(shot + 0xD) * 8;

            *(s16 *)(shot + 0x16) = *(u16 *)(joint + 0x182);
            *(s32 *)(shot + 0x20) = *(s16 *)(shot + 0x16) << 16;
            *(s16 *)(shot + 0xBC) |= 0x11;
            (*(u8 **)(shot + 0xF0))[0xF] |= 0x10;
        }
        break;
    }
}

RODATA_FILE(08);
typedef struct {
    s16 x, y, z, pad;
} Pos_80123C00;

typedef struct Owner_80123C00 {
    u8 pad00[0xC];
    u8 bursts;
    u8 pad0D;
    u8 signals;
    u8 flags;
    u8 pad10[4];
    Pos_80123C00 pos;
    u8 pad1C[0x3A];
    s16 heading;
    u8 pad58[0x128];
    Pos_80123C00 muzzles[1];
} Owner_80123C00;

typedef struct {
    u16 flags;
    s16 pad02;
    s16 timer;
    u8 pad06[0x2E];
    Owner_80123C00 *owner;
} Work_80123C00;

typedef struct {
    u8 flags;
    u8 pad01[9];
    u8 step;
    u8 pad0B[2];
    s8 muzzle;
    u8 pad0E[6];
    Pos_80123C00 pos;
    s32 fixedX, fixedY, fixedZ;
    u8 pad28[0x24];
    s16 speed;
    u8 pad4E[0x66];
    s32 color;
    u8 padB8[4];
    Work_80123C00 work;
} Shot_80123C00;

/* Action 3, fly: goes off along the owner's heading for a time set by the distance to the player, fades,
   hides and adds 1 to the owner's byte 0xC. When the owner sets bit 4 of its byte 0xE it reappears on its
   part, fades in, goes back to action 0 and tells the owner (bit 0x10 of byte 0xF). */
void Shot34_act_fly(void *arg) {
    s32 Vec_distance_xz();
    Shot_80123C00 *shot = arg;
    Work_80123C00 *work = &shot->work;

    switch (shot->step) {
    case 0:
        shot->color = 0x808080;
        shot->speed = 0x60;
        shot->step++;
        work->timer = ((s32 (*)(void *, void *))Vec_distance_xz)(&work->owner->pos, &Player_pos) / (shot->speed + 0x10);
        Sound_call2(0x1DA, (u8 *)&shot->pos);
    case 1:
        Vec_move_by_heading(&shot->pos, &shot->fixedX, work->owner->heading, shot->speed << 4, 0, 0);
        if (--work->timer < 0) {
            shot->step++;
            work->timer = 4;
            shot->color = 0x2E505050;
        }
        break;
    case 2:
        Vec_move_by_heading(&shot->pos, &shot->fixedX, work->owner->heading, shot->speed << 4, 0, 0);
        shot->color -= 0x101010;
        if (--work->timer < 0) {
            shot->step++;
            shot->flags &= 0xFD;
            work->owner->bursts++;
            Sound_call2(0x1DB, (u8 *)&shot->pos);
        }
        break;
    case 3:
        if (work->owner->signals & 4) {
            shot->flags |= 2;
            shot->step++;
            shot->pos = work->owner->muzzles[shot->muzzle];
            shot->fixedX <<= 16;
            shot->fixedY <<= 16;
            shot->fixedZ <<= 16;
            work->timer = 4;
            work->flags |= 0x40;
        }
        break;
    case 4:
        shot->color += 0x101010;
        shot->pos = work->owner->muzzles[shot->muzzle];
        shot->fixedX <<= 16;
        shot->fixedY <<= 16;
        shot->fixedZ <<= 16;
        if (--work->timer < 0) {
            shot->color = 0x808080;
            work->owner->flags |= 0x10;
            work->flags |= 0x11;
        }
        break;
    }
}

extern u8 D_80133198[];
/* Entry: the first frame sets the model of shot kind 0x31 (the kind byte is put back after) with no map box.
   Every frame it rebuilds the matrix from the angles with the scale vector D_80133198, one eighth on each axis.
   Nothing here moves it or ends it. A scene's spawn list places six of them, variants 0 to 5. */
void Shot35_main(u8 *shot) {
    u8 *matrix;

    if (shot[8] == 0) {
        shot[0] |= 6;
        *(StageBeamSvec *)(shot + 0xAC) = *(StageBeamSvec *)(shot + 0x14);
        shot[2] = 0x31;
        Obj_model_set((s32)shot, (s32)(shot + 3));
        shot[2] = 0x35;
        *(s32 *)(shot + 0xB4) = 0x808080;
        *(s32 *)(shot + 0x78) = 0;
        shot[8]++;
    }
    matrix = shot + 0x8C;
    *(s32 *)(shot + 0x1C) = *(s16 *)(shot + 0x14) << 16;
    *(s32 *)(shot + 0x20) = *(s16 *)(shot + 0x16) << 16;
    *(s32 *)(shot + 0x24) = *(s16 *)(shot + 0x18) << 16;
    RotMatrixYXZ(shot + 0x54, matrix);
    ScaleMatrix(matrix, D_80133198);
    *(StageBeamSvec *)(shot + 0xAC) = *(StageBeamSvec *)(shot + 0x14);
}

/* Entry: runs the mode routine. */
void Small_obj00_main(u8 *obj) {
    Small_obj00_mode_tbl[obj[0x8]](obj);
}

RODATA_FILE(09);
extern s32 *Small_obj00_zone_tbl[];
extern s8 Small_obj00_watch_list;
extern u8 D_8013975D;
s32 Sce_flag_off(s32);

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
    D_8013975D = 0xFF;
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
extern s32 D_8013974C, D_80139750, D_80139754, D_80139758;

/* What an area switches on when a watched object is gone: one record per object. */
typedef struct {
    u8 pad0[0x14];
    s32 flag;
} AreaEvent_801179AC;

/* One rectangle of the map, in grid squares. The list ends at start == -1. */
typedef struct {
    s16 start;
    s16 id;
    s8 left, top;
    u8 width, height;
    AreaEvent_801179AC *events;
} MapArea_801179AC;

/* A watched object and the event record that belongs to it. The list ends at object == 0xFF. */
typedef struct {
    s8 event;
    u8 object;
} WatchedObject_801179AC;

typedef void (*AreaHandler_801179AC)(u8 *);

#define WATCHED_801179AC ((WatchedObject_801179AC *)&Small_obj00_watch_list)

/* Looks the watched object up and works out whether it has gone since the last
   look: `m` keeps the bits that were set then and are clear now, `n` is the
   object's bit number.
   The original worked on a few reused variables, one step per statement, and
   used one variable first for the earlier bits and then for the object. Each
   of those shows in the registers: written as one expression, or with a
   variable of its own for each value, the object pointer is copied out of v0
   too early and `m` and `n` land in other registers. */
#define LOOK_UP_801179AC(now, before) \
    found = ((u8 *(*)(u8))Obj_work_get)(watch->object); \
    m = (now); \
    obj = (u8 *)(before); \
    m ^= (u32)obj; \
    m &= (u32)obj; \
    n = watch->object; \
    n &= 0x1F; \
    obj = found

/* The same test where the object itself is not needed. */
#define GONE_801179AC(now, before) \
    m = ((now) ^ (before)) & (before); \
    n = watch->object & 0x1F

#define SWITCH_ON_801179AC() Sce_flag_on(area->events[watch->event].flag)

/* Follows the player across the zones (rectangles of 512-unit grid squares) of the area's zone list.
   When the player is inside a zone other than the current one: each watched object that has gone since the
   last frame gets its event's story flag set, every other watched object is put in mode 2 and run (which
   removes it; this includes one that went earlier, as the list is not shortened), the zone is noted and this
   object goes to mode 2, which creates the new zone's objects. For the current zone only the flags of the
   gone objects are set. Ends by remembering which pool slots are in use, for the next comparison. */
void Small_obj00_play(u8 *watcher) {
    u8 *work = watcher + 0x14;
    MapArea_801179AC *area;
    WatchedObject_801179AC *watch;
    s32 n; /* the player's column first, a bit number later: one variable in the original */
    u32 m;
    u8 *found;
    s32 row;
    u8 *obj;

    for (area = *(MapArea_801179AC **)(watcher + 0x14); area->start != -1; area++) {
        if (area->id != (s8)work[8]) {
            n = ((s16)*(u16 *)&Player_pos >> 9) - area->left;
            row = ((s16)*(u16 *)&Player_pos_z >> 9) - area->top;
            if ((u32)n < area->width && (u32)row < area->height) {
                if ((s8)work[8] != -1) {
                    for (watch = WATCHED_801179AC; watch->object != 0xFF; watch++) {
                        switch (Obj_class_from_id(watch->object)) {
                        case 0x20:
                            LOOK_UP_801179AC(Actor_live_bits, D_80139750);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_801179AC();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_801179AC ***)0x1F800058)[obj[2]][obj[4]](obj);
                            }
                            break;
                        case 0x40:
                            LOOK_UP_801179AC(Big_actor_live_bits, D_8013974C);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_801179AC();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_801179AC ***)0x1F80005C)[obj[2]][obj[4]](obj);
                            }
                            break;
                        case 0x60:
                            LOOK_UP_801179AC(Shot_live_bits, D_80139754);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_801179AC();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_801179AC **)0x1F800060)[obj[2]](obj);
                            }
                            break;
                        case 0xE0:
                            LOOK_UP_801179AC(Small_obj_live_bits, D_80139758);
                            if (m & (0x80000000U >> n)) {
                                SWITCH_ON_801179AC();
                            } else {
                                obj[8] = 2;
                                (*(AreaHandler_801179AC **)0x1F80006C)[obj[2]](obj);
                            }
                            break;
                        }
                    }
                }
                *(MapArea_801179AC **)(work + 4) = area;
                watcher[8] = 2;
            }
        } else {
            for (watch = WATCHED_801179AC; watch->object != 0xFF; watch++) {
                switch (Obj_class_from_id(watch->object)) {
                case 0x20:
                    GONE_801179AC(Actor_live_bits, D_80139750);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_801179AC();
                    }
                    break;
                case 0x40:
                    GONE_801179AC(Big_actor_live_bits, D_8013974C);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_801179AC();
                    }
                    break;
                case 0x60:
                    GONE_801179AC(Shot_live_bits, D_80139754);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_801179AC();
                    }
                    break;
                case 0xE0:
                    GONE_801179AC(Small_obj_live_bits, D_80139758);
                    if (m & (0x80000000U >> n)) {
                        SWITCH_ON_801179AC();
                    }
                    break;
                }
            }
        }
    }
    D_80139750 = Actor_live_bits;
    D_8013974C = Big_actor_live_bits;
    D_80139754 = Shot_live_bits;
    D_80139758 = Small_obj_live_bits;
}

u8 *Actor_alloc();
u8 *Big_actor_alloc();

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

extern void (*Small_obj26_mode_tbl[])(u8 *, u8 *, u8 *);
extern void Small_obj26_matrix_set(u8 *, u8 *);
/* Entry: runs the routine for the mode, handing it the scene record and the block at 0x48 (height scale and
   two turns), then builds the matrix from that block. */
void Small_obj26_main(u8 *obj) {
    u8 *anim = obj + 0x48;

    Small_obj26_mode_tbl[obj[8]](obj, Scene_work, anim);
    Small_obj26_matrix_set(obj, anim);
}

extern u16 D_80133264[];
/* Mode 0: shows the model in plain colour and sets the block at 0x48: full height (0x1000), no turn about Y,
   and a turn about Z taken from a table by variant. */
void Small_obj26_init(u8 *obj, s32 unused, s16 *anim) {
    obj[0] |= 6;
    Obj_model_set((s32)obj, (s32)(obj + 3));
    *(s32 *)(obj + 0x40) = 0x808080;
    anim[0] = 0;
    anim[1] = 0x1000;
    anim[2] = 0;
    anim[3] = D_80133264[obj[3]];
    obj[9] = 0;
    obj[8]++;
}

/* Runs the routine for the variant byte. */
void Small_obj26_play(u8 *obj) {
    D_8013323C[obj[0x3]](obj);
}

/* Variant routine driven by the scene's cue: at part 6, 0x3C frames in, turns about Y by 10 a frame up to
   0x500; at part 0xD, 0x14 frames in, turns back to 0. */
void Small_obj26_swing(u8 *obj, u8 *scene, u8 *anim) {
    switch (obj[9]) {
    case 0:
        if (scene[9] == 6 && M2C_FIELD(scene, s32 *, 0x10) == 0x3C) {
            obj[9]++;
        }
        break;
    case 1:
        M2C_FIELD(anim, s16 *, 4) += 10;
        if (M2C_FIELD(anim, s16 *, 4) == 0x500) {
            obj[9]++;
        }
        break;
    case 2:
        if (scene[9] == 0xD && M2C_FIELD(scene, s32 *, 0x10) == 0x14) {
            obj[9]++;
        }
        break;
    case 3:
        M2C_FIELD(anim, s16 *, 4) -= 10;
        if (M2C_FIELD(anim, s16 *, 4) == 0) {
            obj[9]++;
        }
        break;
    case 4:
        break;
    }
}

/* Variant routine driven by the scene's cue: at part 6, 0x3C frames in, turns about Y by -10 a frame down to
   -0x500; at part 0xD, 0x14 frames in, turns back to 0. */
void Small_obj26_swing_mirror(u8 *obj, u8 *scene, u8 *anim) {
    switch (obj[9]) {
    case 0:
        if (scene[9] == 6 && M2C_FIELD(scene, s32 *, 0x10) == 0x3C) {
            obj[9]++;
        }
        break;
    case 1:
        M2C_FIELD(anim, s16 *, 4) -= 10;
        if (M2C_FIELD(anim, s16 *, 4) == -0x500) {
            obj[9]++;
        }
        break;
    case 2:
        if (scene[9] == 0xD && M2C_FIELD(scene, s32 *, 0x10) == 0x14) {
            obj[9]++;
        }
        break;
    case 3:
        M2C_FIELD(anim, s16 *, 4) += 10;
        if (M2C_FIELD(anim, s16 *, 4) == 0) {
            obj[9]++;
        }
        break;
    case 4:
        break;
    }
}

void Small_obj26_sprite_queue();
/* Variant routine driven by the scene's cue: during part 3, queues the red sprite from frame 5 to 0x35,
   and after frame 0x3F raises the turn about Z (0x4E) by 0x10 a frame until it is 0x400, a quarter turn. */
void Small_obj26_tilt(u8 *obj, u8 *scene, u16 *anim) {
    switch (obj[9]) {
    case 0:
        if (scene[9] == 3) {
            if ((u32)(*(s32 *)(scene + 0x10) - 5) < 0x31) {
                Small_obj26_sprite_queue();
            }
            if (*(s32 *)(scene + 0x10) == 0x3F) {
                obj[9]++;
            }
        }
        break;
    case 2:
        break;
    case 1:
        if ((s16)(anim[3] += 0x10) == 0x400) {
            obj[9]++;
        }
        break;
    }
}

/* Variant routine driven by the scene's cue: at part 6, 0xE frames in, spawns its effect and squashes to half
   height in 2 frames; at part 6, 0x1E frames in, squashes on to nothing in 16. */
void Small_obj26_squash_v3(u8 *obj, u8 *scene, u8 *anim) {
    switch (obj[9]) {
    case 0:
        if (scene[9] == 6 && M2C_FIELD(scene, s32 *, 0x10) == 0xE) {
            Small_obj26_effect_spawn(obj);
            obj[9]++;
        }
        break;
    case 1:
        M2C_FIELD(anim, s16 *, 2) -= 0x400;
        if (M2C_FIELD(anim, s16 *, 2) == 0x800) {
            obj[9]++;
        }
        break;
    case 2:
        if (scene[9] == 6 && M2C_FIELD(scene, s32 *, 0x10) == 0x1E) {
            obj[9]++;
        }
        break;
    case 3:
        M2C_FIELD(anim, s16 *, 2) -= 0x80;
        if (M2C_FIELD(anim, s16 *, 2) == 0) {
            obj[9]++;
        }
        break;
    case 4:
        break;
    }
}

/* Variant routine driven by the scene's cue: at part 6, 0xA frames in, spawns its effect and squashes to half
   height in 2 frames; at part 6, 0x1E frames in, squashes on to nothing in 16. */
void Small_obj26_squash_v4(u8 *obj, u8 *scene, u8 *anim) {
    switch (obj[9]) {
    case 0:
        if (scene[9] == 6 && M2C_FIELD(scene, s32 *, 0x10) == 0xa) {
            Small_obj26_effect_spawn(obj);
            obj[9]++;
        }
        break;
    case 1:
        M2C_FIELD(anim, s16 *, 2) -= 0x400;
        if (M2C_FIELD(anim, s16 *, 2) == 0x800) {
            obj[9]++;
        }
        break;
    case 2:
        if (scene[9] == 6 && M2C_FIELD(scene, s32 *, 0x10) == 0x1E) {
            obj[9]++;
        }
        break;
    case 3:
        M2C_FIELD(anim, s16 *, 2) -= 0x80;
        if (M2C_FIELD(anim, s16 *, 2) == 0) {
            obj[9]++;
        }
        break;
    case 4:
        break;
    }
}

/* Variant routine driven by the scene's cue: at part 5, 8 frames in, spawns its effect and squashes to half
   height in 2 frames; at part 6, 0x1E frames in, squashes on to nothing in 16. */
void Small_obj26_squash_v5(u8 *obj, u8 *scene, u8 *anim) {
    switch (obj[9]) {
    case 0:
        if (scene[9] == 5 && M2C_FIELD(scene, s32 *, 0x10) == 8) {
            Small_obj26_effect_spawn(obj);
            obj[9]++;
        }
        break;
    case 1:
        M2C_FIELD(anim, s16 *, 2) -= 0x400;
        if (M2C_FIELD(anim, s16 *, 2) == 0x800) {
            obj[9]++;
        }
        break;
    case 2:
        if (scene[9] == 6 && M2C_FIELD(scene, s32 *, 0x10) == 0x1E) {
            obj[9]++;
        }
        break;
    case 3:
        M2C_FIELD(anim, s16 *, 2) -= 0x80;
        if (M2C_FIELD(anim, s16 *, 2) == 0) {
            obj[9]++;
        }
        break;
    case 4:
        break;
    }
}

/* Variant routine driven by the scene's cue: at part 6, 0xC frames in, spawns its effect and squashes to half
   height in 2 frames; at part 6, 0x1E frames in, squashes on to nothing in 16. */
void Small_obj26_squash_v6(u8 *obj, u8 *scene, u8 *anim) {
    switch (obj[9]) {
    case 0:
        if (scene[9] == 6 && M2C_FIELD(scene, s32 *, 0x10) == 0xc) {
            Small_obj26_effect_spawn(obj);
            obj[9]++;
        }
        break;
    case 1:
        M2C_FIELD(anim, s16 *, 2) -= 0x400;
        if (M2C_FIELD(anim, s16 *, 2) == 0x800) {
            obj[9]++;
        }
        break;
    case 2:
        if (scene[9] == 6 && M2C_FIELD(scene, s32 *, 0x10) == 0x1E) {
            obj[9]++;
        }
        break;
    case 3:
        M2C_FIELD(anim, s16 *, 2) -= 0x80;
        if (M2C_FIELD(anim, s16 *, 2) == 0) {
            obj[9]++;
        }
        break;
    case 4:
        break;
    }
}

/* Variant routine driven by the scene's cue: at part 6, 8 frames in, spawns its effect and squashes to half
   height in 2 frames; at part 6, 0x1E frames in, squashes on to nothing in 16. */
void Small_obj26_squash_v7(u8 *obj, u8 *scene, u8 *anim) {
    switch (obj[9]) {
    case 0:
        if (scene[9] == 6 && M2C_FIELD(scene, s32 *, 0x10) == 0x8) {
            Small_obj26_effect_spawn(obj);
            obj[9]++;
        }
        break;
    case 1:
        M2C_FIELD(anim, s16 *, 2) -= 0x400;
        if (M2C_FIELD(anim, s16 *, 2) == 0x800) {
            obj[9]++;
        }
        break;
    case 2:
        if (scene[9] == 6 && M2C_FIELD(scene, s32 *, 0x10) == 0x1E) {
            obj[9]++;
        }
        break;
    case 3:
        M2C_FIELD(anim, s16 *, 2) -= 0x80;
        if (M2C_FIELD(anim, s16 *, 2) == 0) {
            obj[9]++;
        }
        break;
    case 4:
        break;
    }
}

/* Variant routine driven by the scene's cue: at part 4, 8 frames in, spawns its effect and squashes to half
   height in 2 frames; at part 6, 0x1E frames in, squashes on to nothing in 16. */
void Small_obj26_squash_v8(u8 *obj, u8 *scene, u8 *anim) {
    switch (obj[9]) {
    case 0:
        if (scene[9] == 4 && M2C_FIELD(scene, s32 *, 0x10) == 8) {
            Small_obj26_effect_spawn(obj);
            obj[9]++;
        }
        break;
    case 1:
        M2C_FIELD(anim, s16 *, 2) -= 0x400;
        if (M2C_FIELD(anim, s16 *, 2) == 0x800) {
            obj[9]++;
        }
        break;
    case 2:
        if (scene[9] == 6 && M2C_FIELD(scene, s32 *, 0x10) == 0x1E) {
            obj[9]++;
        }
        break;
    case 3:
        M2C_FIELD(anim, s16 *, 2) -= 0x80;
        if (M2C_FIELD(anim, s16 *, 2) == 0) {
            obj[9]++;
        }
        break;
    case 4:
        break;
    }
}

/* Builds the matrix at 0x18: scaled (0x11A0 all round for variant 2, else only the height from the block),
   then turned about Y and about Z by the block's two angles (func_8007BE08 turns about Z). */
void Small_obj26_matrix_set(u8 *obj, u8 *anim) {
    StageBeamVec scale;
    u8 *matrix;

    *(s32 *)(obj + 0x18) = 0x1000;
    *(s32 *)(obj + 0x1C) = 0;
    *(s32 *)(obj + 0x20) = 0x1000;
    *(s32 *)(obj + 0x24) = 0;
    *(s32 *)(obj + 0x28) = 0x1000;
    *(s32 *)(obj + 0x2C) = 0;
    *(s32 *)(obj + 0x30) = 0;
    *(s32 *)(obj + 0x34) = 0;
    if (obj[3] == 2) {
        scale.x = scale.y = scale.z = 0x11A0;
    } else {
        scale.x = scale.z = 0x1000;
        scale.y = *(s16 *)(anim + 2);
    }
    matrix = obj + 0x18;
    scale.w = 0;
    ScaleMatrix(matrix, &scale);
    RotMatrixY(*(s16 *)(anim + 4), matrix);
    func_8007BE08(*(s16 *)(anim + 6), matrix);
}

extern u8 *Sprite_queue_alloc(void);
/* Queues one sprite at the object's point, red: it brightens over the scene cue's frames 5 to 0x15, holds to
   0x26 and dims to 0x35. */
void Small_obj26_sprite_queue(u8 *obj, u8 *scene) {
    s16 *position;
    u32 phase;
    u8 *prim;

    position = (s16 *)(obj + 0x38);
    phase = (u8)(*(s32 *)(scene + 0x10) - 5);
    prim = Sprite_queue_alloc();
    if (phase < 0x10) {
        *(s32 *)(prim + 4) = (phase << 3) | 0x2E000000;
    } else if (phase >= 0x21) {
        *(s32 *)(prim + 4) = ((0x30 - phase) << 3) | 0x2E000000;
    } else {
        *(s32 *)(prim + 4) = 0x2E000080;
    }
    *(s32 *)(prim + 8) = ((position[0] - 0x18) & 0xFFFF) | ((position[1] + 0x24) << 16);
    *(s32 *)(prim + 0x10) = position[2] - 0x10;
    *(s32 *)(prim + 0x1C) = 0x7FA0;
    *(s32 *)(prim + 0x24) = 0x7FBF;
    *(s32 *)(prim + 0xC) = 0x3D4860A0;
    *(s32 *)(prim + 0x14) = 0x2E60BF;
    *(s32 *)(prim + 0x18) = 8;
    *(s32 *)(prim + 0x20) = 8;
}

/* Spawns effect kind 0x1C, variant 0, handing it this object's id (0xC) and variant (0xD). */
void Small_obj26_effect_spawn(void *obj) {
    void *effect;

    effect = Effect_alloc();
    if (effect != NULL) {
        M2C_FIELD(effect, s8 *, 0) = 1;
        M2C_FIELD(effect, s8 *, 2) = 0x1C;
        M2C_FIELD(effect, s8 *, 3) = 0;
        M2C_FIELD(effect, u8 *, 0xC) = (u8) M2C_FIELD(obj, u8 *, 1);
        M2C_FIELD(effect, u8 *, 0xD) = (u8) M2C_FIELD(obj, u8 *, 3);
    }
}

/* Entry: shows the model, then by byte 9: 0 rides on the first part of the object whose id is at 0xC; 1 and 2
   take a point turned and drawn at one eighth scale, not added to any origin; 3 is drawn at half scale.
   Nothing here changes byte 9. */
void Small_obj29_main(u8 *obj) {
    StageBeamVec scale;
    StageBeamSvec offset;
    StageBeamSvec out;
    u8 *owner;

    switch (obj[8]) {
    case 0:
        obj[0] |= 6;
        Obj_model_set((s32)obj, (s32)(obj + 3));
        *(s32 *)(obj + 0x40) = 0x808080;
        obj[8]++;
    case 1:
        if (obj[9] == 0) {
            owner = ((u8 *(*)(u8))Obj_work_get)(obj[0xC]);
            *(StageBeamMatrix *)(obj + 0x18) = *(StageBeamMatrix *)(owner + 0x1E8);
            offset.x = 0;
            offset.y = *(s32 *)(obj + 0x48) + 0x5DC;
            offset.z = 0;
            ApplyMatrixSV(owner + 0x1E8, &offset, &out);
            *(s16 *)(obj + 0x38) = out.x + *(u16 *)(owner + 0x180);
            *(s16 *)(obj + 0x3A) = out.y + *(u16 *)(owner + 0x182);
            *(s16 *)(obj + 0x3C) = out.z + *(u16 *)(owner + 0x184);
        } else if (obj[9] == 1) {
            goto aim;
        } else if (obj[9] == 2) {
        aim:
            offset.x = 0;
            offset.y = 0;
            offset.z = 0x200;
            RotMatrixYXZ(&offset, obj + 0x18);
            scale.x = 0x200;
            scale.y = 0x200;
            scale.z = 0x200;
            ScaleMatrix(obj + 0x18, &scale);
            offset.x = 0;
            offset.y = *(s32 *)(obj + 0x48);
            offset.z = 0;
            ApplyMatrixSV(obj + 0x18, &offset, &out);
            *(s16 *)(obj + 0x38) = out.x;
            *(s16 *)(obj + 0x3A) = out.y;
            *(s16 *)(obj + 0x3C) = out.z;
        } else if (obj[9] == 3) {
            offset.x = 0;
            offset.y = 0;
            offset.z = 0;
            RotMatrixYXZ(&offset, obj + 0x18);
            scale.x = 0x800;
            scale.y = 0x800;
            scale.z = 0x800;
            ScaleMatrix(obj + 0x18, &scale);
        }
        break;
    }
}

#include "stage_event_slot.h"
#include "stage_gte_macros.h"

typedef struct { s16 x, y, z, pad; } SVec_80125840;
typedef struct { s32 x, y, z, pad; } Vec_80125840;
typedef struct { s32 rotation[5]; s32 position[3]; } Matrix_80125840;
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
    SVec_80125840 pos;
    s32 color;
    s32 slot;
} Door_80125840;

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
    Door_80125840 *door = work;
    SVec_80125840 playerScreen;
    SVec_80125840 besideScreen;
    SVec_80125840 doorScreen;
    SVec_80125840 beside;
    Vec_80125840 offset;
    Vec_80125840 playerView;
    Vec_80125840 besideView;
    Vec_80125840 doorView;
    Matrix_80125840 turn;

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
        gte_SetRotMatrix((Matrix_80125840 *)0x1F800008);
        gte_SetTransMatrix((Matrix_80125840 *)0x1F800008);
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
s32 Model_find();
extern u8 Game_door_count;
extern s16 D_8015C004[][6];

typedef struct { s16 x, y, z, pad; } Vec16_80125E80;

typedef struct {
    s32 image;
    s32 model;
    s16 x, y, z;
    u8 parts[2];
} Prop_80125E80;

typedef struct { u8 area, room; Prop_80125E80 *props; } PropList_80125E80;

typedef struct {
    u8 u0, v0, u1, v1;
    u16 width, height;
    s16 *cells;
} AreaScratch_80125E80;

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
} Object_80125E80;

typedef struct { u8 value; } Count_80125E80;

typedef struct { s16 x, z; } Offset_80125E80;

#define SCRATCH_80125E80 ((AreaScratch_80125E80 *)0x1F800040)

/* Looks the stage and area up in the door list. At every map block in view whose model is on that list it makes
   the two halves of a door (small objects of kind 0x2F), giving each its variant, quarter turn, door number,
   the block's model and the one to swap in. Adds 1 to the area's door count per door. */
void Small_obj2F_doors_spawn(void) {
    extern u16 Game_stage_no;
    extern PropList_80125E80 D_80133458[];
    extern Offset_80125E80 Small_obj2F_offset_tbl[];
    Vec16_80125E80 pos;
    s32 i, n, x, cell;
    s32 left, right, top, bottom;
    s32 y, group, model;
    Prop_80125E80 *props = (Prop_80125E80 *)1;
    s32 found = 0;
    Object_80125E80 *object;

    for (i = 0; D_80133458[i].area != 0xFF; i++) {
        if (((s8 *)&Game_stage_no)[0] == D_80133458[i].area && ((s8 *)&Game_stage_no)[1] == D_80133458[i].room) {
            props = D_80133458[i].props;
            found = 1;
            break;
        }
    }
    if (found) {
        group = *(u8 *)&Game_door_count;
        left = SCRATCH_80125E80->u0;
        right = SCRATCH_80125E80->u1;
        top = SCRATCH_80125E80->v0;
        bottom = SCRATCH_80125E80->v1;
        for (y = top; y < bottom; y++) {
            for (x = left; x < right; x++) {
                cell = (SCRATCH_80125E80->cells + (x - left))[(y - top) * SCRATCH_80125E80->width];
                if (cell > 0) {
                    model = *((s32 *)Map_block_models[cell].value);
                    n = 0;
                    do {
                        if (props[n].model == model) {
                            for (i = 0; i < 2; i++) {
                                object = ((Object_80125E80 *(*)(void))Small_obj_alloc)();
                                if (object != NULL) {
                                    object->kind = 5;
                                    object->routine = 0x2F;
                                    object->stage = props[n].parts[i] >> 4;
                                    ((void (*)(void *, void *))Obj_model_set)(object, &object->stage);
                                    object->side = props[n].parts[i] & 0xF;
                                    object->group = group;
                                    pos = *(Vec16_80125E80 *)(0x8015C000 + cell * 12);
                                    object->x = (((Vec16_80125E80 *)(0x8015C000 + cell * 12))->x + props[n].x) + Small_obj2F_offset_tbl[object->side].x;
                                    object->z = Small_obj2F_offset_tbl[object->side].z + (D_8015C004[cell][0] + props[n].z);
                                    object->y = D_8015C002[cell][0] + props[n].y;
                                    object->matrix[0] = 0x1000;
                                    object->matrix[1] = 0;
                                    object->matrix[2] = 0x1000;
                                    object->matrix[3] = 0;
                                    object->matrix[4] = 0x1000;
                                    ((void (*)(s32, void *))RotMatrixY)(object->side << 10, object->matrix);
                                    object->cell = cell;
                                    object->model = ((s32 *)Map_block_models[cell].value);
                                    object->image = ((s32 (*)(s32))Model_find)(props[n].image);
                                }
                            }
                            group++;
                            ((Count_80125E80 *)&Game_door_count)->value++;
                        }
                        n++;
                    } while (props[n].image != 0);
                }
            }
        }
    }
}
#undef SCRATCH_80125E80

extern void (*Small_obj31_mode_tbl[])(u8 *, u8 *, u8 *);
extern void Small_obj31_matrix_set(u8 *, u8 *);
/* Entry: runs the routine for the mode, handing it the scene record, then builds the matrix. */
void Small_obj31_main(u8 *obj) {
    u8 *block = obj + 0x48;

    Small_obj31_mode_tbl[obj[8]](obj, Scene_work, block);
    Small_obj31_matrix_set(obj, block);
}

/* Mode 0: shows the model in plain colour; variant 0 starts with its y at 0x100 (below its resting place).
   Goes to mode 1. */
void Small_obj31_init(void *obj) {
    M2C_FIELD(obj, u8 *, 0) = (u8) (M2C_FIELD(obj, u8 *, 0) | 6);
    Obj_model_set((s32) obj, 0);
    M2C_FIELD(obj, s32 *, 0x40) = 0x808080;
    if (M2C_FIELD(obj, u8 *, 3) == 0) {
        M2C_FIELD(obj, s16 *, 0x3A) = 0x100;
    }
    M2C_FIELD(obj, s8 *, 9) = 0;
    M2C_FIELD(obj, u8 *, 8) = (u8) (M2C_FIELD(obj, u8 *, 8) + 1);
}

/* Runs the routine for the variant byte. */
void Small_obj31_play(u8 *obj) {
    D_801335C8[obj[0x3]](obj);
}

/* Variant routine: 5 frames into part 0x19 of the scene, moves up from y 0x100 to 0, 0x20 a frame. */
void Small_obj31_rise(u8 *obj, u8 *scene) {
    switch (obj[9]) {
    case 0:
        if (scene[9] == 0x19 && *(s32 *)(scene + 0x10) == 5) {
            obj[9]++;
        }
        break;
    case 1:
        if ((*(s16 *)(obj + 0x3A) -= 0x20) == 0) {
            obj[9]++;
        }
        break;
    case 2:
        break;
    }
}

/* Variant routine: 0x55 frames into part 4 of the scene, moves down by 8 a frame until y is 0x100. */
void Small_obj31_sink(u8 *obj, u8 *scene) {
    switch (obj[9]) {
    case 0:
        if (scene[9] == 4 && *(s32 *)(scene + 0x10) == 0x55) {
            obj[9]++;
        }
        break;
    case 1:
        if ((*(s16 *)(obj + 0x3A) += 8) == 0x100) {
            obj[9]++;
        }
        break;
    case 2:
        break;
    }
}

/* Builds the matrix at 0x18 at full scale, turned about Y by 64 times the byte at 0xC. */
void Small_obj31_matrix_set(u8 *obj, u8 *unused) {
    StageBeamVec scale;
    u8 *matrix;

    matrix = obj + 0x18;
    *(s32 *)(obj + 0x18) = 0x1000;
    *(s32 *)(obj + 0x1C) = 0;
    *(s32 *)(obj + 0x20) = 0x1000;
    *(s32 *)(obj + 0x24) = 0;
    *(s32 *)(obj + 0x28) = 0x1000;
    *(s32 *)(obj + 0x2C) = 0;
    *(s32 *)(obj + 0x30) = 0;
    *(s32 *)(obj + 0x34) = 0;
    scale.x = 0x1000;
    scale.y = 0x1000;
    scale.z = 0x1000;
    scale.w = 0;
    ScaleMatrix(matrix, &scale);
    RotMatrixY(*(s8 *)(obj + 0xC) << 6, matrix);
}

M2C_UNK Small_obj36_matrix_set(void *);
void Small_obj36_behind_dim(void *arg);
extern s32 (*Small_obj36_mode_tbl[])();

/* Entry of a door half: runs the routine for the mode, builds its matrix from the width at 0xE, and when byte
   0xF is set dims it while the player stands behind it. */
void Small_obj36_main(void *door) {
    Small_obj36_mode_tbl[M2C_FIELD(door, u8 *, 8)]();
    Small_obj36_matrix_set(door);
    if (M2C_FIELD(door, s8 *, 0xF) != 0) {
        Small_obj36_behind_dim(door);
    }
}

/* Runs the routine for the variant byte. */
void Small_obj36_mode0(u8 *obj) {
    D_801335DC[obj[0x3]](obj);
}

M2C_UNK Small_obj36_door_setup(void *);
extern void Small_obj36_door_half_spawn(void *);
extern u16 D_8013361C[];
/* Set-up of a door the game asks about: if story flag 0x5A is already set, swaps the two map blocks and goes to
   mode 2 (remove). Else sets the door up shut with its second half and the see-through test on. */
void Small_obj36_door_init_v0(u8 *door) {
    *(s32 *) (door + 0x44) = 0;
    if (Sce_flag_test(0x5A) != 0) {
        Map_block_model_set(Map_cell_get(D_8013361C), 0x10060200);
        Map_block_model_set(Map_cell_get(D_8013361C + 0x14), 0x10060300);
        door[8] = 2;
    } else {
        Small_obj36_door_setup(door);
        door[0xC] = 0;
        door[0xD] = 0;
        door[0xF] = 1;
        Small_obj36_door_half_spawn(door);
    }
}

extern u16 D_80133624[];
/* Set-up of a door the game asks about: if story flag 0x5B is already set, swaps the two map blocks and goes to
   mode 2 (remove). Else sets the door up shut with its second half and the see-through test on. */
void Small_obj36_door_init_v1(u8 *door) {
    *(s32 *) (door + 0x44) = 0;
    if (Sce_flag_test(0x5b) != 0) {
        Map_block_model_set(Map_cell_get(D_80133624), 0x10060200);
        Map_block_model_set(Map_cell_get(D_80133624 + 0x14), 0x10060300);
        door[8] = 2;
    } else {
        Small_obj36_door_setup(door);
        door[0xC] = 0;
        door[0xD] = 0;
        door[0xF] = 1;
        Small_obj36_door_half_spawn(door);
    }
}

extern u16 D_8013362C[];
/* Set-up of a door the game asks about: if story flag 0x5C is already set, swaps the two map blocks and goes to
   mode 2 (remove). Else sets the door up shut with its second half and the see-through test on. */
void Small_obj36_door_init_v2(u8 *door) {
    *(s32 *) (door + 0x44) = 0;
    if (Sce_flag_test(0x5c) != 0) {
        Map_block_model_set(Map_cell_get(D_8013362C), 0x10060200);
        Map_block_model_set(Map_cell_get(D_8013362C + 0x14), 0x10060300);
        door[8] = 2;
    } else {
        Small_obj36_door_setup(door);
        door[0xC] = 0;
        door[0xD] = 0;
        door[0xF] = 1;
        Small_obj36_door_half_spawn(door);
    }
}

/* Set-up of a door with no story flag: shut, with its second half and the see-through test on. */
void Small_obj36_door_init_v3(u8 *door) {
    *(s32 *)(door + 0x44) = 0;
    Small_obj36_door_setup(door);
    door[0xC] = 0;
    door[0xD] = 0;
    door[0xF] = 1;
    Small_obj36_door_half_spawn(door);
}

extern u16 D_8013363C[];
/* Set-up of variant 4: if story flag 0x56 is set, swaps its two map blocks and goes to mode 2 (remove). Else
   sets the door up shut with the model of kind 0x2F (the kind byte is put back) and its second half. */
void Small_obj36_door_init_v4(u8 *door) {
    *(s32 *)(door + 0x44) = 0;
    if (Sce_flag_test(0x56) != 0) {
        Map_block_model_set(Map_cell_get(D_8013363C), 0x10060100);
        Map_block_model_set(Map_cell_get(D_8013363C + 0x14), 0x10060102);
        door[8] = 2;
    } else {
        door[2] = 0x2F;
        Small_obj36_door_setup(door);
        door[2] = 0x36;
        door[0xC] = 0;
        door[0xD] = 0;
        door[0xF] = 1;
        Small_obj36_door_half_spawn(door);
    }
}

M2C_UNK Small_obj36_door_setup(void *);

/* Set-up of the second half of a door: model (that of kind 0x2F when the first half is variant 4), turned
   half round, see-through test off. */
void Small_obj36_door_half_init(void *door) {
    if (M2C_FIELD(M2C_FIELD(door, void **, 0x44), u8 *, 3) == 4) {
        M2C_FIELD(door, s8 *, 2) = 0x2F;
    }
    Small_obj36_door_setup(door);
    M2C_FIELD(door, s8 *, 2) = 0x36;
    M2C_FIELD(door, s8 *, 0xC) = 1;
    M2C_FIELD(door, s8 *, 0xD) = 1;
    M2C_FIELD(door, s8 *, 0xF) = 0;
}

/* Set-up of a door half that a scene opens: every variant but 6 is turned half round; see-through test off. */
void Small_obj36_door_cue_init(void *door) {
    M2C_FIELD(door, s32 *, 0x44) = 0;
    Small_obj36_door_setup(door);
    M2C_FIELD(door, s8 *, 0xC) = 2;
    M2C_FIELD(door, s8 *, 0xF) = 0;
    M2C_FIELD(door, s8 *, 0xD) = (s8) (M2C_FIELD(door, u8 *, 3) != 6);
}

/* Runs the routine for the variant byte. */
void Small_obj36_mode1(u8 *obj) {
    D_801335FC[obj[0x3]](obj);
}

extern s32 Game_stage_vars;
/* Locked door: when bit 1 of the stage's variables is set, shows message 0xB with the pad off. If the
   key's own story flag is set, the text goes on to ask whether to use the key, and a yes sets story flag 0x5A. With
   that flag set at the end of the message it opens in 32 frames, swaps the two map blocks and goes to mode 2 (remove);
   otherwise it gives the pad back and waits again. */
void Small_obj36_door_ask_v0(u8 *door) {
    u8 state = door[9];

    switch (state) {
    case 0:
        if (Game_stage_vars & 1) {
            door[9] = state + 1;
        }
        break;
    case 1:
        if (!(*(u32 *) Moji_flag & 0x08000000)) {
            MojiTaskExec2(0, 0xB);
            {
                s32 *event;
                u8 *flags;
                event = &Game_stage_vars;
                *event &= ~1;
                flags = &Player_status_flag;
                *flags |= 0x40;
            }
            door[9]++;
        }
        break;
    case 2:
        if (!(*(u32 *) Moji_flag & 0x08000000)) {
            if (Sce_flag_test(0x5A) != 0) {
                door[9]++;
            } else {
                u8 *flags = &Player_status_flag;
                *flags &= 0xBF;
                door[9] = 0;
            }
        }
        break;
    case 3:
        if (*(s8 *) (door + 0xE) == 0x20) {
            Sound_call(0x105, 0, 0);
        }
        if (--*(s8 *) (door + 0xE) == 0) {
            Sound_call(0x185, 0, 0);
            Map_block_model_set(Map_cell_get(D_8013361C), 0x10060200);
            Map_block_model_set(Map_cell_get(D_8013361C + 0x14), 0x10060300);
            {
                u8 *flags = &Player_status_flag;
                *flags &= 0xBF;
            }
            door[8] = 2;
        }
        break;
    }
}

/* Locked door: when bit 2 of the stage's variables is set, shows message 0xF with the pad off. If the
   key's own story flag is set, the text goes on to ask whether to use the key, and a yes sets story flag 0x5B. With
   that flag set at the end of the message it opens in 32 frames, swaps the two map blocks and goes to mode 2 (remove);
   otherwise it gives the pad back and waits again. */
void Small_obj36_door_ask_v1(u8 *door) {
    u8 state = door[9];

    switch (state) {
    case 0:
        if (Game_stage_vars & 2) {
            door[9] = state + 1;
        }
        break;
    case 1:
        if (!(*(u32 *) Moji_flag & 0x08000000)) {
            MojiTaskExec2(0, 0xF);
            {
                s32 *event;
                u8 *flags;
                event = &Game_stage_vars;
                *event &= ~2;
                flags = &Player_status_flag;
                *flags |= 0x40;
            }
            door[9]++;
        }
        break;
    case 2:
        if (!(*(u32 *) Moji_flag & 0x08000000)) {
            if (Sce_flag_test(0x5B) != 0) {
                door[9]++;
            } else {
                u8 *flags = &Player_status_flag;
                *flags &= 0xBF;
                door[9] = 0;
            }
        }
        break;
    case 3:
        if (*(s8 *) (door + 0xE) == 0x20) {
            Sound_call(0x105, 0, 0);
        }
        if (--*(s8 *) (door + 0xE) == 0) {
            Sound_call(0x185, 0, 0);
            Map_block_model_set(Map_cell_get(D_80133624), 0x10060200);
            Map_block_model_set(Map_cell_get(D_80133624 + 0x14), 0x10060300);
            {
                u8 *flags = &Player_status_flag;
                *flags &= 0xBF;
            }
            door[8] = 2;
        }
        break;
    }
}

/* Locked door: when bit 4 of the stage's variables is set, shows message 0x11 with the pad off. If the
   key's own story flag is set, the text goes on to ask whether to use the key, and a yes sets story flag 0x5C. With
   that flag set at the end of the message it opens in 32 frames, swaps the two map blocks and goes to mode 2 (remove);
   otherwise it gives the pad back and waits again. */
void Small_obj36_door_ask_v2(u8 *door) {
    u8 state = door[9];

    switch (state) {
    case 0:
        if (Game_stage_vars & 4) {
            door[9] = state + 1;
        }
        break;
    case 1:
        if (!(*(u32 *) Moji_flag & 0x08000000)) {
            MojiTaskExec2(0, 0x11);
            {
                s32 *event;
                u8 *flags;
                event = &Game_stage_vars;
                *event &= ~4;
                flags = &Player_status_flag;
                *flags |= 0x40;
            }
            door[9]++;
        }
        break;
    case 2:
        if (!(*(u32 *) Moji_flag & 0x08000000)) {
            if (Sce_flag_test(0x5C) != 0) {
                door[9]++;
            } else {
                u8 *flags = &Player_status_flag;
                *flags &= 0xBF;
                door[9] = 0;
            }
        }
        break;
    case 3:
        if (*(s8 *) (door + 0xE) == 0x20) {
            Sound_call(0x105, 0, 0);
        }
        if (--*(s8 *) (door + 0xE) == 0) {
            Sound_call(0x185, 0, 0);
            Map_block_model_set(Map_cell_get(D_8013362C), 0x10060200);
            Map_block_model_set(Map_cell_get(D_8013362C + 0x14), 0x10060300);
            {
                u8 *flags = &Player_status_flag;
                *flags &= 0xBF;
            }
            door[8] = 2;
        }
        break;
    }
}

extern u16 D_80133634[];
/* Door that opens and shuts again: bit 8 of the stage's variables opens it in 32 frames and swaps its two map
   blocks; once the player is more than 0x200 from z 0x500 it swaps them back and closes. Drawn only while its
   width is not 0. */
void Small_obj36_door_reclose(u8 *door) {
    switch (door[9]) {
    case 0:
        if (Game_stage_vars & 8) {
            door[9]++;
        }
        break;
    case 1:
        if (*(s8 *)(door + 0xE) == 0x20) {
            Sound_call(0x105, 0, 0);
        }
        door[0xE]--;
        if (*(s8 *)(door + 0xE) == 0) {
            Sound_call(0x185, 0, 0);
            Map_block_model_set(Map_cell_get(D_80133634), 0x10060200);
            Map_block_model_set(Map_cell_get(D_80133634 + 0x14), 0x10060300);
            door[9]++;
        }
        break;
    case 2:
        if ((Player_pos_z - 0x500 >= 0 ? Player_pos_z - 0x500 : 0x500 - Player_pos_z) > 0x200) {
            Map_block_model_set(Map_cell_get(D_80133634), 0x63200);
            Map_block_model_set(Map_cell_get(D_80133634 + 0x14), 0x63300);
            door[9]++;
        }
        break;
    case 3:
        if (*(s8 *)(door + 0xE) == 0) {
            Sound_call(0x106, 0, 0);
        }
        door[0xE]++;
        if (*(s8 *)(door + 0xE) == 0x20) {
            Sound_call(0x186, 0, 0);
            door[9] = 0;
        }
        break;
    }
    if (*(s8 *)(door + 0xE) == 0) {
        door[0] &= 0xFD;
    } else {
        door[0] |= 2;
    }
    {
        s32 *flags = &Game_stage_vars;

        *flags &= ~8;
    }
}

extern u16 D_800C1C8C;
/* Door opened from elsewhere: bit 0x10 of the stage's variables shows message 0x13 (it says that the door is locked)
   with the pad off. A 1 at D_800C1C8C, written by the event work of the area's console, opens the door: 32 frames,
   then the two map blocks swap and it goes to mode 2 (remove). */
void Small_obj36_door_remote_v4(u8 *door) {
    switch (door[9]) {
    case 0: {
        u16 *request = &D_800C1C8C;

        if (*request == 1) {
            *request = 0;
            door[9] = 3;
        } else if (Game_stage_vars & 0x10) {
            door[9] = 1;
        }
        break;
    }
    case 1:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            MojiTaskExec2(0, 0x13);
            {
                s32 *flags = &Game_stage_vars;
                *flags &= ~0x10;
            }
            {
                u8 *status = &Player_status_flag;
                *status |= 0x40;
            }
            door[9]++;
        }
        break;
    case 2:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            u8 *status = &Player_status_flag;

            *status &= 0xBF;
            door[9] = 0;
        }
        break;
    case 3:
        if (*(s8 *)(door + 0xE) == 0x20) {
            Sound_call(0x105, 0, 0);
        }
        door[0xE]--;
        if (*(s8 *)(door + 0xE) == 0) {
            Sound_call(0x185, 0, 0);
            Map_block_model_set(Map_cell_get(D_8013363C), 0x10060100);
            Map_block_model_set(Map_cell_get(D_8013363C + 0x14), 0x10060102);
            door[8] = 2;
        }
        break;
    }
}

/* Second half of a door: copies the mode, width and colour of the first half (pointer at 0x44) and hides when
   the width is 0. */
void Small_obj36_door_half_follow(u8 *door) {
    u8 *first;

    first = *(u8 **)(door + 0x44);
    door[8] = first[8];
    door[0xE] = first[0xE];
    *(s32 *)(door + 0x40) = *(s32 *)(first + 0x40);
    if (*(s8 *)(door + 0xE) == 0) {
        door[0] &= 0xFD;
    } else {
        door[0] |= 2;
    }
}

/* Door half opened by a scene: when the cue reaches part 0x21 (on its first frame) the width at 0xE counts
   down to 0, one a frame. */
void Small_obj36_door_cue_open(u8 *door) {
    switch (door[9]) {
    case 0:
        if (Scene_part[0] == 0x21 && Scene_cue_time == 0) {
            door[9]++;
        }
        break;
    case 1:
        door[0xE]--;
        if (*(s8 *)(door + 0xE) == 0) {
            door[9]++;
        }
        break;
    case 2:
        break;
    }
}

M2C_UNK Small_obj_free();

/* Mode 9: gives the small object slot back. */
void Small_obj36_free(void) {
    Small_obj_free();
}

/* Builds the matrix at 0x18: width scaled by the byte at 0xE (0x20 is full), turned half round when byte 0xD
   is set. */
M2C_UNK Small_obj36_matrix_set(void *arg0) {
    u8 *actor = arg0;
    s32 scale[4];
    s32 *mtx;

    mtx = (s32 *)(actor + 0x18);
    mtx[0] = 0x1000;
    mtx[1] = 0;
    mtx[2] = 0x1000;
    mtx[3] = 0;
    mtx[4] = 0x1000;
    mtx[5] = 0;
    mtx[6] = 0;
    mtx[7] = 0;
    scale[0] = *(s8 *)(actor + 0xE) << 7;
    scale[1] = 0x1000;
    scale[2] = 0x1000;
    scale[3] = 0;
    ScaleMatrix(mtx, scale);
    RotMatrixY((*(s8 *)(actor + 0xD) != 0) << 11, mtx);
}

/* Sets a door half up: shows it in plain colour, full width (0x20 at 0xE), mode 1, action and step 0. */
M2C_UNK Small_obj36_door_setup(void *arg0) {
    u8 *actor = arg0;

    actor[0] |= 6;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x40) = 0x808080;
    actor[0xE] = 0x20;
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
}

/* Makes the second half of the door (variant 5) 0x300 further along x (0x200 for variant 4) and points each
   half at the other through 0x44. */
void Small_obj36_door_half_spawn(void *arg0) {
    u8 *door = arg0;
    u8 *half = Small_obj_alloc();

    if (half != 0) {
        half[0] = 1;
        half[2] = 0x36;
        half[3] = 5;
        if (door[3] != 4) {
            *(u16 *)(half + 0x38) = *(u16 *)(door + 0x38) + 0x300;
        } else {
            *(u16 *)(half + 0x38) = *(u16 *)(door + 0x38) + 0x200;
        }
        *(u16 *)(half + 0x3A) = *(u16 *)(door + 0x3A);
        *(u16 *)(half + 0x3C) = *(u16 *)(door + 0x3C);
        *(u8 **)(half + 0x44) = door;
        *(u8 **)(door + 0x44) = half;
    }
}

typedef struct { s16 x, y, z, pad; } SVec_8012751C;
typedef struct { s32 x, y, z, pad; } Vec_8012751C;
typedef struct { s32 rotation[5]; s32 position[3]; } Matrix_8012751C;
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
    SVec_8012751C pos;
    s32 color;
    s32 slot;
} Door_8012751C;

/* Draws the door dim and see-through while the player is behind it as the camera sees it, between the door and
   a point beside it (0x300 along, 0x200 for variant 4); otherwise in plain colour. */
void Small_obj36_behind_dim(void *arg) {
    M2C_UNK RotMatrixY();
    void ApplyMatrix();
    Door_8012751C *actor = arg;
    SVec_8012751C playerScreen;
    SVec_8012751C besideScreen;
    SVec_8012751C doorScreen;
    SVec_8012751C beside;
    Vec_8012751C offset;
    Vec_8012751C playerView;
    Vec_8012751C besideView;
    Vec_8012751C doorView;
    Matrix_8012751C turn;

    beside.x = actor->side != 4 ? 0x300 : 0x200;
    beside.y = 0;
    beside.z = 0;
    turn.rotation[0] = 0x1000;
    turn.rotation[1] = 0;
    turn.rotation[2] = 0x1000;
    turn.rotation[3] = 0;
    turn.rotation[4] = 0x1000;
    ((void (*)(s32, void *))RotMatrixY)((actor->step != 0) << 11, &turn);
    ((void (*)(void *, void *, void *))ApplyMatrix)(&turn, &beside, &offset);
    beside.x = offset.x += actor->pos.x;
    beside.y = offset.y += actor->pos.y;
    beside.z = offset.z += actor->pos.z;
    gte_SetRotMatrix((Matrix_8012751C *)0x1F800008);
    gte_SetTransMatrix((Matrix_8012751C *)0x1F800008);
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
    gte_ldv0(&actor->pos);
    gte_rt();
    gte_stlvnl(&doorView);
    gte_rtps();
    gte_stsxy(&doorScreen);
    if (doorView.x != besideView.x &&
        (doorView.z - besideView.z) * (playerView.x - besideView.x) /
                    (doorView.x - besideView.x) + besideView.z < playerView.z &&
        ((playerScreen.x < besideScreen.x && doorScreen.x < playerScreen.x) ||
         (besideScreen.x < playerScreen.x && playerScreen.x < doorScreen.x))) {
        actor->color = 0x2404040;
        return;
    }
    actor->color = 0x808080;
}

M2C_UNK Small_obj37_matrix_set(void *);
extern s32 (*Small_obj37_mode_tbl[])();

/* Runs the routine for byte 8, then a second routine of the same object. */
void Small_obj37_main(void *actor) {
    Small_obj37_mode_tbl[M2C_FIELD(actor, u8 *, 8)]();
    Small_obj37_matrix_set(actor);
}

/* Runs the routine for the variant byte. */
void Small_obj37_mode0(u8 *obj) {
    D_80133678[obj[0x3]](obj);
}

/* Set-up of the door the stage's event opens: shut, with its second half. */
void Small_obj37_door_init(u8 *door) {
    *(s32 *)(door + 0x44) = 0;
    Small_obj37_door_setup(door);
    door[0xC] = 0;
    door[0xD] = 0;
    Small_obj37_door_half_spawn(door);
}

M2C_UNK Small_obj37_door_setup();

/* Set-up of that door's second half: turned half round. */
void Small_obj37_door_half_init(void *door) {
    Small_obj37_door_setup();
    M2C_FIELD(door, s8 *, 0xC) = 1;
    M2C_FIELD(door, s8 *, 0xD) = 1;
}

/* Set-up of variant 2: goes to mode 2 (remove) if story flag 0x57, 0x58 or 0x6C is set. Else shows the model of
   kind 0x16 see-through, makes its second piece (variant 3) and twelve of effect 0x18, variant 1. */
void Small_obj37_spin_init(void *arg0) {
    u8 *obj = arg0;
    u8 *effect;
    s8 i;

    if (Sce_flag_test(0x57) || Sce_flag_test(0x58) || Sce_flag_test(0x6C)) {
        obj[8] = 2;
        return;
    }
    *(s32 *)(obj + 0x44) = 0;
    obj[2] = 0x16;
    obj[3] = 0;
    obj[0] |= 6;
    Obj_model_set((s32)obj, (s32)(obj + 3));
    obj[2] = 0x37;
    obj[3] = 2;
    *(s32 *)(obj + 0x40) = 0x2808080;
    Small_obj37_spin_second_spawn(obj);
    for (i = 0; i < 12; i++) {
        effect = Effect_alloc();
        if (effect != 0) {
            effect[0] = 1;
            effect[2] = 0x18;
            effect[3] = 1;
            effect[0xC] = obj[1];
        }
    }
    *(s32 *)(obj + 0x48) = 0;
    obj[8] = 1;
    obj[9] = 0;
    obj[0xA] = 0;
    obj[0xB] = 0;
}

/* Set-up of variant 3, the second piece of variant 2: model of kind 0x16 variant 1, see-through. */
void Small_obj37_spin_second_init(void *obj) {
    M2C_FIELD(obj, s8 *, 2) = 0x16;
    M2C_FIELD(obj, s8 *, 3) = 1;
    M2C_FIELD(obj, u8 *, 0) = (u8) (M2C_FIELD(obj, u8 *, 0) | 6);
    Obj_model_set((s32) obj, (s32) (obj + 3));
    M2C_FIELD(obj, s8 *, 2) = 0x37;
    M2C_FIELD(obj, s8 *, 3) = 3;
    M2C_FIELD(obj, s32 *, 0x40) = 0x2C808080;
    M2C_FIELD(obj, s32 *, 0x48) = 0;
    M2C_FIELD(obj, s8 *, 8) = 1;
    M2C_FIELD(obj, s8 *, 9) = 0;
    M2C_FIELD(obj, s8 *, 0xA) = 0;
    M2C_FIELD(obj, s8 *, 0xB) = 0;
}

M2C_UNK Small_obj37_door_setup();

/* Set-up of a door half that nothing moves: variant 4 faces one way, any other is turned half round. */
void Small_obj37_door_still_init(void *door) {
    Small_obj37_door_setup();
    M2C_FIELD(door, s8 *, 0xC) = 2;
    M2C_FIELD(door, s8 *, 0xD) = (s8) (M2C_FIELD(door, u8 *, 3) != 4);
}

/* Runs the routine for the variant byte. */
void Small_obj37_mode1(u8 *obj) {
    D_80133690[obj[0x3]](obj);
}

RODATA_FILE(10);
typedef struct {
    s32 bits;
} Flags_80127AE4;

typedef struct {
    s16 buttons;
} Turn_80127AE4;

typedef struct {
    s16 x, y, z, pad;
} Vec_80127AE4;

typedef struct {
    s32 x, y, z, pad;
} Move_80127AE4;

typedef struct {
    u8 pad0[8];
    u8 action, step;
    u8 padA[0x14 - 0xA];
    Vec_80127AE4 pos;
    Move_80127AE4 move;
    u8 pad2C[0x56 - 0x2C];
    s16 angle;
    u8 pad58[0xBD - 0x58];
    u8 flags;
    u8 padBE[0x124 - 0xBE];
    u16 stickDown;
    u8 pad126[2];
    u16 stickRight;
    u16 stickLeft;
    u8 pad12C[0x428 - 0x12C];
    Move_80127AE4 savedMove;
    Vec_80127AE4 savedPos;
    s16 savedTilt, savedAngle, savedRoll;
} Player_80127AE4;

typedef struct {
    u8 pad0[9];
    u8 step;
    u8 padA[4];
    s8 timer;
    s8 count;
} Task_80127AE4;

/* One short event: after story flag 0x57 is ruled out, waits for bit 0x20 of the stage's variables, takes the
   player over, opens this door, turns the player to angle 0x800 and walks them to past z 0x300, then shuts the
   door at once, waits for the sound fade and sets flag 0x57. */
void Small_obj37_door_event(Task_80127AE4 *task) {
    extern u8 Sound_fade_bits;
    extern s16 Pad_script_held;
    extern u16 D_801336A8[];
    Player_80127AE4 *player = (Player_80127AE4 *)&Player_work;

    switch (task->step) {
    case 0:
        if (Sce_flag_test(0x57) == 0) {
            task->step++;
        } else {
            task->step = 0xFF;
        }
        break;
    case 1:
        if (((Flags_80127AE4 *)&Game_stage_vars)->bits & 0x20) {
            ((Flags_80127AE4 *)&Game_stage_vars)->bits &= ~0x20;
            task->step++;
        }
        break;
    case 2:
        if (Pl_control_take_try((struct PL_WORK2 *)player) != 0) {
            player->action = 3;
            player->step = 0;
            task->step++;
        }
        break;
    case 3:
        player->step++;
        task->step++;
        break;
    case 4:
        player->flags |= 0x20;
        ((Turn_80127AE4 *)&Pad_script_held)->buttons = 0;
        task->step++;
        break;
    case 5:
        if (task->timer == 0x20) {
            Sound_call(0x105, 0, 0);
        }
        task->timer--;
        if (task->timer == 0) {
            Sound_call(0x185, 0, 0);
            Map_block_model_set(Map_cell_get(D_801336A8), 0x10060400);
            Map_block_model_set(Map_cell_get(D_801336A8 + 4), 0x10060500);
            task->count = 0;
            if (player->angle < 0x800) {
                task->step = 6;
            } else if (player->angle > 0x800) {
                task->step = 7;
            } else {
                task->step = 8;
            }
        }
        break;
    case 6:
        if ((player->angle & 0xFFF) > 0x800) {
            player->flags |= 0x10;
            ((Turn_80127AE4 *)&Pad_script_held)->buttons = 0;
            player->savedPos = player->pos;
            player->savedMove = player->move;
            player->savedAngle = 0x800;
            player->savedTilt = 0;
            player->savedRoll = 0;
            task->step = 8;
        } else {
            ((Turn_80127AE4 *)&Pad_script_held)->buttons = player->stickLeft;
        }
        break;
    case 7:
        if ((player->angle & 0xFFF) < 0x800) {
            player->flags |= 0x10;
            ((Turn_80127AE4 *)&Pad_script_held)->buttons = 0;
            player->savedPos = player->pos;
            player->savedMove = player->move;
            player->savedAngle = 0x800;
            player->savedTilt = 0;
            player->savedRoll = 0;
            task->step = 8;
        } else {
            ((Turn_80127AE4 *)&Pad_script_held)->buttons = player->stickRight;
        }
        break;
    case 8:
        Sound_fade_request(0x10);
        task->step++;
    case 9:
        ((Turn_80127AE4 *)&Pad_script_held)->buttons = player->stickDown;
        if (player->pos.z > 0x300) {
            ((Turn_80127AE4 *)&Pad_script_held)->buttons = 0;
            task->step++;
        }
        break;
    case 10:
        ((Turn_80127AE4 *)&Pad_script_held)->buttons = 0;
        task->count++;
        if (task->count == 0xF) {
            task->timer = 0x20;
            Map_block_model_set(Map_cell_get(D_801336A8), 0x60400);
            Map_block_model_set(Map_cell_get(D_801336A8 + 4), 0x60500);
            task->step++;
        }
        break;
    case 11:
        if (Sound_fade_bits == 0) {
            Sce_flag_on(0x57);
            task->step = 0xFF;
        }
        break;
    }
}

/* Second half of a door: copies the mode and width of the first half (pointer at 0x44) and hides when the
   width is 0. */
void Small_obj37_door_half_follow(void *door) {
    u8 width;
    u8 flags;

    M2C_FIELD(door, u8 *, 8) = (u8) M2C_FIELD(M2C_FIELD(door, void **, 0x44), u8 *, 8);
    width = M2C_FIELD(M2C_FIELD(door, void **, 0x44), u8 *, 0xE);
    M2C_FIELD(door, u8 *, 0xE) = width;
    if (width == 0) {
        flags = M2C_FIELD(door, u8 *, 0) & 0xFD;
    } else {
        flags = M2C_FIELD(door, u8 *, 0) | 2;
    }
    M2C_FIELD(door, u8 *, 0) = flags;
}

/* Turns the angle at 0x48 on by 8 a frame. */
void Small_obj37_spin(void *obj) {
    M2C_FIELD(obj, s32 *, 0x48) = (s32) ((M2C_FIELD(obj, s32 *, 0x48) + 8) & 0xFFF);
}

/* Takes the angle at 0x48 from the first piece (pointer at 0x44). */
void Small_obj37_spin_second_follow(void *obj) {
    M2C_FIELD(obj, s32 *, 0x48) = (s32) M2C_FIELD(M2C_FIELD(obj, void **, 0x44), s32 *, 0x48);
}

/* Does nothing. */
void func_80127F14(void) {
}

M2C_UNK Small_obj_free();

/* Mode 9: gives the small object slot back. */
void Small_obj37_free(void) {
    Small_obj_free();
}

/* Builds the matrix at 0x18: variants 2 and 3 at 0x600 scale turned about Y by the angle at 0x48; the others
   as door halves, width from 0xE and turned half round when 0xD is set. */
M2C_UNK Small_obj37_matrix_set(void *arg0) {
    s32 scale[4];
    ((s32 *)((u8 *)arg0 + 0x18))[0] = 0x1000;
    ((s32 *)((u8 *)arg0 + 0x18))[1] = 0;
    ((s32 *)((u8 *)arg0 + 0x18))[2] = 0x1000;
    ((s32 *)((u8 *)arg0 + 0x18))[3] = 0;
    ((s32 *)((u8 *)arg0 + 0x18))[4] = 0x1000;
    ((s32 *)((u8 *)arg0 + 0x18))[5] = 0;
    ((s32 *)((u8 *)arg0 + 0x18))[6] = 0;
    ((s32 *)((u8 *)arg0 + 0x18))[7] = 0;
    if ((u8)(*((u8 *)arg0 + 3) - 2) < 2) {
        s32 *mtx = (s32 *)((u8 *)arg0 + 0x18);

        scale[0] = scale[1] = scale[2] = 0x600;
        scale[3] = 0;
        ScaleMatrix(mtx, scale);
        RotMatrixY(*(s32 *)((u8 *)arg0 + 0x48), mtx);
    } else {
        s32 *mtx = (s32 *)((u8 *)arg0 + 0x18);

        scale[0] = *(s8 *)((u8 *)arg0 + 0xE) << 7;
        scale[1] = 0x1000;
        scale[2] = 0x1000;
        scale[3] = 0;
        ScaleMatrix(mtx, scale);
        RotMatrixY((*(s8 *)((u8 *)arg0 + 0xD) != 0) << 11, mtx);
    }
}

/* Sets a door half up: shows it in plain colour, full width (0x20 at 0xE), mode 1, action and step 0. */
M2C_UNK Small_obj37_door_setup(void *arg0) {
    u8 *actor = arg0;

    actor[0] |= 6;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x40) = 0x808080;
    actor[0xE] = 0x20;
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
}

/* Makes the second half of the door (variant 1) 0x400 further along x and points each half at the other
   through 0x44. */
void Small_obj37_door_half_spawn(void *arg0) {
    u8 *door = arg0;
    u8 *half = Small_obj_alloc();

    if (half != 0) {
        half[0] = 1;
        half[2] = 0x37;
        half[3] = 1;
        *(u16 *)(half + 0x38) = *(u16 *)(door + 0x38) + 0x400;
        *(u16 *)(half + 0x3A) = *(u16 *)(door + 0x3A);
        *(u16 *)(half + 0x3C) = *(u16 *)(door + 0x3C);
        *(u8 **)(half + 0x44) = door;
        *(u8 **)(door + 0x44) = half;
    }
}

/* Makes the second piece (variant 3) at the same place and points each piece at the other through 0x44. */
void Small_obj37_spin_second_spawn(void *arg0) {
    u8 *obj = arg0;
    u8 *piece = Small_obj_alloc();

    if (piece != 0) {
        piece[0] = 1;
        piece[2] = 0x37;
        piece[3] = 3;
        *(u16 *)(piece + 0x38) = *(u16 *)(obj + 0x38);
        *(u16 *)(piece + 0x3A) = *(u16 *)(obj + 0x3A);
        *(u16 *)(piece + 0x3C) = *(u16 *)(obj + 0x3C);
        *(u8 **)(piece + 0x44) = obj;
        *(u8 **)(obj + 0x44) = piece;
    }
}

/* Entry: shows the model in plain colour, then each frame builds an unturned, full-size matrix at 0x18. */
void Small_obj3A_main(u8 *obj) {
    s16 rot[4];
    s32 scale[4];

    switch (obj[8]) {
    case 0:
        obj[0] |= 6;
        Obj_model_set((s32)obj, (s32)(obj + 3));
        *(s32 *)(obj + 0x40) = 0x808080;
        obj[8]++;
    case 1:
        rot[0] = 0;
        rot[1] = 0;
        rot[2] = 0;
        RotMatrixYXZ(rot, obj + 0x18);
        scale[0] = 0x1000;
        scale[1] = 0x1000;
        scale[2] = 0x1000;
        ScaleMatrix(obj + 0x18, scale);
        break;
    }
}

#include "stage_part_scale.h"

extern PartScale D_8010069C;
extern void (*Small_obj3B_mode_tbl[])(void *);

/* Small object 0x3B: runs the mode; while byte 0xC is -1, adds it to the vertical speed
   (byte 0xD) every fourth frame. Then moves the height by that speed and rebuilds the
   matrix at twice the size, turned half way round. */
void Small_obj3B_main(u8 *actor) {
    PartScale scale = D_8010069C;
    s32 *mtx;

    Small_obj3B_mode_tbl[actor[8]](actor);
    if (*(s8 *)(actor + 0xC) == -1) {
        if ((actor[0xE] & 3) == 0) {
            actor[0xD] += *(s8 *)(actor + 0xC);
        }
        actor[0xE]++;
    }
    mtx = (s32 *)(actor + 0x18);
    *(s32 *)(actor + 0x18) = 0x1000;
    *(s32 *)(actor + 0x1C) = 0;
    *(s32 *)(actor + 0x20) = 0x1000;
    *(s32 *)(actor + 0x24) = 0;
    *(s32 *)(actor + 0x28) = 0x1000;
    *(s32 *)(actor + 0x2C) = 0;
    *(s32 *)(actor + 0x30) = 0;
    *(s32 *)(actor + 0x34) = 0;
    *(u16 *)(actor + 0x3A) += *(s8 *)(actor + 0xD);
    ScaleMatrix(mtx, &scale);
    RotMatrixY(0x800, mtx);
}

/* Init: model (that of kind 0x29, by setting the kind for the call), plain grey colour,
   vertical speed 4 and action 0. */
void Small_obj3B_init(u8 *actor) {
    s32 value;

    actor[2] = 0x29;
    actor[0] |= 6;
    Obj_model_set((s32)actor, (s32)(actor + 3));
    value = 0x808080;
    *(s32 *)(actor + 0x40) = value;
    value = actor[8];
    actor[2] = 0x3B;
    actor[0xC] = 0;
    actor[0xD] = 4;
    actor[0xE] = 0;
    actor[0xF] = 0;
    actor[9] = 0;
    actor[0xA] = 0;
    value++;
    actor[8] = value;
}

extern void (*Small_obj3B_act_tbl[])(u8 *, u8 *);

/* Mode 1: runs the action, passing it the scene record. */
void Small_obj3B_play(u8 *actor) {
    Small_obj3B_act_tbl[actor[9]](actor, Scene_work);
}

/* Action 0: counts frames in byte 0xF. At 0x66 starts slowing the vertical speed, at 0x76
   stops and goes to action 1. */
void Small_obj3B_act_settle(void *actor) {
    s8 frames;

    frames = M2C_FIELD(actor, s8 *, 0xF);
    if (frames == 0x66) {
        M2C_FIELD(actor, s8 *, 0xE) = 0;
        M2C_FIELD(actor, s8 *, 0xC) = -1;
    } else if (frames == 0x76) {
        M2C_FIELD(actor, s8 *, 0xC) = 0;
        M2C_FIELD(actor, s8 *, 0xD) = 0;
        M2C_FIELD(actor, s8 *, 0xA) = 0;
        M2C_FIELD(actor, u8 *, 9) = (u8) (M2C_FIELD(actor, u8 *, 9) + 1);
    }
    M2C_FIELD(actor, s8 *, 0xF) = (s8) ((u8) M2C_FIELD(actor, s8 *, 0xF) + 1);
}

/* Action 1: when the scene reaches part 0xF at cue time 0x258, starts speeding up the
   other way (upward); at time 0x268 the speed stops changing. */
void Small_obj3B_act_lift(u8 *actor, u8 *scene) {
    switch (actor[0xA]) {
    case 0:
        if (scene[9] == 0xF && *(s32 *)(scene + 0x10) == 0x258) {
            actor[0xE] = 0;
            *(s8 *)(actor + 0xC) = -1;
            actor[0xD] = 0;
            actor[0xA]++;
        }
        break;
    case 1:
        if (*(s32 *)(scene + 0x10) == 0x268) {
            actor[0xC] = 0;
            actor[0xA]++;
        }
        break;
    case 2:
        break;
    }
}

/* Entry: runs the mode routine. */
void Effect0F_main(u8 *obj) {
    Effect0F_mode_tbl[obj[0x8]](obj);
}

RODATA_WORDS(D_8010069C, "0x00002000, 0x00002000, 0x00002000, 0x00000000");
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

/* Runs the routine for the variant byte. */
void Effect13_main(u8 *obj) {
    D_80138CF8[obj[0x3]](obj);
}

/* Entry: runs the mode routine. */
void func_801289B8(u8 *obj) {
    D_80138CFC[obj[0x8]](obj);
}

extern u8 Effect13_uv_tbl[];
extern u8 D_80138CDD[];

/* Variant 0, mode 0: one piece of a spray: a sprite with one of the first four pictures, a
 * life of 36 frames and a first hit sphere. */
void Effect13_spray_init(u8 *actor) {
    s32 grey;

    actor[8] = 1;
    actor[0x40] = 0x80;
    *(s16 *)(actor + 0x2E) = 0x24;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
    *(s16 *)(actor + 0x2C) = 0;
    actor[0] |= 2;
    *(s16 *)(actor + 0x42) = *(s8 *)(actor + 0xD);
    actor[0x41] = rand() & 3;
    *(u16 *)(actor + 0x38) = *(u16 *)(actor + 0x1C);
    *(u16 *)(actor + 0x3A) = *(u16 *)(actor + 0x1E);
    *(u16 *)(actor + 0x3C) = *(u16 *)(actor + 0x20);
    grey = actor[0x40];
    *(s32 *)(actor + 0x18) = 0x2E000000 | (grey << 16) | (grey << 8) | grey;
    *(s32 *)(actor + 0x30) = 0;
    *(s32 *)(actor + 0x34) = 0;
    *(s32 *)(actor + 0x14) = 0x3D08002E;
    actor[0x22] = Effect13_uv_tbl[actor[0x41] * 2];
    actor[0x23] = D_80138CDD[actor[0x41] * 2];
    *(s16 *)(actor + 0x24) = 0x20;
    Hit_sphere_add(actor + 0x1C, 0x20, 0, 0xA000, actor[1], (s32 *)(actor + 0x30), 0x68000010, 0, 0x80);
}

extern u8 Effect13_body_box[];
extern s32 Map_ground_height_box_get(void *, void *, s32, s32);
extern s32 Map_move_check(void *, void *, void *, s32);

/* Mode 1: flies out along its heading, weaving and bobbing, never below the floor, its hit sphere growing.
 * Darkens over its last 5 frames; ends on time, on the map or on hit bit 0x2000000. */
void Effect13_spray_play(u8 *actor) {
    u8 *state = actor + 0x28;
    s16 pos[4];
    s32 angle;
    s32 color;
    s32 life;
    u8 c0;
    u8 c1;
    u8 c2;
    s16 low;
    s32 weave;

    if (Map_move_check(actor + 0x1C, actor + 0x1C, Effect13_body_box, actor[1]) == 0 && !(*(u32 *) (actor + 0x30) & 0x2000000)) {
        life = *(s16 *) (actor + 0x2E);
        if (life < 6) {
            actor[0x40] = life << 4;
        } else {
            actor[0x40] = 0x80;
        }
        c0 = c1 = c2 = state[0x18];
        *(s32 *) (actor + 0x18) = 0x2E000000 | (c2 << 16) | (c1 << 8) | c0;
        if (++state[0x19] >= 7) {
            state[0x19] = 0;
        }
        actor[0x22] = Effect13_uv_tbl[state[0x19] * 2];
        actor[0x23] = D_80138CDD[state[0x19] * 2];
        *(u16 *) (actor + 0x24) += 2;
        weave = (rsin((++*(u16 *) (state + 0x1A) & 0x3F) << 6) << 8) >> 12;
        angle = *(s32 *) state + weave;
        angle &= 0xFFF;
        *(u16 *) (actor + 0x1C) += (rsin(angle) * 40) >> 12;
        *(u16 *) (actor + 0x20) += (rcos(angle) * 40) >> 12;
        *(u16 *) (state + 4) = (*(u16 *) (state + 4) + 0x20) & 0xFFF;
        *(u16 *) (actor + 0x1E) = *(u16 *) (state + 0x12) + ((rsin(*(u16 *) (state + 4)) * 80) >> 12);
        pos[0] = *(u16 *) (actor + 0x1C);
        pos[1] = *(u16 *) (actor + 0x1E);
        pos[2] = *(u16 *) (actor + 0x20);
        pos[1] = Map_ground_height_box_get(pos, Effect13_body_box, 0, actor[1]);
        if (pos[1] < *(s16 *) (actor + 0x1E)) {
            *(u16 *) (actor + 0x1E) = pos[1];
        }
        Hit_sphere_add(actor + 0x1C, *(u16 *) (actor + 0x24), 0, 0xA000, actor[1], (s32 *) (state + 8), 0x68000010, 0, 0x80);
        *(s32 *) (state + 8) = 0;
        if (--*(s16 *) (state + 6) != 0) {
            return;
        }
    }
    actor[8]++;
}

void *Obj_work_get(s8);

/* Mode 2: takes one off the owner's count of live pieces and frees the effect. */
void Effect13_spray_free(void *effect) {
    void *owner;

    owner = Obj_work_get(M2C_FIELD(effect, s8 *, 0xC));
    M2C_FIELD(owner, u8 *, 0xC) = (u8) (M2C_FIELD(owner, u8 *, 0xC) - 1);
    Effect_free(effect);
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
extern void Effect18_line_queue(SparkPoint, SparkPoint, u8);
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

/* Runs the routine for the variant byte. */
void Effect1C_main(u8 *obj) {
    D_80138D74[obj[0x3]](obj);
}

/* Entry: runs the mode routine. */
void func_801293E0(u8 *obj) {
    D_80138D88[obj[0x8]](obj);
}

#include "stage_glint_table.h"

extern GlintOffset D_80138D24[];
extern GlintUv D_80138D5C[];

/* Effect 0x1C, variant 0, mode 0: puts a sprite beside its owner (record id in byte 0xC) at one of six
   offsets; byte 0xD less 3 picks it. What spawns this variant is not known. */
void Effect1C_once_init(u8 *actor) {
    u8 *owner;

    actor[0] |= 2;
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
    actor[0xD] -= 3;
    actor[0xE] = 0;
    actor[0xF] = 0;
    owner = Obj_work_get(*(s8 *)(actor + 0xC));
    *(u16 *)(actor + 0x1C) = *(u16 *)(owner + 0x38) + D_80138D24[*(s8 *)(actor + 0xD)].x;
    *(u16 *)(actor + 0x1E) = *(u16 *)(owner + 0x3A) + D_80138D24[*(s8 *)(actor + 0xD)].y;
    *(u16 *)(actor + 0x20) = *(u16 *)(owner + 0x3C) + D_80138D24[*(s8 *)(actor + 0xD)].z;
    actor[0x22] = D_80138D5C[*(s8 *)(actor + 0xF)].u;
    actor[0x23] = D_80138D5C[*(s8 *)(actor + 0xF)].v;
    *(s32 *)(actor + 0x18) = 0x2E808080;
    *(s32 *)(actor + 0x14) = 0x3D080029;
    *(u16 *)(actor + 0x24) = 0x10;
}

/* Variant 0, mode 1: shows the eight sprite frames once, then goes to mode 2. */
void Effect1C_once_play(u8 *actor) {
    actor[0x22] = D_80138D5C[*(s8 *)(actor + 0xF)].u;
    actor[0x23] = D_80138D5C[*(s8 *)(actor + 0xF)].v;
    actor[0xF]++;
    if (*(s8 *)(actor + 0xF) >= 8) {
        actor[8] = 2;
    }
}

/* Mode 1: frees the effect. */
void func_801295A0(void) {
    ((void (*)())Effect_free)();
}

/* Entry: runs the mode routine. */
void func_801295C0(u8 *obj) {
    D_80138D94[obj[0x8]](obj);
}

/* Effect 0x1C, variant 1, mode 0: sets up a band of nine sprites. It waits 15 frames plus 12 for each
   step of byte 0xD before it starts to move. */
void Effect1C_band_init(void *effect) {
    M2C_FIELD(effect, s8 *, 8) = 1;
    M2C_FIELD(effect, s16 *, 0x20) = 0x188;
    M2C_FIELD(effect, s8 *, 9) = 0;
    M2C_FIELD(effect, s8 *, 0xA) = 0;
    M2C_FIELD(effect, s8 *, 0xB) = 0;
    M2C_FIELD(effect, s8 *, 0xE) = 0;
    M2C_FIELD(effect, s8 *, 0xF) = 0;
    M2C_FIELD(effect, s16 *, 0x1C) = 0;
    M2C_FIELD(effect, s16 *, 0x1E) = -0xD4;
    M2C_FIELD(effect, s16 *, 0x28) = (s16) ((M2C_FIELD(effect, s8 *, 0xD) * 0xC) + 0xF);
}

/* Variant 1, mode 1: counts down the delay at 0x28, then goes to mode 2. */
void Effect1C_band_wait(void *effect) {
    u16 delay;

    delay = M2C_FIELD(effect, u16 *, 0x28) - 1;
    M2C_FIELD(effect, u16 *, 0x28) = delay;
    if ((delay << 0x10) == 0) {
        M2C_FIELD(effect, s8 *, 8) = 2;
    }
}

M2C_UNK Effect1C_band_draw(void *);
s32 rcos(s32);

/* Variant 1, mode 2: lowers the band from y = -400 to 0 along a half cosine over 129 frames and draws
   it, then goes to mode 3. */
void Effect1C_band_fall(void *effect) {
    s16 frame;

    M2C_FIELD(effect, s16 *, 0x1E) = (s16) (-0xC8 - ((s32) (rcos(M2C_FIELD(effect, s16 *, 0x28) * 0x10) * 0xC8) >> 0xC));
    Effect1C_band_draw(effect);
    frame = (u16) M2C_FIELD(effect, s16 *, 0x28) + 1;
    M2C_FIELD(effect, s16 *, 0x28) = frame;
    if (frame >= 0x81) {
        M2C_FIELD(effect, s8 *, 8) = 3;
    }
}

/* Mode 1: frees the effect. */
void func_801296F4(void) {
    ((void (*)())Effect_free)();
}

/* Queues nine sprites side by side, 50 apart from x = -200, at z = 0x200 and the effect's height. */
M2C_UNK Effect1C_band_draw(void *arg0) {
    u8 *effect = arg0;
    s32 pos[2];
    u8 *prim;
    u8 i;
    s32 xy0;
    s32 xy1;
    u8 v0 = 0;
    u8 u0 = 0x40;
    u8 u1 = 0x5F;
    u8 v1 = 0x1F;

    for (i = 0; i < 9;) {
        ((s16 *)pos)[0] = i * 50 - 200;
        ((s16 *)pos)[2] = 0x200;
        ((s16 *)pos)[1] = *(u16 *)(effect + 0x1E);
        i++;
        prim = Sprite_queue_alloc();
        *(s32 *)(prim + 4) = 0x2E202020;
        *(s32 *)(prim + 0xC) = (u0 | (0x3D48 << 16)) | (v0 << 8);
        *(s32 *)(prim + 0x14) = ((v0 << 8) | 0x2E0000) | u1;
        *(s32 *)(prim + 0x1C) = u0 | (v1 << 8);
        *(s32 *)(prim + 0x24) = u1 | (v1 << 8);
        xy0 = pos[0];
        xy1 = pos[1];
        *(s32 *)(prim + 0x18) = 0x40;
        *(s32 *)(prim + 0x20) = 0;
        *(s32 *)(prim + 8) = xy0;
        *(s32 *)(prim + 0x10) = xy1;
    }
}

/* Entry: runs the mode routine. */
void func_80129810(u8 *obj) {
    D_80138DA4[obj[0x8]](obj);
}

#include "stage_glint_kind.h"

extern GlintOffset D_80138D48[];
extern GlintKind D_80138D54[];

/* Effect 0x1C, variant 2, mode 0: puts a sprite beside its owner. Byte 0xD picks the offset, the size
   and the part of the scene during which it lasts. */
void Effect1C_loop_init(u8 *actor) {
    u8 *owner;

    actor[0] |= 2;
    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
    actor[0xE] = D_80138D54[*(s8 *)(actor + 0xD)].life;
    actor[0xF] = 0;
    owner = Obj_work_get(*(s8 *)(actor + 0xC));
    *(u16 *)(actor + 0x1C) = *(u16 *)(owner + 0x14) + D_80138D48[*(s8 *)(actor + 0xD)].x;
    *(u16 *)(actor + 0x1E) = *(u16 *)(owner + 0x16) + D_80138D48[*(s8 *)(actor + 0xD)].y;
    *(u16 *)(actor + 0x20) = *(u16 *)(owner + 0x18) + D_80138D48[*(s8 *)(actor + 0xD)].z;
    actor[0x22] = D_80138D5C[*(s8 *)(actor + 0xF)].u;
    actor[0x23] = D_80138D5C[*(s8 *)(actor + 0xF)].v;
    *(s32 *)(actor + 0x18) = 0x2E808080;
    *(s32 *)(actor + 0x14) = 0x3DC00029;
    *(u16 *)(actor + 0x24) = D_80138D54[*(s8 *)(actor + 0xD)].size;
}

/* Variant 2, mode 1: loops the eight sprite frames; goes to mode 2 when the scene's part is no longer
   the one kept in byte 0xE. */
void Effect1C_loop_play(u8 *actor) {
    actor[0x22] = D_80138D5C[*(s8 *)(actor + 0xF)].u;
    actor[0x23] = D_80138D5C[*(s8 *)(actor + 0xF)].v;
    actor[0xF]++;
    if (*(s8 *)(actor + 0xF) >= 8) {
        actor[0xF] = 0;
    }
    if (*(s8 *)(actor + 0xE) != Scene_part[0]) {
        actor[8] = 2;
    }
}

/* Mode 1: frees the effect. */
void func_80129A04(void) {
    ((void (*)())Effect_free)();
}

/* Entry: runs the mode routine. */
void func_80129A24(u8 *obj) {
    D_80138DB0[obj[0x8]](obj);
}

/* Effect 0x1C, variant 3, mode 0: starts on a random one of eight frames with brightness byte 0xB at
   0x10, and places the sprite above its owner. */
void Effect1C_above_init(void *effect) {
    Obj_work_get(M2C_FIELD(effect, s8 *, 0xC));
    M2C_FIELD(effect, s8 *, 8) = 1;
    M2C_FIELD(effect, s8 *, 9) = 0;
    M2C_FIELD(effect, s8 *, 0xA) = 0;
    M2C_FIELD(effect, s8 *, 0xB) = 0x10;
    M2C_FIELD(effect, s8 *, 0xE) = 0;
    M2C_FIELD(effect, u8 *, 0) = (u8) (M2C_FIELD(effect, u8 *, 0) | 2);
    M2C_FIELD(effect, s8 *, 0xF) = (s8) (rand() & 7);
    M2C_FIELD(effect, s32 *, 0x14) = 0x3DC00029;
    M2C_FIELD(effect, s16 *, 0x24) = 0x40;
    Effect1C_above_set(effect);
}

void *Obj_work_get(s8);
M2C_UNK Effect1C_above_set(void *);

/* Variant 3, mode 1: keeps the sprite above its owner and loops eight frames. Frees itself when the
   owner is no longer live, and goes to mode 2 (fade) when the owner's height (0x3A) is not 0. */
void Effect1C_above_play(void *effect) {
    u8 frame;
    void *owner;

    owner = Obj_work_get(M2C_FIELD(effect, s8 *, 0xC));
    Effect1C_above_set(effect);
    frame = M2C_FIELD(effect, u8 *, 0xF) + 1;
    M2C_FIELD(effect, u8 *, 0xF) = frame;
    if ((s8) frame >= 8) {
        M2C_FIELD(effect, u8 *, 0xF) = 0U;
    }
    if (!(M2C_FIELD(owner, u8 *, 0) & 1)) {
        Effect_free(effect);
    }
    if (M2C_FIELD(owner, s16 *, 0x3A) != 0) {
        M2C_FIELD(effect, s8 *, 8) = 2;
    }
}

/* Mode 2, the fade: keeps the sprite placed, takes 2 off brightness byte 0xB each frame and frees the
   effect when it reaches 0 (8 frames). */
void Effect1C_above_fade(u8 *effect) {
    Obj_work_get(*(s8 *) (effect + 0xC));
    Effect1C_above_set(effect);
    effect[0xB] -= 2;
    if (effect[0xB] == 0) {
        Effect_free(effect);
    }
}

extern s32 D_800A39F0;
extern s32 D_800A39F4;
extern s32 D_800A39F8;

/* Places the sprite 0xE6 above its owner's point at 0x38 and 60 toward the camera, and sets its frame
   and its brightness from byte 0xB. */
M2C_UNK Effect1C_above_set(void *arg0) {
    u8 *effect = arg0;
    u8 *owner;
    s16 eye[4];
    s32 angle;
    s32 shade;

    owner = Obj_work_get(*(s8 *)(effect + 0xC));
    *(u16 *)(effect + 0x1C) = *(u16 *)(owner + 0x38);
    *(u16 *)(effect + 0x1E) = *(u16 *)(owner + 0x3A);
    *(u16 *)(effect + 0x20) = *(u16 *)(owner + 0x3C);
    eye[0] = D_800A39F0;
    eye[1] = D_800A39F4;
    eye[2] = D_800A39F8;
    angle = ratan2(eye[0] - *(s16 *)(effect + 0x1C), eye[2] - *(s16 *)(effect + 0x20)) & 0xFFF;
    *(u16 *)(effect + 0x1C) += rsin(angle) * 60 >> 12;
    *(u16 *)(effect + 0x1E) -= 0xE6;
    *(u16 *)(effect + 0x20) += rcos(angle) * 60 >> 12;
    effect[0x22] = D_80138D5C[*(s8 *)(effect + 0xF)].u;
    effect[0x23] = D_80138D5C[*(s8 *)(effect + 0xF)].v;
    shade = effect[0xB] << 3;
    *(s32 *)(effect + 0x18) = ((shade << 16) | 0x2E000000 | (shade << 8)) | shade;
}

/* Entry: runs the mode routine. */
void func_80129D28(u8 *obj) {
    D_80138DBC[obj[0x8]](obj);
}

M2C_UNK Effect1C_toward_slot0_set(void *);

/* Effect 0x1C, variant 4, mode 0: starts on frame 0 or 1 with brightness byte 0xB at 0x10 and places
   the sprite. */
void Effect1C_toward_slot0_init(void *effect) {
    Obj_work_get(M2C_FIELD(effect, s8 *, 0xC));
    M2C_FIELD(effect, s8 *, 8) = 1;
    M2C_FIELD(effect, s8 *, 9) = 0;
    M2C_FIELD(effect, s8 *, 0xA) = 0;
    M2C_FIELD(effect, s8 *, 0xB) = 0x10;
    M2C_FIELD(effect, u8 *, 0) = (u8) (M2C_FIELD(effect, u8 *, 0) | 0x22);
    M2C_FIELD(effect, s8 *, 0xF) = (s8) (rand() & 1);
    Effect1C_toward_slot0_set(effect);
}

void *Obj_work_get(s8);
M2C_UNK Effect1C_toward_slot0_set(void *);

/* Variant 4, mode 1: keeps the sprite placed and loops three frames. Frees itself when the owner is no
   longer live, and goes to mode 2 (fade) when the owner's height (0x3A) is not 0. */
void Effect1C_toward_slot0_play(void *effect) {
    u8 frame;
    void *owner;

    owner = Obj_work_get(M2C_FIELD(effect, s8 *, 0xC));
    Effect1C_toward_slot0_set(effect);
    frame = M2C_FIELD(effect, u8 *, 0xF) + 1;
    M2C_FIELD(effect, u8 *, 0xF) = frame;
    if ((s8) frame >= 3) {
        M2C_FIELD(effect, u8 *, 0xF) = 0U;
    }
    if (!(M2C_FIELD(owner, u8 *, 0) & 1)) {
        Effect_free(effect);
    }
    if (M2C_FIELD(owner, s16 *, 0x3A) != 0) {
        M2C_FIELD(effect, s8 *, 8) = 2;
    }
}

/* Mode 2, the fade: keeps the sprite placed, takes 2 off brightness byte 0xB each frame and frees the
   effect when it reaches 0 (8 frames). */
void Effect1C_toward_slot0_fade(u8 *actor) {
    Obj_work_get(*(s8 *) (actor + 0xC));
    Effect1C_toward_slot0_set(actor);
    actor[0xB] -= 2;
    if (actor[0xB] == 0) {
        Effect_free(actor);
    }
}

#include "stage_glint_orbit.h"

#include "stage_glint_actor.h"

extern u16 Scene_shot;
extern struct { GlintCamera *view; } Scene_actors;
extern GlintUv D_80138D6C[];
extern s32 D_80138DC8[];
extern s32 D_80138DD8[];
extern GlintOrbit D_80138DE8[];

/* Places the sprite beside its owner's point at 0x38, on the side toward the actor in scene slot 0 (not
   the camera, whatever the local type is called). Byte 0xE picks the distance, the drop and the size.
   Byte 0xD picks the value at 0x26 (probably a draw order offset), from a second table while the
   scene's cue is shot 0 part 27 or 28. */
M2C_UNK Effect1C_toward_slot0_set(void *effect) {
    u8 *owner;
    s32 angle;
    u8 level;
    s32 shade;
    GlintCamera *camera;

    owner = Obj_work_get(*(s8 *)((u8 *)effect + 0xC));
    camera = Scene_actors.view;
    ((GlintActor *)effect)->x = *(u16 *)(owner + 0x38);
    ((GlintActor *)effect)->y = *(u16 *)(owner + 0x3A);
    ((GlintActor *)effect)->z = *(u16 *)(owner + 0x3C);
    angle = ratan2(camera->x - (s16)((GlintActor *)effect)->x, camera->z - (s16)((GlintActor *)effect)->z) & 0xFFF;
    ((GlintActor *)effect)->x += rsin(angle) * D_80138DE8[*(s8 *)((u8 *)effect + 0xE)].radius >> 12;
    ((GlintActor *)effect)->y -= D_80138DE8[*(s8 *)((u8 *)effect + 0xE)].drop;
    ((GlintActor *)effect)->z += rcos(angle) * D_80138DE8[*(s8 *)((u8 *)effect + 0xE)].radius >> 12;
    ((GlintActor *)effect)->u = D_80138D6C[*(s8 *)((u8 *)effect + 0xF)].u;
    ((GlintActor *)effect)->v = D_80138D6C[*(s8 *)((u8 *)effect + 0xF)].v;
    ((GlintActor *)effect)->size = D_80138DE8[*(s8 *)((u8 *)effect + 0xE)].size;
    *(u16 *)((u8 *)effect + 0x26) = D_80138DC8[*(s8 *)((u8 *)effect + 0xD)];
    level = ((u8 *)effect)[0xB];
    shade = level * 6;
    *(s32 *)((u8 *)effect + 0x18) = ((shade << 16) | 0x2E000000 | (shade << 8)) | shade;
    *(s32 *)((u8 *)effect + 0x14) = 0x3DC0002E;
    if (Scene_shot == 0x1B00) {
        *(u16 *)((u8 *)effect + 0x26) = D_80138DD8[*(s8 *)((u8 *)effect + 0xD)];
    }
    if (Scene_shot == 0x1C00) {
        *(u16 *)((u8 *)effect + 0x26) = D_80138DD8[*(s8 *)((u8 *)effect + 0xD)];
    }
}

/* Entry: runs the mode routine. */
void Effect1D_main(u8 *obj) {
    Effect1D_mode_tbl[obj[0x8]](obj);
}

#include "stage_glint_size.h"

extern GlintSize Effect1D_grow_tbl[][4];

/* Sets up an attacking burst (variant in byte 3, table row in byte 0xD): growth speed and its
 * change from the table, a unit matrix and a model. Variants 4 to 6 use that model number; other
 * variants use 4 near the floor and 5 higher up (bit 0x80 forces 4). Byte 0xE = 0 adds 2 to it.
 * Byte 0xC non-zero plays sound 0xA1. */
void Effect1D_init(u8 *actor) {
    u32 model;

    actor[0] |= 2;
    model = actor[3] & 0xF;
    *(u16 *)(actor + 0x44) = Effect1D_grow_tbl[model][*(s8 *)(actor + 0xD)].width;
    *(u16 *)(actor + 0x46) = Effect1D_grow_tbl[model][*(s8 *)(actor + 0xD)].height;
    *(s32 *)(actor + 0x40) = 0x2808080;
    actor[0xA] = 0;
    *(u16 *)(actor + 0x3E) = 0;
    *(s32 *)(actor + 0x18) = 0x1000;
    *(s32 *)(actor + 0x1C) = 0;
    *(s32 *)(actor + 0x20) = 0x1000;
    *(s32 *)(actor + 0x24) = 0;
    *(s32 *)(actor + 0x28) = 0x1000;
    *(s32 *)(actor + 0x2C) = 0;
    *(s32 *)(actor + 0x30) = 0;
    *(s32 *)(actor + 0x34) = 0;
    *(s16 *)(actor + 0x18) = *(s16 *)(actor + 0x20) = *(s16 *)(actor + 0x28) = 0;
    if (actor[3] & 0x80) {
        model = 4;
    } else {
        model = actor[3] & 0xF;
        if (model < 7) {
            if (model >= 4) {
                goto chosen;
            }
        }
        {
            if (~*(s16 *)(actor + 0x3A) < 0x1E) {
                model = 4;
            } else {
                model = 5;
            }
        }
    }
chosen:
    if (*(s8 *)(actor + 0xE) == 0) {
        model += 2;
    }
    Obj_model_set((s32)actor, (s32)&model);
    actor[8]++;
    actor[0xB] = 0;
    if (*(s8 *)(actor + 0xC) != 0) {
        Sound_call2(0xA1, actor + 0x38);
    }
}

extern u8 Effect1D_attack_tbl[][4];
extern void (*Effect1D_act_tbl[])(void *);
extern s32 Effect1D_hit;

/* Runs the burst's action and adds a hit sphere of half its size. The attack comes from a table
 * by bytes 0xE and 0xD, and is 0x20 higher when the difficulty is below 2. */
void Effect1D_play(u8 *actor) {
    s32 attack;

    Effect1D_act_tbl[actor[9]](actor);
    if (D_800C1B6B >= 2) {
        attack = Effect1D_attack_tbl[*(s8 *)(actor + 0xE)][*(s8 *)(actor + 0xD)];
    } else {
        attack = Effect1D_attack_tbl[*(s8 *)(actor + 0xE)][*(s8 *)(actor + 0xD)] + 0x20;
    }
    Hit_sphere_add(actor + 0x38, *(s16 *)(actor + 0x3E) / 2, 0, 0xA000, actor[1], &Effect1D_hit, attack | 0x10000000, 0, 0x80);
}

typedef struct {
    s16 limit, speed, far, pad;
} Bounce_8012A374;

typedef struct {
    s16 limit;
    u8 rate;
    u8 pad3[5];
} Fade_8012A374;

typedef struct {
    u8 pad00[3];
    u8 kind;        /* 0x03 */
    u8 pad04[4];
    u8 routine;     /* 0x08 */
    u8 pad09;
    u8 faded;       /* 0x0A */
    u8 angle;       /* 0x0B */
    u8 pad0C;
    s8 slot;        /* 0x0D, row of the tables, or the brightness for kind 3 */
    u8 pad0E;
    u8 life;        /* 0x0F */
    u8 pad10[8];
    union {
        s32 word[8];
        s16 half[16];
    } matrix;       /* 0x18 */
    u8 pad38[2];
    s16 y;          /* 0x3A */
    u8 pad3C[2];
    s16 size;       /* 0x3E */
    u32 color;      /* 0x40 */
    s16 speed;      /* 0x44 */
    s16 accel;      /* 0x46 */
} Ring_8012A374;

#define SET_GREY_8012A374() \
    ring->color = (light << 8) | 0x2000000; \
    ring->color = light | ring->color; \
    ring->color |= light << 16

/* Sizes, colours and spins the burst, by variant (byte 3, low four bits): 0 grows, then shrinks
 * and fades; 1 grows and shrinks, fading while it shrinks; 2 fades once past a size; 3 takes its
 * size from byte 0xF and brightness from byte 0xD. Bit 0x20 makes it rise. When done it goes to
 * the next mode. */
void Effect1D_act_burst(void *arg) {
    extern Bounce_8012A374 Effect1D_bounce_tbl[], Effect1D_shrink_tbl[];
    extern Fade_8012A374 Effect1D_fade_tbl[];
    Ring_8012A374 *ring = arg;
    s32 light;
    s32 limit;

    switch (ring->kind & 0xF) {
    case 0:
    default:
        ring->speed += ring->accel;
        ring->size += ring->speed;
        if (ring->speed <= 0) {
            if (ring->size < (limit = Effect1D_bounce_tbl[ring->slot].limit)) {
                ring->size = 0;
                ring->routine++;
                return;
            }
            ring->accel = 0;
            ring->speed = Effect1D_bounce_tbl[ring->slot].speed;
            if (ring->size <= Effect1D_bounce_tbl[ring->slot].far) {
                light = ((ring->size - limit) << 7) / ring->size;
            } else {
                light = 0x80;
            }
        } else {
            light = 0x80;
        }
        if (light < 0) {
            light = 0;
        }
        SET_GREY_8012A374();
        break;
    case 1:
        ring->speed += ring->accel;
        ring->size += ring->speed;
        if (ring->size <= 0) {
            ring->size = 0;
            ring->routine++;
            return;
        }
        limit = Effect1D_shrink_tbl[ring->slot].limit;
        if (ring->speed <= 0 && ring->size <= limit) {
            light = 0x60 - ((limit - ring->size) << 7) / limit;
        } else {
            light = 0x80;
        }
        if (light > 0xFF) {
            light = 0xFF;
        }
        if (light < 0) {
            light = 0;
        }
        SET_GREY_8012A374();
        break;
    case 2:
        ring->speed += ring->accel;
        ring->size += ring->speed;
        if (ring->speed <= 0) {
            ring->size = 0;
            ring->routine++;
            return;
        }
        if (ring->size > Effect1D_fade_tbl[ring->slot].limit) {
            ring->faded += Effect1D_fade_tbl[ring->slot].rate;
            if (ring->faded <= 0x80) {
                light = 0x80 - ring->faded;
            } else {
                light = 0;
            }
        } else {
            light = 0x80;
        }
        SET_GREY_8012A374();
        break;
    case 3:
        ring->size = ring->life * 2;
        if ((s8)ring->life == 0) {
            ring->size = 0;
            ring->routine++;
            return;
        }
        light = (u8)ring->slot;
        SET_GREY_8012A374();
        break;
    }
    if (ring->kind & 0x20) {
        ring->y -= 0x28;
    }
    ring->matrix.word[0] = 0x1000;
    ring->matrix.word[1] = 0;
    ring->matrix.word[2] = 0x1000;
    ring->matrix.word[3] = 0;
    ring->matrix.word[4] = 0x1000;
    ring->matrix.word[5] = 0;
    ring->matrix.word[6] = 0;
    ring->matrix.word[7] = 0;
    ring->matrix.half[0] = ring->matrix.half[4] = ring->matrix.half[8] = ring->size;
    RotMatrixY(++ring->angle << 7, &ring->matrix);
}
#undef SET_GREY_8012A374

/* Does nothing. */
void Effect1D_act1(void) {
}

/* Does nothing. */
void Effect1D_act2(void) {
}

/* Mode 1: frees the effect. */
void Effect1D_free(void) {
    ((void (*)())Effect_free)();
}

/* Entry: runs the mode routine. */
void Effect1E_main(u8 *obj) {
    Effect1E_mode_tbl[obj[0x8]](obj);
}

#include "stage_flash_frame.h"

extern FlashFrame Effect1E_frame_tbl[];
extern FlashFrame Effect1E_grow_frame_tbl[];

/* Sets up a small sprite animation: flags, colour, size and the first frame of the list its
 * variant picks. */
void Effect1E_init(u8 *actor) {
    actor[0] |= 0x22;
    *(u16 *)(actor + 0x24) = 0x20;
    *(s8 *)(actor + 0xC) = -0x80;
    *(s32 *)(actor + 0x14) = 0x3D48002C;
    *(s32 *)(actor + 0x18) = 0x2EC06060;
    actor[0xD] = 0;
    if (actor[3] != 0) {
        actor[0xE] = Effect1E_grow_frame_tbl[*(s8 *)(actor + 0xD)].hold;
        actor[0x22] = Effect1E_grow_frame_tbl[*(s8 *)(actor + 0xD)].u;
        actor[0x23] = Effect1E_grow_frame_tbl[*(s8 *)(actor + 0xD)].v;
    } else {
        actor[0xE] = Effect1E_frame_tbl[*(s8 *)(actor + 0xD)].hold;
        actor[0x22] = Effect1E_frame_tbl[*(s8 *)(actor + 0xD)].u;
        actor[0x23] = Effect1E_frame_tbl[*(s8 *)(actor + 0xD)].v;
    }
    actor[8] = 1;
    actor[0xB] = 0;
}

/* Counts down the frame's time and takes the next one; for a non-zero variant the sprite also
 * grows by 8 a frame change. A time with bit 7 set marks the last frame: it goes to mode 2. */
void Effect1E_play(u8 *actor) {
    if (--*(s8 *)(actor + 0xE) == 0) {
        if (actor[3] != 0) {
            *(u16 *)(actor + 0x24) += 8;
            actor[0xD]++;
            actor[0xE] = Effect1E_grow_frame_tbl[*(s8 *)(actor + 0xD)].hold;
            actor[0x22] = Effect1E_grow_frame_tbl[*(s8 *)(actor + 0xD)].u;
            actor[0x23] = Effect1E_grow_frame_tbl[*(s8 *)(actor + 0xD)].v;
        } else {
            actor[0xD]++;
            actor[0xE] = Effect1E_frame_tbl[*(s8 *)(actor + 0xD)].hold;
            actor[0x22] = Effect1E_frame_tbl[*(s8 *)(actor + 0xD)].u;
            actor[0x23] = Effect1E_frame_tbl[*(s8 *)(actor + 0xD)].v;
        }
    }
    if (actor[0xE] == 0x80) {
        actor[8] = 2;
    }
}

/* Mode 1: frees the effect. */
void Effect1E_free(void) {
    ((void (*)())Effect_free)();
}

#include "stage_debris_quad.h"

extern DebrisList Effect20_list_tbl[];
extern DebrisTile Effect20_tile_tbl[];

/* A burst of textured pieces. The variant picks the list; each piece's position and size are its
 * start plus speed times the frames passed, over 16. Every piece is queued as a sprite each
 * frame; nothing here ends the effect. */
void Effect20_main(u8 *actor) {
    u16 xy[4];
    DebrisQuad *piece;
    u8 *prim;
    s32 i;
    u8 u0, u1, v0, v1;

    switch (actor[8]) {
    case 0:
        *(s32 *)(actor + 0x28) = 0;
        actor[8]++;
    case 1:
        ++*(s32 *)(actor + 0x28);
        piece = Effect20_list_tbl[actor[3]].quads;
        for (i = 0; i < Effect20_list_tbl[actor[3]].count; i++, piece++) {
            xy[0] = (u32)(piece->pos[0] + piece->vel[0] * *(s32 *)(actor + 0x28)) >> 4;
            xy[1] = (u32)(piece->pos[1] + piece->vel[1] * *(s32 *)(actor + 0x28)) >> 4;
            xy[2] = (u32)(piece->pos[2] + piece->vel[2] * *(s32 *)(actor + 0x28)) >> 4;
            xy[3] = (u32)(piece->pos[3] + piece->vel[3] * *(s32 *)(actor + 0x28)) >> 4;
            u0 = Effect20_tile_tbl[piece->tile].u;
            u1 = u0 + Effect20_tile_tbl[piece->tile].w;
            v0 = Effect20_tile_tbl[piece->tile].v;
            v1 = v0 + Effect20_tile_tbl[piece->tile].h;
            prim = Sprite_queue_alloc();
            *(s32 *)(prim + 4) = 0x2C808080 - piece->shade * 0x80808;
            *(s32 *)(prim + 8) = xy[0] | ((s16)xy[1] << 16);
            *(s32 *)(prim + 0x10) = (s16)xy[2];
            *(s32 *)(prim + 0xC) = (v0 << 8) | u0 | 0x3E400000;
            *(s32 *)(prim + 0x14) = (v0 << 8) | u1 | 0x70000;
            *(s32 *)(prim + 0x1C) = (v1 << 8) | u0;
            *(s32 *)(prim + 0x20) = 0;
            *(s32 *)(prim + 0x24) = (v1 << 8) | u1;
            *(s32 *)(prim + 0x18) = (s16)xy[3];
        }
        break;
    }
}

/* Effect 0x21 variant 1, a spark: each frame it rises or sinks by the step at 0x28 and loses one level of grey
   (byte 0xD); freed when that reaches 0. It also drifts in x while its emitter's word at 0x18 is non-zero. */
M2C_UNK Effect21_spark_run(spark)
u8 *spark;
{

    s32 level;

    switch (spark[8]) {
    case 0:
        spark[0] |= 2;
        spark[8]++;
    case 1:
        if (*(s32 *)(*(u8 **)(spark + 0x2C) + 0x18) != 0) {
            *(u16 *)(spark + 0x1C) -= 2;
        }
        spark[0xD]--;
        if (*(s8 *)(spark + 0xD) == 0 || spark[8] == 2) {
            spark[0xD] = 0;
            spark[8]++;
        }
        level = *(s8 *)(spark + 0xD);
        *(s32 *)(spark + 0x18) = level + (level << 8) + (level << 16) + 0x2E000000;
        *(u16 *)(spark + 0x24) += *(s8 *)(spark + 0xF);
        *(u16 *)(spark + 0x1E) += *(s32 *)(spark + 0x28);
        break;
    case 2:
        Effect_free(spark);
        break;
    }
}

/* Effect 0x21 variant 0, the emitter: every few frames (first after 8, then 5 to 8) spawns a spark near itself and
   runs the spark ahead by the frame count at 0x26, which it then clears. */
M2C_UNK Effect21_emitter_run(emitter)
u8 *emitter;
{
    s32 unused[1];
    s32 i;
    u8 *spark;
    s32 spread;
    s32 lean;

    if (++emitter[0xB] == 8) {
        spark = Effect_alloc();
        if (spark != 0) {
            spark[0] = 1;
            spark[2] = 0x21;
            spark[3] = 1;
            spark[6] = emitter[6];
            spark[0xC] = 0;
            spread = (rand() & 7) * 2;
            lean = emitter[0xD] - 0x40;
            spark[0xD] = spread - lean;
            *(u16 *)(spark + 0x1C) = *(u16 *)(emitter + 0x1C) + (rand() & 0xF);
            *(u16 *)(spark + 0x1E) = *(u16 *)(emitter + 0x1E);
            *(u16 *)(spark + 0x20) = *(u16 *)(emitter + 0x20) + (rand() & 0xF);
            *(s32 *)(spark + 0x14) = 0x3D48004E;
            spark[0x22] = ((rand() & 3) << 5) + 0x20;
            spark[0x23] = 0;
            *(s16 *)(spark + 0x24) = *(s8 *)(emitter + 0xE);
            spark[0xF] = emitter[0xF];
            *(s32 *)(spark + 0x28) = *(s32 *)(emitter + 0x28);
            *(u8 **)(spark + 0x2C) = emitter;
            for (i = 0; i < *(u16 *)(emitter + 0x26); i++) {
                Effect21_spark_run(spark);
            }
            *(u16 *)(emitter + 0x26) = 0;
            emitter[0xB] = rand() & 3;
        }
    }
}

typedef struct { u8 u, v, width, height; } Tile_8012AE60;

typedef struct { u32 addr : 24; u32 len : 8; } Tag_8012AE60;

typedef struct {
    u32 tag;
    u8 r, g, b, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} Quad_8012AE60;

typedef struct {
    u8 pad00[8];
    u8 state;
    u8 pad09[3];
    s8 tile;
    u8 pad0D[0x1C - 0xD];
    s16 x, y;
    u8 pad20[6];
    u16 angle;
    s32 speedX;
    u32 speedY;
    s32 gravity;
} Actor_8012AE60;

/* One screen-space tile thrown across the picture: it moves, falls with gravity and spins, drawn
 * as a textured quad. Past y 0x110 or x 0x160 it goes to state 1 and is freed. */
M2C_UNK Effect21_tile_run(arg)
    void *arg;
{
    extern Tile_8012AE60 Effect21_tile_tbl[];
    Actor_8012AE60 *actor = arg;
    Quad_8012AE60 **next;
    Quad_8012AE60 *prim;
    Tag_8012AE60 *head;

    switch (actor->state) {
    case 0:
        next = (Quad_8012AE60 **)0x1F800070;
        prim = *next;
        actor->x += actor->speedX;
        actor->speedY += actor->gravity;
        actor->y += actor->speedY >> 4;
        actor->angle += 0x80;
        if (actor->y > 0x110 || actor->x > 0x160) {
            actor->state++;
            break;
        }
        ((Tag_8012AE60 *)prim)->len = 9;
        prim->code = 0x2C;
        prim->x0 = actor->x + ((rcos(actor->angle) * Effect21_tile_tbl[actor->tile].width) >> 13);
        prim->y0 = actor->y + ((rsin(actor->angle) * Effect21_tile_tbl[actor->tile].height) >> 13);
        prim->x1 = actor->x + ((rcos(actor->angle + 0x400) * Effect21_tile_tbl[actor->tile].width) >> 13);
        prim->y1 = actor->y + ((rsin(actor->angle + 0x400) * Effect21_tile_tbl[actor->tile].height) >> 13);
        prim->x2 = actor->x + ((rcos(actor->angle + 0xC00) * Effect21_tile_tbl[actor->tile].width) >> 13);
        prim->y2 = actor->y + ((rsin(actor->angle + 0xC00) * Effect21_tile_tbl[actor->tile].height) >> 13);
        prim->x3 = actor->x + ((rcos(actor->angle + 0x800) * Effect21_tile_tbl[actor->tile].width) >> 13);
        prim->y3 = actor->y + ((rsin(actor->angle + 0x800) * Effect21_tile_tbl[actor->tile].height) >> 13);
        prim->u0 = Effect21_tile_tbl[actor->tile].u;
        prim->v0 = Effect21_tile_tbl[actor->tile].v;
        prim->u1 = prim->u0 + Effect21_tile_tbl[actor->tile].width;
        prim->v1 = prim->v0;
        prim->u2 = prim->u0;
        prim->v2 = prim->v0 + Effect21_tile_tbl[actor->tile].height;
        prim->u3 = prim->u0 + Effect21_tile_tbl[actor->tile].width;
        prim->v3 = prim->v0 + Effect21_tile_tbl[actor->tile].height;
        prim->clut = 0x3E40;
        prim->tpage = 7;
        prim->r = 0x80;
        prim->g = 0x80;
        prim->b = 0x80;
        head = (Tag_8012AE60 *)(Draw_buf_now + 0x74);
        ((Tag_8012AE60 *)prim)->addr = head->addr;
        head->addr = (u32)prim;
        *next = (Quad_8012AE60 *)((u8 *)*next + 0x28);
        break;
    case 1:
        Effect_free(actor);
        break;
    }
}

M2C_UNK Effect21_spark_run();
M2C_UNK Effect21_emitter_run();
M2C_UNK Effect21_tile_run();

/* By variant: 0 an emitter that sheds particles (freed in mode 2), 1 one fading particle,
 * 2 a tile thrown across the screen. */
void Effect21_main(void *effect) {
    u8 variant;

    variant = M2C_FIELD(effect, u8 *, 3);
    switch (variant) {                              /* irregular */
    case 0:
        if (M2C_FIELD(effect, u8 *, 8) != 2) {
            Effect21_emitter_run();
            return;
        }
        Effect_free(effect);
        return;
    case 1:
        Effect21_spark_run();
        return;
    case 2:
        Effect21_tile_run();
        return;
    }
}

/* Starts an emitter of effect kind 0x21 (variant 0) at `position` and runs it `frames` frames
 * ahead. `type` and `variant` go to each sprite's size and growth (a guess), `param` to its
 * speed along Y; `flag` sets bit 0x20 of byte 6 and a nonzero `level` makes sprites drift in X. */
void *Effect21_emitter_spawn(void *position, s32 type, s32 variant, s32 frames, s32 param, s32 flag, s32 level) {
    s32 pad[1];
    s32 i;
    u8 flip = flag;
    u8 colour = level;
    u8 *work = Effect_alloc();

    if (work != 0) {
        work[0] = 1;
        work[2] = 0x21;
        work[3] = 0;
        *(s32 *)(work + 0x18) = colour;
        work[0xC] = 0;
        work[0xD] = 0;
        work[0xE] = type;
        work[0xF] = variant;
        *(u16 *)(work + 0x1C) = ((u16 *)position)[0];
        *(u16 *)(work + 0x1E) = ((u16 *)position)[1];
        *(u16 *)(work + 0x20) = ((u16 *)position)[2];
        *(u16 *)(work + 0x26) = frames;
        if (flip != 0) {
            work[6] |= 0x20;
        } else {
            work[6] &= 0xDF;
        }
        *(s32 *)(work + 0x28) = param;
        for (i = 0; i < (s16)frames; i++) {
            Effect21_emitter_run(work);
        }
    }
    return work;
}

/* Starts one tile of effect kind 0x21 (variant 2) at screen point (x, y): it spins, flies with
 * speed (vx, vy) under gravity vz and is freed once it leaves the picture to the right or below. */
u8 *Effect21_tile_spawn(s16 x, s16 y, u8 kind, s32 vx, s32 vy, s32 vz) {
    u8 *effect = Effect_alloc();

    if (effect != 0) {
        effect[0] = 1;
        effect[2] = 0x21;
        effect[3] = 2;
        effect[0xC] = kind;
        *(u16 *)(effect + 0x1C) = x;
        *(u16 *)(effect + 0x1E) = y;
        *(u16 *)(effect + 0x26) = 0;
        *(s32 *)(effect + 0x28) = (s16)vx;
        *(s32 *)(effect + 0x2C) = (s16)vy;
        *(s32 *)(effect + 0x30) = (s16)vz;
    }
    return effect;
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

