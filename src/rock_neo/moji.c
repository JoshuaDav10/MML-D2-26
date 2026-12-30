#include "rock_neo.h"
#include "memory_map.h"
#include "rock_neo/player_work.h"
#include "rock_neo/moji.h"
#include "rock_neo/game.h"
#include "rock_neo/sound.h"
#include "rock_neo/sce.h"

extern s32 Text_arg_money; // sdata ($gp)
extern s32 Screen_freeze_flag; // lui-accessed word, not in gp census
extern s32 Moji_frame_count; // sdata ($gp)
s32 Cd_read_comb();
void Cd_queue_wait();
s32 Text_number_write(s32, s32, u8*);
s32 Pl_life_refill(s32);
s32 Pl_ammo_refill(s32);
s32 Pl_shield_repair_try(s32);
extern u8 *Moji_payment_name_tbl[];
extern u8 *Moji_place_name_tbl[];
extern u8 Text_arg_index; // sdata ($gp)
extern u8 *Moji_var_tbl[];
extern u8 *Moji_row_name_tbl[];
extern u8 *Moji_script_tbl[];
extern s8 Moji_list_items_from_1[];
s32 Camera_shot_end(void); // s32 (not void) is load-bearing in Moji_cmd_camera_end:
                         // reserving $v0 across the call moves read_ptr to $v1
                         // and lets `return 1` fill the load-delay slot
extern u8 Moji_list_items[];
extern u8 Sce_flag_place_bits;
extern u8 Moji_list_top; // sdata ($gp)
extern u8 Moji_shop_item; // sdata ($gp)
extern u8 Shop_money_short; // sdata ($gp)
extern u16 Moji_shop_price_tbl[];
extern u8 *Moji_weapon_name_tbl[];
extern u8 *Moji_empty_name;
s32 Game_money_short_check(s32);
// byte-view of Player_work (0x800B51B0, size 0x5F4); the script CALL handlers
// index u8 remap tables inside it (at +0x450 and +0x454). Member access forces
// per-site %hi/%lo(Player_work+off) rather than a hoisted base pointer.
extern struct {
    u8 _p[0x450];
    u8 remap450[4];    // +0x450
    u8 remap454[0x1A0]; // +0x454
} Player_work;
extern u16 Card_menu_kind[];
s32 Moji_window_draw(MOJI_TASK*);

u8 Moji_flag[8]; // COMMON on purpose: splat carved 0x80098A58 out of the
                 // extracted data for C to provide; gprel.py gp-rewrites
                 // refs to small .comm symbols in the census (see tool)

/* Start-up of the text system: reads disc set 0x1E and waits for it, then switches off all five
   text tasks, numbers them and zeroes the shared flags and frame count. */
s32 Moji_init(void) {
    s16 no;

    Cd_read_comb(0x1E);
    Cd_queue_wait();
    for (no = 0; no < 5; no++) {
        MOJI_TASK *task = &Moji_work[no];
        Moji_work[no].flags = 0;
        task->read_ptr = 0;
        Moji_work[no].no = no;
        Moji_work[no].page_start = 0;
    }
    Moji_cursor_bytes = 0;
    *(u32 *)Moji_flag = 0;
    Moji_frame_count = 0;
}

/* Starts text task `no` on entry `entry` of the script file `script` (a table of u16 offsets), or
   on the text at `script` itself when entry is 0xFF. Stops any streamed sound the task, or task 4,
   was playing; a start on tasks 0-3 also switches task 4 off. Returns 0 while text is frozen. */
s32 MojiTaskExec(no, script, entry)
s32 no;
u8 *script;
u8 entry;
{
    MOJI_TASK *task;
    u8 *page;
    u32 flags;
    u32 voiceBit; // NOTE: the u8 `entry` param and this named voiceBit local are
              // register-allocation-load-bearing: `no` vs the 0x40000
              // constant tie at priority 12/88 == 3/22 and the u8 param's
              // entry copy breaks the tie the original way (s3/s2)

    if ((*(u32 *)Moji_flag & 0x400000) || Screen_freeze_flag) {
        return 0;
    }
    task = &Moji_work[no];
    voiceBit = 0x40000;
    if (task->flags & voiceBit) {
        Cd_xa_control(0, 1, 0);
    }
    if (no != 4) {
        if (Moji_work[4].flags & voiceBit) {
            Cd_xa_control(0, 1, 0);
        }
        Moji_work[4].flags = 0;
        Moji_work[4].entry_no = 0xFF;
    }
    task->flags = 0x80000000;
    task->frames_per_char = 1;
    task->color = 0;
    task->entry_no = entry;
    task->timer = 0;
    task->left = 0;
    task->top = 0;
    task->xC = 0;
    task->xE = 0;
    task->page_color = task->color;
    if (entry != 0xFF) {
        page = script + *(u16 *)(script + entry * 2);
        task->file = script;
        task->read_ptr = task->page_start = page;
    } else {
        task->read_ptr = task->page_start = script;
        task->file = 0;
    }
    task->scroll_speed = 2;
    task->ot_index = 3;
    task->cursor = 0;
    task->choice_count = 0;
    task->choice_drawn = 0;
    task->window_state = 0;
    task->cols = 0;
    task->rows = 0;
    task->line_count = 0;
    task->bright = 0x80;
    task->base_color = task->color;
    flags = *(u32 *)Moji_flag | 0x80000000;
    task->read_depth = 0;
    task->draw_depth = 0;
    task->scroll_y = 0;
    task->key_repeat = 0;
    task->draw_ptr = task->read_ptr;
    *(u32 *)Moji_flag = flags | (0x8000000 >> no);
    return 1;
}

/* MojiTaskExec for an entry of the script file at 0x80153000. */
void MojiTaskExec2(s32 no, u8 entry) {
    MojiTaskExec(no, (u8*)MEM_STAGE_MSG, entry);
}

/* Switches off all five text tasks, clears the shared text flags and stops the streamed sound if
   any task had one playing. */
s32 MojiTaskKill(void) {
    MOJI_TASK *task;
    u32 allFlags = 0;

    for (task = Moji_work; task < &Moji_work[5]; task++) {
        u32 flags = task->flags;
        task->flags = 0;
        task->entry_no = 0xFF;
        allFlags |= flags;
    }
    if (allFlags & 0x40000) {
        Cd_xa_control(0, 1, 0);
    }
    *(u32 *)Moji_flag = 0;
}

/* Switches off one text task: stops its streamed sound, takes its bit out of Moji_flag and drops
   the one-frame result bits kept there. */
void Moji_task_kill(u8 no) {
    MOJI_TASK *task = &Moji_work[no];
    u32 flags;
    if (task->flags & 0x40000) {
        Cd_xa_control(0, 1, 0);
    }
    task->entry_no = 0xFF;
    task->flags = 0;
    flags = *(u32 *)Moji_flag & 0xBFC1FFFF;
    *(u32 *)Moji_flag = flags & ~(0x08000000 >> no);
}

/* Runs the five text tasks for one frame. First pass: read_ptr reads new text at frames_per_char frames a
   character (half that while triangle is held) and runs the commands it meets through Moji_cmd_tbl.
   Second pass: draws from page_start up to read_ptr, then the window (Moji_window_draw_tbl). Codes
   below 0x84 are characters. */
void Moji_run(void) {
#define NEXT_PRIM_80053B40(type) ((*(type **)0x1F800070)++)
#define ADD_PRIM_80053B40(ot, p) (setaddr(p, getaddr(ot)), setaddr(ot, p))
    extern s32 (*Moji_cmd_tbl[])();
    extern s32 (*Moji_cmd_draw_tbl[])();
    extern s32 (*Moji_window_draw_tbl[])();
    extern u8 Moji_glyph_width_tbl[];
    extern u16 Moji_clut_tbl[];
    extern RECT Moji_draw_area_tbl[];
    extern struct { u8 pad00[0x26]; u16 held; u16 pad28; u16 pressed; u8 pad2C[8]; } Pad_work;
    s32 Cd_reading_check(void);
    void SetDrawArea(void *, RECT *);
    typedef struct { u32 tag; u32 code[2]; } Area_80053B40;
    typedef struct {
        u32 tag;
        u8 r, g, b, code;
        s16 x, y;
        u8 u, v;
        u16 clut;
        s16 w, h;
    } Glyph_80053B40;
    MOJI_TASK *task; 
    Area_80053B40 *area;
    Glyph_80053B40 *glyph;
    RECT rect;
    s32 op;
    DR_MODE *mode;

    if ((*(u32 *)Moji_flag & 0x400000) || Screen_freeze_flag) {
        return;
    }
    task = Moji_work;
    *(u32 *)Moji_flag &= 0x3043FFFF;
    Moji_cursor_bytes = 0;
    for (; task < &Moji_work[5]; task++) {
        if (task->flags & 0x80000000) {
            *(u32 *)Moji_flag |= 0x80000000 | (0x8000000 >> (task - Moji_work));
            if (!(*(u32 *)Moji_flag & 0x40000) && !(*(u32 *)Moji_flag & (0x10000 >> (s16)task->no))) {
                task->pad_held = Pad_work.held;
                task->pad_pressed = Pad_work.pressed;
            } else {
                task->pad_held = 0;
                task->pad_pressed = 0;
            }
            if (!(task->flags & 0x8000000) && (task->pad_held & 0x1000) && (task->flags & 0x40000) &&
                Cd_reading_check()) {
                task->flags &= ~0x40000;
                Cd_xa_control(0, 1, 0);
            }
            while (1) {
                op = task->read_ptr[0];
                if ((u32)op < 0x84) {
                    if ((s16)--task->timer <= 0) {
                        if (!(task->flags & 0x8000000) && (task->pad_held & 0x1000) &&
                            !(task->flags & 0x40000)) {
                            task->timer = (u8)task->frames_per_char >> 1;
                        } else {
                            task->timer = (u8)task->frames_per_char;
                        }
                        task->read_ptr++;
                        if (!(task->flags & 0x60000000)) {
                            if (!(task->flags & 0x40000)) {
                                Sound_call(0x84, 0, 0x64);
                            }
                            task->flags |= 0x40000000;
                        }
                    }
                    if ((s16)task->timer == 0) {
                        task->flags |= 0x40000000;
                        continue;
                    }
                } else if (Moji_cmd_tbl[op - 0x84](task)) {
                    continue;
                }
                if ((u8)task->frames_per_char != 0 || (task->flags & 0x10000000)) {
                    break;
                }
            }
            area = NEXT_PRIM_80053B40(Area_80053B40);
            SetDrawArea(area, &Moji_draw_area_tbl[*(u8 *)0x1F800000]);
            ADD_PRIM_80053B40(&Draw_buf_now->x70[task->ot_index], area);
            task->bright = 0x80;
            task->draw_ptr = task->page_start;
            task->pen_x = task->left;
            task->choice_drawn = 0;
            task->pen_y = task->top + task->scroll_y;
            task->draw_depth = 0;
            task->color = task->page_color;
            while (task->draw_ptr != task->read_ptr) {
                op = task->draw_ptr[0];
                if ((u32)op < 0x84) {
                    if (!(task->flags & 0x100000)) {
                        glyph = NEXT_PRIM_80053B40(Glyph_80053B40);
                        ((u8 *)glyph)[3] = 4;
                        glyph->code = 0x64;
                        glyph->r = task->bright;
                        glyph->g = task->bright;
                        glyph->b = task->bright;
                        glyph->x = task->pen_x;
                        glyph->y = task->pen_y;
                        glyph->w = 0xC;
                        glyph->h = 0xC;
                        glyph->clut = Moji_clut_tbl[task->color];
                        glyph->u = (u8)(task->draw_ptr[0] % 21) * 12;
                        glyph->v = (u8)(task->draw_ptr[0] / 21) * 12;
                        ADD_PRIM_80053B40(&Draw_buf_now->x70[task->ot_index], glyph);
                        task->pen_x += Moji_glyph_width_tbl[task->draw_ptr[0]];
                    }
                    task->draw_ptr++;
                } else {
                    Moji_cmd_draw_tbl[op - 0x84](task);
                }
            }
            rect.x = task->left;
            rect.y = task->top + (*(u8 *)0x1F800000 << 8);
            rect.w = task->cols * 12;
            rect.h = task->rows * 12;
            area = NEXT_PRIM_80053B40(Area_80053B40);
            SetDrawArea(area, &rect);
            ADD_PRIM_80053B40(&Draw_buf_now->x70[task->ot_index], area);
            if (task->flags & 0x4000000) {
                Moji_window_draw_tbl[task->window_kind](task);
            }
        } else {
            *(u32 *)Moji_flag &= ~(0x10000 >> (s16)task->no);
        }
        if (task != &Moji_work[4]) {
            Moji_cursor_bytes |= (s8)task->cursor << ((task - Moji_work) * 8);
        }
        task->flags &= 0xAF7FFFFF;
    }
    mode = NEXT_PRIM_80053B40(DR_MODE);
    SetDrawMode(mode, 0, 0, GetTPage(0, 0, 0x3C0, 0x100), 0);
    ADD_PRIM_80053B40(&Draw_buf_now->x7C, mode);
    Moji_frame_count++;
}
#undef NEXT_PRIM_80053B40
#undef ADD_PRIM_80053B40

/* Draw pass: steps over a command of 1 byte that draws nothing. */
void Moji_cmd_skip1_draw(MOJI_TASK *task) {
    task->draw_ptr += 1;
}

/* Draw pass: steps over a command of 2 bytes that draws nothing. */
void Moji_cmd_skip2_draw(MOJI_TASK *task) {
    task->draw_ptr += 2;
}

/* Draw pass: steps over a command of 3 bytes that draws nothing. */
void Moji_cmd_skip3_draw(MOJI_TASK *task) {
    task->draw_ptr += 3;
}

/* Draw pass: steps over a command of 4 bytes that draws nothing. */
void Moji_cmd_skip4_draw(MOJI_TASK *task) {
    task->draw_ptr += 4;
}

/* Draw pass: steps over a command of 5 bytes that draws nothing. */
void Moji_cmd_skip5_draw(MOJI_TASK *task) {
    task->draw_ptr += 5;
}

/* Draw pass: steps over a command of 6 bytes that draws nothing. */
void Moji_cmd_skip6_draw(MOJI_TASK *task) {
    task->draw_ptr += 6;
}

/* Draw pass: steps over a command of 7 bytes that draws nothing. */
void Moji_cmd_skip7_draw(MOJI_TASK *task) {
    task->draw_ptr += 7;
}

/* Draw pass: steps over a command of 9 bytes that draws nothing. */
void Moji_cmd_skip9_draw(MOJI_TASK *task) {
    task->draw_ptr += 9;
}

/* Draw pass: steps over a command of 11 bytes that draws nothing. */
void Moji_cmd_skip11_draw(MOJI_TASK *task) {
    task->draw_ptr += 11;
}

/* Read pass: steps over a command of 1 byte whose work is all in the draw pass, and reads on. */
s32 Moji_cmd_skip1(MOJI_TASK *task) {
    task->read_ptr += 1;
    return 1;
}

/* Read pass: steps over a command of 2 bytes whose work is all in the draw pass, and reads on. */
s32 Moji_cmd_skip2(MOJI_TASK *task) {
    task->read_ptr += 2;
    return 1;
}

/* Read pass: steps over a command of 3 bytes whose work is all in the draw pass, and reads on. */
s32 Moji_cmd_skip3(MOJI_TASK *task) {
    task->read_ptr += 3;
    return 1;
}

/* Read pass: steps over a command of 5 bytes whose work is all in the draw pass, and reads on. */
s32 Moji_cmd_skip5(MOJI_TASK *task) {
    task->read_ptr += 5;
    return 1;
}

/* Reads an unaligned little-endian 16-bit argument from a script. */
s32 Moji_read_u16(u8 *bytes) {
    return bytes[0] | (bytes[1] << 8);
}

/* Reads an unaligned little-endian 32-bit argument from a script. */
s32 Moji_read_u32(u8 *bytes) {
    return bytes[0] + (bytes[1] << 8) + (bytes[2] << 16) + (bytes[3] << 24);
}

extern s32 (*Moji_window_tbl[])();

/* Command 0x84, end of text: waits the given frames, then closes the window if one is up, or else
   switches the task off and stops its streamed sound. */
s32 Moji_cmd_end(MOJI_TASK* task) {
    s16 wait;

    if (!(task->flags & 0x1000000)) {
        task->flags |= 0x1000000;
        task->timer = Moji_read_u16(task->read_ptr + 1);
    }
    task->flags |= 0x10000000;
    wait = task->timer;
    if (wait <= 0) {
        task->flags |= 0x20000;
        if (task->flags & 0x4000000) {
            task->flags |= 0x100000;
            Moji_window_tbl[task->window_kind](task);
        } else {
            task->flags &= ~0x20000;
            task->flags &= ~0x81000000;
            task->read_ptr += 3;
            if (task->flags & 0x40000) {
                Cd_xa_control(0, 1, 0);
            }
            task->flags &= ~0x40000;
            task->entry_no = 0xFF;
        }
    } else {
        task->timer = wait - 1;
    }
    return 0;
}

/* Command 0x86, new line, read pass: counts the line (the scroll command moves by this count). */
s32 Moji_cmd_newline(MOJI_TASK *task) {
    task->line_count += 1;
    task->read_ptr += 1;
    return 1;
}

/* Command 0x86, new line, draw pass: pen back to the left edge, 12 pixels down, colour back to the
   default base_color. */
void Moji_cmd_newline_draw(MOJI_TASK *task) {
    task->pen_x = task->left;
    task->pen_y += 0xC;
    task->color = task->base_color;
    task->draw_ptr += 1;
}

/* Command 0x87, new page: waits the given frames, then starts an empty page after itself,
   resetting the menu cursor and counts, and raises Moji_flag 0x200000 for that frame. */
s32 Moji_cmd_page(MOJI_TASK *task) {
    if (!(task->flags & 0x1000000)) {
        task->flags |= 0x1000000;
        task->timer = Moji_read_u16(task->read_ptr + 1);
    }
    task->flags |= 0x10000000;
    if ((s16)task->timer <= 0) {
        task->flags &= ~0x1000000;
        task->timer = 5;
        task->cursor = 0;
        task->choice_count = 0;
        task->choice_drawn = 0;
        task->page_start = task->read_ptr = task->read_ptr + 3;
        task->page_color = task->color;
        *(u32 *)Moji_flag |= 0x200000;
    } else {
        task->timer -= 1;
    }
    return 0;
}

/* Command 0x89, draw pass: sets the text colour (a row of the CLUT table Moji_clut_tbl). */
void Moji_cmd_color_draw(MOJI_TASK *task) {
    task->color = task->draw_ptr[1];
    task->draw_ptr += 2;
}

/* Command 0x8A: sets how many frames each character takes; 0 shows the text at once. */
s32 Moji_cmd_speed(MOJI_TASK *task) {
    s32 frames = Moji_read_u16(task->read_ptr + 1);
    task->frames_per_char = frames;
    task->timer = (u8)frames;
    task->read_ptr += 3;
    return 1;
}

/* Command 0x8B: pause for the given number of frames. */
s32 Moji_cmd_wait(MOJI_TASK *task) {
    if (!(task->flags & 0x1000000)) {
        task->flags |= 0x1000000;
        task->timer = Moji_read_u16(task->read_ptr + 1);
    }
    task->flags |= 0x10000000;
    if ((s16)task->timer <= 0) {
        task->flags &= ~0x1000000;
        task->read_ptr += 3;
    } else {
        task->timer -= 1;
    }
    return 0;
}

/* Command 0x8C: sets the text area: left and top in pixels, then width in characters and height in
   lines. */
s32 Moji_cmd_text_area_set(MOJI_TASK *task) {
    task->left = Moji_read_u16(task->read_ptr + 1);
    task->top = Moji_read_u16(task->read_ptr + 3);
    task->cols = task->read_ptr[5];
    task->rows = task->read_ptr[6];
    task->read_ptr += 7;
    return 1;
}

/* Command 0x8D: waits until the text task named by the next byte is off or has finished its end-
   of-text wait (flag 0x20000). */
s32 Moji_cmd_task_wait(MOJI_TASK *task) {
    u8 *script = task->read_ptr;
    u32 otherFlags;

    task->flags |= 0x10000000;
    otherFlags = Moji_work[script[1]].flags;
    if ((s32)otherFlags >= 0 || (otherFlags & 0x20000)) {
        task->read_ptr = script + 2;
        return 1;
    }
    return 0;
}

/* Command 0x8E: plays the sound whose number is the next two bytes. */
s32 Moji_cmd_sound(MOJI_TASK *task) {
    Sound_call((u16)Moji_read_u16(task->read_ptr + 1), 0, 0);
    task->read_ptr += 3;
    return 1;
}

s32 Cd_xa_play(s32);
s32 Cd_reading_check(void);

/* Command 0x8F: starts the streamed XA clip with the 32-bit id that follows and waits on
   Cd_reading_check; then marks the task as playing it, which silences the typing sound. */
s32 Moji_cmd_xa_play(MOJI_TASK *task) {
    u32 flags = task->flags;
    if (!(flags & 0x1000000)) {
        task->flags = flags | 0x1000000;
        Cd_xa_play(Moji_read_u32(task->read_ptr + 1));
    } else if (Cd_reading_check()) {
        task->timer = 5;
        *(u32 *)Moji_flag |= 0x100000;
        task->flags = (task->flags | 0x40000) & 0xFEFFFFFF;
        task->read_ptr += 5;
    }
    task->flags |= 0x10000000;
    return 0;
}

/* Command 0x90, call, read pass: saves the return place and goes to the entry in the next byte,
   from this task's script file or else from Moji_script_tbl. */
s32 Moji_cmd_call(MOJI_TASK *task) {
    u16 depth = task->read_depth;
    task->read_depth = depth + 1;
    task->read_stack[depth] = task->read_ptr + 2;
    if (task->file != 0) {
        task->read_ptr = task->file + ((u16 *)task->file)[task->read_ptr[1]];
    } else {
        task->read_ptr = Moji_script_tbl[task->read_ptr[1]];
    }
    return 1;
}

/* Command 0x90, call, draw pass: the same jump for the draw pointer, which has its own return
   stack. */
void Moji_cmd_call_draw(MOJI_TASK *task) {
    u16 depth = task->draw_depth;
    task->draw_depth = depth + 1;
    task->draw_stack[depth] = task->draw_ptr + 2;
    if (task->file != 0) {
        task->draw_ptr = task->file + ((u16 *)task->file)[task->draw_ptr[1]];
    } else {
        task->draw_ptr = Moji_script_tbl[task->draw_ptr[1]];
    }
}

/* Command 0x91, return, read pass. */
s32 Moji_cmd_return(MOJI_TASK *task) {
    task->read_ptr = task->read_stack[--task->read_depth];
    return 1;
}

/* Command 0x91, return, draw pass. */
void Moji_cmd_return_draw(MOJI_TASK *task) {
    task->draw_ptr = task->draw_stack[--task->draw_depth];
}

extern s32 (*Moji_window_tbl[])();

/* Command 0x93, window: takes the window kind from the next byte and runs that kind's routine in
   Moji_window_tbl once a frame; that routine moves read_ptr on when it is done. */
s32 Moji_cmd_window(MOJI_TASK *task) {
    u32 flags = task->flags;
    u8 kind;

    if (flags & 0x2000000) {
        task->flags = flags & ~0x2000000;
        task->window_state = 0;
    }
    kind = task->read_ptr[1];
    task->window_kind = kind;
    Moji_window_tbl[kind]();
    return 0;
}

extern s32 (*Moji_window_skip_tbl[])();

/* Command 0x93, draw pass: runs the window kind's entry in Moji_window_skip_tbl. Every entry there steps
   over the three bytes. */
void Moji_cmd_window_draw(MOJI_TASK *task) {
    Moji_window_skip_tbl[task->window_kind]();
}

/* Command 0x94: from here on triangle neither speeds up the text nor cuts off its streamed sound,
   until command 0x98. */
s32 Moji_cmd_fast_off(MOJI_TASK *task) {
    task->flags |= MOJI_TASK0_ON;
    task->read_ptr += 1;
    return 1;
}

/* Command 0x95: stays on this byte every frame; the text goes no further until the task is stopped
   or restarted. */
s32 Moji_cmd_halt(void) {
    return 0;
}

/* Command 0x96, menu entry, read pass: counts one choice and holds pad input off the entries until
   the choice command (0x97). */
s32 Moji_cmd_choice(MOJI_TASK *task) {
    u8 count = task->choice_count + 1;
    u32 flags = task->flags | 0x400800;
    u8 *next = task->read_ptr + 3;
    task->key_repeat = 0;
    task->flags = flags;
    task->choice_count = count;
    task->read_ptr = next;
    return 1;
}

typedef struct {
    u32 flags;      /* 0x00 */
    u8 pad04[0x10];
    u8 *draw_ptr;     /* 0x14 */
    u8 pad18[0x59];
    s8 cursor;      /* 0x71: highlighted entry */
    u8 pad72;
    s8 entry;       /* 0x73: entry being drawn */
    u8 *mark;       /* 0x74 */
    u8 bright;      /* 0x78 */
    u8 pad79[0x3F];
    u16 padHeld;    /* 0xB8 */
    u16 padPressed; /* 0xBA */
    u16 repeat;     /* 0xBC */
} MenuEntry_80054BEC;

/* Command 0x96, menu entry, draw pass (run for each entry every frame). Patches the byte after the
   command to the cursor character 0x60 on the highlighted entry, 0xED otherwise. The d-pad moves
   to the entry numbers packed four bits each in the two bytes (left and right, up and down),
   repeating when held. */
void Moji_cmd_choice_draw(MenuEntry_80054BEC *task) {
    s16 before;

    task->draw_ptr[3] = 0xED;
    task->bright = 0;
    if (task->cursor == task->entry && !(task->flags & 0xC00000)) {
        before = task->cursor;
        if (!(task->padPressed & 0x4000)) {
            if (task->padPressed & 0x10) {
                task->cursor = task->draw_ptr[2] >> 4;
                task->repeat = 0;
            } else if ((*(s32 *)&task->padHeld & 0x100010) == 0x10) {
                if (task->repeat > 0xC) {
                    task->cursor = task->draw_ptr[2] >> 4;
                    task->repeat = 0xC;
                } else {
                    task->repeat++;
                }
            } else if (task->padPressed & 0x40) {
                task->cursor = task->draw_ptr[2] & 0xF;
                task->repeat = 0;
            } else if ((*(s32 *)&task->padHeld & 0x400040) == 0x40) {
                if (task->repeat > 0xC) {
                    task->cursor = task->draw_ptr[2] & 0xF;
                    task->repeat = 0xC;
                } else {
                    task->repeat++;
                }
            } else if (task->padPressed & 0x80) {
                task->cursor = task->draw_ptr[1] >> 4;
                task->repeat = 0;
            } else if ((*(s32 *)&task->padHeld & 0x800080) == 0x80) {
                if (task->repeat > 0xC) {
                    task->cursor = task->draw_ptr[1] >> 4;
                    task->repeat = 0xC;
                } else {
                    task->repeat++;
                }
            } else if (task->padPressed & 0x20) {
                task->cursor = task->draw_ptr[1] & 0xF;
                task->repeat = 0;
            } else if ((*(s32 *)&task->padHeld & 0x200020) == 0x20) {
                if (task->repeat > 0xC) {
                    task->cursor = task->draw_ptr[1] & 0xF;
                    task->repeat = 0xC;
                } else {
                    task->repeat++;
                }
            }
        }
        task->draw_ptr[3] = 0x60;
        task->bright += 0x30;
        task->mark = task->draw_ptr + 3;
        task->flags |= 0x800000;
        if (before != task->cursor) {
            Sound_call(0x81, 1, 0);
        }
    }
    task->bright += 0x50;
    task->entry++;
    task->draw_ptr += 3;
}

typedef struct {
    u32 flags;       /* 0x00 */
    s16 delay;       /* 0x04 */
    u8 pad06[0x36];
    u8 page_color;
    u8 pad3D;
    u8 color;
    u8 pad3F[5];
    u8 *base;        /* 0x44: table of entry offsets, or none */
    u8 *entryStart;  /* 0x48 */
    u8 pad4C[0x20];
    u8 *read_ptr;     /* 0x6C */
    u8 pad70;
    s8 cursor;       /* 0x71 */
    s8 count;        /* 0x72: number of choices */
    u8 pad73;
    u8 *mark;        /* 0x74: the cursor glyph in the text */
    u8 bright;       /* 0x78 */
    u8 saved[3];     /* 0x79: cursors remembered between menus */
    u8 pad7C[0x3C];
    u16 padHeld;     /* 0xB8 */
    u16 padPressed;  /* 0xBA */
    u8 padBC[6];
    u16 entry;       /* 0xC2 */
} Menu_80054E54;

/* Command 0x97, 0xE8 and 0xEA: waits for a menu choice (cross; triangle or in the sub screen Start
   picks the last entry where allowed), leaves it in Moji_flag's low byte with bit 0x40000000 and
   jumps to that choice's entry (0xFF: reads on). In 0xEA, choices 1 to 4 instead sort the sub
   screen's list. */
s32 Moji_cmd_choice_wait(Menu_80054E54 *task) {
    void Sub_screen_sort_attack(void);
    void Sub_screen_sort_energy(void);
    void Sub_screen_sort_range(void);
    void Sub_screen_sort_rapid(void);
    extern u8 Moji_list_top_saved;
    s16 wait;
    u8 options;
    u8 entry;
    u8 *file;

    if (!(task->flags & 0x1000000)) {
        task->flags = (task->flags | 0x1000000) & ~0x8000;
        task->delay = 5;
        options = task->read_ptr[1];
        if (options & 0x40) {
            if (options & 0x80) {
                task->flags |= 0x8000;
            }
            task->cursor = task->saved[0];
        } else if (options & 0x20) {
            if (options & 0x80) {
                task->flags |= 0x8000;
            }
            task->cursor = task->saved[1];
        } else if (options & 0x10) {
            if (options & 0x80) {
                task->flags |= 0x8000;
            }
            task->cursor = task->saved[2];
        } else {
            if (options & 0x80) {
                task->flags |= 0x8000;
            }
            task->cursor = task->read_ptr[1] & 0x3F;
        }
    }
    task->flags = (task->flags | 0x10000000) & ~0x400000;
    *(u32 *)Moji_flag |= 0x40000;
    wait = task->delay;
    if (wait <= 0) {
        if ((!(task->flags & 0x4000) || task->cursor == task->count - 1 || (task->padPressed & 0x1000)) &&
            ((task->padPressed & 0x4000) || ((task->padPressed & 0x1000) && (task->flags & 0x8000)) ||
             ((task->padPressed & 8) && Game_work.routine_0 == 4))) {
            if (((task->padPressed & 0x1000) && (task->flags & 0x8000)) ||
                ((task->padPressed & 8) && Game_work.routine_0 == 4)) {
                task->cursor = task->count - 1;
                Sound_call(0x83, 1, 0);
            } else {
                Sound_call(0x82, 1, 0);
            }
            *(u32 *)Moji_flag &= ~0xFF;
            if (task->read_ptr[0] == 0xEA && task->cursor != 5 && task->cursor != 0) {
                switch (task->cursor) {
                case 1:
                    Sub_screen_sort_attack();
                    break;
                case 2:
                    Sub_screen_sort_energy();
                    break;
                case 3:
                    Sub_screen_sort_range();
                    break;
                case 4:
                    Sub_screen_sort_rapid();
                    break;
                }
            } else {
                if (task->read_ptr[0] == 0xE8) {
                    *(u32 *)Moji_flag |= 0x40000000 | Moji_list_items[task->cursor];
                } else {
                    *(u32 *)Moji_flag |= 0x40000000 | (u8)task->cursor;
                }
                task->mark[0] = 0xED;
                task->delay = 5;
                task->flags = (task->flags | 0x400000) & 0xEEFF97FF;
                entry = task->read_ptr[task->cursor + 2];
                if (task->read_ptr[1] & 0x40) {
                    task->saved[0] = task->cursor;
                    Moji_list_top_saved = Moji_list_top;
                }
                if (task->read_ptr[1] & 0x20) {
                    task->saved[1] = task->cursor;
                }
                if (task->read_ptr[1] & 0x10) {
                    task->saved[2] = task->cursor;
                }
                if (entry == 0xFF) {
                    task->read_ptr += task->count + 2;
                } else {
                    file = task->base;
                    task->entry = entry;
                    if (file != 0) {
                        task->read_ptr = task->entryStart = file + ((u16 *)file)[entry];
                    } else {
                        task->read_ptr = task->entryStart = Moji_script_tbl[entry];
                    }
                    task->color = 0;
                    task->page_color = 0;
                    task->count = 0;
                }
                task->bright = 0x80;
                return 1;
            }
        }
    } else {
        task->delay = wait - 1;
    }
    task->bright = 0x80;
    return 0;
}

/* Draw pass of the choice command: steps over it and its table of one entry per choice. */
void Moji_cmd_choice_wait_draw(MOJI_TASK *task) {
    task->draw_ptr += task->choice_count + 2;
}

/* Command 0x98: allows triangle to speed up and skip again (undoes command 0x94). */
s32 Moji_cmd_fast_on(MOJI_TASK *task) {
    task->flags &= ~MOJI_TASK0_ON;
    task->read_ptr += 1;
    return 1;
}

/* Command 0x99: starts another text task: the task number, then the entry (of this script file, or
   else of Moji_script_tbl). */
s32 Moji_cmd_task_start(MOJI_TASK *task) {
    u8 *script = task->read_ptr;
    u8 *file = task->file;
    u8 no = script[1];
    u8 entry = script[2];

    task->read_ptr = script + 3;
    if (file != 0) {
        MojiTaskExec((s8)no, file, entry);
    } else {
        MojiTaskExec((s8)no, Moji_script_tbl[entry], 0xFF);
    }
    return 1;
}

/* Command 0x9A: sets the story flag named by the next two bytes. */
s32 Moji_cmd_flag_on(MOJI_TASK *task) {
    Sce_flag_on((u16)Moji_read_u16(task->read_ptr + 1));
    task->read_ptr += 3;
    return 1;
}

/* Command 0x9B: clears the story flag named by the next two bytes. */
s32 Moji_cmd_flag_off(MOJI_TASK *task) {
    Sce_flag_off((u16)Moji_read_u16(task->read_ptr + 1));
    task->read_ptr += 3;
    return 1;
}

/* Command 0x9C: branch on a story flag: one entry byte if set, another if not; 0xFF reads on. Uses
   the task's script file only; there is no fallback when it has none. */
s32 Moji_cmd_flag_branch(MOJI_TASK *task) {
    u8 entry;
    u8 *file;

    if (Sce_flag_test((u16)Moji_read_u16(task->read_ptr + 1))) {
        entry = task->read_ptr[3];
    } else {
        entry = task->read_ptr[4];
    }
    if (entry == 0xFF) {
        task->read_ptr += 5;
    } else {
        task->entry_no = entry;
        file = task->file;
        task->page_start = task->read_ptr = file + ((u16 *)file)[entry];
    }
    return 1;
}

/* Command 0x9D: waits the given frames, then scrolls the page up scroll_speed pixels a frame until all the
   counted lines have gone, and starts a new page. */
s32 Moji_cmd_scroll(MOJI_TASK* task) {
    s32 height;

    if (!(task->flags & 0x1000000)) {
        task->flags |= 0x1000000;
        task->timer = Moji_read_u16(task->read_ptr + 1);
        task->line_count++;
    }
    task->flags |= 0x10000000;
    height = (s8)task->line_count * 12;
    if ((s16)--task->timer < 0) {
        if ((s16)task->timer * (s8)task->scroll_speed < -height) {
            task->cursor = 0;
            task->choice_count = 0;
            task->choice_drawn = 0;
            task->line_count = 0;
            task->scroll_y += height;
            task->flags &= ~0x1000000;
            task->page_start = task->read_ptr = task->read_ptr + 3;
            task->page_color = task->color;
        } else {
            task->scroll_y -= (s8)task->scroll_speed;
        }
    }
    return 0;
}

/* Command 0xA0, draw pass: moves the pen right by the given number of pixels. */
void Moji_cmd_indent_draw(MOJI_TASK *task) {
    task->pen_x += Moji_read_u16(task->draw_ptr + 1);
    task->draw_ptr += 3;
}

/* Command 0xA1: turns the typing sound off. */
s32 Moji_cmd_beep_off(MOJI_TASK *task) {
    task->flags |= 0x20000000;
    task->read_ptr += 1;
    return 1;
}

/* Command 0xA2: turns the typing sound back on. */
s32 Moji_cmd_beep_on(MOJI_TASK *task) {
    task->flags &= ~0x20000000;
    task->read_ptr += 1;
    return 1;
}

void Debug_print(s32, void*, ...);
extern u8 Moji_continue_mark_text[];
extern u8 Debug_page_write;

/* Command 0x9F: after 10 frames shows a blinking continue mark at the bottom right of the text area
   until a face button is down, or goes on without one if the task's streamed sound flag (0x40000)
   is set. Sets Moji_flag 0x80000 when it goes on. */
s32 Moji_cmd_button_wait(MOJI_TASK* task) {
    s16 delay;

    if (!(task->flags & 0x1000000)) {
        task->flags |= 0x1000000;
        task->timer = 10;
    }
    task->flags |= 0x10000000;
    delay = task->timer;
    if (delay <= 0) {
        if (!(task->flags & 0x40000) && !(task->pad_held & 0xF000)) {
            if (((u32)Moji_frame_count & 0xF) < 8) {
                Debug_page_write = 0;
                Debug_print(((s16)task->left + task->cols * 12 - 4) |
                                  (((s16)task->top + task->rows * 12 - 4) << 9),
                              Moji_continue_mark_text);
            }
        } else {
            *(u32*)Moji_flag |= 0x80000;
            task->flags &= ~0x1000000;
            task->read_ptr += 1;
        }
    } else {
        task->timer = delay - 1;
    }
    return 0;
}

/* Command 0xA4: waits up to the given number of frames, ending early if the task's streamed sound
   flag (0x40000) is off. That flag is cleared when triangle cuts the sound off, not when the clip
   runs out. */
s32 Moji_cmd_xa_wait(MOJI_TASK *task) {
    s16 left;

    if (!(task->flags & 0x1000000)) {
        task->flags |= 0x1000000;
        task->timer = Moji_read_u16(task->read_ptr + 1);
    }
    task->flags |= 0x10000000;
    left = task->timer;
    if (left <= 0 || !(task->flags & 0x40000)) {
        task->timer = 0;
        task->flags &= 0xEEFFFFFF;
        task->read_ptr += 3;
        return 1;
    }
    task->timer = left - 1;
    return 0;
}

#include "stage_moji_pos.h"

extern u8 Talk_work[];
extern MojiShortVec* Talk_target_pos;
extern s32 Camera_pitch;
extern u8 Scene_work[];
s32 Vec_heading(MojiShortVec*, u8*);
void Camera_shot_start(MojiLongVec*, s32, s32, s32);
void Camera_move_to(MojiLongVec*, s32, s32, s32);
s32 Camera_in_move(void);

/* Command 0xA5: moves the camera to look at the thing being talked to (position at Talk_target_pos),
   from the player's side. Arguments: a byte for Talk_work[1], distance, angle offset, pitch offset
   and height offset. Waits until the move is over. */
s32 Moji_cmd_camera_start(MOJI_TASK* task) {
    MojiLongVec lookAt;
    MojiShortVec target;
    u8* talk = Talk_work;
    u8* player = (u8*)&Player_work;

    if (!(task->flags & 0x1000000)) {
        task->flags |= 0x1000000;
        target = *Talk_target_pos;
        lookAt.x = Talk_target_pos->x;
        lookAt.y = Talk_target_pos->y + (s16)Moji_read_u16(task->read_ptr + 9);
        lookAt.z = Talk_target_pos->z;
        if (Scene_work[0] == 0) {
            Camera_shot_start(&lookAt, (u16)Moji_read_u16(task->read_ptr + 3),
                          Vec_heading(&target, player + 0x14) + (u16)Moji_read_u16(task->read_ptr + 5),
                          Camera_pitch + (u16)Moji_read_u16(task->read_ptr + 7));
        } else {
            Camera_move_to(&lookAt, (u16)Moji_read_u16(task->read_ptr + 3),
                          Vec_heading(&target, player + 0x14) + (u16)Moji_read_u16(task->read_ptr + 5),
                          Camera_pitch + (u16)Moji_read_u16(task->read_ptr + 7));
        }
        task->flags |= 0x10000;
        talk[1] = Moji_read_u16(task->read_ptr + 1);
    }
    task->flags |= 0x10000000;
    if (Camera_in_move() == 0) {
        task->flags &= 0xEEFFFFFF;
        task->read_ptr += 0xB;
        return 1;
    }
    return 0;
}

/* Command 0xA6: branch on where the player is: one entry byte if stage and area equal the two
   bytes given, another if not; 0xFF reads on. Uses the task's script file only. */
s32 Moji_cmd_area_branch(MOJI_TASK *task) {
    u8 *script = task->read_ptr;
    u8 entry;
    u8 *file;

    if (Game_work.stage_no == script[1] && Game_work.area_no == script[2]) {
        entry = script[3];
    } else {
        entry = task->read_ptr[4];
    }
    if (entry == 0xFF) {
        task->read_ptr += 5;
    } else {
        task->entry_no = entry;
        file = task->file;
        task->page_start = task->read_ptr = file + ((u16 *)file)[entry];
    }
    return 1;
}

/* Command 0xA7: closes a Game_logo screen picture slot (Game_logo_kill; 0xFFFF closes all) if the
   first word is not 0, else opens the slot with the 32-bit request that follows. */
s32 Moji_cmd_logo(MOJI_TASK *task) {
    if ((u16)Moji_read_u16(task->read_ptr + 1)) {
        Game_logo_kill((s16)Moji_read_u16(task->read_ptr + 3));
    } else {
        s32 slot = Moji_read_u16(task->read_ptr + 3) & 0xFFFF;
        Game_logo_open(slot, Moji_read_u32(task->read_ptr + 5));
    }
    task->read_ptr += 9;
    return 1;
}

/* Command 0xA8: if a window is up, runs its closing routine every frame until the window is gone,
   hiding the text; then reads on. */
s32 Moji_cmd_window_close(MOJI_TASK *task) {
    u32 flags = task->flags;

    if (flags & 0x4000000) {
        task->flags = flags | 0x100000;
        Moji_window_tbl[task->window_kind]();
        return 0;
    }
    task->read_ptr += 1;
    return 1;
}

/* Command 0xA9: ends the camera shot this task started with command 0xA5, if any. */
s32 Moji_cmd_camera_end(MOJI_TASK *task) {
    if (task->flags & 0x10000) {
        Camera_shot_end();
        task->flags &= ~0x10000;
    }
    task->read_ptr += 1;
    return 1;
}

extern u8 *Moji_var_tbl[];

/* Command 0xAC: stores a byte in the variable picked by number from Moji_var_tbl (options, shop
   number, list top, message arguments). */
s32 Moji_cmd_var_set(MOJI_TASK *task) {
    u8 *script = task->read_ptr;
    *Moji_var_tbl[script[1]] = script[2];
    task->read_ptr += 3;
    return 1;
}

/* Command 0xAD, on/off menu entry, read pass: counts one choice; cross will only confirm on the
   last entry. */
s32 Moji_cmd_switch(MOJI_TASK *task) {
    u8 count = task->choice_count + 1;
    u32 flags = task->flags | 0x404000;
    u8 *next = task->read_ptr + 7;
    task->key_repeat = 0;
    task->flags = flags;
    task->choice_count = count;
    task->read_ptr = next;
    return 1;
}

typedef struct {
    u32 flags;      /* 0x00 */
    u8 pad04[0x10];
    u8 *draw_ptr;     /* 0x14 */
    u8 pad18[0x2C];
    u8 *base;       /* 0x44: the script file, or none */
    u8 pad48[0x29];
    s8 cursor;      /* 0x71: highlighted entry */
    s8 count;       /* 0x72: number of entries */
    s8 entry;       /* 0x73: entry being drawn */
    u8 *mark;       /* 0x74 */
    u8 bright;      /* 0x78 */
    u8 pad79[0x3F];
    u16 padHeld;    /* 0xB8 */
    u16 padPressed; /* 0xBA */
    u16 repeat;     /* 0xBC */
} MenuEntry_80055CFC;

/* Command 0xAD, on/off menu entry, draw pass. On the highlighted entry up and down move the
   cursor, left and right set the entry's variable off or on and cross flips it; the text for the
   current state is restarted as another task every frame. */
void Moji_cmd_switch_draw(MenuEntry_80055CFC *task) {
    s16 before;

    task->draw_ptr[7] = 0xED;
    task->bright = 0;
    if (task->cursor == task->entry && !(task->flags & 0xC00000)) {
        before = task->cursor;
        if (task->padPressed & 0x10) {
            task->cursor = task->draw_ptr[2] >> 4;
            task->repeat = 0;
        } else if ((*(s32 *)&task->padHeld & 0x100010) == 0x10) {
            if (task->repeat > 0xC) {
                task->cursor = task->draw_ptr[2] >> 4;
                task->repeat = 0xC;
            } else {
                task->repeat++;
            }
        } else if (task->padPressed & 0x40) {
            task->cursor = task->draw_ptr[2] & 0xF;
            task->repeat = 0;
        } else if ((*(s32 *)&task->padHeld & 0x400040) == 0x40) {
            if (task->repeat > 0xC) {
                task->cursor = task->draw_ptr[2] & 0xF;
                task->repeat = 0xC;
            } else {
                task->repeat++;
            }
        } else if (task->padPressed & 0x80) {
            task->repeat = 0;
            if (task->cursor != task->count - 1) {
                if (*Moji_var_tbl[task->draw_ptr[3]] == 1) {
                    Sound_call(0x82, 1, 0);
                }
                *Moji_var_tbl[task->draw_ptr[3]] = 0;
            }
        } else if (task->padPressed & 0x20) {
            task->repeat = 0;
            if (task->cursor != task->count - 1) {
                if (*Moji_var_tbl[task->draw_ptr[3]] == 0) {
                    Sound_call(0x82, 1, 0);
                }
                *Moji_var_tbl[task->draw_ptr[3]] = 1;
            }
        } else if (task->padPressed & 0x4000) {
            *Moji_var_tbl[task->draw_ptr[3]] ^= 1;
            if (task->cursor != task->count - 1) {
                Sound_call(0x82, 1, 0);
                task->padPressed &= ~0x4000;
            }
        }
        if (task->base != 0) {
            MojiTaskExec(task->draw_ptr[4], task->base, task->draw_ptr[*Moji_var_tbl[task->draw_ptr[3]] + 5]);
        } else {
            MojiTaskExec(task->draw_ptr[4], Moji_script_tbl[task->draw_ptr[*Moji_var_tbl[task->draw_ptr[3]] + 5]], 0xFF);
        }
        task->draw_ptr[7] = 0x60;
        task->bright += 0;     /* no change, but the listing stores it again */
        task->mark = task->draw_ptr + 7;
        task->flags |= 0x800000;
        if (before != task->cursor) {
            Sound_call(0x81, 1, 0);
        }
    }
    task->bright += 0x80;
    task->entry++;
    task->draw_ptr += 7;
}

/* Command 0xAE, draw pass: full brightness if the variable holds the given value, dim otherwise,
   to mark the setting in use. */
void Moji_cmd_var_bright_draw(MOJI_TASK *task) {
    u8 *script = task->draw_ptr;
    if (Moji_var_tbl[script[1]][0] != script[2]) {
        task->bright = 0x40;
    } else {
        task->bright = 0x80;
    }
    task->draw_ptr += 3;
}

/* Command 0xAF, new line with its own height, read pass: counts the line. */
s32 Moji_cmd_newline_by(MOJI_TASK *task) {
    task->line_count += 1;
    task->read_ptr += 2;
    return 1;
}

/* Command 0xAF, draw pass: new line, moving down by the number of pixels in the next byte. */
void Moji_cmd_newline_by_draw(MOJI_TASK *task) {
    task->pen_x = task->left;
    task->pen_y += task->draw_ptr[1];
    task->color = task->base_color;
    task->draw_ptr += 2;
}

/* Command 0xB0, draw pass: sets the brightness of the characters that follow. */
void Moji_cmd_bright_draw(MOJI_TASK *task) {
    task->bright = task->draw_ptr[1];
    task->draw_ptr += 2;
}

/* Command 0xB2: refills the player's life a little each frame and waits until it is full. */
s32 Moji_cmd_life_fill(MOJI_TASK *task) {
    if (Pl_life_refill(1)) {
        task->read_ptr += 1;
        return 1;
    }
    return 0;
}

/* Command 0xB3: refills the current weapon's ammunition each frame and waits until it is full. */
s32 Moji_cmd_ammo_fill(MOJI_TASK *task) {
    if (Pl_ammo_refill(1)) {
        task->read_ptr += 1;
        return 1;
    }
    return 0;
}

/* Command 0xB4: repairs the player's broken life shield (byte 0xF of the life panel) and waits
   until it is whole; the scripts follow it with a message that says so. */
s32 Moji_cmd_shield_repair(MOJI_TASK *task) {
    if (Pl_shield_repair_try(1)) {
        task->read_ptr += 1;
        return 1;
    }
    return 0;
}

/* Command 0xB5: branch to one of four entries: life shield broken and the special weapon's ammo not
   full, shield broken and ammo full, shield whole and ammo not full, both in order (0xFF: reads
   on). */
s32 Moji_cmd_shield_ammo_branch(MOJI_TASK* task) {
    u8 panelIdle;
    u8 ammoFull;
    u8 entry;
    u8* file;

    panelIdle = Pl_shield_repair_try(0);
    ammoFull = Pl_ammo_refill(0);
    if (panelIdle == 0) {
        if (ammoFull == 0) {
            entry = task->read_ptr[1];
            task->timer = 5;
        } else {
            entry = task->read_ptr[2];
            task->timer = 5;
        }
    } else {
        if (ammoFull == 0) {
            entry = task->read_ptr[3];
            task->timer = 5;
        } else {
            entry = task->read_ptr[4];
            task->timer = 5;
        }
    }
    if (entry == 0xFF) {
        task->read_ptr += 5;
    } else {
        file = task->file;
        task->entry_no = entry;
        if (file != 0) {
            task->read_ptr = task->page_start = file + ((u16*)file)[entry];
        } else {
            task->read_ptr = task->page_start = Moji_script_tbl[entry];
        }
        task->color = 0;
        task->page_color = 0;
        task->choice_count = 0;
    }
    return 1;
}

extern u8 Moji_shop_number;
extern u8 Text_arg_item;

/* Command 0xB6 (shop menus), draw pass: notes the item under the cursor in Text_arg_item (0x20 is
   added when the shop number Moji_shop_number is not 0) and, under a list menu (flag 0x2000), starts the
   text for that item as another task. */
void Moji_cmd_shop_item_task_draw(MOJI_TASK *task) {
    if (Moji_shop_number == 0) {
        Text_arg_item = Moji_list_items[Moji_list_top + (s8)task->cursor];
    } else {
        Text_arg_item = Moji_list_items[Moji_list_top + (s8)task->cursor] + 0x20;
    }
    if (task->flags & 0x2000) {
        u8 *file = task->file;

        if (file != 0) {
            MojiTaskExec(task->draw_ptr[1], file,
                         (u8)(task->draw_ptr[2] + Moji_list_items[Moji_list_top + (s8)task->cursor]));
        } else {
            MojiTaskExec(task->draw_ptr[1],
                         Moji_script_tbl[task->draw_ptr[2] + Moji_list_items[Moji_list_top + (s8)task->cursor]],
                         0xFF);
        }
    }
    task->draw_ptr += 3;
}

/* Command 0xD6, draw pass: starts another text task on the entry whose number is the given one
   plus the menu cursor. */
void Moji_cmd_cursor_task_draw(MOJI_TASK *task) {
    u8 *file = task->file;

    if (file != 0) {
        MojiTaskExec(task->draw_ptr[1], file, (u8)(task->draw_ptr[2] + task->cursor));
    } else {
        MojiTaskExec(task->draw_ptr[1], Moji_script_tbl[task->draw_ptr[2] + (s8)task->cursor], 0xFF);
    }
    task->draw_ptr += 3;
}

/* Command 0xDE, draw pass: as 0xD6, but adds the item number on the list row under the cursor. */
void Moji_cmd_row_task_draw(MOJI_TASK *task) {
    u8 *file = task->file;

    if (file != 0) {
        MojiTaskExec(task->draw_ptr[1], file,
                     (u8)(task->draw_ptr[2] + Moji_list_items[(s8)task->cursor + Moji_list_top]));
    } else {
        MojiTaskExec(task->draw_ptr[1],
                     Moji_script_tbl[task->draw_ptr[2] + (s8)Moji_list_items[(s8)task->cursor + Moji_list_top]],
                     0xFF);
    }
    task->draw_ptr += 3;
}

/* Command 0xE3, draw pass: starts another task on the entry for the part in the player's list at
   0x454 under the cursor (entry = given number + part - 1). */
void Moji_cmd_parts_list_task_draw(MOJI_TASK *task) {
    u8 *file = task->file;

    if (file != 0) {
        MojiTaskExec(task->draw_ptr[1], file,
                     (u8)(task->draw_ptr[2] +
                          Player_work.remap454[(s8)task->cursor + Moji_list_top] - 1));
    } else {
        MojiTaskExec(task->draw_ptr[1],
                     Moji_script_tbl[task->draw_ptr[2] +
                                Player_work.remap454[(s8)task->cursor + Moji_list_top] - 1],
                     0xFF);
    }
    task->draw_ptr += 3;
}

/* Command 0xE5, draw pass: as 0xE3, for the equipped part (player 0x450) of the slot under the
   cursor. */
void Moji_cmd_part_slot_task_draw(MOJI_TASK *task) {
    u8 *file = task->file;

    if (file != 0) {
        MojiTaskExec(task->draw_ptr[1], file,
                     (u8)(task->draw_ptr[2] + Player_work.remap450[(s8)task->cursor] - 1));
    } else {
        MojiTaskExec(task->draw_ptr[1],
                     Moji_script_tbl[task->draw_ptr[2] + Player_work.remap450[(s8)task->cursor] - 1],
                     0xFF);
    }
    task->draw_ptr += 3;
}

extern u8 Moji_list_row_entry;

/* Command 0xB7, list line, read pass: writes Moji_list_row_entry into the script as the entry that the call
   command (0x90) behind the line goes to (the text of a row), notes which item this line holds in
   Text_arg_item and counts one choice. */
s32 Moji_cmd_list_line(MOJI_TASK* task) {
    u8 count;
    u32 flags;
    u8* next;

    task->read_ptr[5] = Moji_list_row_entry;
    if (Moji_shop_number == 0) {
        Text_arg_item = Moji_list_items[Moji_list_top + (s8)task->choice_count];
    } else {
        Text_arg_item = Moji_list_items[Moji_list_top + (s8)task->choice_count] + 0x20;
    }
    count = task->choice_count + 1;
    flags = task->flags | 0x402000;
    next = task->read_ptr + 3;
    task->key_repeat = 0;
    task->flags = flags;
    task->choice_count = count;
    task->read_ptr = next;
    return 1;
}

typedef struct {
    u32 flags;      /* 0x00 */
    u8 pad04[0x10];
    u8 *draw_ptr;     /* 0x14 */
    u8 pad18[0x2C];
    u8 *base;       /* 0x44: the script file, or none */
    u8 pad48[0x29];
    s8 cursor;      /* 0x71: highlighted entry */
    u8 pad72;
    s8 entry;       /* 0x73: entry being drawn */
    u8 *mark;       /* 0x74 */
    u8 bright;      /* 0x78 */
    u8 pad79[0x3F];
    u16 padHeld;    /* 0xB8 */
    u16 padPressed; /* 0xBA */
    u16 repeat;     /* 0xBC */
} MenuEntry_80056820;

/* Command 0xB7, list line, draw pass: one row of a list that shows five. Up or down on an end row
   scrolls, the two arrow marks are set again, and triangle starts the task and entry stored at
   Moji_list_exit_task and Moji_list_exit_entry. */
void Moji_cmd_list_line_draw(MenuEntry_80056820 *task) {
    extern s32 Moji_list_count;    /* number of lines in the list */
    extern u8 Moji_list_exit_task;     /* task and entry to start on cancel */
    extern u8 Moji_list_exit_entry;
    s16 before;
    s32 cancelled;

    task->draw_ptr[3] = 0xED;
    task->bright = 0;
    cancelled = 0;
    if (task->cursor == task->entry) {
        if (!(task->flags & 0xC00000)) {
            before = task->cursor;
            if (!(task->padPressed & 0x4000)) {
                if (task->padPressed & 0x1000) {
                    cancelled = 1;
                    task->padHeld = 0;
                    task->padPressed = 0;
                    Sound_call(0x83, 1, 0);
                } else if (task->padPressed & 0x10) {
                    task->cursor = task->draw_ptr[2] >> 4;
                    task->repeat = 0;
                    if ((u32)Moji_list_count >= 6 && before == task->cursor && Moji_list_top != 0) {
                        Sound_call(0x81, 1, 0);
                        Moji_list_top--;
                    }
                } else if ((*(s32 *)&task->padHeld & 0x100010) == 0x10) {
                    if (task->repeat > 0xC) {
                        task->cursor = task->draw_ptr[2] >> 4;
                        task->repeat = 0xC;
                        if ((u32)Moji_list_count >= 6 && before == task->cursor && Moji_list_top != 0) {
                            Sound_call(0x81, 1, 0);
                            Moji_list_top--;
                        }
                    } else {
                        task->repeat++;
                    }
                } else if (task->padPressed & 0x40) {
                    task->cursor = task->draw_ptr[2] & 0xF;
                    task->repeat = 0;
                    if ((u32)Moji_list_count >= 6 && before == task->cursor &&
                        Moji_list_top < (u32)Moji_list_count - 5) {
                        Sound_call(0x81, 1, 0);
                        Moji_list_top++;
                    }
                } else if ((*(s32 *)&task->padHeld & 0x400040) == 0x40) {
                    if (task->repeat > 0xC) {
                        task->cursor = task->draw_ptr[2] & 0xF;
                        task->repeat = 0xC;
                        if ((u32)Moji_list_count >= 6 && before == task->cursor &&
                            Moji_list_top < (u32)Moji_list_count - 5) {
                            Sound_call(0x81, 1, 0);
                            Moji_list_top++;
                        }
                    } else {
                        task->repeat++;
                    }
                } else if (task->padPressed & 0x80) {
                    task->cursor = task->draw_ptr[1] >> 4;
                    task->repeat = 0;
                } else if ((*(s32 *)&task->padHeld & 0x800080) == 0x80) {
                    if (task->repeat > 0xC) {
                        task->cursor = task->draw_ptr[1] >> 4;
                        task->repeat = 0xC;
                    } else {
                        task->repeat++;
                    }
                } else if (task->padPressed & 0x20) {
                    task->cursor = task->draw_ptr[1] & 0xF;
                    task->repeat = 0;
                } else if ((*(s32 *)&task->padHeld & 0x200020) == 0x20) {
                    if (task->repeat > 0xC) {
                        task->cursor = task->draw_ptr[1] & 0xF;
                        task->repeat = 0xC;
                    } else {
                        task->repeat++;
                    }
                }
            }
            task->mark = task->draw_ptr + 3;
            task->flags |= 0x800000;
            if (before != task->cursor) {
                Sound_call(0x81, 1, 0);
            }
            if ((u32)Moji_list_count >= 6) {
                Game_logo_kill(0);
                Game_logo_kill(1);
                if (!cancelled) {
                    if (Moji_list_top != 0 && Moji_list_count - 5 != Moji_list_top) {
                        Game_logo_open(0, 0x20003);
                        Game_logo_open(1, 0x20004);
                    } else if (Moji_list_top != 0) {
                        Game_logo_open(0, 0x20003);
                    } else if (Moji_list_count - 5 != Moji_list_top) {
                        Game_logo_open(0, 0x20004);
                    }
                }
            }
        }
        if (task->cursor == task->entry) {
            task->bright += 0x30;
            task->draw_ptr[3] = 0x60;
        }
    }
    if (Moji_shop_number == 0) {
        Text_arg_item = Moji_list_items[Moji_list_top + task->entry];
    } else {
        Text_arg_item = Moji_list_items[Moji_list_top + task->entry] + 0x20;
    }
    task->draw_ptr[5] = Moji_list_row_entry;
    task->bright += 0x50;
    task->entry++;
    task->draw_ptr += 3;
    if (cancelled) {
        if (task->base != 0) {
            MojiTaskExec(Moji_list_exit_task, task->base, Moji_list_exit_entry);
        } else {
            MojiTaskExec(Moji_list_exit_task, Moji_script_tbl[Moji_list_exit_entry], 0xFF);
        }
    }
}

/* Text command: fills the list with the shop's items on sale and not yet bought (or, when
   selling, bought items) and sets the two prices that rise. Up to four lines jumps to the
   script entry for that count; none jumps to entry read_ptr[2]. An item is 0x20 * shop + row. */
s32 Moji_cmd_shop_list_build(MOJI_TASK *m) {
    extern u8 Sce_flag[];
    extern u16 Moji_shop_flag_tbl[];    /* stock_flag "stock_bits" flag of each shop */
    extern u8 Moji_shop_item_count_tbl[];     /* number of items of each shop */
    extern u8 Moji_list_top_saved;
    extern s32 Moji_list_count;      /* number of lines in the list */
    u8 *stock_bits;
    u8 *owned_bits;
    u16 stock_flag;
    u8 entry;
    u8 *base;
    s32 i;
    s32 line_count;

    Moji_list_count = 0;
    Moji_list_top = Moji_list_top_saved;
    stock_flag = Moji_shop_flag_tbl[Moji_shop_number];
    stock_bits = &Sce_flag[stock_flag >> 3];
    owned_bits = &Sce_flag[(stock_flag - 0x80) >> 3];
    if (((PLAYER_WORK *)&Player_work)->life_max >= 0xA0) {
        Moji_shop_price_tbl[0x23] = Moji_shop_price_tbl[0x84];
    } else {
        Moji_shop_price_tbl[0x23] = Moji_shop_price_tbl[0x85 - (0xA0 - ((PLAYER_WORK *)&Player_work)->life_max) / 16];
    }
    if (Game_work.canteen_max >= 0x12) {
        Moji_shop_price_tbl[0x25] = Moji_shop_price_tbl[0x93];
    } else {
        Moji_shop_price_tbl[0x25] = Moji_shop_price_tbl[0x82 + Game_work.canteen_max];
    }
    for (i = 0; i < Moji_shop_item_count_tbl[Moji_shop_number]; i++) {
        if (!Sce_flag_test(0x2EE)) {
            if (!((owned_bits[i >> 3] | ~stock_bits[i >> 3]) & (0x80 >> (i & 7)))) {
                Moji_list_items[Moji_list_count] = i;
                Moji_list_count++;
            } else if (Moji_shop_number == 1) {
                if (i == 3) {
                    if (((PLAYER_WORK *)&Player_work)->life_max != 0xA0) {
                        Moji_list_items[Moji_list_count] = i;
                        Moji_list_count++;
                    }
                } else if (i == 5) {
                    if (Game_work.canteen_max != 0 && Game_work.canteen_max < 0x63) {
                        Moji_list_items[Moji_list_count] = i;
                        Moji_list_count++;
                    }
                }
            }
        } else {
            if (owned_bits[i >> 3] & stock_bits[i >> 3] & (0x80 >> (i & 7))) {
                if (Moji_shop_number == 1) {
                    Moji_list_items[Moji_list_count] = i;
                    line_count = Moji_list_count;
                    Moji_list_count = line_count + 1;
                    if (i < 0x20 || (i >= 0x24 && i < 0x38) || (i >= 0x4C && i < 0x51)) {
                        Moji_list_count = line_count; /* cannot be sold: take it off again */
                    }
                } else {
                    Moji_list_items[Moji_list_count] = i;
                    Moji_list_count++;
                }
            }
        }
    }
    if (Moji_list_count != 0) {
        if ((u32)Moji_list_count < 5) {
            entry = (m->read_ptr - Moji_list_count)[7];
            if (entry == 0xFF) {
                m->read_ptr += 7;
            } else {
                base = m->file;
                m->entry_no = entry;
                if (base != 0) {
                    m->read_ptr = m->page_start = base + ((u16 *)base)[entry];
                } else {
                    m->read_ptr = m->page_start = Moji_script_tbl[entry];
                }
                m->color = 0;
                m->page_color = 0;
                m->choice_count = 0;
            }
        } else {
            m->read_ptr += 7;
        }
    } else {
        entry = m->read_ptr[2];
        if (entry == 0xFF) {
            m->read_ptr += 7;
        } else {
            base = m->file;
            m->entry_no = entry;
            if (base != 0) {
                m->read_ptr = m->page_start = base + ((u16 *)base)[entry];
            } else {
                m->read_ptr = m->page_start = Moji_script_tbl[entry];
            }
            m->color = 0;
            m->page_color = 0;
            m->choice_count = 0;
        }
    }
    return 1;
}

/* Text command: if the answer byte of Moji_flag equals its first argument, starts the text task of
   the second argument at the entry of the third (of this script file, else of the main table). */
s32 Moji_cmd_answer_task_start(MOJI_TASK *m) {
    u8 *s = m->read_ptr;
    u8 task = s[2];
    u8 entry = s[3];
    u8 key = s[1]; /* key/answer after task/entry: init order pins key=$a0, answer=$v1 */
    u8 answer = Moji_flag[0];

    m->read_ptr = s + 4;
    if (answer == key) {
        u8 *base = m->file;
        if (base != 0) {
            MojiTaskExec((s8)task, base, entry);
        } else {
            MojiTaskExec((s8)task, Moji_script_tbl[entry], 0xFF);
        }
    }
    return 1;
}

/* Text command (step pass of the money print): keeps the player's zenny in value. */
s32 Moji_cmd_zenny(MOJI_TASK *m) {
    s32 zenny = Game_work.zennyCount;
    m->read_ptr += 1;
    m->value = zenny;
    return 1;
}

/* Draw pass of the money print: writes the zenny as digit characters into the script bytes
   that follow. */
void Moji_cmd_zenny_draw(MOJI_TASK *m) {
    m->value = Game_work.zennyCount;
    Text_number_write(0, m->value, m->draw_ptr += 1);
}

/* Text command: if the variable numbered by its first argument (table Moji_var_tbl) has the given
   value, starts a text task at the given entry. */
s32 Moji_cmd_var_task_start(MOJI_TASK *m) {
    u8 *s = m->read_ptr;
    u8 setting = s[1];
    u8 value = s[2];
    u8 task = s[3];
    u8 entry = s[4];

    m->read_ptr = s + 5;
    if (*Moji_var_tbl[setting] == value) {
        u8 *base = m->file;
        if (base != 0) {
            MojiTaskExec((s8)task, base, entry);
        } else {
            MojiTaskExec((s8)task, Moji_script_tbl[entry], 0xFF);
        }
    }
    return 1;
}

/* Text command: takes the item of the highlighted list row (plus a shop offset from the
   script) as the one being traded and notes whether the player cannot afford it (buying only). */
s32 Moji_cmd_shop_item_pick(MOJI_TASK *m) {
    Moji_shop_item = Moji_list_items[Moji_list_top + (s8)m->cursor] + m->read_ptr[1];
    if (Sce_flag_test(0x2EE) == 0 && Game_money_short_check(-Moji_shop_price_tbl[Moji_shop_item])) {
        Shop_money_short = 1;
    } else {
        Shop_money_short = 0;
    }
    m->read_ptr += 2;
    return 1;
}

void Sub_screen_rb_parts_set(void);
s32 Game_money_add(s32, s32, s32);

/* Text command: trades the chosen item. Selling (flag 0x2EE) pays a quarter of the price and clears
   the owned flag; buying takes the price, sets the flag and applies items 0x23 (Life Gauge: 0x10
   more life), 0x24 (Energy Canteen: 3 charges) and 0x25 (Extra Pack: one charge more). */
s32 Moji_cmd_shop_trade(MOJI_TASK* m) {
    if (Sce_flag_test(0x2EE)) {
        Game_money_add(Moji_shop_price_tbl[Moji_shop_item] >> 2, 0, 0);
        Sce_flag_off(Moji_shop_item | 0x500);
        Sub_screen_rb_parts_set();
    } else {
        Game_money_add(-Moji_shop_price_tbl[Moji_shop_item], 0, 0);
        if (Moji_shop_item == 0x23) {
            ((PLAYER_WORK *)&Player_work)->life = ((PLAYER_WORK *)&Player_work)->life_max += 0x10;
            Pl_life_refill(1);
        } else if (Moji_shop_item == 0x24) {
            Game_work.canteen = 3;
            Game_work.canteen_max = 3;
        } else if (Moji_shop_item == 0x25) {
            u8* p = &Game_work.canteen_max;
            Game_work.canteen = ++*p;
        }
        Sce_flag_on(Moji_shop_item | 0x500);
    }
    m->read_ptr += 1;
    return 1;
}

/* Text command: goes on at a script entry; opcode 0xD5 picks one at random from a counted
   list. Entry 0xFF means carry on after the command. */
s32 Moji_cmd_jump(MOJI_TASK* m) {
    u8 entry;
    u8* base;

    if (m->read_ptr[0] == 0xD5) {
        entry = m->read_ptr[rand() % m->read_ptr[1] + 2];
    } else {
        entry = m->read_ptr[2];
    }
    if (entry == 0xFF) {
        if (m->read_ptr[0] == 0xD5) {
            m->read_ptr += m->read_ptr[1] + 2;
        } else {
            m->read_ptr += 3;
        }
    } else {
        base = m->file;
        m->entry_no = entry;
        if (base != 0) {
            m->read_ptr = m->page_start = base + ((u16*)base)[entry];
        } else {
            m->read_ptr = m->page_start = Moji_script_tbl[entry];
        }
        m->color = 0;
        m->page_color = 0;
        m->choice_count = 0;
    }
    return 1;
}

/* Draw pass of the jump: steps over the command's bytes (length varies for the random form
   0xD5). */
void Moji_cmd_jump_draw(MOJI_TASK *m) {
    u8 *p = m->draw_ptr;
    if (p[0] == 0xD5) {
        m->draw_ptr = p + (p[1] + 2);
    } else {
        m->draw_ptr = p + 3;
    }
}

extern u16 Moji_shop1_price_tbl[];

/* Draw pass: writes the price of the item of the list row being drawn into the script text (a
   quarter of it when selling). */
s32 Moji_cmd_price_draw(MOJI_TASK* m) {
    if (Sce_flag_test(0x2EE)) {
        if (Moji_shop_number == 0) {
            Text_number_write(0, Moji_shop_price_tbl[(u8)Moji_list_items_from_1[Moji_list_top + (s8)m->choice_drawn]] >> 2,
                          m->draw_ptr + 1);
        } else {
            Text_number_write(0, Moji_shop1_price_tbl[(u8)Moji_list_items_from_1[Moji_list_top + (s8)m->choice_drawn]] >> 2,
                          m->draw_ptr + 1);
        }
    } else {
        if (Moji_shop_number == 0) {
            Text_number_write(0, Moji_shop_price_tbl[(u8)Moji_list_items_from_1[Moji_list_top + (s8)m->choice_drawn]],
                          m->draw_ptr + 1);
        } else {
            Text_number_write(0, Moji_shop1_price_tbl[(u8)Moji_list_items_from_1[Moji_list_top + (s8)m->choice_drawn]],
                          m->draw_ptr + 1);
        }
    }
    m->draw_ptr += 1;
}

extern u8 Text_arg_item;
extern u8 *Moji_item_name_tbl[];

/* Text command: calls the name string of the message's item (Text_arg_item), returning after this
   byte. */
s32 Moji_cmd_item_name_call(MOJI_TASK *m) {
    m->read_stack[m->read_depth++] = m->read_ptr + 1;
    m->read_ptr = Moji_item_name_tbl[Text_arg_item];
    return 1;
}

/* Draw pass of the item name call. */
void Moji_cmd_item_name_call_draw(MOJI_TASK *m) {
    m->draw_stack[m->draw_depth++] = m->draw_ptr + 1;
    m->draw_ptr = Moji_item_name_tbl[Text_arg_item];
}

/* Text command: branches on whether the Energy Canteen's charges (Game_work.canteen) are at its
   capacity: first entry if full, second if not. */
s32 Moji_cmd_canteen_full_branch(MOJI_TASK *m) {
    u8 entry;
    u8 *base;
    u8 *p;

    if (Game_work.canteen_max == Game_work.canteen) {
        entry = m->read_ptr[1];
    } else {
        entry = m->read_ptr[2];
    }
    if (entry == 0xFF) {
        m->read_ptr += 3;
    } else {
        m->entry_no = entry;
        base = m->file;
        if (base != 0) {
            p = base + ((u16 *)base)[entry];
        } else {
            p = Moji_script_tbl[entry];
        }
        m->page_start = p;
        m->read_ptr = p;
        m->color = 0;
        m->page_color = 0;
        m->choice_count = 0;
    }
    return 1;
}

/* Text command: branches on the price of filling the canteen (10 a charge): entry 1 if affordable,
   entry 3 if not but the karma meter is 0x80 or more and the player has any zenny (the shop then
   does it for what there is), else entry 2. */
s32 Moji_cmd_canteen_price_branch(MOJI_TASK* m) {
    u8 entry;
    u8* base;

    if (Game_money_short_check(-((Game_work.canteen_max - Game_work.canteen) * 10)) == 0) {
        entry = m->read_ptr[1];
    } else if ((s16)Game_work.karma >= 0x80 && Game_money_short_check(-1) == 0) {
        entry = m->read_ptr[3];
    } else {
        entry = m->read_ptr[2];
    }
    if (entry == 0xFF) {
        m->read_ptr += 4;
    } else {
        base = m->file;
        m->entry_no = entry;
        if (base != 0) {
            m->read_ptr = m->page_start = base + ((u16*)base)[entry];
        } else {
            m->read_ptr = m->page_start = Moji_script_tbl[entry];
        }
        m->color = 0;
        m->page_color = 0;
        m->choice_count = 0;
    }
    return 1;
}

s32 Game_money_add(s32, s32, s32);

/* Text command: fills the canteen to capacity, taking 10 zenny a missing charge (argument 0) or all
   the zenny. */
s32 Moji_cmd_canteen_pay(MOJI_TASK *m) {
    s32 v;
    s32 d; /* distinct local for the delta: reusing `v` mirrors $v0/$v1 */

    if (m->read_ptr[1] == 0) {
        d = Game_work.canteen_max - Game_work.canteen;
        Game_money_add(-(d * 10), 0, 0);
        v = Game_work.canteen_max;
    } else {
        Game_money_add(-Game_work.zennyCount, 0, 0);
        v = Game_work.canteen_max;
    }
    Game_work.canteen = v;
    m->read_ptr += 2;
    return 1;
}

/* Draw pass: writes the price of filling the canteen into the script text. */
void Moji_cmd_canteen_price_draw(MOJI_TASK *m) {
    Text_number_write(1, (Game_work.canteen_max - Game_work.canteen) * 10, m->draw_ptr += 1);
}

/* Text command: gives the message's item (sets its owned flag) and calls its name string. */
s32 Moji_cmd_item_give(MOJI_TASK *m) {
    m->read_stack[m->read_depth++] = m->read_ptr + 1;
    Sce_flag_on(Text_arg_item | 0x500);
    m->read_ptr = Moji_item_name_tbl[Text_arg_item];
    return 1;
}

/* Draw pass of the item gift: calls the same name string. */
void Moji_cmd_item_give_draw(MOJI_TASK *m) {
    m->draw_stack[m->draw_depth++] = m->draw_ptr + 1;
    m->draw_ptr = Moji_item_name_tbl[Text_arg_item];
}

/* Text command: calls the name string of the item numbered in the script. */
s32 Moji_cmd_item_name_arg_call(MOJI_TASK *m) {
    m->read_stack[m->read_depth++] = m->read_ptr + 2;
    m->read_ptr = Moji_item_name_tbl[m->read_ptr[1]];
    return 1;
}

/* Draw pass: calls the name string of the item numbered in the script. */
void Moji_cmd_item_name_arg_call_draw(MOJI_TASK *m) {
    m->draw_stack[m->draw_depth++] = m->draw_ptr + 2;
    m->draw_ptr = Moji_item_name_tbl[m->draw_ptr[1]];
}

// Game_money_add is called for effect only, but declaring it s32 (its real
// return type) keeps $v0 reserved across the call so read_ptr lands in $v1
// and the `return 1` fills the load-delay slot — matches the original.
s32 Game_money_add(s32, s32, s32);

/* Text command: pays the player the message's amount (Text_arg_money). */
s32 Moji_cmd_amount_receive(MOJI_TASK *m) {
    Game_money_add(Text_arg_money, 0, 0);
    m->read_ptr += 1;
    return 1;
}

/* Text command: takes the message's amount (Text_arg_money) from the player. */
s32 Moji_cmd_amount_pay(MOJI_TASK *m) {
    Game_money_add(-Text_arg_money, 0, 0);
    m->read_ptr += 1;
    return 1;
}

/* Draw pass: writes the message's amount into the script text. */
s32 Moji_cmd_amount_draw(MOJI_TASK *m) {
    return Text_number_write(1, Text_arg_money, m->draw_ptr += 1);
}

/* Text command: lists which of the eight places have their flag (0x318 to 0x31F) set, ends the list
   with 8 and branches to the entry chosen by how many there are (0xFF: carry on). Used by the
   support car's menu of places to go. */
s32 Moji_cmd_place_list_branch(MOJI_TASK *m) {
    u32 i;
    s32 count;
    s32 mask;
    u8 *out;
    u8 *flag_byte;
    u8 entry;

    flag_byte = &Sce_flag_place_bits;
    count = 0;
    for (i = 0, mask = 0x80, out = Moji_list_items; i < 8; i++) {
        if (*flag_byte & (mask >> i)) {
            *out++ = i;
            count++;
        }
    }
    Moji_list_items[count] = 8;

    entry = m->read_ptr[count];
    if (entry == 0xFF) {
        m->read_ptr += 9;
    } else {
        m->entry_no = entry;
        if (m->file != 0) {
            m->read_ptr = m->page_start = m->file + *(u16 *)(m->file + entry * 2);
        } else {
            m->read_ptr = m->page_start = Moji_script_tbl[entry];
        }
        m->color = 0;
        m->page_color = 0;
        m->choice_count = 0;
    }
    return 1;
}

/* Text command: calls the place name (table Moji_place_name_tbl) of the list row numbered in the script. */
s32 Moji_cmd_place_name_call(MOJI_TASK *m) {
    m->read_stack[m->read_depth++] = m->read_ptr + 2;
    m->read_ptr = Moji_place_name_tbl[Moji_list_items[m->read_ptr[1]]];
    return 1;
}

/* Draw pass of the place name call. */
void Moji_cmd_place_name_call_draw(MOJI_TASK *m) {
    m->draw_stack[m->draw_depth++] = m->draw_ptr + 2;
    m->draw_ptr = Moji_place_name_tbl[Moji_list_items[m->draw_ptr[1]]];
}

extern u8 Moji_list_items[];

/* Text command: replaces the answer (a list row, low byte of Moji_flag) by the item that
   Moji_list_items holds for that row. */
s32 Moji_cmd_answer_to_item(MOJI_TASK *m) {
    u32 f = *(u32*)Moji_flag;
    u32 hi = f & ~0xFF;
    *(u32*)Moji_flag = hi;
    *(u32*)Moji_flag = hi | Moji_list_items[f & 0xFF];
    m->read_ptr += 1;
    return 1;
}

/* Text command: copies the three characters of the name in saved record Text_arg_index into the script
   text after it (the scripts ask whether the name is right). */
s32 Moji_cmd_saved_name_put(MOJI_TASK *m) {
    u32 i; /* sltiu in the original */

    for (i = 0; i < 3; i++) {
        /* the cast keeps &race_best (GW+0x84) as the materialized base with
           name's +4 in the lhu offset; direct .race_best[..].name[i] folds the
           +4 into the symbol addend (different bytes) */
        m->read_ptr[i + 1] = ((GW84_ENTRY *)&Game_work.race_best)[Text_arg_index].name[i];
    }
    m->read_ptr += 1;
    return 1;
}

extern u8 Game_clear_time_text[];
extern s32 Text_arg_time;
extern s32 Text_arg_count;
void Text_time_write(s32, u8*);
void Text_number2_write(s32, u8*);

/* Draw pass: writes a value into the script text; argument 0 a time (minutes, seconds, fraction), 1
   a record's time, 2 a record as a two-digit number, 3 another two-digit number, 4 the fixed
   characters 00:00:00. */
void Moji_cmd_value_draw(MOJI_TASK* m) {
    s32 kind = m->draw_ptr[1];

    if (kind == 0) {
        Text_time_write(Text_arg_time, m->draw_ptr + 3);
    } else if (kind == 1) {
        Text_time_write(*(s32*)&Game_work.race_best[m->draw_ptr[2]], m->draw_ptr + 3);
    } else if (kind == 2) {
        Text_number2_write(*(s32*)&Game_work.race_best[m->draw_ptr[2]], m->draw_ptr + 8);
        m->draw_ptr[3] = 0xC6;
        m->draw_ptr[4] = 0xC6;
        m->draw_ptr[5] = 0xC6;
        m->draw_ptr[6] = 0xC6;
        m->draw_ptr[7] = 0xC6;
    } else if (kind == 3) {
        Text_number2_write(Text_arg_count, m->draw_ptr + 8);
        m->draw_ptr[3] = 0xC6;
        m->draw_ptr[4] = 0xC6;
        m->draw_ptr[5] = 0xC6;
        m->draw_ptr[6] = 0xC6;
        m->draw_ptr[7] = 0xC6;
    } else if (kind == 4) {
        m->draw_ptr[3] = Game_clear_time_text[0];
        m->draw_ptr[4] = Game_clear_time_text[1];
        m->draw_ptr[5] = Game_clear_time_text[2];
        m->draw_ptr[6] = Game_clear_time_text[3];
        m->draw_ptr[7] = Game_clear_time_text[4];
        m->draw_ptr[8] = Game_clear_time_text[5];
        m->draw_ptr[9] = Game_clear_time_text[6];
        m->draw_ptr[10] = Game_clear_time_text[7];
    }
    m->draw_ptr += 3;
}

typedef struct {
    u32 flags;      /* 0x00 */
    u8 pad04[0x68];
    u8* read_ptr;    /* 0x6C */
    u8 pad70;
    s8 cursor;      /* 0x71 */
    s8 length;      /* 0x72 */
    s8 blink;       /* 0x73 */
    u8 pad74[0x12];
    s16 choice;     /* 0x86 */
    u8 pad88[0x30];
    u16 padHeld;    /* 0xB8 */
    u16 padPressed; /* 0xBA */
    u16 repeat;     /* 0xBC */
} NameEntry_80057FF8;

extern u8 Moji_name_blink_color;
extern s8 Moji_name_blink_step;

/* Text command: the player enters a name of a few characters (0x25 to choose from) with the pad,
   for a record; confirming the last one stores the name in Game_work's saved record Text_arg_index.
   Returns 1 when done. */
u16 Moji_cmd_name_entry(NameEntry_80057FF8* m) {
    extern u8 Name_entry_glyph_tbl[];
    u16 i;
    u16 done;
    u8 cursor;
    s32 cursorSign;
    s32 pad;
    GW84_ENTRY* entry;

    if (!(m->flags & 0x1000000)) {
        m->flags |= 0x1000000;
        m->repeat = 0;
        m->choice = 0;
        m->length = m->read_ptr[1];
        m->cursor = m->blink = 0;
        Moji_name_blink_color = 0x60;
        Moji_name_blink_step = 2;
        for (i = 0; i < m->length; i++) {
            (m->read_ptr - (m->length - i) * 3)[2] = Name_entry_glyph_tbl[0];
        }
    }
    done = 0;
    m->flags |= 0x10000000;
    cursor = m->cursor;
    cursorSign = cursor << 24;
    pad = *(s32*)&m->padHeld;
    if (pad & 0x40200000) {
        m->cursor = cursor + 1;
        if (m->cursor >= m->length) {
            m->flags &= ~0x1000000;
            entry = &((GW84_ENTRY*)&Game_work.race_best)[Text_arg_index];
            for (i = 0; i < m->length; i++) {
                entry->name[i] =
                    (m->read_ptr - (m->length - i) * 3)[2];
            }
            done = 1;
        } else {
            for (i = 0; i < 0x25; i++) {
                if ((m->read_ptr - (m->length - m->cursor) * 3)[2] == Name_entry_glyph_tbl[i]) {
                    break;
                }
            }
            m->choice = i;
        }
        Sound_call(0x82, 1, 0);
    } else if (pad & 0x10800000) {
        if (cursorSign != 0) {
            m->cursor = cursor - 1;
        }
        Sound_call(0x83, 1, 0);
        for (i = 0; i < 0x25; i++) {
            if ((m->read_ptr - (m->length - m->cursor) * 3)[2] == Name_entry_glyph_tbl[i]) {
                break;
            }
        }
        m->choice = i;
    } else {
        if (m->padPressed & 0x10) {
            m->repeat = 0;
            m->choice++;
            Sound_call(0x81, 1, 0);
        } else if ((pad & 0x100010) == 0x10) {
            if (m->repeat > 0xC) {
                m->repeat = 0xC;
                m->choice++;
                Sound_call(0x81, 1, 0);
            } else {
                m->repeat++;
            }
        } else if (m->padPressed & 0x40) {
            m->repeat = 0;
            m->choice--;
            Sound_call(0x81, 1, 0);
        } else if ((pad & 0x400040) == 0x40) {
            if (m->repeat > 0xC) {
                m->repeat = 0xC;
                m->choice--;
                Sound_call(0x81, 1, 0);
            } else {
                m->repeat++;
            }
        }
    }
    if (m->choice > 0x24) {
        m->choice = 0;
    }
    if (m->choice < 0) {
        m->choice = 0x24;
    }
    if (done == 0) {
        for (i = 0; i < m->length; i++) {
            (m->read_ptr - (m->length - i) * 3)[1] = 0x50;
        }
        (m->read_ptr - (m->length - m->cursor) * 3)[2] = Name_entry_glyph_tbl[m->choice];
        (m->read_ptr - (m->length - m->cursor) * 3)[1] = Moji_name_blink_color;
        Moji_name_blink_color += Moji_name_blink_step;
        if (Moji_name_blink_color == 0x90 || Moji_name_blink_color == 0x60) {
            Moji_name_blink_step = -Moji_name_blink_step;
        }
    } else {
        for (i = 0; i < m->length; i++) {
            (m->read_ptr - (m->length - i) * 3)[1] = 0x80;
        }
        m->read_ptr += 2;
    }
    m->flags |= 0x800000;
    return done;
}

extern u16 Weapon_enhance_price_tbl[][5][4];
extern u8 Moji_count_glyph_tbl[];
extern u8 Moji_upgrade_level_text[];
extern u8 Moji_upgrade_level_digit;
extern u8 Moji_upgrade_max_text[];
extern u8 Moji_upgrade_none_text[];

/* Text command (weapon upgrade menu): writes into the text the 8-character label for one stat of
   the menu's weapon: its level counted from 1, maxed, or no upgrades. Menu entry 0 is weapon 0,
   entry n is weapon n + 1. */
s32 Moji_cmd_upgrade_label_put(MOJI_TASK* m) {
    u8 slot = m->read_ptr[1];
    u16* row = Weapon_enhance_price_tbl[Text_arg_index][slot];
    s8* sel;
    u8* str;
    s32 i;

    if (Text_arg_index != 0) {
        sel = &((s8(*)[8])((u8*)&Player_work + 0x4FC))[Text_arg_index][slot];
    } else {
        sel = (s8*)((u8*)&Player_work + 0x4F4 + slot);
    }
    if (row[0] == 0) {
        str = Moji_upgrade_none_text;
    } else if (row[*sel] == 0) {
        str = Moji_upgrade_max_text;
    } else {
        Moji_upgrade_level_digit = Moji_count_glyph_tbl[*sel];
        str = Moji_upgrade_level_text;
    }
    for (i = 0; i < 8; i++) {
        m->read_ptr[i + 2] = str[i];
    }
    m->read_ptr += 2;
    return 1;
}

/* Text command: like the upgrade label, but calls one of three sub-strings (stat has no
   upgrades, is maxed, can be raised) and sets Moji_flag bit 0x20000 only when it can. */
s32 Moji_cmd_upgrade_call(MOJI_TASK* m) {
    u8 slot;
    u16* row;
    s8* sel;
    u8 entry;
    u8* base;

    m->read_stack[m->read_depth++] = m->read_ptr + 5;
    slot = m->read_ptr[1];
    row = Weapon_enhance_price_tbl[Text_arg_index][slot];
    if (Text_arg_index != 0) {
        sel = &((s8(*)[8])((u8*)&Player_work + 0x4FC))[Text_arg_index][slot];
    } else {
        sel = (s8*)((u8*)&Player_work + 0x4F4 + slot);
    }
    if (row[0] == 0) {
        entry = m->read_ptr[2];
        *(u32*)Moji_flag &= ~0x20000;
    } else if (row[*sel] == 0) {
        entry = m->read_ptr[3];
        *(u32*)Moji_flag &= ~0x20000;
    } else {
        entry = m->read_ptr[4];
        *(u32*)Moji_flag |= 0x20000;
    }
    base = m->file;
    m->entry_no = entry;
    m->read_ptr = base + ((u16*)base)[entry];
    return 1;
}

/* Draw pass of the sub-string call: calls the entry the step pass left in xC2. */
void Moji_cmd_upgrade_call_draw(MOJI_TASK *m) {
    u8 *base;
    m->draw_stack[m->draw_depth++] = m->draw_ptr + 5;
    base = m->file;
    m->draw_ptr = base + *(u16*)(base + m->entry_no * 2);
}

/* Text command 0xD7: step pass of one menu entry: counts it, locks the pad off the entries until
   the wait command, and clears this task's cursor-moved bit. */
s32 Moji_cmd_menu_choice(MOJI_TASK *m) {
    u32 f = m->flags | 0x400800; /* f-before-n order pins the lui pair order */
    s32 n = m - Moji_work;
    u8 c = m->choice_count + 1;
    u8 *s = m->read_ptr + 5;

    m->key_repeat = 0;
    m->flags = f;
    m->choice_count = c;
    m->read_ptr = s;
    Moji_flag3 &= ~(0x20000 << n);
    return 1;
}

typedef struct {
    u32 flags;      /* 0x00 */
    u8 pad04[0x10];
    u8 *draw_ptr;     /* 0x14 */
    u8 pad18[0x59];
    s8 cursor;      /* 0x71: highlighted entry */
    u8 pad72;
    s8 entry;       /* 0x73: entry being drawn */
    u8* mark;       /* 0x74 */
    u8 bright;      /* 0x78 */
    u8 pad79[0x3F];
    u16 padHeld;    /* 0xB8 */
    u16 padPressed; /* 0xBA */
    u16 repeat;     /* 0xBC */
} MenuEntry_800587F8;

/* Draw pass of a menu entry: on the highlighted one the pad moves the cursor to the neighbour
   named in the script (up, down, left, right); byte 5 becomes the cursor mark (0x60) or a
   space (0xED). Ignores the pad while task 0 runs. */
void Moji_cmd_menu_choice_draw(MenuEntry_800587F8* m) {
    s16 before;

    m->draw_ptr[5] = 0xED;
    m->bright = 0;
    if (m->cursor == m->entry && !(m->flags & 0xC00000)) {
        Moji_flag3 &= ~(0x20000 << ((MOJI_TASK*)m - Moji_work));
        before = m->cursor;
        if (!(Moji_work[0].flags & 0x80000000) && !(m->padPressed & 0x4000)) {
            if (m->padPressed & 0x10) {
                m->cursor = m->draw_ptr[1];
                m->repeat = 0;
            } else if ((*(s32*)&m->padHeld & 0x100010) == 0x10) {
                if (m->repeat > 0xC) {
                    m->cursor = m->draw_ptr[1];
                    m->repeat = 0xC;
                } else {
                    m->repeat++;
                }
            } else if (m->padPressed & 0x40) {
                m->cursor = m->draw_ptr[2];
                m->repeat = 0;
            } else if ((*(s32*)&m->padHeld & 0x400040) == 0x40) {
                if (m->repeat > 0xC) {
                    m->cursor = m->draw_ptr[2];
                    m->repeat = 0xC;
                } else {
                    m->repeat++;
                }
            } else if (m->padPressed & 0x80) {
                m->cursor = m->draw_ptr[3];
                m->repeat = 0;
            } else if ((*(s32*)&m->padHeld & 0x800080) == 0x80) {
                if (m->repeat > 0xC) {
                    m->cursor = m->draw_ptr[3];
                    m->repeat = 0xC;
                } else {
                    m->repeat++;
                }
            } else if (m->padPressed & 0x20) {
                m->cursor = m->draw_ptr[4];
                m->repeat = 0;
            } else if ((*(s32*)&m->padHeld & 0x200020) == 0x20) {
                if (m->repeat > 0xC) {
                    m->cursor = m->draw_ptr[4];
                    m->repeat = 0xC;
                } else {
                    m->repeat++;
                }
            }
        }
        if (!(*(u32*)Moji_flag & 0x20000)) {
            m->draw_ptr[5] = 0x60;
        } else {
            m->draw_ptr[5] = 0xED;
        }
        m->bright += 0x30;
        m->mark = m->draw_ptr + 5;
        m->flags |= 0x800000;
        if (before != m->cursor) {
            Sound_call(0x81, 1, 0);
            Moji_flag3 |= 0x20000 << ((MOJI_TASK*)m - Moji_work);
        }
    }
    m->bright += 0x50;
    m->entry++;
    m->draw_ptr += 5;
}

/* Text command 0xD9: waits for confirm or cancel in a menu and leaves the answer in Moji_flag
   (0x40000000 and the cursor, or 0x20000000 and the last entry). It never moves on: the menu's
   owner reads the answer. Hides the cursor mark while task 0 runs. */
s32 Moji_cmd_menu_choice_wait(MOJI_TASK* m) {
    s16 wait;

    if (!(m->flags & 0x1000000)) {
        m->flags |= 0x1000000;
        m->flags &= ~0x8000;
        m->timer = 5;
    }
    m->flags &= ~0x400000;
    if (*(u32*)Moji_flag & 0x8000000) {
        *(u32*)Moji_flag |= 0x20000;
    } else {
        *(u32*)Moji_flag &= ~0x20000;
    }
    wait = m->timer;
    if (wait <= 0) {
        if (m->pad_pressed & 0x4000) {
            *(s32*)Moji_flag &= ~0xFF;
            *(s32*)Moji_flag |= 0x40000000 | m->cursor;
        } else if (m->pad_pressed & 0x1000) {
            *(u32*)Moji_flag &= ~0xFF;
            *(u32*)Moji_flag |= 0x20000000 | ((m->choice_count - 1) & 0xFF);
        }
    } else {
        m->timer = wait - 1;
    }
    m->bright = 0x80;
    return 0;
}

/* Text command: sets the task's drawing layer (x3D). */
s32 Moji_cmd_layer_set(MOJI_TASK *m) {
    m->ot_index = m->read_ptr[1];
    m->read_ptr += 2;
    return 1;
}

/* Text command: calls the weapon's name if its owned flag (0x4C0 + weapon, given in the script) is
   set, else an empty string. Flags index Moji_weapon_name_tbl directly, so the names start at row 0x4C0. */
s32 Moji_cmd_weapon_name_call(MOJI_TASK *m) {
    u16 sp = m->read_depth;
    m->read_depth = sp + 1;
    m->read_stack[sp] = m->read_ptr + 3;
    if (Sce_flag_test((u16)Moji_read_u16(m->read_ptr + 1))) {
        m->read_ptr = Moji_weapon_name_tbl[(u16)Moji_read_u16(m->read_ptr + 1)];
    } else {
        m->read_ptr = Moji_empty_name;
    }
    return 1;
}

/* Draw pass of the weapon name call. */
void Moji_cmd_weapon_name_call_draw(MOJI_TASK *m) {
    m->draw_stack[m->draw_depth++] = m->draw_ptr + 3;
    if (Sce_flag_test((u16)Moji_read_u16(m->draw_ptr + 1))) {
        m->draw_ptr = Moji_weapon_name_tbl[(u16)Moji_read_u16(m->draw_ptr + 1)];
    } else {
        m->draw_ptr = Moji_empty_name;
    }
}

/* Draw pass: sets the writing position (x10, x12) from two numbers in the script. */
void Moji_cmd_pos_set_draw(MOJI_TASK *m) {
    m->pen_x = Moji_read_u16(m->draw_ptr + 1);
    m->pen_y = Moji_read_u16(m->draw_ptr + 3);
    m->draw_ptr += 5;
}

extern u8 Moji_list_items_last;
extern u8 Moji_list_top;

/* Text command: empties the list (0x80 bytes of 0xFF) and scrolls it to the top. */
s32 Moji_cmd_list_clear(MOJI_TASK *m) {
    u8 c;
    s32 i;
    u8 *p;

    c = 0xFF;
    i = 0x7F;
    p = &Moji_list_items_last;
    Moji_list_top = 0;
    m->read_ptr += 1;
    for (; i >= 0; i--) { *p-- = c; }
    return 1;
}

extern s32 Moji_list_count;
extern u8 Sce_flag_held_bits[];

/* Draw pass of the same opcode: rebuilds the list from the flags 0x540 to 0x57F that are set. */
void Moji_cmd_list_held_build_draw(MOJI_TASK *m) {
    s32 i;
    u8 *t = Sce_flag_held_bits;

    Moji_list_count = 0;
    for (i = 0; i < 0x40; i++) {
        if (t[i >> 3] & (0x80 >> (i & 7))) {
            Moji_list_items[Moji_list_count] = i;
            Moji_list_count++;
        }
    }
    for (i = Moji_list_count; i < 0x80; i++) {
        Moji_list_items[i] = 0xFF;
    }
    m->draw_ptr += 1;
}

extern u8 Moji_list_marked_row;

/* Text command: step pass of one entry of a scrolling list: counts it, locks the pad off the
   entries until the wait command and drops any marked row. */
s32 Moji_cmd_list_choice(MOJI_TASK *m) {
    u32 f = m->flags | 0x402800; /* f-before-n order pins the lui pair order */
    s32 n = m - Moji_work;
    u8 c = m->choice_count + 1;
    u8 *s = m->read_ptr + 5;

    m->key_repeat = 0;
    m->flags = f;
    m->choice_count = c;
    m->read_ptr = s;
    Moji_list_marked_row = 0xFF;
    Moji_flag3 &= ~(0x20000 << n);
    return 1;
}

typedef struct {
    u32 flags;      /* 0x00 */
    u8 pad04[0x10];
    u8 *draw_ptr;     /* 0x14 */
    u8 pad18[0x59];
    s8 cursor;      /* 0x71: highlighted entry */
    u8 pad72;
    s8 entry;       /* 0x73: entry being drawn */
    u8* mark;       /* 0x74 */
    u8 bright;      /* 0x78 */
    u8 pad79[0x3F];
    u16 padHeld;    /* 0xB8 */
    u16 padPressed; /* 0xBA */
    u16 repeat;     /* 0xBC */
} MenuEntry_80058F18;

/* Draw pass of a scrolling list entry: blinks the marked row; on the highlighted one the pad moves
   the cursor, and pushing past an edge scrolls by two items, one line of two columns (up to
   Text_arg_index). */
void Moji_cmd_list_choice_draw(MenuEntry_80058F18* m) {
    s16 before;
    s32 mask;

    if (Moji_list_marked_row == m->entry + Moji_list_top && (Moji_frame_count & 1)) {
        m->draw_ptr[5] = 0x60;
        m->bright = 0x10;
    } else {
        m->draw_ptr[5] = 0xED;
        m->bright = 0;
    }
    if (m->cursor == m->entry && !(m->flags & 0xC00000)) {
        mask = 0x20000 << ((MOJI_TASK*)m - Moji_work);
        Moji_flag3 &= ~mask;
        before = m->cursor;
        if (!(m->padPressed & 0x4000)) {
            if (m->padPressed & 0x10) {
                m->cursor = m->draw_ptr[1];
                m->repeat = 0;
                if (before == m->cursor && Moji_list_top != 0) {
                    Moji_flag3 |= mask;
                    Sound_call(0x81, 1, 0);
                    Moji_list_top -= 2;
                }
            } else if ((*(s32*)&m->padHeld & 0x100010) == 0x10) {
                if (m->repeat > 0xC) {
                    m->cursor = m->draw_ptr[1];
                    m->repeat = 0xC;
                    if (before == m->cursor && Moji_list_top != 0) {
                        Moji_flag3 |= mask;
                        Sound_call(0x81, 1, 0);
                        Moji_list_top -= 2;
                    }
                } else {
                    m->repeat++;
                }
            } else if (m->padPressed & 0x40) {
                m->cursor = m->draw_ptr[2];
                m->repeat = 0;
                if (before == m->cursor && Moji_list_top < Text_arg_index) {
                    Moji_flag3 |= mask;
                    Sound_call(0x81, 1, 0);
                    Moji_list_top += 2;
                }
            } else if ((*(s32*)&m->padHeld & 0x400040) == 0x40) {
                if (m->repeat > 0xC) {
                    m->cursor = m->draw_ptr[2];
                    m->repeat = 0xC;
                    if (before == m->cursor && Moji_list_top < Text_arg_index) {
                        Moji_flag3 |= mask;
                        Sound_call(0x81, 1, 0);
                        Moji_list_top += 2;
                    }
                } else {
                    m->repeat++;
                }
            } else if (m->padPressed & 0x80) {
                m->cursor = m->draw_ptr[3];
                m->repeat = 0;
            } else if ((*(s32*)&m->padHeld & 0x800080) == 0x80) {
                if (m->repeat > 0xC) {
                    m->cursor = m->draw_ptr[3];
                    m->repeat = 0xC;
                } else {
                    m->repeat++;
                }
            } else if (m->padPressed & 0x20) {
                m->cursor = m->draw_ptr[4];
                m->repeat = 0;
            } else if ((*(s32*)&m->padHeld & 0x200020) == 0x20) {
                if (m->repeat > 0xC) {
                    m->cursor = m->draw_ptr[4];
                    m->repeat = 0xC;
                } else {
                    m->repeat++;
                }
            }
        }
        m->draw_ptr[5] = 0x60;
        m->bright = 0x30;
        m->mark = m->draw_ptr + 5;
        m->flags |= 0x800000;
        if (before != m->cursor) {
            Sound_call(0x81, 1, 0);
            Moji_flag3 |= 0x20000 << ((MOJI_TASK*)m - Moji_work);
        }
    }
    m->bright += 0x50;
    m->entry++;
    m->draw_ptr += 5;
}

/* Text command: waits for a confirm on a list of held items and answers with the entry number
   plus 0x40 (0xFF for an empty row); meanwhile Moji_flag3 holds the item under the cursor and
   arrows are shown. */
s32 Moji_cmd_list_choice_wait(MOJI_TASK* m) {
    s16 wait;
    u8 entry;

    if (!(m->flags & 0x1000000)) {
        m->flags |= 0x1000000;
        m->flags &= ~0x8000;
        m->timer = 5;
    }
    m->flags &= ~0x400000;
    wait = m->timer;
    if (wait <= 0) {
        Game_logo_kill(0);
        Game_logo_kill(1);
        if (m->pad_pressed & 0x4000) {
            *(u32*)Moji_flag &= ~0xFF;
            entry = Moji_list_items[Moji_list_top + (s8)m->cursor];
            if (entry != 0xFF) {
                *(u32*)Moji_flag |= 0x40000000 | ((entry + 0x40) & 0xFF);
            } else {
                *(u32*)Moji_flag |= 0x400000FF;
            }
        } else {
            if (Moji_list_top != 0 && Moji_list_top < Text_arg_index) {
                Game_logo_open(0, 0x2001A);
                Game_logo_open(1, 0x2001B);
            } else if (Moji_list_top != 0) {
                Game_logo_open(0, 0x2001A);
            } else if (Moji_list_top < Text_arg_index) {
                Game_logo_open(0, 0x2001B);
            }
        }
    } else {
        m->timer = wait - 1;
    }
    entry = Moji_list_items[Moji_list_top + (s8)m->cursor];
    if (entry != 0xFF) {
        Moji_flag3 = (entry + 0x40) & 0xFF;
    } else {
        Moji_flag3 = entry;
    }
    m->bright = 0x80;
    return 0;
}

/* Text command: calls the name string (table Moji_row_name_tbl) of the list row given by x72. */
s32 Moji_cmd_row_name_call(MOJI_TASK *m) {
    m->read_stack[m->read_depth++] = m->read_ptr + 1;
    m->read_ptr = Moji_row_name_tbl[Moji_list_items_from_1[Moji_list_top + m->choice_count]];
    return 1;
}

/* Draw pass: calls the name string of the list row being drawn (x73). */
void Moji_cmd_row_name_call_draw(MOJI_TASK *m) {
    m->draw_stack[m->draw_depth++] = m->draw_ptr + 1;
    m->draw_ptr = Moji_row_name_tbl[Moji_list_items_from_1[Moji_list_top + m->choice_drawn]];
}

extern u8 *Moji_part_name_tbl[];

/* Text command: calls the name string of a part: of list row n (parts list) or of equipped slot n.
   For a slot it also sets the byte before the command, the argument of a colour command (0x89), to
   3 on the chosen slot and 0 on the others. */
s32 Moji_cmd_part_name_call(MOJI_TASK *m) {
    s32 part;

    m->read_stack[m->read_depth++] = m->read_ptr + 3;
    if (m->read_ptr[1] != 0) {
        part = (s8)Player_work.remap454[m->read_ptr[2] + Moji_list_top];
    } else {
        m->read_ptr[-1] = 0;
        if (*(u32 *)Moji_flag & 0x20000) {
            if (m->read_ptr[2] == (s8)m->cursor) {
                m->read_ptr[-1] = 3;
            }
        }
        part = (s8)Player_work.remap450[m->read_ptr[2]];
    }
    m->read_ptr = Moji_part_name_tbl[part];
    return 1;
}

/* Draw pass of the part name call. Its colour test reads script[3], the command after it, where the
   step pass reads read_ptr[2], so it puts the chosen slot's colour back to 0 (a fault of the
   original: the colour lasts one frame). */
void Moji_cmd_part_name_call_draw(MOJI_TASK *m) {
    s32 part;

    m->draw_stack[m->draw_depth++] = m->draw_ptr + 3;
    if (m->draw_ptr[1] != 0) {
        part = (s8)Player_work.remap454[m->draw_ptr[2] + Moji_list_top];
    } else {
        m->draw_ptr[-1] = 0;
        if (*(u32 *)Moji_flag & 0x20000) {
            if (m->draw_ptr[3] == (s8)m->cursor) {
                m->draw_ptr[-1] = 3;
            }
        }
        part = (s8)Player_work.remap450[m->draw_ptr[2]];
    }
    m->draw_ptr = Moji_part_name_tbl[part];
}

/* Text command: waits in the equipped-parts menu; publishes the two parts under the cursors in
   Moji_flag3; confirm or cancel starts the text task named in the script. */
s32 Moji_cmd_part_slot_wait(MOJI_TASK* m) {
    s16 wait;

    if (!(m->flags & 0x1000000)) {
        m->flags |= 0x1000000;
        m->flags &= ~0x8000;
        m->timer = 5;
        m->cursor = m->saved_cursor[0];
    }
    m->bright = 0x80;
    m->flags &= ~0x400000;
    Moji_flag3 = Player_work.remap450[(s8)Moji_work[1].cursor];
    Moji_flag3 = Moji_flag3 |
                 (Player_work.remap454[Moji_list_top + Moji_work[2].saved_cursor[0]] << 8) | 0x10000;
    wait = m->timer;
    if (wait <= 0) {
        if (*(u32*)&m->pad_held & 0x10080000) {
            Sound_call(0x83, 1, 0);
            m->flags &= ~0x1000000;
            m->saved_cursor[0] = m->cursor;
            MojiTaskExec(m->read_ptr[3], m->file, m->read_ptr[4]);
            return 0;
        }
        if (m->pad_pressed & 0x4000) {
            Sound_call(0x82, 1, 0);
            m->flags &= ~0x1000000;
            MojiTaskExec(m->read_ptr[1], m->file, m->read_ptr[2]);
            *(u32*)Moji_flag |= 0x28000;
            m->saved_cursor[0] = m->cursor;
        }
    } else {
        m->timer = wait - 1;
    }
    return 0;
}

extern u8 Sub_screen_parts_slot;

/* Text command: waits in the parts list; confirm swaps the row's part with the equipped slot
   chosen before (cursor of task 1), cancel goes back; both restart the two menu tasks. */
s32 Moji_cmd_part_equip_wait(MOJI_TASK* m) {
    s16 wait;
    u8* slot;
    u8 part;
    u8* base;
    u8 first;
    u8 second;

    if (!(m->flags & 0x1000000)) {
        m->flags |= 0x1000000;
        m->flags &= ~0x8000;
        m->timer = 5;
        m->cursor = m->saved_cursor[0];
    }
    m->flags &= ~0x400000;
    Moji_flag3 = Player_work.remap450[(s8)Moji_work[1].cursor];
    Moji_flag3 = Moji_flag3 |
                 (Player_work.remap454[Moji_list_top + (s8)Moji_work[2].cursor] << 8);
    wait = m->timer;
    if (wait <= 0) {
        Game_logo_kill(0);
        Game_logo_kill(1);
        if (*(u32*)&m->pad_held & 0x10080000) {
            Sound_call(0x83, 1, 0);
            base = m->file;
            m->saved_cursor[0] = m->cursor;
            m->flags &= ~0x1000000;
            *(u32*)Moji_flag &= 0xFFFD7FFF;
            second = m->read_ptr[4];
            first = m->read_ptr[3];
            m->entry_no = second;
            MojiTaskExec(m->read_ptr[1], base, m->read_ptr[2]);
            MojiTaskExec(first, base, second);
        } else if (m->pad_pressed & 0x4000) {
            Sound_call(0x82, 1, 0);
            slot = &Player_work.remap454[(s8)m->cursor + Moji_list_top];
            part = *slot;
            *slot = Player_work.remap450[Sub_screen_parts_slot];
            Player_work.remap450[Sub_screen_parts_slot] = part;
            Sub_screen_rb_parts_set();
            base = m->file;
            m->saved_cursor[0] = m->cursor;
            m->flags &= ~0x1000000;
            *(u32*)Moji_flag &= 0xFFFD7FFF;
            second = m->read_ptr[4];
            first = m->read_ptr[3];
            m->entry_no = second;
            MojiTaskExec(m->read_ptr[1], base, m->read_ptr[2]);
            MojiTaskExec(first, base, second);
        } else {
            if (Moji_list_top != 0 && Moji_list_top < Text_arg_index) {
                Game_logo_open(0, 0x20018);
                Game_logo_open(1, 0x20019);
            } else if (Moji_list_top != 0) {
                Game_logo_open(0, 0x20018);
            } else if (Moji_list_top < Text_arg_index) {
                Game_logo_open(0, 0x20019);
            }
        }
    } else {
        m->timer = wait - 1;
    }
    return 0;
}

/* Text command: lists the six payments not yet complete (City Hall, Bank, Police, Library and two
   kinds of housing; end mark 6) and goes to the script entry for how many there are. */
s32 Moji_cmd_unpaid_list_branch(MOJI_TASK* m) {
    s32 n = 0;
    u8 entry;
    u8* base;

    if (Sce_flag_test(0x23D) && Game_work.repair_paid[0] != 500) {
        Moji_list_items[n++] = 0;
    }
    if (Sce_flag_test(0x23E) && Game_work.repair_paid[1] != 200) {
        Moji_list_items[n++] = 1;
    }
    if (Sce_flag_test(0x23F) && Game_work.repair_paid[2] != 250) {
        Moji_list_items[n++] = 2;
    }
    if (Sce_flag_test(0x240) && Game_work.repair_paid[3] != 200) {
        Moji_list_items[n++] = 3;
    }
    if (Game_work.ruined_count[0] * 150 != Game_work.repair_pool[0]) {
        Moji_list_items[n++] = 5;
    }
    if (Game_work.ruined_count[1] * 180 != Game_work.repair_pool[1]) {
        Moji_list_items[n++] = 4;
    }
    Moji_list_items[n] = 6;
    entry = m->read_ptr[1] + 6;
    entry -= n;
    m->entry_no = entry;
    base = m->file;
    m->read_ptr = m->page_start = base + ((u16*)base)[entry];
    m->color = 0;
    m->page_color = 0;
    m->choice_count = 0;
    return 1;
}

extern s32 Moji_payment_cost_tbl[];

/* Text command: writes what is still owed for one listed payment into the text and calls the name
   of what it is for (table Moji_payment_name_tbl). */
s32 Moji_cmd_unpaid_name_call(MOJI_TASK* m) {
    s32 slot = m->read_ptr[1];
    u32 item = Moji_list_items[slot];
    s32 cost = Moji_payment_cost_tbl[item];

    if (item < 4) {
        Text_number_write(0, cost - Game_work.repair_paid[item], m->read_ptr + 7);
    } else {
        Text_number_write(0, *((u8*)&Game_work + 0x6B - item) * cost -
                             *(s32*)((u8*)&Game_work + 0x4C - item * 4),
                      m->read_ptr + 7);
    }
    m->read_stack[m->read_depth++] = m->read_ptr + 2;
    do {
        m->read_ptr = Moji_payment_name_tbl[Moji_list_items[slot]];
    } while (0);
    return 1;
}

/* Draw pass of the payment name call. */
void Moji_cmd_unpaid_name_call_draw(MOJI_TASK *m) {
    s32 i = m->draw_ptr[1];
    m->draw_stack[m->draw_depth++] = m->draw_ptr + 2;
    m->draw_ptr = Moji_payment_name_tbl[Moji_list_items[i]];
}

typedef struct {
    u32 flags;      /* 0x00 */
    s16 delay;      /* 0x04 */
    u8 pad06[0x66];
    u8* read_ptr;    /* 0x6C */
    u8 pad70;
    s8 cursor;      /* 0x71 */
    s8 length;      /* 0x72 */
    s8 blink;       /* 0x73 */
    u8 pad74[0x12];
    s16 digit;      /* 0x86 */
    u8 pad88[0x30];
    u16 padHeld;    /* 0xB8 */
    u16 padPressed; /* 0xBA */
    u16 repeat;     /* 0xBC */
} AmountEntry_80059E74;

/* Text command: the player enters a zenny amount digit by digit, held down to the smaller of
   the zenny and Text_arg_money; the result is Text_amount_entered (0 on cancel). Returns 1 when done. */
u16 Moji_cmd_amount_entry(AmountEntry_80059E74* m) {
    extern u8 Moji_digit_glyph_tbl[];
    extern u8 Moji_amount_blink_color;
    extern s8 Text_digit_blink_step;
    extern u32 Text_amount_entered;
    u16 i;
    u16 done;
    u8 cursor;
    s32 cursorSign;
    s16 delay;
    u32 limit;

    if (!(m->flags & 0x1000000)) {
        m->flags |= 0x1000000;
        m->repeat = 0;
        m->digit = 0;
        m->length = m->read_ptr[1];
        m->blink = 0;
        m->cursor = 4;
        m->delay = 5;
        Moji_amount_blink_color = 0x60;
        Text_digit_blink_step = 2;
        for (i = 0; i < m->length; i++) {
            (m->read_ptr - (m->length - i) * 3)[2] = Moji_digit_glyph_tbl[0];
        }
    }
    done = 0;
    m->flags |= 0x10000000;
    cursor = m->cursor;
    cursorSign = cursor << 24;
    delay = m->delay;
    if (delay <= 0) {
        if (m->padPressed & 0x4000) {
            if (Text_amount_entered != 0) {
                Sound_call(0x82, 1, 0);
                m->flags &= ~0x1000000;
                done = 1;
            } else {
                Sound_call(0x1C6, 1, 0);
            }
        } else if (m->padPressed & 0x1000) {
            Sound_call(0x83, 1, 0);
            Text_amount_entered = 0;
            m->flags &= ~0x1000000;
            done = 1;
        } else if (m->padPressed & 0x20) {
            m->cursor = cursor + 1;
            if (m->cursor < m->length - 1) {
                for (i = 0; i < 10; i++) {
                    if ((m->read_ptr - (m->length - m->cursor) * 3)[2] == Moji_digit_glyph_tbl[i]) {
                        break;
                    }
                }
                m->digit = i;
                Sound_call(0x83, 1, 0);
            } else {
                m->cursor = m->length - 2;
            }
        } else if (m->padPressed & 0x80) {
            if (cursorSign != 0) {
                m->cursor = cursor - 1;
            }
            Sound_call(0x83, 1, 0);
            for (i = 0; i < 10; i++) {
                if ((m->read_ptr - (m->length - m->cursor) * 3)[2] == Moji_digit_glyph_tbl[i]) {
                    break;
                }
            }
            m->digit = i;
        } else if (m->padPressed & 0x10) {
            m->repeat = 0;
            m->digit++;
            Sound_call(0x81, 1, 0);
        } else if ((*(s32*)&m->padHeld & 0x100010) == 0x10) {
            if (m->repeat > 0xC) {
                m->repeat = 0xC;
                m->digit++;
                Sound_call(0x81, 1, 0);
            } else {
                m->repeat++;
            }
        } else if (m->padPressed & 0x40) {
            m->repeat = 0;
            m->digit--;
            Sound_call(0x81, 1, 0);
        } else if ((*(s32*)&m->padHeld & 0x400040) == 0x40) {
            if (m->repeat > 0xC) {
                m->repeat = 0xC;
                m->digit--;
                Sound_call(0x81, 1, 0);
            } else {
                m->repeat++;
            }
        }
    } else {
        m->delay = delay - 1;
    }
    if (m->digit > 9) {
        m->digit = 0;
    }
    if (m->digit < 0) {
        m->digit = 9;
    }
    if (done == 0) {
        for (i = 0; i < m->length; i++) {
            (m->read_ptr - (m->length - i) * 3)[1] = 0x50;
        }
        (m->read_ptr - (m->length - m->cursor) * 3)[2] = Moji_digit_glyph_tbl[m->digit];
        (m->read_ptr - (m->length - m->cursor) * 3)[1] = Moji_amount_blink_color;
        Moji_amount_blink_color += Text_digit_blink_step;
        if (Moji_amount_blink_color == 0x90 || Moji_amount_blink_color == 0x60) {
            Text_digit_blink_step = -Text_digit_blink_step;
        }
        Text_amount_entered = 0;
        for (i = 0; i < m->length - 1; i++) {
            Text_amount_entered *= 10;
            Text_amount_entered += (m->read_ptr - (m->length - i) * 3)[2] - Moji_digit_glyph_tbl[0];
        }
        if (Game_money_short_check(-Text_arg_money)) {
            limit = Game_work.zennyCount;
        } else {
            limit = Text_arg_money;
        }
        if (Text_amount_entered > limit) {
            Text_number_write(2, limit, Moji_list_items);
            for (i = 0; i < m->length - 1; i++) {
                (m->read_ptr - (m->length - i) * 3)[2] = Moji_list_items[i + 1];
            }
            Text_amount_entered = limit;
            m->digit = (m->read_ptr - (m->length - m->cursor) * 3)[2] - Moji_digit_glyph_tbl[0];
        }
    } else {
        Text_number_write(2, Text_amount_entered, Moji_list_items);
        for (i = 0; i < m->length - 1; i++) {
            (m->read_ptr - (m->length - i) * 3)[2] = Moji_list_items[i + 1];
        }
        for (i = 0; i < m->length; i++) {
            (m->read_ptr - (m->length - i) * 3)[1] = 0x80;
        }
        m->read_ptr += 2;
    }
    m->flags |= 0x800000;
    return done;
}

/* Command 0xEB: looks at Game_work.karma (thought to be the good/bad deeds meter). Inside the two
   bounds it jumps to one script entry, outside to another; entry 0xFF means just go on. */
s32 Moji_cmd_karma_branch(MOJI_TASK *m) {
    u8 entry;
    u8 *table;

    if (m->read_ptr[1] <= *(s16 *)&Game_work.karma &&
        *(s16 *)&Game_work.karma <= m->read_ptr[2]) {
        entry = m->read_ptr[3];
    } else {
        entry = m->read_ptr[4];
    }
    if (entry == 0xFF) {
        m->read_ptr += 5;
    } else {
        table = m->file;
        m->entry_no = entry;
        m->page_start = m->read_ptr = table + ((u16 *)table)[entry];
    }
    return 1;
}

/* Command 0xEC: the parts list menu. The confirm button picks a row, then a second row and swaps the
   two parts; the leave buttons run another script. Also shows the scroll arrows. */
s32 Moji_cmd_part_swap_wait(MOJI_TASK* m) {
    s16 delay;
    u8* slot;
    u8 held;
    u8* list;

    if (!(m->flags & 0x1000000)) {
        m->flags |= 0x1000000;
        m->flags &= ~0x8000;
        m->timer = 5;
        m->cursor = m->saved_cursor[0];
        Moji_list_marked_row = 0xFF;
    }
    m->flags &= ~0x400000;
    delay = m->timer;
    if (delay <= 0) {
        Game_logo_kill(0);
        Game_logo_kill(1);
        if (*(u32*)&m->pad_held & 0x10080000) {
            Sound_call(0x83, 1, 0);
            m->saved_cursor[0] = m->cursor;
            m->flags &= ~0x1000000;
            MojiTaskExec(m->read_ptr[1], m->file, m->read_ptr[2]);
            Moji_list_marked_row = 0xFF;
        } else if (m->pad_pressed & 0x4000) {
            Sound_call(0x82, 1, 0);
            if (Moji_list_marked_row != 0xFF) {
                list = Player_work.remap454;
                slot = &list[(s8)m->cursor + Moji_list_top];
                held = *slot;
                *slot = Player_work.remap454[Moji_list_marked_row];
                Player_work.remap454[Moji_list_marked_row] = held;
                Sub_screen_rb_parts_set();
                m->saved_cursor[0] = m->cursor;
                Moji_list_marked_row = 0xFF;
            } else {
                Moji_list_marked_row = m->cursor + Moji_list_top;
            }
        } else {
            if (Moji_list_top != 0 && Moji_list_top < Text_arg_index) {
                Game_logo_open(0, 0x20018);
                Game_logo_open(1, 0x20019);
            } else if (Moji_list_top != 0) {
                Game_logo_open(0, 0x20018);
            } else if (Moji_list_top < Text_arg_index) {
                Game_logo_open(0, 0x20019);
            }
        }
    } else {
        m->timer = delay - 1;
    }
    return 0;
}

/* Command 0xED, draw pass: a blank; moves the pen 12 pixels on. */
void Moji_cmd_blank_draw(MOJI_TASK *m) {
    m->pen_x += 0xC;
    m->draw_ptr += 1;
}

#include "stage_moji_window.h"

/* One frame of a sliding text window (window kind 0): state 0 sets it up shut, 1 slides it open,
   2 slides it shut. */
void Moji_window_slide(MOJI_TASK* m) {
    MojiWindow* w = (MojiWindow*)m;
    s32 margin;

    switch (w->state) {
    case 0:
        w->speed = 8;
        w->flags |= 0x14000000;
        w->saved = w->flags & 0x8000000;
        w->flags |= 0x8000000;
        margin = w->read_ptr[2];
        w->state++;
        w->y0 = w->rows * 6;
        w->marginX = margin;
        w->y1 = w->rows * 6;
        w->y2 = w->rows * 6;
        w->y3 = w->rows * 6;
        w->x0 = -w->marginX;
        w->marginY = margin;
        w->x1 = w->marginX + w->cols * 12;
        w->x2 = -w->marginX;
        w->x3 = w->marginX + w->cols * 12;
        break;
    case 1:
        w->flags |= 0x10000000;
        w->y0 -= w->speed;
        w->y1 -= w->speed;
        w->y2 += w->speed;
        w->y3 += w->speed;
        if (w->y + (s16)w->y0 <= w->y - w->marginY) {
            *(u32*)Moji_flag |= 0x200000;
            w->x0 = -w->marginX;
            w->y0 = -w->marginY;
            w->x1 = w->marginX + w->cols * 12;
            w->y1 = -w->marginY;
            w->x2 = -w->marginX;
            w->flags |= 0x12000000;
            w->flags = (w->flags & 0xF7FFFFFF) | w->saved;
            w->read_ptr += 3;
            w->y2 = w->marginY + w->rows * 12;
            w->x3 = w->marginX + w->cols * 12;
            w->y3 = w->marginY + w->rows * 12;
            w->state++;
        }
        break;
    case 2:
        w->flags |= 0x10000000;
        w->y0 += w->speed;
        w->y1 += w->speed;
        w->y2 -= w->speed;
        w->y3 -= w->speed;
        if ((s16)w->y0 > (s16)w->y2) {
            w->flags &= 0xF9FFFFFF;
        }
        break;
    }
}

typedef struct {
    u32 flags;           /* 0x00 */
    u8 pad04[4];
    u16 x, y;            /* 0x08 */
    u8 pad0C[0x31];
    s8 layer;            /* 0x3D */
    u8 pad3E[0x2E];
    u8* read_ptr;         /* 0x6C */
    u8 pad70[0xC];
    u8 kind;             /* 0x7C */
    u8 state;            /* 0x7D */
    u8 cols, rows;       /* 0x7E */
    u8 pad80[8];
    u16 x0, y0, x1, y1;  /* 0x88: window corners */
    u16 x2, y2, x3, y3;
    void* panel[2];      /* 0x98 */
    void* shade[4];      /* 0xA0 */
    u8 padB0[4];
    u16 marginX, marginY; /* 0xB4 */
} MojiFrame_8005AB78;

/* Text window with no animation: state 0 (opening) lays it out whole and goes to state 2, so the next
   call (closing) hides it. Same code as Moji_window_show2. */
void Moji_window_show(MOJI_TASK* m) {
    MojiFrame_8005AB78* w = (MojiFrame_8005AB78*)m;

    switch (w->state) {
    case 0:
        w->flags |= 0x6000000;
        w->state += 2;
        w->marginX = w->marginY = w->read_ptr[2];
        w->read_ptr += 3;
        *(u32*)Moji_flag |= 0x200000;
        w->x0 = -w->marginX;
        w->y0 = -w->marginY;
        w->x1 = w->marginX + w->cols * 12;
        w->y1 = -w->marginY;
        w->x2 = -w->marginX;
        w->y2 = w->marginY + w->rows * 12;
        w->x3 = w->marginX + w->cols * 12;
        w->y3 = w->marginY + w->rows * 12;
        break;
    case 2:
        w->flags |= 0x10000000;
        w->flags &= 0xF9FFFFFF;
        break;
    }
}

typedef struct {
    u32 flags;           /* 0x00 */
    u8 pad04[4];
    u16 x, y;            /* 0x08 */
    u8 pad0C[0x31];
    s8 layer;            /* 0x3D */
    u8 pad3E[0x2E];
    u8* read_ptr;         /* 0x6C */
    u8 pad70[0xC];
    u8 kind;             /* 0x7C */
    u8 state;            /* 0x7D */
    u8 cols, rows;       /* 0x7E */
    u8 pad80[8];
    u16 x0, y0, x1, y1;  /* 0x88: window corners */
    u16 x2, y2, x3, y3;
    void* panel[2];      /* 0x98 */
    void* shade[4];      /* 0xA0 */
    u8 padB0[4];
    u16 marginX, marginY; /* 0xB4 */
} MojiFrame_8005ACA8;

#define setlen(p, _len) (((P_TAG*)(p))->len = (u8)(_len))
#define setcode(p, _code) (((P_TAG*)(p))->code = (u8)(_code))
#define addPrim(ot, p) setaddr(p, getaddr(ot)), setaddr(ot, p)

/* Draws a text window: four shaded edge quads and two flat panels with their draw modes, in the
   colour of its kind. Returns nothing although declared s32. */
s32 Moji_window_draw(MOJI_TASK* m) {
    extern u8 Moji_window_color_tbl[];
    void Moji_window_prim_set(MOJI_TASK*, s32);
    MojiFrame_8005ACA8* w = (MojiFrame_8005ACA8*)m;
    DR_MODE* mode;
    DR_MODE* mode2;

    w->x1 = w->marginX + w->cols * 12;
    w->x3 = w->marginX + w->cols * 12;
    Moji_window_prim_set(m, Moji_window_color_tbl[w->kind]);
    ((POLY_G4*)w->shade[0])->x0 = w->x + w->x0 - 1;
    ((POLY_G4*)w->shade[0])->y0 = w->y + w->y0 - 1;
    ((POLY_G4*)w->shade[0])->x1 = w->x + w->x1 + 1;
    ((POLY_G4*)w->shade[0])->y1 = w->y + w->y1 - 1;
    ((POLY_G4*)w->shade[0])->x2 = w->x + w->x0;
    ((POLY_G4*)w->shade[0])->y2 = w->y + w->y0;
    ((POLY_G4*)w->shade[0])->x3 = w->x + w->x1;
    ((POLY_G4*)w->shade[0])->y3 = w->y + w->y1;
    ((POLY_G4*)w->shade[1])->x0 = w->x + w->x2;
    ((POLY_G4*)w->shade[1])->y0 = w->y + w->y2;
    ((POLY_G4*)w->shade[1])->x1 = w->x + w->x3;
    ((POLY_G4*)w->shade[1])->y1 = w->y + w->y3;
    ((POLY_G4*)w->shade[1])->x2 = w->x + w->x2 - 1;
    ((POLY_G4*)w->shade[1])->y2 = w->y + w->y2 + 1;
    ((POLY_G4*)w->shade[1])->x3 = w->x + w->x3 + 1;
    ((POLY_G4*)w->shade[1])->y3 = w->y + w->y3 + 1;
    ((POLY_G4*)w->shade[2])->x0 = w->x + w->x0 - 1;
    ((POLY_G4*)w->shade[2])->y0 = w->y + w->y0 - 1;
    ((POLY_G4*)w->shade[2])->x1 = w->x + w->x0;
    ((POLY_G4*)w->shade[2])->y1 = w->y + w->y0;
    ((POLY_G4*)w->shade[2])->x2 = w->x + w->x2 - 1;
    ((POLY_G4*)w->shade[2])->y2 = w->y + w->y2 + 1;
    ((POLY_G4*)w->shade[2])->x3 = w->x + w->x2;
    ((POLY_G4*)w->shade[2])->y3 = w->y + w->y2;
    ((POLY_G4*)w->shade[3])->x0 = w->x + w->x1;
    ((POLY_G4*)w->shade[3])->y0 = w->y + w->y1;
    ((POLY_G4*)w->shade[3])->x1 = w->x + w->x1 + 1;
    ((POLY_G4*)w->shade[3])->y1 = w->y + w->y1 - 1;
    ((POLY_G4*)w->shade[3])->x2 = w->x + w->x3;
    ((POLY_G4*)w->shade[3])->y2 = w->y + w->y3;
    ((POLY_G4*)w->shade[3])->x3 = w->x + w->x3 + 1;
    ((POLY_G4*)w->shade[3])->y3 = w->y + w->y3 + 1;
    addPrim(&Draw_buf_now->x70[w->layer], w->shade[0]);
    addPrim(&Draw_buf_now->x70[w->layer], w->shade[1]);
    addPrim(&Draw_buf_now->x70[w->layer], w->shade[2]);
    addPrim(&Draw_buf_now->x70[w->layer], w->shade[3]);
    ((POLY_F4*)w->panel[0])->x0 = w->x + w->x0;
    ((POLY_F4*)w->panel[0])->y0 = w->y + w->y0;
    ((POLY_F4*)w->panel[0])->x1 = w->x + w->x1;
    ((POLY_F4*)w->panel[0])->y1 = w->y + w->y1;
    ((POLY_F4*)w->panel[0])->x2 = w->x + w->x2;
    ((POLY_F4*)w->panel[0])->y2 = w->y + w->y2;
    ((POLY_F4*)w->panel[0])->x3 = w->x + w->x3;
    ((POLY_F4*)w->panel[0])->y3 = w->y + w->y3;
    addPrim(&Draw_buf_now->x70[w->layer], w->panel[0]);
    mode = *(DR_MODE**)0x1F800070;
    *(u8**)0x1F800070 = (u8*)mode + sizeof(DR_MODE);
    SetDrawMode(mode, 0, 0, GetTPage(0, 0, 0x3C0, 0x100), 0);
    addPrim(&Draw_buf_now->x70[w->layer], mode);
    ((POLY_F4*)w->panel[1])->x0 = w->x + w->x0;
    ((POLY_F4*)w->panel[1])->y0 = w->y + w->y0;
    ((POLY_F4*)w->panel[1])->x1 = w->x + w->x1;
    ((POLY_F4*)w->panel[1])->y1 = w->y + w->y1;
    ((POLY_F4*)w->panel[1])->x2 = w->x + w->x2;
    ((POLY_F4*)w->panel[1])->y2 = w->y + w->y2;
    ((POLY_F4*)w->panel[1])->x3 = w->x + w->x3;
    ((POLY_F4*)w->panel[1])->y3 = w->y + w->y3;
    addPrim(&Draw_buf_now->x70[w->layer], w->panel[1]);
    mode2 = *(DR_MODE**)0x1F800070;
    *(u8**)0x1F800070 = (u8*)mode2 + sizeof(DR_MODE);
    SetDrawMode(mode2, 0, 0, GetTPage(0, 2, 0x3C0, 0x100), 0);
    addPrim(&Draw_buf_now->x70[w->layer], mode2);
}

#include "stage_moji_fade.h"

/* The dark backdrop (window kind 1): state 0 sets a full-screen quad, 1 raises its grey by 8 a frame
   up to 0x80, 2 lowers it to 0 and hides it. */
void Moji_backdrop_fade(MOJI_TASK* m) {
    MojiFade* w = (MojiFade*)m;

    switch (w->state) {
    case 0:
        w->r = 0;
        w->g = 0;
        w->b = 0;
        w->x0 = 0;
        w->y0 = 0;
        w->x1 = 320;
        w->y1 = 0;
        w->x2 = 0;
        w->y2 = 240;
        w->x3 = 320;
        w->y3 = 240;
        w->flags |= 0x14000000;
        w->saved = w->flags & 0x8000000;
        w->flags |= 0x8000000;
        w->state++;
        break;
    case 1:
        w->flags |= 0x10000000;
        w->r += 8;
        w->g += 8;
        w->b += 8;
        if (w->r == 0x80) {
            w->flags |= 0x12000000;
            w->flags = (w->flags & 0xF7FFFFFF) | w->saved;
            w->read_ptr += 3;
            w->state++;
        }
        break;
    case 2:
        w->flags |= 0x10000000;
        w->r -= 8;
        w->g -= 8;
        w->b -= 8;
        if (w->r == 0) {
            w->flags &= 0xF9FFFFFF;
        }
        break;
    }
}

#define setlen(p, _len) (((P_TAG*)(p))->len = (u8)(_len))
#define setcode(p, _code) (((P_TAG*)(p))->code = (u8)(_code))
#define setPolyF4(p) setlen(p, 5), setcode(p, 0x28)
#define setPolyG4(p) setlen(p, 8), setcode(p, 0x38)
#define setSemiTrans(p, abe) ((abe) ? setcode(p, ((P_TAG*)(p))->code | 0x02) : setcode(p, ((P_TAG*)(p))->code & ~0x02))
#define addPrim(ot, p) setaddr(p, getaddr(ot)), setaddr(ot, p)

/* Draws the backdrop quad with its two draw-mode packets. */
void Moji_backdrop_draw(MOJI_TASK* m) {
    MojiFade* w = (MojiFade*)m;
    DR_MODE* mode;
    DR_MODE* mode2;
    u8* prim;

    prim = *(u8**)0x1F800070;
    *(u8**)0x1F800070 = prim + sizeof(POLY_F4);
    w->panel[0] = prim;
    setPolyF4((POLY_F4*)w->panel[0]);
    setSemiTrans((POLY_F4*)w->panel[0], 1);
    ((POLY_F4*)w->panel[0])->r0 = w->r;
    ((POLY_F4*)w->panel[0])->g0 = w->g;
    ((POLY_F4*)w->panel[0])->b0 = w->b;
    mode = *(DR_MODE**)0x1F800070;
    *(u8**)0x1F800070 = (u8*)mode + sizeof(DR_MODE);
    SetDrawMode(mode, 0, 0, GetTPage(0, 0, 0x3C0, 0x100), 0);
    addPrim(&Draw_buf_now->x70[w->layer], mode);
    ((POLY_F4*)w->panel[0])->x0 = w->x0;
    ((POLY_F4*)w->panel[0])->y0 = w->y0;
    ((POLY_F4*)w->panel[0])->x1 = w->x1;
    ((POLY_F4*)w->panel[0])->y1 = w->y1;
    ((POLY_F4*)w->panel[0])->x2 = w->x2;
    ((POLY_F4*)w->panel[0])->y2 = w->y2;
    ((POLY_F4*)w->panel[0])->x3 = w->x3;
    ((POLY_F4*)w->panel[0])->y3 = w->y3;
    addPrim(&Draw_buf_now->x70[w->layer], w->panel[0]);
    mode2 = *(DR_MODE**)0x1F800070;
    *(u8**)0x1F800070 = (u8*)mode2 + sizeof(DR_MODE);
    SetDrawMode(mode2, 0, 0, GetTPage(0, 2, 0x3C0, 0x100), 0);
    addPrim(&Draw_buf_now->x70[w->layer], mode2);
}

typedef struct {
    u32 flags;           /* 0x00 */
    u8 pad04[4];
    u16 x, y;            /* 0x08 */
    u8 pad0C[0x31];
    s8 layer;            /* 0x3D */
    u8 pad3E[0x2E];
    u8* read_ptr;         /* 0x6C */
    u8 pad70[0xC];
    u8 kind;             /* 0x7C */
    u8 state;            /* 0x7D */
    u8 cols, rows;       /* 0x7E */
    u8 pad80[8];
    u16 x0, y0, x1, y1;  /* 0x88: window corners */
    u16 x2, y2, x3, y3;
    void* panel[2];      /* 0x98 */
    void* shade[4];      /* 0xA0 */
    u8 padB0[4];
    u16 marginX, marginY; /* 0xB4 */
} MojiFrame_8005B85C;

/* Text window with no animation: state 0 (opening) lays it out whole and goes to state 2, so the next
   call (closing) hides it. Same code as Moji_window_show. */
void Moji_window_show2(MOJI_TASK* m) {
    MojiFrame_8005B85C* w = (MojiFrame_8005B85C*)m;

    switch (w->state) {
    case 0:
        w->flags |= 0x6000000;
        w->state += 2;
        w->marginX = w->marginY = w->read_ptr[2];
        w->read_ptr += 3;
        *(u32*)Moji_flag |= 0x200000;
        w->x0 = -w->marginX;
        w->y0 = -w->marginY;
        w->x1 = w->marginX + w->cols * 12;
        w->y1 = -w->marginY;
        w->x2 = -w->marginX;
        w->y2 = w->marginY + w->rows * 12;
        w->x3 = w->marginX + w->cols * 12;
        w->y3 = w->marginY + w->rows * 12;
        break;
    case 2:
        w->flags |= 0x10000000;
        w->flags &= 0xF9FFFFFF;
        break;
    }
}

/* One frame of a sliding text window (window kind 8): state 0 sets it up shut, 1 slides it open,
   2 slides it shut. Same code as Moji_window_slide. */
void Moji_window_slide2(MOJI_TASK* m) {
    MojiWindow* w = (MojiWindow*)m;
    s32 margin;

    switch (w->state) {
    case 0:
        w->speed = 8;
        w->flags |= 0x14000000;
        w->saved = w->flags & 0x8000000;
        w->flags |= 0x8000000;
        margin = w->read_ptr[2];
        w->state++;
        w->y0 = w->rows * 6;
        w->marginX = margin;
        w->y1 = w->rows * 6;
        w->y2 = w->rows * 6;
        w->y3 = w->rows * 6;
        w->x0 = -w->marginX;
        w->marginY = margin;
        w->x1 = w->marginX + w->cols * 12;
        w->x2 = -w->marginX;
        w->x3 = w->marginX + w->cols * 12;
        break;
    case 1:
        w->flags |= 0x10000000;
        w->y0 -= w->speed;
        w->y1 -= w->speed;
        w->y2 += w->speed;
        w->y3 += w->speed;
        if (w->y + (s16)w->y0 <= w->y - w->marginY) {
            *(u32*)Moji_flag |= 0x200000;
            w->x0 = -w->marginX;
            w->y0 = -w->marginY;
            w->x1 = w->marginX + w->cols * 12;
            w->y1 = -w->marginY;
            w->x2 = -w->marginX;
            w->flags |= 0x12000000;
            w->flags = (w->flags & 0xF7FFFFFF) | w->saved;
            w->read_ptr += 3;
            w->y2 = w->marginY + w->rows * 12;
            w->x3 = w->marginX + w->cols * 12;
            w->y3 = w->marginY + w->rows * 12;
            w->state++;
        }
        break;
    case 2:
        w->flags |= 0x10000000;
        w->y0 += w->speed;
        w->y1 += w->speed;
        w->y2 -= w->speed;
        w->y3 -= w->speed;
        if ((s16)w->y0 > (s16)w->y2) {
            w->flags &= 0xF9FFFFFF;
        }
        break;
    }
}

/* Draws a window of kind 7, the kind the memory card menu's texts use: in the colours of kind 0 when the
   menu saves (Card_menu_kind is 1), of kind 4 when it loads. */
void Moji_window_card_draw(MOJI_TASK *m) {
    if (Card_menu_kind[0] == 1) {
        m->window_kind = 0;
    } else {
        m->window_kind = 4;
    }
    Moji_window_draw(m);
    m->window_kind = 7;
}

#define setlen(p, _len) (((P_TAG*)(p))->len = (u8)(_len))
#define setcode(p, _code) (((P_TAG*)(p))->code = (u8)(_code))
#define setPolyF4(p) setlen(p, 5), setcode(p, 0x28)
#define setPolyG4(p) setlen(p, 8), setcode(p, 0x38)
#define setSemiTrans(p, abe) ((abe) ? setcode(p, ((P_TAG*)(p))->code | 0x02) : setcode(p, ((P_TAG*)(p))->code & ~0x02))
#define addPrim(ot, p) setaddr(p, getaddr(ot)), setaddr(ot, p)
extern u8 Moji_panel_color_tbl[][6];
extern u8 Moji_edge_color_1_tbl[][4];
extern u8 Moji_edge_color_2_tbl[][4];
extern u8 Moji_edge_color_3_tbl[][4];

/* Allocates and colours a window's primitives: two see-through flat panels (colour row `colour`) and
   four shaded quads for the edges. Positions are set by the caller. */
void Moji_window_prim_set(MOJI_TASK* m, s32 colour) {
    MojiFade* w = (MojiFade*)m;
    s32 i;
    u8* prim0;
    u8* prim1;
    u8* prim;

    prim0 = *(u8**)0x1F800070;
    *(u8**)0x1F800070 = prim0 + sizeof(POLY_F4);
    w->panel[0] = prim0;
    prim1 = *(u8**)0x1F800070;
    *(u8**)0x1F800070 = prim1 + sizeof(POLY_F4);
    w->panel[1] = prim1;
    setPolyF4((POLY_F4*)w->panel[0]);
    setSemiTrans((POLY_F4*)w->panel[0], 1);
    ((POLY_F4*)w->panel[0])->r0 = Moji_panel_color_tbl[colour][0];
    ((POLY_F4*)w->panel[0])->g0 = Moji_panel_color_tbl[colour][1];
    ((POLY_F4*)w->panel[0])->b0 = Moji_panel_color_tbl[colour][2];
    setPolyF4((POLY_F4*)w->panel[1]);
    setSemiTrans((POLY_F4*)w->panel[1], 1);
    ((POLY_F4*)w->panel[1])->r0 = Moji_panel_color_tbl[colour][3];
    ((POLY_F4*)w->panel[1])->g0 = Moji_panel_color_tbl[colour][4];
    ((POLY_F4*)w->panel[1])->b0 = Moji_panel_color_tbl[colour][5];
    for (i = 0; i < 4; i++) {
        prim = *(u8**)0x1F800070;
        *(u8**)0x1F800070 = prim + sizeof(POLY_G4);
        w->shade[i] = prim;
        setPolyG4((POLY_G4*)w->shade[i]);
        ((POLY_G4*)w->shade[i])->r0 = Moji_edge_color_3_tbl[i][-3];
        ((POLY_G4*)w->shade[i])->g0 = Moji_edge_color_3_tbl[i][-3];
        ((POLY_G4*)w->shade[i])->b0 = Moji_edge_color_3_tbl[i][-3];
        ((POLY_G4*)w->shade[i])->r1 = Moji_edge_color_1_tbl[i][0];
        ((POLY_G4*)w->shade[i])->g1 = Moji_edge_color_1_tbl[i][0];
        ((POLY_G4*)w->shade[i])->b1 = Moji_edge_color_1_tbl[i][0];
        ((POLY_G4*)w->shade[i])->r2 = Moji_edge_color_2_tbl[i][0];
        ((POLY_G4*)w->shade[i])->g2 = Moji_edge_color_2_tbl[i][0];
        ((POLY_G4*)w->shade[i])->b2 = Moji_edge_color_2_tbl[i][0];
        ((POLY_G4*)w->shade[i])->r3 = Moji_edge_color_3_tbl[i][0];
        ((POLY_G4*)w->shade[i])->g3 = Moji_edge_color_3_tbl[i][0];
        ((POLY_G4*)w->shade[i])->b3 = Moji_edge_color_3_tbl[i][0];
    }
}

