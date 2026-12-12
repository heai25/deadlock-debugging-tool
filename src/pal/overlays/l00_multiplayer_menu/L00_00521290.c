/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
/* Ported from rac3-decomp's func_L39_004E4F90 (src/levels/39_multiplayer_menu/L39_004E4F90.c, GPL-3.0), the same code in both games. */


typedef struct S_004E4F90 {
    s32 f0;
    s32 (*f4)(struct S_004E4F90 *);
} S_004E4F90;

s32 func_L00_00521290(S_004E4F90 *arg0) {
    if (arg0 == 0 || arg0->f4 == 0) {
        return -1;
    }
    return arg0->f4(arg0);
}
