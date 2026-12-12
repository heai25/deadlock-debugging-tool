#include "common.h"
/* Ported from rac3-decomp's func_L01_00494070 (src/levels/shared/L01_00493BC8.c, GPL-3.0), the same code in both games. */


extern u8 D_0020FFA0[];

s32 func_004E8350(s32 i) {
    return D_0020FFA0[i] != 0;
}
