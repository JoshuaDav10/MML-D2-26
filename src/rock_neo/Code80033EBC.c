#include "common.h"

extern s32 Hit_count;
extern s32 Homing_slots_used;
extern s8 Target_sight_id;
extern s8 Target_sight_id_1;
extern s8 Target_sight_id_2;
extern s8 Target_sight_id_3;
extern s32 Target_probe_count;
extern s32 Target_chosen_id;
extern s32 Target_hold_timer;

/* Resets targeting when an area is entered (Sce_area_enter): empties the hit list, frees all 24 homing slots (the
   low 8 bits, which have no slot, stay set), drops the four sight probes and forgets the chosen
   target. */
void Target_reset(void) {
    Hit_count = 0;
    Homing_slots_used = 0xFF;
    Target_sight_id = 0;
    Target_sight_id_1 = 0;
    Target_sight_id_2 = 0;
    Target_sight_id_3 = 0;
    Target_probe_count = 0;
    Target_chosen_id = 0;
    Target_hold_timer = 0;
}
