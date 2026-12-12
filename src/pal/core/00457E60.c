#include "common.h"
/* Ported from rac3-decomp's func_L01_00412BC0 (src/levels/shared/L01_00412BB0.c, GPL-3.0), the same code in both games. */


extern void func_00455288(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);

void func_00457E60(s32 a0, s32 a1, s32 a2, f32 x, f32 y, f32 z) {
    func_00455288(x, y, z, z, a0, a1, a2, 0, 0, 0x80000000, 0.0f, 0.0f);
}
