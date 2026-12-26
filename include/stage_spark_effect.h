#ifndef STAGE_SPARK_EFFECT_H
#define STAGE_SPARK_EFFECT_H

#include "types.h"
typedef struct {
    u8 active;
    u8 pad1;
    u8 type;
    u8 kind;
    u8 pad4[8];
    u8 id;
    u8 index;
    u8 side;
} SparkEffect;
typedef struct {
    u8 pad0;
    u8 id;
} SparkSource;
typedef struct {
    u8 pad0[0x5C];
    SparkSource *parts[4];
} SparkOwner;

#endif
