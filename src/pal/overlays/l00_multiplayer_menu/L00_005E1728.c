#include "common.h"
/* Ported from rac3-decomp's func_L01_0043B960 (src/levels/01_veldin/L01_0043B960.c, GPL-3.0), the same code in both games. */


extern s32 D_L00_002225A4;
s32 func_L00_005E1728(s32 a0) {
    if (a0 == 0xFF) return 0;
    return a0 >= D_L00_002225A4;
}
