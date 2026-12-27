#include "common.h"

extern u8 Obj_solid_list[];
extern u8 Obj_mover_list[];
extern u8 *Obj_solid_list_end;
extern u8 *Obj_mover_list_end;

/* Empties the lists of solid objects and movers. Called on entering an area; each frame Obj_solid_run empties
 * them itself. */
void Obj_solid_lists_reset(void) {
    Obj_solid_list_end = Obj_solid_list;
    Obj_mover_list_end = Obj_mover_list;
}
