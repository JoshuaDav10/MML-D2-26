#ifndef STAGE_W7_80120120_H
#define STAGE_W7_80120120_H

#include "types.h"
typedef struct { s16 frame; s16 prevFrame; s16 index; } Track80120120;
typedef struct { Track80120120 track[2]; s16 *frames[2]; } Face80120120;

#endif
