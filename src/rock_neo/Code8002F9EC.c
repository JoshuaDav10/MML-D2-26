#include "common.h"
#include "memory_map.h"

void Obj_model_entry_set(void *, void *, void *);

/* Obj_model_set with the second model list, at 0x80190000, instead of the usual one at 0x8016C000.
   On the disc only eight area files (of stages 05, 06, 0A, 0B, 0D and 17) load data there, and
   stage code picks this list by stage number or by an object's variant. Objects whose model is at
   or above that address are kept by Obj_free_below_load_area. `variant` points at a byte the entry must
   match, or is 0 for any. */
void Obj_model_set_extra(void *object, void *variant) {
    Obj_model_entry_set(object, (void *)MEM_STAGE_EBD2, variant);
}
