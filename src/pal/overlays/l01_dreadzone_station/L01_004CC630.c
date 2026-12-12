/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_0053D9E8 (src/levels/shared/L39_0053D7E0.c, GPL-3.0), the same code in both games. */


extern void *func_L01_006BA5F0(s32, s32, s32);
s32 func_L01_004CC630(s32 a0) {
    return func_L01_006BA5F0(a0, 2, 0) != 0;
}
