#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
extern s32 Sub_screen_work;
extern u8 D_800A38F8;
extern u8 D_800A38F9;
extern u8 D_800A38FA;
extern u8 D_800A38FB;
extern M2C_UNK Player_work;

/* Prepares the sub screen's work record: clears its first word and remembers the player's bytes 0x450 to
 * 0x452 and the right weapon (0x170), so that changes can be seen on the way out. */
void Sub_screen_work_init(void) {
    Sub_screen_work = 0;
    D_800A38F8 = M2C_FIELD(&Player_work, u8 *, 0x450);
    D_800A38F9 = M2C_FIELD(&Player_work, u8 *, 0x451);
    D_800A38FA = M2C_FIELD(&Player_work, u8 *, 0x452);
    D_800A38FB = M2C_FIELD(&Player_work, u8 *, 0x170);
}

