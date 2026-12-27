#include "common.h"

extern void (*D_8008A0CC[])(void);

/* Entry of player shot kind 0x80 (weapon 0): runs the routine for the shot's mode (byte 8). */
void func_800433C0(u8 *shot) {
    D_8008A0CC[shot[0x8]]();
}
