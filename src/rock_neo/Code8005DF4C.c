#include "common.h"

/* Keep these routines in link order. */
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8005DF4C", func_8005DF4C);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8005DF4C", func_8005E144);
/* Draws a half-transparent grey rectangle and links it into the ordering table. */
void func_8005E9F8(void *arg)
{
    typedef struct { u32 addr : 24; u32 len : 8; } Tag_8005E9F8;
    typedef struct { u32 tag; u32 color; s16 x0, y0, x1, y1, x2, y2, x3, y3; } Quad_8005E9F8;
    typedef struct { u16 x, y, w, h; } Rect_8005E9F8;
    extern u8 *D_80098934;
    Rect_8005E9F8 *rect = arg;
    Quad_8005E9F8 *prim;

    prim = *(Quad_8005E9F8 **)0x1F800070;
    *(u8 **)0x1F800070 = (u8 *)prim + 0x18;
    prim->tag = 0x05000000;
    prim->color = 0x2A808080;
    prim->x0 = prim->x2 = rect->x;
    prim->x1 = prim->x3 = rect->x + rect->w;
    prim->y0 = prim->y1 = rect->y;
    prim->y2 = prim->y3 = rect->y + rect->h;
    ((Tag_8005E9F8 *)prim)->addr = ((Tag_8005E9F8 *)(D_80098934 + 0x78))->addr;
    ((Tag_8005E9F8 *)(D_80098934 + 0x78))->addr = (u32)prim;
}

/* Draws the two gradient quads that form the map screen's background. */
void func_8005EAA8(void)
{
    typedef struct { u32 addr : 24; u32 len : 8; } Tag_8005EAA8;
    typedef struct { u32 tag; u32 c0; s16 x0, y0; u32 c1; s16 x1, y1; u32 c2; s16 x2, y2; u32 c3; s16 x3, y3; } Quad_8005EAA8;
    typedef struct { u32 c0, c1, c2, c3; } Colors_8005EAA8;
    extern Colors_8005EAA8 D_8009806C[];
    extern u8 *D_80098934;
    Quad_8005EAA8 *prim;
    s32 i;

    for (i = 0; i < 2; i++) {
        prim = *(Quad_8005EAA8 **)0x1F800070;
        *(u8 **)0x1F800070 = (u8 *)prim + 0x24;
        *(u32 *)prim = 0x08000000;
        prim->c0 = D_8009806C[i].c0 | 0x38000000;
        prim->c1 = D_8009806C[i].c1;
        prim->c2 = D_8009806C[i].c2;
        prim->c3 = D_8009806C[i].c3;
        prim->x0 = prim->x2 = 0;
        prim->x1 = prim->x3 = 0x140;
        prim->y0 = prim->y1 = i * 0x78;
        prim->y2 = prim->y3 = (i + 1) * 0x78;
        ((Tag_8005EAA8 *)prim)->addr = ((Tag_8005EAA8 *)(D_80098934 + 0x78))->addr;
        ((Tag_8005EAA8 *)(D_80098934 + 0x78))->addr = (u32)prim;
    }
}

