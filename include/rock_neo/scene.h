#ifndef ROCK_NEO_SCENE_H
#define ROCK_NEO_SCENE_H

#include "rock_neo.h"
#include "rock_neo/scene_work.h"

/* Each scene cue occupies eight bytes. */
typedef struct SCENE_CUE {
    u8 shot, part;
    s16 frames;
    void (*run)(SCENE_WORK *);
} SCENE_CUE;

/* Prefix of the area routine work. */
typedef struct SCE_AREA_WORK {
    u8 x0[4];
    u8 step;
} SCE_AREA_WORK;

extern SCENE_WORK Scene_work;

#endif
