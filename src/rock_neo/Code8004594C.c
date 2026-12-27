#include "common.h"

/* Mode 3 of effect kind 0x86: counts byte 0xB down and goes to the next mode, which frees the piece. No
   code that sets mode 3 was found: mode 2 goes straight to 4. */
void func_8004594C(u8 *effect)
{
    u8 timer;
    timer = *(effect + 0xB) - 1;
    *(effect + 0xB) = timer;
    if (!(timer & 0xFF)) {
        *(effect + 0x8) = (u8)(*(effect + 0x8) + 1);
    }
}
