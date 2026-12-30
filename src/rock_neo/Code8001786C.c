#include "common.h"
#include "rock_neo/part_kinds.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* Palette_buf holds 32 rows of 256 colours. Copies each row whose bit is set in
 * Palette_dirty (cd.c sets them as it loads colours) to the copy 0x4000 bytes on,
 * which is the one sent to video memory, and clears the bits. Nothing calls it: the main
 * loop uses func_80017734, which does the same in assembly. */
void Palette_dirty_rows_copy(void)
{
    extern u32 Palette_dirty;
    extern u8 Palette_buf[];
    extern void func_800176A4();
    s32 i;

    for (i = 0; i < 0x20; i++) {
        if (Palette_dirty & 1) {
            func_800176A4(Palette_buf + i * 0x200, Palette_buf + 0x4000 + i * 0x200, 0x20);
        }
        Palette_dirty >>= 1;
    }
}

/* Sends the palette copy at Palette_upload_buf to video memory: two blocks of 16 rows of
 * 256 colours, at y 240 and y 496. The main loop does this every frame. */
void Palette_upload(void)
{
    extern u8 Palette_upload_rect[];
    extern u8 Palette_upload_rect_1[];
    extern u8 Palette_upload_buf[];
    extern void LoadImage();
    u8 *buffer = Palette_upload_buf;

    LoadImage(Palette_upload_rect, buffer);
    LoadImage(Palette_upload_rect_1, buffer + 0x2000);
}

/* Goes through the whole palette copy at Palette_upload_buf: sets the semi-transparency
 * bit (0x8000) of every non-zero colour, except that a colour of exactly 0x8000
 * becomes 0. Run when a stage has been loaded. */
void Palette_semi_on(void)
{
    extern u16 Palette_upload_buf[];
    s32 i;
    u16 color;

    for (i = 0x2000; i < 0x4000; i++) {
        color = Palette_upload_buf[i - 0x2000];
        if (color != 0) {
            if (color == 0x8000) {
                Palette_upload_buf[i - 0x2000] = 0;
            } else {
                Palette_upload_buf[i - 0x2000] = color | 0x8000;
            }
        }
    }
}

/* Copies three runs of 128 colours (byte offsets 0, 0x100 and 0x1300 of the
 * palette at Palette_buf) to Palette_saved_colors, one after another. Who reads them there
 * is unknown; the title task calls this as it starts. */
void Palette_runs_save(void)
{
    extern u8 Palette_buf[];
    extern u8 Palette_saved_colors[];
    extern void func_800176DC();
    u8 *src = Palette_buf;
    u8 *dst = Palette_saved_colors;

    func_800176DC(src, dst, 8);
    func_800176DC(src + 0x100, dst + 0x100, 8);
    func_800176DC(src + 0x1300, dst + 0x200, 8);
}

/* Rewrites the first 256 colours of the palette copy from the palette at
 * Palette_buf, darker when Game_work.karma (the deeds meter) is low: each channel
 * loses 0x12 up to level 0x20, 8 up to level 0x40, nothing above that. */
void Palette_dim_set(void)
{
    typedef struct { u16 x; u16 y; } Row_800179FC;
    extern u8 Game_work[];
    extern Row_800179FC Palette_dim_pos_tbl[];
    extern u16 Palette_buf[];
/* The rows are numbered as in video memory, where the palettes begin at row 240. */
#define PALETTE_ROWS (Palette_buf - 240 * 256)
    u32 i;
    u32 col;
    u32 level = ((GAME_DATA *)Game_work)->deeds_meter;
    u32 color;
    s32 r, g, b, stp;

    for (i = 0; i < 2; i++) {
        for (col = 0; col < 0x80; col++) {
            color = PALETTE_ROWS[(Palette_dim_pos_tbl[i].y << 8) + (col + Palette_dim_pos_tbl[i].x)];
            r = color & 0x1F;
            g = (color >> 5) & 0x1F;
            b = (color >> 10) & 0x1F;
            stp = color & 0x8000;
            if (level < 0x41) {
                if (level >= 0x21) {
                    r -= 8;
                    g -= 8;
                    b -= 8;
                } else {
                    r -= 0x12;
                    g -= 0x12;
                    b -= 0x12;
                }
                if (r < 0) {
                    r = 0;
                }
                if (g < 0) {
                    g = 0;
                }
                if (b < 0) {
                    b = 0;
                }
                color = stp | (b << 10) | (g << 5) | r;
            }
            (PALETTE_ROWS + 0x2000)[(Palette_dim_pos_tbl[i].y << 8) + (col + Palette_dim_pos_tbl[i].x)] = color;
        }
    }
}
#undef PALETTE_ROWS

/* Called every frame: while Screen_fade_cover says the screen is covered, gives the
 * full-screen tile the fade's level as its grey and links the tile and its draw
 * mode into the screen's ordering table. */
void Screen_fade_draw(void)
{
    typedef struct { u32 addr : 24; u32 len : 8; } Tag_80017B24;
    typedef struct { u32 tag; u8 r0, g0, b0, code; u8 pad[8]; } Tile_80017B24;
    typedef struct { u32 tag; u32 code[2]; } Mode_80017B24;
    extern s16 Screen_fade_cover;
    extern s16 Screen_fade_level;
    extern Tile_80017B24 Screen_fade_tile[];
    extern Mode_80017B24 Screen_fade_draw_mode[];
    extern u8 *Draw_buf_now;

#define BUF_80017B24 (*(u8 *)0x1F800000)
#define ADD_80017B24(ot, p) \
    (((Tag_80017B24 *)(p))->addr = ((Tag_80017B24 *)(ot))->addr, ((Tag_80017B24 *)(ot))->addr = (u32)(p))
    if (Screen_fade_cover != 0) {
        { Tile_80017B24 *tile = &Screen_fade_tile[BUF_80017B24]; tile->r0 = Screen_fade_level; }
        { Tile_80017B24 *tile = &Screen_fade_tile[BUF_80017B24]; tile->g0 = Screen_fade_level; }
        { Tile_80017B24 *tile = &Screen_fade_tile[BUF_80017B24]; tile->b0 = Screen_fade_level; }
        ADD_80017B24(Draw_buf_now + 0x74, &Screen_fade_tile[BUF_80017B24]);
        ADD_80017B24(Draw_buf_now + 0x74, &Screen_fade_draw_mode[BUF_80017B24]);
    }
#undef BUF_80017B24
#undef ADD_80017B24
}

#define FADE (*(Fade_80017C30 *)&Screen_fade_type)
/* Starts screen transition `number`; does nothing while one is still running.
 * 0-3 fade in from black, 5-7 in from white, 8-11 out to black, 13-15 out to
 * white; number & 3 sets the step per frame (0xFF, 0x40, 0x10, 4). 16-23 run a
 * sequence of effects, a wipe that ends with the screen covered in black: 16-18
 * are three forms of sequence 0, 19-23 are sequences 1-5. 4, 12 and any other
 * number act like 16. */
void Screen_fade_start(s32 number) {
    typedef struct {
        u32 tag;
        u8 r, g, b, code;
        s16 x, y, w, h;
    } Tile_80017C30;
    typedef struct {
        u32 tag;
        u32 code[2];
    } Mode_80017C30;
    typedef struct {
        s8 routine, sequence, phase, state;
        s32 timer;
        s16 covered;
        s16 direction, speed, level;
    } Fade_80017C30;
    extern u16 Screen_fade_direction_tbl[];
    extern u16 Screen_fade_speed_tbl[];
    extern Mode_80017C30 Screen_fade_draw_mode[];
    extern Tile_80017C30 Screen_fade_tile[];
    extern s8 Screen_fade_type;
    extern u16 GetTPage();
    extern void SetDrawMode();
    extern void Task_start();
    extern void Screen_fade_task(void);
    Tile_80017C30 *tiles;
    Tile_80017C30 *tile;
    u32 i;

    if (FADE.direction != 0) {
        return;
    }
    switch (number) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 8:
    case 9:
    case 10:
    case 11:
        FADE.routine = 0;
        FADE.direction = Screen_fade_direction_tbl[number >> 3];
        FADE.speed = Screen_fade_speed_tbl[number & 3];
        break;
    case 5:
    case 6:
    case 7:
    case 13:
    case 14:
    case 15:
        FADE.routine = 1;
        FADE.direction = Screen_fade_direction_tbl[number >> 3];
        FADE.speed = Screen_fade_speed_tbl[number & 3];
        break;
    case 16:
    case 17:
    case 18:
        FADE.routine = 2;
        FADE.state = number - 0x10;
        FADE.sequence = 0;
        FADE.phase = 0;
        FADE.timer = 0;
        FADE.direction = -1;
        break;
    case 19:
        FADE.routine = 2;
        FADE.sequence = 1;
        FADE.phase = 0;
        FADE.state = 0;
        FADE.timer = 0;
        FADE.direction = -1;
        break;
    case 20:
        FADE.routine = 2;
        FADE.sequence = 2;
        FADE.phase = 0;
        FADE.state = 0;
        FADE.timer = 0;
        FADE.direction = -1;
        break;
    case 21:
        FADE.routine = 2;
        FADE.sequence = 3;
        FADE.phase = 0;
        FADE.state = 0;
        FADE.timer = 0;
        FADE.direction = -1;
        break;
    case 22:
        FADE.routine = 2;
        FADE.sequence = 4;
        FADE.phase = 0;
        FADE.state = 0;
        FADE.timer = 0;
        FADE.direction = -1;
        break;
    case 23:
        FADE.routine = 2;
        FADE.sequence = 5;
        FADE.phase = 0;
        FADE.state = 0;
        FADE.timer = 0;
        FADE.direction = -1;
        break;
    case 4:
    case 12:
    default:
        FADE.routine = 2;
        FADE.sequence = 0;
        FADE.phase = 0;
        FADE.state = 0;
        FADE.timer = 0;
        FADE.direction = -1;
        break;
    }
    tiles = Screen_fade_tile;
    for (i = 0; i < 2; i++) {
        tile = &tiles[i];
        ((u8 *)tile)[3] = 3;
        tile->code = 0x62;
        tile->x = 0;
        tile->y = 0;
        tile->w = 0x140;
        tile->h = 0xF0;
        SetDrawMode(&Screen_fade_draw_mode[i], 0, 0, GetTPage(2, 2 - (FADE.routine & 1), 0, 0), 0);
    }
    Task_start(2, Screen_fade_task);
}
#undef FADE

extern s32 (*Screen_fade_tbl[])();
extern s8 Screen_fade_type;

/* The task that Screen_fade_start starts: calls the routine of the transition's
 * type from Screen_fade_tbl (0 and 1 the fade, 2 the sequence of effects). */
void Screen_fade_task(void) {
    Screen_fade_tbl[Screen_fade_type]();
}

/* The fade task. Fading in (direction 1) takes the level down from 0xFF to 0,
 * fading out takes it up; then it waits one game tick's count of frames and
 * ends. After a fade in the cover is switched off; after a fade out it stays. */
void Screen_fade_run(void)
{
    extern s8 Screen_fade_type;
    extern u8 Screen_wipe_number;
    extern s16 Screen_fade_state;
    extern u16 Screen_fade_level;
    extern void Task_sleep();
    extern void Task_exit();
    SCREEN_FADE *fade = (u8 *)&Screen_fade_type;

    if (Screen_fade_state > 0) {
        Screen_wipe_number = 0;
        Screen_fade_level = 0xFF;
    } else {
        Screen_wipe_number = 1;
        Screen_fade_level = 0;
    }
    fade->timer_low = 0;
    fade->covered = 1;
    for (;;) {
        switch (fade->fade_step) {
        case 0:
            if ((s16)(fade->level -= fade->speed_or_wait) <= 0) {
                fade->level = 0;
                fade->fade_step = 2;
                fade->speed_or_wait = *(u8 *)0x1F800001;
            }
            break;
        case 1:
            if ((s16)(fade->level += fade->speed_or_wait) >= 0x100) {
                fade->level = 0xFF;
                fade->fade_step = 2;
                fade->speed_or_wait = *(u8 *)0x1F800001;
            }
            break;
        case 2:
            if ((s16)fade->speed_or_wait == 0) {
                if (fade->direction == 1) {
                    fade->covered = 0;
                }
                fade->direction = 0;
                Task_exit();
            } else {
                ((s16)fade->speed_or_wait)--;
            }
            break;
        }
        Task_sleep(1);
    }
}

/* The effect task: every frame calls one handler of Screen_fade_func_tbl, chosen by the
 * sequence number (Screen_wipe_number) and the place in it (Screen_wipe_part) through
 * Screen_fade_seq_tbl. A handler ends the task. */
void Screen_fade_seq_run(void)
{
    extern void (*Screen_fade_func_tbl[])();
    extern u8 Screen_fade_seq_tbl[][4];
    extern s8 Screen_wipe_number;
    extern u8 Screen_wipe_part;
    extern void Task_sleep();

    for (;;) {
        Screen_fade_func_tbl[Screen_fade_seq_tbl[Screen_wipe_number][*(s8 *)&Screen_wipe_part]]();
        Task_sleep(1);
    }
}

void MojiTaskKill();
s32 Screen_wipe_quads_init();
extern s32 Draw_stop_flag;
extern s32 Screen_freeze_flag;
extern s32 Prim_buf_set;
extern u8 Screen_wipe_part;
extern s8 Screen_wipe_step;
extern s16 Disp_buf0_disp_y;
extern s16 Disp_buf0_clip_y;
extern s16 Disp_buf0_ofs_y;
extern s8 Disp_buf0_dfe;
extern s8 Disp_buf0_isbg;
extern s16 Disp_buf1_disp_y;
extern s16 Disp_buf1_clip_y;
extern s16 Disp_buf1_ofs_y;
extern s8 Disp_buf1_dfe;
extern s8 Disp_buf1_isbg;

/* First step of a wipe: on the second display buffer, moves both buffers'
 * drawing and display to y 0 with no clearing, so effects draw over the picture
 * on screen; freezes (Screen_freeze_flag) and prepares the picture quads. */
void Screen_wipe_freeze_start(void) {
    switch (Screen_wipe_step) {                           /* irregular */
    case 0:
        if (*(u8 *)0x1F800000 != 0) {
            Disp_buf0_ofs_y = 0;
            Disp_buf0_clip_y = 0;
            Disp_buf0_disp_y = 0;
            Disp_buf0_isbg = 0;
            Disp_buf0_dfe = 0;
            Disp_buf1_ofs_y = 0;
            Disp_buf1_clip_y = 0;
            Disp_buf1_disp_y = 0;
            Disp_buf1_isbg = 0;
            Disp_buf1_dfe = 0;
            MojiTaskKill();
            Draw_stop_flag = 1;
            Screen_freeze_flag = 1;
            Prim_buf_set = 1;
            Screen_wipe_step = (u8) Screen_wipe_step + 1;
            Screen_wipe_quads_init();
            return;
        }
        return;
    case 1:
        Screen_wipe_step = 0;
        Screen_wipe_part += 1;
        break;
    }
}

/* The same code as Screen_wipe_freeze_start, as the first step of sequence 5 (transition
 * 23). */
void Screen_wipe_freeze_start_seq5(void) {
    switch (Screen_wipe_step) {                           /* irregular */
    case 0:
        if (*(u8 *)0x1F800000 != 0) {
            Disp_buf0_ofs_y = 0;
            Disp_buf0_clip_y = 0;
            Disp_buf0_disp_y = 0;
            Disp_buf0_isbg = 0;
            Disp_buf0_dfe = 0;
            Disp_buf1_ofs_y = 0;
            Disp_buf1_clip_y = 0;
            Disp_buf1_disp_y = 0;
            Disp_buf1_isbg = 0;
            Disp_buf1_dfe = 0;
            MojiTaskKill();
            Draw_stop_flag = 1;
            Screen_freeze_flag = 1;
            Prim_buf_set = 1;
            Screen_wipe_step = (u8) Screen_wipe_step + 1;
            Screen_wipe_quads_init();
            return;
        }
        return;
    case 1:
        Screen_wipe_step = 0;
        Screen_wipe_part += 1;
        break;
    }
}

/* Last step of sequences 0-4: lifts the freeze flags, puts the two buffers'
 * drawing and display areas back for double buffering, marks no transition
 * running and ends the task. */
void Screen_wipe_unfreeze_end(void)
{
    extern s32 Draw_stop_flag;
    extern s32 Screen_freeze_flag;
    extern s32 Prim_buf_set;
    extern s16 Screen_fade_state;
    extern s8 Screen_wipe_step;
    extern s16 Disp_buf0_disp_y;
    extern s16 Disp_buf0_clip_y;
    extern s16 Disp_buf0_ofs_y;
    extern s8 Disp_buf0_dtd;
    extern s8 Disp_buf0_dfe;
    extern s8 Disp_buf0_isbg;
    extern s16 Disp_buf1_disp_y;
    extern s16 Disp_buf1_clip_y;
    extern s16 Disp_buf1_ofs_y;
    extern s8 Disp_buf1_dtd;
    extern s8 Disp_buf1_dfe;
    extern s8 Disp_buf1_isbg;
    extern void Task_exit();

    switch (Screen_wipe_step) {
    case 0:
        if (*(u8 *)0x1F800000 == 0) {
            if (Screen_freeze_flag != 0) {
                Screen_freeze_flag = 0;
                Prim_buf_set = 0;
            }
        } else if (Screen_freeze_flag == 0) {
            Disp_buf0_ofs_y = 0;
            Disp_buf0_clip_y = 0;
            Disp_buf0_disp_y = 0x100;
            Disp_buf0_isbg = 1;
            Disp_buf0_dtd = 0;
            Disp_buf0_dfe = 1;
            Disp_buf1_ofs_y = 0x100;
            Disp_buf1_clip_y = 0x100;
            Disp_buf1_disp_y = 0;
            Disp_buf1_isbg = 1;
            Disp_buf1_dtd = 0;
            Disp_buf1_dfe = 1;
            Draw_stop_flag = 0;
            Screen_freeze_flag = 0;
            Prim_buf_set = 0;
            Screen_wipe_step++;
        }
        break;
    case 1:
        Draw_stop_flag = 0;
        Screen_fade_state = 0;
        Task_exit();
        break;
    }
}

/* Last step of sequence 5: the same as Screen_wipe_unfreeze_end except that it leaves
 * Prim_buf_set as it is. */
void Screen_wipe_unfreeze_end_seq5(void)
{
    extern s32 Draw_stop_flag;
    extern s32 Screen_freeze_flag;
    extern s16 Screen_fade_state;
    extern s8 Screen_wipe_step;
    extern s16 Disp_buf0_disp_y;
    extern s16 Disp_buf0_clip_y;
    extern s16 Disp_buf0_ofs_y;
    extern s8 Disp_buf0_dtd;
    extern s8 Disp_buf0_dfe;
    extern s8 Disp_buf0_isbg;
    extern s16 Disp_buf1_disp_y;
    extern s16 Disp_buf1_clip_y;
    extern s16 Disp_buf1_ofs_y;
    extern s8 Disp_buf1_dtd;
    extern s8 Disp_buf1_dfe;
    extern s8 Disp_buf1_isbg;
    extern void Task_exit();

    switch (Screen_wipe_step) {
    case 0:
        if (*(u8 *)0x1F800000 == 0) {
            if (Screen_freeze_flag != 0) {
                Screen_freeze_flag = 0;
            }
        } else if (Screen_freeze_flag == 0) {
            Disp_buf0_ofs_y = 0;
            Disp_buf0_clip_y = 0;
            Disp_buf0_disp_y = 0x100;
            Disp_buf0_isbg = 1;
            Disp_buf0_dtd = 0;
            Disp_buf0_dfe = 1;
            Disp_buf1_ofs_y = 0x100;
            Disp_buf1_clip_y = 0x100;
            Disp_buf1_disp_y = 0;
            Disp_buf1_isbg = 1;
            Disp_buf1_dtd = 0;
            Disp_buf1_dfe = 1;
            Draw_stop_flag = 0;
            Screen_freeze_flag = 0;
            Screen_wipe_step++;
        }
        break;
    case 1:
        Draw_stop_flag = 0;
        Screen_fade_state = 0;
        Task_exit();
        break;
    }
}

#define ADD_80018534(ot, p) \
    (((Tag_80018534 *)(p))->addr = ((Tag_80018534 *)(ot))->addr, ((Tag_80018534 *)(ot))->addr = (u32)(p))
/* Wipe of sequence 0: the screen picture, as ten textured quads on an 18-point
 * grid, turns and grows about the centre while flashing, for 64 frames; then
 * the screen is marked covered. */
void Screen_wipe_spin_grow(void)
{
    typedef struct { u32 addr : 24; u32 len : 8; } Tag_80018534;
    typedef struct { u32 tag; u32 color; s16 x0, y0; u16 uv0, clut; s16 x1, y1; u16 uv1, tpage; s16 x2, y2; u16 uv2, pad2; s16 x3, y3; u16 uv3, pad3; } Quad_80018534;
    typedef struct { u16 x, y; } Point_80018534;
    extern Quad_80018534 Wipe_picture_quads[2][10];
    extern Point_80018534 Wipe_grid_points[];
    typedef struct { u8 points[0x48]; u8 index[10][4]; } Grid_80018534;
    extern Grid_80018534 Screen_fade_grid_tbl;
    extern u32 Wipe_flash_color_tbl[][2];
    extern u32 Wipe_picture_color_tbl[][2];
    extern s32 Wipe_texture_page_tbl[];
    extern s32 GetClut();
    extern void Screen_fade_grid_set();
    extern s32 Draw_stop_flag;
    extern s8 Screen_fade_type;
    extern u8 Screen_wipe_part;
    extern s8 Screen_wipe_step;
    extern u8 Screen_wipe_count;
    extern s16 Screen_fade_cover;
    extern u16 Screen_fade_level;
    extern u8 *Draw_buf_now;
    typedef struct { s8 v; } B_80018534;
    Quad_80018534 *quad;
    Quad_80018534 *next;
    u32 color;
    s32 page;
    s32 i;
    s32 count;
    s32 mode;
    s32 size;

    Draw_stop_flag = 0;
    quad = Wipe_picture_quads[*(u8 *)0x1F800000];
    count = ((B_80018534 *)&Screen_wipe_count)->v;
    mode = Screen_wipe_step;
    if (!(count & 3)) {
        color = Wipe_flash_color_tbl[mode][0];
    } else {
        color = Wipe_picture_color_tbl[mode][0];
    }
    page = Wipe_texture_page_tbl[mode];
    size = count * 200 + 0x100;
    if (mode == 1) {
        Screen_fade_grid_set(0xA0, 0x78, 0, (s16)size);
    } else {
        Screen_fade_grid_set(0xA0, 0x78, count << 5, (s16)size);
    }
    for (i = 0; i < 10; i++) {
        quad->tag = 0x9000000;
        quad->color = color;
        quad->tpage = (quad->tpage & 0x7F) | page;
        quad->clut = GetClut(0, 0x1F0);
        quad->x0 = Wipe_grid_points[Screen_fade_grid_tbl.index[i][0]].x;
        quad->y0 = Wipe_grid_points[Screen_fade_grid_tbl.index[i][0]].y;
        quad->x1 = Wipe_grid_points[Screen_fade_grid_tbl.index[i][1]].x;
        quad->y1 = Wipe_grid_points[Screen_fade_grid_tbl.index[i][1]].y;
        quad->x2 = Wipe_grid_points[Screen_fade_grid_tbl.index[i][2]].x;
        quad->y2 = Wipe_grid_points[Screen_fade_grid_tbl.index[i][2]].y;
        quad->x3 = Wipe_grid_points[Screen_fade_grid_tbl.index[i][3]].x;
        quad->y3 = Wipe_grid_points[Screen_fade_grid_tbl.index[i][3]].y;
        next = quad + 1;
        ADD_80018534(Draw_buf_now + 0x78, quad);
        quad = next;
    }
    if ((s8)++Screen_wipe_count >= 0x40) {
        Screen_fade_cover = 1;
        Screen_fade_type = 0;
        Screen_wipe_step = 0;
        Screen_fade_level = 0xFF;
        Screen_wipe_part++;
    }
}
#undef ADD_80018534

typedef struct {
    u32 tag;
    u32 rgb0;
    s16 x0;
    s16 y0;
    u32 rgb1;
    s16 x1;
    s16 y1;
    u32 rgb2;
    s16 x2;
    s16 y2;
    u32 rgb3;
    s16 x3;
    s16 y3;
} WipePoly_80018850;

typedef struct {
    u32 tag;
    u32 code[2];
} WipeMode_80018850;

typedef struct {
    s16 x;
    s16 y;
} WipePoint_80018850;

typedef struct {
    u8 pad00[0x78];
    u32 link;
} WipeTable_80018850;

typedef struct {
    s8 count;
} WipeStep_80018850;

/* The low three bytes of a primitive's first word are the address of the next one. */
typedef struct {
    unsigned next : 24;
    unsigned length : 8;
} WipeTag_80018850;

#define NEXT_80018850(word) (((WipeTag_80018850 *)(word))->next)
#define LINK_80018850(prim)                                                                       \
    NEXT_80018850(prim) = NEXT_80018850(&Draw_buf_now->link);                                                \
    NEXT_80018850(&Draw_buf_now->link) = (u32)(prim)

/* Wipe of sequence 1: a black disc of 32 soft-edged wedges (subtractive) grows
 * from the screen centre for 64 frames; then the screen is marked covered. */
void Screen_wipe_disc_grow(void) {
    extern WipeMode_80018850 Wipe_draw_mode[2];
    extern WipePoly_80018850 Wipe_polys[2][32];
    extern WipePoint_80018850 Wipe_circle_points[32];
    extern WipeTable_80018850 *Draw_buf_now;
    extern WipeStep_80018850 Screen_wipe_count;
    extern s16 Screen_fade_cover;
    extern s16 Screen_fade_level;
    void SetDrawMode();
    s32 rcos();
    s32 rsin();
    s32 i;
    s32 buffer;
    s32 radius;
    WipePoly_80018850 *poly;

    switch (Screen_wipe_step) {
    case 0:
        for (i = 0; i < 32; i++) {
            Wipe_circle_points[i].x = rcos(i << 7);
            Wipe_circle_points[i].y = rsin(i << 7);
        }
        for (radius = 0; radius < 2; radius++) {
            for (i = 0; i < 32; i++) {
                WipePoly_80018850 *fill = &Wipe_polys[radius][i];

                fill->tag = 0x08000000;
                fill->rgb0 = 0x3AFFFFFF;
                fill->rgb1 = 0xFFFFFF;
                fill->rgb2 = 0;
                fill->rgb3 = 0;
            }
            SetDrawMode(&Wipe_draw_mode[radius], 1, 1, 0x140, 0);
        }
        Screen_wipe_step++;
        break;
    case 1:
        Draw_stop_flag = 0;
        radius = Screen_wipe_count.count * 4;
        for (i = 0; i < 32; i++) {
            buffer = *(u8 *)0x1F800000;
            poly = &Wipe_polys[buffer][i];
            poly->x0 = 0xA0;
            poly->y0 = 0x78;
            poly->x1 = 0xA0;
            poly->y1 = 0x78;
            poly->x2 = ((Wipe_circle_points[i].x * radius) >> 12) + 0xA0;
            poly->y2 = ((Wipe_circle_points[i].y * radius) >> 12) + 0x78;
            poly->x3 = ((Wipe_circle_points[(i + 1) & 0x1F].x * radius) >> 12) + 0xA0;
            poly->y3 = ((Wipe_circle_points[(i + 1) & 0x1F].y * radius) >> 12) + 0x78;
            LINK_80018850(poly);
        }
        LINK_80018850(&Wipe_draw_mode[buffer]);
        if (++Screen_wipe_count.count >= 0x40) {
            Screen_fade_cover = 1;
            Screen_fade_type = 0;
            Screen_wipe_step = 0;
            Screen_fade_level = 0xFF;
            Screen_wipe_part++;
        }
        break;
    }
}
#undef LINK_80018850
#undef NEXT_80018850

typedef struct {
    u32 tag;
    u32 rgb0;
    s16 x0;
    s16 y0;
    u32 rgb1;
    s16 x1;
    s16 y1;
    u32 rgb2;
    s16 x2;
    s16 y2;
    u32 rgb3;
    s16 x3;
    s16 y3;
} WipePoly_80018BB8;

typedef struct {
    u32 tag;
    u32 code[2];
} WipeMode_80018BB8;

typedef struct {
    s16 x;
    s16 y;
} WipePoint_80018BB8;

typedef struct {
    u8 pad00[0x78];
    u32 link;
} WipeTable_80018BB8;

typedef struct {
    s8 count;
} WipeStep_80018BB8;

/* The low three bytes of a primitive's first word are the address of the next one. */
typedef struct {
    unsigned next : 24;
    unsigned length : 8;
} WipeTag_80018BB8;

#define NEXT_80018BB8(word) (((WipeTag_80018BB8 *)(word))->next)
#define LINK_80018BB8(prim)                                                                       \
    NEXT_80018BB8(prim) = NEXT_80018BB8(&Draw_buf_now->link);                                                \
    NEXT_80018BB8(&Draw_buf_now->link) = (u32)(prim)

/* Wipe of sequence 2: a black ring of 32 wedges closes in from outside the
 * screen for 60 frames, then a small ring shrinks to the centre in 5 more; then
 * the screen is marked covered. */
void Screen_wipe_ring_close(void) {
    extern WipeMode_80018BB8 Wipe_draw_mode[2];
    extern WipePoly_80018BB8 Wipe_polys[2][32];
    extern WipePoint_80018BB8 Wipe_circle_points[32];
    extern WipeTable_80018BB8 *Draw_buf_now;
    extern WipeStep_80018BB8 Screen_wipe_count;
    extern s16 Screen_fade_cover;
    extern s16 Screen_fade_level;
    void SetDrawMode();
    s32 rcos();
    s32 rsin();
    s32 i;
    s32 buffer;
    s32 radius;
    WipePoly_80018BB8 *poly;
    s32 outer;
    s32 step;

    switch (Screen_wipe_step) {
    case 0:
        for (i = 0; i < 32; i++) {
            Wipe_circle_points[i].x = rcos(i << 7);
            Wipe_circle_points[i].y = rsin(i << 7);
        }
        for (radius = 0; radius < 2; radius++) {
            for (i = 0; i < 32; i++) {
                WipePoly_80018BB8 *fill = &Wipe_polys[radius][i];

                fill->tag = 0x08000000;
                fill->rgb0 = 0x3A000000;
                fill->rgb1 = 0;
                fill->rgb2 = 0xFFFFFF;
                fill->rgb3 = 0xFFFFFF;
            }
            SetDrawMode(&Wipe_draw_mode[radius], 1, 1, 0x140, 0);
        }
        Screen_wipe_count.count = 0x3C;
        Screen_wipe_step++;
        break;
    case 1:
        Draw_stop_flag = 0;
        radius = Screen_wipe_count.count * 4;
        for (i = 0; i < 32; i++) {
            buffer = *(u8 *)0x1F800000;
            poly = &Wipe_polys[buffer][i];
            poly->x0 = ((Wipe_circle_points[i].x * radius) >> 12) + 0xA0;
            poly->y0 = ((Wipe_circle_points[i].y * radius) >> 12) + 0x78;
            poly->x1 = ((Wipe_circle_points[(i + 1) & 0x1F].x * radius) >> 12) + 0xA0;
            poly->y1 = ((Wipe_circle_points[(i + 1) & 0x1F].y * radius) >> 12) + 0x78;
            poly->x2 = ((Wipe_circle_points[i].x * 105) >> 11) + 0xA0;
            poly->y2 = ((Wipe_circle_points[i].y * 105) >> 11) + 0x78;
            poly->x3 = ((Wipe_circle_points[(i + 1) & 0x1F].x * 105) >> 11) + 0xA0;
            poly->y3 = ((Wipe_circle_points[(i + 1) & 0x1F].y * 105) >> 11) + 0x78;
            LINK_80018BB8(poly);
        }
        LINK_80018BB8(&Wipe_draw_mode[buffer]);
        if (--Screen_wipe_count.count == 0) {
            Screen_wipe_count.count = 5;
            Screen_wipe_step++;
        }
        break;
    case 2:
        do {
            step = --Screen_wipe_count.count;
        } while (0);
        radius = step * 4;
        if (step == 0) {
            Screen_fade_cover = 1;
            Screen_fade_type = 0;
            Screen_wipe_step = 0;
            Screen_fade_level = 0xFF;
            Screen_wipe_part++;
        }
        outer = step * 0x10 + 0x10;
        for (i = 0; i < 32; i++) {
            buffer = *(u8 *)0x1F800000;
            poly = &Wipe_polys[buffer][i];
            poly->x0 = ((Wipe_circle_points[i].x * radius) >> 12) + 0xA0;
            poly->y0 = ((Wipe_circle_points[i].y * radius) >> 12) + 0x78;
            poly->x1 = ((Wipe_circle_points[(i + 1) & 0x1F].x * radius) >> 12) + 0xA0;
            poly->y1 = ((Wipe_circle_points[(i + 1) & 0x1F].y * radius) >> 12) + 0x78;
            poly->x2 = ((Wipe_circle_points[i].x * outer) >> 12) + 0xA0;
            poly->y2 = ((Wipe_circle_points[i].y * outer) >> 12) + 0x78;
            poly->x3 = ((Wipe_circle_points[(i + 1) & 0x1F].x * outer) >> 12) + 0xA0;
            poly->y3 = ((Wipe_circle_points[(i + 1) & 0x1F].y * outer) >> 12) + 0x78;
            LINK_80018BB8(poly);
        }
        LINK_80018BB8(&Wipe_draw_mode[buffer]);
        break;
    }
}
#undef LINK_80018BB8
#undef NEXT_80018BB8

#define ADD_80019210(ot, p) \
    (((Tag_80019210 *)(p))->addr = ((Tag_80019210 *)(ot))->addr, ((Tag_80019210 *)(ot))->addr = (u32)(p))
/* Wipe of sequences 3 and 5: two shaded subtractive bars reach in from the top
 * and bottom for 60 frames, darkening the picture more each frame since nothing
 * is cleared; then the screen is marked covered. */
void Screen_wipe_bars_close(void)
{
    typedef struct { u32 addr : 24; u32 len : 8; } Tag_80019210;
    typedef struct { u32 tag; u32 c0; s16 x0, y0; u32 c1; s16 x1, y1; u32 c2; s16 x2, y2; u32 c3; s16 x3, y3; } Poly_80019210;
    typedef struct { u32 tag; u32 code[2]; } Mode_80019210;
    extern Poly_80019210 Wipe_polys[2][32];
    extern Mode_80019210 Wipe_draw_mode[];
    extern void SetDrawMode();
    extern s32 Draw_stop_flag;
    extern s8 Screen_fade_type;
    extern u8 Screen_wipe_part;
    extern s8 Screen_wipe_step;
    extern s8 Screen_wipe_count;
    extern s16 Screen_fade_cover;
    extern u16 Screen_fade_level;
    extern u8 *Draw_buf_now;
    s32 i, j;
    Poly_80019210 *prim;

    switch (Screen_wipe_step) {
    case 0:
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 2; j++) {
                prim = &Wipe_polys[i][j];
                prim->tag = 0x8000000;
                prim->c0 = 0x3A000000;
                prim->c1 = 0;
                prim->c2 = 0x303030;
                prim->c3 = 0x303030;
            }
            SetDrawMode(&Wipe_draw_mode[i], 1, 1, 0x140, 0);
        }
        Screen_wipe_count = 0x3C;
        Screen_wipe_step++;
        break;
    case 1: {
        typedef struct { s8 v; } B_80019210;
    s32 buf = *(u8 *)0x1F800000;
        Poly_80019210 *poly;

        i =         (0x3C - ((B_80019210 *)&Screen_wipe_count)->v) * 3;
        Draw_stop_flag = 0;
        poly = &Wipe_polys[buf][0];
        poly->x0 = 0;
        poly->y0 = i;
        poly->x1 = 0x140;
        poly->y1 = i;
        poly->x2 = 0;
        poly->y2 = 0;
        poly->x3 = 0x140;
        poly->y3 = 0;
        ADD_80019210(Draw_buf_now + 0x78, poly);
        poly = &Wipe_polys[buf][1];
        poly->x0 = 0;
        poly->y0 = 0xF0 - i;
        poly->x1 = 0x140;
        poly->y1 = 0xF0 - i;
        poly->x2 = 0;
        poly->y2 = 0xF0;
        poly->x3 = 0x140;
        poly->y3 = 0xF0;
        ADD_80019210(Draw_buf_now + 0x78, poly);
        ADD_80019210(Draw_buf_now + 0x78, &Wipe_draw_mode[buf]);
        if (--Screen_wipe_count == 0) {
            Screen_fade_cover = 1;
            Screen_fade_type = 0;
            Screen_wipe_step = 0;
            Screen_fade_level = 0xFF;
            Screen_wipe_part++;
        }
        break;
    }
    }
}
#undef ADD_80019210

#define ADD_800194C4(ot, p) \
    (((Tag_800194C4 *)(p))->addr = ((Tag_800194C4 *)(ot))->addr, ((Tag_800194C4 *)(ot))->addr = (u32)(p))
/* Wipe of sequence 4: subtracts 8 from the whole picture each frame for 63
 * frames, which leaves it black; then the screen is marked covered. */
void Screen_wipe_fade_black(void)
{
    typedef struct { u32 addr : 24; u32 len : 8; } Tag_800194C4;
    typedef struct { u32 tag; u32 color; u32 xy; u32 wh; } Tile_800194C4;
    typedef struct { u32 tag; u32 code[2]; } Mode_800194C4;
    typedef struct { s8 count; } Step_800194C4;
    extern Tile_800194C4 Wipe_fade_tile[];
    extern Mode_800194C4 Wipe_draw_mode[];
    extern void SetDrawMode();
    extern s32 Draw_stop_flag;
    extern s8 Screen_fade_type;
    extern u8 Screen_wipe_part;
    extern s8 Screen_wipe_step;
    extern Step_800194C4 Screen_wipe_count;
    extern s16 Screen_fade_cover;
    extern u16 Screen_fade_level;
    extern u8 *Draw_buf_now;
        s32 i;
    Tile_800194C4 *tile;

    switch (Screen_wipe_step) {
    case 0:
        for (i = 0; i < 2; i++) {
            tile = &Wipe_fade_tile[i];
            tile->tag = 0x3000000;
            tile->color = 0x62080808;
            tile->xy = 0;
            tile->wh = 0xF00140;
            SetDrawMode(&Wipe_draw_mode[i], 1, 1, 0x140, 0);
        }
        Screen_wipe_count.count = 0x3F;
        Screen_wipe_step++;
        break;
    case 1: {
        s32 buf = *(u8 *)0x1F800000;

        Draw_stop_flag = 0;
        ADD_800194C4(Draw_buf_now + 0x78, &Wipe_fade_tile[buf]);
        ADD_800194C4(Draw_buf_now + 0x78, &Wipe_draw_mode[buf]);
        if (--Screen_wipe_count.count == 0) {
            Screen_fade_cover = 1;
            Screen_fade_type = 0;
            Screen_wipe_step = 0;
            Screen_fade_level = 0xFF;
            Screen_wipe_part++;
        }
        break;
    }
    }
}
#undef ADD_800194C4

/* Prepares both buffers' ten picture quads: each shows a 64 by 120 piece (63
 * wide in the last column) of five columns by two rows of the screen. tpage gets
 * only the column here; Screen_wipe_spin_grow adds the colour mode. */
s32 Screen_wipe_quads_init()
{
    typedef struct { u32 tag; u8 rgb[4]; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad2; s16 x3, y3; u8 u3, v3; u16 pad3; } Quad_800196A0;
    extern Quad_800196A0 Wipe_picture_quads[2][10];
    Quad_800196A0 *quad;
    s32 buf, i, page, base;

    for (buf = 0; buf < 2; buf++) {
        for (i = 0; i < 10; i++) {
            quad = &Wipe_picture_quads[buf][i];
            if (i < 5) {
                base = 0;
                page = i;
            } else {
                base = 0x77;
                page = i - 5;
            }
            quad->tpage = page;
            if (page == 4) {
                quad->u0 = 0;
                quad->v0 = base;
                quad->u1 = 0x3F;
                quad->v1 = base;
                quad->u2 = 0;
                quad->v2 = base + 0x78;
                quad->u3 = 0x3F;
                quad->v3 = base + 0x78;
            } else {
                quad->u0 = 0;
                quad->v0 = base;
                quad->u1 = 0x40;
                quad->v1 = base;
                quad->u2 = 0;
                quad->v2 = base + 0x78;
                quad->u3 = 0x40;
                quad->v3 = base + 0x78;
            }
        }
    }
}

/* Turns the 18 grid points of Screen_fade_grid_tbl by angle about (x, y), scales them by
 * scale / 0x1000 and writes the result to Wipe_grid_points. */
void Screen_fade_grid_set(s16 x, s16 y, s16 angle, s16 scale)
{
    typedef struct { s16 x, y; } Point_80019760;
    extern Point_80019760 Screen_fade_grid_tbl[];
    extern Point_80019760 Wipe_grid_points[];
    extern s32 rcos();
    extern s32 rsin();
    s32 i, dx, dy;

    for (i = 0; i < 18; i++) {
        dx = Screen_fade_grid_tbl[i].x - x;
        dy = Screen_fade_grid_tbl[i].y - y;
        Wipe_grid_points[i].x = x + ((scale * ((dx * rcos(angle) - dy * rsin(angle)) >> 8)) >> 16);
        Wipe_grid_points[i].y = y + ((scale * ((dx * rsin(angle) + dy * rcos(angle)) >> 8)) >> 16);
    }
}

