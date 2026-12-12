#include "common.h"
/* Ported from rac3-decomp's func_L01_00412858 (src/levels/shared/L01_00412858.c, GPL-3.0), the same code in both games. */


extern void func_00454F98();

extern void func_00455288(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);
s32 func_00457AF8(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4) {
    ((void (*)(float, float, float, float, float, float, s32, s32, s32, s32, s32, unsigned long))func_00455288)((float)a0, (float)a1, 1.0f, 1.0f, 0.0f, 0.0f, a2, a3, a4, 1, 0, 0x80000000UL);
    return a0 - (((s32 (*)(s32, s32, float))func_00454F98)(a3, a4, 1.0f) >> 1);
}
