#include "auto_draft.h"
#include "rock_neo/player_work.h"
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
extern u8 Sub_screen_item_flag_tbl[];

/* Runs one frame of the sub screen: draws its background and calls the page picked by byte 0 of the
   sub screen record (Sub_screen_tbl). The caller in game.c adds the page's return value to its step, so
   the page that returns 1 ends the sub screen. */
void Sub_screen_run(void) {
    Sub_screen_back_ground_set();
    Sub_screen_tbl[Sub_screen_work.routine_0](&Sub_screen_work);
}

/* Page 0 of the sub screen: opens the top menu text (Normal Items, Special Items, Buster Parts,
   Special Weapons, Options, Close), opens screen sprite slot 0 and goes to page 1. */
s32 Sub_screen_menu_init(s32* arg0) {
    MojiTaskKill();
    MojiTaskExec(0, Sub_screen_top_menu_script, -1);
    Game_logo_open(0, 0x20006); // sus second parameter, looks like an enum
    Sub_screen_basic_param_set();
    *arg0 = 1;
    return 0;
}

// clang-format off

 // https://decomp.me/scratch/2QuPj
/* Page 1, the top menu: when the text window has an answer, choices 0 to 4 go to pages 2 to 6
   (normal items, special items, buster parts, special weapons, options) and 5 to page 8 (close).
   Otherwise Select goes to page 7 (reset prompt) and Start to page 8. */
s32 Sub_screen_menu_select(s32 *next) {
    extern struct { u32 unused; u32 flag; } Cd_load_kind;

    Sub_screen_basic_param_set();
    if (Cd_load_kind.flag & 0x40000000) {
        switch (Cd_load_kind.flag & 0xFF) {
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
#define MOJI_FLAG_8005ED9C Cd_load_kind.flag
#define TEXT_8005ED9C(slot, line) MojiTaskExec(slot, 0x801F2000, line)
/* Page 2, Normal Items: loads the page, lets an item (number 0x40 and up) be picked and asks before
   using it. 0x40 repairs the shield, 0x41 refills the weapon's ammo, 0x42 and 0x43 start the two
   timers at Pl_camouflage_timer and Pl_invulnerable_timer (the messages call them camouflage barrier and temporary
   invulnerability). A used item's story flag (0x540 to 0x543) is cleared.
   Other numbers only show a message. */
s32 Sub_screen_item_run(SUB_SCREEN_WORK *subp) {
    s32 Sub_screen_cancel_check(void);
    void Weapon_ammo_refill(void);
    s32 Weapon_ammo_max_get(PL_WORK *, s32);
    s32 Pl_shield_broken_get();
    void Pl_shield_repair(void);
    void Pl_invulnerable_time_set(s16);
    void Pl_camouflage_time_set(s16);
    extern u8 Weapon_gauge_tbl[][5][4];
    extern u16 Weapon_gauge_row_tbl[];
    extern struct { u32 unused; u32 flag; } Cd_load_kind;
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
            subp->pick = *(u8 *)0x80098B30;
            if (subp->pick != 0xFF) {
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
        switch (subp->pick) {
        case 0x40:
            if (Pl_shield_broken_get() == 0) {
                TEXT_8005ED9C(0, 0x58);
                subp->routine_1 += 2;
            } else {
                TEXT_8005ED9C(0, 0x50);
                subp->routine_1++;
            }
            break;
        case 0x41:
            weapon = pl->chosen_weapon_no;
            if (Weapon_gauge_tbl[Weapon_gauge_row_tbl[weapon]][1][pl->weapon_data[weapon].bullet_level] == 0xFF) {
                TEXT_8005ED9C(0, 0x3B);
                subp->routine_1 += 2;
            } else if (Weapon_ammo_max_get(pl, weapon) == pl->weapon_data[weapon].ammo) {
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
            if (subp->pick < 0x58) {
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
                switch (subp->pick) {
                case 0x40:
                    TEXT_8005ED9C(0, 0x51);
                    Pl_shield_repair();
                    subp->used_flag = 0x540;
                    break;
                case 0x41:
                    TEXT_8005ED9C(0, 0x53);
                    Weapon_ammo_refill();
                    subp->used_flag = 0x541;
                    break;
                case 0x42:
                    TEXT_8005ED9C(0, 0x55);
                    Pl_camouflage_time_set(0x708);
                    subp->used_flag = 0x542;
                    break;
                case 0x43:
                    TEXT_8005ED9C(0, 0x57);
                    Pl_invulnerable_time_set(0x384);
                    subp->used_flag = 0x543;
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
            Sce_flag_off(subp->used_flag);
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

/* Page 3, Special Items: loads the page and, when an entry has been picked, runs the step for that
   entry's number every frame: life refill, four switchable items, fixed messages, the support car,
   or the items with three grades. Cancel goes back to the top menu. */
s32 Sub_screen_special_run(SUB_SCREEN_WORK *subp) {
    s32 Sub_screen_cancel_check(void);
    void Sub_screen_life_refill_step(SUB_SCREEN_WORK *);
    void Sub_screen_equip_switch_step(SUB_SCREEN_WORK *);
    void Sub_screen_item_note_step(SUB_SCREEN_WORK *);
    void Sub_screen_car_call_step(SUB_SCREEN_WORK *);
    void Sub_screen_graded_note_step(SUB_SCREEN_WORK *);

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
        Game_logo_open(0, 0x20002);
        subp->routine_1++;
        break;
    case 2:
        if ((*(u32 *)0x80098A58) & 0x40000000) {
            subp->routine_1++;
            subp->pick = *(u8 *)0x80098B2E;
        } else {
            if (Sub_screen_cancel_check()) {
                *(s32 *)subp = 0;
            } else {
                Sub_screen_shift_check(subp);
            }
            break;
        }
    case 3:
        switch (subp->pick) {
        case 0:
            Sub_screen_life_refill_step(subp);
            break;
        case 1:
        case 2:
        case 3:
        case 4:
            Sub_screen_equip_switch_step(subp);
            break;
        case 5:
            subp->message_no = 0x45;
            Sub_screen_item_note_step(subp);
            break;
        case 6:
        case 7:
        case 8:
            subp->message_no = 0x46;
            Sub_screen_item_note_step(subp);
            break;
        case 9:
        case 10:
        case 11:
        case 13:
            subp->message_no = 0x47;
            Sub_screen_item_note_step(subp);
            break;
        case 12:
            Sub_screen_car_call_step(subp);
            break;
        case 14:
        case 15:
        case 16:
        case 17:
            Sub_screen_graded_note_step(subp);
            break;
        }
        break;
    }
    return 0;
}

/* Special item 0: refills life from the stored energy (Game_work.canteen, 16 life points for each unit)
   after asking. Says so when life is already full or the store is empty. */
void Sub_screen_life_refill_step(SUB_SCREEN_WORK *subp) {
    switch (((s8 *)subp)[2]) {
    case 0:
        if (!Sce_flag_test(0x524)) {
            Sound_call(0x83, 1, 0);
            ((s8 *)subp)[2] += 2;
        } else if (Player_work.life == Player_work.life_max) {
            Sound_call(0x82, 1, 0);
            MojiTaskExec(0, 0x801F2000, 0x40);
            ((s8 *)subp)[2] += 2;
        } else if (Game_work.canteen == 0) {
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

                if (game->canteen < (player->life_max - (player->life & 0xF0)) >> 4) {
                    MojiTaskExec(0, 0x801F2000, 0x44);
                    player->life = (player->life & 0xF0) + game->canteen * 16;
                    game->canteen = 0;
                } else {
                    MojiTaskExec(0, 0x801F2000, 0x43);
                    game->canteen -= (player->life_max - (player->life & 0xF0)) >> 4;
                    player->life = player->life_max;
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

/* Special items 1 to 4: if owned, asks whether to equip or remove it and switches it: 1 is byte 0x16A
   of the player, 2 and 3 are the bits of value 2 and 1 in byte 0x16B, 4 is byte 0x16C, which is set to the number
   of the story flags 0x53A to 0x53C that are on. */
void Sub_screen_equip_switch_step(SUB_SCREEN_WORK *subp) {
    switch (((s8 *)subp)[2]) {
    case 0:
        if (Sce_flag_test(Sub_screen_item_flag_tbl[((u8 *)subp)[4]] + 0x520)) {
            switch (((u8 *)subp)[4]) {
            case 1:
                if (*(s8 *)&Player_work.knockdown_resist) {
                    MojiTaskExec(0, 0x801F2000, 0x33);
                } else {
                    MojiTaskExec(0, 0x801F2000, 0x32);
                }
                break;
            case 2:
                if (Player_work.move_options & 2) {
                    MojiTaskExec(0, 0x801F2000, 0x39);
                } else {
                    MojiTaskExec(0, 0x801F2000, 0x38);
                }
                break;
            case 3:
                if (Player_work.move_options & 1) {
                    MojiTaskExec(0, 0x801F2000, 0x35);
                } else {
                    MojiTaskExec(0, 0x801F2000, 0x34);
                }
                break;
            case 4:
                if (Player_work.armor) {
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
                    if (*(s8 *)&Player_work.knockdown_resist) {
                        MojiTaskExec(0, 0x801F2000, 0x3D);
                    } else {
                        MojiTaskExec(0, 0x801F2000, 0x3C);
                    }
                    *(s8 *)&Player_work.knockdown_resist ^= 1;
                    break;
                case 2:
                    if (Player_work.move_options & 2) {
                        MojiTaskExec(0, 0x801F2000, 0x3F);
                    } else {
                        MojiTaskExec(0, 0x801F2000, 0x3E);
                    }
                    Player_work.move_options ^= 2;
                    break;
                case 3:
                    if (Player_work.move_options & 1) {
                        MojiTaskExec(0, 0x801F2000, 0x37);
                    } else {
                        MojiTaskExec(0, 0x801F2000, 0x36);
                    }
                    Player_work.move_options ^= 1;
                    break;
                case 4:
                    if (Player_work.armor) {
                        MojiTaskExec(0, 0x801F2000, 0x4B);
                        Player_work.armor = 0;
                    } else {
                        MojiTaskExec(0, 0x801F2000, 0x4A);
                        Player_work.armor = Sce_flag_test(0x53A) + Sce_flag_test(0x53B) + Sce_flag_test(0x53C);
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

/* Switches the bit of value 2 in the player's byte 0x16B without asking, and shows the message for the new state,
   if the picked item is owned. No caller was found: Sub_screen_equip_switch_step does the same for item 2 with a
   question first. */
void Sub_screen_equip_switch_now_step(SUB_SCREEN_WORK *subp) {
    switch (((s8 *)subp)[2]) {
    case 0:
        if (Sce_flag_test(Sub_screen_item_flag_tbl[((u8 *)subp)[4]] + 0x520)) {
            if (Player_work.move_options & 2) {
                MojiTaskExec(0, 0x801F2000, 0x3F);
            } else {
                MojiTaskExec(0, 0x801F2000, 0x3E);
            }
            Player_work.move_options ^= 2;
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

/* Special items that are not switched: if owned, shows the message whose number the caller put in
   byte 5 of the record (always active, cannot be used, or acts by itself). */
void Sub_screen_item_note_step(SUB_SCREEN_WORK* subp) {
    switch (((s8*)subp)[2]) {
    case 0:
        if (Sce_flag_test(Sub_screen_item_flag_tbl[((u8*)subp)[4]] + 0x520)) {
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

/* Special item 12, the support car: opens the yes or no question (message 0x4C), but the next frame puts
   the reply over it without reading an answer. The reply follows Sub_screen_car_exit_set, which says where the
   car can take the player. When it can, saves the map state, fades out and loads the stage and area in Game_work
   0x79 and 0x7A, then leaves the sub screen for play. */
void Sub_screen_car_call_step(SUB_SCREEN_WORK *subp) {
    s32 Sub_screen_car_exit_set(GAME_WORK *);
    void Map_state_save(void);
    void Sound_fade_request(u8);
    void Sound_area_music_leave(void);
    extern s32 Sound_flags;
    GAME_WORK *game = &Game_work;

    switch (((s8 *)subp)[2]) {
    case 0:
        if (Sce_flag_test(Sub_screen_item_flag_tbl[((u8 *)subp)[4]] + 0x520)) {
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
        switch (Sub_screen_car_exit_set(game)) {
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
            game->stage_no = game->exit_stage_no;
            game->area_no = game->exit_area_no;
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
        Game_work.step = 2;
        break;
    }
}

/* Picks the support car's destination for the current stage and writes it to Game_work.exit_stage_no (stage)
   and 0x7A (area). Returns 0 when set, 1 for a stage with no case here, and 2 when the car is not
   allowed now (Game_work.exit_ok is 0, or the story flag or area test fails). */
s32 Sub_screen_car_exit_set(GAME_WORK *game) {
    if (game->exit_ok == 0) {
        return 2;
    }
    switch ((s8)(game->stage_no - 3)) {
    case 0:
    case 24:
        if (Sce_flag_test(0x318) && game->area_no < 3) {
            if (Sce_flag_test(0x55)) {
                game->exit_stage_no = 0x1B;
            } else {
                game->exit_stage_no = 3;
            }
            game->exit_area_no = 1;
            return 0;
        }
        return 2;
    case 2:
        if (Sce_flag_test(0x319)) {
            game->exit_stage_no = 5;
            game->exit_area_no = 0;
            return 0;
        }
        return 2;
    case 3:
        if (Sce_flag_test(0x31A)) {
            game->exit_stage_no = 6;
            game->exit_area_no = 0;
            return 0;
        }
        return 2;
    case 5:
        if (Sce_flag_test(0x31B) && (game->area_no < 3 || game->area_no == 5)) {
            game->exit_stage_no = 8;
            game->exit_area_no = 0;
            return 0;
        }
        return 2;
    case 9:
        if (Sce_flag_test(0x31C) && game->area_no == 0) {
            game->exit_stage_no = 0xC;
            game->exit_area_no = 0;
            return 0;
        }
        return 2;
    case 12:
        if (Sce_flag_test(0x31A)) {
            game->exit_stage_no = 6;
            game->exit_area_no = 0;
            return 0;
        }
        return 2;
    case 15:
        if (Sce_flag_test(0x31F)) {
            game->exit_stage_no = 0x12;
            game->exit_area_no = 0;
            return 0;
        }
        return 2;
    case 22:
        if (Sce_flag_test(0x31D) && game->area_no >= 2) {
            game->exit_stage_no = 0x19;
            game->exit_area_no = 3;
            return 0;
        }
        return 2;
    }
    return 1;
}

/* Special items 14 to 17, which have three grades: shows the acts-by-itself message if any of the
   entry's three story flags is on. */
void Sub_screen_graded_note_step(SUB_SCREEN_WORK *subp) {
    switch (((s8 *)subp)[2]) {
    case 0:
        if (Sce_flag_test(Sub_screen_item_flag_tbl[((u8 *)subp)[4]] + 0x520) ||
            Sce_flag_test(Sub_screen_item_flag_tbl[((u8 *)subp)[4]] + 0x521) ||
            Sce_flag_test(Sub_screen_item_flag_tbl[((u8 *)subp)[4]] + 0x522)) {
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

/* Page 4, Buster Parts: loads the page and draws the gauges every frame. The Close choice goes back
   to the top menu. When the cursor moves, in the equipped slots (Moji_flag3 0x10000) or in the parts
   list, restarts the gauges' easing. */
s32 Sub_screen_parts_run(SUB_SCREEN_WORK* subp) {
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
        Game_logo_open(2, 0x20007);
        Sub_screen_rb_parts_draw();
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
                    Sub_screen_gauge_ease_set(subp);
                }
            } else {
                if ((*(u32 *)0x80098B30) & 0x40000) {
                    Sub_screen_gauge_ease_set(subp);
                }
            }
        }
        Sub_screen_rb_parts_draw();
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

/* Starts a 3-step ease of the status gauges: each of the ten values shown now becomes the start
   value, and ease_left is set to 3. */
void Sub_screen_gauge_ease_set(SUB_SCREEN_WORK* s) {
    u8 a = ((SUB_SCREEN_GAUGES *)s)->gauge[0].now;
    u8 b = ((SUB_SCREEN_GAUGES *)s)->gauge[0].now2;
    u8 c = ((SUB_SCREEN_GAUGES *)s)->gauge[1].now;
    u8 d = ((SUB_SCREEN_GAUGES *)s)->gauge[1].now2;
    u8 e = ((SUB_SCREEN_GAUGES *)s)->gauge[2].now;
    u8 f = ((SUB_SCREEN_GAUGES *)s)->gauge[2].now2;
    u8 g = ((SUB_SCREEN_GAUGES *)s)->gauge[3].now;
    u8 h = ((SUB_SCREEN_GAUGES *)s)->gauge[3].now2;
    u8 i = ((SUB_SCREEN_GAUGES *)s)->gauge[4].now;
    u8 j = ((SUB_SCREEN_GAUGES *)s)->gauge[4].now2;

    *(u8 *)&s->ease_left = 3;
    ((SUB_SCREEN_GAUGES *)s)->gauge[0].from = a;
    ((SUB_SCREEN_GAUGES *)s)->gauge[0].from2 = b;
    ((SUB_SCREEN_GAUGES *)s)->gauge[1].from = c;
    ((SUB_SCREEN_GAUGES *)s)->gauge[1].from2 = d;
    ((SUB_SCREEN_GAUGES *)s)->gauge[2].from = e;
    ((SUB_SCREEN_GAUGES *)s)->gauge[2].from2 = f;
    ((SUB_SCREEN_GAUGES *)s)->gauge[3].from = g;
    ((SUB_SCREEN_GAUGES *)s)->gauge[3].from2 = h;
    ((SUB_SCREEN_GAUGES *)s)->gauge[4].from = i;
    ((SUB_SCREEN_GAUGES *)s)->gauge[4].from2 = j;
}

void Sub_screen_gauge_set2(s32 x0, s32 y0, s32 power, s32 infi);
void Sub_screen_gauge_set(s32 x0, s32 y0, s32 power, s32 flag);
void Sub_screen_status_param_set(s32 weapon);

/* Moves the ten shown gauge values from their start toward their target while ease_left counts down, then
   draws them: mode 0 draws the buster parts page's four doubled gauges, mode 1 the weapon page's five
   gauges and, when message_no is not 0, its numbers. */
void Sub_screen_gauge_draw(SUB_SCREEN_WORK *subp, s32 mode) {
    SUB_SCREEN_GAUGES *p = (SUB_SCREEN_GAUGES *)subp;

    if (((SUB_SCREEN_WORK *)p)->ease_left != 0) {
        p->gauge[0].now = p->gauge[0].to - (((p->gauge[0].to - p->gauge[0].from) * ((SUB_SCREEN_WORK *)p)->ease_left) >> 2);
        p->gauge[0].now2 = p->gauge[0].to2 - (((p->gauge[0].to2 - p->gauge[0].from2) * ((SUB_SCREEN_WORK *)p)->ease_left) >> 2);
        p->gauge[1].now = p->gauge[1].to - (((p->gauge[1].to - p->gauge[1].from) * ((SUB_SCREEN_WORK *)p)->ease_left) >> 2);
        p->gauge[1].now2 = p->gauge[1].to2 - (((p->gauge[1].to2 - p->gauge[1].from2) * ((SUB_SCREEN_WORK *)p)->ease_left) >> 2);
        p->gauge[2].now = p->gauge[2].to - (((p->gauge[2].to - p->gauge[2].from) * ((SUB_SCREEN_WORK *)p)->ease_left) >> 2);
        p->gauge[2].now2 = p->gauge[2].to2 - (((p->gauge[2].to2 - p->gauge[2].from2) * ((SUB_SCREEN_WORK *)p)->ease_left) >> 2);
        p->gauge[3].now = p->gauge[3].to - (((p->gauge[3].to - p->gauge[3].from) * ((SUB_SCREEN_WORK *)p)->ease_left) >> 2);
        p->gauge[3].now2 = p->gauge[3].to2 - (((p->gauge[3].to2 - p->gauge[3].from2) * ((SUB_SCREEN_WORK *)p)->ease_left) >> 2);
        p->gauge[4].now = p->gauge[4].to - (((p->gauge[4].to - p->gauge[4].from) * ((SUB_SCREEN_WORK *)p)->ease_left) >> 2);
        p->gauge[4].now2 = p->gauge[4].to2 - (((p->gauge[4].to2 - p->gauge[4].from2) * ((SUB_SCREEN_WORK *)p)->ease_left) >> 2);
        (*(u8 *)&((SUB_SCREEN_WORK *)p)->ease_left)--;
    } else {
        p->gauge[0].now = p->gauge[0].to;
        p->gauge[0].now2 = p->gauge[0].to2;
        p->gauge[1].now = p->gauge[1].to;
        p->gauge[1].now2 = p->gauge[1].to2;
        p->gauge[2].now = p->gauge[2].to;
        p->gauge[2].now2 = p->gauge[2].to2;
        p->gauge[3].now = p->gauge[3].to;
        p->gauge[3].now2 = p->gauge[3].to2;
        p->gauge[4].now = p->gauge[4].to;
        p->gauge[4].now2 = p->gauge[4].to2;
    }

    if (mode == 0) {
        Sub_screen_gauge_set(0xCB, 0x28, p->gauge[0].now, 0);
        Sub_screen_gauge_set(0xCB, 0x28, p->gauge[0].now2, 1);
        Sub_screen_gauge_set(0xCB, 0x32, p->gauge[1].now, 0);
        Sub_screen_gauge_set(0xCB, 0x32, p->gauge[1].now2, 1);
        Sub_screen_gauge_set(0xCB, 0x3C, p->gauge[2].now, 0);
        Sub_screen_gauge_set(0xCB, 0x3C, p->gauge[2].now2, 1);
        Sub_screen_gauge_set(0xCB, 0x46, p->gauge[3].now, 0);
        Sub_screen_gauge_set(0xCB, 0x46, p->gauge[3].now2, 1);
    } else {
        Sub_screen_gauge_set2(0xA4, 0x9E, p->gauge[0].now, p->gauge[0].unlimited);
        Sub_screen_gauge_set2(0xA4, 0xA8, p->gauge[1].now, p->gauge[1].unlimited);
        Sub_screen_gauge_set2(0xA4, 0xB2, p->gauge[2].now, p->gauge[2].unlimited);
        Sub_screen_gauge_set2(0xA4, 0xBC, p->gauge[3].now, p->gauge[3].unlimited);
        Sub_screen_gauge_set2(0xA4, 0xC6, p->gauge[4].now, p->gauge[4].unlimited);
        if (((SUB_SCREEN_WORK *)p)->message_no != 0) {
            Sub_screen_status_param_set(((SUB_SCREEN_WORK *)p)->message_no);
        }
    }
}

void Sub_screen_gauge_draw(SUB_SCREEN_WORK*, s32);

/* Works out the buster part bonuses of the sub screen record and draws them as gauges. */
void Sub_screen_rb_parts_draw(void) {
    Sub_screen_rb_parts_calc(&Sub_screen_work);
    Sub_screen_gauge_draw(&Sub_screen_work, 0);
}

/* Page 5, Special Weapons: shows the weapon the player brought (player 0x172) with a menu: look through
   the weapon list, equip or remove the weapon (no question asked), or close. The list shows the picture
   and gauges of each owned weapon under the cursor, and its text on confirm. */
/* 0x80098A58 is Moji_flag and 0x80098B30 is Moji_flag3; by name the compiler would go through gp. */
s32 Sub_screen_weapon_run(SUB_SCREEN_WORK *subp) {
    extern u8 Sub_screen_parts_slot;
    void Sub_screen_status_calc(SUB_SCREEN_WORK *subp, s32 weapon);
    void Text_arg_item_set();
    PL_WORK *player = &Player_work;
    u16 pad = Pad_pressed;
    s32 weapon;
    s32 selected;

    switch (subp->routine_1) {
    case 0:
        MojiTaskKill();
        Game_logo_kill(-1);
        Cd_read_comb((CD_COMB)0xCD);
        subp->message_no = 0;
        subp->routine_1++;
        break;
    case 1:
        if (Cd_read_sync2() != 0) {
            break;
        }
        Cd_file_seek(0x16);
        if (player->weapon_right_no != 0) {
            MojiTaskExec(0, 0x801F2000, 0x5C);
        } else {
            MojiTaskExec(0, 0x801F2000, 0x5D);
        }
        if (!(*(u32 *)0x80098A58 & 0x04000000)) {
            MojiTaskExec(1, 0x801F2000, 0x2F);
            if (player->chosen_weapon_no == 0) {
                Game_logo_open(0, 0x2001C);
            }
            Game_logo_open(1, 0x20009);
            Game_logo_open(2, 0x20017);
            Game_logo_open(3, 0x20008);
            Sub_screen_status_calc(subp, 0);
        }
        Sub_screen_gauge_draw(subp, 1);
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
                if (player->chosen_weapon_no == 0) {
                    MojiTaskExec(0, 0x801F2000, 0x61);
                } else if (player->weapon_mode <= 0) {
                    MojiTaskExec(0, 0x801F2000, 0x60);
                } else if (player->weapon_on == 0) {
                    Text_arg_item_set(player->chosen_weapon_no + 0x80);
                    MojiTaskExec(0, 0x801F2000, 0x5E);
                    player->weapon_on = 1;
                    player->weapon_right_no = player->chosen_weapon_no;
                } else {
                    MojiTaskExec(0, 0x801F2000, 0x5F);
                    player->weapon_on = 0;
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
        Sub_screen_gauge_draw(subp, 1);
        break;
    case 3:
        selected = Sub_screen_parts_slot;
        subp->pick = selected;
        if ((subp->message_no = selected) != 0) {
            subp->message_no = selected + 1;
        }
        weapon = subp->message_no;
        if (subp->pick < 0xD && Sce_flag_test(weapon + 0x4C0)) {
            Game_logo_open(1, (subp->pick + 9) | 0x20000);
            if (player->chosen_weapon_no == weapon) {
                Game_logo_open(0, 0x2001C);
            } else {
                Game_logo_kill(0);
            }
            Sub_screen_status_calc(subp, weapon);
        } else {
            subp->message_no = 0;
            Game_logo_open(1, 0x20016);
            Game_logo_kill(0);
            Sub_screen_status_calc(subp, -1);
        }
        if (*(u32 *)0x80098B30 & 0x40000) {
            Sub_screen_gauge_ease_set(subp);
        }
        if (*(u32 *)0x80098A58 & 0x40000000) {
            if (subp->pick == 0xD) {
                Sound_call(0x82, 1, 0);
                subp->routine_1 += 2;
            } else if (Sce_flag_test(weapon + 0x4C0)) {
                Sound_call(0x82, 1, 0);
                MojiTaskExec(0, 0x801F2000, subp->pick + 0xE4);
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
        Sub_screen_gauge_draw(subp, 1);
        break;
    case 4:
        if (!(*(u32 *)0x80098A58 & 0x08000000)) {
            subp->routine_1 = 3;
            ((u8 *)subp)[2] = 0;
        }
        Sub_screen_gauge_draw(subp, 1);
        break;
    case 5:
        if (!(*(u32 *)0x80098A58 & 0x08000000)) {
            subp->routine_1 = 1;
            ((u8 *)subp)[2] = 0;
        }
        Sub_screen_gauge_draw(subp, 1);
        break;
    case 6:
        if (Cd_read_sync2() == 0) {
            *(s32 *)subp = 0;
        }
        break;
    }
    return 0;
}

s32 Pl_pad_layout_set(PL_WORK *, s32);
extern s32 Option_menu_script;

/* Page 6, Options: runs the options menu text (Option_menu_script) until it answers or Start is pressed,
   then loads the chosen pad button layout and goes back to the top menu. */
s32 Sub_screen_option_run(SUB_SCREEN_WORK *subp) {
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
        MojiTaskExec(0, Option_menu_script, -1);
        subp->routine_1++;
        break;
    case 2:
        if (((*(u32 *)0x80098A58) & 0x40000000) || (Pad_pressed & 8)) {
            if (Pad_pressed & 8) {
                Sound_call(0x83, 1, 0);
            }
            MojiTaskKill();
            Pl_pad_layout_set(&Player_work, Game_work.pad_layout);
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
extern s32 Sub_screen_reset_ask_script;
extern s32 Sub_screen_reset_confirm_script;
void Title_task(void);

/* Page 7, the reset prompt: asks, then asks again. Yes both times stops the sound, clears story flag
   0x1FE and restarts at the title screen; No goes back to the top menu. */
s32 Sub_screen_reset_run(SUB_SCREEN_WORK *subp) {
    u32 flags;

    Sub_screen_basic_param_set();
    switch (subp->routine_1) {
    case 0:
        MojiTaskExec(0, Sub_screen_reset_ask_script, -1);
        subp->routine_1++;
        break;
    case 1:
        flags = *(u32 *)0x80098A58;
        if (flags & 0x40000000) {
            if (!(flags & 0xFF)) {
                MojiTaskExec(0, Sub_screen_reset_confirm_script, -1);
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
                Talk_reset();
                Game_logo_init();
                Card_menu_reset();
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
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/sub_scrn", Sub_screen_close_run);
#else
/* Page 8, closing the sub screen: if the weapon or the buster parts changed, switches the player's
   shots off and on again and, for a new weapon, removes the player's shots. Returns 1, which ends
   the sub screen. */
unknown_t Sub_screen_close_run(SUB_SCREEN_WORK* subp) {
    PL_WORK* pp = &Player_work;

    if (((subp->weapon_no != pp->weapon_right_no) ||
         (subp->parts_before != *(u16 *)&pp->rb_parts_equip_data[0])) ||
        (subp->rb_parts_no_2 != pp->rb_parts_equip_data[2])) {

        Pl00_shot_enable_off(pp);
        Pl00_shot_enable_on(pp);

        if (subp->weapon_no != pp->weapon_right_no)
            Obj_work_flag_change(WORK_PL_SHL, WORK_KILL);

        pp->blink = 0;
    }
    return (1);
}
#endif

/* Tests for Triangle or Start. On a press, plays the cancel sound, removes the text and the
 * screen sprites, starts reading the file that leaves the page and returns 1. */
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
/* L1 or R1 turns to the previous or next page: routine_0 goes round 2 to 6, and the two
 * smaller steps start again. */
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

/* Sorts the 32 buster part numbers at player 0x454 by their attack bonus, largest first.
 * Empty entries (0) go to the end and equal parts keep their order. */
void Sub_screen_sort_attack(void) {
    s32 pass, i;
    u8 part_a, part_b;

    PL_WORK* player;

    player = &Player_work;

    for (pass = 0; pass < 0x1f; pass++) {
        for (i = 0; i < 0x1f - pass; i++) {
            if (!(part_b = player->rb_parts_sort_data[i + 1]))
                continue;
            if ((!(part_a = player->rb_parts_sort_data[i])) ||
                (Rock_buster_parts_tbl[part_a - 1].attack_level <
                 Rock_buster_parts_tbl[part_b - 1].attack_level))
                Sub_screen_sort_sub(player, i, i + 1);
        }
    }
}

/* Sorts the 32 buster part numbers at player 0x454 by their ammo bonus, largest first.
 * Empty entries (0) go to the end and equal parts keep their order. */
void Sub_screen_sort_energy(void) {
    s32 pass, i;
    u8 part_a, part_b;

    PL_WORK* player;

    player = &Player_work;

    for (pass = 0; pass < 0x1f; pass++) {
        for (i = 0; i < 0x1f - pass; i++) {
            if (!(part_b = player->rb_parts_sort_data[i + 1]))
                continue;
            if ((!(part_a = player->rb_parts_sort_data[i])) ||
                (Rock_buster_parts_tbl[part_a - 1].bullet_level <
                 Rock_buster_parts_tbl[part_b - 1].bullet_level))
                Sub_screen_sort_sub(player, i, i + 1);
        }
    }
}

/* Sorts the 32 buster part numbers at player 0x454 by their range bonus, largest first.
 * Empty entries (0) go to the end and equal parts keep their order. */
void Sub_screen_sort_range(void) {
    s32 pass, i;
    u8 part_a, part_b;

    PL_WORK* player;

    player = &Player_work;

    for (pass = 0; pass < 0x1f; pass++) {
        for (i = 0; i < 0x1f - pass; i++) {
            if (!(part_b = player->rb_parts_sort_data[i + 1]))
                continue;
            if ((!(part_a = player->rb_parts_sort_data[i])) ||
                (Rock_buster_parts_tbl[part_a - 1].dist_level <
                 Rock_buster_parts_tbl[part_b - 1].dist_level))
                Sub_screen_sort_sub(player, i, i + 1);
        }
    }
}

/* Sorts the 32 buster part numbers at player 0x454 by their rapid-fire bonus, largest first.
 * Empty entries (0) go to the end and equal parts keep their order. */
void Sub_screen_sort_rapid(void) {
    s32 pass, i;
    u8 part_a, part_b;

    PL_WORK* player;

    player = &Player_work;

    for (pass = 0; pass < 0x1f; pass++) {
        for (i = 0; i < 0x1f - pass; i++) {
            if (!(part_b = player->rb_parts_sort_data[i + 1]))
                continue;
            if ((!(part_a = player->rb_parts_sort_data[i])) ||
                (Rock_buster_parts_tbl[part_a - 1].repeat_level <
                 Rock_buster_parts_tbl[part_b - 1].repeat_level))
                Sub_screen_sort_sub(player, i, i + 1);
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
/* Swaps two entries of the buster part list at player 0x454. */
void Sub_screen_sort_sub(PL_WORK* player, s32 a, s32 b) {
    u8 held;

    held = player->rb_parts_sort_data[a];
    player->rb_parts_sort_data[a] = player->rb_parts_sort_data[b];
    player->rb_parts_sort_data[b] = held;
}
#endif

#ifndef ACCEPT_REORDERING_BULLSHIT
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/sub_scrn", Sub_screen_rb_parts_set);
#else
/* Sets the buster's four levels (weapon 1) to the sum of the equipped parts' bonuses, at
 * most 7 each. Two part slots count, or three once story flag 0x526 is set. */
void Sub_screen_rb_parts_set(void) {
    s32 slots, slot, part;

    PL_WORK* player;

    player = &Player_work;

    if (Sce_flag_test(PL_KEY_ITEM_06))
        slots = 3;
    else
        slots = 2;

    player->weapon_data[1].attack_level = 0x00;
    player->weapon_data[1].bullet_level = 0x00;
    player->weapon_data[1].dist_level = 0x00;
    player->weapon_data[1].repeat_level = 0x00;

    for (slot = 0; slot < slots; slot++) {
        if (!(part = player->rb_parts_equip_data[slot]))
            continue;
        player->weapon_data[1].attack_level +=
            Rock_buster_parts_tbl[part - 1].attack_level;
        player->weapon_data[1].bullet_level +=
            Rock_buster_parts_tbl[part - 1].bullet_level;
        player->weapon_data[1].dist_level +=
            Rock_buster_parts_tbl[part - 1].dist_level;
        player->weapon_data[1].repeat_level +=
            Rock_buster_parts_tbl[part - 1].repeat_level;
    }
    if (player->weapon_data[1].attack_level > 0x07)
        player->weapon_data[1].attack_level = 0x07;

    if (player->weapon_data[1].bullet_level > 0x07)
        player->weapon_data[1].bullet_level = 0x07;

    if (player->weapon_data[1].dist_level > 0x07)
        player->weapon_data[1].dist_level = 0x07;

    if (player->weapon_data[1].repeat_level > 0x07)
        player->weapon_data[1].repeat_level = 0x07;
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
/* Fills the two sets of buster gauges from the parts: the first from the equipped parts;
 * the second the same while message task 0 runs, else without the selected slot's part
 * (cursor in the equipped slots) or with the part under the parts list's cursor put in it. */
void Sub_screen_rb_parts_calc(SUB_SCREEN_WORK *subp) {
    extern u8 Sub_screen_parts_slot;
    extern u8 Sub_screen_try_part;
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
            if (slot != Sub_screen_parts_slot && part != 0) {
                Sub_screen_rb_parts_calc_sub01(subp, part - 1);
            }
        }
    } else {
        for (slot = 0; slot < slots; slot++) {
            part = player->rb_parts_equip_data[slot];
            if (part != 0) {
                Sub_screen_rb_parts_calc_sub00(subp, part - 1);
            }
            if (slot == Sub_screen_parts_slot) {
                part = Sub_screen_try_part;
            }
            if (part != 0) {
                Sub_screen_rb_parts_calc_sub01(subp, part - 1);
            }
        }
    }
}

#endif

/* Adds one part (row of the part table) to the first gauges, those of the equipped parts:
 * 10 a level, at most 70, and at most 40 for rapid fire. */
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

/* Adds one part (row of the part table) to the second gauges, those of the set being compared:
 * 10 a level, at most 70, and at most 40 for rapid fire. */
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

extern u8 Weapon_gauge_tbl[][5][4];
extern u16 Weapon_gauge_row_tbl[];

/* Sets the targets of the weapon's five status gauges from its levels, or all to 0 for a
 * negative weapon. A table value of 0xFF becomes a full gauge (0x58) marked unlimited. */
void Sub_screen_status_calc(SUB_SCREEN_WORK *subp, s32 weapon) {
    SUB_SCREEN_GAUGES *work = (SUB_SCREEN_GAUGES *)subp;
    PL_WORK *player = &Player_work;

    if (weapon < 0) {
        work->gauge[0].to = work->gauge[0].unlimited = 0;
        work->gauge[1].to = work->gauge[1].unlimited = 0;
        work->gauge[2].to = work->gauge[2].unlimited = 0;
        work->gauge[3].to = work->gauge[3].unlimited = 0;
        work->gauge[4].to = work->gauge[4].unlimited = 0;
        return;
    }

    work->gauge[0].to = Weapon_gauge_tbl[Weapon_gauge_row_tbl[weapon]][0][player->weapon_data[weapon].attack_level];
    work->gauge[1].to = Weapon_gauge_tbl[Weapon_gauge_row_tbl[weapon]][1][player->weapon_data[weapon].bullet_level];
    work->gauge[2].to = Weapon_gauge_tbl[Weapon_gauge_row_tbl[weapon]][2][player->weapon_data[weapon].dist_level];
    work->gauge[3].to = Weapon_gauge_tbl[Weapon_gauge_row_tbl[weapon]][3][player->weapon_data[weapon].repeat_level];
    work->gauge[4].to = Weapon_gauge_tbl[Weapon_gauge_row_tbl[weapon]][4][player->weapon_data[weapon].special_level];

    if (work->gauge[0].to == 0xFF) {
        work->gauge[0].to = 0x58;
        work->gauge[0].unlimited = 1;
    } else {
        work->gauge[0].unlimited = 0;
    }
    if (work->gauge[1].to == 0xFF) {
        work->gauge[1].to = 0x58;
        work->gauge[1].unlimited = 1;
    } else {
        work->gauge[1].unlimited = 0;
    }
    if (work->gauge[2].to == 0xFF) {
        work->gauge[2].to = 0x58;
        work->gauge[2].unlimited = 1;
    } else {
        work->gauge[2].unlimited = 0;
    }
    if (work->gauge[3].to == 0xFF) {
        work->gauge[3].to = 0x58;
        work->gauge[3].unlimited = 1;
    } else {
        work->gauge[3].unlimited = 0;
    }
    if (work->gauge[4].to == 0xFF) {
        work->gauge[4].to = 0x58;
        work->gauge[4].unlimited = 1;
    } else {
        work->gauge[4].unlimited = 0;
    }
}

/* Draws one thin gauge bar of length power. With second set it is the second bar of a pair,
 * 2 lines lower and from another row of the picture. A first bar at full (70, or 40 on the line at y 0x46)
 * also gets a small sprite, probably the word for maximum. */
void Sub_screen_gauge_set(s32 x0, s32 y0, s32 power, s32 second) {
    POLY_FT4 *first, *prim;

    first = prim = PRIM_PTR(POLY_FT4);

    *(u32*)prim = ((u32)(prim + 1) & 0x00ffffff) | 0x09000000;
    *(u32*)&prim->r0 = 0x2c808080;

    prim->x0 = prim->x2 = x0;
    prim->x1 = prim->x3 = x0 + power + 0x06;
    prim->y0 = prim->y1 = y0 + second * 0x02;
    prim->y2 = prim->y3 = y0 + second * 0x02 + 0x05;

    prim->tpage = 0x0c;
    prim->clut = 0xfa0c >> 2;

    *(u16*)&prim->u0 = 0x60 | ((0x90 + second * 0x08) << 8);
    *(u16*)&prim->u1 = 0x61 | ((0x90 + second * 0x08) << 8);
    *(u16*)&prim->u2 = 0x60 | ((0x95 + second * 0x08) << 8);
    *(u16*)&prim->u3 = 0x61 | ((0x95 + second * 0x08) << 8);

    prim++;

    *(u32*)prim = ((u32)(prim + 1) & 0x00ffffff) | 0x09000000;
    *(u32*)&prim->r0 = 0x2c808080;

    prim->x0 = prim->x2 = x0 + power + 0x06;
    prim->x1 = prim->x3 = x0 + power + 0x0a;
    prim->y0 = prim->y1 = y0 + second * 0x02;
    prim->y2 = prim->y3 = y0 + second * 0x02 + 0x05;

    prim->tpage = 0x0c;
    prim->clut = 0xfa0c >> 2;

    *(u16*)&prim->u0 = 0x6f | ((0x90 + second * 0x08) << 8);
    *(u16*)&prim->u1 = 0x73 | ((0x90 + second * 0x08) << 8);
    *(u16*)&prim->u2 = 0x6f | ((0x95 + second * 0x08) << 8);
    *(u16*)&prim->u3 = 0x73 | ((0x95 + second * 0x08) << 8);

    prim++;

    if ((!second) && (((y0 != 0x46) && (power == 0x0a * 7)) ||
                    ((y0 == 0x46) && (power == 0x0a * 4)))) {
        *(u32*)prim = ((u32)(prim + 1) & 0x00ffffff) | 0x04000000;
        *(u32*)&prim->r0 = 0x64808080;
        ((SPRT*)prim)->x0 = x0 + 0x0a + (power == 0x0a * 7) * 0x0e;
        ((SPRT*)prim)->y0 = y0;
        *(u32*)&(((SPRT*)prim)->u0) = 0x28 | (0xf0 << 8) | ((0xfa08 >> 2) << 16);
        *(u32*)&(((SPRT*)prim)->w) = 0x00060018;

        prim++;
    }
    addPrims(&Draw_buf_now->x70[2], first, prim - 1);
    PRIM_PTR(POLY_FT4) = prim;
}

/* Draws one 8-line weapon status gauge of length power with its end cap. When infi is set
 * and the gauge is full (88) a sprite is drawn over it, probably the unlimited mark. */
void Sub_screen_gauge_set2(s32 x0, s32 y0, s32 power, s32 infi) {
    POLY_FT4 *first, *prim;

    first = prim = PRIM_PTR(POLY_FT4);

    *(u32*)prim = ((u32)(prim + 1) & 0x00ffffff) | 0x09000000;
    *(u32*)&prim->r0 = 0x2c808080;

    prim->x0 = prim->x2 = x0;
    prim->x1 = prim->x3 = x0 + power;
    prim->y0 = prim->y1 = y0;
    prim->y2 = prim->y3 = y0 + 0x08;

    prim->tpage = 0x0c;
    prim->clut = 0xfa0c >> 2;

    *(u16*)&prim->u0 = 0x48 | (0x90 << 8);
    *(u16*)&prim->u1 = 0x49 | (0x90 << 8);
    *(u16*)&prim->u2 = 0x48 | (0x98 << 8);
    *(u16*)&prim->u3 = 0x49 | (0x98 << 8);

    prim++;

    *(u32*)prim = ((u32)(prim + 1) & 0x00ffffff) | 0x09000000;
    *(u32*)&prim->r0 = 0x2c808080;

    prim->x0 = prim->x2 = x0 + power;
    prim->x1 = prim->x3 = x0 + power + 0x04;
    prim->y0 = prim->y1 = y0;
    prim->y2 = prim->y3 = y0 + 0x08;

    prim->tpage = 0x0c;
    prim->clut = 0xfa0c >> 2;

    *(u16*)&prim->u0 = 0x4c | (0x90 << 8);
    *(u16*)&prim->u1 = 0x50 | (0x90 << 8);
    *(u16*)&prim->u2 = 0x4c | (0x98 << 8);
    *(u16*)&prim->u3 = 0x50 | (0x98 << 8);

    prim++;

    if ((infi) && (power == 88)) {
        *(u32*)prim = ((u32)(prim + 1) & 0x00ffffff) | 0x04000000;
        *(u32*)&prim->r0 = 0x64808080;
        ((SPRT*)prim)->x0 = x0 + 0x18;
        ((SPRT*)prim)->y0 = y0;
        *(u32*)&(((SPRT*)prim)->u0) = 0x28 | (0xf8 << 8) | ((0xfa08 >> 2) << 16);
        *(u32*)&(((SPRT*)prim)->w) = 0x00080028;

        prim++;
    }
    addPrims(&Draw_buf_now->x70[2], first, prim - 1);
    PRIM_PTR(POLY_FT4) = prim;
}

SPRT *Sub_screen_basic_param_set_sub(SPRT *ptr, u32 pos, s32 num, s32 flag);

/* Draws the sub screen's life gauge (one piece for each 16 points of the maximum), the zenny count
   and the play time as hours and minutes. */
s32 Sub_screen_basic_param_set(void) {
    SPRT *ptr, *first;
    s32 lastSeg;
    s32 life;
    s32 seg;
    u32 uv;

    first = ptr = PRIM_PTR(SPRT);
    lastSeg = (((PLAYER_WORK *)&Player_work)->life_max - 1) >> 4;
    life = ((PLAYER_WORK *)&Player_work)->life;
    *(u32 *)ptr = 0x02000000;
    ((u32 *)ptr)[1] = 0xE100000D;
    ((u32 *)ptr)[2] = 0;
    *(u32 *)ptr = ((u32)(ptr + 1) & 0x00FFFFFF) | 0x02000000;
    ptr++;

    for (seg = 0; seg <= lastSeg; seg++) {
        *(u32 *)ptr = ((u32)(ptr + 1) & 0x00FFFFFF) | 0x04000000;
        *(u32 *)&ptr->r0 = 0x64808080;
        *(u32 *)&ptr->x0 = (seg * 5 + 0x31) | 0x00240000;
        *(u32 *)&ptr->w = 0x00080008;
        if (seg * 16 < life) {
            if (seg * 16 < life - 16 || !(life & 0xF)) {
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

/* Draws a number as digit sprites right to left and returns the next free sprite. flag: low byte
   digit count; 0x100 blanks leading zeros; 0x200 also blanks a zero in the ones place. */
SPRT* Sub_screen_basic_param_set_sub(SPRT* ptr, u32 pos, s32 num, s32 flag) {
    s32 place, digit;

    for (place = (flag & 0xFF) - 1; place >= 0x00; place--) {
        digit = num % 10;
        if (((place == (flag & 0xFF) - 1) && (!(flag & 0x0200))) || (num) ||
            (!(flag & 0x0100))) {
            *(u32*)ptr = ((u32)(ptr + 1) & 0x00FFFFFF) | 0x04000000;
            *(u32*)&ptr->r0 = 0x64808080;
            *(u32*)&ptr->x0 = place * 0x07 + pos;
            *(u32*)&ptr->w = 0x00080008;
            *(u32*)&ptr->u0 = (digit * 0x08 + 0x60) | (0xB0 << 8) | (0xF9D4 << 14);
            ptr++;
        }
        num /= 10;
    }
    return ptr;
}

s32 Weapon_ammo_max_get(PL_WORK *arg0, s32 arg1);
SPRT *Sub_screen_status_param_set_sub(SPRT *ptr, u32 pos, s32 num, s32 flag);

/* Draws a weapon's ammunition on the status screen as current / maximum; nothing if the maximum is
   unlimited (0x7FFF). */
void Sub_screen_status_param_set(s32 weapon) {
    SPRT *ptr, *first;
    s32 ammo;
    s32 ammoMax;

    first = ptr = PRIM_PTR(SPRT);
    ammo = *(s16 *)&Player_work.weapon_data[weapon].ammo;
    ammoMax = Weapon_ammo_max_get(&Player_work, weapon);
    if (ammoMax < 0x7FFF) {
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

        ptr = Sub_screen_status_param_set_sub(ptr, 0x8C00B4, ammo, 4);
        ptr = Sub_screen_status_param_set_sub(ptr, 0x8C00D8, ammoMax, 4);

        addPrims(&Draw_buf_now->x70[2], first, ptr - 1);
        PRIM_PTR(SPRT) = ptr;
    }
}

/* The same digit drawing as Sub_screen_basic_param_set_sub with the status screen's smaller
   digits. */
SPRT* Sub_screen_status_param_set_sub(SPRT* ptr, u32 pos, s32 num, s32 flag) {
    s32 place, digit;

    for (place = (flag & 0xFF) - 1; place >= 0x00; place--) {
        digit = num % 10;
        if (((place == (flag & 0xFF) - 1) && (!(flag & 0x0200))) || (num) ||
            (!(flag & 0x0100))) {
            *(u32*)ptr = ((u32)(ptr + 1) & 0x00FFFFFF) | 0x04000000;
            *(u32*)&ptr->r0 = 0x64808080;
            *(u32*)&ptr->x0 = place * 0x07 + pos;
            *(u32*)&ptr->w = 0x00080006;
            *(u32*)&ptr->u0 = (digit * 0x08) | (0xC0 << 8) | (0xFA08 << 14);
            ptr++;
        }
        num /= 10;
    }
    return ptr;
}

/* Draws the sub screen's background: 5 by 7 tiles of 64 pixels that slide diagonally with the
   frame counter. */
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

void Sound_call2(s32, u8 *);

/* Called when play resumes after a menu or map screen: starts again the looping sounds that should
   be running (dash step 4, and weapons 4, 7, 12 and 13 while firing). */
void Sub_screen_sound_reinit(PL_WORK *player) {
    s32 arm;

    if ((*(s32 *)&player->mode & 0xFFFF00) == 0x40300) { /* act 3, step 4 */
        Sound_call(0x8C, 0, 0);
    }
    arm = *(s8 *)&player->arm_flags & 0xC0;
    if ((arm != 0) && (arm == 0x40)) {
        if (player->weapon_right_no == 4) {
            if (player->arm_state == 2) {
                Sound_call2(0x123, &player->part_pos[4].x);
            }
        }
        if ((player->weapon_right_no == 7) && (player->arm_state == 2)) {
            Sound_call2(0x12B, &player->part_pos[4].x);
        }
        if (player->weapon_right_no == 0xC) {
            if (player->arm_state == 2) {
                Sound_call2(0x134, &player->part_pos[4].x);
            }
        }
        if ((player->weapon_right_no == 0xD) && (player->arm_state == 2)) {
            Sound_call2(0x136, &player->part_pos[4].x);
        }
    }
}

extern s32 Map_screen_work; // sdata ($gp)
extern u8 Map_third_page_flag[4];    // word-cleared, then byte flag set (lui-accessed)

/* Resets the map screen's state and records whether the third map page is available (Game_work.story_phase
   is 9 or more). */
void Map_screen_init(void) {
    Map_screen_work = 0;
    *(u32*)Map_third_page_flag = 0;
    if (Game_work.story_phase < 9) {
        Map_third_page_flag[0] = 0;
    } else {
        Map_third_page_flag[0] = 1;
    }
}

void map_cursor_set(void);
void map_screen_set(void);
extern s16 Map_screen_page_file_tbl[];
extern s16 Map_screen_alt_file_tbl[];
extern s8 Map_screen_page;

/* One frame of the map screen: draws it and the cursor; left or L1 and right, R1 or cross change
   the floor page, loading its picture; triangle, Start or Select closes it (returns 1). */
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
                Map_screen_page--;
                if (Map_screen_page < 0) {
                    Map_screen_page = (*(s8 *)Map_third_page_flag > 0) ? 2 : 1;
                }
            } else {
                next = ++Map_screen_page;
                if (*(s8 *)Map_third_page_flag > 0 ? next >= 3 : next >= 2) {
                    work[5] = 0;
                }
            }
            Sound_call(0x82, 1, 0);
            work[0]++;
        }
        break;
    case 1:
        if (*(s8 *)Map_third_page_flag == 0) {
            Cd_read_comb((CD_COMB)Map_screen_page_file_tbl[Map_screen_page]);
        } else {
            Cd_read_comb((CD_COMB)Map_screen_alt_file_tbl[Map_screen_page]);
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

/* Queues the map picture as one textured quad covering the screen. */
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

/* Draws the animated marker on the map at the player's place, picked from the stage (and in stages
   3 and 27 the area); stages 23 and 29 show none. */
void map_cursor_set(void) {
    typedef struct {
        s16 x, y;
    } MapSpot_80062880;
    extern MapSpot_80062880 Map_screen_spot_tbl[];
    GAME_WORK *game = &Game_work;
    POLY_FT4 *prim;
    s32 place;
    s32 x;
    s32 y;
    u16 frame;
    s32 u;

    switch ((s8)(Game_work.stage_no - 3)) {
    case 0:
    case 24:
        place = game->area_no >= 3 ? 3 : game->area_no;
        break;
    case 12:
        place = 6;
        break;
    case 16:
        place = 10;
        break;
    case 25:
        place = 8;
        break;
    default:
        place = game->stage_no;
        break;
    case 20:
    case 26:
        return;
    }
    x = Map_screen_spot_tbl[place].x;
    y = Map_screen_spot_tbl[place].y;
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
