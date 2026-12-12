#include "common.h"
/* Ported from rac3-decomp's func_L01_003F1E68 (src/levels/shared/L01_003EB9C8.c, GPL-3.0), the same code in both games. */


extern void func_L00_006014A0();
extern s32 D_0021DE40;

void func_L00_00597408(void *a, s32 b, void *c) {
    func_L00_006014A0(a, b, c);
    D_0021DE40 += 1;
}
