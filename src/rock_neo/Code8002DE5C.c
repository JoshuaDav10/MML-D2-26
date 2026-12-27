#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/*<batch*/
/* Draws, last slot first, each record with draw bit 2 set in two arrays of 0x560-byte records:
   4 at 0x800C3580 and 16 at 0x8009F108. Those are the bases of the big actor and actor pools,
   but the record size is neither pool's, and no caller has been found: likely left over. */
void func_8002DE5C(void) {
    typedef struct {
        u8 flags;
        u8 pad1[0x55F];
    } Object_8002DE5C;
    void func_8002DEEC();
    s32 i;
    Object_8002DE5C *object;

    i = 4;
    object = (Object_8002DE5C *)0x800C4B00;
    do {
        object--;
        i--;
        if (object->flags & 2) {
            func_8002DEEC(object);
        }
    } while (i != 0);
    i = 0x10;
    object = (Object_8002DE5C *)0x800A4708;
    do {
        object--;
        i--;
        if (object->flags & 2) {
            func_8002DEEC(object);
        }
    } while (i != 0);
}
/*batch>*/

/*<batch*/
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
#ifndef gte_ldrgb
#define gte_ldrgb(c) __asm__ volatile("lwc2 $6, 0(%0)" : : "r"(c))
#endif
#ifndef gte_dpcs
#define gte_dpcs() __asm__ volatile("nop\nnop\n.word 0x4A780010")
#endif
#ifndef gte_strgb
#define gte_strgb(c) __asm__ volatile("swc2 $22, 0(%0)" : : "r"(c) : "memory")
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
#ifndef gte_stdp
#define gte_stdp(p) __asm__ volatile("swc2 $8, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_lddp
#define gte_lddp(value) __asm__ volatile("mtc2 %0, $8" : : "r"(value))
#endif
#ifndef gte_stszotz
#define gte_stszotz(p)                                                         \
    __asm__ volatile("mfc2 $12, $19\nnop\nsra $12, $12, 2\nsw $12, 0(%0)"      \
                     : : "r"(p) : "$12", "memory")
#endif

typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } Matrix_8002DEEC;
typedef struct { s16 x, y, z, pad; } SVec_8002DEEC;
typedef struct { s32 x, y, z, pad; } Vec_8002DEEC;
typedef struct { u8 model; u8 pad1[2]; s8 bone; } Part_8002DEEC;
typedef struct { u8 pad0[0x70]; s32 near, middle, far; } Models_8002DEEC;
typedef struct {
    u8 pad0[0xC];
    SVec_8002DEEC pos;
    u8 pad14[0x6C];
    Models_8002DEEC *models;
    u8 pad84[0xB4];
    Matrix_8002DEEC joints[24];
    SVec_8002DEEC offsets[24]; /* the fourth halfword is the colour of the part */
    Part_8002DEEC parts[25];
    s16 pad55C;
    s16 color; /* one colour for all the parts, or 0 */
} Body_8002DEEC;

/* A 15-bit colour as a primitive's colour word. Bit 15 becomes the half-transparent bit. */
#define COLOR_8002DEEC(c) ((((c) & 0x1F) << 3) | (((c) & 0x3E0) << 6) | (((c) & 0x7C00) << 9) | (((c) & 0x8000) << 10))
/* Draws a body part by part, using the near, middle or far model set by its depth; nothing is
   drawn when it is out of range or off screen. A part with a negative bone is skipped. The body
   has one colour, or when that is 0 each part has its own. */
void func_8002DEEC(Body_8002DEEC *body) {
    void func_8002E3D0();
    Vec_8002DEEC move;
    s32 unused[2];
    SVec_8002DEEC screen;
    s32 depth; /* later the number of parts */
    s32 i;
    s32 color;
    s32 own;

    gte_SetRotMatrix(0x1F800008);
    gte_SetTransVector(0x1F800030);
    gte_ldv0(&body->pos);
    gte_rtps();
    gte_stdp(0x1F8000EC);
    gte_stsxy(&screen);
    gte_stszotz(&depth);
    if (depth > *(u16 *)0x1F800006 || depth < 0x30 >> *(u8 *)0x1F800074
        || (u16)(screen.x + 0x160) > 0x400 || (u16)(screen.y + 0x88) > 0x400) {
        return;
    }
    *(u32 *)0x1F8000E0 = ((u8 *)0x800C0DC0)[(depth / 128) & 0x1F] << 16;
    if (depth > 0x708) {
        *(s32 *)0x1F8000E8 = body->models->far + 0x14;
    } else if (depth > 0x2BC) {
        *(s32 *)0x1F8000E8 = body->models->middle + 0x14;
    } else {
        *(s32 *)0x1F8000E8 = body->models->near + 0x14;
    }
    color = body->color;
    depth = ((s8 *)body)[0x4F9];
    *(u32 *)0x1F8000E4 = COLOR_8002DEEC(color);
    gte_ldrgb(0x1F8000E4);
    gte_dpcs();
    gte_strgb(0x1F8000E4);
    for (i = 0; i < depth; i++) {
        if (body->parts[i].bone < 0) {
            continue;
        }
        gte_SetRotMatrix(0x1F800008);
        gte_ldclmv(&body->joints[i].m[0][0]);
        gte_rtir();
        gte_stclmv(0x1F8000C0);
        gte_ldclmv(&body->joints[i].m[0][1]);
        gte_rtir();
        gte_stclmv(0x1F8000C2);
        gte_ldclmv(&body->joints[i].m[0][2]);
        gte_rtir();
        gte_stclmv(0x1F8000C4);
        gte_SetRotMatrix(0x1F800008);
        gte_ldv0(&body->offsets[i]);
        gte_rtv0();
        gte_stlvnl(&move);
        *(s32 *)0x1F8000D4 = *(s32 *)0x1F80001C + move.x;
        *(s32 *)0x1F8000D8 = *(s32 *)0x1F800020 + move.y;
        *(s32 *)0x1F8000DC = *(s32 *)0x1F800024 + move.z;
        gte_SetRotMatrix(0x1F8000C0);
        gte_SetTransMatrix(0x1F8000C0);
        if (color == 0) {
            own = body->offsets[i].pad;
            *(u32 *)0x1F8000E4 = COLOR_8002DEEC(own);
            gte_lddp(0x1F8000EC); /* loads the address itself, not the depth cue kept there */
            gte_ldrgb(0x1F8000E4);
            gte_dpcs();
            gte_strgb(0x1F8000E4);
        }
        func_8002E3D0(body->parts[i].model * 0x14 + *(s32 *)0x1F8000E8);
    }
}
#undef COLOR_8002DEEC
/*batch>*/

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8002DE5C", func_8002E3D0);
/* Clears every object pool and its live and pending bit words, and writes each slot's id byte
   (pool class plus slot number). It also clears the records at 0x800BBA90 and the memory at
   0x8015BC00. The two players are cleared only when asked for. */
void Obj_pools_clear(s32 clearPlayers) {
    typedef struct { u8 state, id, pad02[0x22]; } Slot24_8002E7A8;
    typedef struct { u8 state, id, pad02[0x46]; } Slot48_8002E7A8;
    typedef struct { u8 state, id, pad02[0x4E]; } Slot50_8002E7A8;
    typedef struct { u8 state, id, pad02[0x10A]; } Slot10C_8002E7A8;
    typedef struct { u8 state, id, pad02[0x3BE]; } Slot3C0_8002E7A8;
    typedef struct { u8 state, id, pad02[0x5A2]; } Slot5A4_8002E7A8;
    typedef struct { u8 state, id, pad02[0x5F2]; } Slot5F4_8002E7A8;
    extern Slot5F4_8002E7A8 Player_work[];
    extern Slot10C_8002E7A8 Pl_shot_pool[];
    extern Slot3C0_8002E7A8 Actor_pool[];
    extern Slot5A4_8002E7A8 Big_actor_pool[];
    extern Slot10C_8002E7A8 Shot_pool[];
    extern Slot48_8002E7A8 Effect_pool[];
    extern Slot24_8002E7A8 Eve_work_pool[];
    extern Slot50_8002E7A8 Small_obj_pool[];
    extern u8 Bg_layers[];
    void func_800177CC();
    extern s32 Pl_shot_live_bits, Pl_shot_free_bits, Actor_live_bits, Actor_free_bits, Big_actor_live_bits, Big_actor_free_bits;
    extern s32 Shot_live_bits, Shot_free_bits, Effect_live_bits, Effect_live_bits_second, Effect_free_bits, Effect_free_bits_second;
    extern s32 Eve_work_live_bits, Eve_work_free_bits, Small_obj_live_bits, Small_obj_free_bits;
    s32 pool;
    u32 i;

    if (clearPlayers != 0) {
        pool = 0;
        func_800177CC(Player_work, (u8 *)Player_work + 0xBE4);
        for (i = 0; i < 2; i++) {
            Player_work[i].id = pool | i;
        }
    }

    pool = 0x10;
    func_800177CC(Pl_shot_pool, (u8 *)Pl_shot_pool + 0x10BC);
    Pl_shot_live_bits = 0;
    Pl_shot_free_bits = 0;
    for (i = 0; i < 0x10; i++) {
        Pl_shot_pool[i].id = pool | i;
    }

    pool = 0x20;
    func_800177CC(Actor_pool, (u8 *)Actor_pool + 0x3BFC);
    Actor_live_bits = 0;
    Actor_free_bits = 0;
    for (i = 0; i < 0x10; i++) {
        Actor_pool[i].id = pool | i;
    }

    pool = 0x40;
    func_800177CC(Big_actor_pool, (u8 *)Big_actor_pool + 0x168C);
    Big_actor_live_bits = 0;
    Big_actor_free_bits = 0;
    for (i = 0; i < 0x4; i++) {
        Big_actor_pool[i].id = pool | i;
    }

    pool = 0x60;
    func_800177CC(Shot_pool, (u8 *)Shot_pool + 0x217C);
    Shot_live_bits = 0;
    Shot_free_bits = 0;
    for (i = 0; i < 0x20; i++) {
        Shot_pool[i].id = pool | i;
    }

    pool = 0x80;
    func_800177CC(Effect_pool, (u8 *)Effect_pool + 0x11FC);
    Effect_live_bits = 0;
    Effect_live_bits_second = 0;
    Effect_free_bits = 0;
    Effect_free_bits_second = 0;
    for (i = 0; i < 0x40; i++) {
        Effect_pool[i].id = pool | i;
    }

    pool = 0xC0;
    func_800177CC(Eve_work_pool, (u8 *)Eve_work_pool + 0x23C);
    Eve_work_live_bits = 0;
    Eve_work_free_bits = 0;
    for (i = 0; i < 0x10; i++) {
        Eve_work_pool[i].id = pool | i;
    }

    pool = 0xE0;
    func_800177CC(Small_obj_pool, (u8 *)Small_obj_pool + 0x9FC);
    Small_obj_live_bits = 0;
    Small_obj_free_bits = 0;
    for (i = 0; i < 0x20; i++) {
        Small_obj_pool[i].id = pool | i;
    }

    func_800177CC(Bg_layers, Bg_layers + 0x264);
    func_800177CC(0x8015BC00, 0x8015BFFC);
}

/* Creates the objects of a placement list: records of 0x14 bytes, ended by a state byte of -1.
   The record's kind byte is the pool class; players are set up only when withPlayers is set.
   A shot (0x60) with id 0x11 is made only while the mission flag is on for this area. A record
   whose pool is full is skipped. */
void Obj_list_create(void *list, s32 withPlayers) {
    typedef struct { s16 x, y, z, w; } Vec_8002EA50;
    typedef struct {
        s8 state;
        u8 kind;
        union { u16 half; u8 bytes[2]; } id;
        u16 flags;
        u8 pad06;
        u8 angle;
        s32 script;
        Vec_8002EA50 pos;
    } Record_8002EA50;
    typedef struct {
        u8 state;
        u8 slot;
        u16 id;
        u16 flags;
        u8 pad06[2];
        s32 x08;
        s32 script;
        s32 pad10;
        Vec_8002EA50 pos;
        s32 fixed[3];
        s32 pad28;
        Vec_8002EA50 from;
        s32 fixedFrom[3];
        u8 pad40[0x14];
        Vec_8002EA50 rot;
        Vec_8002EA50 turn;
        u8 pad64[0x590];
    } Object_8002EA50;
    typedef struct {
        u8 state;
        u8 slot;
        u16 id;
        u16 flags;
        u8 pad06[6];
        s32 script;
        s32 pad10;
        Vec_8002EA50 pos;
        s16 at[4];
        u8 pad24[0x14];
        Vec_8002EA50 from;
    } Small_8002EA50;
    extern Object_8002EA50 Player_work2;
    extern s32 Player_live_bits;
    typedef struct {
        s32 on : 8;
        s32 area : 16;
        s32 rest : 8;
    } Mission_8002EA50;
    typedef struct {
        u8 pad00[0x50];
        s16 area;
        u8 pad52[0x26];
        Mission_8002EA50 mission;
        u8 pad7C[0x40];
    } Game_8002EA50;
    extern Game_8002EA50 Game_work;
    void *Actor_alloc();
    void *Big_actor_alloc();
    void *Shot_alloc();
    void *Effect_alloc();
    void *Eve_work_alloc();
    void *Small_obj_alloc();
    Object_8002EA50 *object;
    Small_8002EA50 *small;
    Object_8002EA50 *player;
    Mission_8002EA50 *mission;

#define record ((Record_8002EA50 *)list)
#define PLACE_8002EA50(o) \
    (o)->state = record->state; \
    (o)->id = record->id.half; \
    (o)->flags = record->flags
#define MOVE_8002EA50(o) \
    (o)->fixed[0] = (o)->fixedFrom[0] = record->pos.x << 16; \
    (o)->fixed[1] = (o)->fixedFrom[1] = record->pos.y << 16; \
    (o)->fixed[2] = (o)->fixedFrom[2] = record->pos.z << 16; \
    (o)->from = record->pos; \
    (o)->pos = (o)->from; \
    (o)->rot.x = (o)->turn.x = 0; \
    (o)->rot.y = (o)->turn.y = record->angle * 0x10; \
    (o)->rot.z = (o)->turn.z = 0

    for (; record->state != -1; list = record + 1) {
        switch (record->kind) {
        case 0:
            if (withPlayers) {
                player = &Player_work2;
                Player_live_bits |= 0x80000000U >> record->id.bytes[1];
                if (record->id.bytes[1] == 0) {
                    player--;
                }
                PLACE_8002EA50(player);
                player->script = record->script;
                player->x08 = 0;
                MOVE_8002EA50(player);
            }
            break;
        case 0x20:
            object = Actor_alloc();
            goto place;
        case 0x40:
            object = Big_actor_alloc();
            goto place;
        case 0x60:
            if (record->id.bytes[0] == 0x11) {
                mission = &Game_work.mission;
                if (mission->on == 0) {
                    break;
                }
                if (mission->area != Game_work.area) {
                    break;
                }
            }
            object = Shot_alloc();
place:
            if (object != NULL) {
                PLACE_8002EA50(object);
                object->script = record->script;
                MOVE_8002EA50(object);
            }
            break;
        case 0x80:
            small = Effect_alloc();
            goto place_small;
        case 0xC0:
            small = Eve_work_alloc();
            if (small != NULL) {
                PLACE_8002EA50(small);
                small->script = record->script;
                small->pos = record->pos;
            }
            break;
        case 0xE0:
            small = Small_obj_alloc();
place_small:
            if (small != NULL) {
                PLACE_8002EA50(small);
                small->script = record->script;
                small->from = record->pos;
                small->at[0] = record->pos.x;
                small->at[1] = record->pos.y;
                small->at[2] = record->pos.z;
            }
            break;
        }
    }
#undef record
#undef PLACE_8002EA50
#undef MOVE_8002EA50
}

/* Applies a command to every live object of the pools picked by the bits of `kinds` (and to the
   records at 0x800BBA90 for bit 0x200). Command bit 0x80 frees them; otherwise the command
   changes their update and draw bits as Obj_flags_change does. */
void Obj_work_flag_change(s32 kinds, s32 command) {
    extern u8 Player_work[], Actor_pool[], Big_actor_pool[], Pl_shot_pool[], Shot_pool[];
    extern u8 Effect_pool[], Eve_work_pool[], Small_obj_pool[], Bg_layers[];
    extern s32 Player_live_bits, Actor_live_bits, Big_actor_live_bits, Pl_shot_live_bits, Shot_live_bits;
    extern s32 Eve_work_live_bits, Small_obj_live_bits;
    extern s32 Effect_live_bits[];
    void Obj_riders_release();
    void Actor_free();
    void Big_actor_free();
    void Pl_shot_free();
    void Shot_free();
    void Effect_free();
    void Small_obj_free();
    void Close_EVE_WORK();
    u8 *object;
    u8 *slot;
    u8 *part;
    s32 flags;
    s32 i;
    s32 j;

    if (kinds & 1) { /* players */
        object = Player_work;
        flags = Player_live_bits;
        for (i = 0; i < 2; i++, object += 0x5F4) {
            if ((flags << i) < 0) {
                if (command & 0x80) {
                    Player_live_bits &= ~(0x80000000U >> i);
                    object[0] = 0;
                } else {
                    Obj_flags_change(object, command);
                }
            }
        }
    }
    if (kinds & 0x2) { /* actors */
        object = Actor_pool;
        flags = Actor_live_bits;
        for (i = 0; i < 0x10; i++, object += 0x3c0) {
            if ((flags << i) < 0) {
                if (command & 0x80) {
                    Obj_riders_release(object);
                    Actor_free(object);
                } else {
                    Obj_flags_change(object, command);
                }
            }
        }
    }
    if (kinds & 0x4) { /* big actors */
        object = Big_actor_pool;
        flags = Big_actor_live_bits;
        for (i = 0; i < 4; i++, object += 0x5a4) {
            if ((flags << i) < 0) {
                if (command & 0x80) {
                    Obj_riders_release(object);
                    Big_actor_free(object);
                } else {
                    Obj_flags_change(object, command);
                }
            }
        }
    }
    if (kinds & 0x8) { /* player shots */
        object = Pl_shot_pool;
        flags = Pl_shot_live_bits;
        for (i = 0; i < 0x10; i++, object += 0x10c) {
            if ((flags << i) < 0) {
                if (command & 0x80) {
                    Obj_riders_release(object);
                    Pl_shot_free(object);
                } else {
                    Obj_flags_change(object, command);
                }
            }
        }
    }
    if (kinds & 0x10) { /* shots; also a slot that is not live but has bit 0 or 1 of byte 0 */
        object = Shot_pool;
        flags = Shot_live_bits;
        for (i = 0; i < 0x20; i++, object += 0x10c) {
            if ((flags << i) < 0 || (object[0] & 3)) {
                if (command & 0x80) {
                    Obj_riders_release(object);
                    Shot_free(object);
                } else {
                    Obj_flags_change(object, command);
                }
            }
        }
    }
    if (kinds & 0x20) { /* effects of kind 0x80 and up */
        slot = Effect_pool;
        for (i = 0; i < 2; i++) {
            flags = Effect_live_bits[i];
            for (j = 0; j < 0x20; j++, slot += 0x48) {
                if ((flags << j) < 0 && slot[2] >= 0x80) {
                    if (command & 0x80) {
                        Effect_free(slot);
                    } else {
                        Obj_flags_change(slot, command);
                    }
                }
            }
        }
    }
    if (kinds & 0x40) { /* effects of kind below 0x80 */
        slot = Effect_pool;
        for (i = 0; i < 2; i++) {
            flags = Effect_live_bits[i];
            for (j = 0; j < 0x20; j++, slot += 0x48) {
                if ((flags << j) < 0 && slot[2] < 0x80) {
                    if (command & 0x80) {
                        Effect_free(slot);
                    } else {
                        Obj_flags_change(slot, command);
                    }
                }
            }
        }
    }
    if (kinds & 0x80) { /* event works */
        object = Eve_work_pool;
        flags = Eve_work_live_bits;
        for (i = 0; i < 0x10; i++, object += 0x24) {
            if ((flags << i) < 0) {
                if (command & 0x80) {
                    Close_EVE_WORK(object);
                } else {
                    Obj_flags_change(object, command);
                }
            }
        }
    }
    if (kinds & 0x100) { /* small objects */
        object = Small_obj_pool;
        flags = Small_obj_live_bits;
        for (i = 0; i < 0x20; i++, object += 0x50) {
            if ((flags << i) < 0) {
                if (command & 0x80) {
                    Obj_riders_release(object);
                    Small_obj_free(object);
                } else {
                    Obj_flags_change(object, command);
                }
            }
        }
    }
    if (kinds & 0x200) { /* the eleven background layers (0x38 bytes each); their two bits are in byte 0 */
        part = Bg_layers;
        for (i = 0; i < 0xB; i++, part += 0x38) {
            if (part[0] & 3) {
                if (command & 0x80) {
                    part[0] = 0;
                } else {
                    if (command & 1) {
                        part[0] ^= 1;
                    }
                    if (command & 4) {
                        part[0] ^= 2;
                    }
                    if (command & 2) {
                        part[0] |= 1;
                    }
                    if (command & 8) {
                        part[0] |= 2;
                    }
                }
            }
        }
    }
}

/* Changes an object's two bits at byte 6: bit 0 lets its routine run and bit 1 lets it be drawn
   (each is tested together with the same bit of byte 0). Mask 1 and 4 toggle them; 2 and 8
   set them. */
void Obj_flags_change(u8 *object, s32 mask) {
    if (mask & 1) {
        object[6] ^= 1;
    }
    if (mask & 4) {
        object[6] ^= 2;
    }
    if (mask & 2) {
        object[6] |= 1;
    }
    if (mask & 8) {
        object[6] |= 2;
    }
}

/* Takes the live objects of the chosen pools into a new area: one with flag 0x20 at byte 6 stays
   and is moved by `shift` if one is given; any other is freed. Players are not handled. */
void Obj_area_carry(s32 kinds, void *shift) {
    extern u8 Actor_pool[], Big_actor_pool[], Pl_shot_pool[], Shot_pool[];
    extern u8 Effect_pool[], Eve_work_pool[], Small_obj_pool[];
    extern s32 Actor_live_bits, Big_actor_live_bits, Pl_shot_live_bits, Shot_live_bits, Eve_work_live_bits, Small_obj_live_bits;
    extern s32 Effect_live_bits[];
    void Obj_shift();
    void Obj_shift_small();
    void Eve_work_shift();
    void Actor_free();
    void Big_actor_free();
    void Pl_shot_free();
    void Shot_free();
    void Effect_free();
    void Small_obj_free();
    void Close_EVE_WORK();
    u8 *slot;
    s32 flags;
    s32 i;
    s32 j;

    if (kinds & 0x2) { /* actors */
        u8 *object = Actor_pool;

        flags = Actor_live_bits;
        for (i = 0; i < 0x10; i++, object += 0x3c0) {
            if ((flags << i) < 0) {
                if (object[6] & 0x20) {
                    if (shift != NULL) {
                        Obj_shift(object, shift);
                    }
                } else {
                    Actor_free(object);
                }
            }
        }
    }
    if (kinds & 0x4) { /* big actors */
        u8 *object = Big_actor_pool;

        flags = Big_actor_live_bits;
        for (i = 0; i < 4; i++, object += 0x5a4) {
            if ((flags << i) < 0) {
                if (object[6] & 0x20) {
                    if (shift != NULL) {
                        Obj_shift(object, shift);
                    }
                } else {
                    Big_actor_free(object);
                }
            }
        }
    }
    if (kinds & 0x8) { /* player shots */
        u8 *object = Pl_shot_pool;

        flags = Pl_shot_live_bits;
        for (i = 0; i < 0x10; i++, object += 0x10c) {
            if ((flags << i) < 0) {
                if (object[6] & 0x20) {
                    if (shift != NULL) {
                        Obj_shift(object, shift);
                    }
                } else {
                    Pl_shot_free(object);
                }
            }
        }
    }
    if (kinds & 0x10) { /* shots */
        u8 *object = Shot_pool;

        flags = Shot_live_bits;
        for (i = 0; i < 0x20; i++, object += 0x10c) {
            if ((flags << i) < 0) {
                if (object[6] & 0x20) {
                    if (shift != NULL) {
                        Obj_shift(object, shift);
                    }
                } else {
                    Shot_free(object);
                }
            }
        }
    }
    if (kinds & 0x20) { /* effects of kind 0x80 and up */
        slot = Effect_pool;
        for (i = 0; i < 2; i++) {
            flags = Effect_live_bits[i];
            for (j = 0; j < 0x20; j++, slot += 0x48) {
                if ((flags << j) < 0 && slot[2] >= 0x80) {
                    if (slot[6] & 0x20) {
                        if (shift != NULL) {
                            Obj_shift_small(slot, shift);
                        }
                    } else {
                        Effect_free(slot);
                    }
                }
            }
        }
    }
    if (kinds & 0x40) { /* effects of kind below 0x80 */
        slot = Effect_pool;
        for (i = 0; i < 2; i++) {
            flags = Effect_live_bits[i];
            for (j = 0; j < 0x20; j++, slot += 0x48) {
                if ((flags << j) < 0 && slot[2] < 0x80) {
                    if (slot[6] & 0x20) {
                        if (shift != NULL) {
                            Obj_shift_small(slot, shift);
                        }
                    } else {
                        Effect_free(slot);
                    }
                }
            }
        }
    }
    if (kinds & 0x80) { /* event works */
        u8 *object = Eve_work_pool;

        flags = Eve_work_live_bits;
        for (i = 0; i < 0x10; i++, object += 0x24) {
            if ((flags << i) < 0) {
                if (object[6] & 0x20) {
                    if (shift != NULL) {
                        Eve_work_shift(object, shift);
                    }
                } else {
                    Close_EVE_WORK(object);
                }
            }
        }
    }
    if (kinds & 0x100) { /* small objects */
        u8 *object = Small_obj_pool;

        flags = Small_obj_live_bits;
        for (i = 0; i < 0x20; i++, object += 0x50) {
            if ((flags << i) < 0) {
                if (object[6] & 0x20) {
                    if (shift != NULL) {
                        Obj_shift_small(object, shift);
                    }
                } else {
                    Small_obj_free(object);
                }
            }
        }
    }
}

/* Moves an object by the x and z of `shift`: its position, its 16.16 position and the second copy
   of both. Used for actors, big actors, player shots and shots. */
void Obj_shift(void *object, void *shift) {
    M2C_FIELD(object, u16 *, 0x14) = (u16) (M2C_FIELD(object, u16 *, 0x14) + M2C_FIELD(shift, u16 *, 0));
    M2C_FIELD(object, u16 *, 0x18) = (u16) (M2C_FIELD(object, u16 *, 0x18) + M2C_FIELD(shift, u16 *, 4));
    M2C_FIELD(object, s32 *, 0x1C) = (s32) (M2C_FIELD(object, s32 *, 0x1C) + ((s16) M2C_FIELD(shift, u16 *, 0) << 0x10));
    M2C_FIELD(object, s32 *, 0x24) = (s32) (M2C_FIELD(object, s32 *, 0x24) + ((s16) M2C_FIELD(shift, u16 *, 4) << 0x10));
    M2C_FIELD(object, u16 *, 0x2C) = (u16) (M2C_FIELD(object, u16 *, 0x2C) + M2C_FIELD(shift, u16 *, 0));
    M2C_FIELD(object, u16 *, 0x30) = (u16) (M2C_FIELD(object, u16 *, 0x30) + M2C_FIELD(shift, u16 *, 4));
    M2C_FIELD(object, s32 *, 0x34) = (s32) (M2C_FIELD(object, s32 *, 0x34) + ((s16) M2C_FIELD(shift, u16 *, 0) << 0x10));
    M2C_FIELD(object, s32 *, 0x3C) = (s32) (M2C_FIELD(object, s32 *, 0x3C) + ((s16) M2C_FIELD(shift, u16 *, 4) << 0x10));
}

/* The same move for an effect or small object. With bit 2 of byte 0 set the x and z at 0x38 are
   moved, otherwise the x and z at 0x1C. */
void Obj_shift_small(void *object, void *shift) {
    if (M2C_FIELD(object, u8 *, 0) & 4) {
        M2C_FIELD(object, u16 *, 0x38) = (u16) (M2C_FIELD(object, u16 *, 0x38) + M2C_FIELD(shift, u16 *, 0));
        M2C_FIELD(object, u16 *, 0x3C) = (u16) (M2C_FIELD(object, u16 *, 0x3C) + M2C_FIELD(shift, u16 *, 4));
        return;
    }
    M2C_FIELD(object, u16 *, 0x1C) = (u16) (M2C_FIELD(object, u16 *, 0x1C) + M2C_FIELD(shift, u16 *, 0));
    M2C_FIELD(object, u16 *, 0x20) = (u16) (M2C_FIELD(object, u16 *, 0x20) + M2C_FIELD(shift, u16 *, 4));
}

