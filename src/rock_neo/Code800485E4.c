#include "common.h"

extern void (*D_8008A778[])(void);

/* Entry of scene 0 (walking through an exit): runs the routine for the scene's step (byte 4). */
void func_800485E4(u8 *work) {
    D_8008A778[work[0x4]]();
}
