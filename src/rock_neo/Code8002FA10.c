#include "common.h"

void Obj_model_entry_set(s32, s32, s32);

/* Obj_model_set with the model list at 0x801F2000. The only callers found are in the two support
   programs, for the parts of a menu. */
void Obj_model_set_menu(s32 object, s32 variant) {
    Obj_model_entry_set(object, 0x801F2000, variant);
}
