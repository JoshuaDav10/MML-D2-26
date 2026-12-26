#ifndef STAGE_FACE_PAIR_B_H
#define STAGE_FACE_PAIR_B_H

#include "types.h"
typedef struct { u8 frame, prev; s8 index; } FacePairBTrack;
typedef struct { FacePairBTrack track[2]; u8 pad06[2]; u8 *frames[2]; } FacePairB;

#endif
