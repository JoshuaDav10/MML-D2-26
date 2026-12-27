#include "auto_draft.h"
#define ACCEPT_REORDERING_BULLSHIT
#include "common.h"

#include "rock_neo/cd.h"
#include "rock_neo/game.h"
#include "rock_neo/joy.h"
#include "rock_neo/moji.h"
#include "rock_neo/obj.h"
#include "rock_neo/player.h"
#include "rock_neo/sce.h"
#include "rock_neo/sound.h"
#include "rock_neo/sub_scrn.h"

/* --- decls: parallel grind wave 2, 2026-07-26 --- */
extern u8 D_8008DAF4[];

void func_8005EC34(void) {
    Sub_screen_back_ground_set();
    D_8008DBB0[D_800A38F0.routine_0](&D_800A38F0);
}

s32 func_8005EC80(s32* arg0) {
    MojiTaskKill();
    MojiTaskExec(0, D_8008CB94, -1);
    func_80063FC0(0, 0x20006); // sus second parameter, looks like an enum
    Sub_screen_basic_param_set();
    *arg0 = 1;
    return 0;
}

// clang-format off

 // https://decomp.me/scratch/2QuPj
/* Picks the development sub-screen that follows from the message choice or the pressed buttons. */
s32 func_8005ECE0(s32 *next) {
    extern struct { u32 unused; u32 flag; } D_80098A54;

    Sub_screen_basic_param_set();
    if (D_80098A54.flag & 0x40000000) {
        switch (D_80098A54.flag & 0xFF) {
        case 0:
            *next = 2;
            break;
        case 1:
            *next = 3;
            break;
        case 2:
            *next = 4;
            break;
        case 3:
            *next = 5;
            break;
        case 4:
            *next = 6;
            break;
        case 5:
            *next = 8;
            break;
        }
    } else if (Pad_pressed & 1) {
        *next = 7;
    } else if (Pad_pressed & 8) {
        *next = 8;
    }
    return 0;
}

/* Moji_flag, the second word here. The header's 8-byte array would be read through gp,
   and its plain address would be kept in a register across the two writes. */
#define MOJI_FLAG_8005ED9C D_80098A54.flag
#define TEXT_8005ED9C(slot, line) MojiTaskExec(slot, 0x801F2000, line)
/* Development screen: picks an upgrade or refill, asks to pay, then applies it. */
s32 func_8005ED9C(SUB_SCREEN_WORK *subp) {
    s32 Sub_screen_cancel_check(void);
    void Weapon_ammo_refill(void);
    s32 Weapon_ammo_max_get(PL_WORK *, s32);
    s32 func_8005D95C();
    void func_8005D9C4(void);
    void func_8005EBA4(s16);
    void func_8005EBB4(s16);
    extern u8 D_8008D7E8[][5][4];
    extern u16 D_8008DB08[];
    extern struct { u32 unused; u32 flag; } D_80098A54;
    PL_WORK *pl = &Player_work;
    u32 flags;
    s32 weapon;

    switch (subp->routine_1) {
    case 0:
        MojiTaskKill();
        Game_logo_kill(-1);
        Cd_read_comb((CD_COMB)0xCC);
        subp->routine_1++;
        break;
    case 1:
        if (Cd_read_sync2() != 0) {
            break;
        }
        Cd_file_seek(0x16);
        TEXT_8005ED9C(1, 0x14);
        subp->routine_1++;
        break;
    case 2:
        if (MOJI_FLAG_8005ED9C & 0x40000000) {
            subp->x4[0] = *(u8 *)0x80098B30;
            if (subp->x4[0] != 0xFF) {
                Sound_call(0x82, 1, 0);
                MOJI_FLAG_8005ED9C = MOJI_FLAG_8005ED9C | 0x4000;
                subp->routine_1++;
            } else {
                Sound_call(0x83, 1, 0);
            }
        } else if (Sub_screen_cancel_check()) {
            subp->routine_1 += 5;
        } else {
            Sub_screen_shift_check(subp);
        }
        break;
    case 3:
        switch (subp->x4[0]) {
        case 0x40:
            if (func_8005D95C() == 0) {
                TEXT_8005ED9C(0, 0x58);
                subp->routine_1 += 2;
            } else {
                TEXT_8005ED9C(0, 0x50);
                subp->routine_1++;
            }
            break;
        case 0x41:
            weapon = *(s8 *)&pl->x172[0];
            if (D_8008D7E8[D_8008DB08[weapon]][1][pl->weapon_data[weapon].bullet_level] == 0xFF) {
                TEXT_8005ED9C(0, 0x3B);
                subp->routine_1 += 2;
            } else if (Weapon_ammo_max_get(pl, weapon) == *(s16 *)&pl->weapon_data[weapon].unk[2]) {
                TEXT_8005ED9C(0, 0x3A);
                subp->routine_1 += 2;
            } else {
                TEXT_8005ED9C(0, 0x52);
                subp->routine_1++;
            }
            break;
        case 0x42:
            TEXT_8005ED9C(0, 0x54);
            subp->routine_1++;
            break;
        case 0x43:
            TEXT_8005ED9C(0, 0x56);
            subp->routine_1++;
            break;
        default:
            if (subp->x4[0] < 0x58) {
                TEXT_8005ED9C(0, 0x5A);
            } else {
                TEXT_8005ED9C(0, 0x5B);
            }
            subp->routine_1 += 2;
            break;
        }
        break;
    case 4:
        flags = MOJI_FLAG_8005ED9C;
        if (flags & 0x40000000) {
            if ((flags & 0xFF) == 0) {
                switch (subp->x4[0]) {
                case 0x40:
                    TEXT_8005ED9C(0, 0x51);
                    func_8005D9C4();
                    *(u16 *)&subp->xC[0] = 0x540;
                    break;
                case 0x41:
                    TEXT_8005ED9C(0, 0x53);
                    Weapon_ammo_refill();
                    *(u16 *)&subp->xC[0] = 0x541;
                    break;
                case 0x42:
                    TEXT_8005ED9C(0, 0x55);
                    func_8005EBB4(0x708);
                    *(u16 *)&subp->xC[0] = 0x542;
                    break;
                case 0x43:
                    TEXT_8005ED9C(0, 0x57);
                    func_8005EBA4(0x384);
                    *(u16 *)&subp->xC[0] = 0x543;
                    break;
                }
                subp->routine_1 += 2;
            } else {
                subp->routine_1++;
            }
        }
        break;
    case 5:
    case 6:
        if (MOJI_FLAG_8005ED9C & 0x8000000) {
            break;
        }
        if (subp->routine_1 == 6) {
            Sce_flag_off(*(u16 *)&subp->xC[0]);
        }
        MOJI_FLAG_8005ED9C = MOJI_FLAG_8005ED9C & ~0x4000;
        subp->routine_1 = 2;
        break;
    case 7:
        if (Cd_read_sync2() == 0) {
            *(s32 *)subp = 0;
        }
        break;
    }
    return 0;
}
#undef MOJI_FLAG_8005ED9C
#undef TEXT_8005ED9C

/* Item screen: loads its data, waits for a choice, then runs that item's step. */
s32 func_8005F210(SUB_SCREEN_WORK *subp) {
    s32 Sub_screen_cancel_check(void);
    void func_8005F3D0(SUB_SCREEN_WORK *);
    void func_8005F608(SUB_SCREEN_WORK *);
    void func_8005FAE4(SUB_SCREEN_WORK *);
    void func_8005FBB4(SUB_SCREEN_WORK *);
    void func_8005FFBC(SUB_SCREEN_WORK *);

    switch (subp->routine_1) {
    case 0:
        MojiTaskKill();
        Game_logo_kill(-1);
        Cd_read_comb((CD_COMB)0xCC);
        subp->routine_1++;
        break;
    case 1:
        if (Cd_read_sync2() != 0) {
            break;
        }
        Cd_file_seek(0x16);
        MojiTaskExec(1, 0x801F2000, 0x19);
        func_80063FC0(0, 0x20002);
        subp->routine_1++;
        break;
    case 2:
        if ((*(u32 *)0x80098A58) & 0x40000000) {
            subp->routine_1++;
            subp->x4[0] = *(u8 *)0x80098B2E;
        } else {
            if (Sub_screen_cancel_check()) {
                *(s32 *)subp = 0;
            } else {
                Sub_screen_shift_check(subp);
            }
            break;
        }
    case 3:
        switch (subp->x4[0]) {
        case 0:
            func_8005F3D0(subp);
            break;
        case 1:
        case 2:
        case 3:
        case 4:
            func_8005F608(subp);
            break;
        case 5:
            subp->x4[1] = 0x45;
            func_8005FAE4(subp);
            break;
        case 6:
        case 7:
        case 8:
            subp->x4[1] = 0x46;
            func_8005FAE4(subp);
            break;
        case 9:
        case 10:
        case 11:
        case 13:
            subp->x4[1] = 0x47;
            func_8005FAE4(subp);
            break;
        case 12:
            func_8005FBB4(subp);
            break;
        case 14:
        case 15:
        case 16:
        case 17:
            func_8005FFBC(subp);
            break;
        }
        break;
    }
    return 0;
}

#define PL_LIFE_MAX_8005F3D0 (*(s16 *)&Player_work.x76[0xB0 - 0x76])
/* Item-use step: refills life from the stored energy (Game_work.x7C, 16 life points each). */
void func_8005F3D0(SUB_SCREEN_WORK *subp) {
    switch (((s8 *)subp)[2]) {
    case 0:
        if (!Sce_flag_test(0x524)) {
            Sound_call(0x83, 1, 0);
            ((s8 *)subp)[2] += 2;
        } else if ((s16)Player_work.life == PL_LIFE_MAX_8005F3D0) {
            Sound_call(0x82, 1, 0);
            MojiTaskExec(0, 0x801F2000, 0x40);
            ((s8 *)subp)[2] += 2;
        } else if (Game_work.x7C == 0) {
            Sound_call(0x82, 1, 0);
            MojiTaskExec(0, 0x801F2000, 0x41);
            ((s8 *)subp)[2] += 2;
        } else {
            MojiTaskExec(0, 0x801F2000, 0x42);
            ((s8 *)subp)[2]++;
        }
        break;
    case 1:
        if ((*(u32 *)0x80098A58) & 0x40000000) {
            if (((*(u32 *)0x80098A58) & 0xFF) == 0) {
                PL_WORK *player = &Player_work;
                GAME_WORK *game = &Game_work;

                if (game->x7C < ((*(s16 *)&player->x76[0xB0 - 0x76]) - (player->life & 0xF0)) >> 4) {
                    MojiTaskExec(0, 0x801F2000, 0x44);
                    player->life = (player->life & 0xF0) + game->x7C * 16;
                    game->x7C = 0;
                } else {
                    MojiTaskExec(0, 0x801F2000, 0x43);
                    game->x7C -= ((*(s16 *)&player->x76[0xB0 - 0x76]) - (player->life & 0xF0)) >> 4;
                    player->life = (*(s16 *)&player->x76[0xB0 - 0x76]);
                }
            }
            ((s8 *)subp)[2]++;
        }
        break;
    case 2:
        if (!((*(u32 *)0x80098A58) & MOJI_TASK0_ON)) {
            ((s8 *)subp)[1] = 2;
            ((s8 *)subp)[2] = 0;
        }
        break;
    }
}
#undef PL_LIFE_MAX_8005F3D0

#define PL_X16A_8005F608 (*(s8 *)&Player_work.x142[0x16A - 0x142])
#define PL_X16C_8005F608 (*(s8 *)&Player_work.x16C[0])
/* Item-use step: asks about one of four switchable items, then toggles it when chosen. */
void func_8005F608(SUB_SCREEN_WORK *subp) {
    switch (((s8 *)subp)[2]) {
    case 0:
        if (Sce_flag_test(D_8008DAF4[((u8 *)subp)[4]] + 0x520)) {
            switch (((u8 *)subp)[4]) {
            case 1:
                if (PL_X16A_8005F608) {
                    MojiTaskExec(0, 0x801F2000, 0x33);
                } else {
                    MojiTaskExec(0, 0x801F2000, 0x32);
                }
                break;
            case 2:
                if (Player_work.x16B & 2) {
                    MojiTaskExec(0, 0x801F2000, 0x39);
                } else {
                    MojiTaskExec(0, 0x801F2000, 0x38);
                }
                break;
            case 3:
                if (Player_work.x16B & 1) {
                    MojiTaskExec(0, 0x801F2000, 0x35);
                } else {
                    MojiTaskExec(0, 0x801F2000, 0x34);
                }
                break;
            case 4:
                if (PL_X16C_8005F608) {
                    MojiTaskExec(0, 0x801F2000, 0x49);
                } else {
                    MojiTaskExec(0, 0x801F2000, 0x48);
                }
                break;
            }
            ((s8 *)subp)[2]++;
        } else {
            Sound_call(0x83, 1, 0);
            ((s8 *)subp)[2] += 2;
        }
        break;
    case 1:
        if ((*(u32 *)0x80098A58) & 0x40000000) {
            if (((*(u32 *)0x80098A58) & 0xFF) == 0) {
                switch (((u8 *)subp)[4]) {
                case 1:
                    if (PL_X16A_8005F608) {
                        MojiTaskExec(0, 0x801F2000, 0x3D);
                    } else {
                        MojiTaskExec(0, 0x801F2000, 0x3C);
                    }
                    PL_X16A_8005F608 ^= 1;
                    break;
                case 2:
                    if (Player_work.x16B & 2) {
                        MojiTaskExec(0, 0x801F2000, 0x3F);
                    } else {
                        MojiTaskExec(0, 0x801F2000, 0x3E);
                    }
                    Player_work.x16B ^= 2;
                    break;
                case 3:
                    if (Player_work.x16B & 1) {
                        MojiTaskExec(0, 0x801F2000, 0x37);
                    } else {
                        MojiTaskExec(0, 0x801F2000, 0x36);
                    }
                    Player_work.x16B ^= 1;
                    break;
                case 4:
                    if (PL_X16C_8005F608) {
                        MojiTaskExec(0, 0x801F2000, 0x4B);
                        PL_X16C_8005F608 = 0;
                    } else {
                        MojiTaskExec(0, 0x801F2000, 0x4A);
                        PL_X16C_8005F608 = Sce_flag_test(0x53A) + Sce_flag_test(0x53B) + Sce_flag_test(0x53C);
                    }
                    break;
                }
            }
            ((s8 *)subp)[2]++;
        }
        break;
    case 2:
        if (!((*(u32 *)0x80098A58) & MOJI_TASK0_ON)) {
            ((s8 *)subp)[1] = 2;
            ((s8 *)subp)[2] = 0;
        }
        break;
    }
}
#undef PL_X16A_8005F608
#undef PL_X16C_8005F608

/* Item-use step: shows one of two messages alternately once the item is owned. */
void func_8005F9E8(SUB_SCREEN_WORK *subp) {
    switch (((s8 *)subp)[2]) {
    case 0:
        if (Sce_flag_test(D_8008DAF4[((u8 *)subp)[4]] + 0x520)) {
            if (Player_work.x16B & 2) {
                MojiTaskExec(0, 0x801F2000, 0x3F);
            } else {
                MojiTaskExec(0, 0x801F2000, 0x3E);
            }
            Player_work.x16B ^= 2;
        } else {
            Sound_call(0x83, 1, 0);
        }
        ((s8 *)subp)[2]++;
        break;
    case 1:
        if (!((*(u32 *)0x80098A58) & MOJI_TASK0_ON)) {
            ((s8 *)subp)[1] = 2;
            ((s8 *)subp)[2] = 0;
        }
        break;
    }
}

void func_8005FAE4(SUB_SCREEN_WORK* subp) {
    switch (((s8*)subp)[2]) {
    case 0:
        if (Sce_flag_test(D_8008DAF4[((u8*)subp)[4]] + 0x520)) {
            Sound_call(SE_DECISION, 1, 0);
            MojiTaskExec(0, 0x801F2000, ((u8*)subp)[5]);
        } else {
            Sound_call(SE_CANCEL, 1, 0);
        }
        ((s8*)subp)[2]++;
        break;
    case 1:
        if (!((*(u32*)0x80098A58) & MOJI_TASK0_ON)) {
            ((s8*)subp)[1] = 2;
            ((s8*)subp)[2] = 0;
        }
        break;
    }
}

/* Item-use step: leaves the area by the exit item, or says why it cannot. */
void func_8005FBB4(SUB_SCREEN_WORK *subp) {
    s32 func_8005FDE4(GAME_WORK *);
    void Map_state_save(void);
    void Sound_fade_request(u8);
    void Sound_area_music_leave(void);
    extern s32 Sound_flags;
    GAME_WORK *game = &Game_work;

    switch (((s8 *)subp)[2]) {
    case 0:
        if (Sce_flag_test(D_8008DAF4[((u8 *)subp)[4]] + 0x520)) {
            Sound_call(0x82, 1, 0);
            MojiTaskExec(0, 0x801F2000, 0x4C);
            ((s8 *)subp)[2]++;
        } else {
            Sound_call(0x83, 1, 0);
            ((s8 *)subp)[1] = 2;
            ((s8 *)subp)[2] = 0;
        }
        break;
    case 1:
        switch (func_8005FDE4(game)) {
        case 0:
            MojiTaskExec(0, 0x801F2000, 0x4D);
            ((s8 *)subp)[2] += 2;
            break;
        case 1:
            MojiTaskExec(0, 0x801F2000, 0x4E);
            ((s8 *)subp)[2]++;
            break;
        case 2:
            MojiTaskExec(0, 0x801F2000, 0x4F);
            ((s8 *)subp)[2]++;
            break;
        }
        break;
    case 2:
        if (!((*(u32 *)0x80098A58) & MOJI_TASK0_ON)) {
            ((s8 *)subp)[1] = 2;
            ((s8 *)subp)[2] = 0;
        }
        break;
    case 3:
        if (!((*(u32 *)0x80098A58) & MOJI_TASK0_ON)) {
            Map_state_save();
            game->stage_no = game->x78[1];
            game->area_no = game->x78[2];
            Screen_fade_start(0x17);
            Sound_fade_request(0x10);
            ((s8 *)subp)[2]++;
        }
        break;
    case 4:
        Sound_fade_wait();
        Sound_seq_stop_all();
        Sound_effect_off_all();
        Sound_flags |= 0x800;
        Sound_area_music_leave();
        Sce_stage_load();
        Sce_area_enter();
        Game_work.routine_0 = 5;
        Game_work.x1 = 2;
        break;
    }
}

/* Finds the exit of the current dungeon: 0 when set, 1 for no dungeon, 2 when not usable. */
s32 func_8005FDE4(GAME_WORK *game) {
    if (game->x78[0] == 0) {
        return 2;
    }
    switch ((s8)(game->stage_no - 3)) {
    case 0:
    case 24:
        if (Sce_flag_test(0x318) && game->area_no < 3) {
            if (Sce_flag_test(0x55)) {
                game->x78[1] = 0x1B;
            } else {
                game->x78[1] = 3;
            }
            game->x78[2] = 1;
            return 0;
        }
        return 2;
    case 2:
        if (Sce_flag_test(0x319)) {
            game->x78[1] = 5;
            game->x78[2] = 0;
            return 0;
        }
        return 2;
    case 3:
        if (Sce_flag_test(0x31A)) {
            game->x78[1] = 6;
            game->x78[2] = 0;
            return 0;
        }
        return 2;
    case 5:
        if (Sce_flag_test(0x31B) && (game->area_no < 3 || game->area_no == 5)) {
            game->x78[1] = 8;
            game->x78[2] = 0;
            return 0;
        }
        return 2;
    case 9:
        if (Sce_flag_test(0x31C) && game->area_no == 0) {
            game->x78[1] = 0xC;
            game->x78[2] = 0;
            return 0;
        }
        return 2;
    case 12:
        if (Sce_flag_test(0x31A)) {
            game->x78[1] = 6;
            game->x78[2] = 0;
            return 0;
        }
        return 2;
    case 15:
        if (Sce_flag_test(0x31F)) {
            game->x78[1] = 0x12;
            game->x78[2] = 0;
            return 0;
        }
        return 2;
    case 22:
        if (Sce_flag_test(0x31D) && game->area_no >= 2) {
            game->x78[1] = 0x19;
            game->x78[2] = 3;
            return 0;
        }
        return 2;
    }
    return 1;
}

/* Item-use step: shows the message that matches the story progress of this entry. */
void func_8005FFBC(SUB_SCREEN_WORK *subp) {
    switch (((s8 *)subp)[2]) {
    case 0:
        if (Sce_flag_test(D_8008DAF4[((u8 *)subp)[4]] + 0x520) ||
            Sce_flag_test(D_8008DAF4[((u8 *)subp)[4]] + 0x521) ||
            Sce_flag_test(D_8008DAF4[((u8 *)subp)[4]] + 0x522)) {
            Sound_call(0x82, 1, 0);
            MojiTaskExec(0, 0x801F2000, 0x47);
        } else {
            Sound_call(0x83, 1, 0);
        }
        ((s8 *)subp)[2]++;
        break;
    case 1:
        if (!((*(u32 *)0x80098A58) & MOJI_TASK0_ON)) {
            ((s8 *)subp)[1] = 2;
            ((s8 *)subp)[2] = 0;
        }
        break;
    }
}

// clang-format on

s32 func_800600CC(SUB_SCREEN_WORK* subp) {
    switch (subp->routine_1) {
    case 0: {
        MojiTaskKill();
        Game_logo_kill(-1);
        Cd_read_comb(205);
        subp->routine_1++;
        break;
    }
    case 1: {
        if (Cd_read_sync2() != 0) {
            break;
        }
        Cd_file_seek(22);
        MojiTaskExec(0, 0x801F2000, 0x1D); // ???
        func_80063FC0(2, 0x20007);
        func_800605DC();
        subp->routine_1++;
        break;
    }
    case 2: {
        /* raw-address derefs of Moji_flag (0x80098A58) / Moji_flag3
           (0x80098B30): this function needs the 2-insn lui form while the
           rest of the TU (and the gp census) uses %gp_rel — the constant
           deref assembles to the same bytes as the original's lui/lw */
        if (((*(u32 *)0x80098A58) & 0x480000FF) == 0x48000002) {
            Cd_read_comb(EXIT_SUB_BIN);
            subp->routine_1++;
            break;
        }
        if (!((*(u32 *)0x80098A58) & 0x8000000)) {
            if (!((*(u32 *)0x80098B30) & 0x10000)) {
                if ((*(u32 *)0x80098B30) & 0x80000) {
                    func_80060248(subp);
                }
            } else {
                if ((*(u32 *)0x80098B30) & 0x40000) {
                    func_80060248(subp);
                }
            }
        }
        func_800605DC();
        Sub_screen_shift_check(subp);
        break;
    }
    case 3: {
        if (Cd_read_sync2() == 0) {
            *(u32*)&subp->routine_0 = 0;
        }
        break;
    }
    }
    return 0;
}

// clang-format off

void func_80060248(SUB_SCREEN_WORK* s) {
    /* byte-offset form: several of these slots fall inside pad arrays of
       the current SUB_SCREEN_WORK typing */
    u8 a = ((u8 *)s)[0x12];
    u8 b = ((u8 *)s)[0x15];
    u8 c = ((u8 *)s)[0x1A];
    u8 d = ((u8 *)s)[0x1D];
    u8 e = ((u8 *)s)[0x22];
    u8 f = ((u8 *)s)[0x25];
    u8 g = ((u8 *)s)[0x2A];
    u8 h = ((u8 *)s)[0x2D];
    u8 i = ((u8 *)s)[0x32];
    u8 j = ((u8 *)s)[0x35];

    ((u8 *)s)[0x6] = 3;
    ((u8 *)s)[0x10] = a;
    ((u8 *)s)[0x13] = b;
    ((u8 *)s)[0x18] = c;
    ((u8 *)s)[0x1B] = d;
    ((u8 *)s)[0x20] = e;
    ((u8 *)s)[0x23] = f;
    ((u8 *)s)[0x28] = g;
    ((u8 *)s)[0x2B] = h;
    ((u8 *)s)[0x30] = i;
    ((u8 *)s)[0x33] = j;
}

void Sub_screen_gauge_set2(s32 x0, s32 y0, s32 power, s32 infi);
void Sub_screen_gauge_set(s32 x0, s32 y0, s32 power, s32 flag);
void Sub_screen_status_param_set(s32 weapon);

/* Eases the shown weapon stats toward their targets and draws the gauges. */
void func_800602A4(SUB_SCREEN_WORK *subp, s32 mode) {
    u8 *p = (u8 *)subp;

    if (((s8 *)p)[6] != 0) {
        p[0x12] = p[0x11] - (((p[0x11] - p[0x10]) * ((s8 *)p)[6]) >> 2);
        p[0x15] = p[0x14] - (((p[0x14] - p[0x13]) * ((s8 *)p)[6]) >> 2);
        p[0x1A] = p[0x19] - (((p[0x19] - p[0x18]) * ((s8 *)p)[6]) >> 2);
        p[0x1D] = p[0x1C] - (((p[0x1C] - p[0x1B]) * ((s8 *)p)[6]) >> 2);
        p[0x22] = p[0x21] - (((p[0x21] - p[0x20]) * ((s8 *)p)[6]) >> 2);
        p[0x25] = p[0x24] - (((p[0x24] - p[0x23]) * ((s8 *)p)[6]) >> 2);
        p[0x2A] = p[0x29] - (((p[0x29] - p[0x28]) * ((s8 *)p)[6]) >> 2);
        p[0x2D] = p[0x2C] - (((p[0x2C] - p[0x2B]) * ((s8 *)p)[6]) >> 2);
        p[0x32] = p[0x31] - (((p[0x31] - p[0x30]) * ((s8 *)p)[6]) >> 2);
        p[0x35] = p[0x34] - (((p[0x34] - p[0x33]) * ((s8 *)p)[6]) >> 2);
        p[6]--;
    } else {
        p[0x12] = p[0x11];
        p[0x15] = p[0x14];
        p[0x1A] = p[0x19];
        p[0x1D] = p[0x1C];
        p[0x22] = p[0x21];
        p[0x25] = p[0x24];
        p[0x2A] = p[0x29];
        p[0x2D] = p[0x2C];
        p[0x32] = p[0x31];
        p[0x35] = p[0x34];
    }

    if (mode == 0) {
        Sub_screen_gauge_set(0xCB, 0x28, p[0x12], 0);
        Sub_screen_gauge_set(0xCB, 0x28, p[0x15], 1);
        Sub_screen_gauge_set(0xCB, 0x32, p[0x1A], 0);
        Sub_screen_gauge_set(0xCB, 0x32, p[0x1D], 1);
        Sub_screen_gauge_set(0xCB, 0x3C, p[0x22], 0);
        Sub_screen_gauge_set(0xCB, 0x3C, p[0x25], 1);
        Sub_screen_gauge_set(0xCB, 0x46, p[0x2A], 0);
        Sub_screen_gauge_set(0xCB, 0x46, p[0x2D], 1);
    } else {
        Sub_screen_gauge_set2(0xA4, 0x9E, p[0x12], p[0x16]);
        Sub_screen_gauge_set2(0xA4, 0xA8, p[0x1A], p[0x1E]);
        Sub_screen_gauge_set2(0xA4, 0xB2, p[0x22], p[0x26]);
        Sub_screen_gauge_set2(0xA4, 0xBC, p[0x2A], p[0x2E]);
        Sub_screen_gauge_set2(0xA4, 0xC6, p[0x32], p[0x36]);
        if (p[5] != 0) {
            Sub_screen_status_param_set(p[5]);
        }
    }
}

void func_800602A4(SUB_SCREEN_WORK*, s32);

void func_800605DC(void) {
    Sub_screen_rb_parts_calc(&D_800A38F0);
    func_800602A4(&D_800A38F0, 0);
}

/* Runs the weapon page of the sub screen: loads its data, shows the selected weapon, asks before equipping it, and leaves. */
/* 0x80098A58 is Moji_flag and 0x80098B30 is Moji_flag3; by name the compiler would go through gp. */
s32 func_80060618(SUB_SCREEN_WORK *subp) {
    extern u8 D_80098B2D;
    void Sub_screen_status_calc(SUB_SCREEN_WORK *subp, s32 weapon);
    void func_8005C218();
    PL_WORK *player = &Player_work;
    u16 pad = Pad_pressed;
    s32 weapon;
    s32 selected;

    switch (subp->routine_1) {
    case 0:
        MojiTaskKill();
        Game_logo_kill(-1);
        Cd_read_comb((CD_COMB)0xCD);
        subp->x4[1] = 0;
        subp->routine_1++;
        break;
    case 1:
        if (Cd_read_sync2() != 0) {
            break;
        }
        Cd_file_seek(0x16);
        if (*(s8 *)&player->weapon_right_no != 0) {
            MojiTaskExec(0, 0x801F2000, 0x5C);
        } else {
            MojiTaskExec(0, 0x801F2000, 0x5D);
        }
        if (!(*(u32 *)0x80098A58 & 0x04000000)) {
            MojiTaskExec(1, 0x801F2000, 0x2F);
            if (((s8 *)player)[0x172] == 0) {
                func_80063FC0(0, 0x2001C);
            }
            func_80063FC0(1, 0x20009);
            func_80063FC0(2, 0x20017);
            func_80063FC0(3, 0x20008);
            Sub_screen_status_calc(subp, 0);
        }
        func_800602A4(subp, 1);
        subp->routine_1++;
        break;
    case 2:
        if (*(u32 *)0x80098A58 & 0x40000000) {
            switch (*(u32 *)0x80098A58 & 0xFF) {
            case 0:
                Sound_call(0x82, 1, 0);
                subp->routine_1++;
                break;
            case 1:
                if (((s8 *)player)[0x172] == 0) {
                    MojiTaskExec(0, 0x801F2000, 0x61);
                } else if (((s8 *)player)[0x44E] <= 0) {
                    MojiTaskExec(0, 0x801F2000, 0x60);
                } else if (((s8 *)player)[0x44F] == 0) {
                    func_8005C218(((s8 *)player)[0x172] + 0x80);
                    MojiTaskExec(0, 0x801F2000, 0x5E);
                    ((s8 *)player)[0x44F] = 1;
                    player->weapon_right_no = ((s8 *)player)[0x172];
                } else {
                    MojiTaskExec(0, 0x801F2000, 0x5F);
                    ((s8 *)player)[0x44F] = 0;
                    /* The loop runs once and does nothing: it only gives `player` the lower saved register. */
                    do {
                        player->weapon_right_no = 0;
                    } while (0);
                }
                subp->routine_1 += 3;
                break;
            case 2:
                Sound_call(0x83, 1, 0);
                MojiTaskKill();
                Game_logo_kill(-1);
                Cd_read_comb((CD_COMB)0x16);
                subp->routine_1 += 4;
                break;
            }
        } else {
            Sub_screen_shift_check(subp);
        }
        func_800602A4(subp, 1);
        break;
    case 3:
        selected = D_80098B2D;
        subp->x4[0] = selected;
        if ((subp->x4[1] = selected) != 0) {
            subp->x4[1] = selected + 1;
        }
        weapon = subp->x4[1];
        if (subp->x4[0] < 0xD && Sce_flag_test(weapon + 0x4C0)) {
            func_80063FC0(1, (subp->x4[0] + 9) | 0x20000);
            if (((s8 *)player)[0x172] == weapon) {
                func_80063FC0(0, 0x2001C);
            } else {
                Game_logo_kill(0);
            }
            Sub_screen_status_calc(subp, weapon);
        } else {
            subp->x4[1] = 0;
            func_80063FC0(1, 0x20016);
            Game_logo_kill(0);
            Sub_screen_status_calc(subp, -1);
        }
        if (*(u32 *)0x80098B30 & 0x40000) {
            func_80060248(subp);
        }
        if (*(u32 *)0x80098A58 & 0x40000000) {
            if (subp->x4[0] == 0xD) {
                Sound_call(0x82, 1, 0);
                subp->routine_1 += 2;
            } else if (Sce_flag_test(weapon + 0x4C0)) {
                Sound_call(0x82, 1, 0);
                MojiTaskExec(0, 0x801F2000, subp->x4[0] + 0xE4);
                subp->routine_1++;
            } else {
                Sound_call(0x83, 1, 0);
            }
        } else if (pad & 0x1008) {
            Sound_call(0x83, 1, 0);
            subp->routine_1 += 2;
        } else {
            Sub_screen_shift_check(subp);
        }
        func_800602A4(subp, 1);
        break;
    case 4:
        if (!(*(u32 *)0x80098A58 & 0x08000000)) {
            subp->routine_1 = 3;
            ((u8 *)subp)[2] = 0;
        }
        func_800602A4(subp, 1);
        break;
    case 5:
        if (!(*(u32 *)0x80098A58 & 0x08000000)) {
            subp->routine_1 = 1;
            ((u8 *)subp)[2] = 0;
        }
        func_800602A4(subp, 1);
        break;
    case 6:
        if (Cd_read_sync2() == 0) {
            *(s32 *)subp = 0;
        }
        break;
    }
    return 0;
}

s32 func_800425FC(PL_WORK *, s32);
extern s32 D_8008CB64;

/* Runs the key-item screen: loads its data, waits for the cancel button and returns. */
s32 func_80060B00(SUB_SCREEN_WORK *subp) {
    switch (subp->routine_1) {
    case 0:
        MojiTaskKill();
        Game_logo_kill(-1);
        Cd_read_comb((CD_COMB)0xCC);
        subp->routine_1++;
        break;
    case 1:
        if (Cd_read_sync2() != 0) {
            break;
        }
        Cd_file_seek(0x16);
        MojiTaskExec(0, D_8008CB64, -1);
        subp->routine_1++;
        break;
    case 2:
        if (((*(u32 *)0x80098A58) & 0x40000000) || (Pad_pressed & 8)) {
            if (Pad_pressed & 8) {
                Sound_call(0x83, 1, 0);
            }
            MojiTaskKill();
            func_800425FC(&Player_work, Game_work.x54[0]);
            Cd_read_comb((CD_COMB)0x16);
            subp->routine_1++;
        } else {
            Sub_screen_shift_check(subp);
        }
        break;
    case 3:
        if (Cd_read_sync2() == 0) {
            *(s32 *)subp = 0;
        }
        break;
    }
    return 0;
}

void Task_chain(void *);
extern s16 Code800133D8_work;
extern s32 D_8008CE78;
extern s32 D_8008CE84;
void Title_task(void);

/* Runs the quit prompt: asks twice, then either closes the menu or restarts the game. */
s32 func_80060C70(SUB_SCREEN_WORK *subp) {
    u32 flags;

    Sub_screen_basic_param_set();
    switch (subp->routine_1) {
    case 0:
        MojiTaskExec(0, D_8008CE78, -1);
        subp->routine_1++;
        break;
    case 1:
        flags = *(u32 *)0x80098A58;
        if (flags & 0x40000000) {
            if (!(flags & 0xFF)) {
                MojiTaskExec(0, D_8008CE84, -1);
                subp->routine_1++;
            } else {
                *(s32 *)subp = 0;
            }
        }
        break;
    case 2:
        flags = *(u32 *)0x80098A58;
        if (flags & 0x40000000) {
            if (flags & 0xFF) {
                *(s32 *)subp = 0;
            } else {
                MojiTaskKill();
                func_80063BA8();
                func_80063EF0();
                func_800665E8();
                Sound_effect_off_all();
                Sound_seq_stop_all();
                Cd_xa_control(0, 1, 0);
                Sce_flag_off(0x1FE);
                Code800133D8_work = 1;
                Task_chain(Title_task);
            }
        }
        break;
    }
    return 0;
}

// clang-format on

#ifndef ACCEPT_REORDERING_BULLSHIT
// clang-format off
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/sub_scrn", func_80060DB8);
#else
unknown_t func_80060DB8(SUB_SCREEN_WORK* subp) {
    PL_WORK* pp = &Player_work;

    if (((subp->weapon_no != pp->weapon_right_no) ||
         (subp->x8 != *(u16*)&pp->rb_parts_equip_data[0])) ||
        (subp->rb_parts_no_2 != pp->rb_parts_equip_data[2])) {

        Pl00_shot_enable_off(pp);
        Pl00_shot_enable_on(pp);

        if (subp->weapon_no != pp->weapon_right_no)
            Obj_work_flag_change(WORK_PL_SHL, WORK_KILL);

        pp->x110 = 0;
    }
    return (1);
}
#endif

s32 Sub_screen_cancel_check(void) {
    u32 joy_trg;

    // joy_trg = Joy1.trg;
    joy_trg = Pad_pressed;

    // if( (joy_trg & (JOY_CANCEL | JOY_ST)) ){
    if ((joy_trg & 0x1008) != 0) {
        Sound_call(SE_CANCEL, 1, 0);

        MojiTaskKill();
        Game_logo_kill(-1);
        Cd_read_comb(EXIT_SUB_BIN);

        return (1);
    } else {
        return (0);
    }
}

#ifndef ACCEPT_REORDERING_BULLSHIT

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/sub_scrn", Sub_screen_shift_check);
#else
void Sub_screen_shift_check(SUB_SCREEN_WORK* subp) {
    u32 joy_trg;

    joy_trg = Pad_pressed;

    if (joy_trg & (JOY_L1 | JOY_R1)) {
        Sound_call(SE_DECISION, 1, 0);

        MojiTaskKill();
        Game_logo_kill(-1);
        if (joy_trg & JOY_L1) {
            if ((--subp->routine_0) < 0x02)
                subp->routine_0 = 0x06;
        } else {
            if ((++subp->routine_0) > 0x06)
                subp->routine_0 = 0x02;
        }
        subp->routine_1 = 0;
        subp->routine_2 = 0;
    }
}
#endif

// clang-format off

void Sub_screen_sort_attack(void) {
    s32 d0, d1;
    u8 sort_src, sort_dist;

    PL_WORK* pp;

    pp = &Player_work;

    for (d0 = 0; d0 < 0x1f; d0++) {
        for (d1 = 0; d1 < 0x1f - d0; d1++) {
            if (!(sort_dist = pp->rb_parts_sort_data[d1 + 1]))
                continue;
            if ((!(sort_src = pp->rb_parts_sort_data[d1])) ||
                (Rock_buster_parts_tbl[sort_src - 1].attack_level <
                 Rock_buster_parts_tbl[sort_dist - 1].attack_level))
                Sub_screen_sort_sub(pp, d1, d1 + 1);
        }
    }
}

void Sub_screen_sort_energy(void) {
    s32 d0, d1;
    u8 sort_src, sort_dist;

    PL_WORK* pp;

    pp = &Player_work;

    for (d0 = 0; d0 < 0x1f; d0++) {
        for (d1 = 0; d1 < 0x1f - d0; d1++) {
            if (!(sort_dist = pp->rb_parts_sort_data[d1 + 1]))
                continue;
            if ((!(sort_src = pp->rb_parts_sort_data[d1])) ||
                (Rock_buster_parts_tbl[sort_src - 1].bullet_level <
                 Rock_buster_parts_tbl[sort_dist - 1].bullet_level))
                Sub_screen_sort_sub(pp, d1, d1 + 1);
        }
    }
}

void Sub_screen_sort_range(void) {
    s32 d0, d1;
    u8 sort_src, sort_dist;

    PL_WORK* pp;

    pp = &Player_work;

    for (d0 = 0; d0 < 0x1f; d0++) {
        for (d1 = 0; d1 < 0x1f - d0; d1++) {
            if (!(sort_dist = pp->rb_parts_sort_data[d1 + 1]))
                continue;
            if ((!(sort_src = pp->rb_parts_sort_data[d1])) ||
                (Rock_buster_parts_tbl[sort_src - 1].dist_level <
                 Rock_buster_parts_tbl[sort_dist - 1].dist_level))
                Sub_screen_sort_sub(pp, d1, d1 + 1);
        }
    }
}

void Sub_screen_sort_rapid(void) {
    s32 d0, d1;
    u8 sort_src, sort_dist;

    PL_WORK* pp;

    pp = &Player_work;

    for (d0 = 0; d0 < 0x1f; d0++) {
        for (d1 = 0; d1 < 0x1f - d0; d1++) {
            if (!(sort_dist = pp->rb_parts_sort_data[d1 + 1]))
                continue;
            if ((!(sort_src = pp->rb_parts_sort_data[d1])) ||
                (Rock_buster_parts_tbl[sort_src - 1].repeat_level <
                 Rock_buster_parts_tbl[sort_dist - 1].repeat_level))
                Sub_screen_sort_sub(pp, d1, d1 + 1);
        }
    }
}

#ifndef ACCEPT_REORDERING_BULLSHIT
void Sub_screen_sort_sub(PL_WORK *pw, s32 arg1, s32 arg2) {
    u8 tmp = pw->rb_parts_sort_data[arg1];
    pw->rb_parts_sort_data[arg1] = pw->rb_parts_sort_data[arg2];
    pw->rb_parts_sort_data[arg2] = tmp;
}
#else
void Sub_screen_sort_sub(PL_WORK* pp, s32 d0, s32 d1) {
    u8 sort_buff;

    sort_buff = pp->rb_parts_sort_data[d0];
    pp->rb_parts_sort_data[d0] = pp->rb_parts_sort_data[d1];
    pp->rb_parts_sort_data[d1] = sort_buff;
}
#endif

#ifndef ACCEPT_REORDERING_BULLSHIT
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/sub_scrn", Sub_screen_rb_parts_set);
#else
void Sub_screen_rb_parts_set(void) {
    s32 d0, d1, d2;

    PL_WORK* pp;

    pp = &Player_work;

    if (Sce_flag_test(PL_KEY_ITEM_06))
        d0 = 3;
    else
        d0 = 2;

    pp->weapon_data[1].attack_level = 0x00;
    pp->weapon_data[1].bullet_level = 0x00;
    pp->weapon_data[1].dist_level = 0x00;
    pp->weapon_data[1].repeat_level = 0x00;

    for (d1 = 0; d1 < d0; d1++) {
        if (!(d2 = pp->rb_parts_equip_data[d1]))
            continue;
        pp->weapon_data[1].attack_level +=
            Rock_buster_parts_tbl[d2 - 1].attack_level;
        pp->weapon_data[1].bullet_level +=
            Rock_buster_parts_tbl[d2 - 1].bullet_level;
        pp->weapon_data[1].dist_level +=
            Rock_buster_parts_tbl[d2 - 1].dist_level;
        pp->weapon_data[1].repeat_level +=
            Rock_buster_parts_tbl[d2 - 1].repeat_level;
    }
    if (pp->weapon_data[1].attack_level > 0x07)
        pp->weapon_data[1].attack_level = 0x07;

    if (pp->weapon_data[1].bullet_level > 0x07)
        pp->weapon_data[1].bullet_level = 0x07;

    if (pp->weapon_data[1].dist_level > 0x07)
        pp->weapon_data[1].dist_level = 0x07;

    if (pp->weapon_data[1].repeat_level > 0x07)
        pp->weapon_data[1].repeat_level = 0x07;
}
#endif

// clang-format off

#if defined(USE_OG_COMPILER) && !defined(ACCEPT_REORDERING_BULLSHIT) /* draft compiles 6 insns short (0x1AC vs 0x1C4) — not matched yet */
void Sub_screen_rb_parts_calc(SUB_SCREEN_WORK* subp) {
    s32 d0, d1, d2;

    PL_WORK* pp;

    pp = &Player_work;

    if (Sce_flag_test(PL_KEY_ITEM_06))
        d0 = 3;
    else
        d0 = 2;

    subp->attack_end_0 = subp->attack_end_1 = 0x00;
    subp->bullet_end_0 = subp->bullet_end_1 = 0x00;
    subp->dist_end_0 = subp->dist_end_1 = 0x00;
    subp->repeat_end_0 = subp->repeat_end_1 = 0x00;

    if ((*(u32 *)Moji_flag) & MOJI_TASK0_ON) {
        for (d1 = 0; d1 < d0; d1++) {
            if (!(d2 = pp->rb_parts_equip_data[d1]))
                continue;
            Sub_screen_rb_parts_calc_sub00(subp, d2 - 1);
            Sub_screen_rb_parts_calc_sub01(subp, d2 - 1);
        }
    } else {
        if (Moji_flag3 & MOJI3_PARTS_TASK) {
            for (d1 = 0; d1 < d0; d1++) {
                if ((d2 = pp->rb_parts_equip_data[d1]))
                    Sub_screen_rb_parts_calc_sub00(subp, d2 - 1);

                if (d1 == GET_SELECT_NO(1))
                    continue;
                if (d2)
                    Sub_screen_rb_parts_calc_sub01(subp, d2 - 1);
            }
        } else {
            for (d1 = 0; d1 < d0; d1++) {
                //				if( (d1 != GET_SELECT_NO(1)) &&
                //										(d2 =
                // pp->rb_parts_equip_data[d1])
                //)
                if ((d2 = pp->rb_parts_equip_data[d1]))
                    Sub_screen_rb_parts_calc_sub00(subp, d2 - 1);

                if (d1 == GET_SELECT_NO(1))
                    d2 = GET_PARTS_NO(1);
                if (d2)
                    Sub_screen_rb_parts_calc_sub01(subp, d2 - 1);
            }
        }
    }
}
#else
/* Totals the equipped buster parts' stats twice: as they are now, and as they would be with the selected part changed. */
void Sub_screen_rb_parts_calc(SUB_SCREEN_WORK *subp) {
    extern u8 D_80098B2D;
    extern u8 D_80098B31;
    void Sub_screen_rb_parts_calc_sub00(SUB_SCREEN_WORK *subp, s32 part);
    void Sub_screen_rb_parts_calc_sub01(SUB_SCREEN_WORK *subp, s32 part);
    s32 slots;
    s32 slot;
    s32 part;
    PL_WORK *player = &Player_work;

    if (Sce_flag_test(0x526)) {
        slots = 3;
    } else {
        slots = 2;
    }

    subp->attack_end_1 = 0;
    subp->attack_end_0 = 0;
    subp->bullet_end_1 = 0;
    subp->bullet_end_0 = 0;
    subp->dist_end_1 = 0;
    subp->dist_end_0 = 0;
    subp->repeat_end_1 = 0;
    subp->repeat_end_0 = 0;

    /* 0x80098A58 is Moji_flag and 0x80098B30 is Moji_flag3; by name the compiler would go through gp. */
    if (*(u32 *)0x80098A58 & 0x08000000) {
        for (slot = 0; slot < slots; slot++) {
            part = player->rb_parts_equip_data[slot];
            if (part != 0) {
                Sub_screen_rb_parts_calc_sub00(subp, part - 1);
                Sub_screen_rb_parts_calc_sub01(subp, part - 1);
            }
        }
    } else if (*(u32 *)0x80098B30 & 0x10000) {
        for (slot = 0; slot < slots; slot++) {
            part = player->rb_parts_equip_data[slot];
            if (part != 0) {
                Sub_screen_rb_parts_calc_sub00(subp, part - 1);
            }
            if (slot != D_80098B2D && part != 0) {
                Sub_screen_rb_parts_calc_sub01(subp, part - 1);
            }
        }
    } else {
        for (slot = 0; slot < slots; slot++) {
            part = player->rb_parts_equip_data[slot];
            if (part != 0) {
                Sub_screen_rb_parts_calc_sub00(subp, part - 1);
            }
            if (slot == D_80098B2D) {
                part = D_80098B31;
            }
            if (part != 0) {
                Sub_screen_rb_parts_calc_sub01(subp, part - 1);
            }
        }
    }
}

#endif

/* Adds one buster part's bonuses to the four weapon stats and caps them. */
void Sub_screen_rb_parts_calc_sub00(SUB_SCREEN_WORK *subp, s32 part) {
    subp->attack_end_0 += Rock_buster_parts_tbl[part].attack_level * 10;
    subp->bullet_end_0 += Rock_buster_parts_tbl[part].bullet_level * 10;
    subp->dist_end_0 += Rock_buster_parts_tbl[part].dist_level * 10;
    subp->repeat_end_0 += Rock_buster_parts_tbl[part].repeat_level * 10;

    if (subp->attack_end_0 > 70) {
        subp->attack_end_0 = 70;
    }
    if (subp->bullet_end_0 > 70) {
        subp->bullet_end_0 = 70;
    }
    if (subp->dist_end_0 > 70) {
        subp->dist_end_0 = 70;
    }
    if (subp->repeat_end_0 > 40) {
        subp->repeat_end_0 = 40;
    }
}

/* Adds one buster part's bonuses to the four weapon stats and caps them. */
void Sub_screen_rb_parts_calc_sub01(SUB_SCREEN_WORK *subp, s32 part) {
    subp->attack_end_1 += Rock_buster_parts_tbl[part].attack_level * 10;
    subp->bullet_end_1 += Rock_buster_parts_tbl[part].bullet_level * 10;
    subp->dist_end_1 += Rock_buster_parts_tbl[part].dist_level * 10;
    subp->repeat_end_1 += Rock_buster_parts_tbl[part].repeat_level * 10;

    if (subp->attack_end_1 > 70) {
        subp->attack_end_1 = 70;
    }
    if (subp->bullet_end_1 > 70) {
        subp->bullet_end_1 = 70;
    }
    if (subp->dist_end_1 > 70) {
        subp->dist_end_1 = 70;
    }
    if (subp->repeat_end_1 > 40) {
        subp->repeat_end_1 = 40;
    }
}

extern u8 D_8008D7E8[][5][4];
extern u16 D_8008DB08[];

/* Looks up a weapon's five stat values for the status screen; 0xFF marks "unlimited". */
void Sub_screen_status_calc(SUB_SCREEN_WORK *subp, s32 weapon) {
    u8 *p = (u8 *)subp;
    PL_WORK *pl = &Player_work;

    if (weapon < 0) {
        p[0x11] = p[0x16] = 0;
        p[0x19] = p[0x1E] = 0;
        p[0x21] = p[0x26] = 0;
        p[0x29] = p[0x2E] = 0;
        p[0x31] = p[0x36] = 0;
        return;
    }

    p[0x11] = D_8008D7E8[D_8008DB08[weapon]][0][pl->weapon_data[weapon].attack_level];
    p[0x19] = D_8008D7E8[D_8008DB08[weapon]][1][pl->weapon_data[weapon].bullet_level];
    p[0x21] = D_8008D7E8[D_8008DB08[weapon]][2][pl->weapon_data[weapon].dist_level];
    p[0x29] = D_8008D7E8[D_8008DB08[weapon]][3][pl->weapon_data[weapon].repeat_level];
    p[0x31] = D_8008D7E8[D_8008DB08[weapon]][4][pl->weapon_data[weapon].unk[0]];

    if (p[0x11] == 0xFF) {
        p[0x11] = 0x58;
        p[0x16] = 1;
    } else {
        p[0x16] = 0;
    }
    if (p[0x19] == 0xFF) {
        p[0x19] = 0x58;
        p[0x1E] = 1;
    } else {
        p[0x1E] = 0;
    }
    if (p[0x21] == 0xFF) {
        p[0x21] = 0x58;
        p[0x26] = 1;
    } else {
        p[0x26] = 0;
    }
    if (p[0x29] == 0xFF) {
        p[0x29] = 0x58;
        p[0x2E] = 1;
    } else {
        p[0x2E] = 0;
    }
    if (p[0x31] == 0xFF) {
        p[0x31] = 0x58;
        p[0x36] = 1;
    } else {
        p[0x36] = 0;
    }
}

void Sub_screen_gauge_set(s32 x0, s32 y0, s32 power, s32 flag) {
    POLY_FT4 *ft4_buff_ptr1, *ft4_buff_ptr2;

    ft4_buff_ptr1 = ft4_buff_ptr2 = PRIM_PTR(POLY_FT4);

    *(u32*)ft4_buff_ptr2 = ((u32)(ft4_buff_ptr2 + 1) & 0x00ffffff) | 0x09000000;
    *(u32*)&ft4_buff_ptr2->r0 = 0x2c808080;

    ft4_buff_ptr2->x0 = ft4_buff_ptr2->x2 = x0;
    ft4_buff_ptr2->x1 = ft4_buff_ptr2->x3 = x0 + power + 0x06;
    ft4_buff_ptr2->y0 = ft4_buff_ptr2->y1 = y0 + flag * 0x02;
    ft4_buff_ptr2->y2 = ft4_buff_ptr2->y3 = y0 + flag * 0x02 + 0x05;

    ft4_buff_ptr2->tpage = 0x0c;
    ft4_buff_ptr2->clut = 0xfa0c >> 2;

    *(u16*)&ft4_buff_ptr2->u0 = 0x60 | ((0x90 + flag * 0x08) << 8);
    *(u16*)&ft4_buff_ptr2->u1 = 0x61 | ((0x90 + flag * 0x08) << 8);
    *(u16*)&ft4_buff_ptr2->u2 = 0x60 | ((0x95 + flag * 0x08) << 8);
    *(u16*)&ft4_buff_ptr2->u3 = 0x61 | ((0x95 + flag * 0x08) << 8);

    ft4_buff_ptr2++;

    *(u32*)ft4_buff_ptr2 = ((u32)(ft4_buff_ptr2 + 1) & 0x00ffffff) | 0x09000000;
    *(u32*)&ft4_buff_ptr2->r0 = 0x2c808080;

    ft4_buff_ptr2->x0 = ft4_buff_ptr2->x2 = x0 + power + 0x06;
    ft4_buff_ptr2->x1 = ft4_buff_ptr2->x3 = x0 + power + 0x0a;
    ft4_buff_ptr2->y0 = ft4_buff_ptr2->y1 = y0 + flag * 0x02;
    ft4_buff_ptr2->y2 = ft4_buff_ptr2->y3 = y0 + flag * 0x02 + 0x05;

    ft4_buff_ptr2->tpage = 0x0c;
    ft4_buff_ptr2->clut = 0xfa0c >> 2;

    *(u16*)&ft4_buff_ptr2->u0 = 0x6f | ((0x90 + flag * 0x08) << 8);
    *(u16*)&ft4_buff_ptr2->u1 = 0x73 | ((0x90 + flag * 0x08) << 8);
    *(u16*)&ft4_buff_ptr2->u2 = 0x6f | ((0x95 + flag * 0x08) << 8);
    *(u16*)&ft4_buff_ptr2->u3 = 0x73 | ((0x95 + flag * 0x08) << 8);

    ft4_buff_ptr2++;

    if ((!flag) && (((y0 != 0x46) && (power == 0x0a * 7)) ||
                    ((y0 == 0x46) && (power == 0x0a * 4)))) {
        *(u32*)ft4_buff_ptr2 = ((u32)(ft4_buff_ptr2 + 1) & 0x00ffffff) | 0x04000000;
        *(u32*)&ft4_buff_ptr2->r0 = 0x64808080;
        ((SPRT*)ft4_buff_ptr2)->x0 = x0 + 0x0a + (power == 0x0a * 7) * 0x0e;
        ((SPRT*)ft4_buff_ptr2)->y0 = y0;
        *(u32*)&(((SPRT*)ft4_buff_ptr2)->u0) = 0x28 | (0xf0 << 8) | ((0xfa08 >> 2) << 16);
        *(u32*)&(((SPRT*)ft4_buff_ptr2)->w) = 0x00060018;

        ft4_buff_ptr2++;
    }
    addPrims(&Draw_buf_now->x70[2], ft4_buff_ptr1, ft4_buff_ptr2 - 1);
    PRIM_PTR(POLY_FT4) = ft4_buff_ptr2;
}

void Sub_screen_gauge_set2(s32 x0, s32 y0, s32 power, s32 infi) {
    POLY_FT4 *ft4_buff_ptr1, *ft4_buff_ptr2;

    ft4_buff_ptr1 = ft4_buff_ptr2 = PRIM_PTR(POLY_FT4);

    *(u32*)ft4_buff_ptr2 = ((u32)(ft4_buff_ptr2 + 1) & 0x00ffffff) | 0x09000000;
    *(u32*)&ft4_buff_ptr2->r0 = 0x2c808080;

    ft4_buff_ptr2->x0 = ft4_buff_ptr2->x2 = x0;
    ft4_buff_ptr2->x1 = ft4_buff_ptr2->x3 = x0 + power;
    ft4_buff_ptr2->y0 = ft4_buff_ptr2->y1 = y0;
    ft4_buff_ptr2->y2 = ft4_buff_ptr2->y3 = y0 + 0x08;

    ft4_buff_ptr2->tpage = 0x0c;
    ft4_buff_ptr2->clut = 0xfa0c >> 2;

    *(u16*)&ft4_buff_ptr2->u0 = 0x48 | (0x90 << 8);
    *(u16*)&ft4_buff_ptr2->u1 = 0x49 | (0x90 << 8);
    *(u16*)&ft4_buff_ptr2->u2 = 0x48 | (0x98 << 8);
    *(u16*)&ft4_buff_ptr2->u3 = 0x49 | (0x98 << 8);

    ft4_buff_ptr2++;

    *(u32*)ft4_buff_ptr2 = ((u32)(ft4_buff_ptr2 + 1) & 0x00ffffff) | 0x09000000;
    *(u32*)&ft4_buff_ptr2->r0 = 0x2c808080;

    ft4_buff_ptr2->x0 = ft4_buff_ptr2->x2 = x0 + power;
    ft4_buff_ptr2->x1 = ft4_buff_ptr2->x3 = x0 + power + 0x04;
    ft4_buff_ptr2->y0 = ft4_buff_ptr2->y1 = y0;
    ft4_buff_ptr2->y2 = ft4_buff_ptr2->y3 = y0 + 0x08;

    ft4_buff_ptr2->tpage = 0x0c;
    ft4_buff_ptr2->clut = 0xfa0c >> 2;

    *(u16*)&ft4_buff_ptr2->u0 = 0x4c | (0x90 << 8);
    *(u16*)&ft4_buff_ptr2->u1 = 0x50 | (0x90 << 8);
    *(u16*)&ft4_buff_ptr2->u2 = 0x4c | (0x98 << 8);
    *(u16*)&ft4_buff_ptr2->u3 = 0x50 | (0x98 << 8);

    ft4_buff_ptr2++;

    if ((infi) && (power == 88)) {
        *(u32*)ft4_buff_ptr2 = ((u32)(ft4_buff_ptr2 + 1) & 0x00ffffff) | 0x04000000;
        *(u32*)&ft4_buff_ptr2->r0 = 0x64808080;
        ((SPRT*)ft4_buff_ptr2)->x0 = x0 + 0x18;
        ((SPRT*)ft4_buff_ptr2)->y0 = y0;
        *(u32*)&(((SPRT*)ft4_buff_ptr2)->u0) = 0x28 | (0xf8 << 8) | ((0xfa08 >> 2) << 16);
        *(u32*)&(((SPRT*)ft4_buff_ptr2)->w) = 0x00080028;

        ft4_buff_ptr2++;
    }
    addPrims(&Draw_buf_now->x70[2], ft4_buff_ptr1, ft4_buff_ptr2 - 1);
    PRIM_PTR(POLY_FT4) = ft4_buff_ptr2;
}

SPRT *Sub_screen_basic_param_set_sub(SPRT *ptr, u32 pos, s32 num, s32 flag);

/* Draws the life gauge, the zenny count and the play time on the sub screen. */
s32 Sub_screen_basic_param_set(void) {
    SPRT *ptr, *first;
    s32 last;
    s32 life;
    s32 i;
    u32 uv;

    first = ptr = PRIM_PTR(SPRT);
    last = (*(s16 *)((u8 *)&Player_work + 0xB0) - 1) >> 4;
    life = *(s16 *)((u8 *)&Player_work + 0x6E);
    *(u32 *)ptr = 0x02000000;
    ((u32 *)ptr)[1] = 0xE100000D;
    ((u32 *)ptr)[2] = 0;
    *(u32 *)ptr = ((u32)(ptr + 1) & 0x00FFFFFF) | 0x02000000;
    ptr++;

    for (i = 0; i <= last; i++) {
        *(u32 *)ptr = ((u32)(ptr + 1) & 0x00FFFFFF) | 0x04000000;
        *(u32 *)&ptr->r0 = 0x64808080;
        *(u32 *)&ptr->x0 = (i * 5 + 0x31) | 0x00240000;
        *(u32 *)&ptr->w = 0x00080008;
        if (i * 16 < life) {
            if (i * 16 < life - 16 || !(life & 0xF)) {
                uv = 0x3E75B870;
            } else {
                uv = 0x3E75B878;
            }
        } else {
            uv = 0x3E75B880;
        }
        *(u32 *)&ptr->u0 = uv;
        ptr++;
    }

    ptr = Sub_screen_basic_param_set_sub(ptr, 0x2400A4, Game_work.zennyCount, 0x306);
    ptr = Sub_screen_basic_param_set_sub(ptr, 0x240106, (u32)Game_work.time / 108000, 2);
    ptr = Sub_screen_basic_param_set_sub(ptr, 0x24011A, (u32)Game_work.time / 1800 % 60, 2);

    addPrims(&Draw_buf_now->x70[2], first, ptr - 1);
    PRIM_PTR(SPRT) = ptr;
}

SPRT* Sub_screen_basic_param_set_sub(SPRT* ptr, u32 pos, s32 num, s32 flag) {
    s32 d0, d1;

    for (d0 = (flag & 0xFF) - 1; d0 >= 0x00; d0--) {
        d1 = num % 10;
        if (((d0 == (flag & 0xFF) - 1) && (!(flag & 0x0200))) || (num) ||
            (!(flag & 0x0100))) {
            *(u32*)ptr = ((u32)(ptr + 1) & 0x00FFFFFF) | 0x04000000;
            *(u32*)&ptr->r0 = 0x64808080;
            *(u32*)&ptr->x0 = d0 * 0x07 + pos;
            *(u32*)&ptr->w = 0x00080008;
            *(u32*)&ptr->u0 = (d1 * 0x08 + 0x60) | (0xB0 << 8) | (0xF9D4 << 14);
            ptr++;
        }
        num /= 10;
    }
    return ptr;
}

s32 Weapon_ammo_max_get(PL_WORK *arg0, s32 arg1);
SPRT *Sub_screen_status_param_set_sub(SPRT *ptr, u32 pos, s32 num, s32 flag);

/* Draws a weapon's current and maximum ammunition on the status screen. */
void Sub_screen_status_param_set(s32 weapon) {
    SPRT *ptr, *first;
    s32 max;
    s32 value;

    first = ptr = PRIM_PTR(SPRT);
    max = *(s16 *)&Player_work.weapon_data[weapon].unk[2];
    value = Weapon_ammo_max_get(&Player_work, weapon);
    if (value < 0x7FFF) {
        *(u32 *)ptr = 0x02000000;
        ((u32 *)ptr)[1] = 0xE100000C;
        ((u32 *)ptr)[2] = 0;
        *(u32 *)ptr = ((u32)(ptr + 1) & 0x00FFFFFF) | 0x02000000;
        ptr++;

        *(u32 *)ptr = ((u32)(ptr + 1) & 0x00FFFFFF) | 0x04000000;
        *(u32 *)&ptr->r0 = 0x64808080;
        *(u32 *)&ptr->x0 = 0x8C00D1;
        *(u32 *)&ptr->w = 0x00080006;
        *(u32 *)&ptr->u0 = 0x3E82F040;
        ptr++;

        ptr = Sub_screen_status_param_set_sub(ptr, 0x8C00B4, max, 4);
        ptr = Sub_screen_status_param_set_sub(ptr, 0x8C00D8, value, 4);

        addPrims(&Draw_buf_now->x70[2], first, ptr - 1);
        PRIM_PTR(SPRT) = ptr;
    }
}

SPRT* Sub_screen_status_param_set_sub(SPRT* ptr, u32 pos, s32 num, s32 flag) {
    s32 d0, d1;

    for (d0 = (flag & 0xFF) - 1; d0 >= 0x00; d0--) {
        d1 = num % 10;
        if (((d0 == (flag & 0xFF) - 1) && (!(flag & 0x0200))) || (num) ||
            (!(flag & 0x0100))) {
            *(u32*)ptr = ((u32)(ptr + 1) & 0x00FFFFFF) | 0x04000000;
            *(u32*)&ptr->r0 = 0x64808080;
            *(u32*)&ptr->x0 = d0 * 0x07 + pos;
            *(u32*)&ptr->w = 0x00080006;
            *(u32*)&ptr->u0 = (d1 * 0x08) | (0xC0 << 8) | (0xFA08 << 14);
            ptr++;
        }
        num /= 10;
    }
    return ptr;
}

/* Draws the scrolling tiled background of the sub screen. */
void Sub_screen_back_ground_set(void) {
    SPRT *ptr, *first;
    s32 row;
    s32 col;
    s32 scroll;
    s32 x;
    s32 y;

    first = ptr = PRIM_PTR(SPRT);
    *(u32 *)ptr = 0x02000000;
    ((u32 *)ptr)[1] = 0xE100000D;
    ((u32 *)ptr)[2] = 0;
    *(u32 *)ptr = ((u32)(ptr + 1) & 0x00FFFFFF) | 0x02000000;
    ptr++;

    for (row = 0; row < 5; row++) {
        for (col = 0; col < 7; col++) {
            *(u32 *)ptr = ((u32)(ptr + 1) & 0x00FFFFFF) | 0x04000000;
            *(u32 *)&ptr->r0 = 0x64808080;
            scroll = *(u16 *)0x1F800002 & 0x3F;
            x = col * 0x40 - 0x40;
            y = row * 0x40 - 0x40;
            *(u32 *)&ptr->u0 = 0x3E7788C0;
            *(u32 *)&ptr->w = 0x00400040;
            *(u32 *)&ptr->x0 = ((x + scroll) & 0xFFFF) | ((y + scroll) << 16);
            ptr++;
        }
    }

    addPrims(&Draw_buf_now->x70[7], first, ptr - 1);
    PRIM_PTR(SPRT) = ptr;
}

M2C_UNK Sound_call2(M2C_UNK, u8 *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Sub_screen_sound_reinit(PL_WORK *arg0) {
    s32 temp_v1;

    if ((M2C_FIELD(arg0, s32 *, 8) & 0xFFFF00) == 0x40300) {
        Sound_call(0x8C, 0, 0);
    }
    temp_v1 = arg0->x174 & 0xC0;
    if ((temp_v1 != 0) && (temp_v1 == 0x40)) {
        if (arg0->weapon_right_no == 4) {
            if ((s8) arg0->x175[3] == 2) {
                Sound_call2(0x123, &arg0->x175[0x253]);
            }
        }
        if ((arg0->weapon_right_no == 7) && ((s8) arg0->x175[3] == 2)) {
            Sound_call2(0x12B, &arg0->x175[0x253]);
        }
        if (arg0->weapon_right_no == 0xC) {
            if ((s8) arg0->x175[3] == 2) {
                Sound_call2(0x134, &arg0->x175[0x253]);
            }
        }
        if ((arg0->weapon_right_no == 0xD) && ((s8) arg0->x175[3] == 2)) {
            Sound_call2(0x136, &arg0->x175[0x253]);
        }
    }
}

extern s32 Map_screen_work; // sdata ($gp)
extern u8 D_800987F4[4];    // word-cleared, then byte flag set (lui-accessed)

void Map_screen_init(void) {
    Map_screen_work = 0;
    *(u32*)D_800987F4 = 0;
    if (Game_work.x52 < 9) {
        D_800987F4[0] = 0;
    } else {
        D_800987F4[0] = 1;
    }
}

void map_cursor_set(void);
void map_screen_set(void);
extern s16 D_8008DB28[];
extern s16 D_8008DB2C[];
extern s8 D_800987F5;

/* Runs the map screen: lets the player page between floors and closes it. */
s32 Map_screen_task(void) {
    u16 pad = Pad_pressed;
    s8 *work = (s8 *)&Map_screen_work;
    s32 next;

    switch (work[0]) {
    case 0:
        map_cursor_set();
        map_screen_set();
        if (pad & 0x1009) {
            Sound_call(0x83, 1, 0);
            return 1;
        }
        if (!(pad & 0x4828) != !(pad & 0x480)) {
            if (pad & 0x480) {
                D_800987F5--;
                if (D_800987F5 < 0) {
                    D_800987F5 = (*(s8 *)D_800987F4 > 0) ? 2 : 1;
                }
            } else {
                next = ++D_800987F5;
                if (*(s8 *)D_800987F4 > 0 ? next >= 3 : next >= 2) {
                    work[5] = 0;
                }
            }
            Sound_call(0x82, 1, 0);
            work[0]++;
        }
        break;
    case 1:
        if (*(s8 *)D_800987F4 == 0) {
            Cd_read_comb((CD_COMB)D_8008DB28[D_800987F5]);
        } else {
            Cd_read_comb((CD_COMB)D_8008DB2C[D_800987F5]);
        }
        work[0]++;
        break;
    case 2:
        if (Cd_read_sync2() == 0) {
            *(s8 *)&Map_screen_work = 0;
        }
        break;
    }
    return 0;
}

void map_screen_set(void) {
    POLY_FT4* ft4_buff_ptr;

    ft4_buff_ptr = PRIM_PTR_INC(POLY_FT4);

    *(u32*)ft4_buff_ptr = 0x09000000;
    *(u32*)&ft4_buff_ptr->r0 = 0x2C808080;

    ft4_buff_ptr->x0 = ft4_buff_ptr->x2 = 32;
    ft4_buff_ptr->x1 = ft4_buff_ptr->x3 = 287;
    ft4_buff_ptr->y0 = ft4_buff_ptr->y1 = 0;
    ft4_buff_ptr->y2 = ft4_buff_ptr->y3 = 240;

    ft4_buff_ptr->tpage = (0x0C) | (0x01 << 7);
    ft4_buff_ptr->clut = (0xFA00 >> 2);

    *(u16*)&ft4_buff_ptr->u0 = 0x00 | (0x00 << 8);
    *(u16*)&ft4_buff_ptr->u1 = 0xFF | (0x00 << 8);
    *(u16*)&ft4_buff_ptr->u2 = 0x00 | (0xF0 << 8);
    *(u16*)&ft4_buff_ptr->u3 = 0xFF | (0xF0 << 8);

    AddPrim(&Draw_buf_now->x70[2], ft4_buff_ptr);
}

/* Draws the blinking cursor over the current place on the map screen. */
void map_cursor_set(void) {
    typedef struct {
        s16 x, y;
    } MapSpot_80062880;
    extern MapSpot_80062880 D_8008DB34[];
    GAME_WORK *game = &Game_work;
    POLY_FT4 *prim;
    s32 spot;
    s32 x;
    s32 y;
    u16 frame;
    s32 u;

    switch ((s8)(Game_work.stage_no - 3)) {
    case 0:
    case 24:
        spot = game->area_no >= 3 ? 3 : game->area_no;
        break;
    case 12:
        spot = 6;
        break;
    case 16:
        spot = 10;
        break;
    case 25:
        spot = 8;
        break;
    default:
        spot = game->stage_no;
        break;
    case 20:
    case 26:
        return;
    }
    x = D_8008DB34[spot].x;
    y = D_8008DB34[spot].y;
    prim = PRIM_PTR_INC(POLY_FT4);

    frame = *(u16 *)0x1F800002;
    *(u32 *)prim = 0x09000000;
    *(u32 *)&prim->r0 = 0x2C808080;

    prim->x0 = prim->x2 = x + 0x18;
    prim->x1 = prim->x3 = x + 0x27;
    prim->y0 = prim->y1 = y - 8;
    prim->y2 = prim->y3 = y + 7;

    prim->tpage = 0x8C;
    prim->clut = 0x3E80;

    u = (frame & 7) << 4;
    *(s16 *)&prim->u0 = u | 0xF000;
    *(s16 *)&prim->u1 = (u + 0xF) | 0xF000;
    *(s16 *)&prim->u2 = u | 0xFF00;
    *(s16 *)&prim->u3 = (u + 0xF) | 0xFF00;

    AddPrim(&Draw_buf_now->x70[2], prim);
}

// clang-format on
