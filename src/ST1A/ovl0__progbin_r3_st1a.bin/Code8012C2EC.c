#include "common.h"

/* Keep these stage routines in link order. */
/* Takes the highest numbered small object slot it can get for a small object of kind 0, then
 * closes this event work. */
void Eve_work21_main(u8 *work) {
    u8 *Small_obj_alloc_at();
    void Close_EVE_WORK();
    s32 i;
    u8 *slot;

    for (i = 0x1F; i >= 0; i--) {
        slot = Small_obj_alloc_at(i);
        if (slot != 0) {
            slot[0] = 1;
            slot[2] = 0;
            break;
        }
    }
    Close_EVE_WORK(work);
}

