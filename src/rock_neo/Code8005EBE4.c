#include "common.h"
#include "rock_neo/part_kinds.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
extern s32 Sub_screen_work;
extern u8 Sub_screen_old_part_0;
extern u8 Sub_screen_old_part_1;
extern u8 Sub_screen_old_part_2;
extern u8 Sub_screen_old_weapon;
extern M2C_UNK Player_work;

/* Prepares the sub screen's work record: clears its first word and remembers the player's bytes 0x450 to
 * 0x452 and the right weapon (0x170), so that changes can be seen on the way out. */
void Sub_screen_work_init(void) {
    Sub_screen_work = 0;
    Sub_screen_old_part_0 = ((PLAYER_ARMS *)&Player_work)->equipped_parts[0];
    Sub_screen_old_part_1 = ((PLAYER_ARMS *)&Player_work)->equipped_parts[1];
    Sub_screen_old_part_2 = ((PLAYER_ARMS *)&Player_work)->equipped_parts[2];
    Sub_screen_old_weapon = (u8)((PLAYER_ARMS *)&Player_work)->weapon_right_no;
}

