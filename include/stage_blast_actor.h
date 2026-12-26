#ifndef STAGE_BLAST_ACTOR_H
#define STAGE_BLAST_ACTOR_H

#include "types.h"
typedef struct { s16 x, y, z, pad; } BlastPos;
typedef struct {
    u8 pad00[2];
    u8 type;
    u8 pad03[5];
    u8 state;
    u8 step;
    u8 substep;
    u8 pad0B[9];
    BlastPos pos;
    u8 pad1C[0x52];
    u16 total;
    u8 pad70[0x44];
    u32 color;
    u8 padB8[0x30];
    u32 damage;
} BlastActor;

#endif
