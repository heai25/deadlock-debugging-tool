#include "common.h"
/* Ported from rac3-decomp's func_L39_00578DB8 (src/levels/shared/L39_00578D30.c, GPL-3.0), the same code in both games. */


extern s32 D_00221200[2];
extern void (*D_00233A10[][16])(s32);
/* from rac4-decomp's func_0043A470 */
void func_0043AA68(s32 a) {
    s32 i;
    for (i = 0; i < D_00221200[a]; i++) D_00233A10[a][i](a);
    D_00221200[a] = 0;
}
