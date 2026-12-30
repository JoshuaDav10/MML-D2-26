#include "common.h"
#include "memory_map.h"
#include "rock_neo/part_kinds.h"

/* Keep these routines in link order. */
#ifndef gte_SetTransVector
/* Loads a 32-bit x, y, z into the geometry unit's translation registers. */
#define gte_SetTransVector(v)                                                  \
    __asm__ volatile("lw $12, 0(%0)\n"                                          \
                     "lw $13, 4(%0)\n"                                          \
                     "lw $14, 8(%0)\n"                                          \
                     "ctc2 $12, $5\n"                                           \
                     "ctc2 $13, $6\n"                                           \
                     "ctc2 $14, $7"                                            \
                     : : "r"(v) : "$12", "$13", "$14")
#endif
#ifndef gte_ldv0
#define gte_ldv0(v) __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)" : : "r"(v))
#endif
#ifndef gte_rt
/* Rotates and translates vector 0. The _b form leaves out the two wait instructions. */
#define gte_rt() __asm__ volatile("nop\nnop\n.word 0x4A480012")
#endif
#ifndef gte_rt_b
#define gte_rt_b() __asm__ volatile(".word 0x4A480012")
#endif
#ifndef gte_stlvnl
#define gte_stlvnl(v)                                                          \
    __asm__ volatile("swc2 $25, 0(%0)\nswc2 $26, 4(%0)\nswc2 $27, 8(%0)"       \
                     : : "r"(v) : "memory")
#endif

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 range;
} CellPos_80020A4C;

/* Scans the whole map window and passes each filled cell to Map_cell_cull, then draws the floor tiles listed as near.
   Used instead of Map_scan_view when the area's draw mode (0x1F800075) is 1. func_8001782C takes out of the near
   list every map block that is also in the far list. */
void Map_scan_window(void) {
    extern s32 Map_floor_near_count;
    void func_8001782C();
    void Map_cell_cull();
    void Map_floor_near_draw();
    CellPos_80020A4C pos;
    s32 x;
    s32 z;
    s32 startX;
    s32 startZ;
    s32 endX;
    s32 endZ;
    s16 id;

    Map_floor_near_count = 0;
    gte_SetTransVector(0x1F800030);
    startZ = *(u8 *)0x1F800041;
    endZ = *(u8 *)0x1F800043;
    startX = *(u8 *)0x1F800040;
    endX = *(u8 *)0x1F800042;
    pos.range = 0x320;
    for (z = startZ; z < endZ; z++) {
        pos.z = z * 0x200 - 0x7F00;
        for (x = startX; x < endX; x++) {
            pos.x = x * 0x200 - 0x7F00;
            id = (*(s16 **)0x1F800048 + (x - *(u8 *)0x1F800040))[(z - *(u8 *)0x1F800041) * *(u16 *)0x1F800044];
            if (id != 0) {
                Map_cell_cull(x, z, id, &pos);
            }
        }
    }
    func_8001782C(MEM_MAP_SEEN, MEM_MAP_SEEN2);
    Map_floor_near_draw();
}

#ifndef gte_SetTransVector
/* Loads a 32-bit x, y, z into the geometry unit's translation registers. */
#define gte_SetTransVector(v)                                                  \
    __asm__ volatile("lw $12, 0(%0)\n"                                          \
                     "lw $13, 4(%0)\n"                                          \
                     "lw $14, 8(%0)\n"                                          \
                     "ctc2 $12, $5\n"                                           \
                     "ctc2 $13, $6\n"                                           \
                     "ctc2 $14, $7"                                            \
                     : : "r"(v) : "$12", "$13", "$14")
#endif

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 range;
} CellPos_80020BB4;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Angle_80020BB4;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Place_80020BB4;

#define ABS_80020BB4(value) ((value) < 0 ? -(value) : (value))

/* Scans only the map cells the camera can see: a wedge from the eye between yaw - 0x100 and yaw + 0x100, clipped to
   a square ahead of it, then a square around the camera's look-at point. Finally draws the floor tiles listed as near.
   Also sets the far limit at 0x1F800076 from the world scale; flag 4 of 0x1F800078 picks a shorter one. */
void Map_scan_view(void) {
    extern s32 Map_floor_near_count;
    extern s32 Map_far_limit_tbl[];
    extern s32 Map_far_limit_alt_tbl[];
    extern Place_80020BB4 Camera_target;
    extern s16 Camera_rot[];
    s32 rsin();
    s32 rcos();
    void func_8001782C();
    void Map_wedge_scan_x();
    void Map_wedge_scan_z();
    void Map_cell_cull();
    void Map_floor_near_draw();
    CellPos_80020BB4 pos;
    s32 x;
    s32 z;
    s32 startX;
    s32 endX;
    s32 startZ;
    s32 endZ;
    s32 centerX; /* later half the size of the square below the camera */
    s32 centerZ;
    s32 reach; /* later the cell below the camera, then a cell's id */
    s32 left;
    s32 right;
    s32 sinLeft;
    s32 sinRight;
    s32 cosLeft;
    s32 cosRight;

    Map_floor_near_count = 0;
    gte_SetTransVector(0x1F800030);
    if ((*(u8 *)0x1F800078 & 4) && *(u8 *)0x1F800074 < 3) {
        *(s16 *)0x1F800076 = Map_far_limit_alt_tbl[*(u8 *)0x1F800074];
    } else {
        *(s16 *)0x1F800076 = Map_far_limit_tbl[*(u8 *)0x1F800074];
    }

    /* Scan bounds for the wedge: a square centred ahead of the camera. */
    centerX = rsin(Camera_rot[1]);
    centerZ = rcos(Camera_rot[1]);
    if (centerX == 0x1000) {
        centerX = 0xFFF;
    } else if (centerX == -0x1000) {
        centerX = -0xFFF;
    }
    if (centerZ == 0x1000) {
        centerZ = 0xFFF;
    } else if (centerZ == -0x1000) {
        centerZ = -0xFFF;
    }
    reach = ABS_80020BB4(rcos(Camera_rot[0])) * 2;
    centerX = (*(s16 *)0x1F800028 + centerX * reach / 0x1000) / 0x200 + 0x40;
    centerZ = (*(s16 *)0x1F80002C + centerZ * reach / 0x1000) / 0x200 + 0x40;
    reach = ABS_80020BB4(rcos(Camera_rot[0])) / 0x100;
    startX = centerX - reach;
    if (startX < *(u8 *)0x1F800040) {
        startX = *(u8 *)0x1F800040;
    }
    endX = centerX + reach;
    if (endX > *(u8 *)0x1F800042) {
        endX = *(u8 *)0x1F800042;
    }
    startZ = centerZ - reach;
    if (startZ < *(u8 *)0x1F800041) {
        startZ = *(u8 *)0x1F800041;
    }
    endZ = centerZ + reach;
    if (endZ > *(u8 *)0x1F800043) {
        endZ = *(u8 *)0x1F800043;
    }

    /* The square of cells around the camera's look-at point. */
    centerX = ABS_80020BB4(rsin(Camera_rot[0]) / 0x160);
    reach = (Camera_target.x + 0x100) / 0x200;
    *(s16 *)0x1F800100 = reach - centerX + 0x3D;
    if (*(s16 *)0x1F800100 < *(u8 *)0x1F800040) {
        *(s16 *)0x1F800100 = *(u8 *)0x1F800040;
    }
    *(s16 *)0x1F800104 = reach + centerX + 0x43;
    if (*(s16 *)0x1F800104 > *(u8 *)0x1F800042) {
        *(s16 *)0x1F800104 = *(u8 *)0x1F800042;
    }
    reach = (Camera_target.z + 0x100) / 0x200;
    *(s16 *)0x1F800102 = reach - centerX + 0x3D;
    if (*(s16 *)0x1F800102 < *(u8 *)0x1F800041) {
        *(s16 *)0x1F800102 = *(u8 *)0x1F800041;
    }
    *(s16 *)0x1F800106 = reach + centerX + 0x43;
    if (*(s16 *)0x1F800106 > *(u8 *)0x1F800043) {
        *(s16 *)0x1F800106 = *(u8 *)0x1F800043;
    }

    /* The slopes of the two sight lines, 0x100 to each side of the yaw. */
    left = (((Angle_80020BB4 *)Camera_rot)->y - 0x100) & 0xFFF;
    right = (((Angle_80020BB4 *)Camera_rot)->y + 0x100) & 0xFFF;
    sinLeft = rsin(left) + 1;
    sinRight = rsin(right) + 1;
    cosLeft = rcos(left) + 1;
    cosRight = rcos(right) + 1;
    if (!((((Angle_80020BB4 *)Camera_rot)->y - 0x200) & 0x400)) {
        *(s16 *)0x1F800108 = (cosLeft << 12) / -sinLeft;
        *(s16 *)0x1F80010A = (cosRight << 12) / -sinRight;
        Map_wedge_scan_x(startX, endX, startZ, endZ);
    } else {
        *(s16 *)0x1F800108 = (sinLeft << 12) / -cosLeft;
        *(s16 *)0x1F80010A = (sinRight << 12) / -cosRight;
        Map_wedge_scan_z(startX, endX, startZ, endZ);
    }

    startX = *(s16 *)0x1F800100;
    endX = *(s16 *)0x1F800104;
    startZ = *(s16 *)0x1F800102;
    endZ = *(s16 *)0x1F800106;
    pos.range = 0x258;
    for (z = startZ; z < endZ; z++) {
        pos.z = z * 0x200 - 0x7F00;
        for (x = startX; x < endX; x++) {
            pos.x = x * 0x200 - 0x7F00;
            reach = (*(s16 **)0x1F800048 + (x - *(u8 *)0x1F800040))[(z - *(u8 *)0x1F800041) * *(u16 *)0x1F800044];
            if (reach != 0) {
                Map_cell_cull(x, z, reach, &pos);
            }
        }
    }
    func_8001782C(MEM_MAP_SEEN, MEM_MAP_SEEN2);
    Map_floor_near_draw();
}
#undef ABS_80020BB4

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 range;
} CellPos_80021258;

/* Scans the wedge between the two sight lines, column by column, passing each filled cell to Map_cell_cull.
   Cells inside the square around the look-at point are left to the caller. */
void Map_wedge_scan_x(s32 startX, s32 endX, s32 startZ, s32 endZ) {
    extern s16 Camera_rot_y;
    void Map_cell_cull();
    CellPos_80021258 pos;
    s32 x;
    s32 z;
    s32 slopeNear;
    s32 slopeFar;
    s32 steps;
    s32 center;
    s32 first;
    s32 last;
    s32 inner;
    s32 column;
    s32 row;
    s16 id;

    if ((Camera_rot_y - 0x200) & 0x800) {
        slopeNear = *(s16 *)0x1F800108;
        slopeFar = *(s16 *)0x1F80010A;
        steps = (*(s16 *)0x1F800028 + 0x100) / 0x200 - startX + 0x41;
    } else {
        slopeNear = *(s16 *)0x1F80010A;
        slopeFar = *(s16 *)0x1F800108;
        steps = (*(s16 *)0x1F800028 + 0x100) / 0x200 - startX + 0x3E;
    }
    center = (*(s16 *)0x1F80002C + 0x100) / 0x200;
    pos.range = 0x190;
    for (x = startX; x < endX; x++, steps--) {
        first = center + slopeNear * steps / 0x1000 + 0x3D;
        last = center + slopeFar * steps / 0x1000 + 0x42;
        if (first < startZ) {
            first = startZ;
        } else if (first > endZ) {
            first = endZ;
        }
        if (last < startZ) {
            last = startZ;
        } else if (last > endZ) {
            last = endZ;
        }
        inner = x >= *(s16 *)0x1F800100 && x < *(s16 *)0x1F800104;
        z = first;
        pos.x = x * 0x200 - 0x7F00;
        column = x - *(u8 *)0x1F800040;
        row = (z - *(u8 *)0x1F800041) * *(u16 *)0x1F800044;
        for (; z < last; z++) {
            if (!inner || z < *(s16 *)0x1F800102 || z >= *(s16 *)0x1F800106) {
                pos.z = z * 0x200 - 0x7F00;
                id = (*(s16 **)0x1F800048 + column)[row];
                if (id != 0) {
                    Map_cell_cull(x, z, id, &pos);
                }
            }
            column += *(u16 *)0x1F800044;
        }
    }
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 range;
} CellPos_80021548;

/* Scans the wedge between the two sight lines, row by row, passing each filled cell to Map_cell_cull.
   Cells inside the square around the look-at point are left to the caller. */
void Map_wedge_scan_z(s32 startX, s32 endX, s32 startZ, s32 endZ) {
    extern s16 Camera_rot_y;
    void Map_cell_cull();
    CellPos_80021548 pos;
    s32 x;
    s32 z;
    s32 slopeNear;
    s32 slopeFar;
    s32 steps;
    s32 center;
    s32 first;
    s32 last;
    s32 inner;
    s32 column;
    s32 row;
    s16 id;

    if ((Camera_rot_y - 0x200) & 0x800) {
        slopeNear = *(s16 *)0x1F800108;
        slopeFar = *(s16 *)0x1F80010A;
        steps = (*(s16 *)0x1F80002C + 0x100) / 0x200 - startZ + 0x3E;
    } else {
        slopeNear = *(s16 *)0x1F80010A;
        slopeFar = *(s16 *)0x1F800108;
        steps = (*(s16 *)0x1F80002C + 0x100) / 0x200 - startZ + 0x41;
    }
    center = (*(s16 *)0x1F800028 + 0x100) / 0x200;
    pos.range = 0x190;
    for (z = startZ; z < endZ; z++, steps--) {
        first = center + slopeNear * steps / 0x1000 + 0x3D;
        last = center + slopeFar * steps / 0x1000 + 0x42;
        if (first < startX) {
            first = startX;
        } else if (first > endX) {
            first = endX;
        }
        if (last < startX) {
            last = startX;
        } else if (last > endX) {
            last = endX;
        }
        inner = z >= *(s16 *)0x1F800102 && z < *(s16 *)0x1F800106;
        x = first;
        pos.z = z * 0x200 - 0x7F00;
        column = x - *(u8 *)0x1F800040;
        row = (z - *(u8 *)0x1F800041) * *(u16 *)0x1F800044;
        for (; x < last; x++, column++) {
            if (!inner || x < *(s16 *)0x1F800100 || x >= *(s16 *)0x1F800104) {
                pos.x = x * 0x200 - 0x7F00;
                id = (*(s16 **)0x1F800048 + column)[row];
                if (id != 0) {
                    Map_cell_cull(x, z, id, &pos);
                }
            }
        }
    }
}

#ifndef gte_SetTransVector
/* Loads a 32-bit x, y, z into the geometry unit's translation registers. */
#define gte_SetTransVector(v)                                                  \
    __asm__ volatile("lw $12, 0(%0)\n"                                          \
                     "lw $13, 4(%0)\n"                                          \
                     "lw $14, 8(%0)\n"                                          \
                     "ctc2 $12, $5\n"                                           \
                     "ctc2 $13, $6\n"                                           \
                     "ctc2 $14, $7"                                            \
                     : : "r"(v) : "$12", "$13", "$14")
#endif
#ifndef gte_ldv0
#define gte_ldv0(v) __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)" : : "r"(v))
#endif
#ifndef gte_rt
/* Rotates and translates vector 0. The _b form leaves out the two wait instructions. */
#define gte_rt() __asm__ volatile("nop\nnop\n.word 0x4A480012")
#endif
#ifndef gte_rt_b
#define gte_rt_b() __asm__ volatile(".word 0x4A480012")
#endif
#ifndef gte_stlvnl
#define gte_stlvnl(v)                                                          \
    __asm__ volatile("swc2 $25, 0(%0)\nswc2 $26, 4(%0)\nswc2 $27, 8(%0)"       \
                     : : "r"(v) : "memory")
#endif

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 range;
} CellPos_80021834;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 pad;
} CellView_80021834;

typedef struct {
    s16 kind;
    s16 height;
    u8 pad4[8];
} FloorCell_80021834;

/* Tests one map cell against the far limit and the sides of the view. A floor tile (negative id) is drawn at once
   or listed as near; for a map block (positive id, a number in the table at 0x1F80004C) only its bit is set in the
   visible list for far (0x8015BC00) or near (0x8015BD00). */
void Map_cell_cull(s32 x, s32 z, s32 id, CellPos_80021834 *pos) {
    void Map_floor_draw();
    CellView_80021834 view;
    s32 depth;
    s32 reach;

    if (id > 0) {
        pos->y = (*(FloorCell_80021834 **)0x1F80004C)[id].height;
    } else {
        pos->y = -((u32)(id & 0x1F00) >> 1);
    }
    gte_ldv0(pos);
    gte_rt();
    gte_stlvnl(&view);
    depth = view.z;
    reach = depth >> 2;
    if (reach < *(u16 *)0x1F800076) {
        if (reach < 0) {
            reach = 0;
        }
        reach = ((reach * 0x6A) >> 6) + pos->range;
        if (view.x >= -reach && view.x <= reach) {
            if (id < 0) {
                Map_floor_draw(x, z, id & 0xFFFF);
            } else {
                if (depth >= *(u16 *)0x1F800004) {
                    ((u32 *)MEM_MAP_SEEN)[id >> 5] |= 0x80000000 >> (id & 0x1F);
                } else {
                    ((u32 *)MEM_MAP_SEEN2)[id >> 5] |= 0x80000000 >> (id & 0x1F);
                }
            }
        }
    }
}

#ifndef gte_SetTransVector
/* Loads a 32-bit x, y, z into the geometry unit's translation registers. */
#define gte_SetTransVector(v)                                                  \
    __asm__ volatile("lw $12, 0(%0)\n"                                          \
                     "lw $13, 4(%0)\n"                                          \
                     "lw $14, 8(%0)\n"                                          \
                     "ctc2 $12, $5\n"                                           \
                     "ctc2 $13, $6\n"                                           \
                     "ctc2 $14, $7"                                            \
                     : : "r"(v) : "$12", "$13", "$14")
#endif
#ifndef gte_ldv0
#define gte_ldv0(v) __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)" : : "r"(v))
#endif
#ifndef gte_rt
/* Rotates and translates vector 0. The _b form leaves out the two wait instructions. */
#define gte_rt() __asm__ volatile("nop\nnop\n.word 0x4A480012")
#endif
#ifndef gte_rt_b
#define gte_rt_b() __asm__ volatile(".word 0x4A480012")
#endif
#ifndef gte_stlvnl
#define gte_stlvnl(v)                                                          \
    __asm__ volatile("swc2 $25, 0(%0)\nswc2 $26, 4(%0)\nswc2 $27, 8(%0)"       \
                     : : "r"(v) : "memory")
#endif

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 range;
} CellPos_8002196C;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 pad;
} CellView_8002196C;

typedef struct {
    u8 pad00[8];
    s32 shade;
} DrawWork_8002196C;

typedef struct {
    u8 *model;
    s32 unk4;
} CellModel_8002196C;

/* Draws one floor tile (a cell with a negative id: flat, its height in bits 8 to 12 of the id) with a model chosen
   by its distance. A tile right by the camera is instead added to the near list (at most 0x80), which Map_floor_near_draw
   draws later with smaller pieces. */
void Map_floor_draw(s32 x, s32 z, s32 block) {
    /* Entry 32 of the model table, which starts at 0x80139F04. Floor tiles use entries 0 to 31. */
    extern u8 Map_model_list[];
    extern s32 Map_floor_near_count;
    /* The list of near floor tiles starts 8 bytes after this symbol, at 0x800BBE50. */
    extern u32 Hud_stage_gauge_word1C[];
    extern u8 Draw_depth_shade_tbl[];
    void Map_floor_faces_draw();
    CellPos_8002196C pos;
    CellView_8002196C view;
    DrawWork_8002196C *work;
    CELL_MODEL *model;
    s32 depth;
    u16 id = block;
    u32 count;

    pos.x = x * 0x200 - 0x7F00;
    pos.z = z * 0x200 - 0x7F00;
    pos.y = -((u32)(block & 0x1F00) >> 1);
    gte_ldv0(&pos);
    work = (DrawWork_8002196C *)0x1F800130;
    gte_rt_b();
    if ((s32)(id << 24) < 0) {
        model = ((CellModel_8002196C *)(Map_model_list - 0x100))[(block >> 2) & 0x1F].model;
    } else {
        model = (u8 *)MEM_STAGE_STG;
    }
    gte_stlvnl(&view);
    depth = view.z;
    if (depth > 0x1C20) {
        model = model->far_faces;
        id &= 0x7FFF;
    } else if (depth > 0xAF0) {
        model = model->middle_faces;
        id &= 0x7FFF;
    } else if (depth <= 0x400) {
        count = Map_floor_near_count;
        if (count < 0x80) {
            (Hud_stage_gauge_word1C + 2)[count] = (x << 24) | (z << 16) | id;
            Map_floor_near_count = count + 1;
        }
        return;
    } else {
        model = model->near_faces;
    }
    work->shade = Draw_depth_shade_tbl[(view.z / 0x200) & 0x1F] << 16;
    gte_SetTransVector(0x1F80001C);
    Map_floor_faces_draw((u8 *)model + 8, &pos, id);
    gte_SetTransVector(0x1F800030);
}

#ifndef gte_SetTransVector
/* Loads a 32-bit x, y, z into the geometry unit's translation registers. */
#define gte_SetTransVector(v)                                                  \
    __asm__ volatile("lw $12, 0(%0)\n"                                          \
                     "lw $13, 4(%0)\n"                                          \
                     "lw $14, 8(%0)\n"                                          \
                     "ctc2 $12, $5\n"                                           \
                     "ctc2 $13, $6\n"                                           \
                     "ctc2 $14, $7"                                            \
                     : : "r"(v) : "$12", "$13", "$14")
#endif
#ifndef gte_ldv0
#define gte_ldv0(v) __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)" : : "r"(v))
#endif
#ifndef gte_rt
/* Rotates and translates vector 0. The _b form leaves out the two wait instructions. */
#define gte_rt() __asm__ volatile("nop\nnop\n.word 0x4A480012")
#endif
#ifndef gte_rt_b
#define gte_rt_b() __asm__ volatile(".word 0x4A480012")
#endif
#ifndef gte_stlvnl
#define gte_stlvnl(v)                                                          \
    __asm__ volatile("swc2 $25, 0(%0)\nswc2 $26, 4(%0)\nswc2 $27, 8(%0)"       \
                     : : "r"(v) : "memory")
#endif
#ifndef gte_ldv3c
/* Loads three packed vertices, 8 bytes apart. */
#define gte_ldv3c(v)                                                           \
    __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)\nlwc2 $2, 8(%0)\n"        \
                     "lwc2 $3, 12(%0)\nlwc2 $4, 16(%0)\nlwc2 $5, 20(%0)"       \
                     : : "r"(v))
#endif
#ifndef gte_rtpt
/* Projects three vertices, or one vertex. */
#define gte_rtpt() __asm__ volatile("nop\nnop\n.word 0x4A280030")
#define gte_rtps() __asm__ volatile("nop\nnop\n.word 0x4A180001")
#endif
#ifndef gte_nclip
/* Works out which way the projected triangle faces. */
#define gte_nclip() __asm__ volatile("nop\nnop\n.word 0x4B400006")
#define gte_stopz(p) __asm__ volatile("swc2 $24, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_stsxy3_gt3
/* Stores the three projected points into a primitive with 8-byte vertices. */
#define gte_stsxy3_gt3(p)                                                      \
    __asm__ volatile("swc2 $12, 8(%0)\nswc2 $13, 16(%0)\nswc2 $14, 24(%0)"     \
                     : : "r"(p) : "memory")
#define gte_stsxy(p) __asm__ volatile("swc2 $14, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_stsz3
/* Stores the depths of three or four projected points. */
#define gte_stsz3(a, b, c)                                                     \
    __asm__ volatile("swc2 $17, 0(%0)\nswc2 $18, 0(%1)\nswc2 $19, 0(%2)"       \
                     : : "r"(a), "r"(b), "r"(c) : "memory")
#define gte_stsz4(a, b, c, d)                                                  \
    __asm__ volatile("swc2 $16, 0(%0)\nswc2 $17, 0(%1)\nswc2 $18, 0(%2)\n"     \
                     "swc2 $19, 0(%3)"                                         \
                     : : "r"(a), "r"(b), "r"(c), "r"(d) : "memory")
#endif
#ifndef gte_dpcs_b
/* Fades a colour toward the far colour. */
#define gte_ldrgb(p) __asm__ volatile("lwc2 $6, 0(%0)" : : "r"(p))
#define gte_dpcs_b() __asm__ volatile(".word 0x4A780010")
#define gte_strgb(p) __asm__ volatile("swc2 $22, 0(%0)" : : "r"(p) : "memory")
#endif

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 range;
} CellPos_80021B14;

typedef struct {
    u32 tag;
    u32 color;
    u32 point0;
    u32 texture0;
    u32 point1;
    u32 texture1;
    u32 point2;
    u32 texture2;
    u32 point3;
    u32 texture3;
} FacePrim_80021B14;

typedef struct {
    u8 pad00[8];
    u32 paletteStep;
    u32 texture;
    u8 pad10[4];
    u32 color;
    u8 pad18[0x30];
    u32 *order;
    u8 pad4C[4];
    u32 coords[2];
    u8 pad58[0x18];
    CellPos_80021B14 corner[4];
    u32 palette;
    u32 page;
} DrawWork_80021B14;

typedef struct {
    u32 texture;
    u32 steps;
} BlockLook_80021B14;

/* Draws the flat faces of one floor tile: turns and mirrors the corners by the low two bits of id, projects them,
   fades the colour by distance and links each face into the ordering table. */
void Map_floor_faces_draw(u32 *model, CellPos_80021B14 *pos, s32 id) {
    extern BlockLook_80021B14 Map_block_look_tbl[];
    DrawWork_80021B14 *work = (DrawWork_80021B14 *)0x1F800130;
    s32 facing;
    s32 depth0; /* the depths also carry packed vertices and texture coordinates */
    s32 depth1;
    s32 depth2;
    s32 depth3;
    FacePrim_80021B14 *prim;
    u32 *previous;
    u32 *face;
    u32 *coords;
    u32 *order;
    u32 length; /* first the model's texture word, then the primitive's length tag */
    u32 mask; /* first the model's face word, then the 24-bit address mask */
    u32 count;
    u32 info;
    u32 variant;
    u32 step;
    s32 shift;
    s32 baseX;
    s32 baseY;
    s32 baseZ;
    s32 farthest;

    length = model[0];
    mask = model[1];
    count = mask >> 24;
    face = (u32 *)((mask & 0xFFFFFF) + 4);
    coords = (u32 *)(length & 0xFFFFFF);
    shift = (length >> 28) + *(u8 *)0x1F800074;
    if ((s32)(id << 24) < 0) {
        *(u32 *)0x1F80013C = model[-1];
    } else {
        variant = Map_block_look_tbl[(id >> 2) & 0x1F].texture;
        *(u32 *)0x1F800180 = Map_block_look_tbl[(id >> 2) & 0x1F].steps;
        *(u32 *)0x1F80013C = (variant & 0xFFFF0000) | 0x1D;
        variant &= 0xFF;
    }
    mask = 0xFFFFFF;
    work->palette = work->texture & 0xFFFF0000;
    work->page = work->texture << 16;
    baseX = pos->x << *(u8 *)0x1F800074;
    baseY = pos->y << *(u8 *)0x1F800074;
    baseZ = pos->z << *(u8 *)0x1F800074;

    while (count != 0) {
        depth1 = face[0];
        work->corner[0].y = baseY;
        depth2 = face[1];
        count--;
        work->corner[1].y = baseY;
        work->corner[2].y = baseY;
        depth3 = face[2];
        if (id & 1) {
            work->corner[0].z = -((depth1 << 24 >> 24) << shift);
            work->corner[0].x = (depth1 << 8 >> 24) << shift;
            work->corner[1].z = -((depth1 >> 24) << shift);
            work->corner[1].x = (depth2 << 16 >> 24) << shift;
            work->corner[2].z = -((depth2 << 8 >> 24) << shift);
            work->corner[2].x = (depth3 << 24 >> 24) << shift;
            work->corner[3].z = -((depth3 << 16 >> 24) << shift);
            work->corner[3].x = (depth3 >> 24) << shift;
        } else {
            work->corner[0].x = (depth1 << 24 >> 24) << shift;
            work->corner[0].z = (depth1 << 8 >> 24) << shift;
            work->corner[1].x = (depth1 >> 24) << shift;
            work->corner[1].z = (depth2 << 16 >> 24) << shift;
            work->corner[2].x = (depth2 << 8 >> 24) << shift;
            work->corner[2].z = (depth3 << 24 >> 24) << shift;
            work->corner[3].x = (depth3 << 16 >> 24) << shift;
            work->corner[3].z = (depth3 >> 24) << shift;
        }
        if (id & 2) {
            work->corner[0].x = baseX - work->corner[0].x;
            work->corner[0].z = baseZ - work->corner[0].z;
            work->corner[1].x = baseX - work->corner[1].x;
            work->corner[1].z = baseZ - work->corner[1].z;
            work->corner[2].x = baseX - work->corner[2].x;
            work->corner[2].z = baseZ - work->corner[2].z;
        } else {
            work->corner[0].x += baseX;
            work->corner[0].z += baseZ;
            work->corner[1].x += baseX;
            work->corner[1].z += baseZ;
            work->corner[2].x += baseX;
            work->corner[2].z += baseZ;
        }
        gte_ldv3c(&work->corner[0]);
        work->corner[3].y = baseY;
        gte_rtpt();
        if (id & 2) {
            work->corner[3].x = baseX - work->corner[3].x;
            work->corner[3].z = baseZ - work->corner[3].z;
        } else {
            work->corner[3].x += baseX;
            work->corner[3].z += baseZ;
        }
        gte_nclip();
        info = face[-1];
        gte_stopz(&facing);
        if (facing > 0 || ((s32)(info << 1) < 0)) {
            if (facing <= 0) {
                facing = -facing;
            }
            prim = *(FacePrim_80021B14 **)0x1F800070;
            gte_stsxy3_gt3(prim);
            if ((s32)(info << 2) < 0) {
                work->color = (info & 0x3FFFFFF) | 0x24000000;
                gte_stsz3(&depth0, &depth1, &depth2);
                depth3 = depth2;
            } else {
                gte_ldv0(&work->corner[3]);
                gte_rtps();
                work->color = (info & 0x3FFFFFF) | 0x2C000000;
                gte_stsxy(&prim->point3);
                gte_stsz4(&depth0, &depth1, &depth2, &depth3);
            }
            gte_ldrgb(&work->color);
            if ((s32)(info << 3) < 0) {
                work->order = previous;
            } else {
                farthest = depth1 <= depth0 ? depth0 : depth1;
                if (depth2 < depth3) {
                    depth0 = depth3;
                } else {
                    depth0 = depth2;
                }
                if (depth0 < farthest) {
                    depth0 = farthest;
                }
                if ((*(u8 *)0x1F800078 & 1) && baseY >= 0) {
                    work->order = *(u32 **)0x1F80003C + 2000;
                } else {
                    work->order = *(u32 **)0x1F80003C + (depth0 >> 3);
                }
            }
            gte_dpcs_b();
            if ((u32)(id << 24) < 0x80000000) {
                if ((u32)(id << 16) >= 0x80000000) {
                    depth2 = coords[0];
                    depth3 = coords[1];
                    if (count >= 4) {
                        step = ((u8 *)0x1F800180)[7 - count];
                        goto variantReady;
                    }
                } else {
                    depth2 = 0x1F0000;
                    depth3 = 0x1F1F1F00;
                }
                step = variant;
            variantReady:
                step = ((step & 7) << 5) | ((step >> 3) << 13) | ((step & 7) << 21) | ((step >> 3) << 29);
                depth2 += step;
                depth3 += step;
            } else {
                work->coords[0] = depth2 = coords[0];
                work->coords[1] = depth3 = coords[1];
            }
            prim->texture0 = (depth2 & 0xFFFF) | work->palette | work->paletteStep;
            prim->texture1 = ((u32)depth2 >> 16) | work->page;
            prim->texture2 = depth3 & 0xFFFF;
            if ((s32)(info << 2) >= 0) {
                prim->texture3 = (u32)depth3 >> 16;
                length = 0x9000000;
            } else {
                length = 0x7000000;
            }
            if ((s32)(info << 3) < 0) {
                prim->tag = length | *previous;
                *previous = ((u32)prim & mask) | length;
            } else {
                order = work->order;
                prim->tag = length | *order;
                *order = (u32)prim & mask;
            }
            if ((s32)(info << 3) >= 0) {
                previous = &prim->tag;
            }
            gte_strgb(&prim->color);
            face += 4;
            coords += 2;
            *(u32 *)0x1F800070 += sizeof(FacePrim_80021B14);
        } else {
            if ((s32)(info << 3) >= 0) {
                previous = 0;
            }
            face += 4;
            coords += 2;
        }
    }
}

#ifndef gte_SetTransVector
/* Loads a 32-bit x, y, z into the geometry unit's translation registers. */
#define gte_SetTransVector(v)                                                  \
    __asm__ volatile("lw $12, 0(%0)\n"                                          \
                     "lw $13, 4(%0)\n"                                          \
                     "lw $14, 8(%0)\n"                                          \
                     "ctc2 $12, $5\n"                                           \
                     "ctc2 $13, $6\n"                                           \
                     "ctc2 $14, $7"                                            \
                     : : "r"(v) : "$12", "$13", "$14")
#endif
#ifndef gte_ldv0
#define gte_ldv0(v) __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)" : : "r"(v))
#endif
#ifndef gte_rt
/* Rotates and translates vector 0. The _b form leaves out the two wait instructions. */
#define gte_rt() __asm__ volatile("nop\nnop\n.word 0x4A480012")
#endif
#ifndef gte_rt_b
#define gte_rt_b() __asm__ volatile(".word 0x4A480012")
#endif
#ifndef gte_stlvnl
#define gte_stlvnl(v)                                                          \
    __asm__ volatile("swc2 $25, 0(%0)\nswc2 $26, 4(%0)\nswc2 $27, 8(%0)"       \
                     : : "r"(v) : "memory")
#endif

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 range;
} CellPos_800221E0;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 pad;
} CellView_800221E0;

typedef struct {
    u8 pad00[8];
    s32 shade;
} DrawWork_800221E0;

typedef struct {
    u8 *model;
    s32 unk4;
} CellModel_800221E0;

/* Draws the floor tiles listed as right by the camera: each tile's nearest model, through Map_floor_near_faces_draw. */
void Map_floor_near_draw(void) {
    /* Entry 32 of the model table, which starts at 0x80139F04. Floor tiles use entries 0 to 31. */
    extern u8 Map_model_list[];
    extern s32 Map_floor_near_count;
    /* The list of near floor tiles starts 8 bytes after this symbol, at 0x800BBE50. */
    extern u32 Hud_stage_gauge_word1C[];
    extern u8 Draw_depth_shade_tbl[];
    void Map_floor_near_faces_draw();
    CellPos_800221E0 pos;
    CellView_800221E0 view;
    DrawWork_800221E0 *work = (DrawWork_800221E0 *)0x1F800130;
    u32 count = Map_floor_near_count;
    u32 i;
    u32 entry;
    s32 id;
    CELL_MODEL *model;

    for (i = 0; i < count; i++) {
        entry = (Hud_stage_gauge_word1C + 2)[i];
        pos.x = (entry >> 24) * 0x200 - 0x7F00;
        pos.z = ((entry >> 16) & 0xFF) * 0x200 - 0x7F00;
        pos.y = -((entry & 0x1F00) >> 1);
        id = entry & 0xFFFF;
        gte_ldv0(&pos);
        gte_rt();
        if ((s8)id < 0) {
            model = ((CellModel_800221E0 *)(Map_model_list - 0x100))[(entry >> 2) & 0x1F].model;
        } else {
            model = (u8 *)MEM_STAGE_STG;
        }
        model = model->near_faces;
        gte_stlvnl(&view);
        work->shade = Draw_depth_shade_tbl[(view.z / 0x200) & 0x1F] << 16;
        gte_SetTransVector(0x1F80001C);
        Map_floor_near_faces_draw((u8 *)model + 8, &pos, id);
        gte_SetTransVector(0x1F800030);
    }
}

/* The PS1 geometry unit, written as the SDK's inline macros do. */
#ifndef gte_ldv0
#define gte_ldv0(v) __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)" : : "r"(v))
#endif
#ifndef gte_ldv3c
#define gte_ldv3c(v)                                                           \
    __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)\n"                        \
                     "lwc2 $2, 8(%0)\nlwc2 $3, 12(%0)\n"                       \
                     "lwc2 $4, 16(%0)\nlwc2 $5, 20(%0)"                        \
                     : : "r"(v))
#endif
#ifndef gte_ldrgb
#define gte_ldrgb(c) __asm__ volatile("lwc2 $6, 0(%0)" : : "r"(c))
#endif
#ifndef gte_rtps
#define gte_rtps() __asm__ volatile("nop\nnop\n.word 0x4A180001")
#endif
#ifndef gte_rtpt
#define gte_rtpt() __asm__ volatile("nop\nnop\n.word 0x4A280030")
#endif
#ifndef gte_nclip
#define gte_nclip() __asm__ volatile("nop\nnop\n.word 0x4B400006")
#endif
#ifndef gte_dpcs_b
#define gte_dpcs_b() __asm__ volatile(".word 0x4A780010")
#endif
#ifndef gte_stsxy
#define gte_stsxy(p) __asm__ volatile("swc2 $14, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_stsxy3c
#define gte_stsxy3c(p)                                                         \
    __asm__ volatile("swc2 $12, 0(%0)\nswc2 $13, 4(%0)\nswc2 $14, 8(%0)"       \
                     : : "r"(p) : "memory")
#endif
#ifndef gte_stsxy3_ft3
#define gte_stsxy3_ft3(p)                                                      \
    __asm__ volatile("swc2 $12, 8(%0)\nswc2 $13, 16(%0)\nswc2 $14, 24(%0)"     \
                     : : "r"(p) : "memory")
#endif
#ifndef gte_stsz3
#define gte_stsz3(a, b, c)                                                     \
    __asm__ volatile("swc2 $17, 0(%0)\nswc2 $18, 0(%1)\nswc2 $19, 0(%2)"       \
                     : : "r"(a), "r"(b), "r"(c) : "memory")
#endif
#ifndef gte_stsz4
#define gte_stsz4(a, b, c, d)                                                  \
    __asm__ volatile("swc2 $16, 0(%0)\nswc2 $17, 0(%1)\n"                      \
                     "swc2 $18, 0(%2)\nswc2 $19, 0(%3)"                        \
                     : : "r"(a), "r"(b), "r"(c), "r"(d) : "memory")
#endif
#ifndef gte_stopz
#define gte_stopz(p) __asm__ volatile("swc2 $24, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_strgb
#define gte_strgb(c) __asm__ volatile("swc2 $22, 0(%0)" : : "r"(c) : "memory")
#endif

typedef struct { s16 x, y, z, pad; } SVec_8002235C;
typedef struct {
    u32 tag, color, xy0, uv0, xy1, uv1, xy2, uv2, xy3, uv3;
} Packet_8002235C;
typedef struct { u32 texture, steps; } BlockLook_8002235C;
typedef struct {
    u8 pad0[8];
    u32 fade;        /* 0x1F800138 */
    u32 texture;     /* 0x1F80013C */
    u8 pad10[4];
    u32 color;       /* 0x1F800144 */
    u8 pad18[8];
    u32 xy[4];       /* 0x1F800150 */
    u8 pad30[0x18];
    u32 *order;      /* 0x1F800178 */
    u8 pad4C[4];
    u32 uv[2];       /* 0x1F800180 */
    u8 pad58[0x18];
    SVec_8002235C corner[4]; /* 0x1F8001A0 */
    u32 clut;        /* 0x1F8001C0 */
    u32 page;        /* 0x1F8001C4 */
} Scratch_8002235C;

/* The near form of Map_floor_faces_draw: the same flat faces, but for a tile with bit 7 of its id set they are cut up
   by Map_floor_face_split. A back-facing four-cornered one-sided face ends the whole tile (a triangle is only skipped). */
void Map_floor_near_faces_draw(u32 *model, SVec_8002235C *pos, s32 look) {
    extern BlockLook_8002235C Map_block_look_tbl[];
    Packet_8002235C *Map_floor_face_split();
    Scratch_8002235C *scratch = (Scratch_8002235C *)0x1F800130;
    s32 opz;
    s32 depth0;
    s32 depth1; /* the first three words of depth first hold the packed corners */
    s32 depth2; /* later the first two texture coordinates */
    s32 depth3; /* later the last two */
    s32 *face; /* four corners, a byte for each of x and z; the flags are in the word before */
    u32 *uv;
    s32 flags;
    s32 scale;
    s32 x, y, z;
    u32 count;
    u32 tile;
    u32 variant;
    s32 far;
    u32 length; /* first the first word of the model */
    u32 mask;   /* first the second word of the model */
    u32 *order;
    Packet_8002235C *packet;
    Packet_8002235C *last;

    mask = model[1];
    length = model[0];
    count = mask >> 24;
    face = (s32 *)(mask & 0xFFFFFF) + 1;
    uv = (u32 *)(length & 0xFFFFFF);
    scale = (length >> 28) + *(u8 *)0x1F800074;
    if (look << 24 < 0) {
        *(u32 *)0x1F80013C = model[-1];
    } else {
        variant = Map_block_look_tbl[(look >> 2) & 0x1F].texture;
        *(u32 *)0x1F800180 = Map_block_look_tbl[(look >> 2) & 0x1F].steps;
        *(u32 *)0x1F80013C = (variant & 0xFFFF0000) | 0x1D;
        variant &= 0xFF;
    }
    scratch->clut = scratch->texture & 0xFFFF0000;
    scratch->page = scratch->texture << 16;
    x = pos->x << *(u8 *)0x1F800074;
    y = pos->y << *(u8 *)0x1F800074;
    z = pos->z << *(u8 *)0x1F800074;
    mask = 0xFFFFFF;
    while (count != 0) {
        depth1 = face[0];
        scratch->corner[0].y = y;
        depth2 = face[1];
        count--;
        scratch->corner[1].y = y;
        scratch->corner[2].y = y;
        depth3 = face[2];
        if (look & 1) {
            scratch->corner[0].z = -((s8)depth1 << scale);
            scratch->corner[0].x = (s8)(depth1 >> 16) << scale;
            scratch->corner[1].z = -((s8)(depth1 >> 24) << scale);
            scratch->corner[1].x = (s8)(depth2 >> 8) << scale;
            scratch->corner[2].z = -((s8)(depth2 >> 16) << scale);
            scratch->corner[2].x = (s8)depth3 << scale;
            scratch->corner[3].z = -((s8)(depth3 >> 8) << scale);
            scratch->corner[3].x = (s8)(depth3 >> 24) << scale;
        } else {
            scratch->corner[0].x = (s8)depth1 << scale;
            scratch->corner[0].z = (s8)(depth1 >> 16) << scale;
            scratch->corner[1].x = (s8)(depth1 >> 24) << scale;
            scratch->corner[1].z = (s8)(depth2 >> 8) << scale;
            scratch->corner[2].x = (s8)(depth2 >> 16) << scale;
            scratch->corner[2].z = (s8)depth3 << scale;
            scratch->corner[3].x = (s8)(depth3 >> 8) << scale;
            scratch->corner[3].z = (s8)(depth3 >> 24) << scale;
        }
        if (look & 2) {
            scratch->corner[0].x = x - scratch->corner[0].x;
            scratch->corner[0].z = z - scratch->corner[0].z;
            scratch->corner[1].x = x - scratch->corner[1].x;
            scratch->corner[1].z = z - scratch->corner[1].z;
            scratch->corner[2].x = x - scratch->corner[2].x;
            scratch->corner[2].z = z - scratch->corner[2].z;
        } else {
            scratch->corner[0].x += x;
            scratch->corner[0].z += z;
            scratch->corner[1].x += x;
            scratch->corner[1].z += z;
            scratch->corner[2].x += x;
            scratch->corner[2].z += z;
        }
        gte_ldv3c(&scratch->corner[0]);
        scratch->corner[3].y = y;
        gte_rtpt();
        if (look & 2) {
            scratch->corner[3].x = x - scratch->corner[3].x;
            scratch->corner[3].z = z - scratch->corner[3].z;
        } else {
            scratch->corner[3].x += x;
            scratch->corner[3].z += z;
        }
        gte_nclip();
        flags = face[-1];
        gte_stopz(&opz);
        if (opz <= 0) {
            if (!(flags << 1 < 0)) {
                if (flags << 2 < 0) {
                    goto skip;
                }
                break;
            }
            opz = -opz;
        }
        packet = *(Packet_8002235C **)0x1F800070;
        gte_stsxy3_ft3(packet);
        gte_stsxy3c(&scratch->xy[0]);
        if (flags << 2 < 0) {
            scratch->color = (flags & 0x3FFFFFF) | 0x24000000;
            gte_stsz3(&depth0, &depth1, &depth2);
            depth3 = depth2;
        } else {
            gte_ldv0(&scratch->corner[3]);
            gte_rtps();
            scratch->color = (flags & 0x3FFFFFF) | 0x2C000000;
            gte_stsxy(&packet->xy3);
            gte_stsxy(&scratch->xy[3]);
            gte_stsz4(&depth0, &depth1, &depth2, &depth3);
        }
        gte_ldrgb(&scratch->color);
        if (flags << 3 < 0) {
            scratch->order = (u32 *)last;
        } else {
            far = depth1 <= depth0 ? depth0 : depth1;
            if (depth2 < depth3) {
                depth0 = depth3;
            } else {
                depth0 = depth2;
            }
            if (depth0 < far) {
                depth0 = far;
            }
            if ((*(u8 *)0x1F800078 & 1) && y >= 0) {
                scratch->order = *(u32 **)0x1F80003C + 2000;
            } else {
                scratch->order = *(u32 **)0x1F80003C + (depth0 >> 3);
            }
        }
        gte_dpcs_b();
        if ((u32)(look << 24) < 0x80000000) {
            if ((u32)(look << 16) >= 0x80000000) {
                depth2 = uv[0];
                depth3 = uv[1];
                if (count >= 4) {
                    tile = ((u8 *)0x1F800180)[7 - count];
                    goto chosen;
                }
            } else {
                depth2 = 0x1F0000;
                depth3 = 0x1F1F1F00;
            }
            tile = variant;
        chosen:
            tile = ((tile & 7) << 5) | ((tile >> 3) << 13) | ((tile & 7) << 21) | ((tile >> 3) << 29);
            depth2 += tile;
            depth3 += tile;
        } else {
            scratch->uv[0] = depth2 = uv[0];
            scratch->uv[1] = depth3 = uv[1];
            packet = Map_floor_face_split();
            if (!(flags << 3 < 0)) {
                last = packet;
            }
            face += 4;
            uv += 2;
            continue;
        }
        packet->uv0 = (depth2 & 0xFFFF) | scratch->clut | scratch->fade;
        packet->uv1 = ((u32)depth2 >> 16) | scratch->page;
        packet->uv2 = depth3 & 0xFFFF;
        if (!(flags << 2 < 0)) {
            packet->uv3 = (u32)depth3 >> 16;
            length = 0x9000000;
        } else {
            length = 0x7000000;
        }
        if (flags << 3 < 0) {
            packet->tag = length | last->tag;
            last->tag = ((u32)packet & mask) | length;
        } else {
            order = scratch->order;
            packet->tag = length | *order;
            *order = (u32)packet & mask;
        }
        if (!(flags << 3 < 0)) {
            last = packet;
        }
        gte_strgb(&packet->color);
        *(Packet_8002235C **)0x1F800070 += 1;
        goto next;
    skip:
        if (!(flags << 3 < 0)) {
            last = 0;
        }
    next:
        face += 4;
        uv += 2;
    }
}

/* The PS1 geometry unit, written as the SDK's inline macros do. */
#ifndef gte_ldv3c
#define gte_ldv3c(v)                                                           \
    __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)\n"                        \
                     "lwc2 $2, 8(%0)\nlwc2 $3, 12(%0)\n"                       \
                     "lwc2 $4, 16(%0)\nlwc2 $5, 20(%0)"                        \
                     : : "r"(v))
#endif
#ifndef gte_ldsxy3
#define gte_ldsxy3(a, b, c)                                                    \
    __asm__ volatile("mtc2 %0, $12\nmtc2 %2, $14\nmtc2 %1, $13"                \
                     : : "r"(a), "r"(b), "r"(c))
#endif
#ifndef gte_rtpt
#define gte_rtpt() __asm__ volatile("nop\nnop\n.word 0x4A280030")
#endif
#ifndef gte_nclip
#define gte_nclip() __asm__ volatile("nop\nnop\n.word 0x4B400006")
#endif
#ifndef gte_stsxy0
#define gte_stsxy0(p) __asm__ volatile("swc2 $12, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_stsxy1
#define gte_stsxy1(p) __asm__ volatile("swc2 $13, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_stsxy3
#define gte_stsxy3(a, b, c)                                                    \
    __asm__ volatile("swc2 $12, 0(%0)\nswc2 $13, 0(%1)\nswc2 $14, 0(%2)"       \
                     : : "r"(a), "r"(b), "r"(c) : "memory")
#endif
#ifndef gte_stopz
#define gte_stopz(p) __asm__ volatile("swc2 $24, 0(%0)" : : "r"(p) : "memory")
#endif

typedef struct { s16 x, y, z, pad; } SVec_80022A94;
typedef struct { u32 addr : 24, len : 8; } Tag_80022A94;
typedef struct {
    u32 tag, color, xy0, uv0, xy1, uv1, xy2, uv2, xy3, uv3;
} Packet_80022A94;
typedef struct {
    u32 tag, color, xy0, uv0, xy1, uv1, xy2, uv2;
} Triangle_80022A94;
typedef struct {
    u8 pad0[8];
    u32 fade;         /* 0x1F800138 */
    u8 padC[4];
    u32 flatColor;    /* 0x1F800140: for the triangles that fill the seams */
    u32 color;        /* 0x1F800144 */
    u8 pad18[8];
    u32 xy[10];       /* 0x1F800150: four corners, then the points between them */
    u32 *order;       /* 0x1F800178 */
    u8 pad4C[4];
    u16 uv[9];        /* 0x1F800180 */
    u8 pad62[0x2E];
    u32 clut;         /* 0x1F8001C0 */
    u32 page;         /* 0x1F8001C4 */
} Scratch_80022A94;

#define CORNER ((SVec_80022A94 *)0x1F8001A0)
#define UV ((u8 *)0x1F800180)
/* Cuts the near floor tile face held in the scratchpad into four quads, fills the seams with triangles and links them
   all into the ordering table. Returns the last quad's packet. */
Packet_80022A94 *Map_floor_face_split(void) {
    Scratch_80022A94 *scratch = (Scratch_80022A94 *)0x1F800130;
    SVec_80022A94 mid[3];
    s32 opz;
    s32 x02, y02, z02, x13, y13, z13;
    s32 u01, v01, u02, v02, u13, v13, u23, v23;
    s32 a, b, c, d;
    u32 clut;
    s32 end;
    s32 tri;
    u8 *corners; /* point numbers of the four quads, then of the four triangles */
    s32 i;
    Packet_80022A94 **next;
    Triangle_80022A94 **tnext;
    Packet_80022A94 *packet;
    Triangle_80022A94 *last;

    *(u32 *)0x1F800140 = *(u32 *)0x1F800144 & 0xF7FFFFFF;
    mid[0].x = (CORNER[0].x + CORNER[1].x) >> 1;
    mid[0].y = (CORNER[0].y + CORNER[1].y) >> 1;
    mid[0].z = (CORNER[0].z + CORNER[1].z) >> 1;
    x02 = (CORNER[0].x + CORNER[2].x) >> 1;
    y02 = (CORNER[0].y + CORNER[2].y) >> 1;
    z02 = (CORNER[0].z + CORNER[2].z) >> 1;
    x13 = (CORNER[3].x + CORNER[1].x) >> 1;
    y13 = (CORNER[3].y + CORNER[1].y) >> 1;
    z13 = (CORNER[3].z + CORNER[1].z) >> 1;
    mid[1].x = x02;
    mid[1].y = y02;
    mid[1].z = z02;
    mid[2].x = x13;
    mid[2].y = y13;
    mid[2].z = z13;
    gte_ldv3c(mid);
    gte_rtpt();
    mid[0].x = (x02 + x13) >> 1;
    mid[0].y = (y02 + y13) >> 1;
    mid[0].z = (z02 + z13) >> 1;
    mid[1].x = (CORNER[3].x + CORNER[2].x) >> 1;
    mid[1].y = (CORNER[3].y + CORNER[2].y) >> 1;
    mid[1].z = (CORNER[3].z + CORNER[2].z) >> 1;
    gte_stsxy3(0x1F800160, 0x1F800164, 0x1F80016C);
    gte_ldv3c(mid);
    gte_rtpt();
    u01 = (UV[0] + UV[2]) >> 1;
    v01 = (UV[1] + UV[3]) >> 1;
    u02 = (UV[0] + UV[4]) >> 1;
    v02 = (UV[1] + UV[5]) >> 1;
    u13 = (UV[2] + UV[6]) >> 1;
    v13 = (UV[3] + UV[7]) >> 1;
    u23 = (UV[4] + UV[6]) >> 1;
    v23 = (UV[5] + UV[7]) >> 1;
    UV[8] = u01;
    UV[9] = v01;
    UV[10] = u02;
    UV[11] = v02;
    UV[14] = u13;
    UV[15] = v13;
    UV[16] = u23;
    UV[17] = v23;
    UV[12] = (u01 + u23) >> 1;
    UV[13] = (v02 + v13) >> 1;
    gte_stsxy0(0x1F800168);
    gte_stsxy1(0x1F800170);
    corners = (u8 *)0x1F8001D0;
    clut = *(u32 *)0x1F8001C0 | *(u32 *)0x1F800138;
    next = (Packet_80022A94 **)0x1F800070;
    i = 0;
    do {
        a = corners[i + 0];
        b = corners[i + 1];
        c = corners[i + 2];
        d = corners[i + 3];
        packet = (*next)++;
        packet->tag = ((u32)*next & 0xFFFFFF) | 0x9000000;
        packet->xy0 = scratch->xy[a];
        packet->xy1 = scratch->xy[b];
        packet->xy2 = scratch->xy[c];
        packet->xy3 = scratch->xy[d];
        packet->color = scratch->color;
        packet->uv0 = scratch->uv[a] | clut;
        packet->uv1 = scratch->uv[b] | scratch->page;
        packet->uv2 = scratch->uv[c];
        i += 4;
        packet->uv3 = scratch->uv[d];
    } while ((s32)&corners[i] < (s32)&corners[0x10]);
    last = (Triangle_80022A94 *)packet;
    tnext = (Triangle_80022A94 **)0x1F800070;
    i = 0x10;
    do {
        b = corners[i + 0];
        c = corners[i + 1];
        d = corners[i + 2];
        i += 3;
        gte_ldsxy3(scratch->xy[b], scratch->xy[c], scratch->xy[d]);
        gte_nclip();
        gte_stopz(&opz);
        if (opz > 0) {
            last = (*tnext)++;
            last->tag = ((u32)*tnext & 0xFFFFFF) | 0x7000000;
            last->xy0 = scratch->xy[b];
            last->xy1 = scratch->xy[c];
            last->xy2 = scratch->xy[d];
            last->color = scratch->flatColor;
            last->uv0 = scratch->uv[b] | clut;
            last->uv1 = scratch->uv[c] | scratch->page;
            last->uv2 = scratch->uv[d];
        }
    } while (i < 0x1C);
    ((Tag_80022A94 *)last)->addr = ((Tag_80022A94 *)scratch->order)->addr;
    ((Tag_80022A94 *)scratch->order)->addr = (u32)(packet - 3);
    return packet;
}
#undef CORNER
#undef UV

/* Sets up the eleven background layers from an area's table of layer data blocks; a 0 entry leaves its layer as
   it is. Also clears the frame count and the sum of sideways camera movement that scroll the layers, unless the
   area change state Area_change_state is -1 (a change with no fade); then it does nothing at all while a scene runs. */
void Bg_init(u16 **table)
{
    typedef struct { s16 x, y; } Pt_80022FD4;
    typedef struct {
        u8 flags, free; u8 pad02[2];
        s32 scrollX, scrollY; Pt_80022FD4 pixel;
        s32 oldScrollX, oldScrollY; Pt_80022FD4 oldPixel;
        Pt_80022FD4 base;
        s16 speedX, speedY, tilesWide, tilesHigh, clut, page, colorLow, colorHighSlot, blend, pad32;
        u16 *tiles;
    } Layer_80022FD4;
    extern s8 Area_change_state;
    extern u8 Scene_work[];
    extern s32 Bg_frame_count;
    extern s32 Bg_camera_sway_sum;
    extern Layer_80022FD4 Bg_layers[];
    Layer_80022FD4 *layer;
    u16 *data;
    s32 i;

    if (Area_change_state == -1) {
        if (*(u8 *)Scene_work != 0) {
            return;
        }
    } else {
        Bg_frame_count = 0;
        Bg_camera_sway_sum = 0;
    }
    layer = Bg_layers;
    *(u16 ***)0x1F800054 = table;
    for (i = 0; i < 11; i++, layer++) {
        data = (*(u16 ***)0x1F800054)[i];
        if (data != 0) {
            *(u16 *)layer = *data++;
            layer->tilesWide = *data++;
            layer->tilesHigh = *data++;
            layer->page = *data++;
            layer->clut = *data++;
            layer->speedX = *data++;
            layer->speedY = 0;
            layer->base.x = *data++;
            layer->base.y = *data++;
            layer->colorLow = *data++;
            layer->colorHighSlot = *data++;
            layer->blend = *data;
            data += 6;
            layer->tiles = data;
            if (layer->free != 0) {
                layer->oldPixel = layer->base;
                layer->pixel = layer->oldPixel;
                layer->scrollX = layer->oldScrollX = layer->base.x << 16;
                layer->scrollY = layer->oldScrollY = layer->base.y << 16;
            }
        }
    }
}

typedef struct { u32 addr : 24, len : 8; } Tag_80023144;
typedef struct { u32 tag, mode, window; s16 pad[4]; } Mode_80023144;
typedef struct {
    u32 tag, color;
    s16 x, y;
    u32 uv;
    s16 w, h;
} Sprite_80023144;
typedef struct { s16 x, y; } Pixel_80023144;
typedef struct {
    u8 flags;       /* 1: scrolls, 2: is drawn */
    u8 free;        /* scrolls by itself instead of following the camera */
    u8 pad2[2];
    s32 scrollX;    /* 16.16 fixed point */
    s32 scrollY;
    Pixel_80023144 pixel;
    s32 oldScrollX;
    s32 oldScrollY;
    Pixel_80023144 oldPixel;
    s16 baseX;
    s16 baseY;
    s16 speedX;
    s16 speedY;
    s16 tilesWide;  /* map size in 32-pixel tiles */
    s16 tilesHigh;
    u16 clut;
    u16 page;
    u32 color : 24, slot : 8;
    u8 blend;
    u8 blendMode;
    u8 pad32[2];
    u32 *tiles;
} Layer_80023144;
typedef struct {
    s32 targetX, targetY, targetZ, pad0C;
    u8 pad10[0x40];
    s32 x, y, z, pad5C;
    s32 oldX, oldY, oldZ, pad6C;
    s16 pitch, yaw;
} Camera_80023144;

/* One frame of the background layers: advances each scrolling layer (by camera movement, or by its own speed)
   and draws each visible one as 32-pixel sprites. Does nothing while Screen_freeze_flag is set. */
void Bg_update(void) {
    extern s32 Screen_freeze_flag;
    extern s32 Bg_frame_count;
    extern s32 Bg_camera_sway_sum;
    extern s32 Draw_time_bg_start;
    extern Camera_80023144 Camera_target;
    extern Layer_80023144 Bg_layers[];
    extern u8 *Draw_buf_now;
    int VSync(int mode);
    long SquareRoot0(long a);
    long ratan2(long y, long x);
    int rsin(int a);
    void Bg_scroll_wrap();
    Layer_80023144 *layer;
    Sprite_80023144 *prim;
    Sprite_80023144 *first;
    Mode_80023144 *mode;
    s32 dx, dz;
    s32 square;
    s32 x, y;
    s32 column, row;
    s32 firstColumn;
    s32 wide, high;
    s32 *tiles;
    u32 clut;
    u32 blend;
    u32 page;
    u32 code;
    u32 tileCode;

    if (Screen_freeze_flag != 0) {
        return;
    }
    Draw_time_bg_start = VSync(1);
    prim = *(Sprite_80023144 **)0x1F800070;
    first = prim;
    x = Camera_target.x;
    wide = Camera_target.oldX;
    dx = x - wide;
    y = Camera_target.z;
    high = Camera_target.oldZ;
    dz = y - high;
    square = dx * dx + dz * dz;
    row = SquareRoot0(square);
    if (row != 0) {
        row = (square / row + row) >> 1;
    }
    Bg_frame_count++;
    Bg_camera_sway_sum -= row * rsin(Camera_target.yaw - ratan2(dx, dz)) / 24;
    for (layer = Bg_layers; layer < &Bg_layers[11]; layer++) {
        if (layer->flags & 1) {
            layer->oldScrollX = layer->scrollX;
            layer->oldScrollY = layer->scrollY;
            layer->oldPixel = layer->pixel;
            wide = layer->tilesWide;
            if (!layer->free) {
                layer->scrollX = ((((Camera_target.yaw + layer->baseX + Bg_camera_sway_sum / (wide * wide)) * 8
                    + ((u32)(layer->speedX * Bg_frame_count) >> 8)) & 0x7FFF) << 5) * wide * 2;
                column = layer->baseY << 16;
                y = Camera_target.pitch;
                if (y < 0x800) {
                    layer->scrollY = column - ((y * 240 / 13 - Camera_target.targetY) << 11);
                } else {
                    layer->scrollY = column - (((y - 0x1000) * 240 / 13 - Camera_target.targetY) << 11);
                }
            } else {
                layer->scrollX += layer->speedX << 8;
                layer->scrollY += layer->speedY << 8;
            }
            Bg_scroll_wrap(layer);
        }
        if (layer->flags & 2) {
            mode = (Mode_80023144 *)(prim + 1);
            ((Mode_80023144 *)prim)->tag = 0x2000000;
            page = layer->page;
            code = (layer->blendMode << 5) | 0xE1000000;
            ((Mode_80023144 *)prim)->mode = page | code;
            ((Mode_80023144 *)prim)->window = 0;
            ((Mode_80023144 *)prim)->tag = ((u32)mode & 0xFFFFFF) | 0x2000000;
            prim = (Sprite_80023144 *)mode;
            wide = layer->tilesWide;
            high = layer->tilesHigh;
            clut = layer->clut << 14;
            blend = layer->blend << 25;
            tiles = (s32 *)layer->tiles;
            row = layer->pixel.y / 32;
            firstColumn = layer->pixel.x / 32;
            for (y = -(s16)(layer->pixel.y % 32); y < 0xF0; y += 0x20) {
                column = firstColumn;
                tileCode = blend | 0x64000000;
                for (x = -(s16)(layer->pixel.x % 32); x < 0x140; x += 0x20) {
                    prim->x = x;
                    prim->y = y;
                    prim->uv = tiles[row * wide + column] + clut;
                    column++;
                    if (column >= wide) {
                        column = 0;
                    }
                    prim->tag = ((u32)(prim + 1) & 0xFFFFFF) | 0x4000000;
                    prim->color = layer->color | tileCode;
                    *(u32 *)&prim->w = 0x200020;
                    prim++;
                }
                row++;
                if (row >= high) {
                    row = 0;
                }
            }
            ((Tag_80023144 *)(prim - 1))->addr = ((Tag_80023144 *)(Draw_buf_now + 0x70))[layer->slot].addr;
            ((Tag_80023144 *)(Draw_buf_now + 0x70))[layer->slot].addr = (u32)first;
            first = prim;
        }
    }
    *(Sprite_80023144 **)0x1F800070 = prim;
}

typedef struct {
    u8 flags;
    u8 wraps; /* the horizontal scroll wraps round too */
    u8 pad2[2];
    s32 scrollX; /* 16.16 fixed point */
    s32 scrollY;
    s16 pixelX;
    s16 pixelY;
    u8 pad10[0x14];
    s16 tilesWide; /* map size in 32-pixel tiles */
    s16 tilesHigh;
} Layer_8002366C;

/* Keeps a background layer's scroll position inside its tile map (horizontally only for a self-scrolling layer)
   and stores the whole pixels. */
void Bg_scroll_wrap(Layer_8002366C *layer) {
    s32 size;

    if (layer->wraps) {
        size = layer->tilesWide << 21;
        while (layer->scrollX >= size) {
            layer->scrollX -= size;
        }
        while (layer->scrollX < 0) {
            layer->scrollX += size;
        }
    }
    size = layer->tilesHigh << 21;
    while (layer->scrollY >= size) {
        layer->scrollY -= size;
    }
    while (layer->scrollY < 0) {
        layer->scrollY += size;
    }
    layer->pixelX = layer->scrollX >> 16;
    layer->pixelY = layer->scrollY >> 16;
}

/* The PS1 geometry unit, written as the SDK's inline macros do. */
#ifndef gte_SetRotMatrix
#define gte_SetRotMatrix(m)                                                    \
    __asm__ volatile("lw $12, 0(%0)\n"                                         \
                     "lw $13, 4(%0)\n"                                         \
                     "ctc2 $12, $0\n"                                          \
                     "ctc2 $13, $1\n"                                          \
                     "lw $12, 8(%0)\n"                                         \
                     "lw $13, 12(%0)\n"                                        \
                     "lw $14, 16(%0)\n"                                        \
                     "ctc2 $12, $2\n"                                          \
                     "ctc2 $13, $3\n"                                          \
                     "ctc2 $14, $4"                                            \
                     : : "r"(m) : "$12", "$13", "$14")
#endif
#ifndef gte_SetTransMatrix
#define gte_SetTransMatrix(m)                                                  \
    __asm__ volatile("lw $12, 20(%0)\n"                                        \
                     "lw $13, 24(%0)\n"                                        \
                     "ctc2 $12, $5\n"                                          \
                     "lw $14, 28(%0)\n"                                        \
                     "ctc2 $13, $6\n"                                          \
                     "ctc2 $14, $7"                                            \
                     : : "r"(m) : "$12", "$13", "$14")
#endif
#ifndef gte_ldv0
#define gte_ldv0(v) __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)" : : "r"(v))
#endif
#ifndef gte_rt
#define gte_rt() __asm__ volatile("nop\nnop\n.word 0x4A480012")
#endif
#ifndef gte_stlvnl
#define gte_stlvnl(v)                                                          \
    __asm__ volatile("swc2 $25, 0(%0)\nswc2 $26, 4(%0)\nswc2 $27, 8(%0)"       \
                     : : "r"(v) : "memory")
#endif

typedef struct { u16 x, y, z, pad; } SVec_80023728;
typedef struct {
    u8 pad0[0x40];
    s32 xy;
    s32 z;
} Scratch_80023728;

typedef struct {
    u8 shade[0x20]; /* brightness by distance */
    u8 pad20[6];
    u16 drawMode;
} ShadeTable_80023728;
typedef struct {
    u8 pad0[0x14];
    u16 x, y, z;
    u8 pad1A[0x5DA];
} Player_80023728;

/* Sets the camera from target, distance, pitch and yaw, then draws the fixed model at 0x801F6080 with the
   see-through face routine. Does nothing while Screen_freeze_flag is set. The support programs call it. */
void Map_fixed_model_draw(void *target, s32 distance, s32 pitch, s32 yaw) {
    extern s32 Screen_freeze_flag;
    extern ShadeTable_80023728 Draw_depth_shade_tbl;
    extern u8 Map_far_limit_alt_tbl[];
    extern Player_80023728 Player_work;
    void Camera_orbit_build();
    void func_800176DC();
    void Map_model_draw_thru();
    extern u8 Scene_work[];
    SVec_80023728 pos;
    Scratch_80023728 *scratch = (Scratch_80023728 *)0x1F800100;
    s16 *mode;

    if (Screen_freeze_flag == 0) {
        *(u8 *)0x1F800075 = Draw_depth_shade_tbl.drawMode;
        Camera_orbit_build(target, distance, pitch, yaw);
        gte_SetRotMatrix(0x1F800008);
        gte_SetTransMatrix(0x1F800008);
        pos.x = Player_work.x;
        pos.y = Player_work.y;
        pos.z = Player_work.z;
        gte_ldv0(&pos);
        gte_rt();
        gte_stlvnl(0x1F8001B8);
        if (Scene_work[0]) {
            *(s32 *)0x1F80007C = 0;
        } else {
            *(s32 *)0x1F80007C = 0x2000000;
        }
        *(s32 *)0x1F8001BC = *(s32 *)0x1F8001C0 + 0x172;
        func_800176DC(&Draw_depth_shade_tbl, 0x1F800100, 1);
        func_800176DC(Map_far_limit_alt_tbl + 0xC, 0x1F800120, 1);
        mode = (s16 *)0x1F800004;
        *mode = 0;
        scratch->xy = 0;
        scratch->z = 0;
        Map_model_draw_thru((MEM_MENU_STG + 0x80), 0);
        *mode = 1;
    }
}

/* The PS1 geometry unit, written as the SDK's inline macros do. */
#ifndef gte_SetRotMatrix
#define gte_SetRotMatrix(m)                                                    \
    __asm__ volatile("lw $12, 0(%0)\n"                                         \
                     "lw $13, 4(%0)\n"                                         \
                     "ctc2 $12, $0\n"                                          \
                     "ctc2 $13, $1\n"                                          \
                     "lw $12, 8(%0)\n"                                         \
                     "lw $13, 12(%0)\n"                                        \
                     "lw $14, 16(%0)\n"                                        \
                     "ctc2 $12, $2\n"                                          \
                     "ctc2 $13, $3\n"                                          \
                     "ctc2 $14, $4"                                            \
                     : : "r"(m) : "$12", "$13", "$14")
#endif
#ifndef gte_SetTransMatrix
#define gte_SetTransMatrix(m)                                                  \
    __asm__ volatile("lw $12, 20(%0)\n"                                        \
                     "lw $13, 24(%0)\n"                                        \
                     "ctc2 $12, $5\n"                                          \
                     "lw $14, 28(%0)\n"                                        \
                     "ctc2 $13, $6\n"                                          \
                     "ctc2 $14, $7"                                            \
                     : : "r"(m) : "$12", "$13", "$14")
#endif
#ifndef gte_ldv0
#define gte_ldv0(v) __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)" : : "r"(v))
#endif
#ifndef gte_rt
#define gte_rt() __asm__ volatile("nop\nnop\n.word 0x4A480012")
#endif
#ifndef gte_rtps
#define gte_rtps() __asm__ volatile("nop\nnop\n.word 0x4A180001")
#endif
#ifndef gte_stlvnl
#define gte_stlvnl(v)                                                          \
    __asm__ volatile("swc2 $25, 0(%0)\nswc2 $26, 4(%0)\nswc2 $27, 8(%0)"       \
                     : : "r"(v) : "memory")
#endif
#ifndef gte_stsxy
#define gte_stsxy(p) __asm__ volatile("swc2 $14, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_stotz
#define gte_stotz(p) __asm__ volatile("swc2 $7, 0(%0)" : : "r"(p) : "memory")
#endif

typedef struct { u16 x, y, z, pad; } SVec_800238B4;
typedef struct { s16 x, y; } Screen_800238B4;
typedef struct {
    u8 shade[0x20]; /* brightness by distance */
    u8 pad20[6];
    u16 drawMode;
} ShadeTable_800238B4;
typedef struct {
    u8 pad0[0x14];
    u16 x, y, z;
    u8 pad1A[0x5DA];
} Player_800238B4;
typedef struct {
    u8 flags;
    u8 pad1;
    u8 kind;
    u8 state;
    u8 pad4[6];
    u8 width;
    u8 height;
    u8 padC[0xA0];
    SVec_800238B4 pos;
    u8 padB4[0x58];
} Actor_800238B4;

/* Draws the map for one frame: the floor tiles, a rippling ring for each shot of kind 0x33 in state 0xFE, then the
   map blocks listed as visible. Times both map parts into Draw_time_map_scan and Draw_time_map_blocks.
   Does nothing while Screen_freeze_flag is set. */
void Map_draw(void) {
    extern s32 Screen_freeze_flag;
    extern s32 Card_file_pick[2], Moji_list_count[2];
    extern ShadeTable_800238B4 Draw_depth_shade_tbl;
    extern u8 Map_far_limit_alt_tbl[];
    extern s32 Draw_time_pass_start, Draw_time_map_scan, Draw_time_map_blocks;
    extern Actor_800238B4 Shot_pool[];
    extern Player_800238B4 Player_work;
    extern u8 Scene_work[];
    void func_800176DC();
    int VSync(int mode);
    void Map_scan_window();
    void Map_scan_view();
    void Screen_ripple_draw();
    void Map_blocks_draw();
    SVec_800238B4 pos;
    Screen_800238B4 screen;
    s32 depth;
    s32 i;
    u8 *mode;
    s32 *start;

    if (Screen_freeze_flag == 0) {
        Card_file_pick[1] = 0;
        Moji_list_count[1] = 0;
        mode = (u8 *)0x1F800075;
        *mode = Draw_depth_shade_tbl.drawMode;
        gte_SetRotMatrix(0x1F800008);
        gte_SetTransMatrix(0x1F800008);
        func_800176DC(Map_far_limit_alt_tbl + 0xC, 0x1F8001D0, 1);
        Draw_time_pass_start = VSync(1);
        if (*mode == 1) {
            Map_scan_window();
        } else {
            Map_scan_view();
        }
        Draw_time_map_scan = (VSync(1) - Draw_time_pass_start) & 0xFFFF;
        gte_SetRotMatrix(0x1F800008);
        gte_SetTransMatrix(0x1F800008);
        for (i = 0; i < 0x20; i++) {
            if (Shot_pool[i].kind == 0x33 && (Shot_pool[i].flags & 1) && Shot_pool[i].state == 0xFE) {
                pos = Shot_pool[i].pos;
                gte_ldv0(&pos);
                gte_rtps();
                gte_stsxy(&screen);
                gte_stotz(&depth);
                if (depth > 0) {
                    Screen_ripple_draw(screen.x, screen.y, Shot_pool[i].width * 2, Shot_pool[i].height * 2);
                }
            }
        }
        pos.x = Player_work.x;
        pos.y = Player_work.y;
        pos.z = Player_work.z;
        gte_ldv0(&pos);
        gte_rt();
        gte_stlvnl(0x1F8001B8);
        if (Scene_work[0]) {
            *(s32 *)0x1F80007C = 0;
        } else {
            *(s32 *)0x1F80007C = 0x2000000;
        }
        *(s32 *)0x1F8001BC = *(s32 *)0x1F8001C0 + 0x172;
        func_800176DC(&Draw_depth_shade_tbl, 0x1F800100, 1);
        func_800176DC(Map_far_limit_alt_tbl + 0xC, 0x1F800120, 1);
        start = (s32 *)(MEM_DRAW_TIMES + 0x18);
        *start = VSync(1);
        Map_blocks_draw();
        Draw_time_map_blocks = (VSync(1) - *start) & 0xFFFF;
    }
}

/* Draws the two visible lists of map blocks. The area's draw mode (0x1F800075) picks the face routine for each
   list and the depth (0x1F800004) that splits far from near in the next scan. */
void Map_blocks_draw(void)
{
    extern void Map_block_list_draw();
    extern void Map_block_list_draw_copy();

    switch (*(u8 *)0x1F800075) {
    default:
    case 0:
        *(u16 *)0x1F800004 = 0x400;
        Map_block_list_draw(MEM_MAP_SEEN, 0);
        Map_block_list_draw(MEM_MAP_SEEN2, 1);
        break;
    case 1:
        *(u16 *)0x1F800004 = 0;
        Map_block_list_draw(MEM_MAP_SEEN, 1);
        Map_block_list_draw(MEM_MAP_SEEN2, 1);
        break;
    case 2:
        *(u16 *)0x1F800004 = 0;
        Map_block_list_draw_copy(MEM_MAP_SEEN, 2);
        Map_block_list_draw_copy(MEM_MAP_SEEN2, 2);
        break;
    case 3:
        *(u16 *)0x1F800004 = 0;
        Map_block_list_draw_copy(MEM_MAP_SEEN, 3);
        Map_block_list_draw_copy(MEM_MAP_SEEN2, 3);
        break;
    }
}

/* Draws a cell model's six face groups through Map_faces_draw: the two side groups that can face the camera, one
   group always, and the last only when the cell is not much farther than the player. The draw table holds it in a
   column that Map_block_list_draw's index (0 or 1) does not reach. */
void Map_model_sides_draw(u8 *node, s32 depth)
{
    extern void Map_faces_draw();
    s32 count;

    count = node[0];

    /* the texture words for the face drawing */
    *(s32 *)0x1F8001C8 = ((CELL_FACES *)node)->texture_words[0];
    *(s32 *)0x1F8001CC = *(s32 *)&((CELL_FACES *)node)->texture_words[1];
    *(s32 *)0x1F8001D0 = *(s32 *)&((CELL_FACES *)node)->texture_words[2];
    node += count * 4 + 4;
    if (*(s16 *)0x1F800028 < *(s16 *)0x1F800140) {
        if (*(s16 *)0x1F80002C < *(s16 *)0x1F800144) {
            Map_faces_draw(node);
            Map_faces_draw(node + 0x18);
        } else {
            Map_faces_draw(node + 0x10);
            Map_faces_draw(node + 0x18);
        }
    } else {
        if (*(s16 *)0x1F80002C < *(s16 *)0x1F800144) {
            Map_faces_draw(node);
            Map_faces_draw(node + 8);
        } else {
            Map_faces_draw(node + 8);
            Map_faces_draw(node + 0x10);
        }
    }
    Map_faces_draw(node + 0x20);
    if (*(s32 *)0x1F8001BC >= depth) {
        Map_faces_draw(node + 0x28);
    }
}

/* Draws a model's face groups through Map_faces_draw, with no side test. The header word holds the number of
   texture words (low byte) and of groups (bits 8-13); only three texture words are copied. */
void Map_model_draw(u32 *group) {
    typedef struct { u8 pad00[0xC8]; u32 light[3]; } Scratch_80025874;
    u32 i;
    u32 count;
    u32 words;
    u8 *child;

    i = group[0];
    count = (i & 0x3F00) >> 7;
    words = i & 0xFF;
    ((Scratch_80025874 *)0x1F800100)->light[0] = group[1];
    ((Scratch_80025874 *)0x1F800100)->light[1] = group[2];
    ((Scratch_80025874 *)0x1F800100)->light[2] = group[3];
    i = 0;
    child = (u8 *)group + (words * 4 + 4);
    do {
        Map_faces_draw((u32 *)child);
        i += 2;
        child += 8;
    } while (i < count);
}

/* The PS1 geometry unit, written as the SDK's inline macros do. */
#ifndef gte_ldv0
#define gte_ldv0(v) __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)" : : "r"(v))
#endif
#ifndef gte_ldv3c
#define gte_ldv3c(v)                                                           \
    __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)\n"                        \
                     "lwc2 $2, 8(%0)\nlwc2 $3, 12(%0)\n"                       \
                     "lwc2 $4, 16(%0)\nlwc2 $5, 20(%0)"                        \
                     : : "r"(v))
#endif
#ifndef gte_ldrgb
#define gte_ldrgb(c) __asm__ volatile("lwc2 $6, 0(%0)" : : "r"(c))
#endif
#ifndef gte_rtps
#define gte_rtps() __asm__ volatile("nop\nnop\n.word 0x4A180001")
#endif
#ifndef gte_rtpt
#define gte_rtpt() __asm__ volatile("nop\nnop\n.word 0x4A280030")
#endif
#ifndef gte_nclip
#define gte_nclip() __asm__ volatile("nop\nnop\n.word 0x4B400006")
#endif
#ifndef gte_dpcs
#define gte_dpcs() __asm__ volatile("nop\nnop\n.word 0x4A780010")
#endif
#ifndef gte_stsxy
#define gte_stsxy(p) __asm__ volatile("swc2 $14, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_stsxy3c
#define gte_stsxy3c(p)                                                         \
    __asm__ volatile("swc2 $12, 0(%0)\nswc2 $13, 4(%0)\nswc2 $14, 8(%0)"       \
                     : : "r"(p) : "memory")
#endif
#ifndef gte_stsxy3_ft3
#define gte_stsxy3_ft3(p)                                                      \
    __asm__ volatile("swc2 $12, 8(%0)\nswc2 $13, 16(%0)\nswc2 $14, 24(%0)"     \
                     : : "r"(p) : "memory")
#endif
#ifndef gte_stsz4
#define gte_stsz4(a, b, c, d)                                                  \
    __asm__ volatile("swc2 $16, 0(%0)\nswc2 $17, 0(%1)\n"                      \
                     "swc2 $18, 0(%2)\nswc2 $19, 0(%3)"                        \
                     : : "r"(a), "r"(b), "r"(c), "r"(d) : "memory")
#endif
#ifndef gte_stopz
#define gte_stopz(p) __asm__ volatile("swc2 $24, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_strgb
#define gte_strgb(c) __asm__ volatile("swc2 $22, 0(%0)" : : "r"(c) : "memory")
#endif

typedef struct { s16 x, y, z, pad; } SVec_80023EA8;
typedef struct { s16 x, y; } Screen_80023EA8;
typedef struct {
    u32 tag, color;
    Screen_80023EA8 xy0;
    u32 uv0;
    Screen_80023EA8 xy1;
    u32 uv1;
    Screen_80023EA8 xy2;
    u32 uv2;
    Screen_80023EA8 xy3;
    u32 uv3;
} Packet_80023EA8;
typedef struct {
    u8 pad0[0x3C];
    u32 *order;            /* 0x1F80013C */
    u8 pad40[8];
    u32 fade;              /* 0x1F800148 */
    u8 pad4C[8];
    u32 color;             /* 0x1F800154 */
    u32 clut;              /* 0x1F800158 */
    u32 page;              /* 0x1F80015C */
    Screen_80023EA8 xy[4]; /* 0x1F800160 */
    u8 pad70[0x18];
    u32 uv[2];             /* 0x1F800188 */
    u8 pad90[8];
    SVec_80023EA8 corner[4]; /* 0x1F800198 */
} Scratch_80023EA8;

#define SCREEN ((Screen_80023EA8 *)0x1F800160)
#define ON_SCREEN(p) ((u16)(p).x < 0x140 && (u16)(p).y < 0xF0)
#define MID_ON_SCREEN(p, q) ((u32)(((p).x + (q).x) >> 1) < 0x140 && (u32)(((p).y + (q).y) >> 1) < 0xF0)
/* Draws one group of textured faces: projects each, drops those off screen or turned away, fades it by distance
   and links it into the ordering table. Large near faces that would warp are cut up by Map_face_split. */
void Map_faces_draw(u32 *group) {
    Packet_80023EA8 *Map_face_split();
    Scratch_80023EA8 *scratch = (Scratch_80023EA8 *)0x1F800100;
    s32 unused[2];
    s32 opz;
    s32 depth0;
    s32 depth1; /* first holds the packed corners */
    s32 depth2; /* later the first two texture coordinates */
    s32 depth3; /* later the last two */
    s32 count;
    s32 *face; /* four corners, a byte for each of x, y and z; the flags are in the word before */
    u32 *uv;
    s32 flags;
    s32 scale;
    s32 shift;
    s32 fadeShift;
    s32 x, y, z;
    s32 near, far;
    s32 near2, far2;
    u32 mask; /* first the second word of the group, then its clut and page */
    u32 length; /* first the first word of the group */
    s32 bendX, bendY;
    u32 *order;
    Packet_80023EA8 *packet;
    Packet_80023EA8 *last; /* the packet of the face before, 0 if it was left out */

    mask = group[1];
    length = group[0];
    count = mask >> 24;
    face = (s32 *)(mask & 0xFFFFFF) + 1;
    uv = (u32 *)(length & 0xFFFFFF);
    mask = *(u32 *)(((length >> 22) & 0x3C) + 0x1F8001C8);
    shift = *(u8 *)0x1F800074;
    *(u32 *)0x1F8001FC = count;
    *(u32 *)0x1F800158 = mask & 0xFFFF0000;
    *(u32 *)0x1F80015C = mask << 16;
    scale = (length >> 28) + shift;
    fadeShift = shift + 9;
    x = *(s16 *)0x1F800140 << shift;
    y = *(s16 *)0x1F800142 << shift;
    z = *(s16 *)0x1F800144 << shift;
    mask = 0xFFFFFF;
    length = 0x9000000;
    last = (Packet_80023EA8 *)1;
    while (count != 0) {
        flags = face[-1];
        count--;
        if ((flags << 3 < 0) && last == 0) {
            face += 4;
            uv += 2;
            continue;
        }
        depth1 = face[0];
        scratch->corner[0].x = ((s8)depth1 << scale) + x;
        scratch->corner[0].y = y - ((u8)(depth1 >> 8) << scale);
        scratch->corner[0].z = ((s8)(depth1 >> 16) << scale) + z;
        scratch->corner[1].x = ((s8)(depth1 >> 24) << scale) + x;
        depth1 = face[1];
        scratch->corner[1].y = y - ((u8)depth1 << scale);
        scratch->corner[1].z = ((s8)(depth1 >> 8) << scale) + z;
        scratch->corner[2].x = ((s8)(depth1 >> 16) << scale) + x;
        scratch->corner[2].y = y - ((u8)(depth1 >> 24) << scale);
        depth1 = face[2];
        scratch->corner[2].z = ((s8)depth1 << scale) + z;
        gte_ldv3c(&scratch->corner[0]);
        gte_rtpt();
        scratch->corner[3].x = ((s8)(depth1 >> 8) << scale) + x;
        scratch->corner[3].y = y - ((u8)(depth1 >> 16) << scale);
        scratch->corner[3].z = ((s8)(depth1 >> 24) << scale) + z;
        gte_nclip();
        *(s32 *)0x1F80014C = flags;
        gte_stopz(&opz);
        if (opz <= 0) {
            if (!(flags << 1 < 0)) {
                goto skip;
            }
            opz = -opz;
        }
        packet = *(Packet_80023EA8 **)0x1F800070;
        gte_stsxy3_ft3(packet);
        gte_stsxy3c(&scratch->xy[0]);
        gte_ldv0(&scratch->corner[3]);
        gte_rtps();
        scratch->color = (flags & 0x2FFFFFF) | 0x2C000000;
        gte_stsxy(&packet->xy3);
        gte_stsxy(&scratch->xy[3]);
        gte_stsz4(&depth0, &depth1, &depth2, &depth3);
        if (!ON_SCREEN(SCREEN[0]) && !ON_SCREEN(SCREEN[1]) && !ON_SCREEN(SCREEN[2]) && !ON_SCREEN(SCREEN[3])
            && !MID_ON_SCREEN(SCREEN[0], SCREEN[3]) && !MID_ON_SCREEN(SCREEN[1], SCREEN[2])) {
            goto skip;
        }
        if (depth0 < depth1) {
            near2 = depth0;
            far2 = depth1;
        } else {
            near2 = depth1;
            far2 = depth0;
        }
        if (depth2 < depth3) {
            near = depth2;
            far = depth3;
        } else {
            near = depth3;
            far = depth2;
        }
        if (near2 < near) {
            near = near2;
        }
        if (far < far2) {
            far = far2;
        }
        if (flags < 0) {
            if (!(flags << 4 < 0)) {
                depth0 = far;
            }
        } else {
            if (far < 0xC1) {
                goto skip;
            }
            if (flags << 4 < 0) {
                depth0 = far - 0x10;
            } else {
                depth0 = (far + ((depth0 + depth1 + depth2 + depth3) >> 2)) >> 1;
            }
        }
        if (!(flags << 3 < 0)) {
            gte_ldrgb(&scratch->color);
            gte_dpcs();
            scratch->fade = *(u8 *)(((depth0 >> fadeShift) & 0x1F) + 0x1F800100) << 16;
            gte_strgb(&scratch->color);
        }
        if (flags < 0 && (flags << 4 < 0)) {
            depth0 = 0x3E80;
        }
        depth2 = uv[0];
        depth3 = uv[1];
        if (!(flags << 2 < 0) || near < 0x181) {
            if (opz <= 0x200) {
                goto whole;
            }
            if (opz <= 0x800) {
                bendX = (scratch->xy[0].x + scratch->xy[3].x - scratch->xy[1].x - scratch->xy[2].x) >> 1;
                bendY = (scratch->xy[0].y + scratch->xy[3].y - scratch->xy[1].y - scratch->xy[2].y) >> 1;
                if ((u32)(bendX + 3) < 7 && (u32)(bendY + 3) < 7) {
                    goto whole;
                }
            }
            if (flags << 3 < 0) {
                scratch->order = (u32 *)last;
            } else {
                scratch->order = *(u32 **)0x1F80003C + (depth0 >> 3);
            }
            scratch->uv[0] = depth2;
            scratch->uv[1] = depth3;
            packet = Map_face_split();
            if (!(flags << 3 < 0)) {
                last = packet;
            }
            goto next;
        }
    whole:
        packet->uv1 = ((u16 *)&depth2)[1] | scratch->page;
        packet->uv2 = depth3 & 0xFFFF;
        packet->uv3 = (u32)depth3 >> 16;
        if (flags << 3 < 0) {
            packet->tag = length | last->tag;
            last->tag = ((u32)packet & mask) | length;
        } else {
            order = *(u32 **)0x1F80003C + (depth0 >> 3);
            packet->tag = length | *order;
            *order = (u32)packet & mask;
        }
        packet->uv0 = *(u16 *)&depth2 | scratch->clut | scratch->fade;
        if (!(flags << 3 < 0)) {
            last = packet;
        }
        packet->color = scratch->color;
        *(Packet_80023EA8 **)0x1F800070 += 1;
        goto next;
    skip:
        if (!(flags << 3 < 0)) {
            last = 0;
        }
    next:
        face += 4;
        uv += 2;
    }
}
#undef SCREEN
#undef ON_SCREEN
#undef MID_ON_SCREEN

/* The PS1 geometry unit, written as the SDK's inline macros do. */
#ifndef gte_ldv3c
#define gte_ldv3c(v)                                                           \
    __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)\n"                        \
                     "lwc2 $2, 8(%0)\nlwc2 $3, 12(%0)\n"                       \
                     "lwc2 $4, 16(%0)\nlwc2 $5, 20(%0)"                        \
                     : : "r"(v))
#endif
#ifndef gte_ldsxy3
#define gte_ldsxy3(a, b, c)                                                    \
    __asm__ volatile("mtc2 %0, $12\nmtc2 %2, $14\nmtc2 %1, $13"                \
                     : : "r"(a), "r"(b), "r"(c))
#endif
#ifndef gte_rtpt
#define gte_rtpt() __asm__ volatile("nop\nnop\n.word 0x4A280030")
#endif
#ifndef gte_nclip
#define gte_nclip() __asm__ volatile("nop\nnop\n.word 0x4B400006")
#endif
#ifndef gte_stsxy0
#define gte_stsxy0(p) __asm__ volatile("swc2 $12, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_stsxy1
#define gte_stsxy1(p) __asm__ volatile("swc2 $13, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_stsxy3
#define gte_stsxy3(a, b, c)                                                    \
    __asm__ volatile("swc2 $12, 0(%0)\nswc2 $13, 0(%1)\nswc2 $14, 0(%2)"       \
                     : : "r"(a), "r"(b), "r"(c) : "memory")
#endif
#ifndef gte_stopz
#define gte_stopz(p) __asm__ volatile("swc2 $24, 0(%0)" : : "r"(p) : "memory")
#endif

typedef struct { s16 x, y, z, pad; } SVec_8002466C;
typedef struct { u32 addr : 24, len : 8; } Tag_8002466C;
typedef struct {
    u32 tag, color, xy0, uv0, xy1, uv1, xy2, uv2, xy3, uv3;
} Packet_8002466C;
typedef struct {
    u32 tag, color, xy0, uv0, xy1, uv1, xy2, uv2;
} Triangle_8002466C;
typedef struct {
    u8 pad0[0x3C];
    u32 *order;       /* 0x1F80013C */
    u8 pad40[8];
    u32 fade;         /* 0x1F800148 */
    u8 pad4C[4];
    u32 flatColor;    /* 0x1F800150: for the triangles that fill the seams */
    u32 color;        /* 0x1F800154 */
    u32 clut;         /* 0x1F800158 */
    u32 page;         /* 0x1F80015C */
    u32 xy[10];       /* 0x1F800160: four corners, then the points between them */
    u16 uv[9];        /* 0x1F800188: the last one shares its word with the first corner */
} Scratch_8002466C;

#define CORNER ((SVec_8002466C *)0x1F800198)
#define UV ((u8 *)0x1F800188)
/* Cuts the face held in the scratchpad into four quads, fills the seams with triangles and links them all into the
   ordering table. Returns the last quad's packet. */
Packet_8002466C *Map_face_split(void) {
    Scratch_8002466C *scratch = (Scratch_8002466C *)0x1F800100;
    SVec_8002466C mid[3];
    s32 opz;
    s32 x02, y02, z02, x13, y13, z13;
    s32 u01, v01, u02, v02, u13, v13, u23, v23;
    s32 a, b, c, d;
    u32 clut;
    u8 *corners; /* point numbers of the four quads, then of the four triangles */
    s32 i;
    Packet_8002466C **next;
    Triangle_8002466C **tnext;
    Packet_8002466C *packet;
    Triangle_8002466C *last;

    *(u32 *)0x1F800150 = *(u32 *)0x1F800154 & 0xF7FFFFFF;
    mid[0].x = (CORNER[0].x + CORNER[1].x) >> 1;
    mid[0].y = (CORNER[0].y + CORNER[1].y) >> 1;
    mid[0].z = (CORNER[0].z + CORNER[1].z) >> 1;
    x02 = (CORNER[0].x + CORNER[2].x) >> 1;
    y02 = (CORNER[0].y + CORNER[2].y) >> 1;
    z02 = (CORNER[0].z + CORNER[2].z) >> 1;
    x13 = (CORNER[3].x + CORNER[1].x) >> 1;
    y13 = (CORNER[3].y + CORNER[1].y) >> 1;
    z13 = (CORNER[3].z + CORNER[1].z) >> 1;
    mid[1].x = x02;
    mid[1].y = y02;
    mid[1].z = z02;
    mid[2].x = x13;
    mid[2].y = y13;
    mid[2].z = z13;
    gte_ldv3c(mid);
    gte_rtpt();
    mid[0].x = (x02 + x13) >> 1;
    mid[0].y = (y02 + y13) >> 1;
    mid[0].z = (z02 + z13) >> 1;
    mid[1].x = (CORNER[3].x + CORNER[2].x) >> 1;
    mid[1].y = (CORNER[3].y + CORNER[2].y) >> 1;
    mid[1].z = (CORNER[3].z + CORNER[2].z) >> 1;
    gte_stsxy3(0x1F800170, 0x1F800174, 0x1F80017C);
    gte_ldv3c(mid);
    gte_rtpt();
    u01 = (UV[0] + UV[2]) >> 1;
    v01 = (UV[1] + UV[3]) >> 1;
    u02 = (UV[0] + UV[4]) >> 1;
    v02 = (UV[1] + UV[5]) >> 1;
    u13 = (UV[2] + UV[6]) >> 1;
    v13 = (UV[3] + UV[7]) >> 1;
    u23 = (UV[4] + UV[6]) >> 1;
    v23 = (UV[5] + UV[7]) >> 1;
    UV[8] = u01;
    UV[9] = v01;
    UV[10] = u02;
    UV[11] = v02;
    UV[14] = u13;
    UV[15] = v13;
    UV[16] = u23;
    UV[17] = v23;
    UV[12] = (u01 + u23) >> 1;
    UV[13] = (v02 + v13) >> 1;
    gte_stsxy0(0x1F800178);
    gte_stsxy1(0x1F800180);
    corners = (u8 *)0x1F800120;
    clut = *(u32 *)0x1F800158 | *(u32 *)0x1F800148;
    next = (Packet_8002466C **)0x1F800070;
    i = 0;
    do {
        a = corners[i];
        b = corners[i + 1];
        c = corners[i + 2];
        d = corners[i + 3];
        packet = (*next)++;
        packet->tag = ((u32)*next & 0xFFFFFF) | 0x9000000;
        packet->xy0 = scratch->xy[a];
        packet->xy1 = scratch->xy[b];
        packet->xy2 = scratch->xy[c];
        packet->xy3 = scratch->xy[d];
        packet->color = scratch->color;
        packet->uv0 = scratch->uv[a] | clut;
        packet->uv1 = scratch->uv[b] | scratch->page;
        packet->uv2 = scratch->uv[c];
        i += 4;
        packet->uv3 = scratch->uv[d];
    } while ((s32)&corners[i] < (s32)&corners[0x10]);
    last = (Triangle_8002466C *)packet;
    tnext = (Triangle_8002466C **)0x1F800070;
    i = 0x10;
    do {
        b = corners[i];
        c = corners[i + 1];
        d = corners[i + 2];
        i += 3;
        gte_ldsxy3(scratch->xy[b], scratch->xy[c], scratch->xy[d]);
        gte_nclip();
        gte_stopz(&opz);
        if (opz > 0) {
            last = (*tnext)++;
            last->tag = ((u32)*tnext & 0xFFFFFF) | 0x7000000;
            last->xy0 = scratch->xy[b];
            last->xy1 = scratch->xy[c];
            last->xy2 = scratch->xy[d];
            last->color = scratch->flatColor;
            last->uv0 = scratch->uv[b] | clut;
            last->uv1 = scratch->uv[c] | scratch->page;
            last->uv2 = scratch->uv[d];
        }
    } while (i < 0x1C);
    ((Tag_8002466C *)last)->addr = ((Tag_8002466C *)scratch->order)->addr;
    ((Tag_8002466C *)scratch->order)->addr = (u32)(packet - 3);
    return packet;
}
#undef CORNER
#undef UV

/* The PS1 geometry unit, written as the SDK's inline macros do. */
#ifndef gte_ldv0
#define gte_ldv0(v) __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)" : : "r"(v))
#endif
#ifndef gte_rt
#define gte_rt() __asm__ volatile("nop\nnop\n.word 0x4A480012")
#endif
#ifndef gte_stlvnl
#define gte_stlvnl(v)                                                          \
    __asm__ volatile("swc2 $25, 0(%0)\nswc2 $26, 4(%0)\nswc2 $27, 8(%0)"       \
                     : : "r"(v) : "memory")
#endif

typedef struct {
    s32 xy;
    s32 z;
    u32 model; /* address in the low 24 bits */
} Cell_80024BAC;
typedef struct {
    u8 pad0[0x40];
    s32 xy;
    union {
        s32 word;
        struct { u16 z, kind; } half;
    } z;
} Scratch_80024BAC;
typedef struct {
    u8 pad0[8];
    void (*draw[4][4])();
} Drawers_80024BAC;
typedef struct { s32 x, y, z, pad; } Vec_80024BAC;

/* Draws every map block whose bit is set in a visible list, clearing the list, with one of three models by
   distance (a block whose life word is 0, as when it has burst, uses a second set of three).
   pass picks the face routine. */
void Map_block_list_draw(s32 *bitmap, s32 pass) {
    extern Drawers_80024BAC Debug_text_rainbow_tbl;
    Scratch_80024BAC *scratch = (Scratch_80024BAC *)0x1F800100;
    s32 *visible;
    Cell_80024BAC *cell;
    Cell_80024BAC *end;
    Cell_80024BAC *rowEnd;
    Vec_80024BAC view;
    s32 bits;
    u32 entry;
    u32 model;
    u32 shape;

    visible = bitmap;
    cell = *(Cell_80024BAC **)0x1F80004C;
    *visible &= 0x7FFFFFFF;
    end = cell + 0x800;
    do {
        bits = *visible;
        if (bits != 0) {
            *visible = 0;
            rowEnd = cell + 0x20;
            do {
                if (bits < 0) {
                    entry = cell->model;
                    scratch->xy = cell->xy;
                    scratch->z.word = cell->z;
                    model = entry & 0xFFFFFF;
                    gte_ldv0(&scratch->xy);
                    gte_rt();
                    gte_stlvnl(&view);
                    view.z >>= *(u8 *)0x1F800074;
                    if (view.z > 0x1C20) {
                        shape = model + 0x20;
                    } else if (view.z > 0xAF0) {
                        shape = model + 0x1C;
                    } else {
                        shape = model + 0x18;
                    }
                    if (scratch->z.half.kind == 0) {
                        shape += 0xC;
                    }
                    shape = *(u32 *)shape;
                    Debug_text_rainbow_tbl.draw[pass][shape >> 31](shape & 0xFFFFFF, view.z);
                }
                bits <<= 1;
                cell++;
            } while (cell < rowEnd);
        } else {
            cell += 0x20;
        }
        visible++;
    } while (cell < end);
}

/* The form of Map_model_sides_draw that draws through Map_faces_draw_thru. Unlike it, copies as many texture words as the
   model's header counts. */
void Map_model_sides_draw_thru(u8 *node, s32 depth)
{
    extern void Map_faces_draw_thru();
    u32 i;
    typedef struct { u8 pad00[0x40]; u16 eyeX; u16 pad42; u16 eyeZ; u8 pad46[0x82]; s32 light[0x40]; } Scratch_80024D4C;
    Scratch_80024D4C *scratch = (Scratch_80024D4C *)0x1F800100;
    u32 count;

    count = node[0];
    for (i = 0; i < count; i++) {
        scratch->light[i] = *(s32 *)(node + 4 + i * 4);
    }
    node += count * 4 + 4;
    if (*(s16 *)0x1F800028 < (s16)scratch->eyeX) {
        if (*(s16 *)0x1F80002C < (s16)scratch->eyeZ) {
            Map_faces_draw_thru(node);
            Map_faces_draw_thru(node + 0x18);
        } else {
            Map_faces_draw_thru(node + 0x10);
            Map_faces_draw_thru(node + 0x18);
        }
    } else {
        if (*(s16 *)0x1F80002C < (s16)scratch->eyeZ) {
            Map_faces_draw_thru(node);
            Map_faces_draw_thru(node + 8);
        } else {
            Map_faces_draw_thru(node + 8);
            Map_faces_draw_thru(node + 0x10);
        }
    }
    Map_faces_draw_thru(node + 0x20);
    if (*(s32 *)0x1F8001BC >= depth) {
        Map_faces_draw_thru(node + 0x28);
    }
}

/* Like Map_model_draw but draws through Map_faces_draw_thru, and copies every texture word the header counts. */
void Map_model_draw_thru(s32 *node)
{
    extern void Map_faces_draw_thru();
    typedef struct { u8 pad00[0xC8]; s32 light[0x40]; } Scratch_80024E94;
    u32 i;
    u32 count;
    u32 words;
    u8 *child;

    i = node[0];
    count = (i & 0x3F00) >> 7;
    words = i & 0xFF;
    for (i = 0; i < words; i++) {
        ((Scratch_80024E94 *)0x1F800100)->light[i] = node[i + 1];
    }
    i = 0;
    child = (u8 *)node + (words * 4 + 4);
    do {
        Map_faces_draw_thru(child);
        i += 2;
        child += 8;
    } while (i < count);
}

/* The PS1 geometry unit, written as the SDK's inline macros do. */
#ifndef gte_ldv0
#define gte_ldv0(v) __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)" : : "r"(v))
#endif
#ifndef gte_ldv3c
#define gte_ldv3c(v)                                                           \
    __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)\n"                        \
                     "lwc2 $2, 8(%0)\nlwc2 $3, 12(%0)\n"                       \
                     "lwc2 $4, 16(%0)\nlwc2 $5, 20(%0)"                        \
                     : : "r"(v))
#endif
#ifndef gte_ldrgb
#define gte_ldrgb(c) __asm__ volatile("lwc2 $6, 0(%0)" : : "r"(c))
#endif
#ifndef gte_rtps
#define gte_rtps() __asm__ volatile("nop\nnop\n.word 0x4A180001")
#endif
#ifndef gte_rtpt
#define gte_rtpt() __asm__ volatile("nop\nnop\n.word 0x4A280030")
#endif
#ifndef gte_nclip
#define gte_nclip() __asm__ volatile("nop\nnop\n.word 0x4B400006")
#endif
#ifndef gte_dpcs
#define gte_dpcs() __asm__ volatile("nop\nnop\n.word 0x4A780010")
#endif
#ifndef gte_stsxy
#define gte_stsxy(p) __asm__ volatile("swc2 $14, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_stsxy3c
#define gte_stsxy3c(p)                                                         \
    __asm__ volatile("swc2 $12, 0(%0)\nswc2 $13, 4(%0)\nswc2 $14, 8(%0)"       \
                     : : "r"(p) : "memory")
#endif
#ifndef gte_stsxy3_ft3
#define gte_stsxy3_ft3(p)                                                      \
    __asm__ volatile("swc2 $12, 8(%0)\nswc2 $13, 16(%0)\nswc2 $14, 24(%0)"     \
                     : : "r"(p) : "memory")
#endif
#ifndef gte_stsz4
#define gte_stsz4(a, b, c, d)                                                  \
    __asm__ volatile("swc2 $16, 0(%0)\nswc2 $17, 0(%1)\n"                      \
                     "swc2 $18, 0(%2)\nswc2 $19, 0(%3)"                        \
                     : : "r"(a), "r"(b), "r"(c), "r"(d) : "memory")
#endif
#ifndef gte_stopz
#define gte_stopz(p) __asm__ volatile("swc2 $24, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_strgb
#define gte_strgb(c) __asm__ volatile("swc2 $22, 0(%0)" : : "r"(c) : "memory")
#endif

typedef struct { s16 x, y, z, pad; } SVec_80024F30;
typedef struct { u32 addr : 24, len : 8; } Tag_80024F30;
typedef struct { s16 x, y; } Screen_80024F30;
typedef struct {
    u32 tag, color;
    Screen_80024F30 xy0;
    u32 uv0;
    Screen_80024F30 xy1;
    u32 uv1;
    Screen_80024F30 xy2;
    u32 uv2;
    Screen_80024F30 xy3;
    u32 uv3;
} Packet_80024F30;
typedef struct {
    u8 pad0[0x3C];
    u32 *order;            /* 0x1F80013C */
    u8 pad40[8];
    u32 fade;              /* 0x1F800148 */
    u8 pad4C[8];
    u32 color;             /* 0x1F800154 */
    u32 clut;              /* 0x1F800158 */
    u32 page;              /* 0x1F80015C */
    Screen_80024F30 xy[4]; /* 0x1F800160 */
    u8 pad70[0x18];
    u32 uv[2];             /* 0x1F800188 */
    u8 pad90[8];
    SVec_80024F30 corner[4]; /* 0x1F800198 */
} Scratch_80024F30;

#define SCREEN ((Screen_80024F30 *)0x1F800160)
/* Like Map_faces_draw without the off-screen test, and a face over the middle of the screen that is nearer than the
   player takes the bit at 0x1F80007C (half transparent outside scenes). A face with flag 0x01000000 that is not cut up
   and not joined to the one before is not drawn; its place in the ordering table is kept for the faces joined to it. */
void Map_faces_draw_thru(u32 *group) {
    Scratch_80024F30 *scratch = (Scratch_80024F30 *)0x1F800100;
    s32 unused[2];
    s32 opz;
    s32 depth0;
    s32 depth1; /* first holds the packed corners */
    s32 depth2; /* later the first two texture coordinates */
    s32 depth3; /* later the last two */
    s32 count;
    s32 *face; /* four corners, a byte for each of x, y and z; the flags are in the word before */
    u32 *uv;
    s32 flags;
    s32 scale;
    s32 shift;
    s32 fadeShift;
    s32 x, y, z;
    s32 near, far;
    s32 near2, far2;
    u32 mask; /* first the second word of the group, then its clut and page */
    u32 length; /* first the first word of the group */
    s32 bendX, bendY;
    u32 *order;
    Packet_80024F30 *packet;
    Packet_80024F30 *last; /* the packet of the face before, 0 if it was left out */

    mask = group[1];
    length = group[0];
    count = mask >> 24;
    face = (s32 *)(mask & 0xFFFFFF) + 1;
    uv = (u32 *)(length & 0xFFFFFF);
    mask = *(u32 *)(((length >> 22) & 0x3C) + 0x1F8001C8);
    shift = *(u8 *)0x1F800074;
    *(u32 *)0x1F8001FC = count;
    *(u32 *)0x1F800158 = mask & 0xFFFF0000;
    *(u32 *)0x1F80015C = mask << 16;
    scale = (length >> 28) + shift;
    fadeShift = shift + 9;
    x = *(s16 *)0x1F800140 << shift;
    y = *(s16 *)0x1F800142 << shift;
    z = *(s16 *)0x1F800144 << shift;
    mask = 0xFFFFFF;
    length = 0x9000000;
    last = (Packet_80024F30 *)1;
    while (count != 0) {
        flags = face[-1];
        count--;
        if ((flags << 3 < 0) && last == 0) {
            face += 4;
            uv += 2;
            continue;
        }
        depth1 = face[0];
        scratch->corner[0].x = ((s8)depth1 << scale) + x;
        scratch->corner[0].y = y - ((u8)(depth1 >> 8) << scale);
        scratch->corner[0].z = ((s8)(depth1 >> 16) << scale) + z;
        scratch->corner[1].x = ((s8)(depth1 >> 24) << scale) + x;
        depth1 = face[1];
        scratch->corner[1].y = y - ((u8)depth1 << scale);
        scratch->corner[1].z = ((s8)(depth1 >> 8) << scale) + z;
        scratch->corner[2].x = ((s8)(depth1 >> 16) << scale) + x;
        scratch->corner[2].y = y - ((u8)(depth1 >> 24) << scale);
        depth1 = face[2];
        scratch->corner[2].z = ((s8)depth1 << scale) + z;
        gte_ldv3c(&scratch->corner[0]);
        gte_rtpt();
        scratch->corner[3].x = ((s8)(depth1 >> 8) << scale) + x;
        scratch->corner[3].y = y - ((u8)(depth1 >> 16) << scale);
        scratch->corner[3].z = ((s8)(depth1 >> 24) << scale) + z;
        gte_nclip();
        *(s32 *)0x1F80014C = flags;
        gte_stopz(&opz);
        if (opz <= 0) {
            if (!(flags << 1 < 0)) {
                goto skip;
            }
            opz = -opz;
        }
        packet = *(Packet_80024F30 **)0x1F800070;
        gte_stsxy3_ft3(packet);
        gte_stsxy3c(&scratch->xy[0]);
        gte_ldv0(&scratch->corner[3]);
        gte_rtps();
        scratch->color = (flags & 0x2FFFFFF) | 0x2C000000;
        gte_stsxy(&packet->xy3);
        gte_stsxy(&scratch->xy[3]);
        gte_stsz4(&depth0, &depth1, &depth2, &depth3);
        if (depth0 < depth1) {
            near2 = depth0;
            far2 = depth1;
        } else {
            near2 = depth1;
            far2 = depth0;
        }
        if (depth2 < depth3) {
            near = depth2;
            far = depth3;
        } else {
            near = depth3;
            far = depth2;
        }
        if (near2 < near) {
            near = near2;
        }
        if (far < far2) {
            far = far2;
        }
        if (flags < 0) {
            if (!(flags << 4 < 0)) {
                depth0 = far;
            }
        } else {
            if (far < 0xC1) {
                goto skip;
            }
            if (flags << 4 < 0) {
                depth0 = far - 0x10;
            } else {
                depth0 = (far + ((depth0 + depth1 + depth2 + depth3) >> 2)) >> 1;
            }
        }
        if (!(flags << 3 < 0)) {
            gte_ldrgb(&scratch->color);
            gte_dpcs();
            scratch->fade = *(u8 *)(((depth0 >> fadeShift) & 0x1F) + 0x1F800100) << 16;
            gte_strgb(&scratch->color);
        }
        if (flags < 0 && (flags << 4 < 0)) {
            depth0 = 0x3E80;
        }
        depth2 = uv[0];
        depth3 = uv[1];
        if (!(flags << 2 < 0) || (near < 0x181 && !(flags << 7 < 0))) {
            /* A face over the middle of the screen, nearer than the player, is made half transparent. */
            if (flags > 0 && far < *(s32 *)0x1F8001C0) {
                if (SCREEN[0].x < SCREEN[1].x) {
                    near2 = SCREEN[0].x;
                    far2 = SCREEN[1].x;
                } else {
                    near2 = SCREEN[1].x;
                    far2 = SCREEN[0].x;
                }
                if (SCREEN[2].x < SCREEN[3].x) {
                    near = SCREEN[2].x;
                    far = SCREEN[3].x;
                } else {
                    near = SCREEN[3].x;
                    far = SCREEN[2].x;
                }
                if (near2 < near) {
                    near = near2;
                }
                if (far < far2) {
                    far = far2;
                }
                if (far >= 0x97 && near < 0xAA) {
                    if (SCREEN[0].y < SCREEN[1].y) {
                        near2 = SCREEN[0].y;
                        far2 = SCREEN[1].y;
                    } else {
                        near2 = SCREEN[1].y;
                        far2 = SCREEN[0].y;
                    }
                    if (SCREEN[2].y < SCREEN[3].y) {
                        near = SCREEN[2].y;
                        far = SCREEN[3].y;
                    } else {
                        near = SCREEN[3].y;
                        far = SCREEN[2].y;
                    }
                    if (near2 < near) {
                        near = near2;
                    }
                    if (far < far2) {
                        far = far2;
                    }
                    if (far >= 0x79 && near < 0xA0) {
                        scratch->color |= *(u32 *)0x1F80007C;
                    }
                }
            }
            if (opz <= 0x200) {
                goto whole;
            }
            if (opz <= 0x800) {
                bendX = (scratch->xy[0].x + scratch->xy[3].x - scratch->xy[1].x - scratch->xy[2].x) >> 1;
                bendY = (scratch->xy[0].y + scratch->xy[3].y - scratch->xy[1].y - scratch->xy[2].y) >> 1;
                if ((u32)(bendX + 3) < 7 && (u32)(bendY + 3) < 7) {
                    goto whole;
                }
            }
            if (flags << 3 < 0) {
                scratch->order = (u32 *)last;
            } else {
                scratch->order = *(u32 **)0x1F80003C + (depth0 >> 3);
            }
            scratch->uv[0] = depth2;
            scratch->uv[1] = depth3;
            packet = (Packet_80024F30 *)Map_face_split();
            if (!(flags << 3 < 0)) {
                last = packet;
            }
            goto next;
        }
    whole:
        packet->uv1 = ((u16 *)&depth2)[1] | scratch->page;
        packet->uv2 = depth3 & 0xFFFF;
        packet->uv3 = (u32)depth3 >> 16;
        if (flags << 3 < 0) {
            packet->tag = length;
            ((Tag_80024F30 *)packet)->addr = ((Tag_80024F30 *)last)->addr;
            ((Tag_80024F30 *)last)->addr = (u32)packet;
        } else {
            order = *(u32 **)0x1F80003C + (depth0 >> 3);
            *(u32 *)packet = length | *order;
            if (flags << 7 < 0) {
                last = (Packet_80024F30 *)(*(u32 **)0x1F80003C + (depth0 >> 3));
                goto next;
            }
            *order = (u32)packet & mask;
        }
        packet->uv0 = *(u16 *)&depth2 | scratch->clut | scratch->fade;
        if (!(flags << 3 < 0)) {
            last = packet;
        }
        packet->color = scratch->color;
        *(Packet_80024F30 **)0x1F800070 += 1;
        goto next;
    skip:
        if (!(flags << 3 < 0)) {
            last = 0;
        }
    next:
        face += 4;
        uv += 2;
    }
}
#undef SCREEN

/* The form of Map_model_sides_draw that draws through Map_faces_draw_dark. */
void Map_model_sides_draw_dark(u8 *node, s32 depth)
{
    extern void Map_faces_draw_dark();
    s32 count;

    count = node[0];

    /* the texture words for the face drawing */
    *(s32 *)0x1F8001C8 = ((CELL_FACES *)node)->texture_words[0];
    *(s32 *)0x1F8001CC = *(s32 *)&((CELL_FACES *)node)->texture_words[1];
    *(s32 *)0x1F8001D0 = *(s32 *)&((CELL_FACES *)node)->texture_words[2];
    node += count * 4 + 4;
    if (*(s16 *)0x1F800028 < *(s16 *)0x1F800140) {
        if (*(s16 *)0x1F80002C < *(s16 *)0x1F800144) {
            Map_faces_draw_dark(node);
            Map_faces_draw_dark(node + 0x18);
        } else {
            Map_faces_draw_dark(node + 0x10);
            Map_faces_draw_dark(node + 0x18);
        }
    } else {
        if (*(s16 *)0x1F80002C < *(s16 *)0x1F800144) {
            Map_faces_draw_dark(node);
            Map_faces_draw_dark(node + 8);
        } else {
            Map_faces_draw_dark(node + 8);
            Map_faces_draw_dark(node + 0x10);
        }
    }
    Map_faces_draw_dark(node + 0x20);
    if (*(s32 *)0x1F8001BC >= depth) {
        Map_faces_draw_dark(node + 0x28);
    }
}

/* The form of Map_model_draw that draws through Map_faces_draw_dark. */
void Map_model_draw_dark(u32 *group) {
    typedef struct { u8 pad00[0xC8]; u32 light[3]; } Scratch_80025874;
    u32 i;
    u32 count;
    u32 words;
    u8 *child;

    i = group[0];
    count = (i & 0x3F00) >> 7;
    words = i & 0xFF;
    ((Scratch_80025874 *)0x1F800100)->light[0] = group[1];
    ((Scratch_80025874 *)0x1F800100)->light[1] = group[2];
    ((Scratch_80025874 *)0x1F800100)->light[2] = group[3];
    i = 0;
    child = (u8 *)group + (words * 4 + 4);
    do {
        Map_faces_draw_dark((u32 *)child);
        i += 2;
        child += 8;
    } while (i < count);
}

/* The PS1 geometry unit, written as the SDK's inline macros do. */
#ifndef gte_ldv0
#define gte_ldv0(v) __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)" : : "r"(v))
#endif
#ifndef gte_ldv3c
#define gte_ldv3c(v)                                                           \
    __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)\n"                        \
                     "lwc2 $2, 8(%0)\nlwc2 $3, 12(%0)\n"                       \
                     "lwc2 $4, 16(%0)\nlwc2 $5, 20(%0)"                        \
                     : : "r"(v))
#endif
#ifndef gte_ldrgb
#define gte_ldrgb(c) __asm__ volatile("lwc2 $6, 0(%0)" : : "r"(c))
#endif
#ifndef gte_rtps
#define gte_rtps() __asm__ volatile("nop\nnop\n.word 0x4A180001")
#endif
#ifndef gte_rtpt
#define gte_rtpt() __asm__ volatile("nop\nnop\n.word 0x4A280030")
#endif
#ifndef gte_nclip
#define gte_nclip() __asm__ volatile("nop\nnop\n.word 0x4B400006")
#endif
#ifndef gte_dpcs
#define gte_dpcs() __asm__ volatile("nop\nnop\n.word 0x4A780010")
#endif
#ifndef gte_stsxy
#define gte_stsxy(p) __asm__ volatile("swc2 $14, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_stsxy3c
#define gte_stsxy3c(p)                                                         \
    __asm__ volatile("swc2 $12, 0(%0)\nswc2 $13, 4(%0)\nswc2 $14, 8(%0)"       \
                     : : "r"(p) : "memory")
#endif
#ifndef gte_stsxy3_ft3
#define gte_stsxy3_ft3(p)                                                      \
    __asm__ volatile("swc2 $12, 8(%0)\nswc2 $13, 16(%0)\nswc2 $14, 24(%0)"     \
                     : : "r"(p) : "memory")
#endif
#ifndef gte_stsz4
#define gte_stsz4(a, b, c, d)                                                  \
    __asm__ volatile("swc2 $16, 0(%0)\nswc2 $17, 0(%1)\n"                      \
                     "swc2 $18, 0(%2)\nswc2 $19, 0(%3)"                        \
                     : : "r"(a), "r"(b), "r"(c), "r"(d) : "memory")
#endif
#ifndef gte_stopz
#define gte_stopz(p) __asm__ volatile("swc2 $24, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_strgb
#define gte_strgb(c) __asm__ volatile("swc2 $22, 0(%0)" : : "r"(c) : "memory")
#endif

typedef struct { s16 x, y, z, pad; } SVec_80025900;
typedef struct { s16 x, y; } Screen_80025900;
typedef struct {
    u32 tag, color;
    Screen_80025900 xy0;
    u32 uv0;
    Screen_80025900 xy1;
    u32 uv1;
    Screen_80025900 xy2;
    u32 uv2;
    Screen_80025900 xy3;
    u32 uv3;
} Packet_80025900;
typedef struct {
    u8 pad0[0x3C];
    u32 *order;            /* 0x1F80013C */
    u8 pad40[8];
    u32 fade;              /* 0x1F800148 */
    u8 pad4C[8];
    u32 color;             /* 0x1F800154 */
    u32 clut;              /* 0x1F800158 */
    u32 page;              /* 0x1F80015C */
    Screen_80025900 xy[4]; /* 0x1F800160 */
    u8 pad70[0x18];
    u32 uv[2];             /* 0x1F800188 */
    u8 pad90[8];
    SVec_80025900 corner[4]; /* 0x1F800198 */
} Scratch_80025900;

#define SCREEN ((Screen_80025900 *)0x1F800160)
#define ON_SCREEN(p) ((u16)(p).x < 0x140 && (u16)(p).y < 0xF0)
#define MID_ON_SCREEN(p, q) ((u32)(((p).x + (q).x) >> 1) < 0x140 && (u32)(((p).y + (q).y) >> 1) < 0xF0)
/* Like Map_faces_draw, but a face hiding the player is made half transparent (as in Map_faces_draw_thru), and a one-sided
   face seen from behind is not dropped: beyond the player it is drawn almost black,
   unless it has flag 0x01000000. */
void Map_faces_draw_dark(u32 *group) {
    Scratch_80025900 *scratch = (Scratch_80025900 *)0x1F800100;
    s32 unused[2];
    s32 opz;
    s32 depth0;
    s32 depth1; /* first holds the packed corners */
    s32 depth2; /* later the first two texture coordinates */
    s32 depth3; /* later the last two */
    s32 count;
    s32 *face; /* four corners, a byte for each of x, y and z; the flags are in the word before */
    u32 *uv;
    s32 flags;
    s32 scale;
    s32 shift;
    s32 fadeShift;
    s32 x, y, z;
    s32 near, far;
    s32 near2, far2;
    u32 mask; /* first the second word of the group, then its clut and page */
    u32 length; /* first the first word of the group */
    s32 bendX, bendY;
    u32 *order;
    Packet_80025900 *packet;
    Packet_80025900 *last; /* the packet of the face before, 0 if it was left out */

    mask = group[1];
    length = group[0];
    count = mask >> 24;
    face = (s32 *)(mask & 0xFFFFFF) + 1;
    uv = (u32 *)(length & 0xFFFFFF);
    mask = *(u32 *)(((length >> 22) & 0x3C) + 0x1F8001C8);
    shift = *(u8 *)0x1F800074;
    *(u32 *)0x1F8001FC = count;
    *(u32 *)0x1F800158 = mask & 0xFFFF0000;
    *(u32 *)0x1F80015C = mask << 16;
    scale = (length >> 28) + shift;
    fadeShift = shift + 9;
    x = *(s16 *)0x1F800140 << shift;
    y = *(s16 *)0x1F800142 << shift;
    z = *(s16 *)0x1F800144 << shift;
    mask = 0xFFFFFF;
    length = 0x9000000;
    last = (Packet_80025900 *)1;
    while (count != 0) {
        flags = face[-1];
        count--;
        if ((flags << 3 < 0) && last == 0) {
            face += 4;
            uv += 2;
            continue;
        }
        depth1 = face[0];
        scratch->corner[0].x = ((s8)depth1 << scale) + x;
        scratch->corner[0].y = y - ((u8)(depth1 >> 8) << scale);
        scratch->corner[0].z = ((s8)(depth1 >> 16) << scale) + z;
        scratch->corner[1].x = ((s8)(depth1 >> 24) << scale) + x;
        depth1 = face[1];
        scratch->corner[1].y = y - ((u8)depth1 << scale);
        scratch->corner[1].z = ((s8)(depth1 >> 8) << scale) + z;
        scratch->corner[2].x = ((s8)(depth1 >> 16) << scale) + x;
        scratch->corner[2].y = y - ((u8)(depth1 >> 24) << scale);
        depth1 = face[2];
        scratch->corner[2].z = ((s8)depth1 << scale) + z;
        gte_ldv3c(&scratch->corner[0]);
        gte_rtpt();
        scratch->corner[3].x = ((s8)(depth1 >> 8) << scale) + x;
        scratch->corner[3].y = y - ((u8)(depth1 >> 16) << scale);
        scratch->corner[3].z = ((s8)(depth1 >> 24) << scale) + z;
        gte_nclip();
        *(s32 *)0x1F80014C = flags;
        gte_stopz(&opz);
        if (opz == 0) {
            goto skip;
        }
        if (opz < 0 && flags << 1 < 0) {
            opz = -opz;
        }
        packet = *(Packet_80025900 **)0x1F800070;
        gte_stsxy3_ft3(packet);
        gte_stsxy3c(&scratch->xy[0]);
        gte_ldv0(&scratch->corner[3]);
        gte_rtps();
        scratch->color = (flags & 0x2FFFFFF) | 0x2C000000;
        gte_stsxy(&packet->xy3);
        gte_stsxy(&scratch->xy[3]);
        gte_stsz4(&depth0, &depth1, &depth2, &depth3);
        if (!ON_SCREEN(SCREEN[0]) && !ON_SCREEN(SCREEN[1]) && !ON_SCREEN(SCREEN[2]) && !ON_SCREEN(SCREEN[3])
            && !MID_ON_SCREEN(SCREEN[0], SCREEN[3]) && !MID_ON_SCREEN(SCREEN[1], SCREEN[2])) {
            goto skip;
        }
        if (depth0 < depth1) {
            near2 = depth0;
            far2 = depth1;
        } else {
            near2 = depth1;
            far2 = depth0;
        }
        if (depth2 < depth3) {
            near = depth2;
            far = depth3;
        } else {
            near = depth3;
            far = depth2;
        }
        if (near2 < near) {
            near = near2;
        }
        if (far < far2) {
            far = far2;
        }
        if (flags < 0) {
            if (!(flags << 4 < 0)) {
                depth0 = far;
            }
        } else {
            if (far < 0xC1) {
                goto skip;
            }
            if (flags << 4 < 0) {
                depth0 = far - 0x10;
            } else {
                depth0 = (far + ((depth0 + depth1 + depth2 + depth3) >> 2)) >> 1;
            }
        }
        if (!(flags << 3 < 0)) {
            gte_ldrgb(&scratch->color);
            gte_dpcs();
            scratch->fade = *(u8 *)(((depth0 >> fadeShift) & 0x1F) + 0x1F800100) << 16;
            gte_strgb(&scratch->color);
        }
        if (flags < 0 && (flags << 4 < 0)) {
            depth0 = 0x3E80;
        }
        depth2 = uv[0];
        depth3 = uv[1];
        if (opz < 0) {
            /* The back of a face: only drawn behind the player, as a dark shape. */
            if (near <= *(s32 *)0x1F8001C0 || flags << 7 < 0) {
                goto skip;
            }
            opz = -opz;
            if (!(flags << 1 < 0)) {
                scratch->color = 0x2C010101;
                depth0 = far;
                goto whole;
            }
        }
        if (!(flags << 2 < 0) || near < 0x181) {
            /* A face over the middle of the screen, nearer than the player, is made half transparent. */
            if (flags > 0 && far < *(s32 *)0x1F8001C0) {
                if (SCREEN[0].x < SCREEN[1].x) {
                    near2 = SCREEN[0].x;
                    far2 = SCREEN[1].x;
                } else {
                    near2 = SCREEN[1].x;
                    far2 = SCREEN[0].x;
                }
                if (SCREEN[2].x < SCREEN[3].x) {
                    near = SCREEN[2].x;
                    far = SCREEN[3].x;
                } else {
                    near = SCREEN[3].x;
                    far = SCREEN[2].x;
                }
                if (near2 < near) {
                    near = near2;
                }
                if (far < far2) {
                    far = far2;
                }
                if (far >= 0x97 && near < 0xAA) {
                    if (SCREEN[0].y < SCREEN[1].y) {
                        near2 = SCREEN[0].y;
                        far2 = SCREEN[1].y;
                    } else {
                        near2 = SCREEN[1].y;
                        far2 = SCREEN[0].y;
                    }
                    if (SCREEN[2].y < SCREEN[3].y) {
                        near = SCREEN[2].y;
                        far = SCREEN[3].y;
                    } else {
                        near = SCREEN[3].y;
                        far = SCREEN[2].y;
                    }
                    if (near2 < near) {
                        near = near2;
                    }
                    if (far < far2) {
                        far = far2;
                    }
                    if (far >= 0x79 && near < 0xA0) {
                        scratch->color |= *(u32 *)0x1F80007C;
                    }
                }
            }
            if (opz <= 0x200) {
                goto whole;
            }
            if (opz <= 0x800) {
                bendX = (scratch->xy[0].x + scratch->xy[3].x - scratch->xy[1].x - scratch->xy[2].x) >> 1;
                bendY = (scratch->xy[0].y + scratch->xy[3].y - scratch->xy[1].y - scratch->xy[2].y) >> 1;
                if ((u32)(bendX + 3) < 7 && (u32)(bendY + 3) < 7) {
                    goto whole;
                }
            }
            if (flags << 3 < 0) {
                scratch->order = (u32 *)last;
            } else {
                scratch->order = *(u32 **)0x1F80003C + (depth0 >> 3);
            }
            scratch->uv[0] = depth2;
            scratch->uv[1] = depth3;
            packet = (Packet_80025900 *)Map_face_split();
            if (!(flags << 3 < 0)) {
                last = packet;
            }
            goto next;
        }
    whole:
        packet->uv1 = ((u16 *)&depth2)[1] | scratch->page;
        packet->uv2 = depth3 & 0xFFFF;
        packet->uv3 = (u32)depth3 >> 16;
        if (flags << 3 < 0) {
            packet->tag = length | last->tag;
            last->tag = ((u32)packet & mask) | length;
        } else {
            order = *(u32 **)0x1F80003C + (depth0 >> 3);
            packet->tag = length | *order;
            *order = (u32)packet & mask;
        }
        packet->uv0 = *(u16 *)&depth2 | scratch->clut | scratch->fade;
        if (!(flags << 3 < 0)) {
            last = packet;
        }
        packet->color = scratch->color;
        *(Packet_80025900 **)0x1F800070 += 1;
        goto next;
    skip:
        if (!(flags << 3 < 0)) {
            last = 0;
        }
    next:
        face += 4;
        uv += 2;
    }
}
#undef SCREEN
#undef ON_SCREEN
#undef MID_ON_SCREEN

/* The PS1 geometry unit, written as the SDK's inline macros do. */
#ifndef gte_ldv3c
#define gte_ldv3c(v)                                                           \
    __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)\n"                        \
                     "lwc2 $2, 8(%0)\nlwc2 $3, 12(%0)\n"                       \
                     "lwc2 $4, 16(%0)\nlwc2 $5, 20(%0)"                        \
                     : : "r"(v))
#endif
#ifndef gte_ldsxy3
#define gte_ldsxy3(a, b, c)                                                    \
    __asm__ volatile("mtc2 %0, $12\nmtc2 %2, $14\nmtc2 %1, $13"                \
                     : : "r"(a), "r"(b), "r"(c))
#endif
#ifndef gte_rtpt
#define gte_rtpt() __asm__ volatile("nop\nnop\n.word 0x4A280030")
#endif
#ifndef gte_nclip
#define gte_nclip() __asm__ volatile("nop\nnop\n.word 0x4B400006")
#endif
#ifndef gte_stsxy0
#define gte_stsxy0(p) __asm__ volatile("swc2 $12, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_stsxy1
#define gte_stsxy1(p) __asm__ volatile("swc2 $13, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_stsxy3
#define gte_stsxy3(a, b, c)                                                    \
    __asm__ volatile("swc2 $12, 0(%0)\nswc2 $13, 0(%1)\nswc2 $14, 0(%2)"       \
                     : : "r"(a), "r"(b), "r"(c) : "memory")
#endif
#ifndef gte_stopz
#define gte_stopz(p) __asm__ volatile("swc2 $24, 0(%0)" : : "r"(p) : "memory")
#endif

#define CORNER ((SVec_8002466C *)0x1F800198)
#define UV ((u8 *)0x1F800188)
/* A second copy of Map_face_split. No C code calls it. */
Packet_8002466C *Map_face_split_copy(void) {
    Scratch_8002466C *scratch = (Scratch_8002466C *)0x1F800100;
    SVec_8002466C mid[3];
    s32 opz;
    s32 x02, y02, z02, x13, y13, z13;
    s32 u01, v01, u02, v02, u13, v13, u23, v23;
    s32 a, b, c, d;
    u32 clut;
    u8 *corners; /* point numbers of the four quads, then of the four triangles */
    s32 i;
    Packet_8002466C **next;
    Triangle_8002466C **tnext;
    Packet_8002466C *packet;
    Triangle_8002466C *last;

    *(u32 *)0x1F800150 = *(u32 *)0x1F800154 & 0xF7FFFFFF;
    mid[0].x = (CORNER[0].x + CORNER[1].x) >> 1;
    mid[0].y = (CORNER[0].y + CORNER[1].y) >> 1;
    mid[0].z = (CORNER[0].z + CORNER[1].z) >> 1;
    x02 = (CORNER[0].x + CORNER[2].x) >> 1;
    y02 = (CORNER[0].y + CORNER[2].y) >> 1;
    z02 = (CORNER[0].z + CORNER[2].z) >> 1;
    x13 = (CORNER[3].x + CORNER[1].x) >> 1;
    y13 = (CORNER[3].y + CORNER[1].y) >> 1;
    z13 = (CORNER[3].z + CORNER[1].z) >> 1;
    mid[1].x = x02;
    mid[1].y = y02;
    mid[1].z = z02;
    mid[2].x = x13;
    mid[2].y = y13;
    mid[2].z = z13;
    gte_ldv3c(mid);
    gte_rtpt();
    mid[0].x = (x02 + x13) >> 1;
    mid[0].y = (y02 + y13) >> 1;
    mid[0].z = (z02 + z13) >> 1;
    mid[1].x = (CORNER[3].x + CORNER[2].x) >> 1;
    mid[1].y = (CORNER[3].y + CORNER[2].y) >> 1;
    mid[1].z = (CORNER[3].z + CORNER[2].z) >> 1;
    gte_stsxy3(0x1F800170, 0x1F800174, 0x1F80017C);
    gte_ldv3c(mid);
    gte_rtpt();
    u01 = (UV[0] + UV[2]) >> 1;
    v01 = (UV[1] + UV[3]) >> 1;
    u02 = (UV[0] + UV[4]) >> 1;
    v02 = (UV[1] + UV[5]) >> 1;
    u13 = (UV[2] + UV[6]) >> 1;
    v13 = (UV[3] + UV[7]) >> 1;
    u23 = (UV[4] + UV[6]) >> 1;
    v23 = (UV[5] + UV[7]) >> 1;
    UV[8] = u01;
    UV[9] = v01;
    UV[10] = u02;
    UV[11] = v02;
    UV[14] = u13;
    UV[15] = v13;
    UV[16] = u23;
    UV[17] = v23;
    UV[12] = (u01 + u23) >> 1;
    UV[13] = (v02 + v13) >> 1;
    gte_stsxy0(0x1F800178);
    gte_stsxy1(0x1F800180);
    corners = (u8 *)0x1F800120;
    clut = *(u32 *)0x1F800158 | *(u32 *)0x1F800148;
    next = (Packet_8002466C **)0x1F800070;
    i = 0;
    do {
        a = corners[i];
        b = corners[i + 1];
        c = corners[i + 2];
        d = corners[i + 3];
        packet = (*next)++;
        packet->tag = ((u32)*next & 0xFFFFFF) | 0x9000000;
        packet->xy0 = scratch->xy[a];
        packet->xy1 = scratch->xy[b];
        packet->xy2 = scratch->xy[c];
        packet->xy3 = scratch->xy[d];
        packet->color = scratch->color;
        packet->uv0 = scratch->uv[a] | clut;
        packet->uv1 = scratch->uv[b] | scratch->page;
        packet->uv2 = scratch->uv[c];
        i += 4;
        packet->uv3 = scratch->uv[d];
    } while ((s32)&corners[i] < (s32)&corners[0x10]);
    last = (Triangle_8002466C *)packet;
    tnext = (Triangle_8002466C **)0x1F800070;
    i = 0x10;
    do {
        b = corners[i];
        c = corners[i + 1];
        d = corners[i + 2];
        i += 3;
        gte_ldsxy3(scratch->xy[b], scratch->xy[c], scratch->xy[d]);
        gte_nclip();
        gte_stopz(&opz);
        if (opz > 0) {
            last = (*tnext)++;
            last->tag = ((u32)*tnext & 0xFFFFFF) | 0x7000000;
            last->xy0 = scratch->xy[b];
            last->xy1 = scratch->xy[c];
            last->xy2 = scratch->xy[d];
            last->color = scratch->flatColor;
            last->uv0 = scratch->uv[b] | clut;
            last->uv1 = scratch->uv[c] | scratch->page;
            last->uv2 = scratch->uv[d];
        }
    } while (i < 0x1C);
    ((Tag_8002466C *)last)->addr = ((Tag_8002466C *)scratch->order)->addr;
    ((Tag_8002466C *)scratch->order)->addr = (u32)(packet - 3);
    return packet;
}
#undef CORNER
#undef UV

/* The PS1 geometry unit, written as the SDK's inline macros do. */
#ifndef gte_ldv0
#define gte_ldv0(v) __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)" : : "r"(v))
#endif
#ifndef gte_rt
#define gte_rt() __asm__ volatile("nop\nnop\n.word 0x4A480012")
#endif
#ifndef gte_stlvnl
#define gte_stlvnl(v)                                                          \
    __asm__ volatile("swc2 $25, 0(%0)\nswc2 $26, 4(%0)\nswc2 $27, 8(%0)"       \
                     : : "r"(v) : "memory")
#endif

typedef struct {
    s32 xy;
    s32 z;
    u32 model; /* address in the low 24 bits */
} Cell_800267AC;
typedef struct {
    u8 pad0[0x40];
    s32 xy;
    union {
        s32 word;
        struct { u16 z, kind; } half;
    } z;
} Scratch_800267AC;
typedef struct {
    u8 pad0[8];
    void (*draw[4][4])();
} Drawers_800267AC;
typedef struct { s32 x, y, z, pad; } Vec_800267AC;

/* A second copy of Map_block_list_draw, used by draw modes 2 and 3. */
void Map_block_list_draw_copy(s32 *bitmap, s32 pass) {
    extern Drawers_800267AC Debug_text_rainbow_tbl;
    Scratch_800267AC *scratch = (Scratch_800267AC *)0x1F800100;
    s32 *visible;
    Cell_800267AC *cell;
    Cell_800267AC *end;
    Cell_800267AC *rowEnd;
    Vec_800267AC view;
    s32 bits;
    u32 entry;
    u32 model;
    u32 shape;

    visible = bitmap;
    cell = *(Cell_800267AC **)0x1F80004C;
    *visible &= 0x7FFFFFFF;
    end = cell + 0x800;
    do {
        bits = *visible;
        if (bits != 0) {
            *visible = 0;
            rowEnd = cell + 0x20;
            do {
                if (bits < 0) {
                    entry = cell->model;
                    scratch->xy = cell->xy;
                    scratch->z.word = cell->z;
                    model = entry & 0xFFFFFF;
                    gte_ldv0(&scratch->xy);
                    gte_rt();
                    gte_stlvnl(&view);
                    view.z >>= *(u8 *)0x1F800074;
                    if (view.z > 0x1C20) {
                        shape = model + 0x20;
                    } else if (view.z > 0xAF0) {
                        shape = model + 0x1C;
                    } else {
                        shape = model + 0x18;
                    }
                    if (scratch->z.half.kind == 0) {
                        shape += 0xC;
                    }
                    shape = *(u32 *)shape;
                    Debug_text_rainbow_tbl.draw[pass][shape >> 31](shape & 0xFFFFFF, view.z);
                }
                bits <<= 1;
                cell++;
            } while (cell < rowEnd);
        } else {
            cell += 0x20;
        }
        visible++;
    } while (cell < end);
}

/* The form of Map_model_sides_draw that draws through Map_faces_draw_copy. */
void Map_model_sides_draw_copy(u8 *node, s32 depth)
{
    extern void Map_faces_draw_copy();
    s32 count;

    count = node[0];

    /* the texture words for the face drawing */
    *(s32 *)0x1F8001C8 = ((CELL_FACES *)node)->texture_words[0];
    *(s32 *)0x1F8001CC = *(s32 *)&((CELL_FACES *)node)->texture_words[1];
    *(s32 *)0x1F8001D0 = *(s32 *)&((CELL_FACES *)node)->texture_words[2];
    node += count * 4 + 4;
    if (*(s16 *)0x1F800028 < *(s16 *)0x1F800140) {
        if (*(s16 *)0x1F80002C < *(s16 *)0x1F800144) {
            Map_faces_draw_copy(node);
            Map_faces_draw_copy(node + 0x18);
        } else {
            Map_faces_draw_copy(node + 0x10);
            Map_faces_draw_copy(node + 0x18);
        }
    } else {
        if (*(s16 *)0x1F80002C < *(s16 *)0x1F800144) {
            Map_faces_draw_copy(node);
            Map_faces_draw_copy(node + 8);
        } else {
            Map_faces_draw_copy(node + 8);
            Map_faces_draw_copy(node + 0x10);
        }
    }
    Map_faces_draw_copy(node + 0x20);
    if (*(s32 *)0x1F8001BC >= depth) {
        Map_faces_draw_copy(node + 0x28);
    }
}

/* The form of Map_model_draw that draws through Map_faces_draw_copy. */
void Map_model_draw_copy(u32 *group) {
    typedef struct { u8 pad00[0xC8]; u32 light[3]; } Scratch_80025874;
    u32 i;
    u32 count;
    u32 words;
    u8 *child;

    i = group[0];
    count = (i & 0x3F00) >> 7;
    words = i & 0xFF;
    ((Scratch_80025874 *)0x1F800100)->light[0] = group[1];
    ((Scratch_80025874 *)0x1F800100)->light[1] = group[2];
    ((Scratch_80025874 *)0x1F800100)->light[2] = group[3];
    i = 0;
    child = (u8 *)group + (words * 4 + 4);
    do {
        Map_faces_draw_copy((u32 *)child);
        i += 2;
        child += 8;
    } while (i < count);
}

/* The PS1 geometry unit, written as the SDK's inline macros do. */
#ifndef gte_ldv0
#define gte_ldv0(v) __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)" : : "r"(v))
#endif
#ifndef gte_ldv3c
#define gte_ldv3c(v)                                                           \
    __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)\n"                        \
                     "lwc2 $2, 8(%0)\nlwc2 $3, 12(%0)\n"                       \
                     "lwc2 $4, 16(%0)\nlwc2 $5, 20(%0)"                        \
                     : : "r"(v))
#endif
#ifndef gte_ldrgb
#define gte_ldrgb(c) __asm__ volatile("lwc2 $6, 0(%0)" : : "r"(c))
#endif
#ifndef gte_rtps
#define gte_rtps() __asm__ volatile("nop\nnop\n.word 0x4A180001")
#endif
#ifndef gte_rtpt
#define gte_rtpt() __asm__ volatile("nop\nnop\n.word 0x4A280030")
#endif
#ifndef gte_nclip
#define gte_nclip() __asm__ volatile("nop\nnop\n.word 0x4B400006")
#endif
#ifndef gte_dpcs
#define gte_dpcs() __asm__ volatile("nop\nnop\n.word 0x4A780010")
#endif
#ifndef gte_stsxy
#define gte_stsxy(p) __asm__ volatile("swc2 $14, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_stsxy3c
#define gte_stsxy3c(p)                                                         \
    __asm__ volatile("swc2 $12, 0(%0)\nswc2 $13, 4(%0)\nswc2 $14, 8(%0)"       \
                     : : "r"(p) : "memory")
#endif
#ifndef gte_stsxy3_ft3
#define gte_stsxy3_ft3(p)                                                      \
    __asm__ volatile("swc2 $12, 8(%0)\nswc2 $13, 16(%0)\nswc2 $14, 24(%0)"     \
                     : : "r"(p) : "memory")
#endif
#ifndef gte_stsz4
#define gte_stsz4(a, b, c, d)                                                  \
    __asm__ volatile("swc2 $16, 0(%0)\nswc2 $17, 0(%1)\n"                      \
                     "swc2 $18, 0(%2)\nswc2 $19, 0(%3)"                        \
                     : : "r"(a), "r"(b), "r"(c), "r"(d) : "memory")
#endif
#ifndef gte_stopz
#define gte_stopz(p) __asm__ volatile("swc2 $24, 0(%0)" : : "r"(p) : "memory")
#endif
#ifndef gte_strgb
#define gte_strgb(c) __asm__ volatile("swc2 $22, 0(%0)" : : "r"(c) : "memory")
#endif

typedef struct { s16 x, y, z, pad; } SVec_80026B04;
typedef struct { s16 x, y; } Screen_80026B04;
typedef struct {
    u32 tag, color;
    Screen_80026B04 xy0;
    u32 uv0;
    Screen_80026B04 xy1;
    u32 uv1;
    Screen_80026B04 xy2;
    u32 uv2;
    Screen_80026B04 xy3;
    u32 uv3;
} Packet_80026B04;
typedef struct {
    u8 pad0[0x3C];
    u32 *order;            /* 0x1F80013C */
    u8 pad40[8];
    u32 fade;              /* 0x1F800148 */
    u8 pad4C[8];
    u32 color;             /* 0x1F800154 */
    u32 clut;              /* 0x1F800158 */
    u32 page;              /* 0x1F80015C */
    Screen_80026B04 xy[4]; /* 0x1F800160 */
    u8 pad70[0x18];
    u32 uv[2];             /* 0x1F800188 */
    u8 pad90[8];
    SVec_80026B04 corner[4]; /* 0x1F800198 */
} Scratch_80026B04;

#define SCREEN ((Screen_80026B04 *)0x1F800160)
#define ON_SCREEN(p) ((u16)(p).x < 0x140 && (u16)(p).y < 0xF0)
#define MID_ON_SCREEN(p, q) ((u32)(((p).x + (q).x) >> 1) < 0x140 && (u32)(((p).y + (q).y) >> 1) < 0xF0)
/* A second copy of Map_faces_draw (the same steps), used by draw mode 3. */
void Map_faces_draw_copy(u32 *group) {
    Scratch_80026B04 *scratch = (Scratch_80026B04 *)0x1F800100;
    s32 unused[2];
    s32 opz;
    s32 depth0;
    s32 depth1; /* first holds the packed corners */
    s32 depth2; /* later the first two texture coordinates */
    s32 depth3; /* later the last two */
    s32 count;
    s32 *face; /* four corners, a byte for each of x, y and z; the flags are in the word before */
    u32 *uv;
    s32 flags;
    s32 scale;
    s32 shift;
    s32 fadeShift;
    s32 x, y, z;
    s32 near, far;
    s32 near2, far2;
    u32 mask; /* first the second word of the group, then its clut and page */
    u32 length; /* first the first word of the group */
    s32 bendX, bendY;
    u32 *order;
    Packet_80026B04 *packet;
    Packet_80026B04 *last; /* the packet of the face before, 0 if it was left out */

    mask = group[1];
    length = group[0];
    count = mask >> 24;
    face = (s32 *)(mask & 0xFFFFFF) + 1;
    uv = (u32 *)(length & 0xFFFFFF);
    mask = *(u32 *)(((length >> 22) & 0x3C) + 0x1F8001C8);
    shift = *(u8 *)0x1F800074;
    *(u32 *)0x1F8001FC = count;
    *(u32 *)0x1F800158 = mask & 0xFFFF0000;
    *(u32 *)0x1F80015C = mask << 16;
    scale = (length >> 28) + shift;
    fadeShift = shift + 9;
    x = *(s16 *)0x1F800140 << shift;
    y = *(s16 *)0x1F800142 << shift;
    z = *(s16 *)0x1F800144 << shift;
    mask = 0xFFFFFF;
    length = 0x9000000;
    last = (Packet_80026B04 *)1;
    while (count != 0) {
        flags = face[-1];
        count--;
        if ((flags << 3 < 0) && last == 0) {
            face += 4;
            uv += 2;
            continue;
        }
        depth1 = face[0];
        scratch->corner[0].x = ((s8)depth1 << scale) + x;
        scratch->corner[0].y = y - ((u8)(depth1 >> 8) << scale);
        scratch->corner[0].z = ((s8)(depth1 >> 16) << scale) + z;
        scratch->corner[1].x = ((s8)(depth1 >> 24) << scale) + x;
        depth1 = face[1];
        scratch->corner[1].y = y - ((u8)depth1 << scale);
        scratch->corner[1].z = ((s8)(depth1 >> 8) << scale) + z;
        scratch->corner[2].x = ((s8)(depth1 >> 16) << scale) + x;
        scratch->corner[2].y = y - ((u8)(depth1 >> 24) << scale);
        depth1 = face[2];
        scratch->corner[2].z = ((s8)depth1 << scale) + z;
        gte_ldv3c(&scratch->corner[0]);
        gte_rtpt();
        scratch->corner[3].x = ((s8)(depth1 >> 8) << scale) + x;
        scratch->corner[3].y = y - ((u8)(depth1 >> 16) << scale);
        scratch->corner[3].z = ((s8)(depth1 >> 24) << scale) + z;
        gte_nclip();
        *(s32 *)0x1F80014C = flags;
        gte_stopz(&opz);
        if (opz <= 0) {
            if (!(flags << 1 < 0)) {
                goto skip;
            }
            opz = -opz;
        }
        packet = *(Packet_80026B04 **)0x1F800070;
        gte_stsxy3_ft3(packet);
        gte_stsxy3c(&scratch->xy[0]);
        gte_ldv0(&scratch->corner[3]);
        gte_rtps();
        scratch->color = (flags & 0x2FFFFFF) | 0x2C000000;
        gte_stsxy(&packet->xy3);
        gte_stsxy(&scratch->xy[3]);
        gte_stsz4(&depth0, &depth1, &depth2, &depth3);
        if (!ON_SCREEN(SCREEN[0]) && !ON_SCREEN(SCREEN[1]) && !ON_SCREEN(SCREEN[2]) && !ON_SCREEN(SCREEN[3])
            && !MID_ON_SCREEN(SCREEN[0], SCREEN[3]) && !MID_ON_SCREEN(SCREEN[1], SCREEN[2])) {
            goto skip;
        }
        if (depth0 < depth1) {
            near2 = depth0;
            far2 = depth1;
        } else {
            near2 = depth1;
            far2 = depth0;
        }
        if (depth2 < depth3) {
            near = depth2;
            far = depth3;
        } else {
            near = depth3;
            far = depth2;
        }
        if (near2 < near) {
            near = near2;
        }
        if (far < far2) {
            far = far2;
        }
        if (flags < 0) {
            if (!(flags << 4 < 0)) {
                depth0 = far;
            }
        } else {
            if (far < 0xC1) {
                goto skip;
            }
            if (flags << 4 < 0) {
                depth0 = far - 0x10;
            } else {
                depth0 = (far + ((depth0 + depth1 + depth2 + depth3) >> 2)) >> 1;
            }
        }
        if (!(flags << 3 < 0)) {
            gte_ldrgb(&scratch->color);
            gte_dpcs();
            scratch->fade = *(u8 *)(((depth0 >> fadeShift) & 0x1F) + 0x1F800100) << 16;
            gte_strgb(&scratch->color);
        }
        if (flags < 0 && (flags << 4 < 0)) {
            depth0 = 0x3E80;
        }
        depth2 = uv[0];
        depth3 = uv[1];
        if (!(flags << 2 < 0) || near < 0x181) {
            if (opz <= 0x200) {
                goto whole;
            }
            if (opz <= 0x800) {
                bendX = (scratch->xy[0].x + scratch->xy[3].x - scratch->xy[1].x - scratch->xy[2].x) >> 1;
                bendY = (scratch->xy[0].y + scratch->xy[3].y - scratch->xy[1].y - scratch->xy[2].y) >> 1;
                if ((u32)(bendX + 3) < 7 && (u32)(bendY + 3) < 7) {
                    goto whole;
                }
            }
            if (flags << 3 < 0) {
                scratch->order = (u32 *)last;
            } else {
                scratch->order = *(u32 **)0x1F80003C + (depth0 >> 3);
            }
            scratch->uv[0] = depth2;
            scratch->uv[1] = depth3;
            packet = (Packet_80026B04 *)Map_face_split();
            if (!(flags << 3 < 0)) {
                last = packet;
            }
            goto next;
        }
    whole:
        packet->uv1 = ((u16 *)&depth2)[1] | scratch->page;
        packet->uv2 = depth3 & 0xFFFF;
        packet->uv3 = (u32)depth3 >> 16;
        if (flags << 3 < 0) {
            packet->tag = length | last->tag;
            last->tag = ((u32)packet & mask) | length;
        } else {
            order = *(u32 **)0x1F80003C + (depth0 >> 3);
            packet->tag = length | *order;
            *order = (u32)packet & mask;
        }
        packet->uv0 = *(u16 *)&depth2 | scratch->clut | scratch->fade;
        if (!(flags << 3 < 0)) {
            last = packet;
        }
        packet->color = scratch->color;
        *(Packet_80026B04 **)0x1F800070 += 1;
        goto next;
    skip:
        if (!(flags << 3 < 0)) {
            last = 0;
        }
    next:
        face += 4;
        uv += 2;
    }
}
#undef SCREEN
#undef ON_SCREEN
#undef MID_ON_SCREEN

