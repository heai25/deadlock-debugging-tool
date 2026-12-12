/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004CBF70 (src/levels/39_multiplayer_menu/L39_004CBF70.c, GPL-3.0), the same code in both games. */


extern s32 func_L00_0051D1D0(s32 *);

s32 func_L00_00508270(s32 *arg0) {
    if (arg0 != 0) {
        if ((*arg0 != 0x74) || (func_L00_00501230(2) != 0)) {
            return func_L00_0051D1D0(arg0);
        }
        return 0;
    }
    return 0;
}
