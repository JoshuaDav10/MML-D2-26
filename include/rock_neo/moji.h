#ifndef ROCK_NEO_MOJI_H
#define ROCK_NEO_MOJI_H

#include "rock_neo.h"

/* One text task. Text is worked through twice: the read pass goes on through the script (read_ptr), and
   the draw pass draws again every frame what lies between page_start and read_ptr (draw_ptr). */
typedef struct MOJI_TASK {
    u32 flags;         // 0x00: 0x80000000 on; 0x20000000 typing sound off; 0x10000000 waiting this frame;
                       // 0x8000000 no skipping; 0x4000000 window up; 0x1000000 command timer set;
                       // 0x800000 cursor handled; 0x400000 menu locked; 0x100000 hide text;
                       // 0x40000 streamed sound; 0x20000 end wait done; 0x10000 camera shot;
                       // 0x8000 triangle may cancel the menu; 0x4000 cross only on the last entry
    u16 timer;         // 0x04: frames left for the current character or command
    u16 no;            // 0x06: number of this task
    u16 left, top;     // 0x08: corner of the text area
    u16 xC;
    u16 xE;
    u16 pen_x;         // 0x10: where the next character is drawn
    s16 pen_y;
    u8* draw_ptr;      // 0x14
    u8* draw_stack[8]; // 0x18: return addresses of the draw pass, draw_depth deep
    u16 scroll_y;      // 0x38: added to top
    u8 scroll_speed;   // 0x3A: pixels per frame
    u8 line_count;     // 0x3B: lines on the page
    u8 page_color;     // 0x3C: palette number each draw pass starts with
    s8 ot_index;       // 0x3D: ordering table entry
    u8 color;          // 0x3E: palette number
    s8 frames_per_char; // 0x3F: 0 shows the text at once
    s32 value;         // 0x40: money amount kept by the money print command
    u8* file;          // 0x44: the script file, which starts with a table of u16 offsets
    u8* page_start;    // 0x48: where the draw pass starts each frame
    u8* read_stack[8]; // 0x4C: return addresses of the read pass, read_depth deep
    u8* read_ptr;      // 0x6C
    u8 base_color;     // 0x70: palette number a colour command can go back to
    u8 cursor;         // 0x71: menu cursor
    s8 choice_count;   // 0x72: menu entries counted by the read pass
    s8 choice_drawn;   // 0x73: entry being drawn; read back signed (Moji_cmd_row_name_call_draw lb)
    u8 cursor_mark[4]; // 0x74: address of the script byte that shows the cursor
    u8 bright;         // 0x78: brightness of the characters
    u8 saved_cursor[3]; // 0x79: cursors kept from one menu to the next
    u8 window_kind;    // 0x7C: index into the window tables such as Moji_window_skip_tbl
    u8 window_state;   // 0x7D: 0 set up, 1 opening, 2 open or closing
    u8 cols, rows;     // 0x7E: size of the window in cells of 12 pixels
    u8 x80[0xB8 - 0x80];
    u16 pad_held;      // 0xB8: copy of Pad_held, 0 when this task gets no input
    u16 pad_pressed;   // 0xBA: copy of Pad_pressed
    u16 key_repeat;    // 0xBC: frames a direction has been held
    u16 draw_depth;    // 0xBE
    u16 read_depth;    // 0xC0
    u16 entry_no;      // 0xC2: number of the script entry shown, 0xFF for none
} MOJI_TASK;

/* unprototyped (K&R): callers pass `op` as a raw int (-1 stays -1);
   the ANSI definition in moji.c keeps the load-bearing u8 entry copy */
s32 MojiTaskExec();
s32 MojiTaskKill(); // 0x80053A30
s32 Moji_init();

extern u8 Moji_flag[8];  // 0x80098A58 (flag masks like MOJI_TASK0_ON view it as u32)
extern MOJI_TASK Moji_work[]; // 0x800BB6B8, stride 0xC4; slot 4 = system slot
extern u32 Moji_flag3; // 0x80098B30
/* The same under a second name (config/names.us.txt). An array of unknown size is not read
   through gp: the compiler loads the whole address, as the original does in sub_scrn.c and game.c. */
extern u32 Moji_flag_far[];
extern u32 Moji_flag3_far[];
extern u8 Moji_cursor_bytes_far[];

#define MOJI_TASK0_ON 0x8000000
#define MOJI3_PARTS_TASK 0x10000

#endif