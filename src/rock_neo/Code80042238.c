#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* Checks whether the player's action may be cancelled, resetting it when so. */
s32 func_80042238(u8 *actor) {
    typedef struct { u8 pad[0x83]; u8 flag; } Game_80042238;
    extern Game_80042238 Game_work;
    s32 func_8004324C();
    void Sound_voice_off();

    *(s8 *)(actor + 0x449) = -1;
    actor[0xBD] |= 0x40;
    if (actor[0] & 1) {
        if (actor[8] == 1) {
            if (actor[9] == 0 || (actor[9] == 14 && Game_work.flag != 0)) {
                if (func_8004324C(actor) == 0) {
                    goto reset;
                }
            }
            if ((*(u32 *)(actor + 8) & 0xFFFF00) == 0x20D00) {
                actor[0xA] = 6;
            }
        }
        if (actor[8] != 3) {
            return 0;
        }
    }
reset:
    *(s16 *)(actor + 0xB4) = 0;
    Sound_voice_off(0x16);
    Sound_voice_off(0x17);
    return 1;
}

/* Clears the player's action state after a hit. */
void func_80042314(u8 *actor) {
    void Pl_face_set();

    Pl_face_set(actor, 0, 0);
    actor[0x449] = 0;
    actor[0x111] = 0;
    actor[0x71] = 0;
    actor[0x73] = 0;
    *(s32 *)(actor + 0x188) = 0;
    *(s32 *)(actor + 0x18C) = 0;
    *(s32 *)(actor + 0x190) = 0;
    *(s32 *)(actor + 0x194) = 0;
    actor[0x168] = 0;
    actor[0x169] = 0;
    if (actor[0] & 1) {
        actor[0] = 3;
        actor[6] = 3;
        if (actor[8] == 3) {
            actor[9] = 3;
            return;
        }
    }
    actor[0xBD] = 8;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Pl00_shot_enable_off(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x174) = 0;
    M2C_FIELD(arg0, s8 *, 0x177) = 0;
    M2C_FIELD(arg0, u8 *, 0x175) = (u8) (M2C_FIELD(arg0, u8 *, 0x175) & 0xFE);
    M2C_FIELD(arg0, u8 *, 0x104) = (u8) M2C_FIELD(arg0, u8 *, 0xAC);
    M2C_FIELD(arg0, u8 *, 0x100) = (u8) M2C_FIELD(arg0, u8 *, 0xA4);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Pl00_shot_enable_on(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0x175) = (u8) (M2C_FIELD(arg0, u8 *, 0x175) | 1);
}

/* Picks the shot sound for the weapon in the player's hand. */
s32 func_800423DC(u8 *actor) {
    switch (actor[9]) {
    case 2:
    case 8:
        switch (*(s8 *)&actor[0x112]) {
        case 0:
            return 0x61;
        case 1:
            return 0x63;
        case 3:
            return 0x62;
        default:
            return 0x60;
        }
    case 0:
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 9:
    case 10:
    default:
        return 0x60;
    }
}

/* Picks the shot sound for the weapon in the player's hand. */
s32 func_80042458(u8 *actor) {
    switch (actor[9]) {
    case 2:
    case 8:
        switch (*(s8 *)&actor[0x112]) {
        case 0:
            return 0x41;
        case 1:
            return 0x43;
        case 3:
            return 0x42;
        default:
            return 0x40;
        }
    case 0:
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 9:
    case 10:
    default:
        return 0x40;
    }
}

/* Sets up an effect at one of the actor's muzzle points. */
void func_800424D4(u8 *actor, u8 *effect) {
    typedef struct { s16 x, y, z, pad; } SVector_800424D4;

    effect[0] = 7;
    effect[2] = 0x80;
    effect[3] = 2;
    *(SVector_800424D4 *)(effect + 0x38) = *(SVector_800424D4 *)(actor + (actor[0xA] >> 1) * 8 + 0x3A8);
}

/* Sets up an effect just below one of the actor's three points. */
void func_80042528(u8 *actor, u8 *effect, s16 point) {
    effect[0] = 3;
    effect[2] = 0x83;
    effect[3] = 0;
    switch (point) {
    case 0:
        *(u16 *)(effect + 0x1C) = *(u16 *)(actor + 0x14);
        *(u16 *)(effect + 0x1E) = *(u16 *)(actor + 0x16) + 0x10;
        *(u16 *)(effect + 0x20) = *(u16 *)(actor + 0x18);
        break;
    case 1:
        *(u16 *)(effect + 0x1C) = *(u16 *)(actor + 0x418);
        *(u16 *)(effect + 0x1E) = *(u16 *)(actor + 0x41A) + 0x10;
        *(u16 *)(effect + 0x20) = *(u16 *)(actor + 0x41C);
        break;
    case 2:
        *(u16 *)(effect + 0x1C) = *(u16 *)(actor + 0x400);
        *(u16 *)(effect + 0x1E) = *(u16 *)(actor + 0x402) + 0x10;
        *(u16 *)(effect + 0x20) = *(u16 *)(actor + 0x404);
        break;
    }
}

/* Loads one of the pad button layouts and builds the combined masks. */
void func_800425FC(u8 *actor, s32 layout) {
    extern u16 D_8008A04C[][16];
    u32 i;

    for (i = 0; i < 16; i++) {
        *(u16 *)(actor + 0x124 + i * 2) = D_8008A04C[layout][i];
    }
    *(u16 *)(actor + 0x144) = *(u16 *)(actor + 0x124) | *(u16 *)(actor + 0x126);
    *(u16 *)(actor + 0x146) = *(u16 *)(actor + 0x124);
    *(u16 *)(actor + 0x148) = *(u16 *)(actor + 0x12C) | *(u16 *)(actor + 0x12E);
    *(u16 *)(actor + 0x14A) = *(u16 *)(actor + 0x12E);
    *(u16 *)(actor + 0x14C) = *(u16 *)(actor + 0x12C) | *(u16 *)(actor + 0x12E);
    *(u16 *)(actor + 0x14E) = *(u16 *)(actor + 0x12C);
    *(u16 *)(actor + 0x150) = *(u16 *)(actor + 0x124) | *(u16 *)(actor + 0x126);
    *(u16 *)(actor + 0x152) = *(u16 *)(actor + 0x124);
    *(u16 *)(actor + 0x154) = *(u16 *)(actor + 0x124) | *(u16 *)(actor + 0x126);
    *(u16 *)(actor + 0x156) = *(u16 *)(actor + 0x126);
    *(u16 *)(actor + 0x158) = *(u16 *)(actor + 0x12C) | *(u16 *)(actor + 0x12E);
    *(u16 *)(actor + 0x15A) = *(u16 *)(actor + 0x12C);
    *(u16 *)(actor + 0x15C) = *(u16 *)(actor + 0x12C) | *(u16 *)(actor + 0x12E);
    *(u16 *)(actor + 0x15E) = *(u16 *)(actor + 0x12E);
    *(u16 *)(actor + 0x160) = *(u16 *)(actor + 0x124) | *(u16 *)(actor + 0x126);
    *(u16 *)(actor + 0x162) = *(u16 *)(actor + 0x126);
}

