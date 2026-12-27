#include "common.h"

extern void (*D_8008D7C4[])(void);

/* Runs one of the three owned life bar panels: the routine for its mode (byte 4). */
void func_8005C978(u8 *panel) {
    D_8008D7C4[panel[0x4]]();
}
