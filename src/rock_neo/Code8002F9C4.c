#include "common.h"
#include "memory_map.h"

void Obj_model_entry_set(s32, s32, s32);

/* Gives an object its model: Obj_model_entry_set finds the entry for the object's pool class
   (from byte 1) and its kind (byte 2) in the model list at 0x8016C000, and sets the
   model pointer; actors also get their joint table and motion pointers. variant points at
   a variant byte the entry must also match (often object + 3), or 0 to take any. */
void Obj_model_set(s32 object, s32 variant) {
    Obj_model_entry_set(object, MEM_STAGE_EBD, variant);
}
