#include "common.h"
/* Ported from rac3-decomp's func_003BC670 (src/frontbin/3BC408.c, GPL-3.0), the same code in both games. */


extern unsigned long func_00464FB8(s32);
void func_004F44A8(s32 a, unsigned long *out) {
    *out = func_00464FB8(a);
}
