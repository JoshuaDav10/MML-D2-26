#ifndef ROCK_NEO_SCENE_WORK_H
#define ROCK_NEO_SCENE_WORK_H

#include "types.h"

/* The running scene, one record for all scenes. */
typedef struct SCENE_WORK {
    u8 active;
    u8 number;    /* scene flag index base */
    u8 x2, x3;
    u8 step, substep, cue_step, x7; /* cue_step has scene-specific meaning */
    u8 shot, part, xA, xB;
    s32 timer;     /* 0x0C */
    s32 cue_time;
    s32 time;      /* frames since the scene began */
    s32 shot_time;
    s32 part_time;
    s32 x20;
    u8 *actors[32]; /* 0x24: actor per scene slot */
    u8 *cue;        /* 0xA4: current 8-byte cue */
} SCENE_WORK;       /* 0x800C4C48, size 0xA8 per splat syms */

/* Prefix of the area routine work. */
typedef struct SCE_AREA_WORK {
    u8 x0[4];
    u8 step;
} SCE_AREA_WORK;

#endif
