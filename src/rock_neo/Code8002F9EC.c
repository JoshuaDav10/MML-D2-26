#include "common.h"

void func_8002FA38(void *, void *, void *);

/* Obj_model_set with the second model list, at 0x80190000, instead of the usual one at 0x8016C000.
   On the disc only eight area files (of stages 05, 06, 0A, 0B, 0D and 17) load data there, and
   stage code picks this list by stage number or by an object's variant. Objects whose model is at
   or above that address are kept by func_8002FBF4. `variant` points at a byte the entry must
   match, or is 0 for any. */
void Obj_model_set_extra(void *object, void *variant) {
    func_8002FA38(object, (void *)0x80190000, variant);
}
