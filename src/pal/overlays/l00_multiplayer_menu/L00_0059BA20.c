#include "common.h"
/* Ported from rac3-decomp's func_L01_003F2AF8 (src/levels/shared/L01_003F29F8.c, GPL-3.0), the same code in both games. */


extern void func_0043A710(void *, s32, s32, f32, f32, f32, f32);

void func_L00_0059BA20(void *a0, u8 *a1) {
    a1[29] = 0;
    if (*(f32 *)(a1 + 16) >= 0.0f) {
        func_0043A710(a0, 0, 3, 1.1100293f, 0.005f, 0.2f, 0.0f);
    }
}
