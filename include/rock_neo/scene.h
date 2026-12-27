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

extern SCENE_WORK Scene_work;

#endif
