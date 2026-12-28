#include "common.h"
#include "rock_neo/part_kinds.h"

/* Keep these routines in link order. */
/* Draws the life gauge of the status display: a frame as tall as the maximum life (player 0xB0),
   one mark for every 16 points of life (0x6E) plus a partial one. The look of the frame follows the life
   shield, panel byte 0xD: 0 shield up, 1 down (the red gauge), 2 going down, 3 coming back. A blinking
   mark is added while panel byte 0xC is set; 1 lasts one frame. */
void Hud_life_draw(void *panel) {
    typedef struct {
        u8 pad0[8];
        s8 frame;
        s8 timer;
        u8 padA[2];
        u8 warn;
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
        s16 lifeMax;
    } Player_8005C9BC;
    extern s32 Hud_drawn_bits;
    extern u8 Hud_life_warn_sprite_tbl[];
    extern u8 Hud_life_frame_return_tbl[];
    extern u8 Hud_life_face_anim_tbl[];
    extern Player_8005C9BC Player_work;
    extern Sprite_8005C9BC Hud_life_frame_tbl[][5];
    extern Size_8005C9BC Hud_life_frame_size_tbl[];
    extern Sprite_8005C9BC Hud_life_top_sprite_tbl[][5];
    extern Sprite_8005C9BC Hud_life_warn_tbl[];
    extern Sprite_8005C9BC Hud_life_mark_sprite[];
    extern Sprite_8005C9BC Hud_life_part_sprite[];
    void Hud_sprite_draw(void *panel, s32 x, s32 y, u16 size);
    Gauge_8005C9BC *gauge = panel;
    s32 x;
    s32 y;
    s32 face;
    s32 fill;
    s32 life;
    s32 units;
    s32 rest;
    u32 i;
    u8 state;

    Hud_drawn_bits |= 1;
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
    if (gauge->warn) {
        Hud_sprite_draw(&Hud_life_warn_tbl[Hud_life_warn_sprite_tbl[gauge->frame]], x, y, 0);
    }
    if (gauge->warn == 1) {
        gauge->warn = 0;
    }
    switch (gauge->state) {
    case 0:
        face = 0;
        break;
    case 1:
        face = 4;
        break;
    case 2:
        face = Hud_life_face_anim_tbl[gauge->timer];
        if (--gauge->timer == 0) {
            gauge->state = 1;
        }
        break;
    case 3:
        face = Hud_life_frame_return_tbl[gauge->timer];
        if (--gauge->timer == 0) {
            gauge->state = 0;
        }
        break;
    default:
        face = 0;
        break;
    }
    fill = (Player_work.lifeMax >> 4) * 5 - 10;
    Hud_sprite_draw(&Hud_life_frame_tbl[face][0], (s16)x, (s16)(y - fill), 0);
    Hud_sprite_draw(&Hud_life_frame_tbl[face][2], (s16)x, (s16)y, 0);
    Hud_sprite_draw(&Hud_life_frame_tbl[face][1], (s16)x, (s16)(y - fill), Hud_life_frame_size_tbl[face].size | (fill << 8));
    Hud_sprite_draw(&Hud_life_frame_tbl[face][3], (s16)x, (s16)y, 0);
    life = Player_work.life;
    units = life >> 4;
    if (life > 0) {
        rest = life - units * 16;
        for (i = 0; i < units; i++) {
            Hud_sprite_draw(Hud_life_mark_sprite, (s16)x, (s16)(y - i * 5), 0);
        }
        if (rest != 0) {
            Hud_sprite_draw(Hud_life_part_sprite, x, (s16)(y - units * 5), 0);
        }
    }
    Hud_sprite_draw(Hud_life_top_sprite_tbl[face], x, (s16)(y - fill), ((fill + 0x10) << 8) | 0x10);
}

/* Draws the ammo gauge of the equipped weapon (player 0x170): the maximum for its ammo level and the
   ammo left, each scaled by the weapon's shift. A maximum of 0x7FFF draws the unlimited picture
   instead. */
void Hud_ammo_draw(void *panel) {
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
        s16 full;
        u8 pad4[4];
    } Level_8005CCF4;
    extern s32 Hud_drawn_bits;
    extern s32 Player_work;
    extern Weapon_8005CCF4 Weapon_ammo_shift_tbl[];
    extern Level_8005CCF4 *Weapon_level_tbl[];
    extern Sprite_8005CCF4 Hud_ammo_base_sprite[];
    extern Sprite_8005CCF4 Hud_ammo_top_sprite[];
    extern Sprite_8005CCF4 Hud_ammo_fill_tbl[];
    extern u16 Hud_ammo_fill_size_tbl[];
    extern Sprite_8005CCF4 Hud_ammo_frame_sprite[];
    extern u16 Hud_ammo_frame_size_tbl[];
    extern Sprite_8005CCF4 Hud_ammo_unlimited_sprite[];
    void Hud_sprite_draw(void *panel, s32 x, s32 y, u16 size);
    Gauge_8005CCF4 *gauge = panel;
    PLAYER_ARMS *player = (u8 *)&Player_work;
    s32 x;
    s32 y;
    s32 shake;
    s32 weapon;
    s32 full;
    PLAYER_WEAPON_ROW *slot;
    s32 filled;
    s32 shift;
    Level_8005CCF4 **table;
    s32 none; /* 0x7FFF in the table: draw the other sprite, no full */
    s32 left;
    s32 ammo;
    s32 unused[2]; /* never used: only gives the original's frame size */

    Hud_drawn_bits |= 2;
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
    Hud_sprite_draw(Hud_ammo_base_sprite, left, (s16)y, 0);
    /* Both arms are the same. The test leaves no instructions and only keeps the two
       constants in registers of their own, ahead of the weapon number. */
    if (left != 0) {
        table = Weapon_level_tbl;
        none = 0x7FFF;
    } else {
        table = Weapon_level_tbl;
        none = 0x7FFF;
    }
    weapon = player->weapon_right_no;
    slot = (u8 *)player + weapon * 8;
    full = table[weapon][slot->bullet_level].full;
    shift = Weapon_ammo_shift_tbl[weapon].shift;
    ammo = (s16)slot->ammo - 1;
    filled = (ammo + ((1 << shift) >> 16)) << 16 >> shift;
    if (full == none) {
        Hud_sprite_draw(Hud_ammo_unlimited_sprite, left, (s16)(y + shake), 0);
    } else {
        /* Equal arms again: the test only keeps table in use up to here, which picks its register. */
        if ((s32)table != full) {
            full = full << 16 >> shift;
        } else {
            full = full << 16 >> shift;
        }
        if (filled != 0) {
            Hud_sprite_draw(&Hud_ammo_fill_tbl[0], left, (s16)(y + shake - filled + 1), Hud_ammo_fill_size_tbl[0] | ((filled - 1) << 8));
            Hud_sprite_draw(&Hud_ammo_fill_tbl[1], left, (s16)(y + shake - filled), 0);
        }
        Hud_sprite_draw(Hud_ammo_frame_sprite, left, (s16)(y + shake - full), Hud_ammo_frame_size_tbl[0] | (full << 8));
    }
    Hud_sprite_draw(Hud_ammo_top_sprite, x, (s16)(y + shake - full), 0);
}

/* Draws a life bar that grows leftward for the panel's owner: the frame is sized by the maximum (owner
   0xB0) and the bar by the life left (0x6E), both scaled by the high four bits of panel byte 0xC.
   The low four bits pick the picture set. */
void Hud_bar_draw(void *panel) {
    typedef struct {
        u8 pad0[0x6E];
        s16 current;
        u8 pad70[0x40];
        s16 max;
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
    extern s32 Hud_drawn_bits;
    extern Sprite_8005CEFC Hud_bar_sprite_tbl[][5];
    extern Size_8005CEFC Hud_bar_frame_size_tbl[];
    extern Size_8005CEFC Hud_bar_fill_size_tbl[];
    extern Size_8005CEFC Hud_bar_end_size_tbl[];
    void Hud_sprite_draw(void *panel, s32 x, s32 y, u16 size);
    void Hud_sprite_color_draw(void *panel, s32 x, s32 y, u16 size, u32 color);
    Gauge_8005CEFC *gauge = panel;
    s32 length;
    s32 fill;
    s32 shift;
    s32 step;
    s32 current;
    s32 kind;
    s32 x;
    s16 left;
    s32 y;

    Hud_drawn_bits |= 4;
    current = gauge->owner->current;
    shift = gauge->style >> 4;
    step = (1 << shift) - 1;
    if (current > 0) {
        length = (u32)(current + step) >> shift;
    } else {
        length = 0;
    }
    fill = gauge->owner->max >> shift;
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
    Hud_sprite_draw(&Hud_bar_sprite_tbl[kind][0], (s16)x, (s16)y, 0);
    left = x - fill;
    Hud_sprite_draw(&Hud_bar_sprite_tbl[kind][1], left, (s16)y, 0);
    if (length > 0) {
        Hud_sprite_color_draw(&Hud_bar_sprite_tbl[kind][3], (s16)(x - length + 1), (s16)y, (Hud_bar_fill_size_tbl[kind].size << 8) | length, gauge->color);
        Hud_sprite_color_draw(&Hud_bar_sprite_tbl[kind][4], (s16)(x - length), (s16)y, (Hud_bar_end_size_tbl[kind].size << 8) | 1, gauge->color);
    }
    Hud_sprite_draw(&Hud_bar_sprite_tbl[kind][2], left, (s16)y, (Hud_bar_frame_size_tbl[kind].size << 8) | fill);
}

/* Draws a bar that grows rightward for the pair in Game_work 0x5C (amount now) and 0x5E (maximum),
   scaled by panel byte 0xC. Stage code fills the pair and turns the bar on with Hud_stage_gauge_on: ST17
   for the life of its boss, ST0B for a life that damage lowers in one of its fights. */
void Hud_stage_gauge_draw(void *panel) {
    typedef struct {
        u8 pad0[0x5C];
        s16 current;
        s16 max;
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
    extern s32 Hud_drawn_bits;
    extern Game_8005D0FC Game_work;
    extern Sprite_8005D0FC Hud_stage_gauge_sprite_tbl[];
    extern u16 Hud_stage_gauge_frame_size_tbl[];
    extern u16 Hud_stage_gauge_fill_size_tbl[];
    extern u16 Hud_stage_gauge_end_size_tbl[];
    void Hud_sprite_draw(void *panel, s32 x, s32 y, u16 size);
    Gauge_8005D0FC *gauge = panel;
    s32 length;
    s32 shift;
    s32 step;
    s32 fill;
    s32 x;
    s32 y;

    Hud_drawn_bits |= 4;
    shift = gauge->shift;
    step = (1 << shift) - 1;
    if (Game_work.current > 0) {
        length = (u32)(Game_work.current + step) >> shift;
    } else {
        length = 0;
    }
    fill = Game_work.max >> shift;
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
    Hud_sprite_draw(&Hud_stage_gauge_sprite_tbl[0], (s16)x, (s16)y, 0);
    Hud_sprite_draw(&Hud_stage_gauge_sprite_tbl[1], (s16)(x + fill), (s16)y, 0);
    if (length > 0) {
        Hud_sprite_draw(&Hud_stage_gauge_sprite_tbl[3], (s16)(x - 1), (s16)y, (Hud_stage_gauge_fill_size_tbl[0] << 8) | length);
        Hud_sprite_draw(&Hud_stage_gauge_sprite_tbl[4], (s16)(x + length - 1), (s16)y, (Hud_stage_gauge_end_size_tbl[0] << 8) | 1);
    }
    Hud_sprite_draw(&Hud_stage_gauge_sprite_tbl[2], (s16)x, (s16)y, (Hud_stage_gauge_frame_size_tbl[0] << 8) | fill);
}

/* Queues one textured rectangle of the status display at (x, y) plus the record's offset. A size that
   is not 0 replaces width (low byte) and height (high byte); the texture area stays the same. */
void Hud_sprite_draw(void *record, s32 x, s32 y, u16 size)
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
    Sprite_8005D298 *sprite = record;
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

/* The same as Hud_sprite_draw but with the given colour instead of the record's. */
void Hud_sprite_color_draw(void *record, s32 x, s32 y, u16 size, u32 color)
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
    Sprite_8005D39C *sprite = record;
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

