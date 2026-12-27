#include "common.h"

/* Keep these routines in link order. */
/* Runs the queued camera command, if any: 1 follows normally, 2 turns behind the player, 3 saves the
   camera record and holds the view, 4 restores the record and then turns behind the player. */
void Camera_command_run(void) {
    typedef struct { u8 pad0[4]; u8 gameCamera; u8 follow; u8 pad6[2]; s32 words[55]; } Camera_80039A60;
    extern s32 D_80097D6C;
    extern s32 D_80097D70;
    extern u32 *D_8009869C[];
    extern Camera_80039A60 D_8009A478;
    extern Camera_80039A60 Camera_work;
    u32 *command;

    if (D_80097D70 != 0) {
        command = D_8009869C[D_80097D6C];
        D_80097D70--;
        switch (*command) {
        case 0:
            break;
        case 1:
            Camera_work.follow = 0;
            break;
        case 3:
            D_8009A478 = Camera_work;
            Camera_work.follow = 6;
            break;
        case 4:
            Camera_work = D_8009A478;
        case 2:
            Camera_work.follow = 4;
            break;
        case 5:
        case 6:
            break;
        }
    }
}

