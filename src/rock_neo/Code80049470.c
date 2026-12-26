#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* Returns the height of the nearest ceiling above a position, over every map cell it touches. */
s32 func_80049470(void *pos, void *offset, s32 kind) {
    typedef struct { s16 x, y, z, pad; } Pos_80049470;
    typedef struct { u16 top, bottom, shape, flags; } Slab_80049470;
    typedef struct { u16 x0, x1, z0, z1; Slab_80049470 *slabs; s32 count; } Part_80049470;
    typedef struct { s32 pad; Part_80049470 *turned; Part_80049470 *plain; } Model_80049470;
    typedef struct { u16 x, y, z, attr; u32 model; } Cell_80049470;
    typedef struct { s16 x0, x1, z0, z1, top, bottom; } Box_80049470;
    typedef struct { u16 x, y, z, pad; } Origin_80049470;
    typedef struct { u16 x1, x0, z1, z0, bottom, top; } Margin_80049470;
    extern s32 (*D_8008AA24[])();
    s32 func_8002FE74();
    s32 func_80048BEC();
    s32 func_80048CEC();
    s32 func_8004B1E0();
    void func_8004B3C0();
    Box_80049470 box;
    Origin_80049470 origin;
    Cell_80049470 *cell;
    Model_80049470 *model;
    Part_80049470 *part;
    Slab_80049470 *slab;
    s32 count;
    s32 best;
    s32 type;
    s32 height;
    u32 shape;
    s32 flat;
    s32 i;

    best = -0x7FFF;
    *(Pos_80049470 *)0x1F8000C0 = *(Pos_80049470 *)pos;
    i = func_8004B1E0(0x1F8000C0, 0);
    func_8004B3C0(offset);
    flat = (func_8002FE74(kind) == 0) << 15;
    while (i-- != 0) {
        type = func_80048CEC(((s16 *)0x1F800118)[i]);
        if (type <= 0) {
            if (((s16 *)0x1F800118)[i] == func_80048BEC(0x1F8000C0)) {
                if (type & 0x6000) {
                    height = -((type & 0x1F00) >> 1) - ((type & 0x6000) >> 13) * 0x180 + 1;
                    height -= *(s16 *)0x1F80012C;
                    if (best < height) {
                        best = height;
                    }
                }
            }
            continue;
        }
        cell = &(*(Cell_80049470 **)0x1F80004C)[type];
        model = (Model_80049470 *)(cell->model & 0xFFFFFF);
        if (cell->attr & 0xFFF) {
            part = model->turned;
        } else {
            part = model->plain;
        }
        origin.x = cell->x;
        origin.y = cell->y;
        origin.z = cell->z;
        while (part->slabs != 0) {
            box.x0 = origin.x + part->x0;
            box.x1 = origin.x + part->x1;
            box.z0 = origin.z + part->z0;
            box.z1 = origin.z + part->z1;
            slab = part->slabs;
            shape = slab->shape;
            if (shape >= 0x100 || D_8008AA24[(shape & 0xF0) >> 4](&box, shape) == 0) {
                part++;
                continue;
            }
            count = part->count;
            do {
                if (!(slab->flags & (flat ^ 0x8000))) {
                    box.top = origin.y + slab->top - ((Margin_80049470 *)0x1F800124)->top;
                    box.bottom = origin.y + slab->bottom - ((Margin_80049470 *)0x1F800124)->bottom;
                    if (box.top < ((Pos_80049470 *)0x1F8000C0)->y && best < box.bottom) {
                        best = box.bottom;
                    }
                }
                slab++;
            } while (--count != 0);
            part++;
        }
    }
    return best;
}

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

/* Finds the nearest wall in front of a position when looking to one of the four
   sides: 0 is -z, 1 is -x, 2 is +z, 3 is +x. */
s32 func_800497CC(void *pos, void *offset, s32 side, s32 kind) {
    typedef struct { s16 x, y, z, pad; } Pos_800497CC;
    typedef struct { u16 top, bottom, shape, flags; } Slab_800497CC;
    typedef struct { u16 x0, x1, z0, z1; Slab_800497CC *slabs; s32 count; } Part_800497CC;
    typedef struct { s32 pad; Part_800497CC *turned; Part_800497CC *plain; } Model_800497CC;
    typedef struct { u16 x, y, z, attr; u32 model; } Cell_800497CC;
    typedef struct { s16 x0, x1, z0, z1, top, bottom; } Box_800497CC;
    typedef struct { u16 x, y, z, pad; } Origin_800497CC;
    typedef struct { u16 x1, x0, z1, z0, bottom, top; } Margin_800497CC;
#define PROBE_800497CC ((Pos_800497CC *)0x1F8000C0)
#define MARGIN_800497CC ((Margin_800497CC *)0x1F800124)
    s32 func_8002FE74();
    s32 func_80048CEC();
    void func_8004A060();
    s32 func_8004B1E0();
    void func_8004B3C0();
    Box_800497CC box;
    Origin_800497CC origin;
    Cell_800497CC *cell;
    Model_800497CC *model;
    Part_800497CC *part;
    Slab_800497CC *slab;
    s32 count;
    s32 best;
    s32 type;
    s32 flat;
    s32 i;

    best = -0x7FFF;
    if (side & 2) {
        best = 0x7FFF;
    }
    *PROBE_800497CC = *(Pos_800497CC *)pos;
    i = func_8004B1E0(0x1F8000C0, 0);
    func_8004B3C0(offset);
    flat = (func_8002FE74(kind) == 0) << 15;
    while (i-- != 0) {
        type = func_80048CEC(((s16 *)0x1F800118)[i]);
        if (type <= 0) {
            continue;
        }
        cell = &(*(Cell_800497CC **)0x1F80004C)[type];
        model = (Model_800497CC *)(cell->model & 0xFFFFFF);
        if (cell->attr & 0xFFF) {
            part = model->turned;
        } else {
            part = model->plain;
        }
        origin.x = cell->x;
        origin.y = cell->y;
        origin.z = cell->z;
        while (part->slabs != 0) {
            box.x0 = origin.x + part->x0 - MARGIN_800497CC->x0;
            box.x1 = origin.x + part->x1 - MARGIN_800497CC->x1;
            box.z0 = origin.z + part->z0 - MARGIN_800497CC->z0;
            box.z1 = origin.z + part->z1 - MARGIN_800497CC->z1;
            slab = part->slabs;
            switch (side) {
            case 0:
            case 2:
                if (PROBE_800497CC->x <= box.x0 || PROBE_800497CC->x >= box.x1) {
                    part++;
                    continue;
                }
                break;
            case 1:
            case 3:
                if (PROBE_800497CC->z <= box.z0 || PROBE_800497CC->z >= box.z1) {
                    part++;
                    continue;
                }
                break;
            }
            count = part->count;
            do {
                if (slab->flags & (flat ^ 0x8000)) {
                    slab++;
                    continue;
                }
                box.top = origin.y + slab->top;
                box.bottom = origin.y + slab->bottom;
                func_8004A060(&box, slab->shape);
                if (box.top < PROBE_800497CC->y && PROBE_800497CC->y < box.bottom) {
                    switch (side) {
                    case 0:
                        if (best < box.z1 && PROBE_800497CC->z > box.z0) {
                            best = box.z1;
                        }
                        break;
                    case 1:
                        if (best < box.x1 && PROBE_800497CC->x > box.x0) {
                            best = box.x1;
                        }
                        break;
                    case 2:
                        if (box.z0 < best && PROBE_800497CC->z < box.z1) {
                            best = box.z0;
                        }
                        break;
                    case 3:
                        if (box.x0 < best && PROBE_800497CC->x < box.x1) {
                            best = box.x0;
                        }
                        break;
                    }
                }
                slab++;
            } while (--count != 0);
            part++;
        }
    }
    return best;
#undef PROBE_800497CC
#undef MARGIN_800497CC
}

s32 func_80049C54(void *pos, void *from, s32 offset, s32 kind);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80049C24(void *arg0) {
    func_80049C54(arg0 + 0x14, arg0 + 0x2C, M2C_FIELD(arg0, s32 *, 0x78), M2C_FIELD(arg0, u8 *, 1));
}

/* Tests whether a move ends inside the map's solid parts. Returns 0 when it is free,
   0x80000000 or 0x40000000 when it leaves the map, else the cell and the slab's low flags. */
s32 func_80049C54(void *pos, void *from, s32 offset, s32 kind) {
    typedef struct { u16 x, y, z, pad; } Pos_80049C54;
    typedef struct { u16 top, bottom, shape, flags; } Slab_80049C54;
    typedef struct { u16 x0, x1, z0, z1; Slab_80049C54 *slabs; s32 count; } Part_80049C54;
    typedef struct { s32 pad; Part_80049C54 *turned; Part_80049C54 *plain; } Model_80049C54;
    typedef struct { u16 x, y, z, attr; u32 model; } Cell_80049C54;
    typedef struct { s16 x0, x1, z0, z1, top, bottom; } Box_80049C54;
    typedef struct { u16 x, y, z, pad; } Origin_80049C54;
#define PROBE_80049C54 ((Pos_80049C54 *)0x1F8000C0)
#define BEFORE_80049C54 ((Pos_80049C54 *)0x1F8000C8)
    extern s32 (*D_8008AA24[])();
    s32 func_8002FE74();
    s32 func_80048BEC();
    s32 func_80048C60();
    s32 func_80048CEC();
    void func_8004A060();
    s32 func_8004B1E0();
    void func_8004B3C0();
    Box_80049C54 box;
    Origin_80049C54 origin;
    Cell_80049C54 *cell;
    Model_80049C54 *model;
    Part_80049C54 *part;
    Slab_80049C54 *slab;
    s32 count;
    s32 type;
    s32 height;
    s32 ceiling;
    s32 floor;
    u32 shape;
    u32 flags;
    s32 flat;
    s32 i;

    *PROBE_80049C54 = *(Pos_80049C54 *)pos;
    *BEFORE_80049C54 = *(Pos_80049C54 *)from;
    if ((PROBE_80049C54->x ^ BEFORE_80049C54->x) & 0x8000) {
        if (__builtin_abs((s16)PROBE_80049C54->x) > 0x4000) {
            return 0x80000000;
        }
    }
    if ((PROBE_80049C54->z ^ BEFORE_80049C54->z) & 0x8000) {
        if (((s16)PROBE_80049C54->z < 0 ? -(s16)PROBE_80049C54->z : (s16)PROBE_80049C54->z) > 0x4000) {
            return 0x80000000;
        }
    }
    if (func_80048C60(0x1F8000C0) == 0) {
        return 0x40000000;
    }
    i = func_8004B1E0(0x1F8000C0, 1);
    func_8004B3C0(offset);
    flat = (func_8002FE74(kind) == 0) << 15;
    while (i-- != 0) {
        type = func_80048CEC(((s16 *)0x1F800118)[i]);
        if (type <= 0) {
            if (((s16 *)0x1F800118)[i] == func_80048BEC(0x1F8000C0)) {
                floor = -((type & 0x1F00) >> 1);
                height = floor - 1;
                height -= *(s16 *)0x1F80012E;
                if (height < (s16)PROBE_80049C54->y) {
                    return type & 0xFFFF;
                }
                if (type & 0x6000) {
                    ceiling = floor - ((type & 0x6000) >> 13) * 0x180 + 1;
                    ceiling -= *(s16 *)0x1F80012C;
                    if ((s16)PROBE_80049C54->y < ceiling) {
                        return type & 0xFFFF;
                    }
                }
            }
            continue;
        }
        cell = &(*(Cell_80049C54 **)0x1F80004C)[type];
        model = (Model_80049C54 *)(cell->model & 0xFFFFFF);
        if (cell->attr & 0xFFF) {
            part = model->turned;
        } else {
            part = model->plain;
        }
        origin.x = cell->x;
        origin.y = cell->y;
        origin.z = cell->z;
        while (part->slabs != 0) {
            box.x0 = origin.x + part->x0;
            box.x1 = origin.x + part->x1;
            box.z0 = origin.z + part->z0;
            box.z1 = origin.z + part->z1;
            slab = part->slabs;
            shape = slab->shape;
            if (shape >= 0x100 || D_8008AA24[(shape & 0xF0) >> 4](&box, shape) == 0) {
                part++;
                continue;
            }
            count = part->count;
            do {
                flags = slab->flags;
                if (!(flags & (flat ^ 0x8000))) {
                    box.top = origin.y + slab->top;
                    box.bottom = origin.y + slab->bottom;
                    func_8004A060(&box, slab->shape);
                    if ((s16)PROBE_80049C54->y > box.top && (s16)PROBE_80049C54->y < box.bottom) {
                        return (type & 0xFFFF) | ((flags & 0xF) << 16);
                    }
                }
                slab++;
            } while (--count != 0);
            part++;
        }
    }
    return 0;
#undef PROBE_80049C54
#undef BEFORE_80049C54
}

/* Finds the floor height of a sloped map block under a point and which way the slope faces. */
void func_8004A060(void *arg, s32 kind) {
    typedef struct { s16 x0, x1, z0, z1, low, high; } Foot_8004A060;
    typedef struct { s16 x0, x1, z0, z1; u16 highBase, lowBase; } Offset_8004A060;
#define foot ((Foot_8004A060 *)arg)
#define BLOCK ((Offset_8004A060 *)0x1F800124)
    s32 side = 0;
    s32 height = 0;
    u8 shape;
    s32 low = foot->low;
    s32 x0 = foot->x0;
    s32 x1 = foot->x1;
    s32 z0 = foot->z0;
    s32 z1 = foot->z1;
    s32 high = foot->high;
    s32 bottom = low;

    kind &= 0xFF;
    shape = kind;
    switch (kind) {
    case 0x8:
    case 0x10: {
        s32 run = z1 - z0;
        s32 rise;

        low -= (high - low) * (BLOCK->z1 - BLOCK->z0) / run;
        rise = high - low;
        height = low + rise * (z1 - *(s16 *)0x1F8000C4) / run;
        if (height < bottom) {
            height = bottom;
        }
        if (run < rise) {
            side = 1;
        }
        break;
    }
    case 0x9:
    case 0x11: {
        s32 run = z1 - z0;
        s32 rise;

        low -= (high - low) * (BLOCK->z1 - BLOCK->z0) / run;
        rise = high - low;
        height = low + rise * (*(s16 *)0x1F8000C4 - z0) / run;
        if (height < bottom) {
            height = bottom;
        }
        if (run < rise) {
            side = 2;
        }
        break;
    }
    case 0xA:
    case 0x12: {
        s32 run = x1 - x0;
        s32 rise;

        low -= (high - low) * (BLOCK->x1 - BLOCK->x0) / run;
        rise = high - low;
        height = low + rise * (*(s16 *)0x1F8000C0 - x0) / run;
        if (height < bottom) {
            height = bottom;
        }
        if (run < rise) {
            side = 3;
        }
        break;
    }
    case 0xB:
    case 0x13: {
        s32 run = x1 - x0;
        s32 rise;

        low -= (high - low) * (BLOCK->x1 - BLOCK->x0) / run;
        rise = high - low;
        height = low + rise * (x1 - *(s16 *)0x1F8000C0) / run;
        if (height < bottom) {
            height = bottom;
        }
        if (run < rise) {
            side = 4;
        }
        break;
    }
    case 0xC: {
        s32 run = z1 - z0;
        s32 point;

        height = low + (low - high) - (high - low) * (BLOCK->z1 - BLOCK->z0) / run;
        point = *(s16 *)0x1F8000C4;
        if (z0 + run / 2 < point) {
            foot->low = height + (high - height) * (point - z0) / run;
            if (foot->low < low) {
                foot->low = low;
            }
            side = 2;
        } else {
            foot->low = height + (high - height) * (z1 - point) / run;
            if (foot->low < low) {
                foot->low = low;
            }
            side = 1;
        }
        break;
    }
    case 0xD: {
        s32 run = x1 - x0;
        s32 point;

        height = low + (low - high) - (high - low) * (BLOCK->x1 - BLOCK->x0) / run;
        point = *(s16 *)0x1F8000C0;
        if (x0 + run / 2 < point) {
            foot->low = height + (high - height) * (point - x0) / run;
            if (foot->low < low) {
                foot->low = low;
            }
            side = 3;
        } else {
            foot->low = height + (high - height) * (x1 - point) / run;
            if (foot->low < low) {
                foot->low = low;
            }
            side = 4;
        }
        break;
    }
    case 0xE: {
        s32 width = x1 - x0;
        s32 depth = z1 - z0;
        s32 near = *(s16 *)0x1F8000C4 - z0;
        s32 far = z1 - *(s16 *)0x1F8000C4;
        s32 point = *(s16 *)0x1F8000C0;
        s32 sector;

        height = low + (low - high);
        sector = (point < x0 + near * width / depth) << 1;
        if (point < x0 + far * width / depth) {
            sector |= 1;
        }
        switch (sector) {
        case 0:
            foot->low = height + (high - height) * (point - x0) / width;
            if (width < high - low) {
                side = 3;
            }
            break;
        case 1:
            foot->low = height + (high - height) * far / depth;
            if (depth < high - low) {
                side = 1;
            }
            break;
        case 2:
            foot->low = height + (high - height) * near / depth;
            if (depth < high - low) {
                side = 2;
            }
            break;
        case 3:
            foot->low = height + (high - height) * (x1 - point) / width;
            if (width < high - low) {
                side = 4;
            }
            break;
        }
        break;
    }
    case 0x18:
    case 0x24:
        foot->low = low + (high - low) * ((*(s16 *)0x1F8000C0 - x0) + (z1 - *(s16 *)0x1F8000C4)) / (x1 - x0);
        side = 5;
        break;
    case 0x25:
        foot->low = high - (high - low) * ((*(s16 *)0x1F8000C0 - x0) + (z1 - *(s16 *)0x1F8000C4)) / (x1 - x0);
        side = 6;
        break;
    case 0x19:
    case 0x34:
        foot->low = low + (high - low) * ((x1 - *(s16 *)0x1F8000C0) + (z1 - *(s16 *)0x1F8000C4)) / (x1 - x0);
        side = 7;
        break;
    case 0x35:
        foot->low = high - (high - low) * ((x1 - *(s16 *)0x1F8000C0) + (z1 - *(s16 *)0x1F8000C4)) / (x1 - x0);
        side = 8;
        break;
    case 0x1A:
    case 0x44:
        foot->low = low + (high - low) * ((*(s16 *)0x1F8000C0 - x0) + (*(s16 *)0x1F8000C4 - z0)) / (x1 - x0);
        side = 8;
        break;
    case 0x45:
        foot->low = high - (high - low) * ((*(s16 *)0x1F8000C0 - x0) + (*(s16 *)0x1F8000C4 - z0)) / (x1 - x0);
        side = 7;
        break;
    case 0x1B:
    case 0x54:
        foot->low = low + (high - low) * ((x1 - *(s16 *)0x1F8000C0) + (*(s16 *)0x1F8000C4 - z0)) / (x1 - x0);
        side = 6;
        break;
    case 0x55:
        foot->low = high - (high - low) * ((x1 - *(s16 *)0x1F8000C0) + (*(s16 *)0x1F8000C4 - z0)) / (x1 - x0);
        side = 5;
        break;
    }
    if (shape >= 8 && shape < 0xC) {
        foot->low = height;
    }
    if (shape >= 0x10 && shape < 0x14) {
        foot->high = height;
    }
    foot->low -= BLOCK->lowBase;
    foot->high -= BLOCK->highBase;
    *(s8 *)0x1F8000FE = side;
}
#undef BLOCK
#undef foot

#define vel ((Vel_8004AC8C *)arg)
/* Reflects a velocity on the wall sides that were hit and reports whether any was.
   A corner hit swaps the x and z speeds. */
s32 func_8004AC8C(void *arg, s32 hit) {
    typedef struct { s16 x, y, z, pad; } Vel_8004AC8C;
    Vel_8004AC8C old;
    s32 result;

    result = 0;
    if (hit & 0x300) {
        if (hit & 0xC00) {
            result = 1;
            old = *vel;
            if (hit & 0x100) {
                if (hit & 0x400) {
                    vel->x = -__builtin_abs(old.z);
                    vel->z = -__builtin_abs(old.x);
                } else {
                    vel->x = -__builtin_abs(old.z);
                    vel->z = __builtin_abs(old.x);
                }
            } else {
                if (hit & 0x400) {
                    vel->x = __builtin_abs(old.z);
                    vel->z = -__builtin_abs(old.x);
                } else {
                    vel->x = __builtin_abs(old.z);
                    vel->z = __builtin_abs(old.x);
                }
            }
            goto height;
        }
        result = 1;
        if (hit & 0x100) {
            vel->x = -__builtin_abs(vel->x);
        } else {
            vel->x = __builtin_abs(vel->x);
        }
    }
    if (hit & 0xC00) {
        result = 1;
        if (hit & 0x400) {
            vel->z = -__builtin_abs(vel->z);
        } else {
            vel->z = __builtin_abs(vel->z);
        }
    }
height:
    if (hit & 0x3000) {
        result = 1;
        if (hit & 0x1000) {
            vel->y = -__builtin_abs(vel->y);
        } else {
            vel->y = __builtin_abs(vel->y);
        }
    }
    return result;
}
#undef vel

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

/* Returns the ledge mark under a position while the player stands on nothing special, else 0. */
s32 func_8004AF28(void *pos) {
    typedef struct { s16 x, y, z, pad; } Pos_8004AF28;
    typedef struct { u16 top, bottom, shape, flags; } Slab_8004AF28;
    typedef struct { u16 x0, x1, z0, z1; Slab_8004AF28 *slabs; s32 count; } Part_8004AF28;
    typedef struct { s32 pad; Part_8004AF28 *turned; Part_8004AF28 *plain; } Model_8004AF28;
    typedef struct { u16 x, y, z, attr; u32 model; } Cell_8004AF28;
    typedef struct { s16 x0, x1, z0, z1, top, bottom; } Box_8004AF28;
    typedef struct { u16 x, y, z, pad; } Origin_8004AF28;
    extern s32 (*D_8008AA24[])();
    extern u8 Player_work[];
    s32 func_80048BEC();
    s32 func_80048CEC();
    void func_8004A060();
    s32 func_8004B1E0();
    Box_8004AF28 box;
    Origin_8004AF28 origin;
    Cell_8004AF28 *cell;
    Model_8004AF28 *model;
    Part_8004AF28 *part;
    Slab_8004AF28 *slab;
    s32 count;
    s32 type;
    s32 height;
    s32 mark;
    s32 i;

    *(Pos_8004AF28 *)0x1F8000C0 = *(Pos_8004AF28 *)pos;
    i = func_8004B1E0(0x1F8000C0, 0);
    *(s32 *)0x1F800124 = 0;
    *(s32 *)0x1F800128 = 0;
    *(s32 *)0x1F80012C = 0;
    while (i-- != 0) {
        type = func_80048CEC(((s16 *)0x1F800118)[i]);
        if (type <= 0) {
            if (((s16 *)0x1F800118)[i] == func_80048BEC(0x1F8000C0)) {
                height = ~((type & 0x1F00) >> 1) - *(s16 *)0x1F80012E;
                if (((Pos_8004AF28 *)0x1F8000C0)->y == height) {
                    return 0;
                }
            }
            continue;
        }
        cell = &(*(Cell_8004AF28 **)0x1F80004C)[type];
        model = (Model_8004AF28 *)(cell->model & 0xFFFFFF);
        if (cell->attr & 0xFFF) {
            part = model->turned;
        } else {
            part = model->plain;
        }
        origin.x = cell->x;
        origin.y = cell->y;
        origin.z = cell->z;
        while (part->slabs != 0) {
            box.x0 = origin.x + part->x0;
            box.x1 = origin.x + part->x1;
            box.z0 = origin.z + part->z0;
            box.z1 = origin.z + part->z1;
            slab = part->slabs;
            if (D_8008AA24[(slab->shape & 0xF0) >> 4](&box, slab->shape) == 0) {
                part++;
                continue;
            }
            count = part->count;
            do {
                box.top = origin.y + slab->top;
                box.bottom = origin.y + slab->bottom;
                func_8004A060(&box, slab->shape);
                if ((slab->flags & 0x4000) && *(s8 *)(Player_work + 0x74) == 0) {
                    mark = *(s8 *)0x1F8000FE;
                    if (mark != 0) {
                        return mark;
                    }
                }
                slab++;
            } while (--count != 0);
            part++;
        }
    }
    return 0;
}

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

/* Moves a position against the map, pushing it out of up to eight solid parts.
   Returns 0 when nothing moved it, 0x80000000 when it could not get free, else the
   main side (1 to 6) and one bit for each axis and direction it was pushed in.
   The position, the pushes and the results are kept in scratchpad memory. */
s32 func_8004B6AC(void *arg, void *from, s32 floor, s32 flat) {
    typedef struct { s16 x, y, z, pad; } Pos_8004B6AC;
    typedef struct { u16 x, y, z, pad; } UPos_8004B6AC;
    typedef struct { u16 top, bottom, shape, flags; } Slab_8004B6AC;
    typedef struct { u16 x0, x1, z0, z1; Slab_8004B6AC *slabs; s32 count; } Part_8004B6AC;
    typedef struct { s32 pad; Part_8004B6AC *turned; Part_8004B6AC *plain; } Model_8004B6AC;
    typedef struct { u16 x, y, z, attr; u32 model; } Cell_8004B6AC;
    typedef struct { s16 x0, x1, z0, z1, top, bottom; } Box_8004B6AC;
#define ABS_8004B6AC(v) ((v) < 0 ? -(v) : (v))
#define PROBE_8004B6AC ((UPos_8004B6AC *)0x1F8000C0)
#define BEFORE_8004B6AC ((UPos_8004B6AC *)0x1F8000C8)
    extern s32 (*D_8008AA24[])();
    s32 func_80048BEC();
    s32 func_80048CEC();
    s32 func_8004BDC8();
    s32 func_8004B1E0();
    UPos_8004B6AC origin;
    Box_8004B6AC box;
    Cell_8004B6AC *cell;
    Model_8004B6AC *model;
    Part_8004B6AC *part;
    Slab_8004B6AC *slab;
    s32 count;
    s32 cells;
    s32 tries;
    s32 hit;
    s32 side;
    s32 height;
    s32 base;
    s32 low;
    s32 high;
    u32 shape;
    s32 overlap;
    s32 i;
    s32 dx, dy, dz;

    hit = 0;
    tries = 0;
    *(u8 *)0x1F8000FF = 0;
    *BEFORE_8004B6AC = *(UPos_8004B6AC *)from;
    *PROBE_8004B6AC = *(UPos_8004B6AC *)arg;
    *(u8 *)0x1F8000F6 = floor;
    *(u16 *)0x1F800100 = 0;
    *(u16 *)0x1F800102 = 0;
    *(u16 *)0x1F800104 = 0;
    *(u16 *)0x1F800106 = 0;
    *(u16 *)0x1F800108 = 0;
    *(u16 *)0x1F80010A = 0;
    *(u16 *)0x1F80010C = 0;
    *(u16 *)0x1F80010E = 0;
    *(u16 *)0x1F800110 = 0;
    *(u16 *)0x1F800112 = 0;
    *(u16 *)0x1F800114 = 0;
    *(u16 *)0x1F800116 = 0;
    *(s16 *)0x1F8000D8 = PROBE_8004B6AC->x - BEFORE_8004B6AC->x;
    *(s16 *)0x1F8000DA = PROBE_8004B6AC->y - BEFORE_8004B6AC->y;
    *(s16 *)0x1F8000DC = PROBE_8004B6AC->z - BEFORE_8004B6AC->z;
    cells = func_8004B1E0(0x1F8000C0, 0);
again:
    i = cells;
    while (i-- != 0) {
        ((Pos_8004B6AC *)0x1F8000D0)->x = PROBE_8004B6AC->x - BEFORE_8004B6AC->x;
        ((Pos_8004B6AC *)0x1F8000D0)->y = PROBE_8004B6AC->y - BEFORE_8004B6AC->y;
        ((Pos_8004B6AC *)0x1F8000D0)->z = PROBE_8004B6AC->z - BEFORE_8004B6AC->z;
        height = ((s16 *)0x1F800118)[i];
        side = func_80048CEC(height);
        if (side <= 0) {
            hit = 0;
            if (height == func_80048BEC(0x1F8000C0)) {
                base = -((side & 0x1F00) >> 1);
                low = base - 1;
                height = low - *(s16 *)0x1F80012E;
                if (height < (s16)PROBE_8004B6AC->y) {
                    *(u16 *)0x1F800106 = 0;
                    *(u16 *)0x1F800108 = 0;
                    *(u16 *)0x1F80010A = 0;
                    PROBE_8004B6AC->y = height;
                    hit = 1;
                    if (((Pos_8004B6AC *)0x1F8000D0)->y > 0) {
                        *(u8 *)0x1F8000F6 = 0;
                    }
                    break;
                }
                if (side & 0x6000) {
                    high = base - ((side & 0x6000) >> 13) * 0x180 + 1;
                    height = high - *(s16 *)0x1F80012C;
                    if ((s16)PROBE_8004B6AC->y < height) {
                        *(u16 *)0x1F800106 = 0;
                        *(u16 *)0x1F800108 = 0;
                        *(u16 *)0x1F80010A = 0;
                        PROBE_8004B6AC->y = height;
                        hit = 1;
                        break;
                    }
                }
            }
            continue;
        }
        cell = &(*(Cell_8004B6AC **)0x1F80004C)[side];
        model = (Model_8004B6AC *)(cell->model & 0xFFFFFF);
        if (cell->attr & 0xFFF) {
            part = model->turned;
        } else {
            part = model->plain;
        }
        origin.x = cell->x;
        origin.y = cell->y;
        origin.z = cell->z;
        while (part->slabs != 0) {
            box.x0 = origin.x + part->x0;
            box.x1 = origin.x + part->x1;
            box.z0 = origin.z + part->z0;
            box.z1 = origin.z + part->z1;
            slab = part->slabs;
            shape = slab->shape;
            if (shape >= 0x100 || (overlap = D_8008AA24[(shape & 0xF0) >> 4](&box, shape)) == 0) {
                hit = 0;
                part++;
                continue;
            }
            count = part->count;
            do {
                if (!(slab->flags & (flat ^ 0x8000) & 0x8000)) {
                    box.top = origin.y + slab->top;
                    box.bottom = origin.y + slab->bottom;
                    hit = func_8004BDC8(&box, slab->shape, overlap);
                    if (hit != 0) {
                        goto searched;
                    }
                }
                slab++;
            } while (--count != 0);
            part++;
        }
    }
searched:
    if (hit == 0) {
        goto free;
    }
    PROBE_8004B6AC->x += *(u16 *)0x1F800106;
    PROBE_8004B6AC->z += *(u16 *)0x1F80010A;
    PROBE_8004B6AC->y += *(u16 *)0x1F800108;
    *(u16 *)0x1F800106 = *(u16 *)0x1F800100;
    *(u16 *)0x1F800108 = *(u16 *)0x1F800102;
    *(u16 *)0x1F80010A = *(u16 *)0x1F800104;
    *(u16 *)0x1F800112 = *(u16 *)0x1F80010C;
    *(u16 *)0x1F800114 = *(u16 *)0x1F80010E;
    *(u16 *)0x1F800116 = *(u16 *)0x1F800110;
    *(u16 *)0x1F800100 = 0;
    *(u16 *)0x1F800102 = 0;
    *(u16 *)0x1F800104 = 0;
    *(u16 *)0x1F80010C = 0;
    *(u16 *)0x1F80010E = 0;
    *(u16 *)0x1F800110 = 0;
    if (tries++ < 8) {
    goto again;
    }
    return 0x80000000;
free:
    dx = ((Pos_8004B6AC *)arg)->x - (s16)PROBE_8004B6AC->x;
    dz = ((Pos_8004B6AC *)arg)->z - (s16)PROBE_8004B6AC->z;
    dy = ((Pos_8004B6AC *)arg)->y - (s16)PROBE_8004B6AC->y;
    if (dx == 0 && dz == 0 && dy == 0) {
        return 0;
    }
    if (ABS_8004B6AC(dx) > ABS_8004B6AC(dz)) {
        if (ABS_8004B6AC(dx) > ABS_8004B6AC(dy)) {
            side = dx > 0 ? 1 : 2;
        } else {
            side = dy > 0 ? 5 : 6;
        }
    } else {
        if (ABS_8004B6AC(dz) > ABS_8004B6AC(dy)) {
            side = dz > 0 ? 3 : 4;
        } else {
            side = dy > 0 ? 5 : 6;
        }
    }
    if (dx != 0) {
        if (dx > 0) {
            side |= 0x100;
        } else {
            side |= 0x200;
        }
    }
    if (dz != 0) {
        if (dz > 0) {
            side |= 0x400;
        } else {
            side |= 0x800;
        }
    }
    if (dy != 0) {
        if (dy > 0) {
            side |= 0x1000;
        } else {
            side |= 0x2000;
        }
    }
    return side;
#undef ABS_8004B6AC
#undef PROBE_8004B6AC
#undef BEFORE_8004B6AC
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80049470", func_8004BDC8);
/* Moves a box into cell space and reports on which sides of its two diagonals the point lies. */
s32 func_8004E304(s16 *box) {
    typedef struct { u16 v[4]; } Cell_8004E304;
    typedef struct { s16 x, y, z, pad; } Point_8004E304;
    s32 left;
    s32 right;
    s32 near;
    s32 far;
    s32 pointX;
    s32 pointZ;
    s32 a;
    s32 b;
    s32 result;

    left = box[0] -= ((Cell_8004E304 *)0x1F800124)->v[1];
    right = box[1] -= ((Cell_8004E304 *)0x1F800124)->v[0];
    near = box[2] -= ((Cell_8004E304 *)0x1F800124)->v[3];
    far = box[3] -= ((Cell_8004E304 *)0x1F800124)->v[2];
    pointX = ((Point_8004E304 *)0x1F8000C0)->x;
    if (left < pointX && pointX < right) {
        pointZ = ((Point_8004E304 *)0x1F8000C0)->z;
        if (near < pointZ && pointZ < far) {
            a = (pointZ - near) * (right - left) / (far - near);
            b = (far - pointZ) * (right - left) / (far - near);
            *(u16 *)0x1F8000F0 = left;
            *(u16 *)0x1F8000F8 = right;
            *(u16 *)0x1F8000F4 = near;
            *(u16 *)0x1F8000FC = far;
            result = (pointX < left + a) << 1;
            if (pointX < left + b) {
                result |= 1;
            }
            return result + 1;
        }
    }
    return 0;
}

