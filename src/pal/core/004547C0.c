#include "common.h"
/* Ported from rac3-decomp's func_0038DE18 (src/frontbin/38DBD8.c, GPL-3.0), the same code in both games. */


typedef struct { u32 f0; u32 f4; } E_0038DE18;
typedef struct { s32 n; E_0038DE18 e[1]; } H_0038DE18;
extern s32 D_0021DF20[2];
extern E_0038DE18 *D_0021DF30[2];
extern u8 *D_0021DF40[2];
void func_004547C0(s32 i, s32 a1, H_0038DE18 *p) {
    s32 n = p->n;
    s32 j;
    D_0021DF20[i] = a1;
    D_0021DF30[i] = p->e;
    D_0021DF40[i] = (u8 *)p + n * 8 + 4;
    for (j = 0; j < n; j++) {
        E_0038DE18 *e = &D_0021DF30[i][j];
        u8 *q = D_0021DF40[i] + ((e->f0 >> 2) & 0x3FFC);
        if (q != 0 && q[3] != 0) {
            e->f0 &= 0xFFFF000F;
        }
    }
}
