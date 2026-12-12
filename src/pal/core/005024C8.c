#include "common.h"
/* Ported from rac3-decomp's func_003E6FA0 (src/frontbin/3E6CB0.c, GPL-3.0), the same code in both games. */


extern void func_00502508(void *);
s32 func_005024C8(s32 *p, s32 a, s32 b, s32 c, s32 d, s32 e) {
    p[1] = a;
    p[2] = b;
    p[3] = c;
    p[4] = d;
    p[5] = e;
    func_00502508(p);
    return (s32)p;
}
