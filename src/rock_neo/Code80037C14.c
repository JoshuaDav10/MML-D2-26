#include "common.h"

extern u16 Map_block_life[];

/* Returns the life left in a map block (low 12 bits of its life word; 0 once it has burst), or -1 for
 * a number past 0x7FFF. Stage 06 compares it from call to call to find which of
 * seven blocks lost life.
 *
 * For the match: the goto to a shared return lets the range test and the result share one register.
 * Setting r before the test, or returning early, adds an instruction. */
s32 Map_block_life_get(u16 block) {
    s32 r;

    if (block > 0x7FFF) {
        r = -1;
        goto end;
    }
    r = Map_block_life[block * 6] & 0xFFF;
end:
    return r;
}
