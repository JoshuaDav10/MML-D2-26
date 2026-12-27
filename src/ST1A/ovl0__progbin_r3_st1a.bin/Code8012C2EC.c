#include "common.h"
#include "rock_neo/obj_work.h"

/* Keep these stage routines in link order. */
/* Takes the highest numbered small object slot it can get for a small object of kind 0, then
 * closes this event work. */
void Eve_work21_main(EVE_OBJ_WORK *work) {
    u8 *Small_obj_alloc_at();
    void Close_EVE_WORK();
    s32 i;
    SMALL_OBJ_WORK *slot;

    for (i = 0x1F; i >= 0; i--) {
        slot = Small_obj_alloc_at(i);
        if (slot != 0) {
            slot->flags = 1;
            slot->kind = 0;
            break;
        }
    }
    Close_EVE_WORK(work);
}

