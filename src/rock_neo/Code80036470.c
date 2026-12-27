#include "common.h"

/* Puts a sight probe back to its launch state (+7), so that the next Sight_probe_check starts
   a new flight. */
void Sight_probe_reset(u8 *probe) {
    probe[7] = 0;
}
