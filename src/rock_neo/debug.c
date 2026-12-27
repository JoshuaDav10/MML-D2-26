#include "common.h"
#include "rock_neo/scene.h"
#include "rock_neo/joy.h"

/* --- decls: parallel grind wave 1, 2026-07-26 --- */
/* func_80062A50 */
/* debug.c: these must sit ABOVE func_80062A50 (line 27). Note
   `extern void (*D_8008DBE0[])();` already exists at line 31, i.e. BELOW the
   target — move it up (or duplicate it; a repeated extern decl is legal C89). */
extern void (*D_8008DBE0[])();
extern u8 *Moji_script_tbl[];
extern s32 MojiTaskExec();

extern s32 Debug_work[];
extern void (*D_8008DBD4[])();

/* Clears the first word of the debug menu's work; called on entering an area. What reads the word is unknown. */
void func_800629E0(void) {
    Debug_work[0] = 0;
}

/* One frame of the debug menu: stores the pad in its work and runs the routine for its state (open, choose,
   close). No caller was found in the main program. */
void func_800629F0(void) {
    u16 pressed = Pad_pressed;
    u16 held = Pad_held;
    s32 state = *(s8 *)0x800C4C18; /* Debug_work.x8 — raw address keeps the lb
                                  independent of the call arg (no CSE) */

    /* stores through the NEIGHBOR symbol (Scene_work = Debug_work+0x38):
       symbol MEM pins the fn-table load below the stores (raw addresses
       get hoisted past), and a symbol distinct from the Debug_work arg
       defeats cc1's anchor-CSE (arg = store_addr - k). Bytes identical. */
    ((u16 *)&Scene_work)[-26] = pressed; /* Debug_work.x4 */
    ((u16 *)&Scene_work)[-25] = held; /* Debug_work.x6 */
    D_8008DBD4[state](Debug_work);
}

/* Debug menu, state 0: clears the work, has each of the five lists mark the value now in use, sets state 1 and
   starts message scripts 0 and 1. */
s32 func_80062A50(void *work) {
    s32 i;
    *(s32 *)((u8 *)work + 0x0) = 0;
    *(s32 *)((u8 *)work + 0x8) = 0;
    *(s32 *)((u8 *)work + 0xC) = 0;
    *(s32 *)((u8 *)work + 0x10) = 0;
    *(s32 *)((u8 *)work + 0x18) = 0;
    *(s32 *)((u8 *)work + 0x20) = 0;
    *(s32 *)((u8 *)work + 0x28) = 0;
    *(s32 *)((u8 *)work + 0x30) = 0;
    /* index form (NOT `(*fp++)(work)`): it puts the `move a0,s0` at the head of
       the loop body, which lets reorg steal it into the bnez delay slot and
       leave the duplicate in the preheader. The marching-pointer form schedules
       the copy after the `lw`, comes out 1 insn short, and mismatches. */
    i = 0;
    do {
        D_8008DBE0[i](work);
    } while (++i < 5);
    ((u8 *)work)[0x8] = 1;
    MojiTaskExec(0, Moji_script_tbl[0], -1);
    MojiTaskExec(1, Moji_script_tbl[1], -1);
    return 0;
}

/* Debug menu, state 1: left and right move between the five lists; start or cross goes to state 2. Then runs every
   list. Moving onto a list makes it take the shared row again, except the fifth, which has no case here. */
s32 func_80062B04(void *arg) {
#define work ((Work_80062B04 *)arg)
    typedef struct {
        s8 state;
        s8 line;
        u8 pad2[6];
    } Line_80062B04;
    typedef struct {
        s32 phase;
        u16 pressed;
        u16 repeat;
        s8 state;
        s8 cursor;
        u8 padA[2];
        u8 shown;
        u8 padD[3];
        Line_80062B04 lines[5];
    } Work_80062B04;
    s32 i;

    switch (work->pressed) {
    case 8:
    case 0x4000:
        work->state = 2;
        work->pressed = 0;
        break;
    case 0x20:
        work->cursor++;
        if (work->cursor > 4) {
            work->cursor = 0;
        }
        goto open;
    case 0x80:
        work->cursor--;
        if (work->cursor < 0) {
            work->cursor = 4;
        }
    open:
        switch (work->cursor) {
        case 1:
            work->lines[0].state = 2;
            break;
        case 0:
            work->lines[1].state = 2;
            break;
        case 2:
            work->lines[2].state = 2;
            break;
        case 3:
            work->lines[3].state = 2;
            break;
        }
        break;
    }
    work->shown = work->cursor;
    for (i = 0; i < 5; i++) {
        D_8008DBE0[i](arg);
    }
    return 0;
#undef work
}

extern void (*D_8008DBE0[])();

/* Debug menu, state 2: clears the work, sets every list to step 3 and runs it, which puts the chosen values into
   use. Returns 1. */
s32 func_80062C6C(void *work) {
    void (**list)();
    s32 i;
    *(s32 *)((u8 *)work + 0x0) = 0;
    *(s32 *)((u8 *)work + 0x8) = 0;
    *(s32 *)((u8 *)work + 0xC) = 0;
    ((u8 *)work)[0x10] = 3;
    ((u8 *)work)[0x18] = 3;
    ((u8 *)work)[0x20] = 3;
    ((u8 *)work)[0x28] = 3;
    ((u8 *)work)[0x30] = 3;
    i = 0;
    list = D_8008DBE0;
    do {
        (*list++)(work);
    } while (++i < 5);
    return 1;
}

/* Debug menu list of the 14 weapons (right hand): up and down move, with repeat when held; circle marks a row. On
   closing, equips the marked weapon and loads its file. */
s32 func_80062CF0(void *arg) {
    typedef struct {
        s8 state;
        u8 pad1[3];
        s8 cursor;
        u8 pad5;
        s16 chosen;
    } Line_80062CF0;
    typedef struct {
        s32 phase;
        u16 pressed;
        u16 held;
        s8 state;
        s8 page;
        u8 padA[2];
        s8 shown;
        s8 column;
        u8 padE[2];
        Line_80062CF0 lines[5];
    } Work_80062CF0;
    typedef struct {
        s32 color;
        char text[12];
    } Row_80062CF0;
    typedef struct {
        u8 pad0[0x170];
        s8 weapon;
        s8 item;
        s8 weaponShown;
        s8 itemShown;
        u8 pad174[0x2DB];
        s8 armed;
    } Player_80062CF0;
    extern Row_80062CF0 D_8008DBF4[];
    extern Player_80062CF0 Player_work;
    extern u32 D_80098700;
    extern s8 Debug_page_write;
    void Debug_print(s32, void *, ...);
    void Pl_equip_file_load();
    void Cd_queue_wait();
    Work_80062CF0 *work = arg;
    Line_80062CF0 *line = &work->lines[0];
    Player_80062CF0 *player = &Player_work;
    s32 i;

    switch (line->state) {
    case 0:
        for (i = 0; i < 14; i++) {
            D_8008DBF4[i].color &= ~0x40000;
        }
        line->chosen = player->weapon;
        D_8008DBF4[line->chosen].color |= 0x40000;
    case 2:
        if (work->column >= 14) {
            line->cursor = 13;
        } else {
            line->cursor = work->column;
        }
        line->state = 1;
    case 1:
        for (i = 13; i >= 0; i--) {
            D_8008DBF4[i].text[0] = ' ';
        }
        if (work->shown == 1) {
            if (work->pressed & 0x2000) {
                D_8008DBF4[line->chosen].color &= ~0x40000;
                D_8008DBF4[line->cursor].color |= 0x40000;
                line->chosen = line->cursor;
                D_80098700 = 0;
            } else if (work->pressed & 0x10) {
                line->cursor--;
                D_80098700 = 0;
            } else if ((*(s32 *)&work->pressed & 0x100010) == 0x100000) {
                if (D_80098700 >= 16) {
                    line->cursor--;
                } else {
                    D_80098700++;
                }
            } else if (work->pressed & 0x40) {
                line->cursor++;
                D_80098700 = 0;
            } else if ((*(s32 *)&work->pressed & 0x400040) == 0x400000) {
                if (D_80098700 >= 16) {
                    line->cursor++;
                } else {
                    D_80098700++;
                }
            }
            if (line->cursor < 0) {
                line->cursor = 13;
            }
            if (line->cursor >= 14) {
                line->cursor = 0;
            }
            work->column = line->cursor;
            D_8008DBF4[line->cursor].text[0] = '>';
        }
        for (i = 0; i < 14; i++) {
            Debug_page_write = 0;
            Debug_print(D_8008DBF4[i].color, D_8008DBF4[i].text);
        }
        break;
    case 3:
        if (line->chosen != player->weapon) {
            player->weapon = player->weaponShown = line->chosen;
            if (player->weapon != 0) {
                player->armed = 1;
            }
            Pl_equip_file_load();
            Cd_queue_wait();
        }
        break;
    }
    return 0;
}

/* Debug menu list of the left-hand weapon (NORMAL or BUSTER): up and down move, circle marks. On closing, equips
   the marked one and loads its file. */
s32 func_80063058(void *arg) {
    typedef struct {
        s8 state;
        u8 pad1[3];
        s8 cursor;
        u8 pad5;
        s16 chosen;
    } Line_80063058;
    typedef struct {
        s32 phase;
        u16 pressed;
        u16 held;
        s8 state;
        s8 page;
        u8 padA[2];
        s8 shown;
        s8 column;
        u8 padE[2];
        Line_80063058 lines[5];
    } Work_80063058;
    typedef struct {
        s32 color;
        char text[12];
    } Row_80063058;
    typedef struct {
        u8 pad0[0x170];
        s8 weapon;
        s8 item;
        s8 weaponShown;
        s8 itemShown;
        u8 pad174[0x2DB];
        s8 armed;
    } Player_80063058;
    extern Row_80063058 D_8008DCD4[];
    extern Player_80063058 Player_work;
    extern s8 Debug_page_write;
    void Debug_print(s32, void *, ...);
    void Pl_equip_file_load();
    void Cd_queue_wait();
    Work_80063058 *work = arg;
    Line_80063058 *line = &work->lines[1];
    Player_80063058 *player = &Player_work;
    s32 i;

    switch (line->state) {
    case 0:
        for (i = 0; i < 2; i++) {
            D_8008DCD4[i].color &= ~0x40000;
        }
        line->chosen = player->item;
        D_8008DCD4[line->chosen].color |= 0x40000;
    case 2:
        if (work->column >= 2) {
            line->cursor = 1;
        } else {
            line->cursor = work->column;
        }
        line->state = 1;
    case 1:
        for (i = 1; i >= 0; i--) {
            D_8008DCD4[i].text[0] = ' ';
        }
        if (work->shown == 0) {
            switch (work->pressed) {
            case 0x10:
                line->cursor--;
                if (line->cursor < 0) {
                    line->cursor = 1;
                }
                break;
            case 0x40:
                line->cursor++;
                if (line->cursor >= 2) {
                    line->cursor = 0;
                }
                break;
            case 0x2000:
                D_8008DCD4[line->chosen].color &= ~0x40000;
                D_8008DCD4[line->cursor].color |= 0x40000;
                line->chosen = line->cursor;
                break;
            }
            work->column = line->cursor;
            D_8008DCD4[line->cursor].text[0] = '>';
        }
        for (i = 0; i < 2; i++) {
            Debug_page_write = 0;
            Debug_print(D_8008DCD4[i].color, D_8008DCD4[i].text);
        }
        break;
    case 3:
        if (line->chosen != player->item) {
            player->item = player->itemShown = line->chosen;
            Pl_equip_file_load();
            Cd_queue_wait();
        }
        break;
    }
    return 0;
}

/* Debug menu list labelled HELMET or HAIR: the same controls. On closing, writes the choice to player byte 0x16A
   and reloads the equipment files. */
s32 func_80063334(void *arg) {
    typedef struct {
        s32 pad00;
        u16 pressed;     /* 0x04 */
        u8 pad06[6];
        s8 line;         /* 0x0C */
        s8 column;       /* 0x0D */
        u8 pad0E[2];
    } Menu_80063334;
    typedef struct {
        s8 step;         /* 0x0 */
        u8 pad1[3];
        s8 cursor;       /* 0x4 */
        u8 pad5;
        s16 chosen;      /* 0x6 */
    } Line_80063334;
    typedef struct {
        s32 mode;        /* 0x0: position and the "chosen" bit 0x40000 */
        u8 text[12];     /* 0x4: colour code, then the characters */
    } Label_80063334;
    extern Label_80063334 D_8008DCF4[];
    extern u8 Player_work[];
    extern s8 Debug_page_write;
    void Debug_print(s32, void *, ...);
    void Pl_equip_file_load(void);
    void Cd_queue_wait(void);
    Menu_80063334 *menu = arg;
    Line_80063334 *line = (Line_80063334 *)((u8 *)arg + 0x20);
    u8 *player = Player_work;
    s32 i;

    switch (line->step) {
    case 0:
        for (i = 0; i < 2; i++) {
            D_8008DCF4[i].mode &= ~0x40000;
        }
        line->chosen = (s8)player[0x16A];
        D_8008DCF4[line->chosen].mode |= 0x40000;
        /* fall through */
    case 2:
        if (menu->column >= 2) {
            line->cursor = 1;
        } else {
            line->cursor = menu->column;
        }
        line->step = 1;
        /* fall through */
    case 1:
        for (i = 0; i < 2; i++) {
            D_8008DCF4[i].text[0] = 0x20;
        }
        if (menu->line == 2) {
            switch (menu->pressed) {
            case 0x10:
                line->cursor--;
                if (line->cursor < 0) {
                    line->cursor = 1;
                }
                break;
            case 0x40:
                line->cursor++;
                if (line->cursor >= 2) {
                    line->cursor = 0;
                }
                break;
            case 0x2000:
                D_8008DCF4[line->chosen].mode &= ~0x40000;
                D_8008DCF4[line->cursor].mode |= 0x40000;
                line->chosen = line->cursor;
                break;
            }
            menu->column = line->cursor;
            D_8008DCF4[line->cursor].text[0] = 0x3E;
        }
        for (i = 0; i < 2; i++) {
            Debug_page_write = 0;
            Debug_print(D_8008DCF4[i].mode, D_8008DCF4[i].text);
        }
        return 0;
    case 3:
        if (line->chosen != *(s8 *)&Player_work[0x16A]) {
            Player_work[0x16A] = line->chosen;
            Pl_equip_file_load();
            Cd_queue_wait();
        }
        return 0;
    }
    return 0;
}

/* Debug menu list labelled TYPE A or TYPE B: the same controls. On closing, loads that pad button layout and keeps
   the number in Game_work byte 0x54. */
s32 func_80063604(void *arg) {
    typedef struct {
        s32 pad00;
        u16 pressed;     /* 0x04 */
        u8 pad06[6];
        s8 line;         /* 0x0C */
        s8 column;       /* 0x0D */
        u8 pad0E[2];
    } Menu_80063604;
    typedef struct {
        s8 step;         /* 0x0 */
        u8 pad1[3];
        s8 cursor;       /* 0x4 */
        u8 pad5;
        u16 chosen;      /* 0x6 */
    } Line_80063604;
    typedef struct {
        s32 mode;        /* 0x0: position and the "chosen" bit 0x40000 */
        u8 text[12];     /* 0x4: colour code, then the characters */
    } Label_80063604;
    extern Label_80063604 D_8008DD14[];
    extern u8 Player_work[];
    extern u8 Game_work[];
    extern s8 Debug_page_write;
    void Debug_print(s32, void *, ...);
    void func_800425FC(void *, s32);
    Menu_80063604 *menu = arg;
    Line_80063604 *line = (Line_80063604 *)((u8 *)arg + 0x28);
    s32 i;

    switch (line->step) {
    case 0:
        for (i = 0; i < 2; i++) {
            D_8008DD14[i].mode &= ~0x40000;
        }
        line->chosen = (s8)Game_work[0x54];
        D_8008DD14[line->chosen].mode |= 0x40000;
        /* fall through */
    case 2:
        if (menu->column >= 2) {
            line->cursor = 1;
        } else {
            line->cursor = menu->column;
        }
        line->step = 1;
        /* fall through */
    case 1:
        for (i = 0; i < 2; i++) {
            D_8008DD14[i].text[0] = 0x20;
        }
        if (menu->line == 3) {
            switch (menu->pressed) {
            case 0x10:
                line->cursor--;
                if (line->cursor < 0) {
                    line->cursor = 1;
                }
                break;
            case 0x40:
                line->cursor++;
                if (line->cursor >= 2) {
                    line->cursor = 0;
                }
                break;
            case 0x2000:
                D_8008DD14[line->chosen].mode &= ~0x40000;
                D_8008DD14[line->cursor].mode |= 0x40000;
                line->chosen = line->cursor;
                break;
            }
            menu->column = line->cursor;
            D_8008DD14[line->cursor].text[0] = 0x3E;
        }
        for (i = 0; i < 2; i++) {
            Debug_page_write = 0;
            Debug_print(D_8008DD14[i].mode, D_8008DD14[i].text);
        }
        return 0;
    case 3: {
        s8 *current = (s8 *)&Game_work[0x54];

        if (line->chosen != *current) {
            func_800425FC(Player_work, line->chosen);
            *current = line->chosen;
        }
        return 0;
    }
    }
    return 0;
}

/* Debug menu list labelled SMALL or BIG: the same controls. On closing, writes 0 or 1 to player byte 0x16B (the
   option bits) and reloads the equipment files. */
s32 func_800638D8(void *arg) {
    typedef struct {
        s32 pad00;
        u16 pressed;     /* 0x04 */
        u8 pad06[6];
        s8 line;         /* 0x0C */
        s8 column;       /* 0x0D */
        u8 pad0E[2];
    } Menu_800638D8;
    typedef struct {
        s8 step;         /* 0x0 */
        u8 pad1[3];
        s8 cursor;       /* 0x4 */
        u8 pad5;
        s16 chosen;      /* 0x6 */
    } Line_800638D8;
    typedef struct {
        s32 mode;        /* 0x0: position and the "chosen" bit 0x40000 */
        u8 text[12];     /* 0x4: colour code, then the characters */
    } Label_800638D8;
    extern Label_800638D8 D_8008DD34[];
    extern u8 Player_work[];
    extern s8 Debug_page_write;
    void Debug_print(s32, void *, ...);
    void Pl_equip_file_load(void);
    void Cd_queue_wait(void);
    Menu_800638D8 *menu = arg;
    Line_800638D8 *line = (Line_800638D8 *)((u8 *)arg + 0x30);
    u8 *player = Player_work;
    s32 i;

    switch (line->step) {
    case 0:
        for (i = 0; i < 2; i++) {
            D_8008DD34[i].mode &= ~0x40000;
        }
        line->chosen = (s8)player[0x16B];
        D_8008DD34[line->chosen].mode |= 0x40000;
        /* fall through */
    case 2:
        if (menu->column >= 2) {
            line->cursor = 1;
        } else {
            line->cursor = menu->column;
        }
        line->step = 1;
        /* fall through */
    case 1:
        for (i = 0; i < 2; i++) {
            D_8008DD34[i].text[0] = 0x20;
        }
        if (menu->line == 4) {
            switch (menu->pressed) {
            case 0x10:
                line->cursor--;
                if (line->cursor < 0) {
                    line->cursor = 1;
                }
                break;
            case 0x40:
                line->cursor++;
                if (line->cursor >= 2) {
                    line->cursor = 0;
                }
                break;
            case 0x2000:
                D_8008DD34[line->chosen].mode &= ~0x40000;
                D_8008DD34[line->cursor].mode |= 0x40000;
                line->chosen = line->cursor;
                break;
            }
            menu->column = line->cursor;
            D_8008DD34[line->cursor].text[0] = 0x3E;
        }
        for (i = 0; i < 2; i++) {
            Debug_page_write = 0;
            Debug_print(D_8008DD34[i].mode, D_8008DD34[i].text);
        }
        return 0;
    case 3:
        if (line->chosen != *(s8 *)&Player_work[0x16B]) {
            Player_work[0x16B] = line->chosen;
            Pl_equip_file_load();
            Cd_queue_wait();
        }
        return 0;
    }
    return 0;
}

