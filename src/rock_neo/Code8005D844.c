#include "common.h"

extern s8  Hud_stage_gauge_state;
extern s8  Hud_stage_gauge_shift;
extern s8  D_800BBE39;
extern s16 Hud_stage_gauge_x;
extern s16 Hud_stage_gauge_y;

/* Puts the boss life gauge on the screen (the status display's sixth panel) at (x, y); shift scales life
 * units down to pixels. */
void Hud_stage_gauge_on(s16 x, s16 y, s8 shift) {
    Hud_stage_gauge_state = 3;
    Hud_stage_gauge_x = x;
    Hud_stage_gauge_y = y;
    Hud_stage_gauge_shift = shift;
    D_800BBE39 = 1;
}
