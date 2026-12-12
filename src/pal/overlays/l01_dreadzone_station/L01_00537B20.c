#include "common.h"
/* Ported from rac3-decomp's func_L39_00578D30 (src/levels/shared/L39_00578D30.c, GPL-3.0), the same code in both games. */


extern s32 D_L01_00222A80[2];
extern void (*D_0023C010[][16])(s32);

void func_L01_00537B20(s32 a, void (*fn)(s32)) {
    s32 i;
    if (D_L01_00222A80[a] < 16) {
        for (i = 0; i < D_L01_00222A80[a]; i++) {
            if (fn == D_0023C010[a][i]) return;
        }
        {
            s32 n = D_L01_00222A80[a];
            D_L01_00222A80[a] = n + 1;
            D_0023C010[a][n] = fn;
        }
    }
}
