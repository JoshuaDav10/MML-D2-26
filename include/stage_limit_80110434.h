#ifndef STAGE_LIMIT_80110434_H
#define STAGE_LIMIT_80110434_H

#include "types.h"
typedef struct { u32 limit; u32 unused; } Limit80110434;
typedef struct { s8 used; u8 pad1; u8 kind; u8 pad3[9]; s8 flag; u8 padD[0xFF]; } Member80110434;

#endif
