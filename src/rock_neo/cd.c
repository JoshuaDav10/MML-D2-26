#include "common.h"

/* The disc queue. Entries of four words sit at Cd_queue; Cd_queue_end
   is the next free one and Cd_queue_head points at the head. Cd_queue_update runs
   the head's handler from D_80087680 once a frame: 1 read a file to memory,
   2 stream control, 4 XA sound, 6 load a packed file, 7 seek; 0, 3 and 5 do
   nothing. Cd_file_tbl is the file table: start sector, byte size, first word. */

extern s32 CdInit(void);

extern void Cd_command_wait(u8, u8 *, u8 *);

extern u8 D_800988C0;

extern u8 D_800988DC;

extern u8 Cd_mode;

extern u8 D_80098AA0;

extern u8 D_80098A98[];

extern s32 D_80098828;

extern s32 D_80098968;

extern s32 D_80098998;

/* The head entry seen as bytes: p[4..7] is arg0, x8 is arg1. */
typedef struct { u8 p[8]; s32 x8; } D_80098A84_t;

extern D_80098A84_t *Cd_queue_head;

extern void CdIntToPos(s32, u8 *);

extern void Cd_file_read_callback();

extern s32 Cd_file_tbl[][3];

extern u8 D_80098814;

extern s32 D_80098828, D_80098A7C, D_8009881C, D_800987A4;

extern u8 D_80098A98_b __asm__("D_80098A98");

extern u16 D_800AD142[];
extern u8 D_800988D0;
extern u8 D_80098964;
extern u8 D_80098B42;
void Cd_mix_set(u8);
void Cd_stream_pause(void);
void Cd_queue_pop(void);

typedef struct {
    s32 cmd;   // 0x0: command number, 0 marks the end of the queue
    s32 arg0;  // 0x4
    s32 arg1;  // 0x8
    s32 arg2;  // 0xC
} CD_CMD;      // 0x10: one disc queue entry

extern CD_CMD *Cd_queue_end;
extern s32 Cd_cmd_step;
extern s32 D_800989C8;
void CdSyncCallback(s32);
s32 Task_sleep(s32);
extern u8 Cd_queue[];

/* Starts the CD library, clears the state words, sets drive mode 0, marks the
   drive idle and empties the sixteen queue entries. */
void Cd_queue_init(void) {
    s32 i;

    while (CdInit() == 0) {}
    D_800988DC = 0;
    D_80098998 = 0;
    D_800988C0 = 0;
    D_80098B42 = 7;
    Cd_mode = 0;
    D_80098AA0 = 0;
    D_800988DC = 0;
    Cd_command_wait(0xE, &Cd_mode, D_80098A98);
    D_80098964 = 1;
    for (i = 0xF0; i >= 0; i -= 0x10) {
        *(s32 *)&Cd_queue[i] = 0;
    }
    Cd_queue_head = (D_80098A84_t *)Cd_queue;
    Cd_queue_end = (CD_CMD *)Cd_queue;
    D_80098828 = 0;
    D_80098968 = 0;
    D_800989C8 = 0;
    Cd_cmd_step = 0;
    D_800988D0 = 0;
}

/* Queue handler for commands 0, 3 and 5: does nothing. With command 0 at the
   head the queue is empty. */
void Cd_cmd_none(void) {}

void Cd_file_read_start(s32 file, s32 dest);
void Cd_mode_set(u8 com);
extern u8 Cd_error_bits;

/* Queue command 1: pauses, sets double speed, reads file arg0 to address arg1
   and leaves the queue when the read is done. Raises error bit 2 after 150
   frames without a sector. */
void Cd_cmd_file_read(void) {
    switch ((u32)Cd_cmd_step) {
    case 0:
        if (D_80098964 == 0) {
            Cd_stream_pause();
        }
        Cd_cmd_step++;
    case 1:
        if (D_80098964 == 0) {
            break;
        }
        Cd_mode_set(0xA0);
        Cd_cmd_step++;
    case 2:
        if (D_80098828 != 0) {
            D_80098828--;
            break;
        }
        Cd_file_read_start(*(s32 *)&Cd_queue_head->p[4], Cd_queue_head->x8);
        D_800988D0 = 0;
        D_80098828 = 0;
        Cd_cmd_step++;
    case 3:
        if (++D_80098828 == 0x96) {
            Cd_error_bits |= 2;
        } else if (D_800988C0 == 0) {
            Cd_queue_pop();
        }
        break;
    }
}

/* Stream control kind 0: does nothing, not even leave the queue. No caller of
   Cd_xa_control passes kind 0. */
void func_8001B63C(void) {}

/* Stream control kind 1, the stop: turns the CD mix down to 1, sets sound flag
   bit 15, pauses the drive, marks the stream state 1 and leaves the queue.
   The switch with a fall-through is needed for the match. */
void Cd_xa_stop(void) {
    s32 i;

    switch (Cd_cmd_step) {
    case 0:
        for (i = 0x7F; i > 0; i--) {
            Cd_mix_set(i);
        }
        D_800AD142[0] |= 0x8000;
        Cd_stream_pause();
        D_800988D0 = 1;
        Cd_cmd_step += 1;
        /* fallthrough */
    case 1:
        if (D_80098964 != 0) {
            D_80098B42 = 1;
            Cd_queue_pop();
        }
        break;
    }
}

/* Stream control kind 2: the same as Cd_xa_stop but leaves stream state 2,
   which makes Cd_cmd_xa skip starting its read. No caller passes kind 2. */
void func_8001B6FC(void) {
    s32 i;

    switch (Cd_cmd_step) {
    case 0:
        for (i = 0x7F; i > 0; i--) {
            Cd_mix_set(i);
        }
        D_800AD142[0] |= 0x8000;
        Cd_stream_pause();
        D_800988D0 = 1;
        Cd_cmd_step += 1;
        /* fallthrough */
    case 1:
        if (D_80098964 != 0) {
            D_80098B42 = 2;
            Cd_queue_pop();
        }
        break;
    }
}

extern u16 D_800AD142[];
extern u16 D_800AD146;
extern u16 D_80098994;
void Cd_queue_pop(void);
void Cd_mix_set(u8);

/* Stream control kind 3: turns the CD mix down, sets sound flag bit 15 and swaps
   the sound record's CD volume between 0 and the value saved last time. Does
   not pause the drive. No caller passes kind 3. */
void func_8001B7B4(void) {
    s32 i;

    for (i = 0x7F; i > 0; i--) {
        Cd_mix_set(i);
    }
    D_800AD142[0] |= 0x8000;
    if (D_800988DC != 0) {
        D_800988DC = 0;
        D_800AD146 = D_80098994;
    } else {
        u16 t = D_800AD146;
        D_800AD146 = 0;
        D_800988DC = 1;
        D_80098994 = t;
    }
    Cd_queue_pop();
}

extern void (*D_80087670[])();

/* Queue command 2, stream control: runs the routine that the head's arg1 picks
   from D_80087670. */
void Cd_cmd_xa_control(void) {
    D_80087670[Cd_queue_head->x8]();
}

extern s32 D_800989B0;
extern u8 Cd_status;
extern s16 D_800AD14E;

/* Queue command 4, XA sound: pauses, sets XA mode and plays file arg0 from
   sector arg1 (channel in its top byte) with arg2 as the end. Once the drive
   reports reading, turns the CD mix up and leaves the queue; error bit 0x10 on
   timeout. */
void Cd_cmd_xa(void) {
    u8 loc[8];
    u8 filter[8];

    switch ((u32)Cd_cmd_step) {
    case 0:
        if (D_80098964 == 0) {
            Cd_stream_pause();
        }
        D_800988D0 = 2;
        Cd_cmd_step++;
    case 1:
        if (D_80098964 == 0) {
            break;
        }
        D_800AD14E = 0x7F;
        Cd_mode_set(0xC8);
        Cd_cmd_step++;
    case 2:
        if (D_80098828 != 0) {
            D_80098828--;
            break;
        }
        D_800988C0 = 0;
        Cd_error_bits = 0;
        D_80098964 = *(volatile u8 *)&D_800988C0;
        if (D_80098B42 != 2) {
            s32 pos;

            filter[0] = 1;
            filter[1] = *((u8 *)Cd_queue_head + 0xB) & 0x1F;
            pos = Cd_file_tbl[*(s32 *)&Cd_queue_head->p[4]][0] + (Cd_queue_head->x8 & 0xFFFFFF);
            D_800989B0 = Cd_file_tbl[*(volatile s32 *)&Cd_queue_head->p[4]][0] + (*(s32 *)((u8 *)Cd_queue_head + 0xC) & 0xFFFFFF);
            CdIntToPos(pos, loc);
            Cd_command_wait(0xD, filter, &D_80098A98_b);
            Cd_command_wait(2, loc, &D_80098A98_b);
            Cd_command_wait(0x1B, 0, &D_80098A98_b);
            D_80098828 = 0;
            Cd_status = D_80098A98[0];
        }
        Cd_cmd_step++;
    case 3:
        if (!(Cd_status & 0x20)) {
            if ((u32)++D_80098828 >= 0x96) {
                Cd_error_bits |= 0x10;
            }
        } else {
            s16 i;

            for (i = 0; i < 0x7F; i++) {
                Cd_mix_set(i);
            }
            D_80098B42 = 0;
            D_800AD142[0] &= 0x7FFF;
            Cd_queue_pop();
        }
        break;
    }
}

/* Queue command 6, loads packed file arg0 from a ring of ten sectors. A header
   sector gives a kind (plain data, images and palettes, sound bank, two kinds
   of block at 0x8013B000) and the sectors after it are copied to where it says.
   Header -1 ends the file. Kinds 2 and 6 have no handling. */
void Cd_cmd_load(void)
{
    typedef struct { s16 x, y, w, h; } Rect_8001BB4C;
    typedef struct { s16 v; } Half_8001BB4C;
    typedef struct { u32 v; } Word_8001BB4C;
    typedef union { s32 word; u8 flag; } Cell_8001BB4C;
    typedef struct {
        u32 size;
        s32 count;
        s32 x;
        s32 y;
        s32 w;
        Cell_8001BB4C h;
        Cell_8001BB4C x18;
        Cell_8001BB4C x1C;
        s32 x20;
        s32 x24;
        u8 pad28[8];
        s32 column;
        s32 row;
    } Load_8001BB4C;
    typedef struct {
        u32 kind;
        s32 size;
        s32 count;
        u32 x;
        u32 y;
        u32 w;
        u32 h;
        s32 x1C;
        s32 x20;
        s32 x24;
        s32 x28;
    } Header_8001BB4C;
    typedef struct { s16 id; u8 bank; u8 pad3; s32 x4; } Vab_8001BB4C;
    typedef struct { u8 pad0[0x1B8]; Vab_8001BB4C vab[5]; u8 pad1E0[0x20]; } Game_8001BB4C;
    typedef struct { u8 id; u8 part; u8 pad2[2]; s32 address; } Seq_8001BB4C;
    extern s32 D_800987A8, Palette_dirty, Sound_flags;
    extern u32 D_80098A54;
    extern Seq_8001BB4C Sound_seq_files[];
    extern u8 D_80098B38[];
    extern u8 Io_buf[];
    extern u16 Palette_buf[];
    extern Rect_8001BB4C D_8009BE48[];
    extern Half_8001BB4C D_8009BE4A, D_8009BE4C, D_8009BE4E;
    extern Load_8001BB4C Cd_load_work;
    extern s32 D_800C5608[];
    extern Cell_8001BB4C D_800C5614, D_800C5618, D_800C561C, D_800C5620;
    extern Word_8001BB4C D_800C5624, D_800C5628, D_800C5634, D_800C5638;
    extern Game_8001BB4C Game_work;
    void Cd_load_start(s32);
    void LoadImage();
    void SsVabClose();
    s16 SsVabOpenHeadSticky();
    s16 SsVabTransBodyPartly();
    s16 SsVabTransCompleted();
    void Mem_copy_words();
    void func_800176A4();
    void func_800176DC();
    void Sound_seq_stop_all();
#define SECTOR (Io_buf + (D_800987A8 << 11))
#define PALETTE_ROW(y) ((y) + (((y) & 0x100) >> 4) - (((y) & 0x100) + 0xF0))
    u8 *sector;
    u8 *from;
    Header_8001BB4C *header;
    Rect_8001BB4C *rect;
    u32 kind;

    switch ((u32)Cd_cmd_step) {
    case 0:
        if (D_80098964 == 0) {
            Cd_stream_pause();
        }
        Cd_cmd_step++;
    case 1:
        if (D_80098964 == 0) {
            break;
        }
        Cd_mode_set(0xA0);
        Cd_cmd_step++;
    case 2:
        if (D_80098828 != 0) {
            D_80098828--;
            break;
        }
        Cd_load_start(*(s32 *)&Cd_queue_head->p[4]);
        D_800988D0 = 0;
        D_800987A8 = 0;
        D_80098828 = 0;
        Cd_cmd_step++;
    case 3:
        if (++D_80098828 == 0x96) {
            Cd_error_bits |= 2;
            break;
        }
        while (D_80098B38[D_800987A8] == 1) {
            switch ((u32)D_800989C8) {
            case 0:
                sector = SECTOR;
                kind = ((Header_8001BB4C *)sector)->kind;
                D_80098A54 = kind;
                if (kind == -1) {
                    Cd_cmd_step = 4;
                    return;
                }
                Cd_load_work.size = ((Header_8001BB4C *)sector)->size;
                Cd_load_work.count = ((Header_8001BB4C *)sector)->count;
                header = (Header_8001BB4C *)sector;
                switch (kind) {
                case 0:
                    Cd_load_work.x = header->x;
                    Cd_load_work.count--;
                    break;
                case 1:
                    Cd_load_work.x = header->x;
                    Cd_load_work.y = header->y;
                    Cd_load_work.w = header->w;
                    Cd_load_work.h.word = header->h;
                    Cd_load_work.x18.word = header->x1C;
                    Cd_load_work.x1C.word = header->x20;
                    Cd_load_work.x20 = header->x24;
                    Cd_load_work.x24 = header->x28;
                    Cd_load_work.column = Cd_load_work.row = 0;
                    rect = D_8009BE48;
                    if (Cd_load_work.x != -1) {
                        if (header->x < 0x140) {
                            func_800176A4(sector + 0x100, &Palette_buf[header->x + (PALETTE_ROW(header->y) << 8)], ((header->h * header->w) >> 4) * 2);
                            Palette_dirty |= 1 << PALETTE_ROW(header->y);
                        } else {
                            rect->x = header->x;
                            D_8009BE4A.v = header->y;
                            D_8009BE4C.v = header->w;
                            D_8009BE4E.v = header->h;
                            LoadImage(rect, sector + 0x100);
                        }
                    }
                    rect->w = 0x20;
                    rect->h = 0x20;
                    D_800C5608[0]--;
                    break;
                case 2:
                case 6:
                    break;
                case 3:
                    Cd_load_work.x = header->x;
                    Cd_load_work.y = header->y;
                    Cd_load_work.w = header->w;
                    Cd_load_work.h.word = header->h;
                    Cd_load_work.column = Cd_load_work.row = 0;
                    D_8009BE4C.v = 0x20;
                    D_8009BE4E.v = 0x20;
                    break;
                case 4:
                case 9:
                case 10:
                    if (header->x < 0x100) {
                        func_800176A4(sector + 0x100, &Palette_buf[header->x + (PALETTE_ROW(header->y) << 8)], ((header->h * header->w) >> 4) * 2);
                        Palette_dirty |= 1 << PALETTE_ROW(header->y);
                    } else {
                        rect = D_8009BE48;
                        rect->x = header->x;
                        D_8009BE4A.v = header->y;
                        if (D_80098A54 != 10) {
                            D_8009BE4C.v = header->w;
                            D_8009BE4E.v = header->h;
                        } else {
                            u32 area = header->w * header->h;

                            D_8009BE4C.v = 0x40;
                            D_8009BE4E.v = area >> 6;
                        }
                        LoadImage(rect, sector + 0x100);
                    }
                    D_800989C8 = 0;
                    goto next;
                case 5:
                    Cd_load_work.x = header->x;
                    Cd_load_work.y = header->y;
                    Cd_load_work.w = header->w;
                    Cd_load_work.h.word = header->h;
                    Cd_load_work.x18.word = header->x * 0x1820 + 0x8014B000;
                    Cd_load_work.x1C.flag = 1;
                    if (header->x == 4) {
                        if (Game_work.vab[4].bank == header->y) {
                            Cd_load_work.x1C.flag = 0;
                        }
                        if (Sound_flags & 0x800) {
                            Cd_load_work.x1C.flag = 1;
                            Sound_seq_stop_all();
                        }
                    }
                    if (D_800C5620.flag == 1) {
                        Game_work.vab[header->x].bank = header->y;
                        Game_work.vab[header->x].x4 = header->w;
                        if (Game_work.vab[header->x].id != -1) {
                            SsVabClose(Game_work.vab[header->x].id);
                        }
                    }
                    D_800C5608[0]--;
                    break;
                case 7:
                    D_800C5614.word = Sound_seq_files[header->x].address = header->w + 0x8013B000;
                    D_800C5618.flag = 0;
                    if (Sound_seq_files[header->x].id != header->y) {
                        Sound_seq_files[header->x].id = header->y;
                        D_800C5618.flag = 1;
                    }
                    break;
                case 8:
                    D_800C5618.word = Sound_seq_files[header->x].address = header->h + 0x8013B000;
                    D_800C561C.flag = 0;
                    if (Sound_seq_files[header->x].id != header->y) {
                        Sound_seq_files[header->x].id = header->y;
                        Sound_seq_files[header->x].part = header->w;
                        D_800C561C.flag = 1;
                    }
                    break;
                }
                D_800989C8 = D_80098A54 + 1;
                break;
            case 1:
                if (Cd_load_work.size >= 0x800) {
                    func_800176DC(SECTOR, Cd_load_work.x, 0x40);
                    Cd_load_work.size -= 0x800;
                    Cd_load_work.x += 0x800;
                } else {
                    from = SECTOR;
                    sector = (u8 *)Cd_load_work.x;
                    while (Cd_load_work.size != 0) {
                        *sector++ = *from++;
                        Cd_load_work.size--;
                    }
                }
                if (--D_800C5608[0] == 0) {
                    D_800989C8 = 0;
                }
                break;
            case 2:
                rect = D_8009BE48;
                rect->x = D_800C561C.word + (D_800C5634.v << 5);
                D_8009BE4A.v = D_800C5620.word + (D_800C5638.v << 5);
                LoadImage(rect, SECTOR);
                if (++D_800C5634.v == D_800C5624.v >> 5) {
                    D_800C5634.v = 0;
                    if (++D_800C5638.v == D_800C5628.v >> 5) {
                        D_800989C8 = 0;
                    }
                }
                break;
            case 3:
            case 5:
            case 7:
                break;
            case 4:
                rect = D_8009BE48;
                rect->x = Cd_load_work.x + (Cd_load_work.column << 5);
                D_8009BE4A.v = Cd_load_work.y + (Cd_load_work.row << 5);
                LoadImage(rect, SECTOR);
                if (++Cd_load_work.column == Cd_load_work.w) {
                    Cd_load_work.column = 0;
                    if (++Cd_load_work.row == Cd_load_work.h.word) {
                        D_800989C8 = 0;
                    }
                }
                break;
            case 6:
                if (Cd_load_work.x1C.flag == 0) {
                    if (--Cd_load_work.count == 0) {
                        D_800989C8 = 0;
                    }
                } else if (Cd_load_work.h.word >= 0x800) {
                    func_800176DC(SECTOR, Cd_load_work.x18.word, 0x40);
                    Cd_load_work.x18.word += 0x800;
                    Cd_load_work.h.word -= 0x800;
                } else if (Cd_load_work.h.word != 0) {
                    Mem_copy_words(SECTOR, Cd_load_work.x18.word, Cd_load_work.h.word / 4);
                    Cd_load_work.h.word = 0;
                    Game_work.vab[Cd_load_work.x].id = SsVabOpenHeadSticky(Cd_load_work.x * 0x1820 + 0x8014B000, (s16)Cd_load_work.x, Cd_load_work.w);
                } else {
                    if (SsVabTransBodyPartly(SECTOR, 0x800, Game_work.vab[Cd_load_work.x].id) == Game_work.vab[Cd_load_work.x].id) {
                        D_800989C8 = 0;
                    }
                    SsVabTransCompleted(1);
                }
                break;
            case 8:
                if (Cd_load_work.size >= 0x800) {
                    if (Cd_load_work.h.flag != 0) {
                        func_800176DC(SECTOR, Cd_load_work.w, 0x40);
                    }
                    Cd_load_work.size -= 0x800;
                    Cd_load_work.w += 0x800;
                } else {
                    if (Cd_load_work.h.flag != 0) {
                        from = SECTOR;
                        sector = (u8 *)Cd_load_work.w;
                        while (Cd_load_work.size != 0) {
                            *sector++ = *from++;
                            Cd_load_work.size--;
                        }
                    }
                    D_800989C8 = 0;
                }
                break;
            case 9:
                if (Cd_load_work.size >= 0x800) {
                    if (Cd_load_work.x18.flag != 0) {
                        func_800176DC(SECTOR, Cd_load_work.h.word, 0x40);
                    }
                    Cd_load_work.size -= 0x800;
                    Cd_load_work.h.word += 0x800;
                } else {
                    if (Cd_load_work.x18.flag != 0) {
                        from = SECTOR;
                        sector = (u8 *)Cd_load_work.h.word;
                        while (Cd_load_work.size != 0) {
                            *sector++ = *from++;
                            Cd_load_work.size--;
                        }
                    }
                    D_800989C8 = 0;
                }
                break;
            }
        next:
            D_80098B38[D_800987A8] = 0;
            if (++D_800987A8 == 10) {
                D_800987A8 = 0;
            }
        }
        break;
    case 4:
        Cd_queue_pop();
        break;
    }
#undef SECTOR
#undef PALETTE_ROW
}

/* CD sync callback for the seek: moves the queue command to its next step and
   removes itself. */
void Cd_seek_callback(void) {
    Cd_cmd_step += 1;
    CdSyncCallback(0);
}

void Cd_command(u8, u8 *, u8 *);

/* Queue command 7: pauses, seeks to sector arg1 and leaves the queue when the
   drive answers. Raises error bit 2 after 150 frames. */
void Cd_cmd_seek(void) {
    u8 pos[8];

    switch ((u32)Cd_cmd_step) {
    case 0:
        if (D_80098964 == 0) {
            Cd_stream_pause();
        }
        Cd_cmd_step++;
    case 1:
        if (D_80098964 == 0) {
            break;
        }
        D_800988D0 = 0;
        CdSyncCallback((s32)Cd_seek_callback);
        CdIntToPos(Cd_queue_head->x8, pos);
        Cd_command(0x16, pos, D_80098A98);
        D_80098828 = 0;
        Cd_cmd_step++;
    case 2:
        if (++D_80098828 == 0x96) {
            Cd_error_bits |= 2;
        }
        break;
    case 3:
        Cd_queue_pop();
        break;
    }
}

/* Per-frame disc update. Resets the drive after an error, so the head command
   starts over; at the end of an XA clip pauses or queues it again; then runs
   the head command's handler. */
void Cd_queue_update(void) {
    extern s32 (*D_80087680[])();
    extern s32 D_800989B8;
    extern s32 D_800989C0;
    extern u32 D_800989D8;
    extern u8 D_80098A9D;
    void CdReadyCallback(s32);
    s32 CdReset();
    s32 CdPosToInt(void *);
    void Cd_xa_play();

    if (Cd_error_bits != 0) {
        D_80098964 = 0;
        Cd_mode = 0;
        Cd_error_bits = 0;
        D_800989C8 = 0;
        Cd_cmd_step = 0;
        CdSyncCallback(0);
        CdReadyCallback(0);
        while (CdReset(0) == 0) {}
    }
    if (D_800988D0 == 2) {
        Cd_command_wait(1, 0, &D_80098A98_b);
        Cd_status = D_80098A98[0];
        if (Cd_status & 0x20) {
            Cd_command_wait(0x11, 0, &D_80098A98_b);
            D_800989D8 = CdPosToInt(&D_80098A9D);
            if (D_800989D8 >= (u32)D_800989B0) {
                if (D_800989C0 & 0x40000000) {
                    Cd_xa_play(D_800989B8);
                } else {
                    Cd_stream_pause();
                }
            }
        }
    }
    D_80087680[*(s32 *)Cd_queue_head]();
}

/* Removes the head of the disc queue: moves every entry down one and clears both
   step counters. The field-by-field copy is needed for the match. */
void Cd_queue_pop(void) {
    CD_CMD *dst = (CD_CMD *)Cd_queue;
    if (dst->cmd != 0) {
        do {
            dst->cmd = dst[1].cmd;
            dst->arg0 = dst[1].arg0;
            dst->arg1 = dst[1].arg1;
            dst->arg2 = dst[1].arg2;
            dst++;
        } while (dst->cmd != 0);
    }
    dst->cmd = 0;
    D_800989C8 = 0;
    Cd_cmd_step = 0;
    Cd_queue_end--;
}

extern u8 Cd_error_bits;
extern u16 D_800AD142[];
extern u8 D_800988D0;
extern u8 Cd_status;
void Cd_mix_set(u8);
void CdReadyCallback(s32);
void Cd_pause_callback();
void Cd_command(u8, u8 *, u8 *);

/* Clears the error bits, removes the ready callback and pauses the drive, with
   Cd_pause_callback as the answer callback. No caller found. */
void func_8001CB30(void) {
    Cd_error_bits = 0;
    CdReadyCallback(0);
    CdSyncCallback((s32)Cd_pause_callback);
    Cd_command(9, 0, D_80098A98);
}

/* Stops the current read: turns the CD mix down to 1, sets sound flag bit 15,
   clears errors and status and pauses the drive (Cd_pause_callback takes the
   answer). */
void Cd_stream_pause(void) {
    s32 i;
    for (i = 0x7F; i > 0; i--) {
        Cd_mix_set(i);
    }
    Cd_error_bits = 0;
    D_800AD142[0] |= 0x8000;
    CdReadyCallback(0);
    CdSyncCallback((s32)Cd_pause_callback);
    Cd_command(9, 0, D_80098A98);
    D_800988D0 = 0;
    Cd_status = 0;
}

extern u8 D_80098964;

/* CD sync callback for a pause: on "complete" (2) marks the drive idle and the
   read finished, otherwise raises error bit 8. Old-style definition, needed
   because the earlier declaration has no parameter list. */
void Cd_pause_callback(result) /* K&R: the forward decl above is unprototyped */
u8 result;
{
    CdSyncCallback(0);
    if (result == 2) {
        D_80098964 = 1;
        D_800988C0 = 0;
    } else {
        Cd_error_bits |= 8;
        D_800988C0 = 0x80;
    }
}

/* Starts reading file number `file` straight to memory at `dest`, with
   Cd_file_read_callback taking the sectors. D_80098A98_b is a one-byte alias of
   D_80098A98, needed so its address is built again at each use. */
void Cd_file_read_start(s32 file, s32 dest) {
    s32 lba;

    D_800988C0 = 1;
    D_80098B42 = 7;
    Cd_error_bits = 0;
    D_80098828 = 0;
    D_80098964 = 0;
    lba = Cd_file_tbl[file][0];
    D_80098A7C = lba;
    CdIntToPos(lba, &D_80098814);
    D_800987A4 = dest;
    D_8009881C = Cd_file_tbl[file][1];
    CdReadyCallback((s32)Cd_file_read_callback);
    Cd_command_wait(2, &D_80098814, &D_80098A98_b);
    Cd_command_wait(6, 0, &D_80098A98_b);
}

extern u8 Io_buf[];
void CdGetSector(void *, s32);
s32 CdPosToInt(void *);

/* CD ready callback for a straight file read: checks each sector's position (and
   the file's first word against the file table), copies it to the destination
   and pauses after the last byte. Errors: 0x40, 0x20, 4. */
void Cd_file_read_callback(status)
u8 status;
{
    s32 flags;

    D_80098828 = 0;
    if (status == 1) {
        s32 pos;

        CdGetSector(Io_buf, 3);
        pos = CdPosToInt(Io_buf);
        if (pos != D_80098A7C) {
            flags = Cd_error_bits | 0x40;
            goto fail;
        }
        D_80098A7C = pos + 1;
        if (D_8009881C >= 0x800) {
            CdGetSector((u8 *)D_800987A4, 0x200);
            if (D_800989C8 == 0) {
                if (Cd_file_tbl[*(s32 *)&Cd_queue_head->p[4]][2] != *(s32 *)D_800987A4) {
                    flags = Cd_error_bits | 0x20;
            goto fail;
                }
                D_800989C8 = status;
            }
            D_8009881C -= 0x800;
            if (D_8009881C == 0) {
                CdReadyCallback(0);
                CdSyncCallback((s32)Cd_pause_callback);
                Cd_command(9, 0, D_80098A98);
            } else {
                D_800987A4 += 0x800;
            }
        } else {
            u8 *src;
            s32 count;

            CdGetSector(Io_buf, 0x200);
            src = Io_buf;
            for (count = D_8009881C; count != 0; count--) {
                *(u8 *)D_800987A4 = *src++;
                D_800987A4++;
            }
            CdSyncCallback((s32)Cd_pause_callback);
            Cd_command(9, 0, D_80098A98);
            goto stop;
        }
    } else {
        flags = Cd_error_bits | 4;
    fail:
        Cd_error_bits = flags;
        D_800988C0 = 0x80;
    stop:
        CdReadyCallback(0);
    }
}

extern void Cd_load_callback();
extern u8 D_80098B41, D_80098B42, D_80098814;
extern s32 D_80098828, D_80098998, D_80098A7C, D_8009881C;

/* Starts reading file number `file` into the ten-sector ring for the loader:
   empties the ring and issues ReadN with Cd_load_callback as ready callback. */
void Cd_load_start(s32 file) {
    s32 i = 9;
    u8 *full = &D_80098B41;
    s32 lba;
    do { *full = 0; full--; } while (--i >= 0);
    D_800988C0 = 1;
    D_80098B42 = 7;
    Cd_error_bits = 0;
    D_80098828 = 0;
    D_80098964 = 0;
    D_80098998 = 0;
    lba = Cd_file_tbl[file][0];
    D_80098A7C = lba;
    CdIntToPos(lba, &D_80098814);
    D_8009881C = Cd_file_tbl[file][1];
    CdReadyCallback((s32)Cd_load_callback);
    Cd_command_wait(6, &D_80098814, D_80098A98);
}

extern u8 D_80098B38[];

/* CD ready callback for the loader: checks each sector's position, stores it in
   the next ring slot and pauses after the last one. A full ring (error 1), a
   wrong position (0x40) or a drive error (4) stops the read. */
void Cd_load_callback(status)
u8 status;
{
    s32 flags;

    D_80098828 = 0;
    if (status == 1) {
        if (D_80098B38[D_80098998] == 0) {
            s32 pos;

            CdGetSector(&Io_buf[D_80098998 << 11], 3);
            pos = CdPosToInt(&Io_buf[D_80098998 << 11]);
            if (pos != D_80098A7C) {
                flags = Cd_error_bits | 0x40;
                goto fail;
            }
            D_80098A7C = pos + 1;
            CdGetSector(&Io_buf[D_80098998 << 11], 0x200);
            D_80098B38[D_80098998] = 1;
            D_80098998++;
            if (D_80098998 == 10) {
                D_80098998 = 0;
            }
            D_8009881C -= 0x800;
            if (D_8009881C <= 0) {
                CdReadyCallback(0);
                Cd_command(9, 0, D_80098A98);
                CdSyncCallback((s32)Cd_pause_callback);
            }
        } else {
            D_800988C0 = 0x80;
            Cd_error_bits |= 1;
            goto stop;
        }
    } else {
        flags = Cd_error_bits | 4;
    fail:
        Cd_error_bits = flags;
        D_800988C0 = 0x80;
    stop:
        CdReadyCallback(0);
        CdSyncCallback((s32)Cd_pause_callback);
        Cd_command(9, 0, D_80098A98);
    }
}

s32 CdSync(s32, u8 *);
s32 CdControl(u8, u8 *, u8 *);
s32 CdControlB(u8, u8 *, u8 *);

/* Waits for CdSync, then sends a drive command with CdControl until accepted;
   does not wait for the command to finish. */
void Cd_command(u8 com, u8 *param, u8 *result) {
    while (CdSync(1, result) == 0) {}
    while (CdControl(com, param, result) == 0) {}
}

/* Like Cd_command but with CdControlB, which also waits for the command to
   finish. */
void Cd_command_wait(u8 com, u8 *param, u8 *result) {
    while (CdSync(1, result) == 0) {}
    while (CdControlB(com, param, result) == 0) {}
}

/* Sets the drive mode if it differs from the current one. When the speed bit
   changes, leaves 2 in D_80098828 for the caller to count down first. */
void Cd_mode_set(u8 mode) {
    u8 old = Cd_mode;
    D_80098828 = 0;
    if (old != mode) {
        if ((old & 0x80) != (mode & 0x80)) {
            D_80098828 = 2;
        }
        Cd_mode = mode;
        Cd_command_wait(0xE, &Cd_mode, D_80098A98);
    }
}

extern u8 Sound_work[];
extern u8 D_800AD154;
extern u8 D_800AD155;
extern u8 D_800AD156;
extern u8 D_800AD157;
void CdMix(u8*);

/* Sets the CD audio mix to `volume`: left to left and right to right, or, with
   bit 0 of the sound flags set, each channel to both sides. */
void Cd_mix_set(u8 volume) {
    u8 *sound = Sound_work;
    if (D_800AD142[0] & 1) {
        D_800AD154 = volume;
        D_800AD155 = volume;
        D_800AD156 = volume;
        D_800AD157 = volume;
    } else {
        D_800AD154 = volume;
        D_800AD155 = 0;
        D_800AD156 = volume;
        D_800AD157 = 0;
    }
    CdMix(sound + 0x14);
}

/* Queues command 4 (XA sound) with a file and start word given directly. The
   end word is left as it was. No caller found. */
void func_8001D414(s32 file, s32 start) {
    CD_CMD *p = Cd_queue_end;
    p->cmd = 4;
    p->arg0 = file;
    p->arg1 = start;
    Cd_queue_end = p + 1;
}

/* Queues command 6: load packed file number `file` (CD_COMB) and unpack it to
   where its headers say. Returns at once. */
void Cd_read_comb(s32 file) {
    CD_CMD *p = Cd_queue_end;
    p->cmd = 6;
    p->arg0 = file;
    Cd_queue_end = p + 1;
}

/* Queues command 1: read file number `file` unchanged to memory at `dest`.
   No caller found. */
void Cd_file_read(s32 file, s32 dest) {
    CD_CMD *p = Cd_queue_end;
    p->cmd = 1;
    p->arg0 = file;
    p->arg1 = dest;
    Cd_queue_end = p + 1;
}

/* Queues command 2, control of the streamed XA sound; `kind` picks the routine.
   All calls found pass 1, stop (one, in ST02, leaves out the third argument).
   A stop first drops stops already waiting behind the head.
   arg0 and arg2 are stored but no routine reads them. Copy loop shape is for
   the match. */
void Cd_xa_control(s32 arg0, s32 kind, s32 arg2) {
    CD_CMD *q;
    CD_CMD *dst;
    CD_CMD *end;
    CD_CMD *p;

    if (kind == 1) {
        for (q = (CD_CMD *)Cd_queue + 1; q < Cd_queue_end; q++) {
            if (q->cmd == 2 && q->arg1 == 1) {
                end = Cd_queue_end;
                for (dst = q; dst + 1 < end; dst++) {
                    dst->cmd = dst[1].cmd;
                    dst->arg0 = dst[1].arg0;
                    dst->arg1 = dst[1].arg1;
                    dst->arg2 = dst[1].arg2;
                }
                Cd_queue_end--;
            }
        }
    }
    p = Cd_queue_end;
    p->cmd = 2;
    p->arg0 = arg0;
    p->arg1 = kind;
    p->arg2 = arg2;
    Cd_queue_end = p + 1;
}

/* Queues the XA sound clip `id`. Message scripts and scenes use it, for clips of
   a few seconds to about five minutes, worked out from their sector counts.
   Bits 28-29 of the id are the bank, 16-27 the group, 0-15 the clip; bit 30
   plays it again each time it ends. Also saves the id, and the head entry's two
   words (this clip's only if the queue was empty), for that repeat. */
void Cd_xa_play(u32 id)
{
    typedef struct { s32 start; s32 end; } Entry_8001D58C;
    typedef struct { s32 cmd; s32 file; s32 start; s32 end; } Cmd_8001D58C;
    extern s32 *D_80088F9C[];
    extern s32 **D_80088EF8[];
    extern struct { u32 id; s32 start; s32 end; } D_800989B8;
    Cmd_8001D58C *cmd;
    Entry_8001D58C *entry;
    s32 *table;
    u32 bank;
    u32 group;
    u32 repeat;

    cmd = (Cmd_8001D58C *)Cd_queue_end;
    D_800989B8.id = id;
    cmd->cmd = 4;
    bank = (id >> 28) & 3;
    group = (id << 4) >> 20;
    repeat = id & 0x40000000;
    id &= 0xFFFF;
    table = D_80088F9C[bank];
    cmd->file = table[group];
    table = D_80088EF8[bank][group];
    /* id now holds the clip number; a clip entry is 8 bytes. */
    entry = (Entry_8001D58C *)((id << 3) + (s32)table);
    cmd->start = entry->start;
    cmd->end = entry->end | repeat;
    D_800989B8.start = ((Cmd_8001D58C *)Cd_queue_head)->start;
    D_800989B8.end = ((Cmd_8001D58C *)Cd_queue_head)->end;
    Cd_queue_end = (CD_CMD *)(cmd + 1);
}

/* Queues a seek to the start of XA clip `id` (numbered as in Cd_xa_play),
   without playing it. Takes all of bits 28-31 as the bank, so bit 30 must be
   clear. */
void Cd_xa_seek(u32 id)
{
    extern s32 *D_80088F9C[];
    extern s32 **D_80088EF8[];
    void Cd_sector_seek(s32);
    u32 bank = id >> 28;
    u32 group = (id << 4) >> 20;
    s32 *table;
    s32 file;

    id &= 0xFFFF;
    table = D_80088F9C[bank];
    file = table[group];
    table = D_80088EF8[bank][group];
    Cd_sector_seek(Cd_file_tbl[file][0] + (table[id * 2] & 0xFFFFFF));
}

/* Queues command 7, a seek to disc sector `sector`, after dropping a seek already
   waiting behind the head. For the match the copy must be field by field and
   the queue end read directly in both loops. */
void Cd_sector_seek(s32 sector) {
    CD_CMD *entry;
    CD_CMD *dst;
    CD_CMD *tail;

    for (entry = (CD_CMD *)(Cd_queue + 0x10); entry < Cd_queue_end; entry++) {
        if (entry->cmd == 7) {
            for (dst = entry; dst + 1 < Cd_queue_end; dst++) {
                dst->cmd = dst[1].cmd;
                dst->arg0 = dst[1].arg0;
                dst->arg1 = dst[1].arg1;
                dst->arg2 = dst[1].arg2;
            }
            Cd_queue_end--;
        }
    }
    tail = Cd_queue_end;
    tail->cmd = 7;
    tail->arg1 = sector;
    Cd_queue_end = tail + 1;
}

void Cd_sector_seek(s32);
extern s32 Cd_file_tbl[][3];

/* Queues a seek to the start of file number `file`. Callers use it ahead of
   loading that file. */
void Cd_file_seek(s32 file) {
    Cd_sector_seek(Cd_file_tbl[file][0]);
}

/* Waits, one frame at a time, until the disc queue is empty. Does the same as
   Cd_read_wait. */
void Cd_queue_wait(void) {
    while (Cd_queue_end != (CD_CMD *)Cd_queue) {
        Task_sleep(1);
    }
}

/* Non-zero while anything is in the disc queue. */
s32 Cd_read_sync2(void) {
    return Cd_queue_end != (CD_CMD *)Cd_queue;
}
