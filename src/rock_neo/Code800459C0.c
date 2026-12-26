#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* Spins a flying piece and drops it, moving on once it rises past its peak. */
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
M2C_UNK func_80031988(s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80045A7C(s32 arg0) {
    Sound_call2(0xCF, arg0 + 0x38);
    func_80031988(arg0);
}

/* Tumbles the piece's matrix by a random step and rescales it. */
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

/* Sets step 5 when either player is inside the piece's box. */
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

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code800459C0", func_80045CE8);
/* Returns the result of the lookup for the actor's group. */
s32 func_80045FE4(u8 *actor) {
    extern s32 func_8002FE74();
    s32 result = func_8002FE74(actor[1]);

    if (result == 0) {
        return result;
    }
    return result;
}

/* Returns the result of the lookup for the actor's group. */
s32 func_80046008(u8 *actor) {
    extern s32 func_8002FE74();
    s32 result = func_8002FE74(actor[1]);

    if (result == 0) {
        return result;
    }
    return result;
}

/* Runs the pickup's state handler and draws its sparkle quad. */
void func_8004602C(u8 *actor) {
    typedef struct { u16 uv0, uv1, uv2, uv3; } Frame_8004602C;
    typedef struct {
        u32 tag; u32 color; s32 xy0; u32 uv0; s32 xy1; u32 uv1; s32 xy2; u32 uv2; s32 xy3; u32 uv3;
    } Quad_8004602C;
    extern s32 D_800986D0;
    extern void (*D_8008A6A8[])();
    extern Frame_8004602C D_80097EC0[];
    extern u8 D_80097EE8[];
    extern Quad_8004602C *func_8002D464();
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
        quad = func_8002D464();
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

/* Initialises the pickup according to its kind and plays its sound. */
void func_800461A4(u8 *actor) {
    void func_8002F9C4();
    void func_80046890();
    void func_800469A4();
    void func_80046A0C();

    actor[0] |= 2;
    func_8002F9C4(actor, actor + 3);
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

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code800459C0", func_80046438);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code800459C0", func_800465C8);
