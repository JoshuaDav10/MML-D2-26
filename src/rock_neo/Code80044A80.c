#include "common.h"

void Effect_free(u8 *);

void func_80044A80(u8 *o) {
    o[0] = 0;
    Effect_free(o);
}
