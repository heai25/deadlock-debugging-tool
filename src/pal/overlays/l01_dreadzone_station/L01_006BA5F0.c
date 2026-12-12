#include "common.h"
/* Ported from rac3-decomp's func_L39_0066DD30 (src/levels/shared/L39_0066DD30.c, GPL-3.0), the same code in both games. */


extern s32 func_005123A0(void *);
extern void *func_0053DDA0(void *, s32, s32);
void *func_L01_006BA5F0(void *a, s32 b, s32 c) {
    void *v = func_005123A0(a);
    if (v != 0) {
        return func_0053DDA0(v, b, c);
    }
    return 0;
}
