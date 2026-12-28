#include "common.h"

/* Keep these routines in link order. */
extern s32 Hud_stage_gauge_state;
extern s32 Hud_stage_gauge_word4;
extern s32 Hud_stage_gauge_word8;
extern s32 Hud_stage_gauge_shift;
extern s32 Hud_stage_gauge_word10;
extern s32 Hud_stage_gauge_slide_x;
extern s32 Hud_stage_gauge_x;
extern s32 Hud_stage_gauge_word1C;

/* Takes the boss life gauge off the screen: clears the status display's sixth panel. */
void Hud_stage_gauge_off(void) {
    Hud_stage_gauge_state = 0;
    Hud_stage_gauge_word4 = 0;
    Hud_stage_gauge_word8 = 0;
    Hud_stage_gauge_shift = 0;
    Hud_stage_gauge_word10 = 0;
    Hud_stage_gauge_slide_x = 0;
    Hud_stage_gauge_x = 0;
    Hud_stage_gauge_word1C = 0;
}

/* Returns 1 when the life shield is down, dropping it first when it is up and raise is non-zero. Returns 0 while
 * the invulnerable timer runs, or when the shield is up and raise is 0. State 3 (coming back, 6 frames) counts as
 * up, but Pl_shield_drop acts only in state 0: a hit then returns 1 and yet does not drop the shield. */
s32 Pl_shield_drop_try(s32 raise)
{
    extern s8 Hud_alert_frames;
    extern s8 Hud_rest_frames;
    extern s16 Hud_shield_down_frames;
    extern s16 Pl_invulnerable_timer;
    void Pl_shield_drop();
    extern u8 Hud_shield_state;

    if (Pl_invulnerable_timer > 0) {
        return 0;
    }
    if (Hud_shield_state == 0 || Hud_shield_state == 3) {
        if (raise != 0) {
            Pl_shield_drop();
            Hud_alert_frames = 0;
            Hud_rest_frames = 0;
            Hud_shield_down_frames = 0;
            return 1;
        }
        return 0;
    }
    return 1;
}

