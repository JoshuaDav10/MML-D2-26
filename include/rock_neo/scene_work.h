#ifndef ROCK_NEO_SCENE_WORK_H
#define ROCK_NEO_SCENE_WORK_H

#include "types.h"

/* One of the 4-byte records of the model parts of an actor or big actor. */
typedef struct SCENE_PART {
    u8 mesh;           /* mesh number of the part */
    u8 x1, x2;
    s8 shown;          /* 0 shows the part, -1 hides it */
} SCENE_PART;

/* A view of an actor for cues that swap or hide parts of its model, whatever its kind. */
typedef struct SCENE_ACTOR_PARTS {
    u8 x0[0xF8];
    SCENE_PART part[13]; /* 0xF8 */
} SCENE_ACTOR_PARTS;

/* The running scene, one record for all scenes. */
typedef struct SCENE_WORK {
    u8 active;
    u8 number;    /* scene flag index base */
    u8 x2, x3;
    u8 step, substep, cue_step, x7; /* cue_step has scene-specific meaning */
    u8 shot, part;
    u8 xA;   /* 0x0A: in most cue scenes, skip bits: 1 skip asked for, 0x80 skipping not
                allowed; some scenes (5, 7, 0x37, 0x45) count with it instead */
    u8 xB;   /* 0x0B: a counter or index of each scene's own */
    s32 timer;     /* 0x0C */
    s32 cue_time;
    s32 time;      /* frames since the scene began */
    s32 shot_time;
    s32 part_time;
    s32 x20;
    u8 *actors[32]; /* 0x24: actor per scene slot */
    u8 *cue;        /* 0xA4: current 8-byte cue, see SCENE_CUE */
} SCENE_WORK;       /* 0x800C4C48, size 0xA8 per splat syms */

/* Each scene cue occupies eight bytes. */
typedef struct SCENE_CUE {
    u8 shot, part;   /* shot 0xFF ends the list */
    s16 frames;      /* frames the cue lasts, -1: never ends */
    void (*run)();   /* the cue's routine, called each frame with the scene */
} SCENE_CUE;

/* Prefix of the area routine work. */
typedef struct SCE_AREA_WORK {
    u8 x0[4];
    u8 step;
} SCE_AREA_WORK;

#endif
