#include "common.h"

extern s32 Game_logo_work[12];

/* Empties all four screen effect slots (12 bytes each). */
void Game_logo_init(void) {
    s32 *slot = Game_logo_work;
    s32 i = 0;

    do {
        i++;
        slot[0] = 0;
        slot[1] = 0;
        slot[2] = 0;
        slot += 3;
    } while (i < 4);
}
