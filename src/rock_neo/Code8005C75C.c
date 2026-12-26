#include "common.h"

/* Keep these routines in link order. */
/* Counts how long the player has been moving or standing and fires once either runs out. */
void func_8005C75C(void *arg) {
    typedef struct {
        u8 pad0[0x14];
        s32 x;
        s16 y;
        u8 pad1A[0x12];
        s32 lastX;
        s16 lastY;
    } Player_8005C75C;
    extern s32 Player_work;
    void func_8005D528();
    u8 *watch = arg;

    if (watch[0xF] == 0) {
        Player_8005C75C *player = (Player_8005C75C *)&Player_work;

        if (watch[0xD] == 1 || watch[0xD] == 2) {
            (*(u16 *)(watch + 0x18))++;
            if (watch[0xC] != 0) {
                watch[0xA]++;
            } else {
                watch[0xA] = 0;
            }
            if (player->x == player->lastX && player->y == player->lastY) {
                watch[0xB]++;
            } else {
                watch[0xB] = 0;
            }
        }
        if (*(s16 *)(watch + 0x18) >= 0x96 || *(s8 *)(watch + 0xB) >= 0x5A
            || (*(s8 *)(watch + 0xA) >= 0x3C && *(s8 *)(watch + 0xB) >= 0x3C)) {
            func_8005D528();
        }
    }
}

