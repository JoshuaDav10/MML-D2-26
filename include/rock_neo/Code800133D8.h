#ifndef CODE_800133D8_TMP_H
#define CODE_800133D8_TMP_H

#include "rock_neo.h"

s32 Task_chain(void (*)());

typedef struct CODE_800133D8_WORK {
    s16 x0;
} CODE_800133D8_WORK;

extern CODE_800133D8_WORK Code800133D8_work;

void Title_task();

#endif
