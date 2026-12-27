#include "common.h"

extern void (*Pl_arm_right_tbl[])(void);

/* Runs the arm pose routine of the weapon in the right hand (player byte 0x170). */
void Pl_arm_right_run(s8 *pl) {
    Pl_arm_right_tbl[pl[0x170]]();
}
