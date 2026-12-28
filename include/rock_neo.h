#ifndef ROCK_NEO_H
#define ROCK_NEO_H

#include "common.h"

#include "psxsdk/libapi.h"
#include "psxsdk/libc.h"
#include "psxsdk/libgpu.h"

/* Symbols with unknown compile units */
unknown_t Game_logo_open(unknown_t, unknown_t);
unknown_t Cd_file_seek(unknown_t);
unknown_t Task_sleep(unknown_t);
unknown_t Obj_free_commit();
unknown_t Sound_fade_wait();
/* Sce_flag_on is not declared here: scene.c defines it void, and the other files
   were compiled as if it returned a value (no prototype in sight). */
unknown_t Sce_stage_load();
extern unknown_t Sub_screen_top_menu_script; // may be in sub_scrn.c
extern s32 Moji_cursor_bytes;
unknown_t Sce_area_enter();
unknown_t Camera_init();
extern u8 Area_change_area_no[];
unknown_t Screen_fade_start(unknown_t);
unknown_t Sound_voice_off(unknown_t);
unknown_t Area_map_scroll_reset();
unknown_t Area_map_screen_run();
unknown_t Game_logo_init();
unknown_t Sound_effect_off_all();
unknown_t Sound_seq_stop_all();
unknown_t Cd_xa_control(unknown_t, unknown_t, unknown_t);
unknown_t Sce_flag_off(unknown_t);
unknown_t Talk_reset();
unknown_t Card_menu_reset();
// unsized-array decl on purpose: original game.c addresses this via lui/$at,
// even though other original TUs access it via $gp (see tools/gprel.py)
extern u16 Card_menu_work[];
extern DR_MODE Screen_fade_draw_mode[];
extern s16 Screen_fade_cover;
extern s16 Screen_fade_state;
extern u8 Sound_fade_bits;

#define GET_PARTS_NO(x) ((u8*)&Moji_flag3)[x]
#define GET_SELECT_NO(x) ((u8*)&Moji_cursor_bytes)[x]

#define PRIM_PTR(t) (*(t** )0x1F800070)
#define PRIM_PTR_INC(t) PRIM_PTR(t); PRIM_PTR(t) = PRIM_PTR(t) + 1

typedef struct unkst_80098A28 {
    s8 xe0[3]; // tag?
    s8 unk3; // tag? (4th byte?)
    s8 unk4[3];
    s8 unk7; // code?
    s16 unk8, unkA;
    s16 unkC, unkE; // unkC is being set to 320 and unkE to 240, looks like the resolution
} unkst_80098A28; // may be a GTE primitive
extern unkst_80098A28 Screen_fade_tile;

extern void (*Boot_step_tbl[])(s8*);

extern s8 Boot_step;
extern s8 Boot_step_sub;

#endif
