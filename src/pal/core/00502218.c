#include "common.h"
/* Ported from rac3-decomp's func_003E6CC0 (src/frontbin/3E6CB0.c, GPL-3.0), the same code in both games. */


typedef struct { u8 pad[0x18]; s32 arr[1]; } S_3E1770;
 
s32 func_00502218(void *p, s32 i) {
    return (*(S_3E1770 **)((u8 *)p + 0x4))->arr[i];
}
