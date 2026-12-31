/* The bandana as an item: a place of its own on the pause menu's Special Items page, where he puts it on and takes it off
   like the helmet. Compiled as a part of bandana.c.

   The game's page is a grid of six by three and it is full. Its text comes from the disc, but only three things decide the
   layout: the text script with the cursor's way through the entries, the list of icons, and the text under the page. Here
   the page gets its own script and a copy of the list with the columns closer together, and that leaves a seventh column. */

#include "rock_neo/game.h"
#include "rock_neo/moji.h"
#include "rock_neo/sub_scrn.h"

/* A story flag, so the memory card keeps it. On means taken off: he wears the band in a new game and in every older save.
   No script on the disc and no code of the game uses this one. From 0x600 up the game clears them in each new stage. */
#define BAND_OFF_FLAG 0x4E9

/* Does he wear it? The player and his stand-in in scenes both ask this, every frame. */
#define Band_on (!Sce_flag_test(BAND_OFF_FLAG))

#define ITEM_TEXT ((u8 *)0x801F2000) /* the page's texts, read from the disc when it opens */
#define GRID 2                       /* the text task of the grid */
#define TEXT_HELP 0x84               /* what is said about entry 0; the others follow */
#define ITEMS 18                     /* the game's own entries; the bandana is the next */
#define PAGE_SPECIAL 3
#define LEFT 34                      /* first icon */
#define PITCH 38                     /* from one icon to the next; 44 in the game */
#define ROW_TOP 60
#define ROW_PITCH 40
#define ANSWER 0x40000000
#define EMPTY_BOX 0x3C484080         /* these two are places in the game's picture of icons */
#define LETTER_E 0x3C4940A0
#define ICON_PAGE 0xE100000C
#define ICON_LAYER 2
#define HAND_LAYER 1
#define HAND 0x60                    /* the hand is a letter of the font: 21 in a row, 12 by 12 pixels */
#define FONT_PAGE 0xE100001F
extern u16 Moji_clut_tbl[];

typedef struct { s16 kind, flag, x, y; u32 uv, wh; } ICON;
typedef struct { s8 active, locked, type; u8 pad3; s8 page, layer; u8 pad6[2]; ICON *icons; } LOGO;
extern LOGO Game_logo_work[];
s32 Sub_screen_cancel_check(void);

/* The game's own commands and letters; made from its texts for the helmet. */
u8 Band_ask_on[] = { /* Equip Bandana: Yes, No */
    0xD8, 2, 0xA1, 0x8A, 0, 0, 0x8C, 0x5e, 0, 0x66, 0, 11, 3, 0x93, 8, 4, 0xAF, 3, 0xA0, 6, 0,
    0x19, 0x41, 0x45, 0x38, 0x40, 0x4F, 0x16, 0x30, 0x3D, 0x33, 0x30, 0x3D, 0x30, 0x0E,
    0xAF, 0x12, 0xA0, 0x18, 0, 0x96, 0x01, 0x00, 0xED, 0x2E, 0x34, 0x43, 0x4F, 0x96, 0x01, 0x11, 0xED, 0x22, 0x3F,
    0x97, 0x80, 0xFF, 0xFF, 0xA9, 0x84, 0, 0, 0, 0
};
u8 Band_ask_off[] = { /* Remove Bandana: Yes, No */
    0xD8, 2, 0xA1, 0x8A, 0, 0, 0x8C, 0x58, 0, 0x66, 0, 12, 3, 0x93, 8, 4, 0xAF, 3, 0xA0, 6, 0,
    0x26, 0x34, 0x3C, 0x3F, 0x46, 0x34, 0x4F, 0x16, 0x30, 0x3D, 0x33, 0x30, 0x3D, 0x30, 0x0E,
    0xAF, 0x12, 0xA0, 0x18, 0, 0x96, 0x01, 0x00, 0xED, 0x2E, 0x34, 0x43, 0x4F, 0x96, 0x01, 0x11, 0xED, 0x22, 0x3F,
    0x97, 0x80, 0xFF, 0xFF, 0xA9, 0x84, 0, 0, 0, 0
};
u8 Band_is_on[] = {
    0xD8, 2, 0xA1, 0x8A, 0, 0, 0x8C, 0x52, 0, 0x66, 0, 13, 3, 0x93, 2, 4, 0xAF, 12, 0xA0, 6, 0,
    0x19, 0x41, 0x45, 0x38, 0x40, 0x40, 0x34, 0x33, 0x4F, 0x16, 0x30, 0x3D, 0x33, 0x30, 0x3D, 0x30, 0x5E, 0x9F, 0xA9, 0x84, 4, 0, 0, 0
};
u8 Band_is_off[] = {
    0xD8, 2, 0xA1, 0x8A, 0, 0, 0x8C, 0x52, 0, 0x66, 0, 13, 3, 0x93, 2, 4, 0xAF, 12, 0xA0, 6, 0,
    0x26, 0x34, 0x3C, 0x3F, 0x46, 0x34, 0x33, 0x4F, 0x16, 0x30, 0x3D, 0x33, 0x30, 0x3D, 0x30, 0x5E, 0x9F, 0xA9, 0x84, 4, 0, 0, 0
};
u8 Band_help[] = { /* the line under the page: Bandana, Long tails, no protection */
    0xA1, 0x8A, 0, 0, 0x8C, 0x16, 0, 0xBC, 0, 0x17, 2, 0x93, 2, 4, 0x89, 3, 0xA0, 6, 0,
    0x16, 0x30, 0x3D, 0x33, 0x30, 0x3D, 0x30, 0x89, 0, 0x86, 0xA0, 6, 0,
    0x28, 0x47, 0x3F, 0x4F, 0x3B, 0x3F, 0x3D, 0x36, 0x4F, 0x44, 0x30, 0x38, 0x3B, 0x43, 0x5C, 0x4F, 0x3D, 0x3F, 0x4F, 0x40, 0x42, 0x3F, 0x44, 0x34, 0x32, 0x44, 0x38, 0x3F, 0x3D, 0x8A, 1, 0, 0x95, 0, 0
};

u8 Band_page_text[(ITEMS + 1) * 11 + 24] = { 0 };
#define ICONS 48
ICON Band_icons[ICONS] = { { 0 } };

/* The picture: bars one pixel high. Made by icon.py. */
typedef struct { u8 x, y, length, color; } BAR;
BAR Band_icon_bars[] = {
#include "icon.inc"
};
#define BARS (sizeof(Band_icon_bars) / sizeof(Band_icon_bars[0]))
u32 Band_icon_colors[] = { 0x60080830, 0x60101070, 0x601C20D8, 0x605868F8, 0x601418A0 }; /* 0x60: a plain rectangle; then blue, green, red */

/* In place of the call that starts the page's texts. The first is the title, and its first command, of three bytes, starts
   the second, the grid. Here the title starts behind that command, and the grid is ours: the same with one entry more. */
s32 Mod_band_page_text(s32 task, u8 *file, s32 entry) {
    u8 *to = Band_page_text;
    s32 i, column, row, up, down, left, right;

    *to++ = 0xA1; *to++ = 0x8A; *to++ = 0; *to++ = 0;
    *to++ = 0x8C; *to++ = 0x16; *to++ = 0; *to++ = 0x38; *to++ = 0; *to++ = 0x17; *to++ = 10; /* window */
    *to++ = 0x93; *to++ = 2; *to++ = 4;
    for (i = 0; i <= ITEMS; i++) {
        column = i % 6;
        row = i / 6;
        up = (i + 12) % 18;
        down = (i + 6) % 18;
        left = column ? i - 1 : i + 5;
        right = column < 5 ? i + 1 : i - 5;
        if (i == 0) {
            left = ITEMS;
        } else if (i == 5) {
            right = ITEMS;
        } else if (i == ITEMS) {
            column = 6;
            row = 0;
            up = 17;
            down = 11;
            left = 5;
            right = 0;
        }
        *to++ = 0xDB; *to++ = LEFT - 11 + column * PITCH; *to++ = (LEFT - 11 + column * PITCH) >> 8;
        *to++ = ROW_TOP + 12 + row * ROW_PITCH; *to++ = 0;
        *to++ = 0xD7; *to++ = up; *to++ = down; *to++ = left; *to++ = right; *to++ = 0xED;
    }
    *to++ = 0x8A; *to++ = 1; *to++ = 0;
    *to++ = 0xD9; *to++ = 0; *to = 0;
    MojiTaskExec(task, file + ((u16 *)file)[entry] + 3, 0xFF);
    return MojiTaskExec(GRID, Band_page_text, 0xFF);
}

/* In place of the call that opens the page's icons: the same list, closer together. */
void Mod_band_icons_open(s32 slot, s32 request) {
    ICON *from;
    s32 i;

    Game_logo_open(slot, request);
    from = Game_logo_work[slot].icons;
    for (i = 0; i < ICONS - 1 && from[i].kind >= 0; i++) {
        Band_icons[i] = from[i];
        Band_icons[i].x += LEFT - 34 - (from[i].kind & 0xFF) % 6 * (44 - PITCH);
    }
    Band_icons[i].kind = -1;
    Game_logo_work[slot].icons = Band_icons;
}

u32 *Band_rectangle(u32 *p, s32 words) {
    *p = ((u32)(p + words + 1) & 0xFFFFFF) | words << 24;
    return p + 1;
}

/* His own icon, and the line under the page for the entry the cursor is on. */
void Band_item_draw(void) {
    u32 *first = PACKETS;
    u32 *layer = (u32 *)((u8 *)Draw_buf_now + 0x70 + ICON_LAYER * 4);
    u32 *p, *last;
    s32 x = LEFT + 6 * PITCH;
    s32 cursor = Moji_work[GRID].cursor;
    BAR *bar;

    p = Band_rectangle(first, 2);
    *p++ = ICON_PAGE; *p++ = 0;
    last = p;
    p = Band_rectangle(p, 4);
    *p++ = 0x64808080; *p++ = ROW_TOP << 16 | x; *p++ = EMPTY_BOX; *p++ = 32 << 16 | 32;
    for (bar = Band_icon_bars; bar < &Band_icon_bars[BARS]; bar++) {
        last = p;
        p = Band_rectangle(p, 3);
        *p++ = Band_icon_colors[bar->color];
        *p++ = (ROW_TOP + bar->y) << 16 | (x + bar->x);
        *p++ = 1 << 16 | bar->length;
    }
    if (Band_on) {
        last = p;
        p = Band_rectangle(p, 4);
        *p++ = 0x64808080; *p++ = ROW_TOP << 16 | x; *p++ = LETTER_E; *p++ = 8 << 16 | 8;
    }
    *last = (*last & 0xFF000000) | (*layer & 0xFFFFFF);
    *layer = (*layer & 0xFF000000) | ((u32)first & 0xFFFFFF);
    if (!(Moji_work[0].flags & 0x80000000)) {
        /* The columns are so close that the hand reaches over the icon beside it, and icons lie over text. Once more, in front. */
        layer = (u32 *)((u8 *)Draw_buf_now + 0x70 + HAND_LAYER * 4);
        first = p;
        p = Band_rectangle(p, 2);
        *p++ = FONT_PAGE; *p++ = 0;
        last = p;
        p = Band_rectangle(p, 4);
        *p++ = 0x64808080;
        *p++ = (ROW_TOP + 12 + (cursor < ITEMS ? cursor / 6 : 0) * ROW_PITCH) << 16 |
               (LEFT - 11 + (cursor < ITEMS ? cursor % 6 : 6) * PITCH);
        *p++ = Moji_clut_tbl[0] << 16 | HAND / 21 * 12 << 8 | HAND % 21 * 12;
        *p++ = 12 << 16 | 12;
        *last = (*last & 0xFF000000) | (*layer & 0xFFFFFF);
        *layer = (*layer & 0xFF000000) | ((u32)first & 0xFFFFFF);
    }
    PACKETS = p;
    if (cursor < ITEMS) {
        MojiTaskExec(3, ITEM_TEXT, TEXT_HELP + cursor);
    } else {
        MojiTaskExec(3, Band_help, 0xFF);
    }
}

/* The page asks this once a frame while the cursor is free; yes means it closes. */
s32 Mod_band_cancel_check(void) {
    if (Sub_screen_cancel_check()) {
        return 1;
    }
    Band_item_draw();
    return 0;
}

/* The bandana was picked: ask, switch, say so. The same three steps as Sub_screen_equip_switch_step. */
void Band_item_step(SUB_SCREEN_WORK *page) {
    s8 *step = (s8 *)page + 2;
    u32 flag = *(u32 *)Moji_flag;

    switch (*step) {
    case 0:
        MojiTaskExec(0, Band_on ? Band_ask_off : Band_ask_on, 0xFF);
        (*step)++;
        break;
    case 1:
        if (flag & ANSWER) {
            if (!(flag & 0xFF)) {
                if (Band_on) {
                    Sce_flag_on(BAND_OFF_FLAG);
                    MojiTaskExec(0, Band_is_off, 0xFF);
                } else {
                    Sce_flag_off(BAND_OFF_FLAG);
                    MojiTaskExec(0, Band_is_on, 0xFF);
                }
            }
            (*step)++;
        }
        break;
    case 2:
        if (!(flag & MOJI_TASK0_ON)) {
            page->routine_1 = 2;
            *step = 0;
        }
        break;
    }
}

/* Every page of the pause menu calls this first. */
void Mod_band_back_ground(void) {
    SUB_SCREEN_WORK *page = &Sub_screen_work;

    Sub_screen_back_ground_set();
    if (page->routine_0 != PAGE_SPECIAL) {
        return;
    }
    if (page->routine_1 == 3 && page->pick == ITEMS) {
        Band_item_step(page); /* the page itself does nothing for an entry it does not know */
    }
    if (page->routine_1 == 3 || (page->routine_1 == 2 && *(u32 *)Moji_flag & ANSWER)) {
        Band_item_draw(); /* it does not ask for cancel now */
    }
}
