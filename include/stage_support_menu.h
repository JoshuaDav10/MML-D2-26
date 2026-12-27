#ifndef STAGE_SUPPORT_MENU_H
#define STAGE_SUPPORT_MENU_H

#include "types.h"

/* Three words and a spare one, as the matrix functions take them. */
typedef struct {
    s32 x, y, z, pad;
} SupportVec;

/* The support program's own state, at 0x801DC208. */
typedef struct {
    u8 step[4];                    /* 0x00, one counter per nesting level */
    u8 pad04[4];
    s16 x08;
    s16 timer;                     /* 0x0A, frames left of a move */
    SupportVec eye;                /* 0x0C, the camera now */
    s32 view_x, view_y, view_z;    /* 0x1C, given to Map_fixed_model_draw with it */
    SupportVec from_eye;           /* 0x28, where a camera move starts */
    s32 from_x, from_y, from_z;    /* 0x38 */
    SupportVec to_eye;             /* 0x44, where it ends */
    s32 to_x, to_y, to_z;          /* 0x54 */
    s32 item;                      /* 0x60, number of the item on show */
    s16 panel_x, panel_y;          /* 0x64 */
    SupportVec scale;              /* 0x68, size of the whole panel */
    SupportVec model_scale;        /* 0x78, size of the turning model */
    s16 turn_x, turn_y, turn_z;    /* 0x88, angles of that model */
    u8 pad8E[2];
    s16 choice;                    /* 0x90 */
    s16 slide;                     /* 0x92 */
    s16 x94;
    s16 line;                      /* 0x96, the chosen line */
    s32 price;                     /* 0x98 */
    s16 x9C;
} SupportMenu;

/* This file declares Support_menu_work as one byte, so the structure is reached
   through a cast. The original changed a field in place through its address,
   which the compiler does for a member of a declared structure and for an
   array element, not for a cast one: SUPPORT_CELL is the array form. */
#define SUPPORT_MENU (*(SupportMenu *)&Support_menu_work)
#define SUPPORT_CELL(type, field) \
    (((type *)&Support_menu_work)[(u32)&((SupportMenu *)0)->field / sizeof(type)])

#endif
