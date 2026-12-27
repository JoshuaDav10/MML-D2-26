#include "common.h"

extern void (*D_8008A358[])(void);

/* Entry of effect kind 0x86 (thrown pieces): runs the routine for the effect's mode (byte 8). */
void func_8004569C(u8 *effect) {
    D_8008A358[effect[0x8]]();
}
