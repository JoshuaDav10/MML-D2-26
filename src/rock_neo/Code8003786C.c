#include "common.h"

extern s16 Map_block_life[];

/* Sets a breakable map block's life word to 0, without the debris of a burst. Stages call it for
   a block that a scenario flag says is already broken, or to take blocks away during a scene. */
void Map_block_life_clear(u16 block) {
    Map_block_life[block * 6] = 0;
}
