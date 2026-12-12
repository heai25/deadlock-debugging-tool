#include "common.h"
/* Ported from rac3-decomp's func_003D7850 (src/frontbin/3D72B0.c, GPL-3.0), the same code in both games. */


extern void func_004F8840(s32, s32, s32, s32, s32);
 
void func_L00_0068DAC0(s32 a0, s32 a1, s32 a2) {
    func_004F8840(a0, a1, 0x100, 0x100, a2);
}
