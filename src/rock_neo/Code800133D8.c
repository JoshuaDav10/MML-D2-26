#include "common.h"
#include "rock_neo/game.h"

/* --- decls: parallel grind wave 2, 2026-07-26 --- */
/* Double-buffered 0x1000-entry reverse ordering tables (2 * 0x4000 bytes).
   func_8001246C does ClearOTagR(D_800A4D40 + (buf << 14), 0x1000) on each. */
extern u32 D_800A4D40[2][0x1000];

extern u8 D_800979DC[];

extern u8 D_800979EC[];

void func_800175D8(void);

void func_80016FD4(void);

void func_80038370(void*, void*);

void func_800175FC(void);

void func_80028DE0(void);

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

extern s32 D_80098810;

extern s32 D_80098864;

extern u8 D_800808A4[];

extern u8 D_800808A8[];

extern u8 D_800808D0[];

void func_8002E7A8(s32);

void func_8003697C(void);

void func_8002CFA4(void);

void func_800371A0(u8*, u8*);

void func_80015428(GAME_WORK*);

// clang-format off

// game.c views Code800133D8_work through CODE_800133D8_WORK (s16 x0); here it
// is zeroed as three consecutive words, so a local array view is used instead.
extern s32 Code800133D8_work[3];
void func_80012F78(void (*)());
void func_80013420();

void func_800133D8(void) {
    Code800133D8_work[0] = 0;
    Code800133D8_work[1] = 0;
    Code800133D8_work[2] = 0;
    func_80012F78(func_80013420);
}

void func_80013418(void) {}

/* Title screen task: sets the screen up, then runs one state routine per frame. */
void func_80013420(void) {
    extern void (*Code800133D8_main_tbl[])();
    extern u16 D_800C0C2A;
    s32 MojiTaskKill();
    void Sound_call(s32, s32, s32);
    void Cd_read_comb();
    void func_80017994();
    void func_80019FB4();
    void func_8001D888();
    void func_8005C258();
    s8 *work = (s8 *)Code800133D8_work;

    *(u8 *)0x1F800001 = 2;
    Code800133D8_work[3] = 0;
    Game_work.x52 = 0;
    Game_work.x53 = 0;
    Game_work.x82 = 0;
    func_8005C258();
    Cd_read_comb(0x14);
    func_8001D888(1);
    func_80019FB4();
    MojiTaskKill();
    func_80063BA8();
    func_80063EF0();
    func_80017994();
    while (1) {
        if (work[0] == 2 && (D_800C0C2A & 0x4008)) {
            Sound_call(0x82, 1, 0);
            if (D_80098A72 > 0 || (D_80098A72 == 0 && D_80098A70 == 0)) {
                work[1] = 1;
            } else {
                work[1] = 0;
            }
            work[0] = 4;
        }
        Code800133D8_main_tbl[work[0]](work);
        func_80031AA4();
        func_80012E98(1);
    }
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code800133D8", func_80013578);

void func_800135DC(GAME_WORK* arg0) {
    switch (arg0->x1) {
    case 0:
        if (D_80098A72 == 0) {
            D_80098810 = 1;
            D_80098864 = 0;
            func_8002E7A8(1);
            func_8003697C();
            func_8002CFA4();
            func_800371A0(D_800808D0, D_800808A8);
            *(u8**)0x1F800058 = D_800808A4;
            arg0->x1++;
        }
        break;
    case 1:
        D_80098810 = 0;
        arg0->xA = 0;
        func_80015428(arg0);
        func_80017C30(2);
        arg0->routine_0 = 2;
        arg0->x1 = 1;
        break;
    }
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code800133D8", func_800136B8);

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code800133D8", func_800137D4);

void func_80013890(u8 *arg0) {
    arg0[0] = 0;
    arg0[1] = 0;
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code800133D8", func_8001389C);

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code800133D8", func_80013CA0);

extern u8 Moji_flag[];
extern u16 D_800C0C2A;
extern s32 D_8008CB64;
s32 MojiTaskExec();
s32 MojiTaskKill();
void Sound_call(s32, s32, s32);
void Sub_screen_back_ground_set(void);
void func_800137D4(void);
void func_80013FB8(void);
void func_8001456C(s32);

/* Runs the message screen: draws it, shows the text and waits for a button. */
void func_80013E0C(s8 *work) {
    switch (work[1]) {
    case 0:
        if (D_80098A72 != 0) {
            func_80013FB8();
            func_8001456C(work[0xC]);
            break;
        }
        func_80017C30(1);
        work[1]++;
    case 1:
        MojiTaskKill();
        MojiTaskExec(0, D_8008CB64, -1);
        *(s16 *)(work + 4) = 0x384;
        work[1]++;
        func_800137D4();
        break;
    case 2:
        if ((*(u32 *)Moji_flag & 0x40000000) || (D_800C0C2A & 8)) {
            if (D_800C0C2A & 8) {
                Sound_call(0x83, 1, 0);
            }
            func_80017C30(9);
            work[0] = 4;
            work[1] = 0;
        }
        func_800137D4();
        break;
    }
    Sub_screen_back_ground_set();
}

void func_80013F60(GAME_WORK* arg0) {
    if (D_80098A72 == 0) {
        arg0->x1++;
    }
}

void func_80013F8C(GAME_WORK* arg0) {
    if (D_80098A72 == 0) {
        arg0->routine_0++;
        arg0->x1 = 0;
    }
}

extern u8 D_800A4F50[];

/* Draws the title-screen backdrop: a banner, two half-screen pictures and shaded bands. */
void func_80013FB8(void) {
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
    AddPrim(&D_800A4F50[*(u8 *)0x1F800000 * 0x4000], p);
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
    AddPrim((u8 *)D_80098934 + 0x8C, p);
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
    AddPrim((u8 *)D_80098934 + 0x8C, p);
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
    AddPrim((u8 *)D_80098934 + 0x88, q);
    p++;

    mode = (DR_MODE *)p;
    SetDrawMode(mode, 0, 0, GetTPage(1, 2, 0, 0), 0);
    AddPrim((u8 *)D_80098934 + 0x88, mode);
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
    AddPrim((u8 *)D_80098934 + 0x8C, q);
    p++;

    *(POLY_FT4 **)0x1F800070 = p;
    func_800137D4();
}

/* Adds the two button prompt sprites to the ordering table. */
void func_80014394(void) {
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
    AddPrim(&D_80098934->x70[2], p);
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
    AddPrim(&D_80098934->x70[2], p);
    p++;
    *(POLY_FT4 **)0x1F800070 = p;
}

#define BOX ((POLY_F4 *)p)
/* Draws the title menu: three entries, the difficulty entry once it is unlocked, and the box behind them. */
void func_8001456C(s32 selected) {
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
    AddPrim(&D_80098934->x70[2], p);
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
    AddPrim(&D_80098934->x70[2], p);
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
    AddPrim(&D_80098934->x70[2], p);
    p++;
    if (Game_work.difficultyUnlocked[0] != 0) {
        *((u8 *)p + 3) = 9;
        p->code = 0x2C;
        p->tpage = GetTPage(0, 0, 0x140, 0x100);
        row = (Game_work.x5B + 1) * 2 + 1;
        p->clut = GetClut(selected != 3 ? (row + 1) * 0x10 : row * 0x10, 0x1F1);
        p->r0 = 0x80;
        p->g0 = 0x80;
        p->b0 = 0x80;
        p->code &= 0xFD;
        switch (Game_work.x5B) {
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
        AddPrim(&D_80098934->x70[2], p);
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
    AddPrim(&D_80098934->x70[2], p);
    p++;
    *(POLY_FT4 **)0x1F800070 = p;
}
#undef BOX

