#include "common.h"

/* Keep these routines in link order. */
/* Shows the save-menu prompt and handles the player's answer. */
s32 func_80066764(void *arg)
{
    typedef struct { u8 pad0[4]; s8 mode; u8 step; union { s8 b; s16 h; } state; } Menu_80066764;
    extern s32 D_8008CAEC[], D_8008CAF0[], D_8008CAF4[], D_8008CB40[], D_8008CB44[], D_8008CB48[];
    extern s32 Moji_flag[];
    extern u8 D_80098A48;
    void MojiTaskKill();
    void MojiTaskExec();
    Menu_80066764 *menu = arg;
    s16 answer;

    switch (menu->state.b) {
    case 0:
        MojiTaskKill();
        if (menu->mode == 1) {
            MojiTaskExec(0, D_8008CAEC[0], -1);
            MojiTaskExec(1, D_8008CAF0[0], -1);
            MojiTaskExec(2, D_8008CAF4[0], -1);
        } else {
            MojiTaskExec(0, D_8008CB40[0], -1);
            MojiTaskExec(1, D_8008CB44[0], -1);
            MojiTaskExec(2, D_8008CB48[0], -1);
        }
        menu->state.b++;
    case 1:
        if (Moji_flag[0] & 0x40000000) {
            answer = Moji_flag[0] & 0xFF;
            switch (answer) {
            case 0:
            case 1:
                menu->step = 1;
                menu->state.h = 0;
                D_80098A48 = answer;
                break;
            case 2:
                menu->mode = 3;
                break;
            }
        }
        break;
    }
    return 1;
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80066764", func_8006689C);
/* Shows a confirmation message and returns to the first step when it closes. */
s32 func_80066D60(void *arg)
{
    typedef struct { u8 pad0[4]; s8 mode; u8 step; union { s8 b; s16 h; } state; } Menu_80066D60;
    extern s32 D_8008CAEC[], D_8008CB40[], D_8008CAF8[], D_8008CB04[];
    extern s32 Moji_flag[];
    extern u8 D_80098A48;
    void MojiTaskKill();
    void MojiTaskExec();
    Menu_80066D60 *menu = arg;

    switch (menu->state.b) {
    case 0:
        MojiTaskKill();
        if (menu->mode == 1) {
            MojiTaskExec(0, D_8008CAEC[0], -1);
        } else {
            MojiTaskExec(0, D_8008CB40[0], -1);
        }
        MojiTaskExec(1, D_8008CAF8[D_80098A48], -1);
        MojiTaskExec(2, D_8008CB04[0], -1);
        menu->state.b++;
        break;
    case 1:
        if (Moji_flag[0] & 0x80000) {
            menu->step = 0;
            menu->state.h = 0;
        }
        break;
    }
    return 1;
}

/* Shows a confirmation message and returns to the first step when it closes. */
s32 func_80066E48(void *arg)
{
    typedef struct { u8 pad0[4]; s8 mode; u8 step; union { s8 b; s16 h; } state; } Menu_80066E48;
    extern s32 D_8008CAEC[], D_8008CB40[], D_8008CAF8[], D_8008CB08[], D_8008CADC[];
    extern s32 Moji_flag[];
    extern u8 D_80098A48;
    void MojiTaskKill();
    void MojiTaskExec();
    Menu_80066E48 *menu = arg;

    switch (menu->state.b) {
    case 0:
        MojiTaskKill();
        if (menu->mode == 1) {
            MojiTaskExec(0, D_8008CAEC[0], -1);
            MojiTaskExec(2, D_8008CB08[0], -1);
        } else {
            MojiTaskExec(0, D_8008CB40[0], -1);
            MojiTaskExec(2, D_8008CADC[0], -1);
        }
        MojiTaskExec(1, D_8008CAF8[D_80098A48], -1);
        menu->state.b++;
        break;
    case 1:
        if (Moji_flag[0] & 0x80000) {
            menu->step = 0;
            menu->state.h = 0;
        }
        break;
    }
    return 1;
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80066764", func_80066F40);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80066764", func_80067174);
/* Shows a confirmation message and returns to the first step when it closes. */
s32 func_8006779C(void *arg)
{
    typedef struct { u8 pad0[4]; s8 mode; u8 step; union { s8 b; s16 h; } state; } Menu_80066D60;
    extern s32 D_8008CAEC[], D_8008CB40[], D_8008CAF8[], D_8008CAD8[];
    extern s32 Moji_flag[];
    extern u8 D_80098A48;
    void MojiTaskKill();
    void MojiTaskExec();
    Menu_80066D60 *menu = arg;

    switch (menu->state.b) {
    case 0:
        MojiTaskKill();
        if (menu->mode == 1) {
            MojiTaskExec(0, D_8008CAEC[0], -1);
        } else {
            MojiTaskExec(0, D_8008CB40[0], -1);
        }
        MojiTaskExec(1, D_8008CAF8[D_80098A48], -1);
        MojiTaskExec(2, D_8008CAD8[0], -1);
        menu->state.b++;
        break;
    case 1:
        if (Moji_flag[0] & 0x80000) {
            menu->step = 0;
            menu->state.h = 0;
        }
        break;
    }
    return 1;
}

/* Initialises the five save slots and the text that names them. */
void func_80067884(void)
{
    extern u8 D_8008CE94[][13];
    extern u8 D_8008D029[];
    extern u8 *D_8008D168[];
    extern u8 *D_8008D184[];
    extern u8 D_8008FA64[];
    extern u8 D_80097FFC[];
    extern u8 D_800BAF38[][0x180];
    void func_80064CB8();
    s32 i;
    s32 j;

    for (i = 0; i < 5; i++) {
        u8 *slot = D_800BAF38[i];

        func_80064CB8(slot, D_8008FA64);
        slot[0x109] = 0;
        slot[0x100] = 0;
        for (j = 0; j < 13; j++) {
            D_8008D168[i][j] = D_8008CE94[slot[0x100]][j];
        }
        for (j = 0; j < 8; j++) {
            D_8008D184[i][j] = (slot + j)[0x101] = D_80097FFC[j];
        }
        D_8008D168[i][-2] = D_8008D029[i];
    }
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80066764", func_800679B8);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80066764", func_80067B7C);
/* Copies the glyphs for the current clock digits into the message text. */
void func_80067D10(void)
{
    extern u8 D_80098A04;
    extern u16 D_80098124[];
    extern u16 D_80098126[];
    extern u16 D_8008FA84[], D_8008FA88[], D_8008FA8A[], D_8008FA8E[], D_8008FA90[], D_8008FA94[], D_8008FA96[];
    extern u8 D_80098800[], D_80098801[], D_80098802[], D_80098803[], D_80098804[], D_80098805[];
    s32 unused[2];

    D_8008FA84[0] = D_80098126[D_80098A04];
    D_8008FA96[0] = D_80098124[D_80098805[0]];
    D_8008FA94[0] = D_80098124[D_80098804[0]];
    D_8008FA90[0] = D_80098124[D_80098803[0]];
    D_8008FA8E[0] = D_80098124[D_80098802[0]];
    D_8008FA8A[0] = D_80098124[D_80098801[0]];
    D_8008FA88[0] = D_80098124[D_80098800[0]];
}

