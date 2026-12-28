#ifndef ROCK_NEO_GAME_H
#define ROCK_NEO_GAME_H

#include "rock_neo.h"

void Game_logo_kill(unknown_t);

typedef struct {
    s32 time;
    u16 name[4];
    u16 xC[2];
} GW84_ENTRY; // 0x10 — one best time (Game_work.race_best)

typedef struct GAME_WORK {
    s8 routine_0;                       /* which Game_main_tbl routine runs: 0 reset, 1 stage load, 2 area enter,
                                           3 play, 4 sub screen, 5 support menu, 6 save, 7 area map, 8 city map,
                                           9 and 10 game over */
    s8 step;                            /* 0x01: step inside the routine */
    u8 x2[0x4 - 0x2];
    s32 x4;
    s16 bar_gap;                        /* 0x08: half height of the gap between the game-over bars */
    s16 reset_hold;                     /* 0x0A: frames Start and Select have been held */
    s32 time;                           /* 0x0C: play time in frames, 30 a second */
    s32 x10;                            /* saved with the game; nothing found that uses it */
    s32 clear_time;                     /* 0x14: play time copied at the end of the game */
    u16 difficultyUnlocked[2];
    s32 zennyCount;                     /* 0x1C: money in tens of zenny */
    s32 spent, spent_other;             /* 0x20: money spent; the second only in stage 6's shop */
    s32 repair_paid[4];                 /* 0x28: zenny given for city hall (500 in all), bank (200), police (250), library (200) */
    s32 repair_pool[2];                 /* 0x38: zenny given for ruined blocks: houses (150 each), condos (180 each) */
    u8 x40[0x4C - 0x40];
    s32 damage_taken;                   /* 0x4C */
    s8 stage_no, area_no;
    s8 story_phase;                     /* 0x52: picks each stage's files */
    s8 next_phase;                      /* 0x53: copied to story_phase at an area change */
    s8 pad_layout;                      /* 0x54: number of the button layout */
    s8 aim_pitch_flip;                  /* 0x55: not zero: the back key raises the aim, not the forward key */
    s8 aim_by_hand;                     /* 0x56: not zero: aim mode never follows the target */
    s8 x57;
    s8 mono;                            /* 0x58: not zero for mono sound */
    s8 small_map_off;                   /* 0x59: not zero hides the small map */
    s8 skip_ok;                         /* 0x5A: scenes may be skipped; gates Sce_skip_check's Sce_flag_test check */

    s8 difficulty;                      /* 0x5B */
    s16 stage_life, stage_life_max;     /* 0x5C: life shown by the stage's own gauge, a boss's as a rule */
    u16 karma;                          /* 0x60: guess: good and bad deeds, 0..0xFF; Sce_karma_add adds Sce_karma_tbl[n] */
    u16 stage_loads;                    /* 0x62: number of stage loads */
    u8 repair_pending[2];               /* 0x64: a donation waits to be applied: houses, condos */
    u8 ruined_count[2];                 /* 0x66: ruined blocks: houses, condos */
    s16 stage_file, area_file;          /* 0x68: disc files of the loaded stage and area */
    s16 x6C;                            /* set to -1 at a reset; nothing found that reads it */
    u8 x6E[0x70 - 0x6E];
    s16 equip_files[4];                 /* 0x70: loaded files of the armor, shoes and weapon; the fourth is only set to -1 */
    s8 exit_ok;                         /* 0x78: the support car can take the player away */
    s8 exit_stage_no, exit_area_no;     /* 0x79: where it goes */
    s8 x7B;
    u8 canteen;                         /* 0x7C: charges in the Energy Canteen, 16 life each */
    u8 canteen_max;                     /* 0x7D */
    s8 x7E[0x81 - 0x7E];
    s8 menu_request;                    /* 0x81: 1 asks for the support menu, 2 for the save menu */
    u8 run_flags;                       /* 0x82: bit 0 loaded from a save, bit 0x80 title demonstration */
    s8 aim_lock;                        /* 0x83: guess: 1 keeps the player in aim mode; not zero also stops the face turn and the map */
    GW84_ENTRY race_best[1]; // 0x84 — 0x10-stride entries indexed by Text_arg_index (count unknown)
} GAME_WORK;

typedef struct {
    u8 tag[4];
    u8 unk4, unk5, unk6, code;
    s16 unk8, unkA, unkC, unkE, unk10, unk12, unk14, unk16;
    s8 gap[16];

} UNK_PRIM_1;

typedef struct {
    int x0;
    s8 x4[0x70 - 0x4];
    u32 x70[3]; // OT list heads; [1]/[2] were the old x74/x78 (Moji_run
                // indexes this array by MOJI_TASK.x3D — sll 2, verified)
    u32 x7C;    // fourth head, used by Moji_run's tail
} UnkStruc_80098934;
extern UnkStruc_80098934* Draw_buf_now;

extern GAME_WORK Game_work;

extern void (*Game_main_tbl[])(GAME_WORK*);

void Game_time_step();
void Game_soft_reset_check();

void Game_task(void);

// GAME_WORK tbl funcs, zero-indexed
void Game_reset_step(GAME_WORK*);
void Game_stage_load_step(GAME_WORK*);
void Game_area_enter_step(GAME_WORK*);
void Game_play_step(GAME_WORK*);
void Game_sub_screen_step(GAME_WORK*);
void Game_support_step(GAME_WORK*);
void Game_save_menu_step(GAME_WORK*);
void Game_area_map_step(GAME_WORK*);
void Game_map_screen_step(GAME_WORK*);
void Game_over_step(GAME_WORK*);
void Game_over_white_step(GAME_WORK*);

#endif
