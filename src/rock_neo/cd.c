#include "common.h"
#include "memory_map.h"

/* The disc queue. Entries of four words sit at Cd_queue; Cd_queue_end
   is the next free one and Cd_queue_head points at the head. Cd_queue_update runs
   the head's handler from Cd_cmd_func_tbl once a frame: 1 read a file to memory,
   2 stream control, 4 XA sound, 6 load a packed file, 7 seek; 0, 3 and 5 do
   nothing. Cd_file_tbl is the file table: start sector, byte size, first word. */

extern s32 CdInit(void);

extern void Cd_command_wait(u8, u8 *, u8 *);

extern u8 Cd_read_busy;

extern u8 Cd_volume_muted;

extern u8 Cd_mode;

extern u8 D_80098AA0;

extern u8 Cd_result[];

extern s32 Cd_wait_count;

extern s32 D_80098968;

extern s32 Cd_ring_write_no;

/* The head entry seen as bytes: p[4..7] is arg0, then arg1. */
typedef struct { u8 p[8]; s32 arg1; } D_80098A84_t;

extern D_80098A84_t *Cd_queue_head;

extern void CdIntToPos(s32, u8 *);

extern void Cd_file_read_callback();

extern s32 Cd_file_tbl[][3];

extern u8 Cd_read_loc;

extern s32 Cd_wait_count, Cd_file_lba, Cd_read_size, Cd_read_dest;

extern u8 D_80098A98_b __asm__("Cd_result");

extern u16 Sound_state_flags[];
extern u8 Cd_stream_state;
extern u8 Cd_drive_idle;
extern u8 Cd_xa_state;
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
extern s32 Cd_sub_step;
void CdSyncCallback(s32);
s32 Task_sleep(s32);
extern u8 Cd_queue[];

/* Starts the CD library, clears the state words, sets drive mode 0, marks the
   drive idle and empties the sixteen queue entries. */
void Cd_queue_init(void) {
    s32 i;

    while (CdInit() == 0) {}
    Cd_volume_muted = 0;
    Cd_ring_write_no = 0;
    Cd_read_busy = 0;
    Cd_xa_state = 7;
    Cd_mode = 0;
    D_80098AA0 = 0;
    Cd_volume_muted = 0;
    Cd_command_wait(0xE, &Cd_mode, Cd_result);
    Cd_drive_idle = 1;
    for (i = 0xF0; i >= 0; i -= 0x10) {
        *(s32 *)&Cd_queue[i] = 0;
    }
    Cd_queue_head = (D_80098A84_t *)Cd_queue;
    Cd_queue_end = (CD_CMD *)Cd_queue;
    Cd_wait_count = 0;
    D_80098968 = 0;
    Cd_sub_step = 0;
    Cd_cmd_step = 0;
    Cd_stream_state = 0;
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
        if (Cd_drive_idle == 0) {
            Cd_stream_pause();
        }
        Cd_cmd_step++;
    case 1:
        if (Cd_drive_idle == 0) {
            break;
        }
        Cd_mode_set(0xA0);
        Cd_cmd_step++;
    case 2:
        if (Cd_wait_count != 0) {
            Cd_wait_count--;
            break;
        }
        Cd_file_read_start(*(s32 *)&Cd_queue_head->p[4], Cd_queue_head->arg1);
        Cd_stream_state = 0;
        Cd_wait_count = 0;
        Cd_cmd_step++;
    case 3:
        if (++Cd_wait_count == 0x96) {
            Cd_error_bits |= 2;
        } else if (Cd_read_busy == 0) {
            Cd_queue_pop();
        }
        break;
    }
}

/* Stream control kind 0: does nothing, not even leave the queue. No caller of
   Cd_xa_control passes kind 0. */
void Cd_xa_control_none(void) {}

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
        Sound_state_flags[0] |= 0x8000;
        Cd_stream_pause();
        Cd_stream_state = 1;
        Cd_cmd_step += 1;
        /* fallthrough */
    case 1:
        if (Cd_drive_idle != 0) {
            Cd_xa_state = 1;
            Cd_queue_pop();
        }
        break;
    }
}

/* Stream control kind 2: the same as Cd_xa_stop but leaves stream state 2,
   which makes Cd_cmd_xa skip starting its read. No caller passes kind 2. */
void Cd_xa_stop_hold(void) {
    s32 i;

    switch (Cd_cmd_step) {
    case 0:
        for (i = 0x7F; i > 0; i--) {
            Cd_mix_set(i);
        }
        Sound_state_flags[0] |= 0x8000;
        Cd_stream_pause();
        Cd_stream_state = 1;
        Cd_cmd_step += 1;
        /* fallthrough */
    case 1:
        if (Cd_drive_idle != 0) {
            Cd_xa_state = 2;
            Cd_queue_pop();
        }
        break;
    }
}

extern u16 Sound_state_flags[];
extern u16 Sound_cd_volume;
extern u16 Cd_volume_saved;
void Cd_queue_pop(void);
void Cd_mix_set(u8);

/* Stream control kind 3: turns the CD mix down, sets sound flag bit 15 and swaps
   the sound record's CD volume between 0 and the value saved last time. Does
   not pause the drive. No caller passes kind 3. */
void Cd_xa_mute_toggle(void) {
    s32 i;

    for (i = 0x7F; i > 0; i--) {
        Cd_mix_set(i);
    }
    Sound_state_flags[0] |= 0x8000;
    if (Cd_volume_muted != 0) {
        Cd_volume_muted = 0;
        Sound_cd_volume = Cd_volume_saved;
    } else {
        u16 t = Sound_cd_volume;
        Sound_cd_volume = 0;
        Cd_volume_muted = 1;
        Cd_volume_saved = t;
    }
    Cd_queue_pop();
}

extern void (*Cd_xa_control_tbl[])();

/* Queue command 2, stream control: runs the routine that the head's arg1 picks
   from Cd_xa_control_tbl. */
void Cd_cmd_xa_control(void) {
    Cd_xa_control_tbl[Cd_queue_head->arg1]();
}

extern s32 Cd_xa_end_sector;
extern u8 Cd_status;
extern s16 Sound_cd_fade;

/* Queue command 4, XA sound: pauses, sets XA mode and plays file arg0 from
   sector arg1 (channel in its top byte) with arg2 as the end. Once the drive
   reports reading, turns the CD mix up and leaves the queue; error bit 0x10 on
   timeout. */
void Cd_cmd_xa(void) {
    u8 loc[8];
    u8 filter[8];

    switch ((u32)Cd_cmd_step) {
    case 0:
        if (Cd_drive_idle == 0) {
            Cd_stream_pause();
        }
        Cd_stream_state = 2;
        Cd_cmd_step++;
    case 1:
        if (Cd_drive_idle == 0) {
            break;
        }
        Sound_cd_fade = 0x7F;
        Cd_mode_set(0xC8);
        Cd_cmd_step++;
    case 2:
        if (Cd_wait_count != 0) {
            Cd_wait_count--;
            break;
        }
        Cd_read_busy = 0;
        Cd_error_bits = 0;
        Cd_drive_idle = *(volatile u8 *)&Cd_read_busy;
        if (Cd_xa_state != 2) {
            s32 pos;

            filter[0] = 1;
            filter[1] = *((u8 *)Cd_queue_head + 0xB) & 0x1F;
            pos = Cd_file_tbl[*(s32 *)&Cd_queue_head->p[4]][0] + (Cd_queue_head->arg1 & 0xFFFFFF);
            Cd_xa_end_sector = Cd_file_tbl[*(volatile s32 *)&Cd_queue_head->p[4]][0] + (*(s32 *)((u8 *)Cd_queue_head + 0xC) & 0xFFFFFF);
            CdIntToPos(pos, loc);
            Cd_command_wait(0xD, filter, &D_80098A98_b);
            Cd_command_wait(2, loc, &D_80098A98_b);
            Cd_command_wait(0x1B, 0, &D_80098A98_b);
            Cd_wait_count = 0;
            Cd_status = Cd_result[0];
        }
        Cd_cmd_step++;
    case 3:
        if (!(Cd_status & 0x20)) {
            if ((u32)++Cd_wait_count >= 0x96) {
                Cd_error_bits |= 0x10;
            }
        } else {
            s16 i;

            for (i = 0; i < 0x7F; i++) {
                Cd_mix_set(i);
            }
            Cd_xa_state = 0;
            Sound_state_flags[0] &= 0x7FFF;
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
    extern s32 Cd_load_sector_index, Palette_dirty, Sound_flags;
    extern u32 Cd_load_kind;
    extern Seq_8001BB4C Sound_seq_files[];
    extern u8 Cd_ring_full[];
    extern u8 Io_buf[];
    extern u16 Palette_buf[];
    extern Rect_8001BB4C Cd_load_rect[];
    extern Half_8001BB4C Cd_load_rect_y, Cd_load_rect_w, Cd_load_rect_h;
    extern Load_8001BB4C Cd_load_work;
    extern s32 Cd_load_sectors_left[];
    extern Cell_8001BB4C Cd_load_seq_address, Cd_load_seq_new, Cd_load_image_x, Cd_load_image_y;
    extern Word_8001BB4C Cd_load_image_width, Cd_load_image_height, Cd_load_tile_column, Cd_load_tile_row;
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
#define SECTOR (Io_buf + (Cd_load_sector_index << 11))
#define PALETTE_ROW(y) ((y) + (((y) & 0x100) >> 4) - (((y) & 0x100) + 0xF0))
    u8 *sector;
    u8 *from;
    Header_8001BB4C *header;
    Rect_8001BB4C *rect;
    u32 kind;

    switch ((u32)Cd_cmd_step) {
    case 0:
        if (Cd_drive_idle == 0) {
            Cd_stream_pause();
        }
        Cd_cmd_step++;
    case 1:
        if (Cd_drive_idle == 0) {
            break;
        }
        Cd_mode_set(0xA0);
        Cd_cmd_step++;
    case 2:
        if (Cd_wait_count != 0) {
            Cd_wait_count--;
            break;
        }
        Cd_load_start(*(s32 *)&Cd_queue_head->p[4]);
        Cd_stream_state = 0;
        Cd_load_sector_index = 0;
        Cd_wait_count = 0;
        Cd_cmd_step++;
    case 3:
        if (++Cd_wait_count == 0x96) {
            Cd_error_bits |= 2;
            break;
        }
        while (Cd_ring_full[Cd_load_sector_index] == 1) {
            switch ((u32)Cd_sub_step) {
            case 0:
                sector = SECTOR;
                kind = ((Header_8001BB4C *)sector)->kind;
                Cd_load_kind = kind;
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
                    rect = Cd_load_rect;
                    if (Cd_load_work.x != -1) {
                        if (header->x < 0x140) {
                            func_800176A4(sector + 0x100, &Palette_buf[header->x + (PALETTE_ROW(header->y) << 8)], ((header->h * header->w) >> 4) * 2);
                            Palette_dirty |= 1 << PALETTE_ROW(header->y);
                        } else {
                            rect->x = header->x;
                            Cd_load_rect_y.v = header->y;
                            Cd_load_rect_w.v = header->w;
                            Cd_load_rect_h.v = header->h;
                            LoadImage(rect, sector + 0x100);
                        }
                    }
                    rect->w = 0x20;
                    rect->h = 0x20;
                    Cd_load_sectors_left[0]--;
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
                    Cd_load_rect_w.v = 0x20;
                    Cd_load_rect_h.v = 0x20;
                    break;
                case 4:
                case 9:
                case 10:
                    if (header->x < 0x100) {
                        func_800176A4(sector + 0x100, &Palette_buf[header->x + (PALETTE_ROW(header->y) << 8)], ((header->h * header->w) >> 4) * 2);
                        Palette_dirty |= 1 << PALETTE_ROW(header->y);
                    } else {
                        rect = Cd_load_rect;
                        rect->x = header->x;
                        Cd_load_rect_y.v = header->y;
                        if (Cd_load_kind != 10) {
                            Cd_load_rect_w.v = header->w;
                            Cd_load_rect_h.v = header->h;
                        } else {
                            u32 area = header->w * header->h;

                            Cd_load_rect_w.v = 0x40;
                            Cd_load_rect_h.v = area >> 6;
                        }
                        LoadImage(rect, sector + 0x100);
                    }
                    Cd_sub_step = 0;
                    goto next;
                case 5:
                    Cd_load_work.x = header->x;
                    Cd_load_work.y = header->y;
                    Cd_load_work.w = header->w;
                    Cd_load_work.h.word = header->h;
                    Cd_load_work.x18.word = header->x * 0x1820 + MEM_SOUND_VAB;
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
                    if (Cd_load_image_y.flag == 1) {
                        Game_work.vab[header->x].bank = header->y;
                        Game_work.vab[header->x].x4 = header->w;
                        if (Game_work.vab[header->x].id != -1) {
                            SsVabClose(Game_work.vab[header->x].id);
                        }
                    }
                    Cd_load_sectors_left[0]--;
                    break;
                case 7:
                    Cd_load_seq_address.word = Sound_seq_files[header->x].address = header->w + MEM_SOUND_SEQ;
                    Cd_load_seq_new.flag = 0;
                    if (Sound_seq_files[header->x].id != header->y) {
                        Sound_seq_files[header->x].id = header->y;
                        Cd_load_seq_new.flag = 1;
                    }
                    break;
                case 8:
                    Cd_load_seq_new.word = Sound_seq_files[header->x].address = header->h + MEM_SOUND_SEQ;
                    Cd_load_image_x.flag = 0;
                    if (Sound_seq_files[header->x].id != header->y) {
                        Sound_seq_files[header->x].id = header->y;
                        Sound_seq_files[header->x].part = header->w;
                        Cd_load_image_x.flag = 1;
                    }
                    break;
                }
                Cd_sub_step = Cd_load_kind + 1;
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
                if (--Cd_load_sectors_left[0] == 0) {
                    Cd_sub_step = 0;
                }
                break;
            case 2:
                rect = Cd_load_rect;
                rect->x = Cd_load_image_x.word + (Cd_load_tile_column.v << 5);
                Cd_load_rect_y.v = Cd_load_image_y.word + (Cd_load_tile_row.v << 5);
                LoadImage(rect, SECTOR);
                if (++Cd_load_tile_column.v == Cd_load_image_width.v >> 5) {
                    Cd_load_tile_column.v = 0;
                    if (++Cd_load_tile_row.v == Cd_load_image_height.v >> 5) {
                        Cd_sub_step = 0;
                    }
                }
                break;
            case 3:
            case 5:
            case 7:
                break;
            case 4:
                rect = Cd_load_rect;
                rect->x = Cd_load_work.x + (Cd_load_work.column << 5);
                Cd_load_rect_y.v = Cd_load_work.y + (Cd_load_work.row << 5);
                LoadImage(rect, SECTOR);
                if (++Cd_load_work.column == Cd_load_work.w) {
                    Cd_load_work.column = 0;
                    if (++Cd_load_work.row == Cd_load_work.h.word) {
                        Cd_sub_step = 0;
                    }
                }
                break;
            case 6:
                if (Cd_load_work.x1C.flag == 0) {
                    if (--Cd_load_work.count == 0) {
                        Cd_sub_step = 0;
                    }
                } else if (Cd_load_work.h.word >= 0x800) {
                    func_800176DC(SECTOR, Cd_load_work.x18.word, 0x40);
                    Cd_load_work.x18.word += 0x800;
                    Cd_load_work.h.word -= 0x800;
                } else if (Cd_load_work.h.word != 0) {
                    Mem_copy_words(SECTOR, Cd_load_work.x18.word, Cd_load_work.h.word / 4);
                    Cd_load_work.h.word = 0;
                    Game_work.vab[Cd_load_work.x].id = SsVabOpenHeadSticky(Cd_load_work.x * 0x1820 + MEM_SOUND_VAB, (s16)Cd_load_work.x, Cd_load_work.w);
                } else {
                    if (SsVabTransBodyPartly(SECTOR, 0x800, Game_work.vab[Cd_load_work.x].id) == Game_work.vab[Cd_load_work.x].id) {
                        Cd_sub_step = 0;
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
                    Cd_sub_step = 0;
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
                    Cd_sub_step = 0;
                }
                break;
            }
        next:
            Cd_ring_full[Cd_load_sector_index] = 0;
            if (++Cd_load_sector_index == 10) {
                Cd_load_sector_index = 0;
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
        if (Cd_drive_idle == 0) {
            Cd_stream_pause();
        }
        Cd_cmd_step++;
    case 1:
        if (Cd_drive_idle == 0) {
            break;
        }
        Cd_stream_state = 0;
        CdSyncCallback((s32)Cd_seek_callback);
        CdIntToPos(Cd_queue_head->arg1, pos);
        Cd_command(0x16, pos, Cd_result);
        Cd_wait_count = 0;
        Cd_cmd_step++;
    case 2:
        if (++Cd_wait_count == 0x96) {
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
    extern s32 (*Cd_cmd_func_tbl[])();
    extern s32 Cd_xa_clip;
    extern s32 Cd_xa_clip_end;
    extern u32 Cd_xa_now_sector;
    extern u8 Cd_result_abs_loc;
    void CdReadyCallback(s32);
    s32 CdReset();
    s32 CdPosToInt(void *);
    void Cd_xa_play();

    if (Cd_error_bits != 0) {
        Cd_drive_idle = 0;
        Cd_mode = 0;
        Cd_error_bits = 0;
        Cd_sub_step = 0;
        Cd_cmd_step = 0;
        CdSyncCallback(0);
        CdReadyCallback(0);
        while (CdReset(0) == 0) {}
    }
    if (Cd_stream_state == 2) {
        Cd_command_wait(1, 0, &D_80098A98_b);
        Cd_status = Cd_result[0];
        if (Cd_status & 0x20) {
            Cd_command_wait(0x11, 0, &D_80098A98_b);
            Cd_xa_now_sector = CdPosToInt(&Cd_result_abs_loc);
            if (Cd_xa_now_sector >= (u32)Cd_xa_end_sector) {
                if (Cd_xa_clip_end & 0x40000000) {
                    Cd_xa_play(Cd_xa_clip);
                } else {
                    Cd_stream_pause();
                }
            }
        }
    }
    Cd_cmd_func_tbl[*(s32 *)Cd_queue_head]();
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
    Cd_sub_step = 0;
    Cd_cmd_step = 0;
    Cd_queue_end--;
}

extern u8 Cd_error_bits;
extern u16 Sound_state_flags[];
extern u8 Cd_stream_state;
extern u8 Cd_status;
void Cd_mix_set(u8);
void CdReadyCallback(s32);
void Cd_pause_callback();
void Cd_command(u8, u8 *, u8 *);

/* Clears the error bits, removes the ready callback and pauses the drive, with
   Cd_pause_callback as the answer callback. No caller found. */
void Cd_pause_start(void) {
    Cd_error_bits = 0;
    CdReadyCallback(0);
    CdSyncCallback((s32)Cd_pause_callback);
    Cd_command(9, 0, Cd_result);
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
    Sound_state_flags[0] |= 0x8000;
    CdReadyCallback(0);
    CdSyncCallback((s32)Cd_pause_callback);
    Cd_command(9, 0, Cd_result);
    Cd_stream_state = 0;
    Cd_status = 0;
}

extern u8 Cd_drive_idle;

/* CD sync callback for a pause: on "complete" (2) marks the drive idle and the
   read finished, otherwise raises error bit 8. Old-style definition, needed
   because the earlier declaration has no parameter list. */
void Cd_pause_callback(result) /* K&R: the forward decl above is unprototyped */
u8 result;
{
    CdSyncCallback(0);
    if (result == 2) {
        Cd_drive_idle = 1;
        Cd_read_busy = 0;
    } else {
        Cd_error_bits |= 8;
        Cd_read_busy = 0x80;
    }
}

/* Starts reading file number `file` straight to memory at `dest`, with
   Cd_file_read_callback taking the sectors. D_80098A98_b is a one-byte alias of
   Cd_result, needed so its address is built again at each use. */
void Cd_file_read_start(s32 file, s32 dest) {
    s32 lba;

    Cd_read_busy = 1;
    Cd_xa_state = 7;
    Cd_error_bits = 0;
    Cd_wait_count = 0;
    Cd_drive_idle = 0;
    lba = Cd_file_tbl[file][0];
    Cd_file_lba = lba;
    CdIntToPos(lba, &Cd_read_loc);
    Cd_read_dest = dest;
    Cd_read_size = Cd_file_tbl[file][1];
    CdReadyCallback((s32)Cd_file_read_callback);
    Cd_command_wait(2, &Cd_read_loc, &D_80098A98_b);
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

    Cd_wait_count = 0;
    if (status == 1) {
        s32 pos;

        CdGetSector(Io_buf, 3);
        pos = CdPosToInt(Io_buf);
        if (pos != Cd_file_lba) {
            flags = Cd_error_bits | 0x40;
            goto fail;
        }
        Cd_file_lba = pos + 1;
        if (Cd_read_size >= 0x800) {
            CdGetSector((u8 *)Cd_read_dest, 0x200);
            if (Cd_sub_step == 0) {
                if (Cd_file_tbl[*(s32 *)&Cd_queue_head->p[4]][2] != *(s32 *)Cd_read_dest) {
                    flags = Cd_error_bits | 0x20;
            goto fail;
                }
                Cd_sub_step = status;
            }
            Cd_read_size -= 0x800;
            if (Cd_read_size == 0) {
                CdReadyCallback(0);
                CdSyncCallback((s32)Cd_pause_callback);
                Cd_command(9, 0, Cd_result);
            } else {
                Cd_read_dest += 0x800;
            }
        } else {
            u8 *src;
            s32 count;

            CdGetSector(Io_buf, 0x200);
            src = Io_buf;
            for (count = Cd_read_size; count != 0; count--) {
                *(u8 *)Cd_read_dest = *src++;
                Cd_read_dest++;
            }
            CdSyncCallback((s32)Cd_pause_callback);
            Cd_command(9, 0, Cd_result);
            goto stop;
        }
    } else {
        flags = Cd_error_bits | 4;
    fail:
        Cd_error_bits = flags;
        Cd_read_busy = 0x80;
    stop:
        CdReadyCallback(0);
    }
}

extern void Cd_load_callback();
extern u8 Cd_ring_full_last, Cd_xa_state, Cd_read_loc;
extern s32 Cd_wait_count, Cd_ring_write_no, Cd_file_lba, Cd_read_size;

/* Starts reading file number `file` into the ten-sector ring for the loader:
   empties the ring and issues ReadN with Cd_load_callback as ready callback. */
void Cd_load_start(s32 file) {
    s32 i = 9;
    u8 *full = &Cd_ring_full_last;
    s32 lba;
    do { *full = 0; full--; } while (--i >= 0);
    Cd_read_busy = 1;
    Cd_xa_state = 7;
    Cd_error_bits = 0;
    Cd_wait_count = 0;
    Cd_drive_idle = 0;
    Cd_ring_write_no = 0;
    lba = Cd_file_tbl[file][0];
    Cd_file_lba = lba;
    CdIntToPos(lba, &Cd_read_loc);
    Cd_read_size = Cd_file_tbl[file][1];
    CdReadyCallback((s32)Cd_load_callback);
    Cd_command_wait(6, &Cd_read_loc, Cd_result);
}

extern u8 Cd_ring_full[];

/* CD ready callback for the loader: checks each sector's position, stores it in
   the next ring slot and pauses after the last one. A full ring (error 1), a
   wrong position (0x40) or a drive error (4) stops the read. */
void Cd_load_callback(status)
u8 status;
{
    s32 flags;

    Cd_wait_count = 0;
    if (status == 1) {
        if (Cd_ring_full[Cd_ring_write_no] == 0) {
            s32 pos;

            CdGetSector(&Io_buf[Cd_ring_write_no << 11], 3);
            pos = CdPosToInt(&Io_buf[Cd_ring_write_no << 11]);
            if (pos != Cd_file_lba) {
                flags = Cd_error_bits | 0x40;
                goto fail;
            }
            Cd_file_lba = pos + 1;
            CdGetSector(&Io_buf[Cd_ring_write_no << 11], 0x200);
            Cd_ring_full[Cd_ring_write_no] = 1;
            Cd_ring_write_no++;
            if (Cd_ring_write_no == 10) {
                Cd_ring_write_no = 0;
            }
            Cd_read_size -= 0x800;
            if (Cd_read_size <= 0) {
                CdReadyCallback(0);
                Cd_command(9, 0, Cd_result);
                CdSyncCallback((s32)Cd_pause_callback);
            }
        } else {
            Cd_read_busy = 0x80;
            Cd_error_bits |= 1;
            goto stop;
        }
    } else {
        flags = Cd_error_bits | 4;
    fail:
        Cd_error_bits = flags;
        Cd_read_busy = 0x80;
    stop:
        CdReadyCallback(0);
        CdSyncCallback((s32)Cd_pause_callback);
        Cd_command(9, 0, Cd_result);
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
   changes, leaves 2 in Cd_wait_count for the caller to count down first. */
void Cd_mode_set(u8 mode) {
    u8 old = Cd_mode;
    Cd_wait_count = 0;
    if (old != mode) {
        if ((old & 0x80) != (mode & 0x80)) {
            Cd_wait_count = 2;
        }
        Cd_mode = mode;
        Cd_command_wait(0xE, &Cd_mode, Cd_result);
    }
}

extern u8 Sound_work[];
extern u8 Cd_mix_left_left;
extern u8 Cd_mix_left_right;
extern u8 Cd_mix_right_right;
extern u8 Cd_mix_right_left;
void CdMix(u8*);

/* Sets the CD audio mix to `volume`: left to left and right to right, or, with
   bit 0 of the sound flags set, each channel to both sides. */
void Cd_mix_set(u8 volume) {
    u8 *sound = Sound_work;
    if (Sound_state_flags[0] & 1) {
        Cd_mix_left_left = volume;
        Cd_mix_left_right = volume;
        Cd_mix_right_right = volume;
        Cd_mix_right_left = volume;
    } else {
        Cd_mix_left_left = volume;
        Cd_mix_left_right = 0;
        Cd_mix_right_right = volume;
        Cd_mix_right_left = 0;
    }
    CdMix(sound + 0x14);
}

/* Queues command 4 (XA sound) with a file and start word given directly. The
   end word is left as it was. No caller found. */
void Cd_queue_xa_direct(s32 file, s32 start) {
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
    extern s32 *Cd_xa_file_tbl[];
    extern s32 **Cd_xa_clip_tbl[];
    extern struct { u32 id; s32 start; s32 end; } Cd_xa_clip;
    Cmd_8001D58C *cmd;
    Entry_8001D58C *entry;
    s32 *table;
    u32 bank;
    u32 group;
    u32 repeat;

    cmd = (Cmd_8001D58C *)Cd_queue_end;
    Cd_xa_clip.id = id;
    cmd->cmd = 4;
    bank = (id >> 28) & 3;
    group = (id << 4) >> 20;
    repeat = id & 0x40000000;
    id &= 0xFFFF;
    table = Cd_xa_file_tbl[bank];
    cmd->file = table[group];
    table = Cd_xa_clip_tbl[bank][group];
    /* id now holds the clip number; a clip entry is 8 bytes. */
    entry = (Entry_8001D58C *)((id << 3) + (s32)table);
    cmd->start = entry->start;
    cmd->end = entry->end | repeat;
    Cd_xa_clip.start = ((Cmd_8001D58C *)Cd_queue_head)->start;
    Cd_xa_clip.end = ((Cmd_8001D58C *)Cd_queue_head)->end;
    Cd_queue_end = (CD_CMD *)(cmd + 1);
}

/* Queues a seek to the start of XA clip `id` (numbered as in Cd_xa_play),
   without playing it. Takes all of bits 28-31 as the bank, so bit 30 must be
   clear. */
void Cd_xa_seek(u32 id)
{
    extern s32 *Cd_xa_file_tbl[];
    extern s32 **Cd_xa_clip_tbl[];
    void Cd_sector_seek(s32);
    u32 bank = id >> 28;
    u32 group = (id << 4) >> 20;
    s32 *table;
    s32 file;

    id &= 0xFFFF;
    table = Cd_xa_file_tbl[bank];
    file = table[group];
    table = Cd_xa_clip_tbl[bank][group];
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
