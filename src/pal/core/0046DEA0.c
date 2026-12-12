#include "common.h"
/* Ported from rac3-decomp's func_003C38E0 (src/frontbin/3C3780.c, GPL-3.0), the same code in both games. */


extern int D_002214F4;
extern int D_00221510;
/* from rac4-decomp's func_0046D5C0 */
int func_0046DEA0(void) {
    int p = D_002214F4;
    int v;
    for (v = D_00221510; p != D_00221510; p += 0x100) {
        v = *(int *)(p + 0x24);
    }
    return v;
}
