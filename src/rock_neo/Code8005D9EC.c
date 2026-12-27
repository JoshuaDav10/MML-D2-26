#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
M2C_UNK func_8005D9C4();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8005D9EC(void) {
    extern M2C_UNK Player_work;
    M2C_FIELD(&Player_work, u16 *, 0x6E) = (u16) M2C_FIELD(&Player_work, u16 *, 0xB0);
    func_8005D9C4();
}

/* Stops the busy channel on request; otherwise reports whether it is idle. */
s32 func_8005DA1C(s32 stop)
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

/* Refills the gauge by 2 per call (or checks that it is full). */
s32 func_8005DA78(s32 fill)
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
/* Refills the equipped weapon's ammunition by 0x10 per call (or checks that it is full). */
s32 func_8005DAEC(s32 fill)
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

/* Clears the area object table, or restores it from the saved copy. */
void func_8005DBB4(s32 restore) {
    extern u8 D_800B7030[];
    extern s32 D_800BC9B8[];
    void func_800176DC();
    s32 i;
    s32 none;

    if (restore == 0) {
        none = -1;
        for (i = 0x27f; i >= 0; i--) {
            D_800BC9B8[i] = none;
        }
    } else {
        func_800176DC(D_800B7030, D_800BC9B8, 0x50);
    }
}

/* Finds the map record for the current area and room and arms the map display. */
void func_8005DC10(s32 arg)
{
    typedef struct { u8 area; u8 room; u8 width; u8 height; s32 bits; s16 x; s16 z; } Map_8005DC10;
    extern Map_8005DC10 D_8008D19C[];
    extern s32 D_80098004;
    extern s32 D_8009878C;
    extern s32 D_80098794;
    extern s32 D_8009882C;
    extern u8 Game_work[];
    s32 i;

    D_80098004 = 0;
    if (arg != 0) {
        for (i = 0; i < 0x40; i++) {
            if (D_8008D19C[i].area == 0xFF) {
                break;
            }
            if (D_8008D19C[i].area == *(s8 *)&Game_work[0x50] && D_8008D19C[i].room == *(s8 *)&Game_work[0x51]) {
                D_80098004 = 3;
                D_8009878C = arg;
                D_80098794 = i;
                D_8009882C = D_8008D19C[i].bits;
                break;
            }
        }
    }
}

M2C_UNK func_8005DCDC();
M2C_UNK func_8005DE28();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8005DCB4(void) {
    func_8005DCDC();
    func_8005DE28();
}

/* Clears the fog bits of the 3x3 map cells around the player. */
M2C_UNK func_8005DCDC(void)
{
    extern M2C_UNK Player_work;
    typedef struct { s8 v[9]; } Offsets_8005DCDC;
    typedef struct { u8 area; u8 room; u8 width; u8 height; u8 *bits; s16 x; s16 z; } Map_8005DCDC;
    extern Map_8005DCDC D_8008D19C[];
    extern Offsets_8005DCDC D_80098038;
    extern Offsets_8005DCDC D_80098044;
    extern s32 D_80098004;
    extern s32 D_80098794;
    extern u8 *D_8009882C;
    Offsets_8005DCDC dx = D_80098038;
    Offsets_8005DCDC dz = D_80098044;
    s32 i;

    if (D_80098004 & 1) {
        u32 width;
        u32 height;
        s32 mapX;
        s32 mapZ;
        s32 col;
        s32 row;

        width = D_8008D19C[D_80098794].width;
        mapX = D_8008D19C[D_80098794].x;
        col = (*(s16 *)((u8 *)&Player_work + 0x14) - mapX) >> 9;
        height = D_8008D19C[D_80098794].height;
        mapZ = D_8008D19C[D_80098794].z;
        row = (*(s16 *)((u8 *)&Player_work + 0x18) - mapZ) >> 9;

        for (i = 0; i < 9; i++) {
            u32 x = col + dx.v[i];
            u32 z = row + dz.v[i];

            if (x < width && z < height) {
                D_8009882C[(s32)(width * z + x) >> 3] &= ~(0x80 >> (x & 7));
            }
        }
    }
}

/* Draws the map frame and the player's marker on it. */
M2C_UNK func_8005DE28(void)
{
    extern M2C_UNK Player_work;
    typedef struct { u8 area; u8 room; u8 width; u8 height; s32 bits; s16 x; s16 z; } Map_8005DE28;
    typedef struct { s16 x; s16 y; } Pos_8005DE28;
    extern Map_8005DE28 D_8008D19C[];
    extern u8 Game_work[];
    extern s32 D_80098004;
    extern s32 D_80098014;
    extern s32 D_80098018;
    extern s32 D_8009801C;
    extern s32 D_80098034;
    extern s32 D_80098794;
    void func_8005E144();
    void func_8005E9F8();
    Pos_8005DE28 origin;
    Pos_8005DE28 size;
    Pos_8005DE28 marker;
    Pos_8005DE28 box[2];
    s32 x;
    s32 y;
    s32 mapX;
    s32 mapZ;

    if ((s8)Game_work[0x59] == 0 && (D_80098004 & 2)) {
        if (D_8009801C == 0) {
            D_80098014 = 8;
            D_80098018 = 0x60;
        }
        y = D_80098018;
        mapX = D_8008D19C[D_80098794].x;
        mapZ = D_8008D19C[D_80098794].z;
        x = D_80098014;
        D_80098034 = 6;
        origin.x = x;
        origin.y = y;
        size.x = 0xB;
        size.y = 0xB;
        marker.x = ((*(s16 *)((u8 *)&Player_work + 0x14) - mapX) >> 9) - 5;
        marker.y = ((*(s16 *)((u8 *)&Player_work + 0x18) - mapZ) >> 9) - 5;
        box[0].x = x + 6;
        box[0].y = y - 0x3C;
        box[1].x = 0x36;
        box[1].y = 0x36;
        func_8005E144(&origin, &size, &marker, box);
        func_8005E9F8(box);
    }
}

