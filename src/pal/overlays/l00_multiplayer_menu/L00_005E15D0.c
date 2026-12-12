#include "common.h"
/* Ported from rac3-decomp's func_L01_0043B5C8 (src/levels/shared/L01_0043B260.c, GPL-3.0), the same code in both games. */


extern s32 D_L00_002225A4;
extern s32 D_L00_002225A0;
extern s32 D_00269EA0[];
extern s32 D_L00_002225B4;
void func_L00_005E15D0(void) {
    s32 i;
    for (i = D_L00_002225A4; i < D_L00_002225A0; i++) {
        D_00269EA0[i] = 0;
    }
    D_L00_002225B4 = 0;
}
