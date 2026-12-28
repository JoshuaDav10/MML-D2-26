#include "common.h"
#include "rock_neo/part_kinds.h"
#include "auto_draft.h"
#include "rock_neo/game.h"

/* --- decls: parallel grind wave 2, 2026-07-26 --- */
/* Double-buffered 0x1000-entry reverse ordering tables (2 * 0x4000 bytes).
   Debug_exception_screen does ClearOTagR(Main_ot_tbl + (buf << 14), 0x1000) on each. */
extern u32 Main_ot_tbl[2][0x1000];

extern u8 Title_camera_eye[];

extern u8 Title_camera_target[];

void func_800175D8(void);

void Actor_run_all(void);

void Camera_look_from(void*, void*);

void func_800175FC(void);

void Actor_draw_all(void);

/* PSY-Q's P_TAG is {unsigned addr:24; unsigned len:8;}, but cc1-27 allocates
   bit-fields MSB-first, so that spelling puts addr in bits 31..8 and reads the
   companion byte from offset 3 (lbu/srl/sll/or). Reversing the two fields is
   what lands addr in bits 23..0 (the real GPU packet layout) and is what emits
   the lw / and 0xFF000000 / and 0x00FFFFFF / or / sw tail this function needs.
   include/psxsdk/libgpu.h's P_TAG (and its getaddr/setaddr/addPrims) still has
   the unreversed order, so it is deliberately not used here. */
typedef struct {
    unsigned len : 8;
    unsigned addr : 24;
} OT_TAG;

#define OT_GETADDR(p) ((unsigned long)((OT_TAG*)(p))->addr)
#define OT_SETADDR(p, v) (((OT_TAG*)(p))->addr = (unsigned long)(v))
#define OT_ADDPRIMS(ot, p0, p1) (OT_SETADDR(p1, OT_GETADDR(ot)), OT_SETADDR(ot, p0))
#define OT_LENGTH 0x1000

extern s32 Draw_stop_flag;

extern s32 Prim_buf_set;

extern u8 Title_actor_tbl[];

extern u8 Title_area_light[];

extern u8 Title_area_look[];

void Obj_pools_clear(s32);

void Draw_scale_1(void);

void Draw_queues_init(void);

void Area_look_load(u8*, u8*);

void Title_show_update(TITLE_WORK*);

// clang-format off

// game.c views Code800133D8_work through CODE_800133D8_WORK (s16 x0); here it
// is zeroed as three consecutive words, so a local array view is used instead.
extern s32 Code800133D8_work[3];
void Task_chain(void (*)());
void Title_task();

/* Boot step 1 (table Boot_step_tbl): clears the title screen's 12 bytes of work and
 * replaces the current task with the title task. */
void Title_start(void) {
    Code800133D8_work[0] = 0;
    Code800133D8_work[1] = 0;
    Code800133D8_work[2] = 0;
    Task_chain(Title_task);
}

/* An empty function: boot step 2 of Boot_step_tbl, never reached because step 1
 * replaces the boot task. */
void Boot_step_none(void) {}

/* The title screen task: loads what it needs, then each frame runs the routine
 * of state work[0]. Start or cross on the title picture (state 2) opens the menu
 * (state 4). The write to word 3 clears work[0xC], the menu cursor. */
void Title_task(void) {
    extern void (*Code800133D8_main_tbl[])();
    extern u16 Pad_pressed;
    s32 MojiTaskKill();
    void Sound_call(s32, s32, s32);
    void Cd_read_comb();
    void Palette_runs_save();
    void Sound_song_fixup_run();
    void Cd_read_wait();
    void Hud_reset();
    s8 *work = (s8 *)Code800133D8_work;

    *(u8 *)0x1F800001 = 2;
    Code800133D8_work[3] = 0;
    Game_work.story_phase = 0;
    Game_work.next_phase = 0;
    Game_work.run_flags = 0;
    Hud_reset();
    Cd_read_comb(0x14);
    Cd_read_wait(1);
    Sound_song_fixup_run();
    MojiTaskKill();
    Talk_reset();
    Game_logo_init();
    Palette_runs_save();
    while (1) {
        if (work[0] == 2 && (Pad_pressed & 0x4008)) {
            Sound_call(0x82, 1, 0);
            if (Screen_fade_state > 0 || (Screen_fade_state == 0 && Screen_fade_cover == 0)) {
                work[1] = 1;
            } else {
                work[1] = 0;
            }
            work[0] = 4;
        }
        Code800133D8_main_tbl[work[0]](work);
        Obj_free_commit();
        Task_sleep(1);
    }
}

void Game_task(void);

/* Title state 0: starts the game task on a demonstration scene, stage 1 and stage
 * 7 by turns, with bit 0x80 of Game_work.run_flags set. The scene (ST01, ST07) clears
 * that bit when it ends and comes back to the title task in state 1. */
void Title_demo_start(u8 *work) {
    if ((work[3] ^= 1) != 0) {
        Game_work.stage_no = 1;
        Game_work.area_no = 0;
    } else {
        Game_work.stage_no = 7;
        Game_work.area_no = 0;
    }
    *(s8 *)&Game_work.run_flags = -0x80;
    Task_chain(Game_task);
}

/* Title state 1: once no fade is running, loads the scene behind the title,
 * then starts a fade in and goes to step 1 of state 2. */
void Title_scene_init(TITLE_WORK* title) {
    switch ((s8)title->step) {
    case 0:
        if (Screen_fade_state == 0) {
            Draw_stop_flag = 1;
            Prim_buf_set = 0;
            Obj_pools_clear(1);
            Draw_scale_1();
            Draw_queues_init();
            Area_look_load(Title_area_look, Title_area_light);
            *(u8**)0x1F800058 = Title_actor_tbl;
            title->step++;
        }
        break;
    case 1:
        Draw_stop_flag = 0;
        title->show_step = 0;
        Title_show_update(title);
        Screen_fade_start(2);
        title->state = 2;
        title->step = 1;
        break;
    }
}

/* Title state 2, the title picture with its two prompt lines: fades in, waits
 * 0x384 frames, fades out and moves to state 3, which leads to the demo. */
void Title_press_start(TITLE_WORK *work) {
    s32 MojiTaskKill();
    void Title_step_after_fade(TITLE_WORK *);
    void Title_state_after_fade(TITLE_WORK *);
    void Title_bg_draw(void);
    void Title_prompt_draw(void);

    switch ((s8)work->step) {
    case 0:
        if (Screen_fade_state != 0) {
            break;
        }
        Screen_fade_start(2);
        work->step++;
    case 1:
        MojiTaskKill();
        work->wait_frames = 0x384;
        work->step++;
        Title_bg_draw();
        break;
    case 2:
        Title_bg_draw();
        Title_step_after_fade(work);
        break;
    case 3:
        Title_bg_draw();
        Title_prompt_draw();
        if (--work->wait_frames == 0) {
            work->step++;
            Screen_fade_start(0xA);
        }
        break;
    case 4:
        MojiTaskKill();
        Title_bg_draw();
        Title_state_after_fade(work);
        break;
    }
}

/* Runs and draws one frame of the 3D scene behind the title, with the stack in
 * the scratchpad, and links its ordering table into the screen's. */
void Title_scene_draw(void) {
    s32 length = 0x1000;

    func_800175D8();
    Title_show_update((TITLE_WORK *)Code800133D8_work);
    Actor_run_all();
    Camera_look_from(Title_camera_eye, Title_camera_target);
    func_800175FC();
    Actor_draw_all();
    addPrims(&Draw_buf_now->x70[4], &Main_ot_tbl[*(u8 *)0x1F800000][length - 1], Main_ot_tbl[*(u8 *)0x1F800000]);
}

/* Title state 3: back to state 0, step 0. */
void Title_state3_restart(u8 *work) {
    work[0] = 0;
    work[1] = 0;
}

/* Title state 4, the menu: up and down move the cursor, left and right change
 * the difficulty on the fourth entry, triangle goes back to the title
 * picture. Entries: new game, load, options, and the difficulty once unlocked. */
void Title_menu(TITLE_WORK *work) {
    extern u16 Pad_pressed;
    s32 MojiTaskKill();
    void Sound_call(s32, s32, s32);
    void Title_step_after_fade(TITLE_WORK *);
    void Title_bg_draw(void);
    void Title_menu_draw(s32);
    GAME_WORK *game = &Game_work;
    s32 level;

    switch ((s8)work->step) {
    case 0:
        if (Screen_fade_state != 0) {
            break;
        }
        Screen_fade_start(1);
        work->step++;
    case 1:
        MojiTaskKill();
        work->wait_frames = 0x384;
        work->step++;
        game->stage_no = 0;
        game->area_no = 0;
        Title_bg_draw();
        Title_menu_draw(work->menu_cursor);
        break;
    case 2:
        Title_bg_draw();
        Title_menu_draw(work->menu_cursor);
        Title_step_after_fade(work);
        break;
    case 3:
        Title_bg_draw();
        Title_menu_draw(work->menu_cursor);
        if ((Pad_pressed & 0x10) && work->menu_cursor > 0) {
            Sound_call(0x81, 1, 0);
            work->menu_cursor--;
            break;
        }
        if (Pad_pressed & 0x40) {
            s32 cursor = work->menu_cursor;

            if ((game->difficultyUnlocked[0] != 0 && cursor < 3) ||
                (game->difficultyUnlocked[0] == 0 && cursor < 2)) {
                Sound_call(0x81, 1, 0);
                work->menu_cursor++;
                break;
            }
        }
        if ((Pad_pressed & 0x80) && work->menu_cursor == 3) {
            Sound_call(0x81, 1, 0);
            level = --game->difficulty;
            if ((game->difficultyUnlocked[1] == 0 && level <= 0) ||
                (game->difficultyUnlocked[1] != 0 && level < 0)) {
                game->difficulty = 2;
            }
        }
        if ((Pad_pressed & 0x20) && work->menu_cursor == 3) {
            Sound_call(0x81, 1, 0);
            game->difficulty++;
            if (game->difficulty >= 3) {
                if (game->difficultyUnlocked[1] != 0) {
                    game->difficulty = 0;
                } else {
                    game->difficulty = 1;
                }
            }
        }
        if (Pad_pressed & 0x4008) {
            switch (work->menu_cursor) {
            case 0:
                work->step += 2;
                Screen_fade_start(0x16);
                Sound_call(0xA6, 0, 0);
                break;
            case 1:
                work->state = 5;
                work->step = 0;
                Screen_fade_start(9);
                Sound_call(0xA7, 0, 0);
                break;
            case 2:
                work->state = 6;
                work->step = 0;
                Screen_fade_start(9);
                Sound_call(0xA8, 0, 0);
                break;
            case 3:
                game->difficulty++;
                if (game->difficulty >= 3) {
                    if (game->difficultyUnlocked[1] != 0) {
                        game->difficulty = 0;
                    } else {
                        game->difficulty = 1;
                    }
                }
                Sound_call(0x81, 1, 0);
                break;
            }
        } else if (Pad_pressed & 0x1000) {
            Sound_call(0x83, 1, 0);
            ((TITLE_WORK *)work)->unk_E = 1; /* set on the way back to the title; no reader found in this file */
            work->state = 2;
            work->step = 1;
        }
        break;
    case 4:
        break;
    case 5:
        Title_bg_draw();
        Title_menu_draw(work->menu_cursor);
        MojiTaskKill();
        Game_work.run_flags = 0;
        Task_chain(Game_task);
        break;
    }
}

/* Title state 5, loading a game: runs the menu handler of Card_menu_run until
 * it reports done, then starts the game if Game_work.run_flags is 1 (a save was
 * loaded, a guess), else returns to the title menu. */
void Title_load_game(TITLE_WORK *work) {
    extern u16 Pad_pressed;
    extern u16 Pad_held;
    s32 MojiTaskKill();
    s32 Card_menu_run();
    void Sub_screen_back_ground_set(void);
    void Title_scene_draw(void);
    void Title_step_after_fade(TITLE_WORK *);
    void Title_bg_draw(void);
    void Title_menu_draw(s32);

    switch ((s8)work->step) {
    case 0:
        if (Screen_fade_state != 0) {
            Title_bg_draw();
            Title_menu_draw(work->menu_cursor);
            break;
        }
        Screen_fade_start(1);
        work->step++;
    case 1:
        MojiTaskKill();
        work->wait_frames = 0x384;
        work->step++;
        break;
    case 2:
        Pad_pressed = 0;
        Pad_held = 0;
        Card_menu_run(0);
        Title_scene_draw();
        Title_step_after_fade(work);
        break;
    case 3:
        work->step += Card_menu_run(0);
        Title_scene_draw();
        break;
    case 4:
        if ((s8)Game_work.run_flags == 1) {
            Screen_fade_start(0x16);
            Sub_screen_back_ground_set();
            Task_chain(Game_task);
        } else {
            Screen_fade_start(9);
            Title_scene_draw();
            work->state = 4;
            work->step = 0;
        }
        break;
    }
    Sub_screen_back_ground_set();
}

extern u8 Moji_flag[];
extern u16 Pad_pressed;
extern s32 Option_menu_script;
s32 MojiTaskExec();
s32 MojiTaskKill();
void Sound_call(s32, s32, s32);
void Sub_screen_back_ground_set(void);
void Title_scene_draw(void);
void Title_bg_draw(void);
void Title_menu_draw(s32);

/* Title state 6, the options: runs the message at Option_menu_script, whose text is the
 * Options menu (Turn, Free Look, Sound, Map, Lock-On, Close), until Start is
 * pressed or Moji_flag bit 0x40000000 is set (the text is done, a guess), then
 * returns to the title menu. */
void Title_options(TITLE_WORK *work) {
    switch ((s8)work->step) {
    case 0:
        if (Screen_fade_state != 0) {
            Title_bg_draw();
            Title_menu_draw(work->menu_cursor);
            break;
        }
        Screen_fade_start(1);
        work->step++;
    case 1:
        MojiTaskKill();
        MojiTaskExec(0, Option_menu_script, -1);
        work->wait_frames = 0x384;
        work->step++;
        Title_scene_draw();
        break;
    case 2:
        if ((*(u32 *)Moji_flag & 0x40000000) || (Pad_pressed & 8)) {
            if (Pad_pressed & 8) {
                Sound_call(0x83, 1, 0);
            }
            Screen_fade_start(9);
            work->state = 4;
            work->step = 0;
        }
        Title_scene_draw();
        break;
    }
    Sub_screen_back_ground_set();
}

/* Moves to the next step once no screen fade is running. */
void Title_step_after_fade(TITLE_WORK* title) {
    if (Screen_fade_state == 0) {
        title->step++;
    }
}

/* Once no screen fade is running, moves to the next state at step 0. */
void Title_state_after_fade(TITLE_WORK* title) {
    if (Screen_fade_state == 0) {
        title->state++;
        title->step = 0;
    }
}

extern u8 Title_bg_ot_entry[];

/* Draws the title picture (the logo at the top, a mirrored two-half background
 * and two shaded bands below), then runs the scene behind it (Title_scene_draw). */
void Title_bg_draw(void) {
    POLY_FT4 *p;
    POLY_G4 *q;
    DR_MODE *mode;

    p = *(POLY_FT4 **)0x1F800070;
    ((u8 *)p)[3] = 9;
    p->code = 0x2C;
    p->tpage = GetTPage(1, 0, 0x140, 0x100);
    p->clut = GetClut(0, 0x1F0);
    p->x0 = 0x20;
    p->y0 = 8;
    p->x1 = 0x11F;
    p->y1 = 8;
    p->x2 = 0x20;
    p->y2 = 0xA8;
    p->x3 = 0x11F;
    p->y3 = 0xA8;
    p->u0 = 0;
    p->v0 = 0;
    p->u1 = 0xFF;
    p->v1 = 0;
    p->u2 = 0;
    p->v2 = 0xA0;
    p->u3 = 0xFF;
    p->v3 = 0xA0;
    p->r0 = 0x80;
    p->g0 = 0x80;
    p->b0 = 0x80;
    p->code &= ~2;
    AddPrim(&Title_bg_ot_entry[*(u8 *)0x1F800000 * 0x4000], p);
    p++;

    ((u8 *)p)[3] = 9;
    p->code = 0x2C;
    p->tpage = GetTPage(1, 2, 0x240, 0x100);
    p->clut = GetClut(0, 0x1F2);
    p->x0 = 0;
    p->y0 = 0;
    p->x1 = 0xA0;
    p->y1 = 0;
    p->x2 = 0;
    p->y2 = 0xA0;
    p->x3 = 0xA0;
    p->y3 = 0xA0;
    p->u0 = 0;
    p->v0 = 0;
    p->u1 = 0xA0;
    p->v1 = 0;
    p->u2 = 0;
    p->v2 = 0xA0;
    p->u3 = 0xA0;
    p->v3 = 0xA0;
    p->r0 = 0x80;
    p->g0 = 0x80;
    p->b0 = 0x80;
    p->code &= ~2;
    AddPrim((u8 *)Draw_buf_now + 0x8C, p);
    p++;

    ((u8 *)p)[3] = 9;
    p->code = 0x2C;
    p->tpage = GetTPage(1, 2, 0x240, 0x100);
    p->clut = GetClut(0, 0x1F2);
    p->x0 = 0xA0;
    p->y0 = 0;
    p->x1 = 0x140;
    p->y1 = 0;
    p->x2 = 0xA0;
    p->y2 = 0xA0;
    p->x3 = 0x140;
    p->y3 = 0xA0;
    p->u0 = 0xA0;
    p->v0 = 0;
    p->u1 = 0;
    p->v1 = 0;
    p->u2 = 0xA0;
    p->v2 = 0xA0;
    p->u3 = 0;
    p->v3 = 0xA0;
    p->r0 = 0x80;
    p->g0 = 0x80;
    p->b0 = 0x80;
    p->code &= ~2;
    AddPrim((u8 *)Draw_buf_now + 0x8C, p);
    p++;

    q = (POLY_G4 *)p;
    ((u8 *)q)[3] = 8;
    q->code = 0x38;
    q->x0 = 0;
    q->y0 = 0x90;
    q->x1 = 0x140;
    q->y1 = 0x90;
    q->x2 = 0;
    q->y2 = 0xA0;
    q->x3 = 0x140;
    q->y3 = 0xA0;
    q->r0 = 0;
    q->g0 = 0;
    q->b0 = 0;
    q->r1 = 0;
    q->g1 = 0;
    q->b1 = 0;
    q->r2 = 0xFF;
    q->g2 = 0xFF;
    q->b2 = 0xFF;
    q->r3 = 0xFF;
    q->g3 = 0xFF;
    q->b3 = 0xFF;
    q->code |= 2;
    AddPrim((u8 *)Draw_buf_now + 0x88, q);
    p++;

    mode = (DR_MODE *)p;
    SetDrawMode(mode, 0, 0, GetTPage(1, 2, 0, 0), 0);
    AddPrim((u8 *)Draw_buf_now + 0x88, mode);
    p++;

    q = (POLY_G4 *)p;
    ((u8 *)q)[3] = 8;
    q->code = 0x38;
    q->x0 = 0;
    q->y0 = 0xA2;
    q->x1 = 0x140;
    q->y1 = 0xA2;
    q->x2 = 0;
    q->y2 = 0xF0;
    q->x3 = 0x140;
    q->y3 = 0xF0;
    q->r0 = 0;
    q->g0 = 0;
    q->b0 = 0;
    q->r1 = 0;
    q->g1 = 0;
    q->b1 = 0;
    q->r2 = 0xC0;
    q->g2 = 0xFF;
    q->b2 = 0xE0;
    q->r3 = 0xC0;
    q->g3 = 0xFF;
    q->b3 = 0xE0;
    q->code &= ~2;
    AddPrim((u8 *)Draw_buf_now + 0x8C, q);
    p++;

    *(POLY_FT4 **)0x1F800070 = p;
    Title_scene_draw();
}

/* Draws the two lines of picture text at the bottom of the title screen
 * (probably the start prompt and the copyright line). */
void Title_prompt_draw(void) {
    POLY_FT4 *p = *(POLY_FT4 **)0x1F800070;

    *((u8 *)p + 3) = 9;
    p->code = 0x2C;
    p->tpage = GetTPage(0, 0, 0x140, 0x100);
    p->clut = GetClut(0, 0x1F1);
    p->x0 = 0x38;
    p->y0 = 0xB0;
    p->x1 = 0x108;
    p->y1 = 0xB0;
    p->x2 = 0x38;
    p->y2 = 0xC0;
    p->x3 = 0x108;
    p->y3 = 0xC0;
    p->u0 = 0;
    p->v0 = 0xA0;
    p->u1 = 0xD0;
    p->v1 = 0xA0;
    p->u2 = 0;
    p->v2 = 0xB0;
    p->u3 = 0xD0;
    p->v3 = 0xB0;
    p->r0 = 0x80;
    p->g0 = 0x80;
    p->b0 = 0x80;
    p->code &= 0xFD;
    AddPrim(&Draw_buf_now->x70[2], p);
    p++;
    *((u8 *)p + 3) = 9;
    p->code = 0x2C;
    p->tpage = GetTPage(0, 0, 0x140, 0x100);
    p->clut = GetClut(0, 0x1F1);
    p->x0 = 0x20;
    p->y0 = 0xD0;
    p->x1 = 0x120;
    p->y1 = 0xD0;
    p->x2 = 0x20;
    p->y2 = 0xE8;
    p->x3 = 0x120;
    p->y3 = 0xE8;
    p->u0 = 0;
    p->v0 = 0xB0;
    p->u1 = 0xFF;
    p->v1 = 0xB0;
    p->u2 = 0;
    p->v2 = 0xC8;
    p->u3 = 0xFF;
    p->v3 = 0xC8;
    p->r0 = 0x80;
    p->g0 = 0x80;
    p->b0 = 0x80;
    p->code &= 0xFD;
    AddPrim(&Draw_buf_now->x70[2], p);
    p++;
    *(POLY_FT4 **)0x1F800070 = p;
}

#define BOX ((POLY_F4 *)p)
/* Draws the title menu: three entries (the selected one in another palette),
 * the difficulty entry once difficultyUnlocked[0] is set, and a half
 * transparent black box behind them. */
void Title_menu_draw(s32 selected) {
    POLY_FT4 *p = *(POLY_FT4 **)0x1F800070;
    s32 row;

    *((u8 *)p + 3) = 9;
    p->code = 0x2C;
    p->tpage = GetTPage(0, 0, 0x140, 0x100);
    p->clut = GetClut(selected == 0 ? 0x20 : 0x10, 0x1F1);
    p->x0 = 0x68;
    p->y0 = 0x94;
    p->x1 = 0xD8;
    p->y1 = 0x94;
    p->x2 = 0x68;
    p->y2 = 0xA4;
    p->x3 = 0xD8;
    p->y3 = 0xA4;
    p->u0 = 0;
    p->v0 = 0xC8;
    p->u1 = 0x70;
    p->v1 = 0xC8;
    p->u2 = 0;
    p->v2 = 0xD8;
    p->u3 = 0x70;
    p->v3 = 0xD8;
    p->r0 = 0x80;
    p->g0 = 0x80;
    p->b0 = 0x80;
    p->code &= 0xFD;
    AddPrim(&Draw_buf_now->x70[2], p);
    p++;
    *((u8 *)p + 3) = 9;
    p->code = 0x2C;
    p->tpage = GetTPage(0, 0, 0x140, 0x100);
    p->clut = GetClut(selected == 1 ? 0x20 : 0x10, 0x1F1);
    p->x0 = 0x68;
    p->y0 = 0xA4;
    p->x1 = 0xD8;
    p->y1 = 0xA4;
    p->x2 = 0x68;
    p->y2 = 0xB4;
    p->x3 = 0xD8;
    p->y3 = 0xB4;
    p->u0 = 0x70;
    p->v0 = 0xC8;
    p->u1 = 0xE0;
    p->v1 = 0xC8;
    p->u2 = 0x70;
    p->v2 = 0xD8;
    p->u3 = 0xE0;
    p->v3 = 0xD8;
    p->r0 = 0x80;
    p->g0 = 0x80;
    p->b0 = 0x80;
    p->code &= 0xFD;
    AddPrim(&Draw_buf_now->x70[2], p);
    p++;
    *((u8 *)p + 3) = 9;
    p->code = 0x2C;
    p->tpage = GetTPage(0, 0, 0x140, 0x100);
    p->clut = GetClut(selected == 2 ? 0x20 : 0x10, 0x1F1);
    p->x0 = 0x78;
    p->y0 = 0xB4;
    p->x1 = 0xC8;
    p->y1 = 0xB4;
    p->x2 = 0x78;
    p->y2 = 0xC4;
    p->x3 = 0xC8;
    p->y3 = 0xC4;
    p->u0 = 0;
    p->v0 = 0xD8;
    p->u1 = 0x50;
    p->v1 = 0xD8;
    p->u2 = 0;
    p->v2 = 0xE8;
    p->u3 = 0x50;
    p->v3 = 0xE8;
    p->r0 = 0x80;
    p->g0 = 0x80;
    p->b0 = 0x80;
    p->code &= 0xFD;
    AddPrim(&Draw_buf_now->x70[2], p);
    p++;
    if (Game_work.difficultyUnlocked[0] != 0) {
        *((u8 *)p + 3) = 9;
        p->code = 0x2C;
        p->tpage = GetTPage(0, 0, 0x140, 0x100);
        row = (Game_work.difficulty + 1) * 2 + 1;
        p->clut = GetClut(selected != 3 ? (row + 1) * 0x10 : row * 0x10, 0x1F1);
        p->r0 = 0x80;
        p->g0 = 0x80;
        p->b0 = 0x80;
        p->code &= 0xFD;
        switch (Game_work.difficulty) {
        case 0:
            p->x0 = 0x84;
            p->y0 = 0xC4;
            p->x1 = 0xBC;
            p->y1 = 0xC4;
            p->x2 = 0x84;
            p->y2 = 0xD4;
            p->x3 = 0xBC;
            p->y3 = 0xD4;
            p->u0 = 0x50;
            p->v0 = 0xD8;
            p->u1 = 0x88;
            p->v1 = 0xD8;
            p->u2 = 0x50;
            p->v2 = 0xE8;
            p->u3 = 0x88;
            p->v3 = 0xE8;
            break;
        case 1:
            p->x0 = 0x78;
            p->y0 = 0xC4;
            p->x1 = 0xC8;
            p->y1 = 0xC4;
            p->x2 = 0x78;
            p->y2 = 0xD4;
            p->x3 = 0xC8;
            p->y3 = 0xD4;
            p->u0 = 0x88;
            p->v0 = 0xD8;
            p->u1 = 0xD8;
            p->v1 = 0xD8;
            p->u2 = 0x88;
            p->v2 = 0xE8;
            p->u3 = 0xD8;
            p->v3 = 0xE8;
            break;
        case 2:
            p->x0 = 0x84;
            p->y0 = 0xC4;
            p->x1 = 0xBC;
            p->y1 = 0xC4;
            p->x2 = 0x84;
            p->y2 = 0xD4;
            p->x3 = 0xBC;
            p->y3 = 0xD4;
            p->u0 = 0;
            p->v0 = 0xE8;
            p->u1 = 0x38;
            p->v1 = 0xE8;
            p->u2 = 0;
            p->v2 = 0xF8;
            p->u3 = 0x38;
            p->v3 = 0xF8;
            break;
        }
        AddPrim(&Draw_buf_now->x70[2], p);
        p++;
    }
    BOX->code = 0x28;
    *((u8 *)p + 3) = 5;
    BOX->r0 = 0;
    BOX->g0 = 0;
    BOX->b0 = 0;
    BOX->code |= 2;
    if (Game_work.difficultyUnlocked[0] != 0) {
        BOX->x0 = 0x60;
        BOX->y0 = 0x90;
        BOX->x1 = 0xE0;
        BOX->y1 = 0x90;
        BOX->x2 = 0x60;
        BOX->y2 = 0xD8;
        BOX->x3 = 0xE0;
        BOX->y3 = 0xD8;
    } else {
        BOX->x0 = 0x60;
        BOX->y0 = 0x90;
        BOX->x1 = 0xE0;
        BOX->y1 = 0x90;
        BOX->x2 = 0x60;
        BOX->y2 = 0xC8;
        BOX->x3 = 0xE0;
        BOX->y3 = 0xC8;
    }
    AddPrim(&Draw_buf_now->x70[2], p);
    p++;
    *(POLY_FT4 **)0x1F800070 = p;
}
#undef BOX

