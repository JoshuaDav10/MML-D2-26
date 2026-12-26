#ifndef STAGE_PARTS_8010CB1C_H
#define STAGE_PARTS_8010CB1C_H

#include "types.h"
typedef struct {
    u8 pad00[0x80];
    void *glow;
    void *trail;
    u8 pad88[0xE8 - 0x88];
    u8 *parts[2];
} Parts_8010CB1C;

#endif
