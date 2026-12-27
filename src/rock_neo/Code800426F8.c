#include "common.h"

extern void (*D_8008A08C[])(void);

/* Runs the arm pose routine of the weapon in the right hand (player byte 0x170). */
void func_800426F8(s8 *pl) {
    D_8008A08C[pl[0x170]]();
}
