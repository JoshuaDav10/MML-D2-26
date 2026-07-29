#include "common.h"


typedef struct {
    u8 _0[0x8];
    u8 x8;
    u8 _9[0x2E - 0x9];
    s16 x2E;
    u8 _30[0x34 - 0x30];
    s16 x34;
} OBJ;

void func_800459A0(OBJ *o) {
    o->x2E = -0x28;
    o->x34 = 5;
    o->x8 = o->x8 + 1;
}
