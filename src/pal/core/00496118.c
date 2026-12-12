#include "common.h"
/* Ported from rac3-decomp's func_L01_00476440 (src/levels/shared/L01_00472C98.c, GPL-3.0), the same code in both games. */


s32 func_00496118(const s32 *count, s32 index, s32 delta, s32 wrap) {
    if (wrap != 0) {
        index = (index + delta + *count) % *count;
    } else {
        index += delta;
        if (delta < 0) {
            if (index < 0) index = 0;
        } else if (index > *count - 1) {
            index = *count - 1;
        }
    }
    return index;
}
