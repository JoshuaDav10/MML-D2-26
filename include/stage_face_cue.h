#ifndef STAGE_FACE_CUE_H
#define STAGE_FACE_CUE_H

#include "types.h"

/* One cue of a face script: at this scene and time, start this frame list.
 * A list of cues ends with a scene whose low byte is 0xFF. */
typedef struct {
    u16 scene, time, frames;
} FaceCue;

/* Scene fields the cues are compared with. */
typedef struct {
    u8 pad0[0x8];
    u16 scene;
    u8 padA[0x1C - 0xA];
    s32 time;
} CueScene;

#endif
