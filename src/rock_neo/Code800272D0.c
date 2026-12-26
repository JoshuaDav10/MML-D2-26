#include "common.h"

/* Keep these routines in link order. */
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code800272D0", func_800272D0);
/* Updates both players' collision effects, then runs and times each drawing pass, unless paused. */
void func_80027678(void)
{
    s32 unused[2];
    extern s32 D_80098824;
    extern u8 Player_work[];
    extern u8 Player_work2[];
    extern u8 D_8009BF88[][0x800];
    extern u8 D_8009AE48[][0x800];
    extern s32 D_800D9BE8;
    extern s32 D_800D9BEC;
    extern s32 D_800D9BF0;
    extern s32 D_800D9BF4;
    extern s32 D_800D9BF8;
    extern s32 VSync();
    extern s32 func_80027F78();
    extern void func_8002786C();
    extern void func_80029A38();
    extern void func_80029B10();
    extern void func_80029B94();
    extern void func_8002CB18();
    extern void func_8002D50C();

    if (D_80098824 != 0) {
        return;
    }
    if (*(s8 *)Player_work & Player_work[6] & 2) {
        if (func_80027F78(Player_work, D_8009BF88[*(u8 *)0x1F800000]) != 0) {
            func_8002786C(Player_work, D_8009BF88[*(u8 *)0x1F800000]);
        }
    }
    if (*(s8 *)Player_work2 & Player_work2[6] & 2) {
        if (func_80027F78(Player_work2, D_8009AE48[*(u8 *)0x1F800000]) != 0) {
            func_8002786C(Player_work2, D_8009AE48[*(u8 *)0x1F800000]);
        }
    }
    *(s32 *)0x800D9BE4 = VSync(1);
    func_80029A38();
    D_800D9BF0 = (VSync(1) - *(s32 *)0x800D9BE4) & 0xFFFF;
    *(s32 *)0x800D9BE4 = VSync(1);
    func_80029B10();
    D_800D9BF4 = (VSync(1) - *(s32 *)0x800D9BE4) & 0xFFFF;
    *(s32 *)0x800D9BE4 = VSync(1);
    func_80029B94();
    D_800D9BF8 = (VSync(1) - *(s32 *)0x800D9BE4) & 0xFFFF;
    *(s32 *)0x800D9BE4 = VSync(1);
    func_8002CB18();
    D_800D9BEC = (VSync(1) - *(s32 *)0x800D9BE4) & 0xFFFF;
    *(s32 *)0x800D9BE4 = VSync(1);
    func_8002D50C();
    D_800D9BE8 = (VSync(1) - *(s32 *)0x800D9BE4) & 0xFFFF;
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
/* Places each part of the body on its joint and draws it. */
void func_8002786C(Body_8002786C *body, u32 *order) {
    /* Three tables in a row, reached from the nearest symbols below them. */
    extern Counts_8002786C D_80089888;
    extern Models_8002786C D_800898D0;
    void func_80027BE0();
    void func_80027D94();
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
        count = D_80089888.rows[set][part];
        *(u8 **)0x1F8000E8 = D_800898D0.rows[set][part];
        for (i = 0; i < count; i++) {
            gte_SetRotMatrix(0x1F800008);
            gte_ldclmv(&body->joints[D_800898D0.bones[bone]].m[0][0]);
            gte_rtir();
            gte_stclmv(0x1F8000C0);
            gte_ldclmv(&body->joints[D_800898D0.bones[bone]].m[0][1]);
            gte_rtir();
            gte_stclmv(0x1F8000C2);
            gte_ldclmv(&body->joints[D_800898D0.bones[bone]].m[0][2]);
            gte_rtir();
            gte_stclmv(0x1F8000C4);
            gte_SetRotMatrix(0x1F800008);
            gte_ldv0(&body->offsets[D_800898D0.bones[bone]]);
            gte_rtv0();
            gte_stlvnl(&move);
            *(s32 *)0x1F8000D4 = *(s32 *)0x1F80001C + move.x;
            *(s32 *)0x1F8000D8 = *(s32 *)0x1F800020 + move.y;
            *(s32 *)0x1F8000DC = *(s32 *)0x1F800024 + move.z;
            gte_SetRotMatrix(0x1F8000C0);
            gte_SetTransMatrix(0x1F8000C0);
            func_80027BE0(*(u8 **)0x1F8000E8, order, *(u8 **)0x1F8000E8 + 0xC);
            func_80027D94(*(u8 **)0x1F8000E8, order, *(u8 **)0x1F8000E8 + 0xC);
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

/* Projects every triangle of a mesh and links the ones that face the camera into the ordering table.
 * The first argument holds the mesh at first and then the packet being filled. */
void func_80027BE0(void *arg, u32 *order, SVec_80027BE0 **vertices) {
    extern s32 D_8009834C;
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
            *(u32 *)arg = length | ot[otz - (&D_8009834C)[0x81]];
            ot[otz - (&D_8009834C)[0x81]] = (u32)arg & mask;
            ((PolyFT3_80027BE0 *)arg)->color = color;
        }
        next += 17;
        arg = (u8 *)arg + 0x44;
    }
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code800272D0", func_80027D94);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code800272D0", func_80027F78);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code800272D0", func_8002831C);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code800272D0", func_800289A0);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code800272D0", func_80028DE0);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code800272D0", func_80028F90);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code800272D0", func_80029608);
/* Calls the update handler of every live object in the two object pools. */
void func_80029A38(void)
{
    typedef struct { s8 flags; u8 pad01[5]; u8 mask; u8 pad07[0x81]; u8 body[0x84]; } Object_80029A38;
    extern void (*D_800898D0[])();
    extern Object_80029A38 D_800BFB20[];
    extern Object_80029A38 D_8009CF88[];
    u32 i;
    Object_80029A38 *obj;
    s32 flags;

    for (i = 0; i < 0x10; i++) {
        obj = &D_800BFB20[i];
        flags = obj->flags;
        if (flags & obj->mask & 2) {
            D_800898D0[(flags & 0x1C) >> 2](obj->body, flags);
        }
    }
    for (i = 0; i < 0x20; i++) {
        obj = &D_8009CF88[i];
        flags = obj->flags;
        if (flags & obj->mask & 2) {
            D_800898D0[(flags & 0x1C) >> 2](obj->body, flags);
        }
    }
}

/* Calls the update handler of every live effect in the pool. */
void func_80029B10(void)
{
    typedef struct { s8 flags; u8 pad01[5]; u8 mask; u8 pad07[0xD]; u8 body[0x34]; } Effect_80029B10;
    extern void (*D_800898D0[])();
    extern Effect_80029B10 D_800A3B40[];
    u32 i;
    Effect_80029B10 *effect;
    s32 flags;

    for (i = 0; i < 0x40; i++) {
        effect = &D_800A3B40[i];
        flags = effect->flags;
        if (flags & effect->mask & 2) {
            D_800898D0[(flags & 0x1C) >> 2](effect->body, flags);
        }
    }
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code800272D0", func_80029B94);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code800272D0", func_80029C18);
