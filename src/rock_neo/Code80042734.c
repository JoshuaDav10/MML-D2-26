#include "common.h"

extern void (*Pl_arm_left_tbl[])(void);

/* Runs the arm pose routine of the weapon in the left hand (player byte 0x171). */
void Pl_arm_left_run(s8 *pl) {
    Pl_arm_left_tbl[pl[0x171]]();
}
