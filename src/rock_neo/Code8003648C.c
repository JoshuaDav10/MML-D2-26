#include "common.h"

extern void Sight_probe_check_heading(s32, void *, s16);

/* The sight check looking along the actor's own heading. Callers use the result of Sight_probe_check_heading,
   which is left in the return register although this is declared void. */
void Sight_probe_check(s32 probe, void *actor) {
    Sight_probe_check_heading(probe, actor, *(s16 *)((u8 *)actor + 0x56));
}
