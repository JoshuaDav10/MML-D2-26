#include "common.h"

typedef struct {
    u8  pad0[0x76];
    s8  x76;
    u8  pad77[0xC0 - 0x77];
    s32 xC0;
} OBJ52;

/* Unhooks an object from something that is going away: if it stands on (word 0xC0) that thing, clears the
 * word and the flag at 0x76. */
void Obj_rider_release(s32 gone, OBJ52 *rider) {
    if ((rider->x76 != 0) && (gone == rider->xC0)) {
        rider->x76 = 0;
        rider->xC0 = 0;
    }
}
