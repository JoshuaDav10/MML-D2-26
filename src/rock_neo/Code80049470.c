#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80049470", func_80049470);
/* Picks which of four facing sprites to show from the camera angle relative to the actor. */
void func_8004976C(void *arg) {
    s32 func_8002FE74();
    void func_800497CC();
    u8 *actor = arg;
    s32 offset;

    offset = func_8002FE74(actor[1]);
    if (offset != 0) {
        offset = 0;
    } else {
        offset = *(s16 *)(actor + 0x116);
    }
    func_800497CC(actor + 0x14, *(s32 *)(actor + 0x78), ((*(s16 *)(actor + 0x56) - offset + 0x200) >> 10) & 3, actor[1]);
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80049470", func_800497CC);
M2C_UNK func_80049C54(s32, void *, s32, u8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80049C24(void *arg0) {
    func_80049C54(arg0 + 0x14, arg0 + 0x2C, M2C_FIELD(arg0, s32 *, 0x78), M2C_FIELD(arg0, u8 *, 1));
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80049470", func_80049C54);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80049470", func_8004A060);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80049470", func_8004AC8C);
/* Folds the selected axes of a surface angle and reports whether any axis was selected. */
s32 func_8004AE88(u16 *angle, s32 flags) {
    s32 value;
    s32 hit;

    value = *angle & 0xFFF;
    hit = 0;
    if (flags & 0x300) {
        hit = 1;
        if (flags & 0x100) {
            if ((u32)(value - 0x401) < 0x7FF) {
                value = 0x1000 - value;
            }
        } else {
            if ((u32)(value - 0x400) >= 0x801) {
                value = 0x1000 - value;
            }
        }
    }
    if (flags & 0xC00) {
        hit = 1;
        if (flags & 0x400) {
            if (value >= 0x801) {
                value = 0x1800 - value;
            }
        } else {
            if (value < 0x800) {
                value = 0x800 - value;
            }
        }
    }
    *angle = value;
    return hit;
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80049470", func_8004AF28);
/* Collects the distinct map cells under the four corners around a position. */
s32 func_8004B1E0(s16 *pos, s32 keepEmpty) {
    typedef struct {
        u16 x;
        u16 z;
    } Corner_8004B1E0;
    s32 func_80048CEC();
    Corner_8004B1E0 corner[4];
    s32 i;
    s32 j;
    s32 count;
    s32 type;
    s32 found;
    s32 cell;
    u16 width;
    u32 x;
    u32 z;
    s16 *out;
    s16 *cells;

    corner[0].z = corner[1].z = corner[0].x = corner[2].x = 0x8000;
    if ((pos[0] & 0x1FF) > 0x100) {
        corner[1].x = corner[3].x = 0x8200;
    } else {
        corner[1].x = corner[3].x = 0x7E00;
    }
    if ((pos[2] & 0x1FF) > 0x100) {
        corner[2].z = corner[3].z = 0x8200;
    } else {
        corner[2].z = corner[3].z = 0x7E00;
    }
    count = 0;
    i = 0;
    cells = (s16 *)0x1F800118;
    out = (s16 *)0x1F800118;
    for (; i < 4; i++) {
        x = ((pos[0] + corner[i].x) >> 9) - *(u8 *)0x1F800040;
        width = *(u16 *)0x1F800044;
        if (x >= width) {
            break;
        }
        z = ((pos[2] + corner[i].z) >> 9) - *(u8 *)0x1F800041;
        if (z >= *(u16 *)0x1F800046) {
            break;
        }
        cell = x + z * width;
        type = func_80048CEC(cell);
        if (type != 0 || keepEmpty != 0) {
            j = 0;
            found = 0;
            for (; j < count; j++) {
                if (type > 0 && type == func_80048CEC(cells[j])) {
                    found = 1;
                    break;
                }
            }
            if (!found) {
                *out++ = cell;
                count++;
            }
        }
    }
    return count;
}

/* Copies a three-word offset into the collision scratchpad, or clears it. */
void func_8004B3C0(s32 *offset) {
    if (offset != 0) {
        do { *(s32 *)0x1F800124 = offset[0]; } while (0);
        do { *(s32 *)0x1F800128 = offset[1]; } while (0);
        *(s32 *)0x1F80012C = offset[2];
    } else {
        *(s32 *)0x1F800124 = 0;
        *(s32 *)0x1F800128 = 0;
        *(s32 *)0x1F80012C = 0;
    }
}

/* Moves an actor against the map, applying the corrected position and velocity on each hit axis. */
s32 func_8004B414(void *arg) {
    typedef struct {
        s16 x;
        s16 y;
        s16 z;
        s16 pad;
    } Vec_8004B414;
    typedef struct {
        s32 x;
        s32 y;
        s32 z;
        s32 pad;
    } Speed_8004B414;
    typedef struct {
        u8 pad0;
        u8 kind;
        u8 pad2[0x12];
        Vec_8004B414 pos;
        Speed_8004B414 fine;
        Vec_8004B414 prev;
        Speed_8004B414 prevFine;
        s16 spin;
        s16 fall;
        s16 drift;
        u8 pad4A[0x2A];
        s8 floor;
        u8 pad75[3];
        s32 offset;
    } Actor_8004B414;
    void func_8004B3C0();
    s32 func_8002FE74();
    s32 func_8004B6AC();
    s32 flat;
    s32 hit;
#define actor ((Actor_8004B414 *)arg)

    func_8004B3C0(actor->offset);
    flat = (func_8002FE74(actor->kind) == 0) << 15;
    hit = func_8004B6AC(&actor->pos, &actor->prev, actor->floor, flat);
    if (hit != 0) {
        if (hit > 0) {
            if (hit & 0x300) {
                Vec_8004B414 *fix = (Vec_8004B414 *)0x1F8000C0;

                actor->pos.x = fix->x;
                actor->fine.x = fix->x << 16;
            }
            if (hit & 0xC00) {
                actor->pos.z = ((Vec_8004B414 *)0x1F8000C0)->z;
                actor->fine.z = ((Vec_8004B414 *)0x1F8000C0)->z << 16;
            }
            if (hit & 0x3000) {
                actor->pos.y = ((Vec_8004B414 *)0x1F8000C0)->y;
                actor->fine.y = ((Vec_8004B414 *)0x1F8000C0)->y << 16;
            }
            if (actor->floor != 2) {
                actor->floor = *(u8 *)0x1F8000F6;
            }
        } else {
            if (flat != 0) {
                actor->drift = 0;
                actor->spin = 0;
                actor->pos.x = actor->prev.x;
                actor->pos.z = actor->prev.z;
                actor->fine.x = actor->prevFine.x;
                actor->fine.z = actor->prevFine.z;
                if (actor->floor != 0) {
                    actor->floor = 0;
                    actor->fall = 0;
                    actor->pos.y = actor->prev.y;
                    actor->fine.y = actor->prevFine.y;
                }
            } else {
                actor->pos = actor->prev;
                actor->fine = actor->prevFine;
            }
        }
    }
    return hit;
#undef actor
}

/* Tests a move for collision and writes the corrected position back. */
s32 func_8004B5CC(void *arg0, void *arg1, s32 arg2, s32 *offset) {
    typedef struct {
        s16 x;
        s16 y;
        s16 z;
        s16 pad;
    } Vec_8004B5CC;
    void func_8004B3C0();
    s32 func_8004B6AC();
    Vec_8004B5CC *pos = arg0;
    Vec_8004B5CC *next = arg1;
    s32 hit;

    func_8004B3C0(offset);
    hit = func_8004B6AC(pos, next, arg2, 0);
    if (hit != 0) {
        if (hit > 0) {
            if (hit & 0x300) {
                pos->x = *(u16 *)0x1F8000C0;
            }
            if (hit & 0xC00) {
                pos->z = *(u16 *)0x1F8000C4;
            }
            if (hit & 0x3000) {
                pos->y = *(u16 *)0x1F8000C2;
            }
        } else {
            *pos = *next;
        }
    }
    return hit;
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80049470", func_8004B6AC);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80049470", func_8004BDC8);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80049470", func_8004E304);
