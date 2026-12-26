#ifndef STAGE_ST03_PART_POSE_H
#define STAGE_ST03_PART_POSE_H

#include "stage_actor_update.h"
typedef struct {
    u8 pad0[0xC4];
    ActorVector saved;
    u8 padCC[0x180 - 0xCC];
    ActorVector pose;
} St03PartPose;

#endif
