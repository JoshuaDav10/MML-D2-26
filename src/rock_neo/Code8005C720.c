#include "common.h"

extern void (*D_8008D7B4[])(void);

/* Runs the life panel of the status display: the routine for its mode (byte 4). */
void func_8005C720(u8 *panel) {
    D_8008D7B4[panel[0x4]]();
}
