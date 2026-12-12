#include "common.h"
/* Ported from rac3-decomp's func_003B2D40 (src/frontbin/3B2A00.c, GPL-3.0), the same code in both games. */


typedef struct { s32 x0; s32 x4; volatile s32 x8; volatile s32 xC; s32 x10; } S_3AD798;
s32 func_004F3418(S_3AD798 *p) {
 if (func_004F3408(p)) return 0; return p->x4 + ((p->x8 - p->xC + p->x10) % p->x10) * 0x27E40;
}
