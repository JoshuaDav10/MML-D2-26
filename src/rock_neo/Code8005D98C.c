#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
M2C_UNK func_8005D4F8();
extern s8 D_800BBD87;
extern s16 D_800BBD94;

/* Raises the life alarm and holds it up (the player's hit code uses it when life is 0). Nothing while the
 * ward timer runs. */
void func_8005D98C(void) {
    if (D_800BBD94 <= 0) {
        D_800BBD87 = 1;
        func_8005D4F8();
    }
}

