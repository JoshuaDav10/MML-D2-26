#ifndef STAGE_EVENT_8010494C_H
#define STAGE_EVENT_8010494C_H

#include "types.h"
typedef struct { u8 pad0[0xD]; u8 request; u8 kind; u8 padF[0x47]; u16 height; } Part8010494C;
typedef struct { u8 pad0[0x10]; s32 timer; u8 pad14[0x10]; Part8010494C *door; u8 pad28[8]; Part8010494C *lamp; } Work8010494C;
typedef struct { s16 value; } Short8010494C;

#endif
