#ifndef STAGE_ST03_PANEL_H
#define STAGE_ST03_PANEL_H

#include "types.h"
typedef struct {
    u8 pad0[8];
    void *data;
    u8 padC[4];
} St03Panel;
typedef struct {
    u8 b0, b1, b2, b3, b4, b5, b6, b7;
} St03PanelRect;

#endif
