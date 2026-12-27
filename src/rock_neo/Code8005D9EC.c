#include "common.h"
#include "rock_neo/player_work.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
M2C_UNK Pl_shield_repair();

/* Sets the player's life to its maximum and repairs the life shield. */
void Pl_life_full_set(void) {
    extern M2C_UNK Player_work;
    ((PLAYER_WORK *)&Player_work)->life = (u16) (u16)((PLAYER_WORK *)&Player_work)->life_max;
    Pl_shield_repair();
}

/* Reports whether the life shield is not broken (byte 0xF of the life panel). With stop set, a
   broken shield is repaired and starts to come back, and 0 is returned for that call. */
s32 Pl_shield_repair_try(s32 stop)
{
    typedef struct { u8 pad0[9]; s8 mode; u8 padA[3]; s8 state; u8 padE; u8 busy; } Ch_8005DA1C;
    extern Ch_8005DA1C Hud_panel_work;

    if (stop != 0 && Hud_panel_work.busy != 0) {
        Hud_panel_work.busy = 0;
        Hud_panel_work.state = 3;
        Hud_panel_work.mode = 6;
        return 0;
    }
    return Hud_panel_work.busy == 0;
}

/* With fill set, adds 2 to the player's life up to the maximum and returns 1 once it is full.
   With fill clear, only reports whether it is full. */
s32 Pl_life_refill(s32 fill)
{
    typedef struct { u8 pad0[0x6E]; s16 life; u8 pad70[0x40]; s16 max; } Pl_8005DA78;
    extern Pl_8005DA78 Player_work;

    if (fill != 0) {
        s16 *cur = &Player_work.life;
        s16 now = *cur;
        s16 max = Player_work.max;

        if (now + 2 >= max) {
            *cur = max;
            return 1;
        }
        *cur = now + 2;
        return 0;
    }
    return Player_work.life == Player_work.max;
}
/* The same for the ammo of the special weapon at player 0x172, 0x10 a call. Returns 1 at once
   for a weapon with unlimited ammo. */
s32 Pl_ammo_refill(s32 fill)
{
    extern M2C_UNK Player_work;
    s32 Weapon_ammo_max_get();
    u8 *player = (u8 *)&Player_work;
    s32 max = Weapon_ammo_max_get(player, *(s8 *)((u8 *)&Player_work + 0x172));

    if (max == 0x7FFF) {
        return 1;
    }
        if (fill != 0) {
            s16 *cur = (s16 *)(player + *(s8 *)((u8 *)&Player_work + 0x172) * 8 + 0x4FA);
            s16 now = *cur;

            if (now + 0x10 >= max) {
                *cur = max;
                return 1;
            }
            *cur = now + 0x10;
            return 0;
        }
    return *(s16 *)(player + *(s8 *)((u8 *)&Player_work + 0x172) * 8 + 0x4FA) == max;
}

/* Sets up the fog bits of the small map: all set (nothing seen), or with restore copied from
   the loaded save. */
void Area_map_fog_init(s32 restore) {
    extern u8 Save_map_fog_bits[];
    extern s32 Area_map_fog_bits[];
    void func_800176DC();
    s32 i;
    s32 none;

    if (restore == 0) {
        none = -1;
        for (i = 0x27f; i >= 0; i--) {
            Area_map_fog_bits[i] = none;
        }
    } else {
        func_800176DC(Save_map_fog_bits, Area_map_fog_bits, 0x50);
    }
}

/* Gives the current stage and area its map: the small one on the screen, and the full-screen
   one that Select opens while Area_map_flags is not 0. tiles is the area's map picture, one byte per map square; 0, or a stage and area with no row in Area_map_tbl,
   turns it off. */
void Area_map_set(s32 tiles)
{
    typedef struct { u8 area; u8 room; u8 width; u8 height; s32 bits; s16 x; s16 z; } Map_8005DC10;
    extern Map_8005DC10 Area_map_tbl[];
    extern s32 Area_map_flags;
    extern s32 Area_map_kind_ptr;
    extern s32 Area_map_index;
    extern s32 Area_map_fog_ptr;
    extern u8 Game_work[];
    s32 i;

    Area_map_flags = 0;
    if (tiles != 0) {
        for (i = 0; i < 0x40; i++) {
            if (Area_map_tbl[i].area == 0xFF) {
                break;
            }
            if (Area_map_tbl[i].area == *(s8 *)&Game_work[0x50] && Area_map_tbl[i].room == *(s8 *)&Game_work[0x51]) {
                Area_map_flags = 3;
                Area_map_kind_ptr = tiles;
                Area_map_index = i;
                Area_map_fog_ptr = Area_map_tbl[i].bits;
                break;
            }
        }
    }
}

M2C_UNK Area_map_reveal();
M2C_UNK Area_map_mini_draw();

/* Once a frame: reveals the small map round the player and draws it. */
void Area_map_mini_run(void) {
    Area_map_reveal();
    Area_map_mini_draw();
}

/* Clears the fog bits of the 3 by 3 map squares around the player; a square is 0x200 units. */
M2C_UNK Area_map_reveal(void)
{
    extern M2C_UNK Player_work;
    typedef struct { s8 v[9]; } Offsets_8005DCDC;
    typedef struct { u8 area; u8 room; u8 width; u8 height; u8 *bits; s16 x; s16 z; } Map_8005DCDC;
    extern Map_8005DCDC Area_map_tbl[];
    extern Offsets_8005DCDC Area_map_reveal_x_offsets;
    extern Offsets_8005DCDC Area_map_reveal_z_offsets;
    extern s32 Area_map_flags;
    extern s32 Area_map_index;
    extern u8 *Area_map_fog_ptr;
    Offsets_8005DCDC dx = Area_map_reveal_x_offsets;
    Offsets_8005DCDC dz = Area_map_reveal_z_offsets;
    s32 i;

    if (Area_map_flags & 1) {
        u32 width;
        u32 height;
        s32 mapX;
        s32 mapZ;
        s32 col;
        s32 row;

        width = Area_map_tbl[Area_map_index].width;
        mapX = Area_map_tbl[Area_map_index].x;
        col = (((PLAYER_WORK *)&Player_work)->x - mapX) >> 9;
        height = Area_map_tbl[Area_map_index].height;
        mapZ = Area_map_tbl[Area_map_index].z;
        row = (((PLAYER_WORK *)&Player_work)->z - mapZ) >> 9;

        for (i = 0; i < 9; i++) {
            u32 x = col + dx.v[i];
            u32 z = row + dz.v[i];

            if (x < width && z < height) {
                Area_map_fog_ptr[(s32)(width * z + x) >> 3] &= ~(0x80 >> (x & 7));
            }
        }
    }
}

/* Draws the small map: 11 by 11 squares of 6 pixels round the player, clipped to a grey see-through
   box of 54 by 54 pixels that shows the middle 9 by 9. Nothing is drawn while Game_work+0x59
   is set. */
M2C_UNK Area_map_mini_draw(void)
{
    extern M2C_UNK Player_work;
    typedef struct { u8 area; u8 room; u8 width; u8 height; s32 bits; s16 x; s16 z; } Map_8005DE28;
    typedef struct { s16 x; s16 y; } Pos_8005DE28;
    extern Map_8005DE28 Area_map_tbl[];
    extern u8 Game_work[];
    extern s32 Area_map_flags;
    extern s32 Area_map_mini_x;
    extern s32 Area_map_mini_y;
    extern s32 Area_map_mini_placed;
    extern s32 Area_map_cell_size;
    extern s32 Area_map_index;
    void Area_map_cells_draw();
    void Area_map_mini_bg_draw();
    Pos_8005DE28 origin;
    Pos_8005DE28 size;
    Pos_8005DE28 marker;
    Pos_8005DE28 box[2];
    s32 x;
    s32 y;
    s32 mapX;
    s32 mapZ;

    if ((s8)Game_work[0x59] == 0 && (Area_map_flags & 2)) {
        if (Area_map_mini_placed == 0) {
            Area_map_mini_x = 8;
            Area_map_mini_y = 0x60;
        }
        y = Area_map_mini_y;
        mapX = Area_map_tbl[Area_map_index].x;
        mapZ = Area_map_tbl[Area_map_index].z;
        x = Area_map_mini_x;
        Area_map_cell_size = 6;
        origin.x = x;
        origin.y = y;
        size.x = 0xB;
        size.y = 0xB;
        marker.x = ((((PLAYER_WORK *)&Player_work)->x - mapX) >> 9) - 5;
        marker.y = ((((PLAYER_WORK *)&Player_work)->z - mapZ) >> 9) - 5;
        box[0].x = x + 6;
        box[0].y = y - 0x3C;
        box[1].x = 0x36;
        box[1].y = 0x36;
        Area_map_cells_draw(&origin, &size, &marker, box);
        Area_map_mini_bg_draw(box);
    }
}

