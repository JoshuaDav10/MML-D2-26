#include "common.h"

extern void (*D_8008D7C0[])(void);

/* Runs the weapon panel of the status display: the routine for its mode (byte 4). */
void func_8005C868(u8 *panel) {
    D_8008D7C0[panel[0x4]]();
}
