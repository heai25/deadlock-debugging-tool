/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004BFF60 (src/levels/39_multiplayer_menu/L39_004BFE20.c, GPL-3.0), the same code in both games. */


extern s32 func_L00_004FC290(void);

s32 func_L00_004FC260(s32 arg0) {
    if (arg0 == 2) {
        return func_L00_004FC290();
    }
    return 0;
}
