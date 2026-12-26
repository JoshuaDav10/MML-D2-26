#ifndef STAGE_LIST_8010214C_H
#define STAGE_LIST_8010214C_H

#include "types.h"
typedef struct { u8 id; u8 pad1[0x13]; } Item8010214C;
typedef struct { u32 count; Item8010214C *items; } List8010214C;

#endif
