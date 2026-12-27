#include "common.h"

extern void func_800364B0(s32, void *, s16);

/* The sight check looking along the actor's own heading. Callers use the result of func_800364B0,
   which is left in the return register although this is declared void. */
void func_8003648C(s32 probe, void *actor) {
    func_800364B0(probe, actor, *(s16 *)((u8 *)actor + 0x56));
}
