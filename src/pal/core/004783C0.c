#include "common.h"
/* Ported from rac3-decomp's func_L01_0044BE50 (src/levels/shared/L01_0044BE48.c, GPL-3.0), the same code in both games. */


__asm__(".extern D_002214F4, 16");
extern int D_002214F4;

/* from rac4-decomp's func_00477A98 */
void func_004783C0(void *p, short *a, short n)
{
    short k = ((int)p - D_002214F4) >> 8;
    int i;
    for (i = 1; i <= a[0]; i++)
        if (a[i] == k)
            return;
    if (a[0] < n) {
        a[0]++;
        a[a[0]] = k;
    }
}
