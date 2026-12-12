#include "common.h"
/* Ported from rac3-decomp's func_003B1358 (src/frontbin/3B11D8.c, GPL-3.0), the same code in both games. */


typedef struct { s32 a, b, c; } R_3ABDB0;
void func_004F1A30(u8 *p, s32 n) {
    R_3ABDB0 *r = (R_3ABDB0 *)(p + 0x50000);
    s32 m = r->c - r->b;
    if (n < m) m = n;
    r->b += m;
    r->a = (r->a + m) % r->c;
}
