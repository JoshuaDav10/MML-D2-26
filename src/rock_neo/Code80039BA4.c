#include "common.h"

extern s8 Camera_mix_weight;
extern s8 Camera_mix_bias;

/* Sets how the second camera view is mixed in: the camera's own view gets `weight` parts out of
   0x100 - `bias`, the second view the rest. A weight of 0 turns mixing off. Stage code writes the two
   bytes itself; nothing found calls this. */
void Camera_view_mix_set(s8 weight, s8 bias) {
    Camera_mix_weight = weight;
    Camera_mix_bias = bias;
}
