#include "common.h"

extern void (*Title_actor_state_tbl[])(u8 *, u8 *);

/* Actor routine of the title screen: runs init, update or free from Title_actor_state_tbl
   by the state at actor[8]. The script work block is at actor + 0x348. */
void Title_actor_run(u8 *actor) {
    Title_actor_state_tbl[actor[0x8]](actor, actor + 0x348);
}
