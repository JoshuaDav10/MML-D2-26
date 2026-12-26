#ifndef STAGE_PICK_1218A4_H
#define STAGE_PICK_1218A4_H

#include "types.h"
typedef struct { u8 b0, b1, b2, b3, b4, b5, pad6[2]; } Step1218A4;
typedef struct { u8 b0, b1, b2, b3, next[4]; } Move1218A4;
typedef struct { u8 b0, b1, b2, b3, b4, next[3]; } Seq1218A4;
typedef struct { s16 count; s16 pad2[3]; } Len1218A4;
typedef struct { Step1218A4 *moves; Step1218A4 *steps; u8 *frames; u8 padC[2]; u8 move; } Set1218A4;

#endif
