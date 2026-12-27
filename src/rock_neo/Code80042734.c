#include "common.h"

extern void (*D_8008A0C4[])(void);

/* Runs the arm pose routine of the weapon in the left hand (player byte 0x171). */
void func_80042734(s8 *pl) {
    D_8008A0C4[pl[0x171]]();
}
