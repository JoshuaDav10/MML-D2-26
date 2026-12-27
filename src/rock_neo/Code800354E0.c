#include "common.h"

extern u32 Homing_slots_used;

/* Frees a homing slot taken with Homing_slot_alloc; slot 0 is bit 31 of the mask. */
void Homing_slot_free(s32 slot) {
    Homing_slots_used &= ~(0x80000000 >> slot);
}
