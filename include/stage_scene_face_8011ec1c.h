#ifndef STAGE_SCENE_FACE_8011EC1C_H
#define STAGE_SCENE_FACE_8011EC1C_H

#include "types.h"
/* Face of a person in a scene, kept at 0x500 in the actor. */
typedef struct {
    u16 flags;
    s16 x2;
    s16 timer;
    u8 pad6[0xC - 0x6];
    s16 mouth;
    s16 xE;
    s16 eyes;
} SceneFace_8011EC1C;

typedef struct {
    u8 pad0[0xA];
    u8 phase, started;
    u8 padC[0xAC - 0xC];
    u8 action;
    u8 padAD[0x500 - 0xAD];
    SceneFace_8011EC1C face;
} ScenePerson_8011EC1C;

#endif
