#include "common.h"
/* Ported from rac3-decomp's func_L01_00403B68 (src/levels/shared/L01_00403B68.c, GPL-3.0), the same code in both games. */


extern s32 D_L00_00222288;
extern void func_L00_005AFCE8(s32);

void func_L00_005B0528(void) {
    D_L00_00222288 = 0x100FF;
    func_L00_005AFCE8(0);
}
