#include "common.h"

/* Keep these routines in link order. */
/* Returns the height of the floor under an object with a box (six s16, or 0 for a
   point). Tests the cells around it until the height settles. A rise below 0 means
   it moves up. Slabs with flag 0x8000 count only for the player's class. */
s32 Map_ground_height_box_get(void *pos, void *offset, s32 rise, s32 kind) {
    typedef struct { s16 x, y, z, pad; } Pos_80048EA4;
    typedef struct { u16 top, bottom, shape, flags; } Slab_80048EA4;
    typedef struct { u16 x0, x1, z0, z1; Slab_80048EA4 *slabs; s32 count; } Part_80048EA4;
    typedef struct { s32 pad; Part_80048EA4 *turned; Part_80048EA4 *plain; } Model_80048EA4;
    typedef struct { u16 x, y, z, attr; u32 model; } Cell_80048EA4;
    typedef struct { s16 x0, x1, z0, z1, top, bottom; } Box_80048EA4;
    typedef struct { u16 x, y, z, pad; } Origin_80048EA4;
    extern s32 (*Map_shape_check_tbl[])();
    s32 Obj_class_from_id();
    s32 Map_cell_index_get();
    s32 Map_cell_id_get();
    void Map_slab_shape_apply();
    s32 Map_cells_near_get();
    void Map_body_box_set();
    Box_80048EA4 box;
    Origin_80048EA4 origin;
    Cell_80048EA4 *cell;
    Model_80048EA4 *model;
    Part_80048EA4 *part;
    Slab_80048EA4 *slab;
    s32 count;
    s32 best;
    s32 type;
    u32 shape;
    s32 height;
    s32 cells;
    s32 flat;
    s32 before;
    s32 i;

    best = 0x7FFF;
    *(Pos_80048EA4 *)0x1F8000C0 = *(Pos_80048EA4 *)pos;
    cells = Map_cells_near_get(0x1F8000C0, 0);
    Map_body_box_set(offset);
    flat = (Obj_class_from_id(kind) == 0) << 15;
    do {
        before = best;
        i = cells;
        while (i-- != 0) {
            type = Map_cell_id_get(((s16 *)0x1F800118)[i]);
            if (type <= 0) {
                if (((s16 *)0x1F800118)[i] == Map_cell_index_get(0x1F8000C0)) {
                    height = ~((type & 0x1F00) >> 1) - *(s16 *)0x1F80012E;
                    if (height < best) {
                        best = height;
                    }
                }
                continue;
            }
            cell = &(*(Cell_80048EA4 **)0x1F80004C)[type];
            model = (Model_80048EA4 *)(cell->model & 0xFFFFFF);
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
                    if (!(slab->flags & (flat ^ 0x8000))) {
                        box.top = origin.y + slab->top;
                        box.bottom = origin.y + slab->bottom;
                        Map_slab_shape_apply(&box, slab->shape);
                        if (rise >= 0) {
                            if (box.top < best) {
                                s32 foot = *(s16 *)0x1F8000C2;

                                if (best < foot) {
                                    foot = best;
                                }
                                if (foot < box.bottom) {
                                    best = box.top;
                                }
                            }
                        } else {
                            if (box.top < best && *(s16 *)0x1F8000C2 < box.bottom) {
                                best = box.top;
                            }
                        }
                    }
                    slab++;
                } while (--count != 0);
                part++;
            }
        }
    } while (best != before);
    return best + *(s16 *)0x1F80012E;
}

/* Returns the floor height at one point: a flat tile's level, or the highest slab
   of the map block there that the point is not below; 0x7FFF when it has none. */
s32 Map_ground_height_get(void *arg) {
    typedef struct { s16 x, y, z, pad; } Pos_8004920C;
    typedef struct { u16 top, bottom, shape, flags; } Slab_8004920C;
    typedef struct { u16 x0, x1, z0, z1; Slab_8004920C *slabs; s32 count; } Part_8004920C;
    typedef struct { s32 pad; Part_8004920C *turned; Part_8004920C *plain; } Model_8004920C;
    typedef struct { u16 x, y, z, attr; u32 model; } Cell_8004920C;
    typedef struct { s16 x0, x1, z0, z1, top, bottom; } Box_8004920C;
    typedef struct { u16 x, y, z, pad; } Origin_8004920C;
    extern s32 (*Map_shape_check_tbl[])();
    s32 Map_cell_get();
    void Map_slab_shape_apply();
    Box_8004920C box;
    Origin_8004920C origin;
    Cell_8004920C *cell;
    Model_8004920C *model;
    Part_8004920C *part;
    Slab_8004920C *slab;
    s32 count;
    s32 best;
    s32 type;

    type = Map_cell_get(arg);
    best = 0x7FFF;
    if (type <= 0) {
        return ~((type & 0x1F00) >> 1);
    }
    *(Pos_8004920C *)0x1F8000C0 = *(Pos_8004920C *)arg;
    cell = &(*(Cell_8004920C **)0x1F80004C)[type];
    model = (Model_8004920C *)(cell->model & 0xFFFFFF);
    if (cell->attr & 0xFFF) {
        part = model->turned;
    } else {
        part = model->plain;
    }
    origin.x = cell->x;
    origin.y = cell->y;
    origin.z = cell->z;
    *(s32 *)0x1F800124 = 0;
    *(s32 *)0x1F800128 = 0;
    *(s32 *)0x1F80012C = 0;
    for (; part->slabs != 0; part++) {
        /* A loop that runs once, probably a macro in the original. It decides register use only. */
        do {
            box.x0 = origin.x + part->x0;
            box.x1 = origin.x + part->x1;
            box.z0 = origin.z + part->z0;
            box.z1 = origin.z + part->z1;
        } while (0);
        slab = part->slabs;
        if (Map_shape_check_tbl[(slab->shape & 0xF0) >> 4](&box, slab->shape) != 0) {
            count = part->count;
            do {
                box.top = origin.y + slab->top;
                box.bottom = origin.y + slab->bottom;
                Map_slab_shape_apply(&box, slab->shape);
                if (box.top < best && *(s16 *)0x1F8000C2 < box.bottom) {
                    best = box.top;
                }
                slab++;
            } while (--count != 0);
        }
    }
    return best;
}

