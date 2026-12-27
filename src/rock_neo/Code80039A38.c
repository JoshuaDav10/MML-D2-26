#include "common.h"

extern s32 D_80097D6C;
extern s32 D_80097D70;

void Camera_command_push(void);

/* Makes a camera command the only one queued; Camera_command_run runs it on the next camera frame. The
   command pointer callers pass is handed straight on to Camera_command_push, though the C does not show
   it. */
void Camera_command_set(void) {
    D_80097D6C = 0;
    D_80097D70 = 0;
    Camera_command_push();
}
