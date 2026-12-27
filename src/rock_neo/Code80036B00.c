#include "common.h"

/* The unsized-array spelling on the LOADS is load-bearing here, and not for
 * addressing: it sets MEM_IN_STRUCT_P on the load so GCC 2.7's
 * true_dependence cannot hoist it above the p[1..] stores. See LESSONS. */
extern u8 D_8009A370[];
extern u8 D_8009A371[];
extern u8 D_8009A372[];
extern u16 D_8009A374[];

/* Writes the fog setting last made with Fog_set to four s16: red, green, blue and the fog
   distance. */
void Fog_get(s16 *out) {
    out[0] = D_8009A370[0];
    out[1] = D_8009A371[0];
    out[2] = D_8009A372[0];
    out[3] = D_8009A374[0];
}
