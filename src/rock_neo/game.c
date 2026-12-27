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
void func_800155A4(void) {
    GAME_WORK* gw;

    gw = &Game_work;

    *(s8*)0x1F800001 = 2; // vsyncs per pass of the main loop
    *(s32*)&gw->routine_0 = 0;
    while (1) {
        Game_main_tbl[gw->routine_0](gw);
        Obj_free_commit();
        func_80016BC0();
        func_80016BF4();
        func_80012E98(1);
    }
}

// https://decomp.me/scratch/OFeoF
extern u8 D_800C356C;

/* Game routine 0: clears the object pools and request fields, sets up a new game or restores the
   loaded save (bit 0 of x82), then goes to the stage load. */
void func_80015634(GAME_WORK* gw) {
    s32 load;
    s32 i;

    load = gw->x82 & 1;
    gw->x4 = 0;
    *(s32*)&gw->x8 = 0;
    gw->x68 = -1;
    gw->x6A = -1;
    gw->x6C = -1;
    gw->x81 = 0;
    gw->x83 = 0;
    D_800C356C = 0;
    func_8002E7A8(1);
    if (load == 0) {
        func_800664BC();
    } else {
        func_80065AA8();
    }
    func_8003BE40(load);
    Sce_flag_init(load);
    func_8003B278(load);
    func_8005DBB4(load);
    func_80067E6C(load);
    func_80063BA8();
    func_80019FB4();
    gw->routine_0 = 1;
    gw->x1 = 0;
    for (i = 15; i >= 0; i--) {
        ((s32*)((u8*)gw + 0x174))[i] = 0;
    }
    func_8006471C();
    Sce_flag_on(0x1FE);
    Sce_flag_on(0x38A);
    Sce_flag_on(0x3C7);
}

#ifndef ACCEPT_REORDERING_BULLSHIT
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/game", func_80015734);
#else
// clang-format on
/* Game routine 1: on a fresh start sets story flags (step 0), or waits for the sound fade (step 1);
   if the request's byte at 0x15 is 0 takes stage and area from it and places the player,
   then loads the stage. */
void func_80015734(GAME_WORK* gw) {
    _unkstruc_800C3558* request = &D_800C3558;

    switch (gw->x1) {
    case 0:
        Sce_flag_on(0x527);
        if (!((u8)gw->x82 & 1) && (gw->x54[7] == 0)) {
            Sce_flag_on(0x510);
            Sce_flag_on(0x522);
            Sce_flag_on(0x446);
            Sce_flag_on(0x448);
        }
        break;
    case 1:
        func_80016D64();
        break;
    }
    if (request->x15 == 0) {
        gw->stage_no = request->x16;
        gw->area_no = request->x17;
        gw->x52 = gw->x53;
        func_80015EE8(&Player_work, request, 1);
    }
    Sce_stage_load();
    gw->routine_0 = 2; // area enter
    gw->x1 = 1;
    gw->x82 = (u8)gw->x82 & 0xFE;
}
// clang-format off
#endif

#ifndef ACCEPT_REORDERING_BULLSHIT
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/game", func_80015840);
#else
/* Game routine 2: enters the area of the current stage and goes on to play. Step 0 first takes the area
   from the request and places the player (if its byte at 0x15 is 0), and waits for the sound fade. */
void func_80015840(GAME_WORK* gw) {
    _unkstruc_800C3558* request = &D_800C3558;

    switch (gw->x1) {
    case 0:
        if (request->x15 == 0) {
            gw->area_no = (s8)request->x17;
            gw->x52 = (s8)(u8)gw->x53;
            func_80015EE8(&Player_work, &D_800C3558, 1);
        }
        func_80016D64();
        /* fallthrough */
    case 1:
        func_80038648();
        Sce_area_enter();
        request->x14 = 0;
        gw->routine_0 = 3;
        gw->x1 = 0;
        return;
    }
}
// clang-format off
#endif

/* Game routine 3, play. Updates scene events and player talk, then by step: opens the area with its
   fade and music, runs frames, takes Start (sub screen), Select (a map) and stage requests, and
   handles area changes, in place (mode -1) or by fading out and loading. */
void func_800158F0(GAME_WORK* gw) {
    typedef struct { s16 x, y, z, pad; } Offset_800158F0;
    typedef struct { s32 x, y, z, pad; } Vec_800158F0;
    typedef struct {
        u8 pad0[8];
        u16 x, y, z;
        u8 padE[6];
        s8 mode;
        u8 step, stage, area, fadeIn, fadeOut;
    } Request_800158F0;
    extern s32 D_80098004[];
    extern s32 D_800A39F0[];
    extern s32 D_800A39F4;
    extern s32 D_800A39F8;
    extern Vec_800158F0 D_800A3A00;
    extern u8 D_800C0C24;
    extern u8 Scene_work;
    void func_80015DB4(void);
    void func_80016D0C(GAME_WORK*);
    void func_80016D38(GAME_WORK*);
    void func_80019C20();
    void func_80019D18();
    void Sce_event_update();
    void func_8002F420();
    void func_80039D38();
    void func_8003B140();
    void func_80063C30();
    Request_800158F0* request;
    PL_WORK* player;
    Offset_800158F0 offset;

    Sce_event_update();
    func_80063C30();
    request = (Request_800158F0*)&D_800C3558;
    player = &Player_work;
    switch (gw->x1) {
    case 0:
        if (D_80098A72 == 0) {
            if (request->fadeIn == 0xFF) {
                gw->x1 += 2;
            } else {
                func_80017C30(request->fadeIn);
                gw->x1++;
            }
            func_80015DB4();
            D_800A3A00 = *(Vec_800158F0*)D_800A39F0;
            func_80019D18();
        }
        break;
    case 1:
        func_80015DB4();
        func_80016D0C(gw);
        break;
    case 2:
        if (request->mode != 0) {
            if (request->mode == -1) {
                if (Scene_work == 0) {
                    offset.y = 0;
                    offset.x = request->x - *(u16*)((u8*)player + 0x14);
                    offset.z = request->z - *(u16*)((u8*)player + 0x18);
                    D_800A39F0[0] += offset.x;
                    D_800A39F4 += offset.y;
                    D_800A39F8 += offset.z;
                    func_80039D38(&offset);
                    Obj_work_flag_change(0x200, 0x80);
                    func_8002F420(0x1FE, &offset);
                } else {
                    func_8002F420(0x1FE, 0);
                }
                gw->area_no = request->area;
                gw->x52 = gw->x53;
                func_80015EE8(player, (_unkstruc_800C3558*)request, 0);
                Sce_area_enter();
                request->mode = 0;
            } else {
                gw->x1++;
                player->xBD |= 0x40;
            }
            /* 0x80098A58 is Moji_flag. The header's 8-byte array would be read through gp;
               the original loads its address, as sub_scrn.c does. */
        } else if (Scene_work == 0 && D_80098A72 == 0 && !(*(u32*)0x80098A58 & 0xF000000) &&
                   (s16)player->life >= 0 && (s8)player->xBD == 0 && player->x0[8] == 1) {
            if ((D_800C0C2A & 8) || D_800C0C24 == 0xFF) {
                *(s32*)&gw->routine_0 = 4;
                break;
            }
            if ((D_800C0C2A & 1) && (u8)gw->x83 == 0) {
                if (D_80098004[0] != 0) {
                    *(s32*)&gw->routine_0 = 7;
                    break;
                }
                if (gw->stage_no >= 3 && gw->stage_no != 0x1A) {
                    *(s32*)&gw->routine_0 = 8;
                    break;
                }
            }
        }
        func_80015DB4();
        if (gw->x81 != 0) {
            if (gw->x81 == 1) {
                *(s32*)&gw->routine_0 = 5;
            }
            if (gw->x81 == 2) {
                *(s32*)&gw->routine_0 = 6;
            }
            gw->x81 = 0;
        }
        break;
    case 3:
        func_80015DB4();
        func_80019C20();
        if (request->fadeOut == 0xFF) {
            gw->x1 += 2;
        } else {
            if (request->fadeOut < 0x10) {
                gw->x1++;
            } else {
                player->x110 = 0;
                player->x111 = 0;
                player->x0[6] |= 3;
                gw->x1 += 2;
            }
            func_80017C30(request->fadeOut);
        }
        break;
    case 4:
        func_80015DB4();
        func_80016D38(gw);
        break;
    case 5:
        func_80015DB4();
        request->mode++;
        gw->x1++;
        break;
    case 6:
        if (request->mode == 3) {
            if (gw->stage_no != request->stage) {
                gw->routine_0 = 1;
                gw->x1 = 1;
            } else {
                gw->routine_0 = 2;
                gw->x1 = 0;
            }
            func_8003B140();
            MojiTaskKill();
            Game_logo_kill(-1);
            func_80063BA8();
        } else {
            func_80015DB4();
        }
        break;
    case 7:
        func_80015DB4();
        gw->routine_0 = 9;
        gw->x1 = 0;
        break;
    }
}

extern u32 D_800A4D40[2][0x1000];

/* One frame of the world, with the stack in the scratchpad. In order: play time digits; updates of
   event works, players, player distances, status display, big actors, actors, shots, effects with
   id below 0x80, small objects; attacks against targets; player update and shadows; player shots;
   other effects; camera; hit spheres; collapsing blocks; dungeon minimap; floor, marks and ground;
   background layers; drawing passes; actor shadows. Last, links the world's ordering table into
   the front one. */
void func_80015DB4(void) {
    s32 length;

    func_800175D8();
    func_800679B8();
    func_80017478();
    func_8003C07C();
    Obj_player_dist_update();
    func_8005C2B8();
    func_80017094();
    func_80016FD4();
    func_80017210();
    func_800172F4();
    func_80017528();
    func_80051BE4();
    func_8003C2D8();
    func_80017154();
    func_800173B4();
    func_80038894();
    Hit_run();
    func_80037F60();
    func_8005DCB4();
    func_800238B4();
    func_80023144();
    func_80027678();
    func_800175FC();
    func_80028DE0();
    length = 0x1000; /* entries in one ordering table */
    addPrims((u8*)D_80098934 + 0x80, &D_800A4D40[*(u8*)0x1F800000][length - 1], D_800A4D40[*(u8*)0x1F800000]);
}

#include "stage_spawn_point.h"

/* Puts the player at a position and heading (current, previous and 16.16 copies). If `reset`,
   clears 0x74 and 0x75; if the player's byte at 8 is 3, also saves this place. */
unknown_t func_80015EE8(PL_WORK* pl, _unkstruc_800C3558* arg1, unknown_t reset) {
    SpawnPoint* sp = (SpawnPoint*)arg1;
    u8* p = (u8*)pl;

    *(s16*)(p + 0x14) = *(s16*)(p + 0x2C) = sp->x;
    *(s16*)(p + 0x16) = *(s16*)(p + 0x2E) = sp->y;
    *(s16*)(p + 0x18) = *(s16*)(p + 0x30) = sp->z;
    *(s32*)(p + 0x1C) = *(s32*)(p + 0x34) = sp->x << 16;
    *(s32*)(p + 0x20) = *(s32*)(p + 0x38) = sp->y << 16;
    *(s32*)(p + 0x24) = *(s32*)(p + 0x3C) = sp->z << 16;
    pl->x56 = *(u16*)(p + 0x5E) = sp->angle;
    if (reset != 0) {
        pl->x75 = 0;
        pl->x74 = 0;
    }
    if (p[8] == 3) {
        *(ShortVec4*)(p + 0x438) = *(ShortVec4*)(p + 0x14);
        *(LongVec4*)(p + 0x428) = *(LongVec4*)(p + 0x1C);
        *(ShortVec4*)(p + 0x440) = *(ShortVec4*)(p + 0x54);
    }
}

/* Game routine 4, the sub screen: stops drawing the old frame, fades, runs the sub screen until it
   reports done, reloads changed equipment and returns to play. */
void func_80015FE8(GAME_WORK* gw) {
    extern s32 D_80098810;
    extern s32 D_80098864;
    void Pl_equip_file_load();
    void func_8005EBE4();
    PL_WORK* player = &Player_work;

    switch (gw->x1) {
    case 0:
        if (*(u8*)0x1F800000 != 0) {
            D_80098810 = 1;
            D_80098864 = 1;
            MojiTaskKill();
            func_80063EF0();
            func_8001B2F0(0x10);
            func_8001B2F0(0x16);
            func_8001B2F0(0x17);
            func_80017C30(0);
            gw->x1++;
        }
        break;
    case 1:
        D_80098810 = 0;
        func_8005EBE4();
        func_8001D494(0, 1, 0);
        gw->x1++;
        break;
    case 2:
        *(u8*)&gw->x1 += ((s32 (*)(void))func_8005EC34)();
        break;
    case 3:
        D_80098810 = 1;
        D_80098864 = 0;
        Pl_equip_file_load();
        gw->x1++;
        break;
    case 4:
        if (Cd_read_sync2() == 0) {
            D_80098810 = 0;
            Sub_screen_sound_reinit(player);
            player->xBD &= 0xBF;
            MojiTaskKill();
            Game_logo_kill(-1);
            gw->routine_0 = 3;
            gw->x1 = 1;
        }
        break;
    }
}

/* Game routine 5: fades out, loads the SUPPORT program (one of two files, by stage and area) and
   runs its menu, then reloads and returns to play or to the area change the menu queued. */
void func_80016160(GAME_WORK* gw) {
    extern s32 D_80098810;
    void func_80015DB4(void);
    void func_80016434(s32);
    void func_80019D18();
    void Sound_fade_request();
    void Light_bake_fixed_model();
    void func_801D8130();
    s32 func_801D816C();
#define AREA_80016160 (*(u16*)&Game_work.stage_no)
    PL_WORK* player = &Player_work;
    s32 choice;

    switch (gw->x1) {
    case 0:
        player->xBD |= 0x40;
        if (Sound_fade_bits == 0) {
            if (AREA_80016160 == 0x603 || AREA_80016160 == 0xB13 || AREA_80016160 == 0x61B) {
                func_8001D7AC(0xCF);
            } else {
                func_8001D7AC(0xCE);
            }
            func_80017C30(0x17);
            Sound_fade_request(0x10);
            gw->x1++;
        }
        func_80015DB4();
        break;
    case 1:
        if (D_80098810 == 0) {
            func_80015DB4();
        } else {
            gw->x1++;
        }
        break;
    case 2:
        if (Sound_fade_bits == 0) {
            func_8001B33C();
            func_8001B314();
            MojiTaskKill();
            func_80063EF0();
            Cd_read_comb((AREA_80016160 == 0x603 || AREA_80016160 == 0xB13 || AREA_80016160 == 0x61B) ? 0xCF : 0xCE);
            gw->x1++;
        }
        break;
    case 3:
        if (Cd_read_sync2() == 0) {
            func_801D8130();
            Light_bake_fixed_model();
            gw->x1++;
        }
        break;
    case 4:
        if (D_80098A72 != 0) {
            break;
        }
        func_80017C30(1);
        gw->x1++;
    case 5:
        choice = func_801D816C();
        if (choice != 0) {
            if (choice > 0) {
                func_8001D7AC(0x17);
                func_80016434(choice);
                Sound_fade_request(0x10);
                func_80017C30(0x15);
                gw->x1++;
            } else {
                gw->x1 = 2;
            }
        }
        break;
    case 6:
        if (Sound_fade_bits == 0) {
            MojiTaskKill();
            Game_logo_kill(-1);
            Cd_read_comb(0x17);
            gw->x1++;
        }
        break;
    case 7:
        if (D_80098A72 == 0 && Cd_read_sync2() == 0) {
            player->xBD &= 0xBF;
            func_80038648();
            if (D_800C3558.x14 == 0) {
                func_80017C30(1);
                gw->routine_0 = 3;
                gw->x1 = 1;
                func_80019D18();
            } else {
                gw->routine_0 = 3;
                gw->x1 = 6;
            }
        }
        break;
    }
#undef AREA_80016160
}

extern s16 D_800C3560;
extern s16 D_800C3562;
extern s16 D_800C3564;
extern s16 D_800C356A;
extern u8 D_800C356C;
extern u8 D_800C356D;
extern u8 D_800C356E;
extern u8 D_800C3570;

/* For menu result 2 only: queues a change to stage 0x18, area 0, and records stage 0x1B, area 1 as
   the place to return to. */
void func_80016434(s32 result) {
    if (result == 2) {
        D_800C356C = 3;
        D_800C356E = 0x18;
        D_800C3562 = -1;
        D_800C3570 = 0xFF;
        Game_work.x78[1] = 0x1B;
        D_800C356F[0] = 0;
        D_800C3560 = 0;
        D_800C3564 = 0;
        D_800C356A = 0;
        D_800C356D = 0;
        Game_work.x78[2] = 1;
    }
}

s32 func_800665FC(s32);
void func_80015DB4(void);

/* Game routine 6: runs the memory card save menu over the running world until it is done. */
void func_800164B4(GAME_WORK* gw) {
    switch (gw->x1) { /* switch (not if/else) keeps the ==0 leg un-inverted */
    case 0:
        *(u8*)&gw->x1 += func_800665FC(1);
        break;
    case 1:
        gw->routine_0 = 3;
        gw->x1 = 2;
        break;
    }
    func_80015DB4();
}

#ifndef ACCEPT_REORDERING_BULLSHIT
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/game", func_80016528);
#else
// clang-format on
/* Game routine 7: the full-screen map of the area (offered where there is a minimap). Select or
   triangle leaves. */
void func_80016528(GAME_WORK* gw) {
    PL_WORK* player;

    player = &Player_work;

    switch (gw->x1) {
    case 0:
        func_8005DF3C();
        player->xBD |= 0x40;
        MojiTaskKill();
        func_80063EF0();
        func_80017C30(0);
        func_8001B2F0(0x10);
        func_8001B2F0(0x16);
        func_8001B2F0(0x17);
        gw->x1++;
        break;
    case 1:
        func_8005DF4C();
        if ((D_800C0C2A & 1) || (D_800C0C2A & 0x1000)) {
            Sub_screen_sound_reinit(player);
            player->xBD &= 0xBF;
            MojiTaskKill();
            Game_logo_kill(-1);
            gw->routine_0 = 3;
            gw->x1 = 1;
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
void func_8001663C(GAME_WORK* gw) {
    void Map_screen_init();
    s32 Map_screen_task();
    PL_WORK* player = &Player_work;

    switch (gw->x1) {
    case 0:
        player->xBD |= 0x40;
        MojiTaskKill();
        func_80063EF0();
        func_80017C30(0);
        func_8001B2F0(0x10);
        func_8001B2F0(0x16);
        func_8001B2F0(0x17);
        Cd_read_comb(gw->x52 < 9 ? MAP_A1_BIN : MAP_B1_BIN);
        gw->x1++;
        break;
    case 1:
        if (Cd_read_sync2() == 0) {
            Map_screen_init();
            gw->x1++;
        }
        break;
    case 2:
        if (Map_screen_task() != 0) {
            player->xBD &= 0xBF;
            MojiTaskKill();
            Game_logo_kill(-1);
            gw->x1++;
        }
        break;
    case 3:
        Cd_read_comb(EXIT_MAP_BIN);
        gw->x1++;
        break;
    case 4:
        if (Cd_read_sync2() == 0) {
            Sub_screen_sound_reinit(player);
            gw->routine_0 = 3;
            gw->x1 = 1;
        }
        break;
    }
}

/* Game routine 9, game over (func_80041AB0, the player's dead state, selects it): closes black bars over
   the running world, shows the game-over picture until Start or the music ends, then starts the title task. */
void func_80016798(GAME_WORK* gw) {
    void func_80015DB4(void);
    void func_80016D0C(GAME_WORK*);
    void func_80016DAC(void);
    void func_80016E90(void);
    s32 func_8001A0A8();
    void func_8001D7E4();
    void Sound_fade_request();

    switch (gw->x1) {
    case 0:
        *(s8*)0x1F800001 = 4;
        func_80015DB4();
        func_8001D7AC(0x19);
        func_80017C30(0xB);
        gw->x8 = 0x78;
        gw->x1++;
        break;
    case 1:
        func_80015DB4();
        func_80016E90();
        gw->x8 -= 2;
        if (gw->x8 < 0) {
            gw->x8 = 0;
        }
        if (D_80098A72 == 0 && Sound_fade_bits == 0) {
            gw->x1++;
        }
        break;
    case 2:
        *(s8*)0x1F800001 = 2;
        D_80098A70 = 0;
        MojiTaskKill();
        func_80063BA8();
        func_80063EF0();
        func_8001D494(0, 1, 0);
        func_8001B33C();
        func_8001B314();
        Cd_read_comb(0x19);
        func_8001D7E4();
        *(s16*)((u8*)gw + 6) = 0x96;
        gw->x1++;
        /* The original sets up only the first argument here. */
        ((void (*)())Sound_call)(0x41);
        func_80017C30(2);
        break;
    case 3:
        func_80016DAC();
        func_80016D0C(gw);
        break;
    case 4:
        func_80016DAC();
        if ((D_800C0C2A & 8) || func_8001A0A8(0) == 0) {
            gw->x1++;
            Sound_fade_request(0x10);
            func_80017C30(0xA);
        }
        break;
    case 5:
        func_80016DAC();
        if (D_80098A72 == 0 && Sound_fade_bits == 0) {
            gw->x1++;
        }
        break;
    case 6:
        Sce_flag_off(0x1FE);
        Code800133D8_work.x0 = 1;
        func_80012F78(func_80013420);
        break;
    }
}

/* Game routine 10, the other game over: the same as routine 9 but the world fades to white (screen
   effect 0xF) where that one fades to black (0xB). Stage code selects it after a message: found in
   func_80117830 of ST0B and func_80114F00 of ST17. */
void func_800169AC(GAME_WORK* gw) {
    void func_80015DB4(void);
    void func_80016D0C(GAME_WORK*);
    void func_80016DAC(void);
    void func_80016E90(void);
    s32 func_8001A0A8();
    void func_8001D7E4();
    void Sound_fade_request();

    switch (gw->x1) {
    case 0:
        *(s8*)0x1F800001 = 4;
        func_80015DB4();
        func_8001D7AC(0x19);
        func_80017C30(0xf);
        gw->x8 = 0x78;
        gw->x1++;
        break;
    case 1:
        func_80015DB4();
        func_80016E90();
        gw->x8 -= 2;
        if (gw->x8 < 0) {
            gw->x8 = 0;
        }
        if (D_80098A72 == 0 && Sound_fade_bits == 0) {
            gw->x1++;
        }
        break;
    case 2:
        *(s8*)0x1F800001 = 2;
        D_80098A70 = 0;
        MojiTaskKill();
        func_80063BA8();
        func_80063EF0();
        func_8001D494(0, 1, 0);
        func_8001B33C();
        func_8001B314();
        Cd_read_comb(0x19);
        func_8001D7E4();
        *(s16*)((u8*)gw + 6) = 0x96;
        gw->x1++;
        /* The original sets up only the first argument here. */
        ((void (*)())Sound_call)(0x41);
        func_80017C30(2);
        break;
    case 3:
        func_80016DAC();
        func_80016D0C(gw);
        break;
    case 4:
        func_80016DAC();
        if ((D_800C0C2A & 8) || func_8001A0A8(0) == 0) {
            gw->x1++;
            Sound_fade_request(0x10);
            func_80017C30(0xA);
        }
        break;
    case 5:
        func_80016DAC();
        if (D_80098A72 == 0 && Sound_fade_bits == 0) {
            gw->x1++;
        }
        break;
    case 6:
        Sce_flag_off(0x1FE);
        Code800133D8_work.x0 = 1;
        func_80012F78(func_80013420);
        break;
    }
}

// clang-format on
/* Counts play time, one tick per frame of the game task; stops just short of 100 hours at 30 a
   second. */
void func_80016BC0(void) {
    if (++Game_work.time > 10799999u)
        Game_work.time = 10799999u;
}

// clang-format on
/* Soft reset: Start and Select held for about two seconds return to the title task. Not during the
   early routines, the save routine or an open card menu. */
void func_80016BF4(void) {
    if (Game_work.routine_0 >= 3 && Game_work.routine_0 != 6 && !D_80098910[0]) {
        if ((D_800C0C26 & 9) == 9) {
            if (Game_work.xA++ >= 61) {
                *(s8*)0x1F800001 = 2;
                MojiTaskKill();
                func_80063BA8();
                func_80063EF0();
                func_800665E8();
                func_8001B314();
                func_8001B33C();
                func_8001D494(0, 1, 0);
                D_80098A70 = 0;
                func_80017C30(8);
                Sce_flag_off(0x1FEu);
                Code800133D8_work.x0 = 1;
                func_80012F78(func_80013420);
            }
        } else {
            Game_work.xA = 0;
        }
    }
}

// clang-format on
/* Goes to the next step once no screen fade is running. */
void func_80016D0C(GAME_WORK* gw) {
    if (D_80098A72 == 0) {
        gw->x1++;
    }
}

/* Same code as func_80016D0C: next step once no screen fade is running. */
void func_80016D38(GAME_WORK* gw) {
    if (D_80098A72 == 0) {
        gw->x1++;
    }
}

// clang-format on
/* Sleeps until no sound fade is pending, then keys off the upper sound voices (mask 0xFF8000). */
s32 func_80016D64(void) {
    while (Sound_fade_bits)
        func_80012E98(1);
    return func_8001B314();
}

/* Draws the game-over picture: a 256x128 image centred on the screen. */
void func_80016DAC(void) {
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
    AddPrim(&D_80098934->x70[2], prim);
}

/* Draws two black bars from the top and bottom edges; Game_work.x8 is the half height of the gap
   left between them. */
void func_80016E90(void) {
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
    bar->unk12 = 120 - gw->x8;
    bar->unk14 = 320;
    bar->unk16 = 120 - gw->x8;
    bar->unk4 = 0;
    bar->unk5 = 0;
    bar->unk6 = 0;
    bar->code &= 0xFD;
    AddPrim(&D_80098934->x70[1], bar++);
    bar->tag[3] = 5;
    bar->code = 40;
    bar->unk8 = 0;
    bar->unkA = gw->x8 + 119;
    bar->unkC = 320;
    bar->unkE = gw->x8 + 119;
    bar->unk10 = 0;
    bar->unk12 = 240;
    bar->unk14 = 320;
    bar->unk16 = 240;
    bar->unk4 = 0;
    bar->unk5 = 0;
    bar->unk6 = 0;
    bar->code = bar->code & 0xFD;
    AddPrim(&D_80098934->x70[1], bar++);
    (*(UNK_PRIM_1** )0x1F800070) = bar;
}
