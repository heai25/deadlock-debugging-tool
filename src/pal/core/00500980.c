/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_003E58F8 (src/frontbin/3E58A8.c, GPL-3.0), the same code in both games. */


extern s32 func_00501658();
 
s32 func_00500980(void **p) {
    return func_00501658(p) != 0;
}
