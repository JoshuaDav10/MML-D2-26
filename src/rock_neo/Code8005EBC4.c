#include "common.h"

extern s16 Pl_invulnerable_timer;

/* Returns the frames of invulnerability left: while they run, hits neither drop the life shield nor take life. */
s16 Pl_invulnerable_time_get(void) {
    return Pl_invulnerable_timer;
}
