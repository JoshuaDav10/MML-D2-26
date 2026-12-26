#ifndef STAGE_EVENT_TABLES_H
#define STAGE_EVENT_TABLES_H

#include "types.h"
typedef struct { u8 pad00[0x24]; s32 data; } EventTable;
typedef struct { u8 pad00[0x18]; EventTable *first; EventTable *second; } EventResource;
typedef struct { u8 pad00[8]; u8 step; u8 pad09[0x13]; s32 firstData; s32 secondData; } EventTableWork;

#endif
