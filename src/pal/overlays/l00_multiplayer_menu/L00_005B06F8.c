#include "common.h"
/* Ported from rac3-decomp's func_L01_00403C48 (src/levels/shared/L01_00403B68.c, GPL-3.0), the same code in both games. */


extern s32 D_L00_00222288;
extern void func_00459CE0(s32);
extern void func_0044A2A0(s32, s32, s32, s32);
extern void func_L00_005AFCE8(s32);

void func_L00_005B06F8(void) {
    func_00459CE0(0);
    func_0044A2A0(0, 0, 0, 128);
    D_L00_00222288 = 240;
    func_L00_005AFCE8(0);
}
