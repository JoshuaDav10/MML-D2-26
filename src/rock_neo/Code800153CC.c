#include "common.h"

void Actor_free(u8 *p);

/* State 2 of a title screen actor (third entry of Title_actor_state_tbl): frees it. */
void Title_actor_end(u8 *actor) {
    Actor_free(actor);
}
