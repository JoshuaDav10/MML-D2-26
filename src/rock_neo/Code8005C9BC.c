#include "common.h"

/* Keep these routines in link order. */
/* Draws the life gauge, its face icon and the life units of the player. */
void func_8005C9BC(void *arg) {
    typedef struct {
        u8 pad0[8];
        s8 frame;
        s8 timer;
        u8 padA[2];
        u8 talking;
        u8 state;
        u8 placed;
        u8 padF[5];
        s16 x;
        s16 y;
    } Gauge_8005C9BC;
    typedef struct {
        u8 pad0[0x14];
    } Sprite_8005C9BC;
    typedef struct {
        u16 size;
        u8 pad2[0x62];
    } Size_8005C9BC;
    typedef struct {
        u8 pad0[0x6E];
        s16 life;
        u8 pad70[0x40];
        s16 amount;
    } Player_8005C9BC;
    extern s32 D_80098B18;
    extern u8 D_80098020[];
    extern u8 D_8009802C[];
    extern u8 D_8008D7C8[];
    extern Player_8005C9BC Player_work;
    extern Sprite_8005C9BC D_8008D37C[][5];
    extern Size_8005C9BC D_8008D398[];
    extern Sprite_8005C9BC D_8008D3CC[][5];
    extern Sprite_8005C9BC D_8008D570[];
    extern Sprite_8005C9BC D_8008D5E8[];
    extern Sprite_8005C9BC D_8008D5FC[];
    void func_8005D298(void *arg, s32 x, s32 y, u16 size);
    Gauge_8005C9BC *gauge = arg;
    s32 x;
    s32 y;
    s32 face;
    s32 fill;
    s32 life;
    s32 units;
    s32 rest;
    u32 i;
    u8 state;

    D_80098B18 |= 1;
    if (gauge->placed) {
        x = gauge->x;
        y = gauge->y;
    } else {
        x = 8;
        y = 0x88;
    }
    if (++gauge->frame >= 12) {
        gauge->frame = 0;
    }
    if (gauge->talking) {
        func_8005D298(&D_8008D570[D_80098020[gauge->frame]], x, y, 0);
    }
    if (gauge->talking == 1) {
        gauge->talking = 0;
    }
    switch (gauge->state) {
    case 0:
        face = 0;
        break;
    case 1:
        face = 4;
        break;
    case 2:
        face = D_8008D7C8[gauge->timer];
        if (--gauge->timer == 0) {
            gauge->state = 1;
        }
        break;
    case 3:
        face = D_8009802C[gauge->timer];
        if (--gauge->timer == 0) {
            gauge->state = 0;
        }
        break;
    default:
        face = 0;
        break;
    }
    fill = (Player_work.amount >> 4) * 5 - 10;
    func_8005D298(&D_8008D37C[face][0], (s16)x, (s16)(y - fill), 0);
    func_8005D298(&D_8008D37C[face][2], (s16)x, (s16)y, 0);
    func_8005D298(&D_8008D37C[face][1], (s16)x, (s16)(y - fill), D_8008D398[face].size | (fill << 8));
    func_8005D298(&D_8008D37C[face][3], (s16)x, (s16)y, 0);
    life = Player_work.life;
    units = life >> 4;
    if (life > 0) {
        rest = life - units * 16;
        for (i = 0; i < units; i++) {
            func_8005D298(D_8008D5E8, (s16)x, (s16)(y - i * 5), 0);
        }
        if (rest != 0) {
            func_8005D298(D_8008D5FC, x, (s16)(y - units * 5), 0);
        }
    }
    func_8005D298(D_8008D3CC[face], x, (s16)(y - fill), ((fill + 0x10) << 8) | 0x10);
}

/* Draws the energy gauge of the weapon the player has selected. */
void func_8005CCF4(void *arg) {
    typedef struct {
        u8 pad0[0xD];
        u8 shaken;
        u8 placed;
        u8 padF[5];
        s16 x;
        s16 y;
        u8 pad18[2];
        s16 shakeY;
    } Gauge_8005CCF4;
    typedef struct {
        u8 pad0[0x14];
    } Sprite_8005CCF4;
    typedef struct {
        u8 shift;
        u8 pad1[11];
    } Weapon_8005CCF4;
    typedef struct {
        s16 unk0;
        s16 cost;
        u8 pad4[4];
    } Level_8005CCF4;
    extern s32 D_80098B18;
    extern s32 Player_work;
    extern Weapon_8005CCF4 D_80089A8C[];
    extern Level_8005CCF4 *Weapon_level_tbl[];
    extern Sprite_8005CCF4 D_8008D610[];
    extern Sprite_8005CCF4 D_8008D624[];
    extern Sprite_8005CCF4 D_8008D638[];
    extern u16 D_8008D640[];
    extern Sprite_8005CCF4 D_8008D660[];
    extern u16 D_8008D668[];
    extern Sprite_8005CCF4 D_8008D674[];
    void func_8005D298(void *arg, s32 x, s32 y, u16 size);
    Gauge_8005CCF4 *gauge = arg;
    u8 *player = (u8 *)&Player_work;
    s32 x;
    s32 y;
    s32 shake;
    s32 weapon;
    s32 cost;
    u8 *slot;
    s32 count;
    s32 shift;
    Level_8005CCF4 **table;
    s32 none; /* 0x7FFF in the table: draw the other sprite, no cost */
    s32 left;
    s32 ammo;
    s32 unused[2]; /* never used: only gives the original's frame size */

    D_80098B18 |= 2;
    if (gauge->placed) {
        x = gauge->x;
        y = gauge->y;
    } else {
        x = 0x118;
        y = 0xBE;
    }
    shake = 0;
    if (gauge->shaken) {
        shake = gauge->shakeY;
    }
    left = (s16)x;
    func_8005D298(D_8008D610, left, (s16)y, 0);
    /* Both arms are the same. The test leaves no instructions and only keeps the two
       constants in registers of their own, ahead of the weapon number. */
    if (left != 0) {
        table = Weapon_level_tbl;
        none = 0x7FFF;
    } else {
        table = Weapon_level_tbl;
        none = 0x7FFF;
    }
    weapon = *(s8 *)(player + 0x170);
    slot = player + weapon * 8;
    cost = table[weapon][*(s8 *)(slot + 0x4F5)].cost;
    shift = D_80089A8C[weapon].shift;
    ammo = *(s16 *)(slot + 0x4FA) - 1;
    count = (ammo + ((1 << shift) >> 16)) << 16 >> shift;
    if (cost == none) {
        func_8005D298(D_8008D674, left, (s16)(y + shake), 0);
    } else {
        /* Equal arms again: the test only keeps table in use up to here, which picks its register. */
        if ((s32)table != cost) {
            cost = cost << 16 >> shift;
        } else {
            cost = cost << 16 >> shift;
        }
        if (count != 0) {
            func_8005D298(&D_8008D638[0], left, (s16)(y + shake - count + 1), D_8008D640[0] | ((count - 1) << 8));
            func_8005D298(&D_8008D638[1], left, (s16)(y + shake - count), 0);
        }
        func_8005D298(D_8008D660, left, (s16)(y + shake - cost), D_8008D668[0] | (cost << 8));
    }
    func_8005D298(D_8008D624, x, (s16)(y + shake - cost), 0);
}

/* Draws one of the right-aligned gauges for a character's amount and capacity. */
void func_8005CEFC(void *arg) {
    typedef struct {
        u8 pad0[0x6E];
        s16 capacity;
        u8 pad70[0x40];
        s16 amount;
    } Owner_8005CEFC;
    typedef struct {
        u8 pad0[0xC];
        u8 style;
        u8 shaken;
        u8 placed;
        u8 padF;
        u32 color;
        s16 x;
        s16 y;
        s16 shakeX;
        s16 shakeY;
        u8 pad1C[4];
        Owner_8005CEFC *owner;
    } Gauge_8005CEFC;
    typedef struct {
        u8 pad0[0x14];
    } Sprite_8005CEFC;
    typedef struct {
        u16 size;
        u8 pad2[0x62];
    } Size_8005CEFC;
    extern s32 D_80098B18;
    extern Sprite_8005CEFC D_8008D688[][5];
    extern Size_8005CEFC D_8008D6BA[];
    extern Size_8005CEFC D_8008D6CE[];
    extern Size_8005CEFC D_8008D6E2[];
    void func_8005D298(void *arg, s32 x, s32 y, u16 size);
    void func_8005D39C(void *arg, s32 x, s32 y, u16 size, u32 color);
    Gauge_8005CEFC *gauge = arg;
    s32 length;
    s32 fill;
    s32 shift;
    s32 step;
    s32 capacity;
    s32 kind;
    s32 x;
    s16 left;
    s32 y;

    D_80098B18 |= 4;
    capacity = gauge->owner->capacity;
    shift = gauge->style >> 4;
    step = (1 << shift) - 1;
    if (capacity > 0) {
        length = (u32)(capacity + step) >> shift;
    } else {
        length = 0;
    }
    fill = gauge->owner->amount >> shift;
    kind = gauge->style & 0xF;
    if (gauge->placed) {
        x = gauge->x;
        y = gauge->y;
    } else {
        x = 0x120;
        y = 0x10;
    }
    if (gauge->shaken) {
        x += gauge->shakeX;
        y += gauge->shakeY;
    }
    func_8005D298(&D_8008D688[kind][0], (s16)x, (s16)y, 0);
    left = x - fill;
    func_8005D298(&D_8008D688[kind][1], left, (s16)y, 0);
    if (length > 0) {
        func_8005D39C(&D_8008D688[kind][3], (s16)(x - length + 1), (s16)y, (D_8008D6CE[kind].size << 8) | length, gauge->color);
        func_8005D39C(&D_8008D688[kind][4], (s16)(x - length), (s16)y, (D_8008D6E2[kind].size << 8) | 1, gauge->color);
    }
    func_8005D298(&D_8008D688[kind][2], left, (s16)y, (D_8008D6BA[kind].size << 8) | fill);
}

/* Draws the horizontal gauge for the current amount and capacity in the game work area. */
void func_8005D0FC(void *arg) {
    typedef struct {
        u8 pad0[0x5C];
        s16 capacity;
        s16 amount;
    } Game_8005D0FC;
    typedef struct {
        u8 pad0[0xC];
        u8 shift;
        u8 shaken;
        u8 placed;
        u8 padF[5];
        s16 x;
        s16 y;
        s16 shakeX;
        s16 shakeY;
    } Gauge_8005D0FC;
    typedef struct {
        u8 pad0[0x14];
    } Sprite_8005D0FC;
    extern s32 D_80098B18;
    extern Game_8005D0FC Game_work;
    extern Sprite_8005D0FC D_8008D750[];
    extern u16 D_8008D782[];
    extern u16 D_8008D796[];
    extern u16 D_8008D7AA[];
    void func_8005D298(void *arg, s32 x, s32 y, u16 size);
    Gauge_8005D0FC *gauge = arg;
    s32 length;
    s32 shift;
    s32 step;
    s32 fill;
    s32 x;
    s32 y;

    D_80098B18 |= 4;
    shift = gauge->shift;
    step = (1 << shift) - 1;
    if (Game_work.capacity > 0) {
        length = (u32)(Game_work.capacity + step) >> shift;
    } else {
        length = 0;
    }
    fill = Game_work.amount >> shift;
    if (gauge->placed) {
        x = gauge->x;
        y = gauge->y;
    } else {
        x = 0;
        y = 0x18;
    }
    if (gauge->shaken) {
        x += gauge->shakeX;
        y += gauge->shakeY;
    }
    func_8005D298(&D_8008D750[0], (s16)x, (s16)y, 0);
    func_8005D298(&D_8008D750[1], (s16)(x + fill), (s16)y, 0);
    if (length > 0) {
        func_8005D298(&D_8008D750[3], (s16)(x - 1), (s16)y, (D_8008D796[0] << 8) | length);
        func_8005D298(&D_8008D750[4], (s16)(x + length - 1), (s16)y, (D_8008D7AA[0] << 8) | 1);
    }
    func_8005D298(&D_8008D750[2], (s16)x, (s16)y, (D_8008D782[0] << 8) | fill);
}

/* Builds a textured quad from a sprite record at (x, y), optionally resized, and links it into the ordering table. */
void func_8005D298(void *arg, s32 x, s32 y, u16 size)
{
    typedef struct { u32 addr : 24; u32 len : 8; } Tag_8005D298;
    typedef struct { u32 color; s16 x, y, w, h; u8 u, v; u16 clut; s16 pad10; u16 tpage; } Sprite_8005D298;
    typedef struct {
        u32 tag; u32 color;
        s16 x0, y0; u8 u0, v0; u16 clut;
        s16 x1, y1; u8 u1, v1; u16 tpage;
        s16 x2, y2; u8 u2, v2; u16 pad1;
        s16 x3, y3; u8 u3, v3; u16 pad2;
    } Prim_8005D298;
    extern u8 *Draw_buf_now;
    Sprite_8005D298 *sprite = arg;
    s32 offX = sprite->x;
    s32 offY = sprite->y;
    s32 width = sprite->w;
    s32 height = sprite->h;
    s32 w;
    s32 h;
    s32 left;
    s32 right;
    s32 top;
    s32 bottom;
    u8 u;
    u8 v;
    Prim_8005D298 *prim;

    if (size != 0) {
        w = size & 0xFF;
        h = size >> 8;
    } else {
        w = width;
        h = height;
    }
    u = sprite->u;
    prim = *(Prim_8005D298 **)0x1F800070;
    v = sprite->v;
    *(u8 **)0x1F800070 = (u8 *)prim + 0x28;
    prim->tag = 0x09000000;
    prim->color = sprite->color;
    *(u32 *)&prim->u0 = *(u32 *)&sprite->u;
    prim->tpage = sprite->tpage;
    left = x + offX;
    right = left + w;
    top = y + offY;
    bottom = top + h;
    prim->x0 = left;
    prim->y0 = top;
    prim->x1 = right;
    prim->y1 = top;
    prim->x2 = left;
    prim->y2 = bottom;
    prim->x3 = right;
    prim->y3 = bottom;
    prim->u1 = u + width;
    prim->v1 = v;
    prim->u2 = u;
    prim->v2 = v + height;
    prim->u3 = u + width;
    prim->v3 = v + height;
    ((Tag_8005D298 *)prim)->addr = ((Tag_8005D298 *)(Draw_buf_now + 0x78))->addr;
    ((Tag_8005D298 *)(Draw_buf_now + 0x78))->addr = (u32)prim;
}

/* Builds a textured quad from a sprite record at (x, y), optionally resized, with a given colour, and links it into the ordering table. */
void func_8005D39C(void *arg, s32 x, s32 y, u16 size, u32 color)
{
    typedef struct { u32 addr : 24; u32 len : 8; } Tag_8005D39C;
    typedef struct { u32 color; s16 x, y, w, h; u8 u, v; u16 clut; s16 pad10; u16 tpage; } Sprite_8005D39C;
    typedef struct {
        u32 tag; u32 color;
        s16 x0, y0; u8 u0, v0; u16 clut;
        s16 x1, y1; u8 u1, v1; u16 tpage;
        s16 x2, y2; u8 u2, v2; u16 pad1;
        s16 x3, y3; u8 u3, v3; u16 pad2;
    } Prim_8005D39C;
    extern u8 *Draw_buf_now;
    Sprite_8005D39C *sprite = arg;
    s32 offX = sprite->x;
    s32 offY = sprite->y;
    s32 width = sprite->w;
    s32 height = sprite->h;
    s32 w;
    s32 h;
    s32 left;
    s32 right;
    s32 top;
    s32 bottom;
    u8 u;
    u8 v;
    Prim_8005D39C *prim;

    if (size != 0) {
        w = size & 0xFF;
        h = size >> 8;
    } else {
        w = width;
        h = height;
    }
    u = sprite->u;
    prim = *(Prim_8005D39C **)0x1F800070;
    v = sprite->v;
    *(u8 **)0x1F800070 = (u8 *)prim + 0x28;
    prim->tag = 0x09000000;
    prim->color = (color & 0xFFFFFF) | 0x2C000000;
    *(u32 *)&prim->u0 = *(u32 *)&sprite->u;
    prim->tpage = sprite->tpage;
    left = x + offX;
    right = left + w;
    top = y + offY;
    bottom = top + h;
    prim->x0 = left;
    prim->y0 = top;
    prim->x1 = right;
    prim->y1 = top;
    prim->x2 = left;
    prim->y2 = bottom;
    prim->x3 = right;
    prim->y3 = bottom;
    prim->u1 = u + width;
    prim->v1 = v;
    prim->u2 = u;
    prim->v2 = v + height;
    prim->u3 = u + width;
    prim->v3 = v + height;
    ((Tag_8005D39C *)prim)->addr = ((Tag_8005D39C *)(Draw_buf_now + 0x78))->addr;
    ((Tag_8005D39C *)(Draw_buf_now + 0x78))->addr = (u32)prim;
}

