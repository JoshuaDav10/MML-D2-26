#include "common.h"
#include "rock_neo/obj_work.h"
#include "rock_neo/player_work.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* Lowest y the object can rise to here: the nearest ceiling over a position, taking off its body box.
   Looks at the map cell under the position and the neighbours on its nearer sides; y grows downwards.
   Returns -0x7FFF with no ceiling. Slabs flagged 0x8000 are solid for the player only. A block with
   life left (low 12 bits of attr) uses its first list of slabs, one without life the second. */
s32 Map_ceiling_get(void *pos, void *body_box, s32 id) {
    typedef struct { s16 x, y, z, pad; } Pos_80049470;
    typedef struct { u16 top, bottom, shape, flags; } Slab_80049470;
    typedef struct { u16 x0, x1, z0, z1; Slab_80049470 *slabs; s32 count; } Part_80049470;
    typedef struct { s32 pad; Part_80049470 *turned; Part_80049470 *plain; } Model_80049470;
    typedef struct { u16 x, y, z, attr; u32 model; } Cell_80049470;
    typedef struct { s16 x0, x1, z0, z1, top, bottom; } Box_80049470;
    typedef struct { u16 x, y, z, pad; } Origin_80049470;
    typedef struct { u16 x1, x0, z1, z0, bottom, top; } Margin_80049470;
    extern s32 (*Map_shape_check_tbl[])();
    s32 Obj_class_from_id();
    s32 Map_cell_index_get();
    s32 Map_cell_id_get();
    s32 Map_cells_near_get();
    void Map_body_box_set();
    Box_80049470 box;
    Origin_80049470 origin;
    Cell_80049470 *cell;
    Model_80049470 *model;
    Part_80049470 *part;
    Slab_80049470 *slab;
    s32 count;
    s32 ceiling;
    s32 type;
    s32 height;
    u32 shape;
    s32 player_bit;
    s32 i;

    ceiling = -0x7FFF;
    *(Pos_80049470 *)0x1F8000C0 = *(Pos_80049470 *)pos;
    i = Map_cells_near_get(0x1F8000C0, 0);
    Map_body_box_set(body_box);
    player_bit = (Obj_class_from_id(id) == 0) << 15;
    while (i-- != 0) {
        type = Map_cell_id_get(((s16 *)0x1F800118)[i]);
        if (type <= 0) {
            if (((s16 *)0x1F800118)[i] == Map_cell_index_get(0x1F8000C0)) {
                if (type & 0x6000) {
                    height = -((type & 0x1F00) >> 1) - ((type & 0x6000) >> 13) * 0x180 + 1;
                    height -= *(s16 *)0x1F80012C;
                    if (ceiling < height) {
                        ceiling = height;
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
            if (shape >= 0x100 || Map_shape_check_tbl[(shape & 0xF0) >> 4](&box, shape) == 0) {
                part++;
                continue;
            }
            count = part->count;
            do {
                if (!(slab->flags & (player_bit ^ 0x8000))) {
                    box.top = origin.y + slab->top - ((Margin_80049470 *)0x1F800124)->top;
                    box.bottom = origin.y + slab->bottom - ((Margin_80049470 *)0x1F800124)->bottom;
                    if (box.top < ((Pos_80049470 *)0x1F8000C0)->y && ceiling < box.bottom) {
                        ceiling = box.bottom;
                    }
                }
                slab++;
            } while (--count != 0);
            part++;
        }
    }
    return ceiling;
}

/* Finds the wall ahead of an object: rounds its heading to one of four sides and returns what the wall
   search gives for that side. For the player the angle at 0x116 is taken off the heading first.
   Declared void, but the player's code uses the value left by the call. */
void Obj_wall_ahead_get(void *obj) {
    s32 Obj_class_from_id();
    void Map_wall_find();
    PLAYER_WORK *object = obj;
    s32 turn;

    turn = Obj_class_from_id(object->id);
    if (turn != 0) {
        turn = 0;
    } else {
        turn = (s16)object->yaw_offset;
    }
    Map_wall_find(&object->x, (s32)object->body_box, ((object->heading - turn + 0x200) >> 10) & 3, object->id);
}

/* Coordinate of the nearest wall face on one side of a position: side 0 is -z, 1 is -x, 2 is +z, 3 is +x
   (a z for sides 0 and 2, an x for 1 and 3). The body box widens each slab. Only map blocks in the cell
   under the position and in the neighbours on its nearer sides count; flat floor cells are skipped.
   Trigger slabs (shape 0x100 and up) are not left out here. Returns 0x7FFF or -0x7FFF for no wall. */
s32 Map_wall_find(void *pos, void *body_box, s32 side, s32 id) {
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
    s32 Obj_class_from_id();
    s32 Map_cell_id_get();
    void Map_slab_shape_apply();
    s32 Map_cells_near_get();
    void Map_body_box_set();
    Box_800497CC box;
    Origin_800497CC origin;
    Cell_800497CC *cell;
    Model_800497CC *model;
    Part_800497CC *part;
    Slab_800497CC *slab;
    s32 count;
    s32 wall;
    s32 type;
    s32 player_bit;
    s32 i;

    wall = -0x7FFF;
    if (side & 2) {
        wall = 0x7FFF;
    }
    *PROBE_800497CC = *(Pos_800497CC *)pos;
    i = Map_cells_near_get(0x1F8000C0, 0);
    Map_body_box_set(body_box);
    player_bit = (Obj_class_from_id(id) == 0) << 15;
    while (i-- != 0) {
        type = Map_cell_id_get(((s16 *)0x1F800118)[i]);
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
                if (slab->flags & (player_bit ^ 0x8000)) {
                    slab++;
                    continue;
                }
                box.top = origin.y + slab->top;
                box.bottom = origin.y + slab->bottom;
                Map_slab_shape_apply(&box, slab->shape);
                if (box.top < PROBE_800497CC->y && PROBE_800497CC->y < box.bottom) {
                    switch (side) {
                    case 0:
                        if (wall < box.z1 && PROBE_800497CC->z > box.z0) {
                            wall = box.z1;
                        }
                        break;
                    case 1:
                        if (wall < box.x1 && PROBE_800497CC->x > box.x0) {
                            wall = box.x1;
                        }
                        break;
                    case 2:
                        if (box.z0 < wall && PROBE_800497CC->z < box.z1) {
                            wall = box.z0;
                        }
                        break;
                    case 3:
                        if (box.x0 < wall && PROBE_800497CC->x < box.x1) {
                            wall = box.x0;
                        }
                        break;
                    }
                }
                slab++;
            } while (--count != 0);
            part++;
        }
    }
    return wall;
#undef PROBE_800497CC
#undef MARGIN_800497CC
}

s32 Map_move_check(void *pos, void *from, s32 offset, s32 kind);

/* Map test for an object's move of this frame: from the position at 0x2C to the one at 0x14, with its
   body box (0x78). Declared void, but callers use the hit code that the test leaves. */
void Obj_map_hit_check(OBJ_WORK *obj) {
    Map_move_check(&obj->x, &obj->prev_x, (s32)obj->body_box, obj->id);
}

/* Tests whether a move ends inside the map, without moving anything. Returns 0 when free; 0x80000000
   when x or z wrapped round the edge of the world; 0x40000000 when there is no map cell there; else the
   cell's value in the low half and, for a slab of a map block, the slab's low four flag bits from bit 16. */
s32 Map_move_check(void *pos, void *from, s32 body_box, s32 id) {
    typedef struct { u16 x, y, z, pad; } Pos_80049C54;
    typedef struct { u16 top, bottom, shape, flags; } Slab_80049C54;
    typedef struct { u16 x0, x1, z0, z1; Slab_80049C54 *slabs; s32 count; } Part_80049C54;
    typedef struct { s32 pad; Part_80049C54 *turned; Part_80049C54 *plain; } Model_80049C54;
    typedef struct { u16 x, y, z, attr; u32 model; } Cell_80049C54;
    typedef struct { s16 x0, x1, z0, z1, top, bottom; } Box_80049C54;
    typedef struct { u16 x, y, z, pad; } Origin_80049C54;
#define PROBE_80049C54 ((Pos_80049C54 *)0x1F8000C0)
#define BEFORE_80049C54 ((Pos_80049C54 *)0x1F8000C8)
    extern s32 (*Map_shape_check_tbl[])();
    s32 Obj_class_from_id();
    s32 Map_cell_index_get();
    s32 Map_cell_get();
    s32 Map_cell_id_get();
    void Map_slab_shape_apply();
    s32 Map_cells_near_get();
    void Map_body_box_set();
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
    s32 player_bit;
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
    if (Map_cell_get(0x1F8000C0) == 0) {
        return 0x40000000;
    }
    i = Map_cells_near_get(0x1F8000C0, 1);
    Map_body_box_set(body_box);
    player_bit = (Obj_class_from_id(id) == 0) << 15;
    while (i-- != 0) {
        type = Map_cell_id_get(((s16 *)0x1F800118)[i]);
        if (type <= 0) {
            if (((s16 *)0x1F800118)[i] == Map_cell_index_get(0x1F8000C0)) {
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
            if (shape >= 0x100 || Map_shape_check_tbl[(shape & 0xF0) >> 4](&box, shape) == 0) {
                part++;
                continue;
            }
            count = part->count;
            do {
                flags = slab->flags;
                if (!(flags & (player_bit ^ 0x8000))) {
                    box.top = origin.y + slab->top;
                    box.bottom = origin.y + slab->bottom;
                    Map_slab_shape_apply(&box, slab->shape);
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

/* Shapes a slab of a map block under the probe point (scratchpad 0xC0): for the sloped shapes it moves
   the box's top (shapes 0x10 to 0x13: its bottom) to the height of the slope there, then takes the
   body box's y values off both. Leaves a slope direction, 1 to 8 or 0 for none, at scratchpad 0xFE:
   shapes 8 to 0xB, 0xE and 0x10 to 0x13 give one only when they rise more than they run, the ridges
   (0xC, 0xD) and the corner slopes always. */
void Map_slab_shape_apply(void *box, s32 kind) {
    typedef struct { s16 x0, x1, z0, z1, low, high; } Foot_8004A060;
    typedef struct { s16 x0, x1, z0, z1; u16 highBase, lowBase; } Offset_8004A060;
#define foot ((Foot_8004A060 *)box)
#define BLOCK ((Offset_8004A060 *)0x1F800124)
    s32 slide_dir = 0;
    s32 surface = 0;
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
        surface = low + rise * (z1 - *(s16 *)0x1F8000C4) / run;
        if (surface < bottom) {
            surface = bottom;
        }
        if (run < rise) {
            slide_dir = 1;
        }
        break;
    }
    case 0x9:
    case 0x11: {
        s32 run = z1 - z0;
        s32 rise;

        low -= (high - low) * (BLOCK->z1 - BLOCK->z0) / run;
        rise = high - low;
        surface = low + rise * (*(s16 *)0x1F8000C4 - z0) / run;
        if (surface < bottom) {
            surface = bottom;
        }
        if (run < rise) {
            slide_dir = 2;
        }
        break;
    }
    case 0xA:
    case 0x12: {
        s32 run = x1 - x0;
        s32 rise;

        low -= (high - low) * (BLOCK->x1 - BLOCK->x0) / run;
        rise = high - low;
        surface = low + rise * (*(s16 *)0x1F8000C0 - x0) / run;
        if (surface < bottom) {
            surface = bottom;
        }
        if (run < rise) {
            slide_dir = 3;
        }
        break;
    }
    case 0xB:
    case 0x13: {
        s32 run = x1 - x0;
        s32 rise;

        low -= (high - low) * (BLOCK->x1 - BLOCK->x0) / run;
        rise = high - low;
        surface = low + rise * (x1 - *(s16 *)0x1F8000C0) / run;
        if (surface < bottom) {
            surface = bottom;
        }
        if (run < rise) {
            slide_dir = 4;
        }
        break;
    }
    case 0xC: {
        s32 run = z1 - z0;
        s32 point;

        surface = low + (low - high) - (high - low) * (BLOCK->z1 - BLOCK->z0) / run;
        point = *(s16 *)0x1F8000C4;
        if (z0 + run / 2 < point) {
            foot->low = surface + (high - surface) * (point - z0) / run;
            if (foot->low < low) {
                foot->low = low;
            }
            slide_dir = 2;
        } else {
            foot->low = surface + (high - surface) * (z1 - point) / run;
            if (foot->low < low) {
                foot->low = low;
            }
            slide_dir = 1;
        }
        break;
    }
    case 0xD: {
        s32 run = x1 - x0;
        s32 point;

        surface = low + (low - high) - (high - low) * (BLOCK->x1 - BLOCK->x0) / run;
        point = *(s16 *)0x1F8000C0;
        if (x0 + run / 2 < point) {
            foot->low = surface + (high - surface) * (point - x0) / run;
            if (foot->low < low) {
                foot->low = low;
            }
            slide_dir = 3;
        } else {
            foot->low = surface + (high - surface) * (x1 - point) / run;
            if (foot->low < low) {
                foot->low = low;
            }
            slide_dir = 4;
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

        surface = low + (low - high);
        sector = (point < x0 + near * width / depth) << 1;
        if (point < x0 + far * width / depth) {
            sector |= 1;
        }
        switch (sector) {
        case 0:
            foot->low = surface + (high - surface) * (point - x0) / width;
            if (width < high - low) {
                slide_dir = 3;
            }
            break;
        case 1:
            foot->low = surface + (high - surface) * far / depth;
            if (depth < high - low) {
                slide_dir = 1;
            }
            break;
        case 2:
            foot->low = surface + (high - surface) * near / depth;
            if (depth < high - low) {
                slide_dir = 2;
            }
            break;
        case 3:
            foot->low = surface + (high - surface) * (x1 - point) / width;
            if (width < high - low) {
                slide_dir = 4;
            }
            break;
        }
        break;
    }
    case 0x18:
    case 0x24:
        foot->low = low + (high - low) * ((*(s16 *)0x1F8000C0 - x0) + (z1 - *(s16 *)0x1F8000C4)) / (x1 - x0);
        slide_dir = 5;
        break;
    case 0x25:
        foot->low = high - (high - low) * ((*(s16 *)0x1F8000C0 - x0) + (z1 - *(s16 *)0x1F8000C4)) / (x1 - x0);
        slide_dir = 6;
        break;
    case 0x19:
    case 0x34:
        foot->low = low + (high - low) * ((x1 - *(s16 *)0x1F8000C0) + (z1 - *(s16 *)0x1F8000C4)) / (x1 - x0);
        slide_dir = 7;
        break;
    case 0x35:
        foot->low = high - (high - low) * ((x1 - *(s16 *)0x1F8000C0) + (z1 - *(s16 *)0x1F8000C4)) / (x1 - x0);
        slide_dir = 8;
        break;
    case 0x1A:
    case 0x44:
        foot->low = low + (high - low) * ((*(s16 *)0x1F8000C0 - x0) + (*(s16 *)0x1F8000C4 - z0)) / (x1 - x0);
        slide_dir = 8;
        break;
    case 0x45:
        foot->low = high - (high - low) * ((*(s16 *)0x1F8000C0 - x0) + (*(s16 *)0x1F8000C4 - z0)) / (x1 - x0);
        slide_dir = 7;
        break;
    case 0x1B:
    case 0x54:
        foot->low = low + (high - low) * ((x1 - *(s16 *)0x1F8000C0) + (*(s16 *)0x1F8000C4 - z0)) / (x1 - x0);
        slide_dir = 6;
        break;
    case 0x55:
        foot->low = high - (high - low) * ((x1 - *(s16 *)0x1F8000C0) + (*(s16 *)0x1F8000C4 - z0)) / (x1 - x0);
        slide_dir = 5;
        break;
    }
    if (shape >= 8 && shape < 0xC) {
        foot->low = surface;
    }
    if (shape >= 0x10 && shape < 0x14) {
        foot->high = surface;
    }
    foot->low -= BLOCK->lowBase;
    foot->high -= BLOCK->highBase;
    *(s8 *)0x1F8000FE = slide_dir;
}
#undef BLOCK
#undef foot

#define vel ((Vel_8004AC8C *)arg)
/* Turns a velocity (three s16) away from the sides named by the hit code of the map push-out (bits 0x100
   to 0x2000; floor and ceiling too) and returns 1 if there was any. A hit on both an x and a z side also
   swaps the x and z speeds. */
s32 Vec_map_reflect(void *arg, s32 hit) {
    typedef struct { s16 x, y, z, pad; } Vel_8004AC8C;
    Vel_8004AC8C old;
    s32 bounced;

    bounced = 0;
    if (hit & 0x300) {
        if (hit & 0xC00) {
            bounced = 1;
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
        bounced = 1;
        if (hit & 0x100) {
            vel->x = -__builtin_abs(vel->x);
        } else {
            vel->x = __builtin_abs(vel->x);
        }
    }
    if (hit & 0xC00) {
        bounced = 1;
        if (hit & 0x400) {
            vel->z = -__builtin_abs(vel->z);
        } else {
            vel->z = __builtin_abs(vel->z);
        }
    }
height:
    if (hit & 0x3000) {
        bounced = 1;
        if (hit & 0x1000) {
            vel->y = -__builtin_abs(vel->y);
        } else {
            vel->y = __builtin_abs(vel->y);
        }
    }
    return bounced;
}
#undef vel

/* Mirrors a 12-bit angle according to the x and z sides of a map hit code and returns 1 if it had any.
   No caller found. Each range tests the part of the direction that the mirror keeps, not the part it
   turns round, so some angles that point at the wall are left alone. */
s32 Angle_wall_reflect(u16 *angle, s32 hit_code) {
    s32 heading;
    s32 had_side;

    heading = *angle & 0xFFF;
    had_side = 0;
    if (hit_code & 0x300) {
        had_side = 1;
        if (hit_code & 0x100) {
            if ((u32)(heading - 0x401) < 0x7FF) {
                heading = 0x1000 - heading;
            }
        } else {
            if ((u32)(heading - 0x400) >= 0x801) {
                heading = 0x1000 - heading;
            }
        }
    }
    if (hit_code & 0xC00) {
        had_side = 1;
        if (hit_code & 0x400) {
            if (heading >= 0x801) {
                heading = 0x1800 - heading;
            }
        } else {
            if (heading < 0x800) {
                heading = 0x800 - heading;
            }
        }
    }
    *angle = heading;
    return had_side;
}

/* Direction to slide off the floor under a position, 1 to 8, else 0. Looks for a map block slab flagged
   0x4000 while the player is not airborne (player + 0x74). Gives 0 at once on a flat floor cell at this
   height. The slab's height is not compared with the position. */
s32 Map_slide_dir_get(void *pos) {
    typedef struct { s16 x, y, z, pad; } Pos_8004AF28;
    typedef struct { u16 top, bottom, shape, flags; } Slab_8004AF28;
    typedef struct { u16 x0, x1, z0, z1; Slab_8004AF28 *slabs; s32 count; } Part_8004AF28;
    typedef struct { s32 pad; Part_8004AF28 *turned; Part_8004AF28 *plain; } Model_8004AF28;
    typedef struct { u16 x, y, z, attr; u32 model; } Cell_8004AF28;
    typedef struct { s16 x0, x1, z0, z1, top, bottom; } Box_8004AF28;
    typedef struct { u16 x, y, z, pad; } Origin_8004AF28;
    extern s32 (*Map_shape_check_tbl[])();
    extern u8 Player_work[];
    s32 Map_cell_index_get();
    s32 Map_cell_id_get();
    void Map_slab_shape_apply();
    s32 Map_cells_near_get();
    Box_8004AF28 box;
    Origin_8004AF28 origin;
    Cell_8004AF28 *cell;
    Model_8004AF28 *model;
    Part_8004AF28 *part;
    Slab_8004AF28 *slab;
    s32 count;
    s32 type;
    s32 height;
    s32 slide_dir;
    s32 i;

    *(Pos_8004AF28 *)0x1F8000C0 = *(Pos_8004AF28 *)pos;
    i = Map_cells_near_get(0x1F8000C0, 0);
    *(s32 *)0x1F800124 = 0;
    *(s32 *)0x1F800128 = 0;
    *(s32 *)0x1F80012C = 0;
    while (i-- != 0) {
        type = Map_cell_id_get(((s16 *)0x1F800118)[i]);
        if (type <= 0) {
            if (((s16 *)0x1F800118)[i] == Map_cell_index_get(0x1F8000C0)) {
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
            if (Map_shape_check_tbl[(slab->shape & 0xF0) >> 4](&box, slab->shape) == 0) {
                part++;
                continue;
            }
            count = part->count;
            do {
                box.top = origin.y + slab->top;
                box.bottom = origin.y + slab->bottom;
                Map_slab_shape_apply(&box, slab->shape);
                if ((slab->flags & 0x4000) && ((PLAYER_WORK *)Player_work)->airborne == 0) {
                    slide_dir = *(s8 *)0x1F8000FE;
                    if (slide_dir != 0) {
                        return slide_dir;
                    }
                }
                slab++;
            } while (--count != 0);
            part++;
        }
    }
    return 0;
}

/* Lists the map cells under a position and its neighbours toward the nearer x and z edges (up to four)
   at scratchpad 0x118, one entry for each map block, and returns how many. Empty cells are listed only
   when keepEmpty is set. Stops at the first of the four that is outside the grid. */
s32 Map_cells_near_get(s16 *pos, s32 keepEmpty) {
    typedef struct {
        u16 x;
        u16 z;
    } Corner_8004B1E0;
    s32 Map_cell_id_get();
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
        type = Map_cell_id_get(cell);
        if (type != 0 || keepEmpty != 0) {
            j = 0;
            found = 0;
            for (; j < count; j++) {
                if (type > 0 && type == Map_cell_id_get(cells[j])) {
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

/* Puts a body box (six s16: x0 x1 z0 z1 y0 y1) at scratchpad 0x124 for the map tests; zeros for none. */
void Map_body_box_set(s32 *body_box) {
    if (body_box != 0) {
        do { *(s32 *)0x1F800124 = body_box[0]; } while (0);
        do { *(s32 *)0x1F800128 = body_box[1]; } while (0);
        *(s32 *)0x1F80012C = body_box[2];
    } else {
        *(s32 *)0x1F800124 = 0;
        *(s32 *)0x1F800128 = 0;
        *(s32 *)0x1F80012C = 0;
    }
}

/* Moves an object against the map: after the push-out, takes the corrected position on each axis that
   was hit and updates airborne (0x74), unless that is 2. Velocity is left alone. If it could not get
   free, the player loses x and z movement (and, when airborne, its fall); any other object goes back to
   last frame's position. Returns the hit code. */
s32 Obj_map_collide(void *obj) {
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
        Speed_8004B414 pos_fine;
        Vec_8004B414 prev;
        Speed_8004B414 prev_fine;
        s16 vel_x;
        s16 vel_y;
        s16 vel_z;
        u8 pad4A[0x2A];
        s8 airborne;
        u8 pad75[3];
        s32 body_box;
    } Actor_8004B414;
    void Map_body_box_set();
    s32 Obj_class_from_id();
    s32 Map_push_out();
    s32 player_bit;
    s32 hit;
#define actor ((Actor_8004B414 *)obj)

    Map_body_box_set(actor->body_box);
    player_bit = (Obj_class_from_id(actor->kind) == 0) << 15;
    hit = Map_push_out(&actor->pos, &actor->prev, actor->airborne, player_bit);
    if (hit != 0) {
        if (hit > 0) {
            if (hit & 0x300) {
                Vec_8004B414 *fix = (Vec_8004B414 *)0x1F8000C0;

                actor->pos.x = fix->x;
                actor->pos_fine.x = fix->x << 16;
            }
            if (hit & 0xC00) {
                actor->pos.z = ((Vec_8004B414 *)0x1F8000C0)->z;
                actor->pos_fine.z = ((Vec_8004B414 *)0x1F8000C0)->z << 16;
            }
            if (hit & 0x3000) {
                actor->pos.y = ((Vec_8004B414 *)0x1F8000C0)->y;
                actor->pos_fine.y = ((Vec_8004B414 *)0x1F8000C0)->y << 16;
            }
            if (actor->airborne != 2) {
                actor->airborne = *(u8 *)0x1F8000F6;
            }
        } else {
            if (player_bit != 0) {
                actor->vel_z = 0;
                actor->vel_x = 0;
                actor->pos.x = actor->prev.x;
                actor->pos.z = actor->prev.z;
                actor->pos_fine.x = actor->prev_fine.x;
                actor->pos_fine.z = actor->prev_fine.z;
                if (actor->airborne != 0) {
                    actor->airborne = 0;
                    actor->vel_y = 0;
                    actor->pos.y = actor->prev.y;
                    actor->pos_fine.y = actor->prev_fine.y;
                }
            } else {
                actor->pos = actor->prev;
                actor->pos_fine = actor->prev_fine;
            }
        }
    }
    return hit;
#undef actor
}

/* The map push-out for a bare pair of points: corrects the new position (three s16) on each axis that
   was hit, or sets it back to the previous one if it could not get free. Returns the hit code.
   Slabs that only the player hits are passed through. */
s32 Vec_map_collide(void *pos_arg, void *prev_arg, s32 airborne, s32 *body_box) {
    typedef struct {
        s16 x;
        s16 y;
        s16 z;
        s16 pad;
    } Vec_8004B5CC;
    void Map_body_box_set();
    s32 Map_push_out();
    Vec_8004B5CC *pos = pos_arg;
    Vec_8004B5CC *prev = prev_arg;
    s32 hit;

    Map_body_box_set(body_box);
    hit = Map_push_out(pos, prev, airborne, 0);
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
            *pos = *prev;
        }
    }
    return hit;
}

/* Pushes a moved position out of the map, testing again after each contact up to eight more times.
   Returns 0 when it did not move, 0x80000000 when it could not get free, else the main direction it
   was pushed back from (1/2 = +x/-x, 3/4 = +z/-z, 5/6 = +y/-y) plus a bit per axis and way (0x100 to
   0x2000). Corrected position at scratchpad 0xC0, airborne byte at 0xF6. */
s32 Map_push_out(void *pos, void *from, s32 airborne, s32 player_bit) {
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
    extern s32 (*Map_shape_check_tbl[])();
    s32 Map_cell_index_get();
    s32 Map_cell_id_get();
    s32 Map_slab_push_out();
    s32 Map_cells_near_get();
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
    *PROBE_8004B6AC = *(UPos_8004B6AC *)pos;
    *(u8 *)0x1F8000F6 = airborne;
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
    cells = Map_cells_near_get(0x1F8000C0, 0);
again:
    i = cells;
    while (i-- != 0) {
        ((Pos_8004B6AC *)0x1F8000D0)->x = PROBE_8004B6AC->x - BEFORE_8004B6AC->x;
        ((Pos_8004B6AC *)0x1F8000D0)->y = PROBE_8004B6AC->y - BEFORE_8004B6AC->y;
        ((Pos_8004B6AC *)0x1F8000D0)->z = PROBE_8004B6AC->z - BEFORE_8004B6AC->z;
        height = ((s16 *)0x1F800118)[i];
        side = Map_cell_id_get(height);
        if (side <= 0) {
            hit = 0;
            if (height == Map_cell_index_get(0x1F8000C0)) {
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
            if (shape >= 0x100 || (overlap = Map_shape_check_tbl[(shape & 0xF0) >> 4](&box, shape)) == 0) {
                hit = 0;
                part++;
                continue;
            }
            count = part->count;
            do {
                if (!(slab->flags & (player_bit ^ 0x8000) & 0x8000)) {
                    box.top = origin.y + slab->top;
                    box.bottom = origin.y + slab->bottom;
                    hit = Map_slab_push_out(&box, slab->shape, overlap);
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
    dx = ((Pos_8004B6AC *)pos)->x - (s16)PROBE_8004B6AC->x;
    dz = ((Pos_8004B6AC *)pos)->z - (s16)PROBE_8004B6AC->z;
    dy = ((Pos_8004B6AC *)pos)->y - (s16)PROBE_8004B6AC->y;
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

/* Collides the moved point (scratchpad) with one slab of a map block, by the low byte of its shape: blocks,
   one-way blocks, walls on a diagonal, slopes, ridges, a pyramid and sloped ceilings. Moves the point out or onto
   the surface and returns 1 on contact; shapes 0, 0x20, 0x30, 0x40 and 0x50 only report, and 0x60 and up have no
   case and never touch. y grows downwards. box is x0, x1, z0, z1, top, bottom. Two pyramid faces mix up axes or
   signs (room, cases 0 and 2). */
s32 Map_slab_push_out(s16 *box, s32 kind) {
    typedef struct {
        s16 x;
        s16 y;
        s16 z;
        s16 pad;
    } Vec_8004BDC8;
    s32 Map_push_smallest();
    s32 Map_push_side_z();
    s32 Map_push_side_x();
    s32 Map_push_slant();
    s32 Map_push_diagonal();
/* The collision scratchpad: corrected position, previous position, move, box to leave, what undoes the push of the
   contact before (PUSH, WANT) and the body box. */
#define POS ((Vec_8004BDC8 *)0x1F8000C0)
#define PREV ((Vec_8004BDC8 *)0x1F8000C8)
#define MOVE ((Vec_8004BDC8 *)0x1F8000D0)
#define DIR_X (*(s16 *)0x1F8000D8)
#define DIR_Z (*(s16 *)0x1F8000DC)
#define LOW ((Vec_8004BDC8 *)0x1F8000F0)
#define HIGH ((Vec_8004BDC8 *)0x1F8000F8)
/* 0 while on the ground. */
#define AIRBORNE (*(s8 *)0x1F8000F6)
/* Storing 0x100 clears AIRBORNE and marks a landing in the byte after it. */
#define AIR_WORD (*(s16 *)0x1F8000F6)
#define SIDES (*(s8 *)0x1F8000FF)
#define PUSH ((Vec_8004BDC8 *)0x1F800106)
#define WANT ((Vec_8004BDC8 *)0x1F800112)
#define PAD_X0 (*(s16 *)0x1F800124)
#define PAD_X1 (*(s16 *)0x1F800126)
#define PAD_Z0 (*(s16 *)0x1F800128)
#define PAD_Z1 (*(s16 *)0x1F80012A)
#define PAD_Y0 (*(s16 *)0x1F80012C)
#define PAD_Y1 (*(s16 *)0x1F80012E)
#define IN_RANGE (roof < POS->y && POS->y < base)
#define SET_RANGE LOW->y = roof; HIGH->y = base
#define STOP PUSH->x = 0; PUSH->y = 0; PUSH->z = 0
#define LAND if (MOVE->y >= 0) { AIR_WORD = 0x100; }
    s32 surface = 0;
    s32 axis = 0;
    s32 hit = 0;
    u16 shape = kind &= 0xFF;
    s32 x0 = box[0];
    s32 x1 = box[1];
    s32 z0 = box[2];
    s32 z1 = box[3];
    s32 roof = box[4] - PAD_Y1;
    s32 base = box[5] - PAD_Y0;
    s32 top = box[4];
    s32 bottom = box[5];
    s32 first = top;
    s32 room;
    s32 shift;
    s32 span;

    switch ((u16)kind) {
    /* Plain block: only reports. */
    case 0:
    case 0x20:
    case 0x30:
    case 0x40:
    case 0x50:
        if (roof < POS->y && POS->y < base) {
            return 1;
        }
        return 0;
    /* Solid block: a small step up lands on it, anything else is pushed out. */
    case 1:
        if (IN_RANGE) {
            hit = 1;
            SET_RANGE;
            if (AIRBORNE == 0 && POS->y - roof < 8 && SIDES == 0) {
                POS->y = roof;
                AIR_WORD = 0x100;
                STOP;
            } else if (Map_push_smallest(POS, PREV, 1)) {
                LAND
                STOP;
            }
        }
        break;
    case 2:
        if (IN_RANGE) {
            hit = 1;
            SET_RANGE;
            if (Map_push_smallest(POS, PREV, 0)) {
                LAND
                STOP;
            }
        }
        break;
    case 3:
        if (IN_RANGE) {
            hit = 1;
            SET_RANGE;
            if (MOVE->y >= 0 || AIRBORNE == 0) {
                POS->y = roof;
                AIR_WORD = 0x100;
                STOP;
            } else if (Map_push_smallest(POS, PREV, 3)) {
                STOP;
            }
        }
        break;
    /* Block that carries the position to its underside. */
    case 15:
        if (IN_RANGE) {
            hit = 1;
            SET_RANGE;
            POS->y = base;
            STOP;
        }
        break;
    /* Blocks that push out along z only: 4 to low z, 5 to high z. */
    case 4:
    case 5:
        if (IN_RANGE) {
            hit = 1;
            SET_RANGE;
        side_x:
            if (Map_push_side_z(POS, PREV, shape - 4)) {
                LAND
                PUSH->y = 0;
            }
            PUSH->x = 0;
            PUSH->z = 0;
        }
        break;
    /* Blocks that push out along x only: 6 to high x, 7 to low x. */
    case 6:
    case 7:
        if (IN_RANGE) {
            hit = 1;
            SET_RANGE;
        side_z:
            if (Map_push_side_x(POS, PREV, shape - 6)) {
                LAND
                PUSH->y = 0;
            }
            PUSH->x = 0;
            PUSH->z = 0;
        }
        break;
    /* Diagonal walls. */
    case 28:
    case 29:
    case 30:
    case 31:
        if (IN_RANGE) {
            hit = 1;
            SET_RANGE;
            if (Map_push_diagonal(POS, shape - 28)) {
                LAND
                STOP;
            }
        }
        break;
    /* Half boxes with a slanted face. After a push along the axis with the longer reach, push out along the other
       axis; else off the slant. 0x51 and 0x52 take the body box sides of 0x21, not those of their own corner. */
    case 0x21:
    case 0x22:
        if (IN_RANGE) {
            s32 reach;
            s32 pad;
            s32 reachZ;

            hit = 1;
            SET_RANGE;
            reach = DIR_X;
            room = PAD_X1;
            span = x1 - x0;
            if (reach >= 0) {
                reach += room;
            } else {
                reach = room - reach;
            }
            /* do/while (0) here and in the next three shapes does nothing: it keeps this product above the loads below. */
            do { room = reach * span; } while (0);
            reach = DIR_Z;
            pad = PAD_Z0;
            span = z1 - z0;
            if (reach < 0) {
                reach = -reach;
            }
            reach -= pad;
            reachZ = reach * span;
            if (reachZ < room && (SIDES & 1)) {
                shape = 4;
                goto side_x;
            }
            if (room < reachZ && (SIDES & 8)) {
                shape = 6;
                goto side_z;
            }
            goto diagonal;
        }
        break;
    case 0x31:
    case 0x32:
        if (IN_RANGE) {
            s32 reach;
            s32 pad;
            s32 reachZ;

            hit = 1;
            SET_RANGE;
            reach = DIR_X;
            room = PAD_X0;
            span = x1 - x0;
            if (reach < 0) {
                reach = -reach;
            }
            reach -= room;
            do { room = reach * span; } while (0);
            reach = DIR_Z;
            pad = PAD_Z0;
            span = z1 - z0;
            if (reach < 0) {
                reach = -reach;
            }
            reach -= pad;
            reachZ = reach * span;
            if (reachZ < room && (SIDES & 2)) {
                shape = 4;
                goto side_x;
            }
            if (room < reachZ && (SIDES & 8)) {
                shape = 7;
                goto side_z;
            }
            goto diagonal;
        }
        break;
    case 0x41:
    case 0x42:
        if (IN_RANGE) {
            s32 reach;
            s32 pad;
            s32 reachZ;

            hit = 1;
            SET_RANGE;
            reach = DIR_X;
            room = PAD_X1;
            span = x1 - x0;
            if (reach >= 0) {
                reach += room;
            } else {
                reach = room - reach;
            }
            do { room = reach * span; } while (0);
            reach = DIR_Z;
            pad = PAD_Z1;
            span = z1 - z0;
            if (reach >= 0) {
                reach += pad;
            } else {
                reach = pad - reach;
            }
            reachZ = reach * span;
            if (reachZ < room && (SIDES & 1)) {
                shape = 5;
                goto side_x;
            }
            if (room < reachZ && (SIDES & 4)) {
                shape = 6;
                goto side_z;
            }
            goto diagonal;
        }
        break;
    case 0x51:
    case 0x52:
        if (IN_RANGE) {
            s32 reach;
            s32 pad;
            s32 reachZ;

            hit = 1;
            SET_RANGE;
            reach = DIR_X;
            room = PAD_X1;
            span = x1 - x0;
            if (reach >= 0) {
                reach += room;
            } else {
                reach = room - reach;
            }
            do { room = reach * span; } while (0);
            reach = DIR_Z;
            pad = PAD_Z0;
            span = z1 - z0;
            if (reach < 0) {
                reach = -reach;
            }
            reach -= pad;
            reachZ = reach * span;
            if (reachZ < room && (SIDES & 2)) {
                shape = 5;
                goto side_x;
            }
            if (room < reachZ && (SIDES & 4)) {
                shape = 7;
                goto side_z;
            }
            goto diagonal;
        }
        break;
    /* Half boxes that always land the body on top unless it moves up. */
    case 0x23:
    case 0x33:
    case 0x43:
    case 0x53:
        if (IN_RANGE) {
            hit = 1;
            SET_RANGE;
            if (MOVE->y >= 0) {
                POS->y = roof;
                AIR_WORD = 0x100;
            } else {
                goto diagonal;
            }
        }
        break;
    /* Slopes rising along z (8, 9) and x (10, 11). */
    case 8: {
        s32 length;
        s32 rise;
        s16 edge;

        if (AIRBORNE == 0 && (SIDES & 8) && POS->y - roof < 0x20) {
            goto step_up;
        }
        length = z1 - z0;
        top -= (bottom - top) * (PAD_Z1 - PAD_Z0) / length;
        rise = bottom - top;
        room = POS->z - LOW->z;
        surface = top + rise * (z1 - POS->z) / length;
        edge = LOW->z;
        if (surface < first) {
            surface = first;
        }
        shift = length * (bottom - POS->y) / rise;
        if (shift > 0) {
            LOW->z = edge + shift;
        }
        axis = 0x20;
        goto slope;
    }
    case 9: {
        s32 length;
        s32 rise;
        s16 edge;

        if (AIRBORNE == 0 && (SIDES & 4) && POS->y - roof < 0x20) {
            goto step_up;
        }
        length = z1 - z0;
        top -= (bottom - top) * (PAD_Z1 - PAD_Z0) / length;
        rise = bottom - top;
        room = HIGH->z - POS->z;
        surface = top + rise * (POS->z - z0) / length;
        edge = HIGH->z;
        if (surface < first) {
            surface = first;
        }
        shift = length * (bottom - POS->y) / rise;
        if (shift > 0) {
            HIGH->z = edge - shift;
        }
        axis = 0x20;
        goto slope;
    }
    case 10: {
        s32 length;
        s32 rise;
        s16 edge;

        if (AIRBORNE == 0 && (SIDES & 1) && POS->y - roof < 0x20) {
            goto step_up;
        }
        length = x1 - x0;
        top -= (bottom - top) * (PAD_X1 - PAD_X0) / length;
        rise = bottom - top;
        room = HIGH->x - POS->x;
        surface = top + rise * (POS->x - x0) / length;
        edge = HIGH->x;
        if (surface < first) {
            surface = first;
        }
        shift = length * (bottom - POS->y) / rise;
        if (shift > 0) {
            HIGH->x = edge - shift;
        }
        axis = 0x10;
        goto slope;
    }
    case 11: {
        s32 length;
        s32 rise;
        s16 edge;

        if (AIRBORNE == 0 && (SIDES & 2) && POS->y - roof < 0x20) {
            goto step_up;
        }
        length = x1 - x0;
        top -= (bottom - top) * (PAD_X1 - PAD_X0) / length;
        rise = bottom - top;
        room = POS->x - LOW->x;
        surface = top + rise * (x1 - POS->x) / length;
        edge = LOW->x;
        if (surface < first) {
            surface = first;
        }
        shift = length * (bottom - POS->y) / rise;
        if (shift > 0) {
            LOW->x = edge + shift;
        }
        axis = 0x10;
        goto slope;
    }
    /* Ridges along x and along z. */
    case 12: {
        s32 length = z1 - z0;
        s32 rise;
        s32 z;

        top += top - bottom - (bottom - top) * (PAD_Z1 - PAD_Z0) / length;
        z = POS->z;
        rise = bottom - top;
        if (z < z0 + length / 2) {
            surface = top + rise * (z1 - z) / length;
            if (surface < first) {
                surface = first;
            }
            room = length * (bottom - POS->y) / rise;
            if (room > 0) {
                LOW->z += room;
            }
            room = z - LOW->z;
        } else {
            surface = top + rise * (z - z0) / length;
            if (surface < first) {
                surface = first;
            }
            room = length * (bottom - POS->y) / rise;
            if (room > 0) {
                HIGH->z -= room;
            }
            room = HIGH->z - z;
        }
        axis = 0x20;
        goto slope;
    }
    case 13: {
        s32 length = x1 - x0;
        s32 rise;
        s32 at;

        top += top - bottom - (bottom - top) * (PAD_X1 - PAD_X0) / length;
        rise = bottom - top;
        if (x0 + length / 2 < POS->x) {
            surface = top + rise * (POS->x - x0) / length;
            if (surface < first) {
                surface = first;
            }
            room = length * (bottom - POS->y) / rise;
            if (room > 0) {
                HIGH->x -= room;
            }
            at = POS->x;
            room = HIGH->x - at;
        } else {
            surface = top + rise * (x1 - POS->x) / length;
            if (surface < first) {
                surface = first;
            }
            room = length * (bottom - POS->y) / rise;
            if (room > 0) {
                LOW->x += room;
            }
            room = POS->x - LOW->x;
        }
        axis = 0x10;
        goto slope;
    }
    /* Pyramid: four faces, picked by the two diagonals. */
    case 14: {
        s32 z = POS->z;
        s32 lengthX = x1 - x0;
        s32 lengthZ = z1 - z0;
        s32 fromZ = z - z0;
        s32 toZ = z1 - z;
        s32 near = fromZ * lengthX / lengthZ;
        s32 far = toZ * lengthX / lengthZ;
        s32 rise;
        s32 lift;
        s32 at;

        top += top - bottom;
        room = (POS->x < x0 + near) << 1;
        if (POS->x < x0 + far) {
            room |= 1;
        }
        switch (room) {
        case 0:
            rise = bottom - top;
            lift = rise * (POS->x - x0) / lengthX;
            room = lengthX * (bottom - POS->y) / rise;
            surface = top + lift;
            if (room > 0) {
                HIGH->x -= room;
            }
            at = POS->z;
            room = HIGH->x - at;
            axis = 0x10;
            break;
        case 1:
            rise = bottom - top;
            lift = rise * toZ / lengthZ;
            room = lengthZ * (bottom - POS->y) / rise;
            surface = top + lift;
            if (room > 0) {
                LOW->z += room;
            }
            room = z - LOW->z;
            axis = 0x20;
            break;
        case 2:
            rise = bottom - top;
            lift = rise * fromZ / lengthZ;
            room = lengthZ * (bottom - POS->y) / rise;
            surface = top + lift;
            if (room > 0) {
                HIGH->z -= room;
            }
            room = z + HIGH->z;
            axis = 0x20;
            break;
        case 3:
            rise = bottom - top;
            lift = rise * (x1 - POS->x) / lengthX;
            room = lengthX * (bottom - POS->y) / rise;
            surface = top + lift;
            if (room > 0) {
                LOW->x += room;
            }
            room = POS->x - LOW->x;
            axis = 0x10;
            break;
        }
        goto slope;
    }
    /* Sloped ceilings along z (16, 17) and x (18, 19). */
    case 16: {
        s32 length = z1 - z0;

        top += (bottom - top) * (PAD_Z1 - PAD_Z0) / length;
        surface = top + (bottom - top) * (z1 - POS->z) / length;
        if (surface > bottom) {
            surface = bottom;
        }
        goto ceiling;
    }
    case 17: {
        s32 length = z1 - z0;

        top += (bottom - top) * (PAD_Z1 - PAD_Z0) / length;
        surface = top + (bottom - top) * (POS->z - z0) / length;
        if (surface > bottom) {
            surface = bottom;
        }
        goto ceiling;
    }
    case 18: {
        s32 length = x1 - x0;

        top += (bottom - top) * (PAD_X1 - PAD_X0) / length;
        surface = top + (bottom - top) * (POS->x - x0) / length;
        if (surface > bottom) {
            surface = bottom;
        }
        goto ceiling;
    }
    case 19: {
        s32 length = x1 - x0;

        top += (bottom - top) * (PAD_X1 - PAD_X0) / length;
        surface = top + (bottom - top) * (x1 - POS->x) / length;
        if (surface > bottom) {
            surface = bottom;
        }
        goto ceiling;
    }
    /* Corner slopes. Types 24 to 27 leave the swept box alone. */
    case 24:
    case 0x24: {
        s32 length;
        s32 rise;
        s32 drop;
        s32 roomX;
        s32 roomZ;
        s16 edgeX;
        s16 edgeZ;

        if (AIRBORNE == 0 && (SIDES & 9) && POS->y - roof < 0x20) {
            goto step_up;
        }
        edgeZ = LOW->z;
        edgeX = HIGH->x;
        roomZ = POS->z - edgeZ;
        roomX = edgeX - POS->x;
        room = roomX < roomZ ? roomX : roomZ;
        rise = bottom - top;
        length = x1 - x0;
        surface = top + rise * ((POS->x - x0) + (z1 - POS->z)) / length;
        if (shape != 24) {
            drop = bottom - POS->y;
            shift = length * drop / rise;
            if (shift > 0) {
                HIGH->x = edgeX - shift;
            }
            shift = (z1 - z0) * drop / rise;
            if (shift > 0) {
                LOW->z = edgeZ + shift;
            }
        }
        axis = 0x30;
        goto slope;
    }
    case 0x25: {
        s32 length;
        s32 rise;
        s32 drop;
        s32 roomX;
        s32 roomZ;
        s16 edgeX;
        s16 edgeZ;

        if (AIRBORNE == 0 && (SIDES & 6) && POS->y - roof < 0x20) {
            goto step_up;
        }
        edgeZ = LOW->z;
        edgeX = HIGH->x;
        roomZ = POS->z - edgeZ;
        roomX = edgeX - POS->x;
        room = roomX < roomZ ? roomX : roomZ;
        rise = bottom - top;
        length = x1 - x0;
        surface = bottom - rise * ((POS->x - x0) + (z1 - POS->z)) / length;
        drop = bottom - POS->y;
        shift = length * drop / rise;
        if (shift > 0) {
            HIGH->x = edgeX - shift;
        }
        shift = (z1 - z0) * drop / rise;
        if (shift > 0) {
            LOW->z = edgeZ + shift;
        }
        axis = 0x30;
        goto slope;
    }
    case 25:
    case 0x34: {
        s32 length;
        s32 rise;
        s32 drop;
        s32 roomX;
        s32 roomZ;
        s16 edgeX;
        s16 edgeZ;

        if (AIRBORNE == 0 && (SIDES & 0xa) && POS->y - roof < 0x20) {
            goto step_up;
        }
        edgeZ = LOW->z;
        edgeX = LOW->x;
        roomZ = POS->z - edgeZ;
        roomX = POS->x - edgeX;
        room = roomX < roomZ ? roomX : roomZ;
        rise = bottom - top;
        length = x1 - x0;
        surface = top + rise * ((x1 - POS->x) + (z1 - POS->z)) / length;
        if (shape != 25) {
            drop = bottom - POS->y;
            shift = length * drop / rise;
            if (shift > 0) {
                LOW->x = edgeX + shift;
            }
            shift = (z1 - z0) * drop / rise;
            if (shift > 0) {
                LOW->z = edgeZ + shift;
            }
        }
        axis = 0x30;
        goto slope;
    }
    case 0x35: {
        s32 length;
        s32 rise;
        s32 drop;
        s32 roomX;
        s32 roomZ;
        s16 edgeX;
        s16 edgeZ;

        if (AIRBORNE == 0 && (SIDES & 5) && POS->y - roof < 0x20) {
            goto step_up;
        }
        edgeZ = LOW->z;
        edgeX = LOW->x;
        roomZ = POS->z - edgeZ;
        roomX = POS->x - edgeX;
        room = roomX < roomZ ? roomX : roomZ;
        rise = bottom - top;
        length = x1 - x0;
        surface = bottom - rise * ((x1 - POS->x) + (z1 - POS->z)) / length;
        drop = bottom - POS->y;
        shift = length * drop / rise;
        if (shift > 0) {
            LOW->x = edgeX + shift;
        }
        shift = (z1 - z0) * drop / rise;
        if (shift > 0) {
            LOW->z = edgeZ + shift;
        }
        axis = 0x30;
        goto slope;
    }
    case 26:
    case 0x44: {
        s32 length;
        s32 rise;
        s32 drop;
        s32 roomX;
        s32 roomZ;
        s16 edgeX;
        s16 edgeZ;

        if (AIRBORNE == 0 && (SIDES & 5) && POS->y - roof < 0x20) {
            goto step_up;
        }
        edgeZ = HIGH->z;
        edgeX = HIGH->x;
        roomZ = edgeZ - POS->z;
        roomX = edgeX - POS->x;
        room = roomX < roomZ ? roomX : roomZ;
        rise = bottom - top;
        length = x1 - x0;
        surface = top + rise * ((POS->x - x0) + (POS->z - z0)) / length;
        if (shape != 26) {
            drop = bottom - POS->y;
            shift = length * drop / rise;
            if (shift > 0) {
                HIGH->x = edgeX - shift;
            }
            shift = (z1 - z0) * drop / rise;
            if (shift > 0) {
                HIGH->z = edgeZ - shift;
            }
        }
        axis = 0x30;
        goto slope;
    }
    case 0x45: {
        s32 length;
        s32 rise;
        s32 drop;
        s32 roomX;
        s32 roomZ;
        s16 edgeX;
        s16 edgeZ;

        if (AIRBORNE == 0 && (SIDES & 0xa) && POS->y - roof < 0x20) {
            goto step_up;
        }
        edgeZ = HIGH->z;
        edgeX = HIGH->x;
        roomZ = edgeZ - POS->z;
        roomX = edgeX - POS->x;
        room = roomX < roomZ ? roomX : roomZ;
        rise = bottom - top;
        length = x1 - x0;
        surface = bottom - rise * ((POS->x - x0) + (POS->z - z0)) / length;
        drop = bottom - POS->y;
        shift = length * drop / rise;
        if (shift > 0) {
            HIGH->x = edgeX - shift;
        }
        shift = (z1 - z0) * drop / rise;
        if (shift > 0) {
            HIGH->z = edgeZ - shift;
        }
        axis = 0x30;
        goto slope;
    }
    case 27:
    case 0x54: {
        s32 length;
        s32 rise;
        s32 drop;
        s32 roomX;
        s32 roomZ;
        s16 edgeX;
        s16 edgeZ;

        if (AIRBORNE == 0 && (SIDES & 6) && POS->y - roof < 0x20) {
            goto step_up;
        }
        edgeZ = HIGH->z;
        edgeX = LOW->x;
        roomZ = edgeZ - POS->z;
        roomX = POS->x - edgeX;
        room = roomX < roomZ ? roomX : roomZ;
        rise = bottom - top;
        length = x1 - x0;
        surface = top + rise * ((x1 - POS->x) + (POS->z - z0)) / length;
        if (shape != 27) {
            drop = bottom - POS->y;
            shift = length * drop / rise;
            if (shift > 0) {
                LOW->x = edgeX + shift;
            }
            shift = (z1 - z0) * drop / rise;
            if (shift > 0) {
                HIGH->z = edgeZ - shift;
            }
        }
        axis = 0x30;
        goto slope;
    }
    case 0x55: {
        s32 length;
        s32 rise;
        s32 drop;
        s32 roomX;
        s32 roomZ;
        s16 edgeX;
        s16 edgeZ;

        if (AIRBORNE == 0 && (SIDES & 9) && POS->y - roof < 0x20) {
            goto step_up;
        }
        edgeZ = HIGH->z;
        edgeX = LOW->x;
        roomZ = edgeZ - POS->z;
        roomX = POS->x - edgeX;
        room = roomX < roomZ ? roomX : roomZ;
        rise = bottom - top;
        length = x1 - x0;
        surface = bottom - rise * ((x1 - POS->x) + (POS->z - z0)) / length;
        drop = bottom - POS->y;
        shift = length * drop / rise;
        if (shift > 0) {
            LOW->x = edgeX + shift;
        }
        shift = (z1 - z0) * drop / rise;
        if (shift > 0) {
            HIGH->z = edgeZ - shift;
        }
        axis = 0x30;
        goto slope;
    }
    }
    return hit;

step_up:
    if (IN_RANGE) {
        hit = 1;
        POS->y = roof;
        PUSH->x = WANT->x;
        PUSH->y = 0;
        PUSH->z = WANT->z;
        SIDES = 0x20;
    }
    return hit;

diagonal:
    if (Map_push_slant(POS, (shape >> 4) - 2)) {
        LAND
        STOP;
    }
    return hit;

slope:
    surface -= PAD_Y1;
    if (surface < POS->y && POS->y < base) {
        hit = 1;
        if (AIRBORNE == 0 && POS->y - surface < 0x20 && POS->y - roof < room) {
            POS->y = surface;
            PUSH->y = 0;
        } else {
            LOW->y = surface;
            HIGH->y = base;
            if (Map_push_smallest(POS, PREV, axis | 0x43)) {
                STOP;
            }
            LAND
        }
    }
    return hit;

ceiling:
    surface -= PAD_Y0;
    if (roof < POS->y && POS->y < surface) {
        hit = 1;
        POS->y = surface + 1;
        STOP;
    }
    return hit;
#undef POS
#undef PREV
#undef MOVE
#undef DIR_X
#undef DIR_Z
#undef LOW
#undef HIGH
#undef AIRBORNE
#undef AIR_WORD
#undef SIDES
#undef PUSH
#undef WANT
#undef PAD_X0
#undef PAD_X1
#undef PAD_Z0
#undef PAD_Z1
#undef PAD_Y0
#undef PAD_Y1
#undef IN_RANGE
#undef SET_RANGE
#undef STOP
#undef LAND
}

/* Box test for slab shapes 0x00 to 0x1F: takes the body's margins (scratchpad) off the sides of box and tests the
   point. Returns 0 outside; inside, the quarter between the two diagonals: 1 high x, 2 low z, 3 high z, 4 low x.
   The grown sides are left in scratchpad. */
s32 Map_shape_box_check(s16 *box) {
    typedef struct { u16 v[4]; } Cell_8004E304;
    typedef struct { s16 x, y, z, pad; } Point_8004E304;
    s32 left;
    s32 right;
    s32 near;
    s32 far;
    s32 x;
    s32 z;
    s32 rising;
    s32 falling;
    s32 quarter;

    left = box[0] -= ((Cell_8004E304 *)0x1F800124)->v[1];
    right = box[1] -= ((Cell_8004E304 *)0x1F800124)->v[0];
    near = box[2] -= ((Cell_8004E304 *)0x1F800124)->v[3];
    far = box[3] -= ((Cell_8004E304 *)0x1F800124)->v[2];
    x = ((Point_8004E304 *)0x1F8000C0)->x;
    if (left < x && x < right) {
        z = ((Point_8004E304 *)0x1F8000C0)->z;
        if (near < z && z < far) {
            rising = (z - near) * (right - left) / (far - near);
            falling = (far - z) * (right - left) / (far - near);
            *(u16 *)0x1F8000F0 = left;
            *(u16 *)0x1F8000F8 = right;
            *(u16 *)0x1F8000F4 = near;
            *(u16 *)0x1F8000FC = far;
            quarter = (x < left + rising) << 1;
            if (x < left + falling) {
                quarter |= 1;
            }
            return quarter + 1;
        }
    }
    return 0;
}

