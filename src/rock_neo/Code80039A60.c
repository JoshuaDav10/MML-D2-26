#include "common.h"

/* Keep these routines in link order. */
/* Runs the queued camera command, if any: 1 follows normally, 2 turns behind the player, 3 saves the
   camera record and holds the view, 4 restores the record and then turns behind the player. */
void Camera_command_run(void) {
    typedef struct { u8 pad0[4]; u8 gameCamera; u8 follow; u8 pad6[2]; s32 words[55]; } Camera_80039A60;
    extern s32 Camera_command_head;
    extern s32 Camera_command_count;
    extern u32 *Camera_command_queue[];
    extern Camera_80039A60 Camera_saved;
    extern Camera_80039A60 Camera_work;
    u32 *command;

    if (Camera_command_count != 0) {
        command = Camera_command_queue[Camera_command_head];
        Camera_command_count--;
        switch (*command) {
        case 0:
            break;
        case 1:
            Camera_work.follow = 0;
            break;
        case 3:
            Camera_saved = Camera_work;
            Camera_work.follow = 6;
            break;
        case 4:
            Camera_work = Camera_saved;
        case 2:
            Camera_work.follow = 4;
            break;
        case 5:
        case 6:
            break;
        }
    }
}

