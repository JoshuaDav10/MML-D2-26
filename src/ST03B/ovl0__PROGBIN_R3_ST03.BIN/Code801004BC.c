#include "common.h"

/* Keep these stage routines in link order. */
/* Publishes this stage's table addresses in scratch memory. */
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

/* Loads the selected screen: fills the texture slot in scratch memory, uploads it,
   sets up the player for the room, then sets up the panel and the stage data. */
void Stage_area_enter(void) {
    extern TexRect_80100524 Map_area_grids[];
    extern s32 D_801146C4[];
    extern void *D_80114918[];
    extern void *D_80114B7C[];
    extern Panel_80100524 D_80114BA0[];
    extern Part_80100524 D_80114D08[];
    extern s32 D_80114F08[];
    extern s8 Game_area_no, Game_story_phase, Area_change_pos_from_list;
    extern u8 Game_exit_stage_no, Game_exit_area_no, D_800C1B8B;
    extern u8 Player_weapon_mode;
    extern u8 Player_work[];
    s32 Sce_flag_test();
    void Bg_init();
    void Obj_list_create();
    void Area_look_load();
    void func_8005DC10();
    void func_801007B4();
    s8 *room = &Game_area_no;
    s32 i;
    TexSlot_80100524 *slot = (TexSlot_80100524 *)0x1F800040;
    u8 *player;
    u8 width, height, x, y;
    void *data;
    u32 buffer = 0x8015C000;

    Bg_init(D_801146C4[*room]);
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
    player = Player_work;
    if (Game_story_phase == 0) {
        switch (i) {
        case 0:
        case 2:
            if (Sce_flag_test(0x1A) == 0) {
                player[0x44E] = 0;
            } else {
                player[0x44E] = 1;
            }
            break;
        case 1:
            if (Sce_flag_test(0x1A) != 0) {
                Game_exit_stage_no = 3;
                Game_exit_area_no = 1;
                D_800C1B8B = 0;
                Player_weapon_mode = 1;
            } else if (Sce_flag_test(3) == 0) {
                Player_weapon_mode = 0;
                player[0] |= 3;
            }
            break;
        default:
            player[0x44E] = 0;
            break;
        }
    } else {
        switch (i) {
        case 1:
            Game_exit_stage_no = 3;
            Game_exit_area_no = 1;
            D_800C1B8B = 0;
        case 0:
        case 2:
            player[0x44E] = 1;
            break;
        default:
            player[0x44E] = 0;
            break;
        }
    }
    room = &Game_area_no;
    *(void **)0x1F800050 = D_80114B7C[*room];
    Obj_list_create(D_80114918[*room], Area_change_pos_from_list);
    Area_look_load(&D_80114D08[D_80114F08[*room]], &D_80114BA0[*room]);
    func_8005DC10(0);
    func_801007B4();
}

/* Starts the room's script, picking a replacement in room 0 from the story flags. */
void func_801007B4(void) {
    typedef struct { u8 b[8]; } Script_801007B4;
    extern u8 D_801152E4[];
    extern Script_801007B4 D_801152EC[];
    extern s32 D_801152E0;
    extern s32 Sce_area_step;
    extern s8 Game_story_phase;
    s32 Sce_flag_test();
    void Sce_actor_tbl_clear();
    void Sce_exit_lock_set_list();
    void func_80101B2C();
    u8 *script;
    s8 *room;

    Sce_actor_tbl_clear();
    script = D_801152E4;
    room = &Game_story_phase;
    Sce_exit_lock_set_list(script, &D_801152EC[*room]);
    if (*room == 0) {
        if (Sce_flag_test(2) != 0) {
            Sce_exit_lock_set_list(script, &D_801152EC[14]);
        } else if (Sce_flag_test(0xE) != 0) {
            Sce_exit_lock_set_list(script, &D_801152EC[13]);
        } else if (Sce_flag_test(0) != 0) {
            Sce_exit_lock_set_list(script, &D_801152EC[12]);
        }
    }
    Sce_area_step = 0;
    if (D_801152E0 == 1) {
        func_80101B2C();
    }
    D_801152E0 = 0;
}

/* Runs the room's event handler, then the handler for this area and room. */
void Stage_event_check(void) {
    extern void (*D_80115124[])();
    extern void (**D_801150E4[])();
    extern u8 Sce_area_work[];
    extern s8 Game_area_no, Game_story_phase;
    s32 Sce_flag_test();
    void (**row)();

    if (Sce_flag_test(0x1FF) == 0) {
        D_80115124[Game_area_no](Sce_area_work);
    }
    if (Sce_flag_test(0x1FF) != 0) {
        row = D_801150E4[Game_story_phase];
        row[Game_area_no](Sce_area_work);
    }
}

/* Plays scene 0x11 once, unless flag 2 is already set. */
void func_8010093C(u8 *event) {
    s32 Sce_flag_test();
    void func_80103AB0();

    if (event[4] == 0 && Sce_flag_test(2) == 0) {
        func_80103AB0(0x11);
        event[4] = 0xFF;
    }
}

/* Room event: plays the scene that fits the story flags, then starts the follow-up scripts once the player is in place. */
void func_80100990(u8 *event) {
    typedef struct { s8 x, z; u8 width, depth; } Box_80100990;
    extern Box_80100990 D_80114F2C;
    extern u16 Player_pos, Player_pos_z;
    extern s8 Scene_step;
    s32 Sce_flag_test();
    void Sce_flag_on();
    void Sce_flag_off();
    void Sce_event_start();
    void func_80101918();
    void func_80103AB0();

    switch (event[4]) {
    case 0:
        if (Sce_flag_test(0xC) != 0) {
            func_80103AB0(5);
            event[4] = 0xFF;
        } else if (Sce_flag_test(0xE) != 0) {
            func_80103AB0(4);
            event[4] = 0xFF;
            func_80101918(1);
        } else if (Sce_flag_test(0xD) != 0) {
            func_80103AB0(3);
            event[4] = 0xFF;
            func_80101918(1);
        } else if (Sce_flag_test(0) != 0) {
            func_80103AB0(2);
            event[4] = 0xFF;
            func_80101918(0);
        } else if (Sce_flag_test(4) != 0) {
            func_80103AB0(1);
            event[4] = 2;
            func_80101918(0);
        } else if (Sce_flag_test(3) != 0) {
            func_80103AB0(0);
            event[4] = 1;
            func_80101918(0);
        } else {
            func_80103AB0(0);
            Sce_event_start(8);
            Scene_step = 0;
            event[4] = 1;
            func_80101918(0);
        }
        break;
    case 1:
        if (Sce_flag_test(3) != 0) {
            if (Sce_flag_test(4) != 0) {
                event[4]++;
            } else if (Sce_flag_test(0x605) == 0) {
                u32 x = ((s16)Player_pos >> 9) - D_80114F2C.x;
                u32 z = ((s16)Player_pos_z >> 9) - D_80114F2C.z;

                if (x < D_80114F2C.width && z < D_80114F2C.depth) {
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
            event[4]++;
        }
        break;
    }
}

/* Room event: plays the scene that fits the story flags, then runs the hand-over to the next script step by step. */
void func_80100BF8(u8 *event) {
    extern s8 Scene_step;
    extern u8 *Scene_actors;
    extern u8 D_80116754[];
    s32 Sce_flag_test();
    void Sce_flag_on();
    void Sce_flag_off();
    void MojiTaskExec2();
    void Sce_event_start();
    void *Sce_actor_spawn();
    void Actor_free();
    void func_80103AB0();
    void func_80103BA0();
    void func_80103CC4();
    u8 *object;

    switch (event[4]) {
    case 0:
        if (Sce_flag_test(6) != 0) {
            func_80103AB0(0x10);
            event[4] = 0xFF;
        } else if (Sce_flag_test(0x17) != 0) {
            func_80103AB0(0xC);
            event[4] = 2;
        } else if (Sce_flag_test(1) != 0 && Sce_flag_test(2) != 0) {
            event[4] = 2;
            Sce_event_start(8);
            Scene_step = 3;
        } else if (Sce_flag_test(0x1A) != 0) {
            func_80103AB0(0xA);
            event[4] = 0xFF;
        } else if (Sce_flag_test(0xC) != 0) {
            func_80103AB0(9);
            if (Sce_flag_test(0x22) != 0 && Sce_flag_test(0x45) == 0) {
                func_80103CC4(0);
                object = Sce_actor_spawn(D_80116754);
                object[6] &= 0xDF;
            }
            event[4] = 0xFF;
        } else if (Sce_flag_test(0xE) != 0) {
            func_80103AB0(8);
            event[4] = 0xFF;
        } else if (Sce_flag_test(0xD) != 0) {
            func_80103AB0(7);
            Sce_flag_on(0x60A);
            event[4] = 0xFF;
        } else if (Sce_flag_test(4) != 0) {
            func_80103AB0(6);
            Sce_flag_on(0x60A);
            event[4] = 0xFF;
        } else {
            func_80103AB0(6);
            Sce_flag_on(0x60A);
            event[4] = 0xFF;
        }
        break;
    case 2:
        if (Sce_flag_test(6) != 0) {
            event[4] = 0xFF;
        } else if (Sce_flag_test(0x604) != 0) {
            Sce_flag_off(0x604);
            Sce_event_start(8);
            Scene_step = 4;
        }
        break;
    case 3:
        if (Sce_flag_test(0x1A) != 0) {
            MojiTaskExec2(0, 0x67);
            func_80103BA0(0);
            func_80103AB0(0xA);
            event[4] = 0xFF;
        }
        break;
    case 4:
        object = Scene_actors;
        Sce_event_start(0x60);
        Scene_actors = object;
        event[4] = 5;
        break;
    case 5:
        if (Sce_flag_test(0x45) != 0) {
            if (*(s8 *)Scene_actors != 0) {
                Actor_free(Scene_actors);
            }
            Sce_event_start(0x61);
            Sce_flag_on(0x46);
            event[4] = 0xFF;
        }
        break;
    case 0xFF:
        break;
    }
}

/* Plays scene 0x16 once and latches the event as fired. */
void func_80100ECC(u8 *event) {
    void func_80103AB0();

    if (event[4] == 0) {
        func_80103AB0(0x16);
        event[4] = 0xFF;
    }
}

/* Plays scene 0x12 once and latches the event as fired. */
void func_80100F10(u8 *event) {
    void func_80103AB0();

    if (event[4] == 0) {
        func_80103AB0(0x12);
        event[4] = 0xFF;
    }
}

/* Starts the event, then plays scene 0x1C once the player walks into the trigger box. */
void func_80100F54(u8 *event) {
    typedef struct { s8 x, z; u8 width, depth; } Box_80100F54;
    extern Box_80100F54 D_80114F30;
    extern u16 Player_pos, Player_pos_z;
    s32 Sce_flag_test();
    void Sce_flag_on();
    void Sce_event_start();
    void func_80103AB0();

    switch (event[4]) {
    case 0:
        func_80103AB0(0x14);
        event[4] = 1;
    case 1:
        if (Sce_flag_test(0x2C) != 0 && Sce_flag_test(0x2D) == 0 &&
            Sce_flag_test(0x26) == 0 && Sce_flag_test(0x2E) == 0) {
            u32 x = ((s16)Player_pos >> 8) - D_80114F30.x;
            u32 z = ((s16)Player_pos_z >> 8) - D_80114F30.z;

            if (x < D_80114F30.width && z < D_80114F30.depth) {
                Sce_event_start(0x1C);
                Sce_flag_on(0x2E);
            }
        } else {
            event[4] = 0xFF;
        }
        break;
    case 2:
        break;
    }
}

