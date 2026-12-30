#include "common.h"
#include "memory_map.h"
#include "rock_neo/player_work.h"
#include "rock_neo/scene_work.h"

/* Keep these stage routines in link order. */
/* Stores this stage's six tables of object routines in the scratchpad. */
void Stage_tables_set(void) {
    extern u8 Stage_actor_tbl[], Stage_big_actor_tbl[], Stage_shot_tbl[], Stage_effect_tbl[], Stage_eve_work_tbl[], Stage_small_obj_tbl[];

    *(u8 **)0x1F800058 = Stage_actor_tbl;
    *(u8 **)0x1F80005C = Stage_big_actor_tbl;
    *(u8 **)0x1F800060 = Stage_shot_tbl;
    *(u8 **)0x1F800064 = Stage_effect_tbl;
    *(u8 **)0x1F800068 = Stage_eve_work_tbl;
    *(u8 **)0x1F80006C = Stage_small_obj_tbl;
}

#include "stage_screen_80100524.h"

/* Sets up the area being entered: background layers, map grid (in the scratchpad), the player's
   state by story phase and area, the exit table, the objects of the placement list, the block looks
   and then the exit locks. */
void Stage_area_enter(void) {
    extern TexRect_80100524 Map_area_grids[];
    extern s32 Stage_area_bg_tbl[];
    extern void *Stage_obj_list_tbl[];
    extern void *Stage_area_exit_tbl[];
    extern Panel_80100524 Stage_area_light_tbl[];
    extern Part_80100524 Stage_block_look_tbl[];
    extern s32 Stage_area_block_look_index_tbl[];
    extern s8 Game_area_no, Game_story_phase, Area_change_pos_from_list;
    extern u8 Game_exit_stage_no, Game_exit_area_no, Game_lift_route;
    extern u8 Player_weapon_mode;
    extern u8 Player_work[];
    s32 Sce_flag_test();
    void Bg_init();
    void Obj_list_create();
    void Area_look_load();
    void Area_map_set();
    void St03_exit_locks_set();
    s8 *area = &Game_area_no;
    s32 areaNo;
    TexSlot_80100524 *grid = (TexSlot_80100524 *)0x1F800040;
    PLAYER_WORK *player;
    u8 width, height, x, y;
    void *data;
    u32 buffer = MEM_STAGE_IDX;

    Bg_init(Stage_area_bg_tbl[*area]);
    areaNo = *area;
    width = Map_area_grids[areaNo].w;
    grid->w = width;
    height = Map_area_grids[areaNo].h;
    grid->h = height;
    x = Map_area_grids[areaNo].x;
    grid->x = x;
    y = Map_area_grids[areaNo].y;
    grid->right = width + x;
    grid->y = y;
    grid->bottom = height + y;
    data = Map_area_grids[areaNo].data;
    grid->buffer = buffer;
    grid->data = data;
    player = Player_work;
    if (Game_story_phase == 0) {
        switch (areaNo) {
        case 0:
        case 2:
            if (Sce_flag_test(0x1A) == 0) {
                player->weapon_mode = 0;
            } else {
                player->weapon_mode = 1;
            }
            break;
        case 1:
            if (Sce_flag_test(0x1A) != 0) {
                Game_exit_stage_no = 3;
                Game_exit_area_no = 1;
                Game_lift_route = 0;
                Player_weapon_mode = 1;
            } else if (Sce_flag_test(3) == 0) {
                Player_weapon_mode = 0;
                player->flags |= 3;
            }
            break;
        default:
            player->weapon_mode = 0;
            break;
        }
    } else {
        switch (areaNo) {
        case 1:
            Game_exit_stage_no = 3;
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
    }
    area = &Game_area_no;
    *(void **)0x1F800050 = Stage_area_exit_tbl[*area];
    Obj_list_create(Stage_obj_list_tbl[*area], Area_change_pos_from_list);
    Area_look_load(&Stage_block_look_tbl[Stage_area_block_look_index_tbl[*area]], &Stage_area_light_tbl[*area]);
    Area_map_set(0);
    St03_exit_locks_set();
}

/* Forgets the scene actors, sets the exit locks for the story phase (in phase 0 story flags 2, 0xE
   or 0 override), restarts the area routine and removes the four emitters if they are still up. */
void St03_exit_locks_set(void) {
    typedef struct { u8 b[8]; } Script_801007B4;
    extern u8 St03_exit_lock_number_list[];
    extern Script_801007B4 St03_exit_lock_state_tbl[];
    extern s32 St03_emitters_up_flag;
    extern s32 Sce_area_step;
    extern s8 Game_story_phase;
    s32 Sce_flag_test();
    void Sce_actor_tbl_clear();
    void Sce_exit_lock_set_list();
    void St03_emitter_set_remove();
    u8 *exits;
    s8 *phase;

    Sce_actor_tbl_clear();
    exits = St03_exit_lock_number_list;
    phase = &Game_story_phase;
    Sce_exit_lock_set_list(exits, &St03_exit_lock_state_tbl[*phase]);
    if (*phase == 0) {
        if (Sce_flag_test(2) != 0) {
            Sce_exit_lock_set_list(exits, &St03_exit_lock_state_tbl[14]);
        } else if (Sce_flag_test(0xE) != 0) {
            Sce_exit_lock_set_list(exits, &St03_exit_lock_state_tbl[13]);
        } else if (Sce_flag_test(0) != 0) {
            Sce_exit_lock_set_list(exits, &St03_exit_lock_state_tbl[12]);
        }
    }
    Sce_area_step = 0;
    if (St03_emitters_up_flag == 1) {
        St03_emitter_set_remove();
    }
    St03_emitters_up_flag = 0;
}

/* Each frame: runs the area's own routine while story flag 0x1FF is off, then (tested again) the
   routine for this story phase and area while it is on. */
void Stage_event_check(void) {
    extern void (*Stage_area_prep_tbl[])();
    extern void (**Stage_area_phase_tbl[])();
    extern u8 Sce_area_work[];
    extern s8 Game_area_no, Game_story_phase;
    s32 Sce_flag_test();
    void (**row)();

    if (Sce_flag_test(0x1FF) == 0) {
        Stage_area_prep_tbl[Game_area_no](Sce_area_work);
    }
    if (Sce_flag_test(0x1FF) != 0) {
        row = Stage_area_phase_tbl[Game_story_phase];
        row[Game_area_no](Sce_area_work);
    }
}

/* Area routine of area 0 in story phase 0: on its first call, unless story flag 2 is set, spawns
 * actor set 0x11 and marks itself done. */
void St03_area0_phase0_run(SCE_AREA_WORK *work) {
    s32 Sce_flag_test();
    void Sce_actor_set_spawn();

    if (work->step == 0 && Sce_flag_test(2) == 0) {
        Sce_actor_set_spawn(0x11);
        work->step = 0xFF;
    }
}

/* Area routine of area 1 in story phase 0. First call: spawns the actor set that fits the story
 * flags, usually with four emitters, and with none of those flags also starts scene 8. Later it
 * starts scene 8 again, choosing its version with Scene_step: 1 when the player enters a box
 * (once), 2 when flag 0x604 is set. */
void St03_area1_phase0_run(SCE_AREA_WORK *work) {
    typedef struct { s8 x, z; u8 width, depth; } Box_80100990;
    extern Box_80100990 St03_area1_scene08_box;
    extern u16 Player_pos, Player_pos_z;
    extern s8 Scene_step;
    s32 Sce_flag_test();
    void Sce_flag_on();
    void Sce_flag_off();
    void Sce_event_start();
    void St03_emitter_set_spawn();
    void Sce_actor_set_spawn();

    switch (work->step) {
    case 0:
        if (Sce_flag_test(0xC) != 0) {
            Sce_actor_set_spawn(5);
            work->step = 0xFF;
        } else if (Sce_flag_test(0xE) != 0) {
            Sce_actor_set_spawn(4);
            work->step = 0xFF;
            St03_emitter_set_spawn(1);
        } else if (Sce_flag_test(0xD) != 0) {
            Sce_actor_set_spawn(3);
            work->step = 0xFF;
            St03_emitter_set_spawn(1);
        } else if (Sce_flag_test(0) != 0) {
            Sce_actor_set_spawn(2);
            work->step = 0xFF;
            St03_emitter_set_spawn(0);
        } else if (Sce_flag_test(4) != 0) {
            Sce_actor_set_spawn(1);
            work->step = 2;
            St03_emitter_set_spawn(0);
        } else if (Sce_flag_test(3) != 0) {
            Sce_actor_set_spawn(0);
            work->step = 1;
            St03_emitter_set_spawn(0);
        } else {
            Sce_actor_set_spawn(0);
            Sce_event_start(8);
            Scene_step = 0;
            work->step = 1;
            St03_emitter_set_spawn(0);
        }
        break;
    case 1:
        if (Sce_flag_test(3) != 0) {
            if (Sce_flag_test(4) != 0) {
                work->step++;
            } else if (Sce_flag_test(0x605) == 0) {
                u32 x = ((s16)Player_pos >> 9) - St03_area1_scene08_box.x;
                u32 z = ((s16)Player_pos_z >> 9) - St03_area1_scene08_box.z;

                if (x < St03_area1_scene08_box.width && z < St03_area1_scene08_box.depth) {
                    Sce_event_start(8);
                    Scene_step = 1;
                    Sce_flag_on(0x605);
                }
            }
        }
        break;
    case 2:
        if (Sce_flag_test(0) == 0) {
            if (Sce_flag_test(0x604) != 0) {
                Sce_flag_off(0x604);
                Sce_event_start(8);
                Scene_step = 2;
            }
        } else {
            work->step++;
        }
        break;
    }
}

/* Area routine of area 2 in story phase 0. First call: spawns the actor set that fits the story
 * flags, or starts scene 8. Later steps start scene 8 on flag 0x604, show message 0x67 and change
 * the set on flag 0x1A, or run scenes 0x60 and 0x61 around flag 0x45. */
void St03_area2_phase0_run(SCE_AREA_WORK *work) {
    extern s8 Scene_step;
    extern u8 *Scene_actors;
    extern u8 St03_area2_phase0_run_spawn[];
    s32 Sce_flag_test();
    void Sce_flag_on();
    void Sce_flag_off();
    void MojiTaskExec2();
    void Sce_event_start();
    void *Sce_actor_spawn();
    void Actor_free();
    void Sce_actor_set_spawn();
    void Sce_actor_set_remove();
    void Sce_actor_set_remove_one();
    u8 *object;

    switch (work->step) {
    case 0:
        if (Sce_flag_test(6) != 0) {
            Sce_actor_set_spawn(0x10);
            work->step = 0xFF;
        } else if (Sce_flag_test(0x17) != 0) {
            Sce_actor_set_spawn(0xC);
            work->step = 2;
        } else if (Sce_flag_test(1) != 0 && Sce_flag_test(2) != 0) {
            work->step = 2;
            Sce_event_start(8);
            Scene_step = 3;
        } else if (Sce_flag_test(0x1A) != 0) {
            Sce_actor_set_spawn(0xA);
            work->step = 0xFF;
        } else if (Sce_flag_test(0xC) != 0) {
            Sce_actor_set_spawn(9);
            if (Sce_flag_test(0x22) != 0 && Sce_flag_test(0x45) == 0) {
                Sce_actor_set_remove_one(0);
                object = Sce_actor_spawn(St03_area2_phase0_run_spawn);
                object[6] &= 0xDF;
            }
            work->step = 0xFF;
        } else if (Sce_flag_test(0xE) != 0) {
            Sce_actor_set_spawn(8);
            work->step = 0xFF;
        } else if (Sce_flag_test(0xD) != 0) {
            Sce_actor_set_spawn(7);
            Sce_flag_on(0x60A);
            work->step = 0xFF;
        } else if (Sce_flag_test(4) != 0) {
            Sce_actor_set_spawn(6);
            Sce_flag_on(0x60A);
            work->step = 0xFF;
        } else {
            Sce_actor_set_spawn(6);
            Sce_flag_on(0x60A);
            work->step = 0xFF;
        }
        break;
    case 2:
        if (Sce_flag_test(6) != 0) {
            work->step = 0xFF;
        } else if (Sce_flag_test(0x604) != 0) {
            Sce_flag_off(0x604);
            Sce_event_start(8);
            Scene_step = 4;
        }
        break;
    case 3:
        if (Sce_flag_test(0x1A) != 0) {
            MojiTaskExec2(0, 0x67);
            Sce_actor_set_remove(0);
            Sce_actor_set_spawn(0xA);
            work->step = 0xFF;
        }
        break;
    case 4:
        object = Scene_actors;
        Sce_event_start(0x60);
        Scene_actors = object;
        work->step = 5;
        break;
    case 5:
        if (Sce_flag_test(0x45) != 0) {
            if (*(s8 *)Scene_actors != 0) {
                Actor_free(Scene_actors);
            }
            Sce_event_start(0x61);
            Sce_flag_on(0x46);
            work->step = 0xFF;
        }
        break;
    case 0xFF:
        break;
    }
}

/* Area routine of area 0 in story phase 1: spawns actor set 0x16 once. */
void St03_area0_phase1_run(SCE_AREA_WORK *work) {
    void Sce_actor_set_spawn();

    if (work->step == 0) {
        Sce_actor_set_spawn(0x16);
        work->step = 0xFF;
    }
}

/* Area routine of area 1 in story phase 1: spawns actor set 0x12 once. */
void St03_area1_phase1_run(SCE_AREA_WORK *work) {
    void Sce_actor_set_spawn();

    if (work->step == 0) {
        Sce_actor_set_spawn(0x12);
        work->step = 0xFF;
    }
}

/* Area routine of area 2 in story phase 1: spawns actor set 0x14, then, while flag 0x2C is set and
 * flags 0x2D, 0x26 and 0x2E are not, starts scene 0x1C when the player enters a box. */
void St03_area2_phase1_run(SCE_AREA_WORK *work) {
    typedef struct { s8 x, z; u8 width, depth; } Box_80100F54;
    extern Box_80100F54 St03_area2_scene1C_box;
    extern u16 Player_pos, Player_pos_z;
    s32 Sce_flag_test();
    void Sce_flag_on();
    void Sce_event_start();
    void Sce_actor_set_spawn();

    switch (work->step) {
    case 0:
        Sce_actor_set_spawn(0x14);
        work->step = 1;
    case 1:
        if (Sce_flag_test(0x2C) != 0 && Sce_flag_test(0x2D) == 0 &&
            Sce_flag_test(0x26) == 0 && Sce_flag_test(0x2E) == 0) {
            u32 x = ((s16)Player_pos >> 8) - St03_area2_scene1C_box.x;
            u32 z = ((s16)Player_pos_z >> 8) - St03_area2_scene1C_box.z;

            if (x < St03_area2_scene1C_box.width && z < St03_area2_scene1C_box.depth) {
                Sce_event_start(0x1C);
                Sce_flag_on(0x2E);
            }
        } else {
            work->step = 0xFF;
        }
        break;
    case 2:
        break;
    }
}

