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

void func_800155A4(void) {
    GAME_WORK* gp;

    gp = &Game_work;

    *(s8*)0x1F800001 = 2; // TODO: make variable mapped to this address
    *(s32*)&gp->routine_0 = 0;
    while (1) {
        Game_main_tbl[gp->routine_0](gp);
        Obj_free_commit();
        func_80016BC0();
        func_80016BF4();
        func_80012E98(1);
    }
}

// https://decomp.me/scratch/OFeoF
extern u8 D_800C356C;

/* Resets the game work and the subsystems for a new scene. */
void func_80015634(GAME_WORK* gw) {
    s32 flag;
    s32 i;

    flag = gw->x82 & 1;
    gw->x4 = 0;
    *(s32*)&gw->x8 = 0;
    gw->x68 = -1;
    gw->x6A = -1;
    gw->x6C = -1;
    gw->x81 = 0;
    gw->x83 = 0;
    D_800C356C = 0;
    func_8002E7A8(1);
    if (flag == 0) {
        func_800664BC();
    } else {
        func_80065AA8();
    }
    func_8003BE40(flag);
    Sce_flag_init(flag);
    func_8003B278(flag);
    func_8005DBB4(flag);
    func_80067E6C(flag);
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
void func_80015734(GAME_WORK* gw) {
    _unkstruc_800C3558* temp_v1 = &D_800C3558;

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
    if (temp_v1->x15 == 0) {
        gw->stage_no = temp_v1->x16;
        gw->area_no = temp_v1->x17;
        gw->x52 = gw->x53;
        func_80015EE8(&Player_work, temp_v1, 1);
    }
    Sce_stage_load();
    gw->routine_0 = 2; // queue up next routine
    gw->x1 = 1;
    gw->x82 = (u8)gw->x82 & 0xFE;
}
// clang-format off
#endif

#ifndef ACCEPT_REORDERING_BULLSHIT
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/game", func_80015840);
#else
void func_80015840(GAME_WORK* arg0) {
    _unkstruc_800C3558* temp_v1 = &D_800C3558;

    switch (arg0->x1) { /* irregular */
    case 0:
        if (temp_v1->x15 == 0) {
            arg0->area_no = (s8)temp_v1->x17;
            arg0->x52 = (s8)(u8)arg0->x53;
            func_80015EE8(&Player_work, &D_800C3558, 1);
        }
        func_80016D64();
        /* fallthrough */
    case 1:
        func_80038648();
        Sce_area_enter();
        temp_v1->x14 = 0;
        arg0->routine_0 = 3;
        arg0->x1 = 0;
        return;
    }
}
// clang-format off
#endif

/* Runs one frame of play: scene changes, menu keys, area moves and requested exits. */
void func_800158F0(GAME_WORK* gw) {
    typedef struct { s16 x, y, z, pad; } Offset_800158F0;
    typedef struct { s32 x, y, z, pad; } Vec_800158F0;
    typedef struct {
        u8 pad0[8];
        u16 x, y, z;
        u8 padE[6];
        s8 state;
        u8 x15, stage, area, songOut, songIn;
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
            if (request->songOut == 0xFF) {
                gw->x1 += 2;
            } else {
                func_80017C30(request->songOut);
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
        if (request->state != 0) {
            if (request->state == -1) {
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
                request->state = 0;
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
        if (request->songIn == 0xFF) {
            gw->x1 += 2;
        } else {
            if (request->songIn < 0x10) {
                gw->x1++;
            } else {
                player->x110 = 0;
                player->x111 = 0;
                player->x0[6] |= 3;
                gw->x1 += 2;
            }
            func_80017C30(request->songIn);
        }
        break;
    case 4:
        func_80015DB4();
        func_80016D38(gw);
        break;
    case 5:
        func_80015DB4();
        request->state++;
        gw->x1++;
        break;
    case 6:
        if (request->state == 3) {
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

/* Runs one frame of stage processing and links the queued primitives into the ordering table. */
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

/* Places the player at a spawn point and, in state 3, saves the position. */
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

/* Opens and closes the sub screen: silences play, waits for the screen, then restores it. */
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

/* Plays the game-over sequence: loads its screen, takes the choice and restarts play. */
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

void func_80016434(s32 arg0) {
    if (arg0 == 2) {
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

void func_800164B4(GAME_WORK* g) {
    switch (g->x1) { /* switch (not if/else) keeps the ==0 leg un-inverted */
    case 0:
        *(u8*)&g->x1 += func_800665FC(1);
        break;
    case 1:
        g->routine_0 = 3;
        g->x1 = 2;
        break;
    }
    func_80015DB4();
}

#ifndef ACCEPT_REORDERING_BULLSHIT
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/game", func_80016528);
#else
// clang-format on
void func_80016528(GAME_WORK* arg0) {
    PL_WORK* pp;

    pp = &Player_work;

    switch (arg0->x1) { /* irregular */
    case 0:
        func_8005DF3C();
        pp->xBD |= 0x40;
        MojiTaskKill();
        func_80063EF0();
        func_80017C30(0);
        func_8001B2F0(0x10);
        func_8001B2F0(0x16);
        func_8001B2F0(0x17);
        arg0->x1++;
        break;
    case 1:
        func_8005DF4C();
        if ((D_800C0C2A & 1) || (D_800C0C2A & 0x1000)) {
            Sub_screen_sound_reinit(pp);
            pp->xBD &= 0xBF;
            MojiTaskKill();
            Game_logo_kill(-1);
            arg0->routine_0 = 3;
            arg0->x1 = 1;
        }
        break;
    }
    return;
}

// clang-format off
#endif

/* Runs the map screen: loads it, waits for the player to leave, then restores play. */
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

/* Runs the closing wipe, shows the game-over picture, then returns to the title. */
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

/* Runs the closing wipe, shows the game-over picture, then returns to the title. */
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
void func_80016BC0(void) {
    if (++Game_work.time > 10799999u)
        Game_work.time = 10799999u;
}

// clang-format on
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
void func_80016D0C(GAME_WORK* arg0) {
    if (D_80098A72 == 0) {
        arg0->x1++;
    }
}

void func_80016D38(GAME_WORK* arg0) { // lol, duplicate function
    if (D_80098A72 == 0) {
        arg0->x1++;
    }
}

// clang-format on
s32 func_80016D64(void) {
    while (Sound_fade_bits)
        func_80012E98(1);
    return func_8001B314();
}

void func_80016DAC(void) {
    POLY_FT4* v0;

    v0 = PRIM_PTR_INC(POLY_FT4); // not sure if POLY_FT4
    v0->tag[3] = 9;
    v0->code = 44;
    v0->tpage = GetTPage(0, 0, 320, 256);
    v0->clut = GetClut(0, 496);
    v0->x0 = 32;
    v0->y0 = 56;
    v0->x1 = 287;
    v0->y1 = 56;
    v0->x2 = 32;
    v0->y2 = 184;
    v0->x3 = 287;
    v0->y3 = 184;
    v0->u0 = 0;
    v0->v0 = 0;
    v0->u1 = 255;
    v0->v1 = 0;
    v0->u2 = 0;
    v0->v2 = 0x80;
    v0->u3 = -1;
    v0->v3 = 0x80;
    v0->r0 = 0x80;
    v0->g0 = 0x80;
    v0->b0 = 0x80;
    AddPrim(&D_80098934->x70[2], v0);
}

void func_80016E90(void) {
    GAME_WORK* gp;
    UNK_PRIM_1* temp_s0;
    UNK_PRIM_1* temp_s0_2;
    gp = &Game_work;

    temp_s0 = PRIM_PTR(UNK_PRIM_1);
    temp_s0->tag[3] = 5;
    temp_s0->code = 40;
    temp_s0->unk8 = 0;
    temp_s0->unkA = 0;
    temp_s0->unkC = 320;
    temp_s0->unkE = 0;
    temp_s0->unk10 = 0;
    temp_s0->unk12 = 120 - gp->x8;
    temp_s0->unk14 = 320;
    temp_s0->unk16 = 120 - gp->x8;
    temp_s0->unk4 = 0;
    temp_s0->unk5 = 0;
    temp_s0->unk6 = 0;
    temp_s0->code &= 0xFD;
    AddPrim(&D_80098934->x70[1], temp_s0++);
    temp_s0->tag[3] = 5;
    temp_s0->code = 40;
    temp_s0->unk8 = 0;
    temp_s0->unkA = gp->x8 + 119;
    temp_s0->unkC = 320;
    temp_s0->unkE = gp->x8 + 119;
    temp_s0->unk10 = 0;
    temp_s0->unk12 = 240;
    temp_s0->unk14 = 320;
    temp_s0->unk16 = 240;
    temp_s0->unk4 = 0;
    temp_s0->unk5 = 0;
    temp_s0->unk6 = 0;
    temp_s0->code = temp_s0->code & 0xFD;
    AddPrim(&D_80098934->x70[1], temp_s0++);
    (*(UNK_PRIM_1** )0x1F800070) = temp_s0;
}
