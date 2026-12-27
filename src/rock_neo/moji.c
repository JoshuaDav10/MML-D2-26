#include "rock_neo.h"
#include "rock_neo/moji.h"
#include "rock_neo/game.h"
#include "rock_neo/sound.h"
#include "rock_neo/sce.h"

extern s32 D_80098AF4; // sdata ($gp)
extern s32 D_80098824; // lui-accessed word, not in gp census
extern s32 D_80098960; // sdata ($gp)
s32 Cd_read_comb();
void Cd_queue_wait();
s32 func_8005BF10(s32, s32, u8*);
s32 func_8005DA78(s32);
s32 func_8005DAEC(s32);
s32 func_8005DA1C(s32);
extern u8 *D_8008CE5C[];
extern u8 *D_8008CE10[];
extern u8 D_800989D4; // sdata ($gp)
extern u8 *D_8008D0D4[];
extern u8 *D_8008CCA4[];
extern u8 *Moji_script_tbl[];
extern s8 D_800BE2F7[];
s32 Camera_shot_end(void); // s32 (not void) is load-bearing in func_80055C1C:
                         // reserving $v0 across the call moves script2 to $v1
                         // and lets `return 1` fill the load-delay slot
extern u8 Moji_list_items[];
extern u8 D_800BE3DB;
extern u8 Moji_list_top; // sdata ($gp)
extern u8 D_80098930; // sdata ($gp)
extern u8 D_80098B6C; // sdata ($gp)
extern u16 D_8008FD3C[];
extern u8 *D_8008BAA4[];
extern u8 *D_8008CE58;
s32 func_8004327C(s32);
// byte-view of Player_work (0x800B51B0, size 0x5F4); the script CALL handlers
// index u8 remap tables inside it (at +0x450 and +0x454). Member access forces
// per-site %hi/%lo(Player_work+off) rather than a hoisted base pointer.
extern struct {
    u8 _p[0x450];
    u8 remap450[4];    // +0x450
    u8 remap454[0x1A0]; // +0x454
} Player_work;
extern u16 D_80098912[];
s32 func_8005ACA8(MOJI_TASK*);

u8 Moji_flag[8]; // COMMON on purpose: splat carved 0x80098A58 out of the
                 // extracted data for C to provide; gprel.py gp-rewrites
                 // refs to small .comm symbols in the census (see tool)

s32 func_80053788(void) {
    s16 no;

    Cd_read_comb(0x1E);
    Cd_queue_wait();
    for (no = 0; no < 5; no++) {
        MOJI_TASK *m = &Moji_work[no];
        Moji_work[no].flags = 0;
        m->script2 = 0;
        Moji_work[no].x6 = no;
        Moji_work[no].x48 = 0;
    }
    D_80098B2C = 0;
    *(u32 *)Moji_flag = 0;
    D_80098960 = 0;
}

s32 MojiTaskExec(no, script_base, op)
s32 no;
u8 *script_base;
u8 op;
{
    MOJI_TASK *m;
    u8 *s;
    u32 f;
    u32 mask; // NOTE: the u8 `op` param and this named mask local are
              // register-allocation-load-bearing: `no` vs the 0x40000
              // constant tie at priority 12/88 == 3/22 and the u8 param's
              // entry copy breaks the tie the original way (s3/s2)

    if ((*(u32 *)Moji_flag & 0x400000) || D_80098824) {
        return 0;
    }
    m = &Moji_work[no];
    mask = 0x40000;
    if (m->flags & mask) {
        Cd_xa_control(0, 1, 0);
    }
    if (no != 4) {
        if (Moji_work[4].flags & mask) {
            Cd_xa_control(0, 1, 0);
        }
        Moji_work[4].flags = 0;
        Moji_work[4].xC2 = 0xFF;
    }
    m->flags = 0x80000000;
    m->x3F = 1;
    m->x3E = 0;
    m->xC2 = op;
    m->x4 = 0;
    m->x8 = 0;
    m->xA = 0;
    m->xC = 0;
    m->xE = 0;
    m->x3C = m->x3E;
    if (op != 0xFF) {
        s = script_base + *(u16 *)(script_base + op * 2);
        m->x44 = script_base;
        m->script2 = m->x48 = s;
    } else {
        m->script2 = m->x48 = script_base;
        m->x44 = 0;
    }
    m->x3A = 2;
    m->x3D = 3;
    m->x71 = 0;
    m->x72 = 0;
    m->x73 = 0;
    m->x7D = 0;
    m->x7E = 0;
    m->x7F = 0;
    m->x3B = 0;
    m->x78 = 0x80;
    m->x70 = m->x3E;
    f = *(u32 *)Moji_flag | 0x80000000;
    m->xC0 = 0;
    m->xBE = 0;
    m->x38 = 0;
    m->xBC = 0;
    m->script = m->script2;
    *(u32 *)Moji_flag = f | (0x8000000 >> no);
    return 1;
}

void MojiTaskExec2(s32 arg0, u8 arg1) {
    MojiTaskExec(arg0, (u8*)0x80153000, arg1);
}

s32 MojiTaskKill(void) {
    MOJI_TASK *m;
    u32 acc = 0;

    for (m = Moji_work; m < &Moji_work[5]; m++) {
        u32 f = m->flags;
        m->flags = 0;
        m->xC2 = 0xFF;
        acc |= f;
    }
    if (acc & 0x40000) {
        Cd_xa_control(0, 1, 0);
    }
    *(u32 *)Moji_flag = 0;
}

void func_80053AA4(u8 no) {
    MOJI_TASK *m = &Moji_work[no];
    u32 f;
    if (m->flags & 0x40000) {
        Cd_xa_control(0, 1, 0);
    }
    m->xC2 = 0xFF;
    m->flags = 0;
    f = *(u32 *)Moji_flag & 0xBFC1FFFF;
    *(u32 *)Moji_flag = f & ~(0x08000000 >> no);
}

/* Runs the five text tasks: steps each script, draws its characters and
   queues the primitives. */
void func_80053B40(void) {
#define NEXT_PRIM_80053B40(type) ((*(type **)0x1F800070)++)
#define ADD_PRIM_80053B40(ot, p) (setaddr(p, getaddr(ot)), setaddr(ot, p))
    extern s32 (*D_8008A91C[])();
    extern s32 (*D_8008AAC4[])();
    extern s32 (*D_8008AAE4[])();
    extern u8 D_8008AE7C[];
    extern u16 D_80097F30[];
    extern RECT D_80097F50[];
    extern struct { u8 pad00[0x26]; u16 held; u16 pad28; u16 pressed; u8 pad2C[8]; } D_800C0C00;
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
    MOJI_TASK *m; /* x3F: frames per character, x4: frames left, x78: brightness */
    Area_80053B40 *area;
    Glyph_80053B40 *glyph;
    RECT rect;
    s32 op;
    DR_MODE *mode;

    if ((*(u32 *)Moji_flag & 0x400000) || D_80098824) {
        return;
    }
    m = Moji_work;
    *(u32 *)Moji_flag &= 0x3043FFFF;
    D_80098B2C = 0;
    for (; m < &Moji_work[5]; m++) {
        if (m->flags & 0x80000000) {
            *(u32 *)Moji_flag |= 0x80000000 | (0x8000000 >> (m - Moji_work));
            if (!(*(u32 *)Moji_flag & 0x40000) && !(*(u32 *)Moji_flag & (0x10000 >> (s16)m->x6))) {
                m->xB8 = D_800C0C00.held;
                m->xBA = D_800C0C00.pressed;
            } else {
                m->xB8 = 0;
                m->xBA = 0;
            }
            if (!(m->flags & 0x8000000) && (m->xB8 & 0x1000) && (m->flags & 0x40000) &&
                Cd_reading_check()) {
                m->flags &= ~0x40000;
                Cd_xa_control(0, 1, 0);
            }
            while (1) {
                op = m->script2[0];
                if ((u32)op < 0x84) {
                    if ((s16)--m->x4 <= 0) {
                        if (!(m->flags & 0x8000000) && (m->xB8 & 0x1000) &&
                            !(m->flags & 0x40000)) {
                            m->x4 = (u8)m->x3F >> 1;
                        } else {
                            m->x4 = (u8)m->x3F;
                        }
                        m->script2++;
                        if (!(m->flags & 0x60000000)) {
                            if (!(m->flags & 0x40000)) {
                                Sound_call(0x84, 0, 0x64);
                            }
                            m->flags |= 0x40000000;
                        }
                    }
                    if ((s16)m->x4 == 0) {
                        m->flags |= 0x40000000;
                        continue;
                    }
                } else if (D_8008A91C[op](m)) {
                    continue;
                }
                if ((u8)m->x3F != 0 || (m->flags & 0x10000000)) {
                    break;
                }
            }
            area = NEXT_PRIM_80053B40(Area_80053B40);
            SetDrawArea(area, &D_80097F50[*(u8 *)0x1F800000]);
            ADD_PRIM_80053B40(&Draw_buf_now->x70[m->x3D], area);
            m->x78 = 0x80;
            m->script = m->x48;
            m->x10 = m->x8;
            m->x73 = 0;
            m->x12 = m->xA + m->x38;
            m->xBE = 0;
            m->x3E = m->x3C;
            while (m->script != m->script2) {
                op = m->script[0];
                if ((u32)op < 0x84) {
                    if (!(m->flags & 0x100000)) {
                        glyph = NEXT_PRIM_80053B40(Glyph_80053B40);
                        ((u8 *)glyph)[3] = 4;
                        glyph->code = 0x64;
                        glyph->r = m->x78;
                        glyph->g = m->x78;
                        glyph->b = m->x78;
                        glyph->x = m->x10;
                        glyph->y = m->x12;
                        glyph->w = 0xC;
                        glyph->h = 0xC;
                        glyph->clut = D_80097F30[m->x3E];
                        glyph->u = (u8)(m->script[0] % 21) * 12;
                        glyph->v = (u8)(m->script[0] / 21) * 12;
                        ADD_PRIM_80053B40(&Draw_buf_now->x70[m->x3D], glyph);
                        m->x10 += D_8008AE7C[m->script[0]];
                    }
                    m->script++;
                } else {
                    D_8008AAC4[op](m);
                }
            }
            rect.x = m->x8;
            rect.y = m->xA + (*(u8 *)0x1F800000 << 8);
            rect.w = m->x7E * 12;
            rect.h = m->x7F * 12;
            area = NEXT_PRIM_80053B40(Area_80053B40);
            SetDrawArea(area, &rect);
            ADD_PRIM_80053B40(&Draw_buf_now->x70[m->x3D], area);
            if (m->flags & 0x4000000) {
                D_8008AAE4[m->x7C](m);
            }
        } else {
            *(u32 *)Moji_flag &= ~(0x10000 >> (s16)m->x6);
        }
        if (m != &Moji_work[4]) {
            D_80098B2C |= (s8)m->x71 << ((m - Moji_work) * 8);
        }
        m->flags &= 0xAF7FFFFF;
    }
    mode = NEXT_PRIM_80053B40(DR_MODE);
    SetDrawMode(mode, 0, 0, GetTPage(0, 0, 0x3C0, 0x100), 0);
    ADD_PRIM_80053B40(&Draw_buf_now->x7C, mode);
    D_80098960++;
}
#undef NEXT_PRIM_80053B40
#undef ADD_PRIM_80053B40

void func_800542FC(MOJI_TASK *m) {
    m->script += 1;
}

void func_80054310(MOJI_TASK *m) {
    m->script += 2;
}

void func_80054324(MOJI_TASK *m) {
    m->script += 3;
}

void func_80054338(MOJI_TASK *m) {
    m->script += 4;
}

void func_8005434C(MOJI_TASK *m) {
    m->script += 5;
}

void func_80054360(MOJI_TASK *m) {
    m->script += 6;
}

void func_80054374(MOJI_TASK *m) {
    m->script += 7;
}

void func_80054388(MOJI_TASK *m) {
    m->script += 9;
}

void func_8005439C(MOJI_TASK *m) {
    m->script += 11;
}

s32 func_800543B0(MOJI_TASK *m) {
    m->script2 += 1;
    return 1;
}

s32 func_800543C8(MOJI_TASK *m) {
    m->script2 += 2;
    return 1;
}

s32 func_800543E0(MOJI_TASK *m) {
    m->script2 += 3;
    return 1;
}

s32 func_800543F8(MOJI_TASK *m) {
    m->script2 += 5;
    return 1;
}

s32 func_80054410(u8 *p) {
    return p[0] | (p[1] << 8);
}

s32 func_80054424(u8 *p) {
    return p[0] + (p[1] << 8) + (p[2] << 16) + (p[3] << 24);
}

extern s32 (*D_8008AAC0[])();

/* Script command: waits the given number of frames, then moves on. */
s32 func_80054450(MOJI_TASK* m) {
    s16 wait;

    if (!(m->flags & 0x1000000)) {
        m->flags |= 0x1000000;
        m->x4 = func_80054410(m->script2 + 1);
    }
    m->flags |= 0x10000000;
    wait = m->x4;
    if (wait <= 0) {
        m->flags |= 0x20000;
        if (m->flags & 0x4000000) {
            m->flags |= 0x100000;
            D_8008AAC0[m->x7C](m);
        } else {
            m->flags &= ~0x20000;
            m->flags &= ~0x81000000;
            m->script2 += 3;
            if (m->flags & 0x40000) {
                Cd_xa_control(0, 1, 0);
            }
            m->flags &= ~0x40000;
            m->xC2 = 0xFF;
        }
    } else {
        m->x4 = wait - 1;
    }
    return 0;
}

s32 func_8005457C(MOJI_TASK *m) {
    m->x3B += 1;
    m->script2 += 1;
    return 1;
}

void func_8005459C(MOJI_TASK *m) {
    m->x10 = m->x8;
    m->x12 += 0xC;
    m->x3E = m->x70;
    m->script += 1;
}

s32 func_800545C8(MOJI_TASK *m) {
    if (!(m->flags & 0x1000000)) {
        m->flags |= 0x1000000;
        m->x4 = func_80054410(m->script2 + 1);
    }
    m->flags |= 0x10000000;
    if ((s16)m->x4 <= 0) {
        m->flags &= ~0x1000000;
        m->x4 = 5;
        m->x71 = 0;
        m->x72 = 0;
        m->x73 = 0;
        m->x48 = m->script2 = m->script2 + 3;
        m->x3C = m->x3E;
        *(u32 *)Moji_flag |= 0x200000;
    } else {
        m->x4 -= 1;
    }
    return 0;
}

void func_80054694(MOJI_TASK *m) {
    m->x3E = m->script[1];
    m->script += 2;
}

s32 func_800546B0(MOJI_TASK *m) {
    s32 v = func_80054410(m->script2 + 1);
    m->x3F = v;
    m->x4 = (u8)v;
    m->script2 += 3;
    return 1;
}

s32 func_80054700(MOJI_TASK *m) {
    if (!(m->flags & 0x1000000)) {
        m->flags |= 0x1000000;
        m->x4 = func_80054410(m->script2 + 1);
    }
    m->flags |= 0x10000000;
    if ((s16)m->x4 <= 0) {
        m->flags &= ~0x1000000;
        m->script2 += 3;
    } else {
        m->x4 -= 1;
    }
    return 0;
}

s32 func_80054798(MOJI_TASK *m) {
    m->x8 = func_80054410(m->script2 + 1);
    m->xA = func_80054410(m->script2 + 3);
    m->x7E = m->script2[5];
    m->x7F = m->script2[6];
    m->script2 += 7;
    return 1;
}

s32 func_80054804(MOJI_TASK *m) {
    u8 *s = m->script2;
    u32 f;

    m->flags |= 0x10000000;
    f = Moji_work[s[1]].flags;
    if ((s32)f >= 0 || (f & 0x20000)) {
        m->script2 = s + 2;
        return 1;
    }
    return 0;
}

s32 func_80054874(MOJI_TASK *m) {
    Sound_call((u16)func_80054410(m->script2 + 1), 0, 0);
    m->script2 += 3;
    return 1;
}

s32 Cd_xa_play(s32);
s32 Cd_reading_check(void);

s32 func_800548C4(MOJI_TASK *m) {
    u32 f = m->flags;
    if (!(f & 0x1000000)) {
        m->flags = f | 0x1000000;
        Cd_xa_play(func_80054424(m->script2 + 1));
    } else if (Cd_reading_check()) {
        m->x4 = 5;
        *(u32 *)Moji_flag |= 0x100000;
        m->flags = (m->flags | 0x40000) & 0xFEFFFFFF;
        m->script2 += 5;
    }
    m->flags |= 0x10000000;
    return 0;
}

s32 func_8005497C(MOJI_TASK *m) {
    u16 sp = m->xC0;
    m->xC0 = sp + 1;
    m->stack2[sp] = m->script2 + 2;
    if (m->x44 != 0) {
        m->script2 = m->x44 + ((u16 *)m->x44)[m->script2[1]];
    } else {
        m->script2 = Moji_script_tbl[m->script2[1]];
    }
    return 1;
}

void func_80054A04(MOJI_TASK *m) {
    u16 sp = m->xBE;
    m->xBE = sp + 1;
    m->stack[sp] = m->script + 2;
    if (m->x44 != 0) {
        m->script = m->x44 + ((u16 *)m->x44)[m->script[1]];
    } else {
        m->script = Moji_script_tbl[m->script[1]];
    }
}

s32 func_80054A84(MOJI_TASK *m) {
    m->script2 = m->stack2[--m->xC0];
    return 1;
}

void func_80054AB4(MOJI_TASK *m) {
    m->script = m->stack[--m->xBE];
}

extern s32 (*D_8008AAC0[])();

s32 func_80054ADC(MOJI_TASK *m) {
    u32 f = m->flags;
    u8 c;

    if (f & 0x2000000) {
        m->flags = f & ~0x2000000;
        m->x7D = 0;
    }
    c = m->script2[1];
    m->x7C = c;
    D_8008AAC0[c]();
    return 0;
}

extern s32 (*D_8008AB08[])();

void func_80054B4C(MOJI_TASK *m) {
    D_8008AB08[m->x7C]();
}

s32 func_80054B88(MOJI_TASK *m) {
    m->flags |= MOJI_TASK0_ON;
    m->script2 += 1;
    return 1;
}

s32 func_80054BAC(void) {
    return 0;
}

s32 func_80054BB4(MOJI_TASK *m) {
    u8 c = m->x72 + 1;
    u32 f = m->flags | 0x400800;
    u8 *s = m->script2 + 3;
    m->xBC = 0;
    m->flags = f;
    m->x72 = c;
    m->script2 = s;
    return 1;
}

typedef struct {
    u32 flags;      /* 0x00 */
    u8 pad04[0x10];
    u8 *script;     /* 0x14 */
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

/* Script command: draws one menu entry and, on the highlighted one, moves the
   cursor with the pad. Two script bytes hold the neighbours, four bits each. */
void func_80054BEC(MenuEntry_80054BEC *m) {
    s16 before;

    m->script[3] = 0xED;
    m->bright = 0;
    if (m->cursor == m->entry && !(m->flags & 0xC00000)) {
        before = m->cursor;
        if (!(m->padPressed & 0x4000)) {
            if (m->padPressed & 0x10) {
                m->cursor = m->script[2] >> 4;
                m->repeat = 0;
            } else if ((*(s32 *)&m->padHeld & 0x100010) == 0x10) {
                if (m->repeat > 0xC) {
                    m->cursor = m->script[2] >> 4;
                    m->repeat = 0xC;
                } else {
                    m->repeat++;
                }
            } else if (m->padPressed & 0x40) {
                m->cursor = m->script[2] & 0xF;
                m->repeat = 0;
            } else if ((*(s32 *)&m->padHeld & 0x400040) == 0x40) {
                if (m->repeat > 0xC) {
                    m->cursor = m->script[2] & 0xF;
                    m->repeat = 0xC;
                } else {
                    m->repeat++;
                }
            } else if (m->padPressed & 0x80) {
                m->cursor = m->script[1] >> 4;
                m->repeat = 0;
            } else if ((*(s32 *)&m->padHeld & 0x800080) == 0x80) {
                if (m->repeat > 0xC) {
                    m->cursor = m->script[1] >> 4;
                    m->repeat = 0xC;
                } else {
                    m->repeat++;
                }
            } else if (m->padPressed & 0x20) {
                m->cursor = m->script[1] & 0xF;
                m->repeat = 0;
            } else if ((*(s32 *)&m->padHeld & 0x200020) == 0x20) {
                if (m->repeat > 0xC) {
                    m->cursor = m->script[1] & 0xF;
                    m->repeat = 0xC;
                } else {
                    m->repeat++;
                }
            }
        }
        m->script[3] = 0x60;
        m->bright += 0x30;
        m->mark = m->script + 3;
        m->flags |= 0x800000;
        if (before != m->cursor) {
            Sound_call(0x81, 1, 0);
        }
    }
    m->bright += 0x50;
    m->entry++;
    m->script += 3;
}

typedef struct {
    u32 flags;       /* 0x00 */
    s16 delay;       /* 0x04 */
    u8 pad06[0x36];
    u8 x3C;
    u8 pad3D;
    u8 x3E;
    u8 pad3F[5];
    u8 *base;        /* 0x44: table of entry offsets, or none */
    u8 *entryStart;  /* 0x48 */
    u8 pad4C[0x20];
    u8 *script2;     /* 0x6C */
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

/* Script command: waits for a menu choice and goes on at the chosen entry. */
s32 func_80054E54(Menu_80054E54 *m) {
    void Sub_screen_sort_attack(void);
    void Sub_screen_sort_energy(void);
    void Sub_screen_sort_range(void);
    void Sub_screen_sort_rapid(void);
    extern u8 D_800988F4;
    s16 delay;
    u8 options;
    u8 entry;
    u8 *base;

    if (!(m->flags & 0x1000000)) {
        m->flags = (m->flags | 0x1000000) & ~0x8000;
        m->delay = 5;
        options = m->script2[1];
        if (options & 0x40) {
            if (options & 0x80) {
                m->flags |= 0x8000;
            }
            m->cursor = m->saved[0];
        } else if (options & 0x20) {
            if (options & 0x80) {
                m->flags |= 0x8000;
            }
            m->cursor = m->saved[1];
        } else if (options & 0x10) {
            if (options & 0x80) {
                m->flags |= 0x8000;
            }
            m->cursor = m->saved[2];
        } else {
            if (options & 0x80) {
                m->flags |= 0x8000;
            }
            m->cursor = m->script2[1] & 0x3F;
        }
    }
    m->flags = (m->flags | 0x10000000) & ~0x400000;
    *(u32 *)Moji_flag |= 0x40000;
    delay = m->delay;
    if (delay <= 0) {
        if ((!(m->flags & 0x4000) || m->cursor == m->count - 1 || (m->padPressed & 0x1000)) &&
            ((m->padPressed & 0x4000) || ((m->padPressed & 0x1000) && (m->flags & 0x8000)) ||
             ((m->padPressed & 8) && Game_work.routine_0 == 4))) {
            if (((m->padPressed & 0x1000) && (m->flags & 0x8000)) ||
                ((m->padPressed & 8) && Game_work.routine_0 == 4)) {
                m->cursor = m->count - 1;
                Sound_call(0x83, 1, 0);
            } else {
                Sound_call(0x82, 1, 0);
            }
            *(u32 *)Moji_flag &= ~0xFF;
            if (m->script2[0] == 0xEA && m->cursor != 5 && m->cursor != 0) {
                switch (m->cursor) {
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
                if (m->script2[0] == 0xE8) {
                    *(u32 *)Moji_flag |= 0x40000000 | Moji_list_items[m->cursor];
                } else {
                    *(u32 *)Moji_flag |= 0x40000000 | (u8)m->cursor;
                }
                m->mark[0] = 0xED;
                m->delay = 5;
                m->flags = (m->flags | 0x400000) & 0xEEFF97FF;
                entry = m->script2[m->cursor + 2];
                if (m->script2[1] & 0x40) {
                    m->saved[0] = m->cursor;
                    D_800988F4 = Moji_list_top;
                }
                if (m->script2[1] & 0x20) {
                    m->saved[1] = m->cursor;
                }
                if (m->script2[1] & 0x10) {
                    m->saved[2] = m->cursor;
                }
                if (entry == 0xFF) {
                    m->script2 += m->count + 2;
                } else {
                    base = m->base;
                    m->entry = entry;
                    if (base != 0) {
                        m->script2 = m->entryStart = base + ((u16 *)base)[entry];
                    } else {
                        m->script2 = m->entryStart = Moji_script_tbl[entry];
                    }
                    m->x3E = 0;
                    m->x3C = 0;
                    m->count = 0;
                }
                m->bright = 0x80;
                return 1;
            }
        }
    } else {
        m->delay = delay - 1;
    }
    m->bright = 0x80;
    return 0;
}

void func_80055304(MOJI_TASK *m) {
    m->script += m->x72 + 2;
}

s32 func_8005531C(MOJI_TASK *m) {
    m->flags &= ~MOJI_TASK0_ON;
    m->script2 += 1;
    return 1;
}

s32 func_80055344(MOJI_TASK *m) {
    u8 *s = m->script2;
    u8 *base = m->x44;
    u8 c1 = s[1];
    u8 c2 = s[2];

    m->script2 = s + 3;
    if (base != 0) {
        MojiTaskExec((s8)c1, base, c2);
    } else {
        MojiTaskExec((s8)c1, Moji_script_tbl[c2], 0xFF);
    }
    return 1;
}

s32 func_800553A8(MOJI_TASK *m) {
    Sce_flag_on((u16)func_80054410(m->script2 + 1));
    m->script2 += 3;
    return 1;
}

s32 func_800553F0(MOJI_TASK *m) {
    Sce_flag_off((u16)func_80054410(m->script2 + 1));
    m->script2 += 3;
    return 1;
}

s32 func_80055438(MOJI_TASK *m) {
    u8 b;
    u8 *base;

    if (Sce_flag_test((u16)func_80054410(m->script2 + 1))) {
        b = m->script2[3];
    } else {
        b = m->script2[4];
    }
    if (b == 0xFF) {
        m->script2 += 5;
    } else {
        m->xC2 = b;
        base = m->x44;
        m->x48 = m->script2 = base + ((u16 *)base)[b];
    }
    return 1;
}

/* Script command: scrolls the text up over several frames. */
s32 func_800554E4(MOJI_TASK* m) {
    s32 height;

    if (!(m->flags & 0x1000000)) {
        m->flags |= 0x1000000;
        m->x4 = func_80054410(m->script2 + 1);
        m->x3B++;
    }
    m->flags |= 0x10000000;
    height = (s8)m->x3B * 12;
    if ((s16)--m->x4 < 0) {
        if ((s16)m->x4 * (s8)m->x3A < -height) {
            m->x71 = 0;
            m->x72 = 0;
            m->x73 = 0;
            m->x3B = 0;
            m->x38 += height;
            m->flags &= ~0x1000000;
            m->x48 = m->script2 = m->script2 + 3;
            m->x3C = m->x3E;
        } else {
            m->x38 -= (s8)m->x3A;
        }
    }
    return 0;
}

void func_800555F4(MOJI_TASK *m) {
    m->x10 += func_80054410(m->script + 1);
    m->script += 3;
}

s32 func_8005563C(MOJI_TASK *m) {
    m->flags |= 0x20000000;
    m->script2 += 1;
    return 1;
}

s32 func_80055660(MOJI_TASK *m) {
    m->flags &= ~0x20000000;
    m->script2 += 1;
    return 1;
}

void Debug_print(s32, void*, ...);
extern u8 D_80097F60[];
extern u8 Debug_page_write;

/* Script command: waits for a button, blinking the continue mark. */
s32 func_80055688(MOJI_TASK* m) {
    s16 wait;

    if (!(m->flags & 0x1000000)) {
        m->flags |= 0x1000000;
        m->x4 = 10;
    }
    m->flags |= 0x10000000;
    wait = m->x4;
    if (wait <= 0) {
        if (!(m->flags & 0x40000) && !(m->xB8 & 0xF000)) {
            if (((u32)D_80098960 & 0xF) < 8) {
                Debug_page_write = 0;
                Debug_print(((s16)m->x8 + m->x7E * 12 - 4) |
                                  (((s16)m->xA + m->x7F * 12 - 4) << 9),
                              D_80097F60);
            }
        } else {
            *(u32*)Moji_flag |= 0x80000;
            m->flags &= ~0x1000000;
            m->script2 += 1;
        }
    } else {
        m->x4 = wait - 1;
    }
    return 0;
}

s32 func_800557B8(MOJI_TASK *m) {
    s16 cnt;

    if (!(m->flags & 0x1000000)) {
        m->flags |= 0x1000000;
        m->x4 = func_80054410(m->script2 + 1);
    }
    m->flags |= 0x10000000;
    cnt = m->x4;
    if (cnt <= 0 || !(m->flags & 0x40000)) {
        m->x4 = 0;
        m->flags &= 0xEEFFFFFF;
        m->script2 += 3;
        return 1;
    }
    m->x4 = cnt - 1;
    return 0;
}

#include "stage_moji_pos.h"

extern u8 Talk_work[];
extern MojiShortVec* D_800987B8;
extern s32 Camera_pitch;
extern u8 Scene_work[];
s32 Vec_heading(MojiShortVec*, u8*);
void Camera_shot_start(MojiLongVec*, s32, s32, s32);
void Camera_move_to(MojiLongVec*, s32, s32, s32);
s32 Camera_in_move(void);

/* Script command: opens an effect at a camera position and waits until it closes. */
s32 func_80055868(MOJI_TASK* m) {
    MojiLongVec pos;
    MojiShortVec sv;
    u8* state = Talk_work;
    u8* pl = (u8*)&Player_work;

    if (!(m->flags & 0x1000000)) {
        m->flags |= 0x1000000;
        sv = *D_800987B8;
        pos.x = D_800987B8->x;
        pos.y = D_800987B8->y + (s16)func_80054410(m->script2 + 9);
        pos.z = D_800987B8->z;
        if (Scene_work[0] == 0) {
            Camera_shot_start(&pos, (u16)func_80054410(m->script2 + 3),
                          Vec_heading(&sv, pl + 0x14) + (u16)func_80054410(m->script2 + 5),
                          Camera_pitch + (u16)func_80054410(m->script2 + 7));
        } else {
            Camera_move_to(&pos, (u16)func_80054410(m->script2 + 3),
                          Vec_heading(&sv, pl + 0x14) + (u16)func_80054410(m->script2 + 5),
                          Camera_pitch + (u16)func_80054410(m->script2 + 7));
        }
        m->flags |= 0x10000;
        state[1] = func_80054410(m->script2 + 1);
    }
    m->flags |= 0x10000000;
    if (Camera_in_move() == 0) {
        m->flags &= 0xEEFFFFFF;
        m->script2 += 0xB;
        return 1;
    }
    return 0;
}

s32 func_80055A78(MOJI_TASK *m) {
    u8 *s = m->script2;
    u8 b;
    u8 *base;

    if (Game_work.stage_no == s[1] && Game_work.area_no == s[2]) {
        b = s[3];
    } else {
        b = m->script2[4];
    }
    if (b == 0xFF) {
        m->script2 += 5;
    } else {
        m->xC2 = b;
        base = m->x44;
        m->x48 = m->script2 = base + ((u16 *)base)[b];
    }
    return 1;
}

s32 func_80055B14(MOJI_TASK *m) {
    if ((u16)func_80054410(m->script2 + 1)) {
        Game_logo_kill((s16)func_80054410(m->script2 + 3));
    } else {
        s32 arg = func_80054410(m->script2 + 3) & 0xFFFF;
        func_80063FC0(arg, func_80054424(m->script2 + 5));
    }
    m->script2 += 9;
    return 1;
}

s32 func_80055BB0(MOJI_TASK *m) {
    u32 f = m->flags;

    if (f & 0x4000000) {
        m->flags = f | 0x100000;
        D_8008AAC0[m->x7C]();
        return 0;
    }
    m->script2 += 1;
    return 1;
}

s32 func_80055C1C(MOJI_TASK *m) {
    if (m->flags & 0x10000) {
        Camera_shot_end();
        m->flags &= ~0x10000;
    }
    m->script2 += 1;
    return 1;
}

extern u8 *D_8008D0D4[];

s32 func_80055C80(MOJI_TASK *m) {
    u8 *p = m->script2;
    *D_8008D0D4[p[1]] = p[2];
    m->script2 += 3;
    return 1;
}

s32 func_80055CC4(MOJI_TASK *m) {
    u8 c = m->x72 + 1;
    u32 f = m->flags | 0x404000;
    u8 *s = m->script2 + 7;
    m->xBC = 0;
    m->flags = f;
    m->x72 = c;
    m->script2 = s;
    return 1;
}

typedef struct {
    u32 flags;      /* 0x00 */
    u8 pad04[0x10];
    u8 *script;     /* 0x14 */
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

/* Script command: draws one menu entry with an on/off switch behind it. On the
   highlighted entry the pad moves the cursor or flips the switch, and the text
   for the switch's state is started as its own task. */
void func_80055CFC(MenuEntry_80055CFC *m) {
    s16 before;

    m->script[7] = 0xED;
    m->bright = 0;
    if (m->cursor == m->entry && !(m->flags & 0xC00000)) {
        before = m->cursor;
        if (m->padPressed & 0x10) {
            m->cursor = m->script[2] >> 4;
            m->repeat = 0;
        } else if ((*(s32 *)&m->padHeld & 0x100010) == 0x10) {
            if (m->repeat > 0xC) {
                m->cursor = m->script[2] >> 4;
                m->repeat = 0xC;
            } else {
                m->repeat++;
            }
        } else if (m->padPressed & 0x40) {
            m->cursor = m->script[2] & 0xF;
            m->repeat = 0;
        } else if ((*(s32 *)&m->padHeld & 0x400040) == 0x40) {
            if (m->repeat > 0xC) {
                m->cursor = m->script[2] & 0xF;
                m->repeat = 0xC;
            } else {
                m->repeat++;
            }
        } else if (m->padPressed & 0x80) {
            m->repeat = 0;
            if (m->cursor != m->count - 1) {
                if (*D_8008D0D4[m->script[3]] == 1) {
                    Sound_call(0x82, 1, 0);
                }
                *D_8008D0D4[m->script[3]] = 0;
            }
        } else if (m->padPressed & 0x20) {
            m->repeat = 0;
            if (m->cursor != m->count - 1) {
                if (*D_8008D0D4[m->script[3]] == 0) {
                    Sound_call(0x82, 1, 0);
                }
                *D_8008D0D4[m->script[3]] = 1;
            }
        } else if (m->padPressed & 0x4000) {
            *D_8008D0D4[m->script[3]] ^= 1;
            if (m->cursor != m->count - 1) {
                Sound_call(0x82, 1, 0);
                m->padPressed &= ~0x4000;
            }
        }
        if (m->base != 0) {
            MojiTaskExec(m->script[4], m->base, m->script[*D_8008D0D4[m->script[3]] + 5]);
        } else {
            MojiTaskExec(m->script[4], Moji_script_tbl[m->script[*D_8008D0D4[m->script[3]] + 5]], 0xFF);
        }
        m->script[7] = 0x60;
        m->bright += 0;     /* no change, but the listing stores it again */
        m->mark = m->script + 7;
        m->flags |= 0x800000;
        if (before != m->cursor) {
            Sound_call(0x81, 1, 0);
        }
    }
    m->bright += 0x80;
    m->entry++;
    m->script += 7;
}

void func_800560D0(MOJI_TASK *m) {
    u8 *p = m->script;
    if (D_8008D0D4[p[1]][0] != p[2]) {
        m->x78 = 0x40;
    } else {
        m->x78 = 0x80;
    }
    m->script += 3;
}

s32 func_80056128(MOJI_TASK *m) {
    m->x3B += 1;
    m->script2 += 2;
    return 1;
}

void func_80056148(MOJI_TASK *m) {
    m->x10 = m->x8;
    m->x12 += m->script[1];
    m->x3E = m->x70;
    m->script += 2;
}

void func_80056180(MOJI_TASK *m) {
    m->x78 = m->script[1];
    m->script += 2;
}

s32 func_8005619C(MOJI_TASK *m) {
    if (func_8005DA78(1)) {
        m->script2 += 1;
        return 1;
    }
    return 0;
}

s32 func_800561E8(MOJI_TASK *m) {
    if (func_8005DAEC(1)) {
        m->script2 += 1;
        return 1;
    }
    return 0;
}

s32 func_80056234(MOJI_TASK *m) {
    if (func_8005DA1C(1)) {
        m->script2 += 1;
        return 1;
    }
    return 0;
}

/* Script command: branches to one of four entries depending on two button results. */
s32 func_80056280(MOJI_TASK* m) {
    u8 a;
    u8 b;
    u8 entry;
    u8* base;

    a = func_8005DA1C(0);
    b = func_8005DAEC(0);
    if (a == 0) {
        if (b == 0) {
            entry = m->script2[1];
            m->x4 = 5;
        } else {
            entry = m->script2[2];
            m->x4 = 5;
        }
    } else {
        if (b == 0) {
            entry = m->script2[3];
            m->x4 = 5;
        } else {
            entry = m->script2[4];
            m->x4 = 5;
        }
    }
    if (entry == 0xFF) {
        m->script2 += 5;
    } else {
        base = m->x44;
        m->xC2 = entry;
        if (base != 0) {
            m->script2 = m->x48 = base + ((u16*)base)[entry];
        } else {
            m->script2 = m->x48 = Moji_script_tbl[entry];
        }
        m->x3E = 0;
        m->x3C = 0;
        m->x72 = 0;
    }
    return 1;
}

extern u8 D_80098850;
extern u8 D_80098830;

void func_800563A8(MOJI_TASK *m) {
    if (D_80098850 == 0) {
        D_80098830 = Moji_list_items[Moji_list_top + (s8)m->x71];
    } else {
        D_80098830 = Moji_list_items[Moji_list_top + (s8)m->x71] + 0x20;
    }
    if (m->flags & 0x2000) {
        u8 *base = m->x44;

        if (base != 0) {
            MojiTaskExec(m->script[1], base,
                         (u8)(m->script[2] + Moji_list_items[Moji_list_top + (s8)m->x71]));
        } else {
            MojiTaskExec(m->script[1],
                         Moji_script_tbl[m->script[2] + Moji_list_items[Moji_list_top + (s8)m->x71]],
                         0xFF);
        }
    }
    m->script += 3;
}

void func_800564C8(MOJI_TASK *m) {
    u8 *base = m->x44;

    if (base != 0) {
        MojiTaskExec(m->script[1], base, (u8)(m->script[2] + m->x71));
    } else {
        MojiTaskExec(m->script[1], Moji_script_tbl[m->script[2] + (s8)m->x71], 0xFF);
    }
    m->script += 3;
}

void func_80056558(MOJI_TASK *m) {
    u8 *base = m->x44;

    if (base != 0) {
        MojiTaskExec(m->script[1], base,
                     (u8)(m->script[2] + Moji_list_items[(s8)m->x71 + Moji_list_top]));
    } else {
        MojiTaskExec(m->script[1],
                     Moji_script_tbl[m->script[2] + (s8)Moji_list_items[(s8)m->x71 + Moji_list_top]],
                     0xFF);
    }
    m->script += 3;
}

void func_80056610(MOJI_TASK *m) {
    u8 *base = m->x44;

    if (base != 0) {
        MojiTaskExec(m->script[1], base,
                     (u8)(m->script[2] +
                          Player_work.remap454[(s8)m->x71 + Moji_list_top] - 1));
    } else {
        MojiTaskExec(m->script[1],
                     Moji_script_tbl[m->script[2] +
                                Player_work.remap454[(s8)m->x71 + Moji_list_top] - 1],
                     0xFF);
    }
    m->script += 3;
}

void func_800566CC(MOJI_TASK *m) {
    u8 *base = m->x44;

    if (base != 0) {
        MojiTaskExec(m->script[1], base,
                     (u8)(m->script[2] + Player_work.remap450[(s8)m->x71] - 1));
    } else {
        MojiTaskExec(m->script[1],
                     Moji_script_tbl[m->script[2] + Player_work.remap450[(s8)m->x71] - 1],
                     0xFF);
    }
    m->script += 3;
}

extern u8 D_800987F8;

/* Script command: patches the stream with a saved byte and picks a remapped glyph set. */
s32 func_80056778(MOJI_TASK* m) {
    u8 c;
    u32 f;
    u8* s;

    m->script2[5] = D_800987F8;
    if (D_80098850 == 0) {
        D_80098830 = Moji_list_items[Moji_list_top + (s8)m->x72];
    } else {
        D_80098830 = Moji_list_items[Moji_list_top + (s8)m->x72] + 0x20;
    }
    c = m->x72 + 1;
    f = m->flags | 0x402000;
    s = m->script2 + 3;
    m->xBC = 0;
    m->flags = f;
    m->x72 = c;
    m->script2 = s;
    return 1;
}

typedef struct {
    u32 flags;      /* 0x00 */
    u8 pad04[0x10];
    u8 *script;     /* 0x14 */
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

/* Script command: draws one line of a list five lines high. On the highlighted
   line the pad moves the cursor or scrolls the list, the two arrow marks are set
   up again, and the cancel button starts the text task stored for it. */
void func_80056820(MenuEntry_80056820 *m) {
    extern s32 D_800989A8;    /* number of lines in the list */
    extern u8 D_80098A64;     /* task and entry to start on cancel */
    extern u8 D_80098A65;
    s16 before;
    s32 cancelled;

    m->script[3] = 0xED;
    m->bright = 0;
    cancelled = 0;
    if (m->cursor == m->entry) {
        if (!(m->flags & 0xC00000)) {
            before = m->cursor;
            if (!(m->padPressed & 0x4000)) {
                if (m->padPressed & 0x1000) {
                    cancelled = 1;
                    m->padHeld = 0;
                    m->padPressed = 0;
                    Sound_call(0x83, 1, 0);
                } else if (m->padPressed & 0x10) {
                    m->cursor = m->script[2] >> 4;
                    m->repeat = 0;
                    if ((u32)D_800989A8 >= 6 && before == m->cursor && Moji_list_top != 0) {
                        Sound_call(0x81, 1, 0);
                        Moji_list_top--;
                    }
                } else if ((*(s32 *)&m->padHeld & 0x100010) == 0x10) {
                    if (m->repeat > 0xC) {
                        m->cursor = m->script[2] >> 4;
                        m->repeat = 0xC;
                        if ((u32)D_800989A8 >= 6 && before == m->cursor && Moji_list_top != 0) {
                            Sound_call(0x81, 1, 0);
                            Moji_list_top--;
                        }
                    } else {
                        m->repeat++;
                    }
                } else if (m->padPressed & 0x40) {
                    m->cursor = m->script[2] & 0xF;
                    m->repeat = 0;
                    if ((u32)D_800989A8 >= 6 && before == m->cursor &&
                        Moji_list_top < (u32)D_800989A8 - 5) {
                        Sound_call(0x81, 1, 0);
                        Moji_list_top++;
                    }
                } else if ((*(s32 *)&m->padHeld & 0x400040) == 0x40) {
                    if (m->repeat > 0xC) {
                        m->cursor = m->script[2] & 0xF;
                        m->repeat = 0xC;
                        if ((u32)D_800989A8 >= 6 && before == m->cursor &&
                            Moji_list_top < (u32)D_800989A8 - 5) {
                            Sound_call(0x81, 1, 0);
                            Moji_list_top++;
                        }
                    } else {
                        m->repeat++;
                    }
                } else if (m->padPressed & 0x80) {
                    m->cursor = m->script[1] >> 4;
                    m->repeat = 0;
                } else if ((*(s32 *)&m->padHeld & 0x800080) == 0x80) {
                    if (m->repeat > 0xC) {
                        m->cursor = m->script[1] >> 4;
                        m->repeat = 0xC;
                    } else {
                        m->repeat++;
                    }
                } else if (m->padPressed & 0x20) {
                    m->cursor = m->script[1] & 0xF;
                    m->repeat = 0;
                } else if ((*(s32 *)&m->padHeld & 0x200020) == 0x20) {
                    if (m->repeat > 0xC) {
                        m->cursor = m->script[1] & 0xF;
                        m->repeat = 0xC;
                    } else {
                        m->repeat++;
                    }
                }
            }
            m->mark = m->script + 3;
            m->flags |= 0x800000;
            if (before != m->cursor) {
                Sound_call(0x81, 1, 0);
            }
            if ((u32)D_800989A8 >= 6) {
                Game_logo_kill(0);
                Game_logo_kill(1);
                if (!cancelled) {
                    if (Moji_list_top != 0 && D_800989A8 - 5 != Moji_list_top) {
                        func_80063FC0(0, 0x20003);
                        func_80063FC0(1, 0x20004);
                    } else if (Moji_list_top != 0) {
                        func_80063FC0(0, 0x20003);
                    } else if (D_800989A8 - 5 != Moji_list_top) {
                        func_80063FC0(0, 0x20004);
                    }
                }
            }
        }
        if (m->cursor == m->entry) {
            m->bright += 0x30;
            m->script[3] = 0x60;
        }
    }
    if (D_80098850 == 0) {
        D_80098830 = Moji_list_items[Moji_list_top + m->entry];
    } else {
        D_80098830 = Moji_list_items[Moji_list_top + m->entry] + 0x20;
    }
    m->script[5] = D_800987F8;
    m->bright += 0x50;
    m->entry++;
    m->script += 3;
    if (cancelled) {
        if (m->base != 0) {
            MojiTaskExec(D_80098A64, m->base, D_80098A65);
        } else {
            MojiTaskExec(D_80098A64, Moji_script_tbl[D_80098A65], 0xFF);
        }
    }
}

/* Script command: lists the shop's items for sale, or its owned items when
   selling, sets the two prices that rise with each purchase, and goes on at the
   entry for that number of lines. */
s32 func_80056D10(MOJI_TASK *m) {
    extern u8 Sce_flag[];
    extern u16 D_80097F64[];    /* first "owned" flag of each shop */
    extern u8 D_80097F68[];     /* number of items of each shop */
    extern u8 D_800988F4;
    extern s32 D_800989A8;      /* number of lines in the list */
    u8 *owned;
    u8 *known;
    u16 first;
    u8 entry;
    u8 *base;
    s32 i;
    s32 count;

    D_800989A8 = 0;
    Moji_list_top = D_800988F4;
    first = D_80097F64[D_80098850];
    owned = &Sce_flag[first >> 3];
    known = &Sce_flag[(first - 0x80) >> 3];
    if (*(s16 *)((u8 *)&Player_work + 0xB0) >= 0xA0) {
        D_8008FD3C[0x23] = D_8008FD3C[0x84];
    } else {
        D_8008FD3C[0x23] = D_8008FD3C[0x85 - (0xA0 - *(s16 *)((u8 *)&Player_work + 0xB0)) / 16];
    }
    if (Game_work.x7D >= 0x12) {
        D_8008FD3C[0x25] = D_8008FD3C[0x93];
    } else {
        D_8008FD3C[0x25] = D_8008FD3C[0x82 + Game_work.x7D];
    }
    for (i = 0; i < D_80097F68[D_80098850]; i++) {
        if (!Sce_flag_test(0x2EE)) {
            if (!((known[i >> 3] | ~owned[i >> 3]) & (0x80 >> (i & 7)))) {
                Moji_list_items[D_800989A8] = i;
                D_800989A8++;
            } else if (D_80098850 == 1) {
                if (i == 3) {
                    if (*(s16 *)((u8 *)&Player_work + 0xB0) != 0xA0) {
                        Moji_list_items[D_800989A8] = i;
                        D_800989A8++;
                    }
                } else if (i == 5) {
                    if (Game_work.x7D != 0 && Game_work.x7D < 0x63) {
                        Moji_list_items[D_800989A8] = i;
                        D_800989A8++;
                    }
                }
            }
        } else {
            if (known[i >> 3] & owned[i >> 3] & (0x80 >> (i & 7))) {
                if (D_80098850 == 1) {
                    Moji_list_items[D_800989A8] = i;
                    count = D_800989A8;
                    D_800989A8 = count + 1;
                    if (i < 0x20 || (i >= 0x24 && i < 0x38) || (i >= 0x4C && i < 0x51)) {
                        D_800989A8 = count; /* cannot be sold: take it off again */
                    }
                } else {
                    Moji_list_items[D_800989A8] = i;
                    D_800989A8++;
                }
            }
        }
    }
    if (D_800989A8 != 0) {
        if ((u32)D_800989A8 < 5) {
            entry = (m->script2 - D_800989A8)[7];
            if (entry == 0xFF) {
                m->script2 += 7;
            } else {
                base = m->x44;
                m->xC2 = entry;
                if (base != 0) {
                    m->script2 = m->x48 = base + ((u16 *)base)[entry];
                } else {
                    m->script2 = m->x48 = Moji_script_tbl[entry];
                }
                m->x3E = 0;
                m->x3C = 0;
                m->x72 = 0;
            }
        } else {
            m->script2 += 7;
        }
    } else {
        entry = m->script2[2];
        if (entry == 0xFF) {
            m->script2 += 7;
        } else {
            base = m->x44;
            m->xC2 = entry;
            if (base != 0) {
                m->script2 = m->x48 = base + ((u16 *)base)[entry];
            } else {
                m->script2 = m->x48 = Moji_script_tbl[entry];
            }
            m->x3E = 0;
            m->x3C = 0;
            m->x72 = 0;
        }
    }
    return 1;
}

s32 func_800570B0(MOJI_TASK *m) {
    u8 *s = m->script2;
    u8 c1 = s[2];
    u8 c2 = s[3];
    u8 key = s[1]; /* key/flag after c1/c2: init order pins key=$a0, flag=$v1 */
    u8 flag = Moji_flag[0];

    m->script2 = s + 4;
    if (flag == key) {
        u8 *base = m->x44;
        if (base != 0) {
            MojiTaskExec((s8)c1, base, c2);
        } else {
            MojiTaskExec((s8)c1, Moji_script_tbl[c2], 0xFF);
        }
    }
    return 1;
}

s32 func_80057124(MOJI_TASK *m) {
    s32 zenny = Game_work.zennyCount;
    m->script2 += 1;
    m->x40 = zenny;
    return 1;
}

void func_80057144(MOJI_TASK *m) {
    m->x40 = Game_work.zennyCount;
    func_8005BF10(0, m->x40, m->script += 1);
}

s32 func_80057184(MOJI_TASK *m) {
    u8 *s = m->script2;
    u8 idx = s[1];
    u8 b2 = s[2];
    u8 b3 = s[3];
    u8 b4 = s[4];

    m->script2 = s + 5;
    if (*D_8008D0D4[idx] == b2) {
        u8 *base = m->x44;
        if (base != 0) {
            MojiTaskExec((s8)b3, base, b4);
        } else {
            MojiTaskExec((s8)b3, Moji_script_tbl[b4], 0xFF);
        }
    }
    return 1;
}

s32 func_8005721C(MOJI_TASK *m) {
    D_80098930 = Moji_list_items[Moji_list_top + (s8)m->x71] + m->script2[1];
    if (Sce_flag_test(0x2EE) == 0 && func_8004327C(-D_8008FD3C[D_80098930])) {
        D_80098B6C = 1;
    } else {
        D_80098B6C = 0;
    }
    m->script2 += 2;
    return 1;
}

void Sub_screen_rb_parts_set(void);
s32 func_80043294(s32, s32, s32);

/* Script command: buys or refuses the selected shop item and applies its bonus. */
s32 func_800572C8(MOJI_TASK* m) {
    if (Sce_flag_test(0x2EE)) {
        func_80043294(D_8008FD3C[D_80098930] >> 2, 0, 0);
        Sce_flag_off(D_80098930 | 0x500);
        Sub_screen_rb_parts_set();
    } else {
        func_80043294(-D_8008FD3C[D_80098930], 0, 0);
        if (D_80098930 == 0x23) {
            *(u16*)((u8*)&Player_work + 0x6E) = *(u16*)((u8*)&Player_work + 0xB0) += 0x10;
            func_8005DA78(1);
        } else if (D_80098930 == 0x24) {
            Game_work.x7C = 3;
            Game_work.x7D = 3;
        } else if (D_80098930 == 0x25) {
            u8* p = &Game_work.x7D;
            Game_work.x7C = ++*p;
        }
        Sce_flag_on(D_80098930 | 0x500);
    }
    m->script2 += 1;
    return 1;
}

/* Script command: jumps to a random or fixed script entry. */
s32 func_80057408(MOJI_TASK* m) {
    u8 entry;
    u8* base;

    if (m->script2[0] == 0xD5) {
        entry = m->script2[rand() % m->script2[1] + 2];
    } else {
        entry = m->script2[2];
    }
    if (entry == 0xFF) {
        if (m->script2[0] == 0xD5) {
            m->script2 += m->script2[1] + 2;
        } else {
            m->script2 += 3;
        }
    } else {
        base = m->x44;
        m->xC2 = entry;
        if (base != 0) {
            m->script2 = m->x48 = base + ((u16*)base)[entry];
        } else {
            m->script2 = m->x48 = Moji_script_tbl[entry];
        }
        m->x3E = 0;
        m->x3C = 0;
        m->x72 = 0;
    }
    return 1;
}

void func_8005753C(MOJI_TASK *m) {
    u8 *p = m->script;
    if (p[0] == 0xD5) {
        m->script = p + (p[1] + 2);
    } else {
        m->script = p + 3;
    }
}

extern u16 D_8008FD7C[];

/* Script command: prints the price of the selected item. */
s32 func_80057574(MOJI_TASK* m) {
    if (Sce_flag_test(0x2EE)) {
        if (D_80098850 == 0) {
            func_8005BF10(0, D_8008FD3C[(u8)D_800BE2F7[Moji_list_top + (s8)m->x73]] >> 2,
                          m->script + 1);
        } else {
            func_8005BF10(0, D_8008FD7C[(u8)D_800BE2F7[Moji_list_top + (s8)m->x73]] >> 2,
                          m->script + 1);
        }
    } else {
        if (D_80098850 == 0) {
            func_8005BF10(0, D_8008FD3C[(u8)D_800BE2F7[Moji_list_top + (s8)m->x73]],
                          m->script + 1);
        } else {
            func_8005BF10(0, D_8008FD7C[(u8)D_800BE2F7[Moji_list_top + (s8)m->x73]],
                          m->script + 1);
        }
    }
    m->script += 1;
}

extern u8 D_80098830;
extern u8 *D_8008CBA4[];

s32 func_800576C4(MOJI_TASK *m) {
    m->stack2[m->xC0++] = m->script2 + 1;
    m->script2 = D_8008CBA4[D_80098830];
    return 1;
}

void func_80057708(MOJI_TASK *m) {
    m->stack[m->xBE++] = m->script + 1;
    m->script = D_8008CBA4[D_80098830];
}

s32 func_80057744(MOJI_TASK *m) {
    u8 b;
    u8 *base;
    u8 *p;

    if (*(u8 *)((u8 *)&Game_work + 0x7D) == *(u8 *)((u8 *)&Game_work + 0x7C)) {
        b = m->script2[1];
    } else {
        b = m->script2[2];
    }
    if (b == 0xFF) {
        m->script2 += 3;
    } else {
        m->xC2 = b;
        base = m->x44;
        if (base != 0) {
            p = base + ((u16 *)base)[b];
        } else {
            p = Moji_script_tbl[b];
        }
        m->x48 = p;
        m->script2 = p;
        m->x3E = 0;
        m->x3C = 0;
        m->x72 = 0;
    }
    return 1;
}

/* Script command: branches on whether a refill is affordable. */
s32 func_800577FC(MOJI_TASK* m) {
    u8 entry;
    u8* base;

    if (func_8004327C(-((Game_work.x7D - Game_work.x7C) * 10)) == 0) {
        entry = m->script2[1];
    } else if ((s16)Game_work.x60 >= 0x80 && func_8004327C(-1) == 0) {
        entry = m->script2[3];
    } else {
        entry = m->script2[2];
    }
    if (entry == 0xFF) {
        m->script2 += 4;
    } else {
        base = m->x44;
        m->xC2 = entry;
        if (base != 0) {
            m->script2 = m->x48 = base + ((u16*)base)[entry];
        } else {
            m->script2 = m->x48 = Moji_script_tbl[entry];
        }
        m->x3E = 0;
        m->x3C = 0;
        m->x72 = 0;
    }
    return 1;
}

s32 func_80043294(s32, s32, s32);

s32 func_80057924(MOJI_TASK *m) {
    s32 v;
    s32 d; /* distinct local for the delta: reusing `v` mirrors $v0/$v1 */

    if (m->script2[1] == 0) {
        d = Game_work.x7D - Game_work.x7C;
        func_80043294(-(d * 10), 0, 0);
        v = Game_work.x7D;
    } else {
        func_80043294(-Game_work.zennyCount, 0, 0);
        v = Game_work.x7D;
    }
    Game_work.x7C = v;
    m->script2 += 2;
    return 1;
}

void func_800579D8(MOJI_TASK *m) {
    func_8005BF10(1, (Game_work.x7D - Game_work.x7C) * 10, m->script += 1);
}

s32 func_80057A24(MOJI_TASK *m) {
    m->stack2[m->xC0++] = m->script2 + 1;
    Sce_flag_on(D_80098830 | 0x500);
    m->script2 = D_8008CBA4[D_80098830];
    return 1;
}

void func_80057A94(MOJI_TASK *m) {
    m->stack[m->xBE++] = m->script + 1;
    m->script = D_8008CBA4[D_80098830];
}

s32 func_80057AD0(MOJI_TASK *m) {
    m->stack2[m->xC0++] = m->script2 + 2;
    m->script2 = D_8008CBA4[m->script2[1]];
    return 1;
}

void func_80057B24(MOJI_TASK *m) {
    m->stack[m->xBE++] = m->script + 2;
    m->script = D_8008CBA4[m->script[1]];
}

// func_80043294 is called for effect only, but declaring it s32 (its real
// return type) keeps $v0 reserved across the call so script2 lands in $v1
// and the `return 1` fills the load-delay slot — matches the original.
s32 func_80043294(s32, s32, s32);

s32 func_80057B70(MOJI_TASK *m) {
    func_80043294(D_80098AF4, 0, 0);
    m->script2 += 1;
    return 1;
}

s32 func_80057BB4(MOJI_TASK *m) {
    func_80043294(-D_80098AF4, 0, 0);
    m->script2 += 1;
    return 1;
}

s32 func_80057BFC(MOJI_TASK *m) {
    return func_8005BF10(1, D_80098AF4, m->script += 1);
}

s32 func_80057C2C(MOJI_TASK *m) {
    u32 i;
    s32 count;
    s32 mask;
    u8 *p;
    u8 *q;
    u8 op;

    q = &D_800BE3DB;
    count = 0;
    for (i = 0, mask = 0x80, p = Moji_list_items; i < 8; i++) {
        if (*q & (mask >> i)) {
            *p++ = i;
            count++;
        }
    }
    Moji_list_items[count] = 8;

    op = m->script2[count];
    if (op == 0xFF) {
        m->script2 += 9;
    } else {
        m->xC2 = op;
        if (m->x44 != 0) {
            m->script2 = m->x48 = m->x44 + *(u16 *)(m->x44 + op * 2);
        } else {
            m->script2 = m->x48 = Moji_script_tbl[op];
        }
        m->x3E = 0;
        m->x3C = 0;
        m->x72 = 0;
    }
    return 1;
}

s32 func_80057D00(MOJI_TASK *m) {
    m->stack2[m->xC0++] = m->script2 + 2;
    m->script2 = D_8008CE10[Moji_list_items[m->script2[1]]];
    return 1;
}

void func_80057D60(MOJI_TASK *m) {
    m->stack[m->xBE++] = m->script + 2;
    m->script = D_8008CE10[Moji_list_items[m->script[1]]];
}

extern u8 Moji_list_items[];

s32 func_80057DB8(MOJI_TASK *m) {
    u32 f = *(u32*)Moji_flag;
    u32 hi = f & ~0xFF;
    *(u32*)Moji_flag = hi;
    *(u32*)Moji_flag = hi | Moji_list_items[f & 0xFF];
    m->script2 += 1;
    return 1;
}

s32 func_80057DF4(MOJI_TASK *m) {
    u32 i; /* sltiu in the original */

    for (i = 0; i < 3; i++) {
        /* the cast keeps &x84_tbl (GW+0x84) as the materialized base with
           vals' +4 in the lhu offset; direct .x84_tbl[..].vals[i] folds the
           +4 into the symbol addend (different bytes) */
        m->script2[i + 1] = ((GW84_ENTRY *)&Game_work.x84_tbl)[D_800989D4].vals[i];
    }
    m->script2 += 1;
    return 1;
}

extern u8 D_80097FF4[];
extern s32 D_800989E0;
extern s32 D_800989EC;
void func_8005BFC0(s32, u8*);
void func_8005C0E4(s32, u8*);

/* Script command: writes a number or name into the text stream. */
void func_80057E50(MOJI_TASK* m) {
    s32 kind = m->script[1];

    if (kind == 0) {
        func_8005BFC0(D_800989E0, m->script + 3);
    } else if (kind == 1) {
        func_8005BFC0(*(s32*)&Game_work.x84_tbl[m->script[2]], m->script + 3);
    } else if (kind == 2) {
        func_8005C0E4(*(s32*)&Game_work.x84_tbl[m->script[2]], m->script + 8);
        m->script[3] = 0xC6;
        m->script[4] = 0xC6;
        m->script[5] = 0xC6;
        m->script[6] = 0xC6;
        m->script[7] = 0xC6;
    } else if (kind == 3) {
        func_8005C0E4(D_800989EC, m->script + 8);
        m->script[3] = 0xC6;
        m->script[4] = 0xC6;
        m->script[5] = 0xC6;
        m->script[6] = 0xC6;
        m->script[7] = 0xC6;
    } else if (kind == 4) {
        m->script[3] = D_80097FF4[0];
        m->script[4] = D_80097FF4[1];
        m->script[5] = D_80097FF4[2];
        m->script[6] = D_80097FF4[3];
        m->script[7] = D_80097FF4[4];
        m->script[8] = D_80097FF4[5];
        m->script[9] = D_80097FF4[6];
        m->script[10] = D_80097FF4[7];
    }
    m->script += 3;
}

typedef struct {
    u32 flags;      /* 0x00 */
    u8 pad04[0x68];
    u8* script2;    /* 0x6C */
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

extern u8 D_800986E0;
extern s8 D_800986E4;

/* Script command: lets the player enter a code one character at a time. Returns 1 when finished. */
u16 func_80057FF8(NameEntry_80057FF8* m) {
    extern u8 D_8008D0AC[];
    u16 i;
    u16 done;
    u8 cursor;
    s32 cursorSign;
    s32 held;
    GW84_ENTRY* entry;

    if (!(m->flags & 0x1000000)) {
        m->flags |= 0x1000000;
        m->repeat = 0;
        m->choice = 0;
        m->length = m->script2[1];
        m->cursor = m->blink = 0;
        D_800986E0 = 0x60;
        D_800986E4 = 2;
        for (i = 0; i < m->length; i++) {
            (m->script2 - (m->length - i) * 3)[2] = D_8008D0AC[0];
        }
    }
    done = 0;
    m->flags |= 0x10000000;
    cursor = m->cursor;
    cursorSign = cursor << 24;
    held = *(s32*)&m->padHeld;
    if (held & 0x40200000) {
        m->cursor = cursor + 1;
        if (m->cursor >= m->length) {
            m->flags &= ~0x1000000;
            entry = &((GW84_ENTRY*)&Game_work.x84_tbl)[D_800989D4];
            for (i = 0; i < m->length; i++) {
                entry->vals[i] =
                    (m->script2 - (m->length - i) * 3)[2];
            }
            done = 1;
        } else {
            for (i = 0; i < 0x25; i++) {
                if ((m->script2 - (m->length - m->cursor) * 3)[2] == D_8008D0AC[i]) {
                    break;
                }
            }
            m->choice = i;
        }
        Sound_call(0x82, 1, 0);
    } else if (held & 0x10800000) {
        if (cursorSign != 0) {
            m->cursor = cursor - 1;
        }
        Sound_call(0x83, 1, 0);
        for (i = 0; i < 0x25; i++) {
            if ((m->script2 - (m->length - m->cursor) * 3)[2] == D_8008D0AC[i]) {
                break;
            }
        }
        m->choice = i;
    } else {
        if (m->padPressed & 0x10) {
            m->repeat = 0;
            m->choice++;
            Sound_call(0x81, 1, 0);
        } else if ((held & 0x100010) == 0x10) {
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
        } else if ((held & 0x400040) == 0x40) {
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
            (m->script2 - (m->length - i) * 3)[1] = 0x50;
        }
        (m->script2 - (m->length - m->cursor) * 3)[2] = D_8008D0AC[m->choice];
        (m->script2 - (m->length - m->cursor) * 3)[1] = D_800986E0;
        D_800986E0 += D_800986E4;
        if (D_800986E0 == 0x90 || D_800986E0 == 0x60) {
            D_800986E4 = -D_800986E4;
        }
    } else {
        for (i = 0; i < m->length; i++) {
            (m->script2 - (m->length - i) * 3)[1] = 0x80;
        }
        m->script2 += 2;
    }
    m->flags |= 0x800000;
    return done;
}

extern u16 D_8008D8EC[][5][4];
extern u8 D_8008D029[];
extern u8 D_80097FDC[];
extern u8 D_80097FE2;
extern u8 D_80097FE4[];
extern u8 D_80097FEC[];

/* Script command: copies the name of the selected part into the text stream. */
s32 func_8005851C(MOJI_TASK* m) {
    u8 slot = m->script2[1];
    u16* row = D_8008D8EC[D_800989D4][slot];
    s8* sel;
    u8* str;
    s32 i;

    if (D_800989D4 != 0) {
        sel = &((s8(*)[8])((u8*)&Player_work + 0x4FC))[D_800989D4][slot];
    } else {
        sel = (s8*)((u8*)&Player_work + 0x4F4 + slot);
    }
    if (row[0] == 0) {
        str = D_80097FEC;
    } else if (row[*sel] == 0) {
        str = D_80097FE4;
    } else {
        D_80097FE2 = D_8008D029[*sel];
        str = D_80097FDC;
    }
    for (i = 0; i < 8; i++) {
        m->script2[i + 2] = str[i];
    }
    m->script2 += 2;
    return 1;
}

/* Script command: calls a sub-script chosen by the state of the selected part. */
s32 func_8005861C(MOJI_TASK* m) {
    u8 slot;
    u16* row;
    s8* sel;
    u8 entry;
    u8* base;

    m->stack2[m->xC0++] = m->script2 + 5;
    slot = m->script2[1];
    row = D_8008D8EC[D_800989D4][slot];
    if (D_800989D4 != 0) {
        sel = &((s8(*)[8])((u8*)&Player_work + 0x4FC))[D_800989D4][slot];
    } else {
        sel = (s8*)((u8*)&Player_work + 0x4F4 + slot);
    }
    if (row[0] == 0) {
        entry = m->script2[2];
        *(u32*)Moji_flag &= ~0x20000;
    } else if (row[*sel] == 0) {
        entry = m->script2[3];
        *(u32*)Moji_flag &= ~0x20000;
    } else {
        entry = m->script2[4];
        *(u32*)Moji_flag |= 0x20000;
    }
    base = m->x44;
    m->xC2 = entry;
    m->script2 = base + ((u16*)base)[entry];
    return 1;
}

void func_80058740(MOJI_TASK *m) {
    u8 *base;
    m->stack[m->xBE++] = m->script + 5;
    base = m->x44;
    m->script = base + *(u16*)(base + m->xC2 * 2);
}

s32 func_80058788(MOJI_TASK *m) {
    u32 f = m->flags | 0x400800; /* f-before-n order pins the lui pair order */
    s32 n = m - Moji_work;
    u8 c = m->x72 + 1;
    u8 *s = m->script2 + 5;

    m->xBC = 0;
    m->flags = f;
    m->x72 = c;
    m->script2 = s;
    Moji_flag3 &= ~(0x20000 << n);
    return 1;
}

typedef struct {
    u32 flags;      /* 0x00 */
    u8 pad04[0x10];
    u8* script;     /* 0x14 */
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

/* Script command: draws one menu entry and, on the highlighted one, moves the cursor with the pad. */
void func_800587F8(MenuEntry_800587F8* m) {
    s16 before;

    m->script[5] = 0xED;
    m->bright = 0;
    if (m->cursor == m->entry && !(m->flags & 0xC00000)) {
        Moji_flag3 &= ~(0x20000 << ((MOJI_TASK*)m - Moji_work));
        before = m->cursor;
        if (!(Moji_work[0].flags & 0x80000000) && !(m->padPressed & 0x4000)) {
            if (m->padPressed & 0x10) {
                m->cursor = m->script[1];
                m->repeat = 0;
            } else if ((*(s32*)&m->padHeld & 0x100010) == 0x10) {
                if (m->repeat > 0xC) {
                    m->cursor = m->script[1];
                    m->repeat = 0xC;
                } else {
                    m->repeat++;
                }
            } else if (m->padPressed & 0x40) {
                m->cursor = m->script[2];
                m->repeat = 0;
            } else if ((*(s32*)&m->padHeld & 0x400040) == 0x40) {
                if (m->repeat > 0xC) {
                    m->cursor = m->script[2];
                    m->repeat = 0xC;
                } else {
                    m->repeat++;
                }
            } else if (m->padPressed & 0x80) {
                m->cursor = m->script[3];
                m->repeat = 0;
            } else if ((*(s32*)&m->padHeld & 0x800080) == 0x80) {
                if (m->repeat > 0xC) {
                    m->cursor = m->script[3];
                    m->repeat = 0xC;
                } else {
                    m->repeat++;
                }
            } else if (m->padPressed & 0x20) {
                m->cursor = m->script[4];
                m->repeat = 0;
            } else if ((*(s32*)&m->padHeld & 0x200020) == 0x20) {
                if (m->repeat > 0xC) {
                    m->cursor = m->script[4];
                    m->repeat = 0xC;
                } else {
                    m->repeat++;
                }
            }
        }
        if (!(*(u32*)Moji_flag & 0x20000)) {
            m->script[5] = 0x60;
        } else {
            m->script[5] = 0xED;
        }
        m->bright += 0x30;
        m->mark = m->script + 5;
        m->flags |= 0x800000;
        if (before != m->cursor) {
            Sound_call(0x81, 1, 0);
            Moji_flag3 |= 0x20000 << ((MOJI_TASK*)m - Moji_work);
        }
    }
    m->bright += 0x50;
    m->entry++;
    m->script += 5;
}

/* Script command: waits for a yes or no button and records the answer. */
s32 func_80058AEC(MOJI_TASK* m) {
    s16 wait;

    if (!(m->flags & 0x1000000)) {
        m->flags |= 0x1000000;
        m->flags &= ~0x8000;
        m->x4 = 5;
    }
    m->flags &= ~0x400000;
    if (*(u32*)Moji_flag & 0x8000000) {
        *(u32*)Moji_flag |= 0x20000;
    } else {
        *(u32*)Moji_flag &= ~0x20000;
    }
    wait = m->x4;
    if (wait <= 0) {
        if (m->xBA & 0x4000) {
            *(s32*)Moji_flag &= ~0xFF;
            *(s32*)Moji_flag |= 0x40000000 | m->x71;
        } else if (m->xBA & 0x1000) {
            *(u32*)Moji_flag &= ~0xFF;
            *(u32*)Moji_flag |= 0x20000000 | ((m->x72 - 1) & 0xFF);
        }
    } else {
        m->x4 = wait - 1;
    }
    m->x78 = 0x80;
    return 0;
}

s32 func_80058C08(MOJI_TASK *m) {
    m->x3D = m->script2[1];
    m->script2 += 2;
    return 1;
}

s32 func_80058C28(MOJI_TASK *m) {
    u16 sp = m->xC0;
    m->xC0 = sp + 1;
    m->stack2[sp] = m->script2 + 3;
    if (Sce_flag_test((u16)func_80054410(m->script2 + 1))) {
        m->script2 = D_8008BAA4[(u16)func_80054410(m->script2 + 1)];
    } else {
        m->script2 = D_8008CE58;
    }
    return 1;
}

void func_80058CC8(MOJI_TASK *m) {
    m->stack[m->xBE++] = m->script + 3;
    if (Sce_flag_test((u16)func_80054410(m->script + 1))) {
        m->script = D_8008BAA4[(u16)func_80054410(m->script + 1)];
    } else {
        m->script = D_8008CE58;
    }
}

void func_80058D64(MOJI_TASK *m) {
    m->x10 = func_80054410(m->script + 1);
    m->x12 = func_80054410(m->script + 3);
    m->script += 5;
}

extern u8 D_800BE377;
extern u8 Moji_list_top;

s32 func_80058DB4(MOJI_TASK *m) {
    u8 c;
    s32 i;
    u8 *p;

    c = 0xFF;
    i = 0x7F;
    p = &D_800BE377;
    Moji_list_top = 0;
    m->script2 += 1;
    for (; i >= 0; i--) { *p-- = c; }
    return 1;
}

extern s32 D_800989A8;
extern u8 D_800BE420[];

void func_80058DEC(MOJI_TASK *m) {
    s32 i;
    u8 *t = D_800BE420;

    D_800989A8 = 0;
    for (i = 0; i < 0x40; i++) {
        if (t[i >> 3] & (0x80 >> (i & 7))) {
            Moji_list_items[D_800989A8] = i;
            D_800989A8++;
        }
    }
    for (i = D_800989A8; i < 0x80; i++) {
        Moji_list_items[i] = 0xFF;
    }
    m->script += 1;
}

extern u8 D_80098851;

s32 func_80058EA0(MOJI_TASK *m) {
    u32 f = m->flags | 0x402800; /* f-before-n order pins the lui pair order */
    s32 n = m - Moji_work;
    u8 c = m->x72 + 1;
    u8 *s = m->script2 + 5;

    m->xBC = 0;
    m->flags = f;
    m->x72 = c;
    m->script2 = s;
    D_80098851 = 0xFF;
    Moji_flag3 &= ~(0x20000 << n);
    return 1;
}

typedef struct {
    u32 flags;      /* 0x00 */
    u8 pad04[0x10];
    u8* script;     /* 0x14 */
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

/* Script command: draws one entry of a scrolling list and moves the cursor or the list with the pad. */
void func_80058F18(MenuEntry_80058F18* m) {
    s16 before;
    s32 mask;

    if (D_80098851 == m->entry + Moji_list_top && (D_80098960 & 1)) {
        m->script[5] = 0x60;
        m->bright = 0x10;
    } else {
        m->script[5] = 0xED;
        m->bright = 0;
    }
    if (m->cursor == m->entry && !(m->flags & 0xC00000)) {
        mask = 0x20000 << ((MOJI_TASK*)m - Moji_work);
        Moji_flag3 &= ~mask;
        before = m->cursor;
        if (!(m->padPressed & 0x4000)) {
            if (m->padPressed & 0x10) {
                m->cursor = m->script[1];
                m->repeat = 0;
                if (before == m->cursor && Moji_list_top != 0) {
                    Moji_flag3 |= mask;
                    Sound_call(0x81, 1, 0);
                    Moji_list_top -= 2;
                }
            } else if ((*(s32*)&m->padHeld & 0x100010) == 0x10) {
                if (m->repeat > 0xC) {
                    m->cursor = m->script[1];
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
                m->cursor = m->script[2];
                m->repeat = 0;
                if (before == m->cursor && Moji_list_top < D_800989D4) {
                    Moji_flag3 |= mask;
                    Sound_call(0x81, 1, 0);
                    Moji_list_top += 2;
                }
            } else if ((*(s32*)&m->padHeld & 0x400040) == 0x40) {
                if (m->repeat > 0xC) {
                    m->cursor = m->script[2];
                    m->repeat = 0xC;
                    if (before == m->cursor && Moji_list_top < D_800989D4) {
                        Moji_flag3 |= mask;
                        Sound_call(0x81, 1, 0);
                        Moji_list_top += 2;
                    }
                } else {
                    m->repeat++;
                }
            } else if (m->padPressed & 0x80) {
                m->cursor = m->script[3];
                m->repeat = 0;
            } else if ((*(s32*)&m->padHeld & 0x800080) == 0x80) {
                if (m->repeat > 0xC) {
                    m->cursor = m->script[3];
                    m->repeat = 0xC;
                } else {
                    m->repeat++;
                }
            } else if (m->padPressed & 0x20) {
                m->cursor = m->script[4];
                m->repeat = 0;
            } else if ((*(s32*)&m->padHeld & 0x200020) == 0x20) {
                if (m->repeat > 0xC) {
                    m->cursor = m->script[4];
                    m->repeat = 0xC;
                } else {
                    m->repeat++;
                }
            }
        }
        m->script[5] = 0x60;
        m->bright = 0x30;
        m->mark = m->script + 5;
        m->flags |= 0x800000;
        if (before != m->cursor) {
            Sound_call(0x81, 1, 0);
            Moji_flag3 |= 0x20000 << ((MOJI_TASK*)m - Moji_work);
        }
    }
    m->bright += 0x50;
    m->entry++;
    m->script += 5;
}

/* Script command: handles the yes/no answer for the selected list entry. */
s32 func_800592FC(MOJI_TASK* m) {
    s16 wait;
    u8 entry;

    if (!(m->flags & 0x1000000)) {
        m->flags |= 0x1000000;
        m->flags &= ~0x8000;
        m->x4 = 5;
    }
    m->flags &= ~0x400000;
    wait = m->x4;
    if (wait <= 0) {
        Game_logo_kill(0);
        Game_logo_kill(1);
        if (m->xBA & 0x4000) {
            *(u32*)Moji_flag &= ~0xFF;
            entry = Moji_list_items[Moji_list_top + (s8)m->x71];
            if (entry != 0xFF) {
                *(u32*)Moji_flag |= 0x40000000 | ((entry + 0x40) & 0xFF);
            } else {
                *(u32*)Moji_flag |= 0x400000FF;
            }
        } else {
            if (Moji_list_top != 0 && Moji_list_top < D_800989D4) {
                func_80063FC0(0, 0x2001A);
                func_80063FC0(1, 0x2001B);
            } else if (Moji_list_top != 0) {
                func_80063FC0(0, 0x2001A);
            } else if (Moji_list_top < D_800989D4) {
                func_80063FC0(0, 0x2001B);
            }
        }
    } else {
        m->x4 = wait - 1;
    }
    entry = Moji_list_items[Moji_list_top + (s8)m->x71];
    if (entry != 0xFF) {
        Moji_flag3 = (entry + 0x40) & 0xFF;
    } else {
        Moji_flag3 = entry;
    }
    m->x78 = 0x80;
    return 0;
}

s32 func_800594CC(MOJI_TASK *m) {
    m->stack2[m->xC0++] = m->script2 + 1;
    m->script2 = D_8008CCA4[D_800BE2F7[Moji_list_top + m->x72]];
    return 1;
}

void func_80059530(MOJI_TASK *m) {
    m->stack[m->xBE++] = m->script + 1;
    m->script = D_8008CCA4[D_800BE2F7[Moji_list_top + m->x73]];
}

extern u8 *D_8008CBA0[];

s32 func_8005958C(MOJI_TASK *m) {
    s32 idx;

    m->stack2[m->xC0++] = m->script2 + 3;
    if (m->script2[1] != 0) {
        idx = (s8)Player_work.remap454[m->script2[2] + Moji_list_top];
    } else {
        m->script2[-1] = 0;
        if (*(u32 *)Moji_flag & 0x20000) {
            if (m->script2[2] == (s8)m->x71) {
                m->script2[-1] = 3;
            }
        }
        idx = (s8)Player_work.remap450[m->script2[2]];
    }
    m->script2 = D_8008CBA0[idx];
    return 1;
}

void func_80059660(MOJI_TASK *m) {
    s32 idx;

    m->stack[m->xBE++] = m->script + 3;
    if (m->script[1] != 0) {
        idx = (s8)Player_work.remap454[m->script[2] + Moji_list_top];
    } else {
        m->script[-1] = 0;
        if (*(u32 *)Moji_flag & 0x20000) {
            if (m->script[3] == (s8)m->x71) {
                m->script[-1] = 3;
            }
        }
        idx = (s8)Player_work.remap450[m->script[2]];
    }
    m->script = D_8008CBA0[idx];
}

/* Script command: confirms or cancels equipping the highlighted part. */
s32 func_80059728(MOJI_TASK* m) {
    s16 wait;

    if (!(m->flags & 0x1000000)) {
        m->flags |= 0x1000000;
        m->flags &= ~0x8000;
        m->x4 = 5;
        m->x71 = m->x79[0];
    }
    m->x78 = 0x80;
    m->flags &= ~0x400000;
    Moji_flag3 = Player_work.remap450[(s8)Moji_work[1].x71];
    Moji_flag3 = Moji_flag3 |
                 (Player_work.remap454[Moji_list_top + Moji_work[2].x79[0]] << 8) | 0x10000;
    wait = m->x4;
    if (wait <= 0) {
        if (*(u32*)&m->xB8 & 0x10080000) {
            Sound_call(0x83, 1, 0);
            m->flags &= ~0x1000000;
            m->x79[0] = m->x71;
            MojiTaskExec(m->script2[3], m->x44, m->script2[4]);
            return 0;
        }
        if (m->xBA & 0x4000) {
            Sound_call(0x82, 1, 0);
            m->flags &= ~0x1000000;
            MojiTaskExec(m->script2[1], m->x44, m->script2[2]);
            *(u32*)Moji_flag |= 0x28000;
            m->x79[0] = m->x71;
        }
    } else {
        m->x4 = wait - 1;
    }
    return 0;
}

extern u8 D_80098B2D;

/* Script command: swaps the equipped part with the highlighted one, or scrolls. */
s32 func_800598C8(MOJI_TASK* m) {
    s16 wait;
    u8* slot;
    u8 part;
    u8* base;
    u8 first;
    u8 second;

    if (!(m->flags & 0x1000000)) {
        m->flags |= 0x1000000;
        m->flags &= ~0x8000;
        m->x4 = 5;
        m->x71 = m->x79[0];
    }
    m->flags &= ~0x400000;
    Moji_flag3 = Player_work.remap450[(s8)Moji_work[1].x71];
    Moji_flag3 = Moji_flag3 |
                 (Player_work.remap454[Moji_list_top + (s8)Moji_work[2].x71] << 8);
    wait = m->x4;
    if (wait <= 0) {
        Game_logo_kill(0);
        Game_logo_kill(1);
        if (*(u32*)&m->xB8 & 0x10080000) {
            Sound_call(0x83, 1, 0);
            base = m->x44;
            m->x79[0] = m->x71;
            m->flags &= ~0x1000000;
            *(u32*)Moji_flag &= 0xFFFD7FFF;
            second = m->script2[4];
            first = m->script2[3];
            m->xC2 = second;
            MojiTaskExec(m->script2[1], base, m->script2[2]);
            MojiTaskExec(first, base, second);
        } else if (m->xBA & 0x4000) {
            Sound_call(0x82, 1, 0);
            slot = &Player_work.remap454[(s8)m->x71 + Moji_list_top];
            part = *slot;
            *slot = Player_work.remap450[D_80098B2D];
            Player_work.remap450[D_80098B2D] = part;
            Sub_screen_rb_parts_set();
            base = m->x44;
            m->x79[0] = m->x71;
            m->flags &= ~0x1000000;
            *(u32*)Moji_flag &= 0xFFFD7FFF;
            second = m->script2[4];
            first = m->script2[3];
            m->xC2 = second;
            MojiTaskExec(m->script2[1], base, m->script2[2]);
            MojiTaskExec(first, base, second);
        } else {
            if (Moji_list_top != 0 && Moji_list_top < D_800989D4) {
                func_80063FC0(0, 0x20018);
                func_80063FC0(1, 0x20019);
            } else if (Moji_list_top != 0) {
                func_80063FC0(0, 0x20018);
            } else if (Moji_list_top < D_800989D4) {
                func_80063FC0(0, 0x20019);
            }
        }
    } else {
        m->x4 = wait - 1;
    }
    return 0;
}

/* Script command: builds the list of unfinished projects and jumps to its entry. */
s32 func_80059B44(MOJI_TASK* m) {
    s32 n = 0;
    u8 entry;
    u8* base;

    if (Sce_flag_test(0x23D) && *(s32*)&Game_work.x20[8] != 500) {
        Moji_list_items[n++] = 0;
    }
    if (Sce_flag_test(0x23E) && *(s32*)&Game_work.x20[12] != 200) {
        Moji_list_items[n++] = 1;
    }
    if (Sce_flag_test(0x23F) && *(s32*)&Game_work.x20[16] != 250) {
        Moji_list_items[n++] = 2;
    }
    if (Sce_flag_test(0x240) && *(s32*)&Game_work.x20[20] != 200) {
        Moji_list_items[n++] = 3;
    }
    if (Game_work.x62[4] * 150 != *(s32*)&Game_work.x20[24]) {
        Moji_list_items[n++] = 5;
    }
    if (Game_work.x62[5] * 180 != *(s32*)&Game_work.x20[28]) {
        Moji_list_items[n++] = 4;
    }
    Moji_list_items[n] = 6;
    entry = m->script2[1] + 6;
    entry -= n;
    m->xC2 = entry;
    base = m->x44;
    m->script2 = m->x48 = base + ((u16*)base)[entry];
    m->x3E = 0;
    m->x3C = 0;
    m->x72 = 0;
    return 1;
}

extern s32 D_8008AF00[];

/* Script command: prints what a project still costs and calls its description. */
s32 func_80059D20(MOJI_TASK* m) {
    s32 slot = m->script2[1];
    u32 item = Moji_list_items[slot];
    s32 cost = D_8008AF00[item];

    if (item < 4) {
        func_8005BF10(0, cost - *(s32*)&Game_work.x20[8 + item * 4], m->script2 + 7);
    } else {
        func_8005BF10(0, *((u8*)&Game_work + 0x6B - item) * cost -
                             *(s32*)((u8*)&Game_work + 0x4C - item * 4),
                      m->script2 + 7);
    }
    m->stack2[m->xC0++] = m->script2 + 2;
    do {
        m->script2 = D_8008CE5C[Moji_list_items[slot]];
    } while (0);
    return 1;
}

void func_80059E24(MOJI_TASK *m) {
    s32 i = m->script[1];
    m->stack[m->xBE++] = m->script + 2;
    m->script = D_8008CE5C[Moji_list_items[i]];
}

typedef struct {
    u32 flags;      /* 0x00 */
    s16 delay;      /* 0x04 */
    u8 pad06[0x66];
    u8* script2;    /* 0x6C */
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

/* Script command: lets the player enter an amount of zenny digit by digit. Returns 1 when finished. */
u16 func_80059E74(AmountEntry_80059E74* m) {
    extern u8 D_8008D028[];
    extern u8 D_800986E8;
    extern s8 D_800986EC;
    extern u32 D_800987E0;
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
        m->length = m->script2[1];
        m->blink = 0;
        m->cursor = 4;
        m->delay = 5;
        D_800986E8 = 0x60;
        D_800986EC = 2;
        for (i = 0; i < m->length; i++) {
            (m->script2 - (m->length - i) * 3)[2] = D_8008D028[0];
        }
    }
    done = 0;
    m->flags |= 0x10000000;
    cursor = m->cursor;
    cursorSign = cursor << 24;
    delay = m->delay;
    if (delay <= 0) {
        if (m->padPressed & 0x4000) {
            if (D_800987E0 != 0) {
                Sound_call(0x82, 1, 0);
                m->flags &= ~0x1000000;
                done = 1;
            } else {
                Sound_call(0x1C6, 1, 0);
            }
        } else if (m->padPressed & 0x1000) {
            Sound_call(0x83, 1, 0);
            D_800987E0 = 0;
            m->flags &= ~0x1000000;
            done = 1;
        } else if (m->padPressed & 0x20) {
            m->cursor = cursor + 1;
            if (m->cursor < m->length - 1) {
                for (i = 0; i < 10; i++) {
                    if ((m->script2 - (m->length - m->cursor) * 3)[2] == D_8008D028[i]) {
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
                if ((m->script2 - (m->length - m->cursor) * 3)[2] == D_8008D028[i]) {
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
            (m->script2 - (m->length - i) * 3)[1] = 0x50;
        }
        (m->script2 - (m->length - m->cursor) * 3)[2] = D_8008D028[m->digit];
        (m->script2 - (m->length - m->cursor) * 3)[1] = D_800986E8;
        D_800986E8 += D_800986EC;
        if (D_800986E8 == 0x90 || D_800986E8 == 0x60) {
            D_800986EC = -D_800986EC;
        }
        D_800987E0 = 0;
        for (i = 0; i < m->length - 1; i++) {
            D_800987E0 *= 10;
            D_800987E0 += (m->script2 - (m->length - i) * 3)[2] - D_8008D028[0];
        }
        if (func_8004327C(-D_80098AF4)) {
            limit = Game_work.zennyCount;
        } else {
            limit = D_80098AF4;
        }
        if (D_800987E0 > limit) {
            func_8005BF10(2, limit, Moji_list_items);
            for (i = 0; i < m->length - 1; i++) {
                (m->script2 - (m->length - i) * 3)[2] = Moji_list_items[i + 1];
            }
            D_800987E0 = limit;
            m->digit = (m->script2 - (m->length - m->cursor) * 3)[2] - D_8008D028[0];
        }
    } else {
        func_8005BF10(2, D_800987E0, Moji_list_items);
        for (i = 0; i < m->length - 1; i++) {
            (m->script2 - (m->length - i) * 3)[2] = Moji_list_items[i + 1];
        }
        for (i = 0; i < m->length; i++) {
            (m->script2 - (m->length - i) * 3)[1] = 0x80;
        }
        m->script2 += 2;
    }
    m->flags |= 0x800000;
    return done;
}

s32 func_8005A598(MOJI_TASK *m) {
    u8 b;
    u8 *base;

    if (m->script2[1] <= *(s16 *)((u8 *)&Game_work + 0x60) &&
        *(s16 *)((u8 *)&Game_work + 0x60) <= m->script2[2]) {
        b = m->script2[3];
    } else {
        b = m->script2[4];
    }
    if (b == 0xFF) {
        m->script2 += 5;
    } else {
        base = m->x44;
        m->xC2 = b;
        m->x48 = m->script2 = base + ((u16 *)base)[b];
    }
    return 1;
}

/* Script command: moves an equipped part between slots from the list menu. */
s32 func_8005A634(MOJI_TASK* m) {
    s16 wait;
    u8* slot;
    u8 part;
    u8* base;

    if (!(m->flags & 0x1000000)) {
        m->flags |= 0x1000000;
        m->flags &= ~0x8000;
        m->x4 = 5;
        m->x71 = m->x79[0];
        D_80098851 = 0xFF;
    }
    m->flags &= ~0x400000;
    wait = m->x4;
    if (wait <= 0) {
        Game_logo_kill(0);
        Game_logo_kill(1);
        if (*(u32*)&m->xB8 & 0x10080000) {
            Sound_call(0x83, 1, 0);
            m->x79[0] = m->x71;
            m->flags &= ~0x1000000;
            MojiTaskExec(m->script2[1], m->x44, m->script2[2]);
            D_80098851 = 0xFF;
        } else if (m->xBA & 0x4000) {
            Sound_call(0x82, 1, 0);
            if (D_80098851 != 0xFF) {
                base = Player_work.remap454;
                slot = &base[(s8)m->x71 + Moji_list_top];
                part = *slot;
                *slot = Player_work.remap454[D_80098851];
                Player_work.remap454[D_80098851] = part;
                Sub_screen_rb_parts_set();
                m->x79[0] = m->x71;
                D_80098851 = 0xFF;
            } else {
                D_80098851 = m->x71 + Moji_list_top;
            }
        } else {
            if (Moji_list_top != 0 && Moji_list_top < D_800989D4) {
                func_80063FC0(0, 0x20018);
                func_80063FC0(1, 0x20019);
            } else if (Moji_list_top != 0) {
                func_80063FC0(0, 0x20018);
            } else if (Moji_list_top < D_800989D4) {
                func_80063FC0(0, 0x20019);
            }
        }
    } else {
        m->x4 = wait - 1;
    }
    return 0;
}

void func_8005A858(MOJI_TASK *m) {
    m->x10 += 0xC;
    m->script += 1;
}

#include "stage_moji_window.h"

/* Script command: opens a text window with a sliding animation. */
void func_8005A874(MOJI_TASK* m) {
    MojiWindow* w = (MojiWindow*)m;
    s32 margin;

    switch (w->state) {
    case 0:
        w->speed = 8;
        w->flags |= 0x14000000;
        w->saved = w->flags & 0x8000000;
        w->flags |= 0x8000000;
        margin = w->script2[2];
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
            w->script2 += 3;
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
    u8* script2;         /* 0x6C */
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

/* Script command: shows a window frame at once in state 0 and hides it in state 2. */
void func_8005AB78(MOJI_TASK* m) {
    MojiFrame_8005AB78* w = (MojiFrame_8005AB78*)m;

    switch (w->state) {
    case 0:
        w->flags |= 0x6000000;
        w->state += 2;
        w->marginX = w->marginY = w->script2[2];
        w->script2 += 3;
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
    u8* script2;         /* 0x6C */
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

/* Queues the frame of a text window: four shaded edges and two flat panels with their draw modes. */
s32 func_8005ACA8(MOJI_TASK* m) {
    extern u8 D_8008AF18[];
    void func_8005BCE4(MOJI_TASK*, s32);
    MojiFrame_8005ACA8* w = (MojiFrame_8005ACA8*)m;
    DR_MODE* mode;
    DR_MODE* mode2;

    w->x1 = w->marginX + w->cols * 12;
    w->x3 = w->marginX + w->cols * 12;
    func_8005BCE4(m, D_8008AF18[w->kind]);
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

/* Script command: fades a full-screen backdrop in or out. */
void func_8005B454(MOJI_TASK* m) {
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
            w->script2 += 3;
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

/* Queues the backdrop quad with its two draw-mode packets. */
void func_8005B5D8(MOJI_TASK* m) {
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
    u8* script2;         /* 0x6C */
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

/* Script command: shows a window frame at once in state 0 and hides it in state 2. */
void func_8005B85C(MOJI_TASK* m) {
    MojiFrame_8005B85C* w = (MojiFrame_8005B85C*)m;

    switch (w->state) {
    case 0:
        w->flags |= 0x6000000;
        w->state += 2;
        w->marginX = w->marginY = w->script2[2];
        w->script2 += 3;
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

/* Script command: opens a text window with a sliding animation. */
void func_8005B98C(MOJI_TASK* m) {
    MojiWindow* w = (MojiWindow*)m;
    s32 margin;

    switch (w->state) {
    case 0:
        w->speed = 8;
        w->flags |= 0x14000000;
        w->saved = w->flags & 0x8000000;
        w->flags |= 0x8000000;
        margin = w->script2[2];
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
            w->script2 += 3;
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

void func_8005BC90(MOJI_TASK *m) {
    if (D_80098912[0] == 1) {
        m->x7C = 0;
    } else {
        m->x7C = 4;
    }
    func_8005ACA8(m);
    m->x7C = 7;
}

#define setlen(p, _len) (((P_TAG*)(p))->len = (u8)(_len))
#define setcode(p, _code) (((P_TAG*)(p))->code = (u8)(_code))
#define setPolyF4(p) setlen(p, 5), setcode(p, 0x28)
#define setPolyG4(p) setlen(p, 8), setcode(p, 0x38)
#define setSemiTrans(p, abe) ((abe) ? setcode(p, ((P_TAG*)(p))->code | 0x02) : setcode(p, ((P_TAG*)(p))->code & ~0x02))
#define addPrim(ot, p) setaddr(p, getaddr(ot)), setaddr(ot, p)
extern u8 D_80097F6C[][6];
extern u8 D_80097F79[][4];
extern u8 D_80097F7A[][4];
extern u8 D_80097F7B[][4];

/* Builds the two flat panels and four shaded quads of a window. */
void func_8005BCE4(MOJI_TASK* m, s32 colour) {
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
    ((POLY_F4*)w->panel[0])->r0 = D_80097F6C[colour][0];
    ((POLY_F4*)w->panel[0])->g0 = D_80097F6C[colour][1];
    ((POLY_F4*)w->panel[0])->b0 = D_80097F6C[colour][2];
    setPolyF4((POLY_F4*)w->panel[1]);
    setSemiTrans((POLY_F4*)w->panel[1], 1);
    ((POLY_F4*)w->panel[1])->r0 = D_80097F6C[colour][3];
    ((POLY_F4*)w->panel[1])->g0 = D_80097F6C[colour][4];
    ((POLY_F4*)w->panel[1])->b0 = D_80097F6C[colour][5];
    for (i = 0; i < 4; i++) {
        prim = *(u8**)0x1F800070;
        *(u8**)0x1F800070 = prim + sizeof(POLY_G4);
        w->shade[i] = prim;
        setPolyG4((POLY_G4*)w->shade[i]);
        ((POLY_G4*)w->shade[i])->r0 = D_80097F7B[i][-3];
        ((POLY_G4*)w->shade[i])->g0 = D_80097F7B[i][-3];
        ((POLY_G4*)w->shade[i])->b0 = D_80097F7B[i][-3];
        ((POLY_G4*)w->shade[i])->r1 = D_80097F79[i][0];
        ((POLY_G4*)w->shade[i])->g1 = D_80097F79[i][0];
        ((POLY_G4*)w->shade[i])->b1 = D_80097F79[i][0];
        ((POLY_G4*)w->shade[i])->r2 = D_80097F7A[i][0];
        ((POLY_G4*)w->shade[i])->g2 = D_80097F7A[i][0];
        ((POLY_G4*)w->shade[i])->b2 = D_80097F7A[i][0];
        ((POLY_G4*)w->shade[i])->r3 = D_80097F7B[i][0];
        ((POLY_G4*)w->shade[i])->g3 = D_80097F7B[i][0];
        ((POLY_G4*)w->shade[i])->b3 = D_80097F7B[i][0];
    }
}

