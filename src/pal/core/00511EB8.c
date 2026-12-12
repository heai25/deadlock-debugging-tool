#include "common.h"
/* Ported from rac3-decomp's func_L39_0061C488 (src/levels/shared/L39_0061C460.c, GPL-3.0), the same code in both games. */


typedef s32 (*Fn_00619D10)(void *);
extern Fn_00619D10 *func_00489750(void);
s32 func_00511EB8(void *a0) {
    s32 r;
    if (a0) {
        r = func_00489750()[0](a0);
    } else {
        r = 0;
    }
    return r;
}
