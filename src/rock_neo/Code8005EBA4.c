#include "common.h"

extern s16 Pl_invulnerable_timer;
extern s16 Pl_camouflage_timer;

/* Sets the life gauge panel's countdown at 0x1C. While it runs the player is invulnerable: hits
   take no life and leave the life shield up. Item 0x43 gives 900 frames. */
void Pl_invulnerable_time_set(s16 frames) { Pl_invulnerable_timer = frames; }
