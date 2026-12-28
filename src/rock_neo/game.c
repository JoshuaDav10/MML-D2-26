#include "common.h"
#define ACCEPT_REORDERING_BULLSHIT

#include "rock_neo/cd.h"
#include "rock_neo/game.h"
#include "rock_neo/joy.h"
#include "rock_neo/moji.h"
#include "rock_neo/obj.h"
#include "rock_neo/player.h"
#include "rock_neo/sce.h"
#include "rock_neo/sound.h"
#include "rock_neo/sub_scrn.h"

#include "rock_neo/Code800133D8.h"

// clang-format off

/* The game task. Each frame: runs the routine of Game_work.routine_0 (reset, stage load, area enter,
   play, sub screen, support menu, save menu, two map screens, two game overs), frees the released
   object slots, counts play time, checks for a soft reset and sleeps one frame. */
void Game_task(void) {
    GAME_WORK* gw;

    gw = &Game_work;

    *(s8*)0x1F800001 = 2; // vsyncs per pass of the main loop
    *(s32*)&gw->routine_0 = 0;
    while (1) {
        Game_main_tbl[gw->routine_0](gw);
        Obj_free_commit();
        Game_time_step();
        Game_soft_reset_check();
        Task_sleep(1);
    }
}

// https://decomp.me/scratch/OFeoF
extern u8 Area_change_state;

/* Game routine 0: clears the object pools and request fields, sets up a new game or restores the
   loaded save (bit 0 of x82), then goes to the stage load. */
void Game_reset_step(GAME_WORK* gw) {
    s32 load;
    s32 i;

    load = gw->run_flags & 1;
    gw->x4 = 0;
    *(s32*)&gw->bar_gap = 0;
    gw->stage_file = -1;
    gw->area_file = -1;
    gw->x6C = -1;
    gw->menu_request = 0;
    gw->aim_lock = 0;
    Area_change_state = 0;
    Obj_pools_clear(1);
    if (load == 0) {
        Game_work_new_set();
    } else {
        Save_data_game_restore();
    }
    Pl_work_init_main(load);
    Sce_flag_init(load);
    Map_state_init(load);
    Area_map_fog_init(load);
    Rank_tbl_init(load);
    Talk_reset();
    Sound_song_fixup_run();
    gw->routine_0 = 1;
    gw->step = 0;
    for (i = 15; i >= 0; i--) {
        ((s32*)((u8*)gw + 0x174))[i] = 0;
    }
    Obj_param_tbl_set();
    Sce_flag_on(0x1FE);
    Sce_flag_on(0x38A);
    Sce_flag_on(0x3C7);
}

#ifndef ACCEPT_REORDERING_BULLSHIT
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/game", Game_stage_load_step);
#else
// clang-format on
/* Game routine 1: on a fresh start sets story flags (step 0), or waits for the sound fade (step 1);
   if the request's keep_area is 0 takes stage and area from it and places the player,
   then loads the stage. */
void Game_stage_load_step(GAME_WORK* gw) {
    _unkstruc_800C3558* request = &Area_change_work;

    switch (gw->step) {
    case 0:
        Sce_flag_on(0x527);
        if (!((u8)gw->run_flags & 1) && (gw->difficulty == 0)) {
            Sce_flag_on(0x510);
            Sce_flag_on(0x522);
            Sce_flag_on(0x446);
            Sce_flag_on(0x448);
        }
        break;
    case 1:
        Sound_fade_wait();
        break;
    }
    if (request->keep_area == 0) {
        gw->stage_no = request->stage;
        gw->area_no = request->area;
        gw->story_phase = gw->next_phase;
        Pl_pos_set(&Player_work, request, 1);
    }
    Sce_stage_load();
    gw->routine_0 = 2; // area enter
    gw->step = 1;
    gw->run_flags = (u8)gw->run_flags & 0xFE;
}
// clang-format off
#endif

#ifndef ACCEPT_REORDERING_BULLSHIT
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/game", Game_area_enter_step);
#else
/* Game routine 2: enters the area of the current stage and goes on to play. Step 0 first takes the area
   from the request and places the player (if its keep_area is 0), and waits for the sound fade. */
void Game_area_enter_step(GAME_WORK* gw) {
    _unkstruc_800C3558* request = &Area_change_work;

    switch (gw->step) {
    case 0:
        if (request->keep_area == 0) {
            gw->area_no = (s8)request->area;
            gw->story_phase = (s8)(u8)gw->next_phase;
            Pl_pos_set(&Player_work, &Area_change_work, 1);
        }
        Sound_fade_wait();
        /* fallthrough */
    case 1:
        Camera_init();
        Sce_area_enter();
        request->mode = 0;
        gw->routine_0 = 3;
        gw->step = 0;
        return;
    }
}
// clang-format off
#endif

/* Game routine 3, play. Updates scene events and player talk, then by step: opens the area with its
   fade and music, runs frames, takes Start (sub screen), Select (a map) and stage requests, and
   handles area changes, in place (mode -1) or by fading out and loading. */
void Game_play_step(GAME_WORK* gw) {
    typedef struct { s16 x, y, z, pad; } Offset_800158F0;
    typedef struct { s32 x, y, z, pad; } Vec_800158F0;
    typedef struct {
        u8 pad0[8];
        u16 x, y, z;
        u8 padE[6];
        s8 mode;
        u8 step, stage, area, fadeIn, fadeOut;
    } Request_800158F0;
    extern s32 Area_map_flags[];
    extern s32 Camera_eye_x[];
    extern s32 Camera_eye_y;
    extern s32 Camera_eye_z;
    extern Vec_800158F0 Camera_eye_prev;
    extern u8 Pad_type;
    extern u8 Scene_work;
    void Game_frame_step(void);
    void Game_step_after_fade(GAME_WORK*);
    void Game_step_after_fade_copy(GAME_WORK*);
    void Sound_area_music_leave();
    void Sound_area_music_start();
    void Sce_event_update();
    void Obj_area_carry();
    void Camera_move_shift();
    void Map_state_save();
    void Talk_run();
    Request_800158F0* request;
    PL_WORK* player;
    Offset_800158F0 offset;

    Sce_event_update();
    Talk_run();
    request = (Request_800158F0*)&Area_change_work;
    player = &Player_work;
    switch (gw->step) {
    case 0:
        if (Screen_fade_state == 0) {
            if (request->fadeIn == 0xFF) {
                gw->step += 2;
            } else {
                Screen_fade_start(request->fadeIn);
                gw->step++;
            }
            Game_frame_step();
            Camera_eye_prev = *(Vec_800158F0*)Camera_eye_x;
            Sound_area_music_start();
        }
        break;
    case 1:
        Game_frame_step();
        Game_step_after_fade(gw);
        break;
    case 2:
        if (request->mode != 0) {
            if (request->mode == -1) {
                if (Scene_work == 0) {
                    offset.y = 0;
                    offset.x = request->x - player->x;
                    offset.z = request->z - player->z;
                    Camera_eye_x[0] += offset.x;
                    Camera_eye_y += offset.y;
                    Camera_eye_z += offset.z;
                    Camera_move_shift(&offset);
                    Obj_work_flag_change(0x200, 0x80);
                    Obj_area_carry(0x1FE, &offset);
                } else {
                    Obj_area_carry(0x1FE, 0);
                }
                gw->area_no = request->area;
                gw->story_phase = gw->next_phase;
                Pl_pos_set(player, (_unkstruc_800C3558*)request, 0);
                Sce_area_enter();
                request->mode = 0;
            } else {
                gw->step++;
                player->control |= 0x40;
            }
            /* 0x80098A58 is Moji_flag. The header's 8-byte array would be read through gp;
               the original loads its address, as sub_scrn.c does. */
        } else if (Scene_work == 0 && Screen_fade_state == 0 && !(*(u32*)0x80098A58 & 0xF000000) &&
                   player->life >= 0 && (s8)player->control == 0 && player->mode == 1) {
            if ((Pad_pressed & 8) || Pad_type == 0xFF) {
                *(s32*)&gw->routine_0 = 4;
                break;
            }
            if ((Pad_pressed & 1) && (u8)gw->aim_lock == 0) {
                if (Area_map_flags[0] != 0) {
                    *(s32*)&gw->routine_0 = 7;
                    break;
                }
                if (gw->stage_no >= 3 && gw->stage_no != 0x1A) {
                    *(s32*)&gw->routine_0 = 8;
                    break;
                }
            }
        }
        Game_frame_step();
        if (gw->menu_request != 0) {
            if (gw->menu_request == 1) {
                *(s32*)&gw->routine_0 = 5;
            }
            if (gw->menu_request == 2) {
                *(s32*)&gw->routine_0 = 6;
            }
            gw->menu_request = 0;
        }
        break;
    case 3:
        Game_frame_step();
        Sound_area_music_leave();
        if (request->fadeOut == 0xFF) {
            gw->step += 2;
        } else {
            if (request->fadeOut < 0x10) {
                gw->step++;
            } else {
                player->blink = 0;
                player->blink_time = 0;
                player->enable |= 3;
                gw->step += 2;
            }
            Screen_fade_start(request->fadeOut);
        }
        break;
    case 4:
        Game_frame_step();
        Game_step_after_fade_copy(gw);
        break;
    case 5:
        Game_frame_step();
        request->mode++;
        gw->step++;
        break;
    case 6:
        if (request->mode == 3) {
            if (gw->stage_no != request->stage) {
                gw->routine_0 = 1;
                gw->step = 1;
            } else {
                gw->routine_0 = 2;
                gw->step = 0;
            }
            Map_state_save();
            MojiTaskKill();
            Game_logo_kill(-1);
            Talk_reset();
        } else {
            Game_frame_step();
        }
        break;
    case 7:
        Game_frame_step();
        gw->routine_0 = 9;
        gw->step = 0;
        break;
    }
}

extern u32 Main_ot_tbl[2][0x1000];

/* One frame of the world, with the stack in the scratchpad. In order: play time digits; updates of
   event works, players, player distances, status display, big actors, actors, shots, effects with
   id below 0x80, small objects; attacks against targets; player update and shadows; player shots;
   other effects; camera; hit spheres; collapsing blocks; dungeon minimap; floor, marks and ground;
   background layers; drawing passes; actor shadows. Last, links the world's ordering table into
   the front one. */
void Game_frame_step(void) {
    s32 length;

    func_800175D8();
    Game_time_text_set();
    Eve_work_run_all();
    Pl_update_all();
    Obj_player_dist_update();
    Hud_run();
    Big_actor_run_all();
    Actor_run_all();
    Shot_run_all();
    Effect_run_stage_all();
    Small_obj_run_all();
    Obj_solid_run();
    Pl_finish_all();
    Pl_shot_run_all();
    Effect_run_main_all();
    Camera_run();
    Hit_run();
    Map_collapse_run();
    Area_map_mini_run();
    Map_draw();
    Bg_update();
    Obj_draw_non_actors();
    func_800175FC();
    Actor_draw_all();
    length = 0x1000; /* entries in one ordering table */
    addPrims((u8*)Draw_buf_now + 0x80, &Main_ot_tbl[*(u8*)0x1F800000][length - 1], Main_ot_tbl[*(u8*)0x1F800000]);
}

#include "stage_spawn_point.h"

/* Puts the player at a position and heading (current, previous and 16.16 copies). If `reset`,
   clears the airborne flags; in mode 3 (scripted) also saves this place. */
unknown_t Pl_pos_set(PL_WORK* pl, _unkstruc_800C3558* arg1, unknown_t reset) {
    SpawnPoint* sp = (SpawnPoint*)arg1;
    u8* p = (u8*)pl;

    pl->x = pl->prev_x = sp->x;
    pl->y = pl->prev_y = sp->y;
    pl->z = pl->prev_z = sp->z;
    pl->x_fixed = pl->prev_x_fixed = sp->x << 16;
    pl->y_fixed = pl->prev_y_fixed = sp->y << 16;
    pl->z_fixed = pl->prev_z_fixed = sp->z << 16;
    pl->heading = pl->prev_heading = sp->angle;
    if (reset != 0) {
        pl->was_airborne = 0;
        pl->airborne = 0;
    }
    if (pl->mode == 3) {
        *(ShortVec4*)&pl->saved_x = *(ShortVec4*)&pl->x;
        *(LongVec4*)&pl->saved_x_fixed = *(LongVec4*)&pl->x_fixed;
        *(ShortVec4*)&pl->saved_pitch = *(ShortVec4*)&pl->pitch;
    }
}

/* Game routine 4, the sub screen: stops drawing the old frame, fades, runs the sub screen until it
   reports done, reloads changed equipment and returns to play. */
void Game_sub_screen_step(GAME_WORK* gw) {
    extern s32 Draw_stop_flag;
    extern s32 Prim_buf_set;
    void Pl_equip_file_load();
    void Sub_screen_work_init();
    PL_WORK* player = &Player_work;

    switch (gw->step) {
    case 0:
        if (*(u8*)0x1F800000 != 0) {
            Draw_stop_flag = 1;
            Prim_buf_set = 1;
            MojiTaskKill();
            Game_logo_init();
            Sound_voice_off(0x10);
            Sound_voice_off(0x16);
            Sound_voice_off(0x17);
            Screen_fade_start(0);
            gw->step++;
        }
        break;
    case 1:
        Draw_stop_flag = 0;
        Sub_screen_work_init();
        Cd_xa_control(0, 1, 0);
        gw->step++;
        break;
    case 2:
        *(u8*)&gw->step += ((s32 (*)(void))Sub_screen_run)();
        break;
    case 3:
        Draw_stop_flag = 1;
        Prim_buf_set = 0;
        Pl_equip_file_load();
        gw->step++;
        break;
    case 4:
        if (Cd_read_sync2() == 0) {
            Draw_stop_flag = 0;
            Sub_screen_sound_reinit(player);
            player->control &= 0xBF;
            MojiTaskKill();
            Game_logo_kill(-1);
            gw->routine_0 = 3;
            gw->step = 1;
        }
        break;
    }
}

/* Game routine 5: fades out, loads the SUPPORT program (one of two files, by stage and area) and
   runs its menu, then reloads and returns to play or to the area change the menu queued. */
void Game_support_step(GAME_WORK* gw) {
    extern s32 Draw_stop_flag;
    void Game_frame_step(void);
    void Game_support_exit_set(s32);
    void Sound_area_music_start();
    void Sound_fade_request();
    void Light_bake_fixed_model();
    void func_801D8130();
    s32 func_801D816C();
#define AREA_80016160 (*(u16*)&Game_work.stage_no)
    PL_WORK* player = &Player_work;
    s32 choice;

    switch (gw->step) {
    case 0:
        player->control |= 0x40;
        if (Sound_fade_bits == 0) {
            if (AREA_80016160 == 0x603 || AREA_80016160 == 0xB13 || AREA_80016160 == 0x61B) {
                Cd_file_seek(0xCF);
            } else {
                Cd_file_seek(0xCE);
            }
            Screen_fade_start(0x17);
            Sound_fade_request(0x10);
            gw->step++;
        }
        Game_frame_step();
        break;
    case 1:
        if (Draw_stop_flag == 0) {
            Game_frame_step();
        } else {
            gw->step++;
        }
        break;
    case 2:
        if (Sound_fade_bits == 0) {
            Sound_seq_stop_all();
            Sound_effect_off_all();
            MojiTaskKill();
            Game_logo_init();
            Cd_read_comb((AREA_80016160 == 0x603 || AREA_80016160 == 0xB13 || AREA_80016160 == 0x61B) ? 0xCF : 0xCE);
            gw->step++;
        }
        break;
    case 3:
        if (Cd_read_sync2() == 0) {
            func_801D8130();
            Light_bake_fixed_model();
            gw->step++;
        }
        break;
    case 4:
        if (Screen_fade_state != 0) {
            break;
        }
        Screen_fade_start(1);
        gw->step++;
    case 5:
        choice = func_801D816C();
        if (choice != 0) {
            if (choice > 0) {
                Cd_file_seek(0x17);
                Game_support_exit_set(choice);
                Sound_fade_request(0x10);
                Screen_fade_start(0x15);
                gw->step++;
            } else {
                gw->step = 2;
            }
        }
        break;
    case 6:
        if (Sound_fade_bits == 0) {
            MojiTaskKill();
            Game_logo_kill(-1);
            Cd_read_comb(0x17);
            gw->step++;
        }
        break;
    case 7:
        if (Screen_fade_state == 0 && Cd_read_sync2() == 0) {
            player->control &= 0xBF;
            Camera_init();
            if (Area_change_work.mode == 0) {
                Screen_fade_start(1);
                gw->routine_0 = 3;
                gw->step = 1;
                Sound_area_music_start();
            } else {
                gw->routine_0 = 3;
                gw->step = 6;
            }
        }
        break;
    }
#undef AREA_80016160
}

extern s16 Area_change_pos;
extern s16 Area_change_pos_y;
extern s16 Area_change_pos_z;
extern s16 Area_change_heading;
extern u8 Area_change_state;
extern u8 Area_change_pos_from_list;
extern u8 Area_change_stage_no;
extern u8 Area_change_fade_in;

/* For menu result 2 only: queues a change to stage 0x18, area 0, and records stage 0x1B, area 1 as
   the place to return to. */
void Game_support_exit_set(s32 result) {
    if (result == 2) {
        Area_change_state = 3;
        Area_change_stage_no = 0x18;
        Area_change_pos_y = -1;
        Area_change_fade_in = 0xFF;
        Game_work.exit_stage_no = 0x1B;
        Area_change_area_no[0] = 0;
        Area_change_pos = 0;
        Area_change_pos_z = 0;
        Area_change_heading = 0;
        Area_change_pos_from_list = 0;
        Game_work.exit_area_no = 1;
    }
}

s32 Card_menu_run(s32);
void Game_frame_step(void);

/* Game routine 6: runs the memory card save menu over the running world until it is done. */
void Game_save_menu_step(GAME_WORK* gw) {
    switch (gw->step) { /* switch (not if/else) keeps the ==0 leg un-inverted */
    case 0:
        *(u8*)&gw->step += Card_menu_run(1);
        break;
    case 1:
        gw->routine_0 = 3;
        gw->step = 2;
        break;
    }
    Game_frame_step();
}

#ifndef ACCEPT_REORDERING_BULLSHIT
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/game", Game_area_map_step);
#else
// clang-format on
/* Game routine 7: the full-screen map of the area (offered where there is a minimap). Select or
   triangle leaves. */
void Game_area_map_step(GAME_WORK* gw) {
    PL_WORK* player;

    player = &Player_work;

    switch (gw->step) {
    case 0:
        Area_map_scroll_reset();
        player->control |= 0x40;
        MojiTaskKill();
        Game_logo_init();
        Screen_fade_start(0);
        Sound_voice_off(0x10);
        Sound_voice_off(0x16);
        Sound_voice_off(0x17);
        gw->step++;
        break;
    case 1:
        Area_map_screen_run();
        if ((Pad_pressed & 1) || (Pad_pressed & 0x1000)) {
            Sub_screen_sound_reinit(player);
            player->control &= 0xBF;
            MojiTaskKill();
            Game_logo_kill(-1);
            gw->routine_0 = 3;
            gw->step = 1;
        }
        break;
    }
    return;
}

// clang-format off
#endif

/* Game routine 8, the map screen (Map_screen_task): loads map file A or B by x52, runs it, loads the
   exit file and returns to play. Offered from stage 3 on, except 0x1A, where there is no area map
   (routine 7). What the pictures show was not checked. */
void Game_map_screen_step(GAME_WORK* gw) {
    void Map_screen_init();
    s32 Map_screen_task();
    PL_WORK* player = &Player_work;

    switch (gw->step) {
    case 0:
        player->control |= 0x40;
        MojiTaskKill();
        Game_logo_init();
        Screen_fade_start(0);
        Sound_voice_off(0x10);
        Sound_voice_off(0x16);
        Sound_voice_off(0x17);
        Cd_read_comb(gw->story_phase < 9 ? MAP_A1_BIN : MAP_B1_BIN);
        gw->step++;
        break;
    case 1:
        if (Cd_read_sync2() == 0) {
            Map_screen_init();
            gw->step++;
        }
        break;
    case 2:
        if (Map_screen_task() != 0) {
            player->control &= 0xBF;
            MojiTaskKill();
            Game_logo_kill(-1);
            gw->step++;
        }
        break;
    case 3:
        Cd_read_comb(EXIT_MAP_BIN);
        gw->step++;
        break;
    case 4:
        if (Cd_read_sync2() == 0) {
            Sub_screen_sound_reinit(player);
            gw->routine_0 = 3;
            gw->step = 1;
        }
        break;
    }
}

/* Game routine 9, game over (Pl_mode_dead, the player's dead state, selects it): closes black bars over
   the running world, shows the game-over picture until Start or the music ends, then starts the title task. */
void Game_over_step(GAME_WORK* gw) {
    void Game_frame_step(void);
    void Game_step_after_fade(GAME_WORK*);
    void Game_over_picture_draw(void);
    void Game_over_bars_draw(void);
    s32 Sound_seq_playing_check();
    void Cd_queue_wait();
    void Sound_fade_request();

    switch (gw->step) {
    case 0:
        *(s8*)0x1F800001 = 4;
        Game_frame_step();
        Cd_file_seek(0x19);
        Screen_fade_start(0xB);
        gw->bar_gap = 0x78;
        gw->step++;
        break;
    case 1:
        Game_frame_step();
        Game_over_bars_draw();
        gw->bar_gap -= 2;
        if (gw->bar_gap < 0) {
            gw->bar_gap = 0;
        }
        if (Screen_fade_state == 0 && Sound_fade_bits == 0) {
            gw->step++;
        }
        break;
    case 2:
        *(s8*)0x1F800001 = 2;
        Screen_fade_cover = 0;
        MojiTaskKill();
        Talk_reset();
        Game_logo_init();
        Cd_xa_control(0, 1, 0);
        Sound_seq_stop_all();
        Sound_effect_off_all();
        Cd_read_comb(0x19);
        Cd_queue_wait();
        *(s16*)((u8*)gw + 6) = 0x96;
        gw->step++;
        /* The original sets up only the first argument here. */
        ((void (*)())Sound_call)(0x41);
        Screen_fade_start(2);
        break;
    case 3:
        Game_over_picture_draw();
        Game_step_after_fade(gw);
        break;
    case 4:
        Game_over_picture_draw();
        if ((Pad_pressed & 8) || Sound_seq_playing_check(0) == 0) {
            gw->step++;
            Sound_fade_request(0x10);
            Screen_fade_start(0xA);
        }
        break;
    case 5:
        Game_over_picture_draw();
        if (Screen_fade_state == 0 && Sound_fade_bits == 0) {
            gw->step++;
        }
        break;
    case 6:
        Sce_flag_off(0x1FE);
        Code800133D8_work.x0 = 1;
        Task_chain(Title_task);
        break;
    }
}

/* Game routine 10, the other game over: the same as routine 9 but the world fades to white (screen
   effect 0xF) where that one fades to black (0xB). Stage code selects it after a message: found in
   func_80117830 of ST0B and func_80114F00 of ST17. */
void Game_over_white_step(GAME_WORK* gw) {
    void Game_frame_step(void);
    void Game_step_after_fade(GAME_WORK*);
    void Game_over_picture_draw(void);
    void Game_over_bars_draw(void);
    s32 Sound_seq_playing_check();
    void Cd_queue_wait();
    void Sound_fade_request();

    switch (gw->step) {
    case 0:
        *(s8*)0x1F800001 = 4;
        Game_frame_step();
        Cd_file_seek(0x19);
        Screen_fade_start(0xf);
        gw->bar_gap = 0x78;
        gw->step++;
        break;
    case 1:
        Game_frame_step();
        Game_over_bars_draw();
        gw->bar_gap -= 2;
        if (gw->bar_gap < 0) {
            gw->bar_gap = 0;
        }
        if (Screen_fade_state == 0 && Sound_fade_bits == 0) {
            gw->step++;
        }
        break;
    case 2:
        *(s8*)0x1F800001 = 2;
        Screen_fade_cover = 0;
        MojiTaskKill();
        Talk_reset();
        Game_logo_init();
        Cd_xa_control(0, 1, 0);
        Sound_seq_stop_all();
        Sound_effect_off_all();
        Cd_read_comb(0x19);
        Cd_queue_wait();
        *(s16*)((u8*)gw + 6) = 0x96;
        gw->step++;
        /* The original sets up only the first argument here. */
        ((void (*)())Sound_call)(0x41);
        Screen_fade_start(2);
        break;
    case 3:
        Game_over_picture_draw();
        Game_step_after_fade(gw);
        break;
    case 4:
        Game_over_picture_draw();
        if ((Pad_pressed & 8) || Sound_seq_playing_check(0) == 0) {
            gw->step++;
            Sound_fade_request(0x10);
            Screen_fade_start(0xA);
        }
        break;
    case 5:
        Game_over_picture_draw();
        if (Screen_fade_state == 0 && Sound_fade_bits == 0) {
            gw->step++;
        }
        break;
    case 6:
        Sce_flag_off(0x1FE);
        Code800133D8_work.x0 = 1;
        Task_chain(Title_task);
        break;
    }
}

// clang-format on
/* Counts play time, one tick per frame of the game task; stops just short of 100 hours at 30 a
   second. */
void Game_time_step(void) {
    if (++Game_work.time > 10799999u)
        Game_work.time = 10799999u;
}

// clang-format on
/* Soft reset: Start and Select held for about two seconds return to the title task. Not during the
   early routines, the save routine or an open card menu. */
void Game_soft_reset_check(void) {
    if (Game_work.routine_0 >= 3 && Game_work.routine_0 != 6 && !Card_menu_work[0]) {
        if ((Pad_held & 9) == 9) {
            if (Game_work.reset_hold++ >= 61) {
                *(s8*)0x1F800001 = 2;
                MojiTaskKill();
                Talk_reset();
                Game_logo_init();
                Card_menu_reset();
                Sound_effect_off_all();
                Sound_seq_stop_all();
                Cd_xa_control(0, 1, 0);
                Screen_fade_cover = 0;
                Screen_fade_start(8);
                Sce_flag_off(0x1FEu);
                Code800133D8_work.x0 = 1;
                Task_chain(Title_task);
            }
        } else {
            Game_work.reset_hold = 0;
        }
    }
}

// clang-format on
/* Goes to the next step once no screen fade is running. */
void Game_step_after_fade(GAME_WORK* gw) {
    if (Screen_fade_state == 0) {
        gw->step++;
    }
}

/* Same code as Game_step_after_fade: next step once no screen fade is running. */
void Game_step_after_fade_copy(GAME_WORK* gw) {
    if (Screen_fade_state == 0) {
        gw->step++;
    }
}

// clang-format on
/* Sleeps until no sound fade is pending, then keys off the upper sound voices (mask 0xFF8000). */
s32 Sound_fade_wait(void) {
    while (Sound_fade_bits)
        Task_sleep(1);
    return Sound_effect_off_all();
}

/* Draws the game-over picture: a 256x128 image centred on the screen. */
void Game_over_picture_draw(void) {
    POLY_FT4* prim;

    prim = PRIM_PTR_INC(POLY_FT4);
    prim->tag[3] = 9;
    prim->code = 44;
    prim->tpage = GetTPage(0, 0, 320, 256);
    prim->clut = GetClut(0, 496);
    prim->x0 = 32;
    prim->y0 = 56;
    prim->x1 = 287;
    prim->y1 = 56;
    prim->x2 = 32;
    prim->y2 = 184;
    prim->x3 = 287;
    prim->y3 = 184;
    prim->u0 = 0;
    prim->v0 = 0;
    prim->u1 = 255;
    prim->v1 = 0;
    prim->u2 = 0;
    prim->v2 = 0x80;
    prim->u3 = -1;
    prim->v3 = 0x80;
    prim->r0 = 0x80;
    prim->g0 = 0x80;
    prim->b0 = 0x80;
    AddPrim(&Draw_buf_now->x70[2], prim);
}

/* Draws two black bars from the top and bottom edges; Game_work.bar_gap is the half height of the gap
   left between them. */
void Game_over_bars_draw(void) {
    GAME_WORK* gw;
    UNK_PRIM_1* bar;
    UNK_PRIM_1* unused;
    gw = &Game_work;

    bar = PRIM_PTR(UNK_PRIM_1);
    bar->tag[3] = 5;
    bar->code = 40;
    bar->unk8 = 0;
    bar->unkA = 0;
    bar->unkC = 320;
    bar->unkE = 0;
    bar->unk10 = 0;
    bar->unk12 = 120 - gw->bar_gap;
    bar->unk14 = 320;
    bar->unk16 = 120 - gw->bar_gap;
    bar->unk4 = 0;
    bar->unk5 = 0;
    bar->unk6 = 0;
    bar->code &= 0xFD;
    AddPrim(&Draw_buf_now->x70[1], bar++);
    bar->tag[3] = 5;
    bar->code = 40;
    bar->unk8 = 0;
    bar->unkA = gw->bar_gap + 119;
    bar->unkC = 320;
    bar->unkE = gw->bar_gap + 119;
    bar->unk10 = 0;
    bar->unk12 = 240;
    bar->unk14 = 320;
    bar->unk16 = 240;
    bar->unk4 = 0;
    bar->unk5 = 0;
    bar->unk6 = 0;
    bar->code = bar->code & 0xFD;
    AddPrim(&Draw_buf_now->x70[1], bar++);
    (*(UNK_PRIM_1** )0x1F800070) = bar;
}
