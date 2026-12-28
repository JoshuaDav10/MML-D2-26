#include "common.h"
#include "rock_neo/part_kinds.h"

/* Keep these routines in link order. */
/* Copies the texture coordinates of every triangle and quad of one model part (the high half of
   `pair`) onto another part (the low half), adding `add` to both coordinate words. Stages use it
   to change an actor's face; Uv_cell_offset makes `add`. The counts are the target part's. */
void Model_part_uv_copy(s32 model, u32 pair, s32 add) {
    typedef struct {
        u8 pad0[0x14];
        u32 counts;
        s32 *first;
        s32 *second;
    } Part;
    typedef struct { u8 pad0[0x14]; } Stride;
    u32 i, first, second;
    s32 *ft, *ff, *st, *sf;
    Stride *parts = (Stride*)((MODEL_DATA *)model)->parts;
    Part *to = (Part *)((pair & 0xFFFF) * 0x14 + (s32)parts);
    Part *from;
    u32 firstCount, secondCount, fromIndex;

    i = to->counts;
    firstCount = i & 0xFF;
    secondCount = i >> 8;
    fromIndex = pair >> 16;
    first = firstCount * 3;
    second = (secondCount & 0xFF) * 3;
    from = (Part *)(fromIndex * 0x14 + (s32)parts);
    ft = to->first;
    ff = from->first;
    st = to->second;
    sf = from->second;
    for (i = 0; i < first; i += 3) {
        ft[i] = ff[i] + add;
        ft[i + 1] = ff[i + 1] + add;
    }
    for (i = 0; i < second; i += 3) {
        st[i] = sf[i] + add;
        st[i + 1] = sf[i + 1] + add;
    }
}

/* The offset of cell `index` in a sheet of `columns` cells, as two (u, v) texture coordinate
   pairs in one word: u is column * columnStep, v is row * rowStep. The result is what
   Model_part_uv_copy adds to a part's coordinates. */
s32 Uv_cell_offset(u32 index, s32 columnStep, s32 rowStep, u32 columns) {
    u32 row = index / columns;
    s32 column = index - row * columns;
    u32 high = row * rowStep;
    u32 low = column * columnStep;

    return (high << 24) | (low << 16) | (high << 8) | low;
}

/* Takes 0x28 bytes (a textured quad) from the frame's packet buffer, whose next free address is
   kept at 0x1F800070, and queues it for Prim_queue_draw. The caller fills in a sprite: a position,
   a size and flags. Returns 0 once 256 are queued. */
s32 Sprite_queue_alloc(void) {
    extern u32 Prim_queue_count;
    extern s32 Prim_queue[];
    u32 count = Prim_queue_count;
    s32 *heap;
    s32 packet;

    if (count >= 0x100) {
        return 0;
    }
    heap = (s32 *)0x1F800070;
    packet = *heap;
    Prim_queue_count = count + 1;
    Prim_queue[count] = packet;
    *heap = packet + 0x28;
    return packet;
}

/* The same as Sprite_queue_alloc with 0x20 bytes, for a line: the caller fills in two ends, their
   colours and a draw mode word. Returns 0 once 256 packets are queued. */
s32 Line_queue_alloc(void) {
    extern u32 Prim_queue_count;
    extern s32 Prim_queue[];
    u32 count = Prim_queue_count;
    s32 *heap;
    s32 packet;

    if (count >= 0x100) {
        return 0;
    }
    heap = (s32 *)0x1F800070;
    packet = *heap;
    Prim_queue_count = count + 1;
    Prim_queue[count] = packet;
    *heap = packet + 0x20;
    return packet;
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
#ifndef gte_stsxy
#define gte_stsxy(p) __asm__ volatile("swc2 $14, 0(%0)" : : "r"(p) : "memory")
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
#ifndef gte_stsxy0
#define gte_stsxy0(p) __asm__ volatile("swc2 $12, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_stsxy1
#define gte_stsxy1(p) __asm__ volatile("swc2 $13, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_strgb
#define gte_strgb(c) __asm__ volatile("swc2 $22, 0(%0)" : : "r"(c) : "memory")
#endif
#ifndef gte_stsz3c
#define gte_stsz3c(p)                                                          \
    __asm__ volatile("swc2 $17, 0(%0)\nswc2 $18, 4(%0)\nswc2 $19, 8(%0)"       \
                     : : "r"(p) : "memory")
#endif

typedef struct { s16 x, y, z, pad; } SVec_8002D50C;
typedef struct { s32 x, y, z, pad; } Vec_8002D50C;
/* Until it is drawn, a sprite keeps its place in xy0 and xy1, its size in xy2 and its flags in xy3.
   A line keeps one end in xy0 and xy1 and the other in tag and the upper half of xy1. */
typedef struct { u32 tag, color, xy0, uv0, xy1, uv1, xy2, uv2, xy3, uv3; } Packet_8002D50C;

/* Draws the queue of Sprite_queue_alloc and Line_queue_alloc and empties it, once a frame. Each sprite
   becomes a square facing the camera and each line is projected; those in range are linked into
   the ordering table. Unless sprite flag 8 is set, a sprite is shaded by its depth. */
void Prim_queue_draw(void) {
    extern u32 Prim_queue_count;
    extern Packet_8002D50C *Prim_queue[];
    extern u8 Draw_depth_shade_tbl[];
    Vec_8002D50C pos; /* for a line, the depths of its ends */
    SVec_8002D50C corner[3];
    SVec_8002D50C screen[2];
    u32 color;
    s32 *identity = (s32 *)0x1F800100;
    u32 count = Prim_queue_count;
    u32 i;
    Packet_8002D50C *packet;
    u32 *order;
    s32 size;
    u8 kind; /* 1 for a sprite, 2 for a line */

    identity[0] = 0x1000;
    identity[1] = 0;
    identity[2] = 0x1000;
    identity[3] = 0;
    identity[4] = 0x1000;
    identity[5] = 0;
    identity[6] = 0;
    identity[7] = 0;
    Prim_queue_count = 0;
    gte_SetRotMatrix(0x1F800008);
    gte_SetTransMatrix(0x1F800008);
    for (i = 0; i < count; i++) {
        packet = Prim_queue[i];
        kind = ((u8 *)packet)[7] >> 5;
        if (kind == 1) {
            *(u32 *)&corner[0].x = packet->xy0;
            *(u32 *)&corner[0].z = packet->xy1;
            gte_ldv0(&corner[0]);
            gte_rt();
            gte_stlvnl(&pos);
            if (pos.z > *(u16 *)0x1F800006 * 4 || pos.z < 0xC0) {
                continue;
            }
            gte_rtps();
            gte_stsxy(&screen[0]);
            if ((u16)(screen[0].x + 0x160) > 0x400 || (u16)(screen[0].y + 0x88) > 0x400) {
                continue;
            }
            gte_SetRotMatrix(identity);
            gte_SetTransMatrix(identity);
            size = packet->xy2;
            corner[0].x = pos.x - size;
            corner[0].y = pos.y - size;
            corner[1].x = pos.x + size;
            corner[1].y = pos.y + size;
            corner[2].x = pos.x;
            corner[2].y = pos.y;
            corner[0].z = corner[1].z = corner[2].z = pos.z;
            gte_ldv3c(&corner[0]);
            gte_rtpt();
            order = *(u32 **)0x1F80003C + (pos.z >> 3);
            if (packet->xy3 & 8) {
                packet->tag = *order | 0x9000000;
                *order = (u32)packet & 0xFFFFFF;
            } else {
                *(u32 *)0x1F8000E0 = Draw_depth_shade_tbl[(pos.z / 512) & 0x1F] << 16;
                gte_ldrgb(&packet->color);
                gte_dpcs();
                packet->tag = *order | 0x9000000;
                *order = (u32)packet & 0xFFFFFF;
                gte_strgb(&color);
                packet->color = color;
                packet->uv0 |= *(u32 *)0x1F8000E0;
            }
            gte_stsxy0(&packet->xy0);
            gte_stsxy0(&screen[0]);
            gte_stsxy1(&packet->xy3);
            gte_stsxy1(&screen[1]);
            packet->xy1 = (screen[0].y << 16) | (u16)screen[1].x;
            packet->xy2 = (screen[1].y << 16) | (u16)screen[0].x;
            gte_SetRotMatrix(0x1F800008);
            gte_SetTransMatrix(0x1F800008);
        } else {
            *(u32 *)&corner[0].x = packet->xy0;
            *(u32 *)&corner[0].z = packet->xy1;
            *(u32 *)&corner[1].x = *(u32 *)packet;
            corner[1].z = corner[0].pad;
            gte_ldv3c(&corner[0]);
            gte_rtpt();
            packet->uv1 = ((u32)packet & 0xFFFFFF) | 0x2000000;
            packet->uv2 = 0;
            gte_stsz3c(&pos);
            if (pos.x > *(u16 *)0x1F800006 * 4 || pos.x < 0xC0) {
                continue;
            }
            order = *(u32 **)0x1F80003C + ((pos.x + pos.y) >> 4);
            packet->tag = *order | 0x4000000;
            *order = (u32)&packet->uv1 & 0xFFFFFF;
            gte_stsxy0(&packet->xy0);
            gte_stsxy1(&packet->xy1);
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
#ifndef gte_ldv0
#define gte_ldv0(v) __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)" : : "r"(v))
#endif
#ifndef gte_rtps
#define gte_rtps() __asm__ volatile("nop\nnop\n.word 0x4A180001")
#endif
#ifndef gte_stsxy
#define gte_stsxy(p) __asm__ volatile("swc2 $14, 0(%0)" : : "r"(p) : "memory")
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
#ifndef gte_stsxy0
#define gte_stsxy0(p) __asm__ volatile("swc2 $12, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_stsxy1
#define gte_stsxy1(p) __asm__ volatile("swc2 $13, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_strgb
#define gte_strgb(c) __asm__ volatile("swc2 $22, 0(%0)" : : "r"(c) : "memory")
#endif

typedef struct { s16 x, y, z, pad; } SVec_8002D9A0;
typedef struct { s32 x, y, z, pad; } Vec_8002D9A0;
/* Until it is drawn, a sprite keeps its place in xy0 and xy1, its size in xy2 and its flags in xy3. */
typedef struct { u32 tag, color, xy0, uv0, xy1, uv1, xy2, uv2, xy3, uv3; } Packet_8002D9A0;

/* Like Prim_queue_draw for a queue that holds sprites only, without the screen edge test.
   No caller has been found in the C. */
void Sprite_queue_draw(void) {
    extern u32 Prim_queue_count;
    extern Packet_8002D9A0 *Prim_queue[];
    extern u8 Map_far_limit_alt_tbl[];
    extern u8 Draw_depth_shade_tbl[];
    Vec_8002D9A0 pos;
    SVec_8002D9A0 corner[3];
    SVec_8002D9A0 screen[2];
    u32 color;
    u32 count = Prim_queue_count;
    u32 i;
    Packet_8002D9A0 *packet;
    u32 *order;
    s32 size;

    Prim_queue_count = 0;
    for (i = 0; i < count; i++) {
        gte_SetRotMatrix(0x1F800008);
        gte_SetTransMatrix(0x1F800008);
        *(u32 *)&corner[0].x = Prim_queue[i]->xy0;
        *(u32 *)&corner[0].z = Prim_queue[i]->xy1;
        gte_ldv0(&corner[0]);
        gte_rt();
        gte_stlvnl(&pos);
        if (pos.z > *(u16 *)0x1F800006 * 4 || pos.z < 0xC0) {
            continue;
        }
        gte_SetRotMatrix(Map_far_limit_alt_tbl + 0x50);
        gte_SetTransMatrix(Map_far_limit_alt_tbl + 0x50);
        packet = Prim_queue[i];
        size = packet->xy2;
        corner[2].x = pos.x;
        corner[2].y = pos.y;
        corner[0].z = corner[1].z = corner[2].z = pos.z;
        corner[0].x = pos.x - size;
        corner[0].y = pos.y - size;
        corner[1].x = pos.x + size;
        corner[1].y = pos.y + size;
        gte_ldv3c(&corner[0]);
        gte_rtpt();
        order = *(u32 **)0x1F80003C + (pos.z >> 3);
        if (Prim_queue[i]->xy3 & 8) {
            packet->tag = *order | 0x9000000;
            *order = (u32)packet & 0xFFFFFF;
        } else {
            *(u32 *)0x1F8000E0 = Draw_depth_shade_tbl[(pos.z / 512) & 0x1F] << 16;
            gte_ldrgb(&Prim_queue[i]->color);
            gte_dpcs();
            packet->tag = *order | 0x9000000;
            *order = (u32)packet & 0xFFFFFF;
            gte_strgb(&color);
            packet->color = color;
            packet->uv0 |= *(u32 *)0x1F8000E0;
        }
        gte_stsxy0(&packet->xy0);
        gte_stsxy0(&screen[0]);
        gte_stsxy1(&packet->xy3);
        gte_stsxy1(&screen[1]);
        packet->xy1 = (screen[0].y << 16) | (u16)screen[1].x;
        packet->xy2 = (screen[1].y << 16) | (u16)screen[0].x;
    }
}

typedef struct {
    u32 header;
    u32 time;
    u32 first;
    u32 second;
} Frame_8002DC84;

/* Reads entry `index` of quad list `slot` of a model (the list pointers start at model + 0x18).
   It returns the list's header word and three values of the entry: `first`, the table of 8-byte
   texture coordinate records; `second`, the table of 16-byte faces; `time`, the number of quads.
   Light_bake_faces reads the last two that way; no caller seen uses them. Callers edit the table
   at `first` with Quad_uv_get and Quad_uv_set to animate a texture. */
Frame_8002DC84 Model_quads_get(s32 model, s32 slot, s32 index) {
    u32 *table = (u32 *)((MODEL_DATA *)(slot * 4 + model))->face_lists[0];
    Frame_8002DC84 frame;
    u32 word = *table;

    table = table + (word & 0xFF) + (index * 2 + 1);
    frame.header = word;
    frame.first = (table[0] & 0xFFFFFF) | 0x80000000;
    word = table[1];
    frame.time = word >> 24;
    frame.second = (word & 0xFFFFFF) | 0x80000000;
    return frame;
}

typedef struct {
    u8 bytes[8];
} Record_8002DD1C;

/* Reads eight-byte record `index` of a table. Stages use it for the four (u, v) texture
   coordinate pairs of one quad, found through Model_quads_get; Quad_uv_set writes them back. */
Record_8002DD1C Quad_uv_get(s32 *table, s32 index) {
    Record_8002DD1C record;

    ((s32 *)record.bytes)[0] = table[index * 2];
    ((s32 *)record.bytes)[1] = table[index * 2 + 1];
    return record;
}

