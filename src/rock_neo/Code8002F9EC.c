#include "common.h"

void func_8002FA38(void *, void *, void *);

/* Obj_model_set with the model list at 0x80190000 instead of 0x8016C000. Objects whose model is
   at or above that address are kept by func_8002FBF4. `variant` is a byte the entry must
   match, or 0 for any. */
void func_8002F9EC(void *object, void *variant) {
    func_8002FA38(object, (void *)0x80190000, variant);
}
