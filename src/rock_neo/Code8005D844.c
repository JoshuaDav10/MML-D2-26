#include "common.h"

extern s8  D_800BBE2C;
extern s8  D_800BBE38;
extern s8  D_800BBE39;
extern s16 D_800BBE44;
extern s16 D_800BBE46;

/* Puts the boss life gauge on the screen (the status display's sixth panel) at (x, y); shift scales life
 * units down to pixels. */
void Hud_stage_gauge_on(s16 x, s16 y, s8 shift) {
    D_800BBE2C = 3;
    D_800BBE44 = x;
    D_800BBE46 = y;
    D_800BBE38 = shift;
    D_800BBE39 = 1;
}
