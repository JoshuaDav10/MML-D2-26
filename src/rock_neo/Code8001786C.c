#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* Copies each dirty 512-byte block to the second bank, one flag bit per block. */
void func_8001786C(void)
{
    extern u32 D_80098868;
    extern u8 D_800AD168[];
    extern void func_800176A4();
    s32 i;

    for (i = 0; i < 0x20; i++) {
        if (D_80098868 & 1) {
            func_800176A4(D_800AD168 + i * 0x200, D_800AD168 + 0x4000 + i * 0x200, 0x20);
        }
        D_80098868 >>= 1;
    }
}

/* Uploads the two palette blocks from the RAM buffer to video memory. */
void func_800178FC(void)
{
    extern u8 D_80097A28[];
    extern u8 D_80097A30[];
    extern u8 D_800B1168[];
    extern void LoadImage();
    u8 *buffer = D_800B1168;

    LoadImage(D_80097A28, buffer);
    LoadImage(D_80097A30, buffer + 0x2000);
}

/* Toggles the semi-transparency bit of the second palette block: sets it, or clears a bare 0x8000. */
void func_80017944(void)
{
    extern u16 D_800B1168[];
    s32 i;
    u16 color;

    for (i = 0x2000; i < 0x4000; i++) {
        color = D_800B1168[i - 0x2000];
        if (color != 0) {
            if (color == 0x8000) {
                D_800B1168[i - 0x2000] = 0;
            } else {
                D_800B1168[i - 0x2000] = color | 0x8000;
            }
        }
    }
}

/* Copies three 256-byte palette groups into the working palette. */
void func_80017994(void)
{
    extern u8 D_800AD168[];
    extern u8 D_80098B70[];
    extern void func_800176DC();
    u8 *src = D_800AD168;
    u8 *dst = D_80098B70;

    func_800176DC(src, dst, 8);
    func_800176DC(src + 0x100, dst + 0x100, 8);
    func_800176DC(src + 0x1300, dst + 0x200, 8);
}

/* Writes a darkened copy of the two 128-colour palette rows, by the current light level. */
void func_800179FC(void)
{
    typedef struct { u16 x; u16 y; } Row_800179FC;
    extern u8 Game_work[];
    extern Row_800179FC D_80097A38[];
    extern u16 D_8008F168[];
    u32 i;
    u32 col;
    u32 level = *(s16 *)(Game_work + 0x60);
    u32 color;
    s32 r, g, b, stp;

    for (i = 0; i < 2; i++) {
        for (col = 0; col < 0x80; col++) {
            color = D_8008F168[(D_80097A38[i].y << 8) + (col + D_80097A38[i].x)];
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
            (D_8008F168 + 0x2000)[(D_80097A38[i].y << 8) + (col + D_80097A38[i].x)] = color;
        }
    }
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8001786C", func_80017B24);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8001786C", func_80017C30);
extern s32 (*D_80082140[])();
extern s8 D_80098A68;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80017E94(void) {
    D_80082140[D_80098A68]();
}

/* Task that runs a screen fade: steps the brightness down or up, holds, then ends itself. */
void func_80017ED0(void)
{
    extern s8 D_80098A68;
    extern u8 D_80098A69;
    extern s16 D_80098A72;
    extern u16 D_80098A76;
    extern void func_80012E98();
    extern void func_80012ECC();
    u8 *fade = (u8 *)&D_80098A68;

    if (D_80098A72 > 0) {
        D_80098A69 = 0;
        D_80098A76 = 0xFF;
    } else {
        D_80098A69 = 1;
        D_80098A76 = 0;
    }
    fade[4] = 0;
    *(s16 *)(fade + 8) = 1;
    for (;;) {
        switch (*(s8 *)(fade + 1)) {
        case 0:
            if ((s16)(*(u16 *)(fade + 0xE) -= *(u16 *)(fade + 0xC)) <= 0) {
                *(u16 *)(fade + 0xE) = 0;
                fade[1] = 2;
                *(u16 *)(fade + 0xC) = *(u8 *)0x1F800001;
            }
            break;
        case 1:
            if ((s16)(*(u16 *)(fade + 0xE) += *(u16 *)(fade + 0xC)) >= 0x100) {
                *(u16 *)(fade + 0xE) = 0xFF;
                fade[1] = 2;
                *(u16 *)(fade + 0xC) = *(u8 *)0x1F800001;
            }
            break;
        case 2:
            if (*(s16 *)(fade + 0xC) == 0) {
                if (*(s16 *)(fade + 0xA) == 1) {
                    *(s16 *)(fade + 8) = 0;
                }
                *(s16 *)(fade + 0xA) = 0;
                func_80012ECC();
            } else {
                (*(s16 *)(fade + 0xC))--;
            }
            break;
        }
        func_80012E98(1);
    }
}

/* Task that calls the current screen-effect step handler once per frame. */
void func_80018050(void)
{
    extern void (*D_800821BC[])();
    extern u8 D_800821E0[][4];
    extern s8 D_80098A69;
    extern u8 D_80098A6A;
    extern void func_80012E98();

    for (;;) {
        D_800821BC[D_800821E0[D_80098A69][*(s8 *)&D_80098A6A]]();
        func_80012E98(1);
    }
}

M2C_UNK MojiTaskKill();
M2C_UNK func_800196A0();
extern s32 D_80098810;
extern s32 D_80098824;
extern s32 D_80098864;
extern u8 D_80098A6A;
extern s8 D_80098A6B;
extern s16 D_800C0C4A;
extern s16 D_800C0C5E;
extern s16 D_800C0C66;
extern s8 D_800C0C73;
extern s8 D_800C0C74;
extern s16 D_800C0CDA;
extern s16 D_800C0CEE;
extern s16 D_800C0CF6;
extern s8 D_800C0D03;
extern s8 D_800C0D04;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_800180D4(void) {
    switch (D_80098A6B) {                           /* irregular */
    case 0:
        if (*(u8 *)0x1F800000 != 0) {
            D_800C0C66 = 0;
            D_800C0C5E = 0;
            D_800C0C4A = 0;
            D_800C0C74 = 0;
            D_800C0C73 = 0;
            D_800C0CF6 = 0;
            D_800C0CEE = 0;
            D_800C0CDA = 0;
            D_800C0D04 = 0;
            D_800C0D03 = 0;
            MojiTaskKill();
            D_80098810 = 1;
            D_80098824 = 1;
            D_80098864 = 1;
            D_80098A6B = (u8) D_80098A6B + 1;
            func_800196A0();
            return;
        }
        return;
    case 1:
        D_80098A6B = 0;
        D_80098A6A += 1;
        break;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_800181D4(void) {
    switch (D_80098A6B) {                           /* irregular */
    case 0:
        if (*(u8 *)0x1F800000 != 0) {
            D_800C0C66 = 0;
            D_800C0C5E = 0;
            D_800C0C4A = 0;
            D_800C0C74 = 0;
            D_800C0C73 = 0;
            D_800C0CF6 = 0;
            D_800C0CEE = 0;
            D_800C0CDA = 0;
            D_800C0D04 = 0;
            D_800C0D03 = 0;
            MojiTaskKill();
            D_80098810 = 1;
            D_80098824 = 1;
            D_80098864 = 1;
            D_80098A6B = (u8) D_80098A6B + 1;
            func_800196A0();
            return;
        }
        return;
    case 1:
        D_80098A6B = 0;
        D_80098A6A += 1;
        break;
    }
}

/* Waits for the draw buffer to settle, sets up both display areas, then ends the task. */
void func_800182D4(void)
{
    extern s32 D_80098810;
    extern s32 D_80098824;
    extern s32 D_80098864;
    extern s16 D_80098A72;
    extern s8 D_80098A6B;
    extern s16 D_800C0C4A;
    extern s16 D_800C0C5E;
    extern s16 D_800C0C66;
    extern s8 D_800C0C72;
    extern s8 D_800C0C73;
    extern s8 D_800C0C74;
    extern s16 D_800C0CDA;
    extern s16 D_800C0CEE;
    extern s16 D_800C0CF6;
    extern s8 D_800C0D02;
    extern s8 D_800C0D03;
    extern s8 D_800C0D04;
    extern void func_80012ECC();

    switch (D_80098A6B) {
    case 0:
        if (*(u8 *)0x1F800000 == 0) {
            if (D_80098824 != 0) {
                D_80098824 = 0;
                D_80098864 = 0;
            }
        } else if (D_80098824 == 0) {
            D_800C0C66 = 0;
            D_800C0C5E = 0;
            D_800C0C4A = 0x100;
            D_800C0C74 = 1;
            D_800C0C72 = 0;
            D_800C0C73 = 1;
            D_800C0CF6 = 0x100;
            D_800C0CEE = 0x100;
            D_800C0CDA = 0;
            D_800C0D04 = 1;
            D_800C0D02 = 0;
            D_800C0D03 = 1;
            D_80098810 = 0;
            D_80098824 = 0;
            D_80098864 = 0;
            D_80098A6B++;
        }
        break;
    case 1:
        D_80098810 = 0;
        D_80098A72 = 0;
        func_80012ECC();
        break;
    }
}

/* Waits for the draw buffer to settle, sets up both display areas, then ends the task. */
void func_8001840C(void)
{
    extern s32 D_80098810;
    extern s32 D_80098824;
    extern s16 D_80098A72;
    extern s8 D_80098A6B;
    extern s16 D_800C0C4A;
    extern s16 D_800C0C5E;
    extern s16 D_800C0C66;
    extern s8 D_800C0C72;
    extern s8 D_800C0C73;
    extern s8 D_800C0C74;
    extern s16 D_800C0CDA;
    extern s16 D_800C0CEE;
    extern s16 D_800C0CF6;
    extern s8 D_800C0D02;
    extern s8 D_800C0D03;
    extern s8 D_800C0D04;
    extern void func_80012ECC();

    switch (D_80098A6B) {
    case 0:
        if (*(u8 *)0x1F800000 == 0) {
            if (D_80098824 != 0) {
                D_80098824 = 0;
            }
        } else if (D_80098824 == 0) {
            D_800C0C66 = 0;
            D_800C0C5E = 0;
            D_800C0C4A = 0x100;
            D_800C0C74 = 1;
            D_800C0C72 = 0;
            D_800C0C73 = 1;
            D_800C0CF6 = 0x100;
            D_800C0CEE = 0x100;
            D_800C0CDA = 0;
            D_800C0D04 = 1;
            D_800C0D02 = 0;
            D_800C0D03 = 1;
            D_80098810 = 0;
            D_80098824 = 0;
            D_80098A6B++;
        }
        break;
    case 1:
        D_80098810 = 0;
        D_80098A72 = 0;
        func_80012ECC();
        break;
    }
}

#define ADD_80018534(ot, p) \
    (((Tag_80018534 *)(p))->addr = ((Tag_80018534 *)(ot))->addr, ((Tag_80018534 *)(ot))->addr = (u32)(p))
/* Spins and grows the ten screen quads each frame until the transition ends. */
void func_80018534(void)
{
    typedef struct { u32 addr : 24; u32 len : 8; } Tag_80018534;
    typedef struct { u32 tag; u32 color; s16 x0, y0; u16 uv0, clut; s16 x1, y1; u16 uv1, tpage; s16 x2, y2; u16 uv2, pad2; s16 x3, y3; u16 uv3, pad3; } Quad_80018534;
    typedef struct { u16 x, y; } Point_80018534;
    extern Quad_80018534 D_80098E70[2][10];
    extern Point_80018534 D_80099190[];
    typedef struct { u8 points[0x48]; u8 index[10][4]; } Grid_80018534;
    extern Grid_80018534 D_8008214C;
    extern u32 D_80097A60[][2];
    extern u32 D_80097A64[][2];
    extern s32 D_80097A78[];
    extern s32 GetClut();
    extern void func_80019760();
    extern s32 D_80098810;
    extern s8 D_80098A68;
    extern u8 D_80098A6A;
    extern s8 D_80098A6B;
    extern u8 D_80098A6C;
    extern s16 D_80098A70;
    extern u16 D_80098A76;
    extern u8 *D_80098934;
    typedef struct { s8 v; } B_80018534;
    Quad_80018534 *quad;
    Quad_80018534 *next;
    u32 color;
    s32 page;
    s32 i;
    s32 count;
    s32 mode;
    s32 size;

    D_80098810 = 0;
    quad = D_80098E70[*(u8 *)0x1F800000];
    count = ((B_80018534 *)&D_80098A6C)->v;
    mode = D_80098A6B;
    if (!(count & 3)) {
        color = D_80097A60[mode][0];
    } else {
        color = D_80097A64[mode][0];
    }
    page = D_80097A78[mode];
    size = count * 200 + 0x100;
    if (mode == 1) {
        func_80019760(0xA0, 0x78, 0, (s16)size);
    } else {
        func_80019760(0xA0, 0x78, count << 5, (s16)size);
    }
    for (i = 0; i < 10; i++) {
        quad->tag = 0x9000000;
        quad->color = color;
        quad->tpage = (quad->tpage & 0x7F) | page;
        quad->clut = GetClut(0, 0x1F0);
        quad->x0 = D_80099190[D_8008214C.index[i][0]].x;
        quad->y0 = D_80099190[D_8008214C.index[i][0]].y;
        quad->x1 = D_80099190[D_8008214C.index[i][1]].x;
        quad->y1 = D_80099190[D_8008214C.index[i][1]].y;
        quad->x2 = D_80099190[D_8008214C.index[i][2]].x;
        quad->y2 = D_80099190[D_8008214C.index[i][2]].y;
        quad->x3 = D_80099190[D_8008214C.index[i][3]].x;
        quad->y3 = D_80099190[D_8008214C.index[i][3]].y;
        next = quad + 1;
        ADD_80018534(D_80098934 + 0x78, quad);
        quad = next;
    }
    if ((s8)++D_80098A6C >= 0x40) {
        D_80098A70 = 1;
        D_80098A68 = 0;
        D_80098A6B = 0;
        D_80098A76 = 0xFF;
        D_80098A6A++;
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
    NEXT_80018850(prim) = NEXT_80018850(&D_80098934->link);                                                \
    NEXT_80018850(&D_80098934->link) = (u32)(prim)

/* Opening half of the round screen wipe: grows a disc of 32 shaded wedges, then ends the effect. */
void func_80018850(void) {
    extern WipeMode_80018850 D_80098160[2];
    extern WipePoly_80018850 D_800991D8[2][32];
    extern WipePoint_80018850 D_80099AD8[32];
    extern WipeTable_80018850 *D_80098934;
    extern WipeStep_80018850 D_80098A6C;
    extern s16 D_80098A70;
    extern s16 D_80098A76;
    void SetDrawMode();
    s32 rcos();
    s32 rsin();
    s32 i;
    s32 buffer;
    s32 radius;
    WipePoly_80018850 *poly;

    switch (D_80098A6B) {
    case 0:
        for (i = 0; i < 32; i++) {
            D_80099AD8[i].x = rcos(i << 7);
            D_80099AD8[i].y = rsin(i << 7);
        }
        for (radius = 0; radius < 2; radius++) {
            for (i = 0; i < 32; i++) {
                WipePoly_80018850 *fill = &D_800991D8[radius][i];

                fill->tag = 0x08000000;
                fill->rgb0 = 0x3AFFFFFF;
                fill->rgb1 = 0xFFFFFF;
                fill->rgb2 = 0;
                fill->rgb3 = 0;
            }
            SetDrawMode(&D_80098160[radius], 1, 1, 0x140, 0);
        }
        D_80098A6B++;
        break;
    case 1:
        D_80098810 = 0;
        radius = D_80098A6C.count * 4;
        for (i = 0; i < 32; i++) {
            buffer = *(u8 *)0x1F800000;
            poly = &D_800991D8[buffer][i];
            poly->x0 = 0xA0;
            poly->y0 = 0x78;
            poly->x1 = 0xA0;
            poly->y1 = 0x78;
            poly->x2 = ((D_80099AD8[i].x * radius) >> 12) + 0xA0;
            poly->y2 = ((D_80099AD8[i].y * radius) >> 12) + 0x78;
            poly->x3 = ((D_80099AD8[(i + 1) & 0x1F].x * radius) >> 12) + 0xA0;
            poly->y3 = ((D_80099AD8[(i + 1) & 0x1F].y * radius) >> 12) + 0x78;
            LINK_80018850(poly);
        }
        LINK_80018850(&D_80098160[buffer]);
        if (++D_80098A6C.count >= 0x40) {
            D_80098A70 = 1;
            D_80098A68 = 0;
            D_80098A6B = 0;
            D_80098A76 = 0xFF;
            D_80098A6A++;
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
    NEXT_80018BB8(prim) = NEXT_80018BB8(&D_80098934->link);                                                \
    NEXT_80018BB8(&D_80098934->link) = (u32)(prim)

/* Closing half of the round screen wipe: shrinks a ring of 32 shaded wedges, then a thin rim, then ends the effect. */
void func_80018BB8(void) {
    extern WipeMode_80018BB8 D_80098160[2];
    extern WipePoly_80018BB8 D_800991D8[2][32];
    extern WipePoint_80018BB8 D_80099AD8[32];
    extern WipeTable_80018BB8 *D_80098934;
    extern WipeStep_80018BB8 D_80098A6C;
    extern s16 D_80098A70;
    extern s16 D_80098A76;
    void SetDrawMode();
    s32 rcos();
    s32 rsin();
    s32 i;
    s32 buffer;
    s32 radius;
    WipePoly_80018BB8 *poly;
    s32 outer;
    s32 step;

    switch (D_80098A6B) {
    case 0:
        for (i = 0; i < 32; i++) {
            D_80099AD8[i].x = rcos(i << 7);
            D_80099AD8[i].y = rsin(i << 7);
        }
        for (radius = 0; radius < 2; radius++) {
            for (i = 0; i < 32; i++) {
                WipePoly_80018BB8 *fill = &D_800991D8[radius][i];

                fill->tag = 0x08000000;
                fill->rgb0 = 0x3A000000;
                fill->rgb1 = 0;
                fill->rgb2 = 0xFFFFFF;
                fill->rgb3 = 0xFFFFFF;
            }
            SetDrawMode(&D_80098160[radius], 1, 1, 0x140, 0);
        }
        D_80098A6C.count = 0x3C;
        D_80098A6B++;
        break;
    case 1:
        D_80098810 = 0;
        radius = D_80098A6C.count * 4;
        for (i = 0; i < 32; i++) {
            buffer = *(u8 *)0x1F800000;
            poly = &D_800991D8[buffer][i];
            poly->x0 = ((D_80099AD8[i].x * radius) >> 12) + 0xA0;
            poly->y0 = ((D_80099AD8[i].y * radius) >> 12) + 0x78;
            poly->x1 = ((D_80099AD8[(i + 1) & 0x1F].x * radius) >> 12) + 0xA0;
            poly->y1 = ((D_80099AD8[(i + 1) & 0x1F].y * radius) >> 12) + 0x78;
            poly->x2 = ((D_80099AD8[i].x * 105) >> 11) + 0xA0;
            poly->y2 = ((D_80099AD8[i].y * 105) >> 11) + 0x78;
            poly->x3 = ((D_80099AD8[(i + 1) & 0x1F].x * 105) >> 11) + 0xA0;
            poly->y3 = ((D_80099AD8[(i + 1) & 0x1F].y * 105) >> 11) + 0x78;
            LINK_80018BB8(poly);
        }
        LINK_80018BB8(&D_80098160[buffer]);
        if (--D_80098A6C.count == 0) {
            D_80098A6C.count = 5;
            D_80098A6B++;
        }
        break;
    case 2:
        do {
            step = --D_80098A6C.count;
        } while (0);
        radius = step * 4;
        if (step == 0) {
            D_80098A70 = 1;
            D_80098A68 = 0;
            D_80098A6B = 0;
            D_80098A76 = 0xFF;
            D_80098A6A++;
        }
        outer = step * 0x10 + 0x10;
        for (i = 0; i < 32; i++) {
            buffer = *(u8 *)0x1F800000;
            poly = &D_800991D8[buffer][i];
            poly->x0 = ((D_80099AD8[i].x * radius) >> 12) + 0xA0;
            poly->y0 = ((D_80099AD8[i].y * radius) >> 12) + 0x78;
            poly->x1 = ((D_80099AD8[(i + 1) & 0x1F].x * radius) >> 12) + 0xA0;
            poly->y1 = ((D_80099AD8[(i + 1) & 0x1F].y * radius) >> 12) + 0x78;
            poly->x2 = ((D_80099AD8[i].x * outer) >> 12) + 0xA0;
            poly->y2 = ((D_80099AD8[i].y * outer) >> 12) + 0x78;
            poly->x3 = ((D_80099AD8[(i + 1) & 0x1F].x * outer) >> 12) + 0xA0;
            poly->y3 = ((D_80099AD8[(i + 1) & 0x1F].y * outer) >> 12) + 0x78;
            LINK_80018BB8(poly);
        }
        LINK_80018BB8(&D_80098160[buffer]);
        break;
    }
}
#undef LINK_80018BB8
#undef NEXT_80018BB8

#define ADD_80019210(ot, p) \
    (((Tag_80019210 *)(p))->addr = ((Tag_80019210 *)(ot))->addr, ((Tag_80019210 *)(ot))->addr = (u32)(p))
/* Closes two gradient bars from the top and bottom of the screen over 60 frames. */
void func_80019210(void)
{
    typedef struct { u32 addr : 24; u32 len : 8; } Tag_80019210;
    typedef struct { u32 tag; u32 c0; s16 x0, y0; u32 c1; s16 x1, y1; u32 c2; s16 x2, y2; u32 c3; s16 x3, y3; } Poly_80019210;
    typedef struct { u32 tag; u32 code[2]; } Mode_80019210;
    extern Poly_80019210 D_800991D8[2][32];
    extern Mode_80019210 D_80098160[];
    extern void SetDrawMode();
    extern s32 D_80098810;
    extern s8 D_80098A68;
    extern u8 D_80098A6A;
    extern s8 D_80098A6B;
    extern s8 D_80098A6C;
    extern s16 D_80098A70;
    extern u16 D_80098A76;
    extern u8 *D_80098934;
    s32 i, j;
    Poly_80019210 *prim;

    switch (D_80098A6B) {
    case 0:
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 2; j++) {
                prim = &D_800991D8[i][j];
                prim->tag = 0x8000000;
                prim->c0 = 0x3A000000;
                prim->c1 = 0;
                prim->c2 = 0x303030;
                prim->c3 = 0x303030;
            }
            SetDrawMode(&D_80098160[i], 1, 1, 0x140, 0);
        }
        D_80098A6C = 0x3C;
        D_80098A6B++;
        break;
    case 1: {
        typedef struct { s8 v; } B_80019210;
    s32 buf = *(u8 *)0x1F800000;
        Poly_80019210 *poly;

        i =         (0x3C - ((B_80019210 *)&D_80098A6C)->v) * 3;
        D_80098810 = 0;
        poly = &D_800991D8[buf][0];
        poly->x0 = 0;
        poly->y0 = i;
        poly->x1 = 0x140;
        poly->y1 = i;
        poly->x2 = 0;
        poly->y2 = 0;
        poly->x3 = 0x140;
        poly->y3 = 0;
        ADD_80019210(D_80098934 + 0x78, poly);
        poly = &D_800991D8[buf][1];
        poly->x0 = 0;
        poly->y0 = 0xF0 - i;
        poly->x1 = 0x140;
        poly->y1 = 0xF0 - i;
        poly->x2 = 0;
        poly->y2 = 0xF0;
        poly->x3 = 0x140;
        poly->y3 = 0xF0;
        ADD_80019210(D_80098934 + 0x78, poly);
        ADD_80019210(D_80098934 + 0x78, &D_80098160[buf]);
        if (--D_80098A6C == 0) {
            D_80098A70 = 1;
            D_80098A68 = 0;
            D_80098A6B = 0;
            D_80098A76 = 0xFF;
            D_80098A6A++;
        }
        break;
    }
    }
}
#undef ADD_80019210

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8001786C", func_800194C4);
/* Sets the texture coordinates and pages of the two buffers of ten screen quads. */
M2C_UNK func_800196A0()
{
    typedef struct { u32 tag; u8 rgb[4]; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad2; s16 x3, y3; u8 u3, v3; u16 pad3; } Quad_800196A0;
    extern Quad_800196A0 D_80098E70[2][10];
    Quad_800196A0 *quad;
    s32 buf, i, page, base;

    for (buf = 0; buf < 2; buf++) {
        for (i = 0; i < 10; i++) {
            quad = &D_80098E70[buf][i];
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

/* Rotates and scales the eighteen grid points about a centre into the working point table. */
void func_80019760(s16 x, s16 y, s16 angle, s16 scale)
{
    typedef struct { s16 x, y; } Point_80019760;
    extern Point_80019760 D_8008214C[];
    extern Point_80019760 D_80099190[];
    extern s32 rcos();
    extern s32 rsin();
    s32 i, dx, dy;

    for (i = 0; i < 18; i++) {
        dx = D_8008214C[i].x - x;
        dy = D_8008214C[i].y - y;
        D_80099190[i].x = x + ((scale * ((dx * rcos(angle) - dy * rsin(angle)) >> 8)) >> 16);
        D_80099190[i].y = y + ((scale * ((dx * rsin(angle) + dy * rcos(angle)) >> 8)) >> 16);
    }
}

