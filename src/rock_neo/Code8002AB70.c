#include "common.h"
#include "memory_map.h"
#include "rock_neo/part_kinds.h"
#include "rock_neo/player_work.h"
#include "auto_draft.h"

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
#ifndef gte_rtps
#define gte_rtps() __asm__ volatile("nop\nnop\n.word 0x4A180001")
#endif
#ifndef gte_stszotz
#define gte_stszotz(p)                                                         \
    __asm__ volatile("mfc2 $12, $19\nnop\nsra $12, $12, 2\nsw $12, 0(%0)"      \
                     : : "r"(p) : "$12", "memory")
#endif

typedef struct { s32 x, y, z, pad; } Vec_8002AB70;
typedef struct { u8 bytes[0x14]; } Mesh_8002AB70;
typedef struct {
    u8 pad0[0x70];
    u8 *detail[3]; /* near, middle and far model, each with a header of 0x14 bytes */
} Model_8002AB70;
typedef struct {
    Model_8002AB70 *model;
    s16 m[3][3];
    u8 pad16[0xE];
    s16 x, y, z;
    s16 part;
    u32 color;    /* 0x2C */
    u32 *colors;  /* 0x30 */
} Object_8002AB70;
typedef struct { u32 clut; } Scratch_8002AB70;

/* Draws an untextured model with its own list of corner colours: skipped beyond the far limit or nearer than 0x30,
 * else the near, middle or far version is picked by depth and placed. Flag 0x20 draws mesh number `part`,
 * not mesh 0. Entry 4 of the draw table Obj_draw_tbl, which is its only use found. */
void Obj_model_draw_flat(Object_8002AB70 *object, s32 flags) {
    extern u8 Draw_depth_shade_tbl[];
    void Obj_mesh_draw_flat();
    Vec_8002AB70 move;
    s32 depth;

    gte_SetRotMatrix(0x1F800008);
    gte_SetTransMatrix(0x1F800008);
    gte_ldv0(&object->x);
    gte_rtps();
    gte_stszotz(&depth);
    if (depth > *(u16 *)0x1F800006 || depth < 0x30) {
        return;
    }
    if (depth > 0x708) {
        *(u8 **)0x1F8000E8 = object->model->detail[2] + 0x14;
    } else if (depth > 0x2BC) {
        *(u8 **)0x1F8000E8 = object->model->detail[1] + 0x14;
    } else {
        *(u8 **)0x1F8000E8 = object->model->detail[0] + 0x14;
    }
    ((Scratch_8002AB70 *)0x1F8000E0)->clut = Draw_depth_shade_tbl[(depth / 0x80) & 0x1F] << 16;
    gte_SetRotMatrix(0x1F800008);
    gte_ldclmv(&object->m[0][0]);
    gte_rtir();
    gte_stclmv(0x1F8000C0);
    gte_ldclmv(&object->m[0][1]);
    gte_rtir();
    gte_stclmv(0x1F8000C2);
    gte_ldclmv(&object->m[0][2]);
    gte_rtir();
    gte_stclmv(0x1F8000C4);
    gte_SetRotMatrix(0x1F800008);
    gte_ldv0(&object->x);
    gte_rtv0();
    gte_stlvnl(&move);
    *(s32 *)0x1F8000D4 = *(s32 *)0x1F80001C + move.x;
    *(s32 *)0x1F8000D8 = *(s32 *)0x1F800020 + move.y;
    *(s32 *)0x1F8000DC = *(s32 *)0x1F800024 + move.z;
    gte_SetRotMatrix(0x1F8000C0);
    gte_SetTransMatrix(0x1F8000C0);
    if (flags & 0x20) {
        Obj_mesh_draw_flat(*(Mesh_8002AB70 **)0x1F8000E8 + object->part, object->colors);
    } else {
        Obj_mesh_draw_flat(*(Mesh_8002AB70 **)0x1F8000E8, object->colors);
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
#ifndef gte_rtps
#define gte_rtps() __asm__ volatile("nop\nnop\n.word 0x4A180001")
#endif
#ifndef gte_stsxy
#define gte_stsxy(p) __asm__ volatile("swc2 $14, 0(%0)" : : "r"(p) : "memory")
#endif

typedef struct { s16 x, y, z, pad; } SVec_8002AEE4;
typedef struct {
    u32 tag, color0;
    u32 xy0, color1;
    u32 xy1, color2;
    u32 xy2;
} PolyG3_8002AEE4;
typedef struct {
    u32 tag, color0;
    u32 xy0, color1;
    u32 xy1, color2;
    u32 xy2, color3;
    u32 xy3;
} PolyG4_8002AEE4;
typedef struct {
    u16 uv[4];     /* not used here */
    u8 corners[4]; /* vertex numbers */
} Face_8002AEE4;
typedef struct {
    u8 triangleCount;
    u8 quadCount;
    u8 vertexCount;
    u8 pad3;
    Face_8002AEE4 *triangles;
    Face_8002AEE4 *quads;
    u32 texture;
    SVec_8002AEE4 *vertices;
} Mesh_8002AEE4;

/* Draws a mesh's triangles and quads untextured with a colour for each corner, from a list taken in face order.
 * Only faces turned to the camera are linked into the ordering table (at their average depth). */
void Obj_mesh_draw_flat(Mesh_8002AEE4 *mesh, u32 *colors) {
    u32 code; /* the primitive's code byte, ORed into the first colour */
    s32 opz;
    s32 otz;
    u32 length = 0x6000000;
    u32 mask = 0xFFFFFF;
    SVec_8002AEE4 *corner = (SVec_8002AEE4 *)0x1F800100;
    u32 count;
    Face_8002AEE4 *face;
    SVec_8002AEE4 *vertices;
    u32 *order;

    count = mesh->triangleCount;
    face = mesh->triangles;
    code = 0x30000000;
    vertices = mesh->vertices;
    gte_ldrgb(&code);
    while (count != 0) {
        PolyG3_8002AEE4 *packet;

        corner[0] = vertices[face->corners[0]];
        corner[1] = vertices[face->corners[1]];
        corner[2] = vertices[face->corners[2]];
        gte_ldv3c(corner);
        gte_rtpt();
        gte_nclip();
        count--;
        gte_stopz(&opz);
        if (opz > 0) {
            packet = *(PolyG3_8002AEE4 **)0x1F800070;
            *(PolyG3_8002AEE4 **)0x1F800070 = packet + 1;
            gte_stsxy3_ft3(packet);
            gte_avsz3();
            gte_stotz(&otz);
            order = *(u32 **)0x1F80003C + ((u32)otz >> 1);
            packet->tag = length | *order;
            *order = (u32)packet & mask;
            packet->color0 = code | colors[0];
            packet->color1 = colors[1];
            packet->color2 = colors[2];
        }
        colors += 3;
        face++;
    }

    length = 0x8000000;
    count = mesh->quadCount;
    face = mesh->quads;
    code = 0x38000000;
    gte_ldrgb(&code);
    while (count != 0) {
        PolyG4_8002AEE4 *packet;

        corner[0] = vertices[face->corners[0]];
        corner[1] = vertices[face->corners[1]];
        corner[2] = vertices[face->corners[2]];
        corner[3] = vertices[face->corners[3]];
        gte_ldv3c(corner);
        gte_rtpt();
        gte_nclip();
        count--;
        gte_stopz(&opz);
        if (opz > 0) {
            packet = *(PolyG4_8002AEE4 **)0x1F800070;
            *(PolyG4_8002AEE4 **)0x1F800070 = packet + 1;
            gte_stsxy3_ft3(packet);
            gte_ldv0(&corner[3]);
            gte_rtps();
            gte_stsxy(&packet->xy3);
            gte_avsz4();
            gte_stotz(&otz);
            order = *(u32 **)0x1F80003C + ((u32)otz >> 1);
            packet->tag = length | *order;
            *order = (u32)packet & mask;
            packet->color0 = code | colors[0];
            packet->color1 = colors[1];
            packet->color2 = colors[2];
            packet->color3 = colors[3];
        }
        colors += 4;
        face++;
    }
}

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
#ifndef gte_rtps
#define gte_rtps() __asm__ volatile("nop\nnop\n.word 0x4A180001")
#endif
#ifndef gte_stszotz
#define gte_stszotz(p)                                                         \
    __asm__ volatile("mfc2 $12, $19\nnop\nsra $12, $12, 2\nsw $12, 0(%0)"      \
                     : : "r"(p) : "$12", "memory")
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

typedef struct { s32 x, y, z, pad; } Vec_8002B2C8;
typedef struct { u8 bytes[0x14]; } Mesh_8002B2C8;
typedef struct {
    u8 pad0[0x70];
    u8 *detail[3]; /* near, middle and far model, each with a header of 0x14 bytes */
} Model_8002B2C8;
typedef struct {
    Model_8002B2C8 *model;
    s16 m[3][3];
    u8 pad16[0xE];
    s16 x, y, z;
    s16 part;
    u32 color;    /* 0x2C */
    u32 *shades;  /* 0x30 */
} Object_8002B2C8;
typedef struct { u32 clut; } Scratch_8002B2C8;

/* Draws a textured model with a shade for each vertex: depth test and detail choice as in Obj_model_draw_flat,
 * then Obj_mesh_draw_shaded with the tint at 0x2C. Flag 0x20 draws mesh number `part`, not mesh 0.
 * Entry 5 of the draw table Obj_draw_tbl, which is its only use found. */
void Obj_model_draw_shaded(Object_8002B2C8 *object, s32 flags) {
    extern u8 Draw_depth_shade_tbl[];
    void Obj_mesh_draw_shaded();
    Vec_8002B2C8 move;
    s32 depth;

    gte_SetRotMatrix(0x1F800008);
    gte_SetTransMatrix(0x1F800008);
    gte_ldv0(&object->x);
    gte_rtps();
    gte_stszotz(&depth);
    if (depth > *(u16 *)0x1F800006 || depth < 0x30) {
        return;
    }
    if (depth > 0x708) {
        *(u8 **)0x1F8000E8 = object->model->detail[2] + 0x14;
    } else if (depth > 0x2BC) {
        *(u8 **)0x1F8000E8 = object->model->detail[1] + 0x14;
    } else {
        *(u8 **)0x1F8000E8 = object->model->detail[0] + 0x14;
    }
    ((Scratch_8002B2C8 *)0x1F8000E0)->clut = Draw_depth_shade_tbl[(depth / 0x80) & 0x1F] << 16;
    gte_SetRotMatrix(0x1F800008);
    gte_ldclmv(&object->m[0][0]);
    gte_rtir();
    gte_stclmv(0x1F8000C0);
    gte_ldclmv(&object->m[0][1]);
    gte_rtir();
    gte_stclmv(0x1F8000C2);
    gte_ldclmv(&object->m[0][2]);
    gte_rtir();
    gte_stclmv(0x1F8000C4);
    gte_SetRotMatrix(0x1F800008);
    gte_ldv0(&object->x);
    gte_rtv0();
    gte_stlvnl(&move);
    *(s32 *)0x1F8000D4 = *(s32 *)0x1F80001C + move.x;
    *(s32 *)0x1F8000D8 = *(s32 *)0x1F800020 + move.y;
    *(s32 *)0x1F8000DC = *(s32 *)0x1F800024 + move.z;
    gte_SetRotMatrix(0x1F8000C0);
    gte_SetTransMatrix(0x1F8000C0);
    if (flags & 0x20) {
        Obj_mesh_draw_shaded(*(Mesh_8002B2C8 **)0x1F8000E8 + object->part, object->shades, object->color);
    } else {
        Obj_mesh_draw_shaded(*(Mesh_8002B2C8 **)0x1F8000E8, object->shades, object->color);
    }
}

/* The PS1 geometry unit, written as the SDK's inline macros do. */
#ifndef gte_ldv0
#define gte_ldv0(v) __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)" : : "r"(v))
#endif
#ifndef gte_ldv3c
#define gte_ldv3c(v)                                                           \
    __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)\n"                        \
                     "lwc2 $2, 8(%0)\nlwc2 $3, 12(%0)\n"                       \
                     "lwc2 $4, 16(%0)\nlwc2 $5, 20(%0)"                        \
                     : : "r"(v))
#endif
#ifndef gte_ldrgb
#define gte_ldrgb(c) __asm__ volatile("lwc2 $6, 0(%0)" : : "r"(c))
#endif
#ifndef gte_rtps
#define gte_rtps() __asm__ volatile("nop\nnop\n.word 0x4A180001")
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
#ifndef gte_avsz4
#define gte_avsz4() __asm__ volatile("nop\nnop\n.word 0x4B68002E")
#endif
#ifndef gte_stsxy
#define gte_stsxy(p) __asm__ volatile("swc2 $14, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_stsxy3_gt3
#define gte_stsxy3_gt3(p)                                                      \
    __asm__ volatile("swc2 $12, 8(%0)\nswc2 $13, 20(%0)\nswc2 $14, 32(%0)"     \
                     : : "r"(p) : "memory")
#endif
#ifndef gte_stopz
#define gte_stopz(p) __asm__ volatile("swc2 $24, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_stotz
#define gte_stotz(p) __asm__ volatile("swc2 $7, 0(%0)" : : "r"(p) : "memory")
#endif

typedef struct { s16 x, y, z, pad; } SVec_8002B644;
typedef struct {
    u16 uv[4];    /* a triangle uses the first three of each */
    u8 corner[4];
} Face_8002B644;
typedef struct {
    u8 triangleCount;
    u8 quadCount;
    u8 pad2[2];
    Face_8002B644 *triangles;
    Face_8002B644 *quads;
    u32 texture; /* page in the low half, clut in the high half */
    SVec_8002B644 *points;
} Mesh_8002B644;
typedef struct {
    u32 tag;
    u32 color0, xy0, uv0;
    u32 color1, xy1, uv1;
    u32 color2, xy2, uv2;
} PolyGT3_8002B644;
typedef struct {
    u32 tag;
    u32 color0, xy0, uv0;
    u32 color1, xy1, uv1;
    u32 color2, xy2, uv2;
    u32 color3, xy3, uv3;
} PolyGT4_8002B644;
typedef struct { SVec_8002B644 corner[4]; } Scratch_8002B644;

/* Multiplies a vertex colour by the tint, where 0x80 leaves it unchanged. */
#define TINT(c)                                                                \
    ((((((c) & 0xFF) * red) >> 7) & 0xFF) | (((((c) & 0xFF00) * green) >> 7) & 0xFF00) \
     | (((((c) & 0xFF0000) * blue) >> 7) & 0xFF0000))

/* Draws a mesh's shaded, textured triangles and quads, facing or not. Shades are looked up by vertex number and
 * multiplied by the tint. `tint` is then reused for each corner's colour, so the quads' code byte no longer
 * gets the tint's top byte once a triangle has been drawn. */
void Obj_mesh_draw_shaded(Mesh_8002B644 *mesh, u32 *shades, u32 tint) {
    u32 color;
    s32 opz; /* stored but never tested: faces are drawn from both sides */
    u32 otz;
    s32 count;
    Face_8002B644 *face;
    SVec_8002B644 *points;
    Scratch_8002B644 *scratch;
    PolyGT3_8002B644 *poly3;
    PolyGT4_8002B644 *poly4;
    u32 *order;
    u32 texture;
    u32 red, green, blue;
    u32 length;
    u32 mask;
    s32 i0, i1, i2, i3;

    length = 0x9000000;
    mask = 0xFFFFFF;
    scratch = (Scratch_8002B644 *)0x1F800100;
    count = mesh->triangleCount;
    face = mesh->triangles;
    color = (tint & 0xFF000000) | 0x34000000;
    texture = mesh->texture & ~0x60;
    red = tint & 0xFF;
    green = (tint & 0xFF00) >> 8;
    blue = (tint >> 16) & 0xFF;
    points = mesh->points;
    gte_ldrgb(&color);
    while (count != 0) {
        i0 = face->corner[0];
        i1 = face->corner[1];
        i2 = face->corner[2];
        scratch->corner[0] = points[i0];
        scratch->corner[1] = points[i1];
        scratch->corner[2] = points[i2];
        gte_ldv3c(scratch);
        gte_rtpt();
        gte_nclip();
        count--;
        gte_stopz(&opz);
        poly3 = *(PolyGT3_8002B644 **)0x1F800070;
        *(PolyGT3_8002B644 **)0x1F800070 = poly3 + 1;
        gte_stsxy3_gt3(poly3);
        gte_avsz3();
        gte_stotz(&otz);
        order = *(u32 **)0x1F80003C + (otz >> 1);
        poly3->tag = length | *order;
        *order = (u32)poly3 & mask;
        tint = shades[i0];
        tint = TINT(tint);
        poly3->color0 = color | tint;
        tint = shades[i1];
        tint = TINT(tint);
        poly3->color1 = tint;
        tint = shades[i2];
        tint = TINT(tint);
        poly3->color2 = tint;
        poly3->uv0 = (texture & 0xFFFF0000) | face->uv[0] | *(u32 *)0x1F8000E0;
        poly3->uv1 = (texture << 16) | face->uv[1];
        poly3->uv2 = face->uv[2];
        face++;
    }
    length = 0xC000000;
    count = mesh->quadCount;
    face = mesh->quads;
    color = (tint & 0xFF000000) | 0x3C000000;
    gte_ldrgb(&color);
    while (count != 0) {
        i0 = face->corner[0];
        i1 = face->corner[1];
        i2 = face->corner[2];
        i3 = face->corner[3];
        scratch->corner[0] = points[i0];
        scratch->corner[1] = points[i1];
        scratch->corner[2] = points[i2];
        scratch->corner[3] = points[i3];
        gte_ldv3c(scratch);
        gte_rtpt();
        gte_nclip();
        count--;
        gte_stopz(&opz);
        poly4 = *(PolyGT4_8002B644 **)0x1F800070;
        *(PolyGT4_8002B644 **)0x1F800070 = poly4 + 1;
        gte_stsxy3_gt3(poly4);
        gte_ldv0(&scratch->corner[3]);
        gte_rtps();
        gte_stsxy(&poly4->xy3);
        gte_avsz4();
        gte_stotz(&otz);
        order = *(u32 **)0x1F80003C + (otz >> 1);
        poly4->tag = length | *order;
        *order = (u32)poly4 & mask;
        tint = shades[i0];
        tint = TINT(tint);
        poly4->color0 = color | tint;
        tint = shades[i1];
        tint = TINT(tint);
        poly4->color1 = tint;
        tint = shades[i2];
        tint = TINT(tint);
        poly4->color2 = tint;
        tint = shades[i3];
        tint = TINT(tint);
        poly4->color3 = tint;
        poly4->uv0 = (texture & 0xFFFF0000) | face->uv[0] | *(u32 *)0x1F8000E0;
        poly4->uv1 = (texture << 16) | face->uv[1];
        poly4->uv2 = face->uv[2];
        poly4->uv3 = face->uv[3];
        face++;
    }
}
#undef TINT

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
#ifndef gte_rtps
#define gte_rtps() __asm__ volatile("nop\nnop\n.word 0x4A180001")
#endif
#ifndef gte_stszotz
#define gte_stszotz(p)                                                         \
    __asm__ volatile("mfc2 $12, $19\nnop\nsra $12, $12, 2\nsw $12, 0(%0)"      \
                     : : "r"(p) : "$12", "memory")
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

typedef struct { s32 x, y, z, pad; } Vec_8002BD48;
typedef struct { u8 bytes[0x14]; } Mesh_8002BD48;
typedef struct {
    u8 pad0[0x70];
    u8 *detail[3]; /* near, middle and far model, each with a header of 0x14 bytes */
} Model_8002BD48;
typedef struct {
    Model_8002BD48 *model;
    s16 m[3][3];
    u8 pad16[0xE];
    s16 x, y, z;
    s16 part;
    u32 color;    /* 0x2C */
    u32 *shades;  /* 0x30 */
} Object_8002BD48;
typedef struct { u32 clut; } Scratch_8002BD48;

/* The same as Obj_model_draw_shaded but draws with Obj_mesh_draw_shaded_add, which makes the faces semi-transparent.
 * Entry 6 of the draw table Obj_draw_tbl, which is its only use found. */
void Obj_model_draw_shaded_add(Object_8002BD48 *object, s32 flags) {
    extern u8 Draw_depth_shade_tbl[];
    void Obj_mesh_draw_shaded_add();
    Vec_8002BD48 move;
    s32 depth;

    gte_SetRotMatrix(0x1F800008);
    gte_SetTransMatrix(0x1F800008);
    gte_ldv0(&object->x);
    gte_rtps();
    gte_stszotz(&depth);
    if (depth > *(u16 *)0x1F800006 || depth < 0x30) {
        return;
    }
    if (depth > 0x708) {
        *(u8 **)0x1F8000E8 = object->model->detail[2] + 0x14;
    } else if (depth > 0x2BC) {
        *(u8 **)0x1F8000E8 = object->model->detail[1] + 0x14;
    } else {
        *(u8 **)0x1F8000E8 = object->model->detail[0] + 0x14;
    }
    ((Scratch_8002BD48 *)0x1F8000E0)->clut = Draw_depth_shade_tbl[(depth / 0x80) & 0x1F] << 16;
    gte_SetRotMatrix(0x1F800008);
    gte_ldclmv(&object->m[0][0]);
    gte_rtir();
    gte_stclmv(0x1F8000C0);
    gte_ldclmv(&object->m[0][1]);
    gte_rtir();
    gte_stclmv(0x1F8000C2);
    gte_ldclmv(&object->m[0][2]);
    gte_rtir();
    gte_stclmv(0x1F8000C4);
    gte_SetRotMatrix(0x1F800008);
    gte_ldv0(&object->x);
    gte_rtv0();
    gte_stlvnl(&move);
    *(s32 *)0x1F8000D4 = *(s32 *)0x1F80001C + move.x;
    *(s32 *)0x1F8000D8 = *(s32 *)0x1F800020 + move.y;
    *(s32 *)0x1F8000DC = *(s32 *)0x1F800024 + move.z;
    gte_SetRotMatrix(0x1F8000C0);
    gte_SetTransMatrix(0x1F8000C0);
    if (flags & 0x20) {
        Obj_mesh_draw_shaded_add(*(Mesh_8002BD48 **)0x1F8000E8 + object->part, object->shades, object->color);
    } else {
        Obj_mesh_draw_shaded_add(*(Mesh_8002BD48 **)0x1F8000E8, object->shades, object->color);
    }
}

/* The PS1 geometry unit, written as the SDK's inline macros do. */
#ifndef gte_ldv0
#define gte_ldv0(v) __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)" : : "r"(v))
#endif
#ifndef gte_ldv3c
#define gte_ldv3c(v)                                                           \
    __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)\n"                        \
                     "lwc2 $2, 8(%0)\nlwc2 $3, 12(%0)\n"                       \
                     "lwc2 $4, 16(%0)\nlwc2 $5, 20(%0)"                        \
                     : : "r"(v))
#endif
#ifndef gte_ldrgb
#define gte_ldrgb(c) __asm__ volatile("lwc2 $6, 0(%0)" : : "r"(c))
#endif
#ifndef gte_rtps
#define gte_rtps() __asm__ volatile("nop\nnop\n.word 0x4A180001")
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
#ifndef gte_avsz4
#define gte_avsz4() __asm__ volatile("nop\nnop\n.word 0x4B68002E")
#endif
#ifndef gte_stsxy
#define gte_stsxy(p) __asm__ volatile("swc2 $14, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_stsxy3_gt3
#define gte_stsxy3_gt3(p)                                                      \
    __asm__ volatile("swc2 $12, 8(%0)\nswc2 $13, 20(%0)\nswc2 $14, 32(%0)"     \
                     : : "r"(p) : "memory")
#endif
#ifndef gte_stopz
#define gte_stopz(p) __asm__ volatile("swc2 $24, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_stotz
#define gte_stotz(p) __asm__ volatile("swc2 $7, 0(%0)" : : "r"(p) : "memory")
#endif

typedef struct { s16 x, y, z, pad; } SVec_8002C0C4;
typedef struct {
    u16 uv[4];    /* a triangle uses the first three of each */
    u8 corner[4];
} Face_8002C0C4;
typedef struct {
    u8 triangleCount;
    u8 quadCount;
    u8 pad2[2];
    Face_8002C0C4 *triangles;
    Face_8002C0C4 *quads;
    u32 texture; /* page in the low half, clut in the high half */
    SVec_8002C0C4 *points;
} Mesh_8002C0C4;
typedef struct {
    u32 tag;
    u32 color0, xy0, uv0;
    u32 color1, xy1, uv1;
    u32 color2, xy2, uv2;
} PolyGT3_8002C0C4;
typedef struct {
    u32 tag;
    u32 color0, xy0, uv0;
    u32 color1, xy1, uv1;
    u32 color2, xy2, uv2;
    u32 color3, xy3, uv3;
} PolyGT4_8002C0C4;
typedef struct { SVec_8002C0C4 corner[4]; } Scratch_8002C0C4;

/* Multiplies a vertex colour by the tint, where 0x80 leaves it unchanged. */
#define TINT(c)                                                                \
    ((((((c) & 0xFF) * red) >> 7) & 0xFF) | (((((c) & 0xFF00) * green) >> 7) & 0xFF00) \
     | (((((c) & 0xFF0000) * blue) >> 7) & 0xFF0000))

/* As Obj_mesh_draw_shaded for additive semi-transparent faces: shades are taken in drawing order, not by vertex number,
 * and the tint's top byte is ignored. `tint` is reused for each corner's colour. */
void Obj_mesh_draw_shaded_add(Mesh_8002C0C4 *mesh, u32 *shades, u32 tint) {
    u32 color;
    s32 opz; /* stored but never tested: faces are drawn from both sides */
    u32 otz;
    s32 count;
    Face_8002C0C4 *face;
    SVec_8002C0C4 *points;
    Scratch_8002C0C4 *scratch;
    PolyGT3_8002C0C4 *poly3;
    PolyGT4_8002C0C4 *poly4;
    u32 *order;
    u32 texture;
    u32 red, green, blue;
    u32 length;
    u32 mask;
    s32 i0, i1, i2, i3;

    length = 0x9000000;
    mask = 0xFFFFFF;
    scratch = (Scratch_8002C0C4 *)0x1F800100;
    count = mesh->triangleCount;
    face = mesh->triangles;
    color = 0x36000000;
    red = tint & 0xFF;
    green = (tint & 0xFF00) >> 8;
    blue = (tint >> 16) & 0xFF;
    points = mesh->points;
    texture = mesh->texture;
    gte_ldrgb(&color);
    while (count != 0) {
        i0 = face->corner[0];
        i1 = face->corner[1];
        i2 = face->corner[2];
        scratch->corner[0] = points[i0];
        scratch->corner[1] = points[i1];
        scratch->corner[2] = points[i2];
        gte_ldv3c(scratch);
        gte_rtpt();
        gte_nclip();
        count--;
        gte_stopz(&opz);
        poly3 = *(PolyGT3_8002C0C4 **)0x1F800070;
        *(PolyGT3_8002C0C4 **)0x1F800070 = poly3 + 1;
        gte_stsxy3_gt3(poly3);
        gte_avsz3();
        gte_stotz(&otz);
        order = *(u32 **)0x1F80003C + (otz >> 1);
        poly3->tag = length | *order;
        *order = (u32)poly3 & mask;
        tint = shades[0];
        tint = TINT(tint);
        poly3->color0 = color | tint;
        tint = shades[1];
        tint = TINT(tint);
        poly3->color1 = tint;
        tint = shades[2];
        tint = TINT(tint);
        poly3->color2 = tint;
        poly3->uv0 = (texture & 0xFFFF0000) | face->uv[0] | *(u32 *)0x1F8000E0;
        poly3->uv1 = (texture << 16) | face->uv[1] | 0x200000;
        poly3->uv2 = face->uv[2];
        shades += 3;
        face++;
    }
    length = 0xC000000;
    count = mesh->quadCount;
    face = mesh->quads;
    color = 0x3E000000;
    gte_ldrgb(&color);
    while (count != 0) {
        i0 = face->corner[0];
        i1 = face->corner[1];
        i2 = face->corner[2];
        i3 = face->corner[3];
        scratch->corner[0] = points[i0];
        scratch->corner[1] = points[i1];
        scratch->corner[2] = points[i2];
        scratch->corner[3] = points[i3];
        gte_ldv3c(scratch);
        gte_rtpt();
        gte_nclip();
        count--;
        gte_stopz(&opz);
        poly4 = *(PolyGT4_8002C0C4 **)0x1F800070;
        *(PolyGT4_8002C0C4 **)0x1F800070 = poly4 + 1;
        gte_stsxy3_gt3(poly4);
        gte_ldv0(&scratch->corner[3]);
        gte_rtps();
        gte_stsxy(&poly4->xy3);
        gte_avsz4();
        gte_stotz(&otz);
        order = *(u32 **)0x1F80003C + (otz >> 1);
        poly4->tag = length | *order;
        *order = (u32)poly4 & mask;
        tint = shades[0];
        tint = TINT(tint);
        poly4->color0 = color | tint;
        tint = shades[1];
        tint = TINT(tint);
        poly4->color1 = tint;
        tint = shades[2];
        tint = TINT(tint);
        poly4->color2 = tint;
        tint = shades[3];
        tint = TINT(tint);
        poly4->color3 = tint;
        poly4->uv0 = (texture & 0xFFFF0000) | face->uv[0] | *(u32 *)0x1F8000E0;
        poly4->uv1 = (texture << 16) | face->uv[1] | 0x200000;
        poly4->uv2 = face->uv[2];
        poly4->uv3 = face->uv[3];
        shades += 4;
        face++;
    }
}
#undef TINT

/* Queues a ground shadow like Shadow_queue_obj, for the player: the angle is heading minus the s16 at 0x116,
 * and a floor found above the object is used as it is. Every queued shadow is drawn translucent. */
void Model_Shadow_Trans(PLAYER_WORK *model, s32 radius, s32 spread, s32 image)
{
    typedef struct { s16 rotX; s16 y; s16 z; s16 angle; s16 kind; s16 height; } Shadow_Model_Shadow_Trans;
    extern s32 Shadow_queue_count;
    extern Shadow_Model_Shadow_Trans Shadow_queue[];
    extern s32 Obj_ground_height_get();
    u32 slot;
    s32 ground;

    slot = Shadow_queue_count;
    if (slot < 0x40) {
        Shadow_queue[slot].rotX = (u16)model->x;
        if (model->ridden != 0) {
            ground = model->y;
            Shadow_queue[slot].y = ground;
        } else {
            ground = Obj_ground_height_get(model);
            Shadow_queue[slot].y = ground;
        }
        Shadow_queue[slot].z = (u16)model->z;
        Shadow_queue[slot].angle = (((u16)model->heading - model->yaw_offset) & 0xFFF) | ((spread >> 6) << 12);
        Shadow_queue[slot].kind = radius | (image << 14);
        Shadow_queue[slot].height = ground - (u16)model->y;
        Shadow_queue_count++;
    }
}

/* Queues a shadow on the floor under an object, for this frame (up to 0x40 entries): radius is centre to corner,
 * spread is the corner angle either side of the heading (0x200 gives a square), image picks one of two textures.
 * The shadow is placed at the object's own height if byte 0x76 is set, and never above the object. */
void Shadow_queue_obj(SHADOW_CASTER *model, s32 radius, s32 spread, s32 image)
{
    typedef struct { s16 rotX; s16 y; s16 z; s16 angle; s16 kind; s16 height; } Shadow_8002C8CC;
    extern s32 Shadow_queue_count;
    extern Shadow_8002C8CC Shadow_queue[];
    extern s32 Obj_ground_height_get();
    u32 slot;
    s32 ground;
    s32 y;

    slot = Shadow_queue_count;
    if (slot < 0x40) {
        Shadow_queue[slot].rotX = model->pos_x;
        if (model->ridden != 0) {
            ground = model->pos_y;
            Shadow_queue[slot].y = ground;
        } else {
            ground = Obj_ground_height_get(model);
            if (ground < model->pos_y) {
                ground = model->pos_y;
            }
            Shadow_queue[slot].y = ground;
        }
        Shadow_queue[slot].z = model->pos_z;
        Shadow_queue[slot].angle = (model->heading & 0xFFF) | ((spread >> 6) << 12);
        Shadow_queue[slot].kind = radius | (image << 14);
        Shadow_queue[slot].height = ground - (u16)model->pos_y;
        Shadow_queue_count++;
    }
}

/* Queues a floor shadow for a bare position instead of an object: the floor is looked up with no model to stand
 * on, and the fourth number of `pos` picks the texture. radius, spread and angle are as in Shadow_queue_obj. */
void Shadow_queue_pos(u16 *pos, s32 radius, s32 spread, s32 angle)
{
    typedef struct { s16 rotX; s16 y; s16 z; s16 angle; s16 kind; s16 height; } Shadow_8002CA10;
    extern s32 Shadow_queue_count;
    extern Shadow_8002CA10 Shadow_queue[];
    extern s32 Map_ground_height_box_get();
    u32 slot;
    s16 ground;
    u16 z;

    slot = Shadow_queue_count;
    if (slot < 0x40) {
        Shadow_queue[slot].rotX = pos[0];
        ground = Map_ground_height_box_get(pos, 0, 0, 0xFFFF);
        Shadow_queue[slot].y = ground;
        z = pos[2];
        Shadow_queue[slot].angle = (angle & 0xFFF) | ((spread >> 6) << 12);
        Shadow_queue[slot].z = z;
        Shadow_queue[slot].kind = radius | (pos[3] << 14);
        Shadow_queue_count++;
        Shadow_queue[slot].height = ground - pos[1];
    }
}

/* Draws every queued shadow with Shadow_draw, unpacking each entry, and empties the queue. */
void Shadow_queue_draw(void) {
    typedef struct {
        s8 pad0[6];
        s16 attr;
        u16 pos;
        s16 height;
    } Entry_8002CB18;
    extern Entry_8002CB18 Shadow_queue[];
    extern s32 Shadow_queue_count;
    void Shadow_draw();
    s32 count = Shadow_queue_count;
    s32 i;

    for (i = 0; i < count; i++) {
        s32 word = Shadow_queue[i].attr;
        s32 spreadBits = word & 0xF000;
        s32 angle = word & 0xFFF;

        word = Shadow_queue[i].pos;
        Shadow_queue[i].attr = (u32)word >> 14;
        Shadow_draw(&Shadow_queue[i], word & 0x3FFF, spreadBits >> 6, angle, Shadow_queue[i].height);
    }
    Shadow_queue_count = 0;
}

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
#ifndef gte_ldv0
#define gte_ldv0(v) __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)" : : "r"(v))
#endif
#ifndef gte_ldv3c
#define gte_ldv3c(v)                                                           \
    __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)\n"                        \
                     "lwc2 $2, 8(%0)\nlwc2 $3, 12(%0)\n"                       \
                     "lwc2 $4, 16(%0)\nlwc2 $5, 20(%0)"                        \
                     : : "r"(v))
#endif
#ifndef gte_rtps
#define gte_rtps() __asm__ volatile("nop\nnop\n.word 0x4A180001")
#endif
#ifndef gte_rtpt
#define gte_rtpt() __asm__ volatile("nop\nnop\n.word 0x4A280030")
#endif
#ifndef gte_stszotz
#define gte_stszotz(p)                                                         \
    __asm__ volatile("mfc2 $12, $19\nnop\nsra $12, $12, 2\nsw $12, 0(%0)"      \
                     : : "r"(p) : "$12", "memory")
#endif
#ifndef gte_avsz4
#define gte_avsz4() __asm__ volatile("nop\nnop\n.word 0x4B68002E")
#endif
#ifndef gte_stsxy
#define gte_stsxy(p) __asm__ volatile("swc2 $14, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_stsxy3_ft3
#define gte_stsxy3_ft3(p)                                                      \
    __asm__ volatile("swc2 $12, 8(%0)\nswc2 $13, 16(%0)\nswc2 $14, 24(%0)"     \
                     : : "r"(p) : "memory")
#endif
#ifndef gte_stotz
#define gte_stotz(p) __asm__ volatile("swc2 $7, 0(%0)" : : "r"(p) : "memory")
#endif

typedef struct { s16 x, y, z, pad; } SVec_8002CBDC;
typedef struct { s16 x, y, z, image; } Shadow_8002CBDC;
typedef struct {
    u32 tag, color;
    u32 xy0;
    u8 u0, v0;
    u16 clut;
    u32 xy1;
    u8 u1, v1;
    u16 page;
    u32 xy2;
    u8 u2, v2;
    u16 pad1E;
    u32 xy3;
    u8 u3, v3;
    u16 pad26;
} PolyFT4_8002CBDC;

/* Draws one floor shadow: a textured quad around a point, corners at radius `size` and at angle - spread,
 * angle + spread and opposite them. Subtractive; it weakens as `height` above the floor grows and is not
 * drawn above 0x240 (its packet is still taken from the heap). */
void Shadow_draw(Shadow_8002CBDC *shadow, s32 size, s32 spread, s32 angle, s32 height) {
    extern s32 rsin();
    extern s32 rcos();
    SVec_8002CBDC corner[4];
    s32 depth;
    s32 shade;
    s32 x, y, z;
    u32 *order;
    PolyFT4_8002CBDC *next;
    PolyFT4_8002CBDC *poly;

    gte_SetRotMatrix(0x1F800008);
    gte_SetTransVector(0x1F800030);
    gte_ldv0(shadow);
    gte_rtps();
    gte_stszotz(&depth);
    if (depth > *(u16 *)0x1F800006 || depth < 0x30) {
        return;
    }
    next = *(PolyFT4_8002CBDC **)0x1F800070;
    *(PolyFT4_8002CBDC **)0x1F800070 = next + 1;
    poly = next;
    if (height > 0x240) {
        return;
    }
    if (height < 0x40) {
        poly->color = 0x2E808080;
    } else {
        shade = (0x240 - height) >> 2;
        poly->color = 0x2E000000 | (shade << 16) | (shade << 8) | shade;
    }
    x = shadow->x << *(u8 *)0x1F800074;
    y = shadow->y << *(u8 *)0x1F800074;
    z = shadow->z << *(u8 *)0x1F800074;
    corner[0].x = ((rsin(angle - spread) * size) >> (12 - *(u8 *)0x1F800074)) + x;
    corner[0].y = y;
    corner[0].z = ((rcos(angle - spread) * size) >> (12 - *(u8 *)0x1F800074)) + z;
    corner[1].x = ((rsin(angle + spread) * size) >> (12 - *(u8 *)0x1F800074)) + x;
    corner[1].y = y;
    corner[1].z = ((rcos(angle + spread) * size) >> (12 - *(u8 *)0x1F800074)) + z;
    corner[2].x = x * 2 - corner[1].x;
    corner[2].y = y * 2 - corner[1].y;
    corner[2].z = z * 2 - corner[1].z;
    corner[3].x = x * 2 - corner[0].x;
    corner[3].y = y * 2 - corner[0].y;
    corner[3].z = z * 2 - corner[0].z;
    gte_SetTransMatrix(0x1F800008);
    gte_ldv3c(corner);
    gte_rtpt();
    poly->clut = 0x3EF4;
    poly->page = 0x45;
    if (shadow->image != 0) {
        poly->u0 = 0xC0;
        poly->v0 = 0xE0;
        poly->u1 = 0xDF;
        poly->v1 = 0xE0;
        poly->u2 = 0xC0;
        poly->v2 = 0xFF;
        poly->u3 = 0xDF;
        poly->v3 = 0xFF;
    } else {
        poly->u0 = 0xE0;
        poly->v0 = 0xE0;
        poly->u1 = 0xFF;
        poly->v1 = 0xE0;
        poly->u2 = 0xE0;
        poly->v2 = 0xFF;
        poly->u3 = 0xFF;
        poly->v3 = 0xFF;
    }
    gte_stsxy3_ft3(poly);
    gte_ldv0(&corner[3]);
    gte_rtps();
    gte_stsxy(&poly->xy3);
    gte_avsz4();
    gte_stotz(&depth);
    order = *(u32 **)0x1F80003C + (depth >> 1);
    poly->tag = *order | 0x9000000;
    *order = (u32)poly & 0xFFFFFF;
}

void func_800177CC(s32, s32);
extern s32 Shadow_queue_count;
extern s32 Prim_queue_count;

/* Resets drawing state: empties the shadow queue and the sprite and line list of Prim_queue_draw, clears the two
 * map cell bit tables at 0x8015BC00, sets draw mode 0 and both far limits (0x1F800006, 0x1F800076) to 0xE00. */
void Draw_queues_init(void) {
    func_800177CC(MEM_MAP_SEEN, (MEM_STAGE_IDX - 4));
    Shadow_queue_count = 0;
    *(s8 *)0x1F800075 = 0;
    *(s16 *)0x1F800004 = 0;
    *(s16 *)0x1F800006 = 0xE00;
    Prim_queue_count = 0;
    *(s16 *)0x1F800076 = 0xE00;
}

/* Shows picture `first` on the mesh at 0x800F7820 and `second` on the one at 0x800F7830, the third and fourth of
 * group 1 of the player's model (Pl_model_draw): each number picks a cell, 42 wide and 51 high, six to a row.
 * Called for the player, probably to change the face (unconfirmed). */
void Pl_face_set(s32 actor, u32 first, u32 second) {
    void Pl_mesh_uv_offset_set();
    u32 row;
    u32 column;
    row = first / 6;
    column = first % 6;
    row *= 0x33;
    column *= 0x2A;
    Pl_mesh_uv_offset_set((MEM_PL_MODEL + 0x20), (row << 8) | column);
    row = second / 6;
    column = second % 6;
    row *= 0x33;
    column *= 0x2A;
    Pl_mesh_uv_offset_set((MEM_PL_MODEL + 0x30), (row << 8) | column);
}

/* Sets the texture coordinates of a player mesh's FT3 and FT4 packets (both buffers) to those of the untouched copy
 * stored behind each block, plus an offset (u in the low byte, v above it). */
void Pl_mesh_uv_offset_set(u32 *model, s32 offset) {
    u32 i;
    u32 j;
    u32 triangles;
    u32 quads;
    u32 *to;
    u32 *from;
    u32 *quadTo;
    u32 *quadFrom;

    i = 0;
    j = model[0];
    to = (u32 *)model[1];
    triangles = j & 0xFF;
    quads = (j >> 8) & 0xFF;
    from = to + triangles * 0x11 + quads * 0x15;
    for (; i < triangles; i++) {
        for (j = 0; j < 2; j++) {
            to[i * 0x11 + j * 8 + 3] = from[i * 0x11 + j * 8 + 3] + offset;
            to[i * 0x11 + j * 8 + 5] = from[i * 0x11 + j * 8 + 5] + offset;
            to[i * 0x11 + j * 8 + 7] = from[i * 0x11 + j * 8 + 7] + offset;
        }
    }
    i = 0;
    quadTo = (u32 *)model[2];
    quadFrom = quadTo + triangles * 0x11 + quads * 0x15;
    for (; i < quads; i++) {
        for (j = 0; j < 2; j++) {
            quadTo[i * 0x15 + j * 10 + 3] = quadFrom[i * 0x15 + j * 10 + 3] + offset;
            quadTo[i * 0x15 + j * 10 + 5] = quadFrom[i * 0x15 + j * 10 + 5] + offset;
            quadTo[i * 0x15 + j * 10 + 7] = quadFrom[i * 0x15 + j * 10 + 7] + offset;
            quadTo[i * 0x15 + j * 10 + 9] = quadFrom[i * 0x15 + j * 10 + 9] + offset;
        }
    }
}

/* Returns the address of a face (four texture coordinates, four vertex numbers) in a model. The code is
 * detail level << 24 | list << 16 (0 triangles, 1 quads) | mesh << 8 | face number. */
s32 Model_face_get(s32 model, u32 code) {
    typedef struct {
        u8 pad0[8];
        s32 lists[3];
    } Part_8002D22C;
    Part_8002D22C *parts = (Part_8002D22C *)*(s32 *)(model + (code >> 24) * 4 + 0x70);
    u32 n = (code >> 8) & 0xFF;
    u32 slot = (code >> 16) & 0xFF;

    return parts[1 + n].lists[slot - 1] + (code & 0xFF) * 0xC;
}

/* Replaces the four texture coordinates of one face of a model (8 bytes), named by the code of
 * Model_face_get. The model itself is changed, so it affects every later draw of it. */
void Model_face_uv_set(s32 model, u32 code, void *source) {
    typedef struct {
        u8 pad0[8];
        s32 lists[3];
    } Part_8002D27C;
    typedef struct {
        s32 x;
        s32 y;
    } Pair_8002D27C;
    Part_8002D27C *parts = (Part_8002D27C *)*(s32 *)(model + (code >> 24) * 4 + 0x70);
    u32 n = (code >> 8) & 0xFF;
    u32 slot = (code >> 16) & 0xFF;
    Pair_8002D27C *dest = (Pair_8002D27C *)(parts[1 + n].lists[slot - 1] + (code & 0xFF) * 0xC);

    dest->x = ((Pair_8002D27C *)source)->x;
    dest->y = ((Pair_8002D27C *)source)->y;
}

/* Returns the address of a vertex (8 bytes) in a model. The code is detail level << 24 | mesh << 8 |
 * vertex number; bits 16..23 are not used. */
s32 Model_vertex_get(s32 model, u32 code) {
    typedef struct {
        u8 pad0[0x70];
        u8 *groups[1];
    } Model_8002D2DC;
    u8 *parts = ((Model_8002D2DC *)model)->groups[code >> 24];
    u32 n = (code >> 8) & 0xFF;

    return (s32)((MODEL_MESH *)(parts + n * 0x14))->points + (code & 0xFF) * 8;
}

