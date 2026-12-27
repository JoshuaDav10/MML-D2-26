#include "common.h"

/* Keep these routines in link order. */
/* One frame of the full-screen area map: the direction buttons scroll it (32 each way), then the map and
   its background are drawn. Does nothing unless bit 1 of Area_map_flags is set. */
void Area_map_screen_run(void)
{
    typedef struct { u8 area; u8 room; u8 width; u8 height; s32 bits; s16 x; s16 z; } Map_8005DF4C;
    typedef struct { s16 x; s16 y; } Pos_8005DF4C;
    extern Map_8005DF4C Area_map_tbl[];
    extern s32 Area_map_flags;
    extern s32 Area_map_cell_size;
    extern s32 Area_map_index;
    extern s16 Area_map_scroll_x;
    extern s16 Area_map_scroll_y;
    extern u16 Pad_held;
    void Area_map_cells_draw();
    void Area_map_screen_bg_draw();
    Pos_8005DF4C origin;
    Pos_8005DF4C size;
    Pos_8005DF4C marker;
    Pos_8005DF4C box[2];
    u32 scale;
    u32 cols;
    u32 rows;
    u16 pad;

    if (Area_map_flags & 2) {
        pad = Pad_held;
        if (pad & 0x10) {
            Area_map_scroll_y -= 2;
        }
        if (pad & 0x40) {
            Area_map_scroll_y += 2;
        }
        if (pad & 0x80) {
            Area_map_scroll_x -= 2;
        }
        if (pad & 0x20) {
            Area_map_scroll_x += 2;
        }
        if (Area_map_scroll_x < -0x20) {
            Area_map_scroll_x = -0x20;
        }
        if (Area_map_scroll_x > 0x20) {
            Area_map_scroll_x = 0x20;
        }
        if (Area_map_scroll_y < -0x20) {
            Area_map_scroll_y = -0x20;
        }
        if (Area_map_scroll_y > 0x20) {
            Area_map_scroll_y = 0x20;
        }
        scale = 6;
        cols = 0x140 / scale;
        rows = 0xF0 / scale;
        Area_map_cell_size = scale;
        size.x = Area_map_tbl[Area_map_index].width;
        size.y = Area_map_tbl[Area_map_index].height;
        marker.x = 0;
        marker.y = 0;
        box[0].x = 0;
        box[0].y = 0;
        box[1].x = 0x140;
        box[1].y = 0xF0;
        origin.x = Area_map_scroll_x + ((((cols - size.x) * scale) >> 1) + 1);
        origin.y = Area_map_scroll_y - ((((rows - size.y) * scale) >> 1) - 0xF0);
        Area_map_cells_draw(&origin, &size, &marker, box);
        Area_map_screen_bg_draw(box);
    }
}

/* Draws part of the area map: one textured square for each explored cell (its picture picked by the
   cell's kind, 0 to 19) clipped to a box, and the arrow showing the player's place and heading.
   A set bit in Area_map_fog_ptr leaves a cell out. The arrow itself is not clipped. */
void Area_map_cells_draw(void *originArg, void *sizeArg, void *markerArg, void *boxArg) {
    typedef struct { u32 addr : 24; u32 len : 8; } Tag_8005E144;
    typedef struct { s16 x, y; } Pos_8005E144;
    typedef struct { s16 x, y, w, h; } Rect_8005E144;
    typedef struct {
        u32 tag;
        u32 c0; s16 x0, y0;
        u32 c1; s16 x1, y1;
        u32 c2; s16 x2, y2;
        u32 c3; s16 x3, y3;
    } Arrow_8005E144;
    typedef struct {
        u32 tag;
        u32 color;
        u32 xy0; u32 uv0;
        u32 xy1; u32 uv1;
        u32 xy2; u32 uv2;
        u32 xy3; u32 uv3;
    } Tile_8005E144;
    typedef struct { u32 tag; u32 code[2]; } Area_8005E144;
    typedef struct { u8 area; u8 room; u8 width; u8 height; s32 bits; s16 x; s16 z; } Map_8005E144;
    typedef struct {
        u8 pad0[0x14];
        s16 x, y, z;
        u8 pad1A[0x56 - 0x1A];
        s16 turn;
    } Player_8005E144;
    extern Map_8005E144 Area_map_tbl[];
    extern Rect_8005E144 Area_map_draw_area_tbl[];
    extern Player_8005E144 Player_work;
    extern s32 Area_map_cell_size;
    extern s32 Area_map_index;
    extern u8 *Area_map_kind_ptr;
    extern u8 *Area_map_fog_ptr;
    extern u8 *Draw_buf_now;
    s32 rsin();
    s32 rcos();
    void SetDrawArea();
    Pos_8005E144 *origin = originArg;
    Pos_8005E144 *size = sizeArg;
    Pos_8005E144 *marker = markerArg;
    Rect_8005E144 *box = boxArg;
    Rect_8005E144 clip;
    Arrow_8005E144 *arrow;
    Tile_8005E144 *tile;
    Area_8005E144 *area;
    s32 width;
    s32 height;
    s32 turn;
    s32 centerX;
    s32 centerY;
    u32 scale;
    s32 row;
    s32 col;

    if (box->x + box->w < 0) {
        return;
    }
    width = Area_map_tbl[Area_map_index].width;
    height = Area_map_tbl[Area_map_index].height;
    arrow = *(Arrow_8005E144 **)0x1F800070;
    *(u8 **)0x1F800070 = (u8 *)arrow + 0x24;
    *(u32 *)arrow = 0x08000000;
    arrow->c0 = 0x3800FFFF;
    arrow->c1 = 0xFFFF;
    arrow->c2 = 0xFF;
    arrow->c3 = 0xFF;
    scale = Area_map_cell_size;
    centerX = origin->x + (((Player_work.x - Area_map_tbl[Area_map_index].x) >> 9) - marker->x) * scale + (scale >> 1);
    centerY = origin->y - (((Player_work.z - Area_map_tbl[Area_map_index].z) >> 9) - marker->y) * scale - (scale >> 1);
    turn = -Player_work.turn;
    arrow->x0 = ((rsin(turn - 0x40) * 6 + 0x800) >> 12) + centerX;
    arrow->y0 = ((rcos(turn - 0x40) * 6 + 0x800) >> 12) + centerY;
    arrow->x1 = ((rsin(turn + 0x40) * 6 + 0x800) >> 12) + centerX;
    arrow->y1 = ((rcos(turn + 0x40) * 6 + 0x800) >> 12) + centerY;
    arrow->x2 = ((rsin(turn + 0x600) * 4 + 0x800) >> 12) + centerX;
    arrow->y2 = ((rcos(turn + 0x600) * 4 + 0x800) >> 12) + centerY;
    arrow->x3 = ((rsin(turn - 0x600) * 4 + 0x800) >> 12) + centerX;
    arrow->y3 = ((rcos(turn - 0x600) * 4 + 0x800) >> 12) + centerY;
    ((Tag_8005E144 *)arrow)->addr = ((Tag_8005E144 *)(Draw_buf_now + 0x78))->addr;
    ((Tag_8005E144 *)(Draw_buf_now + 0x78))->addr = (u32)arrow;

    area = (*(Area_8005E144 **)0x1F800070)++;
    SetDrawArea(area, &Area_map_draw_area_tbl[*(u8 *)0x1F800000]);
    ((Tag_8005E144 *)area)->addr = ((Tag_8005E144 *)(Draw_buf_now + 0x78))->addr;
    ((Tag_8005E144 *)(Draw_buf_now + 0x78))->addr = (u32)area;

    for (row = 0; row < size->y; row++) {
        if ((u32)(marker->y + row) >= (u32)height) {
            continue;
        }
        for (col = 0; col < size->x; col++) {
            s32 x0;
            s32 x1;
            s32 y0;
            s32 y1;

            if ((u32)(marker->x + col) >= (u32)width) {
                continue;
            }
            if ((s8)(Area_map_fog_ptr[(width * (marker->y + row) + (marker->x + col)) >> 3] << ((marker->x + col) & 7)) < 0) {
                continue;
            }
            tile = (*(Tile_8005E144 **)0x1F800070)++;
            *(u32 *)tile = 0x09000000;
            tile->color = 0x2EC0C0C0;
            x0 = origin->x + col * Area_map_cell_size;
            y1 = origin->y - row * Area_map_cell_size;
            x1 = x0 + Area_map_cell_size;
            y0 = y1 - Area_map_cell_size;
            tile->xy0 = (y0 << 16) | (x0 & 0xFFFF);
            tile->xy1 = (y0 << 16) | (x1 & 0xFFFF);
            tile->xy2 = (y1 << 16) | (x0 & 0xFFFF);
            tile->xy3 = (y1 << 16) | (x1 & 0xFFFF);
            switch ((Area_map_kind_ptr + (marker->y + row) * width)[marker->x + col]) {
            case 0:
            default:
                tile->uv0 = 0x3E748109;
                tile->uv1 = 0x000D810F;
                tile->uv2 = 0x8709;
                tile->uv3 = 0x870F;
                break;
            case 1:
                tile->uv0 = 0x3E748101;
                tile->uv1 = 0x000D8107;
                tile->uv2 = 0x8701;
                tile->uv3 = 0x8707;
                break;
            case 2:
                tile->uv0 = 0x3E748111;
                tile->uv1 = 0x000D8117;
                tile->uv2 = 0x8711;
                tile->uv3 = 0x8717;
                break;
            case 3:
                tile->uv0 = 0x3E748119;
                tile->uv1 = 0x000D811F;
                tile->uv2 = 0x8719;
                tile->uv3 = 0x871F;
                break;
            case 4:
                tile->uv0 = 0x3E748121;
                tile->uv1 = 0x000D8127;
                tile->uv2 = 0x8721;
                tile->uv3 = 0x8727;
                break;
            case 5:
                tile->uv0 = 0x3E748129;
                tile->uv1 = 0x000D812F;
                tile->uv2 = 0x8729;
                tile->uv3 = 0x872F;
                break;
            case 6:
                tile->uv0 = 0x3E748131;
                tile->uv1 = 0x000D8137;
                tile->uv2 = 0x8731;
                tile->uv3 = 0x8737;
                break;
            case 7:
                tile->uv0 = 0x3E748139;
                tile->uv1 = 0x000D813F;
                tile->uv2 = 0x8739;
                tile->uv3 = 0x873F;
                break;
            case 8:
                tile->uv0 = 0x3E748141;
                tile->uv1 = 0x000D8147;
                tile->uv2 = 0x8741;
                tile->uv3 = 0x8747;
                break;
            case 9:
                tile->uv0 = 0x3E748149;
                tile->uv1 = 0x000D814F;
                tile->uv2 = 0x8749;
                tile->uv3 = 0x874F;
                break;
            case 10:
                tile->uv0 = 0x3E748909;
                tile->uv1 = 0x000D890F;
                tile->uv2 = 0x8F09;
                tile->uv3 = 0x8F0F;
                break;
            case 11:
                tile->uv0 = 0x3E748901;
                tile->uv1 = 0x000D8907;
                tile->uv2 = 0x8F01;
                tile->uv3 = 0x8F07;
                break;
            case 12:
                tile->uv0 = 0x3E748911;
                tile->uv1 = 0x000D8917;
                tile->uv2 = 0x8F11;
                tile->uv3 = 0x8F17;
                break;
            case 13:
                tile->uv0 = 0x3E748919;
                tile->uv1 = 0x000D891F;
                tile->uv2 = 0x8F19;
                tile->uv3 = 0x8F1F;
                break;
            case 14:
                tile->uv0 = 0x3E748921;
                tile->uv1 = 0x000D8927;
                tile->uv2 = 0x8F21;
                tile->uv3 = 0x8F27;
                break;
            case 15:
                tile->uv0 = 0x3E748929;
                tile->uv1 = 0x000D892F;
                tile->uv2 = 0x8F29;
                tile->uv3 = 0x8F2F;
                break;
            case 16:
                tile->uv0 = 0x3E748931;
                tile->uv1 = 0x000D8937;
                tile->uv2 = 0x8F31;
                tile->uv3 = 0x8F37;
                break;
            case 17:
                tile->uv0 = 0x3E748939;
                tile->uv1 = 0x000D893F;
                tile->uv2 = 0x8F39;
                tile->uv3 = 0x8F3F;
                break;
            case 18:
                tile->uv0 = 0x3E748941;
                tile->uv1 = 0x000D8947;
                tile->uv2 = 0x8F41;
                tile->uv3 = 0x8F47;
                break;
            case 19:
                tile->uv0 = 0x3E748949;
                tile->uv1 = 0x000D894F;
                tile->uv2 = 0x8F49;
                tile->uv3 = 0x8F4F;
                break;
            }
            ((Tag_8005E144 *)tile)->addr = ((Tag_8005E144 *)(Draw_buf_now + 0x78))->addr;
            ((Tag_8005E144 *)(Draw_buf_now + 0x78))->addr = (u32)tile;
        }
    }

    area = (*(Area_8005E144 **)0x1F800070)++;
    clip.x = box->x;
    clip.y = box->y + *(u8 *)0x1F800000 * 256;
    clip.w = box->w;
    clip.h = box->h;
    SetDrawArea(area, &clip);
    ((Tag_8005E144 *)area)->addr = ((Tag_8005E144 *)(Draw_buf_now + 0x78))->addr;
    ((Tag_8005E144 *)(Draw_buf_now + 0x78))->addr = (u32)area;
}

/* Draws a half-transparent grey rectangle (x, y, width, height); used behind the small area map. */
void Area_map_mini_bg_draw(void *area)
{
    typedef struct { u32 addr : 24; u32 len : 8; } Tag_8005E9F8;
    typedef struct { u32 tag; u32 color; s16 x0, y0, x1, y1, x2, y2, x3, y3; } Quad_8005E9F8;
    typedef struct { u16 x, y, w, h; } Rect_8005E9F8;
    extern u8 *Draw_buf_now;
    Rect_8005E9F8 *rect = area;
    Quad_8005E9F8 *prim;

    prim = *(Quad_8005E9F8 **)0x1F800070;
    *(u8 **)0x1F800070 = (u8 *)prim + 0x18;
    prim->tag = 0x05000000;
    prim->color = 0x2A808080;
    prim->x0 = prim->x2 = rect->x;
    prim->x1 = prim->x3 = rect->x + rect->w;
    prim->y0 = prim->y1 = rect->y;
    prim->y2 = prim->y3 = rect->y + rect->h;
    ((Tag_8005E9F8 *)prim)->addr = ((Tag_8005E9F8 *)(Draw_buf_now + 0x78))->addr;
    ((Tag_8005E9F8 *)(Draw_buf_now + 0x78))->addr = (u32)prim;
}

/* Draws the full-screen map's background: two shaded quads of 320 by 120, one above the other. */
void Area_map_screen_bg_draw(void)
{
    typedef struct { u32 addr : 24; u32 len : 8; } Tag_8005EAA8;
    typedef struct { u32 tag; u32 c0; s16 x0, y0; u32 c1; s16 x1, y1; u32 c2; s16 x2, y2; u32 c3; s16 x3, y3; } Quad_8005EAA8;
    typedef struct { u32 c0, c1, c2, c3; } Colors_8005EAA8;
    extern Colors_8005EAA8 Area_map_bg_color_tbl[];
    extern u8 *Draw_buf_now;
    Quad_8005EAA8 *prim;
    s32 i;

    for (i = 0; i < 2; i++) {
        prim = *(Quad_8005EAA8 **)0x1F800070;
        *(u8 **)0x1F800070 = (u8 *)prim + 0x24;
        *(u32 *)prim = 0x08000000;
        prim->c0 = Area_map_bg_color_tbl[i].c0 | 0x38000000;
        prim->c1 = Area_map_bg_color_tbl[i].c1;
        prim->c2 = Area_map_bg_color_tbl[i].c2;
        prim->c3 = Area_map_bg_color_tbl[i].c3;
        prim->x0 = prim->x2 = 0;
        prim->x1 = prim->x3 = 0x140;
        prim->y0 = prim->y1 = i * 0x78;
        prim->y2 = prim->y3 = (i + 1) * 0x78;
        ((Tag_8005EAA8 *)prim)->addr = ((Tag_8005EAA8 *)(Draw_buf_now + 0x78))->addr;
        ((Tag_8005EAA8 *)(Draw_buf_now + 0x78))->addr = (u32)prim;
    }
}

