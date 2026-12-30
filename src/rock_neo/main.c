#include "rock_neo.h"
#include "memory_map.h"
#include "rock_neo/part_kinds.h"
#include "auto_draft.h"

#include "rock_neo/game.h"
#include "rock_neo/cd.h"
#include "rock_neo/moji.h"

/* --- decls: parallel grind wave 2, 2026-07-26 --- */
/* Task_init */
/* 9-entry thread-API vector table (Task_start .. Task_chain_host_file), copied
   wholesale to 0x801F8000.  lui/%hi + addiu/%lo + 0(reg) => unsized array. */
extern u32 Task_func_tbl[];

extern u16 D_800C0D8E_a[] __asm__("Pad2_held");

void Pad_double_tap_check(s32);

/* --- decls: parallel grind wave 1, 2026-07-26 --- */
/* Disp_buffers_init */
/* Double-buffer pair at 0x800C0C48, stride 0x90 (it lives at +0x48 inside the
   0x168-stride screen struct that starts at Pad_work; Pad2_work, already
   extern'd in main.c, is the next one).  DISPENV 0x14 + DRAWENV 0x5C + OT 0x20
   = 0x90.  Layout confirmed by Disp_buffer_init_one, whose writes land exactly on
   disp.screen.y (+0xA) and draw.dtd/dfe/isbg/r0/g0/b0 (+0x2A..+0x2F). */
typedef struct DB {
    DISPENV disp;
    DRAWENV draw;
    unsigned long ot[8];
} DB;

extern DB Disp_buffer_tbl[2];

void SetDefDrawEnv(DRAWENV* env, int x, int y, int w, int h);
void SetDefDispEnv(DISPENV* env, int x, int y, int w, int h);
void Disp_buffer_init_one(DISP_BUFFER * x); /* defined at main.c:36, i.e. BELOW this call site */

extern volatile s32 Vsync_count; // 0x80098888, lui-accessed (not sdata);
                                            // volatile: original reloads after store
extern s32 Task_chain_entry;             // sdata ($gp)
extern s32 Task_chain_request;             // sdata ($gp)
void ChangeTh(u32);
void func_8007FF70(void);
void func_8007FF80(void);
long Debug_exception_screen();
extern s32 Debug_exception_event; // sdata ($gp)
extern u16 Task_slot_state[];
extern s32 Task_slot_stack[];
extern s32 Task_slot_entry[];
extern u8 *Task_slot_load_to[];
extern s32 Task_slot_gp[];
long PCopen(char *, long, long);
long PCread(long, u8 *, long);
void func_8007699C(s32);
extern s32 Task_slot_thread[];
void CloseTh(s32);
extern u16 *Task_now;

// clang-format off

void Debug_exception_init(void);
void Sys_init(void);
void Task_start(s32, s32);
void Boot_task(void);
int VSync(int mode);
void func_80017734(void);
void Pad_update_all(void);
void Task_run_all(void);
void Sound_run(void);
void Cd_queue_update(void);
void Debug_text_draw(void);
void Moji_run(void);
void Game_logo_run(void);
void Screen_fade_draw(void);
void Palette_upload(void);
extern s32 Prim_buf_tbl[][2];
extern s32 Debug_break_flag;
extern s32 Draw_stop_flag;
extern s32 Prim_buf_set;
extern u8 Disp_env_hold;
extern volatile s32 Draw_sync_state;
extern u32 Player2_ot_tbl[2][0x200];
extern u32 Player_ot_tbl[2][0x200];
extern u32 Main_ot_tbl[2][0x1000];
extern s32 Draw_time_frame_a;
extern s32 Draw_time_frame_b;

/* Program entry: sets up the system, starts the boot task, then loops. Each pass waits for the set
   number of vsyncs, shows the last frame, reads the pads, swaps buffers, runs the tasks, then the
   sound, CD, debug text, message and screen effect steps, the fade tile and the palette upload. */
void main(void) {
    s32 buf;

    if (Debug_break_flag == 0) {
        Debug_exception_init();
    }
    Sys_init();
    Task_start(0, (s32)Boot_task);
    while (1) {
        while ((u32)Vsync_count < *(u8*)0x1F800001) {
        }
        Vsync_count = 0;
        Draw_time_frame_a = Draw_time_frame_b = VSync(1);
        Draw_sync_state = DrawSync(1);
        DrawSync(0);
        ResetGraph(1);
        if (Disp_env_hold == 0) {
            PutDispEnv((DISPENV*)Draw_buf_now);
            PutDrawEnv((DRAWENV*)((u8*)Draw_buf_now + 0x14));
        }
        func_80017734();
        if (Draw_stop_flag == 0) {
            DrawOTag((unsigned long*)((u8*)Draw_buf_now + 0x8C));
        }
        Pad_update_all();
        buf = *(u8*)0x1F800000 ^ 1;
        *(u8*)0x1F800000 = buf;
        Draw_buf_now = (UnkStruc_80098934*)&Disp_buffer_tbl[buf];
        *(u32**)0x1F80003C = Main_ot_tbl[buf];
        ClearOTagR(((DB*)Draw_buf_now)->ot, 8);
        ClearOTagR((unsigned long*)Main_ot_tbl[*(u8*)0x1F800000], 0x1000);
        ClearOTagR((unsigned long*)Player_ot_tbl[*(u8*)0x1F800000], 0x200);
        ClearOTagR((unsigned long*)Player2_ot_tbl[*(u8*)0x1F800000], 0x200);
        *(s32*)0x1F800070 = Prim_buf_tbl[Prim_buf_set][*(u8*)0x1F800000];
        Task_run_all();
        Sound_run();
        Cd_queue_update();
        Debug_text_draw();
        Moji_run();
        Game_logo_run();
        DrawSync(0);
        Screen_fade_draw();
        Palette_upload();
        if (Debug_break_flag != 0) {
            __asm__ volatile(".word 0x0001000D");
        }
        *(u16*)0x1F800002 += 1;
    }
}

void ResetCallback(void);
void Cd_queue_init(void);
void func_80077748(s32);
void InitGeom(void);
void func_8007B118(s32, s32);
void func_8007B138(s32);
void func_800177CC(u8*, u8*);
void InitPAD(u8*, s32, u8*, s32);
void StartPAD(void);
void Card_init(void);
void Sound_init(void);
void Disp_buffers_init(void);
void Task_init(void);
void VSyncCallback(void*);
void Debug_text_init(void);
s32 vsync_cb(void);
s32 rcos(s32);
s32 rsin(s32);
extern u8 Pad_work[];
extern u8 Pad2_work[];
extern u8 Pad_player2_work[];
extern s32 Pad_vibrate_bytes;
extern s32 Pad2_vibrate_bytes;
extern s32 D_800D9B00;
extern s16 Cos64_tbl[];
extern s16 Sin64_tbl[];
extern s32 Screen_freeze_flag;

/* One-time setup: CD, graphics and geometry, three cleared areas from the pad records on, pads,
   memory card events, sound, display buffers, task slots, 64-entry cosine and sine tables, and the
   debug text. */
void Sys_init(void) {
    s32 i;

    ResetCallback();
    Cd_queue_init();
    ResetGraph(3);
    Disp_env_hold = 1;
    func_80077748(0);
    InitGeom();
    func_8007B118(0xA0, 0x78);
    func_8007B138(0x180);
    func_800177CC(Pad_work, Pad_work + 0x4C8);
    func_800177CC(Pad2_work, Pad2_work + 0x4C8);
    func_800177CC(Pad_player2_work, Pad_player2_work + 0x4C8);
    InitPAD(Pad_work, 8, Pad2_work, 8);
    Pad_vibrate_bytes = 0x4001;
    Pad2_vibrate_bytes = 0x4001;
    StartPAD();
    Card_init();
    Sound_init();
    ChangeClearPAD(0);
    Disp_buffers_init();
    Task_init();
    Draw_buf_now = (UnkStruc_80098934*)Disp_buffer_tbl;
    D_800D9B00 = 0;
    *(u8*)0x1F800000 = 0;
    *(u8*)0x1F800001 = 2;
    VSyncCallback(vsync_cb);
    Screen_freeze_flag = 0;
    Prim_buf_set = 0;
    for (i = 0; i < 0x1000; i += 0x40) {
        Cos64_tbl[i >> 6] = rcos(i);
        Sin64_tbl[i >> 6] = rsin(i);
    }
    Debug_text_init();
}

/* Sets up the two 320x240 display and drawing buffers, one above the other in video memory, each
   drawing where the other one is shown. */
void Disp_buffers_init(void) {
    SetDefDrawEnv(&Disp_buffer_tbl[0].draw, 0, 0, 320, 240);
    SetDefDispEnv(&Disp_buffer_tbl[0].disp, 0, 256, 320, 240);
    SetDefDrawEnv(&Disp_buffer_tbl[1].draw, 0, 256, 320, 240);
    SetDefDispEnv(&Disp_buffer_tbl[1].disp, 0, 0, 320, 240);
    Disp_buffer_init_one((u8 *)&Disp_buffer_tbl[0]);
    Disp_buffer_init_one((u8 *)&Disp_buffer_tbl[1]);
}

/* Finishes one display buffer: empties its 8-entry ordering table, sets the screen offset to 0 and
   has drawing clear the area to black. */
void Disp_buffer_init_one(DISP_BUFFER *buffer) {
    ClearOTagR((unsigned long *)(&buffer->order_table[0]), 8);
    buffer->screen_y = 0;
    buffer->dither = 0;
    buffer->draw_on_display = 0;
    buffer->clear_on = 1;
    buffer->clear_red = 0;
    buffer->clear_green = 0;
    buffer->clear_blue = 0;
}

/* Turns one port's raw pad bytes into held, newly pressed and released buttons, then updates the
   double taps. The meaning of the flags at 0x25 and 0x36 is unknown. */
void Pad_update(PAD_PORT *pad) {
    s32 previous;

    if (pad->status == 0xFF) {
        pad->pad_type = 0xFF;
        pad->flags_25 = 0; /* flags, meaning unknown */
        pad->held = 0;
        pad->sticks = 0;
        *(s32 *)&pad->prev_held = 0;
        return;
    }

    pad->pad_type = pad->type_byte >> 4;
    pad->prev_held = pad->held;
    pad->sticks = pad->raw_sticks;
    pad->held = ~pad->raw_buttons;
    pad->pressed = pad->held & ~pad->prev_held;
    pad->released = pad->prev_held & ~pad->held;
    Pad_double_tap_check((s32)pad);

    if ((pad->flags_25 & 3) == 1) {
        pad->flag_36 = 1;
    }
    if ((pad->flags_25 & 3) == 2) {
        pad->flag_36 = 0;
    }
    previous = (pad->flags_25 & 1) << 1;
    pad->flags_25 = (pad->flags_25 & 0xFD) | previous;
}

void Pad_update(PAD_PORT *);
extern u8 Pad_work[];
extern u8 Pad2_work[];

/* Updates the two pad records, port 1 and port 2. */
void Pad_update_all(void) {
    Pad_update(Pad_work);
    Pad_update(Pad2_work);
}

void Pad_double_tap_step(s32, s32, s32);

/* Looks for a double tap on each of up, down, left, right, L1 and R1 of one pad record. */
void Pad_double_tap_check(s32 pad) {
    Pad_double_tap_step(pad, 0x10, 0);
    Pad_double_tap_step(pad, 0x40, 1);
    Pad_double_tap_step(pad, 0x80, 2);
    Pad_double_tap_step(pad, 0x20, 3);
    Pad_double_tap_step(pad, 0x400, 4);
    Pad_double_tap_step(pad, 0x800, 5);
}

/* Double-tap step for one button: a second press within the next few calls sets its bit in the pad
   record's double-tap word for one call. Each button has a state byte and a timer. */
void Pad_double_tap_step(s32 pad, s32 button, s32 slot) {
    u8 state;
    u8 timer;

    if ((((PAD_PORT *)pad)->double_tapped & button) == 0 && (((PAD_PORT *)pad)->pressed & button) == button) {
        state = ((PAD_PORT *)pad)->tap_state[slot];
        ((PAD_PORT *)pad)->tap_timer[slot] = 0;
        if (state == 0) {
            ((PAD_PORT *)pad)->tap_state[slot] = 1;
        } else {
            ((PAD_PORT *)pad)->tap_state[slot] = 2;
            ((PAD_PORT *)pad)->double_tapped |= button;
        }
    } else {
        state = ((PAD_PORT *)pad)->tap_state[slot];
        if (state != 0) {
            if (state != 2) {
                timer = ((PAD_PORT *)pad)->tap_timer[slot];
                ((PAD_PORT *)pad)->tap_timer[slot] = timer + 1;
                if (timer < 6) {
                    return;
                }
            }
            ((PAD_PORT *)pad)->tap_state[slot] = 0;
            ((PAD_PORT *)pad)->double_tapped &= ~button;
        }
    }
}

/* Vsync callback: counts vsyncs; the main loop waits on the count and clears it. */
s32 vsync_cb(void) {
    Vsync_count += 1;
    return Vsync_count;
}

extern u16 Pad_held; // joy pad word, lui-accessed
extern u16 Pad2_held;
extern s32 Debug_break_flag; // sdata ($gp)

/* Debug switch: with L1, L2, R1 and R2 held on pad 1, circle on pad 2 flips Debug_break_flag, which makes
   the main loop hit a break instruction. It tests held buttons, so it flips on every call while they
   are down. Nothing in the main program calls this. */
void Debug_break_toggle(void) {
    if ((Pad_held & 0xF00) == 0xF00 && (Pad2_held & 0x2000)) {
        Debug_break_flag ^= 1;
    }
}

/* Exception handler: shows the exception's name, the saved registers and a memory viewer on screen,
   and never returns. Pad 2 changes the page and picks main RAM or the scratchpad. */
long Debug_exception_screen(void) {
    typedef struct {
        u8 column;       /* 0x0 */
        u8 row;          /* 0x1 */
        u8 color;        /* 0x2 */
        u8 pad3;
        char *text;      /* 0x4 */
    } Label_8001246C;
    typedef struct {
        char *text[16];
    } Names_8001246C;
    typedef struct {     /* the kernel's thread control block */
        s32 status;
        s32 mode;
        u32 reg[40];     /* 32 registers, EPC, HI, LO, SR, CAUSE, reserved */
        s32 system[6];
    } Tcb_8001246C;
    extern Names_8001246C Debug_exception_name_tbl;
    extern Label_8001246C Debug_exception_label_tbl[];
    extern Label_8001246C Debug_exception_head_tbl[];
    extern char Debug_exception_hex_format[8];  /* the format "%08X", small data */
    extern u8 Debug_page_write;
    extern u16 Pad2_pressed;
    void Debug_address_step(s32 *);
    void Debug_dump_print(u8 *, u32);
    void Debug_print(s32, void *, ...);
    void Debug_exception_word_clear(void);
    Names_8001246C names = Debug_exception_name_tbl;
    s32 address[2];
    Tcb_8001246C saved;
    Tcb_8001246C *tcb;
    u32 *epc;
    u32 cause;
    u32 code;
    u32 i;
    u32 number;      /* the trap code, then the column of the register list */
    s32 page;
    char *format;
    s32 region;

    tcb = **(Tcb_8001246C ***)0x108;
    saved = *tcb;
    cause = tcb->reg[36];
    epc = (u32 *)tcb->reg[32];
    func_8007FF80();
    region = 0;
    address[0] = 0x80000000;
    address[1] = 0x1F800000;
    Disp_buffer_tbl[0].draw.ofs[1] = 0;
    Disp_buffer_tbl[0].draw.clip.y = 0;
    Disp_buffer_tbl[0].disp.disp.y = 0x100;
    Disp_buffer_tbl[0].draw.isbg = 1;
    Disp_buffer_tbl[0].draw.dtd = 0;
    Disp_buffer_tbl[0].draw.dfe = 1;
    Disp_buffer_tbl[1].draw.ofs[1] = 0x100;
    Disp_buffer_tbl[1].draw.clip.y = 0x100;
    Disp_buffer_tbl[1].disp.disp.y = 0;
    Disp_buffer_tbl[1].draw.isbg = 1;
    Disp_buffer_tbl[1].draw.dtd = 0;
    Disp_buffer_tbl[1].draw.dfe = 1;
    Screen_freeze_flag = 0;
    page = 0;
    Debug_exception_word_clear();
    code = (cause >> 2) & 0xF;
    while (1) {
        s32 buf;

        VSync(0);
        PutDispEnv((DISPENV *)Draw_buf_now);
        PutDrawEnv((DRAWENV *)((u8 *)Draw_buf_now + 0x14));
        DrawOTag((unsigned long *)((u8 *)Draw_buf_now + 0x8C));
        Pad_update_all();
        buf = *(u8 *)0x1F800000 ^ 1;
        *(u8 *)0x1F800000 = buf;
        Draw_buf_now = (UnkStruc_80098934 *)&Disp_buffer_tbl[buf];
        *(u32 **)0x1F80003C = Main_ot_tbl[buf];
        ClearOTagR(((DB *)Draw_buf_now)->ot, 8);
        ClearOTagR((unsigned long *)Main_ot_tbl[*(u8 *)0x1F800000], 0x1000);
        *(s32 *)0x1F800070 = (*(u8 *)0x1F800000 << 17) + MEM_PRIM_BUF;
        Debug_text_draw();
        Debug_page_write = 0;
        Debug_print((Debug_exception_head_tbl[0].column << 3) | (Debug_exception_head_tbl[0].row << 12) |
                      (Debug_exception_head_tbl[0].color << 17), Debug_exception_head_tbl[0].text, names.text[code]);
        if (Pad2_pressed & 1) {
            page = (page + 1) & 3;
        }
        if (Pad2_pressed & 0x1000) {
            region ^= 1;
        }
        if (page == 0) {
            if (code == 9) {
                number = *epc >> 6;
                switch (number) {
                case 0x1C00:
                    Debug_print((Debug_exception_head_tbl[1].column << 3) | (Debug_exception_head_tbl[1].row << 12) |
                                  (Debug_exception_head_tbl[1].color << 17), Debug_exception_head_tbl[1].text);
                    break;
                case 0x1800:
                    Debug_print((Debug_exception_head_tbl[2].column << 3) | (Debug_exception_head_tbl[2].row << 12) |
                                  (Debug_exception_head_tbl[2].color << 17), Debug_exception_head_tbl[2].text);
                    break;
                default:
                    Debug_print(0x3010, Debug_exception_hex_format, number);
                    break;
                }
            }
            /* Setting the format at two places keeps it out of the frame loop's
               fixed registers, as in the original listing. */
            format = Debug_exception_hex_format;
            Debug_print(0x20B0, format, epc);
            for (i = 0; i < 37; i++) {
                Debug_print((Debug_exception_label_tbl[i].column << 3) | (Debug_exception_label_tbl[i].row << 12) |
                              (Debug_exception_label_tbl[i].color << 17), Debug_exception_label_tbl[i].text);
            }
            for (i = 0, number = 0; i < 32; i++) {
                if (i >= 20) {
                    number = 1;
                }
                Debug_print(((number * 20 + 7) << 3) | ((i - number * 20 + 4) << 12),
                              Debug_exception_hex_format, saved.reg[i]);
            }
            format = Debug_exception_hex_format;
            Debug_print(0x100D8, format, saved.reg[32]);
            Debug_print(0x110D8, format, saved.reg[33]);
            Debug_print(0x120D8, format, saved.reg[34]);
            Debug_print(0x130D8, format, saved.reg[35]);
            Debug_print(0x140D8, format, saved.reg[36]);
        } else {
            Debug_address_step(&address[region]);
            Debug_dump_print((u8 *)address[region], page - 1);
        }
    }
}

/* Installs the exception screen as the handler of the processor exception event. */
void Debug_exception_init(void) {
    func_8007FF70();
    Debug_exception_event = OpenEvent(0xF0000010, 0x1000, 0x1000, Debug_exception_screen);
    EnableEvent(Debug_exception_event);
    func_8007FF80();
}

/* Moves the debug memory viewer's address with pad 2: up and down step it by 8 times 1, 0x10, 0x100
   or 0x1000 (square, cross, circle). A step out of main RAM or the scratchpad is undone. */
void Debug_address_step(s32 *address) {
    u8 unused[8];
    s32 start;
    s32 step;
    u16 keys;
    u32 below;

    keys = D_800C0D8E_a[0];
    start = *address;
    step = 1;
    if (keys & 0x8000) {
        step = 0x10;
    }
    if (keys & 0x4000) {
        step = 0x100;
    }
    if (keys & 0x2000) {
        step = 0x1000;
    }
    if (keys & 0x10) {
        *address = start - (step * 8);
    }
    if (D_800C0D8E_a[0] & 0x40) {
        *address += step * 8;
    }
    below = 0x7FFFFFFF;
    if (start < 0) {
        if ((u32)*address > below) {
            if ((u32)*address <= MEM_MAIN_STACK_END) {
                return;
            }
        }
    } else {
        below = 0x1F7FFFFF;
        if ((u32)*address > below) {
            if ((u32)*address <= 0x1F800380) {
                return;
            }
        }
    }
    *address = start;
}

void Debug_print(s32, void*, ...);
extern u8 Debug_dump_byte_format[];
extern u8 Debug_dump_word_format[];
extern u8 Debug_dump_half_format[];
extern u8 Debug_page_write;

/* Prints sixteen rows of 8 bytes from an address as words (mode 0), halfwords (1) or bytes (2). */
void Debug_dump_print(u8* data, u32 mode) {
    u32 i;

    Debug_page_write = 0;
    switch (mode) {
    case 0:
        for (i = 0; i < 16; i++) {
            Debug_print((i * 0x1000 + 0x5000) | 0x10, Debug_dump_word_format, &data[i * 8],
                          *(s32*)&data[i * 8], *(s32*)&data[i * 8 + 4]);
        }
        break;
    case 1:
        for (i = 0; i < 16; i++) {
            Debug_print((i * 0x1000 + 0x5000) | 0x10, Debug_dump_half_format, &data[i * 8],
                          *(u16*)&data[i * 8], *(u16*)&data[i * 8 + 2],
                          *(u16*)&data[i * 8 + 4], *(u16*)&data[i * 8 + 6]);
        }
        break;
    case 2:
        for (i = 0; i < 16; i++) {
            Debug_print((i * 0x1000 + 0x5000) | 0x10, Debug_dump_byte_format, &data[i * 8],
                          data[i * 8], data[i * 8 + 1], data[i * 8 + 2], data[i * 8 + 3],
                          data[i * 8 + 4], data[i * 8 + 5], data[i * 8 + 6], data[i * 8 + 7]);
        }
        break;
    }
}

/* Sets up the four task slots at 0x801F8100 (each a kernel thread block, a 0x400 byte stack, gp and
   status word), copies the nine task functions to 0x801F8000 and makes slot 0 the current one.
   For the match: q (slot + 0x70) is volatile so every access goes through one register and 0x0C is
   read back after its store; raw constant addresses give the lui/ori pairs. */
void Task_init(void) {
    u32 *ktab = (u32 *)0x100;
    u32 gp;
    s32 i;
    u8 *p;
    volatile u8 *q;
    u8 *stack;
    u32 off;
    u32 sr;
    u32 tcb;
    u32 *d;

    gp = ((THREAD_BLOCK *)ktab[4])->saved_gp;
    i = 0;
    sr = 0x40000404;
    q = (volatile u8 *)(MEM_TASK_SLOTS + 0x70);
    stack = (u8 *)MEM_TASK_STACKS_END;
    off = 0xC0;
    p = (u8 *)MEM_TASK_SLOTS;
    for (; i < 4; i++) {
        *(u16 *)p = 0;
        tcb = ktab[4] + off;
        *(volatile u32 *)(q - 0x60) = (u32)stack;
        *(volatile u32 *)(q - 0x2C) = gp;
        *(volatile u32 *)(q - 0x64) = tcb;
        ((THREAD_BLOCK *)*(volatile u32 *)(q - 0x64))->saved_status = sr;
        *q = 0;
        stack += 0x400;
        off += 0xC0;
        p += 0x80;
        q += 0x80;
    }

    d = (u32 *)MEM_TASK_AREA;
    for (i = 0; i < 9; i++) {
        *d++ = Task_func_tbl[i];
    }

    Task_now = (u16 *)MEM_TASK_SLOTS;
}

void* OpenTh(s32, s32, s32);
void StopCallback(void);

#include "stage_task_slot.h"
#define CUR_TASK (*(TaskSlot**)MEM_TASK_NOW)

/* The scheduler: runs each task slot in turn until it gives the processor back. A sleeping task
   counts down first; a task that asked to chain gets a new thread at its new routine. */
void Task_run_all(void) {
    Task_now = (u16*)MEM_TASK_SLOTS;
    do {
        switch (Task_now[0]) {
        case 1:
            if (--*(s16*)&Task_now[1] != 0) {
                break;
            }
        case 2:
        case 4:
        case 0x7F:
            if (CUR_TASK->callbacks != 0) {
                StopCallback();
            }
            CUR_TASK->state = 0x7F;
            ChangeTh(CUR_TASK->thread);
            if (CUR_TASK->callbacks != 0) {
                ResetCallback();
                VSyncCallback(vsync_cb);
                CUR_TASK->callbacks = 0;
            }
            if (Task_chain_request != 0) {
                Task_chain_request = 0;
                func_8007FF70();
                CloseTh(CUR_TASK->thread);
                CUR_TASK->thread = (u32)OpenTh(Task_chain_entry, CUR_TASK->stack, CUR_TASK->gp);
                func_8007FF80();
            }
            break;
        }
    } while ((u32)++CUR_TASK <= (MEM_TASK_SLOTS + 0x1FF));
}

/* Starts a task: opens a thread at `entry` for slot `slot` and marks it to run. */
void Task_start(s32 slot, s32 entry) {
    u16 *state;

    func_8007FF70();
    state = (u16 *)(MEM_TASK_SLOTS + (slot << 7));
    Task_slot_thread[slot << 5] = OpenTh((long (*)())entry, Task_slot_stack[slot << 5], Task_slot_gp[slot << 5]);
    func_8007FF80();
    *state = 2;
}

/* Puts the current task to sleep for `frames` passes of the main loop and hands the processor back. */
s32 Task_sleep(s32 frames) {
    u16 *task = Task_now;
    task[1] = frames;
    task[0] = 1;
    ChangeTh(0xFF000000);
}

/* Ends the current task: frees its slot, closes its thread and hands the processor back. */
void Task_exit(void) {
    TASK_SLOT_HEAD **q = (TASK_SLOT_HEAD **)MEM_TASK_NOW;
    (*q)->state = 0;
    func_8007FF70();
    CloseTh((*q)->thread);
    func_8007FF80();
    ChangeTh(0xFF000000);
}

/* Ends the task in slot `slot`: frees the slot and closes its thread, without yielding. */
void Task_kill(s32 slot) {
    Task_slot_state[slot << 6] = 0;
    func_8007FF70();
    CloseTh(Task_slot_thread[slot << 5]);
    func_8007FF80();
}

/* Replaces the current task's routine with `entry`: yields, and the scheduler closes this thread and
   opens a new one there on the same stack. The caller is never resumed. */
void Task_chain(s32 entry) {
    Task_chain_entry = entry;
    Task_chain_request = 1;
    ChangeTh(0xFF000000);
}

/* Pauses a task: with bit 0x40 set, a new or sleeping slot no longer matches in the scheduler.
   A slot in state 0x7F has the bit already and is not affected. */
void Task_pause_on(s32 slot) {
    u16 *state = (u16 *)(MEM_TASK_SLOTS + (slot << 7));
    *state |= 0x40;
}

/* Clears the pause bit of a task slot. */
void Task_pause_off(s32 slot) {
    u16 *state = (u16 *)(MEM_TASK_SLOTS + (slot << 7));
    *state &= 0xFFBF;
}

/* Loads a PlayStation executable from the development PC (PCopen) and starts it as the task in
   slot `slot`. Only the task function table points at it; a left-over of development. */
void Task_start_host_file(s32 slot, char *name) {
    s32 file;
    u8 id[0x10];
    u8 *dest;

    file = PCopen(name, 0, 0);
    PCread(file, id, 0x10);
    PCread(file, (u8 *)((MEM_TASK_SLOTS + 0x14) + (slot << 7)), 0x3C);
    PCread(file, Task_slot_load_to[slot << 5], 0x7B4);
    /* same slot as Task_slot_load_to[slot << 5]; the distinct expression keeps cc1
       from CSEing the address, so both loads stay in $at-indexed form and
       the reloc resolves to identical bytes */
    dest = ((u8 **)Task_slot_entry)[(slot << 5) + 2];
    while (PCread(file, dest, 0x800) == 0x800) {
        dest += 0x800;
    }
    func_8007699C(file);
    FlushCache();
    Task_start(slot, Task_slot_entry[slot << 5]);
}

/* Loads a PlayStation executable from the development PC and chains the current task into it.
   Only the task function table points at it. */
void Task_chain_host_file(char *name) {
    s32 file;
    u8 id[0x10];
    u8 *dest;
    u8 **current;

    file = PCopen(name, 0, 0);
    PCread(file, id, 0x10);
    /* the raw-constant pointer (lui/ori) must be materialized HERE, not in the
       declaration's initializer -- an initializer hoists the lui/ori pair into
       the prologue ahead of the PCopen argument setup (12 hard mismatches). */
    current = (u8 **)MEM_TASK_NOW;
    PCread(file, *current + 0x14, 0x3C);
    PCread(file, ((u8 **)*current)[7], 0x7B4);
    dest = ((u8 **)*current)[7];
    while (PCread(file, dest, 0x800) == 0x800) {
        dest += 0x800;
    }
    func_8007699C(file);
    FlushCache();
    /* symbol form (%hi/%lo), unlike the raw constant above -- same split as
       Task_sleep vs Task_exit in this file. */
    Task_chain(*(s32 *)((u8 *)Task_now + 0x14));
}

/* Zeroes bytes 0x60-0x6F and 0x71-0x80 of the current task slot. The last byte is the first of the
   next slot. No caller found in the main program. */
void Task_work_clear(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        (*(u16 **)MEM_TASK_NOW)[i + 0x30] = 0;
    }
    for (i = 0; i < 0x10; i++) {
        /* explicit left-assoc pointer arithmetic (not [i + 0x71]) keeps
           the pointer first in the addu */
        *(*(u8 **)MEM_TASK_NOW + i + 0x71) = 0;
    }
}

/* The first task: runs the boot step table, one step a frame. Step 0 is Boot_init_step; step 1
   (Title_start) replaces this task with the title task, so step 2, an empty function, is not
   reached. */
void Boot_task(void) {
    Boot_step = 0;
    Boot_step_sub = 0;
    while (1) {
        Boot_step_tbl[Boot_step](&Boot_step);
        Task_sleep(1);
    }
}

/* Boot step 0: turns the display on, prepares the two full-screen fade tiles, sets up text, screen
   effects and the card menu, loads INIT_DAT.BIN, clears some game work and goes to the next step. */
void Boot_init_step(u8* step) {
    unkst_80098A28* tile;
    u32 i;

    SetDispMask(1);
    tile = &Screen_fade_tile;
    for (i = 0; i < 2; i++) {
        tile[i].unk3 = 3;
        tile[i].unk7 = 98;
        tile[i].unkC = 320;
        tile[i].unk8 = 0;
        tile[i].unkA = 0;
        tile[i].unkE = 240;
        SetDrawMode(&Screen_fade_draw_mode[i], 0, 0, GetTPage(2, 2, 0, 0), 0);
    }
    Game_logo_init();
    Moji_init();
    Card_menu_reset();
    Cd_read_comb(INIT_DAT_BIN);
    Game_work.difficulty = 1;
    *(s8* )0x1F800074 = 0;
    Game_work.x10 = 0;
    Game_work.clear_time = 0;
    Game_work.difficultyUnlocked[0] = 0;
    Game_work.difficultyUnlocked[1] = 0;
    Game_work.pad_layout = 0;
    Game_work.aim_pitch_flip = 0;
    Game_work.mono = 0;
    Game_work.small_map_off = 0;
    Game_work.equip_files[0] = -1;
    Game_work.equip_files[1] = -1;
    Game_work.equip_files[2] = -1;
    Game_work.equip_files[3] = -1;
    *step += 1;
}
