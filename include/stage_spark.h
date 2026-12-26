#ifndef STAGE_SPARK_H
#define STAGE_SPARK_H

#include "types.h"
typedef struct { u8 x, y, timer, size, color, pad5; u16 speed; } Spark;
typedef struct { u8 size, pad1; u16 color, speed, pad6; } SparkDef;

#endif
