#include "common.h"

/* Keep these routines in link order. */
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80037890", func_80037890);
/* Return the life left on the breakable object a hit code names, or -1. */
s32 func_80037BB4(s32 hit) {
    typedef struct { u16 life; u16 pad[5]; } Life_80037BB4;
    extern Life_80037BB4 D_8015C006[];
    s32 life;

    if (hit > 0 && (u16)hit <= 0x7FFFu) {
        life = D_8015C006[(u16)hit].life & 0xFFF;
        if (life == 0) {
            return 0;
        }
        if (hit & 0xF0000) {
            return life;
        }
    }
    return -1;
}

