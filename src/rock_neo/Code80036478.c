#include "common.h"

/* Sets up an enemy's sight probe: which row of the sight table it uses and how high above the enemy
   its eye is (given in units, stored divided by 16). */
void Sight_probe_init(u8 *probe, s8 kind, u32 height) {
    probe[6] = kind;
    probe[0xF] = height >> 4;
    probe[7] = 0;
}
