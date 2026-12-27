#include "common.h"

/* Keep these routines in link order. */
/* The PS1 geometry unit, written as the SDK's inline macros do. */
#ifndef gte_SetRotMatrix
#define gte_SetRotMatrix(m)                                                    \
    __asm__ volatile("lw $12, 0(%0)\n"                                         \
                     "lw $13, 4(%0)\n"                                         \
                     "ctc2 $12, $0\n"                                          \
                     "ctc2 $13, $1\n"                                          \
                     "lw $12, 8(%0)\n"                                         \
                     "lw $13, 12(%0)\n"                                        \
                     "lw $14, 16(%0)\n"                                        \
                     "ctc2 $12, $2\n"                                          \
                     "ctc2 $13, $3\n"                                          \
                     "ctc2 $14, $4"                                            \
                     : : "r"(m) : "$12", "$13", "$14")
#endif
#ifndef gte_SetTransMatrix
#define gte_SetTransMatrix(m)                                                  \
    __asm__ volatile("lw $12, 20(%0)\n"                                        \
                     "lw $13, 24(%0)\n"                                        \
                     "ctc2 $12, $5\n"                                          \
                     "lw $14, 28(%0)\n"                                        \
                     "ctc2 $13, $6\n"                                          \
                     "ctc2 $14, $7"                                            \
                     : : "r"(m) : "$12", "$13", "$14")
#endif
#ifndef gte_ldv0
#define gte_ldv0(v) __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)" : : "r"(v))
#endif
#ifndef gte_ldclmv
#define gte_ldclmv(m)                                                          \
    __asm__ volatile("lhu $12, 0(%0)\n"                                        \
                     "lhu $13, 6(%0)\n"                                        \
                     "lhu $14, 12(%0)\n"                                       \
                     "mtc2 $12, $9\n"                                          \
                     "mtc2 $13, $10\n"                                         \
                     "mtc2 $14, $11"                                           \
                     : : "r"(m) : "$12", "$13", "$14")
#endif
#ifndef gte_rtv0
#define gte_rtv0() __asm__ volatile("nop\nnop\n.word 0x4A486012")
#endif
#ifndef gte_rtir
#define gte_rtir() __asm__ volatile("nop\nnop\n.word 0x4A49E012")
#endif
#ifndef gte_stlvnl
#define gte_stlvnl(v)                                                          \
    __asm__ volatile("swc2 $25, 0(%0)\nswc2 $26, 4(%0)\nswc2 $27, 8(%0)"       \
                     : : "r"(v) : "memory")
#endif
#ifndef gte_stclmv
#define gte_stclmv(m)                                                          \
    __asm__ volatile("mfc2 $12, $9\n"                                          \
                     "mfc2 $13, $10\n"                                         \
                     "mfc2 $14, $11\n"                                         \
                     "sh $12, 0(%0)\n"                                         \
                     "sh $13, 6(%0)\n"                                         \
                     "sh $14, 12(%0)"                                          \
                     : : "r"(m) : "$12", "$13", "$14", "memory")
#endif
#ifndef gte_SetTransVector
#define gte_SetTransVector(v)                                                  \
    __asm__ volatile("lw $12, 0(%0)\n"                                         \
                     "lw $13, 4(%0)\n"                                         \
                     "lw $14, 8(%0)\n"                                         \
                     "ctc2 $12, $5\n"                                          \
                     "ctc2 $13, $6\n"                                          \
                     "ctc2 $14, $7"                                            \
                     : : "r"(v) : "$12", "$13", "$14")
#endif
#ifndef gte_rtps
#define gte_rtps() __asm__ volatile("nop\nnop\n.word 0x4A180001")
#endif
#ifndef gte_stsxy
#define gte_stsxy(p) __asm__ volatile("swc2 $14, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_stszotz
#define gte_stszotz(p)                                                         \
    __asm__ volatile("mfc2 $12, $19\nnop\nsra $12, $12, 2\nsw $12, 0(%0)"      \
                     : : "r"(p) : "$12", "memory")
#endif

typedef struct { s16 x, y, z, pad; } SVec_8002A160;
typedef struct { s32 x, y, z, pad; } Vec_8002A160;
typedef struct { s16 x, y; } Screen_8002A160;
typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } Matrix_8002A160;
typedef struct { u8 pad0[0x14]; } Mesh_8002A160;
typedef struct {
    u8 pad0[0x70];
    Mesh_8002A160 *close; /* a header, then the meshes */
    Mesh_8002A160 *middle;
    Mesh_8002A160 *distant;
} Model_8002A160;
typedef struct {
    Model_8002A160 *model;
    Matrix_8002A160 matrix;
    SVec_8002A160 pos; /* the fourth number picks a mesh */
    u32 color;
} Object_8002A160;

/* Draws a model object: culls it by depth and screen position, scales it by the shift at 0x1F800074, picks the
 * near, middle or far version and the distance shade, places it and passes mesh 0 to Mesh_draw.
 * Flags: 8 no shade, 0x20 mesh number pos.pad instead, 0x40 no view test within the far limit (and, in
 * Mesh_draw, both sides drawn), 0x80 shade palettes are laid out four to a row.
 * Entries 1 and 3 of the draw table Obj_draw_tbl; the support programs also call it directly. */
void Model_draw(Object_8002A160 *object, s32 flags) {
    extern u8 Draw_depth_shade_tbl[];
    void Mesh_draw();
    Vec_8002A160 move;
    SVec_8002A160 pos;
    Matrix_8002A160 matrix;
    Screen_8002A160 screen;
    s32 depth;
    s32 shift;

    gte_SetRotMatrix(0x1F800008);
    gte_SetTransVector(0x1F800030);
    gte_ldv0(&object->pos);
    gte_rtps();
    gte_stsxy(&screen);
    gte_stszotz(&depth);
    if (!(flags & 0x40) || depth >= *(u16 *)0x1F800006) {
        if (depth > *(u16 *)0x1F800006) {
            return;
        }
        if (depth < (0x30 >> *(u8 *)0x1F800074)) {
            return;
        }
        if ((u16)(screen.x + 0x160) > 0x400) {
            return;
        }
        if ((u16)(screen.y + 0x88) > 0x400) {
            return;
        }
    }
    pos = object->pos;
    shift = *(u8 *)0x1F800074;
    matrix = object->matrix;
    if (shift != 0) {
        pos.x <<= shift;
        pos.y <<= shift;
        pos.z <<= shift;
        matrix.m[0][0] <<= shift;
        matrix.m[0][1] <<= shift;
        matrix.m[0][2] <<= shift;
        matrix.m[1][0] <<= shift;
        matrix.m[1][1] <<= shift;
        matrix.m[1][2] <<= shift;
        matrix.m[2][0] <<= shift;
        matrix.m[2][1] <<= shift;
        matrix.m[2][2] <<= shift;
    }
    if (depth > 0x708) {
        *(Mesh_8002A160 **)0x1F8000E8 = object->model->distant + 1;
    } else if (depth > 0x2BC) {
        *(Mesh_8002A160 **)0x1F8000E8 = object->model->middle + 1;
    } else {
        *(Mesh_8002A160 **)0x1F8000E8 = object->model->close + 1;
    }
    if (flags & 8) {
        *(s32 *)0x1F8000E0 = 0;
    } else if (flags & 0x80) {
        *(s32 *)0x1F8000E0 = (((Draw_depth_shade_tbl[(depth / 0x80) & 0x1F] >> 2) << 6) + (Draw_depth_shade_tbl[(depth / 0x80) & 0x1F] & 3)) << 16;
    } else {
        *(s32 *)0x1F8000E0 = Draw_depth_shade_tbl[(depth / 0x80) & 0x1F] << 16;
    }
    gte_SetRotMatrix(0x1F800008);
    gte_ldclmv(&matrix.m[0][0]);
    gte_rtir();
    gte_stclmv(0x1F8000C0);
    gte_ldclmv(&matrix.m[0][1]);
    gte_rtir();
    gte_stclmv(0x1F8000C2);
    gte_ldclmv(&matrix.m[0][2]);
    gte_rtir();
    gte_stclmv(0x1F8000C4);
    gte_SetRotMatrix(0x1F800008);
    gte_ldv0(&pos);
    gte_rtv0();
    gte_stlvnl(&move);
    *(s32 *)0x1F8000D4 = *(s32 *)0x1F80001C + move.x;
    *(s32 *)0x1F8000D8 = *(s32 *)0x1F800020 + move.y;
    *(s32 *)0x1F8000DC = *(s32 *)0x1F800024 + move.z;
    gte_SetRotMatrix(0x1F8000C0);
    gte_SetTransMatrix(0x1F8000C0);
    if (flags & 0x20) {
        Mesh_draw(*(Mesh_8002A160 **)0x1F8000E8 + object->pos.pad, object->color & 0x2FFFFFF, flags);
    } else {
        Mesh_draw(*(Mesh_8002A160 **)0x1F8000E8, object->color & 0x2FFFFFF, flags);
    }
}

/* The PS1 geometry unit, written as the SDK's inline macros do. */
#ifndef gte_ldv0
#define gte_ldv0(v) __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)" : : "r"(v))
#endif
#ifndef gte_rtpt
#define gte_rtpt() __asm__ volatile("nop\nnop\n.word 0x4A280030")
#endif
#ifndef gte_nclip
#define gte_nclip() __asm__ volatile("nop\nnop\n.word 0x4B400006")
#endif
#ifndef gte_avsz3
#define gte_avsz3() __asm__ volatile("nop\nnop\n.word 0x4B58002D")
#endif
#ifndef gte_stsxy3_ft3
#define gte_stsxy3_ft3(p)                                                      \
    __asm__ volatile("swc2 $12, 8(%0)\nswc2 $13, 16(%0)\nswc2 $14, 24(%0)"     \
                     : : "r"(p) : "memory")
#endif
#ifndef gte_stopz
#define gte_stopz(p) __asm__ volatile("swc2 $24, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_stotz
#define gte_stotz(p) __asm__ volatile("swc2 $7, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_ldv3c
#define gte_ldv3c(v)                                                           \
    __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)\n"                        \
                     "lwc2 $2, 8(%0)\nlwc2 $3, 12(%0)\n"                       \
                     "lwc2 $4, 16(%0)\nlwc2 $5, 20(%0)"                        \
                     : : "r"(v))
#endif
#ifndef gte_avsz4
#define gte_avsz4() __asm__ volatile("nop\nnop\n.word 0x4B68002E")
#endif
#ifndef gte_ldrgb
#define gte_ldrgb(c) __asm__ volatile("lwc2 $6, 0(%0)" : : "r"(c))
#endif
#ifndef gte_dpcs
#define gte_dpcs() __asm__ volatile("nop\nnop\n.word 0x4A780010")
#endif
#ifndef gte_strgb
#define gte_strgb(c) __asm__ volatile("swc2 $22, 0(%0)" : : "r"(c) : "memory")
#endif
#ifndef gte_rtps
#define gte_rtps() __asm__ volatile("nop\nnop\n.word 0x4A180001")
#endif
#ifndef gte_stsxy
#define gte_stsxy(p) __asm__ volatile("swc2 $14, 0(%0)" : : "r"(p) : "memory")
#endif

typedef struct { s16 x, y, z, pad; } SVec_8002A6E8;
typedef struct {
    u32 tag, color;
    u32 xy0, uv0;
    u32 xy1, uv1;
    u32 xy2, uv2;
} PolyFT3_8002A6E8;
typedef struct {
    u32 tag, color;
    u32 xy0, uv0;
    u32 xy1, uv1;
    u32 xy2, uv2;
    u32 xy3, uv3;
} PolyFT4_8002A6E8;
typedef struct {
    u16 uv[4];     /* texture coordinates of each corner */
    u8 corners[4]; /* vertex numbers */
} Face_8002A6E8;
typedef struct {
    u8 triangleCount;
    u8 quadCount;
    u8 vertexCount;
    u8 pad3;
    Face_8002A6E8 *triangles;
    Face_8002A6E8 *quads;
    u32 texture; /* clut in the high half, page in the low half */
    SVec_8002A6E8 *vertices;
} Mesh_8002A6E8;

/* Projects the textured triangles and quads of a mesh in one colour (depth cued) and links them into the
 * ordering table. Flag 0x40 also draws the faces turned away from the camera, flag 8 keeps the colour as given. */
void Mesh_draw(Mesh_8002A6E8 *mesh, u32 tint, s32 flags) {
    u32 color;
    s32 opz;
    s32 otz;
    u32 length = 0x7000000;
    u32 mask = 0xFFFFFF;
    SVec_8002A6E8 *corner = (SVec_8002A6E8 *)0x1F800100;
    u32 count;
    Face_8002A6E8 *face;
    SVec_8002A6E8 *vertices;
    u32 texture;
    u32 *order;

    count = mesh->triangleCount;
    face = mesh->triangles;
    color = tint | 0x24000000;
    vertices = mesh->vertices;
    texture = mesh->texture;
    gte_ldrgb(&color);
    while (count != 0) {
        PolyFT3_8002A6E8 *packet;

        corner[0] = vertices[face->corners[0]];
        corner[1] = vertices[face->corners[1]];
        corner[2] = vertices[face->corners[2]];
        gte_ldv3c(corner);
        gte_rtpt();
        count--;
        if (!(flags & 0x40)) {
            gte_nclip();
            gte_stopz(&opz);
            if (opz <= 0) {
                goto nextTriangle;
            }
        }
        gte_dpcs();
        packet = *(PolyFT3_8002A6E8 **)0x1F800070;
        *(PolyFT3_8002A6E8 **)0x1F800070 = packet + 1;
        gte_stsxy3_ft3(packet);
        gte_avsz3();
        gte_stotz(&otz);
        order = *(u32 **)0x1F80003C + ((u32)otz >> 1);
        packet->tag = length | *order;
        *order = (u32)packet & mask;
        if (!(flags & 8)) {
            gte_strgb(&color);
        }
        packet->color = color;
        packet->uv0 = (texture & 0xFFFF0000) | face->uv[0] | *(u32 *)0x1F8000E0;
        packet->uv1 = (texture << 16) | face->uv[1];
        packet->uv2 = face->uv[2];
    nextTriangle:
        face++;
    }

    length = 0x9000000;
    count = mesh->quadCount;
    face = mesh->quads;
    color = tint | 0x2C000000;
    gte_ldrgb(&color);
    while (count != 0) {
        PolyFT4_8002A6E8 *packet;

        corner[0] = vertices[face->corners[0]];
        corner[1] = vertices[face->corners[1]];
        corner[2] = vertices[face->corners[2]];
        corner[3] = vertices[face->corners[3]];
        gte_ldv3c(corner);
        gte_rtpt();
        count--;
        if (!(flags & 0x40)) {
            gte_nclip();
            gte_stopz(&opz);
            if (opz <= 0) {
                goto nextQuad;
            }
        }
        gte_dpcs();
        packet = *(PolyFT4_8002A6E8 **)0x1F800070;
        *(PolyFT4_8002A6E8 **)0x1F800070 = packet + 1;
        gte_stsxy3_ft3(packet);
        gte_ldv0(&corner[3]);
        gte_rtps();
        gte_stsxy(&packet->xy3);
        gte_avsz4();
        gte_stotz(&otz);
        order = *(u32 **)0x1F80003C + ((u32)otz >> 1);
        packet->tag = length | *order;
        *order = (u32)packet & mask;
        if (!(flags & 8)) {
            gte_strgb(&color);
        }
        packet->color = color;
        packet->uv0 = (texture & 0xFFFF0000) | face->uv[0] | *(u32 *)0x1F8000E0;
        packet->uv1 = (texture << 16) | face->uv[1];
        packet->uv2 = face->uv[2];
        packet->uv3 = face->uv[3];
    nextQuad:
        face++;
    }
}

