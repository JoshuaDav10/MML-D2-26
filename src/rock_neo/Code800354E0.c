#include "common.h"

extern u32 Homing_slots_used;

void func_800354E0(s32 arg0) {
    Homing_slots_used &= ~(0x80000000 >> arg0);
}
