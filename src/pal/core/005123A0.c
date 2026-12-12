#include "common.h"
/* Ported from rac3-decomp's func_L39_0061D7B0 (src/levels/shared/L39_0061D1D8.c, GPL-3.0), the same code in both games. */


typedef s32 (*Fn_0061B038)(void *);
extern Fn_0061B038 *func_00489750(void);
s32 func_005123A0(void *a0) {
    s32 r;
    if (a0) {
        r = func_00489750()[1](a0);
    } else {
        r = 0;
    }
    return r;
}
