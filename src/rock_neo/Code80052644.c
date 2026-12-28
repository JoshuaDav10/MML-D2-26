#include "common.h"

typedef struct {
    u8  pad0[0x76];
    s8  ridden;
    u8  pad77[0xC0 - 0x77];
    s32 carrier;
} OBJ52;

/* Unhooks an object from something that is going away: if it stands on (carrier) that thing, clears the
 * word and ridden. */
void Obj_rider_release(s32 gone, OBJ52 *rider) {
    if ((rider->ridden != 0) && (gone == rider->carrier)) {
        rider->ridden = 0;
        rider->carrier = 0;
    }
}
