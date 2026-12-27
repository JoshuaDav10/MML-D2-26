#include "common.h"

extern s16 Area_map_scroll_x;
extern s16 Area_map_scroll_y;

/* Centres the full-screen map again: clears its scroll offset. */
unknown_t Area_map_scroll_reset(void) {
    Area_map_scroll_x = 0;
    Area_map_scroll_y = 0;
}
