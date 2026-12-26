#ifndef STAGE_FACE_SCRIPT_ST17_H
#define STAGE_FACE_SCRIPT_ST17_H

#include "types.h"
typedef struct {
    u8 frame;
    u8 prev;
    s8 index;
} FaceScriptTrack;
typedef struct {
    FaceScriptTrack track[2];
    u8 pad6[2];
    s8 *frames[2];
} FaceScript;

#endif
