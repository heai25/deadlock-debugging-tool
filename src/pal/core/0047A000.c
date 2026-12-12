#include "common.h"
/* Ported from rac3-decomp's func_L01_0044EBA0 (src/levels/shared/L01_0044E130.c, GPL-3.0), the same code in both games. */


extern f32 func_00454158(f32);
extern f32 func_00454140(f32);
extern f32 func_00454328(f32, f32);

void func_0047A000(u8 *obj, f32 *a, f32 *b, f32 scale, f32 da, f32 db) {
    *(f32 *)(obj + 240) = scale * func_00454158(*a) * func_00454158(*b);
    *(f32 *)(obj + 244) = scale * func_00454158(*a) * func_00454140(*b);
    *a = func_00454328(*a, da);
    *b = func_00454328(*b, db);
}
