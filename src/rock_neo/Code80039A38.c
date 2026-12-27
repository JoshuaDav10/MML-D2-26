#include "common.h"

extern s32 D_80097D6C;
extern s32 D_80097D70;

void func_800399EC(void);

/* Makes a camera command the only one queued; func_80039A60 runs it on the next camera frame. The
   command pointer callers pass is handed straight on to func_800399EC, though the C does not show
   it. */
void func_80039A38(void) {
    D_80097D6C = 0;
    D_80097D70 = 0;
    func_800399EC();
}
