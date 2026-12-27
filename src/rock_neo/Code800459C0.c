#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* Debris piece after a player has touched it: a narrow, tall shape that rises and shrinks a little each frame.
   Once it stops rising the next mode starts. */
void func_800459C0(u8 *arg) {
    typedef struct {
        u8 pad0[0x2E]; s16 velY; u8 pad30[4]; u16 accY; u8 pad36[4]; u16 posY; u8 pad3C[2]; u16 scale;
    } Actor_800459C0;
    extern u16 D_80097E64[];
    void RotMatrixY();
    Actor_800459C0 *actor = (Actor_800459C0 *)arg;

    *(s16 *)(arg + 0x1A) = *(s16 *)(arg + 0x1C) = *(s16 *)(arg + 0x1E) = *(s16 *)(arg + 0x22) =
        *(s16 *)(arg + 0x24) = *(s16 *)(arg + 0x26) = 0;
    *(s16 *)(arg + 0x18) = *(s16 *)(arg + 0x28) = (s16)actor->scale >> 1;
    *(s16 *)(arg + 0x20) = actor->scale;
    RotMatrixY(0x180, arg + 0x18);
    actor->velY += actor->accY;
    actor->posY += actor->velY;
    actor->scale -= D_80097E64[arg[0xA]] >> 3;
    if (actor->velY >= 0) {
        arg[8]++;
    }
}

M2C_UNK Sound_call2(M2C_UNK, s32);
M2C_UNK Effect_free(s32);

/* End of a touched debris piece: plays sound 0xCF at it and frees the effect. */
void func_80045A7C(s32 piece) {
    Sound_call2(0xCF, piece + 0x38);
    Effect_free(piece);
}

/* Turns a debris piece: advances the two angles at 0xC and 0xE by a step with a random part and rebuilds its
   matrix at 0x18, scaled by the size at 0x3E. */
void func_80045AB4(u8 *actor) {
    typedef struct { u8 pad[0xC]; u16 c; u16 e; } A_80045AB4;
    typedef struct { s16 vx, vy, vz, pad; } SVec_80045AB4;
    typedef struct { s32 vx, vy, vz, pad; } Vec_80045AB4;
    typedef struct { s16 m[3][3]; s32 t[3]; } Mat_80045AB4;
    void RotMatrix();
    void ScaleMatrix();
    extern int rand();
    SVec_80045AB4 rot;
    Mat_80045AB4 matrix;
    Vec_80045AB4 scale;
    s32 r;
    s32 x, y;

    matrix = *(Mat_80045AB4 *)(actor + 0x18);
    r = rand();
    x = ((A_80045AB4 *)actor)->e + 0x80;
    rot.vx = ((A_80045AB4 *)actor)->e = x + (r & 0x7F);
    y = ((A_80045AB4 *)actor)->c + 0x40;
    rot.vy = ((A_80045AB4 *)actor)->c = y + (r & 0x3F);
    rot.vz = 0;
    RotMatrix(&rot, &matrix);
    scale.vx = scale.vy = scale.vz = *(s16 *)(actor + 0x3E);
    ScaleMatrix(&matrix, &scale);
    *(Mat_80045AB4 *)(actor + 0x18) = matrix;
}

/* Puts the piece in mode 5 (rise and vanish) when either player record is within the piece's reach:
   its radius plus 50 on x and z, and a taller range on y. */
void func_80045BC8(u8 *actor) {
    extern u16 D_80097E70[];
    extern u8 Player_work[];
    extern u8 Player_work2[];
    s32 radius;

    radius = D_80097E70[actor[0xA]];
    if ((u32)(*(s16 *)(Player_work + 0x14) - *(s16 *)(actor + 0x38) + radius + 0x32) <= radius * 2 + 0x64 &&
        (u32)(*(s16 *)(Player_work + 0x18) - *(s16 *)(actor + 0x3C) + radius + 0x32) <= radius * 2 + 0x64 &&
        (u32)(*(s16 *)(Player_work + 0x16) - *(s16 *)(actor + 0x3A) + radius) <= radius * 2 + 0x96) {
        actor[8] = 5;
    }
    if ((u32)(*(s16 *)(Player_work2 + 0x14) - *(s16 *)(actor + 0x38) + radius + 0x32) <= radius * 2 + 0x64 &&
        (u32)(*(s16 *)(Player_work2 + 0x18) - *(s16 *)(actor + 0x3C) + radius + 0x32) <= radius * 2 + 0x64 &&
        (u32)(*(s16 *)(Player_work2 + 0x16) - *(s16 *)(actor + 0x3A) + radius) <= radius * 2 + 0x96) {
        actor[8] = 5;
    }
}

/* Spawns up to 16 debris pieces (effect kind 0x86) at pos, evenly around a circle from a random angle.
   colors holds four chances out of 256 (high byte first) for the first four of five looks; the rest get the
   fifth. type (0..5) picks the row of the size table. */
void func_80045CE8(u8 *pos, u32 count, u32 colors, u32 type) {
    u8 *origin;
    u32 pieces;
    typedef struct { s16 x, y, z, pad; } Vec_80045CE8;
    extern u8 D_8008A2B0[][16];
    extern u16 D_80097E64[];
    extern u16 D_80097E7A[];
    extern s16 D_80097E9C[];
    extern u16 D_80097EA8[];
    extern u8 D_8009A5A0[];
    extern u8 D_8009A5D0[];
    extern u8 D_8009A600[];
    extern u8 D_8009A630[];
    extern u8 D_8009A660[];
    extern u8 *Effect_alloc();
    extern int rand();
    extern int rcos();
    extern int rsin();
    u8 *piece;
    u32 i;
    u32 angle;
    u32 step;
    u32 pick;
    u32 limit;
    u32 r;
    u32 shape;

    origin = pos;
    pieces = count;
    if (pieces >= 0x11) {
        pieces = 0x10;
    }
    if (type >= 6) {
        type = 5;
    }
    step = D_80097E7A[pieces];
    angle = rand() & 0xFFF;
    for (i = 0; i < pieces; i++, angle += step) {
        piece = Effect_alloc();
        if (piece != 0) {
            piece[0] = 5;
            piece[3] = 0;
            piece[2] = 0x86;
            pick = rand() & 0xFF;
            limit = colors >> 24;
            if (pick < limit) {
                *(u8 **)(piece + 0x44) = D_8009A5A0;
                piece[9] = 0;
            } else {
                limit += (u8)(colors >> 16);
                if (pick < limit) {
                    *(u8 **)(piece + 0x44) = D_8009A5D0;
                    piece[9] = 1;
                } else {
                    limit += (u8)(colors >> 8);
                    if (pick < limit) {
                        *(u8 **)(piece + 0x44) = D_8009A600;
                        piece[9] = 2;
                    } else {
                        limit += (u8)colors;
                        if (pick < limit) {
                            *(u8 **)(piece + 0x44) = D_8009A630;
                            piece[9] = 3;
                        } else {
                            piece[3] = 1;
                            *(u8 **)(piece + 0x44) = D_8009A660;
                            piece[9] = 4;
                        }
                    }
                }
            }
            *(Vec_80045CE8 *)(piece + 0x38) = *(Vec_80045CE8 *)origin;
            r = rand();
            shape = D_8008A2B0[type][r & 0xF];
            piece[0xA] = shape;
            *(u16 *)(piece + 0x3E) = D_80097E64[shape];
            *(u16 *)(piece + 0xC) = r & 0xFFF;
            *(u16 *)(piece + 0xE) = r >> 4;
            *(u16 *)(piece + 0x2C) = (u32)(rcos(angle) * (D_80097E9C[shape] + (r & 3))) >> 12;
            *(u16 *)(piece + 0x2E) = D_80097EA8[shape] + (r & 3);
            *(u16 *)(piece + 0x30) = (u32)(rsin(angle) * (D_80097E9C[shape] + (r & 3))) >> 12;
            *(u16 *)(piece + 0x32) = 0;
            *(u16 *)(piece + 0x36) = 0;
            *(u16 *)(piece + 0x34) = 5;
            switch (rand() & 3) {
            case 0:
                *(s32 *)(piece + 0x40) = 0x606060;
                break;
            case 1:
                *(s32 *)(piece + 0x40) = 0x8080;
                break;
            case 2:
                *(s32 *)(piece + 0x40) = 0x20;
                break;
            case 3:
                *(s32 *)(piece + 0x40) = 0x200000;
                break;
            }
        }
    }
}

/* Looks up the pool class of the object's id and returns it. No caller or table entry was found. */
s32 func_80045FE4(u8 *actor) {
    extern s32 Obj_class_from_id();
    s32 result = Obj_class_from_id(actor[1]);

    if (result == 0) {
        return result;
    }
    return result;
}

/* The same code as the function above; no caller or table entry was found. */
s32 func_80046008(u8 *actor) {
    extern s32 Obj_class_from_id();
    s32 result = Obj_class_from_id(actor[1]);

    if (result == 0) {
        return result;
    }
    return result;
}

/* Effect kind 0x87, a pickup: byte 3 is 0 for money and non-zero for life. Runs the routine for its mode,
   refreshing the cycling colours first if nothing has this frame, and draws a 4-frame sparkle on a visible
   life pickup that has not been taken. */
void func_8004602C(u8 *actor) {
    typedef struct { u16 uv0, uv1, uv2, uv3; } Frame_8004602C;
    typedef struct {
        u32 tag; u32 color; s32 xy0; u32 uv0; s32 xy1; u32 uv1; s32 xy2; u32 uv2; s32 xy3; u32 uv3;
    } Quad_8004602C;
    extern s32 D_800986D0;
    extern void (*D_8008A6A8[])();
    extern Frame_8004602C D_80097EC0[];
    extern u8 D_80097EE8[];
    extern Quad_8004602C *Sprite_queue_alloc();
    void func_80046F38();
    Quad_8004602C *quad;
    u32 uv0, uv1, uv2, uv3;
    s32 xy;

    if (D_800986D0 != *(u16 *)0x1F800002) {
        func_80046F38();
    }
    D_8008A6A8[actor[8]](actor);
    if (actor[3] != 0 && (actor[0] & 2) && actor[8] < 5) {
        if (++actor[9] >= 4) {
            actor[9] = 0;
        }
        uv0 = D_80097EC0[actor[9]].uv0;
        uv1 = D_80097EC0[actor[9]].uv1;
        uv2 = D_80097EC0[actor[9]].uv2;
        uv3 = D_80097EC0[actor[9]].uv3;
        quad = Sprite_queue_alloc();
        quad->color = 0x2C808080;
        quad->xy0 = *(s32 *)(actor + 0x38);
        xy = *(s32 *)(actor + 0x3C);
        quad->uv0 = uv0 | 0x3D080000;
        quad->uv1 = uv1 | 0xE0000;
        quad->uv2 = uv2;
        quad->uv3 = uv3;
        quad->xy1 = xy;
        quad->xy2 = D_80097EE8[actor[0xA]];
        quad->xy3 = 0;
    }
}

/* First frame of a pickup: shows it, sets its model, plays sound 0x9B, shapes its matrix and already
   tests whether the player is touching it. */
void func_800461A4(u8 *actor) {
    void Obj_model_set();
    void func_80046890();
    void func_800469A4();
    void func_80046A0C();

    actor[0] |= 2;
    Obj_model_set(actor, actor + 3);
    actor[8]++;
    Sound_call2(0x9B, (s32)(actor + 0x38));
    if (actor[3] != 0) {
        func_80046890(actor);
    } else {
        func_800469A4(actor);
    }
    func_80046A0C(actor);
    actor[0xB] = 0xFF;
}

/* Moves a bouncing pickup until it settles. */
#define actor ((Actor_8004622C *)arg)
/* A pickup in flight: applies gravity and bounces off whatever the map test hits. When a hit leaves it
   slow enough (after floor bit 0x1000, or once 0xB has counted 255 other hits down) it lies down, and the
   next mode starts with a 150-frame timer. */
void func_8004622C(u8 *arg) {
    typedef struct { s16 x, y, z, pad; } Vec_8004622C;
    typedef struct {
        u8 pad0[0x2C]; s16 velX, velY, velZ; s16 accX, accY, accZ; s16 posX, posY, posZ; s16 spin;
    } Actor_8004622C;
    typedef struct { u8 pad[12]; } Shape_8004622C;
    extern Shape_8004622C D_8008A618[][4];
    void RotMatrixY();
    void func_8004AC8C();
    extern s32 func_8004B5CC();
    void func_80046890();
    void func_800469A4();
    void func_80046A0C();
    Vec_8004622C next;
    Vec_8004622C prev;
    s32 hit;

    prev = *(Vec_8004622C *)(arg + 0x38);
    actor->velX += actor->accX;
    actor->posX += actor->velX;
    actor->velY += actor->accY;
    actor->posY += actor->velY;
    actor->velZ += actor->accZ;
    actor->posZ += actor->velZ;
    next = *(Vec_8004622C *)(arg + 0x38);
    if (arg[3] != 0) {
        func_80046890(arg);
    } else {
        func_800469A4(arg);
    }
    hit = func_8004B5CC(&next, &prev, 1, &D_8008A618[arg[3]][arg[0xA]]);
    if (hit != 0) {
        actor->posX = next.x;
        actor->posY = next.y;
        actor->posZ = next.z;
        if ((hit & 0x1000) || --arg[0xB] == 0) {
            if ((actor->velY >> 1) < 2) {
                arg[0xB] = 0x96;
                arg[8]++;
                actor->velY = 0;
                *(s16 *)(arg + 0x1A) = *(s16 *)(arg + 0x1C) = *(s16 *)(arg + 0x1E) = *(s16 *)(arg + 0x22) =
                    *(s16 *)(arg + 0x24) = *(s16 *)(arg + 0x26) = 0;
                *(s16 *)(arg + 0x18) = *(s16 *)(arg + 0x20) = *(s16 *)(arg + 0x28) = actor->spin;
                RotMatrixY(*(s16 *)(arg + 0xC), arg + 0x18);
            }
            actor->velY >>= 1;
        }
        func_8004AC8C(arg + 0x2C, hit);
    }
    func_80046A0C(arg);
}
#undef actor

/* A pickup lying still: falls while there is room below it, and tests for the player. When the timer ends
   the next mode (blinking) starts with 30 to 37 frames. */
void func_80046438(u8 *actor) {
    typedef struct { s16 x, y, z, pad; } Vec_80046438;
    typedef struct { s16 f[6]; } Shape_80046438;
    extern Shape_80046438 D_8008A618[][4];
    extern s32 func_80048EA4();
    s32 func_8004B5CC();
    void func_80046A0C();
    extern int rand();
    void func_800469A4();
    Vec_80046438 next;
    s32 floor;
    s32 temp; /* one scratch value: height above floor, posY, the compare, the hit result */

    if (--actor[0xB] == 0) {
        actor[8]++;
        actor[0xB] = (rand() & 7) + 0x1E;
    }
    floor = func_80048EA4(actor + 0x38, &D_8008A618[actor[3]][actor[0xA]], *(s16 *)(actor + 0x2E), 0xFFFF);
    temp = D_8008A618[actor[3]][actor[0xA]].f[5] + 1;
    next = *(Vec_80046438 *)(actor + 0x38);
    floor -= temp;
    temp = *(s16 *)(actor + 0x3A);
    temp = temp < floor;
    if (temp) {
        *(u16 *)(actor + 0x2E) += *(u16 *)(actor + 0x34);
        *(u16 *)(actor + 0x3A) += *(u16 *)(actor + 0x2E);
    }
    temp = func_8004B5CC(actor + 0x38, &next, 1, &D_8008A618[actor[3]][actor[0xA]]);
    func_80046A0C(actor);
    if (actor[3] == 0) {
        func_800469A4(actor);
    }
}

/* The same as the lying pickup, but it shows and hides every other frame. When the timer ends the next
   mode starts. */
void func_800465C8(u8 *actor) {
    typedef struct { s16 x, y, z, pad; } Vec_800465C8;
    typedef struct { s16 f[6]; } Shape_800465C8;
    extern Shape_800465C8 D_8008A618[][4];
    extern s32 func_80048EA4();
    s32 func_8004B5CC();
    void func_80046A0C();
    void func_800469A4();
    Vec_800465C8 next;
    s32 floor;
    s32 temp; /* one scratch value: height above floor, posY, the compare, the hit result */

    actor[0] ^= 2;
    if (--actor[0xB] == 0) {
        actor[8]++;
    }
    floor = func_80048EA4(actor + 0x38, &D_8008A618[actor[3]][actor[0xA]], *(s16 *)(actor + 0x2E), 0xFFFF);
    temp = D_8008A618[actor[3]][actor[0xA]].f[5] + 1;
    next = *(Vec_800465C8 *)(actor + 0x38);
    floor -= temp;
    temp = *(s16 *)(actor + 0x3A);
    temp = temp < floor;
    if (temp) {
        *(u16 *)(actor + 0x2E) += *(u16 *)(actor + 0x34);
        *(u16 *)(actor + 0x3A) += *(u16 *)(actor + 0x2E);
    }
    temp = func_8004B5CC(actor + 0x38, &next, 1, &D_8008A618[actor[3]][actor[0xA]]);
    func_80046A0C(actor);
    if (actor[3] == 0) {
        func_800469A4(actor);
    }
}

