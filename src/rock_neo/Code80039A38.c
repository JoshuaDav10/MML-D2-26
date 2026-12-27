#include "common.h"

extern s32 Camera_command_head;
extern s32 Camera_command_count;

void Camera_command_push(void);

/* Makes a camera command the only one queued; Camera_command_run runs it on the next camera frame. The
   command pointer callers pass is handed straight on to Camera_command_push, though the C does not show
   it. */
void Camera_command_set(void) {
    Camera_command_head = 0;
    Camera_command_count = 0;
    Camera_command_push();
}
