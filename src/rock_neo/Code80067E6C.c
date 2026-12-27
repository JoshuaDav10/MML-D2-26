#include "common.h"

/* Keep these routines in link order. */
/* Sets up the 15 rows of records (9 + 3 + 3; value and 8-byte name): the built-in ones for a new game, or
 * the saved copy when load is non-zero. */
void func_80067E6C(s32 load)
{
    typedef struct { s32 value; u8 name[8]; s32 flag; } Rank_80067E6C;
    typedef struct { u8 pad0[0x84]; Rank_80067E6C ranks[15]; } Game_80067E6C;
    extern Game_80067E6C Game_work;
    extern u8 D_8008D034[][8];
    extern u8 D_8008D07C[][8];
    extern s32 D_8008FF64[];
    extern s32 D_8009813C[];
    extern s32 D_80098148[];
    extern u8 D_800B7AF0[];
    void func_800176A4();
    s32 i;

    if (load == 0) {
        for (i = 0; i < 9; i++) {
            Game_work.ranks[i].value = D_8008FF64[i];
            *(s32 *)Game_work.ranks[i].name = *(s32 *)D_8008D034[i];
            *(s32 *)(Game_work.ranks[i].name + 4) = *(s32 *)(D_8008D034[i] + 4);
            Game_work.ranks[i].flag = 0;
        }
        for (i = 0; i < 3; i++) {
            Game_work.ranks[i + 9].value = D_8009813C[i];
            Game_work.ranks[i + 12].value = D_80098148[i];
            *(s32 *)Game_work.ranks[i + 9].name = *(s32 *)D_8008D07C[i];
            *(s32 *)(Game_work.ranks[i + 9].name + 4) = *(s32 *)(D_8008D07C[i] + 4);
            *(s32 *)Game_work.ranks[i + 12].name = *(s32 *)D_8008D07C[i + 3];
            *(s32 *)(Game_work.ranks[i + 12].name + 4) = *(s32 *)(D_8008D07C[i + 3] + 4);
            Game_work.ranks[i + 9].flag = 0;
            Game_work.ranks[i + 12].flag = 0;
        }
    } else {
        func_800176A4(D_800B7AF0, Game_work.ranks, 0xF);
    }
}

