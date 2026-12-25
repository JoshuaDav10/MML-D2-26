#ifndef STAGE_SCRIPT_STATE_H
#define STAGE_SCRIPT_STATE_H

#include "types.h"

/* Position in the current animation script. */
typedef struct {
    u8 *entry;
    s16 frame;
} ScriptState;

#endif
