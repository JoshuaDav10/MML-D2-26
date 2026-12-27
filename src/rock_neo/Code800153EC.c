#include "common.h"

extern void (*D_80082104[])(u8 *, u8 *);

/* Actor routine of the title screen: runs init, update or free from D_80082104
   by the state at actor[8]. The script work block is at actor + 0x348. */
void Title_actor_run(u8 *actor) {
    D_80082104[actor[0x8]](actor, actor + 0x348);
}
