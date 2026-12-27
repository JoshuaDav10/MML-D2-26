#ifndef ROCK_NEO_GAME_H
#define ROCK_NEO_GAME_H

#include "rock_neo.h"

void Game_logo_kill(unknown_t);

typedef struct {
    u8 pad[4];
    u16 vals[6];
} GW84_ENTRY; // 0x10 — Game_work.x84_tbl entry

typedef struct GAME_WORK {
    s8 routine_0;
    s8 x1;
    u8 x2[0x4 - 0x2];
    s32 x4;
    s16 x8, xA;
    s32 time;
    s32 x10, x14;
    u16 difficultyUnlocked[2];
    s32 zennyCount;
    u8 x20[0x3C - 0x20];
    void* x3C;
    u8 x40[0x10];
    s8 stage_no, area_no;
    s8 x52, x53;
    s8 x54[0x5A - 0x54];
    s8 x5A;       // gates Sce_skip_check's Sce_flag_test check

    s8 x5B;
    s8 x5C[0x60 - 0x5C];
    u16 x60;      // Sce_karma_add accumulates Sce_karma_tbl[n], clamps to 0..0xFF
    u8 x62[0x68 - 0x62];
    s16 x68, x6A, x6C;
    u8 x6E[0x70 - 0x6E];
    s16 x70, x72, x74, x76;
    s8 x78[0x7C - 0x78];
    u8 x7C;
    u8 x7D;
    s8 x7E[0x81 - 0x7E];
    s8 x81;
    u8 x82;
    s8 x83;
    GW84_ENTRY x84_tbl[1]; // 0x84 — 0x10-stride entries indexed by D_800989D4 (count unknown)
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
    u32 x70[3]; // OT list heads; [1]/[2] were the old x74/x78 (func_80053B40
                // indexes this array by MOJI_TASK.x3D — sll 2, verified)
    u32 x7C;    // fourth head, used by func_80053B40's tail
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
