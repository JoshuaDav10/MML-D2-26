#ifndef STAGE_FACE_PAIR_H
#define STAGE_FACE_PAIR_H

#include "types.h"
typedef struct { u8 frame, prev; s8 index; } FacePairTrack;
typedef struct { u8 pad00[4]; u8 *frames[2]; FacePairTrack track[2]; } FacePair;

#endif
