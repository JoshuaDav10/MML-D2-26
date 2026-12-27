#include "common.h"

/* Keep these routines in link order. */
extern s8 Hud_shield_timer;
extern u8 Hud_shield_state;
extern u8 Hud_shield_broken;

/* Brings the life shield back when it is down or going down and not broken: starts the 6 frame change of
   the life gauge back from red (state 3). The reverse of Pl_shield_drop. */
void Pl_shield_restore(void) {
    if ((Hud_shield_broken != 1) && ((u32) (Hud_shield_state - 1) < 2U)) {
        Hud_shield_state = 3;
        Hud_shield_timer = 6;
    }
}

/* Claims a free life bar (panels 2 to 4) for `owner` at (x, y); `kind`: low 4 bits the look, high 4
   bits how far the life is shifted down. The bar's colour is left as it was. Does nothing when all three
   bars are taken. No caller is known. */
void Hud_bar_alloc(s32 owner, s16 x, s16 y, s8 kind)
{
    typedef struct { s8 state; u8 pad01[0xB]; s8 kind; u8 active; u8 pad0E[2]; s32 extra; u8 pad14[4]; s16 x; s16 y; u8 pad1C[4]; s32 owner; } Slot_8005D574;
    extern Slot_8005D574 Hud_panel_work[];
    extern u32 Hud_bar_count;
    u32 i;

    if (Hud_bar_count < 3) {
        for (i = 0; i < 3; i++) {
            if (Hud_panel_work[i + 2].state == 0) {
                goto found;
            }
        }
        return;
found:
        Hud_panel_work[i + 2].x = x;
        Hud_panel_work[i + 2].y = y;
        Hud_panel_work[i + 2].owner = owner;
        Hud_bar_count++;
        Hud_panel_work[i + 2].state = 3;
        Hud_panel_work[i + 2].kind = kind;
        Hud_panel_work[i + 2].active = 1;
    }
}

/* As Hud_bar_alloc, and also sets the bar's colour (`extra`, an RGB word). */
void Hud_bar_color_alloc(s32 owner, s16 x, s16 y, s8 kind, s32 extra)
{
    typedef struct { s8 state; u8 pad01[0xB]; s8 kind; u8 active; u8 pad0E[2]; s32 extra; u8 pad14[4]; s16 x; s16 y; u8 pad1C[4]; s32 owner; } Slot_8005D620;
    extern Slot_8005D620 Hud_panel_work[];
    extern u32 Hud_bar_count;
    typedef struct { s32 extra; u8 pad04[0x20]; } Extra_8005D620;
    extern Extra_8005D620 Hud_bar_color_tbl[];
    u32 i;

    if (Hud_bar_count < 3) {
        for (i = 0; i < 3; i++) {
            if (Hud_panel_work[i + 2].state == 0) {
                goto found;
            }
        }
        return;
found:
        Hud_panel_work[i + 2].x = x;
        Hud_panel_work[i + 2].y = y;
        Hud_bar_count++;
        Hud_panel_work[i + 2].state = 3;
        Hud_panel_work[i + 2].active = 1;
        Hud_panel_work[i + 2].kind = kind;
        Hud_bar_color_tbl[i].extra = extra;
        Hud_panel_work[i + 2].owner = owner;
    }
}

/* Frees the life bar that belongs to `owner`, if it has one. */
void Hud_bar_free(s32 owner)
{
    typedef struct { s8 state; u8 pad01[3]; s32 w04; s32 w08; s32 w0C; s32 w10; s32 w14; s32 w18; s32 w1C; s32 owner; } Slot_8005D6E8;
    extern Slot_8005D6E8 Hud_panel_work[];
    extern u32 Hud_bar_count;
    u32 i;
    s32 n;

    for (i = 0; i < 3; i++) {
        n = i + 2;
        if (Hud_panel_work[n].state != 0 && Hud_panel_work[n].owner == owner) {
            goto found;
        }
    }
    return;
found:
    Hud_bar_count--;
    ((s32 *)&Hud_panel_work[n])[0] = 0;
    ((s32 *)&Hud_panel_work[n])[1] = 0;
    ((s32 *)&Hud_panel_work[n])[2] = 0;
    ((s32 *)&Hud_panel_work[n])[3] = 0;
    ((s32 *)&Hud_panel_work[n])[4] = 0;
    ((s32 *)&Hud_panel_work[n])[5] = 0;
    ((s32 *)&Hud_panel_work[n])[6] = 0;
    ((s32 *)&Hud_panel_work[n])[7] = 0;
}

/* Frees all three life bars. */
void Hud_bar_free_all(void)
{
    typedef struct { s32 w[9]; } Slot_8005D7C0;
    extern Slot_8005D7C0 Hud_panel_work[];
    extern u32 Hud_bar_count;
    u32 i;
    s32 n;

    Hud_bar_count = 0;
    for (i = 0; i < 3; i++) {
        ((s32 (*)[9])Hud_panel_work)[i + 2][0] = 0;
        ((s32 (*)[9])Hud_panel_work)[i + 2][1] = 0;
        ((s32 (*)[9])Hud_panel_work)[i + 2][2] = 0;
        ((s32 (*)[9])Hud_panel_work)[i + 2][3] = 0;
        ((s32 (*)[9])Hud_panel_work)[i + 2][4] = 0;
        ((s32 (*)[9])Hud_panel_work)[i + 2][5] = 0;
        ((s32 (*)[9])Hud_panel_work)[i + 2][6] = 0;
        ((s32 (*)[9])Hud_panel_work)[i + 2][7] = 0;
    }
}

