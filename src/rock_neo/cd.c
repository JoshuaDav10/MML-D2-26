#include "common.h"

/* --- decls: parallel grind wave 2, 2026-07-26 --- */
/* --- func_8001B3E4 --- */
extern s32 CdInit(void);

extern void func_8001D2BC(u8, u8 *, u8 *);

extern u8 D_800988C0;

extern u8 D_800988DC;

extern u8 D_800988EC;

extern u8 D_80098AA0;

extern u8 D_80098A98[];

extern s32 D_80098828;

extern s32 D_80098968;

extern s32 D_80098998;

/* MOVED here from just above func_8001B858 (~line 110) — cc1-27 rejects a
   duplicate typedef, so DELETE the original two lines, do not copy them. */
typedef struct { u8 p[8]; s32 x8; } D_80098A84_t;

extern D_80098A84_t *D_80098A84;

extern void CdIntToPos(s32, u8 *);

extern void func_8001CD60();

extern s32 D_80082CD0[][3];

extern u8 D_80098814;

extern s32 D_80098828, D_80098A7C, D_8009881C, D_800987A4;

extern u8 D_80098A98_b __asm__("D_80098A98");

/* --- decls: parallel grind wave 1, 2026-07-26 --- */
/* func_8001B644 */
extern u16 D_800AD142[];
extern u8 D_800988D0;
extern u8 D_80098964;
extern u8 D_80098B42;
void func_8001D394(u8);
void func_8001CB7C(void);
void func_8001CAAC(void);

typedef struct {
    s32 cmd;   // 0x0 — command id (1, 4, 6 seen so far)
    s32 arg0;  // 0x4
    s32 arg1;  // 0x8
    s32 xC;    // 0xC
} CD_CMD;      // 0x10 — Cd command queue entry

extern CD_CMD *unknown_Cd_strucptr;
extern s32 D_800989C4;
extern s32 D_800989C8;
void CdSyncCallback(s32);
s32 func_80012E98(s32);
extern u8 D_800A3A40[];

void func_8001B3E4(void) {
    s32 i;

    while (CdInit() == 0) {}
    D_800988DC = 0;
    D_80098998 = 0;
    D_800988C0 = 0;
    D_80098B42 = 7;
    D_800988EC = 0;
    D_80098AA0 = 0;
    D_800988DC = 0;
    func_8001D2BC(0xE, &D_800988EC, D_80098A98);
    D_80098964 = 1;
    for (i = 0xF0; i >= 0; i -= 0x10) {
        *(s32 *)&D_800A3A40[i] = 0;
    }
    D_80098A84 = (D_80098A84_t *)D_800A3A40;
    unknown_Cd_strucptr = (CD_CMD *)D_800A3A40;
    D_80098828 = 0;
    D_80098968 = 0;
    D_800989C8 = 0;
    D_800989C4 = 0;
    D_800988D0 = 0;
}

void func_8001B4C4(void) {}

void func_8001CC7C(s32 track, s32 arg);
void func_8001D324(u8 com);
extern u8 D_8009896C;

/* Steps a CD stream restart: pause, wait, start again, then time out. */
void func_8001B4CC(void) {
    switch ((u32)D_800989C4) {
    case 0:
        if (D_80098964 == 0) {
            func_8001CB7C();
        }
        D_800989C4++;
    case 1:
        if (D_80098964 == 0) {
            break;
        }
        func_8001D324(0xA0);
        D_800989C4++;
    case 2:
        if (D_80098828 != 0) {
            D_80098828--;
            break;
        }
        func_8001CC7C(*(s32 *)&D_80098A84->p[4], D_80098A84->x8);
        D_800988D0 = 0;
        D_80098828 = 0;
        D_800989C4++;
    case 3:
        if (++D_80098828 == 0x96) {
            D_8009896C |= 2;
        } else if (D_800988C0 == 0) {
            func_8001CAAC();
        }
        break;
    }
}

void func_8001B63C(void) {}

/* CD state machine step (twin of func_8001B6FC, differs only in the
   D_80098B42 value). switch on D_800989C4 with case 0 FALLING THROUGH
   into case 1 — the beqz / beq-1 / j-default ladder is the switch
   expander's sparse-case shape; an if/else chain gets jump-inverted. */
void func_8001B644(void) {
    s32 i;

    switch (D_800989C4) {
    case 0:
        for (i = 0x7F; i > 0; i--) {
            func_8001D394(i);
        }
        D_800AD142[0] |= 0x8000;
        func_8001CB7C();
        D_800988D0 = 1;
        D_800989C4 += 1;
        /* fallthrough */
    case 1:
        if (D_80098964 != 0) {
            D_80098B42 = 1;
            func_8001CAAC();
        }
        break;
    }
}

/* Twin of func_8001B644; identical except D_80098B42 = 2. */
void func_8001B6FC(void) {
    s32 i;

    switch (D_800989C4) {
    case 0:
        for (i = 0x7F; i > 0; i--) {
            func_8001D394(i);
        }
        D_800AD142[0] |= 0x8000;
        func_8001CB7C();
        D_800988D0 = 1;
        D_800989C4 += 1;
        /* fallthrough */
    case 1:
        if (D_80098964 != 0) {
            D_80098B42 = 2;
            func_8001CAAC();
        }
        break;
    }
}

extern u16 D_800AD142[];
extern u16 D_800AD146;
extern u16 D_80098994;
void func_8001CAAC(void);
void func_8001D394(u8);

void func_8001B7B4(void) {
    s32 i;

    for (i = 0x7F; i > 0; i--) {
        func_8001D394(i);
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
    func_8001CAAC();
}

extern void (*D_80087670[])();

void func_8001B858(void) {
    D_80087670[D_80098A84->x8]();
}

extern s32 D_800989B0;
extern u8 D_80098AB8;
extern s16 D_800AD14E;

/* Steps the start of an XA voice stream: set filter, position and volume. */
void func_8001B89C(void) {
    u8 loc[8];
    u8 filter[8];

    switch ((u32)D_800989C4) {
    case 0:
        if (D_80098964 == 0) {
            func_8001CB7C();
        }
        D_800988D0 = 2;
        D_800989C4++;
    case 1:
        if (D_80098964 == 0) {
            break;
        }
        D_800AD14E = 0x7F;
        func_8001D324(0xC8);
        D_800989C4++;
    case 2:
        if (D_80098828 != 0) {
            D_80098828--;
            break;
        }
        D_800988C0 = 0;
        D_8009896C = 0;
        D_80098964 = *(volatile u8 *)&D_800988C0;
        if (D_80098B42 != 2) {
            s32 pos;

            filter[0] = 1;
            filter[1] = *((u8 *)D_80098A84 + 0xB) & 0x1F;
            pos = D_80082CD0[*(s32 *)&D_80098A84->p[4]][0] + (D_80098A84->x8 & 0xFFFFFF);
            D_800989B0 = D_80082CD0[*(volatile s32 *)&D_80098A84->p[4]][0] + (*(s32 *)((u8 *)D_80098A84 + 0xC) & 0xFFFFFF);
            CdIntToPos(pos, loc);
            func_8001D2BC(0xD, filter, &D_80098A98_b);
            func_8001D2BC(2, loc, &D_80098A98_b);
            func_8001D2BC(0x1B, 0, &D_80098A98_b);
            D_80098828 = 0;
            D_80098AB8 = D_80098A98[0];
        }
        D_800989C4++;
    case 3:
        if (!(D_80098AB8 & 0x20)) {
            if ((u32)++D_80098828 >= 0x96) {
                D_8009896C |= 0x10;
            }
        } else {
            s16 i;

            for (i = 0; i < 0x7F; i++) {
                func_8001D394(i);
            }
            D_80098B42 = 0;
            D_800AD142[0] &= 0x7FFF;
            func_8001CAAC();
        }
        break;
    }
}

/* Steps the CD file loader: waits for the drive, then unpacks each sector by its kind. */
void func_8001BB4C(void)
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
    extern s32 D_800987A8, D_80098868, D_80098958;
    extern u32 D_80098A54;
    extern Seq_8001BB4C D_80098AD0[];
    extern u8 D_80098B38[];
    extern u8 D_800B5DB0[];
    extern u16 D_800AD168[];
    extern Rect_8001BB4C D_8009BE48[];
    extern Half_8001BB4C D_8009BE4A, D_8009BE4C, D_8009BE4E;
    extern Load_8001BB4C D_800C5604;
    extern s32 D_800C5608[];
    extern Cell_8001BB4C D_800C5614, D_800C5618, D_800C561C, D_800C5620;
    extern Word_8001BB4C D_800C5624, D_800C5628, D_800C5634, D_800C5638;
    extern Game_8001BB4C Game_work;
    void func_8001CF98(s32);
    void LoadImage();
    void SsVabClose();
    s16 SsVabOpenHeadSticky();
    s16 SsVabTransBodyPartly();
    s16 SsVabTransCompleted();
    void func_80017684();
    void func_800176A4();
    void func_800176DC();
    void func_8001B33C();
#define SECTOR (D_800B5DB0 + (D_800987A8 << 11))
#define PALETTE_ROW(y) ((y) + (((y) & 0x100) >> 4) - (((y) & 0x100) + 0xF0))
    u8 *sector;
    u8 *from;
    Header_8001BB4C *header;
    Rect_8001BB4C *rect;
    u32 kind;

    switch ((u32)D_800989C4) {
    case 0:
        if (D_80098964 == 0) {
            func_8001CB7C();
        }
        D_800989C4++;
    case 1:
        if (D_80098964 == 0) {
            break;
        }
        func_8001D324(0xA0);
        D_800989C4++;
    case 2:
        if (D_80098828 != 0) {
            D_80098828--;
            break;
        }
        func_8001CF98(*(s32 *)&D_80098A84->p[4]);
        D_800988D0 = 0;
        D_800987A8 = 0;
        D_80098828 = 0;
        D_800989C4++;
    case 3:
        if (++D_80098828 == 0x96) {
            D_8009896C |= 2;
            break;
        }
        while (D_80098B38[D_800987A8] == 1) {
            switch ((u32)D_800989C8) {
            case 0:
                sector = SECTOR;
                kind = ((Header_8001BB4C *)sector)->kind;
                D_80098A54 = kind;
                if (kind == -1) {
                    D_800989C4 = 4;
                    return;
                }
                D_800C5604.size = ((Header_8001BB4C *)sector)->size;
                D_800C5604.count = ((Header_8001BB4C *)sector)->count;
                header = (Header_8001BB4C *)sector;
                switch (kind) {
                case 0:
                    D_800C5604.x = header->x;
                    D_800C5604.count--;
                    break;
                case 1:
                    D_800C5604.x = header->x;
                    D_800C5604.y = header->y;
                    D_800C5604.w = header->w;
                    D_800C5604.h.word = header->h;
                    D_800C5604.x18.word = header->x1C;
                    D_800C5604.x1C.word = header->x20;
                    D_800C5604.x20 = header->x24;
                    D_800C5604.x24 = header->x28;
                    D_800C5604.column = D_800C5604.row = 0;
                    rect = D_8009BE48;
                    if (D_800C5604.x != -1) {
                        if (header->x < 0x140) {
                            func_800176A4(sector + 0x100, &D_800AD168[header->x + (PALETTE_ROW(header->y) << 8)], ((header->h * header->w) >> 4) * 2);
                            D_80098868 |= 1 << PALETTE_ROW(header->y);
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
                    D_800C5604.x = header->x;
                    D_800C5604.y = header->y;
                    D_800C5604.w = header->w;
                    D_800C5604.h.word = header->h;
                    D_800C5604.column = D_800C5604.row = 0;
                    D_8009BE4C.v = 0x20;
                    D_8009BE4E.v = 0x20;
                    break;
                case 4:
                case 9:
                case 10:
                    if (header->x < 0x100) {
                        func_800176A4(sector + 0x100, &D_800AD168[header->x + (PALETTE_ROW(header->y) << 8)], ((header->h * header->w) >> 4) * 2);
                        D_80098868 |= 1 << PALETTE_ROW(header->y);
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
                    D_800C5604.x = header->x;
                    D_800C5604.y = header->y;
                    D_800C5604.w = header->w;
                    D_800C5604.h.word = header->h;
                    D_800C5604.x18.word = header->x * 0x1820 + 0x8014B000;
                    D_800C5604.x1C.flag = 1;
                    if (header->x == 4) {
                        if (Game_work.vab[4].bank == header->y) {
                            D_800C5604.x1C.flag = 0;
                        }
                        if (D_80098958 & 0x800) {
                            D_800C5604.x1C.flag = 1;
                            func_8001B33C();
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
                    D_800C5614.word = D_80098AD0[header->x].address = header->w + 0x8013B000;
                    D_800C5618.flag = 0;
                    if (D_80098AD0[header->x].id != header->y) {
                        D_80098AD0[header->x].id = header->y;
                        D_800C5618.flag = 1;
                    }
                    break;
                case 8:
                    D_800C5618.word = D_80098AD0[header->x].address = header->h + 0x8013B000;
                    D_800C561C.flag = 0;
                    if (D_80098AD0[header->x].id != header->y) {
                        D_80098AD0[header->x].id = header->y;
                        D_80098AD0[header->x].part = header->w;
                        D_800C561C.flag = 1;
                    }
                    break;
                }
                D_800989C8 = D_80098A54 + 1;
                break;
            case 1:
                if (D_800C5604.size >= 0x800) {
                    func_800176DC(SECTOR, D_800C5604.x, 0x40);
                    D_800C5604.size -= 0x800;
                    D_800C5604.x += 0x800;
                } else {
                    from = SECTOR;
                    sector = (u8 *)D_800C5604.x;
                    while (D_800C5604.size != 0) {
                        *sector++ = *from++;
                        D_800C5604.size--;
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
                rect->x = D_800C5604.x + (D_800C5604.column << 5);
                D_8009BE4A.v = D_800C5604.y + (D_800C5604.row << 5);
                LoadImage(rect, SECTOR);
                if (++D_800C5604.column == D_800C5604.w) {
                    D_800C5604.column = 0;
                    if (++D_800C5604.row == D_800C5604.h.word) {
                        D_800989C8 = 0;
                    }
                }
                break;
            case 6:
                if (D_800C5604.x1C.flag == 0) {
                    if (--D_800C5604.count == 0) {
                        D_800989C8 = 0;
                    }
                } else if (D_800C5604.h.word >= 0x800) {
                    func_800176DC(SECTOR, D_800C5604.x18.word, 0x40);
                    D_800C5604.x18.word += 0x800;
                    D_800C5604.h.word -= 0x800;
                } else if (D_800C5604.h.word != 0) {
                    func_80017684(SECTOR, D_800C5604.x18.word, D_800C5604.h.word / 4);
                    D_800C5604.h.word = 0;
                    Game_work.vab[D_800C5604.x].id = SsVabOpenHeadSticky(D_800C5604.x * 0x1820 + 0x8014B000, (s16)D_800C5604.x, D_800C5604.w);
                } else {
                    if (SsVabTransBodyPartly(SECTOR, 0x800, Game_work.vab[D_800C5604.x].id) == Game_work.vab[D_800C5604.x].id) {
                        D_800989C8 = 0;
                    }
                    SsVabTransCompleted(1);
                }
                break;
            case 8:
                if (D_800C5604.size >= 0x800) {
                    if (D_800C5604.h.flag != 0) {
                        func_800176DC(SECTOR, D_800C5604.w, 0x40);
                    }
                    D_800C5604.size -= 0x800;
                    D_800C5604.w += 0x800;
                } else {
                    if (D_800C5604.h.flag != 0) {
                        from = SECTOR;
                        sector = (u8 *)D_800C5604.w;
                        while (D_800C5604.size != 0) {
                            *sector++ = *from++;
                            D_800C5604.size--;
                        }
                    }
                    D_800989C8 = 0;
                }
                break;
            case 9:
                if (D_800C5604.size >= 0x800) {
                    if (D_800C5604.x18.flag != 0) {
                        func_800176DC(SECTOR, D_800C5604.h.word, 0x40);
                    }
                    D_800C5604.size -= 0x800;
                    D_800C5604.h.word += 0x800;
                } else {
                    if (D_800C5604.x18.flag != 0) {
                        from = SECTOR;
                        sector = (u8 *)D_800C5604.h.word;
                        while (D_800C5604.size != 0) {
                            *sector++ = *from++;
                            D_800C5604.size--;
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
        func_8001CAAC();
        break;
    }
#undef SECTOR
#undef PALETTE_ROW
}

void func_8001C7F0(void) {
    D_800989C4 += 1;
    CdSyncCallback(0);
}

void func_8001D254(u8, u8 *, u8 *);

/* Steps a CD seek to the stream position, with a timeout. */
void func_8001C824(void) {
    u8 pos[8];

    switch ((u32)D_800989C4) {
    case 0:
        if (D_80098964 == 0) {
            func_8001CB7C();
        }
        D_800989C4++;
    case 1:
        if (D_80098964 == 0) {
            break;
        }
        D_800988D0 = 0;
        CdSyncCallback((s32)func_8001C7F0);
        CdIntToPos(D_80098A84->x8, pos);
        func_8001D254(0x16, pos, D_80098A98);
        D_80098828 = 0;
        D_800989C4++;
    case 2:
        if (++D_80098828 == 0x96) {
            D_8009896C |= 2;
        }
        break;
    case 3:
        func_8001CAAC();
        break;
    }
}

/* Runs the CD queue once: recovers from an error, ends a finished voice stream, then steps the current command. */
void func_8001C95C(void) {
    extern s32 (*D_80087680[])();
    extern s32 D_800989B8;
    extern s32 D_800989C0;
    extern u32 D_800989D8;
    extern u8 D_80098A9D;
    void CdReadyCallback(s32);
    s32 CdReset();
    s32 CdPosToInt(void *);
    void func_8001D58C();

    if (D_8009896C != 0) {
        D_80098964 = 0;
        D_800988EC = 0;
        D_8009896C = 0;
        D_800989C8 = 0;
        D_800989C4 = 0;
        CdSyncCallback(0);
        CdReadyCallback(0);
        while (CdReset(0) == 0) {}
    }
    if (D_800988D0 == 2) {
        func_8001D2BC(1, 0, &D_80098A98_b);
        D_80098AB8 = D_80098A98[0];
        if (D_80098AB8 & 0x20) {
            func_8001D2BC(0x11, 0, &D_80098A98_b);
            D_800989D8 = CdPosToInt(&D_80098A9D);
            if (D_800989D8 >= (u32)D_800989B0) {
                if (D_800989C0 & 0x40000000) {
                    func_8001D58C(D_800989B8);
                } else {
                    func_8001CB7C();
                }
            }
        }
    }
    D_80087680[*(s32 *)D_80098A84]();
}

/* Dequeue head of the CD command queue: shift every entry down by one
   (field-by-field copy — a struct copy strength-reduces to one cursor and
   comes up 2 insns short; the field copy keeps the a1=&dst->xC second IV),
   zero the new tail's cmd, clear the two status words, drop the write
   pointer by one entry. */
void func_8001CAAC(void) {
    CD_CMD *dst = (CD_CMD *)D_800A3A40;
    if (dst->cmd != 0) {
        do {
            dst->cmd = dst[1].cmd;
            dst->arg0 = dst[1].arg0;
            dst->arg1 = dst[1].arg1;
            dst->xC = dst[1].xC;
            dst++;
        } while (dst->cmd != 0);
    }
    dst->cmd = 0;
    D_800989C8 = 0;
    D_800989C4 = 0;
    unknown_Cd_strucptr--;
}

extern u8 D_8009896C;
extern u16 D_800AD142[];
extern u8 D_800988D0;
extern u8 D_80098AB8;
void func_8001D394(u8);
void CdReadyCallback(s32);
void func_8001CC08();
void func_8001D254(u8, u8 *, u8 *);

void func_8001CB30(void) {
    D_8009896C = 0;
    CdReadyCallback(0);
    CdSyncCallback((s32)func_8001CC08);
    func_8001D254(9, 0, D_80098A98);
}

/* CD retry/re-arm: pulse func_8001D394 0x7F..1, flag D_800AD142 |= 0x8000
   (array decl -> single materialized address for the read+write), re-arm
   the ready/sync callbacks and re-issue command 9. */
void func_8001CB7C(void) {
    s32 i;
    for (i = 0x7F; i > 0; i--) {
        func_8001D394(i);
    }
    D_8009896C = 0;
    D_800AD142[0] |= 0x8000;
    CdReadyCallback(0);
    CdSyncCallback((s32)func_8001CC08);
    func_8001D254(9, 0, D_80098A98);
    D_800988D0 = 0;
    D_80098AB8 = 0;
}

extern u8 D_80098964;

void func_8001CC08(r) /* K&R: the forward decl above is unprototyped */
u8 r;
{
    CdSyncCallback(0);
    if (r == 2) {
        D_80098964 = 1;
        D_800988C0 = 0;
    } else {
        D_8009896C |= 8;
        D_800988C0 = 0x80;
    }
}

/* Start CD streaming for track D_80082CD0[arg0], remembering arg1 in
   D_800987A4.  Near-twin of func_8001CF98 below: same store order, minus the
   D_80098B41-down clear loop and the D_80098998 = 0, and it issues command 2
   (+ a bare command 6) instead of a single command 6, with func_8001CD60 as
   the ready callback.
   D_80098A98's address is needed TWICE here.  The file's `extern u8
   D_80098A98[]` view is an incomplete type, so -G8 calls its address
   expensive and cc1 CSEs it into $s0 (`la $s0,D_80098A98` + `addu
   $a2,$s0,$zero` per call) -- one word short and the wrong delay slot.  The
   1-byte alias below is "small" to ENCODE_SECTION_INFO, so cc1 emits an
   independent lui %hi / addiu %lo at each use, matching the target. */
void func_8001CC7C(s32 arg0, s32 arg1) {
    s32 v;

    D_800988C0 = 1;
    D_80098B42 = 7;
    D_8009896C = 0;
    D_80098828 = 0;
    D_80098964 = 0;
    v = D_80082CD0[arg0][0];
    D_80098A7C = v;
    CdIntToPos(v, &D_80098814);
    D_800987A4 = arg1;
    D_8009881C = D_80082CD0[arg0][1];
    CdReadyCallback((s32)func_8001CD60);
    func_8001D2BC(2, &D_80098814, &D_80098A98_b);
    func_8001D2BC(6, 0, &D_80098A98_b);
}

extern u8 D_800B5DB0[];
void CdGetSector(void *, s32);
s32 CdPosToInt(void *);

/* CD ready callback: copies each streamed sector to its destination. */
void func_8001CD60(status)
u8 status;
{
    s32 flags;

    D_80098828 = 0;
    if (status == 1) {
        s32 pos;

        CdGetSector(D_800B5DB0, 3);
        pos = CdPosToInt(D_800B5DB0);
        if (pos != D_80098A7C) {
            flags = D_8009896C | 0x40;
            goto fail;
        }
        D_80098A7C = pos + 1;
        if (D_8009881C >= 0x800) {
            CdGetSector((u8 *)D_800987A4, 0x200);
            if (D_800989C8 == 0) {
                if (D_80082CD0[*(s32 *)&D_80098A84->p[4]][2] != *(s32 *)D_800987A4) {
                    flags = D_8009896C | 0x20;
            goto fail;
                }
                D_800989C8 = status;
            }
            D_8009881C -= 0x800;
            if (D_8009881C == 0) {
                CdReadyCallback(0);
                CdSyncCallback((s32)func_8001CC08);
                func_8001D254(9, 0, D_80098A98);
            } else {
                D_800987A4 += 0x800;
            }
        } else {
            u8 *src;
            s32 count;

            CdGetSector(D_800B5DB0, 0x200);
            src = D_800B5DB0;
            for (count = D_8009881C; count != 0; count--) {
                *(u8 *)D_800987A4 = *src++;
                D_800987A4++;
            }
            CdSyncCallback((s32)func_8001CC08);
            func_8001D254(9, 0, D_80098A98);
            goto stop;
        }
    } else {
        flags = D_8009896C | 4;
    fail:
        D_8009896C = flags;
        D_800988C0 = 0x80;
    stop:
        CdReadyCallback(0);
    }
}

extern void func_8001D078();
extern u8 D_80098B41, D_80098B42, D_80098814;
extern s32 D_80098828, D_80098998, D_80098A7C, D_8009881C;

void func_8001CF98(s32 arg) {
    s32 i = 9;
    u8 *p = &D_80098B41;
    s32 v;
    do { *p = 0; p--; } while (--i >= 0);
    D_800988C0 = 1;
    D_80098B42 = 7;
    D_8009896C = 0;
    D_80098828 = 0;
    D_80098964 = 0;
    D_80098998 = 0;
    v = D_80082CD0[arg][0];
    D_80098A7C = v;
    CdIntToPos(v, &D_80098814);
    D_8009881C = D_80082CD0[arg][1];
    CdReadyCallback((s32)func_8001D078);
    func_8001D2BC(6, &D_80098814, D_80098A98);
}

extern u8 D_80098B38[];

/* CD ready callback: queues streamed sectors into a ten-slot ring. */
void func_8001D078(status)
u8 status;
{
    s32 flags;

    D_80098828 = 0;
    if (status == 1) {
        if (D_80098B38[D_80098998] == 0) {
            s32 pos;

            CdGetSector(&D_800B5DB0[D_80098998 << 11], 3);
            pos = CdPosToInt(&D_800B5DB0[D_80098998 << 11]);
            if (pos != D_80098A7C) {
                flags = D_8009896C | 0x40;
                goto fail;
            }
            D_80098A7C = pos + 1;
            CdGetSector(&D_800B5DB0[D_80098998 << 11], 0x200);
            D_80098B38[D_80098998] = 1;
            D_80098998++;
            if (D_80098998 == 10) {
                D_80098998 = 0;
            }
            D_8009881C -= 0x800;
            if (D_8009881C <= 0) {
                CdReadyCallback(0);
                func_8001D254(9, 0, D_80098A98);
                CdSyncCallback((s32)func_8001CC08);
            }
        } else {
            D_800988C0 = 0x80;
            D_8009896C |= 1;
            goto stop;
        }
    } else {
        flags = D_8009896C | 4;
    fail:
        D_8009896C = flags;
        D_800988C0 = 0x80;
    stop:
        CdReadyCallback(0);
        CdSyncCallback((s32)func_8001CC08);
        func_8001D254(9, 0, D_80098A98);
    }
}

s32 CdSync(s32, u8 *);
s32 CdControl(u8, u8 *, u8 *);
s32 CdControlB(u8, u8 *, u8 *);

void func_8001D254(u8 com, u8 *param, u8 *result) {
    while (CdSync(1, result) == 0) {}
    while (CdControl(com, param, result) == 0) {}
}

void func_8001D2BC(u8 com, u8 *param, u8 *result) {
    while (CdSync(1, result) == 0) {}
    while (CdControlB(com, param, result) == 0) {}
}

void func_8001D324(u8 com) {
    u8 old = D_800988EC;
    D_80098828 = 0;
    if (old != com) {
        if ((old & 0x80) != (com & 0x80)) {
            D_80098828 = 2;
        }
        D_800988EC = com;
        func_8001D2BC(0xE, &D_800988EC, D_80098A98);
    }
}

extern u8 D_800AD140[];
extern u8 D_800AD154;
extern u8 D_800AD155;
extern u8 D_800AD156;
extern u8 D_800AD157;
void CdMix(u8*);

void func_8001D394(u8 arg0) {
    u8 *p = D_800AD140;
    if (D_800AD142[0] & 1) {
        D_800AD154 = arg0;
        D_800AD155 = arg0;
        D_800AD156 = arg0;
        D_800AD157 = arg0;
    } else {
        D_800AD154 = arg0;
        D_800AD155 = 0;
        D_800AD156 = arg0;
        D_800AD157 = 0;
    }
    CdMix(p + 0x14);
}

void func_8001D414(s32 arg0, s32 arg1) {
    CD_CMD *p = unknown_Cd_strucptr;
    p->cmd = 4;
    p->arg0 = arg0;
    p->arg1 = arg1;
    unknown_Cd_strucptr = p + 1;
}

void Cd_read_comb(s32 arg0) {
    CD_CMD *p = unknown_Cd_strucptr;
    p->cmd = 6;
    p->arg0 = arg0;
    unknown_Cd_strucptr = p + 1;
}

void func_8001D468(s32 arg0, s32 arg1) {
    CD_CMD *p = unknown_Cd_strucptr;
    p->cmd = 1;
    p->arg0 = arg0;
    p->arg1 = arg1;
    unknown_Cd_strucptr = p + 1;
}

/* Enqueue a cmd-2 entry. When arg1 == 1, first drop every already-queued
   {cmd 2, arg1 1} entry (scan starts at queue[1] — the head is never
   touched) by shifting the tail down over it. The inner shift MUST be the
   dst[1] field-by-field shape used by func_8001CAAC: that is what keeps
   the second `dst + 1` induction variable ($t2 outer / $a3 inner) alive.
   A `*dst = dst[1]` struct copy collapses to a 4-load/4-store block move,
   loses the IV, and then clobbers $a1 (arg1) too. `end` is cached before
   the inner loop (the surviving `addu $t3, $v1, $zero`); the outer loop
   deliberately re-reads the tail pointer each iteration. */
void func_8001D494(s32 arg0, s32 arg1, s32 arg2) {
    CD_CMD *q;
    CD_CMD *dst;
    CD_CMD *end;
    CD_CMD *p;

    if (arg1 == 1) {
        for (q = (CD_CMD *)D_800A3A40 + 1; q < unknown_Cd_strucptr; q++) {
            if (q->cmd == 2 && q->arg1 == 1) {
                end = unknown_Cd_strucptr;
                for (dst = q; dst + 1 < end; dst++) {
                    dst->cmd = dst[1].cmd;
                    dst->arg0 = dst[1].arg0;
                    dst->arg1 = dst[1].arg1;
                    dst->xC = dst[1].xC;
                }
                unknown_Cd_strucptr--;
            }
        }
    }
    p = unknown_Cd_strucptr;
    p->cmd = 2;
    p->arg0 = arg0;
    p->arg1 = arg1;
    p->xC = arg2;
    unknown_Cd_strucptr = p + 1;
}

/* Queues playback of the clip named by a packed bank/group/entry id and advances the queue. */
void func_8001D58C(u32 id)
{
    typedef struct { s32 offset; s32 size; } Entry_8001D58C;
    typedef struct { s32 cmd; s32 track; s32 offset; s32 size; } Cmd_8001D58C;
    extern s32 *D_80088F9C[];
    extern s32 **D_80088EF8[];
    extern struct { u32 id; s32 offset; s32 size; } D_800989B8;
    Cmd_8001D58C *cmd;
    Entry_8001D58C *entry;
    s32 *table;
    u32 bank;
    u32 group;
    u32 flag;

    cmd = (Cmd_8001D58C *)unknown_Cd_strucptr;
    D_800989B8.id = id;
    cmd->cmd = 4;
    bank = (id >> 28) & 3;
    group = (id << 4) >> 20;
    flag = id & 0x40000000;
    id &= 0xFFFF;
    table = D_80088F9C[bank];
    cmd->track = table[group];
    table = D_80088EF8[bank][group];
    /* id now holds the entry number; an entry is 8 bytes. */
    entry = (Entry_8001D58C *)((id << 3) + (s32)table);
    cmd->offset = entry->offset;
    cmd->size = entry->size | flag;
    D_800989B8.offset = ((Cmd_8001D58C *)D_80098A84)->offset;
    D_800989B8.size = ((Cmd_8001D58C *)D_80098A84)->size;
    unknown_Cd_strucptr = (CD_CMD *)(cmd + 1);
}

/* Starts playback of the voice clip named by a packed bank/group/entry id. */
void func_8001D648(u32 id)
{
    extern s32 *D_80088F9C[];
    extern s32 **D_80088EF8[];
    void func_8001D6D8(s32);
    u32 bank = id >> 28;
    u32 group = (id << 4) >> 20;
    s32 *table;
    s32 track;

    id &= 0xFFFF;
    table = D_80088F9C[bank];
    track = table[group];
    table = D_80088EF8[bank][group];
    func_8001D6D8(D_80082CD0[track][0] + (table[id * 2] & 0xFFFFFF));
}

/* Enqueue command 7 (arg1 = arg0) after purging every OTHER pending
   command-7 entry from slot 1 upward. Each purge slides the tail down one
   16-byte entry and drops the write pointer.

   Shape notes:
   - the inner shift is a FIELD-by-field copy driven by the DESTINATION
     cursor (`d->cmd = d[1].cmd; ...`), the same idiom as func_8001CAAC.
     The loads then all hang off the d+1 giv ($a1) and cc1 folds three of
     the four stores into that same base as -0xC/-0x8/-0x4, leaving only the
     first store on the d biv ($a2) — the original's exact two-cursor shape.
     A whole-struct `*d = *s` emits 4 loads + 4 stores off two bases (long);
     a source-cursor copy (`s[-1] = s[0]`) drops the second cursor (short).
   - the inner bound is `unknown_Cd_strucptr` read DIRECTLY, NOT cached in a
     local: loop-invariant motion hoists the load to the preheader where cse
     collapses it to `addu $t0,$a0,$zero` against the outer loop's already
     loaded copy. A cached `end` local emits that copy one insn too early,
     which loses the bne delay slot and moves the pointer out of $a0. */
void func_8001D6D8(s32 arg0) {
    CD_CMD *e;
    CD_CMD *d;
    CD_CMD *p;

    for (e = (CD_CMD *)(D_800A3A40 + 0x10); e < unknown_Cd_strucptr; e++) {
        if (e->cmd == 7) {
            for (d = e; d + 1 < unknown_Cd_strucptr; d++) {
                d->cmd = d[1].cmd;
                d->arg0 = d[1].arg0;
                d->arg1 = d[1].arg1;
                d->xC = d[1].xC;
            }
            unknown_Cd_strucptr--;
        }
    }
    p = unknown_Cd_strucptr;
    p->cmd = 7;
    p->arg1 = arg0;
    unknown_Cd_strucptr = p + 1;
}

void func_8001D6D8(s32);
extern s32 D_80082CD0[][3];

void func_8001D7AC(s32 idx) {
    func_8001D6D8(D_80082CD0[idx][0]);
}

void func_8001D7E4(void) {
    while (unknown_Cd_strucptr != (CD_CMD *)D_800A3A40) {
        func_80012E98(1);
    }
}

s32 Cd_read_sync2(void) {
    return unknown_Cd_strucptr != (CD_CMD *)D_800A3A40;
}
