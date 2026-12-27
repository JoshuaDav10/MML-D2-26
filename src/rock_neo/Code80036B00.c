#include "common.h"

/* The unsized-array spelling on the LOADS is load-bearing here, and not for
 * addressing: it sets MEM_IN_STRUCT_P on the load so GCC 2.7's
 * true_dependence cannot hoist it above the p[1..] stores. See LESSONS. */
extern u8 Fog_red[];
extern u8 Fog_green[];
extern u8 Fog_blue[];
extern u16 Fog_near[];

/* Writes the fog setting last made with Fog_set to four s16: red, green, blue and the fog
   distance. */
void Fog_get(s16 *out) {
    out[0] = Fog_red[0];
    out[1] = Fog_green[0];
    out[2] = Fog_blue[0];
    out[3] = Fog_near[0];
}
