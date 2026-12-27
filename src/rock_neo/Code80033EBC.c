#include "common.h"

extern s32 Hit_count;
extern s32 Homing_slots_used;
extern s8 D_8009A306;
extern s8 D_8009A31A;
extern s8 D_8009A32E;
extern s8 D_8009A342;
extern s32 D_80098560;
extern s32 D_80098564;
extern s32 D_80098568;

/* Resets targeting when an area is entered (Sce_area_enter): empties the hit list, frees all 24 homing slots (the
   low 8 bits, which have no slot, stay set), drops the four sight probes and forgets the chosen
   target. */
void func_80033EBC(void) {
    Hit_count = 0;
    Homing_slots_used = 0xFF;
    D_8009A306 = 0;
    D_8009A31A = 0;
    D_8009A32E = 0;
    D_8009A342 = 0;
    D_80098560 = 0;
    D_80098564 = 0;
    D_80098568 = 0;
}
