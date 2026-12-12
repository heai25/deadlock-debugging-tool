#include "common.h"
/* Ported from rac3-decomp's func_003E6BB8 (src/frontbin/3E66A0.c, GPL-3.0), the same code in both games. */


extern void func_005028C0();
extern void func_00501318(s32);
extern void func_00502940(void);
typedef struct { s32 a[5]; s32 idx; } Q_3E1668;
typedef struct { s32 pad; Q_3E1668 *q; } S_3E1668;
void func_00502100(S_3E1668 *p) {
    s32 v; func_005028C0(p); v = p->q->a[p->q->idx]; if (v) func_00501318(v); func_00502940();
}
