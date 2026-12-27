#include "common.h"

/* Sets the depth limit at 0x1F800076, past which Map_cell_cull drops a map cell. The Draw_scale
   functions set it too. No caller has been found in the C. */
void Map_draw_limit_set(s16 limit) {
    *(s16*)0x1F800076 = limit;
}
