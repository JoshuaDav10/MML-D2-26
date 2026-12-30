#include "common.h"
#include "memory_map.h"

/* Keep these routines in link order. */
/* Draws a disc and bands of textured quads around (x, y) whose texture is the frame buffer's own picture,
 * each band sampled closer to the centre than it is drawn (rising from `inner` towards `outer`), so the screen
 * looks bent like a shock wave. Drawn for shots of kind 0x33 in state 0xFE. */
void Screen_ripple_draw(s32 x, s32 y, s32 inner, s32 outer)
{
    typedef struct { u32 addr : 24; u32 len : 8; } Tag_800272D0;
    typedef struct { u32 tag; u32 color; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad2; s16 x3, y3; u8 u3, v3; u16 pad3; } Quad_800272D0;
    extern s16 Cos64_tbl[];
    extern s16 Sin64_tbl[];
    extern u8 *Draw_buf_now;
    extern s32 rsin();
    s32 cosine;
    s32 sine;
    s32 step;
    s32 angle;
    s32 radius;
    s32 wave;
    s32 width;
    s32 lastRadius;
    s32 lastWave;
    s32 turn;
    s32 prevCos, prevSin;
    s32 u, v;
    s32 shift;
    u32 limit;
    u32 i;
    Quad_800272D0 *quad;

    cosine = 0x1000;
    sine = 0;
    step = 0;
    radius = 0;
    wave = 0;
    width = outer - inner;
    for (angle = 0; angle < 0x400; step += 0x10, angle += step) {
        lastRadius = radius;
        turn = angle + step;
        radius = ((rsin(turn) * width) >> 12) + inner;
        lastWave = wave;
        wave = ((turn * width) >> 10) + inner;
        for (i = 0; i < 0x10; i++) {
            prevCos = cosine;
            prevSin = sine;
            quad = (*(Quad_800272D0 **)0x1F800070)++;
            quad->tag = 0x9000000;
            quad->color = 0x2C808080;
            cosine = Cos64_tbl[(i + 1) * 4];
            sine = Sin64_tbl[(i + 1) * 4];
            quad->x0 = ((prevCos * lastRadius) >> 12) + x;
            quad->y0 = ((prevSin * lastRadius) >> 12) + y;
            quad->x1 = ((cosine * lastRadius) >> 12) + x;
            quad->y1 = ((sine * lastRadius) >> 12) + y;
            quad->x2 = ((prevCos * radius) >> 12) + x;
            quad->y2 = ((prevSin * radius) >> 12) + y;
            quad->x3 = ((cosine * radius) >> 12) + x;
            quad->y3 = ((sine * radius) >> 12) + y;
            if (quad->x0 < 0xA0) {
                shift = 0;
                limit = 0x100;
                quad->tpage = (*(u8 *)0x1F800000 << 4) | 0x100;
            } else {
                shift = 0x40;
                limit = 0x100;
                quad->tpage = (*(u8 *)0x1F800000 << 4) | 0x101;
            }
            u = ((prevCos * lastWave) >> 12) + x - shift;
            if ((u32)u < limit) {
                quad->u0 = u;
                v = ((prevSin * lastWave) >> 12) + y;
                if ((u32)v < limit) {
                    quad->v0 = v;
                    u = ((cosine * lastWave) >> 12) + x - shift;
                    if ((u32)u < limit) {
                        quad->u1 = u;
                        v = ((sine * lastWave) >> 12) + y;
                        if ((u32)v < limit) {
                            quad->v1 = v;
                            u = ((prevCos * wave) >> 12) + x - shift;
                            if ((u32)u < limit) {
                                quad->u2 = u;
                                v = ((prevSin * wave) >> 12) + y;
                                if ((u32)v < limit) {
                                    quad->v2 = v;
                                    u = ((cosine * wave) >> 12) + x - shift;
                                    if ((u32)u < limit) {
                                        quad->u3 = u;
                                        v = ((sine * wave) >> 12) + y;
                                        if ((u32)v < limit) {
                                            quad->v3 = v;
                                            ((Tag_800272D0 *)quad)->addr = ((Tag_800272D0 *)(Draw_buf_now + 0x78))->addr;
                                            ((Tag_800272D0 *)(Draw_buf_now + 0x78))->addr = (u32)quad;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

/* Draws one frame's players (both records), player shots, shots, effects, small objects, queued shadows and
 * queued sprites and lines, timing the passes with VSync. Does nothing while Screen_freeze_flag is set. */
void Obj_draw_non_actors(void)
{
    s32 unused[2];
    extern s32 Screen_freeze_flag;
    extern u8 Player_work[];
    extern u8 Player_work2[];
    extern u8 Player_ot_tbl[][0x800];
    extern u8 Player2_ot_tbl[][0x800];
    extern s32 Draw_time_map_scan;
    extern s32 Draw_time_map_blocks;
    extern s32 Draw_time_shots;
    extern s32 Draw_time_effects;
    extern s32 Draw_time_small_objs;
    extern s32 VSync();
    extern s32 Pl_draw_setup();
    extern void Pl_model_draw();
    extern void Shot_draw_all();
    extern void Effect_draw_all();
    extern void Small_object_draw_all();
    extern void Shadow_queue_draw();
    extern void Prim_queue_draw();

    if (Screen_freeze_flag != 0) {
        return;
    }
    if (*(s8 *)Player_work & Player_work[6] & 2) {
        if (Pl_draw_setup(Player_work, Player_ot_tbl[*(u8 *)0x1F800000]) != 0) {
            Pl_model_draw(Player_work, Player_ot_tbl[*(u8 *)0x1F800000]);
        }
    }
    if (*(s8 *)Player_work2 & Player_work2[6] & 2) {
        if (Pl_draw_setup(Player_work2, Player2_ot_tbl[*(u8 *)0x1F800000]) != 0) {
            Pl_model_draw(Player_work2, Player2_ot_tbl[*(u8 *)0x1F800000]);
        }
    }
    *(s32 *)(MEM_DRAW_TIMES + 0x18) = VSync(1);
    Shot_draw_all();
    Draw_time_shots = (VSync(1) - *(s32 *)(MEM_DRAW_TIMES + 0x18)) & 0xFFFF;
    *(s32 *)(MEM_DRAW_TIMES + 0x18) = VSync(1);
    Effect_draw_all();
    Draw_time_effects = (VSync(1) - *(s32 *)(MEM_DRAW_TIMES + 0x18)) & 0xFFFF;
    *(s32 *)(MEM_DRAW_TIMES + 0x18) = VSync(1);
    Small_object_draw_all();
    Draw_time_small_objs = (VSync(1) - *(s32 *)(MEM_DRAW_TIMES + 0x18)) & 0xFFFF;
    *(s32 *)(MEM_DRAW_TIMES + 0x18) = VSync(1);
    Shadow_queue_draw();
    Draw_time_map_blocks = (VSync(1) - *(s32 *)(MEM_DRAW_TIMES + 0x18)) & 0xFFFF;
    *(s32 *)(MEM_DRAW_TIMES + 0x18) = VSync(1);
    Prim_queue_draw();
    Draw_time_map_scan = (VSync(1) - *(s32 *)(MEM_DRAW_TIMES + 0x18)) & 0xFFFF;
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

typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } Matrix_8002786C;
typedef struct { s16 x, y, z, pad; } SVec_8002786C;
typedef struct { s32 x, y, z, pad; } Vec_8002786C;
typedef struct {
    u8 pad0[0x170];
    s8 weapon;
    s8 armed;
    u8 pad172[0x56];
    Matrix_8002786C joints[15];
    SVec_8002786C offsets[1];
} Body_8002786C;
typedef struct {
    u8 pad0[0x1C];
    u8 *rows[3][5];
    u8 pad58[0x10];
    u8 bones[1];
} Models_8002786C;
typedef struct {
    u8 pad0[0xA0];
    u8 rows[3][5];
} Counts_8002786C;
/* Draws a player's model into its own ordering table: five groups of meshes, each mesh placed with the matrix
 * and position of its bone. Bytes 0x171 and 0x170 of the record pick one of three lists of meshes. */
void Pl_model_draw(Body_8002786C *body, u32 *order) {
    /* Three tables in a row, reached from the nearest symbols below them. */
    extern Counts_8002786C Debug_text_rainbow_tbl;
    extern Models_8002786C Obj_draw_tbl;
    void Pl_mesh_triangles_draw();
    void Pl_mesh_quads_draw();
    s32 unused[4];
    Vec_8002786C move;
    s32 set;
    s32 part;
    s32 bone;
    s32 i;
    s32 count;

    if (body->armed == 0) {
        set = 0;
    } else if (body->weapon == 0) {
        set = 2;
    } else {
        set = 1;
    }
    for (part = 0, bone = 0; part < 5; part++) {
        count = Debug_text_rainbow_tbl.rows[set][part];
        *(u8 **)0x1F8000E8 = Obj_draw_tbl.rows[set][part];
        for (i = 0; i < count; i++) {
            gte_SetRotMatrix(0x1F800008);
            gte_ldclmv(&body->joints[Obj_draw_tbl.bones[bone]].m[0][0]);
            gte_rtir();
            gte_stclmv(0x1F8000C0);
            gte_ldclmv(&body->joints[Obj_draw_tbl.bones[bone]].m[0][1]);
            gte_rtir();
            gte_stclmv(0x1F8000C2);
            gte_ldclmv(&body->joints[Obj_draw_tbl.bones[bone]].m[0][2]);
            gte_rtir();
            gte_stclmv(0x1F8000C4);
            gte_SetRotMatrix(0x1F800008);
            gte_ldv0(&body->offsets[Obj_draw_tbl.bones[bone]]);
            gte_rtv0();
            gte_stlvnl(&move);
            *(s32 *)0x1F8000D4 = *(s32 *)0x1F80001C + move.x;
            *(s32 *)0x1F8000D8 = *(s32 *)0x1F800020 + move.y;
            *(s32 *)0x1F8000DC = *(s32 *)0x1F800024 + move.z;
            gte_SetRotMatrix(0x1F8000C0);
            gte_SetTransMatrix(0x1F8000C0);
            Pl_mesh_triangles_draw(*(u8 **)0x1F8000E8, order, *(u8 **)0x1F8000E8 + 0xC);
            Pl_mesh_quads_draw(*(u8 **)0x1F8000E8, order, *(u8 **)0x1F8000E8 + 0xC);
            *(u8 **)0x1F8000E8 += 0x10;
            bone++;
        }
    }
}

/* The PS1 geometry unit, written as the SDK's inline macros do. */
#ifndef gte_ldv3
#define gte_ldv3(a, b, c)                                                      \
    __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)\n"                        \
                     "lwc2 $2, 0(%1)\nlwc2 $3, 4(%1)\n"                        \
                     "lwc2 $4, 0(%2)\nlwc2 $5, 4(%2)"                          \
                     : : "r"(a), "r"(b), "r"(c))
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

typedef struct {
    u32 tag;
    u32 color;
    u32 xy0;
    u32 uv0;
    u32 xy1;
    u32 uv1;
    u32 xy2;
    u32 uv2;
} PolyFT3_80027BE0;
typedef struct {
    PolyFT3_80027BE0 prims[2]; /* one for each display buffer */
    u32 corners;               /* three vertex numbers, a byte each */
} Face_80027BE0;
typedef struct { s16 x, y, z, pad; } SVec_80027BE0;
typedef struct {
    u8 count;
    u8 pad1[3];
    Face_80027BE0 *faces;
} Mesh_80027BE0;

/* Projects every triangle of a mesh and links the ones that face the camera, using the packets already built
 * (one per display buffer) and depth counted from Debug_text_rainbow_start[0x81].
 * The first argument holds the mesh at first and then the packet being filled. */
void Pl_mesh_triangles_draw(void *arg, u32 *order, SVec_80027BE0 **vertices) {
    extern s32 Debug_text_rainbow_start;
    s32 opz;
    s32 otz;
    s32 count;
    SVec_80027BE0 *points;
    Face_80027BE0 *face;
    u32 *next;
    u32 corners;
    u32 color;
    u32 mask;
    u32 length;
    u32 *ot;

    face = ((Mesh_80027BE0 *)arg)->faces;
    count = ((Mesh_80027BE0 *)arg)->count;
    points = *vertices;
    next = &face->corners;
    corners = *next;
    arg = &face->prims[*(u8 *)0x1F800000];
    gte_ldv3(&points[corners & 0xFF], &points[(corners & 0xFF00) >> 8], &points[(corners >> 16) & 0xFF]);
    gte_rtpt();
    ot = order;
    mask = 0xFFFFFF;
    color = *(u32 *)0x1F8000E4;
    length = 0x7000000;
    while (count != 0) {
        corners = *next;
        gte_ldv3(&points[corners & 0xFF], &points[(corners & 0xFF00) >> 8], &points[(corners & 0xFF0000) >> 16]);
        gte_rtpt();
        gte_nclip();
        count--;
        gte_stopz(&opz);
        if (opz > 0) {
            gte_stsxy3_ft3(arg);
            gte_avsz3();
            ((PolyFT3_80027BE0 *)arg)->uv0 = (((PolyFT3_80027BE0 *)arg)->uv0 & 0xFFF8FFFF) | ((PolyFT3_80027BE0 *)0x1F8000E0)->tag;
            gte_stotz(&otz);
            *(u32 *)arg = length | ot[otz - (&Debug_text_rainbow_start)[0x81]];
            ot[otz - (&Debug_text_rainbow_start)[0x81]] = (u32)arg & mask;
            ((PolyFT3_80027BE0 *)arg)->color = color;
        }
        next += 17;
        arg = (u8 *)arg + 0x44;
    }
}

/* The PS1 geometry unit, written as the SDK's inline macros do. */
#ifndef gte_ldv0
#define gte_ldv0(v) __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)" : : "r"(v))
#endif
#ifndef gte_ldv3
#define gte_ldv3(a, b, c)                                                      \
    __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)\n"                        \
                     "lwc2 $2, 0(%1)\nlwc2 $3, 4(%1)\n"                        \
                     "lwc2 $4, 0(%2)\nlwc2 $5, 4(%2)"                          \
                     : : "r"(a), "r"(b), "r"(c))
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
#ifndef gte_stopz
#define gte_stopz(p) __asm__ volatile("swc2 $24, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_stotz
#define gte_stotz(p) __asm__ volatile("swc2 $7, 0(%0)" : : "r"(p) : "memory")
#endif

typedef struct {
    u32 tag;
    u32 color;
    u32 xy0;
    u32 uv0;
    u32 xy1;
    u32 uv1;
    u32 xy2;
    u32 uv2;
    u32 xy3;
    u32 uv3;
} PolyFT4_80027D94;
typedef struct {
    PolyFT4_80027D94 prims[2]; /* one for each display buffer */
    u32 corners;               /* four vertex numbers, a byte each */
} Face_80027D94;
typedef struct { s16 x, y, z, pad; } SVec_80027D94;
typedef struct {
    u8 pad0;
    u8 count;
    u8 pad2[6];
    Face_80027D94 *faces;
} Mesh_80027D94;

/* The same as Pl_mesh_triangles_draw for the mesh's quads.
 * The first argument holds the mesh at first and then the packet being filled. */
void Pl_mesh_quads_draw(void *arg, u32 *order, SVec_80027D94 **vertices) {
    extern s32 Debug_text_rainbow_start;
    s32 opz;
    s32 otz;
    s32 count;
    SVec_80027D94 *points;
    Face_80027D94 *face;
    u32 *next;
    u32 corners;
    u32 color;
    u32 mask;
    u32 length;

    face = ((Mesh_80027D94 *)arg)->faces;
    count = ((Mesh_80027D94 *)arg)->count;
    points = *vertices;
    next = &face->corners;
    corners = *next;
    arg = &face->prims[*(u8 *)0x1F800000];
    gte_ldv3(&points[corners & 0xFF], &points[(corners & 0xFF00) >> 8], &points[(corners & 0xFF0000) >> 16]);
    gte_rtpt();
    mask = 0xFFFFFF;
    color = *(u32 *)0x1F8000E4 | 0x8000000;
    length = 0x9000000;
    while (count != 0) {
        corners = *next;
        gte_ldv3(&points[corners & 0xFF], &points[(corners & 0xFF00) >> 8], &points[(corners & 0xFF0000) >> 16]);
        gte_rtpt();
        gte_nclip();
        count--;
        gte_stopz(&opz);
        if (opz > 0) {
            gte_stsxy3_ft3(arg);
            gte_ldv0(&points[(corners & 0xFF000000) >> 24]);
            gte_rtps();
            gte_stsxy(&((PolyFT4_80027D94 *)arg)->xy3);
            gte_avsz4();
            ((PolyFT4_80027D94 *)arg)->uv0 = (((PolyFT4_80027D94 *)arg)->uv0 & 0xFFF8FFFF) | *(u32 *)0x1F8000E0;
            gte_stotz(&otz);
            *(u32 *)arg = length | order[otz - (&Debug_text_rainbow_start)[0x81]];
            order[otz - (&Debug_text_rainbow_start)[0x81]] = (u32)arg & mask;
            ((PolyFT4_80027D94 *)arg)->color = color;
        }
        next += 21;
        arg = (u8 *)arg + 0x54;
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
#ifndef gte_ldrgb
#define gte_ldrgb(c) __asm__ volatile("lwc2 $6, 0(%0)" : : "r"(c))
#endif
#ifndef gte_rtps
#define gte_rtps() __asm__ volatile("nop\nnop\n.word 0x4A180001")
#endif
#ifndef gte_dpcs
#define gte_dpcs() __asm__ volatile("nop\nnop\n.word 0x4A780010")
#endif
#ifndef gte_stszotz
#define gte_stszotz(p)                                                         \
    __asm__ volatile("mfc2 $12, $19\nnop\nsra $12, $12, 2\nsw $12, 0(%0)"      \
                     : : "r"(p) : "$12", "memory")
#endif
#ifndef gte_strgb
#define gte_strgb(c) __asm__ volatile("swc2 $22, 0(%0)" : : "r"(c) : "memory")
#endif

typedef struct { s16 x, y, z, pad; } SVec_80027F78;
typedef struct {
    u8 pad0[0x3A8];
    s16 x, y, z; /* 0x3A8 */
} Body_80027F78;
typedef struct {
    unsigned next : 24;
    unsigned length : 8;
} Tag_80027F78;
typedef struct { u32 clut; } Scratch_80027F78;

/* Puts the entries from `first` back to `last` in front of what `at` points to. */
#define LINK_80027F78(at, last, first)                                         \
    ((Tag_80027F78 *)(first))->next = ((Tag_80027F78 *)(at))->next;            \
    ((Tag_80027F78 *)(at))->next = (u32)(last)

/* Sets the colour and shade a player is drawn with (the colour pulses while either of two timers runs) and links
 * the player's own ordering table into the main one around the player's depth.
 * Returns 0, linking nothing, when the player is beyond the far limit. */
s32 Pl_draw_setup(Body_80027F78 *body, u32 *order) {
    extern s32 Debug_text_rainbow_start;
    extern u8 Scene_work[];
    extern s16 Sin64_tbl[];
    extern u8 Draw_depth_shade_tbl[];
    extern u32 Main_ot_tbl[2][0x1000];
    s32 Pl_invulnerable_time_get();
    s32 Pl_camouflage_time_get();
    SVec_80027F78 pos;
    s32 depth;
    s32 timer;
    s32 timer2;
    s32 shade;
    u32 color;
    s32 near;
    s32 far;
    s32 last;
    s32 i;

    pos.x = body->x;
    pos.y = body->y;
    pos.z = body->z;
    (&Debug_text_rainbow_start)[0x82] = 0;
    gte_SetRotMatrix(0x1F800008);
    gte_SetTransMatrix(0x1F800008);
    gte_ldv0(&pos);
    gte_rtps();
    gte_stszotz(&depth);
    *(u32 *)0x1F8000E4 = 0x24808080;
    if (Scene_work[0] == 0) {
        timer = Pl_invulnerable_time_get();
        timer2 = Pl_camouflage_time_get();
        if (timer >= 0x5A || timer2 >= 0x5A || !(*(u16 *)0x1F800002 & 1)) {
            if (timer != 0) {
                shade = (Sin64_tbl[(*(u16 *)0x1F800002 & 0x1F) * 2] >> 6) + 0xBF;
                color = (shade << 8) | 0x24000000;
                *(u32 *)0x1F8000E4 = (shade | color) | (shade << 16);
            }
            if (timer2 != 0) {
                *(u32 *)0x1F8000E4 |= 0x2000000;
            }
        }
    }
    gte_ldrgb(0x1F8000E4);
    gte_dpcs();
    gte_strgb(0x1F8000E4);
    ((Scratch_80027F78 *)0x1F8000E0)->clut = Draw_depth_shade_tbl[(depth / 0x80) & 0x1F] << 16;
    if (depth > *(u16 *)0x1F800006) {
        return 0;
    }
    depth -= 0x100;
    (&Debug_text_rainbow_start)[0x81] = depth;
    near = (depth >> 1) * 2 + 2;
    far = ((depth + 0x1FF) >> 1) * 2;
    last = far + 2;
    if (near >= 0) {
        LINK_80027F78(&Main_ot_tbl[*(u8 *)0x1F800000][near >> 1], order + near - depth - 1, order);
    }
    for (i = near; i < far; i += 2) {
        if (i >= 0) {
            LINK_80027F78(&Main_ot_tbl[*(u8 *)0x1F800000][i >> 1], &order[i - depth + 1], &order[i - depth]);
        }
    }
    if (last >= 0) {
        LINK_80027F78(&Main_ot_tbl[*(u8 *)0x1F800000][last >> 1], &order[0x1FF], order + far - depth);
    }
    return 1;
}
#undef LINK_80027F78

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
#ifndef gte_ldrgb
#define gte_ldrgb(c) __asm__ volatile("lwc2 $6, 0(%0)" : : "r"(c))
#endif
#ifndef gte_lddp
#define gte_lddp(p) __asm__ volatile("mtc2 %0, $8" : : "r"(p))
#endif
#ifndef gte_dpcs
#define gte_dpcs() __asm__ volatile("nop\nnop\n.word 0x4A780010")
#endif
#ifndef gte_stdp
#define gte_stdp(p) __asm__ volatile("swc2 $8, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_stsxy
#define gte_stsxy(p) __asm__ volatile("swc2 $14, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_strgb
#define gte_strgb(c) __asm__ volatile("swc2 $22, 0(%0)" : : "r"(c) : "memory")
#endif

typedef struct { s16 x, y, z, color; } SVec_8002831C;
typedef struct { s32 x, y, z, pad; } Vec_8002831C;
typedef struct { s16 m[3][3]; u8 pad12[0xE]; } Matrix_8002831C;
typedef struct { u8 bytes[0x14]; } Mesh_8002831C;
typedef struct {
    u8 pad0[0x70];
    u8 *detail[3]; /* near, middle and far model, each with a header of 0x14 bytes */
} Model_8002831C;
typedef struct {
    u8 mesh;
    s8 count;  /* number of parts, in the first entry only */
    u8 pad2;
    s8 shown;  /* the part is left out when negative */
} Part_8002831C;
typedef struct {
    u8 flags;
    u8 kind;
    u8 pad2[4];
    u8 drawn;                /* 0x06, the top bit is set when the object is drawn */
    u8 pad7[0xD];
    SVec_8002831C center;    /* 0x14 */
    u8 pad1C[0x6C];
    Model_8002831C *model;   /* 0x88 */
    u8 pad8C[0x6C];
    Part_8002831C parts[1];  /* 0xF8 */
    u8 padFC[0x62];
    s16 color;               /* 0x15E, 5 bits for each colour; 0: each part has its own */
    u8 pad160[0x20];
    SVec_8002831C offsets[13]; /* 0x180, where each part sits */
    Matrix_8002831C joints[1]; /* 0x1E8, how each part is turned */
    u8 pad208[0x38];
    Matrix_8002831C joints2[1]; /* 0x240, the same for big actors (class 0x40) */
} Object_8002831C;
typedef struct { u32 clut; } Scratch_8002831C;

#define COLOR_8002831C(c) \
    ((((c) & 0x1F) << 3) | (((c) & 0x3E0) << 6) | (((c) & 0x7C00) << 9) | (((c) & 0x8000) << 10))

/* Draws an actor made of parts: skipped when off screen or too far (flag 0x40 skips that test within the far
 * limit), model picked by distance, each shown part placed on its matrix, coloured and drawn with Actor_mesh_draw.
 * Sets bit 7 of byte 6 when it is drawn. Big actors (class 0x40) keep their matrices at 0x240. */
void Actor_model_draw(Object_8002831C *object) {
    extern u8 Draw_depth_shade_tbl[];
    void Actor_mesh_draw();
    Vec_8002831C move;
    SVec_8002831C unused; /* only fills the frame */
    SVec_8002831C screen;
    s32 depth; /* later the number of parts */
    s32 i;
    s32 color;
    s32 partColor;

    gte_SetRotMatrix(0x1F800008);
    gte_SetTransVector(0x1F800030);
    gte_ldv0(&object->center);
    gte_rtps();
    gte_stdp(0x1F8000EC);
    gte_stsxy(&screen);
    gte_stszotz(&depth);
    object->drawn &= 0x7F;
    if (!(object->flags & 0x40) || depth >= *(u16 *)0x1F800006) {
        if (depth > *(u16 *)0x1F800006 || depth < (0x30 >> *(u8 *)0x1F800074)) {
            return;
        }
        if ((u16)(screen.x + 0x160) > 0x400 || (u16)(screen.y + 0x88) > 0x400) {
            return;
        }
    }
    object->drawn |= 0x80;
    ((Scratch_8002831C *)0x1F8000E0)->clut = Draw_depth_shade_tbl[(depth / 0x80) & 0x1F] << 16;
    if (depth > 0x708) {
        *(u8 **)0x1F8000E8 = object->model->detail[2] + 0x14;
    } else if (depth > 0x2BC) {
        if (*(u8 *)0x1F800078 & 8) {
            *(u8 **)0x1F8000E8 = object->model->detail[2] + 0x14;
        } else {
            *(u8 **)0x1F8000E8 = object->model->detail[1] + 0x14;
        }
    } else {
        *(u8 **)0x1F8000E8 = object->model->detail[0] + 0x14;
    }
    depth = object->parts[0].count;
    color = object->color;
    *(u32 *)0x1F8000E4 = COLOR_8002831C(color);
    gte_ldrgb(0x1F8000E4);
    gte_dpcs();
    gte_strgb(0x1F8000E4);
    for (i = 0; i < depth; i++) {
        if (object->parts[i].shown >= 0) {
            if ((object->kind & 0xE0) == 0x40) {
                gte_SetRotMatrix(0x1F800008);
                gte_ldclmv(&object->joints2[i].m[0][0]);
                gte_rtir();
                gte_stclmv(0x1F8000C0);
                gte_ldclmv(&object->joints2[i].m[0][1]);
                gte_rtir();
                gte_stclmv(0x1F8000C2);
                gte_ldclmv(&object->joints2[i].m[0][2]);
                gte_rtir();
                gte_stclmv(0x1F8000C4);
            } else {
                gte_SetRotMatrix(0x1F800008);
                gte_ldclmv(&object->joints[i].m[0][0]);
                gte_rtir();
                gte_stclmv(0x1F8000C0);
                gte_ldclmv(&object->joints[i].m[0][1]);
                gte_rtir();
                gte_stclmv(0x1F8000C2);
                gte_ldclmv(&object->joints[i].m[0][2]);
                gte_rtir();
                gte_stclmv(0x1F8000C4);
            }
            gte_SetRotMatrix(0x1F800008);
            gte_ldv0(&object->offsets[i]);
            gte_rtv0();
            gte_stlvnl(&move);
            *(s32 *)0x1F8000D4 = *(s32 *)0x1F80001C + move.x;
            *(s32 *)0x1F8000D8 = *(s32 *)0x1F800020 + move.y;
            *(s32 *)0x1F8000DC = *(s32 *)0x1F800024 + move.z;
            gte_SetRotMatrix(0x1F8000C0);
            gte_SetTransMatrix(0x1F8000C0);
            if (color == 0) {
                partColor = object->offsets[i].color;
                *(u32 *)0x1F8000E4 = COLOR_8002831C(partColor);
                gte_lddp(0x1F8000EC); /* loads the address, not the depth value stored there */
                gte_ldrgb(0x1F8000E4);
                gte_dpcs();
                gte_strgb(0x1F8000E4);
            }
            Actor_mesh_draw(*(Mesh_8002831C **)0x1F8000E8 + object->parts[i].mesh);
        }
    }
}
#undef COLOR_8002831C

/* The PS1 geometry unit, written as the SDK's inline macros do. */
#ifndef gte_ldv3c
#define gte_ldv3c(v)                                                           \
    __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)\n"                        \
                     "lwc2 $2, 8(%0)\nlwc2 $3, 12(%0)\n"                       \
                     "lwc2 $4, 16(%0)\nlwc2 $5, 20(%0)"                        \
                     : : "r"(v))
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
#ifndef gte_stsxy3c
#define gte_stsxy3c(p)                                                         \
    __asm__ volatile("swc2 $12, 0(%0)\nswc2 $13, 4(%0)\nswc2 $14, 8(%0)"       \
                     : : "r"(p) : "memory")
#endif
#ifndef gte_stsz3c
#define gte_stsz3c(p)                                                          \
    __asm__ volatile("swc2 $17, 0(%0)\nswc2 $18, 4(%0)\nswc2 $19, 8(%0)"       \
                     : : "r"(p) : "memory")
#endif
#ifndef gte_ldsxy3
#define gte_ldsxy3(a, b, c)                                                    \
    __asm__ volatile("mtc2 %0, $12\nmtc2 %2, $14\nmtc2 %1, $13"                \
                     : : "r"(a), "r"(b), "r"(c))
#endif
#ifndef gte_ldsz3
#define gte_ldsz3(a, b, c)                                                     \
    __asm__ volatile("mtc2 %0, $17\nmtc2 %1, $18\nmtc2 %2, $19"                \
                     : : "r"(a), "r"(b), "r"(c))
#endif
#ifndef gte_ldsz4
#define gte_ldsz4(a, b, c, d)                                                  \
    __asm__ volatile("mtc2 %0, $16\nmtc2 %1, $17\nmtc2 %2, $18\nmtc2 %3, $19"  \
                     : : "r"(a), "r"(b), "r"(c), "r"(d))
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

typedef struct { s16 x, y, z, pad; } SVec_800289A0;
typedef struct {
    u32 tag, color;
    u32 xy0, uv0;
    u32 xy1, uv1;
    u32 xy2, uv2;
} PolyFT3_800289A0;
typedef struct {
    u32 tag, color;
    u32 xy0, uv0;
    u32 xy1, uv1;
    u32 xy2, uv2;
    u32 xy3, uv3;
} PolyFT4_800289A0;
typedef struct {
    u16 uv[4];   /* texture coordinates of each corner */
    u32 corners; /* vertex numbers, a byte each */
} Face_800289A0;
typedef struct {
    u8 triangleCount;
    u8 quadCount;
    u8 vertexCount;
    u8 pad3;
    Face_800289A0 *triangles;
    Face_800289A0 *quads;
    u32 texture; /* clut in the high half, page in the low half */
    SVec_800289A0 *vertices;
} Mesh_800289A0;

/* Projects all vertices of a mesh into the scratchpad, then links its textured triangles and quads that face
 * the camera into the ordering table, leaving out those whose depth falls outside the table. */
void Actor_mesh_draw(Mesh_800289A0 *mesh) {
    s32 depths[4];
    s32 opz;
    s32 otz;
    u32 mask = 0xFFFFFF;
    u32 *xy = (u32 *)0x1F800100;  /* projected corner of each vertex */
    u16 *sz = (u16 *)0x1F800300;  /* its depth */
    u32 i;
    u32 vertexCount;
    u32 count;
    u32 texture;
    SVec_800289A0 *vertices;
    Face_800289A0 *face;
    u32 corners;
    u32 a, b, c, d;
    u32 length;
    u32 color;
    u32 *order;
    PolyFT4_800289A0 *packet; /* the triangles use only its first eight words */

    vertexCount = mesh->vertexCount;
    texture = mesh->texture;
    vertices = mesh->vertices;
    for (i = 0; i < vertexCount; i += 3) {
        gte_ldv3c(&vertices[i]);
        gte_rtpt();
        gte_stsxy3c(&xy[i]);
        gte_stsz3c(depths);
        sz[i] = depths[0];
        sz[i + 1] = depths[1];
        sz[i + 2] = depths[2];
    }

    length = 0x7000000;
    color = *(u32 *)0x1F8000E4 | 0x24000000;
    count = mesh->triangleCount;
    face = mesh->triangles;
    while (count != 0) {
        corners = face->corners;
        a = corners & 0xFF;
        b = (corners >> 8) & 0xFF;
        c = (corners >> 16) & 0xFF;
        gte_ldsxy3(xy[a], xy[b], xy[c]);
        gte_nclip();
        count--;
        gte_stopz(&opz);
        if (opz > 0) {
            packet = *(PolyFT4_800289A0 **)0x1F800070;
            *(PolyFT3_800289A0 **)0x1F800070 = (PolyFT3_800289A0 *)packet + 1;
            gte_stsxy3_ft3(packet);
            gte_ldsz3(sz[a], sz[b], sz[c]);
            gte_avsz3();
            gte_stotz(&otz);
            order = *(u32 **)0x1F80003C + ((u32)otz >> 1);
            if ((u32)order - *(u32 *)0x1F80003C < 0x2000) { /* inside the table */
                packet->tag = length | *order;
                *order = (u32)packet & mask;
                packet->color = color;
                packet->uv0 = (texture & 0xFFFF0000) | face->uv[0] | *(u32 *)0x1F8000E0;
                packet->uv1 = (texture << 16) | face->uv[1] | 0x200000;
                packet->uv2 = face->uv[2];
            }
        }
        face++;
    }

    length = 0x9000000;
    color = *(u32 *)0x1F8000E4 | 0x2C000000;
    count = mesh->quadCount;
    face = mesh->quads;
    while (count != 0) {

        corners = face->corners;
        a = corners & 0xFF;
        b = (corners >> 8) & 0xFF;
        c = (corners >> 16) & 0xFF;
        d = corners >> 24;
        gte_ldsxy3(xy[a], xy[b], xy[c]);
        gte_nclip();
        count--;
        gte_stopz(&opz);
        if (opz > 0) {
            packet = *(PolyFT4_800289A0 **)0x1F800070;
            *(PolyFT4_800289A0 **)0x1F800070 = packet + 1;
            gte_stsxy3_ft3(packet);
            packet->xy3 = xy[d];
            gte_ldsz4(sz[a], sz[b], sz[c], sz[d]);
            gte_avsz4();
            gte_stotz(&otz);
            order = *(u32 **)0x1F80003C + ((u32)otz >> 1);
            if ((u32)order - *(u32 *)0x1F80003C < 0x2000) { /* inside the table */
                packet->tag = length | *order;
                *order = (u32)packet & mask;
                packet->color = color;
                packet->uv0 = (texture & 0xFFFF0000) | face->uv[0] | *(u32 *)0x1F8000E0;
                packet->uv1 = (texture << 16) | face->uv[1] | 0x200000;
                packet->uv2 = face->uv[2];
                packet->uv3 = face->uv[3];
            }
        }
        face++;
    }
}

/* Draws the visible big actors and actors, with Actor_model_draw in stage 0x17 (Game_work[0x50]) and Actor_model_draw_unclipped
 * otherwise, and records how long each pool took. */
void Actor_draw_all(void)
{
    typedef struct { u8 b[0x5A4]; } A_80028DE0;
    typedef struct { u8 b[0x3C0]; } B_80028DE0;
    extern s32 Screen_freeze_flag;
    extern A_80028DE0 Big_actor_pool[];
    extern B_80028DE0 Actor_pool[];
    extern u8 Game_work[];
    extern s32 Draw_time_pass_start;
    extern s32 Draw_time_big_actors;
    extern s32 Draw_time_actors;
    extern s32 VSync();
    extern void Actor_model_draw();
    extern void Actor_model_draw_unclipped();
    s32 i;
    u8 *actor;

    if (Screen_freeze_flag != 0) {
        return;
    }
    Draw_time_pass_start = VSync(1);
    i = 4;
    do {
        i -= 1;
        actor = Big_actor_pool[i].b;
        if ((s8)Game_work[0x50] == 0x17) {
            if (*(s8 *)actor & actor[6] & 2) {
                Actor_model_draw(actor);
            }
        } else {
            if (*(s8 *)actor & actor[6] & 2) {
                Actor_model_draw_unclipped(actor);
            }
        }
    } while (i);
    Draw_time_big_actors = (VSync(1) - *(s32 *)(MEM_DRAW_TIMES + 0x18)) & 0xFFFF;
    *(s32 *)(MEM_DRAW_TIMES + 0x18) = VSync(1);
    i = 16;
    do {
        i -= 1;
        actor = Actor_pool[i].b;
        if ((s8)Game_work[0x50] == 0x17) {
            if (*(s8 *)actor & actor[6] & 2) {
                Actor_model_draw(actor);
            }
        } else {
            if (*(s8 *)actor & actor[6] & 2) {
                Actor_model_draw_unclipped(actor);
            }
        }
    } while (i);
    Draw_time_actors = (VSync(1) - Draw_time_pass_start) & 0xFFFF;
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
#ifndef gte_ldrgb
#define gte_ldrgb(c) __asm__ volatile("lwc2 $6, 0(%0)" : : "r"(c))
#endif
#ifndef gte_dpcs
#define gte_dpcs() __asm__ volatile("nop\nnop\n.word 0x4A780010")
#endif
#ifndef gte_stdp
#define gte_stdp(p) __asm__ volatile("swc2 $8, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_stsxy
#define gte_stsxy(p) __asm__ volatile("swc2 $14, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_strgb
#define gte_strgb(c) __asm__ volatile("swc2 $22, 0(%0)" : : "r"(c) : "memory")
#endif

typedef struct { s16 x, y, z, color; } SVec_80028F90;
typedef struct { s32 x, y, z, pad; } Vec_80028F90;
typedef struct { s16 m[3][3]; u8 pad12[0xE]; } Matrix_80028F90;
typedef struct { u8 bytes[0x14]; } Mesh_80028F90;
typedef struct {
    u8 pad0[0x70];
    u8 *detail[3]; /* near, middle and far model, each with a header of 0x14 bytes */
} Model_80028F90;
typedef struct {
    u8 mesh;
    s8 count;  /* number of parts, in the first entry only */
    u8 pad2;
    s8 shown;  /* the part is left out when negative */
} Part_80028F90;
typedef struct {
    u8 flags;
    u8 kind;
    u8 pad2[4];
    u8 drawn;                /* 0x06, the top bit is set when the object is drawn */
    u8 pad7[0xD];
    SVec_80028F90 center;    /* 0x14 */
    u8 pad1C[0x6C];
    Model_80028F90 *model;   /* 0x88 */
    u8 pad8C[0x6C];
    Part_80028F90 parts[1];  /* 0xF8 */
    u8 padFC[0x62];
    s16 color;               /* 0x15E, 5 bits for each colour; 0: each part has its own */
    u8 pad160[0x20];
    SVec_80028F90 offsets[13]; /* 0x180, where each part sits */
    Matrix_80028F90 joints[1]; /* 0x1E8, how each part is turned */
    u8 pad208[0x38];
    Matrix_80028F90 joints2[1]; /* 0x240, the same for big actors (class 0x40) */
} Object_80028F90;
typedef struct { u32 clut; } Scratch_80028F90;

#define COLOR_80028F90(c) \
    ((((c) & 0x1F) << 3) | (((c) & 0x3E0) << 6) | (((c) & 0x7C00) << 9) | (((c) & 0x8000) << 10))

/* The same as Actor_model_draw, but draws the parts with Actor_mesh_draw_unclipped and leaves out the gte_lddp before each
 * part's own colour. */
void Actor_model_draw_unclipped(Object_80028F90 *object) {
    extern u8 Draw_depth_shade_tbl[];
    void Actor_mesh_draw_unclipped();
    Vec_80028F90 move;
    SVec_80028F90 unused; /* only fills the frame */
    SVec_80028F90 screen;
    s32 depth; /* later the number of parts */
    s32 i;
    s32 color;
    s32 partColor;

    gte_SetRotMatrix(0x1F800008);
    gte_SetTransVector(0x1F800030);
    gte_ldv0(&object->center);
    gte_rtps();
    gte_stdp(0x1F8000EC);
    gte_stsxy(&screen);
    gte_stszotz(&depth);
    object->drawn &= 0x7F;
    if (!(object->flags & 0x40) || depth >= *(u16 *)0x1F800006) {
        if (depth > *(u16 *)0x1F800006 || depth < (0x30 >> *(u8 *)0x1F800074)) {
            return;
        }
        if ((u16)(screen.x + 0x160) > 0x400 || (u16)(screen.y + 0x88) > 0x400) {
            return;
        }
    }
    object->drawn |= 0x80;
    ((Scratch_80028F90 *)0x1F8000E0)->clut = Draw_depth_shade_tbl[(depth / 0x80) & 0x1F] << 16;
    if (depth > 0x708) {
        *(u8 **)0x1F8000E8 = object->model->detail[2] + 0x14;
    } else if (depth > 0x2BC) {
        if (*(u8 *)0x1F800078 & 8) {
            *(u8 **)0x1F8000E8 = object->model->detail[2] + 0x14;
        } else {
            *(u8 **)0x1F8000E8 = object->model->detail[1] + 0x14;
        }
    } else {
        *(u8 **)0x1F8000E8 = object->model->detail[0] + 0x14;
    }
    depth = object->parts[0].count;
    color = object->color;
    *(u32 *)0x1F8000E4 = COLOR_80028F90(color);
    gte_ldrgb(0x1F8000E4);
    gte_dpcs();
    gte_strgb(0x1F8000E4);
    for (i = 0; i < depth; i++) {
        if (object->parts[i].shown >= 0) {
            if ((object->kind & 0xE0) == 0x40) {
                gte_SetRotMatrix(0x1F800008);
                gte_ldclmv(&object->joints2[i].m[0][0]);
                gte_rtir();
                gte_stclmv(0x1F8000C0);
                gte_ldclmv(&object->joints2[i].m[0][1]);
                gte_rtir();
                gte_stclmv(0x1F8000C2);
                gte_ldclmv(&object->joints2[i].m[0][2]);
                gte_rtir();
                gte_stclmv(0x1F8000C4);
            } else {
                gte_SetRotMatrix(0x1F800008);
                gte_ldclmv(&object->joints[i].m[0][0]);
                gte_rtir();
                gte_stclmv(0x1F8000C0);
                gte_ldclmv(&object->joints[i].m[0][1]);
                gte_rtir();
                gte_stclmv(0x1F8000C2);
                gte_ldclmv(&object->joints[i].m[0][2]);
                gte_rtir();
                gte_stclmv(0x1F8000C4);
            }
            gte_SetRotMatrix(0x1F800008);
            gte_ldv0(&object->offsets[i]);
            gte_rtv0();
            gte_stlvnl(&move);
            *(s32 *)0x1F8000D4 = *(s32 *)0x1F80001C + move.x;
            *(s32 *)0x1F8000D8 = *(s32 *)0x1F800020 + move.y;
            *(s32 *)0x1F8000DC = *(s32 *)0x1F800024 + move.z;
            gte_SetRotMatrix(0x1F8000C0);
            gte_SetTransMatrix(0x1F8000C0);
            if (color == 0) {
                partColor = object->offsets[i].color;
                *(u32 *)0x1F8000E4 = COLOR_80028F90(partColor);
                gte_ldrgb(0x1F8000E4);
                gte_dpcs();
                gte_strgb(0x1F8000E4);
            }
            Actor_mesh_draw_unclipped(*(Mesh_80028F90 **)0x1F8000E8 + object->parts[i].mesh);
        }
    }
}
#undef COLOR_80028F90

/* The PS1 geometry unit, written as the SDK's inline macros do. */
#ifndef gte_ldv3c
#define gte_ldv3c(v)                                                           \
    __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)\n"                        \
                     "lwc2 $2, 8(%0)\nlwc2 $3, 12(%0)\n"                       \
                     "lwc2 $4, 16(%0)\nlwc2 $5, 20(%0)"                        \
                     : : "r"(v))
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
#ifndef gte_stsxy3c
#define gte_stsxy3c(p)                                                         \
    __asm__ volatile("swc2 $12, 0(%0)\nswc2 $13, 4(%0)\nswc2 $14, 8(%0)"       \
                     : : "r"(p) : "memory")
#endif
#ifndef gte_stsz3c
#define gte_stsz3c(p)                                                          \
    __asm__ volatile("swc2 $17, 0(%0)\nswc2 $18, 4(%0)\nswc2 $19, 8(%0)"       \
                     : : "r"(p) : "memory")
#endif
#ifndef gte_ldsxy3
#define gte_ldsxy3(a, b, c)                                                    \
    __asm__ volatile("mtc2 %0, $12\nmtc2 %2, $14\nmtc2 %1, $13"                \
                     : : "r"(a), "r"(b), "r"(c))
#endif
#ifndef gte_ldsz3
#define gte_ldsz3(a, b, c)                                                     \
    __asm__ volatile("mtc2 %0, $17\nmtc2 %1, $18\nmtc2 %2, $19"                \
                     : : "r"(a), "r"(b), "r"(c))
#endif
#ifndef gte_ldsz4
#define gte_ldsz4(a, b, c, d)                                                  \
    __asm__ volatile("mtc2 %0, $16\nmtc2 %1, $17\nmtc2 %2, $18\nmtc2 %3, $19"  \
                     : : "r"(a), "r"(b), "r"(c), "r"(d))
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

typedef struct { s16 x, y, z, pad; } SVec_80029608;
typedef struct {
    u32 tag, color;
    u32 xy0, uv0;
    u32 xy1, uv1;
    u32 xy2, uv2;
} PolyFT3_80029608;
typedef struct {
    u32 tag, color;
    u32 xy0, uv0;
    u32 xy1, uv1;
    u32 xy2, uv2;
    u32 xy3, uv3;
} PolyFT4_80029608;
typedef struct {
    u16 uv[4];   /* texture coordinates of each corner */
    u32 corners; /* vertex numbers, a byte each */
} Face_80029608;
typedef struct {
    u8 triangleCount;
    u8 quadCount;
    u8 vertexCount;
    u8 pad3;
    Face_80029608 *triangles;
    Face_80029608 *quads;
    u32 texture; /* clut in the high half, page in the low half */
    SVec_80029608 *vertices;
} Mesh_80029608;

/* The same as Actor_mesh_draw without the check that the depth lies inside the ordering table. */
void Actor_mesh_draw_unclipped(Mesh_80029608 *mesh) {
    s32 depths[4];
    s32 opz;
    s32 otz;
    u32 mask = 0xFFFFFF;
    u32 *xy = (u32 *)0x1F800100;  /* projected corner of each vertex */
    u16 *sz = (u16 *)0x1F800300;  /* its depth */
    u32 i;
    u32 vertexCount;
    u32 count;
    u32 texture;
    SVec_80029608 *vertices;
    Face_80029608 *face;
    u32 corners;
    u32 a, b, c, d;
    u32 length;
    u32 color;
    u32 *order;

    vertexCount = mesh->vertexCount;
    texture = mesh->texture;
    vertices = mesh->vertices;
    for (i = 0; i < vertexCount; i += 3) {
        gte_ldv3c(&vertices[i]);
        gte_rtpt();
        gte_stsxy3c(&xy[i]);
        gte_stsz3c(depths);
        sz[i] = depths[0];
        sz[i + 1] = depths[1];
        sz[i + 2] = depths[2];
    }

    length = 0x7000000;
    color = *(u32 *)0x1F8000E4 | 0x24000000;
    count = mesh->triangleCount;
    face = mesh->triangles;
    while (count != 0) {
        PolyFT3_80029608 *packet;

        corners = face->corners;
        a = corners & 0xFF;
        b = (corners >> 8) & 0xFF;
        c = (corners >> 16) & 0xFF;
        gte_ldsxy3(xy[a], xy[b], xy[c]);
        gte_nclip();
        count--;
        gte_stopz(&opz);
        if (opz > 0) {
            packet = *(PolyFT3_80029608 **)0x1F800070;
            *(PolyFT3_80029608 **)0x1F800070 = packet + 1;
            gte_stsxy3_ft3(packet);
            gte_ldsz3(sz[a], sz[b], sz[c]);
            gte_avsz3();
            gte_stotz(&otz);
            order = *(u32 **)0x1F80003C + ((u32)otz >> 1);
            packet->tag = length | *order;
            *order = (u32)packet & mask;
            packet->color = color;
            packet->uv0 = (texture & 0xFFFF0000) | face->uv[0] | *(u32 *)0x1F8000E0;
            packet->uv1 = (texture << 16) | face->uv[1] | 0x200000;
            packet->uv2 = face->uv[2];
        }
        face++;
    }

    length = 0x9000000;
    color = *(u32 *)0x1F8000E4 | 0x2C000000;
    count = mesh->quadCount;
    face = mesh->quads;
    while (count != 0) {
        PolyFT4_80029608 *packet;

        corners = face->corners;
        a = corners & 0xFF;
        b = (corners >> 8) & 0xFF;
        c = (corners >> 16) & 0xFF;
        d = corners >> 24;
        gte_ldsxy3(xy[a], xy[b], xy[c]);
        gte_nclip();
        count--;
        gte_stopz(&opz);
        if (opz > 0) {
            packet = *(PolyFT4_80029608 **)0x1F800070;
            *(PolyFT4_80029608 **)0x1F800070 = packet + 1;
            gte_stsxy3_ft3(packet);
            packet->xy3 = xy[d];
            gte_ldsz4(sz[a], sz[b], sz[c], sz[d]);
            gte_avsz4();
            gte_stotz(&otz);
            order = *(u32 **)0x1F80003C + ((u32)otz >> 1);
            packet->tag = length | *order;
            *order = (u32)packet & mask;
            packet->color = color;
            packet->uv0 = (texture & 0xFFFF0000) | face->uv[0] | *(u32 *)0x1F8000E0;
            packet->uv1 = (texture << 16) | face->uv[1] | 0x200000;
            packet->uv2 = face->uv[2];
            packet->uv3 = face->uv[3];
        }
        face++;
    }
}

/* Calls the draw routine of every visible player shot and shot: flag bits 2..4 pick it from Obj_draw_tbl (7 entries). */
void Shot_draw_all(void)
{
    typedef struct { s8 flags; u8 pad01[5]; u8 mask; u8 pad07[0x81]; u8 body[0x84]; } Object_80029A38;
    extern void (*Obj_draw_tbl[])();
    extern Object_80029A38 Pl_shot_pool[];
    extern Object_80029A38 Shot_pool[];
    u32 i;
    Object_80029A38 *obj;
    s32 flags;

    for (i = 0; i < 0x10; i++) {
        obj = &Pl_shot_pool[i];
        flags = obj->flags;
        if (flags & obj->mask & 2) {
            Obj_draw_tbl[(flags & 0x1C) >> 2](obj->body, flags);
        }
    }
    for (i = 0; i < 0x20; i++) {
        obj = &Shot_pool[i];
        flags = obj->flags;
        if (flags & obj->mask & 2) {
            Obj_draw_tbl[(flags & 0x1C) >> 2](obj->body, flags);
        }
    }
}

/* Calls the draw routine of every visible effect, picked from Obj_draw_tbl (7 entries) by flag bits 2..4. */
void Effect_draw_all(void)
{
    typedef struct { s8 flags; u8 pad01[5]; u8 mask; u8 pad07[0xD]; u8 body[0x34]; } Effect_80029B10;
    extern void (*Obj_draw_tbl[])();
    extern Effect_80029B10 Effect_pool[];
    u32 i;
    Effect_80029B10 *effect;
    s32 flags;

    for (i = 0; i < 0x40; i++) {
        effect = &Effect_pool[i];
        flags = effect->flags;
        if (flags & effect->mask & 2) {
            Obj_draw_tbl[(flags & 0x1C) >> 2](effect->body, flags);
        }
    }
}

/* Calls the draw routine of every visible small object, picked from Obj_draw_tbl (7 entries) by flag bits 2..4. */
void Small_object_draw_all(void)
{
    typedef struct { s8 flags; u8 pad01[5]; u8 mask; u8 pad07[0xD]; u8 body[0x3C]; } Effect_80029B94;
    extern void (*Obj_draw_tbl[])();
    extern Effect_80029B94 Small_obj_pool[];
    u32 i;
    Effect_80029B94 *effect;
    s32 flags;

    for (i = 0; i < 0x20; i++) {
        effect = &Small_obj_pool[i];
        flags = effect->flags;
        if (flags & effect->mask & 2) {
            Obj_draw_tbl[(flags & 0x1C) >> 2](effect->body, flags);
        }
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
#ifndef gte_ldrgb
#define gte_ldrgb(c) __asm__ volatile("lwc2 $6, 0(%0)" : : "r"(c))
#endif
#ifndef gte_rt
#define gte_rt() __asm__ volatile("nop\nnop\n.word 0x4A480012")
#endif
#ifndef gte_rtpt
#define gte_rtpt() __asm__ volatile("nop\nnop\n.word 0x4A280030")
#endif
#ifndef gte_dpcs
#define gte_dpcs() __asm__ volatile("nop\nnop\n.word 0x4A780010")
#endif
#ifndef gte_stlvnl
#define gte_stlvnl(v)                                                          \
    __asm__ volatile("swc2 $25, 0(%0)\nswc2 $26, 4(%0)\nswc2 $27, 8(%0)"       \
                     : : "r"(v) : "memory")
#endif
#ifndef gte_strgb
#define gte_strgb(c) __asm__ volatile("swc2 $22, 0(%0)" : : "r"(c) : "memory")
#endif
#ifndef gte_stsxy0
#define gte_stsxy0(p) __asm__ volatile("swc2 $12, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_stsxy1
#define gte_stsxy1(p) __asm__ volatile("swc2 $13, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_stsxy3c
#define gte_stsxy3c(p)                                                         \
    __asm__ volatile("swc2 $12, 0(%0)\nswc2 $13, 4(%0)\nswc2 $14, 8(%0)"       \
                     : : "r"(p) : "memory")
#endif

typedef struct { s16 x, y, z, pad; } SVec_80029C18;
typedef struct { s32 x, y, z, pad; } Vec_80029C18;
typedef struct { s16 x, y; } Screen_80029C18;
typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } Matrix_80029C18;
typedef struct {
    u32 tag, color;
    u32 xy0, uv0;
    u32 xy1, uv1;
    u32 xy2, uv2;
    u32 xy3, uv3;
} Packet_80029C18;
typedef struct {
    u32 texture;  /* clut in the high half, page in the low half */
    u32 color;
    s16 x, y, z;
    u16 uv;       /* top left corner of the 32 by 32 picture */
    u16 size;     /* half the width */
    u16 angle;    /* in 64ths of a turn */
} Sprite_80029C18;

/* Draws a square picture that always faces the camera, turned by its angle when flag 0x20 is set. Unless flag 8
 * is set the colour is shaded by distance (the palette shift computed for it is then overwritten).
 * Entries 0 and 2 of the draw table Obj_draw_tbl. */
void Sprite_draw(Sprite_80029C18 *sprite, s32 flags) {
    extern s16 Sin64_tbl[];
    extern s16 Cos64_tbl[];
    extern u8 Draw_depth_shade_tbl[];
    Matrix_80029C18 unit;
    Vec_80029C18 move;
    SVec_80029C18 corner[3]; /* the first also holds the scaled position */
    Screen_80029C18 xy[3];
    u32 color;
    s32 size;
    u32 *order;
    u32 uv;
    Packet_80029C18 *packet;

    if (*(u8 *)0x1F800074 == 0) {
        gte_SetRotMatrix(0x1F800008);
        gte_SetTransVector(0x1F800030);
        gte_ldv0(&sprite->x);
        gte_rt();
        gte_stlvnl(&move);
        if ((*(u16 *)0x1F800006 << 2) < move.z || move.z < 0xC0) {
            return;
        }
        size = sprite->size;
    } else {
        gte_SetRotMatrix(0x1F800008);
        gte_SetTransVector(0x1F800030);
        gte_ldv0(&sprite->x);
        gte_rt();
        gte_stlvnl(&move);
        if ((*(u16 *)0x1F800006 << 2) < move.z || move.z < (0xC0 >> *(u8 *)0x1F800074)) {
            return;
        }
        gte_SetTransMatrix(0x1F800008);
        corner[0].x = sprite->x << *(u8 *)0x1F800074;
        corner[0].y = sprite->y << *(u8 *)0x1F800074;
        corner[0].z = sprite->z << *(u8 *)0x1F800074;
        gte_ldv0(&corner[0]);
        gte_rt();
        gte_stlvnl(&move);
        if (move.z < 0) {
            return;
        }
        size = sprite->size << *(u8 *)0x1F800074;
    }
    *(s32 *)&unit.m[0][0] = 0x1000;
    *(s32 *)&unit.m[0][2] = 0;
    *(s32 *)&unit.m[1][1] = 0x1000;
    *(s32 *)&unit.m[2][0] = 0;
    *(s32 *)&unit.m[2][2] = 0x1000;
    unit.t[0] = 0;
    unit.t[1] = 0;
    unit.t[2] = 0;
    gte_SetRotMatrix(&unit);
    gte_SetTransMatrix(&unit);
    packet = (*(Packet_80029C18 **)0x1F800070)++;
    if (flags & 0x20) {
        s32 c = (u32)(Sin64_tbl[sprite->angle & 0x3F] * size) >> 12;
        s32 s = (u32)(Cos64_tbl[sprite->angle & 0x3F] * size) >> 12;

        corner[0].x = move.x - s + c;
        corner[0].y = move.y - s - c;
        corner[1].x = move.x + s + c;
        corner[1].y = move.y - s + c;
    } else {
        corner[0].x = move.x - size;
        corner[0].y = move.y - size;
        corner[1].x = move.x + size;
        corner[1].y = move.y - size;
    }
    corner[2].x = move.x;
    corner[2].y = move.y;
    corner[0].z = corner[1].z = corner[2].z = move.z;
    gte_ldv3c(&corner[0]);
    gte_rtpt();
    order = *(u32 **)0x1F80003C + (move.z >> 3);
    uv = sprite->uv;
    if (flags & 8) {
        packet->tag = *order | 0x9000000;
        *order = (u32)packet & 0xFFFFFF;
        packet->color = sprite->color | 0x2C000000;
        packet->uv0 = uv | (sprite->texture & 0xFFFF0000);
    } else {
        *(u32 *)0x1F8000E0 = Draw_depth_shade_tbl[(move.z / 0x200) & 0x1F] << 16;
        gte_ldrgb(&sprite->color);
        gte_dpcs();
        packet->tag = *order | 0x9000000;
        *order = (u32)packet & 0xFFFFFF;
        gte_strgb(&color);
        packet->color = color;
        packet->uv0 = uv | (sprite->texture & 0xFFFF0000) | *(u32 *)0x1F8000E0;
    }
    packet->uv0 = (sprite->texture & 0xFFFF0000) | (uv & 0xFFFF);
    packet->uv1 = (sprite->texture << 16) | ((uv & 0xFFFF) + 0x1F);
    packet->uv2 = (uv & 0xFFFF) + 0x1F00;
    packet->uv3 = (uv & 0xFFFF) + 0x1F1F;
    gte_stsxy3c(&xy[0]);
    gte_stsxy0(&packet->xy0);
    gte_stsxy1(&packet->xy1);
    packet->xy2 = ((xy[2].y * 2 - xy[1].y) << 16) | (u16)(xy[2].x * 2 - xy[1].x);
    packet->xy3 = ((xy[2].y * 2 - xy[0].y) << 16) | (u16)(xy[2].x * 2 - xy[0].x);
}

