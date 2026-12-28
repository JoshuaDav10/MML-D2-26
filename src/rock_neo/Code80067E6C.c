#include "common.h"

/* Keep these routines in link order. */
/* Sets up the 15 rows of records (9 + 3 + 3; value and 8-byte name): the built-in ones for a new game, or
 * the saved copy when load is non-zero. */
void Rank_tbl_init(s32 load)
{
    typedef struct { s32 value; u8 name[8]; s32 flag; } Rank_80067E6C;
    typedef struct { u8 pad0[0x84]; Rank_80067E6C ranks[15]; } Game_80067E6C;
    extern Game_80067E6C Game_work;
    extern u8 Rank_first_name_tbl[][8];
    extern u8 Rank_other_name_tbl[][8];
    extern s32 Rank_default_value_tbl[];
    extern s32 Rank_default_value_1_tbl[];
    extern s32 Rank_default_value_2_tbl[];
    extern u8 Save_rank_rows[];
    void func_800176A4();
    s32 i;

    if (load == 0) {
        /* each 8-byte name is copied as two words */
        for (i = 0; i < 9; i++) {
            Game_work.ranks[i].value = Rank_default_value_tbl[i];
            *(s32 *)Game_work.ranks[i].name = *(s32 *)Rank_first_name_tbl[i];
            *(s32 *)(Game_work.ranks[i].name + 4) = *(s32 *)(Rank_first_name_tbl[i] + 4);
            Game_work.ranks[i].flag = 0;
        }
        for (i = 0; i < 3; i++) {
            Game_work.ranks[i + 9].value = Rank_default_value_1_tbl[i];
            Game_work.ranks[i + 12].value = Rank_default_value_2_tbl[i];
            *(s32 *)Game_work.ranks[i + 9].name = *(s32 *)Rank_other_name_tbl[i];
            *(s32 *)(Game_work.ranks[i + 9].name + 4) = *(s32 *)(Rank_other_name_tbl[i] + 4);
            *(s32 *)Game_work.ranks[i + 12].name = *(s32 *)Rank_other_name_tbl[i + 3];
            *(s32 *)(Game_work.ranks[i + 12].name + 4) = *(s32 *)(Rank_other_name_tbl[i + 3] + 4);
            Game_work.ranks[i + 9].flag = 0;
            Game_work.ranks[i + 12].flag = 0;
        }
    } else {
        func_800176A4(Save_rank_rows, Game_work.ranks, 0xF);
    }
}

