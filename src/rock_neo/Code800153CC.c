#include "common.h"

void Actor_free(u8 *p);

/* State 2 of a title screen actor (third entry of D_80082104): frees it. */
void Title_actor_end(u8 *actor) {
    Actor_free(actor);
}
