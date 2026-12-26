#include "common.h"

/* Keep these routines in link order. */
/* Releases one of the large work slots and clears its active byte. */
void func_8003187C(u8 *slot) {
    extern u8 D_800C3580[];
    extern u32 D_80098B64;
    extern u32 D_80098B20;
    u32 index = (u32)(slot - D_800C3580) / 0x5A4;

    D_80098B64 |= 0x80000000U >> index;
    D_80098B64 &= D_80098B20;
    *slot = 0;
}

/* Releases one of the 0x10C-byte work slots and clears its active byte. */
void func_800318D8(u8 *slot) {
    extern u8 D_8009CF88[];
    extern u32 D_80098808;
    extern u32 D_800987CC;
    u32 index = (u32)(slot - D_8009CF88) / 0x10C;

    D_80098808 |= 0x80000000U >> index;
    D_80098808 &= D_800987CC;
    *slot = 0;
}

/* Releases one of the 0x10C-byte work slots and clears its active byte. */
void func_80031930(u8 *slot) {
    extern u8 D_800BFB20[];
    extern u32 D_80098A60;
    extern u32 D_800989F0;
    u32 index = (u32)(slot - D_800BFB20) / 0x10C;

    D_80098A60 |= 0x80000000U >> index;
    D_80098A60 &= D_800989F0;
    *slot = 0;
}

/* Releases one of the 64 pool slots tracked by two bit words. */
void func_80031988(u8 *slot) {
    extern u8 D_800A3B40[];
    extern u32 D_800988C8[];
    extern u32 D_80098838[];
    u32 index = (u32)(slot - D_800A3B40) / 72;

    D_800988C8[index >> 5] |= 0x80000000U >> (index & 0x1F);
    D_800988C8[index >> 5] &= D_80098838[index >> 5];
    *slot = 0;
}

/* Releases an event work slot: queues it for freeing and clears its active byte. */
void Close_EVE_WORK(u8 *slot) {
    extern u8 D_800A2D08[];
    extern u32 D_80098818;
    extern u32 D_800987EC;
    u32 index = (u32)(slot - D_800A2D08) / 36;

    D_80098818 |= 0x80000000U >> index;
    D_80098818 &= D_800987EC;
    *slot = 0;
}

/* Releases one of the 0x50-byte work slots and clears its active byte. */
void func_80031A4C(u8 *slot) {
    extern u8 D_800BF118[];
    extern u32 D_80098A4C;
    extern u32 D_800989CC;
    u32 index = (u32)(slot - D_800BF118) / 0x50;

    D_80098A4C |= 0x80000000U >> index;
    D_80098A4C &= D_800989CC;
    *slot = 0;
}

extern s32 D_800987CC;
extern s32 D_800987E8;
extern s32 D_800987EC;
extern s32 D_80098808;
extern s32 D_8009880C;
extern s32 D_80098818;
extern s32 D_80098838;
extern s32 D_8009883C;
extern s32 D_800988C8;
extern s32 D_800988CC;
extern s32 D_800989CC;
extern s32 D_800989F0;
extern s32 D_80098A4C;
extern s32 D_80098A60;
extern s32 D_80098B20;
extern s32 D_80098B64;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80031AA4(void) {
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_a2;
    s32 temp_a3;
    s32 temp_t0;
    s32 temp_t1;
    s32 temp_t2;
    s32 temp_v1;

    temp_v1 = D_80098A60;
    temp_a0 = D_8009880C;
    temp_a1 = D_80098B64;
    temp_a2 = D_80098808;
    temp_a3 = D_800988C8;
    temp_t0 = D_800988CC;
    temp_t1 = D_80098818;
    temp_t2 = D_80098A4C;
    D_80098A60 = 0;
    D_8009880C = 0;
    D_80098B64 = 0;
    D_80098808 = 0;
    D_800988C8 = 0;
    D_800988CC = 0;
    D_80098818 = 0;
    D_80098A4C = 0;
    D_800989F0 &= ~temp_v1;
    D_800987E8 &= ~temp_a0;
    D_80098B20 &= ~temp_a1;
    D_800987CC &= ~temp_a2;
    D_80098838 &= ~temp_a3;
    D_8009883C &= ~temp_t0;
    D_800987EC &= ~temp_t1;
    D_800989CC &= ~temp_t2;
}

/* Returns the signed turn step from the current heading toward a target, limited to the given rate. */
s16 func_80031BEC(void *from, void *to, s16 heading, s16 rate) {
    s32 func_80031198();
    s16 step = rate;
    u32 turn = (func_80031198(from, to) - heading) & 0xFFF;

    if (turn < 0x800 && turn < rate << 1) {
        step = turn;
    } else if (turn >= 0x800 && 0x1000 - turn < step << 1) {
        step = 0x1000 - turn;
    }
    return (turn > 0x800) ? -step : step;
}

/* Returns the signed turn step from the current heading toward a target, limited to the given rate. */
s16 func_80031CA4(void *from, void *to, s16 heading, s16 rate) {
    s32 func_8003129C();
    s16 step = rate;
    u32 turn = (func_8003129C(from, to) - heading) & 0xFFF;

    if (turn < 0x800 && turn < rate << 1) {
        step = turn;
    } else if (turn >= 0x800 && 0x1000 - turn < step << 1) {
        step = 0x1000 - turn;
    }
    return (turn > 0x800) ? -step : step;
}

/* Returns the signed difference between two headings, limited to the given step. */
s16 func_80031D5C(s32 target, s32 current, s16 limit) {
    s16 step = limit;
    s16 turn = target - current;

    if (turn < 0) {
        turn += 0x1000;
    }
    if (turn < 0x800) {
        if (turn < limit) {
            step = turn;
        }
    } else {
        if (limit > 0x1000 - turn) {
            step = turn - 0x1000;
        } else {
            step = -limit;
        }
    }
    return step;
}

/* Tells whether a target is inside both the given horizontal and vertical view cones. */
s32 func_80031DCC(void *from, s32 heading, s32 range, void *to, s32 pitch, s32 pitchRange) {
    s32 func_800310CC();
    s32 bearing = func_800310CC(from, to);
    s32 down;
    s32 turn;

    pitch -= 0x800;
    down = (pitchRange + (bearing - pitch)) & 0xFFF;
    turn = (range + (bearing - heading)) & 0xFFF;
    if (turn <= (s16)range * 2 && down <= (s16)pitchRange * 2) {
        return 1;
    }
    return 0;
}

/* Tests whether the direction to a target falls inside both of two angle windows. */
s32 func_80031E60(void *from, s32 facing, s32 width, void *to, s32 facing2, s32 width2) {
    s32 func_800310CC();
    s32 heading = func_800310CC(from, to);
    s32 turn2 = (width2 + (heading - facing2)) & 0xFFF;
    s32 turn = (width + (heading - facing)) & 0xFFF;

    if (turn <= (s16)width * 2 && turn2 <= (s16)width2 * 2) {
        return 1;
    }
    return 0;
}

/* Tells whether a target is inside both the given horizontal and vertical view cones. */
s32 func_80031EF0(void *from, s32 heading, s32 range, void *to, s32 pitch, s32 pitchRange) {
    s32 func_80031198();
    s32 bearing = func_80031198(from, to);
    s32 down;
    s32 turn;

    pitch -= 0x800;
    down = (pitchRange + (bearing - pitch)) & 0xFFF;
    turn = (range + (bearing - heading)) & 0xFFF;
    if (turn <= (s16)range * 2 && down <= (s16)pitchRange * 2) {
        return 1;
    }
    return 0;
}

/* Pick a knock-back direction code from the angle between an object and a heading. */
s32 func_80031F84(void *self, void *other, s16 heading, u16 mode) {
    extern u8 D_80097CF4[];
    s32 func_80031198();
    s32 code = 0;
    s32 angle;

    if (((u16 *)other)[3] & 1) {
        angle = func_80031198(self, other);
    } else {
        angle = func_80031198(other, D_80097CF4);
    }
    if (mode == 0) {
        if (((((s16)angle - heading) + 0x400) & 0xFFF) < 0x800) {
            code = ((s16)angle + 0x800) & 0xFFF;
        } else {
            code = (angle & 0xFFF) | 0x10000;
        }
    } else {
        if (((((s16)angle - heading) + 0x200) & 0xFFF) < 0x400) {
            code = ((s16)angle + 0x800) & 0xFFF;
        } else if (((((s16)angle - heading) + 0x600) & 0xFFF) < 0x400) {
            code = (((s16)angle - 0x400) & 0xFFF) | 0x30000;
        } else if (((((s16)angle - heading) + 0xA00) & 0xFFF) < 0x400) {
            code = (angle & 0xFFF) | 0x10000;
        } else if (((((s16)angle - heading) + 0xE00) & 0xFFF) < 0x400) {
            code = (((s16)angle + 0x400) & 0xFFF) | 0x20000;
        }
    }
    return code;
}

/* Starts an animation on an actor's main track at the given frame and poses the model at once. */
void func_800320B8(u8 *actor, u32 anim, s32 frame) {
    typedef struct {
        s32 word;
        s32 pose;
    } Frame_800320B8;
    extern Frame_800320B8 *D_800D9D00[];
    extern Frame_800320B8 *D_800DB800[];
    extern Frame_800320B8 *D_800DC300[];
    extern Frame_800320B8 *D_800DC780[];
    extern Frame_800320B8 *D_800DCB80[];
    extern Frame_800320B8 *D_800DD000[];
    void func_800325D4();
    void func_800329D4();
    Frame_800320B8 *track;
    Frame_800320B8 *current;

    switch (anim >> 4) {
    case 0:
    case 1:
    case 2:
    case 3:
        track = D_800D9D00[anim];
        break;
    case 4:
    case 5:
        if (*(s8 *)(actor + 0x170) != 0) {
            track = D_800DC780[anim];
        } else {
            track = D_800DC300[anim];
        }
        break;
    case 6:
    case 7:
        if (*(s8 *)(actor + 0x171) != 0) {
            track = D_800DD000[anim];
        } else {
            track = D_800DCB80[anim];
        }
        break;
    case 8:
    default:
        track = D_800DB800[anim];
        break;
    }
    current = track + frame;
    *(Frame_800320B8 **)(actor + 0x94) = track;
    *(Frame_800320B8 **)(actor + 0x98) = current;
    actor[0xAC] = anim;
    *(s32 *)(actor + 0xA4) = current->word;
    func_800329D4(actor);
    func_800325D4(actor);
}

/* Starts an animation on an actor's second track at the given frame. */
void func_800321C8(u8 *actor, s32 unused, u32 anim, s32 frame) {
    typedef struct {
        s32 word;
        s32 pose;
    } Frame_800321C8;
    extern Frame_800321C8 *D_800D9D00[];
    extern Frame_800321C8 *D_800DB800[];
    extern Frame_800321C8 *D_800DC300[];
    extern Frame_800321C8 *D_800DC780[];
    extern Frame_800321C8 *D_800DCB80[];
    extern Frame_800321C8 *D_800DD000[];
    Frame_800321C8 *track;
    Frame_800321C8 *current;

    switch (anim >> 4) {
    case 0:
    case 1:
    case 2:
    case 3:
        track = D_800D9D00[anim];
        break;
    case 4:
    case 5:
        if (*(s8 *)(actor + 0x170) != 0) {
            track = D_800DC780[anim];
        } else {
            track = D_800DC300[anim];
        }
        break;
    case 6:
    case 7:
        if (*(s8 *)(actor + 0x171) != 0) {
            track = D_800DD000[anim];
        } else {
            track = D_800DCB80[anim];
        }
        break;
    case 8:
    default:
        track = D_800DB800[anim];
        break;
    }
    current = track + frame;
    *(Frame_800321C8 **)(actor + 0xF8) = track;
    *(Frame_800321C8 **)(actor + 0xFC) = current;
    actor[0x104] = anim;
    *(s32 *)(actor + 0x100) = current->word;
}

RODATA_WORDS(D_80010AE0, "0x00000000");
