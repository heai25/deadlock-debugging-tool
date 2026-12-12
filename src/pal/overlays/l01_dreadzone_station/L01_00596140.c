#include "common.h"
/* Ported from rac3-decomp's func_L01_004453B8 (src/levels/shared/L01_004453B8.c, GPL-3.0), the same code in both games. */


extern f32 func_00454370(f32 a, f32 b);
extern f32 func_00454140(f32 a);
extern f32 func_00454328(f32 a, f32 b);

f32 func_L01_00596140(f32 a, f32 b, f32 t) {
    f32 r = func_00454370(b, a);
    f32 c = func_00454140(t * 3.1415927f);
    return func_00454328(a, r * ((1.0f - c) * 0.5f));
}
