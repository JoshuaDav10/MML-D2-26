#include "common.h"

extern void (*Sce_exit_scene_step_tbl[])(void);

/* Entry of scene 0 (walking through an exit): runs the routine for the scene's step (byte 4). */
void Sce_exit_scene_main(u8 *work) {
    Sce_exit_scene_step_tbl[work[0x4]]();
}
