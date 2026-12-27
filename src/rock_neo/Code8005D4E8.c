#include "common.h"

extern s8 D_800BBD84;
extern s8 D_800BBDAB;

/* Sets byte 0xC of the life gauge panel to 0: the blinking alert mark is off. */
void Hud_alert_mark_off(void) { D_800BBD84 = 0; }
